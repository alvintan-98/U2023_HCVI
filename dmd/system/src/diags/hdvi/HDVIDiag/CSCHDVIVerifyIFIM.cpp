//Linux Style EOL
/*******************************************************************************************
 **	 _    _ _______      _______  __      __       _  __ _           _   _
 **	| |  | |  __ \ \    / /_   _| \ \    / /      (_)/ _(_)         | | (_)
 **	| |__| | |  | \ \  / /  | |    \ \  / /__ _ __ _| |_ _  ___ __ _| |_ _  ___  _ __
 **	|  __  | |  | |\ \/ /   | |     \ \/ / _ \ '__| |  _| |/ __/ _` | __| |/ _ \| '_ \
 **	| |  | | |__| | \  /   _| |_     \  /  __/ |  | | | | | (_| (_| | |_| | (_) | | | |
 **	|_|  |_|_____/   \/   |_____|     \/ \___|_|  |_|_| |_|\___\__,_|\__|_|\___/|_| |_|
 **
 **	FILE:		CSHDVIVerifyIFIM.cpp
 **	DESCRIPTION:	Implementation of HDVI Force Vurrent Measure Current Verification.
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
#include "CSCHDVIVerifyIFIM.h"
#include <cmath>
#include "CSCHDVICalDataset.h"
#include "PhxUtils.h"

#define	WRITE(x,y)	for(int iiBoard=0;iiBoard<boardCount();iiBoard++) {setBoardActive(iiBoard);inst()->writeReg(slot(),x,y);}; setBoardActive(0)
#define	READ(x,y)	inst()->readReg(slot(),x,y)

//#define USE_EXTERNAL_METER

using namespace std;
using namespace CSC::DMD;
using namespace CSCHDVI;
using namespace CSCHDVI::REGDEF;

//version stuff
#define __CSCHDVIVERSION "$Rev: 854 $"

extern DiagRegistry localRegistry[];

//Constructor
CSCHDVIVerifyIFIM::CSCHDVIVerifyIFIM():
	m_UseAgilent(false),
	m_Use20TP(false)
{
#ifdef USE_EXTERNAL_METER
	CSCHDVITaskBase::disableBoardsParallel();
#else
	CSCHDVITaskBase::enableBoardsParallel();
#endif
}

std::string CSCHDVIVerifyIFIM::getBuildDate()
{
	return __DATE__;
}

std::string CSCHDVIVerifyIFIM::getBuildTime()
{
	return __TIME__;
}

csc::UINT32 CSCHDVIVerifyIFIM::getVersion()
{
	std::string strrev = __CSCHDVIVERSION;
	strrev = strrev.substr(5);
	return atol(strrev.c_str());
}

void CSCHDVIVerifyIFIM::UpdateCharParams()
{
	m_arrLimitTable[0][0] = 0;
	m_arrLimitTable[1][0] = 0;
	m_arrLimitTable[2][0] = 0;

	if (! DiagSupportLib::GetCharParameter("HDVI/VERIFICATION/FI/IR3", m_arrLimitTable[3][0]))
	{
		// react to missing float parameter
		m_arrLimitTable[3][0] = 0.0025;
	}
	if(! DiagSupportLib::GetCharParameter("HDVI/VERIFICATION/FI/IR4", m_arrLimitTable[4][0]))
	{
		m_arrLimitTable[4][0] = 0.0025;
	}
	if(! DiagSupportLib::GetCharParameter("HDVI/VERIFICATION/FI/IR5", m_arrLimitTable[5][0]))
	{
		m_arrLimitTable[5][0] = 0.0050;
	}

	if(! DiagSupportLib::GetCharParameter("HDVI/VERIFICATION/MI/IR0", m_arrLimitTable[0][1]))
	{
		m_arrLimitTable[0][1] = 0.0025;
	}
	if(! DiagSupportLib::GetCharParameter("HDVI/VERIFICATION/MI/IR1", m_arrLimitTable[1][1]))
	{
		m_arrLimitTable[1][1] = 0.0025;
	}
	if(! DiagSupportLib::GetCharParameter("HDVI/VERIFICATION/MI/IR2", m_arrLimitTable[2][1]))
	{
		m_arrLimitTable[2][1] = 0.0025;
	}
	if(! DiagSupportLib::GetCharParameter("HDVI/VERIFICATION/MI/IR3", m_arrLimitTable[3][1]))
	{
		m_arrLimitTable[3][1] = 0.0025;
	}
	if(! DiagSupportLib::GetCharParameter("HDVI/VERIFICATION/MI/IR4", m_arrLimitTable[4][1]))
	{
		m_arrLimitTable[4][1] = 0.0025;
	}
	if(! DiagSupportLib::GetCharParameter("HDVI/VERIFICATION/MI/IR5", m_arrLimitTable[5][1]))
	{
		m_arrLimitTable[5][1] = 0.0050;
	}

	if(! DiagSupportLib::GetCharParameter("HDVI/VERIFICATION/FIMI/Use20TP", m_Use20TP))
	{
		m_Use20TP = false;
	}
}

void CSCHDVIVerifyIFIM::registerTask()
{
}

bool CSCHDVIVerifyIFIM::test()
{
	bool bPassFail = keTR_PASSED;
	bool bGetFailed = false;
	vector<double> iranges;
	vector<double> vranges;
	unsigned int iIRangeCounter;
	int iCurrentChannel;
#ifdef USE_EXTERNAL_METER
	char szLogBuffer[MaxLen];
#endif

	int FirstRange = 0;
	const char *testName = "IFIM Factory Verification";

	m_dlog->useRegistry(localRegistry);
	setCurrentTaskName(testName);
	m_dlog->DLogTestTitle(testName);

	if(!HWREV_3_OR_NEWER)
	{
		FirstRange = 3;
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

	// check if a dib is present
	if(isDIBPresent())
	{
		// dib is present -> abort
		m_dlog->DLogFailMessage(slot(), 0, 0, getCurrentTaskName(), "HDVI IFIM Verification is only possible without DIB.");
		setAbort();
		return keTR_ABORTED;
	}

#ifdef USE_EXTERNAL_METER
	// init calibration meter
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
	m_UseAgilent=false;
	m_meter = NULL;
#endif

	// reset whole hdvi board
	selectAllChannels();	// select all channels
	// reset channels
	inst()->reset(sig(),RESET_SETTINGS);
	inst()->reset(sig(),RESET_CONNECTIONS);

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

	// connect calbus to hdvi
	if (m_UseAgilent)
	{
		inst()->connectCal(sig(),(calRelayOptions)(CALRELAY_FORCE|CALRELAY_GUARD));
	}
	inst()->connectCalLoad(sig(),(calLoadOptions)(CALLOAD_VIHiS | CALLOAD_VIHiF));

	FOR_EACH_SEL_CH(iCurrentChannel)
	{
		setChannel(iCurrentChannel);
		inst()->getAvailableIRanges(sig(),iranges);
		if(iranges.size() > 6)
		{
			// IRanges added?
			m_dlog->DLogFailMessage(slot(), 0, 0, getCurrentTaskName(), "To many IRanges! IRanges Added?");
			setAbort();
			return 0;
		}

		for ( iIRangeCounter = FirstRange ; iIRangeCounter < iranges.size() ; iIRangeCounter++)
		{
			if(iranges.at(iIRangeCounter)>=0.008)   // check only IR3 and higher.
			{
				bPassFail = VerifyIFIM(iCurrentChannel,
							iranges[iIRangeCounter],
							0,
							7.0,
							0,
							0,
										m_arrLimitTable[iIRangeCounter][0],
										m_arrLimitTable[iIRangeCounter][1]);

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

	if (m_UseAgilent)
	{
		// disconnect calbus to hdvi
		inst()->disconnectCal(sig(),(calRelayOptions)(CALRELAY_FORCE|CALRELAY_GUARD));
	}
	// disconnect load to calbus
	inst()->disconnectCalLoad(sig(),(calLoadOptions)(CALLOAD_VIHiF | CALLOAD_CAP_1nF));

	if(m_meter !=0)
	{
		// remove connection with meter
		// delete m_meter;
		m_meter=0;
	}
	return bPassFail;
}

bool CSCHDVIVerifyIFIM::VerifyIFIM(int iChannel,
									double FiRange,
									signed int FiTestNumber,
									double MvRange,
									signed int MiTestNumber,
									int iSelectedResistorOffset,
									double dblFILimit,
									double dblMILimit)
{
	bool bPassFail = keTR_PASSED;
	int iMeasPoint,iMaxPoints, iResistorBankSize, iUsedBankResistor, iOptimalBankResistor;
	double dblForceStep,dblMeasureValue,dblRefValue;
	vector<double> dblForceValue; // need to store value for each board because resistors are different.
	vector<double> dblRefValueVect;
	double dblAccuracy, dblFiExpected, dblMiExpected;
	const int iAvgCount = 128;
	bool NoVoltageCheck = false;
	char szBuf[MaxLen];
	bool reset_pushed;
	std::vector<double> results;
	csc::UINT32 samplecount;
	signed int subtestnrFI, subtestnrMI;

	// init checker.
	iResistorBankSize = 7;
	if(m_Use20TP)
	{
		iMaxPoints = 20;
	}
	else
	{
		iMaxPoints = 10;
	}

	dblForceStep = (FiRange*2.0)/iMaxPoints;
	iOptimalBankResistor = 0;

	setChannel(iChannel);

	double dblForceMaxRangeError = dblFILimit;
	double dblForceMaxValueError = dblFILimit;

	double dblMeasureMaxRangeError = dblMILimit;
	double dblMeasureMaxValueError = dblMILimit;

	// we want to check the whole force current range, so we look if we can find a fitting resistor regarding the MV voltage range
	while(iOptimalBankResistor<iResistorBankSize)
	{
		if(((FiRange * FiRange * getResistorValue(slot(),iOptimalBankResistor)) < 0.275 ) && ( (FiRange * getResistorValue(slot(),iOptimalBankResistor)) < MvRange) )
		{
			break; // we found working combination.
		}
		else
		{
			iOptimalBankResistor++;
		}
	}

	if(iOptimalBankResistor>=iResistorBankSize)       // no resistor combination possible.
	{
		// we must return, because this is a non-working combination.
		sprintf(szBuf,"No suitable resistor available for FIMI check in range %g",FiRange);
		m_dlog->DLogFailMessage(slot(), 0, 0, getCurrentTaskName(), szBuf);
		return bPassFail;
	}

	if(iSelectedResistorOffset!=0)
	{
		// change the resistor we want to use
		iUsedBankResistor = iOptimalBankResistor - iSelectedResistorOffset;
		if (iUsedBankResistor < 0)
		{
			iUsedBankResistor = 0;
		}
		if (iUsedBankResistor > iResistorBankSize)
		{
			iUsedBankResistor = iResistorBankSize;
		}
		sprintf(szBuf,"Optimal resistor for FIMI range %g: %g, now used resistor %g, ",FiRange, getResistorValue(slot(),iOptimalBankResistor),getResistorValue(slot(),iUsedBankResistor));
		m_dlog->DLogTestMessage(1, szBuf);
	}
	else
	{
		iUsedBankResistor = iOptimalBankResistor;
	}

	// configure agilent meter for measuring voltages.
	if((m_UseAgilent==true)&&(m_meter))
	{
		m_meter->confVoltRng(A3458A_tenVolt /*A3458A_defaultVolt*/, 1);    // configure as voltage -> line now only available for reference purpose.
	}

	PhxUtils::DmdBus_waitMilliSecDly(slot(), 50);

	inst()->connectCalLoad(sig(),(calLoadOptions)(Resistor_Connection[iUsedBankResistor]));      // only connect when current is checked.

	// set channel to vis mode
	inst()->setGroupMode(sig(),HDVI_VIS);

	inst()->setForceMode(sig(),VFIM);
	inst()->setAccuracyMode(sig(),HDVI_ACCURACY_LOW); // set accuracy to low
	inst()->setVForce(sig(),3.6,0.0);

	// set Measure Current range.
	inst()->setILimitHi(sig(),FiRange,FiRange);
	inst()->setILimitLo(sig(),-FiRange,FiRange);

	// set the average count
	inst()->setSampleAverageCount(sig(), iAvgCount);

	// set right connection into jupiter
	WRITE(REG_FORCE_SENSE_CONN, 0xC003); // con EF_FB and set dgs.
	WRITE(REG_FEEDBACK_CONTROL,0x380);   // set monitor feedback to ext sense.

	WRITE(REG_SLEW_RATE,0x07E0);    // set slew rate to 'fastest' and switch off Con-CExt and Con-Cint
	WRITE(REG_MEAS_UNIT,0xA0);      // connect Cmin,CapB to stabilize current measurement

	inst()->turnOn(sig());
	inst()->setForceMode(sig(),IFIM);       //Set to FI mode after turn on
	inst()->setIForce(sig(),FiRange,0.0);   //Force 0mA

	int extra_point = 0;
	if(FiRange == VIS_IRANGE_8mA)
	{
		extra_point = 2;
	}
	
	for(iMeasPoint=0;iMeasPoint<=(iMaxPoints+extra_point);iMeasPoint++)
	{
		PhxUtils::DmdBus_waitMilliSecDly(slot(), 100);                        //Cool down when forcing 0mA

		//dummy read to get measurement done
		inst()->startMeasure(sig());
		waitForHdviReady();

		//Clear already available samples
		inst()->getCapturedSampleCount(sig(), samplecount);
		if (samplecount > 0)
		{
			inst()->acquire(sig());
		}

		dblForceValue.clear();
		for(int iBoard=0;iBoard<boardCount();iBoard++)
		{
			setBoardActive(iBoard);
			
			if(iMeasPoint<=iMaxPoints)
			{
				dblForceValue.push_back((dblForceStep*iMeasPoint)-FiRange);

				if(fabs(dblForceValue[iBoard] * getResistorValue(slot(),iUsedBankResistor))>MvRange)
				{
					if(dblForceValue[iBoard]<0)
					{
						dblForceValue[iBoard] = -MvRange/getResistorValue(slot(),iUsedBankResistor);
					}
					else
					{
						dblForceValue[iBoard] = MvRange/getResistorValue(slot(),iUsedBankResistor);
					}
				}
			}
			else
			{
				if(iMeasPoint == (1+iMaxPoints))
				{
					dblForceValue.push_back(-1 * IR3_SPEC_CHANGE_VALUE);
				}
				else if(iMeasPoint == (2+iMaxPoints))
				{
					dblForceValue.push_back(IR3_SPEC_CHANGE_VALUE);
				}
				else
				{
					continue;
				}
			}

			if (dblForceValue[iBoard] < -FiRange) 
			{
				dblForceValue[iBoard] = -FiRange;
			}
			if (dblForceValue[iBoard] > FiRange)
			{
				dblForceValue[iBoard] = FiRange;
			}

			// force meter to the right current
			inst()->setIForce(sig(),FiRange,dblForceValue[iBoard]);
		}

		PhxUtils::DmdBus_waitMilliSecDly(slot(), 5);        //was 100

		//Use DMM to read voltage drop over resistor
		//Use this value to calculate expected forced current
		if((m_UseAgilent)&&(m_meter))
		{
			m_meter->readMeter(dblRefValue);
		}
		else
		{
			dblRefValueVect.clear();
			// Do measurement on Calbus so switch temp to Calbus
			WRITE(CSCHDVI_VIS_Measurement_Config, 0x4000);             // measure on CALbus
			inst()->setForceMode(sig(),IFVM);       //Set to MV mode
			waitForHdviReady();
			inst()->startMeasure(sig());
			waitForHdviReady();
			inst()->getCapturedSampleCount(sig(), samplecount);
			if(1 != samplecount)
			{
				m_dlog->DLogFailMessage(slot(), 0, 0, getCurrentTaskName(), "Incorrect number of samples measured, aborting!");
				return keTR_FAILED;
			}
			inst()->acquire(sig());
			for(int iBoard=0;iBoard<boardCount();iBoard++)
			{
				inst()->getCapturedDataBySite(sig(), iBoard, results);

				if(1 != results.size()) // double check
				{
					m_dlog->DLogFailMessage(slot(), 0, 0, getCurrentTaskName(), "Incorrect number of samples returned, aborting!");
					return keTR_FAILED;
				}

				dblRefValueVect.push_back(results[0]);
			}
			inst()->setForceMode(sig(),IFIM);       //Set to MI mode
			WRITE(CSCHDVI_VIS_Measurement_Config, 0x5000);             // measure on Single ended
			waitForHdviReady();
		}


		// read current into dblMeasureValue
		inst()->startMeasure(sig());
		waitForHdviReady();

		//Force 0mA to cool down
		inst()->setIForce(sig(),FiRange,0.0);

		if(FiRange == VIS_IRANGE_15uA)
		{
			subtestnrFI = iMeasPoint;
		}
		else if(FiRange == VIS_IRANGE_125uA)
		{
			subtestnrFI = TN_RANGE_OFFSET + iMeasPoint;
		}
		else if(FiRange == VIS_IRANGE_1mA)
		{
			subtestnrFI = 2 * TN_RANGE_OFFSET + iMeasPoint;
		}
		else if(FiRange == VIS_IRANGE_8mA)
		{
			subtestnrFI = 3 * TN_RANGE_OFFSET + iMeasPoint;
		}
		else if(FiRange == VIS_IRANGE_128mA)
		{
			subtestnrFI = 4 * TN_RANGE_OFFSET + iMeasPoint;
		}
		else 
		{
			subtestnrFI = 5 * TN_RANGE_OFFSET + iMeasPoint;
		}

		// if we are only doing 10tp make sure the testnumber stays lined up with the 20tp variant
		if(!m_Use20TP)
		{
			if(iMeasPoint<=iMaxPoints)
			{
				subtestnrFI += iMeasPoint;
			}
			else
			{
				subtestnrFI += iMaxPoints;
			}
		}

		subtestnrMI = subtestnrFI + TN_SUBTESTNR_OFFSET;

		//====================================
		// a.  Compare programmed FI (dblForceValue) with calculated FI (dblRefValue / resistor)
		//     Is FI within accuracy?
		//====================================

		inst()->getCapturedSampleCount(sig(), samplecount);
		if(1 != samplecount)
		{
			m_dlog->DLogFailMessage(slot(), 0, 0, getCurrentTaskName(), "Incorrect number of samples measured, aborting!");
			return keTR_FAILED;
		}

		inst()->acquire(sig());
		for(int iBoard=0;iBoard<boardCount();iBoard++)
		{
			setBoardActive(iBoard);
			inst()->getCapturedDataBySite(sig(), iBoard, results);

			if(1 != results.size()) // double check
			{
				m_dlog->DLogFailMessage(slot(), 0, 0, getCurrentTaskName(), "Incorrect number of samples returned, aborting!");
				return keTR_FAILED;
			}

			if (!m_UseAgilent)
			{
				dblRefValue = dblRefValueVect[iBoard];
			}

			dblMeasureValue = results[0];

			dblFiExpected = dblForceValue[iBoard];
			if((FiRange == VIS_IRANGE_8mA) && (IR3_SPEC_CHANGE_VALUE < fabs(dblFiExpected)))
			{
				dblAccuracy = (FiRange * dblForceMaxRangeError * 2.0 + fabs(dblFiExpected) * dblForceMaxValueError) * getLimitSpec();
			}
			else
			{
				dblAccuracy = (FiRange * dblForceMaxRangeError + fabs(dblFiExpected) * dblForceMaxValueError) * getLimitSpec();
			}

			sprintf(szBuf," FI %g", FiRange);
			int ret = ReportMsrmntResultOSI(
								getTestID(subtestnrFI),
								getCurrentTaskName(),
								U_A,
								dblFiExpected - dblAccuracy,
								dblRefValue/getResistorValue(slot(),iUsedBankResistor),
								dblFiExpected + dblAccuracy,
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

			//====================================
			// b.  compare (dblMeasureValue*dblResistorBankValues[iUsedBankResistor]) with dblRefValue -> is MV within accuracy?
			//====================================

			if(!NoVoltageCheck)
			{
				//SPR 133768 we can't change the limits depending on measured
				//values - this fouls up Cpk data.

				//Ideal expected MI value
				dblMiExpected = dblForceValue[iBoard];

				//Our target based on measured VF and resistor values
				double dblMiTarget =  dblRefValue/getResistorValue(slot(),iUsedBankResistor);

				//Calculate MI error due to shifts in VF and resistor values
				double dblMiDelta = dblMiTarget - dblMiExpected;

				//Adjust MI by error due to VF and resistor errors
				dblMeasureValue -= dblMiDelta;

				if((FiRange == VIS_IRANGE_8mA) && (IR3_SPEC_CHANGE_VALUE < fabs(dblFiExpected)))
				{
					dblAccuracy = ((FiRange*dblMeasureMaxRangeError*2.0) + (fabs(dblMiExpected)*dblMeasureMaxValueError)) * getLimitSpec();
				}
				else
				{
					dblAccuracy = ((FiRange*dblMeasureMaxRangeError) + (fabs(dblMiExpected)*dblMeasureMaxValueError)) * getLimitSpec();
				}

				if (fabs(dblMiExpected-dblMeasureValue) > dblAccuracy)
				{
					setFail();
					bPassFail = keTR_FAILED;
				}

				sprintf(szBuf," MI %g",FiRange);
				int ret = ReportMsrmntResultOSI(
									getTestID(subtestnrMI),
									getCurrentTaskName(),
									U_A,//dblMiExpected,
									dblMiExpected - dblAccuracy,
									dblMeasureValue,
									dblMiExpected + dblAccuracy,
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
			}
		} //next board
	} // next point.
	// set right connection into jupiter
	WRITE(REG_FORCE_SENSE_CONN, 0x8002); // disconnect EF_FB and dgs.
	WRITE(REG_FEEDBACK_CONTROL,0x200);   // reset monitor feedback to ext sense.
	WRITE(REG_MEAS_UNIT,0xA4);           // reset monitor feedback and reset capA and CapB connections.

	// disconnect load to calbus
	inst()->disconnectCalLoad(sig(),(calLoadOptions)(Resistor_Connection[iUsedBankResistor]));      // only connect when current is checked.

	return bPassFail;
}

