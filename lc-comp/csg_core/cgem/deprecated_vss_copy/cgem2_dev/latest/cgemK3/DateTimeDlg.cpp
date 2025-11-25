//-----------------------------------------------------------------------------
//
//  Workfile:       DateTimeDlg.cpp
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        21/7/2005 (dd/mm/yyyy)
//
//  Author:         Armen Margaryan
//
//  Description:    Date/Time dialog.
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           21/7/2005
//  Author:         Armen Margaryan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------

#include "stdafx.h"
#include "cgemK3.h"
#include "cgemK3Dlg.h"
#include "DateTimeDlg.h"
#include "CfgEquip.h"

using namespace cgem;
using namespace amcl::mt;

IMPLEMENT_DYNAMIC(DateTimeDlg, CDialog)
DateTimeDlg::DateTimeDlg(CWnd* pParent /*=NULL*/)
    : CDialog(DateTimeDlg::IDD, pParent)
    , m_thRequestTime(NULL)
{
    cgemK3Dlg* pMainDlg = dynamic_cast<cgemK3Dlg*>(AfxGetApp()->GetMainWnd());
    assert(pMainDlg != NULL);
    
    m_pDrv = pMainDlg->getGEM();
}

DateTimeDlg::~DateTimeDlg()
{
}

void DateTimeDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
}


BEGIN_MESSAGE_MAP(DateTimeDlg, CDialog)
    ON_WM_TIMER()
    ON_BN_CLICKED(IDC_BUTTON_GETTIME, OnBnClickedButtonGettime)
    ON_BN_CLICKED(IDCANCEL, OnBnClickedCancel)
END_MESSAGE_MAP()

BOOL DateTimeDlg::OnInitDialog()
{
    CDialog::OnInitDialog();

    getDateTime();

    SetTimer(2, 10, NULL);
    SetTimer(2, 1000, NULL);


    return TRUE;  // return TRUE unless you set the focus to a control
    // EXCEPTION: OCX Property Pages should return FALSE
}

void DateTimeDlg::getDateTime()
{
    CTime t = CTime::GetCurrentTime();
    CString strEquipDate = t.Format("%m.%d.%Y");
    CString strEquipTime = t.Format("%H:%M:%S");

    SetDlgItemText(IDC_EDIT_EQUIPMENTDATE, LPCTSTR(strEquipDate)); 
    SetDlgItemText(IDC_EDIT_EQUIPMENTTIME, LPCTSTR(strEquipTime)); 

    char szGEMDateTime[MAX_TIMESTAMP_STR + 1];
    try
    {
        SECS_COUNT nCount = m_pDrv->getCfg()->getVarValue("GemDateTime", 
            szGEMDateTime);
        szGEMDateTime[nCount] = '\0';

        SetDlgItemText(IDC_EDIT_GEMDATETIME, LPCTSTR(szGEMDateTime)); 

    }
    catch(CGEMErr& E)
    {
        m_pDrv->onError("DTDLG", E.what());
    }
}
void DateTimeDlg::OnTimer(UINT nIDEvent)
{
    if (nIDEvent == 2)
    {
        getDateTime();	
    }
    CDialog::OnTimer(nIDEvent);
}

void DateTimeDlg::OnBnClickedButtonGettime()
{
    if(m_thRequestTime && !m_thRequestTime->isFinished())
    {
        AfxMessageBox(MSG_TRASACTION_ACTIVE);
    }
    else
    {
        delete m_thRequestTime;
        m_thRequestTime = NULL;
        
        try
        {
            m_thRequestTime = new Thread(requestTimeFromHost, this);
        }
        catch(SyncErr& SErr)
        {
            m_pDrv->onError("DTDLG", SErr.what());
        }   
    }
}

void DateTimeDlg::OnBnClickedCancel()
{
    if(m_thRequestTime && !m_thRequestTime->isFinished())
    {
        AfxMessageBox(MSG_TRASACTION_ACTIVE);
    }
    else
    {
        delete m_thRequestTime;
        m_thRequestTime = NULL;

        CDialog::OnCancel();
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

        if(ret == SM_OK)
        {
            if(pDlg->m_pDrv->isDiagEnabled())
            {
                pDlg->m_pDrv->onDiag("DTDLG", 
                    "Date/Time is successfully set");
            }
        }
        else if (ret == SM_SPOOLED)
        {
            if(pDlg->m_pDrv->isDiagEnabled())
            {
                pDlg->m_pDrv->onDiag("DTDLG", 
                    "Date/Time request is spooled");
            }
        }
        else 
        {
            std::string sErrDesc;
            format(sErrDesc, "%s: %s", "Date/Time request error",
                CGStatesDesc::getSMStatDesc(ret));
            pDlg->m_pDrv->onError("DTDLG", sErrDesc.c_str());
        }
    }
    catch(CGEMErr& GErr)
    {
        pDlg->m_pDrv->onError("DTDLG", GErr.what());
    }

    return 0;
}
