//-----------------------------------------------------------------------------
//
//  Workfile:       PropARAMSAccum.cpp
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        9/8/2005 (dd/mm/yyyy)
//
//  Author:         Armen Margaryan
//
//  Description:    ARAMS accumulators property dialog.
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           9/8/2005
//  Author:         Armen Margaryan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------

#include "stdafx.h"
#include "cgemK3.h"
#include "cgemK3Dlg.h"
#include "PropARAMSAccum.h"

#include "CfgEquip.h"
#include "ARAMSCtrlK3.h"


using namespace cgem;

IMPLEMENT_DYNAMIC(PropARAMSAccum, CPropertyPage)
PropARAMSAccum::PropARAMSAccum()
	: CPropertyPage(PropARAMSAccum::IDD)
    , m_uiProductiveTime(0)
    , m_uiEngineeringTime(0)
    , m_uiNonScheduledTime(0)
    , m_uiStandbyTime(0)
    , m_uiScheduledDowntime(0)
    , m_uiUnscheduledDowntime(0)
    , m_uiDTx100Time(0)
    , m_uiDTx200Time(0)
    , m_ui5300Time(0)
    , m_ui5400Time(0)
    , m_uiDTx600Time(0)
    , m_uiDTEvents(0)
    , m_uiInterruptionPrd(0)
    , m_uiEqInterruptions(0)
    , m_uiTotalFailures(0)
    , m_uiEqFailures(0)
{
    cgemK3Dlg* pMainDlg = dynamic_cast<cgemK3Dlg*>(AfxGetApp()->GetMainWnd());
    assert(pMainDlg != NULL);

    m_pDrv = pMainDlg->getGEM();

    memset(&m_OriginalData, 0, sizeof(PageData));
}

PropARAMSAccum::~PropARAMSAccum()
{
}

void PropARAMSAccum::DoDataExchange(CDataExchange* pDX)
{
    CPropertyPage::DoDataExchange(pDX);
    DDX_Text(pDX, IDC_EDIT_PRODUCTIVE_TIME, m_uiProductiveTime);
    DDX_Text(pDX, IDC_EDIT_ENGINEERING_TIME, m_uiEngineeringTime);
    DDX_Text(pDX, IDC_EDIT_NON_SCHEDULED_TIME, m_uiNonScheduledTime);
    DDX_Text(pDX, IDC_EDIT_STANDBY_TIME, m_uiStandbyTime);
    DDX_Text(pDX, IDC_EDIT_SCHEDULED_DOWNTIME, m_uiScheduledDowntime);
    DDX_Text(pDX, IDC_EDIT_UNSCHEDULED_DOWNTIME, m_uiUnscheduledDowntime);
    DDX_Text(pDX, IDC_EDIT_DTx100_TIME, m_uiDTx100Time);
    DDX_Text(pDX, IDC_EDIT_DTx200_TIME, m_uiDTx200Time);
    DDX_Text(pDX, IDC_EDIT_5300_TIME, m_ui5300Time);
    DDX_Text(pDX, IDC_EDIT_5400_TIME, m_ui5400Time);
    DDX_Text(pDX, IDC_EDIT_DTx600_TIME, m_uiDTx600Time);
    DDX_Text(pDX, IDC_EDIT_INTERRUPTION_PRD, m_uiInterruptionPrd);
    DDX_Text(pDX, IDC_EDIT_DT_EVENTS, m_uiDTEvents);
    DDX_Text(pDX, IDC_EDIT_EQ_INTERRUPTIONS, m_uiEqInterruptions);
    DDX_Text(pDX, IDC_EDIT_TOTAL_FAILURES, m_uiTotalFailures);
    DDX_Text(pDX, IDC_EDIT_EQ_FAILURES, m_uiEqFailures);
}


BEGIN_MESSAGE_MAP(PropARAMSAccum, CPropertyPage)
    ON_BN_CLICKED(IDC_BUTTON_RESET_ACCUM, OnButtonResetAccum)
    ON_EN_CHANGE(IDC_EDIT_PRODUCTIVE_TIME, OnEditProductiveTime)
    ON_EN_CHANGE(IDC_EDIT_ENGINEERING_TIME, OnEditEngineeringTime)
    ON_EN_CHANGE(IDC_EDIT_NON_SCHEDULED_TIME, OnEditNonScheduledTime)
    ON_EN_CHANGE(IDC_EDIT_STANDBY_TIME, OnEditStandbyTime)
    ON_EN_CHANGE(IDC_EDIT_SCHEDULED_DOWNTIME, OnEditScheduledDowntime)
    ON_EN_CHANGE(IDC_EDIT_UNSCHEDULED_DOWNTIME, OnEditUnscheduledDowntime)
    ON_EN_CHANGE(IDC_EDIT_DTx100_TIME, OnEditDTx100Time)
    ON_EN_CHANGE(IDC_EDIT_DTx200_TIME, OnEditDTx200Time)
    ON_EN_CHANGE(IDC_EDIT_5300_TIME, OnEdit5300Time)
    ON_EN_CHANGE(IDC_EDIT_5400_TIME, OnEdit5400Time)
    ON_EN_CHANGE(IDC_EDIT_DTx600_TIME, OnEditDTx600Time)
    ON_EN_CHANGE(IDC_EDIT_INTERRUPTION_PRD, OnEditInterruptionPrd)
    ON_EN_CHANGE(IDC_EDIT_DT_EVENTS, OnEditDtEvents)
    ON_EN_CHANGE(IDC_EDIT_EQ_INTERRUPTIONS, OnEditEqInterruptions)
    ON_EN_CHANGE(IDC_EDIT_TOTAL_FAILURES, OnEditTotalFailures)
    ON_EN_CHANGE(IDC_EDIT_EQ_FAILURES, OnEditEqFailures)
    ON_BN_CLICKED(IDC_BUTTON_UPDATE_ACCUMS, OnBnClickedButtonUpdateAccums)
END_MESSAGE_MAP()

BOOL PropARAMSAccum::OnInitDialog()
{
    CPropertyPage::OnInitDialog();

    initControls();
    UpdateData(FALSE);

    return TRUE;  // return TRUE unless you set the focus to a control
    // EXCEPTION: OCX Property Pages should return FALSE
}

void PropARAMSAccum::initControls()
{
    try
    {
        char szStrVal[512]; //buffer length should be enough 
                            //for any of ARAMS variable value.
        SECS_COUNT nCount = 0;
        //---------------------------------------------------------------------
        nCount = m_pDrv->getCfg()->getVarValue("AramsARAMSAccumReset", 
            szStrVal);
        szStrVal[nCount] = '\0';
        GetDlgItem(IDC_EDIT_ACCUM_RESET_TIME)->SetWindowText(szStrVal);

        //---------------------------------------------------------------------
        nCount = m_pDrv->getCfg()->getVarValue("AramsARAMSTimestamp", 
            szStrVal);
        szStrVal[nCount] = '\0';
        GetDlgItem(IDC_EDIT_LAST_STATE_CHANGE)->SetWindowText(szStrVal);

        //---------------------------------------------------------------------
        m_pDrv->getCfg()->getVarValue("AramsPrdTime", 
            &m_OriginalData.m_uiProductiveTime);
        m_uiProductiveTime = m_OriginalData.m_uiProductiveTime;

        //---------------------------------------------------------------------
        m_pDrv->getCfg()->getVarValue("AramsEngTime", 
            &m_OriginalData.m_uiEngineeringTime);
        m_uiEngineeringTime = m_OriginalData.m_uiEngineeringTime;

        //---------------------------------------------------------------------
        m_pDrv->getCfg()->getVarValue("AramsNSTime", 
            &m_OriginalData.m_uiNonScheduledTime);
        m_uiNonScheduledTime = m_OriginalData.m_uiNonScheduledTime;

        //---------------------------------------------------------------------
        m_pDrv->getCfg()->getVarValue("AramsSbyTime", 
            &m_OriginalData.m_uiStandbyTime);
        m_uiStandbyTime = m_OriginalData.m_uiStandbyTime;

        //---------------------------------------------------------------------
        m_pDrv->getCfg()->getVarValue("AramsSDTime", 
            &m_OriginalData.m_uiScheduledDowntime);
        m_uiScheduledDowntime = m_OriginalData.m_uiScheduledDowntime;

        //---------------------------------------------------------------------
        m_pDrv->getCfg()->getVarValue("AramsUDTime", 
            &m_OriginalData.m_uiUnscheduledDowntime);
        m_uiUnscheduledDowntime = m_OriginalData.m_uiUnscheduledDowntime;

        //---------------------------------------------------------------------
        m_pDrv->getCfg()->getVarValue("AramsUserMaintDelayDT", 
            &m_OriginalData.m_uiDTx100Time);
        m_uiDTx100Time = m_OriginalData.m_uiDTx100Time;

        //---------------------------------------------------------------------
        m_pDrv->getCfg()->getVarValue("AramsSuppMaintDelayDT", 
            &m_OriginalData.m_uiDTx200Time);
        m_uiDTx200Time = m_OriginalData.m_uiDTx200Time;

        //---------------------------------------------------------------------
        m_pDrv->getCfg()->getVarValue("AramsRepairTime", 
            &m_OriginalData.m_ui5300Time);
        m_ui5300Time = m_OriginalData.m_ui5300Time;

        //---------------------------------------------------------------------
        m_pDrv->getCfg()->getVarValue("AramsOutOfSpecInputDT", 
            &m_OriginalData.m_ui5400Time);
        m_ui5400Time = m_OriginalData.m_ui5400Time;

        //---------------------------------------------------------------------
        m_pDrv->getCfg()->getVarValue("AramsFacilitiesRelDT", 
            &m_OriginalData.m_uiDTx600Time);
        m_uiDTx600Time = m_OriginalData.m_uiDTx600Time;

        //---------------------------------------------------------------------
        m_pDrv->getCfg()->getVarValue("AramsInterruptionCtr", 
            &m_OriginalData.m_uiInterruptionPrd);
        m_uiInterruptionPrd = m_OriginalData.m_uiInterruptionPrd;

        //---------------------------------------------------------------------
        m_pDrv->getCfg()->getVarValue("AramsDTEventCtr", 
            &m_OriginalData.m_uiDTEvents);
        m_uiDTEvents = m_OriginalData.m_uiDTEvents;

        //---------------------------------------------------------------------
        m_pDrv->getCfg()->getVarValue("AramsEqRelInterruptionCtr", 
            &m_OriginalData.m_uiEqInterruptions);
        m_uiEqInterruptions = m_OriginalData.m_uiEqInterruptions;

        //---------------------------------------------------------------------
        m_pDrv->getCfg()->getVarValue("AramsFailureCtr", 
            &m_OriginalData.m_uiTotalFailures);
        m_uiTotalFailures = m_OriginalData.m_uiTotalFailures;

        //---------------------------------------------------------------------
        m_pDrv->getCfg()->getVarValue("AramsEqRelFailureCtr", 
            &m_OriginalData.m_uiEqFailures);
        m_uiEqFailures = m_OriginalData.m_uiEqFailures;
    }
    catch (CGEMErr& GErr) 
    {
        m_pDrv->onError("ARAMSA", GErr.what());
    }
}

void PropARAMSAccum::OnButtonResetAccum()
{
    int iRet = AfxMessageBox("Warning: All accumulators will be reset to 0."
        "\nThe previous values can not be restored!", MB_YESNO | MB_DEFBUTTON2);

    if(iRet == IDYES)
    {
        try
        {
            
            /*
            SECS_U4 uiVal = 0;
            m_pDrv->getCfg()->setVarValue("AramsPrdTime", &uiVal);
            m_pDrv->getCfg()->setVarValue("AramsEngTime", &uiVal);
            m_pDrv->getCfg()->setVarValue("AramsNSTime", &uiVal);
            m_pDrv->getCfg()->setVarValue("AramsSbyTime", &uiVal);
            m_pDrv->getCfg()->setVarValue("AramsSDTime", &uiVal);
            m_pDrv->getCfg()->setVarValue("AramsUDTime", &uiVal);
            m_pDrv->getCfg()->setVarValue("AramsUserMaintDelayDT", &uiVal);
            m_pDrv->getCfg()->setVarValue("AramsSuppMaintDelayDT", &uiVal);
            m_pDrv->getCfg()->setVarValue("AramsRepairTime", &uiVal); 
            m_pDrv->getCfg()->setVarValue("AramsOutOfSpecInputDT", &uiVal);
            m_pDrv->getCfg()->setVarValue("AramsFacilitiesRelDT", &uiVal);

            m_pDrv->getCfg()->setVarValue("AramsInterruptionCtr", &uiVal);
            m_pDrv->getCfg()->setVarValue("AramsDTEventCtr", &uiVal);
            m_pDrv->getCfg()->setVarValue("AramsEqRelInterruptionCtr", &uiVal);
            m_pDrv->getCfg()->setVarValue("AramsFailureCtr", &uiVal);
            m_pDrv->getCfg()->setVarValue("AramsEqRelFailureCtr", &uiVal); 
            
            char szTime[MAX_TIMESTAMP_STR + 1];
            SECS_COUNT nCount = m_pDrv->getCfg()->getVarValue("GemDateTime", 
                &szTime);
            szTime[nCount] = '\0';

            m_pDrv->getCfg()->setVarValue("AramsARAMSAccumReset", szTime, nCount);
            */
            m_pDrv->getARAMS()->resetAccumulators();

            initControls();
            UpdateData(FALSE);
        }
        catch (CGEMErr& GErr) 
        {
            m_pDrv->onError("ARAMSA", GErr.what());
        }
    }
}

void PropARAMSAccum::OnEditProductiveTime()
{
    SetModified(TRUE);
}

void PropARAMSAccum::OnEditEngineeringTime()
{
    SetModified(TRUE);
}

void PropARAMSAccum::OnEditNonScheduledTime()
{
    SetModified(TRUE);
}

void PropARAMSAccum::OnEditStandbyTime()
{
    SetModified(TRUE);
}

void PropARAMSAccum::OnEditScheduledDowntime()
{
    SetModified(TRUE);
}

void PropARAMSAccum::OnEditUnscheduledDowntime()
{
    SetModified(TRUE);
}

void PropARAMSAccum::OnEditDTx100Time()
{
    SetModified(TRUE);
}

void PropARAMSAccum::OnEditDTx200Time()
{
    SetModified(TRUE);
}

void PropARAMSAccum::OnEdit5300Time()
{
    SetModified(TRUE);
}

void PropARAMSAccum::OnEdit5400Time()
{
    SetModified(TRUE);
}

void PropARAMSAccum::OnEditDTx600Time()
{
    SetModified(TRUE);
}

void PropARAMSAccum::OnEditInterruptionPrd()
{
    SetModified(TRUE);
}

void PropARAMSAccum::OnEditDtEvents()
{
    SetModified(TRUE);
}

void PropARAMSAccum::OnEditEqInterruptions()
{
    SetModified(TRUE);
}

void PropARAMSAccum::OnEditTotalFailures()
{
    SetModified(TRUE);
}

void PropARAMSAccum::OnEditEqFailures()
{
    SetModified(TRUE);
}

BOOL PropARAMSAccum::OnApply()
{
    CWnd* pWin = GetParent();
    CWnd* pButton =  pWin->GetDlgItem(ID_APPLY_NOW);
    ASSERT(pButton);

    if (pButton->IsWindowEnabled())
    {
        UpdateData(TRUE);
        try
        {
            if(m_uiProductiveTime != m_OriginalData.m_uiProductiveTime)
            {
                m_pDrv->getCfg()->setVarValue("AramsPrdTime", 
                    &m_uiProductiveTime);

                if(m_pDrv->isDiagEnabled())
                {
                    std::string sMsg;
                    format(sMsg, "'AramsPrdTime' variable changed to '%u'", 
                        m_uiProductiveTime);
                    m_pDrv->onDiag("ARAMSA", sMsg.c_str());
                }
                m_OriginalData.m_uiProductiveTime = m_uiProductiveTime;
            }
            if(m_uiEngineeringTime != m_OriginalData.m_uiEngineeringTime)
            {
                m_pDrv->getCfg()->setVarValue("AramsEngTime", 
                    &m_uiEngineeringTime);

                if(m_pDrv->isDiagEnabled())
                {
                    std::string sMsg;
                    format(sMsg, "'AramsEngTime' variable changed to '%u'", 
                        m_uiEngineeringTime);
                    m_pDrv->onDiag("ARAMSA", sMsg.c_str());
                }
                m_OriginalData.m_uiEngineeringTime = m_uiEngineeringTime;
            }
            if(m_uiNonScheduledTime != m_OriginalData.m_uiNonScheduledTime)
            {
                m_pDrv->getCfg()->setVarValue("AramsNSTime", 
                    &m_uiNonScheduledTime);

                if(m_pDrv->isDiagEnabled())
                {
                    std::string sMsg;
                    format(sMsg, "'AramsNSTime' variable changed to '%u'", 
                        m_uiNonScheduledTime);
                    m_pDrv->onDiag("ARAMSA", sMsg.c_str());
                }
                m_OriginalData.m_uiNonScheduledTime = m_uiNonScheduledTime;
            }
            if(m_uiStandbyTime != m_OriginalData.m_uiStandbyTime)
            {
                m_pDrv->getCfg()->setVarValue("AramsSbyTime", 
                    &m_uiStandbyTime);

                if(m_pDrv->isDiagEnabled())
                {
                    std::string sMsg;
                    format(sMsg, "'AramsSbyTime' variable changed to '%u'", 
                        m_uiStandbyTime);
                    m_pDrv->onDiag("ARAMSA", sMsg.c_str());
                }
                m_OriginalData.m_uiStandbyTime = m_uiStandbyTime;
            }
            if(m_uiScheduledDowntime != m_OriginalData.m_uiScheduledDowntime)
            {
                m_pDrv->getCfg()->setVarValue("AramsSDTime", 
                    &m_uiScheduledDowntime);
                
                if(m_pDrv->isDiagEnabled())
                {
                    std::string sMsg;
                    format(sMsg, "'AramsSDTime' variable changed to '%u'", 
                        m_uiScheduledDowntime);
                    m_pDrv->onDiag("ARAMSA", sMsg.c_str());
                }
                m_OriginalData.m_uiScheduledDowntime = m_uiScheduledDowntime;
            }
            if(m_uiUnscheduledDowntime != m_OriginalData.m_uiUnscheduledDowntime)
            {
                m_pDrv->getCfg()->setVarValue("AramsUDTime", 
                    &m_uiUnscheduledDowntime);

                if(m_pDrv->isDiagEnabled())
                {
                    std::string sMsg;
                    format(sMsg, "'AramsUDTime' variable changed to '%u'", 
                        m_uiUnscheduledDowntime);
                    m_pDrv->onDiag("ARAMSA", sMsg.c_str());
                }
                m_OriginalData.m_uiUnscheduledDowntime = m_uiUnscheduledDowntime;
            }
            if(m_uiDTx100Time != m_OriginalData.m_uiDTx100Time)
            {
                m_pDrv->getCfg()->setVarValue("AramsUserMaintDelayDT", 
                    &m_uiDTx100Time);

                if(m_pDrv->isDiagEnabled())
                {
                    std::string sMsg;
                    format(sMsg, "'AramsUserMaintDelayDT' variable changed to '%u'", 
                        m_uiDTx100Time);
                    m_pDrv->onDiag("ARAMSA", sMsg.c_str());
                }
                m_OriginalData.m_uiDTx100Time = m_uiDTx100Time;
            }
            if(m_uiDTx200Time != m_OriginalData.m_uiDTx200Time)
            {
                m_pDrv->getCfg()->setVarValue("AramsSuppMaintDelayDT", 
                    &m_uiDTx200Time);

                if(m_pDrv->isDiagEnabled())
                {
                    std::string sMsg;
                    format(sMsg, "'AramsSuppMaintDelayDT' variable changed to '%u'", 
                        m_uiDTx200Time);
                    m_pDrv->onDiag("ARAMSA", sMsg.c_str());
                }
                m_OriginalData.m_uiDTx200Time = m_uiDTx200Time;
            }
            if(m_ui5300Time != m_OriginalData.m_ui5300Time)
            {
                m_pDrv->getCfg()->setVarValue("AramsRepairTime", 
                    &m_ui5300Time);

                if(m_pDrv->isDiagEnabled())
                {
                    std::string sMsg;
                    format(sMsg, "'AramsRepairTime' variable changed to '%u'", 
                        m_ui5300Time);
                    m_pDrv->onDiag("ARAMSA", sMsg.c_str());
                }
                m_OriginalData.m_ui5300Time = m_ui5300Time;
            }
            if(m_ui5400Time != m_OriginalData.m_ui5400Time)
            {
                m_pDrv->getCfg()->setVarValue("AramsOutOfSpecInputDT", 
                    &m_ui5400Time);

                if(m_pDrv->isDiagEnabled())
                {
                    std::string sMsg;
                    format(sMsg, "'AramsOutOfSpecInputDT' variable changed to '%u'", 
                        m_ui5400Time);
                    m_pDrv->onDiag("ARAMSA", sMsg.c_str());
                }
                m_OriginalData.m_ui5400Time = m_ui5400Time;
            }
            if(m_uiDTx600Time != m_OriginalData.m_uiDTx600Time)
            {
                m_pDrv->getCfg()->setVarValue("AramsFacilitiesRelDT", 
                    &m_uiDTx600Time);

                if(m_pDrv->isDiagEnabled())
                {
                    std::string sMsg;
                    format(sMsg, "'AramsFacilitiesRelDT' variable changed to '%u'", 
                        m_uiDTx600Time);
                    m_pDrv->onDiag("ARAMSA", sMsg.c_str());
                }
                m_OriginalData.m_uiDTx600Time = m_uiDTx600Time;
            }
            if(m_uiInterruptionPrd != m_OriginalData.m_uiInterruptionPrd)
            {
                m_pDrv->getCfg()->setVarValue("AramsInterruptionCtr", 
                    &m_uiInterruptionPrd);

                if(m_pDrv->isDiagEnabled())
                {
                    std::string sMsg;
                    format(sMsg, "'AramsInterruptionCtr' variable changed to '%u'", 
                        m_uiInterruptionPrd);
                    m_pDrv->onDiag("ARAMSA", sMsg.c_str());
                }
                m_OriginalData.m_uiInterruptionPrd = m_uiInterruptionPrd;
            }
            if(m_uiDTEvents != m_OriginalData.m_uiDTEvents)
            {
                m_pDrv->getCfg()->setVarValue("AramsDTEventCtr", 
                    &m_uiDTEvents);

                if(m_pDrv->isDiagEnabled())
                {
                    std::string sMsg;
                    format(sMsg, "'AramsDTEventCtr' variable changed to '%u'", 
                        m_uiDTEvents);
                    m_pDrv->onDiag("ARAMSA", sMsg.c_str());
                }
                m_OriginalData.m_uiDTEvents = m_uiDTEvents;
            }
            if(m_uiEqInterruptions != m_OriginalData.m_uiEqInterruptions)
            {
                m_pDrv->getCfg()->setVarValue("AramsEqRelInterruptionCtr", 
                    &m_uiEqInterruptions);

                if(m_pDrv->isDiagEnabled())
                {
                    std::string sMsg;
                    format(sMsg, "'AramsEqRelInterruptionCtr' variable changed to '%u'", 
                        m_uiEqInterruptions);
                    m_pDrv->onDiag("ARAMSA", sMsg.c_str());
                }
                m_OriginalData.m_uiEqInterruptions = m_uiEqInterruptions;
            }
            if(m_uiTotalFailures != m_OriginalData.m_uiTotalFailures)
            {
                m_pDrv->getCfg()->setVarValue("AramsFailureCtr", 
                    &m_uiTotalFailures);

                if(m_pDrv->isDiagEnabled())
                {
                    std::string sMsg;
                    format(sMsg, "'AramsFailureCtr' variable changed to '%u'", 
                        m_uiTotalFailures);
                    m_pDrv->onDiag("ARAMSA", sMsg.c_str());
                }
                m_OriginalData.m_uiTotalFailures = m_uiTotalFailures;
            }
            if(m_uiEqFailures != m_OriginalData.m_uiEqFailures)
            {
                m_pDrv->getCfg()->setVarValue("AramsEqRelFailureCtr", 
                    &m_uiEqFailures);

                if(m_pDrv->isDiagEnabled())
                {
                    std::string sMsg;
                    format(sMsg, "'AramsEqRelFailureCtr' variable changed to '%u'", 
                        m_uiEqFailures);
                    m_pDrv->onDiag("ARAMSA", sMsg.c_str());
                }
                m_OriginalData.m_uiEqFailures = m_uiEqFailures;
            }
        }
        catch (CGEMErr& GErr) 
        {
            m_pDrv->onError("ARAMSA", GErr.what());
        }
    }

    return CPropertyPage::OnApply();
}

void PropARAMSAccum::OnBnClickedButtonUpdateAccums()
{
    initControls();
    UpdateData(FALSE);
}
