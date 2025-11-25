//Linux Style EOL
#ifdef WIN32
#include <windows.h>
#define  strcasecmp  stricmp
#else
#include <unistd.h>
#endif

#include <string>
#include "CSCHDVIDiagVISCaptureMemory.h"

//version stuff
#define __CSCHDVIVERSION "$Rev: 854 $"

extern DiagRegistry localRegistry[];

std::string HDVIDiagVISCaptureMemory::getBuildDate()
{
	return __DATE__;
}

std::string HDVIDiagVISCaptureMemory::getBuildTime()
{
	return __TIME__;
}

csc::UINT32 HDVIDiagVISCaptureMemory::getVersion()
{
	std::string strrev = __CSCHDVIVERSION;
	strrev = strrev.substr(5);
	return atol(strrev.c_str());
}

using namespace std;

void HDVIDiagVISCaptureMemory::UpdateCharParams()
{
}

bool HDVIDiagVISCaptureMemory::test()
{
	bool pass = true;
	bool chanPass;
	teTaskResult teResult;
	char szbuffer[1024];

	double measResult;
	csc::UINT32 sampleCount;
	const csc::UINT32 numSamples = 1024;
	vector<double> resultDirect, resultBuffer;
	int chan;

	const char *testName = "Check VIS capture memory";
	m_dlog->useRegistry(localRegistry);
	setCurrentTaskName(testName);
	m_dlog->DLogTestTitle(testName);

	FOR_EACH_SEL_CH(chan)
	{
		setChannel(chan);
		inst()->select(sig());
		chanPass = true;

		//sprintf(szLogBuffer,"Checking channel: %4d", chan);
		//m_dlog->DLogTestMessage(1, szLogBuffer);

		// double the measurements and store the result for verification
		resultDirect.clear();
		for(csc::UINT32 i = 0; i < numSamples; ++i)
		{
			inst()->measure(sig(), measResult);
			resultDirect.push_back(measResult);
		}

		// check the number of samples captured
		inst()->getCapturedSampleCount(sig(),sampleCount);

		teResult = (teTaskResult)ReportMsrmntResultOSI(
					getTestID(0),
					getCurrentTaskName(),
					U_INT,
					numSamples, // low limit
					sampleCount, // measured
					numSamples, // high limit
					"check the number of samples captured");

		if(teResult == keTR_FAILED)
		{
			chanPass = false;
		}
		else
		{
			// get the samples from the hardware
			inst()->acquire(sig());
			inst()->getCapturedDataBySite(sig(), 0, resultBuffer);

			// verify the samples
			csc::UINT32 i;
			for(i = 0; i < numSamples; ++i)
			{
				bool reset_pushed = DiagSupportLib::DiagUserReset();
				if (reset_pushed)
				{
					return(false);
				}

				sprintf(szbuffer, "verify sample %u", i);
				teResult = (teTaskResult)ReportMsrmntResultOSI(
								getTestID(i+1),
								getCurrentTaskName(),
								U_V,
								-(1e-9), // low limit
								resultBuffer[i] - resultDirect[i], // measured
								1e-9, // high limit
								szbuffer);

				if(teResult == keTR_FAILED)
				{
					chanPass = false;
				}
			}
		}

		if(chanPass)
		{
			; //m_dlog->DLogTestMessage(1, "\t<<<PASS>>>");
		}
		else
		{
			pass = false;
		}
	}

	if(!pass)
	{
		setFail();
	}

	return 0;
}
