////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation  2010
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Davit Baghdasaryan
// Module:      digitalFxtmpHUT.cpp
//
// Description:
//      Hardware unit test for testing FX TMU operations.
//
////////////////////////////////////////////////////////////////////////////////
#include "unit_test/LtxEutMacros.h"
#include "UTL_ModelInterface.h" // for UTL_ProcessEvent(UTL_PRE_LOAD_EVENT)
#include <dlfcn.h>

#include <iostream>

using namespace std;

#define UNA_FILE "tmu_fxtmp_MeasureFrequencyByCountHUT.una"
#define UTSO_FILE "tmu_fxtmp_MeasureFrequencyByCountLIB.utso"

///////////////////////////////////////////////////////////////////////////////
bool PreSetup(void)
{
    // load system enums for TM_RESULT
//    char filename[4096];
//    sprintf(filename, "%s/unison/ltx/methods/%s/libLTXCSystemEnums.un.so", getenv("CUSTOMER_DIR"), evx_arch_name());
//
//    void *fptr = dlopen(filename, RTLD_NOW);
//
//    if (!fptr)
//    {
//        cout << __FILE__ << ":" << __LINE__ << ": error: "  <<__FUNCTION__<<": "<< "dlopen(" << filename << ", RTLD_NOW): " << dlerror() << endl;
//        return false;
//    }
//
//    if (!UTL_MidData::InstallTableIntoSharedMemory())
//    {
//        cout << __FILE__ << ":" << __LINE__ << ": error: "  <<__FUNCTION__<<": "<<"FAILED: UTL_MidData::InstallTableIntoSharedMemory()"<<endl;
//        return false;
//    }

    bool status = CompilePatterns(UNA_FILE, "FX");

    return status;
}

///////////////////////////////////////////////////////////////////////////////
bool PostSetup(void)
{
    UTL_ProcessEvent(UTL_PRE_LOAD_EVENT);   // creates wfcompiler TranslationTables
    UTL_ProcessEvent(UTL_START_TEST_EVENT); // creates default digital instrument start EventFolder
    return true;
}

LOAD_OBJECT_RUN_UTSO_WITH_PRE_AND_POST_SETUP( UTSO_FILE, UNA_FILE, PreSetup, PostSetup);

