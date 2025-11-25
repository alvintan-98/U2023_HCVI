#include <cmos_curi_platform.h>
#include <cmos_curi_types.h>
#include <cmos_PrecisionTimer.h>

#ifdef MX_CTRL_AS_LIBRARY
#include <cmos_curi_communications.h>
#else
#define CMOS_CURI_CLEAR_COMMS bool
class DAQmxDriver;
#define CMOS_CURI_REGISTER_COMMS DAQmxDriver *
#endif

#include <curi_utils_thread.h>
#include <curi_utils_stack.h>

#include <sstream>
#include <iostream>
#include <fstream>
#include <algorithm>


#include "mxController.h"

#ifdef MX_CTRL_AS_LIBRARY
CMOS_CURI_REGISTER_COMMS curi_register_communications(curi::plugins::comms_controller& ctrl);
CMOS_CURI_CLEAR_COMMS curi_clear_communications(curi::plugins::comms* commPtr);
#else
CMOS_CURI_REGISTER_COMMS curi_register_communications(void);
CMOS_CURI_CLEAR_COMMS curi_clear_communications(DAQmxDriver* commPtr);
#endif


//********************************************************************************************
//********************************************************************************************

#ifdef MX_CTRL_AS_LIBRARY
class DAQmxDriver : public curi::plugins::comms, public curi::utilities::CThreadCallback {
#else
class DAQmxDriver : public curi::utilities::CThreadCallback {
#endif
private:
#ifdef MX_CTRL_AS_LIBRARY
	curi::plugins::comms_controller& m_ctrl;
#endif

	curi::utilities::CThread m_monitorThread;
	bool m_activeMonitor;

	curi::plugins::CmxController m_controller;

    Str2Str m_localSettings;
    Str2Str m_lineSettings;

	int32_t m_error;
    std::string m_errorStr;

	curi::utilities::CStack<std::string> m_writeStack;
	bool m_inWrite;

public:
#ifdef MX_CTRL_AS_LIBRARY
	DAQmxDriver(curi::plugins::comms_controller& ctrl);
#else
	DAQmxDriver();
#endif
    ~DAQmxDriver();

    bool initComms(void);
    bool initComms(bool processLines);
    bool clearComms(bool fullClear);


    bool settingUpdated(const std::string& token);
    bool settingUpdated(const std::string& token, std::string& value);

	bool commsRead(std::string& reply);
    bool commsWrite(const std::string& command);
    bool commsStackWrite(const std::string& command, bool& inWrite);
    bool commsQuery(const std::string& command, std::string& inOut);

    bool directCommand(const std::string& command, std::string& inOut);
	bool showAll(std::ostream& os = std::cerr, const std::string& indent = "");

private:
	bool cleanUpFromThread(void) {	return m_controller.shutdownDevice(); }

	bool processNextWrite(void) {
		if (m_writeStack.size() < 1) {
			m_inWrite = false;
			return false;
		}
		std::string data ("");
		bool ok = m_writeStack.pop(data, 1);
		if (ok) ok = commsStackWrite(data, m_inWrite);

		return ok;
	}

	bool startMonitorThread(void) {
		bool ok = m_monitorThread.stop();
		if (ok) ok = m_monitorThread.setCallback(this); // Will call run when started.
		if (ok) ok = m_monitorThread.start();
		return ok;
	}

	bool run(void) { // Function called from m_monitorThread.start(), overloaded from curi::utilities::CThreadCallback.
		m_activeMonitor = true;
		m_controller.initLineLevels();
		while (!stopRequested()) doMonitor();
		cleanUpFromThread();
		m_activeMonitor = false;
		return true;
	}

	bool stopped(void) { return !m_activeMonitor; }

	bool doMonitor(void);
	bool stopMonitor(void);
};

#ifdef MX_CTRL_AS_LIBRARY
CMOS_CURI_REGISTER_COMMS curi_register_communications(curi::plugins::comms_controller& ctrl)
#else
CMOS_CURI_REGISTER_COMMS curi_register_communications(void)
#endif
{
#ifdef MX_CTRL_AS_LIBRARY
	DAQmxDriver *cLink = new DAQmxDriver(ctrl);
#else
	DAQmxDriver *cLink = new DAQmxDriver();
#endif
	return cLink;
}

#ifdef MX_CTRL_AS_LIBRARY
CMOS_CURI_CLEAR_COMMS curi_clear_communications(curi::plugins::comms* commPtr)
#else
CMOS_CURI_CLEAR_COMMS curi_clear_communications(DAQmxDriver* commPtr)
#endif
{
	if (commPtr == NULL) return false;
	DAQmxDriver *cPtr = (DAQmxDriver *)(commPtr);
	delete cPtr;

    commPtr = NULL;

	return true;
}

#ifdef MX_CTRL_AS_LIBRARY
DAQmxDriver::DAQmxDriver(curi::plugins::comms_controller& ctrl) : m_ctrl(ctrl), m_timedSequence(m_error, m_errorStr)
#else
DAQmxDriver::DAQmxDriver() : m_controller(m_error, m_errorStr)
#endif
{
    try { m_localSettings.clear(); } catch (...) {}
    try { m_lineSettings.clear(); } catch (...) {}

	m_activeMonitor = false;

    m_error = 0;
    m_errorStr = "";

	m_inWrite = false;


}

DAQmxDriver::~DAQmxDriver()
{
	stopMonitor();
	m_controller.shutdownDevice();

	m_localSettings.clear();
	m_errorStr.erase();
	m_lineSettings.clear();
}


bool DAQmxDriver::stopMonitor(void)
{
	if (!m_activeMonitor) return true; // Already stopped.

	bool ok = m_monitorThread.stop();

	m_writeStack.clear(100);
	std::string data("");
	m_inWrite = false;

	return ok;
}


bool DAQmxDriver::initComms(void)
{
	bool ok = true;
    return ok;
}

bool DAQmxDriver::initComms(bool processLines)
{
	bool ok = initComms();
    return ok;
}


bool DAQmxDriver::clearComms(bool fullClear)
{

    return true;
}



bool DAQmxDriver::doMonitor(void)
{
	return true;
}


bool DAQmxDriver::showAll(std::ostream& os, const std::string& indent)
{
    Str2Str::iterator iter;

	os << indent << "[Local Settings]" << std::endl;
    for (iter = m_localSettings.begin(); iter != m_localSettings.end(); iter++) {
        os << indent << iter->first << " = ";
        os << indent << iter->second << std::endl;
    }
	os << std::endl;

	os << indent << "[Line Settings]" << std::endl;
    for (iter = m_lineSettings.begin(); iter != m_lineSettings.end(); iter++) {
        os << indent << iter->first << " = ";
        os << indent << iter->second << std::endl;
    }
	os << std::endl;

	m_controller.showAll(os, indent);

    return true;
}

bool DAQmxDriver::settingUpdated(const std::string& token)
{ // In Library mode, this would be how the system tells us there is an update.
	bool ok = true;

#ifdef MX_CTRL_AS_LIBRARY
	std::string l_setting;
	if (!m_ctrl.getS(token, l_setting)) return false;
	ok = settingUpdated(token, l_setting);
#endif

	return ok;
}

bool DAQmxDriver::settingUpdated(const std::string& token, std::string& value)
{
    if (token.length() < 1) return false;

	if (_STRNICMP_("ASYNC", token.c_str()) == 0) {
		if ((_STRNICMP_("TRUE", value.c_str()) == 0) ||
			(_STRNICMP_("YES", value.c_str()) == 0) ||
			(_STRNICMP_("1", value.c_str()) == 0)) m_localSettings[token] = "TRUE"; // m_latchedRead = false;
	}

//	else if (_STRNICMP_("MONITOR", token.c_str()) == 0) {
//		Str2Bool::iterator mi = m_monitor.find(value);
//		if (mi != m_monitor.end()) return true; // Alredy in list.
//		m_monitor[value] = true;
//		return true;
//	}

	else if (_STRNICMP_("Device", token.c_str()) == 0) {
		if (m_activeMonitor) {
			stopMonitor();
		}
		m_controller.defaultDevice(value);
		m_localSettings[token] = value;
	}

	std::istringstream l_settings(value);

    std::string lookupType;
	l_settings >> lookupType;

	std::transform(lookupType.begin(), lookupType.end(), lookupType.begin(), tolower);

	size_t loc = lookupType.rfind(":");
	if (loc != std::string::npos) lookupType = lookupType.substr(0, loc);

	if ((lookupType.compare("input") == 0) ||
		(lookupType.compare("input_ctrl") == 0) ||
		(lookupType.compare("output") == 0) ||
		(lookupType.compare("read") == 0) ||
		(lookupType.compare("write") == 0)) {
			m_lineSettings[token] = value;
	}

	return true;
}



bool DAQmxDriver::directCommand(const std::string& command, std::string& inOut)
{
	bool ok = true;

    if (command.compare("PROCESS CHANNEL SETTINGS") == 0) {
		stopMonitor();
		m_controller.processLines(m_lineSettings);
//		startMonitorThread();

    }
	else if (command.compare("SET DEFAULT READ") == 0) {
		m_localSettings["Default Read"] = inOut;
    }
    else if (command.compare("SET DEFAULT WRITE") == 0) {
		m_localSettings["Default Write"] = inOut;
    }
    else if (command.compare("SET DEFAULT QUERY") == 0) {
		m_localSettings["Default Query"] = inOut;
    }
    else if (command.compare("SHOW") == 0) {
        showAll();
    }
    else return false;


    return ok;
}


bool DAQmxDriver::commsRead(std::string& reply)
{


	std::string seq(reply);
	if (seq.length() < 1) {
		Str2Str::iterator iter = m_localSettings.find("Default Read");
		if (m_localSettings.end() == iter) return false;
		if (iter->second.length() < 1) return false;

		seq = iter->second;
	}

	reply.clear();

	return m_controller.readFrom(seq, reply);
}


bool DAQmxDriver::commsWrite(const std::string& command)
{

	if (command.length() < 1) return false;

	std::string seq("");
	size_t cmdPos = command.find_first_of(":");

	if (std::string::npos == cmdPos) {
		Str2Str::iterator iter = m_localSettings.find("Default Write");
		if (m_localSettings.end() == iter) return false;
		if (iter->second.length() < 1) return false;

		seq = iter->second;
		cmdPos = 0; // So the substring below takes the whole string.
	}
	else { 
		seq = command.substr(0, cmdPos);
		cmdPos++;
	}

	return m_controller.writeTo(seq, command.substr(cmdPos));
}



bool DAQmxDriver::commsQuery(const std::string& command, std::string& reply)
{
	if (reply.length() < 1) {
		Str2Str::iterator iter = m_localSettings.find("Default Query");
		if (m_localSettings.end() != iter) {
			if (iter->second.length() < 1) reply = iter->second;
		}
	}

	if (commsWrite(command)) return commsRead(reply);
	
	return false;
}



int main(int argc, char* argv[])
{
	DAQmxDriver dio96;
	dio96.initComms();


	bool ok = true;

	std::string v("");

	if (ok) ok = dio96.settingUpdated("SYNC SOT1",      v = "INPUT [port11/line6, port8/line6, port5/line6, port2/line6] NEGATIVE EDGE");
	if (ok) ok = dio96.settingUpdated("SYNC SOT2",      v = "INPUT [port11/line6, port8/line6, port5/line6, port2/line6] NEGATIVE EDGE");
	if (ok) ok = dio96.settingUpdated("SOT 1",         v = "INPUT [port1] NEGATIVE CTRL [SYNC SOT1:0x01]");
	if (ok) ok = dio96.settingUpdated("SOT 2",         v = "INPUT [port2] NEGATIVE CTRL [SYNC SOT1:0x02]");
	if (ok) ok = dio96.settingUpdated("SOT 3",         v = "INPUT port3 NEGATIVE CTRL [SYNC SOT2:0x04]");
	if (ok) ok = dio96.settingUpdated("SOT 4",         v = "INPUT port4 NEGATIVE CTRL [SYNC SOT2:0x08]");
	if (ok) ok = dio96.settingUpdated("SOT TEST ASYNC",         v = "INPUT port4 NEGATIVE PULSE ASYNC");
	if (ok) ok = dio96.settingUpdated("Check Me",         v = "INPUT port5 NEGATIVE");
	if (ok) ok = dio96.settingUpdated("START TEST",    v = "READ [SOT 1, SOT 2, SOT 3, SOT 1] ASYNC");

	if (ok) ok = dio96.settingUpdated("EOT",           v = "OUTPUT [port11/line2, port8/line2, port5/line2, port2/line2] NEGATIVE PULSE 2ms DELAY 1ms");

    if (ok) ok = dio96.settingUpdated("CAT SITE 1",    v = "OUTPUT port7/line0  NEGATIVE PULSE 5ms CTRL [EOT:0x01]");
    if (ok) ok = dio96.settingUpdated("CAT SITE 2",    v = "OUTPUT port7/line1  NEGATIVE PULSE 5ms CTRL [EOT:0x02]");
    if (ok) ok = dio96.settingUpdated("CAT SITE 3",    v = "OUTPUT port7/line2  NEGATIVE PULSE 5ms CTRL [EOT:0x04]");
    if (ok) ok = dio96.settingUpdated("CAT SITE 4",    v = "OUTPUT port7/line3  NEGATIVE PULSE 5ms CTRL [EOT:0x08]");
    if (ok) ok = dio96.settingUpdated("END TEST",      v = "WRITE [CAT SITE 1, CAT SITE 2, CAT SITE 3, CAT SITE 4]");

	std::string reply("");
	if (ok) ok = dio96.initComms(true);

	dio96.showAll();

	dio96.directCommand("PROCESS CHANNEL SETTINGS", reply);
	dio96.directCommand("PROCESS CHANNEL SETTINGS", reply);


	ok = dio96.commsRead(reply = "START TEST");
	ok = dio96.commsRead(reply = "SOT");

	ok = dio96.commsWrite("EOT: 0x0F");
	ok = dio96.commsWrite("CAT SITE 1: 0xFF");
	ok = dio96.commsWrite("CAT SITE 2: 0x55");
	ok = dio96.commsWrite("CAT SITE 3: 0xAA");
	ok = dio96.commsWrite("CAT SITE 4: 0x00");

	ok = dio96.commsWrite("END TEST: 0,0x01 1,0x02 2,0x04 3,0x08");
	ok = dio96.commsWrite("END TEST: 1,0x10 3,0x20");

	_SLEEP_MSEC_(100); // Allow threads to start/stop correctly.
	return 0;
}
