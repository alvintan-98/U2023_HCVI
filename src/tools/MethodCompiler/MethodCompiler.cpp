////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) Trillium A Division of LTX 2005
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Shirley Techasaratoole (rajanee)
// Module:      MethodCompiler.cxx
// Created:     Aug 09, 2005
//
// Description:
//
// History:     Date           Comments
//              --------  ---  ------------------------------------------------
//              08/09/05  rst  Initial implementation by rajanee
//
////////////////////////////////////////////////////////////////////////////////

// IMPORT -- STANDARD LIBRARIES ************************************************

#include <sys/wait.h>
#include <unistd.h>
#include <signal.h>
#include <dirent.h>
#include <errno.h>
#include <stdlib.h>

// IMPORT -- LOCAL LIBRARIES ***************************************************

#define STD_STREAMS_INCLUDED
#include <MethodCompiler.hxx>
#include <CompileMethod.hxx>
#include "VirtNamePool.hxx"
#include "file/FileUtil.h"

#include <boost/filesystem.hpp>
#include <sstream>
#include <map>
#include "pstream.h"
#include "tpra/TpraDetails.h"
#include "EV_TesterName.hxx"
#include "encryption/IsEncryptedFile.h"

using namespace std;

// CONSTANT DECLARATION ********************************************************

// GLOBAL VARIABLE DECLARATION *************************************************

EV_TesterName* gtester = 0;
EV_RefString   customerDir; // Needed ??

MethodCompiler* MethodCompiler::my_mc = NULL;

const EV_RefString SYSTEM("System");
EV_RefString       ArgumentStr;

namespace bfs = boost::filesystem;

static bool handleTpraFile(const int argc, const char* argv[])
{
    bfs::path path;
    for (int idx = 1; idx < argc; ++idx)
    {
        if (strcmp(argv[idx], "-notpra") == 0)
            return false;

        if (strcmp(argv[idx], "-f") == 0 && idx + 1 < argc && argv[idx + 1][0] != '-')
        {
            path = argv[idx + 1];
            if (!bfs::exists(path) || path.extension() != ".una")
                return false;
        }
    }

    if (path.empty())
        return false;

    // invalid .tpra or .tpra has the same release as the current
    UTL::TPRA::TpraDetails info(path.string());
    if (!info.Valid() || (info.GetVersion() == LTXC::Cosmos::FileUtil::getTargetName() && info.GetBuildNumber() == LTXC::Cosmos::FileUtil::getBuildNumber()))
        return false;

    // Set the TPRA file var so Unison in Containers can know about the TPRA context
    auto tpra_path = path;
    tpra_path.replace_extension("tpra");
    setenv("LTXC_TPRA_FILE", tpra_path.c_str(), 1);

    // get new executable path
    string exePath = "/opt/ltx/releases/" + info.GetVersion();
    if (!info.GetBuildNumber().empty())
        exePath += "/updates/" + info.GetBuildNumber();
    std::string cutomerDir = exePath + "/" + LTXC::Cosmos::FileUtil::getArchName();
    exePath                = cutomerDir + "/bin/MethodCompiler";
    if (!bfs::exists(exePath))
        return false;

    // build command with the same arguments
    std::ostringstream ostrm;
    ostrm << exePath;
    for (int idx = 1; idx < argc; ++idx)
        ostrm << " " << argv[idx];

    // Set customer dir for older MethodCompilers that don't set it
    setenv("CUSTOMER_DIR", cutomerDir.c_str(), 1);

    // execute command
    system(ostrm.str().c_str());

    return true;
}

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
int main(const int argc, const char* argv[])
{
    // start MethodCompiler using release in .tpra if different
    if (handleTpraFile(argc, argv))
        return 0;

    setenv("CUSTOMER_DIR", LTXC::Cosmos::FileUtil::getArchPath().c_str(), 1);

    Argument args(argc, argv);

    std::string const& unaPath = args.getUnaPath();

    // if test program is a protected program, the user should not be allowed to compile files
    if (stgcore::Encryption::IsEncryptedFile(unaPath))
    {
        std::cerr << "Error: Una file is encrypted. MethodCompiler does not work on encrypted Test Programs. Use TestTool to build application Library" << std::endl;
        return 1;
    }

    cout << endl
         << "********************************************************************************"
         << endl
         << "*                                                                              *"
         << endl
         << "*  "
         << EV_RefString(CENTER, 74, "FOR  COMPILING  DYNAMIC - LINKED  APPLICATION  METHODS  ONLY!!")
         << "  *"
         << endl
         << "*                                                                              *"
         << endl
         << "********************************************************************************"
         << endl;

    gtester     = new EV_TesterName(args.program(), 1, 1);
    customerDir = CompileUnderSystem::CurrentSystem().archNameReplacement(gtester->GetCustomerDir().c_str());

    // Bug: setting -d "LOCAL_FLAGS=-DDOIT" is ignored if -g is also set on the command line ??

    MethodCompiler* mc = MethodCompiler::instance(args.ltxpath(),
                                                  Argument::debug_flags(),
                                                  args.is_individual_makefile());
    if (mc == NULL)
        return 1;
    mc->add_target();
    cout << mc->getTargetTesterHeader() << endl;
    args.env_setting();

    args.readApplAsciiFile();

    // set individual_makefile if application library exists because
    // even if dll file path is same "." reference in paths could be different
    if (args.numApplications() > 0)
        mc->setIndividualMakefile(true);

    for (unsigned ii = 0; ii < args.numApplications(); ++ii)
        mc->add_application(args.applLib(ii),
                            !args.applParse(ii));

    if (args.numApplications() > 0)
    {
        mc->setSrchPath(args.srchPath());
        mc->setDfltPath(args.dfltPath());
        mc->verifyAppLibDependsOn();
    }

    mc->compileMethod();

    int failure = 0;
    if (!mc->displayStatus(cout))
        failure = 1;

    args.save();

    return failure;
}

// CLASS IMPLEMENTATION ********************************************************
MethodCompiler* MethodCompiler::instance(const char* the_ltxpath,
                                         bool        the_optimized_flags_removal,
                                         bool        the_individual_makefile)

{
    if (my_mc == NULL)
        my_mc = new MethodCompiler(the_ltxpath,
                                   the_optimized_flags_removal,
                                   the_individual_makefile);
    return my_mc;
}

//------------------------------------------------------------------------------
MethodCompiler::MethodCompiler(const char* the_ltxpath,
                               bool        the_optimized_flags_removal,
                               bool        the_individual_makefile)
    : my_ltxpath(the_ltxpath)
    , my_debug_flags(the_optimized_flags_removal)
    , my_individual_makefile(the_individual_makefile)
    , my_statuses()
    , my_compiled()
    , my_maxSysString(SYSTEM.length())
    , my_appl()
    , my_srchPathLoaded(false)
{
}

//------------------------------------------------------------------------------

namespace {
    std::vector<LTXC::AppLibBuilder::LibraryData> buildLibData(MethodCompiler& comp, std::map<std::string, CompiledStatus*>& libStatus)
    {
        std::vector<LTXC::AppLibBuilder::LibraryData> ret;

        int numCompiled = comp.num_compiled();
        ret.reserve(numCompiled);

        for (int it = 0; it < numCompiled; ++it)
        {
            auto* compile = comp.compileStatus(it);
            if (!compile)
                continue;

            // Build up dependency info
            EVSOStatus::ErrorType err;
            char                  msg[512];
            EVSOStatus*           status = compile->setApplDependsOnInfo(Argument::toCompileAll(), err, msg);
            if (status)
            { // error
                comp.displayMethodsSem(status, err, msg);
                continue;
            }

            compile->updateMakefile(comp.debug_flags(), NULL, Argument::toCompileAll(), Argument::saveTmpFile());

            auto* appLib = compile->evsoStatus(0)->application();
            if (!appLib)
                continue;

            if (appLib->isLinkOnlyLib())
                continue;

            libStatus[appLib->getLibraryName()] = compile;

            LTXC::AppLibBuilder::LibraryData data {};
            data.name    = appLib->getLibraryName();
            data.baseCmd = appLib->generateLibraryCommand(NULL, "$(MAKE)", false);

            int numDepends = compile->numApplDependsOn();
            data.dependencies.reserve(numDepends);

            for (int jt = 0; jt < numDepends; ++jt)
            {
                auto* dep = compile->applDependsOn(jt);
                if (!dep)
                    continue;
                if (dep->isLinkOnlyLib())
                    continue;

                data.dependencies.push_back(dep->getLibraryName());
            }
            ret.push_back(std::move(data));
        }
        return ret;
    }

    struct ProcessApplibBuild
    {
        void operator()(std::string const& cmd) const
        {
            // Read in up to 1024 bytes at a time from the combined stdout+stderr
            // Output it to std::cout and strm until EOF is seen
            // We do the redirect of stderr to stdout (2>&1) so that we can guarantee things
            // get printed to std::cout in the right order.
            // Sleep to not eat CPU

            redi::ipstream child(cmd + " 2>&1", redi::pstreams::pstdout);

            char              buf[1024];
            std::stringstream strm;
            std::streamsize   n;
            while (1)
            {
                while ((n = child.out().readsome(buf, sizeof(buf))) > 0)
                {
                    std::cout.write(buf, n).flush();
                    strm.write(buf, n);
                }
                if (child.eof())
                    break;

                usleep(100000);
            }
            strm.flush();

            // Search errors from the command output out of the strm
            std::vector<std::string> failedLibs = LTXC::AppLibBuilder::GetFailedLibraries(strm.str());
            for (auto itr = failedLibs.begin(); itr != failedLibs.end(); ++itr)
            {
                auto fitr = libStatus.find(*itr);
                if (fitr != libStatus.end())
                    fitr->second->update_error(EVSOStatus::Failure);
            }
        }

        std::map<std::string, CompiledStatus*> libStatus;
    };
}

void MethodCompiler::compileMethod()
{
    EnVisionSetup setup(gtester->GetTarget().c_str(), gtester->GetCustomerDir().c_str(), my_ltxpath,
                        CompileUnderSystem::SystemSubdir(CompileUnderSystem::CurrentSystem()).getSafeString());

    setup.env_setting("FX1");
    Source_Selection::update_TESTER_TYPE();

    ProcessApplibBuild builder;
    auto               libs = buildLibData(*this, builder.libStatus);
    try
    {
        LTXC::AppLibBuilder::Build(libs, Argument::toCompileAll(), builder);
    }
    catch (std::exception& ex)
    {
        std::cerr << "Error: " << ex.what() << ". Aborting." << std::endl;
    }
}

//------------------------------------------------------------------------------
void MethodCompiler::systemHeader(EVRStrKeeper& the_keeper) const
{
    EV_RefString req(CENTER, 3, "X");
    EV_RefString sys(LEFT, my_maxSysString, gtester->GetArchName().c_str());
    the_keeper.add_pointer_address(new EV_RefString("  " + req + SPACE + sys + "  "), true);
}


//------------------------------------------------------------------------------
EV_RefString MethodCompiler::getTgtTstOnSysAry(const EVRStrKeeper& the_keeper,
                                               int                 the_tstLen,
                                               int                 the_osLength) const
{
    EV_RefString header;

    EV_RefString sys(*(the_keeper[0]));
    if (sys.hasString())
        header += (EOLINE + sys + EV_RefString(LEFT, the_osLength, gtester->GetTarget().c_str()));

    return header;
}


//------------------------------------------------------------------------------
EV_RefString MethodCompiler::getTargetTesterHeader(void) const
{
    static EV_RefString header;
    if (!header.isEmpty())
        return header;

    EV_RefString head("      " + EV_RefString(CENTER, my_maxSysString, SYSTEM) + "  ");
    EV_RefString line("  ~~~ " + EV_RefString(my_maxSysString, "~") + "  ");

    EV_RefString osrev(CENTER, 20, "OS Revision");
    EV_RefString osline(osrev.length(), '~');

    EV_RefString tstline(5, '~');

    EV_RefString blank(SPACE);

    head += osrev + blank;
    line += osline + blank;

    EVRStrKeeper strKpr;
    systemHeader(strKpr);

    header = EOLINE + head + EOLINE + line;
    header += getTgtTstOnSysAry(strKpr, tstline.length(), 100 /* osrev.length() */);
    header += EOLINE;
    return header;
}


//------------------------------------------------------------------------------
bool MethodCompiler::displayStatusResult4Target(ostream&            os,
                                                bool                the_hdrDisplay,
                                                const EV_RefString& the_header,
                                                unsigned            the_numTst,
                                                const EV_RefString& the_string,
                                                bool                the_system) const
{
    if (the_hdrDisplay)
        os << the_header << endl
           << endl;

    EV_RefString sys(CENTER, my_maxSysString, (the_system ? SYSTEM : EMPTY));
    os << "    OS Revision: " << gtester->GetTarget() << endl
       << EVSOStatus::getHeaderString(the_numTst, false, sys) << endl
       << EVSOStatus::getHeaderString(the_numTst, true, sys) << endl
       << the_string << endl;
    return true;
}

//------------------------------------------------------------------------------
bool MethodCompiler::displayStatusFailure(ostream& os,
                                          bool**   the_displayed) const
{
    int          totalSts = num_status();
    bool         failure  = false;
    EV_RefString str;

    for (int ss = 0; ss < totalSts; ss++)
        if (EVSOStatus::isAllTgtError(evsoStatus(ss)->get_error()))
        {
            failure = true;
            str += evsoStatus(ss)->displayStatus();
            the_displayed[0][ss] = true;
        }

    EV_RefString fail("  Unable to compile the following Dynamic-Linked Method Library files: ");
    if (failure)
        os << fail << endl
           << endl
           << EVSOStatus::getHeaderString(1) << endl
           << EVSOStatus::getHeaderString(1, true) << endl
           << str << endl;

    unsigned totalTst = 1;
    {
        str = NULL;
        {
            for (int ii = 0; ii < totalSts; ii++)
            {
                EV_RefString rst
                    = evsoStatus(ii)->displayCompileStatus(true,
                                                           EV_RefString(CENTER, my_maxSysString,
                                                                        gtester->GetArchName().c_str()));
                str += rst;
                if (!rst.isEmpty())
                    the_displayed[0][ii] = true;
            }
        }

        unsigned numTst = 1;
        if (numTst > totalTst)
            numTst = totalTst;
        if (!str.isEmpty())
            failure = displayStatusResult4Target(os, !failure, fail, numTst,
                                                 str, true);
    }

    return failure;
}

//------------------------------------------------------------------------------
bool MethodCompiler::displayStatus(ostream& os) const
{
    if (num_status() <= 0)
        return true;
    os << endl
       << "================================================================================"
       << endl
       << endl
       << getTargetTesterHeader() << endl
       << "  Dynamic-Linked Method Library files requested:" << endl;

    int      totalSts = num_status();
    unsigned totalTst = 1;

    bool** evsoDisplayed = new bool*[1];

    evsoDisplayed[0] = new bool[totalSts];
    memset(evsoDisplayed[0], 0, sizeof(bool) * totalSts);

    for (int jj = 0; jj < totalSts; jj++)
    {
        const EVSOStatus* ss = evsoStatus(jj);
        const EV_DLLAppl* aa = ss->application();
        EV_RefString      file;
        if (aa)
        {
            if (ss->get_error() == EVSOStatus::SkipCmpl)
                continue;
            file = aa->getLibraryNameFullname();
        }
        os << "    " << file << endl;
    }
    os << endl;

    if (!displayStatusFailure(os, evsoDisplayed))
    {
        os << "  Successfully compiled all the Dynamic-Linked Method "
           << "Library files." << endl
           << endl;

        if (evsoDisplayed[0])
            delete[] evsoDisplayed[0];
        delete[] evsoDisplayed;


        return true;
    }

    EV_RefString fail("  The following Dynamic-Linked Method Library files are compiled successfully: ");
    bool         header = false;

    {
        EV_RefString str;

        {
            for (int ii = 0; ii < totalSts; ii++)
                if (!evsoDisplayed[0][ii])
                    str += evsoStatus(ii)->displayCompileStatus(false,
                                                                EV_RefString(CENTER, my_maxSysString,
                                                                             gtester->GetArchName().c_str()));
        }

        unsigned numTst = 1;
        if (numTst > totalTst)
            numTst = totalTst;
        if (!str.isEmpty())
            displayStatusResult4Target(os, !header, fail, numTst, str, true);
    }
    os << endl;

    // spr:161388 - Klocwork (RNPD.DEREF)
    // if( evsoDisplayed )
    //{
    if (evsoDisplayed[0])
        delete[] evsoDisplayed[0];
    delete[] evsoDisplayed;
    //}
    return false;
}

//------------------------------------------------------------------------------
void MethodCompiler::displayHeader4Method(const char* the_path,
                                          bool        the_individual_method,
                                          const char* the_evso) const

{
    cout << endl
         << "================================================================================"
         << endl
         << endl
         << "Dynamic Link Test Methods:" << endl
         << "  Directory = " << (the_path ? the_path : "") << endl;

    if (the_individual_method && the_evso)
        cout << "  Filename  = " << the_evso << endl;

    cout << endl
         << "  with the following "
         << (the_individual_method ? "source codes:" : "methods:")
         << endl
         << endl;
}


//------------------------------------------------------------------------------
void MethodCompiler::displayMethodsA(const EV_DLLAppl* the_method) const
{
    if (the_method == NULL)
        return;

    displayHeader4Method(the_method->getLibraryPathFullname(), true,
                         the_method->getLibraryName());
    for (unsigned ii = 0; ii < the_method->getNumSourceFiles(); ii++)
        cout << "          " << the_method->getSourceFile(ii) << endl;

    cout << endl;
}


//------------------------------------------------------------------------------
void MethodCompiler::displayMethodsSem(const EVSOStatus*     the_status,
                                       EVSOStatus::ErrorType the_err,
                                       const char*           msg) const
{
    if (the_status == NULL)
        return;

    const EV_DLLAppl* application = the_status->application();
    if (application)
        displayMethodsA(application);

    if (EVSOStatus::hasError(the_err))
        cout << "ERROR!!!!" << endl
             << the_status->getErrorResult() << (msg ? msg : "") << endl;
}

//------------------------------------------------------------------------------
CompiledStatus* MethodCompiler::lookupStatus(const EV_RefString& the_path)
{
    if (my_individual_makefile)
        return NULL;
    for (int ii = 0; ii <= my_compiled.get_last(); ii++)
        if (my_compiled[ii]->path() == the_path)
            return my_compiled[ii];
    return NULL;
}

//------------------------------------------------------------------------------
void MethodCompiler::add_target()
{
    if (gtester->GetTarget().empty())
        return;

    EV_RefString cd(CompileUnderSystem::CurrentSystem().archNameReplacement(gtester->GetCustomerDir().c_str()));
    if (access(cd, X_OK) == 0)
    {
        systemLookupNadd();
    }
}


//------------------------------------------------------------------------------
void MethodCompiler::systemLookupNadd()
{
    EV_RefString arch(gtester->GetArchName().c_str());
    if (arch.length() > my_maxSysString)
        my_maxSysString = arch.length();
}


//------------------------------------------------------------------------------
int MethodCompiler::add_application(const EV_DLLAppl& the_appl,
                                    bool              the_syntaxError)
{
    CompiledStatus* compiled = NULL;

    int         pos = my_appl.add(the_appl);
    EV_DLLAppl& dll = my_appl[pos - 1];
    dll.update_status();

    EVSOStatus*           status = new EVSOStatus(&dll);
    EVSOStatus::ErrorType err    = EVSOStatus::UnknownError;
    if (the_syntaxError)
        err = status->change_status(EVSOStatus::SyntaxErr);
    else
        err = status->update_status();

    int loc = my_statuses.add_pointer_address(status, true);

    // (err != EVSOStatus::NoMakefile || !status->ignoreNoMakefile())) below checks
    // if no write permission for makefile and no source file and the library file
    // is newer than all dependsOn unso files to skip compile without any errors.
    // it's still added to the compile list as SkipCmp for dependency checking.
    // this is for TI which links multiple standard unso files to keep them
    // as one component and put the write protection.

    if (EVSOStatus::hasError(err) && err != EVSOStatus::SkipCmpl && (err != EVSOStatus::NoMakefile || !status->ignoreNoMakefile()))
        displayMethodsSem(status, err);
    else
    {
        EV_RefString path(dll.getLibraryPathFullname());
        compiled = lookupStatus(path);
        if (compiled == NULL)
        {
            compiled = new CompiledStatus(path);
            my_compiled.add_pointer_address(compiled, true);
        }

        compiled->add(status);
    }

    return loc;
}

//------------------------------------------------------------------------------
EV_DLLAppl* MethodCompiler::findAppLib(const char* name) const
{
    int numCompiled = num_compiled();
    for (int idx = 0; idx < numCompiled; ++idx)
    {
        const CompiledStatus* compile = my_compiled[idx];
        if (!compile)
            continue;

        int numAppLibs = compile->num_applications();
        for (int num = 0; num < numAppLibs; ++num)
        {
            const EV_DLLAppl* appl = compile->application(num);
            if (appl && strcmp(name, appl->getLibraryName()) == 0) // found
                return const_cast<EV_DLLAppl*>(appl);
        }
    }

    return 0;
}

//------------------------------------------------------------------------------
CompiledStatus* MethodCompiler::findCompiledStatus(const EV_DLLAppl* appl)
{
    if (!appl)
        return 0;

    int numCompiled = num_compiled();
    for (int idx = 0; idx < numCompiled; ++idx)
    {
        CompiledStatus* compile = my_compiled[idx];
        if (!compile)
            continue;

        int numAppLibs = compile->num_applications();
        for (int num = 0; num < numAppLibs; ++num)
        {
            if (appl == compile->application(num)) // found
                return compile;
        }
    }

    return 0;
}

//------------------------------------------------------------------------------
EV_RefString MethodCompiler::getFromSrchPath(const char* unsoFile, const EV_DLLAppl* appl)
{
    // first load search paths if not loaded
    if (!my_srchPathLoaded)
    {
        // find all search paths
        my_srchPath.generateLoadedPaths();

        // get the file names to be loaded from search paths
        EV_RefStrAry filenames;
        my_srchPath.installLibraries(my_dfltPath, &filenames);

        // add files to the found list of search path
        unsigned numFiles = filenames.getTotal();
        for (int idx = 0; idx < numFiles; ++idx)
        {
            const char*         filename  = filenames[idx];
            SearchPathLibStatus libStatus = Lib_Undefined;
            if (findAppLib(EV_DLLAppl::getAppLibName(filename)))
                libStatus = Lib_DupInAppLib; // the same name appl library exists
            else if (my_srchPath.getFoundLibIndex(filename, false) >= 0)
                libStatus = Lib_DupInSrchPath; // the same name file found in search paths
            else if (!EV_DLLAppl::validVersion(filename))
                libStatus = Lib_InvalidVer; // invalid unison lib version
            else
                // cannot check the Lib_FailToLoad case due to undefined symbol errors
                // during dlopen() since MethodCompiler doesn't use shared memory
                libStatus = Lib_Loaded;

            my_srchPath.addFoundLib(filename, libStatus);
        }
        my_srchPathLoaded = true;
    }

    int index = my_srchPath.getFoundLibIndex(unsoFile);
    if (index >= 0)
        return my_srchPath.getFoundLibFile(index);

    EV_RefString ret(appl->locateDependsOn(unsoFile, my_srchPath).c_str());
    return ret;
}

//------------------------------------------------------------------------------
void MethodCompiler::getSrchLibError(const char* unsoFile, char* msg) const
{
    int index = my_srchPath.getFoundLibIndex(unsoFile, false);
    if (index >= 0)
    {
        switch (my_srchPath.getFoundLibStatus(index))
        {
        case Lib_DupInAppLib:
            sprintf(msg, "No '%s' from search paths. It's found but not loaded "
                         "because of the same name ApplicationLibrary.\n"
                         "     AppLib   : %s\n     NotLoaded: %s",
                    unsoFile, EV_DLLAppl::getAppLibName(unsoFile).getSafeString(),
                    my_srchPath.getFoundLibFile(index));
            break;

        case Lib_InvalidVer:
            sprintf(msg, "No '%s' from search paths. It's found but not loaded "
                         "because of the invalid Unison version.\n     Not Loaded: %s",
                    unsoFile, my_srchPath.getFoundLibFile(index));
            break;

        default:
            index = -1;
            break;
        }
    }

    if (index < 0)
    {
        EV_RefString paths;
        int          numPaths = my_srchPath.numLoadedPaths();
        paths.sprintf("Found %d search paths:%s", numPaths, (numPaths == 0 ? "\n" : ""));
        for (int idx = 0; idx < numPaths; ++idx)
            paths += "\n      " + my_srchPath.getLoadedPath(idx);

        sprintf(msg, "Cannot find the library file '%s' in search paths. %s",
                unsoFile, paths.getSafeString());
    }
}

//------------------------------------------------------------------------------
void MethodCompiler::verifyAppLibDependsOn()
{
    char                  msg[2048];
    EVSOStatus::ErrorType err;
    int                   numCompiled = num_compiled();

    // first check all depends on names are found
    for (int idx = 0; idx < numCompiled; ++idx)
    {
        CompiledStatus* compile = my_compiled[idx];
        if (compile)
        {
            EVSOStatus* status = compile->verifyApplDependsOnNames(err, msg);
            if (status) // error
                displayMethodsSem(status, err, msg);
        }
    }

    // check for circular dependency and also build valid app lib list
    for (int idx = 0; idx < numCompiled; ++idx)
    {
        CompiledStatus* compile = my_compiled[idx];
        if (compile)
        {
            EVSOStatus* status = compile->verifyApplCircularDep(err, msg);
            if (status) // error
                displayMethodsSem(status, err, msg);
        }
    }
}
