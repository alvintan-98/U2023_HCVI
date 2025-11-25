#include "StateCallback.h"
#include "idl/UxiDefs.h"
#include <iostream>

using namespace std;
using namespace LTXC;

std::ostream & operator<<(std::ostream & strm, LTXC::Uxi::StateNotification flag)
{
    switch (flag)
    {
    case LTXC::Uxi::StateNotification::NoFlag: strm << "NoFlag"; break;
    case LTXC::Uxi::StateNotification::ProgramLoading: strm << "ProgramLoading"; break;
    case LTXC::Uxi::StateNotification::ProgramLoaded: strm << "ProgramLoaded"; break;
    case LTXC::Uxi::StateNotification::ProgramLoadAborted: strm << "ProgramLoadAborted"; break;
    case LTXC::Uxi::StateNotification::ProgramUnloaded: strm << "ProgramUnloaded"; break;
    case LTXC::Uxi::StateNotification::ProgramSaving: strm << "ProgramSaving"; break;
    case LTXC::Uxi::StateNotification::ProgramSaved: strm << "ProgramSaved"; break;
    case LTXC::Uxi::StateNotification::ProgramUnloading: strm << "ProgramUnloading"; break;
    case LTXC::Uxi::StateNotification::ProgramLoadFailed: strm << "ProgramLoadFailed"; break;
    case LTXC::Uxi::StateNotification::ProgramStarting: strm << "ProgramStarting"; break;
    case LTXC::Uxi::StateNotification::ProgramResetting: strm << "ProgramResetting"; break;
    case LTXC::Uxi::StateNotification::ProgramResetDone: strm << "ProgramResetDone"; break;
    case LTXC::Uxi::StateNotification::FocusCalibrating: strm << "FocusCalibrating"; break;
    case LTXC::Uxi::StateNotification::PatternLoading: strm << "PatternLoading"; break;
    case LTXC::Uxi::StateNotification::ResolvingTiming: strm << "ResolvingTiming"; break;
    case LTXC::Uxi::StateNotification::DatalogFileClosed: strm << "DatalogFileClosed"; break;
    case LTXC::Uxi::StateNotification::DatalogFileOpened: strm << "DatalogFileOpened"; break;
    case LTXC::Uxi::StateNotification::ExpressionChanged: strm << "ExpressionChanged"; break;
    case LTXC::Uxi::StateNotification::ObjectChanged: strm << "ObjectChanged"; break;
    case LTXC::Uxi::StateNotification::DatalogFilterChanged: strm << "DatalogFilterChanged"; break;
    case LTXC::Uxi::StateNotification::DatalogFailOverrideFilterChanged: strm << "DatalogFailOverrideFilterChanged"; break;
    case LTXC::Uxi::StateNotification::BreakpointChanged: strm << "BreakpointChanged"; break;
    case LTXC::Uxi::StateNotification::FocusCalibrationDone: strm << "FocusCalibrationDone"; break;
    case LTXC::Uxi::StateNotification::TransferProfile: strm << "TransferProfile"; break;
    case LTXC::Uxi::StateNotification::ProgramReady: strm << "ProgramReady"; break;
    case LTXC::Uxi::StateNotification::ProgramRunning: strm << "ProgramRunning"; break;
    case LTXC::Uxi::StateNotification::ProgramLoadContinuing: strm << "ProgramLoadContinuing"; break;
    case LTXC::Uxi::StateNotification::ProgramLoadProgress: strm << "ProgramLoadProgress"; break;
    case LTXC::Uxi::StateNotification::ProgramValidating: strm << "ProgramValidating"; break;
    case LTXC::Uxi::StateNotification::PatternLoadingOnDemand: strm << "PatternLoadingOnDemand"; break;
    case LTXC::Uxi::StateNotification::PatternLoadContinuing: strm << "PatternLoadContinuing"; break;
    case LTXC::Uxi::StateNotification::ProgramSaveContinuing: strm << "ProgramSaveContinuing"; break;
    case LTXC::Uxi::StateNotification::ProgramOverlayContinuing: strm << "ProgramOverlayContinuing"; break;
    case LTXC::Uxi::StateNotification::AtBreakpoint: strm << "AtBreakpoint"; break;
    case LTXC::Uxi::StateNotification::SummaryCompleted: strm << "SummaryCompleted"; break;
    case LTXC::Uxi::StateNotification::OperatorChanged: strm << "OperatorChanged"; break;
    case LTXC::Uxi::StateNotification::LotIdChanged: strm << "LotIdChanged"; break;
    case LTXC::Uxi::StateNotification::SublotIdChanged: strm << "SublotIdChanged"; break;
    case LTXC::Uxi::StateNotification::WaitData: strm << "WaitData"; break;
    case LTXC::Uxi::StateNotification::FocusCalibrationBeginning: strm << "FocusCalibrationBeginning"; break;
    case LTXC::Uxi::StateNotification::PowerFault: strm << "PowerFault"; break;
    case LTXC::Uxi::StateNotification::LibraryCompiling: strm << "LibraryCompiling"; break;
    case LTXC::Uxi::StateNotification::LibraryCompiled: strm << "LibraryCompiled"; break;
    case LTXC::Uxi::StateNotification::RobotChanged: strm << "RobotChanged"; break;
    case LTXC::Uxi::StateNotification::PatternCompiling: strm << "PatternCompiling"; break;
    case LTXC::Uxi::StateNotification::PatternCompiled: strm << "PatternCompiled"; break;
    case LTXC::Uxi::StateNotification::OpVarSet: strm << "OpVarSet"; break;
    case LTXC::Uxi::StateNotification::ProgramRunDone: strm << "ProgramRunDone"; break;
    case LTXC::Uxi::StateNotification::TesterRestarted: strm << "TesterRestarted"; break;
    case LTXC::Uxi::StateNotification::StreamChanged: strm << "StreamChanged"; break;
    case LTXC::Uxi::StateNotification::TesterReady: strm << "TesterReady"; break;
    case LTXC::Uxi::StateNotification::AlarmCleared: strm << "AlarmCleared"; break;
    case LTXC::Uxi::StateNotification::AlarmSet: strm << "AlarmSet"; break;
    case LTXC::Uxi::StateNotification::TesterStateChanged: strm << "TesterStateChanged"; break;
    case LTXC::Uxi::StateNotification::WaferStart: strm << "WaferStart"; break;
    case LTXC::Uxi::StateNotification::WaferEnd: strm << "WaferEnd"; break;
    case LTXC::Uxi::StateNotification::LotStart: strm << "LotStart"; break;
    case LTXC::Uxi::StateNotification::LotEnd: strm << "LotEnd"; break;
    case LTXC::Uxi::StateNotification::SelectedSitesChanged: strm << "SelectedSitesChanged"; break;
    case LTXC::Uxi::StateNotification::LoadedSitesChanged: strm << "LoadedSitesChanged"; break;
    case LTXC::Uxi::StateNotification::TesterRestarting: strm << "TesterRestarting"; break;
    }
    return strm;
}

std::ostream & operator<<(std::ostream & strm, ProgramEventsCallbackFlag flag)
{
    switch (flag) {
    case ProgramEventsCallbackFlag::NoFlag: strm << "NoFlag"; break;
    case ProgramEventsCallbackFlag::TesterOs: strm << "TesterOs"; break;
    case ProgramEventsCallbackFlag::LotStart: strm << "LotStart"; break;
    case ProgramEventsCallbackFlag::RunStart: strm << "RunStart"; break;
    case ProgramEventsCallbackFlag::RunSummary: strm << "RunSummary"; break;
    case ProgramEventsCallbackFlag::StartOfTest: strm << "StartOfTest"; break;
    case ProgramEventsCallbackFlag::EndOfTest: strm << "EndOfTest"; break;
    case ProgramEventsCallbackFlag::TestData: strm << "TestData"; break;
    case ProgramEventsCallbackFlag::TestProgramLoad: strm << "TestProgramLoad"; break;
    case ProgramEventsCallbackFlag::FileChange: strm << "FileChange"; break;
    case ProgramEventsCallbackFlag::Configuration: strm << "Configuration"; break;
    }
    return strm;
}

void StateCallback::ProgramLoading(LTXC::Uxi::TimestampData&&, std::string&& message) {
    messageReceived(LTXC::Uxi::StateNotification::ProgramLoading, std::move(message));
}

void StateCallback::ProgramLoaded(LTXC::Uxi::TimestampData&&, std::string&& message) {
    messageReceived(LTXC::Uxi::StateNotification::ProgramLoaded, std::move(message));
}

void StateCallback::ProgramLoadAborted(LTXC::Uxi::TimestampData&&, std::string&& message) {
    messageReceived(LTXC::Uxi::StateNotification::ProgramLoadAborted, std::move(message));
}

void StateCallback::ProgramUnloaded(LTXC::Uxi::TimestampData&&) {
    messageReceived(LTXC::Uxi::StateNotification::ProgramUnloaded);
}

void StateCallback::ProgramSaving(LTXC::Uxi::TimestampData&&) {
    messageReceived(LTXC::Uxi::StateNotification::ProgramSaving);
}

void StateCallback::ProgramSaved(LTXC::Uxi::TimestampData&&, std::string&& message) {
    messageReceived(LTXC::Uxi::StateNotification::ProgramSaved, std::move(message));
}

void StateCallback::ProgramUnloading(LTXC::Uxi::TimestampData&&) {
    messageReceived(LTXC::Uxi::StateNotification::ProgramUnloading);
}

void StateCallback::ProgramStarting(LTXC::Uxi::TimestampData&&, std::string&& message) {
    messageReceived(LTXC::Uxi::StateNotification::ProgramStarting, std::move(message));
}

void StateCallback::ProgramResetting(LTXC::Uxi::TimestampData&&) {
    messageReceived(LTXC::Uxi::StateNotification::ProgramResetting);
}

void StateCallback::ProgramResetDone(LTXC::Uxi::TimestampData&&) {
    messageReceived(LTXC::Uxi::StateNotification::ProgramResetDone);
}

void StateCallback::FocusCalibrating(LTXC::Uxi::TimestampData&&) {
    messageReceived(LTXC::Uxi::StateNotification::FocusCalibrating);
}

void StateCallback::PatternLoading(LTXC::Uxi::TimestampData&&) {
    messageReceived(LTXC::Uxi::StateNotification::PatternLoading);
}

void StateCallback::ResolvingTiming(LTXC::Uxi::TimestampData&&) {
    messageReceived(LTXC::Uxi::StateNotification::ResolvingTiming);
}

void StateCallback::DatalogFileClosed(LTXC::Uxi::TimestampData&&, std::string&& Type, std::string&& Filename, std::string&& TempFilename) {
    std::string message
        = "Type = " + Type + "\n"
        + "Filename = " + Filename + "\n"
        + "TempFilename = " + TempFilename;
    messageReceived(LTXC::Uxi::StateNotification::DatalogFileClosed, std::move(message));
}

void StateCallback::DatalogFileOpened(LTXC::Uxi::TimestampData&&, std::string&& Type, std::string&& Filename, std::string&& TempFilename) {
    std::string message
        = "Type = " + Type + "\n"
        + "Filename = " + Filename + "\n"
        + "TempFilename = " + TempFilename;
    messageReceived(LTXC::Uxi::StateNotification::DatalogFileOpened, std::move(message));
}

void StateCallback::ExpressionChanged(LTXC::Uxi::TimestampData&&, std::string&& ObjectName, std::string&& ExpressionName, std::string&& ExpressionValue, int32_t Site) {
    if (ExpressionValue.empty()) // Legacy Unison puts out spurious ExpressionChanged notifications
        return;
    std::string message
        = "ObjectName = " + ObjectName + ", "
        + "ExpressionName = " + ExpressionName + ", "
        + "ExpressionValue = " + ExpressionValue + ", "
        + "Site = " + std::to_string(Site);
    messageReceived(LTXC::Uxi::StateNotification::ExpressionChanged, std::move(message));
}

void StateCallback::ObjectChanged(LTXC::Uxi::TimestampData&&, std::string&& ObjectName) {
    std::string message
        = "ObjectName = " + ObjectName;
    messageReceived(LTXC::Uxi::StateNotification::ObjectChanged, std::move(message));
}

void StateCallback::DatalogFilterChanged(LTXC::Uxi::TimestampData&&, LTXC::Uxi::DatalogFilter Filter)
{
    std::string message;
    switch (Filter)
    {
	case LTXC::Uxi::DatalogFilter::On: message = "On"; break;
	case LTXC::Uxi::DatalogFilter::Off: message = "Off"; break;
	case LTXC::Uxi::DatalogFilter::Fail: message = "Fail"; break;
	case LTXC::Uxi::DatalogFilter::Trigger: message = "Trigger"; break;
	case LTXC::Uxi::DatalogFilter::FailFunWave: message = "FailFunWave"; break;
	case LTXC::Uxi::DatalogFilter::FailFunPat: message = "FailFunPat"; break;
	case LTXC::Uxi::DatalogFilter::Clear: message = "Clear"; break;
    }
    messageReceived(LTXC::Uxi::StateNotification::DatalogFilterChanged, std::move(message));
}

void StateCallback::DatalogFailOverrideFilterChanged(LTXC::Uxi::TimestampData&&) {
    messageReceived(LTXC::Uxi::StateNotification::DatalogFailOverrideFilterChanged);
}

void StateCallback::BreakpointChanged(LTXC::Uxi::TimestampData&&) {
    messageReceived(LTXC::Uxi::StateNotification::BreakpointChanged);
}

void StateCallback::FocusCalibrationDone(LTXC::Uxi::TimestampData&&) {
    messageReceived(LTXC::Uxi::StateNotification::FocusCalibrationDone);
}

void StateCallback::TransferProfile(LTXC::Uxi::TimestampData&&) {
    messageReceived(LTXC::Uxi::StateNotification::TransferProfile);
}

void StateCallback::ProgramReady(LTXC::Uxi::TimestampData&&) {
    messageReceived(LTXC::Uxi::StateNotification::ProgramReady);
}

void StateCallback::ProgramRunning(LTXC::Uxi::TimestampData&&) {
    messageReceived(LTXC::Uxi::StateNotification::ProgramRunning);
}

void StateCallback::ProgramLoadContinuing(LTXC::Uxi::TimestampData&&, std::string&& message) {
    messageReceived(LTXC::Uxi::StateNotification::ProgramLoadContinuing, std::move(message));
}

void StateCallback::ProgramLoadProgress(LTXC::Uxi::TimestampData&& /* Timestamp */, int /* Index */, std::string&& Message) {
    messageReceived(LTXC::Uxi::StateNotification::ProgramLoadProgress, std::move(Message));
}

void StateCallback::ProgramValidating(LTXC::Uxi::TimestampData&&) {
    messageReceived(LTXC::Uxi::StateNotification::ProgramValidating);
}

void StateCallback::PatternLoadingOnDemand(LTXC::Uxi::TimestampData&&, std::string&& message) {
    messageReceived(LTXC::Uxi::StateNotification::PatternLoadingOnDemand, std::move(message));
}

void StateCallback::PatternLoadContinuing(LTXC::Uxi::TimestampData&&, std::string&& message) {
    messageReceived(LTXC::Uxi::StateNotification::PatternLoadContinuing, std::move(message));
}

void StateCallback::ProgramSaveContinuing(LTXC::Uxi::TimestampData&&, std::string&& message) {
    messageReceived(LTXC::Uxi::StateNotification::ProgramSaveContinuing, std::move(message));
}

void StateCallback::ProgramOverlayContinuing(LTXC::Uxi::TimestampData&&, std::string&& message) {
    messageReceived(LTXC::Uxi::StateNotification::ProgramOverlayContinuing, std::move(message));
}

void StateCallback::AtBreakpoint(LTXC::Uxi::TimestampData &&/* Timestamp */ , std::string &&Message , int32_t /* Module */ ) {
    messageReceived(LTXC::Uxi::StateNotification::AtBreakpoint, std::move(Message));
}

void StateCallback::SummaryCompleted(LTXC::Uxi::TimestampData&&) {
    messageReceived(LTXC::Uxi::StateNotification::SummaryCompleted);
}

void StateCallback::OperatorChanged(LTXC::Uxi::TimestampData&&, std::string&& message) {
    messageReceived(LTXC::Uxi::StateNotification::OperatorChanged, std::move(message));
}

void StateCallback::LotIdChanged(LTXC::Uxi::TimestampData&&, std::string&& message) {
    messageReceived(LTXC::Uxi::StateNotification::LotIdChanged, std::move(message));
}

void StateCallback::SublotIdChanged(LTXC::Uxi::TimestampData&&, std::string&& message) {
    messageReceived(LTXC::Uxi::StateNotification::SublotIdChanged, std::move(message));
}

void StateCallback::WaitData(LTXC::Uxi::TimestampData&&) {
    messageReceived(LTXC::Uxi::StateNotification::WaitData);
}

void StateCallback::FocusCalibrationBeginning(LTXC::Uxi::TimestampData&&) {
    messageReceived(LTXC::Uxi::StateNotification::FocusCalibrationBeginning);
}

void StateCallback::PowerFault(LTXC::Uxi::TimestampData&&, std::string&& message) {
    messageReceived(LTXC::Uxi::StateNotification::PowerFault, std::move(message));
}

void StateCallback::LibraryCompiling(LTXC::Uxi::TimestampData&&) {
    messageReceived(LTXC::Uxi::StateNotification::LibraryCompiling);
}

void StateCallback::LibraryCompiled(LTXC::Uxi::TimestampData&&) {
    messageReceived(LTXC::Uxi::StateNotification::LibraryCompiled);
}

void StateCallback::RobotChanged(LTXC::Uxi::TimestampData&&, std::string&& message) {
    messageReceived(LTXC::Uxi::StateNotification::RobotChanged, std::move(message));
}

void StateCallback::PatternCompiling(LTXC::Uxi::TimestampData&&) {
    messageReceived(LTXC::Uxi::StateNotification::PatternCompiling);
}

void StateCallback::PatternCompiled(LTXC::Uxi::TimestampData&&) {
    messageReceived(LTXC::Uxi::StateNotification::PatternCompiled);
}

void StateCallback::OpVarSet(LTXC::Uxi::TimestampData&&) {
    messageReceived(LTXC::Uxi::StateNotification::OpVarSet);
}

static std::string SitePassToString(LTXC::Uxi::SitePass pass)
{
    switch (pass) {
    case LTXC::Uxi::SitePass::Untested: return "untested";
    case LTXC::Uxi::SitePass::Fail: return "fail";
    case LTXC::Uxi::SitePass::Pass: return "pass";
    default: return "";
    }
}

void StateCallback::ProgramRunDone(LTXC::Uxi::TimestampData&&, std::vector<LTXC::Uxi::SiteResult>&& results) {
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
    std::string message = "results = {\n";
    for (int i = 0; i < (int)results.size(); i++) {
        message += "    [" + std::to_string(i)                  + "] = {"
            + "site = "    + std::to_string(results[i].site)    + ", "
            + "serial = "  + std::to_string(results[i].serial)  + ", "
            + "softBin = " + std::to_string(results[i].softBin) + ", "
            + "hardBin = " + std::to_string(results[i].hardBin) + ", "
            + "pass = "    + SitePassToString(results[i].pass)    + "}\n";
    }
    message += "}";
    messageReceived(LTXC::Uxi::StateNotification::ProgramRunDone, std::move(message));
}

void StateCallback::TesterRestarted(LTXC::Uxi::TimestampData&&) {
    messageReceived(LTXC::Uxi::StateNotification::TesterRestarted);
}

void StateCallback::StreamChanged(LTXC::Uxi::TimestampData&&) {
    messageReceived(LTXC::Uxi::StateNotification::StreamChanged);
}

void StateCallback::TesterReady(LTXC::Uxi::TimestampData&&) {
    messageReceived(LTXC::Uxi::StateNotification::TesterReady);
}

void StateCallback::AlarmCleared(LTXC::Uxi::TimestampData&&, uint32_t Time, std::string&& Description) {
    std::string message
        = "Time = " + std::to_string(Time) + "\n"
        + "Description = \"" + Description + "\"";
    messageReceived(LTXC::Uxi::StateNotification::AlarmCleared, std::move(message));
}

void StateCallback::AlarmSet(LTXC::Uxi::TimestampData&&, uint32_t Time, std::string&& Description) {
    std::string message
        = "Time = " + std::to_string(Time) + "\n"
        + "Description = \"" + Description + "\"";
    messageReceived(LTXC::Uxi::StateNotification::AlarmSet, std::move(message));
}

void StateCallback::TesterStateChanged(LTXC::Uxi::TimestampData&&, LTXC::Uxi::TesterState testerState) {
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

void StateCallback::WaferStart(LTXC::Uxi::TimestampData&&, std::string&& WaferId) {
    std::string message
        = "WaferId = " + WaferId;
    messageReceived(LTXC::Uxi::StateNotification::WaferStart, std::move(message));
}

void StateCallback::WaferEnd(LTXC::Uxi::TimestampData&&, std::string&& WaferId) {
    std::string message
        = "WaferId = " + WaferId;
    messageReceived(LTXC::Uxi::StateNotification::WaferEnd, std::move(message));
}

void StateCallback::LotStart(LTXC::Uxi::TimestampData&&, std::string&& LotId) {
    std::string message
        = "LotId = " + LotId;
    messageReceived(LTXC::Uxi::StateNotification::LotStart, std::move(message));
}

void StateCallback::LotEnd(LTXC::Uxi::TimestampData&&, std::string&& LotId) {
    std::string message
        = "LotId = " + LotId;
    messageReceived(LTXC::Uxi::StateNotification::LotEnd, std::move(message));
}

void StateCallback::SelectedSitesChanged(LTXC::Uxi::TimestampData&&, std::vector<bool>&& Sites, int32_t Module) {
    std::string message = "Sites = {\n";
    for (int i = 0; i < (int)Sites.size(); i++) {
        message += "    [" + std::to_string(i) + "] = " + std::to_string(Sites[i]) + "\n";
    }
    message += "}\n";
    message += "Module = " + std::to_string(Module);
    messageReceived(LTXC::Uxi::StateNotification::SelectedSitesChanged, std::move(message));
}

void StateCallback::LoadedSitesChanged(LTXC::Uxi::TimestampData&&, std::vector<bool>&& Sites, int32_t Module) {
    std::string message = "Sites = {\n";
    for (int i = 0; i < (int)Sites.size(); i++) {
        message += "    [" + std::to_string(i) + "] = " + std::to_string(Sites[i]) + "\n";
    }
    message += "}\n";
    message += "Module = " + std::to_string(Module);
    messageReceived(LTXC::Uxi::StateNotification::LoadedSitesChanged, std::move(message));
}

void StateCallback::TesterRestarting(LTXC::Uxi::TimestampData&&, std::string&& Message) {
    messageReceived(LTXC::Uxi::StateNotification::TesterRestarting, std::move(Message));
}

void ProgramEventsCallback::testerOs(LTXC::Uxi::TesterOsData && /* data */ )
{
    std::string message;
    messageReceived(ProgramEventsCallbackFlag::TesterOs, std::move(message));
}

void ProgramEventsCallback::lotStart(LTXC::Uxi::LotStartData &&data )
{
    // struct LotInfoPE
    // {
    //     std::string lotId;
    //     int8_t lotStatusTest;
    //     std::string testPassName;
    //     std::string productId;
    //     std::string operatorId;
    //     std::string testFacilityId;
    //     std::string testFloorId;
    //     std::string operationFrequency;
    //     std::string engineeringLotId;
    //     std::string supervisorId;
    //     int8_t testModeCode;
    //     int32_t burninTime;
    //     std::string packageType;
    //     std::string commandModeCode;
    //     std::string testTemperature;
    //     std::string userText;
    //     std::string auxDataFile;
    //     std::string productFamilyId;
    //     std::string dateCode;
    //     std::string fabProcessId;
    //     std::string testSpecName;
    //     std::string testSpecVersion;
    //     std::string flowId;
    //     std::string designVersion;
    //     std::string romCode;
    // }
    // LTXC::Uxi::TimeVal eventTime;
    // LTXC::Uxi::RunType runType;
    // LTXC::Uxi::LotInfoPE lotInfo;
    std::string message = "lotInfo:\n";

    message += "\trunType: ";
    switch (data.runType) {
        case LTXC::Uxi::RunType::Wafer: message += "Wafer\n"; break;
        case LTXC::Uxi::RunType::Strip: message += "Strip\n"; break;
        case LTXC::Uxi::RunType::WaferPcm: message += "WaferPcm\n"; break;
        case LTXC::Uxi::RunType::Unit: message += "Unit\n"; break;
    }
    message += "\tlotId: " + data.lotInfo.lotId + "\n";
    message += "\tlotStatusTest: " + to_string(data.lotInfo.lotStatusTest) + "\n";
    message += "\ttestPassName: " + data.lotInfo.testPassName + "\n";
    message += "\tproductId: " + data.lotInfo.productId + "\n";
    message += "\toperatorId: " + data.lotInfo.operatorId + "\n";
    message += "\ttestFacilityId: " + data.lotInfo.testFacilityId + "\n";
    message += "\ttestFloorId: " + data.lotInfo.testFloorId + "\n";
    message += "\ttestFacilityId: " + data.lotInfo.testFacilityId + "\n";
    message += "\toperationFrequency: " + data.lotInfo.operationFrequency + "\n";
    message += "\tengineeringLotId: " + data.lotInfo.engineeringLotId + "\n";
    message += "\tsupervisorId: " + data.lotInfo.supervisorId + "\n";
    message += "\ttestModeCode: " + to_string(data.lotInfo.testModeCode) + "\n";
    message += "\tburninTime: " + to_string(data.lotInfo.burninTime) + "\n";
    message += "\tpackageType: " + data.lotInfo.packageType + "\n";
    message += "\tcommandModeCode: " + data.lotInfo.commandModeCode + "\n";
    message += "\ttestTemperature: " + data.lotInfo.testTemperature + "\n";
    message += "\tuserText: " + data.lotInfo.userText + "\n";
    message += "\tauxDataFile: " + data.lotInfo.auxDataFile + "\n";
    message += "\tproductFamilyId: " + data.lotInfo.productFamilyId + "\n";
    message += "\tdateCode: " + data.lotInfo.dateCode + "\n";
    message += "\tfabProcessId: " + data.lotInfo.fabProcessId + "\n";
    message += "\ttestSpecName: " + data.lotInfo.testSpecName + "\n";
    message += "\ttestSpecVersion: " + data.lotInfo.testSpecVersion + "\n";
    message += "\tflowId: " + data.lotInfo.flowId + "\n";
    message += "\tdesignVersion: " + data.lotInfo.designVersion + "\n";
    message += "\ttestFacilityId: " + data.lotInfo.testFacilityId + "\n";
    message += "\tromCode: " + data.lotInfo.romCode + "\n";
    messageReceived(ProgramEventsCallbackFlag::LotStart, std::move(message));
}

std::string to_string(LTXC::Uxi::WaferDirection waferDirection)
{
    switch(waferDirection) {
    case LTXC::Uxi::WaferDirection::NoDirection: return "NoDirection";
    case LTXC::Uxi::WaferDirection::Left: return "Left";
    case LTXC::Uxi::WaferDirection::Right: return "Right";
    case LTXC::Uxi::WaferDirection::Top: return "Top";
    case LTXC::Uxi::WaferDirection::Bottom: return "Bottom"; 
    }
    return "";
}

void ProgramEventsCallback::runStart(LTXC::Uxi::RunStartData &&data )
{
    // LTXC::Uxi::RunType runType;
    // LTXC::Uxi::TimeVal eventTime;
    // double waferDiam;
    // double dieSizeX;
    // double dieSizeY;
    // std::string substrateUnits;
    // std::string originLocation;
    // LTXC::Uxi::WaferDirection xAxisOrientation;
    // LTXC::Uxi::WaferDirection yAxisOrientation;
    // int32_t referenceDieX;
    // int32_t referenceDieY;
    // std::string substrateId;
    // std::string substrateType;
    // std::string frameId;
    // std::string maskId;
    // int32_t numXPoints;
    // int32_t numYPoints;
    // int32_t substrateOrientation;

    std::string message = "runStartData:\n";
    message += "waferDiam: " + std::to_string(data.waferDiam) + "\n";
    message += "dieSizeX: " + std::to_string(data.dieSizeX) + "\n";
    message += "dieSizeY: " + std::to_string(data.dieSizeY) + "\n";
    message += "substrateUnits: " + data.substrateUnits + "\n";
    message += "originLocation: " + data.originLocation + "\n";
    message += "xAxisOrientation: " + ::to_string(data.xAxisOrientation) + "\n";
    message += "yAxisOrientation: " + ::to_string(data.yAxisOrientation) + "\n";
    message += "referenceDieX: " + std::to_string(data.referenceDieX) + "\n";
    message += "referenceDieY: " + std::to_string(data.referenceDieY) + "\n";
    message += "substrateId: " + data.substrateId + "\n";
    message += "substrateType: " + data.substrateType + "\n";
    message += "frameId: " + data.frameId + "\n";
    message += "maskId: " + data.maskId + "\n";
    message += "numXPoints: " + std::to_string(data.numXPoints) + "\n";
    message += "numYPoints: " + std::to_string(data.numYPoints) + "\n";
    message += "substrateOrientation: " + std::to_string(data.substrateOrientation) + "\n";
    messageReceived(ProgramEventsCallbackFlag::RunStart, std::move(message));
}

void ProgramEventsCallback::runSummary(LTXC::Uxi::RunSummaryData &&data )
{
    // LTXC::Uxi::TimeVal eventTime;
    // std::vector<LTXC::Uxi::BinInfoPE> softBinInfo;
    // std::vector<LTXC::Uxi::BinInfoPE> hardBinInfo;
    // std::vector<LTXC::Uxi::SiteSummaryPE> siteSummary;
    // uint32_t totalPartsTested;
    // uint32_t totalPartsPassed;
    // std::string waferUserDesc;
    // std::string execDesc;
    // bool isPartialRunSummary;
    std::string message = "runSummaryData:\n";
    message += "softBins: ";
    for (auto softBin : data.softBinInfo)
        message += softBin.name + ", ";
    message += "\n";
    message += "hardBins: ";
    for (auto hardBin : data.hardBinInfo)
        message += hardBin.name + ", ";
    message += "\n";
    for (auto siteSummary : data.siteSummary)
        message += "siteId:" + to_string(siteSummary.siteId) + 
                    ", partCount:" + to_string(siteSummary.partCount) + 
                    ", totalPass:" + to_string(siteSummary.totalPass) + "\n";
    message += "totalPartsTested: " + to_string(data.totalPartsTested) + "\n";
    message += "totalPartsPassed: " + to_string(data.totalPartsPassed) + "\n";
    message += "waferUserDesc: " + data.waferUserDesc + "\n";
    message += "execDesc: " + data.execDesc + "\n";
    message += "isPartialRunSummary: " + to_string(data.isPartialRunSummary) + "\n";
    messageReceived(ProgramEventsCallbackFlag::RunSummary, std::move(message));
}

void ProgramEventsCallback::startOfTest(LTXC::Uxi::StartOfTestData &&data )
{
    // struct StartOfTestData
    // {
    //     LTXC::Uxi::TimeVal eventTime;
    //     double unitIndexTime;
    //     std::vector<bool> isSiteLoaded;
    //     std::vector<bool> isSiteActive;
    //     std::vector<bool> isSiteSelected;
    //     std::string retestCode;
    //     std::vector<int32_t> xCoords;
    //     std::vector<int32_t> yCoords;
    // }
    std::string message = "startOfTestData:\n";
    message += "sitesLoaded: ";
    for (auto loaded : data.isSiteLoaded)
        message += (loaded ? "T, ":"F, ");
    message += "\nsitesActive: ";
    for (auto activeSite : data.isSiteActive)
        message += (activeSite ? "T, ":"F, ");
    message += "\nsitesSelected: ";
    for (auto selectedSite : data.isSiteSelected)
        message += (selectedSite ? "T, ":"F, ");
    message += "\nxCoords: ";
    for (auto xCoord : data.xCoords)
        message += to_string(xCoord) + ", ";
    message += "\nyCoords: ";
    for (auto yCoord : data.yCoords)
        message += to_string(yCoord) + ", ";
    message += "\n";
    messageReceived(ProgramEventsCallbackFlag::StartOfTest, std::move(message));
}

void ProgramEventsCallback::endOfTest(LTXC::Uxi::EndOfTestData &&data )
{
    // struct SiteResultPE
    // {
    //     int32_t site;
    //     int32_t serial;
    //     int32_t softBin;
    //     int32_t hardBin;
    //     int32_t pass;
    // }
    // LTXC::Uxi::TimeVal eventTime;
    // std::vector<LTXC::Uxi::SiteResultPE> siteResults;
    // double overallTestTime;

    std::string message = "endOfTestData:\n";
    message += "siteResults: ";
    for (auto siteResult : data.siteResults)
    {
        message += "site: " + std::to_string(siteResult.site) + ", ";
        message += "serial: " + std::to_string(siteResult.serial) + ", ";
        message += "softBin: " + std::to_string(siteResult.softBin) + ", ";
        message += "hardBin: " + std::to_string(siteResult.hardBin) + ", ";
        message += "pass: " + std::to_string(siteResult.pass) + "\n";
    }
    messageReceived(ProgramEventsCallbackFlag::EndOfTest, std::move(message));
}

void ProgramEventsCallback::testData(LTXC::Uxi::TestDataData &&/* data*/ )
{
    std::string message;
    messageReceived(ProgramEventsCallbackFlag::TestData, std::move(message));
}

void ProgramEventsCallback::testProgramLoad(LTXC::Uxi::TestProgramLoadData &&data )
{
    std::string message(data.testProgramFile);
            //     LTXC::Uxi::TimeVal eventTime;
            // std::string softwareId;
            // std::string testProgramFile;
            // LTXC::Uxi::StartEnd startEnd;
            // LTXC::Uxi::LoadEvent loadEvent;
            // LTXC::Uxi::LoadStatus loadStatus;
            // std::string jobName;
            // std::string jobVersion;
            // std::string testSpecificationName;
            // std::string testSpecificationVersion;

    messageReceived(ProgramEventsCallbackFlag::TestProgramLoad, std::move(message));
}

void ProgramEventsCallback::fileChange(LTXC::Uxi::FileChangeData &&/* data*/ )
{
    std::string message;
    messageReceived(ProgramEventsCallbackFlag::FileChange, std::move(message));
}

void ProgramEventsCallback::configuration(LTXC::Uxi::ConfigurationData &&/* data*/ )
{
    std::string message;
    messageReceived(ProgramEventsCallbackFlag::Configuration, std::move(message));
}

