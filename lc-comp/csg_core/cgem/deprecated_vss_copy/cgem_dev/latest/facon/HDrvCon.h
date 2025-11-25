#ifndef HDrvCon_h_included
#define HDrvCon_h_included

//-----------------------------------------------------------------------------
//
//  Workfile:       HDrvCon.h
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        14/12/2004 (dd/mm/yyyy)
//
//  Author:         Armen Margaryan
//
//  Description:    HDrvMsg derived class, which defines facon application 
//                  specific HDrv notifications processing.
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           14/12/2004
//  Author:         Armen Margaryan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "HDrvMsg.h"
#include "Threads.h"

class Logger;

namespace fah
{

class HDrvCon : public HDrvMsg  
{

public:

    /**
    * Constructor.
    *
    * @param    pHostCfg pointer to HostCfgItem, which contains
    *           HSMS HOST driver configuration parameters.
    *
    * @param    rep reference to RepStat structure, which 
    *           represents the various notification flags.
    *
    * @param    pLog pointer to Logger object.
    *
    * @throws   FAHErr exception. 
    *           The detailed error description can be retrieved by
    *           using FAHErr::what() member function.
    */
    HDrvCon(HostCfgItem* pCfg, const RepStat& rep, Logger* pLog) 
        throw (FAHErr);
    
    /**
    * Destructor.
    */
    virtual ~HDrvCon();

    

protected:
    
    virtual void onDiag(const std::string& sDiagMsg);

    virtual void onError(const std::string& sErrorMsg);

    virtual void onSMLReport(const ASMsg::HDR& hdr, 
        bool bIsReceived, const std::string& sSMLsg);

    virtual void onSECSReport(const ASMsg::HDR& hdr, 
        bool bIsReceived, const std::string& sSECSMsg);

    virtual void onCommState(bool bIsConnected)
        throw (FAHErr);

    virtual unsigned char onCommAck() 
        throw (FAHErr);
    
    virtual SECS_B onEventReport(bool bIsAnnotated, 
        SECS_U4 EventID, SECS_U4 DataID, CDataItem& rpt) 
        throw (FAHErr, SECSError::SECS_error);

    virtual SECS_B onAlarmReport(bool bIsSet, SECS_ALCD alcd, 
        SECS_ALID alid, const std::string& altx) 
        throw (FAHErr);

    virtual void onS9Error(S9ErrType err) 
        throw (FAHErr);

    virtual SECS_B onPPSend(const std::string& sPPID, 
        const SECS_B* pPPBody, unsigned int uiPPBodySize) 
        throw (FAHErr);

    virtual void onPPRequest(const std::string& sPPID, 
        SECS_B* pPPBody, unsigned int uiPPBodySize) 
        throw (FAHErr);

    virtual unsigned int getPPBodySize(const std::string& sPPID) 
        throw (FAHErr);

    virtual SECS_B onTerminalText(SECS_B TerminalID, 
        const std::string& sTerminalMsg) 
        throw (FAHErr);

    virtual SECS_B onDSSend(const char* pszDSName)  throw (FAHErr);

    virtual SECS_B onDSOpen(SECS_U4 uiHandle, const char* pszDSName,
        SECS_U4 uiCkPnt) throw (FAHErr);

    virtual SECS_B onDSRead(SECS_U4 uiHandle, SECS_U4 uiReadLn,
        SECS_U4& uiCkPnt, SECS_B* pBuf, SECS_U4& uiBufLen) throw (FAHErr);

    virtual SECS_B onDSClose(SECS_U4 uiHandle) throw (FAHErr);

    virtual onDSReset() throw (FAHErr);



private:
    
    Logger* m_pLog;
    HostCfgItem* m_pCfg;
    Mutex m_mutDSLock;
    MapDataSet m_mapDS;
    
};

};

#endif // #ifndef HDrvCon_h_included
