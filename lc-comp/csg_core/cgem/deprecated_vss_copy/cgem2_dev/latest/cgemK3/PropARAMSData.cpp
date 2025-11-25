//-----------------------------------------------------------------------------
//
//  Workfile:       PropARAMSData.cpp
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        9/8/2005 (dd/mm/yyyy)
//
//  Author:         Armen Margaryan
//
//  Description:    ARAMS data property page.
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
#include "PropARAMSData.h"

#include "CfgEquip.h"

using namespace cgem;

IMPLEMENT_DYNAMIC(PropARAMSData, CPropertyPage)
PropARAMSData::PropARAMSData()
	: CPropertyPage(PropARAMSData::IDD)
{
    cgemK3Dlg* pMainDlg = dynamic_cast<cgemK3Dlg*>(AfxGetApp()->GetMainWnd());
    assert(pMainDlg != NULL);

    m_pDrv = pMainDlg->getGEM();
}

PropARAMSData::~PropARAMSData()
{
}

void PropARAMSData::DoDataExchange(CDataExchange* pDX)
{
	CPropertyPage::DoDataExchange(pDX);
}


BEGIN_MESSAGE_MAP(PropARAMSData, CPropertyPage)
    ON_EN_CHANGE(IDC_EDIT_EQUIPMENT_NAME, OnEnChangeEditEquipmentName)
END_MESSAGE_MAP()


// PropARAMSData message handlers

BOOL PropARAMSData::OnInitDialog()
{
    CPropertyPage::OnInitDialog();

    initControls();

    UpdateData(FALSE);

    return TRUE;  // return TRUE unless you set the focus to a control
    // EXCEPTION: OCX Property Pages should return FALSE
}

void PropARAMSData::initControls()
{
    try
    {
        char szStrVal[512]; //buffer length should be enough 
                            //for any of ARAMS variable value.
        SECS_U4 uiVal;
        SECS_COUNT nCount = 0;
        //---------------------------------------------------------------------
        nCount = m_pDrv->getCfg()->getVarValue("AramsARAMSState", 
            szStrVal);
        szStrVal[nCount] = '\0';
        GetDlgItem(IDC_EDIT_ARAMS_STATE)->SetWindowText(szStrVal);

        //---------------------------------------------------------------------
        nCount = m_pDrv->getCfg()->getVarValue("AramsARAMSInfo", 
            szStrVal);
        szStrVal[nCount] = '\0';
        GetDlgItem(IDC_EDIT_ARAMS_INFO)->SetWindowText(szStrVal);

        //---------------------------------------------------------------------
        nCount = m_pDrv->getCfg()->getVarValue("AramsPrevARAMSState", 
            szStrVal);
        szStrVal[nCount] = '\0';
        GetDlgItem(IDC_EDIT_ARAMS_PREV_STATE)->SetWindowText(szStrVal);

        //---------------------------------------------------------------------
        nCount = m_pDrv->getCfg()->getVarValue("AramsARAMSText", 
            szStrVal);
        szStrVal[nCount] = '\0';
        GetDlgItem(IDC_EDIT_ARAMS_TEXT)->SetWindowText(szStrVal);

        //---------------------------------------------------------------------
        m_pDrv->getCfg()->getVarValue("AramsSymptomID", 
            &uiVal);
        sprintf(szStrVal, "%u", uiVal);
        GetDlgItem(IDC_EDIT_SYMPTOM_ID)->SetWindowText(szStrVal);

        //---------------------------------------------------------------------
        nCount = m_pDrv->getCfg()->getVarValue("AramsSymptomText", 
            szStrVal);
        szStrVal[nCount] = '\0';
        GetDlgItem(IDC_EDIT_SYMPTOM_TEXT)->SetWindowText(szStrVal);

        //---------------------------------------------------------------------
        m_pDrv->getCfg()->getVarValue("AramsDowntimeAlarm", 
            &uiVal);
        sprintf(szStrVal, "%u", uiVal);
        GetDlgItem(IDC_EDIT_DOWNTIME_ALARM)->SetWindowText(szStrVal);

        //---------------------------------------------------------------------
        nCount = m_pDrv->getCfg()->getVarValue("AramsDowntimeAlarmText", 
            szStrVal);
        szStrVal[nCount] = '\0';
        GetDlgItem(IDC_EDIT_DOWNTIME_ALARM_TEXT)->SetWindowText(szStrVal);

        //---------------------------------------------------------------------
        nCount = m_pDrv->getCfg()->getVarValue("AramsDowntimeAlarmText", 
            szStrVal);
        szStrVal[nCount] = '\0';
        GetDlgItem(IDC_EDIT_DOWNTIME_ALARM_TEXT)->SetWindowText(szStrVal);

        //---------------------------------------------------------------------
        nCount = m_pDrv->getCfg()->getVarValue("AramsDowntimeData", 
            szStrVal);
        szStrVal[nCount] = '\0';
        GetDlgItem(IDC_EDIT_DOWNTIME_DATA)->SetWindowText(szStrVal);

        //---------------------------------------------------------------------
        nCount = m_pDrv->getCfg()->getVarValue("AramsLastPowerdown", 
            szStrVal);
        szStrVal[nCount] = '\0';
        GetDlgItem(IDC_EDIT_LAST_POWERDOWN)->SetWindowText(szStrVal);

        //---------------------------------------------------------------------
        nCount = m_pDrv->getCfg()->getVarValue("AramsPowerdownTime", 
            szStrVal);
        szStrVal[nCount] = '\0';
        GetDlgItem(IDC_EDIT_POWERDOWN_TIME)->SetWindowText(szStrVal);

        //---------------------------------------------------------------------
        m_pDrv->getCfg()->getVarValue("AramsCycleCtr", 
            &uiVal);
        sprintf(szStrVal, "%u", uiVal);
        GetDlgItem(IDC_EDIT_CYCLE_CTR)->SetWindowText(szStrVal);

        //---------------------------------------------------------------------
        nCount = m_pDrv->getCfg()->getVarValue("AramsPrdState", 
            szStrVal);
        szStrVal[nCount] = '\0';
        GetDlgItem(IDC_EDIT_PRODUCTIVE_STATE)->SetWindowText(szStrVal);

        //---------------------------------------------------------------------
        nCount = m_pDrv->getCfg()->getVarValue("AramsEqpModel", 
            szStrVal);
        szStrVal[nCount] = '\0';
        GetDlgItem(IDC_EDIT_EQUIPMENT_MODEL)->SetWindowText(szStrVal);

        //---------------------------------------------------------------------
        nCount = m_pDrv->getCfg()->getVarValue("AramsEqpSerialNum", 
            szStrVal);
        szStrVal[nCount] = '\0';
        GetDlgItem(IDC_EDIT_EQUIPMENT_SERIAL_NUM)->SetWindowText(szStrVal);

        //---------------------------------------------------------------------
        nCount = m_pDrv->getCfg()->getVarValue("AramsEqpName", 
            szStrVal);
        szStrVal[nCount] = '\0';
        GetDlgItem(IDC_EDIT_EQUIPMENT_NAME)->SetWindowText(szStrVal);

        m_sEquipName = szStrVal;
    }
    catch (CGEMErr& GErr) 
    {
        m_pDrv->onError("ARAMSD", GErr.what());
    }
}


void PropARAMSData::OnEnChangeEditEquipmentName()
{
    SetModified(TRUE);
}

BOOL PropARAMSData::OnApply()
{
    CWnd* pWin = GetParent();
    CWnd* pButton =  pWin->GetDlgItem(ID_APPLY_NOW);
    ASSERT(pButton);

    if (pButton->IsWindowEnabled())
    {
        UpdateData(TRUE);

        CString sEquipName;
        GetDlgItem(IDC_EDIT_EQUIPMENT_NAME)->GetWindowText(sEquipName);

        try
        {
            if (m_sEquipName != sEquipName)
            {
                m_pDrv->getCfg()->setVarValue("AramsEqpName", 
                    sEquipName.GetBufferSetLength(sEquipName.GetLength() + 1),
                    sEquipName.GetLength());
                
                if(m_pDrv->isDiagEnabled())
                {
                    std::string sMsg;
                    format(sMsg, "'AramsEqpName' variable changed to '%s'", 
                        sEquipName);
                    m_pDrv->onDiag("ARAMSD", sMsg.c_str());
                }

                m_sEquipName = sEquipName;
            }
        }
        catch (CGEMErr& GErr) 
        {
            m_pDrv->onError("ARAMSD", GErr.what());
        }
    }

    return CPropertyPage::OnApply();
}