//-----------------------------------------------------------------------------
//
//  Workfile:       HSMSHelper.cpp
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        5/9/2006 (dd/mm/yyyy)
//
//  Author:         Armen Margaryan
//
//  Description:    HSMS message pool.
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
#include "HSMSMsgPool.h"
#include <cassert>

using namespace amcl::mt;
using namespace amcl::sock::hsms;

HSMSMsgPool::HSMSMsgPool(size_t nMsgMaxCount, size_t nMsgMaxSize)
    : m_nMsgMaxCount(nMsgMaxCount)
    , m_nMsgMaxSize(nMsgMaxSize)
{
    m_semLock = new SemaphoreEx((int)m_nMsgMaxCount);
    m_pMsg = new HSMSMsg[nMsgMaxCount];

    for(HSMSMsg* pNext = m_pMsg;  pNext < m_pMsg + nMsgMaxCount; ++pNext)
    {
        pNext->m_pBuf = new char[nMsgMaxSize];
    }
    
    init();
}

HSMSMsgPool::~HSMSMsgPool()
{
    //cleanup the message buffers
    for(HSMSMsg* pNext = m_pMsg; pNext < m_pMsg + m_nMsgMaxCount; ++pNext)
    {
        delete[] pNext->m_pBuf;
    }
    delete[] m_pMsg;

    delete m_semLock;
    m_semLock = NULL;

    done();
}

void HSMSMsgPool::init()
{
    for(HSMSMsg* pNext = m_pMsg;  pNext < m_pMsg + m_nMsgMaxCount; ++pNext)
    {
        pNext->m_bUsed = false;
        pNext->m_tk = WRONG_TICKET;
    }

    m_nAllocCount = 0;
    m_nCurTicket = 0;
}

void HSMSMsgPool::done()
{
    
}

char* HSMSMsgPool::alloc(Mutex& mutex, size_t nMsgSize, ticket& tk)
{
    if(nMsgSize > m_nMsgMaxSize)
    {
        throw HSMSMsgPoolMsgSizeErr();
    }
    
    m_semLock->lock(mutex);
    ++m_nAllocCount;
        
    for(HSMSMsg* pNext = m_pMsg; pNext < m_pMsg + m_nMsgMaxCount; ++pNext)
    {
        if(pNext->m_bUsed == false)
        {

            pNext->m_tk = advanceAndGetTicket();
                
            pNext->m_bUsed = true;
            tk = pNext->m_tk;
            return pNext->m_pBuf;
        }
    }
   
    throw HSMSMsgPoolNoMsgErr();
    
    //we will never be here
    return NULL;
}

void HSMSMsgPool::free(ticket tk)
{
    m_semLock->unlock();
    --m_nAllocCount;

    for(HSMSMsg* pNext = m_pMsg; pNext < m_pMsg + m_nMsgMaxCount; ++pNext)
    {
        if(pNext->m_tk == tk && pNext->m_bUsed == true)
        {
            pNext->m_bUsed = false;
            pNext->m_tk = WRONG_TICKET;
            return;
        }
    }

    throw HSMSMsgPoolDropErr();
}

void HSMSMsgPool::reset()
{
    while(m_nAllocCount != 0)
    {
        m_semLock->unlock();
        --m_nAllocCount;
    }
    
    done();
    init();
}

ticket HSMSMsgPool::advanceAndGetTicket()
{
    ticket ret = m_nCurTicket++;
    if(m_nCurTicket == WRONG_TICKET)
    {
        m_nCurTicket = 0;
    }
    return ret;
}

bool HSMSMsgPool::isAllocated(ticket tk) const
{
    for(HSMSMsg* pNext = m_pMsg; pNext < m_pMsg + m_nMsgMaxCount; ++pNext)
    {
        if(pNext->m_tk == tk && pNext->m_bUsed == true)
        {
            return true;
        }
    }   

    return false;
}

char* HSMSMsgPool::find(ticket tk) const
{
    for(HSMSMsg* pNext = m_pMsg; pNext < m_pMsg + m_nMsgMaxCount; ++pNext)
    {
        if(pNext->m_tk == tk && pNext->m_bUsed == true)
        {
            return pNext->m_pBuf;
        }
    }   

    return NULL;
}

int HSMSMsgPool::getAllocatedCount() const
{
    return m_nAllocCount;
}

void HSMSMsgPool::getSemCounters(int& nValue, int& nWaiters) const
{
    m_semLock->getCounters(nValue, nWaiters);
}
