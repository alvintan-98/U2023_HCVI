//-----------------------------------------------------------------------------
//
//  Workfile:       SMSpool.cpp
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        23/6/2005 (dd/mm/yyyy)
//
//  Author:         Armen Margaryan
//
//  Description:    GEM Spool finite state model.
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           10/4/2007
//  Author:         Armen Margaryan
//  Comment:        Modification in transmitSpoolContent() concerning the 
//                  scope of lock associated with m_mutQue mutex. During 
//                  spool content transfer sendSECSMsgWOCheck() will try
//                  to send the message and if an error is occurred, the 
//                  message will be placed back to the spool, so m_mutQue
//                  mutex will be acquired recursively. To prevent this
//                  the mutex is release just before sendSECSMsgWOCheck().
//
//  Date:           25/1/2006
//  Author:         Armen Margaryan
//  Comment:        deactivate() function corrected, the spool now can be
//                  purged or transmitted even if it was disabled
//                  (see GemConfigSpool).
//
//  Date:           23/6/2005
//  Author:         Armen Margaryan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------

#include "SMSpool.h"
#include "EquipAPI.h"
#include "CfgEquip.h"
#include "FileQueue.h"

using namespace cgem;
using namespace amcl::mt;


SMSpool::SMSpool(EquipAPI* pDrv) throw (CGEMErr) 
    : m_pDrv(pDrv)
    , m_CurSpoolState(cgSpoolPowerOn)
    , m_PrevSpoolState(cgSpoolPowerOn)
    , m_thTransmit(NULL)
    , m_pFQueSpool(NULL)
    , m_bExit(false)
    
{
    m_Conf.lastSpoolState   = cgSpoolPowerOn;
    m_Conf.ulSpoolCounActual= 0;
    m_Conf.ulSpoolCounTotal = 0;

    memset(m_Conf.szSpoolStartTime, 0, sizeof(m_Conf.szSpoolStartTime));
    memset(m_Conf.szSpoolFullTime, 0, sizeof(m_Conf.szSpoolFullTime));
    memset(m_Conf.arrSpoolSF, 0xFFFFFFFF, sizeof(m_Conf.arrSpoolSF));

    init();
}

SMSpool::~SMSpool(void)
{
    m_bExit = true;

    delete m_pFQueSpool;
    m_pFQueSpool = NULL;

    delete m_thTransmit;
    m_thTransmit = NULL;
}

void SMSpool::init() 
throw (CGEMErr)
{
    const CfgItemHSMS* pCfgItemHSMS = m_pDrv->getCfg()->getCfgItemHSMS();

    std::string sFileName(m_pDrv->getCfg()->getRTPath());
    sFileName += "/equipSpool/!spool.nvm";
    
    m_pFQueSpool = new FileQueue(sFileName.c_str(), 
        pCfgItemHSMS->getMsgBufferSize(),
        pCfgItemHSMS->getMaxSpooledCount());
    
    //temp object to get spool data before 
    SpoolConf conf;
    m_pFQueSpool->getUserData(&conf, sizeof(conf));

    if (conf.lastSpoolState != cgSpoolInactive &&
        conf.lastSpoolState != cgSpoolPowerOn)
    {
        m_Conf = conf;

        //restore the previous SpoolState from file queue.
        switchTo(m_Conf.lastSpoolState);
                
        setSpoolUnloadSubstate(cgNoSpoolOutput);

        if (m_pFQueSpool->isFull())
        {
            setSpoolLoadSubstate(cgSpoolFull);
        }
        else
        {
            setSpoolLoadSubstate(cgSpoolNotFull);
        }
    }
    else
    {
        switchTo(cgSpoolInactive);
    }

    updateSpoolStatesData(conf);
}

void SMSpool::spoolSECSMsg(const ASMsg& msg) 
throw (CGEMErr)
{
    if (getSpoolConfig() == cgSpoolEnabled)
    {
        //we need to check if GemSpoolLoadSubstate  is SpoolNotFull
        //then if there is no more space in the spool file, we will set
        //the GemSpoolFullTime to the current date and time and check if 
        //GemOverWriteSpool is set, then we will overwrite the spool 
        //with new messages, otherwise the message will be discarded

        if (m_pFQueSpool->isFull() && 
            getSpoolLoadSubstate() == cgSpoolNotFull)
        {
            SECS_U1 val = 7; //7 - full
            m_pDrv->getCfg()->setVarValue("GemSpoolLoadSubstate", &val);

            //GET the GemDateTime variable value
            SECS_COUNT nCount = m_pDrv->getCfg()->getVarValue("GemDateTime", 
                m_Conf.szSpoolFullTime);
            
            m_Conf.szSpoolFullTime[nCount] = '\0';

            m_pDrv->getCfg()->setVarValue("GemSpoolFullTime", 
                m_Conf.szSpoolFullTime, strlen(m_Conf.szSpoolFullTime));
        }

        bool bAllowToSpool = false;

        if (getSpoolLoadSubstate() == cgSpoolNotFull)
        {
            //if spool is not full, we allow to put the message to the spool
            bAllowToSpool = true;
        }
        else
        {
            //if spool is full, we allow to put the message to the spool
            //only in overwrite mode, but if GemOverWriteSpool variable is set
            //to true
            if (getOverwriteSpool())
            {
                bAllowToSpool = true;
            }
        }

        if (bAllowToSpool)
        {
            bool bSpoolable = false;
            getSpoolFor(msg.getHeader().S, 
                        msg.getHeader().F, 
                        bSpoolable);

            if (bSpoolable)
            {
                //we store the SECS message in the FileQueue in the
                //following format:
                // 1 - Header: AsMsg::Hdr structure
                // 2 - Actual length of data of SECS message 
                //     unsigned long
                // 3 - Content of data of SECS message
                unsigned long ulBufLen = sizeof(ASMsg::HDR) + 
                    sizeof(unsigned long) + 
                    msg.getDataC()->GetActualLength();

                char* pBuf  = new char[ulBufLen];
                char* pNext = pBuf;
                memcpy(pNext, &msg.getHeader(), sizeof(ASMsg::HDR));

                //go next
                pNext += sizeof(ASMsg::HDR);

                unsigned long uiDataBufLen =  msg.getDataC()->GetActualLength();
                memcpy(pNext, &uiDataBufLen, sizeof(unsigned long));

                //go next
                pNext += sizeof(unsigned long);
                memcpy(pNext, msg.getDataC()->GetBuffer(), 
                    msg.getDataC()->GetActualLength());

                {
                    MutexLock lock(m_mutQue);
                    m_pFQueSpool->push(pBuf, ulBufLen); 
                }

                delete[] pBuf;

                //we need to change two variables GemSpoolCountActual and
                //GemSpoolCountTotal according to  current situation

                m_Conf.ulSpoolCounActual = m_pFQueSpool->getItemsActualCount();
                m_pDrv->getCfg()->setVarValue("GemSpoolCountActual", 
                    &m_Conf.ulSpoolCounActual);

                ++m_Conf.ulSpoolCounTotal;
                m_pDrv->getCfg()->setVarValue("GemSpoolCountTotal", 
                    &m_Conf.ulSpoolCounTotal);

                storeSpoolStatesData();
            }
        }
    }
}

eCGStateErr SMSpool::activate()
throw (CGEMErr)
{
    eCGStateErr ret = cgSE_Unknown;

    if (getSpoolConfig() == cgSpoolEnabled)
    {
        ret = switchTo(cgSpoolActive);

        if (ret == cgSE_OK)
        {
        
            SECS_U1 val = 5; //no spool output
            m_pDrv->getCfg()->setVarValue("GemSpoolUnloadSubstate", &val);

            val = 6; //6 - not full
            m_pDrv->getCfg()->setVarValue("GemSpoolLoadSubstate", &val);

            m_Conf.ulSpoolCounActual = 0;
            //m_Conf.ulSpoolCounTotal = 0;

            SECS_COUNT nCount = m_pDrv->getCfg()->getVarValue("GemDateTime", 
                m_Conf.szSpoolStartTime);
            m_Conf.szSpoolStartTime[nCount] = '\0';
            
            val = 0;
            m_pDrv->getCfg()->getVarValue("GemTimeFormat", &val);
            if (val == 0)
            {
                //48 - ASCII 0 code
                memset(m_Conf.szSpoolFullTime, 48, 12);
            }
            else
            {
                //48 - ASCII 0 code
                memset(m_Conf.szSpoolFullTime, 48, 16);
            }

            SECS_B ACKC6 = 0;
            m_pDrv->getCfg()->setEvent("GemSpoolingActivated", ACKC6);

            updateSpoolStatesData(m_Conf);
            storeSpoolStatesData();
        }
    }
    else
    {
        ret = cgSE_OK;
    }

    return ret;
}

eCGStateErr SMSpool::deactivate(bool bPurge)
throw (CGEMErr)
{
    eCGStateErr ret = cgSE_Unknown;

    if (bPurge)
    {
        ret = switchTo(cgPurgeSpool);

        if (ret == cgSE_OK)
        {
            {
                MutexLock lock(m_mutQue);
                //purging the spool

                while (m_pFQueSpool->getItemsActualCount() != 0)
                {
                    //remove the message from the FileQueue
                    m_pFQueSpool->pop();
                }
            }

            ret = switchTo(cgSpoolInactive);

            if(ret == cgSE_OK)
            {
                deactivateSpoolAndUpdate();
            }

            storeSpoolStatesData();
        }
    }
    else
    {
        //since message transmit can take long time, we create a thread
        // which will transfer all messages
        try
        {
            if (m_thTransmit)
            {
                delete m_thTransmit;
                m_thTransmit = NULL;
            }

            m_thTransmit = new Thread(processTransmit, this);
            ret =  cgSE_OK;

        }
        catch(SyncErr& SErr)
        {
            std::string sErrDesc;
            format(sErrDesc, "Error creating processTransmit thread: %s",
                SErr.what());
            m_pDrv->onError("SpoolSM", sErrDesc.c_str());                
            ret =  cgSE_SysError;
        }
    }
    return ret;
}

bool SMSpool::canSwitchTo(eCGSpoolState SpoolState)
{
    bool bRet = false;

    switch(SpoolState) 
    {
    case cgSpoolPowerOn:
        {
            //we never can switch to this state,
        }
        break;

    case cgSpoolInactive:
        {
            if (m_CurSpoolState == cgSpoolPowerOn ||
                m_CurSpoolState == cgPurgeSpool ||
                m_CurSpoolState == cgTransmitSpool)
            {
                bRet = true;
            }
        }
        break;

    case cgSpoolActive:
        {
            if (m_CurSpoolState == cgSpoolPowerOn ||
                m_CurSpoolState == cgSpoolInactive)
            {
                bRet = true;
            }
        }
        break;

    case cgSpoolNotFull:
        {
            if (m_CurSpoolState == cgSpoolActive   ||
                m_CurSpoolState == cgSpoolInactive)
            {
                bRet = true;
            }
        }
        break;

    case cgSpoolFull:
        {
            if (m_CurSpoolState == cgSpoolActive   ||
                m_CurSpoolState == cgSpoolNotFull)
            {
                bRet = true;
            }
        }
        break;

    case cgPurgeSpool:
        {
            if (m_CurSpoolState == cgSpoolActive ||
                m_CurSpoolState == cgSpoolInactive   ||
                m_CurSpoolState == cgNoSpoolOutput)
            {
                bRet = true;
            }
        }
        break;

    case cgTransmitSpool:
        {
            if (m_CurSpoolState == cgSpoolActive ||
                m_CurSpoolState == cgSpoolInactive   ||
                m_CurSpoolState == cgNoSpoolOutput)
            {
                bRet = true;
            }
        }
        break;

    case cgNoSpoolOutput:
        {
            if (m_CurSpoolState == cgSpoolActive   ||
                m_CurSpoolState == cgSpoolInactive   ||
                m_CurSpoolState == cgTransmitSpool ||
                m_CurSpoolState == cgSpoolPowerOn)
            {
                bRet = true;
            }
        }
        break;

    default:
        break;
    }

    return bRet;
}

eCGStateErr SMSpool::switchTo(eCGSpoolState SpoolState)
{
    eCGStateErr ret = cgSE_Unknown;
    if (canSwitchTo(SpoolState))
    {
        //equipment is accepted the state change
        m_PrevSpoolState = m_CurSpoolState;   
        m_CurSpoolState  = SpoolState;

        if (SpoolState == cgSpoolInactive ||
            SpoolState == cgSpoolActive)
        {
            try
            {
                m_pDrv->getCfg()->setVarValue("GemSpoolState", 
                    &m_CurSpoolState);
            }
            catch (CGEMErr& GErr)
            {
                m_pDrv->onError("SMSpool", GErr.what());
                ret = cgSE_VarSetErr;
            }
        }
        else if (SpoolState == cgPurgeSpool ||
                 SpoolState == cgTransmitSpool ||
                 SpoolState == cgNoSpoolOutput)
        {
            try
            {
                setSpoolUnloadSubstate(m_CurSpoolState);
            }
            catch (CGEMErr& GErr)
            {
                m_pDrv->onError("SMSpool", GErr.what());
                ret = cgSE_VarSetErr;
            }
        }
        else
        {   
            try
            {
                setSpoolLoadSubstate(m_CurSpoolState);
            }
            catch (CGEMErr& GErr)
            {
                m_pDrv->onError("SMSpool", GErr.what());
                ret = cgSE_VarSetErr;
            }
        }

        //notify user application
        m_pDrv->onSpoolStateChange(m_CurSpoolState, 
            SpoolState);

        ret = cgSE_OK;
    }
    else
    {
        ret = cgSE_Rejected;
    }

    return ret;
}

eCGSpoolErr SMSpool::checkS(unsigned char S)
{
    eCGSpoolErr ret = cgSP_OK;

    if (S >= MAX_STREAMS_COUNT)
    {
        ret = cgSP_UNKNOWN_STREAM;
    }
    else if (S == 0 || S == 1 || S == 9)
    {
        ret = cgSP_NOT_ALLOWED_STREAM;
    }

    return ret;
}

eCGSpoolErr SMSpool::checkSF(unsigned char S, 
                             unsigned char F)
{
    eCGSpoolErr ret = checkS(S);

    if (ret == cgSP_OK)
    {
        if ((F & 1) == 0)
        {
            ret = cgSP_SECONDARY_FUNC;
        }
    }

    return ret;
}

eCGSpoolErr SMSpool::setSpoolFor(unsigned char S, 
                                 unsigned char F, 
                                 bool bOn) 
throw (CGEMErr)
{
    eCGSpoolErr ret = checkSF(S, F);    

    if (ret == cgSP_OK)
    {
        //in order to determine which element of array
        //stores the needed function of spool we use 
        //the following formula: S * MAX_UINT_PER_STREAM + F / 32
        //because the function number can be a value from 0 to 255
        //we need 256/32 = MAX_UINT_PER_STREAM unsigned int(s) to 
        //represent all possible function values (0 to 255).
        int iIndex = S * MAX_UINT_PER_STREAM + F / 32;

        if (bOn)
        {
            //in order to set the filter, we set to 1 the
            //m_Conf.arrSpoolSF[iIndex] element's F % 32 bit
            m_Conf.arrSpoolSF[iIndex] |= (1 << F % 32);
        }
        else
        {
            //in order to remove the filter, we set to 0 the
            //m_Conf.arrSpoolSF[iIndex] element's F % 32 bit
            m_Conf.arrSpoolSF[iIndex] &= ~(1 << F % 32);
        }

        //then we need to update the current configuration in the 
        //spool file.
        storeSpoolStatesData();
    }

    return ret;
}

eCGSpoolErr SMSpool::setSpoolForStream(unsigned char S, 
                                       bool bOn)
throw (CGEMErr)
{
    eCGSpoolErr ret = checkS(S);    

    if (ret == cgSP_OK)
    {
        memset(&m_Conf.arrSpoolSF[S * MAX_UINT_PER_STREAM], 
            bOn ? 0xFFFFFFFF : 0, MAX_UINT_PER_STREAM);
        storeSpoolStatesData();
    }

    return ret;
}

void SMSpool::setSpoolForAll(bool bOn) 
throw (CGEMErr)
{
    memset(m_Conf.arrSpoolSF, bOn ? 0xFFFFFFFF : 0, 
        sizeof(m_Conf.arrSpoolSF));
    storeSpoolStatesData();
}

eCGSpoolErr SMSpool::getSpoolFor(unsigned char S, 
                                 unsigned char F, 
                                 bool& bOn)
{
    eCGSpoolErr ret = checkSF(S, F);    

    if (ret == cgSP_OK)
    {
        bOn = ((m_Conf.arrSpoolSF[S * MAX_UINT_PER_STREAM + F / 32] & 
            (1 << F % 32)) != 0);
    }

    return ret;
}

eCGSpoolConfig SMSpool::getSpoolConfig() const
throw (CGEMErr)
{
    SECS_U1 ret = 0;
    m_pDrv->getCfg()->getVarValue("GemConfigSpool", &ret);  

    return (eCGSpoolConfig)ret;
}

void SMSpool::setSpoolConfig(eCGSpoolConfig SpoolConf)
throw (CGEMErr)
{
    m_pDrv->getCfg()->setVarValue("GemConfigSpool", &SpoolConf);
}

SECS_U4 SMSpool::getMaxSpoolTransmit() const
throw (CGEMErr)
{
    SECS_U4 ret = 0;
    m_pDrv->getCfg()->getVarValue("GemMaxSpoolTransmit", &ret);  

    return ret;
}

void SMSpool::setMaxSpoolTransmit(SECS_U4 uiMaxSpoolTransmit)
throw (CGEMErr)
{
    m_pDrv->getCfg()->setVarValue("GemMaxSpoolTransmit", 
        &uiMaxSpoolTransmit);
}

bool SMSpool::getOverwriteSpool() const
throw (CGEMErr)
{
    bool ret = false;
    m_pDrv->getCfg()->getVarValue("GemOverwriteSpool", &ret);

    return ret;
}

void SMSpool::setOverwriteSpool(SECS_BOOL bOverwriteSpool)
throw (CGEMErr)
{
    m_pDrv->getCfg()->setVarValue("GemOverwriteSpool", 
        &bOverwriteSpool);
}

void SMSpool::getSpoolStartTime(std::string& sSpoolStartTime) const
throw (CGEMErr)
{
    char buf[MAX_TIMESTAMP_STR + 1];
    SECS_COUNT nCount = m_pDrv->getCfg()->getVarValue("GemSpoolStartTime", buf);
    buf[nCount] = '\0';

    sSpoolStartTime = buf;
}

void SMSpool::getSpoolFullTime(std::string& sSpoolFullTime) const
throw (CGEMErr)
{
    char buf[MAX_TIMESTAMP_STR + 1];
    SECS_COUNT nCount = m_pDrv->getCfg()->getVarValue("GemSpoolFullTime", buf);
    buf[nCount] = '\0';

    sSpoolFullTime = buf;
}

SECS_U4 SMSpool::getSpoolCountActual() const
throw (CGEMErr)
{
    SECS_U4 ret = 0;
    m_pDrv->getCfg()->getVarValue("GemSpoolCountActual", &ret);

    return ret;
}

SECS_U4 SMSpool::getSpoolCountTotal() const
throw (CGEMErr)
{
    SECS_U4 ret = 0;
    m_pDrv->getCfg()->getVarValue("GemSpoolCountTotal", &ret);

    return ret;
}

eCGSpoolState SMSpool::getSpoolState() const 
throw (CGEMErr)
{   
    return m_CurSpoolState;
}

void SMSpool::setSpoolState(eCGSpoolState state) 
throw(CGEMErr)
{
    if (state == cgSpoolActive ||
        state == cgSpoolInactive)
    {
        SECS_U1 ret = (SECS_U1)state;
        m_pDrv->getCfg()->setVarValue("GemSpoolState", &ret);
    }
    else
    {
        throw CGEMErr("Unable to set spool state,"
            " incorrect state is given!");
    }
}

eCGSpoolState SMSpool::getSpoolLoadSubstate() const 
throw (CGEMErr)
{
    SECS_U1 ret = 0;
    m_pDrv->getCfg()->getVarValue("GemSpoolLoadSubstate", &ret);
    return (eCGSpoolState)ret;
}

void SMSpool::setSpoolLoadSubstate(eCGSpoolState state) 
throw(CGEMErr)
{
    if (state == cgSpoolNotFull ||
        state == cgSpoolFull)
    {
        SECS_U1 ret = (SECS_U1)state;
        m_pDrv->getCfg()->setVarValue("GemSpoolLoadSubstate", &ret);
    }
    else
    {
        throw CGEMErr("Unable to set spool load substate,"
            " incorrect state is given!");
    }
}

eCGSpoolState SMSpool::getSpoolUnloadSubstate() const 
throw (CGEMErr)
{
    SECS_U1 ret = 0;
    m_pDrv->getCfg()->getVarValue("GemSpoolUnloadSubstate", &ret);
    return (eCGSpoolState)ret;
}

void SMSpool::setSpoolUnloadSubstate(eCGSpoolState state) 
throw(CGEMErr)
{
    if (state == cgNoSpoolOutput ||
        state == cgPurgeSpool ||
        state == cgTransmitSpool)
    {
        SECS_U1 ret = (SECS_U1)state;
        m_pDrv->getCfg()->setVarValue("GemSpoolUnloadSubstate", &ret);
    }
    else
    {
        throw CGEMErr("Unable to set spool unload substate,"
            " incorrect state is given!");
    }
}

void SMSpool::storeSpoolStatesData()
throw(CGEMErr)
{
    MutexLock lock(m_mutQue);
    m_Conf.lastSpoolState = getSpoolState();
    m_pFQueSpool->setUserData(&m_Conf, sizeof(m_Conf));
}

void SMSpool::updateSpoolStatesData(SpoolConf& spoolConf) 
throw (CGEMErr)
{
    char szZeroTime[MAX_TIMESTAMP_STR + 1] = "0000000000000000";
    const char* pszTime = NULL;

    SECS_U1 val = 0;
    m_pDrv->getCfg()->getVarValue("GemTimeFormat", &val);
    if (val == 0)
    {
        szZeroTime[MIN_TIMESTAMP_STR] = '\0';
    }
    
    pszTime = spoolConf.szSpoolStartTime;
    if(strlen(spoolConf.szSpoolStartTime) == 0)
    {
        pszTime = szZeroTime;
    }
    
    m_pDrv->getCfg()->setVarValue("GemSpoolStartTime", 
        pszTime, strlen(pszTime));

    pszTime = spoolConf.szSpoolFullTime;
    if(strlen(spoolConf.szSpoolFullTime) == 0)
    {
        pszTime = szZeroTime;
    }

    m_pDrv->getCfg()->setVarValue("GemSpoolFullTime", 
        pszTime, strlen(pszTime));
    
    m_pDrv->getCfg()->setVarValue("GemSpoolCountActual", 
        &spoolConf.ulSpoolCounActual);

    m_pDrv->getCfg()->setVarValue("GemSpoolCountTotal", 
        &spoolConf.ulSpoolCounTotal);
}

void* SMSpool::processTransmit(void* pvParam)
{
    SMSpool* pSMSpool = static_cast<SMSpool*>(pvParam);
    assert(pSMSpool != NULL);
    
    pSMSpool->transmitSpoolContent();

    return 0;
}

void SMSpool::transmitSpoolContent()
{
    char* pBuf = NULL;
    try
    {
        eCGStateErr ret = switchTo(cgTransmitSpool);
        if (ret == cgSE_OK)
        {
            SECS_U4 uiMaxSpoolTransmit = getMaxSpoolTransmit();
            SECS_U4 uiCount = 0;
            
            while (m_pFQueSpool->getItemsActualCount() != 0 &&
                m_bExit != true)
            {
                if (uiMaxSpoolTransmit)
                {
                    //we need to transmit only MaxSpoolTransmit messages
                    if (uiCount == uiMaxSpoolTransmit)
                    {
                        break;
                    }
                }

                ASMsg msgSend;
                ASMsg msgRecv;

                {
                    MutexLock lock(m_mutQue);

                    //get the top element of FileQueue
                    FileQueue::ItemHeader ihdr;
                    m_pFQueSpool->topInfo(ihdr);

                    pBuf = new char[ihdr.ulDataActualSize];

                    char* pNext = pBuf;
                    m_pFQueSpool->topData(pBuf, ihdr.ulDataActualSize);

                    //fill the sendMsg structure
                    ASMsg::HDR tempHDR;
                    memcpy(&tempHDR, pNext, sizeof(ASMsg::HDR));
                    msgSend.setHeader(tempHDR);
                    pNext += sizeof(ASMsg::HDR);

                    unsigned long ulDataBufLen = 0;
                    memcpy(&ulDataBufLen, pNext, sizeof(unsigned long));

                    pNext += sizeof(unsigned long);

                    msgSend.getData()->AttachBuffer((unsigned char*)(pNext), 
                        ulDataBufLen);
                }

                //message is ready to send
                int iRet = m_pDrv->sendSECSMsgWOCheck(msgSend, msgRecv);
                
                delete[] pBuf;
                pBuf = NULL;
                
                if(iRet == SM_OK)
                {
                    ret = cgSE_OK;

                    //remove the message from the FileQueue if everything is OK
                    m_pFQueSpool->pop();

                    --m_Conf.ulSpoolCounActual;
                    m_pDrv->getCfg()->setVarValue("GemSpoolCountActual", 
                        &m_Conf.ulSpoolCounActual);
                    
                    ++uiCount;
                }
                else
                {
                    std::string sErrMsg;
                    format(sErrMsg, "Spool message send returned: %s",
                        CGStatesDesc::getSMStatDesc((eSMStat)iRet));
                    m_pDrv->onError("SpoolSM", sErrMsg.c_str());

                    SECS_B ACKC6 = 0;
                    m_pDrv->getCfg()->setEvent("GemSpoolTransmitFailure",
                        ACKC6);

                    ret = cgSE_MsgSendErr;
                    break;
                }
            }

            if (m_pFQueSpool->getItemsActualCount() == 0)
            {
                deactivateSpoolAndUpdate();
            }
            else
            {
                ret = switchTo(cgNoSpoolOutput);
            }

            storeSpoolStatesData();
        }       
    }
    catch(CGEMErr& GErr)
    {
        std::string sErrMsg;
        format(sErrMsg, "Error while spool transfer: %s",
            GErr.what());
        m_pDrv->onError("SpoolSM", sErrMsg.c_str());
    }
    catch(SECSError::SECS_error& MErr)
    {
        std::string sErrMsg;
        format(sErrMsg, "Error while spool transfer: %s",
            MErr.ExDescription());
        m_pDrv->onError("SpoolSM", sErrMsg.c_str());
    }

    delete[] pBuf;
}

void SMSpool::deactivateSpoolAndUpdate()
{
    switchTo(cgSpoolInactive);

    m_Conf.ulSpoolCounActual = 0;
    m_Conf.ulSpoolCounTotal = 0;

    SECS_U1 val = 0;
    m_pDrv->getCfg()->getVarValue("GemTimeFormat", &val);
    if (val == 0)
    {
        //48 - ASCII 0 code
        memset(m_Conf.szSpoolFullTime, 48, MIN_TIMESTAMP_STR);
        memset(m_Conf.szSpoolStartTime, 48, MIN_TIMESTAMP_STR);
    }
    else
    {
        //48 - ASCII 0 code
        memset(m_Conf.szSpoolFullTime, 48, MAX_TIMESTAMP_STR);
        memset(m_Conf.szSpoolStartTime, 48, MAX_TIMESTAMP_STR);
    }

    updateSpoolStatesData(m_Conf);

    SECS_B ACKC6 = 0;
    m_pDrv->getCfg()->setEvent("GemSpoolingDeactivated",
        ACKC6);
}
