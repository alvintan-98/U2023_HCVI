#if defined(__GNUG__) && !defined(NO_GCC_PRAGMA)
#pragma implementation "unloaddlg.h"
#endif

// For compilers that support precompilation, includes "wx/wx.h".
#include "wx/wxprec.h"

#ifdef __BORLANDC__
#pragma hdrstop
#endif

#ifndef WX_PRECOMP
#include "wx/wx.h"
#endif

#include "unloaddlg.h"

/*!
 * UnloadDlg type definition
 */
#define ID_BTN_UNLOAD_CONT 10001
#define ID_BTN_EXIT1 10002

extern bool gUnloadTestProg;

IMPLEMENT_DYNAMIC_CLASS( UnloadDlg, wxDialog )

/*!
 * UnloadDlg event table definition
 */

BEGIN_EVENT_TABLE( UnloadDlg, wxDialog )
    EVT_BUTTON( ID_BTN_UNLOAD_CONT, UnloadDlg::OnBtnContinue )
    EVT_BUTTON( ID_BTN_EXIT1, UnloadDlg::OnBtnExit )
END_EVENT_TABLE()

/*!
 * UnloadDlg constructors
 */

UnloadDlg::UnloadDlg()
{
    Init();
}

UnloadDlg::UnloadDlg( wxWindow* parent, wxWindowID id, const wxString& caption, const wxPoint& pos, const wxSize& size, signed int style )
{
    Init();
    Create(parent, id, caption, pos, size, style);
}

/*!
 * UnloadDlg creator
 */

bool UnloadDlg::Create( wxWindow* parent, wxWindowID id, const wxString& caption, const wxPoint& pos, const wxSize& size, signed int style )
{
    SetExtraStyle(wxWS_EX_BLOCK_EVENTS);
    wxDialog::Create( parent, id, caption, pos, size, style );

    CreateControls();
    if (GetSizer())
    {
        GetSizer()->SetSizeHints(this);
    }
    Centre();
    return true;
}

/*!
 * UnloadDlg destructor
 */

UnloadDlg::~UnloadDlg()
{
}

/*!
 * Member initialisation 
 */

void UnloadDlg::Init()
{
}

/*!
 * Control creation for UnloadDlg
 */

void UnloadDlg::CreateControls()
{    
    UnloadDlg* itemDialog1 = this;

    wxBoxSizer* itemBoxSizer2 = new wxBoxSizer(wxVERTICAL);
    itemDialog1->SetSizer(itemBoxSizer2);

    wxStaticText* itemStaticText3 = new wxStaticText( itemDialog1, wxID_STATIC, _("The tester is already started and loaded.\nUnload test program and continue or exit?"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer2->Add(itemStaticText3, 0, +wxALIGN_CENTER_HORIZONTAL|wxALL|wxADJUST_MINSIZE, 5);

    wxBoxSizer* itemBoxSizer4 = new wxBoxSizer(wxHORIZONTAL);
    itemBoxSizer2->Add(itemBoxSizer4, 0, +wxALIGN_CENTER_HORIZONTAL|wxALL, 5);

    wxButton* itemButton5 = new wxButton( itemDialog1, ID_BTN_UNLOAD_CONT, _("Continue"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton5->SetDefault();
    itemBoxSizer4->Add(itemButton5, 0, +wxALIGN_CENTER_VERTICAL|wxALL, 5);

    wxButton* itemButton6 = new wxButton( itemDialog1, ID_BTN_EXIT1, _("Exit"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer4->Add(itemButton6, 0, +wxALIGN_CENTER_VERTICAL|wxALL, 5);
}

void UnloadDlg::OnBtnContinue(wxCommandEvent& event)
{
    gUnloadTestProg = true;
    Close();
}

void UnloadDlg::OnBtnExit(wxCommandEvent& event)
{
    gUnloadTestProg = false;
    Close();
}


