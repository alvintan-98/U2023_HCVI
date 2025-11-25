#if 0  // Find out where this is called and replace with MUTEX code.

//-----------------------------------------------------------------------------
/*
 * (c) Copyright 2003 Credence Systems Corporation, Inc.
 * This computer program includes Confidential, Proprietary Information
 * and is a trade secret of Credence Systems Corporation. All use, disclosure, and/or
 * reproduction is prohibited unless authorized in writing by an officer
 * of Credence Systems Corporation. All Rights Reserved.
*/
//-----------------------------------------------------------------------------

#ifndef _LOCK_H_
#define _LOCK_H_

#ifdef _WINDOWS
// Make sure we have the afx versions now.
#include "stdafx.h"
// #include <windows.h>
#else
#include <semaphore.h>
#endif


//! Wrapper class for a critical section object
/*!
 *  This class encapsulates an object which can be used to protect
 *  sections of code to ensure thread-safety in a multi-threaded process.
 *  It is intended to be used in conjunction with the Lock class.
 *  See the Lock documentation for more details.
 *
 *  It is similar to the MFC CCriticalSection class, and provides an
 *  object oriented wrapper for Windows Critical Section objects for
 *  non-MFC applications.
 */
class LockObject  
{
public:
	//! Constructor - initializes the critical section
	LockObject()
#ifdef _WINDOWS
	{ InitializeCriticalSection(&m_Cs); }
#else
	{ sem_init(&m_Sem, 0, 1); }
#endif
	//! Destructor - deletes the critical section
	virtual ~LockObject()
#ifdef _WINDOWS
	{ DeleteCriticalSection(&m_Cs); }
#else
	{ sem_destroy(&m_Sem); }
#endif
	//! Enter the critical section
	void Lock()
#ifdef _WINDOWS
	{ EnterCriticalSection(&m_Cs); }
#else
	{ sem_wait(&m_Sem); }
#endif
	//! Leave the critical section
	void Unlock()
#ifdef _WINDOWS
	{ LeaveCriticalSection(&m_Cs); }
#else
	{ sem_post(&m_Sem); }
#endif

private:
	// private copy constructor and assignment operator to disallow them
	LockObject(const LockObject& rhs);
	LockObject& operator=(const LockObject&);

private:
#ifdef _WINDOWS
	CRITICAL_SECTION m_Cs;
#else
	sem_t m_Sem;
#endif
};

//! A lock object to protect critical sections of code
/*!
 *  This class is used in conjuction with the LockObject class to
 *  provide thread-safe access to data structures within a process. 
 *  To use it, first construct a LockObject object that will be shared
 *  between all the threads that need access to the shared data.
 *  Then, at the start of each section of code that needs to
 *  access the data, declare a Lock object on the stack, giving
 *  the LockObject object as a parameter. The Lock constructor locks the
 *  LockObject object, blocking the thread until the lock can be taken,
 *  i.e. when no other thread has it. The LockObject object will be unlocked
 *  when the Lock object is destroyed at the end of the block. It can
 *  optionally be unlocked earlier by calling the Leave() method.
 *  @par example
 *  @verbatim
 *  class MyClass
 *  {
 *  private:
 *    LockObject m_LockObject;
 *  ...
 *  };
 *  MyClass::RunSomeCode()
 *  {
 *  ...
 *  // enter a section of code that needs to be thread-safe
 *  Lock lock(&m_LockObject);
 *  // thread-safe code section
 *  lock.Unlock(); // end of thread-safe section
 *  ...
 *  }
 *  @endverbatim
 *
 */
class Lock
{
public:
	// Constructor - also takes the lock
	Lock(LockObject& lockObject);
	// Destructor - releases the lock
	virtual ~Lock();
	// Unlock before destruction
	void Unlock();

private:
	// private copy constructor and assignment operator to disallow them
	Lock(const Lock& rhs);
	Lock& operator=(const Lock&);

private:
	LockObject& m_LockObject;
	bool m_OwnLockObject;
};

#endif	// _LOCK_H_

#endif