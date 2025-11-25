//-----------------------------------------------------------------------------
// DMDMiscTestLIB.cpp
//-----------------------------------------------------------------------------
// This unit tests the miscellaneous  functionality of the Dpin96  driver.
// The test requires an Odd-Even loadboard, since it drives on  odd pins and compares on evens.
// It runs on a single Dpin96 board in slot 0, and has 2 sites: pins[0..31] for site 1 and pins[32..63] for site 2
// Requires a tester with at least 1 dibu board, in order to pass.
//-----------------------------------------------------------------------------

#ifndef RUNTIMEDATA_HXX
#include <RunTimeData.hxx>
#endif

// Unison includes

// Legacy Diamond includes
#include <CInstrumentManager.h>
#include <vector>
#include <string>
#include <map>                               //    STL vector class
#include <vector>                            //    STL vector class
#include "CSCDPIN96PVB.h"
#include "DMD_PatternLV.h"


//#include <DMD_DigCaptMemMgr.h>
 using namespace std;

#include <unit_test/LtxUtso.h>
#include <boost/timer/timer.hpp>

class OpcodeData_t 
{
public:
   unsigned int condition;
   unsigned int opCode;
   unsigned int operand;
};



struct OpcodeData_t vld_MiscPat[] = {
    { 0x0, CSCDPIN96PVB::Inc , 0x0 }, 
    { 0x0, CSCDPIN96PVB::Inc , 0x0 }, 
    { 0x0, CSCDPIN96PVB::Inc , 0x0 }, 
    { 0x0, CSCDPIN96PVB::Inc , 0x0 }, 
    { 0x0, CSCDPIN96PVB::Inc , 0x0 }, 
    { 0x0, CSCDPIN96PVB::Inc , 0x0 }, 
    { 0x0, CSCDPIN96PVB::Inc , 0x0 }, 
    { 0x0, CSCDPIN96PVB::Inc , 0x0 }, 
    { 0x0, CSCDPIN96PVB::Inc , 0x0 }, 
    { 0x0, CSCDPIN96PVB::Inc , 0x0 }, 
    { 0x0, CSCDPIN96PVB::Inc , 0x0 }, 
    { 0x0, CSCDPIN96PVB::Inc , 0x0 },
    { 0x0, CSCDPIN96PVB::Inc , 0x0 }, 
    { 0x0, CSCDPIN96PVB::Inc , 0x0 }, 
    { 0x0, CSCDPIN96PVB::Inc , 0x0 }, 
    { 0x0, CSCDPIN96PVB::Inc , 0x0 }, 
    { 0x0, CSCDPIN96PVB::Inc , 0x0 }, 
    { 0x0, CSCDPIN96PVB::Inc , 0x0 }, 
    { 0x0, CSCDPIN96PVB::Inc , 0x0 }, 
    { 0x0, CSCDPIN96PVB::Inc , 0x0 }, 
    { 0x0, CSCDPIN96PVB::Inc , 0x0 }, 
    { 0x0, CSCDPIN96PVB::Inc , 0x0 }, 
    { 0x0, CSCDPIN96PVB::Inc , 0x0 }, 
    { 0x0, CSCDPIN96PVB::Inc , 0x0 }, 
    { 0x0, CSCDPIN96PVB::Inc , 0x0 }, 
    { 0x0, CSCDPIN96PVB::Inc , 0x0 }, 
    { 0x0, CSCDPIN96PVB::Inc , 0x0 }, 
    { 0x0, CSCDPIN96PVB::Inc , 0x0 }, 
    { 0x0, CSCDPIN96PVB::Inc , 0x0 }, 
    { 0x0, CSCDPIN96PVB::Inc , 0x0 }, 
    { 0x0, CSCDPIN96PVB::Inc , 0x0 }, 
    { 0x0, CSCDPIN96PVB::Inc , 0x0 }, 
    { 0x0, CSCDPIN96PVB::Inc , 0x0 }, 
    { 0x0, CSCDPIN96PVB::Inc , 0x0 }, 
    { 0x0, CSCDPIN96PVB::Inc , 0x0 }, 
    { 0x0, CSCDPIN96PVB::Inc , 0x0 }, 
    { 0x0, CSCDPIN96PVB::Inc , 0x0 }, 
    { 0x0, CSCDPIN96PVB::Inc , 0x0 }, 
    { 0x0, CSCDPIN96PVB::Inc , 0x0 }, 
    { 0x0, CSCDPIN96PVB::Inc , 0x0 }, 
    { 0x0, CSCDPIN96PVB::Inc , 0x0 }, 
    { 0x0, CSCDPIN96PVB::Inc , 0x0 }, 
    { 0x0, CSCDPIN96PVB::Inc , 0x0 }, 
    { 0x0, CSCDPIN96PVB::Inc , 0x0 }, 
    { 0x0, CSCDPIN96PVB::Inc , 0x0 }, 
    { 0x0, CSCDPIN96PVB::Inc , 0x0 }, 
    { 0x0, CSCDPIN96PVB::Inc , 0x0 }, 
    { 0x0, CSCDPIN96PVB::Inc , 0x0 }, 
    { 0x0, CSCDPIN96PVB::Inc , 0x0 }, 
    { 0x0, CSCDPIN96PVB::Inc , 0x0 }, 
    { 0x0, CSCDPIN96PVB::Inc , 0x0 }, 
    { 0x0, CSCDPIN96PVB::Inc , 0x0 }, 
    { 0x0, CSCDPIN96PVB::Inc , 0x0 }, 
    { 0x0, CSCDPIN96PVB::Inc , 0x0 }, 
    { 0x0, CSCDPIN96PVB::Return, 8 },  // rpt 10
    { 0x0, CSCDPIN96PVB::Inc , 0x0 }, 




};


struct OpcodeData_t vld_MiscPat2[] = {
    { 0x0, CSCDPIN96PVB::Inc , 0x0 }, 
    { 0x0, CSCDPIN96PVB::Inc , 0x0 }, 
    { 0x0, CSCDPIN96PVB::Inc , 0x0 }, 
    { 0x0, CSCDPIN96PVB::Inc , 0x0 }, 
    { 0x0, CSCDPIN96PVB::Inc , 0x0 }, 
    { 0x0, CSCDPIN96PVB::Inc , 0x0 }, 
    { 0x0, CSCDPIN96PVB::Inc , 0x0 }, 
    { 0x0, CSCDPIN96PVB::Inc , 0x0 }, 
    { 0x0, CSCDPIN96PVB::Inc , 0x0 }, 
    { 0x0, CSCDPIN96PVB::Inc , 0x0 }, 
    { 0x0, CSCDPIN96PVB::Inc , 0x0 }, 
    { 0x0, CSCDPIN96PVB::Inc , 0x0 },
    { 0x0, CSCDPIN96PVB::Inc , 0x0 }, 
    { 0x0, CSCDPIN96PVB::Inc , 0x0 }, 
    { 0x0, CSCDPIN96PVB::Inc , 0x0 }, 
    { 0x0, CSCDPIN96PVB::Inc , 0x0 }, 
    { 0x0, CSCDPIN96PVB::Inc , 0x0 }, 
    { 0x0, CSCDPIN96PVB::Inc , 0x0 }, 
    { 0x0, CSCDPIN96PVB::Inc , 0x0 }, 
    { 0x0, CSCDPIN96PVB::Inc , 0x0 }, 
    { 0x0, CSCDPIN96PVB::Inc , 0x0 }, 
    { 0x0, CSCDPIN96PVB::Inc , 0x0 }, 
    { 0x0, CSCDPIN96PVB::Inc , 0x0 }, 
    { 0x0, CSCDPIN96PVB::Inc , 0x0 }, 
    { 0x0, CSCDPIN96PVB::Inc , 0x0 }, 
    { 0x0, CSCDPIN96PVB::Inc , 0x0 }, 
    { 0x0, CSCDPIN96PVB::Inc , 0x0 }, 
    { 0x0, CSCDPIN96PVB::Inc , 0x0 }, 
    { 0x0, CSCDPIN96PVB::Inc , 0x0 }, 
    { 0x0, CSCDPIN96PVB::Inc , 0x0 }, 
    { 0x0, CSCDPIN96PVB::Inc , 0x0 }, 
    { 0x0, CSCDPIN96PVB::Inc , 0x0 }, 
    { 0x0, CSCDPIN96PVB::Inc , 0x0 }, 
    { 0x0, CSCDPIN96PVB::Inc , 0x0 }, 
    { 0x0, CSCDPIN96PVB::Inc , 0x0 }, 
    { 0x0, CSCDPIN96PVB::Inc , 0x0 }, 
    { 0x0, CSCDPIN96PVB::Inc , 0x0 }, 
    { 0x0, CSCDPIN96PVB::Inc , 0x0 }, 
    { 0x0, CSCDPIN96PVB::Inc , 0x0 }, 
    { 0x0, CSCDPIN96PVB::Inc , 0x0 }, 
    { 0x0, CSCDPIN96PVB::Inc , 0x0 }, 
    { 0x0, CSCDPIN96PVB::Inc , 0x0 }, 
    { 0x0, CSCDPIN96PVB::Inc , 0x0 }, 
    { 0x0, CSCDPIN96PVB::Inc , 0x0 }, 
    { 0x0, CSCDPIN96PVB::Inc , 0x0 }, 
    { 0x0, CSCDPIN96PVB::Inc , 0x0 }, 
    { 0x0, CSCDPIN96PVB::Inc , 0x0 }, 
    { 0x0, CSCDPIN96PVB::Inc , 0x0 }, 
    { 0x0, CSCDPIN96PVB::Inc , 0x0 }, 
    { 0x0, CSCDPIN96PVB::Inc , 0x0 }, 
    { 0x0, CSCDPIN96PVB::Inc , 0x0 }, 
    { 0x0, CSCDPIN96PVB::Inc , 0x0 }, 
    { 0x0, CSCDPIN96PVB::Return, 8 },  // rpt 10
    { 0x0, CSCDPIN96PVB::Inc , 0x0 }, 
};

struct OpcodeData_t vld_ModifyPat[] = {
    { 0x0, CSCDPIN96PVB::Inc , 0x0 }, 
    { 0x0, CSCDPIN96PVB::Inc , 0x0 }, 
    { 0x0, CSCDPIN96PVB::Inc , 0x0 }, 
    { 0x0, CSCDPIN96PVB::Inc , 0x0 }, 
    { 0x0, CSCDPIN96PVB::Inc , 0x0 }, 
    { 0x0, CSCDPIN96PVB::Inc , 0x0 }, 
    { 0x0, CSCDPIN96PVB::Inc , 0x0 }, 
    { 0x0, CSCDPIN96PVB::Inc , 0x0 }, 
    { 0x0, CSCDPIN96PVB::Inc , 0x0 }, 
    { 0x0, CSCDPIN96PVB::Inc , 0x0 }, 
    { 0x0, CSCDPIN96PVB::Inc , 0x0 }, 
    { 0x0, CSCDPIN96PVB::Inc , 0x0 },
    { 0x0, CSCDPIN96PVB::Inc , 0x0 }, 
    { 0x0, CSCDPIN96PVB::Inc , 0x0 }, 
    { 0x0, CSCDPIN96PVB::Inc , 0x0 }, 
    { 0x0, CSCDPIN96PVB::Inc , 0x0 }, 
    { 0x0, CSCDPIN96PVB::Inc , 0x0 }, 
    { 0x0, CSCDPIN96PVB::Inc , 0x0 }, 
    { 0x0, CSCDPIN96PVB::Inc , 0x0 }, 
    { 0x0, CSCDPIN96PVB::Inc , 0x0 }, 
    { 0x0, CSCDPIN96PVB::Inc , 0x0 }, 
    { 0x0, CSCDPIN96PVB::Inc , 0x0 }, 
    { 0x0, CSCDPIN96PVB::Inc , 0x0 }, 
    { 0x0, CSCDPIN96PVB::Inc , 0x0 }, 
    { 0x0, CSCDPIN96PVB::Inc , 0x0 }, 
    { 0x0, CSCDPIN96PVB::Inc , 0x0 }, 
    { 0x0, CSCDPIN96PVB::Inc , 0x0 }, 
    { 0x0, CSCDPIN96PVB::Inc , 0x0 }, 
    { 0x0, CSCDPIN96PVB::Inc , 0x0 }, 
    { 0x0, CSCDPIN96PVB::Inc , 0x0 }, 
    { 0x0, CSCDPIN96PVB::Inc , 0x0 }, 
    { 0x0, CSCDPIN96PVB::Inc , 0x0 }, 
    { 0x0, CSCDPIN96PVB::Inc , 0x0 }, 
    { 0x0, CSCDPIN96PVB::Inc , 0x0 }, 
    { 0x0, CSCDPIN96PVB::Inc , 0x0 }, 
    { 0x0, CSCDPIN96PVB::Inc , 0x0 }, 
    { 0x0, CSCDPIN96PVB::Inc , 0x0 }, 
    { 0x0, CSCDPIN96PVB::Inc , 0x0 }, 
    { 0x0, CSCDPIN96PVB::LoopStart1 , 0x8 },  // loopA 10
    { 0x0, CSCDPIN96PVB::Inc , 0x0 }, 
    { 0x0, CSCDPIN96PVB::Inc , 0x0 }, 
    { 0x0, CSCDPIN96PVB::Inc , 0x0 }, 
    { 0x0, CSCDPIN96PVB::Inc , 0x0 }, 
    { 0x0, CSCDPIN96PVB::Inc , 0x0 }, 
    { 0x0, CSCDPIN96PVB::Inc , 0x0 }, 
    { 0x0, CSCDPIN96PVB::Inc , 0x0 }, 
    { 0x0, CSCDPIN96PVB::Inc , 0x0 }, 
    { 0x0, CSCDPIN96PVB::Inc , 0x0 }, 
    { 0x0, CSCDPIN96PVB::Inc , 0x0 }, 
    { 0x0, CSCDPIN96PVB::Inc , 0x0 }, 
    { 0x0, CSCDPIN96PVB::Inc , 0x0 },
    { 0x0, CSCDPIN96PVB::Inc , 0x0 }, 
    { 0x0, CSCDPIN96PVB::LoopEnd1, 0x0 }, 
    { 0x0, CSCDPIN96PVB::Inc , 0x0 }, // EndLoopA 
    { 0x0, CSCDPIN96PVB::Return , 8 }, // RPT 10
    { 0x0, CSCDPIN96PVB::Inc , 0x0 }, 
    { 0x0, CSCDPIN96PVB::Inc , 0x0 }, 
    { 0x0, CSCDPIN96PVB::Inc , 0x0 }, 
    { 0x0, CSCDPIN96PVB::Inc , 0x0 }, 
    { 0x0, CSCDPIN96PVB::Inc , 0x0 }, 
    { 0x0, CSCDPIN96PVB::Inc , 0x0 }, 
    { 0x0, CSCDPIN96PVB::Inc , 0x0 }, 
    { 0x0, CSCDPIN96PVB::Inc , 0x0 }, 
    { 0x0, CSCDPIN96PVB::Inc , 0x0 }, 
    { 0x0, CSCDPIN96PVB::Inc , 0x0 }, 
    { 0x0, CSCDPIN96PVB::Inc , 0x0 }, 
    { 0x0, CSCDPIN96PVB::Inc , 0x0 }, 
    { 0x0, CSCDPIN96PVB::Inc , 0x0 }, 
    { 0x0, CSCDPIN96PVB::Inc , 0x0 }, 
    { 0x0, CSCDPIN96PVB::Inc , 0x0 }, 
    { 0x0, CSCDPIN96PVB::Inc , 0x0 }, 
    { 0x0, CSCDPIN96PVB::Inc , 0x0 }, 
    { 0x0, CSCDPIN96PVB::Inc , 0x0 }, 
    { 0x0, CSCDPIN96PVB::Inc , 0x0 }, 
    { 0x0, CSCDPIN96PVB::Inc , 0x0 }, 
    { 0x0, CSCDPIN96PVB::Inc , 0x0 }, 
    { 0x0, CSCDPIN96PVB::Inc , 0x0 }, 
    { 0x0, CSCDPIN96PVB::Inc , 0x0 }, 
    { 0x0, CSCDPIN96PVB::Inc , 0x0 }, 
    { 0x0, CSCDPIN96PVB::Inc , 0x0 }, 
    { 0x0, CSCDPIN96PVB::Inc , 0x0 }, 
    { 0x0, CSCDPIN96PVB::Inc , 0x0 }, 
    { 0x0, CSCDPIN96PVB::Inc , 0x0 }, 
    { 0x0, CSCDPIN96PVB::Inc , 0x0 }, 
    { 0x0, CSCDPIN96PVB::Inc , 0x0 }, 
    { 0x0, CSCDPIN96PVB::Inc , 0x0 }, 
    { 0x0, CSCDPIN96PVB::Inc , 0x0 }, 
    { 0x0, CSCDPIN96PVB::Inc , 0x0 }, 
    { 0x0, CSCDPIN96PVB::Inc , 0x0 }, 
    { 0x0, CSCDPIN96PVB::Inc , 0x0 },
    { 0x0, CSCDPIN96PVB::Inc , 0x0 }, 
};



OpcodeData_t *modDataPtr;

void vldCallback(unsigned int* microInstrs, unsigned int num_elements)
{
    
    IMPORT_UT_CONTEXT();
    
    static int count = 0;
    
    // only interested in OPCODE packets at this time
    count++;
    modDataPtr = NULL;
    switch (count) {
    case 1:
	modDataPtr = &vld_MiscPat[0];
	cout << "-------------------------------------------------" << endl;
	cout << " Comparing instruction: MiscPat " << endl;
	cout << "-------------------------------------------------" << endl;
	break;
    case 2:
	modDataPtr = &vld_MiscPat2[0];
	cout << "-------------------------------" << endl;
	cout << " Comparing instruction: MiscPat2" << endl;
	cout << "-------------------------------" << endl;
	break;
    case 3:
	modDataPtr = &vld_MiscPat[0];
	cout << "-------------------------------" << endl;
	cout << " Comparing instruction: MiscPat3" << endl;
	cout << "-------------------------------" << endl;
	break;
    case 4:
	modDataPtr = &vld_MiscPat2[0];
	cout << "-------------------------------" << endl;
	cout << " Comparing instruction: MiscPat4" << endl;
	cout << "-------------------------------" << endl;
	break;
    case 5:
	modDataPtr = &vld_ModifyPat[0];
	cout << "-------------------------------" << endl;
	cout << " Comparing instruction: ModifyPat" << endl;
	cout << "-------------------------------" << endl;
	break;

    default: 
	break;
    }
    
    if (modDataPtr == NULL) {
	return;
    }
    
    // get # of opcodes
    int numOpCodes = num_elements;
    for (int ii = 0; ii < numOpCodes; ++ii)   {
	unsigned int operand =    (*microInstrs &  DMDOperandMask);
	microInstrs++;
	unsigned int opcode =     (*microInstrs &  DMDOpcodeMask);
	unsigned int condition =  ((*microInstrs >> DMDCondShift) & DMDCondMask);
	microInstrs++;
	
	
	if( modDataPtr->opCode != opcode ) {
	    fprintf (stdout, "expected opCode[%d] = %X,  opcode = %X \n", ii,  modDataPtr->opCode, opcode);
	}
	if( modDataPtr->operand != operand ) {
	    fprintf (stdout, "expected operand[%d] = %X,  operand = %X \n", ii,  modDataPtr->operand, operand);
	}
	if( modDataPtr->condition != condition) {
	    fprintf (stdout, "expected condition[%d] = %X,  condition = %X \n", ii,  modDataPtr->condition, condition);
	}
	
	CHECK_EQUAL( modDataPtr->opCode, opcode);
	CHECK_EQUAL( modDataPtr->operand, operand);
	CHECK_EQUAL( modDataPtr->condition, condition);
	++modDataPtr;
    }
}


//-----------------------------------------------------------------------------
// Support functions
//-----------------------------------------------------------------------------
namespace {
  UTL_DRIVER_MANAGER *dvrMgr = UTL_DRIVER_MANAGER::GetDriverManager();

  // return true is on simulator
  bool isSim() {
    static bool isSim = dvrMgr->isSimulator();
    return isSim;
  }

  // <add local helpers here>
}

bool IsEUT()
{
    static bool eut(UTL::SYS.GetProgramFileName().Length() == 0);
    return eut;
}


void Breakpoint (const char* BPName)
{
    if (RunTime.BreakpointActive(BPName)) 
    {
        StringS UserStr = "At Breakpoint: ";
        UserStr += BPName;
        RunTime.Breakpoint(BPName, UserStr);
    }
}


bool is32M(SITE site)
{
    CSCInstrumentManager* instrMgr = CSCInstrumentManager::getIMInstance();
    CSCRM_ResMap* resMap = CSCRM_ResMap::getInterface();

    // get the Diamond signal ID of the first pin in the currently active Pattern Sequence pin group
    PinML pins = RunTime.GetActivePatternSetup().GetPatternPins();
    utl_IPinML iPins = UTL_GetInternalPinML(pins);
    utl_IPinMLIter piter = iPins.Begin(site);
    csc::SignalID signalId = UTL_DMDGetSignalID(*piter);

    // get the Diamond resource ID for the signal ID
    int dmdSite = (int) site - 1;
    std::vector<CSCRM_ResChannelPair*> *resChannels = resMap->getResChannel(signalId, dmdSite);
    csc::ResID resourceId = (*resChannels)[0]->getResource();

    // get the vector memory size of the board containing the resource ID
    CSCRM_ResourceInfo* resInfo = resMap->getResourceInfoByID(resourceId);
    csc::Slot slotNum = resInfo->getSlot();
    csc::VecMemSize memSize = instrMgr->getVMemDepth(csc::keInstrumentType_DPin96, slotNum);

    return ( (memSize == CSCCardImpBase::VM_32M) || (memSize == CSCCardImpBase::VM_64M) );
}

bool has32M()
{
    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
        if (is32M(*siteItr)) {
            return true;
        }
    }
    return false;
}




void DumpCaptureAsTable(DigitalPackedFailsStruct& CycleData, const PinML& Pins, const DigitalPackModeS& PackMode)
{
    int nPins = Pins.GetNumPins();
    unsigned nativeWordSize = sizeof(unsigned) * 8;
    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {

        unsigned cycleCnt = CycleData.CycleCount[*siteItr];
        unsigned dataWordSize = CycleData.DataWordSize[*siteItr];

        printf("  ---- Cycle Data for Site %d, Total Cycles = %d, DataWordSize = %d ----\n",
            (int) *siteItr, cycleCnt, dataWordSize);

        for (unsigned cyc = 0; cyc < cycleCnt; cyc++) {
            unsigned cycle = CycleData.FailCycles[*siteItr].Valid() ? CycleData.FailCycles[*siteItr][cyc] : cyc + 1;
            printf("    Cycle %-4d: ", cycle);
            for (int pin = 0; pin < nPins; pin++) {
                unsigned recordIdx = (PackMode == DIGITAL_PACK_BY_CYCLE) ? cyc : pin;
                unsigned bitIdx = (PackMode == DIGITAL_PACK_BY_CYCLE) ? pin : cyc;
                unsigned bit = 0x80000000 >> (bitIdx % nativeWordSize);
                unsigned word = (bitIdx / nativeWordSize) + (recordIdx * dataWordSize);
                printf("%d", (CycleData.Data[*siteItr][word] & bit) ? 1 : 0);
            }
            printf("\n");
        }
    }
}

void DumpCaptureByPinNames(DigitalPackedFailsStruct& CycleData, const PinML& Pins, const DigitalPackModeS& PackMode)
{
    int nPins = Pins.GetNumPins();
    unsigned nativeWordSize = sizeof(unsigned) * 8;
    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {

        unsigned cycleCnt = CycleData.CycleCount[*siteItr];
        unsigned dataWordSize = CycleData.DataWordSize[*siteItr];

        printf("  ---- Cycle Data for Site %d, Total Cycles = %d, DataWordSize = %d ----\n",
            (int) *siteItr, cycleCnt, dataWordSize);

        for (unsigned cyc = 0; cyc < cycleCnt; cyc++) {
            unsigned cycle = CycleData.FailCycles[*siteItr].Valid() ? CycleData.FailCycles[*siteItr][cyc] : cyc + 1;
            printf("    Cycle %d, Pins:", cycle);
            int sigCnt = 0;
            for (int pin = 0; pin < nPins; pin++) {
                unsigned recordIdx = (PackMode == DIGITAL_PACK_BY_CYCLE) ? cyc : pin;
                unsigned bitIdx = (PackMode == DIGITAL_PACK_BY_CYCLE) ? pin : cyc;
                unsigned bit = 0x80000000 >> (bitIdx % nativeWordSize);
                unsigned word = (bitIdx / nativeWordSize) + (recordIdx * dataWordSize);
                if (CycleData.Data[*siteItr][word] & bit) {
                    StringS signalName = Pins[pin].GetName();
                    printf(((sigCnt++ % 16) == 0 ? "\n      %s" : ", %s"), (const char *) signalName);
                }
            }
            printf("\n");
        }
    }
}



TMResultM CheckCaptureData (StringS &cap_ref, UnsignedM &expected_word_count, UnsignedM1D &expected_data, StringS dlog_message)
{
    TMResultM capture_result = TM_PASS;

    BoolM expected_time_out (false);
    BoolM actual_time_out = DIGITAL.WaitForCapture(cap_ref);
    StringS DlogComment = "Testing timeout for: ";
    DlogComment += dlog_message;
    IntS MinorId (100);
    TMResultM local_result = DLOG.Value (actual_time_out, expected_time_out, expected_time_out, UTL_VOID, DlogComment, UTL_VOID, UTL_VOID, MinorId);
    DLOG.AccumulateResults (capture_result, local_result);

    UnsignedM actual_word_count;
    DIGITAL.ReadCaptureWordCount(cap_ref, actual_word_count, expected_word_count);
    DlogComment = "Testing word count for: ";
    DlogComment += dlog_message;
    MinorId = 101;
    local_result = DLOG.Value (actual_word_count, expected_word_count, expected_word_count, UTL_VOID, DlogComment, UTL_VOID, UTL_VOID, MinorId);
    DLOG.AccumulateResults (capture_result, local_result);

    Sites saved_sites = ActiveSites;
    Sites active_sites = ActiveSites;
    for (SiteIter s1 = saved_sites.Begin(); !s1.End(); ++s1)
	if (actual_time_out[*s1] == true)
	    active_sites = active_sites - *s1;
    
    if (active_sites != NO_SITES) {
	RunTime.SetActiveSites(active_sites);
	unsigned int num_words = expected_word_count[*(ActiveSites.Begin())];
	UnsignedM1D actual_data(num_words);
	DIGITAL.ReadCapture(cap_ref, actual_data, expected_data);
	DlogComment = "Testing capture data for: ";
	DlogComment += dlog_message;
	MinorId = 102;
	for (int kk=0; kk<expected_data.GetSize(); ++kk) {
	    local_result = DLOG.Value (actual_data[kk], expected_data[kk], expected_data[kk], UTL_VOID, DlogComment, UTL_VOID, UTL_VOID, MinorId);
	    DLOG.AccumulateResults (capture_result, local_result);
	}
	if (saved_sites.GetNumSites() > 0 )
	    RunTime.SetActiveSites(saved_sites);
    }
    return capture_result;
}

//------------------------------------------------------------------------------
//  Tests
//------------------------------------------------------------------------------

// Must be first test - Test the default status values
TEST(DMDMiscTestMisc)
{
    if(IsEUT()) {
	DMD_PatternLV::testPortRegisterVldCallback( &vldCallback );
	UnitTestSetupObjects setupObjects("PWTFlow_OnStart_0_0__0", "Mask1", "pwt_levels1", "SetupVLSI");
	CHECK(setupObjects.Valid());
    }
    else
	return;

    // run on tester and simulator
    FloatS DefaultInvalidFloat = 8589934592.0; // default value 2**33 per syntax document
    IntS DefaultInvalidInt =  2147483630;
    FloatS DefaultTimeout = 600.0;
    FloatS tempFloat;
    IntS tempInt;
    static bool bFirstTime = true;

    cout << "--------------------------------" << endl;
    cout << "Start of DMD Misc tests         " << endl;
    cout << "--------------------------------" << endl;

    cout << "Testing Get/SetInvalidFloatValue()" << endl;

    if( bFirstTime ) {
        tempFloat = DIGITAL.GetInvalidFloatValue();
        CHECK( tempFloat == DefaultInvalidFloat );
        if(tempFloat != DefaultInvalidFloat )
            cout << "    GetInvalidFloatValue() default should be: " << DefaultInvalidFloat << "  read back value was: " << tempFloat << endl;
    }

    DIGITAL.SetInvalidFloatValue( -1.234 );
    tempFloat = DIGITAL.GetInvalidFloatValue();
    CHECK( -1.234 ==  tempFloat );
    if( -1.234 !=  tempFloat )
        cout << "    SetInvalidFloatValue to: -1.234 " <<  "  read back value was: " << tempFloat << endl;

    DIGITAL.SetInvalidFloatValue( 1.234 );
    tempFloat = DIGITAL.GetInvalidFloatValue();
    CHECK( 1.234 ==  tempFloat );
    if( 1.234 !=  tempFloat )
        cout << "    SetInvalidFloatValue to: 1.234 " <<  "  read back value was: " << tempFloat << endl;

    cout << "Testing Get/SetInvalidIntgerValue()" << endl;

    if( bFirstTime ) {
        tempInt = DIGITAL.GetInvalidIntegerValue();
        CHECK( tempInt == DefaultInvalidInt );
        if(tempInt != DefaultInvalidInt )
            cout << "    GetInvalidIntegerValue() default should be: " << DefaultInvalidInt << "  read back value was: " << tempInt << endl;
    }
    
    DIGITAL.SetInvalidIntegerValue( -1234 );
    tempInt = DIGITAL.GetInvalidIntegerValue();
    CHECK( -1234 ==  tempInt );
    if( -1234 !=  tempInt )
        cout << "    SetInvalidIntegerValue to: -1234 " <<  "  read back value was: " << tempInt << endl;

    DIGITAL.SetInvalidIntegerValue( 1234 );
    tempInt = DIGITAL.GetInvalidIntegerValue();
    CHECK( 1234 ==  tempInt );
    if( 1234 !=  tempInt )
        cout << "    SetInvalidIntegerValue to: 1234 " <<  "  read back value was: " << tempInt << endl;

    cout << "Testing Get/SetTimeout()" << endl;

    if( bFirstTime ) {
        tempFloat = DIGITAL.GetTimeout();
        CHECK( tempFloat == DefaultTimeout);
        if( tempFloat != DefaultTimeout)
            cout << "    Default Timeout  value should be:  " <<  DefaultTimeout << "  read back value was: " << tempFloat << endl;
    }

    DIGITAL.SetTimeout(1.234);
    tempFloat = DIGITAL.GetTimeout();
    CHECK( tempFloat == 1.234);
    if( tempFloat != 1.234)
        cout << "   Set Timeout  value to: 1.234 " <<  "  read back value was: " << tempFloat << endl;

    DIGITAL.SetTimeout(601.0);
    tempFloat = DIGITAL.GetTimeout();
    CHECK( tempFloat == 1.234);
    if( tempFloat != 1.234)
        cout << "    SetTimeout to invalid value of 601, should readback previous value of: 1.234 " <<  "  read back value was: " << tempFloat << endl;

    DIGITAL.SetTimeout(-1.0);
    tempFloat = DIGITAL.GetTimeout();
    CHECK( tempFloat == 1.234);
    if( tempFloat != 1.234)
        cout << "    SetTimeout to invalid value of -1.0, should readback previous value of: 1.234 " <<  "  read back value was: " << tempFloat << endl;

    bFirstTime = false;
    cout << endl << "DMD Misc tests complete"  << endl << endl;

    ev_RunTime.Zap();

}

TEST(DMDMiscTestMC)
{
    // run on tester only
    //    if (isSim())
    //        return;

    std::cout << "Start of PHX ModifyRepeatCounter HUT tests" << std::endl;
    //bool onTester = evc_RunTime::ConnectedToTester();

    UnitTestSetupObjects setupObjects("PWTFlow_OnStart_0_0__0", "Mask1", "pwt_levels1", "SetupVLSI");
    CHECK(setupObjects.Valid());
    if (setupObjects.Valid()) {
        DIGITAL.SetTimeout(10);
        PinML allPins =  RunTime.GetActivePatternSetup().GetPatternPins();
        DIGITAL.Connect(allPins, DIGITAL_DCL_TO_DUT);
        TMResultM resultsM;

        CSCInstrumentManager* instrMgr = CSCInstrumentManager::getIMInstance();

	//-----------------------------------------------------------------------------------------------------------------
	// Test ModifyRepeatCounter and ModifyLoopCounter for Passing Thread
	//-----------------------------------------------------------------------------------------------------------------

        cout << "----------------------------------------------" << endl;
        cout << " Running original patterns (expected to pass )" << endl;
        cout << "----------------------------------------------" << endl;
	int expectedCycleCount =0;
	int cycleCount =0;
     
        resultsM = DIGITAL.TestPattern(StringS("ThreadPassingModify"), false, TM_PASS);

	if (isSim() == false) {
	    CHECK(resultsM == TM_PASS);
	    if (resultsM != TM_PASS) {
		for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
		    cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultsM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultsM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS" << endl;
		}
	    }
	    expectedCycleCount = has32M() ? 309 : 312;
	    cycleCount = instrMgr->getTotalCycleCount();
	    CHECK(cycleCount == expectedCycleCount);
	    if (cycleCount != expectedCycleCount) {
		cout << "Normal burst (TestPattern) cycle count = " << cycleCount;
		cout << ".  Expected = " << expectedCycleCount << endl;
	    }
	}
        Breakpoint("AfterBurstPass");

        //-----------------------------------------------------------------------------------------------------------------
        cout << "----------------------------------------------" << endl;
        cout << "  Modifying RPT Counter from 10 to 30" << endl;
        cout << "----------------------------------------------" << endl;
        UnsignedM value = 30;
			          
        DIGITAL.ModifyRepeatCounter("ModifyRptPat.PREV",value); 

        resultsM = DIGITAL.TestPattern(StringS("ThreadPassingModify"), false, TM_PASS);
        
	if (isSim() == false) {
	    CHECK(resultsM == TM_PASS);
	    if (resultsM != TM_PASS) {
		for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
		    cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultsM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultsM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_FAIL" << endl;
		}
	    }
	    expectedCycleCount = has32M() ? 329 : 332;
	    cycleCount = instrMgr->getTotalCycleCount();
	    CHECK(cycleCount == expectedCycleCount);
	    if (cycleCount != expectedCycleCount) {
		cout << "Modified burst (TestPattern) cycle count = " << cycleCount;
		cout << ".  Expected = " << expectedCycleCount << endl;
	    }
        }
        Breakpoint("AfterChageRepeatCounter30RepeatPass");

        //-----------------------------------------------------------------------------------------------------------------
        cout << "----------------------------------------------" << endl;
        cout << "  Modifying RPT Counter from 30 to 1" << endl;
        cout << "----------------------------------------------" << endl;
        value = 1;
			          
        DIGITAL.ModifyRepeatCounter("ModifyRptPat.PREV",value); 

        resultsM = DIGITAL.TestPattern(StringS("ThreadPassingModify"), false, TM_PASS);
        
	if (isSim() == false) {
	    CHECK(resultsM == TM_PASS);
	    if (resultsM != TM_PASS) {
		for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
		    cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultsM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultsM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_FAIL" << endl;
		}
	    }
	    expectedCycleCount = has32M() ? 300 : 303;
	    cycleCount = instrMgr->getTotalCycleCount();
	    CHECK(cycleCount == expectedCycleCount);
	    if (cycleCount != expectedCycleCount) {
		cout << "Modified burst (TestPattern) cycle count = " << cycleCount;
		cout << ".  Expected = " << expectedCycleCount << endl;
	    }
        }
        Breakpoint("AfterChageRepeatCounter1RepeatPass");


        //-----------------------------------------------------------------------------------------------------------------
        cout << "----------------------------------------------" << endl;
        cout << "  Modifying RPT Counter from 1 to 30" << endl;
        cout << "----------------------------------------------" << endl;
        value = 30;
			          
        DIGITAL.ModifyRepeatCounter("ModifyRptPat.PREV",value); 

        resultsM = DIGITAL.TestPattern(StringS("ThreadPassingModify"), false, TM_PASS);
        
	if (isSim() == false) {
	    CHECK(resultsM == TM_PASS);
	    if (resultsM != TM_PASS) {
		for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
		    cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultsM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultsM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_FAIL" << endl;
		}
	    }
	    expectedCycleCount = has32M() ? 329 : 332;
	    cycleCount = instrMgr->getTotalCycleCount();
	    CHECK(cycleCount == expectedCycleCount);
	    if (cycleCount != expectedCycleCount) {
		cout << "Modified burst (TestPattern) cycle count = " << cycleCount;
		cout << ".  Expected = " << expectedCycleCount << endl;
	    }
        }
        Breakpoint("AfterChageRepeatCounter30RepeatPass");


	//-----------------------------------------------------------------------------------------------------------------
	cout << "----------------------------------------------" << endl;
	cout << "  Modifying Loop Counter from 10 to 20" << endl;
	cout << "----------------------------------------------" << endl;
	value = 20;
	
	DIGITAL.ModifyLoopCounter("ModifyPat.Loop",value); 
	
	resultsM = DIGITAL.TestPattern(StringS("ThreadPassingModify"), false, TM_PASS);
	
	if (isSim() == false) {
	    CHECK(resultsM == TM_PASS);
	    if (resultsM != TM_PASS) {
		for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
		    cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultsM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultsM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_FAIL" << endl;
		}
	    }
	    expectedCycleCount = has32M() ? 489 : 492;
	    cycleCount = instrMgr->getTotalCycleCount();
	    CHECK(cycleCount == expectedCycleCount);
	    if (cycleCount != expectedCycleCount) {
		cout << "Modified burst (TestPattern) cycle count = " << cycleCount;
		cout << ".  Expected = " << expectedCycleCount << endl;
	    }
	}
	Breakpoint("AfterModifyLoopCounter20Pass");

	//-----------------------------------------------------------------------------------------------------------------
	cout << "----------------------------------------------" << endl;
	cout << "  Modifying Loop Counter from 20 to 1" << endl;
	cout << "----------------------------------------------" << endl;
	value = 1;
	
	DIGITAL.ModifyLoopCounter("ModifyPat.Loop",value); 
	
	resultsM = DIGITAL.TestPattern(StringS("ThreadPassingModify"), false, TM_PASS);
	
	if (isSim() == false) {
	    CHECK(resultsM == TM_PASS);
	    if (resultsM != TM_PASS) {
		for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
		    cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultsM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultsM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_FAIL" << endl;
		}
	    }
	    expectedCycleCount = has32M() ? 185 : 188;
	    cycleCount = instrMgr->getTotalCycleCount();
	    CHECK(cycleCount == expectedCycleCount);
	    if (cycleCount != expectedCycleCount) {
		cout << "Modified burst (TestPattern) cycle count = " << cycleCount;
		cout << ".  Expected = " << expectedCycleCount << endl;
	    }
	}
	Breakpoint("AfterModifyLoopCounter1Pass");
	

	cout << "----------------------------------------------" << endl;
	cout << "  Modifying Loop Counter from 1 to 20" << endl;
	cout << "----------------------------------------------" << endl;
	value = 20;
	
	DIGITAL.ModifyLoopCounter("ModifyPat.Loop",value); 
	
	resultsM = DIGITAL.TestPattern(StringS("ThreadPassingModify"), false, TM_PASS);
	
	if (isSim() == false) {
	    CHECK(resultsM == TM_PASS);
	    if (resultsM != TM_PASS) {
		for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
		    cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultsM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultsM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_FAIL" << endl;
		}
	    }
	    expectedCycleCount = has32M() ? 489 : 492;
	    cycleCount = instrMgr->getTotalCycleCount();
	    CHECK(cycleCount == expectedCycleCount);
	    if (cycleCount != expectedCycleCount) {
		cout << "Modified burst (TestPattern) cycle count = " << cycleCount;
		cout << ".  Expected = " << expectedCycleCount << endl;
	    }
	}
	Breakpoint("AfterModifyLoopCounter20Pass");
	

	// put the rpt count and loop count back to the original values so the test can be executed
	// multiple times.
	
	value = 10;
	DIGITAL.ModifyLoopCounter("ModifyPat.Loop",value); 
	DIGITAL.ModifyRepeatCounter("ModifyRptPat.PREV",value); 


	
	cout << "----------------------------------------------" << endl;
	cout << " Running original patterns after restoring rpt and loop counters (expected to pass ) " << endl;
	cout << "----------------------------------------------" << endl;
	
	resultsM = DIGITAL.TestPattern(StringS("ThreadPassingModify"), false, TM_PASS);
	
	if (isSim() == false) {
	    CHECK(resultsM == TM_PASS);
	    if (resultsM != TM_PASS) {
		for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
		    cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultsM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultsM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS" << endl;
		}
	    }
	    expectedCycleCount = has32M() ? 309 : 312;
	    cycleCount = instrMgr->getTotalCycleCount();
	    CHECK(cycleCount == expectedCycleCount);
	    if (cycleCount != expectedCycleCount) {
		cout << "Normal burst (TestPattern) cycle count = " << cycleCount;
		cout << ".  Expected = " << expectedCycleCount << endl;
	    }
	}
	Breakpoint("AfterRestoreCounterstPass");
	
	//-----------------------------------------------------------------------------------------------------------------
	// Test ModifyRepeatCounter and ModifyLoopCounter for Failing Thread
	//-----------------------------------------------------------------------------------------------------------------
	
	cout << "----------------------------------------------" << endl;
	cout << " Running failing patterns (expected to fail ) " << endl;
	cout << "----------------------------------------------" << endl;
	
        bool enableDlog = true;
        const int maxFails = 100;
	IntM numPatInfoRecs = 0;
	DigitalPatternInfoStruct patternInfo;
        resultsM = DIGITAL.TestPattern(StringS("ThreadFailingModify"), DigitalBurstModes(DIGITAL_COLLECT_PIN_FAILS, maxFails), enableDlog);
	Breakpoint("AfterFailingPattern");
	    
	if (isSim() == false) {
	    CHECK(resultsM != TM_PASS);
	    if (resultsM == TM_PASS) {
		for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
		    cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultsM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultsM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS" << endl;
		}
	    }
	    expectedCycleCount = has32M() ? 307 : 310;
	    cycleCount = instrMgr->getTotalCycleCount();
	    CHECK(cycleCount == expectedCycleCount);
	    if (cycleCount != expectedCycleCount) {
		cout << "Normal burst (TestPattern) cycle count = " << cycleCount;
		cout << ".  Expected = " << expectedCycleCount << endl;
	    }
	    
	    numPatInfoRecs = DIGITAL.GetNumPatternInfoRecs();
	    CHECK(numPatInfoRecs == 1);
	    patternInfo = DIGITAL.GetPatternInfo();
	    //dumpPatternInfo(patternInfo);
	    CHECK(patternInfo.BurstName == "ThreadFailingModify");
	    CHECK(patternInfo.Burst != UTL_VOID);
	    CHECK(patternInfo.Setup != UTL_VOID);
	    CHECK(patternInfo.Mode == DIGITAL_COLLECT_PIN_FAILS);
	    CHECK(patternInfo.Result[SITE_1] == TM_FAIL);       
	    CHECK(patternInfo.NumRecords[SITE_1] == 1);
	    CHECK(patternInfo.Count == 276);
	}

        cout << "----------------------------------------------" << endl;
        cout << "  Modifying RPT Counter from 10 to 30  (Failing Pat)"          << endl;
        cout << "----------------------------------------------" << endl;
        value = 30;
			          
        DIGITAL.ModifyRepeatCounter("ModifyRptPat2.PREV",value); 

        resultsM = DIGITAL.TestPattern(StringS("ThreadFailingModify"), DigitalBurstModes(DIGITAL_COLLECT_PIN_FAILS, maxFails), enableDlog);
        Breakpoint("AfterChageRepeatCounter30RepeatFail");
	if (isSim() == false) {
        
	    CHECK(resultsM != TM_PASS);
	    if (resultsM == TM_PASS) {
		for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
		    cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultsM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultsM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_FAIL" << endl;
		}
	    }
	    expectedCycleCount = has32M() ? 327 : 330;
	    cycleCount = instrMgr->getTotalCycleCount();
	    CHECK(cycleCount == expectedCycleCount);
	    if (cycleCount != expectedCycleCount) {
		cout << "Modified burst (TestPattern) cycle count = " << cycleCount;
		cout << ".  Expected = " << expectedCycleCount << endl;
	    }
	    
	    numPatInfoRecs = DIGITAL.GetNumPatternInfoRecs();
	    CHECK(numPatInfoRecs == 1);
	    patternInfo = DIGITAL.GetPatternInfo();
	    //dumpPatternInfo(patternInfo);
	    CHECK(patternInfo.BurstName == "ThreadFailingModify");
	    CHECK(patternInfo.Burst != UTL_VOID);
	    CHECK(patternInfo.Setup != UTL_VOID);
	    CHECK(patternInfo.Mode == DIGITAL_COLLECT_PIN_FAILS);
	    CHECK(patternInfo.Result[SITE_1] == TM_FAIL);       
	    CHECK(patternInfo.NumRecords[SITE_1] == 1);
	    CHECK(patternInfo.Count == 296);
	}

	//-----------------------------------------------------------------------------------------------------------------
	cout << "----------------------------------------------" << endl;
	cout << "  Modifying Loop Counter from 10 to 20 (Failing Pat)" << endl;
	cout << "----------------------------------------------" << endl;
	value = 20;
	
	DIGITAL.ModifyLoopCounter("ModifyPat2.Loop",value); 
	
        resultsM = DIGITAL.TestPattern(StringS("ThreadFailingModify"), DigitalBurstModes(DIGITAL_COLLECT_PIN_FAILS, maxFails), enableDlog);
	Breakpoint("AfterModifyLoopCounter20Fail");
	if (isSim() == false) {
	
	    CHECK(resultsM != TM_PASS);
	    if (resultsM == TM_PASS) {
		for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
		    cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultsM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultsM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_FAIL" << endl;
		}
	    }
	    expectedCycleCount = has32M() ? 487 : 490;
	    cycleCount = instrMgr->getTotalCycleCount();
	    CHECK(cycleCount == expectedCycleCount);
	    if (cycleCount != expectedCycleCount) {
		cout << "Modified burst (TestPattern) cycle count = " << cycleCount;
		cout << ".  Expected = " << expectedCycleCount << endl;
	    }
	    
	    patternInfo = DIGITAL.GetPatternInfo();
	    //dumpPatternInfo(patternInfo);
	    CHECK(patternInfo.BurstName == "ThreadFailingModify");
	    CHECK(patternInfo.Burst != UTL_VOID);
	    CHECK(patternInfo.Setup != UTL_VOID);
	    CHECK(patternInfo.Mode == DIGITAL_COLLECT_PIN_FAILS);
	    CHECK(patternInfo.Result[SITE_1] == TM_FAIL);       
	    CHECK(patternInfo.NumRecords[SITE_1] == 1);
	    CHECK(patternInfo.Count == 456);
	}
	
	// put the rpt count and loop count back to the original values so the test can be executed
	// multiple times.
	
	value = 10;
	DIGITAL.ModifyLoopCounter("ModifyPat2.Loop",value); 
	DIGITAL.ModifyRepeatCounter("ModifyRptPat2.PREV",value); 
	
	cout << "----------------------------------------------" << endl;
	cout << " Running original failing patterns after restoring rpt and loop counters (Failing Pat)" << endl;
	cout << "----------------------------------------------" << endl;
	
        resultsM = DIGITAL.TestPattern(StringS("ThreadFailingModify"), DigitalBurstModes(DIGITAL_COLLECT_PIN_FAILS, maxFails), enableDlog);
	Breakpoint("AfterRestoreCounterstFail");	

	if (isSim() == false) {
	
	    CHECK(resultsM != TM_PASS);
	    if (resultsM == TM_PASS) {
		for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
		    cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultsM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultsM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS" << endl;
		}
	    }
	    expectedCycleCount = has32M() ? 307 : 310;
	    cycleCount = instrMgr->getTotalCycleCount();
	    CHECK(cycleCount == expectedCycleCount);
	    if (cycleCount != expectedCycleCount) {
		cout << "Normal burst (TestPattern) cycle count = " << cycleCount;
		cout << ".  Expected = " << expectedCycleCount << endl;
	    }
	    
	    patternInfo = DIGITAL.GetPatternInfo();
	    CHECK(patternInfo.BurstName == "ThreadFailingModify");
	    CHECK(patternInfo.Burst != UTL_VOID);
	    CHECK(patternInfo.Setup != UTL_VOID);
	    CHECK(patternInfo.Mode == DIGITAL_COLLECT_PIN_FAILS);
	    CHECK(patternInfo.Result[SITE_1] == TM_FAIL);       
	    CHECK(patternInfo.NumRecords[SITE_1] == 1);
	    CHECK(patternInfo.Count == 276);
	    
	}
    }
    ev_RunTime.Zap();
}

TEST (PerformanceMC)
{
    // run on tester and simulator
    // Test the speed of the ModifyRepeatCounter/ModifyLoopCounter APIs

    UnitTestSetupObjects setupObjects("PWTFlow_OnStart_0_0__0", "Mask1", "pwt_levels1", "SetupVLSI");
    CHECK(setupObjects.Valid());
    if (setupObjects.Valid()) {
        DIGITAL.SetTimeout(10);

	cout << "----------------------------------------------" << endl;
	cout << "Performance Test for ModifyRepeatCounter " << endl;
	cout << "----------------------------------------------" << endl;

        UnsignedM value = 30;
	{
		boost::timer::cpu_timer timer;

		// Modify the Rpt counter at the same label 10000 times.
		for (int num_loops = 0; num_loops < 10000; num_loops++) {
		  DIGITAL.ModifyRepeatCounter("ModifyRptPat.PREV",value+num_loops);
		}
		timer.stop();

	    auto eltime = timer.elapsed().wall;
		cout << "ModifyRepeatCounterTime = " << eltime / 10000000.0  << "uS " << endl;
		cout << endl;
	}

	// Restore the rpt counter so multiple executions will pass.
	value = 10;
	DIGITAL.ModifyRepeatCounter("ModifyRptPat.PREV",value);

	{
		cout << "----------------------------------------------" << endl;
		cout << "Performance Test for ModifyLoopCounter " << endl;
		cout << "----------------------------------------------" << endl;
		boost::timer::cpu_timer timer;

		// Modify the Loop counter at the same label 10000 times.
		for (int num_loops = 0; num_loops < 10000; num_loops++) {
		  DIGITAL.ModifyLoopCounter("ModifyPat2.Loop",value+num_loops);
		}
		timer.stop();

		auto eltime = timer.elapsed().wall;
		cout << "ModifyLoopCounterTime = " << eltime / 10000000.0  << "uS " << endl;
		cout << endl;
	}

	// Restore the loop counter so multiple executions will pass.
	value = 10;
	DIGITAL.ModifyLoopCounter("ModifyPat2.Loop",value); 
    }
    ev_RunTime.Zap();
}

TEST(ConstraintsMC)
{
  if (!isSim())
    return;

    // run on tester and simulator
    const UnsignedM LowLoopFail = 0;
    const UnsignedM LowRptFail = 0;
    const UnsignedM LowPass = 2;
    const UnsignedM HighPass = 0x7fffffff;
    const UnsignedM HighFail = 0x80000000;
    const UnsignedM ValidCount = 30;
    const UnsignedM OrigCount = 10;

    const StringS PatternNotFound = "NoPattern.Label";
    const StringS LabelNotFound = "ModifyPat.NoLabel";
    const StringS ValidLoop  = "ModifyPat.Loop";
    const StringS ValidRepeat = "ModifyPat.Repeat";
    const StringS ValidLoopWFails  = "ModifyPat2.Loop";
    const StringS ValidRepeatWFails = "ModifyPat2.Repeat";

    bool testResult = false;

    cout << "----------------------------------------------" << endl;
    cout << " Setting up context                           " << endl;
    cout << "----------------------------------------------" << endl;
    
    UnitTestSetupObjects setupObjects("PWTFlow_OnStart_0_0__0", "Mask1", "pwt_levels1", "SetupVLSI");
    CHECK(setupObjects.Valid());
    if (setupObjects.Valid()) {
        DIGITAL.SetTimeout(10);

        PinML allPins =  RunTime.GetActivePatternSetup().GetPatternPins();
        DIGITAL.Connect(allPins, DIGITAL_DCL_TO_DUT);
        TMResultM resultsM;

	CSCInstrumentManager* instrMgr = CSCInstrumentManager::getIMInstance();
	
	cout << "----------------------------------------------" << endl;
	cout << " Running original patterns (expected to pass ) " << endl;
	cout << "----------------------------------------------" << endl;
	resultsM = DIGITAL.TestPattern(StringS("ThreadPassingModify"), false, TM_PASS);
	
	cout << "----------------------------------------------" << endl;
	cout << " Invalid Parameter Loop (LowLimit error)      " << endl;
	cout << "----------------------------------------------" << endl;
	DIGITAL.ModifyLoopCounter( ValidLoop, LowLoopFail );
	
	cout << "----------------------------------------------" << endl;
	cout << " Invalid Parameter Loop (HighLimit error)     " << endl;
	cout << "----------------------------------------------" << endl;
	DIGITAL.ModifyLoopCounter( ValidLoop, HighFail );

        cout << "----------------------------------------------" << endl;
        cout << " Invalid Parameter Loop (Not Loop error)      " << endl;
        cout << "----------------------------------------------" << endl;
	DIGITAL.ModifyLoopCounter( ValidRepeat, ValidCount );

        cout << "----------------------------------------------" << endl;
        cout << " Invalid Parameter Repeat (No pattern error)  " << endl;
        cout << "----------------------------------------------" << endl;
	DIGITAL.ModifyRepeatCounter( PatternNotFound, ValidCount );

        cout << "----------------------------------------------" << endl;
        cout << " Invalid Parameter Repeat (No Label error)    " << endl;
        cout << "----------------------------------------------" << endl;
	DIGITAL.ModifyRepeatCounter( LabelNotFound, ValidCount );

        cout << "----------------------------------------------" << endl;
        cout << " Invalid Parameter Repeat (LowLimit error)    " << endl;
        cout << "----------------------------------------------" << endl;
	DIGITAL.ModifyRepeatCounter( ValidRepeat, LowRptFail );

        cout << "----------------------------------------------" << endl;
        cout << " Invalid Parameter Repeat (HighLimit error)   " << endl;
        cout << "----------------------------------------------" << endl;
	DIGITAL.ModifyRepeatCounter( ValidRepeat, HighFail );

        cout << "----------------------------------------------" << endl;
        cout << " Invalid Parameter Repeat (No pattern error)  " << endl;
        cout << "----------------------------------------------" << endl;
	DIGITAL.ModifyRepeatCounter( PatternNotFound, ValidCount );

        cout << "----------------------------------------------" << endl;
        cout << " Invalid Parameter Repeat (No Label error)    " << endl;
        cout << "----------------------------------------------" << endl;
	DIGITAL.ModifyRepeatCounter( LabelNotFound, ValidCount );

        cout << "----------------------------------------------" << endl;
        cout << " Invalid Parameter Repeat (Not RPT error)     " << endl;
        cout << "----------------------------------------------" << endl;
	DIGITAL.ModifyRepeatCounter( ValidLoop, ValidCount );

        cout << "----------------------------------------------" << endl;
        cout << " Valid Loop                    (no error)     " << endl;
        cout << "----------------------------------------------" << endl;
	DIGITAL.ModifyLoopCounter( ValidLoop, ValidCount );

        cout << "----------------------------------------------" << endl;
        cout << " Valid Repeat                  (No error)     " << endl;
        cout << "----------------------------------------------" << endl;
	DIGITAL.ModifyRepeatCounter( ValidRepeat, ValidCount );
	
	Breakpoint("AfterBurstPass");

	//-----------------------------------------------------------------------------------------------------------------
	// Restore patterns so they will pass the next time the HUT is run
	//-----------------------------------------------------------------------------------------------------------------
	DIGITAL.ModifyRepeatCounter( ValidRepeat, OrigCount );
	DIGITAL.ModifyLoopCounter( ValidLoop, OrigCount );

    }
    ev_RunTime.Zap();
}

TEST(ModifyRptOnDSPSendVector)
{
    cout << "----------------------------------------------" << endl;
    cout << " Modify RPT On DSP Send Vector                " << endl;
    cout << "----------------------------------------------" << endl;

    // This test will validate that ModifyRepeatCounter works on a DSP Send
    // vector. The test will run a pattern containing DSP Send. The DSP 
    // Send data will be tested against functional strobes in the pattern.

    UnitTestSetupObjects setup_objects("PWTFlow_OnStart_0_0__0", "Mask1", "pwt_levels1", "SetupVLSI");
    CHECK(setup_objects.Valid());

    DIGITAL.SetTimeout(1);
    PinML all_pins =  RunTime.GetActivePatternSetup().GetPatternPins();
    DIGITAL.Connect(all_pins, DIGITAL_DCL_TO_DUT);

    int num_words = 24;
    UnsignedM1D dsp_send_data(num_words);
    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
        UTL::SITE site_no = *siteItr;
	int data_value = 1;
        for (int ii=0; ii<dsp_send_data.GetSize(); ++ii) {
	    dsp_send_data[site_no][ii] = data_value;
	    if ((ii < 1) || (ii >= 4))            // this will repeat the code of '2' four times; this matches the original pattern
		data_value++;
	}
    }

#if 0
    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
        UTL::SITE site_no = *siteItr;
        for (int ii=0; ii<dsp_send_data.GetSize(); ++ii)
    	    std::cout << "site: " << site_no << ", ii: " << ii << ", value: " << dsp_send_data[site_no][ii] << std::endl;
    }
#endif

    UnsignedM expected_word_count(num_words);
    UTL::PinML dsp_send_pins("SendPins");
    StringS send_ref ("SendRef1");

    DIGITAL.DefineParallelSend(dsp_send_pins, send_ref, num_words);
    DIGITAL.LoadSend(send_ref, dsp_send_data);
    DIGITAL.StartSend (send_ref);

    StringS ActiveBurst = "BurstModifyRptOnDSPSendVector";

    TMResultM burst_result = DIGITAL.TestPattern(ActiveBurst, DigitalBurstModes(), true);
    StringS DlogComment = ActiveBurst + " RPT 4";
    DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), burst_result, DlogComment, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
    CHECK(burst_result == TM_PASS);

    if (RunTime.BreakpointActive("AfterBurst"))
        RunTime.Breakpoint("AfterBurst", ActiveBurst);


    // modify the repeat count from 4 to 1
    DIGITAL.ModifyRepeatCounter("ModifyRptLoopDSPPat.dsp_send_repeat", 1);
    
    // Prepare the dsp-send-data for a modified pattern
    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
        UTL::SITE site_no = *siteItr;
	int data_value = 1;
        for (int ii=0; ii<dsp_send_data.GetSize(); ++ii) {
	    dsp_send_data[site_no][ii] = data_value;
	    data_value++;
	}
    }

#if 0
    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
	UTL::SITE site_no = *siteItr;
	for (int ii=0; ii<dsp_send_data.GetSize(); ++ii)
	    std::cout << "site: " << site_no << ", ii: " << ii << ", value: " << dsp_send_data[site_no][ii] << std::endl;
    }
#endif

    DIGITAL.LoadSend(send_ref, dsp_send_data);
    DIGITAL.StartSend (send_ref);

    burst_result = DIGITAL.TestPattern(ActiveBurst, DigitalBurstModes(), true);
    DlogComment = ActiveBurst + " RPT 10";
    DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), burst_result, DlogComment, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
    CHECK(burst_result == TM_PASS);

    if (RunTime.BreakpointActive("AfterBurst"))
        RunTime.Breakpoint("AfterBurst", ActiveBurst);



    // Modify the pattern RPT value from 1 (compiled) to 10
    DIGITAL.ModifyRepeatCounter("ModifyRptLoopDSPPat.dsp_send_repeat", 10);
    
    // Prepare the dsp-send-data for a modified pattern
    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
        UTL::SITE site_no = *siteItr;
	int data_value = 1;
        for (int ii=0; ii<dsp_send_data.GetSize(); ++ii) {
	    dsp_send_data[site_no][ii] = data_value;
	    if ((ii < 1) || (ii >= 10))            // this will repeat the code of '2' ten times; this matches the modified repeat value
		data_value++;
	}
    }

#if 0
    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
	UTL::SITE site_no = *siteItr;
	for (int ii=0; ii<dsp_send_data.GetSize(); ++ii)
	    std::cout << "site: " << site_no << ", ii: " << ii << ", value: " << dsp_send_data[site_no][ii] << std::endl;
    }
#endif

    DIGITAL.LoadSend(send_ref, dsp_send_data);
    DIGITAL.StartSend (send_ref);

    burst_result = DIGITAL.TestPattern(ActiveBurst, DigitalBurstModes(), true);
    DlogComment = ActiveBurst + " RPT 10";
    DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), burst_result, DlogComment, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
    CHECK(burst_result == TM_PASS);

    if (RunTime.BreakpointActive("AfterBurst"))
        RunTime.Breakpoint("AfterBurst", ActiveBurst);

    // Modify the pattern RPT value from 10 (modified) back to 4. This is done so that the next execution of this unit-test has the restored value
    DIGITAL.ModifyRepeatCounter("ModifyRptLoopDSPPat.dsp_send_repeat", 4);

    DIGITAL.ClearAllSends();
}


TEST(ModifyLoopOnDSPSendVector)
{
    cout << "----------------------------------------------" << endl;
    cout << " Modify LOOP on DSP Send Vector               " << endl;
    cout << "----------------------------------------------" << endl;

    // This test will validate that ModifyRepeatCounter works on a DSP Send
    // vector. The test will run a pattern containing DSP Send. The DSP 
    // Send data will be tested against functional strobes in the pattern.

    UnitTestSetupObjects setup_objects("PWTFlow_OnStart_0_0__0", "Mask1", "pwt_levels1", "SetupVLSI");
    CHECK(setup_objects.Valid());

    DIGITAL.SetTimeout(1);
    PinML all_pins =  RunTime.GetActivePatternSetup().GetPatternPins();
    DIGITAL.Connect(all_pins, DIGITAL_DCL_TO_DUT);

    int num_words = 150;
    UnsignedM1D dsp_send_data(num_words);
    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
        UTL::SITE site_no = *siteItr;
	int data_value = 1;
        for (int ii=0; ii<dsp_send_data.GetSize(); ++ii) {
	    dsp_send_data[site_no][ii] = data_value;
	    data_value++;
	    if (data_value == 16)
		data_value = 1;
	}
    }

#if 0
    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
	UTL::SITE site_no = *siteItr;
	for (int ii=0; ii<dsp_send_data.GetSize(); ++ii)
	    std::cout << "site: " << site_no << ", ii: " << ii << ", value: " << dsp_send_data[site_no][ii] << std::endl;
    }
#endif

    UnsignedM expected_word_count(num_words);
    UTL::PinML dsp_send_pins("SendPins");
    StringS send_ref ("SendRef1");

    DIGITAL.DefineParallelSend(dsp_send_pins, send_ref, num_words);
    DIGITAL.LoadSend(send_ref, dsp_send_data);
    DIGITAL.StartSend (send_ref);

    StringS ActiveBurst = "BurstModifyLoopOnDSPSendVector";

    TMResultM burst_result = DIGITAL.TestPattern(ActiveBurst, DigitalBurstModes(), true);
    StringS DlogComment = ActiveBurst + " LOOP 4";
    DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), burst_result, DlogComment, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
    CHECK(burst_result == TM_PASS);

    if (RunTime.BreakpointActive("AfterBurst"))
        RunTime.Breakpoint("AfterBurst", ActiveBurst);

    // Modify the pattern Loop value from 4 (compiled) to 10
    DIGITAL.ModifyLoopCounter("ModifyRptLoopDSPPat.dsp_send_loop", 10);
    

#if 0
    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
        UTL::SITE site_no = *siteItr;
        for (int ii=0; ii<dsp_send_data.GetSize(); ++ii)
	    std::cout << "site: " << site_no << ", ii: " << ii << ", value: " << dsp_send_data[site_no][ii] << std::endl;
    }
#endif

    DIGITAL.LoadSend(send_ref, dsp_send_data);
    DIGITAL.StartSend (send_ref);

    burst_result = DIGITAL.TestPattern(ActiveBurst, DigitalBurstModes(), true);
    DlogComment = ActiveBurst + " LOOP 10";
    DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), burst_result, DlogComment, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
    CHECK(burst_result == TM_PASS);

    if (RunTime.BreakpointActive("AfterBurst"))
        RunTime.Breakpoint("AfterBurst", ActiveBurst);

    // Modify the pattern LOOP value from 10 (modified) back to 4. This is done so that the next execution of this unit-test has the restored value
    DIGITAL.ModifyLoopCounter("ModifyRptLoopDSPPat.dsp_send_loop", 4);

    DIGITAL.ClearAllSends();
}


TEST(ModifyRptOnDSPCaptureVector)
{
    cout << "----------------------------------------------" << endl;
    cout << " Modify RPT On DSP Capture Vector             " << endl;
    cout << "----------------------------------------------" << endl;

    // This test will validate that ModifyRepeatCounter works on a DSP Capture
    // vector. The test will run a pattern containing DSP Capture. The DSP 
    // Capture data will be tested against expected data.

    UnitTestSetupObjects setup_objects("PWTFlow_OnStart_0_0__0", "Mask1", "pwt_levels1", "SetupVLSI");
    CHECK(setup_objects.Valid());

    DIGITAL.SetTimeout(1);
    PinML all_pins =  RunTime.GetActivePatternSetup().GetPatternPins();
    DIGITAL.Connect(all_pins, DIGITAL_DCL_TO_DUT);

    int num_words = 18;
    UnsignedM expected_word_count = num_words;
    UnsignedM1D expected_capture_data(num_words);
    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
        UTL::SITE site_no = *siteItr;
	int data_value = 1;
        for (int ii=0; ii<expected_capture_data.GetSize(); ++ii) {
	    expected_capture_data[site_no][ii] = data_value;
	    if ((ii < 1) || (ii >= 4))            // this will repeat the code of '2' four times; this matches the original pattern
		data_value++;
	}
    }

#if 0
    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
        UTL::SITE site_no = *siteItr;
        for (int ii=0; ii<expected_capture_data.GetSize(); ++ii)
	    std::cout << "site: " << site_no << ", ii: " << ii << ", expected_capture_data: " << expected_capture_data[site_no][ii] << std::endl;
    }
#endif

    UTL::PinML dsp_capture_pins("CapturePins");
    StringS cap_ref ("CapRef1");
    DIGITAL.DefineParallelCapture(dsp_capture_pins, cap_ref, num_words);
    DIGITAL.StartCapture (cap_ref);

    StringS ActiveBurst = "BurstModifyRptOnDSPCaptureVector";
    TMResultM burst_result = DIGITAL.TestPattern(ActiveBurst, DigitalBurstModes(), false);
    CHECK(burst_result == TM_PASS);

    // Check DSP capture results
    TMResultM capture_result = CheckCaptureData (cap_ref, expected_word_count, expected_capture_data, "RPT 4");
    CHECK(capture_result == TM_PASS);

    if (RunTime.BreakpointActive("AfterBurst"))
        RunTime.Breakpoint("AfterBurst", ActiveBurst);

    // Modify the pattern RPT value from 4 (compiled) to 10
    DIGITAL.ModifyRepeatCounter("ModifyRptLoopDSPPat.dsp_capture_repeat", 10);
    
    // Prepare the dsp-capture-data for a modified pattern
    num_words = 24;
    expected_word_count = num_words;
    expected_capture_data.Resize(num_words);
    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
        UTL::SITE site_no = *siteItr;
	int data_value = 1;
        for (int ii=0; ii<expected_capture_data.GetSize(); ++ii) {
	    expected_capture_data[site_no][ii] = data_value;
	    if ((ii < 1) || (ii >= 10))            // this will repeat the code of '2' ten times; this matches the modified repeat value
		data_value++;
	}
    }

#if 0
    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
        UTL::SITE site_no = *siteItr;
        for (int ii=0; ii<expected_capture_data.GetSize(); ++ii)
	    std::cout << "site: " << site_no << ", ii: " << ii << ", value: " << expected_capture_data[site_no][ii] << std::endl;
    }
#endif

    DIGITAL.DefineParallelCapture(dsp_capture_pins, cap_ref, num_words);
    DIGITAL.StartCapture (cap_ref);

    burst_result = DIGITAL.TestPattern(ActiveBurst, DigitalBurstModes(), false);
    CHECK(burst_result == TM_PASS);

    // Check DSP capture results
    capture_result = CheckCaptureData (cap_ref, expected_word_count, expected_capture_data, "RPT 10");
    CHECK(capture_result == TM_PASS);

    if (RunTime.BreakpointActive("AfterBurst"))
        RunTime.Breakpoint("AfterBurst", ActiveBurst);

    // Modify the pattern RPT value from 10 (modified) back to 4. This is done so that the next execution of this unit-test has the restored value
    DIGITAL.ModifyRepeatCounter("ModifyRptLoopDSPPat.dsp_capture_repeat", 4);

    DIGITAL.ClearAllCaptures();
}


TEST(ModifyLoopOnDSPCaptureVector)
{
    cout << "----------------------------------------------" << endl;
    cout << " Modify LOOP On DSP Capture Vector            " << endl;
    cout << "----------------------------------------------" << endl;

    // This test will validate that ModifyLoopCounter works on a DSP Capture
    // vector. The test will run a pattern containing DSP Capture. The DSP 
    // Capture data will be tested against expected data.

    UnitTestSetupObjects setup_objects("PWTFlow_OnStart_0_0__0", "Mask1", "pwt_levels1", "SetupVLSI");
    CHECK(setup_objects.Valid());

    DIGITAL.SetTimeout(1);
    PinML all_pins =  RunTime.GetActivePatternSetup().GetPatternPins();
    DIGITAL.Connect(all_pins, DIGITAL_DCL_TO_DUT);

    int num_words = 60;
    UnsignedM expected_word_count = num_words;
    UnsignedM1D expected_capture_data(num_words);
    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
        UTL::SITE site_no = *siteItr;
	int data_value = 1;
        for (int ii=0; ii<expected_capture_data.GetSize(); ++ii) {
	    expected_capture_data[site_no][ii] = data_value;
	    data_value++;
	    if (data_value == 16)
		data_value = 1;
	}
    }

#if 0
    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
        UTL::SITE site_no = *siteItr;
        for (int ii=0; ii<expected_capture_data.GetSize(); ++ii)
	    std::cout << "site: " << site_no << ", ii: " << ii << ", expected_capture_data: " << expected_capture_data[site_no][ii] << std::endl;
    }
#endif

    UTL::PinML dsp_capture_pins("CapturePins");
    StringS cap_ref ("CapRef1");
    DIGITAL.DefineParallelCapture(dsp_capture_pins, cap_ref, num_words);
    DIGITAL.StartCapture (cap_ref);

    StringS ActiveBurst = "BurstModifyLoopOnDSPCaptureVector";
    TMResultM burst_result = DIGITAL.TestPattern(ActiveBurst, DigitalBurstModes(), false);
    CHECK(burst_result == TM_PASS);

    // Check DSP capture results
    TMResultM capture_result = CheckCaptureData (cap_ref, expected_word_count, expected_capture_data, "LOOP 4");
    CHECK(capture_result == TM_PASS);

    if (RunTime.BreakpointActive("AfterBurst"))
        RunTime.Breakpoint("AfterBurst", ActiveBurst);

    // Modify the pattern RPT value from 4 (compiled) to 10
    DIGITAL.ModifyLoopCounter("ModifyRptLoopDSPPat.dsp_capture_loop", 10);
    
    // Prepare the dsp-capture-data for a modified pattern
    num_words = 150;
    expected_word_count = num_words;
    expected_capture_data.Resize(num_words);
    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
        UTL::SITE site_no = *siteItr;
	int data_value = 1;
        for (int ii=0; ii<expected_capture_data.GetSize(); ++ii) {
	    expected_capture_data[site_no][ii] = data_value;
	    data_value++;
	    if (data_value == 16)
		data_value = 1;
	}
    }

#if 0
    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
        UTL::SITE site_no = *siteItr;
        for (int ii=0; ii<expected_capture_data.GetSize(); ++ii)
	    std::cout << "site: " << site_no << ", ii: " << ii << ", value: " << expected_capture_data[site_no][ii] << std::endl;
    }
#endif

    DIGITAL.DefineParallelCapture(dsp_capture_pins, cap_ref, num_words);
    DIGITAL.StartCapture (cap_ref);

    burst_result = DIGITAL.TestPattern(ActiveBurst, DigitalBurstModes(), false);
    CHECK(burst_result == TM_PASS);

    // Check DSP capture results
    capture_result = CheckCaptureData (cap_ref, expected_word_count, expected_capture_data, "LOOP 10");
    CHECK(capture_result == TM_PASS);

    if (RunTime.BreakpointActive("AfterBurst"))
        RunTime.Breakpoint("AfterBurst", ActiveBurst);

    // Modify the pattern RPT value from 10 (modified) back to 4. This is done so that the next execution of this unit-test has the restored value
    DIGITAL.ModifyLoopCounter("ModifyRptLoopDSPPat.dsp_capture_loop", 4);

    DIGITAL.ClearAllCaptures();
}


TEST(DefaultVectorTest1)
{
    bool testResult = false;

    cout << "==============================================" << endl;
    cout << " Start of Default Vector Tests                " << endl;
    cout << "==============================================" << endl;

    UnitTestSetupObjects setupObjects("PWTFlow_OnStart_0_0__0", "Mask1", "pwt_levels1", "SetupDefaultVLSI");
    CHECK(setupObjects.Valid());
    if (setupObjects.Valid()) {
	
	// this masks pins that are not included in the AllPins PinGroup.
	PatternSetup setup1 = RunTime.GetActivePatternSetup();
	setup1.SetActivePins("AllPins");
	DIGITAL.SetTimeout(10);
	

        PinML allPins =  RunTime.GetActivePatternSetup().GetPatternPins();
        DIGITAL.Connect(allPins, DIGITAL_DCL_TO_DUT);
        TMResultM resultsM;

        CSCInstrumentManager* instrMgr = CSCInstrumentManager::getIMInstance();

        cout << "----------------------------------------------" << endl;
        cout << " Test1 - Default Vector - SBC                   " << endl;
        cout << "----------------------------------------------" << endl;
        resultsM = DIGITAL.TestPattern(StringS("ThreadF"), false, TM_PASS);
        const char* brNameB = "AfterThreadF";
        Breakpoint(brNameB);
        if (!isSim()) {
           CHECK(resultsM == TM_PASS);
           if (resultsM != TM_PASS) {
              for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                  cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultsM[*siteItr] == TM_PASS) ?
                  "TM_PASS" :
                  ((resultsM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS" << endl;
              }
            }

            int ThCycleCountB = has32M() ? 128 : 131;
            int32 cycleCountB = instrMgr->getTotalCycleCount();
            CHECK(cycleCountB == ThCycleCountB);
            if (cycleCountB != ThCycleCountB) {
                cout << "Normal burst (TestPattern) cycle count = " << cycleCountB;
                cout << ".  Expected = " << ThCycleCountB << endl;
            }
        }

        cout << "----------------------------------------------" << endl;
        cout << " Test2 - Default Vector - Inverted SBC        " << endl;
        cout << "----------------------------------------------" << endl;
        resultsM = DIGITAL.TestPattern(StringS("ThreadG"), false, TM_PASS);
        const char* brNameC = "AfterThreadG";
        Breakpoint(brNameC);
        if (!isSim()) {
           CHECK(resultsM == TM_PASS);
           if (resultsM != TM_PASS) {
              for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                  cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultsM[*siteItr] == TM_PASS) ?
                  "TM_PASS" :
                  ((resultsM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS" << endl;
              }
            }

            int ThCycleCountC = has32M() ? 30 : 33;
            int32 cycleCountC = instrMgr->getTotalCycleCount();
            CHECK(cycleCountC == ThCycleCountC);
            if (cycleCountC != ThCycleCountC) {
                cout << "Normal burst (TestPattern) cycle count = " << cycleCountC;
                cout << ".  Expected = " << ThCycleCountC << endl;
            }
        }
    }
    ev_RunTime.Zap();
}


TEST(CaptureFailTest)
{
    bool testResult = false;

    cout << "==============================================" << endl;
    cout << " Start of Capture Fail Tests                   " << endl;
    cout << "==============================================" << endl;

     UnitTestSetupObjects setupObjects("PWTFlow_OnStart_0_0__0", "Mask1", "pwt_levels1", "SetupFailsTestVLSI");
     CHECK(setupObjects.Valid());
     if (setupObjects.Valid()) {

	 // this masks pins that are not included in the AllPins PinGroup, this is the equivalent
	 // to what the SetupEntryObject method used to do.
	 PatternSetup setup1 = RunTime.GetActivePatternSetup();
	 setup1.SetActivePins("AllPins");
         DIGITAL.SetTimeout(10);

        PinML allPins =  RunTime.GetActivePatternSetup().GetPatternPins();
        DIGITAL.Connect(allPins, DIGITAL_DCL_TO_DUT);
        TMResultM resultsM;

	CSCInstrumentManager* instrMgr = CSCInstrumentManager::getIMInstance();

	cout << "----------------------------------------------" << endl;
	cout << " Test - CaptureFails                          " << endl;
	cout << "----------------------------------------------" << endl;
	resultsM = DIGITAL.TestPattern(StringS("FailsThread"), false, TM_PASS);
        const char* brNameB = "AfterFailsThread";
        Breakpoint(brNameB);
        if (!isSim()) {
           CHECK(resultsM == TM_FAIL);
           if (resultsM == TM_PASS) { 
              for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                  cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultsM[*siteItr] == TM_FAIL) ? 
                  "TM_PASS" : 
                  ((resultsM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_FAIL" << endl;
              }
            }

            int ThCycleCountB = has32M() ? 30 : 33;
            int32 cycleCountB = instrMgr->getTotalCycleCount();
            CHECK(cycleCountB == ThCycleCountB);
            if (cycleCountB != ThCycleCountB) {
                cout << "Normal burst (TestPattern) cycle count = " << cycleCountB;
                cout << ".  Expected = " << ThCycleCountB << endl;
            }

	    // test capture fails 
	    DigitalPackedFailsStruct cycleData;

	    PinML logPins("AllDigitalPins_PG");

	    // check captureFailCycles with pack-by-cycles format
            cycleData = DIGITAL.CaptureFailCycles(logPins, "FailsThread", 1, DIGITAL_PACK_BY_CYCLE, 1, 30);

	    //            cout << "Dumping All Cycle Data Packed by Cycle:" << endl;
	    //            DumpCaptureByPinNames(cycleData, logPins, DIGITAL_PACK_BY_CYCLE);
	    //            DumpCaptureAsTable(cycleData, logPins, DIGITAL_PACK_BY_CYCLE);

            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                CHECK(cycleData.CycleCount[*siteItr] == 3);
                CHECK(cycleData.DataWordSize[*siteItr] == 2);
                CHECK(cycleData.FailCycles[*siteItr][0] == 4);
                CHECK(cycleData.FailCycles[*siteItr][1] == 6);
                CHECK(cycleData.FailCycles[*siteItr][2] == 8);
                CHECK(cycleData.Data[*siteItr][0] == 0x40000000); // pin index 1 (P1)
                CHECK(cycleData.Data[*siteItr][1] == 0x00000000); 
                CHECK(cycleData.Data[*siteItr][2] == 0x00100000); // pin index 11 (P11)
                CHECK(cycleData.Data[*siteItr][3] == 0x00000000); 
                CHECK(cycleData.Data[*siteItr][4] == 0x00004000); // pin index 17 (P17)
                CHECK(cycleData.Data[*siteItr][5] == 0x00000000); 
            }

            // check captureFailCycles with pack-by-pins format
            cycleData = DIGITAL.CaptureFailCycles(logPins, "FailsThread", 1, DIGITAL_PACK_BY_PINS, 1, 30);

	    //            cout << "Dumping All Cycle Data Packed by Pins:" << endl;
	    //            DumpCaptureByPinNames(cycleData, logPins, DIGITAL_PACK_BY_PINS);
	    //            DumpCaptureAsTable(cycleData, logPins, DIGITAL_PACK_BY_PINS);

            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                CHECK(cycleData.CycleCount[*siteItr] == 3);
                CHECK(cycleData.DataWordSize[*siteItr] == 1);
                CHECK(cycleData.FailCycles[*siteItr][0] == 4);
                CHECK(cycleData.FailCycles[*siteItr][1] == 6);
                CHECK(cycleData.FailCycles[*siteItr][2] == 8);
                CHECK(cycleData.Data[*siteItr][0] == 0x00000000);  // no fail
                CHECK(cycleData.Data[*siteItr][1] == 0x80000000);  // Fail index 0, cycle 4, Pin P1
                CHECK(cycleData.Data[*siteItr][2] == 0x00000000);  // no fail
                CHECK(cycleData.Data[*siteItr][3] == 0x00000000);  // no fail
                CHECK(cycleData.Data[*siteItr][4] == 0x00000000);  // no fail
                CHECK(cycleData.Data[*siteItr][5] == 0x00000000);  // no fail
                CHECK(cycleData.Data[*siteItr][6] == 0x00000000);  // no fail
                CHECK(cycleData.Data[*siteItr][7] == 0x00000000);  // no fail
                CHECK(cycleData.Data[*siteItr][8] == 0x00000000);  // no fail
                CHECK(cycleData.Data[*siteItr][9] == 0x00000000);  // no fail
                CHECK(cycleData.Data[*siteItr][10] == 0x00000000);  // no fail
                CHECK(cycleData.Data[*siteItr][11] == 0x40000000);  // Fail index 1, cycle 6, Pin P11
                CHECK(cycleData.Data[*siteItr][12] == 0x00000000);  // no fail
                CHECK(cycleData.Data[*siteItr][13] == 0x00000000);  // no fail
                CHECK(cycleData.Data[*siteItr][14] == 0x00000000);  // no fail
                CHECK(cycleData.Data[*siteItr][15] == 0x00000000);  // no fail
                CHECK(cycleData.Data[*siteItr][16] == 0x00000000);  // no fail
                CHECK(cycleData.Data[*siteItr][17] == 0x20000000);  // Fail index 2, cycle 8, Pin P17
                CHECK(cycleData.Data[*siteItr][18] == 0x00000000);  // no fail
                CHECK(cycleData.Data[*siteItr][19] == 0x00000000);  // no fail
                CHECK(cycleData.Data[*siteItr][20] == 0x00000000);  // no fail
                CHECK(cycleData.Data[*siteItr][21] == 0x00000000);  // no fail
                CHECK(cycleData.Data[*siteItr][22] == 0x00000000);  // no fail
                CHECK(cycleData.Data[*siteItr][23] == 0x00000000);  // no fail
                CHECK(cycleData.Data[*siteItr][24] == 0x00000000);  // no fail
                CHECK(cycleData.Data[*siteItr][25] == 0x00000000);  // no fail
                CHECK(cycleData.Data[*siteItr][26] == 0x00000000);  // no fail
                CHECK(cycleData.Data[*siteItr][27] == 0x00000000);  // no fail
                CHECK(cycleData.Data[*siteItr][28] == 0x00000000);  // no fail
                CHECK(cycleData.Data[*siteItr][29] == 0x00000000);  // no fail
                CHECK(cycleData.Data[*siteItr][30] == 0x00000000);  // no fail
                CHECK(cycleData.Data[*siteItr][31] == 0x00000000);  // no fail
                CHECK(cycleData.Data[*siteItr][32] == 0x00000000);  // no fail
                CHECK(cycleData.Data[*siteItr][33] == 0x00000000);  // no fail
                CHECK(cycleData.Data[*siteItr][34] == 0x00000000);  // no fail
                CHECK(cycleData.Data[*siteItr][35] == 0x00000000);  // no fail
            }
        }
    }
    ev_RunTime.Zap();
}

// Test the noop routines
// Test APIs which are not supported and not issuing an error (noop, bypass)
TEST(NoOp)
{
  // run on simulator only
  if (!isSim())
    return;

}

// Test the Constraints routines
// Test GetConstraints() APIs as boundary limits regression check
// It does not test boundary limits closeness nor functional boundaries
// CHECK_EQUAL() may be used as constraints are never rounded
TEST(Constraints)
{
  // run on simulator only
  if (!isSim())
    return;

}

// Negative test of routines
// Test Error message expected from APIs (exception path in routines)
// Refer to section Unit Test support in
// http://pdeng.ltx.com/projects/UTL/Worksheets/ErrorHandlingConcept.pdf
// to generate TestEut.err gold file
//   setenv LTX_UT_ERROR_HANDLER Learn
//   TestEut.ut
//   unsetenv LTX_UT_ERROR_HANDLER
// NegativeTests may be broken down into many TEST blocks, one per API section
// only test for error generated in physical idriver
// some generic idriver may be tested here (idriver/apps UT)
// do not test dmd services and utl_support layers ($DMD/src/services/UT)

TEST(NegativeTests3)
{
    // run on tester only
    if (!isSim()) {
        cout << "----------------------------------------------" << endl;
        cout << " ThreadB - No:Action test                     " << endl;
        cout << "----------------------------------------------" << endl;
	UnitTestSetupObjects setupObjects("PWTFlow_OnStart_0_0__0", "Mask1", "pwt_levels1", "SetupVLSI");
	CHECK(setupObjects.Valid());
	if (setupObjects.Valid()) {
            StringS modBurst = "ThreadB";
            DIGITAL.ExecutePattern(StringS("ThreadB"));

            cout << "----------------------------------------------" << endl;
            cout << " ThreadC - StandAlone pattern       (no error)" << endl;
            cout << "----------------------------------------------" << endl;
            modBurst = "ThreadC";
            DIGITAL.ExecutePattern(StringS("ThreadC"));

            cout << "----------------------------------------------" << endl;
            cout << " ThreadD - StandAlone pattern       (no error)" << endl;
            cout << "----------------------------------------------" << endl;
            modBurst = "ThreadD";
            DIGITAL.ExecutePattern(StringS("ThreadD"));

#if 0
            cout << "----------------------------------------------" << endl;
            cout << " ThreadE - Illegal reuse of pattern    (error)" << endl;
            cout << "----------------------------------------------" << endl;
            modBurst = "ThreadE";
            DIGITAL.ExecutePattern(StringS("ThreadE"));
#endif
        }
    }
}


TEST (DMDSequences)
{
    cout << "----------------------------------------------" << endl;
    cout << " Test DIGITAL APIs used in Sequences          " << endl;
    cout << "----------------------------------------------" << endl;

    if (isSim() == true) {
	// Test the following SEQ APIs to ensure they produce a run time fault as they are not supported DMD
	SEQ.BeginRecording ("NegTest");
	SEQ.EndRecording();
    }
}
