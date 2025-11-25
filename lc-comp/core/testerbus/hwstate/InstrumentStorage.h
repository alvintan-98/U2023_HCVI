#pragma once
/*************************************************************************\
* (c) Copyright 2002-2022, Cohu Corporation                               *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in writing *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.                All Rights Reserved. *
\*************************************************************************/
//-----------------------------------------------------------------------------
/**
 * Instrument Storage class
 *
 * The base class to store any persistent memory such as patterns or chains.
 */
// WAF- Brought over from XTOS/Sapphire.
//-----------------------------------------------------------------------------
#include <string>
#include "cosmlib/token/NameToken.h"
#include "cosmlib/thread_support/AtomicCounter.h"

namespace LTXC
{
	namespace Core{
		namespace TesterBus {

			class InstrumentStorage {
				// Helper function for printing.
				friend std::ostream &operator<<(std::ostream &ostr, const InstrumentStorage &rhs);

				const Cosmos::KeyNameToken &_key;
				mutable Cosmos::AtomicCounter _refCount;

			protected:
				// Print self to ostream, without CR, subclasses needs to extend to print pertinent info.
				virtual void print(std::ostream&) const; // Protected to force usage of stdout<<*this;
				virtual ~InstrumentStorage() {}; // Only deletable via destroy method.

				// Only creatable by sub-class objects.
				InstrumentStorage(const Cosmos::KeyNameToken &t): _key(t) {}

			public:
				// *************************************************
				// ***** Required method for all InstrumentStorage subClasses:
				//  static const Cosmos::KeyNameToken &getLookupKey() =0;
				// *************************************************
				// This is for other objects to get access to the lookup key in-order
				//  to access the InstrumentStorage from the HwStateTable.  There is 
				//  no-way in C++ to define a pure-virtual static method that must 
				//  be implemented, so this must be done as a standard practice.
				// *************************************************

				//----------------------------------------------------
				int  getRefCount() const { return _refCount.get(); }
				void incRefCount() const { _refCount.inc(); }
				void destroy()           { if (_refCount.dec()) delete this; }
				//----------------------------------------------------
				const Cosmos::NameToken::KeyType getKey() const { return _key.key(); }
				const std::string           &getKeyName() const { return _key.getName(); }
				const Cosmos::KeyNameToken &getKeyToken() const { return _key; }
				//----------------------------------------------------

				// Used to display full HwStateInfo.  Display initiated from ita Debug.HwState.XX common area.
				// Sub classes need sub-class to implement display methods.  Base implementation just 
				//  displays the one-line 'stdout<<*this' information provided by the print mechanism.
				virtual void display(std::ostream&, bool fullDetails=true, const std::string &offs="") const;

				InstrumentStorage(const InstrumentStorage&) = delete; // No copies.
				InstrumentStorage &operator=(const InstrumentStorage&) = delete; // No assignment.
			};
		}
	}
}
