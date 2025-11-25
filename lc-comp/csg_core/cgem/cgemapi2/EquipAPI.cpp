//-----------------------------------------------------------------------------
//
//  Workfile:       EquipAPI.cpp
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        8/6/2005 (dd/mm/yyyy)
//
//  Author:         Armen Margaryan
//
//  Description:    HSMS equipment API.
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           25/1/2006
//  Author:         Armen Margaryan
//  Comment:        sendSECSMsgWOCheck corrected to report F0 receive status
//                  as aborted (SM_ABORTED) send.
//
//  Date:           8/6/2005
//  Author:         Armen Margaryan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------

#include "EquipAPI.h"
#include "CfgEquip.h"

#include "SMEstabComm.h"
#include "SMControl.h"
#include "SMSpool.h"
#include "TableMgr.h"

#include "HSMSDevice.h"
#include "VarMatTime.h"
#include "FileCatalog.h"

#include <sys/timeb.h>
#include <time.h>

//support for opendir/readdir functions, 
//needed to read directory content
#ifndef WIN32
#include <sys/types.h>
#include <sys/stat.h>
#include <dirent.h>
#endif

using namespace amcl::mt;

using namespace cgem;

bool makeDirIfMissing(const std::string& whichDir);

EquipAPI::EquipAPI()
    : m_pCfg(NULL)
    , m_pVarMatTime(NULL)
    , m_pVarMatSTTime(NULL)
    , m_pSMEstabComm(NULL)
    , m_pSMControl(NULL)
    , m_pSMSpool(NULL)
    , m_pTableMgr(NULL)
    , m_bExit(false)
    , m_bPrmMsgRecv(false)
    , m_bSecMsgRecv(false)
    , m_bSchedNotifyParam(false)
    , m_pthDispPrmMsg(NULL)
    , m_pthDispSecMsg(NULL)
    , m_pthSchedNotifyParam(NULL)
    , m_bDiag(true)
    , m_logVerb(cgLV_00)
    , m_pPPCatalog(NULL)
    , m_pHSMS(NULL)
    , m_bBlCESend(false)
{
}

EquipAPI::~EquipAPI(void)
{
    
}

void EquipAPI::init(const char* pszCfgFileName, const char* pszEquipLibName, 
                    const char* pszRTPath)
{
    try
    {
        //initialize database
        m_pCfg = new CfgEquip(pszCfgFileName, pszRTPath, this);

        //initialize Table Manager
        m_pTableMgr = new TableMgr(pszRTPath);

        std::list<CfgItemTB*>::const_iterator iterTB;
        const std::list<CfgItemTB*>& lstTB = m_pCfg->getTables();

        for(iterTB = lstTB.begin(); iterTB != lstTB.end(); ++iterTB)
        {
            CfgItemTB* pTB = (*iterTB);
            m_pTableMgr->createTable(pTB->getType().c_str(), 
                                     pTB->getId().c_str(),
                                     pTB->getAttrs(),
                                     pTB->getCols(),
                                     pTB->getRows(),
                                     true);
        }
        
        m_pVarMatTime = new VarMatTime;
        m_pCfg->setVarMaterialization("GemDateTime", m_pVarMatTime);

        m_pVarMatSTTime = new VarMatSTTime;
        m_pCfg->setVarMaterialization("GemTime", m_pVarMatSTTime);

        initCommonVars();

        //initialize PP catalog
        std::string sPPCatalogName;

        makeDirIfMissing(std::string(pszRTPath) + std::string("equipPP"));

        format(sPPCatalogName, "%s/equipPP/!pp.nvm", pszRTPath);
        m_pPPCatalog = new FileCatalog(sPPCatalogName);
        m_pPPCatalog->compact();
              
        const CfgItemHSMS* pCfgItemHSMS = m_pCfg->getCfgItemHSMS();

        CHSMSDevice::INIT_DATA_PARAMS idp;
        idp.device_type = CHSMSDevice::DEVICE_EQUIPMENT;

        idp.ID = pCfgItemHSMS->getId();
        idp.Port = pCfgItemHSMS->getNetPort();
        idp.init_data_buf_size = pCfgItemHSMS->getMsgBufferSize();
        idp.init_data_vector_size = pCfgItemHSMS->getMsgBufferCount();
        idp.T3 = pCfgItemHSMS->getT3();
        idp.equipment_data.T7 = pCfgItemHSMS->getT7();

        //set description
        format(m_sDesc,"%u:%u", pCfgItemHSMS->getId(), 
            pCfgItemHSMS->getNetPort());

        m_pthDispPrmMsg = new Thread(thDispPrmMsg, this);
        m_pthDispSecMsg = new Thread(thDispSecMsg, this);

        if (m_bDiag)
        {
            std::string sHSMSParams;
            format(sHSMSParams, "Activating TCP/IP port: %d, "
                " Device ID: %d", idp.Port, idp.ID);
            onDiag("EAPI", sHSMSParams.c_str());
        }

        initEquipLib(pszEquipLibName, pszRTPath);

        //starting the HSMS driver
        m_pHSMS = new CHSMSDevice(idp, this);

        //initialize EstabComm State Machine
        m_pSMEstabComm = new SMEstabComm(this);
        initCommState();

        //initialize Spool State Machine
        m_pSMSpool = new SMSpool(this);

        //initialize Control State Machine
        m_pSMControl = new SMControl(this);

        m_pthSchedNotifyParam = new Thread(thSchedNotifyParam, this);
    }
    catch(SECSError::SECS_error& MErr)
    {
        done();
        throw CGEMErr(MErr.ExDescription());
    }
    catch(CHSMSDevice::CHSMSException)
    {
        done();
        throw CGEMErr("Unable to start HSMS!");
    }
    catch(CGEMErr&)
    {
        done();
        throw;
    }
    catch (SyncErr& SErr)
    {
        done();
        std::string sErrDesc;
        format(sErrDesc, "Error: %s!", SErr.what());
        throw CGEMErr(sErrDesc);
    }
    catch(...)
    {
        done();
        throw;
    }
}

eCGStateErr EquipAPI::enableLink() 
{
    m_pHSMS->EnableLink();
    return m_pSMEstabComm->enable();
}

eCGStateErr EquipAPI::disableLink() 
{
    m_pHSMS->DisableLink();
    terminateAllWaitingSends();

    return m_pSMEstabComm->disable();
}


eCGStateErr EquipAPI::setInitCommState(eCGCommState CommState)
{
    eCGStateErr ec = cgSE_NVMEror;
    try {
        m_pSMEstabComm->setInitCommState(CommState);
        ec = cgSE_OK;
    } catch (...) {}

    return ec;
}

eCGCommState EquipAPI::getInitCommState()
{
    return m_pSMEstabComm->getInitCommState();
}


eCGStateErr EquipAPI::setInitControlState(eCGControlState controlState)
{
    eCGStateErr ec = cgSE_NVMEror;
    
    try {
       m_pSMControl->setInitControlState(controlState); 
    } catch (...) {}

    return ec;
}

eCGControlState EquipAPI::getInitControlState()
{
    eCGControlState cs = cgCntlPowerOn;

    try {
       cs = m_pSMControl->getInitControlState(); 
    } catch (...) {}

    return cs;
}

eCGStateErr EquipAPI::goRemote() 
{
    return m_pSMControl->goRemote();
}

eCGStateErr EquipAPI::goLocal() 
{
    return m_pSMControl->goLocal();
}

eCGStateErr EquipAPI::goOffline() 
{   
    return m_pSMControl->goOffline();
}

eCGStateErr EquipAPI::goOnline() 
{
    return m_pSMControl->goOnline();
}

int EquipAPI::getHSMSState()
{
    return m_pHSMS->GetState();
}

eCGLinkState EquipAPI::getLinkState()
{
    return m_pSMEstabComm->getState();
}
eCGControlState EquipAPI::getControlState()
{
    return m_pSMControl->getState();
}

eCGSpoolState EquipAPI::getSpoolState()
{
    return m_pSMSpool->getSpoolState();
}

void EquipAPI::initCommState()
{
    //Set initial communications state
    if (m_pSMEstabComm->getInitCommState() == cgCommDisabled)
    {
        //because the default state is cgCommDisabled
        //disable link will return cgRejected, but we need to notify
        //user application that the link is disabled, 
        //so we force the notification from here.
        onLinkStateChange(cgLinkDisabled, cgLinkDisabled);
    }
    else
    {
        enableLink();
    }
}

void EquipAPI::initCommonVars()
{
    SECS_COUNT nLen;
    //initialize MDLN and SOFTREV
    nLen = m_pCfg->getVarValue("GemMDLN", m_szMDLN);
    m_szMDLN[nLen] = '\0';

    nLen = m_pCfg->getVarValue("GemSoftRev", m_szSOFTREV);
    m_szSOFTREV[nLen] = '\0';

    SECS_U1 nBlCE = 0;
    m_pCfg->getVarValue("BlockingCESend", &nBlCE);

    m_bBlCESend = (nBlCE == 1);
}

void EquipAPI::done()
{
    {
        //MutexLock lock(m_mutExit);
        m_bExit = true;
    }

    terminateAllWaitingSends();
    
    {
        MutexLock lock(m_mutDispMsg);
        //m_evtDispMsg.broadcast();
        m_evtDispPrmMsg.signal();
    }

    delete m_pthDispPrmMsg;
    m_pthDispPrmMsg = NULL;

    {
        MutexLock lock(m_mutDispMsg);
        //m_evtDispMsg.broadcast();
        m_evtDispSecMsg.signal();
    }

    delete m_pthDispSecMsg;
    m_pthDispSecMsg = NULL;
    
    {
        MutexLock lock(m_mutSchedNotifyParam);
        m_bSchedNotifyParam = true;
        m_evtSchedNotifyParam.signal();
    }
    delete m_pthSchedNotifyParam;
    m_pthSchedNotifyParam = NULL;

    delete m_pSMEstabComm;
    m_pSMEstabComm = NULL;
    
    delete m_pHSMS;
    m_pHSMS = NULL;
    
    delete m_pSMControl;
    m_pSMControl = NULL;

    delete m_pSMSpool;
    m_pSMSpool = NULL;

    delete m_pVarMatTime;
    m_pVarMatTime = NULL;

    delete m_pVarMatSTTime;
    m_pVarMatSTTime = NULL;

    delete m_pTableMgr;
    m_pTableMgr = NULL;

    delete m_pPPCatalog;
    m_pPPCatalog = NULL;
        
    //cfg should be deleted last, since other utility objects
    //may require to access some service of cfg.
    delete m_pCfg;
    m_pCfg = NULL;
}

bool EquipAPI::Dispatch(char* pMsgBuffer, unsigned int uiMsgBufferSize)
{
    bool bRet = false;

    try
    {
		//CSECSMsg::ValidityMsg((SECS_BYTE*)pMsgBuffer, uiMsgBufferSize);
		
        MutexLock lock(m_mutDispMsg);
        
        CSECSMsg* pMsg = new CSECSMsg((SECS_BYTE*)pMsgBuffer, 
            uiMsgBufferSize);

        if (m_bDiag && m_logVerb > cgLV_00)
        {
            logMsgDiag(pMsg, true, 
                pMsg->GetWBit() ? "primary received" : "reply received");
        }

        if((pMsg->GetFunction() & 1) == 1)
        {
            //primary functions are dispatched in separate thread
            m_lstDispPrmMsg.push_back(pMsg);
            m_bPrmMsgRecv = true;
            m_evtDispPrmMsg.signal();
        }
        else
        {
            //secondary functions are dispatched in separate thread
            m_lstDispSecMsg.push_back(pMsg);
            m_bSecMsgRecv = true;
            m_evtDispSecMsg.signal();
        }

        //m_evtDispMsg.broadcast();

        bRet = true;
    }
    catch (SyncErr& SErr) 
    {
        std::string sErrDesc;
        format(sErrDesc, "Dispatch failed: %s", SErr.what());
        onError("EAPI", sErrDesc.c_str());
    }
    catch (SECSError::SECS_error& MErr) 
    {
        std::string sErrDesc;
        format(sErrDesc, "Dispatch failed, incorrect"
            " message received, %s", MErr.ExDescription());
        onError("EAPI", sErrDesc.c_str());
    }

    return bRet;
}


void* EquipAPI::thSchedNotifyParam(void* pvParam)
{
    EquipAPI* pDrv = static_cast<EquipAPI*>(pvParam);
    assert (pDrv != NULL);

    pDrv->schedAllNotifyParam();

    return NULL;
}

void EquipAPI::schedAllNotifyParam()
{
    try
    {
        std::list<NotifyParam*> lstNotifyParam;
        
        while (true)
        {
            //MutexLock lock(m_mutExit);
            if(m_bExit)
            {
                return;
            }

            waitAndCopyNotifyParam(lstNotifyParam);

            //all events scheduled by noteEvent function
            //will be sent from here
            while (!lstNotifyParam.empty())
            {
                MutexLock lock(m_mutReceiverLocker);
                NotifyParam* pPrm = lstNotifyParam.front();

                if(pPrm->getType() == PT_CE)
                {
                    CollEventParam* pCollEvent = (CollEventParam*)pPrm;

                    SECS_B ACKC6 = 0;    
                    eSMStat ret = m_pCfg->sendEventReportMsg(!m_bBlCESend, 
                        pCollEvent, ACKC6);
                    
                    if(ret != SM_OK && 
                    ret != SM_SPOOLED &&
                    ret != SM_NOT_ALLOWED)
                    {
                        std::string sErrDesc;
                        format(sErrDesc, "setEvent() for CEID=%u: %s",
                            pCollEvent->m_nID, 
                            CGStatesDesc::getSMStatDesc(ret));
                        onError("EAPI", sErrDesc.c_str());   
                    }
                }
                else if(pPrm->getType() == PT_AL)
                {
                    AlarmParam* pAlarm = (AlarmParam*)pPrm;

                    eSMStat ret = m_pCfg->setAlarm(pAlarm->m_nID, 
                        pAlarm->m_bOn);
                    if(ret != SM_OK && ret != SM_SPOOLED)
                    {
                        std::string sErrDesc;
                        format(sErrDesc, "setAlarm() for ALID=%u: %s",
                            pAlarm->m_nID, CGStatesDesc::getSMStatDesc(ret));
                        onError("EAPI", sErrDesc.c_str());   
                    }
                }
                delete pPrm;
                lstNotifyParam.pop_front();   
            }
        }
    }
    catch (SyncErr& SErr) 
    {
        std::string sErrDesc;
        format(sErrDesc, "schedAllNotifyParam() failed: %s", SErr.what());
        onError("EAPI", sErrDesc.c_str());
    }
    catch (SECSError::SECS_error& MErr) 
    {
        std::string sErrDesc;
        format(sErrDesc, "schedAllNotifyParam() failed, %s", 
            MErr.ExDescription());
        onError("EAPI", sErrDesc.c_str());
    }
    catch (CGEMErr& GErr) 
    {
        std::string sErrDesc;
        format(sErrDesc, "schedAllNotifyParam() failed, %s", GErr.what());
        onError("EAPI", sErrDesc.c_str());
    }
}

void* EquipAPI::thDispPrmMsg(void* pvParam)
{
    EquipAPI* pDrv = static_cast<EquipAPI*>(pvParam);
    assert (pDrv != NULL);
    
    pDrv->dispatchPrm();

    return NULL;
}

void* EquipAPI::thDispSecMsg(void* pvParam)
{
    EquipAPI* pDrv = static_cast<EquipAPI*>(pvParam);
    assert (pDrv != NULL);

    pDrv->dispatchSec();

    return NULL;
}

void EquipAPI::dispatchPrm()
{
    try
    {
        std::list<CSECSMsg*> lstMsg;

        while (true)
        {
            //MutexLock lock(m_mutExit);
            if(m_bExit)
            {
                return;
            }
            waitAndCopyPrm(lstMsg);
            while (!lstMsg.empty())
            {
                CSECSMsg* pMsg = lstMsg.front();

                if (m_bDiag && m_logVerb > cgLV_01)
                {
                    logMsgDiag(pMsg, true, "primary dispatched");
                }

                dispatchMsg(pMsg);
                
                delete  pMsg;
                lstMsg.pop_front();   
            }
        }
    }
    catch (SyncErr& SErr) 
    {
        std::string sErrDesc;
        format(sErrDesc, "dispatchPrm() failed: %s", SErr.what());
        onError("EAPI", sErrDesc.c_str());
    }
    catch (SECSError::SECS_error& MErr) 
    {
        std::string sErrDesc;
        format(sErrDesc, "dispatchPrm() failed: %s", MErr.ExDescription());
        onError("EAPI", sErrDesc.c_str());
    }
    catch (CGEMErr& GErr)
    {
        std::string sErrDesc;
        format(sErrDesc, "dispatchPrm() failed: %s", GErr.what());
        onError("EAPI", sErrDesc.c_str());
    }   
}

void EquipAPI::dispatchSec()
{
    try
    {
        std::list<CSECSMsg*> lstMsg;
        
        while (true)
        {
            //MutexLock lock(m_mutExit);
            if(m_bExit)
            {
                return;
            }

            waitAndCopySec(lstMsg);
            while (!lstMsg.empty())
            {
                CSECSMsg* pMsg = lstMsg.front();

                if (m_bDiag && m_logVerb > cgLV_01)
                {
                    logMsgDiag(pMsg, true, "reply dispatched");
                }

                dispatchMsg(pMsg);

                delete  pMsg;
                lstMsg.pop_front();   
            }
        }
    }
    catch (SyncErr& SErr) 
    {
        std::string sErrDesc;
        format(sErrDesc, "dispatchSec() failed: %s", SErr.what());
        onError("EAPI", sErrDesc.c_str());
    }
    catch (SECSError::SECS_error& MErr) 
    {
        std::string sErrDesc;
        format(sErrDesc, "dispatchSec() failed: %s", MErr.ExDescription());
        onError("EAPI", sErrDesc.c_str());
    }
    catch (CGEMErr& GErr)
    {
        std::string sErrDesc;
        format(sErrDesc, "dispatchSec() failed: %s", GErr.what());
        onError("EAPI", sErrDesc.c_str());
    }   
}

void EquipAPI::waitAndCopyPrm(std::list<CSECSMsg*>& lstMsg)
{
    MutexLock lock(m_mutDispMsg);
    while (!m_bExit && !m_bPrmMsgRecv)
    {
        m_evtDispPrmMsg.wait(m_mutDispMsg);
    }
    if(m_bPrmMsgRecv)
    {
        if(!m_lstDispPrmMsg.empty())
        {
            //copy all messages from m_lstDispPrmMsg to
            //lstMsg. This will allow NOT to block the 
            //main Dispatch function while we process
            //all received messages.
            lstMsg.assign(m_lstDispPrmMsg.begin(), m_lstDispPrmMsg.end());
            m_lstDispPrmMsg.clear();
            m_bPrmMsgRecv = false;
        }
    }
}

void EquipAPI::waitAndCopySec(std::list<CSECSMsg*>& lstMsg)
{
    MutexLock lock(m_mutDispMsg);
    while (!m_bExit && !m_bSecMsgRecv)
    {
        m_evtDispSecMsg.wait(m_mutDispMsg);
    }
    if(m_bSecMsgRecv)
    {
        if(!m_lstDispSecMsg.empty())
        {
            //copy all messages from m_lstDispSecMsg to
            //lstMsg. This will allow NOT to block the 
            //main Dispatch function while we process
            //all received messages.
            lstMsg.assign(m_lstDispSecMsg.begin(), 
                m_lstDispSecMsg.end());
            m_lstDispSecMsg.clear();
            m_bSecMsgRecv = false;
        }
    }
}

void EquipAPI::waitAndCopyNotifyParam(std::list<NotifyParam*>& lstNotifyParam)
{
    MutexLock lock(m_mutSchedNotifyParam);
    while (!m_bExit && !m_bSchedNotifyParam)
    {
        m_evtSchedNotifyParam.wait(m_mutSchedNotifyParam);
    }
    if(m_bSchedNotifyParam)
    {
        if(!m_lstSchedNotifyParam.empty())
        {
            lstNotifyParam.assign(m_lstSchedNotifyParam.begin(), 
                m_lstSchedNotifyParam.end());
            m_lstSchedNotifyParam.clear();
            m_bSchedNotifyParam = false;
        }
    }
}

void EquipAPI::dispatchMsg(CSECSMsg* pMsg)
{
    ASMsg::HDR  hdr(pMsg->GetStream(),
                    pMsg->GetFunction(),
                    pMsg->GetWBit(),
                    pMsg->GetTicket());

    // we are going to determine if this message can be processed.
    if (m_pSMControl->isReceiveAllowed(hdr.S, hdr.F))
    {
        if (((hdr.S == 1) && (hdr.F == 2 || hdr.F == 13 || hdr.F == 14)) ||
            m_pSMEstabComm->getState() == cgLinkEnabledComm)
        {
            if ((hdr.F & 1) == 1)
            {
                MutexLock lock(m_mutReceiverLocker);
                dispatchMsgPrm(pMsg);
            }
            else
            {
                dispatchMsgSec(pMsg);   
            }
        }
        else
        {
            if (hdr.W && ((hdr.F & 1) == 1))
            {
                abortMsg(pMsg);
            }
        }
    }
    else
    {
        if (hdr.W && ((hdr.F & 1) == 1))
        {
            abortMsg(pMsg);
        }
    }
}

void EquipAPI::dispatchMsgPrm(CSECSMsg* pMsg)
{
    ASMsg msgInTmp(pMsg->GetStream(), 
                pMsg->GetFunction(), 
                pMsg->GetWBit(),
                pMsg->GetTicket());
    try
    {
        //warning: if later the content of
        //pMsg will be modified, the msgInTmp.data will be 
        //modified also
        pMsg->FillDataItem(msgInTmp.getData());
    }
    catch(SECSError::no_data_item const&)
    {
        //this is not an error, because SECS message can
        //contain only a header, like <S1F1 W>
    }

    eMsgErr err = S9_UNKNOWN;

    //creating a copy of received message, since we may need
    //to access it later, when the message will be returned back to
    //HSMSDevice
    ASMsg msgIn = msgInTmp;
    ASMsg msgOut;

    try
    {
        err = onSECSMsgPrmRecv(msgIn, msgOut);
    }
    catch(SECSError::illegal_data_item_error const&)
    {
        err = S9_IDN;
    }
    catch(SECSError::SECS_size_error const&)
    {
        err = S9_DLN;
    }
    catch(CGEMErr& GErr)
    {
        err = S9_IDN;
        onError("EAPI", GErr.what());
    }
    catch(...)
    {
        err = S9_IDN;
        onError("EAPI", "Unknown error while processing a primary message");
    }

    if(m_bDiag && m_logVerb > cgLV_01)
    {
        logMsgDiag(msgIn.getHeader(), 
            false, "primary processed");
    }

    if(err == S9_OK)
    {
        if (msgIn.getHeader().W)
        {
            //primary message requires reply
            //we are going to prepare reply and send it
            //Preparing secondary message header
            ASMsg::HDR hdr(msgIn.getHeader().S,
                msgIn.getHeader().F + 1, 0, msgIn.getHeader().T);

            msgOut.setHeader(hdr);
            pMsg->PrepareResponseBuffer();
            pMsg->AddDataItem(msgOut.getData());

            unsigned int uiTicket = 0;
            BOOL bIsSent = m_pHSMS->SendSECSMessage(
                (char*)pMsg->GetBuffer(), 
                pMsg->GetLength(), 
                pMsg->GetBufferMaxLength(), 
                &uiTicket);

            if (bIsSent)
            {
                if(m_bDiag && m_logVerb > cgLV_00)
                {
                    logMsgDiag(msgOut.getHeader(), 
                        false, "reply sent");
                }
            }
            else
            {
                //if send is failed, driver will call
                //GetMsgBack function and we will return the buffer 
                //to the driver there
                if(m_bDiag && m_logVerb > cgLV_00)
                {
                    logMsgDiag(msgOut.getHeader(), 
                        false, "reply send failed");
                }
            }
        }
        else
        {
            //We received a primary message which doesn't 
            //required reply
            returnMsgBufferBack(pMsg->GetTicket());
        }
        afterSECSMsgPrmRecv(msgIn, msgOut);
    }
    else
    {
        sendS9(err, pMsg->GetHeader(), pMsg->GetTicket());
    }
}

void EquipAPI::dispatchMsgSec(CSECSMsg* pMsg)
{
    MsgParam* pMsgParam = findMsgParam(pMsg->GetTicket());
    if (pMsgParam)
    {
        //it is possible that a primary message with W bit
        //set is sent either using "post" or "send" methods
        if(pMsgParam->m_bSync)
        {
            MutexLock lock(m_mutMsgParam);
            pMsgParam->m_pRecvBuf = pMsg->GetBuffer();
            pMsgParam->m_uiRecvBufLen = pMsg->GetBufferMaxLength();
            pMsgParam->m_stat = WSM_OK;
            m_evtMsgParam.signal();

            if(m_bDiag && m_logVerb > cgLV_01)
            {
                logMsgDiag(pMsg, false, "reply will be processed");
            }
        }
        else
        {
            //we need to dispatch the secondary message only if
            //it is sent using "post" method since "send" method
            //works "synchronously" and the secondary message 
            //will be processed in the sender function.
            ASMsg msgIn(pMsg->GetStream(), 
                pMsg->GetFunction(), 
                pMsg->GetWBit(),
                pMsg->GetTicket());
            try
            {
                //warning: if later the content of
                //pMsg will be modified, the msgIn.data will be 
                //modified also
                pMsg->FillDataItem(msgIn.getData());
            }
            catch(SECSError::no_data_item const&)
            {
                //this is not an error, because SECS message can
                //contain only a header, like <S1F1 W>
            }

            eMsgErr err = S9_UNKNOWN;
            try
            {
                err = onSECSMsgSecRecv(msgIn);
            }
            catch(SECSError::illegal_data_item_error const&)
            {
                err = S9_IDN;
            }
            catch(SECSError::SECS_size_error const&)
            {
                err = S9_DLN;
            }
            catch(CGEMErr& GErr)
            {
                err = S9_IDN;
                onError("EAPI", GErr.what());
            }
            catch(...)
            {
                err = S9_IDN;
                onError("EAPI", "Unknown error while processing a secondary message");
            }

            if(m_bDiag && m_logVerb > cgLV_01)
            {
                logMsgDiag(msgIn.getHeader(), 
                    false, "reply processed");
            }

            if(err == S9_OK)
            {
                //since the message has been received 
                //correctly we need to release the
                //message buffer.
                returnMsgBufferBack(msgIn.getHeader().T);
            }
            else
            {
                sendS9(err, pMsg->GetHeader(), pMsg->GetTicket());
            }

            MutexLock lockTicket(m_mutTicket);
            m_mapTicket.erase(msgIn.getHeader().T);

            m_poolMsgParam.free(pMsgParam);
            //delete pMsgParam;
        }
    }
    else
    {
        std::string sErrDesc;
        format(sErrDesc, "Received a not expected"
            " secondary message S%uF%u (%u)", pMsg->GetStream(), 
            pMsg->GetFunction(), pMsg->GetTicket());  

        onError("EAPI", sErrDesc.c_str());
    }
}

void EquipAPI::sendS9(eMsgErr err, SECS_BYTE* pErrMsgBuf,
                      unsigned int pErrMsgTicket)
{
    //getting the header of received message
    char MHEAD[10];
    memcpy(MHEAD, pErrMsgBuf, 10);

    ASMsg msgS9(9, (SECS_BYTE)err, 0, 0);
    msgS9.getData()->SetFirstValue(SEMI_B, MHEAD, 10);

    postSECSMsg(msgS9);

    //because we are not going to send reply message, 
    //we need to release the buffer
    returnMsgBufferBack(pErrMsgTicket);
}

void EquipAPI::abortMsg(CSECSMsg* pMsg)
{
    pMsg->PrepareTransactionAbort();

    unsigned int uiTicket = 0;
    m_pHSMS->SendSECSMessage((char*)pMsg->GetBuffer(), 
        pMsg->GetLength(), pMsg->GetBufferMaxLength(), 
        &uiTicket, FALSE);

    if(m_bDiag && m_logVerb > cgLV_00)
    {
        logMsgDiag(pMsg, false, "aborted");
    }
}

MsgParam* EquipAPI::findMsgParam(unsigned int uiTicket)
{
    MutexLock lock(m_mutTicket);
    MapTicket::iterator iter = m_mapTicket.find(uiTicket);
    if (iter != m_mapTicket.end())
    {
        return (*iter).second;
    }
    return NULL;
}


void EquipAPI::terminateAllWaitingSends()
{
    MutexLock lock(m_mutTicket);

    if (!m_mapTicket.empty())
    {
        if (m_bDiag)
        {
            onDiag("EAPI", "Terminating waiting messages send");
        }
    }

    for (MapTicket::iterator iter = m_mapTicket.begin(); 
         iter != m_mapTicket.end();)
    {
        MsgParam* pMsgParam = NULL;
        pMsgParam = (*iter).second;
	//spr:161388 - Klocwork (RNPD.DEREF)
	unsigned int S,F,T;
	S = F = T = 0;
	if (pMsgParam)
        {
            S = pMsgParam->m_S;
            F = pMsgParam->m_F;
            T = pMsgParam->m_T;

       
            MutexLock lock(m_mutMsgParam);
            pMsgParam->m_stat = WSM_CANC;
            if(pMsgParam->m_bSync)
            {
                m_evtMsgParam.signal();
                ++iter;
            }
            else
            {
                //no thread is waiting for signal
                //we need to remove the pMsgParam from map here
                m_mapTicket.erase(iter++);
                m_poolMsgParam.free(pMsgParam);
            }
        }
        else
        {
            ++iter;
        }

        if (m_bDiag && m_logVerb > cgLV_00)
        {
            std::string sMsg;
            format(sMsg, "Canceling the waiting send: S%uF%u (%u)",
                S, F, T);
            onDiag("EAPI", sMsg.c_str());
        }
    }
}

void EquipAPI::ErrorNotify(eHSMSERRORS error, unsigned int uiTicket)
{
    if (error == SIC || error == SEP)
    {
        if (m_bDiag)
        {
            std::string sMsg;
            format(sMsg, "HSMS: %s", 
                error == SIC ? "Socket is closed" : "Separate request");
            onDiag("EAPI", sMsg.c_str());
        }

        terminateAllWaitingSends();

        if (m_pSMEstabComm->getState() == cgLinkEnabledComm)
        {
            try
            {
                if (m_pSMSpool->getSpoolState() == cgSpoolInactive)
                {
                    m_pSMSpool->activate();

                    if (m_bDiag)
                    {
                        onDiag("EAPI", "Spool is activated");
                    }
                }
            }
            catch (CGEMErr& GErr) 
            {
                onError("EAPI", GErr.what());
            }
            m_pSMEstabComm->signalHostDisconnect();

            if (m_bDiag)
            {
                onDiag("EAPI", "Host disconnect signaled");
            }
        }
    }
    else if (error == REPTO || error == SCE)
    {
        //Locating the necessary item
        MsgParam* pMsgParam = findMsgParam(uiTicket);
        
        if (pMsgParam != NULL)
        {
            {
                MutexLock lock(m_mutMsgParam);
                if (error == REPTO)
                {
                    pMsgParam->m_stat = WSM_T3;
                }
                else
                {
                    pMsgParam->m_stat = WSM_CANC;
                }
                m_evtMsgParam.signal();
            }

            //The spool will be activated only if appropriate MsgParam exist
            //FIXME: 08 Jan 2007, it is possible that HSMSDevice notifies REPTO
            //but the message has been sent/received correctly(this behavior is
            //detected under Linux and it is suspected that pthread condition
            //variables are not implemented correctly)
            if (m_bDiag)
            {
                std::string sMsg;
                format(sMsg, "HSMS reply timeout exceeds, ticket %u", uiTicket);
                onDiag("EAPI", sMsg.c_str());
            }

            try
            {
                if (m_pSMSpool->getSpoolState() == cgSpoolInactive)
                {
                    m_pSMSpool->activate();
                }
            }
            catch (CGEMErr& GErr) 
            {
                onError("EAPI", GErr.what());
            }
        }
        else
        {
            std::string sErrDesc;
            format(sErrDesc, "Can not find ticket %u after timeout", uiTicket);  
            onError("EAPI", sErrDesc.c_str());
        }

        /*
        if (error == REPTO)
        {
            if (m_bDiag)
            {
                std::string sMsg;
                format(sMsg, "HSMS reply timeout exceeds, ticket %u", uiTicket);
                onDiag("EAPI", sMsg.c_str());
            }

            try
            {
                if (m_pSMSpool->getSpoolState() == cgSpoolInactive)
                {
                    m_pSMSpool->activate();
                }
            }
            catch (CGEMErr& GErr) 
            {
                onError("EAPI", GErr.what());
            }
        }
        */
    }
    else if (error == BAE)
    {
        onError("EAPI", "HSMS can not allocate a message buffer");
    }
}

void EquipAPI::MsgDeliveryNotify(unsigned int nTicket, 
                                 char Stream, 
                                 char Function, 
                                 const char* msg)
{
}

void EquipAPI::TicketNotify(unsigned int uiTicket, int iSyn)
{
}

void EquipAPI::TicketNotifyEx(char* pBuf, unsigned int nBufSize, 
                              unsigned int nBytesSend, 
                              unsigned int nTicket, int bSynch) 
{
}

void EquipAPI::MsgProcessError(eGEMERRORS error, char* pBuf)
{
}

bool EquipAPI::GetMsgBack(char* ptr_send_data, unsigned int uiBytesSend)
{
    return false;
}

eSMStat EquipAPI::postSECSMsg(const ASMsg& msgSend)
{
    MutexLock lock(m_mutSenderLocker);
    eSMStat ret = isSendAllowed(msgSend);

    if (ret == SM_ALLOWED)
    {
        ret = postSECSMsgWOCheck(msgSend);
    }
    return ret;
}

eSMStat EquipAPI::sendSECSMsg(const ASMsg& msgSend, ASMsg& msgRecv)
{
    MutexLock lock(m_mutSenderLocker);
    eSMStat ret = isSendAllowed(msgSend);
   
    if (ret == SM_ALLOWED)
    {
        ret = sendSECSMsgWOCheck(msgSend, msgRecv);
    }
    return ret;
}


eSMStat EquipAPI::sendSECSMsgWOCheck(const ASMsg& msgSend, 
                                     ASMsg& msgRecv) 
{
    //unsigned int uiNeededSize = msgSend.getDataC()->GetLength() + 14;
    unsigned int uiMsgBufferSize = 0;
    SECS_BYTE* pMsgBuffer = getSendMsgBuffer(uiMsgBufferSize);
    if (!pMsgBuffer)
    {
        //unable to continue, no more buffers available
        return SM_NO_BUFF;
    }

    eSMStat ret = SM_ERR;
    unsigned int uiTicket = 0;

    //this flag will indicate whether the SECS message is sent
    //or not
    bool bIsSent = false;
    try
    {
        //create secs message to send
        CSECSMsg secsMsgSend(msgSend.getHeader().S, 
            msgSend.getHeader().F, 
            msgSend.getHeader().W, 
            pMsgBuffer, 
            uiMsgBufferSize);

        secsMsgSend.AddDataItem(msgSend.getDataC());
       
        
        //warning, pMsgParam will be allocated by sendMsg()
        //function if it succeeds.
        MsgParam* pMsgParam = NULL;
        ret = sendMsg(secsMsgSend, true, uiTicket, pMsgParam);
        
        if(ret == SM_OK)
        {
            bIsSent = true;
            if(msgSend.getHeader().W != 0)
            {
                MutexLock lock(m_mutMsgParam);
                while (pMsgParam->m_stat == WSM_UNDEF)
                {
                    m_evtMsgParam.wait(m_mutMsgParam);
                }
                    
                if(pMsgParam->m_stat == WSM_OK)
                {
                    //create received SECS message
                    CSECSMsg secsMsgRecv(pMsgParam->m_pRecvBuf, 
                        pMsgParam->m_uiRecvBufLen);

                    
                    //ASMsg::HDR hdr(secsMsgRecv.GetStream(),
                    //    secsMsgRecv.GetFunction(),
                    //    secsMsgRecv.GetWBit(),
                    //    secsMsgRecv.GetTicket());
                    //msgRecv.setHeader(hdr);
                    

                    ASMsg msgRecvTemp(secsMsgRecv.GetStream(),
                        secsMsgRecv.GetFunction(),
                        secsMsgRecv.GetWBit(),
                        secsMsgRecv.GetTicket());
                    try
                    {
                        secsMsgRecv.FillDataItem(msgRecvTemp.getData());
                        //secsMsgRecv.FillDataItem(msgRecv.getData());
                    }
                    catch(SECSError::no_data_item const&)
                    {
                        //this is not an error, because SECS message can
                        //contain only a header, like <S1F1 W>
                    }
                    msgRecv = msgRecvTemp;

                    //since the message has been received 
                    //correctly we need to release the
                    //message buffer.
                    returnMsgBufferBack(uiTicket);

                    if(secsMsgRecv.GetFunction() == 0)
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
                    if(putToSpool(msgSend))
                    {
                        ret = SM_SPOOLED;
                    }
                    else
                    {
                        if(pMsgParam->m_stat == WSM_T3)
                        {
                            ret = SM_FAIL_T3;
                        }
                        else
                        {
                            ret = SM_FAIL_CANC;
                        }

                    }
                }
                MutexLock lockTicket(m_mutTicket);
                m_mapTicket.erase(uiTicket);

                m_poolMsgParam.free(pMsgParam);
                //delete pMsgParam;
            }
        }
    }
    catch(SECSError::SECS_error& MErr)
    {
        if (bIsSent)
        {
            if(returnMsgBufferBack(uiTicket))
            {
                ret = SM_DEC_ERR;
            }
            else
            {
                ret = SM_FAIL_TICKET;
            }

            std::string sErrDesc;
            format(sErrDesc, "S%uF%u error: %s",
                msgSend.getHeader().S,  
                msgSend.getHeader().F + 1,
                MErr.ExDescription());
            onError("EAPI", sErrDesc.c_str());
        }
        else
        {
            returnMsgBufferBack((char*)pMsgBuffer, 
                uiMsgBufferSize);
            
            ret = SM_ENC_ERR;

            std::string sErrDesc;
            format(sErrDesc, "S%uF%u error: %s",
                msgSend.getHeader().S,  
                msgSend.getHeader().F + 1,
                MErr.ExDescription());
            onError("EAPI", sErrDesc.c_str());
        }
    }
    catch(CGEMErr& GErr)
    {
        std::string sErrDesc;
        format(sErrDesc, "S%uF%u error: %s",
            msgSend.getHeader().S,  
            msgSend.getHeader().F,
            GErr.what());
        onError("EAPI", sErrDesc.c_str());
    }

    return ret;
}

eSMStat EquipAPI::postSECSMsgWOCheck(const ASMsg& msgSend) 
{
    //unsigned int uiNeededSize = msgSend.getDataC()->GetLength() + 14;
    unsigned int uiMsgBufferSize = 0;
    SECS_BYTE* pMsgBuffer = getSendMsgBuffer(uiMsgBufferSize);
    if (!pMsgBuffer)
    {
        //unable to continue, no more buffers available
        return SM_NO_BUFF;
    }

    eSMStat ret = SM_ERR;
    try
    {
        //create secs message to send
        CSECSMsg secsMsgSend(msgSend.getHeader().S, 
            msgSend.getHeader().F, 
            msgSend.getHeader().W, 
            pMsgBuffer, 
            uiMsgBufferSize);

        secsMsgSend.AddDataItem(msgSend.getDataC());

        unsigned int uiTicket = 0;
        MsgParam* pMsgParam = NULL;
        ret = sendMsg(secsMsgSend, false, uiTicket, pMsgParam);
    }
    catch(SECSError::SECS_error& MErr)
    {
        
        returnMsgBufferBack((char*)pMsgBuffer, 
            uiMsgBufferSize);

        ret = SM_ENC_ERR;

        std::string sErrDesc;
        format(sErrDesc, "S%uF%u error: %s",
            msgSend.getHeader().S,  
            msgSend.getHeader().F + 1,
            MErr.ExDescription());
        onError("EAPI", sErrDesc.c_str());
    }
    catch(CGEMErr& GErr)
    {
        std::string sErrDesc;
        format(sErrDesc, "S%uF%u error: %s",
            msgSend.getHeader().S,  
            msgSend.getHeader().F,
            GErr.what());
        onError("EAPI", sErrDesc.c_str());
    }

    return ret;
}

eSMStat EquipAPI::sendMsg(CSECSMsg& secsMsgSend, bool bSync,
                          unsigned int& uiTicket, MsgParam*& pMsgParam)
{
    eSMStat ret = SM_ERR;

    //we need to lock the m_mutDispMsg mutex because
    //SendSECSMessage function may return too late when the
    //Dispatch will receive the reply message
    
    MutexLock lock(m_mutDispMsg);

    if(m_pHSMS->SendSECSMessage((char*)secsMsgSend.GetBuffer(),
        secsMsgSend.GetLength(), secsMsgSend.GetBufferMaxLength(), 
        &uiTicket, bSync))
    {
        if(m_bDiag && m_logVerb > cgLV_00)
        {
            logMsgDiag(&secsMsgSend, false, "primary sent");
        }
        unsigned char W = secsMsgSend.GetWBit();
        if(W)
        {
            unsigned char S = secsMsgSend.GetStream();
            unsigned char F = secsMsgSend.GetFunction();
        
            ASMsg::HDR hdr(S, F, W, 0);

            if(createMsgParam(hdr, uiTicket, bSync, pMsgParam))
            {
                ret = SM_OK;
            }
            else
            {
                ret = SM_FAIL_TICKET;

                std::string sErrDesc;
                format(sErrDesc, "Unable to store message ticket %u",
                    uiTicket);
                onError("EAPI", sErrDesc.c_str());
            }
        }
        else
        {
            ret = SM_OK;
        }
    }
    else
    {
        ret = SM_FAIL_NC;
    }

    return ret;
}

bool EquipAPI::createMsgParam(ASMsg::HDR hdr,
                              unsigned int uiTicket,
                              bool bSync,
                              MsgParam*& pMsgParam)
{
    MutexLock lock(m_mutTicket);
    pMsgParam = m_poolMsgParam.alloc();
    
    pMsgParam->m_stat = WSM_UNDEF;
    pMsgParam->m_uiTicket = 0;
    pMsgParam->m_uiRecvBufLen = 0;
    pMsgParam->m_pRecvBuf = NULL;
    pMsgParam->m_S = hdr.S;
    pMsgParam->m_F = hdr.F;
    pMsgParam->m_W = hdr.W;
    pMsgParam->m_T = uiTicket;
    pMsgParam->m_bSync = bSync;

    //create MsgParam struct and put it into the map allowing
    //dispatch to fill received message later.
    /*
    pMsgParam = new MsgParam (hdr.S,
                              hdr.F,
                              hdr.W,
                              uiTicket,
                              bSync);
    */

    
    PairTicket pairTicket (uiTicket, pMsgParam);
    std::pair<MapTicket::iterator, bool> p1 = 
        m_mapTicket.insert(pairTicket);
    
    return p1.second;
}

SECS_BYTE* EquipAPI::getSendMsgBuffer(unsigned int& uiMsgBufferSize, 
                                      unsigned int uiNeededSize)
{
    SECS_BYTE* ret = (SECS_BYTE*)m_pHSMS->GetNextFreeMsgBuf(&uiMsgBufferSize, 
        uiNeededSize);
    if (ret)
    {
        memset(ret, 0, 14);
    }
    return ret;
}

bool EquipAPI::returnMsgBufferBack(unsigned int uiTicket)
{
    return  (m_pHSMS->DropTicket(uiTicket)!=0);
}
void EquipAPI::returnMsgBufferBack(char* pMsgBuffer, 
                                   unsigned int uiMsgBufferSize)
{
    m_pHSMS->GetVectorItemBack(pMsgBuffer, uiMsgBufferSize);
}

eSMStat EquipAPI::isSendAllowed(const ASMsg& msgSend)
{
    eSMStat ret = SM_NOT_ALLOWED;

    //MutexLock lock(m_mutExit);
    if(m_bExit)
    {
        return ret;
    }

    const ASMsg::HDR& hdr = msgSend.getHeader();

    if(!m_pSMEstabComm)
    {
        return ret;
    }

    eCGLinkState linkState = m_pSMEstabComm->getState();
    if (m_pSMSpool->getSpoolState() == cgSpoolInactive)
    {
        if (linkState == cgLinkEnabledComm)
        {
            eCGControlState curControlState = m_pSMControl->getState();
            if (curControlState == cgEquipOffline ||
                curControlState == cgHostOffline)
            {
                // According to SEMI E30 no messages other than S1F14, S1F18
                // shall be sent while OFFLINE (HostOffline & EquipOffline) 
                // states are active
                // Also S9 messages are allowed
                if ((hdr.S == 1 && (hdr.F == 14 || hdr.F == 18)) || 
                    (hdr.F == 0) || (hdr.S == 9))
                {
                    ret = SM_ALLOWED;
                }
            }
            else if (curControlState == cgAttemptOnline)
            {
                if (hdr.S == 1 && hdr.F == 1)
                {
                    ret = SM_ALLOWED;
                }
            }
            else
            {
                //if state is ONLINE
                ret = SM_ALLOWED;
            }
        }
        else if (linkState == cgLinkEnabledNotComm)
        {
            // According to SEMI E30 no messages other than S1F13, 
            // S1F14 and S9Fx shall be sent while NotCommunicating 
            // state is active
            // (Added S1F65/66 non-GEM extention for ST /aararaty/)
            if ((hdr.S == 1 && (hdr.F == 13 || hdr.F == 14 || hdr.F == 65 || hdr.F == 66)) || 
                (hdr.S == 9))
            {
                ret = SM_ALLOWED;;
            }
        }
    }
    else
    {
        if (hdr.S == 1 || hdr.S == 9)
        {
            //Even if spooling is activated, S1 stream functions send is 
            //allowed.
            //Also, Stream 9 messages spooling is not allowed, therefore 
            //sending of Stream 9 messages is allowed
            ret = SM_ALLOWED;
        }
        else
        {
            if (linkState != cgLinkDisabled)
            {
                if(putToSpool(msgSend))
                {
                    ret = SM_SPOOLED;
                }
            }
        }
    }

    return ret;
}

bool EquipAPI::putToSpool(const ASMsg& msg)
{
    bool bRet = false;

    const ASMsg::HDR& hdr = msg.getHeader();

    bool bPutToSpool = false;
    eCGSpoolErr ret  = m_pSMSpool->getSpoolFor(hdr.S, 
        hdr.F, bPutToSpool);

    if (ret == cgSP_OK)
    {
        if (bPutToSpool)
        {
            m_pSMSpool->spoolSECSMsg(msg);
            bRet = true;
        }
    }

    return bRet;
}

void EquipAPI::logMsgDiag(CSECSMsg* pSECSMsg, bool bIsReceived, 
                          const char* pszDescription)
{
    ASMsg::HDR hdr(pSECSMsg->GetStream(),
        pSECSMsg->GetFunction(),pSECSMsg->GetWBit(),
        pSECSMsg->GetTicket());

    logMsgDiag(hdr, bIsReceived, pszDescription);
}

void EquipAPI::logMsgDiag(const ASMsg::HDR& hdr, bool bIsReceived, 
                          const char* pszDescription)
{   
    if (m_bDiag && m_logVerb > cgLV_00)
    {
        unsigned char S = hdr.S;
        unsigned char F = hdr.F;
        unsigned char W = hdr.W;
        unsigned int  T = hdr.T;


        char szSF[9];
        sprintf(szSF, "S%uF%u", S, F);

        if ((F & 1) == 1)
        {
        
            //primary message
            #ifdef WIN32
                char szMsgBuf[256];
                _snprintf(szMsgBuf, 255, "%s %8s %s (%u) %s", 
                    bIsReceived ? "<--" : "-->", 
                    szSF, W ? "W" : " ", T, 
                    pszDescription ? pszDescription:"");        
                onDiag("EAPI", szMsgBuf);
            #else
                std::string sDiagMsg;
                format(sDiagMsg, "%s %8s %s (%u) %s", 
                    bIsReceived ? "<--" : "-->", 
                    szSF, W ? "W" : " ", T, 
                    pszDescription ? pszDescription:"");        
                onDiag("EAPI", sDiagMsg.c_str());        
            #endif
        }
        else
        {
            //secondary message
            #ifdef WIN32
                char szMsgBuf[256];
                _snprintf(szMsgBuf, 255, "%s %8s   (%u) %s", 
                    bIsReceived ? "<--" : "-->", 
                    szSF, T, pszDescription ? pszDescription:"");
                onDiag("EAPI", szMsgBuf);
            #else
                std::string sDiagMsg;
                format(sDiagMsg, "%s %8s   (%u) %s", 
                    bIsReceived ? "<--" : "-->", 
                    szSF, T, pszDescription ? pszDescription:"");
                onDiag("EAPI", sDiagMsg.c_str());
            #endif
        } 
    }
}

const char* EquipAPI::getPPDir()
{
    static char szFULLPPDIR[PATH_MAX + 1];

    try 
    {
        char szPPDIR[PATH_MAX + 1];
        SECS_COUNT nLen = m_pCfg->getVarValue("GemPPDir", szPPDIR);
        szPPDIR[nLen] = '\0';

        snprintf(szFULLPPDIR, sizeof(szFULLPPDIR), "%s/%s", m_pCfg->getRTPath(), szPPDIR);
    }
    catch (CGEMErr const&) 
    {
        //empty
        szFULLPPDIR[0] = '\0';
    }
    return szFULLPPDIR;
}

const char* EquipAPI::getDSDir()
{
    static char szFULLDSDIR[PATH_MAX + 1];

    try 
    {
        char szDSDIR[PATH_MAX + 1];
        SECS_COUNT nLen = m_pCfg->getVarValue("GemDSDir", szDSDIR);
        szDSDIR[nLen] = '\0';
        snprintf(szFULLDSDIR, sizeof(szFULLDSDIR), "%s/%s", m_pCfg->getRTPath(), szDSDIR);
    }
    catch (CGEMErr const&) 
    {
        //empty
        szFULLDSDIR[0] = '\0';
    }
    return szFULLDSDIR;
}
