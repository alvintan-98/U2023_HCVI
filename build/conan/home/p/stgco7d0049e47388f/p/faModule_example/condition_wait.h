#ifndef _CUST_CONDITION_WAIT_INCLUDED_

/*********************************************************************
CustConditionWaitObject is a singleton used to do a condtional wait between threads.
The calling thread use setupCondition() to setup and initialize the mutex and conditional 
variable.  It will then call the other thread (thread B) and then wait for thread 
B to finish by calling waitForCondition(). When thread B finishses it's work it will call
sendConditionComplete() which will signal the calling thread to unblock and continue.

To compile include this .h in the code for the calling thread and thread B.
This file is made with the definitions inlined in the class declaration so a singleton
is created between the threads that are using it.
*********************************************************************/

#define RUN_CODE 1

// Using pthread implementation because c++11 not in CURI yet.

#include <pthread.h>

struct CustMutexLock
{
    CustMutexLock(pthread_mutex_t & mutex) : m_mutex(mutex)
    {
	    pthread_mutex_lock(&m_mutex);
    }
    ~CustMutexLock()
    {
	    pthread_mutex_unlock(&m_mutex);
    }
    pthread_mutex_t & m_mutex;
};


class CustConditionWaitObject
{
private:
    pthread_mutex_t m_condMutex;
    pthread_cond_t m_wakeUp;
    bool m_goAway;
    bool m_taskComplete;

    CustConditionWaitObject()
    {
        m_taskComplete = true;
        m_goAway = true;
    }

    CustConditionWaitObject(CustConditionWaitObject const &) /*= delete */;
    CustConditionWaitObject(CustConditionWaitObject &) /*= delete*/;

 public:
    static CustConditionWaitObject & GetInstance()
    {
        static CustConditionWaitObject * instance = new CustConditionWaitObject();
        return *instance;
    }

    void ExitConditionEarly()
    {
#if RUN_CODE
        if(m_taskComplete == true) return;
        m_taskComplete = true;
        m_goAway = true;
        pthread_cond_signal(&m_wakeUp);
#endif
    }

    
    /* setupCondition will setup a condition variable
       and wait for the action to occur before continuing.
    */ 
    void setupCondition()
    {
#if RUN_CODE
        // if (m_taskComplete == false)
        // throw std::runtime_error("Already waiting for another condition");

        m_taskComplete = false;
        m_goAway = false;
        int condErrn = pthread_cond_init(&m_wakeUp, 0);
        int mutexErrn = pthread_mutex_init(&m_condMutex, 0);
        // std::cout << "condErrn: " << condErrn << std::endl;
        // std::cout << "mutexErrn: " << mutexErrn << std::endl;
#endif
    }

    /* waitForCondition will wait for the condition variable to be set 
       from the action.
    */ 
    void waitForCondition()
    {
#if RUN_CODE
        // lock the block and wait for the signal from the other thread.
        CustMutexLock mtx(m_condMutex);
    
        // We need a while loop just in case the wait has a spurrious
        // return (which may occur according to the manual).
        while (m_taskComplete == false) {
            // Are we done yet?
            if (m_goAway)
                return;  // get out of here is shutting down.

            // Wait for something to happen.
            int waitErrn = pthread_cond_wait(&m_wakeUp, &m_condMutex);
            std::cout << "waitErrn: " << waitErrn << std::endl;
        }
#endif
    }

    /* sendConditionComplete will set the condtion variable to contiue.
    */ 
   void sendConditionComplete()
   {
#if RUN_CODE
        CustMutexLock mtx(m_condMutex);

        m_taskComplete = true;
        int sigErrn = pthread_cond_signal(&m_wakeUp);
        std::cout << "sigErrn: " << sigErrn << std::endl;
#endif
    }
};



#define _CUST_CONDITION_WAIT_INCLUDED_
#endif // _CUST_CONDITION_WAIT_INCLUDED_
