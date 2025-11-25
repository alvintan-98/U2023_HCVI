//Linux Style EOL
/*******************************************************************************************
 **	 _    _ _______      _______  __      __       _  __ _           _   _
 **	| |  | |  __ \ \    / /_   _| \ \    / /      (_)/ _(_)         | | (_)
 **	| |__| | |  | \ \  / /  | |    \ \  / /__ _ __ _| |_ _  ___ __ _| |_ _  ___  _ __
 **	|  __  | |  | |\ \/ /   | |     \ \/ / _ \ '__| |  _| |/ __/ _` | __| |/ _ \| '_ \
 **	| |  | | |__| | \  /   _| |_     \  /  __/ |  | | | | | (_| (_| | |_| | (_) | | | |
 **	|_|  |_|_____/   \/   |_____|     \/ \___|_|  |_|_| |_|\___\__,_|\__|_|\___/|_| |_|
 **
 **	FILE:		CSHDVIVerifyVClamps.cpp
 **	DESCRIPTION:	Implementation of HDVI V Clamps Verification.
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
#include "CSCHDVIVerifyVClamps.h"
#include <cmath>
#include "CSCHDVICalDataset.h"
#include "testerbus/manager/TesterBusIf.h"
#include "PhxUtils.h"

using namespace LTXC;

#define	WRITE(x,y)	for(int iiBoard=0;iiBoard<boardCount();iiBoard++) {setBoardActive(iiBoard);inst()->writeReg(slot(),x,y);}; setBoardActive(0);
#define	READ(x,y)	inst()->readReg(slot(),x,y)

//#define USE_EXTERNAL_METER

//version stuff
#define __CSCHDVIVERSION "$Rev: 854 $"

extern DiagRegistry localRegistry[];

// Construction/destruction
CSCHDVIVerifyVClamps::CSCHDVIVerifyVClamps() :
	m_isQuickCheckEnabled(false),
	m_UseAgilent(false)
{
#ifdef USE_EXTERNAL_METER
	CSCHDVITaskBase::disableBoardsParallel();
#else
	CSCHDVITaskBase::enableBoardsParallel();
#endif
}

std::string CSCHDVIVerifyVClamps::getBuildDate()
{
	return __DATE__;
}

std::string CSCHDVIVerifyVClamps::getBuildTime()
{
	return __TIME__;
}

csc::UINT32 CSCHDVIVerifyVClamps::getVersion()
{
	std::string strrev = __CSCHDVIVERSION;
	strrev = strrev.substr(5);
	return atol(strrev.c_str());
}

std::string CSCHDVIVerifyVClamps_QuickCheck::getBuildDate()
{
	return __DATE__;
}

std::string CSCHDVIVerifyVClamps_QuickCheck::getBuildTime()
{
	return __TIME__;
}

csc::UINT32 CSCHDVIVerifyVClamps_QuickCheck::getVersion()
{
	std::string strrev = __CSCHDVIVERSION;
	strrev = strrev.substr(5);
	return atol(strrev.c_str());
}

using namespace std;
using namespace CSC::DMD;
using namespace CSCHDVI;
using namespace CSCHDVI::REGDEF;

void CSCHDVIVerifyVClamps::UpdateCharParams()
{
}

void CSCHDVIVerifyVClamps::registerTask()
{
}

bool CSCHDVIVerifyVClamps::test()
{
	bool bPassFail = keTR_PASSED;
	vector<double> iranges;
	vector<double> vranges;
	unsigned int iIRangeCounter,iVRangeCounter;
	int iCurrentChannel;
	int FirstRange = 0;
	int maxChannels;
	if(!HWREV_3_OR_NEWER)
	{
		FirstRange = 3;
	}

	const char *testName;

	if(m_isQuickCheckEnabled)
	{
		testName = "VClamps Verification";
	}
	else
	{
		testName = "VClamps Factory Verification";
	}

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
		m_dlog->DLogFailMessage(slot(), 0, 0, getCurrentTaskName(), "HDVI VClamps Verification is only possible without DIB.");
		setAbort();
		return keTR_ABORTED;
	}

	// init calibration meter
	if(!m_isQuickCheckEnabled)
	{
#ifdef USE_EXTERNAL_METER
		char szLogBuffer[MaxLen];
		m_meter = getDMM();   // initialize cal-meter
		// read id from meter.
		if(m_meter)
		{
			m_meter->getMeterID(szLogBuffer, MaxLen);    // read meter id -> for verification purposes.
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
#endif
	}
	else
	{
		m_meter = NULL;
		m_UseAgilent=false;
	}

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
		if (m_UseAgilent)
		{
		   setChannel(iCurrentChannel);
		}
		else
		{
			// depending on index select even or odd
			if (0 == iCurrentChannel)
			{
				selectEvenChannels();
			}
			else
			{
				selectOddChannels();
			}
		}
		inst()->getAvailableVRanges(sig(),vranges);
		for ( iVRangeCounter = 1 ; iVRangeCounter < vranges.size() ; iVRangeCounter++)
		{
			inst()->getAvailableIRanges(sig(),iranges);
			for ( iIRangeCounter = FirstRange ; iIRangeCounter < iranges.size() ; iIRangeCounter++)
			{
				if(iranges.at(iIRangeCounter)>=0.008) // only check IR3 and higher.
				{
					if(m_UseAgilent)
					{
						m_dlog->DLogTestMessage(1, "Start Vclamp check with use of agilent:");
					}
					bPassFail = VerifyVClamps(iCurrentChannel,iranges.at(iIRangeCounter),vranges.at(iVRangeCounter),0,0);

					// check if user aborts checker.
					bool reset_pushed = DiagSupportLib::DiagUserReset();
					if (reset_pushed)
					{
						setAbort();
						if(m_meter !=0)
						{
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
		}
	}

	if(m_meter !=0)
	{
		// remove connection with meter
		// delete m_meter;
		m_meter=0;
	}

	return bPassFail;
}


bool CSCHDVIVerifyVClamps::VerifyVClamps(int iChannel, double FiRange, double dblVClampRange, signed int lVcHiTestNumber, signed int lVcLoTestNumber)
{
	bool bPassFail = keTR_PASSED;
	int iMeasPoint,iMaxPoints;
	double dblVClampStep,dblVClampValue,dblForceValue;
#ifdef USE_EXTERNAL_METER
	double dblMeasuredWithAgilentValue;
#else
	double dblMeasuredValue;
	int maxMeasurements;
#endif
	double dblAccuracy, dblVClampExpected;
	int iAvgCount = 1024; // -> 2^10 = 1024 measurements
	signed int subtestnr;
	char szBuf[MaxLen];
	bool reset_pushed;
	csc::UINT32 sampleCount;

	double dblMeasureMaxRangeError = 0.1;  // offset error is max 100mV for all ranges!

	// init checker.
	if(m_isQuickCheckEnabled)
	{
		iMaxPoints = 2;
		dblMeasureMaxRangeError *= 2;
	}
	else
	{
		iMaxPoints = 10;
	}
	dblVClampStep = (dblVClampRange-0.5)/iMaxPoints;	// only 50% of the scale.

	if (m_UseAgilent)
	{
		setChannel(iChannel);
	}
	else
	{
		if (0 == iChannel)
		{
			selectEvenChannels();
		}
		else
		{
			selectOddChannels();
		}
	}
	// select 1st available channel   // reset this channel
	inst()->reset(sig(),RESET_SETTINGS);
	inst()->reset(sig(),RESET_CONNECTIONS);

	// checker works as follows:
	// the jupiter is set into FIMV mode.
	// the output is not loaded, so the output will be limited by the vclamps.
	// at first a positive current is programmed, and the Vclamp-hi is set. The doMV is used to measure the output voltage.
	// 2nd step is that a negative current is programmed and the Vclamplo is set. The doMV measures the voltage.

	// configure agilent meter for measuring voltages.
	if(m_UseAgilent)
	{
		if(m_meter)
		{
			m_meter->confVoltRng(A3458A_defaultVolt, 1);    // configure as voltage -> line now only available for reference purpose.
		}
		PhxUtils::DmdBus_waitMilliSecDly(slot(), 50);
		// connect calbus to hdvi
		inst()->connectCal(sig(),(calRelayOptions)(CALRELAY_FORCE|CALRELAY_GUARD));

		// connect load to calbus
		inst()->connectCalLoad(sig(),(calLoadOptions)(CALLOAD_VIHiS|CALLOAD_VIHiF));      // no resistor connected to load.
	}


	if(m_isQuickCheckEnabled)
	{
		PhxUtils::DmdBus_waitMilliSecDly(slot(), 250);
	}

	// set ADC to calbus -> only done when we want to use the checker without calibration meter.
	// and then only when we want to take a measurement.

	// set channel to vis mode
	inst()->setGroupMode(sig(),HDVI_VIS);

	// set to IFVM mode,
	inst()->setForceMode(sig(),IFVM);

	// set Measure Voltage range.
	inst()->setVLimitHi(sig(),dblVClampRange,dblVClampRange);
	inst()->setVLimitLo(sig(),-dblVClampRange,dblVClampRange);

	// set Vclamps to initial value
	inst()->setVClampHi(sig(),0.0,dblVClampRange);
	inst()->setVClampLo(sig(),-dblVClampRange,dblVClampRange);

	// set the average count
	inst()->setSampleAverageCount(sig(), iAvgCount);

	// double lowlevel connections to connect jupiter to calbus.
	waitForHdviReady();
	// set right connection into jupiter
	if(!HWREV_4_OR_NEWER)
	{
		// older then HW rev 4
		WRITE(REG_MEAS_UNIT,0x5);                       // set MV to ForceB
		WRITE(CSCHDVI_VIS_MeasurementUnit, 0xF8);      // connect Cmin,CapA and CapB.
		WRITE(CSCHDVI_VIS_ForceSence, 0xC000);         //Connect DGS to GND
	}
	else
	{
		// rev4 and newer
		if(m_UseAgilent)
		{
			WRITE(REG_FORCE_SENSE_CONN, 0xC003); // con EF_FB and set dgs.
			WRITE(REG_MEAS_UNIT,0xC7);           // set monitor feedback to ext sense and connect C-min
		}
		else
		{
			WRITE(REG_FORCE_SENSE_CONN, 0xC000); // con EF_FB and set dgs.
			WRITE(REG_MEAS_UNIT,0xC5);           // set monitor feedback Force B and connect C-min
		}
	}
	// 1st loop with Vlcamps hi
	dblForceValue = FiRange;
	inst()->setIForce(sig(),FiRange,dblForceValue);	// set FI to max value -> system is in VclampsHi
	inst()->turnOn(sig());
	inst()->setVClampHi(sig(),0.5,dblVClampRange);

	if(!HWREV_4_OR_NEWER)
	{
		PhxUtils::DmdBus_waitMilliSecDly(slot(), 150);
	}
	else
	{
		PhxUtils::DmdBus_waitMilliSecDly(slot(), 50);
	}

	if(dblVClampRange == 1.8)
	{
		subtestnr = 0;
	}
	else if(dblVClampRange == 3.6)
	{
		subtestnr = TN_RANGE_OFFSET;
	}
	else
	{
		subtestnr = 2 * TN_RANGE_OFFSET;
	}

	if(FiRange == VIS_IRANGE_15uA)
	{
		subtestnr += 0 * TN_SUBTESTNR_OFFSET;
	}
	else if(FiRange == VIS_IRANGE_125uA)
	{
		subtestnr += 10 * TN_SUBTESTNR_OFFSET;
	}
	else if(FiRange == VIS_IRANGE_1mA)
	{
		subtestnr += 20 * TN_SUBTESTNR_OFFSET;
	}
	else if(FiRange == VIS_IRANGE_8mA)
	{
		subtestnr += 30 * TN_SUBTESTNR_OFFSET;
	}
	else if(FiRange == VIS_IRANGE_128mA)
	{
		subtestnr += 40 * TN_SUBTESTNR_OFFSET;
	}
	else
	{
		subtestnr += 50 * TN_SUBTESTNR_OFFSET;
	}

	for(iMeasPoint=0;iMeasPoint<=iMaxPoints;iMeasPoint++)
	{
		//Clear already available samples
		inst()->getCapturedSampleCount(sig(), sampleCount);
		if (Core::TesterBusIf().isSimMode())
			sampleCount = 1;
		if (sampleCount > 0)
		{
			inst()->acquire(sig());
		}

		dblVClampValue= 0.5+(iMeasPoint * dblVClampStep);
		inst()->setVClampHi(sig(),dblVClampValue,dblVClampRange);

		if(!HWREV_4_OR_NEWER)
		{
			// older then hw rev 4
			WRITE(REG_MEAS_UNIT,0x5); // set MV to ForceB
			PhxUtils::DmdBus_waitMilliSecDly(slot(), 150);
		}
		PhxUtils::DmdBus_waitMilliSecDly(slot(), 50);

#ifdef USE_EXTERNAL_METER
		if(m_meter)
		{
			m_meter->readMeter(dblMeasuredWithAgilentValue); // read voltage drop over resistor
			if (Core::TesterBusIf().isSimMode())
				dblMeasuredWithAgilentValue = dblVClampValue;
		}
#endif

		// read current into capture buffer
		inst()->startMeasure(sig());
		waitForHdviReady();

		inst()->getCapturedSampleCount(sig(), sampleCount);
		if (Core::TesterBusIf().isSimMode())
			sampleCount = 1;

		if (sampleCount!=1)
		{
			m_dlog->DLogFailMessage(slot(), 0, 0, getCurrentTaskName(), "Incorrect number of samples measured, aborting!");
			return keTR_FAILED;
		}

		// a.  compare dblForceValue with dblRefValue -> is FV within accuracy?
		dblVClampExpected = dblVClampValue;

		subtestnr += iMeasPoint;

#ifdef USE_EXTERNAL_METER
		dblAccuracy = dblMeasureMaxRangeError;
		if (fabs(dblVClampExpected-dblMeasuredWithAgilentValue) > dblAccuracy)
		{
			setFail();
			bPassFail = keTR_FAILED;
		}
		sprintf(szBuf, " VClampsHi %g (FI %g, Agilent used)",dblVClampRange,FiRange);
		int ret = ReportMsrmntResultOSI(
									getTestID( subtestnr),
									getCurrentTaskName(),
									U_V,
									dblVClampExpected-dblAccuracy,
									dblMeasuredWithAgilentValue,
									dblVClampExpected+dblAccuracy,
									szBuf);
		if(ret == keTR_FAILED)
		{
			setFail();
			bPassFail = keTR_FAILED;
		}
#else
		dblAccuracy = dblMeasureMaxRangeError;
		inst()->acquire(sig());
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
				if (Core::TesterBusIf().isSimMode())
					results.push_back(dblVClampExpected);
				if(1 != results.size()) // double check
				{
					m_dlog->DLogFailMessage(slot(), 0, 0, getCurrentTaskName(), "Incorrect number of samples returned, aborting!");
					return keTR_FAILED;
				}
				dblMeasuredValue = results[0];
				sprintf(szBuf, " VClampsHi %g (FI %g)",dblVClampRange,FiRange);
				int ret = ReportMsrmntResultOSI(
											getTestID( subtestnr),
											getCurrentTaskName(),
											U_V,
											dblVClampExpected-dblAccuracy,
											dblMeasuredValue,
											dblVClampExpected+dblAccuracy,
											szBuf);
				if(ret == keTR_FAILED)
				{
					setFail();
					bPassFail = keTR_FAILED;
				}
			}
		}
		setBoardActive(0);
		if (!m_UseAgilent)
		{
			if (0 == iChannel)
			{
				selectEvenChannels();
			}
			else
			{
				selectOddChannels();
			}
		}
#endif

		if (m_iAction == keCMD_REPEAT_MEASUREMENT)
		{
			m_dlog->DLogTestMessage(1, "Repeating the measurement");
			--iMeasPoint;
			continue;
		}

		reset_pushed = DiagSupportLib::DiagUserReset();
		if (reset_pushed)
		{
			setAbort();
			string str = static_cast<string>(DiagSupportLib::GetExternalName());
			str += " Interrupted by User";
			m_dlog->DLogTestMessage(1,  str.c_str());

			return keTR_FAILED;  //return UDS::RESET;
		}
	} // next point.
	inst()->turnOff(sig());

	// 2nd loop with Vclamps lo
	inst()->setVClampHi(sig(),dblVClampRange,dblVClampRange);
	inst()->setVClampLo(sig(),-dblVClampRange,dblVClampRange);

	dblForceValue = -FiRange;
	inst()->setIForce(sig(),FiRange,-FiRange);	// set FI to max value -> system is in Vclamps
	inst()->turnOn(sig());

	if(dblVClampRange == 1.8)
	{
		subtestnr = 0;
	}
	else if(dblVClampRange == 3.6)
	{
		subtestnr = TN_RANGE_OFFSET;
	}
	else
	{
		subtestnr = 2 * TN_RANGE_OFFSET;
	}

	if(FiRange == VIS_IRANGE_15uA)
	{
		subtestnr += 1 * TN_SUBTESTNR_OFFSET;
	}
	else if(FiRange == VIS_IRANGE_125uA)
	{
		subtestnr += 11 * TN_SUBTESTNR_OFFSET;
	}
	else if(FiRange == VIS_IRANGE_1mA)
	{
		subtestnr += 21 * TN_SUBTESTNR_OFFSET;
	}
	else if(FiRange == VIS_IRANGE_8mA)
	{
		subtestnr += 31 * TN_SUBTESTNR_OFFSET;
	}
	else if(FiRange == VIS_IRANGE_128mA)
	{
		subtestnr += 41 * TN_SUBTESTNR_OFFSET;
	}
	else
	{
		subtestnr += 51 * TN_SUBTESTNR_OFFSET;
	}

	for(iMeasPoint=0;iMeasPoint<=iMaxPoints;iMeasPoint++)
	{
		//Clear already available samples
		inst()->getCapturedSampleCount(sig(), sampleCount);
		if (Core::TesterBusIf().isSimMode())
			sampleCount = 1;
		if (sampleCount > 0)
		{
			inst()->acquire(sig());
		}

		dblVClampValue= -0.5 + iMeasPoint * dblVClampStep * -1;
		inst()->setVClampLo(sig(),dblVClampValue,dblVClampRange);
		PhxUtils::DmdBus_waitMilliSecDly(slot(), 50);
#ifdef USE_EXTERNAL_METER
		if(m_meter)
		{
			m_meter->readMeter(dblMeasuredWithAgilentValue); // read voltage
			if (Core::TesterBusIf().isSimMode())
				dblMeasuredWithAgilentValue = dblVClampValue;
		}
#endif
		// read current into capture buffer
		inst()->startMeasure(sig());
		waitForHdviReady();

		inst()->getCapturedSampleCount(sig(), sampleCount);
		if (Core::TesterBusIf().isSimMode())
			sampleCount = 1;

		if (sampleCount!=1)
		{
			m_dlog->DLogFailMessage(slot(), 0, 0, getCurrentTaskName(), "Incorrect number of samples measured, aborting!");
			return keTR_FAILED;
		}

		// a.  compare dblForceValue with dblRefValue -> is FV within accuracy?
		dblVClampExpected = dblVClampValue;

		subtestnr += iMeasPoint;

#ifdef USE_EXTERNAL_METER
		dblAccuracy = dblMeasureMaxRangeError;
		if (fabs(dblVClampExpected-dblMeasuredWithAgilentValue) > dblAccuracy)
		{
			// fail
			setFail();
			bPassFail = keTR_FAILED;
		}
		sprintf(szBuf, " VClampsLo %g (FI %g, Agilent used)",dblVClampRange,FiRange);
		int ret = ReportMsrmntResultOSI(
									getTestID(subtestnr + 10),
									getCurrentTaskName(),
									U_V,
									dblVClampExpected-dblAccuracy,
									dblMeasuredWithAgilentValue,
									dblVClampExpected+dblAccuracy,
									szBuf);
		if(ret == keTR_FAILED)
		{
			setFail();
			bPassFail = keTR_FAILED;
		}
#else
		dblAccuracy = dblMeasureMaxRangeError;
		inst()->acquire(sig());
		for(int iBoard=0;iBoard<boardCount();iBoard++)
		{
			std::vector<double> results;
			setBoardActive(iBoard);
			for (int iMeasurement=0; iMeasurement < maxMeasurements; iMeasurement++)
			{
				// in case we test parallel the iChannel indicates even=0 odd=1 so construct the channel number
				setChannel((iMeasurement*2) + iChannel);

				inst()->getCapturedDataBySite(sig(), iBoard, results);
				if (Core::TesterBusIf().isSimMode())
					results.push_back(dblVClampExpected);
				if(1 != results.size()) // double check
				{
					m_dlog->DLogFailMessage(slot(), 0, 0, getCurrentTaskName(), "Incorrect number of samples returned, aborting!");
					return keTR_FAILED;
				}
				dblMeasuredValue = results[0];

				sprintf(szBuf, " VClampsLo %g (FI %g)",dblVClampRange,FiRange);
				int ret = ReportMsrmntResultOSI(
											getTestID(subtestnr + 10),
											getCurrentTaskName(),
											U_V,
											dblVClampExpected-dblAccuracy,
											dblMeasuredValue,
											dblVClampExpected+dblAccuracy,
											szBuf);

				if (ret == keTR_FAILED)
				{
					// fail
					setFail();
					bPassFail = keTR_FAILED;
				}
			}
		}
		setBoardActive(0);
		if (!m_UseAgilent)
		{
			if (0 == iChannel)
			{
				selectEvenChannels();
			}
			else
			{
				selectOddChannels();
			}
		}
#endif
		if (m_iAction == keCMD_REPEAT_MEASUREMENT)
		{
			m_dlog->DLogTestMessage(1, "Repeating the measurement");
			--iMeasPoint;
			continue;
		}

		reset_pushed = DiagSupportLib::DiagUserReset();
		if (reset_pushed)
		{
			setAbort();
			string str = static_cast<string>(DiagSupportLib::GetExternalName());
			str += " Interrupted by User";
			m_dlog->DLogTestMessage(1,  str.c_str());

			return keTR_FAILED;  //return UDS::RESET;
		}
	} // next point.

	inst()->turnOff(sig());
	inst()->setIForce(sig(),FiRange,0.0);
	// disconnect output from calbus
	waitForHdviReady();
	// set right connection into jupiter
	WRITE(REG_MEAS_UNIT,0xA4);           // reset monitor feedback and reset C-Min, capA and CapB connections.

	if(m_UseAgilent)
	{
		// set right connection into jupiter
		WRITE(REG_FORCE_SENSE_CONN, 0x8002); // disconnect EF_FB and dgs.

		// disconnect calbus to hdvi
		inst()->disconnectCal(sig(),(calRelayOptions)(CALRELAY_FORCE|CALRELAY_GUARD));

		// disconnect load to calbus
		inst()->disconnectCalLoad(sig(),(calLoadOptions)(CALLOAD_VIHiS|CALLOAD_VIHiF));      // only connect when current is checked.
	}
	// reset this channel
	inst()->reset(sig(),RESET_SETTINGS);
	inst()->reset(sig(),RESET_CONNECTIONS);
	return bPassFail;
}
