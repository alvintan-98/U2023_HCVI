//*****************************************************************************
//
//  Revision Information:
//
//  $Revision:      1 $
//  $Date:          17.11.03  19:47 $
//  $Author:        Armen Margaryan $
//
//*****************************************************************************
//
//  $Workfile:      threads.cpp $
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
//  Description:    Threads and synchronization objects "yet another :)" 
//                  implementation
//
//-----------------------------------------------------------------------------

#include "StdAfx.h"
#include "threads.h"

//-----------------------------------------------------------------------------
//  CASync object implementation - 
//  Base class for all synchronisation objects
//-----------------------------------------------------------------------------

///////////////////////////////////////////////////////////////////////////////
//  CASync::CASync()
//
//  Description:        CASync object constructor
//
//  Arguments:  IN      N/A
//              OUT     N/A
//
//  Return Value:       N/A
//
//  Comments:           N/A
//
///////////////////////////////////////////////////////////////////////////////
CASync::CASync()
{
    m_hObject = NULL;
}

///////////////////////////////////////////////////////////////////////////////
//  CASync::~CASync()
//
//  Description:        CASync object destructor
//
//  Arguments:  IN      N/A
//              OUT     N/A
//
//  Return Value:       N/A
//
//  Comments:           N/A
//
///////////////////////////////////////////////////////////////////////////////
CASync::~CASync()
{
    if (m_hObject != NULL)
    {
        CloseHandle(m_hObject);
        m_hObject = NULL;
    }
}

///////////////////////////////////////////////////////////////////////////////
//  bool CASync::Lock(unsigned int nTimeOut)
//
//  Description:        The Lock function checks the current state of the 
//                      specified synchronization object. If the object’s state 
//                      is nonsignaled, the calling thread enters an efficient 
//                      wait state.
//
//  Arguments:  IN      unsigned int nTimeOut - 
//                      Specifies the time-out interval, in milliseconds. 
//                      The function returns if the interval elapses, even if 
//                      the object’s state is nonsignaled. If dwMilliseconds 
//                      is zero, the function tests the object’s state 
//                      and returns immediately. If dwMilliseconds is INFINITE, 
//                      the function’s time-out interval never elapses.
//              OUT     N/A
//
//  Return Value:       true if the state of the specified object is signaled 
//                      within specified time-out, false otherwise
//
//  Comments:           N/A
//
///////////////////////////////////////////////////////////////////////////////
bool CASync::Lock(unsigned int nTimeOut)
{
    if (WaitForSingleObject(m_hObject, nTimeOut) == WAIT_OBJECT_0)
        return true;
    else
        return false;
}

///////////////////////////////////////////////////////////////////////////////
//  bool CASync::Unlock()
//
//  Description:        This function releases ownership of the specified 
//                      synchronization object. Has no meaning for CASync 
//                      object
//
//  Arguments:  IN      N/A
//              OUT     N/A
//
//  Return Value:       always true
//
//  Comments:           N/A
//
///////////////////////////////////////////////////////////////////////////////
bool CASync::Unlock()
{
    return true;
}

///////////////////////////////////////////////////////////////////////////////
//  void CASync::Wait(unsigned int nTimeOut)
//
//  Description:        Suspends the execution of the current thread for a 
//                      specified interval
//
//  Arguments:  IN      unsigned int nTimeOut - 
//                      Specifies the time-out interval, in milliseconds. 
//              OUT     N/A
//
//  Return Value:       N/A
//
//  Comments:           N/A
//
///////////////////////////////////////////////////////////////////////////////
void CASync::Wait(unsigned int nTimeOut)
{
    Sleep(nTimeOut);
}

//-----------------------------------------------------------------------------
//  CAThread object implementation
//-----------------------------------------------------------------------------

///////////////////////////////////////////////////////////////////////////////
//CAThread::CAThread(PTHREAD_START ThreadFunction, 
//                   void* pFunctionParam, 
//                   bool DetachedThread)
//
//  Description:        CAThread object constructor
//
//  Arguments:  IN      PTHREAD_START ThreadFunction - 
//                      Thread function address. Each thread function must have
//                      the following signature:
//                      unsigned __stdcall SomeFunctionName(void* pvParam)
//
//                      void* pFunctionParam - 
//                      Argument, passed to thread function
//                      
//                      bool DetachedThread - 
//                      Boolean flag indictates that the thread object's handle
//                      should be closed immediately after calling of thread 
//                      function
//                       
//              OUT     N/A
//
//  Return Value:       N/A
//
//  Comments:           Function throw an exception if thread creation was 
//                      unsuccessful
//
///////////////////////////////////////////////////////////////////////////////
CAThread::CAThread(PTHREAD_START ThreadFunction, void* pFunctionParam, 
                   bool DetachedThread)
{
    m_ThreadId = 0; 

    m_hObject = (void*)_beginthreadex(NULL, 
                                      0, 
                                      ThreadFunction, 
                                      pFunctionParam, 
                                      0, 
                                      &m_ThreadId);
    if (!m_hObject)
        throw ASyncError::thread_creation_error();  
    if (DetachedThread)
    {
        CloseHandle(m_hObject);
        m_hObject = NULL;
    }
}

///////////////////////////////////////////////////////////////////////////////
//  CAThread::~CAThread()
//
//  Description:        CAThread object destructor
//
//  Arguments:  IN      N/A
//              OUT     N/A
//
//  Return Value:       N/A
//
//  Comments:           N/A
//
///////////////////////////////////////////////////////////////////////////////
CAThread::~CAThread()
{
    
}

///////////////////////////////////////////////////////////////////////////////
//  bool CAThread::Terminate(unsigned int exitCode)
//
//  Description:        Thread termination
//
//  Arguments:  IN      unsigned int exitCode - 
//                      desired termination code
//              OUT     N/A
//
//  Return Value:       true if successful, false otherwise
//
//  Comments:           N/A
//
///////////////////////////////////////////////////////////////////////////////
bool CAThread::Terminate(unsigned int exitCode)
{
    BOOL bRet = TerminateThread(m_hObject, exitCode);

    return (bRet) ? true:false;
}

///////////////////////////////////////////////////////////////////////////////
//  unsigned int CAThread::GetThreadId()
//
//  Description:        Get thread ID - unique number associated with thread
//
//  Arguments:  IN      N/A
//              OUT     N/A
//
//  Return Value:       unsigned int thread ID
//
//  Comments:           N/A
//
///////////////////////////////////////////////////////////////////////////////
unsigned int CAThread::GetThreadId()
{
    return m_ThreadId;
}

///////////////////////////////////////////////////////////////////////////////
//  bool CAThread::PauseExecution()
//
//  Description:        Pause thread execution
//
//  Arguments:  IN      N/A
//              OUT     N/A
//
//  Return Value:       true if successful, false otherwise
//
//  Comments:           N/A
//
///////////////////////////////////////////////////////////////////////////////
bool CAThread::PauseExecution()
{
    DWORD nRet = SuspendThread(m_hObject);
    return (nRet == -1) ? false:true;
}

///////////////////////////////////////////////////////////////////////////////
//  bool CAThread::ResumeExecution()
//
//  Description:        Resume thread execution after pause
//
//  Arguments:  IN      N/A
//              OUT     N/A
//
//  Return Value:       true if successful, false otherwise
//
//  Comments:           N/A
//
///////////////////////////////////////////////////////////////////////////////
bool CAThread::ResumeExecution()
{
    DWORD nRet = ResumeThread(m_hObject);
    return (nRet == -1) ? false:true;
}

///////////////////////////////////////////////////////////////////////////////
//  bool CAThread::IsFinished()
//
//  Description:        Check if thread associated with CAThread object is
//                      still running
//
//  Arguments:  IN      N/A
//              OUT     N/A
//
//  Return Value:       true if still running, false otherwise
//
//  Comments:           N/A
//
///////////////////////////////////////////////////////////////////////////////
bool CAThread::IsFinished()
{
    bool bRet = false;
    DWORD dwExitCode;

    BOOL bResult = GetExitCodeThread(m_hObject, &dwExitCode);
    if (bResult)
        if (dwExitCode != STILL_ACTIVE)
            bRet = true;
    
    return bRet;
}

//-----------------------------------------------------------------------------
//  CAEvent object implementation
//-----------------------------------------------------------------------------

///////////////////////////////////////////////////////////////////////////////
//  CAEvent::CAEvent(bool bInitiallyOwn, bool bManualReset, char* pszName)
//
//  Description:        CAEvent object constructor
//
//  Arguments:  IN      bool bInitiallyOwn-
//                      Specifies the initial state of the event object. 
//                      If true, the initial state is signaled, otherwise it is 
//                      nonsignaled.
//
//                      bool bManualReset - 
//                      Specifies whether a manual-reset or auto-reset event 
//                      object is created. If true, then you must use the 
//                      ResetEvent function to manually reset the state to 
//                      nonsignaled. If false, the system automatically resets 
//                      the state to nonsignaled after a single waiting thread 
//                      has been released. 
//                      
//                      char* pszName - 
//                      Pointer to a null-terminated string specifying the name 
//                      of the event object
//              OUT     N/A
//
//  Return Value:       N/A
//
//  Comments:           Function throw an exception if event object creation 
//                      was unsuccessful.
//
///////////////////////////////////////////////////////////////////////////////
CAEvent::CAEvent(bool bInitiallyOwn, bool bManualReset, char* pszName)
{
    m_hObject = CreateEvent(NULL, bManualReset,
                            bInitiallyOwn, pszName);
    if (m_hObject == NULL)
        throw ASyncError::event_creation_error();   
}

///////////////////////////////////////////////////////////////////////////////
//  CAEvent::~CAEvent()
//
//  Description:        CAEvent object destructor
//
//  Arguments:  IN      N/A
//              OUT     N/A
//
//  Return Value:       N/A
//
//  Comments:           N/A
//
///////////////////////////////////////////////////////////////////////////////
CAEvent::~CAEvent()
{

}

///////////////////////////////////////////////////////////////////////////////
//  bool CAEvent::PulseEvent()
//
//  Description:        Sets the event object to the signaled state and then 
//                      resets it to the nonsignaled state after releasing the 
//                      appropriate number of waiting threads.
//
//  Arguments:  IN      N/A
//              OUT     N/A
//
//  Return Value:       true if successful, false otherwise
//
//  Comments:           N/A
//
///////////////////////////////////////////////////////////////////////////////
bool CAEvent::PulseEvent()
{
    BOOL bRet = ::PulseEvent(m_hObject);
    return (bRet) ? true:false;
}

///////////////////////////////////////////////////////////////////////////////
//  bool CAEvent::SetEvent()
//
//  Description:        Sets the event object to the signaled state
//
//  Arguments:  IN      N/A
//              OUT     N/A
//
//  Return Value:       true if successful, false otherwise
//
//  Comments:           N/A
//
///////////////////////////////////////////////////////////////////////////////
bool CAEvent::SetEvent()
{
    BOOL bRet = ::SetEvent(m_hObject);
    return (bRet) ? true:false;
}

///////////////////////////////////////////////////////////////////////////////
//  bool CAEvent::ResetEvent()
//
//  Description:        Sets the event object to the nonsignaled state
//
//  Arguments:  IN      N/A
//              OUT     N/A
//
//  Return Value:       true if successful, false otherwise
//
//  Comments:           N/A
//
///////////////////////////////////////////////////////////////////////////////
bool CAEvent::ResetEvent()
{
    BOOL bRet=::ResetEvent(m_hObject);
    return (bRet) ? true:false;
}

//-----------------------------------------------------------------------------
//  CAMutex object implementation
//-----------------------------------------------------------------------------

///////////////////////////////////////////////////////////////////////////////
//  CAMutex::CAMutex(bool bInitiallyOwn, char* pstrName)
//
//  Description:        CAMutex object constructor
//
//  Arguments:  IN      bool bInitiallyOwn-
//                      Specifies the initial state of the mutex object. 
//                      If true, the initial state is signaled, otherwise it is 
//                      nonsignaled.                    
//                      
//                      char* pszName - 
//                      Pointer to a null-terminated string specifying the name 
//                      of the mutex object
//              OUT     N/A
//
//  Return Value:       N/A
//
//  Comments:           Function throw an exception if mutex object creation 
//                      was unsuccessful.
//
///////////////////////////////////////////////////////////////////////////////
CAMutex::CAMutex(bool bInitiallyOwn, char* pstrName)
{
    m_hObject = ::CreateMutex(NULL, bInitiallyOwn, pstrName);
    if (m_hObject == NULL)
        throw ASyncError::mutex_creation_error();
}

///////////////////////////////////////////////////////////////////////////////
//  CAMutex::~CAMutex()
//
//  Description:        CAMutex object destructor
//
//  Arguments:  IN      N/A
//              OUT     N/A
//
//  Return Value:       N/A
//
//  Comments:           N/A
//
///////////////////////////////////////////////////////////////////////////////
CAMutex::~CAMutex()
{
    
}

///////////////////////////////////////////////////////////////////////////////
//  bool CAMutex::Unlock()
//
//  Description:        Releases ownership of the specified mutex object
//
//  Arguments:  IN      N/A
//              OUT     N/A
//
//  Return Value:       true if successful, false otherwise
//
//  Comments:           N/A
//
///////////////////////////////////////////////////////////////////////////////
bool CAMutex::Unlock()
{
    BOOL bRet = ReleaseMutex(m_hObject);
    return (bRet) ? true:false; 
}

//-----------------------------------------------------------------------------
//  CASemaphore object implementation
//-----------------------------------------------------------------------------

///////////////////////////////////////////////////////////////////////////////
//  CASemaphore::CASemaphore(int nInitialCount, int nMaxCount, char* pstrName)
//
//  Description:        CASemaphore object constructor
//
//  Arguments:  IN      int nInitialCount-
//                      Specifies an initial count for the semaphore object. 
//                      This value must be greater than or equal to 0 and less 
//                      than or equal to nMaxCount. The state of a semaphore 
//                      is signaled when its count is greater than 0 and 
//                      nonsignaled when it is 0. The count is decreased by 1 
//                      whenever a wait function releases a thread that was 
//                      waiting for the semaphore. The count is increased by a 
//                      specified amount by calling the Unlock function. 
//                      
//                      int nMaxCount - 
//                      Specifies the maximum count for the semaphore object. 
//                      This value must be greater than 0. 
//
//                      char* pszName - 
//                      Pointer to a null-terminated string specifying the 
//                      name of the semaphore object
//              OUT     N/A
//
//  Return Value:       N/A
//
//  Comments:           Function throw an exception if mutex object creation 
//                      was unsuccessful.
//
///////////////////////////////////////////////////////////////////////////////
CASemaphore::CASemaphore(int nInitialCount, int nMaxCount, char* pstrName)
{
    if ((nMaxCount < 0) || (nInitialCount > nMaxCount))
        throw ASyncError::semaphore_creation_error();

    m_hObject = ::CreateSemaphore(NULL, 
                                  nInitialCount, 
                                  nMaxCount,
                                  pstrName);
    if (m_hObject == NULL)
        throw ASyncError::semaphore_creation_error();
}

///////////////////////////////////////////////////////////////////////////////
//  CASemaphore::~CASemaphore()
//
//  Description:        CASemaphore object destructor
//
//  Arguments:  IN      N/A
//              OUT     N/A
//
//  Return Value:       N/A
//
//  Comments:           N/A
//
///////////////////////////////////////////////////////////////////////////////
CASemaphore::~CASemaphore()
{

}

///////////////////////////////////////////////////////////////////////////////
//  bool CASemaphore::Unlock()
//
//  Description:        Increases the count of the semaphore object by 1. 
//
//  Arguments:  IN      N/A
//              OUT     N/A
//
//  Return Value:       true if successful, false otherwise
//
//  Comments:           N/A
//
///////////////////////////////////////////////////////////////////////////////
bool CASemaphore::Unlock()
{
    BOOL bRet = ::ReleaseSemaphore(m_hObject, 1, NULL);
    return (bRet) ? true:false; 
}

//-----------------------------------------------------------------------------
//  CASimpleLock object implementation
//-----------------------------------------------------------------------------

///////////////////////////////////////////////////////////////////////////////
//  CASimpleLock::CASimpleLock(CASync* pObject, bool bInitialLock)
//
//  Description:        CASimpleLock object constructor. 
//
//  Arguments:  IN      CASync* pObject - 
//                      pointer to synchronization object on which the lock 
//                      will be  performed
//
//                      bool bInitialLock - 
//                      boolean flag indicates whether syncronization object
//                      initially locked or not
//              OUT     N/A
//
//  Return Value:       N/A
//
//  Comments:           N/A
//
///////////////////////////////////////////////////////////////////////////////
CASimpleLock::CASimpleLock(CASync* pObject, bool bInitialLock)
{
    m_pObject = pObject;
    m_hObject = pObject->m_hObject;
    m_bAcquired = false;

    if (bInitialLock)
        Lock();
}

///////////////////////////////////////////////////////////////////////////////
//  CASimpleLock::~CASimpleLock()
//
//  Description:        CASimpleLock object destructor
//
//  Arguments:  IN      N/A
//              OUT     N/A
//
//  Return Value:       N/A
//
//  Comments:           N/A
//
///////////////////////////////////////////////////////////////////////////////
CASimpleLock::~CASimpleLock()
{

}

///////////////////////////////////////////////////////////////////////////////
//  bool CASimpleLock::Lock(unsigned int nTimeOut)
//
//  Description:        Waits on a synchronization object
//
//  Arguments:  IN      unsigned int nTimeOut - 
//                      wait timeout
//              OUT     N/A
//
//  Return Value:       true if successful, false otherwise
//
//  Comments:           N/A
//
///////////////////////////////////////////////////////////////////////////////
bool CASimpleLock::Lock(unsigned int nTimeOut)
{
    m_bAcquired = m_pObject->Lock(nTimeOut);
    return m_bAcquired;
}

///////////////////////////////////////////////////////////////////////////////
//  bool CASimpleLock::Unlock()
//
//  Description:        Releases a synchronization object
//
//  Arguments:  IN      N/A
//              OUT     N/A
//
//  Return Value:       true if successful, false otherwise
//
//  Comments:           N/A
//
///////////////////////////////////////////////////////////////////////////////
bool CASimpleLock::Unlock()
{
    if (m_bAcquired)
        m_bAcquired = !m_pObject->Unlock();
    // successfully unlocking means it is not acquired
    return !m_bAcquired;
}

///////////////////////////////////////////////////////////////////////////////
//  bool CASimpleLock::IsLocked()
//
//  Description:        Determines whether a synchroniztion object is locked 
//                      or not
//
//  Arguments:  IN      N/A
//              OUT     N/A
//
//  Return Value:       true if a synchronization object is locked, false 
//                      otherwise
//
//  Comments:           N/A
//
///////////////////////////////////////////////////////////////////////////////
bool CASimpleLock::IsLocked()
{
    return m_bAcquired;
}

//-----------------------------------------------------------------------------
//  CAComplexLock object implementation
//-----------------------------------------------------------------------------

///////////////////////////////////////////////////////////////////////////////
//  CAComplexLock::CAComplexLock(CASync* pObjects[], unsigned int nCount,
//                               bool bInitialLock)
//
//  Description:        CAComplexLock object constructor. 
//
//  Arguments:  IN      CASync* pObjects[] - 
//                      array of pointers to synchronization objects on 
//                      which the lock  will be  performed
//
//                      unsigned int nCount - 
//                      number of synchronization objects in array
//
//                      bool bInitialLock - 
//                      boolean flag indicates whether syncronization objects
//                      are initially locked or not
//              OUT     N/A
//
//  Return Value:       N/A
//
//  Comments:           Function throw an exception if CAComplexLock object 
//                      creation was unsuccessful.
//                      If number of synchronization objects doesn't exceed 8
//                      a preallocated array is used, otherwise a new array is
//                      created. 
//
///////////////////////////////////////////////////////////////////////////////
CAComplexLock::CAComplexLock(CASync* pObjects[], unsigned int nCount,
                             bool bInitialLock)
{
    if ((nCount <= 0) || (nCount > 64))
        throw ASyncError::multilock_creation_error();
    if (!pObjects)
        throw ASyncError::multilock_creation_error();

    m_ppObjectArray = pObjects;
    m_nCount = nCount;
    
    if (m_nCount > 8)
    {
        m_pHandleArray = new HANDLE[m_nCount];
        m_bLockedArray = new bool[m_nCount];
    }
    else
    {
        m_pHandleArray = m_hPreallocated;
        m_bLockedArray = m_bPreallocated;
    }

    for (unsigned int i = 0; i <m_nCount; i++)
    {
        m_pHandleArray[i] = pObjects[i]->m_hObject;
        m_bLockedArray[i] = false;
    }

    if (bInitialLock)
        Lock();
}

///////////////////////////////////////////////////////////////////////////////
//  CAComplexLock::~CAComplexLock()
//
//  Description:        CAComplexLock object destructor
//
//  Arguments:  IN      N/A
//              OUT     N/A
//
//  Return Value:       N/A
//
//  Comments:           N/A
//
///////////////////////////////////////////////////////////////////////////////
CAComplexLock::~CAComplexLock()
{
    Unlock();
    if (m_pHandleArray != m_hPreallocated)
    {
        delete[] m_bLockedArray;
        delete[] m_pHandleArray;
    }
}

///////////////////////////////////////////////////////////////////////////////
//  unsigned int CAComplexLock::Lock(unsigned int nTimeOut, bool bWaitForAll)
//
//  Description:        Waits on the array of synchronization objects
//
//  Arguments:  IN      unsigned int nTimeOut - 
//                      wait timeout
//                      
//                      bool bWaitForAll - 
//                      boolean flag indicates whether all objects waited on 
//                      must become signaled at the same time before returning. 
//                      If false, Lock will return when any one of the objects 
//                      waited on is signaled.
//              OUT     N/A
//
//  Return Value:       If Lock fails, it returns  – 1. If successful, it 
//                      returns one of the following values: 
//
//                      Between WAIT_OBJECT_0 and 
//                      WAIT_OBJECT_0 + (number of objects  – 1)
//                          If bWaitForAll is true, all objects are signaled 
//                          (available). If bWaitForAll is false, the return 
//                          value  – WAIT_OBJECT_0 is the index in the array 
//                          of objects that is signaled (available).
//
//                      WAIT_TIMEOUT
//                          The timeout interval specified in dwTimeOut expired 
//                          without the wait succeeding.
//
//  Comments:           N/A
//
///////////////////////////////////////////////////////////////////////////////
unsigned int CAComplexLock::Lock(unsigned int nTimeOut, bool bWaitForAll)
{
    unsigned int nResult;
    nResult = ::WaitForMultipleObjects(m_nCount,
                                       m_pHandleArray, 
                                       bWaitForAll, 
                                       nTimeOut);
    
    if ((nResult >= WAIT_OBJECT_0) && 
        (nResult < (WAIT_OBJECT_0 + m_nCount)))
    {
        if (bWaitForAll)
        {
            for (unsigned int i = 0; i < m_nCount; i++)
                m_bLockedArray[i] = true;
        }
        else
        {
            m_bLockedArray[nResult - WAIT_OBJECT_0] = true;
        }
    }
    return nResult;
}

///////////////////////////////////////////////////////////////////////////////
//  bool CAComplexLock::Unlock()
//
//  Description:        Releases all synchronization objects in array
//
//  Arguments:  IN      N/A
//              OUT     N/A
//
//  Return Value:       always true
//
//  Comments:           N/A
//
///////////////////////////////////////////////////////////////////////////////
bool CAComplexLock::Unlock()
{
    for (unsigned int i = 0; i < m_nCount; i++)
    {
        if (m_bLockedArray[i])
            m_bLockedArray[i] = !m_ppObjectArray[i]->Unlock();
    }
    return true;
}