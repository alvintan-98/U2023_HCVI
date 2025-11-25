/*************************************************************************\    
* (c) Copyright 2002-2011 LTX-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of LTX-Credence.  All use, disclosure, and/or   *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of LTX-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
/*! @file
 *
 * Cosmos::CapDriver
 *   Any data a driver needs to store in the given context must be stored
 *   in a subclass derived from this object.  The CapDriver/CapArea
 *   objects are common across threads / usages.  Only the CapContext is
 *   unique, and therefore the only place to store data across Cap calls.
*/
/*
Acknowledgments: Derived from the XTOS ITA::HwDriver implementation.
*/

#pragma once

#include "cosmlib/thread_support/AtomicCounter.h"
#include <string>

namespace LTXC
{
	namespace Cosmos {
		class CapFactory;

		class CapDriver {
			mutable AtomicCounter _refCount; 
			CapFactory &_parent;
		protected: // Only creatable by subClass implementers.
			CapDriver(CapFactory &fac);
			virtual ~CapDriver(); // Only deletable by destroy method.
		public:
			//----------------------------------------------------
			virtual int  getRefCount() const { return _refCount.get(); }
			virtual void incRefCount() const { _refCount.inc(); }
			virtual void destroy()           { if (_refCount.dec()) delete this; }
			//----------------------------------------------------
			CapFactory &getParent() const { return _parent; }

			virtual const std::string &getName() const;

			virtual bool supportsGlobalDelay() { return false; }
			virtual void updateGlobalDelay() { }

		private: // Disallow any copies.
			CapDriver(CapDriver const &);
			CapDriver &operator=(CapDriver const &);
		};
	}
}

