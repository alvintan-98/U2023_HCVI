/*************************************************************************\
* (c) Copyright 2002-2012, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

#pragma once

/*! @file
 *
 *   System level mechanism to provide exclusive access to a
 *   piece of data in a multi-thread process environment.
 *
 *   Mechanism provides two main objects.
 *
 *     Mutex:   Locking control object.
 *       When locked, the executing thread has exclusive access.
 *
 *       MutexCondition is an extension providing event signaling 
 *       between two threads in a supplier / consumer type environment.
 *
 *     Mutex::Lock  Locks / unlocks the control object.  
 *       Used to protect critical sections of code
 *       Stack based object, auto unlocks when destructed.
 *
 *       This class is used in conjuction with the Mutex class to provide
 *       thread-safe access to data structures within a process. 
 *       To use it, first construct a Mutex object that will be shared
 *       between all the threads that need access to the shared data.
 *       Then, at the start of each section of code that needs to
 *       access the data, declare a Mutex::Lock object on the stack, giving
 *       the Mutex object as a parameter. The Mutex::Lock constructor locks the
 *       Mutex object, blocking the thread until the lock can be taken, i.e.
 *       when no other thread has it. The Mutex object will be unlocked when
 *       the Mutex::Lock object is destroyed at the end of the block. It can
 *       optionally be unlocked earlier by calling the unlock() method.
 *  @par example
 *  @verbatim
 *  class MyClass
 *  {
 *  private:
 *    LTXC::Cosmos::Mutex mutex;
 *  ...
 *  };
 *  MyClass::RunSomeCode()
 *  {
 *  ...
 *  // enter a section of code that needs to be thread-safe
 *  LTXC::Cosmos::Mutex::Lock Lock(&mutex);
 *  // thread-safe code section
 *  Lock.unlock(); // end of thread-safe section
 *  ...
 *  }
 *  @endverbatim
 *
*/
/*
Acknowledgments: Copied from XTOS system SW
Based on CriticalSection from Northstar project by
Mark Lamb and CHxCrit from Helix project by Lev Bhatia.
*/
//-----------------------------------------------------------------------------

#include "cosmlib/time/MicroSecDelay.h"
#include <pthread.h>


namespace LTXC
{
	namespace Cosmos
	{
		//--------------------------------------------------------------
		// Wraps the underlying OS mutex type.
		//--------------------------------------------------------------

		class Mutex
		{
		public:
			Mutex(bool recursive = true);
			virtual ~Mutex();

			//--------------------------------------------------------------
			// User level locking object for the Mutex.
			//--------------------------------------------------------------

			class Lock
			{
			public:
				//! Take ownership of the mutex.
				Lock(Mutex &mutex, bool lockIt);

				//! Take ownership of the mutex in locked state.
				Lock(Mutex &mutex);

				//! Release the lock.
				virtual ~Lock();

				//! Explict unlock.
				void unlock();

				//! Explict lock, to support lock/unlock with auto-destruction protection.
				void lock();

				//! Explict trylock
				// Acquires the lock if it is available and returns immediately with the value true. If the lock is not available then this method will return immediately with the value false.
				bool tryLock();

			private: // Disallow copies of any kind.
				Lock(const Lock&);
				Lock& operator=(const Lock&);

				Mutex &mutex;		//! The mutex object that we are locking.
				bool locked;		//! Do we own the lock?
				int savedCancelType;	// pthread_setcanceltype
			};

			class WakeupCondition 
			{
			public:
				WakeupCondition();
				virtual ~WakeupCondition();

				// Signal triggers the wakeup condition to waiting thread(s). 
				// Broadcast is more efficient if multiple threads are expected to wakeup.
				void broadcast();
				void signal();

				// wait(tout)  returns false on time-out condition.
				//  will return true on any other (spurious) wakeup 
				//  so the condition can be checked for wakeup.
				bool wait(Mutex&, MicroSecDelay &timeoutLimit);
			
			private: // Disallow copies of any kind.
				WakeupCondition(const WakeupCondition&);
				WakeupCondition &operator=(const WakeupCondition&);

				pthread_cond_t waitCond;
			};

		protected:
			// The underlying OS's mutex.
			pthread_mutex_t  osMutex;

		private: // Disallow copies of any kind.
			Mutex(const Mutex&);
			Mutex &operator=(const Mutex&);
		};


		//--------------------------------------------------------------
		//
		//--------------------------------------------------------------

		class MutexCondition : public Mutex
		{
		public:
			MutexCondition(bool broadcast = false);
			virtual ~MutexCondition();

			// Wait and signal must be called with the Mutex locked.
			//  An exception will be thrown if this is not the case.
			//
			// wait(tout)  returns false on time-out condition.
			//  will return true on any other (spurious) wakeup 
			//  so the condition can be checked for wakeup.

			bool wait(MicroSecDelay &timeoutLimit);
			
			// If the condition is waited on, the condition is signaled.

			void signal();

		private: // Disallow copies of any kind.
			MutexCondition(const MutexCondition&);
			MutexCondition &operator=(const MutexCondition&);

			pthread_cond_t waitCond;
			bool broadcast;
			bool waiting;
		};
	}
}

