#pragma once
/*************************************************************************\
 * (c) Copyright 2020-2021, Cohu Inc.                                      *
 *   This computer program includes Confidential, Proprietary Information  *
 *   and is a trade secret of Cohu. Unless otherwise agreed to in writing  *
 *   by Cohu, you have no license to use or exploit this program, and all  *
 *   use, disclosure, and/or reproduction is prohibited unless authorized  *
 *   in writing by an officer of Cohu.                                     *
 *   All Rights Reserved.                                                  *
 \*************************************************************************/
#include "support_lib/rf_core/hwarea_brick/RFCommonBrick.h"
#include "rf/reddragon/reddragon.h"

#include "UTLRFCommon.h"
#include "cosmlib/thread_support/FutureData.h"
#include "cosmlib/exception/BaseException.h"
#include "cosmlib/autolog/AutoLog.h"

namespace REDDRAGON {
////////////////////////////////////////////////////////////////////////////////
//  multi-threading
class BackGroundMgr { // Sequential background task execution.
//  All tasks run one after the other separate from the main IDriver UtlRt thread.
//  Tasks may (probably will swap threads as they run but they will all run.
//  Main goal is to provide a background capability with error collection.
//  Errors are checked from the UTLRT thread and through UTL_ReportError just 
//   as they would if run when they were executed where they were inserted.
public:
    class Task : public LTXC::Cosmos::FutureData {
        const unsigned _seqId;  // Assigned sequence Id.
        LTXC::Cosmos::MicroSecDelay _timeout;
        bool _doTrace;
    protected:
        void lockActiveModule(BackGroundMgr&, REDDRAGON_MODULE*, bool);
    public: 
        Task(unsigned seqId, double timeOut=100e-3);
        ~Task();
        unsigned getSequenceId() const { return _seqId; }
        void setTimeOut(LTXC::Cosmos::MicroSecDelay tout) { _timeout = tout; }
        LTXC::Cosmos::MicroSecDelay &getTimeout() { return _timeout; }
        void UserCode();
        virtual void taskCode() = 0;
        virtual int getGenId() const { return -1; }
        virtual void lockActiveModules(BackGroundMgr&, LTXC::Cosmos::Mutex::Lock&, bool) {} // Called within lock with true at insertTask, false at startNext.
        virtual std::string getJobName() const = 0;
        void checkForErrors(); // Can only be called from UTLRF main runtimeThread since this throws UTL_ReportError
    };
    typedef LTXC::Cosmos::ManagedObjectPointer<Task> TaskPtr;

    //-----------------------------------------------------------
    // Simple background disable.  To be used in vector / swept setups where backgrounding does not help and would actually add time.
    class DisableBackgrounding { 
        const std::string _name;
    public:
        DisableBackgrounding(const std::string&); // Disables backgrounding when created.
        ~DisableBackgrounding(); // Re-enable backgrounding when disposed of.
        DisableBackgrounding(const DisableBackgrounding&) = delete; // No copies
        DisableBackgrounding &operator=(const DisableBackgrounding&) = delete; // No assignment.
    };

private:

    unsigned nextDelayTagId(); // Manager call to get next tagId 
    class DelayTag : public LTXC::Cosmos::MicroSecDelay::DelayItem {
        LTXC::Cosmos::MicroSecDelay _tout;
        const unsigned _tagId;
        unsigned _purgeId;
        bool _doTrace;
        ~DelayTag(); // Only deletable by baseclass destroy method.
    public:
        DelayTag(unsigned tout, unsigned tagId);
        DelayTag(unsigned purgeId);
        int resolveDelay(bool okToSuspend);
        bool canMerge(LTXC::Cosmos::MicroSecDelay::DelayItem*);
        DelayTag(const DelayTag&) = delete; // No copies
        DelayTag &operator=(const DelayTag&) = delete; // No assignment
    };

    typedef LTXC::Cosmos::ManagedObjectVector<Task> TaskTable;
    
    LTXC::Cosmos::Mutex _mu;
    LTXC::Cosmos::Mutex::WakeupCondition _wakeUp;
    LTXC::Cosmos::MicroSecDelay _pendingSettleDelay;    

    bool _backgroundDisabled; // Disabled via DisableBackgroundLock.
    unsigned _sequenceCounter;
    unsigned _runningSeqId;
    unsigned _delayTagId;
    TaskTable _waitingTasks;
    TaskTable _runningTasks;
    TaskTable _processedTasks; // Tasks that have completed & need error checked / delete.
    std::vector<int> _genActCount; // Generator activity count, includes active / pending. [gen]=activeCount;
    std::map<REDDRAGON_MODULE*,int> _modActCount; // Module activity count, includes active / pending.
    
    BackGroundMgr();
    ~BackGroundMgr();
    void startNext(Task*, LTXC::Cosmos::MicroSecDelay&);     // only called by Task::UserCode method.

public:
    static BackGroundMgr &get();
    static bool traceEnabled();
    
    unsigned getNextTaskSequenceId();    // Returns next task sequence ID.   
    void insertTask(Task *task); // If TaskID == runningSeqId, task starts immediately, otherwise adds to waitingTask list
    void checkTaskProgress(LTXC::Core::HWContext&); // Accums delay and checks task list progress, clears non-running processed tasks. Throws exception if errors exist.
    bool isBusy();
    void initialize();  // For init.

    void waitForGenBusy(unsigned genId);
    void waitForModBusy(REDDRAGON_MODULE*);
    void waitForBusy(); // Waits for background activity to complete but not any settling delays.

    // Delay item is added to hwc.usDelay() and contains the busy Wait checker.
    LTXC::Cosmos::MicroSecDelay::DelayItemPtr getDelayItem();
};

class SetGenFreqLvlTask : public BackGroundMgr::Task
{
    RFS::GENERATOR *_rsGen;
    int _genId;
    double _frequency;
    double _level;
    bool _isModulated;
protected:
    ~SetGenFreqLvlTask() {}
public:
    SetGenFreqLvlTask(unsigned seqId, RFGenWrapper*, double frequency, double level, bool isModulated);
    void taskCode();
    int getGenId() const { return _genId; }
    virtual std::string getJobName() const = 0;
};

class SetFreqLvlTask : public SetGenFreqLvlTask
{
protected:
    ~SetFreqLvlTask() {};     
public:
    SetFreqLvlTask(unsigned seqId, RF_GENERATOR genId, double frequency, double level, bool isModulated);
    std::string getJobName() const;
};

class SetupLOGenTask : public  SetGenFreqLvlTask
{
protected:
    ~SetupLOGenTask() {}
public:
    SetupLOGenTask(unsigned seqId, RFGenWrapper *loGen, REDDRAGON_LO_DATA &loData);
    std::string getJobName() const;
};


class SetupMuxInputTask : public BackGroundMgr::Task
{
protected:
    ~SetupMuxInputTask() {}
public:
    std::vector<std::tuple<REDDRAGON_MUX_MODULE *,RF_MUX_MODE, double, bool> > items;

    SetupMuxInputTask(unsigned seqId);
    void taskCode();
    std::string getJobName() const;
    void lockActiveModules(BackGroundMgr&, LTXC::Cosmos::Mutex::Lock&, bool);
};
typedef LTXC::Cosmos::ManagedObjectPointer<SetupMuxInputTask> SetupMuxInputTaskPtr;


class SetupLOMuxTask : public BackGroundMgr::Task
{
    bool lo_mux_gain;
    double lo_mux_dsa_in;
    double low_mux_dsa_out;
protected:
    ~SetupLOMuxTask() {}
public:
    std::map<REDDRAGON_MUX_MODULE*, LTXC::Cosmos::BitMask> muxPorts;

    SetupLOMuxTask(unsigned seqId, double loFreq);
    void setMuxPorts(REDDRAGON_MUX_MODULE *mod, const bool plist[4]);
    void taskCode();
    std::string getJobName() const;
    void lockActiveModules(BackGroundMgr&, LTXC::Cosmos::Mutex::Lock&, bool);
};
typedef LTXC::Cosmos::ManagedObjectPointer<SetupLOMuxTask> SetupLOMuxTaskPtr;

class SendGenCmdTask : public BackGroundMgr::Task
{
    RFS::GENERATOR *_rsGen;
    int _genId;
    std::string _command;
protected:
    ~SendGenCmdTask() {}
public:
    SendGenCmdTask(unsigned seqId, RFGenWrapper*, const char* cmd);
    void taskCode();
    int getGenId() const { return _genId; }
    std::string getJobName() const;
};

class SetGenModTask : public BackGroundMgr::Task
{
    RFS::GENERATOR *_rsGen;
    int _genId;
    int _modFlag;
protected:
    ~SetGenModTask() {}
public:
    SetGenModTask(unsigned seqId, RFGenWrapper*, int);
    void taskCode();
    int getGenId() const { return _genId; }
    std::string getJobName() const;
};

} // namespace
//#endif
