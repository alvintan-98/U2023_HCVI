#pragma once
#include "uxi/Uxi.h"
#include <atomic>

class UTStateCallback : public LTXC::Uxi::StateCallbackServant
{
public:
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
    void DatalogFilterChanged(LTXC::Uxi::TimestampData&&, LTXC::Uxi::DatalogFilter Filter) override;
    void DatalogFailOverrideFilterChanged(LTXC::Uxi::TimestampData&&) override;
    void BreakpointChanged(LTXC::Uxi::TimestampData&&) override;
    void FocusCalibrationDone(LTXC::Uxi::TimestampData&&) override;
    void TransferProfile(LTXC::Uxi::TimestampData&&) override;
    void ProgramReady(LTXC::Uxi::TimestampData&&) override;
    void ProgramRunning(LTXC::Uxi::TimestampData&&) override;
    void ProgramLoadContinuing(LTXC::Uxi::TimestampData&&, std::string&& message) override;
    void ProgramLoadProgress(LTXC::Uxi::TimestampData&& /* Timestamp */, int Index, std::string&& /* Message */) override;
    void ProgramValidating(LTXC::Uxi::TimestampData&&) override;
    void PatternLoadingOnDemand(LTXC::Uxi::TimestampData&&, std::string&& message) override;
    void PatternLoadContinuing(LTXC::Uxi::TimestampData&&, std::string&& message) override;
    void ProgramSaveContinuing(LTXC::Uxi::TimestampData&&, std::string&& message) override;
    void ProgramOverlayContinuing(LTXC::Uxi::TimestampData&&, std::string&& message) override;
    void AtBreakpoint(LTXC::Uxi::TimestampData&&, std::string&& message, int Module) override;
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

    static std::atomic<unsigned int> programRunDoneCount;
    static void ResetProgramRunDoneCount()
    {
        programRunDoneCount = 0;
    }

private:
    std::mutex mtx;
};
