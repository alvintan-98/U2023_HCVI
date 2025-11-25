//-----------------------------------------------------------------------------
//
//  Workfile:       utils.cpp
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        4/3/2007 (dd/mm/yyyy)
//
//  Author:         Armen Margaryan
//
//  Description:    Utility functions for hifcon application.
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           4/3/2007
//  Author:         Armen Margaryan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------
#include "utils.h"
#include <sstream>
#include <cassert>
#include "amcl_logger.h"

//The following values should be modified according to Equipment's
//GEM/SECS documentation. These values are hard-coded for 
//this demo application. Note that not all of Equipment Collection Event 
//IDs are listed here.
const SECS_U4 g_ceControlStateChange    = 1;
const SECS_U4 g_ceEquipOffline          = 2;
const SECS_U4 g_ceControlStateLocal     = 3;
const SECS_U4 g_ceControlStateRemote    = 4;
const SECS_U4 g_ceTextMessageAck        = 5;
const SECS_U4 g_ceProcessStateChange    = 13;
const SECS_U4 g_ceECChanged             = 100;
const SECS_U4 g_cePPChanged             = 200;
const SECS_U4 g_ceSpoolingActivated     = 203;
const SECS_U4 g_ceSpoolingDeactivated   = 204;
const SECS_U4 g_ceSpoolTransmitFailre   = 205;
const SECS_U4 g_ceDUTResult             = 405;

const SECS_U4 g_cePS_PowerOff           = 15;
const SECS_U4 g_cePS_GemReady           = 16;
const SECS_U4 g_cePS_Init               = 17;
const SECS_U4 g_cePS_InitWithAlarms     = 18;
const SECS_U4 g_cePS_Idle               = 19;
const SECS_U4 g_cePS_IdleWithAlarms     = 20;
const SECS_U4 g_cePS_SettingUp          = 21;
const SECS_U4 g_cePS_Ready              = 22;
const SECS_U4 g_cePS_Executing          = 23;
const SECS_U4 g_cePS_Pausing            = 24;
const SECS_U4 g_cePS_Paused             = 25;
const SECS_U4 g_cePS_Checking           = 26;
const SECS_U4 g_cePS_AlarmPaused        = 27;
const SECS_U4 g_cePS_Aborting           = 28;
const SECS_U4 g_cePS_Stopping           = 29;

const SECS_U4 g_ceCLI_SEND_BEGIN        = 89;
const SECS_U4 g_ceCLI_SEND_END          = 90;
const SECS_U4 g_ceCLI_SEND_FAILED       = 91;

const SECS_U4 g_vidGemDateTime          = 1003;
const SECS_U4 g_vidGemProcessState      = 1005;
const SECS_U4 g_vidGemControlState      = 1008;
const SECS_U4 g_vidD10CLISendStatus     = 2105;

const SECS_U4 g_vidTsemSiteID           = 2036;
const SECS_U4 g_vidTsemHardBinID        = 2026;
const SECS_U4 g_vidTsemSoftBinID        = 2037;
const SECS_U4 g_vidTsemClassID          = 2022;
const SECS_U4 g_vidResultXCoord         = 2107;
const SECS_U4 g_vidResultYCoord         = 2108;
const SECS_U4 g_vidResultZCoord         = 2109;

const SECS_U4 g_vidTSEMOperatorID       = 60;

const SECS_U4 g_rptidDTPSCS             = 1;
const SECS_U4 g_rptidCLI_SEND_REP       = 2;
const SECS_U4 g_rptidDUT_RESULT         = 3;


const SECS_B g_CustERR                  = 64;

const std::string g_sSamplePP
(
    "<?xml version=\"1.0\"?>\n"
    "<document>\n"
    "<header Type= \"cgemSIM_PP\" Ver=\"1.0.0.0\"/>\n"
    "<body\n"
    "  Project = \"hifSample\"\n"
    "  Program = \"hifSample\"\n"
    "/>\n"
    "</document>"
);



using namespace amcl::util;
using namespace amcl::mt;

HIFConCB::HIFConCB(hifInst inst)
    : m_inst(inst)
    , m_bRecvCEID(false)
    , m_bProcCEID(false)
{
}

void HIFConCB::onInfoStr(void* pvUsrCtx, const char* pszInfoStr)
{
    //in this demo application the amcl::Logger is used, 
    //in the real application another logging facility can be used
    Logger* pLog = Logger::getInst();
    pLog->out(Logger::DIAG, "hifcon", pszInfoStr);
}

void HIFConCB::onErrorStr(void* pvUsrCtx, const char* pszErrorStr)
{
    //in this demo application the amcl::Logger is used, 
    //in the real application another logging facility can be used
    Logger* pLog = Logger::getInst();
    pLog->out(Logger::ERRR, "hifcon", pszErrorStr);
}

void HIFConCB::onConnect(void* pvUsrCtx)
{
    HIFConCB* pThis = (HIFConCB*)pvUsrCtx;
    assert(pThis != NULL);

    //1. establish GEM communications
    if(pThis->estabGEMComm() != 0)
    {
        onErrorStr(pThis, "Connection with equipment is refused");   
        return;
    }

    pThis->logCommState(true);

    //2. purge the spool content at equipment
    if(pThis->purgeSpool() != 0)
    {
        onErrorStr(pThis, "Equipment spool will not be purged");
    }

    //3. delete all previously defined reports and associated links
    if(pThis->deleteAllReports(0) != 0)
    {
        onErrorStr(pThis, "Reports deletion failed");
    }

    //4. define necessary reports
    std::list<SECS_U4> lstVID;
    
    //Date/Time, Process State, Control State reporting
    lstVID.push_back(g_vidGemDateTime);
    lstVID.push_back(g_vidGemProcessState);
    lstVID.push_back(g_vidGemControlState);
    if(pThis->defineReport(0, g_rptidDTPSCS, lstVID) != 0)
    {
        onErrorStr(pThis, "Report DTPSCS is not defined");
    }

    //CLI-SEND reporting
    lstVID.clear();
    lstVID.push_back(g_vidD10CLISendStatus);
    if(pThis->defineReport(0, g_rptidCLI_SEND_REP, lstVID) != 0)
    {
        onErrorStr(pThis, "Report CLI_SEND_REP is not defined");
    }

    /*
    //DUT_RESULT reporting
    lstVID.clear();
    lstVID.push_back(g_vidTsemSiteID);
    lstVID.push_back(g_vidTsemHardBinID);
    lstVID.push_back(g_vidTsemSoftBinID);
    lstVID.push_back(g_vidTsemClassID);
    lstVID.push_back(g_vidResultXCoord);
    lstVID.push_back(g_vidResultYCoord);
    lstVID.push_back(g_vidResultZCoord);
    if(pThis->defineReport(0, g_rptidDUT_RESULT, lstVID) != 0)
    {
        onErrorStr(pThis, "Report DUT_RESULT is not defined");
    }
    */

    //5. link defined reports to collection events, so
    //   the necessary information can be received while an event occurs
    //   at equipment.
    std::list<SECS_U4> lstRPTID;
    
    lstRPTID.push_back(g_rptidDTPSCS);
    if(pThis->linkEventReport(0, g_ceControlStateLocal, lstRPTID) != 0)
    {
        onErrorStr(pThis, "Link event report DTPSCS fails");
    }

    //CLI-SEND report link
    lstRPTID.clear();
    lstRPTID.push_back(g_rptidCLI_SEND_REP);
    if(pThis->linkEventReport(0, g_ceCLI_SEND_FAILED, lstRPTID) != 0)
    {
        onErrorStr(pThis, "Link event report CLI_SEND_REP fails");
    }

    /*
    //DUT_RESULT report link
    lstRPTID.clear();
    lstRPTID.push_back(g_rptidDUT_RESULT);
    if(pThis->linkEventReport(0, g_ceDUTResult, lstRPTID) != 0)
    {
        onErrorStr(pThis, "Link event report DUT_RESULT fails");
    }
    */

    //6. enabling all event reports
    std::list<SECS_U4> lstCEID; //note that the list remains empty, because
                                //all event reports are going to be enabled
    if(pThis->enableEventReports(true, lstCEID) != 0)
    {
        onErrorStr(pThis, "Enable event report fails");
    }

    //The following steps are just examples of Host interface usage
    
    //Sending a Process Program
    onInfoStr(pvUsrCtx, "Sending a sample PP to Equipment");
    SECS_B ACKC7 = pThis->sendPP();
    if(ACKC7 != 0)
    {
        onErrorStr(pThis, "Error while sending a PP");
    }
    
    //Requesting a Process Program
    onInfoStr(pvUsrCtx, "Requesting a sample PP from Equipment");
    std::string sPP;
    bool bStat = pThis->requestPP(sPP);
    if(!bStat)
    {
        onErrorStr(pThis, "Error while requesting a PP");
    }

    if(sPP != g_sSamplePP)
    {
        onErrorStr(pThis, "Sent and requested PPs do not match");
    }
   

    std::string sEquipDatTime;

    //Get Equipment Time
    onInfoStr(pvUsrCtx, "Getting equipment time");
    pThis->getEquipTime(sEquipDatTime);
    onInfoStr(pvUsrCtx, sEquipDatTime.c_str());

    //Set Equipment Time
    onInfoStr(pvUsrCtx, "Setting equipment time");
    SECS_B TIACK = pThis->setEquipTime("1975110121000000");
    if(TIACK != 0)
    {
        onErrorStr(pThis, "Error while setting time");
    }

    //Get Equipment Time
    onInfoStr(pvUsrCtx, "Getting equipment time");
    pThis->getEquipTime(sEquipDatTime);
    onInfoStr(pvUsrCtx, sEquipDatTime.c_str());

    std::string sOperID;

    //Get Equipment Constant Operator ID value
    onInfoStr(pvUsrCtx, "Getting Operator ID");
    SECS_B nRet = pThis->getVarValue_STR(g_vidTSEMOperatorID, sOperID);
    if(nRet == 0)
    {
        onInfoStr(pvUsrCtx, sOperID.c_str());
    }
    else
    {
        onErrorStr(pThis, "Error while getting Operator ID");
    }

    //Set Equipment Constant Operator ID value
    onInfoStr(pvUsrCtx, "Setting Operator ID");
    SECS_B EAC = pThis->setVarValueEC_STR(g_vidTSEMOperatorID, "Some Operator");
    if(EAC != 0)
    {
        onErrorStr(pThis, "Error while setting Operator ID");
    }

    //Get Equipment Constant Operator ID value
    onInfoStr(pvUsrCtx, "Getting Operator ID");
    nRet = pThis->getVarValue_STR(g_vidTSEMOperatorID, sOperID);
    if(nRet == 0)
    {
        onInfoStr(pvUsrCtx, sOperID.c_str());
    }
    else
    {
        onErrorStr(pThis, "Error while getting Operator ID");
    }

    //Sending "Are you there" to equipment
    onInfoStr(pvUsrCtx, "Sending 'are you there'");
    std::string sMDLN;
    std::string sSOFTREV;
    if(pThis->sendS1F1(sMDLN, sSOFTREV))
    {
        onInfoStr(pvUsrCtx, sMDLN.c_str());
        onInfoStr(pvUsrCtx, sSOFTREV.c_str());
    }
    else
    {
        onErrorStr(pThis, "Error while sending 'are you there'");
    }
}

void HIFConCB::onDisconnect(void* pvUsrCtx)
{
    HIFConCB* pThis = (HIFConCB*)pvUsrCtx;
    assert(pThis != NULL);

    pThis->logCommState(false);
}

void HIFConCB::onCollEvent(void* pvUsrCtx, SECS_U4 CEID, bool bAnnotated, 
                      const void* pRepData)
{
    //Processing of Equipment Collection Event. 
    //In this demo application we just logging the collection event received. 
    //In real application user can issue some action when receiving a 
    //particular collection event. 
    if(CEID == g_ceControlStateChange)
    {
        onInfoStr(pvUsrCtx, "Equipment control state has been changed");
    }
    else if(CEID == g_ceEquipOffline)
    {
        onInfoStr(pvUsrCtx, "Equipment control state is Offline");
    }
    else if(CEID == g_ceControlStateLocal)
    {
        onInfoStr(pvUsrCtx, "Equipment control state is Online Local");
    }
    else if(CEID == g_ceControlStateRemote)
    {
        onInfoStr(pvUsrCtx, "Equipment control state is Online Remote");
    }
    else if(CEID == g_ceTextMessageAck)
    {
        onInfoStr(pvUsrCtx, "Equipment acknowledges to the text message");
    }
    else if(CEID == g_ceProcessStateChange)
    {
        onInfoStr(pvUsrCtx, "Equipment process state has been changed");
    }
    else if(CEID == g_ceECChanged)
    {
        onInfoStr(pvUsrCtx, "Equipment Constant value has been changed");
    }
    else if(CEID == g_cePPChanged)
    {
        onInfoStr(pvUsrCtx, "Equipment Process Program has been changed");
    }
    else if(CEID == g_ceSpoolingActivated)
    {
        onInfoStr(pvUsrCtx, "Equipment spool has been activated");
    }
    else if(CEID == g_ceSpoolingDeactivated)
    {
        onInfoStr(pvUsrCtx, "Equipment spool has been deactivated");
    }
    else if(CEID == g_ceSpoolTransmitFailre)
    {
        onInfoStr(pvUsrCtx, "Equipment spool content transmit failure");
    }
    else if(CEID == g_ceDUTResult)
    {
        /*
        onInfoStr(pvUsrCtx, "Test result has been received");
        */
    }
    else if(CEID == g_cePS_PowerOff)
    {
        onInfoStr(pvUsrCtx, "Equipment process state is POWER OFF");
    }
    else if(CEID == g_cePS_GemReady)
    {
        onInfoStr(pvUsrCtx, "Equipment process state is GEM READY");
    }
    else if(CEID == g_cePS_Init)
    {
        onInfoStr(pvUsrCtx, "Equipment process state is INIT");
    }
    else if(CEID == g_cePS_InitWithAlarms)
    {
        onInfoStr(pvUsrCtx, "Equipment process state is INIT WITH ALARMS");
    }
    else if(CEID == g_cePS_Idle)
    {
        onInfoStr(pvUsrCtx, "Equipment process state is IDLE");
    }
    else if(CEID == g_cePS_IdleWithAlarms)
    {
        onInfoStr(pvUsrCtx, "Equipment process state is IDLE WITH ALARMS");
    }
    else if(CEID == g_cePS_SettingUp)
    {
        onInfoStr(pvUsrCtx, "Equipment process state is SETTING UP");
    }
    else if(CEID == g_cePS_Ready)
    {
        onInfoStr(pvUsrCtx, "Equipment process state is READY");
    }
    else if(CEID == g_cePS_Executing)
    {
        onInfoStr(pvUsrCtx, "Equipment process state is EXECUTING");
    }
    else if(CEID == g_cePS_Pausing)
    {
        onInfoStr(pvUsrCtx, "Equipment process state is PAUSING");
    }
    else if(CEID == g_cePS_Paused)
    {
        onInfoStr(pvUsrCtx, "Equipment process state is PAUSED");
    }
    else if(CEID == g_cePS_Checking)
    {
        onInfoStr(pvUsrCtx, "Equipment process state is CHECKING");
    }
    else if(CEID == g_cePS_AlarmPaused)
    {
        onInfoStr(pvUsrCtx, "Equipment process state is ALARM PAUSED");
    }
    else if(CEID == g_cePS_Aborting)
    {
        onInfoStr(pvUsrCtx, "Equipment process state is ABORTING");
    }
    else if(CEID == g_cePS_Stopping)
    {
        onInfoStr(pvUsrCtx, "Equipment process state is STOPPING");
    }
    else if(CEID == g_ceCLI_SEND_BEGIN)
    {
        onInfoStr(pvUsrCtx, "CLI command processing is started");
    }
    else if(CEID == g_ceCLI_SEND_END)
    {
        onInfoStr(pvUsrCtx, "CLI command processing is ended");
    }
    else if(CEID == g_ceCLI_SEND_FAILED)
    {
        onInfoStr(pvUsrCtx, "CLI command processing is failed");
    }
    else
    {
        std::ostringstream ss;
        ss << "Collection Event ID: " << CEID;
        onInfoStr(pvUsrCtx, ss.str().c_str());
    }
    
    const SECS_DI di = (const SECS_DI)pRepData;
    std::string sRepData;
    if(getRepData(di, bAnnotated, sRepData))
    {
        if(!sRepData.empty())
        {
            onInfoStr(pvUsrCtx, sRepData.c_str());
        }
    }
}

void HIFConCB::onAlarm(void* pvUsrCtx, SECS_U4 ALID, SECS_B ALCD, 
                       const char* pszALTX)
{
    std::ostringstream ss;
    ss << "Alarm '" << pszALTX << "'";

    if((ALCD & 0x80))
    {
        ss << " is set";
    }
    else
    {
        ss << " is cleared";
    }
    onInfoStr(pvUsrCtx, ss.str().c_str());
}

void HIFConCB::onTrace(void* pvUsrCtx, SECS_U4 TRID, SECS_U4 SMPLN, 
             const char* pszSTIME, const void* pSVVals)
{
    std::ostringstream ss;
    ss << "Trace ID: " << TRID << " Sample number: " << SMPLN << 
        " Sample Time: " << pszSTIME;
    onInfoStr(pvUsrCtx, ss.str().c_str());
}

SECS_B HIFConCB::onSendPP(void* pvUsrCtx, const char* pszPPID, 
                          const char* pPPBody, SECS_COUNT nSize)
{
    SECS_B ret  = 1;     
    FILE* pFile = NULL; 
    if((pFile = fopen(pszPPID, "wb")) != NULL)
    {
        SECS_COUNT iCount = fwrite(pPPBody, sizeof(char), nSize, pFile);
        if (iCount == nSize)
        {
            ret = 0;
        }
        fclose(pFile);
    }

    return ret;
}

SECS_COUNT HIFConCB::getPPBodySize(void* pvUsrCtx, const char* pszPPID)
{
    SECS_COUNT ret = 0;
    FILE* pFile = NULL; 

    if((pFile = fopen(pszPPID, "rb")) != NULL)
    {
        int iRes = fseek(pFile, 0, SEEK_END);
        if(iRes == 0)
        {
            ret = (SECS_COUNT)ftell(pFile);
        }
        fclose(pFile);
    }

    return ret;
}

bool HIFConCB::onRequestPP(void* pvUsrCtx, const char* pszPPID, 
                             char* pPPBody, SECS_COUNT nBodySize)
{
    bool bRet = false;
    FILE* pFile = NULL; 
    if((pFile = fopen(pszPPID, "rb")) != NULL)
    {
        int iCount = fread(pPPBody, sizeof(char), nBodySize, pFile);
        if (iCount)
        {
            bRet = true;
        }
        fclose(pFile);
    }

    return bRet;
}

void HIFConCB::onTerminalText(void* pvUsrCtx, SECS_B TID, 
                              const char* pszText)
{
    std::ostringstream ss;
    ss << "Terminal ID: " << (int)TID << "\n" << pszText;
    onInfoStr(pvUsrCtx, ss.str().c_str());
}

bool HIFConCB::sendS1F1(std::string& sMDLN, std::string& sSOFTREV)
{
    //Creating S1F1 message
    SECS_DI diDataIn = NULL;
    if(!di_create(diDataIn))
    {
        onErrorStr(this, "Error while creating S1F1");
        return false; 
    }

    if(di_setValue(diDataIn, SEMI_L, NULL, 0) == WRONG_COUNT)
    {
        di_destroy(diDataIn);
        onErrorStr(this, "Error while creating S1F1");
        return false; 
    }

    SECS_DI diDataOut = NULL; // this will be allocated by library
                              // and need to be freed by hif_freeSECS_DI()

    e_hifStatus stat = hif_sendSxFy(m_inst, 1, 1, true, diDataIn, diDataOut);
    if(stat != hif_STAT_OK)
    {
        onErrorStr(this, hif_getStatusDesc(stat));
        return false; 
    }

    //the message sent is no more required;
    di_destroy(diDataIn);

    //processing the reply
    if(!di_initGet(diDataOut))
    {
        hif_freeSECS_DI(diDataOut);
        onErrorStr(this, "Error while processing S1F2");
        return false; 
    }
    
    if(di_getValue(diDataOut, SEMI_L, NULL, 2) == WRONG_COUNT)
    {
        hif_freeSECS_DI(diDataOut);
        onErrorStr(this, "Error while processing S1F2");
        return false; 
    }

    //reading MDLN
    SECS_COUNT nCount = di_getCount(diDataOut);
    eSEMISecsType type = di_getType(diDataOut);

    if(type != SEMI_A || nCount == WRONG_COUNT)
    {
        hif_freeSECS_DI(diDataOut);
        onErrorStr(this, "Error while processing S1F2");
        return false; 
    }
    readAs_SEMI_A(diDataOut, sMDLN);

    //reading SOFTREV
    nCount = di_getCount(diDataOut);
    type = di_getType(diDataOut);

    if(type != SEMI_A || nCount == WRONG_COUNT)
    {
        hif_freeSECS_DI(diDataOut);
        onErrorStr(this, "Error while processing S1F2");
        return false; 
    }
    readAs_SEMI_A(diDataOut, sSOFTREV);
    hif_freeSECS_DI(diDataOut);

    return true;
}

SECS_B HIFConCB::estabGEMComm()
{
    char szMDLN[MAX_MDLN_STR + 1] = {0};
    char szSOFTREV[MAX_SOFTREV_STR + 1] = {0};
    SECS_B COMMACK = 1; //error

    e_hifStatus stat = hif_estabGEMComm(m_inst, COMMACK, szMDLN, szSOFTREV);
    if(stat != hif_STAT_OK)
    {
        onErrorStr(this, hif_getStatusDesc(stat));
        return COMMACK;
    }
    
    m_sMDLN = szMDLN;
    m_sSOFTREV = szSOFTREV;

    return COMMACK;
}

SECS_B HIFConCB::purgeSpool()
{
    SECS_B RSDA = 1; //error
    e_hifStatus stat = hif_purgeEquipSpool(m_inst, RSDA);
    if(stat != hif_STAT_OK)
    {
        onErrorStr(this, hif_getStatusDesc(stat));
    }

    return RSDA;
}

SECS_B HIFConCB::sendPP()
{
    SECS_B ACKC7 = 1; //error

    e_hifStatus stat = hif_sendPP(m_inst, "hifSAMPLE", g_sSamplePP.c_str(), 
        g_sSamplePP.size(), ACKC7);

    if(stat != hif_STAT_OK)
    {
        onErrorStr(this, hif_getStatusDesc(stat));
    }
    
    return ACKC7;
}

bool HIFConCB::requestPP(std::string& sPP)
{
    bool bSuccessPP = false;
    SECS_COUNT nBodySize = 0;
    char* pszPPBody = NULL; // this will be allocated by library
                            // and need to be freed by hif_freeString()
    
    e_hifStatus stat = hif_requestPP(m_inst, "hifSAMPLE", 
        pszPPBody, nBodySize, bSuccessPP);
    
    if(stat == hif_STAT_OK)
    {
        if(bSuccessPP)
        {
            sPP.assign(pszPPBody, nBodySize);
        }
    }
    else
    {
        onErrorStr(this, hif_getStatusDesc(stat));
    }

    hif_freeString(pszPPBody);
    
    return bSuccessPP;
}

SECS_B HIFConCB::deleteAllReports(SECS_U4 nDATAID)
{
    onInfoStr(this, "Deleting all reports");

    SECS_B DRACK = 1;

    //Creating reports list
    SECS_DI diParams = NULL;
    if(!di_create(diParams))
    {
        onErrorStr(this, "Error while creating report parameters object");
        return g_CustERR; 
    }

    if(di_setValue(diParams, SEMI_L, NULL, 0) == WRONG_COUNT)
    {
        di_destroy(diParams);
        onErrorStr(this, "Error while creating report parameters object");
        return g_CustERR; 
    }

    e_hifStatus stat = hif_defineReport(m_inst, nDATAID, diParams, DRACK);
    if(stat == hif_STAT_OK)
    {
        std::ostringstream ss;
        ss << "Deleting all reports status: " << (int)DRACK;
        onInfoStr(this, ss.str().c_str());
    }
    else
    {
        onErrorStr(this, hif_getStatusDesc(stat));
    }

    hif_freeSECS_DI(diParams);

    return DRACK;
}

SECS_B HIFConCB::defineReport(SECS_U4 nDATAID, SECS_U4 nRPTID, 
                              const std::list<SECS_U4>& lstVID)
{
    onInfoStr(this, "Defining report");

    SECS_B DRACK = 1;

    //Creating reports list
    SECS_DI diParams = NULL;
    if(!di_create(diParams))
    {
        onErrorStr(this, "Error while creating report parameters object");
        return g_CustERR; 
    }

    if(di_setValue(diParams, SEMI_L, NULL, 1) == WRONG_COUNT)
    {
        di_destroy(diParams);
        onErrorStr(this, "Error while creating report parameters object");
        return g_CustERR; 
    }

    if(di_setValue(diParams, SEMI_L, NULL, 2) == WRONG_COUNT)
    {
        di_destroy(diParams);
        onErrorStr(this, "Error while creating report parameters object");
        return g_CustERR; 
    }

    if(di_setValue(diParams, SEMI_U4, &nRPTID, 1) == WRONG_COUNT)
    {
        di_destroy(diParams);
        onErrorStr(this, "Error while creating report parameters object");
        return g_CustERR; 
    }

    if(di_setValue(diParams, SEMI_L, NULL,lstVID.size()) == WRONG_COUNT)
    {
        di_destroy(diParams);
        onErrorStr(this, "Error while creating report parameters object");
        return g_CustERR; 
    }

    std::list<SECS_U4>::const_iterator it;
    for(it = lstVID.begin(); it != lstVID.end(); ++it)
    {
        const SECS_U4& VID = *it;
        if(di_setValue(diParams, SEMI_U4, &VID, 1) == WRONG_COUNT)
        {
            di_destroy(diParams);
            onErrorStr(this, "Error while creating report parameters object");
            return g_CustERR; 
        }
    }

    e_hifStatus stat = hif_defineReport(m_inst, nDATAID, diParams, DRACK);
    if(stat == hif_STAT_OK)
    {
        std::ostringstream ss;
        ss << "Define report status: " << (int)DRACK;
        onInfoStr(this, ss.str().c_str());
    }
    else
    {
        onErrorStr(this, hif_getStatusDesc(stat));
    }

    hif_freeSECS_DI(diParams);

    return DRACK;
}

SECS_B HIFConCB::linkEventReport(SECS_U4 nDATAID, SECS_U4 nCEID, 
                                 const std::list<SECS_U4>& lstRPTID)
{
    onInfoStr(this, "Linking event report");

    SECS_B LRACK = 1;

    //Creating reports list
    SECS_DI diParams = NULL;
    if(!di_create(diParams))
    {
        onErrorStr(this, "Error while creating report parameters object");
        return g_CustERR; 
    }

    if(di_setValue(diParams, SEMI_L, NULL, 1) == WRONG_COUNT)
    {
        di_destroy(diParams);
        onErrorStr(this, "Error while creating report parameters object");
        return g_CustERR; 
    }

    if(di_setValue(diParams, SEMI_L, NULL, 2) == WRONG_COUNT)
    {
        di_destroy(diParams);
        onErrorStr(this, "Error while creating report parameters object");
        return g_CustERR; 
    }

    if(di_setValue(diParams, SEMI_U4, &nCEID, 1) == WRONG_COUNT)
    {
        di_destroy(diParams);
        onErrorStr(this, "Error while creating report parameters object");
        return g_CustERR; 
    }

    if(di_setValue(diParams, SEMI_L, NULL,lstRPTID.size()) == WRONG_COUNT)
    {
        di_destroy(diParams);
        onErrorStr(this, "Error while creating report parameters object");
        return g_CustERR; 
    }

    std::list<SECS_U4>::const_iterator it;
    for(it = lstRPTID.begin(); it != lstRPTID.end(); ++it)
    {
        const SECS_U4& RPTID = *it;
        if(di_setValue(diParams, SEMI_U4, &RPTID, 1) == WRONG_COUNT)
        {
            di_destroy(diParams);
            onErrorStr(this, "Error while creating report parameters object");
            return g_CustERR; 
        }
    }

    e_hifStatus stat = hif_linkEventReport(m_inst, nDATAID, diParams, LRACK);
    if(stat == hif_STAT_OK)
    {
        std::ostringstream ss;
        ss << "Link event report status: " << (int)LRACK;
        onInfoStr(this, ss.str().c_str());
    }
    else
    {
        onErrorStr(this, hif_getStatusDesc(stat));
    }

    hif_freeSECS_DI(diParams);

    return LRACK;
}


SECS_B HIFConCB::enableEventReports(bool bEnable, 
                                    const std::list<SECS_U4>& lstCEID)
{
    if(bEnable)
    {
        onInfoStr(this, "Enabling event reports");
    }
    else
    {
        onInfoStr(this, "Disabling event reports");
    }

    SECS_B ERACK = 1;

    //Creating reports list
    SECS_DI diParams = NULL;
    if(!di_create(diParams))
    {
        onErrorStr(this, "Error while creating report parameters object");
        return g_CustERR; 
    }

    if(di_setValue(diParams, SEMI_L, NULL, lstCEID.size()) == WRONG_COUNT)
    {
        di_destroy(diParams);
        onErrorStr(this, "Error while creating report parameters object");
        return g_CustERR; 
    }

    std::list<SECS_U4>::const_iterator it;
    for(it = lstCEID.begin(); it != lstCEID.end(); ++it)
    {
        const SECS_U4& CEID = *it;
        if(di_setValue(diParams, SEMI_U4, &CEID, 1) == WRONG_COUNT)
        {
            di_destroy(diParams);
            onErrorStr(this, "Error while creating report parameters object");
            return g_CustERR; 
        }
    }

    e_hifStatus stat;
    if(bEnable)
    {
        stat = hif_enableEventReport(m_inst, diParams, ERACK);
    }
    else
    {
        stat = hif_enableEventReport(m_inst, diParams, ERACK);
    }

    if(stat == hif_STAT_OK)
    {
        std::ostringstream ss;
        if(bEnable)
        {
            ss << "Enable event report status: ";
        }
        else
        {
            ss << "Disable event report status: ";
        }
        ss << (int)ERACK;
        onInfoStr(this, ss.str().c_str());
    }
    else
    {
        onErrorStr(this, hif_getStatusDesc(stat));
    }

    hif_freeSECS_DI(diParams);

    return ERACK;
}

SECS_B HIFConCB::goOffline()
{
    SECS_B OFLACK = 1;
    
    e_hifStatus stat = hif_goOffline(m_inst, OFLACK);

    if(stat == hif_STAT_OK)
    {
        std::ostringstream ss;
        ss << "Offline request status is: " << (int)OFLACK;
        onInfoStr(this, ss.str().c_str());
    }
    else
    {
        onErrorStr(this, hif_getStatusDesc(stat));
    }

    return OFLACK;
}

SECS_B HIFConCB::goOnline()
{
    SECS_B ONLACK = 1;

    e_hifStatus stat = hif_goOnline(m_inst, ONLACK);

    if(stat == hif_STAT_OK)
    {
        std::ostringstream ss;
        ss << "Online request status is: " << (int)ONLACK;
        onInfoStr(this, ss.str().c_str());
    }
    else
    {
        onErrorStr(this, hif_getStatusDesc(stat));
    }

    return ONLACK;
}

SECS_B HIFConCB::setEquipTime(const std::string& sTime)
{
    SECS_B TIACK = 1;

    e_hifStatus stat = hif_setEquipTime(m_inst, sTime.c_str(), TIACK);

    if(stat == hif_STAT_OK)
    {
        std::ostringstream ss;
        ss << "Set time status is: " << (int)TIACK;
        onInfoStr(this, ss.str().c_str());
    }
    else
    {
        onErrorStr(this, hif_getStatusDesc(stat));
    }

    return TIACK;
}

void HIFConCB::getEquipTime(std::string& sTime)
{
    char* pszDateTime = NULL; // this will be allocated by library
                              // and need to be freed by hif_freeString()
    e_hifStatus stat = hif_getEquipTime(m_inst, pszDateTime);

    if(stat == hif_STAT_OK)
    {
        sTime = pszDateTime;
    }
    else
    {
        onErrorStr(this, hif_getStatusDesc(stat));
    }   

    hif_freeString(pszDateTime);
}

SECS_B HIFConCB::setVarValueEC_STR(SECS_U4 nECID, const std::string& sVal)
{
    //Creating reports list
    SECS_DI diParams = NULL;
    if(!di_create(diParams))
    {
        onErrorStr(this, "Error while creating var value object");
        return g_CustERR; 
    }

    if(di_setValue(diParams, SEMI_A, sVal.c_str(), sVal.size()) == WRONG_COUNT)
    {
        di_destroy(diParams);
        onErrorStr(this, "Error while creating var value object");
        return g_CustERR; 
    }

    SECS_B EAC = 1;

    e_hifStatus stat = hif_setVarValueEC(m_inst, nECID, diParams, EAC);

    if(stat == hif_STAT_OK)
    {
        std::ostringstream ss;
        ss << "Set EC value string status is: " << (int)EAC;
        onInfoStr(this, ss.str().c_str());
    }
    else
    {
        onErrorStr(this, hif_getStatusDesc(stat));
    }   

    di_destroy(diParams);
    
    return EAC;
}

SECS_B HIFConCB::getVarValue_STR(SECS_U4 nECID, std::string& sVal)
{
    SECS_B nRet = 0;
    SECS_DI diValues = NULL; // this will be allocated by library
                             // and need to be freed by hif_freeSECS_DI()

    e_hifStatus stat = hif_getVarValues(m_inst, &nECID, 1, diValues);
    if(stat == hif_STAT_OK)
    {
        SECS_COUNT nCount = di_getValue(diValues, SEMI_L, NULL);
        if(nCount == WRONG_COUNT)
        {
            hif_freeSECS_DI(diValues);
            onErrorStr(this, "Error while getting variable value");
            return g_CustERR; 
        }

        nCount = di_getCount(diValues);
        eSEMISecsType type = di_getType(diValues);

        if(type != SEMI_A || nCount == WRONG_COUNT)
        {
            hif_freeSECS_DI(diValues);
            onErrorStr(this, "Error while getting variable value");
            return g_CustERR; 
        }
        readAs_SEMI_A(diValues, sVal);
    }
    else
    {
        onErrorStr(this, hif_getStatusDesc(stat));
    }

    hif_freeSECS_DI(diValues);

    return nRet;
}

SECS_B HIFConCB::sendGO_LOCAL()
{
    onInfoStr(this, "Sending GO-LOCAL to Equipment");

    SECS_B HCACK = 1;

    SECS_DI diCmdParamsOut = NULL; // this will be allocated by library
                                   // and need to be freed by hif_freeSECS_DI()

    e_hifStatus stat = hif_hostCmdSend(m_inst, "GO-LOCAL", 
        NULL, HCACK, diCmdParamsOut);

    if(stat == hif_STAT_OK)
    {
        std::ostringstream ss;
        ss << "GO-LOCAL status: " << (int)HCACK;
        onInfoStr(this, ss.str().c_str());
    }
    else
    {
        onErrorStr(this, hif_getStatusDesc(stat));
    }

    hif_freeSECS_DI(diCmdParamsOut);

    return HCACK;
}

SECS_B HIFConCB::sendGO_REMOTE()
{
    onInfoStr(this, "Sending GO-REMOTE to Equipment");

    SECS_B HCACK = 1;

    SECS_DI diCmdParamsOut = NULL; // this will be allocated by library
                                   // and need to be freed by hif_freeSECS_DI()

    e_hifStatus stat = hif_hostCmdSend(m_inst, "GO-REMOTE", 
        NULL, HCACK, diCmdParamsOut);

    if(stat == hif_STAT_OK)
    {
        std::ostringstream ss;
        ss << "GO-REMOTE status: " << (int)HCACK;
        onInfoStr(this, ss.str().c_str());
    }
    else
    {
        onErrorStr(this, hif_getStatusDesc(stat));        
    }

    hif_freeSECS_DI(diCmdParamsOut);

    return HCACK;
}

SECS_B HIFConCB::sendSTART_EXEC()
{
    onInfoStr(this, "Sending START-EXEC to Equipment");

    SECS_B HCACK = 1;

    SECS_DI diCmdParamsOut = NULL; // this will be allocated by library
                                   // and need to be freed by hif_freeSECS_DI()

    e_hifStatus stat = hif_hostCmdSend(m_inst, "START-EXEC", 
        NULL, HCACK, diCmdParamsOut);

    if(stat == hif_STAT_OK)
    {
        std::ostringstream ss;
        ss << "START-EXEC status: " << (int)HCACK;
        onInfoStr(this, ss.str().c_str());
    }
    else
    {
        onErrorStr(this, hif_getStatusDesc(stat));
    }

    hif_freeSECS_DI(diCmdParamsOut);

    return HCACK;
}

SECS_B HIFConCB::sendSTOP_EXEC()
{
    onInfoStr(this, "Sending STOP-EXEC to Equipment");

    SECS_B HCACK = 1;

    SECS_DI diCmdParamsOut = NULL; // this will be allocated by library
                                   // and need to be freed by hif_freeSECS_DI()

    e_hifStatus stat = hif_hostCmdSend(m_inst, "STOP-EXEC", 
        NULL, HCACK, diCmdParamsOut);

    if(stat == hif_STAT_OK)
    {
        std::ostringstream ss;
        ss << "STOP-EXEC status: " << (int)HCACK;
        onInfoStr(this, ss.str().c_str());
    }
    else
    {
        onErrorStr(this, hif_getStatusDesc(stat));        
    }
    

    hif_freeSECS_DI(diCmdParamsOut);

    return HCACK;
}

SECS_B HIFConCB::sendPP_SELECT(const std::string& sPPID)
{
    onInfoStr(this, "Sending PP-SELECT to Equipment");

    SECS_B HCACK = 1;

    //Creating input parameters of PP-SELECT command
    SECS_DI diCmdParamsIn = NULL;
    if(!di_create(diCmdParamsIn))
    {
        onErrorStr(this, "Error while creating PP-SELECT parameters object");
        return g_CustERR; 
    }

    if(di_setValue(diCmdParamsIn, SEMI_L, NULL, 1) == WRONG_COUNT)
    {
        di_destroy(diCmdParamsIn);
        onErrorStr(this, "Error while creating PP-SELECT parameters object");
        return g_CustERR; 
    }

    if(di_setValue(diCmdParamsIn, SEMI_L, NULL, 2) == WRONG_COUNT)
    {
        di_destroy(diCmdParamsIn);
        onErrorStr(this, "Error while creating PP-SELECT parameters object");
        return g_CustERR; 
    }

    if(di_setValue(diCmdParamsIn, SEMI_A, "PPID", 4) == WRONG_COUNT)
    {
        di_destroy(diCmdParamsIn);
        onErrorStr(this, "Error while creating PP-SELECT parameters object");
        return g_CustERR; 
    }

    if(di_setValue(diCmdParamsIn, SEMI_A, sPPID.c_str(), 
        sPPID.size()) == WRONG_COUNT)
    {
        di_destroy(diCmdParamsIn);
        onErrorStr(this, "Error while creating PP-SELECT parameters object");
        return g_CustERR; 
    }
    

    SECS_DI diCmdParamsOut = NULL; // this will be allocated by library
                                   // and need to be freed by hif_freeSECS_DI()

    e_hifStatus stat = hif_hostCmdSendEx(m_inst, 0, NULL, "PP-SELECT", 
        diCmdParamsIn, HCACK, diCmdParamsOut);

    if(stat == hif_STAT_OK)
    {
        std::ostringstream ss;
        ss << "PP-SELECT status: " << (int)HCACK;
        onInfoStr(this, ss.str().c_str());
    }
    else
    {
        onErrorStr(this, hif_getStatusDesc(stat));
    }

    hif_freeSECS_DI(diCmdParamsOut);
    di_destroy(diCmdParamsIn);

    return HCACK;
}

SECS_B HIFConCB::sendSTART()
{
    onInfoStr(this, "Sending START to Equipment");

    SECS_B HCACK = 1;
   
    SECS_DI diCmdParamsOut = NULL; // this will be allocated by library
                                   // and need to be freed by hif_freeSECS_DI()

    e_hifStatus stat = hif_hostCmdSendEx(m_inst, 0, NULL, "START", 
        NULL, HCACK, diCmdParamsOut);

    if(stat == hif_STAT_OK)
    {
        std::ostringstream ss;
        ss << "START status: " << (int)HCACK;
        onInfoStr(this, ss.str().c_str());
    }
    else
    {
        onErrorStr(this, hif_getStatusDesc(stat));
    }

    hif_freeSECS_DI(diCmdParamsOut);

    return HCACK;
}

SECS_B HIFConCB::sendSTOP()
{
    onInfoStr(this, "Sending STOP to Equipment");

    SECS_B HCACK = 1;

    SECS_DI diCmdParamsOut = NULL; // this will be allocated by library
                                   // and need to be freed by hif_freeSECS_DI()

    e_hifStatus stat = hif_hostCmdSend(m_inst, "STOP", 
        NULL, HCACK, diCmdParamsOut);

    if(stat == hif_STAT_OK)
    {
        std::ostringstream ss;
        ss << "STOP status: " << (int)HCACK;
        onInfoStr(this, ss.str().c_str());
    }
    else
    {
        onErrorStr(this, hif_getStatusDesc(stat));
    }

    hif_freeSECS_DI(diCmdParamsOut);

    return HCACK;
}

SECS_B HIFConCB::sendABORT()
{
    onInfoStr(this, "Sending ABORT to Equipment");

    SECS_B HCACK = 1;

    SECS_DI diCmdParamsOut = NULL; // this will be allocated by library
                                   // and need to be freed by hif_freeSECS_DI()

    e_hifStatus stat = hif_hostCmdSend(m_inst, "ABORT", 
        NULL, HCACK, diCmdParamsOut);

    if(stat == hif_STAT_OK)
    {
        std::ostringstream ss;
        ss << "ABORT status: " << (int)HCACK;
        onInfoStr(this, ss.str().c_str());
    }
    else
    {
        onErrorStr(this, hif_getStatusDesc(stat));
    }

    hif_freeSECS_DI(diCmdParamsOut);

    return HCACK;
}

SECS_B HIFConCB::sendPAUSE()
{
    onInfoStr(this, "Sending PAUSE to Equipment");

    SECS_B HCACK = 1;

    SECS_DI diCmdParamsOut = NULL; // this will be allocated by library
                                   // and need to be freed by hif_freeSECS_DI()

    e_hifStatus stat = hif_hostCmdSend(m_inst, "PAUSE", 
        NULL, HCACK, diCmdParamsOut);

    if(stat == hif_STAT_OK)
    {
        std::ostringstream ss;
        ss << "PAUSE status: " << (int)HCACK;
        onInfoStr(this, ss.str().c_str());
    }
    else
    {
        onErrorStr(this, hif_getStatusDesc(stat));
    }

    hif_freeSECS_DI(diCmdParamsOut);

    return HCACK;
}

SECS_B HIFConCB::sendRESUME()
{
    onInfoStr(this, "Sending RESUME to Equipment");

    SECS_B HCACK = 1;

    SECS_DI diCmdParamsOut = NULL; // this will be allocated by library
                                   // and need to be freed by hif_freeSECS_DI()

    e_hifStatus stat = hif_hostCmdSend(m_inst, "RESUME", 
        NULL, HCACK, diCmdParamsOut);

    if(stat == hif_STAT_OK)
    {
        std::ostringstream ss;
        ss << "RESUME status: " << (int)HCACK;
        onInfoStr(this, ss.str().c_str());
    }
    else
    {
        onErrorStr(this, hif_getStatusDesc(stat));
    }

    hif_freeSECS_DI(diCmdParamsOut);

    return HCACK;
}

SECS_B HIFConCB::sendCLI_SEND(const std::string& sCLICmd)
{
    onInfoStr(this, "Sending CLI-SEND to Equipment");

    SECS_B HCACK = 1;

    //Creating input parameters of CLI-SEND command
    SECS_DI diCmdParamsIn = NULL;
    if(!di_create(diCmdParamsIn))
    {
        onErrorStr(this, "Error while creating CLI-SEND parameters object");
        return g_CustERR; 
    }

    if(di_setValue(diCmdParamsIn, SEMI_L, NULL, 1) == WRONG_COUNT)
    {
        di_destroy(diCmdParamsIn);
        onErrorStr(this, "Error while creating CLI-SEND parameters object");
        return g_CustERR; 
    }

    if(di_setValue(diCmdParamsIn, SEMI_L, NULL, 2) == WRONG_COUNT)
    {
        di_destroy(diCmdParamsIn);
        onErrorStr(this, "Error while creating CLI-SEND parameters object");
        return g_CustERR; 
    }

    char szParam[] = "VALUE";

    if(di_setValue(diCmdParamsIn, SEMI_A, szParam, 
        strlen(szParam)) == WRONG_COUNT)
    {
        di_destroy(diCmdParamsIn);
        onErrorStr(this, "Error while creating CLI-SEND parameters object");
        return g_CustERR; 
    }

    if(di_setValue(diCmdParamsIn, SEMI_A, sCLICmd.c_str(), 
        sCLICmd.size()) == WRONG_COUNT)
    {
        di_destroy(diCmdParamsIn);
        onErrorStr(this, "Error while creating CLI-SEND parameters object");
        return g_CustERR; 
    }

    SECS_DI diCmdParamsOut = NULL; // this will be allocated by library
                                   // and need to be freed by hif_freeSECS_DI()

    e_hifStatus stat = hif_hostCmdSend(m_inst, "CLI-SEND", 
        diCmdParamsIn, HCACK, diCmdParamsOut);

    if(stat == hif_STAT_OK)
    {
        std::ostringstream ss;
        ss << "CLI-SEND status: " << (int)HCACK;
        onInfoStr(this, ss.str().c_str());
    }
    else
    {
        onErrorStr(this, hif_getStatusDesc(stat));
    }

    hif_freeSECS_DI(diCmdParamsOut);

    return HCACK;
}

bool HIFConCB::readIndividualRepData(const SECS_DI di, bool bAnnotated, 
                                     std::ostringstream& ss)
{
    if(bAnnotated)
    {
        //In annotated reports each value is represented
        //in a list of 2 elements: 
        if(di_getValue(di, SEMI_L, NULL, 2) == WRONG_COUNT)
        {
            return false;
        }
        
        //1: Variable ID
        SECS_U4 nVID = 0;
        if(di_getValue(di, SEMI_U4, &nVID, 1) == WRONG_COUNT)
        {
            return false;
        }
        ss << "\t" << "VID = " << nVID;
    }

    //2: Variable Value
    if(!displayDIValue(di, ss))
    {
        return false;
    }

    return true;
}

bool HIFConCB::displayDIValue(const SECS_DI di, std::ostringstream& ss)
{
    SECS_I8 i8Val = 0;
    SECS_U8 u8Val = 0;
    SECS_F8 f8Val = 0.0;
    std::string sVal;

    while(di_isValueExist(di))
    {
        eSEMISecsType type = di_getType(di);
        SECS_COUNT cnt  = di_getCount(di);

    
        if(type == SEMI_A)
        {
            if(!readAs_SEMI_A(di, sVal))
            {
                return false;
            }
            ss << "Value = " << sVal.c_str() << "\n";
        }
        else if(cnt == 1 && 
            (type == SEMI_U1 || 
            type == SEMI_U2 ||
            type == SEMI_U4 ||
            type == SEMI_U8))
        {
            u8Val = 0;
            di_getValue(di, type, &u8Val, 1);

            ss << "Value = " << u8Val << "\n";
        }
        else if(cnt == 1 && 
            (type == SEMI_I1 || 
            type == SEMI_I2 ||
            type == SEMI_I4 ||
            type == SEMI_I8))
        {
            i8Val = 0;
            di_getValue(di, type, &i8Val, 1);

            ss << "Value = " << i8Val << "\n";
        }
        else if(cnt == 1 && 
            (type == SEMI_F4 || 
            type == SEMI_F8))
        {
            f8Val = 0.0;
            di_getValue(di, type, &f8Val, 1);

            ss << "Value = " << f8Val << "\n";
        }
        else if(type == SEMI_L)
        {
            di_getValue(di, type, NULL);
            ss << "\n" << "List of " << cnt << " element(s)\n";
        }
        else
        {
            di_skipValue(di);
            ss << "Value = " << "Non displayble" << "\n";
        }
    }

    return true;
}

bool HIFConCB::readAs_SEMI_A(const SECS_DI di, std::string& sVal)
{
    char* pszVal = NULL;
    try
    {
        SECS_COUNT nCount = di_getCount(di);
        if(nCount == WRONG_COUNT)
        {
            return false;
        }

        if(nCount == 0)
        {
            di_skipValue(di);
            sVal = "";
        }
        else
        {
            pszVal = new char[nCount];

            di_getValue(di, SEMI_A, pszVal, nCount);
            sVal.assign(pszVal, nCount);

            delete[] pszVal;
        }
    }
    catch (...) 
    {
        delete[] pszVal;
    }

    return true;
}

bool HIFConCB::getRepData(const SECS_DI di, bool bAnnotated, 
                          std::string& sRepData)
{
    SECS_U4 nRPTID = 0;
    std::ostringstream ss;

    //First we need to set the data item internal pointer to the 
    //begin of data item
    if(!di_initGet(di))
    {
        return false;
    }
    
    //Reports are stored within a list
    SECS_COUNT nRepCount = di_getValue(di, SEMI_L, NULL);
    if(nRepCount == WRONG_COUNT)
    {
        return false;
    }

    for (SECS_COUNT i = 0; i < nRepCount; ++i)
    {
        //Each report contain a list of 2 values:
        if(di_getValue(di, SEMI_L, NULL, 2) == WRONG_COUNT)
        {
            return false;
        }
        
        //1: Report ID
        if(di_getValue(di, SEMI_U4, &nRPTID, 1) == WRONG_COUNT)
        {
            return false;
        }

        ss << "Report ID = " << nRPTID << "\n";

        //2: List of associated variable values
        SECS_COUNT nVals = di_getValue(di, SEMI_L, NULL);
        for (SECS_COUNT j = 0; j < nVals; ++j)
        {
            if(!readIndividualRepData(di, bAnnotated, ss))
            {
                return false;
            }
        }
    }

    sRepData = ss.str();

    return true;
}

void HIFConCB::logCommState(bool bConnect)
{
    if(!(m_sMDLN.empty() && m_sSOFTREV.empty()))
    {
        std::ostringstream ss;
        ss << m_sMDLN << " " << m_sSOFTREV;
        if(bConnect)
        {
            ss << " is connected";
        }
        else
        {
            ss << " is disconnected";
        }
        onInfoStr(this, ss.str().c_str());
    }
}
