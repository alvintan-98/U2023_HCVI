//-----------------------------------------------------------------------------
//
//  Workfile:       cgemSIMOptDlg.cpp
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        21/7/2006 (dd/mm/yyyy)
//
//  Author:         Armen Margaryan
//
//  Description:    cgemSIM options dialog.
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
#include "cgemSIMOptDlg.h"
#include "cgemSIMFrm.h"
#include "cgemSIMCfg.h"

namespace 
{
    const char g_szFROM[] = "cgemSIMOpt";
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


IMPLEMENT_CLASS(cgemSIMOptDlg, wxDialog)
BEGIN_EVENT_TABLE(cgemSIMOptDlg, wxDialog)
    EVT_BUTTON(wxID_OK, cgemSIMOptDlg::onOK)
END_EVENT_TABLE()

cgemSIMOptDlg::cgemSIMOptDlg(cgemSIMFrm* parent, cgemSIMCfg* pCFG)
    : wxDialog(parent, wxID_ANY, wxString(_T("cgemSIM options")),
           wxDefaultPosition, wxDefaultSize, wxDEFAULT_DIALOG_STYLE)
    , m_pParent(parent)
    , m_pCFG(pCFG)
{
    InitView(this);

    initOpDurations();
    initOpCompletions();
    initTestOptions();

    setFieldsLen();

    getData(pCFG);
}

cgemSIMOptDlg::~cgemSIMOptDlg()
{
}

void cgemSIMOptDlg::initOpDurations()
{
    wxString sVal;

    sVal.Printf("%u", m_pCFG->m_iSTART_EXEC_TIMEOUT);
    m_txtStartExecDur->SetValue(sVal);   
    
    sVal.Printf("%u", m_pCFG->m_iSTOP_EXEC_TIMEOUT);
    m_txtStopExecDur->SetValue(sVal);   

    sVal.Printf("%u", m_pCFG->m_iPP_SELECT_TIMEOUT);
    m_txtPPSelectDur->SetValue(sVal);   
    
    sVal.Printf("%u", m_pCFG->m_iSTART_TIMEOUT);
    m_txtStartDur->SetValue(sVal);   
    
    sVal.Printf("%u", m_pCFG->m_iABORT_TIMEOUT);
    m_txtAbortDur->SetValue(sVal);   

    sVal.Printf("%u", m_pCFG->m_iSTOP_TIMEOUT);
    m_txtStopDur->SetValue(sVal);   

    sVal.Printf("%u", m_pCFG->m_iPAUSE_TIMEOUT);
    m_txtPauseDur->SetValue(sVal);   
    
    sVal.Printf("%u", m_pCFG->m_iRESUME_TIMEOUT);
    m_txtResumeDur->SetValue(sVal);   
}

void cgemSIMOptDlg::initOpCompletions()
{
    m_chkStartExec->SetValue(m_pCFG->m_bSTART_EXEC_SUCCESS);
    m_chkStopExec->SetValue(m_pCFG->m_bSTOP_EXEC_SUCCESS);
    m_chkPPSelect->SetValue(m_pCFG->m_bPP_SELECT_SUCCESS);
    m_chkStart->SetValue(m_pCFG->m_bSTART_SUCCESS);
    m_chkAbort->SetValue(m_pCFG->m_bABORT_SUCCESS);
    m_chkStop->SetValue(m_pCFG->m_bSTOP_SUCCESS);
    m_chkPause->SetValue(m_pCFG->m_bPAUSE_SUCCESS);
    m_chkResume->SetValue(m_pCFG->m_bRESUME_SUCCESS);
}

void cgemSIMOptDlg::initTestOptions()
{
    m_rboxMode->SetSelection(m_pCFG->m_iTEST_MODE);
    m_rboxResults->SetSelection(m_pCFG->m_iTEST_RESULT);

    wxString sVal;
    
    sVal.Printf("%u", m_pCFG->m_iSITES_NUMBER);
    m_txtSitesNum->SetValue(sVal);   
    
    sVal.Printf("%u", m_pCFG->m_iDUTS_PER_WAFER);
    m_txtDUTsPerWafer->SetValue(sVal);   
    
    sVal.Printf("%u", m_pCFG->m_iWAFERS_PER_LOT);
    m_txtWaferPerLot->SetValue(sVal);   

    sVal.Printf("%u", m_pCFG->m_iDUT_TEST_TIME);
    m_txtDUTTestTime->SetValue(sVal);   
}

void cgemSIMOptDlg::setFieldsLen()
{
    m_txtStartExecDur->SetMaxLength(10);
    m_txtStopExecDur->SetMaxLength(10);
    m_txtPPSelectDur->SetMaxLength(10);
    m_txtStartDur->SetMaxLength(10);
    m_txtAbortDur->SetMaxLength(10);
    m_txtStopDur->SetMaxLength(10);
    m_txtPauseDur->SetMaxLength(10);
    m_txtResumeDur->SetMaxLength(10);

    m_txtSitesNum->SetMaxLength(10);
    m_txtDUTsPerWafer->SetMaxLength(10);
    m_txtWaferPerLot->SetMaxLength(10);
    m_txtDUTTestTime->SetMaxLength(10);
}

void cgemSIMOptDlg::getData(cgemSIMCfg* pCFG)
{
    m_OriginalData.m_iSTART_EXEC_TIMEOUT = m_pCFG->m_iSTART_EXEC_TIMEOUT;
    m_OriginalData.m_iSTOP_EXEC_TIMEOUT = m_pCFG->m_iSTOP_EXEC_TIMEOUT;
    m_OriginalData.m_iPP_SELECT_TIMEOUT = m_pCFG->m_iPP_SELECT_TIMEOUT;
    m_OriginalData.m_iSTART_TIMEOUT = m_pCFG->m_iSTART_TIMEOUT;
    m_OriginalData.m_iABORT_TIMEOUT = m_pCFG->m_iABORT_TIMEOUT;
    m_OriginalData.m_iSTOP_TIMEOUT = m_pCFG->m_iSTOP_TIMEOUT;
    m_OriginalData.m_iPAUSE_TIMEOUT = m_pCFG->m_iPAUSE_TIMEOUT;
    m_OriginalData.m_iRESUME_TIMEOUT = m_pCFG->m_iRESUME_TIMEOUT;

    m_OriginalData.m_bSTART_EXEC_SUCCESS = m_pCFG->m_bSTART_EXEC_SUCCESS;
    m_OriginalData.m_bSTOP_EXEC_SUCCESS = m_pCFG->m_bSTOP_EXEC_SUCCESS;
    m_OriginalData.m_bPP_SELECT_SUCCESS = m_pCFG->m_bPP_SELECT_SUCCESS;
    m_OriginalData.m_bSTART_SUCCESS = m_pCFG->m_bSTART_SUCCESS;
    m_OriginalData.m_bABORT_SUCCESS = m_pCFG->m_bABORT_SUCCESS;
    m_OriginalData.m_bSTOP_SUCCESS = m_pCFG->m_bSTOP_SUCCESS;
    m_OriginalData.m_bPAUSE_SUCCESS = m_pCFG->m_bPAUSE_SUCCESS;
    m_OriginalData.m_bRESUME_SUCCESS = m_pCFG->m_bRESUME_SUCCESS;

    m_OriginalData.m_iTEST_MODE = m_pCFG->m_iTEST_MODE;
    m_OriginalData.m_iTEST_RESULT = m_pCFG->m_iTEST_RESULT;
    m_OriginalData.m_iSITES_NUMBER = m_pCFG->m_iSITES_NUMBER;
    m_OriginalData.m_iDUTS_PER_WAFER = m_pCFG->m_iDUTS_PER_WAFER;
    m_OriginalData.m_iWAFERS_PER_LOT = m_pCFG->m_iWAFERS_PER_LOT;
    m_OriginalData.m_iDUT_TEST_TIME = m_pCFG->m_iDUT_TEST_TIME;
}

void cgemSIMOptDlg::setData(cgemSIMCfg* pCFG)
{
    m_pCFG->m_iSTART_EXEC_TIMEOUT = m_OriginalData.m_iSTART_EXEC_TIMEOUT;
    m_pCFG->m_iSTOP_EXEC_TIMEOUT = m_OriginalData.m_iSTOP_EXEC_TIMEOUT;
    m_pCFG->m_iPP_SELECT_TIMEOUT = m_OriginalData.m_iPP_SELECT_TIMEOUT;
    m_pCFG->m_iSTART_TIMEOUT = m_OriginalData.m_iSTART_TIMEOUT;
    m_pCFG->m_iABORT_TIMEOUT = m_OriginalData.m_iABORT_TIMEOUT;
    m_pCFG->m_iSTOP_TIMEOUT = m_OriginalData.m_iSTOP_TIMEOUT;
    m_pCFG->m_iPAUSE_TIMEOUT = m_OriginalData.m_iPAUSE_TIMEOUT;
    m_pCFG->m_iRESUME_TIMEOUT = m_OriginalData.m_iRESUME_TIMEOUT;

    m_pCFG->m_bSTART_EXEC_SUCCESS = m_OriginalData.m_bSTART_EXEC_SUCCESS;
    m_pCFG->m_bSTOP_EXEC_SUCCESS = m_OriginalData.m_bSTOP_EXEC_SUCCESS;
    m_pCFG->m_bPP_SELECT_SUCCESS = m_OriginalData.m_bPP_SELECT_SUCCESS;
    m_pCFG->m_bSTART_SUCCESS = m_OriginalData.m_bSTART_SUCCESS;
    m_pCFG->m_bABORT_SUCCESS = m_OriginalData.m_bABORT_SUCCESS;
    m_pCFG->m_bSTOP_SUCCESS = m_OriginalData.m_bSTOP_SUCCESS;
    m_pCFG->m_bPAUSE_SUCCESS = m_OriginalData.m_bPAUSE_SUCCESS;
    m_pCFG->m_bRESUME_SUCCESS = m_OriginalData.m_bRESUME_SUCCESS;

    m_pCFG->m_iTEST_MODE = m_OriginalData.m_iTEST_MODE;
    m_pCFG->m_iTEST_RESULT = m_OriginalData.m_iTEST_RESULT;
    m_pCFG->m_iSITES_NUMBER = m_OriginalData.m_iSITES_NUMBER;
    m_pCFG->m_iDUTS_PER_WAFER = m_OriginalData.m_iDUTS_PER_WAFER;
    m_pCFG->m_iWAFERS_PER_LOT = m_OriginalData.m_iWAFERS_PER_LOT;
    m_pCFG->m_iDUT_TEST_TIME = m_OriginalData.m_iDUT_TEST_TIME;
}

void cgemSIMOptDlg::onOK(wxCommandEvent& event)
{
    wxString sVal;

    //Validation of m_txtStartExecDur
    sVal = m_txtStartExecDur->GetValue();
    if(!isValidInt(sVal, g_iMIN_TIMEOUT, g_iMAX_TIMEOUT, 
        m_OriginalData.m_iSTART_EXEC_TIMEOUT))
    {
        m_txtStartExecDur->SetFocus();
        warnInvalidInt(g_iMIN_TIMEOUT, g_iMAX_TIMEOUT);
        return;
    }

    //Validation of m_txtStopExecDur
    sVal = m_txtStopExecDur->GetValue();
    if(!isValidInt(sVal, g_iMIN_TIMEOUT, g_iMAX_TIMEOUT, 
        m_OriginalData.m_iSTOP_EXEC_TIMEOUT))
    {
        m_txtStopExecDur->SetFocus();
        warnInvalidInt(g_iMIN_TIMEOUT, g_iMAX_TIMEOUT);
        return;
    }

    //Validation of m_txtPPSelectDur
    sVal = m_txtPPSelectDur->GetValue();
    if(!isValidInt(sVal, g_iMIN_TIMEOUT, g_iMAX_TIMEOUT, 
        m_OriginalData.m_iPP_SELECT_TIMEOUT))
    {
        m_txtPPSelectDur->SetFocus();
        warnInvalidInt(g_iMIN_TIMEOUT, g_iMAX_TIMEOUT);
        return;
    }

    //Validation of m_txtStartDur
    sVal = m_txtStartDur->GetValue();
    if(!isValidInt(sVal, g_iMIN_TIMEOUT, g_iMAX_TIMEOUT, 
        m_OriginalData.m_iSTART_TIMEOUT))
    {
        m_txtStartDur->SetFocus();
        warnInvalidInt(g_iMIN_TIMEOUT, g_iMAX_TIMEOUT);
        return;
    }

    //Validation of m_txtAbortDur
    sVal = m_txtAbortDur->GetValue();
    if(!isValidInt(sVal, g_iMIN_TIMEOUT, g_iMAX_TIMEOUT, 
        m_OriginalData.m_iABORT_TIMEOUT))
    {
        m_txtAbortDur->SetFocus();
        warnInvalidInt(g_iMIN_TIMEOUT, g_iMAX_TIMEOUT);
        return;
    }

    //Validation of m_txtStopDur
    sVal = m_txtStopDur->GetValue();
    if(!isValidInt(sVal, g_iMIN_TIMEOUT, g_iMAX_TIMEOUT, 
        m_OriginalData.m_iSTOP_TIMEOUT))
    {
        m_txtStopDur->SetFocus();
        warnInvalidInt(g_iMIN_TIMEOUT, g_iMAX_TIMEOUT);
        return;
    }

    //Validation of m_txtPauseDur
    sVal = m_txtPauseDur->GetValue();
    if(!isValidInt(sVal, g_iMIN_TIMEOUT, g_iMAX_TIMEOUT, 
        m_OriginalData.m_iPAUSE_TIMEOUT))
    {
        m_txtPauseDur->SetFocus();
        warnInvalidInt(g_iMIN_TIMEOUT, g_iMAX_TIMEOUT);
        return;
    }

    //Validation of m_txtResumeDur
    sVal = m_txtResumeDur->GetValue();
    if(!isValidInt(sVal, g_iMIN_TIMEOUT, g_iMAX_TIMEOUT, 
        m_OriginalData.m_iRESUME_TIMEOUT))
    {
        m_txtResumeDur->SetFocus();
        warnInvalidInt(g_iMIN_TIMEOUT, g_iMAX_TIMEOUT);
        return;
    }

    //Validation of m_txtSitesNum
    sVal = m_txtSitesNum->GetValue();
    if(!isValidInt(sVal, g_iMIN_SITES, g_iMAX_SITES, 
        m_OriginalData.m_iSITES_NUMBER))
    {
        m_txtSitesNum->SetFocus();
        warnInvalidInt(g_iMIN_SITES, g_iMAX_SITES);
        return;
    }

    //Validation of m_txtDUTsPerWafer
    sVal = m_txtDUTsPerWafer->GetValue();
    if(!isValidInt(sVal, g_iMIN_DUTS_PER_WAFER, g_iMAX_DUTS_PER_WAFER, 
        m_OriginalData.m_iDUTS_PER_WAFER))
    {
        m_txtDUTsPerWafer->SetFocus();
        warnInvalidInt(g_iMIN_DUTS_PER_WAFER, g_iMAX_DUTS_PER_WAFER);
        return;
    }

    if(m_OriginalData.m_iDUTS_PER_WAFER >= m_OriginalData.m_iSITES_NUMBER)
    {
        if(m_OriginalData.m_iDUTS_PER_WAFER % m_OriginalData.m_iSITES_NUMBER !=0)
        {
            wxString sMsg;
            sMsg.Printf("In this version 'DUTs/Wafer[%d]' should be divisible by"
                " 'Sites Number[%d]'", m_OriginalData.m_iDUTS_PER_WAFER, 
                m_OriginalData.m_iSITES_NUMBER);
            wxMessageBox(sMsg, g_szFROM, wxICON_EXCLAMATION);        
            return;
        }
    }
    else
    {
        wxString sMsg;
        sMsg.Printf("In this version 'DUTs/Wafer[%d]' should be >="
            " 'Sites Number[%d]'", m_OriginalData.m_iDUTS_PER_WAFER, 
            m_OriginalData.m_iSITES_NUMBER);
        wxMessageBox(sMsg, g_szFROM, wxICON_EXCLAMATION);        
        return;
    }

    //Validation of m_txtWaferPerLot
    sVal = m_txtWaferPerLot->GetValue();
    if(!isValidInt(sVal, g_iMIN_WAFERS_PER_LOT, g_iMAX_WAFERS_PER_LOT, 
        m_OriginalData.m_iWAFERS_PER_LOT))
    {
        m_txtWaferPerLot->SetFocus();
        warnInvalidInt(g_iMIN_WAFERS_PER_LOT, g_iMAX_WAFERS_PER_LOT);
        return;
    }

    //Validation of m_txtDUTTestTime
    sVal = m_txtDUTTestTime->GetValue();
    if(!isValidInt(sVal, g_iMIN_DUT_TEST_TIME, g_iMAX_DUT_TEST_TIME, 
        m_OriginalData.m_iDUT_TEST_TIME))
    {
        m_txtDUTTestTime->SetFocus();
        warnInvalidInt(g_iMIN_DUT_TEST_TIME, g_iMAX_DUT_TEST_TIME);
        return;
    }

    //retrieval of m_chkStartExec
    m_OriginalData.m_bSTART_EXEC_SUCCESS = m_chkStartExec->GetValue();

    //retrieval of m_chkStopExec
    m_OriginalData.m_bSTOP_EXEC_SUCCESS = m_chkStopExec->GetValue();

    //retrieval of m_chkPPSelect
    m_OriginalData.m_bPP_SELECT_SUCCESS = m_chkPPSelect->GetValue();

    //retrieval of m_chkStart
    m_OriginalData.m_bSTART_SUCCESS = m_chkStart->GetValue();

    //retrieval of m_chkAbort
    m_OriginalData.m_bABORT_SUCCESS = m_chkAbort->GetValue();

    //retrieval of m_chkStop
    m_OriginalData.m_bSTOP_SUCCESS = m_chkStop->GetValue();

    //retrieval of m_chkPause
    m_OriginalData.m_bPAUSE_SUCCESS = m_chkPause->GetValue();

    //retrieval of m_chkResume
    m_OriginalData.m_bRESUME_SUCCESS = m_chkResume->GetValue();

    //retrieval of m_rboxMode
    m_OriginalData.m_iTEST_MODE = m_rboxMode->GetSelection();

    //retrieval of m_rboxResults
    m_OriginalData.m_iTEST_RESULT = m_rboxResults->GetSelection();

    setData(m_pCFG);
    if(m_pCFG->write())
    {
        #if wxCHECK_VERSION(2,8,0)
            EndDialog(wxID_OK);
        #else
            wxDialog::OnOK(event);
        #endif

    }
}

wxSizer* cgemSIMOptDlg::InitView(wxWindow* parent, bool bFit, bool bSetSizer)
{
    wxBoxSizer* item0 = new wxBoxSizer(wxVERTICAL);

    wxFlexGridSizer* item1 = new wxFlexGridSizer(1, 0, 0);
    item1->AddGrowableCol(0);

    wxStaticBox* item3 = new wxStaticBox(parent, -1, 
        wxT("Operations duration (msec)"));
    wxStaticBoxSizer* item2 = new wxStaticBoxSizer(item3, wxVERTICAL);

    wxFlexGridSizer* item4 = new wxFlexGridSizer(4, 0, 0);
    item4->AddGrowableCol(0);
    item4->AddGrowableCol(1);
    item4->AddGrowableCol(2);
    item4->AddGrowableCol(3);

    wxStaticText* item5 = new wxStaticText(parent, ID_TEXT, 
        wxT("START EXEC:"), wxDefaultPosition, wxDefaultSize, 0);

    item4->Add(item5, 0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxALL, 5);

    m_txtStartExecDur = new wxTextCtrl(parent, ID_TEXT_START_EXEC_DUR, 
        wxT(""), wxDefaultPosition, wxSize(80,-1), 0);

    m_txtStartExecDur->SetName(wxT("m_txtStartExecDur"));
    item4->Add(m_txtStartExecDur, 0, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, 5);

    wxStaticText* item7 = new wxStaticText(parent, ID_TEXT, 
        wxT("STOP EXEC:"), wxDefaultPosition, wxDefaultSize, 0);

    item4->Add(item7, 0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxALL, 5);

    m_txtStopExecDur = new wxTextCtrl(parent, ID_TEXT_STOP_EXEC_DUR, 
        wxT(""), wxDefaultPosition, wxSize(80,-1), 0);

    m_txtStopExecDur->SetName(wxT("m_txtStopExecDur"));
    item4->Add(m_txtStopExecDur, 0, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, 5);

    wxStaticText* item9 = new wxStaticText(parent, ID_TEXT, 
        wxT("PP-SELECT:"), wxDefaultPosition, wxDefaultSize, 0);

    item4->Add(item9, 0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxALL, 5);

    m_txtPPSelectDur = new wxTextCtrl(parent, ID_TEXT_PP_SELECT_DUR, 
        wxT(""), wxDefaultPosition, wxSize(80,-1), 0);

    m_txtPPSelectDur->SetName(wxT("m_txtPPSelectDur"));
    item4->Add(m_txtPPSelectDur, 0, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, 5);

    wxStaticText* item11 = new wxStaticText(parent, ID_TEXT, 
        wxT("START:"), wxDefaultPosition, wxDefaultSize, 0);

    item4->Add(item11, 0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxALL, 5);

    m_txtStartDur = new wxTextCtrl(parent, ID_TEXT_START_DUR, 
        wxT(""), wxDefaultPosition, wxSize(80,-1), 0);

    m_txtStartDur->SetName(wxT("m_txtStartDur"));
    item4->Add(m_txtStartDur, 0, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, 5);

    wxStaticText* item13 = new wxStaticText(parent, ID_TEXT, 
        wxT("ABORT:"), wxDefaultPosition, wxDefaultSize, 0);

    item4->Add(item13, 0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxALL, 5);

    m_txtAbortDur = new wxTextCtrl(parent, ID_TEXT_ABORT_DUR, 
        wxT(""), wxDefaultPosition, wxSize(80,-1), 0);

    m_txtAbortDur->SetName(wxT("m_txtAbortDur"));
    item4->Add(m_txtAbortDur, 0, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, 5);

    wxStaticText* item15 = new wxStaticText(parent, ID_TEXT, 
        wxT("STOP:"), wxDefaultPosition, wxDefaultSize, 0);

    item4->Add(item15, 0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxALL, 5);

    m_txtStopDur = new wxTextCtrl(parent, ID_TEXT_STOP_DUR, 
        wxT(""), wxDefaultPosition, wxSize(80,-1), 0);

    m_txtStopDur->SetName(wxT("m_txtStopDur"));
    item4->Add(m_txtStopDur, 0, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, 5);

    wxStaticText* item17 = new wxStaticText(parent, ID_TEXT, 
        wxT("PAUSE:"), wxDefaultPosition, wxDefaultSize, 0);

    item4->Add(item17, 0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxALL, 5);

    m_txtPauseDur = new wxTextCtrl(parent, ID_TEXT_PAUSE_DUR, 
        wxT(""), wxDefaultPosition, wxSize(80,-1), 0);

    m_txtPauseDur->SetName(wxT("m_txtPauseDur"));
    item4->Add(m_txtPauseDur, 0, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, 5);

    wxStaticText* item19 = new wxStaticText(parent, ID_TEXT, 
        wxT("RESUME:"), wxDefaultPosition, wxDefaultSize, 0);

    item4->Add(item19, 0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxALL, 5);

    m_txtResumeDur = new wxTextCtrl(parent, ID_TEXT_RESUME_DUR, 
        wxT(""), wxDefaultPosition, wxSize(80,-1), 0);

    m_txtResumeDur->SetName(wxT("m_txtResumeDur"));
    item4->Add(m_txtResumeDur, 0, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, 5);

    item2->Add(item4, 0, wxGROW|wxALIGN_CENTER_VERTICAL, 5);

    item1->Add(item2, 0, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, 5);

    wxStaticBox* item22 = new wxStaticBox(parent, -1, 
        wxT("Operations completion successfulness"));

    wxStaticBoxSizer* item21 = new wxStaticBoxSizer(item22, wxVERTICAL);

    wxFlexGridSizer* item23 = new wxFlexGridSizer(4, 0, 0);
    item23->AddGrowableCol(0);
    item23->AddGrowableCol(1);
    item23->AddGrowableCol(2);
    item23->AddGrowableCol(3);

    m_chkStartExec = new wxCheckBox(parent, ID_CHECKBOX_START_EXEC, 
        wxT("START EXEC"), wxDefaultPosition, wxDefaultSize, 0);

    m_chkStartExec->SetName(wxT("m_chkStartExec"));
    item23->Add(m_chkStartExec, 0, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, 5);

    m_chkStopExec = new wxCheckBox(parent, ID_CHECKBOX_STOP_EXEC, 
        wxT("STOP EXEC"), wxDefaultPosition, wxDefaultSize, 0);

    m_chkStopExec->SetName(wxT("m_chkStopExec"));
    item23->Add(m_chkStopExec, 0, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, 5);

    m_chkPPSelect = new wxCheckBox(parent, ID_CHECKBOX_PP_SELECT, 
        wxT("PP-SELECT"), wxDefaultPosition, wxDefaultSize, 0);

    m_chkPPSelect->SetName(wxT("m_chkPPSelect"));
    item23->Add(m_chkPPSelect, 0, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, 5);

    m_chkStart = new wxCheckBox(parent, ID_CHECKBOX_START, 
        wxT("START"), wxDefaultPosition, wxDefaultSize, 0);

    m_chkStart->SetName(wxT("m_chkStart"));
    item23->Add(m_chkStart, 0, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, 5);

    m_chkAbort = new wxCheckBox(parent, ID_CHECKBOX_ABORT, 
        wxT("ABORT"), wxDefaultPosition, wxDefaultSize, 0);

    m_chkAbort->SetName(wxT("m_chkAbort"));
    item23->Add(m_chkAbort, 0, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, 5);

    m_chkStop = new wxCheckBox(parent, ID_CHECKBOX_STOP, 
        wxT("STOP"), wxDefaultPosition, wxDefaultSize, 0);

    m_chkStop->SetName(wxT("m_chkStop"));
    item23->Add(m_chkStop, 0, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, 5);

    m_chkPause = new wxCheckBox(parent, ID_CHECKBOX_PAUSE, 
        wxT("PAUSE"), wxDefaultPosition, wxDefaultSize, 0);

    m_chkPause->SetName(wxT("m_chkPause"));
    item23->Add(m_chkPause, 0, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, 5);

    m_chkResume = new wxCheckBox(parent, ID_CHECKBOX_RESUME, 
        wxT("RESUME"), wxDefaultPosition, wxDefaultSize, 0);

    m_chkResume->SetName(wxT("m_chkResume"));
    item23->Add(m_chkResume, 0, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, 5);

    item21->Add(item23, 0, wxGROW|wxALIGN_CENTER_VERTICAL, 5);

    item1->Add(item21, 0, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, 5);

    wxStaticBox* item33 = new wxStaticBox(parent, -1, wxT("Testing options"));
    wxStaticBoxSizer* item32 = new wxStaticBoxSizer(item33, wxVERTICAL);

    wxFlexGridSizer* item34 = new wxFlexGridSizer(1, 0, 0);
    item34->AddGrowableCol(0);
    item34->AddGrowableCol(1);

    wxFlexGridSizer* item35 = new wxFlexGridSizer(2, 0, 0);
    item35->AddGrowableCol(0);
    item35->AddGrowableCol(1);

    wxString strs36[] = 
    {
        wxT("Single"), 
            wxT("Auto (Handler)"), 
            wxT("Auto (Prober)")
    };
    m_rboxMode = new wxRadioBox(parent, ID_RADIOBOX_MODE, 
        wxT("Mode"), wxDefaultPosition, wxDefaultSize, 3, strs36, 1, 
        wxRA_SPECIFY_COLS);

    m_rboxMode->SetName(wxT("m_rboxMode"));
    item35->Add(m_rboxMode, 0, wxGROW|wxALIGN_CENTER_HORIZONTAL|wxALL, 5);

    wxString strs37[] = 
    {
        wxT("ALL Passes"), 
            wxT("ALL Fails"), 
            wxT("Random")
    };
    m_rboxResults = new wxRadioBox(parent, ID_RADIOBOX_RESULTS, 
        wxT("Results"), wxDefaultPosition, wxDefaultSize, 3, strs37, 1, 
        wxRA_SPECIFY_COLS);

    m_rboxResults->SetName(wxT("m_rboxResults"));
    item35->Add(m_rboxResults, 0, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, 5);

    item34->Add(item35, 0, wxGROW, 5);

    wxFlexGridSizer* item38 = new wxFlexGridSizer(4, 8, 0);
    item38->AddGrowableCol(0);
    item38->AddGrowableCol(1);
    item38->AddGrowableCol(2);
    item38->AddGrowableCol(3);

    wxStaticText* item39 = new wxStaticText(parent, ID_TEXT, 
        wxT("Sites number:"), wxDefaultPosition, wxDefaultSize, 0);

    item38->Add(item39, 0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxALL, 5);

    m_txtSitesNum = new wxTextCtrl(parent, ID_TEXT_SITES_NUM, 
        wxT(""), wxDefaultPosition, wxSize(80,-1), 0);

    m_txtSitesNum->SetName(wxT("m_txtSitesNum"));
    item38->Add(m_txtSitesNum, 0, wxALIGN_CENTER|wxALL, 5);

    wxStaticText* item41 = new wxStaticText(parent, ID_TEXT, 
        wxT("DUTs/Wafer:"), wxDefaultPosition, wxDefaultSize, 0);

    item38->Add(item41, 0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxALL, 5);

    m_txtDUTsPerWafer = new wxTextCtrl(parent, ID_TEXT_DUTS_PER_WAFER, 
        wxT(""), wxDefaultPosition, wxSize(80,-1), 0);

    m_txtDUTsPerWafer->SetName(wxT("m_txtDUTsPerWafer"));
    item38->Add(m_txtDUTsPerWafer, 0, wxALIGN_CENTER|wxALL, 5);

    wxStaticText* item43 = new wxStaticText(parent, ID_TEXT, 
        wxT("Wafers/Lot:"), wxDefaultPosition, wxDefaultSize, 0);

    item38->Add(item43, 0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxALL, 5);

    m_txtWaferPerLot = new wxTextCtrl(parent, ID_TEXT_WAFER_PER_LOT, 
        wxT(""), wxDefaultPosition, wxSize(80,-1), 0);

    m_txtWaferPerLot->SetName(wxT("m_txtWaferPerLot"));
    item38->Add(m_txtWaferPerLot, 0, wxALIGN_CENTER|wxALL, 5);

    wxStaticText* item45 = new wxStaticText(parent, ID_TEXT, 
        wxT("DUT test time(msec):"), wxDefaultPosition, wxDefaultSize, 0);

    item38->Add(item45, 0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxALL, 5);

    m_txtDUTTestTime = new wxTextCtrl(parent, ID_TEXT_DUT_TEST_TIME, 
        wxT(""), wxDefaultPosition, wxSize(80,-1), 0);

    m_txtDUTTestTime->SetName(wxT("m_txtDUTTestTime"));
    item38->Add(m_txtDUTTestTime, 0, wxALIGN_CENTER|wxALL, 5);

    item34->Add(item38, 0, wxGROW, 5);

    item32->Add(item34, 0, wxGROW|wxALIGN_CENTER_VERTICAL, 5);

    item1->Add(item32, 0, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, 5);

    wxBoxSizer* item47 = new wxBoxSizer(wxHORIZONTAL);

    wxButton* item48 = new wxButton(parent, wxID_OK, 
        wxT("OK"), wxDefaultPosition, wxDefaultSize, 0);

    item48->SetDefault();
    item47->Add(item48, 0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxRIGHT, 5);

    wxButton* item49 = new wxButton(parent, wxID_CANCEL, 
        wxT("Cancel"), wxDefaultPosition, wxDefaultSize, 0);

    item47->Add(item49, 0, wxALIGN_CENTER|wxLEFT, 5);

    item1->Add(item47, 0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxALL, 5);

    item0->Add(item1, 0, wxALIGN_CENTER|wxALL, 5);

    if (bSetSizer)
    {
        parent->SetSizer(item0);
        if (bFit)
            item0->SetSizeHints(parent);
    }

    return item0;
}
