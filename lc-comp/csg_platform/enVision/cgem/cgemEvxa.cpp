#include "cgemInterface.h"
#include "cmdLineSwitches.h"
#include "cgemInitializer.h"
#include "cgemCmdProcessor.h"
#include <unistd.h>
#include <pwd.h>
#include <errno.h>
#include <sys/types.h>
#include <sys/stat.h>

#include <sys/time.h>
#include <sys/times.h>
#include <sys/wait.h>
#include <wait.h>
#include <stdarg.h>

#include "Singleton.h"
#include "uxi/UxiManager.h"
#include "uipc/UipcLocalServer.h"
#include "uxi/GemNotifyPublisher.h"
#include "GemImpl.h"

#ifndef _LIC_MAIN_
#define _LIC_MAIN_ main
#endif

#include "stgcore/licensing/client/Check.h"
LICENSE_CHECK_WITH_GUI_ERROR("FusionGem");

int _LIC_MAIN_ (int argc, char *argv[]);

int mainCgem2EvxaLoop(CcgemEvxaCmdSwitches &argSwitches);
bool getEnvVar(const std::string& token, std::string& value);
const std::string& getTesterPwrupDir(std::string& pwrup, const std::string& testerName);
bool CallRestartTester(const std::string& testerName, int headNumber);
void WaitForTesterReady(const std::string& testerName, int headNumber);


//////////////////////////////////////////////////////////////////////////////////////

/***********************************************************************
childSigCatcher is the function that gets called for SIGCHLD signal
handling.  The function gets the signal, sets a flag and returns to
main program.
Used to cleanup pset defunct child process.
***********************************************************************/

void childSigCatcher(int the_sig)
{
    int status, childId;
    childId = waitpid (-1, &status, WNOHANG );
    // fprintf(stderr, "childSigCatcher childId: %d\n", childId);
    while ( childId  > 0 ) {  
	childId = waitpid (-1, &status, WNOHANG );
	// fprintf(stderr, "childId: %d\n", childId);
    }	
}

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


static FILE *cgemLogPtr = NULL; // cgem's log file ptr.
static void InitCgemLog(const std::string &testerName)
{
    std::string logDir("");
    std::string l_base("/opt/ltx/testers/");
    l_base += testerName;
    std::string l_test = l_base + std::string("/log");

    if (0 == access(l_test.c_str(), F_OK)) logDir = l_test;
    else if (getEnvVar("HOME", l_base)) { 
        l_base += std::string("/synchro_sim/") + testerName;
        l_test = l_base + std::string("/log");
        if (0 == access(l_test.c_str(), F_OK))logDir = l_test;
    }

    std::string cgemFileName("");
    if (true == logDir.empty()) {
	cgemFileName = "./cgem.log";
    }
    else {
	cgemFileName = logDir + std::string("/cgem.log");
    }
    
    FILE *p1 = fopen(cgemFileName.c_str(), "r");
    if(p1 != NULL) { // file exists
	std::string bakName = cgemFileName + ".bak";
	rename(cgemFileName.c_str(), bakName.c_str());
	chmod(bakName.c_str(), 00666);  
	fclose(p1);
    }

    cgemLogPtr = fopen(cgemFileName.c_str(), "w");
     if(cgemLogPtr == NULL) { // open failed
	 fprintf(stderr, "InitCgemLog unable to create file: %s\n", cgemFileName.c_str());
	 cgemLogPtr = stderr; // route all outputs to stderr
     }
}

static char *cgem_time_str(char* buf)
{
    sigset_t newset, oldset;
    sigfillset(&newset);
    //mask all signals (note: we shouldn't mask out synchronous signals but we
    //don't expect to get one here). sigprocmask is safe for both MT and non-MT apps.
    sigprocmask(SIG_SETMASK, &newset, &oldset);
    
    char str[24];
    struct timeval tp;
    struct tm ctm;

    gettimeofday(&tp, NULL);
    //note: localtime_r is not async-signal safe
    localtime_r(&(tp.tv_sec), &ctm); //use reentrant version for multi-thread
    
    strftime(str, 20, "%m/%d/%Y %T", &ctm);
    sprintf(buf, "%s.%03ld", str, tp.tv_usec/1000);

    //restore the original signal mask
    sigprocmask(SIG_SETMASK, &oldset, NULL);
    return buf;
}

void writeToCgemLog(const char *format,...)
{

    if (NULL == cgemLogPtr)
	return;
    const int STR_LEN = 1024;
    char string[STR_LEN] = "";
    INT len = 0;
    va_list fap;
    
    cgem_time_str(string);
    char s_thread[32];
    sprintf(s_thread, " %15d  ", (int)pthread_self());
    strcat(string, s_thread);
    len = strlen(string);
	
    int max_len = STR_LEN - len -1;  // the -1 is to leave room for '\0' at end.
    va_start(fap, format);
    vsnprintf(&string[len], max_len, format, fap); //truncate if line is too long for buffer.
    fprintf(cgemLogPtr, string);
    fflush(cgemLogPtr);

}

int _LIC_MAIN_ (int argc, char *argv[])
{
	// setup signal to capture children procceses terminating.
	signal(SIGCHLD, childSigCatcher);
	signal(SIGPIPE, SIG_IGN);

	CcgemEvxaCmdSwitches l_switches(argc, argv);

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

        // Setups the UxiManager for cgem
        Singleton<LTXC::Uxi::UxiManager>::init(l_switches.testerName());

        LTXC::Uipc::LocalServer gemServer;
        gemServer.serve(GemImpl::instance(), "Gem");
        gemServer.serve(LTXC::Uxi::GemNotifyPublisherSingleton::instance(), "GemNotifyPublisher");
        gemServer.publishService(l_switches.testerName(), "UxiGemServer");
        //gemStateNotification = std::make_shared<GemStateNotification>();
        //manager->setStateCallback(gemStateNotification);
        

	InitCgemLog(l_switches.testerName());

	if (!l_switches.debug()) {
		std::string str("");
		if (getEnvVar("LTX_CEX_DEBUG", str)) l_switches.debug(true);
	}

	if (!l_switches.showVersion()) {
		std::string str("");
		if (getEnvVar("LTX_CEX_VERSION", str)) l_switches.showVersion(true);
	}

	signed int retStatus = 0;


	if (l_switches.isSet("help")) {
		l_switches.displayHelp(std::cout);
        } else if (l_switches.isSet("version")) {
             std::cout << CGEM_EVXA_VERSION << std::endl;
	} else {
            retStatus = mainCgem2EvxaLoop(l_switches);
        }

	if (cgemLogPtr != NULL) {
	    fclose(cgemLogPtr);
	    cgemLogPtr = NULL;
	}

#if 0
    if (1 == retStatus)
    {
        CallRestartTester(l_switches.testerName(), l_switches.testHead());
    }
#endif
	
	return retStatus;
}


bool getTesterDirectories(std::string& pwrupDir, std::string& logDir, const std::string& testerName)
{
    pwrupDir = "";
    logDir = "";

    std::string l_base("/opt/ltx/testers/");
    l_base += testerName;
    std::string l_test = l_base + std::string("/pwrup");

    if (0 == access(l_test.c_str(), F_OK)) pwrupDir = l_test;
    else if (getEnvVar("HOME", l_base)) { 
        l_base += std::string("/synchro_sim/") + testerName;
        l_test = l_base + std::string("/pwrup");
        if (0 == access(l_test.c_str(), F_OK)) pwrupDir = l_test;
    }

    if (pwrupDir.length() > 0) logDir = l_base + std::string("/log");

    return (pwrupDir.length() > 0);
}


bool setupRegisterCommands(CcgemInterface& evxaTester)
{
    int arr_size = 1;
    EVX_NOTIFY_COMMANDS cmds[1];
    cmds[0] = EVX_CMD_RECIPE_STATUS;
    evxaTester.registerCommandNotification(arr_size, cmds);
    return true;
}


int mainCgem2EvxaLoop(CcgemEvxaCmdSwitches &argSwitches)
{
    // this is a tester, so perms must be open for everyone.
    mode_t pum = umask(0);

    int retVal = 0;

    try
    {
        std::string l_pwrupDir(""), l_logDir("");

        getTesterDirectories(l_pwrupDir, l_logDir, argSwitches.testerName());

        cgemProvider cgem_loader(l_pwrupDir, l_logDir, argSwitches.testerName());

        if(NULL == cgem_loader.getGEM())
        {
            return -1;
        }

        cgemASSERT_r(cgemCommandProcessor::GetInstancePtr(), 1);

	// Loop here unti restart_tester -k occurs.
	bool l_callRestartTester = false;
	while (1)
	{
	    // Need this bracket so CcgemInterface reconstructs coming back around while loop.
	    {
		//const std::string& strTesterName = argSwitches.testerName();
		fprintf(stdout, "Constructing cgemInterface\n");
		CcgemInterface l_cgem2evxa(argSwitches.testerName(), argSwitches.testHead(), argSwitches.startTester());

		writeToCgemLog("mainCgem2EvxaLoop: Waiting for ActiveTester\n");    
		fprintf(stdout, "Waiting for activeTester\n");
		while (!l_cgem2evxa.activeTester()) {
		    _SLEEP_MSEC_(1000); // get past restart tester
		    fprintf(stdout, "Loop waiting for ActiveTester to be true\n");
		}

		// start cgem server for tester
		l_cgem2evxa.startServerServices(argSwitches.testerName());

		// verify the gem server is running before continuing.
		while (!l_cgem2evxa.isServerReady(argSwitches.testerName())) {
			   _SLEEP_MSEC_(10); // Wait for gem server to be ready
		}

		// Setup Command Notifications
		setupRegisterCommands(l_cgem2evxa);

//        if (l_callRestartTester)
//        {
        // Will do nothing if the tester was not REstarted
		cgemCommandProcessor::GetInstancePtr()->EvtRestartTesterEnd();
//        }

		l_callRestartTester = false;

		cgemCommandProcessor::GetInstancePtr()->tellTheTesterToUpdateStates();

		writeToCgemLog("mainCgem2EvxaLoop: Looping while ActiveTester\n");   
		fprintf(stdout, "looping while ActiveTester\n");
		while (!l_cgem2evxa.isTesterRestart()) 
		{
		    _SLEEP_MSEC_(100); // never ending loop just to watch messages come through the interface.
		    cgem_loader.onTimerLog();
		    cgemCommandProcessor::GetInstancePtr()->onTimerLog();
		    if(1 == cgem_loader.CheckEvents())
		    {
			// If restartTester event occurred then set a flag 
			// so we can perform restart_tester after we shutdown our tester interface.
			fprintf(stdout, "Set l_callRestartTester\n");
			l_callRestartTester = true;
			retVal = 1;
			break;
		    }
		}

		writeToCgemLog("mainCgem2EvxaLoop: Done with ActiveTester exiting\n");
		l_cgem2evxa.stopServer();

		if (l_callRestartTester == true)
		{
		    // shutdown the tsem socket
		    l_cgem2evxa.shutdownTsem122();

		    fprintf(stdout, "Calling CallRestartTester\n");
		    CallRestartTester(argSwitches.testerName(), argSwitches.testHead());

		    // Try to cleanup children if they exist
		    childSigCatcher(0);
		}
	    }

	    // Wait until the tester comes back up before looping back to beginning of while loop.
	    fprintf(stdout, "calling WaitForTesterReady\n");
	    WaitForTesterReady(argSwitches.testerName(), argSwitches.testHead());
	}
    }
    catch(cgem::CGEMErr& e)
    {
        std::cerr << e.what() << std::endl;
    }

    umask(pum); // restore umask
    return retVal;
}


bool CallRestartTester(const std::string& testerName, int headNumber)
{
/*    evxaTester::CevxaTester* evTtester = new evxaTester::CevxaTester(testerName, headNumber);

    evxaTester::ConChangeAPI ccAPI = new evxaTester::ConChangeAPI();
    if(evTtester   &&   evTtester->onChange(evxaTester::ConChangeAPI::getPtr())   &&   evTtester->connect())
    {
        return (EVXA::OK == evTtester->evxaTester()->restartTester(""));
    }
*/
    TesterConnection tester(testerName.c_str());
    tester.clearStatus();
    tester.restartTester("");
    return true;
}

void WaitForTesterReady(const std::string& testerName, int headNumber)
{
    bool done = false;
    while (!done)
    {
	TesterConnection *tester = new TesterConnection(testerName.c_str());
	if (tester)
	{
	    tester->clearStatus();
	    tester->reconnect();
	    int rval = tester->isTesterReady(headNumber); 
	    // fprintf(stdout, "WaitForTesterReady: %d\n", rval);
	    if (rval == 1)
		done = true;
	    else {
		_SLEEP_MSEC_(1000); 
	    } 
	    delete tester;
	} 
    }
}

