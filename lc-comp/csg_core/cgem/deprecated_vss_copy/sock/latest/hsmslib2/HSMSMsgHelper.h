#ifndef HSMSMsgHelper_h_included
#define HSMSMsgHelper_h_included

//-----------------------------------------------------------------------------
//
//  Workfile:       HSMSMsgHelper.h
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

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "hsmslib2.h"
#include "amcl_sock.h"

namespace amcl
{
namespace sock
{
namespace hsms
{

#define HSMS_CTRL_MSG_LEN       10
#define HSMS_ANY_SESSION_ID     0xFFFF
#define HSMS_WBIT_MASK          0x80
#define HSMS_STREAM_MASK        0x7F

enum eHSMSMsgType
{
    HSMS_GS_DATA_MSG            = 0,
    HSMS_GS_SELECT_REQ          = 1,
    HSMS_GS_SELECT_RSP          = 2,
    HSMS_GS_DESELECT_REQ        = 3,
    HSMS_GS_DESELECT_RSP        = 4,
    HSMS_GS_LINKTEST_REQ        = 5,
    HSMS_GS_LINKTEST_RSP        = 6,
    HSMS_GS_REJECT_REQ          = 7,
    HSMS_GS_SEPARATE_REQ        = 9
};

enum eHSMSMsgHdrOffset
{
    MSG_HOFF                    = 0,
    MSG_HOFF_LENGTH_B           = 0,
    MSG_HOFF_SESSION_ID         = 4,
    MSG_HOFF_BYTE_2             = 6,
    MSG_HOFF_WBIT               = 6,
    MSG_HOFF_STREAM             = 6,
    MSG_HOFF_BYTE_3             = 7,
    MSG_HOFF_FUNCTION           = 7,
    MSG_HOFF_P_TYPE             = 8,
    MSG_HOFF_S_TYPE             = 9,
    MSG_HOFF_SYSTEM_B           = 10
};

enum eHSMSMsgHdrLen
{
    MSG_HSIZE                   = 14,
    MSG_HSIZE_LENGTH_B          = 4,
    MSG_HSIZE_SESSION_ID        = 2,
    MSG_HSIZE_BYTE_2            = 1,
    MSG_HSIZE_WBIT              = 1,
    MSG_HSIZE_STREAM            = 1,
    MSG_HSIZE_BYTE_3            = 1,
    MSG_HSIZE_FUNCTION          = 1,
    MSG_HSIZE_P_TYPE            = 1,
    MSG_HSIZE_S_TYPE            = 1,
    MSG_HSIZE_SYSTEM_B          = 4
};

enum eHSMSMsgS9Type
{
    S9_UNRECOGNIZED_DEVICE_ID   = 1,
    S9_UNRECOGNIZED_STREAM      = 3,
    S9_UNRECOGNIZED_FUNCTION    = 5,
    S9_ILLEGAL_DATA             = 7,
    S9_TRANS_TIMER_TIMEOUT      = 9,
    S9_DATA_TOO_LONG            = 11,
    S9_CONVERSATION_TIMEOUT     = 13
};

class HSMSLIB2_API HSMSMsgHelper 
{
public:
    static void clearMsgHdr(char* pBuf);

    static uint32_t getMsgLength(const char* pBuf);
    static uint16_t getMsgSessionID(const char* pBuf);
    static u_char  getMsgByte2(const char* pBuf);
    static u_char  getMsgByte3(const char* pBuf);
    static bool    getMsgWBit(const char* pBuf);
    static u_char  getMsgStream(const char* pBuf);
    static u_char  getMsgFunction(const char* pBuf);
    static u_char  getMsgPType(const char* pBuf);
    static u_char  getMsgSType(const char* pBuf);
    static ticket  getMsgSystemBytes(const char* pBuf);

    static void setMsgLength(char* pBuf, uint32_t nLen);
    static void setMsgSessionID(char* pBuf, uint16_t nID);
    static void setMsgByte2(char* pBuf, u_char chByte2);
    static void setMsgByte3(char* pBuf, u_char chByte3);
    static void setMsgFunction(char* pBuf, u_char chF);
    static void setMsgPType(char* pBuf, u_char chPType);
    static void setMsgSType(char* pBuf, u_char chSType);
    static void setMsgSystemBytes(char* pBuf, ticket tk);

    static void composeSelectReq(char* pBuf, ticket tk);
    static bool isValidSelectReq(const char* pBuf);

    static void composeSelectRsp(const char* pBufRecv, char* pBuf, 
        char chStatus);
    static bool isValidSelectRsp(const char* pBuf);

    static void composeDeselectReq(char* pBuf, ticket tk);
    static bool isValidDeselectReq(const char* pBuf);

    static void composeDeselectRsp(const char* pBufRecv, char* pBuf, 
        char chStatus);
    static bool isValidDeselectRsp(const char* pBuf);

    static void composeLinktestReq(char* pBuf, ticket tk);
    static bool isValidLinktestReq(const char* pBuf);

    static void composeLinktestRsp(const char* pBufRecv, char* pBuf);
    static bool isValidLinktestRsp(const char* pBuf);

    static void composeRejectReq(const char* pBufRecv, char* pBuf, 
        char chStatus);
    static bool isValidRejectReq(const char* pBuf);

    static void composeSeparateReq(char* pBuf, ticket tk);
    static bool isValidSeparateReq(const char* pBuf);

    static void composeDataMsgReq(uint16_t nDeviceID, u_char S, u_char F, 
        bool W, char* pBuf, uint32_t nLen, ticket tk);

    static void composeDataMsgRsp(const char* pBufRecv, char* pBufSend, 
        uint32_t nLen, bool bAbort = false);

    static bool isValidDataMsgHdr(const char* pBuf, 
        uint32_t nMaxSupportedSize);

    static void composeS9(uint16_t nDeviceID, eHSMSMsgS9Type type, 
        const char* pBufOld, ticket tk, char* pBufNew);

    static void composeCtrlMsgReq(char* pBuf, ticket tk);
    static void composeCtrlMsgRsp(const char* pBufRecv, char* pBuf);
};

}; //namespace hsms
}; //namespace sock
}; //namespace amcl

#endif // #ifndef HSMSMsgHelper_h_included
