#pragma once
/*************************************************************************\
* (c) Copyright 2018 Ltx-Credence Inc, unpublished work.                  *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Credence.  All use, disclosure, and/or       *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/
/** @file
    @brief Semaphore
    @ingroup ExternalBus */
#include <string>
#include <memory>
namespace boost_unison { namespace interprocess { class named_recursive_mutex; }}

namespace LTXC {
    namespace ExtItf {
        /** Simple cross-process mutual-exclusion object
            to prevent multiple processes from trying to use the same external interface. */
        class Semaphore {
        public:
            /** Stack-based object that locks the passed-in Semaphore at construction. */
            class Lock {
            public:
                /** Locks passed-in semaphore until this Lock object goes out of scope. */
                Lock(Semaphore &);
                /** Releases lock on underlying semaphore. */
                ~Lock();
            private:
                /** Reference to the semaphore we keep locked until we go out of scope. */
                Semaphore &_semaphore;
                /** Lock has no assignment operator. */
                Lock &operator=(const Lock &) = delete;
            };
            /** Creates named system-level semaphore (if it doesn't exist). */
            Semaphore(const std::string &);
            /** empty no-op semaphore (for getNullSemaphore). */
            Semaphore();
            /** Closes and removes underlying semaphore. */
            ~Semaphore();
            /** Default empty Semaphore. */
            static Semaphore &getNullSemaphore();
            /** Is this the default  semaphore? */
            bool isNull() { return _isNull; }
        protected:
            /** System-level named semaphore. */
            std::unique_ptr<boost_unison::interprocess::named_recursive_mutex> _internalSemaphore;
        private:
            /** Name used for underlying OS semaphore. */
            const std::string _name;
            /** True if this is the Null semaphore. */
            bool _isNull;
            /** Semaphore cannot be copy constructed. */
            Semaphore(const Semaphore &) = delete;
            /** Semaphore has no assignment operator. */
            Semaphore &operator=(const Semaphore &) = delete;
        };
    }
}
