////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) Xcerra Corporation  2014
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Module:      XSAdapterResolveEUT.cpp
//
// Description:
//	 Software unit test for testing adapterboard resolve for XS. (FX1, FX2, HS, HV)
//
////////////////////////////////////////////////////////////////////////////////

#include "unit_test/LtxEutMacros.h"
#include "UTL_ModelInterface.h" // for UTL_ProcessEvent(UTL_PRE_LOAD_EVENT)
#include <UTL_MidData.h>
#include <mtplib/evx_arch_name.hxx>
#include <dlfcn.h>


bool PreSetup()
{
    // load system enums for TM_RESULT
    char filename[512];
    sprintf(filename, "%s/unison/ltx/methods/%s/libLTXCSystemEnums.un.so", getenv("CUSTOMER_DIR"), evx_arch_name());
    void *fptr = dlopen(filename, RTLD_NOW);
    if (!fptr) {
        std::cout << "FAILED: dlopen(" << filename << ", RTLD_NOW): " << dlerror() << std::endl;
       return false;
    }
	setenv("_MTD_MATCH", "1", true);

	SetUnitTestCheckAdvisory(true);    // comment this out if you don't want advisory messages

    if (!UTL_MidData::InstallTableIntoSharedMemory()) {
        std::cout << "FAILED: UTL_MidData::InstallTableIntoSharedMemory()" << std::endl;
        return false;
    }

    // true -> force recompile of patterns.
    bool status = CompilePatterns("XSAdapterResolveEUT.una", NULL , NULL, true);
    return status;
}


bool PostSetup(void)
{
    UTL_ProcessEvent(UTL_PRE_LOAD_EVENT); // creates wfcompiler TranslationTables
    UTL_ProcessEvent(UTL_START_TEST_EVENT); // creates default digital instrument start EventFolder
    return true;
}

LOAD_OBJECT_RUN_UTSO_WITH_PRE_AND_POST_SETUP("XSAdapterResolveEUTLIB.utso", "XSAdapterResolveEUT.una", PreSetup, PostSetup);




