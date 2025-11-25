//-----------------------------------------------------------------------------
//
//  Workfile:       DateTimeDlg.cpp
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        6/4/2006 (dd/mm/yyyy)
//
//  Author:         Armen Margaryan
//
//  Description:    Date/time dialog.
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           6/4/2006
//  Author:         Armen Margaryan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------

#include "wxprec.h"
#include "DateTimeDlg.h"
#include "cgemGUIid.h"
#include "cgemGUIFrm.h"

#include "CfgEquip.h"

#include <wx/datetime.h>

using namespace cgem;
using namespace amcl::mt;

namespace
{
const char g_szDATETIME_REQ[]   = "Date/Time request status";
};

IMPLEMENT_CLASS(DateTimeDlg, wxDialog)
BEGIN_EVENT_TABLE(DateTimeDlg, wxDialog)
    
    EVT_CLOSE(DateTimeDlg::onCloseWindow)
    EVT_BUTTON(wxID_CANCEL, DateTimeDlg::onCancel)
    EVT_BUTTON(ID_BUTTON_GET_DATETIME, DateTimeDlg::onButtonGetDateTime)
    EVT_TIMER(TIMER_DT, DateTimeDlg::onTimer)

END_EVENT_TABLE()

DateTimeDlg::DateTimeDlg(cgemGUIFrm* parent)
    : wxDialog(parent, wxID_ANY, wxString(_T("Get Date/Time from Host")),
              wxDefaultPosition, wxDefaultSize, 
              wxDEFAULT_DIALOG_STYLE)
    , m_pTimer(NULL)
    , m_pParent(parent)
    , m_pDrv(parent->getGEM())
    , m_thRequestTime(NULL)
{
    InitView(this);
    m_txtEquipDate->SetFocus();

    getDateTime();
        
    m_pTimer = new wxTimer(this, TIMER_DT);
    m_pTimer->Start(1000);
}

DateTimeDlg::~DateTimeDlg()
{
    if(m_pTimer)
    {
        m_pTimer->Stop();
        delete m_pTimer;
    }
}

void DateTimeDlg::onCloseWindow(wxCloseEvent& event)
{
    if(m_thRequestTime && !m_thRequestTime->isFinished())
    {
        wxMessageBox(MSG_TRASACTION_ACTIVE, g_szAPPNAME, 
            wxICON_EXCLAMATION, this);
    }
    else
    {
        delete m_thRequestTime;
        m_thRequestTime = NULL;

        this->Destroy();
    }
}

void DateTimeDlg::onCancel(wxCommandEvent& event)
{
    Close(TRUE);
}

void DateTimeDlg::onTimer(wxTimerEvent& event)
{
    getDateTime();    
}

void DateTimeDlg::onButtonGetDateTime(wxCommandEvent& event)
{
    if(m_thRequestTime && !m_thRequestTime->isFinished())
    {
        wxMessageBox(MSG_TRASACTION_ACTIVE, g_szAPPNAME, 
            wxICON_EXCLAMATION, this);
    }
    else
    {
        delete m_thRequestTime;
        m_thRequestTime = NULL;

        try
        {
            m_thRequestTime = new Thread(requestTimeFromHost, this);
        }
        catch(SyncErr& sErr)
        {
            m_pParent->logErrr(sErr.what());
        }   
    }    
}

void DateTimeDlg::getDateTime()
{
    wxDateTime t = wxDateTime::Now();

    wxString sEquipDate = t.Format("%m.%d.%Y");
    wxString sEquipTime = t.Format("%H:%M:%S");
    
    m_txtEquipDate->SetValue(sEquipDate);
    m_txtEquipTime->SetValue(sEquipTime);

    char szGEMDateTime[MAX_TIMESTAMP_STR + 1];
    try
    {
        SECS_COUNT nCount = m_pDrv->getCfg()->getVarValue("GemDateTime", 
            szGEMDateTime);
        szGEMDateTime[nCount] = '\0';

        m_txtGemDateTime->SetValue(szGEMDateTime);
    }
    catch(CGEMErr& gErr)
    {
        m_pParent->logErrr(gErr.what());
    }
}

void* DateTimeDlg::requestTimeFromHost(void* pvParam)
{	
    DateTimeDlg* pDlg = static_cast<DateTimeDlg*>(pvParam);
    assert(pDlg);

    try 
    {
        std::string sHostDateTime;
        eSMStat ret = pDlg->m_pDrv->requestTimeFromHost(sHostDateTime);

        wxString sMsg;
        sMsg.Printf("%s: %s.", g_szDATETIME_REQ, 
            CGStatesDesc::getSMStatDesc(ret));

        if (ret == SM_OK)
        {
            logInfo(pDlg->m_pParent, sMsg);
        }
        else if(ret == SM_SPOOLED)
        {
            logInfo(pDlg->m_pParent, sMsg, true);
        }
        else
        {
            logErrr(pDlg->m_pParent, sMsg);
        }
    }
    catch(CGEMErr& gErr)
    {
        logErrr(pDlg->m_pParent, gErr.what());
    }

    return 0;
}

wxSizer* DateTimeDlg::InitView(wxWindow* parent, bool bFit, bool bSetSizer)
{
    wxBoxSizer* item0 = new wxBoxSizer(wxVERTICAL);

    wxBoxSizer* item1 = new wxBoxSizer(wxVERTICAL);

    wxStaticBox* item3 = new wxStaticBox(parent, -1, 
        wxT("Current HARDWARE date/time on equipment"));

    wxStaticBoxSizer* item2 = new wxStaticBoxSizer(item3, wxVERTICAL);

    wxFlexGridSizer* item4 = new wxFlexGridSizer(2, 0, 0);

    wxStaticText* item5 = new wxStaticText(parent, ID_TEXT, 
        wxT("Date:"), wxDefaultPosition, wxDefaultSize, 0);

    item4->Add(item5, 0, wxALIGN_CENTER_VERTICAL|wxALL, 5);

    m_txtEquipDate = new wxTextCtrl(parent, ID_TEXT_EQUIPDATE, wxT(""), 
        wxDefaultPosition, wxSize(180,-1), wxTE_READONLY);

    m_txtEquipDate->SetName(wxT("m_txtEquipDate;"));
    m_txtEquipDate->SetBackgroundColour(parent->GetBackgroundColour());
    item4->Add(m_txtEquipDate, 0, wxALIGN_CENTER|wxALL, 5);

    wxStaticText* item7 = new wxStaticText(parent, ID_TEXT, wxT("Time:"), 
        wxDefaultPosition, wxDefaultSize, 0);

    item4->Add(item7, 0, wxALIGN_CENTER|wxALL, 5);

    m_txtEquipTime = new wxTextCtrl(parent, ID_TEXT_EQUIPTIME, 
        wxT(""), wxDefaultPosition, wxSize(180,-1), wxTE_READONLY);

    m_txtEquipTime->SetName(wxT("m_txtEquipTime;"));
    m_txtEquipTime->SetBackgroundColour(parent->GetBackgroundColour());

    item4->Add(m_txtEquipTime, 0, wxALIGN_CENTER|wxALL, 5);

    item2->Add(item4, 0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL, 5);

    item1->Add(item2, 0, 
        wxGROW|wxALIGN_CENTER_VERTICAL|wxLEFT|wxRIGHT|wxTOP, 5);

    item0->Add(item1, 0, 
        wxGROW|wxALIGN_CENTER_VERTICAL|wxLEFT|wxRIGHT|wxTOP, 5);

    wxBoxSizer* item9 = new wxBoxSizer(wxVERTICAL);

    wxStaticBox* item11 = new wxStaticBox(parent, -1, 
        wxT("Current GEM date/time on equipment"));

    wxStaticBoxSizer* item10 = new wxStaticBoxSizer(item11, wxVERTICAL);

    wxFlexGridSizer* item12 = new wxFlexGridSizer(2, 0, 0);

    wxStaticText* item13 = new wxStaticText(parent, ID_TEXT, 
        wxT("Date/Time:"), wxDefaultPosition, wxDefaultSize, 0);

    item12->Add(item13, 0, wxALIGN_CENTER|wxALL, 5);

    m_txtGemDateTime = new wxTextCtrl(parent, ID_TEXT_GEMDATETIME, 
        wxT(""), wxDefaultPosition, wxSize(180,-1), wxTE_READONLY);

    m_txtGemDateTime->SetName(wxT("m_txtGemDateTime;"));
    m_txtGemDateTime->SetBackgroundColour(parent->GetBackgroundColour());

    item12->Add(m_txtGemDateTime, 0, wxALIGN_CENTER|wxALL, 5);

    item10->Add(item12, 0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL, 5);

    item9->Add(item10, 0, wxALIGN_CENTER|wxALL, 5);

    item0->Add(item9, 0, 
        wxGROW|wxALIGN_CENTER_VERTICAL|wxLEFT|wxRIGHT|wxTOP, 5);

    wxBoxSizer* item15 = new wxBoxSizer(wxHORIZONTAL);

    m_btnGetDateTime = new wxButton(parent, ID_BUTTON_GET_DATETIME, 
        wxT("Get date/time"), wxDefaultPosition, wxDefaultSize, 0);

    m_btnGetDateTime->SetName(wxT("m_btnGetDateTime"));
    item15->Add(m_btnGetDateTime, 0, wxALIGN_CENTER|wxALL, 5);

    m_btnClose = new wxButton(parent, wxID_CANCEL, 
        wxT("Close"), wxDefaultPosition, wxDefaultSize, 0);

    m_btnClose->SetDefault();
    m_btnClose->SetName(wxT("m_btnClose"));
    item15->Add(m_btnClose, 0, wxALIGN_CENTER|wxALL, 5);

    item0->Add(item15, 0, 
        wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxRIGHT|wxBOTTOM, 5);

    if (bSetSizer)
    {
        parent->SetSizer(item0);
        if (bFit)
        {
            item0->SetSizeHints(parent);
        }
    }

    return item0;
}
