#include <cmos_curi_platform.h>
#include <cmos_curi_communications.h>
#include <cmos_curi_types.h>
#include <iostream>

CMOS_CURI_REGISTER_COMMS curi_register_communications(curi::plugins::comms_controller& ctrl); 
CMOS_CURI_CLEAR_COMMS curi_clear_communications(curi::plugins::comms* commPtr);

class comm_link : public curi::plugins::comms {
private:
	curi::plugins::comms_controller& m_ctrl;
	Str2Str m_cmds;
	std::vector<unsigned int> m_spolls;
	std::vector<std::string> m_readSotData;
	bool m_readSOT;
	int m_nRead;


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

	// Ticket references to emulate spy file responces.
	bool spr_130009(const std::string& bCmd);
	bool spr_130009_prepRead(void);

};

comm_link::comm_link(curi::plugins::comms_controller& ctrl) : m_ctrl(ctrl) 
{

	m_cmds.clear();
	m_spolls.clear();
	m_readSotData.clear();
	m_readSOT = false;
	m_nRead = 0;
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

    commPtr = NULL;

	return true;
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
	bool ok = false;

	if   (_STRNICMP_("SERIAL_POLL", command.c_str()) == 0) {
		if (m_spolls.size() < 1) reply = 0x00;
		else {
			reply = m_spolls.back();
			m_spolls.pop_back();
		}
		ok = true;

		std::cout << "SRQ : 0x" << std::hex << reply << std::dec <<  std::endl;
	}

	return ok;
}

bool comm_link::directCommand(const std::string& command, unsigned char& reply)
{
	bool ok = true;

	if   (_STRNICMP_("DIRECT_RSP", command.c_str()) == 0) {
		reply = 0x00;
		std::cout << "RSP : 0x" << std::hex << reply << std::dec <<  std::endl;
	}
	else ok = false;

	return ok;
}

bool comm_link::commsRead(std::string& reply)
{
	if (m_readSOT && (m_readSotData.size() > 0)) {
		reply = m_readSotData[0];
		std::vector<std::string>::iterator iter = m_readSotData.begin();
		m_readSotData.erase(iter);
	}
	else reply = "10";

	std::cout << "Read:  " << reply << std::endl;


	return true;
}

bool comm_link::commsWrite(const std::string& command)
{
	std::cout << "Write: " << command << std::endl;
	if (command.compare("R0X") != 0) m_readSOT = false;

	if (command.compare("C3G1X") == 0) spr_130009(""); // init the sequence sent.
	else if (command.compare("P4X") == 0) spr_130009_prepRead(); // init the sequence sent.

	return true;
}


bool comm_link::commsQuery(const std::string& command, std::string& reply)
{
	bool ok = false;
	ok = commsWrite(command);
	if (ok) ok = commsRead(reply);

	return ok;

}

bool comm_link::spr_130009_prepRead(void)
{
	m_readSOT = true;
	m_readSotData.clear();

	switch (m_nRead) {
		case 0:
			m_readSotData.push_back("1C");
			break;
		case 1:
		default:
			m_readSotData.push_back("13");
			m_readSotData.push_back("13");
			m_readSotData.push_back("1F");
			break;
	}
	m_nRead++;
	return true;
}

bool comm_link::spr_130009(const std::string& bCmd)
{
	bool ok = true;

	m_cmds.clear();
	m_spolls.clear();
	m_readSotData.clear();

	m_nRead = 0;


	return ok;
}
