#include "evxaServer.h"
#include <evxaTester.h> // Set of helper classes that address tester side access/threading


#define MAX_EVXA_SERVER_LISTENERS 32

//---------------------------------------
// class CevxaSocketComms
CevxaSocketComms::CevxaSocketComms() 
{ 
    m_socketId = NULL; 
    m_headerProcessed = false;
}

CevxaSocketComms::CevxaSocketComms(SOCK_IPC *sock) 
{ 
    m_socketId = sock; 
    m_headerProcessed = false;
}

CevxaSocketComms::~CevxaSocketComms() 
{ 
    m_socketId = NULL;
}

SOCK_IPC *CevxaSocketComms::socketId(void) 
{ 
    return m_socketId;
}

STS& CevxaSocketComms::status(void) 
{ 
    return m_status;
}

IPC_MSG& CevxaSocketComms::message(void)  
{ 
    return m_message;
}

DSP_HDR& CevxaSocketComms::header(void)   
{ 
    return m_header;
}

bool CevxaSocketComms::processHeader(SOCK_IPC *sock) 
{
    bool ok = false;
    if (NULL != sock) m_socketId = sock;

    m_headerProcessed = false;

    if (NULL == m_socketId)	return false; // Early out when we have no socket.

    try {
	m_status.clear();
	m_message.read_msg(m_socketId, m_header, m_status);
	ok = m_status.ok();
    }
    catch (...) {
	ok = false;
    }
    if (ok)	m_headerProcessed = true;

    return ok;
}

bool CevxaSocketComms::readHandshake(bool goodReply) 
{
    if (!m_headerProcessed)	return false; // Dont even try.

    //debugOut("readHandshake", true);
    bool ok = true;
    m_status.clear();
    m_message.close_read(m_status);
    if (!m_status.ok()) {
	//debugOut("readHandshake close_read error: ") << m_status.msg() << std::endl;
    }

    if (ok)	ok = m_status.ok();
    m_status.clear();
    m_message.reply((goodReply ? STS_OK : STS_UNKNOWN_CMD), m_status);
    if (!m_status.ok()) {
	//debugOut("readHandshake reply error: ") << m_status.msg() << std::endl;

    }
    if (!goodReply) {
	//debugOut("readHandshake send close write", true);
	m_status.clear();
	m_message.close_write(m_status);
    }
    if (ok)	ok = m_status.ok();

    return ok;
}

bool CevxaSocketComms::readStr(std::string& data, bool closeRead) 
{
    if (!m_headerProcessed)	return false; // Dont even try.

    m_status.clear();
    char *l_rStr = NULL;
    bool ok = true;
    m_message.read_lstr((TEXT*&)l_rStr, m_status);
    if (m_status.ok()) {
	data = l_rStr;
    } else ok = false;

    if (NULL != l_rStr) {
	delete[] l_rStr;
	l_rStr = NULL;
    }
    if (closeRead) readHandshake(ok);
    return ok;
}

bool CevxaSocketComms::readUnsignedLong(unsigned int& data, bool closeRead) 
{
    if (!m_headerProcessed)	return false; // Dont even try.

    m_status.clear();
    unsigned int l_ulong;
    bool ok = true;
    m_message.read_data(&l_ulong, sizeof(l_ulong), m_status);
    if (m_status.ok()) {
	data = l_ulong;
    } else ok = false;

    if (closeRead) readHandshake(ok);
    return ok;
}

bool CevxaSocketComms::readInt(int& data, bool closeRead) 
{
    if (!m_headerProcessed)	return false; // Dont even try.

    m_status.clear();
    int l_iData = 0;
    bool ok = true;
    m_message.read_data(&l_iData, sizeof(l_iData), m_status);
    if (m_status.ok()) {
	data = l_iData;
    } else ok = false;

    if (closeRead) readHandshake(ok);
    return ok;
}

bool CevxaSocketComms::readLong(int& data, bool closeRead) 
{
    if (!m_headerProcessed)	return false; // Dont even try.

    m_status.clear();
    signed int l_lData = 0;
    bool ok = true;
    m_message.read_data(&l_lData, sizeof(l_lData), m_status);
    if (m_status.ok()) {
	data = l_lData;
    } else ok = false;

    if (closeRead) readHandshake(ok);
    return ok;
}

bool CevxaSocketComms::readBool(bool& data, bool closeRead) 
{
    if (!m_headerProcessed)	return false; // Dont even try.

    m_status.clear();
    bool l_lData = false;
    bool ok = true;
    m_message.read_data(&l_lData, sizeof(l_lData), m_status);
    if (m_status.ok()) {
	data = l_lData;
    } else ok = false;

    if (closeRead) readHandshake(ok);
    return ok;
}

bool CevxaSocketComms::writeInt(int data, bool closeWrite) 
{
    if (!m_headerProcessed)	return false; // Dont even try.

    m_status.clear();
    m_message.write_data(&data, sizeof(data), m_status);
    bool ok = m_status.ok();
    if (closeWrite) {
	m_message.close_write(m_status);
	if (ok)	ok = m_status.ok();
    }

    return ok;
}

bool CevxaSocketComms::writeLong(int data, bool closeWrite) 
{
    if (!m_headerProcessed)	return false; // Dont even try.

    m_status.clear();
    m_message.write_data(&data, sizeof(data), m_status);
    bool ok = m_status.ok();
    if (closeWrite) {
	m_message.close_write(m_status);
	if (ok)	ok = m_status.ok();
    }

    return ok;
}

bool CevxaSocketComms::writeStr(const std::string& data, bool closeWrite) 
{
    if (!m_headerProcessed)	return false; // Dont even try.

    m_status.clear();
    m_message.write_lstr((TEXT*)data.c_str(), m_status);
    bool ok = m_status.ok();
    if (closeWrite) {
	m_message.close_write(m_status);
	if (ok)	ok = m_status.ok();
    }

    return ok;
}

bool CevxaSocketComms::closeWrite(void) 
{
    m_message.close_write(m_status);
    return m_status.ok();
}

//------------------------------------------------
// class CevxaServer
CevxaServer::CevxaServer() : m_testerName(""), m_pwrupService(0) 
{ 
    commonInit(); 
}

CevxaServer::CevxaServer(const std::string& testerName, unsigned int pwrUp) : m_testerName(testerName), m_pwrupService(pwrUp) 
{ 
    commonInit(); 
}

CevxaServer::~CevxaServer() 
{ 
    stopServer(); 
}

void CevxaServer::commonInit(void) 
{
    m_evxaBindSocket = NULL;
    if (!m_haveListeners.lockStatus()) m_haveListeners.access();
    if (m_listenerMapAccess.lockStatus()) m_listenerMapAccess.release();
    if (m_ShuttingDownServer.lockStatus()) m_ShuttingDownServer.release();

    m_evxaBindThread.setCallback(this);
    m_evxaBindThread.setUserData(EVXA_BIND_THREAD);

    m_evxaListenerThread.setCallback(this);
    m_evxaListenerThread.setUserData(EVXA_ACCEPTED_SOCKETS_THREAD);
}

const std::string& CevxaServer::serverName(void) 
{ 
    return m_testerName; 
}

const std::string& CevxaServer::serverName(const std::string& tn) 
{ 
    m_testerName = tn; 
    return m_testerName; 
}

unsigned int CevxaServer::pwrupService(void) 
{ 
    return m_pwrupService; 
}

unsigned int CevxaServer::pwrupService(unsigned int pun) 
{ 
    m_pwrupService = pun; 
    return m_pwrupService; 
}

bool CevxaServer::startServer(void) 
{
    bool ok = true;
    ok &= m_evxaListenerThread.start();
    ok &= m_evxaBindThread.start();
    return ok;
}

bool CevxaServer::stopServer(void) 
{
    bool ok = true;
    ok &= m_evxaListenerThread.stop();
    ok &= m_evxaBindThread.stop();
    return true;
}

bool CevxaServer::run(int userID, void *pUserData) 
{
    bool l_binder   = (EVXA_BIND_THREAD == userID);
    bool l_listener = (EVXA_ACCEPTED_SOCKETS_THREAD == userID);

    while (!stopRequested(userID)) {
	if (l_binder)           doMonitorEvxaBinds();
	else if (l_listener)	doMonitorEvxaListeners();
    }

    if (l_binder) shutdownEvxaListener();

    return true;
}

bool CevxaServer::shutdownEvxaListener(void) 
{
    curi::utilities::EntryLock<curi::utilities::CsemaphoreCtrl> l_lockListenMap(m_listenerMapAccess, 5000);
    curi::utilities::EntryLock<curi::utilities::CsemaphoreCtrl> l_lockHaveListen(m_haveListeners, 1000);

    bool ok_l = l_lockListenMap.locked();
    bool ok_a = l_lockHaveListen.locked();

    if (ok_l || ok_a) { // we have effectivly stopped the listerner tread, it will terminate as needed.
	if (ok_l) {
	    std::map<int, SOCK_IPC*>::iterator iter;
	    for (iter = m_evxaListeners.begin(); iter != m_evxaListeners.end(); iter++) {
		try {
		    if (NULL != iter->second) delete iter->second;
		    close(iter->first);
		}
		catch (...) {
		}
	    }
	    m_evxaListeners.clear();;   // remove any remains of the map.
	}
    }

    if (NULL != m_evxaBindSocket) { // Should never happen, but just to be sure.
	STS sts;
	m_evxaBindSocket->unpublish_service((TEXT*)m_testerName.c_str(), (LTXService) m_pwrupService, sts);
	m_evxaBindSocket->close(sts);
	delete m_evxaBindSocket;
	m_evxaBindSocket = NULL;
    }
    return true; // add logic later.
}

bool CevxaServer::doMonitorEvxaBinds(void) 
{
    if (m_evxaBindSocket) {
	static cmos_PrecisionTimer l_timer;

	l_timer.mark();
	// We check for published every 10 seconds, any faster seams overkill.
	if (l_timer.getRunTime().tv_sec > 10) {
	    if (!m_evxaBindSocket->service_is_published((TEXT*)m_testerName.c_str(), (LTXService) m_pwrupService)) {
		shutdownEvxaListener();
	    }
	    l_timer.reStart();
	}
    }

    if (NULL == m_evxaBindSocket) {
	if (m_testerName.length() < 1) return false;

	STS sts;
	m_evxaBindSocket = new SOCK_IPC;

	if (!m_evxaBindSocket) return false;

	m_evxaBindSocket->make_connect_sock((LTXService) m_pwrupService, sts);
	m_evxaBindSocket->publish_service((TEXT*)m_testerName.c_str(), (LTXService) m_pwrupService, sts);
	if (listen(m_evxaBindSocket->sid(), MAX_EVXA_SERVER_LISTENERS) < 0) {
	    m_evxaBindSocket->unpublish_service((TEXT*)m_testerName.c_str(), (LTXService) m_pwrupService, sts);
	    m_evxaBindSocket->close();
	    delete m_evxaBindSocket;
	    m_evxaBindSocket = NULL;
	    return false;
	}
    }

    fd_set l_watchFd, l_errFd;

    FD_ZERO(&l_watchFd);
    FD_ZERO(&l_errFd);

    FD_SET(m_evxaBindSocket->sid(), &l_watchFd);
    FD_SET(m_evxaBindSocket->sid(), &l_errFd); // pselect really only monitors sockets on the error set, so do not expect file or stdio stuff here.

    struct timespec tv;
    tv.tv_sec = 1; // Set timeout on bind requests to 1 second, no need to be as agressive as the listener timeouts.
    tv.tv_nsec = 0;

    bool haveListen = false;
    {
	CSemLock l(m_listenerMapAccess, 100);
	haveListen = (m_evxaListeners.size() < 1) && !m_haveListeners.lockStatus();
    }
    if (haveListen) m_haveListeners.access(); // slow things down in listeners thread.
    int selMask = pselect((1 + m_evxaBindSocket->sid()), &l_watchFd, NULL, &l_errFd, &tv, NULL);

    // We waited for a time above, so recheck the stop status before
    // opening any new sockets.
    if (!stopRequested() && (selMask > 0)) {
	int l_socket = accept(m_evxaBindSocket->sid(), 0, 0);
	if (l_socket > -1) {
	    SOCK_IPC *newSock = new SOCK_IPC(l_socket);
	    CSemLock l(m_listenerMapAccess, 1000);
	    if (l.locked()) {
		std::map<int, SOCK_IPC*>::iterator iter = m_evxaListeners.find(l_socket);
		if (m_evxaListeners.end() != iter) { // ouch, did not remove a closed socket.
		    delete iter->second;
		    iter->second = newSock;
		} else m_evxaListeners[l_socket] = newSock;
		if (m_haveListeners.lockStatus()) m_haveListeners.release();
	    }
	    else {
		shutdown(l_socket, SHUT_RDWR);
		close(l_socket);
	    }
	}
    }
    return true;
}

bool CevxaServer::doMonitorEvxaListeners(void) 
{
    if (!m_haveListeners.waitForAccess(100)) return true;

    if (NULL == m_evxaBindSocket) return false;

    // All monitors run on 40ms timeouts, this allows us to check if stopRequested() was activated.
    // 40ms is choosen as it is above the minimum sleep time for process switching.

    struct timespec tv;
    tv.tv_sec = 0;
    tv.tv_nsec = 40000000; // 40ms

    fd_set l_watchFd, l_errFd;

    FD_ZERO(&l_watchFd);
    FD_ZERO(&l_errFd);

    std::map<int, SOCK_IPC*>::iterator iter;
    int lastSocket = 0;
    {
	CSemLock l(m_listenerMapAccess, 100);
	if (!l.locked()) return false;
	for (iter = m_evxaListeners.begin(); iter != m_evxaListeners.end(); iter++) {
	    FD_SET(iter->first, &l_watchFd);
	    FD_SET(iter->first, &l_errFd); // pselect really only monitors sockets on the error set, so do not expect file or stdio stuff here.
	    if (iter->first > lastSocket) lastSocket = iter->first;
	}
    }

    std::vector<SOCK_IPC*> theSockets;
    std::vector<SOCK_IPC*> removeSockets;

    try {
	// will use sigmask later.
	int selMask = pselect((1 + lastSocket), &l_watchFd, NULL, &l_errFd, &tv, NULL);
	// We waited for a time above, so recheck the stop status before
	// opening any new sockets.
	if (!stopRequested() && (selMask > 0)) {
	    for (iter = m_evxaListeners.begin(); iter != m_evxaListeners.end(); iter++) {
		if (FD_ISSET(iter->first, &l_errFd)) {
		    shutdown(iter->first, SHUT_RDWR);
		    close(iter->first);
		    CSemLock l(m_listenerMapAccess, 100);
		    if (l.locked()) m_evxaListeners.erase(iter);
		} else if (FD_ISSET(iter->first, &l_watchFd)) {
		    char buf[4];
		    if (recv(iter->first, buf, sizeof(buf), MSG_PEEK) < 1) {
			// Either the socket shutdown nicely or badly, either way it is gone.
			shutdown(iter->first, SHUT_RDWR);
			close(iter->first);
			CSemLock l(m_listenerMapAccess, 100);
			if (l.locked()) m_evxaListeners.erase(iter);
		    } else theSockets.push_back(iter->second);
		}
	    }
	}
	if (m_evxaListeners.size() < 1) m_haveListeners.access();
    }
    catch (...) {
    }

    if (theSockets.size() > 0) {
	for (size_t idx = 0; idx < theSockets.size(); idx++) {
	    // In case we loose a socket during processing, next pselect should clean it up
	    bool ok = false;
	    try { ok = processEvxaCommand(theSockets[idx]); }
	    catch (...) {ok = false; }
	    if (!ok) { // Removing socket from the list.
		CSemLock l(m_listenerMapAccess, 2000);
		if (l.locked()) {
		    iter = m_evxaListeners.find(theSockets[idx]->sid());
		    if (iter != m_evxaListeners.end()) {
			shutdown(iter->first, SHUT_RDWR);
			close(iter->first);
			m_evxaListeners.erase(iter);
			if (m_evxaListeners.size() < 1) m_haveListeners.access();
		    }
		}
	    }
	}
    }

    return true; // allows test for stopRequested.
}
