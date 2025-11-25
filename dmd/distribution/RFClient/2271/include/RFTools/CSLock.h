
#ifndef CSLock_H
#define CSLock_H
/*=======================================================*
 |                                                       |
 |  Copyright (C) 2001, Credence Systems Corp.           |
 |  7899 Lexington Drive, Suite 201                      |
 |  Colorado Springs, CO 80920                           |
 |                                                       |
 |  All rights reserved.                                 |
 |  The source code contained in this file is a          |
 |  proprietary trade secret of Modulation Instruments.  |
 |  No part of this program may be copied,               |
 |  transmitted, or duplicated by any means without      |
 |  prior written approval of Modulation Instruments.    |
 |                                                       |
 *=======================================================*/

#include "RFToolsLibrary.h"     // Place before all other Credence header files!
#include "CSTypes.h"

INTERNAL_USE_FILE

/*=======================================================*
 | Purpose: Basic Read and Write locking
 |  any number of readers may have the lock,
 |  or 1 writer may have the lock
 |
 *=======================================================*/

#ifdef WIN32
#include <windows.h>
#endif

class RFTOOLS_LINKSPEC CSLock 
{

public:

/*============================================================*
    constructor
 *============================================================*/
    CSLock();

/*============================================================*
    destructor
 *============================================================*/
    ~CSLock();

/*============================================================*
    assignment operator
 *============================================================*/
    CSLock& operator = (const CSLock& lock);

/*============================================================*
    Lock the object (blocks until the lock is obtained)
    Only one caller can have a write lock
 *============================================================*/
    void WriteLock();

/*============================================================*
    Lock the object (blocks until the lock is obtained)
    multiple callers can have a read lock
 *============================================================*/
    void ReadLock();

/*============================================================*
    Unlock the object
 *============================================================*/
    void Unlock();

private:

#ifdef WIN32
    CRITICAL_SECTION        m_criticalSection;
#else
    CSChar                  m_criticalSection[24]; // sizeof(CRITICAL_SECTION) on windows
#endif

    volatile unsigned long  m_readerCount;
    volatile unsigned long  m_writeLocked;

};



/*============================================================*
    Write lock which lasts for the specified scope
    Declare one of these at the beginning of scope,
    and locks are cleared automatically at end of scope
 *============================================================*/
class CSScopeWriteLock
{

public:

    CSScopeWriteLock(CSLock& lock)
      : m_lock(lock)
    {
        m_lock.WriteLock();
    }

    ~CSScopeWriteLock()
    {
        m_lock.Unlock();
    }

    CSScopeWriteLock& operator = (const CSScopeWriteLock& lock)
    {
        m_lock = lock.m_lock;
        return *this;
    }

private:

    CSLock& m_lock;
};



/*============================================================*
    Read lock which lasts for the specified scope
    Declare one of these at the beginning of scope,
    and locks are cleared automatically at end of scope
 *============================================================*/
class CSScopeReadLock
{

public:

    CSScopeReadLock(CSLock& lock)
      : m_lock(lock)
    {
        m_lock.ReadLock();
    }

    ~CSScopeReadLock()
    {
        m_lock.Unlock();
    }

    CSScopeReadLock& operator = (const CSScopeReadLock& lock)
    {
        m_lock = lock.m_lock;
        return *this;
    }

private:

    CSLock& m_lock;
};


#endif
