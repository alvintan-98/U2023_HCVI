////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation  2014
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Jennifer Luo
// Module:      PDMTDPatternLoaderHUTLIB.cpp
//
// Description:
//  Hardware unit test for testing PD MTD pattern loader operation.
//
////////////////////////////////////////////////////////////////////////////////




#include "PHX_PD3x.h"
#include <TIPattern.hxx>

#ifndef RUNTIMEDATA_HXX
#include <RunTimeData.hxx>

#endif

#include "UTL_CosmosExceptions.h"

#include <unit_test/LtxUtso.h>

#include "PD_PatternLV.h"
#include "core/testerbus/manager/ThreadInfo.h"
#include "core/testerbus/manager/TesterBusIf.h"

#include "PD3xGlobals.h"

using namespace std;
using namespace LTXC;
using namespace LTXC::PHX_PD3x;
using namespace LTXC::PHX_PD3x::SEG1::PD3;
using namespace Cosmos;
// #define debugOuptput

utl_HWAttr &GetPDDigitalFilter();

const char *SetupNames[] = {
	"MTD2_PatSetupA"
};

const unsigned int MaxPatternPerSetup = 1;
struct PatternLoadInfoStruct {
    char PatName[256];
} PatternLoaderPatternInfo[MaxPatternPerSetup] = {

    { "MTD2_PatA" }
};

// *****************************************************************************

namespace {
    bool systemFail = false;
    unsigned int hut_debug_code = 0;
    const int32 ENABLE_PDPatternVerifyErrors       = 0x00000040;

}

// ---------------------------------------------------------------------------

void Breakpoint (const char* BPName)
{
    if (RunTime.BreakpointActive(BPName)) {
        StringS UserStr = "At Breakpoint: ";
        UserStr += BPName;
        RunTime.Breakpoint(BPName, UserStr);
    }
}


//----------------------------------------------------------------------------
bool IsDebug() {
	static bool debug = !!::getenv("DIGITAL_DEBUG");
	return debug;
}


void CheckPatternMemoryInfo(std::string patName, unsigned int slot,
			    std::vector<unsigned int > chansToDump, unsigned int segments)
{


    IMPORT_UT_CONTEXT();

    UTL::Pattern pat(patName.c_str());
    UTLPatternSupport patSupport(pat.GetIdentifier());
    int domainId = patSupport.GetDomainId(0);

    UTLDigitalSlice digSlice_d1(domainId,1);
    PD_PatternLV* patlv_d1 = PD_PatternLV::GetPatternLV(patName.c_str(), digSlice_d1);
    CHECK(patlv_d1 != NULL);
    if (patlv_d1 == NULL) return;

    unsigned int parStartAddr_d1 =   (patlv_d1->GetParallelPhysicalAddress()/64) * 8;
    unsigned int parNumVecs_d1 = patlv_d1->GetPatternSize();

    // Dump Segment 1 for Pattern
    std::string seg1DumpName(patName);
    seg1DumpName += "_Seg1.dump";
    FILE* fp = fopen(seg1DumpName.c_str(), "w");
    CHECK(fp != NULL);
    if (fp == NULL) return;

    std::cout << "Read pattern memory for " << patName << " slot " << slot << " segment 1" << std::endl;
    PD_PatternLV::DumpPatternMemory(fp, slot, 1, parStartAddr_d1, parNumVecs_d1, chansToDump);
    fclose(fp);

    // segment 2 is on domain index 2
    domainId = patSupport.GetDomainId(2);
    UTLDigitalSlice digSlice_d2(domainId,1);
    PD_PatternLV* patlv_d2 = PD_PatternLV::GetPatternLV(patName.c_str(), digSlice_d2);
    CHECK(patlv_d2 != NULL);
    if (patlv_d2 == NULL) return;
    unsigned int parStartAddr_d2 =   (patlv_d2->GetParallelPhysicalAddress()/64) * 8;
    unsigned int parNumVecs_d2 = patlv_d2->GetPatternSize();

    // Dump Segment 2 for Pattern
    std::string seg2DumpName(patName);
    seg2DumpName += "_Seg2.dump";
    fp = fopen(seg2DumpName.c_str(), "w");
    CHECK(fp != NULL);
    if (fp == NULL) return;

    std::cout << "Read pattern memory for " << patName << " slot " << slot << " segment 2" << std::endl;
    PD_PatternLV::DumpPatternMemory(fp, slot, 2, parStartAddr_d2, parNumVecs_d2, chansToDump);
    fclose(fp);
    
    // Segement 3 is on domain_index 1
    domainId = patSupport.GetDomainId(1);
    UTLDigitalSlice digSlice_d3(domainId,1);
    PD_PatternLV* patlv_d3 = PD_PatternLV::GetPatternLV(patName.c_str(), digSlice_d3);
    CHECK(patlv_d3 != NULL);
    if (patlv_d3 == NULL) return;
    unsigned int parStartAddr_d3 =   (patlv_d3->GetParallelPhysicalAddress()/64) * 8;
    unsigned int parNumVecs_d3 = patlv_d3->GetPatternSize();

    // Dump Segment 3 for Pattern
    std::string seg3DumpName(patName);
    seg3DumpName += "_Seg3.dump";

    fp = fopen(seg3DumpName.c_str(), "w");
    CHECK(fp != NULL);
    if (fp == NULL) return;

    std::cout << "Read pattern memory for " << patName << " slot " << slot << " segment 3" << std::endl;
    PD_PatternLV::DumpPatternMemory(fp, slot, 3, parStartAddr_d3, parNumVecs_d3, chansToDump);
    fclose(fp);

    // Segement 4 is on domain_index 1
    domainId = patSupport.GetDomainId(1);
    UTLDigitalSlice digSlice_d4(domainId,1);
    PD_PatternLV* patlv_d4 = PD_PatternLV::GetPatternLV(patName.c_str(), digSlice_d4);
    CHECK(patlv_d4 != NULL);
    if (patlv_d4 == NULL) return;
    unsigned int parStartAddr_d4 =   (patlv_d4->GetParallelPhysicalAddress()/64) * 8;
    unsigned int parNumVecs_d4 = patlv_d4->GetPatternSize();
    
    // Dump Segment 4 for Pattern
    std::string seg4DumpName(patName);
    seg4DumpName += "_Seg4.dump";
    fp = fopen(seg4DumpName.c_str(), "w");
    CHECK(fp != NULL);
    if (fp == NULL) return;

    std::cout << "Read pattern memory for " << patName << " slot " << slot << " segment 4" << std::endl;
    PD_PatternLV::DumpPatternMemory(fp, slot, 4, parStartAddr_d4, parNumVecs_d4, chansToDump);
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
    
    if (segments > 0) CHECK(system(parSeg1diffCmd.c_str()) == 0);
    if (segments > 1) CHECK(system(parSeg2diffCmd.c_str()) == 0);
    if (segments > 2) CHECK(system(parSeg3diffCmd.c_str()) == 0);
    if (segments > 3) CHECK(system(parSeg4diffCmd.c_str()) == 0);
}


void DumpPatternInfo(const DigitalPatternInfoStruct& patternInfo)
{

    cout << "    PatternInfo:" << endl;
    cout << "        BurstName = " << patternInfo.BurstName << endl;
    cout << "        PatternBurst = " << patternInfo.Burst.GetName() << endl;
    cout << "        PatternSetup = " << patternInfo.Setup.GetName() << endl;
    cout << "        CollectMode = " << patternInfo.Mode << endl;
    cout << "        Result = " << patternInfo.Result << endl;
    cout << "        NumRecords = " << patternInfo.NumRecords << endl;
    cout << "        Count = " << patternInfo.Count << endl;
    cout << "        PatternObject = " << patternInfo.PatternObject << endl;
    cout << "        VecOffset = " << patternInfo.VecOffset << endl;
    cout << "        SourceFile = " << patternInfo.SourceFile << endl;
    cout << "        SourceLine = " << patternInfo.SourceLine << endl;
    cout << "        ScanRegister = " << patternInfo.ScanRegister << endl;
    cout << "        ScanBit = " << patternInfo.ScanBit << endl;
    cout << "        DomainName = " << patternInfo.DomainName << endl;
    cout << "        DataRatio = " << patternInfo.DataRatio << endl;
    cout << "        MTDCount = " << patternInfo.MTDCount << endl;
    cout << "        MTDVecOffset = " << patternInfo.MTDVecOffset << endl;
    cout << "        MTDSourceLine = " << patternInfo.MTDSourceLine << endl;
}

void DumpPatternPinInfo(const DigitalPatternPinStruct& pinInfo)
{

    cout << "    PatternPinInfo:" << endl;
    int nPins = pinInfo.Pins.GetNumPins();
    cout << "      Pins =";
    for (int i = 0; i < nPins; i++)
        cout << " " << pinInfo.Pins[i].GetName();
    cout << endl;

    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
        cout << "      Site " << *siteItr << ":" << endl;
        int numRecs = pinInfo.NumRecords[*siteItr];
        cout << "        NumRecords = " << numRecs << endl;
        for (int rec = 0; rec < numRecs; rec++) {
            cout << "        Record " << rec << ":" << endl;
            cout << "          FailingPinsCount = " << pinInfo.FailingPinsCount[*siteItr][rec] << endl;
            cout << "          PinStatus =   ";
            for (int i = 0; i < nPins; i++)
                cout << pinInfo.PinStatus[*siteItr][rec][i];
            cout << endl;
            cout << "          DatalogChar = " << pinInfo.DatalogChar[*siteItr][rec] << endl;
        }
    }

    int numHdrs = pinInfo.HeaderPins.GetSize();
    for (int i = 0; i < numHdrs; i++) {
        PinML headerPins = pinInfo.HeaderPins[i];
        cout << "HeaderPins[" << i << "]:";
        nPins = headerPins.GetNumPins();
        for (int j = 0; j < nPins; j++)
            cout << " " << headerPins[j].GetName();
        cout << endl;
    }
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
    int32 val = 0; // reg.read(regAddr); //TODO: uncomment this line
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


TEST(PDMtdPatternLoaderTest)
{
    OpVar var("EnaPDMtdPatternLoaderTest");
    if ((var.Valid() && (var.GetContent().GetBoolValue() == false)) || (systemFail)) {
        cout << endl << endl << "Skipping TEST(PDMtdPatternLoaderTest)" << endl;
        return;
    }
    cout << endl << "Start of TEST(PDMtdPatternLoaderTest)" << endl;

    try {
        UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);

        // AllMtdPins : "AllPins_A+AllPins_C+AllPins_D"
        PinML pins("AllPins");
	std::set<int> slotList;
	std::map<int, std::vector<unsigned int> > segChanToDumpMap;

        DIGITAL.SetTimeout(2);

        // connect
        DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT);


	DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT);
	UnitTestSetupObjects setupObjects("PWTFlow_OnStart_0_2__0", "ACMask", "DCMask", "FuncLevels", "MTD2_PatSetupA");
	CHECK(setupObjects.Valid());
	if (setupObjects.Valid()) {


	    DIGITAL.SetTimeout(2);
	    TMResultM resultM;

	    resultM = TM_PASS; 
	    DIGITAL.TestPattern(StringS("MTD2_PatA"), true, TM_PASS);
	    CHECK_EQUAL (TM_PASS,resultM);
	    Breakpoint("AfterBurst");

	    UTL::Pattern pat2(PatternLoaderPatternInfo[0].PatName);
	    UTLPatternSupport patSupport(pat2.GetIdentifier());
	    int domainId = patSupport.GetDomainId(0);

	    // Clear the Pattern memory
	    UTLDigitalSlice digSlice(domainId,1);
	    PD_PatternLV* patlv = PD_PatternLV::GetPatternLV(PatternLoaderPatternInfo[0].PatName, digSlice);
	    CHECK(patlv != NULL);
	    if (patlv == NULL) return;

	    unsigned int parStartAddr =   (patlv->GetParallelPhysicalAddress()/64) * 8;
	    unsigned int parNumVecs = patlv->GetPatternSize();
	    
	    PD_PatternLV::ClearPatternMemory(pins, 0, parStartAddr+parNumVecs, slotList, segChanToDumpMap);


	    CHECK_EQUAL(pat2.Valid(), true);
	    bool bstatus = pat2.SetMicroInstructionForDomain(2, StringS("RPT 4"), StringS("D_50M"));
	    CHECK_EQUAL(bstatus, true);
	    bstatus = pat2.SetMicroInstructionForDomain(2, StringS("RPT 3"), StringS("D_50M"));
	    CHECK_EQUAL(bstatus, true);
	    Breakpoint("AfterModMTD2_PatAD_D_50M");
	    bstatus = pat2.SetMicroInstructionForDomain(5, StringS("RPT 10"), StringS("D_100M"));
	    CHECK_EQUAL(bstatus, true);
	    bstatus = pat2.SetMicroInstructionForDomain(5, StringS("RPT 15"), StringS("D_100M"));
	    CHECK_EQUAL(bstatus, true);
	    Breakpoint("AfterModMTD2_PatAD_D_100M");
	    bstatus = pat2.SetMicroInstructionForDomain(10, StringS("RPT 4"), StringS("D_200M"));
	    CHECK_EQUAL(bstatus, true);
	    bstatus = pat2.SetMicroInstructionForDomain(10, StringS("RPT 5"), StringS("D_200M"));
	    CHECK_EQUAL(bstatus, true);
	    Breakpoint("AfterModMTD2_PatAD_D_200M");
	    // run the pattern a verify if passes, this loads and executes the pattern.
	    resultM = TM_PASS; 
	    DIGITAL.TestPattern(StringS("MTD2_PatA"), true, TM_PASS);
	    CHECK_EQUAL (TM_PASS,resultM);
	    Breakpoint("AfterBurst");


	    std::streambuf *psbuf, *backup;
	    std::ofstream filestr;
	    
	    unsigned int slotIndex = 0;
	    // Dump pattern memory for each segments and each slot
	    for ( std::set<int>::iterator iter = slotList.begin(); iter != slotList.end(); ++iter, slotIndex++ ) {
            unsigned int slot = *iter;
            for ( unsigned int ii = 0; ii < MaxPatternPerSetup; ii++ ) {

                CheckPatternMemoryInfo(PatternLoaderPatternInfo[ii].PatName, slot, segChanToDumpMap[slot], 3);
		    
            }
	    }
	    
	    UTLDigitalSliceIter slice = patSupport.GetDigitalSliceIter();
        for (slice.Begin(); !slice.End(); ++slice) {
            for ( unsigned int ii = 0; ii < MaxPatternPerSetup; ii++ ) {

                EVO_TIPattern *tipat = (EVO_TIPattern*)TR_FindSymbol(PatternLoaderPatternInfo[ii].PatName, EV_TI_PATTERN);
                PD_PatternLV* patlv = PD_PatternLV::GetPatternLV(PatternLoaderPatternInfo[ii].PatName, *slice);
                bool verifyStatus = VerifyPattern(tipat, patlv, *slice);
                CHECK(verifyStatus == true);
            }
        }
	}
    }
    UTL_COSMOS_HANDLE_EXCEPTIONS(NO_SITES, UTL_VOID);

    cout << "End of TEST(PDMtdPatternLoaderTest)" << endl;
}

TEST(VERIFY){
    OpVar var("EnaVERIFY");
    if ((var.Valid() && (var.GetContent().GetBoolValue() == false)) || (systemFail)) {
        cout << endl << endl << "Skipping TEST(VERIFY)" << endl;
        return;
    }
    cout << "Start of TEST(Verify)" << endl << endl;
    
    try {
        UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);
        PinML pins("AllPins");
        // connect
        DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT);
        
        UnitTestSetupObjects setupObjects("PWTFlow_OnStart_0_2__0", "ACMask", "DCMask", "FuncLevels", "MTD1_PatSetupA");
        CHECK(setupObjects.Valid());
        if (setupObjects.Valid()) {
        
            DIGITAL.SetTimeout(2);
            std::string patName("MTD1_PatA");
            EVO_TIPattern *tipat = (EVO_TIPattern*)TR_FindSymbol(patName.c_str(), EV_TI_PATTERN);
            UTL::Pattern pat(patName.c_str());
            UTLPatternSupport patSupport(pat.GetIdentifier());
            
            UTLDigitalSliceIter slice = patSupport.GetDigitalSliceIter();
            for (slice.Begin(); !slice.End(); ++slice) {
                PD_PatternLV* patlv_d1 = PD_PatternLV::GetPatternLV(patName.c_str(), *slice);
                CHECK(patlv_d1 != NULL);
                if (patlv_d1 == NULL) return;
                
                bool bstatus = pat.SetMicroInstructionForDomain(0, StringS("RPT 10"), StringS("D_50M"));
                CHECK_EQUAL(bstatus, true);
                bstatus = pat.SetMicroInstructionForDomain(0, StringS("NOP"), StringS("D_50M"));
                CHECK_EQUAL(bstatus, true);
                
                DIGITAL.TestPattern(StringS("MTD1_PatA"), true, TM_PASS);
                
                bool verifyStatus = VerifyPattern(tipat, patlv_d1, *slice);
                CHECK(verifyStatus == true);
            }
        }
    }
    UTL_COSMOS_HANDLE_EXCEPTIONS(NO_SITES, UTL_VOID);

    try {
        UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);
        PinML pins("AllPins");
        // connect
        DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT);
        UnitTestSetupObjects setupObjects2("PWTFlow_OnStart_0_2__0", "ACMask", "DCMask", "FuncLevels", "MTD2_PatSetupA");
        CHECK(setupObjects2.Valid());
        if (setupObjects2.Valid()) {
            
            DIGITAL.SetTimeout(2);
            std::string patName = "MTD2_PatA";
            EVO_TIPattern *tipat2 = (EVO_TIPattern*)TR_FindSymbol(patName.c_str(), EV_TI_PATTERN);
            
            UTL::Pattern pat2(patName.c_str());
            UTLPatternSupport patSupport2(pat2.GetIdentifier());
            
            UTLDigitalSliceIter slice = patSupport2.GetDigitalSliceIter();
            for (slice.Begin(); !slice.End(); ++slice) {
                PD_PatternLV* patlv_d2 = PD_PatternLV::GetPatternLV(patName.c_str(), *slice);
                CHECK(patlv_d2 != NULL);
                if (patlv_d2 == NULL) return;
                
                bool bstatus2 = pat2.SetMicroInstructionForDomain(0, StringS("RPT 10"), StringS("D_50M"));
                CHECK_EQUAL(bstatus2, true);
                bstatus2 = pat2.SetMicroInstructionForDomain(0, StringS("NOP"), StringS("D_50M"));
                CHECK_EQUAL(bstatus2, true);
                
                DIGITAL.TestPattern(StringS("MTD2_PatA"), true, TM_PASS);
                
                bool verifyStatus2 = VerifyPattern(tipat2, patlv_d2, *slice);
                CHECK(verifyStatus2 == true);
            }
        }
    }
    UTL_COSMOS_HANDLE_EXCEPTIONS(NO_SITES, UTL_VOID);

    cout << "End of TEST(Verify)" << endl << endl;
}



struct DLMtdSliceRec {
    int count;
    int offset;
};

struct DLMtdRec {
    int numSlices;
    DLMtdSliceRec sliceData[5];
};

struct DLPinFailRec {
    int numFails;
    const char* failStr;
};

struct DLRec {
    int count;
    int vecOffset;
    const char* srcFile;
    int srcLine;
    int scanReg;
    int scanBit;
    DLMtdRec mtdRec;
    DLPinFailRec pinFails;
};



struct DLRec mtdDrDLExpect[] = {
    { 2, 1,   "MTD_DLogPatFail", 42, -1, -1, {3, {{2, 1},   {4, 3},   {7,6 }}},    {3,  "..................L.HL.................................."} },  // [0]
    { 2, 1,   "MTD_DLogPatFail", 42, -1, -1, {3, {{2, 1},   {4, 3},   {8,7 }}},    {4,  "..................L.HLL................................."} },  // [1]
    { 3, 2,   "MTD_DLogPatFail", 43, -1, -1, {3, {{3, 2},   {5, 4},    {9, 7 }}},  {2,  "...................L..L................................."} },  // [2]
    { 4, 2,   "MTD_DLogPatFail", 43, -1, -1, {3, {{4, 2},   {8, 7},   {15, 14 }}}, {2,  "......................LL................................"} },  // [3]
    { 8, 5,   "MTD_DLogPatFail", 48, -1, -1, {3, {{8, 5},   {15, 14},  {29,28}}},  {2,  "..........L...............................H............."} },  // [4]
    { 9, 6,  "MTD_DLogPatFail", 50, -1, -1, {3, {{9, 6},   {17, 16},   {33,32}}}, {1,  "...........L............................................"} },  // [5]
    { 13, 8, "MTD_DLogPatFail", 54, -1, -1, {3, {{13, 8},  {26, 25},  {51,50}}},  {3,  "..................LL.H.................................."} },  // [6]
    { 19, 12, "MTD_DLogPatFail", 60, -1, -1, {3, {{19, 12}, {37, 36},   {73, 72}}},{4,  "..........LHLL.........................................."} },  // [7]
    { 24, 17, "MTD_DLogPatFail", 66, -1, -1, {3, {{24, 17}, {47, 46},  {94, 93}}}, {2,  "......................LL................................"} },  // [8]

};

TEST(PDDatalogMTDTest)
{
    OpVar var("EnaPDMtdDatalogTest");
    if ((var.Valid() && (var.GetContent().GetBoolValue() == false)) || (systemFail)) {
        cout << endl << endl << "Skipping TEST(PDDatalogMTDTest)" << endl;
        return;
    }
    cout << endl << "Start of TEST(PDDatalogMTDTest)" << endl;

    bool savedEnhancedChars =  EV_CURTP -> GetEnableEnhancedChars();

    EV_CURTP -> SetEnableEnhancedChars(true);
    UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);
    PinML pins("D_MTD_AllPins_DL");
    std::set<int> slotList;
    std::map<int, std::vector<unsigned int> > segChanToDumpMap;
    
    DIGITAL.SetTimeout(2);
    
    UnitTestSetupObjects setupObjects("PWTFlow_OnStart_0_2__0", "ACMask", "DCMask", "FuncLevels", "MTD1_PatSetup_DL");
    CHECK(setupObjects.Valid());
    
    if (setupObjects.Valid()) {

        EnableLookbackFails();
        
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
        TMResultM results;
        const int maxFails = 30;
        const bool enableDlog = true;
        
        
        results = DIGITAL.TestPattern(StringS("MTD_Burst_DL"), DigitalBurstModes(DIGITAL_COLLECT_PIN_FAILS, maxFails), enableDlog);
        CHECK(results == TM_PASS);
        if (results != TM_PASS) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                cout << "Site " << *siteItr << " Pass/Fail status = " << ((results[*siteItr] == TM_PASS) ? "TM_PASS" : ((results[*siteItr] == TM_FAIL) ? "TM_FAIL" : ((results[*siteItr] == TM_TIMEOUT) ? "TM_TIMEOUT" : "TM_NOTEST")))
                     << ".  Expected = TM_PASS" << endl;
            }
        }
        
        if (RunTime.BreakpointActive("AfterBurstMTD_DL"))
            RunTime.Breakpoint("AfterBurstMTD_DL", StringS("After TestPattern(MTD_Burst_DL) pass datalog\n"));

        //            int32 cycleCount = instrMgr->getTotalCycleCount();
        
        // check that datalog results contain one pass record
        IntM numPatInfoRecs = DIGITAL.GetNumPatternInfoRecs();
        CHECK_EQUAL(numPatInfoRecs, 1);

        
        cout << "numPatInfoRecs: " << numPatInfoRecs << endl;                                     
        if (numPatInfoRecs != 1)
            cout << "numPatInfoRecs = " << numPatInfoRecs << ".  Expected = 1."
                 << endl;
        
        // check that datalog pattern results contain one pass record
        DigitalPatternInfoStruct patternInfo = DIGITAL.GetPatternInfo();

        if (IsDebug()) {
            cout << "Pattern Info datalog output" << endl;
            DumpPatternInfo(patternInfo);
            cout << "Pattern Info datalog output" << endl;
        }



        CHECK(patternInfo.Burst != UTL_VOID);
        CHECK(patternInfo.Setup != UTL_VOID);
        CHECK(patternInfo.BurstName == "MTD_Burst_DL");
        CHECK(patternInfo.Mode == DIGITAL_COLLECT_PIN_FAILS);

        int numSlices = patternInfo.DataRatio.GetSize();
        CHECK_EQUAL(3, numSlices);
        int numMTDRecs = patternInfo.MTDCount.GetSize();
        CHECK_EQUAL(1, numMTDRecs);
        numMTDRecs = patternInfo.MTDVecOffset.GetSize();
        CHECK_EQUAL(1, numMTDRecs);
        numMTDRecs = patternInfo.MTDSourceLine.GetSize();
        CHECK_EQUAL(1, numMTDRecs);
        

        for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
            CHECK(patternInfo.Result[*siteItr] == TM_PASS);
            CHECK(patternInfo.NumRecords[*siteItr] == 1);
            if (patternInfo.NumRecords[*siteItr] != 1) {
                cout << "patternInfo.NumRecords[" << *siteItr << "] = "
                     << patternInfo.NumRecords[*siteItr];
                cout << ".  Expected = 1." << endl;
            } else {
                
                cout << "cycle count (site " << (int) *siteItr << ") = "
                     << patternInfo.Count[*siteItr] << endl;
                
                CHECK(patternInfo.PatternObject[*siteItr][0] != UTL_VOID);
                CHECK_EQUAL(28, patternInfo.VecOffset[*siteItr][0]);
                CHECK_EQUAL(-1, patternInfo.ScanRegister[*siteItr][0]);
                CHECK_EQUAL(-1, patternInfo.ScanBit[*siteItr][0]);

                CHECK_EQUAL(35, patternInfo.MTDCount[0][*siteItr][0]);   
                CHECK_EQUAL(28, patternInfo.MTDVecOffset[0][*siteItr][0]);   
                CHECK_EQUAL(70, patternInfo.MTDCount[0][*siteItr][1]);   
                CHECK_EQUAL(69, patternInfo.MTDVecOffset[0][*siteItr][1]);    
                CHECK_EQUAL(140, patternInfo.MTDCount[0][*siteItr][2]);   
                CHECK_EQUAL(139, patternInfo.MTDVecOffset[0][*siteItr][2]);    
            }
        }
        
        // check that datalog pin results contain one pass record
        DigitalPatternPinStruct patternPinInfo = DIGITAL.GetPatternPinInfo();
        if (IsDebug()) {
            cout << "Pattern pinInfo datalog output" << endl;
            DumpPatternPinInfo(patternPinInfo);
            cout << "End Pattern pinInfo datalog output" << endl;
        }


        CHECK(patternPinInfo.Pins != UTL_VOID);
        for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
            CHECK(patternPinInfo.NumRecords[*siteItr] == 1);
            if (patternPinInfo.NumRecords[*siteItr] != 1) {
                cout << "patternPinInfo.NumRecords[" << *siteItr << "] = "
                     << patternPinInfo.NumRecords[*siteItr];
                cout << ".  Expected = 1." << endl;
            } else {
                CHECK(patternPinInfo.FailingPinsCount[*siteItr][0] == 0);
            }
        }
        if (RunTime.BreakpointActive("AfterBurstMTD_DL"))
            RunTime.Breakpoint("AfterBurstMTD_DL", StringS("After TestPattern(MTD_Burst_DL) pass datalog\n"));
        
        
        
        // test DR8 pattern with failing pins.
        results = DIGITAL.TestPattern(StringS("MTD_Burst_DLFail"), DigitalBurstModes(DIGITAL_COLLECT_PIN_FAILS, maxFails), enableDlog);
        CHECK(results == TM_FAIL);
        if (results != TM_FAIL) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                cout << "Site " << *siteItr << " Pass/Fail status = " << ((results[*siteItr] == TM_PASS) ? "TM_PASS" : ((results[*siteItr] == TM_FAIL) ? "TM_FAIL" : ((results[*siteItr] == TM_TIMEOUT) ? "TM_TIMEOUT" : "TM_NOTEST")))
                     << ".  Expected = TM_FAIL" << endl;
            }
        }
        

        if (RunTime.BreakpointActive("AfterBurstMTD_DL"))
            RunTime.Breakpoint("AfterBurstMTD_DL", StringS("After TestPattern(AfterBurstMTD_DL) fail datalog\n"));
        

        // check that datalog results contain two fail records
        numPatInfoRecs = DIGITAL.GetNumPatternInfoRecs();
        CHECK(numPatInfoRecs == 9);
        if (numPatInfoRecs != 9) cout << "numPatInfoRecs = " << numPatInfoRecs << ".  Expected = 9" << endl;
        
        // check that datalog pattern results contain two fail records
        patternInfo = DIGITAL.GetPatternInfo();
        //        CHECK(patternInfo.Burst != UTL_VOID);
        CHECK(patternInfo.Setup != UTL_VOID);
        CHECK(patternInfo.BurstName == "MTD_Burst_DLFail");
        CHECK(patternInfo.Mode == DIGITAL_COLLECT_PIN_FAILS);

        patternPinInfo = DIGITAL.GetPatternPinInfo();
        CHECK(patternPinInfo.Pins != UTL_VOID);
        
        for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
            CHECK(patternInfo.Result[*siteItr] == TM_FAIL);
            CHECK(patternInfo.NumRecords[*siteItr] == 9);
            if (patternInfo.NumRecords[*siteItr] != 9) {
                cout << "patternInfo.NumRecords[" << *siteItr << "] = " << patternInfo.NumRecords[*siteItr];
                cout << ".  Expected = 10." << endl;
            }
            else {

                cout << "Check PatternInfo records " << endl;
                for (int recIndex = 0; recIndex < 9; recIndex++) {
                    CHECK(patternInfo.PatternObject[*siteItr][recIndex] != UTL_VOID);

                    CHECK_EQUAL(mtdDrDLExpect[recIndex].count, patternInfo.Count[*siteItr][recIndex]);
                    CHECK_EQUAL(mtdDrDLExpect[recIndex].vecOffset, patternInfo.VecOffset[*siteItr][recIndex]);
                    std::string expectFile(mtdDrDLExpect[recIndex].srcFile);
                    const char* actualFile  = (const char*)patternInfo.SourceFile[*siteItr][recIndex];
                    CHECK_EQUAL(strcmp(expectFile.c_str(), actualFile), 0);
                    CHECK_EQUAL(mtdDrDLExpect[recIndex].srcLine, patternInfo.SourceLine[*siteItr][recIndex]);
                    CHECK_EQUAL(mtdDrDLExpect[recIndex].scanReg, patternInfo.ScanRegister[*siteItr][recIndex]);
                    CHECK_EQUAL(mtdDrDLExpect[recIndex].scanBit, patternInfo.ScanBit[*siteItr][recIndex]);
                    
                    CHECK_EQUAL(mtdDrDLExpect[recIndex].mtdRec.sliceData[0].count, patternInfo.MTDCount[recIndex][*siteItr][0]);   
                    CHECK_EQUAL(mtdDrDLExpect[recIndex].mtdRec.sliceData[1].count, patternInfo.MTDCount[recIndex][*siteItr][1]);   
                    CHECK_EQUAL(mtdDrDLExpect[recIndex].mtdRec.sliceData[2].count, patternInfo.MTDCount[recIndex][*siteItr][2]);   
                    CHECK_EQUAL(mtdDrDLExpect[recIndex].mtdRec.sliceData[0].offset, patternInfo.MTDVecOffset[recIndex][*siteItr][0]);    
                    CHECK_EQUAL(mtdDrDLExpect[recIndex].mtdRec.sliceData[1].offset, patternInfo.MTDVecOffset[recIndex][*siteItr][1]);
                    CHECK_EQUAL(mtdDrDLExpect[recIndex].mtdRec.sliceData[2].offset, patternInfo.MTDVecOffset[recIndex][*siteItr][2]);

                    CHECK_EQUAL(mtdDrDLExpect[recIndex].pinFails.numFails, patternPinInfo.FailingPinsCount[*siteItr][recIndex]);
                    std::string expectFails(mtdDrDLExpect[recIndex].pinFails.failStr);
                    std::string actualFails((const char*)patternPinInfo.DatalogChar[*siteItr][recIndex]);
                    CHECK_EQUAL(expectFails.c_str(), actualFails.c_str());
                }
            }
        }
    }
    ev_RunTime.Zap(TRUE);
    EV_CURTP -> SetEnableEnhancedChars(savedEnhancedChars);
    cout << "End of TEST(PDDatalogMTDTest)" << endl << endl;
}


struct labelModsData {
    int numDomains;
    const char* domainName[3];
    int jmpVecOffset[3];
    int labelVecOffset[3];
    int count[3];
    int vecOffset[3];
};


struct  labelModsData  mtdMods[] = {
    {3, {"D_50M", "D_100M", "D_200M"}, {-1, -1, -1}, {-1, -1, -1}, {35, 70 , 140 }, {28, 69, 139}},  // no jmp instructions
    {3, {"D_50M", "D_100M", "D_200M"}, {10, 18, 64}, {13, 24, 76}, {33, 65 , 129}, {28, 69, 139}},   // jmp from frame 17 to frame 20
    {3, {"D_50M", "D_100M", "D_200M"}, {10, 18, 64}, {18, 34, 96}, {28, 55, 109},  {28, 69, 139}},    // jmp from frame 17 to frame 25
    {3, {"D_50M", "D_100M", "D_200M"}, {10, 18, 64}, {28, 54, 136},{18, 35, 69},  {28, 69, 139}},   // jmp from frame 17 to frame 35
    {3, {"D_50M", "D_100M", "D_200M"}, {-1, -1, -1}, {-1, -1, -1}, {35, 70, 140}, {28, 69, 139}},  // remove the micro-instruction and label (should be last entry to put the pattern back)
};
int numMods = 5;

TEST(PDModLabelMTDTest)
{
    OpVar var("EnaPDModLabelMtdTest");
    if ((var.Valid() && (var.GetContent().GetBoolValue() == false)) || (systemFail)) {
        cout << endl << endl << "Skipping TEST(PDModLabelMTDTest)" << endl;
        return;
    }
    cout << endl << "Start of TEST(PDModLabelMTDTest)" << endl;

    bool savedEnhancedChars =  EV_CURTP -> GetEnableEnhancedChars();

    EV_CURTP -> SetEnableEnhancedChars(true);
    UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);
    PinML pins("D_MTD_AllPins_DL");
    std::set<int> slotList;
    std::map<int, std::vector<unsigned int> > segChanToDumpMap;
    
    DIGITAL.SetTimeout(2);
    
    UnitTestSetupObjects setupObjects("PWTFlow_OnStart_0_2__0", "ACMask", "DCMask", "FuncLevels", "MTD1_PatSetup_DL");
    CHECK(setupObjects.Valid());
    
    if (setupObjects.Valid()) {
        
        EnableLookbackFails();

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
        TMResultM results;
        const int maxFails = 30;
        const bool enableDlog = true;
        
        UTL::Pattern patObj("MTD_DLogPat");

        for (int modIndex = 0; modIndex < numMods; modIndex++) {
            
            // Modify micro-instruction and label location for all domains, first time a new label
            // is added, subsiquent calls the label is moved.
            for (int domainIndex = 0; domainIndex < mtdMods[modIndex].numDomains; domainIndex++) {
                int jmpLoc = mtdMods[modIndex].jmpVecOffset[domainIndex];
                int labelLoc = mtdMods[modIndex].labelVecOffset[domainIndex];
                if (jmpLoc != -1) {
                    int previousLoc = (modIndex >0) ? mtdMods[modIndex-1].jmpVecOffset[domainIndex] : -1;
                    //                    if (jmpLoc != previousLoc) 
                    {
                        bool status = patObj.SetMicroInstructionForDomain(jmpLoc, "JMP jmpLabel", mtdMods[modIndex].domainName[domainIndex]);
                        CHECK(status == true);
                    }
                }
                else if (modIndex > 0) {
                    int previousLoc = mtdMods[modIndex-1].jmpVecOffset[domainIndex];
                    // clear the micro-instruction
                    bool status = patObj.SetMicroInstructionForDomain(previousLoc, "NOP", mtdMods[modIndex].domainName[domainIndex]);
                    CHECK(status == true);
                }
                if (labelLoc != -1) {
                    // add / move the label
                    bool status = patObj.SetLabelForDomain(labelLoc, 0, "jmpLabel", mtdMods[modIndex].domainName[domainIndex]);
                    CHECK(status == true);
                }
                else if (modIndex > 0) {
                    int previousLoc = mtdMods[modIndex-1].labelVecOffset[domainIndex];
                    // remove the label
                    bool status = patObj.SetLabelForDomain(previousLoc, 0, UTL_VOID, mtdMods[modIndex].domainName[domainIndex]);
                    CHECK(status == true);
                }
            }
        
            results = DIGITAL.TestPattern(StringS("MTD_Burst_DL"), DigitalBurstModes(DIGITAL_COLLECT_PIN_FAILS, maxFails), enableDlog);
            CHECK(results == TM_PASS);
            if (results != TM_PASS) {
                for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                    cout << "Site " << *siteItr << " Pass/Fail status = " << ((results[*siteItr] == TM_PASS) ? "TM_PASS" : ((results[*siteItr] == TM_FAIL) ? "TM_FAIL" : ((results[*siteItr] == TM_TIMEOUT) ? "TM_TIMEOUT" : "TM_NOTEST")))
                         << ".  Expected = TM_PASS" << endl;
                }
            }
            
            if (RunTime.BreakpointActive("AfterBurstMTD_DL"))
                RunTime.Breakpoint("AfterBurstMTD_DL", StringS("After TestPattern(MTD_Burst_DL) pass datalog\n"));

            UnsignedM expectCycles = mtdMods[modIndex].count[0];
            UnsignedM counter = 0;
            DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, counter, expectCycles);
            CHECK_EQUAL(expectCycles, counter);

            
            // check that datalog results contain one pass record
            IntM numPatInfoRecs = DIGITAL.GetNumPatternInfoRecs();
            CHECK_EQUAL(numPatInfoRecs, 1);
            
            
            cout << "numPatInfoRecs: " << numPatInfoRecs << endl;                                     
            if (numPatInfoRecs != 1)
                cout << "numPatInfoRecs = " << numPatInfoRecs << ".  Expected = 1."
                     << endl;
            
            // check that datalog pattern results contain one pass record
            DigitalPatternInfoStruct patternInfo = DIGITAL.GetPatternInfo();
            CHECK(patternInfo.Burst != UTL_VOID);
            CHECK(patternInfo.Setup != UTL_VOID);
            CHECK(patternInfo.BurstName == "MTD_Burst_DL");
            CHECK(patternInfo.Mode == DIGITAL_COLLECT_PIN_FAILS);
            
            int numSlices = patternInfo.DataRatio.GetSize();
            CHECK_EQUAL(3, numSlices);
            int numMTDRecs = patternInfo.MTDCount.GetSize();
            CHECK_EQUAL(1, numMTDRecs);
            numMTDRecs = patternInfo.MTDVecOffset.GetSize();
            CHECK_EQUAL(1, numMTDRecs);
            numMTDRecs = patternInfo.MTDSourceLine.GetSize();
            CHECK_EQUAL(1, numMTDRecs);
            
            
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                CHECK(patternInfo.Result[*siteItr] == TM_PASS);
                CHECK(patternInfo.NumRecords[*siteItr] == 1);
                if (patternInfo.NumRecords[*siteItr] != 1) {
                    cout << "patternInfo.NumRecords[" << *siteItr << "] = "
                         << patternInfo.NumRecords[*siteItr];
                    cout << ".  Expected = 1." << endl;
                } else {
                    
                    cout << "cycle count (site " << (int) *siteItr << ") = "
                         << patternInfo.Count[*siteItr] << endl;
                    
                    CHECK(patternInfo.PatternObject[*siteItr][0] != UTL_VOID);
                    CHECK_EQUAL(28, patternInfo.VecOffset[*siteItr][0]);
                    CHECK_EQUAL(-1, patternInfo.ScanRegister[*siteItr][0]);
                    CHECK_EQUAL(-1, patternInfo.ScanBit[*siteItr][0]);
                    
                    for (int domainIndex = 0; domainIndex < mtdMods[modIndex].numDomains; domainIndex++) {
                        CHECK_EQUAL(mtdMods[modIndex].count[domainIndex], patternInfo.MTDCount[0][*siteItr][domainIndex]);   
                        CHECK_EQUAL(mtdMods[modIndex].vecOffset[domainIndex], patternInfo.MTDVecOffset[0][*siteItr][domainIndex]);   
                    }
                }


#if defined(debugOuptput)
                DigitalPatternPinStruct patternPinInfo = DIGITAL.GetPatternPinInfo();
                int numRecs = patternPinInfo.NumRecords[*siteItr];
                    for (int recIndex = 0; recIndex < numRecs; recIndex++) {
                        
                        cout << "Count[" << recIndex <<"] = " << patternInfo.Count[*siteItr][recIndex] << endl;
                        cout << "vecOffset[" << recIndex <<"] = " << patternInfo.VecOffset[*siteItr][recIndex] << endl;
                        
                        for (int domainIndex = 0; domainIndex < mtdMods[modIndex].numDomains; domainIndex++) {
                            cout << "mtdRec.count[" << recIndex <<"] = " << patternInfo.MTDCount[recIndex][*siteItr][domainIndex] << endl;   
                            cout << "mtdRec.offset[" << recIndex <<"] = " << patternInfo.MTDCount[recIndex][*siteItr][domainIndex] << endl;   
                            cout << "numFails[" << recIndex <<"] = "  << patternPinInfo.FailingPinsCount[*siteItr][recIndex] << endl;
                            cout << "failStr[" << recIndex <<"] = "  << (const char*)patternPinInfo.DatalogChar[*siteItr][recIndex] << endl;;
                        }
                    }
#endif

            }
        }
    }
    ev_RunTime.Zap(TRUE);
    EV_CURTP -> SetEnableEnhancedChars(savedEnhancedChars);
    cout << "End of TEST(PDModLabelMTDTest)" << endl << endl;
}


















