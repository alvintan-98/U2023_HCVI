#include "StateCallback.h"
#include "cgemCmdProcessor.h"
#include "Singleton.h"
#include "uxi/UxiManager.h"



void StateCallback::ProgramLoading(LTXC::Uxi::TimestampData&&, std::string&& message)
{
    cgemCommandProcessor::GetInstancePtr()->validateLoading("");
}

void StateCallback::ProgramLoaded(LTXC::Uxi::TimestampData&&, std::string&& message)
{
    // TODO other stuff!
    cgemCommandProcessor::GetInstancePtr()->EvtPP_SELECT_Done(message.c_str());
}


void StateCallback::ProgramUnloading(LTXC::Uxi::TimestampData&&)
{
    cgemCommandProcessor::GetInstancePtr()->EvtStopping();
}

void StateCallback::ProgramUnloaded(LTXC::Uxi::TimestampData&&)
{
    cgemCommandProcessor::GetInstancePtr()->EvtSTOP_Done();
}


void StateCallback::ProgramStarting(LTXC::Uxi::TimestampData&&, std::string&& message)
{
    // TODO other stuff!
    cgemCommandProcessor::GetInstancePtr()->EvtDieTest_Start();
}

void StateCallback::ProgramResetting(LTXC::Uxi::TimestampData&&)
{
    cgemCommandProcessor::GetInstancePtr()->EvtRESET();
    cgemCommandProcessor::GetInstancePtr()->CheckAlarmClearCondition(2);
}

void StateCallback::ProgramResetDone(LTXC::Uxi::TimestampData&&)
{
    cgemCommandProcessor::GetInstancePtr()->EvtRESET_Done();
    cgemCommandProcessor::GetInstancePtr()->CheckAlarmClearCondition(3);
}


void StateCallback::DatalogFileClosed(LTXC::Uxi::TimestampData&&, std::string&& Type, std::string&& Filename, std::string&& TempFilename)
{
    auto& manager = Singleton<LTXC::Uxi::UxiManager>::getInstance();
    if (Type == "MIUAutoMergeSTDF" || ( Type == "STDF" && !manager.miuServerUp()))
        cgemCommandProcessor::GetInstancePtr()->setVariable("GemCurrentSTDF", TempFilename);
}

void StateCallback::DatalogFileOpened(LTXC::Uxi::TimestampData&&, std::string&& Type, std::string&& Filename, std::string&& TempFilename)
{
    auto& manager = Singleton<LTXC::Uxi::UxiManager>::getInstance();
    if (Type == "MIUAutoMergeSTDF" || ( Type == "STDF" && !manager.miuServerUp()))
        cgemCommandProcessor::GetInstancePtr()->setVariable("GemCurrentWorkingSTDF", TempFilename);
}

void StateCallback::LotIdChanged(LTXC::Uxi::TimestampData&&, std::string&& message)
{
}

void StateCallback::WaferStart(LTXC::Uxi::TimestampData&&, std::string&& /*WaferId*/)
{
    cgemCommandProcessor::GetInstancePtr()->EvtWaferStart();
}

void StateCallback::WaferEnd(LTXC::Uxi::TimestampData&&, std::string&& /*WaferId*/)
{
    cgemCommandProcessor::GetInstancePtr()->EvtWaferEnd();
}


