////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX Corporation  2008
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:  Shirley Techasaratoole (rajanee)
// Module:  TestProgramTest.cpp
// Created: Friday January 25, 2008
//
// History: Date             Comments
//          ----------  ---  ------------------------------------------------
//          2008/01/25       Initial implementation, rajanee_UTL_118594
//
////////////////////////////////////////////////////////////////////////////////

// IMPORT -- STANDARD LIBRARIES ************************************************

// IMPORT -- ENVISION LIBRARIES ************************************************
#include <TIPattern.hxx>
#include <EVO_ExtIntf.hxx>

// IMPORT -- LOCAL LIBRARIES ***************************************************
// enVision header files must be included before Unison.h
#include <unit_test/LtxSutMacros.h>
#include <Unison.h>
#include <BaseObjSupport.h>

using namespace std;

// Standing issues as of Aug 21, 2008 Locknath
// 1) SetActiveExternalInterface has error during loading uno file.
// 2) Number of Datalog is not correct.


void PRINT_ (const char * message)
{
//    #define TP_OA_DEBUG 1    // Uncomment this line to enable TestProgram ObjectAccess debug info

    #ifdef TP_OA_DEBUG
        cout << message << endl;
    #endif
}

namespace UTL {
    int utl_GetNumLotInfoTrans();
    const char *utl_GetLotInfoTrans(int which, bool get_internal);
}

void SetFlowContextVars(bool state)
{
    EVO_Flow::DoingOnLoadFlow = (state) ? TRUE : FALSE;
}

// TESTINT IMPLEMENTATION ******************************************************
TEST(TestProgram)
{
    SetFlowContextVars(true);
    PRINT_( "Testing TestProgram::SetActiveAdapterboard() ..." );
    Adapterboard adapterBD ("OneToOne"); 
    TestProg.SetActiveAdapterboard(adapterBD);

    PRINT_( "Testing TestProgram::GetActiveAdapterboard() ...");
    Adapterboard adapterBD2 = TestProg.GetActiveAdapterboard();
    CHECK( adapterBD2.Valid() );
    CHECK_EQUAL( "OneToOne", adapterBD2.GetName().GetText() );

    PRINT_( "Testing TestProgram::SetActiveBinMap() ..." );
    BinMap binMap ("PWTDemo_BM");
    TestProg.SetActiveBinMap(binMap);

    PRINT_( "Testing TestProgram::GetActiveBinMap() ..." );
    BinMap binMap2 = TestProg.GetActiveBinMap();
    CHECK( binMap2.Valid() );
    CHECK_EQUAL( "PWTDemo_BM", binMap2.GetName().GetText() );

    PRINT_( "Testing TestProgram::SetActiveFlow() ..." );
    Flow activeFlow ("DiagFlow");
    TestProg.SetActiveFlow(activeFlow);

    PRINT_( "Testing TestProgram::GetActiveFlow() ..." );
    Flow activeFlow2 = TestProg.GetActiveFlow();
    CHECK( activeFlow2.Valid() );
    CHECK_EQUAL( "DiagFlow", activeFlow2.GetName().GetText() );

    PRINT_( "Testing TestProgram::SetActiveWaferMap() ..." );
    WaferMap activeWaferMap ("WaferMapDemo");
    TestProg.SetActiveWaferMap(activeWaferMap);

    PRINT_( "Testing TestProgram::GetActiveWaferMap() ..." );
    WaferMap activeWaferMap2 = TestProg.GetActiveWaferMap();
    CHECK( activeWaferMap2.Valid() );
    CHECK_EQUAL( "WaferMapDemo", activeWaferMap2.GetName().GetText() );

    {
    // create a csv file to use
    ofstream csvFile("limitdemo.csv", ios::trunc);
    csvFile << "LIMIT_FORMAT:" << endl
            << "TNUM, LLIM, HLIM, LGB, HGB, UNITS, DLOG_STR, SW_BIN," << endl
            << "20, -3, 8.5, 0.01, 0.02, uA, IccLeak, 4," << endl;
    csvFile.close();

    LimitTable curActiveLimitTable = TestProg.GetActiveLimitTable();
    CHECK_EQUAL("LimitTableDemo", curActiveLimitTable.GetName().GetText());
    CHECK_EQUAL(2, curActiveLimitTable.GetNumberOfLimits());

    PRINT_( "Testing TestProgram::SetActiveLimitTable() ..." );
    LimitTable activeLimitTable ("LimitTableDemo2");
    TestProg.SetActiveLimitTable(activeLimitTable);

    PRINT_( "Testing TestProgram::GetActiveLimitTable() ..." );
    LimitTable activeLimitTable2 = TestProg.GetActiveLimitTable();
    CHECK( activeLimitTable2.Valid() );
    CHECK_EQUAL( "LimitTableDemo2", activeLimitTable2.GetName().GetText() );

    // check if csv file is loaded
    CHECK_EQUAL(1, activeLimitTable2.GetNumberOfLimits());
    }

    PRINT_( "Testing TestProgram::SetActiveExternalInterface() ...TODO" );
    TestProg.SetActiveExternalInterface("OP_panel");

    PRINT_( "Testing TestProgram::GetActiveExternalInterface() ...TODO" );
    StringS activeExternalInterface = TestProg.GetActiveExternalInterface();
    CHECK( activeExternalInterface.Valid() );
    CHECK_EQUAL( "OP_panel", activeExternalInterface.GetText() );
    
    PRINT_( "Testing TestProgram::GetActiveEquipmentName()" );
    EVO_ExtIntf* extIntf = (EVO_ExtIntf*) TR_FindSymbol(activeExternalInterface);
    CHECK(extIntf);
    if(extIntf)
    {
        extIntf -> InsertRobot("Active Robot"); 
        StringS activeEquipmentName = TestProg.GetActiveEquipmentName();
        CHECK_EQUAL( "Active Robot", activeEquipmentName.GetText() );
    }

    PRINT_( "Testing TestProgram::GetNumberOfLoadedPatterns() ..." );
    EVO_TIPattern* tiPat = (EVO_TIPattern*) TR_FindSymbol( "UnitTestPattern" );
    if (tiPat != NULL)
    {
        PatternLV* patlv = tiPat->GetPatternLV();
        EV_CURTP -> SetPatternPid (1, patlv);
    
        int numPats = TestProg.GetNumberOfLoadedPatterns();
        CHECK_EQUAL( 1, numPats );

        PRINT_( "Testing TestProgram::GetLoadedPattern() ..." );
        Pattern loadedPat = TestProg.GetLoadedPattern(1);
        CHECK( loadedPat.Valid() );
        CHECK_EQUAL( "UnitTestPattern", loadedPat.GetName().GetText() );
    }

    PRINT_( "Testing TestProgram::GetNumberOfSpecs() ..." );
    int numSpecs = TestProg.GetNumberOfSpecs();
    CHECK_EQUAL( 1, numSpecs );

    PRINT_( "Testing TestProgram::GetSpec() ..." );
    Spec spec1 = TestProg.GetSpec(1);
    CHECK( spec1.Valid() );
    CHECK_EQUAL( "time_specs", spec1.GetName().GetText() );

    PRINT_( "Testing TestProgram::GetCurrentSerial() ..." );
    IntM currSerial = TestProg.GetCurrentSerial();
    CHECK( currSerial.Valid() );
    CHECK_EQUAL( "0, 0", currSerial.GetText() );

    PRINT_( "Testing TestProgram::GetFirstSerial() ..." );
    IntM firstSerial = TestProg.GetFirstSerial();
    CHECK( firstSerial.Valid() );
    CHECK_EQUAL( "1, 1", firstSerial.GetText() );

    PRINT_( "Testing TestProgram::GetFabIdentifier() ..." );
    EV_CURTP -> SetFabId("112");
    StringS fabId = TestProg.GetFabIdentifier();
    CHECK( fabId.Valid() );
    CHECK_EQUAL( "112", fabId.GetText() );

    PRINT_( "Testing TestProgram::GetNextFabIdentifier() ..." );
    EV_CURTP -> SetNextFabId("113");
    StringS nextFabId = TestProg.GetNextFabIdentifier();
    CHECK( nextFabId.Valid() );
    CHECK_EQUAL( "113", nextFabId.GetText() );

    PRINT_( "Testing TestProgram::GetDirectory() ..." );
    EV_CURTP -> SetDir("/path/to/some/file.una");
    StringS dir = TestProg.GetDirectory();
    CHECK( dir.Valid() );
    CHECK_EQUAL( "/path/to/some/", dir.GetText() );

    PRINT_( "Testing TestProgram::SetDevice() ..." );
    TestProg.SetDevice("myDevice");

    PRINT_( "Testing TestProgram::GetDevice() ..." );
    StringS device = TestProg.GetDevice();
    CHECK( device.Valid() );
    CHECK_EQUAL( "myDevice", device.GetText() );

    PRINT_( "Testing TestProgram::SetOperator() ..." );
    TestProg.SetOperator("myOperator");

    PRINT_( "Testing TestProgram::GetOperator() ..." );
    StringS op = TestProg.GetOperator();
    CHECK( op.Valid() );
    CHECK_EQUAL( "myOperator", op.GetText() );

    PRINT_( "Testing TestProgram::GetProgramLoadTime() ..." );
    EV_CURTP -> SetOpTime("Mon 12:01pm");
    StringS startTime = TestProg.GetProgramLoadTime();
    CHECK( startTime.Valid() );
    CHECK_EQUAL( "Mon 12:01pm", startTime.GetText() );

    PRINT_( "Testing TestProgram::GetUser() ..." );
    StringS user = TestProg.GetUser();
    CHECK( user.Valid() );
    //CHECK_EQUAL( "currentUser", user.GetText() );

    PRINT_( "Testing TestProgram::GetTestProgHeader() ..." );
    StringS header = TestProg.GetTestProgHeader();
    CHECK( header.Valid() );
    CHECK_EQUAL( "Test Program Object Access", header.GetText() );

    PRINT_( "Testing TestProgram::GetTestProgComment() ..." );
    StringS comment = TestProg.GetTestProgComment();
    CHECK( comment.Valid() );
    CHECK_EQUAL( "The intent of this program is to test the interfaces of TestProgram object access", comment.GetText() );

    PRINT_( "Testing TestProgram::GetLotDescription() ..." );
    EV_CURTP -> SetLotDesc("My Demo Lot");
    StringS lotDesc = TestProg.GetLotDescription();
    CHECK( lotDesc.Valid() );
    CHECK_EQUAL( "My Demo Lot", lotDesc.GetText() );
    CHECK_EQUAL( "My Demo Lot", TestProg.GetLotInfo("LotDesc"));
    TestProg.SetLotInfo("LotDesc","My Demo Lot2");
    lotDesc = TestProg.GetLotDescription();
    CHECK( lotDesc.Valid() );
    CHECK_EQUAL( "My Demo Lot2", lotDesc.GetText() );
    CHECK_EQUAL( "My Demo Lot2", TestProg.GetLotInfo("LotDesc"));

    PRINT_( "Testing TestProgram::SetLotIdentifier() ..." );
    TestProg.SetLotIdentifier("2008");

    PRINT_( "Testing TestProgram::GetLotIdentifier() ..." );
    StringS lotId = TestProg.GetLotIdentifier();
    CHECK( lotId.Valid() );
    CHECK_EQUAL( "2008", lotId.GetText() );

    PRINT_( "Testing TestProgram::GetNextLotIdentifier() ..." );
    EV_CURTP -> SetNextLotId("2009");
    StringS nextLotId = TestProg.GetNextLotIdentifier();
    CHECK( nextLotId.Valid() );
    CHECK_EQUAL( "2009", nextLotId.GetText() );

    PRINT_( "Testing TestProgram::SetSublotIdentifier() ..." );
    TestProg.SetSublotIdentifier("3008");

    PRINT_( "Testing TestProgram::GetSublotIdentifier() ..." );
    StringS sublotId = TestProg.GetSublotIdentifier();
    CHECK( sublotId.Valid() );
    CHECK_EQUAL( "3008", sublotId.GetText() );

    PRINT_( "Testing TestProgram::GetNextSublotIdentifier() ..." );
    EV_CURTP -> SetNextSublotId("3009");
    StringS nextSublotId = TestProg.GetNextSublotIdentifier();
    CHECK( nextSublotId.Valid() );
    CHECK_EQUAL( "3009", nextSublotId.GetText() );

    PRINT_( "Testing TestProgram::GetTotalFailCounts() ..." );
    IntM failCounts = TestProg.GetTotalFailCounts();
    CHECK( failCounts.Valid() );
    CHECK_EQUAL( "0, 0", failCounts.GetText() );

    PRINT_( "Testing TestProgram::GetTotalPassCounts() ..." );
    IntM passCounts = TestProg.GetTotalPassCounts();
    CHECK( passCounts.Valid() );
    CHECK_EQUAL( "0, 0", passCounts.GetText() );

    PRINT_( "Testing TestProgram::GetWaferIdentifier() ..." );
    EV_CURTP -> SetWaferId("51");
    StringS waferId = TestProg.GetWaferIdentifier();
    CHECK( waferId.Valid() );
    CHECK_EQUAL( "51", waferId.GetText() );

    PRINT_( "Testing TestProgram::GetNextWaferIdentifier() ..." );
    EV_CURTP -> SetNextWaferId("52");
    StringS nextWaferId = TestProg.GetNextWaferIdentifier();
    CHECK( nextWaferId.Valid() );
    CHECK_EQUAL( "52", nextWaferId.GetText() );

    PRINT_( "Testing TestProgram::GetWaferXCoord() ..." );
    int nsites;
    const SITE *sites = utl_Sites::GetActiveSites(nsites);
    for (int sn = 0; sn < nsites; sn++)
    {
       EV_CURTP -> SetWaferCoords(sn+5, sn+8, sites[sn]);
    }
    IntM xC = TestProg.GetWaferXCoord();
    CHECK( xC.Valid() );
    CHECK_EQUAL( "5, 6", xC.GetText() );

    PRINT_( "Testing TestProgram::GetWaferYCoord() ..." );
    IntM yC = TestProg.GetWaferYCoord();
    CHECK( yC.Valid() );
    CHECK_EQUAL( "8, 9", yC.GetText() );

    PRINT_( "Testing TestProgram::SetPHIdentifier() ..." );
    TestProg.SetPHIdentifier("4002");

    PRINT_( "Testing TestProgram::GetPHIdentifier() ..." );
    StringS phId = TestProg.GetPHIdentifier();
    CHECK( phId.Valid() );
    CHECK_EQUAL( "4002", phId.GetText() );

    PRINT_( "Testing TestProgram::GetNextPHIdentifier() ..." );
    EV_CURTP -> SetNextPHId("4003");
    StringS nextPHId = TestProg.GetNextPHIdentifier();
    CHECK( nextPHId.Valid() );
    CHECK_EQUAL( "4003", nextPHId.GetText() );

    PRINT_( "Testing TestProgram::GetNumberOfDatalog() ..." );
    IntS numDlog = TestProg.GetNumberOfDatalog();
    CHECK( numDlog.Valid() );
    CHECK( numDlog == 10 );

    PRINT_( "Testing TestProgram::SetDatalogFilter( const DatalogFilterS&) ..." );
    TestProg.SetDatalogFilter( DATALOG_FILTER_ON );

    PRINT_( "Testing TestProgram::GetDatalogFilter() ..." );
    DatalogFilterS dlogFilter = TestProg.GetDatalogFilter();
    CHECK( dlogFilter.Valid() );
    CHECK ( dlogFilter == DATALOG_FILTER_ON);

    PRINT_( "Testing TestProgram::SetDatalogFilter( const IntS&, const DatalogFilterS&) ..." );
    TestProg.SetDatalogFilter( 1, DATALOG_FILTER_ON );

    PRINT_( "Testing TestProgram::GetDatalogFilter( const IntS&) ..." );
    DatalogFilterS dlogFilter2 = TestProg.GetDatalogFilter(1);
    CHECK( dlogFilter2.Valid() );
    CHECK ( dlogFilter2 == DATALOG_FILTER_ON);

    PRINT_( "Testing TestProgram::GetLotInfo( const StringS &) ..." );
		// test that the internal names all point to valid expressions
    int num_tr = UTL::utl_GetNumLotInfoTrans();
    int ii = 0;
    CHECK(EVO_TestProgData::TestProgDataName != NULL);
    for (ii = 0; ii < num_tr; ii++) {
	const char *internal_name = UTL::utl_GetLotInfoTrans(ii, true);
        CHECK(internal_name != NULL);
	if ((internal_name != NULL) && (EVO_TestProgData::TestProgDataName != NULL)) {
	    char buff[8192];
	    sprintf(buff, "%s.%s", EVO_TestProgData::TestProgDataName, internal_name);
	    Expr *ee = BaseSymbol::ExprLookup(buff);
	    if (ee == NULL)
		cout << "Looking for " << buff << " : ";
	    CHECK(ee != NULL);
	}
    }
    PRINT_( "Testing TestProgram::SetLotInfo( const StringS &, const StringS &) ..." );
		// test that each of the standard fields can be modified
    for (ii = 0; ii < 4; ii++) {		// Not all can be modified as an arbitrary string
	const char *user_name = UTL::utl_GetLotInfoTrans(ii, false);
        CHECK(user_name != NULL);
	if (user_name != NULL) {
	    char buff2[128];
	    sprintf(buff2, "Str%d", ii);
	    TestProg.SetLotInfo(user_name, buff2);
	    StringS temp2 = TestProg.GetLotInfo(user_name);
	    CHECK(temp2 == buff2);
	}
    }
    PRINT_( "Testing TestProgram::SetLotInfo and TestProgram::GetLotInfo for LotStatus" );
	// The following are the translated strings in the service
    TestProg.SetLotInfo("LotStatus", "ReTest");
    StringS LStat2 = TestProg.GetLotInfo("LotStatus");
    CHECK(LStat2 == "Retest");
    TestProg.SetLotInfo("LotStatus", "UnKnownTest");
    LStat2 = TestProg.GetLotInfo("LotStatus");
    CHECK(LStat2 == "Unknown");
    TestProg.SetLotInfo("LotStatus", "NewTest");
    LStat2 = TestProg.GetLotInfo("LotStatus");
    CHECK(LStat2 == "New Test");
    static const char *LotTestStrs[] = { "Retest", "Unknown", "1Retest", "2Retest", " Unknown", "New Test" };
    for (ii = 0; ii < sizeof(LotTestStrs)/sizeof(LotTestStrs[0]); ii++) {
        TestProg.SetLotInfo("LotStatus", LotTestStrs[ii]);
        StringS LotStat = TestProg.GetLotInfo("LotStatus");
        CHECK(LotStat == LotTestStrs[ii]);
    }
    
		// test a new field can be added
    StringS temp = TestProg.GetLotInfo("NotInTestProgData");
    CHECK(temp.Length() == 0);
    TestProg.SetLotInfo("NotInTestProgData", "YesItIs");
    temp = TestProg.GetLotInfo("NotInTestProgData");
    CHECK(temp == "YesItIs");

    PRINT_( "Testing TestProgram::GetCurrentLocalTime() ..." );
    StringS LTime = TestProg.GetCurrentLocalTime();
    CHECK(LTime.Length() > 0);
    PRINT_( "Testing TestProgram::GetCurrentLocalTime() ..." );
    StringS GTime = TestProg.GetCurrentGMTime();
    CHECK(LTime.Length() > 0);
    cout << "Local: " << LTime << "   GMT: " << GTime << endl;

    CHECK(!EV_CURTP->GetBypassOnEndSite());
    TestProg.SetOnEndSiteMode(BYPASS_IF_CONTINUE_ON_FAIL);
    CHECK(EV_CURTP->GetBypassOnEndSite());
    TestProg.SetOnEndSiteMode(IGNORE_CONTINUE_ON_FAIL);
    CHECK(!EV_CURTP->GetBypassOnEndSite());

    SetFlowContextVars(false);

    CHECK_EQUAL(ILQA_EXECUTION, TestProg.GetProgramExecutionMode());
    EV_CURTP->SetQAMode(EVX_QA_OFF);
    CHECK_EQUAL(NORMAL_EXECUTION, TestProg.GetProgramExecutionMode());

    TestProg.SetWaferId("W12345");
    CHECK_EQUAL("W12345", EV_CURTP->GetWaferId());
    CHECK_EQUAL("W12345", EV_CURTP->GetNextWaferId());
}

TEST(TestProgramErrs)
{
    SetFlowContextVars(false);

    Adapterboard adapterBD ("OneToOne"); 
    TestProg.SetActiveAdapterboard(adapterBD);

    BinMap binMap ("PWTDemo_BM");
    TestProg.SetActiveBinMap(binMap);

    Flow activeFlow ("DiagFlow");
    TestProg.SetActiveFlow(activeFlow);

    WaferMap activeWaferMap ("WaferMapDemo");
    TestProg.SetActiveWaferMap(activeWaferMap);

    TestProg.SetActiveLimitTable(LimitTable());
    TestProg.SetActiveExternalInterface("Name");

    TestProg.SetOnEndSiteMode(BYPASS_IF_CONTINUE_ON_FAIL);
}

TEST(DefineUnitString)
{
    PRINT_("Testing TestProgram::DefineUnitString() ...");

    const char *unit1 = "myUnit";
    TestProg.DefineUnitString(unit1);
    UTL_UserDefinedUnit *unit = EV_CURTP->GetUserDefinedUnit(unit1);
    CHECK(unit);
    CHECK_EQUAL(1,             unit->getScale());
    CHECK_EQUAL(strlen(unit1), unit->getStrLen());

    const char *unit2  = "u1/_U";
    double      scale2 = 10;
    TestProg.DefineUnitString(unit2, scale2);
    unit = EV_CURTP->GetUserDefinedUnit(unit2);
    CHECK(unit);
    CHECK_EQUAL(scale2,        unit->getScale());
    CHECK_EQUAL(strlen(unit2), unit->getStrLen());

    // system defined units include complex units like dB/V generated by divider
    // and dBV by multiplier as well as simple units such as V, A, dB, ...
    // modifier like 'm' can only be the first char for system defined units
    // so mdB/V is considered as a system unit but not dB/mV
    const char *unit3  = "dB/mV";
    double      scale3 = 1000;
    TestProg.DefineUnitString(unit3, scale3);
    unit = EV_CURTP->GetUserDefinedUnit(unit3);
    CHECK(unit);
    CHECK_EQUAL(scale3,        unit->getScale());
    CHECK_EQUAL(strlen(unit3), unit->getStrLen());

    // access by index
    CHECK_EQUAL(3,     EV_CURTP->GetNumUserDefinedUnits());
    CHECK_EQUAL(unit1, EV_CURTP->GetUserDefinedUnit(0)->getUnitStr());
    CHECK_EQUAL(unit2, EV_CURTP->GetUserDefinedUnit(1)->getUnitStr());
    CHECK_EQUAL(unit3, EV_CURTP->GetUserDefinedUnit(2)->getUnitStr());

    // negative tests
    TestProg.DefineUnitString("myUnit2");
    TestProg.DefineUnitString("my.Unit");
    TestProg.DefineUnitString("dB/V");
    TestProg.DefineUnitString("mdB/V");
    TestProg.DefineUnitString("myUnit", 1e-2);
}

TEST(IsUnitStringDefined)
{
    PRINT_("Testing TestProgram::IsUnitStringDefined() ...");

    const char *unit1 = "test";
    TestProg.DefineUnitString(unit1);
    CHECK_EQUAL(true, TestProg.IsUnitStringDefined(unit1));

    const char *unit2 = "testtest";
    CHECK_EQUAL(false, TestProg.IsUnitStringDefined(unit2));

    TestProg.DefineUnitString(unit2);
    CHECK_EQUAL(true, TestProg.IsUnitStringDefined(unit2));
    CHECK_EQUAL(true, TestProg.IsUnitStringDefined(unit1));
}

TEST(DefineBaseUnitString)
{
    static std::map<std::string, double> utl_eng_scales = { { "a", 1e-18 }, { "f", 1e-15 },  { "p", 1e-12 },  { "n", 1e-9 },  { "u", 1e-6 },  { "m", 1e-3 },
                                                        { "k", 1e3 },  { "K", 1e3 },  { "M", 1e6 },  { "G", 1e9 },  { "T", 1e12 },  { "P", 1e15 }, { "E", 1e18 } };
    static std::map<std::string, double> test_units = { { "sec", 1.0 }, { "g", 1.0 }, { "boguse", 1.0 }, { "bogusd", 1e-6 }, { "bogusc", 1e6 }, { "bogusb", 1e-2 }, { "bogusa", 1e2 }, { "%VDD", 1e-2 } };

    int ref = EV_CURTP -> GetNumUserDefinedUnits();
    for (auto it1 = test_units.begin(); it1 != test_units.end(); ++it1) {
        TestProg.DefineBaseUnitString(it1 -> first.c_str(), it1 -> second);
        int added = EV_CURTP -> GetNumUserDefinedUnits() - ref;
        int expect = it1 -> first[0] != '%' ? 14 : 1;
        CHECK_EQUAL(added, expect);
        ref = EV_CURTP -> GetNumUserDefinedUnits();
    }

    for (auto it2 = test_units.begin(); it2 != test_units.end(); ++it2) {
        UTL_UserDefinedUnit *unit = EV_CURTP -> GetUserDefinedUnit(it2 -> first.c_str());
        CHECK(unit != NULL);
        if (unit != NULL) {
            CHECK_CLOSE(unit -> getScale(), it2 -> second, 1e-12);
            CHECK_EQUAL(unit -> getBaseIndex(), -1);    // The base index should be -1 for the base unit
        }
        ref = -2;
        if (it2 -> first[0] != '%') {
            for (auto it3 = utl_eng_scales.begin(); it3 != utl_eng_scales.end(); ++it3) {
                std::string str = it3 -> first + it2 -> first;
                unit = EV_CURTP -> GetUserDefinedUnit(str.c_str());
                CHECK(unit != NULL);
                if (unit != NULL) {
                    CHECK_CLOSE(unit -> getScale(), it2 -> second * it3 -> second, it3 -> second * 1e-12);
                    int base = unit -> getBaseIndex();
                    CHECK(base >= 0);
                    if (base >= 0) {
                        if (ref < 0)
                            ref = base;
                        else
                            CHECK_EQUAL(base, ref);  // All the scaled units of the base should have the index of their base unit in the array.
                    }
                }
            }
        }
    }
}

// ***************************************************************************** 

enum ExpectT {
    MC_D1,
    MC_D2,
    MC_D12,
    MAX_EXPECT
};

struct PerSets {
    int64 Expect[MAX_EXPECT];
    int NPers;
    long double Pers[8];
};

PerSets MTDPers[] = {
    { 0,		0,		0,		1,        { 100.0e-9L, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0 } },
    { 0,		0,		0,		3,        { 12.5e-9L, 20e-9L, 25.0e-9L, 0.0, 0.0, 0.0, 0.0, 0.0 } },
    { 273066666667LL,	0,		0,		1,        { 375.0e-12L, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0 } },
    { 0,		0,		0,		2,        { 937.5e-12L, 625e-12L, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0 } },
    { 273066666667LL,	0,		0,		5,        { 750.0e-12L, 1.875e-9L, 1.125e-9L, 1.5e-9L, 6.0e-9L, 0.0, 0.0, 0.0 } },
};

TEST(MTDMasterClockTests)
{
    int ii;
    UTL_MasterClockValues MC;				// Testing is done with a separate object because the one in EV_CURTP is going to get configured by the drivers
    MC.SetMasterClock(50e6, 49e6, 1.0/524288);			// DMDx configuration
    CHECK(MC.CalcMTDClockTicks(21.333518823421e-9) == 0);		// should always return 0 - no digital specification yet
    CHECK_CLOSE(MC.GetMasterClock(0), 50e6, 1e-6);
    CHECK_CLOSE(MC.GetRealPeriod(0, 21.333518823421e-9), 21.333518823421e-9, 1e-15);
    for (ii = 0; ii < sizeof(MTDPers)/sizeof(MTDPers[0]); ii++) {
	CHECK(MC.SolveMTDPeriods(MTDPers[ii].NPers, MTDPers[ii].Pers) == 0);		// should always return 0
	CHECK(MC.FindMostMTDPeriodsSolved(MTDPers[ii].NPers, MTDPers[ii].Pers) == 0);	// should always return 0
    }

    MC.SetPeriodResolution(30, 2048, 2048, 512, 250e-12);	// MC_D1 digital configuration, 9.xxxps resolution, 5ns minimum
    for (ii = 0; ii < sizeof(MTDPers)/sizeof(MTDPers[0]); ii++) {
        int64_t ticks1 = MC.SolveMTDPeriods(MTDPers[ii].NPers, MTDPers[ii].Pers);
	CHECK(ticks1 == MTDPers[ii].Expect[MC_D1]);
	int64_t ticks2 = MC.FindMostMTDPeriodsSolved(MTDPers[ii].NPers, MTDPers[ii].Pers);
	CHECK(ticks2 == MTDPers[ii].Expect[MC_D1]);
// fprintf(stdout, "Index %d: ticks1 = %Ld, ticks2 = %Ld\n", ii, ticks1, ticks2);
    }
}

PerSets Pers[] = {
    { 0,		0,		0,		1,        { 100.0e-9L, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0 } },
    { 0,		0,		0,		2,        { 100.0e-9L, 40e-9L, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0 } },
    { 40960000000LL,	10240000000LL,	10240000000LL,	3,        { 1.0L/30e6L, 1.0L/60e6L, 1.0L/120e6L, 0.0, 0.0, 0.0, 0.0, 0.0 } },	// 120MHz is not valid on MC_D2
    { 0,		0,		0,		4,        { 100.0e-9L, 40e-9L, 50e-9L, 12.5e-9L, 0.0, 0.0, 0.0, 0.0 } },
    { 0,		0,		0,		5,        { 100.0e-9L, 90e-9L, 75e-9L, 12.8e-9L, 24.3333e-9L, 0.0, 0.0, 0.0 } },
    { 6553600000LL,	6553600000LL,	6553600000LL,	2,        { 1.0L/38.4e6L, 1.0L/4.8e6L, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0 } },
    { 0,		0,		0,		8,        { 100.0e-9L, 40e-9L, 50e-9L, 63e-9L, 180e-9L, 30e-9L, 20e-9L, 115e-9L } }
};

TEST(MasterClockTests)
{
    int ii;
    UTL_MasterClockValues MC;				// Testing is done with a separate object because the one in EV_CURTP is going to get configured by the drivers
    MC.SetMasterClock(50e6, 50e6, 0.0);			// DMD configuration
    CHECK(MC.CalcClockTicks(10e-9) == 0);		// should always return 0
    CHECK_CLOSE(MC.GetMasterClock(0), 50e6, 1e-6);
    CHECK_CLOSE(MC.GetRealPeriod(0, 10e-9), 10e-9, 1e-15);
    for (ii = 0; ii < sizeof(Pers)/sizeof(Pers[0]); ii++) {
	CHECK(MC.SolvePeriods(Pers[ii].NPers, Pers[ii].Pers) == 0);	// should always return 0
	CHECK(MC.FindMostPeriodsSolved(Pers[ii].NPers, Pers[ii].Pers) == 0);	// should always return 0
    }

    MC.SetMasterClock(50e6, 49e6, 1.0/524288);		// X-Series and DMDx configuration
    CHECK(MC.CalcClockTicks(10e-9) == 0);		// should always return 0 - no digital specification yet
    CHECK_CLOSE(MC.GetMasterClock(0), 50e6, 1e-6);
    CHECK_CLOSE(MC.GetRealPeriod(0, 10e-9), 10e-9, 1e-15);
    for (ii = 0; ii < sizeof(Pers)/sizeof(Pers[0]); ii++) {
	CHECK(MC.SolvePeriods(Pers[ii].NPers, Pers[ii].Pers) == 0);	// should always return 0
	CHECK(MC.FindMostPeriodsSolved(Pers[ii].NPers, Pers[ii].Pers) == 0);	// should always return 0
    }

    MC.SetPeriodResolution(10, 1024, 1024, 256, 250e-12);	// MC_D1 digital configuration
    CHECK(MC.ActiveDigitalTypes == 1);
    CHECK(MC.HWTypeLU[0] == 10);
    CHECK_CLOSE(MC.GetMasterClock(0), 50e6, 1e-6);
    CHECK_CLOSE(MC.GetRealPeriod(0, 10e-9), 10e-9, 1e-15);

    for (ii = 0; ii < sizeof(Pers)/sizeof(Pers[0]); ii++) {
	int64 solution = MC.SolvePeriods(Pers[ii].NPers, Pers[ii].Pers);
	CHECK(solution == Pers[ii].Expect[MC_D1]);
	CHECK(solution == Pers[ii].Expect[MC_D1]);
	long double rfreq = MC.GetMasterClock(solution);
    	CHECK((rfreq <= 50e6) && (rfreq > 49e6));
	solution = MC.FindMostPeriodsSolved(Pers[ii].NPers, Pers[ii].Pers);
	CHECK(solution == Pers[ii].Expect[MC_D1]);
	for (int zz = 0; zz < Pers[ii].NPers; zz++)
	    CHECK_CLOSE(MC.GetRealPeriod(solution, Pers[ii].Pers[zz]), Pers[ii].Pers[zz], 20e-12);
    }

    MC.SetPeriodResolution(10, 1024, 262144, 512, 250e-12);	// MC_D2 digital configuration (use 10 over so there is only one)
    CHECK(MC.ActiveDigitalTypes == 1);
    CHECK(MC.HWTypeLU[0] == 10);
    CHECK_CLOSE(MC.GetMasterClock(0), 50e6, 1e-6);
    CHECK_CLOSE(MC.GetRealPeriod(0, 10e-9), 10e-9, 1e-15);

    for (ii = 0; ii < sizeof(Pers)/sizeof(Pers[0]); ii++) {
	int64 solution = MC.SolvePeriods(Pers[ii].NPers, Pers[ii].Pers);
	CHECK(solution == Pers[ii].Expect[MC_D2]);
	CHECK(solution == Pers[ii].Expect[MC_D2]);
	long double rfreq = MC.GetMasterClock(solution);
    	CHECK((rfreq <= 50e6) && (rfreq > 49e6));
	solution = MC.FindMostPeriodsSolved(Pers[ii].NPers, Pers[ii].Pers);
	CHECK(solution == Pers[ii].Expect[MC_D2]);
	for (int zz = 0; zz < Pers[ii].NPers; zz++)
	    CHECK_CLOSE(MC.GetRealPeriod(solution, Pers[ii].Pers[zz]), Pers[ii].Pers[zz], 20e-12);
    }

    MC.SetPeriodResolution(10, 1024, 1024, 256, 250e-12);	// MC_D1 digital configuration
    MC.SetPeriodResolution(12, 1024, 262144, 512, 250e-12);	// MC_D2 digital configuration
    CHECK(MC.ActiveDigitalTypes == 3);
    CHECK(MC.HWTypeLU[0] == 10);
    CHECK(MC.HWTypeLU[1] == 12);
    CHECK_CLOSE(MC.GetMasterClock(0), 50e6, 1e-6);
    CHECK_CLOSE(MC.GetRealPeriod(0, 10e-9), 10e-9, 1e-15);

    for (ii = 0; ii < sizeof(Pers)/sizeof(Pers[0]); ii++) {
	int64 solution = MC.SolvePeriods(Pers[ii].NPers, Pers[ii].Pers);
	CHECK(solution == Pers[ii].Expect[MC_D12]);
	long double rfreq = MC.GetMasterClock(solution);
    	CHECK((rfreq <= 50e6) && (rfreq > 49e6));
	solution = MC.FindMostPeriodsSolved(Pers[ii].NPers, Pers[ii].Pers);
	CHECK(solution == Pers[ii].Expect[MC_D12]);
	for (int zz = 0; zz < Pers[ii].NPers; zz++) {
	    if (Pers[ii].Pers[zz] >= MC.MinimumPeriod)
	        CHECK_CLOSE(MC.GetRealPeriod(solution, Pers[ii].Pers[zz]), Pers[ii].Pers[zz], 20e-12);
	}
    }

    MC.SetActiveDigitalTypes(0);
    for (ii = 0; ii < sizeof(Pers)/sizeof(Pers[0]); ii++) {
	CHECK(MC.SolvePeriods(Pers[ii].NPers, Pers[ii].Pers) == 0);		// should always return 0
	CHECK(MC.FindMostPeriodsSolved(Pers[ii].NPers, Pers[ii].Pers) == 0);	// should always return 0
    }

    MC.SetActiveDigitalTypes(2);				// should select MC_D2 configuration
    for (ii = 0; ii < sizeof(Pers)/sizeof(Pers[0]); ii++) {
	int64 solution = MC.SolvePeriods(Pers[ii].NPers, Pers[ii].Pers);
	CHECK(solution == Pers[ii].Expect[MC_D2]);
	long double rfreq = MC.GetMasterClock(solution);
    	CHECK((rfreq <= 50e6) && (rfreq > 49e6));
	solution = MC.FindMostPeriodsSolved(Pers[ii].NPers, Pers[ii].Pers);
	CHECK(solution == Pers[ii].Expect[MC_D2]);
	for (int zz = 0; zz < Pers[ii].NPers; zz++)
	    CHECK_CLOSE(MC.GetRealPeriod(solution, Pers[ii].Pers[zz]), Pers[ii].Pers[zz], 20e-12);
    }

    MC.SetActiveDigitalTypes(1);				// should select MC_D1 configuration
    for (ii = 0; ii < sizeof(Pers)/sizeof(Pers[0]); ii++) {
	int64 solution = MC.SolvePeriods(Pers[ii].NPers, Pers[ii].Pers);
	CHECK(solution == Pers[ii].Expect[MC_D1]);
	long double rfreq = MC.GetMasterClock(solution);
    	CHECK((rfreq <= 50e6) && (rfreq > 49e6));
	solution = MC.FindMostPeriodsSolved(Pers[ii].NPers, Pers[ii].Pers);
	CHECK(solution == Pers[ii].Expect[MC_D1]);
	for (int zz = 0; zz < Pers[ii].NPers; zz++)
	    CHECK_CLOSE(MC.GetRealPeriod(solution, Pers[ii].Pers[zz]), Pers[ii].Pers[zz], 20e-12);
    }
}

PerSets Pers2[] = {
    { 0,		0,		0,		1,        { 7.5e-9L/8.0L, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0 } },
    { 76458666667LL,	0,		0,		1,        { 7.91370664437944e-9L/8.0L, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0 } },
    { 0,		0,		0,		2,        { 15.0e-9L/8.0L, 10.0e-9L/8.0L, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0 } },
    { 43690666667LL,	0,		0,		3,        { 10.01669449081803e-9L/8.0L,  12.28610183639399e-9L/8.0L,  7.825542570951586e-9L/8.0L, 0.0, 0.0, 0.0, 0.0, 0.0 } },
};

TEST(MasterClockTests2)
{
    int ii;
    UTL_MasterClockValues MC;					// Testing is done with a separate object because the one in EV_CURTP is going to get configured by the drivers
    MC.SetMasterClock(50e6, 49e6, 1.0/524288);			// DMDx configuration
    MC.SetPeriodResolution(14, 512, 512, 192, 250e-11);	// Tornado digital configuration

    for (ii = 0; ii < sizeof(Pers2)/sizeof(Pers2[0]); ii++) {
	int64 solution = MC.SolvePeriods(Pers2[ii].NPers, Pers2[ii].Pers);
	CHECK(solution == Pers2[ii].Expect[MC_D1]);
	long double rfreq = MC.GetMasterClock(solution);
 // fprintf(stdout, "solution = %20Ld, rfreq = %20.8LfMHz\n", solution, rfreq);

    	CHECK((rfreq <= 50e6) && (rfreq > 49e6));
	solution = MC.FindMostPeriodsSolved(Pers2[ii].NPers, Pers2[ii].Pers);
	CHECK(solution == Pers2[ii].Expect[MC_D1]);
//  fprintf(stdout, "solution = %20Ld, rfreq = %20.8LfMHz\n", solution, rfreq);
	for (int zz = 0; zz < Pers2[ii].NPers; zz++) {
	    if (Pers2[ii].Pers[zz] >= MC.MinimumPeriod)
	        CHECK_CLOSE(MC.GetRealPeriod(solution, Pers2[ii].Pers[zz]), Pers2[ii].Pers[zz], 20e-12);
	}
    }

    MC.SetPeriodResolution(16, 2048, 2048, 512, 200e-12);	// Stinger digital configuration
 //   MC.SetPeriodResolution(12, 1024, 262144, 512, 250e-12);	// DPIN digital configuration
    bool is_failing = false;
    for (ii = 0; ii < sizeof(Pers2)/sizeof(Pers2[0]); ii++) {
	int64 solution = MC.SolvePeriods(Pers2[ii].NPers, Pers2[ii].Pers);
	CHECK(solution == Pers2[ii].Expect[MC_D1]);
	long double rfreq = MC.GetMasterClock(solution);
// fprintf(stdout, "solution = %20Ld, rfreq = %20.8LfMHz\n", solution, rfreq);

    	CHECK((rfreq <= 50e6) && (rfreq > 49e6));
	solution = MC.FindMostPeriodsSolved(Pers2[ii].NPers, Pers2[ii].Pers);
// fprintf(stdout, "solution = %20Ld, rfreq = %20.8LfMHz\n", solution, rfreq);
	CHECK(solution == Pers2[ii].Expect[MC_D1]);
	for (int zz = 0; zz < Pers2[ii].NPers; zz++) {
	    if (Pers2[ii].Pers[zz] >= MC.MinimumPeriod) {
	        CHECK_CLOSE(MC.GetRealPeriod(solution, Pers2[ii].Pers[zz]), Pers2[ii].Pers[zz], 20e-12);
                long double err = MC.GetRealPeriod(solution, Pers2[ii].Pers[zz]) - Pers2[ii].Pers[zz];
                if ((err < -20e-12) || (err > 20e-12))
                    is_failing = true;                
            }
	}
    }
    if (is_failing == false) {
			// Run it through the ranges to make sure we don't get any saturated variables
        long double gcd = 5e-9 * 1.11111111111111111111111111;		// Some near irrational number
        while(gcd < 10000.0) {
            long double arr1[3];
            arr1[0] = gcd;
            arr1[1] = gcd * 2.0;
            arr1[2] = gcd * 4.0;
            int64 solution = MC.SolvePeriods(sizeof(arr1)/sizeof(arr1[0]), arr1);
            CHECK(solution >= 0LL);
            CHECK(solution < 262144000000LL);
            MC.SetActiveMasterClock(double(solution));
            long double ratio = MC.GetActiveClockFrequencyRatio();
            CHECK(ratio < 1.0000000001);
            CHECK(ratio >= 0.98);
            for (int zz = 0; zz < sizeof(arr1)/sizeof(arr1[0]); zz++)
                CHECK_CLOSE(MC.GetRealPeriod(solution, arr1[zz]), arr1[zz], 20e-12);
            gcd *= 2.0;
        }
    }
}

TEST(GetTransientDetectEnable)
{
    PRINT_( "Testing TestProgram::GetVoltageTransientDetectEnable() ..." );
    EV_CURTP -> SetTransientDetect("VoltageEnable", true);
    CHECK_EQUAL(true, TestProg.GetVoltageTransientDetectEnable());
    EV_CURTP -> SetTransientDetect("VoltageEnable", false);
    CHECK_EQUAL(false, TestProg.GetVoltageTransientDetectEnable());

    PRINT_( "Testing TestProgram::GetCurrentTransientDetectEnable() ..." );
    EV_CURTP -> SetTransientDetect("CurrentEnable", true);
    CHECK_EQUAL(true, TestProg.GetCurrentTransientDetectEnable());
    EV_CURTP -> SetTransientDetect("CurrentEnable", false);
    CHECK_EQUAL(false, TestProg.GetCurrentTransientDetectEnable());
}

TEST(PartTextMultisite)
{
    StringM pt;
    pt[SITE_1] = "Site 1";
    pt[SITE_2] = "Site 2";
    TestProg.SetPartText(pt);
    CHECK_EQUAL(pt,TestProg.GetPartText());
}

TEST(ReleasePackages)
{
    StringS1D packages = TestProg.GetReleasePackages();
    CHECK_EQUAL(4, packages.GetSize());
    CHECK_EQUAL("LTXC:unison-U1709-core-1.0-1.el7.x86_64", packages[0]);
    CHECK_EQUAL("LTXC:unison-U1709-diagnostics_base-1.0-1.el7.x86_64", packages[1]);
    CHECK_EQUAL("LTXC:unison-U1709-plugin-clipon_1.0-1.0-1.el7.x86_64", packages[2]);
    CHECK_EQUAL("LTXC:unison-U1709-plugin-diagnostics_1.0-1.0-1.el7.x86_64", packages[3]);
}

TEST(ProgramLoadErrors)
{
    // setup
    SetFlowContextVars(true);
    Adapterboard adapterBD ("OneToOne"); 
    TestProg.SetActiveAdapterboard(adapterBD);
    BinMap binMap ("PWTDemo_BM");
    TestProg.SetActiveBinMap(binMap);
    Flow activeFlow ("DiagFlow");
    TestProg.SetActiveFlow(activeFlow);

    EV_CURTP->SetStatusBits(EVG_StatusFlags::EVG_ProgramLoaded);
    CHECK(EV_CURTP->TestStatusFlag(EVG_StatusFlags::EVG_ProgramLoaded));

    // Now set load status to error on load
    EV_CURTP->SetStatusBits(EVG_StatusFlags::EVG_ErrorOnProgramLoad);
    CHECK(EV_CURTP->TestStatusFlag(EVG_StatusFlags::EVG_ErrorOnProgramLoad));

    EVO_BinMap * activeBinMap = static_cast<EVO_BinMap *>(EV_CURTP->GetActiveBinMap());
    ev_SiteInfo selectedSites = EV_CURTP->GetSelectedSites();
    EVO_Flow * myActiveFlow = static_cast<EVO_Flow *>(EV_CURTP->GetActiveNewFlow());

    // error on load case
    for (int i = 0; i < activeBinMap->GetNumBins(); ++i)
    {
        EVO_Bin * currBin = activeBinMap->GetBin(i);
        currBin->ExecuteSites(selectedSites);
        ev_SiteIterator Iter(selectedSites);
        for (ev_SiteNumber site = Iter.Start(); Iter.Done() == FALSE; site = Iter.Next())
        {
            CHECK_EQUAL("evResetBin", myActiveFlow->GetBin(site)->GetName());
        }
    }

    // normal case
    EV_CURTP->ResetStatusBits(EVG_StatusFlags::EVG_ErrorOnProgramLoad);
    CHECK(!EV_CURTP->TestStatusFlag(EVG_StatusFlags::EVG_ErrorOnProgramLoad));
}


// ***************************************************************************** 
LOAD_OBJECTS_RUN_ALL("TestProgram.uno")

