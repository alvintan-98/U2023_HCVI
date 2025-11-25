#include "faproc.h"

#include <evxa/EVXA.hxx>

#include <evxa/TesterConnection.hxx>
#include <evxa/TestheadConnection.hxx>
#include <evxa/ProgramControl.hxx>

#include <evxa/StateNotification.hxx>
#include <evxa/EvxioStreamsClient.hxx>

#include "testerInterface.h"
#include "testHeadInterface.h"


CfaTestHead::CfaTestHead(CfaTester& theTester, TestheadConnection& whichHead, long headID) :
		TestheadConnection(whichHead),
		ProgramControl(whichHead),
		StateNotification(whichHead),
		EvxioStreamsClient((char *)whichHead.getName(), whichHead.getHead()),
		m_theTester(theTester),
		m_whichHead(whichHead)
{
	m_headID = headID;

    m_programLoaded = false;
    m_inReset = false; 
    m_inTest = false;

	m_sigIntsNotificationThread.setCallback(this);
	m_sigIntsNotificationThread.setUserData(SIGINTS);

	m_stateNotificationThread.setCallback(this);
	m_stateNotificationThread.setUserData(STATE);

	m_evxioNotificationThread.setCallback(this);
	m_evxioNotificationThread.setUserData(EVXIO);

	m_stdinNotificationThread.setCallback(this);
	m_stdinNotificationThread.setUserData(STDIN);

}


CfaTestHead::~CfaTestHead()
{
	m_sigIntsNotificationThread.stop();
	m_stateNotificationThread.stop();
	m_evxioNotificationThread.stop();
	m_stdinNotificationThread.stop();
}


// This will decide which of the notification threads is running and split off to it.
bool CfaTestHead::run(long userID, void *pUserData) {
	bool ok = true;

	while (!stopRequested()) {
		switch (userID) {
		case STATE: ok = doMonitorStates();
			break;
		case EVXIO: ok = doMonitorEvxio();
			break;
		case STDIN: ok = doMonitorStdio();
			break;
		case SIGINTS: ok = doMonitorSignalInterupts();
			break;
		}
		if (!ok) return true; // Normal cleanup, may happen if something like ctrl-c or quit is monitored.
	}

	return true; // Terminates thread, need to add logic later.
}

bool CfaTestHead::doMonitorSignalInterupts(void)
{
	m_theTester.debugOut("CfaTestHead::doMonitorSignalInterupts", true);
	return true;
}

bool CfaTestHead::doMonitorStates(void)
{
	// All monitors run on 40ms timeouts, this allows us to check if stopRequested() was activated.
	// 40ms is choosen as it is above the minimum sleep time for process switching.

	struct timespec tv;
	tv.tv_sec = 0;
	tv.tv_nsec = 40000000; // 40ms

	fd_set l_watchFd;

	FD_ZERO(&l_watchFd);
	FD_SET( StateNotification::getSocketId(), &l_watchFd);

	// will use sigmask later.
	if (1 == pselect((1+StateNotification::getSocketId()), &l_watchFd, NULL, NULL, &tv, NULL)) {
		if (EVXA::OK != StateNotification::respond(StateNotification::getSocketId())) {
			// m_testerReconnect = true; // Figure out how to handle this later.
			return false; // Terminates thread.
		}
	}

	return true; // allows test for stopRequested.
}

bool CfaTestHead::doMonitorEvxio(void)
{
	// All monitors run on 40ms timeouts, this allows us to check if stopRequested() was activated.
	// 40ms is choosen as it is above the minimum sleep time for process switching.

	static bool first = true;

	if (first) {
		m_theTester.debugOut("evxio start", true);
		first = false;
	}
	struct timespec tv;
	tv.tv_sec = 0;
	tv.tv_nsec = 40000000; // 40ms

	fd_set l_watchFd;

	FD_ZERO(&l_watchFd);
	FD_SET( EvxioStreamsClient::getEvxioSocketId(), &l_watchFd);

	// will use sigmask later.
	if (1 == pselect((1+EvxioStreamsClient::getEvxioSocketId()), &l_watchFd, NULL, NULL, &tv, NULL)) {
		if (EVXA::OK != EvxioStreamsClient::streamsRespond()) {
			// m_testerReconnect = true; // Figure out how to handle this later.
			return false; // Terminates thread.
		}
	}

	return true; // allows test for stopRequested.
}

bool CfaTestHead::doMonitorStdio(void)
{
	m_theTester.debugOut("CfaTestHead::doMonitorStdio", true);
	return true;
}

bool CfaTestHead::startMonitor(bool stateMonitor, bool evxioMonitor, bool stdinMonitor)
{
	bool ok = true;


//	if (!m_sigIntsNotificationThread.running()) m_sigIntsNotificationThread.start();
//	 m_sigIntsNotificationThread.start();
	if (stateMonitor) ok &= m_stateNotificationThread.start();

	if (evxioMonitor)  {
		// Start the evxio streams before the thread.
		char name[256];
		sprintf(name, "client_%d", getpid());
		if (EVXA::OK == EvxioStreamsClient::ConnectEvxioStreams(&m_whichHead, name)) {
			ok &= (EVXA:: OK == EvxioStreamsClient::setStreams(&m_whichHead, STDOUT | BOOTUP_MSG | STDERR | SUM | TRACE) );
			ok &= m_evxioNotificationThread.start();
		}
	}
	if (stdinMonitor)  ok &= m_stdinNotificationThread.start();

	return true;
}

bool CfaTestHead::load(const std::string& whichProgram, bool wait, bool display) 
{
	return (EVXA::OK == ProgramControl::load(whichProgram.c_str(), (wait ? EVXA::WAIT : EVXA::NO_WAIT), (display ? EVXA::DISPLAY : EVXA::NO_DISPLAY)));
}

bool CfaTestHead::getProgramPath(std::string& whichProgram) 
{
	const char *l_str = ProgramControl::getProgramPath();
	if (NULL == l_str) return false;
	whichProgram = l_str;

	return true;
}

bool CfaTestHead::getStartTime(std::string& startTime) 
{
	// Note, we could use ProgramControl::getStartTime() or TestheadConnection::getStartTime() here,
	// using program for now until the difference, if any is resolved.
	const char *l_str = ProgramControl::getStartTime();
	if (NULL == l_str) return false;
	startTime = l_str;

	return true;
}

bool CfaTestHead::getDisplay(std::string& display)
{
	// Note, we could use ProgramControl::getDisplay() or TestheadConnection::getDisplay() here,
	// using Testhead for now until the difference, if any is resolved.
	// It is believed that a test head could be active without a program, so that display
	// value should take prioriy.
	// 
	const char *l_str = TestheadConnection::getDisplay();
	if (NULL == l_str) return false;
	display = l_str;

	return true;
}

bool CfaTestHead::getNicLtxHome(std::string& nic)
{
	const char *l_str = TestheadConnection::getNicLtxhome();
	if (NULL == l_str) return false;
	nic = l_str;

	return true;
}

////////////////////////// Evxio Notifications
//
//
//
void CfaTestHead::EvxioMessage(int responseNeeded, int responseAquired, char *evxio_msg)
{
	std::cerr << "EVXIO Stream: " << (NULL == evxio_msg ? "<none>" : evxio_msg) << " (" << responseNeeded << "/" << responseAquired << ")" << std::endl;
}

////////////////////////// State Notifications
//
//
//

void CfaTestHead::dlogChange(const EVX_DLOG_STATE state)
{
	m_theTester.debugOut("CfaTestHead::dlogChange: ") << state << std::endl;
}

void CfaTestHead::expressionChange(const char *expr_obj_name)
{
	m_theTester.debugOut("CfaTestHead::expressionChange: ") << expr_obj_name << std::endl;
}

void CfaTestHead::expressionChange(const char *expr_obj_name, const char *expr_name,
					  const char *expr_value, int site)
{
	m_theTester.debugOut("CfaTestHead::expressionChange: ") << expr_obj_name << ", " << expr_name << ", " << expr_value << ", " << site << std::endl;
}

//void CfaTestHead::objectChange(const XClientMessageEvent xmsg)
//{
//	m_theTester.debugOut("CfaTestHead::objectChange", true);
//	std::cerr << "CfaTestHead::objectChange" << std::endl;
//}

void CfaTestHead::programChange(const EVX_PROGRAM_STATE prog_state, const char *text_message)
{



    if ((EVX_PROGRAM_LOADED == prog_state) || (EVX_PROGRAM_ROBOT_CHANGE == prog_state)) {
        m_programLoaded = true;
        m_inReset = false; 
        m_inTest = false;

        // Lets see if we can get some further information:
        std::string activeObj = getActiveExtInterfaceObject();
		if (activeObj.length() > 0) {
			std::string whichRobot = getRobotEquipFromObject(activeObj);
			if (whichRobot.length() > 0) {
				if (m_theTester.selectCuriEquipment(whichRobot)) {
					// Select will fail if we are not the faProc server, so 
					// we can just just the select function to see if we should do something.
					std::vector<std::string> tokens, values;
					getRobotOptionsFromObject(activeObj, tokens, values);
					if (tokens.size() == values.size()) {
						for (size_t idx = 0; idx < tokens.size(); idx++) {
							std::string newToken = whichRobot + std::string(":") + tokens[idx];
							m_theTester.m_curi->set(newToken, values[idx]);
						}
					}
				}
			}
		}
	}

    else if (EVX_PROGRAM_START == prog_state) {
        m_inReset = false; // if we missed the reset clear, we can still clear here as start implies reset is cleared
        m_inTest = true;
    }
    else if (EVX_PROGRAM_RESET_DONE == prog_state) {
//	m_theTester.debugOut("Reset Complete", true);
        m_inReset = false;
        m_inTest = false;
    }
    else if (EVX_PROGRAM_RUNNING == prog_state) {
    }
    else if (EVX_PROGRAM_READY == prog_state) {
        m_inTest = false;
    }
    else if (EVX_PROGRAM_RESET == prog_state) {
//	m_theTester.debugOut("In Reset", true);
        m_inReset = true;
    }
    else if (EVX_PROGRAM_UNLOADING == prog_state) {
        m_programLoaded = false;
        m_inReset = false;
        m_inTest = false;
    }
    else if (EVX_PROGRAM_RESOLVING == prog_state) {
    }
    else if (EVX_PROGRAM_PATLOADING == prog_state) {
    }
    else if (EVX_PROGRAM_LOAD_CONT == prog_state) {
        // Need to trigger learn bin names from this state.
    }
    else {
	m_theTester.debugOut("CfaTestHead::programChange: ").width(40);
        //    const char *stat = StateNotification::getStatusBuffer();
        m_theTester.debugOut((NULL == getProgramStateName(prog_state) ? "<unknown state>" : getProgramStateName(prog_state))) << "   ";
	m_theTester.debugOut((text_message == NULL ? "<none>" : text_message), true);
    }
}

void CfaTestHead::modVarChange(const int id, char *value)
{
	m_theTester.debugOut("CfaTestHead::modVarChange: ") << id << ", " << value << std::endl;
}

void CfaTestHead::programRunDone(const int array_size, int site[], int serial[], int sw_bin[],
	int hw_bin[], int pass[], unsigned long dsp_status)
{
	m_theTester.programRunDone(m_headID, array_size, site, serial, sw_bin, hw_bin, pass, dsp_status);

	if (NULL != site)   { delete []site;   site = NULL;   }
	if (NULL != serial) { delete []serial; serial = NULL; }
	if (NULL != sw_bin) { delete []sw_bin; sw_bin = NULL; }
	if (NULL != hw_bin) { delete []hw_bin; hw_bin = NULL; }
	if (NULL != pass)   { delete []pass;   pass = NULL;   }

}

void CfaTestHead::restartTester(void)
{
	m_theTester.debugOut("CfaTestHead::modVarChange", true);
	// Stop any further listening.
	m_sigIntsNotificationThread.stop();
	m_stateNotificationThread.stop();
	m_evxioNotificationThread.stop();
	m_stdinNotificationThread.stop();

 // AGILLIGA:- Fix with new CfaTester access later:	m_shutdownStack.push((unsigned long)getHead());
	m_theTester.notifyShutdownTestHead((unsigned long)getHead());
}

void CfaTestHead::evtcDisconnected(void)
{
	m_theTester.debugOut("CfaTestHead::evtcDisconnected", true);
}

void CfaTestHead::evtcConnected(void)
{
	m_theTester.debugOut("CfaTestHead::evtcConnected", true);
}

void CfaTestHead::streamChange(void)	
{
	m_theTester.debugOut("CfaTestHead::streamChange", true);
}

void CfaTestHead::tcBooting(void)
{
	m_theTester.debugOut("CfaTestHead::tcBooting", true);
}

void CfaTestHead::testerReady(void)
{
	m_theTester.debugOut("CfaTestHead::testerReady", true);
}

void CfaTestHead::gemRunning(void)
{
	m_theTester.debugOut("CfaTestHead::gemRunning", true);
}

void CfaTestHead::alarmChange(const EVX_ALARM_STATE alarm_state, const ALARM_TYPE alarm_type,
				 const long time_occurred, const char *description)
{
	// I have not found a way to get the text of the alarm that is displayed in the ErrorTool,
	// will review again later, for now just pass to CURI as needed.
	m_theTester.debugOut("CfaTestHead::alarmChange: ") << (alarm_state ? "CLEAR " : "SET   ");
	m_theTester.debugOut("").width(20);
	m_theTester.debugOut((NULL == get_alarm_description(alarm_type) ? "<Unknown Alarm>" : get_alarm_description(alarm_type)));
	m_theTester.debugOut("  ") << (NULL == description ? "" : description) << " (" << time_occurred << ")" << std::endl; 
        // const char *stat = StateNotification::getStatusBuffer();
	// std::cerr <<  " =(" << (NULL == stat ? "<>" : stat) << ")=" << std::endl;
//	m_theTester.curiInterface().alarm();
}

void CfaTestHead::testerStateChange(const EVX_TESTER_STATE tester_state)
{
	m_theTester.debugOut("CfaTestHead::testerStateChange: ") << tester_state << std::endl;
}

void CfaTestHead::waferChange(const EVX_WAFER_STATE wafer_state, const char *wafer_id)
{
	m_theTester.debugOut("CfaTestHead::waferChange: ") << wafer_state << ", " << wafer_id << std::endl;
}

void CfaTestHead::lotChange(const EVX_LOT_STATE lot_state, const char *lot_id)
{
	m_theTester.debugOut("CfaTestHead::lotChange: ") << lot_state << ", " << lot_id << std::endl;
}



