/*************************************************************************\
* (c) Copyright 2022-2022, Cohu Inc.                                      *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu. Unless otherwise agreed to in writing  *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.                                     *
*   All Rights Reserved.                                                  *
\*************************************************************************/
#include "BackgroundManager.h" // First include to assure can compile standalone
#include "UnisonDriver.h"
#include "config/infrastructures/InfrastrucSupport/threading/HwBackground.h"
#include "cosmlib/exception/Abort.h"
#include "cosmlib/numeric/EngValue.h"
#include "cosmlib/string_util/EnvAccess.h"

///////////////////////////////////////////////////////////////////////////////
//
using namespace LTXC;
using namespace UTL;

using IDriver::BackGroundMgr;

namespace {
    // Bit flag:
    //  bit0: 1 == Background but checkForProcess waits for backgrounding.  So all access occurs withi API (except SbcClkOff).
    //  bit1: 2 == Disable Backgrounding.
    //  bit2: 4 == Do not register HwBackground::Reporter.
    int bgDbgFlags(Cosmos::EnvAccess::getInt("UTL_IDriverBackgroundDisable",0));

    double lclDelayTimeout(10.0); // 10sec Timeout value used for background delay handling.
    int lclBusyWaitTimeout(50000); // Timeout used for generator/module busy checking.

    class IdrBgReporter : CommonSys::HwBackground::Reporter {
    public:
        IdrBgReporter() {}
        ~IdrBgReporter() {}
        bool backgroundActive() {
            return BackGroundMgr::get().isBusy();
        }
        bool waitFor(Cosmos::MicroSecDelay&) {
            BackGroundMgr::get().waitForBusy();
            return !BackGroundMgr::get().isBusy();
        }
    };
}

BackGroundMgr::BackGroundMgr() : _backgroundDisabled(bgDbgFlags&2), _sequenceCounter(0), _runningSeqId(1), _delayTagId(0)
{
    if (!_backgroundDisabled && !(bgDbgFlags&4)) 
        new IdrBgReporter(); // Self registers on startup.
}

BackGroundMgr::~BackGroundMgr() 
{
}

BackGroundMgr &BackGroundMgr::get() 
{
    static BackGroundMgr *self(new BackGroundMgr());
    return *self;
}

bool BackGroundMgr::traceEnabled()
{ // Use match string consistent with RegBus name matching.
    static Cosmos::PooledString matchName("IDRIVER");
    return Cosmos::AutoLog::isEnabled((Cosmos::AutoLog::Level1|Cosmos::AutoLog::Level2), matchName);
}

// Returns next sequence ID.
unsigned BackGroundMgr::getNextTaskSequenceId() 
{
    Cosmos::Mutex::Lock lock(_mu);
    return ++_sequenceCounter;
}
           
void BackGroundMgr::insertTask(BackGroundMgr::Task *task)  // Assumes Tasks are inserted in SequenceId order.
{
    if (!task) return; // Should not happen, crash protect.
    bool doTrace(traceEnabled());
    std::string taskName;
    if (doTrace) taskName = task->getJobName();
    unsigned taskId(task->getSequenceId());
    Cosmos::Mutex::Lock lock(_mu);
    if (_backgroundDisabled) {
        lock.unlock();
        std::cout<<"****IDRIVER:BackGroundMgr:insertTask: backgrounding disabled. Running task directly, taskId="<<taskId
                 <<" == "<<taskName<<std::endl;
        if (doTrace) {
            Cosmos::AutoLog simTrace; // Must be dynamic object, DelayTag can be access from multiple threads.
            simTrace<<"IDRIVER:BackGroundMgr:insertTask: backgrounding disabled. Running task directly, taskId="<<taskId
                    <<" == "<<taskName<<std::endl;
        }
        task->UserCode();  // Execute user code directly and exit.
        return;
    }
    unsigned runId(_runningSeqId); // Capture for possible logging outside of lock.
    task->lockActiveModules(*this, lock, true);
    bool started(false);
    if (!taskId) { // No TaskId, simply start task.
        _runningTask0s.push_back(task); // Always insert before starting.
        task->triggerExecution();
        started = true;
    }
    else if (taskId == _runningSeqId) { // Same as running Id group, ok to start.
        _runningTasks.push_back(task); // Always insert before starting.
        task->triggerExecution();
        started = true;
    }
    else if (_runningTasks.empty()) { // Nothing running, set as new running groupId
        runId = _runningSeqId = taskId;
        _runningTasks.push_back(task); // Always insert before starting.
        task->triggerExecution();
        started = true;
    }
    else {
        _waitingTasks.push_back(task);
    }
    unsigned rsize=_runningTasks.size();
    unsigned r0size=_runningTask0s.size();
    unsigned wsize= _waitingTasks.size();
    lock.unlock(); // Unlock before we check for simTrace logging.

    if (doTrace) {
        Cosmos::AutoLog simTrace; // Must be dynamic object, BackGroundMgr is a singleton.
        simTrace<<"IDRIVER:BackGroundMgr:action:insertTask:"<<task<<" ("<<taskName<<") seqId="<<taskId;
        if (started) simTrace<<" taskStarted";
        else         simTrace<<" addedToWaitlist, runningId="<<runId;
        simTrace<<", run/0/waittasks="<<rsize<<"/"<<r0size<<"/"<<wsize
                <<std::endl;
    }
}

void BackGroundMgr::startNext(BackGroundMgr::Task *task, Cosmos::MicroSecDelay &remDly)   // Call in thread by task code.
{
    if (!task) return; // Should not happen, crash protect.
    bool doTrace(traceEnabled());
    BackGroundMgr::Task *endTask(task);
    unsigned endId(task->getSequenceId());
    Cosmos::Mutex::Lock lock(_mu);
    _pendingSettleDelay |= remDly;
    if (_backgroundDisabled) 
        return;

    task->lockActiveModules(*this, lock, false);
    if (!endId) { // Non-Sequenced tasks go in task0 table.
        for (int i(0); i < (int)_runningTask0s.size(); ++i)
            if (_runningTask0s[i] == task) {
                _processedTasks.push_back(task);        
                _runningTask0s.erase(i);
                break;
            }
    } else
        for (int i(0); i < (int)_runningTasks.size(); ++i)
            if (_runningTasks[i] == task) {
                _processedTasks.push_back(task);        
                _runningTasks.erase(i);
                break;
            }
    unsigned runId(0); // Check for next Sequenced Tasks.
    if (_runningTasks.empty() && !_waitingTasks.empty()) {    
        Cosmos::FutureData::Table launchTbl;
        task = _waitingTasks[0];
        runId = _runningSeqId = task->getSequenceId();
        _runningTasks.push_back(task);
        launchTbl.push_back(task);
        _waitingTasks.erase(0);
        while(!_waitingTasks.empty()) {
            task = _waitingTasks[0];
            if (task->getSequenceId() != _runningSeqId)
                break;
            _runningTasks.push_back(task);
            launchTbl.push_back(task);
            _waitingTasks.erase(0);
        }        
        Cosmos::FutureData::ThreadPool::TriggerExecution(launchTbl);
    } 
    unsigned rsize(_runningTasks.size());
    unsigned r0size(_runningTask0s.size());
    unsigned wsize(_waitingTasks.size());
    _wakeUp.broadcast();   
    lock.unlock(); // Unlock before we check for simTrace logging.

    if (doTrace) {
        Cosmos::AutoLog simTrace; // Must be dynamic object, BackGroundMgr is a singleton.
        simTrace<<"IDRIVER:BackGroundMgr:action:startNext:";
        if (runId)
            simTrace<<" runningId="<<runId<<", "<<rsize<<" started,";
        simTrace<<" endTask="<<endTask<<", endSeqId="<<endId
                <<", run/0/waittasks="<<rsize<<"/"<<r0size<<"/"<<wsize
                <<std::endl;
    }
}

void BackGroundMgr::checkTaskProgress(Core::HWContext &hwc)  // Clears process list and throws exception for first task with error.
{
    Cosmos::CpuTickTime tag0;
    Cosmos::Mutex::Lock lock(_mu);
    bool isDone(_runningTasks.empty() && _runningTask0s.empty() && _waitingTasks.empty());
    if (!isDone && (bgDbgFlags&1)) {
        lock.unlock(); // Unlock before we check for simTrace logging.
        waitForBusy();
        lock.lock(); // Unlock before we check for simTrace logging.
    }
    if (traceEnabled()) {
        Cosmos::CpuTickTime tag1; 
        Cosmos::AutoLog simTrace; // Must be dynamic object, BackGroundMgr is a singleton.
        simTrace<<"IDRIVER:BackGroundMgr:checkTaskProgress "
                <<" waitTime="<<Cosmos::SecondsValue(tag1.time(tag0))
                <<" sizes="<<_runningTasks.size()<<"/"<<_runningTask0s.size()<<"/"<<_waitingTasks.size()<<"/"<<_processedTasks.size()
                <<" pendingDly="<<_pendingSettleDelay.remaining()
                <<std::endl;
    }

    TaskPtr exceptionTask(0);
    for(int i(0); i< (int)_processedTasks.size(); ++i) {
        if (_processedTasks[i]->hasException()) {
            exceptionTask = _processedTasks[i];
            break;
        }
    }
    hwc.usDelay() |= _pendingSettleDelay; 
    _pendingSettleDelay.clear();
    _processedTasks.clear();
    lock.unlock();  // Done with process table.
    if (exceptionTask) {
        std::cout << "task error ::" << exceptionTask->getJobName().c_str() << std::endl;
        exceptionTask->checkForErrors(); // Will throw a UTL_ReportError and not return.
    }
}

bool BackGroundMgr::isBusy()
{
    Cosmos::Mutex::Lock lock(_mu);
    bool isDone(_runningTasks.empty() && _runningTask0s.empty() && _waitingTasks.empty());
    lock.unlock(); // Unlock before we check for simTrace logging.

    if (traceEnabled()) {
        Cosmos::AutoLog simTrace; // Must be dynamic object, BackGroundMgr is a singleton.
        simTrace<<"IDRIVER:BackGroundMgr:isBusy() isDone = "<<isDone<<std::endl;
    }
    return !isDone;
}

unsigned BackGroundMgr::nextDelayTagId()
{
    Cosmos::Mutex::Lock lock(_mu);
    return ++_delayTagId;
}  

Cosmos::MicroSecDelay::DelayItemPtr BackGroundMgr::getDelayItem()
{
    return new DelayTag(lclDelayTimeout*1e6, nextDelayTagId());  
}

void BackGroundMgr::waitForModBusy(const Core::InstrumentModule *mod)
{
    if (!mod) return;
    Cosmos::MicroSecDelay timeOut(lclBusyWaitTimeout); // 100ms max timeout
    Cosmos::Mutex::Lock lock(_mu);
    while(true) {
        auto itr(_modActCount.find(mod));
        if (itr == _modActCount.end()) return; // No activity for the module
        if (itr->second <= 0) return;  // Done with module, at this point in time.
        if (timeOut.isDone()) break;
        _wakeUp.wait(_mu, timeOut);  // Wait for activity.
    }
    lock.unlock();
    std::cout<<" IDRIVER:background:waitForModBusy("<<mod->getIndexName()<<":"<<mod->getName()<<") timed out,"
             <<" size="<<_runningTasks.size()<<"/"<<_runningTask0s.size()<<"/"<<_waitingTasks.size()
             <<" modCounts: ";
    for(auto const &mods : _modActCount)
        std::cout<<" "<<mods.first->getIndexName()<<":"<<mods.first->getName()<<"="<<mods.second;
    std::cout<<std::endl;
}

void BackGroundMgr::waitForBusy()
{
    Cosmos::MicroSecDelay timeOut(lclBusyWaitTimeout); // 100ms max timeout
    Cosmos::Mutex::Lock lock(_mu);
    while(true) {
        bool isDone(_runningTasks.empty() && _runningTask0s.empty() && _waitingTasks.empty());
        if (isDone) return;
        if (timeOut.isDone()) break;
        _wakeUp.wait(_mu, timeOut);  // Wait for activity.
    }
    lock.unlock();
    std::cout<<" IDRIVER:background:waitForBusy() timed out,"
             <<" size="<<_runningTasks.size()<<"/"<<_runningTask0s.size()<<"/"<<_waitingTasks.size()
             <<std::endl;
}

void BackGroundMgr::initialize()
{
    waitForBusy(); // Do an orderly cleanup if possible.
    Cosmos::Mutex::Lock lock(_mu);
    _runningTasks.clear();
    _runningTask0s.clear();
    _waitingTasks.clear();
    _processedTasks.clear();
    _pendingSettleDelay.clear();
    _backgroundDisabled = (bgDbgFlags&2); // Re-enable backgrounding if not in debug mode
    if (bgDbgFlags != 0)
        std::cout<<"**** IDRIVER::backgroundDebugFlags=0x"<<std::hex<<bgDbgFlags<<std::dec
                 <<(_backgroundDisabled?" BackgroundingDisabled.":" BackgroundingEnabled.")
                 <<std::endl;
    for(auto &item : _modActCount) 
        item.second = 0;
}

//--------------------------------------------------------------------------------------------------
//--------------------------------------------------------------------------------------------------
BackGroundMgr::DisableBackgrounding::DisableBackgrounding(const std::string &n): 
    _name(n)
{
    BackGroundMgr &mgr(BackGroundMgr::get());
    bool bsy(mgr.isBusy());
    unsigned seqId(0);
    if (bsy)
        mgr.waitForBusy();

    {
        Cosmos::Mutex::Lock lock(mgr._mu);
        mgr._backgroundDisabled = true;
        seqId = mgr._runningSeqId;
    }
    if (traceEnabled()) {
        Cosmos::AutoLog simTrace; // Must be dynamic object, DelayTag can be access from multiple threads.
        simTrace<<"IDRIVER:BackGroundMgr:BackgroundingDisabled("<<_name<<") currSeqId="<<seqId
                <<", wasBusy="<<bsy
                <<std::endl;
    }
}

BackGroundMgr::DisableBackgrounding::~DisableBackgrounding()
{
    BackGroundMgr &mgr(BackGroundMgr::get());
    unsigned seqId(0);
    {
        Cosmos::Mutex::Lock lock(mgr._mu);
        mgr._backgroundDisabled = !(bgDbgFlags&2); // Reenable backgrounding.
        seqId = mgr._runningSeqId;
    }
    if (traceEnabled()) {
        Cosmos::AutoLog simTrace; // Must be dynamic object, DelayTag can be access from multiple threads.
        simTrace<<"IDRIVER:BackGroundMgr:BackgroundingReactivated("<<_name<<") currSeqId="<<seqId
                <<std::endl;
    }
}

//--------------------------------------------------------------------------------------------------
//--------------------------------------------------------------------------------------------------
BackGroundMgr::DelayTag::DelayTag(unsigned usDly, unsigned tid):
    _tout(usDly), _tagId(tid), _purgeId(0), _doTrace(BackGroundMgr::traceEnabled())
{
    if (_doTrace) {
        BackGroundMgr &mgr(BackGroundMgr::get());
        Cosmos::Mutex::Lock lock(mgr._mu);
        unsigned rsize(mgr._runningTasks.size());
        unsigned r0size(mgr._runningTask0s.size());
        unsigned wsize(mgr._waitingTasks.size());
        lock.unlock(); // Unlock before we print.
        Cosmos::AutoLog simTrace; // Must be dynamic object, DelayTag can be access from multiple threads.
        simTrace<<"IDRIVER:BackGroundMgr:DelayTag: id="<<_tagId
                <<", run/0/waittasks="<<rsize<<"/"<<r0size<<"/"<<wsize
                <<", timeOut="<<Cosmos::SecondsValue(usDly*1e-6)
                <<std::endl;
    }
}

BackGroundMgr::DelayTag::DelayTag(unsigned id):
    _tagId(id), _purgeId(id), _doTrace(BackGroundMgr::traceEnabled())
{
    if (_doTrace) {
        Cosmos::AutoLog simTrace; // Must be dynamic object, DelayTag can be access from multiple threads.
        simTrace<<"IDRIVER:BackGroundMgr:PurgeTag: id="<<_tagId
                <<std::endl;
    }
}

BackGroundMgr::DelayTag::~DelayTag()
{
    if (_doTrace) {
        Cosmos::AutoLog simTrace; // Must be dynamic object, DelayTag can be access from multiple threads.
        simTrace<<"IDRIVER:BackGroundMgr:~"<<((_purgeId==_tagId)?"Purge":"Delay")
                <<"Tag: id="<<_tagId
                <<std::endl;
    }
}

// *  Return: 0= hwDelay still active with no time expiration.
// *         -1= delay is done with no extra time needed.
// *   +usDelay= time remaining in microSeconds (us).

int BackGroundMgr::DelayTag::resolveDelay(bool okToSuspend)
{
    Cosmos::CpuTickTime tag0;
    BackGroundMgr &mgr(BackGroundMgr::get());
    static int useCount(0);
    Cosmos::Mutex::Lock lock(mgr._mu);
    ++useCount;
    Cosmos::CpuTickTime tag1;
    int retVal(-1); // Default to done state.
    unsigned rsizeA(0), r0sizeA(0), wsizeA(0);
    double didSuspend(0);
    bool didTimeOut(false);
    unsigned runidA(0);
    unsigned runId(0);
    if (!_purgeId && (!mgr._runningTasks.empty() || !mgr._runningTask0s.empty())) {
        if (!mgr._runningTasks.empty())
            runId = mgr._runningTasks[0]->getSequenceId();
        if (okToSuspend) {
            rsizeA = mgr._runningTasks.size();
            r0sizeA = mgr._runningTask0s.size();
            wsizeA = mgr._waitingTasks.size();
            Cosmos::CpuTickTime suspendStart;
            mgr._wakeUp.wait(mgr._mu, _tout);  // Wait for activity.
            didSuspend = Cosmos::CpuTickTime().time(suspendStart);
        }
        retVal = (mgr._runningTasks.empty() && mgr._runningTask0s.empty()) ? -1 : 0; // 0 means still have more to wait for, will be called back again.
        if ((retVal == 0) && _tout.isDone()) { // See if we timedout.
            retVal = -1;
            didTimeOut=true;
            runidA = runId;
            runId = mgr._runningTasks.empty() ? 0 : mgr._runningTasks[0]->getSequenceId();
        }
        if (retVal == -1) { // Poll accumulated pendindSettleDelay.
            retVal = mgr._pendingSettleDelay.remaining();
            if (retVal == 0) retVal = -1; // -1 return value meas we are done.
        }
    }
    unsigned rsizeB(mgr._runningTasks.size());
    unsigned r0sizeB(mgr._runningTask0s.size());
    unsigned wsizeB(mgr._waitingTasks.size());
    lock.unlock(); // Unlock before we check for simTrace logging.

#if PRINT_TIMEOUT
    Cosmos::CpuTickTime tag2;    
    double rtime(tag2.time(tag0));
    if (didTimeOut) {
        std::cout<<"IDRIVER:background:DelayTag:TimedOut"
                 <<" runId="<<runidA<<" "<<runId
                 <<" sizeA="<<rsizeA<<"+"<<wsizeA
                 <<" sizeB="<<rsizeB<<"+"<<wsizeB
                 <<" useCount="<<useCount
                 <<" "<<Cosmos::SecondsValue(rtime)<<" "<<Cosmos::SecondsValue(tag1.time(tag0))
                 <<std::endl;

    }
    else if (rtime > 12e-3) {
        static unsigned lastLtId(0);
        if (lastLtId != runId) {
            lock.lock(); // Relock to get task names.
            rsizeB = mgr._runningTasks.size();
            r0sizeB = mgr._runningTask0s.size();
            wsizeB = mgr._waitingTasks.size();
            std::string msg;
            const char *sep(" ");
            for(auto tsk : mgr._runningTasks) 
                msg += sep, msg += tsk->getJobName(), sep = ", ";
            for(auto tsk : mgr._runningTask0s) 
                msg += sep, msg += tsk->getJobName(), sep = ", ";
            if (!msg.empty()) msg += "; waiting:";
            sep = " ";
            for(auto tsk : mgr._waitingTasks) 
                msg += sep, msg += tsk->getJobName(), sep = ", ";
            lock.unlock(); // Unlock for print.
            std::cout<<"IDRIVER:background:DelayTag:resolve"
                     <<" runId="<<runidA<<" "<<runId
                     <<" sizeA="<<rsizeA<<"+"<<r0sizeA<<"+"<<wsizeA
                     <<" sizeB="<<rsizeB<<"+"<<r0sizeB<<"+"<<wsizeB
                     <<" useCount="<<useCount
                     <<" "<<Cosmos::SecondsValue(rtime)<<" "<<Cosmos::SecondsValue(tag1.time(tag0));

            if (!msg.empty()) 
                std::cout<<" Tasks="<<msg;
            std::cout<<std::endl;
            lastLtId = runId;
        }
    }
#else
    (void)runidA;
#endif

    if (_doTrace) {
        Cosmos::AutoLog simTrace; // Must be dynamic object, DelayTag can be access from multiple threads.
        simTrace<<"IDRIVER:BackGroundMgr:"<<((_purgeId==_tagId)?"Purge":"Delay")<<"Tag::resolveDelay: id="<<_tagId;
        if (!_purgeId) {
            simTrace<<", isBusy="<<(didTimeOut||(retVal>=0))
                    <<", runningId="<<runId;
            if (didTimeOut)
                simTrace<<", **didTimeOut**";
            if (didSuspend > 0) 
                simTrace<<", run/0/waittasks="<<rsizeA<<"/"<<r0sizeA<<"/"<<wsizeA
                        <<", didSuspend="<<Cosmos::SecondsValue(didSuspend);
        }
        else if (_purgeId != _tagId) 
            simTrace<<", wasPurged id="<<_purgeId;
        simTrace<<" retVal="<<retVal
                <<", ending run/0/waittasks="<<rsizeB<<"/"<<r0sizeB<<"/"<<wsizeB
                <<std::endl;
    }        
    return retVal;    
}

bool BackGroundMgr::DelayTag::canMerge(Cosmos::MicroSecDelay::DelayItem *rhs)
{
    DelayTag *rTag(dynamic_cast<DelayTag*>(rhs));
    if (_doTrace) {
        Cosmos::AutoLog simTrace; // Must be dynamic object, DelayTag can be access from multiple threads.
        simTrace<<"IDRIVER:BackGroundMgr:"<<((_purgeId==_tagId)?"Purge":"Delay")<<"Tag::canMerge:: id="<<_tagId;
        if (!rTag) simTrace<<" false, rhs=0x"<<rhs;
        else {
            simTrace<<" true, rhsTagId="<<rTag->_tagId;
            if (rTag->_purgeId) simTrace<<", rhsPurgeId="<<rTag->_purgeId;
        }
        if (_purgeId && _purgeId != _tagId) simTrace <<", purgeId="<<_purgeId;
        simTrace <<std::endl;        
    }        
    if (!rTag) return false;
    if (!_purgeId) 
        _purgeId = rTag->_purgeId;
    return true;
}

//--------------------------------------------------------------------------------------------------
// Define FutureData UserCode task to force manager check.
BackGroundMgr::Task::Task(unsigned id, double tout):
    _seqId(id), _timeout(tout*1e6), _doTrace(Cosmos::AutoLog::isEnabled(Cosmos::AutoLog::Level1|Cosmos::AutoLog::Level2))
{
}

BackGroundMgr::Task::~Task()
{
}

void BackGroundMgr::Task::lockActiveModule(BackGroundMgr &bgMgr, const Core::InstrumentModule *mod, bool goingActive)
{
    if (!mod) return;
    int &cnt(bgMgr._modActCount.emplace(mod,0).first->second);
    if (!goingActive) --cnt;
    else if (cnt <= 0) cnt = 1;
    else ++cnt;
}

void BackGroundMgr::Task::UserCode() 
{ 
    if (_doTrace) {
        Cosmos::AutoLog simTrace; // Must be dynamic object, DelayTag can be access from multiple threads.
        simTrace<<"IDRIVER:BackGroundMgr:Task:Start:"<<this<<" seqId="<<getSequenceId()
                <<" == "<<getJobName()<<std::endl;
    }
    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    // We are a task in the Background manager, so a usDelay().wait() in our taskCode would trigger a deadlock if it was there.
    //   Assure there are no backgroundMng::DelayTags in usDelay.
    hwc.usDelay() |= Cosmos::MicroSecDelay::DelayItemPtr(new DelayTag(BackGroundMgr::get().nextDelayTagId()));
    Cosmos::CpuTickTime stag;
    bool hasExc(true);
    try {
        taskCode();
        hasExc = false;
    }
    catch (Cosmos::BaseException &e) {
        setExceptionData(e.duplicate(), "", false);
    }
    catch (std::exception &e) {
        setExceptionData(0, e.what(), false);
    }
    catch (...) {
        if (Cosmos::BaseAbort::IsInShutdown()) // If shutdown do not mark as an unknown exception.
            throw; // Continue to exit thread via exception handler. Error on linux if not done.
        setExceptionData(0, "", true);
    }
    Cosmos::BaseException::clearException();
    if (_doTrace) {
        Cosmos::CpuTickTime etag;
        Cosmos::AutoLog simTrace; // Must be dynamic object, DelayTag can be access from multiple threads.
        simTrace<<"IDRIVER:BackGroundMgr:Task::End:"<<this<<" seqId="<<getSequenceId();
        if (hasExc) {
            if      (hasUnknownException()) simTrace<<" had UnknownException";
            else if (getBaseException()) simTrace<<" had exception:"<<getBaseException()->getErrorData().getSummary();
            else simTrace<<" had std::exception:"<<getStdExceptionString().substr(0,50);
        }
        else
            simTrace<<" execTime="<<Cosmos::SecondsValue(etag.time(stag));
        simTrace<<std::endl;
    }
    if (hasExc) hwc.usDelay().clear();
    BackGroundMgr::get().startNext(this, hwc.usDelay());
    hwc.usDelay().clear(); // Clear thread delay for next user. *Nice to do*
}

void BackGroundMgr::Task::checkForErrors()
{
    if (hasException()) {
        Cosmos::BaseException* except = getBaseException();
        const std::string& str = getStdExceptionString();
    
        if (except)
            UTL_ReportError(UTL_ERR_INTERNAL, except->what());
        else if (!str.empty())
            UTL_ReportError(UTL_ERR_INTERNAL, str.c_str());
        else
            UTL_ReportError(UTL_ERR_INTERNAL, "IDRIVER::BackgroundMgr:: Unknown exception");
    }
    else if (!isDone()) {
        UTL_ReportError(UTL_ERR_INTERNAL, (std::string("Timeout while executing ") + getJobName()).c_str());
    }
}    

//--------------------------------------------------------------------------------------------------
