/*************************************************************************\
* (c) Copyright 2012-2012, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

#pragma once

/*! @file
 *   System level FutureData object with ThreadPool
 *
 *   Provides a very light-weight startup / execute overhead for threading.
 *   Users must subclass the 

 *   A light-weight future object is provided for subclassing to 
 *   access the ThreadPool.  It provides three basic methods:
 *     void triggerExecution(); // Kill also provided, puts thread in corrupted state.
 *     bool waitForDone(double timeout); // Timeout = 0, is a polling event.
 *     bool hasException();  // getException also provide (see below).
 *
 *     Internally a ThreadPool provides a global construct holding 
 *      BasicThread items used for execution of FutureData objects.
 *     - All threads are running with normal priority.
 *     - ThreadPool can reserve a given # of threads with a minimum stack size.
 *     - A thread will always run with a stack equal or larger than requested.
 *
 *    The Pooled::BasicThread object is a hard object (not subclassable).
 *      Threads in the pool are in one of three states.
 *       Free (available) : all threads start in this state.
 *       Active           : in-use threads.
 *       Corrupted        : un-handled exceptions endup here, to be disposed of.
 *     * properly operating threads rotate from free->active->free.
 *
 * -----------------------------------------------------------------------
 *  Usage:
 *    Subclass ThreadPool::FutureData, with Exec method performing action.
 *    Instantiate class.
 *    Call triggerExecution method.
 *    Call waitForDone(timeOut); 
 *    If not done after time-out, Call kill method to terminate exection.
 * -----------------------------------------------------------------------
 *   Without calling ThreadPool::reserve, the system will use the defaults:
 *    8 threads in pool with 1MByte stack size.
*/
//-----------------------------------------------------------------------------

#include <atomic>
#include "BasicThread.h"
#include "AtomicCounter.h"
#include "ThreadTagger.h"
#include "cosmlib/managed_object/ManagedObjectContainers.h"
#include "cosmlib/time/CpuTickTime.h"
#include <queue>

namespace LTXC
{
	namespace Cosmos {

		class FutureData {
		public:
			//--------------------------
			// Managed object interface.
			typedef ManagedObjectPointer<FutureData> Pointer;
			typedef ManagedObjectVector<FutureData> Table;
			//------------------------------------------------------
		private:
			// private helper objects:
			//  PooledThread used to execute FutureData.
			class PooledThread : public BasicThread {
				AtomicCounter _refCnt;				
				enum PoolThdFlags { IsActive = 0x01,
									RunFlg    = 0x02,
									InShutDown = 0x04,
									CleanExit = 0x10,
									Canceled  = 0x20 };
                std::atomic<uint> _flgs;
				unsigned int _usageCount;
				void Exec(); // accessed via Basic thread.
				~PooledThread(); // ManagedObject thread object.
			public:
				//--------------------------
				// Managed object interface.
				void incRefCount() { _refCnt.inc(); }
				void destroy()     { if (_refCnt.dec()) delete this; }

				PooledThread(size_t stackSize);
				bool shutdown(int msWaitTime); // Extend for proper shutdown.
				void markForDispose(bool inshutdown=false);

				bool isActive() const;
				unsigned int getUsageCount() const { return _usageCount; }

				typedef ManagedObjectPointer<PooledThread> Pointer;

			private: // Disallow copies of any kind;
				PooledThread(const PooledThread&);
				PooledThread &operator=(const PooledThread&);
			};
			//------------------------------------------------------
			// Manager of PooledThread objects and pending data objects.
			class PoolManager {
				Cosmos::Mutex _mutex; // All data access locked by mutex.
                Cosmos::CpuTickTime _wakeTrig;
				Cosmos::Mutex::WakeupCondition _wakeupPool;
				int    _numRequest; // Number of threads requested.
				size_t _activeStkSize; // Size of stack request.
				int _maxManaged; // Max threads managed.
				int _numDeleted; // Num deleted
				unsigned int _deletedUsage;
				typedef ManagedObjectVector<PooledThread> PooledList;
				AtomicCounter _numIdle;  // Number of threads currently idle.
				PooledList _activeList;  // Active threads, Idle or Running.
				PooledList _disposeList; // Threads to kill when complete.
				std::queue<ManagedObjectPointer<FutureData> > _pendingActions;
				//-----------------------------------------------
			public: 
				PoolManager();
				~PoolManager();
				//-----------------------------------------------
				FutureData::Pointer getAssignment(PooledThread*, bool, ThreadTagger&); // Pooled threads call this to getAssignment.
				//-----------------------------------------------
				size_t getStackSize();
				int numIdleThreads();
				int numActiveThreads();
				int numPendingActions();
				void activate();
				int determineNumThreads(int);
				void reserve(int, size_t);
				void cleanup();
				void triggerActions(const FutureData::Table&);
				void killThread(PooledThread::Pointer);
				void shutdown(); // called when process is going away.
				//-----------------------------------------------
				void displayInfo(std::ostream&, bool, const std::string&);
			private: // Disallow copies of any kind.
				PoolManager(const PoolManager&);
				PoolManager &operator=(const PoolManager&);
			};

			//------------------------------------------------------
			// FutureData management.
			AtomicCounter _refCnt;
			//--------------------------------------------------
            mutable Cosmos::Mutex _dataMu;
			// State of FutureData, one time execution only.
			//  Killed / Done are terminal states.
			enum FDataState { Instantiated, Triggered, Running, Killed, Done } _state;
			Mutex::WakeupCondition _signalDone;
			//--------------------------------------------------
			// Data here filled in by PooledThread.
			BaseException *_threadException;
			std::string _stdExceptionWhat;
			bool _hadUnknownException;
			PooledThread::Pointer _assignedThread; // Non-null means activated.

			CpuTickTime _createTime;
			CpuTickTime _startTime;
			CpuTickTime _endTime;
            pthread_t _execId; // Id of who did execution.
			//--------------------------------------------------
            void _lclStart(); // Called within lock
            void _setStop();  

		protected:
			FutureData();
			virtual ~FutureData(); // Only deleteable by dispose method.

			virtual void UserCode()=0; // Required method for execution.
			void *getTObj() const { return _assignedThread; }

			void setStart(); // Set start info.
			void setDone();  // Set to done state. Exception if wasTriggered()
			void setExceptionData(BaseException*, const std::string &stdExcString, bool unkwn);

			static std::string getStateName(int);

			//--------------------------------------------------
		public:
			void incRefCount() { _refCnt.inc(); }
			void destroy()     { if (_refCnt.dec()) delete this; }
			//-------------------------
			int getRefCount() const { return _refCnt.get(); }

			//-------------------------
			// Execution interface
			virtual void triggerExecution(); // one-time event.
			virtual bool waitForDone(Cosmos::MicroSecDelay &timeOut); // Wait for done, given timeout.
			virtual void kill();    // Kill activity, force done.
			virtual void reinitialize(); // Reinitalize for triggering.

			// Status interface
			virtual bool wasTriggered() const; // Latched event, true once triggered.
			virtual bool isRunning() const; // Transient state while executing.
			virtual bool isDone() const; // Done only if execution completed without being killed.
			virtual bool wasKilled() const; // If killed will never be done.
			virtual std::string getStateName() const;

			virtual bool hasException() const;  // One of the following exceptions types was caught.
			virtual BaseException *getBaseException() const; // catch (Cosmos::BaseExeception)
			virtual const std::string &getStdExceptionString() const; // catch (std::exception)
			virtual bool hasUnknownException() const; // catch (...)
            //-------------------------
            // Access while isRunning will provide undefined results.
            pthread_t   getExecId() const;
            CpuTickTime getStartTime() const;
            CpuTickTime   getEndTime() const;
            double    getExecuteTime() const;
            CpuTickTime getCreateTime() const;
			void markLogged();  // Marks data as logged, _createTime is now cleantime.
            //-------------------------

			class ThreadPool {
				PoolManager _manager;
				const std::string _nullStr;
			public: 
				//------------------------------------------------------
				enum { MaxStackSize     = 4194304,  // 4Meg * 64 => 256Meg total
					   DefaultStackSize = 1048576, 
					   MaxNumThreads    = 64 };

				// Number of threads to reserve with a given stackSize.
				static void Reserve(int numThreads, size_t minStackSize=DefaultStackSize);
				static void TriggerExecution(const FutureData::Table&);
				//------------------------------------------------------
				static ThreadPool &Reference(); // Get reference to access info interface.
				size_t getStackSize();
				int numFreeThreads();
				int numActiveThreads();
				int numPendingActions();
				void displayInfo(std::ostream&, bool detail=false, const std::string &offs="");
				Cosmos::ThreadTagger::TagFile *traceLog(); // Null if not enabled.
				//------------------------------------------------------
				// Internal usage, exception if used otherwise.
				PoolManager &getManager() { return _manager; }
				const std::string &nullStr() { return _nullStr; }
				static void shutdown(); // called when process is going away.
			private: // Disallow copies of any kind;
				ThreadPool();
				~ThreadPool();
				ThreadPool(const ThreadPool&);
				ThreadPool &operator=(const ThreadPool&);
			};

		private: // Disallow copies of any kind at base-class level.
			FutureData(const FutureData&);
			FutureData &operator=(const FutureData&);
		};
	}
}

