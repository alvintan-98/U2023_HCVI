#pragma once
#include "uxi/Uxi.h"
#include <condition_variable>
#include <iostream>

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

class StateCallback : public LTXC::Uxi::StateCallbackServant
{
public:
    void clear()
    {
        std::lock_guard<std::mutex> lock(mtx);
        flagsReceived.clear();
        messages.clear();
    }
    void clear(StateCallbackFlag flag)
    {
        std::lock_guard<std::mutex> lock(mtx);
        flagsReceived.erase(flag);
        messages.erase(flag);
    }
    bool haveFlag(StateCallbackFlag flag)
    {
        std::lock_guard<std::mutex> lock(mtx);
        return (flagsReceived.count(flag) != 0);
    }
    void waitFor(StateCallbackFlag flag)
    {
        std::unique_lock<std::mutex> lock(mtx);

        while ((flagsReceived.count(flag) == 0)) {
            condVar.wait(lock);
        }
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

    void ProgramLoading(LTXC::Uxi::TimestampData&&, std::string&& message) override;
    void ProgramLoaded(LTXC::Uxi::TimestampData&&, std::string&& message) override;
    void ProgramLoadAborted(LTXC::Uxi::TimestampData&&, std::string&& message) override;
    void ProgramUnloaded(LTXC::Uxi::TimestampData&&) override;
    void ProgramSaving(LTXC::Uxi::TimestampData&&) override;
    void ProgramSaved(LTXC::Uxi::TimestampData&&, std::string&& message) override;
    void ProgramUnloading(LTXC::Uxi::TimestampData&&) override;
    void ProgramStarting(LTXC::Uxi::TimestampData&&, std::string&& message) override;
    void ProgramResetting(LTXC::Uxi::TimestampData&&) override;
    void ProgramResetDone(LTXC::Uxi::TimestampData&&) override;
    void FocusCalibrating(LTXC::Uxi::TimestampData&&) override;
    void PatternLoading(LTXC::Uxi::TimestampData&&) override;
    void ResolvingTiming(LTXC::Uxi::TimestampData&&) override;
    void DatalogFileClosed(LTXC::Uxi::TimestampData&&, std::string&& Type, std::string&& Filename, std::string&& TempFilename) override;
    void DatalogFileOpened(LTXC::Uxi::TimestampData&&, std::string&& Type, std::string&& Filename, std::string&& TempFilename) override;
    void ExpressionChanged(LTXC::Uxi::TimestampData&&, std::string&& ObjectName, std::string&& ExpressionName, std::string&& ExpressionValue, int32_t Site) override;
    void ObjectChanged(LTXC::Uxi::TimestampData&&, std::string&& ObjectName) override;
    void DatalogFailOverrideFilterChanged(LTXC::Uxi::TimestampData&&) override;
    void BreakpointChanged(LTXC::Uxi::TimestampData&&) override;
    void FocusCalibrationDone(LTXC::Uxi::TimestampData&&) override;
    void TransferProfile(LTXC::Uxi::TimestampData&&) override;
    void ProgramReady(LTXC::Uxi::TimestampData&&) override;
    void ProgramRunning(LTXC::Uxi::TimestampData&&) override;
    void ProgramLoadContinuing(LTXC::Uxi::TimestampData&&, std::string&& message) override;
    void ProgramValidating(LTXC::Uxi::TimestampData&&) override;
    void PatternLoadingOnDemand(LTXC::Uxi::TimestampData&&, std::string&& message) override;
    void PatternLoadContinuing(LTXC::Uxi::TimestampData&&, std::string&& message) override;
    void ProgramSaveContinuing(LTXC::Uxi::TimestampData&&, std::string&& message) override;
    void ProgramOverlayContinuing(LTXC::Uxi::TimestampData&&, std::string&& message) override;
    void AtBreakpoint(LTXC::Uxi::TimestampData&&, std::string&& message, int32_t Module) override;
    void SummaryCompleted(LTXC::Uxi::TimestampData&&) override;
    void OperatorChanged(LTXC::Uxi::TimestampData&&, std::string&& message) override;
    void LotIdChanged(LTXC::Uxi::TimestampData&&, std::string&& message) override;
    void SublotIdChanged(LTXC::Uxi::TimestampData&&, std::string&& message) override;
    void WaitData(LTXC::Uxi::TimestampData&&) override;
    void FocusCalibrationBeginning(LTXC::Uxi::TimestampData&&) override;
    void PowerFault(LTXC::Uxi::TimestampData&&, std::string&& message) override;
    void LibraryCompiling(LTXC::Uxi::TimestampData&&) override;
    void LibraryCompiled(LTXC::Uxi::TimestampData&&) override;
    void RobotChanged(LTXC::Uxi::TimestampData&&, std::string&& message) override;
    void PatternCompiling(LTXC::Uxi::TimestampData&&) override;
    void PatternCompiled(LTXC::Uxi::TimestampData&&) override;
    void OpVarSet(LTXC::Uxi::TimestampData&&) override;
    void ProgramRunDone(LTXC::Uxi::TimestampData&&, std::vector<LTXC::Uxi::SiteResult>&& results) override;
    void TesterRestarted(LTXC::Uxi::TimestampData&&) override;
    void StreamChanged(LTXC::Uxi::TimestampData&&) override;
    void TesterReady(LTXC::Uxi::TimestampData&&) override;
    void AlarmCleared(LTXC::Uxi::TimestampData&&, uint32_t Time, std::string&& Description) override;
    void AlarmSet(LTXC::Uxi::TimestampData&&, uint32_t Time, std::string&& Description) override;
    void TesterStateChanged(LTXC::Uxi::TimestampData&&, LTXC::Uxi::TesterState testerState) override;
    void WaferStart(LTXC::Uxi::TimestampData&&, std::string&& WaferId) override;
    void WaferEnd(LTXC::Uxi::TimestampData&&, std::string&& WaferId) override;
    void LotStart(LTXC::Uxi::TimestampData&&, std::string&& LotId) override;
    void LotEnd(LTXC::Uxi::TimestampData&&, std::string&& LotId) override;
    void SelectedSitesChanged(LTXC::Uxi::TimestampData&&, std::vector<bool>&& Sites, int32_t Module) override;
    void LoadedSitesChanged(LTXC::Uxi::TimestampData&&, std::vector<bool>&& Sites, int32_t Module) override;
    void TesterRestarting(LTXC::Uxi::TimestampData&&, std::string&& Message) override;

private:
    std::mutex                                           mtx;
    std::condition_variable                              condVar;
    std::set<StateCallbackFlag>                          flagsReceived;
    std::map<StateCallbackFlag, std::queue<std::string>> messages;

    void messageReceived(StateCallbackFlag flag, std::string&& Message = "")
    {
        std::lock_guard<std::mutex> lck(mtx);
        flagsReceived.insert(flag);
        messages[flag].push(Message);
        condVar.notify_one();
    }
};

enum class ProgramEventsCallbackFlag
{
    NoFlag = -1,
    TesterOs,
    LotStart,
    RunStart,
    RunSummary,
    StartOfTest,
    EndOfTest,
    TestData,
    TestProgramLoad,
    FileChange,
    Configuration
};

class ProgramEventsCallback : public LTXC::Uxi::ProgramEventsCallbackServant
{
public:
    void clear()
    {
        std::lock_guard<std::mutex> lock(mtx);
        flagsReceived.clear();
        messages.clear();
    }
    void clear(ProgramEventsCallbackFlag flag)
    {
        std::lock_guard<std::mutex> lock(mtx);
        flagsReceived.erase(flag);
        messages.erase(flag);
    }
    bool haveFlag(ProgramEventsCallbackFlag flag)
    {
        std::lock_guard<std::mutex> lock(mtx);
        return (flagsReceived.count(flag) != 0);
    }
    void waitFor(ProgramEventsCallbackFlag flag)
    {
        std::unique_lock<std::mutex> lock(mtx);

        while ((flagsReceived.count(flag) == 0)) {
            condVar.wait(lock);
        }
    }
    std::string getLastMessage(ProgramEventsCallbackFlag flag)
    {
        std::lock_guard<std::mutex> lock(mtx);
        return messages[flag].back();
    }
    std::string getFirstMessage(ProgramEventsCallbackFlag flag)
    {
        std::lock_guard<std::mutex> lock(mtx);
        return messages[flag].front();
    }

    ProgramEventsCallback() {}
    virtual ~ProgramEventsCallback() {}

    void testerOs(LTXC::Uxi::TesterOsData &&/* data*/ ) override;
    void lotStart(LTXC::Uxi::LotStartData &&/* data*/ ) override;
    void runStart(LTXC::Uxi::RunStartData &&/* data*/ ) override;
    void runSummary(LTXC::Uxi::RunSummaryData &&/* data*/ ) override;
    void startOfTest(LTXC::Uxi::StartOfTestData &&/* data*/ ) override;
    void endOfTest(LTXC::Uxi::EndOfTestData &&/* data*/ ) override;
    void testData(LTXC::Uxi::TestDataData &&/* data*/ ) override;
    void testProgramLoad(LTXC::Uxi::TestProgramLoadData &&/* data*/ ) override;
    void fileChange(LTXC::Uxi::FileChangeData &&/* data*/ ) override;
    void configuration(LTXC::Uxi::ConfigurationData &&/* data*/ ) override;

private:
    std::mutex                                           mtx;
    std::condition_variable                              condVar;
    std::set<ProgramEventsCallbackFlag>                          flagsReceived;
    std::map<ProgramEventsCallbackFlag, std::queue<std::string>> messages;

    void messageReceived(ProgramEventsCallbackFlag flag, std::string&& Message = "")
    {
        std::lock_guard<std::mutex> lck(mtx);
        flagsReceived.insert(flag);
        messages[flag].push(Message);
        condVar.notify_one();
    }
};
