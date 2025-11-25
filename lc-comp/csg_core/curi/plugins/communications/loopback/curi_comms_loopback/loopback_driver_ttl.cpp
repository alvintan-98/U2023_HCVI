#include <cmos_curi_platform.h>
#include <cmos_curi_communications.h>
#include <cmos_curi_types.h>

#include <iostream>

CMOS_CURI_REGISTER_COMMS curi_register_communications(curi::plugins::comms_controller& ctrl); 
CMOS_CURI_CLEAR_COMMS curi_clear_communications(curi::plugins::comms* commPtr);


class comm_link : public curi::plugins::comms {
private:
	curi::plugins::comms_controller& m_ctrl;
	std::string m_echoStr;
	std::vector<std::string> m_fullsitesVec;
	size_t m_whichFullSites;
	Str2Str m_settings;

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
	m_fullsitesVec.clear();
	m_whichFullSites = 0;

	m_settings.clear();

	m_fullsitesVec.push_back(std::string("0xFF"));
	m_fullsitesVec.push_back(std::string("0xAA"));
	m_fullsitesVec.push_back(std::string("0x55"));
}


CMOS_CURI_REGISTER_COMMS curi_register_communications(curi::plugins::comms_controller& ctrl)
{
	comm_link *cLink = new comm_link(ctrl);

	std::cout << "Creation of new loopback ttl class " << (cLink == NULL ? "FAILED" : "PASSED") << std::endl;

	return cLink;
}

CMOS_CURI_CLEAR_COMMS curi_clear_communications(curi::plugins::comms* commPtr)
{
	if (commPtr == NULL) return false;
	comm_link *cPtr = (comm_link *)(commPtr);
	delete cPtr;

	std::cout << "Deleted loopback ttl class" << std::endl;

	return true;
}


bool comm_link::initComms(void)
{

	std::string value;
	m_ctrl.getS("Current Equipment", value);

	std::cout << "INIT (Fix This) " << value << std::endl;

	return true;
}

bool comm_link::clearComms(bool fullClear)
{
	std::string value;
	m_ctrl.getS("Current Equipment", value);

	std::cout << "Clear comms for " << value << std::endl;
	return true;
}

bool comm_link::settingUpdated(const std::string& token)
{
	std::string value, tokValue("");
	m_ctrl.getS("Current Equipment", value);
	m_ctrl.getS(token, tokValue);

	m_settings[token] = tokValue;

	std::cout << "Comms setting update for " << value << " [" << token << "] " << tokValue << std::endl;

	return true;
}

bool comm_link::directCommand(const std::string& command, CURI_LONG& reply)
{
	bool ok = true;

	std::string value;
	m_ctrl.getS("Current Equipment", value);

	std::cout << "Comms direct command for " << value << " [" << command << "] " << std::endl;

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
	reply = m_echoStr;
	return true;
}

bool comm_link::commsWrite(const std::string& command)
{
	bool ok = false;
	ok = true;
	m_echoStr = command;
	return ok;
}


bool comm_link::commsQuery(const std::string& command, std::string& reply)
{
	bool ok = false;
	ok = commsWrite(command);

	if (ok) ok = commsRead(reply);

	return ok;
}
