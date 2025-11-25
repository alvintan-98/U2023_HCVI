
////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation  2009-2014
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Module:      GXLoadSyncRefTestHUTLIB.cpp
//
// Description:
//      Hardware unit test for testing GX SyncRef load operations.
////////////////////////////////////////////////////////////////////////////////

#include <iostream>
#include <stdio.h>


#ifndef RUNTIMEDATA_HXX
#include <RunTimeData.hxx>
#endif
#include <TIPattern.hxx>
#include <dev/UTLDigitalSupport.h>
#include <unit_test/LtxUtso.h>


//


#include "vector"
#include "GX_PatternLV.h"
#include "core/testerbus/manager/TesterBusIf.h"

#include "GX1Globals.h"
//
#include "PHX_GX1.h"

using namespace LTXC;
using namespace LTXC::PHX_GX1::SEG1::STG;
using namespace Cosmos;

#define ENABLE_Redundant               (1)  // 0  Redundant global/generic driver tests (not type_driver)

#define ENABLE_EUT                     (1)
#define ENABLE_HUT                     (1)

#define CHECK_FALSE(x) CHECK(!(x))
#define CHECK_NOEQUAL(x,y) CHECK(!((x)==(y)))

enum
{
	DEBUG_DSP = 0x00000001,
	DEBUG_LOWSNR = 0x00000002,
	DEBUG_EVENTS = 0x00000004,
	DEBUG_SETUP = 0x00000008,
	TRACE_BREAKPOINTS = 0x00000010,
	DEBUG_ALL = 0xFFFFFFFF,
};

struct PatternModStruct {
    char MicroInst[256];
    int  VecOffset;
    bool ExpectedTrigs[4];
    char GoldFileExt[10];
    bool Execute;

};


PatternModStruct PatternTrigMods[] = {
    { "Rpt 12", 1, {true, false, false, true}, "RPT", true },              // no change
    { "", 2, {false, false, false, true}, "Mod1", true },                 // remove SyncRow1 trigger
    { "EVTRIG SyncRow2", 5, {false, true, false, true}, "Mod2", true },  // add SyncRow2 Trig at vec 5

    { "NOP", 16, { false, true, false, false }, "_Mod3", false},           // move the SyncRow4 trigger form vec 16 to vec 12
    { "EVTRIG SyncRow4", 12, {false, true, false, true}, "Mod3", true }, // complete the move.

    { "EVTRIG SyncRow3", 10, {false, true, true, true}, "Mod4", true },  // add SyncRow3 Trig at vec 10

    // put all the triggers pattern to the origial pattern
    { "EVTRIG SyncRow1", 2, {false, true, false, true}, "NC", false },   // put SyncRow1 trigger back on vec 2
    { "", 5, {false, true, false, true}, "NC", false },                   // remove SyncRow2 trig on vec 5
    { "", 12, {false, true, false, true}, "NC", false },                  // move SyncRow4 trig back to vec 16 
    { "EVTRIG SyncRow4", 16, {false, true, false, true}, "NC", false },
    { "", 10, {false, true, false, true}, "NC", false },                   // remove SyncRow3 trig on vec 10
    { "Rpt 10", 1, {true, false, false, true}, "NC", true },               // put rpt 12 back to rpt 10 on vec 1
    

};

const unsigned int NumPatMods = sizeof(PatternTrigMods) / sizeof(PatternModStruct);


inline std::string className(const std::string& prettyFunction)
{
    size_t colons = prettyFunction.find("::");
    if (colons == std::string::npos)
        return "::";
    size_t begin = prettyFunction.substr(0, colons).rfind(" ") + 5;
    size_t end = colons - begin;

    return prettyFunction.substr(begin, end);
}

#define __CLASS_NAME__ className(__PRETTY_FUNCTION__)
//#define __CLASS_NAME__  __PRETTY_FUNCTION__

#define cinfo  cout<<__FILE__ << ":" << __LINE__ << ": info: "
#define cnote  cout<<__FILE__ << ":" << __LINE__ << ": note: "
#define cwarn  cout<<__FILE__ << ":" << __LINE__ << ": warning: "
#define cerr   cout<<__FILE__ << ":" << __LINE__ << ": error: "

//----------------------------------------------------------------------------
class EntryExitMessage
{
public:
    EntryExitMessage(string fileName, uint32_t lineNo, string functionName)
    {
        mFileName = fileName;
        mLineNo = lineNo;
        mFunctionName = functionName;
        cout <<mFileName << ":" << mLineNo << ": info: begin " << mFunctionName << std::endl;
    }

    ~EntryExitMessage() {
        cout <<mFileName << ":" << mLineNo << ": info: end   " << mFunctionName << std::endl;
    }
private:
    string mFileName;
    uint32_t mLineNo;
    string mFunctionName;
};

#define PrintEntryExitMessage() EntryExitMessage entryExitMessage(__FILE__, __LINE__, __CLASS_NAME__)

//----------------------------------------------------------------------------
static uint32_t debug = 0;

bool IsDebug(uint32_t flags = DEBUG_DSP | DEBUG_LOWSNR) {
	return debug & flags;
}


//----------------------------------------------------------------------------
bool IsSim() {
    static bool isSim = LTXC::Core::TesterBusIf().isSimMode();
    return isSim;
}

//----------------------------------------------------------------------------
bool IsEUT()
{
    static bool eut(UTL::SYS.GetProgramFileName().Length() == 0);
    return eut;
}

//----------------------------------------------------------------------------
void DisplayEvents(const char *msg)
{
    if( IsDebug(DEBUG_EVENTS) ) {
        std::cinfo << "-- displayEvents " << msg << std::endl;
        LTXC::Core::TesterBusIf().displayEvents(std::cout); // PHX only
    }
}

//----------------------------------------------------------------------------
////////////////////////////////////////////////////////////////////////////////
void Breakpoint(const char* file, int line, const char* func, const char* label)
{
    char msg[512];
    char name[512];

    snprintf(name, 512, "%s", label);
    snprintf(msg, 512, "Breakpoint \"%s\" at %s:%i", label,  file, line);

	if (IsDebug(TRACE_BREAKPOINTS))
	{
		printf("%s\n",msg);
	}

    if (RunTime.BreakpointActive(name))
    {
        RunTime.Breakpoint(name, msg);
    }
}

#define BREAKPOINT(name)  Breakpoint(__FILE__,__LINE__,__PRETTY_FUNCTION__,(name))


void CheckPatternMemoryInfo(std::string patName, 
			    unsigned int slot, 
			    std::vector<unsigned int > chansToDump,
			    std::string modExt,
			    int domainId = 0)
{

    IMPORT_UT_CONTEXT();

    UTLDigitalSlice digSlice(domainId,1);
    GX_PatternLV* patlv = GX_PatternLV::GetPatternLV(patName.c_str(), digSlice);
    CHECK(patlv != NULL);
    unsigned int parStartAddr =   (patlv->GetParallelPhysicalAddress()/64) * 8;
    unsigned int parNumVecs = patlv->GetPatternSize();

    // Dump Segment 1 for Pattern
    std::string seg1DumpName(patName);
    seg1DumpName += "_Seg1.";
    seg1DumpName += modExt;
    seg1DumpName += ".dump";
    FILE *fp = fopen(seg1DumpName.c_str(), "w");
    CHECK(fp != NULL);
    if (fp == NULL) return;

    std::cout << "Read pattern memory for " << patName << " slot " << slot << " segment 1" << " ModExt = " << modExt  << std::endl;
    GX_PatternLV::DumpPatternMemory(fp, slot, 1, parStartAddr, parNumVecs, chansToDump);
    fclose(fp);

    // Dump Segment 2 for Pattern
    std::string seg2DumpName(patName);
    seg2DumpName += "_Seg2.";
    seg2DumpName += modExt;
    seg2DumpName += ".dump";

    fp = fopen(seg2DumpName.c_str(), "w");
    CHECK(fp != NULL);
    if (fp == NULL) return;

    std::cout << "Read pattern memory for " << patName << " slot " << slot << " segment 2" << " ModExt = " << modExt << std::endl;
    GX_PatternLV::DumpPatternMemory(fp, slot, 2, parStartAddr, parNumVecs, chansToDump);
    fclose(fp);

    // Dump Segment 3 for Pattern
    std::string seg3DumpName(patName);
    seg3DumpName += "_Seg3.";
    seg3DumpName += modExt;
    seg3DumpName += ".dump";

    fp = fopen(seg3DumpName.c_str(), "w");
    CHECK(fp != NULL);
    if (fp == NULL) return;

    std::cout << "Read pattern memory for " << patName << " slot " << slot << " segment 3" << " ModExt = " << modExt << std::endl;
    GX_PatternLV::DumpPatternMemory(fp, slot, 3, parStartAddr, parNumVecs, chansToDump);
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
    parSeg3diffCmd.clear();
    parSeg3diffCmd += "diff -q ";
    parSeg3diffCmd += seg3DumpName;
    parSeg3diffCmd += " ";
    parSeg3diffCmd += seg3DumpName;
    parSeg3diffCmd += ".gold";

    CHECK(system(parSeg1diffCmd.c_str()) == 0);
    CHECK(system(parSeg2diffCmd.c_str()) == 0);
    CHECK(system(parSeg3diffCmd.c_str()) == 0);
    

}

//----------------------------------------------------------------------------
// This must be the first test 
TEST (LoadBoardCheck)
{
    CHECK_ABORT_FAIL_UT(UT_ValidateLoadBoard(UT_LoadBoard(0, 0, 0, 0))); // no load board
}

//----------------------------------------------------------------------------
TEST(GXTestSyncInit)
{
    if (IsEUT()) {
	UnitTestSetupObjects setupObjects("PWTFlow");
	CHECK(setupObjects.Valid());
    }


    char* str = getenv("DIGITAL_DEBUG");
    
    if (str) {
	debug = strtol(str, &str, 16);
	if (debug == 0)
	    debug = DEBUG_ALL;
    }
    
    cinfo << "Debug =" << debug << endl;
}

//------------------------------------------------------------------------------
TEST(GXLoadSyncRefTest)
{
    PrintEntryExitMessage();

    DisplayEvents("Test entry");

    UnitTestSetupObjects setupObjects("TestGroupSyncPatToSysTrig", "MaskTiming", "MaskLevels", "Levels1", "PatternSetupPatToSysTrig", "SyncTablePatToSysTrig");
    CHECK(setupObjects.Valid());
    
    if (setupObjects.Valid()) {


	std::set<int> slotList;
	std::map<int, std::vector<unsigned int> > segChanToDumpMap;

	// Constants
	StringS const PatternName("PatternPatToSysTrig"); // Use Pattern instead of PatternBurst

	// Constants
	StringS const sync1("SyncRow1");
	StringS const sync2("SyncRow2");
	StringS const sync3("SyncRow3");
	StringS const sync4("SyncRow4");

	PinML const trigIn1("PinSysTrigIn1");
	PinML const trigIn2("PinSysTrigIn2");
	PinML const trigIn3("PinSysTrigIn3");
	PinML const trigIn4("PinSysTrigIn4");

	PinML const allTrigIn("PinGroupSysTrigIn");
	PinML const pins("PinGroupSyncSrc");
		
	BoolM1D simFBoolM1D(trigIn1.GetNumPins(), false);
	BoolM1D simTBoolM1D(trigIn1.GetNumPins(), true);

	
	// Connect src triggers
	DIGITAL.ConnectSyncRefs(PatternName);   

	// Connect dest triggers
        SYS.ConnectSyncRef(trigIn1, sync1);
        SYS.ConnectSyncRef(trigIn2, sync2);
        SYS.ConnectSyncRef(trigIn3, sync3);
        SYS.ConnectSyncRef(trigIn4, sync4);
	
	SYS.ClearTrigger(allTrigIn);

        CHECK_EQUAL(false, SYS.ReadTriggerState(trigIn1, simFBoolM1D));
        CHECK_EQUAL(false, SYS.ReadTriggerState(trigIn2, simFBoolM1D));
        CHECK_EQUAL(false, SYS.ReadTriggerState(trigIn3, simFBoolM1D));
        CHECK_EQUAL(false, SYS.ReadTriggerState(trigIn4, simFBoolM1D));
	
	// Connect
	DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT);
	
	// Execute pattern with sync1 to awg and sync2 to dig
	DIGITAL.SetTimeout(2.0);
	
	// Run the pattern before modifying it

	DisplayEvents("Before DIGITAL.TestPattern");
	BREAKPOINT("Before DIGITAL.TestPattern");
	CHECK_EQUAL(TM_PASS, DIGITAL.TestPattern(PatternName, false, TM_PASS));
	DisplayEvents("After DIGITAL.TestPattern");
	BREAKPOINT("After DIGITAL.TestPattern");

        CHECK_EQUAL(true, SYS.ReadTriggerState(trigIn1, simFBoolM1D));
        CHECK_EQUAL(false, SYS.ReadTriggerState(trigIn2, simFBoolM1D));
        CHECK_EQUAL(false, SYS.ReadTriggerState(trigIn3, simFBoolM1D));
        CHECK_EQUAL(true, SYS.ReadTriggerState(trigIn4, simFBoolM1D));

	Pattern TrigPat(PatternName);

        EVO_TIPattern *tipat = (EVO_TIPattern*)TR_FindSymbol(PatternName, EV_TI_PATTERN);
        CHECK(tipat!= NULL);
        PatternLV* generic_patlv = tipat->GetGenericPatternLVI(0);
        CHECK(generic_patlv != NULL);

	// Clear the Pattern memory
	UTLDigitalSlice digSlice(0,1);
	GX_PatternLV* patlv1 = GX_PatternLV::GetPatternLV((const char*)PatternName, digSlice);
	CHECK(patlv1 != NULL);
	unsigned int parStartAddr =   (patlv1->GetParallelPhysicalAddress()/64) * 8;
	unsigned int parNumVecs = patlv1->GetPatternSize();
	    
	// clear the pattern memory before loading the patterns
	cout << "Clearing memory from " << parStartAddr << " to " << parStartAddr+parNumVecs << endl;
	BREAKPOINT("BeforeClearPatMem");
	GX_PatternLV::ClearPatternMemory(pins, parStartAddr , parStartAddr+parNumVecs, slotList, segChanToDumpMap);
	BREAKPOINT("AfterClearPatMem");


	// make modifications to the pattern and verify the sync ref loads
	for (int mindex =0; mindex < NumPatMods; mindex++) {
	    bool modStatus = true;
	    printf ("Modifying micro-inst vec[%d] = %d, inst = <%s> \n", mindex, PatternTrigMods[mindex].VecOffset, PatternTrigMods[mindex].MicroInst);
	    modStatus = ((generic_patlv->SetMicroInst(PatternTrigMods[mindex].VecOffset, PatternTrigMods[mindex].MicroInst, true)) == 0);
	    CHECK_EQUAL(modStatus, true);
	  
	    if (PatternTrigMods[mindex].Execute == false) continue;
	    
	    SYS.ClearTrigger(allTrigIn);
	    
	    CHECK_EQUAL(false, SYS.ReadTriggerState(trigIn1, simFBoolM1D));
	    CHECK_EQUAL(false, SYS.ReadTriggerState(trigIn2, simFBoolM1D));
	    CHECK_EQUAL(false, SYS.ReadTriggerState(trigIn3, simFBoolM1D));
	    CHECK_EQUAL(false, SYS.ReadTriggerState(trigIn4, simFBoolM1D));

	    DisplayEvents("Before DIGITAL.TestPattern After Mod");
	    BREAKPOINT("Before DIGITAL.TestPattern After Mod");
	    CHECK_EQUAL(TM_PASS, DIGITAL.TestPattern(PatternName, false, TM_PASS));
	    DisplayEvents("After DIGITAL.TestPattern After Mod");
	    BREAKPOINT("After DIGITAL.TestPattern After Mod");

	    CHECK_EQUAL(PatternTrigMods[mindex].ExpectedTrigs[0], SYS.ReadTriggerState(trigIn1, (PatternTrigMods[mindex].ExpectedTrigs[0]) ? simTBoolM1D : simFBoolM1D));
	    CHECK_EQUAL(PatternTrigMods[mindex].ExpectedTrigs[1], SYS.ReadTriggerState(trigIn2, (PatternTrigMods[mindex].ExpectedTrigs[1]) ? simTBoolM1D : simFBoolM1D));
	    CHECK_EQUAL(PatternTrigMods[mindex].ExpectedTrigs[2], SYS.ReadTriggerState(trigIn3, (PatternTrigMods[mindex].ExpectedTrigs[2]) ? simTBoolM1D : simFBoolM1D));
	    CHECK_EQUAL(PatternTrigMods[mindex].ExpectedTrigs[3], SYS.ReadTriggerState(trigIn4, (PatternTrigMods[mindex].ExpectedTrigs[3]) ? simTBoolM1D : simFBoolM1D));

	    // Dump pattern memory for each segments and each slot and check contents
	    for ( std::set<int>::iterator iter = slotList.begin(); iter != slotList.end(); ++iter) {
		unsigned int slot = *iter;
		CheckPatternMemoryInfo((const char*)PatternName, slot, segChanToDumpMap[slot], PatternTrigMods[mindex].GoldFileExt);
	    }
	}
	
        // disconnect
        SYS.DisconnectSyncRef(trigIn1);
        SYS.DisconnectSyncRef(trigIn2);
        SYS.DisconnectSyncRef(trigIn3);
        SYS.DisconnectSyncRef(trigIn4);
	
	// Disconnect SyncRefs
	DIGITAL.DisconnectSyncRefs();
	
	DisplayEvents("Test exit");
    }
}



