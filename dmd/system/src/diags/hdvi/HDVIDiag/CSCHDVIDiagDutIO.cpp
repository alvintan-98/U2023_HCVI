//////////////////////////////////////////////////////////////////////////////////////
//                                                                                  //
//    Confidential and Proprietary.                                                 //
//    Copyright 2011 by LTX-Credence, Milpitas, California.                         //
//                                                                                  //
//    Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                                                                                  //
//    LTX-Credence reserves all rights, title and interest with respect to copying, //
//    modification or the distribution of such software programs and associated     //
//    documentation.                                                                //
//                                                                                  //
//////////////////////////////////////////////////////////////////////////////////////
//
// Author: Michael P. Bruno
// Module: CSCHDVIDiagDutIO.cpp
// Created: October 10, 2011
// Description:
//             Implementation of class for testing HDVI DUT I/O connectivity.
//
// History:
//            2011/10/10  -mpb- Created.
//
//////////////////////////////////////////////////////////////////////////////////////

#include <string>
#include "CSCHDVIDiagDutIO.h"
#include <cmath>
#include "PhxUtils.h"
#include "testerbus/manager/TesterBusIf.h"

using namespace LTXC;

#define	WRITE(x,y)	inst()->writeReg(slot(),x,y)
#define	READ(x,y)	inst()->readReg(slot(),x,y)

#define __CSCHDVIVERSION "$Rev: 100 $"

extern DiagRegistry localRegistry[];

std::string CSCHDVIDiagDutIO::getBuildDate()
{
	return __DATE__;
}

std::string CSCHDVIDiagDutIO::getBuildTime()
{
	return __TIME__;
}

csc::UINT32 CSCHDVIDiagDutIO::getVersion()
{
	std::string strrev = __CSCHDVIVERSION;
	strrev = strrev.substr(5);
	return atol(strrev.c_str());
}

void CSCHDVIDiagDutIO::UpdateCharParams()
{
}

bool CSCHDVIDiagDutIO::test()
{
	const char *testName = "HDVI DUT IO Check";
	std::string errMsg;
	char szLogBuffer[MaxLen];

	bool bPassFail = keTR_PASSED;

	int iCurrentChannel;
	signed int iAvgCount;
	//int retVal;

	double dblMeasVal;
	double dblMvExpected = 100e-6;  //HF/LS test
	double dblAccuracy = 20e-6;        //HF/LS test
	double MiRange = VIS_IRANGE_1mA;
	double FvRange = VIS_VRANGE_1V8;
	bool isSim = LTXC::Core::TesterBusIf().isSimMode();

#define HDVI_LSENSE_CON 0x8000
#define HDVI_LSENSE_GND 0xC000


	if(MiRange <= VIS_IRANGE_1mA)
	{
		iAvgCount = 14;  // -> 2^14 = 16384 measurements
	}
	else
	{
		iAvgCount = 10;  // -> 2^10 = 1024 measurements (avoid heating)
	}

	m_dlog->useRegistry(localRegistry);
	setCurrentTaskName(testName);
	m_dlog->DLogTestTitle(testName);

	if(PhxUtils::isPhoenixSystem())
	{
		Core::TesterBus::UserSystemTranslator const &translator(Core::TesterBusIf().getUserSystemTranslator());
		int module;
		translator.systemSlot2physicalCageSlot(slot(), module);
		Core::Instrument *msInst = PhxUtils::getMainStreet(module);

		vector<std::string> fbNameList = {"LTXC_PHX_FINGER_HDVI", "LTXC_FB_HDVI"};
		if ((DCVAPI::DiagSupportAPI::rightFingerBoard(msInst, slot(), fbNameList) == false))
		{
			m_dlog->DLogFailMessage(slot(), 0, 0, "Finger board does not match what the test expects",
			" LTXC_PHX_FINGER_HDVI or LTXC_FB_HDVI, PN 974-1396");
			return bPassFail;
		}
	}

	UpdateCharParams();  //Stuff limit structure

	// Get Slot of the board being tested
	std::vector<int> vSlot;
	DiagSupportLib::GetTargetLocation(vSlot);

	if((vSlot.size() < 1))
	{
		// React on missing slot information (theoretically, this cannot happen)
		m_dlog->DLogFailMessage(slot(), 0, 0, getCurrentTaskName(), "No slot information provided.");
		setAbort();
		return keTR_ABORTED;
	}

	// reset whole hdvi board
	for (iCurrentChannel = firstChannel(); iCurrentChannel <= lastChannel(); iCurrentChannel++)
	{
		setChannel(iCurrentChannel);	// select 1st available channel
		// reset channel
		inst()->reset(sig(),RESET_SETTINGS);
		inst()->reset(sig(),RESET_CONNECTIONS);
		WRITE(CSCHDVI_VIS_MonitorFeedback,0xc78);
	}


	FOR_EACH_SEL_CH(iCurrentChannel)
	{
		// check if user aborts checker.
		bool reset_pushed = DiagSupportLib::DiagUserReset();
		if (reset_pushed)
		{
			//setFail();
			inst()->disconnectCalLoad(sig(),(calLoadOptions)(CALLOAD_VIHiS|CALLOAD_VIHiF));
			inst()->disconnectCal(sig(),(calRelayOptions)(CALRELAY_FORCE|CALRELAY_GUARD));
			setAbort();
			string str = static_cast<string>(DiagSupportLib::GetExternalName());
			str += " Interrupted by User";
			m_dlog->DLogTestMessage(1,  str.c_str());
			return bPassFail;  //return UDS::RESET;
		}

		setChannel(iCurrentChannel);

		// set channel to vis mode
		inst()->setGroupMode(sig(), CSC::DMD::HDVI_VIS);

		// set to VFIM mode,
		inst()->setForceMode(sig(), CSC::DMD::VFIM);

		inst()->setAccuracyMode(sig(), CSC::DMD::HDVI_ACCURACY_LOW); // set accuracy to low

		// set Measure Current range.
		inst()->setILimitHi(sig(), MiRange, MiRange);
		inst()->setILimitLo(sig(), -MiRange, MiRange);

		inst()->setIClampSrc(sig(), MiRange, 5e-3);   //0.256, MiRange);
		inst()->setIClampSink(sig(), MiRange, 5e-3);  //0.256, MiRange);

		waitForHdviReady();

		//NOTE: finger board dash number is set by PhxUtils::rightFingerBoard
		if (DiagSupportLib::getFingerDashNum() >= 1)
		{
			//Works on -01 finger cards ONLY
			//---------------------
			//Test HF->LS connection
			//
			//The finger board has a 10K resistor connected between HiF
			//and LoS.  The idea is to force a voltage across this resistor
			//and measure the resulting current
			//
			//---------------------

			//Set connections

			// Connect EXT_FORCE pin to FORCE_BE through internal 3ohm resistor
			// Reset CBIT to connect DUT_GND to LoSense
			WRITE(CSCHDVI_VIS_ForceSence, 0x8003);  //Jupiter Addr 6

			inst()->open(sig(), CSC::DMD::VIS_SENSE);        //Open K1
			inst()->open(sig(), CSC::DMD::VIS_FORCE_LOOP);   //Open K2

			//Set slew rate to 'slowest'
			WRITE(CSCHDVI_VIS_SlewRateOptions, 0x0400);  //Jupiter Addr 7

			//This is specified for 1mA range or smaller
			//Connect internal cap (C-min) and external caps (CapA and Capb)
			WRITE(CSCHDVI_VIS_MeasurementUnit, 0xF8);  //Jupiter Addr 1

			//Force 0V to avoid heating the resistor
			inst()->setVForce(sig(), FvRange, 0.0);
			waitForHdviReady();

			inst()->turnOn(sig());
			waitForHdviReady();

			inst()->setVForce(sig(), FvRange, 1.0);

			PhxUtils::DmdBus_waitMilliSecDly(slot(), 5);
			inst()->doIM(sig(), iAvgCount, MiRange, dblMeasVal);

			sprintf(szLogBuffer," Testing HF/LS connection");

			dblMvExpected = 100e-6;  //Expect 100uA
			dblAccuracy = 20e-6;

			/*retVal =*/ ReportMsrmntResultOSI(
				getTestID(0),
				getCurrentTaskName(),
				U_A,
				dblMvExpected - dblAccuracy,
				dblMeasVal,
				dblMvExpected + dblAccuracy,
				szLogBuffer);

			// set to VFVM mode to avoid VClamps
			inst()->setForceMode(sig(), CSC::DMD::VFVM);

			//decrease the current
			inst()->setVForce(sig(), FvRange, 0.0);

			PhxUtils::DmdBus_waitMilliSecDly(slot(), 5);

			// gate off
			inst()->turnOff(sig());

			waitForHdviReady();
		}  //if finger is -01 or greater

		//---------------------
		//Test HiS and Loop connections
		//
		//The finger board has:
		//1) A 10K resistor connected between HiS and ground
		//2) A 10K resistor connected between LOOP and ground.
		//
		//The idea is to force a 1V  across the resistors and
		//measure the resulting current.  Each of the lines has
		//its own connect relay.  The result, with both the HiS
		//and LOOP connected are connected through 3 parallel
		//10K resistors (some channels have more than one ground
		//pin to test) to ground, resulting in about 300uA total
		//of current flow.  The original spec factored in 50uA
		//from the LoS but this didn't work as expected so it
		//was removed from the expected current
		//
		//NOTE: You cannot have the HiS relay open and expect the
		//circuit to behave so this test will test both connections
		//at the same time.  The following is expected to happen:
		//
		//If the HiS connection or its companion ground pin are not
		//connected there will be only 200uA measured.
		//
		//If the LOOP connection or its companion ground pin are not
		//connected there will be only 100uA measured as the LOOP
		//signal goes through 2 10K resistors.
		//
		//
		//
		//---------------------

		// Connect EXT_FORCE pin to FORCE_BE through internal 3ohm resistor
		// Set CBIT to connect Jupiter DUT_GND pin to Ext_DGS line
		WRITE(CSCHDVI_VIS_ForceSence, 0xC003);  //Jupiter Addr 6

		//Close HIGH SENSE relay
		inst()->close(sig(), CSC::DMD::VIS_SENSE);        //Close K1
		//Close LOOP relay
		inst()->close(sig(), CSC::DMD::VIS_FORCE_LOOP);   //Close K2

		// set to VFIM mode,
		inst()->setForceMode(sig(), CSC::DMD::VFIM);
		waitForHdviReady();

		//This is specified for 1mA range or smaller
		//Connect internal cap (C-min) and external caps (CapA and Capb)
		WRITE(CSCHDVI_VIS_MeasurementUnit, 0xF8);  //Jupiter Addr 1

		//Set slew rate to 'fastest'
		WRITE(CSCHDVI_VIS_SlewRateOptions, 0x07E0);  //Jupiter Addr 7

		//Force 0V to avoid heating the resistor
		inst()->setVForce(sig(), FvRange, 0.0);
		waitForHdviReady();

		inst()->turnOn(sig());
		waitForHdviReady();

		inst()->setVForce(sig(), FvRange, 1.0);

		PhxUtils::DmdBus_waitMilliSecDly(slot(), 5);
		inst()->doIM(sig(), iAvgCount, MiRange, dblMeasVal);

		sprintf(szLogBuffer," Testing HS/Loop connections");

		//300uA for -00 finger cards, 250uA for -01 finger cards
		if (DiagSupportLib::getFingerDashNum() >= 1)
		{
			dblMvExpected = 250e-6;  //Expect 250uA
			dblAccuracy = 25e-6;
		}
		else
		{
			dblMvExpected = 300e-6;  //Expect 300uA
			dblAccuracy = 50e-6;
		}
		if (isSim)
			dblMeasVal = dblMvExpected;


		/*retVal =*/ ReportMsrmntResultOSI(
			getTestID(1000),
			getCurrentTaskName(),
			U_A,
			dblMvExpected - dblAccuracy,
			dblMeasVal,
			dblMvExpected + dblAccuracy,
			szLogBuffer);

		// set to VFVM mode to avoid VClamps
		inst()->setForceMode(sig(), CSC::DMD::VFVM);

		//decrease the current
		inst()->setVForce(sig(), FvRange, 0.0);

		PhxUtils::DmdBus_waitMilliSecDly(slot(), 5);

		// gate off
		inst()->turnOff(sig());

		waitForHdviReady();

		inst()->open(sig(), CSC::DMD::VIS_SENSE);   //Open K1
		inst()->open(sig(), CSC::DMD::VIS_FORCE_LOOP);   //Open K2

		//Tear-down

		// Disconnect EXT_FORCE from FORCE_BE
		// Reset CBIT to connect DUT_GND to LoSense
		WRITE(CSCHDVI_VIS_ForceSence, 0x8002);  //Jupiter Addr 6

		// reset monitor feedback to ext sense.
		WRITE(CSCHDVI_VIS_MonitorFeedback, 0x200);  //Jupiter Addr 4

		// reset monitor feedback and reset capA and CapB connections.
		WRITE(CSCHDVI_VIS_MeasurementUnit, 0x24);  //Jupiter Addr 1

		// set to VFVM mode to avoid VClamps
		inst()->setForceMode(sig(), CSC::DMD::VFVM);

		//decrease the current
		inst()->setVForce(sig(), FvRange, 0.0);

		PhxUtils::DmdBus_waitMilliSecDly(slot(), 5);

		// gate off
		inst()->turnOff(sig());

		waitForHdviReady();

		inst()->reset(sig(),RESET_SETTINGS);
		inst()->reset(sig(),RESET_CONNECTIONS);



		//HS relay closed test
		//Set output to 0 and gate off.
		// set channel to vis mode
		inst()->setGroupMode(sig(), CSC::DMD::HDVI_VIS);

		//Connect internal cap (C-min) and external caps (CapA and Capb)
		WRITE(CSCHDVI_VIS_MeasurementUnit, 0xF8);  //Jupiter Addr 1

		//Set slew rate to 'slowest'
		WRITE(CSCHDVI_VIS_SlewRateOptions, 0x0400);  //Jupiter Addr 7

		//Set accuracy to low
		inst()->setAccuracyMode(sig(), CSC::DMD::HDVI_ACCURACY_LOW); // set accuracy to low

		// set to VFIM mode,
		inst()->setForceMode(sig(), CSC::DMD::IFVM);

		// set current force range and force 0
		inst()->setIForce(sig(), 8.0e-3, 0.0);

		// set measure voltage Range
		inst()->setVLimitHi(sig(), 6.5, 7.0);
		inst()->setVLimitLo(sig(),-1.0, 7.0);

		// set voltage clamps
		inst()->setVClampHi(sig(), 6.5, 7.0);
		inst()->setVClampLo(sig(),-1.0, 7.0);

		waitForHdviReady();

		// set relay K1 to position 1 (closed)
		inst()->close(sig(), CSC::DMD::VIS_SENSE);        //Close K1

		// set relay K2 to position 1 (closed)
		inst()->close(sig(), CSC::DMD::VIS_FORCE_LOOP);   //Close K2

		// set relay K3 to position 2
		WRITE(CSCHDVI_VIS_ForceSence, 0xC003);  //Jupiter Addr 6 K3

		// gate on; wait for hdvi ready
		inst()->turnOn(sig());
		waitForHdviReady();

		// set current force range
		inst()->setIForce(sig(), 8.0e-3, 1.0e-3);

		// wait 5ms to settle
		PhxUtils::DmdBus_waitMilliSecDly(slot(), 5);

		// set number of samples to 1024 (2^10) and measure voltage
		inst()->doVM(sig(), 10, dblMeasVal);
		if (isSim)
			dblMeasVal = 4.0;

		/*retVal =*/ ReportMsrmntResultOSI(
				getTestID(10000),
				getCurrentTaskName(),
				U_V,
				3.5,
				dblMeasVal, //4.0V
				4.5,
				" Testing HS relay closed");

		// set current force to 0
		inst()->setIForce(sig(), 8.0e-3, 0.0);

		// gate off; wait for hdvi ready
		inst()->turnOff(sig());
		waitForHdviReady();


		//HS relay opened test
		//Some of following steps are done in previous test.
		// set output to 0 and gate off.
		// set channel to vis mode
		// set slew rate to 'slowest'
		// set accuracy to low
		// set to VFIM mode,
		// set current force range and force 0
		// set voltage clamps to 6.5V and -1.0V

		// set measure voltage Range
		inst()->setVLimitHi(sig(), 1.8, 1.8);
		inst()->setVLimitLo(sig(),-1.8, 1.8);

		waitForHdviReady();

		// set relay K1 to position 1 (closed)
		// set relay K2 to position 0 (open)
		inst()->open(sig(), CSC::DMD::VIS_FORCE_LOOP);   //Open K2

		// gate on; wait for hdvi ready
		inst()->turnOn(sig());
		waitForHdviReady();

		// set current force range
		inst()->setIForce(sig(), 8.0e-3, 0.25e-3);

		// wait 5ms to settle
		PhxUtils::DmdBus_waitMilliSecDly(slot(), 5);

		// set number of samples and measure voltage
		inst()->doVM(sig(), 10, dblMeasVal);

		/*retVal =*/ ReportMsrmntResultOSI(
				getTestID(11000),
				getCurrentTaskName(),
				U_V,
				0.0,
				dblMeasVal, //25mV
				0.050,
				" Testing HS relay open");

		// set current force to 0
		inst()->setIForce(sig(), 8.0e-3, 0.0);

		// reset monitor feedback and reset capA and CapB connections.
		WRITE(CSCHDVI_VIS_MeasurementUnit, 0x24);  //Jupiter Addr 1

		// gate off; wait for hdvi ready
		inst()->turnOff(sig());
		waitForHdviReady();

		// set relay K1 to position 0 (open)
		inst()->open(sig(), CSC::DMD::VIS_SENSE);        //Close K1

		// set relay K2 to position 0 (open)
		inst()->open(sig(), CSC::DMD::VIS_FORCE_LOOP);   //Close K2

		// set relay K3 to position 1
		WRITE(CSCHDVI_VIS_ForceSence, 0x8002);  //Jupiter Addr 6 K3

		inst()->reset(sig(),RESET_SETTINGS);
		inst()->reset(sig(),RESET_CONNECTIONS);

	}  //channel loop


	return bPassFail;
}
