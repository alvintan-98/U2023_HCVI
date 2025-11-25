/*************************************************************************\
* (c) Copyright 2018 Ltx-Credence Inc, unpublished work.                  *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Credence.  All use, disclosure, and/or       *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/
/** @file
    @brief SemaphoreHelper
    @ingroup ExternalBus */
#pragma once
#include "Semaphore.h"
namespace LTXC {
    namespace ExtItf {
        /** Utility to keep a Semaphore locked across
         * multiple DataAccess and BusAccess operations.
         * This can potentially reduce the overhead of locking
         * and releasing the semaphore for each operation and keep
         * configuration changing between processes to a minimum. */
        class SemaphoreHelper {
        public:
            /** Like a Semaphore::Lock a SemaphoreHelper should be constructed
             * on the stack before multiple successive ExternalInstrument operations. */
            SemaphoreHelper(Semaphore &semaphore = Semaphore::getNullSemaphore());
            /** Releases the lock on the Semaphore passed in to the constructor. */
            ~SemaphoreHelper();
            /** Signifies whether the SemaphoreHelper actually has an underlying Semaphore. */
            bool isValid() const { return _valid; }
            /** Returns an empty SemaphoreHelper. */
            static SemaphoreHelper getNullSemaphoreHelper();
        private:
            /** Underlying lock that persists for the duration of this helper. */
            Semaphore::Lock _lock;
            /** true if this SemaphoreHelper has acquired
             * a lock on a semaphore, otherwise false. */
            bool _valid;
            /** SemaphoreHelper has no assignment operator. */
            SemaphoreHelper& operator=(const SemaphoreHelper &) = delete;
        };
    }
}
