//-----------------------------------------------------------------------------
//
//  Workfile:       Threads.cpp
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia 2004
//
//  Version:        1.0
//
//  Date:           31/3/2004
//
//  Author:         Armen Margaryan
//
//  Description:    Win/Linux Threads and synchronization objects 
//
//-----------------------------------------------------------------------------
//
//  Modification history:
//
//  Date:           31/3/2004
//  Author:         Armen Margaryan
//  Comment:        Initial submission
//
//-----------------------------------------------------------------------------

#include <cassert>
#include <sys/timeb.h>
#include "Threads.h"

Semaphore*      ThreadMgr::s_psemTType01 = NULL;
Semaphore*      ThreadMgr::s_psemTType02 = NULL;
Semaphore*      ThreadMgr::s_psemTType03 = NULL;
unsigned int    ThreadMgr::s_uiCounter = 0;

Thread::Thread(PTH_START ThreadFunction,void* pFunctionParam, 
               Event* pTerminateEvent)
throw (SyncError::SyncError)
{
    
    m_data.m_iThreadResult  = THREAD_RESULT_UNDEF;
    m_data.m_func           = ThreadFunction;
    m_data.m_pParam         = pFunctionParam;
    m_data.m_bIsFinished    = false;
    m_data.m_bEventAlloc    = false;
    
    if (pTerminateEvent == NULL)
    {
        m_data.m_bEventAlloc = true;
        m_data.m_TerminateEvent = new Event();
        if (m_data.m_TerminateEvent)
        {
            m_data.m_bEventAlloc = true;
        }
        else
        {
            throw SyncError::EventCreationError();
        }
    }
    else
    {
        m_data.m_TerminateEvent = pTerminateEvent;
    }
    

    //m_data.m_TerminateEvent = pTerminateEvent;
    
#ifdef WIN32
    m_hObject = NULL;
    m_hObject = (void*)_beginthreadex(NULL, 
        0, fnThreadFunction, &m_data, 0, &m_ThreadId);
    
    if (!m_hObject)
    {
        throw SyncError::ThreadCreationError(); 
    }
#else
    m_bAlreadyJoined        = false;
    
    // For portability, explicitly create Threads in a joinable state
    // so that they can be joined later.
    pthread_attr_t  attr;
    pthread_attr_init(&attr);
    pthread_attr_setdetachstate(&attr, PTHREAD_CREATE_JOINABLE);

    int iRet = pthread_create(&m_thread, &attr, 
        fnThreadFunction, &m_data);

    //pthread_attr_destroy(&attr);
    
    if (iRet)
    {
        throw SyncError::ThreadCreationError();
    }
#endif
}

Thread::~Thread()
{
#ifdef WIN32

    
    //we need to be sure that the thread is finished 
    if (!m_data.m_bIsFinished)
    {
        //we are going to terminate the thread gracefully
        if (m_data.m_TerminateEvent)
        {
            m_data.m_TerminateEvent->signal();
        }
    }
    
    //then we wait on thread to ensure it is exited
    lock();

    //and finally we suppose that the thread is finished
    CloseHandle(m_hObject);
    
    m_data.m_bIsFinished = true;
    
#else
    
    if (m_data.m_TerminateEvent)
    {    
        m_data.m_TerminateEvent->signal();
    }
    
    
    //because we created the thread as joinable, we need to 
    //perform a lock(join) on it
    lock();
    
    m_data.m_bIsFinished = true;
    
#endif

    
    if (m_data.m_bEventAlloc)
    {
        delete m_data.m_TerminateEvent;
		m_data.m_TerminateEvent = NULL;
    }
}

bool Thread::lock()
{
    bool bRet = false;
#ifdef WIN32
    
    DWORD dwExitCode;
    BOOL bResult = GetExitCodeThread(m_hObject, &dwExitCode);
    if (bResult)
    {
        if (dwExitCode == STILL_ACTIVE)
        {
            if(WaitForSingleObject(m_hObject, INFINITE) == WAIT_OBJECT_0)
            {
                bRet = true;
            }
        }
    }
#else
    if(!m_bAlreadyJoined)
    {
        if(pthread_join(m_thread, NULL) == 0)
        {
            m_bAlreadyJoined = true;
            bRet = true;
        }
    }
#endif   
    return bRet;
}


#ifdef WIN32
unsigned int __stdcall Thread::fnThreadFunction(void* pvParam)
#else
void* Thread::fnThreadFunction(void* pvParam)
#endif
{
    td* pTD = (td*)pvParam;

    pTD->m_iThreadResult = pTD->m_func(pTD->m_pParam, 
        pTD->m_TerminateEvent);

    pTD->m_bIsFinished = true;
#ifdef WIN32
    return 0;
#else
    return NULL;
#endif
}

bool Thread::isFinished()
{
    return m_data.m_bIsFinished;
}

int Thread::getThreadResultCode()
{
    return m_data.m_iThreadResult;
}

void Thread::sleep(unsigned int nTimeOut)
{
    #ifdef WIN32   
        Sleep(nTimeOut);
    #else
        usleep(nTimeOut * 1000);
    #endif
}

bool Thread::isThreadInactive(Thread* pThread)
{
	bool bRet = false;

	if((pThread != NULL && pThread->isFinished()) ||
		(pThread == NULL))
	{
		bRet = true;
	}	
	
	return bRet;
}

ThreadMgr::ThreadMgr(bool bRunGarbageCollector)
throw (SyncError::SyncError)
{
    m_uiThreadCount = 0;
    m_bIsExit = false;
    
    m_pGarbageCollector = NULL;

    m_bRunGarbageCollector = bRunGarbageCollector;
       
    if(m_bRunGarbageCollector)
    {
        m_pGarbageCollector = new Thread(GarbageCollectorThread, 
            this, &m_evtGarbageCollector);
    }
    
    //in the future possibly we have an array of semaphores 
    //now only 3 types of threads can be handled by thread manager

    if (s_psemTType01 == NULL &&
        s_psemTType02 == NULL &&
        s_psemTType03 == NULL)
    {
        try 
        {
            s_psemTType01 = new Semaphore(MAX_THREADS);
            s_psemTType02 = new Semaphore(MAX_THREADS);
            s_psemTType03 = new Semaphore(MAX_THREADS);
        }
        catch(SyncError::SyncError)
        {
            if (s_psemTType01)
			{
                delete s_psemTType01;
				s_psemTType01 = NULL;
			}

            if (s_psemTType02)
			{
                delete s_psemTType02;
				s_psemTType02 = NULL;
			}

            if (s_psemTType03)
			{
                delete s_psemTType03;
				s_psemTType03 = NULL;
			}

            if(m_pGarbageCollector)
            {
                m_bIsExit = true;
                delete m_pGarbageCollector;
				m_pGarbageCollector = NULL;
            }

            throw;
        }
    }
    s_uiCounter++;
}


ThreadMgr::~ThreadMgr()
{
    m_bIsExit = true;

    if(m_pGarbageCollector)
    {
        delete m_pGarbageCollector; 
		m_pGarbageCollector = NULL;
    }
   
    m_mutexThreads.lock();

    ListThread::iterator iter;
    for (iter = m_lstThreads.begin(); iter != m_lstThreads.end(); ++iter)
    {
        ThreadStruct* pThStruct = (*iter);  
        Thread* pThread = pThStruct->pThread;
        delete pThread;
		pThread = NULL;
        delete pThStruct;
		pThStruct = NULL;
        iter = m_lstThreads.erase(iter);
    }
    
    s_uiCounter--;

    if (s_uiCounter == 0)
    {
        //the last object remains, deleting all semaphores
        delete s_psemTType01;
		s_psemTType01 = NULL;
        delete s_psemTType02;
		s_psemTType02 = NULL;
        delete s_psemTType03;
		s_psemTType03 = NULL;
    }

    m_mutexThreads.unlock();
}

void ThreadMgr::BeginThread(ThreadType type,
                            PTH_START ThreadFunction, 
                            void* pFunctionParam, 
                            Event* pTerminateEvent)
throw (SyncError::SyncError)
{
    //Thread* pThread = NULL;
    if (!m_bIsExit)
    {
        m_mutexThreads.lock();
        
        if (m_bRunGarbageCollector)
        {
            if (type == Type01)
            {
                s_psemTType01->lock();
            }
            else if(type == Type02)
            {
                s_psemTType01->lock();
            }
            else if(type == Type03)
            {
                s_psemTType01->lock();
            }
        }
        else
        {
            cleanFinishedThreads(); 
        }

                                
        ThreadStruct* pThStruct = new ThreadStruct;
        memset(pThStruct, 0, sizeof(ThreadStruct));
        
        pThStruct->pThread = new Thread(ThreadFunction, pFunctionParam, 
            pTerminateEvent);
        pThStruct->type  = type;

        m_uiThreadCount++;
        m_lstThreads.push_back(pThStruct);
        
        m_mutexThreads.unlock();
    }
}

Thread* ThreadMgr::BeginWaitThread(PTH_START ThreadFunction, 
                                   void* pFunctionParam, 
                                   Event* pTerminateEvent) 
throw (SyncError::SyncError)
{
    Thread* pThread = NULL;
    if (!m_bIsExit)
    {
        pThread = new Thread(ThreadFunction, pFunctionParam, pTerminateEvent);
    }

    return pThread;
}

void ThreadMgr::cleanFinishedThreads()
{
 
    m_mutexThreads.lock();

    ListThread::iterator iter;
    for (iter = m_lstThreads.begin(); iter != m_lstThreads.end(); ++iter)
    {
        ThreadStruct* pThStruct = (*iter);  
        if (pThStruct)
        {
            Thread* pThread = pThStruct->pThread;
            ThreadType type = pThStruct->type;
            if (pThread)
            {
                if (pThread->isFinished())
                {
                    m_uiThreadCount--;

                    delete pThread;
                    delete pThStruct;
					pThread = NULL;
					pThStruct = NULL;
                    iter = m_lstThreads.erase(iter);

                    if (m_bRunGarbageCollector)
                    {
                        if (type == Type01)
                            s_psemTType01->unlock();
                        else if (type == Type02)
                            s_psemTType01->unlock();
                        else if (type == Type03)
                            s_psemTType01->unlock();
                        else
                        {
                            //other types processing goes here if any
                        }
                    }
                }
            }
        }
    }

    m_mutexThreads.unlock();
}

bool ThreadMgr::isThreadExist(Thread* pThread)
{
    bool bRet = false;

    if (m_bRunGarbageCollector)
    {
        m_mutexThreads.lock();
    }
    
    ListThread::iterator iter;
    for (iter = m_lstThreads.begin(); iter != m_lstThreads.end(); ++iter)
    {
        if((*iter)->pThread == pThread)
        {
            bRet = true;
            break;
        }
    }
    if (m_bRunGarbageCollector)
    {
        m_mutexThreads.unlock();
    }

    return bRet;
}

int ThreadMgr::GarbageCollectorThread(void* pvParam, Event* pEvent)
{
    ThreadMgr* pMgr = (ThreadMgr*)pvParam;
    assert(pMgr);

    while (!pMgr->m_bIsExit)
    {
        pMgr->cleanFinishedThreads();
        
        //wait for terminate event
        pEvent->wait(GARB_COLL_TIMEOUT);
    }
    return 0;
}

Event::Event(bool bWakeAllWaitableThreads)
throw (SyncError::EventCreationError)
{
    m_bWakeAllWaitableThreads = bWakeAllWaitableThreads;
#ifdef WIN32
    if (bWakeAllWaitableThreads)
    {
        m_hObject = CreateEvent(NULL, TRUE, FALSE, NULL);
    }
    else
    {
        m_hObject = CreateEvent(NULL, FALSE, FALSE, NULL);
    }

    if (m_hObject == NULL)
        throw SyncError::EventCreationError();   
#else
    int iRet = 0;
    iRet = pthread_mutex_init(&m_condMutex, NULL);
    if (iRet != 0)
        throw SyncError::MutexCreationError();   
    
    iRet = pthread_cond_init(&m_cond, NULL);
    if (iRet != 0)
        throw SyncError::EventCreationError();   
#endif

}

Event::~Event()
{
#ifdef WIN32
    CloseHandle(m_hObject);
#else
    int iRet = 0;
    pthread_mutex_destroy(&m_condMutex);
    iRet = pthread_cond_destroy(&m_cond);
    if(iRet)
    {
        perror("error in pthread_cond_destroy, probably busy");
    }
#endif
}

bool Event::wait(unsigned int uiTimeOut)
{
    bool bRet = false;
#ifdef WIN32
    if (WaitForSingleObject(m_hObject, uiTimeOut) == WAIT_OBJECT_0)
    {
        bRet = true;
    }
#else
    pthread_mutex_lock(&m_condMutex);

    int iRet = 0;
    if (uiTimeOut == INFINITE)
    {
        iRet = pthread_cond_wait(&m_cond, &m_condMutex);   
    }
    else
    {
        struct timeb tNow;
        struct timespec tTimeout;
        
        unsigned int uiSeconds = uiTimeOut / 1000;
        unsigned int uiMilliseconds =  uiTimeOut % 1000;

        ftime(&tNow);

        tNow.time += uiSeconds;
        tNow.millitm += uiMilliseconds;

        if(tNow.millitm > 999)
        {
            tNow.millitm -= 1000;
            tNow.time++;
        }
        
        tTimeout.tv_sec     = tNow.time;
        tTimeout.tv_nsec    = tNow.millitm * 1000000;

        iRet = pthread_cond_timedwait(&m_cond, &m_condMutex, &tTimeout);
    }
    if (iRet == 0)
    {
        bRet = true;
    }
    pthread_mutex_unlock(&m_condMutex);
#endif

    return bRet;
}

bool Event::signal()
{

#ifdef WIN32
    BOOL bRet;
    if (m_bWakeAllWaitableThreads)
    {
        //bRet = PulseEvent(m_hObject);
        bRet = SetEvent(m_hObject);
    }
    else
    {
        bRet = SetEvent(m_hObject);
    }

    return (bRet) ? true:false;
#else
    int iRet;
    //pthread_mutex_lock(&m_condMutex);
    
    if (m_bWakeAllWaitableThreads)
    {
        iRet = pthread_cond_broadcast(&m_cond);
    }
    else
    {
        iRet = pthread_cond_signal(&m_cond);
    }
    //pthread_mutex_unlock(&m_condMutex);

    return (iRet) ? false:true;
#endif
    
}

Mutex::Mutex()
throw (SyncError::MutexCreationError)
{
#ifdef WIN32
    m_hObject = CreateMutex(NULL, FALSE, NULL);
    if (m_hObject == NULL)
        throw SyncError::MutexCreationError();   
#else

    /*
    pthread_mutexattr_t attr;
    pthread_mutexattr_init(attr);
    pthread_mutexattr_settype(attr, PTHREAD_MUTEX_RECURSIVE);
    int iRet = pthread_mutex_init(&m_Mutex, attr);
    */

    int iRet = pthread_mutex_init(&m_Mutex, NULL);
    if (iRet != 0)
        throw SyncError::MutexCreationError();
#endif

}

Mutex::~Mutex()
{
#ifdef WIN32
    CloseHandle(m_hObject);
#else
    pthread_mutex_destroy(&m_Mutex);
#endif
}

bool Mutex::lock()
{
    bool bRet = false;
#ifdef WIN32
    if (WaitForSingleObject(m_hObject, INFINITE) == WAIT_OBJECT_0)
    {
        bRet = true;
    }
#else
    if (pthread_mutex_lock(&m_Mutex) == 0)
    {
        bRet = true;
    }
#endif

    return bRet;
}

bool Mutex::unlock()
{
    bool bRet = false;
#ifdef WIN32
    if(ReleaseMutex(m_hObject))
    {
        bRet = true;
    }
#else
    if (pthread_mutex_unlock(&m_Mutex) == 0)
    {
        bRet = true;
    }
#endif

    return bRet;
}

Semaphore::Semaphore(unsigned int uiValue)
throw (SyncError::SemaphoreCreationError)
{
#ifdef WIN32
    m_hObject = CreateSemaphore(NULL, uiValue, uiValue, NULL);
    if (m_hObject == NULL)
        throw SyncError::SemaphoreCreationError();   
#else

    int iRet = 0;
    iRet = sem_init(&m_Sem, 0, uiValue);
    if (iRet != 0)
        throw SyncError::SemaphoreCreationError();
#endif

}

Semaphore::~Semaphore()
{
#ifdef WIN32
    CloseHandle(m_hObject);
#else
    sem_destroy(&m_Sem);
#endif
}

bool Semaphore::lock()
{
    bool bRet = false;
#ifdef WIN32
    if (WaitForSingleObject(m_hObject, INFINITE) == WAIT_OBJECT_0)
    {
        bRet = true;
    }
#else
    if (sem_wait(&m_Sem) == 0)
    {
        bRet = true;
    }
#endif

    return bRet;
}

bool Semaphore::unlock()
{
    bool bRet = false;
#ifdef WIN32
    if(ReleaseSemaphore(m_hObject, 1, NULL))
    {
        bRet = true;
    }
#else
    if (sem_post(&m_Sem) == 0)
    {
        bRet = true;
    }
#endif

    return bRet;
}

