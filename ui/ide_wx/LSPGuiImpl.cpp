//////////////////////////////////////////////////////////////////////////////////////
//                                                                                  //
//    Confidential and Proprietary.                                                 //
//    Copyright 2011 by LTX-Credence                                                //
//                                                                                  //
//    LTX-Credence reserves all rights, title and interest with respect to copying, //
//    modification or the distribution of such software programs and associated     //
//    documentation.                                                                //
//                                                                                  //
//////////////////////////////////////////////////////////////////////////////////////
//
// Module : Guided Programming module for TestTool
// Created: 07 28 2011
// Description:
//
//
// History:
//            2011/07/28  vkurkchi Created.
//
//////////////////////////////////////////////////////////////////////////////////////

// #include "IdeStcEditor.h"
#include "IdeFrame.h"
#include "LSPGuiImpl.h"
#include "LSPPopup.h"
#include "LSPManager.h"
#include <wx/valtext.h>
#include "IdeIds.h"

using namespace stgcore::LSP;
using namespace std;

stgcore::LSP::GuiImpl::GuiImpl(wxWindow* stc, LSPManager* lsp /*, GpInterface *interf*/)
    : m_stc((wxStyledTextCtrl*)stc)
    , m_lspManager(lsp)
{
    m_lb   = new GPPopupListWindow((wxWindow*)stc, this);
    m_args = new GPPopupArgWindow((wxWindow*)stc, this);
    HideList();
    HideArgs();
    m_tipWnd           = NULL;
    m_listTtip_enabled = true;
}

stgcore::LSP::GuiImpl::~GuiImpl()
{
    // Do nothing!
    // m_lb will be deleted automatically by it's parent(stc)

    if (m_tipWnd != NULL)
    {
        m_tipWnd->Destroy();
        m_tipWnd = NULL;
    }
}

void stgcore::LSP::GuiImpl::HideAll()
{
    HideList();
    HideArgs();
    HideEnumList();
}

bool stgcore::LSP::GuiImpl::IsAnyShown()
{
    return (IsListShown() || IsArgsShown() || IsEnumListShown());
}

void stgcore::LSP::GuiImpl::ShowList(bool show)
{
    try
    {
        IdeFrame* frame = (IdeFrame*)wxWindow::FindWindowById(IDE_IDEFRAME);
        if (frame == nullptr)
            return;

        auto docManager = frame->GetDocManager();
        if (docManager == nullptr)
            return;

        auto cView = docManager->GetCurrentView();
        if (cView == nullptr || cView->GetWindow() != m_stc)
            return;
    }
    catch (...)
    { return; } // likely bad doc pointer

    if (show && !IsArgsShown())
    {
        if (!m_lb->IsShown())
        {
            m_lb->Popup();
        }
        m_lb->SelectFirstItem();
    }
    else
    {
        m_lb->Dismiss();
    }
}

void stgcore::LSP::GuiImpl::HideList()
{
    ShowList(false);
}

bool stgcore::LSP::GuiImpl::IsListShown()
{
    bool retVal = false;
    retVal      = m_lb->IsShown();

    return retVal;
}

void stgcore::LSP::GuiImpl::MoveSelectionUp()
{
    if (m_lb->IsShown())
    {
        m_lb->SelectPreviousItem();
    }
    else if (m_args->IsEnumListShown())
    {
        m_args->SelectPrevEnumElement();
    }
    else if (m_args->IsShown())
    {
        m_args->ShowNextArgList();
    }
}

void stgcore::LSP::GuiImpl::MoveSelectionDown()
{
    if (m_lb->IsShown())
    {
        m_lb->SelectNextItem();
    }
    else if (m_args->IsEnumListShown())
    {
        m_args->SelectNextEnumElement();
    }
    else if (m_args->IsShown())
    {
        m_args->ShowPrevArgList();
    }
}

void stgcore::LSP::GuiImpl::MoveSelectionPUp()
{
    if (m_lb->IsShown())
    {
        m_lb->SelectPageUp();
    }
    else if (m_args->IsEnumListShown())
    {
        m_args->SelectPrevEnumElement();
    }
    else if (m_args->IsShown())
    {
        m_args->ShowNextArgList();
    }
}

void stgcore::LSP::GuiImpl::MoveSelectionPDown()
{
    if (m_lb->IsShown())
    {
        m_lb->SelectPageDown();
    }
    else if (m_args->IsEnumListShown())
    {
        m_args->SelectNextEnumElement();
    }
    else if (m_args->IsShown())
    {
        m_args->ShowPrevArgList();
    }
}

void stgcore::LSP::GuiImpl::MoveSelectionHome()
{
    if (m_lb->IsShown())
    {
        m_lb->SelectFirstItem();
    }
    else if (m_args->IsEnumListShown())
    {
        m_args->SelectLastEnumElement();
    }
    else if (m_args->IsShown())
    {
        m_args->ShowFirstArgList();
    }
}

void stgcore::LSP::GuiImpl::MoveSelectionEnd()
{
    if (m_lb->IsShown())
    {
        m_lb->SelectLastItem();
    }
    else if (m_args->IsEnumListShown())
    {
        m_args->SelectFirstEnumElement();
    }
    else if (m_args->IsShown())
    {
        m_args->ShowLastArgList();
    }
}

void stgcore::LSP::GuiImpl::ScrollList(int scrollDirection)
{
    m_lb->Scroll(scrollDirection);
}

void stgcore::LSP::GuiImpl::SetArgList(const LSP::FuncSignatures& sigs)
{
    m_args->SetFuncList(sigs.descriptions);
    m_args->SetFuncName(sigs.funcname);
    m_args->SetCurrentArgIndex(sigs.activeParam);
    m_args->SetCurrentListIndex(sigs.activeDesc);
}

void stgcore::LSP::GuiImpl::SetUserArgIdx(const int& argIndex)
{
    m_lspManager->SetUserSignatureHelp(argIndex);
}

void stgcore::LSP::GuiImpl::SetCurrentListIndex(const int& arg)
{
    m_args->SetCurrentListIndex(arg);
}

int stgcore::LSP::GuiImpl::GetCurrentListIndex()
{
    int ret = -1;
    ret     = m_args->GetCurrentListIndex();
    return ret;
}

void stgcore::LSP::GuiImpl::GetEnumList(const std::string& requestParam, std::set<std::string>& selLst)
{
    selLst = m_lspManager->GetEnumList(requestParam);
}

void stgcore::LSP::GuiImpl::SetEnumList(const std::set<std::string>& lst)
{
    m_args->SetEnumList(lst);
}

void stgcore::LSP::GuiImpl::SetCurrentArgIndex(const int& arg)
{
    m_args->SetCurrentArgIndex(arg);
}

int stgcore::LSP::GuiImpl::GetCurrentArgIndex()
{
    int ret = -1;
    ret     = m_args->GetCurrentArgIndex();
    return ret;
}

void stgcore::LSP::GuiImpl::RefreshList(std::string word)
{
    m_lb->RefreshList(word);
}

void stgcore::LSP::GuiImpl::SetSelectionList(const std::list<GPListElem>& lst)
{
    m_lb->SetSelectionList(lst);
}

std::string stgcore::LSP::GuiImpl::GetSelectedText()
{
    std::string retVal = "";
    retVal             = std::string(m_lb->GetSelectedText());
    return retVal;
}

bool stgcore::LSP::GuiImpl::Reparent(void* parent)
{
    //HideList();

    if (m_lb != NULL)
    {
        if (m_lb->HasCapture())
        {
            m_lb->ReleaseMouse();
        }
        m_lb->Destroy();
        m_lb = NULL;
    }

    if (m_args != NULL)
    {
        m_args->HideEnumList(); //SPR156340
        if (m_args->HasCapture())
        {
            m_args->ReleaseMouse();
        }
        m_args->Destroy();
        m_args = NULL;
    }

    if (parent != NULL)
    {
        m_lb = new GPPopupListWindow((wxWindow*)parent, this);
        assert(m_lb != NULL);
        m_lb->SetToolTipEnabled(m_listTtip_enabled);

        m_args = new GPPopupArgWindow((wxWindow*)parent, this);
        assert(m_args != NULL);
    }

    return true;
}

void stgcore::LSP::GuiImpl::ShowArgs(bool show)
{
    try
    {
        IdeFrame* frame = (IdeFrame*)wxWindow::FindWindowById(IDE_IDEFRAME);
        if (frame == nullptr)
            return;

        auto docManager = frame->GetDocManager();
        if (docManager == nullptr)
            return;

        auto cView = docManager->GetCurrentView();
        if (cView == nullptr || cView->GetWindow() != m_stc)
            return;
    }
    catch (...)
    { return; } // likely bad doc pointer

    if (show && !IsListShown())
    {
        m_args->Popup();
    }
    else
    {
        m_args->Dismiss();
    }
}

void stgcore::LSP::GuiImpl::HideArgs()
{
    ShowArgs(false);
}

bool stgcore::LSP::GuiImpl::IsArgsShown()
{
    bool retVal = false;
    retVal      = m_args->IsShown();

    return retVal;
}

bool stgcore::LSP::GuiImpl::ShowEnumList(bool show)
{
    if (!IsArgsShown())
    {
        m_args->ShowEnumList(false);
        return false;
    }

    return m_args->ShowEnumList(show);
}

void stgcore::LSP::GuiImpl::HideEnumList()
{
    m_args->ShowEnumList(false);
}

bool stgcore::LSP::GuiImpl::IsEnumListShown()
{
    return m_args->IsEnumListShown();
}

void stgcore::LSP::GuiImpl::RefreshEnumList(std::string word)
{
    m_args->RefreshEnumList(word);
}

void stgcore::LSP::GuiImpl::InitiateCompletion(const std::string& txt)
{
    m_lspManager->InterfaceAddText(txt);
}

GPPoint stgcore::LSP::GuiImpl::GetListPopupPosition()
{
    wxPoint pnt = m_stc->PointFromPosition(m_stc->WordStartPosition(m_stc->GetCurrentPos(), true));
    pnt.y += GetEditorLineHeight();
    wxPoint screenPoint = m_stc->ClientToScreen(pnt);
    return GPPoint(screenPoint.x, screenPoint.y);
}

GPPoint stgcore::LSP::GuiImpl::GetArgListPopupPosition()
{
    // get argument list start position
    int         pos    = m_stc->WordStartPosition(m_stc->GetCurrentPos(), true);
    int         line   = m_stc->LineFromPosition(pos);
    int         column = m_stc->GetColumn(pos);
    std::string str    = m_stc->GetLine(line).ToAscii();
    auto        start  = str.rfind('(', column);
    if (start != str.npos)
        pos -= column - start;

    wxPoint pnt         = m_stc->PointFromPosition(pos);
    wxPoint screenPoint = m_stc->ClientToScreen(pnt);
    return GPPoint(screenPoint.x, screenPoint.y);
}

GPPoint stgcore::LSP::GuiImpl::GetArgListPopupEndPosition()
{
    return GetArgListPopupPosition(); // TODO: Should be at the start of the arg list
    // GPPoint pnt = m_interface->BridgeArgsEndPoint();
    // return pnt = m_interface->InterfaceClientToScreen(pnt);
}

GPPoint stgcore::LSP::GuiImpl::GetEnumPopupPosition()
{
    // TODO: Should be at the start of the enum list
    wxPoint pnt         = m_stc->PointFromPosition(m_stc->WordStartPosition(m_stc->GetCurrentPos(), true));
    wxPoint screenPoint = m_stc->ClientToScreen(pnt);
    return GPPoint(screenPoint.x, screenPoint.y);
    // GPPoint pnt = m_interface->BridgeEnumStartPoint();
    // return pnt = m_interface->InterfaceClientToScreen(pnt);
}

int stgcore::LSP::GuiImpl::GetEditorLineHeight()
{
    return m_stc->TextHeight(m_stc->GetCurrentLine()) + 2;
}

void stgcore::LSP::GuiImpl::SetHintKeyCombination(const std::string& keyCombo)
{
    hintKeyCombination = keyCombo;
}
std::string stgcore::LSP::GuiImpl::GetHintKeyCombination()
{
    return hintKeyCombination;
}

std::string stgcore::LSP::GuiImpl::GetSelectedEnum()
{
    return std::string(m_args->GetSelectedEnum());
}

void stgcore::LSP::GuiImpl::ShowToolTip(void* parent, const std::string& tip, const GPPoint& ttPos)
{
    if (m_tipWnd != NULL)
    {
        m_tipWnd->Destroy();
        m_tipWnd = NULL;
    }
    try
    {
        IdeFrame* frame = (IdeFrame*)wxWindow::FindWindowById(IDE_IDEFRAME);
        if (tip.empty() || !frame || !frame->GetDocManager()->GetCurrentView() || frame->GetDocManager()->GetCurrentView()->GetWindow() != parent)
            return; // stale request as the editor is no longer the current view
    }
    catch (...)
    { return; } // likely bad doc pointer

    wxPoint tipPos(ttPos.x + 5 /*need to shift a little from mouse pointer*/,
                   ttPos.y + 2 * GetEditorLineHeight());
    wxPoint alt_tipPos(ttPos.x - 5 /*need to shift a little from mouse pointer*/,
                       ttPos.y + 2 * GetEditorLineHeight());

    m_tipWnd = new GPToolTipWindow((wxStyledTextCtrl*)parent, this, tip, tipPos /*preffered pos*/,
                                   alt_tipPos /*alternative pos*/, wxColor(255, 255, 225));

    if (m_tipWnd->GetTip() != "")
        m_tipWnd->Show();
}

void stgcore::LSP::GuiImpl::HideToolTip()
{
    if (m_tipWnd != NULL)
    {
        m_tipWnd->Destroy();
        m_tipWnd = NULL;
    }
}

void stgcore::LSP::GuiImpl::SetEnabledListTips(bool enable)
{
    m_listTtip_enabled = enable;
    if (m_lb != NULL)
    {
        m_lb->SetToolTipEnabled(enable);
    }
}
