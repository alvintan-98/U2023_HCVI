#include "StateCallback.h"
#include "idl/UxiDefs.h"
#include <iostream>
#include <sstream>

using namespace std;
using namespace LTXC;

ostream& operator<<(ostream& out, const LTXC::Uxi::SiteResult& data)
{
    out << "Site:" << data.site;
    if (data.site)
        out << " P/F:" << static_cast<int>(data.pass) << " H:" << data.hardBin << " S:" << data.softBin << " Ser:" << data.serial;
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

string to_string(const LTXC::Uxi::DatalogFilter& filter)
{
    switch (filter) {
        case LTXC::Uxi::DatalogFilter::Clear:
            return string("Clear");
        case LTXC::Uxi::DatalogFilter::Fail:
            return string("Fail");
        case LTXC::Uxi::DatalogFilter::FailFunPat:
            return string("FailFunPat");
        case LTXC::Uxi::DatalogFilter::FailFunWave:
            return string("FailFunWave");
        case LTXC::Uxi::DatalogFilter::On:
            return string("On");
        case LTXC::Uxi::DatalogFilter::Off:
            return string("Off");
        case LTXC::Uxi::DatalogFilter::Trigger:
            return string("Trigger");
    }
    return "";
}

void StateCallbackImpl::ProgramLoading(LTXC::Uxi::TimestampData&&, std::string&& message) {
    cout << __FUNCTION__ << " " << message << endl;
    messageReceived(LTXC::Uxi::StateNotification::ProgramLoading, std::move(message));
}

void StateCallbackImpl::ProgramLoaded(LTXC::Uxi::TimestampData&&, std::string&& message) {
    cout << __FUNCTION__ << " " << message << endl;
    messageReceived(LTXC::Uxi::StateNotification::ProgramLoaded, std::move(message));
}

void StateCallbackImpl::ProgramLoadAborted(LTXC::Uxi::TimestampData&&, std::string&& message) {
    messageReceived(LTXC::Uxi::StateNotification::ProgramLoadAborted, std::move(message));
}

void StateCallbackImpl::ProgramUnloaded(LTXC::Uxi::TimestampData&&) {
    cout << __FUNCTION__ << endl;
    messageReceived(LTXC::Uxi::StateNotification::ProgramUnloaded);
}
void StateCallbackImpl::ProgramLoadFailed(LTXC::Uxi::TimestampData&&, std::string&& message) {
    messageReceived(LTXC::Uxi::StateNotification::ProgramUnloaded, move(message));
}
void StateCallbackImpl::ProgramSaving(LTXC::Uxi::TimestampData&&) {
    messageReceived(LTXC::Uxi::StateNotification::ProgramSaving);
}

void StateCallbackImpl::ProgramSaved(LTXC::Uxi::TimestampData&&, std::string&& message) {
    messageReceived(LTXC::Uxi::StateNotification::ProgramSaved, std::move(message));
}

void StateCallbackImpl::ProgramUnloading(LTXC::Uxi::TimestampData&&) {
    messageReceived(LTXC::Uxi::StateNotification::ProgramUnloading);
}

void StateCallbackImpl::ProgramStarting(LTXC::Uxi::TimestampData&&, std::string&& message) {
    cout << __FUNCTION__ << " " << message << endl;
    messageReceived(LTXC::Uxi::StateNotification::ProgramStarting, std::move(message));
}

void StateCallbackImpl::ProgramResetting(LTXC::Uxi::TimestampData&&) {
    messageReceived(LTXC::Uxi::StateNotification::ProgramResetting);
}

void StateCallbackImpl::ProgramResetDone(LTXC::Uxi::TimestampData&&) {
    messageReceived(LTXC::Uxi::StateNotification::ProgramResetDone);
}

void StateCallbackImpl::FocusCalibrating(LTXC::Uxi::TimestampData&&) {
    messageReceived(LTXC::Uxi::StateNotification::FocusCalibrating);
}

void StateCallbackImpl::PatternLoading(LTXC::Uxi::TimestampData&&) {
    messageReceived(LTXC::Uxi::StateNotification::PatternLoading);
}

void StateCallbackImpl::ResolvingTiming(LTXC::Uxi::TimestampData&&) {
    messageReceived(LTXC::Uxi::StateNotification::ResolvingTiming);
}

void StateCallbackImpl::DatalogFileClosed(LTXC::Uxi::TimestampData&&, std::string&& Type, std::string&& Filename, std::string&& TempFilename) {
    std::string message
        = "Type = " + Type + "\n"
        + "Filename = " + Filename + "\n"
        + "TempFilename = " + TempFilename;
    messageReceived(LTXC::Uxi::StateNotification::DatalogFileClosed, std::move(message));
}

void StateCallbackImpl::DatalogFileOpened(LTXC::Uxi::TimestampData&&, std::string&& Type, std::string&& Filename, std::string&& TempFilename) {
    std::string message
        = "Type = " + Type + "\n"
        + "Filename = " + Filename + "\n"
        + "TempFilename = " + TempFilename;
    messageReceived(LTXC::Uxi::StateNotification::DatalogFileOpened, std::move(message));
}

void StateCallbackImpl::DatalogFilterChanged(LTXC::Uxi::TimestampData &&, LTXC::Uxi::DatalogFilter Filter)
{
    std::string message = "Filter = " + to_string(Filter);
    messageReceived(LTXC::Uxi::StateNotification::DatalogFilterChanged, std::move(message));
}

void StateCallbackImpl::ExpressionChanged(LTXC::Uxi::TimestampData&&, std::string&& ObjectName, std::string&& ExpressionName, std::string&& ExpressionValue, int32_t Site) {
    std::string message
        = "ObjectName = " + ObjectName
        + ", ExpressionName = " + ExpressionName
        + ", ExpressionValue = " + ExpressionValue
        + ", Site = " + std::to_string(Site);
    messageReceived(LTXC::Uxi::StateNotification::ExpressionChanged, std::move(message));
}

void StateCallbackImpl::ObjectChanged(LTXC::Uxi::TimestampData&&, std::string&& ObjectName) {
    std::string message
        = "ObjectName = " + ObjectName;
    messageReceived(LTXC::Uxi::StateNotification::ObjectChanged, std::move(message));
}

void StateCallbackImpl::DatalogFailOverrideFilterChanged(LTXC::Uxi::TimestampData&&) {
    messageReceived(LTXC::Uxi::StateNotification::DatalogFailOverrideFilterChanged);
}

void StateCallbackImpl::BreakpointChanged(LTXC::Uxi::TimestampData&&) {
    messageReceived(LTXC::Uxi::StateNotification::BreakpointChanged);
}

void StateCallbackImpl::FocusCalibrationDone(LTXC::Uxi::TimestampData&&) {
    messageReceived(LTXC::Uxi::StateNotification::FocusCalibrationDone);
}

void StateCallbackImpl::TransferProfile(LTXC::Uxi::TimestampData&&) {
    messageReceived(LTXC::Uxi::StateNotification::TransferProfile);
}

void StateCallbackImpl::ProgramReady(LTXC::Uxi::TimestampData&&) {
    cout << __FUNCTION__ << endl;
    messageReceived(LTXC::Uxi::StateNotification::ProgramReady);
}

void StateCallbackImpl::ProgramRunning(LTXC::Uxi::TimestampData&&) {
    cout << __FUNCTION__ << endl;
    messageReceived(LTXC::Uxi::StateNotification::ProgramRunning);
}

void StateCallbackImpl::ProgramLoadContinuing(LTXC::Uxi::TimestampData&&, std::string&& message) {
    messageReceived(LTXC::Uxi::StateNotification::ProgramLoadContinuing, std::move(message));
}

void StateCallbackImpl::ProgramLoadProgress(LTXC::Uxi::TimestampData&&, int /* Index */, std::string&& message) {
    cout << __FUNCTION__ << " " << message << endl;
    messageReceived(LTXC::Uxi::StateNotification::ProgramLoadProgress, std::move(message));
}

void StateCallbackImpl::ProgramValidating(LTXC::Uxi::TimestampData&&) {
    messageReceived(LTXC::Uxi::StateNotification::ProgramValidating);
}

void StateCallbackImpl::PatternLoadingOnDemand(LTXC::Uxi::TimestampData&&, std::string&& message) {
    messageReceived(LTXC::Uxi::StateNotification::PatternLoadingOnDemand, std::move(message));
}

void StateCallbackImpl::PatternLoadContinuing(LTXC::Uxi::TimestampData&&, std::string&& message) {
    messageReceived(LTXC::Uxi::StateNotification::PatternLoadContinuing, std::move(message));
}

void StateCallbackImpl::ProgramSaveContinuing(LTXC::Uxi::TimestampData&&, std::string&& message) {
    messageReceived(LTXC::Uxi::StateNotification::ProgramSaveContinuing, std::move(message));
}

void StateCallbackImpl::ProgramOverlayContinuing(LTXC::Uxi::TimestampData&&, std::string&& message) {
    messageReceived(LTXC::Uxi::StateNotification::ProgramOverlayContinuing, std::move(message));
}

void StateCallbackImpl::AtBreakpoint(LTXC::Uxi::TimestampData &&/* Timestamp */ , std::string &&Message , int32_t Module ) {
    std::string message
        = Message + ";"
        + "Module = " + std::to_string(Module);
    messageReceived(LTXC::Uxi::StateNotification::AtBreakpoint, std::move(Message));
}

void StateCallbackImpl::SummaryCompleted(LTXC::Uxi::TimestampData&&) {
    messageReceived(LTXC::Uxi::StateNotification::SummaryCompleted);
}

void StateCallbackImpl::OperatorChanged(LTXC::Uxi::TimestampData&&, std::string&& message) {
    messageReceived(LTXC::Uxi::StateNotification::OperatorChanged, std::move(message));
}

void StateCallbackImpl::LotIdChanged(LTXC::Uxi::TimestampData&&, std::string&& message) {
    messageReceived(LTXC::Uxi::StateNotification::LotIdChanged, std::move(message));
}

void StateCallbackImpl::SublotIdChanged(LTXC::Uxi::TimestampData&&, std::string&& message) {
    messageReceived(LTXC::Uxi::StateNotification::SublotIdChanged, std::move(message));
}

void StateCallbackImpl::WaitData(LTXC::Uxi::TimestampData&&) {
    messageReceived(LTXC::Uxi::StateNotification::WaitData);
}

void StateCallbackImpl::FocusCalibrationBeginning(LTXC::Uxi::TimestampData&&) {
    messageReceived(LTXC::Uxi::StateNotification::FocusCalibrationBeginning);
}

void StateCallbackImpl::PowerFault(LTXC::Uxi::TimestampData&&, std::string&& message) {
    messageReceived(LTXC::Uxi::StateNotification::PowerFault, std::move(message));
}

void StateCallbackImpl::LibraryCompiling(LTXC::Uxi::TimestampData&&) {
    messageReceived(LTXC::Uxi::StateNotification::LibraryCompiling);
}

void StateCallbackImpl::LibraryCompiled(LTXC::Uxi::TimestampData&&) {
    messageReceived(LTXC::Uxi::StateNotification::LibraryCompiled);
}

void StateCallbackImpl::RobotChanged(LTXC::Uxi::TimestampData&&, std::string&& message) {
    messageReceived(LTXC::Uxi::StateNotification::RobotChanged, std::move(message));
}

void StateCallbackImpl::PatternCompiling(LTXC::Uxi::TimestampData&&) {
    messageReceived(LTXC::Uxi::StateNotification::PatternCompiling);
}

void StateCallbackImpl::PatternCompiled(LTXC::Uxi::TimestampData&&) {
    messageReceived(LTXC::Uxi::StateNotification::PatternCompiled);
}

void StateCallbackImpl::OpVarSet(LTXC::Uxi::TimestampData&&) {
    messageReceived(LTXC::Uxi::StateNotification::OpVarSet);
}

void StateCallbackImpl::ProgramRunDone(LTXC::Uxi::TimestampData&&, std::vector<LTXC::Uxi::SiteResult>&& results) {
    cout << __FUNCTION__ << endl;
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
    messageReceived(LTXC::Uxi::StateNotification::ProgramRunDone, message.str());
}

void StateCallbackImpl::TesterRestarted(LTXC::Uxi::TimestampData&&) {
    cout << __FUNCTION__ << endl;
    messageReceived(LTXC::Uxi::StateNotification::TesterRestarted);
}

void StateCallbackImpl::StreamChanged(LTXC::Uxi::TimestampData&&) {
    messageReceived(LTXC::Uxi::StateNotification::StreamChanged);
}

void StateCallbackImpl::TesterReady(LTXC::Uxi::TimestampData&&) {
    cout << __FUNCTION__ << endl;
    messageReceived(LTXC::Uxi::StateNotification::TesterReady);
}

void StateCallbackImpl::AlarmCleared(LTXC::Uxi::TimestampData&&, uint32_t Time, std::string&& Description) {
    std::string message
        = "Time = " + std::to_string(Time) + "\n"
        + "Description = \"" + Description + "\"";
    messageReceived(LTXC::Uxi::StateNotification::AlarmCleared, std::move(message));
}

void StateCallbackImpl::AlarmSet(LTXC::Uxi::TimestampData&&, uint32_t Time, std::string&& Description) {
    std::string message
        = "Time = " + std::to_string(Time) + "\n"
        + "Description = \"" + Description + "\"";
    messageReceived(LTXC::Uxi::StateNotification::AlarmSet, std::move(message));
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
    messageReceived(LTXC::Uxi::StateNotification::TesterStateChanged, std::move(message));
}

void StateCallbackImpl::WaferStart(LTXC::Uxi::TimestampData&&, std::string&& WaferId) {
    std::string message
        = "WaferId = " + WaferId;
    messageReceived(LTXC::Uxi::StateNotification::WaferStart, std::move(message));
}

void StateCallbackImpl::WaferEnd(LTXC::Uxi::TimestampData&&, std::string&& WaferId) {
    std::string message
        = "WaferId = " + WaferId;
    messageReceived(LTXC::Uxi::StateNotification::WaferEnd, std::move(message));
}

void StateCallbackImpl::LotStart(LTXC::Uxi::TimestampData&&, std::string&& LotId) {
    std::string message
        = "LotId = " + LotId;
    messageReceived(LTXC::Uxi::StateNotification::LotStart, std::move(message));
}

void StateCallbackImpl::LotEnd(LTXC::Uxi::TimestampData&&, std::string&& LotId) {
    std::string message
        = "LotId = " + LotId;
    messageReceived(LTXC::Uxi::StateNotification::LotEnd, std::move(message));
}

void StateCallbackImpl::SelectedSitesChanged(LTXC::Uxi::TimestampData&&, std::vector<bool>&& Sites, int32_t Module) {
    std::string message = "Sites = {";
    for (unsigned i = 0; i < Sites.size(); i++) {
        message += (i ? ", " : "") + to_string(Sites[i]);
    }
    message += "}\n";
    message += "Module = " + std::to_string(Module);
    messageReceived(LTXC::Uxi::StateNotification::SelectedSitesChanged, std::move(message));
}

void StateCallbackImpl::LoadedSitesChanged(LTXC::Uxi::TimestampData&&, std::vector<bool>&& Sites, int32_t Module) {
    std::string message = "Sites = {";
    for (unsigned i = 0; i < Sites.size(); i++) {
        message += (i ? ", " : "") + to_string(Sites[i]);
    }
    message += "}\n";
    message += "Module = " + std::to_string(Module);
    messageReceived(LTXC::Uxi::StateNotification::LoadedSitesChanged, std::move(message));
}

void StateCallbackImpl::TesterRestarting(LTXC::Uxi::TimestampData&&, std::string&& Message) {
    messageReceived(LTXC::Uxi::StateNotification::TesterRestarting, std::move(Message));
}

