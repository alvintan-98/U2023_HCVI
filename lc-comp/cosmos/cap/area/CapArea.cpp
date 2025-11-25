/*************************************************************************\    
* (c) Copyright 2002-2009 LTX-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of LTX-Credence.  All use, disclosure, and/or   *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of LTX-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
#include "CapCommunicator.h"
#include "CapSocket.h"
#include "cosmlib/exception/Abort.h"
#include "cosmlib/file/FileUtil.h"
#include <exception>
#include <future>
#include <optional>
#include <vector>
#include <string>
#include <memory>
#include <atomic>
#include "cosmlib/process/ProcessInfo.h"
#include "cosmlib/thread_support/ThreadTagger.h"
#include "cosmlib/numeric/EngValue.h"
#include "cosmlib/string_util/EnvAccess.h"

#include <arpa/inet.h>
#include <netdb.h>
#include <climits> // For compatibility with GCC 4.3 and higher (Centos 6)
#include <unistd.h>
#include <fcntl.h>
#define getErrNum() errno

//-----------------------------------------------------------------------------
using namespace LTXC;
using Cosmos::CapArea;

//-------------------------------------------------------------------------------------------
namespace {
	std::atomic<bool> _inShutdown(false); // BSS space, always valid until Code space goes away.

    void _processShutdown() {
        bool wasInShutdown = _inShutdown.exchange(true);
        if (!wasInShutdown) 
            Cosmos::ErrorData::markTraceItem("CapShutdown",0);
    }
    bool _isInShutdown() {
        return _inShutdown;
    }

	class StaticCleanup {
	public:
		StaticCleanup() {}

		~StaticCleanup() {
            _processShutdown();
		}
	};
	StaticCleanup _cleaner;

	//--------------------------------------------------------
	class KnownServer {
		const Cosmos::Token *_token;
		bool         _skipTok;
		std::string  _svrAddr;
	public:
		KnownServer(const Cosmos::Token &t):
			_token(&t), _skipTok(false) {
		}
		KnownServer(const Cosmos::KeyToken &key, bool skp, const std::string &addr):
			_token(&key), _skipTok(skp), _svrAddr(addr) {
		}
		KnownServer(const KnownServer &rhs):
			_token(rhs._token), _skipTok(rhs._skipTok), _svrAddr(rhs._svrAddr) {
		}
		~KnownServer() {
		}

		KnownServer &operator=(const KnownServer &rhs){
			if (&rhs != this) {
				_token   = rhs._token;
				_skipTok = rhs._skipTok;
				_svrAddr = rhs._svrAddr;
			}
			return *this;
		}

		bool operator<(const KnownServer &rhs) const { return *_token < *rhs._token; }
		bool                  empty() const { return _svrAddr.empty(); }
		const Cosmos::Token  &token() const { return *_token; }
		const std::string     &addr() const { return _svrAddr; }
		bool                skipTok() const { return _skipTok; }
	};
	//--------------------------------------------------------

	class ConnectionManager {
		Cosmos::Mutex _mutex;
		char _localHost[HOST_NAME_MAX];

		const KnownServer _nullSvr;

		const int _procSessLeader;
		const int _procBasePortId;
		int _defaultPort;

		Cosmos::Token    _localProcessName;
		CapArea::Pointer _localWorker;

		typedef Cosmos::ManagedObjectMap<std::string, Cosmos::CapCommunicator::Socket> SockMap;
		SockMap _sockMap;

		typedef std::set<KnownServer> KnownServerSet;
		KnownServerSet _knownServers;

		CapArea::Pointer _rootNavigator;

        const Cosmos::KeyToken &_forceLocal;

	public:
		ConnectionManager(): 
			_mutex(__FILE__), 
			_nullSvr(Cosmos::Token::emptyToken()),
			_procSessLeader(Cosmos::EnvAccess::getInt("COSMOS_CAPSESSLEADER")),
			_procBasePortId(Cosmos::EnvAccess::getInt("COSMOS_CAPPORT")),
            _forceLocal(Cosmos::KeyToken::get("LocalOnly", true)) {

			_defaultPort = (_procSessLeader?_procSessLeader:_procBasePortId);
			if (_defaultPort <= 0)
				_defaultPort = 6620; // Default port#, something above 5000. 6620 is the ASAP:HAT listen port.

			memset(_localHost, 0, sizeof(_localHost));
			gethostname(_localHost, sizeof(_localHost));
		}

		~ConnectionManager() {
		}

		Cosmos::Mutex                   &mutex() { return _mutex; }
		Cosmos::CapArea::Pointer  &localWorker() { return _localWorker; }
		const Cosmos::Token  &localProcessName() { return _localProcessName; }
		const Cosmos::Token        &forceLocal() { return _forceLocal; }

		bool inShutdown(bool mustExist) {
			COSMOS_ABORT_CHECK("CapArea::ConnectionManager", "shutdown check");
			if (!_isInShutdown()) return false;
			if (!mustExist)   return true;

			COSMOS_THROW(Cosmos::RuntimeError, "CapArea::rootArea() Process in shutdown", 
						 "area request terminated");
		}
		
		Cosmos::CapCommunicator* getNewCap(const std::string &capAddr, bool mustExist, const Cosmos::Token &areaTok) {
			
			if (inShutdown(mustExist)) return 0;

			std::string hname;
			int hport(0);
			if (!capAddr.empty()) {  // CapAddr = HostName#PortNum
				size_t i(capAddr.find('#'));
				if (i == std::string::npos)
					hname = capAddr; // HostName only, no port#.
				else {
					if (i > 0) 	// Extract HostName part.
						hname = capAddr.substr(0,i);
					if (i+1 < capAddr.size())
						hport = atoi(capAddr.substr(i+1,capAddr.size()-(i+1)).c_str());
				}
			}

			std::vector<int> portsToTry;
			int scanPort(0);
			if (hname.empty()) hname = _localHost;
			if (hport <= 0) {
				hport = _defaultPort;
				for(int it = 0; it < 10; ++it)
					portsToTry.push_back(_defaultPort + it);
			} else {
				portsToTry.push_back(hport);
			}

			std::string sockName = CapArea::constructAddress(hname, hport);

			//------------------------------------------------------
			// See if we already have a connection.
			{
				Cosmos::CapCommunicator::SocketPtr sock(_sockMap[sockName]);
				if (sock.valid()) {
					try {
						if (sock->isAlive())
							return new Cosmos::CapCommunicator(sock, 0, areaTok);	// Only return if socket is alive.
					}
					catch (std::exception&) {
					}
					catch (...) { // Ignore anything but cancelations.
					    if (Cosmos::BaseAbort::CheckPoint()) // See if in a pthread_cancel flow.
					        throw; // Doing anything other than to continue the throw will trigger a process abort.
					}
					Cosmos::BaseException::clearException();

					_sockMap.insert(sockName,0); // Disconnect / delete when all communicators go away.
				}
			}

			//------------------------------------------------------
			// Need to create a new connection.

			using namespace std::chrono_literals;

			auto portsData = Cosmos::CapSocket::TryCapPorts(hname, portsToTry, 1s);
			auto bestCapSocket = Cosmos::CapSocket::FindBestCapSocket(portsData.open);
			if (!mustExist && !bestCapSocket)
				return 0;

			if (!bestCapSocket)
			{
				// Rethrow the first exception we saw
				for(auto & failedPort : portsData.failed)
				{
					if (failedPort.exception)
						std::rethrow_exception(failedPort.exception);
				}

				COSMOS_THROW(Cosmos::RuntimeError, "CapArea::getNewCap() Socket error",
					("No valid CAP socket found " + hname + ":" + std::to_string(hport) + " .. " + std::to_string(scanPort?:hport)));
			}

			auto & bestCapSocketVal = *bestCapSocket;
			// Claim ownership of this socket
			int chosenPort = bestCapSocketVal.port;
			auto capSocket = std::move(bestCapSocketVal.socket);

			sockName = CapArea::constructAddress(hname, chosenPort);
			_sockMap.insert(sockName, capSocket);

			try { // Connect to the socket with token.
				return new Cosmos::CapCommunicator(capSocket, 0, areaTok);
			}
			catch (std::exception &ex) {
				if (mustExist) throw ex; // Continue exception.
			}
			catch (...) { // Ignore anything but cancelations.
				if (mustExist || Cosmos::BaseAbort::CheckPoint())
				throw;
			}
			Cosmos::BaseException::clearException();
			return 0;
		}

		std::vector<std::pair<int, CapArea::Pointer>> getNewCaps(const std::string &capAddr, std::vector<int> const& ports, const Cosmos::Token &areaTok)
		{
			std::vector<std::pair<int, CapArea::Pointer>> ret;

			using namespace std::chrono_literals;
			auto triedPorts = Cosmos::CapSocket::TryCapPorts(capAddr, ports, 1s);

			// Iterate the ports that we found open and valid
			// We'll see if there is already a socket being tracked for this port, and if so, reuse it
			// Otherwise, we'll store these sockets in the socket map
			for(auto & triedPort : triedPorts.open)
			{
				std::string sockName = CapArea::constructAddress(capAddr, triedPort.port);

				Cosmos::CapCommunicator::SocketPtr sock(_sockMap[sockName]);
				// If we already have a socket, reuse it and let the other one close
				if (sock.valid())
				{
					try
					{
						if (sock->isAlive())
						{
							triedPort.socket = sock;
							continue;
						}
					}
					catch (std::exception&) {
					}
					catch (...) { // Ignore anything but cancelations.
					    if (Cosmos::BaseAbort::CheckPoint()) // See if in a pthread_cancel flow.
					        throw; // Doing anything other than to continue the throw will trigger a process abort.
					}
					Cosmos::BaseException::clearException();
				}
				
				// Track the socket
				_sockMap.insert(sockName, triedPort.socket);
			}

			for(auto & triedPort : triedPorts.open)
			{
				try { // Connect to the socket with token.
					ret.emplace_back(triedPort.port, new Cosmos::CapCommunicator(triedPort.socket, 0, areaTok));
				}
				catch (std::exception &ex) {
				}
				catch (...) { // Ignore anything but cancelations.
					if (Cosmos::BaseAbort::CheckPoint())
					throw;
				}
				Cosmos::BaseException::clearException();
			}

			return ret;
		}

		const KnownServer &knownServers(const KnownServer &idx) {
			const KnownServerSet::const_iterator itr(_knownServers.find(idx));
			if (itr != _knownServers.end()) return *itr;
			return _nullSvr;
		}
		void eraseServer(const KnownServer &idx) {
			_knownServers.erase(idx);
		}
		void addServer(const Cosmos::Token &t, bool skipt, const std::string &addr) {
			_knownServers.insert(KnownServer(Cosmos::KeyToken::get(t,false), skipt, addr));
		}

		Cosmos::CapArea::Pointer rootNavigator(bool mustExist) {
			if (!_rootNavigator.valid()) { // One time setup per process for root Navigator.
				_rootNavigator  = getNewCap("", mustExist, "RootNavigator");
				if (!_rootNavigator.valid()) return 0;
				if (_procBasePortId) _rootNavigator->cacheI("BasePortId", _procBasePortId);
				_rootNavigator->cacheI("UserId",     Cosmos::ProcessInfo::getUserId());
				if (Cosmos::FileUtil::getSessionId())
					_rootNavigator->cacheI("SessionId",  Cosmos::FileUtil::getSessionId());
				if (!Cosmos::FileUtil::getSessionName().empty())
					_rootNavigator->cacheS("SessionName",Cosmos::FileUtil::getSessionName());
				_rootNavigator->cacheS("InstallDir", Cosmos::FileUtil::getArchPath());
			}
			return _rootNavigator;
		}

		void registerRoot(CapArea::Pointer newRoot) { 
			Cosmos::Mutex::Lock lock(_mutex);
			_localProcessName = Cosmos::KeyToken::get(Cosmos::ProcessInfo::getProcessName().c_str(), false);
			_localWorker    = newRoot;
			_localWorker->incRefCount(); // Set so it is not destroyed.
		}

		static ConnectionManager &get() {
			static ConnectionManager *self(new ConnectionManager()); // Compiler assures first time thread safe creation.
			return *self;
		}

	private:
		ConnectionManager(const ConnectionManager&);
		ConnectionManager &operator=(const ConnectionManager&);
	};
	
	class StaticInit_CA {
	public:
		StaticInit_CA() {}
		~StaticInit_CA() {
            _processShutdown();
		}
	};
	StaticInit_CA assureShutDown; // Static init(destruction assures flag is set.

    class TagTimeit {
        Cosmos::CpuTickTime _stag;
        Cosmos::ThreadTagger _tagit;
        std::stringstream    _sstr;

    public:
        TagTimeit() { }
        ~TagTimeit() {
            if (_tagit) {
                Cosmos::CpuTickTime etag; 
                _tagit<<_sstr.str();
                if (std::uncaught_exceptions())
                    _tagit<<" **InException**";
                _tagit<<", Time="<<Cosmos::SecondsValue(etag.time(_stag))
                      <<std::endl;
            }
        }
        operator bool() const { return _tagit; }
        std::ostream &ostr() { return _sstr; }
    };
}

//-------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------
CapArea::CapArea()
{
}

CapArea::~CapArea()
{
}

std::string CapArea::constructAddress(const std::string &hostAddr, int listenPort)
{
	std::stringstream aStr;
	aStr<<hostAddr;
	if (listenPort > 0) aStr<<"#"<<listenPort;
	return aStr.str();
}

CapArea::Pointer CapArea::rootArea(const Cosmos::Token &t, const std::string &capAddr, bool mustExist)
{
    TagTimeit ttag;
    if (ttag) ttag.ostr()<<"CapArea::rootArea("<<t.c_str()<<","<<capAddr<<","<<mustExist<<"):";
    
	ConnectionManager &mgr(ConnectionManager::get());
	if (mgr.inShutdown(mustExist)) return 0;

	Mutex::Lock lock(mgr.mutex());

	if (t.empty() ? (mgr.localWorker().valid() && capAddr.empty())
        : (t == mgr.localProcessName() || t == mgr.forceLocal())) {

        if (mgr.localWorker().valid()) {
            try { // Connect to worker with token.
                Cosmos::Token nt(t);
                nt.next(); // Skip over process ID (noop if empty).
                if (ttag) ttag.ostr()<<" using localWorker";
                return mgr.localWorker()->newWorker(nt);
            }
            catch (std::exception &ex) {
                if (mustExist) throw ex; // Continue exception.
            }
            catch (...) { // Ignore anything but cancelations.
                if (mustExist || Cosmos::BaseAbort::CheckPoint())
                    throw;
            }
            Cosmos::BaseException::clearException();
        }
        if (!mustExist) 
            return 0;

        std::stringstream detail;
        detail << "Local CAP server does not exist. Process="<<mgr.localProcessName()
               << "Token="<<t;
        COSMOS_THROW(Cosmos::RuntimeError, "CapArea::rootArea() No local server", detail.str());
    }

	if (capAddr.empty() && !t.empty()) {// If given a path but not explicit capAddr.

		const KnownServer &svr(mgr.knownServers(t)); // Re-use known server address.
		if (!svr.empty()) {
			Cosmos::Token nt(t);
			if (svr.skipTok()) nt.next(); // Skip over process ID (noop if empty).
			try { // Try to create connection to server.
				CapArea *capArea(mgr.getNewCap(svr.addr(), true, nt));
				if (ttag) ttag.ostr()<<"reusing server:"<<svr.token().str()
                                     <<", addr:"<<svr.addr()<<", area="<<nt.str();
				return capArea;
			}
			catch (std::exception&) {
			}
			catch (...) { // Ignore anything but cancelations.
			    if (Cosmos::BaseAbort::CheckPoint()) // See if in a pthread_cancel flow.
			        throw; // Doing anything other than to continue the throw will trigger a process abort.
			}
            Cosmos::BaseException::clearException();
            mgr.eraseServer(t); // Bad connection, erase it.
            if (mgr.inShutdown(mustExist)) return 0;
		}

		CapArea::Pointer nav(mgr.rootNavigator(mustExist));
		if (!nav.valid()) return 0;

		for(int tryCount(0); tryCount<2; ++tryCount) {
            if (mgr.inShutdown(mustExist)) return 0;
			nav->cacheS("RootArea", t.c_str());
			RequestID sid = nav->requestS("FindServer");
			RequestID rid = nav->requestS("RemainArea");
			std::string svrAddr;
			std::string remArea;
			nav->retrieveS(sid, svrAddr);
			nav->retrieveS(rid, remArea);
			if (!svrAddr.empty()) {
				Cosmos::Token aTok(remArea.c_str());
				try { // Try to create connection to server.
					CapArea *capArea(mgr.getNewCap(svrAddr, true, aTok));
					mgr.addServer(t, aTok!=t, svrAddr); // Good connect, add to known server list.
                    if (ttag) ttag.ostr()<<"created server:"<<svr.token().str()
                                         <<", skip="<<svr.skipTok()<<", addr:"<<svr.addr();
					return capArea;
				}
				catch (std::exception&) {
				}
				catch (...) { // Ignore anything but cancelations.
				    if (Cosmos::BaseAbort::CheckPoint()) // See if in a pthread_cancel flow.
				        throw; // Doing anything other than to continue the throw will trigger a process abort.
				}
                Cosmos::BaseException::clearException();
			}
            if (mgr.inShutdown(mustExist)) return 0;
			if (tryCount < 2) // On first retry Resync navigator, it provided a bad server.
				nav->invoke("Resync");
		}
	}
    if (ttag) ttag.ostr()<<" using mgr.getNewCap";
    return mgr.getNewCap(capAddr, mustExist, t);
}

std::vector<std::pair<int, CapArea::Pointer>> CapArea::rootAreas(const Token& t, const std::string &capAddr, std::vector<int> const& ports)
{
    TagTimeit ttag;
    if (ttag) ttag.ostr()<<"CapArea::rootAreas("<<t.c_str()<<","<<capAddr<<"):";

	ConnectionManager &mgr(ConnectionManager::get());
	if (mgr.inShutdown(false)) return {};

	Mutex::Lock lock(mgr.mutex());
	return mgr.getNewCaps(capAddr, ports, t);
}


void CapArea::registerRootArea(CapArea::Pointer newRoot)
{
	if (!newRoot.valid())
		COSMOS_THROW(RuntimeError, "CapArea::registerRootArea() invalid area provided", "");
	if (!newRoot->newWorker("").valid()) // Try to create a temporary worker.
		COSMOS_THROW(RuntimeError, "CapArea::registerRootArea() non-worker area provided", "");

	ConnectionManager::get().registerRoot(newRoot);
}

void CapArea::processInShutdown()
{
    _processShutdown();
}

bool CapArea::inShutdown()
{
	return Cosmos::BaseAbort::CheckPoint() || _isInShutdown();
}

//-------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------
CapArea::TransactionData::~TransactionData()
{
	switch (_state) {
	case SingleBA: // BitArray and ArrayInt share pointer.
	case ArrayI:   delete[] _theData.arr.ptrAI;  break;
	case ArrayLL:  delete[] _theData.arr.ptrALL; break;
	case ArrayD:   delete[] _theData.arr.ptrAD;  break;
	case ArrayB:   delete[] _theData.arr.ptrAB;  break;
	case ArrayO:   delete[] _theData.arr.ptrAO;  break;
	case ArrayS:   delete[] _theData.arr.ptrAS;  break;
	case ArrayBA:  delete[] _theData.arr.ptrABA; break;
	default: break;
	}
	clearOwnership();
}

CapArea::TransactionData::TransactionData():
	_state(Empty)
{
	_theData.valLL = 0;
}

//------------------------------------------------------------------
namespace {
	template <class T> T *makeNewArray(const T *src, int size) {
		T *dest(new T[size]);
		for (int i = 0; i < size; ++i)
			dest[i] = src[i];
		return dest;
	}
}

void CapArea::TransactionData::copy(const CapArea::TransactionData &rhs)
{
	if (&rhs == this) return;

	switch (_state) { // Delete prior data.
	case SingleBA: // BitArray and ArrayInt share pointer.
	case ArrayI:   delete[] _theData.arr.ptrAI;  break;
	case ArrayLL:  delete[] _theData.arr.ptrALL; break;
	case ArrayD:   delete[] _theData.arr.ptrAD;  break;
	case ArrayB:   delete[] _theData.arr.ptrAB;  break;
	case ArrayO:   delete[] _theData.arr.ptrAO;  break;
	case ArrayS:   delete[] _theData.arr.ptrAS;  break;
	case ArrayBA:  delete[] _theData.arr.ptrABA; break;
	default: break;
	}

	_theData = rhs._theData; 
	_valS    = rhs._valS; 
	_state   = rhs._state;
	if (_state < SingleBA) return;
	
	int size(rhs._theData.arr.size);
	if (_state == SingleBA) {
		// For BA, size is numBits, keep in struct for correct BitArray 
		//  update, but get real word size for reading data.
		size += std::numeric_limits<unsigned int>::digits -1;
		size /= std::numeric_limits<unsigned int>::digits;
	}
	switch (_state) {
	case SingleBA: // BitArray and ArrayInt share pointer.
	case ArrayI:   _theData.arr.ptrAI  = makeNewArray(rhs._theData.arr.ptrAI,  size);  break;
	case ArrayLL:  _theData.arr.ptrALL = makeNewArray(rhs._theData.arr.ptrALL, size);  break;
	case ArrayD:   _theData.arr.ptrAD  = makeNewArray(rhs._theData.arr.ptrAD,  size);  break;
	case ArrayB:   _theData.arr.ptrAB  = makeNewArray(rhs._theData.arr.ptrAB,  size);  break;
	case ArrayO:   _theData.arr.ptrAO  = makeNewArray(rhs._theData.arr.ptrAO,  size);  break;
	case ArrayS:   _theData.arr.ptrAS  = makeNewArray(rhs._theData.arr.ptrAS,  size);  break;
	case ArrayBA:  _theData.arr.ptrABA = makeNewArray(rhs._theData.arr.ptrABA, size);  break;
	default: break;
	}
}

void CapArea::TransactionData::take(CapArea::TransactionData &rhs)
{
	if (&rhs == this) return;
	_theData = rhs._theData;
	_state   = rhs._state;
	rhs.clearOwnership(); // We have taken full ownership of the rhs data.
}

void CapArea::TransactionData::clearOwnership() 
{
	_theData.valLL = 0;
	_state = Empty;
}

//-------------------------------------------------------------------------------------------
const char* CapArea::TransactionData::stateName(int stt) const
{
	switch (stt) {
	case SingleI:  return "I value";
	case SingleLL: return "LL value";
	case SingleD:  return "D value";
	case SingleB:  return "B value";
	case SingleO:  return "O value";
	case SingleS:  return "S value";
	case SingleBA: return "BA value";
	case ArrayI:   return "I array";
	case ArrayLL:  return "LL array";
	case ArrayD:   return "D array";
	case ArrayB:   return "B array";
	case ArrayO:   return "O array";
	case ArrayS:   return "S array";
	case ArrayBA:  return "BA array";
	default:       return "empty";
	}
}

void CapArea::TransactionData::handleError(int stt) const
{
	std::stringstream err;
	err<<"Requested: ["<<stt<<"]:"<<stateName(stt);
	if (_state == Empty)
		COSMOS_THROW(RuntimeError, "ResultData result already consumed", err.str());

	err<<", contains: ["<<_state<<"]:"<<stateName(_state);
	COSMOS_THROW(ValueSyntax, "ResultData invalid type request", err.str());
}

//-------------------------------------------------------------------------------------------
// Const value accessor methods.
int CapArea::TransactionData::valI() const {
	if (_state != SingleI) handleError(SingleI);
	return _theData.valI;
}
Cosmos::long64 CapArea::TransactionData::valLL() const {
	if (_state != SingleLL) handleError(SingleLL);
	return _theData.valLL;
}
double CapArea::TransactionData::valD() const {
	if (_state != SingleD) handleError(SingleD);
	return _theData.valD;
}
bool CapArea::TransactionData::valB() const {
	if (_state != SingleB) handleError(SingleB);
	return _theData.valB;
}
unsigned char CapArea::TransactionData::valO() const {
	if (_state != SingleO) handleError(SingleO);
	return _theData.valO;
}
const std::string &CapArea::TransactionData::valS() const {
	if (_state != SingleS) handleError(SingleS);
	return _valS;
}

//-------------------------------------------------------------------------------------------
// Const array accessor methods, usage in the various interface calls.
Cosmos::ConstBitArray CapArea::TransactionData::valBA() const {
	if (_state != SingleBA) handleError(SingleBA);
	// return an array referencing our data without ownership
	return ConstBitArray(_theData.arr.ptrAI, _theData.arr.size, false);
}

Cosmos::ConstArrayOfInt CapArea::TransactionData::valIarray() const {
	if (_state != ArrayI) handleError(ArrayI);
	// return an array referencing our data without ownership
	return ConstArrayOfInt(_theData.arr.ptrAI, _theData.arr.size, false);
}

Cosmos::ConstArrayOfLongLong CapArea::TransactionData::valLLarray() const {
	if (_state != ArrayLL) handleError(ArrayLL);
	// return an array referencing our data without ownership
	return ConstArrayOfLongLong(_theData.arr.ptrALL, _theData.arr.size, false);
}

Cosmos::ConstArrayOfDouble CapArea::TransactionData::valDarray() const {
	if (_state != ArrayD) handleError(ArrayD);
	// return an array referencing our data without ownership
	return ConstArrayOfDouble(_theData.arr.ptrAD, _theData.arr.size, false);
}

Cosmos::ConstArrayOfBool CapArea::TransactionData::valBarray() const {
	if (_state != ArrayB) handleError(ArrayB);
	// return an array referencing our data without ownership
	return ConstArrayOfBool(_theData.arr.ptrAB, _theData.arr.size, false);
}

Cosmos::ConstArrayOfOctet CapArea::TransactionData::valOarray() const {
	if (_state != ArrayO) handleError(ArrayO);
	// return an array referencing our data without ownership
	return ConstArrayOfOctet(_theData.arr.ptrAO, _theData.arr.size, false);
}

Cosmos::ConstArrayOfString CapArea::TransactionData::valSarray() const {
	if (_state != ArrayS) handleError(ArrayS);
	// return an array referencing our data without ownership
	return ConstArrayOfString(_theData.arr.ptrAS, _theData.arr.size, false);
}

Cosmos::ConstArrayOfBitArray CapArea::TransactionData::valBAarray() const {
	if (_state != ArrayBA) handleError(ArrayBA);
	// return an array referencing our data without ownership
	return ConstArrayOfBitArray((ConstBitArray*)_theData.arr.ptrABA, _theData.arr.size, false);
}

//-------------------------------------------------------------------------------------------
// Ownership transfer methods.
void CapArea::TransactionData::takeI(int &val) {
	val = valI();
	_state = Empty;
}
void CapArea::TransactionData::takeLL(Cosmos::long64 &val) {
	val = valLL();
	_state = Empty;
}
void CapArea::TransactionData::takeD(double &val) {
	val = valD();
	_state = Empty;
}
void CapArea::TransactionData::takeB(bool &val) {
	val = valB();
	_state = Empty;
}
void CapArea::TransactionData::takeO(unsigned char &val) {
	val = valO();
	_state = Empty;
}
void CapArea::TransactionData::takeS(std::string &val) {
	// For std::string we cannot pass buffer ownership so we must release it.
	val = valS();
	_state = Empty; 
	_valS.clear(); // Done with buffer release it.
}

void CapArea::TransactionData::takeBA(Cosmos::BitArray &val) {
	if (_state != SingleBA) handleError(SingleBA);
	// Pass ownership of buffer over.
	val.setBuffer(_theData.arr.ptrAI, _theData.arr.size, true);
	_state = Empty;
}

void CapArea::TransactionData::takeIarray(Cosmos::ArrayOfInt &val) {
	if (_state != ArrayI) handleError(ArrayI);
	// Pass ownership of buffer over.
	val.setBuffer(_theData.arr.ptrAI, _theData.arr.size, true);
	_state = Empty;
}

void CapArea::TransactionData::takeLLarray(Cosmos::ArrayOfLongLong &val) {
	if (_state != ArrayLL) handleError(ArrayLL);
	// Pass ownership of buffer over.
	val.setBuffer(_theData.arr.ptrALL, _theData.arr.size, true);
	_state = Empty;
}

void CapArea::TransactionData::takeDarray(Cosmos::ArrayOfDouble &val) {
	if (_state != ArrayD) handleError(ArrayD);
	// Pass ownership of buffer over.
	val.setBuffer(_theData.arr.ptrAD, _theData.arr.size, true);
	_state = Empty;
}

void CapArea::TransactionData::takeBarray(Cosmos::ArrayOfBool &val) {
	if (_state != ArrayB) handleError(ArrayB);
	// Pass ownership of buffer over.
	val.setBuffer(_theData.arr.ptrAB, _theData.arr.size, true);
	_state = Empty;
}

void CapArea::TransactionData::takeOarray(Cosmos::ArrayOfOctet &val) {
	if (_state != ArrayO) handleError(ArrayO);
	// Pass ownership of buffer over.
	val.setBuffer(_theData.arr.ptrAO, _theData.arr.size, true);
	_state = Empty;
}

void CapArea::TransactionData::takeSarray(Cosmos::ArrayOfString &val) {
	if (_state != ArrayS) handleError(ArrayS);
	// Pass ownership of buffer over.
	val.setBuffer(_theData.arr.ptrAS, _theData.arr.size, true);
	_state = Empty;
}

void CapArea::TransactionData::takeBAarray(Cosmos::ArrayOfBitArray &val) {
	if (_state != ArrayBA) handleError(ArrayBA);
	// Pass ownership of buffer over.
	val.setBuffer(_theData.arr.ptrABA, _theData.arr.size, true);
	_state = Empty;
}

//-------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------
