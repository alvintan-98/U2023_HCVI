#ifndef HSMSHost_h_included
#define HSMSHost_h_included

//-----------------------------------------------------------------------------
//
//  Workfile:       HSMSHost.h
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

#include "hsmslib2.h"
#include "HSMSEntity.h"

namespace amcl
{
namespace sock
{
namespace hsms
{

class HSMSLIB2_API HSMSHost : public HSMSEntity 
{
public:
    
    HSMSHost();
    virtual ~HSMSHost();

    virtual eInitStatus init(const HSMSEntityPrm& prm);
    virtual void done();

protected:
    virtual void onHSMSState(eHSMSState hsmsState);

    virtual bool onSelectReq(char* pBuf, int iBufLen);
    virtual bool onSelectRsp(char* pBuf, int iBufLen);
    virtual bool onDeselectReq(char* pBuf, int iBufLen);
    virtual bool onDeselectRsp(char* pBuf, int iBufLen);

private:
    
    void accept();
    void connect();
    void linktest();
	
    static void* thConnect(void* pvParam);
    static void* thLinktest(void* pvParam);

    SOCKET m_iLBSock;
    
    bool m_bConnected;

    amcl::mt::Thread* m_pthConnect;
    amcl::mt::Thread* m_pthLinktest;
};

}; //namespace hsms
}; //namespace sock
}; //namespace amcl

#endif // #ifndef HSMSHost_h_included
