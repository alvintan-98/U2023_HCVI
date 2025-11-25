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
	TEL_MODE,
	P849_MODE,
        AETRIUM_55vxMEMS,
        TWAC,
		RASCO
};

class comm_link : public curi::plugins::comms {
private:
	curi::plugins::comms_controller& m_ctrl;
	NEXT_STEP_IS m_nextIs;
	std::vector<std::string> m_simpleFifo;
	loopbackMode m_mode;
	bool m_showDebugInfo;
	uint32_t m_nextSrq;
	uint32_t m_maxLoop;
	bool m_sendFirst;
	bool m_sentTS;

public:
	comm_link(curi::plugins::comms_controller& ctrl);

	// Overloaded curi::plugins::comms class functions.
	bool initComms(void);
	bool clearComms(bool fullClear);

	bool settingUpdated(const std::string& token);

	bool commsRead(std::string& reply);
	bool commsWrite(const std::string& command);
	bool commsQuery(const std::string& command, std::string& reply);

	bool directCommand(const std::string& command, std::string& reply);
	bool directCommand(const std::string& command, CURI_LONG& reply);
	bool directCommand(const std::string& command, unsigned char& reply);

	bool prepTelStack(const std::string& command);
	bool prepEG40xxStack(const std::string& command);
	bool prepEG20xxStack(const std::string& command);
	bool prepP849Stack(const std::string& command);
        bool prep55vxMemsStack(const std::string& command);
        bool prepTwacStack(const std::string& command);
        bool prepRascoStack(const std::string& command);

};

comm_link::comm_link(curi::plugins::comms_controller& ctrl) : m_ctrl(ctrl) 
{
	m_mode = MODE_NOT_SET;
	m_nextIs = NOT_SET;
	m_simpleFifo.clear();
	m_showDebugInfo = false;
	m_nextSrq = 0x00;
        m_maxLoop = 5;
		m_sendFirst = false;
		m_sentTS = false;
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
	if (m_ctrl.getS("Loopback Mode", l_mode)) {
		if(_STRNICMP_("EG20xx", l_mode.c_str()) == 0) m_mode = EG20xx_MODE;
		else if(_STRNICMP_("TEL", l_mode.c_str()) == 0) m_mode = TEL_MODE;
		else if (_STRNICMP_("EG40xx", l_mode.c_str()) == 0) m_mode = EG40xx_MODE;
		else if (_STRNICMP_("p849", l_mode.c_str()) == 0) {
			m_mode = P849_MODE;
		}
		else if (_STRNICMP_("55vxMems", l_mode.c_str()) == 0) {
                        m_mode = AETRIUM_55vxMEMS;
		}
		else if (_STRNICMP_("TWAC", l_mode.c_str()) == 0) {
                        m_mode = TWAC;
	                // m_simpleFifo.push_back("SETUP(PROBER=1)");
                       
		}
		else if (_STRNICMP_("Rasco", l_mode.c_str()) == 0) {
                        m_mode = RASCO;
                       
		}
	}

	if (m_ctrl.getS("ShowDebugInfo", l_mode)) {
		if(_STRNICMP_("true", l_mode.c_str()) == 0) m_showDebugInfo = true;
	}

	if (m_ctrl.getS("Max Loopback Device Loop", l_mode)) {
		if (1 != sscanf(l_mode.c_str(), "%u", &m_maxLoop)) m_maxLoop = 5;
	}
	return true;
}

bool comm_link::clearComms(bool fullClear)
{
	if (m_simpleFifo.size() > 0) m_simpleFifo.clear();
	// if (TWAC == m_mode) m_simpleFifo.push_back("SETUP(PROBER=1)");
	return true;
}

bool comm_link::settingUpdated(const std::string& token)
{
	return true;
}

bool comm_link::directCommand(const std::string& command, std::string& reply)
{   
    bool ok = true;

    if (m_showDebugInfo) {
        if (_STRNICMP_("ACK", command.c_str()) == 0) std::cout << "ACK" << std::endl;
        else if (_STRNICMP_("NACK", command.c_str()) == 0) std::cout << "ACK" << std::endl;
    }
    
    
    return ok;
}


bool comm_link::directCommand(const std::string& command, CURI_LONG& reply)
{
	bool ok = true;

	if   (_STRNICMP_("SERIAL_POLL", command.c_str()) == 0) {
		if ((m_mode == EG20xx_MODE) || (m_mode == EG40xx_MODE)|| (m_mode == RASCO)) reply = 0x40;
		else if (m_mode == TEL_MODE) {
			reply = m_nextSrq;
			m_nextSrq = 0x00;
		}
		else if (m_mode == AETRIUM_55vxMEMS) {
			reply = m_nextSrq;
			m_nextSrq &= 0xBF;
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
		if ((m_mode == EG20xx_MODE) || (m_mode == EG40xx_MODE)) reply = 0x40;
		else if (m_mode == TEL_MODE) {
			reply = (unsigned char) m_nextSrq;
			m_nextSrq = 0x00;
		}
		else if (m_mode == AETRIUM_55vxMEMS) {
			reply = (unsigned char) (m_nextSrq & 0x0FF);
			m_nextSrq &= 0xBF;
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
		ok = true;
		reply = m_simpleFifo[0];
                if (m_mode == TWAC) {
                    if ( reply.compare(0, 2, "TS") == 0) m_sentTS = true;
                    // emulating multiple polling loop
                    if (reply.length() == 0) ok = false;
                }
		m_simpleFifo.erase(m_simpleFifo.begin());
	}

	if (m_showDebugInfo) std::cout << "Read " << (ok ? "OK: " : "Failed: ") << reply << std::endl;
	return ok;
}

bool comm_link::commsWrite(const std::string& command)
{
	bool ok = false;

	if (TEL_MODE == m_mode)         ok = prepTelStack(command);
	else if (EG40xx_MODE == m_mode) ok = prepEG40xxStack(command);
	else if (EG20xx_MODE == m_mode) ok = prepEG20xxStack(command);
	else if (P849_MODE == m_mode)   ok = prepP849Stack(command);
	else if (AETRIUM_55vxMEMS == m_mode)   ok = prep55vxMemsStack(command);
	else if (TWAC == m_mode)   ok = prepTwacStack(command);
	else if (RASCO == m_mode)   ok = prepRascoStack(command);

	if (m_showDebugInfo) std::cout << "Write "  << (ok ? "OK: " : "Failed: ") << command << std::endl;
	return ok;
}



bool comm_link::prepTelStack(const std::string& command)
{
	bool ok = true;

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

	return ok;
}

bool comm_link::prepEG40xxStack(const std::string& command)
{
	bool ok = true;
	std::cout << "Command: " << command << std::endl;

	if      (command.compare("ID") == 0) { m_simpleFifo.push_back("4090..EGCMD-000-6.0.01-0009a.HU00080687"); }
	else if (command.compare("SM15M0000101000010") == 0) {
		//	m_simpleFifo.push_back("4090..EGCMD-000-6.0.01-0009a.HU00080687"); 
	}
	else if (command.compare("WME1") == 0) {}
	else if (command.compare("SM57U0") == 0) {}
	else if (command.compare("SM67C0") == 0) {}
	else if (command.compare("SM78W0D0") == 0) {}
	else if (command.compare("$?PCOF") == 0) {
		m_nextSrq = 0x40;
		m_simpleFifo.push_back("N96X0Y0X1Y0X2Y0X3Y0X4Y0X5Y0X6Y0X7Y0X8Y0X9Y0X10Y0X11Y0X12Y0X13Y0X14Y0X15Y0X16Y0X17Y0X18Y0X19Y0X20Y0X21Y0X22Y0X23Y0X0Y1X1Y1X2Y1X3Y1X4Y1X5Y1X6Y1X7Y1X8Y1X9Y1X10Y1X11Y1X12Y1X13Y1X14Y1X15Y1X16Y1X17Y1X18Y1X19Y1X20Y1X21Y1X22Y1X23Y1X0Y2X1Y2X2Y2X3Y2X4Y2X5Y2X6Y2X7Y2X8Y2X9Y2X10Y2X11Y2X12Y2X13Y2X14Y2X15Y2X16Y2X17Y2X18Y2X19Y2X20Y2X21Y2X22Y2X23Y2X0Y3X1Y3X2Y3X3Y3X4Y3X5Y3X6Y3X7Y3X8Y3X9Y3X10Y3X11Y3X12Y3X13Y3X14Y3X15Y3X16Y3X17Y3X18Y3X19Y3X20Y3X21Y3X22Y3X23Y3"); 
	}
	else if (command.compare("?SM11") == 0) {
		m_nextSrq = 0x40;
		m_simpleFifo.push_back("SM11Q2"); 
	}
	else if (command.compare("?SM3") == 0) {
		m_nextSrq = 0x40;
		m_simpleFifo.push_back("SM3F90"); 
	}
	else if (command.compare("?SP4") == 0) {
		m_nextSrq = 0x40;
		m_simpleFifo.push_back("SP4150"); 
	}
	else if (command.compare("*?SP29") == 0) {
		m_nextSrq = 0x40;
		m_simpleFifo.push_back("SP29X112.203Y139.763X1Y1X112.203Y139.763"); 
	}
	else if (command.compare("?R") == 0) {
		m_nextSrq = 0x40;
		m_simpleFifo.push_back("C4S8F1R1W0P0E0A0"); 
	}
	else if (command.compare("?C") == 0) {
		m_nextSrq = 0x40;
		m_simpleFifo.push_back("CP0L1S1R1W"); 
	}
	else if (command.compare("?S") == 0) {
		m_nextSrq = 0x40;
		m_simpleFifo.push_back("SZDW0C0"); 
	}
	else if (command.compare("BA") == 0) {
		m_nextSrq = 0x40;
		//			m_simpleFifo.push_back("TFX-22y-1,0,49152,4292870399"); 
		m_simpleFifo.push_back("TFX-22y-1,0,49152,4292870399"); 
	}
	else if (command.compare("?W2") == 0) {
		m_nextSrq = 0x40;
		m_simpleFifo.push_back("G4V492.1"); // 3B_082010_1"); 
	}
	else if (_STRNICMP_("?W0", command.c_str()) == 0) {
		m_nextSrq = 0x40;
		static int wafNum = 0;
		wafNum++;
		char buffer[256];
		sprintf(buffer, "MikeB-%d-scribe", wafNum);
		m_simpleFifo.push_back(buffer);
	}
	else if (command.compare("?W3") == 0) {
		m_nextSrq = 0x40;
		m_simpleFifo.push_back("31"); 
	}
	else if (command.compare("?W1") == 0) {
		m_nextSrq = 0x40;
		m_simpleFifo.push_back(""); 
	}
	else if (command.compare(0, 2, "?W") == 0) {
		m_nextSrq = 0x40;
		m_simpleFifo.push_back("G4V492-01B7"); // 3B_082010_1-6"); 
	}
	else if (_STRNICMP_("ET", command.c_str()) == 0) {
		static int devCnt = 0;
		devCnt++;
		m_nextSrq = 0x40;
		if (devCnt > 10) {
			// m_simpleFifo.push_back("PCP1L1");
			m_simpleFifo.push_back("PC");
		        m_simpleFifo.push_back("TSX-22y-1,0,49152,4292870399"); 
			m_sendFirst = true;
			devCnt = 0;
		}
		//			m_simpleFifo.push_back("TSX2Y-1,50331648,8323072,524032"); 
		//			m_simpleFifo.push_back("TSX-22Y7,4043309024,4294508543,4294966527"); 
		//			m_simpleFifo.push_back("TSX3Y3,4278194175,2147418175,16776960"); 
		//			m_simpleFifo.push_back("TSX-21Y3,4193280,4290789375,4294959359"); 
		//			m_simpleFifo.push_back("TSX-22Y7,4043309024,4294508543,4294966527"); 
		//			m_simpleFifo.push_back("TSX2Y7,4278714367,4294905855,536870671"); 
		//			m_simpleFifo.push_back("TSX3Y11,4280287231,4294909951,1073741631"); 
		//			m_simpleFifo.push_back("TSX-21Y11,4278190078,4294901759,4294967039"); /**/
		//			m_simpleFifo.push_back("TSX-21Y11,4294967295,4294967295,4294967295"); 
		else m_simpleFifo.push_back("TSX2Y23,4294967295,4294967295,2147483647"); 
		//			m_simpleFifo.push_back(""); 
	}
	else ok = false;
	return ok;
}

bool comm_link::prepEG20xxStack(const std::string& command)
{
	bool ok = true;
	std::cout << "Command: " << command << std::endl;

	if      (command.compare("ID") == 0) { m_simpleFifo.push_back("2010..EGCMD-000-6.0.01-0009a.HU00080687"); }
	else if (command.compare("SM15M0000101000010") == 0) {
		//	m_simpleFifo.push_back("4090..EGCMD-000-6.0.01-0009a.HU00080687"); 
	}
	else if (command.compare("WME1") == 0) {}
	else if (command.compare("SM57U0") == 0) {}
	else if (command.compare("SM67C0") == 0) {}
	else if (command.compare("SM78W0D0") == 0) {}
	else if (command.compare("?L") == 0) {
		m_nextSrq = 0x40;
		m_simpleFifo.push_back("L2"); // 2 site
	}
	else if (command.compare("?SM11") == 0) {
		m_nextSrq = 0x40;
		m_simpleFifo.push_back("SM11Q2"); 
	}
	else if (command.compare("?SM3") == 0) {
		m_nextSrq = 0x40;
		m_simpleFifo.push_back("SM3F90"); 
	}
	else if (command.compare("?SP4") == 0) {
		m_nextSrq = 0x40;
		m_simpleFifo.push_back("SP4150"); 
	}
	else if (command.compare("*?SP29") == 0) {
		m_nextSrq = 0x40;
		m_simpleFifo.push_back("SP29X112.203Y139.763X1Y1X112.203Y139.763"); 
	}
	else if (command.compare("?R") == 0) {
		m_nextSrq = 0x40;
		m_simpleFifo.push_back("C4S8F1R1W0P0E0A0"); 
	}
	else if (command.compare("?C") == 0) {
		m_nextSrq = 0x40;
		m_simpleFifo.push_back("CP0L1S1R1W"); 
	}
	else if (command.compare("?S") == 0) {
		m_nextSrq = 0x40;
		m_simpleFifo.push_back("SZDW0C0"); 
	}
	else if (command.compare("BA") == 0) {
		m_nextSrq = 0x40;
		//			m_simpleFifo.push_back("TFX-22y-1,0,49152,4292870399"); 
		m_simpleFifo.push_back("TFX2Y-1,3"); 
	}
	else if (command.compare("?W2") == 0) {
		m_nextSrq = 0x40;
		m_simpleFifo.push_back("G4V492.1"); // 3B_082010_1"); 
	}
	else if (_STRNICMP_("?W0", command.c_str()) == 0) {
		m_nextSrq = 0x40;
		static int wafNum = 0;
		wafNum++;
		char buffer[256];
		sprintf(buffer, "MikeB-%d-scribe", wafNum);
		m_simpleFifo.push_back(buffer);
	}
	else if (command.compare("?W3") == 0) {
		m_nextSrq = 0x40;
		m_simpleFifo.push_back("31"); 
	}
	else if (command.compare("?W1") == 0) {
		m_nextSrq = 0x40;
		m_simpleFifo.push_back(""); 
	}
	else if (command.compare(0, 2, "?W") == 0) {
		m_nextSrq = 0x40;
		m_simpleFifo.push_back("G4V492-01B7"); // 3B_082010_1-6"); 
	}
	else if (_STRNICMP_("ET", command.c_str()) == 0) {
		static int devCnt = 0;
		devCnt++;
		m_nextSrq = 0x40;
		if (devCnt > 10) {
			// m_simpleFifo.push_back("PCP1L1");
			m_simpleFifo.push_back("PC");
		        m_simpleFifo.push_back("TSX2Y-1,3"); 
			m_sendFirst = true;
			devCnt = 0;
		}
		//			m_simpleFifo.push_back("TSX2Y-1,50331648,8323072,524032"); 
		//			m_simpleFifo.push_back("TSX-22Y7,4043309024,4294508543,4294966527"); 
		//			m_simpleFifo.push_back("TSX3Y3,4278194175,2147418175,16776960"); 
		//			m_simpleFifo.push_back("TSX-21Y3,4193280,4290789375,4294959359"); 
		//			m_simpleFifo.push_back("TSX-22Y7,4043309024,4294508543,4294966527"); 
		//			m_simpleFifo.push_back("TSX2Y7,4278714367,4294905855,536870671"); 
		//			m_simpleFifo.push_back("TSX3Y11,4280287231,4294909951,1073741631"); 
		//			m_simpleFifo.push_back("TSX-21Y11,4278190078,4294901759,4294967039"); /**/
		//			m_simpleFifo.push_back("TSX-21Y11,4294967295,4294967295,4294967295"); 
		else m_simpleFifo.push_back("TSX2Y23,4294967295,4294967295,2147483647"); 
		//			m_simpleFifo.push_back(""); 
	}
	else ok = false;
	return ok;
}

bool comm_link::prepP849Stack(const std::string& command)
{
	bool ok = true;
	if      (command.length() == 0) ok = true; // TI sends empty string to test comms.
	else if      (command.compare("CE") == 0) { 
#if 1
            m_simpleFifo.push_back("L1");
#else
            if (m_maxLoop) { m_simpleFifo.push_back("1"); m_maxLoop--; }
            else m_simpleFifo.push_back("");
#endif
        }
	else if (command.compare(0, 2, "BA") == 0) {}
	else if (command.compare(0, 2, "AE") == 0) {}
	else if (command.compare("CZ numchucks?") == 0) {m_simpleFifo.push_back("1");}
	else if (command.compare("CZ numtestsites?") == 0) {m_simpleFifo.push_back("1");}
	else if (command.compare("CZ which?") == 0) {m_simpleFifo.push_back("1010 1010");}
	else if (command.compare("CZ id?") == 0) {m_simpleFifo.push_back("LTXC Emulation");}
	else if (command.compare("CF") == 0) {m_simpleFifo.push_back("1");}
	else if (command.compare("CZ chuckid?") == 0) {m_simpleFifo.push_back("1");}
	else if (command.compare("CZ x maintraypitch?") == 0) {m_simpleFifo.push_back("1.0");}
	else if (command.compare("CZ y maintraypitch?") == 0) {m_simpleFifo.push_back("1.0");}
	else if (command.compare("^CE") == 0) {m_simpleFifo.push_back("1");}
	else if (command.compare("AE start") == 0) ok = true;
	else ok = false;

	return ok;
}


bool comm_link::prepTwacStack(const std::string& command)
{
	bool ok = true;

        std::string t_ack("");
        std::string t_nack("");
    
        t_ack += (char) 0x06;
        t_nack += (char) 0x15;

        if (command.compare(0, 2, "TE") == 0) { 
 
            if (m_sentTS) m_simpleFifo.push_back(t_ack); 
            else m_simpleFifo.push_back(t_nack);
            m_sentTS = false;
            // m_simpleFifo.push_back(""); // just retrigger.
            // m_simpleFifo.push_back(""); // just retrigger.
            // m_simpleFifo.push_back(""); // just retrigger.
            // m_simpleFifo.push_back(""); // just retrigger.
            // m_simpleFifo.push_back("TS(PROBER=1 X=2 Y=2 ACT=00000001; )"); // just retrigger.
            // m_simpleFifo.push_back("TS(PROBER=1 X=0 Y=50 ACT=DEFBF7EF:EFEFFFFF:F7FFF7FF:F7EFDF78 TW_X=0 TW_Y=50; )");
            m_simpleFifo.push_back("TS(PROBER=1 X=-1 Y=49 ACT=FEFBF7FF:EFFFFFFF:F7FFFFFF:F7EFDF30 TW_X=-1 TW_Y=49; )");
            
        }
	else if (_STRNICMP_("INFO", command.c_str()) == 0) {
            // m_simpleFifo.push_back("BOW(PROBER=1 PROG=X320C50CM700 ROT=0 WAFID=J-1070745-01-H0 SOFFSET=0,0 )");
            m_simpleFifo.push_back("BOW(PROBER=1 PROG=X128MOCK ROT=0 WAFID=PF7194-02A7 MAXX=74 MAXY=81 SOFFSET=0,0|0,-10|4,15|4,5|4,-5|4,-15|4,-25|8,20|8,10|8,0|8,-10|8,-20|8,-30|12,25|12,15|12,5|12,-5|12,-15|12,-25|12,-35|16,25|16,15|16,5|16,-5|16,-15|16,-25|16,-35|20,30|20,20|20,10|20,0|20,-10|20,-20|20,-30|20,-40|24,28|24,18|24,8|24,-2|24,-12|24,-22|24,-32|24,-42|28,30|28,20|28,10|28,0|28,-10|28,-20|28,-30|28,-40|32,30|32,20|32,10|32,0|32,-10|32,-20|32,-30|32,-40|36,36|36,26|36,16|36,6|36,-4|36,-14|36,-24|36,-34|36,-44|40,30|40,20|40,10|40,0|40,-10|40,-20|40,-30|40,-40|44,30|44,20|44,10|44,0|44,-10|44,-20|44,-30|44,-40|48,30|48,20|48,10|48,0|48,-10|48,-20|48,-30|48,-40|52,30|52,20|52,10|52,0|52,-10|52,-20|52,-30|52,-40|56,25|56,15|56,5|56,-5|56,-15|56,-25|56,-35|60,25|60,15|60,5|60,-5|60,-15|60,-25|60,-35|64,20|64,10|64,0|64,-10|64,-20|64,-30|68,16|68,6|68,-4|68,-14|68,-24|72,5|72,-5|72,-15 REPROBE=NO )");
            //m_simpleFifo.push_back("TS(PROBER=1 X=1 Y=1 ACT=00000001; )"); // just trigger.
            m_simpleFifo.push_back("TS(PROBER=1 X=-1 Y=50 ACT=DEFBF7FF:EFEFFFFF:F7FFF7F7:F7EFDF30 TW_X=-1 TW_Y=50; )");
            m_simpleFifo.push_back("TS(PROBER=1 X=-1 Y=49 ACT=FEFBF7FF:EFFFFFFF:F7FFFFFF:F7EFDF30 TW_X=-1 TW_Y=49; )");
            m_simpleFifo.push_back("TS(PROBER=1 X=-1 Y=48 ACT=FEFFF7FF:EFFFFFFF:F7FFFFFF:F7EFDF38 TW_X=-1 TW_Y=48; )");
            m_simpleFifo.push_back("TS(PROBER=1 X=-1 Y=47 ACT=FFFFFFFF:FFFFFFFF:F7FFFFFF:F7F7CF38 TW_X=-1 TW_Y=47; )");
            m_simpleFifo.push_back("TS(PROBER=1 X=-1 Y=46 ACT=FFFFFFFF:FFFFFFFF:F7FFFFFF:F7F7CF38 TW_X=-1 TW_Y=46; )");
            m_simpleFifo.push_back("TS(PROBER=1 X=-1 Y=45 ACT=FFFFFFFF:FFFFFFFF:F7FFFFFB:FFF7CF38 TW_X=-1 TW_Y=45; )");
            // m_simpleFifo.push_back("TS(PROBER=1 X=-1 Y=44 ACT=FFFFFFFF:FFFFFFF7:FFFFFBFB:FFF7CF38 TW_X=-1 TW_Y=44; )");
            // m_simpleFifo.push_back("TS(PROBER=1 X=-1 Y=43 ACT=FFFDFFFF:FFFFFFF7:FFFFFBFB:FBF7EF38 TW_X=-1 TW_Y=43; )");
            // m_simpleFifo.push_back("TS(PROBER=1 X=-1 Y=42 ACT=EF7DFFF7:FFFFFFF7:FFFFFBFB:FBF7EFB8 TW_X=-1 TW_Y=42; )");
            // m_simpleFifo.push_back("TS(PROBER=1 X=-1 Y=41 ACT=6F7DFFF7:F7FFFFF7:FFFBFBFB:FBF7EF98 TW_X=-1 TW_Y=41; )");
            // m_simpleFifo.push_back("TS(PROBER=1 X=0 Y=41 ACT=6F7DFFF7:F7FFFFF7:FFFBFBFB:FBF7EFBC TW_X=0 TW_Y=41; )");
            // m_simpleFifo.push_back("TS(PROBER=1 X=0 Y=42 ACT=6F7DFFF7:FFFFFFF7:FFFFFBFB:FBF7EFB8 TW_X=0 TW_Y=42; )");
            // m_simpleFifo.push_back("TS(PROBER=1 X=0 Y=43 ACT=6F7DFFF7:FFFFFFF7:FFFFFBFB:FFF7EFB8 TW_X=0 TW_Y=43; )");
            // m_simpleFifo.push_back("TS(PROBER=1 X=0 Y=44 ACT=7FFFFFFF:FFFFFFF7:FFFFFBFB:FFF7EFB8 TW_X=0 TW_Y=44; )");
            // m_simpleFifo.push_back("TS(PROBER=1 X=0 Y=45 ACT=FFFFFFFF:FFFFFFFF:F7FFFFFF:FFF7CF38 TW_X=0 TW_Y=45; )");
            // m_simpleFifo.push_back("TS(PROBER=1 X=0 Y=46 ACT=FEFFFFFF:FFFFFFFF:F7FFFFFF:F7F7CF38 TW_X=0 TW_Y=46; )");
            // m_simpleFifo.push_back("TS(PROBER=1 X=0 Y=47 ACT=DEFFF7FF:FFFFFFFF:F7FFFFFF:F7FFDF38 TW_X=0 TW_Y=47; )");
            // m_simpleFifo.push_back("TS(PROBER=1 X=0 Y=48 ACT=DEFBF7FF:EFFFFFFF:F7FFFFFF:F7FFDF38 TW_X=0 TW_Y=48; )");
            // m_simpleFifo.push_back("TS(PROBER=1 X=0 Y=49 ACT=DEFBF7FF:EFFFFFFF:F7FFFFFF:F7EFDF78 TW_X=0 TW_Y=49; )");
            // m_simpleFifo.push_back("TS(PROBER=1 X=0 Y=50 ACT=DEFBF7EF:EFEFFFFF:F7FFF7FF:F7EFDF78 TW_X=0 TW_Y=50; )");
        }
	else if (_STRNICMP_("EQM(PROBER=1 MSG=\"B\"", command.c_str()) == 0) {
            m_simpleFifo.push_back("Btkf66    ");
        }
	else if (_STRNICMP_("EQM(PROBER=1 MSG=\"PV\"", command.c_str()) == 0) {
            m_simpleFifo.push_back("UF200 V306-DY");
            // m_simpleFifo.push_back("ZSETUP(PROBER=1)");
            m_simpleFifo.push_back("SETUP(PROBER=1)");
         
        }
	else if (_STRNICMP_("ZINFO", command.c_str()) == 0) {
            m_simpleFifo.push_back("ZTEST(PROBER=1 ZHEIGHT=-200");
        }
	else ok = false;

	return ok;
}

bool comm_link::prepRascoStack(const std::string& command)
{
	bool ok = true;

	if      (command.compare("SITES?") == 0) { m_simpleFifo.push_back("????????????????"); }
	else if (_STRNICMP_(":SITES:INSTALLED?", command.c_str()) == 0) {
            std::string l_reply = "64";
            m_simpleFifo.push_back(l_reply);
        }
	else if (_STRNICMP_("STA!", command.c_str()) == 0) ok = true;
	else ok = false;

	return ok;
}


bool comm_link::prep55vxMemsStack(const std::string& command)
{
	bool ok = true;

	if      (command.compare("SITES?") == 0) { m_simpleFifo.push_back("<4"); }
	else if (_STRNICMP_("BN", command.c_str()) == 0) {
            std::string l_reply = command.substr(3, std::string::npos);
            l_reply += ":0";
            m_simpleFifo.push_back(l_reply);
        }
	else if (_STRNICMP_("*CLS", command.c_str()) == 0) m_nextSrq = 0x48;
	else ok = false;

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

