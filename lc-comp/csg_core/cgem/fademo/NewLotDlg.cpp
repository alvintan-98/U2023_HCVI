//-----------------------------------------------------------------------------
//
//  Workfile:       NewLotDlg.cpp
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        31/3/2005 (dd/mm/yyyy)
//
//  Author:         Armen Margaryan
//
//  Description:    New lot parameters dilaog.
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           31/3/2005
//  Author:         Armen Margaryan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------

#include "stdwx.h"
#include "NewLotDlg.h"


// the event tables connect the wxWidgets events with the functions (event
// handlers) which process them. It can be also done at run-time, but for the
// simple menu events like this the static method is much simpler.
IMPLEMENT_CLASS(NewLotDlg, wxDialog)
BEGIN_EVENT_TABLE(NewLotDlg, wxDialog)

    EVT_BUTTON(ID_OK, NewLotDlg::OnOK)
    EVT_BUTTON(ID_CANCEL, NewLotDlg::OnCancel)
    EVT_RADIOBOX(ID_GROUP_NLTYPE, NewLotDlg::OnChangeType)
    
END_EVENT_TABLE()

NewLotDlg::NewLotDlg(wxWindow *parent, const wxString& title) : 
wxDialog(parent, -1, title)
{
    m_rdType = NULL;
    m_txtLotID = NULL;
    m_txtWaferID = NULL;
    m_txtWafersCount = NULL;
    m_btnOk = NULL;
    m_btnCancel = NULL;

    wxPanel* panel = new wxPanel(this);
    
    wxSizer* pSizer = InitView(panel);
    pSizer->SetSizeHints(this);

    wxCommandEvent event;
    OnChangeType(event);

}

NewLotDlg::~NewLotDlg()
{

}

void NewLotDlg::OnOK(wxCommandEvent& event)
{
    bool bOK = true;
    switch(m_rdType->GetSelection())   
    {
        case 0:
            //no validation required
            break;
        case 1:
            if (m_txtLotID->GetValue().Length() == 0)
            {
                wxMessageBox("The LotID can not be empty!", 
                    "Incorrect LotID", wxICON_ERROR);
                bOK = false;
            }
            break;
        case 2:
            if (m_txtLotID->GetValue().Length() != 0)
            {
                if (m_txtWaferID->GetValue().Length() != 0)
                {
                    if (m_txtWafersCount->GetValue().Length() != 0)
                    {
                        if(atoi(m_txtWafersCount->GetValue().c_str()) <= 0)
                        {
                            wxMessageBox("The Wafers Count is incorrect!", 
                                "Incorrect Wafers Count", wxICON_ERROR);
                            bOK = false;
                        }
                    }
                    else
                    {
                        wxMessageBox("The Wafers Count can not be empty!", 
                            "Incorrect Wafers Count", wxICON_ERROR);
                            bOK = false;
                    }
                }
                else
                {
                    wxMessageBox("The WaferID can not be empty!", 
                        "Incorrect WaferID", wxICON_ERROR);
                    bOK = false;
                }
            }
            else
            {
                wxMessageBox("The LotID can not be empty!", 
                    "Incorrect LotID", wxICON_ERROR);
                bOK = false;
            }
            break;
    }

    if (bOK)
    {
        //wxDialog::OnOK(event);
		EndModal(wxOK);
    }
}

void NewLotDlg::OnCancel(wxCommandEvent& event)
{
    //wxDialog::OnCancel(event);
	EndModal(wxCANCEL);
}

void NewLotDlg::OnChangeType(wxCommandEvent& event)
{
    switch(m_rdType->GetSelection())   
    {
        case 0:
            m_txtLotID->Enable(FALSE);
            m_txtWaferID->Enable(FALSE);
            m_txtWafersCount->Enable(FALSE);
            m_txtMisWafers->Enable(FALSE);
            break;

        case 1:
            m_txtLotID->Enable(TRUE);
            m_txtWaferID->Enable(FALSE);
            m_txtWafersCount->Enable(FALSE);
            m_txtMisWafers->Enable(FALSE);
            break;
    
        case 2:
            m_txtLotID->Enable(TRUE);
            m_txtWaferID->Enable(TRUE);
            m_txtWafersCount->Enable(TRUE);
            m_txtMisWafers->Enable(TRUE);
            break;
    }
}

wxSizer* NewLotDlg::InitView( wxWindow *parent, bool call_fit, bool set_sizer )
{
    wxBoxSizer *item0 = new wxBoxSizer( wxVERTICAL );

    wxBoxSizer *item1 = new wxBoxSizer( wxHORIZONTAL );

    wxString strs2[] = 
    {
        wxT("Without parameters"), 
        wxT("LotID only"), 
        wxT("LotID, Wafers")
    };
    m_rdType = new wxRadioBox( parent, ID_GROUP_NLTYPE, wxT("NEW-LOT Type"), wxDefaultPosition, wxDefaultSize, 3, strs2, 1, wxRA_SPECIFY_COLS );
    m_rdType->SetName( wxT("m_rdType") );
    item1->Add( m_rdType, 0, static_cast<int>(wxGROW)|wxALIGN_CENTER_HORIZONTAL|wxALL, 5 );

    wxStaticBox *item4 = new wxStaticBox( parent, -1, wxT("NEW-LOT Parameters") );
    wxStaticBoxSizer *item3 = new wxStaticBoxSizer( item4, wxVERTICAL );

    wxFlexGridSizer *item5 = new wxFlexGridSizer( 2, 0, 0 );

    wxStaticText *item6 = new wxStaticText( parent, ID_TEXT, wxT("LotID:"), wxDefaultPosition, wxDefaultSize, 0 );
    item5->Add( item6, 0, static_cast<int>(wxALIGN_CENTER_VERTICAL)|wxALL, 5 );

    m_txtLotID = new wxTextCtrl( parent, ID_LOTID, wxT(""), wxDefaultPosition, wxSize(150,-1), 0 );
    m_txtLotID->SetName( wxT("m_txtLotID") );
    item5->Add( m_txtLotID, 0, static_cast<int>(wxALIGN_CENTER)|wxALL, 5 );

    wxStaticText *item8 = new wxStaticText( parent, ID_TEXT, wxT("WaferID:"), wxDefaultPosition, wxDefaultSize, 0 );
    item5->Add( item8, 0, static_cast<int>(wxALIGN_CENTER_VERTICAL)|wxALL, 5 );

    m_txtWaferID = new wxTextCtrl( parent, ID_WAFERID, wxT(""), wxDefaultPosition, wxSize(150,-1), 0 );
    m_txtWaferID->SetName( wxT("m_txtWaferID") );
    item5->Add( m_txtWaferID, 0, static_cast<int>(wxALIGN_CENTER)|wxALL, 5 );

    wxStaticText *item10 = new wxStaticText( parent, ID_TEXT, wxT("Wafers count:"), wxDefaultPosition, wxDefaultSize, 0 );
    item5->Add( item10, 0, static_cast<int>(wxALIGN_CENTER_VERTICAL)|wxALL, 5 );

    m_txtWafersCount = new wxTextCtrl( parent, ID_WAFERNUM, wxT(""), wxDefaultPosition, wxSize(150,-1), 0 );
    m_txtWafersCount->SetName( wxT("m_txtWafersCount") );
    item5->Add( m_txtWafersCount, 0, static_cast<int>(wxALIGN_CENTER)|wxALL, 5 );

    wxStaticText *item12 = new wxStaticText( parent, ID_TEXT, 
        wxT("Missing wafers\n")
        wxT("(comma delimited):"),
        wxDefaultPosition, wxDefaultSize, wxST_NO_AUTORESIZE );
    item5->Add( item12, 0, static_cast<int>(wxALIGN_CENTER_VERTICAL)|wxALL, 5 );

    m_txtMisWafers = new wxTextCtrl( parent, ID_MISWAFER, wxT(""), wxDefaultPosition, wxSize(150,-1), 0 );
    m_txtMisWafers->SetName( wxT("m_txtMisWafers") );
    item5->Add( m_txtMisWafers, 0, static_cast<int>(wxALIGN_CENTER)|wxALL, 5 );

    item3->Add( item5, 0, static_cast<int>(wxALIGN_CENTER)|wxALL, 5 );

    item1->Add( item3, 0, static_cast<int>(wxGROW)|wxALIGN_CENTER_HORIZONTAL|wxALL, 5 );

    item0->Add( item1, 0, static_cast<int>(wxALIGN_CENTER)|wxLEFT|wxRIGHT|wxTOP, 5 );

    wxStaticBox *item15 = new wxStaticBox( parent, -1, wxT("") );
    wxStaticBoxSizer *item14 = new wxStaticBoxSizer( item15, wxHORIZONTAL );

    wxBoxSizer *item16 = new wxBoxSizer( wxHORIZONTAL );

    m_btnOk = new wxButton( parent, ID_OK, wxT("OK"), wxDefaultPosition, wxDefaultSize, 0 );
    m_btnOk->SetDefault();
    m_btnOk->SetName( wxT("m_btnOk") );
    item16->Add( m_btnOk, 0, static_cast<int>(wxALIGN_CENTER)|wxALL, 5 );

    m_btnCancel = new wxButton( parent, ID_CANCEL, wxT("Cancel"), wxDefaultPosition, wxDefaultSize, 0 );
    m_btnCancel->SetName( wxT("m_btnCancel") );
    item16->Add( m_btnCancel, 0, static_cast<int>(wxGROW)|wxALIGN_CENTER_HORIZONTAL|wxALL, 5 );

    item14->Add( item16, 0, wxALIGN_CENTER, 5 );

    item0->Add( item14, 0, static_cast<int>(wxGROW)|wxALIGN_CENTER_VERTICAL|wxLEFT|wxRIGHT|wxBOTTOM, 10 );

    if (set_sizer)
    {
        parent->SetSizer( item0 );
        if (call_fit)
            item0->SetSizeHints( parent );
    }
    
    return item0;
}
