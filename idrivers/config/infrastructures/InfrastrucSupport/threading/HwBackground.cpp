/*************************************************************************\
* (c) Copyright 2021-2022, Cohu Corporation                               *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in writing *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.                All Rights Reserved. *
\*************************************************************************/
#include "HwBackground.h" // First include to assure can compile standalone
#include "cosmlib/thread_support/Mutex.h"

using namespace LTXC;
using CommonSys::HwBackground;

namespace {
    class HwBgManager {
        Cosmos::Mutex _mutex;
        std::set<HwBackground::Reporter*> _bgTable; // Set of registered Background objects.
        HwBgManager() {}
        ~HwBgManager() {}
    public:
        static HwBgManager &get() {
            static HwBgManager *self(new HwBgManager); // Compiler assures thread-safe one time instantiation.
            return *self;
        }

        void insert(HwBackground::Reporter *rpt) {
            Cosmos::Mutex::Lock lock(_mutex);
            _bgTable.insert(rpt);
        }
        void erase(HwBackground::Reporter *rpt) {
            Cosmos::Mutex::Lock lock(_mutex);
            _bgTable.erase(rpt);
        }

        bool activityIsPossible() {
            Cosmos::Mutex::Lock lock(_mutex);
            return !_bgTable.empty();
        }

        bool activityIsBusy() {
            Cosmos::Mutex::Lock lock(_mutex);
            for(auto bgRpt : _bgTable)
                if (bgRpt->backgroundActive()) 
                    return true; // Someone is active.
            return false;
        }

        bool waitForActivity(Cosmos::MicroSecDelay &timeOut) {
            Cosmos::Mutex::Lock lock(_mutex);
            bool didTimeout(false);
            for(auto bgRpt : _bgTable) {
                lock.unlock();
                if (!bgRpt->waitFor(timeOut)) didTimeout = true;
                lock.lock();
            }
            if (!didTimeout)
                return true;

            return !activityIsBusy(); // Timeout occured and someone still active, return false.
        }

        HwBgManager(const HwBgManager&) = delete; // No copies
        HwBgManager &operator=(const HwBgManager&) = delete; // No assignment
    };
}

//-----------------------------------------------------------------------
HwBackground::Reporter::Reporter()
{
    HwBgManager::get().insert(this);
}

HwBackground::Reporter::~Reporter()
{
    HwBgManager::get().erase(this);
}

bool HwBackground::WaitForActivity(Cosmos::MicroSecDelay &timeOut)
{
    return HwBgManager::get().waitForActivity(timeOut);
}

bool HwBackground::ActivityIsBusy()
{
    return HwBgManager::get().activityIsBusy();
}

bool HwBackground::ActivityIsPossible()
{
    return HwBgManager::get().activityIsPossible();
}

//-----------------------------------------------------------------------
