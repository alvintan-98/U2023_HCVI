// Copyright (C) Xcerra Corporation 2016-2017
//               All Rights Reserved
// 
// File: Padps1ChkAnalogBusRelay.cpp
// Description: Padps1ChkAnalogBusRelay DCV source file
//

#include <stdio.h> // for sprintf

#include "Padps1ChkAnalogBusRelay.h"
#include "Padps1ChkIDRegistry.h"      // for localRegistry[]
#include "common/PADPS1_DiagUtil.h"
#include "support_lib/padps1/PADps1CalData.h"

#include "testerbus/resource/SlotRsrcIter.h"

#include "Sba/Sba.h"             // 
#include "InitTester.h"          // For GetIDriverPointer()

#include "UnisonDiagnosticDrivers.h"
#include "UDSDiagSupport.h"      // DiagSupportLib::GetTaskParameter


//using namespace UTL;
using namespace DCV;
using namespace std;
using namespace LTXC::XSeries_PADPS1::BIG::PADPS1;

namespace
{
    int DEBUG_PRINT_1_3(0);  //debug for ANALOG1 / ANALOG3 relay tests
    int DEBUG_PRINT_2_4(0);  //debug for ANALOG4 / ANALOG4 relay tests

    double _limMeasV(0.0);
    double _limRelayOpenMeasI(0.0);
    double _limRelayClosedMeasI(0.0);

    //abusRlyCtl : rlyState false = relay OPEN, rlyState true = relay CLOSED
    void abusRlyCtl(int slotNum, int abusNum, bool rlyState = false)
    {
	unsigned wrDat(0x10);  //ground CALBUS LO
	if (rlyState)
	{
	    switch(abusNum)
	    {
	    case 1:
		wrDat |= 0x1;  //ABUS1
		break;
	    case 2:
		wrDat |= 0x2;  //ABUS2
		break;
	    case 3:
		wrDat |= 0x4;  //ABUS3
		break;
	    case 4:
		wrDat |= 0x8;  //ABUS4
		break;
	    }
	}

	UTL_SYSTEMDIAG::WriteRegister(AB_RELAY, slotNum, 1, wrDat);  //
    }  //abusRlyCtl

    void checkChans(int slotNum, int chanNum, int secChanNum,
		    bool ch1Found, bool ch3Found,
		    bool& chGood)
    {
	switch(chanNum)
	{
	case 1:
	    if (secChanNum != 2)
	    {
		cout << "ATTENTION!!!!! Slot " << slotNum << " has channel 1 selected but not channel 2.  Both must be selected to run this test!" << endl;
		chGood = false;
	    }
	    break;
	case 2:
	    {
		if (!ch1Found)
		{
		    cout << "ATTENTION!!!!! Slot " << slotNum << " has channel 2 selected but not channel 1.  Both must be selected to run this test!" << endl;
		}
	    }
	    chGood = false;
	    break;
	case 3:
	    if (secChanNum != 4)
	    {
		cout << "ATTENTION!!!!!  Slot " << slotNum << " has channel 3 selected but not channel 4.  Both must be selected to run this test!" << endl;
		chGood = false;
	    }
	    break;
	case 4:
	    {
		if (!ch3Found)
		{
		    cout << "ATTENTION!!!!! Slot " << slotNum << " has channel 4 selected but not channel 3.  Both must be selected to run this test!" << endl;
		}
		chGood = false;
	    }
	    break;
	}
    }

};
//-----------------------------------------------------------------------------
// This method is where parameters are initialized.
void Padps1ChkAnalogBusRelay::InitParams(const utl_IPinML& pins)
{
   DCV_TRACE_BEGIN("InitParams")

   DCV_TRACE_END("InitParams")
}

//-----------------------------------------------------------------------------
// This method is where Hardware setup is done.
void Padps1ChkAnalogBusRelay::TaskSetup(const utl_IPinML&)
{
   DCV_TRACE_BEGIN("Setup")

   DCV_TRACE_END("Setup")
}


//Padps1ChkAnalogBusRelay::TestAnalogBus_1_3_Relays
//The objective of this test is to check the functionality of
//the relays that connect the instrument to the backplane analog bus
//
// Testing the analog bus relays is not straight-forward because of the
// way that they are connected:
// Analog 1 -> Force HI ch1 and ch1
// Analog 2 -> Sense HI ch1 and ch1
// Analog 3 -> Force HI ch3 and ch4
// Analog 4 -> Sense HI ch3 and ch4
//
// To test the force path analog bus (ANALOG 1 / ANALOG 3) relays the
// following sequence is used. NOTE: the relay and channel numbers
// used below are for ANALOG 1.  For testing ANALOG 3 substitute:
//    a) PADPS ANALOG 3 relay for PADPS ANALOG 1 relay.
//    b) PADPS channels 3 & 4 for PADPS channels 1 & 2.
//    c) OVI ANALOG 3 relay for OVI ANALOG 1 relay.
//    d) OVI channel 2 OVI channel 1.
//
// SETUP: ANALOG1 relay CLOSED.
// 1) Connect OVI channel 1 to the analog bus via OVI ANALOG 1 relay.
// 2) Close ANALOG 1 relay on PADPS1.
// 3) Program OVI channel 1 to FV/MI 0V, 50mA range.
// 4) Program PADPS1 channels 1 & 2 FI/MV +20mA, +5V clamp.
// 5) Gate ON OVI channel 1 .
// 6) Gate ON PADPS1 channels 1 & 2.
// MEASURE: ANALOG1 relay CLOSED.
// 1) Measure I using OVI channel 1 - we should see 40mA.
// 2) Measure V using PADPS1 channels 1 & 2 - we should see < 1V on each chann el.
// SETUP: ANALOG1 relay OPEN.
// 1) Gate OFF PADPS1 channels 1 & 2.
// 2) Gate OFF OVI channel 1.
// 3) Open the ANALOG1 relay.
// 4) Gate ON OVI channel 1.
// 5) Gate ON PADPS1 channels 1 & 2.
// MEASURE: ANALOG1 relay OPEN.
// 1) Measure I using OVI channel 1 - we should see 0mA.
// 2) Measure V using PADPS1 channels 1 & 2 - we should see 5V on each channel.
// CLEANUP:
// 1) Gate OFF PADPS1 channels 1 & 2.
// 2) Gate OFF OVI channel 1.
//
//For testing 
//
bool Padps1ChkAnalogBusRelay::TestAnalogBus_1_3_Relays(const utl_IPinML& ipins)
{
    LTXC::Core::HWContext &hwc( LTXC::Core::HWContext::getCurrentThreadHWContext());
    LTXC::Core::Register &reg(hwc.getRegister());

    std::string dlogMsg("");
    double vForce(5.0);
    double vExpClose(0.0);
    double vExpOpen(vForce + PADPS1::vPosClampsDefault[Core::InstrCal::COEFF_C0]);

    double iForce(20.0e-3);  //per DPS channel
    double iExpClose(iForce * 2);
    double iExpOpen(0.0);
    
    int slotNum, chanNum, testBase;
    int oviChanNum(1);
    bool testChan(false);
    FloatM measVal;

    std::vector<utl_IPinML> iPiMlVec;
    PADPS1_DiagUtil::StuffSlotVect(ipins, iPiMlVec);

    const PinML testPins(UTL_GetPinMLFromPgid(ipins.GetPgid()));

    VI.Disconnect(testPins);
    VI.Connect(testPins, VI_TO_DUT, VI_MODE_LOCAL);
    VI.Disconnect(testPins);

    VI.SetMeasureDelay (testPins, 5.04e-6);
    VI.SetMeasureSamples (testPins, 1);

    VI.Gate(testPins, VI_GATE_ON);

    VI.SetClampsI(testPins, 0.001, -0.001);
    VI.ForceV(testPins, vForce, 8.0);  //force 4V in 8V range

    VI.Gate(testPins, VI_GATE_OFF_HIZ);

    for (std::vector<utl_IPinML>::iterator slotIter(iPiMlVec.begin()); slotIter != iPiMlVec.end(); ++slotIter)
    {
	int numSlotChans = (*slotIter).GetNumPins();//0;
	utl_IPinMLIter ipinIter((*slotIter).Begin());
	slotNum = (*ipinIter).GetBoardSlot();
//	sbaSlot = SbaSlotForCageSlot(slotNum);

	if (numSlotChans < 2)
	{
	    cout << "ATTENTION!!!!! Slot " << slotNum << " has less than the required 2 pins selected for this test. Only "
		 << numSlotChans
		 << " found in this slot." << endl;
	    continue;
	}

	bool chan1Found(false);
	bool chan3Found(false);
	for (; !ipinIter.End(); ++ipinIter)
	{
	    testChan = true;
	    chanNum = (*ipinIter).GetTesterBusResourceItem().getInstrRelativeId()+1;

	    if (chanNum > 4)
		continue;  //channels 5 - 8 not tested

	switch (chanNum)
	{
	case 1:
	    oviChanNum = 1;  //For ANALOG1 connection
	    testBase = 1000;
		chan1Found = true;
	    break;
	case 3:
	    oviChanNum = 2;  //For ANALOG3 connection
	    testBase = 3000;
		chan3Found = true;
		break;
	    }

	    const PinM firstPin(UTL_GetPinMFromPgid((*ipinIter).GetPgid()));
	    utl_IPinMLIter secondPinIter(ipinIter);

	    secondPinIter++;
	    const PinM secondPin(UTL_GetPinMFromPgid((*secondPinIter).GetPgid()));
	    const PinML bothDpsPins(firstPin + secondPin);
	    int secondPinChan((*secondPinIter).GetTesterBusResourceItem().getInstrRelativeId()+1);

	    checkChans(slotNum, chanNum, secondPinChan, chan1Found, chan3Found, testChan);

	    if (!testChan)
		continue;

	if (DEBUG_PRINT_1_3)
	{
	    for(PinMLIter groupIter(bothDpsPins.Begin()); !groupIter.End(); ++groupIter)
	    {
		IntM snum = (*groupIter).GetSlotNumber();
		IntM cnum = (*groupIter).GetSlotChannel();
		printf("Found slot %d, channel %d\n",  (int)snum[SITE_1], (int)cnum[SITE_1]);
	    }

	    printf("chanNum = %d\n", chanNum);
	    printf("secondPinChan = %d\n", secondPinChan);
	}

	int rlyNum = (chanNum == 1) ? 1 : 3;
	abusRlyCtl(slotNum, rlyNum, true);  //CLOSE ABUSx relay

	const PinM oviPin(PADPS1_DiagUtil::getOviPin(firstPin, oviChanNum));
	VI.SetMeasureSamples (oviPin, 1);
	int oviSlotNum(PADPS1_DiagUtil::getOviSlot(oviPin));
	if (DEBUG_PRINT_1_3)
	{
	    printf("oviChanNum = %d\n", oviChanNum);
	    printf("oviSlotNum = %d\n", oviSlotNum);
	}

	//Close PADPS CALBUS relay, Init and connect OVI
	VI.InitializeMeasure(oviPin);
	VI.InitializeMeasure(bothDpsPins);

	SYS.Connect(oviPin, SYS_PATH_INSTRUMENT, SYS_VI_MODE_LOCAL,
		    bothDpsPins, SYS_PATH_INSTRUMENT, SYS_VI_MODE_LOCAL);

	UTL_SYSTEMDIAG::WriteRegister(CA_RELAY, slotNum, 1, 0);  //Open all cal bus relays

	if (chanNum == 1)
	    UTL_SYSTEMDIAG::WriteRegister(0x4C, oviSlotNum, 1, 0x7E);  //Connect ANALOG1 on OVI
	else
	    UTL_SYSTEMDIAG::WriteRegister(0x4C, oviSlotNum, 1, 0x7B);  //Connect ANALOG3 on OVI

	PADPS1_DiagUtil::setCompensation(firstPin,
					 PADPS1_DiagUtil::PADPS1_COMP_GAIN1_X0,
					 PADPS1_DiagUtil::PADPS1_COMP_GAIN2_X1P5,
					 PADPS1_DiagUtil::PADPS1_COMP_TIME_9US, false);

	PADPS1_DiagUtil::setCompensation(secondPin,
					 PADPS1_DiagUtil::PADPS1_COMP_GAIN1_X0,
					 PADPS1_DiagUtil::PADPS1_COMP_GAIN2_X1P5,
					 PADPS1_DiagUtil::PADPS1_COMP_TIME_9US, false);

	if (DEBUG_PRINT_1_3)
	{
	    printf("ALARM = 0x%X\n", (unsigned)UTL_SYSTEMDIAG::ReadRegister(ALARM, slotNum, 1));
	    printf("AB_RELAY = 0x%X\n", (unsigned)UTL_SYSTEMDIAG::ReadRegister(AB_RELAY, slotNum, 1));
	    printf("CA_RELAY = 0x%X\n", (unsigned)UTL_SYSTEMDIAG::ReadRegister(CA_RELAY, slotNum, 1));
	}

	VI.Force(oviPin, VI_FORCE_V, 0.0, 4.0, 50e-3, -50e-3);
	VI.Force(bothDpsPins, VI_FORCE_I, iForce, 50e-3, 5.0, -1.0);

	VI.Gate(oviPin, VI_GATE_ON);
	VI.Gate(bothDpsPins, VI_GATE_ON);
	VI.SetMeasureIRange(oviPin, 50e-3);
	hwc.usDelay().wait(reg.getTag(3000).get());  //3mS delay

	if (DEBUG_PRINT_1_3)
	{
	    printf("GATEON = 0x%X\n", (unsigned)UTL_SYSTEMDIAG::ReadRegister(GATEON, slotNum, 1));
	    if  (chanNum == 1)
	    {
		printf("CH1_CSR = 0x%X\n", (unsigned)UTL_SYSTEMDIAG::ReadRegister(CH1_CSR, slotNum, 1));
		printf("CH1_FORCEDAC = 0x%X\n", (unsigned)UTL_SYSTEMDIAG::ReadRegister(CH1_FORCEDAC, slotNum, 1));
		printf("CH2_CSR = 0x%X\n", (unsigned)UTL_SYSTEMDIAG::ReadRegister(CH2_CSR, slotNum, 1));
		printf("CH2_FORCEDAC = 0x%X\n", (unsigned)UTL_SYSTEMDIAG::ReadRegister(CH2_FORCEDAC, slotNum, 1));
	    }
	    else if  (chanNum == 3)
	    {
		printf("CH3_CSR = 0x%X\n", (unsigned)UTL_SYSTEMDIAG::ReadRegister(CH4_CSR, slotNum, 1));
		printf("CH3_FORCEDAC = 0x%X\n", (unsigned)UTL_SYSTEMDIAG::ReadRegister(CH4_FORCEDAC, slotNum, 1));
		printf("CH4_CSR = 0x%X\n", (unsigned)UTL_SYSTEMDIAG::ReadRegister(CH4_CSR, slotNum, 1));
		printf("CH4_FORCEDAC = 0x%X\n", (unsigned)UTL_SYSTEMDIAG::ReadRegister(CH4_FORCEDAC, slotNum, 1));
	    }
	}

	//Measure I using the OVI
 	VI.MeasureIAverage(oviPin, measVal, -iExpClose);
	// If PADPS1 is forcing +current, the OVI will measure this as -current.
	measVal[SITE_1] *= -1.0;

	dlogMsg = (chanNum == 1) ? "OVI MeasI ANALOG 1 Bus relay CLOSED" : "OVI MeasI ANALOG 3 Bus relay CLOSED";
	DCV::GenericDlog::DLog(testBase,
			       slotNum, chanNum,
			       measVal[SITE_1], iExpClose, iExpClose - _limRelayClosedMeasI, iExpClose + _limRelayClosedMeasI,
			       DCV::DLOG_SCALE_AUTO, DCV::DLOG_UNIT_AMP,
			       dlogMsg.c_str(), 3);

	//Measure V using the PADPS1
 	VI.MeasureVAverage(firstPin, measVal, 0.0);

	dlogMsg = (chanNum == 1) ? "PADPS1 MeasV ANALOG 1 Bus relay CLOSED" : "PADPS1 MeasV ANALOG 3 Bus relay CLOSED";
	DCV::GenericDlog::DLog(testBase + 10,
			       slotNum, chanNum,
			       measVal[SITE_1], vExpClose, vExpClose - _limMeasV, vExpClose + _limMeasV,
			       DCV::DLOG_SCALE_AUTO, DCV::DLOG_UNIT_VOLT,
			       dlogMsg.c_str(), 3);

 	VI.MeasureVAverage(secondPin, measVal, 0.0);

	DCV::GenericDlog::DLog(testBase + 10,
			       slotNum, secondPinChan,
			       measVal[SITE_1], vExpClose, vExpClose - _limMeasV, vExpClose + _limMeasV,
			       DCV::DLOG_SCALE_AUTO, DCV::DLOG_UNIT_VOLT,
			       dlogMsg.c_str(), 3);

	VI.Gate(bothDpsPins, VI_GATE_OFF_HIZ);
	VI.Gate(oviPin, VI_GATE_OFF_LOZ);

	abusRlyCtl(slotNum, chanNum, false);  //Open ABUS relay

	VI.Gate(oviPin, VI_GATE_ON);
	VI.Gate(bothDpsPins, VI_GATE_ON);
	hwc.usDelay().wait(reg.getTag(3000).get());  //3mS delay

	if (DEBUG_PRINT_1_3 & (chanNum == 1))
	{
	    printf("AB_RELAY = 0x%X\n", (unsigned)UTL_SYSTEMDIAG::ReadRegister(AB_RELAY, slotNum, 1));
	}

 	VI.MeasureIAverage(oviPin, measVal, iExpOpen);
	// If PADPS1 is forcing +current, the OVI will measure this as -current.
	measVal[SITE_1] *= -1.0;

	dlogMsg = (chanNum == 1) ? "OVI MeasI ANALOG 1 Bus relay OPEN" : "OVI MeasI ANALOG 3 Bus relay OPEN";
	DCV::GenericDlog::DLog(testBase + 1000,
			       slotNum, chanNum,
			       measVal[SITE_1], iExpOpen, iExpOpen - _limRelayOpenMeasI, iExpOpen + _limRelayOpenMeasI,
			       DCV::DLOG_SCALE_AUTO, DCV::DLOG_UNIT_AMP,
			       dlogMsg.c_str(), 3);

	//Measure V using the PADPS1
 	VI.MeasureVAverage(firstPin, measVal, 5.0);

	dlogMsg = (chanNum == 1) ? "PADPS1 MeasV ANALOG 1 Bus relay OPEN" : "PADPS1 MeasV ANALOG 3 Bus relay OPEN";
	DCV::GenericDlog::DLog(testBase + 1010,
			       slotNum, chanNum,
			       measVal[SITE_1], vExpOpen, vExpOpen - _limMeasV, vExpOpen + _limMeasV,
			       DCV::DLOG_SCALE_AUTO, DCV::DLOG_UNIT_VOLT,
			       dlogMsg.c_str(), 3);

 	VI.MeasureVAverage(secondPin, measVal, 5.0);

	DCV::GenericDlog::DLog(testBase + 1010,
			       slotNum, secondPinChan,
			       measVal[SITE_1], vExpOpen, vExpOpen - _limMeasV, vExpOpen + _limMeasV,
			       DCV::DLOG_SCALE_AUTO, DCV::DLOG_UNIT_VOLT,
			       dlogMsg.c_str(), 3);

	VI.Gate(bothDpsPins, VI_GATE_OFF_HIZ);
	VI.Gate(oviPin, VI_GATE_OFF_LOZ);
	UTL_SYSTEMDIAG::WriteRegister(0x4C, oviSlotNum, 1, 0x7F);  //Open all ANALOG bus relay on OVI

	SYS.Disconnect(oviPin, bothDpsPins);
   }  //pin loop
    }  //slot loop

    return(true);
}  //TestAnalogBus_1_3_Relays

//Padps1ChkAnalogBusRelay::TestAnalogBus_2_4_Relays
//The objective of this test is to check the functionality of
//the relays that connect the instrument to the backplane analog bus
//
// Testing the analog bus relays is not straight-forward because of the
// way that they are connected:
// Analog 2 -> Sense HI ch1 and ch1
// Analog 4 -> Sense HI ch3 and ch4
//
// To test the SENSE path analog bus (ANALOG 2 / ANALOG 4) relays the
// following sequence is used. NOTE: the relay and channel numbers
// used below are for ANALOG 2.  For testing ANALOG 4 substitute:
//    a) PADPS ANALOG 4 relay for PADPS ANALOG 2 relay.
//    b) PADPS channels 3 & 4 for PADPS channels 1 & 2.
//    c) OVI ANALOG 3 relay for OVI ANALOG 1 relay.
//    d) OVI ANALOG 4 relay for OVI ANALOG 2 relay.
//    e) OVI channel 2 OVI channel 1.

// To test the force path (ANALOG 2 / ANALOG 4 relays) we will:
// SETUP: ANALOG 2 relay CLOSED.
// 1) Connect OVI channel 1 to analog bus via OVI ANALOG 1 and ANALOG 2 relays.
// 2) Close ANALOG 2 relay on PADPS1.
// 3) Connect analog bus ANALOG 2 to ANALOG 1 via K0, K8, and K9 on the SSBA.
// 4) Open channel 1 & 2 DIFF relays on PADPS1.
// 5) Program OVI FV/MI 5V, 50mA range.
// 6) Program PADPS1 channels 1 & 2 MV, 8V range.
// 7) Gate OFF PADPS1 channels 1 & 2.
// 8) Gate ON OVI channel 1.
// MEASURE: ANALOG 2 relay CLOSED.
// 1) Measure V on PADPS1 channels 1 & 2, expect 5V.
// SETUP: ANALOG 4 relay OPEN.
// 1) Gate OFF OVI channel 1.
// 2) Close ANALOG 2 relay on PADPS1.
// 3) Close channel 1 & 2 DIFF relays on PADPS1.
// 4) Gate ON OVI channel 1.
// MEASURE: ANALOG 4 relay OPEN.
// 1) Measure V on PADPS1 channels 1 & 2, expect 0V.
// CLEANUP:
// 1) Gate OFF OVI channel 1.
// 2) Open SSBA relays.
//
bool Padps1ChkAnalogBusRelay::TestAnalogBus_2_4_Relays(const utl_IPinML& ipins)
{
    LTXC::Core::HWContext &hwc( LTXC::Core::HWContext::getCurrentThreadHWContext());
    LTXC::Core::Register &reg(hwc.getRegister());

    std::string dlogMsg("");
    int slotNum, chanNum, testBase;
    int oviChanNum(1);
    unsigned diffRlyVal(0xFF);
    double vForce(5.0);
    bool testChan(false);
    FloatM measVal;
 
    std::vector<utl_IPinML> iPiMlVec;
    PADPS1_DiagUtil::StuffSlotVect(ipins, iPiMlVec);

    const PinML testPins(UTL_GetPinMLFromPgid(ipins.GetPgid()));

    VI.Disconnect(testPins);
    VI.Connect(testPins, VI_TO_DUT, VI_MODE_LOCAL);
    VI.Disconnect(testPins);

    VI.SetMeasureDelay (testPins, 5.04e-6);
    VI.SetMeasureSamples (testPins, 1);

    VI.Gate(testPins, VI_GATE_OFF_HIZ);
    VI.SetClampsI(testPins, 0.001, -0.001);
    VI.ForceV(testPins, 0.0, 8.0);

    StiSba *sba = (StiSba*) GetIDriverPointer(TH_SLOT_SBA);
    int sbaSlotPrev(-1);
    UINT sbaSlot(-1);

    for (std::vector<utl_IPinML>::iterator slotIter(iPiMlVec.begin()); slotIter != iPiMlVec.end(); ++slotIter)
    {
	int numSlotChans = (*slotIter).GetNumPins();//0;
	utl_IPinMLIter ipinIter((*slotIter).Begin());
	slotNum = (*ipinIter).GetBoardSlot();
//	sbaSlot = SbaSlotForCageSlot(slotNum);

	if (numSlotChans < 2)
	{
	    cout << "ATTENTION!!!!!  Slot " << slotNum << " has less than the required 2 pins selected for this test. Only "
		 << numSlotChans
		 << " found in this slot." << endl;
	    continue;
	}

	bool chan1Found(false);
	bool chan3Found(false);

	for (; !ipinIter.End(); ++ipinIter)
	{
	    testChan = true;
	    chanNum = (*ipinIter).GetTesterBusResourceItem().getInstrRelativeId()+1;

	    if (chanNum > 4)
		continue;  //channels 5 - 8 not tested

	switch (chanNum)
	{
	case 1:
	    oviChanNum = 1;  //For ANALOG2 test
	    diffRlyVal = 0xFC;
	    testBase = 5000;
		chan1Found = true;
	    break;
	case 3:
	    oviChanNum = 2;  //For ANALOG4 test
	    diffRlyVal = 0xF3;
	    testBase = 7000;
		chan3Found = true;
		break;
	    }

	    const PinM firstPin(UTL_GetPinMFromPgid((*ipinIter).GetPgid()));
	    utl_IPinMLIter secondPinIter(ipinIter);
	    secondPinIter++;

	    const PinM secondPin(UTL_GetPinMFromPgid((*secondPinIter).GetPgid()));
	    const PinML bothDpsPins(firstPin + secondPin);
	    int secondPinChan((*secondPinIter).GetTesterBusResourceItem().getInstrRelativeId()+1);

	    checkChans(slotNum, chanNum, secondPinChan, chan1Found, chan3Found, testChan);

	    if (!testChan)
		continue;

	sbaSlot = SbaSlotForCageSlot(slotNum);
	if (sbaSlot !=sbaSlotPrev)
	{ // only do this once per SSBA slot (once per cage)
	    sba->BoardInit(sbaSlot);
	    hwc.usDelay().wait(reg.getTag(1000).get());

	    // connect ANALOG 1 -> CAL FL -> CAL SL -> ANALOG 2 via
	    sba->SetCalBusRelay( sbaSlot, SBA_RELAY_LO_FORCE_ANA1, SBA_RELAY_CLOSE); //SSBA relay K8
	    sba->SetCalBusRelay( sbaSlot, SBA_RELAY_LO_SENSE_ANA2, SBA_RELAY_CLOSE); //SSBA relay K9
	    sba->SetKelvinRelay( sbaSlot, SBA_KELVIN_LO, SBA_RELAY_CLOSE);           //SSBA relay K0
	    sbaSlotPrev=sbaSlot;
	}

	if (DEBUG_PRINT_2_4)
	{
	    printf("chanNum = %d\n", chanNum);
	    printf("secondPinChan = %d\n", secondPinChan);
	}

	int rlyNum = (chanNum == 1) ? 2 : 4;
	abusRlyCtl(slotNum, rlyNum, true);  //CLOSE ABUSx relay
	UTL_SYSTEMDIAG::WriteRegister(DIFF_RELAY, slotNum, 1, diffRlyVal);  //OPEN "DIFF" relays

	const PinM oviPin(PADPS1_DiagUtil::getOviPin(firstPin, oviChanNum));
	VI.SetMeasureSamples (oviPin, 1);
	int oviSlotNum(PADPS1_DiagUtil::getOviSlot(oviPin));
	if (DEBUG_PRINT_2_4)
	{
	    printf("oviChanNum = %d\n", oviChanNum);
	    printf("oviSlotNum = %d\n", oviSlotNum);
	}

	//Close PADPS CALBUS relay, Init and connect OVI
	VI.InitializeMeasure(oviPin);
	VI.InitializeMeasure(bothDpsPins);

	SYS.Connect(oviPin, SYS_PATH_INSTRUMENT, SYS_VI_MODE_LOCAL,
		    bothDpsPins, SYS_PATH_INSTRUMENT, SYS_VI_MODE_LOCAL);

	UTL_SYSTEMDIAG::WriteRegister(CA_RELAY, slotNum, 1, 0);  //Open all cal bus relays

	if (chanNum == 1)
	    UTL_SYSTEMDIAG::WriteRegister(0x4C, oviSlotNum, 1, 0x7C);  //Connect ANALOG1 & ANALOG2 on OVI
	else
	    UTL_SYSTEMDIAG::WriteRegister(0x4C, oviSlotNum, 1, 0x73);  //Connect ANALOG3 & ANALOG4 on OVI

	if (DEBUG_PRINT_2_4)
	{
	    printf("ALARM = 0x%X\n", (unsigned)UTL_SYSTEMDIAG::ReadRegister(ALARM, slotNum, 1));
	    printf("AB_RELAY = 0x%X\n", (unsigned)UTL_SYSTEMDIAG::ReadRegister(AB_RELAY, slotNum, 1));
	    printf("CA_RELAY = 0x%X\n", (unsigned)UTL_SYSTEMDIAG::ReadRegister(CA_RELAY, slotNum, 1));
	}

	VI.Force(oviPin, VI_FORCE_V, vForce, 8.0, 50e-3, -50e-3);

	VI.Gate(oviPin, VI_GATE_ON);
	hwc.usDelay().wait(reg.getTag(3000).get());  //3mS delay

	if (DEBUG_PRINT_2_4)
	{
	    printf("PADPS1 GATEON = 0x%X\n", (unsigned)UTL_SYSTEMDIAG::ReadRegister(GATEON, slotNum, 1));
	}

	//Measure V using the PADPS1
 	VI.MeasureVAverage(firstPin, measVal, vForce);

	dlogMsg = (chanNum == 1) ? "PADPS1 MeasV ANALOG 2 Bus relay CLOSED" : "PADPS1 MeasV ANALOG 4 Bus relay CLOSED";
	DCV::GenericDlog::DLog(testBase,
			       slotNum, chanNum,
			       measVal[SITE_1], vForce, vForce - _limMeasV, vForce + _limMeasV,
			       DCV::DLOG_SCALE_AUTO, DCV::DLOG_UNIT_VOLT,   //INT HEX16,
			       dlogMsg.c_str(), 3);

 	VI.MeasureVAverage(secondPin, measVal, 5.0);

	DCV::GenericDlog::DLog(testBase,
			       slotNum, secondPinChan,
			       measVal[SITE_1], vForce, vForce - _limMeasV, vForce + _limMeasV,
			       DCV::DLOG_SCALE_AUTO, DCV::DLOG_UNIT_VOLT,   //INT HEX16,
			       dlogMsg.c_str(), 3);

	VI.Gate(oviPin, VI_GATE_OFF_LOZ);

	abusRlyCtl(slotNum, chanNum, false);  //Open ABUS relay
	hwc.usDelay().wait(reg.getTag(3000).get());  //3mS delay to eliminate glitch
	UTL_SYSTEMDIAG::WriteRegister(DIFF_RELAY, slotNum, 1, 0xFF);  //CLOSE "DIFF" relays

	VI.Gate(oviPin, VI_GATE_ON);
	hwc.usDelay().wait(reg.getTag(3000).get());  //3mS delay

	if (DEBUG_PRINT_2_4 & (chanNum == 1))
	{
	    printf("AB_RELAY = 0x%X\n", (unsigned)UTL_SYSTEMDIAG::ReadRegister(AB_RELAY, slotNum, 1));
	}

	//Measure V using the PADPS1
 	VI.MeasureVAverage(firstPin, measVal, 0.0);

	dlogMsg = (chanNum == 1) ? "PADPS1 MeasV ANALOG 2 Bus relay OPEN" : "PADPS1 MeasV ANALOG 4 Bus relay OPEN";
	DCV::GenericDlog::DLog(testBase + 1000,
			       slotNum, chanNum,
			       measVal[SITE_1], 0.0e-3, -_limMeasV, _limMeasV,
			       DCV::DLOG_SCALE_AUTO, DCV::DLOG_UNIT_VOLT,   //INT HEX16,
			       dlogMsg.c_str(), 3);

 	VI.MeasureVAverage(secondPin, measVal, 0.0);

	DCV::GenericDlog::DLog(testBase + 1000,
			       slotNum, secondPinChan,
			       measVal[SITE_1], 0.0e-3, -_limMeasV, _limMeasV,
			       DCV::DLOG_SCALE_AUTO, DCV::DLOG_UNIT_VOLT,   //INT HEX16,
			       dlogMsg.c_str(), 3);

	SYS.Disconnect(oviPin, bothDpsPins);

	sbaSlotPrev = sbaSlot;
    }  //pin loop
    }  //slot loop

    return(true);
}  //TestAnalogBus_2_4_Relays

//-----------------------------------------------------------------------------
// This method is where the task is performed.
DiagStatus Padps1ChkAnalogBusRelay::Execute(const utl_IPinML& ipins)
{
    GenericDlog::useRegistry(PADPS1_ck_Registry);
    GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());

    DiagSupportLib::GetTaskParameter("LimMeasV", _limMeasV,  0.0);
    DiagSupportLib::GetTaskParameter("LimRelayOpenMeasI", _limRelayOpenMeasI, 0.0);
    DiagSupportLib::GetTaskParameter("LimRelayClosedMeasI", _limRelayClosedMeasI, 0.0);

    const PinML testPins(UTL_GetPinMLFromPgid(ipins.GetPgid()));
    VI.Disconnect(testPins);
    VI.Connect(testPins, VI_TO_DUT, VI_MODE_LOCAL);
    VI.Disconnect(testPins);

    TestAnalogBus_1_3_Relays(ipins);
    TestAnalogBus_2_4_Relays(ipins);

    return(DIAGSTATUS_PASS);
}

//-----------------------------------------------------------------------------
// This method is where Hardware cleanup is done (also called when user presses reset).
void Padps1ChkAnalogBusRelay::TaskCleanup(const utl_IPinML& iPins)
{
    int slotNum(-1);
    int sbaSlot(-1);
    int sbaSlotPrev(-1);

    int pgid = iPins.GetPgid();
    PinML dpsPins = UTL_GetPinMLFromPgid(pgid);
    const Core::Resource groupRsrc(iPins.GetFilteredTesterBusResource());
    StiSba *sba = (StiSba*) GetIDriverPointer(TH_SLOT_SBA);

    for (Core::SlotRsrcIter slotItr(groupRsrc); !slotItr.atEnd(); ++slotItr)
    {
	slotNum = slotItr.getSlotId();

	UTL_SYSTEMDIAG::WriteRegister(CA_RELAY, slotNum, 1, 0);

 	sbaSlot = SbaSlotForCageSlot(slotNum);
	if (sbaSlot !=sbaSlotPrev)
	{ // only do this once per SSBA slot (once per cage)
	    sba->BoardInit(sbaSlot);

	    sba->SetCalBusRelay( sbaSlot, SBA_RELAY_LO_FORCE_ANA1, SBA_RELAY_OPEN); //SSBA relay K8
	    sba->SetCalBusRelay( sbaSlot, SBA_RELAY_LO_SENSE_ANA2, SBA_RELAY_OPEN); //SSBA relay K9
	    sba->SetKelvinRelay( sbaSlot, SBA_KELVIN_LO, SBA_RELAY_OPEN);           //SSBA relay K0
	    sbaSlotPrev=sbaSlot;

	    utl_IPinMLIter ipinIter(iPins.Begin());
	    const PinM firstPin(UTL_GetPinMFromPgid((*ipinIter).GetPgid()));
	    const PinM oviPin1(PADPS1_DiagUtil::getOviPin(firstPin, 1));
	    const PinM oviPin2(PADPS1_DiagUtil::getOviPin(firstPin, 2));
	    VI.Initialize(oviPin1);
	    VI.Initialize(oviPin2);
	}
	sbaSlotPrev = sbaSlot;
    }

    VI.Initialize(dpsPins);
    utl_IPinMLIter ipinIter(iPins.Begin());
    slotNum = (*ipinIter).GetBoardSlot();
    UTL_SYSTEMDIAG::WriteRegister(CA_RELAY, slotNum, 1, 0);  //Open all cal bus relays
 
//__TO_DO__
//Add to cleanup
//    VI.Gate(bothDpsPins, VI_GATE_OFF_HIZ);
//    VI.Gate(oviPin, VI_GATE_OFF_LOZ);
//    UTL_SYSTEMDIAG::WriteRegister(0x4C, oviSlotNum, 1, 0x7F);  //Open all ANALOG bus relay on OVI
}

//-----------------------------------------------------------------------------
// This method is called when the characterization parameters are modified and should be used to validate the input values for the characterization parameters.
void Padps1ChkAnalogBusRelay::UpdateCharParams(const utl_IPinML& iPins)
{
   DCV_TRACE_BEGIN("UpdateCharParams")

   DCV_TRACE_END("UpdateCharParams")
}
