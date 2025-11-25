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
};

CMOS_CURI_REGISTER_COMMS curi_register_communications(curi::plugins::comms_controller& ctrl)
{
	comm_link *cLink = new comm_link(ctrl);
	return cLink;
}

CMOS_CURI_CLEAR_COMMS curi_clear_communications(curi::plugins::comms* commPtr)
{
	if (commPtr == NULL) return false;
	comm_link *cPtr = reinterpret_cast<comm_link *>(commPtr);
	delete cPtr;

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
    // If the pipes are already setup, then just return true as init done.
    if (m_pID < 0) { // We only check against the master fork id for now
        std::string cmd;
        if (!m_ctrl.getS("HelperApp", cmd)) return false;

        bool cmdExists = false;
        _TEST_FILE_EXIST_(cmd.c_str(), cmdExists);
        if (!cmdExists) return false;

//        if(m_rdDio.is_open()) m_rdDio.close();
//        if(m_wrtDio.is_open()) m_wrtDio.close();
//        if(m_errDio.is_open()) m_errDio.close();

        if(m_rdDio > -1)  { try { close(m_rdDio); } catch (...) {} m_rdDio = -1; }
        if(m_wrtDio > -1)  { try { close(m_wrtDio); } catch (...) {} m_wrtDio = -1; }
#if 0
        if(m_errDio > -1)  { try { close(m_errDio); } catch (...) {} m_errDio = -1; }
#endif
        // Create 3 pipes here, in out and err.
        if (pipe(rdPipe) != 0) return false;
        if (pipe(wrtPipe) != 0) {
            close(rdPipe[0]);
            close(rdPipe[1]);
            return false;
        }
#if 0 // Keeping std::cerr for debug
        if (pipe(errPipe) != 0) {
            close(rdPipe[0]);
            close(rdPipe[1]);
            close(wrtPipe[0]);
            close(wrtPipe[1]);
            return false;
        }
#endif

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

#if 0 // Keeping std::cerr for debug
            close(2); // Closing stderr
            dup(errPipe[1]);
            close(errPipe[0]);
            close(errPipe[1]);
#endif

            execl(cmd.c_str(), (char *) NULL, NULL);

            // If we get here then exec failed, close the rest of the
            // pipes and let reads fail cleanly in the parent.
            exit(0); // Normal exit for now, may add info later.
        }
        else if (m_pID > 0) { // This is the parent. Close half of the pipes
            close(rdPipe[1]);
            close(wrtPipe[0]);
#if 0
            close(errPipe[1]);
#endif
//            m_rdDio = std::ifstream(rdPipe[0]);
//            m_wrtDio = std::ofstream(wrtPipe[1]);
//            m_errDio = std::ifstream(errPipe[0]);
            m_rdDio = rdPipe[0];
            m_wrtDio = wrtPipe[1];
#if 0
            m_errDio = errPipe[0];
#endif
        }
        else return false; // Fork failed!
    }

    return true;
}

bool comm_link::clearComms(bool fullClear)
{
	return true;
}

bool comm_link::settingUpdated(const std::string& token)
{
   if (!m_ctrl.getS(token, m_setting)) return false;
   std::string realCmd = "S: ";
   realCmd += m_setting + std::string("\n");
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

bool comm_link::directCommand(const std::string& command, std::string& reply)
{
     std::string realCmd = "D: ";
     realCmd += command + std::string("\n");
     write(m_wrtDio, realCmd.c_str(), realCmd.size());

     return processReply(reply);
}
 
bool comm_link::processReply(std::string& reply)
{
    char buffer[1024];
    buffer[0] = '\0';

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
   write(m_wrtDio, "R:\n", 3);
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
    commsWrite(command);
    return commsRead(reply);
}
