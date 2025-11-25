/*************************************************************************\    
* (c) Copyright 2012-2012 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
#include "FutureData.h" // 1st include to assure can build standalone
#include "ThreadedCOut.h"
#include "cosmlib/exception/Abort.h"
#include "cosmlib/numeric/EngValue.h"
#include "cosmlib/process/ProcessInfo.h"
#include "cosmlib/string_util/EnvAccess.h"
#include <iostream>

using namespace LTXC;
using Cosmos::FutureData;

//#define DEBUG_FUTUREDATA
#ifndef DEBUG_FUTUREDATA
#define DEBUG_COUT(text, ptr) ;
#else
#define DEBUG_COUT(text, ptr) {std::ostream &tcout(Cosmos::ThreadedCOut::get()); tcout<<Cosmos::CpuTickTime().count()<<' '<<std::hex<<pthread_self()<<std::dec<<(text)<<(ptr)<<','<<(ptr)->getRefCount()<<std::endl;}
#endif

namespace {
	// Everything that can be running in a thread needs to check this before
	//  touching any data, as memory could be deleted.  This happens when a 
	//  thread gets stuck in limbo and will not get priority to run when the
	//  process is exiting.  When the thread does run all memory is deleted.
	bool _fdSysRunning(false); 
	int debugLimitThreadPool(Cosmos::EnvAccess::getInt("COSMOS_THREADPOOL_LIMIT", 0));

    class ThreadLog : public Cosmos::ThreadTagger::TagFile {
        int _enabled;
    public:
        ThreadLog(const char *fname, int lvl): TagFile(fname), _enabled(lvl) {
        }
        ~ThreadLog() {
        }
        bool isActive(int lvl) const {
            return _enabled < lvl; }
    private:
        ThreadLog(const ThreadLog&);
        ThreadLog &operator=(const ThreadLog&);
    };
    ThreadLog *_traceLog(0);

    class Terminator {
    public:
        Terminator() {}
        ~Terminator() {
            Cosmos::ThreadTagger::TagFile *tLog(_traceLog);
            _traceLog = 0;
            if (tLog) delete tLog;
        }
    };
    Terminator cleanOnExit; // Assures trace info is logged.
}

//-----------------------------------------------------------------------------
FutureData::ThreadPool &FutureData::ThreadPool::Reference() 
{
	static ThreadPool *self(new ThreadPool); // Compiler assures thread-safe startup.
	return *self;
}

void FutureData::ThreadPool::Reserve(int numThreads, size_t reqSize)
{ // Rem this is a static method.
	Reference()._manager.reserve(numThreads, reqSize);
}

void FutureData::ThreadPool::TriggerExecution(const FutureData::Table &tbl)
{ // Rem this is a static method.
	Reference()._manager.triggerActions(tbl);
}

//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
FutureData::FutureData():
	_state(Instantiated), _threadException(0), _hadUnknownException(false),
	_assignedThread(0), _startTime(0), _endTime(0), _execId(0)
{
	// Assure activated when future data created.
	ThreadPool::Reference().getManager().activate();
}

namespace
{
    struct SaveIOFlags
    {
        SaveIOFlags(std::ostream & strm) : strm(strm), flags(strm.flags())
        {}
        ~SaveIOFlags()
        {
            strm.flags(flags);
        }

        std::ostream & strm;
        std::ios_base::fmtflags flags;
    };
}

FutureData::~FutureData()
{
    if (_traceLog && _traceLog->isActive(12)) {
        Cosmos::CpuTickTime dtime;
        Cosmos::ThreadTagger logger(*_traceLog);
        if (_createTime.count() < _endTime.count())
        {
            logger<<this<<":FutureData-Execute execId=";
            {
                SaveIOFlags saveFlags(logger);
                logger << std::hex << std::showbase << _execId;
            }
            logger<<" Time:"<<_endTime.time(_startTime)
                  <<","<<dtime.time(_createTime)
                  <<" Ticks:"<<_createTime.count()
                  <<","<<_startTime.count()
                  <<","<<_endTime.count()
                  <<","<<dtime.count()
                  <<std::endl;
        }
        else if (pthread_self() != _execId) // Data was logged already, display cleanup time.
        {
            logger<<this<<":FutureData-Cleanup execId=";
            {
                SaveIOFlags saveFlags(logger);
                logger << std::hex << std::showbase << _execId;
            }
            logger<<" Time:"<<dtime.time(_createTime)
                  <<" Ticks:"<<_createTime.count()
                  <<","<<dtime.count()
                  <<std::endl;
        }
    }
	if (_threadException != 0)
		delete _threadException;
}

std::string FutureData::getStateName(int st) // Static version
{
	switch (st) {
	case Instantiated: return "Instantiated";
	case    Triggered: return "Triggered";
	case      Running: return "Running";
	case       Killed: return "Killed";
	case         Done: return "Done";
	default: 
		std::stringstream os;
		os<<"Unknown("<<st<<")";
		return os.str();
	}
}

std::string FutureData::getStateName() const
{
    Mutex::Lock lock(_dataMu);
	return getStateName(_state);
}

//-----------------------------------------------
bool FutureData::wasTriggered() const
{
    Mutex::Lock lock(_dataMu);
	return _state >= Triggered;
}

bool FutureData::isRunning() const
{
    Mutex::Lock lock(_dataMu);
	return _state == Running;
}

bool FutureData::isDone() const
{
    Mutex::Lock lock(_dataMu);
	return _state >= Done;
}

bool FutureData::wasKilled() const
{
    Mutex::Lock lock(_dataMu);
	return _state == Killed;
}

bool FutureData::hasException() const
{
    Mutex::Lock lock(_dataMu);
	if (_state == Running) return false;
	return _hadUnknownException || _threadException != 0 || !_stdExceptionWhat.empty();
}

Cosmos::BaseException *FutureData::getBaseException() const
{
    Mutex::Lock lock(_dataMu);
	if (_state == Running) return 0;
	return _threadException;
}

const std::string &FutureData::getStdExceptionString() const
{
    Mutex::Lock lock(_dataMu);
	if (_state == Running) return ThreadPool::Reference().nullStr();
	return _stdExceptionWhat;
}

bool FutureData::hasUnknownException() const
{
    Mutex::Lock lock(_dataMu);
	return _hadUnknownException;
}

pthread_t FutureData::getExecId() const
{
    Mutex::Lock lock(_dataMu);
    return _execId; 
}

Cosmos::CpuTickTime FutureData::getStartTime() const
{
    Mutex::Lock lock(_dataMu);
    return _startTime; 
}

Cosmos::CpuTickTime FutureData::getEndTime() const
{
    Mutex::Lock lock(_dataMu);
    return _endTime; 
}

double FutureData::getExecuteTime() const 
{
    Mutex::Lock lock(_dataMu);
	if (!_endTime.count()) return 0;
    if (_startTime.count()) return _endTime.time(_startTime);
    return _endTime.time(_createTime); // Best we can do if starttime not set.
}

Cosmos::CpuTickTime FutureData::getCreateTime() const
{
    Mutex::Lock lock(_dataMu);
    return _createTime; 
}

void FutureData::markLogged() 
{
    Mutex::Lock lock(_dataMu);
	_createTime.tag(); // Move create time to log time to capture destruction time.
    _execId = pthread_self();
}

//-----------------------------------------------
void FutureData::reinitialize() 
{
    Mutex::Lock lock(_dataMu);
	if (_state == Running)
		COSMOS_THROW(RuntimeError,
					 "FutureData::reinitialize, currently running.", 
					 ("cannot reinitialize, current state="+getStateName(_state)));
		
	_state               = Instantiated;
    _execId              = 0;
    _startTime           = 0;
    _endTime             = 0;
	_hadUnknownException = 0;
	_stdExceptionWhat.clear();
	if (_threadException) 
		delete _threadException;
	_threadException     = 0;
}

void FutureData::triggerExecution()
{
	FutureData::Table tbl;
	tbl.push_back(this);
	ThreadPool::Reference().getManager().triggerActions(tbl);
}

bool FutureData::waitForDone(MicroSecDelay &timeOut)
{
	ThreadTagger tagger;

    Mutex::Lock lock(_dataMu);
	if (_state >= Killed) return true;
	if (_state < Triggered) 
		COSMOS_THROW(RuntimeError,
					 "FutureData::waitForDone, never triggered", 
					 "data execution never triggered, cannot waitForDone");

	if (_state == Running) {
		// Loop until timeout or data is available.  
		//  Spurious wakeup can occur so need handled here.
		while ((_state == Running) &&
			   _signalDone.wait(_dataMu, timeOut));

		if (tagger)
			tagger<<"FutureData:"<<this
				  <<", state="<<getStateName(_state)
				  <<", isDone="<<(_state >= Killed)
				  <<std::endl;
	}
    else if (_state == Triggered) { // Run locally.

		// RunLocal:
        _lclStart(); // Run directly in current thread to minimize overhead.
        bool hadExc(true);
		try {
            lock.unlock();
			UserCode(); // Run FutureData execute method directly
            hadExc = false;
            lock.lock();
		}
		catch (BaseException &e) {
            lock.lock();
			_threadException = e.duplicate();
		}
		catch (std::exception &e) {
            lock.lock();
			_stdExceptionWhat = e.what();
		}
		catch (...) {
            lock.lock();
			_hadUnknownException = true;
		}
		BaseException::clearException();
        _setStop();

        if (tagger) {
            tagger.newTagLine();
			double execTime(_endTime.time(_startTime));
			tagger<<"FutureData:DirectExecute:"<<this
				  <<", state="<<getStateName(_state)<<std::dec
				  <<", Exec="<<SecondsValue(execTime);
			if (hadExc) tagger<<", hadException";
			tagger<<"."<<std::endl;
		}
	}
    return _state >= Killed;
}

void FutureData::kill()
{
    PooledThread::Pointer pt;
    {
        Mutex::Lock lock(_dataMu);
        if (_state >= Killed) return; // Already done, nothing to do.

        pt = _assignedThread; // Get reference to assigned thread (if any).
        _assignedThread = 0;
        _state = Killed;
        _endTime.tag();
        _signalDone.broadcast(); // Wakeup anybody waiting on our state.
    }
	ThreadPool::Reference().getManager().killThread(pt);
}

void FutureData::setStart()
{
    Mutex::Lock lock(_dataMu);
	if (_state < Triggered) 
		_lclStart(); // Run directly in current thread to minimize overhead.
	else 
		COSMOS_THROW(RuntimeError,
					 "FutureData::setStart, already triggered/done", 
					 ("cannot start, current state="+getStateName(_state)));
}

void FutureData::setDone()
{
    Mutex::Lock lock(_dataMu);
    _setStop();
}

void FutureData::setExceptionData(Cosmos::BaseException *cexp, const std::string &sexp, bool unknwn)
{
    Mutex::Lock lock(_dataMu);
	if (_threadException)
		delete _threadException;

	_threadException     = cexp;
	_stdExceptionWhat    = sexp;
	_hadUnknownException = unknwn;
}

//**********************
void FutureData::_lclStart()
{
    _assignedThread = 0;
    _state  = Running;
    _execId = pthread_self();
    _startTime.tag();
}

void FutureData::_setStop()
{
	if (_state >= Killed) return;
    _assignedThread = 0; // Clear thread assignment.  This is only modified in the mutex.
    _state = Done;
    _endTime.tag();
    _signalDone.broadcast(); // Inform anyone waiting, we are done.
}

//-----------------------------------------------------------------------------
FutureData::PooledThread::PooledThread(size_t stkSize):
	BasicThread("FutureData"), // 0, stkSize), 
	_flgs(IsActive), _usageCount(0)
{
	startup(); // Trigger BasicThread to run, we are initialized.
}

FutureData::PooledThread::~PooledThread()
{
	isRunning();
	shutdown(5); // Force shutdown before our data goes away.
}

bool FutureData::PooledThread::shutdown(int msWaitTime)
{
	if (!(_flgs & InShutDown)) {
		markForDispose(true);
        FutureData::Table etbl;
        ThreadPool::Reference().getManager().triggerActions(etbl);
		yield();
	}
	return BasicThread::shutdown(msWaitTime+20);
}

bool FutureData::PooledThread::isActive() const 
{
	return _flgs & IsActive;
}

void FutureData::PooledThread::Exec()
{
    ThreadTagger logger(!_traceLog?ThreadTagger::getProcessTagFile():*_traceLog);
	PoolManager &mgr(ThreadPool::Reference().getManager());
	ThreadTagger tagger;

    bool isActive(false);
	while(true) {
		_flgs &= ~RunFlg;
		CpuTickTime waitStart;
        FutureData::Pointer fdat(mgr.getAssignment(this, isActive, _traceLog?logger:tagger)); 
		if (!fdat.valid()) 
			return; // Manager woke us up with nothing to do. == We need to exit.
    DEBUG_COUT("           >FT::PooldThd::exec ...d-i  ", &(*fdat));

        isActive = true;
		_flgs |= RunFlg;
		++_usageCount;

        Mutex::Lock dlock(fdat->_dataMu);
        bool hasExc(true);
        fdat->_execId = pthread_self();
        fdat->_startTime.tag();
		try {
            dlock.unlock();
			fdat->UserCode(); // Run FutureData execute method.
            hasExc = false;
            dlock.lock();
		}
		catch (BaseException &e) {
            dlock.lock();
			if (_fdSysRunning) 
				fdat->_threadException = e.duplicate();
		}
		catch (std::exception &e) {
            dlock.lock();
			if (_fdSysRunning) 
				fdat->_stdExceptionWhat = e.what();
		}
		catch (...) {
            dlock.lock();
			if (isInShutdown()) { // If shutdown do not mark as an unknown exception.
				_flgs |= Canceled;
				throw; // Continue to exit thread via exception handler. Error on linux if not done.
			}
			else if (_fdSysRunning) 
				fdat->_hadUnknownException = true;
		}
		BaseException::clearException();
		fdat->_setStop();

		if (!_fdSysRunning) hasExc = false;
		if (tagger) {
			tagger.newTagLine();
			double execTime(fdat->_endTime.time(fdat->_startTime));
			tagger<<"PooledThread:"<<this
				  <<", flgs="<<std::hex<<_flgs
				  <<" assigned:"<<fdat
				  <<", state="<<fdat->_state<<std::dec
				  <<", Wakeup="<<SecondsValue(fdat->_startTime.time(waitStart))
				  <<", Exec="<<SecondsValue(execTime);
			if (hasExc) tagger<<", hadException";
			tagger<<"."<<std::endl;
		}
    dlock.unlock(); // unlock fdat->_dataMu before fdat is destroyed to fix helgrind issue
    DEBUG_COUT("           <FT::PooldThd::exec .....D  ", &(*fdat));
	}
	_flgs |= CleanExit;
}

void FutureData::PooledThread::markForDispose(bool inshutdown)
{
	_flgs &= ~IsActive;
	if (inshutdown) _flgs |= InShutDown;
}

//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
FutureData::PoolManager::PoolManager():
	_mutex(__FILE__), _numRequest(0), _activeStkSize(0),
	_maxManaged(0), _numDeleted(0), _deletedUsage(0)
{
}

FutureData::PoolManager::~PoolManager()
{
}

size_t FutureData::PoolManager::getStackSize()
{
	return _activeStkSize;
}

int FutureData::PoolManager::numIdleThreads()
{
	return _numIdle.get();
}

int FutureData::PoolManager::numActiveThreads()
{
	Cosmos::Mutex::Lock lock(_mutex);
	return _activeList.size() - _numIdle.get();
}

int FutureData::PoolManager::numPendingActions()
{
	Cosmos::Mutex::Lock lock(_mutex);
	return _pendingActions.size();
}

void FutureData::PoolManager::activate()
{
	if (!_activeStkSize)
		reserve(8, ThreadPool::DefaultStackSize); // Trigger activation with 8 threads.
}

int FutureData::PoolManager::determineNumThreads(int userReq)
{
	if (userReq > ThreadPool::MaxNumThreads) 
		userReq = ThreadPool::MaxNumThreads;
	else if (userReq < 8) 
		userReq = 8; // 8 threads minimum once activated.

	if (debugLimitThreadPool > 1) 
		if (userReq > debugLimitThreadPool) 
			userReq = debugLimitThreadPool;

	return userReq;
}

void FutureData::PoolManager::reserve(int numThreads, size_t reqSize)
{
	numThreads = determineNumThreads(numThreads);

	if (reqSize > ThreadPool::MaxStackSize) 
		reqSize = ThreadPool::MaxStackSize;
	else if (reqSize < ThreadPool::DefaultStackSize) 
		reqSize = ThreadPool::DefaultStackSize;

	{
		Cosmos::Mutex::Lock lock(_mutex);
		if (numThreads > _numRequest)
			_numRequest = numThreads;

		if (reqSize > _activeStkSize) {
			_activeStkSize = reqSize; // Set new stack size request.

			// Move all threads to dispose list.
			for (size_t i = 0; i != _activeList.size(); ++i) {
				PooledThread::Pointer pth(_activeList[i]);
				pth->markForDispose(); // Active, allow normal completion.
				_disposeList.push_back(pth);
			}
			_activeList.clear();
			_numIdle = 0;	// Threads grow when needed up to limit.
		}
	} // Unlock 

	FutureData::Table emptyTbl;
	triggerActions(emptyTbl); // Trigger startup if needed.

	cleanup(); // Cleanup disposed threads.
}

void FutureData::PoolManager::triggerActions(const FutureData::Table &actions)
{
	Cosmos::Mutex::Lock lock(_mutex);
	if (_fdSysRunning) {
        if (!actions.empty()) {
            int numThreads(determineNumThreads(actions.size()));
            if (numThreads > _numRequest) _numRequest = numThreads;
            if (!_activeStkSize) _activeStkSize = ThreadPool::DefaultStackSize;

            for(Table::const_iterator itr(actions.begin()), etr(actions.end()); itr != etr; ++itr) {
                FutureData::Pointer fdat(*itr);
                if (fdat.valid()) {
                    Mutex::Lock dlock(fdat->_dataMu);
                    if (fdat->_state >= Triggered)
                        COSMOS_THROW(RuntimeError,
                                     "FutureData::triggerExecution, already triggered", 
                                     ("cannot re-execute, current state="+getStateName(fdat->_state)));

                    fdat->_state = Triggered; // Mark as triggered.
                    dlock.unlock();
                    _pendingActions.push(fdat); // Assure actions operate in fifo fashion.
                }
                DEBUG_COUT("  FT::PoolMgr::triggerActions  .._i..  ", *itr);
            }
        }
        if (_pendingActions.empty())
            return;

        // Grow number of threads if needed.
        int numNeeded = _pendingActions.size() - _numIdle.get();
        int numToGrow = _numRequest - _activeList.size();
        if ((numNeeded > 0) && (numToGrow > 0)) {
            if (numToGrow > numNeeded) // Trigger allocation of new thread.
                numToGrow = numNeeded;

            while (--numToGrow >= 0)
                _activeList.push_back(new PooledThread(_activeStkSize));

            if (_activeList.size() > (unsigned)_maxManaged)
                _maxManaged = _activeList.size();
        }
    } 
    BaseException::clearException();

    // Wakeup the pool to start processing the actions or to shutdown.
    _wakeTrig.tag();
	_wakeupPool.broadcast();
}

void FutureData::PoolManager::killThread(FutureData::PooledThread::Pointer pt)
{
	if (!pt.valid()) return;
    {
        Mutex::Lock lock(_mutex); // Found thread that was running, it needs killed.
        if (!_fdSysRunning) return;

        pt->markForDispose(true);

        size_t i(0);
        int j(-1); // Find in activeList.
        for( ; i < _activeList.size(); ++i)
            if (_activeList[i] == pt) {
                j = i++;
                break;
            }
        if (j >= 0) { // Compress activeList.
            for( ; i < _activeList.size(); ++i, ++j)
                _activeList.insert(j, _activeList[i]);
            _activeList.pop_back();	// Remove last element.
            
            _disposeList.push_back(pt);
        }
    } // Unlock;

	FutureData::Table emptyTbl;
	triggerActions(emptyTbl); // Trigger thread restart, if needed.

	cleanup(); // Always check for cleanup periodically.
}

FutureData::Pointer FutureData::PoolManager::getAssignment(FutureData::PooledThread *pt, bool wasActive, ThreadTagger &tagger)
{ // REM this is running in the PooledThread context.
    CpuTickTime wakeTime(0);
	Mutex::Lock lock(_mutex);
    CpuTickTime lastTrig(_wakeTrig);
	while (true) {
		COSMOS_ABORT_CHECK("Cosmos::FutureData::Thread", "Exec loop");
		if (!_fdSysRunning || !pt->isActive())
			return 0; // signal exit to the thread loop.

		while(!_pendingActions.empty()) {
            FutureData::Pointer fdat(_pendingActions.front());
			_pendingActions.pop();
			if (fdat.valid()) {
                Mutex::Lock dlock(fdat->_dataMu);
                if (fdat->_state == Triggered) {
                    fdat->_assignedThread = pt;
                    fdat->_state = Running;
                    dlock.unlock();
                    if (!wasActive)
                        _numIdle.dec();
                    return fdat;
                }
            }
		}
		if (wasActive)
			_numIdle.inc();
        else if (tagger && (wakeTime.count() != 0)) {
            CpuTickTime trigTime(_wakeTrig);
            if (trigTime.count() != lastTrig.count()) {
                lastTrig = trigTime;
                lock.unlock();
                tagger.newTagLine();
                tagger<<"PooledThread: Wokeup with no assignment:"<<wakeTime.time(trigTime)
                      <<", Tick="<<trigTime.count()
                      <<","<<wakeTime.count()
                      <<std::endl;
                lock.lock();
            }
        }
        wasActive = false;

		MicroSecDelay timeout(5000000); // 5 second restart loop.
		_wakeupPool.wait(_mutex, timeout);
        wakeTime.tag();
	}
}

void FutureData::PoolManager::cleanup()
{
	PooledList delList;  // Do actual deletion out-side mutex.
	{
		Cosmos::Mutex::Lock lock(_mutex);
		if (!_fdSysRunning) return;
		// Walk thru the dispose list and compress it.
		for (size_t i = 0, j = 0; i != _disposeList.size(); ++i) {
			PooledThread::Pointer pt(_disposeList[i]);
			_disposeList.insert(i,0);
			if (pt.valid()) {
				if (pt->isDone() || !pt->isRunning()) {
					_numDeleted++;
					_deletedUsage += pt->getUsageCount();
					delList.push_back(pt);  // Move to Delete list.
				}
				else 
					_disposeList.insert(j++, pt); // Still active, maintain in list.
			}
		}
		while (!_disposeList.empty() && // Trim trailing entries.
			   (_disposeList.back() == 0))
			_disposeList.pop_back();
	}
	delList.clear(); // Out side of lock, dereference / delete threads.
}

void FutureData::PoolManager::shutdown()
{
	PooledList delList;  // Do actual deletion out-side mutex.
	{
		Cosmos::Mutex::Lock lock(_mutex);

        _fdSysRunning = false;

		for (size_t i = 0; i != _activeList.size(); ++i) {
			PooledThread::Pointer pt(_activeList[i]);
			pt->markForDispose(true);
			delList.push_back(pt);
		}
		_activeList.clear();

        // Wakeup the pool to start processing the shutdown.
        _wakeupPool.broadcast();

		for (size_t i = 0; i != _disposeList.size(); ++i) {
			PooledThread::Pointer pt(_disposeList[i]);
			delList.push_back(pt);
		}
		_disposeList.clear();
	}
	delList.clear(); // Out side of lock, dereference / delete threads.
}

void FutureData::PoolManager::displayInfo(std::ostream &ostr, bool detail, const std::string &offs)
{
	cleanup();

	Cosmos::Mutex::Lock lock(_mutex);
	size_t sSize(_activeStkSize);
	int nMngd(_activeList.size());
	int mMngd(_maxManaged);
	int dSize(_numDeleted);
	unsigned int dUsage(_deletedUsage);
	unsigned int tUsage(dUsage);
	int aSize(_activeList.size());
	for(int i(0); i < aSize; ++i)
		tUsage += _activeList[i]->getUsageCount();
	int zSize(_disposeList.size());
	for(int i(0); i < zSize; ++i) 
		tUsage += _disposeList[i]->getUsageCount();
	lock.unlock(); // Unlock for print.

	ostr<<offs<<"FutureData::PoolManager: #threads="<<nMngd;
	if (mMngd != nMngd) ostr<<", max#="<<mMngd;
	ostr<<", stackSize="<<sSize
		<<", totalUsage="<<tUsage;
	if (dUsage >0) ostr<<", deletedUsage="<<dUsage;
	if (zSize > 0) ostr<<", #Zombie="<<zSize;
	if (dSize > 0) ostr<<", #Deleted="<<dSize;
	ostr<<std::endl;
}

//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
FutureData::ThreadPool::ThreadPool()
{
	_fdSysRunning = true;
    std::string baseName(EnvAccess::getStr("COSMOS_FUTUREDATA_LOGGING"));
    if (!baseName.empty()) {
        std::stringstream sstr;
        sstr<<baseName<<"."<<ProcessInfo::getProcessName()<<"_"<<ProcessInfo::getProcessId()<<".log";
        _traceLog = new ThreadLog(sstr.str().c_str(), EnvAccess::getInt("COSMOS_FUTUREDATA_LOGLEVEL",0));
    }
}

FutureData::ThreadPool::~ThreadPool()
{
}

size_t FutureData::ThreadPool::getStackSize()
{
	return _manager.getStackSize();
}

int FutureData::ThreadPool::numFreeThreads()
{
	return _manager.numIdleThreads();
}

int FutureData::ThreadPool::numActiveThreads()
{
	return _manager.numActiveThreads();
}

int FutureData::ThreadPool::numPendingActions()
{
	return _manager.numPendingActions();
}

void FutureData::ThreadPool::displayInfo(std::ostream &ostr, bool detail, const std::string &offs)
{
	return _manager.displayInfo(ostr, detail, offs);
}

void FutureData::ThreadPool::shutdown()
{
	if (!_fdSysRunning) return;
	Reference().getManager().shutdown();
}

Cosmos::ThreadTagger::TagFile *FutureData::ThreadPool::traceLog()
{
    return _traceLog;
}

//-----------------------------------------------------------------------------
