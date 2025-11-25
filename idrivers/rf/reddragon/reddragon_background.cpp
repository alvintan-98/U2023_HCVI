/*************************************************************************\
* (c) Copyright 2020-2021, Cohu Inc.                                      *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu. Unless otherwise agreed to in writing  *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.                                     *
*   All Rights Reserved.                                                  *
\*************************************************************************/
#include "reddragon_background.h" // First include to assure can compile standalone
#include "reddragon_brick.h"
#include "config/infrastructures/InfrastrucSupport/threading/HwBackground.h"
#include "cosmlib/exception/Abort.h"
#include "cosmlib/numeric/EngValue.h"
#include "cosmlib/string_util/EnvAccess.h"

///////////////////////////////////////////////////////////////////////////////
//
using namespace REDDRAGON;
using namespace LTXC;
using namespace UTL;

namespace {
    // Bit flag:
    //  bit0: 1 == Background but checkForProcess waits for backgrounding.  So all access occurs withi API (except SbcClkOff).
    //  bit1: 2 == Disable Backgrounding.
    //  bit2: 4 == Do not register HwBackground::Reporter.
    int bgDbgFlags(Cosmos::EnvAccess::getInt("RD_BackgroundDisable",0));

    double lclDelayTimeout(10.0); // 10sec Timeout value used for background delay handling.
    int lclBusyWaitTimeout(50000); // Timeout used for generator/module busy checking.
    int generatorDelay(500); 

    class RdBgReporter : CommonSys::HwBackground::Reporter {
    public:
        RdBgReporter() {}
        ~RdBgReporter() {}
        bool backgroundActive() {
            return BackGroundMgr::get().isBusy();
        }
        bool waitFor(Cosmos::MicroSecDelay&) {
            BackGroundMgr::get().waitForBusy();
            return !BackGroundMgr::get().isBusy();
        }
    };
}

BackGroundMgr::BackGroundMgr() : _backgroundDisabled(bgDbgFlags&2), _sequenceCounter(0), _runningSeqId(0), _delayTagId(0)
{
    if (!_backgroundDisabled && !(bgDbgFlags&4)) 
        new RdBgReporter(); // Self registers on startup.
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
    static Cosmos::PooledString matchName("RED_DRAGON");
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
        if (doTrace) {
            Cosmos::AutoLog simTrace; // Must be dynamic object, DelayTag can be access from multiple threads.
            simTrace<<"RED_DRAGON:BackGroundMgr:insertTask: backgrounding disabled. Running task directly, taskId="<<taskId
                    <<" == "<<taskName<<std::endl;
        }
        task->UserCode();  // Execute user code directly and exit.
        return;
    }
    unsigned runId(_runningSeqId); // Capture for possible logging outside of lock.
    unsigned genId(task->getGenId()); // -1 turns into huge number so only need upper limit.
    if (genId < 20) { // limit generators to be less than 20 even with mmWave/RDIF.
        while(_genActCount.size() <= genId)
            _genActCount.push_back(0);
        int &cnt(_genActCount[genId]);
        if (cnt <= 0) cnt = 1; // Assure we start from 0.
        else ++cnt;
    }
    task->lockActiveModules(*this, lock, true);
    bool started(false);
    if (taskId == _runningSeqId) { // Same as running Id group, ok to start.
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
    unsigned wsize= _waitingTasks.size();
    lock.unlock(); // Unlock before we check for simTrace logging.

    if (doTrace) {
        Cosmos::AutoLog simTrace; // Must be dynamic object, BackGroundMgr is a singleton.
        simTrace<<"RED_DRAGON:BackGroundMgr:action:insertTask:"<<task<<" ("<<taskName<<") seqId="<<taskId;
        if (started) simTrace<<" taskStarted";
        else         simTrace<<" addedToWaitlist, runningId="<<runId;
        simTrace<<", run/waittasks="<<rsize<<"/"<<wsize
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

    unsigned genId(task->getGenId());
    if (genId < _genActCount.size())
        --_genActCount[genId];
    task->lockActiveModules(*this, lock, false);
    for (int i(0); i < (int)_runningTasks.size(); ++i)
        if (_runningTasks[i] == task) {
            _processedTasks.push_back(task);        
            _runningTasks.erase(i);
            break;
        }
    unsigned runId(0);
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
    unsigned wsize(_waitingTasks.size());
    _wakeUp.broadcast();   
    lock.unlock(); // Unlock before we check for simTrace logging.

    if (doTrace) {
        Cosmos::AutoLog simTrace; // Must be dynamic object, BackGroundMgr is a singleton.
        simTrace<<"RED_DRAGON:BackGroundMgr:action:startNext:";
        if (runId)
            simTrace<<" runningId="<<runId<<", "<<rsize<<" started,";
        simTrace<<" endTask="<<endTask<<", endSeqId="<<endId
                <<", run/waittasks="<<rsize<<"/"<<wsize
                <<std::endl;
    }
}

void BackGroundMgr::checkTaskProgress(Core::HWContext &hwc)  // Clears process list and throws exception for first task with error.
{
    Cosmos::CpuTickTime tag0;
    Cosmos::Mutex::Lock lock(_mu);
    bool isDone(_runningTasks.empty() & _waitingTasks.empty());
    if (!isDone && (bgDbgFlags&1)) {
        lock.unlock(); // Unlock before we check for simTrace logging.
        waitForBusy();
        lock.lock(); // Unlock before we check for simTrace logging.
    }
    if (traceEnabled()) {
        Cosmos::CpuTickTime tag1; 
        Cosmos::AutoLog simTrace; // Must be dynamic object, BackGroundMgr is a singleton.
        simTrace<<"RED_DRAGON:BackGroundMgr:checkTaskProgress "
                <<" waitTime="<<Cosmos::SecondsValue(tag1.time(tag0))
                <<" sizes="<<_runningTasks.size()<<" "<<_waitingTasks.size()<<" "<<_processedTasks.size()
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
    bool isDone(_runningTasks.empty() & _waitingTasks.empty());
    lock.unlock(); // Unlock before we check for simTrace logging.

    if (traceEnabled()) {
        Cosmos::AutoLog simTrace; // Must be dynamic object, BackGroundMgr is a singleton.
        simTrace<<"RED_DRAGON:BackGroundMgr:isBusy() isDone = "<<isDone<<std::endl;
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

void BackGroundMgr::waitForGenBusy(unsigned genId) 
{
    Cosmos::MicroSecDelay timeOut(lclBusyWaitTimeout); // 100ms max timeout
    Cosmos::Mutex::Lock lock(_mu);
    while(true) {
        if (genId >= _genActCount.size()) return; // No activity for the generator.
        if (_genActCount[genId] <= 0) return;  // Done with generator, at this point in time.
        if (timeOut.isDone()) break;
        _wakeUp.wait(_mu, timeOut);  // Wait for activity.
    }
    lock.unlock();
    std::cout<<" RedDragon:background:waitForGenBusy("<<genId<<") timed out,"
             <<" size="<<_runningTasks.size()<<" "<<_waitingTasks.size()
             <<" genCounts=";
    for(auto const &i : _genActCount)
        std::cout<<" "<<i;
    std::cout<<std::endl;
}

void BackGroundMgr::waitForModBusy(REDDRAGON_MODULE *mod)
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
    std::cout<<" RedDragon:background:waitForModBusy("<<mod->getConfigMod().getName()<<") timed out,"
             <<" size="<<_runningTasks.size()<<" "<<_runningTasks.size()
             <<" modCounts: ";
    for(auto const &mods : _modActCount)
        std::cout<<" "<<mods.first->getConfigMod().getName()<<"="<<mods.second;
    std::cout<<std::endl;
}

void BackGroundMgr::waitForBusy()
{
    Cosmos::MicroSecDelay timeOut(lclBusyWaitTimeout); // 100ms max timeout
    Cosmos::Mutex::Lock lock(_mu);
    while(true) {
        bool isDone(_runningTasks.empty() & _waitingTasks.empty());
        if (isDone) return;
        if (timeOut.isDone()) break;
        _wakeUp.wait(_mu, timeOut);  // Wait for activity.
    }
    lock.unlock();
    std::cout<<" RedDragon:background:waitForBusy() timed out,"
             <<" size="<<_runningTasks.size()<<" "<<_runningTasks.size()
             <<std::endl;
}

void BackGroundMgr::initialize()
{
    waitForBusy(); // Do an orderly cleanup if possible.
    Cosmos::Mutex::Lock lock(_mu);
    _runningTasks.clear();
    _waitingTasks.clear();
    _processedTasks.clear();
    _pendingSettleDelay.clear();
    _backgroundDisabled = (bgDbgFlags&2); // Re-enable backgrounding if not in debug mode
    if (bgDbgFlags != 0)
        std::cout<<"**** RedDragon::backgroundDebugFlags=0x"<<std::hex<<bgDbgFlags<<std::dec
                 <<(_backgroundDisabled?" BackgroundingDisabled.":" BackgroundingEnabled.")
                 <<std::endl;
    for(auto &cnt : _genActCount) 
        cnt = 0;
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
        simTrace<<"RED_DRAGON:BackGroundMgr:BackgroundingDisabled("<<_name<<") currSeqId="<<seqId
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
        simTrace<<"RED_DRAGON:BackGroundMgr:BackgroundingReactivated("<<_name<<") currSeqId="<<seqId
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
        unsigned wsize(mgr._waitingTasks.size());
        lock.unlock(); // Unlock before we print.
        Cosmos::AutoLog simTrace; // Must be dynamic object, DelayTag can be access from multiple threads.
        simTrace<<"RED_DRAGON:BackGroundMgr:DelayTag: id="<<_tagId
                <<", run/waittasks="<<rsize<<"/"<<wsize
                <<", timeOut="<<Cosmos::SecondsValue(usDly*1e-6)
                <<std::endl;
    }
}

BackGroundMgr::DelayTag::DelayTag(unsigned id):
    _tagId(id), _purgeId(id), _doTrace(BackGroundMgr::traceEnabled())
{
    if (_doTrace) {
        Cosmos::AutoLog simTrace; // Must be dynamic object, DelayTag can be access from multiple threads.
        simTrace<<"RED_DRAGON:BackGroundMgr:PurgeTag: id="<<_tagId
                <<std::endl;
    }
}

BackGroundMgr::DelayTag::~DelayTag()
{
    if (_doTrace) {
        Cosmos::AutoLog simTrace; // Must be dynamic object, DelayTag can be access from multiple threads.
        simTrace<<"RED_DRAGON:BackGroundMgr:~"<<((_purgeId==_tagId)?"Purge":"Delay")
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
    unsigned rsizeA(0), wsizeA(0);
    double didSuspend(0);
    bool didTimeOut(false);
    unsigned runidA(0);
    unsigned runId(0);
    if (!_purgeId && !mgr._runningTasks.empty()) {
        runId = mgr._runningTasks[0]->getSequenceId();
        if (okToSuspend) {
            rsizeA = mgr._runningTasks.size();
            wsizeA = mgr._waitingTasks.size();
            Cosmos::CpuTickTime suspendStart;
            mgr._wakeUp.wait(mgr._mu, _tout);  // Wait for activity.
            didSuspend = Cosmos::CpuTickTime().time(suspendStart);
        }
        retVal = mgr._runningTasks.empty() ? -1 : 0; // 0 means still have more to wait for, will be called back again.
        if ((retVal == 0) && _tout.isDone()) { // See if we timedout.
            retVal = -1;
            didTimeOut=true;
            runidA = runId;
            runId = mgr._runningTasks[0]->getSequenceId();
        }
        if (retVal == -1) { // Poll accumulated pendindSettleDelay.
            retVal = mgr._pendingSettleDelay.remaining();
            if (retVal == 0) retVal = -1; // -1 return value meas we are done.
        }
    }
    unsigned rsizeB(mgr._runningTasks.size());
    unsigned wsizeB(mgr._waitingTasks.size());
    lock.unlock(); // Unlock before we check for simTrace logging.

#if PRINT_TIMEOUT
    Cosmos::CpuTickTime tag2;    
    double rtime(tag2.time(tag0));
    if (didTimeOut) {
        std::cout<<"RedDragon:background:DelayTag:TimedOut"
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
            wsizeB = mgr._waitingTasks.size();
            std::string msg;
            const char *sep(" ");
            for(auto tsk : mgr._runningTasks) 
                msg += sep, msg += tsk->getJobName(), sep = ", ";
            if (!msg.empty()) msg += "; waiting:";
            sep = " ";
            for(auto tsk : mgr._waitingTasks) 
                msg += sep, msg += tsk->getJobName(), sep = ", ";
            lock.unlock(); // Unlock for print.
            std::cout<<"RedDragon:background:DelayTag:resolve"
                     <<" runId="<<runidA<<" "<<runId
                     <<" sizeA="<<rsizeA<<"+"<<wsizeA
                     <<" sizeB="<<rsizeB<<"+"<<wsizeB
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
        simTrace<<"RED_DRAGON:BackGroundMgr:"<<((_purgeId==_tagId)?"Purge":"Delay")<<"Tag::resolveDelay: id="<<_tagId;
        if (!_purgeId) {
            simTrace<<", isBusy="<<(didTimeOut||(retVal>=0))
                    <<", runningId="<<runId;
            if (didTimeOut)
                simTrace<<", **didTimeOut**";
            if (didSuspend > 0) 
                simTrace<<", run/waittasks="<<rsizeA<<"/"<<wsizeA
                        <<", didSuspend="<<Cosmos::SecondsValue(didSuspend);
        }
        else if (_purgeId != _tagId) 
            simTrace<<", wasPurged id="<<_purgeId;
        simTrace<<" retVal="<<retVal
                <<", ending run/waittasks="<<rsizeB<<"/"<<wsizeB
                <<std::endl;
    }        
    return retVal;    
}

bool BackGroundMgr::DelayTag::canMerge(Cosmos::MicroSecDelay::DelayItem *rhs)
{
    DelayTag *rTag(dynamic_cast<DelayTag*>(rhs));
    if (_doTrace) {
        Cosmos::AutoLog simTrace; // Must be dynamic object, DelayTag can be access from multiple threads.
        simTrace<<"RED_DRAGON:BackGroundMgr:"<<((_purgeId==_tagId)?"Purge":"Delay")<<"Tag::canMerge:: id="<<_tagId;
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

void BackGroundMgr::Task::lockActiveModule(BackGroundMgr &bgMgr, REDDRAGON_MODULE *mod, bool goingActive)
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
        simTrace<<"RED_DRAGON:BackGroundMgr:Task:Start:"<<this<<" seqId="<<getSequenceId()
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
        simTrace<<"RED_DRAGON:BackGroundMgr:Task::End:"<<this<<" seqId="<<getSequenceId();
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
            UTL_ReportError(UTL_ERR_INTERNAL, "RedDragonBackgroundMgr:: Unknown exception");
    }
    else if (!isDone()) {
        UTL_ReportError(UTL_ERR_INTERNAL, (std::string("Timeout while executing ") + getJobName()).c_str());
    }
}    

//--------------------------------------------------------------------------------------------------
//--------------------------------------------------------------------------------------------------
SetGenFreqLvlTask::SetGenFreqLvlTask(unsigned seqId, REDDRAGON::RFGenWrapper *gen, double freq, double lvl, bool isMod):
    Task(seqId), _rsGen(gen?gen->rfsGen():0), _genId(gen?gen->getGenId():-1), _frequency(freq), _level(lvl), _isModulated(isMod)
{
    // Do all checking in the main thread so UTL_ReportError can be used.
    //  This stops issue where background thread would throw UTL_ReportError which is illegal and can cause UTLRT to freeze.
    if (!_rsGen) {
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "RedDragonBackgroundMgr::SetGenTask: Invalid SGMA generator", UTL_VOID, NO_SITES, "", UTL_VOID, __FILE__, __LINE__);
        return;
    }

    if ((_frequency < _rsGen->GetMinFrequency()) || (_frequency > _rsGen->GetMaxFrequency())) {
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid SGMA generator frequency", UTL_VOID, NO_SITES, "Value", FloatS(_frequency), 
                        "Min", FloatS(_rsGen->GetMinFrequency()), "Max", FloatS(_rsGen->GetMaxFrequency()), __FILE__, __LINE__);
        _rsGen = 0; // Assure will not try to execute.
        return;
    }
    if ((_level < _rsGen->GetMinLevel()) || (_level > _rsGen->GetMaxLevel())) {
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid SGMA generator level", UTL_VOID, NO_SITES, "Value", FloatS(_level), 
                        "Min", FloatS(_rsGen->GetMinLevel()), "Max", FloatS(_rsGen->GetMaxLevel()), __FILE__, __LINE__);
        _rsGen = 0; // Assure will not try to execute.
        return;
    }
}

void SetGenFreqLvlTask::taskCode()
{
    if (_rsGen) {  // Runs in background thread.
        Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
        if (!_isModulated && _rsGen->CanModulate()) _rsGen->SetModulation(false);  // Turn off modululation if needed.
        //if modulation on and carrier freq is less than 1GHz, disable IQ Wideband Modulation, otherwise enable
        if(_isModulated && _frequency < 1e9)
          _rsGen->SetIQWidebandMode(false);
        else
          _rsGen->SetIQWidebandMode(true);
        
        _rsGen->SetFrequencyAndLevel(_frequency, _level);
        if(REDDRAGON_DRIVER::GetRDDriver()->GetOldDelaysFlag() == true)
        {
            generatorDelay = 0;
        }
        
        hwc.usDelay() |= generatorDelay;
    }
}

//--------------------------------------------------------------------------------------------------
//--------------------------------------------------------------------------------------------------
SetFreqLvlTask::SetFreqLvlTask(unsigned seqId, RF_GENERATOR genId, double frequency, double level, bool isModulated):
    SetGenFreqLvlTask(seqId, REDDRAGONHW->GetGenerator(genId), frequency, level, isModulated)
{
}

std::string SetFreqLvlTask::getJobName() const
{
    return "SetFrequencyAndLevel Gen"+std::to_string(getGenId());
}


//--------------------------------------------------------------------------------------------------
//--------------------------------------------------------------------------------------------------
SetupLOGenTask::SetupLOGenTask(unsigned seqId, RFGenWrapper *gen, REDDRAGON::REDDRAGON_LO_DATA &data) : 
    SetGenFreqLvlTask(seqId, gen, data.frequency, data.level, false)
{
}

std::string SetupLOGenTask::getJobName() const
{
    return "SetupLOGenerator";
}


//--------------------------------------------------------------------------------------------------
//--------------------------------------------------------------------------------------------------
SetupMuxInputTask::SetupMuxInputTask(unsigned seqId) : Task(seqId)
{
}

void SetupMuxInputTask::lockActiveModules(BackGroundMgr &bgMgr, LTXC::Cosmos::Mutex::Lock &lck, bool flg)
{
    for (auto const &item : items)
        lockActiveModule(bgMgr, std::get<0>(item), flg);
}

void SetupMuxInputTask::taskCode() 
{ 
    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    RFSystem::BrickClockContext activateSBC(hwc, *REDDRAGONHW); // Assure clock is running to write HW.
    for (auto const &item : items) {
        REDDRAGON_MUX_MODULE *mux(std::get<0>(item));
        if (!mux) continue; // Should not happen but crash protect.
        bool dsaOnly(std::get<3>(item));
        //                                MUX_MODE          DSA_VALUE
        if (dsaOnly) mux->setInputDSA(hwc, std::get<1>(item), std::get<2>(item));
        else         mux->setInput   (hwc, std::get<1>(item), std::get<2>(item));
    }
}

std::string SetupMuxInputTask::getJobName() const
{
    return "SetupMuxInputTask";
}

//--------------------------------------------------------------------------------------------------
//--------------------------------------------------------------------------------------------------
SetupLOMuxTask::SetupLOMuxTask(unsigned seqId, double loFreq)
    : Task(seqId), lo_mux_gain(false), lo_mux_dsa_in(0.0), low_mux_dsa_out(0.0)
{
    REDDRAGON_DATA::GetLOSetup(loFreq, lo_mux_gain, lo_mux_dsa_in, low_mux_dsa_out);
}

void SetupLOMuxTask::lockActiveModules(BackGroundMgr &bgMgr, LTXC::Cosmos::Mutex::Lock &lck, bool flg)
{
    for (auto const &item : muxPorts)
        lockActiveModule(bgMgr, item.first, flg);
}

void SetupLOMuxTask::setMuxPorts(REDDRAGON_MUX_MODULE *mod, const bool plist[4])
{
    Cosmos::BitMask &bmsk(muxPorts[mod]);
    for(int i(4); --i >= 0; ) 
        if (plist[i]) bmsk += (i+1); // Make look like port# to match other usage from UserMeasure.
}

void SetupLOMuxTask::taskCode() 
{ 
    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    RFSystem::BrickClockContext activateSBC(hwc, *REDDRAGONHW); // Assure clock is running to write HW.
    for (auto const &item : muxPorts) {
        REDDRAGON_MUX_MODULE *mux(item.first);
        if (!mux) continue; // Should not happen but crash protect.
        bool port_list[4] = { false, false, false, false };
        for(Cosmos::BitMask::iterator bitr(item.second.begin()); !bitr.atEnd(); ++bitr) {
            unsigned idx(*bitr -1);
            if (idx < 4) port_list[idx] = true;
        }
        mux->set(hwc, RF_MUX_INPUT_A, port_list, lo_mux_dsa_in, low_mux_dsa_out, lo_mux_gain); // split = true
    }
}

std::string SetupLOMuxTask::getJobName() const
{
    return "SetupLOMuxTask";
}

//--------------------------------------------------------------------------------------------------
SendGenCmdTask::SendGenCmdTask(unsigned seqId, RFGenWrapper *gen, const char* cmd):
    Task(seqId), _rsGen(gen?gen->rfsGen():0), _genId(gen?gen->getGenId():-1), _command(cmd)
{
}

void SendGenCmdTask::taskCode()
{
    if (_rsGen)
        _rsGen->SendCommand(_command);
}

std::string SendGenCmdTask::getJobName() const {
    return "SendGenCmdTask Gen"+std::to_string(_genId)+"='"+_command+"'";
}

//--------------------------------------------------------------------------------------------------
SetGenModTask::SetGenModTask(unsigned seqId, RFGenWrapper *gen, int mflg):
    Task(seqId), _rsGen(gen?gen->rfsGen():0), _genId(gen?gen->getGenId():-1), _modFlag(mflg)
{
}

void SetGenModTask::taskCode()
{
    if (_rsGen)
        _rsGen->SetModulation(_modFlag);
}

std::string SetGenModTask::getJobName() const {
    return "SetGenModTask Gen"+std::to_string(_genId)+"=Mod"+(_modFlag?"On":"Off");
}

//--------------------------------------------------------------------------------------------------
