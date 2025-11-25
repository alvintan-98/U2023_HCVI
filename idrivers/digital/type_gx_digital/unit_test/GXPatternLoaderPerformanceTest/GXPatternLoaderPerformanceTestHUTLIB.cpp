////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation  2015
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Kui Gong
// Module:      GXPatternLoaderPerformanceTestHUTLIB.cpp  
//
// Description:
//  Hardware unit test for testing GX pattern loader perofrmance.
//
////////////////////////////////////////////////////////////////////////////////

#include "set"
#include "iosfwd"
#include <UnisonDriver.h>
#include "UTL_CosmosExceptions.h"
#include <unit_test/LtxUtso.h>

#ifndef RUNTIMEDATA_HXX
#include <RunTimeData.hxx>

#endif

// *****************************************************************************


unsigned int hut_debug_code = 0;
const int32 ENABLE_PerformanceTest           = 0x00000001;


// ---------------------------------------------------------------------------

static unsigned int htoi(const char* s)
{
	unsigned int code;
	std::istringstream(s) >> std::hex >> code;
	return (code);
}

// This should be the 1st TEST to ensure these variables gets set correctly
TEST (SetGlobalDebugEnvironment)
{
    hut_debug_code = 0;
    const char *HUT_DEBUG_STRING = getenv("GXPatternLoaderPerformanceTestHUT_DEBUG");
    if (HUT_DEBUG_STRING != NULL) {
        // If environment variable is set, use it to define the debug setting
        hut_debug_code = htoi(HUT_DEBUG_STRING);
        std::cout << "GXPatternLoaderPerformanceTestHUT_DEBUG (input string) : " << HUT_DEBUG_STRING 
                  << " - hut_debug_code = " << hut_debug_code << " (0x" 
                  << hex << hut_debug_code << dec << ")" << std::endl;
    } // if (HUT_DEBUG_STRING != NULL)
    else {
        // If environment variable is NOT set, use the OperatorVariable setting
        struct opvar_hut_debug_struct {
            const char* OpVarName;
            unsigned int HutDebugValue;
        } opvar_hut_debug_array[] = {
            { "ENABLE_PerformanceTest",           ENABLE_PerformanceTest            }
        };
        const int opvar_hut_debug_array_size = sizeof(opvar_hut_debug_array) / sizeof(opvar_hut_debug_array[0]);
        for (int ii = 0; ii < opvar_hut_debug_array_size; ++ii) {
            OpVar OpVar = OpVar::Find(opvar_hut_debug_array[ii].OpVarName);
            if (OpVar.Valid()) {
                const Expression expr = OpVar.GetContent();
                if ((expr.GetType() == SV_BOOL) && (expr.GetBoolValue() == true)) {
                    hut_debug_code |= opvar_hut_debug_array[ii].HutDebugValue;
                }
            }
            else {
                std::cout << "WARNING: OpVar: " << opvar_hut_debug_array[ii].OpVarName << " is NOT defined, but used." << std::endl;
            }
        } // for (int ii = 0; ...)
        std::cout << "HUT_DEBUG (OpVar) : hut_debug_code = " << hut_debug_code << " (0x" << hex << hut_debug_code << dec << ")" << std::endl;
    }
} // TEST (SetGlobalDebugEnvironment)

//----------------------------------------------------------------------------

void Breakpoint (const char* BPName)
{
    if (RunTime.BreakpointActive(BPName)) {
        StringS UserStr = "At Breakpoint: ";
        UserStr += BPName;
        RunTime.Breakpoint(BPName, UserStr);
    }
}

const unsigned int MaxPatternPerSetup = 12;
struct PatternLoadInfoStruct {
    char PatName[256];
};

const unsigned int TotalPats = MaxPatternPerSetup;
PatternLoadInfoStruct PatternLoaderPatternInfo[TotalPats] = {
      { "DIG008KVecPat1"},
      { "DIG008MegVecPat1" },
      { "DIG016MegVecPat1" },
      { "ScanPat_3Chains_1" },
      { "ScanPat_3Chains_2" },
      { "ScanPat_3Chains_3" },
      { "ScanPat_8Chains_1" },
      { "ScanPat_8Chains_2" },
      { "ScanPat_16Chains_1" },
      { "ScanPat_16Chains_2" },
      { "ScanPat_30Chains_1" },
      { "ScanPat_30Chains_2" },

};


TEST(GXPatternLoaderTestHUT)
{
    try {
        if (!(hut_debug_code & ENABLE_PerformanceTest)) {
            cout << "Skipping TEST(GXPatternLoaderPerformanceTest)" << endl << endl;
            return;
        }
        std::cout << "Executing GXPatternLoaderPerformanceTest ......" << std::endl;

        TIME.StartTimer(); 

        std::cout << "Modify Patterns  ......" << std::endl;
        // Modify the patterns
        for ( unsigned int ii = 0; ii < MaxPatternPerSetup; ii++ ) {
            UTL::Pattern pat(StringS(PatternLoaderPatternInfo[ii].PatName));
            CHECK_EQUAL(pat.Valid(), true);
            bool bstatus = pat.SetMicroInstruction(0, StringS("RPT 4"));
            CHECK_EQUAL(bstatus, true);
            bstatus = pat.SetMicroInstruction(0, StringS("RPT 5"));
            CHECK_EQUAL(bstatus, true);
        }
        FloatS timeModifyPatterns = TIME.GetTimer();
        cout << "Modify Patterns Time = " << timeModifyPatterns << " seconds." << endl;


        std::cout << "Setup Objects  ......" << std::endl;
        UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);
	UnitTestSetupObjects setupObjects("DIGTest", "Mask1", "diag_levels", "DIGSetup1");
	CHECK(setupObjects.Valid());
        FloatS timeSetupObjects = TIME.GetTimer();
        cout << "Setub Objects Time = " << (timeSetupObjects - timeModifyPatterns) << " seconds." << endl;

        FloatS ElapsedTime = TIME.StopTimer();
        cout << "Execution Time = " << ElapsedTime << " seconds." << endl;
	ev_RunTime.Zap(TRUE);
    }
    UTL_COSMOS_HANDLE_EXCEPTIONS(NO_SITES, UTL_VOID)
}

// *****************************************************************************











