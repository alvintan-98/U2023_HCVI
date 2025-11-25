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
#include "UTL_CosmosExceptions.h"
#include <unit_test/LtxUtso.h>
#include "GX_PatternLV.h"

#ifndef RUNTIMEDATA_HXX
#include <RunTimeData.hxx>

#endif

// *****************************************************************************

struct PatternLoadInfoStruct {
    char PatName[256];
    bool expectPass;
};



PatternLoadInfoStruct PatternLoaderPatternInfo[] = {
    { "DIG016MegVecPat1_00", true},
    { "DIG016MegVecPat1_01", true},
    { "DIG016MegVecPat1_02", true},
    { "DIG016MegVecPat1_03", true},
    { "DIG016MegVecPat1_04", true},
    { "DIG016MegVecPat1_05", true},
    { "DIG016MegVecPat1_06", true},
    { "DIG016MegVecPat1_07", true},
    { "DIG016MegVecPat1_08", true},
    { "DIG016MegVecPat1_09", true},
    { "DIG016MegVecPat1_10", true},
    { "DIG016MegVecPat1_11", true},
    { "DIG016MegVecPat1_12", true},
    { "DIG016MegVecPat1_13", true},
    { "DIG016MegVecPat1_14", true},
    { "DIG01MegVecPat1", true},
    { "DIG01MegVecPat1_1", true},
    { "DIG01MegVecPat1_2", true},
    { "DIG01MegVecPat1_3", true},
    { "DIG008KVecPat1", true },
    { "DIG0FailingPat", false },
};
const unsigned int NumPatterns = sizeof(PatternLoaderPatternInfo) / sizeof(PatternLoadInfoStruct);

void Breakpoint (const char* BPName)
{
    if (RunTime.BreakpointActive(BPName)) {
        StringS UserStr = "At Breakpoint: ";
        UserStr += BPName;
        RunTime.Breakpoint(BPName, UserStr);
    }
}




TEST(GXPatternLoaderTestHUT) 
{

    bool checkResults = true;
    OpVar tr_var("EnablePatternExecution");
    if (tr_var.Valid() && (tr_var.GetContent().GetBoolValue() == false))
	checkResults = false;

    if (checkResults == false) return;

    try {
        std::string testName("GXPatternLoaderPerformanceTestHUT");
        std::cout << "Executing " << testName << " ......" << std::endl;
	
	
	UnitTestSetupObjects setupObjects("DIGTest", "Mask1", "diag_levels", "DIGSetup1");
	CHECK(setupObjects.Valid());
	if (setupObjects.Valid()) {

	    // connect
	    PinML pins("AllPins");
	    DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT);
	    
	    PatternSetup setup1 = RunTime.GetActivePatternSetup();
            OpVar OpVar = OpVar::Find("TPins");
            if (OpVar.Valid()) {
                const Expression expr = OpVar.GetContent();
                if (expr.GetType() == SV_PIN) {
                    PinML ee_tpins = expr.GetPinValue();
                    setup1.SetActivePins(ee_tpins);
                }
            }
	    
	    DIGITAL.SetTimeout(20);
	    TMResultM resultM;
	    
	    
	    // Run the patterns once before modifying them
	    for ( unsigned int ii = 0; ii < NumPatterns; ii++ ) {
		

		UTLDigitalSlice digSlice(0,1);
		GX_PatternLV* patlv = GX_PatternLV::GetPatternLV(PatternLoaderPatternInfo[ii].PatName, digSlice);
		CHECK(patlv != NULL);
		unsigned int parStartAddr =   (patlv->GetParallelPhysicalAddress()/64) * 8;
		unsigned int parNumVecs = patlv->GetPatternSize();
		
		std::cout << "TestPattern " << PatternLoaderPatternInfo[ii].PatName << "Load Address = " << parStartAddr << std::endl;
		// run the pattern a verify if passes, this loads and executes the pattern.
		resultM =  DIGITAL.TestPattern(StringS(PatternLoaderPatternInfo[ii].PatName), true, TM_PASS);
		if (PatternLoaderPatternInfo[ii].expectPass == true)
		    CHECK_EQUAL (TM_PASS,resultM);
		Breakpoint("AfterBurst1");



		if (PatternLoaderPatternInfo[ii].expectPass == false) {
		    cout << "-------------------------------------" << endl;
		    cout << "  Performing CaptureFailCycles(DIGBurstFailingPat) with PackByCycle " << endl;
		    cout << "-------------------------------------" << endl;
		    // check captureFailCycles with pack-by-cycles format
		    int numCycles = 1000;
		    PinML logPins("TPins"); // ("PinsWithoutClks"); 
		    int nPins = logPins.GetNumPins();
		    int dataWordSize = nPins / 32 + ((nPins % 32) ? 1 : 0);
		    DigitalPackedFailsStruct cycleData;
		    StringS Burst_FailingPat = "DIGBurstFailingPat";

		    cycleData = DIGITAL.CaptureFailCycles(logPins, Burst_FailingPat, 1,
							  DIGITAL_PACK_BY_CYCLE, 1, numCycles);
		    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
			CHECK_EQUAL(102, cycleData.CycleCount[*siteItr]);
			CHECK_EQUAL(dataWordSize, cycleData.DataWordSize[*siteItr]);
			CHECK_EQUAL(49, cycleData.FailCycles[*siteItr][0]);
			CHECK_EQUAL(50, cycleData.FailCycles[*siteItr][1]);
			for (int idx = 0; idx < 100; idx++)
			    CHECK_EQUAL(51+idx, cycleData.FailCycles[*siteItr][2+idx]);
			// for 64chans/site
			CHECK_EQUAL(0x50000050, cycleData.Data[*siteItr][0]); //cycle49 P001, P003, P025, P027
			CHECK_EQUAL(0x00000000, cycleData.Data[*siteItr][1]); //cycle49    
			CHECK_EQUAL(0x55000055, cycleData.Data[*siteItr][2]); //cycle50 P001, P003, P005, P007, P025, P027, P029, P031
			CHECK_EQUAL(0x00000000, cycleData.Data[*siteItr][3]); //cycle50
			CHECK_EQUAL(0x55555555, cycleData.Data[*siteItr][4]); //cycle51 P001,3,5,7,9,11,13,15,17,19,21,23,25,27,29,31
			CHECK_EQUAL(0x15555550, cycleData.Data[*siteItr][5]); //cycle51 P035,37,39,41,43,45,47,49,51,53,55,57,59
		    }
		}
	    }

	    
	    ev_RunTime.Zap(TRUE);
	}
    }
    UTL_COSMOS_HANDLE_EXCEPTIONS(NO_SITES, UTL_VOID);
}


// *****************************************************************************






