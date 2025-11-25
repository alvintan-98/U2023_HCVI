//-----------------------------------------------------------------------------
//
//  Workfile:       PropOtherDlg.cpp
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        24/7/2005 (dd/mm/yyyy)
//
//  Author:         Armen Margaryan
//
//  Description:    GEM other settings dialog.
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
#include "PropOtherDlg.h"

#include "CfgEquip.h"

using namespace cgem;

IMPLEMENT_DYNAMIC(PropOtherDlg, CPropertyPage)
PropOtherDlg::PropOtherDlg()
	: CPropertyPage(PropOtherDlg::IDD)
    , m_bWBitS5(FALSE)
    , m_bWBitS6(FALSE)
    , m_bEvtAnnot(FALSE)
    , m_bOverwriteSpool(FALSE)
    , m_uiMaxSpoolTransmit(0)
    , m_iUseSpool(0)
    , m_iDateTime12Byte(0)
{
    cgemK3Dlg* pMainDlg = dynamic_cast<cgemK3Dlg*>(AfxGetApp()->GetMainWnd());
    assert(pMainDlg != NULL);

    m_pDrv = pMainDlg->getGEM();

    memset(&m_OriginalData, 0, sizeof(PageData));
    memset(&m_UserData, 0, sizeof(PageData));
}

PropOtherDlg::~PropOtherDlg()
{
}

void PropOtherDlg::DoDataExchange(CDataExchange* pDX)
{
    CPropertyPage::DoDataExchange(pDX);
    DDX_Check(pDX, IDC_CHECK_ALARM_WBIT, m_bWBitS5);
    DDX_Check(pDX, IDC_CHECK_EVT_WBIT, m_bWBitS6);
    DDX_Check(pDX, IDC_CHECK_EVT_ANNOTATED, m_bEvtAnnot);
    DDX_Check(pDX, IDC_CHECK_OVERWRITE_SPOOL, m_bOverwriteSpool);
    DDX_Text(pDX, IDC_EDIT_MAX_SPOOL_TRANSMIT, m_uiMaxSpoolTransmit);
    DDV_MinMaxUInt(pDX, m_uiMaxSpoolTransmit, 0, 65535);
    DDX_Radio(pDX, IDC_RADIO_USE_SPOOL, m_iUseSpool);
    DDX_Radio(pDX, IDC_RADIO_DT12, m_iDateTime12Byte);
}


BEGIN_MESSAGE_MAP(PropOtherDlg, CPropertyPage)
    ON_BN_CLICKED(IDC_RADIO_USE_SPOOL, OnBnClickedRadioUseSpool)
    ON_BN_CLICKED(IDC_RADIO_DISABLE_SPOOL, OnBnClickedRadioDisableSpool)
    ON_EN_CHANGE(IDC_EDIT_MAX_SPOOL_TRANSMIT, OnEnChangeEditMaxSpoolTransmit)
    ON_BN_CLICKED(IDC_CHECK_OVERWRITE_SPOOL, OnBnClickedCheckOverwriteSpool)
    ON_BN_CLICKED(IDC_CHECK_EVT_WBIT, OnBnClickedCheckEvtWbit)
    ON_BN_CLICKED(IDC_CHECK_EVT_ANNOTATED, OnBnClickedCheckEvtAnnotated)
    ON_BN_CLICKED(IDC_CHECK_ALARM_WBIT, OnBnClickedCheckAlarmWbit)
    ON_BN_CLICKED(IDC_RADIO_DT12, OnBnClickedRadioDt12)
    ON_BN_CLICKED(IDC_RADIO_DT16, OnBnClickedRadioDt16)
END_MESSAGE_MAP()


BOOL PropOtherDlg::OnInitDialog()
{
    CPropertyPage::OnInitDialog();

    initControls();
    UpdateData(FALSE);

    return TRUE;  // return TRUE unless you set the focus to a control
    // EXCEPTION: OCX Property Pages should return FALSE
}

void PropOtherDlg::initControls()
{
    try
    {
        //---------------------------------------------------------------------
        m_pDrv->getCfg()->getVarValue("GemConfigSpool", 
            &m_OriginalData.m_bConfigSpool);

        if (m_OriginalData.m_bConfigSpool)
        {
            m_iUseSpool = 0;
        }
        else
        {
            m_iUseSpool = 1;
        }

        //---------------------------------------------------------------------
        m_pDrv->getCfg()->getVarValue("GemMaxSpoolTransmit", 
            &m_OriginalData.m_uiMaxSpoolTransmit);

        m_uiMaxSpoolTransmit = m_OriginalData.m_uiMaxSpoolTransmit;

        //---------------------------------------------------------------------
        m_pDrv->getCfg()->getVarValue("GemOverwriteSpool", 
            &m_OriginalData.m_bOverWriteSpool);

        m_bOverwriteSpool = m_OriginalData.m_bOverWriteSpool;

        //---------------------------------------------------------------------
        m_pDrv->getCfg()->getVarValue("GemWBitS6", 
            &m_OriginalData.m_bWBitS6);

        m_bWBitS6 = m_OriginalData.m_bWBitS6;

        //---------------------------------------------------------------------
        m_pDrv->getCfg()->getVarValue("GemReportType", 
            &m_OriginalData.m_bEvtAnnot);

        m_bEvtAnnot = m_OriginalData.m_bEvtAnnot;


        //---------------------------------------------------------------------
        m_pDrv->getCfg()->getVarValue("GemWBitS5", 
            &m_OriginalData.m_bWBitS5);

        m_bWBitS5 = m_OriginalData.m_bWBitS5;

        //---------------------------------------------------------------------
        m_pDrv->getCfg()->getVarValue("GemTimeFormat", 
            &m_OriginalData.m_bDateTime12Byte);

        if (m_OriginalData.m_bDateTime12Byte == 0)
        {
            m_iDateTime12Byte = 0;
        }
        else
        {
            m_iDateTime12Byte = 1;
        }

        m_UserData = m_OriginalData;
    }
    catch (CGEMErr& GErr) 
    {
        m_pDrv->onError("PROPO", GErr.what());
    }
}

void PropOtherDlg::OnBnClickedRadioUseSpool()
{
    UpdateData(TRUE);
    if(m_iUseSpool == 0 &&
       m_UserData.m_bConfigSpool != TRUE)
    {
        m_UserData.m_bConfigSpool = TRUE;
        SetModified(TRUE);
    }
}

void PropOtherDlg::OnBnClickedRadioDisableSpool()
{
    UpdateData(TRUE);
    if(m_iUseSpool == 1 &&
       m_UserData.m_bConfigSpool != FALSE)
    {
        m_UserData.m_bConfigSpool = FALSE;
        SetModified(TRUE);
    }
}

void PropOtherDlg::OnEnChangeEditMaxSpoolTransmit()
{
    SetModified(TRUE);	
}

void PropOtherDlg::OnBnClickedCheckOverwriteSpool()
{
    UpdateData(TRUE);

    m_UserData.m_bOverWriteSpool = m_bOverwriteSpool;
    SetModified(TRUE);
}

void PropOtherDlg::OnBnClickedCheckEvtWbit()
{
    UpdateData(TRUE);

    m_UserData.m_bWBitS6 = m_bWBitS6;
    SetModified(TRUE);	
}

void PropOtherDlg::OnBnClickedCheckEvtAnnotated()
{
    UpdateData(TRUE);

    m_UserData.m_bEvtAnnot = m_bEvtAnnot;
    SetModified(TRUE);		
}

void PropOtherDlg::OnBnClickedCheckAlarmWbit()
{
    UpdateData(TRUE);

    m_UserData.m_bWBitS5 = m_bWBitS5;
    SetModified(TRUE);	
}

void PropOtherDlg::OnBnClickedRadioDt12()
{
    UpdateData(TRUE);
    if(m_iDateTime12Byte == 0 &&
       m_UserData.m_bDateTime12Byte != FALSE)
    {
        m_UserData.m_bDateTime12Byte = FALSE;
        SetModified(TRUE);
    }
}

void PropOtherDlg::OnBnClickedRadioDt16()
{
    UpdateData(TRUE);
    if(m_iDateTime12Byte == 1 &&
       m_UserData.m_bDateTime12Byte != TRUE)
    {
        m_UserData.m_bDateTime12Byte = TRUE;
        SetModified(TRUE);
    }
}

BOOL PropOtherDlg::OnApply() 
{
    CWnd* pWin = GetParent();
    CWnd* pButton =  pWin->GetDlgItem(ID_APPLY_NOW);
    ASSERT(pButton);

    if (pButton->IsWindowEnabled())
    {
        UpdateData(TRUE);
        m_UserData.m_uiMaxSpoolTransmit = m_uiMaxSpoolTransmit;

        try
        {
            if (m_UserData.m_bConfigSpool != m_OriginalData.m_bConfigSpool)
            {
                m_pDrv->getCfg()->setVarValue("GemConfigSpool", 
                    &m_UserData.m_bConfigSpool);

                if(m_pDrv->isDiagEnabled())
                {
                    std::string sMsg;
                    format(sMsg, "'GemConfigSpool' variable changed to '%u'", 
                        m_UserData.m_bConfigSpool);
                    m_pDrv->onDiag("PROPO", sMsg.c_str());
                }

                m_OriginalData.m_bConfigSpool = m_UserData.m_bConfigSpool;
            }

            if (m_UserData.m_uiMaxSpoolTransmit != m_OriginalData.m_uiMaxSpoolTransmit)
            {
                m_pDrv->getCfg()->setVarValue("GemMaxSpoolTransmit", 
                    &m_UserData.m_uiMaxSpoolTransmit);

                if(m_pDrv->isDiagEnabled())
                {
                    std::string sMsg;
                    format(sMsg, "'GemMaxSpoolTransmit' variable changed to '%u'", 
                        m_UserData.m_uiMaxSpoolTransmit);
                    m_pDrv->onDiag("PROPO", sMsg.c_str());
                }

                m_OriginalData.m_uiMaxSpoolTransmit = m_UserData.m_uiMaxSpoolTransmit;
            }

            if (m_UserData.m_bOverWriteSpool != m_OriginalData.m_bOverWriteSpool)
            {
                m_pDrv->getCfg()->setVarValue("GemOverwriteSpool", 
                    &m_UserData.m_bOverWriteSpool);

                if(m_pDrv->isDiagEnabled())
                {
                    std::string sMsg;
                    format(sMsg, "'GemOverwriteSpool' variable changed to '%u'", 
                        m_UserData.m_bOverWriteSpool);
                    m_pDrv->onDiag("PROPO", sMsg.c_str());
                }

                m_OriginalData.m_bOverWriteSpool = m_UserData.m_bOverWriteSpool;
            }

            if (m_UserData.m_bWBitS6 != m_OriginalData.m_bWBitS6)
            {
                m_pDrv->getCfg()->setVarValue("GemWBitS6", 
                    &m_UserData.m_bWBitS6);
                
                if(m_pDrv->isDiagEnabled())
                {
                    std::string sMsg;
                    format(sMsg, "'GemWBitS6' variable changed to '%u'", 
                        m_UserData.m_bWBitS6);
                    m_pDrv->onDiag("PROPO", sMsg.c_str());
                }

                m_OriginalData.m_bWBitS6 = m_UserData.m_bWBitS6;
            }

            if (m_UserData.m_bEvtAnnot != m_OriginalData.m_bEvtAnnot)
            {
                m_pDrv->getCfg()->setVarValue("GemReportType", 
                    &m_UserData.m_bEvtAnnot);
                
                if(m_pDrv->isDiagEnabled())
                {
                    std::string sMsg;
                    format(sMsg, "'GemReportType' variable changed to '%u'", 
                        m_UserData.m_bEvtAnnot);
                    m_pDrv->onDiag("PROPO", sMsg.c_str());
                }

                m_OriginalData.m_bEvtAnnot = m_UserData.m_bEvtAnnot;
            }

            if (m_UserData.m_bWBitS5 != m_OriginalData.m_bWBitS5)
            {
                m_pDrv->getCfg()->setVarValue("GemWBitS5", 
                    &m_UserData.m_bWBitS5);

                if(m_pDrv->isDiagEnabled())
                {
                    std::string sMsg;
                    format(sMsg, "'GemWBitS5' variable changed to '%u'", 
                        m_UserData.m_bWBitS5);
                    m_pDrv->onDiag("PROPO", sMsg.c_str());
                }

                m_OriginalData.m_bWBitS5 = m_UserData.m_bWBitS5;
            }

            if (m_UserData.m_bDateTime12Byte != m_OriginalData.m_bDateTime12Byte)
            {
                m_pDrv->getCfg()->setVarValue("GemTimeFormat", 
                    &m_UserData.m_bDateTime12Byte);

                if(m_pDrv->isDiagEnabled())
                {
                    std::string sMsg;
                    format(sMsg, "'GemTimeFormat' variable changed to '%u'", 
                        m_UserData.m_bDateTime12Byte);
                    m_pDrv->onDiag("PROPO", sMsg.c_str());
                }

                m_OriginalData.m_bDateTime12Byte = m_UserData.m_bDateTime12Byte;
            }
        }
        catch (CGEMErr& GErr) 
        {
            m_pDrv->onError("PROPO", GErr.what());
        }
    }

    return CPropertyPage::OnApply();
}