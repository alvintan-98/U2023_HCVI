/*************************************************************************\    
* (c) Copyright 2002-2009 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
#include "Mutex.h" // Assure can build standalone
#include "cosmlib/exception/Abort.h"
#include "cosmlib/exception/Exceptions.h"
#include <string>
#include <set>
#include <map>
#include <vector>
#include <sstream>
#include <iostream>
#include <iomanip>

using namespace LTXC;
using namespace LTXC::Cosmos;


//-----------------------------------------------------------------------------
//
//-----------------------------------------------------------------------------

Mutex::Mutex(bool recursive)
{
	if (recursive)
	{
		pthread_mutexattr_t attr;

		pthread_mutexattr_init(&attr);
		pthread_mutexattr_settype(&attr, PTHREAD_MUTEX_RECURSIVE);
		pthread_mutex_init(&osMutex, &attr);
		pthread_mutexattr_destroy(&attr);
	}
	else
		pthread_mutex_init(&osMutex, 0);
}


//-----------------------------------------------------------------------------
//
//-----------------------------------------------------------------------------

Mutex::~Mutex()
{
	pthread_mutex_destroy(&osMutex);
}


//-----------------------------------------------------------------------------
//
//-----------------------------------------------------------------------------

Mutex::Lock::Lock(Mutex &mutex, bool lockIt) : mutex(mutex), locked(lockIt)
{
	if (lockIt)
    {
        // BasicThread::CancelationBlocker  should be used instead of this.
        //  Doing this here incures the extra overhead on each usage which is more than needed.
		//pthread_setcanceltype(PTHREAD_CANCEL_DEFERRED, &savedCancelType); 
		pthread_mutex_lock(&mutex.osMutex);
    }    
}

Mutex::Lock::Lock(Mutex &mutex) : mutex(mutex), locked(true)
{
    // BasicThread::CancelationBlocker  should be used instead of this.
    //  Doing this here incures the extra overhead on each usage which is more than needed.
	//pthread_setcanceltype(PTHREAD_CANCEL_DEFERRED, &savedCancelType); 
	pthread_mutex_lock(&mutex.osMutex);
}


//-----------------------------------------------------------------------------
//
//-----------------------------------------------------------------------------

Mutex::Lock::~Lock()
{
	if (locked)
	{
		pthread_mutex_unlock(&mutex.osMutex);
		//pthread_setcanceltype(savedCancelType, 0);
	}
}


//-----------------------------------------------------------------------------
//
//-----------------------------------------------------------------------------

void Mutex::Lock::lock()
{
	if (!locked)
	{
        // BasicThread::CancelationBlocker  should be used instead of this.
        //  Doing this here incures the extra overhead on each usage which is more than needed.
		//pthread_setcanceltype(PTHREAD_CANCEL_DEFERRED, &savedCancelType); 
		pthread_mutex_lock(&mutex.osMutex);
		locked = true;
	}
}

//-----------------------------------------------------------------------------
//
//-----------------------------------------------------------------------------

bool Mutex::Lock::tryLock()
{
	if (!locked)
	{
		locked = pthread_mutex_trylock(&mutex.osMutex) == 0;
		//if (locked)
        //pthread_setcanceltype(PTHREAD_CANCEL_DEFERRED, &savedCancelType);
	}
	return locked;
}


//-----------------------------------------------------------------------------
//
//-----------------------------------------------------------------------------

void Mutex::Lock::unlock()
{
	if (locked)
	{
		locked = false;
		pthread_mutex_unlock(&mutex.osMutex);
		//pthread_setcanceltype(savedCancelType, 0);
	}
}

//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
Mutex::WakeupCondition::WakeupCondition()
{
	pthread_cond_init(&waitCond, 0);
	pthread_cond_signal(&waitCond); // Do a dummy signal on the condition (eliminates a helgrind reporting bug)
}

Mutex::WakeupCondition::~WakeupCondition()
{
	pthread_cond_destroy(&waitCond);
}

bool Mutex::WakeupCondition::wait(Mutex &mu, Cosmos::MicroSecDelay &timeoutLimit)
{
	// Limit time-out wait to abortLimit to allow for abort checking.
	unsigned int msAbortLimit = BaseAbort::MaxCheckPointMilliSec/2;
	unsigned int msDelay = timeoutLimit.remaining()/1000;
	bool hasTimedOut = msDelay < msAbortLimit;

	if (!hasTimedOut)
		msDelay = msAbortLimit;

	struct timespec waitT;
	clock_gettime(CLOCK_REALTIME, &waitT);
	waitT.tv_nsec += msDelay * 1000000;

	while (waitT.tv_nsec > 1000000000) {
		waitT.tv_nsec -= 1000000000;
		waitT.tv_sec  += 1;
 	}

	int eflg = pthread_cond_timedwait(&waitCond, &mu.osMutex, &waitT);
	if (eflg == EPERM)
		COSMOS_THROW(RuntimeError, "Mutex::WakeupCondition error", 
					 "Mutex not locked on wait");
	if (hasTimedOut) 
		hasTimedOut = (eflg == ETIMEDOUT);

	COSMOS_ABORT_CHECK("Mutex::WakeupCondition::wait", ""); // Check abort.

	// Only return false if user given timeout has expired.
	return !hasTimedOut;
}

void Mutex::WakeupCondition::broadcast()
{
	pthread_cond_broadcast(&waitCond);
}

void Mutex::WakeupCondition::signal()
{
	pthread_cond_signal(&waitCond);
}

//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------

MutexCondition::MutexCondition(bool broadcast)
 : Mutex(), broadcast(broadcast), waiting(false)
{
	pthread_cond_init(&waitCond, 0);
	pthread_cond_signal(&waitCond); // Do a dummy signal on the condition (eliminates a helgrind reporting bug)
}


//-----------------------------------------------------------------------------
//
//-----------------------------------------------------------------------------

MutexCondition::~MutexCondition()
{
	pthread_cond_destroy(&waitCond);
}


//-----------------------------------------------------------------------------
//
//-----------------------------------------------------------------------------

bool MutexCondition::wait(Cosmos::MicroSecDelay &timeoutLimit)
{
	// Limit time-out wait to abortLimit to allow for abort checking.

	unsigned int msAbortLimit = BaseAbort::MaxCheckPointMilliSec/2;
	unsigned int msDelay = timeoutLimit.remaining()/1000;
	bool hasTimedOut = msDelay < msAbortLimit;

	if (!hasTimedOut)
		msDelay = msAbortLimit;

	struct timespec waitT;
	clock_gettime(CLOCK_REALTIME, &waitT);
	waitT.tv_nsec += msDelay * 1000000;

	while (waitT.tv_nsec > 1000000000)
	{
		waitT.tv_nsec -= 1000000000;
		waitT.tv_sec  += 1;
 	}

	waiting = true;
	int eflg = pthread_cond_timedwait(&waitCond, &osMutex, &waitT);
	waiting = false;
	if (eflg == EPERM)
		COSMOS_THROW(RuntimeError, "MutexCondition error", 
					 "Mutex not locked on wait");
	if (hasTimedOut) 
		hasTimedOut = (eflg == ETIMEDOUT);

	COSMOS_ABORT_CHECK("MutexCondition::wait", ""); // Check abort.

	// Only return false if user given timeout has expired.

	return !hasTimedOut;
}


//-----------------------------------------------------------------------------
//
//-----------------------------------------------------------------------------

void MutexCondition::signal()
{
	if (waiting)
	{
		if (broadcast)
			pthread_cond_broadcast(&waitCond);
		else
			pthread_cond_signal(&waitCond);
	}
}

