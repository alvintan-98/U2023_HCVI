/*
 * Copyright (c) 1999-2004 Ed Dean
 * All Rights Reserved
 *
 * This software has been provided as part of an overall software project
 * to StepTech Inc. of Hopkington Mass and LTX of Westwood Mass through a software license.
 *
 * This copyright may not be removed or altered in any way.
 */

#include "Thread.h"
#include <stdio.h>

#define _SIG_THREAD_SUSPEND SIGSTOP
#define _SIG_THREAD_RESUME  SIGCONT
#define HAVE_SIGWAIT2


#include <assert.h>


ThreadMsg::ThreadMsg(const ThreadMsg &tm) 
{
     Init(); 
     *this = tm; 
}

ThreadMsg::ThreadMsg(signed int code, void *arg) 
{ 
     Init(); 
     m_code = code; 
     m_arg  = arg; 
}

const ThreadMsg &
ThreadMsg::operator=(const ThreadMsg &tm)
{
     m_code = tm.m_code; 
     m_arg  = tm.m_arg; 
     return *this;
}

void 
ThreadMsg::Init(void)
{
     m_code = 0;
     m_arg  = 0;
}


bool operator<(const ThreadMsg &a, const ThreadMsg &b)
{
     return (a.Code() < b.Code()) ? 1 : 0;
}

bool operator<=(const ThreadMsg &a, const ThreadMsg &b)
{
     return (a.Code() <= b.Code()) ? 1 : 0;
}

bool operator>(const ThreadMsg &a, const ThreadMsg &b)
{
     return (a.Code() > b.Code()) ? 1 : 0;
}

bool operator>=(const ThreadMsg &a, const ThreadMsg &b)
{
     return (a.Code() >= b.Code()) ? 1 : 0;
}

bool operator==(const ThreadMsg &a, const ThreadMsg &b)
{
     return (a.Code() == b.Code()) ? 1 : 0;
}

bool operator!=(const ThreadMsg &a, const ThreadMsg &b)
{
     return (a.Code() != b.Code()) ? 1 : 0;
}


//---------------;

Thread::Thread()
{
     Init();

     // non WIN32 can not starte suspended so we start suspended by starting the actual thread in resume

}

Thread::~Thread()
{
     if (m_delete)
     {
	  Terminate(THREAD_ABORTCODE);
	  if (m_threadID)
	  {
	       // thread had exited normally - cleanup
	       if (m_hThreadHandle) 
	       {
		    pthread_attr_destroy(m_hThreadHandle);
		    delete m_hThreadHandle;
	       }

	       m_hThreadHandle = 0;
	       m_threadID      = 0;

	  }
     }
}

// non-zero success
bool
Thread::Terminate(signed int exitCode)
{
     m_criticalSection.Enter();
     if (m_threadID && m_threadID != pthread_self())
     {
	  m_criticalSection.Leave();

#if 0
	  cerr << "Canceling thread " << m_threadID 
	       << " from thread " << pthread_self() << "\n";
#endif

	  if (!pthread_cancel(m_threadID))
	  {
#if 0
	       cerr << "Waiting for thread " << m_threadID 
		    << " from thread " << pthread_self() << "\n";
#endif

	       pthread_join(m_threadID, 0);

	       if (m_hThreadHandle) pthread_attr_destroy(m_hThreadHandle);

	       m_criticalSection.Enter();

	       if (m_hThreadHandle) delete m_hThreadHandle;
	       m_hThreadHandle = 0;
	       m_threadID      = 0;
	       m_exited        = true;
	       m_exitCode      = exitCode;
	       m_lastError     = 0;

	       m_criticalSection.Leave();
	  }
	  return 1;
     }
     else
     {
	  m_criticalSection.Leave();
     }
     return 0;
}


void  
Thread::DoFunction   (void)        
{
}



void          
Thread::AddThreadMsg        (const ThreadMsg  &tm)
{
     m_criticalSection.Enter();

     m_threadMsgQueue.push_back(tm);
     // TEMP need to signal thread??
     m_criticalSection.Leave();
}

void 
Thread::Init(void)
{
     m_hThreadHandle = 0;
     m_suspendCount  = 0;
     m_exited        = false;
     m_exitCode      = 0;
     m_threadID      = 0;
     m_delete        = 0;
     m_lastError     = 0;
}

#ifdef TEST_Thread



class Foo : public Thread
{
public:

     Foo()                 { ; }

     long DoFunction(void)
	  {
	       long n; 

	       while((n = NumThreadMsgs()) == 0) 
	       {
		    fprintf(stderr, "Thread 0x%08x waiting for messages\n", ThreadID());
		    pthread_testcancel();
		    sleep(1);
	       }
	       fprintf(stderr, "Thread 0x%08x got %ld messages\n", ThreadID(), n);

	       return 1;
	  }
};

int
main(int argc, char **argv)
{
     ThreadList<Foo> *myThreads = new ThreadList<Foo>(10);
    
     ThreadList<Foo>::iterator p;

     myThreads->ResumeAll();
     p = myThreads->begin();
     do
     {
	  ThreadMsg tm(1);
	  if (*p) (*p)->AddThreadMsg(tm);
	  p++;
     }
     while (p != myThreads->end());

     long rc = myThreads->WaitForAll();
     delete myThreads;

     return 0;
}
    
#endif
