///////////////////////////////////////////////////////////////////////////
//                                                                       //
//    Confidential and Proprietary.                                      //
//    Copyright 2018 by LTX-Credence, Milpitas, California.              //
//                                                                       //
//    All Rights Reserved Under Copyright Laws Of The United States.     //
//                                                                       //
//    LTX-Credence reserves all rights, title and interest with respect  //
//    to copying, modification or the distribution of such software      //
//    programs and associated documentation.                             //
//                                                                       //
///////////////////////////////////////////////////////////////////////////
//
// Author : Hossein Moghadam
// Module : CSCHDVIDiagTestDIB.cpp
// Created: 06/05/2018
// Purpose: Implementation of CSCHDVIDiagTestDIB Check task.
//              
// History:
//           06/05/2018   -hmoghada- Created.
//
///////////////////////////////////////////////////////////////////////////

#include <string>
#include "CSCHDVIDiagTestDIB.h"
#include <cmath>
#include "PhxUtils.h"
#include "testerbus/manager/TesterBusIf.h"

using namespace LTXC;

#define	WRITE(x,y)	inst()->writeReg(slot(),x,y)
#define	READ(x,y)	inst()->readReg(slot(),x,y)

#define __CSCHDVIVERSION "$Rev: 100 $"

extern DiagRegistry localRegistry[];


std::string CSCHDVIDiagTestDIB::getBuildDate()
{
	return __DATE__;
}

std::string CSCHDVIDiagTestDIB::getBuildTime()
{
	return __TIME__;
}

csc::UINT32 CSCHDVIDiagTestDIB::getVersion()
{
	std::string strrev = __CSCHDVIVERSION;
	strrev = strrev.substr(5);
	return atol(strrev.c_str());
}


void CSCHDVIDiagTestDIB::UpdateCharParams()
{
}


unsigned long CSCHDVIDiagTestDIB::HWRead(unsigned long address)
{
	csc::UINT32 rVal;
	inst()->readReg(slot(), address, rVal);
	return (unsigned long) rVal;
}

void CSCHDVIDiagTestDIB::HWWrite(unsigned long address, unsigned long data)
{
	inst()->writeReg(slot(), address, data);
}

void CSCHDVIDiagTestDIB::setCbit(unsigned long long cbitChannel, bool cbitStateOn)
{
	unsigned long long cbitMask = 0x1;
	cbitMask <<= cbitChannel;
	unsigned long long cbitValue = (cbitStateOn) ? 0 : cbitMask; //ON(0) , OFF(1)

	m_slot9Dibu->setCBits( cbitMask, cbitValue);
}


bool CSCHDVIDiagTestDIB::test()
{
	const char *testName = "DIB Test Chk";
	std::string errMsg;

	bool bPassFail = keTR_PASSED;

	setCurrentTaskName(testName);
	m_dlog->DLogTestTitle(testName);

	vrange = 7.0;            // voltage range
	IForce = 0.0;            // force current for Full-load test 
	FulmlloopCount = 0;       // Loop count for full load test
	FullCoolDownCount = 20;  // Loop count for cool down after full load test.
	voltage = 1.5;           // force-voltage value
	MenuOption = 9;          // selects subtest to execute
	isSimulation = Core::TesterBusIf::isSimMode();
	debugEnable = false;

	DiagSupportLib::GetCharParameter("DebugEnable", debugEnable);
	DiagSupportLib::GetCharParameter("MenuOption", MenuOption);
	DiagSupportLib::GetCharParameter("Voltage", voltage);

	unsigned int cbitChannels [] = {
		/*GrRelK1*/ 60, 58, 34, 47, 46, 4, 13, 12, 31,
		/*GrRelK2*/ 61, 59, 44, 38, 37, 5, 7, 6, 30,
		/*GrRelK3*/ 53, 43, 57, 3, 17, 15, 29, 23, 28,
		/*GrRelK4*/ 63, 33, 56, 2, 11, 9, 22, 26, 19,
		/*GrRelK5*/ 52, 42, 55, 1, 16, 14, 27, 20, 24,
		/*GrRelK6*/ 62, 32, 54, 0, 10, 8, 21, 25, 18 };

	for (int grRelDelta = 0, grRelSize = 9; grRelDelta < grRelSize; grRelDelta++)
	{
		//Relay to connect DMM High-Input (voltage measurements)
		GrRelK1[grRelDelta]=cbitChannels[grRelDelta];
		//Relay to connect DMM High-Sense (resistor measurements)
		GrRelK2[grRelDelta]=cbitChannels[1*grRelSize+grRelDelta];
		//Relay to connect R4 (20R/5W) to Channel-group
		GrRelK3[grRelDelta]=cbitChannels[2*grRelSize+grRelDelta];
		//Relay to connect R5 (20R/5W) to Channel-group
		GrRelK4[grRelDelta]=cbitChannels[3*grRelSize+grRelDelta];
		//Relay to connect R6 (10R/5W) to Channel-group
		GrRelK5[grRelDelta]=cbitChannels[4*grRelSize+grRelDelta];
		//Relay to connect R7 (5R/10W) to Channel-group
		GrRelK6[grRelDelta]=cbitChannels[5*grRelSize+grRelDelta];
	}

	if(!isSimulation) m_meter = getDMM();   // initialize cal-meter

	//Check tester ssytem and get pointer to DIBU slot 9
	if(!PhxUtils::isPhoenixSystem()){
		LTXC::Core::TesterBus::UserSystemTranslator const &translator(LTXC::Core::TesterBusIf().getUserSystemTranslator());
		int module;
		translator.systemSlot2physicalCageSlot(slot(), module);
		m_slot9Dibu = CardImpCreator::getNewDibuCard(translator.physicalCageSlot2systemSlot(module, 9));

		m_slot9Dibu->init( );
	}
	else{
		//Wrong system message
		m_dlog->DLogFailMessage(slot(), 0, 0, getCurrentTaskName(), "Does not execute in Phoenix systems");
		setAbort();
		return keTR_ABORTED;
	}

	//Abort if DIBU is not present and not running in simulation
	if(!HDVICheckDIBPresenceAGilentMeter() && !isSimulation){
		m_dlog->DLogAbortMessage(slot(), 0, 0, getCurrentTaskName(), "No DIBU resource available. ABORTING.");
		bPassFail=keTR_ABORTED;
		return bPassFail;
	}

	EnablePowerSuppliesDIB();
	ConnectLoSRelays(DIBLevels::GND_LEVEL);

	switch(MenuOption)
	{

		case 1:
			testID = 100000;
			doLoopMeasurement(8, voltage);
			break;
		case 2:
			testID = 200000;
			doLoopMeasurement(1, voltage);
			break;
		case 3:
			testID = 300000;
			doCALResistorMeasurement();
			break;
		case 4:
			testID = 400000;
			doJupiterTemperature();
			break;
		case 5:
			testID = 500000;
			doFullLoadTest(0.050, 40/*100*/, 20);
			break;
		case 6:
			testID = 600000;
			doFullLoadTest(0.100, 40/*100*/, 20);
			break;
		case 7:
			testID = 700000;
			doFullLoadTest(0.150, 40/*100*/, 20);
			break;
		case 8:
			testID = 800000;
			doFullLoadTest(0.200, 40/*100*/, 12);
			break;
		case 9:
			testID = 900000;
			doFullLoadTestInterval(0.200, 11, 14, 10);
			break;
		default:
			break;
	}

	return bPassFail;
}


void CSCHDVIDiagTestDIB::doLoopMeasurement(int lnChannelStep, double lnVoltage)
{
	double LoadResistance=9999999;
	double measurementVIS;

	m_dlog->DLogSubtitle("FVMI, resistor connected");

	for(int lnChannel = 0; lnChannel < 72; lnChannel+=lnChannelStep)
	{
		setCbit( GrRelK3[lnChannel/8], true); //turn On cbit
		PhxUtils::DmdBus_waitMicroSecDly(slot(), 500);
		LoadResistance = doResistorMeasurement(lnChannel);

		setChannel(lnChannel);
		inst()->setGroupMode(sig(), CSC::DMD::HDVI_VIS); //set channel in VIS mode
		inst()->turnOn(sig()); //connect VIS mode
		inst()->close(sig(), CSC::DMD::VIS_SENSE); //close sense
		inst()->setForceMode(sig(), CSC::DMD::VFIM); //set jupiter in VFIM mode
		inst()->setVForce(sig(), vrange, lnVoltage); //set voltage and range

		setCbit(GrRelK1[lnChannel/8], true);
		if(!isSimulation){ m_meter->readMeter(MeasResult[lnChannel]);}

		inst()->measure(sig(), measurementVIS);
		///m_dlog->DLogTestMessage(1, "Channel %2d:  Resistance %gR : Measure-V: %.9fV : Measure-I %.9fA \n\n", lnChannel, LoadResistance, MeasResult[lnChannel], measurementVIS);
		ReportMsrmntResultOSI(getTestID(testID+1000), getCurrentTaskName(), U_Ohms, 0, LoadResistance, 100, "Resistance");
		ReportMsrmntResultOSI(getTestID(testID+2000), getCurrentTaskName(), U_V, lnVoltage-3.0, MeasResult[lnChannel], lnVoltage+3.0, "Measure-V");
		ReportMsrmntResultOSI(getTestID(testID+3000), getCurrentTaskName(), U_A, -1, measurementVIS, 1, "Measure-I");


		//release channel
		inst()->turnOff(sig());
		inst()->open(sig(), CSC::DMD::VIS_SENSE);
		setCbit(GrRelK1[lnChannel/8], false);
		setCbit(GrRelK3[lnChannel/8], false);

	}
}

bool CSCHDVIDiagTestDIB::HDVICheckDIBPresenceAGilentMeter()
{

	bool lnReturn = true;

	if(m_meter == NULL || !m_meter->isDMMAvailable()){
		m_dlog->DLogTestMessage(1,"No DMM available ..... \n");
	}
	else{
		m_dlog->DLogTestMessage(1,"DMM available ..... \n");
		m_dlog->DLogTestMessage(1,"Please check if 'front-input' on DMM is selected  ..... \n");

		m_meter->confVoltRng(tenVolt, 1);  // set meter in the 10V range, and take 1 sample per result
	}

	if (m_slot9Dibu->getDIBStatus() != CSC::DMD::CSCDIBStatus::DIB_PRESENT){
		m_dlog->DLogTestMessage(1,"No DIB available on slot 9 ..... \n\n");
		lnReturn &= false;
	} 
	else{
		m_dlog->DLogTestMessage(1,"DIB available on slot 9, continue ..... \n\n");
	}

	return lnReturn;
}

void CSCHDVIDiagTestDIB::EnablePowerSuppliesDIB()
{
	CSC::Services::Dibu::DibuPowerSupplyVector statusP5V(1, CSC::Services::Dibu::DibuPowerSupplyP5V);
	CSC::Services::Dibu::DibuPowerSupplyVector statusN5V(1, CSC::Services::Dibu::DibuPowerSupplyN5V);
	CSC::Services::Dibu::DibuPowerSupplyVector statusR5V(1, CSC::Services::Dibu::DibuPowerSupplyR5V);

	//enable the P5V
	m_slot9Dibu->turnOnSupply(CSC::Services::Dibu::DibuPowerSupplyP5V, CSC::DMD::AUTO_OFF);
	PhxUtils::DmdBus_waitMicroSecDly(slot(), 500);

	if (m_slot9Dibu->getSupplyStatus(statusP5V)  == CSC::DMD::SUPPLY_ON ) {
		m_dlog->DLogTestMessage(1,"P5V is enabled \n");
	}
	else{
		m_dlog->DLogTestMessage(1,"P5V is disabled \n");
	}

	//enable the M5V
	m_slot9Dibu->turnOnSupply(CSC::Services::Dibu::DibuPowerSupplyN5V, CSC::DMD::AUTO_OFF);
	PhxUtils::DmdBus_waitMicroSecDly(slot(), 500);

	if (m_slot9Dibu->getSupplyStatus(statusN5V) == CSC::DMD::SUPPLY_ON ) {
		m_dlog->DLogTestMessage(1,"N5V is enabled \n");
	}
	else{
		m_dlog->DLogTestMessage(1,"N5V is disabled \n");
	}

	//enable the P5V for relais
	m_slot9Dibu->turnOnSupply(CSC::Services::Dibu::DibuPowerSupplyR5V, CSC::DMD::AUTO_OFF);
	PhxUtils::DmdBus_waitMicroSecDly(slot(), 500);

	if (m_slot9Dibu->getSupplyStatus(statusR5V) == CSC::DMD::SUPPLY_ON ) {
		m_dlog->DLogTestMessage(1,"R5V is enabled \n\n");
	}
	else{
		m_dlog->DLogTestMessage(1,"R5V is disabled \n\n");
	}

	//turn debug led on (LED_L5)
	setCbit(39, true);

}

// Connect Low-Sense relay
void CSCHDVIDiagTestDIB::ConnectLoSRelays(int lnOption)
{
	switch (lnOption)
	{
		case GND_LEVEL:
			setCbit(48, true);
			//m_dlog->DLogTestMessage(1,"Connect common low-sense to GND \n\n");
			break;
		case F0_LEVEL:
			setCbit(45, true);
			//m_dlog->DLogTestMessage(1,"Connect common low-sense to Force-0 \n\n");
			break;
		case F8_LEVEL:
			setCbit(36, true);
			//m_dlog->DLogTestMessage(1,"Connect common low-sense to Force-8 \n\n");
			break;
		default:
			break;
	}

}

double CSCHDVIDiagTestDIB::doResistorMeasurement(int lnChannel)
{
	double lnResistance=999999;

	if(!isSimulation){

		m_meter->confResRng(defaultOhm, 1);                           //set to resistor measurements
		setCbit(GrRelK1[lnChannel/8], true);
		setCbit(GrRelK2[lnChannel/8], true);
		PhxUtils::DmdBus_waitMicroSecDly(slot(), 500);

		if(!isSimulation) m_meter->readMeter(lnResistance);

		m_meter->confVoltRng(tenVolt, 1);                             //set back to 10V range
		setCbit(GrRelK1[lnChannel/8], false);
		setCbit(GrRelK2[lnChannel/8], false);

	}

	return lnResistance;
}

void CSCHDVIDiagTestDIB::doCALResistorMeasurement()
{
	double lnLoadResistance=9999999;

	for(int lnChannel = 0; lnChannel < 72; lnChannel+=8)
	{
		setCbit(GrRelK3[lnChannel/8], true);
		PhxUtils::DmdBus_waitMicroSecDly(slot(), 500);
		lnLoadResistance = doResistorMeasurement(lnChannel);
		ReportMsrmntResultOSI(getTestID(testID+100), getCurrentTaskName(), U_Ohms, TR_NO_FLOAT, lnLoadResistance, TR_NO_FLOAT, "Measure Load Resistance 20R");
		setCbit(GrRelK3[lnChannel/8], false);
		PhxUtils::DmdBus_waitMicroSecDly(slot(), 500);


		setCbit(GrRelK4[lnChannel/8], true);
		PhxUtils::DmdBus_waitMicroSecDly(slot(), 500);
		lnLoadResistance = doResistorMeasurement(lnChannel);
		ReportMsrmntResultOSI(getTestID(testID+200), getCurrentTaskName(), U_Ohms, TR_NO_FLOAT, lnLoadResistance, TR_NO_FLOAT, "Measure Load Resistance 20R");
		setCbit(GrRelK4[lnChannel/8], false);
		PhxUtils::DmdBus_waitMicroSecDly(slot(), 500);


		setCbit(GrRelK5[lnChannel/8], true);
		PhxUtils::DmdBus_waitMicroSecDly(slot(), 500);
		lnLoadResistance = doResistorMeasurement(lnChannel);
		ReportMsrmntResultOSI(getTestID(testID+300), getCurrentTaskName(), U_Ohms, TR_NO_FLOAT, lnLoadResistance, TR_NO_FLOAT, "Measure Load Resistance 10R");
		setCbit(GrRelK5[lnChannel/8], false);
		PhxUtils::DmdBus_waitMicroSecDly(slot(), 500);


		setCbit(GrRelK6[lnChannel/8], true);
		PhxUtils::DmdBus_waitMicroSecDly(slot(), 500);
		lnLoadResistance = doResistorMeasurement(lnChannel);
		ReportMsrmntResultOSI(getTestID(testID+400), getCurrentTaskName(), U_Ohms, TR_NO_FLOAT, lnLoadResistance, TR_NO_FLOAT, "Measure Load Resistance 5R");
		setCbit(GrRelK6[lnChannel/8], false);
		PhxUtils::DmdBus_waitMicroSecDly(slot(), 500);

	}

}

int CSCHDVIDiagTestDIB::monitorTemperature(const csc::SignalID m_pSIG)
{
	double Vtemp=0,Va,Vb;
	int lnTemperature=0;
	int tempDegCelcius=0;

	inst()->setGroupMode(m_pSIG, CSC::DMD::HDVI_VIS);
	inst()->setForceMode(m_pSIG, CSC::DMD::VFVM);
	HWWrite(CSCHDVI_VIS_MonitorFeedback, 0x0403 | 0x0804);


	for(int lncnt = 0; lncnt < 4; lncnt++)
	{
		HWWrite(CSCHDVI_VIS_MeasurementUnit, 0x0A00 | 0x2000);       //set diagnostic to vtemp
		PhxUtils::DmdBus_waitMicroSecDly(slot(), 10000);
		inst()->measure(sig(), Vtemp);
		HWWrite(CSCHDVI_VIS_MeasurementUnit, 0x0600 | 0x2000);       //set diagnostic to va
		PhxUtils::DmdBus_waitMicroSecDly(slot(), 10000);
		inst()->measure(sig(), Va);
		HWWrite(CSCHDVI_VIS_MeasurementUnit, 0x0700 | 0x2000);       //set diagnostic to vb
		PhxUtils::DmdBus_waitMicroSecDly(slot(), 10000);
		inst()->measure(sig(), Vb);
		lnTemperature = (int)(((Vtemp - 1) * 141.7) + 0.5);
		tempDegCelcius = (int)((Va-Vb)*1637-221);

		ReportMsrmntResultOSI(getTestID(testID+1000), getCurrentTaskName(), U_V, -10, Va-Vb, 10, "Va-Vb");
		ReportMsrmntResultOSI(getTestID(testID+2000), getCurrentTaskName(), U_deg_C, 0, tempDegCelcius, 110, "Va-Vb Temperature");
		ReportMsrmntResultOSI(getTestID(testID+3000), getCurrentTaskName(), U_V, -10, Vtemp, 10, "Vtemp");
		ReportMsrmntResultOSI(getTestID(testID+4000), getCurrentTaskName(), U_NULL, -10000, lnTemperature, 10000, "Vtemp Temperature");

		if(debugEnable){
			ReportMsrmntResultOSI(getTestID(testID+5000), getCurrentTaskName(), U_V, -10, Va, 10, "Va");
			ReportMsrmntResultOSI(getTestID(testID+6000), getCurrentTaskName(), U_V, -10, Vb, 10, "Vb");
		}
	}    

	// put mon-ref back
	HWWrite(CSCHDVI_VIS_MonitorFeedback, 0x0000 | 0x0800);

	return lnTemperature;
}


void CSCHDVIDiagTestDIB::doJupiterTemperature()
{

	m_dlog->DLogSubtitle("Jupiter Temperature");

	for(int lnChannel = 0; lnChannel < 72; lnChannel++) 
	{
		TempResult[lnChannel]=0;

		setChannel(lnChannel);

		TempResult[lnChannel] = monitorTemperature(sig());
	}

}

// measure the difference between VTemp and V1Vb temp and calibrate the VTemp alarm limit
void CSCHDVIDiagTestDIB::doTempCalibration()
{

	unsigned long tempAdj_hex = 7; //128 degrees celcius

	for(int lnChannel = 0; lnChannel < 72; ++lnChannel)
	{
		setChannel(lnChannel);
		inst()->setGroupMode(sig(), CSC::DMD::HDVI_VIS);
		inst()->setForceMode(sig(), CSC::DMD::VFVM);

		//tempAdj_hex = 7;    //128 degrees celcius
		HWWrite(CSCHDVI_VIS_TemperatureAlarm, 0x10 | (tempAdj_hex & 0xF));
	}

}

//void doFullLoadTest()
void CSCHDVIDiagTestDIB::doFullLoadTest(double ldbIForce, int lnLoopCnt, int lnCoolDownCount)
{

	double Vtemp=0,Va,Vb;
	double initJupVTempV[72];
	double initJupVaVbDiffV[72];
	double measV, gpibV;
	int tempDegCelcius;

	unsigned long vtempFPGA;

	const double dblIRange = 0.256;
	const double dblVRange = 7.0;

	m_dlog->DLogSubtitle("Full Load Test");

	m_dlog->DLogTestMessage(1,"Load test, 72 channels, Iforce = %gA, Loopcount = %d, CooldownCount = %d \n", ldbIForce, lnLoopCnt, lnCoolDownCount);


	doTempCalibration();

	// get all Jupiter temperatures
	m_dlog->DLogTestMessage(1,"Get Jupiter temperatures before run\n");

	for(int lnChannel = 0; lnChannel < 72; ++lnChannel)
	{
		setChannel(lnChannel);
		inst()->setGroupMode(sig(), CSC::DMD::HDVI_VIS);
		inst()->setForceMode(sig(), CSC::DMD::VFVM);
		HWWrite(CSCHDVI_VIS_MonitorFeedback, 0x0403 | 0x0804);
		HWWrite(CSCHDVI_VIS_MeasurementUnit, 0x0A00 | 0x2000);       //set diagnostic to vtemp
		PhxUtils::DmdBus_waitMicroSecDly(slot(), 10000);
		inst()->measure(sig(), Vtemp);
		HWWrite(CSCHDVI_VIS_MeasurementUnit, 0x0600 | 0x2000);       //set diagnostic to va
		PhxUtils::DmdBus_waitMicroSecDly(slot(), 10000);
		inst()->measure(sig(), Va);
		HWWrite(CSCHDVI_VIS_MeasurementUnit, 0x0700 | 0x2000);       //set diagnostic to vb
		PhxUtils::DmdBus_waitMicroSecDly(slot(), 10000);
		inst()->measure(sig(), Vb);
		HWWrite(CSCHDVI_VIS_MonitorFeedback, 0x0000 | 0x0800);


		initJupVTempV[lnChannel] = Vtemp;
		initJupVaVbDiffV[lnChannel] = Va - Vb;
		tempDegCelcius = (int)((Va-Vb)*1637-221);

		vtempFPGA = HWRead(0x801104);                                // read Vtemp from FPGA-register measured with TJ-ADC

		ReportMsrmntResultOSI(getTestID(testID+1000), getCurrentTaskName(), U_V, -10, initJupVaVbDiffV[lnChannel], 10, "before run Va-Vb");
		ReportMsrmntResultOSI(getTestID(testID+2000), getCurrentTaskName(), U_deg_C, 0, tempDegCelcius, 110, "before run Va-Vb Temperature");
		ReportMsrmntResultOSI(getTestID(testID+3000), getCurrentTaskName(), U_V, -10, Vtemp, 10, "before run Vtemp");

		if(debugEnable){
			ReportMsrmntResultOSI(getTestID(testID+4000), getCurrentTaskName(), U_V, -10, Va, 10, "before run Va");
			ReportMsrmntResultOSI(getTestID(testID+5000), getCurrentTaskName(), U_V, -10, Vb, 10, "before run Vb");
		}

	}

	m_dlog->DLogTestMessage(1,"Measure load resistors before run\n");

	// measure resistor values
	doCALResistorMeasurement();

	m_dlog->DLogTestMessage(1,"Start forcing current\n");

	/*
	 **  8 channels * 0.05A = 0.4A * 10R = 4V
	 **  8 channels * 0.10A = 0.8A * 05R = 4V
	 **  8 channels * 0.15A = 1.2A * 2R5 = 3V
	 **  8 channels * 0.20A = 1.6A * 2R5 = 4V
	 */
	for(int lnChannel = 0; lnChannel < 72; ++lnChannel)
	{
		setCbit(GrRelK3[lnChannel/8], true); // connect 20R load to group
		setCbit(GrRelK4[lnChannel/8], true); // connect 20R load to group
		if(ldbIForce >= 0.100){
			setCbit(GrRelK5[lnChannel/8], true); // connect 10R load to group
		}

		if(ldbIForce >= 0.150){
			setCbit(GrRelK6[lnChannel/8], true); // connect 5R load to group
		}

		setChannel(lnChannel);
		inst()->setGroupMode(sig(), CSC::DMD::HDVI_VIS);
		PhxUtils::DmdBus_waitMicroSecDly(slot(), 10);
		inst()->setForceMode(sig(), CSC::DMD::IFVM);
		PhxUtils::DmdBus_waitMicroSecDly(slot(), 10);
		inst()->setVLimitLo(sig(),-dblVRange, dblVRange);
		PhxUtils::DmdBus_waitMicroSecDly(slot(), 10);
		inst()->setVLimitHi(sig(), dblVRange, dblVRange);
		PhxUtils::DmdBus_waitMicroSecDly(slot(), 10);
		inst()->close(sig(), CSC::DMD::VIS_SENSE);
		PhxUtils::DmdBus_waitMicroSecDly(slot(), 10);
		inst()->turnOn(sig());
		PhxUtils::DmdBus_waitMicroSecDly(slot(), 10);
		inst()->setIForce(sig(), dblIRange, ldbIForce);

		HWWrite(CSCHDVI_VIS_TemperatureAlarm, 0x0C00);
	}
	PhxUtils::DmdBus_waitSecDly(slot(), 1);


	for(int loop = 0; loop < lnLoopCnt; ++loop)
	{
		for(int lnChannel = 0; lnChannel < 72; ++lnChannel)
		{
			setChannel(lnChannel);
			PhxUtils::DmdBus_waitMicroSecDly(slot(), 10000);
			inst()->measure(sig(), measV);

			setCbit(GrRelK1[lnChannel/8], true);
			PhxUtils::DmdBus_waitMicroSecDly(slot(), 500);
			if(!isSimulation){ m_meter->readMeter(gpibV);}
			setCbit(GrRelK1[lnChannel/8], false);
			PhxUtils::DmdBus_waitMicroSecDly(slot(), 500);

			HWWrite(CSCHDVI_VIS_MonitorFeedback, 0x0403 | 0x0804);
			HWWrite(CSCHDVI_VIS_MeasurementUnit, 0x0A00 | 0x2000);       //set diagnostic to vtemp
			PhxUtils::DmdBus_waitMicroSecDly(slot(), 10000);
			inst()->measure(sig(), Vtemp);
			HWWrite(CSCHDVI_VIS_MeasurementUnit, 0x0600 | 0x2000);       //set diagnostic to va
			PhxUtils::DmdBus_waitMicroSecDly(slot(), 10000);
			inst()->measure(sig(), Va);
			HWWrite(CSCHDVI_VIS_MeasurementUnit, 0x0700 | 0x2000);       //set diagnostic to vb
			PhxUtils::DmdBus_waitMicroSecDly(slot(), 10000);
			inst()->measure(sig(), Vb);
			HWWrite(CSCHDVI_VIS_MonitorFeedback, 0x0000 | 0x0804);

			vtempFPGA = HWRead(0x801104);
			tempDegCelcius = (int)((Va-Vb)*1637-221);

			unsigned long alarms;

			char alarmstring[32];
			alarms = HWRead(CSCHDVI_VIS_AlarmControl);
			if((alarms & 0xF800) > 0){
				//sprintf(alarmstring, "ALARM!( %.4X )", (alarms & 0xF800) >> 11);
				// reset all. If still active, they will be latched again
				HWWrite(CSCHDVI_VIS_AlarmControl, 0x03F0);

			}

			alarms = (alarms & 0xF800) >> 11;

			ReportMsrmntResultOSI(getTestID(testID+11000), getCurrentTaskName(), U_V, -10, Va-Vb, 10, "Va-Vb");
			ReportMsrmntResultOSI(getTestID(testID+12000), getCurrentTaskName(), U_deg_C, 0, tempDegCelcius, 110, "Va-Vb Temperature");
			ReportMsrmntResultOSI(getTestID(testID+13000), getCurrentTaskName(), U_V, -10, Vtemp, 10, "Vtemp");
			ReportMsrmntResultOSI(getTestID(testID+14000), getCurrentTaskName(), U_NULL, 0, vtempFPGA, 30000, "vtempFPGA");
			ReportMsrmntResultOSI(getTestID(testID+15000), getCurrentTaskName(), U_HEX32, 0x0, alarms, 0x0, "alarm");

			if(debugEnable){
				ReportMsrmntResultOSI(getTestID(testID+16000), getCurrentTaskName(), U_V, -10, gpibV, 10, "gpibV");
				ReportMsrmntResultOSI(getTestID(testID+17000), getCurrentTaskName(), U_V, -10, Vtemp - initJupVTempV[lnChannel], 10, "Delta");
				ReportMsrmntResultOSI(getTestID(testID+18000), getCurrentTaskName(), U_V, -10, Va, 10, "Va");
				ReportMsrmntResultOSI(getTestID(testID+19000), getCurrentTaskName(), U_V, -10, Vb, 10, "Vb");
			}

		}
	}

	for(int lnChannel = 0; lnChannel < 72; ++lnChannel)
	{
		setChannel(lnChannel);
		inst()->setIForce(sig(), dblIRange, 0);
		inst()->turnOff(sig());
		inst()->open(sig(), CSC::DMD::VIS_SENSE);

		setCbit(GrRelK3[lnChannel/8], false);
		setCbit(GrRelK4[lnChannel/8], false);
		setCbit(GrRelK5[lnChannel/8], false);
		setCbit(GrRelK6[lnChannel/8], false);
	}

	m_dlog->DLogTestMessage(1,"Measure load resistors after run\n");

	// measure resistor values
	doCALResistorMeasurement();

	m_dlog->DLogTestMessage(1,"Get Jupiter temperatures after run\n");

	for(int loop = 0; loop < lnCoolDownCount; ++loop)
	{
		for(int lnChannel = 0; lnChannel < 72; ++lnChannel)
		{
			setChannel(lnChannel);
			inst()->setGroupMode(sig(), CSC::DMD::HDVI_VIS);
			inst()->setForceMode(sig(), CSC::DMD::VFVM);
			HWWrite(CSCHDVI_VIS_MonitorFeedback, 0x0403 | 0x0804);
			HWWrite(CSCHDVI_VIS_MeasurementUnit, 0x0A00 | 0x2000);       //set diagnostic to vtemp
			PhxUtils::DmdBus_waitMicroSecDly(slot(), 10000);
			inst()->measure(sig(), Vtemp);
			HWWrite(CSCHDVI_VIS_MeasurementUnit, 0x0600 | 0x2000);       //set diagnostic to va
			PhxUtils::DmdBus_waitMicroSecDly(slot(), 10000);
			inst()->measure(sig(), Va);
			HWWrite(CSCHDVI_VIS_MeasurementUnit, 0x0700 | 0x2000);       //set diagnostic to vb
			PhxUtils::DmdBus_waitMicroSecDly(slot(), 10000);
			inst()->measure(sig(), Vb);
			HWWrite(CSCHDVI_VIS_MonitorFeedback, 0x0000 | 0x0800);

			initJupVTempV[lnChannel] = Vtemp;
			initJupVaVbDiffV[lnChannel] = Va - Vb;
			tempDegCelcius = (int)((Va-Vb)*1637-221);

			ReportMsrmntResultOSI(getTestID(testID+21000), getCurrentTaskName(), U_V, -10, initJupVaVbDiffV[lnChannel], 10, "after run Va-Vb");
			ReportMsrmntResultOSI(getTestID(testID+22000), getCurrentTaskName(), U_deg_C, 0, tempDegCelcius, 110, "after run Va-Vb Temperature");
			ReportMsrmntResultOSI(getTestID(testID+23000), getCurrentTaskName(), U_V, -10, Vtemp, 10, "after run Vtemp");

		}
		PhxUtils::DmdBus_waitSecDly(slot(), 5);

	}
	/*
	   m_pALLSIG->VIS()->setIForce(0, dblIRange);
	   m_pALLSIG->turnOff();
	   m_pALLSIG->open(VIS_SENSE);
	   */
}



void CSCHDVIDiagTestDIB::doFullLoadTestInterval(double ldbIForce, int lnLoopCntON, int lnLoopCntOFF, int lnLoopCount)
{

	double Vtemp=0,Va,Vb;
	double initJupVTempV[72];
	double initJupVaVbDiffV[72];
	double measV = .99999, gpibV = 0.0;
	int tempDegCelcius;

	unsigned long vtempFPGA = 1,hexval;

	const double dblIRange = 0.256;
	const double dblVRange = 7.0;

	m_dlog->DLogSubtitle("Full Load Interval Test");


	m_dlog->DLogTestMessage(1,"Interval Load test, 72 channels, Iforce = %gA, lnLoopCntON = %d, lnLoopCntOFF = %d, lnLoopCount = %d \n", ldbIForce, lnLoopCntON, lnLoopCntOFF, lnLoopCount);


	doTempCalibration();        //set temperature alarm to 128 Celcius Degrees

	/*
	 ** Measure all resistor values for 8 groups
	 */
	m_dlog->DLogTestMessage(1,"Measure load resistors before run\n");


	doCALResistorMeasurement();

	// get all Jupiter temperatures
	m_dlog->DLogTestMessage(1,"Get Jupiter temperatures before run\n");


	for(int lnChannel = 0; lnChannel < 72; ++lnChannel)
	{
		setChannel(lnChannel);
		inst()->setGroupMode(sig(), CSC::DMD::HDVI_VIS);
		inst()->setForceMode(sig(), CSC::DMD::VFVM);
		HWWrite(CSCHDVI_VIS_MonitorFeedback, 0x0403 | 0x0804);
		HWWrite(CSCHDVI_VIS_MeasurementUnit, 0x0A00 | 0x2000);       //set diagnostic to vtemp
		PhxUtils::DmdBus_waitMicroSecDly(slot(), 10000);
		inst()->measure(sig(), Vtemp);
		HWWrite(CSCHDVI_VIS_MeasurementUnit, 0x0600 | 0x2000);       //set diagnostic to va
		PhxUtils::DmdBus_waitMicroSecDly(slot(), 10000);
		inst()->measure(sig(), Va);
		HWWrite(CSCHDVI_VIS_MeasurementUnit, 0x0700 | 0x2000);       //set diagnostic to vb
		PhxUtils::DmdBus_waitMicroSecDly(slot(), 10000);
		inst()->measure(sig(), Vb);
		HWWrite(CSCHDVI_VIS_MonitorFeedback, 0x0000 | 0x0800);

		initJupVTempV[lnChannel] = Vtemp;
		initJupVaVbDiffV[lnChannel] = Va - Vb;
		tempDegCelcius = (int) (initJupVaVbDiffV[lnChannel] * 1637 - 221);

		vtempFPGA = HWRead(0x801104);                                // read Vtemp from FPGA-register measured with TJ-ADC

		ReportMsrmntResultOSI(getTestID(testID+1000), getCurrentTaskName(), U_V, -10, initJupVaVbDiffV[lnChannel], 10, "before run Va-Vb");
		ReportMsrmntResultOSI(getTestID(testID+2000), getCurrentTaskName(), U_deg_C, 0, tempDegCelcius, 110, "before run Va-Vb Temperature");
		ReportMsrmntResultOSI(getTestID(testID+3000), getCurrentTaskName(), U_V, -10, Vtemp, 10, "before run Vtemp");
	}

	/*
	 **start main-loop
	 */
	for(int mlloop = 0; mlloop < lnLoopCount; ++mlloop)
	{
		m_dlog->DLogTestMessage(1,"Connect Resistors + Start forcing current\n");

		for(int lnChannel = 0; lnChannel < 72; ++lnChannel)
		{
			setCbit(GrRelK3[lnChannel/8], true); // connect 20R load to group
			setCbit(GrRelK4[lnChannel/8], true); // connect 20R load to group
			if(ldbIForce >= 0.100){
				setCbit(GrRelK5[lnChannel/8], true); // connect 10R load to group
			}

			if(ldbIForce >= 0.150){
				setCbit(GrRelK6[lnChannel/8], true); // connect 5R load to group
			}

			setChannel(lnChannel);
			inst()->setGroupMode(sig(), CSC::DMD::HDVI_VIS);
			PhxUtils::DmdBus_waitMicroSecDly(slot(), 10);
			inst()->setForceMode(sig(), CSC::DMD::IFVM);
			PhxUtils::DmdBus_waitMicroSecDly(slot(), 10);
			inst()->setVLimitLo(sig(),-dblVRange, dblVRange);
			PhxUtils::DmdBus_waitMicroSecDly(slot(), 10);
			inst()->setVLimitHi(sig(), dblVRange, dblVRange);
			PhxUtils::DmdBus_waitMicroSecDly(slot(), 10);
			inst()->close(sig(), CSC::DMD::VIS_SENSE);
			PhxUtils::DmdBus_waitMicroSecDly(slot(), 10);
			inst()->turnOn(sig());
			PhxUtils::DmdBus_waitMicroSecDly(slot(), 10);
			inst()->setIForce(sig(), dblIRange, ldbIForce);

			HWWrite(CSCHDVI_VIS_TemperatureAlarm, 0x0C00);
		}
		PhxUtils::DmdBus_waitSecDly(slot(), 1);

		//Measure jupiter temperature for 72 channels

		for(int loop = 0; loop < lnLoopCntON; ++loop)
		{
			for(int lnChannel = 0; lnChannel < 72; ++lnChannel)
			{
				setChannel(lnChannel);
				PhxUtils::DmdBus_waitMicroSecDly(slot(), 10000);
				inst()->measure(sig(), measV);

				setCbit(GrRelK1[lnChannel/8], true);
				PhxUtils::DmdBus_waitMicroSecDly(slot(), 500);
				if(!isSimulation){m_meter->readMeter(gpibV);}
				setCbit(GrRelK1[lnChannel/8], false);
				PhxUtils::DmdBus_waitMicroSecDly(slot(), 500);

				HWWrite(CSCHDVI_VIS_MonitorFeedback, 0x0403 | 0x0804);
				HWWrite(CSCHDVI_VIS_MeasurementUnit, 0x0A00 | 0x2000);       //set diagnostic to vtemp
				PhxUtils::DmdBus_waitMicroSecDly(slot(), 10000);
				inst()->measure(sig(), Vtemp);
				HWWrite(CSCHDVI_VIS_MeasurementUnit, 0x0600 | 0x2000);       //set diagnostic to va
				PhxUtils::DmdBus_waitMicroSecDly(slot(), 10000);
				inst()->measure(sig(), Va);
				HWWrite(CSCHDVI_VIS_MeasurementUnit, 0x0700 | 0x2000);       //set diagnostic to vb
				PhxUtils::DmdBus_waitMicroSecDly(slot(), 10000);
				inst()->measure(sig(), Vb);
				HWWrite(CSCHDVI_VIS_MonitorFeedback, 0x0000 | 0x0804);

				vtempFPGA = HWRead(0x801104);
				tempDegCelcius = (int) ((Va - Vb) * 1637 - 221);

				unsigned long alarms;

				char alarmstring[32];
				alarms = HWRead(CSCHDVI_VIS_AlarmControl);
				if((alarms & 0xF800) > 0){
					//sprintf(alarmstring, "ALARM!( %.4X )", (alarms & 0xF800) >> 11);
					// reset all. If still active, they will be latched again
					HWWrite(CSCHDVI_VIS_AlarmControl, 0x03F0);
				}

				alarms = (alarms & 0xF800) >> 11;
			
				ReportMsrmntResultOSI(getTestID(testID+11000), getCurrentTaskName(), U_V, -10, Va-Vb, 10, "Loop ON Va-Vb");
				ReportMsrmntResultOSI(getTestID(testID+12000), getCurrentTaskName(), U_deg_C, 0, tempDegCelcius, 110, "Loop ON Va-Vb Temperature");
				ReportMsrmntResultOSI(getTestID(testID+13000), getCurrentTaskName(), U_V, -10, Vtemp, 10, "Loop ON Vtemp");
				ReportMsrmntResultOSI(getTestID(testID+14000), getCurrentTaskName(), U_NULL, 0, vtempFPGA, 30000, "Loop ON vtempFPGA");
				ReportMsrmntResultOSI(getTestID(testID+15000), getCurrentTaskName(), U_HEX32, 0x0, alarms, 0x0, "Loop ON alarm");

				if(debugEnable){
					ReportMsrmntResultOSI(getTestID(testID+16000), getCurrentTaskName(), U_V, -10, gpibV, 10, "Loop ON gpibV");
					ReportMsrmntResultOSI(getTestID(testID+17000), getCurrentTaskName(), U_V, -10, Vtemp - initJupVTempV[lnChannel], 10, "Loop ON Delta");
					ReportMsrmntResultOSI(getTestID(testID+18000), getCurrentTaskName(), U_V, -10, Va, 10, "Loop ON Va");
					ReportMsrmntResultOSI(getTestID(testID+19000), getCurrentTaskName(), U_V, -10, Vb, 10, "Loop ON Vb");
				}

			}
		}

		//disconnect resistors + stop forcing
		for(int lnChannel = 0; lnChannel < 72; ++lnChannel)
		{
			setChannel(lnChannel);
			inst()->setIForce(sig(), dblIRange, 0);
			inst()->turnOff(sig());
			inst()->open(sig(), CSC::DMD::VIS_SENSE);

			setCbit(GrRelK3[lnChannel/8], false);
			setCbit(GrRelK4[lnChannel/8], false);
			setCbit(GrRelK5[lnChannel/8], false);
			setCbit(GrRelK6[lnChannel/8], false);
		}


		m_dlog->DLogTestMessage(1,"Get Jupiter temperatures after run\n");

		////Measure jupiter temperature for 72 channels
		for(int loop = 0; loop < lnLoopCntOFF; ++loop)
		{
			for(int lnChannel = 0; lnChannel < 72; ++lnChannel)
			{
				setChannel(lnChannel);
				inst()->setGroupMode(sig(), CSC::DMD::HDVI_VIS);
				inst()->setForceMode(sig(), CSC::DMD::VFVM);
				HWWrite(CSCHDVI_VIS_MonitorFeedback, 0x0403 | 0x0804);
				HWWrite(CSCHDVI_VIS_MeasurementUnit, 0x0A00 | 0x2000);       //set diagnostic to vtemp
				PhxUtils::DmdBus_waitMicroSecDly(slot(), 10000);
				inst()->measure(sig(), Vtemp);
				HWWrite(CSCHDVI_VIS_MeasurementUnit, 0x0600 | 0x2000);       //set diagnostic to va
				PhxUtils::DmdBus_waitMicroSecDly(slot(), 10000);
				inst()->measure(sig(), Va);
				HWWrite(CSCHDVI_VIS_MeasurementUnit, 0x0700 | 0x2000);       //set diagnostic to vb
				PhxUtils::DmdBus_waitMicroSecDly(slot(), 10000);
				inst()->measure(sig(), Vb);
				HWWrite(CSCHDVI_VIS_MonitorFeedback, 0x0000 | 0x0800);

				initJupVTempV[lnChannel] = Vtemp;
				initJupVaVbDiffV[lnChannel] = Va - Vb;

				vtempFPGA = HWRead(0x801104);
				tempDegCelcius = (int) ((Va - Vb) * 1637 - 221);

				ReportMsrmntResultOSI(getTestID(testID+21000), getCurrentTaskName(), U_V, -10, Va-Vb, 10, "Loop OFF Va-Vb");
				ReportMsrmntResultOSI(getTestID(testID+22000), getCurrentTaskName(), U_deg_C, 0, tempDegCelcius, 110, "Loop OFF Va-Vb Temperature");
				ReportMsrmntResultOSI(getTestID(testID+23000), getCurrentTaskName(), U_V, -10, Vtemp, 10, "Loop OFF Vtemp");
				ReportMsrmntResultOSI(getTestID(testID+24000), getCurrentTaskName(), U_NULL, 0, vtempFPGA, 30000, "Loop OFF vtempFPGA");

				if(debugEnable){
					ReportMsrmntResultOSI(getTestID(testID+26000), getCurrentTaskName(), U_V, -10, gpibV, 10, "Loop ON gpibV");
					ReportMsrmntResultOSI(getTestID(testID+27000), getCurrentTaskName(), U_V, -10, Vtemp - initJupVTempV[lnChannel], 10, "Loop OFF Delta");
					ReportMsrmntResultOSI(getTestID(testID+28000), getCurrentTaskName(), U_V, -10, Va, 10, "Loop OFF Va");
					ReportMsrmntResultOSI(getTestID(testID+29000), getCurrentTaskName(), U_V, -10, Vb, 10, "Loop OFF Vb");
				}
			}
			PhxUtils::DmdBus_waitSecDly(slot(), 10);
		}

	}

	/*
	 ** Measure all resistor values for 8 groups
	 */
	m_dlog->DLogTestMessage(1,"Measure load resistors after run\n");

	doCALResistorMeasurement();

}
