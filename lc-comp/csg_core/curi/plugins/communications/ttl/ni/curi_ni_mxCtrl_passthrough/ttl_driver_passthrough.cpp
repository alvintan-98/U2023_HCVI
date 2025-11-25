// This driver does not work on windows yet, the project is here just to give
// a place holder in clearcase.

#if (defined(WIN32) || defined(_WINDOWS))
#include "stdafx.h"
#else
// #define BYTE unsigned char
typedef unsigned char BYTE;
#endif

#include <cmos_curi_platform.h>
#include <iostream>
#include <fstream>
#include <cmos_curi_communications.h>
#include <sys/types.h>
#include <unistd.h>
#include <sys/stat.h>

#define _TEST_FILE_EXIST_(f, b) { struct stat lbuf;  b = (stat(f, &lbuf) ? false : true); }

CMOS_CURI_REGISTER_COMMS curi_register_communications(curi::plugins::comms_controller& ctrl);
CMOS_CURI_CLEAR_COMMS curi_clear_communications(curi::plugins::comms* commPtr);

class comm_link : public curi::plugins::comms {
private:
        curi::plugins::comms_controller& m_ctrl;
        pid_t m_pID;
        int rdPipe[2], wrtPipe[2], errPipe[2];
//        std::ifstream m_rdDio;
//        std::ofstream m_wrtDio;
//        std::ifstream m_errDio;
        int m_rdDio;
        int m_wrtDio;
        int m_errDio;
        std::string m_setting;

public:
	comm_link(curi::plugins::comms_controller& ctrl);
	~comm_link();

	// Overloaded curi::plugins::comms class functions.
	bool initComms(void);
	bool clearComms(bool fullClear);

	bool settingUpdated(const std::string& token);

	bool commsRead(std::string& reply);
	bool commsWrite(const std::string& command);
	bool commsQuery(const std::string& command, std::string& reply);

	bool processReply(std::string& reply);
	bool directCommand(const std::string& command, CURI_LONG& reply);
	bool directCommand(const std::string& command, unsigned char& reply);
	bool directCommand(const std::string& command, std::string& reply);


    bool sendCommsSettings(std::string& reply);
};

#ifdef PRE33
comm_link *g_commLink = NULL;
#endif


CMOS_CURI_REGISTER_COMMS curi_register_communications(curi::plugins::comms_controller& ctrl)
{
	comm_link *cLink = NULL;
#ifdef PRE33
	if (g_commLink == NULL) g_commLink = new comm_link(ctrl);
	cLink = g_commLink;
#else
	cLink = new comm_link(ctrl);
#endif
	return cLink;
}

CMOS_CURI_CLEAR_COMMS curi_clear_communications(curi::plugins::comms* commPtr)
{
	if (commPtr == NULL) return false;
#ifndef PRE33
	// comm_link *cPtr = reinterpret_cast<comm_link *>(commPtr);
	comm_link *cPtr = (comm_link *)(commPtr);
	delete cPtr;
#endif

	return true;
}

comm_link::comm_link(curi::plugins::comms_controller& ctrl) : m_ctrl(ctrl)
{
        m_pID = -1; // Default to fail condtion
        m_rdDio = -1;
        m_wrtDio = -1;
        m_errDio = -1;
}

comm_link::~comm_link()
{
     write(m_wrtDio, "quit\n", 5);
//     m_wrtDio << "quit" << std::endl;
//     try { m_rdDio.close();  } catch (...) {}
//     try { m_wrtDio.close(); } catch (...) {}
//     try { m_errDio.close(); } catch (...) {}
     try { close(m_rdDio);  } catch (...) {}
     try { close(m_wrtDio); } catch (...) {}
     try { close(m_errDio); } catch (...) {}
}


bool comm_link::initComms(void)
{
    bool ok = true;

    // If the pipes are already setup, then just return true as init done.
    if (m_pID < 0) { // We only check against the master fork id for now
        std::string cmd;
        if (!m_ctrl.getS("HelperApp", cmd)) {
		return false;
	}

        bool cmdExists = false;
        _TEST_FILE_EXIST_(cmd.c_str(), cmdExists);
        if (!cmdExists) return false;

        if(m_rdDio > -1)  { try { close(m_rdDio); } catch (...) {} m_rdDio = -1; }
        if(m_wrtDio > -1)  { try { close(m_wrtDio); } catch (...) {} m_wrtDio = -1; }

        if (pipe(rdPipe) != 0) return false;
        if (pipe(wrtPipe) != 0) {
            close(rdPipe[0]);
            close(rdPipe[1]);
            return false;
        }

        m_pID = fork();

        if (m_pID == 0) { // this is the child and exec() process
            close(0); // Closing stdin
            dup(wrtPipe[0]);
            close(wrtPipe[0]);
            close(wrtPipe[1]);

            close(1); // Closing stdout
            dup(rdPipe[1]);
            close(rdPipe[0]);
            close(rdPipe[1]);

            execl(cmd.c_str(), cmd.c_str(), NULL);

            // If we get here then exec failed, close the rest of the
            // pipes and let reads fail cleanly in the parent.
            exit(0); // Normal exit for now, may add info later.
        }
        else if (m_pID > 0) { // This is the parent. Close half of the pipes
            close(rdPipe[1]);
            close(wrtPipe[0]);
            m_rdDio = rdPipe[0];
            m_wrtDio = wrtPipe[1];
            std::string l_reply;
            if (ok) ok = processReply(l_reply);

            if (ok) ok = sendCommsSettings(l_reply);

            if (ok) {
                std::string initCmd("init\n");
                write(m_wrtDio, initCmd.c_str(), initCmd.size());
                ok = processReply(l_reply);
            }
        }
        else {
            return false; // Fork failed!
        }
    }

    return ok;
}

bool comm_link::clearComms(bool fullClear)
{
	return true;
}

bool comm_link::settingUpdated(const std::string& token)
{
   if (!m_ctrl.getS(token, m_setting)) return false;
   std::string realCmd = "S: ";
   realCmd +=  token + std::string("\n") + m_setting + std::string("\n");
   write(m_wrtDio, realCmd.c_str(), realCmd.size()); // Send term

   std::string reply;
   return processReply(reply);
}

bool comm_link::directCommand(const std::string& command, CURI_LONG& reply)
{
    std::string myReply;
    bool b = directCommand(command, myReply);
    if (b) reply = 1;
    else reply = 0;
    return b;
}


bool comm_link::directCommand(const std::string& command, unsigned char& reply)
{
    std::string myReply;
    bool b = directCommand(command, myReply);
    if (b) reply = '1';
    else reply = '0';
    return b;
}


bool comm_link::sendCommsSettings(std::string& reply)
{
	bool ok = true;

#ifndef _NO_SETTINGS_UPDATE_
	size_t idx;
	std::vector<std::string> vl;
	m_ctrl.getSettingsList(vl);
	for (idx = 0; idx < vl.size(); idx++) {
		if (ok) ok = settingUpdated(vl[idx]);
	}
#endif

	return ok;
}

bool comm_link::directCommand(const std::string& command, std::string& reply)
{
     std::string realCmd = "D: ";
     if (_STRNICMP_("showSettings", command.c_str()) == 0) 	realCmd = "show\n";
     else realCmd += command + std::string("\n") + reply + std::string("\n");

     write(m_wrtDio, realCmd.c_str(), realCmd.size());

     return processReply(reply);
}

bool comm_link::processReply(std::string& reply)
{
    char buffer[1024];
    memset(buffer, 0, sizeof(buffer));
    int n = read(m_rdDio, buffer, 1024);
    if (n < 0) return false;
    if (_STRNICMP_("OK", buffer) == 0) {
        char *p = buffer; p+= 3;
	char *n = strrchr(p, '\n');
	if (n) *n = '\0';
        reply = std::string(p);
        return true;
    }
    return false;
}

bool comm_link::commsRead(std::string& reply)
{
   std::string buffer = std::string("R: ") + reply + std::string("\n");

   write(m_wrtDio, buffer.c_str(), buffer.size());

   return processReply(reply);
}

bool comm_link::commsWrite(const std::string& command)
{
   std::string realCmd = "W: ";
   realCmd += command + std::string("\n");
   write(m_wrtDio, realCmd.c_str(), realCmd.size()); // Send term

   std::string reply;
   return processReply(reply);
}

bool comm_link::commsQuery(const std::string& command, std::string& reply)
{
//    commsWrite(command);
//    return commsRead(reply);
   std::string realCmd = "Q: ";
   realCmd += command + std::string("\n");
   write(m_wrtDio, realCmd.c_str(), realCmd.size()); // Send term

   return processReply(reply);
}
