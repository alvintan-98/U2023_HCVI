#if defined(__GNUG__) && !defined(NO_GCC_PRAGMA)
#pragma implementation "versionmismatch.h"
#endif

// For compilers that support precompilation, includes "wx/wx.h".
#include "wx/wxprec.h"

#ifdef __BORLANDC__
#pragma hdrstop
#endif

#ifndef WX_PRECOMP
#include "wx/wx.h"
#endif

#include "versionmismatch.h"
#include "start_diags.h"

#define wxID_STATIC_TESTER_REV 10004
#define wxID_STATIC_SOFT_REV 10005
#define ID_BTN_RESTARTTESTER 10001
#define ID_BTN_EXIT 10002
#define ID_BTN_CONTINUE 10003

extern int gCheckRev;

/*!
 * Versionmismatch type definition
 */

IMPLEMENT_DYNAMIC_CLASS( Versionmismatch, wxDialog )

BEGIN_EVENT_TABLE( Versionmismatch, wxDialog )
    EVT_BUTTON( ID_BTN_RESTARTTESTER, Versionmismatch::OnBtnRestartTester )
    EVT_BUTTON( ID_BTN_EXIT, Versionmismatch::OnBtnExit )
END_EVENT_TABLE()

/*!
 * Versionmismatch constructors
 */

Versionmismatch::Versionmismatch()
{
    Init();
}

Versionmismatch::Versionmismatch( wxWindow* parent, char* szTesterRev, char* szSoftwareRev, wxWindowID id, const wxString& caption, const wxPoint& pos, const wxSize& size, signed int style )
{
    Init();
    Create(parent, szTesterRev, szSoftwareRev, id, caption, pos, size, style);
}

bool Versionmismatch::Create( wxWindow* parent, char* szTesterRev, char* szSoftwareRev, wxWindowID id, const wxString& caption, const wxPoint& pos, const wxSize& size, signed int style )
{
    SetExtraStyle(wxWS_EX_BLOCK_EVENTS);
    wxDialog::Create( parent, id, caption, pos, size, style );

    CreateControls(szTesterRev, szSoftwareRev);
    if (GetSizer())
    {
        GetSizer()->SetSizeHints(this);
    }
    Centre();
    return true;
}

Versionmismatch::~Versionmismatch()
{
}

void Versionmismatch::Init()
{
}

void Versionmismatch::CreateControls(char* szTesterRev, char* szSoftwareRev)
{    
    Versionmismatch* itemDialog1 = this;

    wxBoxSizer* itemBoxSizer2 = new wxBoxSizer(wxVERTICAL);
    itemDialog1->SetSizer(itemBoxSizer2);

    wxBoxSizer* itemBoxSizer3 = new wxBoxSizer(wxHORIZONTAL);
    itemBoxSizer2->Add(itemBoxSizer3, 0, +wxALIGN_LEFT|wxALL, 5);

    wxStaticText* itemStaticText4 = new wxStaticText( itemDialog1, wxID_STATIC, _("Tester revision:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer3->Add(itemStaticText4, 0, +wxALIGN_CENTER_VERTICAL|wxALL|wxADJUST_MINSIZE, 5);

    itemBoxSizer3->Add(30, 5, 0, +wxALIGN_CENTER_VERTICAL|wxALL, 5);

    wxStaticText* TesterRevision = new wxStaticText( itemDialog1, wxID_STATIC_TESTER_REV, szTesterRev, wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer3->Add(TesterRevision, 0, +wxALIGN_CENTER_VERTICAL|wxALL|wxADJUST_MINSIZE, 5);

    wxBoxSizer* itemBoxSizer7 = new wxBoxSizer(wxHORIZONTAL);
    itemBoxSizer2->Add(itemBoxSizer7, 0, +wxALIGN_LEFT|wxALL, 5);

    wxStaticText* itemStaticText8 = new wxStaticText( itemDialog1, wxID_STATIC, _("Software revision:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer7->Add(itemStaticText8, 0, +wxALIGN_CENTER_VERTICAL|wxALL|wxADJUST_MINSIZE, 5);

    itemBoxSizer7->Add(15, 5, 0, +wxALIGN_CENTER_VERTICAL|wxALL, 5);

    wxStaticText* SoftwareRevision = new wxStaticText( itemDialog1, wxID_STATIC_SOFT_REV, szSoftwareRev, wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer7->Add(SoftwareRevision, 0, +wxALIGN_CENTER_VERTICAL|wxALL|wxADJUST_MINSIZE, 5);

    wxBoxSizer* itemBoxSizer11 = new wxBoxSizer(wxHORIZONTAL);
    itemBoxSizer2->Add(itemBoxSizer11, 0, +wxALIGN_CENTER_HORIZONTAL|wxALL, 5);

    wxButton* itemButton12 = new wxButton( itemDialog1, ID_BTN_RESTARTTESTER, _("Restart Tester"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton12->SetDefault();
    itemBoxSizer11->Add(itemButton12, 0, +wxALIGN_CENTER_VERTICAL|wxALL, 5);

    wxButton* itemButton13 = new wxButton( itemDialog1, ID_BTN_EXIT, _("Exit"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer11->Add(itemButton13, 0, +wxALIGN_CENTER_VERTICAL|wxALL, 5);
}

void Versionmismatch::OnBtnRestartTester(wxCommandEvent& event)
{
    gCheckRev = CHECK_REV_RESTART_TESTER;
    Close();
}

void Versionmismatch::OnBtnExit(wxCommandEvent& event)
{
    gCheckRev = CHECK_REV_EXIT;
    Close();
}

