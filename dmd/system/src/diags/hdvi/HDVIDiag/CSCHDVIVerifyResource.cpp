//Linux Style EOL
/*******************************************************************************************
 **	 _    _ _______      _______  __      __       _  __ _           _   _
 **	| |  | |  __ \ \    / /_   _| \ \    / /      (_)/ _(_)         | | (_)
 **	| |__| | |  | \ \  / /  | |    \ \  / /__ _ __ _| |_ _  ___ __ _| |_ _  ___  _ __
 **	|  __  | |  | |\ \/ /   | |     \ \/ / _ \ '__| |  _| |/ __/ _` | __| |/ _ \| '_ \
 **	| |  | | |__| | \  /   _| |_     \  /  __/ |  | | | | | (_| (_| | |_| | (_) | | | |
 **	|_|  |_|_____/   \/   |_____|     \/ \___|_|  |_|_| |_|\___\__,_|\__|_|\___/|_| |_|
 **
 **	FILE:		CSHDVIVerifyResource.cpp
 **	DESCRIPTION:	Implementation of HDVI Resource Verification.
 **	COPYRIGHTS:	(c)2012 www.salland.com
 **
 *******************************************************************************************/

#ifdef WIN32
#include <windows.h>
#define  strcasecmp  stricmp
#else
#include <unistd.h>
#endif

#include <string>
#include "CSCHDVIVerifyResource.h"
#include <cmath>
#include "CSCHDVICalDataset.h"
#include "PhxUtils.h"  //For PhxUtils class

#define	WRITE(x,y)	inst()->writeReg(slot(),x,y)
#define	READ(x,y)	inst()->readReg(slot(),x,y)

//version stuff
#define __CSCHDVIVERSION "$Rev: 878 $"

extern DiagRegistry localRegistry[];

std::string CSCHDVIVerifyResource::getBuildDate()
{
	return __DATE__;
}

std::string CSCHDVIVerifyResource::getBuildTime()
{
	return __TIME__;
}

csc::UINT32 CSCHDVIVerifyResource::getVersion()
{
	std::string strrev = __CSCHDVIVERSION;
	strrev = strrev.substr(5);
	return atol(strrev.c_str());
}

using namespace std;
using namespace CSC::DMD;
using namespace CSCHDVI;
using namespace CSCHDVI::REGDEF;

void CSCHDVIVerifyResource::UpdateCharParams()
{
	if(! DiagSupportLib::GetCharParameter("HDVI/VERIFICATION/MV/VR0", m_arrLimitTable[0]))
	{
		m_arrLimitTable[0] = 0.0009;
	}
	if(! DiagSupportLib::GetCharParameter("HDVI/VERIFICATION/MV/VR1", m_arrLimitTable[1]))
	{
		m_arrLimitTable[1] = 0.0018;
	}
	if(! DiagSupportLib::GetCharParameter("HDVI/VERIFICATION/MV/VR2", m_arrLimitTable[2]))
	{
		m_arrLimitTable[2] = 0.0036;
	}
	// Assume VIR limits are half of VR0 range
	m_arrLimitTable[3] = m_arrLimitTable[0]/2;
}

void CSCHDVIVerifyResource::registerTask()
{
}

bool CSCHDVIVerifyResource::test()
{
	char szLogBuffer[MaxLen];
	bool bPassFail = keTR_PASSED;
	bool UseAgilent=false;
	int iCurrentChannel;
	vector<double> iranges;
	vector<double> vranges;
	unsigned int iVRangeCounter;
	const char *testName = "Resource Factory Verification";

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
	if(isDIBPresent()==true)
	{
		// dib is present -> abort
		m_dlog->DLogFailMessage(slot(), 0, 0, getCurrentTaskName(), "HDVI Resource Verification is only possible without DIB.");
		setAbort();
		return keTR_ABORTED;
	}

	// init calibration meter
	m_meter = getDMM();   // initialize cal-meter
	// read id from meter.
	if(m_meter)
	{
		m_meter->getMeterID(szLogBuffer, MaxLen);    // read meter id -> for verification purposes.
	}
	else
	{
		// DMM not present -> abort
		m_dlog->DLogFailMessage(slot(), 0, 0, getCurrentTaskName(), "DMM not found! HDVI Resource Verification is only possible with a DMM.");
		setAbort();
		return keTR_ABORTED;
	}

	if (m_meter)
	{
		UseAgilent=true;
	}
	else
	{
		UseAgilent=false;
	}

	// reset whole hdvi board
	selectAllChannels();	// select all channels
	inst()->reset(sig(),RESET_SETTINGS);
	inst()->reset(sig(),RESET_CONNECTIONS);
	
	if (UseAgilent)
	{
		// get resistor values
		bPassFail = MeasureResistors();	// determine with agilent
	}
	
//	return bPassFail; //Temp skip ADC check
	
	for (iCurrentChannel = 0 ; iCurrentChannel < 72; iCurrentChannel+=8)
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

		// Do here an extra loop to check the ADC with multiplier 8
		for ( iVRangeCounter = 0 ; iVRangeCounter < vranges.size() + 1 ; iVRangeCounter++)
		{
			if(UseAgilent)
			{
				if (iVRangeCounter < vranges.size())
				{
					// whole range of FV is checked
					bPassFail = VerifyADC(iCurrentChannel,vranges[iVRangeCounter],
											m_arrLimitTable[iVRangeCounter]);
				}
				else
				{
					// VIR range is checked (multiplier 8)
					bPassFail = VerifyADC(iCurrentChannel,1.0,
											m_arrLimitTable[iVRangeCounter]);
				}
			}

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
bool CSCHDVIVerifyResource::VerifyADC(int iChannel, double FvRange, double dblVMLimit)
{
	bool bPassFail = keTR_PASSED;
	int iMeasPoint,iMaxPoints,iStartPoint;
	double dblForceStep,dblForceValue,dblRefValue, dblAdcValue, dblDiff, dblNorm;
	int iAvgCount = 12; // -> 2^12 = 4096 measurements
	char szBuf[MaxLen];
	unsigned int mul=0;

	bool reset_pushed;

	setChannel(iChannel);
	// select 1st available channel   // reset this channel
	inst()->reset(sig(),RESET_SETTINGS);
	inst()->reset(sig(),RESET_CONNECTIONS);

	// configure agilent meter for measuring voltages.
	if(m_meter)
	{
		m_meter->confVoltRng(A3458A_defaultVolt, 1 /*3*/);    // configure as voltage -> line now only available for reference purpose.
		m_meter->setNPLC(A3458A_Volt,1/*2*/);
	}

	// connect calbus to hdvi
	inst()->connectCal(sig(),(calRelayOptions)(CALRELAY_FORCE|CALRELAY_GUARD));
	inst()->connectCalLoad(sig(),(calLoadOptions)(CALLOAD_VIHiS|CALLOAD_VIHiF));      // connect when only voltage is checked.

	PhxUtils::DmdBus_waitMilliSecDly(slot(),10); // wait 10mS

	// set channel to vis mode
	inst()->setGroupMode(sig(),HDVI_VIS);
	// set to VFVM mode,
	inst()->setForceMode(sig(),VFVM);

	inst()->setAccuracyMode(sig(),HDVI_ACCURACY_LOW); // set accuracy to low

	// set Measure Current range.
	inst()->setVLimitHi(sig(),FvRange,FvRange);
	inst()->setVLimitLo(sig(),-FvRange,FvRange);

	// set right connection into jupiter
	waitForHdviReady();
	WRITE(REG_FORCE_SENSE_CONN, 0xC003);	// con EF_FB and set dgs.
	WRITE(REG_FEEDBACK_CONTROL,0x380);		// set monitor feedback to ext sense.
	WRITE(REG_MEAS_UNIT,0x7);				// set measurement unit to ext_sense

	// gate on
	inst()->turnOn(sig());

	// forced reset of DAC Cal entrys AND load DAC cal table.
	waitForHdviReady();
	WRITE(REG_TEST_COMMAND, 0x1004);
	waitForHdviReady();
	PhxUtils::DmdBus_waitMilliSecDly(slot(),10); // wait 10mS

	// init checker points.
	iStartPoint = 0;
	iMaxPoints = 6;

	// determine stepsize regarding forced value
	dblForceStep = (FvRange*2.0)/iMaxPoints;
	dblForceValue = -FvRange;
	
	if (FvRange == 7.0)
	{
		mul = 0;
	}
	else if (FvRange == 3.6)
	{
		mul = 1;
	}
	else if (FvRange == 1.8)
	{
		mul = 2;
	}
	else if (FvRange == 1.0)
	{
		mul = 3;
	}
	else
	{
		m_dlog->DLogTestMessage(1,  "Unknown range!!!");
	}

	for(iMeasPoint=iStartPoint;iMeasPoint<=(iMaxPoints+iStartPoint);iMeasPoint++)
	{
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
		PhxUtils::DmdBus_waitMilliSecDly(slot(),10); // wait 10mS

		// measure high speed FV with agilent.
		if(m_meter)
		{
			m_meter->readMeter(dblRefValue);
		}
		
		inst()->getRawADC(sig(), mul, true, iAvgCount, dblAdcValue);
		
		dblDiff = dblAdcValue - dblRefValue;
		dblNorm = dblForceValue + dblDiff;
		
		signed int subtestnr;
		if (FvRange == 1.8) 
		{
			subtestnr = iMeasPoint;
		}
		else if(FvRange == 3.6)
		{
			subtestnr = TN_RANGE_OFFSET + iMeasPoint;
		}
		else if(FvRange == 7.0)
		{
			subtestnr = 2 * TN_RANGE_OFFSET + iMeasPoint;
		}
		else
		{
			// VIR Range (Multiplier 8)
			subtestnr = 3 * TN_RANGE_OFFSET + iMeasPoint;
		}

		if (FvRange == 1.0)
		{
			sprintf(szBuf," Resource ADC VIR");
		}
		else
		{
			sprintf(szBuf," Resource ADC FV %g",FvRange);
		}
		int ret = ReportMsrmntResultOSI(
							getTestID(subtestnr),
							getCurrentTaskName(),
							U_V,
							dblForceValue - dblVMLimit,
							dblNorm,
							dblForceValue + dblVMLimit,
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
		if (reset_pushed) {
			setAbort();
			string str = static_cast<string>(DiagSupportLib::GetExternalName());
			str += " Interrupted by User";
			m_dlog->DLogTestMessage(1,  str.c_str());

			return keTR_FAILED;  //return UDS::RESET;
		}
	} // next point.

	// gate off
	inst()->turnOff(sig());

	// disconnect output from calbus
	waitForHdviReady();
	// set right connection into jupiter
	WRITE(REG_FORCE_SENSE_CONN, 0x8002); // disconnect EF_FB and dgs.
	WRITE(REG_FEEDBACK_CONTROL,0x200);   // reset monitor feedback to ext sense.

	// disconnect calbus
	inst()->disconnectCal(sig(),(calRelayOptions)CALRELAY_ALL);
	inst()->disconnectCalLoad(sig(),(calLoadOptions)(CALLOAD_VIHiS|CALLOAD_VIHiF));      // connect when only voltage is checked.

	// reset this channel
	inst()->reset(sig(),RESET_SETTINGS);
	inst()->reset(sig(),RESET_CONNECTIONS);

	return bPassFail;
}
