#include "userInterface.h"


CuserEvxaInterface::CuserEvxaInterface(void) 
{ 
    commonInit(); 
}

CuserEvxaInterface::CuserEvxaInterface(int argc, char *argv[], char *envp[]) : m_args(argc, argv) 
{ 
    commonInit(); 
}

CuserEvxaInterface::CuserEvxaInterface(const std::string& testerName, bool connect) 
{ 
    commonInit();
    m_args.testerName(testerName);
    m_args.testHead(1);
    if (connect) connectToTester();
}

CuserEvxaInterface::CuserEvxaInterface(const std::string& testerName, unsigned long headNumber, bool connect) 
{
    commonInit();
    m_args.testerName(testerName);
    m_args.testHead(headNumber);
    if (connect) connectToTester();
}

CuserEvxaInterface::~CuserEvxaInterface() 
{
    shutdownTester();
}

void CuserEvxaInterface::commonInit(void) 
{
    m_tester = NULL;
    m_testerRestart = false;
}

evxaTester::CevxaTester* CuserEvxaInterface::GetTesterClass() 
{  
    return m_tester; 
}

bool CuserEvxaInterface::connectToTester(const std::string& testerName, int headNumber, bool start) 
{
    m_args.testerName(testerName);
    m_args.testHead(headNumber);
    return connectToTester(start);
}

bool CuserEvxaInterface::connectToTester(bool start) 
{
    shutdownTester(); // Be on the safe side.
    if (!args().haveTesterName()) return false;
    bool ok = (NULL != (m_tester = new evxaTester::CevxaTester(args().testerName(), args().testHead())));
    if (ok)  ok = m_tester->onChange(evxaTester::ConChangeAPI::getPtr());
    if (ok) ok = m_tester->connect(start);
    return ok;
}

bool CuserEvxaInterface::debug(void) 
{ 
    return args().debug(); 
}
 
bool CuserEvxaInterface::debug(bool b) 
{
    return args().debug(b);
}

bool CuserEvxaInterface::activeTester(void) 
{
    if (NULL != m_tester) return m_tester->haveTestHeadConnection();
    return false;
}

void CuserEvxaInterface::setTesterRestart(bool val)
{
    m_testerRestart = val;
}

bool CuserEvxaInterface::isTesterRestart()
{
    return m_testerRestart;
}

bool CuserEvxaInterface::registerCommandNotification(const int arr_size, const EVX_NOTIFY_COMMANDS evx_cmd[]) 
{
    bool result = false;
    if (m_tester)
    	result = m_tester->registerCommandNotification(arr_size, evx_cmd);
    return result;
}
	
void CuserEvxaInterface::shutdownTester(void) 
{
    if (NULL != m_tester) {
	delete m_tester;
	m_tester = NULL;
    }
}

bool CuserEvxaInterface::getEnvVar(const std::string& token, std::string& value) 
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

bool CuserEvxaInterface::getTesterDirectories(std::string& mainTesterDir, std::string& pwrupDir, std::string& logDir) 
{
    mainTesterDir = "";
    pwrupDir = "";
    logDir = "";

    std::string l_base("/opt/ltx/testers/");
    l_base += args().testerName();
    if (0 != access(l_base.c_str(), F_OK)) {
	if (getEnvVar("HOME", l_base)) { 
	    l_base += std::string("/synchro_sim/") + args().testerName();
	}
    }

    pwrupDir = l_base + std::string("/pwrup");
    if (0 == access(pwrupDir.c_str(), F_OK)) {
	mainTesterDir = l_base;
	logDir = l_base + std::string("/log");
    }
    else pwrupDir = "";

    return (pwrupDir.length() > 0);
}

ProgramControl *CuserEvxaInterface::PgmCtrl()
{	
    if (NULL != m_tester) return m_tester->progCtrl();
    return NULL;
}

void CuserEvxaInterface::dlogChange(const EVX_DLOG_STATE state)
{
   if (debug()) std::cout << "CuserEvxaInterface::dlogChange" << std::endl;
}

void CuserEvxaInterface::expressionChange(const char *expr_obj_name)
{
    if (debug()) std::cout << "CuserEvxaInterface::expressionChange" << std::endl;
}

void CuserEvxaInterface::expressionChange(const char *expr_obj_name, const char *expr_name,
                              const char *expr_value, int site)
{
    if (debug()) std::cout << "CuserEvxaInterface::expressionChange" << std::endl;
}

void CuserEvxaInterface::objectChange(const XClientMessageEvent xmsg)
{
    if (debug()) std::cout << "CuserEvxaInterface::objectChange" << std::endl;
}

void CuserEvxaInterface::programChange(const EVX_PROGRAM_STATE state, const char *text_msg)
{
    if (debug()) std::cout << "CuserEvxaInterface::programChange (state = " << state 
              << ", Message = \"" << text_msg << "\")" << std::endl;


    switch(state)
    {
        case EVX_PROGRAM_LOADING:
            if (debug()) std::cout << "programChange: EVX_PROGRAM_LOADING" << std::endl;
            break;
        case EVX_PROGRAM_LOADED:
            if (debug()) std::cout << "programChange: EVX_PROGRAM_LOADED" << std::endl;
            break;
        case EVX_PROGRAM_START:
            if (debug()) std::cout << "programChange: EVX_PROGRAM_START" << std::endl;
            break;
        case EVX_PROGRAM_RUNNING:
            if (debug()) std::cout << "programChange: EVX_PROGRAM_RUNNING" << std::endl;
            break;
        case EVX_PROGRAM_UNLOADING:
            if (debug()) std::cout << "programChange: EVX_PROGRAM_UNLOADING" << std::endl;
            break;
        case EVX_PROGRAM_UNLOADED:
            if (debug()) std::cout << "programChange: EVX_PROGRAM_UNLOADED" << std::endl;
            break;
        case EVX_PROGRAM_READY:
            if (debug()) std::cout << "programChange: EVX_PROGRAM_READY" << std::endl;
            break;
        default:
            if (debug()) std::cout << "programChange: Not Handled" << std::endl;
    }

}

void CuserEvxaInterface::modVarChange(const int id, char *value)
{
    if (debug()) std::cout << "CuserEvxaInterface::modVarChange" << std::endl;
}


void CuserEvxaInterface::programRunDone(const int array_size,
                            int site[],
                            int serial[],
                            int swbin[],
                            int hwbin[],
                            int pass[],
                            LWORD dsp_status
                            )
{
    if (debug()) std::cout << "CuserEvxaInterface::programRunDone" << std::endl;
}


void CuserEvxaInterface::restartTester(void)
{
    if (debug()) std::cout << "CuserEvxaInterface::restartTester" << std::endl;
    m_testerRestart = true;
}


void CuserEvxaInterface::evtcDisconnected(void)
{
    if (debug()) std::cout << "CuserEvxaInterface::evtcDisconnected" << std::endl;
}

void CuserEvxaInterface::evtcConnected(void)
{
    if (debug()) std::cout << "CuserEvxaInterface::evtcConnected" << std::endl;
}

void CuserEvxaInterface::streamChange(void)
{
    if (debug()) std::cout << "CuserEvxaInterface::streamChange" << std::endl;
}

void CuserEvxaInterface::tcBooting(void)
{
    if (debug()) std::cout << "CuserEvxaInterface::tcBooting" << std::endl;
}

void CuserEvxaInterface::testerReady(void)
{
    if (debug()) std::cout << "CuserEvxaInterface::testerReady" << std::endl;
}

void CuserEvxaInterface::gemRunning(void)
{
    if (debug()) std::cout << "CuserEvxaInterface::gemRunning" << std::endl;
}

void CuserEvxaInterface::alarmChange(const EVX_ALARM_STATE alarm_state, const ALARM_TYPE alarm_type,
                         const long time_occurred, const char *description)
{
    if (debug()) std::cout << "CuserEvxaInterface::alarmChange" << std::endl;
}

void CuserEvxaInterface::testerStateChange(const EVX_TESTER_STATE tester_state)
{
    if (debug()) std::cout << "CuserEvxaInterface::testerStateChange" << std::endl;
}

void CuserEvxaInterface::waferChange(const EVX_WAFER_STATE wafer_state, const char *wafer_id)
{
    if (debug()) std::cout << "CuserEvxaInterface::waferChange" << std::endl;
}

void CuserEvxaInterface::lotChange(const EVX_LOT_STATE lot_state, const char *lot_id)
{
    if (debug()) std::cout << "CuserEvxaInterface::lotChange ( state = " << lot_state
              << ", Lot ID = \"" << lot_id << "\")" << std::endl;
}

void CuserEvxaInterface::EvxioMessage(int responseNeeded, int responseAquired, char *evxio_msg)
{
    if (debug()) std::cout << "CuserEvxaInterface::EvxioMessage" << std::endl;
}

