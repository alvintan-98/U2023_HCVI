//Linux Style EOL
/*******************************************************************************************
 **	 _    _ _______      _______  __      __       _  __ _           _   _
 **	| |  | |  __ \ \    / /_   _| \ \    / /      (_)/ _(_)         | | (_)
 **	| |__| | |  | \ \  / /  | |    \ \  / /__ _ __ _| |_ _  ___ __ _| |_ _  ___  _ __
 **	|  __  | |  | |\ \/ /   | |     \ \/ / _ \ '__| |  _| |/ __/ _` | __| |/ _ \| '_ \
 **	| |  | | |__| | \  /   _| |_     \  /  __/ |  | | | | | (_| (_| | |_| | (_) | | | |
 **	|_|  |_|_____/   \/   |_____|     \/ \___|_|  |_|_| |_|\___\__,_|\__|_|\___/|_| |_|
 **
 **	FILE:		CSHDVIVerifyIClamps.cpp
 **	DESCRIPTION:	Implementation of HDVI I Clamps Verification.
 **	COPYRIGHTS:	(c)2007 www.salland.com
 **
 *******************************************************************************************/


#ifdef WIN32
#include <windows.h>
#define  strcasecmp  stricmp
#else
#include <unistd.h>
#endif

#include <string>
#include "CSCHDVIVerifyIClamps.h"
#include <cmath>
#include "CSCHDVICalDataset.h"
#include "testerbus/manager/TesterBusIf.h"
#include "PhxUtils.h"

using namespace LTXC;

#define	WRITE(x,y)	for(int iiBoard=0;iiBoard<boardCount();iiBoard++) {setBoardActive(iiBoard);inst()->writeReg(slot(),x,y);}; setBoardActive(0)
#define	READ(x,y)	inst()->readReg(slot(),x,y)

//#define USE_EXTERNAL_METER

//version stuff
#define __CSCHDVIVERSION "$Rev: 854 $"

#define iclamp_factor 1.40

extern DiagRegistry localRegistry[];

CSCHDVIVerifyIClamps::CSCHDVIVerifyIClamps() :
	m_isQuickCheckEnabled(false),
	m_UseAgilent(false),
	m_Use20TP(false)
{
#ifdef USE_EXTERNAL_METER
	CSCHDVITaskBase::disableBoardsParallel();
#else
	CSCHDVITaskBase::enableBoardsParallel();
#endif
}

std::string CSCHDVIVerifyIClamps::getBuildDate()
{
	return __DATE__;
}

std::string CSCHDVIVerifyIClamps::getBuildTime()
{
	return __TIME__;
}

csc::UINT32 CSCHDVIVerifyIClamps::getVersion()
{
	std::string strrev = __CSCHDVIVERSION;
	strrev = strrev.substr(5);
	return atol(strrev.c_str());
}

std::string CSCHDVIVerifyIClamps_QuickCheck::getBuildDate()
{
	return __DATE__;
}

std::string CSCHDVIVerifyIClamps_QuickCheck::getBuildTime()
{
	return __TIME__;
}

csc::UINT32 CSCHDVIVerifyIClamps_QuickCheck::getVersion()
{
	std::string strrev = __CSCHDVIVERSION;
	strrev = strrev.substr(5);
	return atol(strrev.c_str());
}

using namespace std;
using namespace CSC::DMD;
using namespace CSCHDVI;
using namespace CSCHDVI::REGDEF;

void CSCHDVIVerifyIClamps::UpdateCharParams()
{
	if(! DiagSupportLib::GetCharParameter("HDVI/VERIFICATION/ICLAMP/Use20TP", m_Use20TP))
	{
		m_Use20TP = false;
	}
}

void CSCHDVIVerifyIClamps::registerTask()
{
}

bool CSCHDVIVerifyIClamps::test()
{
	bool bPassFail = keTR_PASSED;
	bool bGetFailed = false;
	int iCurrentChannel;
	vector<double> iranges;
	vector<double> vranges;
	unsigned int iIRangeCounter,iVRangeCounter;

	const char *testName;

	if(m_isQuickCheckEnabled)
	{
		testName = "IClamps Verification";
	}
	else
	{
		testName = "IClamps Factory Verification";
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
		m_dlog->DLogFailMessage(slot(), 0, 0, getCurrentTaskName(), "HDVI IClamps Verification is only possible without DIB.");
		setAbort();
		return keTR_ABORTED;
	}

	// init calibration meter
	if(!m_isQuickCheckEnabled)
	{
#ifdef USE_EXTERNAL_METER
		m_meter = getDMM();   // initialize cal-meter
		if(m_meter)
		{
			m_meter->reset();
		}

		// read id from meter.
		if (m_meter)
		{
			m_UseAgilent=true;
		}
		else
		{
			m_UseAgilent=false;
		}
#else
		m_UseAgilent=false;
		m_meter = NULL;
#endif
	}
	else
	{
		m_meter = NULL;
		m_UseAgilent = false;
	}

	// reset whole hdvi board
	selectAllChannels();	// select all channels
	// reset channels
	inst()->reset(sig(),RESET_SETTINGS);
	inst()->reset(sig(),RESET_CONNECTIONS);

	// configure agilent meter for measuring voltages.
	if(m_UseAgilent)
	{
		if(m_meter)
		m_meter->confVoltRng(A3458A_defaultVolt, 1);    // configure as voltage -> line now only available for reference purpose.
		PhxUtils::DmdBus_waitMilliSecDly(slot(), 50);
	}

	if(m_isQuickCheckEnabled)
	{
		bPassFail = ReadResistorValues();	// read from board flash memory
	}

	//Check if resistor values are valid
	for (int iBoard=0; iBoard<boardCount();iBoard++)
	{
		setBoardActive(iBoard);
		if (getResistorValuesValid(slot())==false)
		{
			char szBuf[MaxLen];
			bGetFailed = true;
			sprintf(szBuf, "Resistor values for slot:%d not available",slot());
			m_dlog->DLogTestMessage(1, szBuf);
		}
	}
	if (bGetFailed)
	{
		return keTR_ABORTED;
	}

	FOR_EACH_SEL_CH(iCurrentChannel)
	{
		setChannel(iCurrentChannel);
		inst()->getAvailableIRanges(sig(),iranges);
		for ( iIRangeCounter = 0; iIRangeCounter < iranges.size() ; iIRangeCounter++)
		{
			if(iranges.at(iIRangeCounter)>0.128) // skip ranges <=128mA
			{
				inst()->getAvailableVRanges(sig(),vranges);
				for ( iVRangeCounter = 0 ; iVRangeCounter < vranges.size() ; iVRangeCounter++)
				{
					bPassFail = VerifyIClamps(iCurrentChannel,vranges.at(iVRangeCounter),iranges.at(iIRangeCounter),0,0);

					// check if user aborts checker.
					bool reset_pushed = DiagSupportLib::DiagUserReset();
					if (reset_pushed)
					{
						setAbort();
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

/**
  *	Verifies a FvRange-MiRange combination with the Agilent.
  *
  *
  *	\param	voidMiRange
  *
  *	\return	bool pass/fail flag
  */
bool CSCHDVIVerifyIClamps::VerifyIClamps(int iChannel, double FvRange, double dblIClampRange, signed int lIclampsHiTestNumber,signed int lIclampsLoTestNumber)
{
	bool bPassFail = keTR_PASSED;
	int iMeasPoint,iMaxPoints, iResistorBankSize, iUsedBankResistor;
	double dblIClampStep,dblICLampValue,dblIclampMeasured,dblRefValue;
	double dblAccuracy, dblIcExpected;
	int iAvgCount = 128; // -> 2^7 = 128 measurements
	char szBuf[MaxLen];
	bool reset_pushed;
	csc::UINT32 samplecount;

	// init checker.
	iResistorBankSize = 7; 	// don't use the short. Is difficult to use with measuring the voltage drop over it.
	if(m_isQuickCheckEnabled)
	{
		iMaxPoints = 2;
	}
	else
	{
		if(m_Use20TP)
		{
			iMaxPoints = 20;
		}
		else
		{
			iMaxPoints = 10;
		}
	}

	setChannel(iChannel);
	// select 1st available channel   // reset this channel
	inst()->reset(sig(),RESET_SETTINGS);
	inst()->reset(sig(),RESET_CONNECTIONS);

	//Default Cal Values
	// This is not allowed, try code without these lines
	// WRITE(CSCHDVI_VIS_ICLSourceOffset , 0x8000);
	// WRITE(CSCHDVI_VIS_ICLSourceGain , 0x8000);
	// WRITE(CSCHDVI_VIS_ICLSinkOffset , 0x8000);
	// WRITE(CSCHDVI_VIS_ICLSinkGain , 0x8000);

	dblIClampStep = dblIClampRange/iMaxPoints;	// step only goes from sero to max.

	// find out which resistor is usable
	iUsedBankResistor	 = 0;
	while(iUsedBankResistor<iResistorBankSize)
	{
		if(( (dblIClampRange * getResistorValue(slot(),iUsedBankResistor)) < FvRange) && ((dblIClampRange*dblIClampRange*getResistorValue(slot(),iUsedBankResistor))<0.275))
		{
			break; // we found working combination: the full MI range fits into this FV range.
		}
		else
		{
			iUsedBankResistor++;
		}
	}

	if(iUsedBankResistor>=iResistorBankSize)       // no resistor combination possible
	{
		// we must return, because we cannot check in this situation!
		setFail();
		return bPassFail;
	}


	if(m_UseAgilent)
	{
		inst()->connectCal(sig(),(calRelayOptions)(CALRELAY_FORCE|CALRELAY_GUARD));
		inst()->connectCalLoad(sig(),(calLoadOptions)(Resistor_Connection[iUsedBankResistor]|CALLOAD_VIHiS|CALLOAD_VIHiF));      // only connect when current is checked.
	}
	else
	{
		inst()->connectCalLoad(sig(),(calLoadOptions)(Resistor_Connection[iUsedBankResistor]|CALLOAD_VIHiS|CALLOAD_VIHiF|CALLOAD_AD_Hi));      // only connect when current is checked.
	}

	// command below sets ADC to calbus -> only done when we want to use the checker without calibration meter.
	// and then only when we want to take a measurement.
	// WRITE(REG_TEST_COMMAND,0x10);

	// set channel to vis mode
	inst()->setGroupMode(sig(),HDVI_VIS);
	// set to VFVM mode,
	inst()->setForceMode(sig(),VFVM); // Changed to VM now

	// set Measure Voltage range.
	inst()->setVLimitHi(sig(),FvRange,FvRange);
	inst()->setVLimitLo(sig(),-FvRange,FvRange);

	// set the average count
	inst()->setSampleAverageCount(sig(), iAvgCount);

	// connect output to calbus
	waitForHdviReady();
	// set right connection into jupiter
	WRITE(REG_FORCE_SENSE_CONN, 0xC003); // con EF_FB and set dgs.
	WRITE(REG_FEEDBACK_CONTROL,0x380);   // set monitor feedback to ext sense.

	// first try the Iclamp Sources.
	// force meter to upper voltage -> source clamps will be activated.
	inst()->setIClampSink(sig(),dblIClampRange,dblIClampRange);	// set source and sink clamps to lowest value.
	inst()->setIClampSrc(sig(),0.0,dblIClampRange);	// set source and sink clamps to zero.
	inst()->setVForce(sig(),FvRange,FvRange); // set to max value -> Iclamps are activated.

	for(iMeasPoint=0;iMeasPoint<=iMaxPoints;iMeasPoint++)
	{
		//Clear already available samples
		inst()->getCapturedSampleCount(sig(), samplecount);
		if (Core::TesterBusIf().isSimMode())
			samplecount = 1;
		if (samplecount > 0)
		{
			inst()->acquire(sig());
		}

		waitForHdviReady();
		// calculate value for the source clamp

		dblICLampValue=iMeasPoint*dblIClampStep;
		inst()->setIClampSrc(sig(),dblICLampValue,dblIClampRange);	// set source and sink clamps to small value.

		inst()->turnOn(sig());
		PhxUtils::DmdBus_waitMilliSecDly(slot(), 10);
		if(m_UseAgilent)
		{
			if(m_meter)
			{
				m_meter->readMeter(dblRefValue); // Measure current flow
			}
		}
		else
		{
		    // Do measurement on Calbus so switch temp to Calbus
			WRITE(CSCHDVI_VIS_Measurement_Config, 0x4000);             // measure on CALbus
			waitForHdviReady();

			inst()->startMeasure(sig());
			waitForHdviReady();

			WRITE(CSCHDVI_VIS_Measurement_Config, 0x5000);             // measure on Single ended
			waitForHdviReady();
		}

		// gate off
		inst()->turnOff(sig());

		// a.  compare dblForceValue with dblRefValue -> is FV within accuracy?
	   /* if(m_isQuickCheckEnabled)
			iTestNumber = HDVI_TN_QUICKCHECK_ICLAMP;
		else
			iTestNumber = HDVI_TN_VERI_ICLAMP;
		*/
		dblAccuracy = dblIClampRange * 0.5 * getLimitSpec();
		dblIcExpected = dblICLampValue * iclamp_factor;

		signed int subtestnr;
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

		// if we are only doing 10tp make sure the testnumber stays lined up with the 20tp variant
		if(!m_Use20TP  && !m_isQuickCheckEnabled)
		{
			subtestnr += iMeasPoint;
		}

		inst()->getCapturedSampleCount(sig(), samplecount);
		if(m_UseAgilent)
		{
			if ( 0 != samplecount)
			{
				m_dlog->DLogFailMessage(slot(), 0, 0, getCurrentTaskName(), "Incorrect number of samples measured, aborting!");
				return keTR_FAILED;
			}
		}
		else
		{
			if (Core::TesterBusIf().isSimMode())
				samplecount = 1;
			if(1 != samplecount)
			{
				m_dlog->DLogFailMessage(slot(), 0, 0, getCurrentTaskName(), "Incorrect number of samples measured, aborting!");
				return keTR_FAILED;
			}
			else
			{
				inst()->acquire(sig());
			}
		}

		for(int iBoard=0;iBoard<boardCount();iBoard++)
		{
			std::vector<double> results;
			setBoardActive(iBoard);
			if (!m_UseAgilent)
			{
				inst()->getCapturedDataBySite(sig(), iBoard, results);
				if (Core::TesterBusIf().isSimMode()) {
					double const resistor(getResistorValue(slot(),iUsedBankResistor));
					results.push_back(dblIcExpected * resistor);
				}

				if(1 != results.size()) // double check
				{
					m_dlog->DLogFailMessage(slot(), 0, 0, getCurrentTaskName(), "Incorrect number of samples returned, aborting!");
					return keTR_FAILED;
				}

				//External meter measurement so only one from capture
				dblRefValue = results[0];
			}

			dblIclampMeasured = (dblRefValue/getResistorValue(slot(),iUsedBankResistor));

			sprintf(szBuf," IclampsHi (VR%g)",FvRange);
			int ret = ReportMsrmntResultOSI(
								getTestID(subtestnr),
								getCurrentTaskName(),
								U_A,//dblIcExpected,
								dblIcExpected - dblAccuracy,
								dblIclampMeasured,
								dblIcExpected + dblAccuracy,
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
		} // Next board

		reset_pushed = DiagSupportLib::DiagUserReset();
		if (reset_pushed)
		{
			setAbort();
			string str = static_cast<string>(DiagSupportLib::GetExternalName());
			str += " Interrupted by User";
			m_dlog->DLogTestMessage(1,  str.c_str());

			return keTR_FAILED;  //return UDS::RESET;
		}
	} // next measure point

	// now double the Iclamp Sink.
	// force meter to upper voltage -> source clamps will be activated.
	inst()->setIClampSink(sig(),0.0,dblIClampRange);	// set sink to small value.
	inst()->setIClampSrc(sig(),dblIClampRange,dblIClampRange);	// set source to max value.
	inst()->setVForce(sig(),FvRange,-FvRange); // set to min value -> Iclamps are activated.

	for(iMeasPoint=0;iMeasPoint<=iMaxPoints;iMeasPoint++)
	{
		//Clear already available samples
		inst()->getCapturedSampleCount(sig(), samplecount);
		if (Core::TesterBusIf().isSimMode())
			samplecount = 1;
		if (samplecount > 0)
		{
			inst()->acquire(sig());
		}

		waitForHdviReady();
		// calculate value for the source clamp

		dblICLampValue=iMeasPoint*dblIClampStep;
		inst()->setIClampSink(sig(),dblICLampValue,dblIClampRange);	// set source and sink clamps to small value.

		inst()->turnOn(sig());
		PhxUtils::DmdBus_waitMilliSecDly(slot(), 10);

		if(m_UseAgilent)
		{
			if(m_meter)
			{
				m_meter->readMeter(dblRefValue); // Measure current flow
			}
		}
		else
		{
		    // Do measurement on Calbus so switch temp to Calbus
			WRITE(CSCHDVI_VIS_Measurement_Config, 0x4000);             // measure on CALbus
			waitForHdviReady();

			inst()->startMeasure(sig());
			waitForHdviReady();

			WRITE(CSCHDVI_VIS_Measurement_Config, 0x5000);             // measure on Single ended
			waitForHdviReady();
		}

		// gate off
		inst()->turnOff(sig());

		// a.  compare dblForceValue with dblRefValue -> is FV within accuracy?
	   /* if(m_isQuickCheckEnabled)
			iTestNumber = HDVI_TN_QUICKCHECK_ICLAMP;
		else
			iTestNumber = HDVI_TN_VERI_ICLAMP;
		*/
		dblAccuracy = dblIClampRange * 0.5 * getLimitSpec();
		dblIcExpected = -dblICLampValue * iclamp_factor;

		signed int subtestnr = TN_SUBTESTNR_OFFSET;
		if(FvRange == 1.8)
		{
			subtestnr += iMeasPoint;
		}
		else if(FvRange == 3.6)
		{
			subtestnr += TN_RANGE_OFFSET + iMeasPoint;
		}
		else
		{
			subtestnr += 2 * TN_RANGE_OFFSET + iMeasPoint;
		}

		// if we are only doing 10tp make sure the testnumber stays lined up with the 20tp variant
		if(!m_Use20TP  && !m_isQuickCheckEnabled)
		{
			subtestnr += iMeasPoint;
		}

		inst()->getCapturedSampleCount(sig(), samplecount);
		if(m_UseAgilent)
		{
			if ( 0 != samplecount)
			{
				m_dlog->DLogFailMessage(slot(), 0, 0, getCurrentTaskName(), "Incorrect number of samples measured, aborting!");
				return keTR_FAILED;
			}
		}
		else
		{
			if (Core::TesterBusIf().isSimMode())
				samplecount = 1;
			if(1 != samplecount)
			{
				m_dlog->DLogFailMessage(slot(), 0, 0, getCurrentTaskName(), "Incorrect number of samples measured, aborting!");
				return keTR_FAILED;
			}
			else
			{
				inst()->acquire(sig());
			}
		}

		for(int iBoard=0;iBoard<boardCount();iBoard++)
		{
			std::vector<double> results;
			setBoardActive(iBoard);
			if (!m_UseAgilent)
			{
				inst()->getCapturedDataBySite(sig(), iBoard, results);
				if (Core::TesterBusIf().isSimMode()) {
					double const resistor(getResistorValue(slot(),iUsedBankResistor));
					results.push_back(dblIcExpected * resistor);
				}

				if(1 != results.size()) // double check
				{
					m_dlog->DLogFailMessage(slot(), 0, 0, getCurrentTaskName(), "Incorrect number of samples returned, aborting!");
					return keTR_FAILED;
				}

				//External meter measurement so only one from capture
				dblRefValue = results[0];
			}

			dblIclampMeasured = (dblRefValue/getResistorValue(slot(),iUsedBankResistor));

			sprintf(szBuf," IclampsLo (VR%g)",FvRange);
			int ret = ReportMsrmntResultOSI(
								getTestID(subtestnr),
								getCurrentTaskName(),
								U_A,//dblIcExpected,
								dblIcExpected - dblAccuracy,
								dblIclampMeasured,
								dblIcExpected + dblAccuracy,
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
		} // next board

		reset_pushed = DiagSupportLib::DiagUserReset();
		if (reset_pushed)
		{
			setAbort();
			string str = static_cast<string>(DiagSupportLib::GetExternalName());
			str += " Interrupted by User";
			m_dlog->DLogTestMessage(1,  str.c_str());

			return keTR_FAILED;  //return UDS::RESET;
		}
	} // next measure point

	// disconnect calbus to hdvi -> niek is creating a function for this one.
	if(m_UseAgilent)
	{
		inst()->disconnectCal(sig(),(calRelayOptions)CALRELAY_ALL);
	}

	inst()->disconnectCalLoad(sig(),(calLoadOptions)(Resistor_Connection[iUsedBankResistor]|CALLOAD_VIHiS|CALLOAD_VIHiF|CALLOAD_AD_Hi));      // only connect when current is checked.

	// disconnect output from calbus
	waitForHdviReady();
	// set right connection into jupiter
	WRITE(REG_FORCE_SENSE_CONN, 0x8002); // disconnect EF_FB and dgs.
	WRITE(REG_FEEDBACK_CONTROL,0x200);   // reset monitor feedback to ext sense.

	// reset this channel
	inst()->reset(sig(),RESET_SETTINGS);
	inst()->reset(sig(),RESET_CONNECTIONS);

	return bPassFail;
}
