//-----------------------------------------------------------------------------
//
//  Workfile:       UserMsg.cpp
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia 2004
//
//  Version:        1.0
//
//  Date:           2/5/2004
//
//  Author:         Armen Margaryan
//
//  Description:    Represents user-defined SECS and SML messages
//
//-----------------------------------------------------------------------------
//
//  Modification history:
//
//  Date:           2/5/2004
//  Author:         Armen Margaryan
//  Comment:        Initial submission
//
//-----------------------------------------------------------------------------

#include "UserMsg.h"
#include <assert.h>

UserMsg::UserMsg()
{

}

UserMsg::~UserMsg()
{

}

void UserMsg::secsOutputErr(Logger* pLogger, const ASMsg msgSend, 
                 const char* sEquipDesc, smError err)
{
    const char* pDesc =  HostDrvMgr::getSendErrorDesc(err);
    
    if (err != SendOk)
    {
        pLogger->add(PrgError, sEquipDesc, "S%uF%u %s %s",
            msgSend.hdr.S, msgSend.hdr.F, msgSend.hdr.W ? "W":"", pDesc);
    }
}

void UserMsg::secsOutputErrSML(Logger* pLogger, const char* pszSMLMessage, 
                 const char* sEquipDesc, smError err)
{
    const char* pDesc =  HostDrvMgr::getSendErrorDesc(err);
    
    if (err != SendOk)
    {
        try
        {
            pLogger->add(PrgError, sEquipDesc, "S%uF%u %s %s",
                CSMLMsg::GetStream(pszSMLMessage), 
                CSMLMsg::GetFunction(pszSMLMessage), 
                CSMLMsg::GetWBit(pszSMLMessage) ? "W":"", pDesc);
        }
        catch(SECSError::SML_error& se)
        {
            pLogger->add(PrgError, sEquipDesc, "Trying to send an incorrect SML msg: %s", 
                se.ExDescription());
        }
        
    }
}

int UserMsg::secsInitialProcess(void* pvParam, Event* pEvent)
{
    secsPurgeSpool(pvParam);
    secsGetPPList(pvParam);
    secsGetStates(pvParam);

    return 0;
}

int UserMsg::secsPurgeSpool(void* pvParam, Event* pEvent)
{
    HostCntl* pHostCntl = (HostCntl*)pvParam;

    if (pHostCntl)
    {
        ASMsg msgSend;
        ASMsg msgRecv;
        
        msgSend.hdr.S = 6;
        msgSend.hdr.F = 23;
        msgSend.hdr.W = 1;

        HostCfgItem* pCfg = (HostCfgItem*)pHostCntl->getConfig();
    
        SECS_U1 RSDC = 0; //transmit spool
        
        if(pCfg->getPurgeSpoolFlag())
        {
            RSDC = 1; //purge spool
        }
        
        msgSend.data.SetFirstValue(SEMI_U1, &RSDC, 1);
        
        smError err = pHostCntl->sendSECSMsg(msgSend, msgRecv);
        if (err != SendOk)
        {
            secsOutputErr(pHostCntl->getLogger(), msgSend, 
                pHostCntl->getDescription(), err);
        }
    }
    return 0;
}


int UserMsg::secsGetStates(void* pvParam, Event* pEvent)
{
    HostCntl* pHostCntl = (HostCntl*)pvParam;

    if (pHostCntl)
    {
        ASMsg msgSend;
        ASMsg msgRecv;
        
        msgSend.hdr.S = 1;
        msgSend.hdr.F = 3;
        msgSend.hdr.W = 1;
        
        HostCfgItem* pCfg = (HostCfgItem*)pHostCntl->getConfig();
        
        //WARNING : You must change the number of list 
        //elements according to requested variables count
        msgSend.data.SetFirstValue(SEMI_L, NULL, 2);
        
        VID varID = 0;
        
        //Process State
        varID = pCfg->getProcessState();
        msgSend.data.SetNextValue(SEMI_U4, &varID, 1);
        
        //Control State
        varID = pCfg->getControlState();
        msgSend.data.SetNextValue(SEMI_U4, &varID, 1);
    
        smError err = pHostCntl->sendSECSMsg(msgSend, msgRecv);
        if (err != SendOk)
        {
            secsOutputErr(pHostCntl->getLogger(), msgSend, 
                pHostCntl->getDescription(), err);
        }
        
        else
        {
            //process reply
            EquipInfo* pInfo = (EquipInfo*)pHostCntl->getUserData();
            if (pInfo != NULL)
            {
                //pInfo->lockUpdate();
                try
                {
                    SECS_COUNT nCount = msgRecv.data.GetFirstValue(SEMI_L, NULL);
                    if (nCount == 2)
                    {
                        // The first item should be Process State variable value (format A) 
                        // or (format U1)
                        if (msgRecv.data.GetNextDataType() == SEMI_A)
                        {
                            SECS_COUNT nLen = msgRecv.data.GetNextDataCount();
                            char* pszValue = new char[nLen + 1];
                            memset(pszValue, 0, nLen + 1);
                            msgRecv.data.GetNextValue(SEMI_A, pszValue);

                            pInfo->setProcessState(pszValue);

                            delete[] pszValue;
                        }
                        else if (msgRecv.data.GetNextDataType() == SEMI_U1)
                        {
                            SECS_U1 nVal = 0;
                            msgRecv.data.GetNextValue(SEMI_U1, &nVal);
                            
                            std::string sName;
                            pCfg->getProcessStateName(nVal, sName);
                            
                            //char buffer[20];
                            //sprintf(buffer, "%u", nVal);
                            pInfo->setProcessState(sName.c_str());
                        }

                        // The next item should be Control State variable value (format U1)
                        if (msgRecv.data.GetNextDataType() == SEMI_U1)
                        {
                            SECS_U1 nVal = 0;
                            msgRecv.data.GetNextValue(SEMI_U1, &nVal);
        
                            if (nVal == 4)
                                pInfo->setControlState("Local");
                            else if (nVal == 5)
                                pInfo->setControlState("Remote");
                            else
                                pInfo->setControlState("Unknown");
                        }
                    }
                }
                catch(SECSError::SECS_error)
                {
                    pHostCntl->getLogger()->add(PrgError, pHostCntl->getDescription(), 
                        "Error decoding S%uF%u", msgRecv.hdr.S, msgRecv.hdr.F);
                    ;//do noting
                }
                //pInfo->unlockUpdate();

                pHostCntl->getNoteUpdateUI()->notify(pHostCntl->getHandle());
            }
            
        }
     
    }
       
    return 0;
}

int UserMsg::secsGetPPList(void* pvParam, Event* pEvent)
{
    HostCntl* pHostCntl = (HostCntl*)pvParam;
    assert(pHostCntl != 0);
    
    ASMsg msgSend;
    ASMsg msgRecv;

    //S7F19 - Current EPPD Request 
    msgSend.hdr.S = 7;
    msgSend.hdr.F = 19;
    msgSend.hdr.W = 1;
            
    smError err = pHostCntl->sendSECSMsg(msgSend, msgRecv);
    if (err != SendOk)
    {
        secsOutputErr(pHostCntl->getLogger(), msgSend, 
            pHostCntl->getDescription(), err);
    }
    
    else
    {
        //process reply
        EquipInfo* pInfo = (EquipInfo*)pHostCntl->getUserData();
        if (pInfo != NULL)
        {
            //pInfo->lockUpdate();
            try
            {
                SECS_COUNT nCount = msgRecv.data.GetFirstValue(SEMI_L, NULL);

                StringVec* pVec = pInfo->getPPVector();
                pVec->erase(pVec->begin(), pVec->end());
                if (nCount > 0)
                {
                    char PPID[MAX_PPID + 1] = {0};
                    for (SECS_COUNT i = 0; i < nCount; ++i)
                    {
                        SECS_COUNT nStrLen = msgRecv.data.GetNextValue(SEMI_A, PPID);
                        PPID[nStrLen] = '\0';
                        pVec->push_back(PPID);
                    }
                }
            }
            catch(SECSError::SECS_error)
            {
                pHostCntl->getLogger()->add(PrgError, pHostCntl->getDescription(), 
                    "Error decoding S%uF%u", msgRecv.hdr.S, msgRecv.hdr.F);
            }
            //pInfo->unlockUpdate();

            pHostCntl->getNoteUpdateUI()->notify(pHostCntl->getHandle());
        }
    }
    return 0;
}

int UserMsg::secsDownloadPP(void* pvParam, Event* pEvent)
{
    UserMsg::prmPPDown* pPrm = (UserMsg::prmPPDown*)pvParam;
    assert(pPrm != NULL);

    HostCntl* pHostCntl = pPrm->pHostCntl;
    const char* pszPPID = pPrm->sPPID.c_str();

    if (pPrm->sPPID.size() > MAX_PPID)
    {
        pHostCntl->getLogger()->add(PrgError, NULL,
            "PPID can not be more than %d", MAX_PPID);
        
        delete[] pPrm->pPPBody;
        delete pPrm;

        return 0;
    }

    unsigned char* pPPBody = pPrm->pPPBody;
    uint32 uiPPSize = pPrm->uiPPSize;

    ASMsg msgSend;
    ASMsg msgRecv;

    bool bErr = true;

    try
    {
        //S7F3 - Process Program Send
        msgSend.hdr.S = 7;
        msgSend.hdr.F = 3;
        msgSend.hdr.W = 1;

        //preparing the message to send
        msgSend.data.SetFirstValue(SEMI_L, NULL, 2);
    
        msgSend.data.SetNextValue(SEMI_A, (void*)pszPPID, strlen(pszPPID));
        msgSend.data.SetNextValue(SEMI_B, (void*)pPPBody, uiPPSize);

    }
    catch(SECSError::SECS_error)
    {
        pHostCntl->getLogger()->add(PrgError, pHostCntl->getDescription(), 
            "Error encoding S%uF%u", msgSend.hdr.S, msgSend.hdr.F);
        bErr = false;
    }
    catch(...)
    {
        pHostCntl->getLogger()->add(PrgError, NULL, 
            "Unknow error in secsDownloadPP() function before send");
        bErr = false;
    }

    if (bErr)
    {
        //no error detected while encoding secs message

        //sending message
        smError err = pHostCntl->sendSECSMsg(msgSend, msgRecv);
        if (err != SendOk)
        {
            //sent unsuccessfully
            secsOutputErr(pHostCntl->getLogger(), msgSend, 
                pHostCntl->getDescription(), err);
        }
        else
        {
            try
            {
                SECS_B ACKC7 = 0;
                msgRecv.data.GetFirstValue(SEMI_B, &ACKC7);
                if (ACKC7 != 0)
                {
                    pHostCntl->getLogger()->add(Warning, pHostCntl->getDescription(), 
                        "%s download error: %s", pszPPID, SECSHelper::getACKC7Desc(ACKC7));  
                }
                else
                {
                    pHostCntl->getLogger()->add(Info, pHostCntl->getDescription(), 
                        "%s downloaded", pszPPID);  
                }

            }
            catch(SECSError::SECS_error)
            {
                pHostCntl->getLogger()->add(PrgError, pHostCntl->getDescription(), 
                    "Error decoding S%uF%u", msgRecv.hdr.S, msgRecv.hdr.F);
                bErr = false;
            }
            catch(...)
            {
                pHostCntl->getLogger()->add(PrgError, NULL, 
                    "Unknow error in secsDownloadPP() function after send");
                bErr = false;
            }
        }
    }

    secsGetPPList(pPrm->pHostCntl);
    
    delete[] pPrm->pPPBody;
    delete pPrm;
    

    return 0;
}

int UserMsg::secsUploadPP(void* pvParam, Event* pEvent)
{
    UserMsg::prmPPID* pPrm = (UserMsg::prmPPID*)pvParam;
    assert(pPrm != NULL);

    HostCntl* pHostCntl = pPrm->pHostCntl;
    const HostCfgItem* pCfg = pHostCntl->getConfig();

    const char* pszPPID = pPrm->sPPID.c_str();

    ASMsg msgSend;
    ASMsg msgRecv;

    bool bErr = true;

    try
    {
        //S7F5 - Process Program Request
        msgSend.hdr.S = 7;
        msgSend.hdr.F = 5;
        msgSend.hdr.W = 1;

        //preparing the message to send
        msgSend.data.SetFirstValue(SEMI_A, (void*)pszPPID, strlen(pszPPID));
    }
    catch(SECSError::SECS_error)
    {
        pHostCntl->getLogger()->add(PrgError, pHostCntl->getDescription(), 
            "Error encoding S%uF%u", msgSend.hdr.S, msgSend.hdr.F);
        bErr = false;
    }
    catch(...)
    {
        pHostCntl->getLogger()->add(PrgError, NULL, 
            "Unknow error in secsUploadPP() function before send");
        bErr = false;
    }

    if (bErr)
    {
        //no error detected while encoding secs message

        //sending message
        smError err = pHostCntl->sendSECSMsg(msgSend, msgRecv);
        if (err != SendOk)
        {
            //sent unsuccessfully
            secsOutputErr(pHostCntl->getLogger(), msgSend, 
                pHostCntl->getDescription(), err);
        }
        else
        {
            char* pszPPIDRecv = NULL;
            SECS_B* pPPBODY = NULL;

            try
            {
                SECS_COUNT nCount = msgRecv.data.GetFirstValue(SEMI_L);
                if (nCount == 2)
                {
                    nCount = msgRecv.data.GetNextCount();
                    if (nCount > 0 && nCount <= MAX_PPID)
                    {
                        //EXECTING PPID
                        pszPPIDRecv = new char[nCount + 1];
                        msgRecv.data.GetNextValue(SEMI_A, pszPPIDRecv);
                        
                        pszPPIDRecv[nCount] = '\0'; //add trailing zero
                        
                        //Expecting PPBODY
                        nCount = msgRecv.data.GetNextCount();
                        eSEMISecsType st = msgRecv.data.GetNextDataType();
                        pPPBODY = new SECS_B[nCount];

                        msgRecv.data.GetNextValue(st, pPPBODY);


                        FILE* PPFile = NULL; 
                        
                        std::string sFileName = (std::string)"hcfg/" + pCfg->getUploadPPDir() 
                            + "/" + pszPPIDRecv;

                        if((PPFile = fopen(sFileName.c_str(), "wb")) != NULL )
                        {
                            int iSize = fwrite(pPPBODY, sizeof(unsigned char), 
                                nCount, PPFile);

                            if (iSize)
                            {
                                pHostCntl->getLogger()->add(Info,  
                                    pHostCntl->getDescription(),
                                    "%s uploaded", pszPPID);  
                            }
                            else
                            {
                                pHostCntl->getLogger()->add(PrgError, 
                                    pHostCntl->getDescription(), 
                                    "%s upload error, can not write to local file", 
                                    pszPPID);  

                                bErr = false;
                            }

                                
                            fclose(PPFile);
                        }

                        else
                        {
                            pHostCntl->getLogger()->add(PrgError, 
                                pHostCntl->getDescription(), 
                                "%s upload error, can not open local file", 
                                pszPPID);  

                            bErr = false;
                        }
                    }
                    else
                    {
                        pHostCntl->getLogger()->add(PrgError, 
                            pHostCntl->getDescription(), 
                            "%s upload error, PPID length error", 
                            pszPPID);  

                        bErr = false;
                    }
                }
                else if(nCount == 0)
                {
                    pHostCntl->getLogger()->add(PrgError, 
                        pHostCntl->getDescription(), 
                        "%s upload error, access denied", 
                        pszPPID);  

                    bErr = false;
                }
                else
                {
                    pHostCntl->getLogger()->add(PrgError, 
                        pHostCntl->getDescription(), 
                        "%s upload error, wrong reply", 
                        pszPPID);  

                    bErr = false;
                }
            }
            catch(SECSError::SECS_error)
            {
                pHostCntl->getLogger()->add(PrgError, 
                    pHostCntl->getDescription(), 
                    "Error decoding S%uF%u", 
                    msgRecv.hdr.S, 
                    msgRecv.hdr.F);

                bErr = false;
            }
            catch(...)
            {
                pHostCntl->getLogger()->add(PrgError, NULL, 
                    "Unknow error in secsUploadPP() function after send");
                bErr = false;
            }

            if (pszPPIDRecv)
            {
                delete[] pszPPIDRecv;
            }
            if (pPPBODY)
            {
                delete[] pPPBODY;
            }

        }
    }
  
    
    delete pPrm;

    return 0;   
}

int UserMsg::secsDeletePP(void* pvParam, Event* pEvent)
{
    UserMsg::prmPPID* pPrm = (UserMsg::prmPPID*)pvParam;
    assert(pPrm != NULL);

    HostCntl* pHostCntl = pPrm->pHostCntl;
    const char* pszPPID = pPrm->sPPID.c_str();

    ASMsg msgSend;
    ASMsg msgRecv;

    bool bErr = true;

    try
    {
        //S7F17 - Delete Process Program Send
        msgSend.hdr.S = 7;
        msgSend.hdr.F = 17;
        msgSend.hdr.W = 1;

        //preparing the message to send
        msgSend.data.SetFirstValue(SEMI_L, NULL, 1);
        msgSend.data.SetNextValue(SEMI_A, (void*)pszPPID, strlen(pszPPID));
    }
    catch(SECSError::SECS_error)
    {
        pHostCntl->getLogger()->add(PrgError, pHostCntl->getDescription(), 
            "Error encoding S%uF%u", msgSend.hdr.S, msgSend.hdr.F);
        bErr = false;
    }
    catch(...)
    {
        pHostCntl->getLogger()->add(PrgError, NULL, 
            "Unknow error in secsDeletePP() function before send");
        bErr = false;
    }

    if (bErr)
    {
        //no error detected while encoding secs message

        //sending message
        smError err = pHostCntl->sendSECSMsg(msgSend, msgRecv);
        if (err != SendOk)
        {
            //sent unsuccessfully
            secsOutputErr(pHostCntl->getLogger(), msgSend, 
                pHostCntl->getDescription(), err);
        }
        else
        {
            try
            {
                SECS_B ACKC7 = 0;
                msgRecv.data.GetFirstValue(SEMI_B, &ACKC7);
                if (ACKC7 != 0)
                {
                    pHostCntl->getLogger()->add(Warning, pHostCntl->getDescription(), 
                        "%s delete error: %s", pszPPID, SECSHelper::getACKC7Desc(ACKC7));  
                }
                else
                {
                    pHostCntl->getLogger()->add(Info, pHostCntl->getDescription(), 
                        "%s deleted", pszPPID);  
                }

            }
            catch(SECSError::SECS_error)
            {
                pHostCntl->getLogger()->add(PrgError, pHostCntl->getDescription(), 
                    "Error decoding S%uF%u", msgRecv.hdr.S, msgRecv.hdr.F);
                bErr = false;
            }
            catch(...)
            {
                pHostCntl->getLogger()->add(PrgError, NULL, 
                    "Unknow error in secsDeletePP() function after send");
                bErr = false;
            }
        }
    }
    
    secsGetPPList(pPrm->pHostCntl);

    delete pPrm;

    return 0;   
}

int UserMsg::secsSendSML(void* pvParam, Event* pEvent)
{
    UserMsg::prmSML* pPrm = (UserMsg::prmSML*)pvParam;
    assert(pPrm != NULL);

    HostCntl* pHostCntl = pPrm->pHostCntl;
    const char* pszSMLMsg = pPrm->sSMLMsg.c_str();

    std::string sRecvMsg;
    pHostCntl->sendSMLMsg(pszSMLMsg, sRecvMsg);

    return 0;
}

int UserMsg::secsRemoteCommandSML(void* pvParam, Event* pEvent)
{
    UserMsg::prmRCMD* pPrm = (UserMsg::prmRCMD*)pvParam;
    assert(pPrm != NULL);

    HostCntl* pHostCntl = pPrm->pHostCntl;
    const char* pszSMLMsg = pPrm->sSMLMsg.c_str();
    const char* pszRCMDName = pPrm->sRCMDName.c_str();

    ASMsg msgRecv;

    std::string sRecvMsg;
    smError err = pHostCntl->sendSMLMsg(pszSMLMsg, sRecvMsg, &msgRecv);

    if (err != SendOk)
    {
        //sent unsuccessfully
        secsOutputErrSML(pHostCntl->getLogger(), pszSMLMsg, 
            pHostCntl->getDescription(), err);   
    }
    else
    {
        try
        {
            msgRecv.data.GetFirstValue(SEMI_L, NULL);
            
            SECS_B HCACK = 0;
            
            msgRecv.data.GetNextValue(SEMI_B, &HCACK);
            pHostCntl->getLogger()->add(Info, pHostCntl->getDescription(), 
                "%s: %s", pszRCMDName, SECSHelper::getHCACKDesc(HCACK));  
        }
        catch(SECSError::SECS_error)
        {
            pHostCntl->getLogger()->add(PrgError, pHostCntl->getDescription(), 
                "Error decoding S%uF%u", msgRecv.hdr.S, msgRecv.hdr.F);
        }
        catch(...)
        {
            pHostCntl->getLogger()->add(PrgError, NULL, 
                "Unknow error in secsRemoteCommandSML() function after send");
        }
        
    }

    delete pPrm;

    return 0;
}

