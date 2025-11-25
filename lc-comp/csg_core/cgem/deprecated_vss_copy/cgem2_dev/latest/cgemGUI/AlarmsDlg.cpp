//-----------------------------------------------------------------------------
//
//  Workfile:       AlarmsDlg.cpp
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        12/4/2006 (dd/mm/yyyy)
//
//  Author:         Armen Margaryan
//
//  Description:    Clear alarms dialog.
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           12/4/2006
//  Author:         Armen Margaryan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------

#include "wxprec.h"
#include "AlarmsDlg.h"
#include "cgemGUIid.h"
#include "cgemGUIFrm.h"

#include "CfgEquip.h"

using namespace cgem;
using namespace amcl::mt;

namespace
{
  
};

IMPLEMENT_CLASS(AlarmsDlg, wxDialog)
BEGIN_EVENT_TABLE(AlarmsDlg, wxDialog)
    EVT_BUTTON(ID_BUTTON_CLEAR_ALARM, AlarmsDlg::OnButtonClearAlarm)
END_EVENT_TABLE()

AlarmsDlg::AlarmsDlg(cgemGUIFrm* parent)
    : wxDialog(parent, wxID_ANY, wxString(_T("Clear set alarms")),
           wxDefaultPosition, wxDefaultSize, 
           wxDEFAULT_DIALOG_STYLE)
    , m_pParent(parent)
    , m_pDrv(parent->getGEM())
{
    InitView(this);
    fillSetAL();
}

AlarmsDlg::~AlarmsDlg(void)
{
}

void AlarmsDlg::OnButtonClearAlarm(wxCommandEvent& event)
{
    wxString sAlarm = m_lstAlarms->GetStringSelection();

    if(sAlarm.IsEmpty())
    {
        wxMessageBox("Please select the alarm you want to clear.",
            g_szAPPNAME, wxICON_INFORMATION, this);
        return;
    }
    
    try
    {
        m_pDrv->getCfg()->setAlarm(sAlarm, false);
    }
    catch (CGEMErr& gErr)
    {
        m_pParent->logErrr(gErr.what());
    }

    fillSetAL();

}

void AlarmsDlg::fillSetAL()
{
    m_lstAlarms->Clear();

    try
    {
        std::list<VID> lstALID;
        m_pDrv->getCfg()->getALIDList(lstALID);

        const CfgItemAL* pVarItem = NULL;

        std::list<VID>::iterator iter;
        for (iter = lstALID.begin(); iter != lstALID.end(); ++iter)
        {
            pVarItem = (const CfgItemAL*)m_pDrv->getCfg()->getCfgItemAL(*iter);
            if(pVarItem->getAlarmStatus())
            {
                m_lstAlarms->Append(pVarItem->getName());
            }
        }
    }
    catch (CGEMErr& gErr)
    {
        m_pParent->logErrr(gErr.what());
    }
}

wxSizer* AlarmsDlg::InitView(wxWindow* parent, bool bFit, bool bSetSizer)
{
    wxBoxSizer* item0 = new wxBoxSizer(wxVERTICAL);

    wxBoxSizer* item1 = new wxBoxSizer(wxVERTICAL);

    wxStaticBox* item3 = new wxStaticBox(parent, -1, wxT("List of set alarms"));
    wxStaticBoxSizer* item2 = new wxStaticBoxSizer(item3, wxVERTICAL);

    wxFlexGridSizer* item4 = new wxFlexGridSizer(1, 0, 0);
    item4->AddGrowableCol(0);
    item4->AddGrowableRow(0);

    wxString* strs5 = (wxString*) NULL;
    m_lstAlarms = new wxListBox(parent, ID_LISTBOX_ALARMS, 
        wxDefaultPosition, wxSize(320,150), 0, strs5, wxLB_SINGLE);

    m_lstAlarms->SetName(wxT("m_lstAlarms"));
    item4->Add(m_lstAlarms, 0, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, 5);

    item2->Add(item4, 0, wxGROW|wxALIGN_CENTER_VERTICAL, 5);

    item1->Add(item2, 0, 
        wxGROW|wxALIGN_CENTER_VERTICAL|wxLEFT|wxRIGHT|wxTOP, 5);

    item0->Add(item1, 0, 
        wxGROW|wxALIGN_CENTER_VERTICAL|wxLEFT|wxRIGHT|wxTOP, 5);

    wxBoxSizer* item6 = new wxBoxSizer(wxVERTICAL);

    wxStaticBox* item8 = new wxStaticBox(parent, -1, wxT(""));
    wxStaticBoxSizer* item7 = new wxStaticBoxSizer(item8, wxVERTICAL);

    wxBoxSizer* item9 = new wxBoxSizer(wxHORIZONTAL);

    wxButton* item10 = new wxButton(parent, ID_BUTTON_CLEAR_ALARM, 
        wxT("Clear alarm"), wxDefaultPosition, wxDefaultSize, 0);

    item10->SetName(wxT("m_btnClearAlarm"));
    item9->Add(item10, 0, wxALIGN_CENTER|wxALL, 5);

    wxButton* item11 = new wxButton(parent, wxID_CANCEL, 
        wxT("Close"), wxDefaultPosition, wxDefaultSize, 0);

    item11->SetDefault();
    item9->Add(item11, 0, wxALIGN_CENTER|wxALL, 5);

    item7->Add(item9, 0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL, 5);

    item6->Add(item7, 0, 
        wxGROW|wxALIGN_CENTER_VERTICAL|wxLEFT|wxRIGHT|wxBOTTOM, 5);

    item0->Add(item6, 0, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, 5);

    if (bSetSizer)
    {
        parent->SetSizer(item0);
        if (bFit)
            item0->SetSizeHints(parent);
    }

    return item0;
}



