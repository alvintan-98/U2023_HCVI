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
#include "HostAPI.h"
#include "HSMSDevice.h"

using namespace cgem;
using namespace amcl::mt;

const int HSMS_HDR_SIZE = 14;

HDrv::HDrv() 
    : m_pHSMS(NULL)
    , m_bInitialized(false)
    , m_bQuit(false)
    , m_pPoolSMsgSec(NULL)
    , m_pPoolSMsgPrm(NULL)
    , m_pPoolHSMSBuf(NULL)
    , m_bReceived (false)
    , m_bLinkDisabled(false)
{
}

HDrv::~HDrv(void)
{
    done();
}

void HDrv::checkInit() throw (CGEMErr)
{
    MutexRecLock lockInit(m_mutInit);
    if(!m_bInitialized)
    {
        throw CGEMErr("HSMS host driver is not initialized");
    }    
}

void HDrv::init(const HostCfgItem& hostCfg) throw (CGEMErr)
{
    if(m_bInitialized)
    {
        throw CGEMErr("HSMS driver is already initialized");
    }  

    /**
    * Initialize HSMS host device parameters.
    */
    CHSMSDevice::INIT_DATA_PARAMS idp;

    idp.device_type             = CHSMSDevice::DEVICE_HOST;
    idp.ID                      = hostCfg.getId();
    idp.Port                    = hostCfg.getNetPort();
    idp.init_data_buf_size      = hostCfg.getSECSMsgBufferSize();
    idp.init_data_vector_size   = hostCfg.getSECSMsgBufferCount();
    idp.T3                      = hostCfg.getT3Value();
    idp.host_data.T5            = hostCfg.getT5Value();
    idp.host_data.T6            = hostCfg.getT6Value();
    idp.host_data.CA            = hostCfg.getCAValue();

    strcpy(idp.host_data.szServerAddr, hostCfg.getNetAddress());
    const char* pszDesc = hostCfg.getDesc().c_str();

    try
    {

        unsigned long ulBufCount =hostCfg.getSECSMsgBufferCount();
        /**
        * Create a pool of SMMsg for received primaries.
        */
        m_pPoolSMsgPrm = new MemPoolFixed<SMsg>(ulBufCount);

        /**
        * Create a pool of SMMsg.
        */
        m_pPoolSMsgSec = new MemPoolFixed<SMsg>(ulBufCount);

        /**
        * Create a pool of HSMS buffers.
        */
        m_pPoolHSMSBuf = new MemPoolFixed<HSMSBuf>(ulBufCount);

        /**
        * Create a HSMS device.
        */
        m_pHSMS = new CHSMSDevice(idp, this);

        //Set the HSMSDevice spool ON. This allows to 
        //call GetMsgBack function by HSMSDevice, when it is 
        //inpossible to send the message.
        m_pHSMS->SetSpool(TRUE);
    }
    catch(CHSMSDevice::CDataInitMemoryAllocException)
    {
        cleanup();

        std::string sErrDesc;
        format(sErrDesc, "HSMS driver '%s' memory allocation error", 
            pszDesc);

        throw CGEMErr(sErrDesc);
    }
    catch(CHSMSDevice::CPortListeningException)
    {
        cleanup();

        std::string sErrDesc;
        format(sErrDesc, "HSMS driver '%s' TCP/IP port listening error", 
            pszDesc);

        throw CGEMErr(sErrDesc);
    }
    catch(...)
    {
        cleanup();

        std::string sErrDesc;
        format(sErrDesc, "HSMS driver '%s' unknown error", pszDesc);

        throw CGEMErr(sErrDesc);
    }

    m_bInitialized = true;
    m_bQuit = false;
}

void HDrv::done()
{
    MutexRecLock lockInit(m_mutInit);
    if(m_bInitialized)
    {
        cleanup();
        m_bInitialized = false;
    }

    MutexLock lockDisp(m_mutDispMsg);
    m_bQuit = true;
    m_evtDispMsg.signal();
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

void HDrv::cleanup()
{
    if(m_pHSMS)
    {
        delete m_pHSMS;
        m_pHSMS = NULL;
    }

    if(m_pPoolSMsgPrm)
    {
        delete m_pPoolSMsgPrm;
        m_pPoolSMsgPrm = NULL;
    }

    if(m_pPoolSMsgSec)
    {
        delete m_pPoolSMsgSec;
        m_pPoolSMsgSec = NULL;
    }

    if(m_pPoolHSMSBuf)
    {
        delete m_pPoolHSMSBuf;
        m_pPoolHSMSBuf = NULL;
    }
}

bool HDrv::Dispatch(char* pMsgBuffer, unsigned int uiMsgBufferSize)
{
    //Tracer tr(m_mutTrace, "Dispatch");
    bool bRet = false;
    try
    {
        CSECSMsg msg((SECS_BYTE*)pMsgBuffer, uiMsgBufferSize);
        if((msg.GetFunction() & 1) == 0)
        {
            //Tracer tr(m_mutTrace, "Dispatch for secondary msg");
            //secondary message
            MutexRecLock lockTicketSec(m_mutTicketSec);
            MapTicketSMsg::iterator iter = m_mapTicketSec.find(msg.GetTicket());
            if (iter == m_mapTicketSec.end())
            {
                //not expected (appropriate primary has not been sent)
                return false;
            }

            SMsg* pSMsg = (*iter).second;
            fillSMsg(pSMsg, msg);

            pSMsg->m_err = (msg.GetFunction() != 0) ? SMSG_OK : SMSG_ABORTED;
            
            if(pSMsg->m_err == SMSG_ABORTED)
            {
                dropPrimarySent(pSMsg->m_T);
            }

            bRet = true;
        }
        else
        {
            //Tracer tr(m_mutTrace, "Dispatch for primary msg");
            MutexLock lockDisp(m_mutDispMsg);

            //primary message
            MutexRecLock lockTicketPrm(m_mutTicketPrm);
        
            SMsg* pSMsg = m_pPoolSMsgPrm->alloc();
            fillSMsg(pSMsg, msg);
        
            pSMsg->m_err = SMSG_WAIT_PROCESS;

            m_lstPrm.push_back(pSMsg);
        
            //if an error S9 message is received we will
            //process it internally and then pass it to the user
            if(pSMsg->m_S == 9)
            {
                SECS_B buf[10] = {0};
                SECS_COUNT nCount = msg.GetDataItemFirstValue(SEMI_B, buf);    

                unsigned int uiTicket = buf[9] + 
                    (buf[8]<<8) + (buf[7]<<16) + (buf[6]<<24);

                MutexRecLock lockTicketSec(m_mutTicketSec);
                MapTicketSMsg::iterator iter = m_mapTicketSec.find(uiTicket);
                if (iter != m_mapTicketSec.end())
                {
                    SMsg* pSMsgSec = (*iter).second;
                    pSMsgSec->m_err = SMSG_ABORTED;
                    bRet = true;    
                }
            }
            
            m_bReceived = true;
            m_evtDispMsg.signal();

            bRet = true;
        }
    }
    catch (SECSError::SECS_error& SErr) 
    {
        std::string sErr;
        format(sErr, "Dispatch failed, wrong SECSII: %s", 
            SErr.ExDescription());
        onError("HDrv", sErr.c_str());
    }
	catch (CGEMErr& GErr) 
	{
		std::string sErr;
		format(sErr, "Dispatch failed: %s", GErr.what());
		onError("HDrv", sErr.c_str());
	}
    catch (...) 
    {
        onError("HDrv", "Unknown error in dispatch function");
    }

    return bRet;
}

void HDrv::fillSMsg(SMsg* pSMsg, const CSECSMsg& msg)
{
    memset(pSMsg, 0, sizeof(SMsg));

    pSMsg->m_S = msg.GetStream();
    pSMsg->m_F = msg.GetFunction();
    pSMsg->m_W = msg.GetWBit();
    pSMsg->m_T = msg.GetTicket();
    pSMsg->m_pBuf = msg.GetTextBuffer();
    pSMsg->m_BufSize = msg.GetTextLength();
}

void HDrv::ErrorNotify(eHSMSERRORS error,
                       unsigned int uiTicket)
{

    MapTicketSMsg::iterator iter;
    MutexRecLock lockTicketSec(m_mutTicketSec);
    SMsg* pSMsg = NULL;
    
    if(uiTicket != 0)
    {
        iter = m_mapTicketSec.find(uiTicket);
        if (iter != m_mapTicketSec.end())
        {
            pSMsg = (*iter).second;
        }
        /*
        else
        {
            onError("HDrv", "ErrorNotify can not find an appropriate ticket");
        }
        */
    }

    if (error == SCE && pSMsg)
    {
        pSMsg->m_err = SMSG_SOCK_ERR;
        eSMsgErr ret = dropPrimary(uiTicket);
        if(ret != SMSG_OK)
        {
            onError("HDrv", "Drop failed after socket common error");
        }
    }    
    else if (error == REPTO && pSMsg)
    {
        pSMsg->m_err = SMSG_T3;
        eSMsgErr ret = dropPrimary(uiTicket);
        if(ret != SMSG_OK)
        {
            onError("HDrv", "Drop failed after T3 timeout");
        }
    }    
}

void HDrv::MsgDeliveryNotify(unsigned int nTicket,
                             char Stream, 
                             char Function, 
                             const char* msg)
{
    if((Function & 1) == 0)
    {
        //Tracer tr(m_mutTrace, "MsgDeliveryNotify for secondary");
        if(nTicket != 0)
        {
            MutexRecLock lockHSMSBuf(m_mutHSMSBuf);
            MapHSMSBuf::iterator iter = m_mapHSMSBuf.find(nTicket);
            if (iter != m_mapHSMSBuf.end())
            {
                HSMSBuf* pBuf = (*iter).second;

                returnMsgBuffer(pBuf->m_pBuf, pBuf->m_uiBufSize);
                m_pPoolHSMSBuf->free(pBuf);
                m_mapHSMSBuf.erase(iter);
            }
            else
            {
                onError("HDrv", "Ticket is not found after delivery");
            }
        }
        //amargary 22 June, 2006
        
        //The line below causes later attempt to release an incorrect 
        //ticket in HSMS.
        //returnMsgBuffer(nTicket);
    }
}

void HDrv::TicketNotify(unsigned int uiTicket, int iSyn)
{
    //this function is called only for primary messages 
    //with W bit set
    
}

void HDrv::TicketNotifyEx(char* pBuf, unsigned int nBufSize, 
                          unsigned int nBytesSend, unsigned int nTicket, 
                          int bSynch)
{
    if(pBuf[7] & 1)
    {
        //primary
        MutexRecLock lockTicketSec(m_mutTicketSec);
        //Tracer tr(m_mutTrace, "TicketNotifyEx for primary");

        if(pBuf[6] & 0x80)
        {
            //W bit is set
            SMsg* pSMsg = m_pPoolSMsgSec->alloc();
            memset(pSMsg, 0, sizeof(SMsg));
            
            pSMsg->m_S = pBuf[6] & 0x79;
            pSMsg->m_F = pBuf[7];
            pSMsg->m_W = pBuf[6] & 0x80;
            
            pSMsg->m_err = SMSG_POLLING;
        
            m_mapTicketSec.insert(MapTicketSMsg::value_type(nTicket, pSMsg));
        }
    }
    else
    {
        //secondary
        MutexRecLock lockHSMSBuf(m_mutHSMSBuf);
        //Tracer tr(m_mutTrace, "TicketNotifyEx for secondary");

        HSMSBuf* pHSMSBuf = m_pPoolHSMSBuf->alloc();
        memset(pHSMSBuf, 0, sizeof(HSMSBuf));
        pHSMSBuf->m_pBuf = pBuf;
        pHSMSBuf->m_uiBufSize = nBufSize;
        
        m_mapHSMSBuf.insert(MapHSMSBuf::value_type(nTicket, pHSMSBuf));
    }
}

void HDrv::MsgProcessError(eGEMERRORS error, char* pBuf)
{

}

bool HDrv::GetMsgBack(char* ptr_send_data,
                      unsigned int uiBytesSend)
{
    bool bRet = true;
    return bRet;
}

bool HDrv::isSendAllowed(const SMsg& sMsg) throw (CGEMErr)
{
    return (m_pHSMS != NULL && m_pHSMS->GetState() == SELECTED);
}

bool HDrv::getMsgBuffer(char*& pBuf, unsigned int& uiBufSize, 
                        unsigned int uiNeededSize)
{
    //Tracer tr(m_mutTrace, "getMsgBuffer");
    if (m_pHSMS != NULL)
    {   
        pBuf = m_pHSMS->GetNextFreeMsgBuf(&uiBufSize, uiNeededSize);
        memset(pBuf, 0, HSMS_HDR_SIZE);

        return true;
    }
           
    return false;
}

bool HDrv::returnMsgBuffer(char*& pBuf, unsigned int uiBufSize)
{
    //Tracer tr(m_mutTrace, "returnMsgBuffer buffer");
 
    if(m_pHSMS != NULL)
    {
        m_pHSMS->GetVectorItemBack(pBuf, uiBufSize);
        pBuf = NULL;

        return true;
    }

    return false;
}

bool HDrv::returnMsgBuffer(unsigned int uiTicket)
{
    //Tracer tr(m_mutTrace, "returnMsgBuffer ticket");

    if(m_pHSMS != NULL)
    {
        return (m_pHSMS->DropTicket(uiTicket) != 0);
    }
    return false;
}

eSMsgErr HDrv::sendSECSMsg(const SMsg& sMsg, unsigned int& uiTicket) 
throw (CGEMErr)
{
    //Tracer tr(m_mutTrace, "sendSECSMsg");
    checkInit();

    if(!isSendAllowed(sMsg))   
    {
        return SMSG_NO_CONN;
    }

    char* pHSMSBuf = NULL;
    unsigned int uiHSMSBufSize = 0;
    
    //get the send buffer from HSMS
    if(!getMsgBuffer(pHSMSBuf, uiHSMSBufSize, 
        sMsg.m_BufSize + HSMS_HDR_SIZE))
    {
        return SMSG_NO_BUFF;
    }
    if(uiHSMSBufSize < sMsg.m_BufSize + HSMS_HDR_SIZE)
    {
        return SMSG_NO_BUFF;
    }

    try
    {
        //verify if message is correct
        CSECSMsg msg(sMsg.m_S, sMsg.m_F, sMsg.m_W,
            (unsigned char*)pHSMSBuf, uiHSMSBufSize);
        msg.SetTicket(sMsg.m_T);

        CDataItem data(sMsg.m_pBuf, sMsg.m_BufSize);
        msg.AddDataItem(&data);

        //send prepared message, note that msg already contains
        //correct HSMS header.

        if(m_pHSMS->SendSECSMessage((char*)msg.GetBuffer(), 
            msg.GetLength(), msg.GetBufferMaxLength(), &uiTicket, TRUE))
        {
            return SMSG_OK;
        }
        else
        {
            returnMsgBuffer(pHSMSBuf, uiHSMSBufSize);
        }
    }
    catch(SECSError::SECS_size_error)
    {
        returnMsgBuffer(pHSMSBuf, uiHSMSBufSize);
    }

    return SMSG_ERR;
}


eSMsgErr HDrv::pollSecondary(unsigned int uiTicket, SMsg& sMsg) 
throw (CGEMErr)
{
    //Tracer tr(m_mutTrace, "pollSecondary");

    MapTicketSMsg::iterator iter;
    {
        MutexRecLock lockTicketSec(m_mutTicketSec);
        iter = m_mapTicketSec.find(uiTicket);
        if (iter == m_mapTicketSec.end())
        {
            return SMSG_WRONG_TICKET;
        }
    }
    
    eSMsgErr ret = SMSG_ERR;

    SMsg* pSMsg = (*iter).second;
    while (true)
    {
        {
            MutexRecLock lockTicketSec(m_mutTicketSec);
            if(pSMsg->m_err != SMSG_POLLING)
            {
                sMsg = *pSMsg;
                ret = pSMsg->m_err;
                break;
            }
        }
        Thread::sleep(1);
    }

    return ret;
}

eSMsgErr HDrv::dropPrimary(unsigned int uiTicket) 
throw (CGEMErr)
{
    //Tracer tr(m_mutTrace, "dropPrimary");
    MutexRecLock lockTicketSec(m_mutTicketSec);
    MapTicketSMsg::iterator iter = m_mapTicketSec.find(uiTicket);
    if (iter == m_mapTicketSec.end())
    {
        return SMSG_WRONG_TICKET;
    }
    
    m_pPoolSMsgSec->free((*iter).second);
    m_mapTicketSec.erase(iter);

    return SMSG_OK;
}

eSMsgErr HDrv::dropPrimarySent(unsigned int uiTicket) 
throw (CGEMErr)
{
    MutexRecLock lockTicketSec(m_mutTicketSec);
    //Tracer tr(m_mutTrace, "dropPrimarySent");

    MapTicketSMsg::iterator iter = m_mapTicketSec.find(uiTicket);
    if (iter == m_mapTicketSec.end())
    {
        return SMSG_WRONG_TICKET;
    }

    SMsg* pMsg = (*iter).second;
    if((pMsg->m_F & 1) == 0 &&
        pMsg->m_W == 0)
    {
        if(!returnMsgBuffer(uiTicket))
        {
            return SMSG_WRONG_BUFFER;   
        }
    }
    
    m_pPoolSMsgSec->free((*iter).second);
    m_mapTicketSec.erase(iter);
    
    return SMSG_OK;
}   

eSMsgErr HDrv::dropPrimaryRecv(unsigned int uiTicket) 
throw (CGEMErr)
{
    MutexRecLock lockTicketPrm(m_mutTicketPrm);
    //Tracer tr(m_mutTrace, "dropPrimaryRecv");

    std::list<SMsg*>::iterator iter;
    for(iter = m_lstPrm.begin(); iter != m_lstPrm.end(); ++iter)
    {
        SMsg* pSMsg = (*iter);
        if(pSMsg->m_T == uiTicket)
        {
            m_pPoolSMsgPrm->free(pSMsg);
            m_lstPrm.erase(iter);
            if(pSMsg->m_W == 0)
            {
                if(returnMsgBuffer(uiTicket))
                {
                    return SMSG_OK;
                }
            }
            return SMSG_OK;
        }
    }
    return SMSG_WRONG_TICKET;
}

eSMsgErr HDrv::waitPrimary(std::list<SMsg*>& lstMsg)
{
    MutexLock lockDisp(m_mutDispMsg);
    //Tracer tr(m_mutTrace, "waitPrimary");

    while(!m_bReceived && !m_bQuit)
    {
        m_evtDispMsg.wait(m_mutDispMsg);
    }
    if(m_bReceived)
    {
        MutexRecLock lockTicketPrm(m_mutTicketPrm);
        lstMsg.assign(m_lstPrm.begin(), m_lstPrm.end());
        m_bReceived = false;
        return SMSG_OK;
    }
    return SMSG_NO_CONN;
}