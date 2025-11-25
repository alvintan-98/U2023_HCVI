//Linux Style EOL
/*******************************************************************************************
 **	 _    _ _______      _______  __      __       _  __ _           _   _
 **	| |  | |  __ \ \    / /_   _| \ \    / /      (_)/ _(_)         | | (_)
 **	| |__| | |  | \ \  / /  | |    \ \  / /__ _ __ _| |_ _  ___ __ _| |_ _  ___  _ __
 **	|  __  | |  | |\ \/ /   | |     \ \/ / _ \ '__| |  _| |/ __/ _` | __| |/ _ \| '_ \
 **	| |  | | |__| | \  /   _| |_     \  /  __/ |  | | | | | (_| (_| | |_| | (_) | | | |
 **	|_|  |_|_____/   \/   |_____|     \/ \___|_|  |_|_| |_|\___\__,_|\__|_|\___/|_| |_|
 **
 **	FILE:		CSHDVIVerifyVMDiff.cpp
 **	DESCRIPTION:	Implementation of HDVI Measure Voltage in differential Verification.
 **	COPYRIGHTS:	(c)2007 www.salland.com
 **
 *******************************************************************************************/
/*
 * Jan 15th 2010, RGB: Changed for Write Enable bits (indicated by @@ )
*/

#ifdef WIN32
#include <windows.h>
#define  strcasecmp  stricmp
#else
#include <unistd.h>
#endif

#include <string>
#include "CSCHDVIVerifyVMDiff.h"
#include <cmath>
#include "CSCHDVICalDataset.h"
#include "PhxUtils.h"

#define	WRITE(x,y)	for(int iiBoard=0;iiBoard<boardCount();iiBoard++) {setBoardActive(iiBoard);inst()->writeReg(slot(),x,y);}; setBoardActive(0);
#define	READ(x,y)	inst()->readReg(slot(),x,y)

//#define USE_EXTERNAL_METER

//version stuff
#define __CSCHDVIVERSION "$Rev: 854 $"

extern DiagRegistry localRegistry[];

CSCHDVIVerifyVMDiff::CSCHDVIVerifyVMDiff() :
	m_UseAgilent(false)
{
#ifdef USE_EXTERNAL_METER
	CSCHDVITaskBase::disableBoardsParallel();
#else
	CSCHDVITaskBase::enableBoardsParallel();
#endif
}

std::string CSCHDVIVerifyVMDiff::getBuildDate()
{
	return __DATE__;
}

std::string CSCHDVIVerifyVMDiff::getBuildTime()
{
	return __TIME__;
}

csc::UINT32 CSCHDVIVerifyVMDiff::getVersion()
{
	std::string strrev = __CSCHDVIVERSION;
	strrev = strrev.substr(5);
	return atol(strrev.c_str());
}

using namespace std;
using namespace CSC::DMD;
using namespace CSCHDVI;
using namespace CSCHDVI::REGDEF;

void CSCHDVIVerifyVMDiff::UpdateCharParams()
{
}

void CSCHDVIVerifyVMDiff::registerTask()
{
}

bool CSCHDVIVerifyVMDiff::test()
{
#ifdef USE_EXTERNAL_METER
	char szLogBuffer[MaxLen];
#endif // USE_EXTERNAL_METER

	bool bPassFail = keTR_PASSED;
	int iCurrentChannel;
	vector<double> iranges;
	vector<double> vranges;
	unsigned int iVRangeCounter;
	int maxChannels;

	const char *testName = "VM Differential Factory Verification";
	m_dlog->useRegistry(localRegistry);
	setCurrentTaskName(testName);
	m_dlog->DLogTestTitle(testName);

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
	// check if a dib is present
	if(isDIBPresent()==true)
	{
		// dib is present -> abort
		m_dlog->DLogFailMessage(slot(), 0, 0, getCurrentTaskName(), "HDVI VM Diff Verification is only possible without DIB.");
		setAbort();
		return keTR_ABORTED;
	}

#ifdef USE_EXTERNAL_METER
	// init calibration meter
	m_meter = getDMM();   // initialize cal-meter
	// read id from meter.
	if(m_meter)
	{
		m_meter->getMeterID(szLogBuffer, MaxLen);	// read meter id -> for verification purposes.
	}

	if (m_meter)
	{
		m_UseAgilent=true;
	}
	else
	{
		m_UseAgilent=false;
	}
#else
	m_meter = NULL;
	m_UseAgilent=false;
#endif //USE_EXTERNAL_METER

	if (m_UseAgilent)
	{
		maxChannels = 72;
	}
	else
	{
		maxChannels = 2; // All channels will be done parallel, so no overall channel loop only even and odd
	}

	// reset whole hdvi board
	selectAllChannels();
	inst()->reset(sig(),RESET_SETTINGS);
	inst()->reset(sig(),RESET_CONNECTIONS);

	for (iCurrentChannel = 0 ; iCurrentChannel < maxChannels; ++iCurrentChannel)
	{
		SelectChannels(iCurrentChannel, false); // select original channel
		inst()->getAvailableVRanges(sig(),vranges);
		for ( iVRangeCounter = 0 ; iVRangeCounter < vranges.size() ; iVRangeCounter++)
		{
			bPassFail = VerifyMVdiff(iCurrentChannel,vranges.at(iVRangeCounter),0,0);

			// check if user aborts checker.
			bool reset_pushed = DiagSupportLib::DiagUserReset();
			if (reset_pushed)
			{
				setAbort();
				//setFail();
				if(m_meter !=0)
				{
					m_meter->reset();
					// remove connection with meter
					// delete m_meter;
					m_meter=0;
				}
				string str = static_cast<string>(DiagSupportLib::GetExternalName());
				str += " Interrupted by User";
				m_dlog->DLogTestMessage(1,  str.c_str());

				return bPassFail;  //return UDS::RESET;
			}
		}
	}

	if(m_meter !=0)
	{
		m_meter->reset();
		// remove connection with meter
		// delete m_meter;
		m_meter=0;
	}

	return bPassFail;
}


/**
  *	Verifies a MvDiffRange combination with the Agilent.
  *
  *
  *	\param	voidMiRange
  *
  *	\return	bool pass/fail flag
  */
bool CSCHDVIVerifyVMDiff::VerifyMVdiff(int iChannel, double FvRange, signed int FvTestNumber, signed int MvTestNumber)
{
	bool bPassFail = keTR_PASSED;
	int iMeasPoint,iMaxPoints,iStartPoint;
	double dblForceStep,dblForceValue,dblMeasureValue,dblRefValue,dblMeasRef;
	vector<double> dblMeasRefVect;
	double dblAccuracy, dblMvExpected;
	int iAvgCount = 128; // -> 2^7 = 128 measurements
	signed int subtestnr;
	int maxMeasurements;
	csc::UINT32 samplecount, expSampleCount;

	char szBuf[MaxLen];

	// reset channel which is tested
	SelectChannels(iChannel, false); // select original channel
	inst()->reset(sig(),RESET_SETTINGS);
	inst()->reset(sig(),RESET_CONNECTIONS);

	// select and reset reference channel
	SelectChannels(iChannel, true); // select reference channel
	inst()->reset(sig(),RESET_SETTINGS);
	inst()->reset(sig(),RESET_CONNECTIONS);

	// configure agilent meter for measuring voltages.
	if(m_meter)
	{
		m_meter->confVoltRng(A3458A_defaultVolt, 3);	// configure as voltage -> line now only available for reference purpose.
		m_meter->setNPLC(A3458A_Volt,2);
	}

	// connect calbus to hdvi
	if (m_UseAgilent)
	{
		inst()->connectCal(sig(),(calRelayOptions)(CALRELAY_FORCE|CALRELAY_GUARD));
	}
	inst()->connectCalLoad(sig(),(calLoadOptions)(CALLOAD_VIHiS|CALLOAD_VIHiF));	// connect when only voltage is checked.

	PhxUtils::DmdBus_waitMilliSecDly(slot(), 50);

	// now first setup the reference channel to create a zero

	SelectChannels(iChannel, true); // select reference channel
	// set channel to vis mode
	inst()->setGroupMode(sig(),HDVI_VIS);
	// set to VFVM mode,
	inst()->setForceMode(sig(),VFVM);
	// disable DAC correction
	inst()->setAccuracyMode(sig(),HDVI_ACCURACY_LOW);
	// set lowlevel connections for Jupiter 2
	waitForHdviReady();
	// set right connection into jupiter
	WRITE(REG_FORCE_SENSE_CONN, 0xC000); // set dgs.
	WRITE(REG_FEEDBACK_CONTROL,0x280);   // set monitor feedback to Force_B.
	WRITE(REG_MEAS_UNIT,0x5);   // set monitor feedback to Force_B, and switch off capacitors.
	waitForHdviReady();
	inst()->turnOn(sig());
	inst()->setVForce(sig(),FvRange,0.0);
	// we want to know what is on ForceA so measure with GPIB.
	waitForHdviReady();
	if (m_UseAgilent)
	{
		WRITE(REG_FORCE_SENSE_CONN,0x3); // set sel-ES to Force_A and enable ES_OE
	}
	PhxUtils::DmdBus_waitMilliSecDly(slot(), 10);	// wait 10ms
	waitForHdviReady();

	// set the average count
	inst()->setSampleAverageCount(sig(), iAvgCount);

	//=========================================
	dblMeasRefVect.clear();
	if (m_UseAgilent)
	{
		// measure with agilent
		if(m_meter)
		{
			m_meter->readMeter(dblMeasRef);
		}
		dblMeasRefVect.push_back(dblMeasRef);
	}
	else
	{
		// measure with ADC
		inst()->startMeasure(sig());
		waitForHdviReady();

		inst()->getCapturedSampleCount(sig(), samplecount);
		if(1 != samplecount)
		{
			m_dlog->DLogFailMessage(slot(), 0, 0, getCurrentTaskName(), "(1)Incorrect number of samples measured, aborting!");
			return keTR_FAILED;
		}
		else
		{
			inst()->acquire(sig());
		}
		for(int iBoard=0;iBoard<boardCount();iBoard++)
		{
			std::vector<double> results;
			setBoardActive(iBoard);
			if (m_UseAgilent)
			{
				maxMeasurements = 1;
			}
			else
			{
				maxMeasurements = (72/2);
			}

			for (int iMeasurement=0; iMeasurement < maxMeasurements; iMeasurement++)
			{
				// in case we test parallel the iChannel indicates even=0 odd=1 so construct the channel number
				setChannel((iMeasurement*2) + (1- iChannel));

				inst()->getCapturedDataBySite(sig(), iBoard, results);
				if(1 != results.size()) // double check
				{
					m_dlog->DLogFailMessage(slot(), 0, 0, getCurrentTaskName(), "(2)Incorrect number of samples returned, aborting!");
					return keTR_FAILED;
				}
				dblMeasRefVect.push_back(results[0]);
			}
			SelectChannels(iChannel, true); // select reference channel
		}
	}
	//=========================================

	WRITE(REG_FORCE_SENSE_CONN,0x2); // disable ES_OE -> disconnect from calbus
	waitForHdviReady();

	// now we can step over to the channel which must be tested.

	SelectChannels(iChannel, false); // select original channel
	// set channel to vis mode
	inst()->setGroupMode(sig(),HDVI_VIS);
	// set to VFVM mode,
	inst()->setForceMode(sig(),VFVM);
	// disable DAC correction
	inst()->setAccuracyMode(sig(),HDVI_ACCURACY_LOW);
	// set lowlevel connections for Jupiter 2
	waitForHdviReady();
	// set right connection into jupiter
	WRITE(REG_FORCE_SENSE_CONN, 0xC000); // set dgs.
	WRITE(REG_FEEDBACK_CONTROL,0x280);   // set monitor feedback to Force_B.
	WRITE(REG_MEAS_UNIT,0x5);   // set monitor feedback to Force_B, and switch off capacitors.
	waitForHdviReady();
	inst()->turnOn(sig());
	inst()->setVForce(sig(),FvRange,0.0);
	// we want to know what is on ForceA so measure with GPIB.
	waitForHdviReady();
	if (m_UseAgilent)
	{
		WRITE(REG_FORCE_SENSE_CONN,0x3); // connect EF-FB to measure voltage.
	}
	PhxUtils::DmdBus_waitMilliSecDly(slot(), 10);	// wait 10ms
	waitForHdviReady();

	// set Measure voltage range.
	inst()->setVLimitHi(sig(),FvRange,FvRange);
	inst()->setVLimitLo(sig(),-FvRange,FvRange);

	// set the average count
	inst()->setSampleAverageCount(sig(), iAvgCount);

	// init checker points.
	iStartPoint = 0;
	iMaxPoints = 10;
	subtestnr = 0;

	// determine stepsize regarding forced value
	dblForceStep = (FvRange*2.0)/iMaxPoints;
	dblForceValue = -FvRange;

	for(iMeasPoint=iStartPoint;iMeasPoint<=(iMaxPoints+iStartPoint);iMeasPoint++)
	{
		dblForceValue = (dblForceStep*iMeasPoint)-FvRange;

		if(dblForceValue>FvRange*2.0)
		{
			dblForceValue = FvRange*2.0;
		}

		// force jupiter to the right level
		inst()->setVForce(sig(),FvRange,dblForceValue);

		waitForHdviReady();
		WRITE(REG_MEAS_UNIT,0x20);	//CapA and CapB off
		waitForHdviReady();

		// wait until stable
		PhxUtils::DmdBus_waitMilliSecDly(slot(), 150);

		//=========================================
		// measure high speed FV with agilent.
		//=========================================
		if (m_UseAgilent)
		{
			if(m_meter)
			{
				m_meter->readMeter(dblRefValue);
			}
		}
		else
		{
			inst()->startMeasure(sig());
			waitForHdviReady();
		}

		//=========================================
		// and do a differential measurement with the MV.
		//=========================================
		// Do measurement on Calbus so switch temp to Calbus
		WRITE(CSCHDVI_VIS_Measurement_Config, 0x6000);	// measure differential
		waitForHdviReady();

		inst()->startMeasure(sig());
		waitForHdviReady();

		WRITE(CSCHDVI_VIS_Measurement_Config, 0x5000);	// measure on Single ended
		waitForHdviReady();

		//Calculate test ID
		if(FvRange == 1.8)
		{
			subtestnr = iMeasPoint;
		}
		else if(FvRange == 3.6)
		{
			subtestnr = TN_RANGE_OFFSET + iMeasPoint;
		}
		else
		{
			subtestnr = 2 * TN_RANGE_OFFSET + iMeasPoint;
		}

		if (m_UseAgilent)
		{
			expSampleCount = 1; // one measure done by meter so one left for ADC
		}
		else
		{
			expSampleCount = 2;
		}

		inst()->getCapturedSampleCount(sig(), samplecount);
		if(expSampleCount != samplecount)
		{
			m_dlog->DLogFailMessage(slot(), 0, 0, getCurrentTaskName(), "(3)Incorrect number of samples measured, aborting!");
			return keTR_FAILED;
		}
		else
		{
			inst()->acquire(sig());
		}
		
		for(int iBoard=0;iBoard<boardCount();iBoard++)
		{
			std::vector<double> results;
			setBoardActive(iBoard);
			if (m_UseAgilent)
			{
				maxMeasurements = 1;
			}
			else
			{
				maxMeasurements = (72/2);
			}

			for (int iMeasurement=0; iMeasurement < maxMeasurements; iMeasurement++)
			{
				if (!m_UseAgilent)
				{
					// in case we test parallel the iChannel indicates even=0 odd=1 so construct the channel number
					setChannel((iMeasurement*2) + iChannel);
				}

				inst()->getCapturedDataBySite(sig(), iBoard, results);
				if(expSampleCount != results.size()) // double check
				{
					m_dlog->DLogFailMessage(slot(), 0, 0, getCurrentTaskName(), "(4)Incorrect number of samples returned, aborting!");
					return keTR_FAILED;
				}
				if (!m_UseAgilent)
				{
					dblRefValue = results[results.size()-2];
				}
				dblMeasureValue = results[results.size()-1];

				if (iChannel&1)
				{
					dblMeasureValue = -dblMeasureValue; // invert because of odd channel
				}

				//VDiff measured by DMM
				//Chan ForceV Ref 0V
				double dblDmmVmDiff = dblRefValue - dblMeasRefVect[(iBoard * maxMeasurements) + iMeasurement];

				//Delta between DMM measuremenet and Ideal
				double dblVmDelta = dblForceValue - dblDmmVmDiff;

				//Apply DMM delta to HDVI measurement
				dblMeasureValue += dblVmDelta;

				dblAccuracy = FvRange * 1.0e-3 * getLimitSpec(); // 1000 ppm

				sprintf(szBuf," MV Diff VR %g",FvRange);
				int ret = ReportMsrmntResultOSI(
									getTestID( subtestnr),
									getCurrentTaskName(),
									U_V,//dblMvExpected,
									dblForceValue - dblAccuracy,
									dblMeasureValue,
									dblForceValue + dblAccuracy,
									szBuf);

				if(ret == keTR_FAILED)
				{
					setFail();
					bPassFail = keTR_FAILED;
				}

				if (m_iAction == keCMD_REPEAT_MEASUREMENT)
				{
					 m_dlog->DLogTestMessage(1, "Repeating the measurement");
					 --iMeasPoint;
					 continue;
				}

				bool reset_pushed = DiagSupportLib::DiagUserReset();
				if (reset_pushed)
				{
					setAbort();
					string str = static_cast<string>(DiagSupportLib::GetExternalName());
					str += " Interrupted by User";
					m_dlog->DLogTestMessage(1,  str.c_str());

					return keTR_FAILED;  //return UDS::RESET;
				}

				if (fabs(dblMvExpected-dblMeasureValue) > dblAccuracy)
				{
					setFail();
					bPassFail = keTR_FAILED;
				}
			}
		}
		SelectChannels(iChannel, false); // select original channel
	} // next point.

	SelectChannels(iChannel, false); // select original channel
	inst()->setVForce(sig(),FvRange,0.0);
	// gate off
	inst()->turnOff(sig());

	SelectChannels(iChannel, true); // select reference channel
	inst()->setVForce(sig(),FvRange,0.0);
	// gate off
	inst()->turnOff(sig());

	// disconnect output from calbus
	waitForHdviReady();
	// reset right connection into jupiter
	WRITE(REG_FORCE_SENSE_CONN, 0x8002); // disconnect EF_FB and dgs.
	WRITE(REG_FEEDBACK_CONTROL,0x200);   // reset monitor feedback to ext sense.

	// disconnect calbus
	if(m_UseAgilent)
	{
		inst()->disconnectCal(sig(),(calRelayOptions)CALRELAY_ALL);
	}
	inst()->disconnectCalLoad(sig(),(calLoadOptions)(CALLOAD_VIHiS|CALLOAD_VIHiF));		// connect when only voltage is checked.

	// reset this channel
	SelectChannels(iChannel, true); // select reference channel
	inst()->reset(sig(),RESET_SETTINGS);
	inst()->reset(sig(),RESET_CONNECTIONS);

	SelectChannels(iChannel, false); // select original channel
	inst()->reset(sig(),RESET_SETTINGS);
	inst()->reset(sig(),RESET_CONNECTIONS);

	return bPassFail;
}

/**
  *	Set the right channels active
  *  In case we don't use agilent select even or odd part of the board,
  *
  *	\param	ref  if ref is true select the reference channel otherwise select real channel
  *
  *	\return	void
  */
void CSCHDVIVerifyVMDiff::SelectChannels(int iChannel, bool ref)
{
	if (m_UseAgilent)
	{
		// select one channel at the same time
		int channel;
		if (ref)
		{
			// first find out which channel is our reference channel
			if(iChannel&1)
			{
				// odd channel
				channel = iChannel-1;
			}
			else
			{
				// even channel
				channel = iChannel+1;
			}
		}
		else
		{
			channel = iChannel;
		}

		setChannel(channel);
	}
	else
	{
		// select half board depending on parameters
		if (ref)
		{
			// first find out which channel is our reference channel
			if(iChannel&1)
			{
				// odd channel
				selectEvenChannels();
			}
			else
			{
				// even channel
				selectOddChannels();
			}
		}
		else
		{
			// first find out which channel is our reference channel
			if(iChannel&1)
			{
				// odd channel
				selectOddChannels();
			}
			else
			{
				// even channel
				selectEvenChannels();
			}
		}
	}
}
