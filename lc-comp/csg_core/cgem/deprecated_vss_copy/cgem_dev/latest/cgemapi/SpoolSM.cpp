//-----------------------------------------------------------------------------
//
//  Workfile:       SpoolSM.cpp
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia 2004
//
//  Version:        1.0
//
//  Date:           14/5/2004
//
//  Author:         Armen Margaryan
//
//  Description:    GEM Spool finite state model
//
//-----------------------------------------------------------------------------
//
//  Modification history:

//  Date:           23/3/2006
//  Author:         Armen Margaryan
//  Comment:        SpoolFullTime now reset to "0000000000000000".
//					SpoolCountActual contain right value when the sool 
//					becomes full.
//
//  Date:           22 May, 2005
//  Author:         Armen Margaryan
//  Comment:        switchTo() added m_mutSwitch mutex object to perform 
//                  thread-safe switch.
//
//  Date:           25/11/2004
//  Author:         Armen Margaryan
//  Comment:        checkS function is changed to forbid spooling of Stream
//					9 messages
//
//  Date:           14/5/2004
//  Author:         Armen Margaryan
//  Comment:        Initial submission
//
//-----------------------------------------------------------------------------

#include "SpoolSM.h"

#include "EquipDrvMgr.h"
#include "RC2Equip.h"

SpoolSM::SpoolSM()
{
    m_CurSpoolState    = cgSpoolPowerOn;
    m_thTransmitThread = NULL;

    memset(&m_Conf, 0, sizeof(m_Conf));

    for (int i = 0; i < MAX_STREAMS_COUNT * MAX_UINT_PER_STREAM; ++i)
    {
        //all bits to 1
        m_Conf.arrSpoolSF[i] = 0xFFFFFFFF;
    }

    m_bExit = false;
}

SpoolSM::~SpoolSM()
{
    terminate();   
}

void SpoolSM::terminate()
{
    if (!m_bExit)
    {
        m_bExit = true;
        
        if (m_thTransmitThread)
        {
            delete m_thTransmitThread;
            m_thTransmitThread = NULL;
        }
    }
}

bool SpoolSM::canSwitchTo(eCGSpoolState SpoolState)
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
                m_CurSpoolState == cgTransmitSpool)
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

eCGStateErr SpoolSM::switchTo(eCGSpoolState SpoolState)
{
    eCGStateErr ret = cgSE_Unknown;
    
    m_mutSwitch.lock();

    if (canSwitchTo(SpoolState))
    {
        //by default we suppose that equipment accepts the 
        //state change
        
        RC2Equip* pRCEquip = m_pDrvMgr->getRC2();
        if (pRCEquip)
        {
            //notify user application
            pRCEquip->noteSpoolStateChange(m_CurSpoolState, SpoolState);
        }
        //equipment is accepted the state change
        m_PrevSpoolState = m_CurSpoolState;   
        m_CurSpoolState = SpoolState;
        
        if (SpoolState == cgSpoolInactive ||
            SpoolState == cgSpoolActive)
        {
            try
            {
                m_pDrvMgr->setVarValue("GemSpoolState", &m_CurSpoolState);
            }
            catch (CGEMErr& E)
            {
                m_pDrvMgr->getLog()->add(PrgError, "SpoolSM", E.what());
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
            catch (CGEMErr& E)
            {
                m_pDrvMgr->getLog()->add(PrgError, "SpoolSM", E.what());
                ret = cgSE_VarSetErr;
            }
        }
        else
        {   
            try
            {
                setSpoolLoadSubstate(m_CurSpoolState);
            }
            catch (CGEMErr& E)
            {
                m_pDrvMgr->getLog()->add(PrgError, "SpoolSM", E.what());
                ret = cgSE_VarSetErr;
            }
        }
        ret = cgSE_OK;
    }
    else
    {
        ret = cgSE_Rejected;
    }

    m_mutSwitch.unlock();
    
    return ret;
}

eCGStateErr SpoolSM::init()
{
    eCGStateErr ret = cgSE_Unknown;
    DrvCfgItem* pDrvCfg = m_pDrvMgr->getConfig().getDrvCfg();

    std::string sFileName = m_pDrvMgr->getRTPath() + SPOOLNVM_FILE;
    
    eFQErr status = m_fqueSpool.init(sFileName.c_str(), 
        pDrvCfg->getSECSMsgBufferSize(), 
        pDrvCfg->getMaxSpooledCount());
    
    if (status == FQ_OK)
    {
        if (m_fqueSpool.getItemsActualCount())
        {
            //there is an item in the spool exist, so 
            //the spool was previously activated

            status = m_fqueSpool.getUserData(&m_Conf, sizeof(m_Conf));

            if(status == FQ_OK)
            {
                //restore the prevoius SpoolState from file queue.
                switchTo(m_Conf.lastSpoolState);

                try
                {
                    setSpoolUnloadSubstate(cgNoSpoolOutput);
                }
                catch (CGEMErr& E)
                {
                    m_pDrvMgr->getLog()->add(PrgError, "SpoolSM", E.what());
                    ret = cgSE_VarSetErr;
                }

                try
                {
                    if (m_fqueSpool.isFull())
                    {
                        setSpoolLoadSubstate(cgSpoolFull);
                    }
                    else
                    {
                        setSpoolLoadSubstate(cgSpoolNotFull);
                    }
                    
                }
                catch (CGEMErr& E)
                {
                    m_pDrvMgr->getLog()->add(PrgError, "SpoolSM", E.what());
                    ret = cgSE_VarSetErr;
                }

                updateSpoolStatesData();
                ret = cgSE_OK;
            }
        }
        else
        {
            switchTo(cgSpoolInactive);
            updateSpoolStatesData();

            ret = cgSE_OK;
        }
    }
    
    if (status != FQ_OK)
    {
        m_pDrvMgr->getLog()->add(PrgError, 
            "SpoolSM", FileQueue::getErrorDesc(status));
        
        ret = cgSE_NVMEror;    
    }
    
    m_bExit = false;
    
    return ret;   
}

void SpoolSM::spoolSECSMsg(const ASMsg& msg) 
throw (CGEMErr)
{
    if (getSpoolConfig() == cgSpoolEnabled)
    {
        //we need to check if GemSpoolLoadSubstate  is SpoolNotFull
        //then if there is no more space in the spool file, we will set
        //the GemSpoolFullTime to the current date and time and check if 
        //GemOverWriteSpool is set, then we will overwrite the spool 
        //with new messages, otherwise the message will be discarded

        if (m_fqueSpool.isFull() && 
            getSpoolLoadSubstate() == cgSpoolNotFull)
        {
            SECS_U1 val = 7; //7 - full
            m_pDrvMgr->getConfig().setVarValue("GemSpoolLoadSubstate", &val);

             const char* pszTime = m_pDrvMgr->getTIME(); //current time

             m_pDrvMgr->getConfig().setVarValue("GemSpoolFullTime", 
                pszTime, strlen(pszTime));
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
            getSpoolFor(msg.hdr.S, msg.hdr.F, bSpoolable);
            
            if (bSpoolable)
            {
                //we store the SECS message in the FileQueue in the
                //following format:
                // 1 - Header: AsMsg::Hdr structure
                // 2 - Actual length of data of SECS message (uint32)
                // 3 - Content of data of SECS message
                uint32 uiBufLen = sizeof(ASMsg::Hdr) + sizeof(uint32) + 
                    msg.data.GetActualLength();

                char* pBuf = new char[uiBufLen];
                char* pNext = pBuf;
                memcpy(pNext, &msg.hdr, sizeof(ASMsg::Hdr));

                //go next
                pNext += sizeof(ASMsg::Hdr);

                uint32 uiDataBufLen =  msg.data.GetActualLength();
                memcpy(pNext, &uiDataBufLen, sizeof(uint32));

                //go next
                pNext += sizeof(uint32);
                memcpy(pNext, msg.data.GetBuffer(), msg.data.GetActualLength());

                m_mutQue.lock();

                m_fqueSpool.push(pBuf, uiBufLen);

                m_mutQue.unlock();

                delete[] pBuf;

                //we need to change two variables GemSpoolCountActual and
                //GemSpoolCountTotal according to  current situation

				//amargary 23/3/2006
                /*
				if(!m_fqueSpool.isFull())
                {
                    ++m_Conf.uiSpoolCounActual;
                    m_pDrvMgr->getConfig().setVarValue("GemSpoolCountActual", 
                        &m_Conf.uiSpoolCounActual);
                }
				*/

				m_Conf.uiSpoolCounActual = m_fqueSpool.getItemsActualCount();
                m_pDrvMgr->getConfig().setVarValue("GemSpoolCountActual", 
                    &m_Conf.uiSpoolCounActual);

                ++m_Conf.uiSpoolCounTotal;
                m_pDrvMgr->getConfig().setVarValue("GemSpoolCountTotal", 
                    &m_Conf.uiSpoolCounTotal);
                
            }
        }
    }
}

eCGStateErr SpoolSM::activate()
throw (CGEMErr)
{
    eCGStateErr ret = cgSE_Unknown;

    if (getSpoolConfig() == cgSpoolEnabled)
    {

        ret = switchTo(cgSpoolActive);

        if (ret == cgSE_OK)
        {
            try
            {
                SECS_U1 val = 5; //no spool output
                m_pDrvMgr->setVarValue("GemSpoolUnloadSubstate", &val);

                val = 6; //6 - not full
                m_pDrvMgr->getConfig().setVarValue("GemSpoolLoadSubstate", &val);

                m_Conf.uiSpoolCounActual = 0;
                m_Conf.uiSpoolCounTotal = 0;

                m_pDrvMgr->getConfig().setVarValue("GemSpoolCountActual", 
                    &m_Conf.uiSpoolCounActual);

                m_pDrvMgr->getConfig().setVarValue("GemSpoolCountTotal", 
                    &m_Conf.uiSpoolCounTotal);

                const char* pszTime = m_pDrvMgr->getTIME(); //current time
                m_pDrvMgr->getConfig().setVarValue("GemSpoolStartTime", 
                    pszTime, strlen(pszTime));
            
                val = 0;
                m_pDrvMgr->getConfig().getVarValue("GemDateTimeFormat", &val);

                char szZeroTime[17] = "0000000000000000";

                if (val == 0)
                {
					szZeroTime[12] = '\0';

                    //12 byte format is used
                    m_pDrvMgr->getConfig().setVarValue("GemSpoolFullTime", 
                        szZeroTime, 12);
                }
                else
                {
					szZeroTime[16] = '\0';

                    //16 byte format is used
                    m_pDrvMgr->getConfig().setVarValue("GemSpoolFullTime", 
                        szZeroTime, 16);
                }

                m_pDrvMgr->setEvent("GemSpoolingActivated");
            }
            catch (CGEMErr& E)
            {
                m_pDrvMgr->getLog()->add(PrgError, "SpoolSM", E.what());
                ret = cgSE_VarSetErr;
            }

            updateSpoolStatesData();

        }
    }
    else
    {
        ret = cgSE_OK;
    }

    return ret;
}

eCGStateErr SpoolSM::deactivate(bool bPurge)
throw (CGEMErr)
{
    eCGStateErr ret = cgSE_Unknown;

    if (getSpoolConfig() == cgSpoolEnabled)
    {

        if (bPurge)
        {
            ret = switchTo(cgPurgeSpool);

            if (ret == cgSE_OK)
            {
                m_mutQue.lock();
                //purging the spool
                
				while (m_fqueSpool.getItemsActualCount() != 0)
				{
					//remove the message from the FileQueue
					m_fqueSpool.pop();
				}

                m_mutQue.unlock();
                
                ret = switchTo(cgSpoolInactive);

                m_pDrvMgr->setEvent("GemSpoolingDeactivated");

                m_Conf.uiSpoolCounActual = 0;
                m_Conf.uiSpoolCounTotal = 0;

                m_pDrvMgr->getConfig().setVarValue("GemSpoolCountActual", 
                    &m_Conf.uiSpoolCounActual);

                m_pDrvMgr->getConfig().setVarValue("GemSpoolCountTotal", 
                    &m_Conf.uiSpoolCounTotal);

                updateSpoolStatesData();
            }
        }
        else
        {
            //since message transmit can take long time, we create a thread
            // which will transfer all messages
            try
            {
                if (m_thTransmitThread)
                {
                    delete m_thTransmitThread;
                    m_thTransmitThread = NULL;
                }
                
                m_thTransmitThread = new Thread(processTransmit, this);
                ret =  cgSE_OK;
            
            }
            catch(SyncError::ThreadCreationError)
            {
                m_pDrvMgr->getLog()->add(PrgError, "SpoolSM", 
                    "transmit thread creation error");                
            }
        }
    }
    else
    {
        ret = cgSE_OK;
    }
    return ret;
}

int SpoolSM::processTransmit(void* pvParam, Event* pEvent)
{
    SpoolSM* pSpoolSM = (SpoolSM*)pvParam;

    //wait before transfer
    pEvent->wait(500);

    eCGStateErr ret = pSpoolSM->switchTo(cgTransmitSpool);
    if (ret == cgSE_OK)
    {
      
        SECS_U4 uiMaxSpoolTransmit = pSpoolSM->getMaxSpoolTransmit();
        uint32 uiCount = 0;

        //for (uint32 i = 0; i < uiCount; ++i)
        while (pSpoolSM->m_fqueSpool.getItemsActualCount() != 0 &&
			   pSpoolSM->m_bExit != true)
        {
            if (uiMaxSpoolTransmit)
            {
                //we need to transmit only MaxSpoolTransmit messages
                if (uiCount == uiMaxSpoolTransmit)
                {
                    break;
                }
            }

            ASMsg sendMsg;
            ASMsg recvMsg;
            
            pSpoolSM->m_mutQue.lock();

            //get the top element of FileQueue
            FileQueue::ItemHeader ihdr;
            pSpoolSM->m_fqueSpool.topInfo(ihdr);

            char* pBuf = new char[ihdr.uiDataActualSize];

            char* pNext = pBuf;
            pSpoolSM->m_fqueSpool.topData(pBuf, ihdr.uiDataActualSize);
           
            //fill the sendMsg structure
            memcpy(&sendMsg.hdr, pNext, sizeof(ASMsg::Hdr));
            pNext += sizeof(ASMsg::Hdr);

            uint32 uidataBufLen = 0;
            memcpy(&uidataBufLen, pNext, sizeof(uint32));

            pNext += sizeof(uint32);
            
            sendMsg.data.AttachBuffer((unsigned char*)(pNext), uidataBufLen);

            try
            {
                //message is ready to send
                int iRet = pSpoolSM->m_pDrvMgr->sendSECSMsgWOCheck(sendMsg, recvMsg);
				if(iRet == MSG_SEND_OK)
				{
					ret = cgSE_OK;
				}
				else
				{
					ret = cgSE_MsgSendErr;
				}
            }
            catch(CGEMErr& E)
            {
                pSpoolSM->m_pDrvMgr->getLog()->add(PrgError, "SpoolSM", E.what());
                ret = cgSE_MsgSendErr;

                pSpoolSM->m_pDrvMgr->setEvent("GemSpoolTransmitFailure");
            }

            if (ret == cgSE_OK)
            {
                //remove the message from the FileQueue if everything is OK
                pSpoolSM->m_fqueSpool.pop();

                --(pSpoolSM->m_Conf.uiSpoolCounActual);
                pSpoolSM->m_pDrvMgr->getConfig().setVarValue("GemSpoolCountActual", 
                    &pSpoolSM->m_Conf.uiSpoolCounActual);
            }
            else
            {
                delete[] pBuf;
                break;
            }

            delete[] pBuf;

            pSpoolSM->m_mutQue.unlock();
            

            if (pEvent->wait(10))
            {
                //the thread should be terminated
                break;
            }

            ++uiCount;
        }

        if (pSpoolSM->m_fqueSpool.getItemsActualCount() == 0)
        {
            ret = pSpoolSM->switchTo(cgSpoolInactive);
            pSpoolSM->m_pDrvMgr->setEvent("GemSpoolingDeactivated");

            pSpoolSM->m_Conf.uiSpoolCounActual = 0;
            pSpoolSM->m_Conf.uiSpoolCounTotal = 0;

            pSpoolSM->m_pDrvMgr->getConfig().setVarValue("GemSpoolCountActual", 
                &pSpoolSM->m_Conf.uiSpoolCounActual);

            pSpoolSM->m_pDrvMgr->getConfig().setVarValue("GemSpoolCountTotal", 
                &pSpoolSM->m_Conf.uiSpoolCounTotal);

        }
        else
        {
            ret = pSpoolSM->switchTo(cgNoSpoolOutput);
        }

        pSpoolSM->updateSpoolStatesData();
    }    

    return 0;
}

eCGSpoolErr SpoolSM::checkS(unsigned char S)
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

eCGSpoolErr SpoolSM::checkSF(unsigned char S, unsigned char F)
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

eCGSpoolErr SpoolSM::setSpoolFor(unsigned char S, unsigned char F, bool bOn) 
throw (CGEMErr)
{
    eCGSpoolErr ret = checkSF(S, F);    

    if (ret == cgSP_OK)
    {
        //in order to determine which element of array
        //stores the needed function of spool we use 
        //the following formula: S * MAX_UINT_PER_STREAM + F / 32
        //because the function number can be a value from 0 to 255
        //we need 256/32 = MAX_UINT_PER_STREAM uints to represent 
        //all possible function values (0 to 255).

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
    }
    updateSpoolStatesData();

    return ret;
}

eCGSpoolErr SpoolSM::setSpoolForStream(unsigned char S, bool bOn)
throw (CGEMErr)
{
    eCGSpoolErr ret = checkS(S);    

    if (ret == cgSP_OK)
    {
        if (bOn)
        {
            for (int i = 0; i < MAX_UINT_PER_STREAM; ++i)
            {
                //all bits to 1
                m_Conf.arrSpoolSF[S * MAX_UINT_PER_STREAM + i] = 0xFFFFFFFF;
            }
        }
        else
        {
            for (int i = 0; i < MAX_UINT_PER_STREAM; ++i)
            {
                //all bits to 0
                m_Conf.arrSpoolSF[S * MAX_UINT_PER_STREAM + i] = 0;
            }
        }
    }

    updateSpoolStatesData();

    return ret;
}

void SpoolSM::setSpoolForAll(bool bOn) 
throw (CGEMErr)
{
    if (bOn)
    {
        for (int i = 0; i < MAX_STREAMS_COUNT * MAX_UINT_PER_STREAM; ++i)
        {
            //all bits to 1
            m_Conf.arrSpoolSF[i] = 0xFFFFFFFF;
        }
    }
    else
    {
        for (int i = 0; i < MAX_STREAMS_COUNT * MAX_UINT_PER_STREAM; ++i)
        {
            //all bits to 0
            m_Conf.arrSpoolSF[i] = 0;
        }
    }

    updateSpoolStatesData();
}

eCGSpoolErr SpoolSM::getSpoolFor(unsigned char S, unsigned char F, 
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

eCGSpoolConfig SpoolSM::getSpoolConfig() const
throw (CGEMErr)
{
    SECS_U1 ret = 0;
    m_pDrvMgr->getVarValue("GemConfigSpool", &ret);  
    
    return (eCGSpoolConfig)ret;
}

void SpoolSM::setSpoolConfig(eCGSpoolConfig SpoolConf)
throw (CGEMErr)
{
    m_pDrvMgr->setVarValue("GemConfigSpool", &SpoolConf);
}

SECS_U4 SpoolSM::getMaxSpoolTransmit() const
throw (CGEMErr)
{
    SECS_U4 ret = 0;
    m_pDrvMgr->getVarValue("GemMaxSpoolTransmit", &ret);  
    
    return ret;
}

void SpoolSM::setMaxSpoolTransmit(SECS_U4 uiMaxSpoolTransmit)
throw (CGEMErr)
{
    m_pDrvMgr->setVarValue("GemMaxSpoolTransmit", &uiMaxSpoolTransmit);
}

bool SpoolSM::getOverwriteSpool() const
throw (CGEMErr)
{
    bool ret = false;
    m_pDrvMgr->getVarValue("GemOverwriteSpool", &ret);

    return ret;
}

void SpoolSM::setOverwriteSpool(SECS_BOOL bOverwriteSpool)
throw (CGEMErr)
{
    m_pDrvMgr->setVarValue("GemOverwriteSpool", &bOverwriteSpool);
}

void SpoolSM::getSpoolStartTime(std::string& sSpoolStartTime) const
throw (CGEMErr)
{
    char buf[17];
    m_pDrvMgr->getVarValue("GemSpoolStartTime", buf);
        
    sSpoolStartTime = buf;
}

void SpoolSM::getSpoolFullTime(std::string& sSpoolFullTime) const
throw (CGEMErr)
{
    char buf[17];
    m_pDrvMgr->getVarValue("GemSpoolFullTime", buf);
        
    sSpoolFullTime = buf;
}

SECS_U4 SpoolSM::getSpoolCountActual() const
throw (CGEMErr)
{
    SECS_U4 ret = 0;
    m_pDrvMgr->getVarValue("GemSpoolCountActual", &ret);

    return ret;
}

SECS_U4 SpoolSM::getSpoolCountTotal() const
throw (CGEMErr)
{
    SECS_U4 ret = 0;
    m_pDrvMgr->getVarValue("GemSpoolCountTotal", &ret);

    return ret;
}

eCGSpoolState SpoolSM::getSpoolState() const 
throw (CGEMErr)
{
    SECS_U1 ret = 0;
    m_pDrvMgr->getVarValue("GemSpoolState", &ret);

    return (eCGSpoolState)ret;
}

void SpoolSM::setSpoolState(eCGSpoolState state) 
throw(CGEMErr)
{
    if (state == cgSpoolActive ||
        state == cgSpoolInactive)
    {
        SECS_U1 ret = (SECS_U1)state;
        m_pDrvMgr->setVarValue("GemSpoolState", &ret);
    }
    else
    {
        throw CGEMErr("Unable to set spool state, incorrect state is given");
    }
}

eCGSpoolState SpoolSM::getSpoolLoadSubstate() const 
throw (CGEMErr)
{
    SECS_U1 ret = 0;
    m_pDrvMgr->getVarValue("GemSpoolLoadSubstate", &ret);

    return (eCGSpoolState)ret;
}

void SpoolSM::setSpoolLoadSubstate(eCGSpoolState state) 
throw(CGEMErr)
{
    if (state == cgSpoolNotFull ||
        state == cgSpoolFull)
    {
        SECS_U1 ret = (SECS_U1)state;
        m_pDrvMgr->setVarValue("GemSpoolLoadSubstate", &ret);
    }
    else
    {
        throw CGEMErr("Unable to set spool load substate, incorrect state is given");
    }
}

eCGSpoolState SpoolSM::getSpoolUnloadSubstate() const 
throw (CGEMErr)
{
    SECS_U1 ret = 0;
    m_pDrvMgr->getVarValue("GemSpoolUnloadSubstate", &ret);

    return (eCGSpoolState)ret;
}

void SpoolSM::setSpoolUnloadSubstate(eCGSpoolState state) 
throw(CGEMErr)
{
    if (state == cgNoSpoolOutput ||
        state == cgPurgeSpool ||
        state == cgTransmitSpool)
    {
        SECS_U1 ret = (SECS_U1)state;
        m_pDrvMgr->setVarValue("GemSpoolUnloadSubstate", &ret);
    }
    else
    {
        throw CGEMErr("Unable to set spool unload substate, incorrect state is given");
    }
}

void SpoolSM::updateSpoolStatesData()
throw(CGEMErr)
{
    m_mutQue.lock();
    m_Conf.lastSpoolState = getSpoolState();
    //m_Conf.lastSpoolLoadSubstate = getSpoolLoadSubstate();
    //m_Conf.lastSpoolUnloadSubstate = getSpoolUnloadSubstate();
    
    

    m_pDrvMgr->getConfig().getVarValue("GemSpoolStartTime", m_Conf.szSpoolStartTime);
    m_pDrvMgr->getConfig().getVarValue("GemSpoolFullTime", m_Conf.szSpoolFullTime);

    eFQErr status = m_fqueSpool.setUserData(&m_Conf, sizeof(m_Conf));

    /*
    Logger::dbgAdd("*****SPOOL******\n", 
        "Last spool state    - %i\n" \
        "Spool full time     - %s\n" \
        "Spool start time    - %s\n" \
        "Spool count actual  - %u\n" \
        "Spool count total   - %u\n", 
        m_Conf.lastSpoolState,
        m_Conf.szSpoolFullTime,
        m_Conf.szSpoolStartTime,
        m_Conf.uiSpoolCounActual,
        m_Conf.uiSpoolCounTotal);
    */

    if(status != FQ_OK)
    {
        m_pDrvMgr->getLog()->add(PrgError, "SpoolSM", 
            FileQueue::getErrorDesc(status));
    }
    m_mutQue.unlock();
}


