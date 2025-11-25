//-----------------------------------------------------------------------------
//
//  Workfile:       HostDrvMgr.cpp
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia 2004
//
//  Version:        1.0
//
//  Date:           31/3/2004
//
//  Author:         Armen Margaryan
//
//  Description:    HostDrvMgr class manages HSMS driver configured as 'host'
//					and allows to send and receive SECS and SML messages. Do not 
//                  use this class directly in user applications, use HostCntl
//                  class instead of this class.
//
//-----------------------------------------------------------------------------
//
//  Modification history:
//
//  Date:           31/3/2004
//  Author:         Armen Margaryan
//  Comment:        Initial submission
//
//-----------------------------------------------------------------------------
//
//  Modification history:
//
//  Date:           12/11/2012
//  Author:         Hakob Nalbandyan
//  Comment:        Updated logSendReceiveMsg() to support SML log out also
//                  In sendMsgAndWait(), Dispatch(), msgProcess() functions
//                  changed logSendReceiveMsg() calls.
//
//-----------------------------------------------------------------------------

#include "HostDrvMgr.h"
#include <assert.h>

HostDrvMgr::HostDrvMgr()
{
    m_pCfg          = NULL;
    m_pDrv          = NULL;
    m_pThreadMgr    = NULL;
    m_pLog          = NULL;
    m_pvData        = NULL;
    m_iHandle       = WRONG_HANDLE; 
	
    m_pEstabComm    = NULL;
    m_pSendRecv     = NULL;
    m_pEventReport  = NULL;
    m_pAlarmReport  = NULL;
    m_pTerminalMsg  = NULL;
    m_pS9Error      = NULL;
    m_pUpdateUI     = NULL;
   
    m_szMDLN[0]     = '\0';
    m_szSOFTREV[0]  = '\0';

    m_bIsConnEstab  = false;
    m_bQuit         = false;
    m_bRun          = false;
}

HostDrvMgr::~HostDrvMgr()
{
    if (m_bRun)
    {
        done();
    }
}

void HostDrvMgr::init(SysCfgItem* pSysCfg, HostCfgItem* pCfg, Logger* pLog) 
{
    m_pLog = pLog;
	
	m_idp.device_type = CHSMSDevice::DEVICE_HOST;
    strcpy(m_idp.host_data.szServerAddr, 
        pCfg->getNetAddress());

    m_pCfg = pCfg;
    m_pSysCfg = pSysCfg;

    m_idp.ID                      = pCfg->getId();
    m_idp.Port                    = pCfg->getNetPort();
    m_idp.init_data_buf_size      = pCfg->getSECSMsgBufferSize();
    m_idp.init_data_vector_size   = pCfg->getSECSMsgBufferCount();
    m_idp.T3                      = pCfg->getT3Value();
    m_idp.host_data.T5            = pCfg->getT5Value();
    m_idp.host_data.T6            = pCfg->getT6Value();
    m_idp.host_data.CA            = pCfg->getCAValue();
        
    sprintf(m_szDesc, "%s:%s", pCfg->getNetAddress(), 
        pCfg->getNetPortStr());

	m_pThreadMgr = NULL;
}

void HostDrvMgr::run() 
{
    if (!m_bRun)
    {
        try
        {
            //m_pThreadMgr = new ThreadMgr(m_pSysCfg->getMaxThreadCount(), 
		    //    m_pSysCfg->getGarbageCollectorStatus());

            m_pThreadMgr = new ThreadMgr();
    
            m_pDrv = new CHSMSDevice(m_idp, this);

            //Set the spool on. This allows to 
            //call GetMsgBack function by HSMS driver, when it is 
            //inpossible to send the message
            m_pDrv->SetSpool(TRUE);

            m_bRun = true;
        }
        catch(...)
        {
            if (m_pThreadMgr)
            {
                delete m_pThreadMgr;
            }
            if (m_pDrv)
            {
                delete m_pDrv;
            }
            throw;
        }
    }
}

void HostDrvMgr::done()
{
    m_bQuit = true;
	m_bIsConnEstab = false;
    
	if (m_pEstabComm)
	{
		m_pEstabComm->notify(m_iHandle, m_bIsConnEstab, m_szMDLN, m_szSOFTREV);
	}

	terminateAllWaitingSends();

	if(m_pDrv)
    {
		delete m_pDrv;
		m_pDrv = NULL;
    }

    if(m_pThreadMgr)
    {
        delete m_pThreadMgr;
		m_pThreadMgr = NULL;
    }

    m_bRun = false;
}

void HostDrvMgr::logSendReceiveMsg(const ASMsg::Hdr& hdr, bool bIsReceived, bool bIsSync,
								   const char* pszDescription)
{
	char szSF[9]={0};

	sprintf(szSF, "S%uF%u", hdr.S, hdr.F);

    if ((hdr.F & 1) == 0)
    {
        //secondary message
        m_pLog->add(DiagL02, m_szDesc, "%s %8s   (%u) %s %s", 
            bIsReceived ? "  <--" : "  -->", 
            szSF, hdr.T, bIsSync ? "" : "", 
            pszDescription ? pszDescription:"");
    }
    else
    {
        //primary message
        m_pLog->add(DiagL02, m_szDesc, "%s %8s %s (%u) %s %s", 
            bIsReceived ? "  <--" : "  -->", 
            szSF, hdr.W ? "W" : "", hdr.T, bIsSync ? "" : "", 
            pszDescription ? pszDescription:"");
    } 
}


void HostDrvMgr::logSendReceiveMsg(CSECSMsg secsMsg, bool bIsReceived, bool bIsSync,
								   const char *pszDescription)
{
	ASMsg msg;

	msg.hdr.S = secsMsg.GetStream();
	msg.hdr.F = secsMsg.GetFunction();
	msg.hdr.W = secsMsg.GetWBit();
	msg.hdr.T = secsMsg.GetTicket();

	try
    {
        secsMsg.FillDataItem(&msg.data);
    }
    catch(SECSError::no_data_item &)
    {
		//this is not an error, because SECS message can
        //contain only a header, like <S1F1 W>
    }

	char szSF[9]={0};

	sprintf(szSF, "S%uF%u", msg.hdr.S, msg.hdr.F);

    if ((msg.hdr.F & 1) == 0)
    {
        //secondary message
        m_pLog->add(DiagL02, m_szDesc, "%s %8s   (%u) %s %s", 
            bIsReceived ? "  <--" : "  -->", 
            szSF, msg.hdr.T, bIsSync ? "" : "", 
            pszDescription ? pszDescription:"");
    }
    else
    {
        //primary message
        m_pLog->add(DiagL02, m_szDesc, "%s %8s %s (%u) %s %s", 
            bIsReceived ? "  <--" : "  -->", 
            szSF, msg.hdr.W ? "W" : "", msg.hdr.T, bIsSync ? "" : "", 
            pszDescription ? pszDescription:"");
    } 

	CSMLMsg smlMsg(&secsMsg);
	std::string smlMsgBuff = smlMsg.GetSMLMessage();
	smlMsgBuff += "\n";
	m_pLog->addSML(DiagL02, smlMsgBuff);
}
void HostDrvMgr::logMsgError(const ASMsg::Hdr& hdr, const char* pszDescription)
{
	char szSF[9]={0};
	sprintf(szSF, "S%uF%u", hdr.S, hdr.F);

    if ((hdr.F & 1) == 0)
    {
        //secondary message
        m_pLog->add(OtherError, m_szDesc, "%8s   (%u) %s", 
            szSF, hdr.T, pszDescription ? pszDescription:"");
    }
    else
    {
        //primary message
        m_pLog->add(OtherError, m_szDesc, "%8s %s (%u) %s", 
            szSF, hdr.W ? "W" : "", hdr.T, pszDescription ? pszDescription:"");
    } 
}

bool HostDrvMgr::Dispatch(char* pMsgBuffer, uint32 uiMsgBufferSize)
{
    bool bRet = false;
    try
    {
		CSECSMsg msg((SECS_BYTE*)pMsgBuffer, uiMsgBufferSize);
		        
        if (m_bQuit)
        {
			m_pLog->add(DiagL04, m_szDesc, "Received a message while exiting");
        }
		
		ASMsg::Hdr hdr;
		hdr.S = msg.GetStream();
		hdr.F = msg.GetFunction();
		hdr.W = msg.GetWBit();
		hdr.T = msg.GetTicket();
        
        if (m_pSendRecv)
		{
            CSMLMsg smlMsg(&msg);
			m_pSendRecv->notify(m_iHandle, false, smlMsg.GetSMLMessage());
		}        

        bool bIsDispatchable = false;
        // we are going to determine if this message is expected,
        // and if it is expected, we are going to process it.

        if ((hdr.F & 1) != 0)
        {
            //primary messages are always dispatchable
            bIsDispatchable = true;
            logSendReceiveMsg(msg, true, false);
        }
        else
        {
            //secondary messages can be processed in corresponding primary message
            //send functions (synchro method) or asynchronously, if 
            //corresponding primary message was send asynchronously
            dmRetCode ret = dispatchSecondary(msg);
            switch (ret)
            {
                case DispSync:
                {
                    logSendReceiveMsg(msg, true, true);
					bRet = true;
                }
                break;
                case DispSyncErr:
                {
                    logMsgError(hdr, "unable to signal arrival");
                }
                break;
                case DispAsync:
                {
                    logSendReceiveMsg(msg, true, false);
                    bIsDispatchable = true;
                }
                break;
                case DispAsyncErr:
                {
                    logMsgError(hdr, "async process error");
                }
                case DispUnexpected:
                {
                    logMsgError(hdr, "unexpected");
                }
                break;
                case DispFailed:
                {
                    logMsgError(hdr, "failed");
                }
                break;
                case DispUnknownErr:
                {
                    logMsgError(hdr, "unknown error");
                }
                break;
            }
        }
        if (bIsDispatchable)
        {
            //all primary messages are dispatchable
            uint32 uiStreamFunc = getStreamFunction(hdr.S, hdr.F);

            //Locating the necessary Process Function
            MapPFunc::iterator iter = m_mapPFunc.find(uiStreamFunc);
            if (iter != m_mapPFunc.end())
            {
                //Message handler function is found
                PFunc item = (*iter).second;
                ProcessFunction pFunc = item.pFunc;
                bool bIsSync = item.bIsSync;

				//warning, this will be deleted in called msgProcess function,
				//see below
                AsyncProcessMsg* pAsyncPMsg = new AsyncProcessMsg;
				if (pAsyncPMsg)
				{
					pAsyncPMsg->pEquipMgr = this;
					pAsyncPMsg->pFunc = pFunc;
					pAsyncPMsg->pMsgBuffer = pMsgBuffer;
					pAsyncPMsg->uiMsgBufferSize = uiMsgBufferSize;

					if (bIsSync)
					{
                    
						//The message handler registered as a 'sync' handler,
						//which means, that dispatch will be blocked until the message
						//processing is finished
						msgProcess(pAsyncPMsg);
						bRet = true;
					}
					else
					{
						//The message handler registered as a 'async' handler,
						//which means, that dispatch will NOT be blocked until the message
						//processing is finished
						try
						{
							m_pThreadMgr->BeginThread(Type02, msgProcess, pAsyncPMsg);
							bRet = true;
						}
						catch(SyncError::SyncError &)
						{
							m_pLog->add(SysError, m_szDesc, "Can not create" \
								" message processing thread");
							delete pAsyncPMsg;
						}
					}
				}
				else
				{
					m_pLog->add(SysError, m_szDesc, "Can not allocate memory" \
						" for message processing struct");
				}


            }
            else
            {

				//because we are not going to send reply message, we need
				//to release the buffer
				returnMsgBufferBack(msg.GetTicket());
                logMsgError(hdr, "no msg handler defined");
            }
        }
    }
    catch (SECSError::SECS_error &) 
    {
        m_pLog->add(OtherError, m_szDesc, "Dispatch failed, incorrect message received");
    }
    catch (...) 
    {
        m_pLog->add(SysError, m_szDesc, "Unknown error occured in dispatch function");
    }

    return bRet;
}

bool HostDrvMgr::returnMsgBufferBack(uint32 uiTicket)
{
	BOOL bRet = FALSE;

	if (getHSMSDrv() != NULL)
	{
		bRet = getHSMSDrv()->DropTicket(uiTicket);
		if (!bRet)
		{
			m_pLog->add(DiagL01, m_szDesc, "Unable to call DropTicket, HSMS error");	
		}
	}
	else
	{
		m_pLog->add(Warning, m_szDesc, "Unable to call DropTicket," \
			" driver terminating");	
	}	
	return (bRet ? true : false);
}

bool HostDrvMgr::returnMsgBufferBack(char* pMsgBuffer, uint32 uiMsgBufferSize)
{
	bool bRet = false;

	//we are going to return the buffer to driver
	if (getHSMSDrv() != NULL)
	{
		getHSMSDrv()->GetVectorItemBack(pMsgBuffer, uiMsgBufferSize);
		bRet = true;
	}
	else
	{
		m_pLog->add(Warning, m_szDesc, "Unable to call GetVectorItemBack,"\
			" driver terminating");		
	}
	return bRet;
}

dmRetCode HostDrvMgr::dispatchSecondary(CSECSMsg& msg)
{
    dmRetCode ret = DispUnknownErr;
    
    //we are going to determine if received message is expected
    //which means we have corresponding ticket in our m_mapTicket map
    
    MapTicket::iterator iter = m_mapTicket.find(msg.GetTicket());
    if (iter != m_mapTicket.end())
    {
        MsgParam* pMsgParam = (*iter).second;

        //NEED2REVIEW : pMsgParam is not allocated if the message 
        //was sent asynchronously and == NULL

        /*
        if (pMsgParam)
        {
            if (pMsgParam->isSentSyn())
            {
                //the corresponding primary message was sent synchronously
                pMsgParam->setMsgBuffer((char*)msg.GetBuffer());
                pMsgParam->setMsgBufferLen(msg.GetBufferMaxLength());
                pMsgParam->signalMsgArrival();
                ret = DispSync;
            }
            else
            {
				// we received secondary message, which was sent 
				// asynchronously and need only to remove its ticket
				// from the map and process it standard way
				m_mutexTicket.lock();
				m_mapTicket.erase(iter);
				m_mutexTicket.unlock();
                ret = DispAsync;
            }
        }
        else
        {
            m_mutexTicket.lock();
			m_mapTicket.erase(iter);
			m_mutexTicket.unlock();
            ret = DispAsyncErr;
        }
        */

        if (pMsgParam)
        {
            //the corresponding primary message was sent synchronously
            pMsgParam->setMsgBuffer((char*)msg.GetBuffer());
            pMsgParam->setMsgBufferLen(msg.GetBufferMaxLength());
            pMsgParam->signalMsgArrival();
            ret = DispSync;
        }
        else
        {
			// we received secondary message, which was sent 
			// asynchronously and need only to remove its ticket
			// from the map and process it standard way
			m_mutexTicket.lock();
			m_mapTicket.erase(iter);
			m_mutexTicket.unlock();
            ret = DispAsync;
        }

    }
    else
    {
        ret = DispUnexpected;
    }

    return ret;
}

void HostDrvMgr::ErrorNotify(eHSMSERRORS error, uint32 uiTicket)
{
    if (error == SIC || error == SEP)
    {
		if (getHSMSDrv() != NULL)
		{						
			if (m_bIsConnEstab)
			{
				m_bIsConnEstab = false;
				if (m_pEstabComm)
				{
					m_pEstabComm->notify(m_iHandle, m_bIsConnEstab, 
                        m_szMDLN, m_szSOFTREV);
                    
				}

				terminateAllWaitingSends();
			}
		}
    }
    else if (error == REPTO)
    {
        m_pLog->add(Warning, m_szDesc, "HSMS reply timeout exceeds, ticket %u", 
			uiTicket);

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
			m_pLog->add(PrgError, m_szDesc, "Can not find ticket %u after timeout", 
				uiTicket);
		}
    }
	else if (error == SCE)
	{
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
				m_pLog->add(PrgError, m_szDesc, "Can not find ticket %u after SCE", 
					uiTicket);
			}
		}
	}
}

void HostDrvMgr::terminateAllWaitingSends()
{
    MapTicket::iterator iter;

    for (iter = m_mapTicket.begin(); iter != m_mapTicket.end(); iter++)
	{
		MsgParam* pMsgParam = NULL;
		pMsgParam = (*iter).second;

        if (pMsgParam)
		{
			pMsgParam->signalTerminate();
			delete pMsgParam;
		}
	}
    m_mapTicket.erase(m_mapTicket.begin(), m_mapTicket.end());
}

void HostDrvMgr::MsgDeliveryNotify(unsigned int nTicket, 
								   char Stream,
								   char Function, 
								   const char* msg)
{
	if (Stream == 1 && Function == 14)
	{
		if (!m_bIsConnEstab)
		{
			m_bIsConnEstab = true;
			if (m_pEstabComm)
			{
                // we need to wait a little, just to be sure that
                // equipment processed the reply and communications 
                // are established
                Thread::sleep(500);
				m_pEstabComm->notify(m_iHandle, m_bIsConnEstab, 
                    m_szMDLN, m_szSOFTREV);
			}
		}
	}
}

void HostDrvMgr::TicketNotify(uint32 uiTicket, int iSyn)
{
    //this function is called only for primary messages 
    //with W bit set

	m_mutexTicket.lock();

	MsgParam* pMsgParam = NULL;
	if (iSyn)
	{   
		//we create MsgParam only for "synchro" messages
		pMsgParam = new MsgParam(uiTicket);
	}

	PairTicket pairTicket (uiTicket, pMsgParam);
	std::pair<MapTicket::iterator, bool> p1 = m_mapTicket.insert(pairTicket);

	if (!p1.second)
	{
		m_pLog->add(PrgError, m_szDesc, "Unable to store message (%u) in tickets map", 
			uiTicket);
	}

	m_mutexTicket.unlock();
}

void HostDrvMgr::TicketNotifyEx(char* pBuf, unsigned int nBufSize, 
        unsigned int nBytesSend, unsigned int nTicket, int bSynch)
{

}

void HostDrvMgr::MsgProcessError(eGEMERRORS error, char* pBuf)
{

}

bool HostDrvMgr::GetMsgBack(char* ptr_send_data, uint32 nBytesSend)
{
    //this function is called by HSMS driver, when it is not in the
    //SELECTED state, but controlling software trying to send a message
    //or there was already messages in the driver queue to send and the driver 
    //was switched off from SELECTED state

    SECS_BYTE S = CSECSMsg::GetStream((SECS_BYTE*)ptr_send_data);
    SECS_BYTE F = CSECSMsg::GetFunction((SECS_BYTE*)ptr_send_data);
        
    m_pLog->add(DiagL01, m_szDesc,
         "S%uF%u returned back, HSMS is not SELECTED", S, F);
            
    //we are going to return the buffer to driver
	returnMsgBufferBack(ptr_send_data, nBytesSend);
    return false;
}

smError HostDrvMgr::sendSMLMsg(const std::string& sendMsg, 
                               std::string& recvMsg, ASMsg* recvMsgDI)
{
    smError ret = SendOk;

    //m_mutSenderLocker.lock();

	const char* pszMsg = sendMsg.c_str();

	ASMsg::Hdr hdr;

	try
	{
		hdr.S = CSMLMsg::GetStream(pszMsg);
		hdr.F = CSMLMsg::GetFunction(pszMsg);
		hdr.W = CSMLMsg::GetWBit(pszMsg);
		
		ret = isSendAllowed(hdr);
	}
	catch (SECSError::SML_error &)
	{
		ret = EncodingErr;
	}
   
    if (ret != SendOk)
    {
        //Send not allowed
        //m_mutSenderLocker.unlock();
        return ret;
    }
    else
    {
        bool bExceptionThrown = false;

        SECS_BYTE* pMsgBuffer = NULL;
        uint32 uiMsgBufferSize = 0;
        
        ret = getSendMsgBuffer(&pMsgBuffer, &uiMsgBufferSize);

        if (ret != SendOk)
        {
            //Buffer allocation error or there are no more buffers to
            //send SECS messages
            //m_mutSenderLocker.unlock();
            return ret;
        }
        else
        {
            BOOL bIsSent = 0;
            uint32 uiTicket = 0;

			//WARNING: This object will be allocated in
            //sendMsgAndWait function (if reply is required)
            //so we need to delete it after the sendMsgAndWait
            //call. This is because we need to create a CSECSMsg
            //object before we call a function sendMsgAndWait 
            //but there is no appropriate constructor for CSECSMsg.

            CSECSMsg* psecsMsgRecv = NULL;
            try
            {
                CSMLMsg smlMsgSend(sendMsg.c_str(), pMsgBuffer, uiMsgBufferSize);
                
                CSECSMsg* psecsMsgSend = smlMsgSend.GetSECSMessage();
               
                
                ret = sendMsgAndWait(*psecsMsgSend, &psecsMsgRecv, &bIsSent, &uiTicket);
                if (ret != SendOk)
                {
                    if (ret == SendErr)
                    {
                        returnMsgBufferBack((char*)pMsgBuffer, uiMsgBufferSize);
                    }
                    //m_mutSenderLocker.unlock();
                    return ret;
                }
                else
                {
                    try
                    {
                        if (psecsMsgRecv)
                        {
                            CSMLMsg smlMsgRecv(psecsMsgRecv);
                            recvMsg = smlMsgRecv.GetSMLMessage();

                            if (recvMsgDI)
                            {
                                recvMsgDI->hdr.S = psecsMsgRecv->GetStream();
                                recvMsgDI->hdr.F = psecsMsgRecv->GetFunction();
                                recvMsgDI->hdr.W = psecsMsgRecv->GetWBit();

                                if(recvMsgDI->hdr.F != 0)
                                {
                                    psecsMsgRecv->FillDataItem(&recvMsgDI->data);
                                }
                                else
                                {
                                    ret = SendAborted;
                                }
                            }
                            

							if (isS1F14Received(psecsMsgRecv))
							{
								if (!m_bIsConnEstab)
								{
									m_bIsConnEstab = true;
									if (m_pEstabComm)
									{
										m_pEstabComm->notify(m_iHandle, m_bIsConnEstab, 
                                            m_szMDLN, m_szSOFTREV);
									}
								}
							}
                        }
                        else
                        {
                            //W bit is not send, no reply available, 
                            //we don't need to process reply
                        }
                    }
                    catch (...) 
                    {
                        ret = DecodingErr;
                    }

                    if (psecsMsgRecv)
                    {
                        //we drop the ticket only if message arrived within 
                        //timeout, otherwise HSMS driver will drop the ticket itself
					    returnMsgBufferBack(uiTicket);
                    }

                }
                if (psecsMsgRecv)
                {
                    delete psecsMsgRecv;
                }

            }

            catch(SECSError::SECS_size_error &)
            {
                m_pLog->add(Warning, m_szDesc, "Message buffer size is" \
                    " at most %u bytes, adjust if needed", uiMsgBufferSize);

                bExceptionThrown = true;
            }
            catch(...)
            {
                bExceptionThrown = true;
            }

            if (bExceptionThrown)
            {
                //if we can not send the message, we need to 
                //tell about it HSMS driver
                if (bIsSent)
                {
					returnMsgBufferBack(uiTicket);
                    ret = EncodingErr;
                }
                else
                {
					returnMsgBufferBack((char*)pMsgBuffer, 
						uiMsgBufferSize);
                    ret = SendErr;
                }

                if (psecsMsgRecv)
                {
                    delete psecsMsgRecv;
                }
            }
        }
    }

    //m_mutSenderLocker.unlock();
    return ret;
}

smError HostDrvMgr::sendSECSMsg(const ASMsg& sendMsg, ASMsg& recvMsg)
{
    smError ret = SendOk;
    
    //m_mutSenderLocker.lock();

    ret = isSendAllowed(sendMsg.hdr);

    if (ret != SendOk)
    {
        //Send not allowed
        //m_mutSenderLocker.unlock();
        return ret;
    }
    else
    {
        bool bExceptionThrown = false;
        SECS_BYTE* pMsgBuffer = NULL;
        uint32 uiMsgBufferSize = 0;
        
        ret = getSendMsgBuffer(&pMsgBuffer, &uiMsgBufferSize);

        if (ret != SendOk)
        {
            //Buffer allocation error or there are no more buffers to
            //send SECS messages
            //m_mutSenderLocker.unlock();
            return ret;
        }
        else
        {
            BOOL bIsSent = 0;
            uint32 uiTicket = 0;
            try
            {
                CSECSMsg secsMsgSend(sendMsg.hdr.S, sendMsg.hdr.F, 
                    sendMsg.hdr.W, pMsgBuffer, uiMsgBufferSize);
                
                secsMsgSend.AddDataItem(&sendMsg.data);
                                
                //WARNING: This object will be allocated in
                //sendMsgAndWait function (if reply is required)
                //so we need to delete it after the sendMsgAndWait
                //call. This is because we need to create a CSECSMsg
                //object before we call a function sendMsgAndWait 
                //but there is no appropriate constructor for CSECSMsg.


                CSECSMsg* psecsMsgRecv = NULL;

                
                ret = sendMsgAndWait(secsMsgSend, &psecsMsgRecv, &bIsSent, &uiTicket);
                                
                if (ret != SendOk)
                {
                    if (ret == SendErr)
                    {
                        returnMsgBufferBack((char*)pMsgBuffer, uiMsgBufferSize);
                    }
                    //m_mutSenderLocker.unlock();
                    return ret;
                }
                else
                {
                    try
                    {
                        if (psecsMsgRecv)
                        {
                            recvMsg.hdr.S = psecsMsgRecv->GetStream();
                            recvMsg.hdr.F = psecsMsgRecv->GetFunction();
                            recvMsg.hdr.W = psecsMsgRecv->GetWBit();

                            if(recvMsg.hdr.F != 0)
                            {
                                psecsMsgRecv->FillDataItem(&recvMsg.data);
                            
							    if (isS1F14Received(recvMsg))
							    {
                                    if (!m_bIsConnEstab)
								    {
								        m_bIsConnEstab = true;
								        if (m_pEstabComm)
								        {
									        m_pEstabComm->notify(m_iHandle, m_bIsConnEstab, 
                                                m_szMDLN, m_szSOFTREV);
								        }
                                    }
							    }
                            }
                            else
                            {
                                ret = SendAborted;
                            }
                        }
                        else
                        {
                            //W bit is not send, no reply available, 
                            //we don't need to process reply
                        }
                    }
                    catch (SECSError::SECS_error &) 
                    {
                        ret = DecodingErr;
                    }

                    if (psecsMsgRecv)
                    {
                        //we drop the ticket only if message arrived within 
                        //timeout, otherwise HSMS driver will drop the ticket itself
					    returnMsgBufferBack(uiTicket);
                    }
                }
                if (psecsMsgRecv)
                {
                    delete psecsMsgRecv;
                }

            }
            catch(SECSError::SECS_size_error &)
            {
                m_pLog->add(Warning, m_szDesc, "Message buffer size is" \
                    " at most %u bytes, adjust if needed", uiMsgBufferSize);

                bExceptionThrown = true;
            }
            catch(...)
            {
                bExceptionThrown = true;
            }

            if (bExceptionThrown)
            {
                //if we can not send the message, we need to 
                //tell about it HSMS driver
                if (bIsSent)
                {
					returnMsgBufferBack(uiTicket);
                    ret = EncodingErr;
                }
                else
                {
					returnMsgBufferBack((char*)pMsgBuffer, 
						uiMsgBufferSize);
                    ret = SendErr;
                }
            }
        }
    }

    //m_mutSenderLocker.unlock();
    
    return ret;
}

bool HostDrvMgr::processS1F13(CDataItem& di)
{
    bool bRet = false;
    
    try
    {

        SECS_COUNT nCount = di.GetNextValue(SEMI_L, NULL);
        if (nCount == 2)
        {
            if (di.GetNextCount() <= 6)
            {
                nCount = di.GetNextValue(SEMI_A,m_szMDLN);
                m_szMDLN[nCount] = '\0';
            
                if (di.GetNextCount() <= 6)
                {
                    nCount = di.GetNextValue(SEMI_A,m_szSOFTREV);
                    m_szSOFTREV[nCount] = '\0';
                    bRet = true;
                }
                else
                {
                    m_pLog->add(Warning, m_szDesc, "Wrong SOFTREV received");     
                }
            }
            else
            {
                m_pLog->add(Warning, m_szDesc, "Wrong MDLN received"); 
            }
        }
        else
        {
            m_pLog->add(Warning, m_szDesc, "Wrong S1F14 received"); 
        }
    }
    catch (SECSError::SECS_error &) 
    {
        ;//wrong message
    }

    return bRet;
}

bool HostDrvMgr::processS1F14(CDataItem& di)
{
    bool bRet = false;

    try
    {
        SECS_COUNT nCount = di.GetFirstValue(SEMI_L, NULL);    
	    if (nCount == 2)
	    {
		    SECS_B COMMACK;
		    eSEMISecsType  type = di.GetNextDataType();
		    di.GetNextValue(type, &COMMACK);
		    if (COMMACK == 0)
		    {
                //set MDLN and SoftRev if connect request received
                bRet = processS1F13(di);
    	    }
            else
            {
                m_pLog->add(Warning, m_szDesc, "COMMACK is not 0"); 
            }
	    }
        else
        {
            m_pLog->add(Warning, m_szDesc, "Wrong S1F14 received"); 
        }
    }
    catch(SECSError::SECS_error &)
    {
        ;//wrong message
    }
    
    return bRet;
}

bool HostDrvMgr::isS1F14Received(ASMsg& recvMsg)

{
	bool bRet= false;

	if (recvMsg.hdr.S == 1 && recvMsg.hdr.F == 14)
	{
		bRet = processS1F14(recvMsg.data);
	}
	return bRet;
}

bool HostDrvMgr::isS1F14Received(CSECSMsg* pRecvMsg)
{
	bool bRet= false;
  
	if (pRecvMsg->GetStream() == 1 && pRecvMsg->GetFunction() == 14)
	{
        CDataItem DataItem;
        pRecvMsg->FillDataItem(&DataItem);
		bRet = processS1F14(DataItem);
	}
	return bRet;	
}

smError HostDrvMgr::isSendAllowed(const ASMsg::Hdr& hdr)
{
    smError ret = SendOk;

	if (getHSMSDrv() != NULL)
	{
		if(getHSMSDrv()->GetState() != SELECTED)
		{
			ret = SendFailed;
		}
	}

	if (ret == SendOk)
	{
		if (!isConnectionEstablished())
		{
			if (hdr.S == 1 && hdr.F == 13)
			{
				
			}
			else
			{
				ret = SendFailedNoGemConnection;
			}
		}
	}

    return ret;
}

smError HostDrvMgr::sendMsgAndWait(CSECSMsg& secsMsgSend, 
                                   CSECSMsg** ppsecsMsgRecv,
                                   BOOL* pbIsSent,
                                   uint32* puiTicket)
{
    smError ret = SendErr;

	ASMsg::Hdr hdr;
	hdr.S = secsMsgSend.GetStream();
	hdr.F = secsMsgSend.GetFunction();
	hdr.W = secsMsgSend.GetWBit();
	hdr.T = secsMsgSend.GetTicket();

	*pbIsSent = FALSE;
    //sending SECS message
	if (getHSMSDrv() != NULL)
	{
        
        //CSECSMsg msgCopy = secsMsgSend;
		
        *pbIsSent = getHSMSDrv()->SendSECSMessage((char*)secsMsgSend.GetBuffer(), 
			secsMsgSend.GetLength(), secsMsgSend.GetBufferMaxLength(), 
			puiTicket, TRUE);
        
        if (*pbIsSent && *puiTicket)
        {
            if (m_pSendRecv)
		    {
                //Logger::dbgAdd(NULL, "before");
                //CSMLMsg smlMsg(&msgCopy);
                //Logger::dbgAdd(NULL, "after");
                
			    //m_pSendRecv->notify(m_iHandle, true, smlMsg.GetSMLMessage());
		    }            
        }
        else
        {
            *pbIsSent = FALSE;   
        }
	}
	else
	{
		m_pLog->add(Warning, m_szDesc, "Unable to call SendSECSMessage," \
			" driver terminating");
	}

    if (*pbIsSent)
    {

		hdr.T = *puiTicket;
        secsMsgSend.SetTicket(*puiTicket);
        logSendReceiveMsg(secsMsgSend, false, true);
    }
    else
    {
        logMsgError(hdr, "HSMS send unsuccessful");
        ret = SendErr;
    }
    
    if (*pbIsSent)
    {
        if (hdr.W)
        {
            // We are going to wait until secondary message arrives 
            
            //Locating the necessary item
            MapTicket::iterator iter = m_mapTicket.find(*puiTicket);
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
                    uint32 uiBufLen = pMsgParam->getMsgBufferLen();

                    *ppsecsMsgRecv = new CSECSMsg(pBuf, uiBufLen);

                    if (*ppsecsMsgRecv)
                    {
                        ret = SendOk;
                    }
                    else
                    {
                        ret = SendReplyAllocErr;
                    }
                }
                else if (retWait == WaitTimeout)
                {
                    ret = SendTimeout;
                }
                else 
                {
                    ret = SendFailedTerm;
                }

				if (ret == SendOk)
				{
					m_mutexTicket.lock();
					
					m_mapTicket.erase(iter);
					delete pMsgParam;

					m_mutexTicket.unlock();
				}
				
            }
            else
            {
                m_pLog->add(PrgError, m_szDesc, 
                    "Ticket (%u) not found in map", *puiTicket);
                
                ret = UnexpectedTicket;
            }
        }
        else
        {
            //we will not receive reply, so we need to return the used 
            //buffer to the driver
            //returnMsgBufferBack(*puiTicket);
            //this is not an error
            ret = SendOk;
        }
    }
    
    return ret;
}


smError HostDrvMgr::getSendMsgBuffer(SECS_BYTE** ppMsgBuffer, uint32* puiMsgBufferSize, 
                                     uint32 uiNeededSize)
{
    smError ret = SendOk;
	*ppMsgBuffer = NULL;

    try
    {
		if (getHSMSDrv() != NULL)
		{
			*ppMsgBuffer = (SECS_BYTE*)m_pDrv->GetNextFreeMsgBuf(puiMsgBufferSize, 
				uiNeededSize);
		}
		else
		{
			m_pLog->add(Warning, m_szDesc, "Unable to call GetNextFreeMsgBuf," \
				" driver terminating");	
		}
       
        if (*ppMsgBuffer == NULL)
        {
            ret = NoMoreBuffers;
        }
		else
		{
			memset(*ppMsgBuffer, 0, *puiMsgBufferSize);
		}
    }
    catch(...)
    {
        ret = AllocErr;
    }

    return ret;
}

int HostDrvMgr::msgProcess(void* pvParam, Event* pEvent)
{
    AsyncProcessMsg* pAPM = (AsyncProcessMsg*)pvParam;
	assert(pAPM);

    char* pMsgBuffer = pAPM->pMsgBuffer;
    uint32 uiMsgBufferSize = pAPM->uiMsgBufferSize;
    ProcessFunction pFunc = pAPM->pFunc;
    HostDrvMgr* pMgr =  pAPM->pEquipMgr;
    
    //do not permit to receive a message in the primary 
    //message handler
    //pMgr->m_mutSenderLocker.lock();
    //pMgr->m_pLog->add(PrgError, pMgr->m_szDesc, "LOCK"); 

    CSECSMsg msg((SECS_BYTE*)pMsgBuffer, uiMsgBufferSize);    
    
    ASMsg msgIn;
    msgIn.hdr.S = msg.GetStream();
    msgIn.hdr.F = msg.GetFunction();
    msgIn.hdr.W = msg.GetWBit();
	msgIn.hdr.T = msg.GetTicket();
    
    try
    {
        msg.FillDataItem(&msgIn.data);
    }
    catch(SECSError::no_data_item &)
    {
		//this is not an error, because SECS message can
        //contain only a header, like <S1F1 W>
    }

    void* pNotifyClass = NULL;
    if (msgIn.hdr.S == 1 && msgIn.hdr.F == 13)
    {
        if (!pMgr->processS1F13(msgIn.data))
        {
            pMgr->m_pLog->add(Warning, pMgr->m_szDesc, "Wrong S1F13 received"); 
        }
        else
        {
            //unfortunately, passing of EstabComm notification object
            //to the process function has no meaning, because receiving of S1F13 does not mean
            //that communication already established(We need to send S1F14 reply and only
            //when it is received by equipment, we can suppose that communications are 
            //established. So this notification is done by HostDrvMgr itself and not by
            //user process function
            pNotifyClass = NULL;
        }
    }   
    else if (msgIn.hdr.S == 5 && msgIn.hdr.F == 1)
    {
        pNotifyClass = pMgr->m_pAlarmReport;
    }
    else if (msgIn.hdr.S == 6 && (msgIn.hdr.F == 11 || msgIn.hdr.F == 13))
    {
        pNotifyClass = pMgr->m_pEventReport;
    }
    else if (msgIn.hdr.S == 9)
    {
        pNotifyClass = pMgr->m_pS9Error;
    }
    else if (msgIn.hdr.S == 10 && msgIn.hdr.F == 1)
    {
        pNotifyClass = pMgr->m_pTerminalMsg;
    }
    else
    {
        pNotifyClass = NULL;
    }   
    
    

    ASMsg msgOut;

	//executing an actual message handler
    //NOTE: even if message handler produces reply, but 
    //reply is not requested, we will not send the reply
    bool bRet = false;
    try
    {
		msgOut.hdr = msgIn.hdr;
		msgOut.hdr.F = msgIn.hdr.F + 1;
		msgOut.hdr.W = 0;

        bRet = pFunc(pMgr->m_iHandle, msgIn, msgOut, pNotifyClass);
    }
    catch (SECSError::SECS_error &) 
    {
        pMgr->logMsgError(msgIn.hdr, "wrong message");   
    }


    if(bRet)
    {
        if (msgIn.hdr.W)
        {
			//primary message requires reply
            //we are going to prepare reply and send it
						
            msg.PrepareResponseBuffer();
            msg.AddDataItem(&msgOut.data);

            uint32 nTicket = 0;
			if (pMgr->getHSMSDrv() != NULL)
			{
                CSECSMsg msgCopy = msg;

				BOOL bIsSent = pMgr->getHSMSDrv()->SendSECSMessage((char*)msg.GetBuffer(), 
						msg.GetLength(), msg.GetBufferMaxLength(), &nTicket);

				if (bIsSent)
				{
					pMgr->logSendReceiveMsg(msgCopy, false, false);
                    if (pMgr->m_pSendRecv)
		            {
                        CSMLMsg smlMsg(&msgCopy);
			            
                        pMgr->m_pSendRecv->notify(pMgr->m_iHandle, true, 
                            smlMsg.GetSMLMessage());
		            }  
				}
				else
				{
					//if send is failed, driver will call
					//GetMsgBack function and we will return the buffer 
					//to the driver there
					pMgr->logMsgError(msgOut.hdr, "HSMS send failed");
				}
			}
			else
			{
				pMgr->m_pLog->add(Warning, pMgr->m_szDesc, 
                    "Unable to call SendSECSMessage, driver terminating");	
			}
        }
        else
        {
			//We received a primary message which doesn't 
			//required reply
			pMgr->returnMsgBufferBack(msg.GetTicket());
        }
    }
    else
    {
		//because we are not going to send reply message, we need
		//to release the buffer
		pMgr->returnMsgBufferBack(msg.GetTicket());
		pMgr->logMsgError(msgIn.hdr, "handler returned err");
    }

    delete pAPM;

    //pMgr->m_mutSenderLocker.unlock();
    //pMgr->m_pLog->add(PrgError, pMgr->m_szDesc, "UNLOCK"); 
    return 0;
}

bool HostDrvMgr::addMsgHandler(SECS_BYTE S, SECS_BYTE F, ProcessFunction pFunc, 
                             bool bProcessSync)
{
    bool bRet = true;
    m_mutexPFunc.lock();
    
    uint32 uiStreamFunc = getStreamFunction(S, F);

    PFunc item;
    item.bIsSync = bProcessSync;
    item.pFunc = pFunc;
    
    PairPFunc pairPFunc (uiStreamFunc, item);
    
    std::pair<MapPFunc::iterator, bool> p1 = m_mapPFunc.insert(pairPFunc);
    if (!p1.second)
    {
        m_pLog->add(PrgError, m_szDesc, 
            "Unable to store S%uF%u message handler", S, F);
        
        bRet = false;
    }
  
    m_mutexPFunc.unlock();

    return bRet;
}

bool HostDrvMgr::runSendAsync(PTH_START ThreadFunction, void* pvParam)
{
    bool bRet = false;
    
    if (m_bQuit)
    {
        return bRet;
    }

    try
    {
        m_pThreadMgr->BeginThread(Type01, ThreadFunction, pvParam);
        bRet = true;
    }
    catch(SyncError::ThreadCreationError &)
    {
        m_pLog->add(SysError, m_szDesc, 
            "Unable to create SendAsync thread");
    }
    catch(SyncError::EventCreationError &)
    {
        m_pLog->add(SysError, m_szDesc, 
            "Unable to create SendAsync thread(event)");
    }
    catch(...)
    {
        m_pLog->add(SysError, m_szDesc, 
            "Unknown error while creating SendAsync thread");
    }
    
    return bRet;
}

const char* HostDrvMgr::getSendErrorDesc(smError err)
{
    if (err == SendOk)
        return "send successful";
    else if (err == SendAborted)
        return "send aborted";
    else if (err == SendFailed)
        return "HSMS is not SELECTED";
    else if (err == SendFailedSecondary)
        return "sending secondary message";
    else if (err == SendFailedTerm)
        return "app exiting";
	else if (err == SendFailedNoGemConnection)
		return "no GEM conn. estab.";
    else if (err == SendTimeout)
    	return "timeout exceeds";
    else if (err == AllocErr)
        return "HSMS buffer allocation error";
    else if (err == NoMoreBuffers)
        return "no more HSMS buffers";
    else if(err == EncodingErr)
        return "SECS2 encoding error";
    else if(err == DecodingErr)
        return "SECS2 decoding error";
    else if(err == SendReplyAllocErr)
        return "reply message allocating error";
    else if(err == SendErr)
        return "SECS2 send error";
    else if(err == UnexpectedTicket)
        return "unexpected ticket";
    else
        return "unknown error";
}

CHSMSDevice* HostDrvMgr::getHSMSDrv()
{
	CHSMSDevice* pDrv = NULL;
	if (!m_bQuit)
	{
		pDrv = m_pDrv;
	}

	return pDrv;
}

void HostDrvMgr::validityCheck(HostDrvMgr* pMgr, char* pBuf, uint32 uiBufferSize)
{
#ifdef WIN32
    //Ensure that the memory got allocated correctly
    _CrtIsMemoryBlock((const void *)pBuf, uiBufferSize, NULL, NULL, NULL);
    
    //Test for read/write accessibility
    if (!_CrtIsValidPointer((const void *)pBuf, uiBufferSize, TRUE))
    {
        pMgr->m_pLog->add(SysError, pMgr->m_szDesc, 
            "buffer 0x%x has read only access", pBuf);
    }
#endif
}


