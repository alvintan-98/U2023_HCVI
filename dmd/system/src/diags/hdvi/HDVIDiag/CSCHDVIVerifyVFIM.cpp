//Linux Style EOL
//////////////////////////////////////////////////////////////////////////////
//
// File: taskXXX.cpp
//
// Copy this file with another name (by replacing XXX with short task name)
// to add a new task to task (.so) library.
// Replace also all "XXX" below in this file.
// Do the same tith taskXXX.h.
// Change sample implenetation of RegisterTask() and RunTask() functions
// according to new task needs.
// Add this file to appropriate task library makefile.
// Do not forget to add AddTask(new taskYouTask); call to OnLoadLibrary()
// function in initYourLibrary.cpp file.
//
//////////////////////////////////////////////////////////////////////////////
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
#include "CSCHDVIVerifyVFIM.h"
#include <cmath>
#include "CSCHDVICalDataset.h"
#include "testerbus/manager/TesterBusIf.h"
#include "PhxUtils.h"

using namespace LTXC;

#define	WRITE(x,y)	for(int iiBoard=0;iiBoard<boardCount();iiBoard++) {setBoardActive(iiBoard);inst()->writeReg(slot(),x,y);}; setBoardActive(0)
#define	READ(x,y)	inst()->readReg(slot(),x,y)

//version stuff
#define __CSCHDVIVERSION "$Rev: 884 $"

extern DiagRegistry localRegistry[];

CSCHDVIVerifyVFIM::CSCHDVIVerifyVFIM()
{
	m_isQuickCheckEnabled = false;
	CSCHDVITaskBase::enableBoardsParallel();
}

std::string CSCHDVIVerifyVFIM::getBuildDate()
{
	return __DATE__;
}

std::string CSCHDVIVerifyVFIM::getBuildTime()
{
	return __TIME__;
}

csc::UINT32 CSCHDVIVerifyVFIM::getVersion()
{
	std::string strrev = __CSCHDVIVERSION;
	strrev = strrev.substr(5);
	return atol(strrev.c_str());
}

std::string CSCHDVIVerifyVFIM_QuickCheck::getBuildDate()
{
	return __DATE__;
}

std::string CSCHDVIVerifyVFIM_QuickCheck::getBuildTime()
{
	return __TIME__;
}

csc::UINT32 CSCHDVIVerifyVFIM_QuickCheck::getVersion()
{
	std::string strrev = __CSCHDVIVERSION;
	strrev = strrev.substr(5);
	return atol(strrev.c_str());
}

using namespace std;
using namespace CSC::DMD;
using namespace CSCHDVI;
using namespace CSCHDVI::REGDEF;

void CSCHDVIVerifyVFIM::UpdateCharParams()
{
	std::string base;
	if(m_isQuickCheckEnabled)
	{
	    base = "HDVI/QUICKCHECK";
	}
	else
	{
	    base = "HDVI/VERIFICATION";
	}

	if(! DiagSupportLib::GetCharParameter((base + ("/FV/VR0")).c_str(), m_arrLimitTable[0][0]))
	{
		m_arrLimitTable[0][0] = 0.0036;
	}
	if(! DiagSupportLib::GetCharParameter((base + ("/FV/VR1")).c_str(), m_arrLimitTable[1][0]))
	{
		m_arrLimitTable[1][0] = 0.0072;
	}
	if(! DiagSupportLib::GetCharParameter((base + ("/FV/VR2")).c_str(), m_arrLimitTable[2][0]))
	{
		m_arrLimitTable[2][0] = 0.015;
	}

	m_arrLimitTable[3][0] = 0;
	m_arrLimitTable[4][0] = 0;
	m_arrLimitTable[5][0] = 0;

	if(! DiagSupportLib::GetCharParameter((base + ("/MI/IR0")).c_str(), m_arrLimitTable[0][1]))
	{
		m_arrLimitTable[0][1] = 0.0025;
	}
	if(! DiagSupportLib::GetCharParameter((base + ("/MI/IR1")).c_str(), m_arrLimitTable[1][1]))
	{
		m_arrLimitTable[1][1] = 0.0025;
	}
	if(! DiagSupportLib::GetCharParameter((base + ("/MI/IR2")).c_str(), m_arrLimitTable[2][1]))
	{
		m_arrLimitTable[2][1] = 0.0025;
	}
	if(! DiagSupportLib::GetCharParameter((base + ("/MI/IR3")).c_str(), m_arrLimitTable[3][1]))
	{
		m_arrLimitTable[3][1] = 0.0025;
	}
	if(! DiagSupportLib::GetCharParameter((base + ("/MI/IR4")).c_str(), m_arrLimitTable[4][1]))
	{
		m_arrLimitTable[4][1] = 0.0025;
	}
	if(! DiagSupportLib::GetCharParameter((base + ("/MI/IR5")).c_str(), m_arrLimitTable[5][1]))
	{
		m_arrLimitTable[5][1] = 0.0050;
	}
}

void CSCHDVIVerifyVFIM::registerTask()
{
}

bool CSCHDVIVerifyVFIM::test()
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
		testName = "VFIM Verification";
	}
	else
	{
		testName = "VFIM Factory Verification";
	}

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

	// init calibration meter (no meter in this test)
	m_meter = NULL;

	// reset whole hdvi board
	selectAllChannels();	// select all channels (unless selected or not)
	// reset channel
	inst()->reset(sig(),RESET_SETTINGS);
	inst()->reset(sig(),RESET_CONNECTIONS);
	WRITE(CSCHDVI_VIS_MonitorFeedback,0xC78);
	waitForHdviReady();

	if(m_isQuickCheckEnabled)
	{
		bPassFail = ReadResistorValues();	// read from board flash memory
	}

	// check if resistor values are valid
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


	//Connect Calbus to the Jupiters and disconnect them after all channels are done.
	inst()->connectCalLoad(sig(),(calLoadOptions)(CALLOAD_AD_Hi|CALLOAD_VIHiS|CALLOAD_VIHiF));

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

		for ( iIRangeCounter = 1 ; iIRangeCounter <= iranges.size() ; iIRangeCounter++)
		{
			if(iranges.at(iIRangeCounter-1) != 0.0 ) // skip
			{
				inst()->getAvailableVRanges(sig(),vranges);

				if(vranges.size() > 3)
				{
					// VRanges added?
					m_dlog->DLogFailMessage(slot(), 0, 0, getCurrentTaskName(), "To many VRanges! VRanges Added?");
					setAbort();
					return 0;
				}

				if(iranges.at(iIRangeCounter-1) == 0.008)
				{
					// we only check all FV ranges when IR3 is used (8mA range)
					for ( iVRangeCounter = 0 ; iVRangeCounter < vranges.size(); iVRangeCounter++)
					{
						//bPassFail = VerifyVFMI(iCurrentChannel,vranges.at(iVRangeCounter),0,iranges.at(iIRangeCounter),0,true);
						// check while Mi is master (whole range of MI is checked)
						bPassFail = VerifyVFMI(iCurrentChannel,
									vranges[iVRangeCounter],
									0,
									iranges[iIRangeCounter-1],
									0,
									false,
												m_arrLimitTable[iVRangeCounter][0],
												m_arrLimitTable[iIRangeCounter-1][1]);

						// check if user aborts checker.
						bool reset_pushed = DiagSupportLib::DiagUserReset();
						if (reset_pushed)
						{
							setAbort();
							//setFail();
							string str = static_cast<string>(DiagSupportLib::GetExternalName());
							str += " Interrupted by User";
							m_dlog->DLogTestMessage(1,  str.c_str());

							return bPassFail;  //return UDS::RESET;
						}
					}
				}
				else
				{
					iVRangeCounter=1; // use VR1
					bPassFail = VerifyVFMI(iCurrentChannel,
								vranges[iVRangeCounter],
								0,
								iranges[iIRangeCounter-1],
								0,
								false,
											m_arrLimitTable[iVRangeCounter][0],
											m_arrLimitTable[iIRangeCounter-1][1]);
				}
			}
		}
	}
	inst()->disconnectCalLoad(sig(),(calLoadOptions)(CALLOAD_AD_Hi|CALLOAD_VIHiS|CALLOAD_VIHiF));      // only connect when current is checked.

	return bPassFail;
}

/**
  *	Measures the offset error of IR0
  *     Also measures and prints out the forced voltage
  *
  *	\param	void
  *
  *	\return	double MI @ null
  */
vector<double> CSCHDVIVerifyVFIM::NullMiIr0(int iChannel)
{
	double MiRange = 15.625e-6;
	double FvRange = 3.6;
	double dblForceValue = 0.0;
	vector<double> dblMeasureValueVect;
	int iAvgCount = 16384; // -> 2^14 = 16384 measurements
	csc::UINT32 samplecount;
	std::vector<double> results;

	setChannel(iChannel);
	// select 1st available channel   // reset this channel

	// set channel to vis mode
	inst()->setGroupMode(sig(),HDVI_VIS);
	// set to VFVM mode,
	inst()->setForceMode(sig(),VFIM);

	// set Measure Current range.
	inst()->setILimitHi(sig(),MiRange,MiRange);
	inst()->setILimitLo(sig(),-MiRange,MiRange);

	// set the average count
	inst()->setSampleAverageCount(sig(), iAvgCount);

	inst()->setAccuracyMode(sig(),HDVI_ACCURACY_LOW); // set fv accuracy to low

	waitForHdviReady();
	WRITE(CSCHDVI_VIS_MonitorFeedback,0xE05);     // set semon to MI and set monref to 1 (=meas to ground)  (local sense)
	WRITE(CSCHDVI_VIS_SlewRateOptions,0x07E0);           // set slew rate to 'fastest'
	WRITE(CSCHDVI_VIS_MeasurementUnit,0xF8);             // connect C-min, CapA and Capb
	WRITE(CSCHDVI_VIS_ForceSence,0xC000);  // close DGS to GND
	waitForHdviReady();

	inst()->setVForce(sig(),FvRange,dblForceValue);
	PhxUtils::DmdBus_waitMilliSecDly(slot(), 50);

	// do MI measurement.
	inst()->startMeasure(sig()); // read current into capture buffer
	waitForHdviReady();

	inst()->getCapturedSampleCount(sig(), samplecount);
	if (Core::TesterBusIf().isSimMode())
		samplecount = 1;
	if(1 != samplecount)
	{
		m_dlog->DLogFailMessage(slot(), 0, 0, getCurrentTaskName(), "Incorrect number of samples measured, aborting!");
	}
	dblMeasureValueVect.clear();
	inst()->acquire(sig());
	for(int iBoard=0;iBoard<boardCount();iBoard++)
	{
		inst()->getCapturedDataBySite(sig(), iBoard, results);
		if (Core::TesterBusIf().isSimMode())
			results.push_back(0.0);

		if(1 != results.size()) // double check
		{
			m_dlog->DLogFailMessage(slot(), 0, 0, getCurrentTaskName(), "Incorrect number of samples returned, aborting!");
		}
		dblMeasureValueVect.push_back(results[0]);
	}

	// restore jupiter settings
	WRITE(CSCHDVI_VIS_MeasurementUnit,0x2000);

	WRITE(CSCHDVI_VIS_MonitorFeedback,0x7C); // disable monitor

	return dblMeasureValueVect;
}

/**
  *	Verifies a FvRange-MiRange combination with the Agilent.
  *
  *
  *	\param	voidMiRange
  *
  *	\return	bool pass/fail flag
  */
bool CSCHDVIVerifyVFIM::VerifyVFMI(	int iChannel,
									double FvRange,
									int FvTestNumber,
									double MiRange,
									int MiTestNumber,
									bool ForceIsMaster,
									double dblFVLimit,
									double dblMILimit)
{
	bool bPassFail = keTR_PASSED;
	int iMeasPoint,iMaxPoints, iResistorBankSize, iUsedBankResistor;
	double dblForceStep,dblForceValue,dblMeasureValue,dblRefValue;
	vector<double> dblMeasureValueVect;
	double dblAccuracy, dblAccuracyMIIR, dblFvExpected, dblMiExpected;
	int iAvgCount = 1024; // -> 2^10 = 1024 measurements
	bool NoCurrentCheck = false, NoVoltageCheck = false;
	char szBuf[MaxLen];
	csc::UINT32 ulOldAdcConfiguration;
	vector<double> dblMIOffset;
	csc::UINT32 mul_factor=0;
	bool reset_pushed;
	csc::UINT32 samplecount;
	std::vector<double> results;

	// init checker.
	iResistorBankSize = 7; 	// don't use the short. Is difficult to use with measuring the voltage drop over it.
	if(m_isQuickCheckEnabled)
	{
		iMaxPoints = 4;
	}
	else
	{
		iMaxPoints = 10;
	}

	//For low current ranges, IRange 0 offset
	dblMIOffset.clear();
	if(MiRange <= 0.001)
	{
		dblMIOffset=NullMiIr0(iChannel);
		iAvgCount = 16384;     // -> 2^14 = 16384 measurements
	}
	else
	{
		for(int iBoard=0; iBoard < boardCount(); iBoard++)
		{
			dblMIOffset.push_back(0.0);
		}
		iAvgCount = 1024;    // -> 2^10 = 1024 measurements (avoid heating)
	}

	setChannel(iChannel);

	if(ForceIsMaster)
	{
		dblForceStep = (FvRange*2.0)/iMaxPoints;    // determine stepsize regarding forced value
		// we want to check the whole force range, so we look if we can find a fitting resistor regarding the MI current range
		iUsedBankResistor = iResistorBankSize;
		while(iUsedBankResistor>=0)
		{
			if( ((FvRange/getResistorValue(slot(),iUsedBankResistor)) < MiRange  ) && ((MiRange*MiRange*getResistorValue(slot(),iUsedBankResistor))<0.275))
			{
				break; // we found working combination.
			}
			else
			{
				iUsedBankResistor--;
			}
		}
		if(iUsedBankResistor<0)       // no resistor combination possible -> we only do a FV check without MI.
		{
		   NoCurrentCheck = true;
		}
	}
	else
	{
		// we want to check the whole current range, so we look if we can find a fitting resistor regarding the FV voltage range.
		iUsedBankResistor=0;
		while(iUsedBankResistor<iResistorBankSize)
		{
			if(((MiRange * getResistorValue(slot(),iUsedBankResistor)) < 1.8 /*FvRange*/) && ((MiRange*MiRange*getResistorValue(slot(),iUsedBankResistor))<0.275))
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
			NoVoltageCheck = true;	// this is a special situation because we cannot verify Current only.
		}
		else
		{
		   double tmpResVal = dblExpectedResistorValue[iUsedBankResistor] + dblExpectedSwitchResistance;
		   dblForceStep = ((MiRange * tmpResVal) * 2.0) / iMaxPoints;    // determine stepsize
		}
	}

	if(NoVoltageCheck == true)
	{
		// we must return, because this is a non-working combination!
		return bPassFail;
	}

	// set channel to vis mode
	inst()->setGroupMode(sig(),HDVI_VIS);
	// set to VFVM mode,
	inst()->setForceMode(sig(),VFIM);

	inst()->setAccuracyMode(sig(),HDVI_ACCURACY_LOW); // set accuracy to low
	// set Measure Current range.
	inst()->setILimitHi(sig(),MiRange,MiRange);
	inst()->setILimitLo(sig(),-MiRange,MiRange);

	// set the average count
	inst()->setSampleAverageCount(sig(), iAvgCount);

	inst()->setIClampSrc(sig(),0.256, MiRange);
	inst()->setIClampSink(sig(),0.256, MiRange);

	// forced reset of DAC Cal entrys AND load DAC cal table.
	WRITE(REG_TEST_COMMAND, 0x1000);    // @@ reset DAC cal table and enable MI temperature correction
	waitForHdviReady();                 // @@

	if(!NoCurrentCheck)
	{
		inst()->connectCalLoad(sig(),(calLoadOptions)(Resistor_Connection[iUsedBankResistor]));
	}

	// command below sets ADC to calbus -> only done when we want to use the checker without calibration meter.
	// and then only when we want to take a measurement.

	// connect output to calbus
	waitForHdviReady();
	// set right connection into jupiter
	WRITE(CSCHDVI_VIS_ForceSence, 0xC003); // con EF_FB and set dgs.
	WRITE(CSCHDVI_VIS_MonitorFeedback,0x380);   // set monitor feedback to ext sense.

	//You must disable the Kelvin beause of the 3 Ohm and 2 Ohm switched that are in the line
	//This causes an kelvin alarm in the 0.256A and 0.128mA range
	if (MiRange>0.1)
	{
		WRITE(0x801028,0x80);  //Disable Kelvin
	}

	WRITE(CSCHDVI_VIS_SlewRateOptions,0x07E0);    // set slew rate to 'fastest'
	if(MiRange<=0.001) // djs: changed due to some MI-IR2 fails into MI
	{
		WRITE(CSCHDVI_VIS_MeasurementUnit,0xF8);  // connect C-min, CapA and Capb
	}
	else
	{
		WRITE(CSCHDVI_VIS_MeasurementUnit,0xE0);  // connect C-min only, disconnect CapA and Capb
	}
	inst()->setVForce(sig(),FvRange,0.0);   //Force 0V to avoid heating the resistance
	waitForHdviReady();

	inst()->turnOn(sig());

	int extra_point = 0;
	if((!ForceIsMaster) && (MiRange == VIS_IRANGE_8mA))
	{
		extra_point = 2;
	}
	
	for(iMeasPoint=0;iMeasPoint<=(iMaxPoints+extra_point);iMeasPoint++)
	{
		//Clear already available samples
		inst()->getCapturedSampleCount(sig(), samplecount);
		if (Core::TesterBusIf().isSimMode())
			samplecount = 1;
		if (samplecount > 0)
		{
			inst()->acquire(sig());
		}

		if(iMeasPoint<=iMaxPoints)
		{
			if(ForceIsMaster)  //Never true currently
			{
				dblForceValue = (dblForceStep*iMeasPoint)-FvRange;
			}
			else
			{
				double tmpResVal = dblExpectedResistorValue[iUsedBankResistor] + dblExpectedSwitchResistance;
				dblForceValue = (dblForceStep*iMeasPoint)-(MiRange * tmpResVal);
			}
		}
		else
		{
			if(iMeasPoint == (1+iMaxPoints))
			{
				double tmpResVal = dblExpectedResistorValue[iUsedBankResistor] + dblExpectedSwitchResistance;
				dblForceValue = -1 * IR3_SPEC_CHANGE_VALUE * tmpResVal;
			}
			else if(iMeasPoint == (2+iMaxPoints))
			{
				double tmpResVal = dblExpectedResistorValue[iUsedBankResistor] + dblExpectedSwitchResistance;
				dblForceValue = IR3_SPEC_CHANGE_VALUE * tmpResVal;
			}
			else
			{
				continue;
			}
		}
		
		// force meter to the right value
		inst()->setVForce(sig(),FvRange,dblForceValue);

		// =============================
		// Measure Current
		// =============================
		if(!NoCurrentCheck)
		{
			PhxUtils::DmdBus_waitMilliSecDly(slot(), 5);
			inst()->startMeasure(sig()); // read current into capture buffer
			waitForHdviReady();

			inst()->getCapturedSampleCount(sig(), samplecount);
			if (Core::TesterBusIf().isSimMode())
				samplecount = 1;
			if(1 != samplecount)
			{
				m_dlog->DLogFailMessage(slot(), 0, 0, getCurrentTaskName(), "Incorrect number of samples measured, aborting!");
				return keTR_FAILED;
			}
			dblMeasureValueVect.clear();
			inst()->acquire(sig());
			for(int iBoard=0;iBoard<boardCount();iBoard++)
			{
				inst()->getCapturedDataBySite(sig(), iBoard, results);
				if (Core::TesterBusIf().isSimMode()) {
					double dblResistorIdealVal = dblExpectedResistorValue[iUsedBankResistor] + dblExpectedSwitchResistance;
					results.push_back(dblForceValue / dblResistorIdealVal);
				}

				if(1 != results.size()) // double check
				{
					m_dlog->DLogFailMessage(slot(), 0, 0, getCurrentTaskName(), "Incorrect number of samples returned, aborting!");
					return keTR_FAILED;
				}

				dblMeasureValueVect.push_back(results[0]);
			}
		}

		// read also with ADC on ext calbus
		// save old ADC setting.
		READ(CSCHDVI_VIS_Measurement_Config, ulOldAdcConfiguration);   // @@

		if((MiRange * getResistorValue(slot(),iUsedBankResistor))<1.8)
		{
			mul_factor = 3;      //Set multiply by 8
		}
		else
		{
			mul_factor = 2;      //Set multiply by 4
		}

		// set multiplier to 8/4 times (and put adc on calbus)
		WRITE(CSCHDVI_VIS_Measurement_Config, mul_factor | 0x4008); // @@
		waitForHdviReady();
		PhxUtils::DmdBus_waitMilliSecDly(slot(), 1);
		inst()->setForceMode(sig(),VFVM);       //Set to MV mode

		waitForHdviReady();
		inst()->startMeasure(sig()); // read current into capture buffer
		waitForHdviReady();
		WRITE(CSCHDVI_VIS_Measurement_Config, 0x5000);             // measure on Single ended
		waitForHdviReady();

		//decrease the current
		inst()->setVForce(sig(),FvRange,0.0);   //Decrease voltage to avoid heating resistors

		// and set the old configuration back for the ADC
		waitForHdviReady();

		// a.  compare dblForceValue with dblRefValue -> is FV within accuracy?
		dblFvExpected = dblForceValue;

		dblAccuracy = dblFVLimit * getLimitSpec();

		//Factor in switch resistance into ideal resistor value
		double dblResistorIdealVal = dblExpectedResistorValue[iUsedBankResistor] + dblExpectedSwitchResistance;

		//Ideal expected MI value
		dblMiExpected = dblFvExpected / dblResistorIdealVal;

		//Ideal limits
		if((MiRange == VIS_IRANGE_8mA) && (IR3_SPEC_CHANGE_VALUE < fabs(dblMiExpected)))
		{
			dblAccuracyMIIR = ((MiRange * dblMILimit * 2.0) + (fabs(dblMiExpected) * dblMILimit)) * getLimitSpec();				
		}
		else
		{
			dblAccuracyMIIR = ((MiRange * dblMILimit) + (fabs(dblMiExpected) * dblMILimit)) * getLimitSpec();
		}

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

		if(MiRange == VIS_IRANGE_15uA)
		{
			subtestnr = subtestnr;
		}
		else if(MiRange == VIS_IRANGE_125uA)
		{
			subtestnr+= 1 * 1000;
		}
		else if(MiRange == VIS_IRANGE_1mA)
		{
			subtestnr+= 2 * 1000;
		}
		else if(MiRange == VIS_IRANGE_8mA)
		{
			subtestnr+= 3 * 1000;
		}
		else if(MiRange == VIS_IRANGE_128mA)
		{
			subtestnr+= 4 * 1000;
		}
		else
		{
			subtestnr+= 5 * 1000;
		}
		
		inst()->getCapturedSampleCount(sig(), samplecount);
		if (Core::TesterBusIf().isSimMode())
			samplecount = 1;
		if(1 != samplecount)
		{
			m_dlog->DLogFailMessage(slot(), 0, 0, getCurrentTaskName(), "Incorrect number of samples measured, aborting!");
			return keTR_FAILED;
		}

		inst()->acquire(sig());

		// this restore should be done after acquire otherwise the range can not be retrieved
		WRITE(CSCHDVI_VIS_Measurement_Config, ulOldAdcConfiguration | 0x4008); // @@ restore multiplier and adc connection
		waitForHdviReady();

		for(int iBoard=0;iBoard<boardCount();iBoard++)
		{
			setBoardActive(iBoard);

			inst()->getCapturedDataBySite(sig(), iBoard, results);
			if (Core::TesterBusIf().isSimMode())
				results.push_back(dblFvExpected);

			if(1 != results.size()) // double check
			{
				m_dlog->DLogFailMessage(slot(), 0, 0, getCurrentTaskName(), "Incorrect number of samples returned, aborting!");
				return keTR_FAILED;
			}

			dblRefValue = results[0];
			dblMeasureValue = dblMeasureValueVect[iBoard];
			// use value measured with ADC for this checker, only for IR0 and IR1

			sprintf(szBuf," FV-HS VR %g (MI IR %g)",FvRange,MiRange);
			int ret = ReportMsrmntResultOSI(
								getTestID(subtestnr),
								getCurrentTaskName(),
								U_V,//dblFvExpected,
								dblFvExpected - dblAccuracy,
								dblRefValue,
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

				return keTR_FAILED;
			}
			
			// b.  compare (dblMeasureValue*dblResistorBankValues[iUsedBankResistor]) with dblRefValue -> is MI within accuracy?
			if(!NoCurrentCheck)
			{
				//Our target based on measured VF and resistor values
				double dblMiTarget =  dblRefValue / getResistorValue(slot(),iUsedBankResistor);

				//Calculate MI error due to shifts in VF and resistor values
				double dblMiDelta = dblMiTarget - dblMiExpected;

				//Adjust MI by error due to VF and resistor errors
				if (!Core::TesterBusIf().isSimMode()) {
					dblMeasureValue -= dblMiDelta;

					//For low current ranges adjust MI for null offset
					if(MiRange <= 0.001)
					{
						dblMeasureValue -= dblMIOffset[iBoard];
					}
				}

				sprintf(szBuf," MI IR %g (FV VR %g)",MiRange,FvRange);

				int ret = ReportMsrmntResultOSI(
									getTestID(subtestnr + TN_SUBTESTNR_OFFSET),
									getCurrentTaskName(),
									U_A,//dblMiExpected,
									dblMiExpected - dblAccuracyMIIR,
									dblMeasureValue,
									dblMiExpected + dblAccuracyMIIR,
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
			}
		} // next board
		setBoardActive(0);
		inst()->setForceMode(sig(),VFIM);       //Set to back MI mode
		// next point.
	}
	//decrease the current
	inst()->setVForce(sig(),FvRange,0.0);
	PhxUtils::DmdBus_waitMilliSecDly(slot(), 5);
	// gate off
	inst()->turnOff(sig());

	if(!NoCurrentCheck)
	{
		inst()->disconnectCalLoad(sig(),(calLoadOptions)(Resistor_Connection[iUsedBankResistor]));      // only connect when current is checked.
	}

	// disconnect output from calbus
	waitForHdviReady();
	// set right connection into jupiter
	WRITE(REG_FORCE_SENSE_CONN, 0x8002); // disconnect EF_FB and dgs.
	WRITE(CSCHDVI_VIS_MonitorFeedback,0x200);   // reset monitor feedback to ext sense.

	return bPassFail;
}
