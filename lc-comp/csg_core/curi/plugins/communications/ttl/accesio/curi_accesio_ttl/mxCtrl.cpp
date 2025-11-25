#include <cmos_curi_platform.h>
#include <cmos_PrecisionTimer.h>
#ifdef MX_CTRL_AS_LIBRARY
#include <cmos_curi_communications.h>
#else
#define CMOS_CURI_CLEAR_COMMS bool
class dio96Driver;
#define CMOS_CURI_REGISTER_COMMS dio96Driver *
#endif

#include <curi_utils_thread.h>
#include <curi_utils_stack.h>

#include <sstream>
#include <iostream>
#include <fstream>
#include <algorithm>

#include "mxCtrlTask.h"
#include "cmxTimedSequencer.h"

#ifdef MX_CTRL_AS_LIBRARY
CMOS_CURI_REGISTER_COMMS curi_register_communications(curi::plugins::comms_controller& ctrl);
CMOS_CURI_CLEAR_COMMS curi_clear_communications(curi::plugins::comms* commPtr);
#else
CMOS_CURI_REGISTER_COMMS curi_register_communications(void);
CMOS_CURI_CLEAR_COMMS curi_clear_communications(dio96Driver* commPtr);
#endif

std::ofstream dumpFile;

std::ostream& getOutputStream(void);
bool scanInLine(std::istream& inStream, std::string& inLine);


std::ostream& getOutputStream(void)
{
	if (dumpFile.is_open()) return dumpFile;
	else return std::cerr;
}


////////////////////////////////////////////////////////////////////////////////

curi::plugins::helperApps::CmxTimedSequencer* g_pTimedSequence = NULL;

curi::utilities::CmutexCtrl& GetReadAccess()
{
	return g_pTimedSequence->readAccess();
}

////////////////////////////////////////////////////////////////////////////////

#ifdef USE_ACCESIO
class __accesio_Card {
public : 
    static bool debugAccesio;
    static unsigned int debugPort;
};
bool __accesio_Card::debugAccesio = false;
unsigned int __accesio_Card::debugPort = 0;
#endif

//********************************************************************************************
//********************************************************************************************

#ifdef MX_CTRL_AS_LIBRARY
class dio96Driver : public curi::plugins::comms, public curi::utilities::CThreadCallback {
#else
class dio96Driver : public curi::utilities::CThreadCallback {
#endif
private:
#ifdef MX_CTRL_AS_LIBRARY
	curi::plugins::comms_controller& m_ctrl;
#endif

	curi::utilities::CThread m_monitorThread;

	bool m_activeMonitor;

    Str2Str m_localSettings;
    Str2Str m_lineSettings;
	Str2Bool m_monitor;
    int32_t m_error;
    std::string m_errorStr;
	bool m_latchedRead;
	bool m_handshakeCard;
	bool m_changeDetectCard;



	curi::plugins::helperApps::CmxTimedSequencer m_timedSequence;

	curi::utilities::CStack<std::string> m_writeStack;

	bool m_inWrite;
	double m_edgeFilterTime;

public:
#ifdef MX_CTRL_AS_LIBRARY
	dio96Driver(curi::plugins::comms_controller& ctrl);
#else
	dio96Driver();
#endif
    ~dio96Driver();

    bool initComms(void);
    bool initComms(bool processLines);
    bool clearComms(bool fullClear);


    bool settingUpdated(const std::string& token);
    bool settingUpdated(const std::string& token, std::string& value);
	bool processLineSettings(void);
	bool processLine(const std::string& token, const std::string& value);

    bool commsRead(std::string& reply);
    bool commsWrite(const std::string& command);
    bool commsStackWrite(const std::string& command, bool& inWrite);
    bool commsQuery(const std::string& command, std::string& inOut);

    bool directCommand(const std::string& command, std::string& inOut);
	bool showAll(std::ostream& os = std::cerr, const std::string& indent = "");

private:
    bool wrappedSettingUpdate(const std::string& token, const std::string& value);
	bool clearTasksAndSequences(void) { return m_timedSequence.clearTasksAndSequences(); }
	bool cleanUpFromThread(void) {  return m_timedSequence.shutdownAndReset(m_localSettings.find("Device")->second.c_str()); }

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
		initOutputLevels();
		while (!stopRequested()) doMonitor();
		cleanUpFromThread();
		m_activeMonitor = false;
		return true;
	}

	bool stopped(void) { return !m_activeMonitor; }

	bool doMonitor(void);
	bool stopMonitor(void);
	bool initOutputLevels(void) { return m_timedSequence.initOutputLevels(); }
};

#ifdef MX_CTRL_AS_LIBRARY
CMOS_CURI_REGISTER_COMMS curi_register_communications(curi::plugins::comms_controller& ctrl)
#else
CMOS_CURI_REGISTER_COMMS curi_register_communications(void)
#endif
{
#ifdef MX_CTRL_AS_LIBRARY
	dio96Driver *cLink = new dio96Driver(ctrl);
#else
	dio96Driver *cLink = new dio96Driver();
#endif
	return cLink;
}

#ifdef MX_CTRL_AS_LIBRARY
CMOS_CURI_CLEAR_COMMS curi_clear_communications(curi::plugins::comms* commPtr)
#else
CMOS_CURI_CLEAR_COMMS curi_clear_communications(dio96Driver* commPtr)
#endif
{
	if (commPtr == NULL) return false;
	dio96Driver *cPtr = (dio96Driver *)(commPtr);
	delete cPtr;

    commPtr = NULL;

	return true;
}

#ifdef MX_CTRL_AS_LIBRARY
dio96Driver::dio96Driver(curi::plugins::comms_controller& ctrl) : m_ctrl(ctrl), m_timedSequence(m_error, m_errorStr)
#else
dio96Driver::dio96Driver() : m_timedSequence(m_error, m_errorStr)
#endif
{
    try { m_localSettings.clear(); } catch (...) {}
    try { m_lineSettings.clear(); } catch (...) {}
    try { m_monitor.clear(); } catch (...) {}

	m_activeMonitor = false;

    m_error = 0;
    m_errorStr = "";

	char buffer[4096];
	std::string strBoardName;

#ifdef MX_CTRL_AS_LIBRARY
	if(!m_ctrl.getS("BoardName", strBoardName)  ||  strBoardName.empty())
#endif
	{
		int32 error = DAQmxGetSysDevNames(buffer, sizeof(buffer));

		if ((strlen(buffer) < 1) || error)
		{
			strcpy(buffer, "Dev1");
		}

		strBoardName = buffer;

#ifdef MX_CTRL_AS_LIBRARY
		m_ctrl.setS("BoardName", strBoardName);
#endif
	}
		
	m_localSettings["Device"] = strBoardName;

	try
	{
		DAQmxResetDevice(strBoardName.c_str());  // m_localSettings.find("Device")->second.c_str());
	}
	catch (...) {}

	m_handshakeCard = false;
	m_changeDetectCard = false;

	try 
	{
		if (DAQmxGetDevProductType(m_localSettings.find("Device")->second.c_str(), buffer, sizeof(buffer)) == 0)
		{
			if (strlen(buffer) > 0)
			{
				if (_STRNICMP_("PCI-DIO-", buffer) == 0) 
					m_handshakeCard = true;
				else if (_STRNICMP_("PCI-6509", buffer) == 0) 
					m_changeDetectCard = true;
				else if (_STRNICMP_("PCIe-6509", buffer) == 0) 
					m_changeDetectCard = true;
			
				m_localSettings["CardType"] = std::string(buffer);
			}
		}
	} 
	catch (...) {}

	m_latchedRead = true;
	m_inWrite = false;
#ifdef _COMPAT_NI_HEADER_INCLUDED_
	m_edgeFilterTime = 0.8e-6;
#else
	m_edgeFilterTime = 0.16e-6;
#endif

}

dio96Driver::~dio96Driver()
{
	stopMonitor();
	clearTasksAndSequences();
	try {
		DAQmxResetDevice(m_localSettings.find("Device")->second.c_str());
	} catch (...) {}
	m_localSettings.clear();
	m_errorStr.erase();
	m_lineSettings.clear();
}


bool dio96Driver::stopMonitor(void)
{
	if (!m_activeMonitor) return true; // Already stopped.

	bool ok = m_monitorThread.stop();

	m_writeStack.clear(100);
	std::string data("");
	m_inWrite = false;

	return ok;
}


bool dio96Driver::initComms(void)
{
	bool ok = true;

	g_pTimedSequence = &m_timedSequence;


	// The following assumes that there is only one NI device in the system,
	// this needs to be updated later.

#ifdef MX_CTRL_AS_LIBRARY

	// Pass on the settings, so both methods are the same.
	size_t idx;
	std::vector<std::string> vl;
	m_ctrl.getSettingsList(vl);
	for (idx = 0; idx < vl.size(); idx++) {
		if (ok) ok = settingUpdated(vl[idx]);
	}
	std::string l_str("");
	if (ok) ok = directCommand("PROCESS CHANNEL SETTINGS", l_str);

#endif

    return ok;
}

bool dio96Driver::initComms(bool processLines)
{
	bool ok = initComms();

	std::string l_str("");
	if (ok && processLines) directCommand("PROCESS CHANNEL SETTINGS", l_str);

    return ok;
}


bool dio96Driver::clearComms(bool fullClear)
{
    g_pTimedSequence = NULL;

    return true;
}



bool dio96Driver::doMonitor(void)
{
//	cmos_PrecisionTimer l_pt;

	// Read all the reader threads, schedule outstanding writes. Return directly, no for loop here.
	double l_timeDelay = 1000.0e-6; // Time that the monitor will wait for in each loop. 50uS
	// First do the read checks.
	if(m_timedSequence.haveReaders(m_changeDetectCard)) {
		m_timedSequence.readPoll(l_timeDelay); // Time for read will be subtracted.
	}
	if(m_timedSequence.haveWriters()) {
	    m_timedSequence.writePoll(l_timeDelay); // Time for write will be subtracted. Also, if time to next write event is lower, it will be set to that value.
	}
	else processNextWrite();
	m_timedSequence.delay(l_timeDelay); // Do the delay now.

//	l_pt.mark();

//	std::cerr << l_pt.getDiffTime().tv_sec << "s " << l_pt.getDiffTime().tv_usec << "us" << std::endl;
	return true;
}


bool dio96Driver::showAll(std::ostream& os, const std::string& indent)
{
    Str2Str::iterator iter;

	os << indent << "[Local Settings]" << std::endl;
    for (iter = m_localSettings.begin(); iter != m_localSettings.end(); iter++) {
        os << indent << iter->first << " := ";
        os << indent << iter->second << std::endl;
    }
	os << std::endl;

	os << indent << "[Line Settings]" << std::endl;
    for (iter = m_lineSettings.begin(); iter != m_lineSettings.end(); iter++) {
        os << indent << iter->first << " := ";
        os << indent << iter->second << std::endl;
    }
	os << std::endl;

	m_timedSequence.showAll(os, indent);

    return true;
}

bool dio96Driver::settingUpdated(const std::string& token)
{ // In Library mode, this would be how the system tells us there is an update.
	bool ok = true;

#ifdef MX_CTRL_AS_LIBRARY
	std::string l_setting;
	if (!m_ctrl.getS(token, l_setting)) return false;
	ok = settingUpdated(token, l_setting);
#endif

	return ok;
}

bool dio96Driver::settingUpdated(const std::string& token, std::string& value)
{
    bool ok = false;
    if ((ok = wrappedSettingUpdate(token, value)) == true) m_localSettings[token] = value;
    return ok;
}


bool dio96Driver::wrappedSettingUpdate(const std::string& token, const std::string& value)
{
    if (token.length() < 1) return false;

	if (_STRNICMP_("ASYNC", token.c_str()) == 0) {
		if ((_STRNICMP_("TRUE", value.c_str()) == 0) ||
			(_STRNICMP_("YES", value.c_str()) == 0) ||
			(_STRNICMP_("1", value.c_str()) == 0)) m_latchedRead = false;
	}

	else if (_STRNICMP_("MONITOR", token.c_str()) == 0) {
		Str2Bool::iterator mi = m_monitor.find(value);
		if (mi != m_monitor.end()) return true; // Alredy in list.
		m_monitor[value] = true;
		return true;
	}
	else if (_STRNICMP_("Device", token.c_str()) == 0) {
		if (m_activeMonitor) {
			stopMonitor();
		}
		DAQmxResetDevice(value.c_str());
	}
	else if (_STRNICMP_("Minimum Pulse Width Filter", token.c_str()) == 0) {
		if (1 != sscanf(value.c_str(), "%lf", &m_edgeFilterTime)) m_edgeFilterTime = 0.8e-6;
		return true;
	}
#ifdef USE_ACCESIO
	else if (_STRNICMP_("Debug Accesio", token.c_str()) == 0) {
	    if ((_STRNICMP_("TRUE", value.c_str()) == 0) ||
			(_STRNICMP_("YES", value.c_str()) == 0) ||
			(_STRNICMP_("1", value.c_str()) == 0))
	        __accesio_Card::debugAccesio = true;
	    else
	        __accesio_Card::debugAccesio = false;
		
		return true;
	}
	else if (_STRNICMP_("Debug Read Port", token.c_str()) == 0) {
	    unsigned int readValue = 0;
	    if ((1 != sscanf(value.c_str(), "%u", &readValue)) || (readValue > 12))
	        readValue = 0;
	    __accesio_Card::debugPort = readValue;
	}
#endif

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

bool dio96Driver::processLineSettings(void)
{
	bool ok = true;
	Str2Str::iterator iter;

	// Reorder if DIO and input pulse before passing to the final processor

	// bool updateSettings =
	if (m_handshakeCard) curi::plugins::helperApps::CmxTaskSequence::reorderLines(m_localSettings.find("Device")->second, m_lineSettings);


	for (iter = m_lineSettings.begin(); iter != m_lineSettings.end(); iter++) {
		ok = processLine(iter->first, iter->second);
	}

//	curi::plugins::helperApps::CmxTaskSequence::reorderSequences(m_timedSequence.taskSeqs(), m_timedSequence.tasks());

	curi::plugins::helperApps::CmxTaskSequence::prepSequenceTiming(m_timedSequence.taskSeqs(), m_timedSequence.tasks(), m_edgeFilterTime);


	return ok;
}
bool dio96Driver::processLine(const std::string& token, const std::string& value)
{
    if (token.length() < 1) return false;

	std::istringstream l_settings(value);

    std::string lookupType;
	l_settings >> lookupType;

	std::transform(lookupType.begin(), lookupType.end(), lookupType.begin(), tolower);

	size_t loc = lookupType.rfind(":");
	if (loc != std::string::npos) lookupType = lookupType.substr(0, loc);

    try {
		curi::plugins::helperApps::CmxTaskSequence::updateSequence(token, m_timedSequence.taskSeqs(), m_timedSequence.tasks(), lookupType, l_settings, m_localSettings, m_changeDetectCard);

    } catch (...) { return false; }
    return true;
}

bool dio96Driver::directCommand(const std::string& command, std::string& inOut)
{
	bool ok = true;

    if (command.compare("PROCESS CHANNEL SETTINGS") == 0) {
		stopMonitor();
		clearTasksAndSequences();
		processLineSettings();
		startMonitorThread();

    }
    else if (command.compare("SET DEFAULT READ") == 0) {
		ok = m_timedSequence.defaultRead(inOut);
    }
    else if (command.compare("SET DEFAULT WRITE") == 0) {
		ok = m_timedSequence.defaultWrite(inOut);
    }
    else if (command.compare("SET DEFAULT QUERY") == 0) {
		ok = m_timedSequence.defaultQuery(inOut);
    }
    else if (command.compare("SHOW") == 0) {
        showAll();
    }
    else if (command.compare("Clear Read") == 0) {
		curi::plugins::helperApps::CmxTaskSequence *l_reader = m_timedSequence.getReader(inOut);
		if (l_reader) {
			curi::utilities::EntryLock<curi::utilities::CmutexCtrl> localLock(m_timedSequence.readAccess());
			std::stringstream ignore;
			try { l_reader->read(ignore, true); } catch (...) {}
		}
    }
    else return false;

    return ok;
}


bool dio96Driver::commsRead(std::string& reply)
{
	bool ok = true;
	curi::plugins::helperApps::CmxTaskSequence *l_reader = m_timedSequence.getReader(reply);

	if (l_reader) {
		curi::utilities::EntryLock<curi::utilities::CmutexCtrl> localLock(m_timedSequence.readAccess());
		try {
			std::stringstream rData;
		    ok = l_reader->read(rData);
			if (ok) {
				bool sep = false;
				reply = "";
				while (!rData.eof()) {
					if (sep) reply += std::string(" ");
					else sep = true;
					std::string ln("");
					rData >> ln;
					reply += ln;
					}
			}
		} catch (...) {ok = false; }
	}
	else ok = false;

    return ok;
}


bool dio96Driver::commsWrite(const std::string& command)
{
    size_t loc = 0;
	std::string seqName("");

    if ((loc = command.find_first_of(":")) != std::string::npos) {
        seqName = command.substr(0, loc);
		loc++;
    }
	else loc = 0; // Reset for later.

	bool ok = true;

	if (m_timedSequence.serialize(seqName)) { // Hack until new driver is written, this serialization should be performed in the sequencer.
		std::string wData(command.substr(loc, std::string::npos));
		
		std::istringstream l_is(wData);
		std::string l_seqWrite;
		if (seqName.length() > 0)  seqName += ": ";

		while (!l_is.eof()) {
			l_is >> l_seqWrite;
			if (ok) ok = m_writeStack.push(seqName + l_seqWrite);
		}

	}
	else ok = m_writeStack.push(command);

	return ok;
}

bool dio96Driver::commsStackWrite(const std::string& command, bool& inWrite)
{
	bool ok = true;

    size_t loc;
    std::string wData(command);
	std::string reply("");
	std::string seqName("");

    if ((loc = command.find_first_of(":")) != std::string::npos) {
        seqName = command.substr(0, loc);
        wData = command.substr(loc+1, std::string::npos);
    }

	ok = m_timedSequence.write(seqName, wData, inWrite);

    return ok;
}


bool dio96Driver::commsQuery(const std::string& command, std::string& reply)
{
#if 0
	// Let the write fail in the case of a read command, then read.

        // Comms write has been updated to use a stack, so this will
        // not fail as previously programmed, need to check writer manually
	if (!commsWrite(command)) {
		// Then a read function.
		reply = command; // for lookup table;
	}
	return commsRead(reply);
#else
        bool ok = true;
	if (!m_timedSequence.isWriter(command)) {
		// Then a read function.
		reply = command; // for lookup table;
	}
	else ok = commsWrite(command);
	if (ok) ok = commsRead(reply);
        return ok;
#endif
}


bool scanInLine(std::istream& inStream, std::string& inLine) {
    char buffer[4096];
    char *p = buffer;

    buffer[0] = '\0';

    inStream.getline(buffer, 4096);
    size_t len = strlen(buffer);

    p += (len-1);

    while (((*p == ' ') || (*p == '\t') || (*p == '\n') || (*p == '\r')) && (p > buffer)) p--;
    if (p == buffer) return true; // false; must check later.....
    p++; *p = '\0'; // Trimmed.
    p = buffer;
    while (((*p == ' ') || (*p == '\t')) && (*p != '\0')) p++;

    inLine = std::string(p);

    return true;
}


#ifndef MX_CTRL_AS_LIBRARY

#ifdef TEST_MX_INTERFACE
int doExample1(dio96Driver &dio96);
int doExample2(dio96Driver &dio96);
int doExample3(dio96Driver &dio96);

int mutexCtrl::m_uniqueCounter = 0;

int main(int argc, char* argv[])
{
	dio96Driver l_dio96;
//	l_dio96.initComms();




    doExample1(l_dio96);
//    doExample2(l_dio96);
//    doExample3(l_dio96);

	if (dumpFile.is_open()) dumpFile.close();

	_SLEEP_MSEC_(100); // Allow threads to start/stop correctly.

}


int doExample1(dio96Driver &dio96)
{
    bool ok = true;

    std::string v("");


	if (ok) ok = dio96.settingUpdated("Minimum Pulse Width Filter",      v = "10.240e-6");
	if (ok) ok = dio96.settingUpdated("CONFIG",      v = "INPUT port8 NEGATIVE LEVEL");
//	if (ok) ok = dio96.settingUpdated("START",      v = "INPUT [port2/line0:1] NEGATIVE EDGE");
	if (ok) ok = dio96.settingUpdated("START",      v = "INPUT port2 NEGATIVE EDGE");
	if (ok) ok = dio96.settingUpdated("START TEST",      v = "READ [START]");

	if (ok) ok = dio96.settingUpdated("EOT",      v = "OUTPUT port0 NEGATIVE PULSE 3ms DELAY 2ms");
	if (ok) ok = dio96.settingUpdated("CAT SITE 1",      v = "OUTPUT port1 NEGATIVE PULSE 5ms CTRL [EOT:0x01]");
	if (ok) ok = dio96.settingUpdated("CAT SITE 2",      v = "OUTPUT port3 NEGATIVE PULSE 5ms CTRL [EOT:0x02]");
	if (ok) ok = dio96.settingUpdated("END TEST",      v = "WRITE [CAT SITE 1, CAT SITE 2]");

	std::string reply("");
	if (ok) ok = dio96.initComms(true);

//	if (ok) dio96.showAll();

	_SLEEP_MSEC_(100); // Allow threads to start/stop correctly.
#if 0
	for (unsigned long nextVal = 1; (ok && (nextVal < 5000)); nextVal++) {
		_SLEEP_MSEC_(10);

		v = ((nextVal%2) ? "END TEST: 0,0xAA 1,0x55" : "END TEST: 0,0x55 1,0xAA");
		if (ok) ok = dio96.commsWrite(v);

	}
#else


	bool breakout = false;

	uint32_t l_nextBin = 1;

	uint32_t l_cnt = 1;
	uint32_t l_TotalCnt = 0;
	while (ok && !breakout) {
		v = "START TEST";
		if (ok) ok = dio96.commsRead(v);
		if (ok) {
			uint32_t l_sot = 0;
			if (sscanf(v.c_str(), "%lx", &l_sot) == 1) {
				if (l_sot) {
					std::cout << l_cnt << " Start Test:";
					l_cnt++;
					std::ostringstream l_bins;
					_SLEEP_MSEC_(10);
					l_bins << "END TEST:";
					for (int idx = 0; idx < 8; idx++) {
						if (l_sot & (1<<idx)) {
							l_TotalCnt++;
							std::cout << " " << (idx +1);
							l_bins << " " << idx << ",0x" << std::hex << l_nextBin << std::dec;
							l_nextBin++;
							if (l_nextBin == 255) l_nextBin = 1;
						}
					}
					std::string l_binStr = l_bins.str();
					std::cout << " | " << l_binStr << " | " << l_TotalCnt << std::endl;
#if 1
					dio96.commsWrite(l_binStr);
#endif
				}
			}
		}
		_SLEEP_MSEC_(1);
	}

#endif

	return 0;
}



int doExample2(dio96Driver &dio96)
{
    bool ok = true;

    std::string v("");

    // Reveresed signals to emulate handler side.
	if (ok) ok = dio96.settingUpdated("Minimum Pulse Width Filter",      v = "2.0e-6");
	if (ok) ok = dio96.settingUpdated("SOT",      v = "OUTPUT port0/line0 NEGATIVE PULSE 2ms DELAY 2ms");
	if (ok) ok = dio96.settingUpdated("START TEST",      v = "WRITE [SOT]");

	//if (ok) ok = dio96.settingUpdated("EOT",      v = "INPUT [port1/line0] NEGATIVE EDGE");
    if (ok) ok = dio96.settingUpdated("EOT",      v = "INPUT_CTRL [port1/line0] NEGATIVE EDGE");
	if (ok) ok = dio96.settingUpdated("CAT SITE 1",      v = "INPUT port2 NEGATIVE CTRL [EOT]");
	if (ok) ok = dio96.settingUpdated("END TEST",      v = "READ [CAT SITE 1]");
    // if (ok) ok = dio96.settingUpdated("END TEST",      v = "READ [EOT]");

    std::string reply("");
	if (ok) ok = dio96.initComms(true);

	_SLEEP_MSEC_(100); // Allow threads to start/stop correctly.
    dio96.commsWrite("START TEST: 0x01");

    cmos_PrecisionTimer l_timer;
	uint32_t l_cnt = 1;
	while (ok && (l_cnt < 10000)) {
		v = "END TEST";
		if (ok) ok = dio96.commsRead(v);
		if (ok) {
			uint32_t l_eot = 0;
			if (sscanf(v.c_str(), "%lx", &l_eot) == 1) {
				if (l_eot) {
					std::cout << l_cnt << " End Test: " << v << std::endl;
					l_cnt++;
					_SLEEP_MSEC_(50);
					dio96.commsWrite("START TEST: 0x01");
                    l_timer.reStart();
				}
                else {
                    l_timer.mark();
                    if (l_timer.getRunTime().tv_sec > 5) {
                        std::cout << "****************" << std::endl;
                        dio96.commsWrite("START TEST: 0x01");
                        l_timer.reStart();
                    }

                }
			}
		}
        else std::cout << "Read failed" << std::endl;
	}

	return 0;
}

int doExample3(dio96Driver &dio96)
{
    bool ok = true;

    std::string v("");

    // Reveresed signals to emulate handler side.
	if (ok) ok = dio96.settingUpdated("Minimum Pulse Width Filter",      v = "2.0e-6");
	if (ok) ok = dio96.settingUpdated("SOT",      v = "OUTPUT port0/line0 NEGATIVE PULSE 2ms DELAY 2ms");
	if (ok) ok = dio96.settingUpdated("START TEST",      v = "WRITE [SOT]");

	if (ok) ok = dio96.settingUpdated("EOT",      v = "INPUT_CTRL [port1/line0] NEGATIVE EDGE");
//	if (ok) ok = dio96.settingUpdated("CAT SITE 1",      v = "INPUT port2 NEGATIVE CTRL [EOT]");
	// if (ok) ok = dio96.settingUpdated("END TEST",      v = "READ [CAT SITE 1]");
    if (ok) ok = dio96.settingUpdated("END TEST",      v = "READ [EOT]");

    std::string reply("");
	if (ok) ok = dio96.initComms(true);

	_SLEEP_MSEC_(100); // Allow threads to start/stop correctly.
    dio96.commsWrite("START TEST: 0x01");

    bool breakout = false;
	uint32_t l_cnt = 1;
	while (ok && !breakout) {
        _SLEEP_MSEC_(100);
        dio96.commsWrite("START TEST: 0x01");
	}

	return 0;
}

#else


int main(int argc, char* argv[])
{
    dio96Driver dio96;
    dio96.initComms();
    bool quitApp = false;
    std::string cinBuf;

    std::cout << "OK Helper Process Started" << std::endl;

    try {
        while (!quitApp && std::cin.good()) {
            std::cin >> cinBuf;
            if (_STRNICMP_("R:", cinBuf.c_str()) == 0) {
                std::string rdBuf;
		scanInLine(std::cin, rdBuf);
                if (dio96.commsRead(rdBuf)) std::cout << "OK " << rdBuf << std::endl;
                else std::cout << "FAIL" << std::endl;
            }
            else if (_STRNICMP_("W:", cinBuf.c_str()) == 0) {
                std::string cmd;
                bool ok = true;
                ok = scanInLine(std::cin, cmd);
                if (ok) ok = dio96.commsWrite(cmd);

                if (ok) std::cout << "OK" << std::endl;
                else    std::cout << "FAIL" << std::endl;
            }
            else if (_STRNICMP_("Q:", cinBuf.c_str()) == 0) {
                std::string cmd;
                std::string reply;
                bool ok = true;
                ok = scanInLine(std::cin, cmd);
                if (ok) ok = dio96.commsQuery(cmd, reply);

                if (ok) std::cout << "OK " << reply << std::endl;
                else    std::cout << "FAIL" << std::endl;
            }
            else if (_STRNICMP_("D:", cinBuf.c_str()) == 0) {
                std::string cmd, val;
                bool ok = true;
                ok = scanInLine(std::cin, cmd);
                if (ok) ok = scanInLine(std::cin, val);

                if (ok) ok = dio96.directCommand(cmd, val);
                if (ok) std::cout << "OK " << val << std::endl;
                else    std::cout << "FAIL" << std::endl;
            }
            else if (_STRNICMP_("S:", cinBuf.c_str()) == 0) {
                bool ok = true;
                std::string tok, val;
                ok = scanInLine(std::cin, tok);
                if (ok) ok = scanInLine(std::cin, val);

                if (ok) ok = dio96.settingUpdated(tok, val);

                if (ok) std::cout << "OK " << val << std::endl;
                else    std::cout << "FAIL" << std::endl;
            }
            else if (_STRNICMP_("init", cinBuf.c_str()) == 0) {
                if (!dio96.initComms(true)) std::cout << "FAIL" << std::endl;
                else std::cout << "OK" << std::endl;
            }
            else if (_STRNICMP_("show", cinBuf.c_str()) == 0) {
                if (!dio96.showAll()) std::cout << "FAIL SHOW" << std::endl;
                else std::cout << "OK SHOW" << std::endl;
            }
            else if (_STRNICMP_("quit", cinBuf.c_str()) == 0) quitApp = true;
            else std::cout << "FAIL" << std::endl;
        }
    } catch (...) {}


    return 0;
}

#endif // executable mode, switch for dmd vs test
#endif // Not library mode

