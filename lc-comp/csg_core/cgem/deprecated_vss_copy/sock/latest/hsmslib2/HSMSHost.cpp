//-----------------------------------------------------------------------------
//
//  Workfile:       HSMSHost.cpp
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
#include "HSMSHost.h"
#include <cassert>
#include <sstream>

using namespace amcl::mt;
using namespace amcl::sock;
using namespace amcl::sock::hsms;

HSMSHost::HSMSHost()
    : m_iLBSock(WRONG_SOCKET)
    , m_bConnected(false)
    , m_pthConnect(NULL)
    , m_pthLinktest(NULL)
{
}

HSMSHost::~HSMSHost()
{
}

eInitStatus HSMSHost::init(const HSMSEntityPrm& prm)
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
        m_bConnected = false;
        m_pthConnect = NULL;
        m_pthLinktest = NULL;

        //create loopback socket, which is used to terminate blocking
        //select gracefully at exit
        m_iLBSock = SockHelper::initLBSocket();

        setHSMSState(HSMS_NOT_CONNECTED);
        
        m_pthConnect = new Thread(thConnect, this);
        m_pthLinktest = new Thread(thLinktest, this);
    }
    catch(...)
    {
        done();
        ret = INIT_ERR;
    }

    return ret;
}


void HSMSHost::done() 
{
    if(isTerminated())
    {
        //already done, return
        return;
    }

    //initiate a separate procedure
    signalDone();

    //perform connect on loopback socket, so the blocked
    //select can gracefully terminate
    if(!SockHelper::connectLBSocket(m_iLBSock)) 
    {
        onHSMSErrr("Loopback connection failed");
    }
    
    shutdown(m_iLBSock, 2);
    
    delete m_pthConnect;
    m_pthConnect = NULL;

    delete m_pthLinktest;
    m_pthLinktest = NULL;

    SockHelper::close(m_iLBSock);
    
    HSMSEntity::done();
}

void HSMSHost::onHSMSState(eHSMSState hsmsState)
{
    if(hsmsState == HSMS_NOT_CONNECTED)
    {
        if(m_bConnected)
        {
            m_bConnected = false;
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

bool HSMSHost::onSelectReq(char* pBuf, int iBufLen)
{
    onHSMSErrr("select.req is received, but should not be received by Host");
    return false;
}

bool HSMSHost::onSelectRsp(char* pBuf, int iBufLen)
{
    bool bRet = false;

    DBG_HSMS_PROTO(
        onHSMSInfo("select.rsp is received");
    );

    if(getHSMSState() == HSMS_NOT_SELECTED)
    {
        ticket tk = HSMSMsgHelper::getMsgSystemBytes(pBuf);
        
        {
            MutexLock lock(m_mutSendPool);
            if(m_pMsgSendPool->isAllocated(tk))
            {
                if(HSMSMsgHelper::isValidSelectRsp(pBuf))
                {
                    char szStatus = HSMSMsgHelper::getMsgByte3(pBuf);
                    if(szStatus == 0)
                    {
                        bRet = true;
                    }
                    else
                    {
                        onHSMSErrr("select.rsp status: not selected");        
                    }
                }
                else
                {
                    onHSMSErrr("select.rsp is invalid");
                }
                dropBufSend(tk);
            }
            else
            {
                std::ostringstream ssBuf;
                ssBuf << "select.rsp is unexpected [" << tk << "]";
                onHSMSErrr(ssBuf.str().c_str());
            }
        }
        removeTimer(tk);
        
        if(bRet)
        {
            setHSMSState(HSMS_SELECTED);
        }
    }
    else
    {
        onHSMSErrr("select.rsp is received in wrong state");
    }

    return bRet;
}

bool HSMSHost::onDeselectReq(char* pBuf, int iBufLen)
{
    onHSMSErrr("deselect.req is received, should not be used in HSMS-SS");
    return false;
}

bool HSMSHost::onDeselectRsp(char* pBuf, int iBufLen)
{
    onHSMSErrr("deselect.rsp is received, should not be used in HSMS-SS");
    return false;
}

void* HSMSHost::thConnect(void* pvParam)
{
    HSMSHost* pThis = (HSMSHost*)pvParam;
    assert(pThis != NULL);
    try
    {
        pThis->connect();
    }
    catch(std::exception& e)
    {
        pThis->onHSMSErrr(e.what());
    }
    catch(...)
    {
        pThis->onHSMSErrr("Unknown error in thConnect()");
    }

    return NULL;
}

void* HSMSHost::thLinktest(void* pvParam)
{
    HSMSHost* pThis = (HSMSHost*)pvParam;
    assert(pThis != NULL);
    try
    {
        pThis->linktest();
    }
    catch(std::exception& e)
    {
        pThis->onHSMSErrr(e.what());
    }
    catch(...)
    {
        pThis->onHSMSErrr("Unknown error in thLinktest()");
    }

    return NULL;
}

void HSMSHost::connect()
{
    while (true)
    {
        sockaddr_in equipAddr = {0};

        //initialize the address structure of equipment to which 
        //connection will be performed
        SockHelper::setInetAddr(equipAddr, AF_INET, m_prm.m_nPortID,
            m_prm.m_szEquipInetAddr);

        //create a TCP/IP socket
        m_iSock = SockHelper::create(AF_PF_INET, SOCK_STREAM, 0);

        DBG_HSMS_PROTO(
            onHSMSInfo("trying to connect to remote entity...");
        );
       
        //setting up buffer sizes
        int iOptVal = (int)(m_prm.m_nMaxMsgSize * m_prm.m_nMaxMsgCount);
        SockHelper::setOpt(m_iSock, SOL_SOCKET, SO_SNDBUF, 
            (const char*)&iOptVal, sizeof(iOptVal));

        SockHelper::setOpt(m_iSock, SOL_SOCKET, SO_RCVBUF, 
            (const char*)&iOptVal, sizeof(iOptVal));
        
        if(::connect(m_iSock, (sockaddr*)&equipAddr, 
            sizeof(equipAddr)) == 0)
        {
            m_bConnected = true;

            DBG_HSMS_PROTO(
                onHSMSInfo("connection succeed");
            );
            setHSMSState(HSMS_NOT_SELECTED);

		    if(sendSelectReq() == SEND_OK)
            {
                DBG_HSMS_PROTO(
                    onHSMSInfo("select.req is sent");
                );
                
                //we will loop here until
                //equipment is disconnected or an error is occurred
                accept();
            }
            else
            {
                onHSMSErrr("select.rsp send failed");
            }
            setHSMSState(HSMS_NOT_CONNECTED);
        }
        else
        {
            shutdown(m_iSock, 2);
            SockHelper::close(m_iSock);
            
            DBG_HSMS_PROTO(
                onHSMSInfo("connection failed");
            );
        }       
        
        
        //wait T5 seconds until next attempt to connect
        //or break the loop if done is signaled
        if(waitForExit(m_prm.m_nT5 * 1000))
        {
            break;
        }
    }
}

void HSMSHost::accept()
{
    fd_set fdRD;
    int iRet;
    SOCKET nMaxFD;

    while(true)
    {
        nMaxFD = 0;

        //set file descriptor sets
        FD_ZERO(&fdRD);
        
        FD_SET(m_iLBSock, &fdRD);
        nMaxFD = MAX(nMaxFD, m_iLBSock);
        
        FD_SET(m_iSock, &fdRD);
        nMaxFD = MAX(nMaxFD, m_iSock);
        
         //wait until something interesting occurs on sockets
        iRet = m_pNetTimerPool->select((int)nMaxFD + 1, &fdRD, NULL, NULL);

        if(iRet == -1 && errno == EINTR)
        {
            //interrupted, continue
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
                            onHSMSInfo("equipment is disconnected!");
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

void HSMSHost::linktest()
{
    while (true)
    {
        if(getHSMSState() == HSMS_SELECTED)
        {
            //wait CA seconds until next attempt to connect
            //or break the loop if done is signaled
            if(waitForExit(m_prm.m_nCA * 1000))
            {
                break;
            }
            
            if(getHSMSState() == HSMS_SELECTED)
            {
                if(sendLinktestReq() == SEND_OK)
                {
                    DBG_HSMS_PROTO(
                        onHSMSInfo("linktest.req is sent");
                    );
                }
                else
                {
                    onHSMSErrr("linktest.req send failed");
                    setHSMSState(HSMS_NOT_CONNECTED);
                }
            }
        }
        else
        {
            //wait until the state becomes selected to start the 
            //periodic linktest procedure
            if(waitForExit(1000))
            {
                break;
            }
        }
    }
}
