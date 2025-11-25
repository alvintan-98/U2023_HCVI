////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation  2009
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Kui Gong
// Module:      DMDTestDSPLib.cpp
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

void Breakpoint (const char* BPName)
{
    if (RunTime.BreakpointActive(BPName)) 
    {
        StringS UserStr = "At Breakpoint: ";
        UserStr += BPName;
        RunTime.Breakpoint(BPName, UserStr);
    }
}

// ***************************************************************************** 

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

UTL_DRIVER_MANAGER *dvrMgr = UTL_DRIVER_MANAGER::GetDriverManager();
bool isSim() {
    static bool isSim = dvrMgr->isSimulator();
    return isSim;
}

bool isEUT()
{
    static bool val = UTL::SYS.GetProgramFileName().Length() == 0;
    return val;
}



// ***************************************************************************** *************************

TEST(DMDDSPTest_SimpleLoopbackFTest)
{
    std::cout << "===========================================" << std::endl;
    std::cout << "Start of DMDDSPTest_SimpleLoopbackFTest" << std::endl;
    std::cout << "===========================================" << std::endl;
    bool onTester = evc_RunTime::ConnectedToTester();

    UnitTestSetupObjects setupObjects("SubFlow_OnStart_0_0__0", "MaskCom", "pwt_levels1", "DigSetup");
    CHECK(setupObjects.Valid());
    if(!setupObjects.Valid()) {
        return;
    }

    DIGITAL.Connect("AllPins", DIGITAL_DCL_TO_DUT);
    {
	const int32 Th1CycleCount = has32M() ? 84: 87;
	DIGITAL.SetTimeout(2);
	DIGITAL.ClearAllSends();
	DIGITAL.ClearAllCaptures();

	TMResultM resultsM;

	CSCInstrumentManager* instrMgr = CSCInstrumentManager::getIMInstance();

	resultsM = DIGITAL.TestPattern(StringS("Th1"), false, TM_PASS);
	CHECK(resultsM == TM_PASS);
	if (resultsM != TM_PASS) {
	    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
		cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultsM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultsM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS" << endl;
	    }
	}
	Breakpoint("AfterSimpleFunc");
	if (onTester) {
	    int32 cycleCount = instrMgr->getTotalCycleCount();
	    CHECK(cycleCount == Th1CycleCount);
	    if (cycleCount != Th1CycleCount) {
		cout << "Normal burst (TestPattern) cycle count = " << cycleCount;
		cout << ".  Expected = " << Th1CycleCount << endl;
	    }
	}
    }
    DIGITAL.Disconnect("AllPins", DIGITAL_DCL_TO_DUT);

    std::cout << "=========================================" << std::endl;
    std::cout << "END of DMDDSPTest_SimpleLoopbackFTest" << std::endl;
    std::cout << "=========================================" << std::endl;
}

TEST(DMDDSPTest_ParallelSend)
{
    std::cout << "===========================================" << std::endl;
    std::cout << "Start of DMDDSPTest_ParallelSend" << std::endl;
    std::cout << "===========================================" << std::endl;
    bool onTester = evc_RunTime::ConnectedToTester();

    UnitTestSetupObjects setupObjects("SubFlow_OnStart_0_0__0", "MaskCom", "pwt_levels1", "DigSetup");
    CHECK(setupObjects.Valid());
    if(!setupObjects.Valid()) {
        return;
    }
    DIGITAL.Connect("AllPins", DIGITAL_DCL_TO_DUT);
    {
	const int32 Th2CycleCount = has32M() ? 172: 175;
	DIGITAL.SetTimeout(2);
	DIGITAL.ClearAllSends();
	DIGITAL.ClearAllCaptures();

	TMResultM resultsM;

	CSCInstrumentManager* instrMgr = CSCInstrumentManager::getIMInstance();


	UTL::PinML refPins;
	UTL_ReferenceType reftype = UTLPatternSupport::GetPinReferenceInfo("par_send1_ref", refPins);
	CHECK(reftype == UTL_PAT_REF_DSPSend);
	PinML par_send_pins ("P0011+P0012+P0013+P0014+P0015");
	CHECK(refPins >= par_send_pins);

	DIGITAL.ClearAllSends();
	UnsignedS MaxWords = 100;
	DIGITAL.DefineParallelSend(par_send_pins, "par_send1", "par_send1_ref", MaxWords);

	UnsignedM1D data(128);
	for(int i = 0; i< 128; i++) data.SetValue(i,i);

	DIGITAL.LoadSend ("par_send1", data);

	DIGITAL.StartSend ("par_send1");

        ////////////////////////////////////////////////////
        //* Added for SPR153575, just to prove           *//
        //* that calling ConnectSyncRefs() after         *//
        //* StartSend() does not affect/clear DSP setup. *//
        //* Not needed for DSP test.                     *//
        DIGITAL.ConnectSyncRefs(StringS("Th2"));
        ////////////////////////////////////////////////////

	resultsM = DIGITAL.TestPattern(StringS("Th2"), false, TM_PASS);
	CHECK(resultsM == TM_PASS);
	if (resultsM != TM_PASS) {
	    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
		cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultsM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultsM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS" << endl;
	    }
	}
        Breakpoint("AfterParallelSend");
	if (onTester) {
	    int32 cycleCount = instrMgr->getTotalCycleCount();
	    CHECK(cycleCount == Th2CycleCount);
	    if (cycleCount != Th2CycleCount) {
		cout << "Normal burst (TestPattern) cycle count = " << cycleCount;
		cout << ".  Expected = " << Th2CycleCount << endl;
	    }
	}
    }
    DIGITAL.Disconnect("AllPins", DIGITAL_DCL_TO_DUT);
    std::cout << "=========================================" << std::endl;
    std::cout << "END of DMDDSPTest_ParallelSend" << std::endl;
    std::cout << "=========================================" << std::endl;
}

TEST(DMDDSPTest_ParallelCapture)
{
    std::cout << "===========================================" << std::endl;
    std::cout << "Start of DMDDSPTest_ParallelCapture" << std::endl;
    std::cout << "===========================================" << std::endl;

    UnitTestSetupObjects setupObjects("SubFlow_OnStart_0_0__0", "MaskCom", "pwt_levels1", "DigSetup");
    CHECK(setupObjects.Valid());
    if(!setupObjects.Valid()) {
        return;
    }
    DIGITAL.Connect("AllPins", DIGITAL_DCL_TO_DUT);
    {
	UTL::PinML refPins;
	UTL_ReferenceType reftype = UTLPatternSupport::GetPinReferenceInfo("ParCapt", refPins);
	CHECK(reftype == UTL_PAT_REF_Capture);
	PinML par_capt_pins ("P0027+P0028+P0029+P0030+P0031");
	CHECK(refPins >= par_capt_pins);
        

	DIGITAL.SetTimeout(2);
	DIGITAL.ClearAllSends();
	DIGITAL.ClearAllCaptures();

        UnsignedS MaxWords = 16;
	DIGITAL.DefineParallelCapture (par_capt_pins, "ParCapt", MaxWords);

	DIGITAL.StartCapture ("ParCapt");

	TMResultM resultsM = DIGITAL.TestPattern(StringS("Th3"), false, TM_PASS);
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

	DIGITAL.StartCapture ("ParCapt");

	        Breakpoint("AfterParallelCapture_2"); // CSCERROR: Fail site mismatched, make sure the cscTester->VFM()->acquireFailStatus() is invoked first 

	resultsM = DIGITAL.TestPattern(StringS("Th3"), false, TM_PASS);

	CHECK(resultsM == TM_PASS);
	if (resultsM != TM_PASS) {
	    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
		cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultsM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultsM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS" << endl;
	    }
	}

	TimeoutStatus = DIGITAL.WaitForCapture ("ParCapt");

	if (TimeoutStatus.AnyEqual(true))
	{
	    // The capture did not complete on one site at least.
	    cout << "capture didn't finish." << endl;
	}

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

	DIGITAL.ReadCaptureWordCount ("ParCapt", WordCount, 16);

	CHECK(WordCount == 16);
	for(int i = 0; i< 16; i++) 
	{
	    //std::cout << "Capture[" << i << "] = " << Capture[i] << ", MySimCapture[" << i << "] = " << MySimCapture[i] << std::endl;
	    CHECK(Capture[i] == MySimCapture[i]);
	}

	Offset = 3;
	WordCountS = 25;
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
	resultsM = DIGITAL.TestPattern(StringS("Th3"), false, TM_FAIL);
	CHECK(resultsM == TM_FAIL);
	if (resultsM != TM_FAIL) {
	    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
		cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultsM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultsM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_FAIL" << endl;
	    }
	}
    }
    Breakpoint("AfterParallelCapture");
    DIGITAL.Disconnect("AllPins", DIGITAL_DCL_TO_DUT);
    std::cout << "=========================================" << std::endl;
    std::cout << "END of DMDDSPTest_ParallelCapture" << std::endl;
    std::cout << "=========================================" << std::endl;
}

TEST(DMDDSPTest_ParallelSendGroup)
{
    std::cout << "===========================================" << std::endl;
    std::cout << "Start of DMDDSPTest_ParallelSendGroup" << std::endl;
    std::cout << "===========================================" << std::endl;
    bool onTester = evc_RunTime::ConnectedToTester();

    UnitTestSetupObjects setupObjects("SubFlow_OnStart_0_0__0", "MaskCom", "pwt_levels1", "DigSetup");
    CHECK(setupObjects.Valid());
    if(!setupObjects.Valid()) {
        return;
    }
    DIGITAL.Connect("AllPins", DIGITAL_DCL_TO_DUT);
    {
	const int32 Th2CycleCount = has32M() ? 172: 175;
	DIGITAL.SetTimeout(2);
	DIGITAL.ClearAllSends();
	DIGITAL.ClearAllCaptures();

	TMResultM resultsM;

	CSCInstrumentManager* instrMgr = CSCInstrumentManager::getIMInstance();

	PinML par_send1_pins ("P0011");
	PinML par_send2_pins ("P0012+P0013");
	PinML par_send3_pins ("P0014+P0015");

	DIGITAL.ClearAllSends();

	UnsignedS MaxWords = 100;
	DIGITAL.DefineParallelSend(par_send3_pins, "par_send3", "par_send1_ref", "send_group", MaxWords);
	DIGITAL.DefineParallelSend(par_send1_pins, "par_send1", "par_send1_ref", "send_group", MaxWords);
	DIGITAL.DefineParallelSend(par_send2_pins, "par_send2", "par_send1_ref", "send_group", MaxWords);

	UnsignedM1D data1(128);
	UnsignedM1D data2(128);
	UnsignedM1D data3(128);
	for(int i = 0; i< 128; i++) {
	    data1.SetValue(i,i >> 4);
	    data2.SetValue(i,i >> 2);
	    data3.SetValue(i,i);
	}

	DIGITAL.LoadSend ("par_send2", data2);
	DIGITAL.LoadSend ("par_send3", data3);
	DIGITAL.LoadSend ("par_send1", data1);

	DIGITAL.StartSend ("par_send3");

	resultsM = DIGITAL.TestPattern(StringS("Th2"), false, TM_PASS);
	CHECK(resultsM == TM_PASS);
	if (resultsM != TM_PASS) {
	    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
		cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultsM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultsM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS" << endl;
	    }
	}
        Breakpoint("AfterParallelSendGroup");
	if (onTester) {
	    int32 cycleCount = instrMgr->getTotalCycleCount();
	    CHECK(cycleCount == Th2CycleCount);
	    if (cycleCount != Th2CycleCount) {
		cout << "Normal burst (TestPattern) cycle count = " << cycleCount;
		cout << ".  Expected = " << Th2CycleCount << endl;
	    }
	}
    }
    DIGITAL.Disconnect("AllPins", DIGITAL_DCL_TO_DUT);
    std::cout << "=========================================" << std::endl;
    std::cout << "END of DMDDSPTest_ParallelSendGroup" << std::endl;
    std::cout << "=========================================" << std::endl;
}

TEST(DMDDSPTest_SerialSendAndCapture)
{
    std::cout << "===========================================" << std::endl;
    std::cout << "Start of DMDDSPTest_SerialSendAndCapture" << std::endl;
    std::cout << "===========================================" << std::endl;

    UnitTestSetupObjects setupObjects("SubFlow_OnStart_0_0__0", "MaskCom", "pwt_levels1", "DigSetup");
    CHECK(setupObjects.Valid());
    if(!setupObjects.Valid()) {
        return;
    }
    DIGITAL.Connect("AllPins", DIGITAL_DCL_TO_DUT);
    {
	PinML ser_send1_pin ("P0005");
	PinML ser_send2_pin ("P0008");
	PinML ser_send3_pin ("P0009");

	PinML ser_capt1_pins ("P0021");
	PinML ser_capt2_pins ("P0024");
	PinML ser_capt3_pins ("P0025");

	UTL::PinML refPins;
	UTL_ReferenceType reftype = UTLPatternSupport::GetPinReferenceInfo("serial_send1_ref", refPins);
	CHECK(reftype == UTL_PAT_REF_DSPSend);
	PinML serial_send1_ref_pins  ("P0005+P0006+P0007+P0008+P0009");
	CHECK(refPins == serial_send1_ref_pins);

	reftype = UTLPatternSupport::GetPinReferenceInfo("serial_capture1_ref", refPins);
	CHECK(reftype == UTL_PAT_REF_Capture);
	PinML serial_capture1_ref_ref_pins("P0021+P0022+P0023+P0024+P0025");
	CHECK(refPins == serial_capture1_ref_ref_pins);


	DIGITAL.SetTimeout(2);
	DIGITAL.ClearAllSends();
	DIGITAL.ClearAllCaptures();

	// DEFINE
	UnsignedS SendMaxWords = 16*2341; 
        UnsignedS CaptMaxWords = 7*2341; // make it greater than 16384, thus requirs two DMA read to get all the capture data
	UnsignedS WordSize = 8;
	DIGITAL.DefineSerialSend(ser_send1_pin, "ser_send1", "serial_send1_ref", "send_group", SendMaxWords, WordSize, WORD_MSB_FIRST);
	DIGITAL.DefineSerialSend(ser_send2_pin, "ser_send2", "serial_send1_ref", "send_group", SendMaxWords, WordSize, WORD_MSB_FIRST);
	DIGITAL.DefineSerialSend(ser_send3_pin, "ser_send3", "serial_send1_ref", "send_group", SendMaxWords, WordSize, WORD_MSB_FIRST);

	DIGITAL.DefineSerialCapture (ser_capt1_pins, "serial_capture1", "serial_capture1_ref", CaptMaxWords, WordSize, WORD_MSB_FIRST);
	DIGITAL.DefineSerialCapture (ser_capt2_pins, "serial_capture2", "serial_capture1_ref", CaptMaxWords, WordSize, WORD_MSB_FIRST);
	DIGITAL.DefineSerialCapture (ser_capt3_pins, "serial_capture3", "serial_capture1_ref", CaptMaxWords, WordSize, WORD_MSB_FIRST);

	//LOAD
	UnsignedM1D data1(SendMaxWords), data2(SendMaxWords), data3(SendMaxWords);
	for(unsigned int i = 0; i< SendMaxWords; i++) { 
	    data1.SetValue(i,i);
	    data2.SetValue(i,(unsigned int)SendMaxWords - i);
	    data3.SetValue(i,7);
	}

	DIGITAL.LoadSend ("ser_send1", data1);
	DIGITAL.LoadSend ("ser_send2", data2);
	DIGITAL.LoadSend ("ser_send3", data3);

	//START
	StringS1D DSPNames(1);
	DSPNames = "ser_send1";
	DIGITAL.StartSend (DSPNames);
	DSPNames = "ser_send2";
	DIGITAL.StartSend (DSPNames);
	DSPNames = "ser_send3";
	DIGITAL.StartSend (DSPNames);

	DSPNames.Resize(3);
	DSPNames[0] = "serial_capture1";
	DSPNames[1] = "serial_capture2";
	DSPNames[2] = "serial_capture3";
	DIGITAL.StartCapture (DSPNames);

	//EXECUTE

	TMResultM resultsM;
	resultsM = DIGITAL.TestPattern(StringS("Th4"), false, TM_PASS);
	CHECK(resultsM == TM_PASS);

	BoolM TimeoutStatus = DIGITAL.WaitForCapture ("serial_capture1");

	//WAIT SERIAL CAPTURE 1
	TimeoutStatus = DIGITAL.WaitForCapture ("serial_capture1");
	if (TimeoutStatus.AnyEqual(true))
	{
	    // The capture did not complete on one site at least.
	    cout << "capture 1 didn't finish." << endl;
	}

	UnsignedM1D Capture;
	UnsignedM1D MySimCapture(7);
	MySimCapture.SetValue(0,0x0);
	MySimCapture.SetValue(1,0x1);
	MySimCapture.SetValue(2,0x2);
	MySimCapture.SetValue(3,0x3);
	MySimCapture.SetValue(4,0x4);
	MySimCapture.SetValue(5,0x5);
	MySimCapture.SetValue(6,0xf);

	//READ SERIAL CAPTURE 1
	DIGITAL.ReadCapture ("serial_capture1", Capture, MySimCapture);

	UnsignedM WordCount;
	DIGITAL.ReadCaptureWordCount ("serial_capture1", WordCount, 16387);
	CHECK(WordCount == 16387);
	for(int i = 0; i< 7; i++) 
	{
	    //std::cout << "Capture[" << i << "] = " << Capture[i] << ", MySimCapture[" << i << "] = " << MySimCapture[i] << std::endl;
	    CHECK(Capture[i] == MySimCapture[i]);
	}

	//WAIT SERIAL CAPTURE 2
	TimeoutStatus = DIGITAL.WaitForCapture ("serial_capture2");
	if (TimeoutStatus.AnyEqual(true))
	{
	    // The capture did not complete on one site at least.
	    cout << "capture 2 didn't finish." << endl;
	}

	MySimCapture.SetValue(0,0x10);
	MySimCapture.SetValue(1,0xf);
	MySimCapture.SetValue(2,0xe);
	MySimCapture.SetValue(3,0xd);
	MySimCapture.SetValue(4,0xc);
	MySimCapture.SetValue(5,0xb);
	MySimCapture.SetValue(6,0x1);

	//READ SERIAL CAPTURE 2
	DIGITAL.ReadCapture ("serial_capture2", Capture, MySimCapture);

	DIGITAL.ReadCaptureWordCount ("serial_capture2", WordCount, 16387);
	CHECK(WordCount == 16387);
	for(int i = 16380, j = 0; i< 16387; i++, j++) 
	{
	    //std::cout << "Capture[" << i << "] = " << Capture[i] << ", MySimCapture[" << i << "] = " << MySimCapture[i] << std::endl;
	    if (!isSim()) CHECK(Capture[i] == MySimCapture[j]);
	}

	DIGITAL.ReadCapture ("serial_capture2", 16380, 7, Capture, MySimCapture);
	for(int i = 0; i< 7; i++)
	{
	    //std::cout << "Capture[" << i << "] = " << Capture[i] << ", MySimCapture[" << i << "] = " << MySimCapture[i] << std::endl;
		CHECK(Capture[i] == MySimCapture[i]);
	}

	//WAIT SERIAL CAPTURE 3
	TimeoutStatus = DIGITAL.WaitForCapture ("serial_capture3");
	if (TimeoutStatus.AnyEqual(true))
	{
	    // The capture did not complete on one site at least.
	    cout << "capture 3 didn't finish." << endl;
	}

	MySimCapture.SetValue(0,0x7);
	MySimCapture.SetValue(1,0x7);
	MySimCapture.SetValue(2,0x7);
	MySimCapture.SetValue(3,0x7);
	MySimCapture.SetValue(4,0x7);
	MySimCapture.SetValue(5,0x7);
	MySimCapture.SetValue(6,0x7);

	//READ SERIAL CAPTURE 3
	DIGITAL.ReadCapture ("serial_capture3", Capture, MySimCapture);

	DIGITAL.ReadCaptureWordCount ("serial_capture3", WordCount, 16387);
	CHECK(WordCount == 16387);
	for(int i = 0; i< 7; i++) 
	{
	    //std::cout << "Capture[" << i << "] = " << Capture[i] << ", MySimCapture[" << i << "] = " << MySimCapture[i] << std::endl;
	    CHECK(Capture[i] == MySimCapture[i]);
	}
	}
	/*
	std::cout << "Capture[0] = 0x" << std::hex << Capture[0] << std::dec << std::endl;
	std::cout << "Capture[1] = 0x" << std::hex << Capture[1] << std::dec << std::endl;
	std::cout << "Capture[2] = 0x" << std::hex << Capture[2] << std::dec << std::endl;
	std::cout << "Capture[3] = 0x" << std::hex << Capture[3] << std::dec << std::endl;
	std::cout << "Capture[4] = 0x" << std::hex << Capture[4] << std::dec << std::endl;
	std::cout << "Capture[5] = 0x" << std::hex << Capture[5] << std::dec << std::endl;
	std::cout << "Capture[6] = 0x" << std::hex << Capture[6] << std::dec << std::endl;
	*/
    std::cout << "=========================================" << std::endl;
    std::cout << "END of DMDDSPTest_SerialSendAndCapture" << std::endl;
    std::cout << "=========================================" << std::endl;
    Breakpoint("AfterSerialSendCapture");
    DIGITAL.Disconnect("AllPins", DIGITAL_DCL_TO_DUT);
}

// make sure that it is OK to not to start DSP references in the pattern
TEST(DMDDSPTest_UnderStart)
{
    std::cout << "===========================================" << std::endl;
    std::cout << "Start of DMDDSPTest_UnderStart" << std::endl;
    std::cout << "===========================================" << std::endl;

    UnitTestSetupObjects setupObjects("SubFlow_OnStart_0_0__0", "MaskCom", "pwt_levels1", "DigSetup");
    CHECK(setupObjects.Valid());
    if(!setupObjects.Valid()) {
        return;
    }
    DIGITAL.Connect("AllPins", DIGITAL_DCL_TO_DUT);
    {
	PinML ser_send1_pin ("P0005");
	PinML ser_send2_pin ("P0008");
	PinML ser_send3_pin ("P0009");

	PinML ser_capt1_pins ("P0021");
	PinML ser_capt2_pins ("P0024");
	PinML ser_capt3_pins ("P0025");

	DIGITAL.SetTimeout(2);
	DIGITAL.ClearAllSends();
	DIGITAL.ClearAllCaptures();

	// DEFINE
	UnsignedS SendMaxWords = 8;
        UnsignedS CaptMaxWords = 7;
	UnsignedS WordSize = 8;
	DIGITAL.DefineSerialSend(ser_send1_pin, "ser_send1", "serial_send1_ref", "send_group", SendMaxWords, WordSize, WORD_MSB_FIRST);
	DIGITAL.DefineSerialSend(ser_send2_pin, "ser_send2", "serial_send1_ref", "send_group", SendMaxWords, WordSize, WORD_MSB_FIRST);
	DIGITAL.DefineSerialSend(ser_send3_pin, "ser_send3", "serial_send1_ref", "send_group", SendMaxWords, WordSize, WORD_MSB_FIRST);

	DIGITAL.DefineSerialCapture (ser_capt1_pins, "serial_capture1", "serial_capture1_ref", CaptMaxWords, WordSize, WORD_MSB_FIRST);
	DIGITAL.DefineSerialCapture (ser_capt2_pins, "serial_capture2", "serial_capture1_ref", CaptMaxWords, WordSize, WORD_MSB_FIRST);
	DIGITAL.DefineSerialCapture (ser_capt3_pins, "serial_capture3", "serial_capture1_ref", CaptMaxWords, WordSize, WORD_MSB_FIRST);

	//LOAD
	UnsignedM1D data1(8), data2(8), data3(8);
	for(int i = 0; i< 8; i++) { 
	    data1.SetValue(i,i);
	    data2.SetValue(i,8-i);
	    data3.SetValue(i,7);
	}

	DIGITAL.LoadSend ("ser_send1", data1);
	DIGITAL.LoadSend ("ser_send2", data2);
	DIGITAL.LoadSend ("ser_send3", data3);

	//START none of the three sends, and only one of the three captures
	StringS1D DSPNames(1);
	DSPNames = "serial_capture1";
	DIGITAL.StartCapture (DSPNames);

	//EXECUTE
	DIGITAL.ExecutePattern (StringS("Th4"));

	BoolM TimeoutStatus = DIGITAL.WaitForCapture ("serial_capture1");

	//WAIT SERIAL CAPTURE 1
	TimeoutStatus = DIGITAL.WaitForCapture ("serial_capture1");
	if (TimeoutStatus.AnyEqual(true))
	{
	    // The capture did not complete on one site at least.
	    cout << "capture 1 didn't finish." << endl;
	}

	//READ SERIAL CAPTURE 1
	UnsignedM1D Capture;
	UnsignedM1D MySimCapture(7);
	MySimCapture.SetValue(0,0x0);
	MySimCapture.SetValue(1,0x0);
	MySimCapture.SetValue(2,0x0);
	MySimCapture.SetValue(3,0x0);
	MySimCapture.SetValue(4,0x0);
	MySimCapture.SetValue(5,0x0);
	MySimCapture.SetValue(6,0xff);
	DIGITAL.ReadCapture ("serial_capture1", Capture, MySimCapture);

	UnsignedM WordCount;
	DIGITAL.ReadCaptureWordCount ("serial_capture1", WordCount, 16387);
	CHECK(WordCount == 16387);
	for(int i = 0; i< 7; i++) 
	{
	    //std::cout << "Capture[" << i << "] = " << Capture[i] << ", MySimCapture[" << i << "] = " << MySimCapture[i] << std::endl;
	    CHECK(Capture[i] == MySimCapture[i]);
	}
    }
    std::cout << "=========================================" << std::endl;
    std::cout << "END of DMDDSPTest_UnderStart" << std::endl;
    std::cout << "=========================================" << std::endl;
    Breakpoint("AfterSerialSendCapture");
    DIGITAL.Disconnect("AllPins", DIGITAL_DCL_TO_DUT);
}

TEST(DMDDSPTest_SerialSendWordSizw1BitAndCapture)
{
    std::cout << "====================================================" << std::endl;
    std::cout << "Start of DMDDSPTest_SerialSendWordSize1BitAndCapture" << std::endl;
    std::cout << "====================================================" << std::endl;

    UnitTestSetupObjects setupObjects("SubFlow_OnStart_0_0__0", "MaskCom", "pwt_levels1", "DigSetup");
    CHECK(setupObjects.Valid());
    if(!setupObjects.Valid()) {
        return;
    }
    DIGITAL.Connect("AllPins", DIGITAL_DCL_TO_DUT);
    {
	PinML ser_send1_pin ("P0005");
	PinML ser_send2_pin ("P0008");
	PinML ser_send3_pin ("P0009");

	PinML ser_capt1_pins ("P0021");
	PinML ser_capt2_pins ("P0024");
	PinML ser_capt3_pins ("P0025");

	DIGITAL.SetTimeout(2);
	DIGITAL.ClearAllSends();
	DIGITAL.ClearAllCaptures();

	// DEFINE
	UnsignedS SendMaxWords = 8;
        UnsignedS CaptMaxWords = 1;
	UnsignedS SendWordSize = 1;
        UnsignedS CaptWordSize = 8;
	DIGITAL.DefineSerialSend(ser_send1_pin, "ser_send1", "serial_send1_ref", "send_group", SendMaxWords, SendWordSize, WORD_MSB_FIRST);
	DIGITAL.DefineSerialSend(ser_send2_pin, "ser_send2", "serial_send1_ref", "send_group", SendMaxWords, SendWordSize, WORD_MSB_FIRST);
	DIGITAL.DefineSerialSend(ser_send3_pin, "ser_send3", "serial_send1_ref", "send_group", SendMaxWords, SendWordSize, WORD_MSB_FIRST);

	DIGITAL.DefineSerialCapture (ser_capt1_pins, "serial_capture1", "serial_capture1_ref", CaptMaxWords, CaptWordSize, WORD_LSB_FIRST);
	DIGITAL.DefineSerialCapture (ser_capt2_pins, "serial_capture2", "serial_capture1_ref", CaptMaxWords, CaptWordSize, WORD_LSB_FIRST);
	DIGITAL.DefineSerialCapture (ser_capt3_pins, "serial_capture3", "serial_capture1_ref", CaptMaxWords, CaptWordSize, WORD_LSB_FIRST);

	//LOAD
	UnsignedM1D data1(8), data2(8), data3(8);
	data1.SetValue(0,0x0); //0xca
	data1.SetValue(1,0x1);
	data1.SetValue(2,0x0);
	data1.SetValue(3,0x1);
	data1.SetValue(4,0x0);
	data1.SetValue(5,0x0);
	data1.SetValue(6,0x1);
	data1.SetValue(7,0x1);

	data2.SetValue(0,0x1); //0x0f
	data2.SetValue(1,0x1);
	data2.SetValue(2,0x1);
	data2.SetValue(3,0x1);
	data2.SetValue(4,0x0);
	data2.SetValue(5,0x0);
	data2.SetValue(6,0x0);
	data2.SetValue(7,0x0);

	data3.SetValue(0,0x1); //0xc9
	data3.SetValue(1,0x2);
	data3.SetValue(2,0x0);
	data3.SetValue(3,0x1);
	data3.SetValue(4,0x0);
	data3.SetValue(5,0x0);
	data3.SetValue(6,0x1);
	data3.SetValue(7,0x1);

	DIGITAL.LoadSend ("ser_send1", data1);
	DIGITAL.LoadSend ("ser_send2", data2);
	DIGITAL.LoadSend ("ser_send3", data3);

	//START
	StringS1D DSPNames(1);
	DSPNames = "ser_send1";
	DIGITAL.StartSend (DSPNames);
	DSPNames = "ser_send2";
	DIGITAL.StartSend (DSPNames);
	DSPNames = "ser_send3";
	DIGITAL.StartSend (DSPNames);

	DSPNames.Resize(3);
	DSPNames[0] = "serial_capture1";
	DSPNames[1] = "serial_capture2";
	DSPNames[2] = "serial_capture3";
	DIGITAL.StartCapture (DSPNames);

	//EXECUTE
	DIGITAL.ExecutePattern (StringS("Th4"));

	BoolM TimeoutStatus = DIGITAL.WaitForCapture ("serial_capture1");

	//WAIT SERIAL CAPTURE 1
	TimeoutStatus = DIGITAL.WaitForCapture ("serial_capture1");
	if (TimeoutStatus.AnyEqual(true))
	{
	    // The capture did not complete on one site at least.
	    cout << "capture 1 didn't finish." << endl;
	}

	//READ SERIAL CAPTURE 1
	UnsignedM1D Capture;
	UnsignedM1D MySimCapture(7);
	MySimCapture.SetValue(0,0x0ca);
	DIGITAL.ReadCapture ("serial_capture1", Capture, MySimCapture);

	UnsignedM WordCount;
	DIGITAL.ReadCaptureWordCount ("serial_capture1", WordCount, 16387);
	//std::cout << "WordCount = " << WordCount <<  std::endl;
	CHECK(WordCount == 16387);
	//std::cout << "Capture[0] = " << Capture[0] <<  std::endl;
	CHECK(Capture[0] == 0xca);

	//WAIT SERIAL CAPTURE 2
	TimeoutStatus = DIGITAL.WaitForCapture ("serial_capture2");
	if (TimeoutStatus.AnyEqual(true))
	{
	    // The capture did not complete on one site at least.
	    cout << "capture 2 didn't finish." << endl;
	}

	//READ SERIAL CAPTURE 2
	MySimCapture.SetValue(0,0xf);
	DIGITAL.ReadCapture ("serial_capture2", Capture, MySimCapture);

	DIGITAL.ReadCaptureWordCount ("serial_capture2", WordCount, 16387);
	//std::cout << "WordCount = " << WordCount <<  std::endl;
	CHECK(WordCount == 16387);
	//std::cout << "Capture[0] = " << Capture[0] <<  std::endl;
	CHECK(Capture[0] == 0xf);

	//WAIT SERIAL CAPTURE 3
	TimeoutStatus = DIGITAL.WaitForCapture ("serial_capture3");
	if (TimeoutStatus.AnyEqual(true))
	{
	    // The capture did not complete on one site at least.
	    cout << "capture 3 didn't finish." << endl;
	}

	//READ SERIAL CAPTURE 3
	MySimCapture.SetValue(0,0x0c9);
	DIGITAL.ReadCapture ("serial_capture3", Capture, MySimCapture);

	DIGITAL.ReadCaptureWordCount ("serial_capture3", WordCount, 16387);
	//std::cout << "WordCount = " << WordCount <<  std::endl;
	CHECK(WordCount == 16387);
	//std::cout << "Capture[0] = " << Capture[0] <<  std::endl;
	CHECK(Capture[0] == 0xc9);
    }
    std::cout << "==================================================" << std::endl;
    std::cout << "END of DMDDSPTest_SerialSendWordSize1BitAndCapture" << std::endl;
    std::cout << "==================================================" << std::endl;
    Breakpoint("AfterSerialSendCapture");
    DIGITAL.Disconnect("AllPins", DIGITAL_DCL_TO_DUT);
}

TEST(DMDDSPTest_SerialSendWordSize128BitAndCapture)
{
    std::cout << "======================================================" << std::endl;
    std::cout << "Start of DMDDSPTest_SerialSendWordSize128BitAndCapture" << std::endl;
    std::cout << "======================================================" << std::endl;

    UnitTestSetupObjects setupObjects("SubFlow_OnStart_0_0__0", "MaskCom", "pwt_levels1", "DigSetup");
    CHECK(setupObjects.Valid());
    if(!setupObjects.Valid()) {
        return;
    }
    DIGITAL.Connect("AllPins", DIGITAL_DCL_TO_DUT);
    {
	PinML ser_send1_pin ("P0005");
	PinML ser_send2_pin ("P0008");
	PinML ser_send3_pin ("P0009");

	PinML ser_capt1_pins ("P0021");
	PinML ser_capt2_pins ("P0024");
	PinML ser_capt3_pins ("P0025");

	DIGITAL.SetTimeout(2);
	DIGITAL.ClearAllSends();
	DIGITAL.ClearAllCaptures();

	// DEFINE
	UnsignedS SendMaxWords = 1;
        UnsignedS CaptMaxWords = 7;
	UnsignedS SendWordSize = 128;
        UnsignedS CaptWordSize = 8;
	DIGITAL.DefineSerialSend(ser_send1_pin, "ser_send1", "serial_send1_ref", "send_group", SendMaxWords, SendWordSize, WORD_LSB_FIRST);
	DIGITAL.DefineSerialSend(ser_send2_pin, "ser_send2", "serial_send1_ref", "send_group", SendMaxWords, SendWordSize, WORD_LSB_FIRST);
	DIGITAL.DefineSerialSend(ser_send3_pin, "ser_send3", "serial_send1_ref", "send_group", SendMaxWords, SendWordSize, WORD_LSB_FIRST);

	DIGITAL.DefineSerialCapture (ser_capt1_pins, "serial_capture1", "serial_capture1_ref", CaptMaxWords, CaptWordSize, WORD_LSB_FIRST);
	DIGITAL.DefineSerialCapture (ser_capt2_pins, "serial_capture2", "serial_capture1_ref", CaptMaxWords, CaptWordSize, WORD_LSB_FIRST);
	DIGITAL.DefineSerialCapture (ser_capt3_pins, "serial_capture3", "serial_capture1_ref", CaptMaxWords, CaptWordSize, WORD_LSB_FIRST);

	//LOAD
	UnsignedM1D data1(4), data2(4), data3(4);
	data1.SetValue(0,0x03020100);
	data1.SetValue(1,0x07060504);
	data1.SetValue(2,0x0b0a0908);
	data1.SetValue(3,0x0f0e0d0c);

	data2.SetValue(0,0x0d0e0f10);
	data2.SetValue(1,0x090a0b0c);
	data2.SetValue(2,0x05060708);
	data2.SetValue(3,0x01020304);

	data3.SetValue(0,0x07070707);
	data3.SetValue(1,0x07070707);
	data3.SetValue(2,0x07070707);
	data3.SetValue(3,0x07070707);

	DIGITAL.LoadSend ("ser_send1", data1);
	DIGITAL.LoadSend ("ser_send2", data2);
	DIGITAL.LoadSend ("ser_send3", data3);

	//START
	StringS1D DSPNames(1);
	DSPNames = "ser_send1";
	DIGITAL.StartSend (DSPNames);
	DSPNames = "ser_send2";
	DIGITAL.StartSend (DSPNames);
	DSPNames = "ser_send3";
	DIGITAL.StartSend (DSPNames);

	DSPNames.Resize(3);
	DSPNames[0] = "serial_capture1";
	DSPNames[1] = "serial_capture2";
	DSPNames[2] = "serial_capture3";
	DIGITAL.StartCapture (DSPNames);

	//EXECUTE
	DIGITAL.ExecutePattern (StringS("Th4"));

	BoolM TimeoutStatus = DIGITAL.WaitForCapture ("serial_capture1");

	//WAIT SERIAL CAPTURE 1
	TimeoutStatus = DIGITAL.WaitForCapture ("serial_capture1");
	if (TimeoutStatus.AnyEqual(true))
	{
	    // The capture did not complete on one site at least.
	    cout << "capture 1 didn't finish." << endl;
	}

	//READ SERIAL CAPTURE 1
	UnsignedM1D Capture;
	UnsignedM1D MySimCapture(7);
	MySimCapture.SetValue(0,0x0);
	MySimCapture.SetValue(1,0x1);
	MySimCapture.SetValue(2,0x2);
	MySimCapture.SetValue(3,0x3);
	MySimCapture.SetValue(4,0x4);
	MySimCapture.SetValue(5,0x5);
	MySimCapture.SetValue(6,0xf);
	DIGITAL.ReadCapture ("serial_capture1", Capture, MySimCapture);

	UnsignedM WordCount;
	DIGITAL.ReadCaptureWordCount ("serial_capture1", WordCount, 16387);
	CHECK(WordCount == 16387);
	for(int i = 0; i< 7; i++) 
	{
	    //std::cout << "Capture[" << i << "] = " << Capture[i] << ", MySimCapture[" << i << "] = " << MySimCapture[i] << std::endl;
	    CHECK(Capture[i] == MySimCapture[i]);
	}

	//WAIT SERIAL CAPTURE 2
	TimeoutStatus = DIGITAL.WaitForCapture ("serial_capture2");
	if (TimeoutStatus.AnyEqual(true))
	{
	    // The capture did not complete on one site at least.
	    cout << "capture 2 didn't finish." << endl;
	}

	//READ SERIAL CAPTURE 2
	MySimCapture.SetValue(0,0x10);
	MySimCapture.SetValue(1,0xf);
	MySimCapture.SetValue(2,0xe);
	MySimCapture.SetValue(3,0xd);
	MySimCapture.SetValue(4,0xc);
	MySimCapture.SetValue(5,0xb);
	MySimCapture.SetValue(6,0x1);
	DIGITAL.ReadCapture ("serial_capture2", Capture, MySimCapture);

	DIGITAL.ReadCaptureWordCount ("serial_capture2", WordCount, 16387);
	CHECK(WordCount == 16387);
	for(int i = 0; i< 7; i++) 
	{
	    //std::cout << "Capture[" << i << "] = " << Capture[i] << ", MySimCapture[" << i << "] = " << MySimCapture[i] << std::endl;
	    CHECK(Capture[i] == MySimCapture[i]);
	}

	//WAIT SERIAL CAPTURE 3
	TimeoutStatus = DIGITAL.WaitForCapture ("serial_capture3");
	if (TimeoutStatus.AnyEqual(true))
	{
	    // The capture did not complete on one site at least.
	    cout << "capture 3 didn't finish." << endl;
	}

	//READ SERIAL CAPTURE 3
	MySimCapture.SetValue(0,0x7);
	MySimCapture.SetValue(1,0x7);
	MySimCapture.SetValue(2,0x7);
	MySimCapture.SetValue(3,0x7);
	MySimCapture.SetValue(4,0x7);
	MySimCapture.SetValue(5,0x7);
	MySimCapture.SetValue(6,0x7);
	DIGITAL.ReadCapture ("serial_capture3", Capture, MySimCapture);

	DIGITAL.ReadCaptureWordCount ("serial_capture3", WordCount, 16387);
	CHECK(WordCount == 16387);
	for(int i = 0; i< 7; i++) 
	{
	    //std::cout << "Capture[" << i << "] = " << Capture[i] << ", MySimCapture[" << i << "] = " << MySimCapture[i] << std::endl;
	    CHECK(Capture[i] == MySimCapture[i]);
	}
    }
    std::cout << "====================================================" << std::endl;
    std::cout << "END of DMDDSPTest_SerialSendWordSize128BitAndCapture" << std::endl;
    std::cout << "====================================================" << std::endl;
    Breakpoint("AfterSerialSendCapture");
    DIGITAL.Disconnect("AllPins", DIGITAL_DCL_TO_DUT);
}

// P05 is sending DSP data, P21 is receiving data from P05
const TMResultM DMDTestDSP_SerialSendOnly()
{
    {
	PinML ser_send_pin ("P0005");
	PinML ser_capt_pins ("P0005");

	DIGITAL.SetTimeout(2);
	DIGITAL.ClearAllSends();
	DIGITAL.ClearAllCaptures();

	// DEFINE
	UnsignedS SendMaxWords = 8;
	UnsignedS WordSize = 8;
	DIGITAL.DefineSerialSend(ser_send_pin, "ser_send", "serial_send_ref", SendMaxWords, WordSize, WORD_MSB_FIRST);

	//LOAD
	UnsignedM1D data(8);
	for(int i = 0; i< 8; i++) { 
	    data.SetValue(i,i);
	}

	DIGITAL.LoadSend ("ser_send", data);

	//START
	StringS1D DSPNames(1);
	DSPNames = "ser_send";
	DIGITAL.StartSend (DSPNames);

	TMResultM resultsM = DIGITAL.TestPattern(StringS("Th5"), false, TM_PASS);
	if (resultsM != TM_PASS) {
	    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
		cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultsM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultsM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS" << endl;
	    }
	}
	Breakpoint("AfterSerialSendOnly");
	return resultsM;
    }
    return TM_FAIL;
}

const UnsignedM1D DMDTestDSP_CaptureOnSendPin(const char *pat_name,
					      const unsigned int first_send_data,
					      const unsigned int later_send_data,
					      const UnsignedM1D &expected_capture_data)
{
    {
	PinML ser_send_pin ("P0005");
	PinML ser_capt_pins ("P0005");

	DIGITAL.SetTimeout(2);
	DIGITAL.ClearAllSends();
	DIGITAL.ClearAllCaptures();

	// DEFINE
	UnsignedS SendMaxWords = 8;
        UnsignedS CaptMaxWords = 8;
	UnsignedS WordSize = 8;
	DIGITAL.DefineSerialSend(ser_send_pin, "ser_send", "serial_send_ref", SendMaxWords, WordSize, WORD_MSB_FIRST);
	DIGITAL.DefineSerialCapture (ser_capt_pins, "serial_capture", "serial_capture_ref", CaptMaxWords, WordSize, WORD_MSB_FIRST);

	//LOAD
	UnsignedM1D data(8);
	for(int i = 0; i< 2; i++) { 
	    data.SetValue(i,first_send_data);
	}
	for(int i = 2; i< 8; i++) { 
	    data.SetValue(i,later_send_data);
	}

	DIGITAL.LoadSend ("ser_send", data);

	//START
	StringS1D DSPNames(1);
	DSPNames = "ser_send";
	DIGITAL.StartSend (DSPNames);

	DSPNames = "serial_capture";
	DIGITAL.StartCapture (DSPNames);


	//EXECUTE
	DIGITAL.ExecutePattern (StringS(pat_name));

	BoolM TimeoutStatus = DIGITAL.WaitForCapture ("serial_capture");

	//WAIT SERIAL CAPTURE 
	TimeoutStatus = DIGITAL.WaitForCapture ("serial_capture");
	if (TimeoutStatus.AnyEqual(true))
	{
	    // The capture did not complete on one site at least.
	    cout << "capture didn't finish." << endl;
	}

	//READ SERIAL CAPTURE 
	UnsignedM1D Capture;
	DIGITAL.ReadCapture ("serial_capture", Capture, expected_capture_data);
	/*
	for(int i = 0; i< 8; i++) { 
	    std::cout << "Capture[" << i << "] = " << Capture[i] << ", expected_capture_data[" << i << "] = " << expected_capture_data[i] << std::endl;
	}
	*/
	/*
	UnsignedM WordCount;
	DIGITAL.ReadCaptureWordCount ("serial_capture", WordCount, 0);
	cout << " WordCount = " << WordCount << endl;
	*/
	Breakpoint("AfterCaptureOnSendPin");
	return Capture;
    }
    return UTL_VOID;
}

const UnsignedM1D DMDTestDSP_SerialCaptureOnly(const UnsignedM1D &expected_capture_data)
{
    {
	PinML ser_capt_pins ("P0005");

	DIGITAL.SetTimeout(2);
	DIGITAL.ClearAllSends();
	DIGITAL.ClearAllCaptures();

	// DEFINE
        UnsignedS CaptMaxWords = 8;
	UnsignedS WordSize = 8;
	DIGITAL.DefineSerialCapture (ser_capt_pins, "serial_capture", "serial_capture_ref", CaptMaxWords, WordSize, WORD_MSB_FIRST);


	//START
	StringS1D DSPNames(1);

	DSPNames = "serial_capture";
	DIGITAL.StartCapture (DSPNames);


	//EXECUTE
	DIGITAL.ExecutePattern (StringS("Th9"));

	BoolM TimeoutStatus = DIGITAL.WaitForCapture ("serial_capture");

	//WAIT SERIAL CAPTURE 
	TimeoutStatus = DIGITAL.WaitForCapture ("serial_capture");
	if (TimeoutStatus.AnyEqual(true))
	{
	    // The capture did not complete on one site at least.
	    cout << "capture didn't finish." << endl;
	}

	//READ SERIAL CAPTURE 
	UnsignedM1D Capture;
	DIGITAL.ReadCapture ("serial_capture", Capture, expected_capture_data);

	/*
	for(int i = 0; i< 8; i++) { 
	    std::cout << "Capture[" << i << "] = " << Capture[i] << ", expected_capture_data[" << i << "] = " << expected_capture_data[i] << std::endl;
	}
	*/
	/*
	UnsignedM WordCount;
	DIGITAL.ReadCaptureWordCount ("serial_capture", WordCount, 0);
	cout << " WordCount = " << WordCount << endl;
	*/

	Breakpoint("AfterSerialCaptureOnly");
	return Capture;
    }
    return UTL_VOID;
}

TEST(DMDTestDSP_CaptureOnSendPin)
{
    std::cout << "===========================================" << std::endl;
    std::cout << "Start of DMDTestDSP_CaptureOnSendPin" << std::endl;
    std::cout << "===========================================" << std::endl;

    UnitTestSetupObjects setupObjects("SubFlow_OnStart_0_0__0", "MaskCom", "pwt_levels1", "DigSetup");
    CHECK(setupObjects.Valid());
    if(!setupObjects.Valid()) {
        return;
    }
    DIGITAL.Connect("AllPins", DIGITAL_DCL_TO_DUT);
    std::cout << " ---------- Th5 serial send only -------------- " << std::endl;
    TMResultM resultsM = DMDTestDSP_SerialSendOnly();
    CHECK(resultsM == TM_PASS);

    UnsignedM1D MySimCapture(8);

    std::cout << " ---------- Th9 serial capture only -------------- " << std::endl;
    MySimCapture.SetValue(0, 0x0);
    MySimCapture.SetValue(1, 0x1);
    MySimCapture.SetValue(2, 0x2);
    MySimCapture.SetValue(3, 0x3);
    MySimCapture.SetValue(4, 0xfb);
    MySimCapture.SetValue(5, 0xfa);
    MySimCapture.SetValue(6, 0xf9);
    MySimCapture.SetValue(7, 0xf8);
    UnsignedM1D Capture = DMDTestDSP_SerialCaptureOnly(MySimCapture);
    for(int i = 0; i< 8; i++) 
    {
	CHECK(Capture[i] == MySimCapture[i]);
    }

    std::cout << " ---------- Th6 shows that capture result is controlled by DSP compare data ----------" << std::endl;
    std::cout << " ----------- Th6 case 1, DSP compare data is 0 ----------- " << std::endl;
    MySimCapture.SetValue(0, 0x0); /* capture result using DSP compare data 0 */
    MySimCapture.SetValue(1, 0x1); /* capture result using DSP compare data 0 */
    MySimCapture.SetValue(2, 0x2); /* capture result using DSP compare data 0 */
    MySimCapture.SetValue(3, 0x3); /* capture result using DSP compare data 0 */
    MySimCapture.SetValue(4, 0x4); /* capture result using DSP compare data 0 */
    MySimCapture.SetValue(5, 0x5); /* capture result using DSP compare data 0 */
    MySimCapture.SetValue(6, 0x6); /* capture result using DSP compare data 0 */
    MySimCapture.SetValue(7, 0x7); /* capture result using DSP compare data 0 */
    Capture = DMDTestDSP_CaptureOnSendPin("Th6", 0/* DSP compare data*/, 0/* DSP compare data*/, MySimCapture);
    for(int i = 0; i< 8; i++) 
    {
	CHECK(Capture[i] == MySimCapture[i]);
    }

    std::cout << " ----------- Th6 case 2, DSP compare data is 1 ----------- " << std::endl;
    MySimCapture.SetValue(0, 0xff); /* capture result using DSP compare data 1 */
    MySimCapture.SetValue(1, 0xfe); /* capture result using DSP compare data 1 */
    MySimCapture.SetValue(2, 0xfd); /* capture result using DSP compare data 1 */
    MySimCapture.SetValue(3, 0xfc); /* capture result using DSP compare data 1 */
    MySimCapture.SetValue(4, 0xfb); /* capture result using DSP compare data 1 */
    MySimCapture.SetValue(5, 0xfa); /* capture result using DSP compare data 1 */
    MySimCapture.SetValue(6, 0xf9); /* capture result using DSP compare data 1 */
    MySimCapture.SetValue(7, 0xf8); /* capture result using DSP compare data 1 */
    Capture = DMDTestDSP_CaptureOnSendPin("Th6", 0xff/* DSP compare data*/, 0xff/* DSP compare data*/, MySimCapture);
    for(int i = 0; i< 8; i++) 
    {
	CHECK(Capture[i] == MySimCapture[i]);
    }

    std::cout << " ---------- Th7 shows that if the compare waveform is not data dependent, " << std::endl;
    std::cout << "            capture result is not controlled by DSP compare data ----------" << std::endl;
    MySimCapture.SetValue(0, 0x0); /* capture result using compare low */
    MySimCapture.SetValue(1, 0x1); /* capture result using compare low */
    MySimCapture.SetValue(2, 0x2); /* capture result using compare low */
    MySimCapture.SetValue(3, 0x3); /* capture result using compare low */
    MySimCapture.SetValue(4, 0x4); /* capture result using compare low */
    MySimCapture.SetValue(5, 0xfa); /* capture result using compare high */
    MySimCapture.SetValue(6, 0xf9); /* capture result using compare high */
    MySimCapture.SetValue(7, 0xf8); /* capture result using compare high */
    Capture = DMDTestDSP_CaptureOnSendPin("Th7", 0xff/* DSP compare data*/, 0/* DSP compare data*/, MySimCapture);
    for(int i = 0; i< 8; i++) 
    {
	CHECK(Capture[i] == MySimCapture[i]);
    }

    std::cout << " ---------- Th8 shows that preamble send data does not affect capture result ---------- " << std::endl;
    std::cout << " ---------- Th8 Case 1, send dat is 1 before capture -------------- " << std::endl;
    MySimCapture.SetValue(0, 0x2); /* capture result using DSP compare data 0 */
    MySimCapture.SetValue(1, 0x3); /* capture result using DSP compare data 0 */
    MySimCapture.SetValue(2, 0x4); /* capture result using DSP compare data 0 */
    MySimCapture.SetValue(3, 0x5); /* capture result using DSP compare data 0 */
    MySimCapture.SetValue(4, 0x6); /* capture result using DSP compare data 0 */
    MySimCapture.SetValue(5, 0x7); /* capture result using DSP compare data 0 */
    // DSP capture only
    MySimCapture.SetValue(6, 0x2); /* capture result using compare data 0 */
    MySimCapture.SetValue(7, 0xfc); /* capture result using compare data 1 */
    Capture = DMDTestDSP_CaptureOnSendPin("Th8", 0xff/*preamble send data*/, 0x0/* DSP compare data*/, MySimCapture);
    for(int i = 0; i< 8; i++) 
    {
	CHECK(Capture[i] == MySimCapture[i]);
    }

    MySimCapture.SetValue(0, 0xfd); /* capture result using DSP compare data 1 */
    MySimCapture.SetValue(1, 0xfc); /* capture result using DSP compare data 1 */
    MySimCapture.SetValue(2, 0xfb); /* capture result using DSP compare data 1 */
    MySimCapture.SetValue(3, 0xfa); /* capture result using DSP compare data 1 */
    MySimCapture.SetValue(4, 0xf9); /* capture result using DSP compare data 1 */
    MySimCapture.SetValue(5, 0xf8); /* capture result using DSP compare data 1 */
    // DSP capture only
    MySimCapture.SetValue(6, 0x2); /* capture result using compare data 0 */
    MySimCapture.SetValue(7, 0xfc); /* capture result using compare data 1 */
    Capture = DMDTestDSP_CaptureOnSendPin("Th8", 0xff/*send data*/, 0xff /* DSP compare data*/, MySimCapture);
    for(int i = 0; i< 8; i++) 
    {
	CHECK(Capture[i] == MySimCapture[i]);
    }

    std::cout << " ---------- Th8 Case 2, send data is 0 before capture -------------- " << std::endl;
    MySimCapture.SetValue(0, 0x2); /* capture result using DSP compare data 0 */
    MySimCapture.SetValue(1, 0x3); /* capture result using DSP compare data 0 */
    MySimCapture.SetValue(2, 0x4); /* capture result using DSP compare data 0 */
    MySimCapture.SetValue(3, 0x5); /* capture result using DSP compare data 0 */
    MySimCapture.SetValue(4, 0x6); /* capture result using DSP compare data 0 */
    MySimCapture.SetValue(5, 0x7); /* capture result using DSP compare data 0 */
    // DSP capture only
    MySimCapture.SetValue(6, 0x2); /* capture result using compare data 0 */
    MySimCapture.SetValue(7, 0xfc); /* capture result using compare data 1 */
    Capture = DMDTestDSP_CaptureOnSendPin("Th8", 0/*preamble send data*/, 0/* DSP compare data*/, MySimCapture);
    for(int i = 0; i< 8; i++) 
    {
	CHECK(Capture[i] == MySimCapture[i]);
    }

    MySimCapture.SetValue(0, 0xfd); /* capture result using DSP compare data 1 */
    MySimCapture.SetValue(1, 0xfc); /* capture result using DSP compare data 1 */
    MySimCapture.SetValue(2, 0xfb); /* capture result using DSP compare data 1 */
    MySimCapture.SetValue(3, 0xfa); /* capture result using DSP compare data 1 */
    MySimCapture.SetValue(4, 0xf9); /* capture result using DSP compare data 1 */
    MySimCapture.SetValue(5, 0xf8); /* capture result using DSP compare data 1 */
    // DSP capture only
    MySimCapture.SetValue(6, 0x2); /* capture result using compare data 0 */
    MySimCapture.SetValue(7, 0xfc); /* capture result using compare data 1 */
    Capture = DMDTestDSP_CaptureOnSendPin("Th8", 0x0/*preamble send data*/, 0xff/* DSP compare data*/, MySimCapture);
    for(int i = 0; i< 8; i++) 
    {
	CHECK(Capture[i] == MySimCapture[i]);
    }
    DIGITAL.Disconnect("AllPins", DIGITAL_DCL_TO_DUT);
    std::cout << "=========================================" << std::endl;
    std::cout << "END of DMDTestDSP_CaptureOnSendPin" << std::endl;
    std::cout << "=========================================" << std::endl;
}

// to generate DMDDSPTestHUT.err gold file
//   setenv LTX_UT_ERROR_HANDLER Learn
//   DMDDSPTestHUT.ut
//   unsetenv LTX_UT_ERROR_HANDLER
TEST(DMDDSPTest_ErrorMessage)
{
    std::cout << "====================================================" << std::endl;
    std::cout << "Start of DMD DSP Send and Capture Error Message Test" << std::endl;
    std::cout << "====================================================" << std::endl;

    UnitTestSetupObjects setupObjects("SubFlow_OnStart_0_0__0", "MaskCom", "pwt_levels1", "DigSetup");
    CHECK(setupObjects.Valid());
    if(!setupObjects.Valid()) {
        return;
    }
    DIGITAL.Connect("AllPins", DIGITAL_DCL_TO_DUT);
    {
	PinML pins("AllPins");
	PinML pins_1("P0014+P0015");
	PinML pins_2("P0011+P0013");
	PinML tooManyBus("AllPins+ErrPin");
	PinML par_cap_pins("P0028+P0030");
	PinML pins_on_2_vmcs("P0001+P0031");
	PinML ser_cap_pin("P0021");
        PinML nullPins;

	DIGITAL.ClearAllSends();

	// Testing: void DIGITAL.DefineParallelSend (Pins, Name, WordCount);
	DIGITAL.DefineParallelSend(pins_1, "par_send_1", 100);
	DIGITAL.DefineParallelSend(ser_cap_pin, "par_send_1", "par_send1_ref", 100);
	DIGITAL.DefineParallelSend(pins_1, "par_send_1", "par_send1_ref", 100);

	//Testing: void DIGITAL.DefineParallelSend (Pins, Name, SendRef, WordCount);
	DIGITAL.DefineParallelSend(pins_2, "par_send_2", "par_send1_ref", 100);

        // error: null pins
	DIGITAL.DefineParallelSend(nullPins, "nullSend", 100);

        // error: null pins
	DIGITAL.DefineSerialSend(nullPins, "nullSend", "nullSendRef", 100, 8, WORD_MSB_FIRST);

	DIGITAL.DefineParallelSend(pins_2, "par_send_2", "par_send1_ref", "SendGroup1", 100);
	UnsignedM1D data(100);
	DIGITAL.LoadSend("par_send_2", data);
        // can not add more sends to a group that has alreay been loaded or partially loaded
        DIGITAL.DefineParallelSend(pins_1, "par_send_1", "par_send1_ref", "SendGroup1", 100);

	DIGITAL.DefineParallelSend(pins_1, "par_send_2", "par_send1_ref", 100);
         
	DIGITAL.DefineParallelSend(pins_2, "par_send_2", "par_send1_ref", 100);

	// par_send_1 has been deleted earlier, recreate it
	DIGITAL.DefineParallelSend(pins_1, "par_send_1", "par_send1_ref", 100);

	StringS1D DSPNames = DIGITAL.GetSendNames();
	// CHECK(DSPNames.GetSize() == 2);

	DigitalSendInfoStruct Info;
	for(int i = 0; i < 2; i++)
	{
	    // cout << "SendName: " << DSPNames[i] << endl;

	    Info =  DIGITAL.GetSendInfo(DSPNames[i]);

	    CHECK(Info.WordCount == 100);
	    CHECK(Info.WordOrientation == WORD_MSB_FIRST);
	    CHECK(Info.Type == DIGITAL_SEND_PARALLEL); 
	    // cout << "Info are : Type = " << (int) Info.Type << ", WordCount = " << Info.WordCount 
	    // << ", WordSize = " << Info.WordSize << ", Orient = "  << (int) Info.WordOrientation << endl;
	}

	// deleting a send
	DIGITAL.ClearSend("NoSuchSend");
	DIGITAL.ClearSend("par_send_2");
	DIGITAL.DefineParallelSend(pins_2, "par_send_2", "par_send1_ref", "SendGroup1", 100);
	DSPNames = DIGITAL.GetSendNames();
	// CHECK(DSPNames.GetSize() == 1);

	// error: LoadSend with offset is supported for RegSend , not DSP Send
	UnsignedM1D Data;
        DIGITAL.LoadSend ("par_send_1", Data, 2, 10);
	
	// error: non-existant send name
	DSPNames = "par_send_2";
	DIGITAL.StartSend (DSPNames);

	DSPNames = "par_send_1";
	DIGITAL.StartSend (DSPNames);

	//-------------------------------
	// testing DSP Capture
	//-------------------------------
	// DIGITAL.ClearAllCaptures ();
        UnsignedS MaxWords = 1024;
	UnsignedS WordSize = 8;

	// error: null pins
	DIGITAL.DefineParallelCapture (nullPins, "BadParCapt", MaxWords);

	// error: more than 32 pins specified and pins span upper/lower board halves
	DIGITAL.DefineParallelCapture (tooManyBus, "BadParCapt", MaxWords);

	// error: null pins
	DIGITAL.DefineSerialCapture (nullPins, "BadSerCapt", MaxWords, WordSize, WORD_LSB_FIRST);

	// error: serial capture with more than 1 pin per site
	DIGITAL.DefineSerialCapture (pins_1, "BadSerCapt", MaxWords, WordSize, WORD_LSB_FIRST);

	DIGITAL.DefineParallelCapture (ser_cap_pin, "SmallLowBusCapt", "serial_capture1_ref", MaxWords);

	DIGITAL.DefineSerialCapture (ser_cap_pin, "P00Capt", "serial_capture1_ref", MaxWords, WordSize, WORD_LSB_FIRST);
	DIGITAL.DefineSerialCapture (ser_cap_pin, "P00Capt", "serial_capture1_ref", MaxWords, WordSize, WORD_MSB_FIRST);

	// error: non-existant capt name
	DIGITAL.ClearCapture ("NoSuchCapt");

	DSPNames = DIGITAL.GetCaptureNames();
	for (int index = 0; index < DSPNames.GetSize(); index++)
	{
	    // cout << "CaptureName: " << DSPNames[index] << endl;

	    DigitalCaptureInfoStruct Info = 
		DIGITAL.GetCaptureInfo(DSPNames[index]);
	    // cout << "Info are : Type = " << (int) Info.Type << ", MaxWords = " << Info.MaxWords 
	    // << ", WordSize = " << Info.WordSize << ", Orient = "  << (int) Info.WordOrientation << endl;
	    if(DSPNames[index] == "P00Capt")
	    {
		CHECK(Info.MaxWords == 1024);
		CHECK(Info.WordSize == 8);
		CHECK(Info.WordOrientation == WORD_MSB_FIRST); 
	    }
	}

	// testing parallel capture
	{
	    // start capture with an invalid capture name "NoSuchCapt"
	    DSPNames = StringS1D(2);
	    DSPNames[0] = "P00Capt";
	    DSPNames[1] = "NoSuchCapt";
	    DIGITAL.StartCapture (DSPNames);

	    DSPNames.Resize(1);
	    DSPNames = "NoSuchCapt";
	    DIGITAL.StartCapture (DSPNames);

	    DSPNames = "SmallLowBusCapt";
            UnsignedM1D offs(2, 3);
            UnsignedS1D maxw(1, 10);
            DIGITAL.StartCapture (DSPNames, offs, UTL_VOID); /// offset not supported in D96
            DIGITAL.StartCapture (DSPNames, UTL_VOID, maxw); /// MaxWords not supported in D96
            DIGITAL.StartCapture (DSPNames);

	    // so, there are more than one captures, offset is the offset for each capture. maxWords is all for captures.
	    // BUT, we don't support more than one capture for now.
	    //void DIGITAL.StartCapture (Names, Offset, MaxWords); 

	    DIGITAL.ExecutePattern (StringS("Th3"));

	    // error: have to wait for the active capture
	    BoolM TimeoutStatus = DIGITAL.WaitForCapture ("P00Capt");
	    DIGITAL.WaitForCapture ("NoSuchCapt");

	    TimeoutStatus = DIGITAL.WaitForCapture ("SmallLowBusCapt");
	    if (TimeoutStatus.AnyEqual(true))
	    {
		// The capture did not complete on one site at least.
		cout << "capture didn't finish." << endl;
	    }

	    UnsignedM1D Capture;
	    UnsignedM1D MySimCapture;
	    DIGITAL.ReadCapture ("P00Capt", Capture, MySimCapture); // error: not active capt
	    DIGITAL.ReadCapture ("NoSuchCapt", Capture, MySimCapture); // capture doesn't exist
	    DIGITAL.ReadCapture ("SmallLowBusCapt", Capture, MySimCapture);

	    UnsignedM WordCount;
	    DIGITAL.ReadCaptureWordCount ("P00Capt", WordCount, 0);
	    DIGITAL.ReadCaptureWordCount ("NoSuchCapt", WordCount, 0);
	    DIGITAL.ReadCaptureWordCount ("SmallLowBusCapt", WordCount, 0);
	}

	// testing serial capture
	{
	    DIGITAL.ClearCapture("SmallLowBusCapt");
	    DIGITAL.DefineParallelCapture (pins_on_2_vmcs, "SmallLowBusCapt", "ParCapt", MaxWords);
	    DIGITAL.DefineParallelCapture (par_cap_pins, "SmallLowBusCapt", "ParCapt", MaxWords);
	    DSPNames = "SmallLowBusCapt";
	    DIGITAL.StartCapture (DSPNames);
	    DSPNames = "P00Capt";
	    DIGITAL.StartCapture (DSPNames);
	    // can't start a capture that is parallel after a serial capture "P00Capt" has already been started
	    DSPNames = "ParCapt";
	    DIGITAL.StartCapture (DSPNames);

	    DIGITAL.ExecutePattern (StringS("Th3"));

	    BoolM TimeoutStatus = DIGITAL.WaitForCapture ("P00Capt");
	    if (TimeoutStatus.AnyEqual(true))
	    {
		// The capture did not complete on one site at least.
		cout << "serial capture didn't finish." << endl;
	    }

	    UnsignedM1D Capture;
	    UnsignedM1D MySimCapture;
	    DIGITAL.ReadCapture ("P00Capt", Capture, MySimCapture);

	    UnsignedM WordCount;
	    DIGITAL.ReadCaptureWordCount ("P00Capt", WordCount, 0);
	    }
    }
    // testing delete a send in a send group. This should cause all the sends in the group to be unloaded
    {
        PinML ser_send1_pin ("P0005");
        PinML ser_send2_pin ("P0008");
        PinML ser_send3_pin ("P0009");

        DIGITAL.SetTimeout(2);
        DIGITAL.ClearAllSends();

        // DEFINE
        UnsignedS SendMaxWords = 16; 
        UnsignedS CaptMaxWords = 7;
        UnsignedS WordSize = 8;
        DIGITAL.DefineSerialSend(ser_send1_pin, "ser_send1", "serial_send1_ref", "send_group", SendMaxWords, WordSize, WORD_MSB_FIRST);
        DIGITAL.DefineSerialSend(ser_send2_pin, "ser_send2", "serial_send1_ref", "send_group", SendMaxWords, WordSize, WORD_MSB_FIRST);
        DIGITAL.DefineSerialSend(ser_send3_pin, "ser_send3", "serial_send1_ref", "send_group", SendMaxWords, WordSize, WORD_MSB_FIRST);

        //LOAD
        UnsignedM1D data1(SendMaxWords), data2(SendMaxWords), data3(SendMaxWords);
        DIGITAL.LoadSend ("ser_send1", data1);
        DIGITAL.LoadSend ("ser_send2", data2);
        DIGITAL.LoadSend ("ser_send3", data3);

        // clear one of the send, will cause error
        DIGITAL.ClearSend("ser_send2");

        //START
        StringS1D DSPNames(1);
        DSPNames = "ser_send3";
        DIGITAL.StartSend (DSPNames); // will get error message saying that all all patterns are loaded

        DIGITAL.DefineSerialSend(ser_send2_pin, "ser_send2", "serial_send1_ref", "send_group", SendMaxWords, WordSize, WORD_MSB_FIRST);
        DIGITAL.LoadSend ("ser_send2", data2);
        DIGITAL.StartSend (DSPNames); // will still get error message saying that all all patterns are loaded

        DIGITAL.LoadSend ("ser_send1", data1);
        DIGITAL.LoadSend ("ser_send3", data3);
        DIGITAL.StartSend (DSPNames); // ok now

        //EXECUTE
        TMResultM resultsM;
        resultsM = DIGITAL.TestPattern(StringS("Th3"), false, TM_PASS); // error, send ref not matching

        DIGITAL.StartSend (DSPNames);
        resultsM = DIGITAL.TestPattern(StringS("Th4"), false, TM_PASS); // ok

        DIGITAL.StartSend (DSPNames);
        DIGITAL.ClearSend("ser_send2");
        resultsM = DIGITAL.TestPattern(StringS("Th3"), false, TM_PASS); // ok, started sends have been cleared because the deletion of "ser_send2"

    }
    DIGITAL.Disconnect("AllPins", DIGITAL_DCL_TO_DUT);
    std::cout << "==================================================" << std::endl;
    std::cout << "END of DMD DSP Send and Capture Error Message Test" << std::endl;
    std::cout << "==================================================" << std::endl;
} 

TEST(DMDDSPTest_Constraints)
{
    std::cout << "====================================================" << std::endl;
    std::cout << "Start of DMD DSP Send and Capture Constraints Test" << std::endl;
    std::cout << "====================================================" << std::endl;

    UnitTestSetupObjects setupObjects("SubFlow_OnStart_0_0__0", "MaskCom", "pwt_levels1", "DigSetup");
    CHECK(setupObjects.Valid());
    if(!setupObjects.Valid()) {
        return;
    }
    DIGITAL.Connect("AllPins", DIGITAL_DCL_TO_DUT);
    {
	PinM pin("P0000");
	PinML pins("AllPins");

	UnsignedS max_size, min_size, expected_max_for_send, expected_min_for_send, 
	    expected_max_for_capture, expected_min_for_capture;
	UnsignedS1D max_size_1d, min_size_1d;

	//--------send------------
	expected_max_for_send = 128;
	expected_min_for_send = 1;
	DIGITAL.GetConstraints(pin, DIGITAL_CONSTR_DSP_SEND_WORD_SIZE, max_size, min_size);
	CHECK(max_size == expected_max_for_send);
	CHECK(min_size == expected_min_for_send);
	DIGITAL.GetConstraints(pins, DIGITAL_CONSTR_DSP_SEND_WORD_SIZE, max_size, min_size);
	CHECK(max_size == expected_max_for_send);
	CHECK(min_size == expected_min_for_send);
	DIGITAL.GetConstraints(pins, DIGITAL_CONSTR_DSP_SEND_WORD_SIZE, max_size_1d, min_size_1d);
	CHECK(max_size_1d == expected_max_for_send);
	CHECK(min_size_1d == expected_min_for_send);

	//--------capture----------
	expected_max_for_capture = 32; 
	expected_min_for_capture = 8;
	DIGITAL.GetConstraints(pin, DIGITAL_CONSTR_CAPTURE_WORD_SIZE, max_size, min_size);
	CHECK(max_size == expected_max_for_capture);
	CHECK(min_size == expected_min_for_capture);
	DIGITAL.GetConstraints(pins, DIGITAL_CONSTR_CAPTURE_WORD_SIZE, max_size, min_size);
	CHECK(max_size == expected_max_for_capture);
	CHECK(min_size == expected_min_for_capture);
	DIGITAL.GetConstraints(pins, DIGITAL_CONSTR_CAPTURE_WORD_SIZE, max_size_1d, min_size_1d);
	CHECK(max_size_1d == expected_max_for_capture);
	CHECK(min_size_1d == expected_min_for_capture);

	std::cout << "====================================================" << std::endl;
	std::cout << "End of DMD DSP Send and Capture Constraints Test" << std::endl;
	std::cout << "====================================================" << std::endl;
    }
    DIGITAL.Disconnect("AllPins", DIGITAL_DCL_TO_DUT);     
} 

//----------------------------------------------------------------------------

bool CheckFailFlag (PinML pins, StringS message, BoolM1D expected_value) {
    bool ret = true;
    BoolM1D value (pins.GetNumPins(), false);
    DIGITAL.ReadFlag (pins, DIGITAL_FLAG_FAIL, value, false);
    if (value != expected_value) {
        ret = false;
        char buff[1024];
        for (int ii=0; ii<pins.GetNumPins(); ii++) {
            SiteIter site_iter = ActiveSites.Begin();
            for (site_iter.Begin(); !site_iter.End(); ++site_iter) {
                if (value[ii][site_iter.GetValue()] != expected_value[ii][site_iter.GetValue()])
                    sprintf (buff, "*ERROR*");
                else
                    sprintf (buff, "       ");

                std::cout << message << " " << buff << " FailFlag pin: " << pins[ii].GetName() << ", site: " << site_iter.GetValue() 
                          << ", expected: " << expected_value[ii][site_iter.GetValue()] << ", actual: "<< value[ii][site_iter.GetValue()] << std::endl;
            }
        }
    }
    return ret;
}

//----------------------------------------------------------------------------

bool CheckFailCounter (PinML pins, StringS message, UnsignedM1D expected_value) {
    bool ret = true;
    UnsignedM1D value (pins.GetNumPins(), 0);
    DIGITAL.ReadCounter (pins, DIGITAL_FAIL_COUNTER, value, 0);
    if (value != expected_value) {
        ret = false;
        char buff[1024];
        for (int ii=0; ii<pins.GetNumPins(); ii++) {
            SiteIter site_iter = ActiveSites.Begin();
            for (site_iter.Begin(); !site_iter.End(); ++site_iter) {
                if (value[ii][site_iter.GetValue()] != expected_value[ii][site_iter.GetValue()])
                    sprintf (buff, "*ERROR*");
                else
                    sprintf (buff, "       ");

                std::cout << message << " " << buff << " FailCounter pin: " << pins[ii].GetName() << ", site: " << site_iter.GetValue() 
                          << ", expected: " << expected_value[ii][site_iter.GetValue()] << ", actual: "<< value[ii][site_iter.GetValue()] << std::endl;
            }
        }
    }
    return ret;
}

//----------------------------------------------------------------------------

TEST(DMDDSPTest_SPR159866_ParallelCapture)
{
    std::cout << "=============================================" << std::endl;
    std::cout << "Start of DMDDSPTest_SPR159866_ParallelCapture" << std::endl;
    std::cout << "=============================================" << std::endl;
    bool onTester = evc_RunTime::ConnectedToTester();

    UnitTestSetupObjects setupObjects("SubFlow_OnStart_0_0__0", "MaskCom", "pwt_levels1", "DigSetup");
    CHECK(setupObjects.Valid());
    if(!setupObjects.Valid()) {
        return;
    }
    DIGITAL.Connect("AllPins", DIGITAL_DCL_TO_DUT);
    {
        UTL::PinML refPins;
	UTL_ReferenceType reftype = UTLPatternSupport::GetPinReferenceInfo("ParCapt", refPins);
        CHECK(reftype == UTL_PAT_REF_Capture);
        PinML par_capt_pins ("P0027+P0028+P0029+P0030+P0031");
        CHECK(refPins >= par_capt_pins);
        DIGITAL.SetTimeout(2);
        DIGITAL.ClearAllSends();
        DIGITAL.ClearAllCaptures();

        UnsignedS MaxWords = 8;
        DIGITAL.DefineParallelCapture (par_capt_pins, "ParCaptNew", MaxWords);
        DIGITAL.StartCapture ("ParCaptNew");

        TMResultM resultsM = DIGITAL.TestPattern(StringS("Th12"), false, TM_FAIL);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultsM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
        CHECK(resultsM == TM_FAIL);
        if (resultsM != TM_FAIL) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultsM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultsM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_FAIL" << endl;
            }
        }

        BoolM TimeoutStatus = DIGITAL.WaitForCapture ("ParCaptNew");

        TimeoutStatus = DIGITAL.WaitForCapture ("ParCaptNew");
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

        DIGITAL.ReadCapture ("ParCaptNew", Capture, MySimCapture);

        UnsignedM WordCount;
        DIGITAL.ReadCaptureWordCount ("ParCaptNew", WordCount, MaxWords);
        CHECK(WordCount == MaxWords);
        for(int i = 0; i< MaxWords; i++) 
        {
            //std::cout << "Capture[" << i << "] = " << Capture[i] << ", MySimCapture[" << i << "] = " << MySimCapture[i] << std::endl;
            CHECK(Capture[i] == MySimCapture[i]);
        }

        BoolM1D MySimFlagValue(RunTime.GetActivePatternSetup().GetPatternPins().GetNumPins(), false);
        if (onTester) {
            MySimFlagValue.SetValue(2, true);
            MySimFlagValue.SetValue(7, true);
            MySimFlagValue.SetValue(13, true);
            MySimFlagValue.SetValue(17, true);
            MySimFlagValue.SetValue(19, true);
            MySimFlagValue.SetValue(23, true);
        }
        CheckFailFlag(RunTime.GetActivePatternSetup().GetPatternPins(), "with StartCapture", MySimFlagValue);

        UnsignedM1D MySimFlagCounter (RunTime.GetActivePatternSetup().GetPatternPins().GetNumPins(), 0);
        if (onTester) {
            MySimFlagCounter.SetValue(2, 1);
            MySimFlagCounter.SetValue(7, 1);
            MySimFlagCounter.SetValue(13, 1);
            MySimFlagCounter.SetValue(17, 1);
            MySimFlagCounter.SetValue(19, 1);
            MySimFlagCounter.SetValue(23, 1);
        }
        CheckFailCounter(RunTime.GetActivePatternSetup().GetPatternPins(), "with StartCapture", MySimFlagCounter);   

        ////////////////////////////////////////////////////////

        int MaxFails = 100;
        DigitalBurstModes burst_modes(DIGITAL_COLLECT_PIN_FAILS, MaxFails);
        // run the test without starting the capture, the test should fail because pins in the capture reference are not masked.
        resultsM = DIGITAL.TestPattern(StringS("Th12"), burst_modes, true, TM_FAIL);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultsM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);

        CHECK(resultsM == TM_FAIL);
        if (resultsM != TM_FAIL) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultsM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultsM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_FAIL" << endl;
            }
        }

        if (onTester) {
            MySimFlagValue.SetValue(27, true);
            MySimFlagValue.SetValue(28, true);
            MySimFlagValue.SetValue(29, true);
            MySimFlagValue.SetValue(30, true);
            MySimFlagValue.SetValue(31, true);
            CheckFailFlag(RunTime.GetActivePatternSetup().GetPatternPins(), "with StartCapture", MySimFlagValue);

            MySimFlagCounter.SetValue(27, 4);
            MySimFlagCounter.SetValue(28, 1);
            MySimFlagCounter.SetValue(29, 6);
            MySimFlagCounter.SetValue(30, 4);
            MySimFlagCounter.SetValue(31, 5);
            CheckFailCounter(RunTime.GetActivePatternSetup().GetPatternPins(), "with StartCapture", MySimFlagCounter);   

            DigitalPatternInfoStruct patternInfo = DIGITAL.GetPatternInfo();
            DigitalPatternPinStruct patternPinInfo = DIGITAL.GetPatternPinInfo();
            const int NumFailRecords = 15;

            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                CHECK(patternInfo.Result[*siteItr] == TM_FAIL);
                CHECK(patternInfo.NumRecords[*siteItr] == NumFailRecords);
                if (patternInfo.NumRecords[*siteItr] != NumFailRecords) {
                    std::cout << "    ERROR: patternInfo.NumRecords[" << *siteItr << "] = " << patternInfo.NumRecords[*siteItr] 
                              << ".  Expected = ." << NumFailRecords << std::endl;
                }
                if (patternInfo.NumRecords[*siteItr] == NumFailRecords) {
                    int expPatternInfoCountArray[NumFailRecords]      = {   4,  6, 13, 15, 21, 22, 24, 25, 26, 27, 28, 31, 40, 48, 51 };
                    for (int ii = 0; ii < patternInfo.NumRecords[*siteItr]; ++ii) {
                        CHECK_EQUAL(expPatternInfoCountArray[ii], patternInfo.Count[*siteItr][ii]);
                    }
                }
            }

            CHECK(patternPinInfo.Pins != UTL_VOID);
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                CHECK(patternPinInfo.NumRecords[*siteItr] == NumFailRecords);
                if (patternInfo.NumRecords[*siteItr] != NumFailRecords) {
                    std::cout << "    ERROR: patternInfo.NumRecords[" << *siteItr << "] = " << patternInfo.NumRecords[*siteItr] 
                              << ".  Expected = ." << NumFailRecords << std::endl;
                }


                if (patternPinInfo.NumRecords[*siteItr] == NumFailRecords) {
                    int expPatternPinInfoFailingPinsCount[NumFailRecords] = { 1, 2, 1, 1, 2, 2, 3, 1, 3, 2, 4, 1, 1, 1, 1 };
                    bool expPatternPinInfoPinStatus[NumFailRecords][32] = {
                        { true,  true,  true,  true,  true,  true,  true,  true, true,  true,  true,  
                          true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  false,true,  true,  true,  
                          true,  true,  true,  true,  true },
                        { true,  true,  true,  true,  true,  true,  true,  true, true,  true,  true,  
                          true,  true,  true,  true,  true,  
                          true,  true,  true,  false, true,  true,  true,  true, true,  true,  true,  
                          true,  true,  false, true,  true },
                        { true,  true,  true,  true,  true,  true,  true,  false,true,  true,  true,  
                          true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true, true,  true,  true,  
                          true,  true,  true,  true,  true },
                        { true,  true,  true,  true,  true,  true,  true,  true, true,  true,  true,  
                          true,  true,  false, true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true, true,  true,  true,  
                          true,  true,  true,  true,  true },
                        { true,  true,  true,  true,  true,  true,  true,  true, true,  true,  true,  
                          true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true, true,  true,  true,  
                          false, true,  true,  true,  false },
                        { true,  true,  true,  true,  true,  true,  true,  true, true,  true,  true,  
                          true,  true,  true,  true,  true,  
                          true,  false, true,  true,  true,  true,  true,  true, true,  true,  true,  
                          true,  true,  true,  false, true },
                        { true,  true,  true,  true,  true,  true,  true,  true, true,  true,  true,  
                          true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true, true,  true,  true,  
                          false, true,  true,  false, false },
                        { true,  true,  true,  true,  true,  true,  true,  true, true,  true,  true,  
                          true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true, true,  true,  true,  
                          true,  true,  false, true,  true },
                        { true,  true,  true,  true,  true,  true,  true,  true, true,  true,  true, 
                          true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true, true,  true,  true,  
                          false, true,  false, true,  false },
                        { true,  true,  true,  true,  true,  true,  true,  true, true,  true,  true,  
                          true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true, true,  true,  true,  
                          true,  true,  false, false, true },
                        { true,  true,  true,  true,  true,  true,  true,  true, true,  true,  true, 
                          true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true, true,  true,  true,  
                          false, true,  false, false, false },
                        { true,  true,  true,  true,  true,  true,  true,  true, true,  true,  true,  
                          true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true, true,  true,  true,  
                          true,  false, true,  true,  true },

                        { true,  true,  false, true,  true,  true,  true,  true, true,  true,  true,  
                          true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true, true,  true,  true,  
                          true,  true,  true,  true,  true },

                        { true,  true,  true,  true,  true,  true,  true,  true, true,  true,  true,  
                          true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true, true,  true,  true,  
                          true,  true,  true,  true,  false },
                        { true,  true,  true,  true,  true,  true,  true,  true, true,  true,  true,  
                          true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true, true,  true,  true,  
                          true,  true,  false, true,  true },

                    };
                    for (int ii = 0; ii < patternPinInfo.NumRecords[*siteItr]; ++ii) {
                        CHECK_EQUAL(expPatternPinInfoFailingPinsCount[ii], patternPinInfo.FailingPinsCount[*siteItr][ii]);
                        for (int jj = 0; jj < 32; ++jj) {
                            CHECK_EQUAL(expPatternPinInfoPinStatus[ii][jj], patternPinInfo.PinStatus[*siteItr][ii][jj]);
                            if (patternPinInfo.PinStatus[*siteItr][ii][jj] != expPatternPinInfoPinStatus[ii][jj]) {
                                std::cout << "    ERROR: patternPinInfo.PinStatus[" << *siteItr << "][" << ii << "][" << jj << "] = " << patternPinInfo.PinStatus[*siteItr][ii][jj] << ".  Expected = " << expPatternPinInfoPinStatus[ii][jj] << "." << std::endl;
                            }
                        }
                    }
                }
            }

        } // onTester
    }
    std::cout << "===========================================" << std::endl;
    std::cout << "END of DMDDSPTest_SPR159866_ParallelCapture" << std::endl;
    std::cout << "===========================================" << std::endl;
    Breakpoint("AfterSPR159866_ParallelCapture");
    DIGITAL.Disconnect("AllPins", DIGITAL_DCL_TO_DUT);
    ev_RunTime.Zap();
}


TEST(DMDDSPTest_SPR159866_SerialCapture)
{
    std::cout << "===========================================" << std::endl;
    std::cout << "Start of DMDDSPTest_SPR159866_SerialCapture" << std::endl;
    std::cout << "===========================================" << std::endl;
    bool onTester = evc_RunTime::ConnectedToTester();

    UnitTestSetupObjects setupObjects("SubFlow_OnStart_0_0__0", "MaskCom", "pwt_levels1", "DigSetup");
    CHECK(setupObjects.Valid());
    if(!setupObjects.Valid()) {
        return;
    }
    DIGITAL.Connect("AllPins", DIGITAL_DCL_TO_DUT);
    {
        PinML ser_capt_pins ("P0005");
        UTL::PinML refPins;
	UTL_ReferenceType reftype = UTLPatternSupport::GetPinReferenceInfo("serial_capture_ref", refPins);
        CHECK(reftype == UTL_PAT_REF_Capture);
        //PinML serial_capture1_ref_ref_pins("P0021+P0022+P0023+P0024+P0025");
        CHECK(refPins == ser_capt_pins);

        DIGITAL.SetTimeout(2);
        DIGITAL.ClearAllSends();
        DIGITAL.ClearAllCaptures();

        // DEFINE
        UnsignedS CaptMaxWords = 8;
        UnsignedS WordSize = 8;

        DIGITAL.DefineSerialCapture (ser_capt_pins, "serial_capture", "serial_capture_ref", CaptMaxWords, WordSize, WORD_MSB_FIRST);

        //START
        StringS1D DSPNames(1);
        DSPNames[0] = "serial_capture";
        DIGITAL.StartCapture (DSPNames);

        //EXECUTE

        TMResultM resultsM = DIGITAL.TestPattern(StringS("Th13"), false, TM_FAIL);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultsM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
        CHECK(resultsM == TM_FAIL);
        if (resultsM != TM_FAIL) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultsM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultsM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_FAIL" << endl;
            }
        }

        BoolM TimeoutStatus = DIGITAL.WaitForCapture ("serial_capture");

        //WAIT SERIAL CAPTURE 1
        TimeoutStatus = DIGITAL.WaitForCapture ("serial_capture");
        if (TimeoutStatus.AnyEqual(true))
        {
            // The capture did not complete on one site at least.
            cout << "capture 1 didn't finish." << endl;
        }

        UnsignedM1D Capture;
        UnsignedM1D MySimCapture(CaptMaxWords);
        MySimCapture.SetValue(0,0x0);
        MySimCapture.SetValue(1,0x1);
        MySimCapture.SetValue(2,0x2);
        MySimCapture.SetValue(3,0x3);
        MySimCapture.SetValue(4,0x4);
        MySimCapture.SetValue(5,0x5);
        MySimCapture.SetValue(6,0x6);
        MySimCapture.SetValue(7,0x7);

        //READ SERIAL CAPTURE
        DIGITAL.ReadCapture ("serial_capture", Capture, MySimCapture);

        UnsignedM WordCount;
        DIGITAL.ReadCaptureWordCount ("serial_capture", WordCount, CaptMaxWords);
        CHECK(WordCount == CaptMaxWords);
        for(int i = 0; i< CaptMaxWords; i++) 
        {
            CHECK(Capture[i] == MySimCapture[i]);
            //std::cout << "Capture[" << i << "] = " << Capture[i] << ", MySimCapture[" << i << "] = " << MySimCapture[i] << std::endl;                
        }

        BoolM1D MySimFlagValue(RunTime.GetActivePatternSetup().GetPatternPins().GetNumPins(), false);
        if (onTester) {
            MySimFlagValue.SetValue(16, true);
            MySimFlagValue.SetValue(17, true);
            MySimFlagValue.SetValue(30, true);
        }
        CheckFailFlag(RunTime.GetActivePatternSetup().GetPatternPins(), "with StartCapture", MySimFlagValue);

        UnsignedM1D MySimFlagCounter (RunTime.GetActivePatternSetup().GetPatternPins().GetNumPins(), 0);
        if (onTester) {
            MySimFlagCounter.SetValue(16, 1);
            MySimFlagCounter.SetValue(17, 1);
            MySimFlagCounter.SetValue(30, 1);
        }
        CheckFailCounter(RunTime.GetActivePatternSetup().GetPatternPins(), "with StartCapture", MySimFlagCounter);   

        ////////////////////////////////////////////////////////

        int MaxFails = 100;
        DigitalBurstModes burst_modes(DIGITAL_COLLECT_PIN_FAILS, MaxFails);
        // run the test without starting the capture, the test should fail because pins in the capture reference are not masked.
        resultsM = DIGITAL.TestPattern(StringS("Th13"), burst_modes, true, TM_FAIL);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultsM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);

        CHECK(resultsM == TM_FAIL);
        if (resultsM != TM_FAIL) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultsM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultsM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_FAIL" << endl;
            }
        }

        if (onTester) {
            MySimFlagValue.SetValue(5, true);
            CheckFailFlag(RunTime.GetActivePatternSetup().GetPatternPins(), "with StartCapture", MySimFlagValue);

            MySimFlagCounter.SetValue(5, 14);
            CheckFailCounter(RunTime.GetActivePatternSetup().GetPatternPins(), "with StartCapture", MySimFlagCounter);   

            DigitalPatternInfoStruct patternInfo = DIGITAL.GetPatternInfo();
            DigitalPatternPinStruct patternPinInfo = DIGITAL.GetPatternPinInfo();
            const int NumFailRecords = 15;

            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                CHECK(patternInfo.Result[*siteItr] == TM_FAIL);
                CHECK(patternInfo.NumRecords[*siteItr] == NumFailRecords);
                if (patternInfo.NumRecords[*siteItr] != NumFailRecords) {
                    std::cout << "    ERROR: patternInfo.NumRecords[" << *siteItr << "] = " << patternInfo.NumRecords[*siteItr] 
                              << ".  Expected = ." << NumFailRecords << std::endl;
                }
                if (patternInfo.NumRecords[*siteItr] == NumFailRecords) {
                    int expPatternInfoCountArray[NumFailRecords]      = {   7, 20, 28, 35, 43, 44, 50, 58, 60, 66, 67, 74, 75, 76, 83 };
                    for (int ii = 0; ii < patternInfo.NumRecords[*siteItr]; ++ii) {
                        CHECK_EQUAL(expPatternInfoCountArray[ii], patternInfo.Count[*siteItr][ii]);
                    }
                }
            }

            CHECK(patternPinInfo.Pins != UTL_VOID);
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                CHECK(patternPinInfo.NumRecords[*siteItr] == NumFailRecords);
                if (patternInfo.NumRecords[*siteItr] != NumFailRecords) {
                    std::cout << "    ERROR: patternInfo.NumRecords[" << *siteItr << "] = " << patternInfo.NumRecords[*siteItr] 
                              << ".  Expected = ." << NumFailRecords << std::endl;
                }

                if (patternPinInfo.NumRecords[*siteItr] == NumFailRecords) {
                    int expPatternPinInfoFailingPinsCount[NumFailRecords] = { 2, 1, 1, 1, 1, 1, 2, 1, 1, 1, 1, 1, 1, 1, 1};
                    bool expPatternPinInfoPinStatus[NumFailRecords][32] = {
                        { true,  true,  true,  true,   true,  false, true,  true,    true,  true,  true,  true,   true,  true,  true,  true,  
                          false, true,  true,  true,   true,  true,  true,  true,    true,  true,  true,  true,   true,  true,  true,  true },

                        { true,  true,  true,  true,   true,  true,  true,  true,    true,  true,  true,  true,   true,  true,  true,  true,  
                          true,  false, true,  true,   true,  true,  true,  true,    true,  true,  true,  true,   true,  true,  true,  true },
                        { true,  true,  true,  true,   true,  false, true,  true,    true,  true,  true,  true,   true,  true,  true,  true,  
                          true,  true,  true,  true,   true,  true,  true,  true,    true,  true,  true,  true,   true,  true,  true,  true },
                        { true,  true,  true,  true,   true,  false, true,  true,    true,  true,  true,  true,   true,  true,  true,  true,  
                          true,  true,  true,  true,   true,  true,  true,  true,    true,  true,  true,  true,   true,  true,  true,  true },
                        { true,  true,  true,  true,   true,  false, true,  true,    true,  true,  true,  true,   true,  true,  true,  true,  
                          true,  true,  true,  true,   true,  true,  true,  true,    true,  true,  true,  true,   true,  true,  true,  true },
                        { true,  true,  true,  true,   true,  false, true,  true,    true,  true,  true,  true,   true,  true,  true,  true,  
                          true,  true,  true,  true,   true,  true,  true,  true,    true,  true,  true,  true,   true,  true,  true,  true },
                        { true,  true,  true,  true,   true,  false, true,  true,    true,  true,  true,  true,   true,  true,  true,  true,  
                          true,  true,  true,  true,   true,  true,  true,  true,    true,  true,  true,  true,   true,  true,  false, true },
                        { true,  true,  true,  true,   true,  false, true,  true,    true,  true,  true,  true,   true,  true,  true,  true,  
                          true,  true,  true,  true,   true,  true,  true,  true,    true,  true,  true,  true,   true,  true,  true,  true },
                        { true,  true,  true,  true,   true,  false, true,  true,    true,  true,  true,  true,   true,  true,  true,  true,  
                          true,  true,  true,  true,   true,  true,  true,  true,    true,  true,  true,  true,   true,  true,  true,  true },
                        { true,  true,  true,  true,   true,  false, true,  true,    true,  true,  true,  true,   true,  true,  true,  true,  
                          true,  true,  true,  true,   true,  true,  true,  true,    true,  true,  true,  true,   true,  true,  true,  true },
                        { true,  true,  true,  true,   true,  false, true,  true,    true,  true,  true,  true,   true,  true,  true,  true,  
                          true,  true,  true,  true,   true,  true,  true,  true,    true,  true,  true,  true,   true,  true,  true,  true },
                        { true,  true,  true,  true,   true,  false, true,  true,    true,  true,  true,  true,   true,  true,  true,  true,  
                          true,  true,  true,  true,   true,  true,  true,  true,    true,  true,  true,  true,   true,  true,  true,  true },
                        { true,  true,  true,  true,   true,  false, true,  true,    true,  true,  true,  true,   true,  true,  true,  true,  
                          true,  true,  true,  true,   true,  true,  true,  true,    true,  true,  true,  true,   true,  true,  true,  true },
                        { true,  true,  true,  true,   true,  false, true,  true,    true,  true,  true,  true,   true,  true,  true,  true,  
                          true,  true,  true,  true,   true,  true,  true,  true,    true,  true,  true,  true,   true,  true,  true,  true },

                        { true,  true,  true,  true,   true,  false, true,  true,    true,  true,  true,  true,   true,  true,  true,  true,  
                          true,  true,  true,  true,   true,  true,  true,  true,    true,  true,  true,  true,   true,  true,  true,  true },
                    };
                    for (int ii = 0; ii < patternPinInfo.NumRecords[*siteItr]; ++ii) {
                        CHECK_EQUAL(expPatternPinInfoFailingPinsCount[ii], patternPinInfo.FailingPinsCount[*siteItr][ii]);
                        for (int jj = 0; jj < 32; ++jj) {
                            CHECK_EQUAL(expPatternPinInfoPinStatus[ii][jj], patternPinInfo.PinStatus[*siteItr][ii][jj]);
                            if (patternPinInfo.PinStatus[*siteItr][ii][jj] != expPatternPinInfoPinStatus[ii][jj]) {
                                std::cout << "    ERROR: patternPinInfo.PinStatus[" << *siteItr << "][" << ii << "][" << jj << "] = " << patternPinInfo.PinStatus[*siteItr][ii][jj] << ".  Expected = " << expPatternPinInfoPinStatus[ii][jj] << "." << std::endl;
                            }
                        }
                    }
                }
            }

        } // onTester

    }
    std::cout << "=========================================" << std::endl;
    std::cout << "END of DMDDSPTest_SPR159866_SerialCapture" << std::endl;
    std::cout << "=========================================" << std::endl;
    Breakpoint("AfterSPR159866_SerialCapture");
    DIGITAL.Disconnect("AllPins", DIGITAL_DCL_TO_DUT);
    ev_RunTime.Zap();
}

TEST(DMDDSPTest_DeSerializer)
{
    std::cout << "================================" << std::endl;
    std::cout << "Start of DMDDSPTest_DeSerializer" << std::endl;
    std::cout << "================================" << std::endl;

    UnitTestSetupObjects setupObjects("SubFlow_OnStart_0_0__0", "MaskCom", "pwt_levels1", "DigSetup_2");
    CHECK(setupObjects.Valid());
    if(!setupObjects.Valid()) {
        return;
    }
    DIGITAL.Connect("AllPins", DIGITAL_DCL_TO_DUT);
    {
        // check for counting DeSerializers for ActiveSites Only (SPR159796)
        // 2 sites (if both Active) will need 6 DeSerializers on Slot_0_VMC_0, should throw an error
        // Site   Slot   VMC   Ch  
        // ======================
        // 1      0      0     0
        // 1      0      0     4
        // 1      0      0     6       
        // 2      0      0     32
        // 2      0      0     36
        // 2      0      0     38


        PinML ser_capt1_pins ("P0000");
        PinML ser_capt2_pins ("P0002");
        PinML ser_capt3_pins ("P0003");

        UTL::PinML refPins;
	UTL_ReferenceType reftype = UTLPatternSupport::GetPinReferenceInfo("DeSerializerCapt1", refPins);
        CHECK(reftype == UTL_PAT_REF_Capture);
        PinML DeSerializerCapt1_ref_pins("P0000+P0002+P0003");
        CHECK(refPins == DeSerializerCapt1_ref_pins);

        DIGITAL.SetTimeout(2);
        DIGITAL.ClearAllSends();
        DIGITAL.ClearAllCaptures();

        // DEFINE
        UnsignedS CaptMaxWords = 100;
        UnsignedS WordSize = 8;

        DIGITAL.DefineSerialCapture (ser_capt1_pins, "serial_capture1", "DeSerializerCapt1", CaptMaxWords, WordSize, WORD_MSB_FIRST);
        DIGITAL.DefineSerialCapture (ser_capt2_pins, "serial_capture2", "DeSerializerCapt1", CaptMaxWords, WordSize, WORD_MSB_FIRST);
        DIGITAL.DefineSerialCapture (ser_capt3_pins, "serial_capture3", "DeSerializerCapt1", CaptMaxWords, WordSize, WORD_MSB_FIRST);

        //START
        StringS1D DSPNames(3);
        DSPNames[0] = "serial_capture1";
        DSPNames[1] = "serial_capture2";
        DSPNames[2] = "serial_capture3";
        if (isEUT()) {
            DIGITAL.StartCapture (DSPNames);  // -ve Test, will throw error message "Attempt made to perform \"StartCapture\" with more than 4 channels on one half board"
        }

        Sites StoredSites = ActiveSites; 
        for (SiteIter Iter = StoredSites.Begin(); !Iter.End(); ++Iter) 
        {
            RunTime.SetActiveSites(*Iter); 

            if (StoredSites != ActiveSites)
            {
                std::cout << "Restricting Active Sites to " << ActiveSites << std::endl;  
            }

            //START
            DIGITAL.StartCapture (DSPNames); // with only one site enabled, no error (only 3 deserializers used)

            //EXECUTE
            TMResultM resultsM;
            resultsM = DIGITAL.TestPattern(StringS("Th14"), false, TM_FAIL);
            CHECK(resultsM == TM_FAIL);
        }

        RunTime.SetActiveSites(StoredSites); 
    }

    {
        // check for counting DeSerializers for Shared Pins (SPR159468)
        // 2 sites shares 1 DeSerializer for Slot_0_Ch_3, add up to 4 DeSerializers for Slot_0_VMC_0
        //
        // This tests also check for firmware error in reading >64K data with 4 DeSerializers in use (SPR161125)
        //       
        // Site   Slot   VMC   Ch  
        // ======================
        // 1      0      0     17
        // 1      0      0     19
        // 1      0      0     21
        // 1      0      0     3 *      
        // 2      0      1     49
        // 2      0      1     51
        // 2      0      1     53
        // 2      0      0     3 *

        PinML ser_capt1_pins ("P0024");
        PinML ser_capt2_pins ("P0025");
        PinML ser_capt3_pins ("P0026");
        PinML ser_capt4_pins ("P0107");

        UTL::PinML refPins;
	UTL_ReferenceType reftype = UTLPatternSupport::GetPinReferenceInfo("DeSerializerCapt2", refPins);
        CHECK(reftype == UTL_PAT_REF_Capture);
        PinML DeSerializerCapt2_ref_pins("P0024+P0025+P0026+P0107");
        CHECK(refPins == DeSerializerCapt2_ref_pins);

        DIGITAL.SetTimeout(2);
        DIGITAL.ClearAllSends();
        DIGITAL.ClearAllCaptures();

        // DEFINE
        UnsignedS CaptMaxWords = 16704;
        UnsignedS WordSize = 8;

        DIGITAL.DefineSerialCapture (ser_capt1_pins, "serial_capture1", "DeSerializerCapt2", CaptMaxWords, WordSize, WORD_MSB_FIRST);
        DIGITAL.DefineSerialCapture (ser_capt2_pins, "serial_capture2", "DeSerializerCapt2", CaptMaxWords, WordSize, WORD_MSB_FIRST);
        DIGITAL.DefineSerialCapture (ser_capt3_pins, "serial_capture3", "DeSerializerCapt2", CaptMaxWords, WordSize, WORD_MSB_FIRST);
        DIGITAL.DefineSerialCapture (ser_capt4_pins, "serial_capture4", "DeSerializerCapt2", CaptMaxWords, WordSize, WORD_MSB_FIRST);

        //START
        StringS1D DSPNames(4);
        DSPNames[0] = "serial_capture1";
        DSPNames[1] = "serial_capture2";
        DSPNames[2] = "serial_capture3";
        DSPNames[3] = "serial_capture4";
        DIGITAL.StartCapture (DSPNames); // no error, with both Sites sharing the channel for serial_capture4, only one deserializer is used

        //EXECUTE
        TMResultM resultsM;
        resultsM = DIGITAL.TestPattern(StringS("Th14"), false, TM_FAIL);
        CHECK_EQUAL(TM_FAIL, resultsM);

        // CHECK FOR TIMEOUT
        BoolM TimeoutStatus1 = DIGITAL.WaitForCapture (DSPNames[0]);
        CHECK_EQUAL(false, TimeoutStatus1.AnyEqual(true));

        // CHECK Number of Words captured
        UnsignedM ReadWordCount;
        DIGITAL.ReadCaptureWordCount(DSPNames[0], ReadWordCount, CaptMaxWords); 
        CHECK_EQUAL(CaptMaxWords, ReadWordCount);

        // READ Capture
        UnsignedM1D SimCaptureData(CaptMaxWords, 0xFF);
        UnsignedM1D CaptureData1;
        DIGITAL.ReadCapture (DSPNames[0], CaptureData1, SimCaptureData);
        CHECK_EQUAL(CaptMaxWords, CaptureData1.GetSize());

        // CHECK captured data
        CHECK_EQUAL(false, CaptureData1.Equal(SimCaptureData).AnyEqual(false));

        BoolM CaptureResult(true);
        SiteIter site_iter = ActiveSites.Begin();
        for (site_iter.Begin (); !site_iter.End (); ++site_iter) 
        {
            SITE site = site_iter.GetValue ();           
            UnsignedS1D SiteData1D = (CaptureData1 != UTL_VOID) ? CaptureData1[site] : (UnsignedS1D)UTL_VOID;
            UnsignedS1D SiteSimData1D = (SimCaptureData != UTL_VOID) ? SimCaptureData[site] : (UnsignedS1D)UTL_VOID;       
            for (int ii = 0; ii < ReadWordCount[site]; ii++) 
            {
                if (SiteData1D[ii] != SiteSimData1D[ii]) {
                   CaptureResult[site] = false;
                   std::cout << "(INFO) Site=" << site << ", Capture[" << ii << "]=" << SiteData1D[ii] << ", Expected=" << SiteSimData1D[ii] << std::endl;
                }
            }
        }
        std::cout << "CaptureResult\t" << CaptureResult << std::endl; 

    }
    std::cout << "==============================" << std::endl;
    std::cout << "END of DMDDSPTest_DeSerializer" << std::endl;
    std::cout << "==============================" << std::endl;
    Breakpoint("AfterDeSerializer");
    DIGITAL.Disconnect("AllPins", DIGITAL_DCL_TO_DUT);

    ev_RunTime.Zap();
}



