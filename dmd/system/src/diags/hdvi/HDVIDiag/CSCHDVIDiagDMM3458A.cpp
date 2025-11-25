//Linux Style EOL
#ifdef WIN32
#include <windows.h>
#define  strcasecmp  stricmp
#else
#include <unistd.h>
#endif

#include <string>
#include "CSCHDVIDiagDMM3458A.h"

#include "PhxUtils.h"  //for PhxUtils

//version stuff
#define __CSCHDVIVERSION "$Rev: 854 $"

extern DiagRegistry localRegistry[];

std::string HDVIDiagDMM3458A::getBuildDate()
{
	return __DATE__;
}

std::string HDVIDiagDMM3458A::getBuildTime()
{
	return __TIME__;
}

csc::UINT32 HDVIDiagDMM3458A::getVersion()
{
	std::string strrev = __CSCHDVIVERSION;
	strrev = strrev.substr(5);
	return atol(strrev.c_str());
}

using namespace std;

void HDVIDiagDMM3458A::UpdateCharParams()
{
}

bool HDVIDiagDMM3458A::test()
{
	bool passed = true;
	double result_Res_Short;
	double result_Res_FS;
	double result_V_F;
	bool ok_Res_Short = false;
	bool ok_Res_FS = false;
	bool ok_V_F = false;
	bool usingfront = false;
	char szLogBuffer[MaxLen] = "";
	bool is3458A = true;
	int ret;
	int testResult;

	const char *testName = "Check DMM";
	m_dlog->useRegistry(localRegistry);
	setCurrentTaskName(testName);
	m_dlog->DLogTestTitle(testName);

	m_Meter = getDMM();

	// Check that there is a meter connected at all.
	testResult = 1;
	if(m_Meter == NULL)
	{
		testResult = 0;
	}
	ret = ReportMsrmntResultOSI(
				0,
				getCurrentTaskName(),
				U_INT,
				1,
				testResult,
				1,
				"Check that there is a meter connected at all");

	if(ret == keTR_FAILED)
	{
		msg() << "Failed to get a DMM, aborting!";
		msg() << endl;
		m_dlog->DLogFailMessage(slot(), 0, 0, getCurrentTaskName(), msg().str().c_str());
		setAbort();
		return keTR_FAILED;
	}

	// This test really needs a 3458A; check it.
	if(m_Meter)
	{
		m_Meter->getMeterID(szLogBuffer, MaxLen);
	}
	if ((strncmp(szLogBuffer,"HP3458A", 7)!=0))
	{
		is3458A = false;
	}

	newMsg();
	testResult=0;
	if(m_Meter && m_Meter->isDMMAvailable())
	{
		testResult=1;
	}

	ret = ReportMsrmntResultOSI(
		1,
		getCurrentTaskName(),
		U_INT,
		1,
		testResult,
		1,
		"is DMM Available");

	if(ret == keTR_PASSED)
	{
		msg() << "DMM found: " << szLogBuffer;
		msg() << endl;
		m_dlog->DLogTestMessage(1, msg().str().c_str());
	}
	else
	{
		passed = false;
		m_dlog->DLogFailMessage(slot(), 0, 0, getCurrentTaskName(), "DMM not found!");
		m_dlog->DLogFailMessage(slot(), 0, 0, getCurrentTaskName(), " 1) Check if the DMM is turned ON.");
		if(is3458A)
		{
			m_dlog->DLogFailMessage(slot(), 0, 0, getCurrentTaskName(), " 2) Check the GPIB cable.");
			msg() << " 3) Make sure the GPIB address is set to 22.";
		}
		else
		{
			msg() << " 2) Check the RS232 cable.";
		}

		m_dlog->DLogFailMessage(slot(), 0, 0, getCurrentTaskName(), msg().str().c_str());
		setFail();
		return keTR_FAILED;
	}

	if(is3458A)
	{
		newMsg();

		// give a reset
		if(m_Meter)
		{
			m_Meter->reset();
		}

		sleep(2);

		// lock the front panel
		if(m_Meter)
		{
			m_Meter->displayOff(true,"LOCK FRONT PANEL");
			m_Meter->setRemMode();
		}
		PhxUtils::DmdBus_waitMilliSecDly(slot(), 200);

		newMsg();
		// check for errors
		if(m_Meter)
		{
			m_Meter->displayOff(true,"CHECKING ERRORS");
		}

		newMsg();

		testResult = checkErrors();

		ret = ReportMsrmntResultOSI(
			2,
			getCurrentTaskName(),
			U_INT,
			1,
			testResult,
			1,
			"Checking DMM health");

		newMsg();

		PhxUtils::DmdBus_waitMilliSecDly(slot(), 200);

		msg() << "Checking Terminals";
		msg() << endl;
		m_dlog->DLogTestMessage(1, msg().str().c_str());
		newMsg();
		// check terminals
		if ((! m_Meter) || (! m_Meter->usingRearTerminals()))
		{
			usingfront = true;
			msg() << "==> FRONT" << endl;
		}
		else
		{
			msg() << "==> REAR" << endl;
		}
		m_dlog->DLogTestMessage(1, msg().str().c_str());
		newMsg();

		testResult = checkErrors();

		ret = ReportMsrmntResultOSI(
					3,
					getCurrentTaskName(),
					U_INT,
					1,
					testResult,
					1,
					"Checking Terminals");

		setChannel(0);
		inst()->select(sig());
	}

	newMsg();
	msg() << "Checking Cables";
	msg() << endl;
	m_dlog->DLogTestMessage(1, msg().str().c_str());
	newMsg();

	if(is3458A &&	m_Meter)
	{
		m_Meter->displayOff(true, "CHECKING 4WIRE");
	}
	// setup meter for measuring resistors
	if(m_Meter)
	{
		m_Meter->confResRng(defaultOhm, 1);
	}

	// connect the calbus force, sense and guard
	inst()->connectCal(sig()    ,(calRelayOptions)(CALRELAY_FORCE | CALRELAY_SENSE | CALRELAY_GUARD));

	// connect the short Load
	inst()->connectCalLoad(sig(),(calLoadOptions )(CALLOAD_SHORT));

	// Relay settling time, and synchronizing read.  SPR 151685
	PhxUtils::DmdBus_waitMilliSecDly(slot(), 10);
	csc::UINT32 data(0);
	inst()->readReg(slot(), CSCHDVI_IC_ICStatus2, data);

	if(m_Meter)
	{
		m_Meter->readMeter(result_Res_Short);
	}
	ret = ReportMsrmntResultOSI(
				4,
				getCurrentTaskName(),
				U_Ohms,
				0,
				result_Res_Short,
				0.5,
				"connect the short Load");
	if(ret == keTR_PASSED)
	{
		ok_Res_Short = true;
	}

	if(is3458A)
	{
		testResult = checkErrors();

		ret = ReportMsrmntResultOSI(
					5,
					getCurrentTaskName(),
					U_INT,
					1,
					testResult,
					1,
					"Checking Cables (short Load)");
	}

	// disconnect the short Load
	inst()->disconnectCalLoad(sig(),(calLoadOptions )(CALLOAD_SHORT));
	// connect the 62k Load
	inst()->connectCalLoad(sig(),(calLoadOptions )(CALLOAD_62k_Ohm));

	if(m_Meter)
	{
		m_Meter->readMeter(result_Res_FS);
	}
	ret = ReportMsrmntResultOSI(
				6,
				getCurrentTaskName(),
				U_Ohms,
				60e3,
				result_Res_FS,
				64e3,
				"connect the 62k Load");
	if(ret == keTR_PASSED)
	{
		ok_Res_FS = true;
	}

	if(is3458A)
	{
		testResult = checkErrors();

		ret = ReportMsrmntResultOSI(
					7,
					getCurrentTaskName(),
					U_INT,
					1,
					testResult,
					1,
					"Checking Cables (62k Load)");
	}

	// disconnect the 62k Load
	inst()->disconnectCalLoad(sig(),(calLoadOptions )(CALLOAD_62k_Ohm));

	if(is3458A && m_Meter)
	{
		m_Meter->displayOff(true, "CHECKING 2WIRE");
	}
	// setup meter for measuring voltage
	if(m_Meter)
	{
		m_Meter->confVoltRng(defaultVolt, 1);
	}

	if(is3458A)
	{
		testResult = checkErrors();

		ret = ReportMsrmntResultOSI(
					8,
					getCurrentTaskName(),
					U_INT,
					1,
					testResult,
					1,
					"Setup meter for measuring voltage");
	}

	// connect the short
	inst()->connectCalLoad(sig(),(calLoadOptions )(CALLOAD_SHORT));

	// connect the calbus force and guard, disconnect sense
	inst()->disconnectCal(sig()    ,(calRelayOptions)(CALRELAY_SENSE));
	inst()->connectCal(sig()    ,(calRelayOptions)(CALRELAY_FORCE | CALRELAY_GUARD));

	// measure
	if(m_Meter)
	{
		m_Meter->readMeter(result_V_F);
	}

	//SPR 140966 - Need wider limits for Phoenix system due to
	//DMD adapter card adding more relays to the path.
	double lowLim, highLim;

	if (PhxUtils::isPhoenixSystem())
	{
		lowLim  = -250e-6;
		highLim =  250e-6;
	}
	else
	{
		lowLim  = -100e-6;
		highLim =  100e-6;
	}

	ret = ReportMsrmntResultOSI(
				9,
				getCurrentTaskName(),
				U_V,
				lowLim,
				result_V_F,
				highLim,
				"Measuring Voltage");
	if(ret == keTR_PASSED)
	{
		ok_V_F = true;
	}

	if(is3458A)
	{
		testResult = checkErrors();

		ret = ReportMsrmntResultOSI(
					10,
					getCurrentTaskName(),
					U_INT,
					1,
					testResult,
					1,
					"Checking Cables (short Load)");
	}

	inst()->disconnectCal(sig()    ,(calRelayOptions)(CALRELAY_ALL));
	inst()->disconnectCalLoad(sig()    ,(calLoadOptions)(CALLOAD_SHORT));

	if(ok_Res_Short && ok_Res_FS && ok_V_F)
	{
		// ALL OK
		msg() << "==> Cables OK";
		msg() << endl;
		m_dlog->DLogTestMessage(1, msg().str().c_str());
	}
	else
	{
		// NOT ALL OK
		if((ok_V_F) || ((ok_Res_Short && ok_Res_FS) || result_V_F < 8.0))
		{
			// VF or RES is good, but Res is not. Most likely that some cables are switched
			m_dlog->DLogFailMessage(slot(), 0, 0, getCurrentTaskName(), "==> Cables not OK! Check the cable connections:");
			m_dlog->DLogFailMessage(slot(), 0, 0, getCurrentTaskName(), " 1) make sure all cables are connected to their corresponding input.");
			//ReportMsrmntResult(keTR_FAILED);
			passed = false;
		}
		else
		{
			//Not good, terminals are wrong of calbes are missing
			m_dlog->DLogFailMessage(slot(), 0, 0, getCurrentTaskName(), "==> Cables not OK! Check the cable connections:");
			if(usingfront)
			{
				m_dlog->DLogFailMessage(slot(), 0, 0, getCurrentTaskName(), " 1) Terminals are set to front, make sure the wires connect to the front or switch the terminal setting.");
			}
			else
			{
				m_dlog->DLogFailMessage(slot(), 0, 0, getCurrentTaskName(), " 1) Terminals are set to rear, make sure the wires connect to the rear or switch the terminal setting.");
			}
			m_dlog->DLogFailMessage(slot(), 0, 0, getCurrentTaskName(), " 2) make sure all cables are connected to their corresponding input.");
			//ReportMsrmntResult(keTR_FAILED);
			passed = false;
		}
	}
	newMsg();

	// clear the lock again
	if(is3458A && m_Meter)
	{
		m_Meter->displayOff(true, "UNLOCK FRONT PANEL");
		m_Meter->setLocMode();
	}

	PhxUtils::DmdBus_waitMilliSecDly(slot(), 200);

	if(is3458A)
	{
		testResult = checkErrors();

		ret = ReportMsrmntResultOSI(
					11,
					getCurrentTaskName(),
					U_INT,
					1,
					testResult,
					1,
					"clear the lock");
	}

	// Done
	if(is3458A)
	{
		PhxUtils::DmdBus_waitMilliSecDly(slot(), 200);
		if(m_Meter)
		{
			m_Meter->displayOff(true, "DONE");
		}
		PhxUtils::DmdBus_waitMilliSecDly(slot(), 200);
		if(m_Meter)
		{
			m_Meter->displayOff(false, "");
		}

		testResult = checkErrors();

		ret = ReportMsrmntResultOSI(
					12,
					getCurrentTaskName(),
					U_INT,
					1,
					testResult,
					1,
					"DMM Done");
	}

	m_Meter = NULL;

	if(!passed)
	{
		setFail();
	}

	return 0;
}

// returns false when errors are found
bool HDVIDiagDMM3458A::checkErrors()
{
	char strRst[100] = "";
	int imax = 100;
	bool hasErrors = false;
	bool done = false;

	if(m_Meter != NULL)
	{
		while(!done)
		{
			newMsg();
			// check the next erroro string
			if(m_Meter)
			{
				m_Meter->getErrorCode(strRst, imax);
			}
			char* end = strchr(strRst, '\r');
			if (end != 0)
			{
				*end = '\0';
			}

			if(strRst[0] == '0')
			{
				done = true;
			}
			else
			{
				hasErrors = true;
				msg(strRst);
				msg() << endl;
				m_dlog->DLogTestMessage(1, msg().str().c_str());
			}
		}

		return !hasErrors;
	}
	else
	{
		return false;
	}
}




