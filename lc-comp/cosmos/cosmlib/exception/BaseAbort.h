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

/*! 
 * @class LTXC::Cosmos::BaseAbort
 *
 * Header file for Cosmos base abort class which is 
 *  derived from the Cosmos BaseException.
 *
 *	Thread methods:
 *     bool CheckPoint();  // Returns true if thread is to be aborted.
 *     bool SetActive();   // Returns false if abort, Clears idle, sets active status,
 *     void SetIdle();     // Clears abort/active, sets Idle status.
 *  
 *     enum BaseAbort::MaxCheckPointMicroSec;  
 *      This is the maximum recommended time between performing a COSMOS_ABORT_CHECK.
 *
 *  Management methods:
 *	   void SetAbort(ThreadList);  // sets threads to be aborted.
 *	   ThreadList GetAbortList();  // Returns threads still awaiting return to idle state.
 *	   ThreadList GetIdleList();   // Returns threads marked as idle.
 *	   ThreadList GetActiveList(); // Returns threads marked as active.
 *	   void DeleteThreadId(unsigned int pthreadId); // Removes pthread Id from all lists.
 *             DeleteId is used when the thread is destroyed.
 *
 * NOTE: Threads that do not use the SetIdle/Active/GetAbortEvent interfaces do not show
 *       in the idle/active lists.  This allows system OS support threads to go un-affected 
 *       by aborts.  Only runtime managed threads are expected to use the abort mechanism.
 *
*/
/*
Acknowledgments: 
     Developed based on XTOS abort concept that was yet to be implemented.
*/

#include "BaseException.h"
#include <sstream>
#include <set>
#include <pthread.h>

namespace LTXC 
{ 
	namespace Cosmos {

		class BaseAbort : public BaseException {
		public: 
#ifdef _WINDOWS
			typedef HANDLE    ThreadHandle;
#else
			typedef pthread_t ThreadHandle;
#endif

			enum { MaxCheckPointMilliSec = 20 }; // 20ms delay is the max time for checking for abort.

			BaseAbort(const std::string &summary,
					  const std::string &info,
					  const char *fileName, unsigned int lineNum);
			BaseAbort(const Cosmos::ErrorData &e) : BaseException(e) {
			}
			BaseAbort(const BaseAbort &rhs) : BaseException(rhs) {
			}
			virtual ~BaseAbort() throw() {
			}
			virtual BaseException* duplicate() { 
				return new BaseAbort(*this);
			}
			virtual void reThrow() { 
				throw *this;
			}

			//--------------------------------------------------------------------
			//--------------------------------------------------------------------
			// Checkpoint method, returns true if abort exception is to be thrown in this thread.
			static bool CheckPoint();

			// Top-level thread level methods.
			//  SetIdle:   Called when thread returns to top-level Idle state.
			//               clears active/abort state.
			static void SetIdle();
			//  SetActive: Called when thread goes active. 
			//               Returns false if thread is in abort state.
			//               Returns true is thread can run, and sets the active state, clears idle state.
			static bool SetActive();

			//--------------------------------------------------------------------
			//--------------------------------------------------------------------
			// Control methods.  The id of the thread list is the pthread_self() value.
			static void CreatedThread(ThreadHandle threadId); // Used in thread creation from parent.
			static void AbortThread(ThreadHandle threadId);
			typedef std::set<ThreadHandle> ThreadList;
			static void SetAbort(const ThreadList&);

			//! Returns the currently idle threads.
			static ThreadList GetIdleThreads();
			//! Returns the currently active threads.
			static ThreadList GetActiveThreads();
			//! Returns the threads scheduled to abort but not aborted yet.
			static ThreadList GetAbortThreads();

			//--------------------------------------------------------------------
			// Clear threadId from all tables to be used when thread is destroyed.
			static void DeleteThread(ThreadHandle pthread_id);
			//--------------------------------------------------------------------
			// Error count of lost abort events.  Abort event handling errors are counted 
			//  and silently ignored rather than throwing an exception.
			static unsigned int GetLostEventCount();
			//--------------------------------------------------------------------
			static void ProcessShutdown(); // Called during process shutdown.
			static bool IsInShutdown(); // Used to determine if in a shutdown mode.

		private: // Disallow assigment copies.
			BaseAbort &operator=(const BaseAbort&);
		};
	}
} // End namespace declaration

