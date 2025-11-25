////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation  2013
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Gary Tellgren
// Module:      PDPatternLoaderTestHUTLIB.cpp
//
// Description:
//  Hardware unit test for testing PD pattern loader operation.
//
////////////////////////////////////////////////////////////////////////////////

//#include <unit_test/LtxSutMacros.h>
#include <TIPattern.hxx>

// #include "support_lib/pd_digital/gx_support/GXDigitalSupport.h"


#include "PHX_PD3x.h"

#ifndef RUNTIMEDATA_HXX
#include <RunTimeData.hxx>

#endif



#include "XDB/Phoenix/derived/registers/PHX_PD3x.h"
#include "PD_PatternExec.h"

#include "testerbus/manager/InstrumentTable.h"
#include "instrument_generic/generic/Instrument.h"


#include "UTL_CosmosExceptions.h"

#include <unit_test/LtxUtso.h>

#include "PD_PatternLV.h"
#include "core/testerbus/manager/ThreadInfo.h"
#include "core/testerbus/manager/TesterBusIf.h"

#include "PD3xGlobals.h"

#include <signal.h>
#include <stdio.h>
#include <string.h>
#include <sys/time.h>

using namespace std;
using namespace LTXC;
using namespace LTXC::PHX_PD3x;
using namespace LTXC::PHX_PD3x::SEG1::PD3;
using namespace Cosmos;

utl_HWAttr &GetPDDigitalFilter();

//-----------------------------------------------------------------------------
// Support functions
//-----------------------------------------------------------------------------
namespace {
    int32 runInstance = 0;
    double tolerance(0.01);
    UTL_DRIVER_MANAGER *dvrMgr = UTL_DRIVER_MANAGER::GetDriverManager();
    unsigned int hut_debug_code = 0;
    const int32 ENABLE_PDPatternLoaderTest         = 0x00000002;
    const int32 ENABLE_PDPatternLoaderKapTest      = 0x00000008;
    const int32 ENABLE_PDPatternLoaderCheckModLoad = 0x00000010;
    const int32 ENABLE_PDPatternIncEditTest        = 0x00000020;
    const int32 ENABLE_PDPatternVerifyErrors       = 0x00000040;

    static bool DBDone(false);

    // setenv PD3x_HUT_MULTI_SLOT_TEST 1
    bool isMultiSlotTest() {
        static bool multiSlotTest = !!::getenv("PD3x_HUT_MULTI_SLOT_TEST");
        return multiSlotTest;
    }

    // FloatM1D& VarigateFloatM1D(FloatM1D& v) {
    //     for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter) {
    //         SITE site = (*siter);
    //         for (int i = 0; i < v.GetSize(); ++i)
    //             v[site][i] += float(site) / 10.0 + (float(i) / 100.0);
    //     }
    //     return v;
    // }

    // UTL_PROPERTY_MANAGER* GetDigitalPropertyManager()
    // {
    //     static UTL_PROPERTY_MANAGER* DigitalPropMgr = NULL;
    //     if (DigitalPropMgr == NULL) {
    //         DigitalPropMgr = UTL_DRIVER_MANAGER::GetDriverManager()->GetPropertyManager("digital");
    //     }
    //     return (DigitalPropMgr);
    // }
    
    //----------------------------------------------------------------------------
    // bool IsOnTester() {
    //     static bool onTester = evc_RunTime::ConnectedToTester();
    //     return onTester;
    // }
    
    //----------------------------------------------------------------------------
    // bool IsSim() {
    //     return !IsOnTester();
    // }


} // namespace


// *****************************************************************************

const char *SetupNames[] = {
	"DIGSetup1"
};

std::string getTmpDir()

{
        pid_t processId = getpid();
        uid_t userid = getuid();
        char tmpDir[40];
        sprintf(tmpDir,"errors_u%d_p%d_%d", userid, processId, runInstance);
        std::string tmpDumpDir(tmpDir);
        return tmpDumpDir;
}

void CreateDumpDir(std::string dirName)
{
    // create dir to store dmp files
    std::string cmd = "mkdir ";
    cmd += dirName;
    system(cmd.c_str());
}

void saveDumpFile(std::string dirName, std::string fileName)
{
        
    // mv dmp file
    std::string cmd = "mv ";
    cmd += fileName;
    cmd += " ";
    cmd += dirName;
    cmd += "/";
    cmd += fileName;
    system(cmd.c_str());
}

const unsigned int MaxPatternPerSetup = 7;
struct PatternLoadInfoStruct {
    char PatName[256];
    bool ExpectedResult;
    unsigned int ExpectedCount;
    
};

const unsigned int Setup2offset = 7;
const unsigned int MaxPatternPerSetup2 = 2;
const unsigned int TotalPats = MaxPatternPerSetup+MaxPatternPerSetup2;
PatternLoadInfoStruct PatternLoaderPatternInfo[TotalPats] = {
      { "DIGFormats", true, 2620041 },
      { "DIGPat1", true, 6 },
      { "DIGPat128", true, 4783469 },
      { "DIGPat8kminus1", true, 5728447 },
      { "DIGPat10k", true, 22422 },
      { "DIGPat7Blocks", true, 112110 },
      { "DIGPatMultipleTS", true, 4783469 },
      { "MSDIAllFormatJSRI", true, 539},
};


PatternLoadInfoStruct KapPatternLoaderPatternInfo[] = {
      { "PDKapPatTest"},
      { "PDPatKap" },
};
const unsigned int NumKapPats = sizeof(KapPatternLoaderPatternInfo) / sizeof(PatternLoadInfoStruct);


PatternLoadInfoStruct DecodePatErrorInfo[] = {
      { "DIGPatDecode"}
};
const unsigned int NumDecodePats = sizeof(DecodePatErrorInfo) / sizeof(PatternLoadInfoStruct);

PatternLoadInfoStruct DR8PatternLoaderPatternInfo[] = {
      { "DIGPatDR8"},
};
const unsigned int NumDR8Pats = sizeof(DR8PatternLoaderPatternInfo) / sizeof(PatternLoadInfoStruct);

PatternLoadInfoStruct DR3PatternLoaderPatternInfo[] = {
      { "DIGPatDR3"},
};
const unsigned int NumDR3Pats = sizeof(DR3PatternLoaderPatternInfo) / sizeof(PatternLoadInfoStruct);


// *****************************************************************************


// ---------------------------------------------------------------------------

static unsigned int htoi(const char* s)
{
	unsigned int code;
	std::istringstream(s) >> std::hex >> code;
	return (code);
}

int PDSlot = -1; 

TEST(AdapterBoardSetup)
{
    cout << endl << endl << "Start of TEST(AdapterBoardSetup)" << endl;

    StringS AdapterObjectName = "";
    int numOfPd3xBoards(0);
    BoardInfoStruct slotInfo;
    BoolS isSoltValid(false);
    IntS imaMod(SYS.GetIMAModuleNumber());
    int slot((imaMod == 0) ? 1 : 33);
    int numOfBoards(20 + slot);
    for ( ; slot < numOfBoards; ++slot){
        slotInfo = SYS.TesterBoardInfo(TESTHEAD_CRATE, slot, isSoltValid);
        if ((isSoltValid) && ((strcmp(slotInfo.PartName, "PHX_PD3x") == 0))) {
            if (PDSlot == -1)
                PDSlot = slot;
            ++numOfPd3xBoards;
        }
    }
    if (numOfPd3xBoards == 0) {
        cout << endl << "!!! WARNING !!!" << endl;
        cout << "No PD3x board in the tester" << endl;
        DBDone = false;
        CHECK(DBDone == true);
        cout << "End of TEST(AdapterBoardSetup)" << endl;
        return;
    }

    if (!isMultiSlotTest()) { // single PD3x slot used for the SQA testing
        AdapterObjectName = "PD3x_16Sites_AdapterBoard";
    } else { // multiple PD3x slots used for integration testing
        switch (numOfPd3xBoards) {
        case 1:
            AdapterObjectName = "PD3x_16Sites_AdapterBoard";
            break;
        case 2:
            AdapterObjectName = "PD3x_32Sites_AdapterBoard";
            break;
        case 3:
            AdapterObjectName = "PD3x_48Sites_AdapterBoard";
            break;
        case 4:
        default:
            AdapterObjectName = "PD3x_64Sites_AdapterBoard";
            break;
        }
    }
    
    Adapterboard AdapterObject = Adapterboard::Find(AdapterObjectName);
    if (AdapterObject.Valid()) {
       BaseSymbol *symb = TR_FindSymbol((const char *)AdapterObjectName);
       if (symb != NULL) {
           EV_CURTP -> SetActiveLoadboard(symb);
           std::cout << "Setting Adapterboard to " << AdapterObjectName << std::endl;
           DBDone = true;
       }
    }
    else {
        cout << endl << "!!! WARNING !!!" << endl;
        cout << "The Adapter Board Object name \"" << AdapterObjectName << "\" is not valid or does not exist!!!" << endl;
        DBDone = false;
    }

    CHECK(DBDone == true);
    cout << "End of TEST(AdapterBoardSetup)" << endl;    
}

// ---------------------------------------------------------------------------

// This should be the 2nd TEST to ensure these variables gets set correctly
TEST (SetGlobalDebugEnvironment)
{
    hut_debug_code = 0;
    const char *HUT_DEBUG_STRING = getenv("PDPatternLoaderTestHUT_DEBUG");
    if (HUT_DEBUG_STRING != NULL) {
        // If environment variable is set, use it to define the debug setting
        hut_debug_code = htoi(HUT_DEBUG_STRING);
        std::cout << "PDPatternLoaderTestHUT_DEBUG (input string) : " << HUT_DEBUG_STRING 
                  << " - hut_debug_code = " << hut_debug_code << " (0x" 
                  << hex << hut_debug_code << dec << ")" << std::endl;
    } // if (HUT_DEBUG_STRING != NULL)
    else {
        // If environment variable is NOT set, use the OperatorVariable setting
        struct opvar_hut_debug_struct {
            const char* OpVarName;
            unsigned int HutDebugValue;
        } opvar_hut_debug_array[] = {
            { "ENABLE_PDPatternLoaderTest",         ENABLE_PDPatternLoaderTest          },
            { "ENABLE_PDPatternLoaderKapTest",      ENABLE_PDPatternLoaderKapTest       },
            { "ENABLE_PDPatternLoaderCheckModLoad", ENABLE_PDPatternLoaderCheckModLoad  },
            { "ENABLE_PDIncEditTest",               ENABLE_PDPatternIncEditTest  },
            { "ENABLE_PDPatternVerifyErrors",       ENABLE_PDPatternVerifyErrors },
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

bool CheckPatternMemoryInfo(std::string patName, 
			    unsigned int slot, 
			    std::vector<unsigned int > chansToDump,
			    const char* subname,
			    bool displayVecLocs,
			    int domainId = 0)
{

    IMPORT_UT_CONTEXT();

    UTLDigitalSlice digSlice(domainId,1);
    PD_PatternLV* patlv = PD_PatternLV::GetPatternLV(patName.c_str(), digSlice);
    CHECK(patlv != NULL);
    unsigned int parStartAddr =   (patlv->GetParallelPhysicalAddress()/56) * 8;
    unsigned int parNumVecs = patlv->GetPatternSize();

    // Dump Segment 1 for Pattern
    std::string seg1DumpName(patName);
    if (subname != NULL)
	seg1DumpName += "_Seg1"+ std::string(subname) + ".dump";
    else
	seg1DumpName += "_Seg1.dump";
    FILE *fp = fopen(seg1DumpName.c_str(), "w");
    CHECK(fp != NULL);
    if (fp == NULL) return false;

    std::cout << "Read pattern memory for " << patName << " slot " << slot << " segment 1" << std::endl;
    PD_PatternLV::DumpPatternMemory(fp, slot, 1, parStartAddr, parNumVecs, chansToDump, displayVecLocs);
     fclose(fp);

    // Dump Segment 2 for Pattern
    std::string seg2DumpName(patName);
    if (subname != NULL)
	seg2DumpName += "_Seg2"+ std::string(subname) + ".dump";
    else
	seg2DumpName += "_Seg2.dump";

    fp = fopen(seg2DumpName.c_str(), "w");
    CHECK(fp != NULL);
    if (fp == NULL) return false;

    std::cout << "Read pattern memory for " << patName << " slot " << slot << " segment 2" << std::endl;
    PD_PatternLV::DumpPatternMemory(fp, slot, 2, parStartAddr, parNumVecs, chansToDump, displayVecLocs);
    fclose(fp);

    // Dump Segment 3 for Pattern
    std::string seg3DumpName(patName);
    if (subname != NULL)
	seg3DumpName += "_Seg3"+ std::string(subname) + ".dump";
    else
	seg3DumpName += "_Seg3.dump";
    fp = fopen(seg3DumpName.c_str(), "w");
    CHECK(fp != NULL);
    if (fp == NULL) return false;

    std::cout << "Read pattern memory for " << patName << " slot " << slot << " segment 3" << std::endl;
    PD_PatternLV::DumpPatternMemory(fp, slot, 3, parStartAddr, parNumVecs, chansToDump, displayVecLocs);
    fclose(fp);

    // Dump Segment 4 for Pattern
    std::string seg4DumpName(patName);
    if (subname != NULL)
	seg4DumpName += "_Seg4"+ std::string(subname) + ".dump";
    else
	seg4DumpName += "_Seg4.dump";
    fp = fopen(seg4DumpName.c_str(), "w");
    CHECK(fp != NULL);
    if (fp == NULL) return false;

    std::cout << "Read pattern memory for " << patName << " slot " << slot << " segment 4" << std::endl;
    PD_PatternLV::DumpPatternMemory(fp, slot, 4, parStartAddr, parNumVecs, chansToDump, displayVecLocs);
    fclose(fp);

    // compare the pattern memory for first segment
    std::string parSeg1diffCmd;
    parSeg1diffCmd.clear();
    parSeg1diffCmd += "diff -q ";
    parSeg1diffCmd += seg1DumpName;
    parSeg1diffCmd += " ";
    parSeg1diffCmd += seg1DumpName;
    parSeg1diffCmd += ".gold";

    std::string parSeg2diffCmd;
    parSeg2diffCmd.clear();
    parSeg2diffCmd += "diff -q ";
    parSeg2diffCmd += seg2DumpName;
    parSeg2diffCmd += " ";
    parSeg2diffCmd += seg2DumpName;
    parSeg2diffCmd += ".gold";

    std::string parSeg3diffCmd;
    parSeg3diffCmd += "diff -q ";
    parSeg3diffCmd += seg3DumpName;
    parSeg3diffCmd += " ";
    parSeg3diffCmd += seg3DumpName;
    parSeg3diffCmd += ".gold";

    std::string parSeg4diffCmd;
    parSeg4diffCmd += "diff -q ";
    parSeg4diffCmd += seg4DumpName;
    parSeg4diffCmd += " ";
    parSeg4diffCmd += seg4DumpName;
    parSeg4diffCmd += ".gold";

    bool status = true;
    bool diffStatus = true;
    
    std::string saveDirName = getTmpDir();
    bool dumpDirCreated = false;

    diffStatus = (system(parSeg1diffCmd.c_str()) == 0);
    if (diffStatus == false) {
        if (dumpDirCreated == false) {
            CreateDumpDir(saveDirName);
            dumpDirCreated = true;
        }
        saveDumpFile(saveDirName, seg1DumpName);
    }
    status &= diffStatus;

    diffStatus = (system(parSeg2diffCmd.c_str()) == 0);
    if (diffStatus == false) {
        if (dumpDirCreated == false) {
            CreateDumpDir(saveDirName);
            dumpDirCreated = true;
        }
        saveDumpFile(saveDirName, seg2DumpName);
    }
    status &= diffStatus;

    diffStatus = (system(parSeg3diffCmd.c_str()) == 0);
    if (diffStatus == false) {
        if (dumpDirCreated == false) {
            CreateDumpDir(saveDirName);
            dumpDirCreated = true;
        }
        saveDumpFile(saveDirName, seg3DumpName);
    }
    status &= diffStatus;

    diffStatus = (system(parSeg4diffCmd.c_str()) == 0);
    if (diffStatus == false) {
        if (dumpDirCreated == false) {
            CreateDumpDir(saveDirName);
            dumpDirCreated = true;
        }
        saveDumpFile(saveDirName, seg4DumpName);
    }
    status &= diffStatus;
    runInstance++;
    return status;

}


int32 getTotalCycleCountFunc(const PinML& pins)
{
    utl_IPinML ipins = UTL_GetInternalPinML(pins);
    ipins.SetFilter(GetPDDigitalFilter());
    const LTXC::Core::Resource myRsrcs(ipins.GetFilteredTesterBusResource());
    LTXC::Core::Register &reg(LTXC::Core::TesterBusIf().getThreadInfo().getHWContext().getRegister());
    LTXC::Core::SegmentRsrcIter segItr(myRsrcs);
    reg.setResource(*segItr);
    const int regAddr = LTXC::PHX_PD3x::SEG1::PD3::FCC_TSTCB;
    int32 val = 0; // reg.read(regAddr); TODO: uncomment this line
    return val;
}



bool VerifyPattern(EVO_TIPattern* tipat, PD_PatternLV* patlv, UTLDigitalSlice digSlice)
{
    tipat->EnableFlexFileSharing();
    bool verifyStatus = patlv->VerifyPattern(digSlice, (hut_debug_code & ENABLE_PDPatternVerifyErrors));
    
    EVf_FlexFile* flexfile = tipat->GetSharedFlexFile();
    tipat->DisableFlexFileSharing();
    if (flexfile != NULL) {
        flexfile->CloseFile();
        delete flexfile;
    }
    return verifyStatus;
}


#if defined(DEBUG_DATA)           
void dumpMemoryChunck(int32 loadAddr)
{
    Core::Register &reg = Core::HWContext::getCurrentThreadHWContext().getRegister();
    LTXC::Core::Instrument *instr(LTXC::Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(PDSlot));
    if (instr != NULL) {
        LTXC::Core::RegisterBus &regBus(instr->getRegisterBusByIndex(1));
        reg.setRegisterBus(regBus);
        reg.write(DDRDAT_P, (loadAddr+PD_PatternMemLoadOffset) & DDRDAT_P_ADR);
        for (int index = 0; index < 56; index++ ) {
            unsigned int data = reg.read(DDRDAT);
            std::cout << "data[" << index << "] = " << std::showbase << std::hex << data << std::dec  << std::endl;
        }
        std::cout << std::endl;
    }
}
#endif // defined(DEBUG_DATA)           


// change the state of the data for the specified vector in memory (this will flip the
// bit values for the vector, the purpose is to check VerifyPattern to make sure it catches
// data that is loaded incorrectly.
void ModifyPatternData(int loadAddr, int vecOffset, int tchannel)
{
    Core::Register &reg = Core::HWContext::getCurrentThreadHWContext().getRegister();
    LTXC::Core::Instrument *instr(LTXC::Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(PDSlot));
    if (instr != NULL) {
        int chanSeg = (tchannel / 80) +1;
        int channel = tchannel % 80;
        

        LTXC::Core::RegisterBus &regBus(instr->getRegisterBusByIndex(chanSeg));
        reg.setRegisterBus(regBus);
        std::vector<unsigned int>  memData;
        int memBlkAddr = ((loadAddr+vecOffset)/8)*56;  // address of memory block which contains vecOffset
                                                         
        // read the 8 vector chunk that includes the vector to be modified
        reg.write(DDRDAT_P, (memBlkAddr+PD_PatternMemLoadOffset) & DDRDAT_P_ADR);
        for (int index = 0; index < 56; index++ ) {
            unsigned int data = reg.read(DDRDAT);
            memData.push_back(data);
        }

        // modify data data for the vector at vecOffset and pgid
        int wordIndex = channel / 4;
        int wordOffset = channel % 4;
        int dataBit = 0x1 << (wordOffset*8 +vecOffset % 8);
        
        memData[wordIndex] ^= dataBit;
        memData[wordIndex+20] ^= dataBit;
        
        // write the data back to memory.
        reg.write(DDRDAT_P, (memBlkAddr+PD_PatternMemLoadOffset) & DDRDAT_P_ADR);
        for (int index = 0; index < 56; index++ ) {
            reg.write(DDRDAT, memData[index]);
        }
    }
}

bool DoPDVerifyTest(std::string pseqName)
{
    IMPORT_UT_CONTEXT();
    bool status = true;
    //    try {
        UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);
	PinML pins("AllPins");
	std::set<int> slotList;
	std::map<int, std::vector<unsigned int> > segChanToDumpMap;
	std::vector<unsigned int>channel_list;
	for (int ch = 0; ch < 320; ch++)
	    channel_list.push_back(ch);
	segChanToDumpMap[PDSlot] = channel_list;
        
	UnitTestSetupObjects setupObjects("PDVerifyTest__0", "Mask1", "diag_levels", pseqName.c_str());
	CHECK(setupObjects.Valid());
	if (setupObjects.Valid()) {
            
            // connect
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
            
            DIGITAL.SetTimeout(0.1);
            TMResultM resultM;
                
            std::string patName("PDVerifyPat");            
            resultM =  DIGITAL.TestPattern(patName.c_str(), true, TM_PASS);
            Breakpoint("AfterBurst1");

	    // Clear the Pattern memory
            UTLDigitalSlice digSlice(0,1);
            EVO_TIPattern *tipat = (EVO_TIPattern*)TR_FindSymbol(patName.c_str(), EV_TI_PATTERN);
            PD_PatternLV* patlv1 = PD_PatternLV::GetPatternLV(patName.c_str(), digSlice);
            CHECK(patlv1 != NULL);
            unsigned int parStartAddr1 =   (patlv1->GetParallelPhysicalAddress()/56) * 8;
            unsigned int parNumVecs = patlv1->GetPatternSize();

            // clear the pattern memory before loading the patterns
            cout << "Clearing memory from " << parStartAddr1 << " to " << parStartAddr1+parNumVecs << endl;
            PD_PatternLV::ClearPatternMemory(pins, parStartAddr1 , parNumVecs, slotList, segChanToDumpMap);
	    Breakpoint("AfterClearPatMem");

            // modify data in the pattern to cause it to be loaded.
            UTL::Pattern pat(StringS(patName.c_str()));
            CHECK_EQUAL(pat.Valid(), true);
            bool bstatus = pat.SetMicroInstruction(0, StringS("RPT 10"));
            CHECK_EQUAL(bstatus, true);
            bstatus = pat.SetMicroInstruction(0, StringS("NOP"));
            CHECK_EQUAL(bstatus, true);

            // run the pattern a verify if passes, this loads and executes the pattern.
            resultM =  DIGITAL.TestPattern(patName.c_str(), true, TM_PASS);
            Breakpoint("AfterBurst2");

            // verify the load using the gold files
            // verify the load using the gold files
            bool goldStatus = CheckPatternMemoryInfo(patName, PDSlot, segChanToDumpMap[PDSlot], NULL, false);
            CHECK(goldStatus == true);

            Core::Register &reg = Core::HWContext::getCurrentThreadHWContext().getRegister();
            LTXC::Core::Instrument *instr(LTXC::Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(PDSlot));
            if (instr == NULL) return false;
            LTXC::Core::RegisterBus &regBus(instr->getRegisterBusByIndex(1));
            reg.setRegisterBus(regBus);

            
            // verify the load using verify pattern
            bool verifyStatus = VerifyPattern(tipat, patlv1, digSlice);
            CHECK(verifyStatus == true);

            // read micro-instr data for vector 2
            int32 microAddr = parStartAddr1 + 45; // upper 32 bits of the instruction 
            reg.write(DDRDAT_P, (microAddr+PD_PatternMemLoadOffset) & DDRDAT_P_ADR);
            unsigned int data = reg.read(DDRDAT);
            std::cout << "Before ModifyRepeatCounter MicroInstr data vector 11 = " << std::showbase << std::hex << data << std::dec << std::endl;

            std::cout << std::endl;
            std::cout << "ModifyRpt vector 11 change from rpt 10 to rpt 100, directly write to memory" <<std::endl;
            // moodfiy the pattern memory without re-loading the pattern
            std::string label = patName + std::string(".rptlabel1");
            DIGITAL.ModifyRepeatCounter(label.c_str(), 100);
#if defined(DEBUG_DATA)           
            dumpMemoryChunck(parStartAddr1);
#endif // defined(DEBUG_DATA)           


            reg.write(DDRDAT_P, (microAddr + PD_PatternMemLoadOffset) & DDRDAT_P_ADR);
            data = reg.read(DDRDAT);
            std::cout << "After ModifyRepeatCounter MicroInstr data vector 11 = " << std::showbase << std::hex << data << std::dec << std::endl;
            
            verifyStatus = VerifyPattern(tipat, patlv1, digSlice);
            CHECK(verifyStatus == false);

            
            std::cout << std::endl;
            std::cout << "ModifyRpt vector 11, change from rpt 100 back to rpt 10, directly write to memory" <<std::endl;
            // moodfiy the pattern memory without re-loading the pattern
            DIGITAL.ModifyRepeatCounter(label.c_str(), 10);
            
            verifyStatus = VerifyPattern(tipat, patlv1, digSlice);
            CHECK(verifyStatus == true);
#if defined(DEBUG_DATA)           
            dumpMemoryChunck(parStartAddr1);
#endif
            std::cout << std::endl;
            std::cout << "ModifyRpt vector 80 change from rpt 500 to rpt 200, directly write to memory" <<std::endl;
            // moodfiy the pattern memory without re-loading the pattern
            std::string label2 = patName + std::string(".rptlabel2");
            DIGITAL.ModifyRepeatCounter(label2.c_str(), 200);
            
            verifyStatus = VerifyPattern(tipat, patlv1, digSlice);
            CHECK(verifyStatus == false);
            
            std::cout << std::endl;
            std::cout << "ModifyRpt vector 80 change from rpt 200 back to rpt 500, directly write to memory" <<std::endl;
            // moodfiy the pattern memory without re-loading the pattern
            DIGITAL.ModifyRepeatCounter(label2.c_str(), 500);
            
            verifyStatus = VerifyPattern(tipat, patlv1, digSlice);
            CHECK(verifyStatus == true);

            std::cout << std::endl;
            std::cout << "ModifyRpt vector 8191 change from rpt 8191 to rpt 20000, directly write to memory" <<std::endl;
            // moodfiy the pattern memory without re-loading the pattern
            std::string label3 = patName + std::string(".block0End");
            DIGITAL.ModifyRepeatCounter(label3.c_str(), 20000);
            
            verifyStatus = VerifyPattern(tipat, patlv1, digSlice);
            CHECK(verifyStatus == false);
            
            std::cout << std::endl;
            std::cout << "ModifyRpt vector 8191 change from rpt 20000 back to rpt 8191, directly write to memory" <<std::endl;
            // moodfiy the pattern memory without re-loading the pattern
            DIGITAL.ModifyRepeatCounter(label3.c_str(), 8191);
            
            verifyStatus = VerifyPattern(tipat, patlv1, digSlice);
            CHECK(verifyStatus == true);

            std::cout << std::endl;
            std::cout << "ModifyRpt vector 8192 change from rpt 8192 to rpt 40000, directly write to memory" <<std::endl;
            // moodfiy the pattern memory without re-loading the pattern
            std::string label4 = patName + std::string(".block1Start");
            DIGITAL.ModifyRepeatCounter(label4.c_str(), 40000);
            
            verifyStatus = VerifyPattern(tipat, patlv1, digSlice);
            CHECK(verifyStatus == false);
            
            std::cout << std::endl;
            std::cout << "ModifyRpt vector 8192 change from rpt 40000 back to rpt 8192, directly write to memory" <<std::endl;
            // moodfiy the pattern memory without re-loading the pattern
            DIGITAL.ModifyRepeatCounter(label4.c_str(), 8192);
            
            verifyStatus = VerifyPattern(tipat, patlv1, digSlice);
            CHECK(verifyStatus == true);

            std::cout << std::endl;
            std::cout << "Modified vector data for channel 20, vecOFset 3, to cause verify fail" << std::endl;
            std::cout << "Modified vector data for channel 105, vecOFset 5, to cause verify fail" << std::endl;
            std::cout << "Modified vector data for channel 260, vecOFset 7, to cause verify fail" << std::endl;
            // make the vector data invalid by flipping the data bits
            ModifyPatternData(parStartAddr1, 3, 19);
            ModifyPatternData(parStartAddr1, 5, 104);
            ModifyPatternData(parStartAddr1, 7, 259);
            verifyStatus = VerifyPattern(tipat, patlv1, digSlice);
            CHECK(verifyStatus == false);

            std::cout << std::endl;
            std::cout << "Modified vector data for channel 20, vecOFset 3, to fix verify fail" << std::endl;
            // make the vector data valid by flipping the data bits
            ModifyPatternData(parStartAddr1, 3, 19);
            verifyStatus = VerifyPattern(tipat, patlv1, digSlice);
            CHECK(verifyStatus == false);

            std::cout << std::endl;
            std::cout << "Modified vector data for channel 266, vecOFset 7, to cause verify fail" << std::endl;
            ModifyPatternData(parStartAddr1, 7, 259);
            verifyStatus = VerifyPattern(tipat, patlv1, digSlice);
            CHECK(verifyStatus == false);

            std::cout << std::endl;
            std::cout << "Modified vector data for channel 105, vecOFset 5, to cause verify fail" << std::endl;
            ModifyPatternData(parStartAddr1, 5, 104);
            verifyStatus = VerifyPattern(tipat, patlv1, digSlice);
            CHECK(verifyStatus == true);


	}
	ev_RunTime.Zap(TRUE);
        //    }
    //    UTL_COSMOS_HANDLE_EXCEPTIONS(NO_SITES, UTL_VOID);
    return status;

}

#if 1
// ---------------------------------------------------------------------------------------------------------------
// This test validates the functionality of the PD_Pattern::VerifyPattern method to check the pattern memory
// against what was loaded to the pattern memory. The VerifyPattern call does the check by generating the data
// to load from the pattern upf file / pattern workspace, then comparing this with the data in memory.  This
// test will use a gold file for a know pattern to verify the pattern was loaded correctly, then call
// VerifyPattern and check the memory. This will be done before and after the memory contents is modified
// with registers writes to verify the modifications are caught by VerifyPattern and the gold methods.
// ---------------------------------------------------------------------------------------------------------------
TEST(ValidatePatternVerify)
{

    cout << endl << "Start of TEST(PDPatternVerifyTest)" << endl;
    bool status = DoPDVerifyTest("PDVerifySetup");
    CHECK_EQUAL(true, status);

    cout << "End of TEST(PDPatternVerifyest)" << endl << endl;
}

#endif

bool DoPDLoaderTest(std::string pseqName, bool pdOnly = false)
{
    IMPORT_UT_CONTEXT();
    bool status = true;
    try {
        UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);
	PinML pins("AllPins");
	std::set<int> slotList;
	std::map<int, std::vector<unsigned int> > segChanToDumpMap;
        
	UnitTestSetupObjects setupObjects("DIGTest__0", "Mask1", "diag_levels", pseqName.c_str());
	CHECK(setupObjects.Valid());
	if (setupObjects.Valid()) {
            
            // connect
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
            
            DIGITAL.SetTimeout(0.1);
            TMResultM resultM;
                
            int numPats = MaxPatternPerSetup;

	    // Run the patterns once before modifying them
	    for ( unsigned int ii = 0; ii < numPats; ii++ ) {
                
		// run the pattern a verify if passes, this loads and executes the pattern.
                std::string patName = PatternLoaderPatternInfo[ii].PatName;
		resultM =  DIGITAL.TestPattern(patName.c_str(), true, TM_PASS);
		Breakpoint("AfterBurst1");
	    }

	    
	    // Clear the Pattern memory

	    Breakpoint("BeforeClearPatMem");
	    for ( unsigned int pindex = 0; pindex < numPats; pindex++ ) {

		UTLDigitalSlice digSlice(0,1);
                std::string patName = PatternLoaderPatternInfo[pindex].PatName;

		PD_PatternLV* patlv1 = PD_PatternLV::GetPatternLV(patName.c_str(), digSlice);
		CHECK(patlv1 != NULL);
		unsigned int parStartAddr1 =   (patlv1->GetParallelPhysicalAddress()/56) * 8;
		unsigned int parNumVecs = patlv1->GetPatternSize();
	    
		// clear the pattern memory before loading the patterns
		cout << "Clearing memory from " << parStartAddr1 << " to " << parStartAddr1+parNumVecs << endl;
		PD_PatternLV::ClearPatternMemory(pins, parStartAddr1 , parNumVecs, slotList, segChanToDumpMap);
	    }
	    Breakpoint("AfterClearPatMem");
	    
	    
	    // Modify the patterns and run them to cause them to be reloaded
	    for ( unsigned int ii = 0; ii < numPats; ii++ ) {

		// modify data in the pattern to cause it to be loaded.
		UTL::Pattern pat(StringS(PatternLoaderPatternInfo[ii].PatName));
		CHECK_EQUAL(pat.Valid(), true);
		bool bstatus = pat.SetMicroInstruction(0, StringS("RPT 4"));
		CHECK_EQUAL(bstatus, true);
		bstatus = pat.SetMicroInstruction(0, StringS("RPT 5"));
		CHECK_EQUAL(bstatus, true);
		// run the pattern a verify if passes, this loads and executes the pattern.
                std::string patName = PatternLoaderPatternInfo[ii].PatName;
		resultM =  DIGITAL.TestPattern(patName.c_str(), true, TM_PASS);
		Breakpoint("AfterBurst2");
	    }

            for ( unsigned int ii = 0; ii < numPats; ii++ ) {
                UTLDigitalSlice digSlice(0,1);
                std::string patName = PatternLoaderPatternInfo[ii].PatName;
                EVO_TIPattern *tipat = (EVO_TIPattern*)TR_FindSymbol(patName.c_str(), EV_TI_PATTERN);
                PD_PatternLV* patlv1 = PD_PatternLV::GetPatternLV(patName.c_str(), digSlice);
                bool verifyStatus = VerifyPattern(tipat, patlv1, digSlice);
                CHECK(verifyStatus == true);
            }



	}
	ev_RunTime.Zap(TRUE);
    }
    UTL_COSMOS_HANDLE_EXCEPTIONS(NO_SITES, UTL_VOID);
    return status;
}


TEST(PDPatternLoaderTest)
{

    bool status = true;
    if ((!(hut_debug_code & ENABLE_PDPatternLoaderTest))) {
	cout << endl << "Skipping TEST(PDPatternLoaderTest)" << endl << endl;
	return;
    }
    cout << endl << "Start of TEST(PDPatternLoaderTest)" << endl;
    status = DoPDLoaderTest("DIGSetup1");
    CHECK_EQUAL(true, status);

    cout << "End of TEST(PDPatternLoaderTest)" << endl << endl;
}


#if 1

// ---------------------------------------------------------------------------

bool DoPDPatternLoaderKapTest (std::string patSetup, bool pdOnly)
{
    IMPORT_UT_CONTEXT();
    bool status = true;

    try {
        UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);
	PinML pins("AllPins");
	std::set<int> slotList;
	std::map<int, std::vector<unsigned int> > segChanToDumpMap;

        DIGITAL.SetTimeout(0.1);

	UnitTestSetupObjects setupObjects("Flow1_OnStart_0_0__0", "Mask1", "diag_levels", patSetup.c_str());
	CHECK(setupObjects.Valid());
	
	if (setupObjects.Valid()) {

	    // connect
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

	    // Run the patterns once before clearing pattern memory
	    TMResultM resultM;
	    TMResultM resultsM;

            std::string patName1("PDKapPatTest");
            DIGITAL.ClearActiveKeepAlivePattern();
	    resultM =  DIGITAL.TestPattern(StringS(patName1.c_str()), true, TM_PASS);
	    Breakpoint("AfterBurst");

	    // clear the pattern memory before loading the patterns (memory for JumpBurstMS and PatMS
	    Breakpoint("BeforeClearPatMem");
	    for ( unsigned int pindex = 0; pindex < NumKapPats; pindex++ ) {

		UTLDigitalSlice digSlice(0,1);
                std::string patName = KapPatternLoaderPatternInfo[pindex].PatName;
		PD_PatternLV* patlv1 = PD_PatternLV::GetPatternLV(patName.c_str(), digSlice);
		CHECK(patlv1 != NULL);
		unsigned int parStartAddr1 =   (patlv1->GetParallelPhysicalAddress()/56) * 8;
		unsigned int parNumVecs = patlv1->GetPatternSize();
	    
		// clear the pattern memory before loading the patterns
		cout << "Clearing memory from " << parStartAddr1 << " to " << parStartAddr1+parNumVecs << endl;
		PD_PatternLV::ClearPatternMemory(pins, parStartAddr1 , parNumVecs, slotList, segChanToDumpMap);
	    }
	    Breakpoint("AfterClearPatMem");


            DIGITAL.SetActiveKeepAlivePattern(Pattern("PDPatKap"));

	    // Modify the patterns and run them to cause the pattern to be loaded.
	    for ( unsigned int ii = 0; ii < NumKapPats; ii++ ) {

                std::string patName = KapPatternLoaderPatternInfo[ii].PatName;

		// modify data in the pattern to cause it to be loaded.
		UTL::Pattern pat(patName.c_str());
		CHECK_EQUAL(pat.Valid(), true);
		bool bstatus = pat.SetMicroInstruction(0, StringS("RPT 6"));
		CHECK_EQUAL(bstatus, true);
		bstatus = pat.SetMicroInstruction(0, StringS("RPT 5"));
		CHECK_EQUAL(bstatus, true);
		// run the pattern a verify if passes, this loads and executes the pattern.
	    }

	    resultM =  DIGITAL.TestPattern(StringS(patName1.c_str()), true, TM_PASS);
	    Breakpoint("After Modify");


            DIGITAL.ClearActiveKeepAlivePattern();
            DIGITAL.AbortPattern();


            for ( unsigned int ii = 0; ii < NumKapPats; ii++ ) {
                UTLDigitalSlice digSlice(0,1);
                std::string patName = KapPatternLoaderPatternInfo[ii].PatName;
                EVO_TIPattern *tipat = (EVO_TIPattern*)TR_FindSymbol(patName.c_str(), EV_TI_PATTERN);
                PD_PatternLV* patlv1 = PD_PatternLV::GetPatternLV(patName.c_str(), digSlice);
                bool verifyStatus = VerifyPattern(tipat, patlv1, digSlice);
                CHECK(verifyStatus == true);
                if (verifyStatus == false)
                    status = false;
            }
	}
	ev_RunTime.Zap(TRUE);
    }
    UTL_COSMOS_HANDLE_EXCEPTIONS(NO_SITES, UTL_VOID)

    cout << "End of TEST(PDPatternLoaderKapTest)" << endl << endl;
    return status;
}

TEST(PDPatternLoaderKapTest)
{
    if ((!(hut_debug_code & ENABLE_PDPatternLoaderKapTest))) {
	cout << endl << "Skipping TEST(PDPatternLoaderKapTest)" << endl << endl;
	return;
    }
    cout << endl << "Start of TEST(PDPatternLoaderKapTest)" << endl;
    bool verifyStatus = DoPDPatternLoaderKapTest("DIGSetup1Kap", false);
    CHECK_EQUAL(true, verifyStatus);
    cout << "End of TEST(PDPatternLoaderKapTest)" << endl << endl;
}


bool DoPDPatternLoaderCheckMod(std::string patSetup, bool pdOnly = false)
{
    IMPORT_UT_CONTEXT();
    bool status = true;
    try {
        UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);
	PinML pins("AllPins");
	std::set<int> slotList;
	std::map<int, std::vector<unsigned int> > segChanToDumpMap;

	UnitTestSetupObjects setupObjects("Flow1_OnStart_0_0__0", "Mask1", "diag_levels", patSetup.c_str());
	CHECK(setupObjects.Valid());
	if (setupObjects.Valid()) {

	    // connect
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

	    DIGITAL.SetTimeout(0.1);
	    TMResultM resultM;

            std::string patName("DIGPatBlocksModBoundaries");
	    EVO_TIPattern *tipat = (EVO_TIPattern*) TR_FindSymbol ( patName.c_str(), EV_TI_PATTERN);
	    CHECK(tipat != NULL);
	    
	    PatternLV* generic_patlv = tipat->GetGenericPatternLVI(0);
	    CHECK(generic_patlv != NULL);
	    
	    UTL::Pattern pat(StringS(patName.c_str()));
	    CHECK_EQUAL(pat.Valid(), true);
	    bool bstatus = pat.SetMicroInstruction(0, StringS("RPT 7"));
	    CHECK_EQUAL(bstatus, true);
	    bstatus = pat.SetMicroInstruction(0, StringS("RPT 8"));
	    CHECK_EQUAL(bstatus, true);
	    

	    // Run the pattern once before deleteing the vectors.
	    resultM =  DIGITAL.TestPattern(StringS(patName.c_str()), true, TM_PASS);
	    Breakpoint("AfterBoundariesLoad1");
	    int32 initialCount = getTotalCycleCountFunc(pins);

	    
	    // Clear the Pattern memory
	    UTLDigitalSlice digSlice(0,1);
	    PD_PatternLV* patlv1 = PD_PatternLV::GetPatternLV(patName.c_str(), digSlice);
	    CHECK(patlv1 != NULL);
	    unsigned int parStartAddr1 =   (patlv1->GetParallelPhysicalAddress()/56) * 8;
	    unsigned int parNumVecs1 = patlv1->GetPatternSize();
	    //	    printf ("PatternSize before delete = %d, src pattern size = %d\n", parNumVecs1, generic_patlv->GetPatternSize());
	    
	    // clear the pattern memory before loading the patterns
	    cout << "Clearing memory from " << parStartAddr1 << " to " << parStartAddr1+parNumVecs1 << endl;
	    Breakpoint("BeforeClearPatMem");
	    PD_PatternLV::ClearPatternMemory(pins, parStartAddr1 , parNumVecs1, slotList, segChanToDumpMap);
	    Breakpoint("AfterClearPatMem");
	    
	    
	    DIGITAL.SetTimeout(0.1);
	    // Modify the patterns and run them to cause them to be reloaded.
	    
	    // modify data in the pattern to cause it to be loaded.

	    int istatus = 0;
	    istatus = generic_patlv->DeleteVector(8191, 1);   // load block 1 at Mod 7 location
	    CHECK(istatus == 0);

	    istatus = generic_patlv->DeleteVector(8191*2, 1); // load block 2 at Mod 6 location
	    CHECK(istatus == 0);

	    istatus = generic_patlv->DeleteVector(8191*3, 1); // load block 3 at Mod 5 location
	    CHECK(istatus == 0);

	    istatus = generic_patlv->DeleteVector(8191*4, 1);
	    CHECK(istatus == 0);

	    istatus = generic_patlv->DeleteVector(8191*5, 1);
	    CHECK(istatus == 0);

	    istatus = generic_patlv->DeleteVector(8191*6, 1);
	    CHECK(istatus == 0);

	    istatus = generic_patlv->DeleteVector(8191*7, 1);
	    CHECK(istatus == 0);

	    // run the pattern a verify if passes, this loads and executes the pattern.
	    resultM =  DIGITAL.TestPattern(StringS(patName.c_str()), true, TM_PASS);
	    Breakpoint("AfterBoundariesLoad2");

	    int32 modCount = getTotalCycleCountFunc(pins);
	    printf ("initialCount = %d, ModCount = %d \n", initialCount, modCount);
//	    CHECK (modCount == initialCount-106); TODO: uncomment when cycle count is working

	    unsigned int parNumVecs2 = patlv1->GetPatternSize();
	    printf ("PatternSize after delete = %d, src pattern size = %d\n", parNumVecs1, generic_patlv->GetPatternSize());

            bool verifyStatus = VerifyPattern(tipat, patlv1, digSlice);
            CHECK(verifyStatus == true);
            if (verifyStatus == false) status = false;


	    // put the original pattern back (revert the pattern object to the original upf file contents).
	    const char* upfPath = tipat->GetOrigEpfPathName();
	    CHECK(upfPath != NULL);
	    const char* unoPath = tipat->GetEvoPathName();
	    CHECK(unoPath != NULL);
	    const char* fileName = tipat->GetFileName();
	    CHECK(fileName != NULL);
	    EV_Cpgid cpgid = tipat->GetCpgid();
	    const char* pgname = cpgid.GetName();

	    istatus = tipat->RemapPattern(upfPath, unoPath, fileName, pgname, 0);
	    CHECK(istatus == 0);

	    // Run the pattern once before deleteing the vectors.
	    resultM =  DIGITAL.TestPattern(StringS(patName.c_str()), true, TM_PASS);
	    Breakpoint("AfterBoundariesLoad3");

	    unsigned int parNumVecs3 = patlv1->GetPatternSize();
	    printf ("PatternSize after Remap = %d, src pattern size = %d\n", parNumVecs1, generic_patlv->GetPatternSize());

            verifyStatus = VerifyPattern(tipat, patlv1, digSlice);
            CHECK(verifyStatus == true);
            if (verifyStatus == false) status = false;

	}
	ev_RunTime.Zap(TRUE);
    }
    UTL_COSMOS_HANDLE_EXCEPTIONS(NO_SITES, UTL_VOID);
    return status;
}

// ---------------------------------------------------------------------------

// This check is used to make sure loading on non modulo 8 boundaries is working correctly.
// The pattern initially contains 8 blocks of data where the first 7 are full blocks. The
// test will delete one vector out of each of the 7 full blocks to make there sizes be:
// which will cause the blocks to all be loaded at differnt mod locations.
TEST(PDPatternLoaderCheckModLoad)
{
    if ((!(hut_debug_code & ENABLE_PDPatternLoaderCheckModLoad))) {
	cout << endl << "Skipping TEST(PDPatternLoaderCheckModLoad)" << endl << endl;
	return;
    }
    cout << endl << "Start of TEST(PDPatternLoaderCheckModLoad)" << endl;

    bool status = DoPDPatternLoaderCheckMod("DIGSetup2", false);

    cout << "End of TEST(PDPatternLoaderCheckModLoad)" << endl << endl;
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
    XSEditOp     Operation;
    int          vecOffset;
    int          numVecs;
    const char*  vectorAliases;
    const char*   microInstr;
    const char*  wftRef;
    bool         expectPass;
    bool         Translate;
    int          incCount;
};

struct PatEditStruct {
    PatternLoadInfoStruct patData;
    unsigned              startCount;
    int                   numEdits;
    PatEditOperation      PatOperation[60];
};


PatEditStruct patModData[] = {
    { { "DIGPat128" ,true} , 4783469, 44,
      {//Operation,       offset, numVectors, Alias,                  Instr,          wftRef, Pass?, Translate, incCount  ,Comment
      { EditVector,       2,      1,          "1111111111XXXXXXXXXX", NULL,           NULL,   true,  true       },        // modify Aliases on 1 vector
      { EditVector,       6,      1,          "1000111000LLLLHHHLLL", NULL,           NULL,   false, true       },        // modify Aliases on 1 vector, make it fail
      { EditVector,       6,      1,          "0011000111LLHHLLLHHH", NULL,           NULL,   true,  true       },        // modify Aliases on 1 vector, pass again
      { EditVector,       8,      1,          NULL,                   NULL,           "T1",   true,  true       },        // modify WFTref on 1 vector
      { EditVector,       5,      1,          NULL,                   "rpt 10",       NULL,   true,  true,      9},       // modify micro-instruction  on 1 vector
      { EditInsertVec,    15,     11,         "0001110000LLLHHHLLLL", NULL,           "T2",   true,  true       },
      { EditDeleteVec,    15,     6,          NULL,                   NULL,           NULL,   true,  true       },
      { EditVector,       4,      1,          NULL,                   "rpt 100",      NULL,   true,  true,      96},  
      { EditInsertVec,    20,     41,         "1010011000XXHLLHHLLL", NULL,           "T2",   true,  true       },
      { EditVector,       22,     1,          NULL,                   "LoopA 100",    NULL,   true,  false      },        // modify WFTref on 1 vector
      { EditVector,       25,     1,          NULL,                   "EndLoopA",     NULL,   true,  true,      396},     // modify WFTref on 1 vector
      { EditVector,       28,     1,          NULL,                   "LoopB 50",     NULL,   true,  false      },        // modify WFTref on 1 vector
      { EditVector,       31,     1,          NULL,                   "EndLoopB",     NULL,   true,  true,      196},     // modify WFTref on 1 vector
      { EditVector,       26,     1,          NULL,                   "SetFlag(F1)",  NULL,   true,  true       },        // modify WFTref on 1 vector
      { EditVector,       28,     1,          NULL,                   "CLoopB 50",    NULL,   true,  false      },        // modify WFTref on 1 vector
      { EditVector,       31,     1,          NULL,                   "CEndLoopB F1", NULL,   true,  true       },        // modify WFTref on 1 vector
      { EditVector,       22,     1,          NULL,                   "Nop",          NULL,   true,  false      },        // modify WFTref on 1 vector
      { EditVector,       25,     1,          NULL,                   "Nop",          NULL,   true,  true,      -396},    // modify WFTref on 1 vector
      { EditVector,       23,     1,          NULL,                   "rpt 500000",   NULL,   true,  true,      499999},  
      { EditVector,       23,     1,          NULL,                   "Nop",          NULL,   true,  true,      -499999}, // modify WFTref on 1 vector
      { EditVector,       23,     1,          NULL,                   "rpt 100000",   NULL,   true,  true,      99999},  
      { EditVector,       23,     1,          NULL,                   "Nop",          NULL,   true,  true,      -99999},  // modify WFTref on 1 vector
      { EditDeleteVec,    4,      1,          NULL,                   NULL,           NULL,   true,  true,      -99},
      { EditInsertVec,    40,     100,        "0000000100LLLLLLLHLL", NULL,           "T2",   true,  true       },        // modify Aliases on 1 vector
      { EditVector,       10,     1,          NULL,                   "Nop",          NULL,   true,  true       },        // modify micro-instruction  on 1 vector
      { EditVector,       25,     1,          NULL,                   "Nop",          NULL,   true,  false      },        // modify WFTref on 1 vector
      { EditVector,       27,     1,          NULL,                   "Nop",          NULL,   true,  false      },        // modify WFTref on 1 vector
      { EditVector,       30,     1,          NULL,                   "Nop",          NULL,   true,  true,      -196},    // modify WFTref on 1 vector
      { EditDeleteLabels, 0,      1,          NULL,                   NULL,           NULL,   true,  true       },
      { EditInsertVec,    4,      1,          "1010011000XXHLLHHLLL", NULL,           "T2",   true,  true       },        // modify Aliases on 1 vector
      { EditVector,       5,      1,          NULL,                   "Nop",          NULL,   true,  true,      -9},      // modify WFTref on 1 vector
      { EditVector,       4,      1,          NULL,                   "rpt 100",      NULL,   true,  true,      99},  
      { EditVector,       100,    1,          NULL,                   "rpt 200000",   NULL,   true,  true,      199999},  
      { EditVector,       120,    1,          NULL,                   "rpt 1000",     NULL,   true,  true,      999},  
      { EditVector,       80,     1,          NULL,                   "rpt 3000",     NULL,   true,  true,      2999},  
      { EditVector,       2,      1,          "0000000000LLLLLLLLLL", NULL,           NULL,   true,  true       },        // modify Aliases on 1 vector
      { EditAddLabel,     0,      1,          "cpm0vlS",              NULL,           NULL,   true,  true       },
      { EditVector,       100,    1,          NULL,                   "Nop",          NULL,   true,  true,      -199999}, // modify micro-instruction  on 1 vector
      { EditVector,       80,     1,          NULL,                   "Nop",          NULL,   true,  true,      -2999},   // modify micro-instruction  on 1 vector
      { EditVector,       101,    1,          "0111101001LHHHXXHLLH", NULL,           NULL,   false, true       },        // modify Aliases on 1 vector
      { EditDeleteVec,    20,     141,        NULL,                   NULL,           NULL,   true,  true,      -999},
      { EditVector,       4,      1,          "0100110001XHLLHHLLLH", "RPT 4",        "T0",   true,  true,      -96},  
      { EditVector,       8,      1,          NULL,                   NULL,           "T0",   true,  true       },        // modify WFTref on 1 vector
      { EditDeleteVec,    15,     5,          NULL,                   NULL,           NULL,   true,  true       },
      },
    },
};


void validateCycleCount(const PinML& pins, int expectedCount)
{
    IMPORT_UT_CONTEXT();
    utl_IPinML ipins = UTL_GetInternalPinML(pins);
    ipins.SetFilter(GetPDDigitalFilter());
    const LTXC::Core::Resource myRsrcs(ipins.GetFilteredTesterBusResource());
    LTXC::Core::Register &reg(LTXC::Core::TesterBusIf().getThreadInfo().getHWContext().getRegister());
    LTXC::Core::SegmentRsrcIter segItr(myRsrcs);
    reg.setResource(*segItr);
    const int regAddr = LTXC::PHX_PD3x::SEG1::PD3::FCC_TSTCB;
//    int32 val = reg.read(regAddr);
//    CHECK_EQUAL(IsSim() ? val : expectedCount, val);
}



void TestPDPatternLoad(const char* testName, const char* testGroupName, const char* patSetupName, int numPatterns, PatEditStruct* patModData, bool pdOnly = false)

{
    IMPORT_UT_CONTEXT();

    cout << "====================================================================================="  << endl;
    cout <<  "Start of " << testName << " PatternLoad tests" << endl;
    cout << "====================================================================================="  << endl << endl;

    PinML pins("AllPins");
    bool ShowResults = (TestProg.GetDatalogFilter() == DATALOG_FILTER_ON) ? true : false;
    UnitTestSetupObjects setupObjects(testGroupName, "Mask1", "diag_levels", patSetupName);

    CHECK(setupObjects.Valid());
    {
        TMResultM resultsM;

	// connect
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
	
        DIGITAL.SetTimeout(0.1);
        TMResultM resultM;
        PinML logPins("OutPins");
        logPins *= pins;
        PatternSetup patSetup(patSetupName);
        CHECK(patSetup.Valid());
        unsigned int patCycles = 0, cycleCount = 0;
        int expectedFails = 0, error_code;
        bool has_fail = false;

        for (int patIndex = 0; patIndex < numPatterns; patIndex++) {
            std::string patName = patModData[patIndex].patData.PatName;
    	    const char* PatName = patName.c_str();
	    int expectedCount = patModData[patIndex].startCount;

	    EVO_TIPattern *tipat = (EVO_TIPattern*)TR_FindSymbol(PatName, EV_TI_PATTERN);
	    CHECK(tipat!= NULL);
	    PatternLV* generic_patlv = tipat->GetGenericPatternLVI(0);
	    CHECK(generic_patlv != NULL);
	    bool bstatus = false;

	    UTLDigitalSlice digSlice(0,1);
	    PD_PatternLV* pdPatLV = PD_PatternLV::GetPatternLV(PatName, digSlice);

	    for (int editIndex = 0; editIndex < patModData[patIndex].numEdits; editIndex++) {
		if (patModData[patIndex].PatOperation[editIndex].Operation != EditNone)
		    cout << "----------------------------------------------------------------------------"  << endl;
		switch (patModData[patIndex].PatOperation[editIndex].Operation) {
		case EditVector: 
		    {
			for (int offset = 0; offset < patModData[patIndex].PatOperation[editIndex].numVecs; offset++) {
			    if (patModData[patIndex].PatOperation[editIndex].vectorAliases  != NULL) {
				cout << "  Modify " << PatName << " vec = " << patModData[patIndex].PatOperation[editIndex].vecOffset + offset << ", Edit Aliases " << endl;
				bstatus = generic_patlv->SetVectorAliases(patModData[patIndex].PatOperation[editIndex].vecOffset+offset, std::string(patModData[patIndex].PatOperation[editIndex].vectorAliases));
				CHECK(bstatus==true);
			    }
			    if (patModData[patIndex].PatOperation[editIndex].microInstr  != NULL) {
				cout << "  Modify " << PatName << " vec = " << patModData[patIndex].PatOperation[editIndex].vecOffset + offset << ", Edit Micro = " << patModData[patIndex].PatOperation[editIndex].microInstr << endl;
				bstatus = generic_patlv->SetMicroInstruction(patModData[patIndex].PatOperation[editIndex].vecOffset+offset, std::string(patModData[patIndex].PatOperation[editIndex].microInstr));
				CHECK(bstatus==true);
				expectedCount += patModData[patIndex].PatOperation[editIndex].incCount;

			    }
			    if (patModData[patIndex].PatOperation[editIndex].wftRef  != NULL) {
				cout << "  Modify " << PatName << " vec = " << patModData[patIndex].PatOperation[editIndex].vecOffset + offset << ", Edit WFTRef = " << patModData[patIndex].PatOperation[editIndex].wftRef << endl;
				bstatus = generic_patlv->SetWFTRef(patModData[patIndex].PatOperation[editIndex].vecOffset+offset, std::string(patModData[patIndex].PatOperation[editIndex].wftRef));
				CHECK(bstatus==true);
			    }
			}
		    }
		    break;
		case EditInsertVec:
		    {
			cout << "  Modify " << PatName << " vec = " << patModData[patIndex].PatOperation[editIndex].vecOffset << ", InsertVector num vectors = " << patModData[patIndex].PatOperation[editIndex].numVecs << endl;
			bstatus = generic_patlv->InsertVector(patModData[patIndex].PatOperation[editIndex].vecOffset, patModData[patIndex].PatOperation[editIndex].numVecs);

			for (int offset = 0; offset < patModData[patIndex].PatOperation[editIndex].numVecs; offset++) {
			    if (patModData[patIndex].PatOperation[editIndex].vectorAliases  != NULL) {
				bstatus = generic_patlv->SetVectorAliases(patModData[patIndex].PatOperation[editIndex].vecOffset+offset, std::string(patModData[patIndex].PatOperation[editIndex].vectorAliases));
				CHECK(bstatus==true);
			    }

			    if (patModData[patIndex].PatOperation[editIndex].wftRef  != NULL) {
				bstatus = generic_patlv->SetWFTRef(patModData[patIndex].PatOperation[editIndex].vecOffset+offset, std::string(patModData[patIndex].PatOperation[editIndex].wftRef));
				CHECK(bstatus==true);
			    }

			}
			expectedCount += (patModData[patIndex].PatOperation[editIndex].numVecs);
		    }
		    break;
		case EditDeleteVec:
		    {
			cout << "  Modify " << PatName << " vec = " << patModData[patIndex].PatOperation[editIndex].vecOffset << ", DeleteVector num vectors = " << patModData[patIndex].PatOperation[editIndex].numVecs << endl;
			int istatus =  generic_patlv->DeleteVector(patModData[patIndex].PatOperation[editIndex].vecOffset, patModData[patIndex].PatOperation[editIndex].numVecs);
			CHECK(istatus==0);
			expectedCount -= (patModData[patIndex].PatOperation[editIndex].numVecs);
			expectedCount += patModData[patIndex].PatOperation[editIndex].incCount;
		    }
		    break;


		case EditDeleteLabels: 
		    {
			cout << "  Modify " << PatName << " Delete label at vec = " << patModData[patIndex].PatOperation[editIndex].vecOffset << endl;
			std::string label;
			bstatus = generic_patlv->SetLabel(patModData[patIndex].PatOperation[editIndex].vecOffset, label);
			CHECK(bstatus==true);
		    }
		    break;

		case EditAddLabel: 
		    {
			cout << "  Modify " << PatName << " Add label at vec = " << patModData[patIndex].PatOperation[editIndex].vecOffset << endl;
			std::string label(patModData[patIndex].PatOperation[editIndex].vectorAliases);
			bstatus = generic_patlv->SetLabel(patModData[patIndex].PatOperation[editIndex].vecOffset, label);
			CHECK(bstatus==true);
		    }
		    break;

		}
		if (patModData[patIndex].PatOperation[editIndex].Translate == false) continue;

		if (patModData[patIndex].PatOperation[editIndex].Operation != EditNone)
		    cout << "----------------------------------------------------------------------------"  << endl;


		if (patModData[patIndex].PatOperation[editIndex].Operation == EditNone)
		    cout << "  Test PatternName = " << PatName << endl;
		resultM = DIGITAL.TestPattern(StringS(PatName), true, (patModData[patIndex].PatOperation[editIndex].expectPass)?TM_PASS:TM_FAIL);
		validateCycleCount(pins, expectedCount);

		if (RunTime.BreakpointActive("AfterBurst"))
		    RunTime.Breakpoint("AfterBurst", StringS("Incremental Edit\n"));
		
		bool verifyStatus = VerifyPattern(tipat, pdPatLV, digSlice);
		CHECK(verifyStatus == true);
	    }
	}
    }
    DIGITAL.Disconnect(pins, DIGITAL_DCL_TO_DUT);
}


TEST(PDPatternIncEditTest)
{
    if ((!(hut_debug_code & ENABLE_PDPatternIncEditTest))) {
	cout << endl << "Skipping TEST(PDPatternIncEditTest)" << endl << endl;
	return;
    }
    cout << endl << "Start of TEST(PDPatternIncEditTest)" << endl;

    TestPDPatternLoad("PDPatternIncEditTest","Flow1_OnStart_0_0__0", "DIGSetup1", EV_DIM(patModData), patModData);
}

#endif


