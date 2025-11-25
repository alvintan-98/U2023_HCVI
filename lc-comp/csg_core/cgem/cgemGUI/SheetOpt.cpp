//-----------------------------------------------------------------------------
//
//  Workfile:       SheetOpt.cpp
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        30/4/2006 (dd/mm/yyyy)
//
//  Author:         Armen Margaryan
//
//  Description:    Application's options dialog.
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           30/4/2006
//  Author:         Armen Margaryan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------

#include "wxprec.h"
#include "SheetOpt.h"
#include "cgemGUIid.h"
#include "cgemGUIFrm.h"

#include "wx/sysopt.h"
#include "wx/notebook.h"

#include "CfgEquip.h"

using namespace cgem;
using namespace amcl::mt;

namespace
{
};

int SheetOpt::m_iCurPage = 0;

IMPLEMENT_CLASS(SheetOpt, wxDialog)
BEGIN_EVENT_TABLE(SheetOpt, wxDialog)
    EVT_BUTTON(wxID_OK, SheetOpt::onOK)
    
    //PropGEMStartup
    EVT_RADIOBUTTON(ID_RB_COMM_DIS, SheetOpt::onButtonCommDis)
    EVT_RADIOBUTTON(ID_RB_COMM_ENA, SheetOpt::onButtonCommEna)
    
    EVT_RADIOBUTTON(ID_RB_CTRL_ONL, SheetOpt::onButtonCtrlOnl)
    EVT_RADIOBUTTON(ID_RB_CTRL_OFF, SheetOpt::onButtonCtrlOff)

    EVT_RADIOBUTTON(ID_RB_OFFS_EQP_OFF,  SheetOpt::onButtonCtrlOffSEqpOff)
    EVT_RADIOBUTTON(ID_RB_OFFS_ATT_ONL,  SheetOpt::onButtonCtrlOffSAttOnl)
    EVT_RADIOBUTTON(ID_RB_OFFS_HOST_OFF, SheetOpt::onButtonCtrlOffSHostOff)

    EVT_RADIOBUTTON(ID_RB_ONS_ONL_REM, SheetOpt::onButtonSOnlRem)
    EVT_RADIOBUTTON(ID_RB_ONS_ONL_LOC, SheetOpt::onButtonSOnlLoc)

    EVT_RADIOBUTTON(ID_RB_ONFS_EQP_OFF, SheetOpt::onButtonOnFSEqpOff)
    EVT_RADIOBUTTON(ID_RB_ONFS_HOST_OFF, SheetOpt::onButtonOnFSHostOff)

    //PropGEMOther
    EVT_RADIOBUTTON(ID_RB_SPOOL_USE, SheetOpt::onButtonSpoolUse)
    EVT_RADIOBUTTON(ID_RB_SPOOL_DIS, SheetOpt::onButtonSpoolDis)

    EVT_CHECKBOX(ID_CHECKBOX_OVR_SPOOL, SheetOpt::onButtonOverSpool)
    
    EVT_CHECKBOX(ID_CHECKBOX_WBIT_S6, SheetOpt::onButtonWBitS6)

    EVT_CHECKBOX(ID_CHECKBOX_ANNO_REP, SheetOpt::onButtonAnnoRep)

    EVT_CHECKBOX(ID_CHECKBOX_WBIT_S5, SheetOpt::onButtonWBitS5)

    EVT_RADIOBUTTON(ID_RB_12BYTE, SheetOpt::onButton12Byte)
    EVT_RADIOBUTTON(ID_RB_16BYTE, SheetOpt::onButton16Byte)

    //PropGEMLog
    EVT_RADIOBUTTON(ID_RB_FILELOG_ENA, SheetOpt::onButtonFileLogEna)
    EVT_RADIOBUTTON(ID_RB_FILELOG_DIS, SheetOpt::onButtonFileLogDis)

    EVT_CHECKBOX(ID_CHECKBOX_OVR_FILE_LOG, SheetOpt::onButtonOverFileLog)

    EVT_RADIOBUTTON(ID_RB_SCRLOG_ENA, SheetOpt::onButtonScrLogEna)
    EVT_RADIOBUTTON(ID_RB_SCRLOG_DIS, SheetOpt::onButtonScrLogDis)

    EVT_CHECKBOX(ID_CHECKBOX_LOG_SEND_RECEIVE, SheetOpt::onButtonLogSendRecv)

END_EVENT_TABLE()

SheetOpt::SheetOpt(cgemGUIFrm* parent)
    : wxDialog(parent, wxID_ANY, wxString(_T("cgemGUI options")),
           wxDefaultPosition, wxDefaultSize, 
           wxDEFAULT_DIALOG_STYLE)
    , m_pParent(parent)
    , m_pDrv(parent->getGEM())
{
    memset(&m_OriginalData, 0, sizeof(m_OriginalData));
    memset(&m_UserData, 0, sizeof(m_OriginalData));

    //wxSystemOptions::SetOption(wxT("msw.notebook.themed-background"), 0);
    InitView(this);

    //init arrays of wxRadioButton's in PropGEMStartup
    m_rbComm.push_back(m_rbCommDis);
    m_rbComm.push_back(m_rbCommEna);

    m_rbCtrl.push_back(m_rbCtrlOnl);
    m_rbCtrl.push_back(m_rbCtrlOff);

    m_rbOffS.push_back(m_rbOffSEqpOff);
    m_rbOffS.push_back(m_rbOffSAttOnl);
    m_rbOffS.push_back(m_rbOffSHostOff);

    m_rbOnS.push_back(m_rbOnSOnlRem);
    m_rbOnS.push_back(m_rbOnSOnlLoc);
    
    m_rbOnFS.push_back(m_rbOnFSEqpOff);
    m_rbOnFS.push_back(m_rbOnFSHostOff);

    //init arrays of wxRadioButton's in PropGEMOther
    m_rbSpool.push_back(m_rbSpoolUse);
    m_rbSpool.push_back(m_rbSpoolDis);

    m_rbClock.push_back(m_rb12Byte);
    m_rbClock.push_back(m_rb16Byte);

    //init arrays of wxRadioButton's in PropGEMLog
    m_rbFileLog.push_back(m_rbFileLogEna);
    m_rbFileLog.push_back(m_rbFileLogDis);

    m_rbScrLog.push_back(m_rbScrLogEna);
    m_rbScrLog.push_back(m_rbScrLogDis);

    initPropGEMStartup();
    initPropGEMOther();
    initPropGEMLog();

    //restore the current page
    m_NoteBook->SetSelection(m_iCurPage);
}

SheetOpt::~SheetOpt(void)
{

}

int SheetOpt::getRBValue(const std::vector<wxRadioButton*>& vecRB)
{
    int i = -1;
    
    int iSize = (int)vecRB.size();
    for(i = 0; i < iSize; ++i)
    {
        if(vecRB[i]->GetValue())
        {
            break;
        }
    }
    return i;
}

void SheetOpt::setRBValue(std::vector<wxRadioButton*>& vecRB, int iValue)
{
    int iSize = (int)vecRB.size();
    for(int i = 0; i < iSize; ++i)
    {
        vecRB[i]->SetValue(iValue == i);
    }
}

bool SheetOpt::isValidInt(const wxString& sVal, int iMin, int iMax, int& iVal)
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

bool SheetOpt::isValidUInt(const wxString& sVal, unsigned int uiMin, 
                           unsigned int uiMax, unsigned int& uiVal)
{
    unsigned int uiValTemp = 0;
    if(!str2uint(sVal.c_str(), uiValTemp))
    {
        return false;        
    }    

    if(uiValTemp < uiMin || uiValTemp > uiMax)
    {
        return false;
    }

    uiVal = uiValTemp;

    return true;
}

void SheetOpt::warnInvalidInt(int iMin, int iMax)
{
    wxString sMsg;
    sMsg.Printf("Please enter an integer between %d and %d.", iMin, iMax);
    wxMessageBox(sMsg, g_szAPPNAME, wxICON_EXCLAMATION);
}

void SheetOpt::warnInvalidUInt(unsigned int uiMin, unsigned int uiMax)
{
    wxString sMsg;
    sMsg.Printf("Please enter an integer between %u and %u.", uiMin, uiMax);
    wxMessageBox(sMsg, g_szAPPNAME, wxICON_EXCLAMATION);
}

void SheetOpt::initPropGEMStartup()
{
    try
    {
        //---------------------------------------------------------------------
        m_pDrv->getCfg()->getVarValue("GemInitCommState", 
            &m_OriginalData.m_InitCommState);

        //0 = Disabled
        //1 = Enabled
        setRBValue(m_rbComm, m_OriginalData.m_InitCommState);

        //---------------------------------------------------------------------
        m_pDrv->getCfg()->getVarValue("GemInitControlState", 
            &m_OriginalData.m_InitControlState);

        if(m_OriginalData.m_InitControlState == 2)
        {
            //Online
            setRBValue(m_rbCtrl, 0);
        }
        else
        {
            //Offline
            setRBValue(m_rbCtrl, 1);
        }

        
        //---------------------------------------------------------------------
        m_pDrv->getCfg()->getVarValue("GemOfflineSubstate", 
            &m_OriginalData.m_OffLineSubstate);

        if (m_OriginalData.m_OffLineSubstate == cgEquipOffline)
        {
            setRBValue(m_rbOffS, 0);
        }
        else if (m_OriginalData.m_OffLineSubstate == cgAttemptOnline)
        {
            setRBValue(m_rbOffS, 1);
        }
        else if (m_OriginalData.m_OffLineSubstate == cgHostOffline)
        {
            setRBValue(m_rbOffS, 2);
        }
        else
        {
            setRBValue(m_rbOffS, -1);
        }

        //---------------------------------------------------------------------
        m_pDrv->getCfg()->getVarValue("GemOnlineSubstate", 
            &m_OriginalData.m_OnlineSubstate);

        if (m_OriginalData.m_OnlineSubstate == cgOnlineRemote)
        {
            setRBValue(m_rbOnS, 0);
        }
        else if (m_OriginalData.m_OnlineSubstate == cgOnlineLocal)
        {
            setRBValue(m_rbOnS, 1);
        }
        else
        {
            setRBValue(m_rbOnS, -1);
        }

        //---------------------------------------------------------------------
        m_pDrv->getCfg()->getVarValue("GemOnlineFailed", 
            &m_OriginalData.m_OnlineFailedSubstate);

        if (m_OriginalData.m_OnlineFailedSubstate == cgEquipOffline)
        {
            setRBValue(m_rbOnFS, 0);
        }
        else if (m_OriginalData.m_OnlineFailedSubstate == cgHostOffline)
        {
            setRBValue(m_rbOnFS, 1);
        }
        else
        {
            setRBValue(m_rbOnFS, -1);
        }

        
        //---------------------------------------------------------------------
        m_pDrv->getCfg()->getVarValue("GemEstabCommTimeout", 
            &m_OriginalData.m_EstabCommTimer);
        
        char szBuf[32] = {0};
        sprintf(szBuf, "%u", m_OriginalData.m_EstabCommTimer);
        m_txtEstabComm->SetValue(szBuf);

        //---------------------------------------------------------------------
        m_pDrv->getCfg()->getVarValue("GemLimitsDelay", 
            &m_OriginalData.m_LimitsDelay);

        memset(szBuf, 0, sizeof(szBuf));
        sprintf(szBuf, "%u", m_OriginalData.m_LimitsDelay);
        m_txtLimDelay->SetValue(szBuf);


        //---------------------------------------------------------------------
        m_pDrv->getCfg()->getVarValue(varEcGemPollDelay, 
            &m_OriginalData.m_PollDelay);

        memset(szBuf, 0, sizeof(szBuf));
        sprintf(szBuf, "%u", m_OriginalData.m_PollDelay);
        m_txtPollDelay->SetValue(szBuf);

        m_UserData = m_OriginalData;
    }
    catch (CGEMErr& gErr) 
    {
        m_pParent->logErrr(gErr.what());
    }
}

void SheetOpt::onButtonCommDis(wxCommandEvent& event)
{
    if(getRBValue(m_rbComm) == 0 &&
        m_UserData.m_InitCommState != cgCommDisabled)
    {
        m_UserData.m_InitCommState = cgCommDisabled;
    }
}

void SheetOpt::onButtonCommEna(wxCommandEvent& event)
{
    if(getRBValue(m_rbComm) == 1 &&
        m_UserData.m_InitCommState != cgCommEnabled)
    {
        m_UserData.m_InitCommState = cgCommEnabled;
    }
}

void SheetOpt::onButtonCtrlOnl(wxCommandEvent& event)
{
    if(getRBValue(m_rbCtrl) == 0 &&
        m_UserData.m_InitControlState != 2)	
    {
        m_UserData.m_InitControlState = 2;
    }
}

void SheetOpt::onButtonCtrlOff(wxCommandEvent& event)
{
    if(getRBValue(m_rbCtrl) == 1 &&
        m_UserData.m_InitControlState != 1)	
    {
        m_UserData.m_InitControlState = 1;
    }
}

void SheetOpt::onButtonCtrlOffSEqpOff(wxCommandEvent& event)
{
    if(getRBValue(m_rbOffS) == 0 &&
        m_UserData.m_OffLineSubstate != cgEquipOffline)	
    {
        m_UserData.m_OffLineSubstate = cgEquipOffline;
    }
}

void SheetOpt::onButtonCtrlOffSAttOnl(wxCommandEvent& event)
{
    if(getRBValue(m_rbOffS) == 1 &&
        m_UserData.m_OffLineSubstate != cgAttemptOnline)	
    {
        m_UserData.m_OffLineSubstate = cgAttemptOnline;
    }
}

void SheetOpt::onButtonCtrlOffSHostOff(wxCommandEvent& event)
{
    if(getRBValue(m_rbOffS) == 2 &&
        m_UserData.m_OffLineSubstate != cgHostOffline)	
    {
        m_UserData.m_OffLineSubstate = cgHostOffline;
    }
}

void SheetOpt::onButtonSOnlRem(wxCommandEvent& event)
{
    if(getRBValue(m_rbOnS) == 0 &&
        m_UserData.m_OnlineSubstate != cgOnlineRemote)	
    {
        m_UserData.m_OnlineSubstate = cgOnlineRemote;
    }
}

void SheetOpt::onButtonSOnlLoc(wxCommandEvent& event)
{
    if(getRBValue(m_rbOnS) == 1 &&
        m_UserData.m_OnlineSubstate != cgOnlineLocal)	
    {
        m_UserData.m_OnlineSubstate = cgOnlineLocal;
    }
}

void SheetOpt::onButtonOnFSEqpOff(wxCommandEvent& event)
{
    if(getRBValue(m_rbOnFS) == 0 &&
        m_UserData.m_OnlineFailedSubstate != cgEquipOffline)	
    {
        m_UserData.m_OnlineFailedSubstate = cgEquipOffline;
    }
}

void SheetOpt::onButtonOnFSHostOff(wxCommandEvent& event)
{
    if(getRBValue(m_rbOnFS) == 1 &&
        m_UserData.m_OnlineFailedSubstate != cgHostOffline)	
    {
        m_UserData.m_OnlineFailedSubstate = cgHostOffline;
    }	
}

void SheetOpt::initPropGEMOther()
{
    try
    {
        //---------------------------------------------------------------------
        m_pDrv->getCfg()->getVarValue("GemConfigSpool", 
            &m_OriginalData.m_bConfigSpool);

        if (m_OriginalData.m_bConfigSpool)
        {
            setRBValue(m_rbSpool, 0);
        }
        else
        {
            setRBValue(m_rbSpool, 1);
        }

        //---------------------------------------------------------------------
        m_pDrv->getCfg()->getVarValue("GemMaxSpoolTransmit", 
            &m_OriginalData.m_uiMaxSpoolTransmit);

        char szBuf[32] = {0};
        sprintf(szBuf, "%u", m_OriginalData.m_uiMaxSpoolTransmit);
        m_txtMaxSpoolTrans->SetValue(szBuf);

        
        //---------------------------------------------------------------------
        m_pDrv->getCfg()->getVarValue("GemOverwriteSpool", 
            &m_OriginalData.m_bOverWriteSpool);

        m_chkOverSpool->SetValue(m_OriginalData.m_bOverWriteSpool);

        
        //---------------------------------------------------------------------
        m_pDrv->getCfg()->getVarValue("GemWBitS6", 
            &m_OriginalData.m_bWBitS6);

        m_chkWBitS6->SetValue(m_OriginalData.m_bWBitS6);

        //---------------------------------------------------------------------
        m_pDrv->getCfg()->getVarValue(varEcGemReportType, 
            &m_OriginalData.m_bEvtAnnot);

        m_chkAnnoRep->SetValue(m_OriginalData.m_bEvtAnnot);
        
        //---------------------------------------------------------------------
        m_pDrv->getCfg()->getVarValue("GemWBitS5", 
            &m_OriginalData.m_bWBitS5);

        m_chkWBitS5->SetValue(m_OriginalData.m_bWBitS5);

        //---------------------------------------------------------------------
        m_pDrv->getCfg()->getVarValue("GemTimeFormat", 
            &m_OriginalData.m_bDateTime12Byte);

        if (m_OriginalData.m_bDateTime12Byte == 0)
        {
            setRBValue(m_rbClock, 0);
        }
        else
        {
            setRBValue(m_rbClock, 1);
        }

        m_UserData = m_OriginalData;
    }
    catch (CGEMErr& gErr) 
    {
        m_pParent->logErrr(gErr.what());
    }
}

void SheetOpt::onButtonSpoolUse(wxCommandEvent& event)
{
    if(getRBValue(m_rbSpool) == 0 &&
        m_UserData.m_bConfigSpool != true)
    {
        m_UserData.m_bConfigSpool = true;
    }
}

void SheetOpt::onButtonSpoolDis(wxCommandEvent& event)
{
    if(getRBValue(m_rbSpool) == 1 &&
        m_UserData.m_bConfigSpool != false)
    {
        m_UserData.m_bConfigSpool = false;
    }
}

void SheetOpt::onButtonOverSpool(wxCommandEvent& event)
{
    m_UserData.m_bOverWriteSpool = m_chkOverSpool->IsChecked();
}

void SheetOpt::onButtonWBitS6(wxCommandEvent& event)
{
    m_UserData.m_bWBitS6= m_chkWBitS6->IsChecked();
}

void SheetOpt::onButtonAnnoRep(wxCommandEvent& event)
{
    m_UserData.m_bEvtAnnot = m_chkAnnoRep->IsChecked();
}

void SheetOpt::onButtonWBitS5(wxCommandEvent& event)
{
    m_UserData.m_bWBitS5= m_chkWBitS5->IsChecked();
}

void SheetOpt::onButton12Byte(wxCommandEvent& event)
{
    if(getRBValue(m_rbClock) == 0 &&
        m_UserData.m_bDateTime12Byte != false)
    {
        m_UserData.m_bDateTime12Byte = false;
    }
}

void SheetOpt::onButton16Byte(wxCommandEvent& event)
{
    if(getRBValue(m_rbClock) == 1 &&
        m_UserData.m_bDateTime12Byte != true)
    {
        m_UserData.m_bDateTime12Byte = true;
    }
}

void SheetOpt::initPropGEMLog()
{
    try
    {
        const LogInfo& li = m_pParent->getLogInfo();

        //---------------------------------------------------------------------
        m_OriginalData.m_bFLEnable = li.m_bFLEnable;
        setRBValue(m_rbFileLog, !m_OriginalData.m_bFLEnable);
        
        //---------------------------------------------------------------------
        m_OriginalData.m_nFLMaxSize = li.m_nFLMaxSize;

        char szBuf[32] = {0};
        sprintf(szBuf, "%u", (unsigned int)m_OriginalData.m_nFLMaxSize);
        m_txtMaxLogFileSize->SetValue(szBuf);
        
        //---------------------------------------------------------------------
        m_OriginalData.m_bFLOverwrite = li.m_bFLOverwrite;
        m_chkOverFileLog->SetValue(m_OriginalData.m_bFLOverwrite);
        
        //---------------------------------------------------------------------
        m_OriginalData.m_bSLEnable = li.m_bSLEnable;
        setRBValue(m_rbScrLog, !m_OriginalData.m_bSLEnable);

        //---------------------------------------------------------------------
        m_OriginalData.m_nSLMaxLines = li.m_nSLMaxLines;

        memset(szBuf, 0, sizeof(szBuf));
        sprintf(szBuf, "%u", (unsigned int)m_OriginalData.m_nSLMaxLines);
        m_txtMaxLogScrLines->SetValue(szBuf);

        //---------------------------------------------------------------------
        m_OriginalData.m_bLogMsgSendRecv = li.m_bLogMsgSendRecv;
        m_chkLogSendRecv->SetValue(m_OriginalData.m_bLogMsgSendRecv);

        m_UserData = m_OriginalData;
    }
    catch (CGEMErr& gErr) 
    {
        m_pParent->logErrr(gErr.what());
    }
}

void SheetOpt::onButtonFileLogEna(wxCommandEvent& event)
{
    if(getRBValue(m_rbFileLog) == 0 &&
        m_UserData.m_bFLEnable != true)
    {
        m_UserData.m_bFLEnable = true;
    }
}

void SheetOpt::onButtonFileLogDis(wxCommandEvent& event)
{
    if(getRBValue(m_rbFileLog) == 1 &&
        m_UserData.m_bFLEnable != false)
    {
        m_UserData.m_bFLEnable = false;
    }
}

void SheetOpt::onButtonOverFileLog(wxCommandEvent& event)
{
    m_UserData.m_bFLOverwrite = m_chkOverFileLog->IsChecked();
}

void SheetOpt::onButtonScrLogEna(wxCommandEvent& event)
{
    if(getRBValue(m_rbScrLog) == 0 &&
        m_UserData.m_bSLEnable != true)
    {
        m_UserData.m_bSLEnable = true;
    }
}

void SheetOpt::onButtonScrLogDis(wxCommandEvent& event)
{
    if(getRBValue(m_rbScrLog) == 1 &&
        m_UserData.m_bSLEnable != false)
    {
        m_UserData.m_bSLEnable = false;
    }
}

void SheetOpt::onButtonLogSendRecv(wxCommandEvent& event)
{
    m_UserData.m_bLogMsgSendRecv = m_chkLogSendRecv->IsChecked();
}

void SheetOpt::onOK(wxCommandEvent& event)
{   
    //store the current page
    m_iCurPage = m_NoteBook->GetSelection();

    wxString sVal;

    //Perform validation of text fields representing integers
    
    //PropGemStartup controls

    //Validation of "EstabCommDelay"
    sVal = m_txtEstabComm->GetValue();
    if(!isValidInt(sVal, 0, 1800, m_UserData.m_EstabCommTimer))
    {
        m_NoteBook->SetSelection(0);
        m_txtEstabComm->SetFocus();
        warnInvalidInt(0, 1800);
        return;
    }
    
    //Validation of "LimitsDelay"
    sVal = m_txtLimDelay->GetValue();
    if(!isValidInt(sVal, 1, 65535, m_UserData.m_LimitsDelay))
    {
        m_NoteBook->SetSelection(0);
        m_txtLimDelay->SetFocus();
        warnInvalidInt(1, 65535);
        return;
    }

    //Validation of "PollDelay"
    sVal = m_txtPollDelay->GetValue();
    if(!isValidInt(sVal, 0, 1800, m_UserData.m_PollDelay))
    {
        m_NoteBook->SetSelection(0);
        m_txtPollDelay->SetFocus();
        warnInvalidInt(0, 1800);
        return;
    }

    //PropGemOther controls

    //Validation of "MaxSpoolTransmit"
    sVal = m_txtMaxSpoolTrans->GetValue();
    if(!isValidInt(sVal, 0, 65535, m_UserData.m_uiMaxSpoolTransmit))
    {
        m_NoteBook->SetSelection(1);
        m_txtMaxSpoolTrans->SetFocus();
        warnInvalidInt(0, 65535);
        return;
    }

    //PropGemLog controls

    //Validation of "MaxLogFileSize"
    sVal = m_txtMaxLogFileSize->GetValue();
    if(!isValidInt(sVal, 4, 2048, (int&)m_UserData.m_nFLMaxSize))
    {
        m_NoteBook->SetSelection(2);
        m_txtMaxLogFileSize->SetFocus();
        warnInvalidInt(4, 2048);
        return;
    }

    //Validation of "MaxLogScrLines"
    sVal = m_txtMaxLogScrLines->GetValue();
    if(!isValidInt(sVal, 4, 20000, (int&)m_UserData.m_nSLMaxLines))
    {
        m_NoteBook->SetSelection(2);
        m_txtMaxLogScrLines->SetFocus();
        warnInvalidInt(4, 20000);
        return;
    }

    try
    {
        wxString sMsg;

        //PropGEMStartup controls

        if (m_UserData.m_InitCommState != m_OriginalData.m_InitCommState)
        {
            m_pDrv->getCfg()->setVarValue("GemInitCommState", 
                &m_UserData.m_InitCommState);

            sMsg.Printf("'GemInitCommState' variable changed to '%s'", 
                CGStatesDesc::getCommStateDesc(m_UserData.m_InitCommState));
            m_pParent->logInfo(sMsg.c_str());

            m_OriginalData.m_InitCommState = m_UserData.m_InitCommState;
        }

        if (m_UserData.m_InitControlState != m_OriginalData.m_InitControlState)
        {
            m_pDrv->getCfg()->setVarValue("GemInitControlState", 
                &m_UserData.m_InitControlState);

            sMsg.Printf("'GemInitControlState' variable changed to '%s'", 
                (m_UserData.m_InitControlState == 2) ? "Online" : "Offline");
            m_pParent->logInfo(sMsg.c_str());

            m_OriginalData.m_InitControlState = m_UserData.m_InitControlState;
        }

        if (m_UserData.m_OffLineSubstate != m_OriginalData.m_OffLineSubstate)
        {
            m_pDrv->getCfg()->setVarValue("GemOfflineSubstate", 
                &m_UserData.m_OffLineSubstate);

            sMsg.Printf("'GemOfflineSubstate' variable changed to '%s'", 
                CGStatesDesc::getControlStateDesc(m_UserData.m_OffLineSubstate));
            m_pParent->logInfo(sMsg.c_str());

            m_OriginalData.m_OffLineSubstate = m_UserData.m_OffLineSubstate;
        }

        if (m_UserData.m_OnlineSubstate != m_OriginalData.m_OnlineSubstate)
        {
            m_pDrv->getCfg()->setVarValue("GemOnlineSubstate", 
                &m_UserData.m_OnlineSubstate);

            sMsg.Printf("'GemOnlineSubstate' variable changed to '%s'", 
                CGStatesDesc::getControlStateDesc(m_UserData.m_OnlineSubstate));
            m_pParent->logInfo(sMsg.c_str());

            m_OriginalData.m_OnlineSubstate = m_UserData.m_OnlineSubstate;
        }

        if (m_UserData.m_OnlineFailedSubstate != m_OriginalData.m_OnlineFailedSubstate)
        {
            m_pDrv->getCfg()->setVarValue("GemOnlineFailed", 
                &m_UserData.m_OnlineFailedSubstate);

            sMsg.Printf("'GemOnlineFailed' variable changed to '%s'", 
                CGStatesDesc::getControlStateDesc(m_UserData.m_OnlineFailedSubstate));
            m_pParent->logInfo(sMsg.c_str());

            m_OriginalData.m_OnlineFailedSubstate = m_UserData.m_OnlineFailedSubstate;
        }

        if (m_UserData.m_EstabCommTimer != m_OriginalData.m_EstabCommTimer)
        {
            m_pDrv->getCfg()->setVarValue("GemEstabCommTimeout", 
                &m_UserData.m_EstabCommTimer);

            sMsg.Printf("'GemEstabCommTimeout' variable changed to '%u'", 
                m_UserData.m_EstabCommTimer);
            m_pParent->logInfo(sMsg.c_str());

            m_OriginalData.m_EstabCommTimer = m_UserData.m_EstabCommTimer;
        }

        if (m_UserData.m_LimitsDelay != m_OriginalData.m_LimitsDelay)
        {
            m_pDrv->getCfg()->setVarValue("GemLimitsDelay", 
                &m_UserData.m_LimitsDelay);

            sMsg.Printf("'GemLimitsDelay' variable changed to '%u'", 
                m_UserData.m_LimitsDelay);
            m_pParent->logInfo(sMsg.c_str());

            m_OriginalData.m_LimitsDelay = m_UserData.m_LimitsDelay;
        }

        if (m_UserData.m_PollDelay != m_OriginalData.m_PollDelay)
        {
            m_pDrv->getCfg()->setVarValue(varEcGemPollDelay, 
                &m_UserData.m_PollDelay);

            sMsg.Printf("'%s' variable changed to '%u'", varEcGemPollDelay, 
                m_UserData.m_PollDelay);
            m_pParent->logInfo(sMsg.c_str());

            m_OriginalData.m_PollDelay = m_UserData.m_PollDelay;
        }

        //PropGemOther controls
        if (m_UserData.m_bConfigSpool != m_OriginalData.m_bConfigSpool)
        {
            m_pDrv->getCfg()->setVarValue("GemConfigSpool", 
                &m_UserData.m_bConfigSpool);

            sMsg.Printf("'GemConfigSpool' variable changed to '%u'", 
                m_UserData.m_bConfigSpool);
            m_pParent->logInfo(sMsg.c_str());

            m_OriginalData.m_bConfigSpool = m_UserData.m_bConfigSpool;
        }

        if (m_UserData.m_uiMaxSpoolTransmit != m_OriginalData.m_uiMaxSpoolTransmit)
        {
            m_pDrv->getCfg()->setVarValue("GemMaxSpoolTransmit", 
                &m_UserData.m_uiMaxSpoolTransmit);

            sMsg.Printf("'GemMaxSpoolTransmit' variable changed to '%u'", 
                m_UserData.m_uiMaxSpoolTransmit);
            m_pParent->logInfo(sMsg.c_str());

            m_OriginalData.m_uiMaxSpoolTransmit = m_UserData.m_uiMaxSpoolTransmit;
        }
        
        if (m_UserData.m_bOverWriteSpool != m_OriginalData.m_bOverWriteSpool)
        {
            m_pDrv->getCfg()->setVarValue("GemOverwriteSpool", 
                &m_UserData.m_bOverWriteSpool);

            sMsg.Printf("'GemOverwriteSpool' variable changed to '%u'", 
                m_UserData.m_bOverWriteSpool);
            m_pParent->logInfo(sMsg.c_str());

            m_OriginalData.m_bOverWriteSpool = m_UserData.m_bOverWriteSpool;
        }

        if (m_UserData.m_bWBitS6 != m_OriginalData.m_bWBitS6)
        {
            m_pDrv->getCfg()->setVarValue("GemWBitS6", 
                &m_UserData.m_bWBitS6);

            sMsg.Printf("'GemWBitS6' variable changed to '%u'", 
                m_UserData.m_bWBitS6);
            m_pParent->logInfo(sMsg.c_str());

            m_OriginalData.m_bWBitS6 = m_UserData.m_bWBitS6;
        }

        if (m_UserData.m_bEvtAnnot != m_OriginalData.m_bEvtAnnot)
        {
            m_pDrv->getCfg()->setVarValue(varEcGemReportType, 
                &m_UserData.m_bEvtAnnot);

            sMsg.Printf("'%s' variable changed to '%u'", 
                varEcGemReportType, m_UserData.m_bEvtAnnot);
            m_pParent->logInfo(sMsg.c_str());

            m_OriginalData.m_bEvtAnnot = m_UserData.m_bEvtAnnot;
        }

        if (m_UserData.m_bWBitS5 != m_OriginalData.m_bWBitS5)
        {
            m_pDrv->getCfg()->setVarValue("GemWBitS5", 
                &m_UserData.m_bWBitS5);

            sMsg.Printf("'GemWBitS5' variable changed to '%u'", 
                m_UserData.m_bWBitS5);
            m_pParent->logInfo(sMsg.c_str());

            m_OriginalData.m_bWBitS5 = m_UserData.m_bWBitS5;
        }

        if (m_UserData.m_bDateTime12Byte != m_OriginalData.m_bDateTime12Byte)
        {
            m_pDrv->getCfg()->setVarValue("GemTimeFormat", 
                &m_UserData.m_bDateTime12Byte);

            sMsg.Printf("'GemTimeFormat' variable changed to '%u'", 
                m_UserData.m_bDateTime12Byte);
            m_pParent->logInfo(sMsg.c_str());

            m_OriginalData.m_bDateTime12Byte = m_UserData.m_bDateTime12Byte;
        }

        //PropGEMLog controls
        bool bLogInfoModified = false;
        
        if (m_UserData.m_bFLEnable != m_OriginalData.m_bFLEnable)
        {
            sMsg.Printf("File log is %s", 
                m_UserData.m_bFLEnable ? "enabled" : "disabled");
            m_pParent->logInfo(sMsg.c_str());

            m_OriginalData.m_bFLEnable = m_UserData.m_bFLEnable;
            
            bLogInfoModified = true;
        }

        if (m_UserData.m_nFLMaxSize != m_OriginalData.m_nFLMaxSize)
        {
            sMsg.Printf("File log max size is changed to %u KB", 
                (unsigned int)m_UserData.m_nFLMaxSize);
            m_pParent->logInfo(sMsg.c_str());

            m_OriginalData.m_nFLMaxSize = m_UserData.m_nFLMaxSize;

            bLogInfoModified = true;
        }

        if (m_UserData.m_bFLOverwrite != m_OriginalData.m_bFLOverwrite)
        {
            sMsg.Printf("File log mode is changed to: %s", 
                m_UserData.m_bFLOverwrite ? "overwrite old data" : "backup old data");
            m_pParent->logInfo(sMsg.c_str());
           
            m_OriginalData.m_bFLOverwrite = m_UserData.m_bFLOverwrite;

            bLogInfoModified = true;
        }

        if (m_UserData.m_bSLEnable != m_OriginalData.m_bSLEnable)
        {
            sMsg.Printf("Screen log is %s", 
                m_UserData.m_bSLEnable ? "enabled" : "disabled");
            m_pParent->logInfo(sMsg.c_str());

            m_OriginalData.m_bSLEnable = m_UserData.m_bSLEnable;

            bLogInfoModified = true;
        }
        
        if (m_UserData.m_nSLMaxLines != m_OriginalData.m_nSLMaxLines)
        {
            sMsg.Printf("Screen log max lines count is changed to %u lines", 
                (unsigned int)m_UserData.m_nSLMaxLines);
            m_pParent->logInfo(sMsg.c_str());

            m_OriginalData.m_nSLMaxLines = m_UserData.m_nSLMaxLines;

            bLogInfoModified = true;
        }

        if (m_UserData.m_bLogMsgSendRecv != m_OriginalData.m_bLogMsgSendRecv)
        {
            sMsg.Printf("Message send/receive log is %s", 
                m_UserData.m_bLogMsgSendRecv ? "enabled" : "disabled");
            m_pParent->logInfo(sMsg.c_str());

            m_OriginalData.m_bLogMsgSendRecv = m_UserData.m_bLogMsgSendRecv;

            bLogInfoModified = true;
        }

        if(bLogInfoModified)
        {
            LogInfo liNew = m_pParent->getLogInfo();
            liNew.m_bFLEnable = m_UserData.m_bFLEnable;
            liNew.m_bSLEnable = m_UserData.m_bSLEnable;
            liNew.m_bFLOverwrite = m_UserData.m_bFLOverwrite;
            liNew.m_nFLMaxSize = m_UserData.m_nFLMaxSize;
            liNew.m_nSLMaxLines = m_UserData.m_nSLMaxLines;
            liNew.m_bLogMsgSendRecv = m_UserData.m_bLogMsgSendRecv;
            
            m_pParent->setLogInfo(liNew);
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

wxSizer* SheetOpt::InitView(wxWindow* parent, bool bFit, bool bSetSizer)
{
    wxBoxSizer* item0 = new wxBoxSizer(wxVERTICAL);

    m_NoteBook = new wxNotebook(parent, ID_NOTEBOOK_OPT, 
        wxDefaultPosition, wxSize(200,160), 0);

#if !wxCHECK_VERSION(2,5,2)
    wxNotebookSizer* item1 = new wxNotebookSizer(m_NoteBook);
#else
    wxWindow* item1 = m_NoteBook;
#endif

    wxPanel* item3 = new wxPanel(m_NoteBook, -1);
    PropGEMStartup(item3, FALSE);
    m_NoteBook->AddPage(item3, wxT("GEM startup options"));

    wxPanel* item4 = new wxPanel(m_NoteBook, -1);
    PropGEMOther(item4, FALSE);
    m_NoteBook->AddPage(item4, wxT("GEM other options"));

    wxPanel* item5 = new wxPanel(m_NoteBook, -1);
    PropGEMLog(item5, FALSE);
    m_NoteBook->AddPage(item5, wxT("Log options"));

    item0->Add(item1, 0, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, 5);

    wxBoxSizer* item6 = new wxBoxSizer(wxHORIZONTAL);

    wxButton* item7 = new wxButton(parent, wxID_OK, 
        wxT("OK"), wxDefaultPosition, wxDefaultSize, 0);

    item6->Add(item7, 0, wxALIGN_CENTER|wxALL, 5);

    wxButton* item8 = new wxButton(parent, wxID_CANCEL, 
        wxT("Cancel"), wxDefaultPosition, wxDefaultSize, 0);

    item6->Add(item8, 0, wxALIGN_CENTER|wxALL, 5);

    item0->Add(item6, 0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxLEFT|wxBOTTOM, 5);

    if (bSetSizer)
    {
        parent->SetSizer(item0);
        if (bFit)
            item0->SetSizeHints(parent);
    }

    return item0;
}

wxSizer* SheetOpt::PropGEMStartup(wxWindow* parent, bool bFit, bool bSetSizer)
{
    wxBoxSizer* item0 = new wxBoxSizer(wxVERTICAL);

    wxStaticBox* item2 = new wxStaticBox(parent, -1, wxT(""));
    wxStaticBoxSizer* item1 = new wxStaticBoxSizer(item2, wxVERTICAL);

    wxGridSizer* item3 = new wxGridSizer(2, 0, 0);

    wxStaticBox* item5 = new wxStaticBox(parent, -1, 
        wxT("Communication state"));

    wxStaticBoxSizer* item4 = new wxStaticBoxSizer(item5, wxVERTICAL);

    wxGridSizer* item6 = new wxGridSizer(2, 0, 0);

    m_rbCommDis = new wxRadioButton(parent, ID_RB_COMM_DIS, 
        wxT("Disable"), wxDefaultPosition, wxDefaultSize, wxRB_GROUP);

    m_rbCommDis->SetName(wxT("m_rbCommDis"));
    item6->Add(m_rbCommDis, 0, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, 5);

    m_rbCommEna = new wxRadioButton(parent, ID_RB_COMM_ENA, 
        wxT("Enable"), wxDefaultPosition, wxDefaultSize, 0);

    m_rbCommEna->SetName(wxT("m_rbCommEna"));
    item6->Add(m_rbCommEna, 0, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, 5);

    item4->Add(item6, 0, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, 10);

    item3->Add(item4, 0, wxGROW|wxALL, 5);

    wxStaticBox* item10 = new wxStaticBox(parent, -1, wxT("Control state"));
    wxStaticBoxSizer* item9 = new wxStaticBoxSizer(item10, wxVERTICAL);

    wxGridSizer* item11 = new wxGridSizer(2, 0, 0);

    m_rbCtrlOnl = new wxRadioButton(parent, ID_RB_CTRL_ONL, 
        wxT("Online"), wxDefaultPosition, wxDefaultSize, wxRB_GROUP);

    m_rbCtrlOnl->SetName(wxT("m_rbCtrlOnl"));
    item11->Add(m_rbCtrlOnl, 0, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, 5);

    m_rbCtrlOff = new wxRadioButton(parent, ID_RB_CTRL_OFF, 
        wxT("Offline"), wxDefaultPosition, wxDefaultSize, 0);

    m_rbCtrlOff->SetName(wxT("m_rbCtrlOff"));
    item11->Add(m_rbCtrlOff, 0, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, 5);

    item9->Add(item11, 0, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, 10);

    item3->Add(item9, 0, wxGROW|wxALL, 5);

    item1->Add(item3, 0, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, 5);

    wxGridSizer* item14 = new wxGridSizer(3, 0, 0);

    wxStaticBox* item16 = new wxStaticBox(parent, -1, wxT("Offline substate"));
    wxStaticBoxSizer* item15 = new wxStaticBoxSizer(item16, wxHORIZONTAL);

    wxGridSizer* item17 = new wxGridSizer(1, 0, 0);

    m_rbOffSEqpOff = new wxRadioButton(parent, ID_RB_OFFS_EQP_OFF, 
        wxT("Equipment Offline"), wxDefaultPosition, wxDefaultSize, wxRB_GROUP);

    m_rbOffSEqpOff->SetName(wxT("m_rbOffSEqpOff"));
    item17->Add(m_rbOffSEqpOff, 0, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, 5);

    m_rbOffSAttOnl = new wxRadioButton(parent, ID_RB_OFFS_ATT_ONL, 
        wxT("Attempt Online"), wxDefaultPosition, wxDefaultSize, 0);

    m_rbOffSAttOnl->SetName(wxT("m_rbOffSAttOnl"));
    item17->Add(m_rbOffSAttOnl, 0, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, 5);

    m_rbOffSHostOff = new wxRadioButton(parent, ID_RB_OFFS_HOST_OFF, 
        wxT("Host Offline"), wxDefaultPosition, wxDefaultSize, 0);

    m_rbOffSHostOff->SetName(wxT("m_rbOffSHostOff"));
    item17->Add(m_rbOffSHostOff, 0, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, 5);

    item15->Add(item17, 0, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, 10);

    item14->Add(item15, 0, wxGROW|wxALL, 5);

    wxStaticBox* item22 = new wxStaticBox(parent, -1, wxT("Online substate"));
    wxStaticBoxSizer* item21 = new wxStaticBoxSizer(item22, wxHORIZONTAL);

    wxGridSizer* item23 = new wxGridSizer(1, 0, 0);

    m_rbOnSOnlRem = new wxRadioButton(parent, ID_RB_ONS_ONL_REM, 
        wxT("Online Remote"), wxDefaultPosition, wxDefaultSize, wxRB_GROUP);

    m_rbOnSOnlRem->SetName(wxT("m_rbOnSOnlRem"));
    item23->Add(m_rbOnSOnlRem, 0, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, 5);

    m_rbOnSOnlLoc = new wxRadioButton(parent, ID_RB_ONS_ONL_LOC, 
        wxT("Online Local"), wxDefaultPosition, wxDefaultSize, 0);

    m_rbOnSOnlLoc->SetName(wxT("m_rbOnSOnlLoc"));
    item23->Add(m_rbOnSOnlLoc, 0, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, 5);

    item21->Add(item23, 0, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, 10);

    item14->Add(item21, 0, wxGROW|wxALL, 5);

    wxStaticBox* item27 = new wxStaticBox(parent, -1, 
        wxT("Online failed substate"));

    wxStaticBoxSizer* item26 = new wxStaticBoxSizer(item27, wxHORIZONTAL);

    wxGridSizer* item28 = new wxGridSizer(1, 0, 0);

    m_rbOnFSEqpOff = new wxRadioButton(parent, ID_RB_ONFS_EQP_OFF, 
        wxT("Equipment Offline"), wxDefaultPosition, wxDefaultSize, wxRB_GROUP);

    m_rbOnFSEqpOff->SetName(wxT("m_rbOnFSEqpOff"));
    item28->Add(m_rbOnFSEqpOff, 0, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, 5);

    m_rbOnFSHostOff = new wxRadioButton(parent, ID_RB_ONFS_HOST_OFF, 
        wxT("Host Offline"), wxDefaultPosition, wxDefaultSize, 0);

    m_rbOnFSHostOff->SetName(wxT("m_rbOnFSHostOff"));
    item28->Add(m_rbOnFSHostOff, 0, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, 5);

    item26->Add(item28, 0, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, 10);

    item14->Add(item26, 0, wxGROW|wxALL, 5);

    item1->Add(item14, 0, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, 5);

    wxGridSizer* item31 = new wxGridSizer(2, 0, 0);

    wxFlexGridSizer* item32 = new wxFlexGridSizer(2, 0, 0);

    wxStaticText* item33 = new wxStaticText(parent, ID_TEXT, 
        wxT("Establish comm. timer:"), wxDefaultPosition, wxDefaultSize, 0);

    item32->Add(item33, 0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxALL, 5);

    m_txtEstabComm = new wxTextCtrl(parent, ID_TEXT_ESTAB_COMM, 
        wxT(""), wxDefaultPosition, wxSize(80,-1), 0);

    m_txtEstabComm->SetName(wxT("m_txtEstabComm"));
    m_txtEstabComm->SetMaxLength(10);
    item32->Add(m_txtEstabComm, 0, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, 5);

    item31->Add(item32, 0, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, 5);

    wxFlexGridSizer* item35 = new wxFlexGridSizer(2, 0, 0);

    wxStaticText* item36 = new wxStaticText(parent, ID_TEXT, 
        wxT("Limits delay (sec):"), wxDefaultPosition, wxDefaultSize, 0);

    item35->Add(item36, 0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxALL, 5);

    m_txtLimDelay = new wxTextCtrl(parent, ID_TEXT_LIM_DELAY, 
        wxT(""), wxDefaultPosition, wxSize(80,-1), 0);

    m_txtLimDelay->SetName(wxT("m_txtLimDelay"));
    m_txtLimDelay->SetMaxLength(10);
    item35->Add(m_txtLimDelay, 0, wxALIGN_CENTER|wxALL, 5);

    wxStaticText* item38 = new wxStaticText(parent, ID_TEXT, 
        wxT("Poll delay (sec):"), wxDefaultPosition, wxDefaultSize, 0);

    item35->Add(item38, 0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxALL, 5);

    m_txtPollDelay = new wxTextCtrl(parent, ID_TEXT_POLL_DELAY, 
        wxT(""), wxDefaultPosition, wxSize(80,-1), 0);

    m_txtPollDelay->SetName(wxT("m_txtPollDelay"));
    m_txtPollDelay->SetMaxLength(10);
    item35->Add(m_txtPollDelay, 0, wxALIGN_CENTER|wxALL, 5);

    item31->Add(item35, 0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxALL, 5);

    item1->Add(item31, 0, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, 5);

    item0->Add(item1, 0, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, 5);

    if (bSetSizer)
    {
        parent->SetSizer(item0);
        if (bFit)
            item0->SetSizeHints(parent);
    }

    return item0;
}

wxSizer* SheetOpt::PropGEMOther(wxWindow* parent, bool bFit, bool bSetSizer)
{
    wxBoxSizer* item0 = new wxBoxSizer(wxVERTICAL);

    wxStaticBox* item2 = new wxStaticBox(parent, -1, wxT(""));
    wxStaticBoxSizer* item1 = new wxStaticBoxSizer(item2, wxVERTICAL);

    wxGridSizer* item3 = new wxGridSizer(1, 0, 0);

    wxStaticBox* item5 = new wxStaticBox(parent, -1, wxT("Spool"));
    wxStaticBoxSizer* item4 = new wxStaticBoxSizer(item5, wxHORIZONTAL);

    wxFlexGridSizer* item6 = new wxFlexGridSizer(1, 0, 0);

    m_rbSpoolUse = new wxRadioButton(parent, ID_RB_SPOOL_USE, 
        wxT("Use spooling"), wxDefaultPosition, wxDefaultSize, wxRB_GROUP);

    m_rbSpoolUse->SetName(wxT("m_rbSpoolUse"));
    item6->Add(m_rbSpoolUse, 0, wxGROW|wxALL, 5);

    m_rbSpoolDis = new wxRadioButton(parent, ID_RB_SPOOL_DIS, 
        wxT("Disable spooling"), wxDefaultPosition, wxDefaultSize, 0);

    m_rbSpoolDis->SetName(wxT("m_rbSpoolDis"));
    item6->Add(m_rbSpoolDis, 0, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, 5);

    item4->Add(item6, 0, wxGROW|wxALL, 10);

    wxGridSizer* item9 = new wxGridSizer(2, 0, 0);

    wxStaticText* item10 = new wxStaticText(parent, ID_TEXT, 
        wxT("Max spool transmit:"), wxDefaultPosition, wxDefaultSize, 0);

    item9->Add(item10, 0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxALL, 5);

    m_txtMaxSpoolTrans = new wxTextCtrl(parent, ID_TEXT_MAX_SPOOL_TRANS, 
        wxT(""), wxDefaultPosition, wxSize(80,-1), 0);

    m_txtMaxSpoolTrans->SetName(wxT("m_txtMaxSpoolTrans"));
    item9->Add(m_txtMaxSpoolTrans, 0, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, 5);

    item9->Add(0, 0, 0, wxGROW|wxALL, 5);

    m_chkOverSpool = new wxCheckBox(parent, ID_CHECKBOX_OVR_SPOOL, 
        wxT("Overwrite spool"), wxDefaultPosition, wxDefaultSize, 0);

    m_chkOverSpool->SetName(wxT("m_chkOverSpool"));
    item9->Add(m_chkOverSpool, 0, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, 5);

    item4->Add(item9, 0, wxGROW|wxALIGN_CENTER_HORIZONTAL|wxALL, 5);

    item3->Add(item4, 0, wxGROW|wxALL, 5);

    item1->Add(item3, 0, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, 5);

    wxGridSizer* item13 = new wxGridSizer(2, 0, 0);

    wxStaticBox* item15 = new wxStaticBox(parent, -1, wxT("Events"));
    wxStaticBoxSizer* item14 = new wxStaticBoxSizer(item15, wxHORIZONTAL);

    wxGridSizer* item16 = new wxGridSizer(1, 0, 0);

    m_chkWBitS6 = new wxCheckBox(parent, ID_CHECKBOX_WBIT_S6, 
        wxT("Reply expected (WBit S6)"), wxDefaultPosition, wxDefaultSize, 0);

    m_chkWBitS6->SetName(wxT("m_chkWBitS6"));
    item16->Add(m_chkWBitS6, 0, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, 5);

    m_chkAnnoRep = new wxCheckBox(parent, ID_CHECKBOX_ANNO_REP, 
        wxT("Annotated reports"), wxDefaultPosition, wxDefaultSize, 0);

    m_chkAnnoRep->SetName(wxT("m_chkAnnoRep"));
    item16->Add(m_chkAnnoRep, 0, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, 5);

    item14->Add(item16, 0, wxGROW|wxALL, 10);

    item13->Add(item14, 0, wxGROW|wxALL, 5);

    wxStaticBox* item20 = new wxStaticBox(parent, -1, wxT("Alarms"));
    wxStaticBoxSizer* item19 = new wxStaticBoxSizer(item20, wxHORIZONTAL);

    wxGridSizer* item21 = new wxGridSizer(1, 0, 0);

    m_chkWBitS5 = new wxCheckBox(parent, ID_CHECKBOX_WBIT_S5, 
        wxT("Reply expected (WBit S5)"), wxDefaultPosition, wxDefaultSize, 0);

    m_chkWBitS5->SetName(wxT("m_chkWBitS5"));
    item21->Add(m_chkWBitS5, 0, wxALIGN_CENTER|wxALL, 5);

    item19->Add(item21, 0, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, 10);

    item13->Add(item19, 0, wxGROW|wxALL, 5);

    item1->Add(item13, 0, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, 5);

    wxGridSizer* item23 = new wxGridSizer(1, 0, 0);

    wxStaticBox* item25 = new wxStaticBox(parent, -1, wxT("Date/Time"));
    wxStaticBoxSizer* item24 = new wxStaticBoxSizer(item25, wxVERTICAL);

    wxGridSizer* item26 = new wxGridSizer(2, 0, 0);

    m_rb12Byte = new wxRadioButton(parent, ID_RB_12BYTE, 
        wxT("12 byte format"), wxDefaultPosition, wxDefaultSize, wxRB_GROUP);

    m_rb12Byte->SetName(wxT("m_rb12Byte"));
    item26->Add(m_rb12Byte, 0, wxALIGN_CENTER|wxALL, 5);

    m_rb16Byte = new wxRadioButton(parent, ID_RB_16BYTE, 
        wxT("16 byte format"), wxDefaultPosition, wxDefaultSize, 0);

    m_rb16Byte->SetName(wxT("m_rb16Byte"));
    item26->Add(m_rb16Byte, 0, wxALIGN_CENTER|wxALL, 5);

    item24->Add(item26, 0, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, 5);

    item23->Add(item24, 0, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, 5);

    item1->Add(item23, 0, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, 5);

    item0->Add(item1, 0, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, 5);

    if (bSetSizer)
    {
        parent->SetSizer(item0);
        if (bFit)
            item0->SetSizeHints(parent);
    }

    return item0;
}

wxSizer* SheetOpt::PropGEMLog(wxWindow* parent, bool bFit, bool bSetSizer)
{
    wxBoxSizer *item0 = new wxBoxSizer(wxVERTICAL);

    wxStaticBox *item2 = new wxStaticBox(parent, -1, wxT(""));
    wxStaticBoxSizer *item1 = new wxStaticBoxSizer(item2, wxVERTICAL);

    wxStaticBox *item4 = new wxStaticBox(parent, -1, wxT("File log"));
    wxStaticBoxSizer *item3 = new wxStaticBoxSizer(item4, wxHORIZONTAL);

    wxFlexGridSizer *item5 = new wxFlexGridSizer(1, 10, 0);

    m_rbFileLogEna = new wxRadioButton(parent, ID_RB_FILELOG_ENA, 
        wxT("Enable"), wxDefaultPosition, wxSize(100,-1), wxRB_GROUP);

    m_rbFileLogEna->SetName(wxT("m_rbFileLogEna"));
    item5->Add(m_rbFileLogEna, 0, wxGROW|wxALL, 5);

    m_rbFileLogDis = new wxRadioButton(parent, ID_RB_FILELOG_DIS, 
        wxT("Disable"), wxDefaultPosition, wxDefaultSize, 0);

    m_rbFileLogDis->SetName(wxT("m_rbFileLogDis"));
    item5->Add(m_rbFileLogDis, 0, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, 5);

    item3->Add(item5, 0, wxLEFT, 10);

    wxFlexGridSizer *item8 = new wxFlexGridSizer(1, 0, 0);

    wxFlexGridSizer *item9 = new wxFlexGridSizer(3, 0, 0);

    wxStaticText *item10 = new wxStaticText(parent, ID_TEXT, 
        wxT("Max log size:"), wxDefaultPosition, wxDefaultSize, 0);

    item9->Add(item10, 0, wxALIGN_CENTER_VERTICAL|wxALL, 5);

    m_txtMaxLogFileSize = new wxTextCtrl(parent, ID_TEXT_MAX_LOG_FILE_SIZE, 
        wxT(""), wxDefaultPosition, wxSize(80,-1), 0);

    m_txtMaxLogFileSize->SetName(wxT("m_txtMaxLogFileSize"));
    item9->Add(m_txtMaxLogFileSize, 0, wxALIGN_CENTER_VERTICAL|wxALL, 5);

    m_chkOverFileLog = new wxCheckBox(parent, ID_CHECKBOX_OVR_FILE_LOG, 
        wxT("Overwrite log"), wxDefaultPosition, wxDefaultSize, 0);

    m_chkOverFileLog->SetName(wxT("m_chkOverFileLog"));
    item9->Add(m_chkOverFileLog, 0, wxALIGN_CENTER_VERTICAL|wxALL, 5);

    item8->Add(item9, 0, wxALL, 0);

    item8->Add(20, 5, 0, wxGROW|wxALIGN_CENTER_HORIZONTAL, 5);

    wxStaticText *item13 = new wxStaticText(parent, ID_TEXT, 
        wxT("NOTE: When log is enabled, the 'Overwrite log' check \n")
        wxT("box regulates whether the log should be overwritten \n")
        wxT("or new log file should be created keeping the old log file."),
        wxDefaultPosition, wxDefaultSize, wxST_NO_AUTORESIZE);
    item8->Add(item13, 0, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, 5);

    item3->Add(item8, 0, wxALIGN_CENTER_HORIZONTAL, 5);

    item1->Add(item3, 0, wxGROW|wxLEFT|wxRIGHT|wxTOP, 10);

    wxStaticBox *item15 = new wxStaticBox(parent, -1, wxT("Screen log"));
    wxStaticBoxSizer *item14 = new wxStaticBoxSizer(item15, wxHORIZONTAL);

    wxFlexGridSizer *item16 = new wxFlexGridSizer(1, 10, 0);

    m_rbScrLogEna = new wxRadioButton(parent, ID_RB_SCRLOG_ENA, 
        wxT("Enable"), wxDefaultPosition, wxSize(100,-1), wxRB_GROUP);

    m_rbScrLogEna->SetName(wxT("m_rbScrLogEna"));
    item16->Add(m_rbScrLogEna, 0, wxGROW|wxALL, 5);

    m_rbScrLogDis = new wxRadioButton(parent, ID_RB_SCRLOG_DIS, 
        wxT("Disable"), wxDefaultPosition, wxDefaultSize, 0);

    m_rbScrLogDis->SetName(wxT("m_rbScrLogDis"));
    item16->Add(m_rbScrLogDis, 0, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, 5);

    item14->Add(item16, 0, wxLEFT, 10);

    wxFlexGridSizer *item19 = new wxFlexGridSizer(1, 0, 0);

    wxFlexGridSizer *item20 = new wxFlexGridSizer(3, 0, 0);

    wxStaticText *item21 = new wxStaticText(parent, ID_TEXT, 
        wxT("Max log lines:"), wxDefaultPosition, wxDefaultSize, 0);

    item20->Add(item21, 0, wxALIGN_CENTER_VERTICAL|wxALL, 5);

    m_txtMaxLogScrLines = new wxTextCtrl(parent, ID_TEXT_MAX_LOG_SCR_LINES, 
        wxT(""), wxDefaultPosition, wxSize(80,-1), 0);

    m_txtMaxLogScrLines->SetName(wxT("m_txtMaxLogScrLines"));
    item20->Add(m_txtMaxLogScrLines, 0, wxALIGN_CENTER_VERTICAL|wxALL, 5);

    item19->Add(item20, 0, wxALL, 0);

    item19->Add(20, 5, 0, wxGROW, 5);

    wxStaticText *item23 = new wxStaticText(parent, ID_TEXT, 
        wxT("NOTE: Screen log is always overwritten, i.e. when \n")
        wxT("'Max log. lines' is reached, oldest entries will be \n")
        wxT("overwritten by new ones."),
        wxDefaultPosition, wxDefaultSize, wxST_NO_AUTORESIZE);
    item19->Add(item23, 0, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, 5);

    item14->Add(item19, 0, wxALIGN_CENTER_HORIZONTAL, 5);

    item1->Add(item14, 0, wxGROW|wxLEFT|wxRIGHT|wxTOP, 10);

    wxStaticBox *item25 = new wxStaticBox(parent, -1, wxT("Log details"));
    wxStaticBoxSizer *item24 = new wxStaticBoxSizer(item25, wxHORIZONTAL);

    wxFlexGridSizer *item26 = new wxFlexGridSizer(1, 10, 0);

    m_chkLogSendRecv = new wxCheckBox(parent, ID_CHECKBOX_LOG_SEND_RECEIVE, 
        wxT("Log messages send/receive"), wxDefaultPosition, wxDefaultSize, 0);

    m_chkLogSendRecv->SetName(wxT("m_chkLogSendRecv"));
    item26->Add(m_chkLogSendRecv, 0, wxALIGN_CENTER|wxALL, 5);

    item24->Add(item26, 0, wxLEFT, 10);

    item1->Add(item24, 0, wxGROW|wxALL, 10);

    item0->Add(item1, 0, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, 5);

    if (bSetSizer)
    {
        parent->SetSizer(item0);
        if (bFit)
            item0->SetSizeHints(parent);
    }

    return item0;
}


