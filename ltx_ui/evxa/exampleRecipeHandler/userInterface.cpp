#include "userInterface.h"
#include <sstream> 
#include <string>

bool g_bDisableRobot = false;

struct CMutexLock
{
    CMutexLock(pthread_mutex_t & mutex) : m_mutex(mutex)
    {
        pthread_mutex_lock(&m_mutex);
    }
    ~CMutexLock()
    {
        pthread_mutex_unlock(&m_mutex);
    }
    pthread_mutex_t & m_mutex;
};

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

CuserEvxaInterface::CuserEvxaInterface(const std::string& testerName, FA_ULONG headNumber, bool connect) 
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

evxaTester::CevxaTester* CuserEvxaInterface::GetTesterClass() 
{  
    return m_tester; 
}

bool CuserEvxaInterface::connectToTester(const std::string& testerName, int headNumber) 
{
    m_args.testerName(testerName);
    m_args.testHead(headNumber);
    return connectToTester();
}

bool CuserEvxaInterface::connectToTester(void) 
{
    shutdownTester(); // Be on the safe side.
    if (!args().haveTesterName()) return false;
    bool ok = (NULL != (m_tester = new evxaTester::CevxaTester(args().testerName(), args().testHead())));
    if (ok) ok = m_tester->onChange(evxaTester::ConChangeAPI::getPtr());
    if (ok) ok = m_tester->connect();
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

/* registerCommandNotification: see the Unison Help "Factory Automation" section on the CommandNotification class
 * for more information on this method
 */
bool CuserEvxaInterface::registerCommandNotification(const int arr_size, const EVX_NOTIFY_COMMANDS evx_cmd[]) 
{
    bool result = false;
    if (m_tester)
    	result = m_tester->registerCommandNotification(arr_size, evx_cmd);
    return result;
}

/* getRecipeParseStatusName: see the Unison Help "Factory Automation" section on the CommandNotification class
 * for more information on this method
 */
const char* CuserEvxaInterface::getRecipeParseStatusName(EVX_RECIPE_PARSE_STATUS state)	
{
    if (m_tester)
	return m_tester->getRecipeParseStatusName(state);
    else
	return "";
}

void CuserEvxaInterface::shutdownTester(void) 
{
    // In case we're waiting for a thread to complete.
    if (m_currentState != MAX_EVX_STATE) {
        m_goAway = true;
        pthread_cond_signal(&m_wakeUp);
    }

    if (NULL != m_tester) {
	delete m_tester;
	m_tester = NULL;
    }
}

void CuserEvxaInterface::commonInit() 
{
    m_testerRestart = false;
    m_currentState = MAX_EVX_STATE;
    m_currentMinorState = MAX_EVX_PROGRAM_STATE;
    m_currentProgramStateArray.clear();
    m_tester = NULL;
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

    ProgramControl *pgm = PgmCtrl();

    switch(state)
    {
    case EVX_PROGRAM_LOADING:
        if (debug()) std::cout << "programChange: EVX_PROGRAM_LOADING" << std::endl;
        break;
    case EVX_PROGRAM_LOAD_FAILED:
        {
            if (debug()) std::cout << "programChange: EVX_PROGRAM_LOAD_FAILED" << std::endl;
        }
        break;
    case EVX_PROGRAM_LOADED:
        {
            if (debug()) std::cout << "programChange: EVX_PROGRAM_LOADED" << std::endl;
        }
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
        {
            if (debug()) std::cout << "programChange: EVX_PROGRAM_UNLOADED" << std::endl;
	    // If the program was unloaded and not by xtrf then unblock the robots.
            std::string blockVal("");
            pgm->faprocGet("FaprocBlockRobot", blockVal);
            if (blockVal.compare("true") == 0) {
                if (debug()) std::cout << "programChange: EVX_PROGRAM_UNLOADED UnblockRobot" << std::endl;
                EVXAStatus status = pgm->UnblockRobot();
                if (status != EVXA::OK)
                    fprintf(stdout, "Error PROGRAM_UNLAODED UnblockRobot(): status:%d %s\n", status, pgm->getStatusBuffer());
            }
        }
        break;
    case EVX_PROGRAM_ABORT_LOAD:
        if (debug()) std::cout << "programChange: EVX_PROGRAM_ABORT_LOAD" << std::endl;
        break;
    case EVX_PROGRAM_READY:
        if (debug()) std::cout << "programChange: EVX_PROGRAM_READY" << std::endl;
        break;
    default:
        if (debug()) std::cout << "programChange: Not Handled" << state << std::endl;
        break;
    }

    // tell the recipe thread we got the notification.
    sendNotificationComplete(EVX_PROGRAM_CHANGE, state);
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

    if (g_bDisableRobot)
    {
        // stop robot
        PgmCtrl()->BlockRobot();
        g_bDisableRobot = false;
    }

}

void CuserEvxaInterface::setTesterRestart(bool val)
{
    m_testerRestart = val;
}

bool CuserEvxaInterface::isTesterRestart()
{
    return m_testerRestart;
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
                         const FA_LONG time_occurred, const char *description)
{
    if (debug()) std::cout << "CuserEvxaInterface::alarmChange" << std::endl;
}

void CuserEvxaInterface::testerStateChange(const EVX_TESTER_STATE tester_state)
{
    if (debug()) std::cout << "CuserEvxaInterface::testerStateChange" << std::endl;
    ProgramControl *pgm = PgmCtrl();
    if (NULL == pgm) {
	fprintf(stdout, "Error testerStateChange: no ProgramControl\n");
	return;
    }
    EVXAStatus status = EVXA::OK;
    switch (tester_state) {
    case EVX_TESTER_PAUSED:
        g_bDisableRobot = true;
        fprintf(stdout, "TESTER PAUSED when program is running. robot will stop after EOT.\n");
        if (!pgm->isProgramRunning())
        { 
            fprintf(stdout, "TESTER PAUSED when program is not running. robot is stopped instantly.\n");
            status = pgm->BlockRobot();
            g_bDisableRobot = false;
        }
	break;
    case EVX_TESTER_RESUMED:
        status = pgm->UnblockRobot();
        fprintf(stdout, "TESTER RESUMED. robot is activated instantly.\n");
        g_bDisableRobot = false;
	break;
    default:
	break;
    }
    if (status != EVXA::OK)
	fprintf(stdout, "Error testerStateChange: status:%d %s\n", status, pgm->getStatusBuffer());
}

void CuserEvxaInterface::waferChange(const EVX_WAFER_STATE wafer_state, const char *wafer_id)
{
    if (debug()) std::cout << "CuserEvxaInterface::waferChange" << std::endl;
 
   // tell the recipe thread we got the notification.
    sendNotificationComplete(EVX_WAFER_CHANGE, wafer_state);	    
}

void CuserEvxaInterface::lotChange(const EVX_LOT_STATE lot_state, const char *lot_id)
{
    if (debug()) std::cout << "CuserEvxaInterface::lotChange ( state = " << lot_state
              << ", Lot ID = \"" << lot_id << "\")" << std::endl;

    // tell the recipe thread we got the notification.
    sendNotificationComplete(EVX_LOT_CHANGE, lot_state);	    

}

void CuserEvxaInterface::EvxioMessage(int responseNeeded, int responseAquired, char *evxio_msg)
{
    if (debug()) std::cout << "CuserEvxaInterface::EvxioMessage" << std::endl;
}

/* RecipeDecodeAvailable: see the Unison Help "Factory Automation" section on the CommandNotification class
 * for more information on this method
 */
void CuserEvxaInterface::RecipeDecodeAvailable(const char *recipe_text, bool &result)
{
    // This is to tell the system this can parse the recipe_text.
    if (debug()) std::cout << "CuserEvxaInterface::RecipeDecodeAvailable: " << std::endl;
    result = true;
}

/* RecipeDecode: see the Unison Help "Factory Automation" section on the CommandNotification class
 * for more information on this method
 */
void CuserEvxaInterface::RecipeDecode(const char *recipe_text)
{
// This is actually doing the parsing.
    // need to send notifyRecipeStatus for BEGIN and for COMPLETE/FAIL (needed with SECS-GEM).
    PgmCtrl()->clearStatus();
    PgmCtrl()->notifyRecipeStatus(EVX_RECIPE_PARSE_BEGIN);
    static bool result(false);
    if (debug()) std::cout << "CuserEvxaInterface::RecipeDecode: " << std::endl;
    sendRecipeResultStatus(result);  // parsing failed so just send the result back to SECS-GEM.
    result = !result;
}



//--------------------------------------------------------------------
/*    sendRecipeResultStatus: required for operation with SECS-GEM
 *                            optional otherwise
 */
void CuserEvxaInterface::sendRecipeResultStatus(bool result)
{
    if (debug()) fprintf(stdout, "sendRecipeResultStatus\n");
    ProgramControl *pgm = PgmCtrl();
    if (NULL == pgm) {
        fprintf(stdout, "Error sendRecipeResultStatus: no ProgramControl\n");
        return;
    }
    EVXAStatus status(pgm->getStatus());
    if (debug()) fprintf(stdout, "sendRecipeResultStatus %s\n", getRecipeParseStatusName((status == EVXA::OK) ? EVX_RECIPE_PARSE_COMPLETE : EVX_RECIPE_PARSE_FAIL));
    if (result) {
        if (debug()) fprintf(stdout, "sendRecipeResultStatus EVX_RECIPE_PARSE_COMPLETE\n");
        status = pgm->notifyRecipeStatus(EVX_RECIPE_PARSE_COMPLETE);
    }
    else {
        if (debug()) fprintf(stdout, "sendRecipeResultStatus EVX_RECIPE_PARSE_FAIL\n");
        status = pgm->notifyRecipeStatus(EVX_RECIPE_PARSE_FAIL);
    }
    if (status != EVXA::OK) {
        fprintf(stdout, "Error notifyRecipeStatus: status:%d %s\n", status, pgm->getStatusBuffer());
    }
}

//--------------------------------------------------------------------
/* This function will send end of lot to the tester if enabled 
*/
bool CuserEvxaInterface::sendStartOfLot()
{
    if (debug()) fprintf(stdout, "sendStartOfLot\n");

    ProgramControl *pgm = PgmCtrl();
    if (NULL == pgm) {
	fprintf(stdout, "Error sendStartOfLot: no ProgramControl\n");
	return false;
    }

    bool result = true;
    setupWaitForNotification(EVX_LOT_CHANGE, EVX_LOT_START);	    
    EVXAStatus status = pgm->setStartOfLot();
    if (status != EVXA::OK) {
        fprintf(stdout, "Error sendStartOfLot setStartOfLot failed: %s\n", pgm->getStatusBuffer());
        result = false;
    }
    return result;
}

//--------------------------------------------------------------------
/* This function will send end of lot to the tester if enabled 
*/
bool CuserEvxaInterface::sendEndOfLot()
{
    if (debug()) fprintf(stdout, "sendEndOfLot\n");

    ProgramControl *pgm = PgmCtrl();
    if (NULL == pgm) {
	fprintf(stdout, "Error sendEndOfLot: no ProgramControl\n");
	return false;
    }

    bool result = true;
    setupWaitForNotification(EVX_LOT_CHANGE, EVX_LOT_END);	    
    EVXAStatus status = pgm->setEndOfLot(true);  // true is to send final summary.
    if (status != EVXA::OK) {
        fprintf(stdout, "Error sendEndOfLot setEndOfLot failed: %s\n", pgm->getStatusBuffer());
        result = false;
    }
    if (status == EVXA::OK) status = pgm->setLotInformation(EVX_LotNextSerial, "1"); // reset the serial number to 1.
    if (status != EVXA::OK) {
        fprintf(stdout, "Error sendEndOfLot setLotINformation failed: %s\n", pgm->getStatusBuffer());
    }
    return result;
}

//--------------------------------------------------------------------
/* This function will send end of wafer to the tester if enabled 
*/
bool CuserEvxaInterface::sendStartOfWafer()
{
    if (debug()) fprintf(stdout, "sendStartOfWafer\n");

    ProgramControl *pgm = PgmCtrl();
    if (NULL == pgm) {
	fprintf(stdout, "Error sendStartOfWafer: no ProgramControl\n");
	return false;
    }

    bool result = true;
    setupWaitForNotification(EVX_WAFER_CHANGE, EVX_WAFER_START);	    
    EVXAStatus status = pgm->setStartOfWafer();  
    if (status != EVXA::OK) {
        fprintf(stdout, "Error sendStartOfWafer setStartOfWafer failed: %s\n", pgm->getStatusBuffer());
        result = false;
    }
    return result;
}

//--------------------------------------------------------------------
/* This function will send end of wafer to the tester if enabled 
*/
bool CuserEvxaInterface::sendEndOfWafer()
{
    if (debug()) fprintf(stdout, "sendEndOfWafer\n");

    return true;
}

//--------------------------------------------------------------------
/* setupWaitForNotification will setup a condition variable
and wait for the StateNotification to occur before continuing.
This is so we can serialize events so the RecipeDecodeResult will
be the last thing sent to cgem.
*/ 
void CuserEvxaInterface::setupWaitForNotification(FA_ULONG wait_state, FA_ULONG wait_minor_state)
{
    // initialize the condition we are waiting for
    m_currentState = wait_state;
    m_currentMinorState = wait_minor_state;
    m_taskComplete = false;
    m_goAway = false;
    pthread_cond_init(&m_wakeUp, 0);
    pthread_mutex_init(&m_condMutex, 0);
}

/* setupProgramNotification will setup a condition variable
and wait for the StateNotification to occur before continuing.
This version will take an arry of EVX_PROGRAM_STATE so we can 
wait for 1 of several different states.
The array must end with MAX_EVX_PROGRAM_STATE
*/ 
void CuserEvxaInterface::setupProgramNotification(EVX_PROGRAM_STATE *wait_program_states)
{
    if (wait_program_states == NULL) return;

    m_currentProgramStateArray.clear();
    for (int ii = 0; (wait_program_states[ii] != MAX_EVX_PROGRAM_STATE); ii++) {
        m_currentProgramStateArray.push_back(wait_program_states[ii]);
    }
    m_currentState = EVX_PROGRAM_CHANGE;
    m_taskComplete = false;
    m_goAway = false;
    pthread_cond_init(&m_wakeUp, 0);
    pthread_mutex_init(&m_condMutex, 0);
}

//--------------------------------------------------------------------
/* sendWaitForNotification will set the condtion variable to contiue 
if the given wait_state and wait_program_wait state match
what was given from setup.
*/ 
void CuserEvxaInterface::sendNotificationComplete(FA_ULONG wait_state, FA_ULONG wait_minor_state)
{
    if ((MAX_EVX_STATE == m_currentState) && (MAX_EVX_PROGRAM_STATE == m_currentMinorState))
        return;

    int arrsize = m_currentProgramStateArray.size();
    bool foundNotification = false;
    if ((EVX_PROGRAM_CHANGE == wait_state) && (arrsize > 0)) {
        for (int ii=0; ii<arrsize; ii++) {
            if (m_currentProgramStateArray[ii] == wait_minor_state) {
                foundNotification = true;
                break;
            }
        }
    }
    else if ((wait_state == m_currentState) && (wait_minor_state == m_currentMinorState))
    {
        foundNotification = true;
    }

    if (foundNotification == true)
    {
        // fprintf(stdout, "Handle sendNotificationComplete: current %ld %ld %d passed_in: %ld %ld\n", 
        // m_currentState, m_currentMinorState, arrsize, wait_state, wait_minor_state);
        // lock the block and wait to reach pthread_cond_wait from main thread.
        CMutexLock mtx(m_condMutex);

        // reset currentState since we are handling it.
        m_currentState = MAX_EVX_STATE;
        m_currentMinorState = MAX_EVX_PROGRAM_STATE;
        m_currentProgramStateArray.clear();
        m_taskComplete = true;
        pthread_cond_signal(&m_wakeUp);
    }
}

//--------------------------------------------------------------------
/* waitForNotification will wait for the condition variable to be set 
from the StateNotification.
*/
void CuserEvxaInterface::waitForNotification()
{
    // lock the block and wait for the signal from the other thread.
    CMutexLock mtx(m_condMutex);

    // We need a while loop just in case the wait has a spurrious
    // return (which may occur according to the manual).
    while (m_taskComplete == false) {
        // Are we done yet?
        if (m_goAway)
            return;  // get out of here is shutting down.

        // Wait for something to happen.
        pthread_cond_wait(&m_wakeUp, &m_condMutex);
    }
}

//------------------------------------------------------------
/* initRecipeHandler : called from clientDemo.cpp
 *                     before starting thread
 */
void CuserEvxaInterface::initRecipeHandler()
{
    if (debug()) fprintf(stdout, "initRecipeHandler\n");
}
