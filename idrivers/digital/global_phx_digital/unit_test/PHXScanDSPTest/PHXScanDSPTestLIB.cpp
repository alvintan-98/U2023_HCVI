////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation  2009
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Kui Gong
// Module:      PHXTestDSPLib.cpp
//
// Description:
//      Hardware unit test for testing Diamond DSP send and capture operation.
//
////////////////////////////////////////////////////////////////////////////////

#ifndef RUNTIMEDATA_HXX
#include <RunTimeData.hxx>
#endif

                                                                                                   
#include <UTLDMDHelpers.h>
#include <dev/UTLDigitalSupport.h>
#include <CInstrumentManager.h>
#include <vector>
#include <string>
#include <CSCRM_ResMap.h>
#include <map>                               //    STL vector class
#include <vector>                            //    STL vector class

#include <unit_test/LtxUtso.h>

using namespace std;


namespace {
  UTL_DRIVER_MANAGER *dvrMgr = UTL_DRIVER_MANAGER::GetDriverManager();

  // <add local helpers here>
}

void Breakpoint (const char* BPName)
{
    //char *BPName = "AfterBurst";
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

// ***************************************************************************** *************************

// This must be the first test
TEST (LoadBoardCheck)
{
    CHECK_ABORT_FAIL_UT(UT_ValidateLoadBoard(UT_LoadBoard(650, 6437, 0, 100))); // ODD_EVEN_Fixture
}

// ***************************************************************************** *************************


TEST(PHXScanDSPTestMixed)
{
    std::cout << "===========================================" << std::endl;
    std::cout << "Start of PHXScanDSPTestMixed" << std::endl;
    std::cout << "===========================================" << std::endl;
    bool onTester = evc_RunTime::ConnectedToTester();

    UnitTestSetupObjects setupObjects("PWTFlow_OnStart_0_0__0", "Mask1", "pwt_levels1", "Seq1");
    CHECK(setupObjects.Valid());
    if (setupObjects.Valid()) {

	// ==============================================================
	// Parallel Send
	// ==============================================================

	const int32 Th1CycleCount = has32M() ? 172: 175;
	DIGITAL.SetTimeout(2);
	DIGITAL.ClearAllSends();
	DIGITAL.ClearAllCaptures();

	TMResultM resultsM;

	CSCInstrumentManager* instrMgr = CSCInstrumentManager::getIMInstance();

	PinML par_send_pins ("P11+P12+P13+P14+P15");

	DIGITAL.ClearAllSends();

	UnsignedS MaxWords = 100;
	DIGITAL.DefineParallelSend(par_send_pins, "par_send1", "par_send1_ref", MaxWords);

	UnsignedM1D data(128);
	for(int i = 0; i< 128; i++) data.SetValue(i,i);

	DIGITAL.LoadSend ("par_send1", data);

	DIGITAL.StartSend ("par_send1");

	// connect
	DIGITAL.Connect("DataPins", DIGITAL_DCL_TO_DUT);

	std::cout << "Start of ThDSP2 (ParallelSend)" << std::endl;

	resultsM = DIGITAL.TestPattern(StringS("ThDSP2"), false, TM_PASS);
	CHECK(resultsM == TM_PASS);
	if (resultsM != TM_PASS) {
	    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
		cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultsM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultsM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS" << endl;
	    }
	}
        Breakpoint("AfterParallelSend");
	if (onTester) {
	    int32 cycleCount = instrMgr->getTotalCycleCount();
	    CHECK(cycleCount == Th1CycleCount);
	    if (cycleCount != Th1CycleCount) {
		cout << "Normal burst (TestPattern) cycle count = " << cycleCount;
		cout << ".  Expected = " << Th1CycleCount << endl;
	    }
	}

	// ==============================================================
	// ScanPat9  - eight scan buses used.
	// ==============================================================

	PinML pins = RunTime.GetActivePatternSetup().GetPatternPins();
        DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT);


	//  Scan Test
	std::cout << "Start of ScanPat9" << std::endl;

        resultsM = DIGITAL.TestPattern(StringS("ThScan9"), false, TM_PASS);
        const char* brName9 = "ThScan9";
        Breakpoint(brName9);
	CHECK(resultsM == TM_PASS);
	if (resultsM != TM_PASS) {
	    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
		cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultsM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultsM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS" << endl;
	    }
	}
	if (onTester) {
	    int ThScanCycleCount9 = has32M() ? 190: 193;
	    int32 cycleCount9 = instrMgr->getTotalCycleCount();
	    CHECK(cycleCount9 == ThScanCycleCount9);
	    if (cycleCount9 != ThScanCycleCount9) {
		cout << "Normal burst (TestPattern) cycle count = " << cycleCount9;
		cout << ".  Expected = " << ThScanCycleCount9 << endl;
	    }
	}


	// ==============================================================
	// Parallel Capture
	// ==============================================================

	std::cout << "Start of ParallelCapture" << std::endl;
	PinML par_capt_pins ("P27+P28+P29+P30+P31");

	DIGITAL.SetTimeout(2);
	DIGITAL.ClearAllSends();
	DIGITAL.ClearAllCaptures();

        MaxWords = 16;
	DIGITAL.DefineParallelCapture (par_capt_pins, "ParCapt", MaxWords);

	DIGITAL.StartCapture ("ParCapt");

	resultsM = DIGITAL.TestPattern(StringS("ThDSP3"), false, TM_PASS);
	CHECK(resultsM == TM_PASS);
	if (resultsM != TM_PASS) {
	    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
		cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultsM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultsM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS" << endl;
	    }
	}

	BoolM TimeoutStatus = DIGITAL.WaitForCapture ("ParCapt");

	TimeoutStatus = DIGITAL.WaitForCapture ("ParCapt");
	if (TimeoutStatus.AnyEqual(true))
	{
	    // The capture did not complete on one site at least.
	    cout << "capture didn't finish." << endl;
	}


	UnsignedM1D Capture;
	UnsignedM1D MySimCapture(MaxWords);
	for(int i = 0; i< MaxWords; i++) 
	    {
		MySimCapture.SetValue(i,0);
	    }
	MySimCapture.SetValue(1,0x11);
	MySimCapture.SetValue(2,0x2);
	MySimCapture.SetValue(3,0x13);
	MySimCapture.SetValue(4,0x4);
	MySimCapture.SetValue(5,0x15);
	MySimCapture.SetValue(6,0x6);
	MySimCapture.SetValue(7,0x17);
	
	DIGITAL.ReadCapture ("ParCapt", Capture, MySimCapture);

	UnsignedM WordCount;
	DIGITAL.ReadCaptureWordCount ("ParCapt", WordCount, 16);
	CHECK(WordCount == 16);
	for(int i = 0; i< 16; i++) 
	{
	    //std::cout << "Capture[" << i << "] = " << Capture[i] << ", MySimCapture[" << i << "] = " << MySimCapture[i] << std::endl;
	    CHECK(Capture[i] == MySimCapture[i]);
	}

	UnsignedM Offset = 3;
	UnsignedS WordCountS = 25;
	MySimCapture.SetValue(0,0x13);
	MySimCapture.SetValue(1,0x4);
	MySimCapture.SetValue(2,0x15);
	MySimCapture.SetValue(3,0x6);
	MySimCapture.SetValue(4,0x17);
	MySimCapture.SetValue(5,0x0);

        DIGITAL.ReadCapture ("ParCapt", Offset, WordCountS, Capture, MySimCapture);

	for(int i = 0; i< 6; i++) 
	{
	    //std::cout << "Capture[" << i << "] = " << Capture[i] << ", MySimCapture[" << i << "] = " << MySimCapture[i] << std::endl;
	    CHECK(Capture[i] == MySimCapture[i]);
	}

	// Now, run the test again without starting the capture, the test should fail because pins in the capture reference are not masked now.
	resultsM = DIGITAL.TestPattern(StringS("ThDSP3"), false, TM_FAIL);
	CHECK(resultsM == TM_FAIL);
	if (resultsM != TM_FAIL) {
	    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
		cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultsM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultsM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_FAIL" << endl;
	    }
	}


	Breakpoint("AfterParallelCapture");


	    
	// ==============================================================
	// ScapPat7,  one scan bus used.
	// ==============================================================


	//  Scan Test
	std::cout << "Executing ScanPat7" << std::endl;
     
        resultsM = DIGITAL.TestPattern(StringS("ThScan7"), false, TM_PASS);
        const char* brName7 = "ThScan7";
        Breakpoint(brName7);
	CHECK(resultsM == TM_PASS);
	if (resultsM != TM_PASS) {
	    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
		cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultsM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultsM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS" << endl;
	    }
	}
	if (onTester) {
	    int ThScanCycleCount7 = has32M() ? 268: 271;
	    int32 cycleCount7 = instrMgr->getTotalCycleCount();
	    CHECK(cycleCount7 == ThScanCycleCount7);
	    if (cycleCount7 != ThScanCycleCount7) {
		cout << "Normal burst (TestPattern) cycle count = " << cycleCount7;
		cout << ".  Expected = " << ThScanCycleCount7 << endl;
	    }
	}


	// ==============================================================
	// Serial Send only
	// ==============================================================

	PinML ser_send_pin ("P05");
	PinML ser_capt_pins ("P05");

	DIGITAL.SetTimeout(2);
	DIGITAL.ClearAllSends();
	DIGITAL.ClearAllCaptures();
	std::cout << "Executing Serial Send Only" << std::endl;

	// DEFINE
	UnsignedS SendMaxWords = 8;
	UnsignedS WordSize = 8;
	DIGITAL.DefineSerialSend(ser_send_pin, "ser_send", "serial_send_ref", SendMaxWords, WordSize, WORD_MSB_FIRST);

	//LOAD
	UnsignedM1D dataB(8);
	for(int i = 0; i< 8; i++) { 
	    dataB.SetValue(i,i);
	}

	DIGITAL.LoadSend ("ser_send", dataB);

	//START
	StringS1D DSPNames(1);
	DSPNames = "ser_send";
	DIGITAL.StartSend (DSPNames);

	resultsM = DIGITAL.TestPattern(StringS("ThDSP5"), false, TM_PASS);
	if (resultsM != TM_PASS) {
	    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
		cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultsM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultsM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS" << endl;
	    }
	}
	Breakpoint("AfterSerialSendOnly");


	// ==============================================================
	// ThScan5
	// ==============================================================

	std::cout << "Executing ScanPat5" << std::endl;
     
        resultsM = DIGITAL.TestPattern(StringS("ThScan5"), false, TM_PASS);
        const char* brName5 = "ThScan5";
        Breakpoint(brName5);
	CHECK(resultsM == TM_PASS);
	if (resultsM != TM_PASS) {
	    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
		cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultsM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultsM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS" << endl;
	    }
	}
	if (onTester) {
	    int32 ThScanCycleCount5 = has32M() ? 20028: 20031;
	    int32 cycleCount5 = instrMgr->getTotalCycleCount();
	    CHECK(cycleCount5 == ThScanCycleCount5);
	    if (cycleCount5 != ThScanCycleCount5) {
		cout << "Normal burst (TestPattern) cycle count = " << cycleCount5;
		cout << ".  Expected = " << ThScanCycleCount5 << endl;
	    }
	}


	// ==============================================================
	// Serial And Capture only
	// ==============================================================

        cout << "  Executing SerialSend and Capture)" << endl;

	PinML ser_send1_pin ("P05");
	PinML ser_send2_pin ("P08");
	PinML ser_send3_pin ("P09");

	PinML ser_capt1_pins ("P21");
	PinML ser_capt2_pins ("P24");
	PinML ser_capt3_pins ("P25");

	DIGITAL.SetTimeout(2);
	DIGITAL.ClearAllSends();
	DIGITAL.ClearAllCaptures();

	// DEFINE
	SendMaxWords = 16;
        UnsignedS CaptMaxWords = 7;
	WordSize = 8;
	DIGITAL.DefineSerialSend(ser_send1_pin, "ser_send1", "serial_send1_ref", "send_group", SendMaxWords, WordSize, WORD_MSB_FIRST);
	DIGITAL.DefineSerialSend(ser_send2_pin, "ser_send2", "serial_send1_ref", "send_group", SendMaxWords, WordSize, WORD_MSB_FIRST);
	DIGITAL.DefineSerialSend(ser_send3_pin, "ser_send3", "serial_send1_ref", "send_group", SendMaxWords, WordSize, WORD_MSB_FIRST);

	DIGITAL.DefineSerialCapture (ser_capt1_pins, "serial_capture1", "serial_capture1_ref", CaptMaxWords, WordSize, WORD_MSB_FIRST);
	DIGITAL.DefineSerialCapture (ser_capt2_pins, "serial_capture2", "serial_capture1_ref", CaptMaxWords, WordSize, WORD_MSB_FIRST);
	DIGITAL.DefineSerialCapture (ser_capt3_pins, "serial_capture3", "serial_capture1_ref", CaptMaxWords, WordSize, WORD_MSB_FIRST);

	//LOAD
	UnsignedM1D data1(SendMaxWords), data2(SendMaxWords), data3(SendMaxWords);
	for(int i = 0; i< SendMaxWords; i++) { 
	    data1.SetValue(i,i);
	    data2.SetValue(i,(unsigned int)SendMaxWords - i);
	    data3.SetValue(i,7);
	}

	DIGITAL.LoadSend ("ser_send1", data1);
	DIGITAL.LoadSend ("ser_send2", data2);
	DIGITAL.LoadSend ("ser_send3", data3);

	//START
	StringS1D DSPNames2(1);
	DSPNames2 = "ser_send1";
	DIGITAL.StartSend (DSPNames2);
	DSPNames2 = "ser_send2";
	DIGITAL.StartSend (DSPNames2);
	DSPNames2 = "ser_send3";
	DIGITAL.StartSend (DSPNames2);

	DSPNames2.Resize(3);
	DSPNames2[0] = "serial_capture1";
	DSPNames2[1] = "serial_capture2";
	DSPNames2[2] = "serial_capture3";
	DIGITAL.StartCapture (DSPNames2);

	//EXECUTE

	resultsM = DIGITAL.TestPattern(StringS("ThDSP4"), false, TM_PASS);
	CHECK(resultsM == TM_PASS);

	TimeoutStatus = DIGITAL.WaitForCapture ("serial_capture1");

	//WAIT SERIAL CAPTURE 1
	TimeoutStatus = DIGITAL.WaitForCapture ("serial_capture1");
	if (TimeoutStatus.AnyEqual(true))
	{
	    // The capture did not complete on one site at least.
	    cout << "capture 1 didn't finish." << endl;
	}


	UnsignedM1D Capture2;
	UnsignedM1D MySimCapture2(7);
	MySimCapture2.SetValue(0,0x0);
	MySimCapture2.SetValue(1,0x1);
	MySimCapture2.SetValue(2,0x2);
	MySimCapture2.SetValue(3,0x3);
	MySimCapture2.SetValue(4,0x4);
	MySimCapture2.SetValue(5,0x5);
	MySimCapture2.SetValue(6,0xf);

	//READ SERIAL CAPTURE 1
	DIGITAL.ReadCapture ("serial_capture1", Capture2, MySimCapture2);

	DIGITAL.ReadCaptureWordCount ("serial_capture1", WordCount, 7);
	CHECK(WordCount == 7);
	for(int i = 0; i< 7; i++) 
	{
	    //std::cout << "Capture2[" << i << "] = " << Capture2[i] << ", MySimCapture2[" << i << "] = " << MySimCapture2[i] << std::endl;
	    CHECK(Capture2[i] == MySimCapture2[i]);
	}

	//WAIT SERIAL CAPTURE 2
	TimeoutStatus = DIGITAL.WaitForCapture ("serial_capture2");
	if (TimeoutStatus.AnyEqual(true))
	{
	    // The capture did not complete on one site at least.
	    cout << "capture 2 didn't finish." << endl;
	}

	MySimCapture2.SetValue(0,0x10);
	MySimCapture2.SetValue(1,0xf);
	MySimCapture2.SetValue(2,0xe);
	MySimCapture2.SetValue(3,0xd);
	MySimCapture2.SetValue(4,0xc);
	MySimCapture2.SetValue(5,0xb);
	MySimCapture2.SetValue(6,0x1);

	//READ SERIAL CAPTURE 2
	DIGITAL.ReadCapture ("serial_capture2", Capture2, MySimCapture2);

	DIGITAL.ReadCaptureWordCount ("serial_capture2", WordCount, 7);
	CHECK(WordCount == 7);
	for(int i = 0; i< 7; i++) 
	{
	    //std::cout << "Capture2[" << i << "] = " << Capture2[i] << ", MySimCapture2[" << i << "] = " << MySimCapture2[i] << std::endl;
	    CHECK(Capture2[i] == MySimCapture2[i]);
	}

	//WAIT SERIAL CAPTURE 3
	TimeoutStatus = DIGITAL.WaitForCapture ("serial_capture3");
	if (TimeoutStatus.AnyEqual(true))
	{
	    // The capture did not complete on one site at least.
	    cout << "capture 3 didn't finish." << endl;
	}

	MySimCapture2.SetValue(0,0x7);
	MySimCapture2.SetValue(1,0x7);
	MySimCapture2.SetValue(2,0x7);
	MySimCapture2.SetValue(3,0x7);
	MySimCapture2.SetValue(4,0x7);
	MySimCapture2.SetValue(5,0x7);
	MySimCapture2.SetValue(6,0x7);

	//READ SERIAL CAPTURE 3
	DIGITAL.ReadCapture ("serial_capture3", Capture2, MySimCapture2);

	DIGITAL.ReadCaptureWordCount ("serial_capture3", WordCount, 7);
	CHECK(WordCount == 7);
	for(int i = 0; i< 7; i++) 
	{
	    //std::cout << "Capture2[" << i << "] = " << Capture2[i] << ", MySimCapture2[" << i << "] = " << MySimCapture2[i] << std::endl;
	    CHECK(Capture2[i] == MySimCapture2[i]);
	}

    }




    std::cout << "=========================================" << std::endl;
    std::cout << "END of PHXScanDSPTestMixed" << std::endl;
    std::cout << "=========================================" << std::endl;
}

