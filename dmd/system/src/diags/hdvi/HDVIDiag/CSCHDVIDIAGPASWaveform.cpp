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
#include "CSCHDVIDIAGPASWaveform.h"
#include <cmath>
#include "PhxUtils.h"  //For PhxUtils class

//version stuff
#define __CSCHDVIVERSION "$Rev: 854 $"

extern DiagRegistry localRegistry[];

std::string HDVIDiagPASWaveform::getBuildDate()
{
	return __DATE__;
}

std::string HDVIDiagPASWaveform::getBuildTime()
{
	return __TIME__;
}

csc::UINT32 HDVIDiagPASWaveform::getVersion()
{
	std::string strrev = __CSCHDVIVERSION;
	strrev = strrev.substr(5);
	return atol(strrev.c_str());
}

using namespace std;

void HDVIDiagPASWaveform::UpdateCharParams()
{
}

void HDVIDiagPASWaveform::registerTask()
{
}

bool HDVIDiagPASWaveform::test()
{
	const char *testName = "Check PAS Waveform";
	m_dlog->useRegistry(localRegistry);
	setCurrentTaskName(testName);
	m_dlog->DLogTestTitle(testName);

	for(csc::UINT32 channel = 0; channel <= 1; ++channel)
	{
		setChannel(channel);
		inst()->select(sig());

		const long wfSize = 0x20000 - 1;
		double range,step, value, result;
		int ret;
		vector<double> data;
		vector<string> rdata_names;
		vector<csc::UINT32> rdata_addresses, rdate_sizes;

		step = 1;
		range = 6;

		value = 0;
		data.push_back(4);
		data.push_back(2);
		for(csc::UINT32 i = 0; i < wfSize - 2; ++i)
		{
			data.push_back(value);

			value += step;
			if(value > range)
			{
				value = 0;
			}
		}
		inst()->setGroupMode(sig(), CSC::DMD::HDVI_PAS);
		inst()->selectPASMode(sig(), CSC::DMD::HDVI_PAS_REGISTER);
		inst()->setRunMode(sig(), CSC::DMD::HDVI_SINGLE_STEP);

		inst()->loadWaveform(sig(), "aWaveform", data);

		inst()->turnOn(sig());

		// connect calbus to hdvi
		inst()->writeReg(slot(), CSCHDVI::REGDEF::CSCHDVI_IC_CALLoad, 0x43);	// close K1CA and K2Ca and K6A

		inst()->writeReg(slot(), CSCHDVI::REGDEF::CSCHDVI_VIS_ForceSence, 0xC003); // con EF_FB and set dgs.
		if(HWREV_3_OR_NEWER)
		{
			inst()->writeReg(slot(), CSCHDVI::REGDEF::CSCHDVI_VIS_MeasurementUnit,0x0007);   // set MV to ext sense.
		}
		else
		{
			inst()->writeReg(slot(), CSCHDVI::REGDEF::CSCHDVI_VIS_MonitorFeedback,0x0F80);   // set monitor feedback to ext sense.
		}

		inst()->setStopAddress(sig(), wfSize);
		// this forces the first value to be written to the output!
		inst()->setStartAddress(sig(), 0);

		inst()->setVForce(sig(), 6, 0);
		inst()->setClockFrequency(sig(), 2);
		inst()->setLoopMode(sig(), false);

		inst()->selectPASMode(sig(), CSC::DMD::HDVI_PAS_MEMORY);

		PhxUtils::DmdBus_waitMilliSecDly(slot(),100);

		inst()->trigger(sig());

		for(int i = 0; i < wfSize; ++i)
		{
			if((i%4096 == 0) || ( i == wfSize - 1))
			{
				inst()->getRawADC(sig(), 0, true, 10, result);
				ret = ReportMsrmntResultOSI(
							getTestID(((i == wfSize - 1) ? (i/4096) + 1 : i/4096)) ,
							getCurrentTaskName(),
							U_NULL,// data[i],
							data[i] - 0.1,
							result,
							data[i] + 0.1,
							"PAS Waveform Test");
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

				if (m_iAction == keCMD_STOP)
				{
					m_dlog->DLogFailMessage(slot(), 0, 0, getCurrentTaskName(), "Aborting");
					setAbort();
					return keTR_FAILED;
				}
			}
			inst()->trigger(sig());
		}

		inst()->turnOff(sig());

		inst()->selectPASMode(sig(), CSC::DMD::HDVI_PAS_REGISTER);

		inst()->writeReg(slot(), CSCHDVI::REGDEF::CSCHDVI_VIS_ForceSence, 0x8000);
		if(HWREV_3_OR_NEWER)
		{
			inst()->writeReg(slot(), CSCHDVI::REGDEF::CSCHDVI_VIS_MeasurementUnit,0x0006);
		}
		else
		{
			inst()->writeReg(slot(), CSCHDVI::REGDEF::CSCHDVI_VIS_MonitorFeedback,0x200);
		}

		inst()->writeReg(slot(), 0x802024, 0x9);
	}
	inst()->writeReg(slot(), CSCHDVI::REGDEF::CSCHDVI_IC_CALLoad, 0x0);

	return keTR_PASSED;
}

