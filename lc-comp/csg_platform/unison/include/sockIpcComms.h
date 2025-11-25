#ifndef _SOCK_IPC_COMMS_CLASS_HEADER_INCLUDED_
//==========================================================
//==========================================================
//==========================================================
#ifndef _IGNORE_SOCK_IPC_COMMS_DEFAULT_HEADERS_
// Allow the user to specify headers manually if desired.

#include <cmos_curi_platform.h>
#include <curi_utils_thread.h>
#include <curi_utils_stack.h>
#include <curi_utils_signalMonitor.h>
#include <cmos_PrecisionTimer.h>

#ifdef LINUX_CURI
#include <unistd.h>
#include <netinet/in.h> // For struct sockaddr_in
#include <arpa/inet.h> // For inet_<> functions.
#include <netdb.h>
#endif

#include <include/ipc_msg.hxx>
#include "/vobs/ltx_libs/include/strm.hxx"
#include "/vobs/ltx_libs/include/ltx_std.h"
#include "/vobs/ltx_libs/include/strm.hxx"
#include <include/cmds.h>
#include <include/sock_ipc.hxx>
#include "/vobs/ltx_libs/include/strm.hxx"
#include "/vobs/ltx_libs/include/ltx_std.h"

#endif
//==========================================================


class CipcComms {
private:
    SOCK_IPC *m_socketId;
    STS m_status;
    IPC_MSG m_message;
    DSP_HDR m_header;
    bool m_headerProcessed;
    bool m_cmdWrite;
public:
    CipcComms() { m_socketId = NULL; m_headerProcessed = false; m_cmdWrite = false; }
    CipcComms(SOCK_IPC *sock) { m_socketId = sock; m_headerProcessed = false; m_cmdWrite = false; }

    virtual ~CipcComms() { m_socketId = NULL;}

    SOCK_IPC *socketId(void) { return m_socketId;}
    STS      &status(void  ) { return m_status;}
    IPC_MSG  &message(void)  { return m_message;}
    DSP_HDR  &header(void)   { return m_header;}

    bool processHeader(SOCK_IPC *sock = NULL, unsigned int validateCmd = 0)
    {
        bool ok = true;
        if (NULL != sock) m_socketId = sock;

        m_headerProcessed = false;
        m_cmdWrite = false; // to be sure.

        if (NULL == m_socketId) return false; // Early out when we have no socket.

        try {
            m_status.clear();
            m_message.read_msg(m_socketId, m_header, m_status);
            if (validateCmd) { ok = (validateCmd == m_header.cmd); } // Mainly used for write handshakes.
            if (ok) ok = m_status.ok();
            if (ok) ok = (STS_OK == m_header.status);
        }
        catch (...) {
            ok = false;
        }
        if (ok) m_headerProcessed = true;
 
        return ok;
    }

    bool readHandshake(bool goodReply) {
        if (!m_headerProcessed) return false; // Dont even try.

        bool ok = true;
        m_status.clear();
        m_message.close_read(m_status);

        if (ok) ok = m_status.ok();
        m_message.reply((goodReply ? STS_OK : STS_ERROR), m_status);

        if (ok) ok = m_status.ok();

        return ok;
    }

    bool readStr(std::string& data, bool closeRead = false) {
        if (!m_headerProcessed) return false; // Dont even try.

        m_status.clear();
        char *l_rStr = NULL;
        bool ok = true;
        m_message.read_lstr((TEXT *&) l_rStr, m_status);
        if ((ok = m_status.ok())) {
            data = l_rStr;
        }
        else ok = false;

        if (NULL != l_rStr) {
            delete [] l_rStr;
            l_rStr = NULL;
        }
        if (ok && closeRead) readHandshake(ok);
        return ok;
    }

    bool readBigStr(std::string& data, bool closeRead = false) {
        if (!m_headerProcessed) return false; // Dont even try.

        m_status.clear();
        char *l_rStr = NULL;
        bool ok = true;
	unsigned int uiStrSize = 0;
        m_message.read_data(&uiStrSize, sizeof(unsigned int), m_status);
        if (m_status.ok()) {
		l_rStr = new char [uiStrSize+2];
		memset(l_rStr, 0, uiStrSize+2);
        	m_message.read_data(l_rStr, uiStrSize, m_status);
	}

        if ((l_rStr != NULL) && m_status.ok()) {
            data = l_rStr;
        }
        else ok = false;

        if (NULL != l_rStr) {
            delete [] l_rStr;
            l_rStr = NULL;
        }
        if (ok && closeRead) readHandshake(ok);
        return ok;
    }

    bool readUnsignedLong(unsigned int& data, bool closeRead = false) {
        if (!m_headerProcessed) return false; // Dont even try.

        m_status.clear();
        unsigned int l_ulong;
        bool ok = true;
        m_message.read_data(&l_ulong, sizeof(l_ulong), m_status);
        if (m_status.ok()) {
            data = l_ulong;
        }
        else ok = false;

        if (ok && closeRead) readHandshake(ok);
        return ok;
    }

    bool readInt(int& data, bool closeRead = false) {
        if (!m_headerProcessed) return false; // Dont even try.

        m_status.clear();
        int l_iData;
        bool ok = true;
        m_message.read_data(&l_iData, sizeof(l_iData), m_status);
        if (m_status.ok()) {
            data = l_iData;
        }
        else ok = false;

        if (ok && closeRead) readHandshake(ok);
        return ok;
    }

    bool readLong(signed int& data, bool closeRead = false) {
        if (!m_headerProcessed) return false; // Dont even try.

        m_status.clear();
        signed int l_lData;
        bool ok = true;
        m_message.read_data(&l_lData, sizeof(l_lData), m_status);
        if (m_status.ok()) {
            data = l_lData;
        }
        else ok = false;

        if (ok && closeRead) readHandshake(ok);
        return ok;
    }

    bool readDataBlock(void *data, unsigned int sizeofLen, bool closeRead = false) {
        if (!m_headerProcessed) return false; // Dont even try.

        m_status.clear();
        bool ok = true;
        m_message.read_data(data, sizeofLen, m_status);
        ok = m_status.ok();

        if (ok && closeRead) readHandshake(ok);
        return ok;
    }

    // Template the data later.
    bool sendCommand(unsigned int cmd, bool closeWrite = true, unsigned int cmdR = STS_OK) {

        m_status.clear();
        m_cmdWrite = true;
        m_message.write_msg(m_socketId, 1, cmd, 1, 1, m_status);
        bool ok = m_status.ok();
        if (ok && closeWrite) ok = writeHandshake(true, cmdR);

        return ok;
    }

    bool sendCommand(unsigned int cmd, const std::string& strData, bool closeWrite = true, unsigned int cmdR = STS_OK) {

        m_status.clear();
        m_cmdWrite = true;
        m_message.write_msg(m_socketId, 1, cmd, 1, 1, m_status);
        bool ok = m_status.ok();
    	if (ok) m_message.write_lstr((TEXT *)strData.c_str(), m_status);
        if (ok) ok = m_status.ok();
        if (ok && closeWrite) ok = writeHandshake(true, cmdR);

        return ok;
    }

    bool sendCommand(unsigned int cmd, unsigned int data, bool closeWrite = true, unsigned int cmdR = STS_OK) {

        m_status.clear();
        m_cmdWrite = true;
        m_message.write_msg(m_socketId, 1, cmd, 1, 1, m_status);
        bool ok = m_status.ok();
    	if (ok) m_message.write_data(&data, sizeof(data), m_status);
        if (ok) ok = m_status.ok();
        if (ok && closeWrite) ok = writeHandshake(true, cmdR);

        return ok;
    }


    bool writeHandshake(bool expectReply = true, unsigned int cmdR = STS_OK) {
        m_status.clear();
        m_cmdWrite = false;
        m_message.close_write(m_status);
        bool ok = m_status.ok();
	if (expectReply) {
            if (ok) ok = processHeader(NULL, cmdR);
            if (ok) ok = m_status.ok();
	}
        return ok;
    }

    bool writeInt(int data, bool closeWrite = false) {
        if (!m_cmdWrite && !m_headerProcessed) return false; // Dont even try.

        m_status.clear();
        m_message.write_data(&data, sizeof(data), m_status);
        bool ok = m_status.ok();
        if (closeWrite) {
            m_message.close_write(m_status);
            if (ok) ok = m_status.ok();
        }

        return ok;
    }


    bool writeLong(signed int data, bool closeWrite = false) {
        if (!m_cmdWrite && !m_headerProcessed) return false; // Dont even try.

        m_status.clear();
        m_message.write_data(&data, sizeof(data), m_status);
        bool ok = m_status.ok();
        if (closeWrite) {
            m_message.close_write(m_status);
            if (ok) ok = m_status.ok();
        }

        return ok;
    }

    bool writeUnsignedLong(unsigned int data, bool closeWrite = false) {
        if (!m_cmdWrite && !m_headerProcessed) return false; // Dont even try.

        m_status.clear();
        m_message.write_data(&data, sizeof(data), m_status);
        bool ok = m_status.ok();
        if (closeWrite) {
            m_message.close_write(m_status);
            if (ok) ok = m_status.ok();
        }

        return ok;
    }


    bool writeStr(const std::string& data, bool closeWrite = false) {
        if (!m_cmdWrite && !m_headerProcessed) return false; // Dont even try.

        m_status.clear();
        m_message.write_lstr((TEXT *)data.c_str(), m_status);
        bool ok = m_status.ok();
        if (closeWrite) {
            m_message.close_write(m_status);
            if (ok) ok = m_status.ok();
        }

        return ok;
    }

    bool writeDataBlock(void *data, unsigned int sizeofLen, bool closeWrite = false) {
        if (!m_cmdWrite && !m_headerProcessed) return false; // Dont even try.

        m_status.clear();
        bool ok = true;
        m_message.write_data(data, sizeofLen, m_status);
        ok = m_status.ok();

        if (closeWrite) m_message.close_write(m_status);
        return ok;
    }


    bool closeWrite(void) {
        m_message.close_write(m_status);
        m_headerProcessed = false;
        return m_status.ok();
    }

};


#if 1 
class CipcServer :
    public curi::utilities::CThreadCallback,
    public curi::utilities::CSignalMonitorInterface
{
private:
	enum CipcServerThreadType {
		UNKNOWN=0,
		BIND_THREAD = 1,
		ACCEPTED_SOCKETS_THREAD,
		LAST_CIPCSERVER_THREAD=ACCEPTED_SOCKETS_THREAD
	};

	curi::utilities::CThread m_bindThread;
	curi::utilities::CThread m_listenerThread;

	curi::utilities::CsemaphoreCtrl m_serverUp;
	curi::utilities::CsemaphoreCtrl m_ShuttingDownServer;
	curi::utilities::CsemaphoreCtrl m_haveListeners;
	SOCK_IPC *m_bindSocket;
	std::map<int, SOCK_IPC *> m_listeners;
	curi::utilities::CsemaphoreCtrl m_listenerMapAccess;

	std::string m_testerName;
	LTXService m_serviceType;
	std::string m_hostname;
	std::string m_FQN;
	std::string m_ipAddr;
	unsigned int m_port;

	bool m_debug;
	size_t m_maxConnections;
	bool m_publishService;

	void commonInit(bool debug = false) {
		m_bindSocket = NULL;
		m_testerName = "localhost";
		m_hostname = "localhost";
		m_FQN = "localhost";
		m_ipAddr = "127.0.0.1";
		m_port = 0;
		m_serviceType = NO_LTX_SERVICE;
		m_debug = debug;
		m_maxConnections = 8;
		m_publishService = false;
		m_bindThread.setCallback(this);
		m_bindThread.setUserData(BIND_THREAD);
		m_listenerThread.setCallback(this);
		m_listenerThread.setUserData(ACCEPTED_SOCKETS_THREAD);
		// Using semphores, so do some extra checks to prevent lockup
		if (!m_serverUp.lockStatus()) m_serverUp.access();
		if (!m_haveListeners.lockStatus()) m_haveListeners.access();
		if (m_listenerMapAccess.lockStatus()) m_listenerMapAccess.release();
		if (m_ShuttingDownServer.lockStatus()) m_ShuttingDownServer.release();

		// Now calculate the real names
		char buffer[4096];
		memset(buffer, 0, sizeof(buffer));
		if (0 == gethostname(buffer, sizeof(buffer))) {
			char *p = strchr(buffer, '.');
			if (p) *p = '\0';
	 		struct hostent * l_Host = gethostbyname(buffer);
			if (NULL != l_Host) {
			    m_FQN = l_Host->h_name;
			    size_t pos = m_FQN.find_first_of(".");
		  	    m_hostname = m_FQN.substr(0, pos); // if there is no '.'. it will copy the whole string.
			    in_addr ia;
			    memcpy( &ia, l_Host->h_addr_list[0], l_Host->h_length);
			    char *ip = inet_ntoa(ia);
			    if (ip) m_ipAddr = ip;
			}
		}
	}
public:
    CipcServer() {
	commonInit();
    }

    CipcServer(size_t maxConnections, bool autoStart = false) {
	commonInit();
	m_maxConnections = maxConnections;
        if (autoStart) startServer();
    }

    CipcServer(LTXService serviceType, size_t maxConnections = 64, bool autoStart = false) {
	commonInit();
	m_maxConnections = maxConnections;
	m_serviceType = serviceType;
        if (autoStart) startServer();
    }

    CipcServer(const std::string& tester, LTXService serviceType, size_t maxConnections = 64, bool autoStart = false) {
	commonInit();
	m_maxConnections = maxConnections;
	m_serviceType = serviceType;
	m_testerName = tester;
        if (autoStart) startServer();
    }


    virtual ~CipcServer() {
	shutdownServer();
    }

    bool startServer(void) {
         bool ok = m_bindThread.start();
         if (ok) ok = m_listenerThread.start();
        return ok;
    }

    bool stopServer(void) {
	return shutdownServer();
    }

    bool isConnected(void) { return (m_bindSocket != NULL); }
    bool isConnected(unsigned int time_ms) { if (!m_serverUp.waitForAccess(time_ms)) return false; return (m_bindSocket != NULL); }
 
    const std::string& ipAddr(void) { return m_ipAddr; }
    const std::string& hostname(void) { return m_hostname; }
    const std::string& FQN(void) { return m_FQN; }
    unsigned int port(void) { return m_port; }

    // This needs to be overridden to process socket commands, the return
    // is false here, this will cause the socket to be cleanly shutdown.
    //
    // If publishedService is false, the socket is a simple AF_INET socket
    // and it is up to the implemented to swap bind/listen port info.
    virtual bool processServiceCommand(SOCK_IPC *theSocket, bool publishedService, LTXService whichService) {
	return false;
    }

     virtual void listeningState(bool isEnabled, const std::string& ipAddr, const std::string& FQN, const std::string& hostname, unsigned int port, bool isPublished, const std::string& testerName, LTXService whichService) {}

private:
    bool shutdownServer(void) {
	if (!m_ShuttingDownServer.access(5000)) return false;

	m_bindThread.stop();
	m_listenerThread.stop();

	m_ShuttingDownServer.release();
	if (!m_serverUp.lockStatus()) m_serverUp.access();
	return true;
    }


    void onExitSignal(const siginfo_t& sigInfo) {
	shutdownServer();
    }

    bool run(signed int userID, void *pUserData)
    {
        bool l_binder = (BIND_THREAD == userID);
        bool l_listener = (ACCEPTED_SOCKETS_THREAD == userID);

        while (!stopRequested()) {
            if      (l_binder)   doMonitorBinds();
            else if (l_listener) doMonitorListeners();
        }

        if (l_binder) shutdownListener();
        return true;
    }


#if 0
    void stopRequestedEvent(long userID, void *pUserData)
    {
        if (BIND_THREAD == userID) {
            
        }
    }
#endif

    bool shutdownListener(void)
    {
        bool ok_l = m_listenerMapAccess.access(1000); // 1 second to get access
        bool ok_a = m_haveListeners.access(1000);
        if (ok_l || ok_a) {	// we have effectivly stopped the listerner tread, it will terminate as needed.
            if (ok_l) {
                std::map<int, SOCK_IPC *>::iterator iter;
                for (iter = m_listeners.begin(); iter != m_listeners.end(); iter++) {
                    try {
                        if (NULL != iter->second) delete iter->second;
                        close(iter->first);
                    } catch (...) {
                    }
                }
                m_listeners.clear();;	// remove any remains of the map.
                m_listenerMapAccess.release(); // This will let the lister thead know not to start any new listeners.
            }
        }
        if (NULL != m_bindSocket) { // Should never happen, but just to be sure.
	    if (!m_serverUp.lockStatus()) m_serverUp.access();
            STS sts;
            if (m_publishService) m_bindSocket->unpublish_service((TEXT *) m_testerName.c_str(), m_serviceType, sts);   
            m_bindSocket->close(sts);
            delete m_bindSocket;
            m_bindSocket = NULL;
            listeningState(false, m_ipAddr, m_FQN, m_hostname, m_port, m_publishService, m_testerName, m_serviceType);
        }
        return true; // add logic later.
    }

    bool doMonitorBinds(void)
    {
        if (m_publishService && m_bindSocket) {
            static cmos_PrecisionTimer l_timer;

            l_timer.mark();
            // We check for published every 10 seconds, any faster seams overkill.
            if (l_timer.getRunTime().tv_sec > 10) {
		try {
		    if (!m_bindSocket->service_is_published((TEXT *) m_testerName.c_str(), m_serviceType)) {
                        shutdownListener();
		    }
		}
		catch (...) {}
                l_timer.reStart();
            }
        }

        if (NULL == m_bindSocket) {
            STS sts;
            m_bindSocket = new SOCK_IPC;

            if (!m_bindSocket) return false;

	    if (m_publishService) {
                m_bindSocket->make_connect_sock(m_serviceType, sts);
                m_bindSocket->publish_service((TEXT *) m_testerName.c_str(), m_serviceType, sts);
	    }
	    else {
                m_bindSocket->make_connect_sock(AF_INET, sts);
	    }
	    m_port = m_bindSocket->connect_port();
            if (listen(m_bindSocket->sid(), m_maxConnections) < 0) {
                if (m_publishService) m_bindSocket->unpublish_service((TEXT *) this->m_testerName.c_str(), m_serviceType, sts);
                m_bindSocket->close();
                delete m_bindSocket;
                m_bindSocket = NULL;
                return false;
            }
		if (m_serverUp.lockStatus()) m_serverUp.release();
        	listeningState(true, m_ipAddr, m_FQN, m_hostname, m_port, m_publishService, m_testerName, m_serviceType);
        }

        fd_set l_watchFd, l_errFd;

        FD_ZERO(&l_watchFd);
        FD_ZERO(&l_errFd);

        FD_SET(m_bindSocket->sid(), &l_watchFd);
        FD_SET(m_bindSocket->sid(), &l_errFd); // pselect really only monitors sockets on the error set, so do not expect file or stdio stuff here.


        struct timespec tv;
        tv.tv_sec = 1; // Set timeout on bind requests to 1 second, no need to be as agressive as the listener timeouts.
        tv.tv_nsec = 0;

        if ((m_listeners.size() < 0) && !m_haveListeners.lockStatus()) m_haveListeners.access(); // slow things down in listeners thread.
        int selMask = pselect((1+m_bindSocket->sid()), &l_watchFd, NULL, &l_errFd, &tv, NULL);

            // We waited for a time above, so recheck the stop status before
            // opening any new sockets.
        if (!stopRequested() && (selMask > 0)) {
            int l_socket = accept(m_bindSocket->sid(), 0, 0);
            if (l_socket > -1) {
                SOCK_IPC * newSock = new SOCK_IPC(l_socket);
                if (m_listenerMapAccess.access(1000)) {
                    std::map<int, SOCK_IPC *>::iterator iter = m_listeners.find(l_socket);
                    if (m_listeners.end() != iter) { // ouch, did not remove a closed socket.
                        delete iter->second;
                        iter->second = newSock;
                    } else m_listeners[l_socket] = newSock;
                    if (m_haveListeners.lockStatus()) m_haveListeners.release();
                    m_listenerMapAccess.release();
                }
            }
        }
        return true;
    }

    bool doMonitorListeners(void)
    {
        if (!m_haveListeners.waitForAccess(100)) return true; // 100ms timeouts to get listeners. Normal return., waitFor does a release also.
        if (!m_listenerMapAccess.access(100)) return true; // 100ms timeouts to get listeners. Normal return.

        if (NULL == m_bindSocket) {
	    if (!m_serverUp.lockStatus()) m_serverUp.access();
            m_listenerMapAccess.release();
            return false;
        }

        // All monitors run on 40ms timeouts, this allows us to check if stopRequested() was activated.
        // 40ms is choosen as it is above the minimum sleep time for process switching.

        struct timespec tv;
        tv.tv_sec = 0;
        tv.tv_nsec = 40000000; // 40ms

        fd_set l_watchFd, l_errFd;

        FD_ZERO(&l_watchFd);
        FD_ZERO(&l_errFd);

        std::map<int, SOCK_IPC *>::iterator iter;
        int lastSocket = 0;
        for (iter = m_listeners.begin(); iter != m_listeners.end(); iter++) {
            FD_SET(iter->first, &l_watchFd);
            FD_SET(iter->first, &l_errFd); // pselect really only monitors sockets on the error set, so do not expect file or stdio stuff here.
            if (iter->first > lastSocket) lastSocket = iter->first;

        }

        std::vector<SOCK_IPC *> theSockets;
        std::vector<SOCK_IPC *> removeSockets;

        try {
            // will use sigmask later.
            int selMask = pselect((1+lastSocket), &l_watchFd, NULL, &l_errFd, &tv, NULL);
                // We waited for a time above, so recheck the stop status before
                // opening any new sockets.
            if (!stopRequested() && (selMask > 0)) {
                for (iter = m_listeners.begin(); iter != m_listeners.end(); iter++) {
                    if (FD_ISSET(iter->first, &l_errFd)) {
                        shutdown(iter->first, SHUT_RDWR);
                        close(iter->first);
                        m_listeners.erase(iter);
                    } else if (FD_ISSET(iter->first, &l_watchFd)) {
                        char buf[4];
                        if (recv(iter->first, buf, sizeof(buf), MSG_PEEK) < 1) {
                            // Either the socket shutdown nicely or badly, either way it is gone.
                            shutdown(iter->first, SHUT_RDWR);
                            close(iter->first);
                            m_listeners.erase(iter);
                        }
                        else theSockets.push_back(iter->second);
                    }
                }
            }
            if (m_listeners.size() < 1) m_haveListeners.access();
        } catch (...) {
        }


        m_listenerMapAccess.release(); // we have our info, pass back to pool
        _SLEEP_MSEC_(0);

        if (theSockets.size() > 0) {
            for (size_t idx = 0; idx < theSockets.size(); idx++) {
                // In case we loose a socket during processing, next pselect should clean it up
                bool ok = false;
                try { ok = processServiceCommand(theSockets[idx], m_publishService, m_serviceType); } catch (...) { ok = false; } 
                if (!ok) { // Removing socket from the list.
                    if (m_listenerMapAccess.access(1000)) {
                        iter = m_listeners.find(theSockets[idx]->sid());
                        if (iter != m_listeners.end()) {
                            shutdown(iter->first, SHUT_RDWR);
                            close(iter->first);
                            m_listeners.erase(iter);
                            if (m_listeners.size() < 1) m_haveListeners.access();
                        }
                        m_listenerMapAccess.release(); // we have updated our info, pass back to pool
                    }


                }
            }
        }
        return true; // allows test for stopRequested.
    }



};
#endif

#define _SOCK_IPC_COMMS_CLASS_HEADER_INCLUDED_
#endif // _SOCK_IPC_COMMS_CLASS_HEADER_INCLUDED_
