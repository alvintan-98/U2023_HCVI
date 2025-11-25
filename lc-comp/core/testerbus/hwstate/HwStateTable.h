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
 * HwStateTable class
 *
 * A singleton class which stores the Per-ThreadableUnit - Instrument data.
 *
 *  Three main Objects are available per ThreadableUnit / NameArea.
 *
 *     desiredState = the desired state of the Hw <HwStateItem> 
 *                    for the current test context.
 *        For HwDriverCaches is cleared when the context is released.
 *         see Twiki/XtosArchitecture/HwStateTable and HwDriver
 *
 *        ** There is an enummurated stateCode associated with the 
 *           desiredState to help others see where this HwStateItem 
 *           is in the setup process for the context.
 *
 *     loadedState  = <HwStateItem> last loaded to the Hw.
 *
 *        ** The HwStateTable saves the buildCount and siteMask 
 *           at the time the HwStateItem was reported as loaded.
 *        ** When the area is modified directly, the saved buildCount
 *            is cleared, causing the area to show as corrupted.
 *
 *     globalState  = <InstrumentStorage> base class for persistent data
 *          stored physically in the instrument memory(s).
 */
// WAF- Brought over from XTOS/Sapphire.
//-----------------------------------------------------------------------------
#include <string>
#include "cosmlib/bitmask/BitMask.h"
#include "cosmlib/managed_object/ManagedObjectContainers.h"
#include "cosmlib/thread_support/Mutex.h"
#include "cosmlib/token/NameToken.h"
#include "HwStateItem.h"
#include "InstrumentStorage.h"
#include "testerbus/resource/Resource.h"
#include "testerbus/resource/ResourceManager.h"

namespace LTXC
{
	namespace Core {
		namespace TesterBus {

			class HwStateIter;
			class HwStateTable {
				class HwState;
			public:
				// SetupCodes a HwStateItem can be in prior to be loaded into Hw.
				//   - Only applies to the setup HwStateItem in the HwStateTable.
				//   - Mixed code only used for get readback.
				typedef enum { NotUsed, Used, Mixed, ValidateDone, 
							   FinalValidateStarted, FinalValidateDone,
							   SetupStarted,         SetupDone,
							   FinalSetupStarted,    FinalSetupDone, 
							   LoadComplete,         MaxStateType } 
				EntryState;

				// Simple wrapper for vector to always return a de-referencable HwDesiredList.
				//  If an empty list is dereferenced, a null HwDesiredState* is returned.
				class HwDesiredList {
					typedef std::vector<HwDesiredState*> CList;
					friend HwState;
					CList _list; // Only HwState can stuff the _list.
				public:
					~HwDesiredList() {};
					HwDesiredList() { _list.reserve(16); };
					HwDesiredList(const HwDesiredList &rhs): _list(rhs._list) {};
					HwDesiredList &operator=(const HwDesiredList &rhs) { 
						if (this != &rhs) _list=rhs._list;
						return *this;
					}
					typedef CList::const_iterator const_iterator;
					typedef CList::iterator       iterator;
					typedef CList::size_type      size_type;
					const_iterator begin() const { return _list.begin(); }
					iterator       begin()       { return _list.begin(); }
					const_iterator   end() const { return _list.end(); }
					iterator         end()       { return _list.end(); }
					bool           empty() const { return _list.empty(); }
					size_type       size() const { return _list.size(); }
					HwDesiredState *front() const { return _list.empty()?0:_list.front(); }
					HwDesiredState  *back() const { return _list.empty()?0:_list.back(); }
					HwDesiredState *at(size_type i) const { return i>=_list.size()?0:_list[i]; }
					HwDesiredState *operator[](size_type i) const { return at(i); }
				};
				// Simple wrapper for vector to always return a de-referencable HwStateList.
				//  If an empty list is dereferenced, a null HwStateItem* is returned.
				class HwStateList {
					typedef std::vector<HwStateItem*> CList;
					friend HwState;
					CList _list; // Only HwState can stuff the _list.
				public:
					~HwStateList() {};
					HwStateList() { _list.reserve(16); };
					HwStateList(const HwStateList &rhs): _list(rhs._list) {};
					HwStateList &operator=(const HwStateList &rhs) { 
						if (this != &rhs) _list=rhs._list;
						return *this;
					}
					typedef CList::const_iterator const_iterator;
					typedef CList::iterator       iterator;
					typedef CList::size_type      size_type;
					const_iterator begin() const { return _list.begin(); }
					iterator       begin()       { return _list.begin(); }
					const_iterator   end() const { return _list.end(); }
					iterator         end()       { return _list.end(); }
					bool           empty() const { return _list.empty(); }
					size_type       size() const { return _list.size(); }
					HwStateItem   *front() const { return _list.empty()?0:_list.front(); }
					HwStateItem    *back() const { return _list.empty()?0:_list.back(); }
					HwStateItem *at(size_type i) const { return i>=_list.size()?0:_list[i]; }
					HwStateItem *operator[](size_type i) const { return at(i); }
				};
				// Simple wrapper for vector to always return a de-referencable InstrStorageList.
				//  If an empty list is dereferenced, a null InstrumentStorage* is returned.
				class InstrStorageList {
					typedef std::vector<InstrumentStorage*> IList;
					friend HwState;
					IList _list; // Only HwState can stuff the _list.
				public:
					~InstrStorageList() {};
					InstrStorageList() { _list.reserve(16); };
					InstrStorageList(const InstrStorageList &rhs): _list(rhs._list) {};
					InstrStorageList &operator=(const InstrStorageList &rhs) { 
						if (this != &rhs) _list=rhs._list;
						return *this;
					}
					typedef IList::const_iterator const_iterator;
					typedef IList::iterator       iterator;
					typedef IList::size_type      size_type;
					const_iterator begin() const { return _list.begin(); }
					iterator       begin()       { return _list.begin(); }
					const_iterator   end() const { return _list.end(); }
					iterator         end()       { return _list.end(); }
					bool           empty() const { return _list.empty(); }
					size_type       size() const { return _list.size(); }
					InstrumentStorage *front() const { return _list.empty()?0:_list.front(); }
					InstrumentStorage  *back() const { return _list.empty()?0:_list.back(); }
					InstrumentStorage *at(size_type i) const { return i>=_list.size()?0:_list[i]; }
					InstrumentStorage *operator[](size_type i) const { return at(i); }
				};

				static HwStateTable &Reference();

				//-----------------------------------------------------------------
				//-----------------------------------------------------------------
				EntryState getStateCode(const Core::Resource&, const Cosmos::NameToken &n=Cosmos::NameToken::emptyToken()) const;
				EntryState getStateCode(const Core::Resource&, const HwDesiredState*) const;

				void clearDesiredState(const Core::Resource&, const Cosmos::NameToken &n=Cosmos::NameToken::emptyToken());
				void   setDesiredState(const Core::Resource&, HwDesiredState*, EntryState e=Used);
				void   getDesiredState(const Core::Resource&, HwDesiredList&, const Cosmos::NameToken &n=Cosmos::NameToken::emptyToken()) const; 
				HwDesiredList getDesiredState(const Core::Resource&, const Cosmos::NameToken &n=Cosmos::NameToken::emptyToken()) const;

				// Checks stateItem instance, buildCount, siteMask for Hw loaded validity. 
				//   If HwStateItem is null, return true.
				bool isLoadCorrupt(const Core::Resource&, const HwStateItem*) const;

				void corruptLoadedState(const Core::Resource&, const Cosmos::NameToken &n=Cosmos::NameToken::emptyToken());
				void     setLoadedState(const Core::Resource&, HwStateItem*);
				void     getLoadedState(const Core::Resource&, HwStateList&, const Cosmos::NameToken &n=Cosmos::NameToken::emptyToken()) const;
				HwStateList getLoadedState(const Core::Resource&, const Cosmos::NameToken &n=Cosmos::NameToken::emptyToken()) const;

				//-----------------------------------------------------------------
				//-----------------------------------------------------------------
				void clearGlobalState(const Core::Resource&, const Cosmos::NameToken &n=Cosmos::NameToken::emptyToken());
				void   setGlobalState(const Core::Resource&, InstrumentStorage*);
				void   getGlobalState(const Core::Resource&, InstrStorageList&, const Cosmos::NameToken &n=Cosmos::NameToken::emptyToken()) const;
				InstrStorageList getGlobalState(const Core::Resource&, const Cosmos::NameToken &n=Cosmos::NameToken::emptyToken()) const;

				//-----------------------------------------------------------------
				// The following are mainly for use by the ThreadItemRscrIter which is 
				//  used for indexing into the storage of HwStateTable data.  These are open
				//  to others who need to do similar things.
				typedef Core::ResourceManager::RsrcGroupMap ThreadableGroups; // Index is BaseResource# of ResourceGroup.
				inline const ThreadableGroups &getThreadableGroups() const { return _threadGrps;  }

                void display(std::ostream&) const;

				//-------------------------------------------------------
				// Initialization / updates triggered from ResourceManager.
				void clearTable();
				void initialize();
				void updateSiteConfig();

			private:
				HwStateTable();
				~HwStateTable();

				void _clear();

				// Our worker class iterator has access to the HwStateTable internals.
				friend HwStateIter;

				class HwEntry {
					const Cosmos::KeyNameToken *_key;
					EntryState _state; // SetupState this HwEntry is in.
                    Cosmos::ManagedObjectPointer<HwDesiredState> _desiredItem;
                    Cosmos::ManagedObjectPointer<HwStateItem>    _loadedItem;
					// Data management fields: Set buildCount to zero when HW is modified.
					Cosmos::BitMask _siteMask; // Entry focused SiteMask last time programmed to HW.
					unsigned int          _bldCount; // Build count of item last time programmed to Hw.
					HwStateUniqueId       _uniqueId; // Unique Id of the loaded Item.

				public:
					~HwEntry();
					HwEntry(const Cosmos::KeyNameToken&); // Only used for _entryTable.emplace construction.
					HwEntry(const HwEntry&); // Only used for _entryTable.emplace construction.

					void setCorrupt();
					void setDesired(HwDesiredState *item=0, EntryState sCode=Used);
					void setLoaded (HwStateItem *item, const Cosmos::BitMask &sites);

					HwDesiredState *getDesired() const;
					HwStateItem  *getLoaded() const;
					EntryState     getState() const { return _state; }

					bool isValid() const;
					bool isLoaded() const;
					bool isCorrupt(const HwStateItem *item, const Cosmos::BitMask &sites) const;

					void display(std::ostream&, bool full=false, const std::string &offs="") const;

					static EntryState  accumCode(EntryState, EntryState);
					static std::string entryStateName(EntryState);

					HwEntry &operator=(const HwEntry&) = delete; // No assignment
				};

				class HwState {	// Private HwStateTable class for helping to manage data.
					friend HwStateTable; // Our parent can update the values.
					const Cosmos::BitMask _grpMask;
					Cosmos::BitMask _configuredSites;

					typedef std::map<Cosmos::NameToken::KeyType, HwEntry> EntryTbl;
					EntryTbl  _entryTbl;

					typedef Cosmos::ManagedObjectMap<Cosmos::NameToken::KeyType, InstrumentStorage> GlobalMap;
					GlobalMap _globalMap;

				public:
					~HwState();
					HwState(const Cosmos::BitMask&); // Only at system bootTP init time
					HwState(const HwState&); // Only at system bootTP init time

					int getIterId() const { return _grpMask.first(); }
					bool hasIntersect(const Cosmos::BitMask &msk) const { return msk.hasIntersect(_grpMask); }
					const Cosmos::BitMask &configSites() const { return _configuredSites; }

					EntryState getStateCode(const Cosmos::NameToken&) const;

					void clearDesiredState(const Cosmos::NameToken&);
					void setDesiredState(HwDesiredState*, EntryState, const Cosmos::BitMask&);
					void getDesiredState(const Cosmos::NameToken&, HwDesiredList&) const;
					HwDesiredState *getDesiredState(const Cosmos::NameToken&) const;

					void corruptLoadedState(const Cosmos::NameToken&);
					bool isLoadCorrupt(const HwStateItem*, const Cosmos::BitMask&) const;
					void setLoadedState(HwStateItem*, const Cosmos::BitMask&);
					void getLoadedState(const Cosmos::NameToken&, HwStateList&) const;
					HwStateItem *getLoadedState(const Cosmos::NameToken&) const;

					void clearGlobalState(const Cosmos::NameToken&);
					void setGlobalState(InstrumentStorage*);
					void getGlobalState(InstrStorageList&, const Cosmos::NameToken&) const;
					InstrumentStorage *getGlobalState(const Cosmos::NameToken&) const;

					void display(std::ostream&, bool deep, const std::string &offs, const Cosmos::NameToken&) const;

					HwState &operator=(const HwState&) = delete; // No assignment.
                };

                mutable Cosmos::Mutex _tableMu;

                typedef std::map<int, HwState> HwStateTbl; // ThreadableItemId to HwState
				HwStateTbl _hwStateTbl;

				HwState &_getThreadableItemHwState(int threadableItemId);

				// ThreadGroups represents the individually threadable items, which at a 
				//  minimum is the individual slotInstrument, but many instruments support
				//  multi-threading per board which is represented across the system 
				//  entirety by the threadableGrps table.  This is what is used as the index
				//  in the HwStateTable for holding the data/global storage items.
				ThreadableGroups _threadGrps;

				Cosmos::Mutex &_getMutex() const;

				// Disallow any copying of the HwStateTable.
				HwStateTable(const HwStateTable &);
				HwStateTable &operator=(const HwStateTable &);
			};
		}
	}
}
