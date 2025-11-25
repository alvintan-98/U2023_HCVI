//*****************************************************************************
//
//  Revision Information:
//
//  $Revision:      11 $
//  $Date:          10.09.03 13:00 $
//  $Author:        Armen Margaryan $
//
//*****************************************************************************
//
//  $Workfile:      threads.h $
//
//-----------------------------------------------------------------------------
//
//  Copyright(c) Credence Systems Armenia, 2003
//
//  Version:        0.0.0.1
//
//  Date:           05/05/03
//
//  Author:         Armen Margaryan
//
//  Description:    Threads and synchronization classes declaration
//
//-----------------------------------------------------------------------------

#if !defined(_ATHREADS_H)
#define _ATHREADS_H

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include <windows.h>
#include <process.h>

typedef unsigned (__stdcall* PTHREAD_START)(void*);

namespace ASyncError
{
    class sync_error{};
    class thread_creation_error:public sync_error{};
    class event_creation_error:public sync_error{};
    class mutex_creation_error:public sync_error{};
    class semaphore_creation_error:public sync_error{};
    class cs_creation_error:public sync_error{};
    class multilock_creation_error:public sync_error{};
};

//-----------------------------------------------------------------------------
//  CASync - base class for all synchronization objects
//-----------------------------------------------------------------------------
class CASync
{
public:
    void*           m_hObject;
public:
    CASync();
    virtual ~CASync();
    virtual bool    Lock(unsigned int nTimeOut = INFINITE);
    virtual bool    Unlock();
    static void     Wait(unsigned int nTimeOut);

    friend class    CASimpleLock;
    friend class    CAComplexLock;
};

//-----------------------------------------------------------------------------
//  CAThread - "another" thread synchronization object
//-----------------------------------------------------------------------------
class CAThread : public CASync 
{
protected:
    unsigned int    m_ThreadId;

public:
    CAThread(PTHREAD_START ThreadFunction, 
             void* pFunctionParam, 
             bool DetachedThread = false);
    virtual ~CAThread();

    bool            Terminate(unsigned int nExitCode);
    bool            PauseExecution();
    bool            ResumeExecution();
    unsigned int    GetThreadId();
    bool            IsFinished();
};

//-----------------------------------------------------------------------------
//  CAEvent - "another" event synchronization object
//-----------------------------------------------------------------------------
class CAEvent : public CASync
{
public:
    CAEvent(bool bInitiallyOwn = false, 
            bool bManualReset = false,
            char* pszName = NULL);
    virtual ~CAEvent();

    bool            SetEvent();
    bool            PulseEvent();
    bool            ResetEvent();
};

//-----------------------------------------------------------------------------
//  CAMutex - "another" mutex synchronization object
//-----------------------------------------------------------------------------
class CAMutex : public CASync
{
public:
    CAMutex(bool bInitiallyOwn = FALSE, 
            char* pstrName = NULL);
    virtual ~CAMutex();

    bool            Unlock();
};

//-----------------------------------------------------------------------------
//  CASemaphore - "another" semaphore synchronization object
//-----------------------------------------------------------------------------
class CASemaphore : public CASync
{
public:
    CASemaphore(int nInitialCount = 1, 
                int nMaxCount = 1,
                char* pszName = NULL);
    virtual ~CASemaphore();

    bool            Unlock();
};

//-----------------------------------------------------------------------------
//  CASimpleLock - resource controller for multithreaded programs for a single
//                 synchronization object. 
//-----------------------------------------------------------------------------
class CASimpleLock
{
protected:
    CASync*         m_pObject;
    void*           m_hObject;
    bool            m_bAcquired;

public:
    CASimpleLock(CASync* pObject, bool bInitialLock = false);
    ~CASimpleLock();

    bool            Lock(unsigned int nTimeOut = INFINITE);
    bool            Unlock();
    bool            IsLocked();
};

//-----------------------------------------------------------------------------
//  CAComplexLock - resource controller for multithreaded programs for multiple
//                  synchronization objects.
//-----------------------------------------------------------------------------
class CAComplexLock
{
protected:
    void*           m_hPreallocated[8];
    bool            m_bPreallocated[8];
    CASync* const*  m_ppObjectArray;
    void**          m_pHandleArray;
    bool*           m_bLockedArray;
    unsigned int    m_nCount;

public:
    CAComplexLock(CASync* ppObjects[], 
                unsigned int nCount, 
                bool bInitialLock = false);
    ~CAComplexLock();

    unsigned int    Lock(unsigned int nTimeOut = INFINITE, 
                         bool bWaitForAll = true);
    bool            Unlock();
    bool            IsLocked(unsigned int nItem);
};

#endif // !defined (_ATHREADS_H)
