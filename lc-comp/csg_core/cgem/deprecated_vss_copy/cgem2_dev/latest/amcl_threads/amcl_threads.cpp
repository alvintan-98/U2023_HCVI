//-----------------------------------------------------------------------------
//
//  Workfile:       amcl_threads.cpp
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
//  Date:           15/02/2006
//  Author:         Armen Margaryan
//  Comment:        Mutexes are recursive now.
//
//  Date:           29/5/2005
//  Author:         Armen Margaryan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------
#ifdef WIN32
#include <windows.h>
#endif

#include "amcl_threads.h"
#include <cassert>

#include <time.h>
#include <sys/timeb.h>

using namespace amcl::mt;

Mutex::Mutex() 
throw (SyncErr)
{
    if (pthread_mutex_init(&m_mutex, 0) != 0)
    {
        throw SyncErr("Mutex creation error");
    } 
}

Mutex::~Mutex()
throw()
{
    pthread_mutex_destroy(&m_mutex);
}

void Mutex::lock() 
throw (SyncErr)
{
    int iRet = pthread_mutex_lock(&m_mutex);
    if (iRet != 0)
    {
        if (iRet == EINVAL)
        {
            throw SyncErr("Mutex lock error: mutex not initialized");
        }
        else if(iRet == EDEADLK )
        {
            throw SyncErr("Mutex lock error: deadlock occurred");           
        }
        else
        {
            throw SyncErr("Mutex lock error: unknown error");
        }
    }
}

int Mutex::unlock()
{
    return pthread_mutex_unlock(&m_mutex);
}

MutexRec::MutexRec() 
throw (SyncErr)
{
    pthread_mutexattr_t attr;
    pthread_mutexattr_init(&attr);
    pthread_mutexattr_settype(&attr, PTHREAD_MUTEX_RECURSIVE);

    if (pthread_mutex_init(&m_mutex, &attr) != 0)
    {
        throw SyncErr("Recursive mutex creation error");
    } 

    pthread_mutexattr_destroy(&attr);
}

MutexRec::~MutexRec()
throw()
{
    pthread_mutex_destroy(&m_mutex);
}

void MutexRec::lock() 
throw (SyncErr)
{
    int iRet = pthread_mutex_lock(&m_mutex);
    if (iRet != 0)
    {
        if (iRet == EINVAL)
        {
            throw SyncErr("Recursive mutex lock error: mutex not initialized");
        }
        else if(iRet == EDEADLK )
        {
            throw SyncErr("Recursive mutex lock error: deadlock occurred");         
        }
        else
        {
            throw SyncErr("Recursive mutex lock error: unknown error");
        }
    }
}

int MutexRec::unlock()
{
    return pthread_mutex_unlock(&m_mutex);
}

MutexLock::MutexLock(Mutex& mutex) 
throw (SyncErr) : m_mutex(mutex)
{
    m_mutex.lock();
}

MutexLock::~MutexLock()
throw()
{
    //we may ignore the return code of Mutex unlock
    //since if mutex was locked normally in ctor, then we suppose 
    //that it will be unlocked normally also
    m_mutex.unlock();
}

MutexRecLock::MutexRecLock(MutexRec& mutex) 
throw (SyncErr) : m_mutex(mutex)
{
    m_mutex.lock();
}

MutexRecLock::~MutexRecLock()
throw()
{
    //we may ignore the return code of Mutex unlock
    //since if mutex was locked normally in ctor, then we suppose 
    //that it will be unlocked normally also
    m_mutex.unlock();
}

Semaphore::Semaphore(unsigned int uiValue) 
throw (SyncErr)
{
    if (sem_init(&m_semaphore, 0, uiValue) != 0)
    {
        throw SyncErr("Semaphore creation error");
    } 
}

Semaphore::~Semaphore() 
throw()
{
    sem_destroy(&m_semaphore);
}

void Semaphore::lock() 
throw (SyncErr)
{
    if (sem_wait(&m_semaphore) != 0)
    {
        throw SyncErr("Semaphore lock error");
    }
}

void Semaphore::trylock() 
throw (SyncErr)
{
    if (sem_trywait(&m_semaphore) != 0)
    {
        throw SyncErr("Semaphore trylock error");
    }
}

int Semaphore::unlock()
{
    return sem_post(&m_semaphore);
}

int Semaphore::getValue()
throw (SyncErr)
{
    int iVal = 0;
    
    if(sem_getvalue(&m_semaphore, &iVal) != 0)
    {
        throw SyncErr("Semaphore get value error");
    }

    return iVal;
}

BinSem::BinSem() 
throw (SyncErr)
{
    if (sem_init(&m_semaphore, 0, 1) != 0)
    {
        throw SyncErr("BinSem creation error");
    } 
}

BinSem::~BinSem() 
throw()
{
    sem_destroy(&m_semaphore);
}

void BinSem::lock() 
throw (SyncErr)
{
    if (sem_wait(&m_semaphore) != 0)
    {
        throw SyncErr("BinSem lock error");
    }
}

void BinSem::trylock() 
throw (SyncErr)
{
    if (sem_trywait(&m_semaphore) != 0)
    {
        throw SyncErr("BinSem trylock error");
    }
}

int BinSem::unlock()
{
    return sem_post(&m_semaphore);
}

Event::Event()
throw (SyncErr)
{
    if (pthread_cond_init(&m_cond, NULL) != 0)
    {
        throw SyncErr("Event creation error");
    }  
}

Event::~Event() 
throw()
{
    pthread_cond_destroy(&m_cond);
}

void Event::wait(Mutex& mutex)
throw (SyncErr)
{
    if (pthread_cond_wait(&m_cond, &mutex.m_mutex) != 0)
    {
        throw SyncErr("Event wait error");
    }
}

void Event::msec2timespec(unsigned int msec, 
    struct timespec& tval)
{
    struct timeb tnow;

    unsigned int uiSeconds = msec / 1000;
    unsigned int uiMilliseconds =  msec % 1000;

    ftime(&tnow);

    tnow.time += uiSeconds;
    tnow.millitm += uiMilliseconds;

    if(tnow.millitm > 999)
    {
        tnow.millitm -= 1000;
        tnow.time++;
    }

    tval.tv_sec  = (long)tnow.time;
    tval.tv_nsec = tnow.millitm * 1000000;        
}

bool Event::wait(Mutex& mutex, const struct timespec& tTimeOut)
throw (SyncErr)
{
    int iRet = pthread_cond_timedwait(&m_cond, &mutex.m_mutex, &tTimeOut);
    if(iRet != 0 && iRet != ETIMEDOUT)
    {
        throw SyncErr("Event wait error");  
    }

    return (iRet == 0);
}

bool Event::wait(Mutex& mutex, unsigned int uiTimeOut) 
throw (SyncErr)
{
    struct timespec tval;
    msec2timespec(uiTimeOut, tval);

    return wait(mutex, tval);
}

int Event::waitMulti(unsigned int uiCount, const pfnPred arrPred[], 
                     bool bWaitAll, Mutex& mutex, unsigned int uiTimeOut)
throw (SyncErr)
{
    int iRet = ME_WAIT_ERR;

    struct timespec tval;
    msec2timespec(uiTimeOut, tval);

    if(bWaitAll)
    {
        while(!waitAll(uiCount, arrPred))  
        {
            if(!wait(mutex, tval))
            {
                return ME_WAIT_TIMEOUT;
            }
        }

        iRet = ME_WAIT_OBJECT_0;
    }
    else
    {
        while((iRet = waitSome(uiCount, arrPred)) == -1)  
        {
            if(!wait(mutex, tval))
            {
                return ME_WAIT_TIMEOUT;
            }
        }
    }

    return iRet;
}

int Event::waitMulti(unsigned int uiCount,const pfnPred arrPred[], 
                     bool bWaitAll, Mutex& mutex)
throw (SyncErr)
{
    int iRet = ME_WAIT_ERR;

    if(bWaitAll)
    {
        while(!waitAll(uiCount, arrPred))  
        {
            wait(mutex);
        }

        iRet = ME_WAIT_OBJECT_0;
    }
    else
    {
        while((iRet = waitSome(uiCount, arrPred)) == -1)  
        {
            wait(mutex);
        }
    }

    return iRet;
}

bool Event::waitAll(unsigned int uiCount, const pfnPred arrPred[])
{
    bool bRet = true;

    for(unsigned int i = 0; i < uiCount; ++i)
    {
        bRet &= arrPred[i]();
        if(!bRet)
        {
            break;
        }
    }

    return bRet;
}

int Event::waitSome(unsigned int uiCount, const pfnPred arrPred[])
{
    for(unsigned int i = 0; i < uiCount; ++i)
    {
        if(arrPred[i]())
        {
            return i;
        }
    }

    return -1;
}

void Event::signal()
throw (SyncErr)
{
    if (pthread_cond_signal(&m_cond) != 0)
    {
        throw SyncErr("Event signal error");
    }
}

void Event::broadcast()
throw (SyncErr)
{
    if (pthread_cond_broadcast(&m_cond) != 0)
    {
        throw SyncErr("Event broadcast error");
    }
}

SemaphoreEx::SemaphoreEx(int nValue) 
    : m_bCancelled(false)
    , m_nInitValue(nValue)
    , m_nValue(nValue)
    , m_nWaiters(0)
{
}

SemaphoreEx::~SemaphoreEx() 
throw()
{
}

void SemaphoreEx::lock(Mutex& m_mut) 
throw (SyncErr)
{
    ++m_nWaiters;

    while(m_nValue == 0)
    {
        m_evt.wait(m_mut);
    }

    --m_nWaiters;
    --m_nValue;
}

void SemaphoreEx::unlock()
{
    if(m_nWaiters > 0)
    {
        m_evt.signal();
    }

    ++m_nValue;
}

void SemaphoreEx::getCounters(int& nValue, int& nWaiters)
{
    //MutexLock lock(m_mut);
    nValue = m_nValue;
    nWaiters = m_nWaiters;
}

Thread::Thread(pth_funct thFunc, void* pthFuncParam) 
throw (SyncErr)
{
    m_data.m_pThFunc        = thFunc;
    m_data.m_pvThParam      = pthFuncParam;
    m_data.m_pvThReturn     = NULL;
    m_data.m_bIsThStarted   = false;
    m_data.m_bIsThFinished  = false;

    pthread_attr_t  attr;
    if(pthread_attr_init(&attr) != 0)
    {
        throw SyncErr("Thread error: attr init error");
    }

    if(pthread_attr_setdetachstate(&attr, PTHREAD_CREATE_JOINABLE) != 0)
    {
        throw SyncErr("Thread error: set state error");
    }

    m_data.m_semInit.lock();
    if(pthread_create(&m_data.m_thread, &attr, thInternal, &m_data) != 0)
    {
        throw SyncErr("Thread error: creation error");
    }
    
    pthread_attr_destroy(&attr);

    m_data.m_semInit.lock();
}

void* Thread::thInternal(void* pvParam)
{
    td* pTD = static_cast<td*>(pvParam);
    assert(pTD);

    pTD->m_bIsThStarted = true;
    pTD->m_semInit.unlock();
    pTD->m_pvThReturn = pTD->m_pThFunc(pTD->m_pvThParam);
    pTD->m_bIsThFinished = true;

    return NULL;
}

Thread::~Thread()
throw()
{
    pthread_join(m_data.m_thread, NULL);
    m_data.m_semInit.unlock();
}

void Thread::sleep(unsigned int uiTimeOut)
{
    #ifdef WIN32   
        Sleep(uiTimeOut);
    #else
        usleep(uiTimeOut * 1000);
    #endif
}

ThreadMgr::ThreadMgr(unsigned int uiMaxThreadsAllowed)
throw (SyncErr)
{
    m_uiMaxThreadsAllowed = uiMaxThreadsAllowed;
    m_uiCounter = 0;
    m_pListMutex = new Mutex;
    m_pListCleanerThread = new Thread(thFinishedCleaner, this);
    m_bExit = false;
}

ThreadMgr::~ThreadMgr()
throw()
{
    m_bExit = true;
    delete m_pListCleanerThread;
    delete m_pListMutex;
}

bool ThreadMgr::runThread(pth_funct thFunc, void* pthFuncParam) 
throw (SyncErr)
{
    bool bRet = false;
    
    MutexLock lock(*m_pListMutex);
    if(m_uiCounter < m_uiMaxThreadsAllowed)
    {
        Thread* pThread = new Thread(thFunc, pthFuncParam);
        m_lstThreads.push_back(pThread);
        ++m_uiCounter;
        bRet = true;
    }

    return bRet;
}


void* ThreadMgr::thFinishedCleaner(void* pvParam)
{
    ThreadMgr* pThreadMgr = static_cast<ThreadMgr*>(pvParam);
    assert(pThreadMgr);
    
    while (!pThreadMgr->m_bExit)
    {
        pThreadMgr->cleanFinishedThreads();
        Thread::sleep(10);
    }

    return NULL;
}

void ThreadMgr::cleanFinishedThreads()
throw (SyncErr)
{
    MutexLock lock(*m_pListMutex);
    std::list<Thread*>::iterator iter;
    
    for (iter = m_lstThreads.begin(); 
         iter != m_lstThreads.end(); 
         ++iter)
    {
        Thread* pThread = (*iter);  
        assert(pThread);
    
        if (pThread->isFinished())
        {
            delete pThread;
            iter = m_lstThreads.erase(iter);
            m_uiCounter--;
        }
    }
}

