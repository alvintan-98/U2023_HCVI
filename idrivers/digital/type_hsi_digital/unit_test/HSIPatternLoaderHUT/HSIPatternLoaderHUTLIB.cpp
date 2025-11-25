////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation  2013
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Gary Tellgren
// Module:      HSIPatternLoaderHUTLIB.cpp
//
// Description:
//  Hardware unit test for testing HSI pattern loader operation. Verifies the pattern
//  is loaded correctly in memory
//
////////////////////////////////////////////////////////////////////////////////

//#include <unit_test/LtxSutMacros.h>
#include <TIPattern.hxx>



#include "PHX_HSI2x.h"

#ifndef RUNTIMEDATA_HXX
#include <RunTimeData.hxx>

#endif

#include "UTL_CosmosExceptions.h"

#include <unit_test/LtxUtso.h>
#include "testerbus/resource/SitelessHwResource.h"

#include "HSI_PatternLV.h"
#include "HSI_BurstLoader.h"
#include "core/testerbus/manager/ThreadInfo.h"
#include "core/testerbus/manager/TesterBusIf.h"
#include "config/phx_hsi1x/SV3D_RegDefinition.h"
#include "support_lib/hsix/resource_converter/sv3dResourceConverter.h"

#include "HeliosGlobals.h"

#include <signal.h>
#include <stdio.h>
#include <string.h>
#include <sys/time.h>

using namespace std;
using namespace LTXC;
using namespace LTXC::PHX_HSI2x::SEG1;
using namespace Cosmos;
using Helios::SV3DResourceConverter;

namespace {
    // Set the environment variable HSIPatternLoaderTestHUT_DEBUG before executing the test. (e.g., $ setenv HSIPatternLoaderTestHUT_DEBUG 0x1; HSIPatternLoaderTestLIB.ut)
    unsigned int hut_debug_code = 0;
    const int32 ENABLE_HSIPatternLoaderTest         = 0x00000001;
    const int32 ENABLE_HSIPatternLoaderCheckModLoad = 0x00000002;
    const int32 ENABLE_HSIPatternIncEditTest        = 0x00000004;
    const int32 ENABLE_HSIPatternLoaderDR32Test     = 0x00000008;
    const int32 ENABLE_HSIPatternLoaderDR64Test     = 0x00000010;
    const int32 ENABLE_HSIPatternLoaderDR3Test      = 0x00000020;
    const int32 ENABLE_HSIPatternLoaderKapTest      = 0x00000040;
    const int32 ENABLE_HSIMTDPatternLoaderTest      = 0x00000080;


}

// *****************************************************************************

const char *SetupNames[] = {
	"DIGSetup1"
};
 


const unsigned int TotalPats = 3;
const char*  PatternLoaderPats[TotalPats] = {
      "Pat1",
      "Pat2",
      "Pat3"
};

const unsigned int NumKapPats = 2;
const char* KapPatternLoaderPatternInfo[NumKapPats] = {
    "PatTestKap",
    "PatKap",
};

const unsigned int Total_DR32Pats = 3;
const char*  PatternLoader_DR32Pats[Total_DR32Pats] = {
      "Pat1_DR32",
      "Pat2_DR32",
      "Pat3_DR32"
};

const unsigned int Total_DR64Pats = 3;
const char*  PatternLoader_DR64Pats[Total_DR64Pats] = {
      "Pat1_DR64",
      "Pat2_DR64",
      "Pat3_DR64"
};

const unsigned int Total_DR3Pats = 3;
const char*  PatternLoader_DR3Pats[Total_DR3Pats] = {
      "Pat1_DR3",
      "Pat2_DR3",
      "Pat3_DR3"
};




// *****************************************************************************


// ---------------------------------------------------------------------------

static unsigned int htoi(const char* s)
{
	unsigned int code;
	std::istringstream(s) >> std::hex >> code;
	return (code);
}


// This should be the 1st TEST to ensure that the correct loadboard is installed
TEST (LoadBoardCheck)
{
    CHECK_ABORT_FAIL_UT(UT_ValidateLoadBoard(UT_LoadBoard(0, 0, 0, 0))); // no load board
}


// ---------------------------------------------------------------------------

// This should be the 2nd TEST to ensure these variables gets set correctly
TEST (SetGlobalDebugEnvironment)
{
    hut_debug_code = 0;
    const char *HUT_DEBUG_STRING = getenv("HSIPatternLoaderTestHUT_DEBUG");
    if (HUT_DEBUG_STRING != NULL) {
        // If environment variable is set, use it to define the debug setting
        hut_debug_code = htoi(HUT_DEBUG_STRING);
        std::cout << "HSIPatternLoaderTestHUT_DEBUG (input string) : " << HUT_DEBUG_STRING 
                  << " - hut_debug_code = " << hut_debug_code << " (0x" 
                  << hex << hut_debug_code << dec << ")" << std::endl;
    } // if (HUT_DEBUG_STRING != NULL)
    else {
        // If environment variable is NOT set, use the OperatorVariable setting
        struct opvar_hut_debug_struct {
            const char* OpVarName;
            unsigned int HutDebugValue;
        } opvar_hut_debug_array[] = {
            { "ENABLE_HSIPatternLoaderTest",         ENABLE_HSIPatternLoaderTest          },
            { "ENABLE_HSIPatternLoaderCheckModLoad", ENABLE_HSIPatternLoaderCheckModLoad  },
            { "ENABLE_HSIIncEditTest",               ENABLE_HSIPatternIncEditTest  },
            { "ENABLE_HSIPatternLoaderDR32Test",     ENABLE_HSIPatternLoaderDR32Test  },
            { "ENABLE_HSIPatternLoaderDR64Test",     ENABLE_HSIPatternLoaderDR64Test  },
            { "ENABLE_HSIPatternLoaderDR3Test",      ENABLE_HSIPatternLoaderDR3Test  },
            { "ENABKE_HSIPatternLoaderKapTest",      ENABLE_HSIPatternLoaderKapTest },
            { "ENABLE_HSIMTDPatternLoaderTest",      ENABLE_HSIMTDPatternLoaderTest }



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



class PDPatLoadDebug {

public:
    PDPatLoadDebug() {}
    ~PDPatLoadDebug() {}
    void DumpSlotUsage(std::string msg);
    
private:

};


void PDPatLoadDebug::
DumpSlotUsage(std::string msg)
{
    HSIPatternAllocator *PA = HSIPatternAllocator::Instance();
    std::cout << "Dump of HSIPatternAlllocator:: " << msg << std::endl;
    for(std::map<int, HSIPatObjectData>::iterator patInfoIter = PA->pidToPatInfo.begin(); patInfoIter != PA->pidToPatInfo.end(); patInfoIter++)   {
        HSIPatObjectData& patData  =  patInfoIter->second;
        UTLInstrPatVarSupport instrVar(patData.patLVId);
        UTL::StringS patName = instrVar.GetName();
        int subPatIndex = 0;
        for (std::vector<SlotUsage>::iterator subPatIter = patData.subPatUsage.begin(); subPatIter != patData.subPatUsage.end(); subPatIter++) {

            std::cout << "Pattern " << patName << "." << subPatIndex << " pid = " << patInfoIter->first  << std::endl;

            SlotUsage& subPatSlotUsage = *subPatIter;
            for (std::map<int, std::vector<int>>::iterator segIter = subPatSlotUsage.begin(); segIter != subPatSlotUsage.end(); segIter++) {
                // get all the patSlots used by this pattern and see if they are used by any other patterns
                int segId = segIter->first;
                std::cout << " SegId = " << segId << std::endl;
                std::vector<int>& patSlots = segIter->second;
                int pgid = 0;
                for (std::vector<int>::iterator pinIter = patSlots.begin(); pinIter != patSlots.end(); pinIter++){
                    std::cout << "    pgid[" << pgid << "] = " << *pinIter << std::endl;
                    pgid++;
                }
                std::cout << std::endl;
            }
        std::cout << std::endl;
        std::cout << std::endl;
        subPatIndex++;
        }
    }

    std::cout << std::endl;
    std::cout << std::endl;
}



void DumpSlotUsage(std::string msg)

{
    PDPatLoadDebug patDebug;
    patDebug.DumpSlotUsage(msg);

}


inline int SwapFourBytes(int value1)
{
  return   ( (((value1) >>24) & 0x000000FF) | (((value1) >> 8) & 0x0000FF00) |
	     (((value1) << 8) & 0x00FF0000) | (((value1) << 24) & 0xFF000000) );
}

void VerifySequenceLoad (int numExpectedPatterns, std::vector<int>& expLoopCount, bool diffPatsPerPin, bool endUserKap)
{

    IMPORT_UT_CONTEXT();

    PinML pins("AllPins");
    Core::Resource allPinsRsrc(UTL_GetInternalPinML(pins).GetFilteredTesterBusResource());
    
    CHECK(!allPinsRsrc.empty());
    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    Core::Register &reg(hwc.getRegister());
    utl_IPinML ipins(UTL_GetInternalPinML(pins));
    ipins.DisableInvalidPins(); // Filter out NULL PinType
    int numPins = 0;

    std::map<int, unsigned int> patProviderPerChannel;


    SV3DResourceConverter allLanes(allPinsRsrc);
    for(Core::SegmentRsrcIter segLaneItr(allLanes); !segLaneItr.atEnd(); ++segLaneItr) {
        const Core::SitelessHwResource &segLanes(*segLaneItr);
        reg.setResource(segLanes); // Read all lanes for each segment.

        std::string busName = segLaneItr.currRegisterBus()->getName();
        std::size_t found = busName.find("SV3BusB");

        // BusB TX data does not have memory, skip reading BusB
        if (found != std::string::npos) continue;
        

        int savedPPval = 0;
        int pinIndex = 0;
        bool patsDiffer = false;
        for (utl_IPinMLIter piniter = ipins.Begin(NO_SITES); !piniter.End(); piniter++) {
            const utl_PinSRec& pinRec = (*piniter);
            int channel = pinRec.GetBoardChannel();
            if (channel > 16) continue;
            unsigned int gtm_value = 0x1 << (channel-1);
            reg.write(HELIOS::SV3D::CFG_TARGT_MSK, gtm_value); // Point to sequence slot
            int ppVal = reg.read(HELIOS::SV3D::TX_PAT_SELCT);
            patProviderPerChannel[channel] = ppVal;
            if (pinIndex ==0)
                savedPPval = ppVal;
            if (savedPPval != ppVal)
                patsDiffer = true;
            pinIndex++;
        }
        
        CHECK_EQUAL(diffPatsPerPin , patsDiffer);
        std::vector<int> seqData(13,0);
        Cosmos::ArrayOfInt rdat(seqData.data(), 13, false);
        
    
        // check sequences for each channel, verify the number of patterns and if USER KAP pattern
        for (std::map<int, unsigned int>::iterator chanIter = patProviderPerChannel.begin(); chanIter != patProviderPerChannel.end(); chanIter++) {
            unsigned int patProvider = chanIter->second;
            int providerId = (patProvider >> 8) & 0xFF;
            int idType = (patProvider >> 16) & 0xFF;
            CHECK_EQUAL(3, idType);
            if (idType == 3) {
            
                int seqId = (patProvider & 0xFF);
                
                // now look at the sequence and verify the number of patterns, and whether user KAP is used of not
                reg.write(HELIOS::SV3D::CFG_TARGT_MSK, seqId); // Point to sequence slot
                int seqSize = reg.read(HELIOS::SV3D::PAT_SEQ_LEN);
                CHECK(seqSize > 0);
                int numSeqPats = seqSize/4-1;
                if (seqSize > 0) {
                    reg.dmaRead(HELIOS::SV3D::PAT_SEQ_MEM, rdat); // Read the sequence memory
                    int numPatterns = numExpectedPatterns + ((endUserKap) ? 0 : 1);
                    CHECK_EQUAL(numPatterns, numSeqPats);
                    int kapIndex = seqSize/4-2;

                    // check the loop count for each of the patterns, if end in FAP numExpectedPatterns includes user KAP
                    // else, numExpectedPatterns is only user patterns, need to add 1 for auto KAP
                    for (int patIndex = 0; patIndex < numPatterns; patIndex++) {
                        // check the last pattern to see if it is used KAP or not
                        int patData = SwapFourBytes(rdat[patIndex]);
                        int rptCount = ((patData >> 16) & 0xFFFF);
                        int patSlot = (patData & 0xFFFF);
                        if (patIndex < expLoopCount.size())
                            CHECK_EQUAL(expLoopCount[patIndex], rptCount);
                        if (patIndex == kapIndex) {
                            if (endUserKap) {
                                // User KAP
                                CHECK(patSlot >= 4);
                                // verify the user KAP pattern is at least 64 vectors
                            }
                            else {
                                // home KAP
                                CHECK_EQUAL(0xFFFF, rptCount);
                                CHECK(patSlot < 4);
                                reg.write(HELIOS::SV3D::CFG_TARGT_MSK, patSlot); // Point to pattern slot
                                int patSize = reg.read(HELIOS::SV3D::PAT_DATA_LEN);
                                CHECK(patSize >= 8);
                            }
                        }
                    }
                }
            }
        }
    }
    
}





void DoTestHSIPatternLoad(const char* testName, 
                          const char* testGroupName, 
                          const char* patSetupName, 
                          int numPatterns, 
                          const char** patNames, 
                          bool load_only, 
                          const char* burstName, 
                          int numPatsInBurst, 
                          std::vector<int>& expLoopCount,
                          int dataRatio =1)
{
    IMPORT_UT_CONTEXT();

    cout << "====================================================================================="  << endl;
    cout <<  "Start of " << testName << " PatternLoad tests" << endl;
    cout << "====================================================================================="  << endl << endl;

    {
        UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);
	PinML pins("AllPins");
	std::set<int> slotList;
	std::map<int, std::vector<unsigned int> > segChanToDumpMap;

	UnitTestSetupObjects setupObjects(testGroupName, "DCMask", "SerdesLevels", patSetupName);
	CHECK(setupObjects.Valid());
	if (setupObjects.Valid()) {

	    // connect
            SERDES.Connect(pins, SERDES_DCL_TO_DUT);
            
            SERDES.SetDriveMode(pins, SERDES_DRV_MODE_PAT);
            SERDES.SetVswing(pins, 0.6);

	    PatternSetup setup1 = RunTime.GetActivePatternSetup();

	    DIGITAL.SetTimeout(20);
	    TMResultM resultM;
            const bool enableDlog = true;


	    // Run the patterns once before modifying them
	    for ( unsigned int ii = 0; ii < numPatterns; ii++ ) {

		// run the pattern a verify if passes, this loads and executes the pattern.

                int maxFails = 10;
                TMResultM resultM = DIGITAL.TestPattern(StringS(patNames[ii]), DigitalBurstModes(DIGITAL_COLLECT_PATTERN, maxFails), enableDlog);
                DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(),
                                resultM, UTL_VOID, "Psss_Auto", UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);


                IntM numPatInfoRecs = DIGITAL.GetNumPatternInfoRecs();
                CHECK(numPatInfoRecs == 1);
                if (numPatInfoRecs != 1)
                    cout << "numPatInfoRecs = " << numPatInfoRecs << ".  Expected = 1." << endl;
                
                

                //		(void) DIGITAL.TestPattern(StringS(patNames[ii]), true, TM_PASS);
		Breakpoint("AfterBurst1");
	    }

            if (load_only == false) {
	    
                // Clear the Pattern memory
                
                Breakpoint("BeforeClearPatMem");
                for ( unsigned int pindex = 0; pindex < numPatterns; pindex++ ) {
                    
                    UTLDigitalSlice digSlice(0,dataRatio);
                    HSI_PatternLV* patlv1 = HSI_PatternLV::GetPatternLV(patNames[pindex], digSlice);
                    CHECK(patlv1 != NULL);
                    cout << "Clearing memory for pattern " << patNames[pindex] << endl;
                    patlv1->ClearPatternMemory();
                }
                Breakpoint("AfterClearPatMem");
                
                
                // Modify the patterns and run them to cause them to be reloaded.
                for ( unsigned int ii = 0; ii < numPatterns; ii++ ) {
                    
                    
                    // modify data in the pattern to cause it to be loaded.
                    UTL::Pattern pat(StringS(patNames[ii]));
                    CHECK_EQUAL(pat.Valid(), true);
                    bool bstatus = pat.SetMicroInstruction(0, StringS("RPT 4"));
                    CHECK_EQUAL(bstatus, true);
                    bstatus = pat.SetMicroInstruction(0, StringS("NOP"));
                    CHECK_EQUAL(bstatus, true);
                    // run the pattern a verify if passes, this loads and executes the pattern.
                    (void)DIGITAL.TestPattern(StringS(patNames[ii]), true, TM_PASS);
                    
                    Breakpoint("AfterBurst2");
                    
                    // verify the pattern data is loaded correctly.
                }
                
            }
            
	    for ( unsigned int ii = 0; ii < numPatterns; ii++ ) {
                UTLDigitalSlice digSlice(0,dataRatio);
                HSI_PatternLV* patlv1 = HSI_PatternLV::GetPatternLV(patNames[ii], digSlice);
                bool verifyStatus = patlv1->VerifyPattern(digSlice);
                CHECK_EQUAL(true,verifyStatus);
            }


            if (load_only == false) {
                (void) DIGITAL.TestPattern(StringS(burstName), true, TM_PASS);
                Breakpoint("AfterRunBurst");
                VerifySequenceLoad (numPatsInBurst, expLoopCount, true, false);
            }


        SERDES.Disconnect(pins, SERDES_DCL_TO_DUT);
	}
	ev_RunTime.Zap(TRUE);

    }

    cout << "End of TEST(HSIPatternLoaderTest)" << endl << endl;
}


enum XSEditOp {
    EditInsertVec,
    EditDeleteVec,
    EditVector,
    EditDeleteLabels,
    EditAddLabel,
    EditNone,
};


struct PatEditOperation {
    const char*  PatName;
    XSEditOp     Operation;
    int          vecOffset;
    int          numVecs;
    const char*  vectorAliases;
    const char*   microInstr;
    const char*  wftRef;
    bool         Translate;
    int          numSubPats;
    int          subPatRpt[10];
};



PatEditOperation patModData[] = {
    { "Pat1", EditVector, 2, 1, "00000001", NULL, NULL, true , 0, {}},          // modify Aliases P0, P1 on vector 2
    { "Pat1", EditVector, 6, 1, "10000110", NULL, NULL, true , 0, {}},          // modify Aliases P7  on vector 2
    { "Pat1", EditInsertVec, 500, 1024, "11111111", NULL, "WFT0", true , 0, {}}, // insert 1024 vectors at vector 500
    { "Pat1", EditDeleteVec, 550, 512, NULL, NULL, NULL,  true, 5, {1,10,1, 44, 1 }},          // delete 512 vectors at vector 550
    { "Pat1", EditVector, 100, 1, NULL, "rpt 200", NULL,  false, 0, {}},        // add rpt 200 at vector 10
    { "Pat1", EditVector, 114, 1, NULL, "rpt 180", NULL,  false, 0, {}},        // add rpt 180 at vector 114
    { "Pat1", EditVector, 118, 1, NULL, "rpt 32", NULL,  false, 0, {}},        // add rpt 32 at vector 118
    { "Pat1", EditVector, 120, 1, NULL, "rpt 104", NULL,  true, 0, {}},        // add rpt 104 at vector 120   // add 512 counts
    
    // restore the original pattern
    { "Pat1", EditDeleteVec, 500, 512, NULL, NULL, NULL,  true, 0, {}},         // delete 512 vectors at vector 500
    { "Pat1", EditVector, 2, 1, "00000010", NULL, NULL, true , 0, {}},          // modify Aliases P0, P1 on vector 2
    { "Pat1", EditVector, 100, 1, NULL, "Nop", NULL,  false, 0, {}},            // remove rpt 200 (change to nop) at vector 10
    { "Pat1", EditVector, 114, 1, NULL, "Nop", NULL,  false, 0, {}},            // remove rpt 180 (change to nop)at vector 114
    { "Pat1", EditVector, 118, 1, NULL, "Nop", NULL,  false, 0, {}},            // remove rpt 32 (change to nop) at vector 118
    { "Pat1", EditVector, 120, 1, NULL, "Nop", NULL,  true, 0, {}},             // remove rpt 104 (change to nop) at vector 120   // remove 512 counts
    { "Pat1", EditVector, 6, 1, "00000110", NULL, NULL, true , 0, {}},          // modify Aliases P7  on vector 2
};


PatEditOperation patModData_DR32[] = {
    { "Pat3_DR32", EditVector, 2, 1, "01111100000000001111111101111100 11111100010000001111111011111100 00111101011000001111110000111101 10011101011100001111100010011101 01001100011110001111000001001100 11001100011111001110000011001100 10100101001111101100000000100101 10100101011101111000000110100100", NULL, NULL, true , 0, {}},          // modify Aliases P0, P1 on vector 2
    { "Pat3_DR32", EditVector, 6, 1, "01100101111011110111110000101010 01000000111111101111110001000000 01100000111111000011110101100000 01110000111110001001110101110000 01111000111100000100110001111000 01111100111000001100110001111100 01111110110000000010010101111110 01111111100000001010010101111111", NULL, NULL, true , 0, {}},          // modify Aliases P7  on vector 2
    { "Pat3_DR32", EditInsertVec, 16, 64, "11001100110011001100110011001100 01100110011001100110011001100110 00110011001100110011001100110011 10101010101010101010101010101010 01010101010101010101010101010101 11110000111100001111000011110000 00001111000011110000111100001111 11100011100011100011100011100011", NULL, "WFT0", true , 0, {}}, // insert 1024 vectors at vector 500
    { "Pat3_DR32", EditDeleteVec, 20, 16, NULL, NULL, NULL,  true, 0, {}},           // delete 16  vectors (512 counts) at vector 20
    { "Pat3_DR32", EditVector, 16, 1, NULL, "LoopA 100", NULL,  false, 0, {}},        // add LoopA 100 at vector 500
    { "Pat3_DR32", EditVector, 31, 1, NULL, "EndLoopA", NULL,  true, 3, {1,100,1}},        // add EndLoopA at vector 1011
    { "Pat3_DR32", EditVector, 10, 1, NULL, "rpt 400", NULL,  false, 0, {}},         // add rpt 400 (12800 counts) at vector 10
    { "Pat3_DR32", EditVector, 11, 1, NULL, "rpt 100", NULL,  false, 0, {}},         // add rpt 100 (3200 counts) at vector 11
    { "Pat3_DR32", EditVector, 13, 1, NULL, "rpt 15", NULL,  true, 0, {}},           // add rpt 15 (480 counts) at vector 118
    
    // restore the original pattern
    { "Pat3_DR32", EditDeleteVec, 16, 48, NULL, NULL, NULL,  true, 0, {}},         // delete 512 vectors at vector 500
    { "Pat3_DR32", EditVector, 2, 1, "01111100000000001111111101111100 11111100010000001111111011111100 00111101011000001111110000111101 10011101011100001111100010011101 01001100011110001111000001001100 11001100011111001110000011001100 00100101011111101100000000100101 10100101011111111000000010100101", NULL, NULL, true , 0, {}},          // modify Aliases P0, P1 on vector 2
    { "Pat3_DR32", EditVector, 10, 1, NULL, "Nop", NULL,  false, 0, {}},            // remove rpt 400 (change to nop) at vector 10
    { "Pat3_DR32", EditVector, 11, 1, NULL, "Nop", NULL,  false, 0, {}},            // remove rpt 180 (change to nop)at vector 11
    { "Pat3_DR32", EditVector, 13, 1, NULL, "Nop", NULL,  true, 0, {}},            // remove rpt 15 (change to nop) at vector 12   // remove 512*32 counts
    { "Pat3_DR32", EditVector, 6, 1, "00000000111111110111110000000000 01000000111111101111110001000000 01100000111111000011110101100000 01110000111110001001110101110000 01111000111100000100110001111000 01111100111000001100110001111100 01111110110000000010010101111110 01111111100000001010010101111111", NULL, NULL, true , 0, {}},         // modify Aliases P7  on vector 2
};


PatEditOperation patModData_DR64[] = {
    { "Pat3_DR64", EditVector, 5, 1, "0111110000000000111111110111110000000000111111110111110000000000 1111110001000000111111101111110001000000111111101111110001000000 0011110101100000111111000011110101100000111111000011110101100000 1001110101110000111110001001110101110000111110001001110101110000 0100110001111000111100000100110001111000111100000100110001111000 1100110001111100111000001100110001111100111000001100110001111100 0010010101111110110000000010010101111110110001100010010101111110 1010010101111111100000001010010101111111100011001010010101111111" , NULL, NULL, true , 0, {}},          // modify Aliases P0, P1 on vector 2
    { "Pat3_DR64", EditVector, 10, 1, NULL, "rpt 400", NULL,  false, 0, {}},         // add rpt 400 (12800 counts) at vector 10
    { "Pat3_DR64", EditVector, 11, 1, NULL, "rpt 100", NULL,  false, 0, {}},         // add rpt 100 (3200 counts) at vector 11
    { "Pat3_DR64", EditVector, 13, 1, NULL, "rpt 15", NULL,  true, 0, {}},           // add rpt 15 (480 counts) at vector 118
    { "Pat3_DR64", EditInsertVec, 16, 16, "0000000001111111101111100000000001111111101111100000000001111111 1100000011111110111111000100000011111110111111000100000011111110 1110000011111100001111010110000011111100001111010110000011111100 1111000011111000100111010111000011111000100111010111000011111000 1111100011110000010011000111100011110000010011000111100011110000 1111110011100000110011000111110011100000110011000111110011100000 1111110110000000010010101111110110000000010010101111110110000000 1111111110000000101001010111111110000000101001010111111110000000", NULL, "WFT0", true , 0, {}}, // insert 1024 vectors at vector 500
    { "Pat3_DR64", EditDeleteVec, 20, 8, NULL, NULL, NULL,  true, 0, {}},           // delete 8  vectors (512 counts) at vector 20
    
    // restore the original pattern
    { "Pat3_DR64", EditVector, 10, 1, NULL, "Nop", NULL,  false, 0, {}},            // remove rpt 400 (change to nop) at vector 10
    { "Pat3_DR64", EditVector, 11, 1, NULL, "Nop", NULL,  false, 0, {}},            // remove rpt 180 (change to nop)at vector 11
    { "Pat3_DR64", EditVector, 13, 1, NULL, "Nop", NULL,  true, 0, {}},            // remove rpt 15 (change to nop) at vector 12   // remove 512*32 counts

    { "Pat3_DR64", EditDeleteVec, 16, 8, NULL, NULL, NULL,  true, 0, {}},         // delete 8 vectors (512 counts) at vector 16
    { "Pat3_DR64", EditVector, 5, 1, "0111110000000000111111110111110000000000111111110111110000000000 1111110001000000111111101111110001000000111111101111110001000000 0011110101100000111111000011110101100000111111000011110101100000 1001110101110000111110001001110101110000111110001001110101110000 0100110001111000111100000100110001111000111100000100110001111000 1100110001111100111000001100110001111100111000001100110001111100 0010010101111110110000000010010101111110110000000010010101111110 1010010101111111100000001010010101111111100000001010010101111111" , NULL, NULL, true , 0, {}},          // modify Aliases P0, P1 on vector 2
};


PatEditOperation patModData_DR64_runPat[] = {
    { "Pat3_DR64", EditNone, 10, 1, NULL, "Nop", NULL,  true, 0, {}},            // remove rpt 400 (change to nop) at vector 10
};


PatEditOperation patModData_DR3_EditPins[] = {
    { "Pat3_DR3", EditVector, 5, 1, "101 011 000 010 000 010 000 010" , NULL, NULL, true , 0, {}},          // modify Aliases P2, P3 on vector 2, this should cause Pat3_DR64 to reload because pins 1,2,3,4 were orignally the same of both patterns
};

PatEditOperation patModData_DR3_restorePins[] = {
    { "Pat3_DR3", EditVector, 5, 1, "101 011 000 010 001 011 000 010" , NULL, NULL, true , 0, {}},          // modify Aliases P0, P1 on vector 2
};


PatEditOperation patModData_DR3[] = {
    { "Pat3_DR3", EditVector, 5, 1, "101 011 000 010 001 011 100 110" , NULL, NULL, true , 0, {}},          // modify Aliases P0, P1 on vector 2
    { "Pat3_DR3", EditVector, 100, 1, NULL, "rpt 300", NULL,  false, 0, {}},         // add rpt 400 (12800 counts) at vector 10
    { "Pat3_DR3", EditVector, 111, 1, NULL, "rpt 112", NULL,  false, 0, {}},         // add rpt 100 (3200 counts) at vector 11
    { "Pat3_DR3", EditVector, 115, 1, NULL, "rpt 103", NULL,  true, 0, {}},           // add rpt 15 (480 counts) at vector 118
    { "Pat3_DR3", EditInsertVec, 16, 2048, "111 000 110 100 101 011 001 010", NULL, "WFT0", true , 0, {}}, // insert 1024 vectors at vector 500
    { "Pat3_DR3", EditDeleteVec, 20, 512, NULL, NULL, NULL,  true, 0, {}},           // delete 8  vectors (512 counts) at vector 20
    
    // restore the original pattern
    { "Pat3_DR3", EditDeleteVec, 16, 1536, NULL, NULL, NULL,  true, 0, {}},         // delete 8 vectors (512 counts) at vector 16
    { "Pat3_DR3", EditVector, 100, 1, NULL, "Nop", NULL,  false, 0, {}},            // remove rpt 400 (change to nop) at vector 10
    { "Pat3_DR3", EditVector, 111, 1, NULL, "Nop", NULL,  false, 0, {}},            // remove rpt 180 (change to nop)at vector 11
    { "Pat3_DR3", EditVector, 115, 1, NULL, "Nop", NULL,  true, 0, {}},            // remove rpt 15 (change to nop) at vector 12   // remove 512*32 counts
    { "Pat3_DR3", EditVector, 5, 1, "101 011 000 010 001 011 000 010" , NULL, NULL, true , 0, {}},          // modify Aliases P0, P1 on vector 2
};

void TestHSIPatternLoadInc(const char* testName, const char* testGroupName, const char* patSetupName, PatEditOperation* patModData, int numEdits, int dataRatio =1)

{
    IMPORT_UT_CONTEXT();
    bool checkResults = true;
    /*
    OpVar tr_var("CheckTestResults");
    if (tr_var.Valid() && (tr_var.GetContent().GetBoolValue() == false))
	checkResults = false;
    */

    cout << "====================================================================================="  << endl;
    cout <<  "Start of " << testName << " PatternLoad tests" << endl;
    cout << "====================================================================================="  << endl << endl;

    PinML pins("AllPins");
    bool ShowResults = (TestProg.GetDatalogFilter() == DATALOG_FILTER_ON) ? true : false;
    UnitTestSetupObjects setupObjects(testGroupName, "DCMask", "SerdesLevels", patSetupName);

    CHECK(setupObjects.Valid());
    {
        TMResultM resultsM;

 	// connect
        SERDES.Connect(pins, SERDES_DCL_TO_DUT);
        SERDES.SetDriveMode(pins, SERDES_DRV_MODE_PAT);

        DIGITAL.SetTimeout(2);

        TMResultM resultM;
        PatternSetup patSetup(patSetupName);
        CHECK(patSetup.Valid());
        int expectedFails = 0, error_code;
        bool has_fail = false;

        for (int editIndex = 0; editIndex < numEdits; editIndex++) {
            
            const char* PatName = patModData[editIndex].PatName;
            
            EVO_TIPattern *tipat = (EVO_TIPattern*)TR_FindSymbol(PatName, EV_TI_PATTERN);
            CHECK(tipat!= NULL);
            PatternLV* generic_patlv = tipat->GetGenericPatternLVI(0);
            CHECK(generic_patlv != NULL);
            bool bstatus = false;
            
            UTLDigitalSlice digSlice(0,dataRatio);
            HSI_PatternLV* hsiPatLV = HSI_PatternLV::GetPatternLV(PatName, digSlice);
            
            if (patModData[editIndex].Operation != EditNone)
                cout << "----------------------------------------------------------------------------"  << endl;
            switch (patModData[editIndex].Operation) {
            case EditVector: 
                {
                    for (int offset = 0; offset < patModData[editIndex].numVecs; offset++) {
                        if (patModData[editIndex].vectorAliases  != NULL) {
                            cout << "  Modify " << PatName << " vec = " << patModData[editIndex].vecOffset + offset << ", Edit Aliases " << endl;
                            bstatus = generic_patlv->SetVectorAliases(patModData[editIndex].vecOffset+offset, std::string(patModData[editIndex].vectorAliases));
                            CHECK(bstatus==true);
                        }
                        if (patModData[editIndex].microInstr  != NULL) {
                            cout << "  Modify " << PatName << " vec = " << patModData[editIndex].vecOffset + offset << ", Edit Micro = " << patModData[editIndex].microInstr << endl;
                            bstatus = generic_patlv->SetMicroInstruction(patModData[editIndex].vecOffset+offset, std::string(patModData[editIndex].microInstr));
                            CHECK(bstatus==true);
                        }
                        if (patModData[editIndex].wftRef  != NULL) {
                            cout << "  Modify " << PatName << " vec = " << patModData[editIndex].vecOffset + offset << ", Edit WFTRef = " << patModData[editIndex].wftRef << endl;
                            bstatus = generic_patlv->SetWFTRef(patModData[editIndex].vecOffset+offset, std::string(patModData[editIndex].wftRef));
                            CHECK(bstatus==true);
                        }
                    }
                }
                break;
            case EditInsertVec:
                {
                    cout << "  Modify " << PatName << " vec = " << patModData[editIndex].vecOffset << ", InsertVector num vectors = " << patModData[editIndex].numVecs << endl;
                    bstatus = generic_patlv->InsertVector(patModData[editIndex].vecOffset, patModData[editIndex].numVecs);
                    
                    for (int offset = 0; offset < patModData[editIndex].numVecs; offset++) {
                        if (patModData[editIndex].vectorAliases  != NULL) {
                            bstatus = generic_patlv->SetVectorAliases(patModData[editIndex].vecOffset+offset, std::string(patModData[editIndex].vectorAliases));
                            CHECK(bstatus==true);
                        }
                        
                        if (patModData[editIndex].wftRef  != NULL) {
                            bstatus = generic_patlv->SetWFTRef(patModData[editIndex].vecOffset+offset, std::string(patModData[editIndex].wftRef));
                            CHECK(bstatus==true);
                        }
                        
                    }
                }
                break;
            case EditDeleteVec:
                {
                    cout << "  Modify " << PatName << " vec = " << patModData[editIndex].vecOffset << ", DeleteVector num vectors = " << patModData[editIndex].numVecs << endl;
                    int istatus =  generic_patlv->DeleteVector(patModData[editIndex].vecOffset, patModData[editIndex].numVecs);
                    CHECK(istatus==0);
                }
                break;
                
                
            case EditDeleteLabels: 
                {
                    cout << "  Modify " << PatName << " Delete label at vec = " << patModData[editIndex].vecOffset << endl;
                    std::string label;
                    bstatus = generic_patlv->SetLabel(patModData[editIndex].vecOffset, label);
                    CHECK(bstatus==true);
                }
                break;
                
            case EditAddLabel: 
                {
                    cout << "  Modify " << PatName << " Add label at vec = " << patModData[editIndex].vecOffset << endl;
                    std::string label(patModData[editIndex].vectorAliases);
                    bstatus = generic_patlv->SetLabel(patModData[editIndex].vecOffset, label);
                    CHECK(bstatus==true);
                }
                break;
                
            }
            if (patModData[editIndex].Translate == false) continue;
            
            if (patModData[editIndex].Operation != EditNone)
                cout << "----------------------------------------------------------------------------"  << endl;
            

            if (RunTime.BreakpointActive("BeforeEdit"))
                RunTime.Breakpoint("BeforeEdit", StringS("Before Incremental Edit\n"));
            
            
            if (patModData[editIndex].Operation == EditNone)
                cout << "  Test PatternName = " << PatName << endl;

            bool dbg = false;
            if (dbg)
                DumpSlotUsage("VerifyPatSlotMapping before edit");

            resultM = DIGITAL.TestPattern(StringS(PatName), true, TM_PASS);

            if (dbg)
                DumpSlotUsage("VerifyPatSlotMapping after edit");
            
            if (patModData[editIndex].numSubPats > 0) {
                std::vector<int> expLoopCount(patModData[editIndex].subPatRpt, patModData[editIndex].subPatRpt+patModData[editIndex].numSubPats);
                VerifySequenceLoad (patModData[editIndex].numSubPats, expLoopCount, true, false);
            }
            
            if (RunTime.BreakpointActive("AfterEdit"))
                RunTime.Breakpoint("AfterEdit", StringS("After Incremental Edit\n"));
            
            bool verifyStatus = hsiPatLV->VerifyPattern(digSlice);
            CHECK(verifyStatus == true);
        }
    }
    SERDES.Disconnect(pins, SERDES_DCL_TO_DUT);
}




// ---------------------------------------------------------------------------

TEST(VerifyPatSlotMapping) 
{
    EVO_Spec *spec = dynamic_cast<EVO_Spec*> (TR_FindSymbol ( "SpecTiming", EV_SPEC));
    spec->SetActiveCategory(0);

    cout << endl << "Start of VerifyPatSlotMapping" << endl;
    UTLDigitalSlice digSlice64(0,64);
    HSI_PatternLV* dr64PatLV = HSI_PatternLV::GetPatternLV("Pat3_DR64", digSlice64);
    if (dr64PatLV)
        dr64PatLV->ClearPatternMemory();

    UTLDigitalSlice digSlice3(0, 3);
    HSI_PatternLV* dr3PatLV = HSI_PatternLV::GetPatternLV("Pat3_DR3", digSlice3);
    if (dr3PatLV)
        dr3PatLV->ClearPatternMemory();

    DumpSlotUsage("VerifyPatSlotMapping after Clear");

    std::vector<int> expLoopCount;
    DoTestHSIPatternLoad("VerifyMapping Ratio1Load", "TG_Test1", "PatSetup1",  TotalPats, PatternLoaderPats, true, "", 0, expLoopCount , 1);
    DumpSlotUsage("VerifyPatSlotMapping after Test1 Load"); 

    DoTestHSIPatternLoad("VerifyMapping Ratio32Load", "TG_Test1_DR32", "PatSetup1_DR32",  Total_DR32Pats, PatternLoader_DR32Pats, true, "", 0, expLoopCount, 32);
    DumpSlotUsage("VerifyPatSlotMapping after DR32 Load");

    DoTestHSIPatternLoad("VerifyMapping Ratio64Load", "TG_Test1_DR64", "PatSetup1_DR64",  Total_DR64Pats, PatternLoader_DR64Pats, true, "", 0, expLoopCount, 64);
    DumpSlotUsage("VerifyPatSlotMapping after DR64 Load");

    DoTestHSIPatternLoad("VerifyMapping Ratio3Load", "TG_Test1_DR3", "PatSetup1_DR3",  Total_DR3Pats, PatternLoader_DR3Pats, true, "", 0, expLoopCount, 3);
    DumpSlotUsage("VerifyPatSlotMapping after DR3 Load");

     // the pattern data for pins pgid 2,4,6 and 8 are the same for Pat3_DR64 and Pat3_DR3 originally, verify the
    // slot mapping is the same before changing the data on Pat3_DR3.  Modify the data pgids 4, 6 to make Pat3_DR3 and
    // Pat3_DR64 have different pattern slot mapping (the data for Pat3_DR3 on pgid 4, and 6 is now different than
    // the data on Pat3_DR64

    HSIPatternAllocator *PA = HSIPatternAllocator::Instance();

    dr64PatLV = HSI_PatternLV::GetPatternLV("Pat3_DR64", digSlice64);
    dr3PatLV = HSI_PatternLV::GetPatternLV("Pat3_DR3", digSlice3);

    int dr64Pid = dr64PatLV->GetPID();
    HSIPatObjectData& dr64patData = PA->GetPatternInfo(dr64Pid);

    int dr3Pid = dr3PatLV->GetPID();
    HSIPatObjectData& dr3patData = PA->GetPatternInfo(dr3Pid);

    std::map<int, std::vector<int>> ::iterator slotIter = dr64patData.subPatUsage[0].begin();
    int segId = slotIter->first;
    std::vector<int>& slotsUsedDR64 = slotIter->second;

    std::map<int, std::vector<int>> ::iterator slotIter2 = dr3patData.subPatUsage[0].find(segId);
    CHECK(slotIter2 != dr3patData.subPatUsage[0].end());
    std::vector<int>& slotsUsedDR3 = slotIter2->second;


    int pgidList[] = {2,4,6,8};
    std::set<int> pinSet(pgidList, pgidList+4);
    for (std::set<int>::iterator pinIter = pinSet.begin(); pinIter != pinSet.end(); pinIter++) {
        int pgid = *pinIter;
        CHECK(pgid < slotsUsedDR64.size() && pgid < slotsUsedDR3.size());
        CHECK_EQUAL(slotsUsedDR64[pgid], slotsUsedDR3[pgid]);
    }
    
    // edit Pat3_DR3, Modify the data pgids 4, 6 to make Pat3_DR3 and Pat3_DR64 have different pattern slot mapping    
    TestHSIPatternLoadInc("VeriffyMapping Edit Pat3_DR3 pins 4 and 6","TG_Test1_DR3", "PatSetup1_DR3", patModData_DR3_EditPins, EV_DIM(patModData_DR3_EditPins), 3);
    TestHSIPatternLoadInc("VeriffyMapping run Pat3_DR64, load patSlots","TG_Test1_DR64", "PatSetup1_DR64", patModData_DR64_runPat, EV_DIM(patModData_DR64_runPat), 64);

    //    DumpSlotUsage("VerifyPatSlotMapping after Modify");


    HSIPatObjectData& dr64patData2 = PA->GetPatternInfo(dr64Pid);
    HSIPatObjectData& dr3patData2 = PA->GetPatternInfo(dr3Pid);

    std::map<int, std::vector<int>> ::iterator slotIter3 = dr64patData2.subPatUsage[0].begin();
    segId = slotIter3->first;
    std::vector<int>& slotsUsedDR64A = slotIter3->second;

    std::map<int, std::vector<int>> ::iterator slotIter4 = dr3patData2.subPatUsage[0].find(segId);
    CHECK(slotIter4 != dr3patData2.subPatUsage[0].end());
    std::vector<int>& slotsUsedDR3A = slotIter4->second;

    int pgidList2[] = {4,6};
    std::set<int> pinSet2(pgidList2, pgidList2+2);

    for (std::set<int>::iterator pinIter2 = pinSet2.begin(); pinIter2 != pinSet2.end(); pinIter2++) {
        int pgid = *pinIter2;
        CHECK(pgid < slotsUsedDR64A.size() && pgid < slotsUsedDR3A.size());
        CHECK(slotsUsedDR64A[pgid] != slotsUsedDR3A[pgid]);
    }




    TestHSIPatternLoadInc("VeriffyMapping Restore Pat3_DR3 pins 4 and 6","TG_Test1_DR3", "PatSetup1_DR3", patModData_DR3_restorePins, EV_DIM(patModData_DR3_restorePins), 3);
    TestHSIPatternLoadInc("VeriffyMapping run Pat3_DR64, load patSlots","TG_Test1_DR64", "PatSetup1_DR64", patModData_DR64_runPat, EV_DIM(patModData_DR64_runPat), 64);


    //    DumpSlotUsage("VerifyPatSlotMapping after restore");
    
}




TEST(HSIPatternLoaderTest)
{
    if ((!(hut_debug_code & ENABLE_HSIPatternLoaderTest))) {
	cout << endl << "Skipping TEST(HSIPatternLoaderTest)" << endl << endl;
	return;
    }
    cout << endl << "Start of TEST(HSIPatternLoaderTest)" << endl;

    int elc[6] = {1,10,1, 44, 1, 1};
    std::vector<int> expLoopCount(elc, elc+6);
    DoTestHSIPatternLoad("TestDataRatio1Load", "TG_Test1", "PatSetup1",  TotalPats, PatternLoaderPats, false, "BurstPats_1_3", 6, expLoopCount, 1);

    int elc2[3] = {1,1,1};
    std::vector<int> expLoopCount2(elc2, elc2+3);
    DoTestHSIPatternLoad("TestDataRatio32Load", "TG_Test1_DR32", "PatSetup1_DR32",  Total_DR32Pats, PatternLoader_DR32Pats, false, "BurstPats_3_2_1_DR32", 3, expLoopCount2, 32);
    DoTestHSIPatternLoad("TestDataRatio64Load", "TG_Test1_DR64", "PatSetup1_DR64",  Total_DR64Pats, PatternLoader_DR64Pats, false, "BurstPats_3_2_1_DR64", 3, expLoopCount2, 64);
    DoTestHSIPatternLoad("TestDataRatio3Load", "TG_Test1_DR3", "PatSetup1_DR3",  Total_DR3Pats, PatternLoader_DR3Pats, false, "BurstPats_3_2_1_DR3",3, expLoopCount2 ,3);


    cout << "End of TEST(HSIPatternLoaderTest)" << endl << endl;
}

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------


TEST(HSIPatternLoaderKapTest)
{
    if ((!(hut_debug_code & ENABLE_HSIPatternLoaderKapTest))) {
	cout << endl << "Skipping TEST(HSIPatternLoaderKapTest)" << endl << endl;
	return;
    }
    cout << endl << "Start of TEST(HSIPatternLoaderKapTest)" << endl;

    UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);
    PinML pins("AllPins");
    std::set<int> slotList;
    std::map<int, std::vector<unsigned int> > segChanToDumpMap;
    
    DIGITAL.SetTimeout(2);
    
    UnitTestSetupObjects setupObjects("TG_TestKap", "DCMask", "SerdesLevels", "PatSetup1");
    CHECK(setupObjects.Valid());
    
    if (setupObjects.Valid()) {
        
        // connect
        SERDES.Connect(pins, SERDES_DCL_TO_DUT);
        SERDES.SetDriveMode(pins, SERDES_DRV_MODE_PAT);
        
        PatternSetup setup1 = RunTime.GetActivePatternSetup();
        OpVar OpVar = OpVar::Find("TPins");
        if (OpVar.Valid()) {
            const Expression expr = OpVar.GetContent();
            if (expr.GetType() == SV_PIN) {
                PinML ee_tpins = expr.GetPinValue();
                setup1.SetActivePins(ee_tpins);
            }
        }
        
        
        // Run the patterns once before clearing pattern memory
        TMResultM resultM;
        TMResultM resultsM;
        
        DIGITAL.ClearActiveKeepAlivePattern();
        resultM =  DIGITAL.TestPattern(StringS("PatTestKap"), true, TM_PASS);
        CHECK_EQUAL (TM_PASS,resultM);
        Breakpoint("AfterBurstNoKap");
        
        
        UTLDigitalSlice digSlice(0,1);
        // verify the sequence does not contain the KAP pattern
        
        
        
        
        // clear the pattern memory before loading the patterns (memory for JumpBurstMS and PatMS
        Breakpoint("BeforeClearPatMem");
        for ( unsigned int pindex = 0; pindex < NumKapPats; pindex++ ) {
            
            HSI_PatternLV* patlv1 = HSI_PatternLV::GetPatternLV(KapPatternLoaderPatternInfo[pindex], digSlice);
            CHECK(patlv1 != NULL);
            // clear the pattern memory before loading the patterns
            cout << "Clearing memory for pattern " << KapPatternLoaderPatternInfo[pindex] << endl;
            patlv1->ClearPatternMemory();
        }
        Breakpoint("AfterClearPatMem");
        
        
        
        // Modify the patterns and run them to cause the pattern to be loaded.
        for ( unsigned int ii = 0; ii < NumKapPats; ii++ ) {
            
            // modify data in the pattern to cause it to be loaded.
            UTL::Pattern pat(StringS(KapPatternLoaderPatternInfo[ii]));
            CHECK_EQUAL(pat.Valid(), true);
            bool bstatus = pat.SetMicroInstruction(0, StringS("RPT 6"));
            CHECK_EQUAL(bstatus, true);
            bstatus = pat.SetMicroInstruction(0, StringS("NOP"));
            CHECK_EQUAL(bstatus, true);
        }
        
        DIGITAL.SetActiveKeepAlivePattern(Pattern("PatKap"));
        
        resultM =  DIGITAL.TestPattern(StringS("PatTestKap"), true, TM_PASS);
        CHECK_EQUAL (TM_PASS,resultM);
        Breakpoint("After Enable KAP");
        
        // verify the kap pattern loaded and is running
        std::vector<int> expLoopCount;
        expLoopCount.push_back(1);
        expLoopCount.push_back(0xFFFF);
        VerifySequenceLoad (2, expLoopCount, true, true);
        DumpSlotUsage("VerifyPatSlotMapping after Clear");
        
        DIGITAL.AbortPattern();


        // execute a burst with KAP
        resultM =  DIGITAL.TestPattern(StringS("BurstPats_1_2"), true, TM_PASS);
        CHECK_EQUAL (TM_PASS,resultM);
        Breakpoint("After Burst with KAP");
        
        // verify the kap pattern loaded and is running
        int elc[7] = {1,10,1, 44, 1, 1, 0xFFFF};
        std::vector<int> expLoopCount2(elc, elc+7);
        VerifySequenceLoad (7, expLoopCount2, true, true);
        DumpSlotUsage("VerifyPatSlotMapping after Clear");
        
        DIGITAL.AbortPattern();


        
        HSI_PatternLV* kapPatLV = HSI_PatternLV::GetPatternLV("PatKap", digSlice);
        CHECK(kapPatLV != NULL);
        
        // verify pattern data for kapPat is loaded correctly
        bool verifyStatus = kapPatLV->VerifyPattern(digSlice);
        CHECK(verifyStatus == true);
        
        
        // verify the sequence contains the kap pattern
        
        
        DIGITAL.ClearActiveKeepAlivePattern();
        
        resultM =  DIGITAL.TestPattern(StringS("PatTestKap"), true, TM_PASS);
        CHECK_EQUAL (TM_PASS,resultM);
        
        // verify the sequence does not contain the KAP pattern
        expLoopCount.clear();
        VerifySequenceLoad (1, expLoopCount, false, false);

        // execute a burst without KAP
        resultM =  DIGITAL.TestPattern(StringS("BurstPats_1_2"), true, TM_PASS);
        CHECK_EQUAL (TM_PASS,resultM);
        Breakpoint("After Burst with KAP");
        
        // verify the kap pattern is not in the burst
        int elc3[6] = {1,10,1, 44, 1, 1};
        std::vector<int> expLoopCount3(elc3, elc3+6);
        VerifySequenceLoad (6, expLoopCount3, true, false);
        
        DIGITAL.AbortPattern();
        
        SERDES.Disconnect(pins, SERDES_DCL_TO_DUT);
	
    }
    ev_RunTime.Zap(TRUE);
    cout << "End of TEST(HSIPatternLoaderKapTest)" << endl << endl;
}




TEST(HSIPatternIncEditTest)
{
    if ((!(hut_debug_code & ENABLE_HSIPatternIncEditTest))) {
	cout << endl << "Skipping TEST(HSIPatternIncEditTest)" << endl << endl;
	return;
    }
    cout << endl << "Start of TEST(HSIPatternIncEditTest)" << endl;

    TestHSIPatternLoadInc("HSIPatternIncEditTest","TG_Test1", "PatSetup1", patModData, EV_DIM(patModData));
    TestHSIPatternLoadInc("HSIPatternIncEditTest_DR32","TG_Test1_DR32", "PatSetup1_DR32", patModData_DR32, EV_DIM(patModData_DR32), 32);
    TestHSIPatternLoadInc("HSIPatternIncEditTest_DR64","TG_Test1_DR64", "PatSetup1_DR64", patModData_DR64, EV_DIM(patModData_DR64), 64);
    TestHSIPatternLoadInc("HSIPatternIncEditTest_DR3","TG_Test1_DR3", "PatSetup1_DR3", patModData_DR3, EV_DIM(patModData_DR3), 3);
}






TEST(HSIMtdPatternLoaderTest)
{

    if ((!(hut_debug_code & ENABLE_HSIMTDPatternLoaderTest))) {
	cout << endl << "Skipping TEST(HSIMTDPatternLoaderTest)" << endl << endl;
	return;
    }
    cout << endl << "Start of TEST(HSIMTDPatternLoaderTest)" << endl;

    try {
        UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);

        PinML pins("AllLSPins");
        PinML hpins("AllHSIPins");
	std::set<int> slotList;
	std::map<int, std::vector<unsigned int> > segChanToDumpMap;

        DIGITAL.SetTimeout(2);


        EVO_Spec *spec = dynamic_cast<EVO_Spec*> (TR_FindSymbol ( "SpecTiming", EV_SPEC));
        spec->SetActiveCategory(1);

        // connect
        DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT);

        SERDES.Connect(hpins, SERDES_DCL_TO_DUT);
        SERDES.SetDriveMode(hpins, SERDES_DRV_MODE_PAT);

        UnitTestSetupObjects setupObjects("TF_TestMTD", "DCMask", "SerdesLevels", "PatSetupMTD");
	CHECK(setupObjects.Valid());
	if (setupObjects.Valid()) {
            

	    DIGITAL.SetTimeout(2);
	    TMResultM resultM;

            std::string patName("Pat1_MTD");
	    UTL::Pattern pat1("Pat1_MTD");
	    UTLPatternSupport patSupport(pat1.GetIdentifier());
	    int domainId = patSupport.GetDomainId(1);

            Breakpoint("BeforeClearPatMem");
            
            int dataRatio = 4;
            UTLDigitalSlice digSlice(domainId,dataRatio);
            HSI_PatternLV* patlv1 = HSI_PatternLV::GetPatternLV(patName.c_str(), digSlice);
            CHECK(patlv1 != NULL);

	    // we don't care about the result, only that the pattern load was done
	    (void)DIGITAL.TestPattern(StringS("Pat1_MTD"), true, TM_PASS);
	    Breakpoint("AfterBurst");

            bool verifyStatus = patlv1->VerifyPattern(digSlice);
            CHECK_EQUAL(true,verifyStatus);


            cout << "Clearing memory for pattern " << patName.c_str() << endl;
            patlv1->ClearPatternMemory();
            Breakpoint("AfterClearPatMem");
                
                
            // Modify the pattern and run them to cause them to be reloaded.
            // modify data in the pattern to cause it to be loaded.
            
            UTL::Pattern pat(patName.c_str());
            CHECK_EQUAL(pat.Valid(), true);


	    bool bstatus = pat.SetMicroInstructionForDomain(2, StringS("RPT 4"), StringS("D_80M"));
	    CHECK_EQUAL(bstatus, true);
	    bstatus = pat.SetMicroInstructionForDomain(2, StringS("NOP"), StringS("D_80M"));
	    CHECK_EQUAL(bstatus, true);
	    Breakpoint("AfterModMTD2_PatAD_D_80M");
	    bstatus = pat.SetMicroInstructionForDomain(5, StringS("RPT 10"), StringS("D_400M"));
	    CHECK_EQUAL(bstatus, true);
	    bstatus = pat.SetMicroInstructionForDomain(5, StringS("NOP"), StringS("D_400M"));
	    CHECK_EQUAL(bstatus, true);
            
            // run the pattern a verify if passes, this loads and executes the pattern.
            (void)DIGITAL.TestPattern(StringS(patName.c_str()), true, TM_PASS);
            Breakpoint("AfterBurst2");
            
            // verify the pattern data is loaded correctly.
            
            verifyStatus = patlv1->VerifyPattern(digSlice);
            CHECK_EQUAL(true,verifyStatus);
        }
        
    }
    UTL_COSMOS_HANDLE_EXCEPTIONS(NO_SITES, UTL_VOID);

    cout << "End of TEST(GXMtdPatternLoaderTest)" << endl;
}





