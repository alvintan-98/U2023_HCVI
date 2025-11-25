/*!
 \mainpage The faproc and assoicated commands online documentation

 \ref engDoc <br>
 \ref userDoc <br>
 \ref cexDoc <br>

 
	It is planned that faproc.cpp and tester interconnects are to remain focused an carry out very 
	in the way of tester control. Currently the cex & CURI interfaces are directly compiled into
	the faproc tool. Once the api for faproc, the threads needed and the interthread comms are complete,
	it is planned to move the cex, CURI and any other such tool into support libraries.
	Therefore, when faproc starts though a link, ie in the current implentaion cex is a symlink
	to faproc, faproc will actually load a library called libfaproc_cex.so to support the cex functionallity.
	This means running faroc as a standalone, without any links or options will generate a status and exit.

*/

#include "faproc.h"
#include <iostream>
#include <fstream>

#include "cmdLineSwitches.h"
#include "testerInterface.h"
#include "cex.h"

#include <unistd.h>
#include <pwd.h>
#include <curi_util_signalMonitor.h>



bool getEnvVar(const std::string& token, std::string& value);

//////////////////////////////////////////////////////////////////////////////////////

bool getEnvVar(const std::string& token, std::string& value)
{
	bool foundEnv = false;
#if (defined(WIN32) || defined(_WINDOWS)) // Might move to header define
	TCHAR *ev;
	TCHAR smallBuf[8];
	DWORD dwLen = GetEnvironmentVariable(token.c_str(), smallBuf, 0);

	if (dwLen > 0) { // We have an environment variable, so get it
		if ((ev = new TCHAR [dwLen+2]) != NULL) {
			dwLen = GetEnvironmentVariable(token.c_str(), ev, (dwLen+2));
			if (dwLen > 0) {
				value = ev;
				foundEnv = true;
			}
			delete [] ev;
		}
	}
#else
	char *ev = getenv(token.c_str());
	if (ev) {
		value = (const char *) ev;
		foundEnv = true;
	}
#endif
	return foundEnv;
}

const char* getBuildDate(void)
{
#ifdef _BUILD_DATE_
	return _BUILD_DATE_;
#else
	static bool haveCalculated = false;

	static char l_buildDate[256] = "Fri Jan  1 00:00:01     2010";


	if (!haveCalculated) {
		const char s_date[] = __DATE__;
		const char s_time[] = __TIME__;
		// Seed to a minimum value.
		char l_month[32] = "Jan";
		char l_weekDayStr[32] = "Fri";
		int l_dMonth = 1;
		int l_day = 1;
		int l_year = 2010;
		sscanf(s_date, "%s %d %d", l_month, &l_day, &l_year);


		if     (_STRNICMP_("Jan", l_month) == 0) l_dMonth = 1;
		else if(_STRNICMP_("Feb", l_month) == 0) l_dMonth = 2;
		else if(_STRNICMP_("Mar", l_month) == 0) l_dMonth = 3;
		else if(_STRNICMP_("Apr", l_month) == 0) l_dMonth = 4;
		else if(_STRNICMP_("May", l_month) == 0) l_dMonth = 5;
		else if(_STRNICMP_("Jun", l_month) == 0) l_dMonth = 6;
		else if(_STRNICMP_("Jul", l_month) == 0) l_dMonth = 7;
		else if(_STRNICMP_("Aug", l_month) == 0) l_dMonth = 8;
		else if(_STRNICMP_("Sep", l_month) == 0) l_dMonth = 9;
		else if(_STRNICMP_("Oct", l_month) == 0) l_dMonth = 10;
		else if(_STRNICMP_("Nov", l_month) == 0) l_dMonth = 11;
		else if(_STRNICMP_("Dec", l_month) == 0) l_dMonth = 12;
		else l_dMonth = 1;

		int cal = 1; // Gregorian

		int l_calcYear = l_year;
		int l_weekDay = 5;
		if (l_dMonth < 3) {
			l_dMonth += 12;
			l_calcYear -= 1;
		}
		l_weekDay = (
					 (l_day +
					  (2*l_dMonth) +
					  (int)(6 * (l_dMonth +1) /10) +
					  l_year +
					  (int) (l_calcYear / 4) -
					  (int) (l_calcYear / 100) +
					  (int) (l_calcYear / 400) +
					  cal
					  )
					 %7);
		switch (l_weekDay) {
		case 0: sprintf(l_weekDayStr, "Sun"); break;
		case 1: sprintf(l_weekDayStr, "Mon"); break;
		case 2: sprintf(l_weekDayStr, "Tue"); break;
		case 3: sprintf(l_weekDayStr, "Wed"); break;
		case 4: sprintf(l_weekDayStr, "Thu"); break;
		case 5: sprintf(l_weekDayStr, "Fri"); break;
		case 6: sprintf(l_weekDayStr, "Sat"); break;
		}

		// Need to figure out how to get timezone, which is still missing

		sprintf(l_buildDate, "%s %s %2d %s %s %d", l_weekDayStr, l_month, l_day, s_time, "   ", l_year);
		haveCalculated = true;
	}

	return l_buildDate;
#endif
}

const char* getBuiltAs(void)
{
#ifdef _BUILT_AS_
	return _BUILT_AS_;
#else
	return "Unknown";
#endif
}

const char* getBuildHost(void)
{
#ifdef _BUILD_HOST_
	return _BUILD_HOST_;
#else
	return "Unknown";
#endif
}

const char* getBuildOS(void)
{
#ifdef _BUILD_OS_
	return _BUILD_OS_;
#else
	return "Unknown";
#endif
}


//    TestheadConnection(const char *testerName, int head, int timeout = 20);

// class CfaTesterHead : public ProgramControl, public StateNotification, public EvxioStreamsClient {
//		StateNotification(m_theHead),
//		EvxioStreamsClient((char *)testerName.c_str(), (int) head), // Bug having testerName as char *



int main (int argc, char *argv[])
{
        // any functions or loops should honor the g_performOrderlyExit flag.
    curi::utilities::CSignalMonitor m_sigMonitor;
	m_sigMonitor.doMonitor();
	CfaprocCmdSwitches l_switches(argc, argv);

	if (!l_switches.haveTesterName()) {
		std::string str("");
		if (!getEnvVar("LTX_TESTER", str)) {
			str = "sim";
			uid_t uid = getuid();
			struct passwd *passwd_info = getpwuid(uid);
			if (NULL != passwd_info) {
				str = passwd_info->pw_name;
				str += "_sim";
			}
		}
		l_switches.testerName(str);
	}

	if (!l_switches.debug()) {
		std::string str("");
		if (getEnvVar("LTX_CEX_DEBUG", str)) l_switches.debug(true);
	}

	if (!l_switches.showVersion()) {
		std::string str("");
		if (getEnvVar("LTX_CEX_VERSION", str)) l_switches.showVersion(true);
	}

	long retStatus = 0;


	if (l_switches.isSet("help")) {
		l_switches.displayHelp(std::cout);
	} else {


		// CfaTester l_tester(l_switches.testerName(), l_switches.testHead(), g_performOrderlyExit);
		CfaTester l_tester(l_switches.testerName(), l_switches.testHead(), l_switches.isSet("debug"));

		// As the signal monitor uses a map of strings, making this ZZZ means it will be the last
		// called in the sequence.
		m_sigMonitor.addCallback("ZZZ_theTester", l_tester.getMonitorReference());

		if (l_switches.isSet("timeout")) {
			double dVal = -1.0;
			l_tester.timeout(l_switches.getArg("timeout", dVal));
		}


		if (l_switches.cexMode()) {
			// CcexProcessor l_cex(l_tester, l_switches, g_performOrderlyExit);
			CcexProcessor l_cex(l_tester, l_switches);
			if (l_switches.isSet("command")) retStatus = l_cex.processCommand();
		} else {
			bool l_getOut = false;

				l_tester.listenerProcess(true); // lets start faproc listener and curi, clean up later with a switch, once all is running.
			do {
#if 1
				if (l_tester.connectToTester()) {
					l_tester.onHead().startMonitor(); // Start on the default head.

					//l_tester.debugOut("Starting CURI ");
					//bool started = l_tester.startCuriEquipment("Simulate Probe");
					//l_tester.debugOut((started ? "Successful" : "failed"), true); 
					
					while (l_tester.isConnected(100)) {
						// Can do other things here, the 100 above is a millisecond timeout to allow polling if needed.
					}

					if (!l_switches.isSet("continue")) l_getOut = true; // here would decide if reconnect is allowed.
				}
				else _SLEEP_MSEC_(20);
#else
			_SLEEP_MSEC_(100);
#endif
			} while (!m_sigMonitor.performOrderlyExit() && !l_getOut);

		}
	}

	return retStatus;
}

