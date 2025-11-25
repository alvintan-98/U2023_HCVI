#include <cmos_curi_platform.h>
#include <cmos_curi_types.h>
#include <cmos_curi_communications.h>
#include <iostream>
#include <fstream>

#if !(defined(WIN32) || defined(_WINDOWS))
#define BYTE unsigned char
#endif

#ifndef LOG_USE_FILE
#define m_outStream std::cerr
#endif

CMOS_CURI_REGISTER_COMMS curi_register_communications(curi::plugins::comms_controller& ctrl); 
CMOS_CURI_CLEAR_COMMS curi_clear_communications(curi::plugins::comms* commPtr);

class comm_link : public curi::plugins::comms {
private:
	curi::plugins::comms_controller& m_ctrl;
	Str2Str m_cmds;
	std::vector<unsigned int> m_spolls;
	std::vector<std::string>  m_onWafCodes;
	std::vector<std::string>  m_xyInfo;
	bool m_use_J;
#ifdef LOG_USE_FILE
	std::fstream m_outStream;
#endif
	int testSituation;



public:
	comm_link(curi::plugins::comms_controller& ctrl);
	~comm_link() { 
#ifdef LOG_USE_FILE
		m_outStream.close();
#endif
	}
	
	// Overloaded curi::plugins::comms class functions.
	bool initComms(void);
	bool clearComms(bool fullClear);

	bool settingUpdated(const std::string& token);

	bool commsRead(std::string& reply);
	bool commsWrite(const std::string& command);
	bool commsQuery(const std::string& command, std::string& reply);

	bool directCommand(const std::string& command, CURI_LONG& reply);
	bool directCommand(const std::string& command, unsigned char& reply);

	bool spr_148484(const std::string& bCmd);
	bool review_192Sites(const std::string& bCmd);
	void unknown_ticket(void);
	bool spr_134182(const std::string& bCmd);

};

comm_link::comm_link(curi::plugins::comms_controller& ctrl) : m_ctrl(ctrl) 
{

	m_use_J = false;

	m_cmds.clear();
	m_spolls.clear();
	m_onWafCodes.clear();
	m_xyInfo.clear();
	testSituation = 0;

#ifdef LOG_USE_FILE
	m_outStream.open("h:/uf200_loopback.log", std::ios_base::out | std::ios_base::trunc);
#endif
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

		m_outStream << "SRQ : 0x" << std::hex << reply << std::dec <<  std::endl;
	}

	return ok;
}

bool comm_link::directCommand(const std::string& command, unsigned char& reply)
{
	bool ok = true;

	if   (_STRNICMP_("DIRECT_RSP", command.c_str()) == 0) {
//		reply = 0x41;
		reply = 0x00;
	}
	else ok = false;

	return ok;
}

bool comm_link::commsRead(std::string& reply)
{
	int i = 0;
	i++; // for breakpoints
	return true;
}

bool comm_link::commsWrite(const std::string& command)
{
	m_outStream << command << std::endl;
	bool ok = false;
	if (command.compare("Z") == 0) {
		m_spolls.push_back(0x43);
//		m_spolls.push_back(0x43);
		ok = true;
	}
	else if (_STRNICMP_("M", command.c_str()) == 0) {
		if (m_use_J) m_spolls.push_back(0x45);
		else if (m_onWafCodes.size() < 1) {
			m_spolls.push_back(0x51);
		}
		else m_spolls.push_back(0x43);
		// m_spolls.push_back(0x64);
		ok = true;
	}
	else if (_STRNICMP_("L", command.c_str()) == 0) {
		m_spolls.push_back(0x5E); // End of lot
		if (m_use_J) {
//			m_spolls.push_back(0x4C); // SRQ Error
			m_spolls.push_back(0x01); // Wafer End
			m_spolls.push_back(0x01); // Wafer End
			m_spolls.push_back(0x01); // Wafer End
			m_spolls.push_back(0x01); // Wafer End
			m_spolls.push_back(0x01); // Wafer End
			m_spolls.push_back(0x01); // Wafer End
			m_spolls.push_back(0x01); // Wafer End
			m_spolls.push_back(0x01); // Wafer End
			m_spolls.push_back(0x01); // Wafer End
			m_spolls.push_back(0x01); // Wafer End
			m_spolls.push_back(0x01); // Wafer End
			m_spolls.push_back(0x01); // Wafer End
			m_spolls.push_back(0x01); // Wafer End
			m_spolls.push_back(0x01); // Wafer End
			m_spolls.push_back(0x01); // Wafer End
			m_spolls.push_back(0x01); // Wafer End
			m_spolls.push_back(0x01); // Wafer End
			m_spolls.push_back(0x01); // Wafer End
			m_spolls.push_back(0x01); // Wafer End
			m_spolls.push_back(0x01); // Wafer End
			m_spolls.push_back(0x01); // Wafer End
			m_spolls.push_back(0x01); // Wafer End
			m_spolls.push_back(0x52); // Cassette End
//			m_spolls.push_back(0x50); // Manual Unload
		}
		ok = true;
	}
	else if (_STRNICMP_("J", command.c_str()) == 0) {
		if (m_onWafCodes.size() < 1) {
			m_spolls.push_back(0x51); // Wafer End
		}
		else m_spolls.push_back(0x43); // Index Complete
		ok = true;
	}
	else if (_STRNICMP_("st", command.c_str()) == 0) {
		m_spolls.push_back(0x46);
		m_spolls.push_back(0x00);
		m_spolls.push_back(0x00);
		m_spolls.push_back(0x78);
		ok = true;
	}
	return ok;
}


bool comm_link::commsQuery(const std::string& command, std::string& reply)
{
	bool ok = false;
	m_outStream << command << " : " ;

	if (command.compare("B") == 0) { // Set up the responces based on the ticket.
//		static int nID = 0;
//		if (nID == 0) ticket_45411("b345671");
//		else if (nID == 1) ticket_45411("b456781");
//		nID ++;
		// review_192Sites("bQ7IS1147SHG1");
		spr_148484("bTTT-01");
	}

	Str2Str::iterator iter = m_cmds.find(command);
	if (iter != m_cmds.end()) {
		reply = iter->second;
		ok = true;
	}

	else if (command.compare("O") == 0) { // Get on wafer codes.
		if (m_onWafCodes.size() > 0) {
			reply = m_onWafCodes.back();
			m_onWafCodes.pop_back();
			ok = true;
		}
	}

	else if (command.compare("Q") == 0) { // Get on wafer codes.
		if (m_xyInfo.size() > 0) {
			reply = m_xyInfo.back();
			m_xyInfo.pop_back();
			ok = true;
		}
	}

	if (!ok) m_outStream << "FAILED" << std::endl;
	else     m_outStream << reply << std::endl;

	return ok;
}


bool comm_link::spr_148484(const std::string& bCmd)
{
	bool ok = true;

	m_outStream << "Initializing Wafer " << bCmd << " for Ticket # 45411" << std::endl;

	m_cmds.clear();
	m_spolls.clear();
	m_onWafCodes.clear();
	m_xyInfo.clear();

	m_use_J = true;

	m_cmds["B"]  = "BUF200SA ";
//	m_cmds["ku"] = "kuDUMMY-DUO-0982700788608140000000000000000000XN1100000000000000000000007N000000N00Y1000256249130305269262263308280303+8726921024918528200010000X1111100000000G26N050000020011YN1001000002599990300101";
	m_cmds["ku"] = "kuATRACS0904--80900171403896000000000000000000XN1100000000000000000000007N000000N00N1000+00+00+00+00+00+00+00+00+00+00+00+00+00+00+00+0000010000X1111100000000207N010000004000NN1501000103000020300000";

	m_cmds["H"]  = "H07";

//	m_spolls.push_back(0x46); // Wafer loading done

	m_cmds["b"]  = bCmd;
	m_cmds["ms"] = "msR ";
	m_cmds["X"] = "X011";

	m_onWafCodes.insert(m_onWafCodes.begin(), "OA"); m_xyInfo.insert(m_xyInfo.begin(), "QY335X292");
	m_onWafCodes.insert(m_onWafCodes.begin(), "OA"); m_xyInfo.insert(m_xyInfo.begin(), "QY335X298");

	m_onWafCodes.insert(m_onWafCodes.begin(), "OA"); m_xyInfo.insert(m_xyInfo.begin(), "QY335X292");
	m_onWafCodes.insert(m_onWafCodes.begin(), "OA"); m_xyInfo.insert(m_xyInfo.begin(), "QY335X298");

	m_onWafCodes.insert(m_onWafCodes.begin(), "OA"); m_xyInfo.insert(m_xyInfo.begin(), "QY335X292");
	m_onWafCodes.insert(m_onWafCodes.begin(), "OA"); m_xyInfo.insert(m_xyInfo.begin(), "QY335X298");

	m_onWafCodes.insert(m_onWafCodes.begin(), "OA"); m_xyInfo.insert(m_xyInfo.begin(), "QY335X292");
	m_onWafCodes.insert(m_onWafCodes.begin(), "OA"); m_xyInfo.insert(m_xyInfo.begin(), "QY335X298");

	m_onWafCodes.insert(m_onWafCodes.begin(), "OA"); m_xyInfo.insert(m_xyInfo.begin(), "QY335X292");
	m_onWafCodes.insert(m_onWafCodes.begin(), "OA"); m_xyInfo.insert(m_xyInfo.begin(), "QY335X298");


	return ok;
}


bool comm_link::review_192Sites(const std::string& bCmd)
{
	bool ok = true;

	m_outStream << "Initializing Wafer " << bCmd << " for Ticket # review 192 Sites" << std::endl;

	m_cmds.clear();
	m_spolls.clear();
	m_onWafCodes.clear();
	m_xyInfo.clear();

	m_use_J = true;

	m_cmds["B"]  = "BUF200";
	m_cmds["ku"] = "kuVERAM4H     81800093500960000000000000000000XN1120000000000000000+00+00N000000N00Y1000+00+00+00+00+00+00+00+00+00+00+00+00+00+00+00+0065535000X1999900000000F99N00000000100000N5002000101013052640000";

	m_cmds["H"]  = "H99";

	m_spolls.push_back(0x78); // Wafer loading done
	m_spolls.push_back(0x46); // Wafer loading done

	m_cmds["b"]  = bCmd;
	m_cmds["ms"] = "msI ";
	m_cmds["X"] = "X071";

	m_onWafCodes.insert(m_onWafCodes.begin(), "O@@@@OOOO@@LOOOOO@HOOOOOO@OOOOOOOLOOOOOOOOOOOOOOO"); m_xyInfo.insert(m_xyInfo.begin(), "QY009X023");

	return ok;
}

bool comm_link::spr_134182(const std::string& bCmd)
{
	bool ok = true;

	m_outStream << "Initializing Wafer " << bCmd << " for SPR# 134182" << std::endl;

	m_cmds.clear();
	m_spolls.clear();
	m_onWafCodes.clear();
	m_xyInfo.clear();

	m_use_J = false;

	m_cmds["B"]  = "BUF190   ";
	m_cmds["ku"] = "kuRB465-4D-ET-61800248001980000000000000000000XN1100000000000000000-37019N000000N00Y0850+08+21+04+21+00+21-04+21-08+21-13+17-09+17-05+1700010000X0111100000000441N010010010011NY2003000102099990300000";

	m_cmds["H"]  = "H07";

	m_spolls.push_back(0x46); // Wafer loading done

	m_cmds["b"]  = bCmd;
	m_cmds["ms"] = "msR ";

	m_onWafCodes.insert(m_onWafCodes.begin(), "OA"); m_xyInfo.insert(m_xyInfo.begin(), "QY335X292");
	m_onWafCodes.insert(m_onWafCodes.begin(), "OC"); m_xyInfo.insert(m_xyInfo.begin(), "QY335X294");
	m_onWafCodes.insert(m_onWafCodes.begin(), "OB"); m_xyInfo.insert(m_xyInfo.begin(), "QY335X296");
	m_onWafCodes.insert(m_onWafCodes.begin(), "OA"); m_xyInfo.insert(m_xyInfo.begin(), "QY335X298");

	m_onWafCodes.insert(m_onWafCodes.begin(), "OA"); m_xyInfo.insert(m_xyInfo.begin(), "QY335X292");
	m_onWafCodes.insert(m_onWafCodes.begin(), "OC"); m_xyInfo.insert(m_xyInfo.begin(), "QY335X294");
	m_onWafCodes.insert(m_onWafCodes.begin(), "OB"); m_xyInfo.insert(m_xyInfo.begin(), "QY335X296");
	m_onWafCodes.insert(m_onWafCodes.begin(), "OA"); m_xyInfo.insert(m_xyInfo.begin(), "QY335X298");

	m_onWafCodes.insert(m_onWafCodes.begin(), "OA"); m_xyInfo.insert(m_xyInfo.begin(), "QY335X292");
	m_onWafCodes.insert(m_onWafCodes.begin(), "OC"); m_xyInfo.insert(m_xyInfo.begin(), "QY335X294");
	m_onWafCodes.insert(m_onWafCodes.begin(), "OB"); m_xyInfo.insert(m_xyInfo.begin(), "QY335X296");
	m_onWafCodes.insert(m_onWafCodes.begin(), "OA"); m_xyInfo.insert(m_xyInfo.begin(), "QY335X298");

	m_onWafCodes.insert(m_onWafCodes.begin(), "OA"); m_xyInfo.insert(m_xyInfo.begin(), "QY335X292");
	m_onWafCodes.insert(m_onWafCodes.begin(), "OC"); m_xyInfo.insert(m_xyInfo.begin(), "QY335X294");
	m_onWafCodes.insert(m_onWafCodes.begin(), "OB"); m_xyInfo.insert(m_xyInfo.begin(), "QY335X296");
	m_onWafCodes.insert(m_onWafCodes.begin(), "OA"); m_xyInfo.insert(m_xyInfo.begin(), "QY335X298");

	m_onWafCodes.insert(m_onWafCodes.begin(), "OA"); m_xyInfo.insert(m_xyInfo.begin(), "QY335X292");
	m_onWafCodes.insert(m_onWafCodes.begin(), "OC"); m_xyInfo.insert(m_xyInfo.begin(), "QY335X294");
	m_onWafCodes.insert(m_onWafCodes.begin(), "OB"); m_xyInfo.insert(m_xyInfo.begin(), "QY335X296");
	m_onWafCodes.insert(m_onWafCodes.begin(), "OA"); m_xyInfo.insert(m_xyInfo.begin(), "QY335X298");

	return ok;
}

//////////////////// Unknown ticket responses, removed from code, but kept here for reference.

void comm_link::unknown_ticket(void)
{
	#if 0
	m_cmds["B"]  = "BUF200A  ";
	// m_cmds["ku"] = "kuGLI7138X16-NEW800339503228000000000000000000XN1100000000000000000030023N000000N00Y0800+00+00+00+00+00+00+00+00+00+00+00+00+00+00+00+0000930000X1111100000000G60N010010005011NY1010000101099990500000";
	// m_cmds["ku"] = "kuGLI7138X16-N80000339503228000000000000000000XN1100000000000000000030023N000000N00Y0800+00+00+00+00+00+00+00+00+00+00+00+00+00+00+00+0000930000X1111100000000G60N010010005011NY1010000101099990500000";
	m_cmds["ku"] = "kuDUMMY1      80901200012000000000000000000000XN1100000000000000000000007N000000N00Y1000256249130305269262263308280303+8726921024918548200010000X1111100000000448N050000020011YN0700750002599990880000";
	m_cmds["H"]  = "H48";
	m_cmds["b"]  = "b1231";
#endif
	m_cmds["B"]  = "BUF200A  ";
//	m_cmds["ku"] = "ku256l-4BU0NA180000419604210000000000000000000XN1100000000000000000000007N000000N00N1000+00+00+00+00+00+00+00+00+00+00+00+00+00+00+00+0000010000X1111100000000448N030010000011NY1503000002599990300000";
	m_cmds["ku"] = "kuPM6         60900353903549000000000000000000XN1100000000000000000009-25N000000N00Y1000+00+00+00+00+00+00+00+00+00+00+00+00+00+00+00+0001733000X1111100000000G65N010010010011NY1010000000199990500000";
	m_cmds["H"]  = "H65";

	m_spolls.clear();
//	m_spolls.push_back(0x51); // End of Wafer
	m_spolls.push_back(0x46);
//	m_spolls.push_back(0x43);

	m_onWafCodes.clear();
	m_xyInfo.clear();

	m_onWafCodes.insert(m_onWafCodes.begin(), "OH"); m_xyInfo.insert(m_xyInfo.begin(), "QY007X007");
	m_onWafCodes.insert(m_onWafCodes.begin(), "OH"); m_xyInfo.insert(m_xyInfo.begin(), "QY007X008");
	m_onWafCodes.insert(m_onWafCodes.begin(), "OL"); m_xyInfo.insert(m_xyInfo.begin(), "QY007X009");
	m_onWafCodes.insert(m_onWafCodes.begin(), "OL"); m_xyInfo.insert(m_xyInfo.begin(), "QY007X010");
	m_onWafCodes.insert(m_onWafCodes.begin(), "OL"); m_xyInfo.insert(m_xyInfo.begin(), "QY007X011");
	m_onWafCodes.insert(m_onWafCodes.begin(), "ON"); m_xyInfo.insert(m_xyInfo.begin(), "QY007X012");
	m_onWafCodes.insert(m_onWafCodes.begin(), "ON"); m_xyInfo.insert(m_xyInfo.begin(), "QY007X013");
	m_onWafCodes.insert(m_onWafCodes.begin(), "ON"); m_xyInfo.insert(m_xyInfo.begin(), "QY007X014");
	m_onWafCodes.insert(m_onWafCodes.begin(), "ON"); m_xyInfo.insert(m_xyInfo.begin(), "QY007X015");
	m_onWafCodes.insert(m_onWafCodes.begin(), "OO"); m_xyInfo.insert(m_xyInfo.begin(), "QY007X016");
	m_onWafCodes.insert(m_onWafCodes.begin(), "OO"); m_xyInfo.insert(m_xyInfo.begin(), "QY007X017");
	m_onWafCodes.insert(m_onWafCodes.begin(), "OO"); m_xyInfo.insert(m_xyInfo.begin(), "QY007X018");
	m_onWafCodes.insert(m_onWafCodes.begin(), "OO"); m_xyInfo.insert(m_xyInfo.begin(), "QY007X019");
	m_onWafCodes.insert(m_onWafCodes.begin(), "OO"); m_xyInfo.insert(m_xyInfo.begin(), "QY007X020");
	m_onWafCodes.insert(m_onWafCodes.begin(), "OO"); m_xyInfo.insert(m_xyInfo.begin(), "QY007X021");
	m_onWafCodes.insert(m_onWafCodes.begin(), "OO"); m_xyInfo.insert(m_xyInfo.begin(), "QY007X022");

#if 0
	m_onWafCodes.insert(m_onWafCodes.begin(), "OJJ@@"); m_xyInfo.insert(m_xyInfo.begin(), "QY-01X026");
	m_onWafCodes.insert(m_onWafCodes.begin(), "OOOOO"); m_xyInfo.insert(m_xyInfo.begin(), "QY001X028");
	m_onWafCodes.insert(m_onWafCodes.begin(), "O@OOO"); m_xyInfo.insert(m_xyInfo.begin(), "QY001X020");
	m_onWafCodes.insert(m_onWafCodes.begin(), "O@JOO"); m_xyInfo.insert(m_xyInfo.begin(), "QY003X012");
	m_onWafCodes.insert(m_onWafCodes.begin(), "OOOOO"); m_xyInfo.insert(m_xyInfo.begin(), "QY003X020");
	m_onWafCodes.insert(m_onWafCodes.begin(), "OOOOO"); m_xyInfo.insert(m_xyInfo.begin(), "QY003X028");
	m_onWafCodes.insert(m_onWafCodes.begin(), "OOOJ@"); m_xyInfo.insert(m_xyInfo.begin(), "QY003X036");
	m_onWafCodes.insert(m_onWafCodes.begin(), "OOOB@"); m_xyInfo.insert(m_xyInfo.begin(), "QY005X040");
	m_onWafCodes.insert(m_onWafCodes.begin(), "OOOOO"); m_xyInfo.insert(m_xyInfo.begin(), "QY005X032");
	m_onWafCodes.insert(m_onWafCodes.begin(), "OOOOO"); m_xyInfo.insert(m_xyInfo.begin(), "QY005X024");
	m_onWafCodes.insert(m_onWafCodes.begin(), "OOOOO"); m_xyInfo.insert(m_xyInfo.begin(), "QY005X016");
	m_onWafCodes.insert(m_onWafCodes.begin(), "O@HNO"); m_xyInfo.insert(m_xyInfo.begin(), "QY005X008");
	m_onWafCodes.insert(m_onWafCodes.begin(), "O@OOO"); m_xyInfo.insert(m_xyInfo.begin(), "QY007X008");
	m_onWafCodes.insert(m_onWafCodes.begin(), "OOOOO"); m_xyInfo.insert(m_xyInfo.begin(), "QY007X016");
#endif
#if 0
	m_onWafCodes.insert(m_onWafCodes.begin(), "OH"); m_xyInfo.insert(m_xyInfo.begin(), "QY-07X-09");
	m_onWafCodes.insert(m_onWafCodes.begin(), "OH"); m_xyInfo.insert(m_xyInfo.begin(), "QY-07X-08");
	m_onWafCodes.insert(m_onWafCodes.begin(), "OL"); m_xyInfo.insert(m_xyInfo.begin(), "QY-07X-07");
	m_onWafCodes.insert(m_onWafCodes.begin(), "OL"); m_xyInfo.insert(m_xyInfo.begin(), "QY-07X-06");
	m_onWafCodes.insert(m_onWafCodes.begin(), "ON"); m_xyInfo.insert(m_xyInfo.begin(), "QY-07X-05");
	m_onWafCodes.insert(m_onWafCodes.begin(), "ON"); m_xyInfo.insert(m_xyInfo.begin(), "QY-07X-04");
	m_onWafCodes.insert(m_onWafCodes.begin(), "ON"); m_xyInfo.insert(m_xyInfo.begin(), "QY-07X-03");
	m_onWafCodes.insert(m_onWafCodes.begin(), "OO"); m_xyInfo.insert(m_xyInfo.begin(), "QY-07X-02");
	m_onWafCodes.insert(m_onWafCodes.begin(), "OO"); m_xyInfo.insert(m_xyInfo.begin(), "QY-07X-01");
	m_onWafCodes.insert(m_onWafCodes.begin(), "OO"); m_xyInfo.insert(m_xyInfo.begin(), "QY-07X000");
	m_onWafCodes.insert(m_onWafCodes.begin(), "OO"); m_xyInfo.insert(m_xyInfo.begin(), "QY-07X001");
	m_onWafCodes.insert(m_onWafCodes.begin(), "ON"); m_xyInfo.insert(m_xyInfo.begin(), "QY-07X002");

	m_onWafCodes.insert(m_onWafCodes.begin(), "OA"); m_xyInfo.insert(m_xyInfo.begin(), "QY-03X006");
	m_onWafCodes.insert(m_onWafCodes.begin(), "OG"); m_xyInfo.insert(m_xyInfo.begin(), "QY-03X005");
	m_onWafCodes.insert(m_onWafCodes.begin(), "OO"); m_xyInfo.insert(m_xyInfo.begin(), "QY-03X004");
	m_onWafCodes.insert(m_onWafCodes.begin(), "OO"); m_xyInfo.insert(m_xyInfo.begin(), "QY-03X003");
	m_onWafCodes.insert(m_onWafCodes.begin(), "OO"); m_xyInfo.insert(m_xyInfo.begin(), "QY-03X002");
	m_onWafCodes.insert(m_onWafCodes.begin(), "OO"); m_xyInfo.insert(m_xyInfo.begin(), "QY-03X001");
	m_onWafCodes.insert(m_onWafCodes.begin(), "OO"); m_xyInfo.insert(m_xyInfo.begin(), "QY-03X000");
	m_onWafCodes.insert(m_onWafCodes.begin(), "OO"); m_xyInfo.insert(m_xyInfo.begin(), "QY-03X-01");
	m_onWafCodes.insert(m_onWafCodes.begin(), "OO"); m_xyInfo.insert(m_xyInfo.begin(), "QY-03X-02");
	m_onWafCodes.insert(m_onWafCodes.begin(), "OO"); m_xyInfo.insert(m_xyInfo.begin(), "QY-03X-03");
	m_onWafCodes.insert(m_onWafCodes.begin(), "OO"); m_xyInfo.insert(m_xyInfo.begin(), "QY-03X-04");
	m_onWafCodes.insert(m_onWafCodes.begin(), "OO"); m_xyInfo.insert(m_xyInfo.begin(), "QY-03X-05");
	m_onWafCodes.insert(m_onWafCodes.begin(), "OO"); m_xyInfo.insert(m_xyInfo.begin(), "QY-03X-06");
	m_onWafCodes.insert(m_onWafCodes.begin(), "OO"); m_xyInfo.insert(m_xyInfo.begin(), "QY-03X-07");
	m_onWafCodes.insert(m_onWafCodes.begin(), "ON"); m_xyInfo.insert(m_xyInfo.begin(), "QY-03X-08");
	m_onWafCodes.insert(m_onWafCodes.begin(), "OL"); m_xyInfo.insert(m_xyInfo.begin(), "QY-03X-09");
	m_onWafCodes.insert(m_onWafCodes.begin(), "OL"); m_xyInfo.insert(m_xyInfo.begin(), "QY-03X-10");
	m_onWafCodes.insert(m_onWafCodes.begin(), "OH"); m_xyInfo.insert(m_xyInfo.begin(), "QY-03X-11");

	m_onWafCodes.insert(m_onWafCodes.begin(), "OH"); m_xyInfo.insert(m_xyInfo.begin(), "QY001X-10");
	m_onWafCodes.insert(m_onWafCodes.begin(), "ON"); m_xyInfo.insert(m_xyInfo.begin(), "QY001X-09");
	m_onWafCodes.insert(m_onWafCodes.begin(), "OO"); m_xyInfo.insert(m_xyInfo.begin(), "QY001X-08");
	m_onWafCodes.insert(m_onWafCodes.begin(), "OO"); m_xyInfo.insert(m_xyInfo.begin(), "QY001X-07");
	m_onWafCodes.insert(m_onWafCodes.begin(), "OO"); m_xyInfo.insert(m_xyInfo.begin(), "QY001X-06");
	m_onWafCodes.insert(m_onWafCodes.begin(), "OO"); m_xyInfo.insert(m_xyInfo.begin(), "QY001X-05");
	m_onWafCodes.insert(m_onWafCodes.begin(), "OO"); m_xyInfo.insert(m_xyInfo.begin(), "QY001X-04");
	m_onWafCodes.insert(m_onWafCodes.begin(), "OO"); m_xyInfo.insert(m_xyInfo.begin(), "QY001X-03");
	m_onWafCodes.insert(m_onWafCodes.begin(), "OO"); m_xyInfo.insert(m_xyInfo.begin(), "QY001X-02");
	m_onWafCodes.insert(m_onWafCodes.begin(), "OO"); m_xyInfo.insert(m_xyInfo.begin(), "QY001X-01");
	m_onWafCodes.insert(m_onWafCodes.begin(), "OO"); m_xyInfo.insert(m_xyInfo.begin(), "QY001X000");
	m_onWafCodes.insert(m_onWafCodes.begin(), "OO"); m_xyInfo.insert(m_xyInfo.begin(), "QY001X001");
	m_onWafCodes.insert(m_onWafCodes.begin(), "OO"); m_xyInfo.insert(m_xyInfo.begin(), "QY001X002");
	m_onWafCodes.insert(m_onWafCodes.begin(), "OO"); m_xyInfo.insert(m_xyInfo.begin(), "QY001X003");
	m_onWafCodes.insert(m_onWafCodes.begin(), "OG"); m_xyInfo.insert(m_xyInfo.begin(), "QY001X004");
	m_onWafCodes.insert(m_onWafCodes.begin(), "OC"); m_xyInfo.insert(m_xyInfo.begin(), "QY001X005");
	m_onWafCodes.insert(m_onWafCodes.begin(), "OC"); m_xyInfo.insert(m_xyInfo.begin(), "QY001X006");
	m_onWafCodes.insert(m_onWafCodes.begin(), "OA"); m_xyInfo.insert(m_xyInfo.begin(), "QY001X007");

	m_onWafCodes.insert(m_onWafCodes.begin(), "OA"); m_xyInfo.insert(m_xyInfo.begin(), "QY005X005");
	m_onWafCodes.insert(m_onWafCodes.begin(), "OA"); m_xyInfo.insert(m_xyInfo.begin(), "QY005X004");
	m_onWafCodes.insert(m_onWafCodes.begin(), "OC"); m_xyInfo.insert(m_xyInfo.begin(), "QY005X003");
	m_onWafCodes.insert(m_onWafCodes.begin(), "OC"); m_xyInfo.insert(m_xyInfo.begin(), "QY005X002");
	m_onWafCodes.insert(m_onWafCodes.begin(), "OG"); m_xyInfo.insert(m_xyInfo.begin(), "QY005X001");
	m_onWafCodes.insert(m_onWafCodes.begin(), "OG"); m_xyInfo.insert(m_xyInfo.begin(), "QY005X000");
	m_onWafCodes.insert(m_onWafCodes.begin(), "OG"); m_xyInfo.insert(m_xyInfo.begin(), "QY005X-01");
	m_onWafCodes.insert(m_onWafCodes.begin(), "O0"); m_xyInfo.insert(m_xyInfo.begin(), "QY005X-02");
	m_onWafCodes.insert(m_onWafCodes.begin(), "OO"); m_xyInfo.insert(m_xyInfo.begin(), "QY005X-03");
	m_onWafCodes.insert(m_onWafCodes.begin(), "OO"); m_xyInfo.insert(m_xyInfo.begin(), "QY005X-04");
	m_onWafCodes.insert(m_onWafCodes.begin(), "OO"); m_xyInfo.insert(m_xyInfo.begin(), "QY005X-05");
	m_onWafCodes.insert(m_onWafCodes.begin(), "OG"); m_xyInfo.insert(m_xyInfo.begin(), "QY005X-06");
#endif

}
#if 0
	m_cmds["ku"] = "kuDUMMY-DUO-0982700788608140000000000000000000XN1100000000000000000000007N000000N00Y1000256249130305269262263308280303+8726921024918528200010000X1111100000000G26N050000020011YN1001000002599990300101";
	m_cmds["ku"] = "kuVERAM4H     81800093500960000000000000000000XN1120000000000000000+00+00N000000N00Y1000+00+00+00+00+00+00+00+00+00+00+00+00+00+00+00+0065535000X1999900000000F99N00000000100000N5002000101013052640000";
	m_cmds["ku"] = "kuDUMMY1      80901200012000000000000000000000XN1100000000000000000000007N000000N00Y1000256249130305269262263308280303+8726921024918548200010000X1111100000000448N050000020011YN0700750002599990880000";
    m_cmds["ku"] = "kuPM6         60900353903549000000000000000000XN1100000000000000000009-25N000000N00Y1000+00+00+00+00+00+00+00+00+00+00+00+00+00+00+00+0001733000X1111100000000G65N010010010011NY1010000000199990500000";
#endif

