// BringupView.cpp: implementation of the CSCBringupView class.
//
//////////////////////////////////////////////////////////////////////

#include "wx/wxprec.h"

#ifdef __BORLANDC__
#pragma hdrstop
#endif

#if !wxUSE_DOC_VIEW_ARCHITECTURE
#error You must set wxUSE_DOC_VIEW_ARCHITECTURE to 1 in setup.h!
#endif

#include "BringupApp.h"
#include "wx/mdi.h"
#include "wx/docmdi.h"
#include <wx/thread.h>
#include "BringupFrame.h"
#include "BringupView.h"
#include "MenubarManager.h"
#include "Tester.h"

#ifdef __WXDEBUG__
#ifdef _MSC_VER
#pragma warning ( disable : 4786)
#endif
#include <fstream>
#include <iostream>
using
    std::ofstream;
using
    std::cout;

//ofstream debug("view.txt");
#endif
#include <wx/log.h>
#include <wx/menu.h>
//===============================================================================
//              CSCView 
//===============================================================================


IMPLEMENT_DYNAMIC_CLASS(CSCView, wxView)

int CSCView::m_iViews = 0;

CSCView::CSCView():
wxView(),
m_pChildFrame(NULL),
m_iDataRadixView(CSCBuCommon::DATA_HEX)
{
}

CSCView::~CSCView()
{
}


void
CSCView::SetTitle_Tooltip(wxString title, wxString tooltip)
{
    CSCDocMDIChildFrame *
        pChildFrame = GetMDIChildFrame();

#ifdef __WXGTK__
    pChildFrame->SetTitle_Tooltip(title, tooltip);
#else
    pChildFrame->SetTitle(tooltip);
#endif
}

wxString
CSCView::GetToolTip()
{
    CSCDocMDIChildFrame *pChildFrame = GetMDIChildFrame();

#ifdef __WXGTK__
    return pChildFrame->GetTooltip();
#else
    return pChildFrame->GetTitle();
#endif
};

CSCBringupFrame *
CSCView::GetMainFrame()
{
    wxWindow *win = GetFrame();

    assert(win);

    do
        win = win->GetParent();
    while (win && !win->IsKindOf(CLASSINFO(CSCBringupFrame)));

    return static_cast < CSCBringupFrame * >(win);
}

void
CSCView::OnDeactiveView(wxView * activeView)
{
}

//===============================================================================
//              CSCBringupView 
//===============================================================================

IMPLEMENT_DYNAMIC_CLASS(CSCBringupView, CSCView)

/* *INDENT-OFF* */ 
BEGIN_EVENT_TABLE(CSCBringupView, CSCView)
    EVT_IDLE(CSCBringupView::OnIdle)
END_EVENT_TABLE()
 /* *INDENT-ON* */


     int CSCBringupView::m_iBringupViews = 0;

CSCBringupView::CSCBringupView():
CSCView(), m_pTextEdit(NULL), m_lPosCur(-1)
{
    ++m_iBringupViews;
}

CSCBringupView::~CSCBringupView()
{
    --m_iBringupViews;
}

bool
CSCBringupView::OnCreate(wxDocument * pDoc, long WXUNUSED(flags))
{
    m_pChildFrame = wxGetApp().CreateChildFrame(pDoc, this);
    CSCToolbarManager *pToolMng = GetMainFrame()->GetToolbarManager();

    if (!pToolMng->ToolBarPtr(CSCToolbarManager::ID_SEND_TOOLBAR)) {
        pToolMng->CreateSendToolbar();
        if (wxGetApp().GetBuMode() == CSCBringupApp::BU_REGULAR
            && CSCInstDpin96::InstDpin96Count())
            pToolMng->CreateWizardToolbar();
    }

    int iWidth, iHeight;

    m_pChildFrame->GetClientSize(&iWidth, &iHeight);
    m_pTextEdit =
        new CSCTextEdit(m_pChildFrame, wxPoint(0, 0), wxSize(iWidth, iHeight),
                        wxTE_MULTILINE | wxTE_RICH | wxTE_DONTWRAP);
    m_pChildFrame->SetTitle(_T("CSCBringupView"));

#ifdef __X__
    // X seems to require a forced resize
    int x, y;

    m_pChildFrame->GetSize(&x, &y);

#ifndef BU_WXWIN_2_8
    m_pChildFrame->SetSize(-1, -1, x, y);
#else
    m_pChildFrame->SetSize(wxDefaultCoord, wxDefaultCoord, x, y);
#endif

#endif

    SetCursorStatus(0);

    m_pChildFrame->Show(true);
    Activate(true);

    m_pTextEdit->SetFocus();

	((CSCBringupFrame*)GetMainFrame())->SetReadDataRadix(getViewDataRadix());

    return true;
}


void
CSCBringupView::OnChangeFilename()
{
#ifndef BU_WXWIN_2_8
    wxView::OnChangeFilename();
#else
    //CSC { wxGTK_2.8 modified wxView::OnChangeFilename()

    // GetFrame can return wxWindow rather than wxTopLevelWindow due to
    // generic MDI implementation so use SetLabel rather than SetTitle.
    // It should cause SetTitle() for top level windows, but do not.
    wxTopLevelWindow *win = (wxTopLevelWindow*)GetFrame();
    if (!win) return;

    wxDocument *doc = GetDocument();
    if (!doc) return;

    wxString name;
    doc->GetPrintableName(name);
    win->SetTitle(name);
    //CSC }
#endif

#ifdef __WXGTK__
#ifndef BU_WXWIN_2_8
    SetTitle_Tooltip(GetFrame()->GetTitle(),
#else
    SetTitle_Tooltip(((wxTopLevelWindow*)GetFrame())->GetTitle(),
#endif
                     GetDocument()->GetFilename().c_str());
#endif
}


bool
CSCBringupView::OnClose(bool bDeleteWindow)
{
    if (!GetDocument()->Close())
        return FALSE;

    Activate(FALSE);

    CSCToolbarManager *pToolbarManager = GetMainFrame()->GetToolbarManager();

    if (CSCBringupView::BringupViewCount() == 1) {
        pToolbarManager->DeleteToolbar(CSCToolbarManager::ID_SEND_TOOLBAR);
        if (pToolbarManager->
            ToolBarPtr(CSCToolbarManager::ID_COMWIZARD_TOOLBAR))
            pToolbarManager->
                DeleteToolbar(CSCToolbarManager::ID_COMWIZARD_TOOLBAR);
    }

    if (bDeleteWindow) {
        delete m_pChildFrame;

        return TRUE;
    }
    return TRUE;
}

void
CSCBringupView::AddMenus()
{
    if (GetMainFrame()->GetTester()->InstrumentCount()) {
        GetMainFrame()->GetMenubarManager()->
            AddMenu(CSCMenubarManager::MN_TOOLS_DEBUG);
    }
}

void
CSCBringupView::RemoveMenus()
{
    GetMainFrame()->GetMenubarManager()->
        Remove(CSCMenubarManager::MN_TOOLS_DEBUG);
}

void
CSCBringupView::OnActivateView(bool activate, wxView * activeView,
                               wxView * deactiveView)
{
#ifdef __WXDEBUG__
// wxLogDebug(wxString::Format("CSCBringupView::OnActivateView -  this 0x%x, act 0x%x, activeView 0x%x, deactiveView 0x%x \n", this, activate, activeView, deactiveView ));
#endif

    if (deactiveView && (!activate || activeView != deactiveView)) {
        if (!activate
            || activeView->GetClassInfo() != deactiveView->GetClassInfo())
            ((CSCView *) deactiveView)->RemoveMenus();

        ((CSCView *) deactiveView)->OnDeactiveView(activeView);
    }

    if (activate) {
        AddMenus();

        wxTextCoord lCol, lRow;

        m_pTextEdit->PositionToXY(m_lPosCur, &lCol, &lRow);
        GetMainFrame()->SetLineColStatus(lRow, lCol);

#ifdef __WXMSW__
        m_pTextEdit->SetInsertionPoint(m_lPosCur);
#else

#ifndef BU_WXWIN_2_8
        m_pTextEdit->SetFocus();
#endif

        m_pTextEdit->SetSelection(m_lPosCur + 1, m_lPosCur);
#endif

		((CSCBringupFrame*)GetMainFrame())->SetReadDataRadix(getViewDataRadix());
		//((CSCBringupFrame*)GetMainFrame())->ReadDataRadixByActiveView(activeView);
    }


    ShowSendToolbar(activate);
    ShowComWizardToolbar(activate);
}

void
CSCBringupView::OnDeactiveView(wxView * activeView)
{
    CSCBringupFrame *pParentFrame = GetMainFrame();

    if (pParentFrame
        && pParentFrame->GetToolbarManager()->
        ToolBarPtr(CSCToolbarManager::ID_SEND_TOOLBAR))
        ShowSendToolbar(false);

    if (pParentFrame
        && pParentFrame->GetToolbarManager()->
        ToolBarPtr(CSCToolbarManager::ID_COMWIZARD_TOOLBAR))
        ShowComWizardToolbar(false);
}

void
CSCBringupView::ShowSendToolbar(bool bShow)
{
    CSCToolbarManager *pToolMng = GetMainFrame()->GetToolbarManager();

    if (bShow)
        pToolMng->ShowToolbar(CSCToolbarManager::ID_SEND_TOOLBAR);
    else
        pToolMng->HideToolbar(CSCToolbarManager::ID_SEND_TOOLBAR);
}

void
CSCBringupView::ShowComWizardToolbar(bool bShow)
{
    CSCToolbarManager *pToolMng = GetMainFrame()->GetToolbarManager();

    if (pToolMng->ToolBarPtr(CSCToolbarManager::ID_COMWIZARD_TOOLBAR)) {
        if (bShow && GetMainFrame()->IsCurrInst(CSCBuCommon::IT_DPin96))
            pToolMng->ShowToolbar(CSCToolbarManager::ID_COMWIZARD_TOOLBAR);
        else
            pToolMng->HideToolbar(CSCToolbarManager::ID_COMWIZARD_TOOLBAR);
    }
}



void
CSCBringupView::OnIdle(wxIdleEvent & event)
{
    // update cursor position
    SetCursorStatus(GetTextEdit()->GetInsertionPoint());
    event.Skip();
}

void
CSCBringupView::SetCursorStatus(long lPosCur)
{
    if (lPosCur != m_lPosCur) {
        wxTextCoord lCol, lRow;

        m_pTextEdit->PositionToXY(lPosCur, &lCol, &lRow);

        m_lPosCur = lPosCur;

        GetMainFrame()->SetLineColStatus(lRow, lCol);
    }
}

void
CSCBringupView::SetCursorToStopPos(long lendpos)
{
    SetCursorStatus(lendpos);
    GetMDIChildFrame()->Enable();
    GetMDIChildFrame()->Activate();
    m_pTextEdit->SetFocus();

#ifdef __WXMSW__
    m_pTextEdit->SetInsertionPoint(lendpos);
#else

#ifdef BU_WXWIN_2_8
    m_pTextEdit->SetSelection(lendpos, lendpos);
#else
    m_pTextEdit->SetSelection(lendpos + 1, lendpos);
#endif

    m_pTextEdit->WriteText(" ");
    m_pTextEdit->Remove(lendpos, lendpos + 1);
#ifndef __WXMSW__
    m_pTextEdit->CSCScrollToCursor();
#endif
#endif
}
