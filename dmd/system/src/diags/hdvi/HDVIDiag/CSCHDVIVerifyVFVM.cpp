//Linux Style EOL
/*******************************************************************************************
 **	 _    _ _______      _______  __      __       _  __ _           _   _
 **	| |  | |  __ \ \    / /_   _| \ \    / /      (_)/ _(_)         | | (_)
 **	| |__| | |  | \ \  / /  | |    \ \  / /__ _ __ _| |_ _  ___ __ _| |_ _  ___  _ __
 **	|  __  | |  | |\ \/ /   | |     \ \/ / _ \ '__| |  _| |/ __/ _` | __| |/ _ \| '_ \
 **	| |  | | |__| | \  /   _| |_     \  /  __/ |  | | | | | (_| (_| | |_| | (_) | | | |
 **	|_|  |_|_____/   \/   |_____|     \/ \___|_|  |_|_| |_|\___\__,_|\__|_|\___/|_| |_|
 **
 **	FILE:		CSHDVIVerifyVFVM.cpp
 **	DESCRIPTION:	Implementation of HDVI Force Voltage Measure Voltage Verification.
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
#include "CSCHDVIVerifyVFVM.h"
#include <cmath>
#include "CSCHDVICalDataset.h"
#include "PhxUtils.h"

#define	WRITE(x,y)	for(int iiBoard=0;iiBoard<boardCount();iiBoard++) {setBoardActive(iiBoard);inst()->writeReg(slot(),x,y);}; setBoardActive(0)
#define	READ(x,y)	inst()->readReg(slot(),x,y)

//#define USE_EXTERNAL_METER

//version stuff
#define __CSCHDVIVERSION "$Rev: 878 $"

extern DiagRegistry localRegistry[];

//Constructor
CSCHDVIVerifyVFVM::CSCHDVIVerifyVFVM():
	m_UseAgilent(false),
	m_Use20TP(false)
{
#ifdef USE_EXTERNAL_METER
	CSCHDVITaskBase::disableBoardsParallel();
#else
	CSCHDVITaskBase::enableBoardsParallel();
#endif
}

std::string CSCHDVIVerifyVFVM::getBuildDate()
{
	return __DATE__;
}

std::string CSCHDVIVerifyVFVM::getBuildTime()
{
	return __TIME__;
}

csc::UINT32 CSCHDVIVerifyVFVM::getVersion()
{
	std::string strrev = __CSCHDVIVERSION;
	strrev = strrev.substr(5);
	return atol(strrev.c_str());
}

using namespace std;
using namespace CSC::DMD;
using namespace CSCHDVI;
using namespace CSCHDVI::REGDEF;

void CSCHDVIVerifyVFVM::UpdateCharParams()
{
	if(! DiagSupportLib::GetCharParameter("HDVI/VERIFICATION/FV/VR0", m_arrLimitTable[0][0]))
	{
		m_arrLimitTable[0][0] = 0.0036;
	}
	if(! DiagSupportLib::GetCharParameter("HDVI/VERIFICATION/FV/VR1", m_arrLimitTable[1][0]))
	{
		m_arrLimitTable[1][0] = 0.0072;
	}
	if(! DiagSupportLib::GetCharParameter("HDVI/VERIFICATION/FV/VR2", m_arrLimitTable[2][0]))
	{
		m_arrLimitTable[2][0] = 0.015;
	}

	if(! DiagSupportLib::GetCharParameter("HDVI/VERIFICATION/FV_ACC/VR0", m_arrLimitTable[0][1]))
	{
		m_arrLimitTable[0][1] = 0.0018;
	}
	if(! DiagSupportLib::GetCharParameter("HDVI/VERIFICATION/FV_ACC/VR1", m_arrLimitTable[1][1]))
	{
		m_arrLimitTable[1][1] = 0.0036;
	}
	if(! DiagSupportLib::GetCharParameter("HDVI/VERIFICATION/FV_ACC/VR2", m_arrLimitTable[2][1]))
	{
		m_arrLimitTable[2][1] = 0.0070;
	}

	if(! DiagSupportLib::GetCharParameter("HDVI/VERIFICATION/MV/VR0", m_arrLimitTable[0][2]))
	{
		m_arrLimitTable[0][2] = 0.0009;
	}
	if(! DiagSupportLib::GetCharParameter("HDVI/VERIFICATION/MV/VR1", m_arrLimitTable[1][2]))
	{
		m_arrLimitTable[1][2] = 0.0018;
	}
	if(! DiagSupportLib::GetCharParameter("HDVI/VERIFICATION/MV/VR2", m_arrLimitTable[2][2]))
	{
		m_arrLimitTable[2][2] = 0.0036;
	}

	if(! DiagSupportLib::GetCharParameter("HDVI/VERIFICATION/FVMV/Use20TP", m_Use20TP))
	{
		m_Use20TP = false;
	}
}

void CSCHDVIVerifyVFVM::registerTask()
{
}

bool CSCHDVIVerifyVFVM::test()
{
	bool bPassFail = keTR_PASSED;
	int iCurrentChannel;
	vector<double> iranges;
	vector<double> vranges;
	unsigned int iVRangeCounter;
	const char *testName = "VFVM Factory Verification";

	m_dlog->useRegistry(localRegistry);
	setCurrentTaskName(testName);
	m_dlog->DLogTestTitle(testName);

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

	// check if a dib is present
	if(isDIBPresent())
	{
		// dib is present -> abort
		m_dlog->DLogFailMessage(slot(), 0, 0, getCurrentTaskName(), "HDVI VFVM Verification is only possible without DIB.");
		setAbort();
		return keTR_ABORTED;
	}

#ifdef USE_EXTERNAL_METER
	// init calibration meter
	m_meter = getDMM();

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

	// reset whole hdvi board
	selectAllChannels();	// select all channels
	// reset channels
	inst()->reset(sig(),RESET_SETTINGS);
	inst()->reset(sig(),RESET_CONNECTIONS);

	FOR_EACH_SEL_CH(iCurrentChannel)
	{
		setChannel(iCurrentChannel);
		inst()->getAvailableVRanges(sig(),vranges);

		if(vranges.size() > 3)
		{
			// VRanges added?
			m_dlog->DLogFailMessage(slot(), 0, 0, getCurrentTaskName(), "To many VRanges! VRanges Added?");
			setAbort();
			return 0;
		}

		for ( iVRangeCounter = 0 ; iVRangeCounter < vranges.size() ; iVRangeCounter++)
		{
			// check while Fv is master (whole range of FV is checked)
			bPassFail = VerifyVFMV(iCurrentChannel,vranges[iVRangeCounter],
									m_arrLimitTable[iVRangeCounter][0],
									m_arrLimitTable[iVRangeCounter][1],
									m_arrLimitTable[iVRangeCounter][2]);

			// check if user aborts checker.
			bool reset_pushed = DiagSupportLib::DiagUserReset();
			if (reset_pushed)
			{
				setAbort();
				//setFail();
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
bool CSCHDVIVerifyVFVM::VerifyVFMV(int iChannel, double FvRange,
									double dblVFLimit, double dblVFLimitACC, double dblVMLimit)
{
	bool bPassFail = keTR_PASSED;
	int iMeasPoint,iMaxPoints,iStartPoint;
	double dblForceStep,dblForceValue,dblMeasureValue,dblRefValue;
	double dblRef2ndDacCorrValue;
	double dblAccuracy, dblFvExpected, dblMvExpected, dblHiSpeedAccuracy;
	const int iAvgCount = 128;
	char szBuf[MaxLen];
	bool reset_pushed;
	//csc::UINT32 multiplier;
	csc::UINT32 samplecount;

	/*if (FvRange < (10.0 / 8))
	{
		multiplier = 3;
	}
	else if(FvRange < (10.0 / 4))
	{
		multiplier = 2;
	}
	else if(FvRange < (10.0 / 2))
	{
		multiplier = 1;
	}
	else
	{
		multiplier = 0;
	}*/

	setChannel(iChannel);
	// select 1st available channel   // reset this channel
	inst()->reset(sig(),RESET_SETTINGS);
	inst()->reset(sig(),RESET_CONNECTIONS);

	if (m_UseAgilent)
	{
		// configure agilent meter for measuring voltages.
		if(m_meter)
		{
			m_meter->confVoltRng(A3458A_defaultVolt, 1 /*3*/);    // configure as voltage -> line now only available for reference purpose.
			m_meter->setNPLC(A3458A_Volt,1/*2*/);
		}

		// connect calbus to hdvi
		inst()->connectCal(sig(),(calRelayOptions)(CALRELAY_FORCE|CALRELAY_GUARD));
	}
	inst()->connectCalLoad(sig(),(calLoadOptions)(CALLOAD_VIHiS|CALLOAD_VIHiF));      // connect when only voltage is checked.

	PhxUtils::DmdBus_waitMilliSecDly(slot(), 10);

	// set channel to vis mode
	inst()->setGroupMode(sig(),HDVI_VIS);
	// set to VFVM mode,
	inst()->setForceMode(sig(),VFVM);

	inst()->setAccuracyMode(sig(),HDVI_ACCURACY_LOW); // set accuracy to low

	// set Measure Current range.
	inst()->setVLimitHi(sig(),FvRange,FvRange);
	inst()->setVLimitLo(sig(),-FvRange,FvRange);

	// set the average count
	inst()->setSampleAverageCount(sig(), iAvgCount);

	// set right connection into jupiter
	waitForHdviReady();
	WRITE(REG_FORCE_SENSE_CONN, 0xC003); // con EF_FB and set dgs.
	WRITE(REG_FEEDBACK_CONTROL,0x380);   // set monitor feedback to ext sense.
	WRITE(REG_MEAS_UNIT,0x38);
	WRITE(REG_MEAS_UNIT,0x7);   // set measurement unit to ext_sense

	// gate on
	inst()->turnOn(sig());

	// forced reset of DAC Cal entrys AND load DAC cal table.
	waitForHdviReady();
	WRITE(REG_TEST_COMMAND, 0x1004);
	waitForHdviReady();

	// init checker points.
	iStartPoint = 0;

	if(m_Use20TP)
	{
		iMaxPoints = 20;
	}
	else
	{
		iMaxPoints = 10;
	}

	// determine stepsize regarding forced value
	dblForceStep = (FvRange*2.0)/iMaxPoints;
	dblForceValue = -FvRange;

	for(iMeasPoint=iStartPoint;iMeasPoint<=(iMaxPoints+iStartPoint);iMeasPoint++)
	{
		//Clear already available samples
		inst()->getCapturedSampleCount(sig(), samplecount);
		if (samplecount > 0)
		{
			inst()->acquire(sig());
		}

		dblForceValue = (dblForceStep*iMeasPoint)-FvRange;

		if(dblForceValue>FvRange)
		{
			dblForceValue = FvRange;
		}

		// force meter to the right level
		inst()->setVForce(sig(),FvRange,dblForceValue);
		waitForHdviReady();
		WRITE(REG_MEAS_UNIT,0x20);          //CapA and CapB off
		waitForHdviReady();

		// wait until stable
		PhxUtils::DmdBus_waitMilliSecDly(slot(), 10);

		if((m_meter)&&(m_UseAgilent))
		{
			m_meter->readMeter(dblRefValue); // measure high speed FV with agilent.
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

		// now set up again the stuf, but now including the Dac Cal Correction.
		inst()->setAccuracyMode(sig(),HDVI_ACCURACY_HIGH); // set accuracy to high

		// force meter to the right level
		inst()->setVForce(sig(),FvRange,dblForceValue);
		PhxUtils::DmdBus_waitMilliSecDly(slot(), 10);
		// now we have a corrected value

		if((m_meter)&&(m_UseAgilent))
		{
			m_meter->readMeter(dblRef2ndDacCorrValue); // measure high speed FV with agilent.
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

		// do MV
		inst()->startMeasure(sig());
		waitForHdviReady();

		// switch off DAC correction
		inst()->setAccuracyMode(sig(),HDVI_ACCURACY_LOW); // set accuracy to high

		// a.  compare dblForceValue with dblRefValue -> is FV within accuracy?

		signed int subtestnrFVHS;
		signed int subtestnrFVHA;
		signed int subtestnrMV;
		if(FvRange == 1.8)
		{
			subtestnrFVHS = iMeasPoint;
		}
		else if(FvRange == 3.6)
		{
			subtestnrFVHS = TN_RANGE_OFFSET + iMeasPoint;
		}
		else
		{
			subtestnrFVHS = (2 * TN_RANGE_OFFSET) + iMeasPoint;
		}

		// if we are only doing 10tp make sure the testnumber stays lined up with the 20tp variant
		if(!m_Use20TP)
		{
			subtestnrFVHS += iMeasPoint;
		}

		subtestnrFVHA = subtestnrFVHS + 200;
		subtestnrMV = subtestnrFVHA + TN_SUBTESTNR_OFFSET;

		inst()->getCapturedSampleCount(sig(), samplecount);
		if(m_UseAgilent)
		{
			if(1 != samplecount)
			{
				m_dlog->DLogFailMessage(slot(), 0, 0, getCurrentTaskName(), "Incorrect number of samples measured, aborting!");
				return keTR_FAILED;
			}
		}
		else
		{
			if(3 != samplecount)
			{
				m_dlog->DLogFailMessage(slot(), 0, 0, getCurrentTaskName(), "Incorrect number of samples measured, aborting!");
				return keTR_FAILED;
			}
		}

		inst()->acquire(sig());
		for(int iBoard=0;iBoard<boardCount();iBoard++)
		{
			std::vector<double> results;
			setBoardActive(iBoard);
			inst()->getCapturedDataBySite(sig(), iBoard, results);
			if (m_UseAgilent)
			{
				if(1 != results.size()) // double check
				{
					m_dlog->DLogFailMessage(slot(), 0, 0, getCurrentTaskName(), "Incorrect number of samples returned, aborting!");
					return keTR_FAILED;
				}

				//External meter measurement so only one from capture
				dblMeasureValue = results[0];
			}
			else
			{
				if(3 != results.size()) // double check
				{
					m_dlog->DLogFailMessage(slot(), 0, 0, getCurrentTaskName(), "Incorrect number of samples returned, aborting!");
					return keTR_FAILED;
				}

				//3 measurements available from capture
				dblRefValue = results[0];
				dblRef2ndDacCorrValue = results[1];
				dblMeasureValue = results[2];
			}

			dblHiSpeedAccuracy = dblVFLimit * getLimitSpec();
			dblFvExpected = dblForceValue;

			sprintf(szBuf," FV VR %g (FVMV HS mode)",FvRange);
			int ret = ReportMsrmntResultOSI(
								getTestID( subtestnrFVHS),
								getCurrentTaskName(),
								U_V,
								dblFvExpected - dblHiSpeedAccuracy,
								dblRefValue,
								dblFvExpected + dblHiSpeedAccuracy,
								szBuf);

			if(ret == keTR_FAILED)
			{
				setFail();
				bPassFail = keTR_FAILED;
			}

			dblAccuracy = dblVFLimitACC * getLimitSpec();
			sprintf(szBuf," FV VR %g (FVMV HA mode)",FvRange);
			ret = ReportMsrmntResultOSI(
								getTestID( subtestnrFVHA),
								getCurrentTaskName(),
								U_V,
								dblFvExpected - dblAccuracy,
								dblRef2ndDacCorrValue,
								dblFvExpected + dblAccuracy,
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

			reset_pushed = DiagSupportLib::DiagUserReset();
			if (reset_pushed) 
			{
				setAbort();
				string str = static_cast<string>(DiagSupportLib::GetExternalName());
				str += " Interrupted by User";
				m_dlog->DLogTestMessage(1,  str.c_str());

				return keTR_FAILED;  //return UDS::RESET;
			}

			// b.  compare (dblMeasureValue*dblResistorBankValues[iUsedBankResistor]) with dblRefValue -> is MI within accuracy?

			dblMvExpected = dblFvExpected;
			dblAccuracy = dblVMLimit * getLimitSpec();
			// normalize mv value
			dblMeasureValue += (dblMvExpected - dblRef2ndDacCorrValue);

			sprintf(szBuf," MV VR %g (FVMV mode)",FvRange);
			ret = ReportMsrmntResultOSI(
								getTestID( subtestnrMV),
								getCurrentTaskName(),
								U_V,
								dblMvExpected - dblAccuracy,
								dblMeasureValue,
								dblMvExpected + dblAccuracy,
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

			reset_pushed = DiagSupportLib::DiagUserReset();
			if (reset_pushed)
			{
				setAbort();
				string str = static_cast<string>(DiagSupportLib::GetExternalName());
				str += " Interrupted by User";
				m_dlog->DLogTestMessage(1,  str.c_str());

				return keTR_FAILED;  //return UDS::RESET;
			}
		} // next board
	} // next point.

	// gate off
	inst()->turnOff(sig());

	// disconnect output from calbus
	waitForHdviReady();
	// set right connection into jupiter
	WRITE(REG_FORCE_SENSE_CONN, 0x8002); // disconnect EF_FB and dgs.
	WRITE(REG_FEEDBACK_CONTROL,0x200);   // reset monitor feedback to ext sense.

	if (m_UseAgilent)
	{
		// disconnect calbus
		inst()->disconnectCal(sig(),(calRelayOptions)CALRELAY_ALL);
	}
	inst()->disconnectCalLoad(sig(),(calLoadOptions)(CALLOAD_VIHiS|CALLOAD_VIHiF));      // connect when only voltage is checked.

	// reset this channel
	inst()->reset(sig(),RESET_SETTINGS);
	inst()->reset(sig(),RESET_CONNECTIONS);

	return bPassFail;
}
