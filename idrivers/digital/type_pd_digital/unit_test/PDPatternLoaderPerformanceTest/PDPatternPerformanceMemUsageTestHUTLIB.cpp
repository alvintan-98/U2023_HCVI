////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation  2021
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Nick Scheele
// Module:      PDPatternPerformanceMemUsageTestHUTLIB.cpp  
//
// Description:
//  Hardware unit test for testing PD pattern perofrmance.
//
////////////////////////////////////////////////////////////////////////////////

#include "set"
#include "iosfwd"
#include "UTL_CosmosExceptions.h"
#include <unit_test/LtxUtso.h>
#include "PD_PatternLV.h"

#include "XDB/Phoenix/derived/registers/PHX_PD3x.h"

#ifndef RUNTIMEDATA_HXX
#include <RunTimeData.hxx>

#endif

utl_HWAttr &GetPDDigitalFilter();

// *****************************************************************************

struct PatternLoadInfoStruct {
    char PatName[256];
    bool expectPass;
};


PatternLoadInfoStruct PatternLoaderPatternInfo[] = {
    { "DIG032kVecGxPd", true},
    { "DIG032kVecGxPd001", true},
    { "DIG032kVecGxPd002", true},
    { "DIG032kVecGxPd003", true},
    { "DIG032kVecGxPd004", true},
    { "DIG032kVecGxPd005", true},
    { "DIG032kVecGxPd006", true},
    { "DIG032kVecGxPd007", true},
    { "DIG032kVecGxPd008", true},
    { "DIG032kVecGxPd009", true},
    { "DIG032kVecGxPd010", true},
    { "DIG032kVecGxPd011", true},
    { "DIG032kVecGxPd012", true},
    { "DIG032kVecGxPd013", true},
    { "DIG032kVecGxPd014", true},
    { "DIG032kVecGxPd015", true},
    { "DIG032kVecGxPd016", true},
    { "DIG032kVecGxPd017", true},
    { "DIG032kVecGxPd018", true},
    { "DIG032kVecGxPd019", true},
    { "DIG032kVecGxPd020", true},
    { "DIG032kVecGxPd021", true},
    { "DIG032kVecGxPd022", true},
    { "DIG032kVecGxPd023", true},
    { "DIG032kVecGxPd024", true},
    { "DIG032kVecGxPd025", true},
    { "DIG032kVecGxPd026", true},
    { "DIG032kVecGxPd027", true},
    { "DIG032kVecGxPd028", true},
    { "DIG032kVecGxPd029", true},
    { "DIG032kVecGxPd030", true},
    { "DIG032kVecGxPd031", true},
    { "DIG032kVecGxPd032", true},
    { "DIG032kVecGxPd033", true},
    { "DIG032kVecGxPd034", true},
    { "DIG032kVecGxPd035", true},
    { "DIG032kVecGxPd036", true},
    { "DIG032kVecGxPd037", true},
    { "DIG032kVecGxPd038", true},
    { "DIG032kVecGxPd039", true},
    { "DIG032kVecGxPd040", true},
    { "DIG032kVecGxPd041", true},
    { "DIG032kVecGxPd042", true},
    { "DIG032kVecGxPd043", true},
    { "DIG032kVecGxPd044", true},
    { "DIG032kVecGxPd045", true},
    { "DIG032kVecGxPd046", true},
    { "DIG032kVecGxPd047", true},
    { "DIG032kVecGxPd048", true},
    { "DIG032kVecGxPd049", true},
    { "DIG032kVecGxPd050", true},
    { "DIG032kVecGxPd051", true},
    { "DIG032kVecGxPd052", true},
    { "DIG032kVecGxPd053", true},
    { "DIG032kVecGxPd054", true},
    { "DIG032kVecGxPd055", true},
    { "DIG032kVecGxPd056", true},
    { "DIG032kVecGxPd057", true},
    { "DIG032kVecGxPd058", true},
    { "DIG032kVecGxPd059", true},
    { "DIG032kVecGxPd060", true},
    { "DIG032kVecGxPd061", true},
    { "DIG032kVecGxPd062", true},
    { "DIG032kVecGxPd063", true},
    { "DIG032kVecGxPd064", true},
    { "DIG032kVecGxPd065", true},
    { "DIG032kVecGxPd066", true},
    { "DIG032kVecGxPd067", true},
    { "DIG032kVecGxPd068", true},
    { "DIG032kVecGxPd069", true},
    { "DIG032kVecGxPd070", true},
    { "DIG032kVecGxPd071", true},
    { "DIG032kVecGxPd072", true},
    { "DIG032kVecGxPd073", true},
    { "DIG032kVecGxPd074", true},
    { "DIG032kVecGxPd075", true},
    { "DIG032kVecGxPd076", true},
    { "DIG032kVecGxPd077", true},
    { "DIG032kVecGxPd078", true},
    { "DIG032kVecGxPd079", true},
    { "DIG032kVecGxPd080", true},
    { "DIG032kVecGxPd081", true},
    { "DIG032kVecGxPd082", true},
    { "DIG032kVecGxPd083", true},
    { "DIG032kVecGxPd084", true},
    { "DIG032kVecGxPd085", true},
    { "DIG032kVecGxPd086", true},
    { "DIG032kVecGxPd087", true},
    { "DIG032kVecGxPd088", true},
    { "DIG032kVecGxPd089", true},
    { "DIG032kVecGxPd090", true},
    { "DIG032kVecGxPd091", true},
    { "DIG032kVecGxPd092", true},
    { "DIG032kVecGxPd093", true},
    { "DIG032kVecGxPd094", true},
    { "DIG032kVecGxPd095", true},
    { "DIG032kVecGxPd096", true},
    { "DIG032kVecGxPd097", true},
    { "DIG032kVecGxPd098", true},
    { "DIG032kVecGxPd099", true},
    { "DIG032kVecGxPd100", true},
    { "DIG032kVecGxPd101", true},
    { "DIG032kVecGxPd102", true},
    { "DIG032kVecGxPd103", true},
    { "DIG032kVecGxPd104", true},
    { "DIG032kVecGxPd105", true},
    { "DIG032kVecGxPd106", true},
    { "DIG032kVecGxPd107", true},
    { "DIG032kVecGxPd108", true},
    { "DIG032kVecGxPd109", true},
    { "DIG032kVecGxPd110", true},
    { "DIG032kVecGxPd111", true},
    { "DIG032kVecGxPd112", true},
    { "DIG032kVecGxPd113", true},
    { "DIG032kVecGxPd114", true},
    { "DIG032kVecGxPd115", true},
    { "DIG032kVecGxPd116", true},
    { "DIG032kVecGxPd117", true},
    { "DIG032kVecGxPd118", true},
    { "DIG032kVecGxPd119", true},
    { "DIG032kVecGxPd120", true},
    { "DIG032kVecGxPd121", true},
    { "DIG032kVecGxPd122", true},
    { "DIG032kVecGxPd123", true},
    { "DIG032kVecGxPd124", true},
    { "DIG032kVecGxPd125", true},
    { "DIG032kVecGxPd126", true},
    { "DIGVecGxPdFailing", false },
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

void EnableLookbackFails()
{
    LTXC::Core::Register &reg = LTXC::Core::HWContext::getCurrentThreadHWContext().getRegister();
    PinML AllPins("AllPins");                               
    
    utl_IPinML iPins = UTL_GetInternalPinML(AllPins);
    // Disable NULL_PINS and pins not of this hwType
    iPins.SetFilter(GetPDDigitalFilter());
    const LTXC::Core::Resource &patRsrcs(iPins.GetFilteredTesterBusResource());
    
    int numPins = iPins.GetNumPins();
    for ( SiteIter si = LoadedSites.Begin(); !si.End(); ++si ) {
	for (int pindex = 0; pindex < numPins; pindex++) {
	    const utl_PinSRec pinRec = iPins.GetFilteredPinRec(*si, pindex);
            int tchannel = pinRec.GetBoardChannel();
            const LTXC::Core::ResourceItem &rsrc(pinRec.GetTesterBusResourceItem());
            reg.setResource(rsrc);
            
            reg.write(LTXC::PHX_PD3x::SEG1::PD3::PSR_MODE_STB, 0x2);  // normal mode
            
            if ((tchannel % 2) == 0) {
                // make even channels drive - disable the loopback mode, mask stobe
                reg.write(LTXC::PHX_PD3x::SEG1::PD3::TG_MODE_STB, 0x47);  // even channel drive - disable lookback mode, mask strobe
            }
            else {
                // odd channels compare - enable loopback
                reg.write(LTXC::PHX_PD3x::SEG1::PD3::TG_MODE_STB, 0x64);  // odd channel compare - enable lookback mode
            }
        }
    }
}

//----------------------------------------------------------------------------

TEST(PDPatternPerformanceMemUsageTestHUT) 
{
    try {
        std::string testName("PDPatternPerformanceMemUsageTestHUT");
        std::cout << "Executing " << testName << " ......" << std::endl;
	
	
	UnitTestSetupObjects setupObjects("DIGTest", "Mask1", "diag_levels", "DIGSetup1");
	CHECK(setupObjects.Valid());
	if (setupObjects.Valid()) {

        EnableLookbackFails();
	    // connect
	    PinML pins("AllPins");
	    DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT);
	    
	    DIGITAL.SetTimeout(20);
	    TMResultM resultM;
	    
	    
	    // Run the patterns once before modifying them
	    for ( unsigned int ii = 0; ii < NumPatterns; ii++ ) {
            std::cout << "Executing Pattern: " << PatternLoaderPatternInfo[ii].PatName << std::endl;
            
            // run the pattern a verify if passes, this loads and executes the pattern.
            resultM =  DIGITAL.TestPattern(StringS(PatternLoaderPatternInfo[ii].PatName), true, TM_PASS);
            if (PatternLoaderPatternInfo[ii].expectPass == true)
                CHECK_EQUAL (TM_PASS,resultM);
            Breakpoint("AfterBurst1");
    
    
            if (PatternLoaderPatternInfo[ii].expectPass == false) {
                cout << "-------------------------------------" << endl;
                cout << "  Performing CaptureFailCycles on "<< PatternLoaderPatternInfo[ii].PatName <<" with PackByCycle " << endl;
                cout << "-------------------------------------" << endl;
                // check captureFailCycles with pack-by-cycles format
                int numCycles = 64;
                PinML logPins("DIG1Pins"); // ("PinsWithoutClks"); 
                int nPins = logPins.GetNumPins();
                int dataWordSize = nPins / 32 + ((nPins % 32) ? 1 : 0);
                DigitalPackedFailsStruct cycleData;
                StringS Burst_FailingPat = PatternLoaderPatternInfo[ii].PatName;
    
                cycleData = DIGITAL.CaptureFailCycles(logPins, Burst_FailingPat, 1,
                                  DIGITAL_PACK_BY_CYCLE, 1, numCycles);
                for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                CHECK_EQUAL(4, cycleData.CycleCount[*siteItr]); //number of cycles that failed
                CHECK_EQUAL(dataWordSize, cycleData.DataWordSize[*siteItr]); //size of cycle data
                
                //Cycles
                CHECK_EQUAL(14, cycleData.FailCycles[*siteItr][0]);
                CHECK_EQUAL(28, cycleData.FailCycles[*siteItr][1]);
                CHECK_EQUAL(38, cycleData.FailCycles[*siteItr][2]);
                CHECK_EQUAL(58, cycleData.FailCycles[*siteItr][3]);
                
                //Data
                CHECK_EQUAL(0x10000, cycleData.Data[*siteItr][0]); //cycle13
                CHECK_EQUAL(0x10000, cycleData.Data[*siteItr][1]); //cycle27    
                CHECK_EQUAL(0x10000, cycleData.Data[*siteItr][2]); //cycle37
                CHECK_EQUAL(0x10000, cycleData.Data[*siteItr][3]); //cycle57
                }
            }
	    }

	    
	    ev_RunTime.Zap(TRUE);
	}
    }
    UTL_COSMOS_HANDLE_EXCEPTIONS(NO_SITES, UTL_VOID);
}


// *****************************************************************************
