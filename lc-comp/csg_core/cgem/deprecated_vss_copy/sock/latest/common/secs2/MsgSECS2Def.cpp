//-----------------------------------------------------------------------------
//
//  Workfile:       MsgSECS2Def.cpp
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        17/2/2007 (dd/mm/yyyy)
//
//  Author:         Armen Margaryan
//
//  Description:    SECS2 messages definitions.
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           17/2/2007
//  Author:         Armen Margaryan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------

#include "MsgSECS2Def.h"
#include "HSMSMsgHelper.h"
#include <ctype.h>

using namespace amcl::sock::hsms;

void readNextSEMI_A(CSECSMsg& msg, std::string& sVal)
{
    char* pszData = NULL;

    eSEMISecsType type = msg.GetNextDataType();
    if (type == SEMI_A || type == SEMI_B) 
    {
        SECS_COUNT nCount = msg.GetNextDataCount();
       
        if(nCount)
        {
            pszData = new char[nCount];

            nCount = msg.GetDataItemNextValue(type, pszData);
            sVal.assign(pszData, nCount);

            delete[] pszData;
        }
        else
        {
            msg.skipDataItem();
            sVal = "";
        }
    }
    else
    {
        delete[] pszData;
        throw SECSError::invalid_message_error();
    }
}

bool isDateTimeValid(const std::string& sDateTime)
{
    size_t nSize = sDateTime.size();

    if(!(nSize == TIME12_STR || nSize == TIME16_STR))
    {
        return false;
    }

    for (size_t i = 0; i < nSize; ++i)
    {
        if(!isdigit(sDateTime[i]))
        {
            return false;
        }
    }

    tm tmpTime;
    if (nSize == TIME12_STR)
    {
        // 12 digits (YYMMDDHHmmSS) format
        sscanf(sDateTime.c_str(), "%2d%2d%2d%2d%2d%2d",
            &tmpTime.tm_year,
            &tmpTime.tm_mon,
            &tmpTime.tm_mday,
            &tmpTime.tm_hour,
            &tmpTime.tm_min,
            &tmpTime.tm_sec);

        if((tmpTime.tm_year >= 0 && tmpTime.tm_year  <= 99) &&
            (tmpTime.tm_mon  >= 1  && tmpTime.tm_mon  <= 12) &&
            (tmpTime.tm_mday >= 1  && tmpTime.tm_mday <= 31) &&
            (tmpTime.tm_hour >= 0  && tmpTime.tm_hour <= 23) &&
            (tmpTime.tm_min  >= 0  && tmpTime.tm_min  <= 59) &&
            (tmpTime.tm_sec  >= 0  && tmpTime.tm_sec  <= 59))
        {
            if (tmpTime.tm_year < 70) 
            {
                tmpTime.tm_year += 2000;
            } 
            else 
            {
                tmpTime.tm_year += 1900;
            }

            tmpTime.tm_year -= 1900;
            tmpTime.tm_mon -=1;
        }
        else
        {
            return false;
        }
    }
    else if(nSize == TIME16_STR)
    {
        // 16 digits (YYYYMMDDHHmmSScc) format
        sscanf(sDateTime.c_str(), "%4d%2d%2d%2d%2d%2d",
            &tmpTime.tm_year,
            &tmpTime.tm_mon,
            &tmpTime.tm_mday,
            &tmpTime.tm_hour,
            &tmpTime.tm_min,
            &tmpTime.tm_sec
            );

        if((tmpTime.tm_year >= 0  && tmpTime.tm_year <= 9999) &&
            (tmpTime.tm_mon  >= 1  && tmpTime.tm_mon  <= 12)   &&
            (tmpTime.tm_mday >= 1  && tmpTime.tm_mday <= 31)   &&
            (tmpTime.tm_hour >= 0  && tmpTime.tm_hour <= 23)   &&
            (tmpTime.tm_min  >= 0  && tmpTime.tm_min  <= 59)   &&
            (tmpTime.tm_sec  >= 0  && tmpTime.tm_sec  <= 59))
        {

            tmpTime.tm_year -= 1900;
            tmpTime.tm_mon -=1;
        }
        else
        {
            return false;
        }
    }
    else
    {
       return false;
    }

    //do not use DST
    tmpTime.tm_isdst = -1;
    time_t ht = mktime(&tmpTime);
    if (ht == -1)
    {
        return false;
    }

    return true;
}

eMsgStatus HostRecvS1F1::process(const char* pMsgBuf, size_t nBufLen)
{
    MsgSECS2Recv::process(pMsgBuf, nBufLen);

    eMsgStatus ret = MSST_FAIL_WRONG_CONTENT;
    try
    {
        CSECSMsg msg((SECS_BYTE*)pMsgBuf, nBufLen);
        if(msg.GetStream() == 1 && 
            msg.GetFunction() == 1 && 
            msg.GetWBit() == 1)
        {
            if(msg.GetLength() == MSG_HSIZE)
            {
                ret = MSST_OK;
            }
        }
    }
    catch(SECSError::SECS_error)
    {
    }

    return ret;
}

eMsgStatus HostRecvS1F1::composeReply(char* pMsgBuf, size_t nMsgMaxLen,
                                      size_t& nMsgLen) const
{
    MsgSECS2Recv::composeReply(pMsgBuf, nMsgMaxLen, nMsgLen);   

    eMsgStatus ret = MSST_FAIL_WRONG_CONTENT;

    try
    {
        CSECSMsg msg((SECS_BYTE*)pMsgBuf, nMsgMaxLen);
        msg.PrepareResponseBuffer();
        msg.AddFirstDataItem(SEMI_L, NULL, 0);
        
        nMsgLen = msg.GetLength();
        ret = MSST_OK;
    }
    catch(SECSError::SECS_error)
    {
    }

    return ret;
}

eMsgStatus HostRecvS1F13::process(const char* pMsgBuf, size_t nBufLen)
{
    MsgSECS2Recv::process(pMsgBuf, nBufLen);

    eMsgStatus ret = MSST_FAIL_WRONG_CONTENT;
    try
    {
        CSECSMsg msg((SECS_BYTE*)pMsgBuf, nBufLen);
        if(msg.GetStream() == 1 && 
            msg.GetFunction() == 13 && 
            msg.GetWBit() == 1)
        {
            SECS_COUNT nCount = msg.GetDataItemFirstValue(SEMI_L, NULL);
            if(nCount == 2)
            {
                readNextSEMI_A(msg, m_MDLN);
                readNextSEMI_A(msg, m_SOFTREV);

                if(m_MDLN.size() <= MAX_MDLN_STR && 
                    m_SOFTREV.size() <= MAX_SOFTREV_STR)
                {
                    ret = MSST_OK;
                }
            }
        }
    }
    catch(SECSError::SECS_error)
    {
    }

    return ret;
}

eMsgStatus HostRecvS1F13::composeReply(char* pMsgBuf, size_t nMsgMaxLen,
                                       size_t& nMsgLen) const
{
    MsgSECS2Recv::composeReply(pMsgBuf, nMsgMaxLen, nMsgLen);

    eMsgStatus ret = MSST_FAIL_WRONG_CONTENT;
    try
    {
        CSECSMsg msg((SECS_BYTE*)pMsgBuf, nMsgMaxLen);
        msg.PrepareResponseBuffer();
        msg.AddFirstDataItem(SEMI_L, NULL, 2);
        msg.AddNextDataItem(SEMI_B, &m_COMMACK, 1);
        msg.AddNextDataItem(SEMI_L, NULL, 0);
        
        nMsgLen = msg.GetLength();
        ret = MSST_OK;
    }
    catch(SECSError::SECS_error)
    {
    }

    return ret;
}

eMsgStatus HostRecvS2F17::process(const char* pMsgBuf, size_t nBufLen)
{
    MsgSECS2Recv::process(pMsgBuf, nBufLen);

    eMsgStatus ret = MSST_FAIL_WRONG_CONTENT;
    try
    {
        CSECSMsg msg((SECS_BYTE*)pMsgBuf, nBufLen);
        if(msg.GetStream() == 2 && 
            msg.GetFunction() == 17 && 
            msg.GetWBit() == 1)
        {
            if(msg.GetLength() == MSG_HSIZE)
            {
                ret = MSST_OK;
            }
        }
    }
    catch(SECSError::SECS_error)
    {
    }

    return ret;
}

eMsgStatus HostRecvS2F17::composeReply(char* pMsgBuf, size_t nMsgMaxLen,
                                       size_t& nMsgLen) const
{
    MsgSECS2Recv::composeReply(pMsgBuf, nMsgMaxLen, nMsgLen);

    eMsgStatus ret = MSST_FAIL_WRONG_CONTENT;
    try
    {
        struct timeb curTime;
        ftime(&curTime);
        struct tm* localTime = localtime(&curTime.time);

        char szDate[TIME16_STR + 1] = {0};
        if(m_b16ByteFormat)
        {
            //16 byte format is used
            sprintf(szDate, "%04d%02d%02d%02d%02d%02d%02d", 
                localTime->tm_year + 1900,
                localTime->tm_mon + 1,
                localTime->tm_mday,
                localTime->tm_hour,
                localTime->tm_min,
                localTime->tm_sec,
                curTime.millitm / 10);
        }
        else
        {
            //16 byte format is used
            sprintf(szDate, "%2d%2d%2d%2d%2d%2d", 
                localTime->tm_year + 1900,
                localTime->tm_mon + 1,
                localTime->tm_mday,
                localTime->tm_hour,
                localTime->tm_min,
                localTime->tm_sec);
        }

        CSECSMsg msg((SECS_BYTE*)pMsgBuf, nMsgMaxLen);
        msg.PrepareResponseBuffer();
        msg.AddFirstDataItem(SEMI_A, szDate, TIME16_STR);

        nMsgLen = msg.GetLength();
        ret = MSST_OK;
    }
    catch(SECSError::SECS_error)
    {
    }

    return ret;
}

eMsgStatus HostRecvS5F1::process(const char* pMsgBuf, size_t nBufLen)
{
    MsgSECS2Recv::process(pMsgBuf, nBufLen);

    eMsgStatus ret = MSST_FAIL_WRONG_CONTENT;
    try
    {
        CSECSMsg msg((SECS_BYTE*)pMsgBuf, nBufLen);
        if(msg.GetStream() == 5 && 
            msg.GetFunction() == 1)
        {
            SECS_COUNT nCount = msg.GetDataItemFirstValue(SEMI_L, NULL);
            if(nCount == 3)
            {
                msg.GetDataItemNextValue(SEMI_B, &m_ALCD);
                msg.GetDataItemNextValue(SEMI_U4, &m_ALID);
                readNextSEMI_A(msg, m_ALTX);

                if(m_ALTX.size() <= MAX_ALARM_TEXT_STR)
                {
                    ret = MSST_OK;
                }
            }
        }
    }
    catch(SECSError::SECS_error)
    {
    }

    return ret;
}

eMsgStatus HostRecvS5F1::composeReply(char* pMsgBuf, size_t nMsgMaxLen,
                                      size_t& nMsgLen) const
{
    MsgSECS2Recv::composeReply(pMsgBuf, nMsgMaxLen, nMsgLen);

    eMsgStatus ret = MSST_FAIL_WRONG_CONTENT;
    try
    {
        CSECSMsg msg((SECS_BYTE*)pMsgBuf, nMsgMaxLen);
        msg.PrepareResponseBuffer();
        msg.AddFirstDataItem(SEMI_B, &m_ACKC5, 1);

        nMsgLen = msg.GetLength();
        ret = MSST_OK;
    }
    catch(SECSError::SECS_error)
    {
    }

    return ret;
}

eMsgStatus HostRecvS6F1::process(const char* pMsgBuf, size_t nBufLen)
{
    MsgSECS2Recv::process(pMsgBuf, nBufLen);

    eMsgStatus ret = MSST_FAIL_WRONG_CONTENT;
    try
    {
        CSECSMsg msg((SECS_BYTE*)pMsgBuf, nBufLen);
        if(msg.GetStream() == 6 && 
            msg.GetFunction() == 1)
        {
            SECS_COUNT nCount = msg.GetDataItemFirstValue(SEMI_L, NULL);
            if(nCount == 4)
            {
                msg.GetDataItemNextValue(SEMI_U4, &m_TRID);
                msg.GetDataItemNextValue(SEMI_U4, &m_SMPLN);
                readNextSEMI_A(msg, m_STIME);

                if(m_STIME.empty())
                {
                    ret = MSST_OK;
                }
                else
                {
                    if(isDateTimeValid(m_STIME))
                    {
                        ret = MSST_OK;
                    }
                }

                //reports
                msg.FillDataItem(&m_SVVals);
                m_SVVals.SetBeginforGetValue();
            }
        }
    }
    catch(SECSError::SECS_error)
    {
    }

    return ret;
}

eMsgStatus HostRecvS6F1::composeReply(char* pMsgBuf, size_t nMsgMaxLen,
                                      size_t& nMsgLen) const
{
    MsgSECS2Recv::composeReply(pMsgBuf, nMsgMaxLen, nMsgLen);

    eMsgStatus ret = MSST_FAIL_WRONG_CONTENT;
    try
    {
        CSECSMsg msg((SECS_BYTE*)pMsgBuf, nMsgMaxLen);
        msg.PrepareResponseBuffer();
        msg.AddFirstDataItem(SEMI_B, &m_ACKC6, 1);

        nMsgLen = msg.GetLength();
        ret = MSST_OK;
    }
    catch(SECSError::SECS_error)
    {
    }

    return ret;
}

eMsgStatus HostRecvS6F11::process(const char* pMsgBuf, size_t nBufLen)
{
    MsgSECS2Recv::process(pMsgBuf, nBufLen);

    eMsgStatus ret = MSST_FAIL_WRONG_CONTENT;
    try
    {
        CSECSMsg msg((SECS_BYTE*)pMsgBuf, nBufLen);
        if(msg.GetStream() == 6 && 
            (msg.GetFunction() == 11 || msg.GetFunction() == 13))
        {
            SECS_COUNT nCount = msg.GetDataItemFirstValue(SEMI_L, NULL);
            if(nCount == 3)
            {
                //skip the DATAID, currently not required
                msg.skipDataItem();
                msg.GetDataItemNextValue(SEMI_U4, &m_CEID);
                //reports
                msg.FillDataItem(&m_RPVals);
                m_RPVals.SetBeginforGetValue();

                ret = MSST_OK;
            }
        }
    }
    catch(SECSError::SECS_error)
    {
    }

    return ret;
}

eMsgStatus HostRecvS6F11::composeReply(char* pMsgBuf, size_t nMsgMaxLen,
                                       size_t& nMsgLen) const
{
    MsgSECS2Recv::composeReply(pMsgBuf, nMsgMaxLen, nMsgLen);

    eMsgStatus ret = MSST_FAIL_WRONG_CONTENT;
    try
    {
        CSECSMsg msg((SECS_BYTE*)pMsgBuf, nMsgMaxLen);
        msg.PrepareResponseBuffer();
        msg.AddFirstDataItem(SEMI_B, &m_ACKC6, 1);

        nMsgLen = msg.GetLength();
        ret = MSST_OK;
    }
    catch(SECSError::SECS_error)
    {
    }

    return ret;
}

eMsgStatus HostRecvS7F3::process(const char* pMsgBuf, size_t nBufLen)
{
    MsgSECS2Recv::process(pMsgBuf, nBufLen);

    eMsgStatus ret = MSST_FAIL_WRONG_CONTENT;
    try
    {
        CSECSMsg msg((SECS_BYTE*)pMsgBuf, nBufLen);
        if(msg.GetStream() == 7 && 
            msg.GetFunction() == 3 &&
            msg.GetWBit() == 1)
        {
            SECS_COUNT nCount = msg.GetDataItemFirstValue(SEMI_L, NULL);
            if(nCount == 2)
            {
                readNextSEMI_A(msg, m_PPID);
                if(m_PPID.size() <= MAX_PPID_STR)
                {
                    readNextSEMI_A(msg, m_PPBODY);
                    ret = MSST_OK;
                }
            }
        }
    }
    catch(SECSError::SECS_error)
    {
    }

    return ret;
}

eMsgStatus HostRecvS7F3::composeReply(char* pMsgBuf, size_t nMsgMaxLen,
                                      size_t& nMsgLen) const
{
    MsgSECS2Recv::composeReply(pMsgBuf, nMsgMaxLen, nMsgLen);

    eMsgStatus ret = MSST_FAIL_WRONG_CONTENT;
    try
    {
        CSECSMsg msg((SECS_BYTE*)pMsgBuf, nMsgMaxLen);
        msg.PrepareResponseBuffer();
        msg.AddFirstDataItem(SEMI_B, &m_ACKC7, 1);

        nMsgLen = msg.GetLength();
        ret = MSST_OK;
    }
    catch(SECSError::SECS_error)
    {
    }

    return ret;
}

eMsgStatus HostRecvS7F5::process(const char* pMsgBuf, size_t nBufLen)
{
    MsgSECS2Recv::process(pMsgBuf, nBufLen);

    eMsgStatus ret = MSST_FAIL_WRONG_CONTENT;
    try
    {
        CSECSMsg msg((SECS_BYTE*)pMsgBuf, nBufLen);
        if(msg.GetStream() == 7 && 
            msg.GetFunction() == 5 &&
            msg.GetWBit() == 1)
        {
            readNextSEMI_A(msg, m_PPID);
            if(m_PPID.size() <= MAX_PPID_STR)
            {
                ret = MSST_OK;
            }
        }
    }
    catch(SECSError::SECS_error)
    {
    }

    return ret;
}

eMsgStatus HostRecvS7F5::composeReply(char* pMsgBuf, size_t nMsgMaxLen,
                                      size_t& nMsgLen) const
{
    MsgSECS2Recv::composeReply(pMsgBuf, nMsgMaxLen, nMsgLen);

    eMsgStatus ret = MSST_FAIL_WRONG_CONTENT;
    try
    {
        CSECSMsg msg((SECS_BYTE*)pMsgBuf, nMsgMaxLen);
        msg.PrepareResponseBuffer();

        if(m_bSuccess)
        {
            msg.AddFirstDataItem(SEMI_L, NULL, 2);
            msg.AddNextDataItem(SEMI_A, m_PPID.c_str(), m_PPID.size());
            msg.AddNextDataItem(SEMI_B, m_PPBODY.c_str(), m_PPBODY.size());
        }
        else
        {
            msg.AddFirstDataItem(SEMI_L, NULL, 0);
        }

        nMsgLen = msg.GetLength();
        ret = MSST_OK;
    }
    catch(SECSError::SECS_error)
    {
    }

    return ret;
}

eMsgStatus HostRecvS10F1::process(const char* pMsgBuf, size_t nBufLen)
{
    MsgSECS2Recv::process(pMsgBuf, nBufLen);

    eMsgStatus ret = MSST_FAIL_WRONG_CONTENT;
    try
    {
        CSECSMsg msg((SECS_BYTE*)pMsgBuf, nBufLen);
        if(msg.GetStream() == 10 && 
            msg.GetFunction() == 1)
        {

            SECS_COUNT nCount = msg.GetDataItemFirstValue(SEMI_L, NULL);
            if(nCount == 2)
            {
                msg.GetDataItemNextValue(SEMI_B, &m_TID);
                readNextSEMI_A(msg, m_TEXT);
                ret = MSST_OK;
            }
        }
    }
    catch(SECSError::SECS_error)
    {
    }

    return ret;
}

eMsgStatus HostRecvS10F1::composeReply(char* pMsgBuf, size_t nMsgMaxLen,
                                      size_t& nMsgLen) const
{
    MsgSECS2Recv::composeReply(pMsgBuf, nMsgMaxLen, nMsgLen);

    eMsgStatus ret = MSST_FAIL_WRONG_CONTENT;
    try
    {
        CSECSMsg msg((SECS_BYTE*)pMsgBuf, nMsgMaxLen);
        msg.PrepareResponseBuffer();
        msg.AddFirstDataItem(SEMI_B, &m_ACKC10, 1);

        nMsgLen = msg.GetLength();
        ret = MSST_OK;
    }
    catch(SECSError::SECS_error)
    {
    }

    return ret;
}

eMsgStatus HostSendS1F3::compose(char* pMsgBuf, size_t nMsgMaxLen, 
                                  uint16_t deviceID, ticket tk, 
                                  size_t& nMsgLen) const
{
    eMsgStatus ret = MSST_FAIL_WRONG_CONTENT;
    try
    {
        HSMSMsgHelper::composeDataMsgReq(deviceID, 1, 3, true, 
            pMsgBuf, MSG_HSIZE, tk);

        CSECSMsg msg((SECS_BYTE*)pMsgBuf, nMsgMaxLen);
        msg.PrepareSendBuffer();

        msg.AddFirstDataItem(SEMI_L, NULL, m_lstVID.size());

        std::list<SECS_U4>::const_iterator it;
        for(it = m_lstVID.begin(); it != m_lstVID.end(); ++it)
        {
            const SECS_U4& VID = *it;
            msg.AddNextDataItem(SEMI_U4, &VID, 1);
        }


        nMsgLen = msg.GetLength();
        ret = MSST_OK;
    }
    catch(SECSError::SECS_error)
    {
    }

    return ret;
}

eMsgStatus HostSendS1F3::processReply(const char* pMsgBuf, size_t nBufLen)
{
    eMsgStatus ret = MSST_FAIL_WRONG_CONTENT;
    try
    {
        CSECSMsg msg((SECS_BYTE*)pMsgBuf, nBufLen);
        if(msg.GetStream() == 1 && 
            msg.GetFunction() == 4)
        {
            msg.FillDataItem(&m_diVals);

            ret = MSST_OK;
        }
    }
    catch(SECSError::SECS_error)
    {
    }

    return ret;
}

eMsgStatus HostSendS1F13::compose(char* pMsgBuf, size_t nMsgMaxLen, 
                                  uint16_t deviceID, ticket tk, 
                                  size_t& nMsgLen) const
{
    eMsgStatus ret = MSST_FAIL_WRONG_CONTENT;
    try
    {
        HSMSMsgHelper::composeDataMsgReq(deviceID, 1, 13, true, 
            pMsgBuf, MSG_HSIZE, tk);

        CSECSMsg msg((SECS_BYTE*)pMsgBuf, nMsgMaxLen);
        msg.PrepareSendBuffer();
        msg.AddFirstDataItem(SEMI_L, NULL, 0);

        nMsgLen = msg.GetLength();
        ret = MSST_OK;
    }
    catch(SECSError::SECS_error)
    {
    }

    return ret;
}


eMsgStatus HostSendS1F13::processReply(const char* pMsgBuf, size_t nBufLen)
{
    eMsgStatus ret = MSST_FAIL_WRONG_CONTENT;
    try
    {
        CSECSMsg msg((SECS_BYTE*)pMsgBuf, nBufLen);
        if(msg.GetStream() == 1 && 
            msg.GetFunction() == 14)
        {
            SECS_COUNT nCount = msg.GetDataItemFirstValue(SEMI_L, NULL);
            if(nCount == 2)
            {
                msg.GetDataItemNextValue(SEMI_B, &m_COMMACK);

                nCount = msg.GetDataItemNextValue(SEMI_L, NULL);
                if(nCount == 2)
                {
                    readNextSEMI_A(msg, m_MDLN);
                    readNextSEMI_A(msg, m_SOFTREV);

                    if(m_MDLN.size() <= MAX_MDLN_STR && 
                        m_SOFTREV.size() <= MAX_SOFTREV_STR)
                    {
                        ret = MSST_OK;
                    }
                }
            }
        }
    }
    catch(SECSError::SECS_error)
    {
    }

    return ret;
}

eMsgStatus HostSendS1F15::compose(char* pMsgBuf, size_t nMsgMaxLen, 
                                  uint16_t deviceID, ticket tk, 
                                  size_t& nMsgLen) const
{
    eMsgStatus ret = MSST_FAIL_WRONG_CONTENT;
    try
    {
        HSMSMsgHelper::composeDataMsgReq(deviceID, 1, 15, true, 
            pMsgBuf, MSG_HSIZE, tk);

        CSECSMsg msg((SECS_BYTE*)pMsgBuf, nMsgMaxLen);
        msg.PrepareSendBuffer();

        nMsgLen = msg.GetLength();
        ret = MSST_OK;
    }
    catch(SECSError::SECS_error)
    {
    }

    return ret;
}

eMsgStatus HostSendS1F15::processReply(const char* pMsgBuf, size_t nBufLen)
{
    eMsgStatus ret = MSST_FAIL_WRONG_CONTENT;
    try
    {
        CSECSMsg msg((SECS_BYTE*)pMsgBuf, nBufLen);
        if(msg.GetStream() == 1 && 
            msg.GetFunction() == 16)
        {
            msg.GetDataItemFirstValue(SEMI_B, &m_OFLACK);
            ret = MSST_OK;
        }
    }
    catch(SECSError::SECS_error)
    {
    }

    return ret;
}

eMsgStatus HostSendS1F17::compose(char* pMsgBuf, size_t nMsgMaxLen, 
                                  uint16_t deviceID, ticket tk, 
                                  size_t& nMsgLen) const
{
    eMsgStatus ret = MSST_FAIL_WRONG_CONTENT;
    try
    {
        HSMSMsgHelper::composeDataMsgReq(deviceID, 1, 17, true, 
            pMsgBuf, MSG_HSIZE, tk);

        CSECSMsg msg((SECS_BYTE*)pMsgBuf, nMsgMaxLen);
        msg.PrepareSendBuffer();

        nMsgLen = msg.GetLength();
        ret = MSST_OK;
    }
    catch(SECSError::SECS_error)
    {
    }

    return ret;
}

eMsgStatus HostSendS1F17::processReply(const char* pMsgBuf, size_t nBufLen)
{
    eMsgStatus ret = MSST_FAIL_WRONG_CONTENT;
    try
    {
        CSECSMsg msg((SECS_BYTE*)pMsgBuf, nBufLen);
        if(msg.GetStream() == 1 && 
            msg.GetFunction() == 18)
        {
            msg.GetDataItemFirstValue(SEMI_B, &m_ONLACK);
            ret = MSST_OK;
        }
    }
    catch(SECSError::SECS_error)
    {
    }

    return ret;
}

eMsgStatus HostSendS2F15::compose(char* pMsgBuf, size_t nMsgMaxLen, 
                                  uint16_t deviceID, ticket tk, 
                                  size_t& nMsgLen) const
{
    eMsgStatus ret = MSST_FAIL_WRONG_CONTENT;
    try
    {
        HSMSMsgHelper::composeDataMsgReq(deviceID, 2, 15, true, 
            pMsgBuf, MSG_HSIZE, tk);

        CSECSMsg msg((SECS_BYTE*)pMsgBuf, nMsgMaxLen);
        msg.PrepareSendBuffer();

        msg.AddFirstDataItem(SEMI_L, NULL, m_lstVals.size());

        std::list<ECVAL>::const_iterator it;
        for(it = m_lstVals.begin(); it != m_lstVals.end(); ++it)
        {
            const ECVAL& val = *it;
            msg.AddNextDataItem(SEMI_L, NULL, 2);
            msg.AddNextDataItem(SEMI_U4, &val.m_ECID, 1);
            msg.AddDataItem(val.m_pECVAL);
        }

        nMsgLen = msg.GetLength();
        ret = MSST_OK;
    }
    catch(SECSError::SECS_error)
    {
    }

    return ret;
}

eMsgStatus HostSendS2F15::processReply(const char* pMsgBuf, size_t nBufLen)
{
    eMsgStatus ret = MSST_FAIL_WRONG_CONTENT;
    try
    {
        CSECSMsg msg((SECS_BYTE*)pMsgBuf, nBufLen);
        if(msg.GetStream() == 2 && 
            msg.GetFunction() == 16)
        {
            msg.GetDataItemFirstValue(SEMI_B, &m_EAC);
            ret = MSST_OK;
        }
    }
    catch(SECSError::SECS_error)
    {
    }

    return ret;
}

eMsgStatus HostSendS2F17::compose(char* pMsgBuf, size_t nMsgMaxLen, 
                                  uint16_t deviceID, ticket tk, 
                                  size_t& nMsgLen) const
{
    eMsgStatus ret = MSST_FAIL_WRONG_CONTENT;
    try
    {
        HSMSMsgHelper::composeDataMsgReq(deviceID, 2, 17, true, 
            pMsgBuf, MSG_HSIZE, tk);

        CSECSMsg msg((SECS_BYTE*)pMsgBuf, nMsgMaxLen);
        msg.PrepareSendBuffer();

        nMsgLen = msg.GetLength();
        ret = MSST_OK;
    }
    catch(SECSError::SECS_error)
    {
    }

    return ret;
}

eMsgStatus HostSendS2F17::processReply(const char* pMsgBuf, size_t nBufLen)
{
    eMsgStatus ret = MSST_FAIL_WRONG_CONTENT;
    try
    {
        CSECSMsg msg((SECS_BYTE*)pMsgBuf, nBufLen);
        if(msg.GetStream() == 2 && 
            msg.GetFunction() == 18)
        {
            readNextSEMI_A(msg, m_TIME);
            ret = MSST_OK;
        }
    }
    catch(SECSError::SECS_error)
    {
    }

    return ret;
}

eMsgStatus HostSendS2F31::compose(char* pMsgBuf, size_t nMsgMaxLen, 
                                  uint16_t deviceID, ticket tk, 
                                  size_t& nMsgLen) const
{
    eMsgStatus ret = MSST_FAIL_WRONG_CONTENT;
    try
    {
        HSMSMsgHelper::composeDataMsgReq(deviceID, 2, 31, true, 
            pMsgBuf, MSG_HSIZE, tk);

        CSECSMsg msg((SECS_BYTE*)pMsgBuf, nMsgMaxLen);
        msg.PrepareSendBuffer();
        msg.AddFirstDataItem(SEMI_A, m_TIME.c_str(), m_TIME.size());

        nMsgLen = msg.GetLength();
        ret = MSST_OK;
    }
    catch(SECSError::SECS_error)
    {
    }

    return ret;
}

eMsgStatus HostSendS2F31::processReply(const char* pMsgBuf, size_t nBufLen)
{
    eMsgStatus ret = MSST_FAIL_WRONG_CONTENT;
    try
    {
        CSECSMsg msg((SECS_BYTE*)pMsgBuf, nBufLen);
        if(msg.GetStream() == 2 && 
            msg.GetFunction() == 32)
        {
            msg.GetDataItemFirstValue(SEMI_B, &m_TIACK);
            ret = MSST_OK;
        }
    }
    catch(SECSError::SECS_error)
    {
    }

    return ret;
}

eMsgStatus HostSendS2F33::compose(char* pMsgBuf, size_t nMsgMaxLen, 
                                  uint16_t deviceID, ticket tk, 
                                  size_t& nMsgLen) const
{
    eMsgStatus ret = MSST_FAIL_WRONG_CONTENT;
    try
    {
        HSMSMsgHelper::composeDataMsgReq(deviceID, 2, 33, true, 
            pMsgBuf, MSG_HSIZE, tk);

        CSECSMsg msg((SECS_BYTE*)pMsgBuf, nMsgMaxLen);
        msg.PrepareSendBuffer();
        msg.AddFirstDataItem(SEMI_L, NULL, 2);
        msg.AddNextDataItem(SEMI_U4, &m_DATAID, 1);
        msg.AddDataItem(&m_diParams);

        nMsgLen = msg.GetLength();
        ret = MSST_OK;
    }
    catch(SECSError::SECS_error)
    {
    }

    return ret;
}

eMsgStatus HostSendS2F33::processReply(const char* pMsgBuf, size_t nBufLen)
{
    eMsgStatus ret = MSST_FAIL_WRONG_CONTENT;
    try
    {
        CSECSMsg msg((SECS_BYTE*)pMsgBuf, nBufLen);
        if(msg.GetStream() == 2 && 
            msg.GetFunction() == 34)
        {
            msg.GetDataItemFirstValue(SEMI_B, &m_DRACK);
            ret = MSST_OK;
        }
    }
    catch(SECSError::SECS_error)
    {
    }

    return ret;
}

eMsgStatus HostSendS2F35::compose(char* pMsgBuf, size_t nMsgMaxLen, 
                                  uint16_t deviceID, ticket tk, 
                                  size_t& nMsgLen) const
{
    eMsgStatus ret = MSST_FAIL_WRONG_CONTENT;
    try
    {
        HSMSMsgHelper::composeDataMsgReq(deviceID, 2, 35, true, 
            pMsgBuf, MSG_HSIZE, tk);

        CSECSMsg msg((SECS_BYTE*)pMsgBuf, nMsgMaxLen);
        msg.PrepareSendBuffer();
        msg.AddFirstDataItem(SEMI_L, NULL, 2);
        msg.AddNextDataItem(SEMI_U4, &m_DATAID, 1);
        msg.AddDataItem(&m_diParams);

        nMsgLen = msg.GetLength();
        ret = MSST_OK;
    }
    catch(SECSError::SECS_error)
    {
    }

    return ret;
}

eMsgStatus HostSendS2F35::processReply(const char* pMsgBuf, size_t nBufLen)
{
    eMsgStatus ret = MSST_FAIL_WRONG_CONTENT;
    try
    {
        CSECSMsg msg((SECS_BYTE*)pMsgBuf, nBufLen);
        if(msg.GetStream() == 2 && 
            msg.GetFunction() == 36)
        {
            msg.GetDataItemFirstValue(SEMI_B, &m_LRACK);
            ret = MSST_OK;
        }
    }
    catch(SECSError::SECS_error)
    {
    }

    return ret;
}

eMsgStatus HostSendS2F37::compose(char* pMsgBuf, size_t nMsgMaxLen, 
                                  uint16_t deviceID, ticket tk, 
                                  size_t& nMsgLen) const
{
    eMsgStatus ret = MSST_FAIL_WRONG_CONTENT;
    try
    {
        HSMSMsgHelper::composeDataMsgReq(deviceID, 2, 37, true, 
            pMsgBuf, MSG_HSIZE, tk);

        CSECSMsg msg((SECS_BYTE*)pMsgBuf, nMsgMaxLen);
        msg.PrepareSendBuffer();
        msg.AddFirstDataItem(SEMI_L, NULL, 2);
        msg.AddNextDataItem(SEMI_BOOL, &m_CEED, 1);
        msg.AddDataItem(&m_diParams);

        nMsgLen = msg.GetLength();
        ret = MSST_OK;
    }
    catch(SECSError::SECS_error)
    {
    }

    return ret;
}

eMsgStatus HostSendS2F37::processReply(const char* pMsgBuf, size_t nBufLen)
{
    eMsgStatus ret = MSST_FAIL_WRONG_CONTENT;
    try
    {
        CSECSMsg msg((SECS_BYTE*)pMsgBuf, nBufLen);
        if(msg.GetStream() == 2 && 
            msg.GetFunction() == 38)
        {
            msg.GetDataItemFirstValue(SEMI_B, &m_ERACK);
            ret = MSST_OK;
        }
    }
    catch(SECSError::SECS_error)
    {
    }

    return ret;
}

eMsgStatus HostSendS2F41::compose(char* pMsgBuf, size_t nMsgMaxLen, 
                                  uint16_t deviceID, ticket tk, 
                                  size_t& nMsgLen) const
{
    eMsgStatus ret = MSST_FAIL_WRONG_CONTENT;
    try
    {
        HSMSMsgHelper::composeDataMsgReq(deviceID, 2, 41, true, 
            pMsgBuf, MSG_HSIZE, tk);

        CSECSMsg msg((SECS_BYTE*)pMsgBuf, nMsgMaxLen);
        msg.PrepareSendBuffer();
        msg.AddFirstDataItem(SEMI_L, NULL, 2);
        msg.AddNextDataItem(SEMI_A, m_sRCMD.c_str(), m_sRCMD.size());
        msg.AddDataItem(&m_diCmdParamsIn);

        nMsgLen = msg.GetLength();
        ret = MSST_OK;
    }
    catch(SECSError::SECS_error)
    {
    }

    return ret;
}

eMsgStatus HostSendS2F41::processReply(const char* pMsgBuf, size_t nBufLen)
{
    eMsgStatus ret = MSST_FAIL_WRONG_CONTENT;
    try
    {
        CSECSMsg msg((SECS_BYTE*)pMsgBuf, nBufLen);
        if(msg.GetStream() == 2 && 
            msg.GetFunction() == 42)
        {
            SECS_COUNT nCount = msg.GetDataItemFirstValue(SEMI_L, NULL);
            if(nCount == 2)
            {
                msg.GetDataItemNextValue(SEMI_B, &m_HCACK);

                msg.FillDataItem(&m_diCmdParamsOut);
                ret = MSST_OK;
            }
        }
    }
    catch(SECSError::SECS_error)
    {
    }

    return ret;
}

eMsgStatus HostSendS2F49::compose(char* pMsgBuf, size_t nMsgMaxLen, 
                                  uint16_t deviceID, ticket tk, 
                                  size_t& nMsgLen) const
{
    eMsgStatus ret = MSST_FAIL_WRONG_CONTENT;
    try
    {
        HSMSMsgHelper::composeDataMsgReq(deviceID, 2, 49, true, 
            pMsgBuf, MSG_HSIZE, tk);

        CSECSMsg msg((SECS_BYTE*)pMsgBuf, nMsgMaxLen);
        msg.PrepareSendBuffer();
        msg.AddFirstDataItem(SEMI_L, NULL, 4);
        msg.AddNextDataItem(SEMI_U4, &m_DATAID, 1);
        msg.AddNextDataItem(SEMI_A, m_sObjSpec.c_str(), m_sObjSpec.size());
        msg.AddNextDataItem(SEMI_A, m_sRCMD.c_str(), m_sRCMD.size());
        msg.AddDataItem(&m_diCmdParamsIn);

        nMsgLen = msg.GetLength();
        ret = MSST_OK;
    }
    catch(SECSError::SECS_error)
    {
    }

    return ret;
}

eMsgStatus HostSendS2F49::processReply(const char* pMsgBuf, size_t nBufLen)
{
    eMsgStatus ret = MSST_FAIL_WRONG_CONTENT;
    try
    {
        CSECSMsg msg((SECS_BYTE*)pMsgBuf, nBufLen);
        if(msg.GetStream() == 2 && 
            msg.GetFunction() == 50)
        {
            SECS_COUNT nCount = msg.GetDataItemFirstValue(SEMI_L, NULL);
            if(nCount == 2)
            {
                msg.GetDataItemNextValue(SEMI_B, &m_HCACK);

                msg.FillDataItem(&m_diCmdParamsOut);
                ret = MSST_OK;
            }
        }
    }
    catch(SECSError::SECS_error)
    {
    }

    return ret;
}

eMsgStatus HostSendS6F23::compose(char* pMsgBuf, size_t nMsgMaxLen, 
                                  uint16_t deviceID, ticket tk, 
                                  size_t& nMsgLen) const
{
    eMsgStatus ret = MSST_FAIL_WRONG_CONTENT;
    try
    {
        HSMSMsgHelper::composeDataMsgReq(deviceID, 6, 23, true, 
            pMsgBuf, MSG_HSIZE, tk);

        CSECSMsg msg((SECS_BYTE*)pMsgBuf, nMsgMaxLen);
        msg.PrepareSendBuffer();
        msg.AddFirstDataItem(SEMI_U1, &m_RSDC, 1);

        nMsgLen = msg.GetLength();
        ret = MSST_OK;
    }
    catch(SECSError::SECS_error)
    {
    }

    return ret;
}

eMsgStatus HostSendS6F23::processReply(const char* pMsgBuf, size_t nBufLen)
{
    eMsgStatus ret = MSST_FAIL_WRONG_CONTENT;
    try
    {
        CSECSMsg msg((SECS_BYTE*)pMsgBuf, nBufLen);
        if(msg.GetStream() == 6 && 
            msg.GetFunction() == 24)
        {
            msg.GetDataItemFirstValue(SEMI_B, &m_RSDA);
            ret = MSST_OK;
        }
    }
    catch(SECSError::SECS_error)
    {
    }

    return ret;
}

eMsgStatus HostSendS7F3::compose(char* pMsgBuf, size_t nMsgMaxLen, 
                                 uint16_t deviceID, ticket tk, 
                                 size_t& nMsgLen) const
{
    eMsgStatus ret = MSST_FAIL_WRONG_CONTENT;
    try
    {
        HSMSMsgHelper::composeDataMsgReq(deviceID, 7, 3, true, 
            pMsgBuf, MSG_HSIZE, tk);

        CSECSMsg msg((SECS_BYTE*)pMsgBuf, nMsgMaxLen);
        msg.PrepareSendBuffer();
        msg.AddFirstDataItem(SEMI_L, NULL, 2);
        msg.AddNextDataItem(SEMI_A, m_PPID.c_str(), m_PPID.size());
        msg.AddNextDataItem(SEMI_B, m_PPBODY.c_str(), m_PPBODY.size());

        nMsgLen = msg.GetLength();
        ret = MSST_OK;
    }
    catch(SECSError::SECS_error)
    {
    }

    return ret;
}

eMsgStatus HostSendS7F3::processReply(const char* pMsgBuf, size_t nBufLen)
{
    eMsgStatus ret = MSST_FAIL_WRONG_CONTENT;
    try
    {
        CSECSMsg msg((SECS_BYTE*)pMsgBuf, nBufLen);
        if(msg.GetStream() == 7 && 
            msg.GetFunction() == 4)
        {
            msg.GetDataItemFirstValue(SEMI_B, &m_ACKC7);
            ret = MSST_OK;
        }
    }
    catch(SECSError::SECS_error)
    {
    }

    return ret;
}

eMsgStatus HostSendS7F5::compose(char* pMsgBuf, size_t nMsgMaxLen, 
                                 uint16_t deviceID, ticket tk, 
                                 size_t& nMsgLen) const
{
    eMsgStatus ret = MSST_FAIL_WRONG_CONTENT;
    try
    {
        HSMSMsgHelper::composeDataMsgReq(deviceID, 7, 5, true, 
            pMsgBuf, MSG_HSIZE, tk);

        CSECSMsg msg((SECS_BYTE*)pMsgBuf, nMsgMaxLen);
        msg.PrepareSendBuffer();
        msg.AddFirstDataItem(SEMI_A, m_PPID.c_str(), m_PPID.size());

        nMsgLen = msg.GetLength();
        ret = MSST_OK;
    }
    catch(SECSError::SECS_error)
    {
    }

    return ret;
}

eMsgStatus HostSendS7F5::processReply(const char* pMsgBuf, size_t nBufLen)
{
    eMsgStatus ret = MSST_FAIL_WRONG_CONTENT;
    try
    {
        CSECSMsg msg((SECS_BYTE*)pMsgBuf, nBufLen);
        if(msg.GetStream() == 7 && 
            msg.GetFunction() == 6)
        {
            SECS_COUNT nCount = msg.GetDataItemFirstValue(SEMI_L, NULL);
            if(nCount == 2)
            {
                readNextSEMI_A(msg, m_PPID);
                readNextSEMI_A(msg, m_PPBODY);
                m_bStat = true;

                ret = MSST_OK;
            }
            else
            {
                m_bStat = false;
            }
        }
    }
    catch(SECSError::SECS_error)
    {
    }

    return ret;
}

eMsgStatus HostSendSxFy::compose(char* pMsgBuf, size_t nMsgMaxLen, 
                                 uint16_t deviceID, ticket tk, 
                                 size_t& nMsgLen) const
{
    eMsgStatus ret = MSST_FAIL_WRONG_CONTENT;
    try
    {
        HSMSMsgHelper::composeDataMsgReq(deviceID, m_S, m_F, m_W, 
            pMsgBuf, MSG_HSIZE, tk);

        CSECSMsg msg((SECS_BYTE*)pMsgBuf, nMsgMaxLen);
        msg.PrepareSendBuffer();
        if(m_pdiDataIn)
        {
            msg.AddDataItem(m_pdiDataIn);
        }
        nMsgLen = msg.GetLength();
        ret = MSST_OK;
    }
    catch(SECSError::SECS_error)
    {
    }

    return ret;
}

eMsgStatus HostSendSxFy::processReply(const char* pMsgBuf, size_t nBufLen)
{
    eMsgStatus ret = MSST_FAIL_WRONG_CONTENT;
    try
    {
        CSECSMsg msg((SECS_BYTE*)pMsgBuf, nBufLen);
        if(msg.GetStream() == m_S && 
            msg.GetFunction() == m_F + 1)
        {
            if(msg.GetTextLength())
            {
                msg.FillDataItem(&m_diDataOut);
                m_diDataOut.SetBeginforGetValue();
            }
            else
            {
                CDataItem tmp;
                m_diDataOut = tmp;
            }
            
            ret = MSST_OK;
        }
    }
    catch(SECSError::SECS_error)
    {
    }

    return ret;
}
