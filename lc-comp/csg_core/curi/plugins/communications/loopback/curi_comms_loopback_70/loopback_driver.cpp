#if (defined(WIN32) || defined(_WINDOWS))
#include "stdafx.h"
#endif

#include <cmos_curi_platform.h>
#include <cmos_curi_communications.h>

CMOS_CURI_REGISTER_COMMS curi_register_communications(curi::plugins::comms_controller& ctrl); 

enum NEXT_STEP_IS {
	NOT_SET,
	DO_FULLSITES,
	DO_ECHO_OK
};

class comm_link : public curi::plugins::comms {
private:
	curi::plugins::comms_controller& m_ctrl;
	NEXT_STEP_IS m_nextIs;
	std::string m_echoStr;
	std::vector<std::string> m_fullsitesVec;
	size_t m_whichFullSites;

public:
	comm_link(curi::plugins::comms_controller& ctrl);
	
	// Overloaded curi::plugins::comms class functions.
	bool initComms(void);
	bool clearComms(bool fullClear);

	bool settingUpdated(const std::string& token);

	bool commsRead(std::string& reply);
	bool commsWrite(const std::string& command);
	bool commsQuery(const std::string& command, std::string& reply);

	bool directCommand(const std::string& command, CURI_LONG& reply);
	bool directCommand(const std::string& command, unsigned char& reply);
};

comm_link::comm_link(curi::plugins::comms_controller& ctrl) : m_ctrl(ctrl) 
{
	m_echoStr = "";
	m_nextIs = NOT_SET;
	m_fullsitesVec.clear();
	m_whichFullSites = 0;

	m_fullsitesVec.push_back(std::string("Fullsites FFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFF"));
	m_fullsitesVec.push_back(std::string("Fullsites 00000000000000000000000FF030FFFF0FFFF0FFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFF"));


}


CMOS_CURI_REGISTER_COMMS curi_register_communications(curi::plugins::comms_controller& ctrl)
{
	comm_link *cLink = new comm_link(ctrl);

	return cLink;
}


bool comm_link::initComms(void)
{
	return true;
}

bool comm_link::clearComms(bool fullClear)
{
	return true;
}

bool comm_link::settingUpdated(const std::string& token)
{
	return true;
}

bool comm_link::directCommand(const std::string& command, CURI_LONG& reply)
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
	m_echoStr = command;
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
