//-----------------------------------------------------------------------------
//
//  Workfile:       HostAPI.cpp
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        14/12/2004 (dd/mm/yyyy)
//
//  Author:         Armen Margaryan
//
//  Description:    HSMS Host API.
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           09/02/2006
//  Author:         Armen Margaryan
//  Comment:        waitSecondaryMsg() corrected to report F0 receive status
//                  as aborted (SM_ABORTED) send.
//
//  Date:           14/12/2004
//  Author:         Armen Margaryan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------

#include <cassert>
#include "HSMSDevice.h"
#include "SMLMsg.h"

#include "HostAPI.h"
#include "MsgParam.h"
#include "Threads.h"
#include "strMisc.h"

using namespace fah;

HDrv::HDrv(const HostCfgItem* pHostCfg, const RepStat& rep) 
throw (FAHErr)
    : m_bLinkDisabled(false)
    , m_pHSMS(NULL)
{
    m_pThreadMgr = NULL;

    m_bIsConnected = false;
    m_uCommAck = 0;
    m_bQuit = false;
    
    assert(pHostCfg != NULL);

    m_szMDLN[0] = '\0';
    m_szSOFTREV[0] = '\0';
   
    m_bWaitCalled = false;


    /**
    * Store pointer to HostCfgItem and reporting flags
    */
    m_pHostCfg = pHostCfg;
    m_rep = rep;

    /**
    * Initialize HSMS host device parameters.
    */
    CHSMSDevice::INIT_DATA_PARAMS idp;

    idp.device_type             = CHSMSDevice::DEVICE_HOST;
    idp.ID                      = pHostCfg->getId();
    idp.Port                    = pHostCfg->getNetPort();
    idp.init_data_buf_size      = pHostCfg->getSECSMsgBufferSize();
    idp.init_data_vector_size   = pHostCfg->getSECSMsgBufferCount();
    idp.T3                      = pHostCfg->getT3Value();
    idp.host_data.T5            = pHostCfg->getT5Value();
    idp.host_data.T6            = pHostCfg->getT6Value();
    idp.host_data.CA            = pHostCfg->getCAValue();

    strcpy(idp.host_data.szServerAddr, pHostCfg->getNetAddress());

    /**
    * Create device string representation. It contains IP address, 
    * Port, and device ID.
    */
    m_pszDesc = pHostCfg->getDesc().c_str();

    /**
    * Create a thread manager.
    */
    try
    {
        m_pThreadMgr = new ThreadMgr();
    }
    catch(SyncError::SyncError)
    {
        std::string sErrDesc;

        format(sErrDesc, "Error: %s ThreadMgr creation failed.", 
            m_pszDesc);

        throw FAHErr(sErrDesc);
    }
    catch(...)
    {
        std::string sErrDesc;

        format(sErrDesc, "Error: %s ThreadMgr unknown error", 
            m_pszDesc);

        throw FAHErr(sErrDesc);
    }

    /**
    * Default message processing will work.
    */
    m_pfnProcMsg = NULL;

    /**
    * Create a HSMS device.
    */
    try
    {
        m_pHSMS = new CHSMSDevice(idp, this);

        //Set the HSMSDevice spool ON. This allows to 
        //call GetMsgBack function by HSMSDevice, when it is 
        //inpossible to send the message.
        m_pHSMS->SetSpool(TRUE);
    }
    catch(CHSMSDevice::CDataInitMemoryAllocException)
    {
        std::string sErrDesc;

        format(sErrDesc, "Error: %s HSMS memory allocation error.", 
            m_pszDesc);

        throw FAHErr(sErrDesc);
    }
    catch(CHSMSDevice::CPortListeningException)
    {
        std::string sErrDesc;

        format(sErrDesc, "Error: %s HSMS TCP/IP port listening error.", 
            m_pszDesc);

        throw FAHErr(sErrDesc);
    }
    catch(...)
    {
        std::string sErrDesc;

        format(sErrDesc, "Error: %s HSMS unknown error.", 
            m_pszDesc);

        throw FAHErr(sErrDesc);
    }
    
    /**
    * Create the ticket mutex.
    */
    m_pMutTicket = NULL;

    try
    {
        m_pMutTicket = new Mutex;
    }
    catch (SyncError::MutexCreationError) 
    {
        throw FAHErr("Unable to create the ticket mutex");        
    }

    /**
    * Create the sender lock mutex.
    */
    m_pMutSenderLocker = NULL;

    try
    {
        m_pMutSenderLocker = new Mutex;
    }
    catch (SyncError::MutexCreationError) 
    {
        throw FAHErr("Unable to create the sender lock mutex");        
    }

    /**
    * Create the wait primary message mutex.
    */
    m_pMutWait = NULL;

    try
    {
        m_pMutWait = new Mutex;
    }
    catch (SyncError::MutexCreationError) 
    {
        throw FAHErr("Unable to create the wait primary message mutex");        
    }

    /**
    * Create the wait primary message mutex.
    */
    m_pMutReceiverLocker = NULL;

    try
    {
        m_pMutReceiverLocker = new Mutex;
    }
    catch (SyncError::MutexCreationError) 
    {
        throw FAHErr("Unable to create the msg receiver mutex");        
    }
}

HDrv::~HDrv(void)
{
    m_bQuit = true;

    if(m_bIsConnected)
    {
        m_bIsConnected = false;
        onCommState(m_bIsConnected);
    }
    
    terminateAllWaitingSends();
    
    if(m_pThreadMgr)
    {
        delete m_pThreadMgr;
        m_pThreadMgr = NULL;
    }

    if(m_pMutTicket)
    {
        delete m_pMutTicket;
        m_pMutTicket = NULL;
    }

    if(m_pMutSenderLocker)
    {
        delete m_pMutSenderLocker;
        m_pMutSenderLocker = NULL;
    }

    if(m_pMutWait)
    {
        delete m_pMutWait;
        m_pMutWait = NULL;
    }

    if(m_pMutReceiverLocker)
    {
        delete m_pMutReceiverLocker;
        m_pMutReceiverLocker = NULL;
    }

    if(m_pHSMS)
    {
        delete m_pHSMS;
        m_pHSMS = NULL;
    }
}

bool HDrv::disableLink()
{
    assert(m_pHSMS != NULL);
    if(!m_bLinkDisabled)
    {
        m_pHSMS->DisableLink();
        m_bLinkDisabled = true;
    }
    return m_bLinkDisabled;
}

bool HDrv::enableLink()
{
    assert(m_pHSMS != NULL);
    if(m_bLinkDisabled)
    {
        m_pHSMS->EnableLink();
        m_bLinkDisabled = false;
    }
    return !m_bLinkDisabled;
}

const char* HDrv::getSendStatusDesc(eSMStat sendStatus)
{
    if(sendStatus == SM_OK)
    {
        return "Send Message OK.";
    }
    else if(sendStatus == SM_FAIL_TERM)
    {
        return "Message send failed, the HSMS driver is terminating.";
    }
    else if (sendStatus == SM_ABORTED)
    {
        return "Message has been aborted";
    }
    else if(sendStatus == SM_FAIL_NC)
    {
        return "Message send failed, no connection with equipment exists.";
    }
    else if(sendStatus == SM_FAIL_SEC)
    {
        return "Message send failed, can not send a secondary message.";
    }
    else if(sendStatus == SM_TIMEOUT)
    {
        return "Message send failed, T3 timeout occurred while sending.";
    }
    else if(sendStatus == SM_ALLOC_ERR)
    {
        return "Message send failed, buffer allocation error.";
    }
    else if(sendStatus == SM_NO_BUFF)
    {
        return "Message send failed, no more buffers available.";
    }
    else if(sendStatus == SM_ENC_ERR)
    {
        return "Message send failed, message encoding error.";
    }
    else if(sendStatus == SM_DEC_ERR)
    {
        return "Message send failed, message decoding error.";
    }
    else if(sendStatus == SM_UNEXP)
    {
        return "Message send failed, unexpected reply received.";
    }
    else
    {
        return "Message send failed, unknown error.";
    }
    
}

const char* HDrv::getWaitStatusDesc(eWPMStat waitStatus)
{
    if(waitStatus == WPM_OK)
    {
        return "Wait primary message OK.";
    }
    else if(waitStatus == WPM_FAIL_EVT)
    {
        return "Wait primary message failed, wait event creation error.";
    }
    else if(waitStatus == WPM_FAIL_THREAD)
    {
        return "Wait primary message failed, wait thread creation error.";
    }
    else if(waitStatus == WPW_FAIL_TERM)
    {
        return "Wait primary message failed, cancelled.";
    }
    else if(waitStatus == WPW_FAIL_TIMEOUT)
    {
        return "Wait primary message failed, timeout exceeds.";
    }
    else
    {
        return "Wait primary message failed, unknown error.";
    }
}

bool HDrv::Dispatch(char* pMsgBuffer, unsigned int uiMsgBufferSize)
{
    if(m_bQuit)
    {
        logDiag("Received a message while terminating the HSMS driver");
        return false;
    }

    bool bRet = false;

    lockMutex(m_pMutReceiverLocker);

    try
    {
        CSECSMsg msgSECS((SECS_BYTE*)pMsgBuffer, uiMsgBufferSize);
               
        ASMsg::HDR hdr;
        hdr.S = msgSECS.GetStream();
        hdr.F = msgSECS.GetFunction();
        hdr.W = msgSECS.GetWBit();
        hdr.T = msgSECS.GetTicket();

        //notify application about SECS and SML message receive.
        logSECSMsg(hdr, true);

        if(getSMLReportStatus())
        {
            CSMLMsg msgSML(&msgSECS);
            onSMLReport(hdr, true, msgSML.GetSMLMessage());
        }
                        
        bool bIsDispatchable = false;
        
        if ((hdr.F & 1) == 1)
        {
            //primary messages are always "dispatchable"
            bIsDispatchable = true;
        }
        else
        {
            // for secondary messages we are going to determine if this 
            // message is expected, and if so, we are going to process it.
            eDMStat ret = dispSync(msgSECS);
            if(ret == D_SYNC)
            {
                //the message will be dispatched in corresponding
                //primary message send function.
                bRet = true;
            }
            else if(ret == D_ASYNC)
            {
                //the message will be processed here
                bIsDispatchable = true;
            }
            else if(ret == D_UNEXP)
            {
                logSECSError(hdr, "unexpected");
            }
            else
            {
                logSECSError(hdr, "unknown error");
            }
        }
        if(bIsDispatchable)
        {
            bRet = processMsg(msgSECS);
        }
    }
    catch (SECSError::SECS_error& SErr) 
    {
        std::string sErr;
        format(sErr, "Dispatch failed: %s", SErr.ExDescription());
        logError(sErr);
    }
	catch (FAHErr& FErr) 
	{
		std::string sErr;
		format(sErr, "Dispatch failed: %s", FErr.what());
		logError(sErr);
	}
    catch (...) 
    {
        logError("Unknown error occurred in dispatch function");
    }

    unlockMutex(m_pMutReceiverLocker);

    return bRet;
}

void HDrv::ErrorNotify(eHSMSERRORS error,
                       unsigned int uiTicket)
{
    if (error == SIC || error == SEP)
    {
        //processing separate and close socket
        terminateAllWaitingSends();

        if (m_bIsConnected)
        {
            m_bIsConnected = false;
            onCommState(m_bIsConnected);
        }
    }
    else if (error == REPTO)
    {
        //processing reply timeout
        std::string sMsg;

        format(sMsg, "HSMS reply timeout exceeds, ticket %u", 
            uiTicket);
    
        logDiag(sMsg);

        //Locating the necessary item
        MapTicket::iterator iter = m_mapTicket.find(uiTicket);
        MsgParam* pMsgParam = NULL;

        if (iter != m_mapTicket.end())
        {
            pMsgParam = (*iter).second;
            pMsgParam->signalTimeout();
        }
        else
        {
            format(sMsg, "Can not find ticket %u after timeout", 
                uiTicket);

            logError(sMsg);
        }
    }
    else if (error == SCE)
    {
        //processing socket error
        if (uiTicket != 0)
        {
            //Locating the necessary item
            MapTicket::iterator iter = m_mapTicket.find(uiTicket);
            MsgParam* pMsgParam = NULL;

            if (iter != m_mapTicket.end())
            {
                pMsgParam = (*iter).second;
                pMsgParam->signalTerminate();
            }
            else
            {
                std::string sMsg;
                format(sMsg, "Can not find ticket %u after socket common error", 
                    uiTicket);
                logError(sMsg);
            }
        }
    }
}

void HDrv::MsgDeliveryNotify(unsigned int nTicket,
                             char Stream, 
                             char Function, 
                             const char* msg)
{
    /*
    if (Stream == 1 && Function == 14 && m_uCommAck == 0)
    {
        //when the S1F14 is delivered to equipment
        if (!m_bIsConnected)
        {
            // we need to wait a little, just to be sure that
            // equipment processed the reply and communications 
            // are established
            Thread::sleep(WAIT_CONN_ESTAB);
            
            m_bIsConnected = true;
            onCommState(m_bIsConnected);
        }
    }
    */
}

void HDrv::TicketNotify(unsigned int uiTicket, int iSyn)
{
    //this function is called only for primary messages 
    //with W bit set
    lockMutex(m_pMutTicket);

    MsgParam* pMsgParam = NULL;
    if (iSyn)
    {   
        //we create MsgParam only for the messages, which are sent
        //synchroneously.
        pMsgParam = new MsgParam(uiTicket);
    }

    PairTicket pairTicket(uiTicket, pMsgParam);
    std::pair<MapTicket::iterator, bool> p1 = m_mapTicket.insert(pairTicket);

    if (!p1.second)
    {
        std::string sErrDesc;
        format(sErrDesc, "Unable to store message (%u) in tickets map", uiTicket);
        logError(sErrDesc);
    }

    unlockMutex(m_pMutTicket);
}

void HDrv::TicketNotifyEx(char* pBuf, unsigned int nBufSize, 
                          unsigned int nBytesSend, 
                          unsigned int nTicket, int bSynch)
{

}

void HDrv::MsgProcessError(eGEMERRORS error, char* pBuf)
{

}

bool HDrv::GetMsgBack(char* ptr_send_data,
                      unsigned int uiBytesSend)
{
    //This function is called by HSMSDevice, when it is not in the
    //SELECTED state, but the controlling software is trying to 
    //send a message or there was already messages in the driver's 
    //queue to send and the HSMSDevice was switched out from 
    //SELECTED state.

    SECS_BYTE S = CSECSMsg::GetStream((SECS_BYTE*)ptr_send_data);
    SECS_BYTE F = CSECSMsg::GetFunction((SECS_BYTE*)ptr_send_data);

    std::string sMsg;

    format(sMsg, "S%uF%u returned back, HSMS is not SELECTED", S, F);
    logDiag(sMsg);
    
    //we need to return back the buffer to driver
    returnBuffer(ptr_send_data, uiBytesSend);

    return true;
}

void HDrv::lockMutex(Mutex* pMutex) 
throw (FAHErr)
{
    assert(pMutex != NULL);
    
    if(!pMutex->lock())
    {
        throw FAHErr("Unable to lock the mutex");
    }    
}

void HDrv::unlockMutex(Mutex* pMutex) 
throw (FAHErr)
{
    assert(pMutex != NULL);
    
    if(!pMutex->unlock())
    {
        throw FAHErr("Unable to release the mutex");
    }
}

void HDrv::logSECSMsg(const ASMsg::HDR& hdr,
                      bool bIsReceived)
{
    if(getSECSReportStatus())
    {
        std::string sMsg;
    
        char szSF[9]={0};
        sprintf(szSF, "S%uF%u", hdr.S, hdr.F);

        if ((hdr.F & 1) == 0)
        {
            //secondary message
            format(sMsg, "%s%8s   (%u)", 
                bIsReceived ? "  <--" : "  -->", 
                szSF, hdr.T);
        }
        else
        {
            //primary message
            format(sMsg, "%s%8s %s (%u)", 
                bIsReceived ? "  <--" : "  -->", 
                szSF, hdr.W ? "W" : "", hdr.T);
        } 

        onSECSReport(hdr, bIsReceived, sMsg);
    }
}


void HDrv::logSECSError(const ASMsg::HDR& hdr, 
                        const char* pszDescription)
{
    char szSF[9]={0};
    sprintf(szSF, "S%uF%u", hdr.S, hdr.F);

    std::string sMsg;

    if ((hdr.F & 1) == 0)
    {
        //secondary message
        format(sMsg, "%8s   (%u) %s", 
            szSF, hdr.T, pszDescription ? pszDescription:"");
    }
    else
    {
        //primary message
        format(sMsg, "%8s %s (%u) %s", 
            szSF, hdr.W ? "W" : "", hdr.T, 
            pszDescription ? pszDescription:"");
    } 
    
    logError(sMsg);
}

void HDrv::logDiag(const std::string& sDiagMsg)
{
    if(getDiagReportStatus())
    {
        onDiag(sDiagMsg);   
    }
}

void HDrv::logError(const std::string& sErrorMsg)
{
    onError(sErrorMsg);
}

HDrv::eDMStat HDrv::dispSync(const CSECSMsg& msg)
{
    eDMStat ret = D_UNKNOWN;
    
    //we are going to determine if received message is expected
    //which means we have corresponding ticket in m_mapTicket map
    MapTicket::iterator iter = m_mapTicket.find(msg.GetTicket());
    if (iter != m_mapTicket.end())
    {
        MsgParam* pMsgParam = (*iter).second;
        if (pMsgParam)
        {
            //the corresponding primary message was sent synchronously
            pMsgParam->setMsgBuffer((char*)msg.GetBuffer());
            pMsgParam->setMsgBufferLen(msg.GetBufferMaxLength());
            pMsgParam->signalMsgArrival();
            ret = D_SYNC;
        }
        else
        {
            // we received secondary message, which was sent 
            // asynchronously and need only to remove its ticket
            // from the map and process it standard way
            lockMutex(m_pMutTicket);
            m_mapTicket.erase(iter);
            unlockMutex(m_pMutTicket);

            ret = D_ASYNC;
        }
    }
    else
    {
        ret = D_UNEXP;
    }

    return ret;
}

bool HDrv::processMsg(const CSECSMsg& msg)
{
    bool bRet = false;

    ASMsg::HDR hdr;
    hdr.S = msg.GetStream();
    hdr.F = msg.GetFunction();
    hdr.W = msg.GetWBit();
    hdr.T = msg.GetTicket();

    //warning, this will be deleted in called processMsgThread function,
    //see below
    MsgProc* pMsgProc = new MsgProc;
    pMsgProc->pHDrv = this;
    pMsgProc->pMsgBuffer = (char*)msg.GetBuffer();
    pMsgProc->uiMsgBufferSize = msg.GetBufferMaxLength();

    try
    {
        m_pThreadMgr->BeginThread(Type02, processMsgThread, pMsgProc);
        bRet = true;
    }
    catch(SyncError::SyncError)
    {
        //since the thread is not created, we should 
        //delete pMsgProc here.
        
        delete pMsgProc;
		pMsgProc = NULL;
        logSECSError(hdr, "processMsgThread() creation error");   
    }
    
    return bRet;
}

int HDrv::processMsgThread(void* pvParam, Event* pEvent)
{
    MsgProc* pMsgProc = (MsgProc*)pvParam;
    assert(pMsgProc);

    char* pMsgBuffer = pMsgProc->pMsgBuffer;
    unsigned int uiMsgBufferSize = pMsgProc->uiMsgBufferSize;
    HDrv* pMgr =  pMsgProc->pHDrv;
    
    CSECSMsg msg((SECS_BYTE*)pMsgBuffer, uiMsgBufferSize);    

    SECS_BYTE   S = msg.GetStream();
    SECS_BYTE   F = msg.GetFunction();
    SECS_BIT    W = msg.GetWBit();
    SECS_TICKET T = msg.GetTicket();
    
    ASMsg msgIn(S, F, W, T) ;
   
    try
    {
        msg.FillDataItem(msgIn.getData());
    }
    catch(SECSError::no_data_item)
    {
        //this is not an error, because SECS message can
        //contain only a header, like <S1F1 W>
    }

    if(pMgr->m_bWaitCalled)
    {
        if((F & 1) == 1)
        {
            if(pMgr->m_hdrWait.S == S &&
               pMgr->m_hdrWait.F == F)
            {
                pMgr->lockMutex(pMgr->m_pMutWait);
                if(!pMgr->m_pEvtWaitFinish->signal())
                {
                    pMgr->logError("Unable to signal wait message arrival");
                }
                
                pMgr->m_WaitMsg = msgIn;
                pMgr->unlockMutex(pMgr->m_pMutWait);
            }
        }
    }

    ASMsg msgOut;

    //executing an actual message handler
    //NOTE: even if message handler produces reply, but 
    //reply is not requested, we will not send the reply
    bool bRet = false;
    try
    {
        ASMsg::HDR hdrOut = msgIn.getHeader();
    
        hdrOut.F = hdrOut.F + 1;
        hdrOut.W = 0;

        msgOut.setHeader(hdrOut);

        /*
        if (S == 1)
        {

            if(F == 13)
            {
                //S1F13 is processed by HDrv
                pMgr->processS1F13(msgIn.getData(), msgOut.getData());
                bRet = true;
            }
            else if(F == 14)
            {
                //S1F14 is processed by HDrv
                pMgr->processS1F14(msgIn.getData());
                bRet = true;
            }
            else
            {
                if (pMgr->m_pfnProcMsg)
                {
                    bRet = pMgr->m_pfnProcMsg(pMgr, msgIn, msgOut);
                }
                else
                {
                    bRet = pMgr->onSECSMsg(msgIn, msgOut);
                }
            }
        }
        else if(S == 9)
        {
            pMgr->processS9(msgIn.getData());

            if (pMgr->m_pfnProcMsg)
            {
                bRet = pMgr->m_pfnProcMsg(pMgr, msgIn, msgOut);
            }
            else
            {
                bRet = pMgr->onSECSMsg(msgIn, msgOut);
            }
            //bRet = pMgr->onSECSMsg(msgIn, msgOut);
        }
        else
        {
            if (pMgr->m_pfnProcMsg)
            {
                bRet = pMgr->m_pfnProcMsg(pMgr, msgIn, msgOut);
            }
            else
            {
                bRet = pMgr->onSECSMsg(msgIn, msgOut);
            }
            //bRet = pMgr->onSECSMsg(msgIn, msgOut);
        }
        */

        if(S == 9)
        {
            pMgr->processS9(msgIn.getData());
        }

        if (pMgr->m_pfnProcMsg)
        {
            bRet = pMgr->m_pfnProcMsg(pMgr, msgIn, msgOut);
        }
        else
        {
            bRet = pMgr->onSECSMsg(msgIn, msgOut);
        }

        if(bRet)
        {
            if (W)
            {
                //primary message requires reply
                //we are going to prepare reply and send it
                            
                msg.PrepareResponseBuffer();
                msg.AddDataItem(msgOut.getData());

                unsigned int uiTicket = 0;

                // we use a copy of original message in order to notify 
                // the application about SECS and SML message send because
                // after SendSECSMessage() function call the message buffer
                // will be returned back to HSMSDevice and the buffer content 
                // will be invalid.
                CSECSMsg msgCopy = msg;

                BOOL bIsSent = pMgr->m_pHSMS->SendSECSMessage((char*)msg.GetBuffer(), 
                        msg.GetLength(), msg.GetBufferMaxLength(), &uiTicket);




                if (bIsSent)
                {
                    //notify application about SECS and SML message send
                    pMgr->logSECSMsg(msgOut.getHeader(), false);

                    if(pMgr->getSMLReportStatus())
                    {
                        CSMLMsg msgSML(&msgCopy);
                        pMgr->onSMLReport(msgOut.getHeader(), false,
                            msgSML.GetSMLMessage());
                    }
                }
                else
                {
                    //if send is failed, driver will call
                    //GetMsgBack function and we will return the buffer 
                    //to the driver there.
                    pMgr->logSECSError(msgOut.getHeader(), "send failed (HSMS)");
                }
            }
            else
            {
                //We received a primary message which doesn't 
                //required reply
                pMgr->returnBuffer(T);
            }
        }
        else
        {
            //because we are not going to send reply message, we need
            //to release the buffer
            pMgr->returnBuffer(T);
            pMgr->logSECSError(msgIn.getHeader(), "no handler defined");
        }
    }
    catch (SECSError::SECS_error) 
    {
        pMgr->logSECSError(msgIn.getHeader(), "wrong message");   
    }
    catch (FAHErr& err) 
    {
        pMgr->logError(err.what());
    }

    delete pMsgProc;
	pMsgProc = NULL;

    return 0;
}

void HDrv::returnBuffer(unsigned int uiTicket)
{
    if (!m_pHSMS->DropTicket(uiTicket))
    {
        logError("HSMS DropTicket() error");    
    }
}

void HDrv::returnBuffer(char* pMsgBuffer,
                        unsigned int uiMsgBufferSize)
{
    m_pHSMS->GetVectorItemBack(pMsgBuffer, uiMsgBufferSize);
}

void HDrv::terminateWaitingSend(unsigned int uiTicket)
{
    //Locating the necessary item
    MapTicket::iterator iter = m_mapTicket.find(uiTicket);
    MsgParam* pMsgParam = NULL;

    if (iter != m_mapTicket.end())
    {
        pMsgParam = (*iter).second;
        pMsgParam->signalTerminate();
    }
    else
    {
        std::string sMsg;
        format(sMsg, "Can not find ticket %u to terminate transaction", 
            uiTicket);
        logError(sMsg);
    }
}

void HDrv::terminateAllWaitingSends()
{
    MapTicket::iterator iter;

    for (iter = m_mapTicket.begin(); 
         iter != m_mapTicket.end(); 
         ++iter)
    {
        MsgParam* pMsgParam = NULL;
        pMsgParam = (*iter).second;

        if (pMsgParam)
        {
            pMsgParam->signalTerminate();
            delete pMsgParam;
			(*iter).second = NULL;
        }
    }
    m_mapTicket.erase(m_mapTicket.begin(), m_mapTicket.end());
}

/*
void HDrv::processS1F13(CDataItem* pMsgRecv, 
                        CDataItem* pMsgSend)
{
    SECS_COUNT nCount = pMsgRecv->GetFirstValue(SEMI_L, NULL);
    if (pMsgRecv->GetNextCount() <= MAX_MDLN)
    {
        nCount = pMsgRecv->GetNextValue(SEMI_A, m_szMDLN);
        m_szMDLN[nCount] = '\0';
    
        if (pMsgRecv->GetNextCount() <= MAX_SOFTREV)
        {
            nCount = pMsgRecv->GetNextValue(SEMI_A,m_szSOFTREV);
            m_szSOFTREV[nCount] = '\0';

            //ask host if it accepts the establish comm request
            m_uCommAck = onCommAck();

            //send message
            pMsgSend->SetFirstValue(SEMI_L, NULL, 2);
            pMsgSend->SetNextValue(SEMI_B, &m_uCommAck, 1);
            pMsgSend->SetNextValue(SEMI_L, NULL, 0);
        }
        else
        {
            throw FAHErr("Wrong SOFTREV received");
        }
    }
    else
    {
        throw FAHErr("Wrong MDLN received");
    }
}

void HDrv::processS1F14(CDataItem* pMsgRecv)
{
    SECS_COUNT nCount = pMsgRecv->GetFirstValue(SEMI_L, NULL);    
    
    SECS_B COMMACK;
    eSEMISecsType  type = pMsgRecv->GetNextDataType();
    pMsgRecv->GetNextValue(type, &COMMACK);
    if (COMMACK == 0)
    {
        //set MDLN and SoftRev if connect request received
        nCount = pMsgRecv->GetNextValue(SEMI_L, NULL);
            
        if (pMsgRecv->GetNextCount() <= MAX_MDLN)
        {
            nCount = pMsgRecv->GetNextValue(SEMI_A, m_szMDLN);
            m_szMDLN[nCount] = '\0';

            if (pMsgRecv->GetNextCount() <= MAX_SOFTREV)
            {
                nCount = pMsgRecv->GetNextValue(SEMI_A, m_szSOFTREV);
                m_szSOFTREV[nCount] = '\0';

                if (!m_bIsConnected)
                {
                    m_bIsConnected = true;
                    onCommState(m_bIsConnected);
                }
            }
            else
            {
                throw FAHErr("Wrong SOFTREV received");
            }
        }
        else
        {
            throw FAHErr("Wrong MDLN received");
        }       
    }
    else
    {
        throw FAHErr("COMMACK is not 0");
    }
}
*/

void HDrv::processS9(CDataItem* pMsgRecv)
{
    SECS_B buf[10] = {0};
    SECS_COUNT nCount = pMsgRecv->GetFirstValue(SEMI_B, buf);    
    
    unsigned int uiTicket = buf[9] + 
        (buf[8]<<8) + (buf[7]<<16) + (buf[6]<<24);
    
    terminateWaitingSend(uiTicket);
}

eSMStat HDrv::getSendMsgBuffer(char*& pMsgBuffer, 
                               unsigned int& uiMsgBufferSize, 
                               unsigned int uiNeededSize)
{
    eSMStat ret = SM_OK;
    pMsgBuffer = NULL;

    try
    {
        if (m_pHSMS != NULL)
        {   
            pMsgBuffer = m_pHSMS->GetNextFreeMsgBuf(&uiMsgBufferSize, 
                uiNeededSize);
        }
               
        if (pMsgBuffer == NULL)
        {
            ret = SM_NO_BUFF;
        }
        else
        {
            //fill first 14 bytes (HSMS header) with zeros
            memset(pMsgBuffer, 0, 14);
        }
    }
    catch(...)
    {
        ret = SM_ALLOC_ERR;
    }

    return ret;
}

eSMStat HDrv::isSendAllowed(const ASMsg::HDR& hdr)
{
    eSMStat ret = SM_OK;

    if (m_pHSMS != NULL)
    {
        if(m_pHSMS->GetState() != SELECTED)
        {
            ret = SM_FAIL_NC;
        }
    }

    if (ret == SM_OK)
    {
        if (!m_bIsConnected)
        {
            if (hdr.S != 1 && hdr.F != 13)
            {
                ret = SM_FAIL_NC;
            }
        }
        else
        {
            if((hdr.F & 1) == 0)
            {
                ret = SM_FAIL_SEC;
            }
        }
    }

    return ret;
}

eSMStat HDrv::sendSECSMsg(ASMsg& msgSend, 
                          ASMsg& msgRecv)
{
    m_pMutSenderLocker->lock();

    /**
    * 1. Check if send message is allowed.
    */
    eSMStat ret = isSendAllowed(msgSend.getHeader());

    if (ret == SM_OK)
    {
        char* pMsgBuffer = NULL;
        unsigned int uiMsgBufferSize = 0;
        
        /**
        * 2. Get the buffer from HSMSDevice.
        */
        ret = getSendMsgBuffer(pMsgBuffer, uiMsgBufferSize);

        if (ret == SM_OK)
        {
            bool bIsSent = false;
            unsigned int uiTicket = 0;
            bool bExceptionThrown = false;

            ASMsg::HDR hdrSend = msgSend.getHeader();

            try
            {
                /**
                * 3. Construct CSECSMsg to send using the buffer from 
                * HSMSDevice.
                */
                CSECSMsg secsMsgSend(hdrSend.S, hdrSend.F, 
                    hdrSend.W, (unsigned char*)pMsgBuffer, 
                    uiMsgBufferSize);
                
                secsMsgSend.AddDataItem(msgSend.getData());
                                
                //WARNING: This object will be allocated in
                //sendMsgAndWait() function (if reply is required)
                //so we need to delete it after the sendMsgAndWait
                //call. It is because we need to create a CSECSMsg
                //object before we call a function sendMsgAndWait 
                //but there is no appropriate constructor for it.

                CSECSMsg* psecsMsgRecv = NULL;

                /**
                * 4. Send the message and wait for reply.
                */
                ret = sendMsgAndWait(secsMsgSend, psecsMsgRecv, 
                    bIsSent, uiTicket);

                if(ret == SM_OK)
                {
                    /**
                    * 5. return received message(if any) in ASMsg form.
                    */
                    ret = fillSecondaryMsg(psecsMsgRecv, msgRecv);

                    /*
                    if(ret == SM_OK)
                    {
                        if(psecsMsgRecv->GetStream() == 1 &&
                           psecsMsgRecv->GetFunction() == 14)
                        {
                            processS1F14(msgRecv.getData());
                        }
                    }
                    */
                }

                if(psecsMsgRecv)
                {
                    //we drop the ticket only if message arrived within 
                    //timeout, otherwise HSMS driver will drop the 
                    //ticket itself
                    returnBuffer(uiTicket);
                   
                    delete psecsMsgRecv;
					psecsMsgRecv = NULL;
                }
            }
            catch(SECSError::SECS_size_error)
            {
                std::string sErrDesc;
                format(sErrDesc,"Message buffer size is" \
                    " at most %u bytes, adjust if needed", 
                    uiMsgBufferSize);

                logError(sErrDesc);

                bExceptionThrown = true;
            }
            catch(...)
            {
                logError("Unknown error while trying to send message");
                bExceptionThrown = true;
            }
            
            if (bExceptionThrown)
            {
                //if we can not send the message, we need to 
                //tell about it HSMS driver
                if (bIsSent)
                {
                    returnBuffer(uiTicket);
                    ret = SM_DEC_ERR;
                }
                else
                {
                    returnBuffer((char*)pMsgBuffer, uiMsgBufferSize);
                    ret = SM_ENC_ERR;
                }
            }
        }
    }

    m_pMutSenderLocker->unlock();
    
    
    return ret;
}

eSMStat HDrv::sendSMLMsg(const std::string& sMsgSend, 
                         std::string& sMsgRecv)
{
    eSMStat ret = SM_OK;

    m_pMutSenderLocker->lock();

    const char* pszMsg = sMsgSend.c_str();

    ASMsg::HDR hdr;

    try
    {
        hdr.S = CSMLMsg::GetStream(pszMsg);
        hdr.F = CSMLMsg::GetFunction(pszMsg);
        hdr.W = CSMLMsg::GetWBit(pszMsg);
    }
    catch (SECSError::SML_error& SErr)
    {
        logError(SErr.ExDescription());
        ret = SM_ENC_ERR;
    }

    if(ret == SM_OK)
    {
        /**
        * 1. Check if send message is allowed.
        */
        ret = isSendAllowed(hdr);

        if(ret == SM_OK)
        {
            char* pMsgBuffer = NULL;
            unsigned int uiMsgBufferSize = 0;
        
            /**
            * 2. Get the buffer from HSMSDevice.
            */
            ret = getSendMsgBuffer(pMsgBuffer, uiMsgBufferSize);

            if (ret == SM_OK)
            {
                bool bIsSent = false;
                unsigned int uiTicket = 0;
                bool bExceptionThrown = false;

                try
                {
                    /**
                    * 3. Construct CSMLMsg to send using the buffer from 
                    * HSMSDevice.
                    */
                    CSMLMsg smlMsgSend(sMsgSend.c_str(), 
                        (unsigned char*)pMsgBuffer, uiMsgBufferSize);
                
                    CSECSMsg* psecsMsgSend = smlMsgSend.GetSECSMessage();
                                
                    //WARNING: This object will be allocated in
                    //sendMsgAndWait() function (if reply is required)
                    //so we need to delete it after the sendMsgAndWait
                    //call. It is because we need to create a CSECSMsg
                    //object before we call a function sendMsgAndWait 
                    //but there is no appropriate constructor for it.

                    CSECSMsg* psecsMsgRecv = NULL;

                    /**
                    * 4. Send the message and wait for reply.
                    */
                    ret = sendMsgAndWait(*psecsMsgSend, psecsMsgRecv, 
                        bIsSent, uiTicket);   

                    if(ret == SM_OK)
                    {
                        if (psecsMsgRecv)
                        {
                            try
                            {
                                CSMLMsg smlMsgRecv(psecsMsgRecv);
                                sMsgRecv = smlMsgRecv.GetSMLMessage();

                                /*
                                if(psecsMsgRecv->GetStream() == 1 &&
                                    psecsMsgRecv->GetFunction() == 14)
                                {
                                    CDataItem diS1F14;
                                    psecsMsgRecv->FillDataItem(&diS1F14);
                                    processS1F14(&diS1F14);
                                }
                                */
                            }
                            catch (SECSError::SECS_error& SErr) 
                            {
                                logError(SErr.ExDescription());
                                ret = SM_DEC_ERR;
                            }
                            
                            //we drop the ticket only if message arrived  
                            //within timeout, otherwise HSMS driver will  
                            //drop the ticket itself
                            returnBuffer(uiTicket);
                   
                            delete psecsMsgRecv;
							psecsMsgRecv = NULL;
                        }
                    }

                }
                catch(SECSError::SECS_size_error)
                {
                    std::string sErrDesc;

                    format(sErrDesc,"Message buffer size is" \
                        " at most %u bytes, adjust if needed", 
                        uiMsgBufferSize);

                    logError(sErrDesc);

                    bExceptionThrown = true;
                }
                catch(...)
                {
                    logError("Unknown error while trying to send message");
                    bExceptionThrown = true;
                }
            
                if (bExceptionThrown)
                {
                    //if we can not send the message, we need to 
                    //tell about it HSMS driver
                    if (bIsSent)
                    {
                        returnBuffer(uiTicket);
                        ret = SM_DEC_ERR;
                    }
                    else
                    {
                        returnBuffer((char*)pMsgBuffer, uiMsgBufferSize);
                        ret = SM_ENC_ERR;
                    }
                }
            }
        }
    }

    m_pMutSenderLocker->unlock();

    return ret;
}

eSMStat HDrv::sendMsgAndWait(CSECSMsg& secsMsgSend, 
                             CSECSMsg*& psecsMsgRecv,
                             bool& bIsSent,
                             unsigned int& uiTicket)
{
    eSMStat ret = SM_ERR;

    ASMsg::HDR hdr;
    hdr.S = secsMsgSend.GetStream();
    hdr.F = secsMsgSend.GetFunction();
    hdr.W = secsMsgSend.GetWBit();
    hdr.T = secsMsgSend.GetTicket();

    bIsSent = FALSE;
    
    //sending SECS message
    if (m_pHSMS != NULL)
    {
        // we use a copy of original message in order to notify 
        // the application about SECS and SML message send because
        // after SendSECSMessage() function call the message buffer
        // will be returned back to HSMSDevice and the buffer content 
        // will be invalid.
        CSECSMsg msgCopy = secsMsgSend;
    
        bIsSent = (m_pHSMS->SendSECSMessage((char*)secsMsgSend.GetBuffer(), 
            secsMsgSend.GetLength(), secsMsgSend.GetBufferMaxLength(), 
            &uiTicket, TRUE) != 0);
        
        if (bIsSent)
        {
            hdr.T = uiTicket;

            //notify application about SECS and SML message send
            logSECSMsg(hdr, false);

            if(getSMLReportStatus())
            {
                CSMLMsg msgSML(&msgCopy);
                onSMLReport(hdr, false, msgSML.GetSMLMessage());
            }

            if (hdr.W)
            {
                ret = waitSecondaryMsg(psecsMsgRecv, uiTicket);
            }
            else
            {
                ret = SM_OK;
            }
        }
        else
        {
            returnBuffer((char*)secsMsgSend.GetBuffer(), 
                secsMsgSend.GetBufferMaxLength());
            
            ret = SM_ERR;
        }
    }
    else
    {
        ret = SM_FAIL_TERM;
    }
        
    return ret;
}


eWPMStat HDrv::waitPrimary(const ASMsg::HDR& hdr, unsigned long ulTimeout,
                           ASMsg& msgRecv, Event* pTermEvent)
{
    eWPMStat ret = WPM_OK;

    lockMutex(m_pMutWait);

    m_hdrWait = hdr;
    m_bWaitCalled = true;

    /**
    * Create the wait message event.
    */
    m_pEvtWaitFinish = NULL;
    
    try
    {
        m_pEvtWaitFinish = new Event;
    }
    catch (SyncError::EventCreationError) 
    {
        ret = WPM_FAIL_EVT;
    }

    if(ret != WPM_OK)
    {
        unlockMutex(m_pMutWait);
        return ret;
    }


    Thread* pThread = NULL;
    WaitParam* pWaitParam = NULL;

    try
    {   
        pWaitParam = new WaitParam;
        pWaitParam->pHDrv = this;
        pWaitParam->pTermEvent = pTermEvent;
        pWaitParam->ulTimeout = ulTimeout;
    
        pThread = m_pThreadMgr->BeginWaitThread(waitPrimaryThread, 
            pWaitParam, m_pEvtWaitFinish);
    }
    catch(SyncError::SyncError)
    {
        delete pWaitParam;
		pWaitParam = NULL;
        ret = WPM_FAIL_THREAD;
    }

    unlockMutex(m_pMutWait);

    if(pThread)
    {
        pThread->lock();
        int iRet = pThread->getThreadResultCode();

        if(iRet == 0)
        {
            msgRecv = m_WaitMsg;
            ret = WPM_OK;
        }
        else if(iRet == 1)
        {
            ret = WPW_FAIL_TERM;
        }
        else
        {
            ret = WPW_FAIL_TIMEOUT;
        }

        delete pThread;
		pThread = NULL;
    }

    m_bWaitCalled = false;
    
    delete m_pEvtWaitFinish;
    m_pEvtWaitFinish = NULL;
    
    return ret;
        
}

int HDrv::waitPrimaryThread(void* pvParam, 
                            Event* pEvent)
{
    //0 - wait succeed
    //1 - wait terminated
    //2 - wait timeout
    int iRet = 2;

    WaitParam* pWaitParam = (WaitParam*)pvParam;
    assert(pWaitParam);

    unsigned long ulCount = 0;
    unsigned long ulTotalIterCount = pWaitParam->ulTimeout / 200;
    while (ulCount < ulTotalIterCount)
    {
        
        if(pEvent->wait(100))
        {
            iRet = 0;
            break;
        }

        if(pWaitParam->pTermEvent->wait(100))
        {
            iRet = 1;
            break;
        }
        
        ++ulCount;
    }
    
    delete pWaitParam;
	pWaitParam = NULL;

    return iRet;
}

eSMStat HDrv::waitSecondaryMsg(CSECSMsg*& psecsMsgRecv, 
                               unsigned int& uiTicket)

{
    eSMStat ret = SM_ERR;
    
    // We are going to wait until secondary message arrives.
    MapTicket::iterator iter = m_mapTicket.find(uiTicket);
    MsgParam* pMsgParam = NULL;
    if (iter != m_mapTicket.end())
    {
        pMsgParam = (*iter).second;
    
        WaitErr retWait = pMsgParam->waitMsgArrival();
        if (retWait == WaitOK)
        {
            //message arrived within timeout
            //we need to process the reply
        
            SECS_BYTE* pBuf = (SECS_BYTE*)pMsgParam->getMsgBuffer();
            unsigned int uiBufLen = pMsgParam->getMsgBufferLen();

            psecsMsgRecv = new CSECSMsg(pBuf, uiBufLen);

            if (psecsMsgRecv)
            {
                lockMutex(m_pMutTicket);
                
				delete pMsgParam;
				pMsgParam = NULL;

				m_mapTicket.erase(iter);
                
                unlockMutex(m_pMutTicket);

                if(psecsMsgRecv->GetFunction() == 0)
                {
                    ret = SM_ABORTED;
                }
                else
                {
                    ret = SM_OK;
                }
            }
            else
            {
                ret = SM_ALLOC_ERR;
            }
        }
        else if (retWait == WaitTimeout)
        {
            ret = SM_TIMEOUT;
        }
        else if (retWait == WaitCanceled)
        {
            ret = SM_ERR;
        }
        else 
        {
            ret = SM_ERR;
        }
    }
    else
    {
        ret = SM_UNEXP;
    }

    return ret;
}

eSMStat HDrv::fillSecondaryMsg(CSECSMsg*& psecsMsgRecv, 
                               ASMsg& msgRecv)
{
    eSMStat ret = SM_OK;

    try
    {
        if (psecsMsgRecv)
        {
            ASMsg::HDR hdr;
            hdr.S = psecsMsgRecv->GetStream();
            hdr.F = psecsMsgRecv->GetFunction();
            hdr.W = psecsMsgRecv->GetWBit();
            msgRecv.setHeader(hdr);

            psecsMsgRecv->FillDataItem(msgRecv.getData());
            msgRecv.getData()->SetBeginforGetValue();
        }
    }
    catch (SECSError::SECS_error& SErr) 
    {
        logError(SErr.ExDescription());
        ret = SM_DEC_ERR;
    }

    return ret;
}

void HDrv::setProcessFN(ProcMsgPtr pfnProcMsg)
{
    lockMutex(m_pMutReceiverLocker);
    m_pfnProcMsg = pfnProcMsg;
    unlockMutex(m_pMutReceiverLocker);
}

void HDrv::unsetProcessFN()
{
    lockMutex(m_pMutReceiverLocker);
    m_pfnProcMsg = NULL;  
    unlockMutex(m_pMutReceiverLocker);
}