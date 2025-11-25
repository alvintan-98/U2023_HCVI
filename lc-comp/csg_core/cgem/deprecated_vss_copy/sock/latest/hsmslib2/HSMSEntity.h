#ifndef HSMSEntity_h_included
#define HSMSEntity_h_included

//-----------------------------------------------------------------------------
//
//  Workfile:       HSMSEntity.h
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        5/9/2006 (dd/mm/yyyy)
//
//  Author:         Armen Margaryan
//
//  Description:    Base class for HSMS equipment and host.
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           6/4/2007
//  Author:         Armen Margaryan
//  Comment:        freeBufRecv(), freeBufSend(), removeTimer() 
//                  now return bool.
//
//  Date:           5/9/2006
//  Author:         Armen Margaryan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "hsmslib2.h"

#include "amcl_sock.h"
#include "amcl_threads.h"
#include "HSMSMsgPool.h"
#include "HSMSMsgHelper.h"
#include "MsgSECS2.h"


//#define HSMS_DIAG
//#define HSMS_DIAG_POOL
//#define HSMS_DIAG_MSG
//#define HSMS_PROTO

#if defined(HSMS_DIAG)
#define DBG_HSMS_DIAG(code_fragment){code_fragment}
#else
#define DBG_HSMS_DIAG(code_fragment)
#endif

#if defined(HSMS_DIAG_POOL)
#define DBG_HSMS_DIAG_POOL(code_fragment){code_fragment}
#else
#define DBG_HSMS_DIAG_POOL(code_fragment)
#endif

#if defined(HSMS_DIAG_MSG)
#define DBG_HSMS_DIAG_MSG(code_fragment){code_fragment}
#else
#define DBG_HSMS_DIAG_MSG(code_fragment)
#endif

#if defined(HSMS_PROTO)
#define DBG_HSMS_PROTO(code_fragment){code_fragment}
#else
#define DBG_HSMS_PROTO(code_fragment)
#endif

#define MAX_BYTES_PER_STRING 16

namespace amcl
{
namespace sock
{
namespace hsms
{

enum eHSMSState
{
    HSMS_NOT_CONNECTED, 
    HSMS_NOT_SELECTED, 
    HSMS_SELECTED,
    HSMS_UNKNOWN
};

enum eSendStatus
{
    SEND_OK,
    SEND_FAIL_STATE,
    SEND_FAIL_TCP,
    SEND_ERR
};

enum ePollStatus
{
    POLL_OK,
    POLL_TERM,
    POLL_ABORT_S9,
    POLL_TIMEOUT,
    POLL_ERR
};

enum eWaitStatus
{
    WAIT_OK,
    WAIT_ERR
};

enum eInitStatus
{
    INIT_OK,
    INIT_FAIL_AI,
    INIT_FAIL_HSMS_PRM,
    INIT_ERR
};

struct HSMSLIB2_API HSMSEntityPrm
{
    char     m_szEquipInetAddr[256];
    uint16_t m_nPortID;
    uint16_t m_nDeviceID;
    uint16_t m_nT3;
    uint16_t m_nT5;
    uint16_t m_nT6;
    uint16_t m_nT7;
    uint16_t m_nT8;
    uint16_t m_nCA;
    size_t   m_nMaxMsgSize;
    size_t   m_nMaxMsgCount;
};

HSMSLIB2_API const char* getHSMSStateDesc(eHSMSState state);
HSMSLIB2_API const char* getSendStatus(eSendStatus status);
HSMSLIB2_API const char* getPollStatus(ePollStatus status);
HSMSLIB2_API const char* getWaitStatus(eWaitStatus status);

class HSMSLIB2_API HSMSEntity
{
public:

    HSMSEntity();
    virtual ~HSMSEntity();

    virtual eInitStatus init(const HSMSEntityPrm& prm);
    virtual void done();

    eMsgStatus  sendPrimaryMsg(MsgSECS2Send& msg);
    eMsgStatus  sendReplyMsg(const MsgSECS2Recv& msg);
    eSendStatus sendAbortMsg(const char* pBuf);
    eSendStatus sendErrorMsg(eHSMSMsgS9Type type, const char* pOldMsgHdr);

    eHSMSState getHSMSState();

    inline uint16_t getDeviceID()
    {
        return m_prm.m_nDeviceID;
    }

protected:

    virtual void onHSMSInfo(const char* pszText) = 0;
    virtual void onHSMSErrr(const char* pszText) = 0;
    virtual void onHSMSState(eHSMSState hsmsState) = 0;

    virtual bool onSelectReq(char* pBuf, int iBufLen) = 0;
    virtual bool onSelectRsp(char* pBuf, int iBufLen) = 0;
    virtual bool onDeselectReq(char* pBuf, int iBufLen) = 0;
    virtual bool onDeselectRsp(char* pBuf, int iBufLen) = 0;
    
    virtual bool onRejectReq(char* pBuf, int iBufLen);
    virtual bool onSeparateReq(char* pBuf, int iBufLen);

    virtual void onPrimaryMsg() = 0;
    
    virtual eSendStatus onS9Error(eHSMSMsgS9Type type, 
        const char* pOldMsgHdr, ticket tk)
    {
        return SEND_OK;
    };
   
    void reset();

    inline bool isInitialized()
    {
        return m_bInit;
    }

    inline bool isTerminated()
    {
        return m_bDone;
    }

    void addTimer(ticket tk, FnTimeout pfnTimeout, void* pArg, int msec);
    bool removeTimer(ticket tk);

    void signalDone();
    bool waitForExit(unsigned int uiTimeout);
   
    bool onMessage(char* pBuf, ticket bufID, int iBufLen);
    bool onDataMsg(char* pBuf, ticket bufID, int iBufLen);

    bool onLinktestReq(char* pBuf, int iBufLen);
    bool onLinktestRsp(char* pBuf, int iBufLen);

    eSendStatus sendCtrlMsg(const char* pBuf, eHSMSMsgType type);
    eSendStatus sendSeparateReq();
    eSendStatus sendSelectReq();
    eSendStatus sendSelectRsp(char* pBuf, int iBufLen, char szStatus);
    eSendStatus sendLinktestReq();
    eSendStatus sendLinktestRsp(char* pBuf, int iBufLen, char szStatus);

    static bool onTimeout_DataReq(ticket tk, void* pvParam);
    static bool onTimeout_SelectReq(ticket tk, void* pvParam);
    static bool onTimeout_LinktestReq(ticket tk, void* pvParam);

    bool setHSMSState(eHSMSState newState);

    void printSendPoolDiag();
    void printRecvPoolDiag();
    void printTimersDiag();

    void dropBufSend(ticket tk);
    void releaseReplyMsg();

    char* allocBufRecv(size_t nBufLen, ticket& tk);
    void  dropBufRecv(ticket tk);
    char* getBufRecv(ticket tk);

    bool isHSMSPrmValid(const HSMSEntityPrm& prm);
    
    char* allocBufSend(size_t nBufLen, ticket& tk);
    bool  freeBufSend(ticket tk);
    
    eSendStatus sendDataMsg(const char* pBuf, int iBufLen);

    ePollStatus pollReplyMsg(ticket tk, const char*& pRecvBuf, int& iBufLen);

    ticket waitDataMsg(const char*& pBuf, int& iBufLen);
    bool  freeBufRecv(ticket tk);
    
    static void* processMsg(void* pvParam);

    amcl::mt::Event m_evtDone;
    amcl::mt::Mutex m_mutDone;

    amcl::mt::Mutex m_mutSend;
    amcl::mt::Mutex m_mutState;

    bool m_bInit;
    bool m_bDone;

    eHSMSState m_curState;

    amcl::mt::Event  m_evtReplyRecv;
    amcl::mt::Mutex  m_mutReplyRecv;

    amcl::mt::Event  m_evtReplyProc;
    amcl::mt::Mutex  m_mutReplyProc;

    amcl::mt::Event  m_evtPrimaryRecv;
    amcl::mt::Mutex  m_mutPrimaryRecv;
    
    ticket m_nReplyTicket;

    bool m_bReplyRecv;
    bool m_bTransTerm;
    bool m_bReplyTimeout;
    bool m_bReplyProc;
    bool m_bResetReplyRecv;
    bool m_bResetPrimaryRecv;
    
    char* m_pRecvBuf;
    int m_iRecvBufLen;

    char* m_pSendBuf;
    
    HSMSMsgPool* m_pMsgSendPool;
    amcl::mt::Mutex m_mutSendPool;

    HSMSMsgPool* m_pMsgRecvPool;
    amcl::mt::Mutex m_mutRecvPool;

    NetTimerPool* m_pNetTimerPool;
    amcl::mt::Mutex m_mutTimerPool;

    HSMSEntityPrm m_prm;
    SOCKET m_iSock;

    std::list<ticket> m_lstPrimaryRecv;

    amcl::mt::Thread* m_pthPrimaryMsg;
};

}; //namespace hsms
}; //namespace sock
}; //namespace amcl
#endif // #ifndef HSMSEntity_h_included
