//-----------------------------------------------------------------------------
//
//  Workfile:       HSMSEquip.cpp
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        5/9/2006 (dd/mm/yyyy)
//
//  Author:         Armen Margaryan
//
//  Description:    HSMS Equipment.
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
#include "HSMSEquip.h"
#include <cassert>
#include <sstream>

using namespace amcl::mt;
using namespace amcl::sock;
using namespace amcl::sock::hsms;

HSMSEquip::HSMSEquip()
    : m_iLBSock(WRONG_SOCKET)
    , m_iListenSock(WRONG_SOCKET)
    , m_bAccepted(false)
    , m_pthWaitConnect(NULL)
{
}

HSMSEquip::~HSMSEquip() 
{
}

eInitStatus HSMSEquip::init(const HSMSEntityPrm& prm)
{
    eInitStatus ret = HSMSEntity::init(prm);

    if(ret != INIT_OK)
    {
        return ret;
    }

    try
    {

        //initialization
        m_iLBSock = WRONG_SOCKET;
        m_iListenSock = WRONG_SOCKET;
        m_bAccepted = false;
        m_pthWaitConnect = NULL;

        //create loopback socket, which is used to terminate blocking
        //operations gracefully at exit
        m_iLBSock = SockHelper::initLBSocket();

        sockaddr_in equipAddr;

        //initialize the address structure
        SockHelper::setInetAddr(equipAddr, AF_INET, 
            m_prm.m_nPortID, INADDR_ANY);

        //create a TCP/IP socket
        m_iListenSock = SockHelper::create(AF_PF_INET, SOCK_STREAM, 0);

    
        //set socket options
        int iOptVal = 1;
        SockHelper::setOpt(m_iListenSock, SOL_SOCKET, SO_REUSEADDR, 
            (const char*)(&iOptVal), sizeof(iOptVal));
        
        //explicitly bind the socket
        SockHelper::bind(m_iListenSock, (const sockaddr*)&equipAddr, 
            sizeof(equipAddr));

        //listen
        SockHelper::listen(m_iListenSock, 1);

        setHSMSState(HSMS_NOT_CONNECTED);

        m_pthWaitConnect = new Thread(thWaitConnect, this);
    }
    catch(...)
    {
        done();
        ret = INIT_ERR;
    }

    return ret;
}

void HSMSEquip::done()
{
    if(isTerminated())
    {
        //already done, return
        return;
    }

    signalDone();

    //perform connect on loopback socket, so the blocked
    //select can gracefully terminate
    if(!SockHelper::connectLBSocket(m_iLBSock)) 
    {
        onHSMSErrr("Loopback connection failed");
    }

    if(m_bAccepted)
    {
        shutdown(m_iSock, 2);
    }

    shutdown(m_iListenSock, 2);
    shutdown(m_iLBSock, 2);

    delete m_pthWaitConnect;
    m_pthWaitConnect = NULL;

    if(m_bAccepted)
    {
        SockHelper::close(m_iSock);
        m_bAccepted = false;
    }
    
    SockHelper::close(m_iListenSock);
    SockHelper::close(m_iLBSock);

    HSMSEntity::done();    
}

void HSMSEquip::onHSMSState(eHSMSState hsmsState)
{
    if(hsmsState == HSMS_NOT_CONNECTED)
    {
        if(m_bAccepted)
        {
            m_bAccepted = false;
            reset();
            
            DBG_HSMS_DIAG_POOL(
                {
                    MutexLock lock(m_mutSendPool);
                    printSendPoolDiag();
                }
                {
                    MutexLock lock(m_mutRecvPool);
                    printRecvPoolDiag();
                }
                {
                    MutexLock lock(m_mutTimerPool);
                    printTimersDiag();
                }
            );
        }

        DBG_HSMS_PROTO(
            onHSMSInfo(">>>>> Enter to HSMS_NOT_CONNECTED <<<<<");
        );
    }
    else if(hsmsState == HSMS_NOT_SELECTED)
    {
        DBG_HSMS_PROTO(
            onHSMSInfo(">>>>> Enter to HSMS_NOT_SELECTED  <<<<<");
        );
    }
    else if(hsmsState == HSMS_SELECTED)
    {
        DBG_HSMS_PROTO(
            onHSMSInfo(">>>>> Enter to HSMS_SELECTED      <<<<<");
        );

        DBG_HSMS_DIAG_POOL(
            {
                MutexLock lock(m_mutSendPool);
                printSendPoolDiag();
            }
            {
                MutexLock lock(m_mutRecvPool);
                printRecvPoolDiag();
            }
            {
                MutexLock lock(m_mutTimerPool);
                printTimersDiag();
            }
        );
    }
}

bool HSMSEquip::onSelectReq(char* pBuf, int iBufLen)
{
    bool bRet= false;

    DBG_HSMS_PROTO(
        onHSMSInfo("select.req is received");
    );
   
    if(getHSMSState() == HSMS_NOT_SELECTED)
    {
        if(HSMSMsgHelper::isValidSelectReq(pBuf))
        {
            if(sendSelectRsp(pBuf, iBufLen, 0) == SEND_OK)
            {
                //T7 timer should be canceled
                removeTimer(m_nT7Ticket);
                m_nT7Ticket = 0;

                DBG_HSMS_PROTO(
                    onHSMSInfo("select.rsp is sent");
                );
                setHSMSState(HSMS_SELECTED);  
                bRet = true;
            }
            else
            {
                onHSMSErrr("select.rsp send failed");
            }
        }
        else
        {
            onHSMSErrr("select.req is invalid");
        }
    }
    else
    {
        onHSMSErrr("select.req is received in wrong state");
    }

    return bRet;
}

bool HSMSEquip::onSelectRsp(char* pBuf, int iBufLen)
{
    onHSMSErrr("select.rsp is received, but should not be received by Equipment");
    return false;
}

bool HSMSEquip::onDeselectReq(char* pBuf, int iBufLen)
{
    onHSMSErrr("deselect.req is received, but should not be used in HSMS-SS");
    return false;
}

bool HSMSEquip::onDeselectRsp(char* pBuf, int iBufLen)
{
    onHSMSErrr("deselect.rsp is received, but should not be used in HSMS-SS");
    return false;
}

eSendStatus HSMSEquip::onS9Error(eHSMSMsgS9Type type, const char* pOldMsgHdr,
                                 ticket tk)
{
    // we do not use a getBuf() because S9 messages does not require 
    // reply
    char szBuf[MSG_HSIZE + 12] = {0};
    HSMSMsgHelper::composeS9(getDeviceID(), type, pOldMsgHdr, tk, szBuf);

    return sendDataMsg(szBuf, MSG_HSIZE + 12);
    
    {
        std::ostringstream ss;
        ss << "Unable to send S9 message [" << 
            HSMSMsgHelper::getMsgSystemBytes(pOldMsgHdr) << "]";
        onHSMSErrr(ss.str().c_str());
    }
}

bool HSMSEquip::onTimeout_NotSelected(ticket tk, void* pvParam)
{
    HSMSEquip* pThis = (HSMSEquip*)pvParam;
    assert(pThis != NULL);

    pThis->onHSMSErrr("T7 not selected timeout occurred");

    //T7 timer should be canceled
    pThis->removeTimer(tk);
    pThis->m_nT7Ticket = 0;
    

    return false;
}

void* HSMSEquip::thWaitConnect(void* pvParam)
{
    HSMSEquip* pThis = (HSMSEquip*)pvParam;
    assert(pThis != NULL);

    try
    {
        pThis->waitConnect();
    }
    catch(SockErr& e)
    {
        pThis->onHSMSErrr(e.what());
    }
    catch(...)
    {
        pThis->onHSMSErrr("unknown error in thWaitConnect()");
    }

    return NULL;
}

void HSMSEquip::waitConnect()
{
    fd_set fdRD;
    SOCKET nMaxFD;
    int iRet;

    while(true)
    {
        //set file descriptor sets
        FD_ZERO(&fdRD);

        nMaxFD = 0;
        
        FD_SET(m_iListenSock, &fdRD);
        nMaxFD = MAX(nMaxFD, m_iListenSock);

        FD_SET(m_iLBSock, &fdRD);
        nMaxFD = MAX(nMaxFD, m_iLBSock);

        //wait until something interesting occurs on sockets
        iRet = select((int)nMaxFD + 1, &fdRD, NULL, NULL, NULL);
       
        if(iRet == -1 && errno == EINTR)
        {
            continue;
        }
        else
        {
            if(iRet < 0)
            {
                onHSMSErrr("select returns wrong value!");
                break;
            }
        }

        if(FD_ISSET(m_iLBSock, &fdRD))
        {
            break;
        }

        if(isTerminated())
        {
            break;
        }

        if(FD_ISSET(m_iListenSock, &fdRD))
        {
            DBG_HSMS_PROTO(
                onHSMSInfo("connection request received");
            );

            // Accepting the incoming connection request
            sockaddr_in hostAddr = {0};
            socklen_t iLen = sizeof(hostAddr);
            
            //setting up buffer sizes
            int iOptVal = (int)(m_prm.m_nMaxMsgSize * m_prm.m_nMaxMsgCount);
            SockHelper::setOpt(m_iListenSock, SOL_SOCKET, SO_SNDBUF, 
                (const char*)&iOptVal, sizeof(iOptVal));

            SockHelper::setOpt(m_iListenSock, SOL_SOCKET, SO_RCVBUF, 
                (const char*)&iOptVal, sizeof(iOptVal));
        
            m_iSock = SockHelper::accept(m_iListenSock,
                (sockaddr*)&hostAddr, &iLen);

            if(!m_bAccepted)
            {
                DBG_HSMS_PROTO(
                    onHSMSInfo("connection accepted");
                );
                
                setHSMSState(HSMS_NOT_SELECTED);
                m_bAccepted = true;

                //start the T7 timer
                //The T7 timer will be canceled if select.req is received
                //before the timer is expired or if the timer is expired
                {

                    MutexLock lock(m_mutSendPool);                                                   
                    m_nT7Ticket = m_pMsgSendPool->advanceAndGetTicket();
                }
                addTimer(m_nT7Ticket, &onTimeout_NotSelected, 
                    this, m_prm.m_nT7 * 1000);

                accept();

                setHSMSState(HSMS_NOT_CONNECTED);
            }
        }
    }
}

void HSMSEquip::accept()
{
    fd_set fdRD;
    SOCKET nMaxFD;
    int iRet;

    while(true)
    {
        //set file descriptor sets
        FD_ZERO(&fdRD);

        nMaxFD = 0;

        /*
        FD_SET(m_iListenSock, &fdRD);
        nMaxFD = MAX(nMaxFD, m_iListenSock);
        */

        FD_SET(m_iLBSock, &fdRD);
        nMaxFD = MAX(nMaxFD, m_iLBSock);

        FD_SET(m_iSock, &fdRD);
        nMaxFD = MAX(nMaxFD, m_iSock);

        //wait until something interesting occurs on sockets
        iRet = m_pNetTimerPool->select((int)nMaxFD + 1, &fdRD, NULL, NULL);

        if(iRet == -1 && errno == EINTR)
        {
            continue;
        }
        else
        {
            if(iRet <= 0)
            {
                if(iRet == 0)
                {
                    onHSMSErrr("select is canceled due to timeout!");
                }
                else
                {
                    onHSMSErrr("select returns wrong value!");
                }
                break;
            }

            if(FD_ISSET(m_iSock, &fdRD))
            {
                //get the buffer
                ticket tk = WRONG_TICKET;
                char* pBufRecv = allocBufRecv(m_prm.m_nMaxMsgSize, tk);
                
                int iLen = SockHelper::readPrefixedBuf(m_iSock, 
                    pBufRecv, (int)m_prm.m_nMaxMsgSize);
                if(iLen > 0)
                {
                    if(!onMessage(pBufRecv, tk, iLen))
                    {
                        break;
                    }
                }
                else
                {
                    if(iLen < 0)
                    {
                        if (errno == EMSGSIZE)
                        {
                            onHSMSErrr("received message is bigger, "
                                "than available buffer!");
                        }
                        DBG_HSMS_PROTO(
                            onHSMSInfo("host is disconnected!");
                        );
                    }
                    else
                    {
                        DBG_HSMS_PROTO(
                            onHSMSInfo("read returns wrong value!");
                        );
                    }
                   
                    //since the message will not be processed, no one will
                    //be able to free the allocated buffer, so we do it here
                    freeBufRecv(tk);
                    break;                    
                }
            }

            //exit signaled
            if(FD_ISSET(m_iLBSock, &fdRD))
            {
                break;
            }
        }
    }
}
