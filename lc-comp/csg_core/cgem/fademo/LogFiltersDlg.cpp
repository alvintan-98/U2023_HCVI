//-----------------------------------------------------------------------------
//
//  Workfile:       LogFiltersDlg.cpp
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia 2004
//
//  Version:        1.0
//
//  Date:           30/4/2004
//
//  Author:         Armen Margaryan
//
//  Description:    Log filters dialog
//
//-----------------------------------------------------------------------------
//
//  Modification history:
//
//  Date:           30/4/2004
//  Author:         Armen Margaryan
//  Comment:        Initial submission
//
//-----------------------------------------------------------------------------

#include "stdwx.h"
#include "LogFiltersDlg.h"

// the event tables connect the wxWidgets events with the functions (event
// handlers) which process them. It can be also done at run-time, but for the
// simple menu events like this the static method is much simpler.
IMPLEMENT_CLASS(LogFiltersDlg, wxDialog)
BEGIN_EVENT_TABLE(LogFiltersDlg, wxDialog)
    EVT_BUTTON(ID_BUTTON_CLOSE, LogFiltersDlg::OnButtonClose)
END_EVENT_TABLE()


LogFiltersDlg::LogFiltersDlg(const wxString& title, const wxPoint& pos, 
    const wxSize& size) : wxDialog((wxFrame *)NULL, -1, title, pos, size, 
    wxDEFAULT_FRAME_STYLE & (wxCAPTION))
{
    wxPanel* panel = new wxPanel(this);
    
    wxSizer* pSizer = InitView(panel);
    pSizer->SetSizeHints(this);
    
    Logger* pLogger = wxGetApp().getLogger();

    m_chkINFO->SetValue(pLogger->isFiltered(Info));
    m_chkWARN->SetValue(pLogger->isFiltered(Warning));
    m_chkPERR->SetValue(pLogger->isFiltered(PrgError));
    m_chkOERR->SetValue(pLogger->isFiltered(OtherError));
    m_chkSERR->SetValue(pLogger->isFiltered(SysError));
    m_chkDI01->SetValue(pLogger->isFiltered(DiagL01));
    m_chkDI02->SetValue(pLogger->isFiltered(DiagL02));
    m_chkDI03->SetValue(pLogger->isFiltered(DiagL03));
    m_chkDI04->SetValue(pLogger->isFiltered(DiagL04));
    m_chkDI05->SetValue(pLogger->isFiltered(DiagL05));
}

LogFiltersDlg::~LogFiltersDlg()
{
    
}

void LogFiltersDlg::OnButtonClose(wxCommandEvent& event)
{
    Logger* pLogger = wxGetApp().getLogger();

    m_chkINFO->GetValue() ? pLogger->addFilter(Info)       : pLogger->removeFilter(Info);
    m_chkWARN->GetValue() ? pLogger->addFilter(Warning)    : pLogger->removeFilter(Warning);
    m_chkPERR->GetValue() ? pLogger->addFilter(PrgError)   : pLogger->removeFilter(PrgError);
    m_chkOERR->GetValue() ? pLogger->addFilter(OtherError) : pLogger->removeFilter(OtherError);
    m_chkSERR->GetValue() ? pLogger->addFilter(SysError)   : pLogger->removeFilter(SysError);
    m_chkDI01->GetValue() ? pLogger->addFilter(DiagL01)    : pLogger->removeFilter(DiagL01);
    m_chkDI02->GetValue() ? pLogger->addFilter(DiagL02)    : pLogger->removeFilter(DiagL02);
    m_chkDI03->GetValue() ? pLogger->addFilter(DiagL03)    : pLogger->removeFilter(DiagL03);
    m_chkDI04->GetValue() ? pLogger->addFilter(DiagL04)    : pLogger->removeFilter(DiagL04);
    m_chkDI05->GetValue() ? pLogger->addFilter(DiagL05)    : pLogger->removeFilter(DiagL05);


    
    Close(TRUE);
}

wxSizer* LogFiltersDlg::InitView( wxWindow *parent, bool call_fit, bool set_sizer )
{
    wxBoxSizer *item0 = new wxBoxSizer( wxVERTICAL );

    wxStaticBox *item2 = new wxStaticBox( parent, -1, wxT("Log filters") );
    item2->SetFont( wxFont( 8, wxSWISS, wxNORMAL, wxBOLD ) );
    wxStaticBoxSizer *item1 = new wxStaticBoxSizer( item2, wxVERTICAL );

    wxBoxSizer *item3 = new wxBoxSizer( wxHORIZONTAL );

    wxStaticText *item4 = new wxStaticText( parent, -1, 
        wxT("Use the checkboxes below to \n"
        "set (check) and remove filters (uncheck) \n"
        "for specific log messages"),
        wxDefaultPosition, wxDefaultSize, 0 );
    item4->SetFont( wxFont( 8, wxSWISS, wxNORMAL, wxNORMAL ) );
#if defined(__WXMSW__) && !(wxCHECK_VERSION(2,3,0))
    item4->SetSize( item4->GetBestSize() );
#endif
    item3->Add( item4, 0, wxALIGN_CENTER, 5 );

    wxButton *item5 = new wxButton( parent, ID_BUTTON_CLOSE, wxT("Close"), wxDefaultPosition, wxDefaultSize, 0 );
    item3->Add( item5, 0, wxLEFT, 5 );

    item1->Add( item3, 0, static_cast<int>(wxGROW)|wxALIGN_CENTER_VERTICAL|wxALL, 5 );

    wxBoxSizer *item6 = new wxBoxSizer( wxVERTICAL );

    wxBoxSizer *item7 = new wxBoxSizer( wxHORIZONTAL );

    m_chkINFO = new wxCheckBox( parent, ID_CHECKBOX_INFO, wxT("INFO"), wxDefaultPosition, wxSize(70,-1), 0 );
    m_chkINFO->SetName( "m_chkINFO" );
    item7->Add( m_chkINFO, 0, static_cast<int>(wxALIGN_CENTER)|wxALL, 5 );

    wxStaticText *item9 = new wxStaticText( parent, -1, wxT("Generic information messages"), wxDefaultPosition, wxSize(200,-1), 0 );
    item7->Add( item9, 0, static_cast<int>(wxALIGN_CENTER)|wxALL, 5 );

    item6->Add( item7, 0, wxALIGN_CENTER_VERTICAL, 5 );

    wxBoxSizer *item10 = new wxBoxSizer( wxHORIZONTAL );

    m_chkWARN = new wxCheckBox( parent, ID_CHECKBOX_WARN, wxT("WARN"), wxDefaultPosition, wxSize(70,-1), 0 );
    m_chkWARN->SetName( "m_chkWARN" );
    item10->Add( m_chkWARN, 0, static_cast<int>(wxALIGN_CENTER)|wxALL, 5 );

    wxStaticText *item12 = new wxStaticText( parent, -1, wxT("Warning messages"), wxDefaultPosition, wxSize(200,-1), 0 );
    item10->Add( item12, 0, static_cast<int>(wxALIGN_CENTER)|wxALL, 5 );

    item6->Add( item10, 0, wxALIGN_CENTER_VERTICAL, 5 );

    wxBoxSizer *item13 = new wxBoxSizer( wxHORIZONTAL );

    m_chkPERR = new wxCheckBox( parent, ID_CHECKBOX_PERR, wxT("PERR"), wxDefaultPosition, wxSize(70,-1), 0 );
    m_chkPERR->SetName( "m_chkPERR" );
    item13->Add( m_chkPERR, 0, static_cast<int>(wxALIGN_CENTER)|wxALL, 5 );

    wxStaticText *item15 = new wxStaticText( parent, -1, wxT("Program error messages"), wxDefaultPosition, wxSize(200,-1), 0 );
    item13->Add( item15, 0, static_cast<int>(wxALIGN_CENTER)|wxALL, 5 );

    item6->Add( item13, 0, wxALIGN_CENTER_VERTICAL, 5 );

    wxBoxSizer *item16 = new wxBoxSizer( wxHORIZONTAL );

    m_chkSERR = new wxCheckBox( parent, ID_CHECKBOX_SERR, wxT("SERR"), wxDefaultPosition, wxSize(70,-1), 0 );
    m_chkSERR->SetName( "m_chkSERR" );
    item16->Add( m_chkSERR, 0, static_cast<int>(wxALIGN_CENTER)|wxALL, 5 );

    wxStaticText *item18 = new wxStaticText( parent, -1, wxT("System error messages"), wxDefaultPosition, wxSize(200,-1), 0 );
    item16->Add( item18, 0, static_cast<int>(wxALIGN_CENTER)|wxALL, 5 );

    item6->Add( item16, 0, wxALIGN_CENTER_VERTICAL, 5 );

    wxBoxSizer *item19 = new wxBoxSizer( wxHORIZONTAL );

    m_chkOERR = new wxCheckBox( parent, ID_CHECKBOX_OERR, wxT("OERR"), wxDefaultPosition, wxSize(70,-1), 0 );
    m_chkOERR->SetName( "m_chkOERR" );
    item19->Add( m_chkOERR, 0, static_cast<int>(wxALIGN_CENTER)|wxALL, 5 );

    wxStaticText *item21 = new wxStaticText( parent, -1, wxT("Other error messages"), wxDefaultPosition, wxSize(200,-1), 0 );
    item19->Add( item21, 0, static_cast<int>(wxALIGN_CENTER)|wxALL, 5 );

    item6->Add( item19, 0, wxALIGN_CENTER_VERTICAL, 5 );

    wxBoxSizer *item22 = new wxBoxSizer( wxHORIZONTAL );

    m_chkDI01 = new wxCheckBox( parent, ID_CHECKBOX_DI01, wxT("DI01"), wxDefaultPosition, wxSize(70,-1), 0 );
    m_chkDI01->SetName( "m_chkDI01" );
    item22->Add( m_chkDI01, 0, static_cast<int>(wxALIGN_CENTER)|wxALL, 5 );

    wxStaticText *item24 = new wxStaticText( parent, -1, wxT("HSMS driver's diagnostic messages"), wxDefaultPosition, wxSize(200,-1), 0 );
    item22->Add( item24, 0, static_cast<int>(wxALIGN_CENTER)|wxALL, 5 );

    item6->Add( item22, 0, wxALIGN_CENTER_VERTICAL, 5 );

    wxBoxSizer *item25 = new wxBoxSizer( wxHORIZONTAL );

    m_chkDI02 = new wxCheckBox( parent, ID_CHECKBOX_DI02, wxT("DI02"), wxDefaultPosition, wxSize(70,-1), 0 );
    m_chkDI02->SetName( "m_chkDI02" );
    item25->Add( m_chkDI02, 0, static_cast<int>(wxALIGN_CENTER)|wxALL, 5 );

    wxStaticText *item27 = new wxStaticText( parent, -1, wxT("SECS2 messages send and receive"), wxDefaultPosition, wxSize(200,-1), 0 );
    item25->Add( item27, 0, static_cast<int>(wxALIGN_CENTER)|wxALL, 5 );

    item6->Add( item25, 0, wxALIGN_CENTER_VERTICAL, 5 );

    wxBoxSizer *item28 = new wxBoxSizer( wxHORIZONTAL );

    m_chkDI03 = new wxCheckBox( parent, ID_CHECKBOX_DI03, wxT("DI03"), wxDefaultPosition, wxSize(70,-1), 0 );
    m_chkDI03->SetName( "m_chkDI03" );
    item28->Add( m_chkDI03, 0, static_cast<int>(wxALIGN_CENTER)|wxALL, 5 );

    wxStaticText *item30 = new wxStaticText( parent, -1, wxT("SML messages send and receive"), wxDefaultPosition, wxSize(200,-1), 0 );
    item28->Add( item30, 0, static_cast<int>(wxALIGN_CENTER)|wxALL, 5 );

    item6->Add( item28, 0, wxALIGN_CENTER_VERTICAL, 5 );

    wxBoxSizer *item31 = new wxBoxSizer( wxHORIZONTAL );

    m_chkDI04 = new wxCheckBox( parent, ID_CHECKBOX_DI04, wxT("DI04"), wxDefaultPosition, wxSize(70,-1), 0 );
    m_chkDI04->SetName( "m_chkDI04" );
    item31->Add( m_chkDI04, 0, static_cast<int>(wxALIGN_CENTER)|wxALL, 5 );

    wxStaticText *item33 = new wxStaticText( parent, -1, wxT("Program internal logic diagnostic"), wxDefaultPosition, wxSize(200,-1), 0 );
    item31->Add( item33, 0, static_cast<int>(wxALIGN_CENTER)|wxALL, 5 );

    item6->Add( item31, 0, wxALIGN_CENTER_VERTICAL, 5 );

    wxBoxSizer *item34 = new wxBoxSizer( wxHORIZONTAL );

    m_chkDI05 = new wxCheckBox( parent, ID_CHECKBOX_DI05, wxT("DI05"), wxDefaultPosition, wxSize(70,-1), 0 );
    m_chkDI05->SetName( "m_chkDI05" );
    item34->Add( m_chkDI05, 0, static_cast<int>(wxALIGN_CENTER)|wxALL, 5 );

    wxStaticText *item36 = new wxStaticText( parent, -1, wxT("Callback notification diagnostic"), wxDefaultPosition, wxSize(200,-1), 0 );
    item34->Add( item36, 0, static_cast<int>(wxALIGN_CENTER)|wxALL, 5 );

    item6->Add( item34, 0, wxALIGN_CENTER_VERTICAL, 5 );

    item1->Add( item6, 0, wxALIGN_CENTER_VERTICAL, 5 );

    item0->Add( item1, 0, static_cast<int>(wxALIGN_CENTER_VERTICAL)|wxALL, 5 );

    if (set_sizer)
    {
        parent->SetAutoLayout( TRUE );
        parent->SetSizer( item0 );
        if (call_fit)
        {
            item0->Fit( parent );
            item0->SetSizeHints( parent );
        }
    }
    
    return item0;
}

