//-----------------------------------------------------------------------------
//
//  Workfile:       ARAMSSympRD.cpp
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        20/6/2006 (dd/mm/yyyy)
//
//  Author:         Armen Margaryan
//
//  Description:    ARAMS symptom table row data add/edit dialog.
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           20/6/2006
//  Author:         Armen Margaryan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------
#include "wxprec.h"
#include "ARAMSSympRD.h"
#include "cgemGUIid.h"
#include "cgemGUIFrm.h"

#include "CfgEquip.h"
#include "ARAMSCtrlTSEM.h"

using namespace cgem;
using namespace amcl::mt;

namespace
{

};

IMPLEMENT_CLASS(ARAMSSympRD, wxDialog)
BEGIN_EVENT_TABLE(ARAMSSympRD, wxDialog)
    EVT_BUTTON(wxID_OK, ARAMSSympRD::onOK)    
END_EVENT_TABLE()

ARAMSSympRD::ARAMSSympRD(cgemGUIFrm* parent, bool bAddNew)
    : wxDialog(parent, wxID_ANY, wxString(_T("ARAMS symptom")),
           wxDefaultPosition, wxDefaultSize, 
           wxDEFAULT_DIALOG_STYLE)
    , m_pParent(parent)
    , m_pDrv(parent->getGEM())
{
    InitView(this);

    m_txtSympID->SetMaxLength(10);
    m_txtSympIndicator->SetMaxLength(4);
    m_txtSympText->SetMaxLength(80);

    if(bAddNew)
    {
        SetTitle(wxT("Add ARAMS symptom"));
    }
    else
    {
        SetTitle(wxT("Edit ARAMS symptom"));
    }
}

ARAMSSympRD::~ARAMSSympRD(void)
{
}

void ARAMSSympRD::onOK(wxCommandEvent& event)
{
    if (Validate() && TransferDataFromWindow())
    {
        if(m_sID == "0")
        {
            wxMessageBox("The 'ID' can not be equal to '0'!", 
                g_szAPPNAME, wxICON_ERROR);
            return;
        }

        if(m_sIndicator.length() < 1 || m_sIndicator.length() > 4)
        {
            wxMessageBox("The 'Indicator' can not be empty or contain"
                " more than 4 symbols!", g_szAPPNAME, wxICON_ERROR);
            return;
        }

        if(!isIndicatorValid(m_sIndicator))
        {
            wxMessageBox("The 'Indicator' is not a valid code indicator"
                " for ARAMS substate!", g_szAPPNAME, wxICON_ERROR);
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

bool ARAMSSympRD::isIndicatorValid(const wxString& sIndicator) const
{
    size_t nLen = sIndicator.length();

    if(nLen >= 1  && nLen <= 4)
    {
        if(sIndicator[0] >= '1' &&  sIndicator[0] <='6')
        {
            if(nLen >=2)
            {
                if(sIndicator[1] >= '0' &&  sIndicator[1] <='9')
                {
                    for(size_t i = 2 ; i < nLen; ++i)
                    {
                        if((sIndicator[i] >= '0' && sIndicator[i] <= '9') ||
                            (sIndicator[i] >= 'A' && sIndicator[i] <= 'Z') ||
                            (sIndicator[i] >= 'a' && sIndicator[i] <= 'z'))
                        {
                            continue;
                        }
                        else
                        {
                            return false;
                        }
                    }
                    return true;
                }
            }
            else
            {
                return true;
            }
        }
    }

    return false;
}

wxSizer* ARAMSSympRD::InitView(wxWindow* parent, bool bFit, bool bSetSizer)
{
    wxBoxSizer* item0 = new wxBoxSizer(wxVERTICAL);

    wxStaticBox* item2 = new wxStaticBox(parent, -1, wxT(""));
    wxStaticBoxSizer* item1 = new wxStaticBoxSizer(item2, wxHORIZONTAL);

    wxFlexGridSizer* item3 = new wxFlexGridSizer(2, 0, 0);
    item3->AddGrowableCol(1);

    wxStaticText* item4 = new wxStaticText(parent, ID_TEXT, 
        wxT("ID:"), wxDefaultPosition, wxDefaultSize, 0);

    item3->Add(item4, 0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxALL, 5);

    m_txtSympID = new wxTextCtrl(parent, ID_TEXT_ARAMS_SYMP_ID, 
        wxT(""), wxDefaultPosition, wxSize(250,-1), 0,
        wxTextValidator(wxFILTER_NUMERIC, &m_sID));

    m_txtSympID->SetName(wxT("m_txtSympID"));
    item3->Add(m_txtSympID, 0, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, 5);

    wxStaticText* item6 = new wxStaticText(parent, ID_TEXT, 
        wxT("Indicator:"), wxDefaultPosition, wxDefaultSize, 0);

    item3->Add(item6, 0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxALL, 5);

    m_txtSympIndicator = new wxTextCtrl(parent, ID_TEXT_ARAMS_SYMP_INDICATOR, 
        wxT(""), wxDefaultPosition, wxSize(250,-1), 0,
        wxTextValidator(wxFILTER_ALPHANUMERIC, &m_sIndicator));

    m_txtSympIndicator->SetName(wxT("m_txtSympIndicator"));
    item3->Add(m_txtSympIndicator, 0, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, 5);

    wxStaticText* item8 = new wxStaticText(parent, ID_TEXT, 
        wxT("Text:"), wxDefaultPosition, wxDefaultSize, 0);

    item3->Add(item8, 0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxALL, 5);

    m_txtSympText = new wxTextCtrl(parent, ID_TEXT_ARAMS_SYMP_TEXT, 
        wxT(""), wxDefaultPosition, wxSize(80,-1), 0, 
        wxTextValidator(wxFILTER_ASCII, &m_sText));

    m_txtSympText->SetName(wxT("m_txtSympText"));
    item3->Add(m_txtSympText, 0, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, 5);

    item1->Add(item3, 0, 
        wxGROW|wxALIGN_CENTER_VERTICAL|wxLEFT|wxRIGHT|wxBOTTOM, 5);

    item0->Add(item1, 0, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, 5);

    wxStaticBox* item11 = new wxStaticBox(parent, -1, wxT("Notes"));
    wxStaticBoxSizer* item10 = new wxStaticBoxSizer(item11, wxVERTICAL);

    wxFlexGridSizer* item12 = new wxFlexGridSizer(1, 0, 0);
    item12->AddGrowableCol(0);

    wxStaticText* item13 = new wxStaticText(parent, ID_TEXT, 
        wxT("The specified ID should be unique among all symptoms of the\n")
        wxT("table."),
        wxDefaultPosition, wxDefaultSize, 0);
    item12->Add(item13, 0, wxGROW|wxALL, 5);

    item10->Add(item12, 0, wxALIGN_CENTER_HORIZONTAL, 5);

    wxFlexGridSizer* item14 = new wxFlexGridSizer(1, 0, 0);
    item14->AddGrowableCol(0);

    wxStaticText* item15 = new wxStaticText(parent, ID_TEXT, 
        wxT("The specified Indicator should contain first 1 to 4 chars of\n")
        wxT("the ARAMS substate code to which the symptom may be applied."),
        wxDefaultPosition, wxDefaultSize, 0);
    item14->Add(item15, 0, wxGROW|wxALL, 5);

    item10->Add(item14, 0, wxALIGN_CENTER_HORIZONTAL, 5);

    item0->Add(item10, 0, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, 5);

    wxBoxSizer* item16 = new wxBoxSizer(wxHORIZONTAL);

    wxButton* item17 = new wxButton(parent, wxID_OK, 
        wxT("OK"), wxDefaultPosition, wxDefaultSize, 0);

    item17->SetDefault();
    item16->Add(item17, 0, wxALIGN_CENTER|wxALL, 5);

    wxButton* item18 = new wxButton(parent, wxID_CANCEL, 
        wxT("Cancel"), wxDefaultPosition, wxDefaultSize, 0);

    item16->Add(item18, 0, wxALIGN_CENTER|wxALL, 5);

    item0->Add(item16, 0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxBOTTOM, 5);

    if (bSetSizer)
    {
        parent->SetSizer(item0);
        if (bFit)
            item0->SetSizeHints(parent);
    }

    return item0;
}

