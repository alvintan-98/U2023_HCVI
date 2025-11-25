//-----------------------------------------------------------------------------
//
//  Workfile:       HSMSEntity.cpp
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        5/9/2006 (dd/mm/yyyy)
//
//  Author:         Armen Margaryan
//
//  Description:    Base class for HSMS equipment and host.
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           6/4/2007
//  Author:         Armen Margaryan
//  Comment:        freeBufRecv(), freeBufSend(), removeTimer() 
//                  now return bool.
//
//  Date:           5/9/2006
//  Author:         Armen Margaryan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------
#include "HSMSEntity.h"
#include <cassert>
#include <sstream>
#include "amcl_strutil.h"

using namespace amcl::mt;
using namespace amcl::sock;
using namespace amcl::sock::hsms;
using namespace amcl::str::util;

HSMSLIB2_API const char* amcl::sock::hsms::getHSMSStateDesc(eHSMSState state)
{
    if(state == HSMS_NOT_CONNECTED)
    {
        return "HSMS_NOT_CONNECTED";
    }
    else if(state == HSMS_NOT_SELECTED)
    {
        return "HSMS_NOT_SELECTED";
    }
    else if(state == HSMS_SELECTED)
    {
        return "HSMS_SELECTED";
    }
    else
    {
        return "HSMS_STATE_UNKNOWN";
    }
}

HSMSLIB2_API const char* amcl::sock::hsms::getSendStatus(eSendStatus status)
{
    if(status == SEND_OK)
    {
        return "Send OK";
    }
    else if(status == SEND_FAIL_STATE)
    {
        return "Send failed, wrong state";
    }
    else if(status == SEND_FAIL_TCP)
    {
        return "Send failed, socket error";
    }
    else 
    {
        return "Send failed, unknown error";
    }
}

HSMSLIB2_API const char* amcl::sock::hsms::getPollStatus(ePollStatus status)
{
    if(status == POLL_OK)
    {
        return "Poll for reply OK";
    }
    else if(status == POLL_TERM)
    {
        return "Poll for reply failed, terminated";
    }
    else if(status == POLL_ABORT_S9)
    {
        return "Poll for reply failed, aborted or S9";
    }
    else if(status == POLL_TIMEOUT)
    {
        return "Poll for reply failed, timeout occurred";
    }
    else
    {
        return "Poll for reply failed, unknown error";
    }
}

HSMSLIB2_API const char* amcl::sock::hsms::getWaitStatus(eWaitStatus status)
{
    if(status == WAIT_OK)
    {
        return "Wait for primary OK";
    }
    else
    {
        return "Wait for primary failed";
    }
}

HSMSEntity::HSMSEntity()
    : m_bInit(false)
    , m_bDone(true)
    , m_curState(HSMS_UNKNOWN)
    , m_nReplyTicket(WRONG_TICKET)
    , m_bReplyRecv(false)
    , m_bTransTerm(false)
    , m_bReplyTimeout(false)
    , m_bReplyProc(false)
    , m_bResetReplyRecv(false)
    , m_bResetPrimaryRecv(false)
    , m_pRecvBuf(NULL)
    , m_iRecvBufLen(-1)
    , m_pSendBuf(NULL)
    , m_pMsgSendPool(NULL)
    , m_pMsgRecvPool(NULL)
    , m_pNetTimerPool(NULL)
    , m_iSock(WRONG_SOCKET)
    , m_pthPrimaryMsg(NULL)
{
    SockHelper::initLib();
#ifndef WIN32
    signal(SIGPIPE, SIG_IGN);
#endif
}

HSMSEntity::~HSMSEntity()
{
    SockHelper::doneLib();
}

eInitStatus HSMSEntity::init(const HSMSEntityPrm& prm)
{
    if(isInitialized())
    {
        return INIT_FAIL_AI;
    }

    if(!isHSMSPrmValid(prm))
    {
        return INIT_FAIL_HSMS_PRM;
    }

    eInitStatus ret = INIT_OK;

    try
    {
        //initialization
        m_prm = prm;

        m_bInit = true;
        m_bDone = false;

        m_iSock = WRONG_SOCKET;

        //create send buffer
        m_pSendBuf = new char[prm.m_nMaxMsgSize];

        //create the message pool for messages to be send
        m_pMsgSendPool = new HSMSMsgPool(m_prm.m_nMaxMsgCount, 
            m_prm.m_nMaxMsgSize);

        //create the message pool for messages to be received
        m_pMsgRecvPool = new HSMSMsgPool(m_prm.m_nMaxMsgCount, 
            m_prm.m_nMaxMsgSize);

        //create the net timer object
        m_pNetTimerPool = new NetTimerPool(m_prm.m_nMaxMsgCount);


        //reset waiting for primary message
        {
            MutexLock lock(m_mutPrimaryRecv);
            m_bResetPrimaryRecv = false;
            //m_bPrimaryRecv = false;
            m_lstPrimaryRecv.clear();
        }

        //create message processing thread
        m_pthPrimaryMsg = new Thread(processMsg, this);
    }
    catch(...)
    {
        done();
        ret = INIT_ERR;
    }

    return ret;
}

void HSMSEntity::done()
{
    //terminate waiting for primary message
    {
        MutexLock lock(m_mutPrimaryRecv);
        m_bResetPrimaryRecv = true;
        m_evtPrimaryRecv.signal();
    }

    //terminate message processing thread
    delete m_pthPrimaryMsg;
    m_pthPrimaryMsg = NULL;

    //cleanup the network timer object
    delete m_pNetTimerPool;
    m_pNetTimerPool = NULL;

    //cleanup the sent message pool
    delete m_pMsgRecvPool;
    m_pMsgRecvPool = NULL;

    //cleanup the sent message pool
    delete m_pMsgSendPool;
    m_pMsgSendPool = NULL;

    //cleanup send buffer
    delete[] m_pSendBuf;
    m_pSendBuf = NULL;
}

bool HSMSEntity::isHSMSPrmValid(const HSMSEntityPrm& prm)
{
    if((prm.m_nT3 >= 1 && prm.m_nT3 <= 120) &&
       (prm.m_nT5 >= 1 && prm.m_nT5 <= 240) &&
       (prm.m_nT6 >= 1 && prm.m_nT6 <= 240) &&
       (prm.m_nT7 >= 1 && prm.m_nT7 <= 240) &&
       (prm.m_nT8 >= 1 && prm.m_nT8 <= 120) &&
       (prm.m_nT8 >= 1 && prm.m_nT8 <= 120))
    {
        return true;
    }
    return false;
}

void HSMSEntity::reset()
{
    shutdown(m_iSock, 2);
    SockHelper::close(m_iSock);
    
    //terminate polling for reply message
    {
        MutexLock lock(m_mutReplyRecv);
        m_bResetReplyRecv = true;
        m_evtReplyRecv.signal();
    }

    //reset the pool of received messages
    {
        MutexLock lock(m_mutRecvPool);
        m_pMsgRecvPool->reset();
    }
    
    //reset the pool of sent messages
    {
        MutexLock lock(m_mutSendPool);
        m_pMsgSendPool->reset();
    }

    //reset the pool of timers
    {
        MutexLock lock(m_mutTimerPool);
        m_pNetTimerPool->reset();
    }
}

void HSMSEntity::signalDone()
{
    if(getHSMSState() == HSMS_SELECTED)
    {
        if(sendSeparateReq() == SEND_OK)
        {
            DBG_HSMS_PROTO(
                onHSMSInfo("separate.req is sent");
            );
        }
        else
        {
            onHSMSErrr("separate.req send failed");
        }
    }

    MutexLock lock(m_mutDone);
    m_bInit = false;
    m_bDone = true;
    m_evtDone.broadcast();
}

bool HSMSEntity::waitForExit(unsigned int uiTimeout)
{
    MutexLock lock(m_mutDone);
    if(m_bDone)
    {
        return true;
    }
    if(m_evtDone.wait(m_mutDone, uiTimeout))
    {
        if(m_bDone)
        {
            return true;
        }
    }   

    return false;
}

char* HSMSEntity::allocBufSend(size_t nBufLen, ticket& tk)
{
    MutexLock lock(m_mutSendPool);

    DBG_HSMS_DIAG_POOL(
        onHSMSInfo("SP before alloc");
    );
    
    char* pBuf = m_pMsgSendPool->alloc(m_mutSendPool, nBufLen, tk);

    DBG_HSMS_DIAG_POOL(
        printSendPoolDiag();        
    );

    DBG_HSMS_DIAG_POOL(
        onHSMSInfo("SP after alloc");
    );

    return pBuf;
}

bool HSMSEntity::freeBufSend(ticket tk)
{
    releaseReplyMsg();

    bool bRet = false;
    
    MutexLock lock(m_mutSendPool);
    if(m_pMsgSendPool->isAllocated(tk))
    {
        dropBufSend(tk);
        bRet = true;
    }
    else
    {
        std::ostringstream ss;
        ss << "Send buffer is unexpected [" << tk << "]";
        onHSMSErrr(ss.str().c_str());
    }

    return bRet;
}

void HSMSEntity::dropBufSend(ticket tk)
{
    DBG_HSMS_DIAG_POOL(
        onHSMSInfo("SP before free");
    );

    m_pMsgSendPool->free(tk);
        
    DBG_HSMS_DIAG_POOL(
        printSendPoolDiag();        
    );

    DBG_HSMS_DIAG_POOL(
        onHSMSInfo("SP after free");
    );
}

char* HSMSEntity::allocBufRecv(size_t nBufLen, ticket& tk)
{
    MutexLock lock(m_mutRecvPool);

    DBG_HSMS_DIAG_POOL(
        onHSMSInfo("RP before alloc");
    );

    char* pBuf = m_pMsgRecvPool->alloc(m_mutRecvPool, nBufLen, tk);

    DBG_HSMS_DIAG_POOL(
        printRecvPoolDiag();        
    );

    DBG_HSMS_DIAG_POOL(
        onHSMSInfo("RP after alloc");
    );

    return pBuf;
}

char* HSMSEntity::getBufRecv(ticket tk)
{
    MutexLock lock(m_mutRecvPool);
    return m_pMsgRecvPool->find(tk);
}

void  HSMSEntity::dropBufRecv(ticket tk)
{
    DBG_HSMS_DIAG_POOL(
        onHSMSInfo("RP before free");
    );

    m_pMsgRecvPool->free(tk);

    DBG_HSMS_DIAG_POOL(
        printRecvPoolDiag();        
    );

    DBG_HSMS_DIAG_POOL(
        onHSMSInfo("RP after free");
    );
}

bool  HSMSEntity::freeBufRecv(ticket tk)
{
    bool bRet = false;

    MutexLock lock(m_mutRecvPool);
    if(m_pMsgRecvPool->isAllocated(tk))
    {
        dropBufRecv(tk);
        bRet = true;
    }
    else
    {
        std::ostringstream ss;
        ss << "Receive buffer is unexpected [" << tk << "]";
        onHSMSErrr(ss.str().c_str());
    }

    return bRet;
}

ticket HSMSEntity::waitDataMsg(const char*& pBuf, int& iBufLen)
{
    MutexLock lock(m_mutPrimaryRecv);
    while(m_lstPrimaryRecv.empty() && !m_bResetPrimaryRecv)
    {
        m_evtPrimaryRecv.wait(m_mutPrimaryRecv);
    }

    ticket tk = WRONG_TICKET;
    if(!m_lstPrimaryRecv.empty() && !m_bResetPrimaryRecv)
    {
        tk = m_lstPrimaryRecv.front();
        pBuf = getBufRecv(tk);
        iBufLen = HSMSMsgHelper::getMsgLength(pBuf) + MSG_HSIZE_LENGTH_B;
        m_lstPrimaryRecv.remove(tk);
    }

    return tk;
}

void HSMSEntity::addTimer(ticket tk, FnTimeout pfnTimeout, 
                          void* pArg, int msec)
{
    MutexLock lock(m_mutTimerPool);

    DBG_HSMS_DIAG_POOL(
        onHSMSInfo("TP before add");
    );
    
    m_pNetTimerPool->add(m_mutTimerPool, tk, pfnTimeout, pArg, msec);

    DBG_HSMS_DIAG_POOL(
        printTimersDiag();        
    );

    DBG_HSMS_DIAG_POOL(
        onHSMSInfo("TP after add");
    );
}

bool HSMSEntity::removeTimer(ticket tk)
{
    bool bRet= false;

    MutexLock lock(m_mutTimerPool);

    if(m_pNetTimerPool->exists(tk))
    {
        DBG_HSMS_DIAG_POOL(
            onHSMSInfo("TP before remove");
        );

        m_pNetTimerPool->remove(tk);

        DBG_HSMS_DIAG_POOL(
            printTimersDiag();        
        );

        DBG_HSMS_DIAG_POOL(
            onHSMSInfo("TP after remove");
        );

        bRet = true;
    }
    else
    {
        std::ostringstream ss;
        ss << "Timer is unexpected [" << tk << "]";
        onHSMSErrr(ss.str().c_str());
    }

    return bRet;
}

void HSMSEntity::printSendPoolDiag()
{
    int nSPSemVal  = 0;
    int nSPSemWait = 0;
    
    m_pMsgSendPool->getSemCounters(nSPSemVal, nSPSemWait);
    
    std::ostringstream ss;
    ss << "SP [" << m_pMsgSendPool->getAllocatedCount()
        << "], SPSemVal [" << nSPSemVal
        << "], SPSemWait [" << nSPSemWait << "]";
    
    onHSMSInfo(ss.str().c_str());
}

void HSMSEntity::printRecvPoolDiag()
{
    int nRPSemVal  = 0;
    int nRPSemWait = 0;

    m_pMsgRecvPool->getSemCounters(nRPSemVal, nRPSemWait);

    std::ostringstream ss;
    ss << "RP [" << m_pMsgRecvPool->getAllocatedCount()
        << "], RPSemVal [" << nRPSemVal
        << "], RPSemWait [" << nRPSemWait << "]";

    onHSMSInfo(ss.str().c_str());
}

void HSMSEntity::printTimersDiag()
{
    int nTPSemVal  = 0;
    int nTPSemWait = 0;

    m_pNetTimerPool->getSemCounters(nTPSemVal, nTPSemWait);

    std::ostringstream ss;
    
    ss << "TP [" << m_pNetTimerPool->getAllocatedCount()
        << "], TPSemVal [" << nTPSemVal
        << "], TPSemWait [" << nTPSemWait  << "]";

    onHSMSInfo(ss.str().c_str());
}

eSendStatus HSMSEntity::sendErrorMsg(eHSMSMsgS9Type type, 
                                     const char* pOldMsgHdr)
{
    ticket tk = WRONG_TICKET;
    {
        MutexLock lock(m_mutSendPool);
        tk = m_pMsgSendPool->advanceAndGetTicket();
    }

    return onS9Error(type, pOldMsgHdr, tk);
}

eSendStatus HSMSEntity::sendDataMsg(const char* pBuf, int iBufLen)
{
    MutexLock lock(m_mutSend);

    if(getHSMSState() != HSMS_SELECTED)
    {
        return SEND_FAIL_STATE;
    }
    
    ticket tk = HSMSMsgHelper::getMsgSystemBytes(pBuf);

    if(HSMSMsgHelper::getMsgFunction(pBuf) & 1)
    {
        //this is a primary message, F is odd
        if(HSMSMsgHelper::getMsgWBit(pBuf))
        {
            //cleanup some flags, used to poll for a reply message
            {
                MutexLock lockProc(m_mutReplyRecv);
                m_bReplyRecv = false;
                m_pRecvBuf = NULL;
                m_nReplyTicket = WRONG_TICKET;
                m_iRecvBufLen = -1;
                m_bResetReplyRecv = false;
            }

            {
                MutexLock lockProc(m_mutReplyProc);
                m_bReplyProc = false;
            }
            

            //this message requires reply (W bit is set)
            //so we subscribe to receive a T3 timeout
            addTimer(tk, &onTimeout_DataReq, this, m_prm.m_nT3 * 1000);
        }

        DBG_HSMS_DIAG(
            std::ostringstream ss;
            ss << "sending primary data.msg, ticket[" << tk << "]";
            onHSMSInfo(ss.str().c_str());
        );
    }
    else
    {
        DBG_HSMS_DIAG(
            std::ostringstream ss;
            ss << "sending reply data.msg, ticket[" << tk << "]";
            onHSMSInfo(ss.str().c_str());
        );
    }

    DBG_HSMS_DIAG_MSG(
        std::string sMsg = "sending data message\n";
        std::string sMsgHex;
        formatBufAsHex(pBuf, iBufLen, MAX_BYTES_PER_STRING, sMsgHex);
        sMsg += sMsgHex;
        onHSMSInfo(sMsg.c_str());
    );

    if(SockHelper::sendBuf(m_iSock, pBuf, iBufLen, 0) == -1)
    {
        return SEND_FAIL_TCP;
    }
    
    return SEND_OK;
}

ePollStatus HSMSEntity::pollReplyMsg(ticket tk, const char*& pRecvBuf, 
                                     int& iBufLen)
{
    ePollStatus ret = POLL_ERR;
    while(true)
    {
        MutexLock lockRecv(m_mutReplyRecv);
        while(!m_bReplyRecv && !m_bResetReplyRecv && 
            !m_bTransTerm && !m_bReplyTimeout)
        {
            m_evtReplyRecv.wait(m_mutReplyRecv);
        }  
        m_bReplyRecv = false;
        
        if(m_bReplyTimeout)
        {
            m_bReplyTimeout = false;
            ret = POLL_TIMEOUT;
            break;
        }

        if(m_bResetReplyRecv)
        {
            m_bResetReplyRecv = false;
            ret = POLL_TERM;
            break;
        }

        if(m_bResetReplyRecv)
        {
            m_bResetReplyRecv = false;
            ret = POLL_TERM;
            break;
        }

        if(m_bTransTerm)
        {
            m_bTransTerm = false;
            ret = POLL_ABORT_S9;
            break;
        }
        
        if(m_nReplyTicket == tk)
        {
            pRecvBuf = m_pRecvBuf;
            iBufLen = m_iRecvBufLen;
            m_nReplyTicket = WRONG_TICKET;

            ret = POLL_OK;
            break;
        }
    }

    return ret;
}

void HSMSEntity::releaseReplyMsg()
{
    MutexLock lockProc(m_mutReplyProc);
    m_bReplyProc = true;
    m_evtReplyProc.signal();
}

bool HSMSEntity::onMessage(char* pBuf, ticket bufID, int iBufLen)
{
    eHSMSMsgType type = (eHSMSMsgType)HSMSMsgHelper::getMsgSType(pBuf);
   
    DBG_HSMS_DIAG_MSG(
        std::string sMsgHex;
        std::string sMsg;
        formatBufAsHex(pBuf, iBufLen, MAX_BYTES_PER_STRING, sMsgHex);

        if(type == HSMS_GS_DATA_MSG)
        {
            sMsg = "receiving data message\n";
        }
        else
        {
            sMsg = "receiving control message\n";
        }
        sMsg += sMsgHex;
        onHSMSInfo(sMsg.c_str());
    );

    //determine the type of message to process
    bool bRet = false;
    
    switch(type)
    {
    case HSMS_GS_DATA_MSG:
        bRet = onDataMsg(pBuf, bufID, iBufLen);
        break;

    case HSMS_GS_SELECT_REQ:
        bRet = onSelectReq(pBuf, iBufLen);
        break;  

    case HSMS_GS_SELECT_RSP:
        bRet = onSelectRsp(pBuf, iBufLen);
        break;  

    case HSMS_GS_DESELECT_REQ:
        bRet = onDeselectReq(pBuf, iBufLen);
        break;

    case HSMS_GS_DESELECT_RSP:
        bRet = onDeselectRsp(pBuf, iBufLen);
        break;

    case HSMS_GS_LINKTEST_REQ:
        bRet = onLinktestReq(pBuf, iBufLen);
        break;

    case HSMS_GS_LINKTEST_RSP:
        bRet = onLinktestRsp(pBuf, iBufLen);
        break;

    case HSMS_GS_REJECT_REQ:
        bRet = onRejectReq(pBuf, iBufLen);
        break;

    case HSMS_GS_SEPARATE_REQ:
        bRet = onSeparateReq(pBuf, iBufLen);
        break;

    default:
        onHSMSErrr("unknown message is received");
        break;
    }

    if(type != HSMS_GS_DATA_MSG)
    {
        freeBufRecv(bufID);
    }

    return bRet;
}

bool HSMSEntity::onDataMsg(char* pBuf, ticket bufID, int iBufLen)
{
    if(getHSMSState() != HSMS_SELECTED)
    {
        freeBufRecv(bufID);

        onHSMSErrr("data.msg is received in wrong state");
        return false;
    }

    if(!HSMSMsgHelper::isValidDataMsgHdr(pBuf, 
        (uint32_t)m_prm.m_nMaxMsgSize))
    {
        freeBufRecv(bufID);

        onHSMSErrr("data.msg header is wrong");
        return false;
    }
    
    ticket tk = HSMSMsgHelper::getMsgSystemBytes(pBuf);
    if(HSMSMsgHelper::getMsgFunction(pBuf) & 1)
    {
        //primary message is received, F is odd
        DBG_HSMS_DIAG(
            std::stringstream ss;
            ss << "primary data.msg is received, ticket[" << tk << "]";
            onHSMSInfo(ss.str().c_str());
        );

        if(HSMSMsgHelper::getMsgStream(pBuf) != 9)
        {
            //messages other than S9 will be processed by user
            //application, so we signal the user thread that the message
            //is received.
            MutexLock lock(m_mutPrimaryRecv);
            m_lstPrimaryRecv.push_back(bufID);
            m_evtPrimaryRecv.signal();
        }
        else
        {
            //if S9 message is received, it should be considered
            //as a "terminator" of open transaction, so if the application
            //performs polling, it should be terminated with error
            //status
            uint32_t nS9Len = HSMSMsgHelper::getMsgLength(pBuf);
            if(nS9Len != 22) //10 byte header + 12 by len
            {
                freeBufRecv(bufID);

                onHSMSErrr("S9 message length is wrong");
                return false;
            }

            char chS9Msg[MSG_HSIZE] = {0};
            HSMSMsgHelper::setMsgLength(chS9Msg, 10);
            memcpy(chS9Msg + MSG_HOFF_SESSION_ID, pBuf + MSG_HSIZE + 2, 10);

            ticket tkTerm = HSMSMsgHelper::getMsgSystemBytes(chS9Msg);

            MutexLock lock(m_mutTimerPool);
            if(m_pNetTimerPool->exists(tkTerm))
            {
                //notify the application that the reply message
                //is received
                {
                    MutexLock lockRecv(m_mutReplyRecv);
                    m_bTransTerm = true;
                    m_evtReplyRecv.signal();
                }

                //wait until the reply message is processed
                {
                    MutexLock lockProc(m_mutReplyProc);
                    while(!m_bReplyProc)
                    {
                        m_evtReplyProc.wait(m_mutReplyProc);
                    }  
                    m_bReplyProc = false;
                }
                
                m_pNetTimerPool->remove(tkTerm);
            }
            else
            {
                std::ostringstream ss;
                ss << "S9 error message is unexpected [" << tkTerm << "]";
                onHSMSErrr(ss.str().c_str());
            }

            freeBufRecv(bufID);
        }
    }
    else
    {
        {
            MutexLock lock(m_mutSendPool);
            if(m_pMsgSendPool->isAllocated(tk))
            {
                DBG_HSMS_DIAG(
                    std::stringstream ss;
                    ss << "reply data.msg is received, ticket[" << tk << "]";
                    onHSMSInfo(ss.str().c_str());
                );

                //notify the application that the reply message
                //is received
                {
                    MutexLock lockRecv(m_mutReplyRecv);
                    m_bReplyRecv = true;
                    m_pRecvBuf = pBuf;
                    m_nReplyTicket = tk;
                    m_iRecvBufLen = iBufLen;
                    m_bResetReplyRecv = false;

                    m_evtReplyRecv.signal();
                }

                //wait until the reply message is processed
                {
                    MutexLock lockProc(m_mutReplyProc);
                    while(!m_bReplyProc)
                    {
                        m_evtReplyProc.wait(m_mutReplyProc);
                    }  
                    m_bReplyProc = false;
                }
            }
            else
            {
                // it is not an error if reply data message is unexpected
                // this can happen in some situations including 
                // the following:
                // 1. send primary
                // 2. timeout (close transaction)
                // 3. receive reply, but since transaction is closed, the 
                //    reply will be unexpected.
                // this situation is not considered as comm failure, hence 
                // returning true
                std::ostringstream ss;
                ss << "reply data.msg is unexpected [" << tk << "]";
                onHSMSErrr(ss.str().c_str());
            }
        }

        removeTimer(tk);
        freeBufRecv(bufID);
    }

    return true;    
}


bool HSMSEntity::onLinktestReq(char* pBuf, int iBufLen)
{
    DBG_HSMS_PROTO(
        onHSMSInfo("linktest.req is received");
    );

    bool bRet = false;
    if(getHSMSState() == HSMS_SELECTED)
    {
        if(HSMSMsgHelper::isValidLinktestReq(pBuf))
        {
            if(sendLinktestRsp(pBuf, iBufLen, 0) == SEND_OK)
            {
                DBG_HSMS_PROTO(
                    onHSMSInfo("linktest.rsp is sent");
                );
                bRet = true;
            }
            else
            {
                onHSMSErrr("linktest.rsp send failed");
            }
        }
        else
        {
            onHSMSErrr("linktest.req is invalid");
        }
    }
    else
    {
        onHSMSErrr("linktest.req is received in wrong state");        
    }

    return bRet;
}

bool HSMSEntity::onLinktestRsp(char* pBuf, int iBufLen)
{
    DBG_HSMS_PROTO(
        onHSMSInfo("linktest.rsp is received");
    );

    bool bRet = false;
    if(getHSMSState() == HSMS_SELECTED)
    {
        ticket tk = HSMSMsgHelper::getMsgSystemBytes(pBuf);
        {
            MutexLock lock(m_mutSendPool);
            if(m_pMsgSendPool->isAllocated(tk))
            {
                if(HSMSMsgHelper::isValidLinktestRsp(pBuf))
                {
                    bRet = true;
                }
                else
                {
                    onHSMSErrr("linktest.rsp is invalid");
                }
                dropBufSend(tk);
            }
            else
            {
                std::ostringstream ss;
                ss << "linktest.rsp is unexpected [" << tk << "]";
                onHSMSErrr(ss.str().c_str());
            }
        }

        removeTimer(tk);
    }
    else
    {
        onHSMSErrr("linktest.rsp is received in wrong state");
    }

    return bRet;
}

bool HSMSEntity::onRejectReq(char* pBuf, int iBufLen)
{
    DBG_HSMS_PROTO(
        onHSMSInfo("reject.req is received");
    );

    if(!HSMSMsgHelper::isValidRejectReq(pBuf))
    {
        onHSMSErrr("reject.req is invalid");
    }

    return false;
}

bool HSMSEntity::onSeparateReq(char* pBuf, int iBufLen)
{
    DBG_HSMS_PROTO(
        onHSMSInfo("separate.req is received");
    );

    if(!HSMSMsgHelper::isValidSeparateReq(pBuf))
    {
        onHSMSErrr("separate.req is invalid");
    }

    return false;
}

eMsgStatus HSMSEntity::sendPrimaryMsg(MsgSECS2Send& msg)
{
    if(getHSMSState() != HSMS_SELECTED)
    {
        return MSST_FAIL_PRIMARY_SEND;
    }

    //allocate the buffer
    ticket tk = WRONG_TICKET;
    char* pBufSend = allocBufSend(m_prm.m_nMaxMsgSize, tk);

    //compose the message
    size_t nMsgLen = 0;
    eMsgStatus stat = msg.compose(pBufSend, m_prm.m_nMaxMsgSize, 
        m_prm.m_nDeviceID, tk, nMsgLen);
    if(stat != MSST_OK)
    {
        freeBufSend(tk);
        return stat;
    }

    //send the message
    eSendStatus sendStat =  sendDataMsg(pBufSend, nMsgLen);
    if(sendStat != SEND_OK)
    {
        freeBufSend(tk);
        return MSST_FAIL_PRIMARY_SEND;
    }

    if(HSMSMsgHelper::getMsgWBit(pBufSend))
    {
        //wait for reply 
        const char* pBufReply = NULL;
        int iBufReplyLen = -1;
        ePollStatus pollStat = pollReplyMsg(tk, pBufReply, iBufReplyLen);
        if(pollStat != POLL_OK)
        {
            freeBufSend(tk);
            return MSST_FAIL_REPLY_POLL;
        }

        stat = msg.processReply(pBufReply, iBufReplyLen);
        if(stat != MSST_OK)
        {
            freeBufSend(tk);
            return stat;
        }
    }

    freeBufSend(tk);
    return MSST_OK;
}

eMsgStatus HSMSEntity::sendReplyMsg(const MsgSECS2Recv& msg)
{
    //composing reply
    size_t nMsgLen = 0;
    eMsgStatus stat = msg.composeReply(m_pSendBuf, 
        m_prm.m_nMaxMsgSize, nMsgLen);
    if(stat != MSST_OK)
    {
        return stat;
    }

    //send the message
    if(sendDataMsg(m_pSendBuf, (int)nMsgLen) != SEND_OK)
    {
        return MSST_FAIL_REPLY_SEND;
    }

    return MSST_OK;
}

eSendStatus HSMSEntity::sendAbortMsg(const char* pBuf)
{
    HSMSMsgHelper::composeDataMsgRsp(pBuf, m_pSendBuf, MSG_HSIZE, true);  
    return sendDataMsg(m_pSendBuf, MSG_HSIZE);
}

eSendStatus HSMSEntity::sendCtrlMsg(const char* pBuf, 
                                    eHSMSMsgType type)
{
    MutexLock lock(m_mutSend);

    FnTimeout pfnTimeout = NULL;
    switch (type)
    {
    case HSMS_GS_SELECT_REQ:
        pfnTimeout = &onTimeout_SelectReq;
        break;
    case HSMS_GS_LINKTEST_REQ:
        pfnTimeout = &onTimeout_LinktestReq;
        break;
    default:
        break;
    }

    if(pfnTimeout)
    {
        ticket tk = HSMSMsgHelper::getMsgSystemBytes(pBuf);
        //primary control message
        addTimer(tk, pfnTimeout, this, m_prm.m_nT6 * 1000);
    }

    DBG_HSMS_DIAG_MSG(
        std::string sMsg = "Sending control message\n";
        std::string sMsgHex;
        formatBufAsHex(pBuf, MSG_HSIZE, MAX_BYTES_PER_STRING, sMsgHex);
        sMsg += sMsgHex;
        onHSMSInfo(sMsg.c_str());
    );

    if(SockHelper::sendBuf(m_iSock, pBuf, MSG_HSIZE, 0) == -1)
    {
        return SEND_FAIL_TCP;
    }

    return SEND_OK;
}

eSendStatus HSMSEntity::sendSeparateReq()
{
    // we do not use getBuf because separate.req does
    // not require a reply message
    ticket tk = WRONG_TICKET;
    {
        MutexLock lock(m_mutSendPool);
        tk = m_pMsgSendPool->advanceAndGetTicket();
    }
    
    char szBuf[MSG_HSIZE] = {0};
    HSMSMsgHelper::composeSeparateReq(szBuf, tk);

    return sendCtrlMsg(szBuf, HSMS_GS_SELECT_REQ);;
}

eSendStatus HSMSEntity::sendSelectReq()
{
    ticket tk = WRONG_TICKET;

    char* pBuf = allocBufSend(MSG_HSIZE, tk);
    HSMSMsgHelper::composeSelectReq(pBuf, tk);
    
    return sendCtrlMsg(pBuf, HSMS_GS_SELECT_REQ);
}

eSendStatus HSMSEntity::sendSelectRsp(char* pBuf, int iBufLen, char szStatus)
{
    char buf[MSG_HSIZE];
    HSMSMsgHelper::composeSelectRsp(pBuf, buf, szStatus);

    return sendCtrlMsg(buf, HSMS_GS_SELECT_RSP);
}

eSendStatus HSMSEntity::sendLinktestReq()
{
    ticket tk= WRONG_TICKET;
    char* pBuf = allocBufSend(MSG_HSIZE, tk);
    HSMSMsgHelper::composeLinktestReq(pBuf, tk);

    return sendCtrlMsg(pBuf, HSMS_GS_LINKTEST_REQ);
}

eSendStatus HSMSEntity::sendLinktestRsp(char* pBuf, int iBufLen, char szStatus)
{
    char buf[MSG_HSIZE];
    HSMSMsgHelper::composeLinktestRsp(pBuf, buf);

    return sendCtrlMsg(buf, HSMS_GS_LINKTEST_RSP);
}

bool HSMSEntity::onTimeout_DataReq(ticket tk, void* pvParam)
{
    HSMSEntity* pThis = (HSMSEntity*)pvParam;
    assert(pThis != NULL);
    
    std::ostringstream ssTm;
    ssTm << "data.req timeout [" << tk << "]";
    pThis->onHSMSErrr(ssTm.str().c_str());
    {
        MutexLock lock(pThis->m_mutSendPool);
        char* pBuf = pThis->m_pMsgSendPool->find(tk);
        if(pBuf)
        {
            pThis->onS9Error(S9_TRANS_TIMER_TIMEOUT,
                pBuf, pThis->m_pMsgSendPool->advanceAndGetTicket());

            /*
            pThis->dropBufSend(tk);
            */

            MutexLock lockRecv(pThis->m_mutReplyRecv);
            pThis->m_bReplyTimeout = true;
            pThis->m_evtReplyRecv.signal();
            
        }
        else
        {
            std::ostringstream ssBuf;
            ssBuf << "data.req is unexpected after timeout [" << tk << "]";
            pThis->onHSMSErrr(ssBuf.str().c_str());
        }
    }
    pThis->removeTimer(tk);

    return true;
}

bool HSMSEntity::onTimeout_SelectReq(ticket tk, void* pvParam)
{
    HSMSEntity* pThis = (HSMSEntity*)pvParam;
    assert(pThis != NULL);

    std::ostringstream ssTm;
    ssTm << "select.req timeout [" << tk << "]";
    pThis->onHSMSErrr(ssTm.str().c_str());
    
    {
        MutexLock lock(pThis->m_mutSendPool);
        if(pThis->m_pMsgSendPool->isAllocated(tk))
        {
            pThis->dropBufSend(tk);            
        }
        else
        {
            std::ostringstream ssBuf;
            ssBuf << "select.req is unexpected after timeout [" << tk << "]";
            pThis->onHSMSErrr(ssBuf.str().c_str());
        }
    }
    
    pThis->removeTimer(tk);

    return false;
}

bool HSMSEntity::onTimeout_LinktestReq(ticket tk, void* pvParam)
{
    HSMSEntity* pThis = (HSMSEntity*)pvParam;
    assert(pThis != NULL);

    std::ostringstream ssTm;
    ssTm << "linktest.req timeout [" << tk << "]";
    pThis->onHSMSErrr(ssTm.str().c_str());
    
    {
        MutexLock lock(pThis->m_mutSendPool);
        if(pThis->m_pMsgSendPool->isAllocated(tk))
        {
            pThis->dropBufSend(tk);            
        }
        else
        {
            std::ostringstream ssBuf;
            ssBuf << "linktest.req is unexpected after timeout [" << tk << "]";
            pThis->onHSMSErrr(ssBuf.str().c_str());
        }
    }

    pThis->removeTimer(tk);

    return false;
}

bool HSMSEntity::setHSMSState(eHSMSState newState)
{
    bool bRet = false;

    MutexLock lock(m_mutState);

    // check if state transition is allowed
    // the following implements HSMS-SS (SEMI E37.1-0702) state model
    switch (newState)
    {
    case HSMS_NOT_CONNECTED:
        {
            if(m_curState == HSMS_UNKNOWN ||
                m_curState == HSMS_NOT_SELECTED ||
                m_curState == HSMS_SELECTED)
            {
                bRet = true;
            }
        }
        break;

    case HSMS_NOT_SELECTED:
        {
            if(m_curState == HSMS_NOT_CONNECTED)
            {
                bRet = true;
            }
        }
        break;

    case HSMS_SELECTED:
        {
            if(m_curState == HSMS_NOT_SELECTED ||
                m_curState == HSMS_SELECTED)
            {
                bRet = true;
            }
        }
        break;

    default:
        break;
    };  

    if(bRet)
    {
        m_curState = newState;
        onHSMSState(newState);
    }    

    return bRet;
}

eHSMSState HSMSEntity::getHSMSState()
{
    MutexLock lock(m_mutState);
    return m_curState;
}


void* HSMSEntity::processMsg(void* pvParam)
{
    assert(pvParam != NULL);
    HSMSEntity* pHost = (HSMSEntity*)pvParam;
    pHost->onPrimaryMsg();

    return NULL;
}
