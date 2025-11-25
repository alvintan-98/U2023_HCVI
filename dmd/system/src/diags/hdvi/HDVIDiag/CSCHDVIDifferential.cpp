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
#include "CSCHDVIDifferential.h"
#include "PhxUtils.h"

#define	WRITE(x,y)	inst()->writeReg(slot(),x,y)
#define	READ(x,y)	inst()->readReg(slot(),x,y)

//version stuff
#define __CSCHDVIVERSION "$Rev: 854 $"

extern DiagRegistry localRegistry[];

std::string CSCHDVIDifferential::getBuildDate()
{
	return __DATE__;
}

std::string CSCHDVIDifferential::getBuildTime()
{
	return __TIME__;
}

csc::UINT32 CSCHDVIDifferential::getVersion()
{
	std::string strrev = __CSCHDVIVERSION;
	strrev = strrev.substr(5);
	return atol(strrev.c_str());
}

using namespace std;
using namespace CSC::DMD;
using namespace CSCHDVI;
using namespace CSCHDVI::REGDEF;

void CSCHDVIDifferential::UpdateCharParams()
{
}

bool CSCHDVIDifferential::test()
{
	bool bPassFail = keTR_PASSED;
	int iCurrentChannel;
	double MiRange = 15.625e-6;
	vector<double> iranges;
	vector<double> vranges;

	const char *testName = "Differential Test";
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

	// init checker.
	selectAllChannels();
	inst()->reset(sig(),RESET_SETTINGS);
	inst()->reset(sig(),RESET_CONNECTIONS);
	waitForHdviReady();
	PhxUtils::DmdBus_waitMilliSecDly(slot(), 50);

	// set channel to vis mode
	inst()->setGroupMode(sig(),HDVI_VIS);
	// set to VFVM mode,
	inst()->setForceMode(sig(),VFVM);

	// set Measure Current range.
	inst()->setILimitHi(sig(),MiRange,MiRange);
	inst()->setILimitLo(sig(),-MiRange,MiRange);

	FOR_EACH_SEL_CH(iCurrentChannel)
	{
		bPassFail = Measure_Diff(iCurrentChannel);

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

	selectAllChannels();
	inst()->turnOff(sig());
	inst()->reset(sig(),RESET_SETTINGS);
	inst()->reset(sig(),RESET_CONNECTIONS);

	return bPassFail;
}



/**
  *	Checks the differential function of the HDVI board
  *
  *	\return	bool pass/fail flag
  */
bool CSCHDVIDifferential::Measure_Diff(int iChannel)
{
	bool bPassFail = keTR_PASSED;
	double dblAccuracy = 3.6*0.0025; //Error == (0.25% FS)
	int iAvgCount = 10; // -> 2^10 = 1024 measurements
	int ret;
	char szBuf[MaxLen];
	double FvRange = 3.6;
	double dblDiffVoltage;
	csc::SignalID pairedSigID;

	setChannel(iChannel & 0xFFFE);
	inst()->setVForce(sig(),FvRange,1.0);
	inst()->turnOn(sig());
	WRITE(CSCHDVI_VIS_MeasurementUnit,0x4);     // Connect ForceA to Monitor
	WRITE(CSCHDVI_VIS_ForceSence,0xC000);       // Connect DUT-GND
	WRITE(CSCHDVI_VIS_Mode,0x8);                // Local Sense

	setChannel((iChannel & 0xFFFE)+1);
	inst()->setVForce(sig(),FvRange,-1.0);
	inst()->turnOn(sig());
	WRITE(CSCHDVI_VIS_MeasurementUnit,0x4);     // Connect ForceA to Monitor
	WRITE(CSCHDVI_VIS_ForceSence,0xC000);       // Connect DUT-GND
	WRITE(CSCHDVI_VIS_Mode,0x8);                // Local Sense

	pairedSigID = channelToSignal(iChannel & 0xFFFE);
	inst()->connectDiffMeasPair(sig(),pairedSigID);

	waitForHdviReady();
	PhxUtils::DmdBus_waitMilliSecDly(slot(), 5);

	inst()->doVM(sig(),iAvgCount,dblDiffVoltage);

	sprintf(szBuf,"Differential Voltage");
	ret = ReportMsrmntResultOSI(
							getTestID(0),
							getCurrentTaskName(),
							U_NULL,//0,
							2.0-dblAccuracy,
							dblDiffVoltage,
							2.0+dblAccuracy,
							szBuf);

	if (ret == keTR_FAILED)
	{
		setFail();
		bPassFail = keTR_FAILED;
	}

	bool reset_pushed = DiagSupportLib::DiagUserReset();
	if (reset_pushed) 
	{
		setAbort();
		string str = static_cast<string>(DiagSupportLib::GetExternalName());
		str += " Interrupted by User";
		m_dlog->DLogTestMessage(1,  str.c_str());

		return bPassFail;  //return UDS::RESET;
	}
	return bPassFail;
}
