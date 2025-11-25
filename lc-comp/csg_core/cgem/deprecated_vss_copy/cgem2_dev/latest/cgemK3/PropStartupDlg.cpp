//-----------------------------------------------------------------------------
//
//  Workfile:       PropStartupDlg.cpp
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        24/7/2005 (dd/mm/yyyy)
//
//  Author:         Armen Margaryan
//
//  Description:    GEM startup properties dialog.
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           24/7/2005
//  Author:         Armen Margaryan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------

#include "stdafx.h"
#include "cgemK3.h"
#include "cgemK3Dlg.h"
#include "PropStartupDlg.h"

#include "CfgEquip.h"

using namespace cgem;

IMPLEMENT_DYNAMIC(PropStartupDlg, CPropertyPage)
PropStartupDlg::PropStartupDlg()
	: CPropertyPage(PropStartupDlg::IDD)
    , m_iCommState(0)
    , m_iControlState(0)
    , m_iOfflineSubst(0)
    , m_iOnlineSubst(0)
    , m_iOnlineFailed(0)
    , m_uiCommTimer(0)
    , m_uiLimitsDelay(0)
    , m_uiPollDelay(0)
{
    cgemK3Dlg* pMainDlg = dynamic_cast<cgemK3Dlg*>(AfxGetApp()->GetMainWnd());
    assert(pMainDlg != NULL);

    m_pDrv = pMainDlg->getGEM();

    memset(&m_OriginalData, 0, sizeof(PageData));
    memset(&m_UserData, 0, sizeof(PageData));
}

PropStartupDlg::~PropStartupDlg()
{
}

void PropStartupDlg::DoDataExchange(CDataExchange* pDX)
{
    CPropertyPage::DoDataExchange(pDX);
    DDX_Radio(pDX, IDC_RADIO_COMM_ENABLE, m_iCommState);
    DDX_Radio(pDX, IDC_RADIO_CNTL_ONLINE, m_iControlState);
    DDX_Radio(pDX, IDC_RADIO_OFFSUBST_EQUIP_OFFLINE, m_iOfflineSubst);
    DDX_Radio(pDX, IDC_RADIO_ONSUBST_LOCAL, m_iOnlineSubst);
    DDX_Radio(pDX, IDC_RADIO_ONFSUBST_EQUIP_OFFLINE, m_iOnlineFailed);
    DDX_Text(pDX, IDC_EDIT_COMM_TIMER, m_uiCommTimer);
    DDV_MinMaxUInt(pDX, m_uiCommTimer, 0, 1800);
    DDX_Text(pDX, IDC_EDIT_LIM_DELAY, m_uiLimitsDelay);
    DDV_MinMaxUInt(pDX, m_uiLimitsDelay, 1, 65535);
    DDX_Text(pDX, IDC_EDIT_POLL_DELAY, m_uiPollDelay);
	DDV_MinMaxUInt(pDX, m_uiPollDelay, 0, 1800);
}


BEGIN_MESSAGE_MAP(PropStartupDlg, CPropertyPage)
    ON_BN_CLICKED(IDC_RADIO_COMM_ENABLE, OnBnClickedRadioCommEnable)
    ON_BN_CLICKED(IDC_RADIO_COMM_DISABLE, OnBnClickedRadioCommDisable)
    ON_BN_CLICKED(IDC_RADIO_CNTL_ONLINE, OnBnClickedRadioCntlOnline)
    ON_BN_CLICKED(IDC_RADIO_CNTL_OFFLINE, OnBnClickedRadioCntlOffline)
    ON_BN_CLICKED(IDC_RADIO_OFFSUBST_EQUIP_OFFLINE, OnBnClickedRadioOffsubstEquipOffline)
    ON_BN_CLICKED(IDC_RADIO_OFFSUBST_ATT_ONLINE, OnBnClickedRadioOffsubstAttOnline)
    ON_BN_CLICKED(IDC_RADIO_OFFSUBST_HOST_OFFLINE, OnBnClickedRadioOffsubstHostOffline)
    ON_BN_CLICKED(IDC_RADIO_ONSUBST_LOCAL, OnBnClickedRadioOnsubstLocal)
    ON_BN_CLICKED(IDC_RADIO_ONSUBST_REMOTE, OnBnClickedRadioOnsubstRemote)
    ON_BN_CLICKED(IDC_RADIO_ONFSUBST_EQUIP_OFFLINE, OnBnClickedRadioOnfsubstEquipOffline)
    ON_BN_CLICKED(IDC_RADIO_ONFSUBST_HOST_OFFLINE, OnBnClickedRadioOnfsubstHostOffline)
    ON_EN_CHANGE(IDC_EDIT_COMM_TIMER, OnEnChangeEditCommTimer)
    ON_EN_CHANGE(IDC_EDIT_LIM_DELAY, OnEnChangeEditLimDelay)
    ON_EN_CHANGE(IDC_EDIT_POLL_DELAY, OnEnChangeEditPollDelay)
END_MESSAGE_MAP()

BOOL PropStartupDlg::OnInitDialog()
{
    CPropertyPage::OnInitDialog();

    initControls();
    UpdateData(FALSE);

    return TRUE;  // return TRUE unless you set the focus to a control
    // EXCEPTION: OCX Property Pages should return FALSE
}

void PropStartupDlg::initControls()
{
    try
    {
        //---------------------------------------------------------------------
        m_pDrv->getCfg()->getVarValue("GemInitCommState", 
            &m_OriginalData.m_InitCommState);
        m_iCommState = !m_OriginalData.m_InitCommState;

        //---------------------------------------------------------------------
        m_pDrv->getCfg()->getVarValue("GemInitControlState", 
            &m_OriginalData.m_InitControlState);

        if(m_OriginalData.m_InitControlState == 2)
        {
            //Online
            m_iControlState = 0;
        }
        else
        {
            m_iControlState = 1;
        }

        //---------------------------------------------------------------------
        m_pDrv->getCfg()->getVarValue("GemOfflineSubstate", 
            &m_OriginalData.m_OffLineSubstate);

        if (m_OriginalData.m_OffLineSubstate == cgEquipOffline)
        {
            m_iOfflineSubst = 0;
        }
        else if (m_OriginalData.m_OffLineSubstate == cgAttemptOnline)
        {
            m_iOfflineSubst = 1;
        }
        else if (m_OriginalData.m_OffLineSubstate == cgHostOffline)
        {
            m_iOfflineSubst = 2;
        }
        else
        {
            m_iOfflineSubst = -1;
        }

        //---------------------------------------------------------------------
        m_pDrv->getCfg()->getVarValue("GemOnlineSubstate", 
            &m_OriginalData.m_OnlineSubstate);

        if (m_OriginalData.m_OnlineSubstate == cgOnlineLocal)
        {
            m_iOnlineSubst = 0;
        }
        else if (m_OriginalData.m_OnlineSubstate == cgOnlineRemote)
        {
            m_iOnlineSubst = 1;
        }
        else
        {
            m_iOnlineSubst = -1;
        }

        //---------------------------------------------------------------------
        m_pDrv->getCfg()->getVarValue("GemOnlineFailed", 
            &m_OriginalData.m_OnlineFailedSubstate);

        if (m_OriginalData.m_OnlineFailedSubstate == cgEquipOffline)
        {
            m_iOnlineFailed = 0;
        }
        else if (m_OriginalData.m_OnlineFailedSubstate == cgHostOffline)
        {
            m_iOnlineFailed = 1;
        }
        else
        {
            m_iOnlineFailed = -1;
        }

        //---------------------------------------------------------------------
        m_pDrv->getCfg()->getVarValue("GemEstabCommTimeout", 
            &m_OriginalData.m_EstabCommTimer);

        m_uiCommTimer = m_OriginalData.m_EstabCommTimer;

        //---------------------------------------------------------------------
        m_pDrv->getCfg()->getVarValue("GemLimitsDelay", 
            &m_OriginalData.m_LimitsDelay);

        m_uiLimitsDelay = m_OriginalData.m_LimitsDelay;

        //---------------------------------------------------------------------
        m_pDrv->getCfg()->getVarValue("GemPollDelay", 
            &m_OriginalData.m_PollDelay);

        m_uiPollDelay = m_OriginalData.m_PollDelay;


        m_UserData = m_OriginalData;
    }
    catch (CGEMErr& GErr) 
    {
        m_pDrv->onError("PROPS", GErr.what());
    }
}
void PropStartupDlg::OnBnClickedRadioCommEnable()
{
    UpdateData(TRUE);
    if (m_iCommState == 0 &&
        m_UserData.m_InitCommState != cgCommEnabled)
    {
        m_UserData.m_InitCommState = cgCommEnabled;
        SetModified(TRUE);
    }
}

void PropStartupDlg::OnBnClickedRadioCommDisable()
{
    UpdateData(TRUE);
    if (m_iCommState == 1 &&
        m_UserData.m_InitCommState != cgCommDisabled)
    {
        m_UserData.m_InitCommState = cgCommDisabled;
        SetModified(TRUE);
    }
}

void PropStartupDlg::OnBnClickedRadioCntlOnline()
{
    UpdateData(TRUE);
    if(m_iControlState == 0 &&
       m_UserData.m_InitControlState != 2)	
    {
        m_UserData.m_InitControlState = 2;
        SetModified(TRUE);
    }
}

void PropStartupDlg::OnBnClickedRadioCntlOffline()
{
    UpdateData(TRUE);
    if(m_iControlState == 1 &&
       m_UserData.m_InitControlState != 1)	
    {
        m_UserData.m_InitControlState = 1;
        SetModified(TRUE);
    }
}

void PropStartupDlg::OnBnClickedRadioOffsubstEquipOffline()
{
    UpdateData(TRUE);
    if(m_iOfflineSubst == 0 &&
       m_UserData.m_OffLineSubstate != cgEquipOffline)	
    {
        m_UserData.m_OffLineSubstate = cgEquipOffline;
        SetModified(TRUE);
    }
}

void PropStartupDlg::OnBnClickedRadioOffsubstAttOnline()
{
    UpdateData(TRUE);
    if(m_iOfflineSubst == 1 &&
       m_UserData.m_OffLineSubstate != cgAttemptOnline)	
    {
        m_UserData.m_OffLineSubstate = cgAttemptOnline;
        SetModified(TRUE);
    }
}

void PropStartupDlg::OnBnClickedRadioOffsubstHostOffline()
{
    UpdateData(TRUE);
    if(m_iOfflineSubst == 2 &&
       m_UserData.m_OffLineSubstate != cgHostOffline)	
    {
        m_UserData.m_OffLineSubstate = cgHostOffline;
        SetModified(TRUE);
    }
}

void PropStartupDlg::OnBnClickedRadioOnsubstLocal()
{
    UpdateData(TRUE);
    if(m_iOnlineSubst == 0 &&
       m_UserData.m_OnlineSubstate != cgOnlineLocal)	
    {
        m_UserData.m_OnlineSubstate = cgOnlineLocal;
        SetModified(TRUE);
    }
}

void PropStartupDlg::OnBnClickedRadioOnsubstRemote()
{
    UpdateData(TRUE);
    if(m_iOnlineSubst == 1 &&
       m_UserData.m_OnlineSubstate != cgOnlineRemote)	
    {
        m_UserData.m_OnlineSubstate = cgOnlineRemote;
        SetModified(TRUE);
    }
}

void PropStartupDlg::OnBnClickedRadioOnfsubstEquipOffline()
{
    UpdateData(TRUE);
    if(m_iOnlineFailed == 0 &&
       m_UserData.m_OnlineFailedSubstate != cgEquipOffline)	
    {
        m_UserData.m_OnlineFailedSubstate = cgEquipOffline;
        SetModified(TRUE);
    }
}

void PropStartupDlg::OnBnClickedRadioOnfsubstHostOffline()
{
    UpdateData(TRUE);
    if(m_iOnlineFailed == 1 &&
       m_UserData.m_OnlineFailedSubstate != cgHostOffline)	
    {
        m_UserData.m_OnlineFailedSubstate = cgHostOffline;
        SetModified(TRUE);
    }	
}

void PropStartupDlg::OnEnChangeEditCommTimer()
{
    SetModified(TRUE);
}

void PropStartupDlg::OnEnChangeEditLimDelay()
{
    SetModified(TRUE);
}

void PropStartupDlg::OnEnChangeEditPollDelay()
{
    SetModified(TRUE);
}

BOOL PropStartupDlg::OnApply() 
{
    CWnd* pWin = GetParent();
    CWnd* pButton =  pWin->GetDlgItem(ID_APPLY_NOW);
    ASSERT(pButton);

    if (pButton->IsWindowEnabled())
    {
        UpdateData(TRUE);
        m_UserData.m_EstabCommTimer  = m_uiCommTimer;
        m_UserData.m_LimitsDelay = m_uiLimitsDelay;
        m_UserData.m_PollDelay = m_uiPollDelay;

        try
        {
            if (m_UserData.m_InitCommState != m_OriginalData.m_InitCommState)
            {
                m_pDrv->getCfg()->setVarValue("GemInitCommState", 
                    &m_UserData.m_InitCommState);

                if(m_pDrv->isDiagEnabled())
                {
                    std::string sMsg;
                    format(sMsg, "'GemInitCommState' variable changed to '%s'", 
                        CGStatesDesc::getCommStateDesc(m_UserData.m_InitCommState));
                    m_pDrv->onDiag("PROPS", sMsg.c_str());
                }
                
                m_OriginalData.m_InitCommState = m_UserData.m_InitCommState;
            }

            if (m_UserData.m_InitControlState != m_OriginalData.m_InitControlState)
            {
                m_pDrv->getCfg()->setVarValue("GemInitControlState", 
                    &m_UserData.m_InitControlState);

                if(m_pDrv->isDiagEnabled())
                {
                    std::string sMsg;
                    format(sMsg, "'GemInitControlState' variable changed to '%s'", 
                        (m_UserData.m_InitControlState == 2) ? "Online" : "Offline");
                    m_pDrv->onDiag("PROPS", sMsg.c_str());
                }

                m_OriginalData.m_InitControlState = m_UserData.m_InitControlState;
            }


            if (m_UserData.m_OffLineSubstate != m_OriginalData.m_OffLineSubstate)
            {
                m_pDrv->getCfg()->setVarValue("GemOfflineSubstate", 
                    &m_UserData.m_OffLineSubstate);

                if(m_pDrv->isDiagEnabled())
                {
                    std::string sMsg;
                    format(sMsg, "'GemOfflineSubstate' variable changed to '%s'", 
                        CGStatesDesc::getControlStateDesc(m_UserData.m_OffLineSubstate));
                    m_pDrv->onDiag("PROPS", sMsg.c_str());
                }

                m_OriginalData.m_OffLineSubstate = m_UserData.m_OffLineSubstate;
            }

            if (m_UserData.m_OnlineSubstate != m_OriginalData.m_OnlineSubstate)
            {
                m_pDrv->getCfg()->setVarValue("GemOnlineSubstate", 
                    &m_UserData.m_OnlineSubstate);

                if(m_pDrv->isDiagEnabled())
                {
                    std::string sMsg;
                    format(sMsg, "'GemOnlineSubstate' variable changed to '%s'", 
                        CGStatesDesc::getControlStateDesc(m_UserData.m_OnlineSubstate));
                    m_pDrv->onDiag("PROPS", sMsg.c_str());
                }

                m_OriginalData.m_OnlineSubstate = m_UserData.m_OnlineSubstate;
            }

            if (m_UserData.m_OnlineFailedSubstate != m_OriginalData.m_OnlineFailedSubstate)
            {
                m_pDrv->getCfg()->setVarValue("GemOnlineFailed", 
                    &m_UserData.m_OnlineFailedSubstate);

                if(m_pDrv->isDiagEnabled())
                {
                    std::string sMsg;
                    format(sMsg, "'GemOnlineFailed' variable changed to '%s'", 
                        CGStatesDesc::getControlStateDesc(m_UserData.m_OnlineFailedSubstate));
                    m_pDrv->onDiag("PROPS", sMsg.c_str());
                }

                m_OriginalData.m_OnlineFailedSubstate = m_UserData.m_OnlineFailedSubstate;
            }

            if (m_UserData.m_EstabCommTimer != m_OriginalData.m_EstabCommTimer)
            {
                m_pDrv->getCfg()->setVarValue("GemEstabCommTimeout", 
                    &m_UserData.m_EstabCommTimer);

                if(m_pDrv->isDiagEnabled())
                {
                    std::string sMsg;
                    format(sMsg, "'GemEstabCommTimeout' variable changed to '%u'", 
                        m_UserData.m_EstabCommTimer);
                    m_pDrv->onDiag("PROPS", sMsg.c_str());
                }

                m_OriginalData.m_EstabCommTimer = m_UserData.m_EstabCommTimer;
            }

            if (m_UserData.m_LimitsDelay != m_OriginalData.m_LimitsDelay)
            {
                m_pDrv->getCfg()->setVarValue("GemLimitsDelay", 
                    &m_UserData.m_LimitsDelay);

                if(m_pDrv->isDiagEnabled())
                {
                    std::string sMsg;
                    format(sMsg, "'GemLimitsDelay' variable changed to '%u'", 
                        m_UserData.m_LimitsDelay);
                    m_pDrv->onDiag("PROPS", sMsg.c_str());
                }

                m_OriginalData.m_LimitsDelay = m_UserData.m_LimitsDelay;
            }

            if (m_UserData.m_PollDelay != m_OriginalData.m_PollDelay)
            {
                m_pDrv->getCfg()->setVarValue("GemPollDelay", 
                    &m_UserData.m_PollDelay);

                if(m_pDrv->isDiagEnabled())
                {
                    std::string sMsg;
                    format(sMsg, "'GemPollDelay' variable changed to '%u'", 
                        m_UserData.m_PollDelay);
                    m_pDrv->onDiag("PROPS", sMsg.c_str());
                }

                m_OriginalData.m_PollDelay = m_UserData.m_PollDelay;
            }
        }
        catch (CGEMErr& GErr) 
        {
            m_pDrv->onError("PROPS", GErr.what());
        }
    }

    return CPropertyPage::OnApply();
}