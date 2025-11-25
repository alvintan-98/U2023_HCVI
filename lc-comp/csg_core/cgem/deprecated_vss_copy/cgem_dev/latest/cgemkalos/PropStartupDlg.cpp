// PropStartupDlg.cpp : implementation file
//

#include "stdafx.h"
#include "cgemkalos.h"
#include "cgemkalosDlg.h"
#include "PropStartupDlg.h"

#ifdef DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// PropStartupDlg property page

IMPLEMENT_DYNCREATE(PropStartupDlg, CPropertyPage)

PropStartupDlg::PropStartupDlg() : CPropertyPage(PropStartupDlg::IDD)
{
	//{{AFX_DATA_INIT(PropStartupDlg)
	m_iControlState = -1;
	m_iCommState = -1;
	m_iOfflineSubst = -1;
	m_uiPollDelay = 0;
	m_uiLimitsDelay = 0;
	m_uiCommTimer = 0;
	m_iOnlineFailed = -1;
	m_iOnlineSubst = -1;
	//}}AFX_DATA_INIT

    cgemkalosDlg* pMainDlg = (cgemkalosDlg*)AfxGetApp()->GetMainWnd();
    m_pGem = &(pMainDlg->getGEM());

    memset(&m_OriginalData, 0, sizeof(m_OriginalData));
}

PropStartupDlg::~PropStartupDlg()
{
}

void PropStartupDlg::DoDataExchange(CDataExchange* pDX)
{
	CPropertyPage::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(PropStartupDlg)
	DDX_Radio(pDX, IDC_RADIO_CNTL_ONLINE, m_iControlState);
	DDX_Radio(pDX, IDC_RADIO_COMM_ENABLE, m_iCommState);
	DDX_Radio(pDX, IDC_RADIO_OFFSUBST_EQUIP_OFFLINE, m_iOfflineSubst);
	DDX_Text(pDX, IDC_EDIT_POLL_DELAY, m_uiPollDelay);
	DDV_MinMaxUInt(pDX, m_uiPollDelay, 0, 1800);
	DDX_Text(pDX, IDC_EDIT_LIM_DELAY, m_uiLimitsDelay);
	DDV_MinMaxUInt(pDX, m_uiLimitsDelay, 1, 65535);
	DDX_Text(pDX, IDC_EDIT_COMM_TIMER, m_uiCommTimer);
	DDV_MinMaxUInt(pDX, m_uiCommTimer, 1, 1800);
	DDX_Radio(pDX, IDC_RADIO_ONFSUBST_EQUIP_OFFLINE, m_iOnlineFailed);
	DDX_Radio(pDX, IDC_RADIO_ONSUBST_LOCAL, m_iOnlineSubst);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(PropStartupDlg, CPropertyPage)
	//{{AFX_MSG_MAP(PropStartupDlg)
	ON_BN_CLICKED(IDC_RADIO_COMM_ENABLE, OnRadioCommEnable)
	ON_BN_CLICKED(IDC_RADIO_COMM_DISABLE, OnRadioCommDisable)
	ON_BN_CLICKED(IDC_RADIO_CNTL_ONLINE, OnRadioCntlOnline)
	ON_BN_CLICKED(IDC_RADIO_CNTL_OFFLINE, OnRadioCntlOffline)
	ON_BN_CLICKED(IDC_RADIO_OFFSUBST_EQUIP_OFFLINE, OnRadioOffsubstEquipOffline)
	ON_BN_CLICKED(IDC_RADIO_OFFSUBST_ATT_ONLINE, OnRadioOffsubstAttOnline)
	ON_BN_CLICKED(IDC_RADIO_OFFSUBST_HOST_OFFLINE, OnRadioOffsubstHostOffline)
	ON_BN_CLICKED(IDC_RADIO_ONSUBST_LOCAL, OnRadioOnsubstLocal)
	ON_BN_CLICKED(IDC_RADIO_ONSUBST_REMOTE, OnRadioOnsubstRemote)
	ON_BN_CLICKED(IDC_RADIO_ONFSUBST_EQUIP_OFFLINE, OnRadioOnfsubstEquipOffline)
	ON_BN_CLICKED(IDC_RADIO_ONFSUBST_HOST_OFFLINE, OnRadioOnfsubstHostOffline)
	ON_EN_CHANGE(IDC_EDIT_COMM_TIMER, OnChangeEditCommTimer)
	ON_EN_CHANGE(IDC_EDIT_LIM_DELAY, OnChangeEditLimDelay)
	ON_EN_CHANGE(IDC_EDIT_POLL_DELAY, OnChangeEditPollDelay)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// PropStartupDlg message handlers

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
        m_pGem->getVarValue("GemInitCommState", 
            &m_OriginalData.m_InitCommState);
        m_iCommState = !m_OriginalData.m_InitCommState;
        
        //---------------------------------------------------------------------
        m_pGem->getVarValue("GemInitControlState", 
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
        m_pGem->getVarValue("GemOfflineSubstate", 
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
        m_pGem->getVarValue("GemOnlineSubstate", 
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
        m_pGem->getVarValue("GemOnlineFailed", 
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
        m_pGem->getVarValue("GemEstabCommTimeout", 
            &m_OriginalData.m_EstabCommTimer);

        m_uiCommTimer = m_OriginalData.m_EstabCommTimer;

        //---------------------------------------------------------------------
        m_pGem->getVarValue("GemLimitsDelay", 
            &m_OriginalData.m_LimitsDelay);

        m_uiLimitsDelay = m_OriginalData.m_LimitsDelay;

        //---------------------------------------------------------------------
        m_pGem->getVarValue("GemPollDelay", 
            &m_OriginalData.m_PollDelay);

        m_uiPollDelay = m_OriginalData.m_PollDelay;


        m_UserData = m_OriginalData;
    }
    catch (CGEMErr& E) 
    {
        m_pGem->getLog()->add(PrgError, "PROPS", E.what());
    }
}

void PropStartupDlg::OnRadioCommEnable() 
{
    if (m_iCommState == 1)
    {
        m_UserData.m_InitCommState = cgCommEnabled;
        SetModified(TRUE);
    }
}

void PropStartupDlg::OnRadioCommDisable() 
{
    if (m_iCommState == 0)
    {
        m_UserData.m_InitCommState = cgCommDisabled;
        SetModified(TRUE);
    }
}

void PropStartupDlg::OnRadioCntlOnline() 
{
    if(m_iControlState == 1)	
    {
        m_UserData.m_InitControlState = 2;
        SetModified(TRUE);
    }
}

void PropStartupDlg::OnRadioCntlOffline() 
{
	if(m_iControlState == 0)	
    {
        m_UserData.m_InitControlState = 1;
        SetModified(TRUE);
    }
}

void PropStartupDlg::OnRadioOffsubstEquipOffline() 
{
	if(m_iOfflineSubst == 1 ||
       m_iOfflineSubst == 2)	
    {
        m_UserData.m_OffLineSubstate = cgEquipOffline;
        SetModified(TRUE);
    }
}

void PropStartupDlg::OnRadioOffsubstAttOnline() 
{
	if(m_iOfflineSubst == 0 ||
       m_iOfflineSubst == 2)	
    {
        m_UserData.m_OffLineSubstate = cgAttemptOnline;
        SetModified(TRUE);
    }
}

void PropStartupDlg::OnRadioOffsubstHostOffline() 
{
	if(m_iOfflineSubst == 0 ||
       m_iOfflineSubst == 1)	
    {
        m_UserData.m_OffLineSubstate = cgHostOffline;
        SetModified(TRUE);
    }
}

void PropStartupDlg::OnRadioOnsubstLocal() 
{
	if(m_iOnlineSubst == 1)	
    {
        m_UserData.m_OnlineSubstate = cgOnlineLocal;
        SetModified(TRUE);
    }
}

void PropStartupDlg::OnRadioOnsubstRemote() 
{
	if(m_iOnlineSubst == 0)	
    {
        m_UserData.m_OnlineSubstate = cgOnlineRemote;
        SetModified(TRUE);
    }
}

void PropStartupDlg::OnRadioOnfsubstEquipOffline() 
{
	if(m_iOnlineFailed == 1)	
    {
        m_UserData.m_OnlineFailedSubstate = cgEquipOffline;
        SetModified(TRUE);
    }
}

void PropStartupDlg::OnRadioOnfsubstHostOffline() 
{
    if(m_iOnlineFailed == 0)	
    {
        m_UserData.m_OnlineFailedSubstate = cgHostOffline;
        SetModified(TRUE);
    }	
}

void PropStartupDlg::OnChangeEditCommTimer() 
{
	SetModified(TRUE);
}

void PropStartupDlg::OnChangeEditLimDelay() 
{
	SetModified(TRUE);
}

void PropStartupDlg::OnChangeEditPollDelay() 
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
                m_pGem->setVarValue("GemInitCommState", &m_UserData.m_InitCommState);
                m_pGem->getLog()->add(DiagL03, "PROPS", 
                    "Operator changed 'GemInitCommState' variable to '%s'", 
                    CGStatesDesc::getCommStateDesc(m_UserData.m_InitCommState));

			    m_OriginalData.m_InitCommState = m_UserData.m_InitCommState;
		    }
            
		    if (m_UserData.m_InitControlState != m_OriginalData.m_InitControlState)
		    {
                m_pGem->setVarValue("GemInitControlState", &m_UserData.m_InitControlState);

                m_pGem->getLog()->add(DiagL03, "PROPS", 
                    "Operator changed 'GemInitControlState' variable to '%s'", 
                    (m_UserData.m_InitControlState == 2) ? "Online" : "Offline");

			    m_OriginalData.m_InitControlState = m_UserData.m_InitControlState;
		    }

            
		    if (m_UserData.m_OffLineSubstate != m_OriginalData.m_OffLineSubstate)
		    {
                m_pGem->setVarValue("GemOfflineSubstate", &m_UserData.m_OffLineSubstate);

                m_pGem->getLog()->add(DiagL03, "PROPS", 
                    "Operator changed 'GemOfflineSubstate' variable to '%s'", 
                    CGStatesDesc::getControlStateDesc(m_UserData.m_OffLineSubstate));

			    m_OriginalData.m_OffLineSubstate = m_UserData.m_OffLineSubstate;
		    }

            if (m_UserData.m_OnlineSubstate != m_OriginalData.m_OnlineSubstate)
		    {
                m_pGem->setVarValue("GemOnlineSubstate", &m_UserData.m_OnlineSubstate);

                m_pGem->getLog()->add(DiagL03, "PROPS", 
                    "Operator changed 'GemOnlineSubstate' variable to '%s'", 
                    CGStatesDesc::getControlStateDesc(m_UserData.m_OnlineSubstate));
			    
			    m_OriginalData.m_OnlineSubstate = m_UserData.m_OnlineSubstate;
		    }
            
		    if (m_UserData.m_OnlineFailedSubstate != m_OriginalData.m_OnlineFailedSubstate)
		    {
			    m_pGem->setVarValue("GemOnlineFailed", &m_UserData.m_OnlineFailedSubstate);

                m_pGem->getLog()->add(DiagL03, "PROPS", 
                    "Operator changed 'GemOnlineFailed' variable to '%s'", 
                    CGStatesDesc::getControlStateDesc(m_UserData.m_OnlineFailedSubstate));

			    m_OriginalData.m_OnlineFailedSubstate = m_UserData.m_OnlineFailedSubstate;
		    }
		    
		    if (m_UserData.m_EstabCommTimer != m_OriginalData.m_EstabCommTimer)
		    {
			    m_pGem->setVarValue("GemEstabCommTimeout", &m_UserData.m_EstabCommTimer);

                m_pGem->getLog()->add(DiagL03, "PROPS", 
                    "Operator changed 'GemEstabCommTimeout' variable to '%u'", 
                    m_UserData.m_EstabCommTimer);
			    
			    m_OriginalData.m_EstabCommTimer = m_UserData.m_EstabCommTimer;
		    }

            if (m_UserData.m_LimitsDelay != m_OriginalData.m_LimitsDelay)
		    {
			    m_pGem->setVarValue("GemLimitsDelay", &m_UserData.m_LimitsDelay);

                m_pGem->getLog()->add(DiagL03, "PROPS", 
                    "Operator changed 'GemLimitsDelay' variable to '%u'", 
                    m_UserData.m_LimitsDelay);

			    m_OriginalData.m_LimitsDelay = m_UserData.m_LimitsDelay;
		    }
            
		    if (m_UserData.m_PollDelay != m_OriginalData.m_PollDelay)
		    {
		        m_pGem->setVarValue("GemPollDelay", &m_UserData.m_PollDelay);

                m_pGem->getLog()->add(DiagL03, "PROPS", 
                    "Operator changed 'GemPollDelay' variable to '%u'", 
                    m_UserData.m_PollDelay);

			    m_OriginalData.m_PollDelay = m_UserData.m_PollDelay;
		    }
        }
        catch (CGEMErr& E) 
        {
            m_pGem->getLog()->add(PrgError, "PROPS", E.what());
        }
	}
	
	return CPropertyPage::OnApply();
}
