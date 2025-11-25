#pragma once
/*************************************************************************\
* (c) Copyright 2002-2021, Cohu Corporation                               *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in writing *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.                All Rights Reserved. *
\*************************************************************************/
// WAF- Brought over from XTOS/Sapphire.
// See HWStateTable.h for top-level definition.
#include "HwDesiredState.h"
#include "cosmlib/managed_object/ManagedObjectContainers.h"

namespace LTXC 
{
	namespace Core {

		namespace TesterBus {

			class HwStateItem { // A Cosmos::ManagedObject type of object.
				// Helper function for printing.
				friend std::ostream &operator<<(std::ostream &ostr, const HwStateItem &rhs);

				const Cosmos::KeyNameToken &_key;
				HwStateUniqueId _uniqueId; // Our unique Id.
				const bool _siteAware;
				mutable Cosmos::AtomicCounter _refCount; 

                Cosmos::ManagedObjectPointer<HwDesiredState> _parent;  // Our parent HwDesiredState (optional).
				unsigned int _updateCount; // Update count of our contents.
				unsigned int _buildCount; // Count last time our HwImage was validated / rebuilt.
				//  If we have a parent, this is the updateCount from it.

			protected:
				void updateCount() { ++_updateCount; }
				// Rebuilt inc's count and saves it. If child HwState, updatecount from parent is saved.
				virtual void setRebuilt()  { updateCount(); _buildCount = getUpdateCount(); } 

				// Print self to ostream, without CR, subclasses needs to extend to print pertinent info.
				virtual void print(std::ostream&) const; // Protected to force usage of stdout<<*this;

				virtual ~HwStateItem(); // Only deletable via destroy method.

				// Only createable by subclassing objects
				HwStateItem(const Cosmos::KeyNameToken &t, HwDesiredState *parent, bool isSiteAware);

			public:
				// *************************************************
				// ***** Required method for all HwStateItems subClasses:
				//  static const Cosmos::KeyNameToken &getLookupKey() =0;
				// *************************************************
				// This is for other objects to get access to the lookup key in-order
				//  to access the HwStateItem from the HwStateTable.  There is no-way 
				//  in C++ to define a pure-virtual static method that must be 
				//  implemented, so this must be done as a standard practice.
				// *************************************************

				//----------------------------------------------------
				virtual int  getRefCount() const { return _refCount.get(); }
				virtual void incRefCount() const { _refCount.inc(); }
				virtual void destroy()           { if (_refCount.dec()) delete this; }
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
				// These are for Ita Sw debug information, 
				//  available thru the ita.getArea("Debug","") area;
				static unsigned int getNumHwStates(bool existing);
				static void displayExistingHwStates(std::ostream&);
				static void getExistingHwStateSet(HwStateUniqueIdSet&);
				// The following is for Ita SW debug only.  
				//  Access to the HwStateItem is **NOT** thread-safe.
				static const HwStateItem *getHwState(HwStateUniqueId);
				//----------------------------------------------------

				// Used to display full HwStateInfo.  Display initiated from ita Debug.HwState.XX common area.
				// Sub classes need sub-class to implement display methods.  Base implementation just 
				//  displays the one-line 'stdout<<*this' information provided by the print mechanism.
				virtual void display(std::ostream&, bool fullDetails=true, const std::string &offs="") const;

				// For HwStateItems which are HwDesiredState- HwImages, 
				//  this it the link back to the parent HwDesiredState data.
				virtual HwDesiredState *getParent() const { return _parent.get(); }

				virtual unsigned int     getUpdateCount() const { return _parent.valid() ? _parent->getUpdateCount() : _updateCount; }
				virtual unsigned int      getBuildCount() const { return _buildCount; }
				virtual bool needsValidation() const { return _buildCount != getUpdateCount(); }

				// Is cache siteAware on the per-item basis.  Affects the isCorrupted test for need to reload.
				//  Default is cache is siteAware when loaded to HW.
				bool isHwLoadSiteAware() const { return _siteAware; }

				HwStateItem(const HwStateItem&) = delete; // No copies.
				HwStateItem &operator=(const HwStateItem&) = delete; // No assignment.
			};

			// A contained HwStateItem, for use when the HwDesiredState is the HwImage to be loaded.
			// This object uses the parent (HwDesiredState memory management capability).
			class HwDesiredStateHwImage : public HwStateItem {
				// Our parent HwDesiredState pointer CANNOT be managed otherwise a reference loop is created
				//  so that the objects are never deleted.  Which is the whole reason this object is needed.
				HwDesiredState *_parent;
				//----------------------------------------------------
				int  getRefCount() const { return _parent->getRefCount(); }
				void incRefCount() const { _parent->incRefCount(); }
				void destroy()           { _parent->destroy(); }
				//----------------------------------------------------
 				void updateCount() { _parent->setReValidate(); }
				void setRebuilt()  { }
				//----------------------------------------------------
				HwDesiredState   *getParent() const { return _parent; }
				unsigned int getUpdateCount() const { return _parent->getUpdateCount(); }
				unsigned int  getBuildCount() const { return _parent->getBuildCount(); }
				bool needsValidation() const { return _parent->needsValidation(); }

				void print(std::ostream &ostr) const;

			public:
				HwDesiredStateHwImage(const Cosmos::KeyNameToken &t, bool isSiteAware):
					HwStateItem(t, 0, isSiteAware), _parent(0) {};
				~HwDesiredStateHwImage() {}; // Directly deleteable so can be a member of parent.
				void setParent(HwDesiredState* p) { _parent = p; }

				HwDesiredStateHwImage(const HwDesiredStateHwImage&) = delete; // No copies.
				HwDesiredStateHwImage &operator=(const HwDesiredStateHwImage&) = delete; // No assignment.
			};
		}
	}
}
