#ifndef _CORE_ITADRIVER_H_
#define _CORE_ITADRIVER_H_
/*************************************************************************\    
* (c) Copyright 2011-2011 LTX-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of LTX-Credence.  All use, disclosure, and/or   *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of LTX-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
/*! @file
 *
 * Core::ItaDriver
 *   Instrument(Type) specific CapDriver.
*/
/*
Acknowledgments: Derived from the XTOS ITA::HwDriver implementation.
*/
#include "cosmlib/thread_support/AtomicCounter.h"
#include <string>

namespace LTXC
{
	namespace Core {
		class ItaFactory;

		class ItaDriver {
			mutable Cosmos::AtomicCounter _refCount; 
			ItaFactory &_parent;
		protected: // Only creatable by subClass implementers.
			ItaDriver(ItaFactory &fac);
			virtual ~ItaDriver(); // Only deletable by destroy method.
		public:
			//----------------------------------------------------
			virtual int  getRefCount() const { return _refCount.get(); }
			virtual void incRefCount() const { _refCount.inc(); }
			virtual void destroy()           { if (_refCount.dec()) delete this; }
			//----------------------------------------------------
			ItaFactory &getParent() const { return _parent; }

			virtual const std::string &getName() const;

		private: // Disallow any copies.
			ItaDriver(ItaDriver const &);
			ItaDriver &operator=(ItaDriver const &);
		};
	}
}

#endif //_CORE_ITADRIVER_H_
