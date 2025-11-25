#include "faproc.h"

#include <evxa/EVXA.hxx>

#include <evxa/TesterConnection.hxx>
#include <evxa/TestheadConnection.hxx>
#include <evxa/ProgramControl.hxx>

#include <evxa/StateNotification.hxx>
#include <evxa/EvxioStreamsClient.hxx>

#include <include/ipc_msg.hxx>
#include <include/cmds.h>
#include <include/sock_ipc.hxx>

#include "testerAccess.h"
#include "curiRobotIF.h"
#include <curi_util_signalMonitor.h>
#include "testerInterface.h"
#include "testHeadInterface.h"

#define MAX_FAPROC_SERVER_LISTENERS 64

/*!
 * \ingroup engDoc
 *
 * \brief Main interface class to the tester
 *
 * All tester interfaces pass through this class,
 * being used as a learning class for the moment.
 *
*/


//==========================================================
//======== Wrapper class to simplify some of the comms =====
//==========================================================

class CfaSocketComms {
private:
	SOCK_IPC *m_socketId;
	STS m_status;
	IPC_MSG m_message;
	DSP_HDR m_header;
	bool m_headerProcessed;
public:
	CfaSocketComms() { m_socketId = NULL; m_headerProcessed = false;}
	CfaSocketComms(SOCK_IPC *sock) { m_socketId = sock; m_headerProcessed = false;}

	virtual ~CfaSocketComms() { m_socketId = NULL;}

	SOCK_IPC *socketId(void) { return m_socketId;}
	STS      &status(void  ) { return m_status;}
	IPC_MSG  &message(void)  { return m_message;}
	DSP_HDR  &header(void)   { return m_header;}

	bool processHeader(SOCK_IPC *sock = NULL) {
		bool ok = false;
		if (NULL != sock) m_socketId = sock;

		m_headerProcessed = false;

		if (NULL == m_socketId)	return false; // Early out when we have no socket.

		try {
			m_status.clear();
			m_message.read_msg(m_socketId, m_header, m_status);
			ok = m_status.ok();
//			if (!m_status.ok()) {
//				m_status.clear();
//				m_message.close_read(m_status);
//				m_status.clear(); // Already failing, just ignoring extra fails.
//				m_message.reply(STS_ERROR, m_status);
//				m_message.close_write(m_status);
//
//			} else ok = true;
		} catch (...) {
			ok = false;
		}
		if (ok)	m_headerProcessed = true;

		return ok;
	}

	bool readHandshake(bool goodReply) {
		if (!m_headerProcessed)	return false; // Dont even try.

		bool ok = true;
		m_status.clear();
		m_message.close_read(m_status);

		if (ok)	ok = m_status.ok();
		m_message.reply((goodReply ? STS_OK : STS_ERROR), m_status);

		if (ok)	ok = m_status.ok();

		return ok;
	}

	bool readStr(std::string& data, bool closeRead = false) {
		if (!m_headerProcessed)	return false; // Dont even try.

		m_status.clear();
		char *l_rStr = NULL;
		bool ok = true;
		m_message.read_lstr((TEXT *&) l_rStr, m_status);
		if (m_status.ok()) {
			data = l_rStr;
		} else ok = false;

		if (NULL != l_rStr) {
			delete [] l_rStr;
			l_rStr = NULL;
		}
		if (closeRead) readHandshake(ok);
		return ok;
	}

	bool readUnsignedLong(unsigned long& data, bool closeRead = false) {
		if (!m_headerProcessed)	return false; // Dont even try.

		m_status.clear();
		unsigned long l_ulong;
		bool ok = true;
		m_message.read_data(&l_ulong, sizeof(l_ulong), m_status);
		if (m_status.ok()) {
			data = l_ulong;
		} else ok = false;

		if (closeRead) readHandshake(ok);
		return ok;
	}

	bool readInt(int& data, bool closeRead = false) {
		if (!m_headerProcessed)	return false; // Dont even try.

		m_status.clear();
		int l_iData;
		bool ok = true;
		m_message.read_data(&l_iData, sizeof(l_iData), m_status);
		if (m_status.ok()) {
			data = l_iData;
		} else ok = false;

		if (closeRead) readHandshake(ok);
		return ok;
	}

	bool readLong(long& data, bool closeRead = false) {
		if (!m_headerProcessed)	return false; // Dont even try.

		m_status.clear();
		long l_lData;
		bool ok = true;
		m_message.read_data(&l_lData, sizeof(l_lData), m_status);
		if (m_status.ok()) {
			data = l_lData;
		} else ok = false;

		if (closeRead) readHandshake(ok);
		return ok;
	}

	bool writeInt(int data, bool closeWrite = false) {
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
	bool writeLong(long data, bool closeWrite = false) {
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


	bool writeStr(const std::string& data, bool closeWrite = false) {
		if (!m_headerProcessed)	return false; // Dont even try.

		m_status.clear();
		m_message.write_lstr((TEXT *)data.c_str(), m_status);
		bool ok = m_status.ok();
		if (closeWrite) {
			m_message.close_write(m_status);
			if (ok)	ok = m_status.ok();
		}

		return ok;
	}

	bool closeWrite(void) {
		m_message.close_write(m_status);
		return m_status.ok();
	}


};

//==========================================================
//==========================================================
//==========================================================


/*!
 * \internal
 *
 * \brief Called by all constructors
 *
 * commonInit is called by all constructors of CfaTester. It's purpose is to have a common
 * location for all class member initializations so they are not copied into each
 * constructor function and thus create a potential for missing initilaizations.
 *
 * \note
 * No Notes at this time
 *
 * \see
 * CfaTester(), CfaTester(const std::string& tester)
 * \n engDoc
 * \n CfaTester
 *
 */

void CfaTester::commonInit(bool debug) {

	debugData(debug);

	m_theTester = NULL;
	m_heads[1] = NULL;
	m_faProcBindSocket = NULL;
	m_curi = NULL;
	m_timeout = -1.0;
	m_startCuriThread = false;
	m_startFaprocThread = false;

	// Using semphores, so do some extra checks to prevent lockup
	if (!m_haveListeners.lockStatus()) m_haveListeners.access();
	if (m_listenerMapAccess.lockStatus()) m_listenerMapAccess.release();
	if (m_createCuriInterface.lockStatus())	m_createCuriInterface.release();
	if (m_ShuttingDownServer.lockStatus()) m_ShuttingDownServer.release();


	m_curiThread.setCallback(this);
	m_curiThread.setUserData(CURI_THREAD);

	m_faprocBindThread.setCallback(this);
	m_faprocBindThread.setUserData(FAPROC_BIND_THREAD);

	m_faprocListenerThread.setCallback(this);
	m_faprocListenerThread.setUserData(FAPROC_ACCEPTED_SOCKETS_THREAD);

}

void CfaTester::onExitSignal(const siginfo_t& sigInfo)
{
	debugOut("Caught exit signal: ") << sigInfo.si_signo << std::endl;

	std::vector<unsigned long> localShutdownList;

	std::map<unsigned long, CfaTestHead *>::iterator iter;

	for (iter = m_heads.begin(); iter!= m_heads.end(); iter++) localShutdownList.push_back(iter->first);

	for (size_t idx = 0; idx < localShutdownList.size(); idx++) m_shutdownHead.push(localShutdownList[idx]);

	shutdownServer();

}

void CfaTester::shutdownServer(void)
{
	if (!m_ShuttingDownServer.access(5000)) return;

	// if (NULL != m_curi) m_curi->invoke("End Lot");

	m_faprocBindThread.stop();
	m_faprocListenerThread.stop();
	m_curiThread.stop();

	m_ShuttingDownServer.release();
}
/*!
 *
 * \brief Default constructor
 *
 * The default constructor, will try to determine the tester name based on rules of environment and user name
 *
 * \note
 * No Notes at this time
 *
 * \see
 * CfaTester(const std::string& tester), commonInit()
 * \n engDoc
 * \n CfaTester
 *
 */

CfaTester::CfaTester() : m_testerName("sim") {
	commonInit(false);
}

CfaTester::CfaTester(bool debug) : m_testerName("sim") {
	commonInit(debug);
}

/*!
 *
 * \brief Constructor specifying tester name.
 *
 * The constructor, The tester name is passed to the constructor.
 *
 * \param[in] tester
 *  Pass by reference tester name.
 *
 * \note
 * No Notes at this time
 *
 * \see
 * CfaTester(), commonInit()
 * \n engDoc
 * \n CfaTester
 *
 */
CfaTester::CfaTester(const std::string& tester) : m_testerName(tester)
{
	commonInit(false);
}

CfaTester::CfaTester(const std::string& tester, bool debug) : m_testerName(tester)
{
	commonInit(debug);
}

CfaTester::CfaTester(const std::string& tester, unsigned long testHead) : m_testerName(tester)
{
	commonInit(false);
	m_heads.clear();
	m_heads[testHead] = NULL;


}

CfaTester::CfaTester(const std::string& tester, unsigned long testHead, bool debug) : m_testerName(tester)
{
	commonInit(debug);
	m_heads.clear();
	m_heads[testHead] = NULL;


}

CfaTester::~CfaTester() 
{
	if (NULL != m_theTester) {

		std::map<unsigned long, CfaTestHead *>::iterator iter;
		for (iter = m_heads.begin(); iter != m_heads.end(); iter++) {
			if (NULL != iter->second) delete iter->second;
		}
		m_heads.clear();

		std::map<unsigned long, TestheadConnection *>::iterator dIter;
		for (dIter = m_directHeads.begin(); dIter != m_directHeads.end(); dIter++) {
			if (NULL != dIter->second) delete dIter->second;
		}
		m_directHeads.clear();

		delete m_theTester;
		m_theTester = NULL;
	}

	shutdownServer();
}

CtesterAccess& CfaTester::getTesterAccess(void)
{
	return *this;
}

// This is where CURI runs. The thread will be run once
// the program is loaded, and halted when the program is unloaded.
// 

bool CfaTester::isFaServer(void)
{
	return (m_startFaprocThread && (NULL != m_faProcBindSocket));
}

bool CfaTester::startCuriInterface(bool forFutureUse)
{
	// Keep all processing in the m_curi loop as this function is polled often to restart the intereface as needed.
	// By doing this, then the function becomes a single if () return;

	if (NULL == m_curi) {
		try { // We use semaphores incase one of the threads is trying to start this, in which case, prevent other threads
			  // doing the same thing.
			if (m_createCuriInterface.access(1000)) {
				m_curi = new CcuriRobotIF(getTesterAccess());
				m_createCuriInterface.release();
			}
		} catch (...) {
			m_curi = NULL; // Just to be sure.
			return false;
		}
		if (NULL == m_curi)	return false;
	}

	return true;
}


bool CfaTester::selectCuriEquipment(const std::string& whichEquipment, bool forFutureUse)
{
	if (!isFaServer()) {
		return false; // Maybe we should start the thread here, however
					  // currently assuming that if the thread is not allowed to run, then
					  // we are not allowed to be the controller.
	}

	bool ok = startCuriInterface(forFutureUse);



	if (ok) {
		if ((0 == whichEquipment.length()) && (0 == m_curi->get("Current Equipment").length()))	ok = false;
		else {
			if (ok)	ok = m_curi->invoke("setEquipment", whichEquipment);
			ok = (0 == m_curi->get("Current Equipment").compare(whichEquipment));
		}
	}

	// Get some information from the tester and pass to CURI before actually starting.


	if (ok)	ok = connectToTester();


	if (ok) {
		long curSite = 0;
		siteInfoArray headInfo;
		std::map<unsigned long, CfaTestHead *>::iterator headIter;
		for (headIter = m_heads.begin(); headIter != m_heads.end(); headIter++) {
			if (NULL != headIter->second) {
				if (headIter->second->getProgramControl().isProgramLoaded()) {
					long nSites = headIter->second->getProgramControl().getNumberOfLoadedSites();
					if (nSites)	nSites--; // Dont dec if report is 0, otherwise, tester will report n+1 sites.
					if (nSites) {
						for (long idx = 0; idx < nSites; idx++, curSite++) {
							headInfo.push_back(siteInfo(curSite, headIter->first, idx, 0));

						}
					}
				}
			}
		}
		if (curSite > 0) m_curi->setTesterSiteInfo(headInfo);
		else ok	= false;

		debugOut("Added ") << curSite << " sites to curi control" << std::endl;

		// Not sure what the function names are here, so lets just add the code
		// in a commented form.

#if 0
		if (ok) {
			if (NULL != headIter->second) {
				if (headIter->second->getProgramControl().inLot()) {
					m_curi->invoke("continue lot", headIter->second->getProgramControl().getLotInformation(EVX_LotLotID));
					if (headIter->second->getProgramControl().inMap()) {
						m_curi->invoke("continue map", headIter->second->getProgramControl().getLotInformation(EVX_LotWaferID));
					}
				}
			}
		}
#endif
	}

	if (ok)	m_curiThread.start();

	return ok;
}


bool CfaTester::run(long userID, void *pUserData)
{
	bool l_curiThread = (CURI_THREAD == userID);
	bool l_binder = (FAPROC_BIND_THREAD == userID);
	bool l_listener = (FAPROC_ACCEPTED_SOCKETS_THREAD == userID);



	// As the configuration file may have changed, we need to check if
	// a configuration rescan is needed.

	while (!stopRequested()) {
		// poll CURI.
		if (l_curiThread) {
			if (NULL == m_curi)	return false; // Somehow curi got pulled out from under us, so get out.
			m_curi->poll();
		}
		else if (l_binder) doMonitorFaprocBinds();
		else if (l_listener)	doMonitorFaprocListeners();
	}

	if (l_binder) shutdownFaProcListener();

	return true;
}


void CfaTester::stopRequestedEvent(long userID, void *pUserData)
{
	if (CURI_THREAD == userID) {
		if (NULL != m_curi) m_curi->invoke("quit");
	}
}

bool CfaTester::shutdownFaProcListener(void)
{
	bool ok_l = m_listenerMapAccess.access(1000); // 1 second to get access
	bool ok_a = m_haveListeners.access(1000);
	if (ok_l || ok_a) {	// we have effectivly stopped the listerner tread, it will terminate as needed.
		if (ok_l) {
			std::map<int, SOCK_IPC *>::iterator iter;
			for (iter = m_faListeners.begin(); iter != m_faListeners.end(); iter++) {
				try {
					if (NULL != iter->second) delete iter->second;
					close(iter->first);
				} catch (...) {
				}
			}
			m_faListeners.clear();;	// remove any remains of the map.
			m_listenerMapAccess.release(); // This will let the lister thead know not to start any new listeners.
		}
	}
	if (NULL != m_faProcBindSocket) { // Should never happen, but just to be sure.
		STS sts;
		m_faProcBindSocket->unpublish_service((TEXT *) this->m_testerName.c_str(), eFaproc, sts);   
		m_faProcBindSocket->close(sts);
		delete m_faProcBindSocket;
		m_faProcBindSocket = NULL;
	}
	return true; // add logic later.
}

bool CfaTester::doMonitorFaprocBinds(void)
{

	if (m_faProcBindSocket) {
		static cmos_PrecisionTimer l_timer;

		l_timer.mark();
		// We check for published every 10 seconds, any faster seams overkill.
		if (l_timer.getRunTime().tv_sec > 10) {
			if (!m_faProcBindSocket->service_is_published((TEXT *) m_testerName.c_str(), eFaproc)) {
				shutdownFaProcListener();
			}
			l_timer.reStart();
		}
	}

	if (NULL == m_faProcBindSocket) {
		STS sts;
		m_faProcBindSocket = new SOCK_IPC;

		if (!m_faProcBindSocket) return false;

		m_faProcBindSocket->make_connect_sock(eFaproc, sts);
		m_faProcBindSocket->publish_service((TEXT *) m_testerName.c_str(), eFaproc, sts);
		if (listen(m_faProcBindSocket->sid(), MAX_FAPROC_SERVER_LISTENERS) < 0) {
			m_faProcBindSocket->unpublish_service((TEXT *) this->m_testerName.c_str(), eFaproc, sts);
			m_faProcBindSocket->close();
			delete m_faProcBindSocket;
			m_faProcBindSocket = NULL;
			return false;
		}
	}

	fd_set l_watchFd, l_errFd;

	FD_ZERO(&l_watchFd);
	FD_ZERO(&l_errFd);

	FD_SET(m_faProcBindSocket->sid(), &l_watchFd);
	FD_SET(m_faProcBindSocket->sid(), &l_errFd); // pselect really only monitors sockets on the error set, so do not expect file or stdio stuff here.


	struct timespec tv;
	tv.tv_sec = 1; // Set timeout on bind requests to 1 second, no need to be as agressive as the listener timeouts.
	tv.tv_nsec = 0;

	if ((m_faListeners.size() < 0) && !m_haveListeners.lockStatus()) m_haveListeners.access(); // slow things down in listeners thread.
	int selMask = pselect((1+m_faProcBindSocket->sid()), &l_watchFd, NULL, &l_errFd, &tv, NULL);

        // We waited for a time above, so recheck the stop status before
        // opening any new sockets.
	if (!stopRequested() && (selMask > 0)) {
		int l_socket = accept(m_faProcBindSocket->sid(), 0, 0);
		if (l_socket > -1) {
			SOCK_IPC * newSock = new SOCK_IPC(l_socket);
			if (m_listenerMapAccess.access(1000)) {
				std::map<int, SOCK_IPC *>::iterator iter = m_faListeners.find(l_socket);
				if (m_faListeners.end() != iter) { // ouch, did not remove a closed socket.
					delete iter->second;
					iter->second = newSock;
				} else m_faListeners[l_socket] = newSock;
				if (m_haveListeners.lockStatus()) m_haveListeners.release();
				m_listenerMapAccess.release();
			}
		}
	}
	return true;

}

bool CfaTester::doMonitorFaprocListeners(void)
{
	if (!m_haveListeners.waitForAccess(100)) return true; // 100ms timeouts to get listeners. Normal return., waitFor does a release also.
	if (!m_listenerMapAccess.access(100)) return true; // 100ms timeouts to get listeners. Normal return.

	if (NULL == m_faProcBindSocket) {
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
	for (iter = m_faListeners.begin(); iter != m_faListeners.end(); iter++) {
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
			for (iter = m_faListeners.begin(); iter != m_faListeners.end(); iter++) {
				if (FD_ISSET(iter->first, &l_errFd)) {
					shutdown(iter->first, SHUT_RDWR);
					close(iter->first);
					m_faListeners.erase(iter);
				} else if (FD_ISSET(iter->first, &l_watchFd)) {
					char buf[4];
					if (recv(iter->first, buf, sizeof(buf), MSG_PEEK) < 1) {
						// Either the socket shutdown nicely or badly, either way it is gone.
						shutdown(iter->first, SHUT_RDWR);
						close(iter->first);
						m_faListeners.erase(iter);
					}
					else theSockets.push_back(iter->second);
				}
			}
		}
		if (m_faListeners.size() < 1) m_haveListeners.access();
	} catch (...) {
	}


	m_listenerMapAccess.release(); // we have our info, pass back to pool
	_SLEEP_MSEC_(0);

	if (theSockets.size() > 0) {
		for (size_t idx = 0; idx < theSockets.size(); idx++) {
			// In case we loose a socket during processing, next pselect should clean it up
			bool ok = false;
			try { ok = processFaProcCommand(theSockets[idx]); } catch (...) { ok = false; } 
			if (!ok) { // Removing socket from the list.
				if (m_listenerMapAccess.access(1000)) {
					iter = m_faListeners.find(theSockets[idx]->sid());
					if (iter != m_faListeners.end()) {
						shutdown(iter->first, SHUT_RDWR);
						close(iter->first);
						m_faListeners.erase(iter);
						if (m_faListeners.size() < 1) m_haveListeners.access();
					}
					m_listenerMapAccess.release(); // we have updated our info, pass back to pool
				}

				
			}
		}
	}

	return true; // allows test for stopRequested.
}


bool CfaTester::listenerProcess(bool b, bool startCuri)
{
	m_startFaprocThread = b;
	// Rethink this logic.
	if (!b)	m_startCuriThread = b; // We must be listening on the faproc port if curi is to run
	else m_startCuriThread = startCuri;	// however curi does not need to run on a listener process.

	if (m_startFaprocThread) {
		startCuriInterface();
		// This could be achieved with a single thread and pselect, however the bind thread
		// is used as a cleanup thread also.
		m_faprocBindThread.start();
		m_faprocListenerThread.start();
	}
	return m_startFaprocThread;

}

/*!
 * \internal
 *
 * \brief Connect to a tester.
 *
 * connectToTester full description
 *
 * \note
 * No Notes at this time
 *
 * \returns
 * \onTrue Connection to tester is successful
 * \onFalse Connection to tester failed.
 *
 * \see
 * CfaTester(), CfaTester(const std::string& tester)
 * \n engDoc
 * \n CfaTester
 *
 */

bool CfaTester::connectToTester(void)
{
	if (NULL != m_theTester) return true;
	bool ok = true;
	try {
		ok = (NULL != (m_theTester = new TesterConnection(m_testerName.c_str())));
	} catch (...) {
		ok = false;
	}

	if (ok) {
		if (EVXA::OK != m_theTester->getStatus()) {
			ok = false;
			delete m_theTester;
			m_theTester = NULL;
		}
	}

	return ok;
}

bool CfaTester::isConnected(unsigned long msTimeout)
{
	unsigned long l_head = 0;
	if (m_shutdownHead.pop(l_head, msTimeout)) {
		// Delete m_head instance as it is all shutdown.
		std::map<unsigned long, CfaTestHead *>::iterator whichHead = m_heads.find(l_head);
		if (whichHead != m_heads.end()) {
			if (NULL != whichHead->second) {
				debugOut("Removing test head reference :") << l_head << std::endl;
				delete whichHead->second;
				whichHead->second = NULL;
				// if reconnect, do that check here.

				// else remove from main head array
				std::map<unsigned long, TestheadConnection *>::iterator directHead = m_directHeads.find(l_head);
				if (m_directHeads.end() != directHead) {
					if (NULL != directHead->second) {
						delete directHead->second;
						m_directHeads.erase(directHead);
					}
				}
			}
		}
		// need a loop to test for multi head systems.
	}

	if (m_directHeads.size() < 1) {
		// We are also deleting the tester connection.
		if (NULL != m_theTester) delete m_theTester;
		m_theTester = NULL;
	}
	return(m_directHeads.size() > 0);
}


bool CfaTester::connectToHead(long whichHead) {
	long l_head = head(whichHead);
	if (l_head < 1)	return false;

	std::map<unsigned long, CfaTestHead *>::iterator headIter = m_heads.find(l_head);
	if (headIter != m_heads.end()) {
		if (NULL != headIter->second) return true; // early out
	}

	if (!connectToTester())	return false; // Can't connect to a head without a tester reference.

	try {
		if (headIter == m_heads.end()) {
			m_heads[l_head] = NULL;
			headIter = m_heads.find(l_head);
			if (headIter == m_heads.end()) return false; // Bad news.
		}


		if (NULL == headIter->second) {	// Are we just missing the head or the base connection
			std::map<unsigned long, TestheadConnection *>::iterator directIter = m_directHeads.find(l_head);
			if (directIter == m_directHeads.end()) { // Need to create base head connection
				m_directHeads[l_head] = new TestheadConnection((*m_theTester), l_head);
				// refind now.
				directIter = m_directHeads.find(l_head);
			}
			if (directIter == m_directHeads.end()) return false; // Bad things are happening...
			m_heads[l_head] = new CfaTestHead((*this), (*directIter->second), l_head);
		}

		headIter = m_heads.find(l_head);
		if ((headIter != m_heads.end()) && (NULL != headIter->second)) {
			return true;
		}
	} catch (...) {
	}

	return false; // Always make default false.
}

CuserApi& CfaTester::onHead(long whichHead) {
	if (!connectToHead(whichHead)) return m_defaults;
	try {
		std::map<unsigned long, CfaTestHead *>::iterator headIter = m_heads.find(head(whichHead));
		if (headIter != m_heads.end()) {
			if (NULL != headIter->second) return headIter->second->getUserApi();
		}
	} catch (...) {
	}

	return m_defaults;
}

bool CfaTester::getProgramName(std::string& programName, long whichHead) {
	bool retStatus = connectToTester();

	if (!retStatus)	return false;

	try {
		const char *ch = m_theTester->getProgramName(head(whichHead));
		if (NULL == ch)	retStatus = false;
		else programName = ch;
	} catch (...) {
		retStatus = false;
	}

	return retStatus;
}

bool CfaTester::getName(std::string& testerName) {
	bool retStatus = connectToTester();

	if (!retStatus)	return false;

	try {
		const char *ch = m_theTester->getName();
		if (NULL == ch)	retStatus = false;
		else testerName	= ch;
	} catch (...) {
		retStatus = false;
	}

	return retStatus;
}

bool CfaTester::getUserName(std::string& userName, long whichHead)
{
	bool retStatus = connectToTester();

	if (!retStatus)	return false;

	try {
		const char *ch = m_theTester->getUserName(head(whichHead));
		if (NULL == ch)	retStatus = false;
		else userName = ch;
	} catch (...) {
		retStatus = false;
	}

	return retStatus;
}

bool CfaTester::getTesterRevision(std::string& testerRev, long whichHead)
{
	bool retStatus = connectToTester();

	if (!retStatus)	return false;

	try {
		const char *ch = m_theTester->getTesterRevision(head(whichHead));
		if (NULL == ch)	retStatus = false;
		else testerRev = ch;
	} catch (...) {
		retStatus = false;
	}

	return retStatus;
}

bool CfaTester::getEnvisionRevision(std::string& rev, bool releaseDir, long whichHead)
{
	bool retStatus = false;

	try {
		const char *l_str = EVXA::getReleaseInfo((releaseDir ? 1 : 0));
		if (l_str != NULL) rev = l_str;
		return(l_str == NULL ? false : true);
	} catch (...) {
		retStatus = false;
	}

	return retStatus;
}

bool CfaTester::getTcStatus(std::string& tcStatus, long whichHead)
{
	bool retStatus = connectToTester();

	if (!retStatus)	return false;

	try {
		const char *ch = m_theTester->getTcStatus(head(whichHead));
		if (NULL == ch)	retStatus = false;
		else tcStatus = ch;
	} catch (...) {
		retStatus = false;
	}

	return retStatus;
}

bool CfaTester::getStatusBuffer(std::string& statusBuffer, long whichHead)
{
	bool retStatus = connectToTester();

	if (!retStatus)	return false;

	try {
		const char *ch = NULL;
		if (whichHead < 1) {
			ch = m_theTester->getStatusBuffer();
		}
//			else  ch = m_theTester->getStatusBuffer(head(whichHead)); // Going to use this for test head stuff later.
		if (NULL == ch)	retStatus = false;
		else statusBuffer = ch;
	} catch (...) {
		retStatus = false;
	}

	return retStatus;
}


bool CfaTester::isTesterReady(long whichHead)
{
	bool retStatus = connectToTester();

	if (!retStatus)	return false;

	try {
		retStatus = (m_theTester->isTesterReady(head(whichHead)) > 0 ? true : false);
	} catch (...) {
		retStatus = false;
	}

	return retStatus;
}

bool CfaTester::isHeadPowered(long whichHead)
{
	bool retStatus = connectToTester();

	if (!retStatus)	return false;

	try {
		if (whichHead < 1) {
			retStatus = (m_theTester->getStatusBuffer() > 0 ? true : false);
		}
//			retStatus = (m_theTester->HeadPowered(head(whichHead)) > 0 ? true : false); // Going to use this for test head stuff later.
	} catch (...) {
		retStatus = false;
	}

	return retStatus;
}

bool CfaTester::isProgramLoaded(long whichHead)
{
	bool retStatus = connectToTester();

	if (!retStatus)	return false; // early out.

	try {
		retStatus = (m_theTester->isProgramLoaded(head(whichHead)) > 0 ? true : false);
	} catch (...) {
		retStatus = false;
	}

	return retStatus;
}

bool CfaTester::isCadenceLoaded(long whichHead)
{
	bool retStatus = connectToTester();

	if (!retStatus)	return false;

	try {
		retStatus = (m_theTester->isCadenceLoaded(head(whichHead)) > 0 ? true : false);
	} catch (...) {
		retStatus = false;
	}

	return retStatus;
}

bool CfaTester::isEnvisionLoaded(long whichHead)
{
	bool retStatus = connectToTester();

	if (!retStatus)	return false;

	try {
		retStatus = (m_theTester->isEnvisionLoaded(head(whichHead)) > 0 ? true : false);
	} catch (...) {
		retStatus = false;
	}

	return retStatus;
}

bool CfaTester::isProgramRunning(long whichHead)
{
	bool retStatus = connectToTester();

	if (!retStatus)	return false;

	try {
		retStatus = (m_theTester->isProgramRunning(head(whichHead)) > 0 ? true : false);
	} catch (...) {
		retStatus = false;
	}

	return retStatus;
}

bool CfaTester::load(const std::string& pathAndProg, bool display, std::string& progLoaded, long whichHead) {

	if (isProgramLoaded(whichHead))	return false; // Not allowed to load on top.

	if (!connectToHead(whichHead)) return false;

	bool ok = onHead(whichHead).load(pathAndProg, true, display);

	if (ok && isProgramLoaded(whichHead)) {
		ok = getProgramName(progLoaded, whichHead);
	}

	return ok;
}


bool CfaTester::getProgramPath(std::string& pathAndProg, long whichHead)
{
	if (!connectToHead(whichHead)) return false;

	return onHead(whichHead).getProgramPath(pathAndProg);
}

bool CfaTester::getStartTime(std::string& startTime, long whichHead)
{
	if (!connectToHead(whichHead)) return false;

	return onHead(whichHead).getStartTime(startTime);
}

bool CfaTester::getDisplay(std::string& display, long whichHead)
{
	if (!connectToHead(whichHead)) return false;

	return onHead(whichHead).getDisplay(display);
}

bool CfaTester::getNicLtxHome(std::string& nic, long whichHead)
{
	if (!connectToHead(whichHead)) return false;

	return onHead(whichHead).getNicLtxHome(nic);
}

long CfaTester::head(long headSeed) {
	long l_head = (long) headSeed;
	if (l_head < 0) { // Use first head in class
		if (m_heads.size() > 0)	l_head = m_heads.begin()->first;
		else {
			l_head = 1;
			m_heads[1] = NULL;
		}
	}
	return l_head;
}

bool CfaTester::getTesterType(std::string& testerType, long whichHead)
{
	const char *l_testerType = EVXA::getTesterType(m_testerName.c_str(), FALSE);
	if (l_testerType != NULL) testerType = l_testerType;
	return(l_testerType == NULL ? false : true);
}



#if 0
unsigned long CfaTester::getNumTesterSites(bool oneBased)
{
	unsigned long nSites = 1;

	return(oneBased ? nSites + 1 : nSites);
}

bool CfaTester::getLotInformation(EVX_LOTINFO_TYPE whichInfo, std::string& lotInfo, long whichHead)
{
	return false;
}

bool CfaTester::setLotInformation(EVX_LOTINFO_TYPE whichInfo, const std::string& lotInfo, long whichHead)
{
	return false;
}
#endif


bool CfaTester::startActiveSites(
								std::vector<CtesterAccess::START_ACTION>& startAction,
								const std::vector<int>& xCoOrd,
								const std::vector<int>& yCoOrd,
								const std::vector<int>& zCoOrd,
								std::vector<long>& deviceNumber, const i2iMap& sa)
{ 
	if (m_heads.size() != 1) return false; // Single head only for the first pass, will fan out later.
	debugOut("startActiveSites: ") << startAction.size() << std::endl;

	std::vector<int> l_startSites(startAction);
	std::vector<int> l_x(xCoOrd); // Copy now, later these will be used for fan out.
	std::vector<int> l_y(yCoOrd); // Copy now, later these will be used for fan out.

	std::map<unsigned long, CfaTestHead *>::iterator headIter = m_heads.begin();

	if (NULL == headIter->second) return false;	// ouch.
	ProgramControl& prgCtrl = headIter->second->getProgramControl();

    // If the head is not ready for sites (in reset or something similar, then return false now,
    // this will cause CURI to store the sites are resend again.

    if (!headIter->second->startAllowed()) {
        char buffer[256];
        sprintf(buffer, "%d %d %d", l_startSites.size(), l_x[0], l_y[0]);
        debugOut("Not ready to start ") << buffer << std::endl;
        return false;
    }

	bool ok = true;
	prgCtrl.clearStatus();

	if (xCoOrd.size() > 0) {
		ok = (EVXA::OK == prgCtrl.setWaferCoords((int) l_startSites.size(), &l_startSites[0], &l_x[0], &l_y[0]));
		if (!ok) {
			debugOut("ERROR: CURI Set sites ready to test (setWaferCoords): ") << prgCtrl.getStatusBuffer() << std::endl;
			prgCtrl.clearStatus();
		}
	} else {
		ok = (EVXA::OK == prgCtrl.setSelectedSites((int) l_startSites.size(), &l_startSites[0]));
		if (!ok) {
			debugOut("ERROR: CURI Set sites ready to test (setSelectedSites): ") << prgCtrl.getStatusBuffer() << std::endl;
			prgCtrl.clearStatus();
		}
	}

	if (ok) {
		if (NULL != m_curi) m_curi->testingSites(sa);
		ok = (EVXA::OK == prgCtrl.start(EVXA::NO_WAIT));
		if (!ok) {
			debugOut("ERROR: CURI Set sites ready to test (start): ") << prgCtrl.getStatusBuffer() << std::endl;
			prgCtrl.clearStatus();
		}
	}


	return ok;
}


void CfaTester::programRunDone(long headID, const int array_size, int site[], int serial[], int sw_bin[],
							   int hw_bin[], int pass[], unsigned long dsp_status)
{

	if (NULL == m_curi)	return;	// CURI is gone, no idea why, but get out all the same.
	debugOut("programRunDone: Bin out head ") << headID << std::endl;
	// Translate head/sites back once fan out is complete.
	for (int ii=1; ii<array_size; ii++) {
		if (site[ii] == 1) { //valid site
			m_curi->setEndTest(ii-1, (pass[ii] == TRUE ? TEST_PASS : TEST_FAIL), sw_bin[ii], hw_bin[ii], false, "", "");
		}
	}

}

bool CfaTester::clearAlarm(const std::string &alarmReference)
{
	debugOut("Clearing Alarm: [") << alarmReference << "]" << std::endl;
	return true;
}
bool CfaTester::datalogUpdate(const long site, const std::string &token, const std::string &value, bool newToken)
{
	if (site < 0) debugOut("Global data : ");
	else		  debugOut("Site ")	<< site	<< " data : ";
	debugOut() << std::endl;

	debugOut("\t\tToken : ") << token << std::endl;
	debugOut("\t\tValue : ") << value;

	if (newToken) debugOut(" : New Token");

	debugOut() << std::endl;
	return true;
}
bool CfaTester::deviceEnd(long deviceNumber, binInfo &currentBinInfo, bool isMap, const mapInfo &currentMapInfo, const _TIMEVAL_ &endTime, const _TIMEVAL_ &runTime)
{
	return true;
}
bool CfaTester::deviceStart(long site, long &deviceNumber, bool isMap, const mapInfo &currentMapInfo, bool &isRetest, const _TIMEVAL_ &startTime, const _TIMEVAL_ &runTime)
{
	return true;
}
bool CfaTester::equipmentStatusChange(const std::string &equipmentID, bool loadStatus, bool mappingEquipment, const _TIMEVAL_ &startTime, const _TIMEVAL_ &runTime)
{
	debugOut("Equipment Change: ") << equipmentID << (mappingEquipment ? " mapping," : "") << (loadStatus ? " Loaded" : " Unloaded") << std::endl;
	showRuntime(runTime);

	return true;
}
bool CfaTester::lotEnd(const std::string &lotID, const _TIMEVAL_ &endTime, const _TIMEVAL_ &runTime)
{
	if (m_heads.size() != 1) return false; // Single head only for the first pass, will fan out later.
	std::map<unsigned long, CfaTestHead *>::iterator headIter = m_heads.begin();

	if (NULL == headIter->second) return false;	// ouch.
	ProgramControl& prgCtrl = headIter->second->getProgramControl();


	// User API interface here or wait for callback from evxa?

	prgCtrl.clearStatus();
	bool ok = (EVXA::OK == prgCtrl.setEndOfLot());

	if (!ok) {
		debugOut("Error CURI setEndOfLot: ") << prgCtrl.getStatusBuffer() << std::endl;
		prgCtrl.clearStatus();
	}

	return ok;
}
bool CfaTester::lotStart(std::string &lotID, const _TIMEVAL_ &startTime, const _TIMEVAL_ &runTime) 
{
	if (m_heads.size() != 1) return false; // Single head only for the first pass, will fan out later.
	if (NULL == m_curi) return false;
	std::map<unsigned long, CfaTestHead *>::iterator headIter = m_heads.begin();

	if (NULL == headIter->second) return false;	// ouch.
	ProgramControl& prgCtrl = headIter->second->getProgramControl();


	// User API interface here or wait for callback from evxa?

	prgCtrl.clearStatus();

	bool ok = (EVXA::OK == prgCtrl.setLotInformation(EVX_LotProberHandlerID, m_curi->get("Current Equipment").c_str()));

	if (!ok) {
		debugOut("Error CURI setLotInformation (EVX_LotProberHandlerID): ") << prgCtrl.getStatusBuffer() << std::endl;
		prgCtrl.clearStatus();
	}
	if (ok)	ok = (EVXA::OK == prgCtrl.setLotInformation(EVX_LotIfCableType, m_curi->get("Communications Interface").c_str()));

	if (!ok) {
		debugOut("Error CURI setLotInformation (EVX_LotIfCableType): ") << prgCtrl.getStatusBuffer() << std::endl;
		prgCtrl.clearStatus();
	}

	const char *sysLotName = NULL;

	if (m_curi->get("Equipment Sets Lot ID").compare("true") != 0) {
		sysLotName = prgCtrl.getLotInformation(EVX_LotLotID);
		if (sysLotName != NULL)	lotID = sysLotName;
		else lotID = "(None)";
	} else sysLotName = lotID.c_str();

	if (ok)	ok = (EVXA::OK == prgCtrl.setStartOfLot(sysLotName));

	if (!ok) {
		debugOut("Error CURI setStartOfLot: ") << prgCtrl.getStatusBuffer() << std::endl;
		prgCtrl.clearStatus();
	}

	return ok;
}

bool CfaTester::mapEnd(const std::string &mapID, const long mapNumber, const _TIMEVAL_ &endTime, const _TIMEVAL_ &runTime)
{
	if (m_heads.size() != 1) return false; // Single head only for the first pass, will fan out later.
	std::map<unsigned long, CfaTestHead *>::iterator headIter = m_heads.begin();

	if (NULL == headIter->second) return false;	// ouch.
	ProgramControl& prgCtrl = headIter->second->getProgramControl();


	// User API interface here or wait for callback from evxa?

	prgCtrl.clearStatus();

	bool ok = (EVXA::OK == prgCtrl.setEndOfWafer());

	if (!ok) {
		debugOut("Error CURI mapEnd: ") << prgCtrl.getStatusBuffer() << std::endl;
		prgCtrl.clearStatus();
	}
	return ok;
}

bool CfaTester::mapStart(std::string &mapID, long &mapNumber, const _TIMEVAL_ &startTime, const _TIMEVAL_ &runTime)
{
	if (m_heads.size() != 1) return false; // Single head only for the first pass, will fan out later.
	if (NULL == m_curi) return false;
	std::map<unsigned long, CfaTestHead *>::iterator headIter = m_heads.begin();

	if (NULL == headIter->second) return false;	// ouch.
	ProgramControl& prgCtrl = headIter->second->getProgramControl();


	// User API interface here or wait for callback from evxa?

	prgCtrl.clearStatus();

//	bool ok = (EVXA::OK == prgCtrl->setLotInformation(EVX_LotProberHandlerID, m_curi->get("Current Equipment").c_str()));
//	if (!ok) {
//		debugOut("Error CURI setLotInformation (EVX_LotProberHandlerID): ") << prgCtrl.getStatusBuffer() << std::endl;
//		prgCtrl.clearStatus();
//	}

	char buffer[256];
	const char *sysMapName = NULL;

	if (m_curi->get("Equipment Sets Map ID").compare("true") != 0) {
		sysMapName = prgCtrl.getLotInformation(EVX_LotWaferID);
		if (sysMapName != NULL) {
			mapID = sysMapName;
			long val = 0;
			if (1 == sscanf(sysMapName, "%ld", &val)) mapNumber = val;
		} else mapID = "(None)";
	} else {
		sprintf(buffer, "%02ld", mapNumber);
		sysMapName = buffer;
	}

	bool ok = (EVXA::OK == prgCtrl.setStartOfWafer(sysMapName));

	if (!ok) {
		debugOut("Error CURI mapStart: ") << prgCtrl.getStatusBuffer() << std::endl;
		prgCtrl.clearStatus();
	}

	return ok;
}
bool CfaTester::modifySitesReady(const std::vector<long> &siteReadyList, std::vector<bool> &testDut, std::vector<bool> &binDut)
{
	return true;
}
bool CfaTester::onAlarm(bool system_alarm, bool critical_alarm, const std::string alarmReference, const std::string &alarmStr, long alarmID, std::string &alarmReply, const _TIMEVAL_ &alarmTime)
{
	debugOut() << (system_alarm ? "System Alarm: " : "Equipment Alarm: ") << (critical_alarm ? "[Critical] " : "");
	debugOut() << "Reference: [" << alarmReference << "] " << "Alarm: [" << alarmStr << "]:" << alarmID << " ";

	char tBuf[256];
	strftime(tBuf, 256, "%d/%b/%Y %H:%M:%S", localtime(&alarmTime.tv_sec));

	debugOut() << "At: [" << tBuf << "]" << std::endl;

	// Let's put the time and alarm token into the reply. The reply is passed to the equipment onAlarm() function.

	alarmReply = std::string(tBuf) + std::string(" [") + alarmStr + std::string("]");
	return true;
}
bool CfaTester::onRobotCondition(const std::string &condition)
{
	return true;
}
bool CfaTester::subLotEnd(const std::string &subLotID, const _TIMEVAL_ &endTime, const _TIMEVAL_ &runTime)
{
	return true;
}
bool CfaTester::subLotStart(std::string &subLotID, const _TIMEVAL_ &startTime, const _TIMEVAL_ &runTime)
{
	if (m_heads.size() != 1) return false; // Single head only for the first pass, will fan out later.
	if (NULL == m_curi) return false;
	std::map<unsigned long, CfaTestHead *>::iterator headIter = m_heads.begin();

	if (NULL == headIter->second) return false;	// ouch.
	ProgramControl& prgCtrl = headIter->second->getProgramControl();


	// User API interface here or wait for callback from evxa?

	prgCtrl.clearStatus();

//	bool ok = (EVXA::OK == prgCtrl->setLotInformation(EVX_LotProberHandlerID, m_curi->get("Current Equipment").c_str()));
//	if (!ok) {
//		debugOut("Error CURI setLotInformation (EVX_LotProberHandlerID): ") << prgCtrl.getStatusBuffer() << std::endl;
//		prgCtrl.clearStatus();
//	}

	const char *sysSubLotName = NULL;

	if (m_curi->get("Equipment Sets SubLot ID").compare("true") != 0) {
		sysSubLotName = prgCtrl.getLotInformation(EVX_LotSublotID);
		if (sysSubLotName != NULL) subLotID = sysSubLotName;
		else subLotID = "(None)";
	} else {
		sysSubLotName = subLotID.c_str();
	}

	bool ok = (EVXA::OK == prgCtrl.setStartOfWafer(sysSubLotName));

	if (!ok) {
		debugOut("Error CURI sysSubLotName: ") << prgCtrl.getStatusBuffer() << std::endl;
		prgCtrl.clearStatus();
	}

	return ok;
}
bool CfaTester::syncGroupEnd(const std::vector<long> &syncSites, const _TIMEVAL_ &markTime, const _TIMEVAL_ &runTime)
{
	return true;
}
bool CfaTester::syncGroupStart(const std::vector<long> &syncSites, const _TIMEVAL_ &markTime, const _TIMEVAL_ &runTime)
{
	return true;
}


//==================================================================
//==================================================================
//==================================================================


bool CfaTester::processFaProcCommand(SOCK_IPC *socketId)
{
	CfaSocketComms l_faSock(socketId);
	if (!l_faSock.processHeader()) return false;

	bool ok = true;
	// if header is one of the inter commands and does not affect curi, then perform
	// however currently all are curi related, so lets just check for that condtion
	// 

	if (!startCuriInterface()) {
		l_faSock.readHandshake(false);
		return false;
	}


	switch (l_faSock.header().cmd) {
//===========
	case CMD_FAPROC_INVOKE_STRING:
		{
			debugOut("handle_invoke(msg); | ");
			std::string cmd;
			if (ok)	ok = l_faSock.readStr(cmd, true);
			if (ok) debugOut(cmd, true);
			if (ok)	try {
					ok = m_curi->invoke(cmd, false);
				} catch (...) {
					ok = false;
				}
			l_faSock.writeInt((ok ? STS_OK : STS_ERROR), true);
		}
		break;
	case CMD_FAPROC_INVOKE_STRING_SITE:
		{
			debugOut("handle_invoke_string_site(msg);", true);
			std::string cmd;
			long site;
			if (ok)	ok = l_faSock.readStr(cmd);
			if (ok)	ok = l_faSock.readLong(site, true);
			if (ok)	try {
					ok = m_curi->invoke(cmd, site, false);
				} catch (...) {
					ok = false;
				}
			l_faSock.writeInt((ok ? STS_OK : STS_ERROR), true);
		}
		break;
	case CMD_FAPROC_INVOKE_STRING_PARAM:
		{
			debugOut("handle_invoke_string_param(msg); | ");
			std::string cmd;
			std::string param;
			if (ok)	ok = l_faSock.readStr(cmd);
			if (ok)	ok = l_faSock.readStr(param, true);
			if (ok)	try {
					debugOut(cmd) << " [" << param << "]" << std::endl;
					ok = m_curi->invoke(cmd, param, false);
				} catch (...) {
					ok = false;
				}
			l_faSock.writeInt((ok ? STS_OK : STS_ERROR), true);
		}
		break;
	case CMD_FAPROC_INVOKE_STRING_PARAM_SITE:
		{
			debugOut("handle_invoke_string_param_site(msg);", true);
			std::string cmd;
			std::string param;
			long site;
			if (ok)	ok = l_faSock.readStr(cmd);
			if (ok)	ok = l_faSock.readStr(param);
			if (ok)	ok = l_faSock.readLong(site, true);
			if (ok)	try {
					ok = m_curi->invoke(cmd, param, site, false);
				} catch (...) {
					ok = false;
				}
			l_faSock.writeInt((ok ? STS_OK : STS_ERROR), true);
		}
		break;
//===========
	case CMD_FAPROC_SET_LONG:
		{
			debugOut("handle_set_long(msg);", true);
			std::string token;
			long value;
			if (ok)	ok = l_faSock.readStr(token);
			if (ok)	ok = l_faSock.readLong(value, true);
			if (ok)	try {
					ok = m_curi->set(token, value);
				} catch (...) {
					ok = false;
				}
			l_faSock.writeInt((ok ? STS_OK : STS_ERROR), true);
		}
		break;
	case CMD_FAPROC_SET_LONG_SITE:
		{
			debugOut("handle_set_long_site(msg);", true);
			std::string token;
			long value;
			long site;
			if (ok)	ok = l_faSock.readStr(token);
			if (ok)	ok = l_faSock.readLong(value);
			if (ok)	ok = l_faSock.readLong(site, true);
			if (ok)	try {
					ok = m_curi->set(token, value, site);
				} catch (...) {
					ok = false;
				}
			l_faSock.writeInt((ok ? STS_OK : STS_ERROR), true);
		}
		break;
	case CMD_FAPROC_SET_STRING:
		{
			debugOut("handle_set_string(msg);", true);
			std::string token;
			std::string value;
			if (ok)	ok = l_faSock.readStr(token);
			if (ok)	ok = l_faSock.readStr(value, true);
			if (ok)	try {
					ok = m_curi->set(token, value);
				} catch (...) {
					ok = false;
				}
			l_faSock.writeInt((ok ? STS_OK : STS_ERROR), true);
		}
		break;
	case CMD_FAPROC_SET_STRING_SITE:
		{
			debugOut("handle_set_string_site(msg);", true);
			std::string token;
			std::string value;
			long site;
			if (ok)	ok = l_faSock.readStr(token);
			if (ok)	ok = l_faSock.readStr(value);
			if (ok)	ok = l_faSock.readLong(site, true);
			if (ok)	try {
					ok = m_curi->set(token, value, site);
				} catch (...) {
					ok = false;
				}
			l_faSock.writeInt((ok ? STS_OK : STS_ERROR), true);
		}
		break;
//===========
	case CMD_FAPROC_GET_STRING:
		{
			debugOut("handle_get_string(msg); | ");
			std::string token;
			std::string value("");
			if (ok)	ok = l_faSock.readStr(token, true);
			if (ok)	try {
					value = m_curi->get(token);
					debugOut(token) << " [" << value << "]" << std::endl;
				} catch (...) {
					ok = false;
				}
			l_faSock.writeStr(value, true);
		}
		break;
	case CMD_FAPROC_GET_STRING_SITE:
		{
			debugOut("handle_get_string_site(msg);", true);
			std::string token;
			std::string value("");
			long site;
			if (ok)	ok = l_faSock.readStr(token);
			if (ok)	ok = l_faSock.readLong(site, true);
			if (ok)	try {
					value = m_curi->get(token, site);
				} catch (...) {
					ok = false;
				}
			l_faSock.writeStr(value, true);
		}
		break;
	case CMD_FAPROC_GET_LONG:
		{
			debugOut("handle_get_long(msg);", true);
			std::string token;
			std::string value("");
			if (ok)	ok = l_faSock.readStr(token, true);
			if (ok)	try {
					value = m_curi->get(token);
				} catch (...) {
					ok = false;
				}
			long l_value = 0; // Really need a bad number for here....
			if (1 != sscanf(value.c_str(), "%ld", &l_value)) l_value = 0;
			l_faSock.writeLong(l_value, true);
		}
		break;
	case CMD_FAPROC_GET_LONG_SITE:
		{
			debugOut("handle_get_long_site(msg);", true);
			std::string token;
			long site;
			std::string value("");
			if (ok)	ok = l_faSock.readStr(token);
			if (ok)	ok = l_faSock.readLong(site, true);
			if (ok)	try {
					value = m_curi->get(token, site);
				} catch (...) {
					ok = false;
				}
			long l_value = 0; // Really need a bad number for here....
			if (1 != sscanf(value.c_str(), "%ld", &l_value)) l_value = 0;
			l_faSock.writeLong(l_value, true);
		}
		break;
//===========
	case CMD_FAPROC_GET_EQUIP_LIST:
		debugOut("handle_get_equip_list(msg);", true);
		{
			l_faSock.readHandshake(true);
			const strArray& equipmentList = m_curi->getSarray("EquipmentList");
			ok = l_faSock.writeInt((int) equipmentList.size());
			if (ok) {
				size_t nEquip = equipmentList.size();
				if (nEquip) {
					nEquip -= 1; // Trick to get to easy close write.
					std::string l_equip;
					for (size_t idx = 0; idx < nEquip; idx++) {
						if (getVecElement(equipmentList, idx, l_equip))	l_faSock.writeStr(l_equip);
					}
					if (getVecElement(equipmentList, nEquip, l_equip)) l_faSock.writeStr(l_equip, true); // close write on last entry
				}
				else l_faSock.closeWrite();
			}
		}
		break;
	default :
		debugOut("FAPROC_rpc_handler():  Unknown Command, checking for FAPROC Commands", true);
	}

	return true;
}

