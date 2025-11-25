//-----------------------------------------------------------------------------
//
//  Workfile:       TableDlg.cpp
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        19/6/2006 (dd/mm/yyyy)
//
//  Author:         Armen Margaryan
//
//  Description:    Table creation dialog.
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           19/6/2006
//  Author:         Armen Margaryan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------
#include "wxprec.h"
#include "TableDlg.h"
#include "cgemGUIid.h"
#include "cgemGUIFrm.h"

#include "CfgItemTB.h"

using namespace cgem;
using namespace amcl::mt;

namespace
{

};

IMPLEMENT_CLASS(TableDlg, wxDialog)
BEGIN_EVENT_TABLE(TableDlg, wxDialog)
    EVT_BUTTON(wxID_OK, TableDlg::onOK)
END_EVENT_TABLE()

TableDlg::TableDlg(cgemGUIFrm* parent)
    : wxDialog(parent, wxID_ANY, wxString(_T("Create table")),
           wxDefaultPosition, wxDefaultSize, 
           wxDEFAULT_DIALOG_STYLE)
    , m_pParent(parent)
    , m_pDrv(parent->getGEM())
{
    InitView(this);

    m_txtTblType->SetBackgroundColour(GetBackgroundColour());
    m_txtTblType->SetEditable(false);
    
    m_txtTblType->SetMaxLength(80);
    m_txtTblID->SetMaxLength(80);

    m_txtTblID->SetFocus();
}


TableDlg::~TableDlg(void)
{
}

void TableDlg::onOK(wxCommandEvent& event)
{
    try
    {
        if (Validate() && TransferDataFromWindow())
        {
            if(m_sTblType.length() < 1 || m_sTblType.length() > 80)    
            {
                wxMessageBox("The 'Type' should be specified!",
                    g_szAPPNAME, wxICON_ERROR);
                return;
            }

            CfgItemTB::validateOBJTYPE(m_sTblType.c_str());

            if(m_sTblID.length() < 1 || m_sTblID.length() > 80)    
            {
                wxMessageBox("The 'ID' should be specified!",
                    g_szAPPNAME, wxICON_ERROR);
                return;
            }

            CfgItemTB::validateOBJID(m_sTblID.c_str());

            #if wxCHECK_VERSION(2,8,0)
                EndDialog(wxID_OK);
            #else
                wxCommandEvent event;
                wxDialog::OnOK(event);
            #endif
        }
    }
    catch(CGEMErr& gErr)
    {
        wxMessageBox(gErr.what(), g_szAPPNAME, wxICON_ERROR); 
    }
}

wxSizer* TableDlg::InitView(wxWindow* parent, bool bFit, bool bSetSizer)
{
    wxBoxSizer* item0 = new wxBoxSizer(wxVERTICAL);

    wxStaticBox* item2 = new wxStaticBox(parent, -1, wxT("Table"));
    wxStaticBoxSizer* item1 = new wxStaticBoxSizer(item2, wxHORIZONTAL);

    wxFlexGridSizer* item3 = new wxFlexGridSizer(2, 0, 0);

    wxStaticText* item4 = new wxStaticText(parent, ID_TEXT, 
        wxT("Type:"), wxDefaultPosition, wxDefaultSize, 0);

    item3->Add(item4, 0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxALL, 5);

    m_txtTblType = new wxTextCtrl(parent, ID_TEXT_TBL_TYPE, 
        wxT(""), wxDefaultPosition, wxSize(300,-1), 0, 
        wxTextValidator(wxFILTER_ASCII, &m_sTblType));

    m_txtTblType->SetName(wxT("m_txtTblType"));
    item3->Add(m_txtTblType, 0, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, 5);

    wxStaticText* item6 = new wxStaticText(parent, ID_TEXT, 
        wxT("ID:"), wxDefaultPosition, wxDefaultSize, 0);

    item3->Add(item6, 0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxALL, 5);

    m_txtTblID = new wxTextCtrl(parent, ID_TEXT_TBL_ID, 
        wxT(""), wxDefaultPosition, wxSize(300,-1), 0,
        wxTextValidator(wxFILTER_ASCII, &m_sTblID));

    m_txtTblID->SetName(wxT("m_txtTblID"));
    item3->Add(m_txtTblID, 0, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, 5);

    item1->Add(item3, 0, 
        wxGROW|wxALIGN_CENTER_VERTICAL|wxLEFT|wxRIGHT|wxBOTTOM, 5);

    item0->Add(item1, 0, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, 5);

    wxBoxSizer* item8 = new wxBoxSizer(wxHORIZONTAL);

    wxButton* item9 = new wxButton(parent, wxID_OK, 
        wxT("OK"), wxDefaultPosition, wxDefaultSize, 0);

    item9->SetDefault();
    item8->Add(item9, 0, wxALIGN_CENTER|wxALL, 5);

    wxButton* item10 = new wxButton(parent, wxID_CANCEL, 
        wxT("Cancel"), wxDefaultPosition, wxDefaultSize, 0);

    item8->Add(item10, 0, wxALIGN_CENTER|wxALL, 5);

    item0->Add(item8, 0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxALL, 5);

    if (bSetSizer)
    {
        parent->SetSizer(item0);
        if (bFit)
            item0->SetSizeHints(parent);
    }

    return item0;
}
