#ifndef HSMSMsgPool_h_included
#define HSMSMsgPool_h_included

//-----------------------------------------------------------------------------
//
//  Workfile:       HSMSMsgPool.h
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

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "hsmslib2.h"
#include "amcl_sock.h"
#include "amcl_threads.h"

namespace amcl
{
namespace sock
{
namespace hsms
{
/**
* Base class for HSMSMsgPool exceptions.
*/
class HSMSMsgPoolErr : public std::exception
{
public:

    /**
    * Constructor.
    *
    * @param    pszErrDesc pointer to const string, which 
    *           represents the error description string.
    */
    HSMSMsgPoolErr(const char* pszErrDesc = 
        "HSMS messages pool unknown error")
        : m_pszErrDesc(pszErrDesc)
    {
    }
    virtual const char* what() const throw()
    {
        return m_pszErrDesc;
    }
private:

    const char* m_pszErrDesc;

};

/**
* No available message in the pool exception.
*/
class HSMSMsgPoolNoMsgErr : public HSMSMsgPoolErr
{
public:

    /**
    * Constructor.
    *
    * @param    pszErrDesc pointer to const string, which 
    *           represents the error description string.
    */
    HSMSMsgPoolNoMsgErr(const char* pszErrDesc = 
        "no available message in the HSMS messages pool")
        : HSMSMsgPoolErr(pszErrDesc)
    {
    }
};

/**
* Message drop exception.
*/
class HSMSMsgPoolDropErr : public HSMSMsgPoolErr
{
public:

    /**
    * Constructor.
    *
    * @param    pszErrDesc pointer to const string, which 
    *           represents the error description string.
    */
    HSMSMsgPoolDropErr(const char* pszErrDesc = 
        "HSMS messages pool message drop error")
        : HSMSMsgPoolErr(pszErrDesc)
    {
    }
};

/**
* Message buffer size exception.
*/
class HSMSMsgPoolMsgSizeErr : public HSMSMsgPoolErr
{
public:

    /**
    * Constructor.
    *
    * @param    pszErrDesc pointer to const string, which 
    *           represents the error description string.
    */
    HSMSMsgPoolMsgSizeErr(const char* pszErrDesc = 
        "requested buffer size exceeds the max possible size")
        : HSMSMsgPoolErr(pszErrDesc)
    {
    }
};

class HSMSLIB2_API HSMSMsgPool
{
public:

    HSMSMsgPool(size_t nMsgMaxCount, size_t nMsgMaxSize);
    virtual ~HSMSMsgPool();

    char* alloc(amcl::mt::Mutex& mutex, size_t nMsgSize, ticket& tk);
    void free(ticket tk);
    void reset();

    char* find(ticket tk) const;
    bool isAllocated(ticket tk) const;
    int getAllocatedCount() const;
    void getSemCounters(int& nValue, int& nWaiters) const;

    ticket advanceAndGetTicket();

private:

    void init();
    void done();

    struct HSMSMsg
    {
        char*   m_pBuf;
        ticket  m_tk;
        bool    m_bUsed;
    };

    int      m_nAllocCount;
    size_t   m_nMsgMaxCount;
    size_t   m_nMsgMaxSize;

    ticket   m_nCurTicket;

    HSMSMsg* m_pMsg;
    amcl::mt::SemaphoreEx* m_semLock;
};


}; //namespace hsms
}; //namespace sock
}; //namespace amcl

#endif // #ifndef HSMSMsgPool_h_included
