#include <unistd.h>

#include "CSCOICTesterObjects.h"
#include "CSCOICStateNotification.h"
#include "CSCOICHelper.h"


TesterObjects *TesterObjects::sm_instance = 0;

//---- TestObjects class functions ---------------------------
TesterObjects::TesterObjects() : m_pTester(NULL), m_pThConnection(NULL),
  m_pProgram(NULL), m_pStateNotif(NULL), m_pEvxio(NULL)
{
}


TesterObjects::~TesterObjects()
{
  deleteTesterObjects();
}


/*CreateTesterObjects creates the pointers necessary to communicate with the
  tester.
 */
EVXAStatus TesterObjects::createTesterObjects(const char *testerName, int head)
{
	EVXAStatus status = EVXA::OK;
	//Try to connect to tester up to 10 times, waiting 1 sec in between tries.
	bool bNotConnected = true;
	int SleepCnt = 0;

	while ( bNotConnected && (SleepCnt < 10)) {

		if(CSC::OIC::Helper::type == TestExecUtl) {
			m_pTester = new TesterConnection(testerName);
		}
		status = m_pTester->getStatus();
		if (status != EVXA::OK) {
#ifdef LOG_EVXA
			fprintf(stderr, "Error TesterConnection constructor: %s\n", m_pTester->getStatusBuffer());
#endif
			deleteTesterObjects();
			sleep(1);
			SleepCnt++;
			continue;
		} else {
#ifdef LOG_EVXA
			fprintf(stderr, "TesterConnection constructor OK\n");
			CSC::OIC::Helper::UpdateProgressBar("Connect", "10;");
#endif
		}

		if(CSC::OIC::Helper::type == TestExecUtl) {
			m_pThConnection = new TestheadConnection(testerName, head);
		}

		status = m_pThConnection->getStatus();
		if (status !=  EVXA::OK) {
#ifdef LOG_EVXA
			fprintf(stderr, "ERROR in TestheadConnection constructor:%s\n testerName=%s\n", m_pThConnection->getStatusBuffer(), testerName);
#endif
			deleteTesterObjects();
			sleep(1);
			SleepCnt++;
			continue;
		} else {
#ifdef LOG_EVXA
			fprintf(stderr, "TestheadConnection constructor OK \n");
			CSC::OIC::Helper::UpdateProgressBar("Connect", "20;");
#endif
		}

		m_pProgram = new ProgramControl(*m_pThConnection);
		status = m_pProgram->getStatus();
		if ( status !=  EVXA::OK) {
#ifdef LOG_EVXA
			fprintf(stderr, "ERROR in Program constructor:%s\n", m_pProgram->getStatusBuffer());
#endif
			deleteTesterObjects();
			sleep(1);
			SleepCnt++;
			continue;
		} else {
#ifdef LOG_EVXA
			fprintf(stderr, "Program constructor OK\n");
			CSC::OIC::Helper::UpdateProgressBar("Connect", "40;");
#endif
		}

		m_pStateNotif = new BasicStateNotification(*m_pThConnection);
		status = m_pStateNotif->getStatus();
		if (status !=  EVXA::OK) {
#ifdef LOG_EVXA
			fprintf(stderr, "ERROR in BasicStateNotification constructor:%s\n",
					m_pStateNotif->getStatusBuffer());
#endif
			deleteTesterObjects();
			sleep(1);
			SleepCnt++;
			continue;
		}

		CSC::OIC::Helper::UpdateProgressBar("Connect", "60;");

		char testerName_nC[1024];
		if (testerName != NULL)
			strcpy(testerName_nC, testerName);

		m_pEvxio = new BasicEvxioStreamClient(testerName_nC, head);
		status = m_pEvxio->getStatus();
		if ( status != EVXA::OK) {
#ifdef LOG_EVXA
			fprintf(stderr, "ERROR in EvxioStreamClient constructor: %s", m_pEvxio->getStatusBuffer());
#endif
			deleteTesterObjects();
			sleep(1);
			SleepCnt++;
			continue;
		}

		CSC::OIC::Helper::UpdateProgressBar("Connect", "80;");

		//int pid = getpid();
		//sprintf(client_name, "client_%d", pid);
		strcpy(client_name, "DataViewerDefault");
		EV_IO_TYPE io_type = EV_IO_TYPE_DATAVIEWER;
		status = m_pEvxio->ConnectEvxioStreams(m_pThConnection, client_name, io_type);
		if ( status  != EVXA::OK) {
#ifdef LOG_EVXA
			fprintf(stderr, "ERROR Connecting to evxio: %s\n", m_pEvxio->getStatusBuffer());
#endif
			deleteTesterObjects();
			sleep(1);
			SleepCnt++;
			continue;
		}

		CSC::OIC::Helper::UpdateProgressBar("Connect", "80;");

		status = m_pEvxio->ConnectEvxioError();
		if ( status  != EVXA::OK) {
#ifdef LOG_EVXA
			fprintf(stderr, "ERROR Connecting to evxio errors: %s\n", m_pEvxio->getStatusBuffer());
#endif
			deleteTesterObjects();
			sleep(1);
			SleepCnt++;
			continue;
		}
		else
			bNotConnected = false;

		CSC::OIC::Helper::UpdateProgressBar("Connect", "90;");

		if(CSC::OIC::Helper::type == TestExecUtl) {
			CSC::OIC::Helper::SetAllStreams();
		}

		sleep(1);
		SleepCnt ++;
	}
	if (SleepCnt == 10)
		return status;

	CSC::OIC::Helper::UpdateProgressBar("Connect", "100;");

	return EVXA::OK;

}

//-----------------------------------------------------------------------------
void TesterObjects::unload() 
{
    if (sm_instance == 0)
    {
	return;
    }
    sm_instance->deleteTesterObjects();
    delete sm_instance;
    sm_instance = 0;
    SNWaitObject::GetInstance().ExitNotificationEarly();
}

//-----------------------------------------------------------------------------
/* DeleteTesterObjects is called when a connection is broken.
*/
void TesterObjects::deleteTesterObjects()
{
	if (m_pTester != NULL) {
		delete m_pTester;
		m_pTester = NULL;
	}
	if (m_pThConnection != NULL) {
		delete m_pThConnection;
		m_pThConnection = NULL;
	}
	if (m_pProgram != NULL) {
		delete m_pProgram;
		m_pProgram = NULL;
	}
	if (m_pStateNotif != NULL) {
		delete m_pStateNotif;
		m_pStateNotif = NULL;
	}
	if (m_pEvxio != NULL) {
		delete m_pEvxio;
		m_pEvxio = NULL;
	}

}




SNWaitObject::SNWaitObject()
    : m_taskComplete(true)
    , m_currentState(MAX_EVX_STATE)
    , m_currentMinorState(MAX_EVX_PROGRAM_STATE)
{
}

SNWaitObject & SNWaitObject::GetInstance()
{
    static SNWaitObject * instance = new SNWaitObject();
    return *instance;
}

void SNWaitObject::ExitNotificationEarly()
{
    if(m_taskComplete == true) return;
    m_taskComplete = true;
    m_wakeUp.notify_all();
}


void SNWaitObject::setupProgramNotification(std::vector<EVX_PROGRAM_STATE> const & wait_program_states)
{
    if (m_taskComplete == false)
	throw std::runtime_error("Already waiting for another state");

    if (wait_program_states.empty()) return;

    m_currentProgramStateArray = wait_program_states;
    m_currentState = EVX_PROGRAM_CHANGE;
    m_taskComplete = false;
}

void SNWaitObject::waitForNotification()
{
    // lock the block and wait for the signal from the other thread.
    std::unique_lock<std::mutex> lck(m_condMutex);
    
    // We need a while loop just in case the wait has a spurrious
    // return (which may occur according to the manual).
    while (m_taskComplete == false) 
    {
	// Wait for something to happen.
	m_wakeUp.wait(lck);
    }
}

void SNWaitObject::sendNotificationComplete(unsigned int wait_state, unsigned int wait_minor_state)
{
    if ((MAX_EVX_STATE == m_currentState) && (MAX_EVX_PROGRAM_STATE == m_currentMinorState))
	return;

    int arrsize = m_currentProgramStateArray.size();
    bool foundNotification = false;
    if ((EVX_PROGRAM_CHANGE == wait_state) && (arrsize > 0)) 
    {
	for (int ii=0; ii<arrsize; ii++) 
	{
	    if (m_currentProgramStateArray[ii] == wait_minor_state) 
	    {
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
	std::unique_lock<std::mutex> lck(m_condMutex);

	// reset currentState since we are handling it.
	m_currentState = MAX_EVX_STATE;
	m_currentMinorState = MAX_EVX_PROGRAM_STATE;
	m_currentProgramStateArray.clear();
	m_taskComplete = true;
	m_wakeUp.notify_all();
    }
}
