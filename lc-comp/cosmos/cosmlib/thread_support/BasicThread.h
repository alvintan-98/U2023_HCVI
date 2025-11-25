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
 *  Provides a OS independent wrapper for a thread.
 *   The thread is always started in a detached state (linux concept).
*/
/*
Acknowledgments: Based on ThreadRunner object, copied from XTOS system SW.
*/
//-----------------------------------------------------------------------------

#include <string>
#include "cosmlib/exception/BaseException.h"
#include <sstream>
#include "cosmlib/string_util/PooledString.h"
#include "cosmlib/thread_support/Mutex.h"
#include <pthread.h>

namespace LTXC
{
	namespace Cosmos {

		//! A wrapper to provide a simple interface to create threaded execution objects.
		//   SubClass this with the object / code to be executed.
		class BasicThread {
		public:
			typedef pthread_t ThreadHandle;
		private:
			const std::string   _threadName;
			const unsigned int _uniqueId;

			//-----------------------------------------------------------------
			// Mutext for access to object data.
			mutable Mutex _dataMutex;
			mutable Mutex::WakeupCondition _waitWakeup;

			std::string    _dynamicName; // Changeable name.
			ThreadHandle   _threadHandle;
			ThreadHandle   _threadId; // ID used with BaseAbort mechanism.

			bool _started;
			bool _shutdown;

			// Done info to indicate Thread has terminated.
			bool _doneFlg;
			void signalDone(BaseException*, bool);
			//------------------------------------------------------------------
			BaseException *_threadException;
			std::string _stdExceptionWhat;
			bool _hadUnknownException;

			size_t _stackSize;
			enum { StackCheckTrig = 60, StackLogError = 85, StkChkPattern=0xAAAAAAAA };
			size_t _detectedUsage; // Max detected usage.  When over StackCheckTrig, check pattern is planted.
			unsigned int *_stackStart; // Set to top of stack in startup _handler method.
			unsigned int *_stackCheck; // Set to bottom of stack when check pattern is in place.
			unsigned int _checkStack(bool); // (Inlock) Quick test / log of thread stackDepth.

			// Private method called in the Thread to Run the object.
			static void *_handler(void *args);
			void _runIt();

		protected:
			// Object routine called in the thread to do the work.
			virtual void Exec() =0;

			size_t getStackSize()  const { return _stackSize; }
			void updateStackSize(size_t); // Ignored if already started.

			void updateName(const std::string &); // Updates the dynamic name.
			
			// Do the thread startup when object is fully initialized and ready to start.
			virtual void startup(); 
			virtual bool isInShutdown() const;

            bool unitTestForceCancel(); // Unit-test support to verify cancelation
			bool killCrashedThread(ThreadHandle, Cosmos::BaseException*);
			ThreadHandle getHandle() const;

			// Tagging support to assist in debug/performance analysis.
			virtual void tagThreadState(const PooledString&);
			enum { WaitState=0, RunState=1, PickYourStateCode_AnyCodeWillDo };
			virtual void tagThreadState(int stateCode);

			// Force sub-class destructors to be explicity used to help assure threads are
			//  properly shutdown at process end time.  Hanging threads lead to memory errors.
			virtual ~BasicThread();
		public:
			enum { StackReserve = 8192,   // Reserve for depth checking.
				   MinStack  = 0x0020000, // Limit to 128k minimum.
				   DfltStack = 0x0080000, // Default to 512K
				   MaxStack  = 0x4000000 }; // Max is 64Meg
			// Pure virtual forces creation  by sub-class objects.
			BasicThread(const std::string &name, int priorityAdjust=0, size_t stackSize = DfltStack);

			//-------------------------------------------------------------------
			// Helper class to block cancelation where code needs protected.
			class CancelationBlocker {
				int _pstate;
			public:
				CancelationBlocker();
				~CancelationBlocker();
			private:
				CancelationBlocker(const CancelationBlocker&);
				CancelationBlocker &operator=(const CancelationBlocker&);
			};
			//-------------------------------------------------------------------

			const std::string &getName() const { return _threadName; }
			std::string activeName() const; // Combines threadName and dynamicName.
			unsigned int  getUniqueId() const { return _uniqueId; }
			ThreadHandle  getThreadId() const;

			virtual bool waitForDone(unsigned int msTimeValue) const;
			virtual bool isDone()    const { return waitForDone(0); }
			virtual bool isRunning() const;

			virtual bool hasException() const;  // One of the following exceptions types was caught.
			virtual BaseException *getBaseException() const; // catch (Cosmos::BaseExeception)
			virtual const std::string &getStdExceptionString() const; // catch (std::exception)
			virtual bool hasUnknownException() const; // catch (...)

			// Subclass can extend shutdown when needed.
			//   Returns true if shutdown was cleanly executed.
			//   False indicates thread is probably in a limbo / zombie state.
			virtual bool shutdown(int msWaitTime=20); 

			static void yield(); // Current thread momentarily yields the processor.
			static void initialize();      // Called during process startup time.
			static void ProcessShutdown(); // Called during process shutdown time.
			static bool isSystemRunning();

			static unsigned int GetForcedTerminateCount();

			// Tag collection occurs in a fifo type interface.
			//  Getting tag results consumes the current information.
			//  With a 0 (null pointer) flushes the current information.
			static void enableTagCollection(bool onOff);
			static bool tagCollectionState(); // On / off.
			static void getTagResults(std::ostream*);

			static ThreadHandle getCurrentThreadId(); // ThreadId of calling thread.

			// Thread exception support interface.
			//  In Linux the do pthread_cancelstate(Disable (start) / Enable (clear));
			//   This assures pthread_cancel will not abort the process 
			//    if triggered when the thread is in an exception.
			static void signalThreadAbort();
			static void testCancel();         // Simple cancelation test
			static void disableCancelation(); // Called by the BaseException when throwing an exception.
			static void enableCancelation();  // Re-enable thread cancelation, incase it is currently off.  
			// cancelation not being enabled can trigger a shutdown infinite wait condition.

			static std::string getThreadName(); // Returns thread name if a known thread.
			static void pingStackUsage(); // Quick test / log of thread stackDepth.
			static double getCpuUsage(); // Returns CPU usage of current thread (User+Sys).

		private: // Disallow copies of any kind.
			BasicThread(const BasicThread&);
			BasicThread &operator=(const BasicThread&);
		};
	}
}

