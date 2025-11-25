#ifndef EVXA_SERVER_HEADER_INCLUDED
#define EVXA_SERVER_HEADER_INCLUDED

#include "cmos_curi_platform.h"
#include "curi_utils_thread.h"
#include "cmos_PrecisionTimer.h"

#include "include/ipc_msg.hxx"
#include "/vobs/ltx_libs/include/strm.hxx"
#include "/vobs/ltx_libs/include/ltx_std.h"
#include "/vobs/ltx_libs/include/strm.hxx"
#include "include/sock_ipc.hxx"
#include "/vobs/ltx_libs/include/strm.hxx"
#include "/vobs/ltx_libs/include/ltx_std.h"

#include <curi_utils_lock.h>
#include <evxaTester.h>
//==========================================================
//======== Wrapper class to simplify some of the comms =====
//==========================================================
class CevxaSocketComms {
private:
	SOCK_IPC *m_socketId;
	STS m_status;
	IPC_MSG m_message;
	DSP_HDR m_header;
	bool m_headerProcessed;
 
public:
    CevxaSocketComms();
    CevxaSocketComms(SOCK_IPC *sock);

    virtual ~CevxaSocketComms();

    SOCK_IPC *socketId(void);
    STS& status(void);
    IPC_MSG& message(void);
    DSP_HDR& header(void);

    bool processHeader(SOCK_IPC *sock = NULL);
    bool readHandshake(bool goodReply);
    bool readStr(std::string& data, bool closeRead = false);
    bool readUnsignedLong(unsigned int& data, bool closeRead = false);
    bool readInt(int& data, bool closeRead = false);
    bool readLong(signed int& data, bool closeRead = false);
    bool readBool(bool& data, bool closeRead = false);
    bool writeInt(int data, bool closeWrite = false);
    bool writeLong(signed int data, bool closeWrite = false); 
    bool writeStr(const std::string& data, bool closeWrite = false);
    bool closeWrite(void); 
};


class CevxaServer :
   public curi::utilities::CThreadCallback {
private:
	enum {
		EVXA_BIND_THREAD,
		EVXA_ACCEPTED_SOCKETS_THREAD
	};

	std::string m_testerName;
	unsigned int m_pwrupService;
	curi::utilities::CThread m_evxaBindThread;
	curi::utilities::CThread m_evxaListenerThread;

	curi::utilities::CsemaphoreCtrl m_ShuttingDownServer;
	curi::utilities::CsemaphoreCtrl m_haveListeners;
	SOCK_IPC *m_evxaBindSocket;
	std::map<int, SOCK_IPC*> m_evxaListeners;
	curi::utilities::CsemaphoreCtrl m_listenerMapAccess;



       void commonInit(void); 
       bool run(signed int userID, void *pUserData);
       bool shutdownEvxaListener(void);
       bool doMonitorEvxaBinds(void); 
       bool doMonitorEvxaListeners(void);
public:
       CevxaServer();
       CevxaServer(const std::string& testerName, unsigned int pwrUp);
       virtual ~CevxaServer();

       const std::string& serverName(void);
       const std::string& serverName(const std::string& tn);
       unsigned int pwrupService(void);
       unsigned int pwrupService(unsigned int pun);
       bool startServer(void);
       bool stopServer(void);
	virtual bool processEvxaCommand(SOCK_IPC *socketId) = 0;
   };

#endif  // EVXA_SERVER_H
