//-----------------------------------------------------------------------------
//
//  Workfile:       EstabCommSM.cpp
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia 2004
//
//  Version:        1.0
//
//  Date:           7/5/2004
//
//  Author:         Armen Margaryan
//
//  Description:    GEM Communications finite state model
//
//-----------------------------------------------------------------------------
//
//  Modification history:
//
//  Date:           7/5/2004
//  Author:         Armen Margaryan
//  Comment:        Initial submission
//
//-----------------------------------------------------------------------------

#include "EquipDrvMgr.h"
#include "EstabCommSM.h"
#include "RC2Equip.h"
#include "ASMsg.h"
#include <assert.h>

EstabCommSM::EstabCommSM()
{
    m_bIsCommEnabled = false;

    m_PrevLinkState = cgLinkDisabled;
    m_CurLinkState = cgLinkDisabled;

    m_thEstabComm = NULL;
    m_thPollThread = NULL;

    m_bExit = false;
    m_bTimerExpired = false;
    m_bConnected = false;
}

EstabCommSM::~EstabCommSM()
{
    terminate();
}

void EstabCommSM::terminate()
{
    if (!m_bExit)
    {
        m_bExit = true;
        cleanUpEstabCommThread();
        cleanUpPollThread();
    }
}

eCGStateErr EstabCommSM::enable()
{
    eCGStateErr ret = cgSE_Unknown;

    if (!m_bIsCommEnabled)
    {
        //we will enable communication only if
        //it is not enabled
                
        //states are changed
        m_PrevLinkState = m_CurLinkState;
        m_CurLinkState = cgLinkEnabledNotComm;
        
        RC2Equip* pRCEquip =  m_pDrvMgr->getRC2();
        if (pRCEquip)
        {
            //notify user application
            pRCEquip->noteLinkStateChange(m_PrevLinkState, m_CurLinkState);
        }

        try
        {
            m_bIsCommEnabled = true;

            m_thEstabComm = new Thread(estabCommThread, this, 
                &m_evtEstabComm);
            
            ret = cgSE_OK;
        }
        catch(SyncError::ThreadCreationError)
        {
            ret = cgSE_SysError;                
        }
    }
    else
    {
        ret = cgSE_Rejected;
    }
    return ret;
}

eCGStateErr EstabCommSM::disable()
{
    eCGStateErr ret = cgSE_Unknown;

    if (m_bIsCommEnabled)
    {
        m_bIsCommEnabled = false;

        //wait until S1F13 sender thread is finished
        cleanUpEstabCommThread();

        //wait until S1F1 sender thread is finished
        cleanUpPollThread();

        m_PrevLinkState = m_CurLinkState;
        m_CurLinkState = cgLinkDisabled;

        RC2Equip* pRCEquip = m_pDrvMgr->getRC2();
        if (pRCEquip)
        {
            pRCEquip->noteLinkStateChange(m_PrevLinkState, m_CurLinkState);
        }
        
        ret = cgSE_OK;
    }
    else
    {
        ret = cgSE_Rejected;
    }

    return ret;
}

eCGLinkState EstabCommSM::getCurrentState()
{ 
    return m_CurLinkState;
}

void EstabCommSM::setInitCommState(eCGCommState CommState)
throw (CGEMErr)
{
    m_pDrvMgr->setVarValue("GemInitCommState", &CommState);
}

eCGCommState EstabCommSM::getInitCommState() const 
throw (CGEMErr)
{
    SECS_U2 ret = 0;
    m_pDrvMgr->getVarValue("GemInitCommState", &ret);

    return (eCGCommState)ret;
}

void EstabCommSM::setEstabCommDelay(SECS_U2 uiEstabCommDelay)
throw (CGEMErr)
{
    m_pDrvMgr->setVarValue("GemEstabCommTimeout", 
        &uiEstabCommDelay);
}

SECS_U2 EstabCommSM::getEstabCommDelay() const 
throw (CGEMErr)
{
    SECS_U2 ret = 0;
    m_pDrvMgr->getVarValue("GemEstabCommTimeout", &ret);
    
    return ret;
}

void EstabCommSM::setPollDelay(SECS_U2 uiPollDelay)
throw (CGEMErr)
{
    m_pDrvMgr->setVarValue("GemPollDelay", &uiPollDelay);
}


SECS_U2 EstabCommSM::getPollDelay() const
throw (CGEMErr)
{
    SECS_U2 ret = 0;
    m_pDrvMgr->getVarValue("GemPollDelay", &ret);
      
    return ret;
}

void EstabCommSM::signalHostDisconnect()
{
    if(m_bIsCommEnabled)
    {
        m_bIsCommEnabled = false;
        m_bConnected = false;
        m_pDrvMgr->getLog()->add(DiagL05, "ECSM", 
            "Signalling host disconnect");

        //clean up threads
        cleanUpEstabCommThread();

        cleanUpPollThread();

        eCGStateErr ret = enable();
        
        if (ret != cgSE_OK)
        {
            m_pDrvMgr->getLog()->add(DiagL05, "ECSM",
                CGStatesDesc::getStateErrDesc(ret));
        }
    }
}

void EstabCommSM::signalEstablishComm(SECS_BYTE COMMACK)
{
    if (COMMACK == 0)
    {
        if(m_bIsCommEnabled && !m_bConnected)
        {
            cleanUpEstabCommThread();
        }
    }
    else
    {
        m_pDrvMgr->getLog()->add(DiagL05, "ECSM", 
            "COMMACK=%u communications are not established" , COMMACK);
    }
}

int EstabCommSM::estabCommThread(void* pvParam, Event* pEvent)
{
    EstabCommSM* pPrm = (EstabCommSM*)pvParam;
    EquipDrvMgr* pMgr = pPrm->m_pDrvMgr;
    assert(pPrm != NULL);

    //Get the T3 timeout value.
    DrvCfgItem* pDrvCfg = pMgr->getConfig().getDrvCfg();
    uint32 uiT3 =  pDrvCfg->getT3Value();

    uint32 uiMaxCount = uiT3 * 1000 / HSMS_POLLING_TIMEOUT;

    //HSMS driver will not send any SECS message
    //while it is not in SELECTED state. We need to
    //poll its state before actual S1F13 send, but no more time then 
    //T3 timeout to simulate that the S1F13 is sent once, when we
    //begin to establish communications. This is needed to turn on
    //the spooling if no host connection is established and a connection
    //transaction failure occurs(see the SEMI E30 standard, Communications 
    //State Model).

    try
    {
        uint32 uiCount = 0;

        SECS_U2 uiTimeout = 0;
        while (!pPrm->m_bConnected && 
               !pPrm->m_bExit && 
               pPrm->m_bIsCommEnabled)
        {
            bool bCommEstab = false;
            
            uiTimeout = pPrm->getEstabCommDelay();

            pPrm->m_semEstab.lock();
            
            if (uiTimeout == 0)
            {
                if (pEvent->wait(HSMS_POLLING_TIMEOUT))
                {
                    bCommEstab = true;
                }
                else
                {
                    ++uiCount; 
                }

                if(uiCount > uiMaxCount)
                {
                    //the spool should be activated because
                    //of connection transaction fail or incorrect COMMACK, 
                    //but we need to continue establish communications
                    if (pMgr->getSpoolSM().getSpoolState() == cgSpoolInactive)
                    {
                        pMgr->getSpoolSM().activate();
                    }
                }
            }
            else
            {
                //we need to send the S1F13 only if estab comm delay is not 0
                //uint32 uiCount = 0;
                while (pMgr->getHSMSState() != SELECTED && 
                       uiCount <= uiMaxCount && 
                       !pPrm->m_bExit && 
                       pPrm->m_bIsCommEnabled)
                {
                    //before S1F13 send we need to poll the HSMS 
                    //driver to be in SELECTED state

                    //The polling process should continue until the following
                    //criterias are true:
                    // 1. HSMS is not SELECTED, HSMS connection between 
                    //    host and equipment is not established
                    //
                    // 2. T3 timeout does not exceeds
                    // 3. The application is not exiting
                    // 4. The communications are still enabled(note that during
                    //    the poll operator can disable the communications)

                    pEvent->wait(HSMS_POLLING_TIMEOUT);
                    ++uiCount; 
                }

                //we are going to determine how we exited from the
                //loop above.
                if (pPrm->m_bExit || !pPrm->m_bIsCommEnabled)
                {
                    //exit the main loop immediately, because 
                    //the application is terminating or the communications
                    //are disabled

                    pPrm->m_semEstab.unlock();
                    break;
                }
            
                

                if (pMgr->getHSMSState() == SELECTED)
                {       
                    //if HSMS becomes connected during the T3 
                    //timeout we send the S1F13
                    bCommEstab = pPrm->EstablishCommunications(pEvent, uiTimeout);
                    
                    if (!bCommEstab)
                    {

                        //the spool should be activated because
                        //of connection transaction fail or incorrect COMMACK, 
                        //but we need to continue establish communications
                        if (pMgr->getSpoolSM().getSpoolState() == cgSpoolInactive)
                        {
                            pMgr->getSpoolSM().activate();
                        }
                    }
                }
                else
                {
                    //spool should be activated because
                    //of connection transaction fail, but we need to continue
                    //establish communications

                    if (pMgr->getSpoolSM().getSpoolState() == cgSpoolInactive)
                    {
                        pMgr->getSpoolSM().activate();
                    }
                }
            }
            if (bCommEstab)
            {
                //receiving S1F13W from host and sending S1F14
                //or sending S1F13W and receiving S1F14
    
                if (!pPrm->m_bExit && pPrm->m_bIsCommEnabled)
                {
                    pPrm->m_bConnected = true;
                    pPrm->m_bTimerExpired = true;

                    pPrm->m_PrevLinkState = pPrm->m_CurLinkState;
                    pPrm->m_CurLinkState = cgLinkEnabledComm;

                    RC2Equip* pRCEquip =  pPrm->m_pDrvMgr->getRC2();
                    if (pRCEquip)
                    {
                        //notifies application
                        pRCEquip->noteLinkStateChange(pPrm->m_PrevLinkState, 
                            pPrm->m_CurLinkState);
                    }

                    //we start here the thread which perfroms periodically
                    //S1F1 (Are you there) until communications are 
                    //Enabled/Communicating

                    try
                    {
                        pPrm->m_thPollThread = new Thread(S1F1Thread, pPrm, 
                            &pPrm->m_evtS1F1);
                    
                    }
                    catch(SyncError::ThreadCreationError)
                    {
                        pPrm->m_pDrvMgr->getLog()->add(PrgError, 
                            "ECSM", "Polling thread creation error");                
                    }
                }
            }
            else
            {
                pEvent->wait((uiTimeout) * 1000);
            }
            pPrm->m_semEstab.unlock();
        }
    }
    catch (CGEMErr& E) 
    {
        pPrm->m_pDrvMgr->getLog()->add(PrgError, "ECSM", E.what());
    }

    return 0;
}

int EstabCommSM::S1F1Thread(void* pvParam, Event* pEvent)
{
    EstabCommSM* pPrm = (EstabCommSM*)pvParam;
    assert(pPrm != NULL);
    
    try
    {
        bool bQuit = false;
        while (!bQuit)
        {
            uint32 uiTimeout = pPrm->getPollDelay();

            if (uiTimeout == 0)
            {
                //turn of polling
                if (pEvent->wait(100))
                {
                    bQuit = true;
                }
            }
            else
            {
                //wait and poll :)
                if (pEvent->wait((uiTimeout * 1000)))
                {
                    //if S1F1 thread should be terminated
                    //we set the flag and exit the loop

                    //the S1F1 thread will be terminated if
                    //application exits or communications are 
                    //disabled or host is disconnected
                    bQuit = true;
                }
                else
                {
                    //it is possible that the poll delay variable
                    //is chagned during the wait, so in order to
                    //avoid an extra S1F1, we need to check if
                    //GemPollDelay variable is not 0 before
                    //sending S1F1
                
                    uiTimeout= pPrm->getPollDelay();
                    if (uiTimeout != 0)
                    {
                        /*
                        if(pPrm->m_pDrvMgr->isSendQueueEmpty())
                        {
                            pPrm->sendS1F1();
                        }
                        */
                        pPrm->sendS1F1();
                    }
                }
            }
        }
    }
    catch (CGEMErr& E) 
    {
        pPrm->m_pDrvMgr->getLog()->add(PrgError, "ECSM", E.what());
    }

    return 0;
}

void EstabCommSM::cleanUpEstabCommThread()
{
    if (m_thEstabComm)
    {
        m_evtEstabComm.signal();
        m_thEstabComm->lock();

        delete m_thEstabComm;
        m_thEstabComm = NULL;

        m_bConnected = false;
        m_bTimerExpired = false;
    }
}

void EstabCommSM::cleanUpPollThread()
{
    if (m_thPollThread)
    {
        m_evtS1F1.signal();
        m_thPollThread->lock();

        delete m_thPollThread;
        m_thPollThread = NULL;
    }
}

bool EstabCommSM::EstablishCommunications(Event* pEvent, SECS_U2 uiTimeout)
{
    assert(pEvent);

    bool bRet = false;

    EquipDrvMgr& mgr = *m_pDrvMgr;

    ASMsg msgSend;
    ASMsg msgRecv;

    msgSend.hdr.S = 1;
    msgSend.hdr.F = 13;
    msgSend.hdr.W = 1;

    try
    {
        RC2Equip* pRC2Equip = mgr.getRC2();
        if (pRC2Equip)
        {
            if (pRC2Equip->getCommAck() == 0)
            {
                //GET the MDLN and SOFTREV variables value
                const char* pszMDLN = mgr.getMDLN();
                const char* pszSOFTREV = mgr.getSOFTREV();

                //Create message
                msgSend.data.SetFirstValue(SEMI_L, NULL, 2);
                msgSend.data.SetNextValue(SEMI_A, pszMDLN, 
                    strlen(pszMDLN));
                msgSend.data.SetNextValue(SEMI_A, pszSOFTREV, 
                    strlen(pszSOFTREV));

                //send the message
				int iRet = mgr.postSECSMsg(msgSend);
                if (iRet == MSG_SEND_OK)
                {
                    if(pEvent->wait(uiTimeout * 1000))
                    {
                        bRet = true;
                    }
                }
            }
        }
    }
    catch(CGEMErr& gErr)
    {
        m_pDrvMgr->getLog()->add(PrgError, NULL, gErr.what());
    }
    catch(SECSError::SECS_error& sErr)
    {
        m_pDrvMgr->getLog()->add(PrgError, NULL, sErr.ExDescription());
    }

    return bRet;
}


void EstabCommSM::sendS1F1()
{
    EquipDrvMgr& mgr = *m_pDrvMgr;

    ASMsg msgSend;
    ASMsg msgRecv;

    msgSend.hdr.S = 1;
    msgSend.hdr.F = 1;
    msgSend.hdr.W = 1;

    try
    {
        mgr.sendSECSMsg(msgSend, msgRecv);
    }
    catch(CGEMErr& gErr)
    {
        m_pDrvMgr->getLog()->add(PrgError, NULL, gErr.what());
    }
    catch(SECSError::SECS_error& sErr)
    {
        m_pDrvMgr->getLog()->add(PrgError, NULL, sErr.ExDescription());
    }
}
