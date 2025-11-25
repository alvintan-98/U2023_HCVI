#ifndef amcl_threads_h_included
#define amcl_threads_h_included

//-----------------------------------------------------------------------------
//
//  Workfile:       amcl_threads.h
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        29/5/2005 (dd/mm/yyyy)
//
//  Author:         Armen Margaryan
//
//  Description:    Wrapper classes for PThreads library's threads and
//                  synchronization objects.
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           29/5/2005
//  Author:         Armen Margaryan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#ifdef WIN32
    #ifdef AMCL_THREADS_EXPORTS
        #define AMCL_THREADS_API __declspec(dllexport)
    #else
        #define AMCL_THREADS_API __declspec(dllimport)
    #endif
#else
    #define AMCL_THREADS_API
#endif

#ifdef WIN32
    #pragma warning (disable : 4251)    
    #pragma warning (disable : 4290)
#endif

#include <string>
#include <list>
#include <pthread.h>
#include <semaphore.h>

#ifndef WIN32
    #include <errno.h>
    #include <time.h>
    #include <unistd.h>
#endif

namespace amcl 
{

namespace mt 
{

/**
* Synchronization and thread objects exception class.
*/
class AMCL_THREADS_API SyncErr
{
public:
    SyncErr() : m_sErrDesc("AMCL_THREAD object unknown error")
    {
    }

    SyncErr(const char* pszErrDesc) : m_sErrDesc(pszErrDesc)
    {
    }
    
    virtual ~SyncErr()
    {
    }
    
    const char* what()
    {
        return m_sErrDesc.c_str();
    }

private:
    std::string m_sErrDesc;
};


class AMCL_THREADS_API Mutex
{
public:
    Mutex() throw (SyncErr);
    ~Mutex() throw();
   
private:
    Mutex(const Mutex& other);
    Mutex& operator =(const Mutex& other);

    void lock() throw (SyncErr);
    int unlock();
    
    pthread_mutex_t m_mutex;

friend class MutexLock;
friend class Event;
friend class MultiEvent;
};

class AMCL_THREADS_API MutexRec
{
public:
    MutexRec() throw (SyncErr);
    ~MutexRec() throw();

private:
    MutexRec(const MutexRec& other);
    MutexRec& operator =(const MutexRec& other);

    void lock() throw (SyncErr);
    int unlock();

    pthread_mutex_t m_mutex;

    friend class MutexRecLock;
};

class AMCL_THREADS_API MutexLock
{
public:
    MutexLock(Mutex& mutex) throw (SyncErr);
    ~MutexLock() throw();
    
private:
    Mutex& m_mutex;
};

class AMCL_THREADS_API MutexRecLock
{
public:
    MutexRecLock(MutexRec& mutex) throw (SyncErr);
    ~MutexRecLock() throw();

private:
    MutexRec& m_mutex;
};

class AMCL_THREADS_API Semaphore
{
public:
    Semaphore(unsigned int uiValue = 0) throw (SyncErr);
    ~Semaphore() throw();

    void lock() throw (SyncErr);
    void trylock() throw (SyncErr);
    int  unlock();
    int  getValue() throw (SyncErr);
   
private:
    Semaphore(const Semaphore& other);
    Semaphore& operator =(const Semaphore& other);
    
    sem_t m_semaphore;
};

class AMCL_THREADS_API BinSem
{
public:
    BinSem() throw (SyncErr);
    ~BinSem() throw();

    void lock() throw (SyncErr);
    void trylock() throw (SyncErr);
    int  unlock();

private:
    BinSem(const BinSem& other);
    BinSem& operator =(const BinSem& other);

    sem_t m_semaphore;
};

typedef bool (*pfnPred)();

class AMCL_THREADS_API Event
{
public:

    enum
    {
        ME_WAIT_ERR     = -2,
        ME_WAIT_TIMEOUT = -1,
        ME_WAIT_OBJECT_0 = 0
    };

    Event() throw (SyncErr);
    ~Event() throw();

    static void msec2timespec(unsigned int msec, 
        timespec& tval);

    void wait(Mutex& mutex) throw (SyncErr);
    bool wait(Mutex& mutex, unsigned int uiTimeOut) throw (SyncErr);
        
    bool wait(Mutex& mutex, const struct timespec& tTimeOut) throw (SyncErr);

    int waitMulti(unsigned int uiCount,const pfnPred arrPred[], bool bWaitAll, 
        Mutex& mutex, unsigned int uiTimeOut) throw (SyncErr);
    
    int waitMulti(unsigned int uiCount,const pfnPred arrPred[], bool bWaitAll, 
        Mutex& mutex) throw (SyncErr);

    void signal() throw (SyncErr);
    void broadcast() throw (SyncErr);
   
private:
    Event(const Event& other);
    Event& operator =(const Event& other);

    bool waitAll(unsigned int uiCount, const pfnPred pArrPred[]);
    int waitSome(unsigned int uiCount, const pfnPred pArrPred[]);
   
    pthread_cond_t m_cond;
};

class AMCL_THREADS_API SemaphoreEx
{
public:
    SemaphoreEx(int nValue);
    ~SemaphoreEx() throw();

    void lock(Mutex& m_mut) throw (SyncErr);
    void unlock();
    void getCounters(int& nValue, int& nWaiters);

private:
    SemaphoreEx(const SemaphoreEx& other);
    SemaphoreEx& operator =(const SemaphoreEx& other);

    bool    m_bCancelled;
    int     m_nInitValue;
    int     m_nValue;
    int     m_nWaiters;
    Event   m_evt;
};

/**
* Thread function prototype.
*/
typedef void* (*pth_funct)(void*);

class AMCL_THREADS_API Thread
{
public:
    Thread(pth_funct thFunc, void* pthFuncParam) throw (SyncErr);
    ~Thread() throw();

    bool isFinished()
    {
        return m_data.m_bIsThFinished;  
    }

    bool isStarted()
    {
        return m_data.m_bIsThStarted;   
    }

    static void sleep(unsigned int uiTimeOut);

private:
    static void* thInternal(void* pvParam);

    struct td
    {
        bool        m_bIsThFinished;
        bool        m_bIsThStarted;
        void*       m_pvThParam;
        void*       m_pvThReturn;
        pth_funct   m_pThFunc;
        pthread_t   m_thread;
        BinSem      m_semInit;
    }m_data;
};

class AMCL_THREADS_API ThreadMgr
{
public:
    ThreadMgr(unsigned int uiMaxThreadsAllowed) throw (SyncErr);
    virtual ~ThreadMgr() throw();
    
    bool runThread(pth_funct thFunc, void* pthFuncParam) throw (SyncErr);

private:

    static void* thFinishedCleaner(void* pvParam);
    void cleanFinishedThreads() throw (SyncErr);

    std::list<Thread*> m_lstThreads;
    Mutex* m_pListMutex;
    Thread* m_pListCleanerThread;
    unsigned int m_uiMaxThreadsAllowed;
    unsigned int m_uiCounter;

    bool m_bExit;
};

}; //namespace mt
}; //namespace amcl

#endif // #ifndef amcl_threads_h_included

