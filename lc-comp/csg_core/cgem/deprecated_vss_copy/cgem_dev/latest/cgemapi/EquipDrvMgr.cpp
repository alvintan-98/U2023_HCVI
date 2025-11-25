//-----------------------------------------------------------------------------
//
//  Workfile:       EquipDrvMgr.cpp
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia 2004
//
//  Version:        1.0
//
//  Date:           1/6/2004
//
//  Author:         Armen Margaryan
//
//  Description:    EquipDrvMgr class manages HSMS driver configured as 
//					'equipment' and allows to send and receive SECS messages. 
//                  Do not use this class directly in user applications,
//                  use EquipCntl class instead of this class.
//
//-----------------------------------------------------------------------------
//
//  Modification history:
//
//  Date:           22 May, 2005
//  Author:         Armen Margaryan
//  Comment:        in ErrorNotify the spool will be activated only
//                  if previously was inactive.
//
//  Date:           19 Feb, 2005
//  Author:         Armen Margaryan
//  Comment:        Multiple SECS II messages interleaving from 
//                  now is forbidden.
//
//  Date:           December 23, 2004
//  Author:         Armen Margaryan
//  Comment:        terminateAllWaitingSends() now is called in any case
//					if SEP or SIC errors are received from HSMS driver.
//
//  Date:           December 15, 2004
//  Author:         Armen Margaryan
//  Comment:        isSendAllowed() function permits to spool a message
//					even if Communication State is disabled. This is an error,
//					and from now it is corrected.
//
//  Date:           1/12/2004
//  Author:         Armen Margaryan
//  Comment:        Dispatch() function now returns true if the message was 
//					successfully dispatched.
//
//  Date:           1/6/2004
//  Author:         Armen Margaryan
//  Comment:        uploadPPToHost() generated error message correction
//
//  Date:           1/6/2004
//  Author:         Armen Margaryan
//  Comment:        Initial submission
//
//-----------------------------------------------------------------------------


#include "EquipDrvMgr.h"
#include "RC2Equip.h"
#include "SECSHelper.h"
#include "assert.h"

EquipDrvMgr::EquipDrvMgr()
{
    m_pLog      = NULL;
    m_pDrv      = NULL;
    m_pThreadMgr= NULL;
    m_pRC2Equip = NULL;

    m_bIsInit = false;
    m_bIsRun = false;
    m_bIsDone = false;
    m_bMessageLogOn = true;
}

EquipDrvMgr::~EquipDrvMgr()
{
    done();
}

void EquipDrvMgr::init(const std::string& sRuntimePath,
                       const std::string& sCfgFileName, 
                       const Logger& log)
throw (CGEMErr)
{
    if (!m_bIsInit)
    {
        if (sRuntimePath == "" || sCfgFileName == "")
        {
            std::string sErrDesc;
            format(sErrDesc, "Unable to initialize EquipDrvMgr, " \
                "wrong parameters");
        
            throw CGEMErr(sErrDesc);
        }
        
        try
        {
            m_pThreadMgr = new ThreadMgr();
        }
        catch(SyncError::SyncError)
        {
            throw CGEMErr("Unable to start ThreadMgr");
        }
    
        m_pLog = (Logger*)&log;
        m_sRuntimePath = sRuntimePath;

        m_Cfg.setDrvMgr(this);
        m_ControlSM.setDrvMgr(this);
        m_SpoolSM.setDrvMgr(this);
        m_EstabCommSM.setDrvMgr(this);
        
        //initializing database object
        m_Cfg.init(sCfgFileName.c_str());
        
        m_bIsInit = true;
        m_bIsRun = false;
        m_bIsDone = false;
    }
}

void EquipDrvMgr::initCommState()
throw (CGEMErr)
{
    //Set initial communications state
    eCGCommState ret = m_EstabCommSM.getInitCommState();
        
    if (ret == cgCommDisabled)
    {
        //disableLink();

        //because the default state is cgCommDisabled
        //disable link will return cgRejected, but we need to notify
        //user application that the link is disabled, 
        //so we force the notification from here.

        RC2Equip* pRCEquip = getRC2();
        if (pRCEquip)
        {
            pRCEquip->noteLinkStateChange(cgLinkDisabled, cgLinkDisabled);
        }
    }
    else
    {
        enableLink();
    }
}

void EquipDrvMgr::initControlState() 
throw (CGEMErr)
{
    if (m_ControlSM.init() != cgSE_OK)
    {
        throw CGEMErr("Unable to init the control state");
    }
}

void EquipDrvMgr::initSpool() 
throw (CGEMErr)
{
    if (m_SpoolSM.init() != cgSE_OK)
    {
        throw CGEMErr("Unable to init the spool state");
    }
}

void EquipDrvMgr::run() 
throw (CGEMErr)
{
    if (!m_bIsRun)
    {
        std::string sErrDesc;

        try
        {
            //m_pThreadMgr = new ThreadMgr();

            //initializing HSM driver

            DrvCfgItem* pDrvCfg = m_Cfg.getDrvCfg();
    
            CHSMSDevice::INIT_DATA_PARAMS idp;
            idp.device_type = CHSMSDevice::DEVICE_EQUIPMENT;
        
            idp.ID = pDrvCfg->getId();
            idp.Port = pDrvCfg->getNetPort();
            idp.init_data_buf_size = pDrvCfg->getSECSMsgBufferSize();
            idp.init_data_vector_size = pDrvCfg->getSECSMsgBufferCount();
            idp.T3 = pDrvCfg->getT3Value();
            idp.equipment_data.T7 = pDrvCfg->getT7Value();

            //set description
            format(m_sDesc,"%u:%u", pDrvCfg->getId(), pDrvCfg->getNetPort());

            //starting the HSMS driver
            m_pDrv = new CHSMSDevice(idp, this);

            //initializing utility objects
            initSpool();
            initCommState();
            initControlState();

            m_bIsRun = true;
            m_bIsDone = false;
        }
        /*
        catch(SyncError::SyncError)
        {
			terminateRun();

            format(sErrDesc, "Unable to start ThreadMgr");
            throw CGEMErr(sErrDesc);
        }
        */
        catch(CHSMSDevice::CHSMSException)
        {
			terminateRun();

            format(sErrDesc, "Unable to start HSMS driver");
            throw CGEMErr(sErrDesc);
        }
        catch(CGEMErr)
        {
			terminateRun();
            throw;
        }
        catch(...)
        {
			terminateRun();
            format(sErrDesc, "Unknown error while trying to "\
                "start HSMS driver");
            throw CGEMErr(sErrDesc);
        }
    }
}

void EquipDrvMgr::terminateRun()
{
	RC2Equip* pRCEquip = getRC2();
    if (pRCEquip)
    {
        pRCEquip->noteLinkStateChange(cgLinkDisabled, cgLinkDisabled);
    }

	m_SpoolSM.terminate();
    m_EstabCommSM.terminate();
	m_Cfg.terminate();

    delete m_pThreadMgr;
    m_pThreadMgr = NULL;

    delete m_pDrv;
    m_pDrv = NULL;	
}

void EquipDrvMgr::done()
{
    if (!m_bIsDone)
    {
        if (m_bIsInit)
        {
            //m_Cfg.terminate();
            if (m_bIsRun)
            {
                m_SpoolSM.terminate();
                m_EstabCommSM.terminate();
				m_Cfg.terminate();
				
                m_bIsRun = false;
            
	            terminateAllWaitingSends();

                if(m_pThreadMgr)
                {
                    delete m_pThreadMgr;
		            m_pThreadMgr = NULL;
                }

	            if(m_pDrv)
                {
		            delete m_pDrv;
		            m_pDrv = NULL;
                }
            }
            m_bIsInit = false;
        }
        m_bIsDone = true;
    }
}

STATES EquipDrvMgr::getHSMSState()
{
    return m_pDrv->GetState();
}

bool EquipDrvMgr::isSendQueueEmpty()
{
    return m_pDrv->isSendQueueEmpty();
}

eCGStateErr EquipDrvMgr::enableLink() 
{
    m_pDrv->EnableLink();
    return m_EstabCommSM.enable();
}

eCGStateErr EquipDrvMgr::disableLink() 
{
    m_pDrv->DisableLink();

    terminateAllWaitingSends();
    
    return m_EstabCommSM.disable();
}

eCGStateErr EquipDrvMgr::goRemote() 
{
    return m_ControlSM.goRemote();
}

eCGStateErr EquipDrvMgr::goLocal() 
{
    return m_ControlSM.goLocal();
}

eCGStateErr EquipDrvMgr::goOffline() 
{   
    return m_ControlSM.goOffline();
}

eCGStateErr EquipDrvMgr::goOnline() 
{
    return m_ControlSM.goOnline();
}

uint32 EquipDrvMgr::getVarCfgItemsCount() const
{
    return m_Cfg.getVarCfgItemsCount();
}

void EquipDrvMgr::getVIDList(ListVID& lstVID, eGemVarType varType,
                             bool bPublic)
{
    m_Cfg.getVIDList(lstVID, varType, bPublic);
}

const VarCfgItem* EquipDrvMgr::getVarCfgItem(VID uiID) 
throw (CGEMErr)
{
    return m_Cfg.getVarCfgItem(uiID);
}

const VarCfgItem* EquipDrvMgr::getVarCfgItem(const std::string& sVarName) 
throw (CGEMErr)
{
    return m_Cfg.getVarCfgItem(sVarName);
}

SECS_COUNT EquipDrvMgr::getVarValue(VID uiID, void* pValue) 
throw (CGEMErr)
{
    return m_Cfg.getVarValue(uiID, pValue);
}

SECS_COUNT EquipDrvMgr::getVarValue(const std::string& sVarName,
                                    void* pValue) 
throw (CGEMErr)
{
    return m_Cfg.getVarValue(sVarName, pValue);
}

void EquipDrvMgr::setVarValue(VID uiID, const void* pValue, 
                              SECS_COUNT nCount) 
throw (CGEMErr)
{
    std::string sErrDesc;
    
    const VarCfgItem* pVar = m_Cfg.getVarCfgItem(uiID);

    //STEP 1: Check counts to be equal

    if (pVar->getMaxCount() == pVar->getMinCount())
    {
        if (nCount != pVar->getMaxCount())
        {
            format(sErrDesc, "Unable to set variable %u value, count error", 
                uiID);

            throw CGEMErr(sErrDesc);   
        }
    }
    else
    {
        if (nCount < pVar->getMinCount() || 
            nCount > pVar->getMaxCount())
        {
            format(sErrDesc, "Unable to set variable %u value, count error", 
                uiID);

            throw CGEMErr(sErrDesc);
        }
    }

    //STEP 2: try to assign the value to the temp object
    CDataItem diTempValue;
    
    try
    {
        diTempValue.SetValue(pVar->getDataType(), pValue, nCount);
    }
    catch(SECSError::SECS_size_error)
    {
        format(sErrDesc, "Unable to allocate memory to set variable %u value", 
            uiID);

        throw CGEMErr(sErrDesc);
    }
    
    //STEP 3: if a variable is EC, then we need to check if the value
    //        is >= MinValue and <= MaxValue
    
    if (pVar->getVarType() == cgEC)
    {
        if (pVar->getMinCount() == 1 && 
            pVar->getMaxCount() == 1)
        {
            ECCfgItem* pECVar = (ECCfgItem*)pVar;

            //then we must check if the varible in database
            //has assigned values by default(value, min value, max value)
            //the count should not be 0

            const CDataItem& diMin = pECVar->getMinValue();
            const CDataItem& diMax = pECVar->getMaxValue();

            if (!diMin.IsEmpty() && !diMax.IsEmpty() &&
                 diMin.GetCount() != 0 && diMax.GetCount() != 0)
            {
                if ((diTempValue < pECVar->getMinValue()) || 
                    (diTempValue > pECVar->getMaxValue()))
                {
                    format(sErrDesc, "Unable to set variable %u value,"\
                        " value is out of range", uiID);

                    throw CGEMErr(sErrDesc);
                }
            }
        }
        else
        {
            if ((diTempValue.GetCount() < pVar->getMinCount()) ||
                (diTempValue.GetCount() > pVar->getMaxCount()))
            {
                format(sErrDesc, "Unable to set variable %u value,"\
                        " value is out of range", uiID);

                    throw CGEMErr(sErrDesc);
            }
        }
    }


    //STEP 4: set the value in database
    try
    {
        m_Cfg.setVarValue(uiID, pValue, nCount);
    }
    catch(SECSError::SECS_size_error)
    {
        format(sErrDesc, "Unable to allocate memory to set variable %u value", 
            uiID);

        throw CGEMErr(sErrDesc);
    }

    //only for public EC we need to keep the last changed EC ID 
    //and notify host about variable value change via GemECChanged event
    if (pVar->getVarType() == cgEC && 
        pVar->getAccessType() == cgPUBLIC)
    {
        //Set the GemECChangedId variable 
        m_Cfg.setVarValue("GemECChangedId", &uiID, 1);
                            
        //Notify the host via event GemECChanged
        setEvent("GemECChanged");
    }

}

void EquipDrvMgr::setVarValue(const std::string& sVarName, 
                              const void* pValue, 
                              SECS_COUNT nCount) 
throw (CGEMErr)
{
    VID uiID = m_Cfg.getVarID(sVarName);
    setVarValue(uiID, pValue, nCount);
}

const CECfgItem* EquipDrvMgr::getCECfgItem(VID uiID)
throw (CGEMErr)
{
    return m_Cfg.getCECfgItem(uiID);
}

const CECfgItem* EquipDrvMgr::getCECfgItem(const std::string& sCEName)
throw (CGEMErr)
{
    return m_Cfg.getCECfgItem(sCEName);
}

void EquipDrvMgr::getCEIDList(ListVID& lstCEID) 
{
    m_Cfg.getCEIDList(lstCEID);
}

int EquipDrvMgr::setEvent(VID uiID, bool bSendBlocking) 
throw (CGEMErr)
{
    return m_Cfg.setEvent(uiID, bSendBlocking);
}

int EquipDrvMgr::setEvent(const std::string& sCollEvent, bool bSendBlocking) 
throw (CGEMErr)
{
    VID uiID = m_Cfg.getCEID(sCollEvent);
    return setEvent(uiID, bSendBlocking);
}

const ALCfgItem* EquipDrvMgr::getALCfgItem(VID uiID)
throw (CGEMErr)
{
    return m_Cfg.getALCfgItem(uiID);
}

const ALCfgItem* EquipDrvMgr::getALCfgItem(const std::string& sALName)
throw (CGEMErr)
{
    return m_Cfg.getALCfgItem(sALName);
}

void EquipDrvMgr::getALIDList(ListVID& lstALID) 
{
    m_Cfg.getALIDList(lstALID);
}

int EquipDrvMgr::setAlarm(VID uiID) 
throw (CGEMErr)
{
    return m_Cfg.setAlarm(uiID, true);
}

int EquipDrvMgr::setAlarm(const std::string& sAlarmName) 
throw (CGEMErr)
{
    VID uiID = m_Cfg.getALID(sAlarmName);
    return setAlarm(uiID);    
}

int EquipDrvMgr::clearAlarm(VID uiID) 
throw (CGEMErr)
{
    return m_Cfg.setAlarm(uiID, false);
}

int EquipDrvMgr::clearAlarm(const std::string& sAlarmName) 
throw (CGEMErr)
{
    VID uiID = m_Cfg.getALID(sAlarmName);
    return clearAlarm(uiID);   
}

int EquipDrvMgr::requestTimeFromHost(std::string& sHostDateTime) 
throw (CGEMErr)
{
	int iRet = MSG_SEND_UNKNOWN;

    ASMsg msgSend;
    ASMsg msgRecv;

    msgSend.hdr.S = 2;
    msgSend.hdr.F = 17;
    msgSend.hdr.W = 1;
    
	iRet = sendSECSMsg(msgSend, msgRecv);
    if (iRet == MSG_SEND_OK)
    {
        char buf[17];
    
        try
        {
            //received message
            SECS_COUNT nCount = msgRecv.data.GetFirstValue(SEMI_A, buf);
            buf[nCount] = '\0';

			sHostDateTime = buf;

            RC2Equip* pRC2Equip =  getRC2();
            if (pRC2Equip)
            {
                //ASK the equipment to set date & time
                pRC2Equip->getTIAC(buf, nCount);
            }
        }
        catch (SECSError::SECS_error) 
        {
            throw CGEMErr("Unable to request date/time from host, "\
                "SECS decoding error");
        }
    }
	return iRet;	
}

int EquipDrvMgr::sendTerminalTextMsg(const char* pszMsg, SECS_B TID, SECS_B& ACKC10) 
throw (CGEMErr)
{
    int iRet = MSG_SEND_UNKNOWN;

    SECS_U1 WBitS10 = 0;
    getVarValue("GemWBitS10", &WBitS10);

    ASMsg msgSend;
    ASMsg msgRecv;

    msgSend.hdr.S = 10;
    msgSend.hdr.F = 1;
    msgSend.hdr.W = WBitS10 ? 1 : 0;
        
    try
    {
        msgSend.data.SetFirstValue(SEMI_L, NULL, 2);
        msgSend.data.SetNextValue(SEMI_B, &TID, 1);
        msgSend.data.SetNextValue(SEMI_A, pszMsg, strlen(pszMsg));
       
		iRet = sendSECSMsg(msgSend, msgRecv);
        if(iRet == MSG_SEND_OK)
        {
            //received message
            msgRecv.data.GetFirstValue(SEMI_B, &ACKC10);
        }
    }
    catch (SECSError::SECS_error) 
    {
        throw CGEMErr("Unable to send terminal text message to the host, "\
            "SECS error");
    }
	return iRet;
}

int EquipDrvMgr::sendTerminalTextMsgAck() 
throw (CGEMErr)
{
    int iRet = MSG_SEND_UNKNOWN;
    RC2Equip* pRC2 = getRC2();
    if (pRC2)
    {
        if(pRC2->isTerminalTextReceived())
        {
            iRet = setEvent("GemS10Ack");
            pRC2->terminalTextRecognized();
        }
		else
		{
            throw CGEMErr("No termianal text message is received");
		}
    }

    return iRet;
}

int EquipDrvMgr::uploadPPToHost(const char* pszPPID, SECS_B& ACKC7) 
throw (CGEMErr)
{
    std::string sErrDesc;

	int iRet = MSG_SEND_UNKNOWN;

    ASMsg msgSend;
    ASMsg msgRecv;

    msgSend.hdr.S = 7;
    msgSend.hdr.F = 3;
    msgSend.hdr.W = 1;

    unsigned char* PPBODY = NULL;

    try
    {
        RC2Equip* pRC2 = getRC2();
        if (pRC2)
        {
            int nPPSize = pRC2->getPPSize(pszPPID);
            if (nPPSize >= 0)
            {
                PPBODY = new unsigned char[nPPSize];
                if (pRC2->getPPData(pszPPID, PPBODY, nPPSize))
                {

                    msgSend.data.SetFirstValue(SEMI_L, NULL, 2);
                    msgSend.data.SetNextValue(SEMI_A, pszPPID, strlen(pszPPID));
                    msgSend.data.SetNextValue(SEMI_B, PPBODY, nPPSize);
       
                    try
                    {
						iRet = sendSECSMsg(msgSend, msgRecv);
						if(iRet == MSG_SEND_OK)  
						{
							//received message
							msgRecv.data.GetFirstValue(SEMI_B, &ACKC7); 
						}

                    }
                    catch(CGEMErr)
                    {
                        delete[] PPBODY;
                        throw;
                    }
                }
                else
                {
                    delete[] PPBODY;

                    format(sErrDesc, "Unable to upload the '%s' to the host, "\
                        "unable to read the PP data", pszPPID);
                    throw CGEMErr(sErrDesc);
                }
            }
            else
            {
                delete[] PPBODY;

                format(sErrDesc, "Unable to upload the '%s' to the host, "\
                    "PP does not exist", pszPPID);
                throw CGEMErr(sErrDesc);
            }
        }
        else
        {
            delete[] PPBODY;
            
            format(sErrDesc, "Unable to upload the '%s' to the host, "\
                "equipment dependent RC2Equip class is not registered", pszPPID);
            throw CGEMErr(sErrDesc);
        }
    }
    catch (SECSError::SECS_error) 
    {
        delete[] PPBODY;
		
		format(sErrDesc, "Unable to upload the '%s' to the host, "\
            "SECS error", pszPPID);
        
        throw CGEMErr(sErrDesc);
    }
    delete[] PPBODY;

    return iRet;

}

int EquipDrvMgr::downloadPPFromHost(const char* pszPPID, bool& bWriteStatus) 
throw (CGEMErr)
{
    int iRet = MSG_SEND_UNKNOWN;

    std::string sErrDesc;

    ASMsg msgSend;
    ASMsg msgRecv;

    msgSend.hdr.S = 7;
    msgSend.hdr.F = 5;
    msgSend.hdr.W = 1;
    
    try
    {
        RC2Equip* pRC2 = getRC2();
        if (pRC2)
        {

            msgSend.data.SetFirstValue(SEMI_A, pszPPID, strlen(pszPPID));
			iRet = sendSECSMsg(msgSend, msgRecv);

            if(iRet == MSG_SEND_OK)
			{
				//received message
				SECS_COUNT nCount = msgRecv.data.GetFirstValue(SEMI_L, NULL); 
        
				if (nCount != 0)
				{
					//getting PPID from message
					char PPID[MAX_PPID + 1];
					nCount = msgRecv.data.GetNextValue(SEMI_A, PPID);
					PPID[nCount] = '\0';

					//getting PPBODY from message
					nCount = msgRecv.data.GetNextCount();
					SECS_B* pPPBODY = new SECS_B[nCount + 1];

					eSEMISecsType type = msgRecv.data.GetNextDataType();
					nCount = msgRecv.data.GetNextValue(type, pPPBODY);
					pPPBODY[nCount] = '\0';
        
					//write data
					bWriteStatus = pRC2->writePPData(PPID, pPPBODY, nCount);
				
					delete[] pPPBODY;
				}
			}
        }
        else
        {
            format(sErrDesc, "Unable to download the '%s' from the host, "\
                "equipment dependent RC2Equip class is not registered", pszPPID);
            throw CGEMErr(sErrDesc);
        }

    }
    catch (SECSError::SECS_error) 
    {
        format(sErrDesc, "Unable to download the '%s' from the host, "\
                "SECS error", pszPPID);

        throw CGEMErr(sErrDesc);
    }

    return iRet;
}

int EquipDrvMgr::sendSECSMsgWOCheck(const ASMsg& sendMsg, ASMsg& recvMsg) 
throw (CGEMErr)
{
    int iRet = MSG_SEND_UNKNOWN;

    std::string sErrDesc;

    uint32 uiMsgBufferSize = 0;
    SECS_BYTE* pMsgBuffer = getSendMsgBuffer(uiMsgBufferSize);

    if (pMsgBuffer)
    {
        bool bIsSent = false;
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
            
            WaitErr werr;
            bIsSent = sendMsgAndWait(secsMsgSend, psecsMsgRecv, 
                uiTicket, werr);

            if (bIsSent)
            {
                if (werr == WaitOK)
                {
                    if (psecsMsgRecv)
                    {
                        recvMsg.hdr.S = psecsMsgRecv->GetStream();
                        recvMsg.hdr.F = psecsMsgRecv->GetFunction();
                        recvMsg.hdr.W = psecsMsgRecv->GetWBit();
                        recvMsg.hdr.T = psecsMsgRecv->GetTicket();
                        
                        psecsMsgRecv->FillDataItem(&recvMsg.data);

                        returnMsgBufferBack(uiTicket);
                        delete psecsMsgRecv;
                    }
                    else
                    {
                        //W bit is not send, no reply available, 
                        //we don't need to process reply
                    }
					
					iRet = MSG_SEND_OK;
                }
                else if (werr == WaitFailed)
                {
                    format(sErrDesc, "S%uF%u (%u) send error, "\
                        "wait for reply failed", sendMsg.hdr.S, 
                        sendMsg.hdr.F, uiTicket);

                    throw CGEMErr(sErrDesc);
                }
                else if (werr == WaitTimeout)
                {
                    if(putToSpool(sendMsg))
					{
						iRet = MSG_SEND_SPOOLED;
					}
					else
					{
						iRet = MSG_SEND_TIMEOUT;
					}
                }
                else
                {
                    if(putToSpool(sendMsg))
					{
						iRet = MSG_SEND_SPOOLED;
					}
					else
					{
						iRet = MSG_SEND_CANCELED;
					}
                }
            }
            else
            {
                format(sErrDesc, "S%uF%u does not sent",
                        sendMsg.hdr.S, sendMsg.hdr.F);

                throw CGEMErr(sErrDesc);
            }

        }
        catch(SECSError::SECS_error& E)
        {
            if (bIsSent)
            {
    			returnMsgBufferBack(uiTicket);

                format(sErrDesc, "S%uF%u (%u) error: %s",
                    recvMsg.hdr.S, recvMsg.hdr.F, 
                    uiTicket, E.ExBaseDescription());
            }
            else
            {
    			returnMsgBufferBack((char*)pMsgBuffer, 
					uiMsgBufferSize);

                format(sErrDesc, "S%uF%u (%u) error: %s",
                    sendMsg.hdr.S, sendMsg.hdr.F, 
                    uiTicket, E.ExBaseDescription());
            }

            throw CGEMErr(sErrDesc);
        }
    }
    else
    {
        format(sErrDesc, "No buffer available to send S%uF%u", 
            sendMsg.hdr.S, sendMsg.hdr.F);
        throw CGEMErr(sErrDesc);
    }

    return iRet;
}


int EquipDrvMgr::sendSECSMsg(const ASMsg& sendMsg, ASMsg& recvMsg) 
throw (CGEMErr)
{
    m_mutSenderLocker.lock();

    int iRet = 0;
    try
    {
        iRet = isSendAllowed(sendMsg);

        if (iRet == MSG_SEND_ALLOWED)
        {
            iRet = sendSECSMsgWOCheck(sendMsg, recvMsg);
        }
    }
    catch(...)
    {
        m_mutSenderLocker.unlock();
        throw;
    }
    
    m_mutSenderLocker.unlock();
    
    return iRet;
}

int EquipDrvMgr::postSECSMsg(const ASMsg& sendMsg) throw 
(CGEMErr)
{
    int iRet = 0;
    std::string sErrDesc;

    m_mutSenderLocker.lock();

    try
    {
        iRet = isSendAllowed(sendMsg);

        if (iRet == MSG_SEND_ALLOWED)
        {
            uint32 uiMsgBufferSize = 0;
            SECS_BYTE* pMsgBuffer = getSendMsgBuffer(uiMsgBufferSize);

            if (pMsgBuffer)
            {
                bool bIsSent = false;
                uint32 uiTicket = 0; 

                try
                {
                    CSECSMsg secsMsgSend(sendMsg.hdr.S, sendMsg.hdr.F, 
                        sendMsg.hdr.W, pMsgBuffer, uiMsgBufferSize);
                
                    secsMsgSend.AddDataItem(&sendMsg.data);
                
                    bIsSent = (m_pDrv->SendSECSMessage((char*)secsMsgSend.GetBuffer(), 
		                secsMsgSend.GetLength(), secsMsgSend.GetBufferMaxLength(), 
		                &uiTicket, FALSE) > 0);

                    ASMsg::Hdr hdr;
            	    hdr.S = sendMsg.hdr.S;
	                hdr.F = sendMsg.hdr.F;
	                hdr.W = sendMsg.hdr.W;
                    hdr.T = uiTicket;


                    if (bIsSent)
                    {
                        logSendReceiveMsg(hdr, false, true);
					    iRet = MSG_SEND_OK;
                    }
                    else
                    {
                        logMsgError(hdr, "HSMS send failed");
                                
                        format(sErrDesc, "S%uF%u does not sent",
                                sendMsg.hdr.S, sendMsg.hdr.F);

                        throw CGEMErr(sErrDesc);
                    }
                }
                catch(SECSError::SECS_error& E)
                {
                    SECS_BYTE   S, F;
                    uint32      T;

                    S = sendMsg.hdr.S; 
                    F = sendMsg.hdr.F;
                    T = uiTicket;

				    returnMsgBufferBack((char*)pMsgBuffer, 
					    uiMsgBufferSize);

                    format(sErrDesc, "S%uF%u (%u) error: %s",
                        S, F, T, E.ExBaseDescription());

                    throw CGEMErr(sErrDesc);
                }
            }
            else
            {
                format(sErrDesc, "No buffer available to send S%uF%u", 
                    sendMsg.hdr.S, sendMsg.hdr.F);
                throw CGEMErr(sErrDesc);
            }
        }
    }
    catch(...)
    {
        m_mutSenderLocker.unlock();
        throw;
    }

    m_mutSenderLocker.unlock();

	return iRet;
}

int EquipDrvMgr::isSendAllowed(const ASMsg& msg)
{
    ASMsg::Hdr hdr = msg.hdr;

    int iRet = MSG_SEND_NOT_ALLOWED;

    if (m_SpoolSM.getSpoolState() == cgSpoolInactive)
    {
        eCGLinkState linkState = m_EstabCommSM.getCurrentState();
        if (linkState == cgLinkEnabledComm)
        {
            eCGControlState curControlState = m_ControlSM.getState();
            if (curControlState == cgEquipOffline ||
                curControlState == cgHostOffline)
            {
                // According to SEMI E30 no messages other than S1F14, S1F18
                // shall be sent while OFFLINE (HostOffline & EquipOffline) 
                // states are active
                if ((hdr.S == 1 && (hdr.F == 14 || hdr.F == 18)) || 
                    (hdr.F == 0))
                {
                    iRet = MSG_SEND_ALLOWED;
                }
            }
            else if (curControlState == cgAttemptOnline)
            {
                if (hdr.S == 1 && hdr.F == 1)
                {
                    iRet = MSG_SEND_ALLOWED;
                }
            }
            else
            {
                //if state is ONLINE
                iRet = MSG_SEND_ALLOWED;
            }
        }
        else if (linkState == cgLinkEnabledNotComm)
        {
            // According to SEMI E30 no messages other than S1F13, 
            // S1F14 and S9Fx shall be sent while NotCommunicating 
            // state is active
            if ((hdr.S == 1 && (hdr.F == 13 || hdr.F == 14)) || 
                (hdr.S == 9))
            {
                iRet = MSG_SEND_ALLOWED;
            }
        }
    }
    else
    {
        if (hdr.S == 1 || 
            hdr.S == 9)
        {
            //event if spooling is activated, S1 stream functions send is allowed

            //also, Stream 9 messages spooling is not allowed, therefore 
            //sending of Stream 9 messages is allowed
            iRet = MSG_SEND_ALLOWED;
        }
        else
        {
			eCGLinkState linkState = m_EstabCommSM.getCurrentState();
			if (linkState != cgLinkDisabled)
			{
				if(putToSpool(msg))
				{
					iRet = MSG_SEND_SPOOLED;
				}
			}
        }
    }

    return iRet;
}

bool EquipDrvMgr::putToSpool(const ASMsg& msg)
{
	bool bRet = false;

    try
    {
        bool bPutToSpool = false;
        eCGSpoolErr spoolErr  = m_SpoolSM.getSpoolFor(msg.hdr.S, msg.hdr.F, bPutToSpool);
        if (spoolErr == cgSP_OK)
        {
            if (bPutToSpool)
            {
                m_SpoolSM.spoolSECSMsg(msg);
				bRet = true;
            }
        }
    }
    catch(CGEMErr& E)
    {
        getLog()->add(PrgError, "EquipDrvMgr", E.what());
    }

	return bRet;
}

SECS_BYTE* EquipDrvMgr::getSendMsgBuffer(uint32& uiMsgBufferSize, 
                                         uint32 uiNeededSize)
{
    SECS_BYTE* ret = NULL;

	ret = (SECS_BYTE*)m_pDrv->GetNextFreeMsgBuf(&uiMsgBufferSize, 
		uiNeededSize);
    if (ret)
    {
        memset(ret, 0, 14);
    }
	
    return ret;
}

bool EquipDrvMgr::sendMsgAndWait(CSECSMsg& secsMsgSend, CSECSMsg*& secsMsgRecv,
                                 uint32& uiTicket, WaitErr& retWait)
{
    bool bRet = false;

	ASMsg::Hdr hdr;
	hdr.S = secsMsgSend.GetStream();
	hdr.F = secsMsgSend.GetFunction();
	hdr.W = secsMsgSend.GetWBit();
	
    //sending SECS message
    bRet = (m_pDrv->SendSECSMessage((char*)secsMsgSend.GetBuffer(), 
		secsMsgSend.GetLength(), secsMsgSend.GetBufferMaxLength(), 
		&uiTicket, TRUE) > 0);


    hdr.T = uiTicket;
	
    if (bRet)
    {
        logSendReceiveMsg(hdr, false, true);
    }
    else
    {
        logMsgError(hdr, "HSMS send failed");
    }

   
    if (bRet && hdr.W)
    {
        // We are going to wait until secondary message arrives 
        // Locating the necessary item
        MapTicket::iterator iter = m_mapTicket.find(uiTicket);
        if (iter != m_mapTicket.end())
        {
            MsgParam* pMsgParam = (*iter).second;
            
            retWait = pMsgParam->waitMsgArrival();
            if (retWait == WaitOK)
            {
                //message arrived within timeout
                //we need to process the reply
                
                SECS_BYTE* pBuf = (SECS_BYTE*)pMsgParam->getMsgBuffer();
                uint32 uiBufLen = pMsgParam->getMsgBufferLen();

                //warning: secsMsgRecv will be deleted outside this function
                //(in the calling function)
                secsMsgRecv = new CSECSMsg(pBuf, uiBufLen);

                ASMsg::Hdr hdr;
	            hdr.S = secsMsgRecv->GetStream();
	            hdr.F = secsMsgRecv->GetFunction();
	            hdr.W = secsMsgRecv->GetWBit();
                hdr.T = secsMsgRecv->GetTicket();

                logSendReceiveMsg(hdr, true, true);
            
			    m_mutTicket.lock();
				
				m_mapTicket.erase(iter);
				delete pMsgParam;

				m_mutTicket.unlock();
			}
        }
    }

    return bRet;
}


void EquipDrvMgr::terminateAllWaitingSends()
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
    m_mapTicket.clear();
}

bool EquipDrvMgr::Dispatch(char* pMsgBuffer, 
                           uint32 uiMsgBufferSize)
{
    bool bRet = false;

    try
    {
		CSECSMsg msg((SECS_BYTE*)pMsgBuffer, uiMsgBufferSize);

        if (m_bIsDone)
        {
			m_pLog->add(DiagL04, m_sDesc.c_str(), 
                "Received a message while exiting");
        }

        ASMsg::Hdr hdr;
		hdr.S = msg.GetStream();
		hdr.F = msg.GetFunction();
		hdr.W = msg.GetWBit();
		hdr.T = msg.GetTicket();

        // we are going to determine if this message can be processed.
        if (m_ControlSM.isReceiveAllowed(hdr.S, hdr.F))
        {
            if (((hdr.S == 1) && (hdr.F == 13 || hdr.F == 14)) ||
                m_EstabCommSM.getCurrentState() == cgLinkEnabledComm)
            {
			    if ((hdr.F & 1) == 1)
			    {
				    dispatchPrimary(msg);
			    }
			    else
			    {
				    dispatchSecondary(msg);   
			    }

			    bRet = true;
            }
        }
        else
        {
            if (hdr.W && ((hdr.F & 1) == 1))
            {
                msg.PrepareTransactionAbort();
                
                uint32 uiTicket;
                m_pDrv->SendSECSMessage((char*)msg.GetBuffer(), 
		            msg.GetLength(), msg.GetBufferMaxLength(), 
		            &uiTicket, FALSE);

                hdr.S = msg.GetStream();
		        hdr.F = msg.GetFunction();
		        hdr.W = msg.GetWBit();
		        hdr.T = msg.GetTicket();

                //logSendReceiveMsg(hdr, false, false);
            }
        }
    }
    catch (SECSError::SECS_error& SErr) 
    {
        m_pLog->add(OtherError, m_sDesc.c_str(), 
            "Dispatch failed, incorrect message received, %s", 
            SErr.ExDescription());
    }
    catch (CGEMErr& Err)
    {
        m_pLog->add(PrgError, m_sDesc.c_str(), Err.what());
            
    }
    catch (SyncError::SyncError)
    {
        m_pLog->add(PrgError, m_sDesc.c_str(), "Dispatch failed, threading error");
            
    }
    catch (...) 
    {
        m_pLog->add(SysError, m_sDesc.c_str(), 
            "Unknown error occured in dispatch function");
    }

    return bRet;
}

void EquipDrvMgr::dispatchPrimary(CSECSMsg& msg) 
throw (CGEMErr)
{
    std::string sErrDesc;

    uint32 uiStreamFunc = SECSHelper::getStreamFunction(msg.GetStream(),
            msg.GetFunction());

    //Locating the necessary Process Function
    MapPrimPFunc::iterator iter = m_mapPrimPFunc.find(uiStreamFunc);
    if (iter != m_mapPrimPFunc.end())
    {
        //Message handler function is found
        PrimPFunc item = (*iter).second;
        fnPrimaryProcess pFunc = item.pFunc;
        bool bIsSync = item.bIsSync;

		//warning, this will be deleted in called processPrimary function,
		//see below
        AsyncProcessMsg* pAsyncPMsg = new AsyncProcessMsg;
		if (pAsyncPMsg)
		{
			pAsyncPMsg->pDrvMgr = this;
			pAsyncPMsg->pPrimPFunc = pFunc;
			pAsyncPMsg->pMsgBuffer = (char*)msg.GetBuffer();
			pAsyncPMsg->uiMsgBufferSize = msg.GetBufferMaxLength();

			if (bIsSync)
			{
            
				//The message handler registered as a 'sync' handler,
				//which means, that dispatch will be blocked until the message
				//processing is finished
				processPrimary(pAsyncPMsg);
			}
			else
			{
				//The message handler registered as a 'async' handler,
				//which means, that dispatch will NOT be blocked until the message
				//processing is finished
				try
				{
					m_pThreadMgr->BeginThread(Type02, processPrimary, pAsyncPMsg);
				}
				catch(SyncError::SyncError)
				{
					//because we are not going to send reply message, we need
		            //to release the buffer
		            returnMsgBufferBack(msg.GetTicket());
                    
                    format(sErrDesc, "Can not create a thread for S%uF%u "\
                        "message processing", msg.GetStream(), 
                        msg.GetFunction());

                    delete pAsyncPMsg;

                    throw CGEMErr(sErrDesc);
				}
			}
		}
		else
		{
            //because we are not going to send reply message, we need
		    //to release the buffer
		    returnMsgBufferBack(msg.GetTicket());

            format(sErrDesc, "Can not allocate memory for S%uF%u "\
                "message processing", msg.GetStream(), 
                msg.GetFunction());

            throw CGEMErr(sErrDesc);
		}
    }
    else
    {
        //getting the header of received message
        char MHEAD[10];
        memcpy(MHEAD, msg.GetHeader(), 10);

        ASMsg msgS9;
        msgS9.hdr.S = 9;
        msgS9.hdr.F = 5; //unrecognized function
        msgS9.hdr.W = 0;

        msgS9.data.SetFirstValue(SEMI_B, MHEAD, 10);

        try
        {
            postSECSMsg(msgS9);
        }
        catch(CGEMErr)
        {
            logMsgError(msgS9.hdr, "HSMS send failed");
        }

		//because we are not going to send reply message, we need
		//to release the buffer
		returnMsgBufferBack(msg.GetTicket());
        
        format(sErrDesc, "No primary message S%uF%u "\
            "process function is defined", msg.GetStream(), 
            msg.GetFunction());

        throw CGEMErr(sErrDesc);

    }
}

void EquipDrvMgr::dispatchSecondary(CSECSMsg& msg)
throw (CGEMErr)
{
    std::string sErrDesc;
    
    //we are going to determine if received message is expected
    //which means we have corresponding ticket in m_mapTicket map
    
    MapTicket::iterator iter = m_mapTicket.find(msg.GetTicket());
    
    if (iter != m_mapTicket.end())
    {
        MsgParam* pMsgParam = (*iter).second;

        if (pMsgParam)
        {
			if (msg.GetFunction() != 0)
			{
				//the corresponding primary message was sent synchronously,
				//so it will be processed in corresponding primary message
				//send function. We only need to signal this function, 
				//that the message is received

				pMsgParam->setMsgBuffer((char*)msg.GetBuffer());
				pMsgParam->setMsgBufferLen(msg.GetBufferMaxLength());
				if (!pMsgParam->signalMsgArrival())
				{
					format(sErrDesc, "Unable to signal secondary message "\
						"S%uF%u (%u) arrival", msg.GetStream(), 
						msg.GetFunction(), msg.GetTicket());

					throw CGEMErr(sErrDesc);
				}
			}
			else
			{
				if (!pMsgParam->signalTerminate())
				{
					format(sErrDesc, "Unable to signal secondary message "\
						"S%uF%u (%u) wait terminate", msg.GetStream(), 
						msg.GetFunction(), msg.GetTicket());

					throw CGEMErr(sErrDesc);
				}
			}
        }
        else
        {
			// we received a secondary message, which corresponding 
            // primary was sent asynchronously.
			m_mutTicket.lock();
			m_mapTicket.erase(iter);
			m_mutTicket.unlock();

			if (msg.GetFunction() != 0)
			{
				uint32 uiStreamFunc = SECSHelper::getStreamFunction(msg.GetStream(),
					msg.GetFunction());

				//Locating the necessary Process Function
				MapSecPFunc::iterator iter = m_mapSecPFunc.find(uiStreamFunc);
				if (iter != m_mapSecPFunc.end())
				{
					//Message handler function is found
					SecPFunc item = (*iter).second;
					fnSecondaryProcess pFunc = item.pFunc;
					bool bIsSync = item.bIsSync;

					//warning, this will be deleted in called 
					// processSecondary function,
					// see below
					AsyncProcessMsg* pAsyncPMsg = new AsyncProcessMsg;
					if (pAsyncPMsg)
					{
						pAsyncPMsg->pDrvMgr = this;
						pAsyncPMsg->pSecPFunc = pFunc;
						pAsyncPMsg->pMsgBuffer = (char*)msg.GetBuffer();
						pAsyncPMsg->uiMsgBufferSize = msg.GetBufferMaxLength();

						if (bIsSync)
						{
            
							//The message handler registered as a 'sync' handler,
							//which means, that dispatch will be blocked until the message
							//processing is finished
							processSecondary(pAsyncPMsg);
						}
						else
						{
							//The message handler registered as a 'async' handler,
							//which means, that dispatch will NOT be blocked until the message
							//processing is finished
							try
							{
								m_pThreadMgr->BeginThread(Type03, processSecondary, pAsyncPMsg);
							}
							catch(SyncError::SyncError)
							{
								//because we are not going to send reply message, we need
								//to release the buffer
								returnMsgBufferBack(msg.GetTicket());
                    
								format(sErrDesc, "Can not create a thread for S%uF%u "\
									"message processing", msg.GetStream(), 
									msg.GetFunction());

								delete pAsyncPMsg;

								throw CGEMErr(sErrDesc);
							}
						}
					}
        
					else
					{
						//because we are not going to send reply message, we need
						//to release the buffer
						returnMsgBufferBack(msg.GetTicket());

						format(sErrDesc, "Can not allocate memory for S%uF%u "\
							"message processing", msg.GetStream(), 
							msg.GetFunction());

						throw CGEMErr(sErrDesc);
					}
				}
				else
				{
					format(sErrDesc, "No secondary message S%uF%u "\
						"process function is defined", msg.GetStream(), 
						msg.GetFunction());

					throw CGEMErr(sErrDesc);

				}
			}
			else
			{
				//received ABORT transaction reply secondary message, we ned to terminate
				//transaction w/o additional work
				returnMsgBufferBack(msg.GetTicket());
			}
        }
    }
    else
    {
        format(sErrDesc, "Received a not expected "\
            "secondary message S%uF%u (%u)", msg.GetStream(), 
            msg.GetFunction(), msg.GetTicket());

        throw CGEMErr(sErrDesc);
    }
}

int EquipDrvMgr::processPrimary(void* pvParam, Event* pEvent)
{
    AsyncProcessMsg* pAPM = (AsyncProcessMsg*)pvParam;
	assert(pAPM);

    char* pMsgBuffer = pAPM->pMsgBuffer;
    uint32 uiMsgBufferSize = pAPM->uiMsgBufferSize;
    fnPrimaryProcess pFunc = pAPM->pPrimPFunc;
    EquipDrvMgr* pMgr =  pAPM->pDrvMgr;

    //do not permit to send a message in the primary 
    //message handler
    pMgr->m_mutSenderLocker.lock();
        
    CSECSMsg msg((SECS_BYTE*)pMsgBuffer, uiMsgBufferSize);    
        
    ASMsg msgIn;
    msgIn.hdr.S = msg.GetStream();
    msgIn.hdr.F = msg.GetFunction();
    msgIn.hdr.W = msg.GetWBit();
	msgIn.hdr.T = msg.GetTicket();

    pMgr->logSendReceiveMsg(msgIn.hdr, true, false);
    
    try
    {
        //warning: if later the content of
        //msg will be modified, the msgIn.data will be modified also
        msg.FillDataItem(&msgIn.data);
    }
    catch(SECSError::no_data_item)
    {
		//this is not an error, because SECS message can
        //contain only a header, like <S1F1 W>
    }
    
    CDataItem diInDataItem = msgIn.data;

    ASMsg msgOut;

	//executing an actual message handler
    //NOTE: even if message handler produces reply, but 
    //reply is not requested, we will not send the reply

    S9ErrTypes err = cgS9_UNKNOWN;
    bool bErrorOccured = true;
    try
    {
        pFunc(*pMgr, msgIn, msgOut);
        bErrorOccured = false;
    }
    catch(SECSError::illegal_data_item_error)
    {
        err = cgS9_IDN;
    }
    catch(SECSError::SECS_size_error)
    {
        err = cgS9_DLN;
    }
    catch (CGEMMsgErr& E)
    {
        err = E.getType();
    }

    if (bErrorOccured)
    {
        pMgr->m_mutSenderLocker.unlock();

        //getting the header of received message
        char MHEAD[10];
        memcpy(MHEAD, msg.GetHeader(), 10);

        SECS_BYTE F = 0;

        switch(err) 
        {
        case cgS9_IDN:
            F = 7;
        	break;
        case cgS9_DLN:
            F = 11;
        	break;
        default:
            F = 0;
            break;
        }
        
        ASMsg msgS9;
        msgS9.hdr.S = 9;
        msgS9.hdr.F = F;
        msgS9.hdr.W = 0;

        msgS9.data.SetFirstValue(SEMI_B, MHEAD, 10);

        try
        {
            pMgr->postSECSMsg(msgS9);
        }
        catch(CGEMErr)
        {
            pMgr->logMsgError(msgS9.hdr, "HSMS send failed");
        }

        //because we are not going to send reply message, we need
		//to release the buffer
		pMgr->returnMsgBufferBack(msg.GetTicket());
		pMgr->logMsgError(msgIn.hdr, "handler returned err");

        delete pAPM;
        
        return 1;
    }

    if (msgIn.hdr.W)
    {
		//primary message requires reply
        //we are going to prepare reply and send it

		//Preparing secondary message header
		msgOut.hdr = msgIn.hdr;
		msgOut.hdr.F = msgIn.hdr.F + 1;
		msgOut.hdr.W = 0;
        msgOut.hdr.T = msgIn.hdr.T;
        msg.PrepareResponseBuffer();
        msg.AddDataItem(&msgOut.data);

        uint32 nTicket = 0;

        BOOL bIsSent = pMgr->m_pDrv->SendSECSMessage(
            (char*)msg.GetBuffer(), 
            msg.GetLength(), 
            msg.GetBufferMaxLength(), 
            &nTicket);

		if (bIsSent)
		{
			pMgr->logSendReceiveMsg(msgOut.hdr, false, false);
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
		//We received a primary message which doesn't 
		//required reply
		pMgr->returnMsgBufferBack(msg.GetTicket());
    }

    pMgr->m_mutSenderLocker.unlock();
               
    //Post processing of offline request/online request (S1F15/S1F17),
    //We can not do it in the process message functions, since
    //we need first to send reply to the corresponding message
    //and then only to perform these steps
    if (msgIn.hdr.S == 1)
    {
        if (msgIn.hdr.F == 15)
        {
            SECS_B OFLACK = 0;

			if(msgIn.hdr.W)
			{
				//if reply was requested, get the OFLACK from reply message
				//otherwise, we suppose, that OFFLINE is permitted
				msgOut.data.GetFirstValue(SEMI_B, &OFLACK);
			}

            if (OFLACK == 0)
            {
                pMgr->setEvent("GemEquipOffline", true);
                pMgr->getControlSM().signalS1F15Receive();
            }
        }
        else if (msgIn.hdr.F == 17)
        {
            SECS_B ONLACK =0;
			if(msgIn.hdr.W)
			{
				//if reply was requested, get the ONLACK from reply message
				//otherwise, we suppose, that ONLINE is permitted
				msgOut.data.GetFirstValue(SEMI_B, &ONLACK);
			}

            if (ONLACK == 0)
            {
                if (pMgr->m_ControlSM.getState() == cgOnlineLocal)
                {
                    pMgr->setEvent("GemControlStateLocal", true);
                }
                else if (pMgr->m_ControlSM.getState() == cgOnlineRemote)
                {
                    pMgr->setEvent("GemControlStateRemote", true);
                }
            }
        }
    }
    else if (msgIn.hdr.S == 6 && msgIn.hdr.F == 23)
    {
        SECS_U1 RSDC = 0;
        diInDataItem.GetFirstValue(SEMI_U1, &RSDC);

        if (pMgr->getSpoolSM().getSpoolState() != cgSpoolInactive)
        {
            eCGStateErr ret = pMgr->getSpoolSM().deactivate(RSDC != 0);

            if (ret != cgSE_OK)
            {
                pMgr->getLog()->add(PrgError, NULL, 
                    CGStatesDesc::getStateErrDesc(ret));
            }
        }
    }

    delete pAPM;

    return 0;
}

int EquipDrvMgr::processSecondary(void* pvParam, Event* pEvent)
{
    AsyncProcessMsg* pAPM = (AsyncProcessMsg*)pvParam;
	assert(pAPM);

    char* pMsgBuffer = pAPM->pMsgBuffer;
    uint32 uiMsgBufferSize = pAPM->uiMsgBufferSize;
    fnSecondaryProcess pFunc = pAPM->pSecPFunc;
    EquipDrvMgr* pMgr =  pAPM->pDrvMgr;
    
    CSECSMsg msg((SECS_BYTE*)pMsgBuffer, uiMsgBufferSize);    
    
    ASMsg msgIn;
    msgIn.hdr.S = msg.GetStream();
    msgIn.hdr.F = msg.GetFunction();
    msgIn.hdr.W = msg.GetWBit();
	msgIn.hdr.T = msg.GetTicket();

    pMgr->logSendReceiveMsg(msgIn.hdr, true, false);
    
    try
    {
        msg.FillDataItem(&msgIn.data);
    }
    catch(SECSError::no_data_item)
    {
		//this is not an error, because SECS message can
        //contain only a header, like <S1F1 W>
    }

    ASMsg msgOut;

	//executing an actual message handler
    //NOTE: even if message handler produces reply, but 
    //reply is not requested, we will not send the reply

    S9ErrTypes err = cgS9_UNKNOWN;
    bool bErrorOccured = false;
    try
    {
       pFunc(*pMgr, msgIn);
    }
    catch(SECSError::illegal_data_item_error)
    {
        bErrorOccured = true;
        err = cgS9_IDN;
    }
    
    catch(SECSError::SECS_size_error)
    {
        bErrorOccured = true;
        err = cgS9_DLN;
    }
    catch (CGEMMsgErr& E)
    {
        bErrorOccured = true;
        err = E.getType();
    }

    if (bErrorOccured)
    {
        //getting the header of received message
        char MHEAD[10];
        memcpy(MHEAD, msg.GetHeader(), 10);

        SECS_BYTE F = 0;

        switch(err) 
        {
        case cgS9_IDN:
            F = 7;
        	break;
        case cgS9_DLN:
            F = 11;
        	break;
        default:
            F = 0;
            break;
        }
        
        ASMsg msgS9;
        msgS9.hdr.S = 9;
        msgS9.hdr.F = F;
        msgS9.hdr.W = 0;

        msgS9.data.SetFirstValue(SEMI_B, MHEAD, 10);

        try
        {
            pMgr->postSECSMsg(msgS9);
        }
        catch(CGEMErr)
        {
            pMgr->logMsgError(msgS9.hdr, "HSMS send failed");
        }

        //because we are not going to send reply message, we need
		//to release the buffer
		pMgr->returnMsgBufferBack(msg.GetTicket());
		pMgr->logMsgError(msgIn.hdr, "handler returned err");

        delete pAPM;

        return 1;
    }

        
	//We received a primary message which doesn't 
	//required reply
	pMgr->returnMsgBufferBack(msg.GetTicket());
    
    delete pAPM;

    return 0;
}

bool EquipDrvMgr::addPrimaryHandler(SECS_BYTE S, SECS_BYTE F, 
                                    fnPrimaryProcess pFunc, 
                                    bool bProcessSync)

throw (CGEMErr)
{
    bool bRet = false;
    
    std::string sErrDesc;
    
    if ((F & 1) == 1)
    {
        m_mutPPFunc.lock();
        uint32 uiStreamFunc = SECSHelper::getStreamFunction(S, F);

        PrimPFunc item;
        item.bIsSync = bProcessSync;
        item.pFunc = pFunc;
    
        PairPrimPFunc pairPFunc(uiStreamFunc, item);
    
        std::pair<MapPrimPFunc::iterator, bool> p1 = 
            m_mapPrimPFunc.insert(pairPFunc);
        if (p1.second)
        {
            bRet = true;
        }
        else
        {
            format(sErrDesc, "Unable to add a primary SECS message "\
                "process function  for  S%uF%u, already exists.", S, F);

            throw CGEMErr(sErrDesc);
        }
  
        m_mutPPFunc.unlock();
    }
    else
    {
        format(sErrDesc, "Unable to add a primary SECS message "\
            "process function  for  S%uF%u, function number is even.", S, F);

        throw CGEMErr(sErrDesc);
    }

    return bRet;
}

bool EquipDrvMgr::addSecondaryHandler(SECS_BYTE S, SECS_BYTE F, 
                                      fnSecondaryProcess pFunc, 
                                      bool bProcessSync)

throw (CGEMErr)
{
    bool bRet = false;
    
    std::string sErrDesc;
    
    if ((F & 1) == 0)
    {
        m_mutPPFunc.lock();
        uint32 uiStreamFunc = SECSHelper::getStreamFunction(S, F);

        SecPFunc item;
        item.bIsSync = bProcessSync;
        item.pFunc = pFunc;
    
        PairSecPFunc pairPFunc(uiStreamFunc, item);
    
        std::pair<MapSecPFunc::iterator, bool> p1 = 
            m_mapSecPFunc.insert(pairPFunc);

        if (p1.second)
        {
            bRet = true;
        }
        else
        {
            format(sErrDesc, "Unable to add a secondary SECS message "\
                "process function  for  S%uF%u, already exists.", S, F);

            throw CGEMErr(sErrDesc);
        }
  
        m_mutPPFunc.unlock();
    }
    else
    {
        format(sErrDesc, "Unable to add a secondary SECS message "\
            "process function  for  S%uF%u, function number is odd.", S, F);

        throw CGEMErr(sErrDesc);
    }

    return bRet;
}


void EquipDrvMgr::ErrorNotify(eHSMSERRORS error, uint32 uiTicket)
{
    if (error == SIC || error == SEP)
    {
        m_pLog->add(DiagL01, m_sDesc.c_str(), 
            "HSMS: %s", error == SIC ? "Socket is closed" : "Separate request");

		terminateAllWaitingSends();

        if (m_EstabCommSM.getCurrentState() == cgLinkEnabledComm)
        {
            try
            {
                if (m_SpoolSM.getSpoolState() == cgSpoolInactive)
                {
                    m_SpoolSM.activate();
                }
            }
            catch (CGEMErr& E) 
            {
                m_pLog->add(PrgError, "EquipDrvMgr", E.what());
            }

            if (m_EstabCommSM.getCurrentState() == cgLinkEnabledComm)
			{
				m_EstabCommSM.signalHostDisconnect();
			}
        }
    }
    else if (error == REPTO ||
             error == SCE)
    {

        //Locating the necessary item
		MapTicket::iterator iter = m_mapTicket.find(uiTicket);
		MsgParam* pMsgParam = NULL;

		if (iter != m_mapTicket.end())
		{
			pMsgParam = (*iter).second;

            if (pMsgParam != NULL)
            {
                if (error == REPTO)
                {
                    pMsgParam->signalTimeout();
                }
                else
                {
                    pMsgParam->signalTerminate();
                }
            }
		}
		else
		{
            if (error == REPTO)
            {
			    m_pLog->add(DiagL04, m_sDesc.c_str(), 
                    "Can not find ticket %u after timeout", uiTicket);
            }
		}

        if (error == REPTO)
        {
            m_pLog->add(DiagL01, m_sDesc.c_str(), 
                "HSMS reply timeout exceeds, ticket %u", uiTicket);

            try
            {
                if (m_SpoolSM.getSpoolState() == cgSpoolInactive)
                {
                    m_SpoolSM.activate();
                }
            }
            catch (CGEMErr& E) 
            {
                m_pLog->add(PrgError, "EquipDrvMgr", E.what());
            }
        }

		
    }
    else if (error == BAE)
    {
        m_pLog->add(DiagL01, m_sDesc.c_str(), "can not allocate a buffer");
    }
}

void EquipDrvMgr::MsgDeliveryNotify(uint32 uiTicket, char Stream,
		char Function, const char* msg)
{
}

void EquipDrvMgr::TicketNotify(uint32 uiTicket, int bSync)
{
    //this function is called only for primary messages 
    //with W bit set

	m_mutTicket.lock();

	MsgParam* pMsgParam = NULL;
	if (bSync)
	{   
		//we create MsgParam only for "synchro" messages
		pMsgParam = new MsgParam(uiTicket);
	}

	PairTicket pairTicket (uiTicket, pMsgParam);
	std::pair<MapTicket::iterator, bool> p1 = m_mapTicket.insert(pairTicket);

	if (!p1.second)
	{
		m_pLog->add(PrgError, m_sDesc.c_str(), 
            "Unable to store message (%u) in tickets map", uiTicket);
	}

	m_mutTicket.unlock();
}
		
void EquipDrvMgr::MsgProcessError(eGEMERRORS error, char* pBuf)
{

}

bool EquipDrvMgr::GetMsgBack(char* pBuf, uint32 uiBufSize)
{
    bool bRet = false;

    /*
    //this function is called by HSMS driver, when it is not in the
    //SELECTED state, but controlling software trying to send a message
    //or there was already messages in the driver queue to send and the driver 
    //was switched off from SELECTED state

    SECS_BYTE S = CSECSMsg::GetStream((SECS_BYTE*)pBuf);
    SECS_BYTE F = CSECSMsg::GetFunction((SECS_BYTE*)pBuf);
    SECS_BYTE T = CSECSMsg::GetTicket((SECS_BYTE*)pBuf);
        
    m_pLog->add(DiagL01, m_sDesc.c_str(),
         "S%uF%u returned back, HSMS is not SELECTED", S, F);
            
    //we are going to return the buffer to driver
	returnMsgBufferBack(pBuf, uiBufSize);
    
    
    //Locating the necessary item
	MapTicket::iterator iter = m_mapTicket.find(T);
	MsgParam* pMsgParam = NULL;

	if (iter != m_mapTicket.end())
	{
		pMsgParam = (*iter).second;

        if (pMsgParam != NULL)
        {
            {
                pMsgParam->signalTerminate();
            }
        }
	}
	else
	{
		m_pLog->add(PrgError, m_sDesc.c_str(), 
            "Can not find ticket %u after get msg back", T);
	}
    */

    return bRet;    
}

bool EquipDrvMgr::returnMsgBufferBack(uint32 uiTicket)
{
	return  (m_pDrv->DropTicket(uiTicket)!=0);
}

void EquipDrvMgr::returnMsgBufferBack(char* pMsgBuffer, 
                                      uint32 uiMsgBufferSize)
{
	//we are going to return the buffer to driver
	m_pDrv->GetVectorItemBack(pMsgBuffer, uiMsgBufferSize);
}

void EquipDrvMgr::setMessageSendRecvLog(bool bMessageLogOn)
{
    m_bMessageLogOn = bMessageLogOn;   
}

void EquipDrvMgr::logSendReceiveMsg(const ASMsg::Hdr& hdr, 
                                    bool bIsReceived, 
                                    bool bIsSync,
                                    const char* pszDescription)
{
    if (m_bMessageLogOn)
    {
        char szSF[9]={0};

	    sprintf(szSF, "S%uF%u", hdr.S, hdr.F);

        if ((hdr.F & 1) == 0)
        {
            //secondary message
            m_pLog->add(DiagL02, m_sDesc.c_str(), "%s %8s   (%u) %s %s", 
                bIsReceived ? "  <--" : "  -->", 
                szSF, hdr.T, bIsSync ? "" : "", 
                pszDescription ? pszDescription:"");
        }
        else
        {
            //primary message
            m_pLog->add(DiagL02, m_sDesc.c_str(), "%s %8s %s (%u) %s %s", 
                bIsReceived ? "  <--" : "  -->", 
                szSF, hdr.W ? "W" : " ", hdr.T, bIsSync ? "" : "", 
                pszDescription ? pszDescription:"");
        } 
    }
}

void EquipDrvMgr::logMsgError(const ASMsg::Hdr& hdr, 
                              const char* pszDescription)
{
    if (m_bMessageLogOn)
    {
	    char szSF[9]={0};
	    sprintf(szSF, "S%uF%u", hdr.S, hdr.F);

        if ((hdr.F & 1) == 0)
        {
            //secondary message
            m_pLog->add(OtherError, m_sDesc.c_str(), "%8s   (%u) %s", 
                szSF, hdr.T, pszDescription ? pszDescription:"");
        }
        else
        {
            //primary message
            m_pLog->add(OtherError, m_sDesc.c_str(), "%8s %s (%u) %s", 
                szSF, hdr.W ? "W" : " ", hdr.T, pszDescription ? pszDescription:"");
        } 
    }
}

const char* EquipDrvMgr::getMDLN()
{
    static char szMDLN[7];

    try 
    {
        SECS_COUNT nMDLNLen = getVarValue("GemMDLN", szMDLN);
        szMDLN[nMDLNLen] = '\0';
    }
    catch (CGEMErr) 
    {
        //empty
        szMDLN[0] = '\0';
    }
    return szMDLN;
}

const char* EquipDrvMgr::getSOFTREV()
{
    static char szSOFTREV[7];

    try 
    {
        SECS_COUNT nMDLNLen = getVarValue("GemSoftRev", szSOFTREV);
        szSOFTREV[nMDLNLen] = '\0';
    }
    catch (CGEMErr) 
    {
        //empty
        szSOFTREV[0] = '\0';
    }
    return szSOFTREV;
}

const char* EquipDrvMgr::getTIME()
{
    static char szTIME[17];

    try 
    {
        SECS_COUNT nTimeLen = getVarValue("GemDateTime", szTIME);
        szTIME[nTimeLen] = '\0';
    }
    catch (CGEMErr) 
    {
        //empty
        szTIME[0] = '\0';
    }
    return szTIME;
}


const char* EquipDrvMgr::getPPDir()
{
    static char szPPDIR[256];
    static char szFULLPPDIR[256];

    try 
    {
        SECS_COUNT nLen = getVarValue("GemPPDir", szPPDIR);
        szPPDIR[nLen] = '\0';

        sprintf(szFULLPPDIR, "%s%s", m_sRuntimePath.c_str(), szPPDIR);
    }
    catch (CGEMErr) 
    {
        //empty
        szPPDIR[0] = '\0';
        szFULLPPDIR[0] = '\0';
    }
    return szFULLPPDIR;
}

const char* EquipDrvMgr::getDeviceConfigFileName()
{
    //static char szCFG[256];
    static char szFULLCFG[256];

    sprintf(szFULLCFG, "%s%s", m_sRuntimePath.c_str(), 
        getConfig().getDrvCfg()->getDeviceCfg());
    
    return szFULLCFG;
}
