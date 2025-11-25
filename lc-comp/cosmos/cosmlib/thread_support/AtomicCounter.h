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
#ifndef ATOMIC_COUNTER_H  // fixed the redefinition when file got copied to /vobs/release/3pdi...
#define ATOMIC_COUNTER_H

#include <atomic>

/*! @file
This file contains: Atomic counter.
  Provides threadsafe increment, decrement and test of a 32-bit counter
  without requiring Critical Sections. Typically used for reference
  counting an object that can be shared between threads.
  @warning contains non-portable assembler source
*/
/*
Acknowledgments: Copied from XTOS system SW and eliminated Windows OS support.
*/

namespace LTXC
{
    namespace Cosmos
    {

        class AtomicCounter
        {
        public:
            //! Initializes the counter to zero.
            AtomicCounter(): _count(0) {};

            //! Initializes the counter from arg.
            AtomicCounter(int count): _count(count) {};

            //! Does nothing
            ~AtomicCounter() {};

            //! Simple equal operator. Sets the count.
            AtomicCounter &operator=(int rhs)
            {
                _count.store(rhs);  // Watch out boost::memory_order_acq_rel triggers crash (process abort) some times with store.
                return *this;
            }

            //! What is the current count value?
            int get() const { return _count.load(); } //boost::memory_order_consume); };

            //! Atomic increment.
            void inc()
            {
                _count.fetch_add(1); //, boost::memory_order_consume);
            };

            //! Atomic decrement
            // @returns true if the count is less than or equal to zero after the decrement.
            bool dec()
            {
                return (_count.fetch_sub(1) <= 1); //, boost::memory_order_acq_rel) <= 1);
            };

        private:
            //! The underlying counter that this class has wrapped.
            std::atomic<int> _count;
        };
    }
}
#endif // ATOMIC_COUNTER_H
