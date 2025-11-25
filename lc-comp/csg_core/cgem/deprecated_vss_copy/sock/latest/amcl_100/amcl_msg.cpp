//-----------------------------------------------------------------------------
//
//  Workfile:       amcl_msg.cpp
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
#include "amcl_msg.h"
#include <cassert>

using namespace amcl::mt;

MsgProcessor::MsgProcessor()
    : m_psemFree(NULL) 
    , m_psemBusy(NULL) 
    , m_pthProcessor(NULL)
    , m_bDone(false)
    , m_bMsgSent(false)
    , m_iCurCmd(-1)
{
    m_psemFree = new Semaphore(1);
    m_psemBusy = new Semaphore(0);
    m_pthProcessor = new Thread(&thProcessor, this);
}

MsgProcessor::~MsgProcessor()
{
    done();

    delete m_pthProcessor;
    delete m_psemBusy;
    delete m_psemFree;
}

bool MsgProcessor::postCmd(int iCmd, int iValue)
{
    assert(iCmd != -1);

    //do not allow to execute commands if destructor is called
    if(isDone())
    {
        return false;
    }

    std::map<int, CBParam>::iterator iter = m_mapCmdFN.find(iCmd);
    if (iter != m_mapCmdFN.end())
    {
        m_psemFree->lock();
        m_iCurCmd = iCmd;
        m_iCurValue = iValue;
        m_bMsgSent = true;
        m_psemBusy->unlock();

        return true;
    }

    return false;
}

void MsgProcessor::registerCB(int iCmd, fnCB pfnCB, void* pvCBArg)
{
    assert(pfnCB != NULL);
    assert(iCmd != -1);

    CBParam cbParam = {pfnCB, pvCBArg};
    m_mapCmdFN.insert(std::map<int, CBParam>::value_type(iCmd, cbParam));
}

void MsgProcessor::processor()
{
    while(true)
    {
        if(isDone())
        {
            m_psemFree->unlock();
            break;
        }
        
        m_psemBusy->lock();

        if(m_bMsgSent)
        {
            std::map<int, CBParam>::iterator iter = m_mapCmdFN.find(m_iCurCmd);
            if (iter != m_mapCmdFN.end())
            {
                CBParam& cbParam = (*iter).second;
                cbParam.m_pfnCB(cbParam.m_pvCBArg, m_iCurValue);
                m_bMsgSent = false;
            }
        }
        
        m_psemFree->unlock();
    }
}

void MsgProcessor::done()
{
    MutexLock lock(m_mutDone);
    m_bDone = true;

    //unlock the processor
    m_psemBusy->unlock();
}

bool MsgProcessor::isDone()
{
    MutexLock lock(m_mutDone);
    if(m_bDone)
    {
        return true;
    }

    return false;
}

void* MsgProcessor::thProcessor(void* pvParam)
{
    MsgProcessor* pThis = (MsgProcessor*)pvParam;
    assert(pThis != NULL);
    pThis->processor();

    return NULL;
}
