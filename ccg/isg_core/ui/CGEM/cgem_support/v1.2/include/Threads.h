#ifndef Threads_h_included
#define Threads_h_included

//-----------------------------------------------------------------------------
//
//  Workfile:       Threads.h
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
//  Description:    Win/Linux Threads and synchronization objects. 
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

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#ifdef WIN32
    #ifdef CGEMAPI_EXPORTS
        #define CGEMAPI_API __declspec(dllexport)
    #else
        #define CGEMAPI_API __declspec(dllimport)
    #endif
#else
    #define CGEMAPI_API
#endif

#ifdef WIN32
    #include <windows.h>
    #include <process.h>
#else
    #include <pthread.h>
	#include <semaphore.h>
    #include <time.h>
    #include <unistd.h>
#endif

#ifdef WIN32
	#pragma warning( disable : 4290 )
    #pragma warning (disable : 4251)
#endif

#include <list>

#define THREAD_RESULT_UNDEF   -1

#define TMGR "THREADMGR"

#ifndef WIN32
    #define INFINITE 0xFFFFFFFF 
#endif


/**
* Timeout value in milliseconds, used to define the how often the garbage
* collector should be activated to check for the finished threads that 
* can be deleted
*/
#define GARB_COLL_TIMEOUT 10

/**
* Maximum number of simultaneously working threads, controlled by 
* thread manager.
*/
#define MAX_THREADS 100

/**
* Synchronization and thread objects thrown exception classes.
*/
namespace SyncError
{
    /**
    * Synchronization and thread objects exception base class.
    */
    class SyncError{};
    
    /**
    * Thread object creation exception.
    */
    class ThreadCreationError:public SyncError{};

    /**
    * Event object creation exception.
    */
    class EventCreationError:public SyncError{};

    /**
    * Mutex object creation exception.
    */
    class MutexCreationError:public SyncError{};

    /**
    * Semaphore object creation exception.
    */
    class SemaphoreCreationError:public SyncError{};
};


/**
* Class represents the cross-platform event object used 
* to synchronize different threads.
*/
class CGEMAPI_API Event
{
public:
    
    /**
    * Constructor
    *
    * @param    bWakeAllWaitableThreads true if signal of event
    *           should wake up all waiting threads, false
    *           otherwise.
    *
    * @throws   SyncError::EventCreationError.
    */
    Event(bool bWakeAllWaitableThreads = false) throw 
        (SyncError::EventCreationError);
    
    /**
    * Destructor
    */
    virtual ~Event();
    
    /**
    * Locks the thread until the event is signaled.
    *
    * @param    uiTimeOut thread lock timeout value in milliseconds.
    *
    * @return   true if event is signaled within timeout, false 
    *           otherwise.
    */
    bool wait(unsigned int uiTimeOut = INFINITE);

    /**
    * Signals event so the locked thread(s) can continue their execution.
    *
    * @return   true if event is signaled successfully, false
    *           otherwise.
    */
    bool signal();

private:
    bool m_bWakeAllWaitableThreads;

#ifdef WIN32    
    HANDLE m_hObject;
#else
    pthread_cond_t m_cond;
    pthread_mutex_t m_condMutex;
#endif
};

/**
* Class represents cross-platform mutex object which provides
* mutually exclusive access to the shared resources for 
* different threads.
*/
class CGEMAPI_API Mutex
{
public:
    
    /**
    * Constructor.
    *
    * @throws   SyncError::MutexCreationError.
    */
    Mutex() throw (SyncError::MutexCreationError);

    /**
    * Destructor
    */
    virtual ~Mutex();
    
    /**
    * Gains exclusive access to the resource (locks resource).
    *
    * @return   true if successful, false otherwise.
    */
    bool lock();

    /**
    * Releases (unlocks) the resource, so other threads can gain
    * exclusive access to the resource.
    *
    * @return   true if successful, false otherwise.
    */
    bool unlock();

private:

#ifdef WIN32    
    HANDLE m_hObject;
#else
    pthread_mutex_t m_Mutex;
#endif
};

/**
* Class represents cross-platform semaphore object which 
* allows a limited number of threads in one or more processes 
* to access a resource.
*/
class CGEMAPI_API Semaphore
{
public :
    
    /**
    * Constructor.
    *
    * @param    uiValue maximal number of threads that can access 
    *           to a resource.
    *
    * @throws   SyncError::SemaphoreCreationError.
    */
	Semaphore(unsigned int uiValue = 1) throw 
        (SyncError::SemaphoreCreationError);
   
    /**
    * Destructor
    */
	virtual ~Semaphore();

    /**
    * Gains access to the resource (locks resource).
    *
    * @return   true if successful, false otherwise.
    */
	bool lock();

    /**
    * Releases (unlocks) the resource.
    *
    * @return   true if successful, false otherwise.
    */
	bool unlock();

#ifdef WIN32    
    HANDLE m_hObject;
#else
    sem_t m_Sem;
#endif
};

/**
* Thread function prototype.
*/
typedef int (*PTH_START)(void*, Event*);

/**
* Class represents cross-platform thread object.
*/
class CGEMAPI_API Thread
{
public:

    /**
    * Constructor.
    *
    * @param    ThreadFunction address of thread function.
    *           The thread function should be declared as 
    *           int FunctionName(void* pFunctionParam, 
    *                            Event* pTerminateEvent = NULL);
    *
    * @param    pFunctionParam pointer to user defined
    *           data(usually structure or class) that should be 
    *           passed to the thread function.
    *
    * @param    pTerminateEvent pointer to Event object used to 
    *           terminate a thread if it is designed to perform 
    *           an infinite loop.
    *
    * @throws   SyncError::SyncError exception.
    */
    Thread(PTH_START ThreadFunction, void* pFunctionParam, 
        Event* pTerminateEvent = NULL) throw (SyncError::SyncError);
    
    /**
    * Destructor.
    */
    virtual ~Thread();
    
    /**
    * Wait until thread is finished.
    *
    * @return   true if successful, false otherwise.
    */
    bool lock();

    /**
    * Checks if thread is finished.
    *
    * @return   true if thread is finished, false otherwise.
    */
    bool isFinished();

    /**
    * Gets the result code of thread, can be analyzed if 
    * thread exits.
    *
    * @return   an integer, represents thread function exit code
    *           (status).
    */
    int getThreadResultCode();

    /**
    * Suspends the execution of the current thread for specified amount
    * of time (in milliseconds).
    *
    * @param    uiTimeOuts an integer, represents amount of time 
    *           (in milliseconds) during which the current thread 
    *           should be suspended. 
    */
    static void sleep(unsigned int uiTimeOut);

	static bool isThreadInactive(Thread* pThread);


    Event* getTerminationEvent()
    {
        return m_data.m_TerminateEvent;
    }
    
private:

    struct td
    {
        int         m_iThreadResult;
        bool        m_bIsFinished;
        bool        m_bEventAlloc;
        void*       m_pParam;
        Event*      m_TerminateEvent;
        PTH_START   m_func;
    }m_data;

#ifdef WIN32    
    static unsigned int __stdcall fnThreadFunction(void* pvParam);
    unsigned int    m_ThreadId;
    HANDLE          m_hObject;
#else
    static void*    fnThreadFunction(void* pvParam);
    pthread_t       m_thread;
    bool            m_bAlreadyJoined;
#endif

};

/**
* Predefined types of threads, that may be created by thread manager
*/
enum ThreadType
{
	Type01,
	Type02,
	Type03
};

/**
* Structure, used to keep information about a certain thread object
*/
struct ThreadStruct
{
	Thread* pThread;
	ThreadType type;
};

typedef std::list<ThreadStruct*> ListThread;

/**
* Class represents cross-platform thread manager, which allows
* performing of centralized control on creation and 
* destruction of threads.
*/
class CGEMAPI_API ThreadMgr
{
public:
    
    /**
    * Constructor.
    */
    ThreadMgr(bool bRunGarbageCollector = true) throw (SyncError::SyncError);
    
    /**
    * Destructor.
    */
    virtual ~ThreadMgr();
    
    /**
    * Runs a thread, that will be deleted automatically after completeion.
    */
    void BeginThread(ThreadType type, PTH_START ThreadFunction, 
		void* pFunctionParam, Event* pTerminateEvent = NULL) throw 
        (SyncError::SyncError);

    /**
    * Runs a thread, which will be later deleteted by user application
    */
    Thread* BeginWaitThread(PTH_START ThreadFunction, 
		void* pFunctionParam, Event* pTerminateEvent = NULL) throw 
        (SyncError::SyncError);

    bool isThreadExist(Thread* pThread);

private:
    static int GarbageCollectorThread(void* pvParam, Event* pEvent = NULL);
	void cleanFinishedThreads();
    
    ListThread m_lstThreads;
    Mutex m_mutexThreads;
    Thread* m_pGarbageCollector;
    Event m_evtGarbageCollector;
	static Semaphore* s_psemTType01;
	static Semaphore* s_psemTType02;
	static Semaphore* s_psemTType03;
	static unsigned int s_uiCounter;
	bool m_bIsExit;
	bool m_bRunGarbageCollector;
    unsigned int m_uiThreadCount;
	unsigned int m_uiMaxThreadCount;
};
    
#endif //THREADS_H_INCLUDED

