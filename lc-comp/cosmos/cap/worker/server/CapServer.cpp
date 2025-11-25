/*************************************************************************\    
* (c) Copyright 2002-2011 LTX-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of LTX-Credence.  All use, disclosure, and/or   *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of LTX-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
#include "CapServer.h" // Assure can build standalone.
#include "CapWorker.h"
#include "CapServant.h"
#include "cosmlib/exception/Abort.h"
#include "cosmlib/process/ProcessInfo.h"
#include "cosmlib/file/FileUtil.h"
#include <vector>
#include <string>
#include "boost/filesystem.hpp"
#include "cosmlib/string_util/EnvAccess.h"
#include "cap/worker/capconnect/RootNavigator.h"

#include <signal.h>
#include <netinet/in.h>
#include <sys/stat.h>
#include <unistd.h>
#include <fcntl.h>


#define getErrNum() errno
#define ErrAddrInUse EADDRINUSE

using namespace LTXC;
using Cosmos::CapServer;

namespace {
	//--------------------------------------------------------------

	typedef std::set<Cosmos::CapServant*> DeleteSet;
    class ServantSet {
        struct ServantInfo {
            Cosmos::CapServant *_servant;
            struct sockaddr_in _sockAddr;	// Address format for AF_INET sockets.
            bool _isActive;
            ServantInfo(Cosmos::CapServant *serv, const struct sockaddr_in *addr, unsigned int alen, bool act):
                _servant(serv), _isActive(act) {
                if (alen > sizeof(_sockAddr)) alen = sizeof(_sockAddr);
                memcpy(&_sockAddr, addr, alen);
            }
        };
        std::vector<ServantInfo> _list;

    public:
        ServantSet() {
        }

        ~ServantSet() { // Going away, delete all servants we still contain.
            for(int i(0); i < _list.size(); ++i) 
                delete _list[i]._servant;
        }

        int size() const {
            return _list.size();
        }

        void doShutdown() const { // Called outside of lock, set size not affected.
            for(int i(0); i < _list.size(); ++i) 
                if (_list[i]._isActive)
                    _list[i]._servant->shutdown(); // Trigger shutdown.
        }

        void insert(Cosmos::CapServant *serv, const struct sockaddr_in *addr, unsigned int alen, bool act) {
            _list.push_back(ServantInfo(serv, addr, alen, act));
        }

        void markInactive(Cosmos::CapServant *serv) {
            for(int i(0); i < _list.size(); ++i)
                if (_list[i]._servant == serv) 
                    _list[i]._isActive = false;
        }

        void clean(DeleteSet &dset) {
            int firstEmpty(-1);
            for(DeleteSet::iterator itr(dset.begin()), etr(dset.end()); itr != etr; ) {
                DeleteSet::iterator dtr(itr);
                for(int i(0); i < _list.size(); ++i)
                    if (_list[i]._servant == *itr) {
                        _list[i]._servant = 0; // Clear delete item from our list.
                        if (firstEmpty < i) firstEmpty = i;
                        dtr = etr; // Item found, leave in delete list.
                        break;
                    }

                ++itr; // Inc to next before possible erase.
                if (dtr != etr) dset.erase(dtr); // Server already deleted, remove from delete list.
            }
            if (firstEmpty >= 0) { // Do compaction of empty cells.
                int num(_list.size()-1);
                for(int i(firstEmpty), j(firstEmpty+1); j < _list.size(); ++j)
                    if (_list[j]._servant != 0) {
                        _list[i] = _list[j];
                        ++i;
                    }
                    else num--;
            
                while(_list.size() > num) 
                    _list.pop_back(); // Eliminate empty entries without compaction.
            }
        }

        void display(std::ostream &ostr) {
            for(int i(0); i < _list.size(); ++i)
                if (_list[i]._isActive && (_list[i]._servant != 0))
                    _list[i]._servant->debugDisplay(ostr);
        }

    private: // Disallow copies of any kind.
        ServantSet(const ServantSet&);
        ServantSet &operator=(const ServantSet&);
    };

    //-------------------------------------
    class ServerRoot {
        ServerRoot(): 
            _servantSet(0), _toBeDeleted(0), _listenSock(-1), _listenPort(-1),
            _serverMode(CapServer::UtilSrv), _baseCapPort(6620),
            _theServer(0) { }
        ~ServerRoot() {}
    public:
        static ServerRoot &get() {
            static ServerRoot *self(new ServerRoot); // Compiler assures 1time thread safe startup.
            return *self;
        }

        Cosmos::Mutex _mutex; // Conditional to support waitForAbort.
        Cosmos::Mutex::WakeupCondition _inAbort; // Conditional to support waitForAbort.

        // Set of active servants.  This list remains for life of process.
        ServantSet *_servantSet;

        // Set of to-be-deleted (non-active) servants.  
        DeleteSet *_toBeDeleted; // Cleanup of list will delete list.

        int _listenSock;  // Static init to invalid.
        int _listenPort;
        int _serverMode;
        int _baseCapPort;
        CapServer* _theServer;

        std::string _advertizePortFile; // If non-empty, file name where our port is advertized.
    };
	//--------------------------------------------------------------------
	//--------------------------------------------------------------------
	// Misc help functions.
	struct sockaddr *convertIt(void *val) {
		return ((struct sockaddr*)val);
	}
	void cleanDeleted(DeleteSet *dset) {
		if (!dset) return;
		for(DeleteSet::iterator itr(dset->begin()), etr(dset->end()); itr != etr; ++itr)
			delete *itr;
		delete dset;
	}
	//--------------------------------------------------------------------
}

//-------------------------------------------------------------------------
//-------------------------------------------------------------------------
void CapServer::Initialize()	// Called at dllMain call time.
{
	// Setup termination handler for ctrl-C type actions.
	//   if ignored (as in a non-job-control shell), put back to ignore mode.
	//if ((signal(SIGINT,  terminationHandler)) == SIG_IGN)  signal(SIGINT, SIG_IGN);
	//if ((signal(SIGHUP,  terminationHandler)) == SIG_IGN)  signal(SIGHUP, SIG_IGN);
	//if ((signal(SIGTERM, terminationHandler)) == SIG_IGN) signal(SIGTERM, SIG_IGN);

    ServerRoot &root(ServerRoot::get());
	if (Cosmos::AutoLog::isEnabled(Cosmos::AutoLog::OSystem)) {
		Cosmos::AutoLog log; // AutoLog must be temp object since it CS-Locks/Unlocks.
		log<<"CapServer:"<<Cosmos::ProcessInfo::getProcessName()
		   <<"["<<Cosmos::ProcessInfo::getProcessId()<<"]: Initialized";
		if (root._serverMode != 0)
			log<<", Mode="<<std::hex<<root._serverMode<<std::dec;
		log<<std::endl;
	}
}

void CapServer::ShutDown()
{
	CapWorker::TerminateServices(); // Assure services are marked for Termination.
    ServerRoot &root(ServerRoot::get());

	CapServer *srvr(0);
	int lsock(-1);
    std::string portFile;
	{
		Cosmos::Mutex::Lock lockit(root._mutex);
		srvr  = root._theServer;
        portFile = root._advertizePortFile;
		lsock = __sync_fetch_and_or(&root._listenSock, -1);
		root._theServer  = 0;
        root._advertizePortFile.clear();
		root._inAbort.broadcast(); // Signal any waiter's that we are in shutdown.
	}
	if (!srvr) return;
    
    CapConnect::RootNavigator::GoodBye();
    if (!portFile.empty()) FileUtil::deleteFile(portFile);
	srvr->shutdown(); // Assure thread is disposed before our data goes away.
	delete srvr;
	if (lsock >= 0)
		close(lsock);

	ServantSet *sset(0);
	DeleteSet *dset(0);
	{ // Server is now shutdown.  Now get client (servant) list and do shutdown.
		Cosmos::Mutex::Lock lockit(root._mutex);
		sset = root._servantSet;
		root._servantSet  = 0;
	}
	if (sset) {  // Using local servant set trigger shutdown out-side of lock.
        sset->doShutdown(); // They should all be in toBeDeleted list by the dispose method.

		ThreadTagger(ThreadTagger::getProcessTagFile())
			<<1<<"CapRoot: All active servants terminated: "<<sset->size()<<std::endl;
	}
	{ // Shutdown complete, do final cleanup.
		Cosmos::Mutex::Lock lockit(root._mutex);
		dset = root._toBeDeleted;
		root._toBeDeleted = 0;
	}
    sset->clean(*dset); 
    int dsrv(dset->size()); // Shutdown servants.  Should == sset->size before shutdown.
    cleanDeleted(dset); // Clean delete set.
    ThreadTagger(ThreadTagger::getProcessTagFile())
        <<1<<"CapRoot: Final servant cleanup, disposed:"<<dsrv<<" force-deleted:"<<sset->size()<<std::endl;
    delete sset; // Force-delete servant still hanging around.
}

//-------------------------------------------------------------------------
void CapServer::Startup(int code)		// Call from key capActive processes.
{
    ServerRoot &root(ServerRoot::get());
	if ((root._listenSock >= 0) ||  // If already started do not retry.
        Cosmos::CapArea::inShutdown()) return;

	try {
		Cosmos::Mutex::Lock lockit(root._mutex);
		if (!root._theServer) {
			root._servantSet  = new ServantSet;  // Allocate servant sets before starting server.
			root._toBeDeleted = new DeleteSet;
			root._theServer = new CapServer(code); // Static initialization at dll load time.
            std::string portFile;
            if (code & UserMsk) { // If we are a user-level process, advertize our cap-port address.
                portFile = FileUtil::getSessionRootPath();
                if (!portFile.empty()) {
                    portFile += "/ports/";
                    portFile += ProcessInfo::getProcessName();
                    portFile += "_cap";
                }
            }
            root._advertizePortFile = portFile;
			lockit.unlock(); // Our listen port is legal now, inform the Navigator.
			CapConnect::RootNavigator::AddServer(getListenPort());
            if (!portFile.empty()) { // Update advertize portFile if needed.
                namespace fs = boost::filesystem;
                boost::system::error_code ec;
                fs::path path(portFile);
                if (!fs::exists(path.parent_path())) {
                    mode_t old_mask(umask(0));
                    mkdir(path.parent_path().c_str(), 0777);
                    umask (old_mask);
                }
                FileUtil::deleteFile(portFile); // Delete existing file, anyone can delete file in sessionRootPath.
                std::ofstream ostr(portFile); // Create new file with our ownership rigths.
                ostr<<CapConnect::RootNavigator::getSessionAddress()<<std::endl;
                chmod(portFile.c_str(), 0666);
            }
		}
	}
	catch (BaseException &e) {
		std::cout<<"CapServer initialization error:"<<std::endl<<e.what()<<std::endl;

		if (Cosmos::AutoLog::isEnabled(Cosmos::AutoLog::OSystem)) {
			Cosmos::AutoLog log; // AutoLog must be temp object since it CS-Locks/Unlocks.
			log<<"CapServer:"<<Cosmos::ProcessInfo::getProcessName()
			   <<"["<<Cosmos::ProcessInfo::getProcessId()<<"]: StartupErr:"<<e.what()
			   <<std::endl;
		}
	}
	catch (...) {
		std::cout<<"CapServer initialization unknown error."<<std::endl;
	}
	BaseException::clearException();
}

namespace {
    using namespace LTXC::Cosmos;
    struct SockAndPort {
        int sock;
        int port;
        int sin_port;
    };
    // create a socket for the next available port beginning with the port number startingPort and ending at numTries
    SockAndPort createSocket(int startingPort, int maxAttempts) {
        int err = 0;

        for (int i = 0; i <= maxAttempts; ++i) {
            int sockfd = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
            if (sockfd < 0) {
                err = errno;
                break;
            }
            fcntl(sockfd, F_SETFD, FD_CLOEXEC);

            int reuse = 1;
            setsockopt(sockfd, SOL_SOCKET, SO_REUSEADDR, &reuse, sizeof(reuse));
            struct linger NOLINGER = { 0,0 };
            setsockopt(sockfd, SOL_SOCKET, SO_LINGER, &NOLINGER, sizeof(NOLINGER));
                   
            struct sockaddr_in serv_addr;
            memset(&serv_addr, 0, sizeof(serv_addr));

            serv_addr.sin_family = AF_INET;
            serv_addr.sin_addr.s_addr = htonl(INADDR_ANY);
            serv_addr.sin_port = htons(startingPort + i);

            if (bind(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) == 0 &&
                listen(sockfd, 8) == 0)
            {
                return SockAndPort{.sock = sockfd, .port = startingPort + i, .sin_port = serv_addr.sin_port};
            }
            err = errno;

            TEMP_FAILURE_RETRY(close(sockfd));
        }

        std::stringstream detail;
        detail << "Creating listen socket, " << strerror(err);
        if (!ProcessInfo::getProcessName().empty())
            detail << ", process = " << ProcessInfo::getProcessName();
        else 
            detail << " *** Process name not established. ***";
        COSMOS_THROW(RuntimeError, "CapServer() startup error", detail.str());
    }
}

CapServer::CapServer(int code):
    BasicThread("CapServer")
{
    ServerRoot &root(ServerRoot::get());
    // First register our local area.
    CapArea::registerRootArea(CapServant::createRootWorker());
    root._serverMode = code;

    errno = 0;
    signal(SIGPIPE, SIG_IGN);   // Ignore signals, we handle then via Err'd exceptions.

    int cport(EnvAccess::getInt("COSMOS_CAPPORT")); 
    if (cport > 0) // BaseCapPort, something above 5000. 6620 is the historic ASAP:HAT listen port.
        root._baseCapPort = cport;

    auto socketData = createSocket(root._baseCapPort, 500);
    root._listenSock = socketData.sock;
    root._listenPort = socketData.sin_port;
    CapConnect::RootNavigator::AddServer(socketData.port);

    if (Cosmos::AutoLog::isEnabled(Cosmos::AutoLog::OSystem)) {
        Cosmos::AutoLog log; // AutoLog must be temp object since it CS-Locks/Unlocks.
        log<<"CapServer:"<<Cosmos::ProcessInfo::getProcessName()
           <<"["<<Cosmos::ProcessInfo::getProcessId()<<"]: ListeningPort="<<socketData.port
           <<std::endl;
    }

    startup(); // Initialization complete, start the listen/accept thread.
}

CapServer::~CapServer()
{
	shutdown(); // Assure thread is disposed before our data goes away.
}

void CapServer::Exec()
{
    ServerRoot &root(ServerRoot::get());
	{
		ThreadTagger tagger(ThreadTagger::getProcessTagFile());
		if (tagger) {
			tagger<<"CapServer accept loop, listenPort="<<getListenPort()
				  <<", ServerMode=0x"<<std::hex<<(int)getServerMode()<<std::dec
				  <<", SessionId="<<Cosmos::FileUtil::getSessionId();
			if (!Cosmos::FileUtil::getSessionName().empty())
				tagger <<", SessionName="<<Cosmos::FileUtil::getSessionName();
			tagger<< ",CapWorker::inShutdown()=" << CapWorker::inShutdown();
			tagger<< ",COSMOS_CAPSESSLEADER=" << Cosmos::EnvAccess::getInt("COSMOS_CAPSESSLEADER");
			tagger<< ",_listenSock=" << root._listenSock;
			tagger<<std::endl;
		}
	}

    fd_set rdFds;
    FD_ZERO(&rdFds);
    struct timeval waitTOut;
    waitTOut.tv_sec  = 0;	// Do a poll checking for data availablity.
    waitTOut.tv_usec = 20000; // Use a 20ms wake up.

	while (!CapWorker::inShutdown()) {

		struct sockaddr_in sAddr;	// Address format for AF_INET sockets.
		unsigned int aLen = sizeof(sAddr);
		if (root._listenSock < 0)
			return; // Shutdown detected.
		tagThreadState(WaitState); // Wait for connection.

        while (true) { // Do a select loop to wait for a connection.
            COSMOS_ABORT_CHECK("CapServer","Socket accept loop");
            if (root._listenSock < 0) return; // Shutdown detected.

            break; // Skip polling and do accept. Cancelation still is usable

            waitTOut.tv_usec = 20000; // Continue 20ms wake-up poll for data availablity.
            FD_SET(root._listenSock, &rdFds);
            int stat(select(root._listenSock+1, &rdFds, 0,0, &waitTOut));
            if (stat > 0) break; 	// Connection in process.
            else if ((stat < 0) && (errno != EINTR))
                COSMOS_THROW(CommError, "CapServer::ListenWait() select error",
                             Cosmos::ErrorData::getSysErrNumString(errno));
        }
		int sock = accept(root._listenSock, convertIt(&sAddr), &aLen);
		if (root._listenSock < 0) {
            if (sock >= 0) close(sock);
			return; // Shutdown detected.
        }
        fcntl(sock, F_SETFD, FD_CLOEXEC);

		DeleteSet  *dset(0);
		std::string servantName("CapServant");
		servantName += ".";
		servantName += ProcessInfo::getProcessName();
		servantName += ".";
		servantName += ProcessInfo::getUserName();
		if (sock >= 0) {
			BasicThread::CancelationBlocker blocker; // Assure object creates cleanly.
			tagThreadState(RunState); // Have connection to route / cleanup.

			// create servant out-side of table lock.
            CapServant *serv(new CapServant(sock, servantName));

            Mutex::Lock lock(root._mutex);
            // Stick in table now that it is created with socket info for help with debug.
            root._servantSet->insert(serv, &sAddr, aLen,
                                     !root._toBeDeleted->count(serv)); // If disposed during startup, mark inactive.

            if (!CapWorker::inShutdown() && !root._toBeDeleted->empty()) {
                dset = root._toBeDeleted; // While active, Grab the todelete list for removal.
                root._toBeDeleted = new DeleteSet;
            }
		}
		else {
			if (errno != EINTR)
			COSMOS_THROW(RuntimeError, "CapServer() startup error", 
						 ("Accepting socket, "+Cosmos::ErrorData::getSysErrNumString(getErrNum())));
		}

        if (dset != 0) {
            {
                Cosmos::Mutex::Lock lock(root._mutex); // Lock table for updates.
                root._servantSet->clean(*dset);
            }
            cleanDeleted(dset);
        }
	}
}

//-------------------------------------------------------------------------
//-------------------------------------------------------------------------
// The exposed interface methods.
//-------------------------------------------------------------------------
bool CapServer::isAlive()
{
    ServerRoot &root(ServerRoot::get());
    return !CapWorker::inShutdown() && (root._listenSock >= 0) && (root._listenPort != 0);
}

CapServer::ServerMode CapServer::getServerMode()
{
    ServerRoot &root(ServerRoot::get());
	return (CapServer::ServerMode) root._serverMode;
}

int CapServer::getBasePort()
{
    ServerRoot &root(ServerRoot::get());
	return root._baseCapPort;
}

int CapServer::getListenPort()
{
    ServerRoot &root(ServerRoot::get());
    if (isAlive()) return ntohs(root._listenPort);
	return -1;
}

void CapServer::dispose(Cosmos::CapServant *serv) 
{
	if (!serv) return;
    ServerRoot &root(ServerRoot::get());
	Cosmos::Mutex::Lock lockit(root._mutex);
    if (root._servantSet)
        root._servantSet->markInactive(serv);
    if (root._toBeDeleted)
        root._toBeDeleted->insert(serv); // Defer to parent thread if it is still active.
}

// The following waits on the thread object and returns only if the thread exits or we get an abort
// Useful for service processes that expose a CAP interface but do nothing else
void CapServer::waitForAbort() 
{
    ServerRoot &root(ServerRoot::get());
	Cosmos::MicroSecDelay pollTime;
	while (isAlive()) {
		pollTime = 100000; // Only poll every 100ms at a time
		Cosmos::Mutex::Lock lockit(root._mutex);
		root._inAbort.wait(root._mutex, pollTime); // Wait for server shutdown event.
	}
}

void CapServer::displayConfig(std::ostream &ostr)
{
    ostr<<"CapServer:"<<Cosmos::ProcessInfo::getProcessName()
        <<"["<<Cosmos::ProcessInfo::getProcessId()
        <<"], Addr="<<CapConnect::RootNavigator::getSessionAddress();

    ServerRoot &root(ServerRoot::get());
    Cosmos::Mutex::Lock lockit(root._mutex);
    if (root._serverMode != 0)
			ostr<<", Mode="<<std::hex<<root._serverMode<<std::dec;
    if (!root._servantSet) ostr<<std::endl;
    else {
        ostr<<", NumServants="<<root._servantSet->size()<<std::endl;
        root._servantSet->display(ostr);
    }
}

//-------------------------------------------------------------------------
