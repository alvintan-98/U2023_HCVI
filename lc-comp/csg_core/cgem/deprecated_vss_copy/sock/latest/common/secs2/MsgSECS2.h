#ifndef MsgSECS2_h_included
#define MsgSECS2_h_included

//-----------------------------------------------------------------------------
//
//  Workfile:       MsgSECS2.h
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        17/2/2007 (dd/mm/yyyy)
//
//  Author:         Armen Margaryan
//
//  Description:    Base class for building and validating SECS2 messages.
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

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "amcl_sock.h"
#include "HSMSMsgHelper.h"

namespace amcl
{
namespace sock
{
namespace hsms
{

enum eMsgStatus
{
    MSST_OK,
    MSST_FAIL_WRONG_STREAM,
    MSST_FAIL_WRONG_FUNCT,
    MSST_FAIL_WRONG_CONTENT,
    MSST_FAIL_PRIMARY_SEND,
    MSST_FAIL_REPLY_SEND,
    MSST_FAIL_REPLY_POLL,
    MSST_ERR
};

class MsgSECS2Send
{
public:
    virtual ~MsgSECS2Send()
    {
    };
    
    virtual eMsgStatus compose(char* pMsgBuf, size_t nMsgMaxLen, 
        uint16_t deviceID, ticket tk, size_t& nMsgLen) const = 0;

    virtual eMsgStatus processReply(const char* pMsgBuf, size_t nBufLen) = 0;
};

class MsgSECS2Recv
{
public:
    virtual ~MsgSECS2Recv()
    {
    };

    virtual eMsgStatus process(const char* pMsgBuf, size_t nBufLen)
    {
        memcpy(m_hdr, pMsgBuf, MSG_HSIZE);
        return MSST_OK;
    }

    virtual eMsgStatus composeReply(char* pMsgBuf, size_t nMsgMaxLen,
        size_t& nMsgLen) const
    {
        memcpy(pMsgBuf, m_hdr, MSG_HSIZE);
        return MSST_OK;
    }

protected:
    char m_hdr[MSG_HSIZE];

};

}; //namespace hsms
}; //namespace sock
}; //namespace amcl

#endif // #ifndef MsgSECS2_h_included
