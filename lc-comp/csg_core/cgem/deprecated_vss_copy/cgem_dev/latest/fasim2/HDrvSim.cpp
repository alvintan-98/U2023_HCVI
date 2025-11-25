//-----------------------------------------------------------------------------
//
//  Workfile:       HDrvSim.cpp
//
//-----------------------------------------------------------------------------
//
//  $Revision:      2 $
//  $Date:          12.04.05 16:20 $
//  $Author:        Victor Dallakyan $
//  $Reason:        The method  onSMLReport is changed to differ.sending and 
//                  receiving messages$
//  ---------------------------------------------------------------------------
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
#include "stdafx.h"

#include <cassert>
#include "HDrvSim.h"
#include "Logger.h"
#include "HostCfgItem.h"

using namespace fah;

HDrvSim::HDrvSim(HostCfgItem* pCfg, const RepStat& rep, 
                 Logger* pLog) throw (FAHErr) :
HDrvMsg(pCfg, rep) 
{
    assert(pLog != NULL);
    assert(pCfg != NULL);

    m_pLog = pLog;
    m_pCfg = pCfg;
}

HDrvSim::~HDrvSim()
{

}

void HDrvSim::onDiag(const std::string& sDiagMsg)
{
    m_pLog->add(DiagL03, m_pszDesc, sDiagMsg.c_str());
}

void HDrvSim::onError(const std::string& sErrorMsg)
{
    m_pLog->add(PrgError, m_pszDesc, sErrorMsg.c_str());
}

void HDrvSim::onSMLReport(const ASMsg::HDR& hdr, 
                          bool bIsReceived,
                          const std::string& sSMLMsg)
{
    LogType elogType; 

    if (hdr.F%2 == 1)           //Primary
    {
        if (bIsReceived)        // Received IN_P
            elogType = DiagL06;
        else
            elogType = DiagL07; // Sent     OUT_P
    }
    else                        // Secondary
    {
        if (bIsReceived)        // Received IN_S
            elogType = DiagL08;
        else
            elogType = DiagL09; // Sent     OUT_S
    }

    m_pLog->add(elogType, m_pszDesc, "\n%s", sSMLMsg.c_str());
}

void HDrvSim::onSECSReport(const ASMsg::HDR& hdr,
                           bool bIsReceived,
                           const std::string& sSECSMsg)
{
    m_pLog->add(DiagL01, m_pszDesc, sSECSMsg.c_str());
}

void HDrvSim::onCommState(bool bIsConnected)
throw (FAHErr)
{
    std::string sCommState;

    if(bIsConnected)
    {
        sCommState = "Connected";
    }
    else
    {   
        sCommState = "Disconnected";
    }       
    m_pLog->add(DiagL04, m_pszDesc, 
        "%s: %s %s", sCommState.c_str(), m_szMDLN, m_szSOFTREV);
}


unsigned char HDrvSim::onCommAck() 
throw (FAHErr)
{
    //in this example comm accepted always.
    unsigned char uCommAck = 0;

    m_pLog->add(DiagL04, m_pszDesc, 
        "%s: %s %s", uCommAck ? "Comm refused" : "Comm accepted",
        m_szMDLN, m_szSOFTREV);

    return uCommAck;
}

SECS_B HDrvSim::onEventReport(bool bIsAnnotated, SECS_U4 EventID, 
                              SECS_U4 DataID, CDataItem& rpt) 
throw (FAHErr, SECSError::SECS_error)
{
    m_pLog->add(DiagL04, m_pszDesc, 
        "Event report CEID: %u", EventID);

    return 0;
}

SECS_B HDrvSim::onAlarmReport(bool bIsSet, SECS_ALCD alcd,
                              SECS_ALID alid, 
                              const std::string& altx) 
throw (FAHErr)
{
    m_pLog->add(DiagL04, m_pszDesc, 
        "Event report ALID: %u %s", alid, 
        bIsSet ? "set" : "clear");

    return 0;
}

void HDrvSim::onS9Error(S9ErrType err) 
throw (FAHErr)
{
    std::string sErrDesc;
    if (err == eUDN)
    {
        sErrDesc = "Unrecognized device type";
    }
    else if (err == eUSN)
    {
        sErrDesc = "Unrecognized stream type";
    }
    else if (err == eUFN)
    {
        sErrDesc = "Unrecognized function type";
    }
    else if (err == eIDN)
    {
        sErrDesc = "Illegal data";
    }
    else if (err == eTTN)
    {
        sErrDesc = "Transaction timer timeout";
    }
    else if (err == eDLN)
    {
        sErrDesc = "Data too long";
    }
    else if (err == eCTN)
    {
        sErrDesc = "Conversation timeout";
    }
    else
    {
        sErrDesc = "Unknown S9 error";
    }

    m_pLog->add(DiagL04, m_pszDesc, 
        "Stream 9: %s", sErrDesc.c_str());
}

SECS_B HDrvSim::onTerminalText(SECS_B TerminalID,
                               const std::string& sTerminalMsg) 
throw (FAHErr)
{
    m_pLog->add(DiagL04, m_pszDesc, 
        "Terminal text: %u\n%s", TerminalID, sTerminalMsg.c_str());   

    return 0;
}

SECS_B HDrvSim::onPPSend(const std::string& sPPID, 
                         const SECS_B* pPPBody, 
                         unsigned int uiPPBodySize) 
throw (FAHErr)
{
    SECS_B ret;

    std::string sPPFullName;
    format(sPPFullName, "%s", sPPID.c_str());

    m_pLog->add(DiagL04, m_pszDesc, 
                "Process Program %s received", sPPID.c_str());

    FILE* pFile = NULL; 
    if((pFile = fopen(sPPFullName.c_str(), "wb")) != NULL )
    {
        int iCount = fwrite(pPPBody, sizeof(SECS_B), uiPPBodySize, pFile);
        if (!iCount)
        {
            m_pLog->add(PrgError, m_pszDesc,
                "Error writing %s file.", sPPID.c_str());
            ret = 1;
        }
        else
        {
            m_pLog->add(DiagL04, m_pszDesc, 
                "Process Program %s stored.", sPPID.c_str());
            ret = 0;
        }
        fclose(pFile);
    }
    else
    {
        m_pLog->add(PrgError, m_pszDesc, 
            "Error opening %s file.", sPPID.c_str());

        ret = 1;
    }

    return ret;
}

void HDrvSim::onPPRequest(const std::string& sPPID, 
                          SECS_B* pPPBody, 
                          unsigned int uiPPBodySize)
throw (FAHErr)
{
    std::string sPPFullName;

    format(sPPFullName, "%s", sPPID.c_str());
    m_pLog->add(DiagL04, m_pszDesc, 
                "Process Program %s requested", sPPID.c_str());

    FILE* pFile = NULL; 
    if((pFile = fopen(sPPFullName.c_str(), "rb")) != NULL )
    {
        int iCount = fread(pPPBody, sizeof(SECS_B), uiPPBodySize, pFile);
        if (!iCount)
        {
            std::string sErrDesc;
            format(sErrDesc, "Error reading %s file",
                sPPFullName.c_str());
            
            throw FAHErr(sErrDesc);
        }
        fclose(pFile);
    }
    else
    {
        std::string sErrDesc;
        format(sErrDesc, "Error opening %s file",
            sPPFullName.c_str());
        
        throw FAHErr(sErrDesc);
    }
}

unsigned int HDrvSim::getPPBodySize(const std::string& sPPID) 
throw (FAHErr)
{
    unsigned int uiRet = 0;

    std::string sPPFullName;
    format(sPPFullName, "%s", sPPID.c_str());

    FILE* pFile = NULL; 
    if((pFile = fopen(sPPFullName.c_str(), "rb")) != NULL )
    {
        int iRes = fseek(pFile, 0, SEEK_END);
        if(iRes)
        {
            std::string sErrDesc;
            format(sErrDesc, "Error seeking to the end of %s",
                sPPFullName.c_str());
            throw FAHErr(sErrDesc);
        }
        else
        {
            uiRet = (unsigned int)ftell(pFile);
        }
    }
    else
    {
        std::string sErrDesc;
        format(sErrDesc, "Error opening %s file",
            sPPFullName.c_str());
        throw FAHErr(sErrDesc);
    }

    return uiRet;
}

SECS_B HDrvSim::onDSSend(const char* pszDSName)  
throw (FAHErr)
{
    SECS_B ACKC13 = 0;
    return ACKC13;
}

SECS_B HDrvSim::onDSOpen(SECS_U4 uiHandle, const char* pszDSName, 
                         SECS_U4 uiCkPnt)
throw (FAHErr)
{
    SECS_B ACKC13 = 0;

    if (File::isExist(pszDSName))
    {
        DataSet* pDS = new DataSet;
        strcpy(pDS->m_szDSName, pszDSName);
        pDS->m_uiCkPnt = uiCkPnt;

        PairDataSet pairDS(uiHandle, pDS);
        std::pair<MapDataSet::iterator, bool> p1 = m_mapDS.insert(pairDS);

        if (p1.second)
        {
            pDS->pFile = new File(pszDSName, "rb");
        }
        else
        {
            std::string sErrDesc;
            m_pLog->add(PrgError, m_pszDesc, 
                "Unable to store handle %u in dataset map", uiHandle);

            delete pDS;
            ACKC13 = 9; //ERROR:Handle in Use.
        }
    }
    else
    {
        ACKC13 = 2; //ERROR:Unknown Data Set Name.
    }
    
    return ACKC13;
}


SECS_B HDrvSim::onDSRead(SECS_U4 uiHandle, SECS_U4 uiReadLn, SECS_U4& uiCkPnt, 
                         SECS_B* pBuf, SECS_U4& uiBufLen)
throw (FAHErr)
{
    SECS_B ACKC13 = 0;

    
    MapDataSet::iterator iter = m_mapDS.find(uiHandle);
    if (iter != m_mapDS.end())
    {
        DataSet* pDS = (*iter).second;
        if (pDS)
        {
            try
            {
                if(!pDS->pFile->isEOF())
                {
                    uiCkPnt = pDS->pFile->read(pBuf, sizeof(SECS_B), uiReadLn);
                    uiBufLen = uiCkPnt;
                    pDS->m_uiCkPnt = pDS->pFile->getCurPos();
                    uiCkPnt = pDS->m_uiCkPnt;
                }
                else
                {
                    ACKC13 = 8; //ERROR: End of Data
                }
            }   
            catch (FAHErr& Err) 
            {
                std::string sErrDesc;
                m_pLog->add(PrgError, m_pszDesc, 
                    "Unable to read handle %u data: %s", uiHandle,
                    Err.what());
                ACKC13 = 7; //ERROR: Cannot Continue

            }
        }
    }
    else
    {
        ACKC13 = 6; //ERROR: No open Data Set
    }

    return ACKC13;
}

SECS_B HDrvSim::onDSClose(SECS_U4 uiHandle)
throw (FAHErr)
{
    SECS_B ACKC13 = 0;

    m_mutDSLock.lock();
    MapDataSet::iterator iter = m_mapDS.find(uiHandle);
    if (iter != m_mapDS.end())
    {
        DataSet* pDS = (*iter).second;
        if (pDS)
        {
            delete pDS->pFile;
            delete pDS;

            m_mapDS.erase(uiHandle);
        }
    }
    else
    {
        ACKC13 = 6; //ERROR: No open Data Set
    }

	m_mutDSLock.unlock();

    return ACKC13;
}

HDrvSim::onDSReset() throw (FAHErr)
{
    m_mutDSLock.lock();

    MapDataSet::iterator iter;
    for(iter = m_mapDS.begin(); iter != m_mapDS.end(); ++iter)
    {
        DataSet* pDS = (*iter).second;
        if (pDS)
        {
            delete pDS->pFile;
            delete pDS;
        }
    }
    m_mapDS.clear();
	m_mutDSLock.unlock();
}