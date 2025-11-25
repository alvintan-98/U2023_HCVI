/*************************************************************************\    
* (c) Copyright 2023-2023 Cohu Inc, unpublished work.                     *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Cohu.  All use, disclosure, and/or           *
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Cohu.  All Rights Reserved.                                        *
\*************************************************************************/    
#include "SysMutex.h" // First include to assure can compile standalone.
#include "RootNavigator.h"
#include "cap/worker/driver/CapFactory.h"
#include "cap/worker/driver/CapDriverCapability.h"
#include "cosmlib/numeric/EngValue.h"
#include "cosmlib/process/ProcessInfo.h"
#include "cosmlib/string_util/EnvAccess.h"
#include "cosmlib/thread_support/ThreadedCOut.h"
#include "cosmlib/thread_support/ThreadTagger.h"
#include "cosmlib/time/CpuTickTime.h"

using namespace LTXC;
using Cosmos::SysMutex;

namespace {
    struct SERegionInfo {
        std::set<std::string> waitingIds;
        std::string           execId;
    };

    class SM_Root {
        Cosmos::Mutex _mu;
        Cosmos::Mutex::WakeupCondition _wakeFlag;
        std::set<std::string> _knownProcIds;
        std::map<std::string, std::set<std::string> > _knownHandles; // Element is known processId for each handle.
        std::map<std::string,std::string> _lockedHandles; // This is the system Locked items.
        std::set<std::string> _knownSERegions;        
        std::map<std::string, SERegionInfo> _activeSERegions;
        Cosmos::CpuTickTime _lastTag;
        int _numExpectedPlayers;
        bool _debug;
        Cosmos::ThreadTagger _tagit;
        
        SM_Root(): _numExpectedPlayers(0),
                   _debug(Cosmos::EnvAccess::getInt("COSMOS_SYSMUTEX_DEBUG",0)) {
            if (_tagit) _debug = true;
        }
        ~SM_Root() {}

        void _unlockHandle(const std::string &name, const std::string &id) {
            _lockedHandles.erase(name);
            _wakeFlag.broadcast(); // Every waiting thread will wake up and check status / timeout.
        }
    public:
        static SM_Root &get() {
            static SM_Root *self(new SM_Root()); // Compiler assure thread-safe instantiation.
            return *self;
        }
        bool debug() const { return _debug; }
        std::vector<std::string> knownProcIds() {
            std::vector<std::string> nlist;
            Cosmos::Mutex::Lock lock(_mu);
            for(auto const &nm : _knownProcIds)
                nlist.push_back(nm);
            return nlist;
        }
        std::vector<std::string> knownHandles() {
            std::vector<std::string> nlist;
            Cosmos::Mutex::Lock lock(_mu);
            for(auto const &elem : _knownHandles)
                nlist.push_back(elem.first);
            return nlist;
        }
        std::vector<std::string> knownSERegions() {            
            std::vector<std::string> nlist;
            Cosmos::Mutex::Lock lock(_mu);
            for(auto const &nm : _knownSERegions)
                nlist.push_back(nm);
            return nlist;
        }
        std::vector<std::string> lockedHandles() {            
            std::vector<std::string> nlist;
            Cosmos::Mutex::Lock lock(_mu);
            for(auto const &item : _lockedHandles) {
                nlist.push_back(item.first);
                nlist.back() += ".LockedBy:";
                nlist.back() += item.second;
            }
            return nlist;
        }

        void accumSeInfo(const std::string &regionName, const SERegionInfo &seReg, std::vector<std::string> &nlist) {
            nlist.push_back("SERegion="+regionName);
            nlist.back()+=",expectedIds="+std::to_string(_numExpectedPlayers)+",knownIds="+std::to_string(_knownProcIds.size());
            nlist.push_back("_waitingProcessIds=");            
            nlist.back()+=std::to_string(seReg.waitingIds.size());
            for(auto const &str : seReg.waitingIds) nlist.back()+=","+str;
            nlist.push_back("_execId=");
            if (!seReg.execId.empty()) nlist.back() += seReg.execId;
            else nlist.back() += "**waiting**";
        }
        std::vector<std::string> getSEStateInfo(const std::string &seR) { 
            std::vector<std::string> nlist;
            Cosmos::Mutex::Lock lock(_mu);
            if (seR.empty()) 
                for(auto const &elem : _activeSERegions)
                    accumSeInfo(elem.first, elem.second, nlist);
            else {
                auto fitr(_activeSERegions.find(seR));
                if (fitr != _activeSERegions.end())
                    accumSeInfo(fitr->first, fitr->second, nlist);                    
            }
            return nlist;
        }

        void setNumPlayers(int val) {
            Cosmos::Mutex::Lock lock(_mu);
            _numExpectedPlayers = val;
            if (_debug)
                outputTimeMark()<<" numExpectedPlayers= "<<val<<std::endl;
        }
        void createHandle(const std::string &name, const std::string &id) {
            Cosmos::Mutex::Lock lock(_mu);
            bool newFlg(_knownProcIds.emplace(id).second);
            auto elem(_knownHandles.emplace(name,std::set<std::string>()));
            newFlg |= elem.second;
            newFlg |= elem.first->second.emplace(id).second; // Add id to know processes for this SysMutex handle
            if (newFlg && _debug)
                outputTimeMark()<<id<<" "<<name<<" created handle"
                                <<", handleProcIds="<<elem.first->second.size()
                                <<", knownProcIds="<<_knownProcIds.size()
                                <<", knownHandles="<<_knownHandles.size()
                                <<std::endl;
        }
        bool setHandle(const std::string &name, bool lockit, const std::string &id, double pingTime=2) {
            Cosmos::Mutex::Lock lock(_mu);
            bool locked(false);
            if (lockit) {
                bool firstLog(false);
                Cosmos::MicroSecDelay pingTout(pingTime*1e6);
                while(_lockedHandles.count(name) && (!pingTout.isDone())) {
                    if (_debug) {
                        if (!firstLog)
                            outputTimeMark()<<id<<" "<<name<<" lock request waiting: pingTime="<<pingTime<<std::endl;
                        firstLog = true;
                    }
                    Cosmos::MicroSecDelay tDly(20000);
                    _wakeFlag.wait(_mu, tDly);
                }
                if (!_lockedHandles.count(name)) {
                    _lockedHandles.emplace(name,id); // Lock handle for new owner.
                    locked = true;
                }
            }
            else
                _unlockHandle(name, id);

            if (_debug) {
                if (lockit) {
                    if (locked)
                        outputTimeMark()<<id<<" "<<name<<" locked."<<std::endl;
                    else 
                        outputTimeMark()<<id<<" "<<name<<" lock request ping."<<std::endl;
                }
                else
                    outputTimeMark()<<id<<" "<<name<<" unlocked"<<std::endl;
            }
            return locked;
        }

        bool getSERegion(const std::string &name, const std::string &regionName, const std::string &id) {
            // This caller has the lock for this sysMutex handle.
            //  We need to wait for all active processes to reach this point.
            //    We hold this process here and release the lock to allow the next process/thread to reach this point.
            //  Once all processes have reached this point,
            //    the last one to get here will keep the lock and will be assigned for Single Execution.
            //  Once it releases the SERegion and the Lock
            //    The remainig process/threads will continue as the each recieves the lock.
            Cosmos::Mutex::Lock lock(_mu);
            _knownSERegions.emplace(regionName);
            SERegionInfo &regInfo(_activeSERegions.emplace(regionName,SERegionInfo()).first->second);
            regInfo.waitingIds.emplace(id);
            int numExp(_numExpectedPlayers);
            if (!numExp) numExp = _knownProcIds.size();
            if (regInfo.waitingIds.size() == numExp) { // All process/threads have reached this point.
                regInfo.execId = id; // Set our Id.
                if (_debug)
                    outputTimeMark()<<id<<" "<<regionName<<" selected to perform SingleExecution"
                                    <<", numIds="<<regInfo.waitingIds.size()
                                    <<", waitingfor="<<numExp
                                    <<", known="<<_knownProcIds.size()
                                    <<", expected="<<_numExpectedPlayers
                                    <<std::endl;
                return true; // Return with the SysMutex still locked so we can execute.
            }
            // We have the lock and have reached the SE point.
            _unlockHandle(name, id); // Release the SysMutex lock so others can reach this point also.
            if (_debug)
                outputTimeMark()<<id<<" "<<regionName<<" waiting for SingleExecution to complete"
                                <<", numIds="<<regInfo.waitingIds.size()
                                <<", known="<<_knownProcIds.size()
                                <<", expected="<<_numExpectedPlayers
                                <<std::endl;
            return false;
        }
        
        bool relockSERegion(const std::string &name, const std::string &regionName, const std::string &id, double pingTime=2) {
            // Wait till activeSERegion is completed and then relock for continuation.
            Cosmos::MicroSecDelay pingTout(pingTime*1e6); // Ping time must be less than CAP wait timeout
            Cosmos::Mutex::Lock lock(_mu);
            // First wait for our SERegion to be executed by the selected process/thread.
            while(_activeSERegions.count(regionName) && (!pingTout.isDone())) {
                Cosmos::MicroSecDelay tDly(20000);
                _wakeFlag.wait(_mu, tDly);
            }
            if (_activeSERegions.count(regionName)) {
                if (_debug) 
                    outputTimeMark()<<id<<" "<<regionName<<" SERegion still active ping."<<std::endl;
                return false;
            }
            // SERegion complete, now wait for our SysMutex to be relocked.
            while(_lockedHandles.count(name) && (!pingTout.isDone())) {
                Cosmos::MicroSecDelay tDly(20000);
                _wakeFlag.wait(_mu, tDly);
            }
            bool locked(false);
            if (!_lockedHandles.count(name)) {
                _lockedHandles.emplace(name,id); // Lock handle for new owner.
                locked = true;
            }
            if (_debug) {
                if (locked)
                    outputTimeMark()<<id<<" "<<regionName<<" SERegion complete and relocked."<<std::endl;
                else 
                    outputTimeMark()<<id<<" "<<regionName<<" SERegion lock request ping."<<std::endl;
            }
            return locked;
        }
            
        void releaseSERegion(const std::string &name, const std::string &regionName, bool unlock, const std::string &id) {
            Cosmos::Mutex::Lock lock(_mu);
            _activeSERegions.erase(regionName);
            if (unlock)
                _unlockHandle(name, id); // Release the lock so others can reach this point also.

            if (_debug)
                outputTimeMark()<<id<<" "<<regionName<<" completed SingleExecution, unlock="<<unlock<<". **"<<std::endl;
        }
            
        std::ostream &outputTimeMark() {
            Cosmos::CpuTickTime tag;
            if (_tagit) {
                _tagit.addTag()<<"SysMutex:"<<Cosmos::SecondsValue(tag.time(_lastTag))<<":";
                _lastTag = tag;
                return _tagit;
            }
            std::ostream &ostr(Cosmos::ThreadedCOut::get());
            ostr<<tag.count()<<" "<<Cosmos::SecondsValue(tag.time(_lastTag))<<" SysMutex:";
            _lastTag = tag;
            return ostr;
        }

        SM_Root(const SM_Root&) = delete; // No copies
        SM_Root &operator=(const SM_Root&) = delete; // No assignment
    };
    //======================================================================

    class SysMutexCmds : public Cosmos::CapDriver {
		std::string _connId;  // Process info to support debug.
		std::string _hdlName; // SysMutex handle name.
        std::string _seName;  // SingleExec section name.
        std::string _seRegion; // Builtup region name.
        bool _requestLock;
        bool _hasLock;
        bool _seDone;
        double _pingTime; // Ping time for handshakes, Must be less than CAP timeout for proper operation.

		SysMutexCmds(Cosmos::CapFactory &fac):
            CapDriver(fac), _requestLock(false), _hasLock(false), _seDone(true), _pingTime(5) {
        }
		~SysMutexCmds() {
            if (_hasLock) {
                SM_Root &smr(SM_Root::get());
                if (!_seRegion.empty())
                    smr.releaseSERegion(_hdlName, _seRegion, true, _connId);
                else
                    smr.setHandle(_hdlName, false, _connId);
            }
        }
        
		void setPInfo(const Cosmos::Token&, const std::string &val, Cosmos::CapContext&, bool) {
            if (val.empty()) return;
			_connId = val; // Process info for this context connection.
		}
        void getPInfos(const Cosmos::Token&, Cosmos::ArrayOfString &arr, int,int, Cosmos::CapContext&) {
            auto hlist(SM_Root::get().knownProcIds());
            arr.resize(hlist.size());
            for(unsigned i(0); i < hlist.size(); ++i)
                arr[i] = hlist[i];
        }

		void setPTime(const Cosmos::Token&, double val, Cosmos::CapContext&, bool) {
			_pingTime = val;
		}
		void getPTime(const Cosmos::Token&, double &val, Cosmos::CapContext&) {
			val = _pingTime;
		}

		void setName(const Cosmos::Token&, const std::string &val, Cosmos::CapContext&, bool) {
            if (val.empty()) return;
			_hdlName = val;
            SM_Root::get().createHandle(_hdlName, _connId);
		}
		void getName(const Cosmos::Token&, std::string &val, Cosmos::CapContext&) {
			val = _hdlName;
		}
        void getKnown(const Cosmos::Token&, Cosmos::ArrayOfString &arr, int,int, Cosmos::CapContext&) {
            auto hlist(SM_Root::get().knownHandles());
            arr.resize(hlist.size());
            for(unsigned i(0); i < hlist.size(); ++i)
                arr[i] = hlist[i];
        }

        void setLock(const Cosmos::Token&, bool val, Cosmos::CapContext&, bool) {
            if (!_seRegion.empty()) return; // Cannot unlock if we are in a singleExec region. seRegion has control
            if (val != _hasLock) {
                if (_hasLock) {
                    SM_Root::get().setHandle(_hdlName, false, _connId); // Do unlock
                    _hasLock = false;
                }
                else
                    _requestLock = true; // Set request flag to start ping process.
            }
        }
        void pingLock(const Cosmos::Token&, int &val, Cosmos::CapContext&) {
            if (!_requestLock)
                val = (_hasLock ? 1 : 0);
            else {
                val = (SM_Root::get().setHandle(_hdlName, true, _connId, _pingTime) ? 1 : 0);
                if (val) {
                    _hasLock = true;
                    _requestLock = false;
                }
            }
        }
		void getLock(const Cosmos::Token&, bool &val, Cosmos::CapContext&) {
			val = _hasLock;
		}
        void getLocked(const Cosmos::Token&, Cosmos::ArrayOfString &arr, int,int, Cosmos::CapContext&) {
            auto hlist(SM_Root::get().lockedHandles());
            arr.resize(hlist.size());
            for(unsigned i(0); i < hlist.size(); ++i)
                arr[i] = hlist[i];
        }

		void setSEName(const Cosmos::Token&, const std::string &val, Cosmos::CapContext&, bool) {
            if (val.empty()) return;
            if (!_seRegion.empty()) return; // cannot update / change name on active singleExec region.
            _seName = val; 
            if (!_hdlName.empty() && !_connId.empty())
                _seDone = false; // Set flag so activation is possible.
        }
        void getSEName(const Cosmos::Token&, std::string &val, Cosmos::CapContext&) {
			val = _seName;
		}
        void getSENames(const Cosmos::Token&, Cosmos::ArrayOfString &arr, int,int, Cosmos::CapContext&) {
            auto hlist(SM_Root::get().knownSERegions());
            arr.resize(hlist.size());
            for(unsigned i(0); i < hlist.size(); ++i)
                arr[i] = hlist[i];
        }

        void pingSExec(const Cosmos::Token&, int &val, Cosmos::CapContext&) {
            if (!_hasLock || _seDone) val = -1;
            else 
                if (_seRegion.empty()) { // This is where all callers wait till everyone is at this point.
                    _seRegion = _hdlName;
                    _seRegion += ".";
                    _seRegion += _seName;
                    // This returns true if the process/thread is selected for execution.
                    val = (SM_Root::get().getSERegion(_hdlName, _seRegion, _connId) ? 1 : 0);
                }
                else { // Wait for the selected SE process to complete execution.
                    bool done(SM_Root::get().relockSERegion(_hdlName, _seRegion, _connId, _pingTime));
                    if (done) {
                        _seRegion.clear();
                        _seDone = true;
                        val = 2;
                    }
                    else val = 0;
                }
        }
        void getSExec(const Cosmos::Token&, bool &val, Cosmos::CapContext&) {
            val = !_seRegion.empty();
        }
        void setSExec(const Cosmos::Token&, bool releaseLock, Cosmos::CapContext&, bool) {
            if (_hasLock) {
                SM_Root &smr(SM_Root::get());
                if (!_seRegion.empty()) {
                    smr.releaseSERegion(_hdlName, _seRegion, releaseLock, _connId);
                    _seRegion.clear();
                    _seDone = true;
                }
                else if (releaseLock)
                    smr.setHandle(_hdlName, false, _connId); // Release lock.
            }
        }

        void getSEState(const Cosmos::Token&, Cosmos::ArrayOfString &arr, int,int, Cosmos::CapContext&) {
            auto hlist(SM_Root::get().getSEStateInfo(_seName));
            arr.resize(hlist.size());
            for(unsigned i(0); i < hlist.size(); ++i)
                arr[i] = hlist[i];
        }
        
	public:
		class Factory : public Cosmos::CapFactory {
            Cosmos::CapImpl::DriverDesc _descr;
		public:
			Factory(); // Impl needs to follow all static object instantiations.
			~Factory() { }
			const Cosmos::CapImpl::DriverDesc &getDescription() const { return _descr; }
			void doInit(Cosmos::CapContext&) {}
			void doReset(Cosmos::CapContext&) {}
			SysMutexCmds *driverTokenHandler(Cosmos::CapContext &cxt, Cosmos::CapImpl::CallBack*);
			Factory(const Factory&) = delete; // No copies
			Factory &operator=(const Factory&) = delete; // No assignment
		};
		SysMutexCmds(const SysMutexCmds&) = delete; // No copies
		SysMutexCmds &operator=(const SysMutexCmds&) = delete; // No assignment
    };
        
    Cosmos::Token sysMutexCapPath("CapDebug.SysMutex");
	Cosmos::CapImpl::CallbackToken tName  ("Name",  "Name of SysMutex, known SysMutex's");
	Cosmos::CapImpl::CallbackToken tLock  ("Lock",  "Lock SysMutex, get locked SysMutex's");
    Cosmos::CapImpl::CallbackToken tPTime ("PingTime",   "Ping timeout for Locking handshakes");        
	Cosmos::CapImpl::CallbackToken tSExec ("SingleExec", "WaitFor Named SingleExecute, get known SE items");
	Cosmos::CapImpl::CallbackToken tProcId("ProcessId",  "Process id, for waiting / debugging.");
	Cosmos::CapImpl::CallbackToken tWaitSE("WaitingSE",  "Retrieve Waiting SingleExec ProcessId's");
    
	SysMutexCmds::Factory sysMutexFac; // Instanciate the factory, callBack tokens are now available.
}

//-----------------------------------------------------------------------------
SysMutexCmds::Factory::Factory():
    CapFactory(sysMutexCapPath.c_str()),
	_descr("SysMutex for multi-process/thread applications. ")
{
	add(new Cosmos::CapDriverSCallback<SysMutexCmds,SysMutexCmds::Factory>(tProcId, this,&SysMutexCmds::setPInfo,
                                                                           0,0,&SysMutexCmds::getPInfos));
	add(new Cosmos::CapDriverSCallback<SysMutexCmds,SysMutexCmds::Factory>(tName, this,&SysMutexCmds::setName,
                                                                           &SysMutexCmds::getName,0,&SysMutexCmds::getKnown));
	add(new Cosmos::CapDriverDCallback<SysMutexCmds,SysMutexCmds::Factory>(tPTime, this,&SysMutexCmds::setPTime,&SysMutexCmds::getPTime));

    Cosmos::CapDriverAnyCallback<SysMutexCmds,SysMutexCmds::Factory> *lckCb;
	add(lckCb = new Cosmos::CapDriverAnyCallback<SysMutexCmds,SysMutexCmds::Factory>(tLock,this));
    lckCb->addB(&SysMutexCmds::setLock, &SysMutexCmds::getLock);
    lckCb->addI(0, &SysMutexCmds::pingLock);
	lckCb->addS(0,0,0,&SysMutexCmds::getLocked);

	Cosmos::CapDriverAnyCallback<SysMutexCmds,SysMutexCmds::Factory> *wseCb;
	add(wseCb = new Cosmos::CapDriverAnyCallback<SysMutexCmds,SysMutexCmds::Factory>(tSExec,this));
    wseCb->addB(&SysMutexCmds::setSExec, &SysMutexCmds::getSExec);
    wseCb->addI(0, &SysMutexCmds::pingSExec);
	wseCb->addS(&SysMutexCmds::setSEName,&SysMutexCmds::getSEName,0,&SysMutexCmds::getSENames);

	add(new Cosmos::CapDriverSCallback<SysMutexCmds,SysMutexCmds::Factory>(tWaitSE, this,0,0,0,&SysMutexCmds::getSEState));
}

SysMutexCmds *SysMutexCmds::Factory::driverTokenHandler(Cosmos::CapContext &cxt, Cosmos::CapImpl::CallBack*) 
{
    SysMutexCmds *dvr = static_cast<SysMutexCmds*>(cxt.getDriver(this));
    if (!dvr) cxt.setDriver(this, dvr = new SysMutexCmds(*this));
    return dvr;
}

//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
namespace {
    void initHandle(Cosmos::CapArea *cap, const std::string &name) {
        cap->setAreaName(sysMutexCapPath);
        std::string procInfo;
        procInfo += Cosmos::ProcessInfo::getExtendedProcessName();
        procInfo += "_Pid";
        procInfo += std::to_string(Cosmos::ProcessInfo::getProcessId());
        cap->cacheS(tProcId, procInfo); // Send our process identity, associated with this CapArea.

        cap->setS(tName, name); // Trigger sysMu creation (noop if already known).
    }
}

SysMutex::SysMutex(const std::string &name, bool findSysSvr):
    _localMu(false), // Do no support recursive nesting with SysMutex, needs more support to handle.
    _name(name)
{
    if (findSysSvr)
        _sysCap = CapConnect::RootNavigator::accessSessionLeader();

    if (_sysCap.valid()) 
        initHandle(_sysCap, name);
}

SysMutex::SysMutex(const std::string &name, const std::string &svrName):
    _localMu(false), // Do not support recursive nesting with SysMutex, needs more support to handle.
    _name(name)
{
    if (!svrName.empty())
        _sysCap = (svrName.contains('#') ? CapArea::rootArea("", svrName) : 
                   CapArea::rootArea(svrName.c_str()));

    if (_sysCap.valid()) 
        initHandle(_sysCap, name); // Trigger sysMu creation (noop if already known).
}

SysMutex::SysMutex(const std::string &name, Cosmos::CapArea::Pointer sessSvr):
    _localMu(false), // Do no support recursive nesting with SysMutex, needs more support to handle.
    _name(name)
{
    if (sessSvr.valid()) 
        _sysCap = sessSvr->getArea(""); // Get an sessSrv CapArea object for our usage.

    if (_sysCap.valid()) 
        initHandle(_sysCap, name); // Trigger sysMu creation (noop if already known).
}

SysMutex::~SysMutex()
{
}

SysMutex::Lock::Lock(SysMutex &mu, bool lockit, double tout):
    _sysMu(mu), _lock(mu._localMu, false), _hasLock(false), _timeOut(tout) // Instantiate unlocked.
{
    if (lockit)
        lock();  // Always use lock method for single point of action / debug break pointing.
}

SysMutex::Lock::Lock(SysMutex &mu, double tout):
    _sysMu(mu), _lock(mu._localMu, false), _hasLock(false), _timeOut(tout) // Instantiate unlocked.
{
    lock();  // Always use lock method for single point of action / debug break pointing.
}

SysMutex::Lock::~Lock()
{
    unlock();
}

void SysMutex::Lock::lock()
{
    if (!_hasLock) {
        _hasLock = true;
        _lock.lock(); // First get local lock.
        if (_sysMu._sysCap.valid()) {
            _sysMu._sysCap->cacheB(tLock, true); // Signal lock request.

            int state(0); // Ping for lock, using lock time-out
            Cosmos::MicroSecDelay timOut((_timeOut > 0) ? _timeOut*1e6 : 0);
            while((state == 0) && ((_timeOut <= 0) || !timOut.isDone()))
                _sysMu._sysCap->getI(tLock, state); // Ping time is less than CAP-Socket timeout;

            if (state <= 0) { // Will only exit loop with 1 if we have the lock.
                _hasLock = false;
                COSMOS_USER_THROW(Cosmos::RuntimeError, 
                                  "SysMutex:Lock Timeout waiting for lock.",
                                  ("SysMutex="+_sysMu.name()+" timeOut="+Cosmos::SecondsValue(_timeOut).str()));
            }
        }
    }
}

void SysMutex::Lock::unlock()
{ // Reverse of lock sequence.
    if (_hasLock) {
        if (_sysMu._sysCap.valid())
            _sysMu._sysCap->setB(tLock, false);
        _lock.unlock();
        _hasLock = false;
    }
}

//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
SysMutex::Lock::WaitForSingleExecute::WaitForSingleExecute(SysMutex::Lock &lck, const std::string &name, bool dflg):
    _ctxLock(lck), _selfExec(false), _disabled(dflg)
{
    if (_disabled) {
        _selfExec = true;
        return;
    }
    if (!_ctxLock.isLocked()) _ctxLock.lock(); // Must be locked to start wait process.
    if (_ctxLock._sysMu._sysCap.valid()) {
        _ctxLock._sysMu._sysCap->cacheS(tSExec, name);

        int state(0); // Ping for SERegion wakeup, using lock time-out
        Cosmos::MicroSecDelay timOut((_ctxLock._timeOut > 0) ? _ctxLock._timeOut*1e6 : 0);
        while((state == 0) && ((_ctxLock._timeOut <= 0) || !timOut.isDone()))
            _ctxLock._sysMu._sysCap->getI(tSExec, state); // Returns -1,0,1,2.  

        // State = 2, we have the lock and SERegion execution is complete, we are ok to continue.
        // State = 1, we have the lock and we have been selected for SERegion execution.
        if      (state == 1) _selfExec = true; // This context (process-thread) selected for the single execution.
        else if (state <= 0)
            COSMOS_USER_THROW(Cosmos::RuntimeError, 
                              "SysMutex:Lock:WaitForSingleExecute Timeout waiting for SERegion to complete.",
                              ("SysMutex="+_ctxLock._sysMu.name()+", SERegion="+name
                               +", timeOut="+Cosmos::SecondsValue(_ctxLock._timeOut).str()));
    }
}

SysMutex::Lock::WaitForSingleExecute::~WaitForSingleExecute()
{
    markComplete(false);
}

void SysMutex::Lock::WaitForSingleExecute::setNumExpectedPlayers(int val)
{
    SM_Root::get().setNumPlayers(val);
}

void SysMutex::Lock::WaitForSingleExecute::markComplete(bool unlock)
{
    if (_selfExec && !_disabled) {
        if (_ctxLock._sysMu._sysCap.valid()) // Report execution complete to the server.
            _ctxLock._sysMu._sysCap->setB(tSExec, unlock);
        if (unlock && _ctxLock._hasLock) { // Both actions completed in 1 cap transaction.
            _ctxLock._lock.unlock();
            _ctxLock._hasLock = false;
        }
    }
    else if (unlock) _ctxLock.unlock();
    _selfExec = false;
}

bool SysMutex::Lock::WaitForSingleExecute::selfExecute() const
{
    return _selfExec;
}

//-----------------------------------------------------------------------------
