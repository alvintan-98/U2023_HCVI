//-----------------------------------------------------------------------------
//
//  Workfile:       SMEstabComm.cpp
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        19/6/2005 (dd/mm/yyyy)
//
//  Author:         Armen Margaryan
//
//  Description:    GEM Communications finite state model.
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           25/1/2006
//  Author:         Armen Margaryan
//  Comment:        thEstabComm will not current control state event report
//                  if spolling is not inactive.
//
//  Date:           19/6/2005
//  Author:         Armen Margaryan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------

#include "SMEstabComm.h"
#include "SMSpool.h"
#include "EquipAPI.h"
#include "CfgEquip.h"
#include "HSMSDevice.h"

#define HSMS_POLLING_TIMEOUT 1000

using namespace cgem;
using namespace amcl::mt;


SMEstabComm::SMEstabComm(EquipAPI* pDrv) throw (CGEMErr) 
    : m_pDrv(pDrv)
    , m_CurLinkState(cgLinkDisabled)
    , m_PrevLinkState(cgLinkDisabled)
    , m_thEstabComm(NULL)
    , m_thPollThread(NULL)
    , m_bCommEstablished(false)
    , m_bPollingFinished(false)
    , m_bCommEnabled(false)
    , m_bExit(false)
{

}

SMEstabComm::~SMEstabComm(void)
{
    cleanup();
}

void SMEstabComm::cleanup()
{   
    m_bExit = true;
    cleanupEstabComm();
    cleanupS1F1();
}

void SMEstabComm::cleanupEstabComm()
{
    MutexLock lockCl(m_mutCleanup);
    if (m_thEstabComm)
    {
        {
            MutexLock lock(m_mutEstabComm);
            m_bCommEstablished = true;
            m_evtEstabComm.signal();
        }
        delete m_thEstabComm;
        m_thEstabComm = NULL;
    }
}

void SMEstabComm::cleanupS1F1()
{
    MutexLock lockCl(m_mutCleanup);
    if (m_thPollThread)
    {
        {
            MutexLock lock(m_mutS1F1);
            m_bPollingFinished = true;
            m_evtS1F1.signal();
        }
        
        delete m_thPollThread;
        m_thPollThread = NULL;
    }
}

eCGStateErr SMEstabComm::enable()
{
    eCGStateErr ret = cgSE_Unknown;

    try
    {
        if (!m_bCommEnabled)
        {
            m_PrevLinkState = m_CurLinkState;
            m_CurLinkState = cgLinkEnabledNotComm;
            
            m_bCommEstablished = false;
            m_bCommEnabled = true;
            m_thEstabComm = new Thread(thEstabComm, this);
            
            m_pDrv->onLinkStateChange(m_PrevLinkState, m_CurLinkState);
            ret = cgSE_OK;
        }
        else
        {
            ret = cgSE_Rejected;
        }
    }
    catch(SyncErr& SErr)
    {
        std::string sErrDesc;
        format(sErrDesc, "Error creating thEstabComm thread: %s",
            SErr.what());
        m_pDrv->onError("SMEC", sErrDesc.c_str());

        ret = cgSE_SysError;                
    }

    return ret;
}

eCGStateErr SMEstabComm::disable()
{
    eCGStateErr ret = cgSE_Unknown;

    if (m_bCommEnabled)
    {
        cleanupEstabComm();
        cleanupS1F1();

        m_PrevLinkState = m_CurLinkState;
        m_CurLinkState = cgLinkDisabled;
        
        m_bCommEnabled = false;

        m_pDrv->onLinkStateChange(m_PrevLinkState, m_CurLinkState);
        ret = cgSE_OK;
    }
    else
    {
        ret = cgSE_Rejected;
    }

    return ret;
}

void SMEstabComm::setInitCommState(eCGCommState CommState)
throw (CGEMErr)
{
    m_pDrv->getCfg()->setVarValue("GemInitCommState", &CommState);
}

eCGCommState SMEstabComm::getInitCommState() const 
throw (CGEMErr)
{
    SECS_U2 ret = 0;
    m_pDrv->getCfg()->getVarValue("GemInitCommState", &ret);

    return (eCGCommState)ret;
}

void SMEstabComm::setEstabCommDelay(SECS_U2 nEstabCommDelay)
throw (CGEMErr)
{
    m_pDrv->getCfg()->setVarValue("GemEstabCommTimeout", &nEstabCommDelay);
}

SECS_U2 SMEstabComm::getEstabCommDelay() const 
throw (CGEMErr)
{
    SECS_U2 ret = 0;
    m_pDrv->getCfg()->getVarValue("GemEstabCommTimeout", &ret);

    return ret;
}

void SMEstabComm::setPollDelay(SECS_U2 nPollDelay)
throw (CGEMErr)
{
    m_pDrv->getCfg()->setVarValue("GemPollDelay", &nPollDelay);
}


SECS_U2 SMEstabComm::getPollDelay() const
throw (CGEMErr)
{
    SECS_U2 ret = 0;
    m_pDrv->getCfg()->getVarValue("GemPollDelay", &ret);

    return ret;
}

void* SMEstabComm::thEstabComm(void* pvParam)
{
    SMEstabComm* pPrm = static_cast<SMEstabComm*>(pvParam);
    assert(pPrm != NULL);

    EquipAPI* pDrv = pPrm->m_pDrv;
    try
    {
        if(pPrm->waitForHSMSSelected())
        {
            pPrm->waitForCommEstablished();
            if (!pPrm->m_bExit && pPrm->m_bCommEnabled)
            {
                pPrm->m_bCommEstablished = true;

                pPrm->m_PrevLinkState = pPrm->m_CurLinkState;
                pPrm->m_CurLinkState = cgLinkEnabledComm;
                
                pPrm->m_pDrv->onLinkStateChange(pPrm->m_PrevLinkState, 
                        pPrm->m_CurLinkState);
                
                if(pPrm->m_pDrv->getSpoolState() == cgSpoolInactive)
                {
                    //notify host the control state
                    if(pPrm->m_pDrv->getControlState() == cgOnlineLocal)
                    {
                        pPrm->m_pDrv->getCfg()->noteEvent("GemControlStateLocal");
                    }
                    else if(pPrm->m_pDrv->getControlState() == cgOnlineRemote)
                    {
                        pPrm->m_pDrv->getCfg()->noteEvent("GemControlStateRemote");
                    }
                }

                pPrm->startPollLink();
            }
        }
    }
    catch (CGEMErr& GErr) 
    {
        pDrv->onError("SMEC", GErr.what());
    }
    catch(SyncErr& SErr)
    {
        pDrv->onError("SMEC", SErr.what());
    }
    catch(SECSError::SECS_error& MErr)
    {
        pDrv->onError("SMEC", MErr.ExDescription());
    }
    catch(...)
    {
        pDrv->onError("SMEC", "Unknown error");
    }

    return NULL;
}
void* SMEstabComm::thPollLink(void* pvParam)
{
    SMEstabComm* pPrm = static_cast<SMEstabComm*>(pvParam);
    assert(pPrm != NULL);
    
    pPrm->pollLink();

    return NULL;
}

void SMEstabComm::pollLink()
{
    try
    {
        MutexLock lock(m_mutS1F1);
        while (!m_bPollingFinished)
        {
            SECS_U2 nTimeout = getPollDelay();
            if(nTimeout == 0)
            {
                //no link polling should be performed
                //but we still need to check if
                //the polling should be terminated
                if(m_evtS1F1.wait(m_mutS1F1, 10))
                {
                    if(m_bPollingFinished)
                    {
                        break;
                    }
                }
            }
            else
            {
                if(m_evtS1F1.wait(m_mutS1F1, nTimeout * 1000))
                {
                    if(m_bPollingFinished)
                    {
                        break;
                    }
                }
                else
                {
                    //it is possible that the poll delay variable
                    //is changed during the wait, so in order to
                    //avoid an extra S1F1, we need to check if
                    //GemPollDelay variable is not 0 before
                    //sending S1F1
                    if (getPollDelay() != 0)
                    {
                        sendS1F1();
                    }
                }
            }
        }
    }
    catch (CGEMErr& GErr)
    {
        m_pDrv->onError("SMEC", GErr.what());
    }
}

bool SMEstabComm::waitForHSMSSelected()
{
    bool bRet = false;

    //HSMS will not send any SECS message while it is not in 
    //SELECTED state. We need to poll its state before actual 
    //S1F13 send, but no more time than T3 timeout to simulate that the 
    //S1F13 is sent once, when we begin to establish communications. 
    //This is needed to turn on the spooling if no host connection is 
    //established and the connection transaction failure 
    //occurs(see the SEMI E30 standard, Communications State Model).

    unsigned long ulT3 =  m_pDrv->getCfg()->getCfgItemHSMS()->getT3();
    unsigned long uiMaxAttemptsCount = ulT3 * 1000 / HSMS_POLLING_TIMEOUT;
    unsigned long ulCount = 0;

    MutexLock lock(m_mutEstabComm);
    while (!m_bExit && !m_bCommEstablished && m_bCommEnabled)
    {
        if(m_evtEstabComm.wait(m_mutEstabComm, HSMS_POLLING_TIMEOUT))
        {
            break;
        }

        if(m_pDrv->getHSMSState() == SELECTED)
        {
            break;
        }
       
        if(ulCount <= uiMaxAttemptsCount)
        {
            ++ulCount; 
        }
        else
        {
            if (m_pDrv->m_pSMSpool->getSpoolState() == cgSpoolInactive)
            {
                m_pDrv->m_pSMSpool->activate();
            }
        }
    }

    if(!m_bExit && m_pDrv->getHSMSState() == SELECTED)
    {
        if (m_pDrv->m_bDiag)
        {
            m_pDrv->onDiag("SMEC", "Signaling the Host connect");
        }
        bRet = true;
    }

    return bRet;
}

void SMEstabComm::waitForCommEstablished()
{
    MutexLock lock(m_mutEstabComm);
    while (!m_bCommEstablished && m_bCommEnabled && !m_bExit)
    {
        SECS_U2 nEstabCommDelay = getEstabCommDelay();
        if (nEstabCommDelay != 0)
        {
            //send S1F13 to establish communications
            if(sendS1F13(nEstabCommDelay))
            {
                //reply received within timeout, everything is ok
                break;
            }
            else
            {
                //reply is not received
                //activate spool
                if (m_pDrv->m_pSMSpool->getSpoolState() == cgSpoolInactive)
                {
                    m_pDrv->m_pSMSpool->activate();
                }

                //wait for timeout expire
                if(m_evtEstabComm.wait(m_mutEstabComm, 
                    nEstabCommDelay * 1000))
                {
                    break;
                }
            }
        }
        else
        {
            //wait for timeout expire
            if(m_evtEstabComm.wait(m_mutEstabComm, HSMS_POLLING_TIMEOUT))
            {
                break;
            }
        }
    }
}

bool SMEstabComm::sendS1F13(SECS_U2 nEstabCommDelay)
{
    ASMsg msgSend(1, 13, 1, 0);
    ASMsg msgRecv;

    if (m_pDrv->onCommAck() == 0)
    {
        //GET the MDLN and SOFTREV variables value
        const char* pszMDLN     = m_pDrv->getMDLN();
        const char* pszSOFTREV  = m_pDrv->getSOFTREV();
        
        CDataItem* pDI = msgSend.getData();

        //Create message
        pDI->SetFirstValue(SEMI_L, NULL, 2);
        pDI->SetNextValue(SEMI_A, pszMDLN, strlen(pszMDLN));
        pDI->SetNextValue(SEMI_A, pszSOFTREV, strlen(pszSOFTREV));

        //send the message
        eSMStat ret = m_pDrv->postSECSMsg(msgSend);
        if (ret == SM_OK)
        {
            if(m_evtEstabComm.wait(m_mutEstabComm, 
                nEstabCommDelay * 1000))
            {
                return true;
            }
        }
    }

    return false;
}

void SMEstabComm::sendS1F1()
{
    ASMsg msgSend (1, 1, 1, 0);
    m_pDrv->postSECSMsg(msgSend);
}

void SMEstabComm::signalEstablishComm(SECS_BYTE COMMACK)
{
    if (COMMACK == 0)
    {
        cleanupEstabComm();
    }
    else
    {
        if(m_pDrv->m_bDiag)
        {                
            std::string sDesc;
            format(sDesc, "COMMACK=%u communications are not established", 
                COMMACK);
            m_pDrv->onDiag("SMEC", sDesc.c_str());
        }
    }
}

void SMEstabComm::signalHostDisconnect()
{
    if(m_bCommEnabled)
    {
        m_bCommEnabled = false;
        m_bCommEstablished = false;

        if (m_pDrv->m_bDiag)
        {
            m_pDrv->onDiag("SMEC", "Signaling the Host disconnect");
        }

        //clean up threads
        cleanupEstabComm();
        if (m_pDrv->m_bDiag)
        {
            m_pDrv->onDiag("SMEC", "Estab threads are cleaned");
        }


        cleanupS1F1();

        eCGStateErr ret = enable();
        if (m_pDrv->m_bDiag)
        {
            m_pDrv->onDiag("SMEC", "Comm. is enabled");
        }

        if (ret != cgSE_OK)
        {
            m_pDrv->onError("SMEC", 
                CGStatesDesc::getStateErrDesc(ret));
        }
    }
}

void SMEstabComm::startPollLink()
{
    try
    {
        m_bPollingFinished = false;
        m_thPollThread = new Thread(thPollLink, this);
    }
    catch(SyncErr& SErr)
    {
        std::string sErrDesc;
        format(sErrDesc, "Error creating thPollLink thread: %s",
            SErr.what());
        m_pDrv->onError("SMEC", sErrDesc.c_str());
    }
}
