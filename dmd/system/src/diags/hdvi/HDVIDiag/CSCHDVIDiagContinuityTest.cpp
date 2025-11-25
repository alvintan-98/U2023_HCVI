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
// Module : CSCHDVIDiagContinuityTest.cpp
// Created: 06/05/2018
// Purpose: Implementation of CSCHDVIDiagContinuityTest Check task.
//              
// History:
//           06/05/2018   -hmoghada- Created.
//
///////////////////////////////////////////////////////////////////////////

#include <string>
#include "CSCHDVIDiagContinuityTest.h"
#include <cmath>
#include "PhxUtils.h"
#include "testerbus/manager/TesterBusIf.h"

using namespace LTXC;

#define	WRITE(x,y)	inst()->writeReg(slot(),x,y)
#define	READ(x,y)	inst()->readReg(slot(),x,y)

#define __CSCHDVIVERSION "$Rev: 100 $"

extern DiagRegistry localRegistry[];

std::string CSCHDVIDiagContinuityTest::getBuildDate()
{
	return __DATE__;
}

std::string CSCHDVIDiagContinuityTest::getBuildTime()
{
	return __TIME__;
}

csc::UINT32 CSCHDVIDiagContinuityTest::getVersion()
{
	std::string strrev = __CSCHDVIVERSION;
	strrev = strrev.substr(5);
	return atol(strrev.c_str());
}

void CSCHDVIDiagContinuityTest::UpdateCharParams()
{
}

void CSCHDVIDiagContinuityTest::setCbit(unsigned long long cbitChannel, bool cbitStateOn)
{
	unsigned long long cbitMask = 0x1;
	cbitMask <<= cbitChannel;
	unsigned long long cbitValue = (cbitStateOn) ? 0 : cbitMask; //ON(0) , OFF(1)

	m_slot9Dibu->setCBits( cbitMask, cbitValue);
}


bool CSCHDVIDiagContinuityTest::test()
{
	const char *testName = "Continuity Test Chk";
	std::string errMsg;
	char buffer[MaxLen];
	bool bPassFail = keTR_PASSED;
	///FILE* fout;

	setCurrentTaskName(testName);
	m_dlog->DLogTestTitle(testName);

	vrange = 7.0;            // voltage range
	IForce = 0.0;            // force current for Full-load test 
	FulmlloopCount = 0;       // Loop count for full load test
	FullCoolDownCount = 20;  // Loop count for cool down after full load test.
	LoopCnt = 100;           // number of loops

	DiagSupportLib::GetCharParameter("LoopCount", LoopCnt);

	unsigned int cbitChannels [] = {
		/*GrRelK1*/ 60, 58, 34, 47, 46, 4, 13, 12, 31,
		/*GrRelK2*/ 61, 59, 44, 38, 37, 5, 7, 6, 30,
		/*GrRelK3*/ 53, 43, 57, 3, 17, 15, 29, 23, 28,
		/*GrRelK4*/ 63, 33, 56, 2, 11, 9, 22, 26, 19,
		/*GrRelK5*/ 52, 42, 55, 1, 16, 14, 27, 20, 24,
		/*GrRelK6*/ 62, 32, 54, 0, 10, 8, 21, 25, 18 };

	for (int grRelDelta = 0, grRelSize = 9; grRelDelta < grRelSize; grRelDelta++)
	{
		//Relay to connect R4 (20R/5W) to Channel-group
		GrRelK3[grRelDelta]=cbitChannels[2*grRelSize+grRelDelta];
		//Relay to connect R5 (20R/5W) to Channel-group
		GrRelK4[grRelDelta]=cbitChannels[3*grRelSize+grRelDelta];
		//Relay to connect R6 (10R/5W) to Channel-group
		GrRelK5[grRelDelta]=cbitChannels[4*grRelSize+grRelDelta];
		//Relay to connect R7 (5R/10W) to Channel-group
		GrRelK6[grRelDelta]=cbitChannels[5*grRelSize+grRelDelta];
	}

	m_meter = getDMM();   // initialize cal-meter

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
	if(!HDVICheckDIBPresenceAGilentMeter() && !Core::TesterBusIf::isSimMode()){
		m_dlog->DLogAbortMessage(slot(), 0, 0, getCurrentTaskName(), "No DIBU resource available. ABORTING.");
		bPassFail=keTR_ABORTED;
		return bPassFail;
	}

	EnablePowerSuppliesDIB();
	ConnectLoSRelays(DIBLevels::GND_LEVEL, true);

	for (int i=1; i<=LoopCnt; i++)
	{
		if (doContinuity() == false) bPassFail=keTR_FAILED;
	}

	return bPassFail;
}


bool CSCHDVIDiagContinuityTest::HDVICheckDIBPresenceAGilentMeter()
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


void CSCHDVIDiagContinuityTest::EnablePowerSuppliesDIB()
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


	for(int i = 0; i < 5; i++)
	{
		///LED indicator
		setCbit(39, true);
		PhxUtils::DmdBus_waitMicroSecDly(slot(), 200000);
		setCbit(39, false);
		PhxUtils::DmdBus_waitMicroSecDly(slot(), 200000);
	}

}

// Connect Low-Sense relay
void CSCHDVIDiagContinuityTest::ConnectLoSRelays(int lnOption, bool connect)
{
	switch (lnOption)
	{
		case GND_LEVEL:
			setCbit(48, connect); ///Connect common low-sense to GND
			break;
		case F0_LEVEL:
			setCbit(45, connect); ///Connect common low-sense to Force-0
			break;
		case F8_LEVEL:
			setCbit(36, connect); ///Connect common low-sense to Force-8
			break;
		default:
			break;
	}
}




//void doContinuity()
bool CSCHDVIDiagContinuityTest::doContinuity()
{
	std::string index;
	char bufferSubtest[100];
	unsigned int testID = 0;
	double limlo = 0;
	double limhi = 0;

	double measV, expectedV;
	int startpoint,endpoint;
	bool PassFail=true;

	double dblIRange = 0.128;
	double dblIForce = 0.01;

	unsigned int GrRelKL[5] = {51, 41, 50, 40, 49};

	for (int mode=0; mode<9; mode++)
	{
		startpoint=0; endpoint=72;
		dblIForce = 0.01;						//default 10mA
		switch(mode)
		{
			case 0:
				sprintf(bufferSubtest," 72 channels using High_Sense\n");

				//Connect Lo Sense to GND on DIB
				ConnectLoSRelays(DIBLevels::GND_LEVEL, true);

				expectedV = 0.195;
				testID = 0;
				break;
			case 1:
				sprintf(bufferSubtest," 72 channels using Loop Signal\n");
				//Connect Hi-Sense to the Hi-Force
				setCbit(GrRelKL[0], true);
				setCbit(GrRelKL[1], true);
				setCbit(GrRelKL[2], true);
				setCbit(GrRelKL[3], true);
				setCbit(GrRelKL[4], true);

				//Connect Lo Sense to GND on DIB
				ConnectLoSRelays(DIBLevels::GND_LEVEL, true);
				expectedV = 0.195;
				testID = 10000;
				break;

			case 2:
				sprintf(bufferSubtest," 8 channels with lifted Low_Sense by HiF8\n");

				//disconnect HiF0 to Low-Sense
				ConnectLoSRelays(DIBLevels::F8_LEVEL, true);
				//Connect 20 Ohm to the High Force
				setCbit(GrRelK3[8], true);
				PhxUtils::DmdBus_waitMicroSecDly(slot(), 5000);

				endpoint=8;
				expectedV = 0.0;
				testID = 20000;
				break;

			case 3:
				sprintf(bufferSubtest," 64 channels with lifted Low_Sense by HiF0\n");

				//Connect HiF0 to Low-Sense
				ConnectLoSRelays(DIBLevels::F0_LEVEL, true);
				//Connect 20 Ohm to the High Force
				setCbit(GrRelK3[0], true);
				PhxUtils::DmdBus_waitMicroSecDly(slot(), 5000);

				startpoint=8;
				expectedV = 0.0;
				testID = 30000;
				break;

			case 4:
				sprintf(bufferSubtest," 72 channels using R5 (20 Ohm) load\n");

				//Connect Lo Sense to GND on DIB
				ConnectLoSRelays(DIBLevels::GND_LEVEL, true);
				dblIForce = 0.05;

				expectedV = 0.975;
				testID = 40000;
				break;
			case 5:
				sprintf(bufferSubtest," 72 channels using R6 (10 Ohm) load\n");

				//Connect Lo Sense to GND on DIB
				ConnectLoSRelays(DIBLevels::GND_LEVEL, true);
				dblIForce = 0.1;

				expectedV = 0.99;
				testID = 50000;
				break;
			case 6:
				sprintf(bufferSubtest," 72 channels using R7 (5 Ohm) load\n");

				//Connect Lo Sense to GND on DIB
				ConnectLoSRelays(DIBLevels::GND_LEVEL, true);

				dblIForce = 0.1;

				expectedV = 0.48;
				testID = 60000;
				break;
			case 7:
				sprintf(bufferSubtest,"Delta U15JP open and UJ15P closed using R7 (5 Ohm) load\n");

				//Connect Lo Sense to GND on DIB
				ConnectLoSRelays(DIBLevels::GND_LEVEL, true);

				dblIForce = 0.1;

				expectedV = 0.0;
				testID = 70000;
				break;
			case 8:
				sprintf(bufferSubtest,"U15JP and K1JP Closed using R7 (5 Ohm) load\n");

				//Connect Lo Sense to GND on DIB
				ConnectLoSRelays(DIBLevels::GND_LEVEL, true);

				dblIForce = 0.1;

				expectedV = 0.0;
				testID = 80000;
				break;

			default:
				break;
		}

		//Connect the load
		for (int PinNo = 0; PinNo < 9; ++PinNo)
		{
			switch(mode)
			{
				case 4:
					//Connect 20 Ohm to the High Force
					setCbit(GrRelK3[PinNo], true);
					break;
				case 5:
					//Connect 10 Ohm to the High Force
					setCbit(GrRelK5[PinNo], true);
					break;
				case 6:
				case 7:
				case 8:
					//Connect 5 Ohm to the High Force
					setCbit(GrRelK6[PinNo], true);
					break;
				default:
					//Connect 20 Ohm to the High Force
					setCbit(GrRelK3[PinNo], true);
					break;
			}
		}
		PhxUtils::DmdBus_waitMicroSecDly(slot(), 5000);

		// special cases for LifteLowSense
		// moved to here to avoid hotswitching over the load relays
		if(2 == mode){
			setChannel(8);
			inst()->setGroupMode(sig(), CSC::DMD::HDVI_VIS);
			inst()->setForceMode(sig(), CSC::DMD::IFVM);
			inst()->close(sig(), CSC::DMD::VIS_SENSE); //close sense
			inst()->setIForce(sig(), 0.01, dblIForce);  //set force 10mA over an 20 Ohm resistor

			inst()->turnOn(sig()); //connect VIS mode
			PhxUtils::DmdBus_waitMicroSecDly(slot(), 1000);
		}

		if(3 == mode){
			setChannel(0);
			inst()->setGroupMode(sig(), CSC::DMD::HDVI_VIS);
			inst()->setForceMode(sig(), CSC::DMD::IFVM);
			inst()->close(sig(), CSC::DMD::VIS_SENSE); //close sense
			inst()->setIForce(sig(), 0.01, dblIForce); //set force 10mA over an 20 Ohm resistor

			inst()->turnOn(sig()); //connect VIS mode
			PhxUtils::DmdBus_waitMicroSecDly(slot(), 1000);
		}

		for(int PinNo = startpoint; PinNo < endpoint; ++PinNo)
		{
			setChannel(PinNo);
			inst()->setGroupMode(sig(), CSC::DMD::HDVI_VIS);
			inst()->setForceMode(sig(), CSC::DMD::IFVM);
			inst()->setIForce(sig(), dblIRange, dblIForce); //set voltage and range
			inst()->turnOn(sig());                           //connect VIS mode

			if(mode == 8) inst()->close(sig(), CSC::DMD::VIS_FORCE_LOOP);
			else inst()->open(sig(), CSC::DMD::VIS_FORCE_LOOP);
			if(mode == 7) inst()->open(sig(), CSC::DMD::VIS_SENSE); //open sense
			else inst()->close(sig(), CSC::DMD::VIS_SENSE);

			PhxUtils::DmdBus_waitMicroSecDly(slot(), 1000);
			inst()->measure(sig(), measV);

			inst()->turnOff(sig()); //disconnect VIS mode
			inst()->open(sig(), CSC::DMD::VIS_SENSE);
			inst()->open(sig(), CSC::DMD::VIS_FORCE_LOOP);

			switch(mode)
			{
				case 7:	//Now we measure the difference between the Sense Photo-Mos Closed and
					//when this switch is open and the sense goes thru the 1MOhm resistor.
					//
					limlo = 0.01;
					limhi = 0.1;
					measV = measV - MeasResult_ClosedSense[PinNo];

					if(keTR_PASSED != ReportMsrmntResultOSI(getTestID(testID), getCurrentTaskName(), U_V, .01, measV, .1, bufferSubtest)){	

						PassFail&=false;
					}
					break;
				case 8:	//Now we measure the difference between the Sense Photo-Mos Closed and
					//when this switch is open and the sense goes thru the 1MOhm resistor.
					limlo = 0.001;
					limhi = 0.1;
					measV = measV - MeasResult_ClosedSense[PinNo];

					if(keTR_PASSED != ReportMsrmntResultOSI(getTestID(testID), getCurrentTaskName(), U_V, .001, measV, .1, bufferSubtest)){

						PassFail&=false;
					}
					break;
				default:
					limlo = expectedV - 0.01;
					limhi = expectedV + 0.01;

					if(keTR_PASSED != ReportMsrmntResultOSI(getTestID(testID), getCurrentTaskName(), U_V, limlo, measV, limhi, bufferSubtest)){

						PassFail&=false;
					}
					MeasResult_ClosedSense[PinNo] = measV;
					break;
			}

		}

		//Disconnect the load
		for (int PinNo = 0; PinNo < 9; ++PinNo)
		{
			setCbit(GrRelK3[PinNo], false);
			setCbit(GrRelK4[PinNo], false);
			setCbit(GrRelK5[PinNo], false);
			setCbit(GrRelK6[PinNo], false);
		}

		setCbit(GrRelKL[0], false);
		setCbit(GrRelKL[1], false);
		setCbit(GrRelKL[2], false);
		setCbit(GrRelKL[3], false);
		setCbit(GrRelKL[4], false);

		//disconnect HiF0 to Low-Sense
		ConnectLoSRelays(DIBLevels::F0_LEVEL, false);
		//disconnect HiF8 to Low-Sense
		ConnectLoSRelays(DIBLevels::F8_LEVEL, false);
		//disconnect Lo Sense to GND on DIB
		ConnectLoSRelays(DIBLevels::GND_LEVEL, false);


		setChannel(0);
		inst()->setGroupMode(sig(), CSC::DMD::HDVI_VIS);
		inst()->turnOff(sig()); //disconnect VIS mode

		setChannel(8);
		inst()->setGroupMode(sig(), CSC::DMD::HDVI_VIS);
		inst()->turnOff(sig()); //disconnect VIS mode

		setChannel(65);
		inst()->setGroupMode(sig(), CSC::DMD::HDVI_VIS);
		inst()->turnOff(sig()); //disconnect VIS mode

	}

	return PassFail;
}
