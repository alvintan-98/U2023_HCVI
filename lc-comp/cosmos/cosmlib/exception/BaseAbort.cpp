/*************************************************************************\    
* (c) Copyright 2002-2009 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
#include "BaseAbort.h"
#include "cosmlib/thread_support/BasicThread.h"
#include <map>
#include <vector>
#include <atomic>

using namespace LTXC;
using Cosmos::BaseAbort;

namespace
{
    pthread_t currThreadId() {
		return pthread_self();
	}
#define SetEvent(a)  // Null method in linux
	typedef int    AbortEvent;	// un-used in linux.

    std::atomic<bool> _systemRunning(true);

	class AbortManager {
		Cosmos::AtomicCounter _lostEventCount;
		Cosmos::Mutex _tblLock;
		BaseAbort::ThreadList _abortList;
		BaseAbort::ThreadList _idleList;

		typedef std::map<signed int,AbortEvent> ActiveMap;
		ActiveMap _activeMap;

		std::vector<AbortEvent> _freeEvents; // Simple vector of free abort events.

		AbortManager() {}
		~AbortManager() {}

	public:

		static AbortManager &Get() {
			static AbortManager *self(new AbortManager); // Compile assures one time thread-safe creation.
			return *self;
		}

		bool checkPoint() {
			if (!_systemRunning) return true;  // Shutdown time, always is a checkpoint.

			{
				Cosmos::Mutex::Lock lock(_tblLock);
				if (_abortList.count(currThreadId()) != 0)
					return true;
			}

			Cosmos::BasicThread::enableCancelation(); // Clear possible thread blocking conditions.

			return false;
		}

		bool setActive() {
			if (!_systemRunning) return false;  // Shutdown time, can not go active.

			Cosmos::BaseException::clearException(); // Clear possible thread blocking conditions.

			Cosmos::Mutex::Lock lock(_tblLock);
                        BaseAbort::ThreadHandle id(currThreadId());
			if (_abortList.count(id) != 0)
				return false; // Abort set cannot go active.

			_idleList.erase(id);
			_activeMap.insert(ActiveMap::value_type(id,0));	// Insert if not already there.

			return true; // Abort active, set abort request. 
		}

		void setIdle() {
			if (!_systemRunning) return;  // Shutdown time, can not go active.

			Cosmos::BaseException::clearException(); // Clear possible thread blocking conditions.

			Cosmos::Mutex::Lock lock(_tblLock);
                        BaseAbort::ThreadHandle id(currThreadId());
			_abortList.erase(id);

			ActiveMap::iterator itr(_activeMap.find(id));
			if (itr != _activeMap.end()) {
				if (itr->second != 0)
					_freeEvents.push_back(itr->second); // place event in free list.
				_activeMap.erase(itr);
			}

			_idleList.insert(id);
		}

		BaseAbort::ThreadList getActiveThreads() {
			if (!_systemRunning) return BaseAbort::ThreadList();

			BaseAbort::ThreadList aList;
			Cosmos::Mutex::Lock lock(_tblLock);
			for(ActiveMap::const_iterator itr(_activeMap.begin()); itr != _activeMap.end(); ++itr)
				aList.insert(itr->first);
			return aList;
		}
		
		BaseAbort::ThreadList getIdleThreads() {
			if (!_systemRunning) return BaseAbort::ThreadList();

			Cosmos::Mutex::Lock lock(_tblLock);
			return _idleList;
		}

		BaseAbort::ThreadList getAbortThreads() {
			if (!_systemRunning) return BaseAbort::ThreadList();

			Cosmos::Mutex::Lock lock(_tblLock);
			return _abortList;
		}

		void setAbort(const BaseAbort::ThreadList &threads) {
			if (!_systemRunning) return;

			Cosmos::Mutex::Lock lock(_tblLock);
			_abortList.insert(threads.begin(), threads.end());

			for(BaseAbort::ThreadList::const_iterator tItr(threads.begin()); tItr != threads.end(); ++tItr) {
				ActiveMap::iterator eItr(_activeMap.find(*tItr));
				if (eItr != _activeMap.end() && eItr->second)
					SetEvent(eItr->second);	// Signal the Abort event.
			}
		}

		void createdThread(BaseAbort::ThreadHandle id) {
			if (!_systemRunning) return;

			Cosmos::Mutex::Lock lock(_tblLock);
			_idleList.erase(id);		// Assure idle list is cleared.
			_activeMap.insert(ActiveMap::value_type(id,0));	// Insert if not already there.
		}

		void abortThread(BaseAbort::ThreadHandle id) {
			if (!_systemRunning) return;

			Cosmos::Mutex::Lock lock(_tblLock);
			_abortList.insert(id);

			ActiveMap::iterator eItr(_activeMap.find(id));
			if (eItr != _activeMap.end() && eItr->second)
				SetEvent(eItr->second);	// Signal the Abort event.
		}

		void deleteThread(BaseAbort::ThreadHandle id) {
			if (!_systemRunning) return;

			Cosmos::Mutex::Lock lock(_tblLock);
			_idleList.erase(id);
			_abortList.erase(id);

			ActiveMap::iterator itr(_activeMap.find(id));
			if (itr != _activeMap.end()) {
				if (itr->second) 
					_freeEvents.push_back(itr->second); // place event in free list.
				_activeMap.erase(itr);
			}
		}

		unsigned int getLostEventCount() {
			if (!_systemRunning) return 0;

			return _lostEventCount.get();
		}

	private: // Assure no copies of any kind.
		AbortManager(const AbortManager&);
		AbortManager &operator=(const AbortManager&);
	};
}

void BaseAbort::ProcessShutdown()
{						  // Called during process shutdown.
	bool wasRunning = _systemRunning.exchange(false);
    if (wasRunning) 
        ErrorData::markTraceItem("Shutdown",0);
}

bool BaseAbort::IsInShutdown()
{
    return !_systemRunning;
}

// Constructor for BaseAbort, done in .cpp so one can break-point here
//  rather than in the .h file which may be optimized away.
BaseAbort::BaseAbort(const std::string &summary,
					 const std::string &info,
					 const char *fname, unsigned int lnum) :
	BaseException(true, summary, info, "BaseAbort", fname, lnum)
{
}

//----------------------------------------------------------------------
bool BaseAbort::CheckPoint()
{
    Cosmos::BasicThread::testCancel();  // Test cancelation before anything else.
	return AbortManager::Get().checkPoint();
}

bool BaseAbort::SetActive()
{
	return AbortManager::Get().setActive();
}

void BaseAbort::SetIdle()
{
	return AbortManager::Get().setIdle();
}

//----------------------------------------------------------------------
BaseAbort::ThreadList BaseAbort::GetActiveThreads()
{
	return AbortManager::Get().getActiveThreads();
}

BaseAbort::ThreadList BaseAbort::GetIdleThreads()
{
	return AbortManager::Get().getIdleThreads();
}

BaseAbort::ThreadList BaseAbort::GetAbortThreads()
{
	return AbortManager::Get().getAbortThreads();
}

void BaseAbort::SetAbort(const BaseAbort::ThreadList &threads)
{
	AbortManager::Get().setAbort(threads);
}

void BaseAbort::CreatedThread(ThreadHandle id)
{
	AbortManager::Get().createdThread(id);
}

void BaseAbort::AbortThread(ThreadHandle id)
{
	AbortManager::Get().abortThread(id);
}

void BaseAbort::DeleteThread(ThreadHandle id)
{
	AbortManager::Get().deleteThread(id);
}

unsigned int BaseAbort::GetLostEventCount()
{
	return AbortManager::Get().getLostEventCount();
}

//----------------------------------------------------------------------
//----------------------------------------------------------------------
