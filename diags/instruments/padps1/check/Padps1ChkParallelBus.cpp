// Copyright (C) Excerra Corporation 2016
//               All Rights Reserved
//
// File: Padps1ChkParallelBus.cpp
// Description: Padps1ChkParallelBus DCV source file
//

#include "Padps1ChkParallelBus.h"
#include "Padps1ChkIDRegistry.h"      // for localRegistry[]
#include "common/PADPS1_Cal_Vrf_TestID_Registry.h"      // for localRegistry[]
//#include "PinGroupFilter.h"

#include "common/PADPS1_DiagUtil.h"

#include <stdio.h> // for sprintf


#include "UnisonDiagnosticDrivers.h"
#include "utl_PinML.h"  // utl_IPinMLIter
#include "Sba/Sba.h"
#include "InitTester.h"               // For GetIDriverPointer()

#include "UDSDiagSupport.h"   // DiagSupportLib::GetTaskParameter

namespace {
    const int DEBUG_PRINT(0);
    const int DEBUG_PRINT_PINS(0);

    const int MEAS_V_MASTER(0);
    const int MEAS_I_SLAVES(0);

    bool _isVerify(false);

    double _gb2HiLimPercent(100.0);
    double _gb2LoLimPercent(100.0);
    double _gb4HiLimPercent(100.0);
    double _gb4LoLimPercent(100.0);
    double _gb8HiLimPercent(100.0);
    double _gb8LoLimPercent(100.0);
    double _perPinHiLimPercent(100.0);
    double _perPinLoLimPercent(100.0);

    StiSba *sba;
};

using namespace DCV;
using namespace LTXC::XSeries_PADPS1::BIG::PADPS1;

//-----------------------------------------------------------------------------
// This method is where parameters are initialized.
void Padps1ChkParallelBus::InitParams(const utl_IPinML& pins)
{
   DCV_TRACE_BEGIN("InitParams")

   DCV_TRACE_END("InitParams")
}

//-----------------------------------------------------------------------------
// This method is where Hardware setup is done.
void Padps1ChkParallelBus::TaskSetup(const utl_IPinML&)
{
   DCV_TRACE_BEGIN("Setup")

   DCV_TRACE_END("Setup")
}

void Padps1ChkParallelBus::regDump(int slotNum, int chanNum, const PinM &masterPin)
{
    UTL_SYSTEMDIAG::ReadRegister(ALARM, slotNum, 1);  //dummy read to clear alarm
    cout << "ALARM = 0x" << hex <<  UTL_SYSTEMDIAG::ReadRegister(ALARM, slotNum, 1) << dec << endl;

    cout << "GATEON = 0x" << hex <<  UTL_SYSTEMDIAG::ReadRegister(GATEON, slotNum, 1) << dec << endl;
    cout << "FO_RELAY = 0x" << hex <<  UTL_SYSTEMDIAG::ReadRegister(FO_RELAY, slotNum, 1) << dec << endl;
    cout << "SE_RELAY = 0x" << hex <<  UTL_SYSTEMDIAG::ReadRegister(SE_RELAY, slotNum, 1) << dec << endl;
    cout << "AB_RELAY = 0x" << hex <<  UTL_SYSTEMDIAG::ReadRegister(AB_RELAY, slotNum, 1) << dec << endl;
    cout << "CA_RELAY = 0x" << hex <<  UTL_SYSTEMDIAG::ReadRegister(CA_RELAY, slotNum, 1) << dec << endl;
    cout << "DIFF_RELAY = 0x" << hex <<  UTL_SYSTEMDIAG::ReadRegister(DIFF_RELAY, slotNum, 1) << dec << endl;
    unsigned csrReg = PADPS1_DiagUtil::getChannelRegAddr(masterPin, CH1_CSR);
    cout << "CH" << chanNum << "_CSR = 0x" << hex <<  UTL_SYSTEMDIAG::ReadRegister(csrReg, slotNum, 1) << dec << endl;
    csrReg = PADPS1_DiagUtil::getChannelRegAddr(masterPin, PAR_CSR_1);
    cout << "PAR_CSR_" << chanNum << "= 0x" << hex <<  UTL_SYSTEMDIAG::ReadRegister(csrReg, slotNum, 1) << dec << endl;
    unsigned compReg = PADPS1_DiagUtil::getChannelRegAddr(masterPin, CH1_COMP);
    cout << "CH" << chanNum << "_COMP = 0x" << hex <<  UTL_SYSTEMDIAG::ReadRegister(compReg, slotNum, 1) << dec << endl;
    cout << "ISHARE_INTERNAL = 0x" << hex <<  UTL_SYSTEMDIAG::ReadRegister(ISHARE_INTERNAL, slotNum, 1) << dec << endl;
    cout << "ISHARE_EXTERNAL = 0x" << hex <<  UTL_SYSTEMDIAG::ReadRegister(ISHARE_EXTERNAL, slotNum, 1) << dec << endl;

    cout << endl << "SBA CalBus relays (0x23) = 0x" << hex <<  UTL_SYSTEMDIAG::ReadRegister(0x23, 1, 1) << dec << endl;
    cout << "SBA AnalogBus->DUT relays (0x24) = 0x" << hex <<  UTL_SYSTEMDIAG::ReadRegister(0x24, 1, 1) << dec << endl;
    cout << "SBA PMU/AnalogBus relays (0x25) = 0x" << hex <<  UTL_SYSTEMDIAG::ReadRegister(0x25, 1, 1) << dec << endl << endl;

//	GenericDlog::DLog(12345, slotNum, chanNum,
//			  0,  1, 1, 1,
//			  DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_NONE,
//			  "BREAK after regDump", 0);
};


//MakePinGroup - Takes a slot worth of pins and splits them
//according to gangByNum, putting the resulting utl_IPinMLs
//into iPiMlVecGangBy
void Padps1ChkParallelBus::makePinGroup(const utl_IPinML& ipins,
					std::vector<utl_IPinML>& iPiMlVecGangBy,
					int gangByNum)
{
    PinML slotPinML;
    int chanNum(0);
    int numGroups(0);
    int firstChanNum(0);
    bool firstChan(true);

    switch (gangByNum)
    {
    case 2:
    case 4:
	for (utl_IPinMLIter iPinIter (ipins.Begin()); !iPinIter.End(); ++iPinIter)
	{
	    PinM tempPinM(utl_PinMCast((*iPinIter).GetPgid()));
	    if (tempPinM.ValidPin())
	    {
		chanNum = (*iPinIter).GetTesterBusResourceItem().getInstrRelativeId()+1;
		if (DEBUG_PRINT_PINS)
		{ cout << "MakePinGroup by " << gangByNum << ", adding " <<"  channel " << chanNum << " to group " << numGroups << endl; }
		slotPinML += tempPinM;
		if (firstChan)
		{
		    firstChanNum = chanNum;
		    firstChan = false;
		}

	    if ((chanNum != 1) && ((chanNum % gangByNum) == 0))
	    {
		iPiMlVecGangBy.push_back(UTL_GetInternalPinML(slotPinML));
		slotPinML.Clear();
		numGroups++;
	    }
	    }
	}
	break;
    case 8:
	for (utl_IPinMLIter iPinIter (ipins.Begin()); !iPinIter.End(); ++iPinIter)
	{
	    PinM tempPinM(utl_PinMCast((*iPinIter).GetPgid()));
	    if (tempPinM.ValidPin())
	    {
		slotPinML += tempPinM;
		if (firstChan)
		{
		    firstChanNum = chanNum;
		    firstChan = false;
		}
	    }
	}
	iPiMlVecGangBy.push_back(UTL_GetInternalPinML(slotPinML));
	slotPinML.Clear();
	break;
    default:
	return;
    }
}

void Padps1ChkParallelBus::setupSba(int sbaSlot, int sbaSlotPrev, bool closeRel)
{
    if (sbaSlotPrev != -1)
    {
	if (DEBUG_PRINT)
	{ cout << "setupSba : Clearing previous SBA slot " << sbaSlotPrev << endl; }
	sba->BoardInit(sbaSlotPrev); //Open relays on previous cage
    }

    if (closeRel)
    {
	if (DEBUG_PRINT)
	{ cout << "Connecting relays on SBA slot " << sbaSlot << endl; }

	// Connect the channel to a 200K ohm resistor on the SBA via the CAL bus.
	// The path is INST_FH_Cal -> K4 -> SBA_FH_Cal -> K21 -> 200K -> SBA_FL -> K14 -> GND
	sba->SetCalBusRelay(sbaSlot, SBA_RELAY_HI_FORCE_CAL, SBA_RELAY_CLOSE); //SSBA relay K4
	sba->SetCalBusRelay(sbaSlot, SBA_RELAY_LO_FORCE_CAL, SBA_RELAY_CLOSE); //SSBA relay K3

//sba->SetCalBusRelay(sbaSlot, SBA_RELAY_HI_SENSE_CAL, SBA_RELAY_CLOSE); //SSBA relay K5 (
//sba->SetCalBusRelay(sbaSlot, SBA_RELAY_LO_SENSE_CAL, SBA_RELAY_CLOSE); //SSBA relay K2

	sba->SetPmuCalRelay(sbaSlot, SBA_RELAY_PMU_HI, SBA_RELAY_CLOSE); //SSBA relay K21 (FH -> 200K ohm resistor -> FL)
//sba->SetPmuCalRelay(sbaSlot, SBA_RELAY_PMU_LO, SBA_RELAY_CLOSE); //SSBA relay K22 (FH -> 20K ohm resistor -> FL)

//sba->SetKelvinRelay(sbaSlot, SBA_KELVIN_LO, SBA_RELAY_CLOSE); //SSBA relay K0 (SBA_FL_Cal -> SBA_SL_Cal)
//sba->SetKelvinRelay(sbaSlot, SBA_KELVIN_HI, SBA_RELAY_CLOSE); //SSBA relay K1 (SBA_FH_Cal -> SBA_SH_Cal)

//sba->SetCalBusRelay(sbaSlot, SBA_RELAY_LO_FORCE_GND, SBA_RELAY_CLOSE); //SSBA relay K14  (SBA_FL_Cal -> GND)
//sba->SetCalBusRelay(sbaSlot, SBA_RELAY_LO_SENSE_GND, SBA_RELAY_CLOSE); //SSBA relay K15  (SBA_SL_Cal -> GND)

//if you want to MV using DMM close these two
//sba->SetDVMRelay    (sbaSlot, SSBA_RELAY_HF_DVM, SBA_RELAY_CLOSE);     //SSBA K18 (SBA_FH_Cal -> DMM_FH)
//sba->SetDVMRelay    (sbaSlot, SSBA_RELAY_LF_DVM, SBA_RELAY_CLOSE);     //SSBA K17 (SBA_FL_Cal -> DMM_FL)
    }
    else 
    {
	if (DEBUG_PRINT)
	{ cout << "setupSba : Clearing SBA slot " << sbaSlot << endl; }
	sba->BoardInit(sbaSlot);
    }
}

void Padps1ChkParallelBus::setupCompensation(const utl_IPinML& ipins)
{
    int chanNum(0);
    for (utl_IPinMLIter iPinIter (ipins.Begin()); !iPinIter.End(); ++iPinIter)
    {
        PinM const pin(UTL_GetPinMFromPgid((*iPinIter).GetPgid()));

	chanNum = (*iPinIter).GetTesterBusResourceItem().getInstrRelativeId()+1;
	PADPS1_DiagUtil::setCompensation(pin,
					 PADPS1_DiagUtil::PADPS1_COMP_GAIN1_X0,
					 PADPS1_DiagUtil::PADPS1_COMP_GAIN2_X1P5,
					 PADPS1_DiagUtil::PADPS1_COMP_TIME_50US,
					 false);
    }
}

void popSlaveList(const utl_IPinML& ipins,
		  PinML &slavePins,
		  int masterChan,
		  int gangByNum)
{
    int chanNum;

    for (utl_IPinMLIter iPinIter (ipins.Begin()); !iPinIter.End(); ++iPinIter)
    {
	chanNum = (*iPinIter).GetTesterBusResourceItem().getInstrRelativeId()+1;
	if (chanNum == masterChan)
	    slavePins += UTL_GetPinMFromPgid((*iPinIter).GetPgid());

	switch (gangByNum)
	{
	case 2:
	    {
		chanNum = (*iPinIter).GetTesterBusResourceItem().getInstrRelativeId()+1;
		if (chanNum == (masterChan + 1))
		{
		    slavePins += UTL_GetPinMFromPgid((*iPinIter).GetPgid());
		    return;
		}
	    }
	break;
	case 4:
	    {
		switch(masterChan)
		{
		case 1:
		    if ((chanNum > 1) && (chanNum < 5))
		    {
			slavePins += UTL_GetPinMFromPgid((*iPinIter).GetPgid());
		    }
		    break;
		case 5:
		    if (chanNum > 5)
		    {
			slavePins += UTL_GetPinMFromPgid((*iPinIter).GetPgid());
		    }
		    break;
		}
	    }
	break;
	case 8:
	    {
		if (masterChan == 1)
		{
		    if ((*iPinIter).GetTesterBusResourceItem().getInstrRelativeId() > 0)
			slavePins += UTL_GetPinMFromPgid((*iPinIter).GetPgid());
		}
	    }
	break;
	}  //switch gangByNum
    }  //pin loop
}

// This method is where the task is performed.
void Padps1ChkParallelBus::runTest(const utl_IPinML& ipins, int gangByNum)
{
    double iMax(1.0); // none gang
    double const vForce(8.0);
    double const vRange(8.0);
    double const vMax(8.0);
    double const iClamp(200e-3);
    double const imRange(100e-3);
    double const resVal(200e3); // 200 K Ohms on SSBA
    double iLoad(vMax / resVal);  //40uA for 8V
    double iNom(iLoad / gangByNum); // current / number of channels
    double iLoLim, iHiLim;
    double iSubLoLim, iSubHiLim;
    int slotNum, chanNum;
    int testNum(0);
    int const samples(1);
    std::vector<int> masterChans;
    std::vector<int> slaveChans;
    std::ostringstream OSS;

    if (DEBUG_PRINT)
    { cout << "RunTest gangByNum " << gangByNum << endl; }

    double GangByHiLimPercent(1);
    double GangByLoLimPercent(1);

    switch (gangByNum)
    {
    case 2:
	iMax = 2.0; // ganged by 2
	masterChans.push_back(1);
	masterChans.push_back(3);
	masterChans.push_back(5);
	masterChans.push_back(7);
	GangByLoLimPercent = _gb2LoLimPercent / 100;
	GangByHiLimPercent = _gb2HiLimPercent / 100;
	testNum = 1000;
	break;
    case 4:
	iMax = 4.0; // ganged by 4
	masterChans.push_back(1);
	masterChans.push_back(5);
	GangByLoLimPercent = _gb4LoLimPercent / 100;
	GangByHiLimPercent = _gb4HiLimPercent / 100;
	testNum = 2000;
	break;
    case 8:
	iMax = 8.0; // ganged by 8 
	masterChans.push_back(1);
	GangByLoLimPercent = _gb8LoLimPercent / 100;
	GangByHiLimPercent = _gb8HiLimPercent / 100;
	testNum = 3000;
	// SPR173596:  reduce voltage (and Imeas range) for improved accuracy with
	// gang by 8.
	iLoad = (4.0 / resVal);  // 20uA for 4V
	iNom = (iLoad / gangByNum); // current / number of channels
	break;
    }

    iLoLim = iLoad * GangByLoLimPercent;
    iHiLim = iLoad * GangByHiLimPercent;
    iSubLoLim = iNom * (_perPinLoLimPercent / 100);
    iSubHiLim = iNom * (_perPinHiLimPercent / 100);

    unsigned calRly(0);

    for (utl_IPinMLIter iPinIter (ipins.Begin()); !iPinIter.End(); ++iPinIter)
    {
	slotNum = (*iPinIter).GetBoardSlot();
	chanNum = (*iPinIter).GetTesterBusResourceItem().getInstrRelativeId()+1;

	std::vector<int>::iterator masterIter(std::find(masterChans.begin(),  masterChans.end(), chanNum));
	if (masterIter != masterChans.end())
	{
	    if (DEBUG_PRINT_PINS)
	    { cout << "testing master chanNum " << chanNum;
		cout << ", imRange = " << imRange;
		cout << ", IMAX = " << iMax;
		cout << "A,  ICLAMP = " << iClamp;
		cout << "A,  VMAX = " << vMax << "V" << endl; }

	    switch (chanNum)
	    {
	    case 1:
		switch(gangByNum)
		{
		case 2:
		    slaveChans.push_back(2);
		    calRly = 0x3;
		    break;
		case 4:
		    slaveChans.push_back(2);
		    slaveChans.push_back(3);
		    slaveChans.push_back(4);
		    calRly = 0xF;
		    break;
		case 8:
		    slaveChans.push_back(2);
		    slaveChans.push_back(3);
		    slaveChans.push_back(4);
		    slaveChans.push_back(5);
		    slaveChans.push_back(6);
		    slaveChans.push_back(7);
		    slaveChans.push_back(8);
		    calRly = 0xFF;
		    break;
		}
		break;
	    case 3:
		switch(gangByNum)
		{
		case 2:
		    slaveChans.push_back(4);
		    calRly = 0xC;
		    break;
		}
		break;
	    case 5:
		switch(gangByNum)
		{
		case 2:
		    slaveChans.push_back(6);
		    calRly = 0x30;
		    break;
		case 4:
		    slaveChans.push_back(6);
		    slaveChans.push_back(7);
		    slaveChans.push_back(8);
		    calRly = 0xF0;
		    break;
		}
		break;
	    case 7:
		switch(gangByNum)
		{
		case 2:
		    slaveChans.push_back(8);
		    calRly = 0xC0;
		    break;
		}
		break;
	    }

	    PinM const masterPin(UTL_GetPinMFromPgid((*iPinIter).GetPgid()));

	    VI.Gate(masterPin, VI_GATE_OFF_HIZ);
	    VI.SetConfig(masterPin, vMax, iMax);  //put in gang-by-x mode

	    VI.Disconnect(masterPin); 
	    if (gangByNum == 8)
	        VI.Force(masterPin, VI_FORCE_V, 0.0, vRange, iClamp, -iClamp);
	    else
	        VI.Force(masterPin, VI_FORCE_V, 0.0, 4.0, iClamp, -iClamp);
	    VI.InitializeMeasure(masterPin);
	    VI.SetMeasureSamples(masterPin, samples);
	    VI.SetMeasureDelay (masterPin, 5.04e-6);

	    //NOTE: These next two writes mimic hcovi->ConnectLocalGroundSense
	    UTL_SYSTEMDIAG::WriteRegister(SE_RELAY, slotNum, 1, 0x8000);  //enable local ground sense, replaces ConnectDZ
	    UTL_SYSTEMDIAG::WriteRegister(AB_RELAY, slotNum, 1, 0x10);     //cal bus FL -> GND on PADPS

	    if (gangByNum == 8)
	        VI.SetMeasureIRange(masterPin, 5e-6);
	    else
	        VI.SetMeasureIRange(masterPin, 50e-6);

	    setupCompensation(ipins);

	    if (gangByNum == 8)
	        VI.Force(masterPin, VI_FORCE_V, 4.0, 4.0, iClamp, -iClamp);
	    else
	        VI.Force(masterPin, VI_FORCE_V, vForce, vRange, iClamp, -iClamp);

	    //SPR 164526 - Move cal relay connect to here per H. Vo
	    UTL_SYSTEMDIAG::WriteRegister(CA_RELAY, slotNum, 1, calRly);  //hook up cal bus on all sub-channels.
	    Cosmos::MicroSecDelay::wait(3000);

	    VI.Gate(masterPin, VI_GATE_ON);

	    //NOTE: This is NOT in HCOVI checker
	    if (MEAS_V_MASTER)
	    {
		VI.SetMeasureVRange(masterPin, vRange);
		Cosmos::MicroSecDelay::wait(3000);

		FloatM vMeas;
		VI.MeasureVAverage(masterPin, vMeas, vForce);
		double lowlim = 7.5;
		double hilim  = 8.25;
		if (gangByNum == 8) {
			lowlim = 3.5;
			hilim  = 4.5;
		}
		OSS << "MeasureV Master channel " << chanNum << endl;
		GenericDlog::DLog(testNum + 500, slotNum, chanNum,
				  vMeas[SITE_1],  0.0, lowlim, hilim, //vMaxLow, vMaxHigh,
				  DCV::DLOG_SCALE_AUTO, DCV::DLOG_UNIT_VOLT,
				  OSS.str().c_str(), 3);

		OSS.clear();
		OSS.str("");
	    }

//	    regDump(slotNum, chanNum, masterPin);
	    Cosmos::MicroSecDelay::wait(300000);

	    FloatM iMeas;
	    VI.MeasureIAverage(masterPin, iMeas, iLoad);

	    OSS << "Gang by " << gangByNum << ", MeasureI Master channel " << chanNum << endl;
	    GenericDlog::DLog(testNum, slotNum, chanNum,
			      iMeas[SITE_1], iLoad, iLoLim, iHiLim,				
			      DCV::DLOG_SCALE_AUTO, DCV::DLOG_UNIT_AMP,
			      OSS.str().c_str(), 3);

		PinML slavePinML;
	    FloatM2D gangRes;
	    FloatM2D simRes; //(40.12e-6, 40.23e-6, 40.34e-6, 40.45e-6, 40.56e-6, 40.67e-6, 40.78e-6, 40.89e-6);
	    gangRes.Resize(gangByNum, 1);
	    simRes.Resize(gangByNum, 1);
	    if (gangByNum == 2)
	    {
		simRes[SITE_1][0][0] = 20.012e-6;
		simRes[SITE_1][1][0] = 20.023e-6;
	    }
	    else if (gangByNum == 4)
	    {
		simRes[SITE_1][0][0] = 10.012e-6;
		simRes[SITE_1][1][0] = 10.023e-6;
		simRes[SITE_1][2][0] = 10.034e-6;
		simRes[SITE_1][3][0] = 10.045e-6;
	    }
	    else if (gangByNum == 8)
	    {
		simRes[SITE_1][0][0] = 2.512e-6;
		simRes[SITE_1][1][0] = 2.523e-6;
		simRes[SITE_1][2][0] = 2.534e-6;
		simRes[SITE_1][3][0] = 2.545e-6;
		simRes[SITE_1][4][0] = 2.556e-6;
		simRes[SITE_1][5][0] = 2.567e-6;
		simRes[SITE_1][6][0] = 2.578e-6;
		simRes[SITE_1][7][0] = 2.589e-6;
	    }

//	    for (RFloatS2DIter gang2Iter(simRes[SITE_1].Begin());  !gang2Iter.End(); ++gang2Iter)
//	    {
//		for (RFloatS1DIter gangIter((*gang2Iter).Begin());  !gangIter.End(); ++gangIter)
//		{
//		    cout << "sim value = " << (*gangIter) << endl;
//		}
//	    }

		popSlaveList(ipins, slavePinML, chanNum, gangByNum);
	    VIDIAG.ReadMeasureGanged (slavePinML, gangRes, simRes);

	    double totalI(0.0);
	    PinMLIter slaveIter(slavePinML.Begin());	
	    for (RFloatS2DIter gang2Iter(gangRes[SITE_1].Begin()); //, PinMLIter slaveIter(slavePinML.Begin());
		 !gang2Iter.End();
		 ++gang2Iter, ++slaveIter)
	    {
		for (RFloatS1DIter gangIter((*gang2Iter).Begin());  !gangIter.End(); ++gangIter)
		{
		    PinM slavePin(*slaveIter);
		    utl_IPinML iPin = UTL_GetInternalPinML(slavePin);
		    utl_IPinMLIter tmpIter(iPin.Begin());
		    int slaveChan = (*tmpIter).GetTesterBusResourceItem().getInstrRelativeId()+1;

		    OSS.clear();
		    OSS.str("");
		    OSS << "Gang by " << gangByNum << ", MeasureI Sub-channel " << slaveChan << endl;
		    GenericDlog::DLog(testNum + 100, slotNum, slaveChan,
				      (*gangIter),  iNom, iSubLoLim, iSubHiLim,				
				      DCV::DLOG_SCALE_AUTO, DCV::DLOG_UNIT_AMP,
				      OSS.str().c_str(), 3);
		    totalI += (*gangIter);

		}
	    }
	    OSS.clear();
	    OSS.str("");
	    OSS << "Gang by " << gangByNum << ", MeasureI Total all sub-channels " << endl;
	    GenericDlog::DLog(testNum + 200, slotNum, chanNum,
			      totalI,  iLoad, iLoLim, iHiLim,				
			      DCV::DLOG_SCALE_AUTO, DCV::DLOG_UNIT_AMP,
			      OSS.str().c_str(), 3);
	    VI.Gate(masterPin, VI_GATE_OFF_HIZ);

	    // clean up
	    //SPR 164526 - Move cal relay disconnect to here per H. Vo
	    UTL_SYSTEMDIAG::WriteRegister(CA_RELAY, slotNum, 1, 0);

	    if (gangByNum == 8)
	        VI.Force(masterPin, VI_FORCE_V, 0.0, 4.0, iClamp, -iClamp);
	    else
	        VI.Force(masterPin, VI_FORCE_V, 0.0, vRange, iClamp, -iClamp);
	    VI.SetConfigIndependent(masterPin);

	    UTL_SYSTEMDIAG::WriteRegister(SE_RELAY, slotNum, 1, 0);  //replace DisconnectDZ
	}  //if master channel
    }  //pin loop
}  //runTest

//We need to test three different setups on each board:
//  1) Gang-by-2, i.e. channels pairs 1 & 2, 3 & 4, 5 & 6, 7 & 8
//  2) Gang-by-4, i.e. channel groups 1 - 4, 5 - 8,
//  3) Gang-by-8, i.e all channels
//-----------------------------------------------------------------------------
// This method is where the task is performed.
DiagStatus Padps1ChkParallelBus::Execute(const utl_IPinML& ipins)
{
    DiagSupportLib::GetTaskParameter("IsVerify", _isVerify,  false /*default*/);
    if (_isVerify)
	GenericDlog::useRegistry(PADPS1_cal_vrf_Registry);
    else
    GenericDlog::useRegistry(PADPS1_ck_Registry);
    GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());

    DiagSupportLib::GetTaskParameter("Gb2HiLimPercent", _gb2HiLimPercent,  100.0 /*default*/);
    DiagSupportLib::GetTaskParameter("Gb2LoLimPercent", _gb2LoLimPercent,  100.0 /*default*/);
    DiagSupportLib::GetTaskParameter("Gb4HiLimPercent", _gb4HiLimPercent,  100.0 /*default*/);
    DiagSupportLib::GetTaskParameter("Gb4LoLimPercent", _gb4LoLimPercent,  100.0 /*default*/);
    DiagSupportLib::GetTaskParameter("Gb8HiLimPercent", _gb8HiLimPercent,  100.0 /*default*/);
    DiagSupportLib::GetTaskParameter("Gb8LoLimPercent", _gb8LoLimPercent,  100.0 /*default*/);
    DiagSupportLib::GetTaskParameter("PerPinHiLimPercent", _perPinHiLimPercent,  100.0 /*default*/);
    DiagSupportLib::GetTaskParameter("PerPinLoLimPercent", _perPinLoLimPercent,  100.0 /*default*/);

    std::vector<utl_IPinML> iPiMlVec;
    std::vector<int> gangByList;//(2, 4, 8);
    PinML slotPinML;
    int slotNum, chanNum, numSlotChans;
    int curSlotNum(-1);
    int numSlots(0);
    bool firstSlot(true);

    const PinML testPins(UTL_GetPinMLFromPgid(ipins.GetPgid()));

    VI.Connect(testPins, VI_TO_DUT, VI_MODE_LOCAL);
    VI.Gate(testPins, VI_GATE_OFF_HIZ);
    VI.Disconnect(testPins);

    //Iterate over all pins and store pins by slot in iPiMlVec
    for (utl_IPinMLIter iPinIter (ipins.Begin()); !iPinIter.End(); ++iPinIter)
    {
	//Populate PinML from iPins
	slotNum = (*iPinIter).GetBoardSlot();
	chanNum = (*iPinIter).GetTesterBusResourceItem().getInstrRelativeId()+1;
	if (slotNum != curSlotNum)
	{
	    if (firstSlot)
	    {
		if (DEBUG_PRINT_PINS)
		{ printf("Adding FIRST slot %d\n", slotNum); }
		firstSlot = false;
	    }
	    else
	    {
		if (DEBUG_PRINT_PINS)
		{ printf("Adding NEW slot %d\n", slotNum);}
		iPiMlVec.push_back(UTL_GetInternalPinML(slotPinML));
		slotPinML.Clear();
 	    }
	    curSlotNum = slotNum;
	    numSlots++;
	}

	if (DEBUG_PRINT_PINS)
	{ printf("Adding slot %d, channel %d\n", slotNum, chanNum); }

	PinM tempPinM(utl_PinMCast((*iPinIter).GetPgid()));
	if (tempPinM.ValidPin())
	{ slotPinML += tempPinM; }
    }  //end pin group setup loop

    //close out last slot
    iPiMlVec.push_back(UTL_GetInternalPinML(slotPinML));
    slotPinML.Clear();

    sba = (StiSba*) GetIDriverPointer(TH_SLOT_SBA);
    int sbaSlot;
    int sbaSlotPrev(-1);

    std::vector<utl_IPinML> iPiMlVecGangBy;
    gangByList.push_back(2);
    gangByList.push_back(4);
    gangByList.push_back(8);
    for (std::vector<int>::iterator gangByIter(gangByList.begin()); gangByIter != gangByList.end(); ++gangByIter)
    {
	int gangByNum(*gangByIter); 

	for (std::vector<utl_IPinML>::iterator slotIter(iPiMlVec.begin()); slotIter != iPiMlVec.end(); ++slotIter)
	{
	    numSlotChans = (*slotIter).GetNumPins();//0;
	    utl_IPinMLIter iPinIter((*slotIter).Begin());
	    slotNum = (*iPinIter).GetBoardSlot();
	    sbaSlot = SbaSlotForCageSlot(slotNum);

 	    if (numSlotChans < 8)
	    {
		cout << "ATTENTION!!!!!  All 8 pins on slot " << slotNum<< " must be selected for this test. Only "
		     << numSlotChans
		     << " found in this slot." << endl;
		continue;
	    }

	    sbaSlot = SbaSlotForCageSlot(slotNum);
	    if (sbaSlot != sbaSlotPrev)
	    {
		setupSba(sbaSlot, sbaSlotPrev, true);
		sbaSlotPrev = sbaSlot;
	    }

	    if (DEBUG_PRINT)
	    { cout << "Testing slot " << slotNum << " Gang-by " << gangByNum << endl; }


	    makePinGroup(*slotIter, iPiMlVecGangBy, gangByNum);

	    //if (DEBUG_PRINT_PINS)
	    //{ displayPins(iPiMlVecGangBy); }

	    for (std::vector<utl_IPinML>::iterator groupIter(iPiMlVecGangBy.begin()); groupIter != iPiMlVecGangBy.end(); ++groupIter)
	    {
		runTest(*groupIter, gangByNum);
	    }

	    iPiMlVecGangBy.clear();
	}  //slot iterator
    }  //gang-by iterator

    sbaSlotPrev = -1;
    setupSba(sbaSlot, sbaSlotPrev, false);
 return DCVAPI::DIAGSTATUS_PASS;
}  //Padps1ChkParallelBus::Execute


//-----------------------------------------------------------------------------
// This method is where Hardware cleanup is done (also called when user presses reset).
void Padps1ChkParallelBus::TaskCleanup(const utl_IPinML& iPins)
{
    int pgid = iPins.GetPgid();
    PinML dpsPins = UTL_GetPinMLFromPgid(pgid);

    int slotNum, chanNum;
    int curSlotNum(-1);
    sba = (StiSba*) GetIDriverPointer(TH_SLOT_SBA);
    int sbaSlot;
    int sbaSlotPrev(-1);

    for (utl_IPinMLIter iPinIter (iPins.Begin()); !iPinIter.End(); ++iPinIter)
    {
	slotNum = (*iPinIter).GetBoardSlot();
	chanNum = (*iPinIter).GetTesterBusResourceItem().getInstrRelativeId()+1;
	if (slotNum != curSlotNum)
	{
	    UTL_SYSTEMDIAG::WriteRegister(SE_RELAY, slotNum, 1, 0);  //disable local ground sense
	    UTL_SYSTEMDIAG::WriteRegister(AB_RELAY, slotNum, 1, 0);  //open cal bus FL -> GND on PADPS
	    UTL_SYSTEMDIAG::WriteRegister(CA_RELAY, slotNum, 1, 0);  //open cal bus FH on PADPS
	    UTL_SYSTEMDIAG::WriteRegister(DIFF_RELAY, slotNum, 1, 0); 
	    curSlotNum = slotNum;
	}

	sbaSlot = SbaSlotForCageSlot(slotNum);
	if (sbaSlot != sbaSlotPrev)
	{
	    sba->BoardInit(sbaSlot); //Open relays
	    sbaSlotPrev = sbaSlot;
	}
    }

    VI.Force(dpsPins, VI_FORCE_V, 0.0, 8.0, 10e-6, -10e-6);
    VI.Gate(dpsPins, VI_GATE_OFF_HIZ);
    VI.Disconnect(dpsPins);
    VI.Initialize(dpsPins);

}

//-----------------------------------------------------------------------------
// This method is called when the characterization parameters are modified and should be used to validate the input values for the characterization parameters.
void Padps1ChkParallelBus::UpdateCharParams(const utl_IPinML& iPins)
{
   DCV_TRACE_BEGIN("UpdateCharParams")

   DCV_TRACE_END("UpdateCharParams")
}

