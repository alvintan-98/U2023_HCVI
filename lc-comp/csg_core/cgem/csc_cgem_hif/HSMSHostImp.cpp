//-----------------------------------------------------------------------------
//
//  Workfile:       HSMSHostImp.cpp
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        5/9/2006 (dd/mm/yyyy)
//
//  Author:         Armen Margaryan
//
//  Description:    HSMS Host.
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           5/9/2006
//  Author:         Armen Margaryan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------
#include "HSMSHostImp.h"
#include "CBEvent.h"
//#include "SMLMsg.h"
#include <cassert>
#include <sstream>

using namespace amcl::sock::hsms;
using namespace amcl::mt;

namespace
{
    const char g_szFrom[] = "[himp]";
    const char g_szInfo[] = "[info]";
    const char g_szErrr[] = "[errr]";
}

HSMSHostImp::HSMSHostImp()
    : m_pthAppNotify(NULL)
    //, m_bEventPosted(false)
    , m_bEventWaitCancelled(false)
{
}

HSMSHostImp::~HSMSHostImp()
{
}

eInitStatus HSMSHostImp::init(const hifCB& cb, const HSMSEntityPrm& prm)
{
    if(isInitialized())
    {
        //already initialized
        return INIT_FAIL_AI;
    }

    eInitStatus ret = INIT_ERR;

    try
    {
        m_cb = cb;

        {
            MutexLock lock(m_mutEvent);
            //m_bEventPosted = false;
            m_bEventWaitCancelled = false;
        }

        //create app notifier thread
        m_pthAppNotify = new Thread(appNotify, this);

        ret = HSMSHost::init(prm);
    }
    catch(...)
    {
        done();
    }
        
    return ret;
}

void HSMSHostImp::done()
{
    if(isTerminated())
    {
        //already done
        return;
    }
    
    HSMSHost::done();

    {
        MutexLock lock(m_mutEvent);
        m_bEventWaitCancelled = true;
        m_evtEvent.signal();
    }

    //terminate app notifier thread
    delete m_pthAppNotify;
    m_pthAppNotify = NULL;
}

void HSMSHostImp::onHSMSInfo(const char* pszText)
{
    if(m_cb.m_pfn_onInfoStr)
    {
        m_cb.m_pfn_onInfoStr(m_cb.m_pvUsrCtx, pszText);
    }
}

void HSMSHostImp::onHSMSErrr(const char* pszText)
{
    if(m_cb.m_pfn_onErrorStr)
    {
        m_cb.m_pfn_onErrorStr(m_cb.m_pvUsrCtx, pszText);
    }
}

void HSMSHostImp::onHSMSState(eHSMSState hsmsState)
{
    HSMSHost::onHSMSState(hsmsState);

    if(hsmsState == HSMS_NOT_CONNECTED)
    {
        DBG_HSMS_DIAG(
            onHSMSInfo("HSMS_NOT_CONNECTED");           
        );

        if(m_cb.m_pfn_onDisconnect)
        {
            postEvent(new CBEventDisconnect());
        }
    }
    else if(hsmsState == HSMS_NOT_SELECTED)
    {
        DBG_HSMS_DIAG(
            onHSMSInfo("HSMS_NOT_SELECTED");           
        );
    }
    else if(hsmsState == HSMS_SELECTED)
    {
        DBG_HSMS_DIAG(
            onHSMSInfo("HSMS_SELECTED");           
        );

        if(m_cb.m_pfn_onConnect)
        {
            postEvent(new CBEventConnect());
        }
    }
}

void HSMSHostImp::postEvent(CBEvent* pCBEvent)
{
    assert(pCBEvent != NULL);

    MutexLock lock(m_mutEvent);
    m_lstEvent.push_back(pCBEvent);
    //m_bEventPosted = true;
    m_evtEvent.signal();
}   

CBEvent* HSMSHostImp::waitEvent()
{
    MutexLock lock(m_mutEvent);
    /*
    while(m_lstEvent.empty() && !m_bEventWaitCancelled)
    {
        while(!m_bEventWaitCancelled && !m_bEventPosted)
        {
            m_evtEvent.wait(m_mutEvent);
        }

        if(m_bEventPosted)
        {
            m_bEventPosted = false;
        }
    }
    */

    while(m_lstEvent.empty() && !m_bEventWaitCancelled)
    {
        m_evtEvent.wait(m_mutEvent);
    }

    CBEvent* pCBEvent = NULL;
    if(!m_lstEvent.empty())
    {
        pCBEvent = m_lstEvent.front();
        m_lstEvent.remove(pCBEvent);
    }

    return pCBEvent;
}

void HSMSHostImp::onPrimaryMsg()
{
    DBG_HSMS_DIAG(
        onHSMSInfo("Wait for primary messages thread started");           
    );

    while(true)
    {
        const char* pBuf = NULL;
        int iBufLen = -1;
        ticket recvBufID = waitDataMsg(pBuf, iBufLen);
        if(recvBufID == WRONG_TICKET)
        {
            DBG_HSMS_DIAG(
                onHSMSInfo("Wait for primary messages thread stopped");
            );
    
            break;
        }
        
        u_char S = HSMSMsgHelper::getMsgStream(pBuf);
        u_char F = HSMSMsgHelper::getMsgFunction(pBuf);
        
        eMsgStatus ret = MSST_ERR;
        if(S == 1)
        {
            if(F == 1)
            {
                ret = onS1F1(pBuf, iBufLen);
            }
            else if(F == 13)
            {
                ret = onS1F13(pBuf, iBufLen);
            }
        }
        else if(S == 2)
        {
            if(F == 17)
            {
                ret = onS2F17(pBuf, iBufLen);
            }
        }
        else if (S == 5)
        {
            if(F == 1)
            {
                ret = onS5F1(pBuf, iBufLen);
            }
        }
        
        else if (S == 6)
        {
            if(F == 1)
            {
                ret = onS6F1(pBuf, iBufLen);
            }
            else if(F == 11)
            {
                ret = onS6F11(pBuf, iBufLen, false);
            }
            else if(F == 13)
            {
                ret = onS6F11(pBuf, iBufLen, true);
            }
        }
        else if (S == 7)
        {
            if(F == 3)
            {
                ret = onS7F3(pBuf, iBufLen);
            }
            else if(F == 5)
            {
                ret = onS7F5(pBuf, iBufLen);
            }
        }
        else if (S == 10)
        {
            if(F == 1)
            {
                ret = onS10F1(pBuf, iBufLen);
            }
        }

        if(ret != MSST_OK)
        {
            //since the host can not send the S9 messages, we need to 
            //abort the message, because something goes wrong
            sendAbortMsg(pBuf);
        }

        freeBufRecv(recvBufID);
    }
}

void* HSMSHostImp::appNotify(void* pvParam)
{
    assert(pvParam != NULL);
    HSMSHostImp* pHost = (HSMSHostImp*)pvParam;
    pHost->onAppNotify();

    return NULL;
}

void HSMSHostImp::onAppNotify()
{
    DBG_HSMS_DIAG(
        onHSMSInfo("Application notifier thread started");
    );
    

    while(true)
    {
        CBEvent* pCBEvent = waitEvent();
        if(pCBEvent == NULL)
        {
            DBG_HSMS_DIAG(
                onHSMSInfo("Application notifier thread stopped");
            );
    
            break;
        }

        CBEventType nType = pCBEvent->getType();
        if(nType == CBEV_CONNECT)
        {
            Thread::sleep(1000);
            m_cb.m_pfn_onConnect(m_cb.m_pvUsrCtx);
        }
        else if(nType == CBEV_DISCONNECT)
        {
            m_cb.m_pfn_onDisconnect(m_cb.m_pvUsrCtx);
        }
        else if(nType == CBEV_AL)
        {
            CBEventAL* pEvt = (CBEventAL*)pCBEvent;
            m_cb.m_pfn_onAlarm(m_cb.m_pvUsrCtx, pEvt->getALID(), 
                pEvt->getALCD(), pEvt->getALTX().c_str());
        }
        else if(nType == CBEV_CE)
        {
            CBEventCE* pEvt = (CBEventCE*)pCBEvent;
            m_cb.m_pfn_onCollEvent(m_cb.m_pvUsrCtx, pEvt->getCEID(), 
                pEvt->isAnnotated(), &pEvt->getRPVals());
        }
        else if(nType == CBEV_TR)
        {
            CBEventTR* pEvt = (CBEventTR*)pCBEvent;

            m_cb.m_pfn_onTrace(m_cb.m_pvUsrCtx, pEvt->getTRID(), 
                pEvt->getSMPLN(), pEvt->getSTIME().c_str(), 
                &pEvt->getSVVals());
        }
        else if(nType == CBEV_TERM_TEXT)
        {
            CBEventTermText* pEvt = (CBEventTermText*)pCBEvent;

            m_cb.m_pfn_onTerminalText(m_cb.m_pvUsrCtx, pEvt->getTID(), 
                pEvt->getTEXT().c_str());
        }

        delete pCBEvent;
    }
}

eMsgStatus HSMSHostImp::onS1F1(const char* pMsgBuf, size_t nBufLen)
{
    static HostRecvS1F1 msg;
        
    //processing the message
    eMsgStatus stat = msg.process(pMsgBuf, nBufLen);
    if(stat != MSST_OK)
    {
        return stat;
    }

    if(HSMSMsgHelper::getMsgWBit(pMsgBuf))
    {
        //send the reply message
        stat = sendReplyMsg(msg);
    }

    return stat;
}

eMsgStatus HSMSHostImp::onS1F13(const char* pMsgBuf, size_t nBufLen)
{
    static HostRecvS1F13 msg;

    //processing the message
    eMsgStatus stat = msg.process(pMsgBuf, nBufLen);
    if(stat != MSST_OK)
    {
        return stat;
    }
    //connection will be accepted
    msg.setCommAck(0);

    if(HSMSMsgHelper::getMsgWBit(pMsgBuf))
    {
        //send the reply message
        stat = sendReplyMsg(msg);
    }
  
    return stat;
}

eMsgStatus HSMSHostImp::onS2F17(const char* pMsgBuf, size_t nBufLen)
{
    static HostRecvS2F17 msg;

    //processing the message
    eMsgStatus stat = msg.process(pMsgBuf, nBufLen);
    if(stat != MSST_OK)
    {
        return stat;
    }

    msg.set16ByteFormat(true);

    if(HSMSMsgHelper::getMsgWBit(pMsgBuf))
    {
        //send the reply message
        stat = sendReplyMsg(msg);
    }

    return stat;
}

eMsgStatus HSMSHostImp::onS5F1(const char* pMsgBuf, size_t nBufLen)
{
    static HostRecvS5F1 msg;

    //processing the message
    eMsgStatus stat = msg.process(pMsgBuf, nBufLen);
    if(stat != MSST_OK)
    {
        return stat;
    }

    //alarm report will be accepted
    msg.setACKC5(0);

    if(HSMSMsgHelper::getMsgWBit(pMsgBuf))
    {
        //send the reply message
        stat = sendReplyMsg(msg);
    }

    if(m_cb.m_pfn_onAlarm)
    {
        postEvent(new CBEventAL(msg.getALCD(), msg.getALID(), msg.getALTX()));
    }

    return stat;
}

eMsgStatus HSMSHostImp::onS6F1(const char* pMsgBuf, size_t nBufLen)
{
    static HostRecvS6F1 msg;

    //processing the message
    eMsgStatus stat = msg.process(pMsgBuf, nBufLen);
    if(stat != MSST_OK)
    {
        return stat;
    }

    //trace report will be accepted
    msg.setACKC6(0);

    if(HSMSMsgHelper::getMsgWBit(pMsgBuf))
    {
        //send the reply message
        stat = sendReplyMsg(msg);
    }

    if(m_cb.m_pfn_onTrace)
    {
        postEvent(new CBEventTR(msg.getTRID(), msg.getSMPLN(), 
            msg.getSTIME(), msg.getSVVals()));
    }

    return stat;
}

eMsgStatus HSMSHostImp::onS6F11(const char* pMsgBuf, size_t nBufLen,
                                bool bAnnotated)
{
    static HostRecvS6F11 msg;

    //processing the message
    eMsgStatus stat = msg.process(pMsgBuf, nBufLen);
    if(stat != MSST_OK)
    {
        return stat;
    }

    //event report will be accepted
    msg.setACKC6(0);

    if(HSMSMsgHelper::getMsgWBit(pMsgBuf))
    {
        //send the reply message
        stat = sendReplyMsg(msg);
    }

    if(m_cb.m_pfn_onCollEvent)
    {
        postEvent(new CBEventCE(bAnnotated, msg.getCEID(), msg.getRPVals()));
    }

    return stat;
}

eMsgStatus HSMSHostImp::onS7F3(const char* pMsgBuf, size_t nBufLen)
{
    static HostRecvS7F3 msg;

    //processing the message
    eMsgStatus stat = msg.process(pMsgBuf, nBufLen);
    if(stat != MSST_OK)
    {
        return stat;
    }

    SECS_B ret = 1;
    if(m_cb.m_pfn_onSendPP)
    {
        ret = m_cb.m_pfn_onSendPP(m_cb.m_pvUsrCtx, msg.getPPID().c_str(),
            msg.getPPBODY().c_str(), msg.getPPBODY().length());
    }

    //pp upload will be accepted
    msg.setACKC7(ret);

    if(HSMSMsgHelper::getMsgWBit(pMsgBuf))
    {
        //send the reply message
        stat = sendReplyMsg(msg);
    }

    return stat;
}

eMsgStatus HSMSHostImp::onS7F5(const char* pMsgBuf, size_t nBufLen)
{
    static HostRecvS7F5 msg;

    //processing the message
    eMsgStatus stat = msg.process(pMsgBuf, nBufLen);
    if(stat != MSST_OK)
    {
        return stat;
    }

    SECS_COUNT nCount = 0;
    if(m_cb.m_pfn_getPPBodySize)
    {   
        nCount = m_cb.m_pfn_getPPBodySize(m_cb.m_pvUsrCtx, 
            msg.getPPID().c_str());
    }

    char* pszPPBody = NULL;
    bool bRequestStat = false;
    if(nCount > 0 && m_cb.m_pfn_onRequestPP)
    {
        pszPPBody = new char[nCount];
       
        bRequestStat = m_cb.m_pfn_onRequestPP(m_cb.m_pvUsrCtx,
            msg.getPPID().c_str(), pszPPBody, nCount);
    }
        
    msg.setSuccessStatus(bRequestStat);

    if(bRequestStat)
    {
        std::string sPPBody(pszPPBody, nCount);
        msg.setPPBODY(sPPBody);
    }
    
    delete[] pszPPBody;

    if(HSMSMsgHelper::getMsgWBit(pMsgBuf))
    {
        //send the reply message
        stat = sendReplyMsg(msg);
    }

    return stat;
}

eMsgStatus HSMSHostImp::onS10F1(const char* pMsgBuf, size_t nBufLen)
{
    static HostRecvS10F1 msg;

    //processing the message
    eMsgStatus stat = msg.process(pMsgBuf, nBufLen);
    if(stat != MSST_OK)
    {
        return stat;
    }

    //event report will be accepted
    msg.setACKC10(0);

    if(HSMSMsgHelper::getMsgWBit(pMsgBuf))
    {
        //send the reply message
        stat = sendReplyMsg(msg);
    }

    if(m_cb.m_pfn_onTerminalText)
    {
        postEvent(new CBEventTermText(msg.getTID(), msg.getTEXT()));
    }

    return stat;
}


