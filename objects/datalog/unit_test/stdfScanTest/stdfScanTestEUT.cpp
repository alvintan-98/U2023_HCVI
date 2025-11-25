////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX Corporation  2008
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:  Mark Deome
// Module:  ExecEmulation.cpp
//
// History: Date             Comments
//          ----------  ---  ------------------------------------------------
//
////////////////////////////////////////////////////////////////////////////////

#include <boost/filesystem.hpp>
#include <RunTimeData.hxx>
#include <mtplib/evx_arch_name.hxx>
#include <dlfcn.h>
#include <UTL_MidData.h>
#include <UTL_ModelInterface.h>
#include <unit_test/LtxEutMacros.h>
#include "/vobs/sys/include/unit_test/LtxEutUtils.h"
#include "/vobs/sys/include/dev/unit_test/UTL_UnitTestUtilities.h"
#include "/vobs/sys/include/unit_test/LtxUnitTestUtils.h"
#include <TestProg.hxx>

// ***************************************************************************** 

static const std::string ARCH_NAME = getenv("ARCH_NAME") ? : "x86_64_linux_unknown";
static const std::string UT_DIR = "/u/gtellgre/stdfScanTestU1709/";
static const std::string UT_ARCH_DIR = UT_DIR + ARCH_NAME + "_64/";
//static const std::string DLOG_FILES_DIR = UT_ARCH_DIR + "dlogfiles/";
static const std::string DLOG_FILES_DIR = "./dlogfiles/";

extern const char *tr_gettime();

bool SetupForTests()
{
    {
        SharedMemory::lock shmLock;
        EV_CURTP -> SetIFModes(EVP_3RD_PARTY_MODE, EVP_3RD_PARTY_MODE);
        UTL_GateModelDriverCalls(true);
        Loadboard* lb = (Loadboard *)TR_FindSymbol("Sites128", EV_LOADBOARD);
        if (lb != NULL)
            EV_CURTP->SetActiveLoadboard(( BaseSymbol* )lb );

        EVO_PatSetup::CheckAndBindPatterns(TRUE);
        EVO_PatSetup *setup = (EVO_PatSetup *)TR_FindSymbol("Setup1");
        if (setup != NULL) {
            setup->ClearPatterns(); // causes PatternTranslate to happen
            ((BaseSymbol *)setup)->ExecPrep();
            setup->RegisterPatSetup();
            int cid = ev_RunTime.GetLastSpecCxt();
            setup->LoadTiming();
            setup->EvaluatePatternExecs();
        }
        //        BaseSymbol *mid1 = TR_FindSymbol("LTXC_DatalogV2", EV_MID_DATALOG_METHOD);
        BaseSymbol *mid1 = TR_FindSymbol("LTXC_Datalog", EV_MID_DATALOG_METHOD);
        if (mid1 != NULL) {
            EV_CURTP -> GetUTLDlogImmediate()[0] = *(UTL_DatalogMethod *)mid1;
            EV_CURTP -> GetUTLDlogFormatNames()[0].strcpy("ASCII", BASE_SHMINFO);
            EV_CURTP -> GetUTLDlogImmediate()[1] = *(UTL_DatalogMethod *)mid1;
            EV_CURTP -> GetUTLDlogFormatNames()[1].strcpy("STDFV4", BASE_SHMINFO);
            EV_CURTP -> GetUTLDlogBuffered()[2] = *(UTL_DatalogMethod *)mid1;
            EV_CURTP -> GetUTLDlogFormatNames()[2].strcpy("ASCII", BASE_SHMINFO);
            EV_CURTP -> GetUTLDlogBuffered()[3] = *(UTL_DatalogMethod *)mid1;
            EV_CURTP -> GetUTLDlogFormatNames()[3].strcpy("STDFV4", BASE_SHMINFO);
        }
        extern void utl_install_dlmid();
        utl_install_dlmid();

        EV_CURTP -> SetShift("1");
        EV_CURTP -> SetUser("build");
        EV_CURTP -> SetLotDesc("Datalog Emulation Bench");
        EV_CURTP -> SetUser("build");
        EV_CURTP -> SetProdId("EM1");
        EV_CURTP -> SetFabId("FID1");
        EV_CURTP -> SetLotId("1");
        EV_CURTP -> SetSublotId("1");
        EV_CURTP -> SetPHId("1");
    }

    {
        // Clean up old dlog files
        namespace fs = boost::filesystem;
        const char *pathname = ResolveObjectFile ("slot1_STDF_Wafer_Imm_tsr_3_100_tttttf.std", "/vobs/objects/datalog/unit_test/stdfScanTest/dlogfiles", false, "./");

        fs::path dlogDir = pathname;
        if (fs::exists(dlogDir))
            fs::remove_all(dlogDir);
        //        fs::create_directories(dlogDir)
    }

    const char *load_time = tr_gettime();
    EV_CURTP -> SetOpTime(load_time);
    return true;
}

bool PresetupPattern()
{
    {
      CompilePatterns("stdfScanTest.una", "GX");
    }

    return true;
}

// *****************************************************************************

LOAD_OBJECT_RUN_UTSO_WITH_PRE_AND_POST_SETUP("stdfScanTestLIB.utso", "stdfScanTest.una", PresetupPattern, SetupForTests);

