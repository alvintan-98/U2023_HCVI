/*************************************************************************\    
* (c) Copyright 2002-2009 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
#include "BasicThread.h" // Assure can build standalone
#include "ThreadTagger.h"
#include "cosmlib/exception/Abort.h"
#include "cosmlib/exception/Exceptions.h"
#include "cosmlib/process/ProcessInfo.h"
#include "cosmlib/numeric/EngValue.h"
#include <iostream>
#include <fstream>
#include <iomanip>

#include <errno.h>
#include <signal.h>
#include <sys/time.h>
#include <sys/resource.h>
#include <unistd.h>

using namespace LTXC;
using Cosmos::BasicThread;

namespace {
	Cosmos::AtomicCounter _forcedTerminateCount;
	Cosmos::Mutex _fileData;
	typedef std::map<BasicThread::ThreadHandle, BasicThread*> ThreadMap;
	ThreadMap _basicThreads; // Used for stack size checking.
	typedef std::set<BasicThread::ThreadHandle> CrashList;
	CrashList _crashList;
	unsigned int _allocUniqueId(0);
	bool _stackErrorLogged(false);
	const std::string _emptyStr;

	class AsyncHandler : public BasicThread {
	public:
		AsyncHandler(): BasicThread("AsyncSigHandler", 0, 0x10000) {} // Use 65k stack.
		~AsyncHandler() {} 
		void startIt() { startup(); }
		void Exec() {
			//copy the signal set, in case it will be used later
			sigset_t sigSet;
			sigfillset(&sigSet); //unblock signals we are interested (in other threads)
			sigdelset(&sigSet, SIGILL);
			sigdelset(&sigSet, SIGTRAP);  //should we handle this?
			sigdelset(&sigSet, SIGABRT);  //should we handle this?
			sigdelset(&sigSet, SIGFPE);
			sigdelset(&sigSet, SIGBUS);
			sigdelset(&sigSet, SIGSEGV);
			sigdelset(&sigSet, SIGSYS);
			pthread_sigmask(SIG_BLOCK, &sigSet, NULL);

			//do not wait on: SIGPOLL, SIGUSR1, SIGUSR2, SIGALRM, SIGCHLD, SIGPIPE
			sigdelset(&sigSet, SIGALRM);
			sigdelset(&sigSet, SIGUSR1);
			sigdelset(&sigSet, SIGCHLD);
			sigdelset(&sigSet, SIGPOLL);
			sigdelset(&sigSet, SIGPIPE);
			sigdelset(&sigSet, SIGHUP);

			std::cout<<" AsyncHandler:exec():"<<((void*)pthread_self())<<std::endl;
 			while (true) {
				COSMOS_ABORT_CHECK("Cosmos::BasicThread", "AsyncCrashHandler");

				int err, sig;
				err= sigwait(&sigSet, &sig); //note: sigwait is a cancellation point
				std::cout<<" AsyncHandler:exec():"<<((void*)pthread_self())
						 <<" err="<<err<<", sig="<<sig<<std::endl;
				if (err) {
					//thread_log_event("Error returned from 'sigwait': %s\n", strerror(errno));
					continue;
				}

				//thread_log_event("'sigwait' returns with signal: %d\n", sig);
				if (sig == SIGINT || sig == SIGTERM) {
					// terminate_process(sig); //terminate the entire process
					exit(sig);
				}
				else if (sig == SIGRTMIN) { // SIG32
					CrashList killList;
					{
						Cosmos::Mutex::Lock lock(_fileData);
						if (_crashList.empty())
							continue; //guard against invalid signal sent from outside

						killList = _crashList; // Get local killList and clear globalList.
						_crashList.clear();
					}
					for(CrashList::const_iterator itr(killList.begin()), 
							etr(killList.end()); itr != etr; ++itr) 
						killCrashedThread(*itr,0);
				}        
				else { //ignore the signal
					//thread_log_event("Signal %d ignored, use 'SIGINT' or 'SIGTERM' to terminate ...\n", sig);
				}
			}
		}

		void handleCrash(BasicThread::ThreadHandle currTid) {
			if (Cosmos::BaseAbort::IsInShutdown()) return;
			ThreadHandle thandle(getHandle());
			if ((thandle == 0) || pthread_equal(currTid, thandle))
				return; 		// Cannot do anything.

			int pstate; // Disable cancelation till ready.
			pthread_setcancelstate(PTHREAD_CANCEL_DISABLE, &pstate);
			sigset_t new_mask, old_mask;
			sigfillset(&new_mask); //block all signals in current thread.

			pthread_sigmask(SIG_SETMASK, &new_mask, &old_mask); 
			{
				Cosmos::Mutex::Lock lock(_fileData);
				_crashList.insert(currTid);
			}
			pthread_kill(thandle, SIGRTMIN); // Inform handlerThread.
			pthread_setcancelstate(PTHREAD_CANCEL_ENABLE, &pstate); // Enable cancelation.
			sleep(10000000); //wait to be cancelled (call sleep with infinite time, note pause is not MT-safe)

			pthread_sigmask(SIG_SETMASK, &old_mask, NULL);
		}

	private: // Disallow copies of any kind;
		AsyncHandler(const AsyncHandler&);
		AsyncHandler &operator=(const AsyncHandler&);
	};
	AsyncHandler *_asyncHandler(0);

	class ThreadSignalConditioner {
		sigset_t _sigsToBlock; 
	public:
		ThreadSignalConditioner() {
			sigemptyset(&_sigsToBlock); // Assure normal process terminal actions are block by the threads.
			sigaddset(&_sigsToBlock, SIGINT);  // Ctrl-c (interupt) signal
			sigaddset(&_sigsToBlock, SIGHUP);  // Hangup signal
			sigaddset(&_sigsToBlock, SIGTERM); // Terminate signal
		}
		void conditionThread() {
			pthread_sigmask(SIG_BLOCK, &_sigsToBlock, 0);
		}

		~ThreadSignalConditioner() {
            Cosmos::BaseAbort::ProcessShutdown();
			if (_asyncHandler)
				delete _asyncHandler;
			_asyncHandler = 0;
		}

        static ThreadSignalConditioner &get() {
            static ThreadSignalConditioner *self(new ThreadSignalConditioner);
            return *self;
        }

	private:
		ThreadSignalConditioner(const ThreadSignalConditioner&);
		ThreadSignalConditioner &operator=(const ThreadSignalConditioner&);
	};
		
	unsigned int getUID() {
		Cosmos::Mutex::Lock lock(_fileData);
		return ++_allocUniqueId;
	}
}

void BasicThread::yield()
{
	sched_yield();
}

void BasicThread::initialize()
{ // Nolonger needed. Auto initialized on first usage.
}

void BasicThread::ProcessShutdown()
{						  // Called during process shutdown.
    BaseAbort::ProcessShutdown();
}

//-----------------------------------------------------------------------------
BasicThread::BasicThread(const std::string &name, int priAdj, size_t stackSize):
	_threadName(name), _uniqueId(getUID()), 
	_threadHandle(0), _threadId(0), _started(false), _shutdown(false), _doneFlg(false),
	_threadException(0), _hadUnknownException(false), 
	_stackSize(stackSize), _detectedUsage(0), _stackStart(0), _stackCheck(0)
{
	BaseAbort::GetLostEventCount(); // Touch the Abort system to wake it up, eliminates possible helgrind error.
	ThreadTagger (ThreadTagger::getProcessTagFile())
		<<1<<"BasicThread:"<<this<<" "<<_uniqueId<<" "<<_threadName<<" created."<<std::endl;
}

BasicThread::~BasicThread()
{
	ThreadTagger(ThreadTagger::getProcessTagFile())
		<<1<<"BasicThread:"<<this<<" "<<_uniqueId<<" "<<_threadName
		<<" deleted. Handle="<<_threadHandle<<(!_threadHandle?"":" error**")<<std::endl;
	shutdown();

	Cosmos::Mutex::Lock lock(_dataMutex);
	if (!BaseAbort::IsInShutdown() && _started && !_doneFlg) 
		_forcedTerminateCount.inc(); // Thread not done, object going away = forced terminate.

	if (_threadException) delete _threadException;
}

void BasicThread::updateStackSize(size_t ssize)
{
	Cosmos::Mutex::Lock lock(_dataMutex);
	if (_started)  return;		// Already started cannot change size.
	if (ssize < MinStack) ssize = MinStack; // Min Limit.
	if (ssize > MaxStack) ssize = MaxStack; // Max Limit.
	ssize /= MinStack;
	ssize *= MinStack; // Stack is even multiple of min value.
	_stackSize = ssize;
}

void BasicThread::updateName(const std::string &n)
{
	Cosmos::Mutex::Lock lock(_dataMutex);
	_dynamicName = n;
}

std::string BasicThread::activeName() const
{
	std::string str(_threadName);
	Cosmos::Mutex::Lock lock(_dataMutex);
	if (!_dynamicName.empty()) {
		str += ":";
		str += _dynamicName;
	}
	return str;
}

void BasicThread::startup()
{
	if (BaseAbort::IsInShutdown()) return;

	// Assure the async handler is running first to handle thread aborts to maintain system health.
	// xxxxx if (this != _asyncHandler)
	//_asyncHandler->startIt(); 

	Cosmos::Mutex::Lock lock(_dataMutex);
	if (_started)  return;		// Already started cannot do again.
	if (_shutdown) return;		// Once shutdown cannot start.

	_started = true; // Thread has been started.
	_doneFlg = false;

	// Assure we do not touch object data after starting thread.
	std::string tName(_threadName);

	pthread_attr_t threadAtts;
	int err = pthread_attr_init(&threadAtts);
	pthread_attr_setstacksize(&threadAtts, _stackSize);
	if (err)
		COSMOS_THROW(RuntimeError, ("BasicThread() Creating "+tName), 
					 ("initializing attributes, "+ErrorData::getSysErrNumString(errno)));

	err = pthread_create(&_threadHandle, &threadAtts, _handler, this);
	if (err)
		COSMOS_THROW(RuntimeError, ("BasicThread() Creating "+tName), 
					 ("creating thread, "+ErrorData::getSysErrNumString(errno)));
	_threadId = _threadHandle;	// In linux the handle and Id are the same.

    // Totalview 2020 supports showing thread names
    pthread_setname_np(_threadId, "BasicThread");

	pthread_attr_destroy(&threadAtts);
        ThreadHandle thrdId(_threadId); // ID used with BaseAbort mechanism.	
	lock.unlock();

	// Add thread to known thread table.
	BaseAbort::CreatedThread(thrdId);
}

//-------------------------------------------------------------------
//-------------------------------------------------------------------
BasicThread::CancelationBlocker::CancelationBlocker():
	_pstate(0)
{
	pthread_setcanceltype (PTHREAD_CANCEL_DEFERRED, &_pstate);
}
BasicThread::CancelationBlocker::~CancelationBlocker()
{
	if (std::uncaught_exceptions() > 0) 
		return; // When in an exception, do not change the cancelation configuration.

	int dmy;
	pthread_testcancel(); // Always check for cancel here.  
	pthread_setcanceltype (PTHREAD_CANCEL_DEFERRED, &dmy);  // We are always in deferred mode.
}

//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
// This runs in the thread space, but is a static method so is not in the C++ object space.
void *BasicThread::_handler(void *args)
{
	unsigned int stackTop;
    ThreadSignalConditioner::get().conditionThread(); // Condition signals for the thread.
	BasicThread *bThread(static_cast<BasicThread*>(args));

	Cosmos::Mutex::Lock lock(bThread->_dataMutex); // Assure parent is done with config.
	std::string  thdName;
	bThread->_stackStart = &stackTop;
	unsigned int  uniqId(bThread->_uniqueId);
	ThreadHandle  thrdId(bThread->_threadId);
	lock.unlock();
	{
		ThreadTagger tagger(ThreadTagger::getProcessTagFile());
		if (tagger) {
			thdName = bThread->_threadName;
			tagger<<"BasicThread:"<<bThread<<" "<<uniqId
				  <<" "<<std::hex<<thrdId<<std::dec
				  <<" "<<thdName<<" activated."<<std::endl;
		}
	}
	if (!thrdId) thrdId = pthread_self(); // Incase we get here prior to parent.
	{
		Mutex::Lock lock(_fileData);
		_basicThreads[thrdId] = bThread;
	}

 	bThread->_runIt();

	if (!BaseAbort::IsInShutdown()) { 
		ThreadTagger tagger(ThreadTagger::getProcessTagFile());
		if (tagger) {
			lock.lock();		// Relock for access to bthread data.
			tagger<<"BasicThread:"<<bThread<<" "<<uniqId
				  <<" "<<std::hex<<thrdId<<std::dec
				  <<" "<<thdName<<" completed";
			if (bThread->_detectedUsage) 
				tagger<<" StackUsed="<<std::hex<<bThread->_detectedUsage
					  <<" Size="<<bThread->_stackSize<<std::dec;
			if ((uniqId != bThread->_uniqueId) || (thrdId != bThread->_threadId))
				tagger<<" **Error:"<<bThread->_uniqueId<<" "<<std::hex<<bThread->_threadId<<std::dec;
			else if (bThread->_hadUnknownException) tagger<<" !!!UnknownException!!";
			else if (!bThread->_stdExceptionWhat.empty()) 
				tagger<<std::endl<<" !!!StdException:"<<bThread->_stdExceptionWhat;
			else if (dynamic_cast<BaseAbort*>(bThread->_threadException) != 0) {
				if (bThread->_shutdown) tagger<<" via ShutDown-Abort";
				else {
					const ErrorData &eDat(bThread->_threadException->getErrorData());
					tagger<<" by Abort at: "<<eDat.where()
						  <<std::endl<<eDat.getDetail();
				}
			}
			else if (bThread->_threadException != 0)
				tagger<<std::endl<<" !!!BaseException:"<<bThread->_threadException->what();

			lock.unlock();
			tagger<<std::endl;
		}
	}
	return 0;
}

// This runs in the thread space, from the object itself, capturing any exception.
void BasicThread::_runIt()
{
	try {
		int pstate;
		int ptype;
		pthread_setcancelstate(PTHREAD_CANCEL_ENABLE,   &pstate);
        pthread_setcanceltype (PTHREAD_CANCEL_DEFERRED, &ptype);  // Always use deferred mode:  pthread_testcancel determines when to cancel
		BaseAbort::SetActive();
		Exec();
		signalDone(0,false);
	}
	catch (BaseException &e) {
		signalDone(e.duplicate(),false);
	}
	catch (std::exception &e) {
		{ // Lock to copy exception string content directly into self.
			Mutex::Lock lock(_dataMutex);
			_stdExceptionWhat = e.what();
		}
		signalDone(0,false);
	}
	catch (...) {
		bool wasCancel(isInShutdown()); // Capture cancel state prior to signaling done.
		signalDone(0, !wasCancel); // If shutdown do not mark as an unknown exception.

		// Cancel must be re-thrown in the exception clause or a process-abort will be issued.
		if (wasCancel) {// In a cancel situation (probably).
			ThreadTagger tagger(ThreadTagger::getProcessTagFile());
			if (tagger) {
				Mutex::Lock lock(_dataMutex);
				tagger<<"BasicThread:"<<this<<" "<<_uniqueId
					  <<" "<<std::hex<<_threadId<<std::dec
					  <<" "<<_threadName<<" caught cancelation request";
				if (_threadId != pthread_self()) tagger<<" **ID Error**";
				tagger<<std::endl;
			}
			throw; // Continue to exit thread via exception handler. Error on linux if not done.
		}
	}
}

void BasicThread::signalDone(BaseException *tExc, bool uErr)
{
	ThreadHandle thrdId(0); // ID used with BaseAbort mechanism.
	{ // Always signal done.
		Mutex::Lock lock(_dataMutex); 
		_checkStack(false);
		_threadException = tExc;
		_hadUnknownException = uErr;
		_doneFlg = true;	// End of execution, always set done flag.
		_waitWakeup.broadcast(); // Signal we are done for anyone waiting.
		thrdId = _threadId;
	}

	if (!BaseAbort::IsInShutdown()) {
		BaseAbort::DeleteThread(thrdId); // Delete reference to ourself.

		Mutex::Lock lock(_fileData);
		ThreadMap::iterator itr(_basicThreads.find(pthread_self()));
		if (itr != _basicThreads.end())
			_basicThreads.erase(itr);
	}
}

bool BasicThread::killCrashedThread(BasicThread::ThreadHandle tHndl, Cosmos::BaseException *tExc)
{
	std::cout<<" BasicThread::killCrashedThread:"<<((void*)pthread_self())
			 <<" Handle="<<((void*)tHndl)<<std::endl;
	BasicThread *killit(0);
	{
		Cosmos::Mutex::Lock lock(_fileData);
		ThreadMap::iterator fnd(_basicThreads.find(tHndl));
		if (fnd != _basicThreads.end()) {
			killit = fnd->second;
			_basicThreads.erase(fnd);
		}
	}
	ThreadHandle thrdId(tHndl); // ID used with BaseAbort mechanism.
	unsigned int maxUsed(0), stkSize(0);
	if (killit) { // Always signal done.
		Mutex::Lock lock(killit->_dataMutex); 
		stkSize = killit->_stackSize;
		maxUsed = killit->_checkStack(false);
		killit->_threadException = tExc;
		killit->_doneFlg = true;	// End of execution, always set done flag.
		killit->_waitWakeup.broadcast(); // Signal we are done for anyone waiting.
		thrdId = killit->_threadId;
	}
	BaseAbort::DeleteThread(thrdId); // Delete reference to crashed thread.
	std::cout<<" BasicThread::killCrashedThread: doing cancel"<<((void*)pthread_self())
			 <<" Handle="<<((void*)tHndl)<<std::endl;
	pthread_cancel(tHndl); // terminate the thread, doesn't care what happens
	std::cout<<" BasicThread::killCrashedThread: thread canceled"<<((void*)pthread_self())
			 <<" Handle="<<((void*)tHndl)<<std::endl;
	{
		ThreadTagger tagger(ThreadTagger::getProcessTagFile());
		if (tagger) {
			tagger<<"BasicThread:crashHandler:"<<killit
				  <<" "<<std::hex<<thrdId<<std::dec;
			if (maxUsed != 0) 
				tagger<<" StackUsed="<<std::hex<<maxUsed<<" Size="<<stkSize<<std::dec;
			tagger<<std::endl;
		}
	}
	return killit != 0;
}

BasicThread::ThreadHandle BasicThread::getThreadId() const
{
	Mutex::Lock lock(_dataMutex);
	return _threadId; 
}

BasicThread::ThreadHandle BasicThread::getHandle() const
{
	Mutex::Lock lock(_dataMutex);
	return _threadHandle; 
}

bool BasicThread::isInShutdown() const
{
	if (BaseAbort::IsInShutdown()) return true;
	{
		Mutex::Lock lock(_dataMutex); // 
		if (_shutdown) return true;
	}
	return BaseAbort::CheckPoint();
}

bool BasicThread::isRunning() const
{
	if (BaseAbort::IsInShutdown()) return false;
	{
		Mutex::Lock lock(_dataMutex); // 
		if (!_started) return false;
		if (_doneFlg)  return false;
		if (_shutdown) return false;
	}
	return !BaseAbort::CheckPoint();
}

bool BasicThread::isSystemRunning()
{
	return !BaseAbort::IsInShutdown();
}

//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
// This runs in the parent owner space.
bool BasicThread::shutdown(int msWaitTime)
{
	bool cleanShutdown(true);
	ThreadHandle thrdId(0);
	ThreadHandle tHandle(0);
	{
		Mutex::Lock lock(_dataMutex);
		if (_shutdown) return false; // Already in shutdown.
		_shutdown = true; // Only allow one master to actually trigger shutdown.
		if (!_started) return true; // Not started, so shutdown complete.
		thrdId  = _threadId;
		tHandle = _threadHandle;
		_threadHandle = 0;
	}
	try {
		unsigned int currId(pthread_self());
		if (!isDone()) {
			CpuTickTime abortTag;
			BaseAbort::AbortThread(thrdId);
			sched_yield(); // Provide some CPU time to abort.
			unsigned int msAbortLimit((BaseAbort::MaxCheckPointMilliSec * 5)/2); // 1.5x limit.
			bool wasCanceled(!waitForDone(msAbortLimit));
			int cerr(0);
			if (wasCanceled) {
				Mutex::Lock lock(_dataMutex); // Cancel must be done in lock.
				if (!_doneFlg)
					cerr = pthread_cancel(tHandle);
				else 
					wasCanceled = false; // Already shutdown.
			}
			if (wasCanceled) {
				{
					ThreadTagger tagger(ThreadTagger::getProcessTagFile());
					if (tagger) {
						tagger<<"BasicThread:"<<this<<" "<<_uniqueId
							  <<" "<<std::hex<<thrdId<<std::dec
							  <<" "<<_threadName<<" cancelled, waited "
							  <<SecondsValue(CpuTickTime().time(abortTag));
						if (currId == thrdId) tagger<<" **Error:Self cancel";
						if (cerr != 0) tagger<<"\n !!!CancelError: "<<ErrorData::getSysErrNumString(cerr);
						tagger<<std::endl;
					}
				}
				sched_yield(); // Provide some CPU time to cancel.
				waitForDone(msWaitTime);
			}
		}
		if (tHandle) {
			void *rtnData;
			int jerr(pthread_join(tHandle, &rtnData));
			cleanShutdown = isDone();
			std::string errString;
			if (jerr != 0) errString = ErrorData::getSysErrNumString(jerr);

			{
				ThreadTagger tagger(ThreadTagger::getProcessTagFile());
				if (tagger) {
					tagger<<"BasicThread:"<<this<<" "<<_uniqueId
						  <<" "<<std::hex<<thrdId<<std::dec
						  <<" "<<_threadName<<" shutdown.";
					if (currId == thrdId) tagger<<" **Error:Self shutdown";
					if (!cleanShutdown) tagger<<" **NotDone";
					if (jerr != 0) tagger<<"\n !!!JoinError: "<<errString;
					tagger<<std::endl;
				}
			}
			if (jerr != 0) {
				std::cout<<"BasicThread::shutdown Err in thread shutdown, "
						 <<errString<<std::endl;
			}
			else {
				Mutex::Lock lock(_dataMutex);
				_doneFlg = true;
			}
		}
	}
	catch (BaseException &e) {
		std::cout<<"BasicThread::shutdown "
				 <<(!BaseAbort::IsInShutdown()?"Normal operation":"Shutdown")
				 <<" exception detect:"<<e.getErrorData().getDetail()
				 <<std::endl;
	}
	catch (...) {
		std::cout<<"BasicThread::shutdown "
				 <<(!BaseAbort::IsInShutdown()?"Normal operation":"Shutdown")
				 <<" unknown exception detected, lastSystem error= "
				 <<ErrorData::getSysErrNumString(errno)
				 <<std::endl;
	}
    BaseException::clearException(BaseAbort::IsInShutdown()); // Re-enable thread cancelation.

	return cleanShutdown;
}

// This runs in the parent owner space.
bool BasicThread::unitTestForceCancel() // Unit-test support to verify cancelation
{
	unsigned int thrdId(0);
	ThreadHandle tHandle(0);
    int cerr(0);
	{
		Mutex::Lock lock(_dataMutex);
		if (_shutdown) return false; // Already in shutdown.
		_shutdown = true; // Only allow one master to actually trigger shutdown.
		if (!_started) return false; // Not started, so shutdown complete.
        if (_doneFlg)  return false; 
		thrdId  = _threadId;
		tHandle = _threadHandle;

        // Cancel must be done in lock.
        cerr = pthread_cancel(tHandle);
    }
    ThreadTagger tagger(ThreadTagger::getProcessTagFile());
    if (tagger) {
        tagger<<"BasicThread:"<<this<<" "<<_uniqueId 
              <<" "<<std::hex<<thrdId<<std::dec
              <<" "<<_threadName<<" UnitTest forceCancel";
        if (cerr != 0) tagger<<"\n !!!CancelError: "<<ErrorData::getSysErrNumString(cerr);
        tagger<<std::endl;
    }
    return true;
}
        
//-----------------------------------------------------------------------------
bool BasicThread::waitForDone(unsigned int msTime) const
{
	Mutex::Lock lock(_dataMutex);
	if (_doneFlg)    return true;
	if (msTime == 0) return false;
	if (!_started)   return false; // Cannot wait for done if not started.
	if (BaseAbort::IsInShutdown()) return false;
	pthread_t myId(pthread_self());
	if (myId == _threadId) return false; // Cannot wait on self.

	MicroSecDelay tout(msTime*1000);
	while (!_doneFlg && // Rem wait can have spurious wakeups, where wait 
		   _waitWakeup.wait(_dataMutex, tout));	// condition needs to be re-checked.
	return _doneFlg;
}

//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
bool BasicThread::hasException() const
{
	Mutex::Lock lock(_dataMutex);
	return _hadUnknownException || _threadException != 0 || !_stdExceptionWhat.empty();
}

bool BasicThread::hasUnknownException() const
{
	Mutex::Lock lock(_dataMutex);
	return _hadUnknownException;
}

Cosmos::BaseException *BasicThread::getBaseException() const
{
	Mutex::Lock lock(_dataMutex);
	return _threadException;	
}

const std::string &BasicThread::getStdExceptionString() const
{
	Mutex::Lock lock(_dataMutex);
	if (!_started || !_doneFlg) return _emptyStr;
	return _stdExceptionWhat;
}

unsigned int BasicThread::GetForcedTerminateCount()
{
	return _forcedTerminateCount.get();
}

//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
namespace {
	bool _taggingState(false);
	//XXXXXXXXX fillin tag collection structure.
}

void BasicThread::enableTagCollection(bool onOff)
{
	_taggingState = false;  //onOff;
}

bool BasicThread::tagCollectionState()
{
	return _taggingState;
}

void BasicThread::getTagResults(std::ostream*)
{
	if (!_taggingState) return;
	Mutex::Lock lock(_fileData);

}

void BasicThread::tagThreadState(int userCode)
{
	if (!_taggingState) return;
	Mutex::Lock lock(_fileData);
}

void BasicThread::tagThreadState(const PooledString &userString)
{
	if (!_taggingState) return;
	Mutex::Lock lock(_fileData);
}

BasicThread::ThreadHandle BasicThread::getCurrentThreadId()
{
	return pthread_self();
}

void BasicThread::disableCancelation()
{
	int pstate; // Disable the cancel state.
	//  A cancel in an exception is a immediate process abort condition.
	pthread_setcancelstate(PTHREAD_CANCEL_DISABLE, &pstate);
}

void BasicThread::testCancel()
{
	pthread_testcancel(); // Test for cancelation.
}

void BasicThread::enableCancelation()
{
	int pstate; // Re-enble the cancel state and test for an active cancel.
	pthread_setcancelstate(PTHREAD_CANCEL_ENABLE, &pstate);
	pthread_testcancel();
}

//-----------------------------------------------------------------------------
unsigned int BasicThread::_checkStack(bool active)
{
	size_t byteCount ((size_t) _stackStart);
	unsigned int *fillPtr(_stackCheck);
	size_t pctUsg = 0;
	unsigned int stackPos; // Last to assure max depth used position in checker.
	if (active) {
		byteCount -= ((size_t) &stackPos); // Determine used bytes.
		if (byteCount > _detectedUsage) {
			_detectedUsage = byteCount;
			pctUsg = (int)((((double)byteCount) / _stackSize) * 100);
			if (!_stackCheck) {
				if (pctUsg > StackCheckTrig) { // Put fill pattern in place to determine max usage.
					byteCount = (_stackSize-StackReserve); // Pthread uses some of the initial stack.
					_stackCheck = &_stackStart[-(byteCount/sizeof(unsigned int))];
					for(fillPtr=_stackCheck; (byteCount > _detectedUsage); byteCount -=sizeof(unsigned int), ++fillPtr)
						*fillPtr = StkChkPattern;
				}
			}
		}
	}
	else if (fillPtr) {
		byteCount -= (size_t) _stackCheck;
		pctUsg = (int)((((double)byteCount) / (_stackSize-StackReserve)) * 100);
		for( ; (byteCount > _detectedUsage); byteCount -=sizeof(unsigned int), ++fillPtr)
			if (*fillPtr != StkChkPattern) _detectedUsage = byteCount;
	}

	if (pctUsg > StackLogError) {
		{
			Mutex::Lock lock(_fileData);	
			if (_stackErrorLogged) 
				return _detectedUsage;
			_stackErrorLogged = true; // Set flag in lock.
		}
		// First time hit for the process. Log as much info as possible.
		std::stringstream detail; // Build data locally first.
		detail<<"StackUsage "<<((pctUsg > 99)?"*Error*":"Warning")
			  <<", Process:"<<Cosmos::ProcessInfo::getProcessName()
			  <<", Thread:"<<getName()
			  <<", Usage="<<pctUsg<<"%"
			  <<", Used="<<std::hex<<_detectedUsage
			  <<", Available="<<(_stackSize-StackReserve)
			  <<std::dec<<".";
		if (active)
			Cosmos::ErrorData::getStackTrace(detail, "\n  ");

		std::cout<<detail.str()<<std::endl; // Dump to cout in one go.
	}
	return _detectedUsage;
}

std::string BasicThread::getThreadName() 
{
	{
		Mutex::Lock lock(_fileData);
		ThreadMap::const_iterator itr(_basicThreads.find(pthread_self()));
		if (itr != _basicThreads.end()) 
			return itr->second->activeName();
	}
	std::stringstream str;
	str<<"PThread_"<<std::hex<<pthread_self()<<std::dec;
	return str.str();
}

void BasicThread::pingStackUsage() 
{
	BasicThread *self(0);
	{
		Mutex::Lock lock(_fileData);
		ThreadMap::const_iterator itr(_basicThreads.find(pthread_self()));
		if (itr != _basicThreads.end()) self = itr->second;
	}
	if (!self) return;

	Mutex::Lock lock(self->_dataMutex);
	self->_checkStack(true);
}

void BasicThread::signalThreadAbort() 
{
	//std::cout<<" BasicThread::signalThreadAbort:"<<((void*)pthread_self())<<std::endl;
	//_asyncHandler->handleCrash(pthread_self());
}

double BasicThread::getCpuUsage() 
{
	double cpuUsg(0);
#ifdef RUSAGE_THREAD
	struct rusage usageRef;
	if (!getrusage(RUSAGE_THREAD, &usageRef)) {
		cpuUsg += (usageRef.ru_utime.tv_sec + (usageRef.ru_utime.tv_usec * 1e-6));
		cpuUsg += (usageRef.ru_stime.tv_sec + (usageRef.ru_stime.tv_usec * 1e-6));
	}
#endif
	return cpuUsg;
}

//-----------------------------------------------------------------------------
