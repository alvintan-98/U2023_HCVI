/*************************************************************************\
* (c) Copyright 2002-2012, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

#ifndef _RESOURCE_H_
#define _RESOURCE_H_

#pragma once

/*!
 * @file
 * @brief Contains the TesterBus dynamic resource object.
 * @ingroup TesterBus
 *
 * @class LTXC::Core::Resource
 * @brief Resource is a runtime object.  It can be stack or heap based.
 *
 * @{
 * @ingroup TesterBus
*/
/*
Acknowledgments: Copied from XTOS system SW.
*/

#include <vector>
#include "cosmlib/token/NameToken.h"
#include <map>
#include <iostream>
#include "cosmlib/token/TokenCodeSet.h"
#include "cosmlib/thread_support/AtomicCounter.h"
#include "cosmlib/managed_object/ManagedObjectContainers.h"
#include "testerbus/manager/TesterItf.h"
#include "ResourceItem.h"
#include "ResourceGroup.h"

namespace LTXC
{
	namespace Core {
		std::string const allPins = "_AllPins"; //!< allPins
		std::string const ioPins = "_InputOutputPins"; //!< InputOutputPins
		std::string const iPins = "_InputPins"; //!< InputPins
		std::string const oPins = "_OutputPins"; //!< OutputPins
		std::string const pPins = "_PseudoPins"; //!< PseudoPins
		std::string const sPins = "_SupplyPins"; //!< SupplyPins

		class InstrumentTypeInfo;
		class InstrumentInfo;
		class Instrument;

		class ResourceIter;

		//-----------------------------------------------------------------------
		/**
		 * Runtime resource object.  *** Not explicitely Current-Site adjusted.
		 *
		 * This is the main object for runtime resource usage.  It operates
		 * within the scope of the currently defined site-mask, but is not
		 * without knowledge or control by the site-mask.  The iterators for
		 * the resource object do provide iteration on the site adjusted mask.
		 *
		 * @par Example
		 * @code
		 * Insert an example of some code using the class
		 * @endcode
		 *
		 * @sa LTXC::Core::Register, LTXC::Core::HWContext
		 */
		//-----------------------------------------------------------------------
		class Resource : public TesterBus::TesterItf {
			friend std::ostream &operator<<(std::ostream&, const Resource&);
		public:
			Resource();
			Resource(ResourceId const &rsrcId);
			explicit Resource(std::string const &rsrcName, bool *valid = 0);
			explicit Resource(char const *rsrcName, bool *valid = 0);
			Resource(const Resource &rhs);
			virtual ~Resource();

			void clear();

			Resource &operator =(const ResourceId &rsrcId);
			Resource &operator&=(const ResourceId &rsrcId);
			Resource &operator|=(const ResourceId &rsrcId);
			Resource &operator-=(const ResourceId &rsrcId);
			Resource &operator+=(const ResourceId &rsrcId) { return *this |= rsrcId; }

			Resource &operator =(const Resource &rhs);
			Resource &operator&=(const Resource &rhs);
			Resource &operator|=(const Resource &rhs);
			Resource &operator-=(const Resource &rhs);
			Resource &operator+=(const Resource &rhs) { return *this |= rhs; }
                        bool     operator<(const Resource &rhs) const  { return _rsrcMask < rhs._rsrcMask; }

			//! Basic logical / set-associative methods, operating on the internal rsrcMask.
			bool any()   const                             { return _rsrcMask.any();   }
			bool empty() const                             { return _rsrcMask.empty(); }
			bool isSingle () const                         { return _rsrcMask.isSingle(); }
			bool operator==    (const Resource &rhs) const { return _rsrcMask == rhs._rsrcMask; }
			bool operator!=    (const Resource &rhs) const { return _rsrcMask != rhs._rsrcMask; }

			//! Set manipulation style test operators.
			bool hasIntersect  (const Resource &rhs) const { return _rsrcMask.hasIntersect  (rhs._rsrcMask); }
			bool hasIntersect  (const Cosmos::BitMask &msk) const { return _rsrcMask.hasIntersect(msk); }
			bool hasIntersect  (const ResourceId &rsrcItem) const;
			bool hasConjunction(const Resource &rhs) const { return _rsrcMask.hasConjunction(rhs._rsrcMask); }
			bool hasUnion      (const Resource &rhs) const { return _rsrcMask.hasUnion      (rhs._rsrcMask); }
			bool isInclusive   (const Resource &rhs) const { return _rsrcMask.isInclusive   (rhs._rsrcMask); }
			bool isExclusive   (const Resource &rhs) const { return _rsrcMask.isExclusive   (rhs._rsrcMask); }

            // Fast check interface for performance reasons.
			bool contains (const ResourceItem &rItm, bool checkSite=false) const { 
                return _rsrcMask[rItm.getRsrcNum()] && (!checkSite || getSiteRsrcs()[rItm.getRsrcNum()]); }

			//! Logic style test operators.
			bool isAndEmpty    (const Resource &rhs) const { return !hasIntersect  (rhs); }
			bool isXorEmpty    (const Resource &rhs) const { return !hasConjunction(rhs); }
			bool isOrEmpty     (const Resource &rhs) const { return !hasUnion      (rhs); }
			bool fullyContains (const Resource &rhs) const { return  isInclusive   (rhs); }

			// *** Use Construct for name, since the mask can-not be returned static const.
			//  The main resource object must construct the mask and apply the site mask.
			virtual Cosmos::BitMask constructMask(bool applySiteMask = true) const { 
				Cosmos::BitMask tmpMsk (_rsrcMask);
				if (applySiteMask) tmpMsk &= getSiteRsrcs();
				return tmpMsk;
			}
			virtual void constructMask(Cosmos::BitMask &msk, bool applySiteMask = true) const { 
				msk  = _rsrcMask;
				if (applySiteMask) msk &= getSiteRsrcs();
			}
			virtual void andToMask(Cosmos::BitMask &msk, bool applySiteMask = true) const { 
				msk &= _rsrcMask; // Anding down assures no (size) grow over given mask.
				if (applySiteMask) msk &= getSiteRsrcs();
			}
			virtual const Cosmos::BitMask &getSiteRsrcs() const { // allow SitelessHwResource to overload.
				return TesterItf::getSiteRsrcs(); 
			}

			//------------------------------------------
			//! Optimized ITA area support interfaces.
			bool updateId(const Cosmos::NameToken &token);
			bool isEquivalent(const ResourceId&) const;
			bool isEquivalent(const Resource&) const;

			bool siteAny() const { 
				return _rsrcMask.hasIntersect(getSiteRsrcs());
			}

			//-----------------------------------------------
			//! Null objects are returned if Resource is empty. 
			//  Use Id interface to determine if valid.
			const ResourceItem   &getFirstResourceItem() const;
			const InstrumentTypeInfo &getInstrTypeInfo() const;
			const InstrumentInfo         &getInstrInfo() const;
			RegisterBus                &getRegisterBus() const;

			//-----------------------------------------------
			//! Null returned if mixed/null instrument group.
			const InstrumentTypeInfo *currInstrTypeInfo() const;
			const InstrumentInfo         *currInstrInfo() const;
			InstrumentBase          *currInstrumentBase() const;
			RegisterBus                *currRegisterBus() const;

			Instrument                  &getInstrument() const; // Throws exception if instrument is not valid.

			//-----------------------------------------------
			int getSiteId() const;           // Returns -1 if a mixed/null site group.
			int getSlotId() const;           // Returns -1 if a mixed/null slot group.
			int getInstrItemId() const;      // Returns -1 if a mixed/null instrItem group.
			int getInstrTypeId() const;      // Returns -1 if a mixed/null instrType group.
			int getInstrRelativeId() const;  // Returns -1 if a mixed/null instrItem group.
			std::string getPogoName() const; // Returns PogoName of resource of group.

			//--------------------------------------------
			// Attribute handling for Resource area, exactly matches capability in HW Signal area.
			//  If the accumSet is given, it is cleared and then filled for the given token, 
			//  otherwise the given Resource Object's top-level AttributeSet is returned.
			//  Also, if the accumSet is given and the top-level group does not define the token,
			//   and the grouping mode is Or / And, the attributes of the underlying signals are 
			//   Or'd or And'd into the provided accumSet.
			typedef enum { GroupNone, Or, And } AttributeGroupingMode;
			typedef std::set<std::string> AttributeList;
			AttributeList const &getAttribute(std::string const &token, 
											  AttributeList *accumSet = 0, 
											  AttributeGroupingMode grpMode = GroupNone) const;
			bool testAttribute(const std::string &token, const std::string &value,
							   AttributeGroupingMode grpMode = GroupNone) const;

			//! Built in Resource "Type" attribute flags.
		    //  NOTE: If a new PinType is added, MAX_PIN_TYPE must be changed to the highest number.
			enum PinType {IN_PIN = 0x01, OUT_PIN = 0x02, 
						  INOUT_PIN = 0x04, PSEUDO_PIN = 0x08, 
						  SUPPLY_PIN = 0x10, MAX_PIN_TYPE = 0x10
			};
			// Special attribute check for "Type" info, return is OR of enum PinType codes.
			unsigned int getTypeInfo(AttributeGroupingMode grpMode = GroupNone) const;
			// Token code set for enum PinType string encoding.
			static const Cosmos::TokenCodeSet &getTypeTokenCodeSet();

			int getNumInstrTypes() const;      // Returns num Instrument types selected.
			int getNumSlots() const;           // Returns num Slots selected.
			int getNumSites() const;           // Returns num Sites selected.
			int getNumResourceItems() const;   // Returns num resourceItems selected.
			int getArraySize() const;          // Returns numSites * numSignals in current ITA call

			virtual const std::string &getName() const;

			void displayInternals(std::ostream &str) const;

			typedef std::map<std::string, AttributeList> AttributeMap;
			void setAttributeMap(AttributeMap const &atMap);

			//----------------------------------------------------------------
			// Rsrc to ItaArray item index,  for usage with ITA arrays.
			//  RsrcIndexTable is indexed from the Rsrc family iterators.
			//  Access from the Resource at runtime is by:
			//
			//  Suppliers of the RsrcIndexInfo must implement the isValid to
			//   validate/build/rebuild the table when isValid is called.
			//   This is done so the table is only built when actually needed.
			//
			//    For programming HDW,  do: 
            //       int idx(*rsrc.getArrayIndexIter());
			//       if (idx >= array.size()) idx = 0;
            //       myVal = array[idx];
			//
			//    For returning values, do:
			//      for (ArrayIndexIter aIdx(rsrc.getArrayIndexIter(array.size())); !aIdx.atEnd(); ++aIdx)
			//          if (*aidx < array.size()) array[*aIdx] = valueToReturn;
			//
			//  This support user defined signalRefs which have duplicate entries.
			//  For programming the Hardware, there can only be one value.
			//   This is the first index in the multi value version.
			// WARNING: this table is shared between multiple Resource
			// instances so access to it must be thread-safe.
			//------------------------------------------------------------------
			class ArrayIndexIter {
			public:
				typedef std::vector<unsigned int> IndexTbl;
				virtual ~ArrayIndexIter() {}

				// Empty constructor.
				ArrayIndexIter(): _idx(-1), _item(0), _mTbl(0) {}
				// Single value construction.
				ArrayIndexIter(unsigned int v): _idx(0), _item(v), _mTbl(0) {}
				// Multi-value index table construction.
				ArrayIndexIter(const IndexTbl &tbl): _idx(0), _item(0), _mTbl(&tbl) {
					if (tbl.size() > 0) _item = tbl[0];
					else _idx = -1;
				}
				ArrayIndexIter(const ArrayIndexIter &rhs):
					_idx(rhs._idx), _item(rhs._item), _mTbl(rhs._mTbl) {}

				ArrayIndexIter &operator=(const ArrayIndexIter &rhs) {
					if (this == &rhs) return *this;
					_idx  = rhs._idx; 
					_item = rhs._item; 
					_mTbl = rhs._mTbl;
					return (*this);	
				}

				int numItems() const {  // Number of index items.
					if (_idx >= 0) return (_mTbl) ? _mTbl->size() : 1;
					return 0; 
				}
				ArrayIndexIter &operator++() { // Only support pre-increment.
					if (!_mTbl || (++_idx >= (int)_mTbl->size())) 
						_mTbl = 0, _idx = -1, _item = 0;
					else 
						_item = (*_mTbl)[_idx];
					return *this;
				}
				unsigned int operator*() const { return _item; } // Return array Index value.
				bool atEnd() const { return _idx<0; } // See if at end of iteration.
				
			protected:
				int          _idx;  // Current iter index.
				unsigned int _item; // Current iter value.
				const IndexTbl *_mTbl; // MultiValue indexTbl reference.
			};
			//----------------------------------------------------------------
			typedef std::vector<unsigned int> RsrcIndexTbl;
			typedef std::map<unsigned int, ArrayIndexIter::IndexTbl> DuplicateRsrcIndexMap;
			class RsrcIndexInfo {
				mutable Cosmos::AtomicCounter _refCount;
			protected:
				RsrcIndexTbl          _indexTbl;
				DuplicateRsrcIndexMap _dupMap;
				int                   _arraySize; // size of the array returned by getXarray

				virtual ~RsrcIndexInfo() {}; // Only deletable by baseclass destroy method.
			public:
				signed int getRefCount() const { return _refCount.get(); }
				void incRefCount() const { _refCount.inc(); }
				void destroy()           { if (_refCount.dec()) delete this; }

				RsrcIndexInfo() {};

				virtual bool isValid() = 0;
				bool hasDups() const { return !_dupMap.empty(); }
				int getArraySize() { return _arraySize; }

				RsrcIndexTbl        &indexTbl() { return _indexTbl; }
				DuplicateRsrcIndexMap &dupMap() { return _dupMap;   }

			private: // Disallow copies of any kind.
				RsrcIndexInfo(const RsrcIndexInfo&);
				RsrcIndexInfo &operator=(const RsrcIndexInfo&);
			};
			const RsrcIndexTbl *currRsrcIndexTbl() const;
			ArrayIndexIter getArrayIndexIter() const;

			void setIndexInfo(RsrcIndexInfo *indexInfo);
			void setIndexInfo(const Resource &rhs);
			void clearIndexInfo();

			//----------------------------------------------------------------
		protected:
			// Fast access bit mask of current contents.
			Cosmos::BitMask _rsrcMask;
			unsigned int _updCount;

			virtual const char *baseName() const;

		private:

			void print(std::ostream &str) const;
			const ResourceId *_findIndexId(const Cosmos::NameToken&);

			//Resource data.
			friend class ResourceIter;

			const ResourceId *_rsrcId; // For single level Resources, this is used.
				
			// This baseIndex is used for ITA array indexing, and is the 
			//  base index into the array for this resource object.  The 
			//  various iterators take this and pass it on.  However any
			//  actions (copy/and/or'ing) of the resource object will 
			//  destroy the reference, as it is only applicable in context 
			//  of the interation hierarchy from the initial ITA call.
			// NOTE:: Explicit copy is supported with setRsrcTbl but 
			//        caller is responsible to assure this is valid.
			unsigned short _baseIndex;
			Cosmos::ManagedObjectPointer<RsrcIndexInfo> _indexInfo;
			ArrayIndexIter _getIndexIter(int idx) const;

			// AttributeMap, reference taken from upper level signal area.
			const AttributeMap *_atMap;

			//--------------------------------------------------
			// Helper table to maintain the built-up Resource name.
			//  Collects the &|- rsrcIds so the print of the name is correct.
			enum sType { NoOp=-1, TypeMask=0x7,
						 SetOp=0, AndOp=1, OrOp=0x2, SubOp=0x4,
						 Mixed=8,AndMix=9,OrMix=0xa,SubMix=0xc };
			class StackItem {
			public:
				enum sType _iType;
				const ResourceId *_rId;
				StackItem(): _iType(NoOp), _rId(0) {}
				StackItem(enum sType t, const ResourceId *r): _iType(t), _rId(r) {}
				StackItem(const StackItem &rhs): _iType(rhs._iType), _rId(rhs._rId) {}
				StackItem &operator=(const StackItem &rhs) {
					if (&rhs != this) { _iType = rhs._iType; _rId = rhs._rId; }
					return *this; }
			};
			typedef std::vector<StackItem> RsrcIdStack;
			int _stackState;
			RsrcIdStack _nameStack; // Current list of built-up rsrcIds, reduced by getName.
			mutable std::string  _currName; // Current name 
			mutable unsigned int _nameCount; // Update count last time name was built.
			void _buildName() const;
			void _stackClr(const ResourceId *rId);
			void _stackSet(const Resource &rhs);
			void _stackAnd(const Resource &rhs);
			void _stackOr (const Resource &rhs);
			void _stackSub(const Resource &rhs);
		};
	}
}
//! @}

#endif
