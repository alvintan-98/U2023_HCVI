/*************************************************************************\    
* (c) Copyright 2023-2023 Cohu Inc, unpublished work.                     *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Cohu.  All use, disclosure, and/or           *
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Cohu.  All Rights Reserved.                                        *
\*************************************************************************/    

#pragma once

/*! @file
 *  
 * Cosmos::SysMutex.
 *   Provides a system level mutex for usage across processes on a CPU host.
 *     Initial usage is for shared HW locking access for one usage at a time.
 *
*/
//-----------------------------------------------------------------------------
#include "cosmlib/thread_support/Mutex.h"
#include "cap/area/CapArea.h"
#include <string>

namespace LTXC
{
	namespace Cosmos {

        class SysMutex {
            Cosmos::CapArea::Pointer _sysCap; // System Mutex for locking across processes.
            Cosmos::Mutex _localMu; // Used within the process to lock across threads.
            std::string   _name;
        public: // With no serverName, acts as a local Process mutex.
            SysMutex(const std::string &name, const std::string &svrName="");
            SysMutex(const std::string &name, bool findSysServer); // Use RootNavigator to find server.
            SysMutex(const std::string &name, Cosmos::CapArea::Pointer svr);
            ~SysMutex();

            const std::string &name() const { return _name; }

            class Lock {  // Provides unique access to the SysMutex protected area.
                SysMutex            &_sysMu;
                Cosmos::Mutex::Lock  _lock;
                double _timeOut;
                bool _hasLock;
            public:
                Lock(SysMutex&, bool lockIt, double tout=120); //! Take ownership of the SysMutex, 2minute timeout.
                Lock(SysMutex&, double tout=120);              //! Take ownership of the mutex in locked state.
                virtual ~Lock();              //! Release the lock.

                void unlock(); //! Explict unlock.
                void lock();   //! Explict lock, to support lock/unlock with auto-destruction protection.

                bool isLocked() const { return _hasLock; }
                double getTimeout() const { return _timeOut; }
                void   setTimeout(double v) { _timeOut = v; }
                
                class WaitForSingleExecute { // Wait for all participating processes to reach this locked-wait condition.
                    Lock &_ctxLock; // If not locked on entry. will be locked.
                    bool _selfExec;
                    bool _disabled;  // WaitForOthers is disabled, selfExec is always true.  markComplete will unlock if requested.
                public:
                    WaitForSingleExecute(Lock&, const std::string&, bool disable=false); //! Wrap locked mutext and wait for others to reach this point.
                    virtual ~WaitForSingleExecute(); //! Single execution complete, SysMutex still locked, unless markComplete explicitly called.

                    static void setNumExpectedPlayers(int); // Single exec will wait for this number of process/threads (players).

                    bool selfExecute() const; // Returns true for process that is selected to execute the SingleExecute code section
                    bool isLocked()    const { return _ctxLock.isLocked(); }

                    void markComplete(bool unlock=true); //! Explict mark complete.
                    
                    WaitForSingleExecute(const WaitForSingleExecute&) = delete;            // No copies
                    WaitForSingleExecute &operator=(const WaitForSingleExecute&) = delete; // No assignment
                };

                Lock(const Lock&) = delete;            // No copies
                Lock &operator=(const Lock&) = delete; // No assignment
            };

            SysMutex(const SysMutex&) = delete;            // No copies
            SysMutex &operator=(const SysMutex&) = delete; // No assignment
        };
	}
}

//-----------------------------------------------------------------------------
