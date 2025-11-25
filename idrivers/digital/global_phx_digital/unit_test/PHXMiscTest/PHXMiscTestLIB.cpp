//-----------------------------------------------------------------------------
// PHXMiscTestLIB.cpp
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
#include <UTLDMDHelpers.h>
#include <dev/UTLDigitalSupport.h>
#include <UTL_ModelInterface.h>

// Legacy Diamond includes
#include <CInstrumentManager.h>
#include <vector>
#include <string>
#include <map>                               //    STL vector class
#include <vector>                            //    STL vector class

//#include <DMD_DigCaptMemMgr.h>

#include "testerbus/hwaccess/HWContext.h"
#include "registers/DPIN96.h"
#include "testerbus/resource/SlotRsrcIter.h"

 using namespace std;

#include <unit_test/LtxUtso.h>
#include <boost/timer/timer.hpp>

#define	DEBUGGING
#undef	DEBUGGING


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

// This must be the first test
TEST (LoadBoardCheck)
{
    CHECK_ABORT_FAIL_UT(UT_ValidateLoadBoard(UT_LoadBoard(650, 6437, 0, 100))); // ODD_EVEN_Fixture
}

// Must be second test - Test the default status values
TEST(PHXMiscTestMisc)
{

    
#ifdef	DEBUGGING

	UTL_RESOURCE_MANAGER *pURM = UTL_RESOURCE_MANAGER::instance();

	std::vector< std::string >	name;
	name.push_back( "Slot6.DP_4"  );
	name.push_back( "Slot6.DP_35" );
	name.push_back( "Slot8.DP_93" );
	name.push_back( "Slot6.DP_67" );
	name.push_back( "Slot8.DP_6"  );
	name.push_back( "Slot8.DP_49" );
	printf( "\t\t  Resource : %16s  %4d\n", name[ 0 ].c_str(), pURM->GetResource( name[ 0 ] ) );
	printf( "\t\t  Resource : %16s  %4d\n", name[ 1 ].c_str(), pURM->GetResource( name[ 1 ] ) );
	printf( "\t\t  Resource : %16s  %4d\n", name[ 2 ].c_str(), pURM->GetResource( name[ 2 ] ) );
	printf( "\t\t  Resource : %16s  %4d\n", name[ 3 ].c_str(), pURM->GetResource( name[ 3 ] ) );
	printf( "\t\t  Resource : %16s  %4d\n", name[ 4 ].c_str(), pURM->GetResource( name[ 4 ] ) );
	printf( "\t\t  Resource : %16s  %4d\n", name[ 5 ].c_str(), pURM->GetResource( name[ 5 ] ) );

	printf( "\t\t  #### Number of descriptors = %d\n", pURM->GetDescriptorNum() );

	int			resource1		= pURM->GetResource        ( "Slot8.DP_82" );
	int			resource2		= evX_GetResource          ( "Slot8.DP_82" );

	int			resourceType1	= pURM->GetResourceType    ( resource1 );
	int			resourceType2	= pURM->GetResourceType    ( "DPIN96" );
	int			resourceType3	= evX_ResourceType         ( (ev_TesterResource)resource1 );
	int			resourceType4	= evX_ResourceType         ( "DPIN96" );

	int			resource3		= pURM->GetResource        ( resourceType1, 24 );
	const char	*resourceName1	= pURM->GetResourceTypeName( resourceType1 );
	const char	*resourceName2	= pURM->GetResourceTypeName( resourceType2 );

	int			resourceNum1	= pURM->GetResourceNum     ( resourceType1 );
	int			resourceNum2	= pURM->GetResourceNum     ( resourceType2 );

	const char 	*resName1		= pURM->GetResourceName    ( resourceType1, 100 );
	const char 	*resName2		= pURM->GetResourceName    ( resource1 );
        const char 	*resName4		= evX_ResourceName         ( (ev_TesterResource)resource1 );

	UTL_RESOURCE_DESCRIPTOR	*desc = pURM->GetDescriptorByResourceType( resourceType1 );

#if 0
	std::vector< std::string > 	myInstruments = pURM->GetAllResourceTypeNames();
#else
	std::vector< std::string > 	myInstruments = evX_AllResourceTypeNames();
#endif
	for ( int inst = 0; inst < myInstruments.size(); inst++ )
	{
		printf ("\t  Instrument #%2d = %s\n", inst, myInstruments[ inst ].c_str() ); 
	}

#if 0
	std::vector< std::string > 	myResources	  = pURM->GetAllResourceNames( resourceType1 );
#else
	//	std::vector< std::string > 	myResources	  = evX_AllResourceNames( (ev_TesterResourceType)resourceType1 );
#endif
	std::vector< std::string > myResources	  = evX_AllResourceNames( evX_ResourceType( "DPIN96" ) );
	printf ("\t  Instrument = %s\n", "DPIN96" );
	for ( int res = 0; res < myResources.size(); res++ )
	{
		printf ("\t  Resource #%4d = %s\n", res, myResources[ res ].c_str() ); 
	}
	printf( "\t  ######## Total of %4d resource types\n", myInstruments.size() );
	printf( "\t  ######## Total of %4d resources for Resource Type %s\n", myResources.size(), resourceName1 );
        printf( "\t  ######## evX_ResourceTypeName = %s\n", evX_ResourceTypeName( (ev_TesterResourceType)resourceType1 ) );
        printf( "\t  ######## evX_ResourceName     = %s\n", evX_ResourceName(     (ev_TesterResourceType)resourceType1, 20 ) );
	printf( "\t  ######## evX_ResourcePinless  = %d\n", evX_ResourcePinless(  (ev_TesterResourceType)resourceType1 ) );

	for ( int instr = 0; instr < myInstruments.size(); instr++ )
	{
		std::vector< std::string > 	instrResources	  = evX_AllResourceNames( evX_ResourceType( myInstruments[ instr ].c_str() ) );
		printf ("\t  Instrument #%2d = %s\n", instr, myInstruments[ instr ].c_str() ); 
		for ( int inst = 0; inst < instrResources.size(); inst++ )
		{
			printf ("\t  Resource #%4d = %s\n", inst, instrResources[ inst ].c_str() ); 
		}
	}

#endif

    // run on tester and simulator
    FloatS DefaultInvalidFloat = 8589934592.0; // default value 2**33 per syntax document
    IntS DefaultInvalidInt =  2147483630;
    FloatS DefaultTimeout = 600.0;
    FloatS tempFloat;
    IntS tempInt;
    static bool bFirstTime = true;

    cout << "--------------------------------" << endl;
    cout << "Start of PHX Misc tests         " << endl;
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

    if (isSim()) {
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
    }

    bFirstTime = false;
    cout << endl << "PHX Misc tests complete"  << endl << endl;

    BaseSymbol *symb = TR_FindSymbol("PWTFlow"); // Required for EUT
    if (symb)
        symb->ExecPrep();
    
    DIGITAL.SetTimeout(10);
        
    cout << "Testing DigitalSetupConfig() updating with selected sites"<<endl;
    Sites StoredSites = ActiveSites; // save the active sites.
    RunTime.SetActiveSites(SITE_1); // only active site 1.
    UTL_ChangeSites(UTL_ACTIVE_SITE_CHANGE);
    UTL_ProgramSectionPropertyEvent(0, 1 ,0);  // force the event to call DigitalSetupConfig() - (event, param1, param2).
    RunTime.SetActiveSites(StoredSites);// restore active sites.
    
    DIGITAL.SetTimeout(10);
	// added for spr 153995 - caused error message of invalid site number.
    UnitTestSetupObjects setupObjects("PWTFlow_OnStart_0_0__0", "Mask1", "pwt_levels1", "SetupVLSI"); // this will trigger DigitalSetupConfig
    CHECK(setupObjects.Valid());
}

#ifndef	DEBUGGING
TEST(PHXMiscTestMC)
{
    // run on tester only
    if (isSim())
        return;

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
     
        resultsM = DIGITAL.TestPattern(StringS("ThreadPassingModify"), false, TM_PASS);
        
        CHECK(resultsM == TM_PASS);
        if (resultsM != TM_PASS) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultsM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultsM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS" << endl;
            }
        }
        int expectedCycleCount = 354;
        int32 cycleCount = instrMgr->getTotalCycleCount();
        CHECK(cycleCount == expectedCycleCount);
        if (cycleCount != expectedCycleCount) {
            cout << "Normal burst (TestPattern) cycle count = " << cycleCount;
            cout << ".  Expected = " << expectedCycleCount << endl;
        }
        Breakpoint("AfterBurstPass");

//-----------------------------------------------------------------------------------------------------------------
        cout << "----------------------------------------------" << endl;
        cout << "  Modifying RPT Counter from 10 to 30" << endl;
        cout << "----------------------------------------------" << endl;
        UnsignedM value = 30;
			          
        DIGITAL.ModifyRepeatCounter("ModifyRptPat.PREV",value); 

        resultsM = DIGITAL.TestPattern(StringS("ThreadPassingModify"), false, TM_PASS);
        
        CHECK(resultsM == TM_PASS);
        if (resultsM != TM_PASS) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultsM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultsM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_FAIL" << endl;
            }
        }
        expectedCycleCount = 374;
        cycleCount = instrMgr->getTotalCycleCount();
        CHECK(cycleCount == expectedCycleCount);
        if (cycleCount != expectedCycleCount) {
            cout << "Modified burst (TestPattern) cycle count = " << cycleCount;
            cout << ".  Expected = " << expectedCycleCount << endl;
        }
        Breakpoint("AfterChageRepeatCounter30RepeatPass");

        //-----------------------------------------------------------------------------------------------------------------
        cout << "----------------------------------------------" << endl;
        cout << "  Modifying RPT Counter from 30 to 1" << endl;
        cout << "----------------------------------------------" << endl;
        value = 1;
			          
        DIGITAL.ModifyRepeatCounter("ModifyRptPat.PREV",value); 

        resultsM = DIGITAL.TestPattern(StringS("ThreadPassingModify"), false, TM_PASS);
        
        CHECK(resultsM == TM_PASS);
        if (resultsM != TM_PASS) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultsM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultsM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_FAIL" << endl;
            }
        }
        expectedCycleCount = 345;
        cycleCount = instrMgr->getTotalCycleCount();
        CHECK(cycleCount == expectedCycleCount);
        if (cycleCount != expectedCycleCount) {
            cout << "Modified burst (TestPattern) cycle count = " << cycleCount;
            cout << ".  Expected = " << expectedCycleCount << endl;
        }
        Breakpoint("AfterChageRepeatCounter1RepeatPass");

        //-----------------------------------------------------------------------------------------------------------------
        cout << "----------------------------------------------" << endl;
        cout << "  Modifying RPT Counter from 1 to 30" << endl;
        cout << "----------------------------------------------" << endl;
        value = 30;
			          
        DIGITAL.ModifyRepeatCounter("ModifyRptPat.PREV",value); 

        resultsM = DIGITAL.TestPattern(StringS("ThreadPassingModify"), false, TM_PASS);
        
        CHECK(resultsM == TM_PASS);
        if (resultsM != TM_PASS) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultsM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultsM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_FAIL" << endl;
            }
        }
        expectedCycleCount = 374;
        cycleCount = instrMgr->getTotalCycleCount();
        CHECK(cycleCount == expectedCycleCount);
        if (cycleCount != expectedCycleCount) {
            cout << "Modified burst (TestPattern) cycle count = " << cycleCount;
            cout << ".  Expected = " << expectedCycleCount << endl;
        }
        Breakpoint("AfterChageRepeatCounter30RepeatPass");

        //-----------------------------------------------------------------------------------------------------------------
        cout << "----------------------------------------------" << endl;
        cout << "  Modifying Loop Counter from 10 to 20" << endl;
        cout << "----------------------------------------------" << endl;
        value = 20;
	
        DIGITAL.ModifyLoopCounter("ModifyPat.Loop",value); 
	
        resultsM = DIGITAL.TestPattern(StringS("ThreadPassingModify"), false, TM_PASS);
	
	CHECK(resultsM == TM_PASS);
	if (resultsM != TM_PASS) {
	    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
	        cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultsM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultsM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_FAIL" << endl;
	    }
	}
	expectedCycleCount = 534;
	cycleCount = instrMgr->getTotalCycleCount();
	CHECK(cycleCount == expectedCycleCount);
	if (cycleCount != expectedCycleCount) {
	    cout << "Modified burst (TestPattern) cycle count = " << cycleCount;
	    cout << ".  Expected = " << expectedCycleCount << endl;
	}
	Breakpoint("AfterModifyLoopCounter20Pass");

	cout << "----------------------------------------------" << endl;
	cout << "  Modifying Loop Counter from 20 to 1" << endl;
	cout << "----------------------------------------------" << endl;
	value = 1;
	
	DIGITAL.ModifyLoopCounter("ModifyPat.Loop",value); 
	
	resultsM = DIGITAL.TestPattern(StringS("ThreadPassingModify"), false, TM_PASS);
	
	CHECK(resultsM == TM_PASS);
	if (resultsM != TM_PASS) {
	    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
	        cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultsM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultsM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_FAIL" << endl;
	    }
	}
	expectedCycleCount = 230;
	cycleCount = instrMgr->getTotalCycleCount();
	CHECK(cycleCount == expectedCycleCount);
	if (cycleCount != expectedCycleCount) {
	    cout << "Modified burst (TestPattern) cycle count = " << cycleCount;
	    cout << ".  Expected = " << expectedCycleCount << endl;
	}
	Breakpoint("AfterModifyLoopCounter1Pass");

	cout << "----------------------------------------------" << endl;
	cout << "  Modifying Loop Counter from 1 to 20" << endl;
	cout << "----------------------------------------------" << endl;
	value = 20;
	
	DIGITAL.ModifyLoopCounter("ModifyPat.Loop",value); 
	
	resultsM = DIGITAL.TestPattern(StringS("ThreadPassingModify"), false, TM_PASS);
	
	CHECK(resultsM == TM_PASS);
	if (resultsM != TM_PASS) {
	    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
	        cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultsM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultsM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_FAIL" << endl;
	    }
	}
	expectedCycleCount = 534;
	cycleCount = instrMgr->getTotalCycleCount();
	CHECK(cycleCount == expectedCycleCount);
	if (cycleCount != expectedCycleCount) {
	    cout << "Modified burst (TestPattern) cycle count = " << cycleCount;
	    cout << ".  Expected = " << expectedCycleCount << endl;
	}
	Breakpoint("AfterModifyLoopCounter20Pass");

	//==================================================================================================
	//==================================================================================================

	cout << "----------------------------------------------" << endl;
	cout << "  Modifying CLoop Counter from 10 to 20" << endl;
	cout << "----------------------------------------------" << endl;
	value = 20;
	
	DIGITAL.ModifyLoopCounter("ModifyPat.CLoop",value); 
	
	resultsM = DIGITAL.TestPattern(StringS("ThreadPassingModify"), false, TM_PASS);
	
	CHECK(resultsM == TM_PASS);
	if (resultsM != TM_PASS) {
	    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
	        cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultsM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultsM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_FAIL" << endl;
	    }
	}
	expectedCycleCount = 584;
	cycleCount = instrMgr->getTotalCycleCount();
	CHECK(cycleCount == expectedCycleCount);
	if (cycleCount != expectedCycleCount) {
	    cout << "Modified burst (TestPattern) cycle count = " << cycleCount;
	    cout << ".  Expected = " << expectedCycleCount << endl;
	}
	Breakpoint("AfterModifyCLoopCounter20Pass");

	cout << "----------------------------------------------" << endl;
	cout << "  Modifying CLoop Counter from 20 to 1" << endl;
	cout << "----------------------------------------------" << endl;
	value = 1;
	
	DIGITAL.ModifyLoopCounter("ModifyPat.CLoop",value); 
	
	resultsM = DIGITAL.TestPattern(StringS("ThreadPassingModify"), false, TM_PASS);
	
	CHECK(resultsM == TM_PASS);
	if (resultsM != TM_PASS) {
	    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
	        cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultsM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultsM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_FAIL" << endl;
	    }
	}
	expectedCycleCount = 489;
	cycleCount = instrMgr->getTotalCycleCount();
	CHECK(cycleCount == expectedCycleCount);
	if (cycleCount != expectedCycleCount) {
	    cout << "Modified burst (TestPattern) cycle count = " << cycleCount;
	    cout << ".  Expected = " << expectedCycleCount << endl;
	}
	Breakpoint("AfterModifyCLoopCounter1Pass");


	cout << "----------------------------------------------" << endl;
	cout << "  Modifying CLoop Counter from 1 to 20" << endl;
	cout << "----------------------------------------------" << endl;
	value = 20;
	
	DIGITAL.ModifyLoopCounter("ModifyPat.CLoop",value); 
	
	resultsM = DIGITAL.TestPattern(StringS("ThreadPassingModify"), false, TM_PASS);
	
	CHECK(resultsM == TM_PASS);
	if (resultsM != TM_PASS) {
	    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
	        cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultsM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultsM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_FAIL" << endl;
	    }
	}
	expectedCycleCount = 584;
	cycleCount = instrMgr->getTotalCycleCount();
	CHECK(cycleCount == expectedCycleCount);
	if (cycleCount != expectedCycleCount) {
	    cout << "Modified burst (TestPattern) cycle count = " << cycleCount;
	    cout << ".  Expected = " << expectedCycleCount << endl;
	}
	Breakpoint("AfterModifyCLoopCounter20Pass");

	
	// put the rpt count and loop count back to the original values so the test can be executed
	// multiple times.
	
	value = 10;
	DIGITAL.ModifyLoopCounter("ModifyPat.Loop",value); 
	DIGITAL.ModifyLoopCounter("ModifyPat.CLoop",value); 
	DIGITAL.ModifyRepeatCounter("ModifyRptPat.PREV",value); 
	
	cout << "----------------------------------------------" << endl;
	cout << " Running original patterns after restoring rpt and loop counters (expected to pass ) " << endl;
	cout << "----------------------------------------------" << endl;
	
	resultsM = DIGITAL.TestPattern(StringS("ThreadPassingModify"), false, TM_PASS);
	
	CHECK(resultsM == TM_PASS);
	if (resultsM != TM_PASS) {
	    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
	        cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultsM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultsM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS" << endl;
	    }
	}
	expectedCycleCount = 354;
	cycleCount = instrMgr->getTotalCycleCount();
	CHECK(cycleCount == expectedCycleCount);
	if (cycleCount != expectedCycleCount) {
	    cout << "Normal burst (TestPattern) cycle count = " << cycleCount;
	    cout << ".  Expected = " << expectedCycleCount << endl;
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
        resultsM = DIGITAL.TestPattern(StringS("ThreadFailingModify"), DigitalBurstModes(DIGITAL_COLLECT_PIN_FAILS, maxFails), enableDlog);
	
	CHECK(resultsM != TM_PASS);
	if (resultsM == TM_PASS) {
	    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
	        cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultsM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultsM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS" << endl;
	    }
	}
	expectedCycleCount = 307;
	cycleCount = instrMgr->getTotalCycleCount();
	CHECK(cycleCount == expectedCycleCount);
	if (cycleCount != expectedCycleCount) {
	    cout << "Normal burst (TestPattern) cycle count = " << cycleCount;
	    cout << ".  Expected = " << expectedCycleCount << endl;
	}
	Breakpoint("AfterFailingPattern");

        IntM numPatInfoRecs = DIGITAL.GetNumPatternInfoRecs();
        CHECK(numPatInfoRecs == 1);
        DigitalPatternInfoStruct patternInfo = DIGITAL.GetPatternInfo();
        //dumpPatternInfo(patternInfo);
        CHECK(patternInfo.BurstName == "ThreadFailingModify");
        CHECK(patternInfo.Burst != UTL_VOID);
        CHECK(patternInfo.Setup != UTL_VOID);
        CHECK(patternInfo.Mode == DIGITAL_COLLECT_PIN_FAILS);
        CHECK(patternInfo.Result[SITE_1] == TM_FAIL);       
        CHECK(patternInfo.NumRecords[SITE_1] == 1);
	CHECK(patternInfo.Count == 276);

        cout << "----------------------------------------------" << endl;
        cout << "  Modifying RPT Counter from 10 to 30  (Failing Pat)"          << endl;
        cout << "----------------------------------------------" << endl;
        value = 30;
			          
        DIGITAL.ModifyRepeatCounter("ModifyRptPat2.PREV",value); 

        resultsM = DIGITAL.TestPattern(StringS("ThreadFailingModify"), DigitalBurstModes(DIGITAL_COLLECT_PIN_FAILS, maxFails), enableDlog);
        
        CHECK(resultsM != TM_PASS);
        if (resultsM == TM_PASS) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultsM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultsM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_FAIL" << endl;
            }
        }
        expectedCycleCount = 327;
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

        Breakpoint("AfterChageRepeatCounter30RepeatFail");

	//-----------------------------------------------------------------------------------------------------------------
	cout << "----------------------------------------------" << endl;
	cout << "  Modifying Loop Counter from 10 to 20 (Failing Pat)" << endl;
	cout << "----------------------------------------------" << endl;
	value = 20;
	
	DIGITAL.ModifyLoopCounter("ModifyPat2.Loop",value); 
	
        resultsM = DIGITAL.TestPattern(StringS("ThreadFailingModify"), DigitalBurstModes(DIGITAL_COLLECT_PIN_FAILS, maxFails), enableDlog);
	
	CHECK(resultsM != TM_PASS);
	if (resultsM == TM_PASS) {
	    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
	        cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultsM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultsM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_FAIL" << endl;
	    }
	}
	expectedCycleCount = 487;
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

	Breakpoint("AfterModifyLoopCounter20Fail");
	
	// put the rpt count and loop count back to the original values so the test can be executed
	// multiple times.
	
	value = 10;
	DIGITAL.ModifyLoopCounter("ModifyPat2.Loop",value); 
	DIGITAL.ModifyRepeatCounter("ModifyRptPat2.PREV",value); 
	
	cout << "----------------------------------------------" << endl;
	cout << " Running original failing patterns after restoring rpt and loop counters (Failing Pat)" << endl;
	cout << "----------------------------------------------" << endl;
	
        resultsM = DIGITAL.TestPattern(StringS("ThreadFailingModify"), DigitalBurstModes(DIGITAL_COLLECT_PIN_FAILS, maxFails), enableDlog);
	
	CHECK(resultsM != TM_PASS);
	if (resultsM == TM_PASS) {
	    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
	        cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultsM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultsM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS" << endl;
	    }
	}
	expectedCycleCount = 307;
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

	Breakpoint("AfterRestoreCounterstFail");
    }
}
#endif

#ifndef	DEBUGGING
struct ModMicroStruct {
    int jmpLoc;
    int labelLoc;
    int vecsToMoveLabel;
    int numMoves;
};

struct ModMicroStruct modMicros[] = {
    {10, 20, 100, 8 },
    {900000, 900020, 177, 8},
    {200000, 400000, 10000, 5},
    {10000, 20000, 10345, 5},
};
int numMods = 4;

TEST(ModifyMicroInstr)
{
    std::cout << "Start of PHX ModifyMicroInstr HUT test" << std::endl;

    UnitTestSetupObjects setupObjects("PWTFlow_OnStart_0_0__0", "Mask1", "pwt_levels1", "SetupVLSI"); // this will trigger DigitalSetupConfig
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
        cout << " Running original patterns (expected to pass ) " << endl;
        cout << "----------------------------------------------" << endl;
     
        resultsM = DIGITAL.TestPattern(StringS("ThreadModifyMicro"), false, TM_PASS);
        
	if (isSim() == false) {
	    CHECK(resultsM == TM_PASS);
	    if (resultsM != TM_PASS) {
		for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
		    cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultsM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultsM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS" << endl;
		}
	    }
	}
        int initialCycleCount = 1049362;
	int32 cycleCount = 0;

	if (isSim() == false) {
	    cycleCount = instrMgr->getTotalCycleCount();
            cout << "Initial CycleCount = " << cycleCount << endl;
	    CHECK(cycleCount == initialCycleCount);
	    if (cycleCount != initialCycleCount) {
		cout << "Normal burst (TestPattern) cycle count = " << cycleCount;
		cout << ".  Expected = " << initialCycleCount << endl;
	    }
	}
        Breakpoint("AfterBurstModInitial");
	UTL::Pattern pat("ModifyMicroInstPat");
	bool status = true;

	// loop through modMicros and add jmps and labels to the pattern
	for (int modIndex = 0; modIndex < numMods; modIndex++) {
	    int initLabelLoc = modMicros[modIndex].labelLoc;
	    int labelOffset = 0;
	    int jmpLoc = modMicros[modIndex].jmpLoc;
	    int labelLoc = initLabelLoc;
	    cout << "Add JMP jmpLabel at vec " << jmpLoc << endl;
	    status = pat.SetMicroInstruction(jmpLoc, StringS("JMP jmpLabel"));
	    CHECK(status  == true);

	    for (int labelModIndex = 0; labelModIndex < modMicros[modIndex].numMoves; labelModIndex++) {
		if (labelModIndex > 0)
		    labelLoc += modMicros[modIndex].vecsToMoveLabel;
		status = pat.SetLabel(labelLoc, 0, StringS("jmpLabel"));
		CHECK(status  == true);

		int expectedCount = initialCycleCount - (labelLoc - jmpLoc -1);




		cout << "Move label to vec = " << labelLoc << endl;

                {
                    boost::timer::cpu_timer timer;
                    resultsM = DIGITAL.TestPattern(StringS("ThreadModifyMicro"), false, TM_PASS);
                
                    auto eltime = timer.elapsed().wall;
                    cout << "TestPattern/Translation Time = " << eltime/1000000000.0 << "S " << endl;
                }


		if (isSim() == false) {
		    CHECK(resultsM == TM_PASS);
		    if (resultsM != TM_PASS) {
			for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
			    cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultsM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultsM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS" << endl;
			}
		    }
		}

		Breakpoint("AfterBurstMod");

		if (isSim() == false) {
		    cycleCount = instrMgr->getTotalCycleCount();
                    cout << "CycleCount = " << cycleCount << endl;
		    CHECK(cycleCount == expectedCount);
		    if (cycleCount != expectedCount) {
			cout << "Normal burst (TestPattern) cycle count = " << cycleCount;
			cout << ".  Expected = " << expectedCount << endl;
		    }
		}
	    }
	    // remove micro-instruction and label
	    status = pat.SetMicroInstruction(jmpLoc, StringS("NOP"));
	    CHECK(status  == true);
	    status = pat.SetLabel(labelLoc, 0, StringS(""));
	}
    }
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
#if 1
		for (int num_loops = 0; num_loops < 10000; num_loops++) {
#else
		for (int num_loops = 0; num_loops < 10; num_loops++) {
#endif
			DIGITAL.ModifyRepeatCounter("ModifyRptPat.PREV",value+num_loops);
		}

		auto eltime = timer.elapsed().wall;
		cout << "ModifyRepeatCounterTime = " << eltime/10000000.0  << "uS " << endl;
		cout << endl;
	}

	// Restore the rpt counter so multiple executions will pass.
	value = 10;
	DIGITAL.ModifyRepeatCounter("ModifyRptPat.PREV",value); 

	cout << "----------------------------------------------" << endl;
	cout << "Performance Test for ModifyLoopCounter " << endl;
	cout << "----------------------------------------------" << endl;

	{
		boost::timer::cpu_timer timer;
	// Modify the Loop counter at the same label 10000 times.
#if 1
		for (int num_loops = 0; num_loops < 10000; num_loops++) {
#else
		for (int num_loops = 0; num_loops < 10; num_loops++) {
#endif
			DIGITAL.ModifyLoopCounter("ModifyPat2.Loop",value+num_loops);
		}

		auto eltime = timer.elapsed().wall;
		cout << "ModifyLoopCounterTime = " << eltime/10000000.0  << "uS " << endl;
		cout << endl;
	}

	// Restore the loop counter so multiple executions will pass.
	value = 10;
	DIGITAL.ModifyLoopCounter("ModifyPat2.Loop",value); 
    }
}
#endif

#ifndef	DEBUGGING
TEST(ConstraintsMC)
{

    if (!isSim())
      return;

    // run on tester and simulator
    const UnsignedM LowLoopFail = 0;
    const UnsignedM LowRptFail = 0;
    const UnsignedM LowPass = 1;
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
	DIGITAL.ModifyLoopCounter( ValidLoop, 0 );

	cout << "----------------------------------------------" << endl;
	cout << " valid Parameter Loop (LowLimit good)      " << endl;
	cout << "----------------------------------------------" << endl;
	DIGITAL.ModifyLoopCounter( ValidLoop, 1 );
	
	cout << "----------------------------------------------" << endl;
	cout << " Invalid Parameter Loop (HighLimit error)     " << endl;
	cout << "----------------------------------------------" << endl;
	DIGITAL.ModifyLoopCounter( ValidLoop, HighFail);

	cout << "----------------------------------------------" << endl;
	cout << " Valid Parameter Loop (HighLimit good)     " << endl;
	cout << "----------------------------------------------" << endl;
	DIGITAL.ModifyLoopCounter( ValidLoop, 0x7FFFFFFF );

        cout << "----------------------------------------------" << endl;
        cout << " Invalid Parameter Loop (Not Loop error)      " << endl;
        cout << "----------------------------------------------" << endl;
	DIGITAL.ModifyLoopCounter( ValidRepeat, ValidCount );

        cout << "----------------------------------------------" << endl;
        cout << " Invalid Parameter Repeat (No pattern error)    " << endl;
        cout << "----------------------------------------------" << endl;
	DIGITAL.ModifyRepeatCounter( PatternNotFound, ValidCount );

        cout << "----------------------------------------------" << endl;
        cout << " Invalid Parameter Repeat (No Label error)      " << endl;
        cout << "----------------------------------------------" << endl;
	DIGITAL.ModifyRepeatCounter( LabelNotFound, ValidCount );

        cout << "----------------------------------------------" << endl;
        cout << " Invalid Parameter Repeat (LowLimit error)      " << endl;
        cout << "----------------------------------------------" << endl;
	DIGITAL.ModifyRepeatCounter( ValidRepeat, 0 );

        cout << "----------------------------------------------" << endl;
        cout << " Valid Parameter Repeat (LowLimit good)    " << endl;
        cout << "----------------------------------------------" << endl;
	DIGITAL.ModifyRepeatCounter( ValidRepeat, 1 );

        cout << "----------------------------------------------" << endl;
        cout << " Invalid Parameter Repeat (HighLimit error)     " << endl;
        cout << "----------------------------------------------" << endl;
	DIGITAL.ModifyRepeatCounter( ValidRepeat, HighFail );

        cout << "----------------------------------------------" << endl;
        cout << " Valid Parameter Repeat (HighLimit good)   " << endl;
        cout << "----------------------------------------------" << endl;
	DIGITAL.ModifyRepeatCounter( ValidRepeat, 0x7FFFFFFF );

        cout << "----------------------------------------------" << endl;
        cout << " Invalid Parameter Repeat (No pattern error)    " << endl;
        cout << "----------------------------------------------" << endl;
	DIGITAL.ModifyRepeatCounter( PatternNotFound, ValidCount );

        cout << "----------------------------------------------" << endl;
        cout << " Invalid Parameter Repeat (No Label error)      " << endl;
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
#endif


#ifndef	DEBUGGING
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
#endif


#ifndef	DEBUGGING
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
#endif


#ifndef	DEBUGGING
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
#endif


#ifndef	DEBUGGING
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
#endif


#ifndef	DEBUGGING
TEST(DefaultVectorTest1)
{
    bool testResult = false;

    cout << "==============================================" << endl;
    cout << " Start of Default Vector Tests                " << endl;
    cout << "==============================================" << endl;

    UnitTestSetupObjects setupObjects("PWTFlow_OnStart_0_0__0", "Mask1", "pwt_levels1", "SetupDefaultVLSI");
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

            int ThCycleCountF = 128;
            int32 cycleCountF = instrMgr->getTotalCycleCount();
            CHECK(cycleCountF == ThCycleCountF);
            if (cycleCountF != ThCycleCountF) {
                cout << "Normal burst (TestPattern) cycle count = " << cycleCountF;
                cout << ".  Expected = " << ThCycleCountF << endl;
            }
        }

        cout << "----------------------------------------------" << endl;
        cout << " Test2 - Default Vector - Inverted SBC          " << endl;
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

            int ThCycleCountG = 30;
            int32 cycleCountG = instrMgr->getTotalCycleCount();
            CHECK(cycleCountG == ThCycleCountG);
            if (cycleCountG != ThCycleCountG) {
                cout << "Normal burst (TestPattern) cycle count = " << cycleCountG;
                cout << ".  Expected = " << ThCycleCountG << endl;
            }
        }
    }
    ev_RunTime.Zap();
}
#endif


#ifndef	DEBUGGING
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

            int ThCycleCountB = 30;
            int32 cycleCountB = instrMgr->getTotalCycleCount();
            CHECK(cycleCountB == ThCycleCountB);
            if (cycleCountB != ThCycleCountB) {
                cout << "Normal burst (TestPattern) cycle count = " << cycleCountB;
                cout << ".  Expected = " << ThCycleCountB << endl;
            }

	    // test capture fails 
	    DigitalPackedFailsStruct cycleData;

	    PinML logPins("AllPins");

	    // check captureFailCycles with pack-by-cycles format
            cycleData = DIGITAL.CaptureFailCycles(logPins, "FailsThread", 1, DIGITAL_PACK_BY_CYCLE, 1, 30);

	    //            cout << "Dumping All Cycle Data Packed by Cycle:" << endl;
	    //            DumpCaptureByPinNames(cycleData, logPins, DIGITAL_PACK_BY_CYCLE);
	    //            DumpCaptureAsTable(cycleData, logPins, DIGITAL_PACK_BY_CYCLE);

            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                CHECK(cycleData.CycleCount[*siteItr] == 3);
                CHECK(cycleData.DataWordSize[*siteItr] == 1);
                CHECK(cycleData.FailCycles[*siteItr][0] == 4);
                CHECK(cycleData.FailCycles[*siteItr][1] == 6);
                CHECK(cycleData.FailCycles[*siteItr][2] == 8);
                CHECK(cycleData.Data[*siteItr][0] == 0x40000000); // pin index 1 (P1)
                CHECK(cycleData.Data[*siteItr][1] == 0x00100000); // pin index 11 (P11)
                CHECK(cycleData.Data[*siteItr][2] == 0x00004000); // pin index 17 (P17)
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
            }
        }
    }
    ev_RunTime.Zap();
}
#endif

#ifndef	DEBUGGING

TEST(ModVectorTest1)
{

    bool testResult = false;

    cout << "==============================================" << endl;
    cout << " Start of ModifyVector Tests                " << endl;
    cout << "==============================================" << endl;

    UnitTestSetupObjects setupObjects("TestGroup_0", "Mask1", "pwt_levels1", "SetupDefaultVLSI");
    CHECK(setupObjects.Valid());
    if (setupObjects.Valid()) {
        DIGITAL.SetTimeout(10);

        PinML allPins =  RunTime.GetActivePatternSetup().GetPatternPins();
        DIGITAL.Connect(allPins, DIGITAL_DCL_TO_DUT);
        TMResultM resultsM;

        // run on


        CSCInstrumentManager* instrMgr = CSCInstrumentManager::getIMInstance();

        cout << "----------------------------------------------" << endl;
        cout << " Test1 - Default Vector - SBC                   " << endl;
        cout << "----------------------------------------------" << endl;
        resultsM = DIGITAL.TestPattern(StringS("ThreadF"), false, TM_PASS);
        const char* brNameB = "AfterBeforeMod";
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

            int ThCycleCountF = 128;
            int32 cycleCountF = instrMgr->getTotalCycleCount();
            CHECK(cycleCountF == ThCycleCountF);
            if (cycleCountF != ThCycleCountF) {
                cout << "Normal burst (TestPattern) cycle count = " << cycleCountF;
                cout << ".  Expected = " << ThCycleCountF << endl;
            }
        }


	UTL::Pattern pat("MiscPatA");

	StringS modified_complete_vec("1H1H1H1H1H1H1H1H1H1H1H1H1H1H1H1HHH");
	bool change_status = pat.SetAliasData(4, modified_complete_vec);
	CHECK_EQUAL(change_status, true);


	// run the pattern and expepc pass again
        resultsM = DIGITAL.TestPattern(StringS("ThreadF"), false, TM_PASS);
        const char* brNameC = "AfterMod";
        Breakpoint(brNameC);
        if (!isSim()) {
	    CHECK(resultsM == TM_PASS);
	}
	

	ev_RunTime.Zap();
    }
}
#endif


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
        cout << "==============================================" << endl;
   cout << " ThreadB - No:Action test                       " << endl;
        cout << "==============================================" << endl;
        UnitTestSetupObjects setupObjects("PWTFlow_OnStart_0_0__0", "Mask1", "pwt_levels1", "SetupVLSI");
        CHECK(setupObjects.Valid());
        if (setupObjects.Valid()) {
            DIGITAL.SetTimeout(10);
        PinML allPins =  RunTime.GetActivePatternSetup().GetPatternPins();
        DIGITAL.Connect(allPins, DIGITAL_DCL_TO_DUT);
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


TEST(NegativeTestEndOnMicro)
{
    // run under simulator only
    if (isSim()) {
        cout << "==============================================" << endl;
        cout << " Test: NegativeTestEndOnMicro                 " << endl;
        cout << "==============================================" << endl;
        UnitTestSetupObjects setupObjects("PWTFlow_OnStart_0_0__0", "Mask1", "pwt_levels1", "SetupVLSI");
        CHECK(setupObjects.Valid());
        if (setupObjects.Valid()) {
            DIGITAL.SetTimeout(10);
            PinML allPins =  RunTime.GetActivePatternSetup().GetPatternPins();
            DIGITAL.Connect(allPins, DIGITAL_DCL_TO_DUT);

            cout << "    ------------------------------------------------------" << endl;
            cout << "     ThreadStopBeforeStart - StandAlone pattern (error)   " << endl;
            cout << "    ------------------------------------------------------" << endl;
            DIGITAL.ExecutePattern(StringS("ThreadStopBeforeStart"));

            cout << "    ------------------------------------------------------" << endl;
            cout << "     ThreadEndOnMicro1- StandAlone pattern      (error)   " << endl;
            cout << "    ------------------------------------------------------" << endl;
            DIGITAL.StartPattern(StringS("ThreadEndOnMicro1"));

            cout << "    ------------------------------------------------------" << endl;
            cout << "     Pattern EndOnMicro- StandAlone pattern     (error)   " << endl;
            cout << "    ------------------------------------------------------" << endl;
            DIGITAL.ExecutePattern(StringS("PatEndOnMicro"));

            cout << "    ------------------------------------------------------" << endl;
            cout << "     ThreadEndOnMicro2- StandAlone pattern      (error)   " << endl;
            cout << "    ------------------------------------------------------" << endl;
            DIGITAL.ExecutePattern(StringS("ThreadEndOnMicro2"));

            cout << "    ------------------------------------------------------" << endl;
            cout << "     ThreadEndOnMicro3- StandAlone pattern      (error)   " << endl;
            cout << "    ------------------------------------------------------" << endl;
            TMResultM resultsM = DIGITAL.TestPattern(StringS("ThreadEndOnMicro3"), false, TM_PASS);
            CHECK(resultsM == TM_FAIL);

            cout << "    ------------------------------------------------------" << endl;
            cout << "     ThreadLastVecScan - StandAlone pattern      (error)   " << endl;
            cout << "    ------------------------------------------------------" << endl;
            DIGITAL.ExecutePattern(StringS("ThreadLastVecScan"));

            cout << "    ------------------------------------------------------" << endl;
            cout << "     ThreadLastVecScan2 - burst 2 patterns      (error)   " << endl;
            cout << "    ------------------------------------------------------" << endl;
            DIGITAL.ExecutePattern(StringS("ThreadLastVecScan2"));

            cout << "    ------------------------------------------------------" << endl;
            cout << "     ThreadScanLastVecOK- burst 2 patterns      (no error)" << endl;
            cout << "    ------------------------------------------------------" << endl;
            DIGITAL.ExecutePattern(StringS("ThreadScanLastVecOK"));


            cout << "    ------------------------------------------------------" << endl;
            cout << "     ThreadEndNop- burst 2 pattern              (no error)" << endl;
            cout << "    ------------------------------------------------------" << endl;
            DIGITAL.ExecutePattern(StringS("ThreadEndNop"));

            cout << "    ------------------------------------------------------" << endl;
            cout << "     ThreadEndOnMicro4- burst 2 pattern         (error)   " << endl;
            cout << "    ------------------------------------------------------" << endl;
            DIGITAL.ExecutePattern(StringS("ThreadEndOnMicro4"));

            cout << "    ------------------------------------------------------" << endl;
            cout << "     ThreadEndOnMicro5- burst 2 pattern         (error)   " << endl;
            cout << "    ------------------------------------------------------" << endl;
            DIGITAL.ExecutePattern(StringS("ThreadEndOnMicro5"));

            cout << "    ------------------------------------------------------" << endl;
            cout << "     Pattern EndOnMicro- StandAlone pattern again (error) " << endl;
            cout << "    ------------------------------------------------------" << endl;
            DIGITAL.ExecutePattern(StringS("PatEndOnMicro"));

            cout << "    ------------------------------------------------------" << endl;
            cout << "     ThreadEndOnStop1- burst StandAlone pattern (ok)      " << endl;
            cout << "    ------------------------------------------------------" << endl;
            DIGITAL.ExecutePattern(StringS("ThreadEndOnStop1"));

            cout << "    ------------------------------------------------------" << endl;
            cout << "     ThreadEndOnMicro4- burst 2 pattern again   (error)   " << endl;
            cout << "    ------------------------------------------------------" << endl;
            DIGITAL.ExecutePattern(StringS("ThreadEndOnMicro4"));

            cout << "    ------------------------------------------------------" << endl;
            cout << "     ThreadEndOnStop2- burst StandAlone pattern (ok)      " << endl;
            cout << "    ------------------------------------------------------" << endl;
            DIGITAL.ExecutePattern(StringS("ThreadEndOnStop2"));

            cout << "    ------------------------------------------------------" << endl;
            cout << "     Pattern EndOnStop-  StandAlone pattern     (ok)      " << endl;
            cout << "    ------------------------------------------------------" << endl;
            DIGITAL.ExecutePattern(StringS("PatEndOnStop"));
        }
    }
}

// -----------------------------------------------------------------------------------
// Test the state of the IC_SCOP_TP1 register. A new options has been added to the 
// local_options.cfg/options.cfg in the user_controls section (dpin96_enable_pf_on_tp1) to 
// set the IC_SCOP_TP1 to PF (Async fails to BI) or BOC_0.  This test verifies that
// the value of IC_SCOP_TP1 is set correctly.  In this test the dpin96_enable_pf_on_tp1
// is true, thus we expect IC_SCOP_TP1 to be PF.  (SPR164045)
// -----------------------------------------------------------------------------------
TEST(VerifyTP1State)
    
{
    if (isSim()) {
        std::cout << "Simulation: Skipping VerifyTP1State test" << std::endl;
        return;
    }
    
    using namespace LTXC;
    using namespace Cosmos;
    using namespace DMD_DPIN96;
    using namespace DMD;
    
    
    std::cout << "Start of VerifyTP1State HUT test" << std::endl;
    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    Core::Register &reg(hwc.getRegister());
    
    Core::Resource all_res("DD1096");
    csc::UINT32 currentValue = 0;
    csc::UINT32 tp1Value = 0xFFFFFFFF;
    
    for (Core::SlotRsrcIter rItr(all_res); !rItr.atEnd(); ++rItr) {
        const Core::Resource rsrc = rItr->getFirstResourceItem();
        reg.setResource(rsrc);
        currentValue = reg.read(DPIN96_IC::IC_SCOP_TP1);
        if (tp1Value == 0xFFFFFFFF)
            tp1Value = currentValue;
        CHECK_EQUAL(currentValue, tp1Value);
    }
    
    CHECK_EQUAL(tp1Value, dpin96::IC_SCOP_TP1_PF);
    std::cout << "End of VerifyTP1State HUT test" << std::endl;
}
