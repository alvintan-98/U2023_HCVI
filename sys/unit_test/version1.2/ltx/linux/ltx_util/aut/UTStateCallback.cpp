#include "UTStateCallback.h"
#include "uxi/idl/UxiDefs.h"
#include <iostream>

using namespace std;
using namespace LTXC;

std::atomic<unsigned int> UTStateCallback::programRunDoneCount = 0;

void UTStateCallback::ProgramLoading(LTXC::Uxi::TimestampData&&, std::string&& message)
{
    // std::cout << "" << std::endl;
}

void UTStateCallback::ProgramLoaded(LTXC::Uxi::TimestampData&&, std::string&& message)
{
    // std::cout << "" << std::endl;
}

void UTStateCallback::ProgramLoadAborted(LTXC::Uxi::TimestampData&&, std::string&& message)
{
    // std::cout << "" << std::endl;
}

void UTStateCallback::ProgramUnloaded(LTXC::Uxi::TimestampData&&)
{
    // std::cout << "" << std::endl;
}

void UTStateCallback::ProgramSaving(LTXC::Uxi::TimestampData&&)
{
    // std::cout << "" << std::endl;
}

void UTStateCallback::ProgramSaved(LTXC::Uxi::TimestampData&&, std::string&& message)
{
    // std::cout << "" << std::endl;
}

void UTStateCallback::ProgramUnloading(LTXC::Uxi::TimestampData&&)
{
    // std::cout << "" << std::endl;
}

void UTStateCallback::ProgramStarting(LTXC::Uxi::TimestampData&&, std::string&& message)
{
    // std::cout << "" << std::endl;
}

void UTStateCallback::ProgramResetting(LTXC::Uxi::TimestampData&&)
{
    // std::cout << "" << std::endl;
}

void UTStateCallback::ProgramResetDone(LTXC::Uxi::TimestampData&&)
{
    // std::cout << "" << std::endl;
}

void UTStateCallback::FocusCalibrating(LTXC::Uxi::TimestampData&&)
{
    // std::cout << "" << std::endl;
}

void UTStateCallback::PatternLoading(LTXC::Uxi::TimestampData&&)
{
    // std::cout << "" << std::endl;
}

void UTStateCallback::ResolvingTiming(LTXC::Uxi::TimestampData&&)
{
    // std::cout << "" << std::endl;
}

void UTStateCallback::DatalogFileClosed(LTXC::Uxi::TimestampData&&, std::string&& Type, std::string&& Filename, std::string&& TempFilename)
{
    // std::cout << "" << std::endl;
}

void UTStateCallback::DatalogFileOpened(LTXC::Uxi::TimestampData&&, std::string&& Type, std::string&& Filename, std::string&& TempFilename)
{
    // std::cout << "" << std::endl;
}

void UTStateCallback::ExpressionChanged(LTXC::Uxi::TimestampData&&, std::string&& ObjectName, std::string&& ExpressionName, std::string&& ExpressionValue, int32_t Site)
{
    // std::cout << "" << std::endl;
}

void UTStateCallback::ObjectChanged(LTXC::Uxi::TimestampData&&, std::string&& ObjectName)
{
    // std::cout << "" << std::endl;
}

void UTStateCallback::DatalogFilterChanged(LTXC::Uxi::TimestampData&&, LTXC::Uxi::DatalogFilter Filter)
{
    // std::cout << "" << std::endl;
}

void UTStateCallback::DatalogFailOverrideFilterChanged(LTXC::Uxi::TimestampData&&)
{
    // std::cout << "" << std::endl;
}

void UTStateCallback::BreakpointChanged(LTXC::Uxi::TimestampData&&)
{
    // std::cout << "" << std::endl;
}

void UTStateCallback::FocusCalibrationDone(LTXC::Uxi::TimestampData&&)
{
    // std::cout << "" << std::endl;
}

void UTStateCallback::TransferProfile(LTXC::Uxi::TimestampData&&)
{
    // std::cout << "" << std::endl;
}

void UTStateCallback::ProgramReady(LTXC::Uxi::TimestampData&&)
{
    // std::cout << "" << std::endl;
}

void UTStateCallback::ProgramRunning(LTXC::Uxi::TimestampData&&)
{
    // std::cout << "" << std::endl;
}

void UTStateCallback::ProgramLoadContinuing(LTXC::Uxi::TimestampData&&, std::string&& message)
{
    // std::cout << "" << std::endl;
}

void UTStateCallback::ProgramLoadProgress(LTXC::Uxi::TimestampData&& /* Timestamp */, int /* Index */, std::string&& Message)
{
    // std::cout << "" << std::endl;
}

void UTStateCallback::ProgramValidating(LTXC::Uxi::TimestampData&&)
{
    // std::cout << "" << std::endl;
}

void UTStateCallback::PatternLoadingOnDemand(LTXC::Uxi::TimestampData&&, std::string&& message)
{
    // std::cout << "" << std::endl;
}

void UTStateCallback::PatternLoadContinuing(LTXC::Uxi::TimestampData&&, std::string&& message)
{
    // std::cout << "" << std::endl;
}

void UTStateCallback::ProgramSaveContinuing(LTXC::Uxi::TimestampData&&, std::string&& message)
{
    // std::cout << "" << std::endl;
}

void UTStateCallback::ProgramOverlayContinuing(LTXC::Uxi::TimestampData&&, std::string&& message)
{
    // std::cout << "" << std::endl;
}

void UTStateCallback::AtBreakpoint(LTXC::Uxi::TimestampData&&, std::string&& message, int Module)
{
    // std::cout << "" << std::endl;
}

void UTStateCallback::SummaryCompleted(LTXC::Uxi::TimestampData&&)
{
    // std::cout << "" << std::endl;
}

void UTStateCallback::OperatorChanged(LTXC::Uxi::TimestampData&&, std::string&& message)
{
    // std::cout << "" << std::endl;
}

void UTStateCallback::LotIdChanged(LTXC::Uxi::TimestampData&&, std::string&& message)
{
    // std::cout << "" << std::endl;
}

void UTStateCallback::SublotIdChanged(LTXC::Uxi::TimestampData&&, std::string&& message)
{
    // std::cout << "" << std::endl;
}

void UTStateCallback::WaitData(LTXC::Uxi::TimestampData&&)
{
    // std::cout << "" << std::endl;
}

void UTStateCallback::FocusCalibrationBeginning(LTXC::Uxi::TimestampData&&)
{
    // std::cout << "" << std::endl;
}

void UTStateCallback::PowerFault(LTXC::Uxi::TimestampData&&, std::string&& message)
{
    // std::cout << "" << std::endl;
}

void UTStateCallback::LibraryCompiling(LTXC::Uxi::TimestampData&&)
{
    // std::cout << "" << std::endl;
}

void UTStateCallback::LibraryCompiled(LTXC::Uxi::TimestampData&&)
{
    // std::cout << "" << std::endl;
}

void UTStateCallback::RobotChanged(LTXC::Uxi::TimestampData&&, std::string&& message)
{
    // std::cout << "" << std::endl;
}

void UTStateCallback::PatternCompiling(LTXC::Uxi::TimestampData&&)
{
    // std::cout << "" << std::endl;
}

void UTStateCallback::PatternCompiled(LTXC::Uxi::TimestampData&&)
{
    // std::cout << "" << std::endl;
}

void UTStateCallback::OpVarSet(LTXC::Uxi::TimestampData&&)
{
    // std::cout << "" << std::endl;
}

void UTStateCallback::ProgramRunDone(LTXC::Uxi::TimestampData&&, std::vector<LTXC::Uxi::SiteResult>&& results)
{
    // std::cout << "" << std::endl;
    ++programRunDoneCount;
}

void UTStateCallback::TesterRestarted(LTXC::Uxi::TimestampData&&)
{
    // std::cout << "" << std::endl;
}

void UTStateCallback::StreamChanged(LTXC::Uxi::TimestampData&&)
{
    // std::cout << "" << std::endl;
}

void UTStateCallback::TesterReady(LTXC::Uxi::TimestampData&&)
{
    // std::cout << "" << std::endl;
}

void UTStateCallback::AlarmCleared(LTXC::Uxi::TimestampData&&, uint32_t Time, std::string&& Description)
{
    // std::cout << "" << std::endl;
}

void UTStateCallback::AlarmSet(LTXC::Uxi::TimestampData&&, uint32_t Time, std::string&& Description)
{
    // std::cout << "" << std::endl;
}

void UTStateCallback::TesterStateChanged(LTXC::Uxi::TimestampData&&, LTXC::Uxi::TesterState testerState)
{
    // std::cout << "" << std::endl;
}

void UTStateCallback::WaferStart(LTXC::Uxi::TimestampData&&, std::string&& WaferId)
{
    // std::cout << "" << std::endl;
}

void UTStateCallback::WaferEnd(LTXC::Uxi::TimestampData&&, std::string&& WaferId)
{
    // std::cout << "" << std::endl;
}

void UTStateCallback::LotStart(LTXC::Uxi::TimestampData&&, std::string&& LotId)
{
    // std::cout << "" << std::endl;
}

void UTStateCallback::LotEnd(LTXC::Uxi::TimestampData&&, std::string&& LotId)
{
    // std::cout << "" << std::endl;
}

void UTStateCallback::SelectedSitesChanged(LTXC::Uxi::TimestampData&&, std::vector<bool>&& Sites, int32_t Module)
{
    // std::cout << "" << std::endl;
}

void UTStateCallback::LoadedSitesChanged(LTXC::Uxi::TimestampData&&, std::vector<bool>&& Sites, int32_t Module)
{
    // std::cout << "" << std::endl;
}

void UTStateCallback::TesterRestarting(LTXC::Uxi::TimestampData&&, std::string&& Message)
{
    // std::cout << "" << std::endl;
}
