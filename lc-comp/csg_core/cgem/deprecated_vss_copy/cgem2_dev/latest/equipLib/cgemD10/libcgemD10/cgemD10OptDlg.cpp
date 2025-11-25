//-----------------------------------------------------------------------------
//
//  Workfile:       cgemD10OptDlg.cpp
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        21/7/2006 (dd/mm/yyyy)
//
//  Author:         Armen Margaryan
//
//  Description:    cgemD10 options dialog.
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           21/7/2006
//  Author:         Armen Margaryan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------
#include "wxprec.h"
#include "cgemD10OptDlg.h"
#include "cgemD10Frm.h"
#include "cgemD10Cfg.h"

namespace 
{
    const char g_szFROM[] = "cgemD10Opt";
}   

static bool isValidInt(const wxString& sVal, int iMin, int iMax, int& iVal)
{
    int iValTemp = 0;
    if(!str2int(sVal.c_str(), iValTemp))
    {
        return false;        
    }    

    if(iValTemp < iMin || iValTemp > iMax)
    {
        return false;
    }

    iVal = iValTemp;

    return true;
}

static void warnInvalidInt(int iMin, int iMax)
{
    wxString sMsg;
    sMsg.Printf("Please enter an integer between %d and %d.", iMin, iMax);
    wxMessageBox(sMsg, g_szFROM, wxICON_EXCLAMATION);
}


IMPLEMENT_CLASS(cgemD10OptDlg, wxDialog)
BEGIN_EVENT_TABLE(cgemD10OptDlg, wxDialog)
    EVT_BUTTON(wxID_OK, cgemD10OptDlg::onOK)
END_EVENT_TABLE()

cgemD10OptDlg::cgemD10OptDlg(cgemD10Frm* parent, cgemD10Cfg* pCFG)
    : wxDialog(parent, wxID_ANY, wxString(_T("cgemD10 options")),
           wxDefaultPosition, wxDefaultSize, wxDEFAULT_DIALOG_STYLE)
    , m_pParent(parent)
    , m_pCFG(pCFG)
{
    InitView(this);
    initLogOptions();

    setFieldsLen();

    getData(pCFG);
}

cgemD10OptDlg::~cgemD10OptDlg()
{
}

void cgemD10OptDlg::initLogOptions()
{
    wxString sVal;

    sVal.Printf("%u", m_pCFG->m_iLOG_LINES);
    m_txtLogLines->SetValue(sVal);   

    sVal.Printf("%u", m_pCFG->m_iREFRESH_INTERVAL);
    m_txtLogRefreshInterval->SetValue(sVal);   
}


void cgemD10OptDlg::setFieldsLen()
{
    m_txtLogLines->SetMaxLength(10);
    m_txtLogRefreshInterval->SetMaxLength(10);
}

void cgemD10OptDlg::getData(cgemD10Cfg* pCFG)
{
    m_OriginalData.m_iLOG_LINES = m_pCFG->m_iLOG_LINES;
    m_OriginalData.m_iREFRESH_INTERVAL = m_pCFG->m_iREFRESH_INTERVAL;
}

void cgemD10OptDlg::setData(cgemD10Cfg* pCFG)
{
    m_pCFG->m_iLOG_LINES = m_OriginalData.m_iLOG_LINES;
    m_pCFG->m_iREFRESH_INTERVAL = m_OriginalData.m_iREFRESH_INTERVAL;
}

void cgemD10OptDlg::onOK(wxCommandEvent& event)
{
    wxString sVal;

    //Validation of m_txtLogLines
    sVal = m_txtLogLines->GetValue();
    if(!isValidInt(sVal, g_iMIN_LOG_LINES, g_iMAX_LOG_LINES, 
        m_OriginalData.m_iLOG_LINES))
    {
        m_txtLogLines->SetFocus();
        warnInvalidInt(g_iMIN_LOG_LINES, g_iMAX_LOG_LINES);
        return;
    }
    
    //Validation of m_txtLogRefreshInterval
    sVal = m_txtLogRefreshInterval->GetValue();
    if(!isValidInt(sVal, g_iMIN_REFRESH_INTERVAL, g_iMAX_REFRESH_INTERVAL, 
        m_OriginalData.m_iREFRESH_INTERVAL))
    {
        m_txtLogRefreshInterval->SetFocus();
        warnInvalidInt(g_iMIN_REFRESH_INTERVAL, g_iMAX_REFRESH_INTERVAL);
        return;
    }

    setData(m_pCFG);
    if(m_pCFG->write())
    {
        wxDialog::OnOK(event);
    }
}

wxSizer* cgemD10OptDlg::InitView(wxWindow* parent, bool bFit, bool bSetSizer)
{
    wxBoxSizer *item0 = new wxBoxSizer(wxVERTICAL);

    wxFlexGridSizer *item1 = new wxFlexGridSizer(1, 0, 0);
    item1->AddGrowableCol(0);

    wxStaticBox *item3 = new wxStaticBox(parent, -1, wxT("Log options"));
    wxStaticBoxSizer *item2 = new wxStaticBoxSizer(item3, wxVERTICAL);

    wxFlexGridSizer *item4 = new wxFlexGridSizer(4, 0, 0);
    item4->AddGrowableCol(0);
    item4->AddGrowableCol(1);
    item4->AddGrowableCol(2);
    item4->AddGrowableCol(3);

    wxStaticText *item5 = new wxStaticText(parent, ID_TEXT, 
        wxT("Max log lines:"), wxDefaultPosition, wxDefaultSize, 0);

    item4->Add(item5, 0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxALL, 5);

    m_txtLogLines = new wxTextCtrl(parent, ID_TEXT_LOG_LINES, 
        wxT(""), wxDefaultPosition, wxSize(80,-1), 0);

    m_txtLogLines->SetName(wxT("m_txtLogLines"));
    item4->Add(m_txtLogLines, 0, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, 5);

    wxStaticText *item7 = new wxStaticText(parent, ID_TEXT, 
        wxT("Log refresh interval (msec):"), wxDefaultPosition, wxDefaultSize, 0);

    item4->Add(item7, 0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxALL, 5);

    m_txtLogRefreshInterval = new wxTextCtrl(parent, ID_TEXT_REFRESH_INTERVAL, 
        wxT(""), wxDefaultPosition, wxSize(80,-1), 0);

    m_txtLogRefreshInterval->SetName(wxT("m_txtLogRefreshInterval"));
    item4->Add(m_txtLogRefreshInterval, 0, 
        wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, 5);

    item2->Add(item4, 0, wxGROW|wxALIGN_CENTER_VERTICAL, 5);

    item1->Add(item2, 0, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, 5);

    wxBoxSizer *item9 = new wxBoxSizer(wxHORIZONTAL);

    wxButton *item10 = new wxButton(parent, wxID_OK, wxT("OK"), 
        wxDefaultPosition, wxDefaultSize, 0);

    item10->SetDefault();
    item9->Add(item10, 0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxRIGHT, 5);

    wxButton *item11 = new wxButton(parent, wxID_CANCEL, 
        wxT("Cancel"), wxDefaultPosition, wxDefaultSize, 0);

    item9->Add(item11, 0, wxALIGN_CENTER|wxLEFT, 5);

    item1->Add(item9, 0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxALL, 5);

    item0->Add(item1, 0, wxALIGN_CENTER|wxALL, 5);

    if (bSetSizer)
    {
        parent->SetSizer(item0);
        if (bFit)
            item0->SetSizeHints(parent);
    }

    return item0;
}
