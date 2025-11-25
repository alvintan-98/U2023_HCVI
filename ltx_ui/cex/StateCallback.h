#pragma once

#include "uxi/UxiIf.h"
#include <condition_variable>
#include <set>
#include <mutex>
#include <iostream>
#include <chrono>

// These are flags that might be set by incoming events.
// We can use the waitFor api to wait on them
enum class StateCallbackFlag
{
    NoFlag = -1,
    ProgramLoading,
    ProgramLoaded,
    ProgramLoadAborted,
    ProgramUnloaded,
    ProgramSaving,
    ProgramSaved,
    ProgramUnloading,
    ProgramLoadFailed,
    ProgramStarting,
    ProgramResetting,
    ProgramResetDone,
    FocusCalibrating,
    PatternLoading,
    ResolvingTiming,
    DatalogFileClosed,
    DatalogFileOpened,
    ExpressionChanged,
    ObjectChanged,
    DatalogFailOverrideFilterChanged,
    BreakpointChanged,
    FocusCalibrationDone,
    TransferProfile,
    ProgramReady,
    ProgramRunning,
    ProgramLoadContinuing,
    ProgramValidating,
    PatternLoadingOnDemand,
    PatternLoadContinuing,
    ProgramSaveContinuing,
    ProgramOverlayContinuing,
    AtBreakpoint,
    SummaryCompleted,
    OperatorChanged,
    LotIdChanged,
    SublotIdChanged,
    WaitData,
    FocusCalibrationBeginning,
    PowerFault,
    LibraryCompiling,
    LibraryCompiled,
    RobotChanged,
    PatternCompiling,
    PatternCompiled,
    OpVarSet,
    ProgramRunDone,
    TesterRestarted,
    StreamChanged,
    TesterReady,
    AlarmCleared,
    AlarmSet,
    TesterStateChanged,
    WaferStart,
    WaferEnd,
    LotStart,
    LotEnd,
    SelectedSitesChanged,
    LoadedSitesChanged,
    TesterRestarting,
};

class StateCallbackImpl : public LTXC::Uxi::StateCallbackServant
{
public:
    StateCallbackImpl() {}
    virtual ~StateCallbackImpl() {}

    void clear()
    {
        std::lock_guard<std::mutex> lock(mtx);
        flagsReceived.clear();
        messages.clear();
    }
    void clear(StateCallbackFlag flag)
    {
        std::unique_lock<std::mutex> lock(mtx);
        flagsReceived.erase(flag);
        messages.erase(flag);
    }
    void clearFlag(StateCallbackFlag flag)
    {
        std::unique_lock<std::mutex> lock(mtx);
        flagsReceived.erase(flag);
    }
    bool haveFlag(StateCallbackFlag flag)
    {
        std::unique_lock<std::mutex> lock(mtx);
        return (flagsReceived.count(flag) != 0);
    }
    bool waitFor(StateCallbackFlag flag, int timeout = 0)
    {
        using namespace std::literals::chrono_literals;
        // std::cout << "About to wait for " << int(flag) << std::endl;
        std::unique_lock<std::mutex> lock(mtx);

        while ((flagsReceived.count(flag) == 0))
            if (timeout <= 0)
                condVar.wait(lock);
            else if (condVar.wait_for(lock, timeout*1s) == std::cv_status::timeout)
                return false;
        return true;
    }
    std::string getLastMessage(StateCallbackFlag flag)
    {
        std::lock_guard<std::mutex> lock(mtx);
        return messages[flag].back();
    }
    std::string getFirstMessage(StateCallbackFlag flag)
    {
        std::lock_guard<std::mutex> lock(mtx);
        return messages[flag].front();
    }
    std::vector<std::string> getMessages(StateCallbackFlag flag)
    {
        std::lock_guard<std::mutex> lock(mtx);
        return messages[flag];
    }

    virtual void ProgramLoading(LTXC::Uxi::TimestampData &&/* Timestamp*/ , std::string &&/* ProgramPath*/ ) override;
    virtual void ProgramLoaded(LTXC::Uxi::TimestampData &&/* Timestamp*/ , std::string &&/* ProgramName*/ ) override;
    virtual void ProgramLoadAborted(LTXC::Uxi::TimestampData &&/* Timestamp*/ , std::string &&/* Message*/ ) override;
    virtual void ProgramUnloaded(LTXC::Uxi::TimestampData &&/* Timestamp*/ ) override;
    virtual void ProgramSaving(LTXC::Uxi::TimestampData &&/* Timestamp*/ ) override;
    virtual void ProgramSaved(LTXC::Uxi::TimestampData &&/* Timestamp*/ , std::string &&/* Message*/ ) override;
    virtual void ProgramUnloading(LTXC::Uxi::TimestampData &&/* Timestamp*/ ) override;
    virtual void ProgramLoadFailed(LTXC::Uxi::TimestampData &&/* Timestamp*/ , std::string &&/* Message*/ ) override;
    virtual void ProgramStarting(LTXC::Uxi::TimestampData &&/* Timestamp*/ , std::string &&/* Message*/ ) override;
    virtual void ProgramResetting(LTXC::Uxi::TimestampData &&/* Timestamp*/ ) override;
    virtual void ProgramResetDone(LTXC::Uxi::TimestampData &&/* Timestamp*/ ) override;
    virtual void FocusCalibrating(LTXC::Uxi::TimestampData &&/* Timestamp*/ ) override;
    virtual void PatternLoading(LTXC::Uxi::TimestampData &&/* Timestamp*/ ) override;
    virtual void ResolvingTiming(LTXC::Uxi::TimestampData &&/* Timestamp*/ ) override;
    virtual void DatalogFileClosed(LTXC::Uxi::TimestampData &&/* Timestamp*/ , std::string &&/* Type*/ , std::string &&/* Filename*/ , std::string &&/* TempFilename*/ ) override;
    virtual void DatalogFileOpened(LTXC::Uxi::TimestampData &&/* Timestamp*/ , std::string &&/* Type*/ , std::string &&/* Filename*/ , std::string &&/* TempFilename*/ ) override;
    virtual void ExpressionChanged(LTXC::Uxi::TimestampData &&/* Timestamp*/ , std::string &&/* ObjectName*/ , std::string &&/* ExpressionName*/ , std::string &&/* ExpressionValue*/ , int32_t /* Site*/ ) override;
    virtual void ObjectChanged(LTXC::Uxi::TimestampData &&/* Timestamp*/ , std::string &&/* ObjectName*/ ) override;
    virtual void DatalogFailOverrideFilterChanged(LTXC::Uxi::TimestampData &&/* Timestamp*/ ) override;
    virtual void BreakpointChanged(LTXC::Uxi::TimestampData &&/* Timestamp*/ ) override;
    virtual void FocusCalibrationDone(LTXC::Uxi::TimestampData &&/* Timestamp*/ ) override;
    virtual void TransferProfile(LTXC::Uxi::TimestampData &&/* Timestamp*/ ) override;
    virtual void ProgramReady(LTXC::Uxi::TimestampData &&/* Timestamp*/ ) override;
    virtual void ProgramRunning(LTXC::Uxi::TimestampData &&/* Timestamp*/ ) override;
    virtual void ProgramLoadContinuing(LTXC::Uxi::TimestampData &&/* Timestamp*/ , std::string &&/* Message*/ ) override;
    virtual void ProgramValidating(LTXC::Uxi::TimestampData &&/* Timestamp*/ ) override;
    virtual void PatternLoadingOnDemand(LTXC::Uxi::TimestampData &&/* Timestamp*/ , std::string &&/* Message*/ ) override;
    virtual void PatternLoadContinuing(LTXC::Uxi::TimestampData &&/* Timestamp*/ , std::string &&/* Message*/ ) override;
    virtual void ProgramSaveContinuing(LTXC::Uxi::TimestampData &&/* Timestamp*/ , std::string &&/* Message*/ ) override;
    virtual void ProgramOverlayContinuing(LTXC::Uxi::TimestampData &&/* Timestamp*/ , std::string &&/* Message*/ ) override;
    virtual void AtBreakpoint(LTXC::Uxi::TimestampData &&/* Timestamp*/ , std::string &&/* Message*/ , int32_t /* Module */) override;
    virtual void SummaryCompleted(LTXC::Uxi::TimestampData &&/* Timestamp*/ ) override;
    virtual void OperatorChanged(LTXC::Uxi::TimestampData &&/* Timestamp*/ , std::string &&/* Message*/ ) override;
    virtual void LotIdChanged(LTXC::Uxi::TimestampData &&/* Timestamp*/ , std::string &&/* Message*/ ) override;
    virtual void LotStart(LTXC::Uxi::TimestampData &&/* Timestamp*/ , std::string &&/* LotId*/ ) override;
    virtual void LotEnd(LTXC::Uxi::TimestampData &&/* Timestamp*/ , std::string &&/* LotId*/ ) override;
    virtual void SublotIdChanged(LTXC::Uxi::TimestampData &&/* Timestamp*/ , std::string &&/* Message*/ ) override;
    virtual void WaitData(LTXC::Uxi::TimestampData &&/* Timestamp*/ ) override;
    virtual void FocusCalibrationBeginning(LTXC::Uxi::TimestampData &&/* Timestamp*/ ) override;
    virtual void PowerFault(LTXC::Uxi::TimestampData &&/* Timestamp*/ , std::string &&/* Message*/ ) override;
    virtual void LibraryCompiling(LTXC::Uxi::TimestampData &&/* Timestamp*/ ) override;
    virtual void LibraryCompiled(LTXC::Uxi::TimestampData &&/* Timestamp*/ ) override;
    virtual void RobotChanged(LTXC::Uxi::TimestampData &&/* Timestamp*/ , std::string &&/* Message*/ ) override;
    virtual void OpVarSet(LTXC::Uxi::TimestampData &&/* Timestamp*/ ) override;
    virtual void PatternCompiling(LTXC::Uxi::TimestampData &&/* Timestamp*/ ) override;
    virtual void PatternCompiled(LTXC::Uxi::TimestampData &&/* Timestamp*/ ) override;
    virtual void ProgramRunDone(LTXC::Uxi::TimestampData &&/* Timestamp*/ , std::vector<LTXC::Uxi::SiteResult> &&/* Results*/ ) override;
    virtual void TesterRestarted(LTXC::Uxi::TimestampData &&/* Timestamp*/ ) override;
    virtual void StreamChanged(LTXC::Uxi::TimestampData &&/* Timestamp*/ ) override;
    virtual void TesterReady(LTXC::Uxi::TimestampData &&/* Timestamp*/ ) override;
    virtual void AlarmCleared(LTXC::Uxi::TimestampData &&/* Timestamp*/ , uint32_t /* Time*/ , std::string &&/* Description*/ ) override;
    virtual void AlarmSet(LTXC::Uxi::TimestampData &&/* Timestamp*/ , uint32_t /* Time*/ , std::string &&/* Description*/ ) override;
    virtual void TesterStateChanged(LTXC::Uxi::TimestampData &&/* Timestamp*/ , LTXC::Uxi::TesterState /* State*/ ) override;
    virtual void WaferStart(LTXC::Uxi::TimestampData &&/* Timestamp*/ , std::string &&/* WaferId*/ ) override;
    virtual void WaferEnd(LTXC::Uxi::TimestampData &&/* Timestamp*/ , std::string &&/* WaferId*/ ) override;
    virtual void SelectedSitesChanged(LTXC::Uxi::TimestampData &&/* Timestamp*/ , std::vector<bool> &&/* Sites*/ , int32_t /* Module*/ ) override;
    virtual void LoadedSitesChanged(LTXC::Uxi::TimestampData &&/* Timestamp*/ , std::vector<bool> &&/* Sites*/ , int32_t /* Module*/ ) override;
    virtual void TesterRestarting(LTXC::Uxi::TimestampData &&/* Timestamp*/ , std::string &&/* Message*/ ) override;

private:
    std::mutex                  mtx;
    std::condition_variable     condVar;
    std::set<StateCallbackFlag> flagsReceived;
    std::map<StateCallbackFlag, std::vector<std::string>> messages;

    // TODO does CEX need access to the messages or just the flags?
    void messageReceived(StateCallbackFlag flag, std::string&& Message = "")
    {
        std::lock_guard<std::mutex> lck(mtx);
        flagsReceived.insert(flag);
        messages[flag].push_back(Message);
        condVar.notify_one();
    }
};
