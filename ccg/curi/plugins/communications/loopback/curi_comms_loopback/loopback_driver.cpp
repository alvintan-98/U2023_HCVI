#include <cmos_curi_platform.h>
#include <cmos_curi_communications.h>
#include <iostream>

CMOS_CURI_REGISTER_COMMS curi_register_communications(curi::plugins::comms_controller& ctrl); 
CMOS_CURI_CLEAR_COMMS curi_clear_communications(curi::plugins::comms* commPtr);

enum NEXT_STEP_IS {
	NOT_SET,
	DO_STACK,
	DO_ECHO
};

enum loopbackMode {
	MODE_NOT_SET,
	EG20xx_MODE,
	EG40xx_MODE,
	TEL_MODE
};

class comm_link : public curi::plugins::comms {
private:
	curi::plugins::comms_controller& m_ctrl;
	NEXT_STEP_IS m_nextIs;
	std::vector<std::string> m_simpleFifo;
	loopbackMode m_mode;
	bool m_showDebugInfo;
	unsigned long m_nextSrq;

public:
	comm_link(curi::plugins::comms_controller& ctrl);
	
	// Overloaded curi::plugins::comms class functions.
	bool initComms(void);
	bool clearComms(bool fullClear);

	bool settingUpdated(const std::string& token);

	bool commsRead(std::string& reply);
	bool commsWrite(const std::string& command);
	bool commsQuery(const std::string& command, std::string& reply);

	bool directCommand(const std::string& command, long& reply);
	bool directCommand(const std::string& command, unsigned char& reply);
};

comm_link::comm_link(curi::plugins::comms_controller& ctrl) : m_ctrl(ctrl) 
{
	m_mode = MODE_NOT_SET;
	m_nextIs = NOT_SET;
	m_simpleFifo.clear();
	m_showDebugInfo = false;
	m_nextSrq = 0x00;
}


CMOS_CURI_REGISTER_COMMS curi_register_communications(curi::plugins::comms_controller& ctrl)
{
	comm_link *cLink = new comm_link(ctrl);

	return cLink;
}

CMOS_CURI_CLEAR_COMMS curi_clear_communications(curi::plugins::comms* commPtr)
{
	if (commPtr == NULL) return false;
	comm_link *cPtr = (comm_link *)(commPtr);
	delete cPtr;

	return true;
}


bool comm_link::initComms(void)
{
	std::string l_mode("");
	if (m_ctrl.getS("LoopBackMode", l_mode)) {
		if(_STRNICMP_("EG20xx", l_mode.c_str()) == 0) m_mode = EG20xx_MODE;
		else if(_STRNICMP_("TEL", l_mode.c_str()) == 0) m_mode = TEL_MODE;
	}
	if (m_ctrl.getS("ShowDebugInfo", l_mode)) {
		if(_STRNICMP_("true", l_mode.c_str()) == 0) m_showDebugInfo = true;
	}
	return true;
}

bool comm_link::clearComms(bool fullClear)
{
	if (m_simpleFifo.size() > 0) m_simpleFifo.clear();
	return true;
}

bool comm_link::settingUpdated(const std::string& token)
{
	return true;
}
bool comm_link::directCommand(const std::string& command, long& reply)
{
	bool ok = true;

	if   (_STRNICMP_("SERIAL_POLL", command.c_str()) == 0) {
		if (m_mode == EG20xx_MODE) reply = 0x40;
		else if (m_mode == TEL_MODE) {
			reply = m_nextSrq;
			m_nextSrq = 0x00;
		}
		else ok = false;
	}
	else ok = false;

	if (m_showDebugInfo) std::cout << command << ": " << reply << (ok ? ", OK" : ", Failed") << std::endl;

	return ok;
}

bool comm_link::directCommand(const std::string& command, unsigned char& reply)
{
	bool ok = true;

	if   (_STRNICMP_("DIRECT_RSP", command.c_str()) == 0) {
		if (m_mode == EG20xx_MODE) reply = 0x40;
		else if (m_mode == TEL_MODE) {
			reply = (unsigned char) m_nextSrq;
			m_nextSrq = 0x00;
		}
		else ok = false;
	}
	else ok = false;

	if (m_showDebugInfo) std::cout << command << ": " << reply << (ok ? ", OK" : ", Failed") << std::endl;
	return ok;
}

bool comm_link::commsRead(std::string& reply)
{
	bool ok = false;
	if (m_simpleFifo.size() == 0) {
		reply = "";
	}
	else {
		reply = m_simpleFifo[0];
		m_simpleFifo.erase(m_simpleFifo.begin());
		ok = true;
	}

	if (m_showDebugInfo) std::cout << "Read: " << reply << (ok ? ", OK" : ", Failed") << std::endl;
	return ok;
}

bool comm_link::commsWrite(const std::string& command)
{
	bool ok = false;

	if (TEL_MODE == m_mode) {
		ok = true;
		if      (command.compare("F") == 0) { m_simpleFifo.push_back("TEL"); }
		else if (command.compare("?V") == 0) {m_simpleFifo.push_back("TEL39               ,Gzz00-R014.08R,p-8,0000000000000000");}
		else if (command.compare("a") == 0) {m_simpleFifo.push_back("000000"); }
		else if (command.compare("f1") == 0) {m_simpleFifo.push_back("024.9"); }
		else if (command.compare("G") == 0) {m_simpleFifo.push_back("ENG-WC23-WLP        8001270008700009912000000000000000000000001204000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000"); }
		else if (command.compare("CD") == 0) {m_simpleFifo.push_back("X-42Y084"); }
		else if (command.compare("CO") == 0) { m_simpleFifo.push_back("X-0642Y-0393"); }
		else if (command.compare("pt") == 0) { m_simpleFifo.push_back("                    "); }
		else if (command.compare("pc") == 0) { m_simpleFifo.push_back("                    "); }
		else if (command.compare("F1") == 0) { m_simpleFifo.push_back("TEL39               "); }
		else if (command.compare("Ft") == 0) { m_simpleFifo.push_back("TEL P-8  "); }
		else if (command.compare("T") == 0) { m_nextSrq = 0x51; }
		else if (command.compare("Z") == 0) { m_nextSrq = 0x43; }
		else if (command.compare("O") == 0) { m_simpleFifo.push_back("C"); }
		else if (command.compare("A") == 0) { m_simpleFifo.push_back("-032-023"); }
		else ok = false;
	}


	if (m_showDebugInfo) std::cout << "Write: " << command << (ok ? ", OK" : ", Failed") << std::endl;
	return ok;
}


bool comm_link::commsQuery(const std::string& command, std::string& reply)
{
	bool ok = false;
	if (m_showDebugInfo) std::cout << "Query ";
	ok = commsWrite(command);

	if (m_showDebugInfo) std::cout << "Query ";
	if (ok) ok = commsRead(reply);

	return ok;
}




//=============================== Reference Material ==========================

// The following are the old commands, updating this driver to use the mode switch
// so will add back in as needed.
#if 0
bool comm_link::directCommand(const std::string& command, long& reply)
{
	bool ok = true;

	if   (_STRNICMP_("SERIAL_POLL", command.c_str()) == 0) {
		reply = 0x41;
	}
	else ok = false;

	return ok;
}

bool comm_link::directCommand(const std::string& command, unsigned char& reply)
{
	bool ok = true;

	if   (_STRNICMP_("DIRECT_RSP", command.c_str()) == 0) {
		reply = 0x41;
	}
	else ok = false;

	return ok;
}

bool comm_link::commsRead(std::string& reply)
{
#if 0
	switch (m_nextIs) {
		case DO_FULLSITES :
			reply = m_fullsitesVec[m_whichFullSites];
			m_nextIs = NOT_SET;
			break;
		case DO_ECHO_OK :
			reply = m_echoStr;
			m_nextIs = NOT_SET;
			break;
		default : return false;
	}
#else
	reply = m_echoStr;
#endif
	return true;
}

bool comm_link::commsWrite(const std::string& command)
{
	bool ok = false;
#if 0
	if (_STRNICMP_("FULLSITES?", command.c_str()) == 0) {
		m_nextIs = DO_FULLSITES;
		m_whichFullSites++;
		if (m_whichFullSites > m_fullsitesVec.size()) m_whichFullSites = 0;
		ok = true;
	}
	else if (_STRNICMP_("BINON", command.c_str()) == 0) {
		m_nextIs = DO_ECHO_OK;
		m_echoStr = std::string("ECHO:") + command.substr(6);
		ok = true;
	}
#else
	ok = true;
	// m_echoStr = command;

	if      (command.compare("w") == 0) m_echoStr = "12";
	else if (command.compare("G") == 0) m_echoStr = "RT2573D-4BP6NA1     8504400042840359911000000000000000000000001433000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000";
	else m_echoStr = command;
#endif
	return ok;
}


bool comm_link::commsQuery(const std::string& command, std::string& reply)
{
	bool ok = false;
	ok = commsWrite(command);

	if (ok) ok = commsRead(reply);

	return ok;
}


#endif

