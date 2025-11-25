/*
 * Copyright (c) 1999-2004 Ed Dean
 * All Rights Reserved
 *
 * This software has been provided as part of an overall software project
 * to StepTech Inc. of Hopkington Mass and LTX of Westwood Mass through a software license.
 *
 * This copyright may not be removed or altered in any way.
 */


#include "CritSec.h"
#include <stdlib.h>

#ifdef _CRIT_TRACE
#include "stdio.h"
#endif

#ifndef WIN32
#include <pthread.h>
#include <stdio.h>
#define EnterCriticalSection(a)    pthread_mutex_lock(a)
#define LeaveCriticalSection(a)    pthread_mutex_unlock(a)
#define DeleteCriticalSection(a)   pthread_mutex_destroy(a)
#define GetCurrentThreadId         pthread_self
#endif

#include <assert.h>

#include <cstring>


/*******************************************************/
/*******************************************************/
/*******************************************************/

CriticalSection::CriticalSection()
{

#ifdef _CRIT_TRACE
     AllocConsole();
     fprintf(stderr,
	     "%p Thread %l Creating\n",
	     this,
	     (long)GetCurrentThreadId());
#endif

     Init();

#ifdef WIN32
     InitializeCriticalSection(&m_criticalSection);
     InitializeCriticalSection(&m_master);
#else
     pthread_mutexattr_t _attr;
     pthread_mutexattr_init(&_attr);

     pthread_mutex_init(&m_criticalSection, &_attr);
     pthread_mutex_init(&m_master,          &_attr);

	 pthread_mutexattr_destroy(&_attr);

#endif

#ifdef _CRIT_TRACE
     fprintf(stderr,
	     "%p Thread %l Created\n", 
	     this,
	     (long)GetCurrentThreadId());
#endif

}

/*******************************************************/

CriticalSection::~CriticalSection()
{


#ifdef _CRIT_TRACE
     if (m_enterCount > 0)
     {
	  fprintf(stderr,
		  "%p Thread %ld Deleting "
		  "with enterCount %ld curThreadID %ld\n", 
		  this,
		  (long)GetCurrentThreadId(),
		  (long)m_enterCount,
		  (long)m_curThreadID);
     }
     else
     {
	  fprintf(stderr,
		  "%p Thread %ld Deleting\n", 
		  this,
		  (long)GetCurrentThreadId());
     }
#endif

     DeleteCriticalSection(&m_master);

     DeleteCriticalSection(&m_criticalSection);

#ifdef _CRIT_TRACE
     fprintf(stderr,
	     "%p Thread %ld Deleted\n", 
	     this,
	     (long)GetCurrentThreadId());
#endif

     //LeaveCriticalSection (&m_master);
     //DeleteCriticalSection(&m_master);

}

/*******************************************************/
/*******************************************************/
/*******************************************************/

void
CriticalSection::Enter(void) const
{
#ifdef _CRIT_TRACE
     fprintf(stderr,
	     "%p Thread %ld Entering\n", 
	     this,
	     (long)GetCurrentThreadId());
#endif

     EnterCriticalSection((CRITICAL_SECTION *)&m_master);

     if (m_enterCount && m_curThreadID == (signed int)GetCurrentThreadId())
     {
	  // compiler nonsense to keep const attribute - ed
	  signed int *count = (signed int *)&m_enterCount;
	  *count = *count + 1;
     }
     else
     {
	  EnterCriticalSection((CRITICAL_SECTION *)&m_criticalSection);

	  // compiler nonsense to keep const attribute - ed
	  signed int *id = (signed int *)&m_curThreadID;
	  *id = (signed int)GetCurrentThreadId();
	  signed int *count = (signed int *)&m_enterCount;
	  *count = *count + 1;
     }

#ifdef _CRIT_TRACE
     fprintf(stderr,
	     "%p Thread %ld Entered. (enterCount %ld)\n", 
	     this,
	     (long)GetCurrentThreadId(),
	     (long)m_enterCount);
#endif

     LeaveCriticalSection ((CRITICAL_SECTION *)&m_master);
    
}

/*******************************************************/

void
CriticalSection::Leave(void) const
{

#ifdef _CRIT_TRACE
     fprintf(stderr,
	     "%p Thread %ld Leaving\n", 
	     this,
	     (long)GetCurrentThreadId());
	 
#endif

     EnterCriticalSection((CRITICAL_SECTION *)&m_master);

     if ((signed int)GetCurrentThreadId() != m_curThreadID)
     {
	  LeaveCriticalSection ((CRITICAL_SECTION *)&m_master);

#ifdef _CRIT_TRACE
	  fprintf(stderr,
		  "%p Thread %ld Attempted to Leave "
		  "when thread %ld was Entered\n", 
		  this,
		  (long)GetCurrentThreadId(),
		  (long)m_curThreadID);
#endif
	  assert(0);
	  return;
     }

     if (m_enterCount <= 0)
     {
	  LeaveCriticalSection ((CRITICAL_SECTION *)&m_master);
#ifdef _CRIT_TRACE
	  fprintf(stderr,
		  "%p Thread %ld Attempted to Leave when not Entered\n", 
		  this,
		  (long)GetCurrentThreadId());
#endif
	  assert(0);
	  return;
     }

     // compiler nonsense to keep const attribute - ed
     signed int *count = (signed int *)&m_enterCount;
     *count = *count - 1;

     if (m_enterCount == 0)
     {
	  LeaveCriticalSection((CRITICAL_SECTION *)&m_criticalSection);
     }

#ifdef _CRIT_TRACE
     fprintf(stderr,
	     "%p Thread %ld Left.  (enterCount %ld)\n", 
	     this,
	     (long)GetCurrentThreadId(),
	     (long)m_enterCount);
#endif

     LeaveCriticalSection ((CRITICAL_SECTION *)&m_master);

     return;
}

/*******************************************************/
/*******************************************************/
/*******************************************************/

void
CriticalSection::Init(void)
{
     memset(&m_criticalSection, 0, sizeof(m_criticalSection));
     memset(&m_master,          0, sizeof(m_master));

     m_curThreadID = -1;
     m_enterCount  = 0;
}

/*******************************************************/
/*******************************************************/
/*******************************************************/









