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
 *
 *  class supporting Resource locking across threads for shared 
 *   hardware capabilities (resources).  IE a common TMU/RF Source
 *
*/
/*
Acknowledgments: Copied from XTOS system SW.
*/

#include "ResourceItem.h"
#include "cosmlib/thread_support/Mutex.h"

namespace LTXC
{
	namespace Core {
		namespace TesterBus {

			class SharedResourceItem : public ResourceItem {
            private:
				friend class ResourceManager; // only ResourceManager will delete this class

				virtual ~SharedResourceItem();

				Cosmos::MutexCondition _condMutex; // Signaling mutex to lock access to critical members
                unsigned int _threadID; // the ID of the thread using the resource
                int _count;	// the number of lock() calls made by the thread that owns the resource

                // 10 sec timeout for getting access to the shared resource to prevent dead-lock
                // When debugging this, a INIFINITE value might be more appropriate
                enum { timeout = 10000 };

            public:
				SharedResourceItem(int rnum, const InstrumentInfo &info, RegisterBus&);

                //! thread must call lock() before using a shared resource.
                void lock();

                //! Must be called by thread that calls lock() when done
				void unlock();

                //! Unlock the shared resource regardless of the lock count.
				void release(int hwThreadID);

            private: // disallow copies of any kind.
				SharedResourceItem(const SharedResourceItem&);
				SharedResourceItem &operator=(const SharedResourceItem&);
			};
		}
	}
}
