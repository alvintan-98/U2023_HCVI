#ifndef utils_h_included
#define utils_h_included

//-----------------------------------------------------------------------------
//
//  Workfile:       utils.h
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

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "csc_cgem_hif.h"
#include "amcl_threads.h"
#include <string>
#include <list>

class HIFConCB
{
public:
    HIFConCB(hifInst inst);
    
    static void onInfoStr(void* pvUsrCtx, const char* pszInfoStr);

    static void onErrorStr(void* pvUsrCtx, const char* pszErrorStr);

    static void onConnect(void* pvUsrCtx);

    static void onDisconnect(void* pvUsrCtx);

    static void onCollEvent(void* pvUsrCtx, SECS_U4 nCEID, bool bAnnotated, 
        const void* pRepData);

    static void onAlarm(void* pvUsrCtx, SECS_U4 ALID, SECS_B ALCD, 
        const char* pszALTX);

    static void onTrace(void* pvUsrCtx, SECS_U4 TRID, SECS_U4 SMPLN, 
        const char* pszSTIME, const void* pSVVals);

    static SECS_B onSendPP(void* pvUsrCtx, const char* pszPPID, 
        const char* pPPBody, SECS_COUNT nSize);

    static SECS_COUNT getPPBodySize(void* pvUsrCtx, const char* pszPPID);

    static bool onRequestPP(void* pvUsrCtx, const char* pszPPID, 
        char* pPPBody, SECS_COUNT nBodySize);

    static void onTerminalText(void* pvUsrCtx, SECS_B TID, 
        const char* pszText);

    bool sendS1F1(std::string& sMDLN, std::string& sSOFTREV);

    SECS_B estabGEMComm();

    SECS_B purgeSpool();
    
    SECS_B sendPP();

    bool   requestPP(std::string& sPP);

    SECS_B deleteAllReports(SECS_U4 nDATAID);

    SECS_B defineReport(SECS_U4 nDATAID, SECS_U4 nRPTID, 
        const std::list<SECS_U4>& lstVID);

    SECS_B linkEventReport(SECS_U4 nDATAID, SECS_U4 nCEID, 
        const std::list<SECS_U4>& lstRPTID);

    SECS_B enableEventReports(bool bEnable, const std::list<SECS_U4>& lstCEID);

    SECS_B goOffline();

    SECS_B goOnline();

    SECS_B setEquipTime(const std::string& sTime);
    
    void   getEquipTime(std::string& sTime);

    SECS_B setVarValueEC_STR(SECS_U4 nECID, const std::string& sVal);

    SECS_B getVarValue_STR(SECS_U4 nECID, std::string& sVal);

    SECS_B sendGO_REMOTE();

    SECS_B sendGO_LOCAL();

    SECS_B sendSTART_EXEC();

    SECS_B sendSTOP_EXEC();

    SECS_B sendPP_SELECT(const std::string& sPPID);

    SECS_B sendSTOP();

    SECS_B sendSTART();

    SECS_B sendABORT();

    SECS_B sendPAUSE();

    SECS_B sendRESUME();
    
    SECS_B sendCLI_SEND(const std::string& sCLICmd);

private:
    void logCommState(bool bConnect);

    static bool readAs_SEMI_A(const SECS_DI di, std::string& sVal);

    static bool getRepData(const SECS_DI di, bool bAnnotated, 
        std::string& sRepData);

    static bool readIndividualRepData(const SECS_DI di, bool bAnnotated, 
        std::ostringstream& ss);

    static bool displayDIValue(const SECS_DI di, std::ostringstream& ss);

    hifInst m_inst;

    std::string m_sMDLN;
    std::string m_sSOFTREV;

    amcl::mt::Mutex m_mutCEID;
    amcl::mt::Event m_evtCEID;
    SECS_U4 m_RecvCEID;
    bool m_bRecvCEID;
    bool m_bProcCEID;
};

#endif // #ifndef utils_h_included

