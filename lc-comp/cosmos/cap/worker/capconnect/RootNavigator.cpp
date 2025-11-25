/*************************************************************************\    
* (c) Copyright 2011-2011 LTX-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of LTX-Credence.  All use, disclosure, and/or   *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of LTX-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
#include "RootNavigator.h" // Assure can compile standalone.
#include "cosmlib/exception/BaseAbort.h"
#include "cosmlib/file/FileUtil.h"
#include <vector>
#include <string>
#include "cosmlib/numeric/EngValue.h"
#include "cosmlib/process/ProcessInfo.h"
#include "cosmlib/string_util/EnvAccess.h"
#include "cosmlib/thread_support/ThreadTagger.h"
#include "cap/worker/driver/CapFactoryCapability.h"
#include "cap/worker/driver/CapDriverCapability.h"
#include "cap/worker/server/CapServer.h"
#include "cap/worker/server/RouteTree.h"
#include "cap/area/CapSocket.h"

#include <arpa/inet.h>
#include <ifaddrs.h>
#include <unistd.h>

using namespace LTXC;
using Cosmos::CapConnect::RootNavigator;

//-------------------------------------------------------------------------------------------
namespace {
    class TagTimeit {
        Cosmos::CpuTickTime _stag;
        Cosmos::ThreadTagger _tagit;
        std::stringstream    _sstr;

    public:
        TagTimeit() { }
        ~TagTimeit() {
            if (_tagit) {
                Cosmos::CpuTickTime etag; 
                _tagit.addTag()<<_sstr.str()<<"Complete";
                if (std::uncaught_exceptions())
                    _tagit<<" **InException**";
                _tagit<<", Time="<<Cosmos::SecondsValue(etag.time(_stag))
                      <<std::endl;
            }
        }
        operator bool() const { return _tagit; }
        std::ostream &ostr() { return _sstr; }
        Cosmos::ThreadTagger &addTag() { return _tagit.addTag(); }
    };
	//-----------------------------
	//-- Info of known CapServers.
	typedef std::set<Cosmos::KeyToken::Index> AreaNames;
	class ServerInfo {
		const std::string _listenAStr;
		const std::string _remoteAStr;
		Cosmos::CapArea::Pointer _cap;
		mutable Cosmos::Mutex _capMu;
		unsigned int _bldCount; // BuildCount of server info, last time retrieved.
		unsigned int _userId;
		unsigned int _processId;
		unsigned int _parentId;
		int _serverMode;
		int _sessionId;
		int _baseCapPort;
		int _sessLdrPort;
		std::string _sessionName;
		const Cosmos::KeyToken *_serverName;
		std::string _installDir;
		AreaNames _areaNames;

	public:
		ServerInfo(int port, const std::string &astr, Cosmos::CapArea::Pointer const& cap = nullptr);
		~ServerInfo();

		const std::string &getListenAStr() const { return _listenAStr; }
		const std::string &getRemoteAStr() const { return _remoteAStr; }

		bool hasValidCap() const { return _cap.valid(); }

		unsigned int      getUserId() const { return _userId; }
		unsigned int   getProcessId() const { return _processId; }
		unsigned int    getParentId() const { return _parentId; }
		unsigned int   getSessionId() const { return _sessionId; }
		int  getServerMode() const { return _serverMode; }
		int getSessLdrPort() const { return _sessLdrPort; }
		int getBaseCapPort() const { return _baseCapPort; }
		const Cosmos::KeyToken &getServerName() const { return *_serverName; }
		const std::string      &getInstallDir() const { return _installDir; }
		const std::string     &getSessionName() const { return _sessionName; }
		const AreaNames         &getAreaNames() const { return _areaNames; }

		bool sameHost(const std::string&) const;
		bool compatibleInstallDir(const std::string&) const;
		bool optMatchSessionId(unsigned int) const;
		bool optMatchSessionName(const std::string&) const;
        bool hasHigherServerPriority(const ServerInfo*) const;

		Cosmos::CapArea::Pointer newCap() const;

		bool exists(bool mustExist);

		// Cap methods need to be used from a locked state to assure single thread access from this process.
		//  Multiple sessions could be accessing our navigator at the same time.
		void capSetSessionLeader(int port);
		bool capServerNames(const Cosmos::ConstArrayOfString&, Cosmos::ArrayOfString&);
		bool capReSync();
 		bool capPing();
		void capGoodbye(const std::string&);

		ServerInfo *addToAreaServers();

	private: // Disallow copies of any kind.
		ServerInfo (const ServerInfo&);
		ServerInfo &operator=(const ServerInfo&);
	};
	typedef std::vector<ServerInfo*> ServerList;
	typedef std::map<std::string, ServerInfo*> ServerTable;
	typedef std::map<Cosmos::KeyToken::Index, ServerList> AreaServers;

	class ServerHelper {
        ServerList _dlist;
    public:
        ServerHelper() {}
        ~ServerHelper() {
            for(int x(0); x<_dlist.size(); ++x)
                if (_dlist[x] != 0)
                    delete _dlist[x];
        }
        int size() const { return _dlist.size(); }
        ServerInfo *get (int i) const { return _dlist[i]; }
        ServerInfo *give(int i) { 
            ServerInfo *srv(_dlist[i]); 
            _dlist[i] = 0;
            return srv;
        }
        void push_back(ServerInfo *s) {
            _dlist.push_back(s);
        }
    private:
        ServerHelper(const ServerHelper&);
        ServerHelper &operator=(const ServerHelper&);
    };

    //--------------------------------------------------------------------
    // RootNavigator is in CapServer library, the same as the CapServant/Worker/RouteTree.
    //  Due to this the shutdown time of the navigator versus the server/routeTree/servant 
    //  is ill defined in linux and can change with compiler / linker version:type.
    //  Due to this we cannot have any static global data. It all must be manually managed.
    struct PrivateData { 

        const std::string           _navCapPath;
        Cosmos::CapImpl::DriverDesc _navDescription;
				
        Cosmos::CapImpl::CallbackToken tResync;
        Cosmos::CapImpl::CallbackToken tBldCnt;
        Cosmos::CapImpl::CallbackToken tUserId;
        Cosmos::CapImpl::CallbackToken tSessId;
        Cosmos::CapImpl::CallbackToken tSessNm;
        Cosmos::CapImpl::CallbackToken tBPortId;
        Cosmos::CapImpl::CallbackToken tInstDir;
        
        Cosmos::CapImpl::CallbackToken tSessRA;
        Cosmos::CapImpl::CallbackToken tFndSrvA;
        Cosmos::CapImpl::CallbackToken tRemArea;

        Cosmos::CapImpl::CallbackToken tSrvUid;
        Cosmos::CapImpl::CallbackToken tSrvPid;
        Cosmos::CapImpl::CallbackToken tSrvPPid;
        Cosmos::CapImpl::CallbackToken tSrvSid;
        Cosmos::CapImpl::CallbackToken tSrvSNm;
        Cosmos::CapImpl::CallbackToken tSrvMode;
        Cosmos::CapImpl::CallbackToken tSrvName;
        Cosmos::CapImpl::CallbackToken tSrvIDir;
        Cosmos::CapImpl::CallbackToken tSrvSLdr;
        Cosmos::CapImpl::CallbackToken tSrvBPrt;
        Cosmos::CapImpl::CallbackToken tSrvAddr;
        Cosmos::CapImpl::CallbackToken tSrvArea;
        
        Cosmos::CapImpl::CallbackToken tGoodBye;
        Cosmos::CapImpl::CallbackToken tKnwnSrvs;
        Cosmos::CapImpl::CallbackToken tKnwnArea;
        Cosmos::CapImpl::CallbackToken tTstrNm;
        
        Cosmos::CapImpl::CallbackToken tDisplay;
        
        //-----------------------------
        // Context switch thread access token, needed when accessing the Server cap 
        //  because the navigator can be triggered from any thread to re-sync.
        Cosmos::Token tAltThreadAccess;

        Cosmos::Mutex _mutex;
        unsigned int _updCount;
        unsigned int _bldCount;
        unsigned int _resyncCnt;
        ServerTable _knownServers;

        AreaServers _areaServers;
        std::set<Cosmos::KeyToken::Index> _processToken;

        const Cosmos::KeyToken &bootSrvKey;
        const Cosmos::KeyToken &sessLdKey;
        RootNavigator *_rootNav;
        ServerInfo *_selfInfo;
        ServerInfo *_leaderInfo;
        const std::string _nullStr;

        char _hostName[1024];
        int  _capSessLeader;

        //-----------------------------------------------
        // The several variations of our network address.
        const int _inetAType;
        std::string _localInetAddr;
        std::string _remoteInetAddr; // n.n.n.n
        std::set<std::string> _ourINetAddrs; // Other variations of our node address.

        int _matchSelf(const std::string &srvAddr) { // Returns connectPort# if netAddr is us.
            size_t i(srvAddr.find('#'));
            if ((i == std::string::npos) || (i == 0) || (i+1 >= srvAddr.size()))
                return -1;			// Invalid address.

            int port = atoi(srvAddr.substr(i+1,srvAddr.size()-(i+1)).c_str());
            std::string haddr(srvAddr.substr(0,i));
            return _ourINetAddrs.count(haddr) ? port : -1;
        }

        int _getPort(const std::string &srvAddr) { // Returns connectPort# if netAddr is us.
            size_t i(srvAddr.find('#'));
            if ((i == std::string::npos) || (i == 0) || (i+1 >= srvAddr.size()))
                return -1;			// Invalid address.
            return atoi(srvAddr.substr(i+1,srvAddr.size()-(i+1)).c_str());
        }

        // initializer:
        PrivateData():
            //Navigator path/CallBack tokens;
            _navCapPath("RootNavigator"),
            _navDescription("\
RootNavigator:  Provides navigation assistance for CAP.rootArea to location proper CapServer"),
            //CallBack tokens;
            tResync ("Resync",    "Update known connections and served areas"),
            tBldCnt ("BldCount",  "Returns buildCount of the current server info."),
            tUserId ("UserId",    "Set UserId of this context."),
            tSessId ("SessionId", "Set SessionId of this context."),
            tSessNm ("SessionName", "Set SessionName of this context."),
            tBPortId("BasePortId","Set BaseCapPort # of this context."),
            tInstDir("InstallDir","Set InstallDir of this context."),
        
            tSessRA ("RootArea",   "Set selected root area to find."),
            tFndSrvA("FindServer", "Find server address for selected UserId,[SessionPortId,]RootArea"),
            tRemArea("RemainArea", "Query for the remaining Server area."),

            tSrvUid ("Server.UserId",    "Get server UserId"),
            tSrvPid ("Server.ProcessId", "Get server ProcessId"),
            tSrvPPid("Server.ParentId",  "Get server ParentProcessId"),
            tSrvSid ("Server.SessionId", "Get SessionId this server belongs to."),
            tSrvSNm ("Server.SessionName", "Get SessionName this server belongs to."),
            tSrvMode("Server.Mode",      "Get server Mode"),
            tSrvName("Server.Name",      "Get server (process executable) name"),
            tSrvIDir("Server.InstallDir","Get SW installation directory"),
            tSrvSLdr("Server.SessionLeader", "Get CapPort for the session leader."),
            tSrvBPrt("Server.BaseCapPort","Get base CapPort"),
            tSrvAddr("Server.Address",    "Returns the server remote address string."),
            tSrvArea("Server.Areas",      "Returns list on areas served by this server."),
        
            tGoodBye ("GoodBye", "Set address of server going away. '<host>#<port>'"),
            tKnwnSrvs("Servers", "Set/get list on known servers, ['<host>#<port>'...]"),
            tKnwnArea("Areas",   "Returns list of known areas (all servers)."),
            tTstrNm  ("TesterName", "Get TesterName this process belongs to."),
        
            tDisplay ("Display", "Display known info, triggers a forced resync."),
        
            tAltThreadAccess("CapArea.AllowAlternateThreadAccess"),

            _updCount(2),
            _bldCount(1),
            _resyncCnt(0),

            bootSrvKey(Cosmos::KeyToken::get("BootServer",false)),
            sessLdKey(Cosmos::KeyToken::get("SessionLeader",false)),
            _rootNav(0),
            _selfInfo(0),
            _leaderInfo(0),
            _capSessLeader(-1),
            _inetAType(AF_INET),
            _localInetAddr("127.0.0.1")
        {
            _processToken.insert(bootSrvKey);
            _processToken.insert(sessLdKey);

            // Init linux info.
            gethostname(_hostName, sizeof(_hostName));

            bool printIt(0);
            struct ifaddrs *alist(0); 	// Find all of our host interface addresses.
            if (!getifaddrs(&alist)) {
                for(struct ifaddrs *nptr(alist); nptr; nptr=nptr->ifa_next) 
                    if (nptr->ifa_addr != 0) { // only look at data if valid.
                        char pbuf[256];
                        memset(pbuf,0,sizeof(pbuf));
                        int fam=nptr->ifa_addr->sa_family;
                        if (fam == AF_INET) 
                            inet_ntop(fam, &((struct sockaddr_in*)nptr->ifa_addr)->sin_addr, pbuf, sizeof(pbuf));
                        else if (fam == AF_INET6) 
                            inet_ntop(fam, &((struct sockaddr_in6*)nptr->ifa_addr)->sin6_addr, pbuf, sizeof(pbuf));
                        if (pbuf[0] != 0) {
                            _ourINetAddrs.insert(pbuf);
                            if (_remoteInetAddr.empty() && (_inetAType == fam) && (_localInetAddr != pbuf) && strncmp("10.10.10.", pbuf, 9)/* SPR186919 */)
                                _remoteInetAddr = pbuf; // Capture non-local and non-private address.
                        }
                        if (printIt&2) {
                            std::cout<<" HostAddr: "<<((nptr->ifa_name)?nptr->ifa_name:"XXX")
                                     <<" "<<std::hex<<nptr->ifa_flags<<std::dec
                                     <<" "<<fam
                                     <<"="<<(fam==AF_INET?"AF_INET":fam==AF_INET6?"AF_INET6":"XXXX");
                            if (pbuf[0] != 0) std::cout<<", Translated: "<<pbuf;
                            std::cout<<std::endl;
                        }
                    }
                freeifaddrs(alist);
            }

            if (printIt) {
                for(std::set<std::string>::iterator itr(_ourINetAddrs.begin()); itr != _ourINetAddrs.end(); ++itr)
                    std::cout<<" ParsedAddr: "<<*itr<<std::endl;
                std::cout<<" DefaultAddr: "<<_remoteInetAddr<<std::endl;
            }

            _rootNav = new RootNavigator(_navCapPath, this);
        }

        void _addServer(int);
        void _goodBye();
        const std::string &_sessionAddress();
        bool _detectLeader(const std::string &addr="");
        bool _detectLeaderConfigPath(const std::string &);
        Cosmos::CapArea::Pointer _accessLeader(bool);
        int _getSessLeader();
        void _addToAreaServers(ServerInfo*);
        void _setSessionLeader(int);
        bool _resync(bool forceRescan=false);
        void _byeServer(const std::string &);
        void _setServers(const Cosmos::ConstArrayOfString&);
        void _getServers(Cosmos::ArrayOfString&);
        void _getKnwnAreas(Cosmos::ArrayOfString&);
        void _displayConfig(std::ostream&);
    };
    bool _wasStarted(false);

    PrivateData &local() {
        static PrivateData *self(new PrivateData); // Compiler assures threadsafe 1 time instanciation.
        return *self;
    }
}

//-------------------------------------------------------------------------------------------
// Static methods:
void RootNavigator::Initialize()
{ // Called at DLL init time prior to anything else, no need for locking.
    local();
}

void RootNavigator::AddServer(int portNum)
{
    local()._addServer(portNum);
}

void RootNavigator::GoodBye()
{
    Cosmos::CapArea::processInShutdown(); // Inform CapArea the process is in shutdown.
    if (_wasStarted) 
        local()._goodBye();
}

const std::string &RootNavigator::getSessionAddress()
{
    return local()._sessionAddress();
}

bool RootNavigator::detectSessionLeader()
{
    return local()._detectLeader();
}

bool RootNavigator::establishSessionLeader(const std::string &addr)
{
    return local()._detectLeader(addr);
}

bool RootNavigator::establishSessionLeaderFromConfigPath(const std::string &path)
{
    return local()._detectLeaderConfigPath(path);
}

Cosmos::CapArea::Pointer RootNavigator::accessSessionLeader(bool localCpuOnly)
{
    return local()._accessLeader(localCpuOnly);
}

//--------------------------------------------------------------------------------------------
//--------------------------------------------------------------------------------------------
RootNavigator::RootNavigator(const std::string &cpath, void *vptr):
	CapFactory(cpath)
{
    PrivateData &lcl(*(PrivateData*)(vptr));
	Cosmos::Mutex::Lock lock(lcl._mutex);
	if (!_wasStarted) _wasStarted = true;
	else
		COSMOS_THROW(Cosmos::RuntimeError, 
					 "Cap::RootNavigator::CapFactory only supports singleton existence.",
					 "Multiple existence requested");

	Cosmos::CapDriverAnyCallback<NavDriver,RootNavigator> *rsyncCb;
	add(rsyncCb = new Cosmos::CapDriverAnyCallback<NavDriver,RootNavigator>(lcl.tResync,this));
	rsyncCb->addB(0,&NavDriver::doResyncB);
	rsyncCb->addInvoke(&NavDriver::invkResync);

	add(new Cosmos::CapDriverICallback<NavDriver,RootNavigator>(lcl.tUserId, this,&NavDriver::setUserId,&NavDriver::getUserId));
	add(new Cosmos::CapDriverICallback<NavDriver,RootNavigator>(lcl.tSessId, this,&NavDriver::setSessionId,&NavDriver::getSessionId));
	add(new Cosmos::CapDriverSCallback<NavDriver,RootNavigator>(lcl.tSessNm, this,&NavDriver::setSessName,&NavDriver::getSessName));
	add(new Cosmos::CapDriverICallback<NavDriver,RootNavigator>(lcl.tBPortId,this,&NavDriver::setBasePortId,&NavDriver::getBasePortId));
	add(new Cosmos::CapDriverSCallback<NavDriver,RootNavigator>(lcl.tInstDir,this,&NavDriver::setInstallDir,&NavDriver::getInstallDir));
	add(new Cosmos::CapDriverSCallback<NavDriver,RootNavigator>(lcl.tSessRA, this,&NavDriver::setReqArea,&NavDriver::getReqArea));

	// Main work area. Returns socket address of server for given area.
	add(new Cosmos::CapDriverSCallback<NavDriver,RootNavigator>(lcl.tFndSrvA,this,0,&NavDriver::getAreaServer));
	add(new Cosmos::CapDriverSCallback<NavDriver,RootNavigator>(lcl.tRemArea,this,0,&NavDriver::getRemainArea));

	add(new Cosmos::CapDriverSCallback<NavDriver,RootNavigator>(lcl.tDisplay,this,&NavDriver::doDisplay,&NavDriver::getDisplay));

	add(new Cosmos::CapFactoryICallback<RootNavigator>(lcl.tBldCnt, this,0,&RootNavigator::getBldCount));
	add(new Cosmos::CapFactoryICallback<RootNavigator>(lcl.tSrvUid, this,0,&RootNavigator::getSrvUserId));
	add(new Cosmos::CapFactoryICallback<RootNavigator>(lcl.tSrvSLdr,this,&RootNavigator::setSrvSLeadr,&RootNavigator::getSrvSLeadr));
	add(new Cosmos::CapFactoryICallback<RootNavigator>(lcl.tSrvBPrt,this,0,&RootNavigator::getSrvBPort));
	add(new Cosmos::CapFactoryICallback<RootNavigator>(lcl.tSrvPid, this,0,&RootNavigator::getSrvProcId));
	add(new Cosmos::CapFactoryICallback<RootNavigator>(lcl.tSrvPPid,this,0,&RootNavigator::getSrvParId));
	add(new Cosmos::CapFactoryICallback<RootNavigator>(lcl.tSrvMode,this,0,&RootNavigator::getSrvMode));
	add(new Cosmos::CapFactoryICallback<RootNavigator>(lcl.tSrvSid, this,0,&RootNavigator::getSrvSessId));
	add(new Cosmos::CapFactorySCallback<RootNavigator>(lcl.tSrvSNm, this,0,&RootNavigator::getSrvSessNm));
	add(new Cosmos::CapFactorySCallback<RootNavigator>(lcl.tSrvName,this,0,&RootNavigator::getSrvProcNm));
	add(new Cosmos::CapFactorySCallback<RootNavigator>(lcl.tSrvIDir,this,0,&RootNavigator::getSrvInsDir));
	add(new Cosmos::CapFactorySCallback<RootNavigator>(lcl.tSrvAddr,this,0,&RootNavigator::getSrvAddr));
	add(new Cosmos::CapFactorySCallback<RootNavigator>(lcl.tSrvArea,this,0,0,0,&RootNavigator::getSrvAreas));

	add(new Cosmos::CapFactorySCallback<RootNavigator>(lcl.tGoodBye ,this,&RootNavigator::byeServer,0));
	add(new Cosmos::CapFactorySCallback<RootNavigator>(lcl.tKnwnSrvs,this,0,0,&RootNavigator::setServers,&RootNavigator::getServers));
	add(new Cosmos::CapFactorySCallback<RootNavigator>(lcl.tKnwnArea,this,0,0,0,&RootNavigator::getKnwnAreas));
	add(new Cosmos::CapFactorySCallback<RootNavigator>(lcl.tTstrNm, this,0,&RootNavigator::getTesterNm));
}

RootNavigator::~RootNavigator()
{
}

RootNavigator::NavDriver *RootNavigator::driverTokenHandler(Cosmos::CapContext &cxt, Cosmos::CapImpl::CallBack*)
{
	NavDriver *dvr = static_cast<NavDriver*>(cxt.getDriver(this));
	if (!dvr) cxt.setDriver(this, dvr = new NavDriver(*this));
	return dvr;
}

const Cosmos::CapImpl::DriverDesc &RootNavigator::getDescription() const
{
	return local()._navDescription;
}

void RootNavigator::doInit(Cosmos::CapContext&) 
{
}
	
void RootNavigator::doReset(Cosmos::CapContext&)
{
}

void PrivateData::_addServer(int portNum)
{
    std::string aStr(Cosmos::CapArea::constructAddress(_localInetAddr,portNum));

	Cosmos::Mutex::Lock lock(_mutex); // Do not include a known server (self also).
	if (_knownServers.find(aStr) == _knownServers.end()) {
		ServerInfo *sInfo(new ServerInfo(portNum, aStr));
		_knownServers[aStr] = sInfo;		
		++_updCount;		// Server added to table.

		if (portNum == Cosmos::CapServer::getListenPort()) {
			_selfInfo = sInfo;	// Update self info.

			lock.unlock();
			if (Cosmos::CapServer::getServerMode() & (Cosmos::CapServer::UserMsk | Cosmos::CapServer::SessLeader))
				_resync(true); // We are a new user/session related process. Update our info.
		}
	}
}

void PrivateData::_goodBye() // Process is going away, inform anyone we know of.
{
    if (!_selfInfo) return;

	const std::string &selfAddr(_selfInfo->getRemoteAStr());
    ServerList activeSrvs; // Make table of active servers to work with.
	{
		Cosmos::Mutex::Lock lock(_mutex);
		for(ServerTable::const_iterator itr(_knownServers.begin()), 
				eitr(_knownServers.end()); itr != eitr; ++itr)
			if ((itr->second != _selfInfo) && itr->second->hasValidCap())
				activeSrvs.push_back(itr->second); // Make table of active servers to work with.

		_selfInfo = 0; // Simple control to disable navigator at shutdown, without memory clear.  
	}
	for(unsigned int i(0); i < activeSrvs.size(); ++i)
		activeSrvs[i]->capGoodbye(selfAddr);
}

const std::string &PrivateData::_sessionAddress()
{
	if (_selfInfo) return _selfInfo->getRemoteAStr();
	return _nullStr;
}

bool PrivateData::_detectLeader(const std::string &addr)
{
    Cosmos::ThreadTagger tagit;
    if (tagit) tagit.addTag()<<"RootNav::detectLeader("<<addr<<"):SessLeader="<<_leaderInfo<<", self="<<_selfInfo<<std::endl;
    Cosmos::Mutex::Lock lock(_mutex);
    if (!_selfInfo) return false; // Cannot do anything if we are not setup.
    if (_leaderInfo != 0) { // If hasLeader and matches addr and alive return 
        if ((addr.empty() || (_leaderInfo->getRemoteAStr() == addr))
            && _leaderInfo->capPing()) return true; // Already connected to leader.
        _leaderInfo = 0; // Clear leader.
    }
    if (!addr.empty()) {
        ServerInfo *svr(0);
        auto fitr(_knownServers.find(addr)); // First check for matching known server.
        bool bad(true);
        if (fitr != _knownServers.end()) {
            lock.unlock();
            try {
                fitr->second->capReSync(); // Talk to existing server and update info
                bad = false;
            }
            catch (std::exception&) {
            }
            catch (...) { // Ignore anything but cancelations.
                if (Cosmos::BaseAbort::CheckPoint()) { // See if in a pthread_cancel flow.
                    throw; // Doing anything other than to continue the throw will trigger a process abort.
                }
            }
            Cosmos::BaseException::clearException();
            lock.lock();
            if (bad) { // Existing svr is none responsive.
                delete fitr->second; // Delete existing object
                _knownServers.erase(fitr);
                fitr = _knownServers.end(); // Trigger new object to be created.
            }
            else {
                svr = fitr->second; // svr object is alive.
                if (tagit) tagit.addTag()<<"RootNav::detectLeader known server: "<<svr->getServerName()<<std::endl;
            }
        }
        if (fitr == _knownServers.end()) {
            lock.unlock();
            svr = new ServerInfo(_matchSelf(addr),addr);
            bad = true;
            try {
                bad = !svr->capReSync(); // Talk to server and update info
            }
            catch (std::exception&) {
            }
            catch (...) { // Ignore anything but cancelations.
                if (Cosmos::BaseAbort::CheckPoint()) { // See if in a pthread_cancel flow.
                    delete svr;
                    throw; // Doing anything other than to continue the throw will trigger a process abort.
                }
            }
            Cosmos::BaseException::clearException();
            lock.lock();
            if (bad) {
                delete svr;
                svr = 0;
            }
            else {
                _knownServers[svr->getRemoteAStr()] = svr; // Save as known server.
                if (tagit) tagit.addTag()<<"RootNav::detectLeader new server: "<<svr->getServerName()<<std::endl;
            }
        }
        if ((svr != 0) && (svr->getSessLdrPort() > 0) && // Validate svr as our leader.
            (svr->sameHost(_selfInfo->getRemoteAStr()) || svr->sameHost(_selfInfo->getListenAStr())) &&
            (svr->     getUserId() == Cosmos::ProcessInfo::getUserId()) &&
            (svr->optMatchSessionName(Cosmos::FileUtil::getSessionName())) &&
            (svr->compatibleInstallDir(Cosmos::FileUtil::getArchPath()))) {
            _leaderInfo = svr; // Found leader set it.
            _capSessLeader = _getPort(svr->getRemoteAStr());
        }
        if (tagit && _leaderInfo) {
            tagit.addTag()<<"RootNav::detectLeader new leader="<<_leaderInfo
                          <<" procName="<<_leaderInfo->getServerName()
                          <<std::endl;
        }
    }
    if (!_leaderInfo)
        _resync(true);	// Find leader if not known or not pinging.

    if (tagit)
        tagit.addTag()<<_leaderInfo<<" RootNav::detectLeader:Done:"
                      <<(_leaderInfo?_leaderInfo->getServerName().c_str():"NONE")
                      <<" capSessLeader-port="<<_capSessLeader
                      <<std::endl;    
    return (_leaderInfo != 0);
}

bool PrivateData::_detectLeaderConfigPath(const std::string &path)
{
    std::ifstream cmiIn(path);
    std::string addr;
    cmiIn>>addr;
    return _detectLeader(addr);
}

Cosmos::CapArea::Pointer PrivateData::_accessLeader(bool localCpuOnly)
{
    Cosmos::CapArea::Pointer cap;

	if ((_leaderInfo != 0) && (_selfInfo != 0)
		&& (!localCpuOnly ||
            _leaderInfo->sameHost(_selfInfo->getListenAStr()) ||
            _leaderInfo->sameHost(_selfInfo->getRemoteAStr())))
		cap = _leaderInfo->newCap(); // Return new area using leader connection.

    Cosmos::ThreadTagger()<<_leaderInfo<<" RootNav::accessLeader:"
                          <<(_leaderInfo?_leaderInfo->getServerName().c_str():"NONE")
                          <<" capSessLeader-port="<<_capSessLeader
                          <<std::endl;    
	return cap;
}

//---------------------------------------------------------------------
int PrivateData::_getSessLeader()
{
	Cosmos::Mutex::Lock lock(_mutex);
	if (_capSessLeader < 0) {
		if (Cosmos::CapServer::getServerMode() & Cosmos::CapServer::SessLeader) {
			_capSessLeader = Cosmos::CapServer::getListenPort();
			_leaderInfo   = _selfInfo;
		}
		else 
			_capSessLeader = Cosmos::EnvAccess::getInt("COSMOS_CAPSESSLEADER"); 

		++_updCount;
	}
    Cosmos::ThreadTagger()<<_leaderInfo<<" RootNav::getSessLeader:"
                          <<(_leaderInfo?_leaderInfo->getServerName().c_str():"NONE")
                          <<" capSessLeaderPort="<<_capSessLeader
                          <<std::endl;    
	return _capSessLeader;
}

bool PrivateData::_resync(bool force)
{
    TagTimeit ttag;
    if (ttag) {
        ttag.addTag()<<"RootNavigator::starting Resync"<<std::endl;
        ttag.ostr()<<"RootNavigator::resync("<<force<<"):";        
    }
    _getSessLeader(); // Assure we have our initial sessLeader before we try to resync.

	if (Cosmos::CapArea::inShutdown()) return false;
	Cosmos::Mutex::Lock lock(_mutex);
	if (force) ++_updCount;
	if (_bldCount == _updCount) 
		return false; // Upto date.
	if (_resyncCnt > 0)
		return false; // In a nested re-sync, top-level will handle.
	if (!_selfInfo)
		return false;

	int pingCount(0);
	int initialCount(_knownServers.size());
	// Resync process:
	//  1.  Scan our baseCapPort port area (baseCapPort+n ports)
	//  2.  Update server info, identifies bad servers.
	//  3.  a. Inform all known servers of the good processes we know of.
	//      b. Request remote servers of processes they know of.
	//  4.  For any new server, update it's server info.

	Cosmos::CpuTickTime stag;
	ServerHelper deleteSrvs;
	{ // Check for session servers relative to baseCapPort.
		int ourListenPort = Cosmos::CapServer::getListenPort();
		std::vector<int> tryPorts;
        // Skip ourselves
		if (_capSessLeader > 0 && _capSessLeader != ourListenPort) 
			tryPorts.push_back(_capSessLeader);
		for(int i(0), port(Cosmos::CapServer::getBasePort()); i < 32; ++i, ++port)
		{
			if (port != ourListenPort && port != _capSessLeader)
            {
                std::string aStr(Cosmos::CapArea::constructAddress(_localInetAddr,port));
                if (_knownServers.find(aStr) == _knownServers.end()) // Only check unknown servers.
				    tryPorts.push_back(port);
            }
		}

        // ServerInfo::exists uses lcl._navCapPath as the value passed to rootArea(...)
        PrivateData &lcl(local());
        auto portCommuncatorPairs = Cosmos::CapArea::rootAreas(lcl._navCapPath.c_str(), _localInetAddr, tryPorts);

        ServerHelper trySrvs;
        for(auto & portCommuncatorPair : portCommuncatorPairs)
        {
            int port = portCommuncatorPair.first;
            std::string aStr(Cosmos::CapArea::constructAddress(_localInetAddr, port));
            trySrvs.push_back(new ServerInfo(port, aStr, portCommuncatorPair.second)); // Make info object.
        }

		lock.unlock(); // Unlock while we actively scan these ports.
        if (Cosmos::CapArea::inShutdown()) return false;

		int excCount(0);
		int nullCount(0);    
		pingCount = trySrvs.size();
		for(unsigned int i(0); i < trySrvs.size(); ++i) {
			bool bad(true);
			try {
				bad = !trySrvs.get(i)->exists(false);
                if (bad) ++nullCount;
			}
			catch (std::exception&) {
                excCount++;
			}
			catch (...) { // Ignore anything but cancelations.
				if (Cosmos::BaseAbort::CheckPoint()) // See if in a pthread_cancel flow.
				    throw; // Doing anything other than to continue the throw will trigger a process abort.
                excCount++;
			}
			Cosmos::BaseException::clearException();
			if (bad) // Delete & null out non-existent entries.
				deleteSrvs.push_back(trySrvs.give(i));
		}
        if (ttag) {
            Cosmos::CpuTickTime etag;
            ttag.addTag()<<"RootNavigator::resync: PortScan: pinged="<<pingCount
                         <<", noResponse="<<nullCount
                         <<", exceptioned="<<excCount
                         <<", alive="<<pingCount-deleteSrvs.size()
                         <<", pingTime="<<Cosmos::SecondsValue(etag.time(stag))
                         <<std::endl;
            stag.tag(); // Restart timer for next section.
        }
        if (Cosmos::CapArea::inShutdown()) return false;
		lock.lock(); // Relock to update for newSrvs and then to create known name list.
		for(unsigned int i(0); i < trySrvs.size(); ++i) 
			if (trySrvs.get(i)) { // New servers will show as change on step2 update.
				ServerInfo *svr(trySrvs.give(i));
                if (_knownServers.find(svr->getListenAStr()) == _knownServers.end())
                    _knownServers[svr->getListenAStr()] = svr; // Add to known list
                else
                    deleteSrvs.push_back(svr); // Server registered during unlock, assure deleted during unlock
            }
	}

	ServerList activeSrvs; // Make table of known servers to work with.
	for(auto const &kItem : _knownServers)
		activeSrvs.push_back(kItem.second);
	_resyncCnt = _bldCount;
	lock.unlock();
    if (Cosmos::CapArea::inShutdown()) return false;

	ServerList badSrvs;
	ServerList changedSrvs;
	// Step2: Update known server info.
	int excCount(0);
	int goodCount(0);
	for(unsigned int i(0); i < activeSrvs.size(); ++i) 
		if (activeSrvs[i]) {
            bool bad(true);
			try {
				if (activeSrvs[i]->capReSync()) {
					changedSrvs.push_back(activeSrvs[i]);
					bad = false;
				}
				else
					bad = !activeSrvs[i]->hasValidCap();
			}
			catch (std::exception&) {
                excCount++;
			}
			catch (...) { // Ignore anything but cancelations.
				if (Cosmos::BaseAbort::CheckPoint()) // See if in a pthread_cancel flow.
				    throw; // Doing anything other than to continue the throw will trigger a process abort.
                excCount++;
			}
			Cosmos::BaseException::clearException();
			if (bad) {			// Add to bad list, null-out active pointer.
				badSrvs.push_back(activeSrvs[i]);
				activeSrvs[i] = 0;
			}
			else ++goodCount;
		}

	Cosmos::ArrayOfString srvNames;	// Make a known server name-list (of good servers).
	srvNames.resize(goodCount);
	for(unsigned int i(0), j(0); i < activeSrvs.size(); ++i) 
		if (activeSrvs[i]) {
			srvNames[j] = activeSrvs[i]->getRemoteAStr();
			++j;
		}

	// Step3: For all active servers, handshake the known servers.
	std::set<std::string> newAddrs; // Accum list of server addresses.
	for(unsigned int i(0); i < activeSrvs.size(); ++i) 
		if (activeSrvs[i] && (activeSrvs[i] != _selfInfo)) {
			Cosmos::ArrayOfString newNames;
			if (activeSrvs[i]->capServerNames(srvNames,newNames)) {
				for(int i(0); i<newNames.size(); ++i) {
					int port = _matchSelf(newNames[i]);
					if (port <= 0)
						newAddrs.insert(newNames[i]);
					else if (port != Cosmos::CapServer::getListenPort()) // Do not insert ourself.
						newAddrs.insert(Cosmos::CapArea::constructAddress(_localInetAddr,port));
				}
			}
			else { // Cap error, add to bad list, null-out active pointer.
				ServerInfo *bsvr(activeSrvs[i]);
				badSrvs.push_back(bsvr);
				activeSrvs[i] = 0;
				// Remove bad server from change list if it was there.
				for(unsigned int i(0); i < changedSrvs.size(); ++i)
					if (bsvr == changedSrvs[i]) {
						while (++i < changedSrvs.size()) // Slide every one down.
							changedSrvs[i-1] = changedSrvs[i]; 
						changedSrvs.pop_back(); // Delete extra entry.
					}
			}
		}

    if (Cosmos::CapArea::inShutdown()) return false;

	lock.lock();				// Relock for _knownServer list access/update.
	// Step4: Wrap-up.
	//   a. Remove bad servers from known and newAddr list.
	//   b. Eliminate existing servers from newAddr list.
	for(auto svr : badSrvs)
		if (svr != _selfInfo) { // Do not delete self.
			_knownServers.erase(svr->getListenAStr()); // Remove from knownServer list.
            if (_leaderInfo == svr) {
                if (ttag)
                    ttag.addTag()<<"RootNavigator::resync: nullify-sessLeader:"
                                 <<(_leaderInfo?_leaderInfo->getServerName().c_str():"NONE")
                                 <<std::endl;    
                _leaderInfo = 0; // Eliminate as leader.
            }
            newAddrs.erase(svr->getListenAStr()); // Also remove from newAddr list,
            deleteSrvs.push_back(svr);
		}
		else {
			//XXXXX what to do if self is bad??  For now, do nothing.
		}

	_areaServers.clear(); // Clear and rebuild areaServer table to account for bad servers.
	for(auto const &kItem : _knownServers) 
		kItem.second->addToAreaServers();
    lock.unlock();				// Unlock for new server updates.

    if (Cosmos::CapArea::inShutdown()) return false;

	// Remove active servers from new address.
	for(auto svr : activeSrvs) 
		if (svr)
			newAddrs.erase(svr->getListenAStr());

	// For each new address, create a Server and update its data.
	ServerList newSrvs;
	for(auto const &addr : newAddrs) {
		ServerInfo *svr(new ServerInfo(_matchSelf(addr),addr));
		bool bad(true);
		try {
			bad = !svr->capReSync();
		}
		catch (std::exception&) {
            excCount++;
		}
		catch (...) { // Ignore anything but cancelations.
			if (Cosmos::BaseAbort::CheckPoint()) { // See if in a pthread_cancel flow.
				delete svr;
				throw; // Doing anything other than to continue the throw will trigger a process abort.
                excCount++;
			}
		}
		Cosmos::BaseException::clearException();
		if (!bad) {
			changedSrvs.push_back(svr);
			newSrvs.push_back(svr);
		}
		else 
			delete svr;
	}

	if (Cosmos::CapArea::inShutdown()) { // the process is shutting down so no real functional issue with this leak other than the valgrind error.
		for(auto x : newSrvs)
			delete x; // Delete new sever to eliminate leak.
		return false;
	}

	lock.lock();				// Relock for _knownServer list update.
	// Final step, Add new servers to knownServer list and areaServers map.
    for(auto svr : newSrvs) {
        if (_knownServers.find(svr->getListenAStr()) == _knownServers.end()) {
            _knownServers[svr->getListenAStr()] = svr->addToAreaServers();
            activeSrvs.push_back(svr); // Also add to active list for leader scan outside of lock.
        }
        else
            deleteSrvs.push_back(svr); // Server registered during unlock, assure deleted.
    }
    ServerInfo *topLdr(_leaderInfo); // Capture currentLeader.
    lock.unlock();
    if (ttag) {
        Cosmos::CpuTickTime etag;        
        int actCount(0);
        for(auto svr : activeSrvs)
            if (svr != 0) ++actCount;
        ttag.addTag()<<"RootNavigator::resync: activeTbl.size="<<activeSrvs.size()
                     <<", activeCount="<<actCount
                     <<", changedServers="<<changedSrvs.size()                
                     <<", badServers="<<badSrvs.size()
                     <<", deletedServers="<<deleteSrvs.size()
                     <<", newAddrs="<<newAddrs.size()
                     <<", newSrvs="<<newSrvs.size()
                     <<", excCount="<<excCount
                     <<", leader="<<topLdr
                     <<", scanTime="<<Cosmos::SecondsValue(etag.time(stag))
                     <<std::endl;
    }

    if (!topLdr) { // Find best leader for our session.
        for(auto svr : activeSrvs) // Scan active lists.
            if ((svr != 0) &&
                (svr->sameHost(_selfInfo->getRemoteAStr()) || svr->sameHost(_selfInfo->getListenAStr())) &&
                (svr->getServerMode() & Cosmos::CapServer::SessLeader) &&
                (svr->getUserId() == Cosmos::ProcessInfo::getUserId()) &&
				(svr->optMatchSessionName(Cosmos::FileUtil::getSessionName())) &&
				(svr->compatibleInstallDir(Cosmos::FileUtil::getArchPath())))
                if (svr->hasHigherServerPriority(topLdr))
                    topLdr = svr;

        if (topLdr) { // Found top ldr, set as session leader.
            for(auto svr : activeSrvs) { // Go thru updated servers and set leader.
                if ((svr != 0) &&
                    (svr->getSessLdrPort() <= 0) && 
                    (svr-> getServerMode() & Cosmos::CapServer::UserMsk) && 
                    (svr->getBaseCapPort() == topLdr->getBaseCapPort()) &&
                    (svr->     getUserId() == topLdr->getUserId()) &&
                    (svr->optMatchSessionName(topLdr->getSessionName())) &&
                    (svr->compatibleInstallDir(topLdr->getInstallDir()))) {
                    svr->capSetSessionLeader(topLdr->getSessLdrPort()); // Set leader to topLeader
                }
            }
        }
    }
    lock.lock();
    if (!_leaderInfo && topLdr) { // Found top ldr, set as session leader.
        _capSessLeader = topLdr->getSessLdrPort();
        _leaderInfo = topLdr;
        if (ttag)
            ttag.addTag()<<"RootNavigator::resync Found new leader:"
                         <<(_leaderInfo?_leaderInfo->getServerName().c_str():"NONE")
                         <<" capSessLeader-port="<<_capSessLeader
                         <<std::endl;    
    }
    _bldCount = _updCount;		// Update so not redone until needed again.
	_resyncCnt = 0;				// Done with resync processing.
	lock.unlock();
    if (Cosmos::CapArea::inShutdown()) return false;

	int changes(badSrvs.size());
	changes += changedSrvs.size();

    if (ttag) {
        lock.lock();
        ttag.ostr()<<" Complete: KnownServers="<<_knownServers.size()
                   <<" Initial="<<initialCount
                   <<" Self:"  <<_selfInfo  <<" "<<(!_selfInfo  ?"":_selfInfo->getListenAStr().c_str())
                   <<" Leader:"<<_leaderInfo<<" "<<(!_leaderInfo?"":_leaderInfo->getListenAStr().c_str());
    }
	return changes != 0;
}

//--------------------------------------------------------------------------------------------		
// Simple server process info requests.
void RootNavigator::getSrvInsDir(const Cosmos::Token&, std::string &val, Cosmos::CapContext&)  {
	val = Cosmos::FileUtil::getArchPath();
}

void RootNavigator::getSrvProcNm(const Cosmos::Token&, std::string &val, Cosmos::CapContext&) {
	val = Cosmos::ProcessInfo::getProcessName(); 
}

void RootNavigator::getBldCount(const Cosmos::Token&, int &val, Cosmos::CapContext&) {
	val = local()._bldCount; 
}

void RootNavigator::getSrvUserId(const Cosmos::Token&, int &val, Cosmos::CapContext&) {
	val = Cosmos::ProcessInfo::getUserId(); 
}

void RootNavigator::getSrvProcId(const Cosmos::Token&, int &val, Cosmos::CapContext&) {
	val = Cosmos::ProcessInfo::getProcessId(); 
}

void RootNavigator::getSrvParId(const Cosmos::Token&, int &val, Cosmos::CapContext&) {
	val = Cosmos::ProcessInfo::getParentId(); 
}

void RootNavigator::getSrvSessId(const Cosmos::Token&, int &val, Cosmos::CapContext&) {
	val = Cosmos::FileUtil::getSessionId(); 
}

void RootNavigator::getSrvMode(const Cosmos::Token&, int &val, Cosmos::CapContext&) {
	val = Cosmos::CapServer::getServerMode();
}

void RootNavigator::getSrvBPort(const Cosmos::Token&, int &val, Cosmos::CapContext&) {
	val = Cosmos::CapServer::getBasePort();
}

void RootNavigator::getSrvSessNm(const Cosmos::Token&, std::string &val, Cosmos::CapContext&) {
	val = Cosmos::FileUtil::getSessionName(); 
}

void RootNavigator::getTesterNm(const Cosmos::Token&, std::string &val, Cosmos::CapContext&) {
	val = Cosmos::ProcessInfo::getTesterName();
}

void RootNavigator::getSrvSLeadr(const Cosmos::Token&, int &val, Cosmos::CapContext&) {
	val = local()._getSessLeader();
}

void PrivateData::_setSessionLeader(int val) {
	Cosmos::Mutex::Lock lock(_mutex);
	if ((Cosmos::CapServer::getServerMode() & Cosmos::CapServer::SessLeader) && 
		(Cosmos::CapServer::getListenPort() != val))
		COSMOS_THROW(Cosmos::RuntimeError, 
					 "Cap::RootNavigator::setSessLeader illegal state.",
					 "Cannot set sessLeader of a SessionLeader process.");

	if (_capSessLeader != val) {
		_capSessLeader = val;
		_leaderInfo = 0;
		++_updCount;
	}
}

void RootNavigator::setSrvSLeadr(const Cosmos::Token&, int val, Cosmos::CapContext&, bool) {
    local()._setSessionLeader(val);
}

void RootNavigator::getSrvAddr(const Cosmos::Token&, std::string &val, Cosmos::CapContext&) {
	val = Cosmos::CapArea::constructAddress(local()._remoteInetAddr,CapServer::getListenPort());
}

void RootNavigator::getSrvAreas(const Cosmos::Token&, Cosmos::ArrayOfString &arr, int,int, Cosmos::CapContext&) {
	Cosmos::CapRoute::Node::StringSet aNames;
	Cosmos::CapRoute::Node::getRootNode().listNodes(aNames, false);	// List top-level tokens of our process's CapServer.
	arr.resize(aNames.size());
	int i(0);
	for(Cosmos::CapRoute::Node::StringSet::const_iterator itr(aNames.begin()); itr != aNames.end(); ++itr, ++i)
		arr[i] = *itr;
}

//--------------------------------------------------------------------------------------------		
void PrivateData::_byeServer(const std::string &val) 
{
	Cosmos::Mutex::Lock lock(_mutex);
	ServerTable::iterator itr(_knownServers.find(val));
	if (itr != _knownServers.end()) {
		ServerInfo *info = itr->second;
		_knownServers.erase(itr); // Erase from our know servers.
		delete info; // Then delete the server.
	}
	// Inc our update count so we resync on next request whether this server 
	++_updCount; // was in our list or not.  Some how it knew about us.
}

void PrivateData::_setServers(const Cosmos::ConstArrayOfString &arr) 
{
	Cosmos::Mutex::Lock lock(_mutex);
	for(int i(0); i<arr.size(); ++i) {
		int port = _matchSelf(arr[i]);
		if (port == Cosmos::CapServer::getListenPort())
			continue;			// Do not insert ourself.

		std::string rStr;		// compute listen AStr using local node address where possible.
		const std::string &lAStr(port<=0?arr[i]:rStr=Cosmos::CapArea::constructAddress(_localInetAddr,port));

		if (_knownServers.find(lAStr) == _knownServers.end()) {
			_knownServers[lAStr] = new ServerInfo(port,lAStr);
			++_updCount;			// Server added to table.
		}
	}
}

void PrivateData::_getServers(Cosmos::ArrayOfString &arr)
{
	Cosmos::Mutex::Lock lock(_mutex);
	arr.resize(_knownServers.size());
	int i(0);					// construct list with remote address (includes self).
	for(ServerTable::const_iterator itr(_knownServers.begin()), 
			eitr(_knownServers.end()); itr != eitr; ++itr, ++i)
		arr[i] = itr->second->getRemoteAStr();
}

void PrivateData::_getKnwnAreas(Cosmos::ArrayOfString &arr)
{
	Cosmos::Mutex::Lock lock(_mutex);
	std::set<std::string, Cosmos::KeyToken::caseLessStrComp> kNames;
	for(AreaServers::const_iterator itr(_areaServers.begin()); itr != _areaServers.end(); ++itr)
		kNames.insert(itr->first.get().c_str());
	lock.unlock();

	arr.resize(kNames.size());
	int i(0);
	for(std::set<std::string>::const_iterator itr(kNames.begin()); itr != kNames.end(); ++itr, ++i)
		arr[i] = (*itr);
}

void RootNavigator::byeServer(const Cosmos::Token &t, const std::string &val, Cosmos::CapContext&, bool) {
    local()._byeServer(val);
}

void RootNavigator::setServers(const Cosmos::Token &t, const Cosmos::ConstArrayOfString &arr, 
							   int,int, Cosmos::CapContext&, bool) {
    local()._setServers(arr);
}

void RootNavigator::getServers(const Cosmos::Token &t, Cosmos::ArrayOfString &arr,
							   int,int, Cosmos::CapContext&) {
    local()._getServers(arr);
}

void RootNavigator::getKnwnAreas(const Cosmos::Token &t, Cosmos::ArrayOfString &arr,
								 int,int, Cosmos::CapContext&) {
    local()._getKnwnAreas(arr);
}

//--------------------------------------------------------------------------------------------		
RootNavigator::NavDriver::NavDriver(RootNavigator &par):
	CapDriver(par), _userId(0), _sessionId(0), _basePortId(0)
{
}

RootNavigator::NavDriver::~NavDriver()
{
}

RootNavigator &RootNavigator::NavDriver::navFactory()
{
    return static_cast<RootNavigator&>(getParent());
}

//--------------------------------------------------------------------------------------------		
void PrivateData::_displayConfig(std::ostream &ostr) 
{
	_resync(false); 
    std::string tester(Cosmos::ProcessInfo::getTesterName());
	ostr<<"Cap::Navigator:"
		<<" UserId="<<Cosmos::ProcessInfo::getUserId()
		<<", BldCount="<<_bldCount;
    if (!tester.empty()) ostr<<", Tester="<<tester;
    ostr<<", Process="<<Cosmos::ProcessInfo::getProcessName()
		<<", ProcId="<<Cosmos::ProcessInfo::getProcessId()
		<<", ListenPort="<<Cosmos::CapServer::getListenPort()
		<<", ParId="<<Cosmos::ProcessInfo::getParentId()
		<<", ServerMode="<<Cosmos::CapServer::getServerMode()
		<<std::endl
		<<"  SessionId="<<Cosmos::FileUtil::getSessionId()
		<<"  SessionName="<<Cosmos::FileUtil::getSessionName()
		<<", SessionLeader="<<_capSessLeader
		<<", BasePortId="<<Cosmos::CapServer::getBasePort()
		<<", InstallDir="<<Cosmos::FileUtil::getArchPath()
		<<std::endl;

    Cosmos::CapRoute::Node::StringSet aNames;
    Cosmos::CapRoute::Node::getRootNode().listNodes(aNames, false);	// List top-level tokens of our process's CapServer.
	ostr<<"  LocalAreas"; const char *sep=": ";
	for(Cosmos::CapRoute::Node::StringSet::const_iterator itr(aNames.begin()); itr != aNames.end(); ++itr, sep=", ")
		ostr<<sep<<(*itr);
	ostr<<std::endl;

    Cosmos::Mutex::Lock lock(_mutex);
	std::set<std::string, Cosmos::KeyToken::caseLessStrComp> kNames;
	for(AreaServers::const_iterator itr(_areaServers.begin()); itr != _areaServers.end(); ++itr)
		kNames.insert(itr->first.get().c_str());
	lock.unlock();
	ostr<<"  KnownAreas"; sep=": ";
	for(std::set<std::string>::const_iterator itr(kNames.begin()); itr != kNames.end(); ++itr, sep=", ")
		ostr<<sep<<(*itr);
	ostr<<std::endl;

	lock.lock();
	ostr<<"  KnownServers"; sep=": ";
	for(ServerTable::const_iterator itr(_knownServers.begin()), 
			eitr(_knownServers.end()); itr != eitr; ++itr, sep=", ")
		ostr<<sep<<itr->second->getRemoteAStr();
	lock.unlock();
	ostr<<std::endl;
}

void RootNavigator::NavDriver::doDisplay(const Cosmos::Token&, const std::string&, Cosmos::CapContext&, bool) {
    local()._displayConfig(std::cout); }
void RootNavigator::NavDriver::getDisplay(const Cosmos::Token&, std::string &val, Cosmos::CapContext&) {
	std::stringstream sstr; local()._displayConfig(sstr); val = sstr.str(); }

//--------------------------------------------------------------------------------------------		
// Triggers for resync, with forced rescan of adjacent servers on this CPU.
void RootNavigator::NavDriver::invkResync(const Cosmos::Token &t, Cosmos::CapContext &cxt) {
	local()._resync(true); 
}
void RootNavigator::NavDriver::doResyncB(const Cosmos::Token&, bool &val, Cosmos::CapContext&) {
	val = local()._resync(true); 
}

//--------------------------------------------------------------------------------------------		
// Set/get's to establish area to find.
void RootNavigator::NavDriver::setUserId(const Cosmos::Token&, int val, Cosmos::CapContext&, bool) {
	_userId = val; }
void RootNavigator::NavDriver::getUserId(const Cosmos::Token&, int &val, Cosmos::CapContext&) {
	val = _userId; }
void RootNavigator::NavDriver::setSessionId(const Cosmos::Token&, int val,  Cosmos::CapContext&, bool) {
	_sessionId = val; }
void RootNavigator::NavDriver::getSessionId(const Cosmos::Token&, int &val, Cosmos::CapContext&) {
	val = _sessionId; }
void RootNavigator::NavDriver::setSessName(const Cosmos::Token&, const std::string &val, Cosmos::CapContext&, bool) {
	_sessionName = val; }
void RootNavigator::NavDriver::getSessName(const Cosmos::Token&, std::string &val, Cosmos::CapContext&) {
	val = _sessionName; }
void RootNavigator::NavDriver::setBasePortId(const Cosmos::Token&, int val,  Cosmos::CapContext&, bool) {
	_basePortId = val; }
void RootNavigator::NavDriver::getBasePortId(const Cosmos::Token&, int &val, Cosmos::CapContext&) {
	val = _basePortId; }
void RootNavigator::NavDriver::setReqArea(const Cosmos::Token&, const std::string &val, Cosmos::CapContext&, bool) {
	_reqArea = Cosmos::Token(val.c_str()); }
void RootNavigator::NavDriver::getReqArea(const Cosmos::Token&, std::string &val, Cosmos::CapContext&) {
	val = _reqArea.head().c_str(); }
void RootNavigator::NavDriver::setInstallDir(const Cosmos::Token&, const std::string &val, Cosmos::CapContext&, bool) {
	_installDir = val; }
void RootNavigator::NavDriver::getInstallDir(const Cosmos::Token&, std::string &val, Cosmos::CapContext&) {
	val = _installDir; }

// Main work area. Returns socket address of server for given area.
void RootNavigator::NavDriver::getAreaServer(const Cosmos::Token&, std::string &val, Cosmos::CapContext&)
{
    PrivateData &lcl(local());
	lcl._resync(); // Resync known info if needed.

    if (Cosmos::CapArea::inShutdown()) {
        val = ""; // Going away, return empty string.
        return;
    }
	Cosmos::Mutex::Lock lock(lcl._mutex);
	if (!_reqArea.empty()) { // If no area / no server, return empty server name.
		AreaServers::const_iterator itr(lcl._areaServers.find(Cosmos::KeyToken::SearchIndex(_reqArea)));
		if (itr != lcl._areaServers.end()) {
			std::vector <ServerInfo*> mList;
			ServerInfo *msrv(0);
			for(unsigned int i(0); i < itr->second.size(); ++i) {
				msrv = itr->second[i]; // Skip if no ID match.
				if ((_userId     != 0)   && (_userId     != msrv->getUserId()    ))  { msrv = 0; continue; }
				if ((_basePortId != 0)   && (_basePortId != msrv->getBaseCapPort())) { msrv = 0; continue; }
				if (!msrv->optMatchSessionId(_sessionId))                            { msrv = 0; continue; }
				if (!msrv->optMatchSessionName(_sessionName))                        { msrv = 0; continue; }
				if (!_installDir.empty() && !msrv->compatibleInstallDir(_installDir))  continue; 
				mList.push_back(msrv); // Add match server to our list.
			}
			if (!mList.empty()) msrv = mList[0]; // Assure matchList checks for full-match.
			for(unsigned int i(0); i < mList.size(); ++i) 
				if ((mList[i]->getServerMode() & Cosmos::CapServer::PriorityMsk) > 
					(msrv->getServerMode() & Cosmos::CapServer::PriorityMsk)) 
					msrv = mList[i]; // Set to highest priority runtime server.

			if (msrv) {			// msrv atleast matches user / session info.
				val = msrv->getRemoteAStr(); // Return matching address.
				if (lcl._processToken.count(Cosmos::KeyToken::SearchIndex(_reqArea)))
					_reqArea.next(); // Skip to next level for remaining area.
				return;
			}
		}
	}
	val = ""; // No match return empty string.
	return;
}

void RootNavigator::NavDriver::getRemainArea(const Cosmos::Token&, std::string &val, Cosmos::CapContext&)
{
	val = _reqArea.c_str(); // return remaining parse string.
}

//--------------------------------------------------------------------------------------------		
//--------------------------------------------------------------------------------------------		
ServerInfo::ServerInfo(int port, const std::string &astr, Cosmos::CapArea::Pointer const& cap):
	_listenAStr(astr), _remoteAStr(port<0?astr:Cosmos::CapArea::constructAddress(local()._remoteInetAddr,port)),
    _capMu(__FILE__), _bldCount(0), _userId(0), _processId(0), _parentId(0), 
	_serverMode(0), _sessionId(0), _baseCapPort(0), _sessLdrPort(0),
	_serverName(&Cosmos::KeyToken::get("", false))
{
    // Do what ServerInfo::exists does, but with the passed in CapArea::Pointer
    // instead of calling rootArea / getNewCap.
    if (cap.valid())
    {
        PrivateData &lcl(local());
        if (!lcl._selfInfo) return;

        if (this == lcl._selfInfo) {    // Pointer to self.
            _cap = cap;
            _cap->setAreaName(lcl._navCapPath.c_str());
        }
        else
            _cap = cap;

        // Set for alternate thread access so any thread can use this cap however it can only
        //  be used by one thread at a time.  It is this areas responsibility to assure this.
        _cap->setB(lcl.tAltThreadAccess, true);
    }
}

ServerInfo::~ServerInfo()
{
}

bool ServerInfo::sameHost(const std::string &inaddr) const
{
	char c;
	for(unsigned int i(0); i < inaddr.size() && i < _listenAStr.size(); ++i) 
		if ((c = inaddr[i]) == _listenAStr[i])
			if (c == '#') return true;

	for(unsigned int i(0); i < inaddr.size() && i < _remoteAStr.size(); ++i) 
		if ((c = inaddr[i]) == _remoteAStr[i])
			if (c == '#') return true;

	return false;
}

namespace {
	const std::string _sCustomer("customer");
	const std::string _sWorking ("working");
	const std::string _sLinux   ("i686_linux");
	bool startsWith(const std::string &name, const std::string &prefix) {
		unsigned int max(prefix.size());
		if (name.size() < max) return false; // Cannot start with if smaller.
		for(unsigned int i(0); i < max; ++i)
			if (name[i] != prefix[i]) return false; // no match.
		return true; // Starts with full prefix to get here.
	}
	bool noiseRemains(const std::string &path, int i) {
		std::string dname;
		for(int e(path.size()); i < e; ++i) {
			dname = "";
			for(char c(0); i < e; ++i)
				if ((c = path[i]) != '/') dname += c;
				else break;

			if ((dname != _sCustomer) &&
				(dname != _sWorking) &&
				(!startsWith(dname,_sLinux)))
				return false;	// Not a noise dir, not compatible.
		}
		return true;
	}
}

bool ServerInfo::compatibleInstallDir(const std::string &rhspath) const
{
	int sep(0), i(0), max(rhspath.size()), lim(_installDir.size());
	if (lim > max) {
		max = lim;
		lim = rhspath.size();
	}
	for(char c(0); i < lim; ++i)
		if ((c = _installDir[i]) != rhspath[i]) break;
		else if (c == '/') sep = i;

	if (i   == max) return  true; // Full string match.
	if (sep ==   0) return false; // No seperator, no match.

	// Once mis-match found, remaining paths must be noise paths for both sides.
	if (!noiseRemains(rhspath,     sep+1)) return false;
	if (!noiseRemains(_installDir, sep+1)) return false;

	return true; // Must be compatible since other paths were noise.
}

bool ServerInfo::optMatchSessionId(unsigned int id) const
{
	return ((id == 0) || // Non defined id is an optional match
			(_sessionId == 0) ||
			((unsigned int)_sessionId == id));
}

bool ServerInfo::optMatchSessionName(const std::string &name) const
{
	return (name.empty() || // Non defined name is an optional match
			_sessionName.empty() ||
			(_sessionName == name));
}

bool ServerInfo::hasHigherServerPriority(const ServerInfo *top) const
{
    if (!top) return true;   // No top, we exist so are always higher.
    unsigned ourMode(getServerMode()); 
    unsigned xorMode(ourMode ^ top->getServerMode());
    int ourPri(ourMode & Cosmos::CapServer::PriorityMsk);
    int topPri(top->getServerMode() & Cosmos::CapServer::PriorityMsk); 

    // Rem lower priority is higher importance for the session server.
    if (xorMode & Cosmos::CapServer::RootMsk) return (ourMode & Cosmos::CapServer::RootMsk); // Set/keep root srv.
    if (ourMode & Cosmos::CapServer::RootMsk) return ourPri < topPri; // Set/keep lower priority version
    if (xorMode & Cosmos::CapServer::WrldMsk) return (ourMode & Cosmos::CapServer::WrldMsk); // Set/keep world srv.
    if (ourMode & Cosmos::CapServer::WrldMsk) return ourPri < topPri; // Set/keep lower priority version
    if (xorMode & Cosmos::CapServer::GrpMsk)  return (ourMode & Cosmos::CapServer::GrpMsk); // Set/keep group srv.
    if (ourMode & Cosmos::CapServer::GrpMsk)  return ourPri < topPri; // Set/keep lower priority version
    return false;
}

void PrivateData::_addToAreaServers(ServerInfo *srv) 
{
	// add server to areaServer table, by serverName and then for each area it supports.
	_areaServers[srv->getServerName()].push_back(srv);
	_processToken.insert(srv->getServerName()); // Add serverName to skip 1 level set.
	for(AreaNames::const_iterator nitr(srv->getAreaNames().begin()), 
			netr(srv->getAreaNames().end()); nitr != netr; ++nitr)
		_areaServers[*nitr].push_back(srv);

	// If we are a leader, add to these also.
	if (srv->getServerMode() & Cosmos::CapServer::BootSrv)    _areaServers[bootSrvKey].push_back(srv);
	if (srv->getServerMode() & Cosmos::CapServer::SessLeader) _areaServers[sessLdKey].push_back(srv);
}

ServerInfo *ServerInfo::addToAreaServers() {
    local()._addToAreaServers(this); // add ourself to areaServer table.
	return this;
}

Cosmos::CapArea::Pointer ServerInfo::newCap() const
{
    PrivateData &lcl(local());
	if (!_cap.valid() || !lcl._selfInfo)
		return Cosmos::CapArea::Pointer(); // Return an non-valid pointer.

	if (this == lcl._selfInfo) 
		return Cosmos::CapArea::rootArea("", "", true);

	return Cosmos::CapArea::rootArea("", _listenAStr, true);
}

bool ServerInfo::exists(bool mustExist) 
{
    PrivateData &lcl(local());
	Cosmos::Mutex::Lock lock(_capMu);
	if (_cap.valid()) return true;  // If cap is valid, we exist.
	if (!lcl._selfInfo) return false;

	if (this == lcl._selfInfo) {	// Pointer to self.
		_cap = Cosmos::CapArea::rootArea("", "", true);
		_cap->setAreaName(lcl._navCapPath.c_str());
	}
	else
		_cap = Cosmos::CapArea::rootArea(lcl._navCapPath.c_str(), _listenAStr, mustExist);

	if (!_cap.valid()) return false;
	// Set for alternate thread access so any thread can use this cap however it can only
	//  be used by one thread at a time.  It is this areas responsibility to assure this.
	_cap->setB(lcl.tAltThreadAccess, true);
	return true;
}

// Cap methods need to be used from a locked state to assure single thread access from this process.
//  Multiple sessions could be accessing our navigator at the same time.
bool ServerInfo::capReSync()
{
	if (!exists(true)) return false; // With valid cap, request all info in 1 transaction.
    if (Cosmos::CapArea::inShutdown()) return false;

    PrivateData &lcl(local());
	Cosmos::Mutex::Lock lock(_capMu);
	Cosmos::CapArea::RequestID rid_uid (_cap->requestI(lcl.tSrvUid.head()));  // Get server UserId
	Cosmos::CapArea::RequestID rid_pid (_cap->requestI(lcl.tSrvPid.head()));  // Get server ProcessId
	Cosmos::CapArea::RequestID rid_ppid(_cap->requestI(lcl.tSrvPPid.head())); // Get server ParentProcessId
	Cosmos::CapArea::RequestID rid_smod(_cap->requestI(lcl.tSrvMode.head())); // Get server Mode
	Cosmos::CapArea::RequestID rid_sid (_cap->requestI(lcl.tSrvSid.head()));  // Get server SessionId
	Cosmos::CapArea::RequestID rid_bprt(_cap->requestI(lcl.tSrvBPrt.head())); // Get server BaseCapPort
	Cosmos::CapArea::RequestID rid_bcnt(_cap->requestI(lcl.tBldCnt.head()));  // Get info build count
	Cosmos::CapArea::RequestID rid_sldr(_cap->requestI(lcl.tSrvSLdr.head())); // Get server SessionLeaderPort
	Cosmos::CapArea::RequestID rid_snam(_cap->requestS(lcl.tSrvSNm.head()));  // Get server SessionName
	Cosmos::CapArea::RequestID rid_pnam(_cap->requestS(lcl.tSrvName.head())); // Get server ProcessName
	Cosmos::CapArea::RequestID rid_idir(_cap->requestS(lcl.tSrvIDir.head())); // Get server InstallDir
	Cosmos::CapArea::RequestID rid_anms(_cap->requestSarray(lcl.tSrvArea.head(),0,0)); // Get served area names.

	int id;
	bool changed(false);
	_cap->retrieveI(rid_uid, id);
	if (id != (int) _userId) { 
		_userId = id;    changed = true; }

	_cap->retrieveI(rid_pid,  id);
	if (id != (int) _processId) { 
		_processId = id; changed = true; }

	_cap->retrieveI(rid_ppid, id);
	if (id != (int) _parentId) { 
		_parentId = id;  changed = true; }

	_cap->retrieveI(rid_smod, id);
	if (id != _serverMode) { 
		_serverMode = id;  changed = true; }

	_cap->retrieveI(rid_sid,  id);
	if (id != _sessionId) { 
		_sessionId = id; changed = true; }

	_cap->retrieveI(rid_bprt, id);
	if (id != _baseCapPort) { 
		_baseCapPort = id;  changed = true; }

	_cap->retrieveI(rid_bcnt, id);
	if (id != (int) _bldCount) { 
		_bldCount = id;  changed = true; }

	_cap->retrieveI(rid_sldr, id);
	if (id != _sessLdrPort) { 
		_sessLdrPort = id; changed = true; }

	std::string sval;
	_cap->retrieveS(rid_snam, sval);
	if (sval != _sessionName) { 
		_sessionName = sval; changed = true; }

	_cap->retrieveS(rid_pnam, sval);
	Cosmos::Token stok(sval.c_str());
	if (stok != *_serverName) { 
		_serverName = &Cosmos::KeyToken::get(stok, false); changed = true; }

	_cap->retrieveS(rid_idir, sval);
	if (sval != _installDir) { 
		_installDir = sval; changed = true; }

	AreaNames newList;
	Cosmos::ArrayOfString newNames;
	_cap->retrieveSarray(rid_anms,newNames);
	for(int i(0); i < newNames.size(); ++i) {
		const Cosmos::KeyToken &key(Cosmos::KeyToken::get(newNames[i].c_str(),false));
		newList.insert(key);
		if (_areaNames.insert(key).second)
			changed = true;
	}
	for(AreaNames::iterator itr(_areaNames.begin()); itr != _areaNames.end(); )
		if (newList.count(*itr) != 0) ++itr;
		else {
			AreaNames::iterator ctr(itr);
			itr++;
			_areaNames.erase(ctr);
			changed = true;
		}
	return changed;
}

bool ServerInfo::capPing()
{
	try {
		int uid;
		if (!exists(false)) return false;
		Cosmos::Mutex::Lock lock(_capMu);
		_cap->getI(local().tSrvUid.head(), uid);  // Get server UserId
		return true; // Must be alive to get here.
	}
	catch (std::exception&) {
	}
	catch (...) { // Ignore anything but cancelations.
		if (Cosmos::BaseAbort::CheckPoint()) // See if in a pthread_cancel flow.
			throw; // Doing anything other than to continue the throw will trigger a process abort.
	}
	Cosmos::BaseException::clearException();
	return false;
}

bool ServerInfo::capServerNames(const Cosmos::ConstArrayOfString &kwnNames, Cosmos::ArrayOfString &newNames)
{
	if (!_cap.valid()) return false;
	try {
		Cosmos::Mutex::Lock lock(_capMu);
        PrivateData &lcl(local());
		_cap->cacheSarray(lcl.tKnwnSrvs,0,kwnNames);
		_cap->getSarray(lcl.tKnwnSrvs,newNames,0,0);
		return true;
	}
	catch (std::exception&) {
	}
	catch (...) { // Ignore anything but cancelations.
		if (Cosmos::BaseAbort::CheckPoint()) // See if in a pthread_cancel flow.
			throw; // Doing anything other than to continue the throw will trigger a process abort.
	}
	Cosmos::BaseException::clearException();
	return false;
}

void ServerInfo::capSetSessionLeader(int port)
{
	if (!_cap.valid()) return; 
	try {
		Cosmos::Mutex::Lock lock(_capMu);
		_cap->setI(local().tSrvSLdr.head(), port); // Set server SessionLeader
		_sessLdrPort = port;
	}
	catch (std::exception&) {
	}
	catch (...) { // Ignore anything but cancelations.
		if (Cosmos::BaseAbort::CheckPoint()) // See if in a pthread_cancel flow.
			throw; // Doing anything other than to continue the throw will trigger a process abort.
	}
	Cosmos::BaseException::clearException();
}

void ServerInfo::capGoodbye(const std::string &selfAddr)
{
	if (!_cap.valid()) return; 
	try {
		Cosmos::Mutex::Lock lock(_capMu);
		_cap->setS(local().tGoodBye, selfAddr);
	}
	catch (std::exception&) {
	}
	catch (...) { // Ignore anything but cancelations.
		if (Cosmos::BaseAbort::CheckPoint()) // See if in a pthread_cancel flow.
			throw; // Doing anything other than to continue the throw will trigger a process abort.
	}
	Cosmos::BaseException::clearException(true);
}

//--------------------------------------------------------------------------------------------

