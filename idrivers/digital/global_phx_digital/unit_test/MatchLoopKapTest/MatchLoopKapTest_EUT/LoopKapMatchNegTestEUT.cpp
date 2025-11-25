////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) Xcerra Corporation  2014
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Module:      LoopKapMatchTestEUT.cpp
//
// Description:
//	 Software unit test for testing GX, MP and D96 CLOOP, Match loop and Keep
//	 Alive.
//
////////////////////////////////////////////////////////////////////////////////

#include "unit_test/LtxEutMacros.h"
#include "UTLCommonDigitalSupport.h"
#include "vector"
#include <UTL_MidData.h>
#include <mtplib/evx_arch_name.hxx>
#include <dlfcn.h>

bool PreSetup()
{
    // load system enums for TM_RESULT
    char filename[512];
    snprintf(filename, 512, "%s/unison/ltx/methods/%s/libLTXCSystemEnums.un.so", getenv("CUSTOMER_DIR"), evx_arch_name());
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

    system("mkdir ./NoRights");
    system("chmod 557 ./NoRights");

    // true -> force pattern compile.
    bool status = CompilePatterns("LoopKapMatchNegTestEUT.una", NULL, "-ipct", true, "LoopKapMatchCompileOutput.txt");

    system("rm -rf ./NoRights");
    return status;
}

RUN_UTSO_WITH_SETUP("LoopKapMatchNegTestEUTLIB.utso", PreSetup );
