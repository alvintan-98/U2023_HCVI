/*
 * Copyright (c) 1999-2004 Ed Dean
 * All Rights Reserved
 *
 * This software has been provided as part of an overall software project
 * to StepTech Inc. of Hopkington Mass and LTX of Westwood Mass through a software license.
 *
 * This copyright may not be removed or altered in any way.
 */

#ifndef __Thread_h__
#define __Thread_h__


#include <vector>
#include <deque>
#ifdef WIN32
#include <process.h>
#else
#include <pthread.h>
#include <unistd.h>
#include <signal.h>
#define GetCurrentThreadId         pthread_self
#endif

#include "CritSec.h"
#ifndef CREATE_SUSPENDED
#define CREATE_SUSPENDED            0x00000004
#endif

#ifdef WS6
using std::string;
using std::deque;
using std::vector;
#else
using namespace std;
#endif


class ClassUtilsExport ThreadMsg
{
 public:
	
     ThreadMsg(const ThreadMsg &tm);
     ThreadMsg(signed int code = 0, void *arg = (void *)0);
	
     signed int   Code(void) const { return m_code; }
     void * Arg (void) const { return m_arg;  }
	
     const ThreadMsg &operator=(const ThreadMsg &tm);
	
 private:
	
     void Init(void);
	
     signed int  m_code;
     void *m_arg;
};

extern bool ClassUtilsExport 
operator<(const ThreadMsg &a, const ThreadMsg &b);

extern bool ClassUtilsExport 
operator<=(const ThreadMsg &a, const ThreadMsg &b);

extern bool ClassUtilsExport 
operator>(const ThreadMsg &a, const ThreadMsg &b);

extern bool ClassUtilsExport 
operator>=(const ThreadMsg &a, const ThreadMsg &b);

extern bool ClassUtilsExport 
operator==(const ThreadMsg &a, const ThreadMsg &b);

extern bool ClassUtilsExport 
operator!=(const ThreadMsg &a, const ThreadMsg &b);

#define THREAD_RUNNING    -10
#define THREAD_ABORTCODE  -14
#define THREAD_NOTSTARTED -15

class ClassUtilsExport Thread
{
 public:
    
     Thread ();
	
     virtual ~Thread();
	
     signed int  ExitCode  (void);
	
     // non-zero success
     bool  Terminate (signed int exitCode);


     virtual void  DoFunction   (void);
	

	
     // copies the message queue into the ptr (if supplied);
     // then clears the current message queue;
     void          GetThreadMsgDeque   (deque<ThreadMsg> *que);
	
     void          AddThreadMsg        (const ThreadMsg  &tm);
	
 protected:
	
     CriticalSection  m_criticalSection;
     deque<ThreadMsg> m_threadMsgQueue;
	
 private:
    
     void Init(void);
	
     int              m_suspendCount;
     bool             m_exited;
     int              m_exitCode;
	
#ifdef WIN32
     void            *m_hThreadHandle;
     unsigned int     m_threadID;
#else
     pthread_attr_t  *m_hThreadHandle;
     pthread_t        m_threadID;
#endif
	
     bool             m_delete;
     signed int             m_lastError;
};

template <class T> class ThreadList : public vector<T *>
{
 public:
	
     ThreadList() { Init(); }
     ThreadList(unsigned int nThreads)
	  { 
	       Init(); 
		
	       ThreadCount(nThreads);
	  }
	
     ~ThreadList() 
	  { 
	       RemoveAll(); 
	  }
	
     void ThreadCount(int nThreads)
	  {
#ifndef WIN32
	       // block signals for children, so that the main thread can be signal catcher
	       sigset_t blockmask;
	       sigset_t oblockmask;
		
	       signal(SIGPIPE, SIG_IGN);
	       sigemptyset(&blockmask);
	       sigemptyset(&oblockmask);
		
	       sigaddset(&blockmask, SIGHUP);
	       sigaddset(&blockmask, SIGINT);
	       sigaddset(&blockmask, SIGQUIT);
	       sigaddset(&blockmask, SIGTERM);
	       sigaddset(&blockmask, SIGSTOP);
	       sigaddset(&blockmask, SIGCONT);
		
	       pthread_sigmask(SIG_BLOCK, &blockmask, &oblockmask);
#endif
	       if (this->size())
	       {
		    RemoveAll();
	       }
		
	       this->reserve(nThreads);
		
	       // create new threads on non-win32 systems this is done in Thread::Resume!
	       unsigned int i = 0;
	       for(i = 0; i < nThreads; i++)
	       {
		    push_back(new T);
	       }
#if  0
	       // reset signals
	       pthread_sigmask(SIG_SETMASK, &oblockmask, NULL);
#endif
	  }
	
     signed int ResumeAll(void)
	  {
	       typename vector<T *>::iterator p;
	       if (this->size())
	       {
		    p = this->begin(); 
		    do { 
			 if (*p) {
			      signed int ret = (*p)->Resume();
			      if (ret != 0) return ret;
			 }
			 p++;
		    } while (p != this->end()); 
	       }
	       return 0;
	  }
	
     signed int Resume(int n)
	  {
	       if (n < this->size())
	       {
		    typename vector<T *>::iterator p;
		    int i = 0;
		    p = this->begin();
		    while (p != this->end() && i < n)
		    {
			 p++; i++;
		    } 
		    if (p != this->end() && i == n)
		    {
			 if (*p) return (*p)->Resume();
		    }
	       }
	       return 0;
	  }
	
     void SuspendAll(void)
	  {
	       typename vector<T *>::iterator p;
	       if (this->size())
	       {
		    p = this->begin(); 
		    do { 
			 if (*p) (*p)->Suspend();
			 p++;
		    } while (p != this->end()); 
	       }
	  }
	
     signed int Suspend(int n)
	  {
	       if (n < this->size())
	       {
		    typename vector<T *>::iterator p;
		    int i = 0;
		    p = this->begin();
		    while (p != this->end() && i < n)
		    {
			 p++; i++;
		    } 
		    if (p != this->end() && i == n)
		    {
			 if (*p) return (*p)->Suspend();
		    }
	       }
	       return 0;
	  }
	
     void TerminateAll(signed int exitCode)
	  {
	       typename vector<T *>::iterator p;
	       if (this->size())
	       {
		    p = this->begin(); 
		    do { 
			 if (*p) (*p)->Terminate(exitCode);
#ifdef WIN32
			 Sleep(100);
#endif
			 p++;
		    } while (p != this->end()); 
	       }
	  }
	
     signed int Terminate(int n, signed int exitCode)
	  {
	       if (n < this->size())
	       {
		    typename vector<T *>::iterator p;
		    int i = 0;
		    p = this->begin();
		    while (p != this->end() && i < n)
		    {
			 p++; i++;
		    } 
		    if (p != this->end() && i == n)
		    {
			 if (*p) return (*p)->Terminate(exitCode);
		    }
	       }
	       return 0;
	  }
	
     unsigned int WaitForAll(bool          waitForAll   = 1, 
			      unsigned int milliseconds = 0xFFFFFFFF,
			      bool          lookForMsg   = 0)
	  {
	       unsigned int n  = this->size();
	       signed int          rc = 0;
		
	       if (n)
	       {
		    unsigned int i = 0;
#ifdef WIN32
		    void        **handles = new void *[n];
#else
		    pthread_t    *handles = new pthread_t[n];
#endif
		    typename vector<T *>::iterator p;
			
		    p = this->begin(); 
		    do { 
			 if (*p) 
			 {
					
			      handles[i++] = 
#ifdef WIN32
				   (*p)->ThreadHandle();
#else
			      (*p)->ThreadID();
#endif
			 }
			 p++; 
		    } while (p != this->end()); 
			
		    if (i)
		    {
#ifdef WIN32
			 if (lookForMsg)
			 {
			      rc = MsgWaitForMultipleObjects(i,
							     handles,
							     waitForAll,
							     milliseconds,
							     QS_ALLEVENTS);
			 }
			 else
			 {
			      rc = WaitForMultipleObjects(i,
							  handles,
							  waitForAll,
							  milliseconds);
			 }
#else
			 for(i = 0; i < n; i++)
			 {
			      pthread_join(handles[i], NULL);
			 }
#endif
		    }
		    delete handles;
			
	       }
	       return rc;
	  }
	
     typename vector<T *>::iterator Remove(int n)
	  {
	       typename vector<T *>::iterator p;
	       if (n < this->size()) {
		    int i = 0;
		    p = this->begin();
		    while (p && p != this->end() && i < n) {
			 p++; i++;
		    } 
		    if (p && p != this->end() && i == n) {
			 if (*p)  {
			      (*p)->MarkForDelete();
			      delete *p;
			      *p = 0;
			 }
			 return erase(p);
		    }
	       }
	       return this->end();
	  }
	
     void RemoveAll(void)
	  {
	       typename vector<T *>::iterator p;
		
	       if (this->size()) {
		    p = this->begin(); 
		    do { 
			 if (*p) {
			      (*p)->MarkForDelete();
			      delete *p;
			      *p = 0;
			 }
			 p++;
		    } while (p != this->end()); //p!=NULL removed for gcc 2.3.3
		    this->clear();
	       }
	  }
	
 private:
	  
     void Init(void) 
	  { 
	  }
	  
     deque<ThreadMsg> m_threadMsgQueue;
	  
};

#endif