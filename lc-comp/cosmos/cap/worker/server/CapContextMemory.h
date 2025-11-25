/*************************************************************************\    
* (c) Copyright 2002-2010 LTX-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of LTX-Credence.  All use, disclosure, and/or   *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of LTX-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
/*! @file
 *
 * Cosmos::CapContextMemory  CAP infastructure baseClass object.  
 *  Used to store Data in the CapContext per driver or area(Named).
 *   Any data a driver needs to store in the given context must be stored
 *   in a subclass derived from this object.  The CapDriver/CapArea
 *   objects are common across threads / usages.  Only the CapContext is
 *   unique, and therefore the only place to store data across Cap calls.
*/
/*
Acknowledgments: Derived from the XTOS ITA::HwContextMemory implementation.
*/

#pragma once

#include "cosmlib/managed_object/ManagedObjectContainers.h"
#include "cosmlib/thread_support/AtomicCounter.h"
#include <string>

namespace LTXC
{
	namespace Cosmos {

		class CapContextMemory {
			mutable Cosmos::AtomicCounter _refCount; // A managed object.
			std::string _name;

		protected:
			CapContextMemory(const std::string &n=""): _name(n) {
			} // Only creatable by subclassing objects.

			void setName(std::string const &name) { _name = name; }

			virtual ~CapContextMemory() { } // Only deletable by destroy method.
		public:
			//----------------------------------------------------
			void incRefCount() const { _refCount.inc(); }
			signed int getRefCount() const { return _refCount.get(); }
			virtual void destroy()   { if (_refCount.dec()) delete this; }
			//----------------------------------------------------

			const std::string &getName() const { return _name; }

		private: // Disallow copies of any kind.
			CapContextMemory(const CapContextMemory&);
			CapContextMemory &operator=(const CapContextMemory&);
		};
	}
}

