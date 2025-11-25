#if defined(__GNUG__) && !defined(NO_GCC_PRAGMA)
#pragma implementation "start_diagsDlg.h"
#endif

#include "wx/wxprec.h"

#ifdef __BORLANDC__
#pragma hdrstop
#endif

#ifndef WX_PRECOMP
#include "wx/wx.h"
#endif

#include "start_diagsDlg.h"
#include "versionmismatch.h"
#include "unloaddlg.h"

extern bool g_abort;
extern const int SIZE = 1024;

extern char testerName[SIZE];
extern bool gUnload;
extern bool gKill;

extern bool gForseRestartTester;
extern wxMutex g_WaitGuiRespondMutex;
extern wxCondition g_GuiRespondCondition;

extern bool gAbortCancel;
extern wxMutex g_AbortCancelMutex;
extern wxCondition g_AbortCancelCondition;


IMPLEMENT_CLASS( start_diagsDialog, wxDialog )
BEGIN_EVENT_TABLE( start_diagsDialog, wxDialog )
    EVT_INIT_DIALOG(start_diagsDialog::OnInitDialog)
    EVT_BUTTON(ID_BTN_ABORT, start_diagsDialog::OnBtnAbort)
    EVT_MENU( SD_GAUGE_POS, start_diagsDialog::OnSetGaugePos )
    EVT_MENU( SD_WRITE_LOG, start_diagsDialog::OnWriteLog )
    EVT_MENU( SD_CLOSE_MAIN_DLG, start_diagsDialog::OnCloseMainDlg )
    EVT_MENU( SD_ASK_UNLOAD, start_diagsDialog::OnUnloadTestProgram )
    EVT_MENU( SD_ASK_REVISIONS, start_diagsDialog::OnRevisionsMismatch )
    EVT_MENU( SD_ENABLE_ABORT_BTN, start_diagsDialog::OnSetEnableAbortBtn )
    EVT_MENU( SD_FORCE_ABORT, start_diagsDialog::OnAskAbort )
END_EVENT_TABLE()


start_diagsDialog::start_diagsDialog( wxWindow* parent, const wxString& caption)
{
    Create(parent, caption);
}

bool start_diagsDialog::Create( wxWindow* parent, const wxString& caption)
{
    SetExtraStyle(wxWS_EX_BLOCK_EVENTS);
    wxDialog::Create( parent, ID_START_DIAGDLG, caption, wxDefaultPosition, wxDefaultSize, +wxCAPTION|wxSYSTEM_MENU/*|wxSTAY_ON_TOP*/ );

    CreateControls();
    if (GetSizer())
    {
        GetSizer()->SetSizeHints(this);
    }
    Centre();

    return true;
}

void start_diagsDialog::CreateControls()
{    
    start_diagsDialog* itemDialog1 = this;

    wxBoxSizer* itemBoxSizer2 = new wxBoxSizer(wxVERTICAL);
    itemDialog1->SetSizer(itemBoxSizer2);

    wxBoxSizer* itemBoxSizer3 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer2->Add(itemBoxSizer3, 0, +wxALIGN_CENTER_HORIZONTAL|wxALL, 5);

    m_pGauge = new wxGauge( itemDialog1, wxID_ANY, 100, wxDefaultPosition, wxSize(300, 15), wxTAB_TRAVERSAL );
    itemBoxSizer3->Add(m_pGauge, 0, +wxALIGN_CENTER_VERTICAL|wxALL|wxADJUST_MINSIZE, 5);

    wxSize sizeStaticText;
    sizeStaticText.SetWidth(300);
    if (gUnload || gKill)
        sizeStaticText.SetHeight(15);
    else
        sizeStaticText.SetHeight(60);

    m_TextLog = new wxStaticText( itemDialog1, ID_TEXT_STATE, _T(""), wxDefaultPosition, sizeStaticText);
    itemBoxSizer3->Add(m_TextLog, 0, +wxALIGN_CENTER_VERTICAL|wxALL, 5);

    wxSize size = wxDefaultSize;
    if (gUnload || gKill)
    {
        size.SetHeight(0);
        size.SetWidth(0);
    }
    wxBoxSizer* itemBoxSizer4 = new wxBoxSizer(wxHORIZONTAL);
    itemBoxSizer2->Add(itemBoxSizer4, 0, +wxALIGN_CENTER_HORIZONTAL|wxALL, 5);

    m_BtnAbort = new wxButton( itemDialog1, ID_BTN_ABORT, _("Abort"), wxDefaultPosition, size, wxTAB_TRAVERSAL );
    itemBoxSizer4->Add(m_BtnAbort, 0, +wxALIGN_CENTER_VERTICAL|wxALL, 5);

    m_BtnDummy = new wxButton( itemDialog1, ID_BTN_DUMMY, _(""), wxPoint(-10, -10), wxSize(0, 0), wxTAB_TRAVERSAL );

    m_BtnDummy->SetFocus();
}

void start_diagsDialog::WriteLog(wxString strLog)
{
    m_TextLog->SetLabel(strLog);
    m_TextLog->Wrap(300);
    m_BtnAbort->Update();
    m_TextLog->FitInside();
    Update();
}

void start_diagsDialog::SetGaugePos(int iPos)
{
    m_pGauge->SetValue(iPos);
    Update();
}

void start_diagsDialog::OnInitDialog(wxInitDialogEvent& event)
{
    m_BtnAbort->Show(true);
    event.Skip();
}

void start_diagsDialog::OnBtnAbort(wxCommandEvent& event)
{
    DoAbort(true);
}

void start_diagsDialog::DoAbort(bool bAskAbort)
{
    wxMutexLocker lock(g_AbortCancelMutex);

    gAbortCancel = true;

    if (bAskAbort)
    {
        if (::wxMessageBox("Are you sure you want to Abort?", "Confirm", wxYES_NO, this) == wxYES)
        {
            g_abort = true;
            Destroy();
        }
        m_BtnDummy->SetFocus();
    }
    else
    {
        g_abort = true;
        Destroy();
    }

    gAbortCancel = false;

    g_AbortCancelCondition.Broadcast();
}

void start_diagsDialog::OnSetGaugePos(wxCommandEvent& event)
{
    int iPos = *((int*)event.GetClientData());
    SetGaugePos(iPos);
}

void start_diagsDialog::OnWriteLog(wxCommandEvent& event)
{
    char* szMessage = ((char*)event.GetClientData());
    WriteLog(szMessage);
}

void start_diagsDialog::OnCloseMainDlg(wxCommandEvent& event)
{
    Destroy();
}

void start_diagsDialog::OnUnloadTestProgram(wxCommandEvent& event)
{
    UnloadDlg dlg(this);
    dlg.ShowModal();

    wxMutexLocker lock(g_WaitGuiRespondMutex);
    g_GuiRespondCondition.Broadcast();
}

void start_diagsDialog::OnRevisionsMismatch(wxCommandEvent& event)
{
    char szTRev[512];
    char szSRev[512];
    char* szRevisions = ((char*)event.GetClientData());
    char* brk = strpbrk(szRevisions, "\n");
    if (brk)
    {
        int ii = brk - szRevisions;
        strncpy(szTRev, szRevisions, ii);
        szTRev[ii] = '\0';
        strcpy(szSRev, brk + 1);
    }
    else
    {
        szTRev[0] = '\0';
        szSRev[0] = '\0';
    }
    Versionmismatch dlg(this, szTRev, szSRev);
    dlg.ShowModal();

    wxMutexLocker lock(g_WaitGuiRespondMutex);
    g_GuiRespondCondition.Broadcast();
}

void start_diagsDialog::OnSetEnableAbortBtn(wxCommandEvent& event)
{
    int iEnable = *((int*)event.GetClientData());

    m_BtnAbort->Enable(iEnable == 1 ? true : false);
}

void start_diagsDialog::OnAskAbort(wxCommandEvent& event)
{
    char* szMessage = ((char*)event.GetClientData());
    wxMessageDialog msg(NULL, szMessage, "Error", +wxOK|wxCENTRE);
    msg.ShowModal();
    DoAbort(false);
}

