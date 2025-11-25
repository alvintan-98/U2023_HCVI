//Linux Style EOL
//////////////////////////////////////////////////////////////////////////////
//
// File: Gang_Check_Diagnostics.cpp
//
//////////////////////////////////////////////////////////////////////////////

#ifdef WIN32
#include <windows.h>
#define  strcasecmp  stricmp
#else
#include <unistd.h>
#endif

#include <string>
#include "CSCHDVIGang_check.h"
#include "PhxUtils.h"

#define	WRITE(x,y)	for(int iiBoard=0;iiBoard<boardCount();iiBoard++) {setBoardActive(iiBoard);inst()->writeReg(slot(),x,y);}; setBoardActive(0)
#define	READ(x,y)	inst()->readReg(slot(),x,y)

//version stuff
#define __CSCHDVIVERSION "$Rev: 877 $"

extern DiagRegistry localRegistry[];

Gang_Check_Diagnostics::Gang_Check_Diagnostics()
{
	CSCHDVITaskBase::enableBoardsParallel();
}

std::string Gang_Check_Diagnostics::getBuildDate()
{
	return __DATE__;
}

std::string Gang_Check_Diagnostics::getBuildTime()
{
	return __TIME__;
}

csc::UINT32 Gang_Check_Diagnostics::getVersion()
{
	std::string strrev = __CSCHDVIVERSION;
	strrev = strrev.substr(5);
	return atol(strrev.c_str());
}

using namespace std;
using namespace CSC::DMD;
using namespace CSCHDVI;
using namespace CSCHDVI::REGDEF;

int Gang2Sigs = 72;
const int Gang2Sigs_size = 36;
int Gang4Sigs = 108;
const int Gang4Sigs_size = 18;
int Gang8Sigs = 126;
const int Gang8Sigs_size = 9;

void Gang_Check_Diagnostics::UpdateCharParams()
{
}

void Gang_Check_Diagnostics::registerTask()
{
}

bool Gang_Check_Diagnostics::test()
{
	bool Passed;
	bool bGetFailed = false;

	Passed = true;

	const char *testName = "Gang Check Diagnostics";
	m_dlog->useRegistry(localRegistry);
	setCurrentTaskName(testName);
	m_dlog->DLogTestTitle(testName);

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

	// reload the resourcemap with all the gang 2 signals
	loadResourceMap(2);

	// Test gang2 signals
	for(int SigNo = Gang2Sigs; SigNo < Gang2Sigs + Gang2Sigs_size; ++SigNo)
	{
		if (testGanging(SigNo,2) == false)
		{
			Passed = false;
		}
		if (result() == keTR_ABORTED)
		{
			return Passed;
		}
	}

	// reload the resourcemap with all the gang 4 signals
	loadResourceMap(4);

	// Test gang4 signals
	for(int SigNo = Gang4Sigs; SigNo < Gang4Sigs + Gang4Sigs_size; ++SigNo)
	{
		if (testGanging(SigNo,4) == false)
		{
			Passed = false;
		}
		if (result() == keTR_ABORTED)
		{
			return Passed;
		}
	}

	// reload the resourcemap with all the gang 8 signals
	loadResourceMap(8);

	// Test gang8 signals
	for(int SigNo = Gang8Sigs; SigNo < Gang8Sigs + Gang8Sigs_size; ++SigNo)
	{
		if (testGanging(SigNo,8) == false)
		{
			Passed = false;
		}
		if (result() == keTR_ABORTED)
		{
			return Passed;
		}
	}
	setResult(Passed);

	return Passed;
}

bool Gang_Check_Diagnostics::testGanging(int SigNo,int GangCnt)
{
	bool Passed = true;
	char szbuffer[100];
	int ret;
	csc::UINT32 IClampLo,IClampHi;
	double result;
	double Force_Value;
	double Force_Current_Offset;
	int Force_Current_Offset_Idx;
	double Accuracy;
	//double Load_Value;
	double Load_Value_Ideal;
	double Max_Limit,Min_Limit,Expected_Value;
	int iAvgCount;
	std::vector<double> results;
	int rangeCorrection;
	csc::UINT32 samplecount;

	vector<double> dblMIOffsetVect;
	double measv;

	vector<double> iranges;
	unsigned int iIRangeCounter; //,iVRangeCounter;

	//Select Channel
	setChannel(SigNo);
	inst()->select(sig());
	bool reset_pushed;

	//******************************************************************************
	//VFIM
	//******************************************************************************
	inst()->getAvailableIRanges(sig(),iranges);

	if(iranges.size() > 6)
	{
		// IRanges added?
		m_dlog->DLogFailMessage(slot(), 0, 0, getCurrentTaskName(), "To many IRanges! IRanges Added?");
		setAbort();
		return 0;
	}

	for ( iIRangeCounter = 0 ; iIRangeCounter < iranges.size() ; iIRangeCounter++)
	{
		dblMIOffsetVect.clear();
		if(iIRangeCounter < 3)
		{
			dblMIOffsetVect = NullMiIr0(SigNo);
		}
		else
		{
			for(int iBoard=0; iBoard < boardCount(); iBoard++)
			{
				dblMIOffsetVect.push_back(0.0);
			}
		}

		inst()->connectCalLoad(sig(), (calLoadOptions)(Resistor_Connection[iIRangeCounter] | CALLOAD_VIHiS | CALLOAD_VIHiF));
		//Load_Value = getResistorValue(slot(),iIRangeCounter);
		Load_Value_Ideal = dblExpectedResistorValue[iIRangeCounter];
		switch(iIRangeCounter)
		{
			case 0:
				//CALLOAD_62k_Ohm
				Accuracy = 0.005 * 2;
				rangeCorrection = 1;
				break;
			case 1:
				//CALLOAD_7k5_Ohm
				Accuracy = 0.0025 * 2;
				rangeCorrection = 1;
				break;
			case 2:
				//CALLOAD_1k_Ohm
				Accuracy = 0.0025 * 2;
				rangeCorrection = 1;
				break;
			case 3:
				//CALLOAD_120_Ohm
				Accuracy = 0.0025 * GangCnt;
				rangeCorrection = GangCnt;
				break;
			case 4:
				//CALLOAD_6E8_Ohm
				Accuracy = 0.0025 * GangCnt;
				rangeCorrection = GangCnt;
				break;
			case 5:
				// CALLOAD_4_Ohm
				Accuracy = 0.005 * GangCnt;
				rangeCorrection = GangCnt * 2; // Compensate for internal range .512 instead of .256
				break;
			default:
				continue;
				break;
		}

		Force_Value = 0.5;
		inst()->setForceMode(sig(),VFIM);

		inst()->setAccuracyMode(sig(),HDVI_ACCURACY_LOW); // set accuracy to low

		setBoardActive(0); // assume that the board have same status, so read the first is enough
		READ(0x801060, IClampLo);
		READ(0x801064, IClampHi);
		WRITE(0x801060, 0x0000);
		WRITE(0x801064, 0x0000);

		inst()->setVForce(sig(),1.8,0.0);

		if(iranges[iIRangeCounter]<=0.001)
		{
			signed int masterchan = 0;
			if(channel() < 108)       { masterchan = (channel() - 72 ) * GangCnt; }
			else if(channel() < 126)  { masterchan = (channel() - 108) * GangCnt; }
			else if(channel() < 135)  { masterchan = (channel() - 126) * GangCnt; }

			// select only the master
			inst()->selectChannel(slot(), masterchan);
			WRITE(0x801018, 0xC003); 	//Connect C-Bit and Cal-Bus
			WRITE(0x801010, 0x380);	//Connect Feedback on Calbus
			// restore the slection
			inst()->select(sig());
		}
		else
		{
			WRITE(0x801018, 0xC003); 	//Connect C-Bit and Cal-Bus
			WRITE(0x801010, 0x380);	//Connect Feedback on Calbus
		}

		WRITE(CSCHDVI_VIS_SlewRateOptions,0x07E0);    // set slew rate to 'fastest'
		if(iranges[iIRangeCounter]<=0.001) // djs: changed due to some MI-IR2 fails into MI
		{
			WRITE(CSCHDVI_VIS_MeasurementUnit, 0xF8);  // connect C-min, CapA and Capb
		}
		else
		{
			WRITE(CSCHDVI_VIS_MeasurementUnit, 0xE0);  // connect C-min only, disconnect CapA and Capb
		}

		PhxUtils::DmdBus_waitMilliSecDly(slot(), 1);

		inst()->turnOn(sig());
		PhxUtils::DmdBus_waitMilliSecDly(slot(), 0.2);
		WRITE(0x801060, IClampLo);
		WRITE(0x801064, IClampHi);

		inst()->setILimitLo(sig(), 0.0, iranges[iIRangeCounter]);

		PhxUtils::DmdBus_waitMilliSecDly(slot(), 0.2);

		for(int measpnt = 0; measpnt < 5; ++measpnt)
		{
			Force_Value = -0.5 + (measpnt * 0.25);
			inst()->setVForce(sig(),1.8,Force_Value);
			PhxUtils::DmdBus_waitMilliSecDly(slot(), 1);

			if(iIRangeCounter > 2)
			{
				iAvgCount = 1024; // -> 2^10 = 1024 measurements
			}
			else
			{
				iAvgCount = 16384;     // -> 2^14 = 16384 measurements
			}

			// set the average count
			inst()->setSampleAverageCount(sig(), iAvgCount);

			inst()->startMeasure(sig());

			// set the average count
			iAvgCount = 32; // -> 2^5 = 32 measurements
			inst()->setSampleAverageCount(sig(), iAvgCount);

			// set multiplier to 8/4 times (and put adc on calbus)
			WRITE(CSCHDVI_VIS_Measurement_Config, 3 | 0x4008);
			waitForHdviReady();
			WRITE(CSCHDVI_VIS_MonitorFeedback, 0x04); //Set to MV mode

			waitForHdviReady();
			inst()->startMeasure(sig()); // read current into capture buffer
			waitForHdviReady();
			WRITE(CSCHDVI_VIS_Measurement_Config, 0x5000);             // measure on Single ended
			waitForHdviReady();

			WRITE(CSCHDVI_VIS_MonitorFeedback, 0x05); //Set to MI mode

			//SPR 133768 we can't change the limits depending on a measured
			//current value - this fouls up Cpk data.
			//	Expected_Value = measv/Load_Value  + dblMIOffsetVect;

			//Ideal expected MI value
			double dblMiExpected = Force_Value / Load_Value_Ideal;

			Max_Limit = (dblMiExpected) + (fabs(dblMiExpected)*Accuracy) + (iranges[iIRangeCounter]*Accuracy);
			Min_Limit = (dblMiExpected) - (fabs(dblMiExpected)*Accuracy) - (iranges[iIRangeCounter]*Accuracy);

			inst()->getCapturedSampleCount(sig(), samplecount);
			if(2 != samplecount)
			{
				m_dlog->DLogFailMessage(slot(), 0, 0, getCurrentTaskName(), "Incorrect number of samples measured, aborting!");
				return keTR_FAILED;
			}
			inst()->acquire(sig());
			for(int iBoard=0;iBoard<boardCount();iBoard++)
			{
				setBoardActive(iBoard);
				inst()->getCapturedDataBySite(sig(), iBoard, results);

				result = results[0];
				measv = results[1]/ (iranges[iIRangeCounter] * rangeCorrection); // acquire in MI instead of MV and correct this by factor

				//Our target based on measured VF and ideal resistor values
				Expected_Value =  measv / Load_Value_Ideal;

				//Our target based on measured VF and resistor values
				double dblMiTarget =  measv / getResistorValue(slot(),iIRangeCounter);

				//Calculate MI error due to shifts in VF and resistor values
				double dblMiDelta = dblMiTarget - Expected_Value;

				//Adjust MI by error due to VF and resistor errors
				result -= dblMiDelta;

				//For low current ranges adjust MI for null offset
				if(iIRangeCounter < 3)
				{
					result -= dblMIOffsetVect[iBoard];
				}

				if(iranges[iIRangeCounter] < VIS_IRANGE_1mA)
				{
					sprintf(szbuffer, " VFIM GANG Check IR:%duA", (signed int)(iranges[iIRangeCounter]*1e6));
				}
				else
				{
					sprintf(szbuffer, " VFIM GANG Check IR:%dmA", (signed int)(iranges[iIRangeCounter]*1e3));
				}

				ret = ReportMsrmntResultOSI(
							TN_SUBTESTNR_OFFSET + (iIRangeCounter * TN_RANGE_OFFSET) + (GangCnt * 1000) + (measpnt * 100),
							getCurrentTaskName(),
							U_A,
							Min_Limit,
							result,
							Max_Limit,
							szbuffer);

				if (ret == keTR_FAILED)    //if ((result >= Max_Limit)  || (result <= Min_Limit))
				{
					Passed = false;
				}

				if (ret == keCMD_STOP)
				{
					CTaskBase::Trace("Aborting\n", keDCTRACE_TERSE);
					setAbort();
					return Passed;
				}
			}
			setBoardActive(0);
		}
		// reset calbus
		inst()->disconnectCalLoad(sig(), (calLoadOptions)0xFFFF);
	}

	inst()->setVForce(sig(),7,0.0);
	inst()->turnOff(sig());

	//******************************************************************************
	//IFVM
	//******************************************************************************
	//Connect the external-Sense to GND thru a 4 Ohm Load
	inst()->connectCalLoad(sig(), (calLoadOptions)(CALLOAD_4_Ohm | CALLOAD_VIHiS | CALLOAD_VIHiF));

	Accuracy = 0.05;

	inst()->setILimitLo(sig(), 0.0, VIS_IRANGE_256mA);

	Force_Value = 0.050;
	inst()->setForceMode(sig(),IFVM);
	inst()->setIForce(sig(),0.256,Force_Value);
	inst()->turnOn(sig());

	WRITE(0x801004, 0x7);      //Use External Sense to Measure

	PhxUtils::DmdBus_waitMilliSecDly(slot(), 1);

	inst()->startMeasure(sig());

	//This is a special offset used for the FI mode inaccuracy during ganging
	Force_Current_Offset = 0.0;
	if( ((SigNo)>=108) & ((SigNo)<126))
	{
		Force_Current_Offset = 0.00512;
	}
	if(SigNo>=126)
	{
		Force_Current_Offset = 0.01024;
	}

	Force_Current_Offset_Idx = int(Force_Current_Offset *1000);
	Force_Current_Offset_Idx = Force_Current_Offset_Idx ? Force_Current_Offset_Idx-1 : 0;

	//SPR 140933 we can't change the limits depending on a measured
	//resistor value - this fouls up Cpk data.  Therefor we need to
	//subtract any difference from the ideal from the measured value

	//Our target based on measured VF and ideal resistor value
	Expected_Value =  Force_Value * Load_Value_Ideal;

	Max_Limit = Expected_Value + ((fabs(Expected_Value)*Accuracy)+Force_Current_Offset);
	Min_Limit = Expected_Value - ((fabs(Expected_Value)*Accuracy)+Force_Current_Offset);

	sprintf(szbuffer, " IFVM GANG Check");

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

		//External meter measurement so only one from capture
		result = results[0];

		//Our target based on measured VF and measured resistor value
		double dblMvTarget =  Force_Value * getResistorValue(slot(),5);

		//Calculate MI error due to shifts in VF and resistor values
		double dblMvDelta = dblMvTarget - Expected_Value;

		//Adjust MV by error due to IF and resistor errors
		result -= dblMvDelta;

		//NOTE: We need to increment the test ID by a multiple of GangCnt because the
		//test limits change depending on this value
		ret = ReportMsrmntResultOSI(
				getTestID((2 * TN_SUBTESTNR_OFFSET) + (GangCnt * 1000) + (Force_Current_Offset_Idx * 100)),
				getCurrentTaskName(),
				U_V,//Expected_Value,
				Min_Limit,
				result,
				Max_Limit,
				szbuffer);

		if (ret == keTR_FAILED)
		{
			Passed = false;
		}

		reset_pushed = DiagSupportLib::DiagUserReset();
		if (reset_pushed)
		{
			setAbort();
			string str = static_cast<string>(DiagSupportLib::GetExternalName());
			str += " Interrupted by User";
			m_dlog->DLogTestMessage(1,  str.c_str());

			return Passed; //return UDS::RESET;
		}
	}
	setBoardActive(0);
	
	inst()->setForceMode(sig(),VFIM);
	inst()->turnOff(sig());

	//******************************************************************************
	//IFIM
	//******************************************************************************
	Force_Value = 0.100;
	inst()->setForceMode(sig(),IFIM);
	inst()->setIForce(sig(),0.256,Force_Value);

	inst()->turnOn(sig());

	PhxUtils::DmdBus_waitMilliSecDly(slot(), 1);

	inst()->startMeasure(sig());

	//This is a special offset used for the FI mode inaccuracy during ganging
	Force_Current_Offset = 0.0;
	if( ((SigNo)>=108) & ((SigNo)<126))
	{
		Force_Current_Offset = 0.00512;
	}
	if(SigNo>=126)
	{
		Force_Current_Offset = 0.01024;
	}

	Expected_Value = Force_Value;
	Max_Limit = Force_Value + (fabs(Force_Value*Accuracy)+Force_Current_Offset);
	Min_Limit = Force_Value - (fabs(Force_Value*Accuracy)+Force_Current_Offset);

	Force_Current_Offset_Idx = int(Force_Current_Offset *1000);
	Force_Current_Offset_Idx = Force_Current_Offset_Idx ? Force_Current_Offset_Idx-1 : 0;

	sprintf(szbuffer, " IFIM GANG Check");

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
		result = results[0];

		//NOTE: We need to increment the test ID by a multiple of GangCnt because the
		//test limits change depending on this value
		ret = ReportMsrmntResultOSI(
				getTestID((3 * TN_SUBTESTNR_OFFSET) + ((GangCnt + 1) * 1000) + (Force_Current_Offset_Idx * 100)),
				getCurrentTaskName(),
				U_A,//Expected_Value,
				Min_Limit,
				result,
				Max_Limit,
				szbuffer);

		if (ret == keTR_FAILED)
		{
			Passed = false;
		}

		reset_pushed = DiagSupportLib::DiagUserReset();
		if (reset_pushed)
		{
			setAbort();
			string str = static_cast<string>(DiagSupportLib::GetExternalName());
			str += " Interrupted by User";
			m_dlog->DLogTestMessage(1,  str.c_str());

			return Passed; //return UDS::RESET;
		}
	}

	inst()->setForceMode(sig(),VFIM);
	inst()->turnOff(sig());

	WRITE(0x801018, 0x8002); 	//Disconnect C-Bit and Cal-Bus
	WRITE(0x801010, 0x200);	//Disconnect Feedback on Calbus
	inst()->disconnectCalLoad(sig(), (calLoadOptions)0xFFFF);

	return(Passed);
}

/**
  *	Measures the offset error of IR0
  *
  *	\param	void
  *
  *	\return	double MI @ null
  */
vector<double> Gang_Check_Diagnostics::NullMiIr0(int iChannel)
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
	if(1 != samplecount)
	{
		m_dlog->DLogFailMessage(slot(), 0, 0, getCurrentTaskName(), "Incorrect number of samples measured, aborting!");
	}
	dblMeasureValueVect.clear();
	inst()->acquire(sig());
	for(int iBoard=0;iBoard<boardCount();iBoard++)
	{
		setBoardActive(iBoard);
		inst()->getCapturedDataBySite(sig(), iBoard, results);

		if(1 != results.size()) // double check
		{
			m_dlog->DLogFailMessage(slot(), 0, 0, getCurrentTaskName(), "Incorrect number of samples returned, aborting!");
		}
		dblMeasureValueVect.push_back(results[0]);
	}
	setBoardActive(0);

	WRITE(CSCHDVI_VIS_MonitorFeedback,0x7C); // disable monitor

	return dblMeasureValueVect;
}

