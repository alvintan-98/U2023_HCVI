#ifndef HSMSHostImp_h_included
#define HSMSHostImp_h_included

//-----------------------------------------------------------------------------
//
//  Workfile:       HSMSHostImp.h
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        5/9/2006 (dd/mm/yyyy)
//
//  Author:         Armen Margaryan
//
//  Description:    HSMS Host.
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           5/9/2006
//  Author:         Armen Margaryan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "HSMSHost.h"
#include "MsgSECS2Def.h"
#include "csc_cgem_hif.h"
#include <list>

class CBEvent;

namespace amcl
{
namespace sock
{
namespace hsms
{

class HSMSHostImp : public HSMSHost 
{
public:
    
    HSMSHostImp();
    virtual ~HSMSHostImp();

    virtual eInitStatus init(const hifCB& cb, const HSMSEntityPrm& prm);
    virtual void done();

protected:

    virtual void onHSMSInfo(const char* pszText);
    virtual void onHSMSErrr(const char* pszText);
    virtual void onHSMSState(eHSMSState hsmsState);

    virtual void onPrimaryMsg();

private:
    
    static void* appNotify(void* pvParam);
    void onAppNotify();

    void postEvent(CBEvent* pCBEvent);
    CBEvent* waitEvent();
    
    eMsgStatus onS1F1(const char* pMsgBuf, size_t nBufLen);
    eMsgStatus onS1F13(const char* pMsgBuf, size_t nBufLen);
    eMsgStatus onS2F17(const char* pMsgBuf, size_t nBufLen);
    eMsgStatus onS5F1(const char* pMsgBuf, size_t nBufLen);
    eMsgStatus onS6F1(const char* pMsgBuf, size_t nBufLen);
    eMsgStatus onS6F11(const char* pMsgBuf, size_t nBufLen,
        bool bAnnotated);

    eMsgStatus onS7F3(const char* pMsgBuf, size_t nBufLen);
    eMsgStatus onS7F5(const char* pMsgBuf, size_t nBufLen);
    
    eMsgStatus onS10F1(const char* pMsgBuf, size_t nBufLen);

    hifCB m_cb;
    
    amcl::mt::Thread* m_pthAppNotify;
    
    amcl::mt::Mutex m_mutEvent;
    amcl::mt::Event m_evtEvent;
    //bool m_bEventPosted;
    bool m_bEventWaitCancelled;
    std::list<CBEvent*> m_lstEvent;
};

}; //namespace hsms
}; //namespace sock
}; //namespace amcl

#endif // #ifndef HSMSHostImp_h_included
