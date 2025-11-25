#include <cmos_curi_platform.h>
#include <cmos_curi_communications.h>
#include <iostream>
#include <fstream>
#include <sstream>
#include <TTLPinData.h>

CMOS_CURI_REGISTER_COMMS curi_register_communications(curi::plugins::comms_controller& ctrl); 
CMOS_CURI_CLEAR_COMMS curi_clear_communications(curi::plugins::comms* commPtr);

bool getEnv(const std::string& token, std::string& env);
void strReplace(std::string& str, int fromCh, int toCh);
bool validateFile(const std::string& testFile, const std::string& defaultPath, const std::string& fileExt, std::string& validatedFile);

bool fileExists(const std::string& fileName)
{
	DWORD dwAttrib = GetFileAttributes(fileName.c_str());
	return (dwAttrib != 0xffffffff ? true : false);
}

void strReplace(std::string& str, int fromCh, int toCh)
{
	std::string::iterator sIter;
	for (sIter = str.begin(); sIter != str.end(); sIter++) if (*sIter == fromCh) *sIter = toCh;
}

bool validateFile(const std::string& testFile, const std::string& defaultPath, const std::string& fileExt, std::string& validatedFile)
{
	bool foundFile = false;

	std::string chkF(testFile);

	if (fileExists(chkF)) foundFile = true;

	// Now try <defaultPath><testFile>

	if (!foundFile) {
		chkF = defaultPath + std::string("/") + testFile;
		if (fileExists(chkF)) foundFile = true;
	}
	

	// Now try <defaultPath><testFile><fileExt>
	if (!foundFile) {
		chkF += fileExt;
		if (fileExists(chkF)) foundFile = true;
	}

	// Now try <testFile><fileExt>
	if (!foundFile) {
		chkF = testFile;
		chkF += fileExt;
		if (fileExists(chkF)) foundFile = true;
	}

	if (foundFile) {
		strReplace(chkF, '\\', '/');
		validatedFile = chkF;
	}

	return foundFile;
}

bool getEnv(const std::string& token, std::string& env)
{
	bool l_foundEnv = false;

// #if (defined(WIN32) || defined(_WINDOWS)) // Might move to header define
	TCHAR *envParam;
	TCHAR smallBuf[8];
	DWORD dwLen = GetEnvironmentVariable(token.c_str(), smallBuf, 0);

	if (dwLen > 0) { // We have an environment variable, so get it
		if ((envParam = new TCHAR [dwLen+2]) != NULL) {
			dwLen = GetEnvironmentVariable(token.c_str(), envParam, (dwLen+2));
			if (dwLen > 0) {
				env = envParam;
				l_foundEnv = true;
			}
			delete [] envParam;
		}
	}

// #else
//	char *ep = getenv(token.c_str());
//
//	if (ep) {
//		env = (const char *) ep;
//		l_foundEnv = true;
//	}
//#endif // _WIN32

	return l_foundEnv;
}



class comm_link : public curi::plugins::comms {
private:
	curi::plugins::comms_controller& m_ctrl;
	std::string m_pinFile;
	ASL_HANDLER_PORT::C_ASL_TTL m_ttlPins;
	std::stringstream m_errorStream;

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
	bool directCommand(const std::string& command, std::string& reply);
private:

};

comm_link::comm_link(curi::plugins::comms_controller& ctrl) : m_ctrl(ctrl) 
{
	m_pinFile = "";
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
	bool ok = true;

	m_pinFile = "";
	try { m_errorStream.clear(); } catch (...) {}

	std::string l_env = "";
	if (!getEnv("CSC_VATE_BASE", l_env)) l_env = "C:\\ASL_NT";
	
	l_env += "\\System\\handler";

	std::string l_pfDir = m_ctrl.getValue("PinFileDir", l_env);
	std::string l_pf = m_ctrl.getValue("PinFile", std::string("Standard.pin"));
	std::string l_boardType = m_ctrl.getValue("BoardType", std::string("PCI"));

	ok = validateFile(l_pf, l_pfDir, ".pin", m_pinFile);

	if (ok) {
		std::ifstream l_pinStream(m_pinFile.c_str(), std::ifstream::in | std::ifstream::binary);
		if (l_pinStream.is_open()) {
			ok = m_ttlPins.scan(l_pinStream, m_errorStream);
			l_pinStream.close();
		}
	}

	// Now retrieve the mapmem area "TTL MAPMEM AREA"


	std::string strVal("");
	bool l_isPCI = true;
#ifndef EMULATE_READ_WRITE_TO_PORT
	if (ok) ok = m_ctrl.getS("TTL ASL PCI CARD", strVal);
	if (_STRNICMP_("false", strVal.c_str()) == 0) l_isPCI = false;

	strVal  = "";
	// strVal = m_ctrl.getValue("TTL MAPMEM AREA", "0xCC"); // Use this if we want a default value
	if (ok) ok = m_ctrl.getS("TTL MAPMEM AREA", strVal);

	if (ok) {
		uint32_t bAddr = 0;
		sscanf(strVal.c_str(), "%li", &bAddr);
		m_ttlPins.baseAddr(bAddr);
	}
#else
	m_ttlPins.baseAddr(1);
#endif

	if (ok) ok = m_ttlPins.resetAllLines(l_isPCI);

	if (ok) {
		char buffer[256];
		sprintf(buffer, "%u", m_ttlPins.numSites());
		m_ctrl.setS("Current Equipment:Sites Supported", buffer);
	}

	if (ok) {
		if (m_ctrl.getS("Deep Debug", strVal)) {
			if (_STRNICMP_("true", strVal.c_str()) == 0) m_ttlPins.showDebugInfo(true);
		}
	}

	return ok;
}

bool comm_link::clearComms(bool fullClear)
{
	bool ok = true;
	return ok;
}

bool comm_link::settingUpdated(const std::string& token)
{
	return true;
}

bool comm_link::directCommand(const std::string& command, CURI_LONG& reply)
{
	bool ok = true;

	return ok;
}

bool comm_link::directCommand(const std::string& command, unsigned char& reply)
{
	bool ok = true;

	return ok;
}


bool comm_link::directCommand(const std::string& command, std::string& reply)
{
	bool ok = true;

	return ok;
}



bool comm_link::commsRead(std::string& reply)
{
	bool ok = true;
	// Just turning on all start test for the moment.
	if (_STRNICMP_("START TEST", reply.c_str()) == 0) {
		uint32_t sot = 0, retest = 0, eow = 0;
		if (m_ttlPins.showDebugInfo()) m_ttlPins.getOutputStream()  << "Read SOT Sequence... ";
		m_ttlPins.readData(sot, retest, eow);
		char buffer[2048];
		memset(buffer, 0, sizeof(buffer));
		sprintf(buffer, "0x%lX 0x%lX 0x%lX", sot, retest, eow);
		reply = buffer;
		if (m_ttlPins.showDebugInfo()) m_ttlPins.getOutputStream()  << buffer << std::endl;
		ok = true;
	}

	return ok;
}

bool comm_link::commsWrite(const std::string& command)
{
	bool ok = false;
    size_t loc;
    std::string wData(command);
	std::string reply("");
	std::string seqName("");
	// std::cerr << "Perform write: " << command << std::endl;

    if ((loc = command.find_first_of(":")) != std::string::npos) {
        seqName = command.substr(0, loc);
        wData = command.substr(loc+1, std::string::npos);
    }

	if (_STRNICMP_("END TEST", seqName.c_str()) == 0) {
		std::istringstream l_is(wData);
		uint32_t l_site = 0;
		uint32_t l_data = 0;
		std::string l_str("");
		bool l_resetLead = false;
		bool l_resetTrail = false;
		if (m_ttlPins.showDebugInfo()) m_ttlPins.getOutputStream()  << "EOT: " << command << std::endl;
		

		// hack using so many string compares, but it is quick and easy.
		if (_STRNICMP_("END TEST LATCH", seqName.c_str()) == 0) {
			l_resetLead = true;
			l_resetTrail = true;
		}
		else if (_STRNICMP_("END TEST FIRST", seqName.c_str()) == 0) l_resetLead = true;
		else if (_STRNICMP_("END TEST LAST", seqName.c_str()) == 0) l_resetTrail = true;

		if (m_ttlPins.showDebugInfo()) m_ttlPins.getOutputStream() << "clearWriteData()...";

		m_ttlPins.clearWriteData(); // Just to be sure.

		if (m_ttlPins.showDebugInfo()) m_ttlPins.getOutputStream() << "Done"<< std::endl;

		while (!l_is.eof()) {
			l_is >> l_str;
			size_t sitePos = l_str.find_first_of(",;:", 0);
			if (sitePos != std::string::npos) {
				sscanf(l_str.substr(0, sitePos).c_str(), "%ld", &l_site);
				sscanf(l_str.substr(sitePos+1).c_str(), "%lx", &l_data);
			}
			else sscanf(l_str.c_str(), "%lx", &l_data);

			m_ttlPins.setWriteData(l_data, l_site);
		}
		if (m_ttlPins.showDebugInfo()) m_ttlPins.getOutputStream() << "start writeData()...";
		ok = m_ttlPins.writeData(l_resetLead, l_resetTrail);
		if (m_ttlPins.showDebugInfo()) m_ttlPins.getOutputStream() << "done" << std::endl;
	}

	return ok;
}


bool comm_link::commsQuery(const std::string& command, std::string& reply)
{
	bool ok = false;

	if (_STRNICMP_("Sites Supported?", command.c_str()) == 0) {
		char buffer[256];
		sprintf(buffer, "%u", m_ttlPins.numSites());
		reply = buffer;
		ok = true;
	}
	else {
		ok = commsWrite(command);
		if (ok) ok = commsRead(reply);
	}

	return ok;
}
