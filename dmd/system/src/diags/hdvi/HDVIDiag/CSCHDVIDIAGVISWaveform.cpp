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

#ifdef WIN32
#include <windows.h>
#define  strcasecmp  stricmp
#else
#include <unistd.h>
#endif

#include <string>
#include "CSCHDVIDIAGVISWaveform.h"
#include <cmath>
#include "PhxUtils.h"

#define	WRITE(x,y)	for(int iiBoard=0;iiBoard<boardCount();iiBoard++) {setBoardActive(iiBoard);inst()->writeReg(slot(),x,y);}; setBoardActive(0);

//version stuff
#define __CSCHDVIVERSION "$Rev: 964 $"

extern DiagRegistry localRegistry[];

HDVIDiagVISWaveform::HDVIDiagVISWaveform() 
{
	CSCHDVITaskBase::enableBoardsParallel();
}

std::string HDVIDiagVISWaveform::getBuildDate()
{
	return __DATE__;
}

std::string HDVIDiagVISWaveform::getBuildTime()
{
	return __TIME__;
}

csc::UINT32 HDVIDiagVISWaveform::getVersion()
{
	std::string strrev = __CSCHDVIVERSION;
	strrev = strrev.substr(5);
	return atol(strrev.c_str());
}

using namespace std;
using namespace CSC::DMD;
using namespace CSCHDVI;
using namespace CSCHDVI::REGDEF;

void HDVIDiagVISWaveform::UpdateCharParams()
{
}

void HDVIDiagVISWaveform::registerTask()
{
}

bool HDVIDiagVISWaveform::test()
{
	int sample_size = 0x800;
	double accuracy = 0.5;
	csc::UINT32 DAC_Cal_Status,Cor_Factor,Low_Part,High_Part,Raw_ADC,ForceVal;
	char szBuf[MaxLen];
	bool reset_pushed;
	int maxMeasurements;
	csc::UINT32 samplecount;
	int iAvgCount = 4; // -> 2^2 = 4 measurements

	const char *testName = "Check VIS Waveform";
	m_dlog->useRegistry(localRegistry);
	setCurrentTaskName(testName);
	m_dlog->DLogTestTitle(testName);

	selectAllChannels();
	inst()->select(sig());
	inst()->setForceMode(sig(), CSC::DMD::VFVM);
	WRITE(CSCHDVI::REGDEF::CSCHDVI_VIS_RTDACRangeSel, 0xA);
	WRITE(CSCHDVI::REGDEF::CSCHDVI_VIS_ForceSence, 0xC000); // con EF_FB and set dgs.
	WRITE(CSCHDVI::REGDEF::CSCHDVI_VIS_MonitorFeedback,0x200);   // set monitor feedback to local sense.
	WRITE(CSCHDVI::REGDEF::CSCHDVI_VIS_MeasurementUnit,0xF0);
	inst()->setVForce(sig(), 7, 0);
	inst()->turnOn(sig());

	selectAllChannels();
	inst()->setGroupMode(sig(), CSC::DMD::HDVI_VIS);
	inst()->setForceMode(sig(), CSC::DMD::VFVM);
	//If you double not close the relais the DAC-Cal correction fails!!!
	inst()->connectCalLoad(sig(),(calLoadOptions)(CALLOAD_VIHiS|CALLOAD_VIHiF|CALLOAD_AD_Hi));
	WRITE(CSCHDVI::REGDEF::CSCHDVI_VIS_MeasurementUnit,0xF0);
	PhxUtils::DmdBus_waitMilliSecDly(slot(), 5);

	// set the average count
	inst()->setSampleAverageCount(sig(), iAvgCount);

	inst()->setAccuracyMode(sig(), CSC::DMD::HDVI_ACCURACY_LOW);        //Switch off high accuracy
	accuracy = 0.015 + 0.007;       //Force Accuracy + Measure Accuracy
	inst()->setVForce(sig(), 7, 0);

	const signed int wfSize = 0x1000;
	double range,step, value, result;

	int ret;
	vector<double> data;
	vector<string> rdata_names;
	vector<csc::UINT32> rdata_addresses, rdate_sizes;

	step = -1;
	range = 7;

	value = 4;
	for(int i = 0; i < wfSize; ++i)
	{
		data.push_back(value);

		value += step;
		if(value < -range)
		{
			step *= -1;
			value = -range + step;
		}
		if(value > range)
		{
			step *= -1;
			value = range + step;
		}
	}

	inst()->loadWaveform(sig(), "aWaveform", data);
	PhxUtils::DmdBus_waitMilliSecDly(slot(), 10);

	inst()->turnOn(sig());

	inst()->setRunParameters(sig(), "aWaveform");
	waitForHdviReady();

	for(signed int i = 0; i < wfSize; ++i)
	{
		inst()->trigger(sig(), CSC::DMD::INCREMENT);
		waitForHdviReady();

		if((i%sample_size == 0) || ( i == wfSize - 1))
		{
			PhxUtils::DmdBus_waitMilliSecDly(slot(), 5);
			inst()->startMeasure(sig());

			inst()->getCapturedSampleCount(sig(), samplecount);
			if(1 != samplecount)
			{
				m_dlog->DLogFailMessage(slot(), 0, 0, getCurrentTaskName(), "Incorrect number of samples measured, aborting!");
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
				maxMeasurements = (72);

				for (int iMeasurement=0; iMeasurement < maxMeasurements; iMeasurement++)
				{
					setChannel(iMeasurement);

					inst()->getCapturedDataBySite(sig(), iBoard, results);
					if(1 != results.size()) // double check
					{
						m_dlog->DLogFailMessage(slot(), 0, 0, getCurrentTaskName(), "Incorrect number of samples returned, aborting!");
						return keTR_FAILED;
					}
					result = results[results.size()-1];

					ret = ReportMsrmntResultOSI(
												getTestID( i),
												getCurrentTaskName(),
												U_V,// data[i],
												data[i] - accuracy,
												result,
												data[i] + accuracy,
												"VIS Waveform Test - Increment (ACC LO)");
					if (ret == keTR_FAILED)
					{
						setFail();
					}

					if (m_iAction == keCMD_REPEAT_MEASUREMENT)
					{
						m_dlog->DLogTestMessage(1, "Repeating the measurement");
						--i;
						continue;
					}
				} // next measurement
				selectAllChannels();
			} // next board

			reset_pushed = DiagSupportLib::DiagUserReset();
			if (reset_pushed) 
			{
				setAbort();
				string str = static_cast<string>(DiagSupportLib::GetExternalName());
				str += " Interrupted by User";
				m_dlog->DLogTestMessage(1,  str.c_str());

				return keTR_FAILED; //return UDS::RESET;
			}
		}
	}

	waitForHdviReady();

	for(signed int i = wfSize - 1; i >= 0; --i)
	{
		waitForHdviReady();
		if(i%sample_size == 0)
		{
			PhxUtils::DmdBus_waitMilliSecDly(slot(), 5);

			inst()->startMeasure(sig());

			inst()->getCapturedSampleCount(sig(), samplecount);
			if(1 != samplecount)
			{
				m_dlog->DLogFailMessage(slot(), 0, 0, getCurrentTaskName(), "Incorrect number of samples measured, aborting!");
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
				maxMeasurements = (72);

				for (int iMeasurement=0; iMeasurement < maxMeasurements; iMeasurement++)
				{
					setChannel(iMeasurement);

					inst()->getCapturedDataBySite(sig(), iBoard, results);
					if(1 != results.size()) // double check
					{
						m_dlog->DLogFailMessage(slot(), 0, 0, getCurrentTaskName(), "Incorrect number of samples returned, aborting!");
						return keTR_FAILED;
					}
					result = results[results.size()-1];

					ret = ReportMsrmntResultOSI(
												getTestID( TN_SUBTESTNR_OFFSET + i),
												getCurrentTaskName(),
												U_V,// data[i],
												data[i] - accuracy,
												result,
												data[i] + accuracy,
												"VIS Waveform Test - Decrement (ACC LO)");
					if (ret == keTR_FAILED)
					{
						setFail();
					}

					if (m_iAction == keCMD_REPEAT_MEASUREMENT)
					{
						m_dlog->DLogTestMessage(1, "Repeating the measurement");
						++i;
						continue;
					}
				} // next measurement
				selectAllChannels();
			} // next board

			reset_pushed = DiagSupportLib::DiagUserReset();
			if (reset_pushed) {
				setAbort();
				string str = static_cast<string>(DiagSupportLib::GetExternalName());
				str += " Interrupted by User";
				m_dlog->DLogTestMessage(1,  str.c_str());

				return keTR_FAILED; //return UDS::RESET;
			}
		}
		if (i != 0) inst()->trigger(sig(), CSC::DMD::DECREMENT);
	}

	//sleep(1);
	waitForHdviReady();
	inst()->setAccuracyMode(sig(), CSC::DMD::HDVI_ACCURACY_HIGH);
	accuracy = 0.007 + 0.0035;       //Force Accuracy + Measure Accuracy

	PhxUtils::DmdBus_waitMilliSecDly(slot(), 5);
	inst()->trigger(sig(), CSC::DMD::DECREMENT);

	for(signed int i = 0; i < wfSize; ++i)
	{
		waitForHdviReady();

		for(int iBoard=0;iBoard<boardCount();iBoard++)
		{
			std::vector<double> results;
			setBoardActive(iBoard);
			maxMeasurements = (72);

			for (int iMeasurement=0; iMeasurement < maxMeasurements; iMeasurement++)
			{
				setChannel(iMeasurement);

				inst()->readReg(slot(),0x801148, DAC_Cal_Status);
				if (DAC_Cal_Status != 0)
				{
					if (DAC_Cal_Status & 0x1)
					{
						ret = ReportMsrmntResultOSI(
												getTestID( TN_SUBTESTNR_OFFSET * 2),
												getCurrentTaskName(),
												U_HEX32,// 0,
												0,
												DAC_Cal_Status & 0x1,
												0,
												"DAC Cal correction Offset Overflow!");
					}
					if (DAC_Cal_Status & 0x2)
					{
						ret = ReportMsrmntResultOSI(
												getTestID( TN_SUBTESTNR_OFFSET * 2 + 1),
												getCurrentTaskName(),
												U_HEX32,// 0,
												0,
												DAC_Cal_Status & 0x2,
												0,
												"DAC Cal correction >26mV!");
					}
					inst()->readReg(slot(),0x801120, Cor_Factor);
					inst()->readReg(slot(),0x801130, Low_Part);
					inst()->readReg(slot(),0x801134, High_Part);
					inst()->readReg(slot(),0x801138, Raw_ADC);
					inst()->readReg(slot(),0x801058, ForceVal);
					Low_Part = Low_Part | (High_Part<<16);
					sprintf(szBuf, "DAC Cal Failed: 0x%x Loop=%d ADC_Val=%x Raw_ADC=%x", Cor_Factor,i,Low_Part,Raw_ADC);
					m_dlog->DLogFailMessage(slot(), 0, 0, getCurrentTaskName(), szBuf);

					setFail();
					//return keTR_FAILED;
				}
			} // next measurement
			selectAllChannels();
		} // next board

		if((i%sample_size == 0) || ( i == wfSize - 1))
		{
			PhxUtils::DmdBus_waitMilliSecDly(slot(), 5);

			inst()->startMeasure(sig());

			inst()->getCapturedSampleCount(sig(), samplecount);
			if(1 != samplecount)
			{
				m_dlog->DLogFailMessage(slot(), 0, 0, getCurrentTaskName(), "Incorrect number of samples measured, aborting!");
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
				maxMeasurements = (72);

				for (int iMeasurement=0; iMeasurement < maxMeasurements; iMeasurement++)
				{
					setChannel(iMeasurement);

					inst()->getCapturedDataBySite(sig(), iBoard, results);
					if(1 != results.size()) // double check
					{
						m_dlog->DLogFailMessage(slot(), 0, 0, getCurrentTaskName(), "Incorrect number of samples returned, aborting!");
						return keTR_FAILED;
					}
					result = results[results.size()-1];

					ret = ReportMsrmntResultOSI(
												getTestID( TN_SUBTESTNR_OFFSET * 2 + i),
												getCurrentTaskName(),
												U_V,// data[i],
												data[i] - accuracy,
												result,
												data[i] + accuracy,
												"VIS Waveform Test - Increment (ACC HI)");
					if (ret == keTR_FAILED)
					{
						setFail();
					}

					if (m_iAction == keCMD_REPEAT_MEASUREMENT)
					{
						m_dlog->DLogTestMessage(1, "Repeating the measurement");
						--i;
						continue;
					}
				} // next measurement
				selectAllChannels();
			} // next board

					reset_pushed = DiagSupportLib::DiagUserReset();
			if (reset_pushed)
			{
				setAbort();
				string str = static_cast<string>(DiagSupportLib::GetExternalName());
				str += " Interrupted by User";
				m_dlog->DLogTestMessage(1,  str.c_str());

				return keTR_FAILED; //return UDS::RESET;
			}
		}
		inst()->trigger(sig(), CSC::DMD::INCREMENT);
	}

	waitForHdviReady();

	for(signed int i = wfSize - 1; i >= 0; --i)
	{
		waitForHdviReady();

		for(int iBoard=0;iBoard<boardCount();iBoard++)
		{
			std::vector<double> results;
			setBoardActive(iBoard);
			maxMeasurements = (72);

			for (int iMeasurement=0; iMeasurement < maxMeasurements; iMeasurement++)
			{
				setChannel(iMeasurement);

				inst()->readReg(slot(),0x801148, DAC_Cal_Status);
				if (DAC_Cal_Status != 0)
				{
					if (DAC_Cal_Status & 0x1)
					{
						ret = ReportMsrmntResultOSI(
												getTestID( TN_SUBTESTNR_OFFSET * 2),
												getCurrentTaskName(),
												U_HEX32,// 0,
												0,
												DAC_Cal_Status & 0x1,
												0,
												"DAC Cal correction Offset Overflow!");
					}
					if (DAC_Cal_Status & 0x2)
					{
						ret = ReportMsrmntResultOSI(
												getTestID( TN_SUBTESTNR_OFFSET * 2 + 1),
												getCurrentTaskName(),
												U_HEX32,// 0,
												0,
												DAC_Cal_Status & 0x2,
												0,
												"DAC Cal correction >26mV!");
					}

					inst()->readReg(slot(),0x801120, Cor_Factor);
					inst()->readReg(slot(),0x801130, Low_Part);
					inst()->readReg(slot(),0x801134, High_Part);
					inst()->readReg(slot(),0x801138, Raw_ADC);
					inst()->readReg(slot(),0x801058, ForceVal);
					Low_Part = Low_Part | (High_Part<<16);
					sprintf(szBuf, "DAC Cal Failed: 0x%x Loop=%d ADC_Val=%x Raw_ADC=%x", Cor_Factor,i,Low_Part,Raw_ADC);
					m_dlog->DLogFailMessage(slot(), 0, 0, getCurrentTaskName(), szBuf);

					setFail();
				}
			} // next measurement
			selectAllChannels();
		} // next board

		if(i%sample_size == 0)
		{
			PhxUtils::DmdBus_waitMilliSecDly(slot(), 5);
			inst()->startMeasure(sig());

			inst()->getCapturedSampleCount(sig(), samplecount);
			if(1 != samplecount)
			{
				m_dlog->DLogFailMessage(slot(), 0, 0, getCurrentTaskName(), "Incorrect number of samples measured, aborting!");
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
				maxMeasurements = (72);

				for (int iMeasurement=0; iMeasurement < maxMeasurements; iMeasurement++)
				{
					setChannel(iMeasurement);

					inst()->getCapturedDataBySite(sig(), iBoard, results);
					if(1 != results.size()) // double check
					{
						m_dlog->DLogFailMessage(slot(), 0, 0, getCurrentTaskName(), "Incorrect number of samples returned, aborting!");
						return keTR_FAILED;
					}
					result = results[results.size()-1];

					ret = ReportMsrmntResultOSI(
												getTestID( TN_SUBTESTNR_OFFSET * 3 + i),
												getCurrentTaskName(),
												U_V,// data[i],
												data[i] - accuracy,
												result,
												data[i] + accuracy,
												"VIS Waveform Test - Decrement (ACC HI)");
					if (ret == keTR_FAILED)
					{
						setFail();
					}

					if (m_iAction == keCMD_REPEAT_MEASUREMENT)
					{
						m_dlog->DLogTestMessage(1, "Repeating the measurement");
						++i;
						continue;
					}
				} // next measurement
				selectAllChannels();
			} // next board

			reset_pushed = DiagSupportLib::DiagUserReset();
			if (reset_pushed) 
			{
				setAbort();
				string str = static_cast<string>(DiagSupportLib::GetExternalName());
				str += " Interrupted by User";
				m_dlog->DLogTestMessage(1,  str.c_str());

				return keTR_FAILED; //return UDS::RESET;
			}
		}
		inst()->trigger(sig(), CSC::DMD::DECREMENT);
	}

	inst()->turnOff(sig());

	// 13-12-2010 NAC fix:
	// disconnect EF-FB when done using a channel. otherwise 72 channels will be connected to the calbus at the end.
	WRITE(CSCHDVI::REGDEF::CSCHDVI_VIS_ForceSence, 0x8002);
	WRITE(CSCHDVI::REGDEF::CSCHDVI_VIS_MonitorFeedback,0x200);
	WRITE(CSCHDVI::REGDEF::CSCHDVI_VIS_MeasurementUnit, 0x6);

	inst()->setAccuracyMode(sig(), CSC::DMD::HDVI_ACCURACY_LOW);        //Switch off high accuracy

	return keTR_PASSED;
}
