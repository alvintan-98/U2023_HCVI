//-----------------------------------------------------------------------------
//
//  Workfile:       SheetARAMSDlg.cpp
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        20/4/2006 (dd/mm/yyyy)
//
//  Author:         Armen Margaryan
//
//  Description:    ARAMS property sheet.
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           20/4/2006
//  Author:         Armen Margaryan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------

#include "wxprec.h"
#include "SheetARAMSDlg.h"
#include "cgemGUIid.h"
#include "cgemGUIFrm.h"
#include "ARAMSCtrlTSEM.h"
#include "SheetOpt.h"

#include <wx/listctrl.h>
#include "wx/sysopt.h"
#include "wx/notebook.h"

#include "CfgEquip.h"

using namespace cgem;
using namespace amcl::mt;

namespace
{
};

int SheetARAMSDlg::m_iCurPage = 0;

IMPLEMENT_CLASS(SheetARAMSDlg, wxDialog)
BEGIN_EVENT_TABLE(SheetARAMSDlg, wxDialog)
    EVT_BUTTON(wxID_OK, SheetARAMSDlg::onOK)

	//PropARAMSAccum
    EVT_BUTTON(ID_BUTTON_RESET_ACCUM, SheetARAMSDlg::onResetAccum)
    EVT_BUTTON(ID_BUTTON_UPDATE_ACCUM, SheetARAMSDlg::onUpdateAccum)
    
	//PropARAMSMeas
	EVT_BUTTON(ID_BUTTON_UPDATE_RAM, SheetARAMSDlg::onUpdateRAMMeas)

	//PropARAMSConf
	EVT_RADIOBUTTON(ID_RB_ENG_INT_DIS, SheetARAMSDlg::onButtonENGIntDis)
	EVT_RADIOBUTTON(ID_RB_ENG_INT_ENA, SheetARAMSDlg::onButtonENGIntEna)

	EVT_RADIOBUTTON(ID_RB_ENG_REC_DIS, SheetARAMSDlg::onButtonENGRecDis)
	EVT_RADIOBUTTON(ID_RB_ENG_REC_ENA, SheetARAMSDlg::onButtonENGRecEna)

	EVT_RADIOBUTTON(ID_RB_PRD_REC_DIS, SheetARAMSDlg::onButtonPRDRecDis)
	EVT_RADIOBUTTON(ID_RB_PRD_REC_ENA, SheetARAMSDlg::onButtonPRDRecEna)

	EVT_RADIOBUTTON(ID_RB_SBY_REC_DIS, SheetARAMSDlg::onButtonSBYRecDis)
	EVT_RADIOBUTTON(ID_RB_SBY_REC_ENA, SheetARAMSDlg::onButtonSBYRecEna)

	EVT_RADIOBUTTON(ID_RB_POWERUP_SBY, SheetARAMSDlg::onButtonPowerupSBY)
	EVT_RADIOBUTTON(ID_RB_POWERUP_UDT, SheetARAMSDlg::onButtonPowerupUDT)

	EVT_RADIOBUTTON(ID_RB_SUBST_SEL_DIS, SheetARAMSDlg::onButtonSubstSelDis)
	EVT_RADIOBUTTON(ID_RB_SUBST_SEL_ENA, SheetARAMSDlg::onButtonSubstSelEna)
END_EVENT_TABLE()

SheetARAMSDlg::SheetARAMSDlg(cgemGUIFrm* parent)
    : wxDialog(parent, wxID_ANY, wxString(_T("cgemGUI ARAMS info")),
           wxDefaultPosition, wxDefaultSize, 
           wxDEFAULT_DIALOG_STYLE)
    , m_pParent(parent)
    , m_pDrv(parent->getGEM())
{
    memset(&m_OriginalData, 0, sizeof(m_OriginalData));
    memset(&m_UserData, 0, sizeof(m_UserData));

    InitView(this);
    
    //init arrays of wxRadioButton's in PropARAMSConf
    m_rbENGInt.push_back(m_rbENGIntDis);
    m_rbENGInt.push_back(m_rbENGIntEna);

    m_rbENGRec.push_back(m_rbENGRecDis);
    m_rbENGRec.push_back(m_rbENGRecEna);

    m_rbPRDRec.push_back(m_rbPRDRecDis);
    m_rbPRDRec.push_back(m_rbPRDRecEna);

    m_rbSBYRec.push_back(m_rbSBYRecDis);
    m_rbSBYRec.push_back(m_rbSBYRecEna);

    m_rbPowerup.push_back(m_rbPowerupSBY);
    m_rbPowerup.push_back(m_rbPowerupUDT);

    m_rbSubstSel.push_back(m_rbSubstSelDis);
    m_rbSubstSel.push_back(m_rbSubstSelEna);

    initPropARAMSData();
    initPropARAMSAccum();
    
    initPropARAMSConf();
    initPropARAMSMeas();

    //restore the current page
    m_NoteBook->SetSelection(m_iCurPage);
}

SheetARAMSDlg::~SheetARAMSDlg(void)
{
}

void SheetARAMSDlg::initPropARAMSData()
{
    try
    {
        char szStrVal[512]; //buffer length should be enough 
        //for any of ARAMS variable value.
        SECS_U4 uiVal = 0;
        SECS_COUNT nCount = 0;

        //---------------------------------------------------------------------
        nCount = m_pDrv->getCfg()->getVarValue("AramsARAMSState", 
            szStrVal);
        szStrVal[nCount] = '\0';
        m_txtARAMSState->SetValue(szStrVal);

        //---------------------------------------------------------------------
        nCount = m_pDrv->getCfg()->getVarValue("AramsARAMSText", 
            szStrVal);
        szStrVal[nCount] = '\0';
        m_txtARAMSText->SetValue(szStrVal);

        //---------------------------------------------------------------------
        nCount = m_pDrv->getCfg()->getVarValue("AramsPrevARAMSState", 
            szStrVal);
        szStrVal[nCount] = '\0';
        m_txtARAMSPrevState->SetValue(szStrVal);

        //---------------------------------------------------------------------
        nCount = m_pDrv->getCfg()->getVarValue("AramsARAMSInfo", 
            szStrVal);
        szStrVal[nCount] = '\0';
        m_txtARAMSInfo->SetValue(szStrVal);

        //---------------------------------------------------------------------
        m_pDrv->getCfg()->getVarValue("AramsSymptomID", 
            &uiVal);
        sprintf(szStrVal, "%u", uiVal);
        m_txtSymptomID->SetValue(szStrVal);

        //---------------------------------------------------------------------
        nCount = m_pDrv->getCfg()->getVarValue("AramsSymptomText", 
            szStrVal);
        szStrVal[nCount] = '\0';
        m_txtSymptomText->SetValue(szStrVal);

        //---------------------------------------------------------------------
        m_pDrv->getCfg()->getVarValue("AramsDowntimeAlarm", 
            &uiVal);
        sprintf(szStrVal, "%u", uiVal);
        m_txtDTAlarm->SetValue(szStrVal);

        //---------------------------------------------------------------------
        nCount = m_pDrv->getCfg()->getVarValue("AramsDowntimeAlarmText", 
            szStrVal);
        szStrVal[nCount] = '\0';
        m_txtDTAlarmText->SetValue(szStrVal);

        //---------------------------------------------------------------------
        nCount = m_pDrv->getCfg()->getVarValue("AramsDowntimeData", 
            szStrVal);
        szStrVal[nCount] = '\0';
        m_txtDTData->SetValue(szStrVal);

        //---------------------------------------------------------------------
        nCount = m_pDrv->getCfg()->getVarValue("AramsLastPowerdown", 
            szStrVal);
        szStrVal[nCount] = '\0';
        m_txtLastPD->SetValue(szStrVal);

        //---------------------------------------------------------------------
        nCount = m_pDrv->getCfg()->getVarValue("AramsPowerdownTime", 
            szStrVal);
        szStrVal[nCount] = '\0';
        m_txtPDTime->SetValue(szStrVal);

        //---------------------------------------------------------------------
        m_pDrv->getCfg()->getVarValue("AramsCycleCtr", 
            &uiVal);
        sprintf(szStrVal, "%u", uiVal);
        m_txtCycleCnt->SetValue(szStrVal);

        //---------------------------------------------------------------------
        nCount = m_pDrv->getCfg()->getVarValue("AramsPrdState", 
            szStrVal);
        szStrVal[nCount] = '\0';
        m_txtPrdState->SetValue(szStrVal);

        //---------------------------------------------------------------------
        nCount = m_pDrv->getCfg()->getVarValue("AramsEqpModel", 
            szStrVal);
        szStrVal[nCount] = '\0';
        m_txtEqpModel->SetValue(szStrVal);

        //---------------------------------------------------------------------
        nCount = m_pDrv->getCfg()->getVarValue("AramsEqpSerialNum", 
            szStrVal);
        szStrVal[nCount] = '\0';
        m_txtEqpSerNum->SetValue(szStrVal);

        //---------------------------------------------------------------------
        nCount = m_pDrv->getCfg()->getVarValue("AramsEqpName", 
            szStrVal);
        szStrVal[nCount] = '\0';
        m_txtEqpName->SetValue(szStrVal);

        strncpy(m_OriginalData.m_szEquipName, szStrVal, 
            MAX_EQUIP_NAME_STR);
    }
    catch (CGEMErr& gErr) 
    {
        m_pParent->logErrr(gErr.what());
    }
}

void SheetARAMSDlg::initPropARAMSAccum()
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
        m_txtAccumReset->SetValue(szStrVal);

        //---------------------------------------------------------------------
        nCount = m_pDrv->getCfg()->getVarValue("AramsARAMSTimestamp", 
            szStrVal);
        szStrVal[nCount] = '\0';
        m_txtARAMSLastStCh->SetValue(szStrVal);

        //---------------------------------------------------------------------
        m_pDrv->getCfg()->getVarValue("AramsPrdTime", 
            &m_OriginalData.m_uiProductiveTime);
        sprintf(szStrVal, "%u", m_OriginalData.m_uiProductiveTime);
        m_txtPRDTime->SetValue(szStrVal);

        //---------------------------------------------------------------------
        m_pDrv->getCfg()->getVarValue("AramsSbyTime", 
            &m_OriginalData.m_uiStandbyTime);
        sprintf(szStrVal, "%u", m_OriginalData.m_uiStandbyTime);
        m_txtSBYTime->SetValue(szStrVal);

        //---------------------------------------------------------------------
        m_pDrv->getCfg()->getVarValue("AramsEngTime", 
            &m_OriginalData.m_uiEngineeringTime);
        sprintf(szStrVal, "%u", m_OriginalData.m_uiEngineeringTime);
        m_txtENGTime->SetValue(szStrVal);

        //---------------------------------------------------------------------
        m_pDrv->getCfg()->getVarValue("AramsSDTime", 
            &m_OriginalData.m_uiScheduledDowntime);
        sprintf(szStrVal, "%u", m_OriginalData.m_uiScheduledDowntime);
        m_txtSDTTime->SetValue(szStrVal);

        //---------------------------------------------------------------------
        m_pDrv->getCfg()->getVarValue("AramsUDTime", 
            &m_OriginalData.m_uiUnscheduledDowntime);
        sprintf(szStrVal, "%u", m_OriginalData.m_uiUnscheduledDowntime);
        m_txtUDTTime->SetValue(szStrVal);

        //---------------------------------------------------------------------
        m_pDrv->getCfg()->getVarValue("AramsNSTime", 
            &m_OriginalData.m_uiNonScheduledTime);
        sprintf(szStrVal, "%u", m_OriginalData.m_uiNonScheduledTime);
        m_txtNSTTime->SetValue(szStrVal);

        //---------------------------------------------------------------------
        m_pDrv->getCfg()->getVarValue("AramsUserMaintDelayDT", 
            &m_OriginalData.m_uiDTx100Time);
        sprintf(szStrVal, "%u", m_OriginalData.m_uiDTx100Time);
        m_txtDTx100Time->SetValue(szStrVal);

        //---------------------------------------------------------------------
        m_pDrv->getCfg()->getVarValue("AramsSuppMaintDelayDT", 
            &m_OriginalData.m_uiDTx200Time);
        sprintf(szStrVal, "%u", m_OriginalData.m_uiDTx200Time);
        m_txtDTx200Time->SetValue(szStrVal);

        //---------------------------------------------------------------------
        m_pDrv->getCfg()->getVarValue("AramsFacilitiesRelDT", 
            &m_OriginalData.m_uiDTx600Time);
        sprintf(szStrVal, "%u", m_OriginalData.m_uiDTx600Time);
        m_txtDTx600Time->SetValue(szStrVal);

        //---------------------------------------------------------------------
        m_pDrv->getCfg()->getVarValue("AramsRepairTime", 
            &m_OriginalData.m_ui5300Time);
        sprintf(szStrVal, "%u", m_OriginalData.m_ui5300Time);
        m_txtUDT5300Time->SetValue(szStrVal);

        //---------------------------------------------------------------------
        m_pDrv->getCfg()->getVarValue("AramsOutOfSpecInputDT", 
            &m_OriginalData.m_ui5400Time);
        sprintf(szStrVal, "%u", m_OriginalData.m_ui5400Time);
        m_txtUDT5400Time->SetValue(szStrVal);

        //---------------------------------------------------------------------
        m_pDrv->getCfg()->getVarValue("AramsInterruptionCtr", 
            &m_OriginalData.m_uiInterruptionPrd);
        sprintf(szStrVal, "%u", m_OriginalData.m_uiInterruptionPrd);
        m_txtIntPRD->SetValue(szStrVal);

        //---------------------------------------------------------------------
        m_pDrv->getCfg()->getVarValue("AramsDTEventCtr", 
            &m_OriginalData.m_uiDTEvents);
        sprintf(szStrVal, "%u", m_OriginalData.m_uiDTEvents);
        m_txtDTEvents->SetValue(szStrVal);

        //---------------------------------------------------------------------
        m_pDrv->getCfg()->getVarValue("AramsEqRelInterruptionCtr", 
            &m_OriginalData.m_uiEqInterruptions);
        sprintf(szStrVal, "%u", m_OriginalData.m_uiEqInterruptions);
        m_txtEqpInt->SetValue(szStrVal);

        //---------------------------------------------------------------------
        m_pDrv->getCfg()->getVarValue("AramsFailureCtr", 
            &m_OriginalData.m_uiTotalFailures);
        sprintf(szStrVal, "%u", m_OriginalData.m_uiTotalFailures);
        m_txtTotalFailures->SetValue(szStrVal);

        //---------------------------------------------------------------------
        m_pDrv->getCfg()->getVarValue("AramsEqRelFailureCtr", 
            &m_OriginalData.m_uiEqFailures);
        sprintf(szStrVal, "%u", m_OriginalData.m_uiEqFailures);
        m_txtEqpFailures->SetValue(szStrVal);
    }
    catch (CGEMErr& gErr) 
    {
        m_pParent->logErrr(gErr.what());
    }
}

void SheetARAMSDlg::initPropARAMSMeas()
{
    wxListItem itemCol;
    itemCol.m_mask = wxLIST_MASK_TEXT | wxLIST_MASK_WIDTH;
    itemCol.m_format = wxLIST_FORMAT_LEFT;
    itemCol.m_image = -1;

    wxRect rect = m_lstRAM->GetClientRect();
    int nColInterval = rect.GetWidth()/128;

    itemCol.m_text = _T("Metric");
    itemCol.m_width = rect.GetWidth() - nColInterval * 35;
    m_lstRAM->InsertColumn(0, itemCol);

    itemCol.m_text = _T("Value");
    itemCol.m_width = nColInterval * 28;
    m_lstRAM->InsertColumn(1, itemCol);

    performMeas();
}

void SheetARAMSDlg::performMeas()
{
    m_lstRAM->DeleteAllItems();

    try
    {
        ARAMSCtrlTSEM* m_pARAMS = m_pDrv->getARAMS();
        char szBuf[32];

        //calculate reliability
        double dMBTFp = 0.0;
        double dEqMTBFp = 0.0;
        double dMCBF = 0.0;
        double dEqMCBF = 0.0;
        m_pARAMS->getEqRealibility(dMBTFp, dEqMTBFp, dMCBF, dEqMCBF);

        insertMeasValue(0, "EQUIPMENT RELIABILITY", NULL);

        sprintf(szBuf, "%0.2f", dMBTFp);
        insertMeasValue(1, "   MBTFp:   Mean (productive) time between"
            " failures", szBuf);

        sprintf(szBuf, "%0.2f", dEqMTBFp);
        insertMeasValue(2, "   E-MTBFp: Mean (productive) time between"
            " equipment-related failures", szBuf);

        sprintf(szBuf, "%0.2f", dMCBF);
        insertMeasValue(3, "   MCBF:    Mean cycles between failures", szBuf);

        sprintf(szBuf, "%0.2f", dEqMCBF);
        insertMeasValue(4, "   E-MCBF:  Mean cycles between" 
            " equipment-related failures", szBuf);

        //calculate availability
        double dEqDepUptimeP = 0.0; 
        double dSupplierDepUptimeP = 0.0;
        double dOperationalUptimeP = 0.0;
        m_pARAMS->getEqAvailability(dEqDepUptimeP, 
            dSupplierDepUptimeP, dOperationalUptimeP);

        insertMeasValue(5, NULL, NULL);
        insertMeasValue(6, "EQUIPMENT AVAILABILITY", NULL);

        sprintf(szBuf, "%0.2f", dEqDepUptimeP);
        insertMeasValue(7, "   Equipment dependent uptime (%)", szBuf);

        sprintf(szBuf, "%0.2f", dSupplierDepUptimeP);
        insertMeasValue(8, "   Supplier dependent uptime (%)", szBuf);

        sprintf(szBuf, "%0.2f", dOperationalUptimeP);
        insertMeasValue(9, "   Operational uptime (%)", szBuf);

        //calculate maintainability
        double dMTTR = 0.0;
        double dEqMTTR = 0.0;
        double dMTOL = 0.0;
        double dEqDepSDTimeP = 0.0; 
        double dSuppDepSDTimeP = 0.0;
        m_pARAMS->getEqMaintainability(dMTTR, dEqMTTR, dMTOL,
            dEqDepSDTimeP, dSuppDepSDTimeP);

        insertMeasValue(10, NULL, NULL);
        insertMeasValue(11, "EQUIPMENT MAINTAINABILITY", NULL);

        sprintf(szBuf, "%0.2f", dMTTR);
        insertMeasValue(12, "   MTTR: Mean time to repair", szBuf);

        sprintf(szBuf, "%0.2f", dEqMTTR);
        insertMeasValue(13, "   E-MTTR: Mean time to repair for"
            " equipment-related failures", szBuf);

        sprintf(szBuf, "%0.2f", dMTOL);
        insertMeasValue(14, "   MTOL: Mean time off-line", szBuf);

        sprintf(szBuf, "%0.2f", dEqDepSDTimeP);
        insertMeasValue(15, "   Equipment dependent"
            " scheduled downtime (%)", szBuf);

        sprintf(szBuf, "%0.2f", dSuppDepSDTimeP);
        insertMeasValue(16, "   Supplier dependent"
            " scheduled downtime (%)", szBuf);

        //calculate utilization
        double dOperationalUutilizationP = 0.0; 
        double dTotalUtilizationP = 0.0;
        m_pARAMS->getEqUtilization(dOperationalUutilizationP, 
            dTotalUtilizationP);

        insertMeasValue(17, NULL, NULL);
        insertMeasValue(18, "EQUIPMENT UTILIZATION", NULL);

        sprintf(szBuf, "%0.2f", dOperationalUutilizationP);
        insertMeasValue(19, "   Operational utilization (%)", szBuf);

        sprintf(szBuf, "%0.2f", dTotalUtilizationP);
        insertMeasValue(20, "   Total utilization (%)", szBuf);
    }
    catch (CGEMErr& gErr) 
    {
        m_pParent->logErrr(gErr.what());
    }
}

void SheetARAMSDlg::insertMeasValue(int iIndex, 
                                    const char* pszMetric, 
                                    const char* pszValue)
{
    m_lstRAM->InsertItem(iIndex, pszMetric, 0);
    m_lstRAM->SetItem(iIndex, 1, pszValue);
}

void SheetARAMSDlg::initPropARAMSConf()
{
    try
    {
        //---------------------------------------------------------------------
        m_pDrv->getCfg()->getVarValue("AramsEngInterrupt", 
            &m_OriginalData.m_bEngInterrupt);
        SheetOpt::setRBValue(m_rbENGInt, m_OriginalData.m_bEngInterrupt);
        
        //---------------------------------------------------------------------
        m_pDrv->getCfg()->getVarValue("AramsEngRecovery", 
            &m_OriginalData.m_bEngRecovery);
        SheetOpt::setRBValue(m_rbENGRec, m_OriginalData.m_bEngRecovery);
        
        //---------------------------------------------------------------------
        m_pDrv->getCfg()->getVarValue("AramsPrdRecovery", 
            &m_OriginalData.m_bPrdRecovery);
        SheetOpt::setRBValue(m_rbPRDRec, m_OriginalData.m_bPrdRecovery);
        
        //---------------------------------------------------------------------
        m_pDrv->getCfg()->getVarValue("AramsSbyRecovery", 
            &m_OriginalData.m_bSBRecovery);
        SheetOpt::setRBValue(m_rbSBYRec, m_OriginalData.m_bSBRecovery);
        
        //---------------------------------------------------------------------
        m_pDrv->getCfg()->getVarValue("AramsPowerupState", 
            &m_OriginalData.m_chPowerupState);

        if(m_OriginalData.m_chPowerupState == '5')
        {
            SheetOpt::setRBValue(m_rbPowerup, 1);
        }
        else
        {
            SheetOpt::setRBValue(m_rbPowerup, 0);
        }

        //---------------------------------------------------------------------
        m_pDrv->getCfg()->getVarValue("AramsSubstateSelect", 
            &m_OriginalData.m_bSubstateSelect);
        SheetOpt::setRBValue(m_rbSubstSel, m_OriginalData.m_bSubstateSelect);

        m_UserData = m_OriginalData;
    }
    catch (CGEMErr& gErr) 
    {
        m_pParent->logErrr(gErr.what());
    }
}

void SheetARAMSDlg::onResetAccum(wxCommandEvent& event)
{
    int iRet = wxMessageBox("Warning: All accumulators will be reset to 0."
        "\nThe previous values can not be restored!", g_szAPPNAME, 
        wxYES_NO | wxNO_DEFAULT);

    if(iRet == wxYES)
    {
        try
        {
            m_pDrv->getARAMS()->resetAccumulators();
            initPropARAMSAccum();
        }
        catch (CGEMErr& gErr) 
        {
            m_pParent->logErrr(gErr.what());
        }
    }
}

void SheetARAMSDlg::onUpdateAccum(wxCommandEvent& event)
{
    initPropARAMSAccum();
}

void SheetARAMSDlg::onUpdateRAMMeas(wxCommandEvent& event)
{
    int iSelection = m_lstRAM->GetNextItem(-1, wxLIST_NEXT_ALL, 
        wxLIST_STATE_SELECTED);
    int iTopmost = m_lstRAM->GetTopItem();

    performMeas();

    if(iSelection != -1)
    {
        m_lstRAM->SetFocus();
        m_lstRAM->SetItemState(iSelection, wxLIST_STATE_SELECTED, 
            wxLIST_STATE_SELECTED);
    }

    int iLast = iTopmost + m_lstRAM->GetCountPerPage() - 1;
    if(iLast - iTopmost <= m_lstRAM->GetItemCount())
    {
        if(iLast < m_lstRAM->GetItemCount())
        {
            m_lstRAM->EnsureVisible(iLast);            
        }
    }
}

void SheetARAMSDlg::onButtonENGIntDis(wxCommandEvent& event)
{
	if(SheetOpt::getRBValue(m_rbENGInt) == 0 &&
		m_UserData.m_bEngInterrupt != false)
	{
		m_UserData.m_bEngInterrupt = false;
	}
}

void SheetARAMSDlg::onButtonENGIntEna(wxCommandEvent& event)
{
	if(SheetOpt::getRBValue(m_rbENGInt) == 1 &&
		m_UserData.m_bEngInterrupt != true)
	{
		m_UserData.m_bEngInterrupt = true;
	}
}

void SheetARAMSDlg::onButtonENGRecDis(wxCommandEvent& event)
{
	if(SheetOpt::getRBValue(m_rbENGRec) == 0 &&
		m_UserData.m_bEngRecovery != false)
	{
		m_UserData.m_bEngRecovery = false;
	}
}

void SheetARAMSDlg::onButtonENGRecEna(wxCommandEvent& event)
{
	if(SheetOpt::getRBValue(m_rbENGRec) == 1 &&
		m_UserData.m_bEngRecovery != true)
	{
		m_UserData.m_bEngRecovery = true;
	}
}

void SheetARAMSDlg::onButtonPRDRecDis(wxCommandEvent& event)
{
	if(SheetOpt::getRBValue(m_rbPRDRec) == 0 &&
		m_UserData.m_bPrdRecovery != false)
	{
		m_UserData.m_bPrdRecovery = false;
	}
}

void SheetARAMSDlg::onButtonPRDRecEna(wxCommandEvent& event)
{
	if(SheetOpt::getRBValue(m_rbPRDRec) == 1 &&
		m_UserData.m_bPrdRecovery != true)
	{
		m_UserData.m_bPrdRecovery = true;
	}
}

void SheetARAMSDlg::onButtonSBYRecDis(wxCommandEvent& event)
{
	if(SheetOpt::getRBValue(m_rbSBYRec) == 0 &&
		m_UserData.m_bSBRecovery != false)
	{
		m_UserData.m_bSBRecovery = false;
	}
}

void SheetARAMSDlg::onButtonSBYRecEna(wxCommandEvent& event)
{
	if(SheetOpt::getRBValue(m_rbSBYRec) == 1 &&
		m_UserData.m_bSBRecovery != true)
	{
		m_UserData.m_bSBRecovery = true;
	}
}

void SheetARAMSDlg::onButtonPowerupSBY(wxCommandEvent& event)
{
	if(SheetOpt::getRBValue(m_rbPowerup) == 0 &&
		m_UserData.m_chPowerupState != '2')
	{
		m_UserData.m_chPowerupState = '2';
	}
}

void SheetARAMSDlg::onButtonPowerupUDT(wxCommandEvent& event)
{
	if(SheetOpt::getRBValue(m_rbPowerup) == 1 &&
		m_UserData.m_chPowerupState != '5')
	{
		m_UserData.m_chPowerupState = '5';
	}
}

void SheetARAMSDlg::onButtonSubstSelDis(wxCommandEvent& event)
{
	if(SheetOpt::getRBValue(m_rbSubstSel) == 0 &&
		m_UserData.m_bSubstateSelect != false)
	{
		m_UserData.m_bSubstateSelect = false;
	}
}

void SheetARAMSDlg::onButtonSubstSelEna(wxCommandEvent& event)
{
	if(SheetOpt::getRBValue(m_rbSubstSel) == 1 &&
		m_UserData.m_bSubstateSelect != true)
	{
		m_UserData.m_bSubstateSelect = true;
	}
}

void SheetARAMSDlg::onOK(wxCommandEvent& event)
{   
    //store the current page
    m_iCurPage = m_NoteBook->GetSelection();

    wxString sVal;

    //Perform validation of text fields representing integers

    //PropARAMSData controls

    //Validation of "EqpName"
    sVal = m_txtEqpName->GetValue();
    strncpy(m_UserData.m_szEquipName, sVal.c_str(), MAX_EQUIP_NAME_STR);

    //PropARAMSAccum controls

    //Validation of "ProductiveTime"
    sVal = m_txtPRDTime->GetValue();
    if(!SheetOpt::isValidUInt(sVal, 0, UINT_MAX, 
        m_UserData.m_uiProductiveTime))
    {
        m_NoteBook->SetSelection(1);
        m_txtPRDTime->SetFocus();
        SheetOpt::warnInvalidUInt(0, UINT_MAX);
        return;
    }

    //Validation of "StandbyTime"
    sVal = m_txtSBYTime->GetValue();
    if(!SheetOpt::isValidUInt(sVal, 0, UINT_MAX, 
        m_UserData.m_uiStandbyTime))
    {
        m_NoteBook->SetSelection(1);
        m_txtSBYTime->SetFocus();
        SheetOpt::warnInvalidUInt(0, UINT_MAX);
        return;
    }

    //Validation of "EngineeringTime"
    sVal = m_txtENGTime->GetValue();
    if(!SheetOpt::isValidUInt(sVal, 0, UINT_MAX, 
        m_UserData.m_uiEngineeringTime))
    {
        m_NoteBook->SetSelection(1);
        m_txtENGTime->SetFocus();
        SheetOpt::warnInvalidUInt(0, UINT_MAX);
        return;
    }

    //Validation of "ScheduledDowntime"
    sVal = m_txtSDTTime->GetValue();
    if(!SheetOpt::isValidUInt(sVal, 0, UINT_MAX, 
        m_UserData.m_uiScheduledDowntime))
    {
        m_NoteBook->SetSelection(1);
        m_txtSDTTime->SetFocus();
        SheetOpt::warnInvalidUInt(0, UINT_MAX);
        return;
    }

    //Validation of "UnscheduledDowntime"
    sVal = m_txtUDTTime->GetValue();
    if(!SheetOpt::isValidUInt(sVal, 0, UINT_MAX, 
        m_UserData.m_uiUnscheduledDowntime))
    {
        m_NoteBook->SetSelection(1);
        m_txtUDTTime->SetFocus();
        SheetOpt::warnInvalidUInt(0, UINT_MAX);
        return;
    }

    //Validation of "NonScheduledTime"
    sVal = m_txtNSTTime->GetValue();
    if(!SheetOpt::isValidUInt(sVal, 0, UINT_MAX, 
        m_UserData.m_uiNonScheduledTime))
    {
        m_NoteBook->SetSelection(1);
        m_txtNSTTime->SetFocus();
        SheetOpt::warnInvalidUInt(0, UINT_MAX);
        return;
    }

    //Validation of "DTx100Time"
    sVal = m_txtDTx100Time->GetValue();
    if(!SheetOpt::isValidUInt(sVal, 0, UINT_MAX, 
        m_UserData.m_uiDTx100Time))
    {
        m_NoteBook->SetSelection(1);
        m_txtDTx100Time->SetFocus();
        SheetOpt::warnInvalidUInt(0, UINT_MAX);
        return;
    }

    //Validation of "DTx200Time"
    sVal = m_txtDTx200Time->GetValue();
    if(!SheetOpt::isValidUInt(sVal, 0, UINT_MAX, 
        m_UserData.m_uiDTx200Time))
    {
        m_NoteBook->SetSelection(1);
        m_txtDTx200Time->SetFocus();
        SheetOpt::warnInvalidUInt(0, UINT_MAX);
        return;
    }

    //Validation of "DTx600Time"
    sVal = m_txtDTx600Time->GetValue();
    if(!SheetOpt::isValidUInt(sVal, 0, UINT_MAX, 
        m_UserData.m_uiDTx600Time))
    {
        m_NoteBook->SetSelection(1);
        m_txtDTx600Time->SetFocus();
        SheetOpt::warnInvalidUInt(0, UINT_MAX);
        return;
    }

    //Validation of "UDT5300Time"
    sVal = m_txtUDT5300Time->GetValue();
    if(!SheetOpt::isValidUInt(sVal, 0, UINT_MAX, 
        m_UserData.m_ui5300Time))
    {
        m_NoteBook->SetSelection(1);
        m_txtUDT5300Time->SetFocus();
        SheetOpt::warnInvalidUInt(0, UINT_MAX);
        return;
    }

    //Validation of "UDT5400Time"
    sVal = m_txtUDT5400Time->GetValue();
    if(!SheetOpt::isValidUInt(sVal, 0, UINT_MAX, 
        m_UserData.m_ui5400Time))
    {
        m_NoteBook->SetSelection(1);
        m_txtUDT5400Time->SetFocus();
        SheetOpt::warnInvalidUInt(0, UINT_MAX);
        return;
    }

    //Validation of "InterruptionPrd"
    sVal = m_txtIntPRD->GetValue();
    if(!SheetOpt::isValidUInt(sVal, 0, UINT_MAX, 
        m_UserData.m_uiInterruptionPrd))
    {
        m_NoteBook->SetSelection(1);
        m_txtIntPRD->SetFocus();
        SheetOpt::warnInvalidUInt(0, UINT_MAX);
        return;
    }

    //Validation of "DTEvents"
    sVal = m_txtDTEvents->GetValue();
    if(!SheetOpt::isValidUInt(sVal, 0, UINT_MAX, 
        m_UserData.m_uiDTEvents))
    {
        m_NoteBook->SetSelection(1);
        m_txtDTEvents->SetFocus();
        SheetOpt::warnInvalidUInt(0, UINT_MAX);
        return;
    }

    //Validation of "EqInterruptions"
    sVal = m_txtEqpInt->GetValue();
    if(!SheetOpt::isValidUInt(sVal, 0, UINT_MAX, 
        m_UserData.m_uiEqInterruptions))
    {
        m_NoteBook->SetSelection(1);
        m_txtEqpInt->SetFocus();
        SheetOpt::warnInvalidUInt(0, UINT_MAX);
        return;
    }

    //Validation of "TotalFailures"
    sVal = m_txtTotalFailures->GetValue();
    if(!SheetOpt::isValidUInt(sVal, 0, UINT_MAX, 
        m_UserData.m_uiTotalFailures))
    {
        m_NoteBook->SetSelection(1);
        m_txtTotalFailures->SetFocus();
        SheetOpt::warnInvalidUInt(0, UINT_MAX);
        return;
    }

    //Validation of "EqFailures"
    sVal = m_txtEqpFailures->GetValue();
    if(!SheetOpt::isValidUInt(sVal, 0, UINT_MAX, 
        m_UserData.m_uiEqFailures))
    {
        m_NoteBook->SetSelection(1);
        m_txtEqpFailures->SetFocus();
        SheetOpt::warnInvalidUInt(0, UINT_MAX);
        return;
    }

    try
    {
        wxString sMsg;

        //PropARAMSData controls
        if (strcmp(m_UserData.m_szEquipName, m_OriginalData.m_szEquipName) !=0)
        {
            m_pDrv->getCfg()->setVarValue("AramsEqpName", 
                m_UserData.m_szEquipName, strlen(m_UserData.m_szEquipName));
            
            sMsg.Printf("'AramsEqpName' variable changed to '%s'", 
                m_UserData.m_szEquipName);
            m_pParent->logInfo(sMsg.c_str());

            strncpy(m_OriginalData.m_szEquipName, m_UserData.m_szEquipName, 
                MAX_EQUIP_NAME_STR);
        }

        //PropARAMSAccum controls
        if(m_UserData.m_uiProductiveTime != m_OriginalData.m_uiProductiveTime)
        {
            m_pDrv->getCfg()->setVarValue("AramsPrdTime", 
                &m_UserData.m_uiProductiveTime);

            sMsg.Printf("'AramsPrdTime' variable changed to '%u'", 
                m_UserData.m_uiProductiveTime);
            m_pParent->logInfo(sMsg.c_str());

            m_OriginalData.m_uiProductiveTime = m_UserData.m_uiProductiveTime;
        }

        if(m_UserData.m_uiStandbyTime != m_OriginalData.m_uiStandbyTime)
        {
            m_pDrv->getCfg()->setVarValue("AramsSbyTime", 
                &m_UserData.m_uiStandbyTime);

            sMsg.Printf("'AramsSbyTime' variable changed to '%u'", 
                m_UserData.m_uiStandbyTime);
            m_pParent->logInfo(sMsg.c_str());

            m_OriginalData.m_uiStandbyTime = m_UserData.m_uiStandbyTime;
        }

        if(m_UserData.m_uiEngineeringTime != m_OriginalData.m_uiEngineeringTime)
        {
            m_pDrv->getCfg()->setVarValue("AramsEngTime", 
                &m_UserData.m_uiEngineeringTime);

            sMsg.Printf("'AramsEngTime' variable changed to '%u'", 
                m_UserData.m_uiEngineeringTime);
            m_pParent->logInfo(sMsg.c_str());
            
            m_OriginalData.m_uiEngineeringTime = m_UserData.m_uiEngineeringTime;
        }

        if(m_UserData.m_uiScheduledDowntime != m_OriginalData.m_uiScheduledDowntime)
        {
            m_pDrv->getCfg()->setVarValue("AramsSDTime", 
                &m_UserData.m_uiScheduledDowntime);

            sMsg.Printf("'AramsSDTime' variable changed to '%u'", 
                m_UserData.m_uiScheduledDowntime);
            m_pParent->logInfo(sMsg.c_str());
            
            m_OriginalData.m_uiScheduledDowntime = m_UserData.m_uiScheduledDowntime;
        }

        if(m_UserData.m_uiUnscheduledDowntime != m_OriginalData.m_uiUnscheduledDowntime)
        {
            m_pDrv->getCfg()->setVarValue("AramsUDTime", 
                &m_UserData.m_uiUnscheduledDowntime);

            sMsg.Printf("'AramsUDTime' variable changed to '%u'", 
                m_UserData.m_uiUnscheduledDowntime);
            m_pParent->logInfo(sMsg.c_str());

            m_OriginalData.m_uiUnscheduledDowntime = m_UserData.m_uiUnscheduledDowntime;
        }

        if(m_UserData.m_uiNonScheduledTime != m_OriginalData.m_uiNonScheduledTime)
        {
            m_pDrv->getCfg()->setVarValue("AramsNSTime", 
                &m_UserData.m_uiNonScheduledTime);

            sMsg.Printf("'AramsNSTime' variable changed to '%u'", 
                m_UserData.m_uiNonScheduledTime);
            m_pParent->logInfo(sMsg.c_str());

            m_OriginalData.m_uiNonScheduledTime = m_UserData.m_uiNonScheduledTime;
        }

        if(m_UserData.m_uiDTx100Time != m_OriginalData.m_uiDTx100Time)
        {
            m_pDrv->getCfg()->setVarValue("AramsUserMaintDelayDT", 
                &m_UserData.m_uiDTx100Time);

            sMsg.Printf("'AramsUserMaintDelayDT' variable changed to '%u'", 
                m_UserData.m_uiDTx100Time);
            m_pParent->logInfo(sMsg.c_str());

            m_OriginalData.m_uiDTx100Time = m_UserData.m_uiDTx100Time;
        }

        if(m_UserData.m_uiDTx200Time != m_OriginalData.m_uiDTx200Time)
        {
            m_pDrv->getCfg()->setVarValue("AramsSuppMaintDelayDT", 
                &m_UserData.m_uiDTx200Time);

            sMsg.Printf("'AramsSuppMaintDelayDT' variable changed to '%u'", 
                m_UserData.m_uiDTx200Time);
            m_pParent->logInfo(sMsg.c_str());

            m_OriginalData.m_uiDTx200Time = m_UserData.m_uiDTx200Time;
        }

        if(m_UserData.m_uiDTx600Time != m_OriginalData.m_uiDTx600Time)
        {
            m_pDrv->getCfg()->setVarValue("AramsFacilitiesRelDT", 
                &m_UserData.m_uiDTx600Time);

            sMsg.Printf("'AramsFacilitiesRelDT' variable changed to '%u'", 
                m_UserData.m_uiDTx600Time);
            m_pParent->logInfo(sMsg.c_str());

            m_OriginalData.m_uiDTx600Time = m_UserData.m_uiDTx600Time;
        }

        if(m_UserData.m_ui5300Time != m_OriginalData.m_ui5300Time)
        {
            m_pDrv->getCfg()->setVarValue("AramsRepairTime", 
                &m_UserData.m_ui5300Time);

            sMsg.Printf("'AramsRepairTime' variable changed to '%u'", 
                m_UserData.m_ui5300Time);
            m_pParent->logInfo(sMsg.c_str());

            m_OriginalData.m_ui5300Time = m_UserData.m_ui5300Time;
        }

        if(m_UserData.m_ui5400Time != m_OriginalData.m_ui5400Time)
        {
            m_pDrv->getCfg()->setVarValue("AramsOutOfSpecInputDT", 
                &m_UserData.m_ui5400Time);

            sMsg.Printf("'AramsOutOfSpecInputDT' variable changed to '%u'", 
                m_UserData.m_ui5400Time);
            m_pParent->logInfo(sMsg.c_str());

            m_OriginalData.m_ui5400Time = m_UserData.m_ui5400Time;
        }

        if(m_UserData.m_uiInterruptionPrd != m_OriginalData.m_uiInterruptionPrd)
        {
            m_pDrv->getCfg()->setVarValue("AramsInterruptionCtr", 
                &m_UserData.m_uiInterruptionPrd);

            sMsg.Printf("'AramsInterruptionCtr' variable changed to '%u'", 
                m_UserData.m_uiInterruptionPrd);
            m_pParent->logInfo(sMsg.c_str());

            m_OriginalData.m_uiInterruptionPrd = m_UserData.m_uiInterruptionPrd;
        }

        if(m_UserData.m_uiDTEvents != m_OriginalData.m_uiDTEvents)
        {
            m_pDrv->getCfg()->setVarValue("AramsDTEventCtr", 
                &m_UserData.m_uiDTEvents);

            sMsg.Printf("'AramsDTEventCtr' variable changed to '%u'", 
                m_UserData.m_uiDTEvents);
            m_pParent->logInfo(sMsg.c_str());

            m_OriginalData.m_uiDTEvents = m_UserData.m_uiDTEvents;
        }

        if(m_UserData.m_uiEqInterruptions != m_OriginalData.m_uiEqInterruptions)
        {
            m_pDrv->getCfg()->setVarValue("AramsEqRelInterruptionCtr", 
                &m_UserData.m_uiEqInterruptions);

            sMsg.Printf("'AramsEqRelInterruptionCtr' variable changed to '%u'", 
                m_UserData.m_uiEqInterruptions);
            m_pParent->logInfo(sMsg.c_str());

            m_OriginalData.m_uiEqInterruptions = m_UserData.m_uiEqInterruptions;
        }

        if(m_UserData.m_uiTotalFailures != m_OriginalData.m_uiTotalFailures)
        {
            m_pDrv->getCfg()->setVarValue("AramsFailureCtr", 
                &m_UserData.m_uiTotalFailures);

            sMsg.Printf("'AramsFailureCtr' variable changed to '%u'", 
                m_UserData.m_uiTotalFailures);
            m_pParent->logInfo(sMsg.c_str());

            m_OriginalData.m_uiTotalFailures = m_UserData.m_uiTotalFailures;
        }

        if(m_UserData.m_uiEqFailures != m_OriginalData.m_uiEqFailures)
        {
            m_pDrv->getCfg()->setVarValue("AramsEqRelFailureCtr", 
                &m_UserData.m_uiEqFailures);

            sMsg.Printf("'AramsEqRelFailureCtr' variable changed to '%u'", 
                m_UserData.m_uiEqFailures);
            m_pParent->logInfo(sMsg.c_str());

            m_OriginalData.m_uiEqFailures = m_UserData.m_uiEqFailures;
        }

		//PropARAMSConf controls
		if (m_UserData.m_bEngInterrupt != m_OriginalData.m_bEngInterrupt)
		{
			m_pDrv->getCfg()->setVarValue("AramsEngInterrupt", 
				&m_UserData.m_bEngInterrupt);

			sMsg.Printf("'AramsEngInterrupt' variable changed to '%u'", 
				m_UserData.m_bEngInterrupt);
			m_pParent->logInfo(sMsg.c_str());

			m_OriginalData.m_bEngInterrupt = m_UserData.m_bEngInterrupt;
		}

		if (m_UserData.m_bEngRecovery != m_OriginalData.m_bEngRecovery)
		{
			m_pDrv->getCfg()->setVarValue("AramsEngRecovery", 
				&m_UserData.m_bEngRecovery);

			sMsg.Printf("'AramsEngRecovery' variable changed to '%u'", 
				m_UserData.m_bEngRecovery);
			m_pParent->logInfo(sMsg.c_str());

     		m_OriginalData.m_bEngRecovery = m_UserData.m_bEngRecovery;
		}
		
		if (m_UserData.m_bPrdRecovery != m_OriginalData.m_bPrdRecovery)
		{
			m_pDrv->getCfg()->setVarValue("AramsPrdRecovery", 
				&m_UserData.m_bPrdRecovery);

			sMsg.Printf("'AramsPrdRecovery' variable changed to '%u'", 
				m_UserData.m_bPrdRecovery);
			m_pParent->logInfo(sMsg.c_str());

			m_OriginalData.m_bPrdRecovery = m_UserData.m_bPrdRecovery;
		}
		
		if (m_UserData.m_bSBRecovery != m_OriginalData.m_bSBRecovery)
		{
			m_pDrv->getCfg()->setVarValue("AramsSbyRecovery", 
				&m_UserData.m_bSBRecovery);

			sMsg.Printf("'AramsSbyRecovery' variable changed to '%u'", 
				m_UserData.m_bSBRecovery);
			m_pParent->logInfo(sMsg.c_str());

			m_OriginalData.m_bSBRecovery = m_UserData.m_bSBRecovery;
		}

		if (m_UserData.m_chPowerupState != m_OriginalData.m_chPowerupState)
		{
			m_pDrv->getCfg()->setVarValue("AramsPowerupState", 
				&m_UserData.m_chPowerupState);

			sMsg.Printf("'AramsPowerupState' variable changed to '%u'", 
				m_UserData.m_chPowerupState - 0x30);
			m_pParent->logInfo(sMsg.c_str());

			m_OriginalData.m_chPowerupState = m_UserData.m_chPowerupState;
		}

		if (m_UserData.m_bSubstateSelect != m_OriginalData.m_bSubstateSelect)
		{
			m_pDrv->getCfg()->setVarValue("AramsSubstateSelect", 
				&m_UserData.m_bSubstateSelect);

			sMsg.Printf("'AramsSubstateSelect' variable changed to '%u'", 
				m_UserData.m_bSubstateSelect);
			m_pParent->logInfo(sMsg.c_str());

    		m_OriginalData.m_bSubstateSelect = m_UserData.m_bSubstateSelect;
		}

        #if wxCHECK_VERSION(2,8,0)
            EndDialog(wxID_OK);
        #else
            wxDialog::OnOK(event);
        #endif
    }
    catch (CGEMErr& gErr) 
    {
        m_pParent->logErrr(gErr.what());
    }
}

wxSizer* SheetARAMSDlg::InitView(wxWindow* parent, bool bFit, bool bSetSizer)
{
    wxBoxSizer* item0 = new wxBoxSizer(wxVERTICAL);

    m_NoteBook = new wxNotebook(parent, ID_NOTEBOOK_ARAMS, 
        wxDefaultPosition, wxSize(200,160), 0);

#if !wxCHECK_VERSION(2,5,2)
    wxNotebookSizer* item1 = new wxNotebookSizer(m_NoteBook);
    m_colBK = m_NoteBook->GetBackgroundColour();
    m_NoteBook->SetBackgroundColour(m_colBK);
#else
    wxWindow* item1 = m_NoteBook;
    #ifdef __WXMSW__
        m_colBK = m_NoteBook->GetThemeBackgroundColour();
    #else
        m_colBK = m_NoteBook->GetBackgroundColour();
    #endif
        m_NoteBook->SetBackgroundColour(m_colBK);
#endif

    wxPanel* item3 = new wxPanel(m_NoteBook, -1);
    PropARAMSData(item3, bFit, bSetSizer);
    m_NoteBook->AddPage(item3, wxT("Variables"));

    wxPanel* item4 = new wxPanel(m_NoteBook, -1);
    PropARAMSAccum(item4, bFit, bSetSizer);
    m_NoteBook->AddPage(item4, wxT("Accumulators"));

    wxPanel* item5 = new wxPanel(m_NoteBook, -1);
    PropARAMSMeas(item5, bFit, bSetSizer);
    m_NoteBook->AddPage(item5, wxT("RAM measurement metric"));

    wxPanel* item6 = new wxPanel(m_NoteBook, -1);
    PropARAMSConf(item6, bFit, bSetSizer);
    m_NoteBook->AddPage(item6, wxT("Configuration"));

    item0->Add(item1, 0, wxALIGN_CENTER|wxALL, 5);

    wxBoxSizer* item7 = new wxBoxSizer(wxHORIZONTAL);

    wxButton* item8 = new wxButton(parent, wxID_OK, wxT("OK"), 
        wxDefaultPosition, wxDefaultSize, 0);

    item7->Add(item8, 0, wxALIGN_CENTER|wxALL, 5);

    wxButton* item9 = new wxButton(parent, wxID_CANCEL, wxT("Cancel"), 
        wxDefaultPosition, wxDefaultSize, 0);

    item7->Add(item9, 0, wxALIGN_CENTER|wxALL, 5);

    item0->Add(item7, 0, 
        wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxLEFT|wxBOTTOM, 5);
    
    if (bSetSizer)
    {
        parent->SetSizer(item0);
        if (bFit)
            item0->SetSizeHints(parent);
    }

    return item0;
}

wxSizer* SheetARAMSDlg::PropARAMSData(wxWindow* parent, 
                                      bool bFit, bool bSetSizer)
{
    wxBoxSizer* item0 = new wxBoxSizer(wxVERTICAL);

    wxStaticBox* item2 = new wxStaticBox(parent, -1, wxT(""));
    wxStaticBoxSizer* item1 = new wxStaticBoxSizer(item2, wxVERTICAL);

    wxGridSizer* item3 = new wxGridSizer(2, 0, 0);

    wxGridSizer* item4 = new wxGridSizer(2, 10, 0);

    wxStaticText* item5 = new wxStaticText(parent, ID_TEXT, 
        wxT("ARAMS State:"), wxDefaultPosition, wxDefaultSize, 0);

    item4->Add(item5, 0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxALL, 5);

    m_txtARAMSState = new wxTextCtrl(parent, ID_TEXT_ARAMS_STATE, 
        wxT(""), wxDefaultPosition, wxSize(110,-1), wxTE_READONLY);

    m_txtARAMSState->SetName(wxT("m_txtARAMSState;"));
    m_txtARAMSState->SetBackgroundColour(m_colBK);
    item4->Add(m_txtARAMSState, 0, wxALIGN_CENTER_VERTICAL|wxALL, 5);

    wxStaticText* item7 = new wxStaticText(parent, ID_TEXT, 
        wxT("ARAMS text:"), wxDefaultPosition, wxDefaultSize, 0);

    item4->Add(item7, 0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxALL, 5);

    m_txtARAMSText = new wxTextCtrl(parent, ID_TEXT_ARAMS_TEXT, 
        wxT(""), wxDefaultPosition, wxSize(110,-1), wxTE_READONLY);

    m_txtARAMSText->SetName(wxT("m_txtARAMSText;"));
    m_txtARAMSText->SetBackgroundColour(m_colBK);
    item4->Add(m_txtARAMSText, 0, wxALIGN_CENTER_VERTICAL|wxALL, 5);

    wxStaticText* item9 = new wxStaticText(parent, ID_TEXT, 
        wxT("Prev. ARAMS state:"), wxDefaultPosition, wxDefaultSize, 0);

    item4->Add(item9, 0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxALL, 5);

    m_txtARAMSPrevState = new wxTextCtrl(parent, ID_TEXTA_ARAMS_PREV_STATE, 
        wxT(""), wxDefaultPosition, wxSize(110,-1), wxTE_READONLY);

    m_txtARAMSPrevState->SetName(wxT("m_txtARAMSPrevState;"));
    m_txtARAMSPrevState->SetBackgroundColour(m_colBK);
    item4->Add(m_txtARAMSPrevState, 0, wxALIGN_CENTER_VERTICAL|wxALL, 5);

    wxStaticText* item11 = new wxStaticText(parent, ID_TEXT, 
        wxT("ARAMS info:"), wxDefaultPosition, wxDefaultSize, 0);

    item4->Add(item11, 0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxALL, 5);

    m_txtARAMSInfo = new wxTextCtrl(parent, ID_TEXT_ARAMS_INFO, 
        wxT(""), wxDefaultPosition, wxSize(110,-1), wxTE_READONLY);

    m_txtARAMSInfo->SetName(wxT("m_txtARAMSInfo;"));
    m_txtARAMSInfo->SetBackgroundColour(m_colBK);

    item4->Add(m_txtARAMSInfo, 0, wxALIGN_CENTER_VERTICAL|wxALL, 5);

    wxStaticText* item13 = new wxStaticText(parent, ID_TEXT, 
        wxT("Symptom ID:"), wxDefaultPosition, wxDefaultSize, 0);

    item4->Add(item13, 0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxALL, 5);

    m_txtSymptomID = new wxTextCtrl(parent, ID_TEXT_SYMPTOMID, 
        wxT(""), wxDefaultPosition, wxSize(110,-1), wxTE_READONLY);

    m_txtSymptomID->SetName(wxT("m_txtSymptomID;"));
    m_txtSymptomID->SetBackgroundColour(m_colBK);
    item4->Add(m_txtSymptomID, 0, wxALIGN_CENTER_VERTICAL|wxALL, 5);

    wxStaticText* item15 = new wxStaticText(parent, ID_TEXT, 
        wxT("Symptom text:"), wxDefaultPosition, wxDefaultSize, 0);

    item4->Add(item15, 0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxALL, 5);

    m_txtSymptomText = new wxTextCtrl(parent, ID_TEXT_SYMPTOM_TEXT, 
        wxT(""), wxDefaultPosition, wxSize(110,-1), wxTE_READONLY);

    m_txtSymptomText->SetName(wxT("m_txtSymptomText;"));
    m_txtSymptomText->SetBackgroundColour(m_colBK);
    item4->Add(m_txtSymptomText, 0, wxALIGN_CENTER_VERTICAL|wxALL, 5);

    wxStaticText* item17 = new wxStaticText(parent, ID_TEXT, 
        wxT("Downtime alarm:"), wxDefaultPosition, wxDefaultSize, 0);

    item4->Add(item17, 0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxALL, 5);

    m_txtDTAlarm = new wxTextCtrl(parent, ID_TEXT_DT_ALARM, wxT(""), 
        wxDefaultPosition, wxSize(110,-1), wxTE_READONLY);

    m_txtDTAlarm->SetName(wxT("m_txtDTAlarm;"));
    m_txtDTAlarm->SetBackgroundColour(m_colBK);
    item4->Add(m_txtDTAlarm, 0, wxALIGN_CENTER_VERTICAL|wxALL, 5);

    wxStaticText* item19 = new wxStaticText(parent, ID_TEXT, 
        wxT("Down. alarm text:"), wxDefaultPosition, wxDefaultSize, 0);

    item4->Add(item19, 0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxALL, 5);

    m_txtDTAlarmText = new wxTextCtrl(parent, ID_TEXT_DT_ALARM_TEXT, 
        wxT(""), wxDefaultPosition, wxSize(110,-1), wxTE_READONLY);

    m_txtDTAlarmText->SetName(wxT("m_txtDTAlarmText;"));
    m_txtDTAlarmText->SetBackgroundColour(m_colBK);
    item4->Add(m_txtDTAlarmText, 0, wxALIGN_CENTER_VERTICAL|wxALL, 5);

    item3->Add(item4, 0, wxGROW|wxALL, 5);

    wxGridSizer* item21 = new wxGridSizer(2, 10, 0);

    wxStaticText* item22 = new wxStaticText(parent, ID_TEXT, 
        wxT("Downtime data:"), wxDefaultPosition, wxDefaultSize, 0);

    item21->Add(item22, 0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxALL, 5);

    m_txtDTData = new wxTextCtrl(parent, ID_TEXT_DT_DATA, 
        wxT(""), wxDefaultPosition, wxSize(110,-1), wxTE_READONLY);

    m_txtDTData->SetName(wxT("m_txtDTData;"));
    m_txtDTData->SetBackgroundColour(m_colBK);
    item21->Add(m_txtDTData, 0, wxALIGN_CENTER_VERTICAL|wxALL, 5);

    wxStaticText* item24 = new wxStaticText(parent, ID_TEXT, 
        wxT("Last powerdown:"), wxDefaultPosition, wxDefaultSize, 0);

    item21->Add(item24, 0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxALL, 5);

    m_txtLastPD = new wxTextCtrl(parent, ID_TEXT_LAST_PD, 
        wxT(""), wxDefaultPosition, wxSize(110,-1), wxTE_READONLY);
    m_txtLastPD->SetName(wxT("m_txtLastPD;"));
    m_txtLastPD->SetBackgroundColour(m_colBK);
    item21->Add(m_txtLastPD, 0, wxALIGN_CENTER_VERTICAL|wxALL, 5);

    wxStaticText* item26 = new wxStaticText(parent, ID_TEXT, 
        wxT("Powerdown time:"), wxDefaultPosition, wxDefaultSize, 0);

    item21->Add(item26, 0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxALL, 5);

    m_txtPDTime = new wxTextCtrl(parent, ID_TEXT_PD_TIME, wxT(""), 
        wxDefaultPosition, wxSize(110,-1), wxTE_READONLY);

    m_txtPDTime->SetName(wxT("m_txtPDTime;"));
    m_txtPDTime->SetBackgroundColour(m_colBK);
    item21->Add(m_txtPDTime, 0, wxALIGN_CENTER_VERTICAL|wxALL, 5);

    wxStaticText* item28 = new wxStaticText(parent, ID_TEXT, 
        wxT("Cycle counter:"), wxDefaultPosition, wxDefaultSize, 0);

    item21->Add(item28, 0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxALL, 5);

    m_txtCycleCnt = new wxTextCtrl(parent, ID_TEXT_CYCLE_CNT, 
        wxT(""), wxDefaultPosition, wxSize(110,-1), wxTE_READONLY);

    m_txtCycleCnt->SetName(wxT("m_txtCycleCnt;"));
    m_txtCycleCnt->SetBackgroundColour(m_colBK);
    item21->Add(m_txtCycleCnt, 0, wxALIGN_CENTER_VERTICAL|wxALL, 5);

    wxStaticText* item30 = new wxStaticText(parent, ID_TEXT, 
        wxT("Productive state:"), wxDefaultPosition, wxDefaultSize, 0);

    item21->Add(item30, 0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxALL, 5);

    m_txtPrdState = new wxTextCtrl(parent, ID_TEXT_PRD_STATE, 
        wxT(""), wxDefaultPosition, wxSize(110,-1), wxTE_READONLY);

    m_txtPrdState->SetName(wxT("m_txtPrdState;"));
    m_txtPrdState->SetBackgroundColour(m_colBK);
    item21->Add(m_txtPrdState, 0, wxALIGN_CENTER_VERTICAL|wxALL, 5);

    wxStaticText* item32 = new wxStaticText(parent, ID_TEXT, 
        wxT("Equipment model:"), wxDefaultPosition, wxDefaultSize, 0);

    item21->Add(item32, 0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxALL, 5);

    m_txtEqpModel = new wxTextCtrl(parent, ID_TEXT_EQP_MODEL, 
        wxT(""), wxDefaultPosition, wxSize(110,-1), wxTE_READONLY);

    m_txtEqpModel->SetName(wxT("m_txtEqpModel;"));
    m_txtEqpModel->SetBackgroundColour(m_colBK);
    item21->Add(m_txtEqpModel, 0, wxALIGN_CENTER_VERTICAL|wxALL, 5);

    wxStaticText* item34 = new wxStaticText(parent, ID_TEXT, 
        wxT("Equip. serial num:"), wxDefaultPosition, wxDefaultSize, 0);

    item21->Add(item34, 0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxALL, 5);

    m_txtEqpSerNum = new wxTextCtrl(parent, ID_TEXT_EQP_SERNUM, 
        wxT(""), wxDefaultPosition, wxSize(110,-1), wxTE_READONLY);

    m_txtEqpSerNum->SetName(wxT("m_txtEqpSerNum;"));
    m_txtEqpSerNum->SetBackgroundColour(m_colBK);

    item21->Add(m_txtEqpSerNum, 0, wxALIGN_CENTER_VERTICAL|wxALL, 5);

    wxStaticText* item36 = new wxStaticText(parent, ID_TEXT, 
        wxT("Equipment name:"), wxDefaultPosition, wxDefaultSize, 0);

    item21->Add(item36, 0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxALL, 5);

    m_txtEqpName = new wxTextCtrl(parent, ID_TEXT_EQP_NAME, 
        wxT(""), wxDefaultPosition, wxSize(110,-1), 0);

    m_txtEqpName->SetName(wxT("m_txtEqpName"));
    m_txtEqpName->SetMaxLength(MAX_EQUIP_NAME_STR);

    item21->Add(m_txtEqpName, 0, wxALIGN_CENTER_VERTICAL|wxALL, 5);

    item3->Add(item21, 0, wxGROW|wxALL, 5);

    item1->Add(item3, 0, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, 5);

    item0->Add(item1, 0, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, 5);

    if (bSetSizer)
    {
        parent->SetSizer(item0);
        if (bFit)
            item0->SetSizeHints(parent);
    }

    return item0;
}

wxSizer* SheetARAMSDlg::PropARAMSAccum(wxWindow* parent, 
                                       bool bFit, bool bSetSizer)
{
    wxBoxSizer* item0 = new wxBoxSizer(wxVERTICAL);

    wxStaticBox* item2 = new wxStaticBox(parent, -1, wxT(""));
    wxStaticBoxSizer* item1 = new wxStaticBoxSizer(item2, wxVERTICAL);

    wxFlexGridSizer* item3 = new wxFlexGridSizer(4, 0, 0);

    wxStaticText* item4 = new wxStaticText(parent, ID_TEXT, 
        wxT("Accum. reset time:"), wxDefaultPosition, wxDefaultSize, 0);

    item3->Add(item4, 0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxALL, 5);

    m_txtAccumReset = new wxTextCtrl(parent, ID_TEXT_ACCUM_RESET, 
        wxT(""), wxDefaultPosition, wxSize(120,-1), wxTE_READONLY);

    m_txtAccumReset->SetName(wxT("m_txtAccumReset;"));
    m_txtAccumReset->SetBackgroundColour(m_colBK);
    item3->Add(m_txtAccumReset, 0, wxALIGN_CENTER_VERTICAL|wxALL, 5);

    wxStaticText* item6 = new wxStaticText(parent, ID_TEXT, 
        wxT("Last state change:"), wxDefaultPosition, wxDefaultSize, 0);

    item3->Add(item6, 0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxALL, 5);

    m_txtARAMSLastStCh = new wxTextCtrl(parent, ID_TEXT_ARAMS_LAST_CHANGE, 
        wxT(""), wxDefaultPosition, wxSize(120,-1), wxTE_READONLY);

    m_txtARAMSLastStCh->SetName(wxT("m_txtARAMSLastStCh;"));
    m_txtARAMSLastStCh->SetBackgroundColour(m_colBK);
    item3->Add(m_txtARAMSLastStCh, 0, wxALIGN_CENTER_VERTICAL|wxALL, 5);

    item1->Add(item3, 0, 
        wxGROW|wxALIGN_CENTER_VERTICAL|wxLEFT|wxRIGHT|wxTOP, 5);

    wxStaticBox* item9 = new wxStaticBox(parent, -1, wxT("Timers (min)"));
    wxStaticBoxSizer* item8 = new wxStaticBoxSizer(item9, wxVERTICAL);

    wxGridSizer* item10 = new wxGridSizer(2, 0, 0);

    wxFlexGridSizer* item11 = new wxFlexGridSizer(2, 0, 0);

    wxStaticText* item12 = new wxStaticText(parent, ID_TEXT, 
        wxT("   Time in PRD:"), wxDefaultPosition, wxDefaultSize, 0);

    item11->Add(item12, 0, 
        wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxLEFT|wxRIGHT|wxTOP, 5);

    m_txtPRDTime = new wxTextCtrl(parent, ID_TEXT_PRD_TIME, 
        wxT(""), wxDefaultPosition, wxSize(110,-1), 0);

    m_txtPRDTime->SetName(wxT("m_txtPRDTime"));
    m_txtPRDTime->SetMaxLength(10);
    item11->Add(m_txtPRDTime, 0, 
        wxALIGN_CENTER_VERTICAL|wxLEFT|wxRIGHT|wxTOP, 5);

    wxStaticText* item14 = new wxStaticText(parent, ID_TEXT, 
        wxT("   Time in SBY:"), wxDefaultPosition, wxDefaultSize, 0);

    item11->Add(item14, 0, 
        wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxLEFT|wxRIGHT|wxTOP, 5);

    m_txtSBYTime = new wxTextCtrl(parent, ID_TEXT_SBY_TIME, 
        wxT(""), wxDefaultPosition, wxSize(110,-1), 0);

    m_txtSBYTime->SetName(wxT("m_txtSBYTime"));
    m_txtSBYTime->SetMaxLength(10);
    item11->Add(m_txtSBYTime, 0, 
        wxALIGN_CENTER_VERTICAL|wxLEFT|wxRIGHT|wxTOP, 5);
    
    wxStaticText* item16 = new wxStaticText(parent, ID_TEXT, 
        wxT("   Time in ENG:"), wxDefaultPosition, wxDefaultSize, 0);

    item11->Add(item16, 0, 
        wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxLEFT|wxRIGHT|wxTOP, 5);

    m_txtENGTime = new wxTextCtrl(parent, ID_TEXT_ENG_TIME, 
        wxT(""), wxDefaultPosition, wxSize(110,-1), 0);

    m_txtENGTime->SetName(wxT("m_txtENGTime"));
    m_txtENGTime->SetMaxLength(10);
    item11->Add(m_txtENGTime, 0, 
        wxALIGN_CENTER_VERTICAL|wxLEFT|wxRIGHT|wxTOP, 5);

    wxStaticText* item18 = new wxStaticText(parent, ID_TEXT, 
        wxT("   Time in SDT:"), wxDefaultPosition, wxDefaultSize, 0);

    item11->Add(item18, 0, 
        wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxLEFT|wxRIGHT|wxTOP, 5);

    m_txtSDTTime = new wxTextCtrl(parent, ID_TEXT_SDT_TIME, 
        wxT(""), wxDefaultPosition, wxSize(110,-1), 0);

    m_txtSDTTime->SetName(wxT("m_txtSDTTime"));
    m_txtSDTTime->SetMaxLength(10);
    item11->Add(m_txtSDTTime, 0, 
        wxALIGN_CENTER_VERTICAL|wxLEFT|wxRIGHT|wxTOP, 5);

    wxStaticText* item20 = new wxStaticText(parent, ID_TEXT, 
        wxT("   Time in UDT:"), wxDefaultPosition, wxDefaultSize, 0);

    item11->Add(item20, 0, 
        wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxLEFT|wxRIGHT|wxTOP, 5);

    m_txtUDTTime = new wxTextCtrl(parent, ID_TEXT_UDT_TIME, 
        wxT(""), wxDefaultPosition, wxSize(110,-1), 0);

    m_txtUDTTime->SetName(wxT("m_txtUDTTime"));
    m_txtUDTTime->SetMaxLength(10);
    item11->Add(m_txtUDTTime, 0, 
        wxALIGN_CENTER_VERTICAL|wxLEFT|wxRIGHT|wxTOP, 5);

    wxStaticText* item22 = new wxStaticText(parent, ID_TEXT, 
        wxT("   Time in NST:"), wxDefaultPosition, wxDefaultSize, 
        wxALIGN_RIGHT);

    item11->Add(item22, 0, 
        wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxLEFT|wxRIGHT|wxTOP, 5);

    m_txtNSTTime = new wxTextCtrl(parent, ID_TEXT_NST_TIME, 
        wxT(""), wxDefaultPosition, wxSize(110,-1), 0);

    m_txtNSTTime->SetName(wxT("m_txtNSTTime"));
    m_txtNSTTime->SetMaxLength(10);
    item11->Add(m_txtNSTTime, 0, 
        wxALIGN_CENTER_VERTICAL|wxLEFT|wxRIGHT|wxTOP, 5);

    item10->Add(item11, 0, wxGROW|wxLEFT|wxRIGHT, 5);

    wxFlexGridSizer* item24 = new wxFlexGridSizer(2, 2, 0);

    wxStaticText* item25 = new wxStaticText(parent, ID_TEXT, 
        wxT("Time in DT/x100:"), wxDefaultPosition, wxDefaultSize, 0);

    item24->Add(item25, 0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxALL, 5);

    m_txtDTx100Time = new wxTextCtrl(parent, ID_TEXT_DTx100_TIME, 
        wxT(""), wxDefaultPosition, wxSize(110,-1), 0);

    m_txtDTx100Time->SetName(wxT("m_txtDTx100Time"));
    m_txtDTx100Time->SetMaxLength(10);
    item24->Add(m_txtDTx100Time, 0, wxALIGN_CENTER_VERTICAL|wxALL, 5);

    wxStaticText* item27 = new wxStaticText(parent, ID_TEXT, 
        wxT("Time in DT/x200:"), wxDefaultPosition, wxDefaultSize, 0);

    item24->Add(item27, 0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxALL, 5);

    m_txtDTx200Time = new wxTextCtrl(parent, ID_TEXT_DTx200_TIME, 
        wxT(""), wxDefaultPosition, wxSize(110,-1), 0);

    m_txtDTx200Time->SetName(wxT("m_txtDTx200Time"));
    m_txtDTx200Time->SetMaxLength(10);
    item24->Add(m_txtDTx200Time, 0, wxALIGN_CENTER_VERTICAL|wxALL, 5);

    wxStaticText* item29 = new wxStaticText(parent, ID_TEXT, 
        wxT("Time in DT/x600:"), wxDefaultPosition, wxDefaultSize, 0);

    item24->Add(item29, 0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxALL, 5);

    m_txtDTx600Time = new wxTextCtrl(parent, ID_TEXT_DTx600_TIME, 
        wxT(""), wxDefaultPosition, wxSize(110,-1), 0);

    m_txtDTx600Time->SetName(wxT("m_txtDTx600Time"));
    m_txtDTx600Time->SetMaxLength(10);
    item24->Add(m_txtDTx600Time, 0, wxALIGN_CENTER_VERTICAL|wxALL, 5);

    wxStaticText* item31 = new wxStaticText(parent, ID_TEXT, 
        wxT("Time in UDT/5300:"), wxDefaultPosition, wxDefaultSize, 0);

    item24->Add(item31, 0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxALL, 5);

    m_txtUDT5300Time = new wxTextCtrl(parent, ID_TEXT_UDT5300_TIME, 
        wxT(""), wxDefaultPosition, wxSize(110,-1), 0);

    m_txtUDT5300Time->SetName(wxT("m_txtUDT5300Time"));
    m_txtUDT5300Time->SetMaxLength(10);
    item24->Add(m_txtUDT5300Time, 0, wxALIGN_CENTER_VERTICAL|wxALL, 5);

    wxStaticText* item33 = new wxStaticText(parent, ID_TEXT, 
        wxT("Time in UDT/5400:"), wxDefaultPosition, wxDefaultSize, 0);

    item24->Add(item33, 0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxALL, 5);

    m_txtUDT5400Time = new wxTextCtrl(parent, ID_TEXT_UDT5400_TIME, 
        wxT(""), wxDefaultPosition, wxSize(110,-1), 0);

    m_txtUDT5400Time->SetName(wxT("m_txtUDT5400Time"));
    m_txtUDT5400Time->SetMaxLength(10);
    item24->Add(m_txtUDT5400Time, 0, wxALIGN_CENTER_VERTICAL|wxALL, 5);

    item10->Add(item24, 0, wxGROW|wxLEFT|wxRIGHT, 5);

    item8->Add(item10, 0, wxGROW|wxALIGN_CENTER_VERTICAL, 5);

    item1->Add(item8, 0, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, 5);

    wxStaticBox* item36 = new wxStaticBox(parent, -1, wxT("Counters"));
    wxStaticBoxSizer* item35 = new wxStaticBoxSizer(item36, wxVERTICAL);

    wxGridSizer* item37 = new wxGridSizer(2, 0, 0);

    wxFlexGridSizer* item38 = new wxFlexGridSizer(2, 0, 0);

    wxStaticText* item39 = new wxStaticText(parent, ID_TEXT, 
        wxT("Interrup. PRD:"), wxDefaultPosition, wxDefaultSize, 0);

    item38->Add(item39, 0, 
        wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxLEFT|wxRIGHT|wxTOP, 5);

    m_txtIntPRD = new wxTextCtrl(parent, ID_TEXT_INT_PRD, 
        wxT(""), wxDefaultPosition, wxSize(110,-1), 0);

    m_txtIntPRD->SetName(wxT("m_txtIntPRD"));
    m_txtIntPRD->SetMaxLength(10);
    item38->Add(m_txtIntPRD, 0, 
        wxALIGN_CENTER_VERTICAL|wxLEFT|wxRIGHT|wxTOP, 5);

    wxStaticText* item41 = new wxStaticText(parent, ID_TEXT, 
        wxT("DT events:"), wxDefaultPosition, wxDefaultSize, 0);

    item38->Add(item41, 0, 
        wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxLEFT|wxRIGHT|wxTOP, 5);
    
    m_txtDTEvents = new wxTextCtrl(parent, ID_TEXT_DT_EVENTS, 
        wxT(""), wxDefaultPosition, wxSize(110,-1), 0);

    m_txtDTEvents->SetName(wxT("m_txtDTEvents"));
    m_txtDTEvents->SetMaxLength(10);
    item38->Add(m_txtDTEvents, 0, 
        wxALIGN_CENTER_VERTICAL|wxLEFT|wxRIGHT|wxTOP, 5);

    wxStaticText* item43 = new wxStaticText(parent, ID_TEXT, 
        wxT("Eqp. interrup:"), wxDefaultPosition, wxDefaultSize, 0);

    item38->Add(item43, 0, 
        wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxLEFT|wxRIGHT|wxTOP, 5);

    m_txtEqpInt = new wxTextCtrl(parent, ID_TEXT_EQP_INT, 
        wxT(""), wxDefaultPosition, wxSize(110,-1), 0);

    m_txtEqpInt->SetName(wxT("m_txtEqpInt"));
    m_txtEqpInt->SetMaxLength(10);
    item38->Add(m_txtEqpInt, 0, 
        wxALIGN_CENTER_VERTICAL|wxLEFT|wxRIGHT|wxTOP, 5);

    item37->Add(item38, 0, wxGROW|wxLEFT|wxRIGHT|wxBOTTOM, 5);

    wxFlexGridSizer* item45 = new wxFlexGridSizer(2, 0, 0);

    wxStaticText* item46 = new wxStaticText(parent, ID_TEXT, 
        wxT("Total failures:"), wxDefaultPosition, wxDefaultSize, 0);

    item45->Add(item46, 0, 
        wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxLEFT|wxRIGHT|wxTOP, 5);

    m_txtTotalFailures = new wxTextCtrl(parent, ID_TEXT_TOTAL_FAILURES, 
        wxT(""), wxDefaultPosition, wxSize(110,-1), 0);

    m_txtTotalFailures->SetName(wxT("m_txtTotalFailures"));
    m_txtTotalFailures->SetMaxLength(10);
    item45->Add(m_txtTotalFailures, 0, 
        wxALIGN_CENTER_VERTICAL|wxLEFT|wxRIGHT|wxTOP, 5);

    wxStaticText* item48 = new wxStaticText(parent, ID_TEXT, 
        wxT("Eqp. failures:"), wxDefaultPosition, wxDefaultSize, 0);

    item45->Add(item48, 0, 
        wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxLEFT|wxRIGHT|wxTOP, 5);

    m_txtEqpFailures = new wxTextCtrl(parent, ID_TEXT_EQP_FAILURES, 
        wxT(""), wxDefaultPosition, wxSize(110,-1), 0);

    m_txtEqpFailures->SetName(wxT("m_txtEqpFailures"));
    m_txtEqpFailures->SetMaxLength(10);
    item45->Add(m_txtEqpFailures, 0, 
        wxALIGN_CENTER_VERTICAL|wxLEFT|wxRIGHT|wxTOP, 5);

    m_btnResetAccum = new wxButton(parent, ID_BUTTON_RESET_ACCUM, 
        wxT("Reset accums."), wxDefaultPosition, wxDefaultSize, 0);

    m_btnResetAccum->SetName(wxT("m_btnResetAccum"));
    item45->Add(m_btnResetAccum, 0, 
        wxGROW|wxALIGN_CENTER_VERTICAL|wxLEFT|wxRIGHT|wxTOP, 5);

    m_btnUpdateAccum = new wxButton(parent, ID_BUTTON_UPDATE_ACCUM, 
        wxT("Update"), wxDefaultPosition, wxDefaultSize, 0);

    m_btnUpdateAccum->SetName(wxT("m_btnUpdateAccum"));
    item45->Add(m_btnUpdateAccum, 0, 
        wxGROW|wxALIGN_CENTER_VERTICAL|wxLEFT|wxRIGHT|wxTOP, 5);

    item37->Add(item45, 0, wxGROW|wxLEFT|wxRIGHT|wxBOTTOM, 5);

    item35->Add(item37, 0, wxGROW|wxALIGN_CENTER_VERTICAL, 5);

    item1->Add(item35, 0, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, 5);

    item0->Add(item1, 0, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, 5);

    if (bSetSizer)
    {
        parent->SetSizer(item0);
        if (bFit)
            item0->SetSizeHints(parent);
    }

    return item0;
}

wxSizer* SheetARAMSDlg::PropARAMSMeas(wxWindow* parent, 
                                      bool bFit, bool bSetSizer)
{
    wxBoxSizer* item0 = new wxBoxSizer(wxVERTICAL);

    wxStaticBox* item2 = new wxStaticBox(parent, -1, wxT(""));
    wxStaticBoxSizer* item1 = new wxStaticBoxSizer(item2, wxVERTICAL);

    wxGridSizer* item3 = new wxGridSizer(1, 0, 0);

    //calculate vertical size as a multiplier of default font size
    wxFont guiFont = wxSystemSettings::GetFont(wxSYS_DEFAULT_GUI_FONT);

#ifdef __WXMSW__
    const unsigned int uiHeight = 37;
#else
    const unsigned int uiHeight = 37;
#endif

    m_lstRAM = new wxListCtrl(parent, ID_LISTCTRL_RAM, 
        wxDefaultPosition, wxSize(480, guiFont.GetPointSize() * uiHeight), 
        wxLC_REPORT|wxLC_SINGLE_SEL|wxSUNKEN_BORDER);

    m_lstRAM->SetName(wxT("m_lstRAM"));
    item3->Add(m_lstRAM, 0, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, 5);

    item1->Add(item3, 0, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, 5);

    wxFlexGridSizer* item5 = new wxFlexGridSizer(1, 0, 0);

    m_btnUpdateRAM = new wxButton(parent, ID_BUTTON_UPDATE_RAM, 
        wxT("Update"), wxDefaultPosition, wxDefaultSize, 0);

    m_btnUpdateRAM->SetName(wxT("m_btnUpdateRAM"));
    item5->Add(m_btnUpdateRAM, 0, wxALIGN_CENTER|wxLEFT|wxRIGHT, 5);

    item1->Add(item5, 0, 
        wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxLEFT|wxRIGHT|wxBOTTOM, 5);

    item0->Add(item1, 0, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, 5);

    if (bSetSizer)
    {
        parent->SetSizer(item0);
        if (bFit)
            item0->SetSizeHints(parent);
    }

    return item0;
}

wxSizer* SheetARAMSDlg::PropARAMSConf(wxWindow* parent, 
                                      bool bFit, bool bSetSizer)
{
    wxBoxSizer* item0 = new wxBoxSizer(wxVERTICAL);

    wxStaticBox* item2 = new wxStaticBox(parent, -1, wxT(""));
    wxStaticBoxSizer* item1 = new wxStaticBoxSizer(item2, wxVERTICAL);

    wxGridSizer* item3 = new wxGridSizer(3, 0, 0);

    wxStaticBox* item5 = new wxStaticBox(parent, -1, 
        wxT("ENGINEERING interrupt"));
    wxStaticBoxSizer* item4 = new wxStaticBoxSizer(item5, wxVERTICAL);

    wxGridSizer* item6 = new wxGridSizer(1, 0, 0);

    m_rbENGIntDis = new wxRadioButton(parent, ID_RB_ENG_INT_DIS, 
        wxT("Disable"), wxDefaultPosition, wxDefaultSize, wxRB_GROUP);

    m_rbENGIntDis->SetName(wxT("m_rbENGIntDis"));
    item6->Add(m_rbENGIntDis, 0, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, 5);

    m_rbENGIntEna = new wxRadioButton(parent, ID_RB_ENG_INT_ENA, 
        wxT("Enable"), wxDefaultPosition, wxDefaultSize, 0);

    m_rbENGIntEna->SetName(wxT("m_rbENGIntEna"));
    item6->Add(m_rbENGIntEna, 0, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, 5);

    item4->Add(item6, 0, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, 10);

    item3->Add(item4, 0, wxGROW|wxALL, 5);

    wxStaticBox* item10 = new wxStaticBox(parent, -1, 
        wxT("ENGINEERING recovery"));

    wxStaticBoxSizer* item9 = new wxStaticBoxSizer(item10, wxVERTICAL);

    wxGridSizer* item11 = new wxGridSizer(1, 0, 0);

    m_rbENGRecDis = new wxRadioButton(parent, ID_RB_ENG_REC_DIS, 
        wxT("Disable"), wxDefaultPosition, wxDefaultSize, wxRB_GROUP);

    m_rbENGRecDis->SetName(wxT("m_rbENGRecDis"));
    item11->Add(m_rbENGRecDis, 0, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, 5);

    m_rbENGRecEna = new wxRadioButton(parent, ID_RB_ENG_REC_ENA, 
        wxT("Enable"), wxDefaultPosition, wxDefaultSize, 0);

    m_rbENGRecEna->SetName(wxT("m_rbENGRecEna"));
    item11->Add(m_rbENGRecEna, 0, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, 5);

    item9->Add(item11, 0, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, 10);

    item3->Add(item9, 0, wxGROW|wxALL, 5);

    wxStaticBox* item15 = new wxStaticBox(parent, -1, 
        wxT("PRODUCTIVE recovery"));

    wxStaticBoxSizer* item14 = new wxStaticBoxSizer(item15, wxVERTICAL);

    wxGridSizer* item16 = new wxGridSizer(1, 0, 0);

    m_rbPRDRecDis = new wxRadioButton(parent, ID_RB_PRD_REC_DIS, 
        wxT("Disable"), wxDefaultPosition, wxDefaultSize, wxRB_GROUP);

    m_rbPRDRecDis->SetName(wxT("m_rbPRDRecDis"));
    item16->Add(m_rbPRDRecDis, 0, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, 5);

    m_rbPRDRecEna = new wxRadioButton(parent, ID_RB_PRD_REC_ENA, 
        wxT("Enable"), wxDefaultPosition, wxDefaultSize, 0);

    m_rbPRDRecEna->SetName(wxT("m_rbPRDRecEna"));
    item16->Add(m_rbPRDRecEna, 0, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, 5);

    item14->Add(item16, 0, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, 10);

    item3->Add(item14, 0, wxGROW|wxALL, 5);

    item1->Add(item3, 0, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, 5);

    item1->Add(20, 0, 0, wxGROW|wxALIGN_CENTER_VERTICAL, 5);

    wxGridSizer* item19 = new wxGridSizer(2, 0, 0);

    wxStaticBox* item21 = new wxStaticBox(parent, -1, wxT("STANDBY recovery"));
    wxStaticBoxSizer* item20 = new wxStaticBoxSizer(item21, wxVERTICAL);

    wxGridSizer* item22 = new wxGridSizer(1, 0, 0);

    m_rbSBYRecDis = new wxRadioButton(parent, ID_RB_SBY_REC_DIS, 
        wxT("Disable"), wxDefaultPosition, wxDefaultSize, wxRB_GROUP);

    m_rbSBYRecDis->SetName(wxT("m_rbSBYRecDis"));
    item22->Add(m_rbSBYRecDis, 0, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, 5);

    m_rbSBYRecEna = new wxRadioButton(parent, ID_RB_SBY_REC_ENA, 
        wxT("Enable"), wxDefaultPosition, wxDefaultSize, 0);

    m_rbSBYRecEna->SetName(wxT("m_rbSBYRecEna"));
    item22->Add(m_rbSBYRecEna, 0, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, 5);

    item20->Add(item22, 0, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, 10);

    item19->Add(item20, 0, wxGROW|wxALL, 5);

    wxStaticBox* item26 = new wxStaticBox(parent, -1, wxT("Powerup state"));
    wxStaticBoxSizer* item25 = new wxStaticBoxSizer(item26, wxVERTICAL);

    wxGridSizer* item27 = new wxGridSizer(1, 0, 0);

    m_rbPowerupSBY = new wxRadioButton(parent, ID_RB_POWERUP_SBY, 
        wxT("STANDBY"), wxDefaultPosition, wxDefaultSize, wxRB_GROUP);

    m_rbPowerupSBY->SetName(wxT("m_rbPowerupSBY"));
    item27->Add(m_rbPowerupSBY, 0, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, 5);

    m_rbPowerupUDT = new wxRadioButton(parent, ID_RB_POWERUP_UDT, 
        wxT("UNSCHEDULED DOWNTIME"), wxDefaultPosition, wxDefaultSize, 0);

    m_rbPowerupUDT->SetName(wxT("m_rbPowerupUDT"));
    item27->Add(m_rbPowerupUDT, 0, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, 5);

    item25->Add(item27, 0, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, 10);

    item19->Add(item25, 0, wxGROW|wxALL, 5);

    item1->Add(item19, 0, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, 5);

    item1->Add(20, 0, 0, wxGROW|wxALIGN_CENTER_VERTICAL, 5);

    wxGridSizer* item30 = new wxGridSizer(1, 0, 0);

    wxStaticBox* item32 = new wxStaticBox(parent, -1, wxT("Substate select"));
    wxStaticBoxSizer* item31 = new wxStaticBoxSizer(item32, wxVERTICAL);

    wxGridSizer* item33 = new wxGridSizer(1, 0, 0);

    m_rbSubstSelDis = new wxRadioButton(parent, ID_RB_SUBST_SEL_DIS, 
        wxT("Disable selection of susbstates of STANDBY and PRODUCTIVE"), 
        wxDefaultPosition, wxDefaultSize, wxRB_GROUP);

    m_rbSubstSelDis->SetName(wxT("m_rbSubstSelDis"));
    item33->Add(m_rbSubstSelDis, 0, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, 5);

    m_rbSubstSelEna = new wxRadioButton(parent, ID_RB_SUBST_SEL_ENA, 
        wxT("Enable selection of susbstates of STANDBY and PRODUCTIVE"), 
        wxDefaultPosition, wxDefaultSize, 0);

    m_rbSubstSelEna->SetName(wxT("m_rbSubstSelEna"));
    item33->Add(m_rbSubstSelEna, 0, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, 5);

    item31->Add(item33, 0, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, 10);

    item30->Add(item31, 0, wxGROW|wxALL, 5);

    item1->Add(item30, 0, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, 5);

    item0->Add(item1, 0, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, 5);

    if (bSetSizer)
    {
        parent->SetSizer(item0);
        if (bFit)
            item0->SetSizeHints(parent);
    }

    return item0;
}


