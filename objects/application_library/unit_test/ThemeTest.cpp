////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation 2012
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
#include "unit_test/LtxSutMacros.h"
#include "UTL_ApplicationLibrary.h"
#include "TestProg.hxx"
#include "object_load.hxx"

using namespace std;


//-----------------------------------------------------------------------------
TEST(Theme)
{
  unlink("bin.unl"); // cleanup

  // create amap.unl file
  ofstream unlFile;
  unlFile.open("amap.unl", ios::trunc);
  unlFile << "Unison:U1.0:S5.3;\n"
             "__AliasMap AliasMap1 {\n"
             "    __Group {\n"
             "        __NumData = 1;\n"
             "    }\n}\n";
  unlFile.close();

  // append a new search path
  UTL_ApplLibSearchPath *srchPath = EV_CURTP->getSearchPath(); CHECK(srchPath);
  srchPath->appendAndLoadSearchPath("."); // in unit test this only appends and doesn't load
  CHECK_EQUAL(1, srchPath->getNumLoadedPaths());

  // load from the appended path
  ObjectProcess *op = ObjectProcess::instance(ObjectProcess::LOAD_LAST_SEARCHPATH,"", 1);
  CHECK(op);
  op->load_file(0, 0);

  // check .unl is loaded
  CHECK_EQUAL(1, srchPath->getNumFoundUNLs());
  CHECK_EQUAL("./amap.unl", resolvingPath(0, srchPath->getFoundUNLFile(0), false, true));

  EV_RefString file, path;
  CHECK(srchPath->getFoundUNL(0, file, path));
  CHECK_EQUAL("amap.unl", file);
  CHECK_EQUAL("",         resolvingPath(0, path)); // current path "."

  // check alias map object
  BaseSymbol *amap = TR_FindSymbol("AliasMap1");
  CHECK(amap);
  CHECK(amap->GetUNL());
  CHECK(amap->IsReadOnly());
  CHECK_EQUAL(1, static_cast<UNO_AliasMap *>(amap)->GetNumberOfGroups());
  CHECK_EQUAL(1, static_cast<UNO_AliasMap *>(amap)->GetGroupNumData(0));

  // check the object is not saved
  FILE *filePtr = fopen("save.uno", "w"); CHECK(filePtr);
  amap->Save(filePtr, 0);
  fseek(filePtr, 0, SEEK_END);
  CHECK_EQUAL(0, ftell(filePtr));
  fclose(filePtr);

  // set test
  amap->SetUNL(false);
  CHECK(!amap->GetUNL());
}

//-----------------------------------------------------------------------------
TEST(GetAllUNLFiles)
{
  typedef DLLSearchPath<VMemArray, EV_RefString> DLLSrchPath;
  DLLSrchPath srchPath;

  // generate loaded paths
  srchPath.generateLoadedPaths();

  // get the file names to be loaded from search paths
  EV_RefStrAry files;
  srchPath.getAllUNLFiles(".", files);
  int total = files.getTotal();
  CHECK(total > 0);

  const char *file = files[total - 1];
  CHECK(file);
  CHECK_EQUAL("./amap.unl", resolvingPath(0, file, false, true));
}

//-----------------------------------------------------------------------------
SIMPLE_RUN_ALL()
