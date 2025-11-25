//-----------------------------------------------------------------------------
//
//  Workfile:       ARAMSSubstRD.cpp
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        19/6/2006 (dd/mm/yyyy)
//
//  Author:         Armen Margaryan
//
//  Description:    ARAMS susbstate row data enter/edit dialog.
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
#include "ARAMSSubstRD.h"
#include "cgemGUIid.h"
#include "cgemGUIFrm.h"

#include "CfgEquip.h"
#include "ARAMSCtrlTSEM.h"

using namespace cgem;
using namespace amcl::mt;

namespace
{

};

IMPLEMENT_CLASS(ARAMSSubstRD, wxDialog)
BEGIN_EVENT_TABLE(ARAMSSubstRD, wxDialog)
    EVT_BUTTON(wxID_OK, ARAMSSubstRD::onOK)    
END_EVENT_TABLE()

ARAMSSubstRD::ARAMSSubstRD(cgemGUIFrm* parent, bool bAddNew)
    : wxDialog(parent, wxID_ANY, wxString(_T("ARAMS substate")),
           wxDefaultPosition, wxDefaultSize, 
           wxDEFAULT_DIALOG_STYLE)
    , m_pParent(parent)
    , m_pDrv(parent->getGEM())
{
    InitView(this);

    m_txtSubstCode->SetMaxLength(4);
    m_txtSubstText->SetMaxLength(80);

    if(bAddNew)
    {
        SetTitle(wxT("Add ARAMS substate"));
    }
    else
    {
        SetTitle(wxT("Edit ARAMS substate"));
    }
}

ARAMSSubstRD::~ARAMSSubstRD(void)
{
}

void ARAMSSubstRD::onOK(wxCommandEvent& event)
{
    if (Validate() && TransferDataFromWindow())
    {
        if(m_sCode.IsEmpty() || m_sText.IsEmpty())
        {
            wxMessageBox("Both 'Code' and 'Text' should be specified!",
                g_szAPPNAME, wxICON_ERROR);
            return;
        }

        if(!isCodeValid(m_sCode))
        {
            wxMessageBox("The 'Code' is not a valid user"
                " defined code for ARAMS substate!", 
                g_szAPPNAME, wxICON_ERROR);
            return;
        }

        if(!isTextValid(m_sText))
        {
            wxMessageBox("The 'Text' is not a valid text description"
                " for the ARAMS substate!", 
                g_szAPPNAME, wxICON_ERROR);
            return;
        }

        if(!isCodeTextValid(m_sCode, m_sText))
        {
            wxMessageBox("The 'Code' does not correspond to the 'Text'!", 
                g_szAPPNAME, wxICON_ERROR);
            return;
        }
#if wxCHECK_VERSION(2,8,0)
        EndDialog(wxID_OK);
#else
        wxCommandEvent event;
        wxDialog::OnOK(event);
#endif
        
    }
}

bool ARAMSSubstRD::isCodeValid(const wxString& sCode) const
{
    if(ARAMSCtrl::isValidSubstateCode(sCode.c_str()))
    {
        //check whether the code is a user-defined or not
        if(ARAMSCtrl::getCodeOwner(sCode.c_str()) == USER_DEFINED)
        {
            return true;
        }
    }
    return false;
}

bool ARAMSSubstRD::isTextValid(const wxString& sText) const
{
    if(sText.length() >= 5 && sText.length() <= 80)
    {
        char szBuf[5] = {0};
        strncpy(szBuf, sText.c_str(), 4);

        if(strcmp(szBuf, "PRD/") == 0 ||
            strcmp(szBuf, "SBY/") == 0 ||
            strcmp(szBuf, "ENG/") == 0 ||
            strcmp(szBuf, "SDT/") == 0 ||
            strcmp(szBuf, "UDT/") == 0 ||
            strcmp(szBuf, "NST/") == 0)
        {
            return true;
        }
    }
    return false;
}

bool ARAMSSubstRD::isCodeTextValid(const wxString& sCode,
                                   const wxString& sText) const
{
    char szBuf[4] = {0};
    strncpy(szBuf, sText.c_str(), 3);

    eARAMSState state = ARAMSCtrl::getARAMSBasicState(sCode.c_str());
    if(strcmp(szBuf, ARAMSCtrl::getARAMSBasicStateAbbrev(state)) == 0)
    {
        return true;
    }
    return false;
}

wxSizer* ARAMSSubstRD::InitView(wxWindow* parent, bool bFit, bool bSetSizer)
{
    wxBoxSizer* item0 = new wxBoxSizer(wxVERTICAL);

    wxStaticBox* item2 = new wxStaticBox(parent, -1, wxT(""));
    wxStaticBoxSizer* item1 = new wxStaticBoxSizer(item2, wxHORIZONTAL);

    wxFlexGridSizer* item3 = new wxFlexGridSizer(2, 0, 0);
    item3->AddGrowableCol(1);

    wxStaticText* item4 = new wxStaticText(parent, ID_TEXT, 
        wxT("Code:"), wxDefaultPosition, wxDefaultSize, 0);

    item3->Add(item4, 0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxALL, 5);

    m_txtSubstCode = new wxTextCtrl(parent, ID_TEXT_ARAMS_SUBST_CODE, 
        wxT(""), wxDefaultPosition, wxSize(250,-1), 0,
        wxTextValidator(wxFILTER_ASCII, &m_sCode));

    m_txtSubstCode->SetName(wxT("m_txtSubstCode"));
    item3->Add(m_txtSubstCode, 0, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, 5);

    wxStaticText* item6 = new wxStaticText(parent, ID_TEXT, 
        wxT("Text:"), wxDefaultPosition, wxDefaultSize, 0);

    item3->Add(item6, 0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxALL, 5);

    m_txtSubstText = new wxTextCtrl(parent, ID_TEXT_ARAMS_SUBST_TEXT, 
        wxT(""), wxDefaultPosition, wxSize(250,-1), 0,
        wxTextValidator(wxFILTER_ASCII, &m_sText));

    m_txtSubstText->SetName(wxT("m_txtSubstText"));
    item3->Add(m_txtSubstText, 0, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, 5);

    item1->Add(item3, 0, 
        wxGROW|wxALIGN_CENTER_VERTICAL|wxLEFT|wxRIGHT|wxBOTTOM, 5);

    item0->Add(item1, 0, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, 5);

    wxStaticBox* item9 = new wxStaticBox(parent, -1, wxT("Notes"));
    wxStaticBoxSizer* item8 = new wxStaticBoxSizer(item9, wxVERTICAL);

    wxFlexGridSizer* item10 = new wxFlexGridSizer(1, 0, 0);
    item10->AddGrowableCol(0);

    wxStaticText* item11 = new wxStaticText(parent, ID_TEXT, 
        wxT("The 'Code' field should contain 4 chars where the first char is \n")
        wxT("a digit between 1 and 6, the second char is a digit between \n")
        wxT("0 and 9 and the third and forth chars are between 01 and 9z."),
        wxDefaultPosition, wxDefaultSize, 0);
    item10->Add(item11, 0, wxGROW|wxALL, 5);

    item8->Add(item10, 0, wxALIGN_CENTER_HORIZONTAL, 5);

    wxFlexGridSizer* item12 = new wxFlexGridSizer(1, 0, 0);
    item12->AddGrowableCol(0);

    wxStaticText* item13 = new wxStaticText(parent, ID_TEXT, 
        wxT("The 'Text' field should begin with one of the following prefixes\n")
        wxT("according to the first char of the 'Code' field (a digit between \n")
        wxT("1 and 6)."),
        wxDefaultPosition, wxDefaultSize, 0);
    item12->Add(item13, 0, wxGROW|wxALL, 5);

    item8->Add(item12, 0, wxALIGN_CENTER_HORIZONTAL, 5);

    wxGridSizer* item14 = new wxGridSizer(1, 0, 0);

    wxStaticText* item15 = new wxStaticText(parent, ID_TEXT, 
        wxT("'Code' - 'Prefix'  accordance:"), wxDefaultPosition, 
        wxDefaultSize, 0);

    item14->Add(item15, 0, wxALIGN_CENTER_HORIZONTAL|wxALL, 5);

    item8->Add(item14, 0, wxGROW, 5);

    wxGridSizer* item16 = new wxGridSizer(3, 0, 0);

    wxStaticText* item17 = new wxStaticText(parent, ID_TEXT, 
        wxT("1*** - PRD/"), wxDefaultPosition, wxDefaultSize, 0);

    item16->Add(item17, 0, wxALIGN_CENTER_HORIZONTAL|wxALL, 5);

    wxStaticText* item18 = new wxStaticText(parent, ID_TEXT, 
        wxT("2*** - SBY/"), wxDefaultPosition, wxDefaultSize, 0);

    item16->Add(item18, 0, wxALIGN_CENTER|wxALL, 5);

    wxStaticText* item19 = new wxStaticText(parent, ID_TEXT, 
        wxT("3*** - ENG/"), wxDefaultPosition, wxDefaultSize, 0);

    item16->Add(item19, 0, wxALIGN_CENTER|wxALL, 5);

    wxStaticText* item20 = new wxStaticText(parent, ID_TEXT, 
        wxT("4*** - SDT/"), wxDefaultPosition, wxDefaultSize, 0);

    item16->Add(item20, 0, wxALIGN_CENTER|wxALL, 5);

    wxStaticText* item21 = new wxStaticText(parent, ID_TEXT, 
        wxT("5*** - UDT/"), wxDefaultPosition, wxDefaultSize, 0);

    item16->Add(item21, 0, wxALIGN_CENTER|wxALL, 5);

    wxStaticText* item22 = new wxStaticText(parent, ID_TEXT, 
        wxT("6*** - NST/"), wxDefaultPosition, wxDefaultSize, 0);

    item16->Add(item22, 0, wxALIGN_CENTER|wxALL, 5);

    item8->Add(item16, 0, wxGROW, 5);

    item0->Add(item8, 0, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, 5);

    wxBoxSizer* item23 = new wxBoxSizer(wxHORIZONTAL);

    wxButton* item24 = new wxButton(parent, wxID_OK, 
        wxT("OK"), wxDefaultPosition, wxDefaultSize, 0);

    item24->SetDefault();
    item23->Add(item24, 0, wxALIGN_CENTER|wxALL, 5);

    wxButton* item25 = new wxButton(parent, wxID_CANCEL, 
        wxT("Cancel"), wxDefaultPosition, wxDefaultSize, 0);

    item23->Add(item25, 0, wxALIGN_CENTER|wxALL, 5);

    item0->Add(item23, 0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxBOTTOM, 5);

    if (bSetSizer)
    {
        parent->SetSizer(item0);
        if (bFit)
            item0->SetSizeHints(parent);
    }

    return item0;
}
