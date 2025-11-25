#ifndef HSMSEquip_h_included
#define HSMSEquip_h_included

//-----------------------------------------------------------------------------
//
//  Workfile:       HSMSEquip.h
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        5/9/2006 (dd/mm/yyyy)
//
//  Author:         Armen Margaryan
//
//  Description:    HSMS Equipment.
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

#include "hsmslib2.h"
#include "HSMSEntity.h"

namespace amcl
{
namespace sock
{
namespace hsms
{

class HSMSLIB2_API HSMSEquip : public HSMSEntity
{
public:
    
    HSMSEquip();
    virtual ~HSMSEquip();

    virtual eInitStatus init(const HSMSEntityPrm& prm);
    virtual void done();

protected:
    virtual void onHSMSState(eHSMSState hsmsState);

    virtual bool onSelectReq(char* pBuf, int iBufLen);
    virtual bool onSelectRsp(char* pBuf, int iBufLen);
    virtual bool onDeselectReq(char* pBuf, int iBufLen);
    virtual bool onDeselectRsp(char* pBuf, int iBufLen);
       
    static bool onTimeout_NotSelected(ticket tk, void* pvParam);

    virtual eSendStatus onS9Error(eHSMSMsgS9Type type, 
        const char* pOldMsgHdr, ticket tk);

private:

    void accept();
    void waitConnect();

    static void* thWaitConnect(void* pvParam);
    
    SOCKET m_iLBSock;
    SOCKET m_iListenSock;
    
    bool m_bAccepted;

    amcl::mt::Thread* m_pthWaitConnect;
    ticket m_nT7Ticket;
};

}; //namespace hsms
}; //namespace sock
}; //namespace amcl

#endif // #ifndef HSMSEquip_h_included
