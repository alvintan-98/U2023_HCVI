//-----------------------------------------------------------------------------
//
//  Workfile:       PropARAMSConf.cpp
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        11/8/2005 (dd/mm/yyyy)
//
//  Author:         Armen Margaryan
//
//  Description:    ARAMS configuration data property page.
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           11/8/2005
//  Author:         Armen Margaryan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------

#include "stdafx.h"
#include "cgemK3.h"
#include "cgemK3Dlg.h"
#include "PropARAMSConf.h"

#include "CfgEquip.h"

using namespace cgem;

IMPLEMENT_DYNAMIC(PropARAMSConf, CPropertyPage)
PropARAMSConf::PropARAMSConf()
	: CPropertyPage(PropARAMSConf::IDD)
    , m_iEngInterrupt(0)
    , m_iEngRecovery(0)
    , m_iPrdRecovery(0)
    , m_iSBRecovery(0)
    , m_iPowerupState(0)
    , m_iSubstateSelect(0)
{
    cgemK3Dlg* pMainDlg = dynamic_cast<cgemK3Dlg*>(AfxGetApp()->GetMainWnd());
    assert(pMainDlg != NULL);
    
    m_pDrv = pMainDlg->getGEM();

    memset(&m_OriginalData, 0, sizeof(PageData));
    memset(&m_UserData, 0, sizeof(PageData));
}

PropARAMSConf::~PropARAMSConf()
{
}

void PropARAMSConf::DoDataExchange(CDataExchange* pDX)
{
    CPropertyPage::DoDataExchange(pDX);
    DDX_Radio(pDX, IDC_RADIO_DISABLE_ENG_INTERRUPT, m_iEngInterrupt);
    DDX_Radio(pDX, IDC_RADIO_DISABLE_ENG_RECOVERY, m_iEngRecovery);
    DDX_Radio(pDX, IDC_RADIO_DISABLE_PRD_RECOVERY, m_iPrdRecovery);
    DDX_Radio(pDX, IDC_RADIO_DISABLE_SB_RECOVERY, m_iSBRecovery);
    DDX_Radio(pDX, IDC_RADIO_POWERUP_SB, m_iPowerupState);
    DDX_Radio(pDX, IDC_RADIO_DISABLE_SUBSTATE_SELECT, m_iSubstateSelect);
}


BEGIN_MESSAGE_MAP(PropARAMSConf, CPropertyPage)
    ON_BN_CLICKED(IDC_RADIO_DISABLE_ENG_INTERRUPT, OnBnClickedRadioDisableEngInterrupt)
    ON_BN_CLICKED(IDC_RADIO_ENABLE_ENG_INTERRUPT, OnBnClickedRadioEnableEngInterrupt)
    ON_BN_CLICKED(IDC_RADIO_DISABLE_ENG_RECOVERY, OnBnClickedRadioDisableEngRecovery)
    ON_BN_CLICKED(IDC_RADIO_ENABLE_ENG_RECOVERY, OnBnClickedRadioEnableEngRecovery)
    ON_BN_CLICKED(IDC_RADIO_DISABLE_PRD_RECOVERY, OnBnClickedRadioDisablePrdRecovery)
    ON_BN_CLICKED(IDC_RADIO_ENABLE_PRD_RECOVERY, OnBnClickedRadioEnablePrdRecovery)
    ON_BN_CLICKED(IDC_RADIO_DISABLE_SB_RECOVERY, OnBnClickedRadioDisableSbRecovery)
    ON_BN_CLICKED(IDC_RADIO_ENABLE_SB_RECOVERY, OnBnClickedRadioEnableSbRecovery)
    ON_BN_CLICKED(IDC_RADIO_POWERUP_SB, OnBnClickedRadioPowerupSb)
    ON_BN_CLICKED(IDC_RADIO_POWERUP_UD, OnBnClickedRadioPowerupUd)
    ON_BN_CLICKED(IDC_RADIO_DISABLE_SUBSTATE_SELECT, OnBnClickedRadioDisableSubstateSelect)
    ON_BN_CLICKED(IDC_RADIO_ENABLE_SUBSTATE_SELECT, OnBnClickedRadioEnableSubstateSelect)
END_MESSAGE_MAP()

BOOL PropARAMSConf::OnInitDialog()
{
    CPropertyPage::OnInitDialog();

    initControls();

    UpdateData(FALSE);

    return TRUE;  // return TRUE unless you set the focus to a control
    // EXCEPTION: OCX Property Pages should return FALSE
}

void PropARAMSConf::initControls()
{
    try
    {
        //---------------------------------------------------------------------
        m_pDrv->getCfg()->getVarValue("AramsEngInterrupt", 
            &m_OriginalData.m_bEngInterrupt);
        m_iEngInterrupt = (m_OriginalData.m_bEngInterrupt != 0);

        //---------------------------------------------------------------------
        m_pDrv->getCfg()->getVarValue("AramsEngRecovery", 
            &m_OriginalData.m_bEngRecovery);
        m_iEngRecovery = (m_OriginalData.m_bEngRecovery != 0);

        //---------------------------------------------------------------------
        m_pDrv->getCfg()->getVarValue("AramsPrdRecovery", 
            &m_OriginalData.m_bPrdRecovery);

        m_iPrdRecovery = (m_OriginalData.m_bPrdRecovery != 0);

        //---------------------------------------------------------------------
        m_pDrv->getCfg()->getVarValue("AramsSbyRecovery", 
            &m_OriginalData.m_bSBRecovery);

        m_iSBRecovery = (m_OriginalData.m_bSBRecovery != 0);

        //---------------------------------------------------------------------
        m_pDrv->getCfg()->getVarValue("AramsPowerupState", 
            &m_OriginalData.m_chPowerupState);

        m_OriginalData.m_chPowerupState == '5' ? 
            m_iPowerupState = 1 : m_iPowerupState = 0;

        //---------------------------------------------------------------------
        m_pDrv->getCfg()->getVarValue("AramsSubstateSelect", 
            &m_OriginalData.m_bSubstateSelect);

        m_iSubstateSelect = (m_OriginalData.m_bSubstateSelect != 0);

        //---------------------------------------------------------------------
        m_UserData = m_OriginalData;
    }
    catch (CGEMErr& GErr) 
    {
        m_pDrv->onError("ARAMSC", GErr.what());
    }
}

void PropARAMSConf::OnBnClickedRadioDisableEngInterrupt()
{
    UpdateData(TRUE);
    if(m_iEngInterrupt == 0 &&
       m_UserData.m_bEngInterrupt != FALSE)
    {
        m_UserData.m_bEngInterrupt = FALSE;
        SetModified(TRUE);
    }
}

void PropARAMSConf::OnBnClickedRadioEnableEngInterrupt()
{
    UpdateData(TRUE);
    if(m_iEngInterrupt == 1 &&
        m_UserData.m_bEngInterrupt != TRUE)
    {
        m_UserData.m_bEngInterrupt = TRUE;
        SetModified(TRUE);
    }
}

void PropARAMSConf::OnBnClickedRadioDisableEngRecovery()
{
    UpdateData(TRUE);
    if(m_iEngRecovery == 0 &&
        m_UserData.m_bEngRecovery != FALSE)
    {
        m_UserData.m_bEngRecovery = FALSE;
        SetModified(TRUE);
    }
}

void PropARAMSConf::OnBnClickedRadioEnableEngRecovery()
{
    UpdateData(TRUE);
    if(m_iEngRecovery == 1 &&
        m_UserData.m_bEngRecovery != TRUE)
    {
        m_UserData.m_bEngRecovery = TRUE;
        SetModified(TRUE);
    }
}

void PropARAMSConf::OnBnClickedRadioDisablePrdRecovery()
{
    UpdateData(TRUE);
    if(m_iPrdRecovery == 0 &&
        m_UserData.m_bPrdRecovery != FALSE)
    {
        m_UserData.m_bPrdRecovery = FALSE;
        SetModified(TRUE);
    }
}

void PropARAMSConf::OnBnClickedRadioEnablePrdRecovery()
{
    UpdateData(TRUE);
    if(m_iPrdRecovery == 1 &&
        m_UserData.m_bPrdRecovery != TRUE)
    {
        m_UserData.m_bPrdRecovery = TRUE;
        SetModified(TRUE);
    }
}

void PropARAMSConf::OnBnClickedRadioDisableSbRecovery()
{
    UpdateData(TRUE);
    if(m_iSBRecovery == 0 &&
        m_UserData.m_bSBRecovery != FALSE)
    {
        m_UserData.m_bSBRecovery = FALSE;
        SetModified(TRUE);
    }
}

void PropARAMSConf::OnBnClickedRadioEnableSbRecovery()
{
    UpdateData(TRUE);
    if(m_iSBRecovery == 1 &&
        m_UserData.m_bSBRecovery != TRUE)
    {
        m_UserData.m_bSBRecovery = TRUE;
        SetModified(TRUE);
    }
}

void PropARAMSConf::OnBnClickedRadioPowerupSb()
{
    UpdateData(TRUE);
    if(m_iPowerupState == 0 &&
        m_UserData.m_chPowerupState != '2')
    {
        m_UserData.m_chPowerupState = '2';
        SetModified(TRUE);
    }
}

void PropARAMSConf::OnBnClickedRadioPowerupUd()
{
    UpdateData(TRUE);
    if(m_iPowerupState == 1 &&
        m_UserData.m_chPowerupState != '5')
    {
        m_UserData.m_chPowerupState = '5';
        SetModified(TRUE);
    }
}

void PropARAMSConf::OnBnClickedRadioDisableSubstateSelect()
{
    UpdateData(TRUE);
    if(m_iSubstateSelect == 0 &&
        m_UserData.m_bSubstateSelect != FALSE)
    {
        m_UserData.m_bSubstateSelect = FALSE;
        SetModified(TRUE);
    }
}

void PropARAMSConf::OnBnClickedRadioEnableSubstateSelect()
{
    UpdateData(TRUE);
    if(m_iSubstateSelect == 1 &&
        m_UserData.m_bSubstateSelect != TRUE)
    {
        m_UserData.m_bSubstateSelect = TRUE;
        SetModified(TRUE);
    }
}

BOOL PropARAMSConf::OnApply()
{
    CWnd* pWin = GetParent();
    CWnd* pButton =  pWin->GetDlgItem(ID_APPLY_NOW);
    ASSERT(pButton);

    if (pButton->IsWindowEnabled())
    {
        UpdateData(TRUE);

        try
        {
            if (m_UserData.m_bEngInterrupt != m_OriginalData.m_bEngInterrupt)
            {
                m_pDrv->getCfg()->setVarValue("AramsEngInterrupt", 
                    &m_UserData.m_bEngInterrupt);

                if(m_pDrv->isDiagEnabled())
                {
                    std::string sMsg;
                    format(sMsg, "'AramsEngInterrupt' variable changed to '%u'", 
                        m_UserData.m_bEngInterrupt);
                    m_pDrv->onDiag("ARAMSC", sMsg.c_str());
                }

                m_OriginalData.m_bEngInterrupt = m_UserData.m_bEngInterrupt;
            }

            if (m_UserData.m_bEngRecovery != m_OriginalData.m_bEngRecovery)
            {
                m_pDrv->getCfg()->setVarValue("AramsEngRecovery", 
                    &m_UserData.m_bEngRecovery);

                if(m_pDrv->isDiagEnabled())
                {
                    std::string sMsg;
                    format(sMsg, "'AramsEngRecovery' variable changed to '%u'", 
                        m_UserData.m_bEngRecovery);
                    m_pDrv->onDiag("ARAMSC", sMsg.c_str());
                }

                m_OriginalData.m_bEngRecovery = m_UserData.m_bEngRecovery;
            }

            if (m_UserData.m_bPrdRecovery != m_OriginalData.m_bPrdRecovery)
            {
                m_pDrv->getCfg()->setVarValue("AramsPrdRecovery", 
                    &m_UserData.m_bPrdRecovery);

                if(m_pDrv->isDiagEnabled())
                {
                    std::string sMsg;
                    format(sMsg, "'AramsPrdRecovery' variable changed to '%u'", 
                        m_UserData.m_bPrdRecovery);
                    m_pDrv->onDiag("ARAMSC", sMsg.c_str());
                }

                m_OriginalData.m_bPrdRecovery = m_UserData.m_bPrdRecovery;
            }

            if (m_UserData.m_bSBRecovery != m_OriginalData.m_bSBRecovery)
            {
                m_pDrv->getCfg()->setVarValue("AramsSbyRecovery", 
                    &m_UserData.m_bSBRecovery);

                if(m_pDrv->isDiagEnabled())
                {
                    std::string sMsg;
                    format(sMsg, "'AramsSbyRecovery' variable changed to '%u'", 
                        m_UserData.m_bSBRecovery);
                    m_pDrv->onDiag("ARAMSC", sMsg.c_str());
                }

                m_OriginalData.m_bSBRecovery = m_UserData.m_bSBRecovery;
            }

            if (m_UserData.m_chPowerupState != m_OriginalData.m_chPowerupState)
            {
                m_pDrv->getCfg()->setVarValue("AramsPowerupState", 
                    &m_UserData.m_chPowerupState);

                if(m_pDrv->isDiagEnabled())
                {
                    std::string sMsg;
                    format(sMsg, "'AramsPowerupState' variable changed to '%u'", 
                        m_UserData.m_chPowerupState - 0x30);
                    m_pDrv->onDiag("ARAMSC", sMsg.c_str());
                }

                m_OriginalData.m_chPowerupState = m_UserData.m_chPowerupState;
            }

            if (m_UserData.m_bSubstateSelect != m_OriginalData.m_bSubstateSelect)
            {
                m_pDrv->getCfg()->setVarValue("AramsSubstateSelect", 
                    &m_UserData.m_bSubstateSelect);

                if(m_pDrv->isDiagEnabled())
                {
                    std::string sMsg;
                    format(sMsg, "'AramsSubstateSelect' variable changed to '%u'", 
                        m_UserData.m_bSubstateSelect);
                    m_pDrv->onDiag("ARAMSC", sMsg.c_str());
                }

                m_OriginalData.m_bSubstateSelect = m_UserData.m_bSubstateSelect;
            }
        }
        catch (CGEMErr& GErr) 
        {
            m_pDrv->onError("ARAMSC", GErr.what());
        }
    }

    return CPropertyPage::OnApply();
}