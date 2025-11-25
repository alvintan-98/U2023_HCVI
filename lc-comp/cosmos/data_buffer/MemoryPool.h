#pragma once
/*************************************************************************\
* (c) Copyright 2021-2021, Cohu Corporation                               *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in writing *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.                All Rights Reserved. *
\*************************************************************************/
// 
// NamedBuffer::MemoryPool- A singleton manager that manages the NameBuffer memory pool
//
#include <iostream>

namespace LTXC {
  namespace NamedBuffer { 

    // interface to memory management
    class MemoryPool {
    public:
      static MemoryPool &get();

      virtual unsigned resizeIfNeeded(void *&, unsigned reqBytes, unsigned curBytes) = 0;
      virtual void releaseData(void*, unsigned) = 0;

      virtual std::ostream &display(std::ostream &stm, int verboseLevel = 0) const = 0;

      MemoryPool(MemoryPool const &) = delete; // no copies
      MemoryPool(MemoryPool &&) = delete; // no move
      MemoryPool &operator=(MemoryPool const &) = delete; // no assignment

    protected:
      MemoryPool() {}
      virtual ~MemoryPool() {} // Allow different memory managers where needed
    };

    std::ostream &operator<<(std::ostream &stm, MemoryPool const &self);
  }
}
