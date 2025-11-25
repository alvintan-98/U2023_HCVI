//-----------------------------------------------------------------------------
//
//  Workfile:       TSEMApi.cpp
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        29/8/2005 (dd/mm/yyyy)
//
//  Author:         Armen Margaryan
//
//  Description:    TSEM API.
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           29/8/2005
//  Author:         Armen Margaryan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------

#include "TSEMApi.h"
#include "CfgEquip.h"
#include "SMControl.h"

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

using namespace cgem;
using namespace amcl::mt;

TSEMApi::TSEMApi(void)
    : m_thDownloadDS(NULL)
    , m_bResetDS(false)
    , m_bTerminalTextReceived(false)
{
}

TSEMApi::~TSEMApi(void)
{
}

/*
void TSEMApi::initProcessState() 
throw (CGEMErr)
{
    char* pszValue = NULL;
    try
    {
        //getting the process states descriptions
        const CfgItemVAR* pVar = m_pCfg->getCfgItemVAR("GemProcessStateDesc");
        unsigned int uiMaxLen = pVar->getMaxCount();

        pszValue = new char[uiMaxLen];
        SECS_COUNT nPos = m_pCfg->getVarValue(pVar->getName(), pszValue);
        pszValue[nPos] = '\0';

        fillProcessStateDesc(pszValue);

        delete[] pszValue;

        switchTo(GEM_READY);
    }
    catch(...)
    {
        delete[] pszValue;
        throw;
    }
} 
*/

eSMStat TSEMApi::requestTimeFromHost(std::string& sHostDateTime) 
throw (CGEMErr)
{
    ASMsg msgSend(2,17,1,0);
    ASMsg msgRecv;

    eSMStat ret = sendSECSMsg(msgSend, msgRecv);
    if (ret == SM_OK)
    {
        char buf[MAX_TIMESTAMP_STR + 1];
        try
        {
            //received message
            SECS_COUNT nCount = msgRecv.getData()->GetFirstValue(SEMI_A, buf);
            buf[nCount] = '\0';

            sHostDateTime = buf;

            //ASK the equipment to set date & time
            onTIAC(buf, nCount);
        }
        catch (SECSError::SECS_error& MErr) 
        {
            std::string sErrDesc;
            format(sErrDesc, "Error requesting date/time from the Host: %s!",
                MErr.ExDescription());
            throw CGEMErr(sErrDesc.c_str());
        }
    }
    return ret;	
}

eSMStat TSEMApi::sendTerminalTextMsg(const char* pszMsg, SECS_B TID, 
                                   SECS_B& ACKC10) 
                                   throw (CGEMErr)
{
    SECS_U1 WBitS10 = 0;
    m_pCfg->getVarValue("GemWBitS10", &WBitS10);

    ASMsg msgSend(10, 1, WBitS10 ? 1 : 0, 0);
    ASMsg msgRecv;

    eSMStat ret = SM_ERR;

    try
    {
        msgSend.getData()->SetFirstValue(SEMI_L, NULL, 2);
        msgSend.getData()->SetNextValue(SEMI_B, &TID, 1);
        msgSend.getData()->SetNextValue(SEMI_A, pszMsg, 
            (SECS_COUNT)strlen(pszMsg));

        ret = sendSECSMsg(msgSend, msgRecv);
        if(ret == SM_OK)
        {
            //received message
            msgRecv.getData()->GetFirstValue(SEMI_B, &ACKC10);
        }
    }
    catch (SECSError::SECS_error& MErr) 
    {
        std::string sErrDesc;
        format(sErrDesc, "Error sending terminal text message to the Host: %s",
            MErr.ExDescription());
        throw CGEMErr(sErrDesc.c_str());
    }
    return ret;
}

eSMStat TSEMApi::sendTerminalTextMsgAck() 
throw (CGEMErr)
{
    eSMStat ret = SM_OK;

    if(isTerminalTextReceived())
    {
        ret = m_pCfg->postEvent("GemS10Ack");
        if(ret == SM_OK || ret == SM_SPOOLED)
        {
            terminalTextRecognized();
        }
    }
    else
    {
        throw CGEMErr("No terminal text message is received!");
    }

    return ret;
}


eSMStat TSEMApi::downloadPPFromHost(const char* pszPPID, bool& bWriteStatus) 
throw (CGEMErr)
{
    ASMsg msgSend(7,5,1,0);
    ASMsg msgRecv;

    eSMStat ret = SM_ERR;

    try
    {
        msgSend.getData()->SetFirstValue(SEMI_A, pszPPID, 
            (SECS_COUNT)strlen(pszPPID));

        ret = sendSECSMsg(msgSend, msgRecv);

        if(ret == SM_OK)
        {
            //received message
            SECS_COUNT nCount = msgRecv.getData()->GetFirstValue(SEMI_L, NULL); 
            if (nCount != 0)
            {
                //getting pszPPID from message
                char pszPPID[MAX_PPID + 1];
                nCount = msgRecv.getData()->GetNextValue(SEMI_A, pszPPID);
                pszPPID[nCount] = '\0';

                //getting PPBODY from message
                nCount = msgRecv.getData()->GetNextCount();
                SECS_B* pPPBODY = new SECS_B[nCount + 1];

                eSEMISecsType type = msgRecv.getData()->GetNextDataType();
                nCount = msgRecv.getData()->GetNextValue(type, pPPBODY);
                pPPBODY[nCount] = '\0';

                //write data
                bWriteStatus = writePPData(pszPPID, pPPBODY, nCount);

                delete[] pPPBODY;
            }
        }
    }
    catch (SECSError::SECS_error& MErr) 
    {
        std::string sErrDesc;
        format(sErrDesc, "Error downloading the '%s' from the Host: %s!",
            pszPPID, MErr.ExDescription());
        throw CGEMErr(sErrDesc);
    }

    return ret;
}

eSMStat TSEMApi::uploadPPToHost(const char* pszPPID, SECS_B& ACKC7) 
throw (CGEMErr)
{
    ASMsg msgSend(7, 3, 1, 0);
    ASMsg msgRecv;

    eSMStat ret = SM_ERR;

    unsigned char* PPBODY = NULL;

    try
    {
        long nPPSize = getPPSize(pszPPID);
        if (nPPSize >= 0)
        {
            PPBODY = new unsigned char[nPPSize];
            if (getPPData(pszPPID, PPBODY, nPPSize))
            {

                msgSend.getData()->SetFirstValue(SEMI_L, NULL, 2);
                msgSend.getData()->SetNextValue(SEMI_A, pszPPID, 
                    (SECS_COUNT)strlen(pszPPID));
                msgSend.getData()->SetNextValue(SEMI_B, PPBODY, nPPSize);

                ret = sendSECSMsg(msgSend, msgRecv);
                if(ret == SM_OK)
                {
                    msgRecv.getData()->GetFirstValue(SEMI_B, &ACKC7); 
                }
            }
            else
            {
                delete[] PPBODY;

                std::string sErrDesc;
                format(sErrDesc, "Unable to upload the '%s' to the Host,"
                    " unable to read the PP data!", pszPPID);
                throw CGEMErr(sErrDesc);
            }
        }
        else
        {
            delete[] PPBODY;

            std::string sErrDesc;
            format(sErrDesc, "Unable to upload the '%s' to the Host,"
                " PP does not exist!", pszPPID);
            throw CGEMErr(sErrDesc);
        }
    }
    catch (SECSError::SECS_error& MErr) 
    {
        delete[] PPBODY;

        std::string sErrDesc;
        format(sErrDesc, "Unable to upload the '%s' to the Host: %s!",
            pszPPID, MErr.ExDescription());

        throw CGEMErr(sErrDesc);
    }
    delete[] PPBODY;

    return ret;
}

void TSEMApi::setPPOperationStatus(const char* pszPPID, ePPOperation ppOper) 
throw (CGEMErr)
{
    m_pCfg->setVarValue("GemPPChangeName", pszPPID, 
        (SECS_COUNT)strlen(pszPPID));
    m_pCfg->setVarValue("GemPPChangeStatus", &ppOper);
    m_pCfg->noteEvent("GemPPChangeEvent");
}

eSMStat TSEMApi::setDSSend(const char* pszDataSetName,
                         SECS_B& ACKC13) 
                         throw (CGEMErr)
{
    if(strlen(pszDataSetName) > MAX_DSNAME_STR)
    {
        throw CGEMErr("Data Set name length is invalid!");
    }

    char szDSNAME[MAX_DSNAME_STR + 1];
    strcpy(szDSNAME, pszDataSetName);

    eSMStat ret = SM_ERR;

    try
    {
        ASMsg msgSend(13, 1, 1, 0);
        ASMsg msgRecv;

        msgSend.getData()->SetFirstValue(SEMI_L, NULL, 1);
        msgSend.getData()->SetNextValue(SEMI_A, szDSNAME, 
            (SECS_COUNT)strlen(szDSNAME));

        ret = sendSECSMsg(msgSend, msgRecv);
        if(ret == SM_OK)
        {
            SECS_COUNT nCount = msgRecv.getData()->GetFirstValue(SEMI_L); 
            if (nCount == 2)
            {
                nCount = msgRecv.getData()->GetNextValue(SEMI_A, szDSNAME); 
                szDSNAME[nCount] = '\0';

                msgRecv.getData()->GetNextValue(SEMI_B, &ACKC13); 
            }
            else
            {
                throw CGEMErr("Wrong data while decoding S13F2,"
                    " SECS decoding error!");
            }
        }
    }
    catch (SECSError::SECS_error& MErr) 
    {
        std::string sErrDesc;
        format(sErrDesc, "Unable to send/receive S13F1W - S13F2: %s!", 
            MErr.ExDescription());
        throw CGEMErr(sErrDesc.c_str());
    }

    return ret;
}

eSMStat TSEMApi::resetDS() 
throw (CGEMErr)
{
    try
    {
        ASMsg msgSend(13, 9, 1, 0);
        ASMsg msgRecv;

        return sendSECSMsg(msgSend, msgRecv);
    }
    catch (SECSError::SECS_error& MErr) 
    {
        std::string sErrDesc;
        format(sErrDesc, "Unable to send/receive S13F9W - S13F10: %s!",
            MErr.ExDescription());
        throw CGEMErr(sErrDesc.c_str());
    }
}

eSMStat TSEMApi::openDS(const char* pszDataSetName, SECS_U4 uiHandle,
                      SECS_U4 uiChkPoint, SECS_B& ACKC13, SECS_U4& uiRType,
                      SECS_U4& uiRecLen)
                      throw (CGEMErr)
{
    eSMStat ret = SM_ERR;
    try
    {
        ASMsg msgSend(13, 3, 1, 0);
        ASMsg msgRecv;

        msgSend.getData()->SetFirstValue(SEMI_L, NULL, 3);
        msgSend.getData()->SetNextValue(SEMI_U4, &uiHandle, 1);
        msgSend.getData()->SetNextValue(SEMI_A, pszDataSetName, 
            (SECS_COUNT)strlen(pszDataSetName));
        msgSend.getData()->SetNextValue(SEMI_U4, &uiChkPoint, 1);

        ret = sendSECSMsg(msgSend, msgRecv);

        if (ret == SM_OK)
        {
            SECS_COUNT nCount = msgRecv.getData()->GetFirstValue(SEMI_L, NULL);
            if (nCount == 5)
            {
                SECS_U4 uiRecvHandle = 0;
                eSEMISecsType type = msgRecv.getData()->GetNextDataType();
                msgRecv.getData()->GetNextValue(type, &uiRecvHandle);

                char szRecvDSName[MAX_DSNAME_STR + 1];
                nCount = msgRecv.getData()->GetNextValue(SEMI_A, szRecvDSName);
                szRecvDSName[nCount] = '\0';

                msgRecv.getData()->GetNextValue(SEMI_B, &ACKC13);

                if (ACKC13 == S13_OK)
                {
                    uiRType = 0;
                    type = msgRecv.getData()->GetNextDataType();
                    msgRecv.getData()->GetNextValue(type, &uiRType);

                    if(uiRType == 1)
                    {
                        //RecLen is defined only if RType is Discrete
                        uiRecLen = 0;
                        type = msgRecv.getData()->GetNextDataType();
                        msgRecv.getData()->GetNextValue(type, &uiRecLen);    
                    }
                }
            }   
            else
            {
                throw CGEMErr("Error decoding S13F4, wrong data!");
            }
        }
    }
    catch (SECSError::SECS_error& MErr) 
    {
        std::string sErrDesc;
        format(sErrDesc, "Unable to send/receive S13F3W - S13F4: %s!",
            MErr.ExDescription());
        throw CGEMErr(sErrDesc.c_str());
    }

    return ret;
}

eSMStat TSEMApi::readDS(SECS_U4 uiHandle, SECS_U4 uiReadLn, 
                      SECS_B& ACKC13, SECS_U4& uiChkPoint, 
                      SECS_B* pBuffer, SECS_U4& uiBufLen)
                      throw (CGEMErr)
{   
    eSMStat ret = SM_ERR;
    try
    {
        ASMsg msgSend(13, 5, 1, 0);
        ASMsg msgRecv;

        msgSend.getData()->SetFirstValue(SEMI_L, NULL, 2);
        msgSend.getData()->SetNextValue(SEMI_U4, &uiHandle, 1);
        msgSend.getData()->SetNextValue(SEMI_U4, &uiReadLn, 1);

        ret = sendSECSMsg(msgSend, msgRecv);

        if (ret == SM_OK)
        {
            SECS_COUNT nCount = msgRecv.getData()->GetFirstValue(SEMI_L, NULL);
            if (nCount == 4)
            {
                SECS_U4 uiRecvHandle = 0;
                eSEMISecsType type = msgRecv.getData()->GetNextDataType();
                msgRecv.getData()->GetNextValue(type, &uiRecvHandle);
                msgRecv.getData()->GetNextValue(SEMI_B, &ACKC13);

                if (ACKC13 == S13_OK)
                {
                    msgRecv.getData()->GetNextValue(SEMI_U4, &uiChkPoint);
                    nCount = msgRecv.getData()->GetNextValue(SEMI_L, NULL);
                    if(nCount == 1)
                    {
                        uiBufLen = msgRecv.getData()->GetNextCount();
                        if(uiBufLen <= uiReadLn)
                        {
                            msgRecv.getData()->GetNextValue(SEMI_B, pBuffer);
                        }
                    }
                    else
                    {
                        throw CGEMErr("Error decoding S13F6, buffer size is"
                            " bigger than requested!");
                    }
                }
            }   
            else
            {
                throw CGEMErr("Error decoding S13F6, wrong data!");
            }
        }
    }
    catch (SECSError::SECS_error& MErr) 
    {
        std::string sErrDesc;
        format(sErrDesc, "Unable to send/receive S13F5W - S13F6: %s!",
            MErr.ExDescription());
        throw CGEMErr(sErrDesc.c_str());
    }

    return ret;
}

eSMStat TSEMApi::closeDS(SECS_U4 uiHandle, SECS_B& ACKC13) 
throw (CGEMErr)
{
    eSMStat ret = SM_ERR;
    try
    {
        ASMsg msgSend(13, 7, 1, 0);
        ASMsg msgRecv;

        msgSend.getData()->SetFirstValue(SEMI_L, NULL, 1);
        msgSend.getData()->SetNextValue(SEMI_U4, &uiHandle, 1);

        ret = sendSECSMsg(msgSend, msgRecv);

        if (ret == SM_OK)
        {
            SECS_COUNT nCount = msgRecv.getData()->GetFirstValue(SEMI_L, NULL);
            if (nCount == 2)
            {
                SECS_U4 uiRecvHandle = 0;
                eSEMISecsType type = msgRecv.getData()->GetNextDataType();
                msgRecv.getData()->GetNextValue(type, &uiRecvHandle);

                msgRecv.getData()->GetNextValue(SEMI_B, &ACKC13);
            }   
            else
            {
                throw CGEMErr("Error decoding S13F8, wrong data!");
            }
        }
    }
    catch (SECSError::SECS_error& MErr) 
    {
        std::string sErrDesc;
        format(sErrDesc, "Unable to send/receive S13F7W - S13F8: %s!",
            MErr.ExDescription());
        throw CGEMErr(sErrDesc.c_str());
    }

    return ret;
}

eSMStat TSEMApi::downloadDSFromHost(const char* pszDataSetName, 
                                    unsigned int uiHandle) 
throw (CGEMErr)
{
    eSMStat ret = SM_ERR;
    m_bResetDS = false;

    try
    {
        SECS_B ACKC13;
        SECS_U4 uiRType;
        SECS_U4 uiRecLen;
        SECS_U4 uiChkPoint = 0;
        ret = openDS(pszDataSetName, uiHandle, uiChkPoint, 
            ACKC13, uiRType, uiRecLen);

        if(ret == SM_OK)
        {
            std::string sMsg;
            if(ACKC13 == S13_OK)
            {

                SECS_U4 uiBufSize = 0;
                m_pCfg->getVarValue("DSBufferSize", &uiBufSize);
                SECS_B* pBuf = new SECS_B[uiBufSize];

                std::string sFileName;
                mapDStoFile(pszDataSetName, sFileName);

                SECS_U4 uiBufActualSize = 0;
                File file(sFileName.c_str(), "wb");
                while(1)
                {
                    ret = readDS(uiHandle, uiBufSize, ACKC13, 
                        uiChkPoint, pBuf, uiBufActualSize);

                    if(ret == SM_OK)
                    {
                        if(ACKC13 == S13_OK)
                        {
                            file.write(pBuf, sizeof(SECS_B), uiBufActualSize);
                        }
                        else if(ACKC13 == S13_END_OF_DATA)
                        {
                            ret = closeDS(uiHandle, ACKC13);
                            if(ret == SM_OK)
                            {
                                if(ACKC13 == S13_OK)
                                {
                                    break;
                                }

                                delete[] pBuf;

                                std::string sErrDesc;
                                format(sErrDesc, "'%s' data set close error: %s!", 
                                    pszDataSetName, 
                                    CGStatesDesc::getACKC13Desc((eACKC13)ACKC13));
                                throw CGEMErr(sErrDesc.c_str());
                            }
                        }
                        else
                        {
                            delete[] pBuf;

                            std::string sErrDesc;
                            format(sErrDesc, "'%s' data set read error: %s!", 
                                pszDataSetName, 
                                CGStatesDesc::getACKC13Desc((eACKC13)ACKC13));
                            throw CGEMErr(sErrDesc.c_str());
                        }
                    }
                    else
                    {
                        std::string sErrDesc;
                        format(sErrDesc, "'%s' data set read error: %s!", 
                            pszDataSetName, 
                            CGStatesDesc::getSMStatDesc(ret));
                        throw CGEMErr(sErrDesc.c_str());
                    }

                    MutexLock lock(m_mutResetDS);
                    if(m_bResetDS)
                    {
                        ret = closeDS(uiHandle, ACKC13);
                        if(ret == SM_OK || ret == SM_SPOOLED)
                        {
                            if(ACKC13 != S13_OK)
                            {
                                m_bResetDS = false;
                                delete[] pBuf;

                                std::string sErrDesc;
                                format(sErrDesc, "'%s' data set close error: %s!", 
                                    pszDataSetName, 
                                    CGStatesDesc::getACKC13Desc((eACKC13)ACKC13));
                                throw CGEMErr(sErrDesc.c_str());
                            }
                        }


                        m_bResetDS = false;
                        delete[] pBuf;

                        std::string sErrDesc;
                        format(sErrDesc, "'%s' data set transfer has been reset!", 
                            pszDataSetName);
                        throw CGEMErr(sErrDesc.c_str());
                    }
                }

                delete[] pBuf;                
            }
            else
            {
                std::string sErrDesc;
                format(sErrDesc, "'%s' data set open error: %s!", pszDataSetName, 
                    CGStatesDesc::getACKC13Desc((eACKC13)ACKC13));
                throw CGEMErr(sErrDesc.c_str());
            }
        }
    }
    catch(SECSError::SECS_error& MErr)
    {
        std::string sErrDesc;
        format(sErrDesc, "Error downloading DS: %s!", MErr.ExDescription());
        throw CGEMErr(sErrDesc.c_str());
    }

    return ret;
}

SECS_BYTE TSEMApi::onOnlineAck()
{
    eCGControlState curCntlState = getControlState();

    if (curCntlState == cgOnlineLocal ||
        curCntlState == cgOnlineRemote)
    {
        return 2;
    }
    else if(curCntlState == cgEquipOffline)
    {
        return 1;
    }
    else
    {
        return 0;
    }
}

SECS_BYTE TSEMApi::onOfflineAck()
{
    return 0;   
}

SECS_B TSEMApi::onTIAC(const char* pszDateTime, 
                     SECS_COUNT nFormat)
{
    SECS_BYTE TIAC = 0; //0 = OK
    //1 = Error, not done
    //2-63 Reserved    

    if(!(nFormat == MIN_TIMESTAMP_STR ||
        nFormat == MAX_TIMESTAMP_STR))
    {
        return 1;
    }

    for (size_t i = 0; i < strlen(pszDateTime); ++i)
    {
        if(!isdigit(pszDateTime[i]))
        {
            return 1;
        }
    }

    tm hostTime;
    if (nFormat == MIN_TIMESTAMP_STR)
    {
        // 12 digits (YYMMDDHHmmSS) format
        sscanf( pszDateTime, "%2d%2d%2d%2d%2d%2d",
            &hostTime.tm_year,
            &hostTime.tm_mon,
            &hostTime.tm_mday,
            &hostTime.tm_hour,
            &hostTime.tm_min,
            &hostTime.tm_sec);

        if((hostTime.tm_year >= 0 && hostTime.tm_year  <= 99) &&
            (hostTime.tm_mon  >= 1  && hostTime.tm_mon  <= 12) &&
            (hostTime.tm_mday >= 1  && hostTime.tm_mday <= 31) &&
            (hostTime.tm_hour >= 0  && hostTime.tm_hour <= 23) &&
            (hostTime.tm_min  >= 0  && hostTime.tm_min  <= 59) &&
            (hostTime.tm_sec  >= 0  && hostTime.tm_sec  <= 59))
        {
            if (hostTime.tm_year < 70) 
            {
                hostTime.tm_year += 2000;
            } 
            else 
            {
                hostTime.tm_year += 1900;
            }

            hostTime.tm_year -= 1900;
            hostTime.tm_mon -=1;
        }
        else
        {
            return 1;
        }
    }
    else if (nFormat == MAX_TIMESTAMP_STR)
    {
        // 16 digits (YYYYMMDDHHmmSScc) format
        sscanf( pszDateTime, "%4d%2d%2d%2d%2d%2d",
            &hostTime.tm_year,
            &hostTime.tm_mon,
            &hostTime.tm_mday,
            &hostTime.tm_hour,
            &hostTime.tm_min,
            &hostTime.tm_sec
            );

        if((hostTime.tm_year >= 0  && hostTime.tm_year <= 9999) &&
            (hostTime.tm_mon  >= 1  && hostTime.tm_mon  <= 12)   &&
            (hostTime.tm_mday >= 1  && hostTime.tm_mday <= 31)   &&
            (hostTime.tm_hour >= 0  && hostTime.tm_hour <= 23)   &&
            (hostTime.tm_min  >= 0  && hostTime.tm_min  <= 59)   &&
            (hostTime.tm_sec  >= 0  && hostTime.tm_sec  <= 59))
        {

            hostTime.tm_year -= 1900;
            hostTime.tm_mon -=1;
        }
        else
        {
            return 1;
        }
    }
    else
    {
        return 1;
    }

    try 
    {
        //do not use DST
        hostTime.tm_isdst = -1;

        time_t ht = mktime(&hostTime);
        if (ht != -1)
        {
            //store the host time in HostTimeWhenHostSetTime EC variable
            m_pCfg->setVarValue("HostTimeWhenHostSetTime", &ht);

            //store the current local time in LocalTimeWhenHostSetTime 
            //EC variable
            struct timeb curTime;
            ftime(&curTime);
            struct tm* localTime = localtime(&curTime.time);

            time_t lt = mktime(localTime);

            if (lt != -1)
            {
                m_pCfg->setVarValue("LocalTimeWhenHostSetTime", &lt);
            }
            else
            {
                TIAC = 1;
            }
        }
        else
        {
            TIAC = 1;
        }

    }
    catch (CGEMErr)
    {
        TIAC = 1;   
    }

    return TIAC;
}

SECS_B TSEMApi::onPPGNT(const char* pszPPID, SECS_U8 uiLength)
{
    SECS_B PPGNT = 0;   //Process program grant status, 1 byte
    //0 = OK
    //1 = Already have
    //2 = No space
    //3 = Invalid pszPPID
    //4 = Busy, try later
    //5 = Will not accept
    //>5 = Other error
    //6-63 Reserved

    if (strlen(pszPPID) > MAX_PPID)
    {
        PPGNT = 3;
    }

    return PPGNT;
}

SECS_B TSEMApi::onHostPPSend(const char* pszPPID, 
                             const unsigned char* pBody, 
                             size_t nSize)
{
    SECS_B ACKC7 = 1;  //Acknowledge code, 1 byte
    //0 = Accepted
    //1 = Permission not granted
    //2 = Length error
    //3 = Matrix overflow
    //4 = pszPPID not found
    //5 = Mode unsupported
    //>5 = Other error
    //6-63 Reserved

    try
    {
        if (strlen(pszPPID) <= MAX_PPID && validatePP(pszPPID, pBody, nSize))
        {
            std::string sPPIDHex = str2hex(pszPPID);
            std::string sFileName;
            mapPPtoFile(sPPIDHex.c_str(), sFileName);

            File file(sFileName.c_str(), "wb");
            file.write(pBody, sizeof(unsigned char), nSize);

            //add the sPPIDHex to file catalog
            m_pPPCatalog->add(sPPIDHex.c_str());

            //update the equipment dependent library
            updateEquipLibPPIDList();

            ACKC7 = 0;
        }
        else
        {
            std::string sErrDesc;
            format(sErrDesc, "Error while writing the PP '%s': PP is not valid",
                pszPPID);
            onError("TSEMApi", sErrDesc.c_str());
        }
    }
    catch (CGEMErr& GErr)
    {
        std::string sErrDesc;
        format(sErrDesc, "Error while writing the PP '%s': %s",
            pszPPID, GErr.what());
        onError("TSEMApi", sErrDesc.c_str());
    }

    return ACKC7;
}

void TSEMApi::onDSReset()
{
    {
        MutexLock lock(m_mutResetDS);
        m_bResetDS = true;
    }

    if(m_thDownloadDS)
    {
        delete m_thDownloadDS;
        m_thDownloadDS = NULL;
    }

    MapDataSet::iterator iter;
    for(iter = m_mapDS.begin(); iter != m_mapDS.end();)
    {
        DataSet* pDS = (*iter).second;
        if (pDS)
        {
            delete pDS->m_pFile;
            delete pDS;
        }
        m_mapDS.erase(iter++);
    }

    //m_bResetDS = false;
}

SECS_B TSEMApi::onDSSend(const char* pszDSName)
throw (CGEMErr)
{
    assert(pszDSName != NULL);
    m_sDSName = pszDSName;

    SECS_B ACKC13 = 0;  //Acknowledge Code, 1 byte
    //0 = O.K.
    //1 = ERROR:Try later.
    //2 = ERROR:Unknown Data Set Name.

    if(m_thDownloadDS && !m_thDownloadDS->isFinished())
    {
        ACKC13 = 1;
    }
    else
    {
        delete m_thDownloadDS;
        m_thDownloadDS = NULL;

        try
        {
            m_thDownloadDS = new Thread(thDownloadDSFromHost, this);
        }
        catch(SyncErr& SErr)
        {
            ACKC13 = 1;
            onError("TSEMApi", SErr.what());
        }   
    }
    return ACKC13;
}

SECS_B TSEMApi::onDSOpen(SECS_U4 uiHandle, const char* pszDSName, 
                         SECS_U4 uiCkPnt) 
throw (CGEMErr)
{
    //Acknowledge Code, 1 byte
    // 0 = O.K.
    // 1 = ERROR:Try later.
    // 2 = ERROR:Unknown Data Set Name.
    // 3 = ERROR:Illegal Checkpoint value.
    // 4 = ERROR:Too many open Data Sets.
    // 5 = ERROR:Data set open too many times.
    // 9 = ERROR:Handle in Use.
    // 10 = ERROR:Pending Transaction.

    if(uiCkPnt == 0xFFFFFFFF)
    {
        return 3;
    }

    if(strlen(pszDSName) == 0)
    {
        return 2;
    }

    std::string sFileName;
    mapDStoFile(pszDSName, sFileName);

    if (!File::isExist(sFileName.c_str()))
    {
        return 2; 
    }

    if(uiCkPnt > (SECS_U4)File::getSize(sFileName.c_str()))
    {
        return 3;
    }

    DataSet* pDS = new DataSet;
    strcpy(pDS->m_szDSName, sFileName.c_str());
    pDS->m_uiCkPnt = uiCkPnt;

    PairDataSet pairDS(uiHandle, pDS);
    std::pair<MapDataSet::iterator, bool> p1 = m_mapDS.insert(pairDS);

    try
    {
        if (p1.second)
        {
            pDS->m_pFile = new File(sFileName.c_str(), "rb");
        }
        else
        {
            std::string sErrDesc;
            format(sErrDesc, "Unable to store handle %u in Data Set map", 
                uiHandle);
            onError("TSEMApi", sErrDesc.c_str());

            delete pDS;
            return 9; 
        }
    }
    catch (CGEMErr& GErr) 
    {
        std::string sErrDesc;
        format(sErrDesc, "Unable to create new file: %s", 
            GErr.what());
        onError("TSEMApi", sErrDesc.c_str());

        delete pDS;
        return 2; 
    }

    try
    {
        pDS->m_pFile->seekTo(pDS->m_uiCkPnt, SEEK_SET);
    }
    catch (CGEMErr& GErr) 
    {
        std::string sErrDesc;
        format(sErrDesc, "Unable to seek within file: %s", 
            GErr.what());
        onError("TSEMApi", sErrDesc.c_str());

        delete pDS;
        return 3; 
    }

    return 0;
}

SECS_B TSEMApi::onDSRead(SECS_U4 uiHandle, SECS_U4 uiReadLn,
                         SECS_U4& uiCkPnt, SECS_B* pBuf, 
                         SECS_U4& uiBufLen) 
throw (CGEMErr)
{
    SECS_B ACKC13 = 0;

    MapDataSet::iterator iter = m_mapDS.find(uiHandle);
    if (iter != m_mapDS.end())
    {
        DataSet* pDS = (*iter).second;
        if (pDS)
        {
            try
            {
                if(!pDS->m_pFile->isEOF())
                {
                    uiCkPnt = pDS->m_pFile->read(pBuf, sizeof(SECS_B), 
                        uiReadLn);
                    uiBufLen = uiCkPnt;
                    pDS->m_uiCkPnt = pDS->m_pFile->getCurPos();
                    uiCkPnt = pDS->m_uiCkPnt;
                }
                else
                {
                    uiCkPnt = UINT_MAX;
                    ACKC13 = 8; //ERROR: End of Data
                }
            }   
            catch (CGEMErr& GErr) 
            {
                std::string sErrDesc;
                format(sErrDesc,  "Unable to read handle %u data: %s", 
                    uiHandle, GErr.what());
                onError("TSEMApi", sErrDesc.c_str());

                ACKC13 = 7; //ERROR: Cannot Continue
            }
        }
    }
    else
    {
        uiCkPnt = UINT_MAX;
        ACKC13 = 6; //ERROR: No open Data Set
    }

    return ACKC13;
}

SECS_B TSEMApi::onDSClose(SECS_U4 uiHandle) 
throw (CGEMErr)
{
    SECS_B ACKC13 = 0;

    MapDataSet::iterator iter = m_mapDS.find(uiHandle);
    if (iter != m_mapDS.end())
    {
        DataSet* pDS = (*iter).second;
        if (pDS)
        {
            delete pDS->m_pFile;
            delete pDS;

            m_mapDS.erase(uiHandle);
        }
    }
    else
    {
        ACKC13 = 6; //ERROR: No open Data Set
    }

    return ACKC13;
}

void* TSEMApi::thDownloadDSFromHost(void* pvParam)
{
    TSEMApi* pDrv = static_cast<TSEMApi*>(pvParam);
    assert(pDrv);

    try
    {
        pDrv->downloadDSFromHost(pDrv->m_sDSName.c_str());
    }
    catch(CGEMErr& GErr)
    {
        pDrv->onError("TSEMApi", GErr.what());
    }

    return NULL;
}

void TSEMApi::mapPPtoFile(const char* pszPPID, std::string& sFileName)
{
    char szPPDir[PATH_MAX + 1];
    SECS_COUNT nLen = m_pCfg->getVarValue("GemPPDir", szPPDir);
    szPPDir[nLen] = '\0';
    format(sFileName, "%s/%s/%s", m_pCfg->getRTPath(), szPPDir, pszPPID);
}

void TSEMApi::mapDStoFile(const char* DSName, std::string& sFileName)
{
    char szDSDir[PATH_MAX + 1];
    SECS_COUNT nLen = m_pCfg->getVarValue("GemDSDir", szDSDir);
    szDSDir[nLen] = '\0';
    format(sFileName, "%s/%s/%s", m_pCfg->getRTPath(), szDSDir, DSName);
}

long TSEMApi::getPPSize(const char* pszPPID)
{
    long lRet = -1;
    try
    {
        std::string sPPIDHex = str2hex(pszPPID);

        if(m_pPPCatalog->exist(sPPIDHex.c_str()))
        {
            std::string sFileName;
            mapPPtoFile(sPPIDHex.c_str(), sFileName);

            File file(sFileName.c_str(), "rb");
            file.seekTo(0L, SEEK_SET);
            file.seekTo(0L, SEEK_END);
            lRet = file.getCurPos();
        }
    }
    catch (CGEMErr& GErr)
    {
        std::string sErrDesc;
        format(sErrDesc, "Error while getting the PP '%s' size: %s",
            pszPPID, GErr.what());
        onError("TSEMApi", sErrDesc.c_str());
    }

    return lRet;
}

bool TSEMApi::getPPData(const char* pszPPID, unsigned char* pBody, 
                        unsigned int uiSize)
{
    bool bRet = false;

    try
    {
        std::string sPPIDHex = str2hex(pszPPID);

        if(m_pPPCatalog->exist(sPPIDHex.c_str()))
        {
            std::string sFileName;
            mapPPtoFile(sPPIDHex.c_str(), sFileName);

            File file(sFileName.c_str(), "rb");
            file.read(pBody, sizeof(unsigned char), uiSize);

            bRet =  true;
        }
    }
    catch (CGEMErr& GErr)
    {
        std::string sErrDesc;
        format(sErrDesc, "Error while getting the PP '%s' data: %s",
            pszPPID, GErr.what());
        onError("TSEMApi", sErrDesc.c_str());
    }

    return bRet;
}

bool TSEMApi::writePPData(const char* pszPPID, 
                          const unsigned char* pBody, 
                          unsigned int uiSize)
{
    bool bRet = false;

    std::string sErrDesc;

    try
    {
        if (validatePP(pszPPID, pBody, uiSize))
        {
            std::string sPPIDHex = str2hex(pszPPID);

            std::string sFileName;
            mapPPtoFile(sPPIDHex.c_str(), sFileName);    

            File file(sFileName.c_str(), "wb");
            file.write(pBody, sizeof(unsigned char), uiSize);

            //also add the name of pp file to the catalog
            m_pPPCatalog->add(sPPIDHex.c_str());
            
            //update the equipment dependent library
            updateEquipLibPPIDList();
            
            bRet = true;
        }
        else
        {
            format(sErrDesc, "The Process Program '%s'"
                " verification failed", pszPPID);
            onError("TSEMApi", sErrDesc.c_str());
        }
    }
    catch (CGEMErr& GErr)
    {
        format(sErrDesc, "Error while writing the PP '%s' data: %s",
            pszPPID, GErr.what());
        onError("TSEMApi", sErrDesc.c_str());
    }

    if(bRet == false)
    {
        try
        {
            if(sErrDesc.size() > 256)
            {
                sErrDesc.resize(256);
            }
            getCfg()->setVarValue("GemPPError", sErrDesc.c_str(), 
                sErrDesc.size());

            //this is strange, but SECSIM PRO's i_pp gem compliance
            //script does not accepts GemBadPPDownload event if 
            //it is sent immediately after we figure out that 
            //the Process program is invalid(suspected something 
            //wrong in SECSIM PRO), so we need to wait a little.
            Thread::sleep(300);
            m_pCfg->noteEvent("GemBadPPDownload");
        }
        catch (CGEMErr& GErr)
        {
            format(sErrDesc, "Error while writing the PP '%s' data: %s",
                pszPPID, GErr.what());
            onError("TSEMApi", sErrDesc.c_str());
        }
    }

    return bRet;
}


void TSEMApi::getDirContent(const char* pszDirName, 
                          std::list<std::string>& lstContent)
{
    assert(pszDirName != NULL);

#ifdef WIN32

    WIN32_FIND_DATA FileData; 
    HANDLE hSearch; 
    char szDirPath[PATH_MAX + 1]; 
    char szNewPath[PATH_MAX + 1]; 

    sprintf(szNewPath, "%s", pszDirName);

    //storing the current directory
    GetCurrentDirectory(PATH_MAX, szDirPath);

    if (SetCurrentDirectory(szNewPath))
    {
        // Start searching for all files in the current directory. 
        hSearch = FindFirstFile("*.*", &FileData); 
        if (hSearch != INVALID_HANDLE_VALUE) 
        { 
            addFoundFiletoList(FileData, lstContent);

            bool bFinished = false;
            while (!bFinished) 
            { 
                if (FindNextFile(hSearch, &FileData)) 
                {
                    addFoundFiletoList(FileData, lstContent);
                }
                else
                {
                    bFinished = true; 
                }
            } 
            // Close the search handle. 
            FindClose(hSearch);
        }
        SetCurrentDirectory(szDirPath);
    }
    else
    {
        std::string sErrDesc;
        format(sErrDesc, "%s directory does not exist", szNewPath);
        onError("TSEMApi", sErrDesc.c_str());
    }
#else
    DIR* dir = NULL;;
    struct dirent* entry;
    char szEntryPath[PATH_MAX + 1];
    size_t pathLen;

    //Copy the dir name to the szEntryPath
    strncpy(szEntryPath, pszDirName, sizeof(szEntryPath));
    pathLen = strlen(pszDirName);

    if (szEntryPath[pathLen - 1] != '/')
    {
        szEntryPath[pathLen] = '/';
        szEntryPath[pathLen + 1] = '\0';
        ++pathLen;
    }

    //Starting the directory processing
    dir = opendir(pszDirName);

    if (dir != NULL)
    {
        while((entry = readdir(dir)) != NULL)
        {
            strncpy(szEntryPath + pathLen, entry->d_name, 
                sizeof(szEntryPath) - pathLen);

            struct stat st;
            lstat(szEntryPath, &st);

            if (S_ISREG(st.st_mode))
            {
                lstContent.push_back(entry->d_name);
            }
        }
        closedir(dir);
    }
    else
    {
        std::string sErrDesc;
        format(sErrDesc, "%s directory does not exist", pszDirName);
        onError("TSEMApi", sErrDesc.c_str());
    }
    
#endif //#ifdef WIN32
}

void TSEMApi::getPPList(std::list<std::string>& lstPP)
{
    std::list<std::string> lstPPTemp;
    m_pPPCatalog->getAll(lstPPTemp);

    std::string sPPID;
    std::list<std::string>::iterator iter;
    for(iter = lstPPTemp.begin(); iter != lstPPTemp.end(); ++iter)
    {
        *iter = hex2str(*iter);
    }
    lstPP = lstPPTemp;
}

void TSEMApi::getDSList(std::list<std::string>& lstDS)
{
    const char* pszDSDir = getDSDir();
    if(pszDSDir)
    {
        getDirContent(pszDSDir, lstDS);
    }
    else
    {
        onError("TSEMApi", "GemDSDir variable is not set,"
            " unable to access DS directory");
    }
}

bool TSEMApi::deleteDS(const char* pszDSName)
{
    bool bRet = false;

    try
    {
        std::string sFileName;
        mapDStoFile(pszDSName, sFileName);
        
        File::remove(sFileName.c_str());
        bRet= true;
    }
    catch (CGEMErr& GErr)
    {
        std::string sErrDesc;
        format(sErrDesc, "Error while deleting the DS '%s': %s",
            pszDSName, GErr.what());
        onError("TSEMApi", sErrDesc.c_str());
    }

    return bRet;   
}

bool TSEMApi::deletePP(const char* pszPPID)
{
    bool bRet = false;

    try
    {
        std::string sPPIDHex = str2hex(pszPPID);

        std::string sFileName;
        mapPPtoFile(sPPIDHex.c_str(), sFileName);

        File::remove(sFileName.c_str());
        bRet = m_pPPCatalog->remove(sPPIDHex.c_str());

        //update the equipment dependent library
        updateEquipLibPPIDList();
    }
    catch (CGEMErr& GErr)
    {
        std::string sErrDesc;
        format(sErrDesc, "Error while deleting the PP '%s': %s",
            pszPPID, GErr.what());
        onError("TSEMApi", sErrDesc.c_str());
    }

    return bRet;   
}

#ifdef WIN32
void TSEMApi::addFoundFiletoList(WIN32_FIND_DATA& FileData, 
                               std::list<std::string>& lstFiles)
{
    char* pchFileName = FileData.cFileName;
    if (strcmp(pchFileName, ".") != 0 && 
        strcmp(pchFileName, "..") != 0 &&
        !(FileData.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY))
    {
        char* pchItem = new char[MAX_PPID + 1];
        memset(pchItem, 0, MAX_PPID + 1);

        //avoid the problems with buffer overflow
        if (strlen(FileData.cFileName) <= MAX_PPID)
        {
            strcpy(pchItem, FileData.cFileName);
        }
        else
        {
            strncpy(pchItem, FileData.cFileName, MAX_PPID);
        }

        lstFiles.push_back(pchItem);

        delete[] pchItem;
    }
}
#endif

TSEMTestSites::TSEMTestSites(const std::list<unsigned int>& lstSites)
    : m_bSingle(false)
{
    m_lstDefault.assign(lstSites.begin(), lstSites.end());
    assignDefault();
}

TSEMTestSites::~TSEMTestSites()
{

}

void TSEMTestSites::setOnce(const std::list<unsigned int>& lstSites)
{
    m_lstSingle.assign(lstSites.begin(), lstSites.end());
    m_bSingle = true;
}

bool TSEMTestSites::set(const std::list<unsigned int>& lstSites, bool bEnable)
{
    std::list<unsigned int>::const_iterator iter;
    std::map<unsigned int, bool>::iterator iterMap;

    if(lstSites.empty())
    {
        for(iterMap = m_mapDefault.begin(); 
            iterMap != m_mapDefault.end();
            ++iterMap)
        {
            (*iterMap).second = bEnable;
        }
    }
    else
    {
        for (iter = lstSites.begin();  iter != lstSites.end(); ++iter)
        {
            iterMap = m_mapDefault.find(*iter);
            if(iterMap != m_mapDefault.end())
            {
                (*iterMap).second = bEnable;
            }
            else    
            {
                assignDefault();
                return false;
            }
        }
    }

    m_lstDefault.clear();

    for(iterMap = m_mapDefault.begin(); 
        iterMap != m_mapDefault.end();
        ++iterMap)
    {
        if((*iterMap).second == true)
        {
            m_lstDefault.push_back((*iterMap).first);
        }
    }
   
    return true;
}

void TSEMTestSites::get(std::list<unsigned int>& lstSites)
{
    if(m_bSingle)
    {
        lstSites.assign(m_lstSingle.begin(), m_lstSingle.end());
        m_bSingle = false;
    }
    else
    {
        lstSites.assign(m_lstDefault.begin(), m_lstDefault.end());
    }
}

void TSEMTestSites::assignDefault()
{
    m_mapDefault.clear();
    
    std::list<unsigned int>::iterator iter;
    for (iter = m_lstDefault.begin(); iter != m_lstDefault.end(); ++iter)
    {
        m_mapDefault[*iter] = true;
    }
}
