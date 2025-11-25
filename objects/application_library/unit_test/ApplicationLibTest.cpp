////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation 2013
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
#include <sys/stat.h>
#include "unit_test/LtxSutMacros.h"
#include "UTL_ApplicationLibrary.h"
#include "TestProg.hxx"
#include "EVSODescription.hxx"
#include "EVSOExtRef.hxx"
#include "object_load.hxx"
#include "UnisonVersion.h"
#include "mtplib/evx_arch_name.hxx"
#include "4gl/class/ExternalRef/EVSOToBeInstalled.hxx"
#include <boost/filesystem.hpp>

using namespace std;

namespace {
  UTL_ApplicationLibrary *appLib1 = 0;
  UTL_ApplicationLibrary *appLib2 = 0;
  UTL_ApplicationLibrary *appLib3 = 0;
  UTL_ApplicationLibrary *appLib4 = 0;
}

//-----------------------------------------------------------------------------
TEST(Create)
{
  appLib1 = new (BASE_SHMINFO) UTL_ApplicationLibrary("AppLib1"); CHECK(appLib1);
  appLib1->setLibraryPath("lib");
  appLib1->setBuildPath("tmpfiles");
  appLib1->setLibType(true);
  CHECK(appLib1->setLibraryType(false));
  CHECK(appLib1->addIncludePath("."));
  CHECK(appLib1->addIncludeFile("Src1.h"));
  CHECK(appLib1->addLinkerPath(".."));
  CHECK(appLib1->addLinkerFlag("-g"));
  CHECK(appLib1->addCompilerFlag("-Wall"));
  CHECK(appLib1->addSourceFile("Src1.cpp"));
  CHECK(appLib1->addDependsOnAppl(appLib2));
  CHECK(appLib1->addDependsOnUnso("libLTXCSystemEnums.un.so"));

  CHECK_EQUAL("AppLib1",                  appLib1->getLibraryName());
  CHECK_EQUAL("lib",                      appLib1->getLibraryPath());
  CHECK_EQUAL("./lib",                    appLib1->getLibraryPath(true));
  CHECK_EQUAL("lib",                      appLib1->getLibraryPathFullname(false));
  CHECK_EQUAL("tmpfiles",                 appLib1->getBuildPath());
  CHECK_EQUAL("tmpfiles",                 appLib1->getBuildPathFullname(false));
  CHECK_EQUAL(false,                      appLib1->isLibraryTypeOptimized());
  CHECK_EQUAL(1,                          appLib1->getNumIncludePaths());
  CHECK_EQUAL(".",                        appLib1->getIncludePath(0));
  CHECK_EQUAL(".",                        appLib1->getIncludePathFullname(0, false));
  CHECK_EQUAL(1,                          appLib1->getNumIncludeFiles());
  CHECK_EQUAL("Src1.h",                   appLib1->getIncludeFile(0));
  CHECK_EQUAL("./Src1.h",                 appLib1->getIncludeFileFullname(0, false));
  CHECK_EQUAL(1,                          appLib1->getNumLinkerPaths());
  CHECK_EQUAL("..",                       appLib1->getLinkerPath(0));
  CHECK_EQUAL(1,                          appLib1->getNumLinkerFlags());
  CHECK_EQUAL("-g",                       appLib1->getLinkerFlag(0));
  CHECK_EQUAL(1,                          appLib1->getNumCompilerFlags());
  CHECK_EQUAL("-Wall",                    appLib1->getCompilerFlag(0));
  CHECK_EQUAL(1,                          appLib1->getNumSourceFiles());
  CHECK_EQUAL("Src1.cpp",                 appLib1->getSourceFile(0));
  CHECK_EQUAL("Src1.cpp",                 appLib1->getSourceFileFullname(0, false));
  CHECK_EQUAL(".",                        appLib1->getSourcePathFullname(0, false));
  CHECK_EQUAL(1,                          appLib1->getNumDependsOnAppl());
  CHECK_EQUAL(appLib2,                    appLib1->getDependsOnAppl(0));
  CHECK_EQUAL(1,                          appLib1->getNumDependsOnUnso());
  CHECK_EQUAL("libLTXCSystemEnums.un.so", appLib1->getDependsOnUnso(0));

  char filename[512];
  snprintf(filename, 512, "lib/%s/libAppLib1.un.so", evx_arch_name());
  CHECK_EQUAL(filename, appLib1->getLibraryFullname(false));

  CHECK(appLib1->hasRelativePath());
  CHECK(!appLib1->needReloading());
}

//-----------------------------------------------------------------------------
TEST(SaveAndCopy)
{
  // remove previous files
  unlink("appsave.uno");
  unlink("appsavecopy.uno");

  // save to a file
  ObjectProcess::StandAloneSaving("appsave.uno", appLib1, true);

  // compare the saved file ignoring the first line
  CHECK(system("diff -I Unison: ApplicationLibSave.uno appsave.uno") == 0);

  // copy constructor
  UTL_ApplicationLibrary *copy = new(BASE_SHMINFO) UTL_ApplicationLibrary(*appLib1);
  CHECK(copy);

  // rename for compare and save
  appLib1->Rename("AppLib1_Tmp");
  copy->Rename("AppLib1");
  ObjectProcess::StandAloneSaving("appsavecopy.uno", copy, true);

  // compare the copied object ignoring the first line
  CHECK(system("diff -I Unison: ApplicationLibSave.uno appsavecopy.uno") == 0);

  // name back
  copy->Rename("AppLib1_Copy");
  appLib1->Rename("AppLib1");

  copy->Destruct();
}

//-----------------------------------------------------------------------------
TEST(IncludePath)
{
  CHECK(appLib1->addIncludePath("path1"));
  CHECK(appLib1->addIncludePath("path2"));
  CHECK_EQUAL(3,       appLib1->getNumIncludePaths());
  CHECK_EQUAL(".",     appLib1->getIncludePath(0));
  CHECK_EQUAL("path1", appLib1->getIncludePath(1));
  CHECK_EQUAL("path2", appLib1->getIncludePath(2));

  CHECK(appLib1->replaceIncludePath(2, "path3"));
  CHECK_EQUAL(".",     appLib1->getIncludePath(0));
  CHECK_EQUAL("path1", appLib1->getIncludePath(1));
  CHECK_EQUAL("path3", appLib1->getIncludePath(2));

  CHECK(appLib1->moveIncludePath(1, 2, 0));
  CHECK_EQUAL("path1", appLib1->getIncludePath(0));
  CHECK_EQUAL("path3", appLib1->getIncludePath(1));
  CHECK_EQUAL(".",     appLib1->getIncludePath(2));

  CHECK(appLib1->removeIncludePath(1));
  CHECK_EQUAL(2,       appLib1->getNumIncludePaths());
  CHECK_EQUAL("path1", appLib1->getIncludePath(0));
  CHECK_EQUAL(".",     appLib1->getIncludePath(1));

  CHECK(appLib1->moveIncludePath(0, 1, 1));
  CHECK_EQUAL(".",     appLib1->getIncludePath(0));
  CHECK_EQUAL("path1", appLib1->getIncludePath(1));
}

//-----------------------------------------------------------------------------
TEST(IncludeFile)
{
  CHECK_EQUAL(ApplLib_Succeeded, appLib1->addIncludeFileFullname("file1.h"));
  CHECK_EQUAL(ApplLib_Succeeded, appLib1->addIncludeFileFullname("file2.h"));
  CHECK_EQUAL(3,                 appLib1->getNumIncludeFiles());
  CHECK_EQUAL("Src1.h",          appLib1->getIncludeFile(0));
  CHECK_EQUAL("file1.h",         appLib1->getIncludeFile(1));
  CHECK_EQUAL("file2.h",         appLib1->getIncludeFile(2));

  CHECK(appLib1->replaceIncludeFile(2, "file3.h"));
  CHECK_EQUAL("Src1.h",          appLib1->getIncludeFile(0));
  CHECK_EQUAL("file1.h",         appLib1->getIncludeFile(1));
  CHECK_EQUAL("file3.h",         appLib1->getIncludeFile(2));

  CHECK(appLib1->removeIncludeFile(1));
  CHECK_EQUAL(2,                 appLib1->getNumIncludeFiles());
  CHECK_EQUAL("Src1.h",          appLib1->getIncludeFile(0));
  CHECK_EQUAL("file3.h",         appLib1->getIncludeFile(1));
}

//-----------------------------------------------------------------------------
TEST(LinkerPath)
{
  CHECK(appLib1->addLinkerPath("path1"));
  CHECK(appLib1->addLinkerPath("path2"));
  CHECK_EQUAL(3,       appLib1->getNumLinkerPaths());
  CHECK_EQUAL("..",    appLib1->getLinkerPath(0));
  CHECK_EQUAL("path1", appLib1->getLinkerPath(1));
  CHECK_EQUAL("path2", appLib1->getLinkerPath(2));

  CHECK(appLib1->replaceLinkerPath(2, "path3"));
  CHECK_EQUAL("..",    appLib1->getLinkerPath(0));
  CHECK_EQUAL("path1", appLib1->getLinkerPath(1));
  CHECK_EQUAL("path3", appLib1->getLinkerPath(2));

  CHECK(appLib1->moveLinkerPath(1, 2, 0));
  CHECK_EQUAL("path1", appLib1->getLinkerPath(0));
  CHECK_EQUAL("path3", appLib1->getLinkerPath(1));
  CHECK_EQUAL("..",    appLib1->getLinkerPath(2));

  CHECK(appLib1->removeLinkerPath(1));
  CHECK_EQUAL(2,       appLib1->getNumLinkerPaths());
  CHECK_EQUAL("path1", appLib1->getLinkerPath(0));
  CHECK_EQUAL("..",    appLib1->getLinkerPath(1));

  CHECK(appLib1->moveLinkerPath(0, 1, 1));
  CHECK_EQUAL("..",    appLib1->getLinkerPath(0));
  CHECK_EQUAL("path1", appLib1->getLinkerPath(1));
}

//-----------------------------------------------------------------------------
TEST(LinkerFlag)
{
  CHECK(appLib1->addLinkerFlag("flag1"));
  CHECK(appLib1->addLinkerFlag("flag2"));
  CHECK_EQUAL(3,       appLib1->getNumLinkerFlags());
  CHECK_EQUAL("-g",    appLib1->getLinkerFlag(0));
  CHECK_EQUAL("flag1", appLib1->getLinkerFlag(1));
  CHECK_EQUAL("flag2", appLib1->getLinkerFlag(2));

  CHECK(appLib1->replaceLinkerFlag(2, "flag3"));
  CHECK_EQUAL("-g",    appLib1->getLinkerFlag(0));
  CHECK_EQUAL("flag1", appLib1->getLinkerFlag(1));
  CHECK_EQUAL("flag3", appLib1->getLinkerFlag(2));

  CHECK(appLib1->moveLinkerFlag(1, 2, 0));
  CHECK_EQUAL("flag1", appLib1->getLinkerFlag(0));
  CHECK_EQUAL("flag3", appLib1->getLinkerFlag(1));
  CHECK_EQUAL("-g",    appLib1->getLinkerFlag(2));

  CHECK(appLib1->removeLinkerFlag(1));
  CHECK_EQUAL(2,       appLib1->getNumLinkerFlags());
  CHECK_EQUAL("flag1", appLib1->getLinkerFlag(0));
  CHECK_EQUAL("-g",    appLib1->getLinkerFlag(1));

  CHECK(appLib1->moveLinkerFlag(0, 1, 1));
  CHECK_EQUAL("-g",    appLib1->getLinkerFlag(0));
  CHECK_EQUAL("flag1", appLib1->getLinkerFlag(1));
}

//-----------------------------------------------------------------------------
TEST(CompilerFlag)
{
  CHECK(appLib1->addCompilerFlag("flag1"));
  CHECK(appLib1->addCompilerFlag("flag2"));
  CHECK_EQUAL(3,       appLib1->getNumCompilerFlags());
  CHECK_EQUAL("-Wall", appLib1->getCompilerFlag(0));
  CHECK_EQUAL("flag1", appLib1->getCompilerFlag(1));
  CHECK_EQUAL("flag2", appLib1->getCompilerFlag(2));

  CHECK(appLib1->replaceCompilerFlag(2, "flag3"));
  CHECK_EQUAL("-Wall", appLib1->getCompilerFlag(0));
  CHECK_EQUAL("flag1", appLib1->getCompilerFlag(1));
  CHECK_EQUAL("flag3", appLib1->getCompilerFlag(2));

  CHECK(appLib1->moveCompilerFlag(1, 2, 0));
  CHECK_EQUAL("flag1", appLib1->getCompilerFlag(0));
  CHECK_EQUAL("flag3", appLib1->getCompilerFlag(1));
  CHECK_EQUAL("-Wall", appLib1->getCompilerFlag(2));

  CHECK(appLib1->removeCompilerFlag(1));
  CHECK_EQUAL(2,       appLib1->getNumCompilerFlags());
  CHECK_EQUAL("flag1", appLib1->getCompilerFlag(0));
  CHECK_EQUAL("-Wall", appLib1->getCompilerFlag(1));

  CHECK(appLib1->moveCompilerFlag(0, 1, 1));
  CHECK_EQUAL("-Wall", appLib1->getCompilerFlag(0));
  CHECK_EQUAL("flag1", appLib1->getCompilerFlag(1));
}

//-----------------------------------------------------------------------------
TEST(SourceFile)
{
  CHECK_EQUAL(ApplLib_Succeeded, appLib1->addSourceFileFullname("file1.cpp"));
  CHECK_EQUAL(ApplLib_Succeeded, appLib1->addSourceFileFullname("file2.cpp"));
  CHECK_EQUAL(3,                 appLib1->getNumSourceFiles());
  CHECK_EQUAL("Src1.cpp",        appLib1->getSourceFile(0));
  CHECK_EQUAL("file1.cpp",       appLib1->getSourceFile(1));
  CHECK_EQUAL("file2.cpp",       appLib1->getSourceFile(2));

  CHECK(appLib1->renameSourceFile(2, "file3.cpp"));
  CHECK_EQUAL("Src1.cpp",        appLib1->getSourceFile(0));
  CHECK_EQUAL("file1.cpp",       appLib1->getSourceFile(1));
  CHECK_EQUAL("file3.cpp",       appLib1->getSourceFile(2));

  CHECK(appLib1->removeSourceFile(1));
  CHECK_EQUAL(2,                 appLib1->getNumSourceFiles());
  CHECK_EQUAL("Src1.cpp",        appLib1->getSourceFile(0));
  CHECK_EQUAL("file3.cpp",       appLib1->getSourceFile(1));
}

//-----------------------------------------------------------------------------
TEST(DependsOn)
{
  CHECK(appLib1->isDependsOn(appLib2));
  CHECK(!appLib2->isDependsOn(appLib1));

  // depends on application library

  CHECK(appLib1->addDependsOnAppl(appLib3));
  CHECK_EQUAL(2,       appLib1->getNumDependsOnAppl());
  CHECK_EQUAL(appLib2, appLib1->getDependsOnAppl(0));
  CHECK_EQUAL(appLib3, appLib1->getDependsOnAppl(1));

  CHECK(appLib1->moveDependsOnAppl(0, 1, 1));
  CHECK_EQUAL(appLib3, appLib1->getDependsOnAppl(0));
  CHECK_EQUAL(appLib2, appLib1->getDependsOnAppl(1));

  CHECK(appLib1->moveDependsOnAppl(1, 1, 0));
  CHECK_EQUAL(appLib2, appLib1->getDependsOnAppl(0));
  CHECK_EQUAL(appLib3, appLib1->getDependsOnAppl(1));

  CHECK(appLib1->removeDependsOnAppl(1));
  CHECK_EQUAL(1,       appLib1->getNumDependsOnAppl());
  CHECK_EQUAL(appLib2, appLib1->getDependsOnAppl(0));

  CHECK(appLib1->replaceDependsOnAppl(0, appLib3));
  CHECK_EQUAL(appLib3, appLib1->getDependsOnAppl(0));

  // depends on unso files

  CHECK(appLib1->addDependsOnUnso("libLTXCDatalogMethods.un.so"));
  CHECK_EQUAL(2,                             appLib1->getNumDependsOnUnso());
  CHECK_EQUAL("libLTXCSystemEnums.un.so",    appLib1->getDependsOnUnso(0));
  CHECK_EQUAL("libLTXCDatalogMethods.un.so", appLib1->getDependsOnUnso(1));

  CHECK(appLib1->moveDependsOnUnso(0, 1, 1));
  CHECK_EQUAL("libLTXCDatalogMethods.un.so", appLib1->getDependsOnUnso(0));
  CHECK_EQUAL("libLTXCSystemEnums.un.so",    appLib1->getDependsOnUnso(1));

  CHECK(appLib1->moveDependsOnUnso(1, 1, 0));
  CHECK_EQUAL("libLTXCSystemEnums.un.so",    appLib1->getDependsOnUnso(0));
  CHECK_EQUAL("libLTXCDatalogMethods.un.so", appLib1->getDependsOnUnso(1));

  CHECK(appLib1->removeDependsOnUnso(1));
  CHECK_EQUAL(1,                             appLib1->getNumDependsOnUnso());
  CHECK_EQUAL("libLTXCSystemEnums.un.so",    appLib1->getDependsOnUnso(0));

  CHECK(appLib1->replaceDependsOnUnso(0, "libLTXCDatalogMethods.un.so"));
  CHECK_EQUAL("libLTXCDatalogMethods.un.so", appLib1->getDependsOnUnso(0));

  // these add name only
  appLib2->addDependsOnName("AppLib5");
  appLib2->addDependsOnNameUnso("libAppLib6.un.so");

  CHECK(!appLib1->moveDependsOnAppl(5, 1, 0)); // invalid index 5
  CHECK(appLib1->moveDependsOnAppl(0, 1, 0));  // no move needed
  CHECK(appLib1->moveDependsOnAppl(0, 2, -1)); // no move needed

  // invalid index
  CHECK(!appLib1->removeDependsOnAppl(5));
  CHECK(!appLib1->replaceDependsOnAppl(5, appLib2));
  CHECK(!appLib1->removeDependsOnUnso(5));
  CHECK(!appLib1->replaceDependsOnUnso(5, "libNoLib.un.so"));
}

//-----------------------------------------------------------------------------
TEST(NeedCompilation)
{
  // create a header file
  std::ofstream hfile("AppLib2.h");
  hfile.close();

  // change timestamp of un.so to make needCompilation() false
  char buf[1024];
  snprintf(buf, 1024, "touch %s", appLib2->getLibraryFullname().getString());
  system(buf);

  CHECK(!appLib2->needCompilation());
}

//-----------------------------------------------------------------------------
TEST(Misc)
{
  // LoadFromFile
  CHECK_EQUAL("ApplicationLib.uno", appLib2->getLoadFromFile());
  CHECK_EQUAL("./",                 appLib2->getLoadFromPath());

  // description
  const EVSODescription *desc = appLib2->getDescription(); CHECK(desc);
  CHECK(strstr(desc->get_dll_filename(), "libAppLib2.un.so"));

  // source file
  EV_RefString filename = UTL_ApplicationLibrary::getMethodSourceFile("Func2");
  CHECK(strstr(filename.getString(), "AppLib2.cpp"));

  // source paths
  EV_RefString paths = UTL_ApplicationLibrary::getAllSourcePath(0);
  CHECK(strstr(paths.getString(), "unison/ltx/methods")); // default path
  CHECK(strstr(paths.getString(), ":"));                  // default delimiter

  // unison version
#define MAKE_STRING_(x) #x
#define MAKE_STRING(x)  MAKE_STRING_(x)
  CHECK_EQUAL(MAKE_STRING(UTL_UNISON_VERSION), UTL_ApplicationLibrary::getUnisonVersion());
#undef MAKE_STRING

  EV_RefString cur, lib;
  CHECK(!UTL_ApplicationLibrary::largerLibVersion("libAppLib2.un.so", cur, lib));

  // appLibBuilder options
  std::string appLibBuilder =
      UTL_ApplicationLibrary::getAppLibBuilder(true, "-fmessage-length=0", true).getString();
  appLibBuilder.erase(0, appLibBuilder.find("-force"));
  CHECK_EQUAL("-force -cflags \"-fmessage-length=0\" -reload", appLibBuilder);

  // This is actually needed for the SaveAs test further down
  CHECK(appLib2->addDependsOnUnso("libLTXCSystemEnums.un.so"));

  // DebugDump
  FILE *file = fopen("dump.out", "w"); CHECK(file);
  appLib1->DebugDump(file, 0, 0);
  appLib2->DebugDump(file, 0, 0);
  fclose(file);

  CHECK(!appLib2->oldLibFileLoaded());

  // for compile_method()
  EVSOExtRef::set_auto_compilation(1);
  appLib4 = new (BASE_SHMINFO) UTL_ApplicationLibrary("AppLib4");
  CHECK(appLib4);
  CHECK(appLib4->ParseAndLoad());

  // oldName test
  appLib4->setLibraryPath("path1");
  appLib4->setLibraryPath("new");    // make "path1" an oldName
  CHECK(appLib4->needCompilation()); // to call getLoadedLibFullname
}

//-----------------------------------------------------------------------------
TEST(Negative)
{
  // duplicate DependsOnLibrary unso
  CHECK(!appLib1->addDependsOnUnso("libLTXCDatalogMethods.un.so"));

  // invalid DependsOnLibrary
  CHECK(!appLib1->addDependsOnUnso("LTXCDatalogMethods"));

  // invalid DependsOnLibrary for not found in search paths
  CHECK(!appLib1->addDependsOnUnso("libAppLib10.un.so"));

  // duplicate DependsOnLibrary applib
  CHECK(!appLib1->addDependsOnAppl(appLib3));

  // circular dependency
  CHECK(!appLib3->addDependsOnAppl(appLib1));

  // invalid library
  EV_RefStrAry libs;
  EV_RefStrAry validLibs;
  libs.add("libAppLib10.un.so");
  libs.add("libAppLib11.so");
  CHECK(UTL_ApplicationLibrary::ableToLoadLibrary(libs, validLibs));

  // cannot overlay
  CHECK(UTL_ApplicationLibrary::foundInSearchPath("libLTXCDatalogMethods.un.so"));

  // cannot create applib
  CHECK(UTL_ApplicationLibrary::foundInSearchPath("LTXCDatalogMethods"));

  // unable to install the lib file
  appLib1->setBuildPath(0); // clear not to put to the error message
  appLib1->ParseAndLoad();
}

//-----------------------------------------------------------------------------
TEST(AppLibGroup)
{
  // remove AppLib3 from AppLib1
  CHECK_EQUAL(1, appLib1->getNumDependsOnAppl());
  CHECK      (appLib1->removeDependsOnAppl(0));

  AppLibList appLibs;
  appLibs.push_back(appLib1);
  appLibs.push_back(appLib2);
  appLibs.push_back(appLib3);

  // get appLib ancestors & itself
  AppLibGroupList groups;
  UTL_ApplicationLibrary::getAncestors(groups, appLibs);
  CHECK_EQUAL(3, groups.size());

  AppLibGroup &grp1 = groups[0]; // AppLib1
  CHECK_EQUAL(1,       grp1.getNumLibs());
  CHECK_EQUAL(appLib1, grp1.getLibList()[0]);
  CHECK_EQUAL(false,   grp1.compileFailed());
  CHECK_EQUAL(-1,      grp1.getGroupId());
  CHECK      (!grp1.getSkip());

  AppLibGroup &grp2 = groups[1]; // AppLib2
  CHECK_EQUAL(1,       grp2.getNumLibs());
  CHECK_EQUAL(appLib2, grp2.getLibList()[0]);

  AppLibGroup &grp3 = groups[2]; // AppLib3
  CHECK_EQUAL(2,       grp3.getNumLibs());
  CHECK_EQUAL(appLib3, grp3.getLibList()[0]); // itself
  CHECK_EQUAL(appLib2, grp3.getLibList()[1]); // ancestor

  // get build groups
  AppLibGroupList buildGrps;
  UTL_ApplicationLibrary::buildLibGroups(buildGrps, groups);
  CHECK_EQUAL(2, buildGrps.size());

  AppLibGroup &buildGrp1 = buildGrps[0];
  CHECK_EQUAL(1,       buildGrp1.getNumLibs());
  CHECK_EQUAL(0,       buildGrp1.getGroupId());
  CHECK_EQUAL(appLib1, buildGrp1.getLibList()[0]);

  AppLibGroup &buildGrp2 = buildGrps[1];
  CHECK_EQUAL(2,       buildGrp2.getNumLibs());
  CHECK_EQUAL(1,       buildGrp2.getGroupId());
  CHECK_EQUAL(appLib3, buildGrp2.getLibList()[0]);
  CHECK_EQUAL(appLib2, buildGrp2.getLibList()[1]);

  // set test
  grp1.setFail();
  grp1.setSkip(appLib1);
  CHECK_EQUAL(true,    grp1.compileFailed());
  CHECK_EQUAL(appLib1, grp1.getSkip());

  // copy operator
  AppLibGroup copy; copy = grp1;
  CHECK_EQUAL(grp1.getNumLibs(),    copy.getNumLibs());
  CHECK_EQUAL(grp1.compileFailed(), copy.compileFailed());
  CHECK_EQUAL(grp1.getGroupId(),    copy.getGroupId());
  CHECK_EQUAL(grp1.getSkip(),       copy.getSkip());

  std::cout << std::endl;
  grp1.print();
}

//-----------------------------------------------------------------------------
TEST(SaveAs)
{
  namespace fs = boost::filesystem;
  if (fs::exists("save"))
  {
    fs::permissions("save", fs::owner_all);
    fs::remove_all("save");
  }

  // save to a new directory
  CHECK(appLib2->processSaveAs("save", "new.uno"));
  std::ifstream cpp("save/AppLib2.cpp"); CHECK(cpp.good());
  std::ifstream hfile("save/AppLib2.h"); CHECK(hfile.good());
  CHECK_EQUAL("save/new.uno", appLib2->GetAioLoadFromFile());

  // load from the new directory
  AppLibList appLibs;
  appLibs.push_back(appLib2);
  CHECK(UTL_ApplicationLibrary::reloadSaveAsLibs(appLibs, false));

  // update relative paths
  appLib2->updatePath("save2", "new2.uno");
  CHECK_EQUAL("save2/new2.uno", appLib2->GetAioLoadFromFile());

  // negative: reloading the previously loaded lib
  AppLibList appLibs1;
  appLibs1.push_back(appLib1);
  CHECK(!UTL_ApplicationLibrary::reloadSaveAsLibs(appLibs1, false));
}

//-----------------------------------------------------------------------------
TEST(DeleteAndOverlayLib)
{
  appLib3->Destruct();

  // prepare for overlayLibrary()
  CHECK(ObjectProcess::instance(ObjectProcess::NOJOB));
  // This was a (probable?) hack only used in the UnitTest because previously it 
  // couldn't deal with the reload of dependent libs. However, this might become a 
  // fix for overlay of a .un.so file to avoid reloading other libs. However, may 
  // not work for .uno-based libs. Better to avoid this blatent disregard for all
  // dependencies and do it properly if we reimplement in the future. For now comment
  // out to check that we unload and reload libs in proper order without error.
  //EVSOToBeInstalled::clearAll();

  bool status;
  CHECK(UTL_ApplicationLibrary::overlayLibrary("libAppLib3.un.so", status));
  appLib3 = static_cast<UTL_ApplicationLibrary *>(TR_FindSymbol("AppLib3", EV_APPL_LIB));
  CHECK(appLib3);

  // just to call destroy4overlay
  appLib3->destroy4overlay();
  appLib4->destroy4overlay();

  // for clearDependsOn
  CHECK(appLib1->addDependsOnAppl(appLib4));
  appLib1->Destruct();
}

//-----------------------------------------------------------------------------
TEST(SkipBuild)
{
  // the case allowed for skipping build
  // need to do after removing AppLib3 from AppLib2's DependsOn

  chmod(appLib2->getBuildPathFullname(), 0555); // make the directoy readonly

  struct stat buf;
  stat(appLib2->getBuildPathFullname(), &buf);

  EV_RefString  command = appLib2->generateLibraryCommand("-Wall");
  CHECK_EQUAL("skip", command);

  chmod(appLib2->getBuildPathFullname(), 0775); // restore the mode
}

//-----------------------------------------------------------------------------
TEST(SearchPath)
{
  UTL_ApplLibSearchPath *srchPath = EV_CURTP->getSearchPath(); CHECK(srchPath);
  CHECK_EQUAL(7,                                          srchPath->getNumSearchPaths());
  CHECK_EQUAL("$CUSTOMER_DIR/unison/ltx/methods",         srchPath->getSearchPath(0));
  CHECK_EQUAL("$CUSTOMER_DIR/unison/ltx/libraries",       srchPath->getSearchPath(1));
  CHECK_EQUAL("$CUSTOMER_DIR/unison/ltx/code_templates",  srchPath->getSearchPath(2));
  CHECK_EQUAL("$CUSTOMER_DIR/unison/site/methods",        srchPath->getSearchPath(3));
  CHECK_EQUAL("$CUSTOMER_DIR/unison/site/libraries",      srchPath->getSearchPath(4));
  CHECK_EQUAL("$CUSTOMER_DIR/unison/site/code_templates", srchPath->getSearchPath(5));
  CHECK_EQUAL("./",                                       srchPath->getSearchPath(6));

  srchPath->loadLastSearchPath(".");

  int numLibs = srchPath->getNumFoundLibs();
  CHECK_EQUAL(5, numLibs); // 5 includes libLTXCBIFGroups.un.so, libLTXCSystemEnums.un.so, libLTXCDatalogMethods.un.so, libLTXCCoreMethods.un.so, libUnisonSureTests.un.so

  // find SystemEnums lib
  int         libIdx  = -1;
  const char *libName = "libLTXCSystemEnums.un.so";
  for (int idx = 0; idx < numLibs; ++idx) {
    if (strstr(srchPath->getFoundLibFile(idx), libName))
      libIdx = idx;
  }
  CHECK(libIdx >= 0); // found

  char buf[1024];
  snprintf(buf, 1024, "%s/unison/ltx/methods/%s", getenv("CUSTOMER_DIR"), evx_arch_name());
  std::string libPath = buf;
  CHECK_EQUAL(libPath + "/" + libName, srchPath->getFoundLibFile(libIdx));
  CHECK_EQUAL(libIdx,                  srchPath->getFoundLibIndex(libName));

  SearchPathLibStatus status;
  EV_RefString        filename, path;
  CHECK      (srchPath->getFoundLib(libIdx, status, filename, path));
  CHECK_EQUAL(Lib_Loaded, status);
  CHECK_EQUAL(libName,    filename.getString());
  CHECK_EQUAL(libPath,    path.getString());

  // include path
  EV_RefString libNamePath;
  CHECK(srchPath->getFoundIncPaths(libIdx, UTL_ApplicationLibrary::PREFIX,
                                   UTL_ApplicationLibrary::EXTENSION, path, libNamePath));
  std::string incPath = libPath.substr(0, libPath.find_last_of("/")); // remove arch name
  CHECK_EQUAL(incPath,                           path.getString());
  CHECK_EQUAL(incPath + "/" + "LTXCSystemEnums", libNamePath.getString());

  // site config
  srchPath->setSiteConfigName("mysite");
  CHECK_EQUAL("mysite", srchPath->siteConfigName());
  CHECK_EQUAL("mysite", srchPath->siteConfigNameString().getString());

  // negative: cannot add a duplicate search path
  srchPath->appendAndLoadSearchPath("./");

  // DebugDump
  FILE *file = fopen("dump.out", "a"); CHECK(file); // append
  srchPath->DebugDump(file);
  fclose(file);

  // clear
  CHECK(srchPath->clearSearchPath());
  CHECK_EQUAL(0, srchPath->getNumSearchPaths());

  // add
  CHECK(srchPath->addSearchPath("."));
  CHECK_EQUAL(1, srchPath->getNumSearchPaths());

  // destructor
  delete srchPath;
}

//-----------------------------------------------------------------------------
bool init()
{
  // call before loading default libs
  if (UTL_ApplicationLibrary::foundAllLibSrcFiles())
    return false;

  // load the default search path libraries
  EV_CURTP->loadedDefaultDll();

  appLib2 = static_cast<UTL_ApplicationLibrary *>(TR_FindSymbol("AppLib2", EV_APPL_LIB));
  if (!appLib2) {
    std::cout << "Cannot find 'AppLib2'" << std::endl;
    return false;
  }

  appLib3 = static_cast<UTL_ApplicationLibrary *>(TR_FindSymbol("AppLib3", EV_APPL_LIB));
  if (!appLib3) {
    std::cout << "Cannot find 'AppLib3'" << std::endl;
    return false;
  }

  return true;
}

//-----------------------------------------------------------------------------
LOAD_OBJECTS_RUN_ALL_WITH_POST_SETUP("ApplicationLib.uno", init);
