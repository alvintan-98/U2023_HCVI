#ifndef amcl_msg_h_included
#define amcl_msg_h_included

//-----------------------------------------------------------------------------
//
//  Workfile:       amcl_msg.h
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        10/10/2006 (dd/mm/yyyy)
//
//  Author:         Armen Margaryan
//
//  Description:    message processor.
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           10/10/2006
//  Author:         Armen Margaryan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "amcl.h"
#include "amcl_threads.h"
#include <map>

namespace amcl
{

namespace mt
{

typedef void (*fnCB)(void* pvCBArg, int iValue);

struct AMCL_API CBParam
{
    fnCB m_pfnCB;
    void* m_pvCBArg;
    int   m_iValue;
};

class AMCL_API MsgProcessor
{
public:
    MsgProcessor();
    virtual ~MsgProcessor();

    void registerCB(int iCmd, fnCB pfnCB, void* pvCBArg);
    bool postCmd(int iCmd, int iValue);

private:
    void processor();
    bool isDone();
    void done();

    static void* thProcessor(void* pvParam);
    std::map<int, CBParam> m_mapCmdFN;

    amcl::mt::Semaphore* m_psemFree;
    amcl::mt::Semaphore* m_psemBusy;
    amcl::mt::Thread* m_pthProcessor;
    
    amcl::mt::Mutex m_mutDone;
    bool m_bDone;
    bool m_bMsgSent;

    int   m_iCurCmd;
    int   m_iCurValue;

};

}; //namespace mt

}; //namespace amcl

#endif // #ifndef amcl_msg_h_included
