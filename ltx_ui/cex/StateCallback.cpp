#include "StateCallback.h"
#include <iostream>
#include <sstream>

using namespace std;
using namespace LTXC;

ostream& operator<<(ostream& out, const LTXC::Uxi::SiteResult& data)
{
    out << "Site:" << data.site << " P/F:" << static_cast<int>(data.pass) << " H:" << data.hardBin << " S:" << data.softBin << " Ser:" << data.serial;
    return out;
}

template <class T>
ostream& operator<<(ostream& out, std::vector<T> const& vec)
{
    out << "[";
    int not_first = 0;
    for (auto data : vec)
    {
        out << (not_first++ ? ", " : "") << data;
    }
    out << "]";
    return out;
}

void StateCallbackImpl::ProgramLoading(LTXC::Uxi::TimestampData&&, std::string&& message) {
    messageReceived(StateCallbackFlag::ProgramLoading, std::move(message));
}

void StateCallbackImpl::ProgramLoaded(LTXC::Uxi::TimestampData&&, std::string&& message) {
    messageReceived(StateCallbackFlag::ProgramLoaded, std::move(message));
}

void StateCallbackImpl::ProgramLoadAborted(LTXC::Uxi::TimestampData&&, std::string&& message) {
    messageReceived(StateCallbackFlag::ProgramLoadAborted, std::move(message));
}

void StateCallbackImpl::ProgramUnloaded(LTXC::Uxi::TimestampData&&) {
    messageReceived(StateCallbackFlag::ProgramUnloaded);
}
void StateCallbackImpl::ProgramLoadFailed(LTXC::Uxi::TimestampData&&, std::string&& message) {
    messageReceived(StateCallbackFlag::ProgramUnloaded, move(message));
}
void StateCallbackImpl::ProgramSaving(LTXC::Uxi::TimestampData&&) {
    messageReceived(StateCallbackFlag::ProgramSaving);
}

void StateCallbackImpl::ProgramSaved(LTXC::Uxi::TimestampData&&, std::string&& message) {
    messageReceived(StateCallbackFlag::ProgramSaved, std::move(message));
}

void StateCallbackImpl::ProgramUnloading(LTXC::Uxi::TimestampData&&) {
    messageReceived(StateCallbackFlag::ProgramUnloading);
}

void StateCallbackImpl::ProgramStarting(LTXC::Uxi::TimestampData&&, std::string&& message) {
    messageReceived(StateCallbackFlag::ProgramStarting, std::move(message));
}

void StateCallbackImpl::ProgramResetting(LTXC::Uxi::TimestampData&&) {
    messageReceived(StateCallbackFlag::ProgramResetting);
}

void StateCallbackImpl::ProgramResetDone(LTXC::Uxi::TimestampData&&) {
    messageReceived(StateCallbackFlag::ProgramResetDone);
}

void StateCallbackImpl::FocusCalibrating(LTXC::Uxi::TimestampData&&) {
    messageReceived(StateCallbackFlag::FocusCalibrating);
}

void StateCallbackImpl::PatternLoading(LTXC::Uxi::TimestampData&&) {
    messageReceived(StateCallbackFlag::PatternLoading);
}

void StateCallbackImpl::ResolvingTiming(LTXC::Uxi::TimestampData&&) {
    messageReceived(StateCallbackFlag::ResolvingTiming);
}

void StateCallbackImpl::DatalogFileClosed(LTXC::Uxi::TimestampData&&, std::string&& Type, std::string&& Filename, std::string&& TempFilename) {
    std::string message
        = "Type = " + Type + "\n"
        + "Filename = " + Filename + "\n"
        + "TempFilename = " + TempFilename;
    messageReceived(StateCallbackFlag::DatalogFileClosed, std::move(message));
}

void StateCallbackImpl::DatalogFileOpened(LTXC::Uxi::TimestampData&&, std::string&& Type, std::string&& Filename, std::string&& TempFilename) {
    std::string message
        = "Type = " + Type + "\n"
        + "Filename = " + Filename + "\n"
        + "TempFilename = " + TempFilename;
    messageReceived(StateCallbackFlag::DatalogFileOpened, std::move(message));
}

void StateCallbackImpl::ExpressionChanged(LTXC::Uxi::TimestampData&&, std::string&& ObjectName, std::string&& ExpressionName, std::string&& ExpressionValue, int32_t Site) {
    std::string message
        = "ObjectName = " + ObjectName + "\n"
        + "ExpressionName = " + ExpressionName + "\n"
        + "ExpressionValue = " + ExpressionValue + "\n"
        + "Site = " + std::to_string(Site);
    messageReceived(StateCallbackFlag::ExpressionChanged, std::move(message));
}

void StateCallbackImpl::ObjectChanged(LTXC::Uxi::TimestampData&&, std::string&& ObjectName) {
    std::string message
        = "ObjectName = " + ObjectName;
    messageReceived(StateCallbackFlag::ObjectChanged, std::move(message));
}

void StateCallbackImpl::DatalogFailOverrideFilterChanged(LTXC::Uxi::TimestampData&&) {
    messageReceived(StateCallbackFlag::DatalogFailOverrideFilterChanged);
}

void StateCallbackImpl::BreakpointChanged(LTXC::Uxi::TimestampData&&) {
    messageReceived(StateCallbackFlag::BreakpointChanged);
}

void StateCallbackImpl::FocusCalibrationDone(LTXC::Uxi::TimestampData&&) {
    messageReceived(StateCallbackFlag::FocusCalibrationDone);
}

void StateCallbackImpl::TransferProfile(LTXC::Uxi::TimestampData&&) {
    messageReceived(StateCallbackFlag::TransferProfile);
}

void StateCallbackImpl::ProgramReady(LTXC::Uxi::TimestampData&&) {
    messageReceived(StateCallbackFlag::ProgramReady);
}

void StateCallbackImpl::ProgramRunning(LTXC::Uxi::TimestampData&&) {
    messageReceived(StateCallbackFlag::ProgramRunning);
}

void StateCallbackImpl::ProgramLoadContinuing(LTXC::Uxi::TimestampData&&, std::string&& message) {
    messageReceived(StateCallbackFlag::ProgramLoadContinuing, std::move(message));
}

void StateCallbackImpl::ProgramValidating(LTXC::Uxi::TimestampData&&) {
    messageReceived(StateCallbackFlag::ProgramValidating);
}

void StateCallbackImpl::PatternLoadingOnDemand(LTXC::Uxi::TimestampData&&, std::string&& message) {
    messageReceived(StateCallbackFlag::PatternLoadingOnDemand, std::move(message));
}

void StateCallbackImpl::PatternLoadContinuing(LTXC::Uxi::TimestampData&&, std::string&& message) {
    messageReceived(StateCallbackFlag::PatternLoadContinuing, std::move(message));
}

void StateCallbackImpl::ProgramSaveContinuing(LTXC::Uxi::TimestampData&&, std::string&& message) {
    messageReceived(StateCallbackFlag::ProgramSaveContinuing, std::move(message));
}

void StateCallbackImpl::ProgramOverlayContinuing(LTXC::Uxi::TimestampData&&, std::string&& message) {
    messageReceived(StateCallbackFlag::ProgramOverlayContinuing, std::move(message));
}

void StateCallbackImpl::AtBreakpoint(LTXC::Uxi::TimestampData&&, std::string&& message, int32_t /* Module */) {
    messageReceived(StateCallbackFlag::AtBreakpoint, std::move(message));
}

void StateCallbackImpl::SummaryCompleted(LTXC::Uxi::TimestampData&&) {
    messageReceived(StateCallbackFlag::SummaryCompleted);
}

void StateCallbackImpl::OperatorChanged(LTXC::Uxi::TimestampData&&, std::string&& message) {
    messageReceived(StateCallbackFlag::OperatorChanged, std::move(message));
}

void StateCallbackImpl::LotIdChanged(LTXC::Uxi::TimestampData&&, std::string&& message) {
    messageReceived(StateCallbackFlag::LotIdChanged, std::move(message));
}

void StateCallbackImpl::SublotIdChanged(LTXC::Uxi::TimestampData&&, std::string&& message) {
    messageReceived(StateCallbackFlag::SublotIdChanged, std::move(message));
}

void StateCallbackImpl::WaitData(LTXC::Uxi::TimestampData&&) {
    messageReceived(StateCallbackFlag::WaitData);
}

void StateCallbackImpl::FocusCalibrationBeginning(LTXC::Uxi::TimestampData&&) {
    messageReceived(StateCallbackFlag::FocusCalibrationBeginning);
}

void StateCallbackImpl::PowerFault(LTXC::Uxi::TimestampData&&, std::string&& message) {
    messageReceived(StateCallbackFlag::PowerFault, std::move(message));
}

void StateCallbackImpl::LibraryCompiling(LTXC::Uxi::TimestampData&&) {
    messageReceived(StateCallbackFlag::LibraryCompiling);
}

void StateCallbackImpl::LibraryCompiled(LTXC::Uxi::TimestampData&&) {
    messageReceived(StateCallbackFlag::LibraryCompiled);
}

void StateCallbackImpl::RobotChanged(LTXC::Uxi::TimestampData&&, std::string&& message) {
    messageReceived(StateCallbackFlag::RobotChanged, std::move(message));
}

void StateCallbackImpl::PatternCompiling(LTXC::Uxi::TimestampData&&) {
    messageReceived(StateCallbackFlag::PatternCompiling);
}

void StateCallbackImpl::PatternCompiled(LTXC::Uxi::TimestampData&&) {
    messageReceived(StateCallbackFlag::PatternCompiled);
}

void StateCallbackImpl::OpVarSet(LTXC::Uxi::TimestampData&&) {
    messageReceived(StateCallbackFlag::OpVarSet);
}

void StateCallbackImpl::ProgramRunDone(LTXC::Uxi::TimestampData&&, std::vector<LTXC::Uxi::SiteResult>&& results) {
    /*
     * struct SiteResult
     * {
     *     int site;
     *     int serial;
     *     int softBin;
     *     int hardBin;
     *     int pass;     // -1 for untested, 0 for fail, 1 for pass following Ghost.cxx
     * };
     */
    ostringstream message;
    message << results;
    // cout << message.str() << endl;
    messageReceived(StateCallbackFlag::ProgramRunDone, message.str());
}

void StateCallbackImpl::TesterRestarted(LTXC::Uxi::TimestampData&&) {
    printf("\nCEX: Exiting because tester went down\n");
    exit(0);
}

void StateCallbackImpl::StreamChanged(LTXC::Uxi::TimestampData&&) {
    messageReceived(StateCallbackFlag::StreamChanged);
}

void StateCallbackImpl::TesterReady(LTXC::Uxi::TimestampData&&) {
    messageReceived(StateCallbackFlag::TesterReady);
}

void StateCallbackImpl::AlarmCleared(LTXC::Uxi::TimestampData&&, uint32_t Time, std::string&& Description) {
    std::string message
        = "Time = " + std::to_string(Time) + "\n"
        + "Description = \"" + Description + "\"";
    messageReceived(StateCallbackFlag::AlarmCleared, std::move(message));
}

void StateCallbackImpl::AlarmSet(LTXC::Uxi::TimestampData&&, uint32_t Time, std::string&& Description) {
    std::string message
        = "Time = " + std::to_string(Time) + "\n"
        + "Description = \"" + Description + "\"";
    messageReceived(StateCallbackFlag::AlarmSet, std::move(message));
}

void StateCallbackImpl::TesterStateChanged(LTXC::Uxi::TimestampData&&, LTXC::Uxi::TesterState testerState) {
    std::string message = "testerState = ";
    switch (testerState) {
        case LTXC::Uxi::TesterState::Paused:
            message += "Paused";
            break;
        case LTXC::Uxi::TesterState::Resumed:
            message += "Resumed";
            break;
        case LTXC::Uxi::TesterState::PollingStarted:
            message += "PollingStarted";
            break;
        case LTXC::Uxi::TesterState::PollingStopped:
            message += "PollingStopped";
            break;
        default:
            message += "UNKNOWN";
            break;
    }
    messageReceived(StateCallbackFlag::TesterStateChanged, std::move(message));
}

void StateCallbackImpl::WaferStart(LTXC::Uxi::TimestampData&&, std::string&& WaferId) {
    std::string message
        = "WaferId = " + WaferId;
    messageReceived(StateCallbackFlag::WaferStart, std::move(message));
}

void StateCallbackImpl::WaferEnd(LTXC::Uxi::TimestampData&&, std::string&& WaferId) {
    std::string message
        = "WaferId = " + WaferId;
    messageReceived(StateCallbackFlag::WaferEnd, std::move(message));
}

void StateCallbackImpl::LotStart(LTXC::Uxi::TimestampData&&, std::string&& LotId) {
    std::string message
        = "LotId = " + LotId;
    messageReceived(StateCallbackFlag::LotStart, std::move(message));
}

void StateCallbackImpl::LotEnd(LTXC::Uxi::TimestampData&&, std::string&& LotId) {
    std::string message
        = "LotId = " + LotId;
    messageReceived(StateCallbackFlag::LotEnd, std::move(message));
}

void StateCallbackImpl::SelectedSitesChanged(LTXC::Uxi::TimestampData&&, std::vector<bool>&& Sites, int32_t Module) {
    std::string message = "Sites = {";
    for (unsigned i = 0; i < Sites.size(); i++) {
        message += (i ? ", " : "") + to_string(Sites[i]);
    }
    message += "}\n";
    message += "Module = " + std::to_string(Module);
    messageReceived(StateCallbackFlag::SelectedSitesChanged, std::move(message));
}

void StateCallbackImpl::LoadedSitesChanged(LTXC::Uxi::TimestampData&&, std::vector<bool>&& Sites, int32_t Module) {
    std::string message = "Sites = {";
    for (unsigned i = 0; i < Sites.size(); i++) {
        message += (i ? ", " : "") + to_string(Sites[i]);
    }
    message += "}\n";
    message += "Module = " + std::to_string(Module);
    messageReceived(StateCallbackFlag::LoadedSitesChanged, std::move(message));
}

void StateCallbackImpl::TesterRestarting(LTXC::Uxi::TimestampData&&, std::string&& Message) {
    printf("\nCEX: Exiting because tester went down\n");
    exit(0);
}
