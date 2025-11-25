////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) Cohu Corporation
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Julie Techasaratoole (juliet)
// Module:      Utilities.cpp
// Created:     Jun 04, 2007
//
// Description:
//
// History:
//   Date           Comments
// --------  ---  --------------------------------------------------------------
// 06/04/07   jt   Initial implementation by juliet
// 07/05/07   jt   Add utilities for overlaying a utso and for hardware unit
//                 test
// 12/16/09        Russ P. SPR127450, SPR127518, SPR127519
//
// 10/08/2010      amartiro SPR130508 Support of Performance Unit Tests in
//                 UT Framework (-put)
// 10/08/2010      JEP SPR181267 updated UTStopSimulator to correct syntax so
//		   that SQA doesn't see errors do to system process
////////////////////////////////////////////////////////////////////////////////

#include <dirent.h>
#include <filesystem>
#include <iostream>
#include <pwd.h>
#include <sstream>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <vector>

// Internal Libraries
#include "classlib/tester.hxx" // For DefaultTesterName()
#include "dev/unit_test/UTL_UnitTestUtilities.h"
#include "dev/unit_test_plus_plus/TestReporterStdout.h"
#include <UTLErrorHandlerSA.hxx>
#include <unit_test/UnitTest++.h>

// stgcore libraries
#include "UTStateCallback.h"
#include "UTStreamCallback.h"
#include "comm_utils/ProcessInfo.h"
#include "uxi/UxiManager.h"

using namespace std;
using namespace LTXC;
using namespace LTXC::Uxi;
namespace fs = std::filesystem;

namespace
{
    const int DEFAULT_INT_VALUE = -100;
    const char* SPACE = " ";
    const char* SLASH = "/";
    const char* DEFAULT_USER_NAME = "SQA";
    std::string HOST_NAME;
    std::string const SIM_SUFFIX = "_sim";
    bool PUTRunTestPassRval = true;
    const int SAMPLE_SIZE = 32;
    const std::string UNIT_TEST_SYNCHRO_DIR = std::string(std::string(getenv("HOME") ? getenv("HOME") : "/tmp") + "/synchro_sim");
    stgcore::CommUtils::ProcessInfo::ExecuteResults developerProcInfo;

    int UTSystemCall(const string& command)
    {
        if (command.empty())
            return 0;
        static string BEG_TCSH("/bin/tcsh -c \"");
        static string END_TCSH("\"");
        string comm(BEG_TCSH + command + END_TCSH);
        return system(comm.c_str());
    }

    class UTSystemTestArgs
    {
    public:
        UTSystemTestArgs();
        ~UTSystemTestArgs();

        int ProcessArgs(int argc, char** argv, const char* filename, const char* utsoFilename = NULL, int bin = DEFAULT_INT_VALUE);

        const string& Build() const
        {
            return build;
        }
        const string& PathToCadence() const
        {
            return pathToCadence;
        }
        const string& Path() const
        {
            return path;
        }
        const string& Program() const
        {
            return program;
        }
        const string& GetAdapterBoardName() const
        {
            return adapterBoardParam;
        }
        const bool GetNoneInstanced() const
        {
            return nonInstancedParam;
        }
        const string& Utso() const
        {
            return utso;
        }
        const string& FullSimName() const
        {
            return fullSimName;
        }
        const string& SimName() const
        {
            return simName;
        }
        bool PreexistingSim() const
        {
            return preexistingSim;
        }
        const string& EimProc() const
        {
            // Maybe deprecated
            return eimProc;
        }
        const string& Home() const
        {
            return home;
        }
        const string& Config() const
        {
            return config_suffix;
        }
        int SimTimeout() const
        {
            return simTimeout;
        }
        int LoadTimeout() const
        {
            return loadTimeout;
        }
        int UnloadTimeout() const
        {
            return unloadTimeout;
        }
        int RunTimeout() const
        {
            return runTimeout;
        }
        int ExpectedBin() const
        {
            return expectedBin;
        }
        int NumRuns() const
        {
            return numRuns;
        }
        int EnableHCOVI() const
        {
            return enableHCOVI;
        }
        int Diag() const
        {
            return diag;
        }
        int TPFusion() const
        {
            return tpFusion;
        }

        bool Verbose() const
        {
            return verbose;
        }
        bool Put() const
        {
            return (putMeasurements || putValidate);
        }
        bool PutMeasurements() const
        {
            return putMeasurements;
        }
        bool PutValidate() const
        {
            return putValidate;
        }
        bool PUTOverrideFails() const
        {
            return putOverrideFails;
        }
        void SetPutValidate(bool isPut)
        {
            putValidate = isPut;
        }
        void SetPutMeasurements(bool isPut)
        {
            putMeasurements = isPut;
        }
        bool isSim() const
        {
            return m_bSim;
        }

        bool isNoKill() const
        {
            return noKill;
        }
        bool isNoRestart() const
        {
            return noRestart;
        }
        bool isKillOnly() const
        {
            return killOnly;
        }
        int GetQAFPid() const
        {
            return qafPid;
        }
        void SetTCID(int id)
        {
            tcid = id;
        }

        void PrintSystemTestArgs(ostream& os = cout) const;

    private:
        string pathToCadence;
        string path;
        string program;
        string adapterBoardParam;
        bool nonInstancedParam;
        string utso;
        string build;
        string fullSimName;
        string simName;
        string eimProc;
        string home;
        string config_suffix;
        int expectedBin;
        int numRuns;
        int simTimeout;
        int loadTimeout;
        int unloadTimeout;
        int runTimeout;
        int saveTimeout;
        int enableHCOVI;
        int diag;
        bool preexistingSim;
        int tpFusion;
        int tcid;
        bool verbose;
        bool putMeasurements;  // Performance Unit Test output measurements
        bool putValidate;      // Performance Unit Test do validation
        bool putOverrideFails; // Keep going even if there is a fail in the initial
                               // runs
        bool m_bSim;
        bool noKill;
        bool noRestart;
        bool killOnly;
        int qafPid;
    };

    //------------------------------------------------------------------------------
    UTSystemTestArgs::UTSystemTestArgs()
    : pathToCadence()
    , path()
    , program()
    , adapterBoardParam()
    , nonInstancedParam(false)
    , utso()
    , build()
    , fullSimName()
    , simName()
    , eimProc()
    , home(getenv("HOME"))
    , config_suffix()
    , expectedBin(DEFAULT_INT_VALUE)
    , numRuns(1)
    , simTimeout(DEFAULT_INT_VALUE)
    , loadTimeout(DEFAULT_INT_VALUE)
    , unloadTimeout(DEFAULT_INT_VALUE)
    , runTimeout(DEFAULT_INT_VALUE)
    , saveTimeout(DEFAULT_INT_VALUE)
    , enableHCOVI(0)
    , diag(0)
    , tpFusion(0)
    , tcid(0)
    , verbose(false)
    , putValidate(false)
    , putMeasurements(false)
    , putOverrideFails(false)
    , m_bSim(false)
    , preexistingSim(false)
    , noKill(false)
    , noRestart(false)
    , killOnly(false)
    , qafPid(-1)
    {
    }

    //------------------------------------------------------------------------------
    UTSystemTestArgs::~UTSystemTestArgs()
    {
    }

    //------------------------------------------------------------------------------
    int UTSystemTestArgs::ProcessArgs(int argc, char** argv, const char* filename, const char* utsoFilename, int bin)
    {
        int status = 0;

        if (filename && filename[0])
        {
            program = filename;
            size_t at = program.find_last_of('/');
            if (at == string::npos)
                path = ".";
            else
            {
                path.assign(program, 0, at);
                program.erase(0, at + 1);
            }
        }

        for (int ii = 1; ii < argc; ii++)
        {
            if (strcmp(argv[ii], "-target") == 0)
            {
                ii++;
                build = argv[ii];
            }
            else if (strcmp(argv[ii], "-sim") == 0)
            {
                ii++;
                simName = argv[ii];
                preexistingSim = true;
                m_bSim = true;
            }
            else if (strcmp(argv[ii], "-program") == 0)
            {
                ii++;
                program = argv[ii];
                int at = program.find_last_of('/');
                if (at == string::npos)
                {
                    path = ".";
                }
                path.assign(program, 0, at);
                program.erase(0, at + 1);
            }
            else if (strcmp(argv[ii], "-adapterBoard") == 0)
            {
                ii++;
                adapterBoardParam = argv[ii];
            }
            else if (strcmp(argv[ii], "-nonInstanced") == 0)
            {
                ii++;
                nonInstancedParam = true;
            }
            else if (strcmp(argv[ii], "-bin") == 0)
            {
                ii++;
                expectedBin = atoi(argv[ii]);
            }
            else if (strcmp(argv[ii], "-runs") == 0)
            {
                ii++;
                numRuns = atoi(argv[ii]);
            }
            else if (strcmp(argv[ii], "-simtimeout") == 0)
            {
                ii++;
                simTimeout = atoi(argv[ii]);
            }
            else if (strcmp(argv[ii], "-loadtimeout") == 0)
            {
                ii++;
                loadTimeout = atoi(argv[ii]);
            }
            else if (strcmp(argv[ii], "-unloadtimeout") == 0)
            {
                ii++;
                unloadTimeout = atoi(argv[ii]);
            }
            else if (strcmp(argv[ii], "-runtimeout") == 0)
            {
                ii++;
                runTimeout = atoi(argv[ii]);
            }
            else if (strcmp(argv[ii], "-savetimeout") == 0)
            {
                ii++;
                saveTimeout = atoi(argv[ii]);
            }
            else if (strcmp(argv[ii], "-put") == 0)
            { // default put behavior, validation only
                putValidate = true;
                putMeasurements = false;
            }
            else if (strcmp(argv[ii], "-putValidate") == 0)
            { // put validation only
                putValidate = true;
                putMeasurements = false;
            }
            else if (strcmp(argv[ii], "-putAll") == 0)
            { // put validation and output measurements
                putValidate = true;
                putMeasurements = true;
            }
            else if (strcmp(argv[ii], "-putMeasure") == 0)
            { // put output measurements only
                putValidate = false;
                putMeasurements = true;
            }
            else if (strcmp(argv[ii], "-putOverrideFails") == 0)
            { // put output measurements only
                putOverrideFails = true;
            }
            else if (strcmp(argv[ii], "-isSim") == 0)
            {
                m_bSim = true;
            }
            else if (strcmp(argv[ii], "-hcovi") == 0)
            {
                enableHCOVI = 1;
            }
            else if (strcmp(argv[ii], "-diag") == 0)
            {
                diag = 1;
            }
            else if (strcmp(argv[ii], "-seim") == 0)
            {
                eimProc = argv[ii];
            }
            else if (strcmp(argv[ii], "-verbose") == 0)
            {
                verbose = true;
            }
            else if (strcmp(argv[ii], "-nokill") == 0)
            {
                noKill = true;
            }
            else if (strcmp(argv[ii], "-killonly") == 0)
            {
                killOnly = true;
            }
            else if (strcmp(argv[ii], "-norestart") == 0)
            {
                noRestart = true;
            }
            else if (strcmp(argv[ii], "-config") == 0)
            {
                ii++;
                config_suffix = argv[ii];
            }
            else if (strcmp(argv[ii], "-qafpid") == 0)
            {
                ii++;
                qafPid = atoi(argv[ii]);
            }
        }

        // utso is full path
        // 12/15/08, diana - tr_sp stores the sim name in a fixed buffer of size 40.
        // So I shortened "_unit_test_" below to "_ut_" to get the sim name within
        // that.
        char host[HOST_NAME_MAX];
        gethostname(host, sizeof(host));
        stringstream ss_buf;
        if (qafPid >= 0)
            ss_buf << qafPid; // we use this so simulator tracks parent QAF and thus
                              // it can be found by the next ut called
        else
            ss_buf << (int)getpid();
        char buf_passw[1024];
        int rc;
        struct passwd password;
        struct passwd* pwd;

        rc = getpwuid_r(getuid(), &password, buf_passw, 1024, &pwd);

        if (pwd == NULL)
        {
            if (rc != 0)
                errno = rc;
        }

        HOST_NAME = (pwd->pw_name != nullptr ? pwd->pw_name : ""); // getlogin(); // The QA Framework (qaf) spawns the unit
                                                                   // test without a controlling tty, so getlogin() fails.
                                                                   // Need to supply dummy name.

        fullSimName = (!HOST_NAME.empty()) ? HOST_NAME : DEFAULT_USER_NAME;
        fullSimName += "_" + simName + SIM_SUFFIX;

        char* str = getenv("TARGET_NAME");
        if (str && str[0])
            build = str;

        if (utsoFilename && utsoFilename[0])
        {
            utso = utsoFilename;
            size_t at = utso.find_last_of('/');
            if (at == string::npos)
                utso = path + SLASH + utsoFilename;
        }

        if (build.empty())
            status = 1;
        if (status == 0)
        {
            str = getenv("ARCH_NAME");
            if (!str)
                pathToCadence = "/opt/ltx/releases/" + build + SLASH + "i686_linux";
            else
                pathToCadence = "/opt/ltx/releases/" + build + SLASH + str;
            if (access(pathToCadence.c_str(), F_OK) != 0)
                status = 3;
        }

        if (status != 0)
            switch (status)
            {
            case 1: cerr << "No target" << endl; exit(1);
            case 2: cerr << "No tester" << endl; exit(2);
            case 3: cerr << "Cannot access build directory: " << pathToCadence.c_str() << endl; exit(3);
            default:;
            }

        if (expectedBin == DEFAULT_INT_VALUE && bin >= 0)
            expectedBin = bin;

        if (verbose)
            PrintSystemTestArgs();
        return status;
    }

    //------------------------------------------------------------------------------
    void UTSystemTestArgs::PrintSystemTestArgs(ostream& os) const
    {
        static bool hasExecuted = false;
        if (hasExecuted)
            return;
        hasExecuted = true;

        os << "UTSystemTestArgs Member Value\n"
           << "  build = " << build.c_str() << endl
           << "  program = " << program.c_str() << endl
           << "  path = " << path.c_str() << endl
           << "  pathToCadence = " << pathToCadence.c_str() << endl
           << "  fullSimName " << fullSimName.c_str() << endl
           << "  simName = " << simName.c_str() << endl
           << "  eimProc = " << eimProc.c_str() << endl
           << "  home = " << home.c_str() << endl
           << "  expectedBin = " << expectedBin << endl
           << "  numRuns = " << numRuns << endl
           << "  loadTimeout = " << loadTimeout << endl
           << "  unloadTimeout = " << unloadTimeout << endl
           << "  runTimeout = " << runTimeout << endl
           << "  saveTimeout = " << saveTimeout << endl
           << "  enableHCOVI = " << enableHCOVI << endl
           << "  diag = " << diag << endl
           << "  tpFusion = " << tpFusion << endl
           << "  tcid = " << tcid << endl;
    }

    UTSystemTestArgs systemTestArgs;
    UnitTest::TestList binTestList;
    UnitTest::TestList putTestList;
    UnitTest::TestReporterStdout reporter;

    // copied from ProfilerControl.hxx
    enum HowType
    {
        DO_COLLECT = 0x00002000,  // Collect data for PUT validation
        DO_VALIDATE = 0x00004000, // validate PUT measurements
        DO_XML = 0x00008000,      // Output PUT measurements to XML
        DO_SUMMARY = 0x00010000   // Output AutoProfilerSummary
    };
    int Command2StringStream(const string command, stringstream& ss_buf)
    {
        if (command.empty())
            return 0;

        char buf[2048] = "";
        ss_buf.str("");

        FILE* file = popen(command.c_str(), "r");
        while (file && fgets(buf, 2048, file))
        {
            int len = strlen(buf);
            if (buf[len - 1] == '\n')
                buf[len - 1] = '\0';
            ss_buf << buf << " ";
        }
        if (file)
            pclose(file);
        return 1;
    }

    // create a singleton instance of the UxiManager
    class UxiManagerSingleton
    {
    public:
        static UxiManagerSingleton& Instance()
        {
            if (instance == nullptr)
                instance = new UxiManagerSingleton();
            return *instance;
        }

        std::string ValidateAndReturnAdapterBoard(std::string const& programName)
        {
            std::string rval = "";
            LTXC::Uxi::ProgramInstances programInstances{};
            try
            {
                programInstances = manager().workstationHost().GetProgramInstances(programName);
            }
            catch (std::exception& e)
            {
                // if we fail, then just ignore as the program may not contain any instances
            }

            std::string const& adapterBoardParam = systemTestArgs.GetAdapterBoardName();
            if (!adapterBoardParam.empty())
            {
                if (!programInstances.AdapterBoardInstance.contains(adapterBoardParam))
                {
                    std::stringstream strm;
                    strm << "Adapterboard \"" << adapterBoardParam << "\" not found in test program: " << programName;
                    throw std::runtime_error(strm.str());
                }

                rval = adapterBoardParam;
            }
            else
                rval = programInstances.DefaultAdapterBoard;

            return rval;
        }

        std::string const& GetTesterName()
        {
            return testerName;
        }

        void SetTesterName(std::string const& testerNameArg)
        {
            try
            {
                if (!testerName.empty())
                    throw std::runtime_error("Tester name already set: " + testerName);

                testerName = testerNameArg;
                uxiManager->setTesterName(testerName);
            }
            catch (std::exception&)
            {
                throw;
            }
        }

        std::string StripTesterName()
        {
            if (testerName.empty())
                return testerName;

            // remove the prefix of the tester name with HOST_NAME
            std::string rval = testerName;
            std::string const PREFIX = HOST_NAME + "_";

            size_t beginPosition = rval.find(PREFIX) + PREFIX.size();
            if (beginPosition != std::string::npos)
                rval = rval.substr(beginPosition, rval.size() - beginPosition);

            size_t endPosition = rval.find(SIM_SUFFIX);
            if (endPosition != std::string::npos)
                rval = rval.substr(0, endPosition);

            return rval;
        }

        UxiManager& manager()
        {
            return *uxiManager;
        }

        bool isHardware;

    private:
        UxiManagerSingleton()
        : testerName("")
        , isHardware(false)
        {
            uxiManager = std::unique_ptr<LTXC::Uxi::UxiManager>(new LTXC::Uxi::UxiManager("", nullptr, nullptr, nullptr));
            stateCallback = std::make_shared<UTStateCallback>();
            uxiManager->setStateCallback(stateCallback);
            streamCallback = std::make_shared<UTStreamCallback>();
            uxiManager->setStreamCallback(streamCallback);
        }

        static UxiManagerSingleton*             instance;
        std::unique_ptr<LTXC::Uxi::UxiManager>  uxiManager;
        std::shared_ptr<UTStateCallback>        stateCallback;
        std::shared_ptr<UTStreamCallback>       streamCallback;
        std::string                             testerName;
    };

    UxiManagerSingleton* UxiManagerSingleton::instance = nullptr;
    auto& managerInstance = UxiManagerSingleton::Instance();
} // namespace

//------------------------------------------------------------------------------
//
// Begin code added as part of SPR142425, Third Party work in UnitTest Framework
//

void SetUnitTestCheckAdvisory(bool check)
{
    UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(check);
}

int tr_main(int, char**)
{
    printf("\nUnitTest is inside tr_main -- we should not be here!!!\n");
    return 0;
}

void preExit()
{
}

//
// End code added as part of SPR142425, Third Party work in UnitTest Framework
//------------------------------------------------------------------------------

void UTSetOS()
{
    if (systemTestArgs.Verbose())
        std::cout << "UTSetOS()" << std::endl;

    string command("ls -l /opt/ltx/ltx_os | awk '{print $NF}'");
    stringstream ss_buf;
    Command2StringStream(command, ss_buf);

    const string path = systemTestArgs.PathToCadence();
    if (!ss_buf.str().empty() && (ss_buf.str().compare(0, path.length(), path) != 0))
    {
        if (systemTestArgs.Verbose())
            std::cout << "  Setting os: " << systemTestArgs.Build() << std::endl;

        string command1 = path + "/scripts/set_os";
        if (access(command1.c_str(), F_OK) != 0)
            command1 = "~sad/bin/set_os";

        command1 += SPACE + systemTestArgs.Build();
        UTSystemCall(command1);

        Command2StringStream(command, ss_buf);
        if (!ss_buf.str().empty() && (ss_buf.str().compare(0, path.length(), path) != 0))
        {
            cerr << "Error: could not run set_os " << path << endl;
            return;
        }
    }

    return;
}

//==============================================================================
std::string UTFindBuildNums(std::vector<int>& buildnums)
{
    std::string path = systemTestArgs.Path();
    std::string build = systemTestArgs.Build();
    std::string update_dir;
    if (path.size() < 1)
    {
        if (build.size() > 0)
            update_dir = "/opt/ltx/releases/" + build + "/updates";
    }
    else
    {
        auto loc = path.find("/updates/");
        if (loc != std::string::npos)
            update_dir = path.substr(0, loc + strlen("/updates"));
    }
    if (update_dir.size() > 0)
    {
        DIR* dir1 = opendir(update_dir.c_str());
        if (dir1 != NULL)
        {
            struct dirent* dp1;
            while ((dp1 = readdir(dir1)) != NULL)
            {
                if ((dp1->d_type == DT_DIR) || (dp1->d_type == DT_LNK))
                {
                    std::string dname = dp1->d_name;
                    if ((dname.size() == 6) && isdigit(dname[0]) && isdigit(dname[5]))
                        buildnums.push_back(int(atol(dname.c_str())));
                }
            }
        }
    }
    return buildnums.size() > 0 ? update_dir : std::string();
}

//==============================================================================
std::string UTBN2String(int bn)
{
    std::string bn_str = std::to_string(bn);
    while (bn_str.size() < 6)
        bn_str.insert(0, "0");
    return bn_str;
}

//------------------------------------------------------------------------------
// This is used to execute another unit_test, return it's result and output.
// This was added in Deconstruction so this level could choose the buildnum
// to execute, find the correct buildnum version of another unit test, and
// run it from within the build being tested.
int UTExecBuildnumUT(int argc, char** argv, const char* UTFileToRun, int phase, int buildnum)
{
    std::string file_to_run, fullpath_prog;
    int target_buildnum = 0;
    const char* sqa_test_dir = "sqa_tests";
    // Figure out if input is correct
    if ((UTFileToRun != NULL) && (strlen(UTFileToRun) > 0))
    {
        std::string ftr = UTFileToRun;
        // See it if points to a unit test
        bool is_unit_test = false;
        int len = ftr.size();
        if (len > sizeof(".ut"))
            if (ftr.substr(len - sizeof(".ut") + 1) == ".ut")
                is_unit_test = true;
        if (is_unit_test == false)
        {
            fprintf(stdout,
                    "Error: Call to UTExecBuildnumUT with file to run not "
                    "pointing to a \".ut\" file: %s\n",
                    ftr.c_str());
            return 1;
        }
        if (ftr[0] == '/') // full path specified
        {
            auto loc = ftr.find("/updates/");
            if (loc != std::string::npos)
            {
                std::string sub1 = ftr.substr(loc + strlen("/updates/"));
                auto loc2 = sub1.find("/");
                if ((sub1.size() > 6) && isdigit(sub1[0]) && isdigit(sub1[5]) && (loc2 >= 6))
                {
                    std::string sub2 = sub1.substr(loc2 + 1);
                    if ((sub2.size() > strlen(sqa_test_dir)) && (sub2.substr(0, strlen(sqa_test_dir)) == sqa_test_dir))
                    {
                        target_buildnum = atol(sub1.substr(0, loc).c_str());
                        file_to_run = sub2;
                        fullpath_prog = ftr;
                    }
                }
            }
        }
        else
        {
            if ((ftr.size() > strlen(sqa_test_dir)) && (ftr.substr(0, strlen(sqa_test_dir)) == sqa_test_dir))
                file_to_run = ftr;
        }
        if (file_to_run.empty())
        {
            fprintf(stdout,
                    "Error. Invalid file to run: %s\nShould be relative from "
                    "%s or should be fullpath with %s in path.\n",
                    ftr.c_str(), sqa_test_dir, sqa_test_dir);
            return 1;
        }
    }
    if (systemTestArgs.ProcessArgs(argc, argv, fullpath_prog.c_str()))
        return 1;

    // Find all the updates in build/release and filter them to ones that
    // contain specified unit test
    std::vector<int> buildnums;
    std::string update_dir = UTFindBuildNums(buildnums);
    if (update_dir.size() < 1)
    {
        fprintf(stdout,
                "Error: Unable to find any build numbers in current "
                "build. Likely running on an older release.\n");
        return 1;
    }
    int ii = 0, highest = 0;
    std::vector<int> valid_bns;
    for (ii = 0; ii < buildnums.size(); ii++)
    {
        std::string bn_str = UTBN2String(buildnums[ii]);
        std::string fpath = update_dir + SLASH + bn_str + SLASH + file_to_run;
        if (access(fpath.c_str(), F_OK) == 0)
        {
            if (buildnums[ii] > highest)
                highest = buildnums[ii];
            valid_bns.push_back(buildnums[ii]);
        }
    }
    if (valid_bns.size() < 1)
    {
        fprintf(stdout,
                "Error: Unable to find any build numbers with specified unit "
                "test in current build: %s\n",
                file_to_run.c_str());
        return 1;
    }
    std::sort(valid_bns.begin(), valid_bns.end());
    if ((highest > 0) && (target_buildnum == 0))
        target_buildnum = highest;

    // figure out intent
    // phase will be 0 - 10 where 0 = earliest BN, 10 = latest BN, rest are
    // increments of 10% in build/release buildnum is either 0 (N/A) or it is an
    // explicit build number in build/release if phase == -1 and buildnum = 0,
    // then iterate over all build number in build/release in a pseudo random
    // manner
    std::vector<int> to_exec;
    if (phase < 0)
    { // either explicit buildnum or execute all
        if (buildnum > 0)
        {
            if (std::find(valid_bns.begin(), valid_bns.end(), buildnum) == valid_bns.end())
            {
                fprintf(stdout,
                        "Error: Specified buildnum \"%d\" is not available "
                        "in "
                        "current build. Cannot execute.\n",
                        buildnum);
                return 1;
            }
            to_exec.push_back(buildnum);
        }
        else
        { // execute all psuedo random
            for (ii = 0; ii < valid_bns.size(); ii++)
            {
                int num = to_exec.size();
                int rval = (num > 0) ? rand() % num : 0;
                to_exec.emplace(to_exec.begin() + rval, valid_bns[ii]);
            }
        }
    }
    else
    { // phase of valid_bns
        if ((phase >= 0) && (phase <= 10))
        {
            std::vector<int> filtered;
            for (ii = 0; ii < valid_bns.size(); ii++)
                if ((valid_bns[ii] != target_buildnum) || (valid_bns.size() < 2))
                    filtered.push_back(valid_bns[ii]);
            int loc = int(filtered.size() * 0.1 * phase);
            if (loc >= filtered.size())
                loc = filtered.size() - 1;
            to_exec.push_back(filtered[loc]);
        }
        else
        {
            fprintf(stdout,
                    "Error: Specified phase of build numbers \"%d\" greater "
                    "than 10. Cannot execute.\n",
                    phase);
            return 1;
        }
    }

    // Execute
    if (to_exec.size() > 0)
    {
        std::vector<int> done;
        int rstat = 0;
        std::string command_args;
        for (ii = 1; ii < argc; ii++)
            command_args += std::string(" ") + argv[ii];
        for (ii = 0; ii < to_exec.size(); ii++)
        {
            int bn = to_exec[ii];
            if (std::find(done.begin(), done.end(), bn) == done.end())
            {
                std::string bn_str = UTBN2String(bn);
                std::string utdir = update_dir + SLASH + bn_str + SLASH;
                auto loc = file_to_run.rfind(SLASH);
                if (loc != std::string::npos)
                    utdir += file_to_run.substr(0, loc);
                std::string command = "cd " + utdir + "; " + update_dir + SLASH + bn_str + SLASH + file_to_run + command_args;
                char buf[2048] = "";
                FILE* fp = popen(command.c_str(), "r");
                while (fp && fgets(buf, 2048, fp))
                {
                    int len = strlen(buf);
                    if (buf[len - 1] == '\n')
                        buf[len - 1] = '\0';
                    fprintf(stdout, "%s\n", buf);
                }
                if ((fp != NULL) && (pclose(fp) != 0))
                    rstat = 1;
                done.push_back(bn);
            }
        }
        return rstat;
    }
    return 1;
}

//------------------------------------------------------------------------------
// Main function for PUT tests
int UTPerformanceMainBody(int argc, char** argv, const char* evaFileToLoad, int bin, UnitTestSetupFunc preSetupFunc, UnitTestSetupFunc postSetupFunc)
{
    // Flag this test execution as being a PUT
    systemTestArgs.SetPutValidate(true); // default PUT behavior is validate only
    systemTestArgs.SetPutMeasurements(false);
    return UTHardwareMainBody(argc, argv, evaFileToLoad, (const char**)NULL, preSetupFunc, postSetupFunc, bin);
}

//------------------------------------------------------------------------------
// SPR127519. Pass bin for AUT's
int UTApplicationMainBody(int argc, char** argv, const char* evaFileToLoad, int bin, UnitTestSetupFunc preSetupFunc, UnitTestSetupFunc postSetupFunc)
{
    return UTHardwareMainBody(argc, argv, evaFileToLoad, (const char**)NULL, preSetupFunc, postSetupFunc, bin);
}

//------------------------------------------------------------------------------
int UTHardwareMainBody(int argc, char** argv, const char* evaFileToLoad, const char* utsoFileToLoad, UnitTestSetupFunc preSetupFunc, UnitTestSetupFunc postSetupFunc, int bin)
{
    const char* utsoFiles[2] = { utsoFileToLoad, NULL };
    return UTHardwareMainBody(argc, argv, evaFileToLoad, utsoFiles, preSetupFunc, postSetupFunc, bin);
}

void UTStartSimulator(std::string adapterBoard)
{
    if (systemTestArgs.Verbose())
        std::cout << "UTStartSimulator" << std::endl;

    if (!systemTestArgs.isNoRestart() || !managerInstance.manager().testerServerUp())
    {
        std::string targetRelease = systemTestArgs.Build();
        std::string programName = systemTestArgs.Program();

        managerInstance.manager().testerHost().Restart(std::move(targetRelease), std::move(programName), std::move(adapterBoard), systemTestArgs.GetNoneInstanced(), "", "");
    }

    int simTimeout = systemTestArgs.SimTimeout();
    bool noTimeout = (simTimeout == DEFAULT_INT_VALUE);
    int attempts = 0;
    while (!managerInstance.manager().testerServerUp() && (noTimeout || attempts < simTimeout))
    {
        if (systemTestArgs.Verbose() && attempts != 0)
            cout << "." << std::flush;

        // sleep for 1 seconds and check if program server is up
        sleep(1);
        ++attempts;
    }
    cerr << endl;

    if (!managerInstance.manager().testerServerUp())
    {
        std::cerr << "Tester failed to start in " << simTimeout << " seconds." << std::endl;
        exit(1);
    }
    else
    {
        if (systemTestArgs.Verbose())
            cout << "  Tester has been started." << endl;
    }
    return;
}

void SpawnDeveloper()
{
    std::vector<std::string> args;
    args.push_back("developer");
    args.push_back("--dataviewer"); // hidden arg to run in dataviewer mode
    if (!managerInstance.isHardware)
    {
        args.push_back("-sim");
        if (systemTestArgs.PreexistingSim())
        {
            args.push_back(systemTestArgs.SimName());
        }
        else
        {
            args.push_back(managerInstance.StripTesterName());
        }
    }

    std::string developerPath(systemTestArgs.PathToCadence() + "/bin/developer");
    developerProcInfo = stgcore::CommUtils::ProcessInfo::executeUnisonProcess(developerPath, args);
}

void UTLoadProgram()
{
    std::cerr << "Waiting for tester to be ready." << std::flush;
    // adapterboard preparations
    fs::path programPath(fs::weakly_canonical(systemTestArgs.Path() + SLASH + systemTestArgs.Program()));
    std::string const& selectedAdapterBoard = managerInstance.ValidateAndReturnAdapterBoard(programPath);

    auto& uxiManager = managerInstance.manager();
    if (!systemTestArgs.isNoRestart())
    {
        // If timeout is not set, set timeout to 3000 seconds (50 minutes)
        int simTimeout = (systemTestArgs.SimTimeout() == DEFAULT_INT_VALUE ? 3000 : systemTestArgs.SimTimeout());
        uxiManager.testerHost().LoadProgram(systemTestArgs.Build(), programPath.string(), selectedAdapterBoard, systemTestArgs.GetNoneInstanced(), "", "-noGUI", "", false, simTimeout);
    }
    else
    {
        // call restart tester before loading the program for TesterSession version
        UTStartSimulator(selectedAdapterBoard);

        std::vector<std::string> utlrtOptionArray;
        if (!selectedAdapterBoard.empty())
        {
            utlrtOptionArray.push_back("-adapterBoard");
            utlrtOptionArray.push_back(selectedAdapterBoard);
            if (systemTestArgs.Verbose())
                std::cout << "Loading test program with -adapterBoard: " << selectedAdapterBoard << std::endl;
        }

        utlrtOptionArray.push_back("-noGUI");
        uxiManager.testerSession().LoadProgram(programPath.string(), utlrtOptionArray);
    }

    if (systemTestArgs.Verbose())
        cout << "UTLoadProgram()" << endl;

    int loadTimeout = systemTestArgs.LoadTimeout();
    int attempts = 0;
    try
    {
        if (systemTestArgs.Verbose())
            cout << "  Waiting for program to load (LoadTimeout=" << loadTimeout << ")." << std::flush;
        while (!uxiManager.testerSession().IsLoaded() && (loadTimeout == DEFAULT_INT_VALUE || attempts < loadTimeout))
        {
            if (systemTestArgs.Verbose() && attempts != 0)
                cout << "." << std::flush;

            // sleep for 1 seconds and check if program is loaded
            sleep(1);
            ++attempts;
        }
        if (!uxiManager.testerSession().IsLoaded())
        {
            cout << "Failed loading" << endl;
            exit(1);
        }
    }
    catch (std::exception&)
    {
        sleep(1);
        ++attempts;
    }

    return;
}

void UTOverlayUTSO(std::vector<std::string> const& utsoOverlayFiles)
{
    for (auto const& utsoFile : utsoOverlayFiles)
        managerInstance.manager().programSession().Overlay(utsoFile, false, false, false, false);
}

bool UTRunProgram(bool PUTTestLoop)
{
    bool rval = true;
    bool verbose = systemTestArgs.Verbose();
    int runTimeout = systemTestArgs.RunTimeout();
    auto programSession = managerInstance.manager().programSession();

    // reset program run done count prior to starting program
    UTStateCallback::ResetProgramRunDoneCount();
    programSession.Start();

    if (verbose)
        std::cout << "Waiting while program is running (RunTimeout=" << runTimeout << ")." << std::flush;

    int secondsPassed = 0;
    bool programRunCompleted = true;
    // If we are running a performane unit test, set to SAMPLE_SIZE
    int expectedRunDoneCount = (PUTTestLoop ? SAMPLE_SIZE : 1);
    while (UTStateCallback::programRunDoneCount < expectedRunDoneCount)
    {
        if (verbose && secondsPassed > 0)
            std::cout << "." << std::flush;

        usleep(1000000); // sleep for 1 second
        ++secondsPassed;

        // break if we've exceeded the runTimeout in seconds
        if (runTimeout != DEFAULT_INT_VALUE && secondsPassed >= runTimeout)
        {
            programRunCompleted = false;
            break;
        }
    }

    if (verbose)
        std::cout << "\n"
                  << "Program run completed:" << std::endl;

    if (!programRunCompleted) // if still running, return fail
    {
        std::cerr << "Program Failed to run in " << runTimeout << " seconds" << std::endl;
        rval = false;
    }

    return rval;
}

std::vector<int> GetLastBinNumber()
{
    vector<int> rval;
    auto programSession = managerInstance.manager().programSession();

    int num = 0;
    std::string value;
    // TODO: Why is there waiting code?
    while (num < 30)
    {
        value = programSession.GetExpression("TestProgData.LastBin", Uxi::ExpressionDisplayMode::MultiValue);
        if (value.empty())
        {
            if (systemTestArgs.Verbose())
                cout << ((num == 0) ? " Waiting while getting bin result." : ".") << std::flush;
            ++num;
            sleep(1);
        }
        else
            break;
    }

    if (value.empty())
    {
        cout << "\nFailed - Cannot get bin result" << endl;
        return rval; // return empty vector
    }

    string lastBinString = value;
    size_t commaPos = string::npos;
    do
    {
        if (commaPos != string::npos)
            lastBinString = lastBinString.substr(commaPos + 1);

        commaPos = lastBinString.find_first_of(',');
        string binString = lastBinString.substr(0, commaPos);
        if (!binString.empty())
        {
            int binValue = -99;
            istringstream(binString) >> binValue;
            if (binValue != -99)
                rval.push_back(binValue);
        }
    } while (commaPos != string::npos);

    return rval;
}

bool CheckLastBinNumber()
{
    bool rval = true;
    int bin_expected = systemTestArgs.ExpectedBin();
    std::vector<int> lastBinVec = GetLastBinNumber();

    if (lastBinVec.empty())
    {
        std::cout << "No bin result found." << std::endl;
        return false;
    }

    for (vector<int>::const_iterator lastBinVecIter = lastBinVec.begin(); lastBinVecIter != lastBinVec.end(); lastBinVecIter++)
    {
        if (*lastBinVecIter != 0 && bin_expected >= 0 && *lastBinVecIter != bin_expected)
            rval = false;

        if (systemTestArgs.Verbose())
            cout << __PRETTY_FUNCTION__ << " expected bin number: " << bin_expected << " actual bin: " << *lastBinVecIter << endl;
    }

    return rval;
}

bool UTRunProgramProfiler()
{
    bool rval = true;
    bool verbose = systemTestArgs.Verbose();

    auto testerSessionObj = managerInstance.manager().testerSession();
    auto programSessionObj = managerInstance.manager().programSession();
    auto profilerObj = managerInstance.manager().profiler();
    //
    // Run first without PUT, this will also select the correct adapterboard.
    profilerObj.SetMode(Uxi::ProfilerMode::ProfilerOff);
    if (verbose)
        cout << "\nRunning several times without profiler enabled.  This is "
                "done to instantiate any data that needs to be cached and "
                "provide a more accurate result."
             << endl;

    bool initialPass = true;
    initialPass &= UTRunProgram(false);
    initialPass &= UTRunProgram(false);
    initialPass &= UTRunProgram(false);
    initialPass &= CheckLastBinNumber();
    if (!initialPass && !systemTestArgs.PUTOverrideFails())
    {
        cout << "Initial run failed, aborting test." << endl;
        rval = false;
    }
    else
    {
        // setup AutoProfiler to enable statistics with 32 runs
        std::cout << "\nExecuting PUT with a sample size of " << std::to_string(SAMPLE_SIZE) << " runs." << std::endl;
        profilerObj.SetMode(Uxi::ProfilerMode::ProfilerProgram);
        profilerObj.EnableStats(true);
        profilerObj.SetSampleSize(SAMPLE_SIZE);
        char* buf = get_current_dir_name();
        if (buf)
        {
            profilerObj.SetPath(std::string(buf));
            free(buf);
        }

        // If this is a PUT, configure the profiler to validate the test times
        // against the spec and disable generation of the output files.
        if (systemTestArgs.Put())
        {
            std::string const& programName = testerSessionObj.GetProgramName();
            std::string profilerName = (!programName.empty() ? programName : "NoProgramName") + "_measure";
            profilerObj.SetName(profilerName);
            if (verbose)
            {
                cout << "Enabling PUT mode " << std::flush;
                if (systemTestArgs.PutMeasurements() && systemTestArgs.PutValidate())
                    cout << " measure and validate." << endl;
                if (!systemTestArgs.PutMeasurements() && systemTestArgs.PutValidate())
                    cout << " validate only." << endl;
                if (systemTestArgs.PutMeasurements() && !systemTestArgs.PutValidate())
                    cout << " measurements only." << endl;
            }

            // Do a single site run
            std::vector<bool> const& originalSelectedSites = programSessionObj.GetSelectedSites();

            unsigned int profilerPresentation = DO_COLLECT;
            profilerObj.SetPresentation(profilerPresentation); // Shut down all output, enable
                                                               // collection of PUT data
            if (originalSelectedSites.size() > 1)
            {
                // Deselect all but one sites
                if (verbose)
                    cout << "Running with one site enabled." << endl;

                std::vector<bool> singleSelectedSite(originalSelectedSites.size(), false);
                singleSelectedSite[1] = true; // set site 1 as the only enabled site
                programSessionObj.SetSelectedSites(singleSelectedSite);
                UTRunProgram(true);
                rval &= CheckLastBinNumber();
            }

            // Reselect all sites
            programSessionObj.SetSelectedSites(originalSelectedSites);
            if (verbose)
                cout << "Running with all sites enabled." << endl;

            // Shut down all output, enable collection of PUT data and
            // validation of PUT data
            if (systemTestArgs.PutMeasurements())
                profilerPresentation |= (DO_XML | DO_SUMMARY);
            if (systemTestArgs.PutValidate())
                profilerPresentation |= DO_VALIDATE;

            profilerObj.SetPresentation(profilerPresentation);
        }

        UTRunProgram(true);
        rval &= CheckLastBinNumber();
    }

    PUTRunTestPassRval = rval;
    if (systemTestArgs.PutValidate())
        rval |= UnitTest::RunAllTests(reporter, putTestList, NULL);

    return rval;
}

void UTUnloadProgram()
{
    if (systemTestArgs.Verbose())
        cout << "UTUnloadProgram()" << endl;

    if (!managerInstance.manager().testerServerUp() || !managerInstance.manager().testerSession().IsLoaded())
        return;

    int unloadTimeout = systemTestArgs.UnloadTimeout();
    int unloadCount = 0;
    bool noTimeout = (unloadTimeout == DEFAULT_INT_VALUE);
    try
    {
        managerInstance.manager().programSession().Unload();
        if (systemTestArgs.Verbose())
            cout << "  Waiting for program to unload." << std::flush;

        while (managerInstance.manager().testerSession().IsLoaded() && (noTimeout || unloadCount < unloadTimeout))
        {
            if (systemTestArgs.Verbose())
                cout << "." << std::flush;
            sleep(1);
            ++unloadCount;
        }
    }
    catch (std::exception&)
    {
        // ...
    }
    if (systemTestArgs.Verbose())
        cout << endl;

    if (!noTimeout && (unloadCount >= unloadTimeout))
    {
        cout << "Program failed to unload in " << unloadCount << " seconds" << endl;
        managerInstance.manager().testerHost().Kill("");
    }

    return;
}

std::vector<std::string> convertUtsosToVector(const char* utsos[])
{
    if (!utsos)
        return {};

    std::vector<std::string> rval;
    string file;
    for (int ii = 0; utsos[ii] && utsos[ii][0] != '\0'; ++ii)
    {
        string utso = utsos[ii];
        fs::path file(fs::weakly_canonical(utso));
        rval.push_back(file.make_preferred().string());
    }

    return rval;
}
//==============================================================================
TEST_EX(PUTTest, putTestList)
{
    if (systemTestArgs.Verbose())
        cout << "  PUTTest()" << endl;

    CHECK_EQUAL(true, PUTRunTestPassRval);
    if (!PUTRunTestPassRval)
        cout << "PUT Test Program failed to execute successfully. Results are "
                "invalid."
             << endl;

    // Read the expression in which utlrt is storing the PUT result and check
    // whether the value is PASS.
    auto programSession = managerInstance.manager().programSession();
    std::string const value = programSession.GetExpression("TestProgData.PUTResult", Uxi::ExpressionDisplayMode::Value);
    CHECK_EQUAL("PASS", value);
    if (strcmp(value.c_str(), "PASS"))
        cout << "PUT returned result: " << (!value.empty() ? value : "NO RESULT") << endl;
}

//==============================================================================
TEST_EX(BinTest, binTestList)
{
    if (systemTestArgs.Verbose())
        cout << "  BinTest()" << endl;

    // CHECK
    int bin_expected = systemTestArgs.ExpectedBin();
    if (bin_expected > 0)
    {
        vector<int> lastBinVec = GetLastBinNumber();
        for (vector<int>::const_iterator lastBinVecIter = lastBinVec.begin(); lastBinVecIter != lastBinVec.end(); lastBinVecIter++)
        {
            if (*lastBinVecIter != 0) // indicates a no test condition
            {
                CHECK_EQUAL(bin_expected, *lastBinVecIter);
                if (systemTestArgs.Verbose())
                {
                    if (*lastBinVecIter == bin_expected)
                        cout << "Bin result is as expected " << *lastBinVecIter << endl;
                    else
                        cout << "Failed - Wrong bin number " << *lastBinVecIter << endl;
                }
            }
        }
    }
}

//------------------------------------------------------------------------------
int UTTestBin()
{
    if (systemTestArgs.Verbose())
        cout << "UTTestBin()" << endl;

    int retVal = 0;

    // diana, 9/2009, Added logic so we don't run the bin test at all if a bin
    // number was not given -- the output from it was confusing in the HUT and
    // it is misleading to see the Success output if the bin was not actually
    // checked.
    cout << "\n\nProgram is finished, " << std::flush;
    if (systemTestArgs.ExpectedBin() >= 0)
    {
        cout << "checking the bin result:" << endl;
        retVal = UnitTest::RunAllTests(reporter, binTestList, NULL);
        cout << endl;
    }
    else
        cout << "expected bin number was not provided, \n"
             << "the BIN NUMBER IS NOT BEING CHECKED!!\n\n"
             << endl;

    return retVal;
}

//------------------------------------------------------------------------------
int UTHardwareMainBody(int argc, char** argv, const char* evaFileToLoad, const char* utsoFileToLoadWithNULL[], UnitTestSetupFunc preSetupFunc, UnitTestSetupFunc postSetupFunc, int bin)
{
    bool testPassed = true;
    try
    {
        // populate systemTestArgs
        if (systemTestArgs.ProcessArgs(argc, argv, evaFileToLoad, NULL, bin))
            return (1);

        if (systemTestArgs.isKillOnly())
            throw runtime_error(""); // not really an error, but this will
                                     // execute the shutdown code

        UTSetOS();

        const std::vector<std::string> utsoFilesToLoad = convertUtsosToVector(utsoFileToLoadWithNULL);

        // Execute presetup function
        if (preSetupFunc && (*preSetupFunc)() == false)
            return 1;

        // If we are on hardware
        if (DefaultTesterName() != nullptr)
        {
            managerInstance.SetTesterName(DefaultTesterName());
            managerInstance.isHardware = true;
        }
        else if (systemTestArgs.PreexistingSim())
            managerInstance.SetTesterName(systemTestArgs.FullSimName());
        else
        {
            // print system test args, if not already printed
            systemTestArgs.PrintSystemTestArgs();
            throw std::runtime_error("Tester name not specified:\n\tIf running in simulation mode, use \"-sim\".\n\tIf on hardware, escalate issue.");
        }

        SpawnDeveloper();
        UTLoadProgram();

        // Overlay UTSOs, if applicable
        UTOverlayUTSO(utsoFilesToLoad);

        // Execute postsetup function
        if (postSetupFunc && (*postSetupFunc)() == false)
            throw runtime_error("post setup function returned false");

        // Only for HUT, tell the test program to send STDOUT and STDERR to a stream
        // so it can be duplicated to the HUT STDOUT as well as the dataviewer
        UTStreamCallback::startHardwareReader = true;

        if (getenv("LTXC_UT_PROFILER") != NULL || systemTestArgs.Put())
        {
            testPassed &= UTRunProgramProfiler();
        }
        else
        {
            int localNumRuns = systemTestArgs.NumRuns();
            for (int runs = 0; runs < localNumRuns; ++runs)
            {
                UTRunProgram(false);
                testPassed &= (UTTestBin() == 0 ? true : false);
            }
        }
    }
    catch (std::exception& e)
    {
        std::cerr << e.what() << std::endl;
    }

    // Shut down
    if (systemTestArgs.isNoKill())
        UTUnloadProgram();
    else
    {
        if (managerInstance.manager().hostServerUp())
            managerInstance.manager().testerHost().Kill("");
    }

    std::string killCommand("/usr/bin/kill -9 " + std::to_string(developerProcInfo.pid));
    if (developerProcInfo.pid != -1 && stgcore::CommUtils::ProcessInfo::isProcessRunning(developerProcInfo.pid))
        system(killCommand.c_str());

    return (testPassed ? 0 : 1);
}

bool CompilePatterns(const char* unafile, const char*, const char* opt, bool force_compile, const char* outfile)
{
    if (unafile == NULL)
        return false;
    system("rm -f *.LOCK");

    char buff[4096];
    const char* opt_arg = "";
    if (opt != NULL)
        opt_arg = opt;
    if (outfile == NULL)
    {
        if (force_compile == false)
            sprintf(buff, "$CUSTOMER_DIR/bin/upc %s -c %s", opt_arg, unafile);
        else
            sprintf(buff, "$CUSTOMER_DIR/bin/upc -f %s -c %s", opt_arg, unafile);
    }
    else
    {
        if (force_compile == false)
            sprintf(buff, "$CUSTOMER_DIR/bin/upc %s -c %s > %s", opt_arg, unafile, outfile);
        else
            sprintf(buff, "$CUSTOMER_DIR/bin/upc -f %s -c %s > %s", opt_arg, unafile, outfile);
    }
    system(buff);
    return true;
}
