//Linux Style EOL
//////////////////////////////////////////////////////////////////////////////
//
// File: CSCHDVIPASBaseline.cpp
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
#include "CSCHDVIPASBaseline.h"

//version stuff
#define __CSCHDVIVERSION "$Rev: 861 $"

extern DiagRegistry localRegistry[];

std::string CheckPASBaseline::getBuildDate()
{
	return __DATE__;
}

std::string CheckPASBaseline::getBuildTime()
{
	return __TIME__;
}

csc::UINT32 CheckPASBaseline::getVersion()
{
	std::string strrev = __CSCHDVIVERSION;
	strrev = strrev.substr(5);
	return atol(strrev.c_str());
}

using namespace std;
using namespace CSC::DMD;

void CheckPASBaseline::UpdateCharParams()
{
}

bool CheckPASBaseline::test()
{
	bool result = keTR_PASSED;
	int iCurrentChannel;

	const char *testName = "PAS Baseline Diagnostics";
	m_dlog->useRegistry(localRegistry);
	setCurrentTaskName(testName);
	m_dlog->DLogTestTitle(testName);


	FOR_EACH_SEL_CH(iCurrentChannel)
	{
		setChannel(iCurrentChannel);
		inst()->setGroupMode(sig(),HDVI_PAS);

		/**
		 * -1 = ONCE
		 *  0 = each SOT
		 * >0 = sot when time > interval
		 */
		inst()->setBaselineCalibration(sig(), -1);
		result = m_dlog->DLog(getTestID(0), getCurrentTaskName(), 0, 0, 0, U_INT, "", slot(), channel());
	}

	// All measurements have been done
	// Decide what to return Pass or Fail and...
	setResult(result);

	return result;
}

