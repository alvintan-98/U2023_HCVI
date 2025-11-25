#include "uxi/Uxi.h"
#include <condition_variable>


class StateCallback : public LTXC::Uxi::StateCallbackServant
{
public:
    void clear();
    void waitFor(bool (StateCallback::*predicate)());

    bool isProgramLoading();
    bool isProgramLoaded();
    bool isProgramUnloaded();
    bool isProgramSaving();
    bool isProgramSaved();
    bool isProgramReady();
    bool isProgramRunning();
    bool isProgramLoadContinuing();
    bool isProgramSaveContinuing();
    bool isStreamChanged();

    void ProgramLoading(std::string &&message) override;
    void ProgramLoaded(std::string &&message) override;
    void ProgramLoadAborted(std::string &&message) override {}
    void ProgramUnloaded() override;
    void ProgramSaving() override;
    void ProgramSaved(std::string &&message) override;
    void ProgramUnloading() override {}
    void ProgramStarting(std::string &&message) override {}
    void ProgramResetting() override {}
    void ProgramResetDone() override {}
    void FocusCalibrating() override {}
    void PatternLoading() override {}
    void ResolvingTiming() override {}
    void DatalogFileClosed(std::string &&Type, std::string &&Filename, std::string &&TempFilename) override {}
    void DatalogFileOpened(std::string &&Type, std::string &&Filename, std::string &&TempFilename) override {}
    void ExpressionChanged(std::string &&ObjectName, std::string &&ExpressionName, std::string &&ExpressionValue, int32_t Site) override {}
    void ObjectChanged(std::string &&ObjectName) override {}
    void DatalogFailOverrideFilterChanged() override {}
    void BreakpointChanged() override {}
    void FocusCalibrationDone() override {}
    void TransferProfile() override {}
    void ProgramReady() override;
    void ProgramRunning() override;
    void ProgramLoadContinuing(std::string &&message) override;
    void ProgramValidating() override {}
    void PatternLoadingOnDemand(std::string &&message) override {}
    void PatternLoadContinuing(std::string &&message) override {}
    void ProgramSaveContinuing(std::string &&message) override;
    void ProgramOverlayContinuing(std::string &&message) override {}
    void AtBreakpoint(std::string &&message) override {}
    void SummaryCompleted() override {}
    void OperatorChanged(std::string &&message) override {}
    void LotIdChanged(std::string &&message) override {}
    void SublotIdChanged(std::string &&message) override {}
    void WaitData() override {}
    void FocusCalibrationBeginning() override {}
    void PowerFault(std::string &&message) override {}
    void LibraryCompiling() override {}
    void LibraryCompiled() override {}
    void RobotChanged(std::string &&message) override {}
    void PatternCompiling() override {}
    void PatternCompiled() override {}
    void OpVarSet() override {}
    void ProgramRunDone(std::vector<LTXC::Uxi::SiteResult> &&results) override {}
    void TesterRestarted() override {}
    void StreamChanged() override;
    void TesterReady() override {}
    void GemRunning() override {}
    void AlarmCleared(uint32_t Time, std::string &&Description) override {}
    void AlarmSet(uint32_t Time, std::string &&Description) override {}
    void TesterStateChanged(LTXC::Uxi::TesterState testerState) override {}
    void WaferStart(std::string &&WaferId) override {}
    void WaferEnd(std::string &&WaferId) override {}
    void LotStart(std::string &&LotId) override {}
    void LotEnd(std::string &&LotId) override {}
    void SelectedSitesChanged(std::vector<bool> &&Sites, int32_t Module) override {}
    void LoadedSitesChanged(std::vector<bool> &&Sites, int32_t Module) override {}
    void TesterRestarting(std::string &&Message) override {}
    void GemLinkStateChanged(LTXC::Uxi::GemLinkState LinkState, std::string &&Message) override {}
    void GemControlStateChanged(LTXC::Uxi::GemControlState ControlState, std::string &&Message) override {}
    void GemSpoolStateChanged(LTXC::Uxi::GemSpoolState SpoolState, std::string &&Message) override {}
    void GemTerminalMessage(std::string &&Message, uint32_t MessageID) override {}
    void DecodeRecipe(std::string &&Recipe) override {}
    bool RecipeDecodeAvailable(std::string &&Recipe) override {return false ;}
    void RecipeStatus(LTXC::Uxi::RecipeParseStatus ParseStatus) override {}

private:
    std::mutex mtx;
    std::condition_variable condVar;

    bool programLoading;
    bool programLoaded;
    bool programUnloaded;
    bool programSaving;
    bool programSaved;
    bool programReady;
    bool programRunning;
    bool programLoadContinuing;
    bool programSaveContinuing;
    bool streamChanged;
};

