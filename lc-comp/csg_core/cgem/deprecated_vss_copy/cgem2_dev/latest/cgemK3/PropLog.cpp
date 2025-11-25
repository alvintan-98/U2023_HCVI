//-----------------------------------------------------------------------------
//
//  Workfile:       PropLog.cpp
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        9/9/2005 (dd/mm/yyyy)
//
//  Author:         Armen Margaryan
//
//  Description:    Log property page.
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           9/9/2005
//  Author:         Armen Margaryan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------

#include "stdafx.h"
#include "cgemK3.h"
#include "PropLog.h"

using namespace cgem;

IMPLEMENT_DYNAMIC(PropLog, CPropertyPage)
PropLog::PropLog()
	: CPropertyPage(PropLog::IDD)
    , m_iEnableFileLog(false)
    , m_iEnableScreenLog(false)
    , m_uiMaxLogSize(0)
    , m_bOverwriteLog(0)
    , m_uiMaxLogLines(0)
{
    cgemK3Dlg* pMainDlg = dynamic_cast<cgemK3Dlg*>(AfxGetApp()->GetMainWnd());
    assert(pMainDlg != NULL);

    m_pDrv = pMainDlg->getGEM();

    memset(&m_OriginalData, 0, sizeof(PageData));
    memset(&m_UserData, 0, sizeof(PageData));
}

PropLog::~PropLog()
{
}

void PropLog::DoDataExchange(CDataExchange* pDX)
{
    CPropertyPage::DoDataExchange(pDX);
    DDX_Radio(pDX, IDC_RADIO_ENABLE_FILE_LOG, m_iEnableFileLog);
    DDX_Radio(pDX, IDC_RADIO_ENABLE_SCREEN_LOG, m_iEnableScreenLog);
    DDX_Text(pDX, IDC_EDIT_MAX_FILE_LOG_SIZE, m_uiMaxLogSize);
    DDV_MinMaxUInt(pDX, m_uiMaxLogSize, 4, 2048);
    DDX_Check(pDX, IDC_CHECK_OVERWRITE_LOG, m_bOverwriteLog);
    DDX_Text(pDX, IDC_EDIT_MAX_LOG_LINES, m_uiMaxLogLines);
	DDV_MinMaxUInt(pDX, m_uiMaxLogLines, 4, 20000);
}


BEGIN_MESSAGE_MAP(PropLog, CPropertyPage)
    ON_BN_CLICKED(IDC_RADIO_ENABLE_FILE_LOG, OnBnClickedRadioEnableFileLog)
    ON_BN_CLICKED(IDC_RADIO_DISABLE_FILE_LOG, OnBnClickedRadioDisableFileLog)
    ON_BN_CLICKED(IDC_CHECK_OVERWRITE_LOG, OnBnClickedCheckOverwriteLog)
    ON_EN_CHANGE(IDC_EDIT_MAX_FILE_LOG_SIZE, OnEnChangeEditMaxFileLogSize)
    ON_BN_CLICKED(IDC_RADIO_ENABLE_SCREEN_LOG, OnBnClickedRadioEnableScreenLog)
    ON_BN_CLICKED(IDC_RADIO_DISABLE_SCREEN_LOG, OnBnClickedRadioDisableScreenLog)
    ON_EN_CHANGE(IDC_EDIT_MAX_LOG_LINES, OnEnChangeEditMaxLogLines)
END_MESSAGE_MAP()


BOOL PropLog::OnInitDialog()
{
    CPropertyPage::OnInitDialog();

    initControls();

    UpdateData(FALSE);

    return TRUE;  // return TRUE unless you set the focus to a control
    // EXCEPTION: OCX Property Pages should return FALSE
}

void PropLog::initControls()
{
    try
    {
        cgemK3Dlg* pMainDlg = dynamic_cast<cgemK3Dlg*>(AfxGetApp()->GetMainWnd());
        assert(pMainDlg != NULL);

        const LogInfo& li = pMainDlg->getLogInfo();

        m_OriginalData.m_bFLEnable = li.m_bFLEnable;
        m_iEnableFileLog = !li.m_bFLEnable;
                
        m_OriginalData.m_uiFLMaxSize = li.m_uiFLMaxSize;
        m_uiMaxLogSize = li.m_uiFLMaxSize;

        m_OriginalData.m_bFLOverwrite = li.m_bFLOverwrite;
        m_bOverwriteLog = li.m_bFLOverwrite;

        m_OriginalData.m_bSLEnable = li.m_bSLEnable;
        m_iEnableScreenLog = !li.m_bSLEnable;
        
        m_OriginalData.m_uiSLMaxLines = li.m_uiSLMaxLines;
        m_uiMaxLogLines = li.m_uiSLMaxLines;

        m_UserData = m_OriginalData;
    }
    catch (CGEMErr& GErr) 
    {
        m_pDrv->onError("PROPLOG", GErr.what());
    }
}

void PropLog::OnBnClickedRadioEnableFileLog()
{
    UpdateData(TRUE);
    if(m_iEnableFileLog == 0 &&
        m_UserData.m_bFLEnable != true)
    {
        m_UserData.m_bFLEnable = true;
        SetModified(TRUE);
    }
}

void PropLog::OnBnClickedRadioDisableFileLog()
{
    UpdateData(TRUE);
    if(m_iEnableFileLog == 1 &&
        m_UserData.m_bFLEnable != false)
    {
        m_UserData.m_bFLEnable = false;
        SetModified(TRUE);
    }
}

void PropLog::OnBnClickedCheckOverwriteLog()
{
    UpdateData(TRUE);
    m_UserData.m_bFLOverwrite = (m_bOverwriteLog != 0);
    SetModified(TRUE);
}

void PropLog::OnEnChangeEditMaxFileLogSize()
{
    SetModified(TRUE);	
}

void PropLog::OnBnClickedRadioEnableScreenLog()
{
    UpdateData(TRUE);
    if(m_iEnableScreenLog == 0 &&
        m_UserData.m_bSLEnable != true)
    {
        m_UserData.m_bSLEnable = true;
        SetModified(TRUE);
    }
}

void PropLog::OnBnClickedRadioDisableScreenLog()
{
    UpdateData(TRUE);
    if(m_iEnableScreenLog == 1 &&
        m_UserData.m_bSLEnable != false)
    {
        m_UserData.m_bSLEnable = false;
        SetModified(TRUE);
    }
}

void PropLog::OnEnChangeEditMaxLogLines()
{
    SetModified(TRUE);	
}

BOOL PropLog::OnApply()
{
    CWnd* pWin = GetParent();
    CWnd* pButton =  pWin->GetDlgItem(ID_APPLY_NOW);
    ASSERT(pButton);

    cgemK3Dlg* pMainDlg = dynamic_cast<cgemK3Dlg*>(AfxGetApp()->GetMainWnd());
    assert(pMainDlg != NULL);

    if (pButton->IsWindowEnabled())
    {
        UpdateData(TRUE);
        m_UserData.m_uiFLMaxSize = m_uiMaxLogSize;
        m_UserData.m_uiSLMaxLines = m_uiMaxLogLines;

        bool bModified = false;

        if (m_UserData.m_bFLEnable != m_OriginalData.m_bFLEnable)
        {
            
            if(m_pDrv->isDiagEnabled())
            {
                std::string sMsg;
                format(sMsg, "File log is %s", 
                    m_UserData.m_bFLEnable ? "enabled" : "disabled");
                m_pDrv->onDiag("PROPLOG", sMsg.c_str());
            }

            m_OriginalData.m_bFLEnable = m_UserData.m_bFLEnable;

            bModified = true;
        }

        if (m_UserData.m_uiFLMaxSize != m_OriginalData.m_uiFLMaxSize)
        {
            if(m_pDrv->isDiagEnabled())
            {
                std::string sMsg;
                format(sMsg, "File log max size is changed to %u KB", 
                    m_UserData.m_uiFLMaxSize);
                m_pDrv->onDiag("PROPLOG", sMsg.c_str());
            }

            m_OriginalData.m_uiFLMaxSize = m_UserData.m_uiFLMaxSize;

            bModified = true;
        }

        if (m_UserData.m_bFLOverwrite != m_OriginalData.m_bFLOverwrite)
        {
            if(m_pDrv->isDiagEnabled())
            {
                std::string sMsg;
                format(sMsg, "File log mode is changed to: %s", 
                    m_UserData.m_bFLOverwrite ? "overwrite old data" : "backup old data");
                m_pDrv->onDiag("PROPLOG", sMsg.c_str());
            }

            m_OriginalData.m_bFLOverwrite = m_UserData.m_bFLOverwrite;

            bModified = true;
        }

        if (m_UserData.m_bSLEnable != m_OriginalData.m_bSLEnable)
        {
            if(m_pDrv->isDiagEnabled())
            {
                std::string sMsg;
                format(sMsg, "Screen log is %s", 
                    m_UserData.m_bSLEnable ? "enabled" : "disabled");
                m_pDrv->onDiag("PROPLOG", sMsg.c_str());
            }

            m_OriginalData.m_bSLEnable = m_UserData.m_bSLEnable;

            bModified = true;
        }

        if (m_UserData.m_uiSLMaxLines != m_OriginalData.m_uiSLMaxLines)
        {
            if(m_pDrv->isDiagEnabled())
            {
                std::string sMsg;
                format(sMsg, "Screen log max lines count is changed to %u lines", 
                    m_UserData.m_uiSLMaxLines);
                m_pDrv->onDiag("PROPLOG", sMsg.c_str());
            }

            m_OriginalData.m_uiSLMaxLines = m_UserData.m_uiSLMaxLines;

            bModified = true;
        }
        
        if(bModified)
        {
            pMainDlg->setLogInfo(m_UserData);
        }
    }

    return CPropertyPage::OnApply();
}
