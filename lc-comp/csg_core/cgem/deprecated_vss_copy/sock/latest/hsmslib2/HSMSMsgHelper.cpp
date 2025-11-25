//-----------------------------------------------------------------------------
//
//  Workfile:       HSMSMsgHelper.cpp
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        9/12/2006 (dd/mm/yyyy)
//
//  Author:         Armen Margaryan
//
//  Description:    HSMS message helper functions.
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           9/12/2006
//  Author:         Armen Margaryan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------
#include "HSMSMsgHelper.h"

using namespace amcl::sock::hsms;

uint32_t HSMSMsgHelper::getMsgLength(const char* pBuf)
{
    uint32_t nMsgLen = *(const uint32_t*)&pBuf[MSG_HOFF_LENGTH_B];
    return ntohl(nMsgLen);
}

uint16_t HSMSMsgHelper::getMsgSessionID(const char* pBuf)
{
    uint16_t nMsgID = *(const uint16_t*)&pBuf[MSG_HOFF_SESSION_ID];
    return ntohs(nMsgID);
}

u_char HSMSMsgHelper::getMsgByte2(const char* pBuf)
{
    return *(const u_char*)&pBuf[MSG_HOFF_BYTE_2];
}

u_char HSMSMsgHelper::getMsgByte3(const char* pBuf)
{
    return *(const u_char*)&pBuf[MSG_HOFF_BYTE_3];
}

bool HSMSMsgHelper::getMsgWBit(const char* pBuf)
{
    return (pBuf[MSG_HOFF_BYTE_2] & HSMS_WBIT_MASK) > 0;
}

u_char HSMSMsgHelper::getMsgStream(const char* pBuf)
{
    u_char S = pBuf[MSG_HOFF_BYTE_2] & HSMS_STREAM_MASK;
    return S;
}

u_char HSMSMsgHelper::getMsgFunction(const char* pBuf)
{
    return *(const u_char*)&pBuf[MSG_HOFF_BYTE_3];
}

u_char HSMSMsgHelper::getMsgPType(const char* pBuf)
{
    return *(const u_char*)&pBuf[MSG_HOFF_P_TYPE];;
}

u_char HSMSMsgHelper::getMsgSType(const char* pBuf)
{
    return *(const u_char*)&pBuf[MSG_HOFF_S_TYPE];;
}

ticket HSMSMsgHelper::getMsgSystemBytes(const char* pBuf)
{
    ticket nMsgTicket = *(const ticket*)&pBuf[MSG_HOFF_SYSTEM_B];
    return ntohl(nMsgTicket);
}

void HSMSMsgHelper::composeSelectReq(char* pBuf, ticket tk)
{
    composeCtrlMsgReq(pBuf, tk);
    setMsgSType(pBuf, HSMS_GS_SELECT_REQ);
}

bool HSMSMsgHelper::isValidSelectReq(const char* pBuf)
{
    if(getMsgLength(pBuf) == HSMS_CTRL_MSG_LEN &&
        getMsgSessionID(pBuf) == HSMS_ANY_SESSION_ID &&
        getMsgByte2(pBuf) == 0 &&
        getMsgByte3(pBuf) == 0 &&
        getMsgPType(pBuf) == 0 &&
        getMsgSType(pBuf) == HSMS_GS_SELECT_REQ)
    {
        return true;
    }

    return false;
}

void HSMSMsgHelper::composeSelectRsp(const char* pBufRecv, char* pBuf,
                                     char chStatus)
{
    composeCtrlMsgRsp(pBufRecv, pBuf);
    setMsgSType(pBuf, HSMS_GS_SELECT_RSP);

    setMsgByte3(pBuf, chStatus);
}

bool HSMSMsgHelper::isValidSelectRsp(const char* pBuf)
{
    if(getMsgLength(pBuf) == HSMS_CTRL_MSG_LEN &&
        getMsgByte2(pBuf) == 0 &&
        getMsgPType(pBuf) == 0 &&
        getMsgSType(pBuf) == HSMS_GS_SELECT_RSP)
    {
        return true;
    }

    return false;
}

void HSMSMsgHelper::composeDeselectReq(char* pBuf, ticket tk)
{
    composeCtrlMsgReq(pBuf, tk);
    setMsgSType(pBuf, HSMS_GS_DESELECT_REQ);
}

bool HSMSMsgHelper::isValidDeselectReq(const char* pBuf)
{
    if(getMsgLength(pBuf) == HSMS_CTRL_MSG_LEN &&
        getMsgSessionID(pBuf) == HSMS_ANY_SESSION_ID &&
        getMsgByte2(pBuf) == 0 &&
        getMsgByte3(pBuf) == 0 &&
        getMsgPType(pBuf) == 0 &&
        getMsgSType(pBuf) == HSMS_GS_DESELECT_REQ)
    {
        return true;
    }

    return false;
}

void HSMSMsgHelper::composeDeselectRsp(const char* pBufRecv, char* pBuf,
                                       char chStatus)
{
    composeCtrlMsgRsp(pBufRecv, pBuf);
    setMsgSType(pBuf, HSMS_GS_DESELECT_RSP);

    setMsgByte3(pBuf, chStatus);
}

bool HSMSMsgHelper::isValidDeselectRsp(const char* pBuf)
{
    if(getMsgLength(pBuf) == HSMS_CTRL_MSG_LEN &&
        getMsgByte2(pBuf) == 0 &&
        getMsgPType(pBuf) == 0 &&
        getMsgSType(pBuf) == HSMS_GS_DESELECT_RSP)
    {
        return true;
    }

    return false;
}

void HSMSMsgHelper::composeLinktestReq(char* pBuf, ticket tk)
{
    composeCtrlMsgReq(pBuf, tk);
    setMsgSType(pBuf, HSMS_GS_LINKTEST_REQ);
}

bool HSMSMsgHelper::isValidLinktestReq(const char* pBuf)
{
    if(getMsgLength(pBuf) == HSMS_CTRL_MSG_LEN &&
        getMsgSessionID(pBuf) == HSMS_ANY_SESSION_ID &&
        getMsgByte2(pBuf) == 0 &&
        getMsgByte3(pBuf) == 0 &&
        getMsgPType(pBuf) == 0 &&
        getMsgSType(pBuf) == HSMS_GS_LINKTEST_REQ)
    {
        return true;
    }

    return false;
}

void HSMSMsgHelper::composeLinktestRsp(const char* pBufRecv, char* pBuf)
{
    composeCtrlMsgRsp(pBufRecv, pBuf);
    setMsgSType(pBuf, HSMS_GS_LINKTEST_RSP);
}

bool HSMSMsgHelper::isValidLinktestRsp(const char* pBuf)
{
    if(getMsgLength(pBuf) == HSMS_CTRL_MSG_LEN &&
        getMsgSessionID(pBuf) == HSMS_ANY_SESSION_ID &&
        getMsgByte2(pBuf) == 0 &&
        getMsgByte3(pBuf) == 0 &&
        getMsgPType(pBuf) == 0 &&
        getMsgSType(pBuf) == HSMS_GS_LINKTEST_RSP)
    {
        return true;
    }

    return false;
}

void HSMSMsgHelper::composeRejectReq(const char* pBufRecv, char* pBuf,
                                     char chStatus)
{
    composeCtrlMsgRsp(pBufRecv, pBuf);

    uint16_t nID = getMsgSessionID(pBufRecv);
    setMsgSessionID(pBuf, nID);

    u_char chSType = getMsgSType(pBufRecv);
    setMsgByte2(pBuf, chSType);

    setMsgByte3(pBuf, chStatus);

    setMsgSType(pBuf, HSMS_GS_REJECT_REQ);
}

bool HSMSMsgHelper::isValidRejectReq(const char* pBuf)
{
    if(getMsgLength(pBuf) == HSMS_CTRL_MSG_LEN &&
        getMsgPType(pBuf) == 0 &&
        getMsgSType(pBuf) == HSMS_GS_REJECT_REQ)
    {
        return true;
    }

    return false;
}

void HSMSMsgHelper::composeSeparateReq(char* pBuf, ticket tk)
{
    composeCtrlMsgReq(pBuf, tk);
    setMsgSType(pBuf, HSMS_GS_SEPARATE_REQ);
}

bool HSMSMsgHelper::isValidSeparateReq(const char* pBuf)
{
    if(getMsgLength(pBuf) == HSMS_CTRL_MSG_LEN &&
        getMsgSessionID(pBuf) == HSMS_ANY_SESSION_ID &&
        getMsgByte2(pBuf) == 0 &&
        getMsgByte3(pBuf) == 0 &&
        getMsgPType(pBuf) == 0 &&
        getMsgSType(pBuf) == HSMS_GS_SEPARATE_REQ)
    {
        return true;
    }

    return false;
}

void HSMSMsgHelper::composeDataMsgReq(uint16_t nDeviceID, 
                                      u_char S, u_char F, bool W, 
                                      char* pBuf, uint32_t nLen, ticket tk)
{
    clearMsgHdr(pBuf);

    setMsgLength(pBuf, nLen - MSG_HSIZE_LENGTH_B);
    setMsgSessionID(pBuf, nDeviceID);

    //W bit is the 8-th bit of stream byte S, 
    //0x80 hex = 1000 0000 bin
    setMsgByte2(pBuf, W ? S | HSMS_WBIT_MASK : S);
    setMsgByte3(pBuf, F);

    setMsgSystemBytes(pBuf, tk);
}

void HSMSMsgHelper::composeDataMsgRsp(const char* pBufRecv, char* pBufSend,
                                      uint32_t nLen, bool bAbort)
{
    clearMsgHdr(pBufSend);
    memcpy(&pBufSend[MSG_HOFF], &pBufRecv[MSG_HOFF], MSG_HSIZE);
    
    //clear W bit, which is the the 8-th bit of stream byte S
    //0x7f hex = 0111 1111 bin
    u_char chByte2 =  getMsgByte2(pBufSend);
    setMsgByte2(pBufSend, chByte2 & HSMS_STREAM_MASK);

    setMsgLength(pBufSend, nLen - MSG_HSIZE_LENGTH_B);

    if(bAbort)
    {
        //F = 0 for aborted messages
        setMsgFunction(pBufSend, 0);
    }
    else
    {
        //increase the function number for reply messages
        setMsgByte3(pBufSend, getMsgFunction(pBufSend) + 1);
    }
}

bool HSMSMsgHelper::isValidDataMsgHdr(const char* pBuf,
                                      uint32_t nMaxSupportedSize)
{
    //check if message length is valid
    if(HSMSMsgHelper::getMsgLength(pBuf) >= 10 &&
       HSMSMsgHelper::getMsgLength(pBuf) <= nMaxSupportedSize &&
       HSMSMsgHelper::getMsgPType(pBuf)  == 0 &&
       HSMSMsgHelper::getMsgSType(pBuf)  == 0)
    {
        return true;
    }
    
    return false;
}

void HSMSMsgHelper::composeS9(uint16_t nDeviceID, eHSMSMsgS9Type type, 
                              const char* pBufOld, ticket tk, char* pBufNew)
{
    composeDataMsgReq(nDeviceID, 9, (u_char)type, 0, pBufNew, 
        MSG_HSIZE + 12, tk);
    
    // SEMI_B format with one byte length 0010 0001 bin = 33 dec
    // and 10 bytes length
    char arrB10[2] = {33, 10}; 
    
    //append the formatting 2 bytes
    memcpy(&pBufNew[MSG_HSIZE], &arrB10, sizeof(arrB10));

    //append the old message header's 10 bytes
    memcpy(&pBufNew[MSG_HSIZE + sizeof(arrB10)], 
        &pBufOld[MSG_HSIZE_LENGTH_B], MSG_HSIZE - MSG_HSIZE_LENGTH_B);
}

void HSMSMsgHelper::clearMsgHdr(char* pBuf)
{
    memset(&pBuf[MSG_HOFF], 0, MSG_HSIZE);
}

void HSMSMsgHelper::setMsgLength(char* pBuf, uint32_t nLen)
{
    *(uint32_t*)&pBuf[MSG_HOFF_LENGTH_B] = htonl(nLen);
}

void HSMSMsgHelper::setMsgSessionID(char* pBuf, uint16_t nID)
{
    *(uint16_t*)&pBuf[MSG_HOFF_SESSION_ID] = htons(nID);
}

void HSMSMsgHelper::setMsgByte2(char* pBuf, u_char chByte2)
{
    *(u_char*)&pBuf[MSG_HOFF_BYTE_2] = chByte2;
}

void HSMSMsgHelper::setMsgByte3(char* pBuf, u_char chByte3)
{
    *(u_char*)&pBuf[MSG_HOFF_BYTE_3] = chByte3;
}

void HSMSMsgHelper::setMsgFunction(char* pBuf, u_char chF)
{
    *(u_char*)&pBuf[MSG_HOFF_BYTE_3] = chF;
}

void HSMSMsgHelper::setMsgPType(char* pBuf, u_char chPType)
{
    *(u_char*)&pBuf[MSG_HOFF_P_TYPE] = chPType;
}

void HSMSMsgHelper::setMsgSType(char* pBuf, u_char chSType)
{
    *(u_char*)&pBuf[MSG_HOFF_S_TYPE] = chSType;
}

void HSMSMsgHelper::setMsgSystemBytes(char* pBuf, ticket tk)
{
    *(ticket*)&pBuf[MSG_HOFF_SYSTEM_B] = htonl(tk);
}

void HSMSMsgHelper::composeCtrlMsgReq(char* pBuf, ticket tk)
{
    clearMsgHdr(pBuf);

    setMsgLength(pBuf, HSMS_CTRL_MSG_LEN);
    setMsgSessionID(pBuf, HSMS_ANY_SESSION_ID);
    setMsgSystemBytes(pBuf, tk);
}

void HSMSMsgHelper::composeCtrlMsgRsp(const char* pBufRecv, char* pBuf)
{
    clearMsgHdr(pBuf);
    memcpy(&pBuf[MSG_HOFF], &pBufRecv[MSG_HOFF], MSG_HSIZE);

    setMsgLength(pBuf, HSMS_CTRL_MSG_LEN);
    setMsgSessionID(pBuf, HSMS_ANY_SESSION_ID);
}
