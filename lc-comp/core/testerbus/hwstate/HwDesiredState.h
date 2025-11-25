#pragma once
/*************************************************************************\
* (c) Copyright 2002-2022, Cohu Corporation                               *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in writing *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.                All Rights Reserved. *
\*************************************************************************/
// WAF- Brought over from XTOS/Sapphire.
// See HWStateTable.h for top-level definition.

#include "cosmlib/token/NameToken.h"
#include "cosmlib/thread_support/AtomicCounter.h"
#include <map>
#include <ostream>

namespace LTXC 
{
	namespace Core {

		namespace TesterBus {
			// HwCacheKey is a uniqueId for a HwCache object.
			typedef unsigned long long HwStateUniqueId;

			class HwStateUniqueIdSet {
				class UInt { // Self initializing UnsignedInt to allow std::map auto construction.
					unsigned int _val;
				public:
					~UInt() {};
					UInt(): _val(0) {}; // Self init to 0.
					UInt(unsigned int v): _val(v) {};
					UInt(const UInt &rhs): _val(rhs._val) {};
					UInt &operator=(const UInt &rhs) {
						if (this != &rhs) _val = rhs._val;
						return *this; }
					operator unsigned int() const { return _val; };
				};
				typedef std::map<HwStateUniqueId, UInt> IdMap;
				IdMap _idMap;
			public:
				HwStateUniqueIdSet() { 
				};
				HwStateUniqueIdSet(const HwStateUniqueIdSet &rhs):
					_idMap(rhs._idMap) {
				};

				HwStateUniqueIdSet &operator=(const HwStateUniqueIdSet &rhs) {
					if (this != &rhs) _idMap = rhs._idMap; 
					return *this;
				};

				HwStateUniqueIdSet &operator+=(const HwStateUniqueIdSet &rhs) {
					if (this != &rhs) _idMap.insert(rhs._idMap.begin(), rhs._idMap.end()); 
					return *this;
				};

				bool isValid(const HwStateUniqueIdSet &rhs) const {
					for(IdMap::const_iterator itr(rhs._idMap.begin()), end(rhs._idMap.end()), 
							myEnd(_idMap.end()); itr != end; ++itr) {
						IdMap::const_iterator found(_idMap.find(itr->first));
						if ((found == myEnd) || (found->second != itr->second)) 
							return false; // Value not included or counts do not match.
					}
					return true; // Got thru loop, must be valid.
				};
				bool operator==(const HwStateUniqueIdSet &rhs) const { // For exact match, sizes must be equal.
					return (_idMap.size() == rhs._idMap.size()) && isValid(rhs);
				};
				bool operator!=(const HwStateUniqueIdSet &rhs) const {
					return !(*this == rhs);
				};

				bool areIdsValid(const HwStateUniqueIdSet &rhs) const {
					for(IdMap::const_iterator itr(rhs._idMap.begin()), end(rhs._idMap.end()), 
							myEnd(_idMap.end()); itr != end; ++itr) {
						IdMap::const_iterator found(_idMap.find(itr->first));
						if (found == myEnd) return false; // Id not included. Not valid.
					}
					return true; // Got thru loop, must be valid.
				};
				bool hasSameIds(const HwStateUniqueIdSet &rhs) const { // For exact match, sizes must be equal.
					return (_idMap.size() == rhs._idMap.size()) && areIdsValid(rhs);
				};

				template <class T> HwStateUniqueIdSet &operator+=(const T *obj) {
					if (obj)
						_idMap[obj->getUniqueId()] = obj->getUpdateCount();
					return *this;
				};

				template <class T> bool isValid(const T *obj) const {
					if (!obj) return true;
					IdMap::const_iterator found(_idMap.find(obj->getUniqueId()));
					return (found != _idMap.end()) && (found->second == obj->getUpdateCount());
				};

				bool        empty() const { return _idMap.empty(); }
				unsigned int size() const { return _idMap.size(); }
				bool count(HwStateUniqueId id) const { return _idMap.find(id) != _idMap.end(); }
				void clear() { _idMap.clear(); }

				typedef IdMap::const_iterator const_iterator;
				const_iterator begin() const { return _idMap.begin(); }
				const_iterator end()   const { return _idMap.end(); }
			};


			class HwDesiredState { // A Cosmos::ManagedObject
				// Helper function for printing.
				friend std::ostream &operator<<(std::ostream &ostr, const HwDesiredState &rhs);

				const Cosmos::KeyNameToken &_key;
				mutable Cosmos::AtomicCounter _refCount; 
				HwStateUniqueId _uniqueId; // Our unique Id.
				unsigned int _updateCount; // Update count of our contents.
				unsigned int _buildCount; // Count last time our HwImage(s) were validated / rebuilt.

			protected:
				void updateCount()   { ++_updateCount; }
				// Rebuilt inc's count and saves it. If child HwState, updatecount from parent is saved.
				virtual void setRebuilt() { updateCount(); _buildCount = getUpdateCount(); } 

				// Print self to ostream, without CR, subclasses needs to extend to print pertinent info.
				virtual void print(std::ostream&) const; // Protected to force usage of stdout<<*this;

				virtual ~HwDesiredState(); // Only deletable via destroy method.

				// Only createable by subclassing obects.
				HwDesiredState(const Cosmos::KeyNameToken &t);

			public:
				// *************************************************
				// ***** Required method for all HwDesiredState subClasses:
                // Should be implemented as a static method at subclass level.
				// static const Cosmos::KeyNameToken &getLookupKey() =0;
				// *************************************************
				// This is for other objects to get access to the lookup key in-order
				//  to access the HwDesiredState from the HwStateTable.  There is no-way 
				//  in C++ to define a pure-virtual static method that must be 
				//  implemented, so this must be done as a standard practice.
				// *************************************************

				//----------------------------------------------------
				int  getRefCount() const { return _refCount.get(); }
				void incRefCount() const { _refCount.inc(); }
				void destroy()           { if (_refCount.dec()) delete this; }
				//----------------------------------------------------
				const Cosmos::NameToken::KeyType getKey() const { return _key.key(); }
				const std::string           &getKeyName() const { return _key.getName(); }
				const Cosmos::KeyNameToken &getKeyToken() const { return _key; }
				HwStateUniqueId             getUniqueId() const { return _uniqueId; }
				//----------------------------------------------------
				// These are used for Cache management.
				static bool doesExist(HwStateUniqueId);
				static bool doesExist(const HwStateUniqueIdSet&);
				//----------------------------------------------------
				// These are for Sw debug information, 
				//  available thru the ita.getArea("Debug","") area;
				static unsigned int getNumStates(bool existing);
				static void displayExistingStates(std::ostream&);
				static void getExistingStateSet(HwStateUniqueIdSet&);
				//----------------------------------------------------
				// The following is for SW debug only.  
				//  Access to the HwDesiredState is **NOT** thread-safe.
				//  Used in conjunction with HwStateItem static debug methods.
				//  Returns non-zero when the uniqueId is a HwDesiredState.
				static const HwDesiredState *getDesiredState(HwStateUniqueId);
				//----------------------------------------------------

				// Used to display full HwStateInfo.  Display initiated from ita Debug.HwState.XX common area.
				// Sub classes need sub-class to implement display methods.  Base implementation just 
				//  displays the one-line 'stdout<<*this' information provided by the print mechanism.
				virtual void display(std::ostream&, bool fullDetails=true, const std::string &offs="") const;

				unsigned int  getUpdateCount() const { return _updateCount; }
				unsigned int   getBuildCount() const { return _buildCount; }
				virtual bool needsValidation() const { return _buildCount != getUpdateCount(); }
				void setReValidate() { updateCount(); }

				HwDesiredState(const HwDesiredState&) = delete; // No Copies.
				HwDesiredState &operator=(const HwDesiredState&) = delete; // No assignment.
			};
		}
	}
}
