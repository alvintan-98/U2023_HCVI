#include "GemImpl.h"
#include "cgemCmdProcessor.h"

using namespace LTXC::Uxi;

GemImpl::GemImpl()
{
}

GemImpl::~GemImpl()
{
}

void GemImpl::AddRecipe(std::string &&PpId, std::string &&Body)
{
    std::lock_guard<std::mutex> lock(mtx);
    std::list<std::string> ppIds;
    cgemCommandProcessor::GetInstancePtr()->getPPList(ppIds);
    if (std::find(ppIds.begin(), ppIds.end(), PpId) == ppIds.end())
        cgemCommandProcessor::GetInstancePtr()->addPP(PpId, Body);
    else
        cgemCommandProcessor::GetInstancePtr()->editPP(PpId, Body);
}

std::string GemImpl::GetRecipe(std::string &&PpId)
{
    std::lock_guard<std::mutex> lock(mtx);
    std::string body;
    cgemCommandProcessor::GetInstancePtr()->getPPBody(PpId, body);
    return body;
}

void GemImpl::DeleteRecipe(std::string &&PpId)
{
    std::lock_guard<std::mutex> lock(mtx);
    cgemCommandProcessor::GetInstancePtr()->removePP(PpId);
}

std::vector<std::string> GemImpl::GetRecipeList()
{
    std::lock_guard<std::mutex> lock(mtx);
    std::list<std::string> arg;
    cgemCommandProcessor::GetInstancePtr()->getPPList(arg);
    std::vector<std::string> rval(arg.begin(), arg.end());
    return rval;
}

void GemImpl::AckMessageReceived(unsigned int MessageId)
{
    std::lock_guard<std::mutex> lock(mtx);
    cgemCommandProcessor::GetInstancePtr()->sendTermTextMsgAck();
}

void GemImpl::SendMessageToHost(std::string &&Message)
{
    std::lock_guard<std::mutex> lock(mtx);
    cgemCommandProcessor::GetInstancePtr()->sendTextToHost(Message);
}

GemControlState GemImpl::GetControlState()
{
    std::lock_guard<std::mutex> lock(mtx);
    return static_cast<GemControlState>(cgemCommandProcessor::GetInstancePtr()->getControlState());
}

void GemImpl::SetControlState(GemControlState State)
{
    std::lock_guard<std::mutex> lock(mtx);
    cgemCommandProcessor::GetInstancePtr()->setControlState(static_cast<unsigned> (State));
}

GemControlState GemImpl::GetDefaultControlState()
{
    std::lock_guard<std::mutex> lock(mtx);
    return static_cast<GemControlState>(cgemCommandProcessor::GetInstancePtr()->getInitControlState());
}

void GemImpl::SetDefaultControlState(GemControlState State)
{
    std::lock_guard<std::mutex> lock(mtx);
    cgemCommandProcessor::GetInstancePtr()->setInitControlState(static_cast<unsigned> (State));
}

GemLinkState GemImpl::GetLinkState()
{
    std::lock_guard<std::mutex> lock(mtx);
    return static_cast<GemLinkState>(cgemCommandProcessor::GetInstancePtr()->getLinkState());
}

void GemImpl::EnableLinkState(bool Enabled)
{
    std::lock_guard<std::mutex> lock(mtx);
        cgemCommandProcessor::GetInstancePtr()->setLinkState(Enabled ? static_cast<int>(GemLinkState::Communicating) : static_cast<int>(GemLinkState::NotCommunicating));
}

GemLinkState GemImpl::GetDefaultLinkState()
{
    std::lock_guard<std::mutex> lock(mtx);
    return static_cast<GemLinkState>(cgemCommandProcessor::GetInstancePtr()->getInitLinkState());
}

void GemImpl::EnableDefaultLinkState(bool Enabled)
{
        std::lock_guard<std::mutex> lock(mtx);
        cgemCommandProcessor::GetInstancePtr()->setInitLinkState(Enabled ? static_cast<int>(GemLinkState::Communicating) : static_cast<int>(GemLinkState::NotCommunicating));
}

GemSpoolState GemImpl::GetSpoolState()
{
    return static_cast<GemSpoolState>(cgemCommandProcessor::GetInstancePtr()->getSpoolState());
}

//virtual bool IsLocal() override;

std::shared_ptr<GemImpl> const& GemImpl::instance()
{
    static std::shared_ptr<GemImpl> instance = std::make_shared<GemImpl>();
    return instance;
}
