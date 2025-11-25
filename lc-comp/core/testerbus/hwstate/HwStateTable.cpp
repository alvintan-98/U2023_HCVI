/*************************************************************************\
* (c) Copyright 2002-2022, Cohu Corporation                               *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in writing *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.                All Rights Reserved. *
\*************************************************************************/
#include "HwStateTable.h" // Assure can build standalone
#include "cosmlib/exception/Exceptions.h"
#include "cosmlib/thread_support/Mutex.h"
#include "cosmlib/thread_support/ThreadTagger.h"
#include "testerbus/hwaccess/RegisterBus.h"
#include "testerbus/instrument/InstrumentBase.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/manager/InstrumentTable.h"
#include "HwStateIter.h"

using namespace LTXC;
using Core::TesterBus::HwStateTable;

//-----------------------------------------------------------------------------
HwStateTable::HwStateTable() {
}

HwStateTable::~HwStateTable()  {
}

HwStateTable &HwStateTable::Reference()
{
    static HwStateTable *self(new HwStateTable); // Compiler assures one time threadsafe initialization
	return *self;
}

Cosmos::Mutex &HwStateTable::_getMutex() const { 
	return _tableMu; 
}

//-----------------------------------------------------------------------------
void HwStateTable::display(std::ostream &str) const
{
    for(auto const &elem : _hwStateTbl)
        elem.second.display(str, true, "", Cosmos::NameToken::emptyToken());
}

//-----------------------------------------------------------------------------
void HwStateTable::_clear()
{
	_threadGrps.clear();
	_hwStateTbl.clear();
}

void HwStateTable::clearTable()
{
	//Cosmos::Mutex::Lock lock(_getMutex());
	_clear();
}

//-----------------------------------------------------------------------------
/** initialize the HwStateTable, called from the ResourceManager 
 *  after it is done with it's initialization.
 */
void HwStateTable::initialize()
{
	//Cosmos::Mutex::Lock lock(_getMutex());
	// Re-initialize, 
	//  First clear out all current data.
	_clear();

	// Now build the ThreadableItem resourceGroup map based on the current InstrumentTable.
    Core::Resource allMngd;
	const InstrumentTable &instrTbl = TesterBus::InstrumentTable::getInstrumentTable();
	const Cosmos::BitMask &slotList = instrTbl.getAllSlots();
	for(Cosmos::BitMask::iterator sItr(slotList.begin()); sItr != slotList.end(); ++sItr) {
		Core::InstrumentBase *iBase(instrTbl.getInstrBase(*sItr));

        Core::InstrumentBase::ThreadableRsrcTable bldTbl;
		Core::InstrumentBase::ThreadableRsrcTable thrdRsrcTbl;
		iBase->getThreadableRsrcTable(thrdRsrcTbl);
		if (thrdRsrcTbl.size() > 1) {
            Cosmos::BitMask tMask;
            for(Cosmos::BitMask itmMsk : thrdRsrcTbl) {
                itmMsk -= slotList; // Do not make an threadable entry for for the slot by-itself.
                if (itmMsk.any()) {
                    tMask |= itmMsk;
                    bldTbl.push_back(itmMsk);
                }
            }
            Cosmos::BitMask aMask(iBase->getInstrInfo().getRsrcId().getMask());
            aMask -= tMask;
            if (!bldTbl.empty()) // As a fail-safe, 
                bldTbl[0] |= aMask; // add non-id'd resources to first thread.
        }

        ResourceManager &rsrcMgr = ResourceManager::Reference();
		if (bldTbl.size() <= 1) {
			// Single threadable item for instrument, use slotgroup for threadable group.
			const ResourceGroup &slotGroup = rsrcMgr.getSlotGroup(*sItr);
			int threadId = slotGroup.getMask().first();
			_threadGrps.insert(ThreadableGroups::value_type (threadId, &slotGroup));
		}
		else {
			int threadItem = 1;
			for(auto const &threadRsrcs : bldTbl) {
				// Create a resource group for each threadable item of the instrument.
				char buff[64];
				sprintf(buff, "Slot%d.ThreadItem%d", *sItr, threadItem);
				int threadId = threadRsrcs.first();
				const ResourceGroup &threadGroup
					(static_cast<const ResourceGroup&>(rsrcMgr.createResourceGroup(buff, threadRsrcs)));
				_threadGrps.insert(ThreadableGroups::value_type (threadId, &threadGroup));
                threadItem++;
			}
		}
	}
    Resource thrdAll;
	for(ThreadableGroups::const_iterator tItr(_threadGrps.begin()); tItr != _threadGrps.end(); ++tItr) {
		_hwStateTbl.emplace(tItr->second->getMask().first(), tItr->second->getMask());
        thrdAll |= Core::Resource(*tItr->second);
	}
    Resource diffAll("AllSystemResources");
    diffAll -= thrdAll;
    if (!diffAll.empty()) 
        std::cout<<" Warning:: HwStateTable not handling resources:"<<diffAll<<std::endl;

    Cosmos::ThreadTagger tagger;
    if (tagger) {
        tagger<<"ThreadableGroups: size="<<_threadGrps.size()<<std::endl;
        for(auto const &x : _threadGrps) {
            Core::RegisterBus &regBus(Core::Resource(*x.second).getFirstResourceItem().getRegisterBus());
            tagger<<" ["<<x.first<<"] = "<<*x.second<<" == "<<regBus.getName()<<std::endl;
        }
        if (!diffAll.empty())
            tagger<<"**** Warning:: HwStateTable not handling resources:"<<diffAll<<std::endl;
    }
}

//-----------------------------------------------------------------------------
/** update the SiteConfiguration defined by the testProgram / loadboard / NameMap table.
 *  called from the ResourceManager after it is done "freezing" the resource setup.
 */
void HwStateTable::updateSiteConfig()
{
	const ResourceManager::SiteGroups &siteGrps(ResourceManager::Reference().getSiteGroups());
	Cosmos::Mutex::Lock lock(_getMutex());
	for(auto &entry : _hwStateTbl) {
		entry.second._configuredSites = 0;
		for(auto const &siteGrp : siteGrps)
			if (entry.second.hasIntersect(siteGrp.second->getMask()))
				entry.second._configuredSites += siteGrp.first;
	}
}

//-----------------------------------------------------------------------------
/** Get desiredState::StateCode for the selected areas/rsrcs in the slotTable.
 *  @param rsrc resource group to check
 *  @param area hardware area name (empty name == all areas).
 *  @return EntryState accumulated state of all requested areas/resources
 */
HwStateTable::EntryState HwStateTable::getStateCode(const Core::Resource &rsrc, const Cosmos::NameToken &area) const
{
	EntryState code = MaxStateType;
	Cosmos::BitMask rsrcMsk;
	rsrc.constructMask(rsrcMsk);

	Cosmos::Mutex::Lock lock(_getMutex());
	for(auto const &entry : _hwStateTbl)
		if (entry.second.hasIntersect(rsrcMsk))
			code = HwEntry::accumCode(entry.second.getStateCode(area), code);

	return code == MaxStateType ? NotUsed : code;
}

/** Get desiredState::StateCode for the selected item/rsrc in the slotTable.
 *  @param rsrc resource group to check
 *  @param item to check state on (<null> == all items).
 *  @return EntryState accumulated state of all requested areas/resources
 */
HwStateTable::EntryState HwStateTable::getStateCode(const Core::Resource &rsrc, const Core::TesterBus::HwDesiredState *item) const
{
	EntryState code = MaxStateType;
	Cosmos::BitMask rsrcMsk;
	rsrc.constructMask(rsrcMsk);
    const Cosmos::NameToken &area(!item ? Cosmos::NameToken::emptyToken() : item->getKeyToken());

	Cosmos::Mutex::Lock lock(_getMutex());
	for(auto const &entry : _hwStateTbl)
		if (entry.second.hasIntersect(rsrcMsk))
			code = HwEntry::accumCode(entry.second.getStateCode(area), code);

	return code == MaxStateType ? NotUsed : code;
}

//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
/** Clear HW desired states of the given area
 * @param rsrc resource group
 * @param area hardware area name ( empty name == clear all areas )
 */
void HwStateTable::clearDesiredState(const Core::Resource &rsrc, const Cosmos::NameToken &area)
{
	Cosmos::BitMask rsrcMsk;
	rsrc.constructMask(rsrcMsk);

	Cosmos::Mutex::Lock lock(_getMutex());
	for(auto &entry : _hwStateTbl)
		if (entry.second.hasIntersect(rsrcMsk))
			entry.second.clearDesiredState(area);
}

//-----------------------------------------------------------------------------
/** Set HW desired state of the given area
 * @param rsrcGroup resource group to update the state
 * @param item hardware item to store
 * @param code State code to set for itemState.
 */
void HwStateTable::setDesiredState(const Core::Resource &rsrc, Core::TesterBus::HwDesiredState *item, HwStateTable::EntryState code)
{
	if (!item) return;
	Cosmos::BitMask rsrcMsk;
	rsrc.constructMask(rsrcMsk);

	Cosmos::Mutex::Lock lock(_getMutex());
	for(auto &entry : _hwStateTbl)
		if (entry.second.hasIntersect(rsrcMsk))
			entry.second.setDesiredState(item, code, rsrc.getSites());
}

//-----------------------------------------------------------------------------
/** Get HW desred state of area, as a list of items, with user HwList for minimal memory changes..
 * @param rsrc resource group to update the state
 * @param list HwStateList, the de-referencable wrapper to a vector.
 * @param area hardware area name ( empty name == return all areas )
 */
void HwStateTable::getDesiredState(const Core::Resource &rsrc, HwDesiredList &list, const Cosmos::NameToken &area) const
{
	Cosmos::BitMask rsrcMsk;
	rsrc.constructMask(rsrcMsk);

	Cosmos::Mutex::Lock lock(_getMutex());
	for(auto const &entry : _hwStateTbl)
		if (entry.second.hasIntersect(rsrcMsk))
			entry.second.getDesiredState(area, list);
}

//-----------------------------------------------------------------------------
/** Get HW desired state of area, as a list of items.
 * @param rsrc resource group to get state for.
 * @param area hardware area name ( empty name == return all areas )
 * @return HwStateList, the de-referencable wrapper to a vector.
 */
HwStateTable::HwDesiredList HwStateTable::getDesiredState(const Core::Resource &rsrc, const Cosmos::NameToken &area) const
{
	HwDesiredList mylist;
	getDesiredState(rsrc, mylist, area);
	return mylist;
}

//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
/** Corrupt loaded HW state of the given area
 * @param rsrc resource group
 * @param area hardware area name ( empty name == corrupt all areas )
 */
void HwStateTable::corruptLoadedState(const Core::Resource &rsrc, const Cosmos::NameToken &area)
{
	Cosmos::BitMask rsrcMsk;
	rsrc.constructMask(rsrcMsk);

	Cosmos::Mutex::Lock lock(_getMutex());
	for(auto &entry : _hwStateTbl)
		if (entry.second.hasIntersect(rsrcMsk))
			entry.second.corruptLoadedState(area);
}

//-----------------------------------------------------------------------------
/** Set loaded HW state of the given area
 * @param rsrc resource group to update the state
 * @param item hardware item to store
 */
void HwStateTable::setLoadedState(const Core::Resource &rsrc, Core::TesterBus::HwStateItem *item)
{
	if (!item) return;
	Cosmos::BitMask rsrcMsk;
	rsrc.constructMask(rsrcMsk);

	Cosmos::Mutex::Lock lock(_getMutex());
	for(auto &entry : _hwStateTbl)
		if (entry.second.hasIntersect(rsrcMsk))
			entry.second.setLoadedState(item, rsrc.getSites());
}

//-----------------------------------------------------------------------------
/** Get loaded HW state of area, as a list of items, with user HwList for minimal memory changes..
 * @param rsrc resource group to update the state
 * @param list HwStateList, the de-referencable wrapper to a vector.
 * @param area hardware area name ( empty name == return all areas )
 */
void HwStateTable::getLoadedState(const Core::Resource &rsrc, HwStateList &list, const Cosmos::NameToken &area) const
{
	Cosmos::BitMask rsrcMsk;
	rsrc.constructMask(rsrcMsk);

	Cosmos::Mutex::Lock lock(_getMutex());
	for(auto const &entry : _hwStateTbl)
		if (entry.second.hasIntersect(rsrcMsk))
			entry.second.getLoadedState(area, list);
}

//-----------------------------------------------------------------------------
/** Get loaded HW state of area, as a list of items.
 * @param rsrc resource group to update the state
 * @param area hardware area name ( empty name == return all areas )
 * @return HwStateList, the de-referencable wrapper to a vector.
 */
HwStateTable::HwStateList HwStateTable::getLoadedState(const Core::Resource &rsrc, const Cosmos::NameToken &area) const
{
	HwStateList mylist;
	getLoadedState(rsrc, mylist, area);
	return mylist;
}

//-----------------------------------------------------------------------------
/** See if HwLoadedState is fully loaded on the HW for current resource/site selection.
 * @param rsrc resource group to update the state
 * @param item to check if loaded.
 * @return bool Hw load validity.  If HwLoadedState is null, always return true.
 */
bool HwStateTable::isLoadCorrupt(const Core::Resource &rsrc, const Core::TesterBus::HwStateItem *item) const
{
	if (!item) return true;
	Cosmos::BitMask rsrcMsk;
	rsrc.constructMask(rsrcMsk);

	Cosmos::Mutex::Lock lock(_getMutex());
	for(auto const &entry : _hwStateTbl)
		if (entry.second.hasIntersect(rsrcMsk))
			if (entry.second.isLoadCorrupt(item, rsrc.getSites())) 
                return true; // Bail out on first corrupted item detected.

	return false;
}

//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
/** Clear HW states of the given area
 * @param rsrc resource group
 * @param area hardware area name ( empty name == clear all areas )
 */
void HwStateTable::clearGlobalState(const Core::Resource &rsrc, const Cosmos::NameToken &area)
{
	Cosmos::BitMask rsrcMsk;
	rsrc.constructMask(rsrcMsk);

	Cosmos::Mutex::Lock lock(_getMutex());
	for(auto &entry : _hwStateTbl)
		if (entry.second.hasIntersect(rsrcMsk))
			entry.second.clearGlobalState(area);
}

//-----------------------------------------------------------------------------
/** Set global state of the given area
 * @param rsrc resource group to update the state
 * @param area hardware area name
 * @param item hardware item to store
 */
void HwStateTable::setGlobalState(const Core::Resource &rsrc, Core::TesterBus::InstrumentStorage *iStore)
{
	if (!iStore) return;
	Cosmos::BitMask rsrcMsk;
	rsrc.constructMask(rsrcMsk);

	Cosmos::Mutex::Lock lock(_getMutex());
	for(auto &entry : _hwStateTbl)
		if (entry.second.hasIntersect(rsrcMsk))
			entry.second.setGlobalState(iStore);
}

//-----------------------------------------------------------------------------
/** Get HW global state of the given area
 * @param rsrc resource group to update the state
 * @param list InstrStorageList to return InstrumentStorage items.
 * @param area hardware area name ( empty name == return all areas )
 */
void HwStateTable::getGlobalState(const Core::Resource &rsrc, InstrStorageList &list, const Cosmos::NameToken &area) const
{
	Cosmos::BitMask rsrcMsk;
	rsrc.constructMask(rsrcMsk);

	Cosmos::Mutex::Lock lock(_getMutex());
	for(auto const &entry : _hwStateTbl)
		if (entry.second.hasIntersect(rsrcMsk))
			entry.second.getGlobalState(list, area);
}

//-----------------------------------------------------------------------------
/** Get HW global state of the given area
 * @param rsrc resource group to update the state
 * @param area hardware area name ( empty name == return all areas )
 * @return InstrStorageList, the de-referencable wrapper to a vector.
 */
HwStateTable::InstrStorageList HwStateTable::getGlobalState(const Core::Resource &rsrc, const Cosmos::NameToken &area) const
{
	InstrStorageList mylist;
	getGlobalState(rsrc, mylist, area);
	return mylist;
}

//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
// Internal private routines for the HwState of the slotTable, all accessed within Mutex::Lock.
//-----------------------------------------------------------------------------
HwStateTable::HwState::~HwState()
{
}

HwStateTable::HwState::HwState(const Cosmos::BitMask &msk):
    _grpMask(msk)
{
}

HwStateTable::HwState::HwState(const HwStateTable::HwState &rhs):
    _grpMask(rhs._grpMask)
{
}

//-----------------------------------------------------------------------------
// Internal method
HwStateTable::EntryState HwStateTable::HwState::getStateCode(const Cosmos::NameToken &area) const
{
	EntryState code(MaxStateType);

    auto fitr(_entryTbl.find(area.key()));
    if (fitr != _entryTbl.end())
        code = fitr->second.getState();

    else if (area == Cosmos::NameToken::emptyToken()) 
		for(auto const &entry : _entryTbl) // Accumulate state for all entries.
			code = HwEntry::accumCode(entry.second.getState(), code);

	if (code == MaxStateType) code = NotUsed;
	return code;
}

// Internal method
void HwStateTable::HwState::clearDesiredState(const Cosmos::NameToken &area)
{
    auto fitr(_entryTbl.find(area.key()));
    if (fitr != _entryTbl.end())
        fitr->second.setDesired();

    else if (area == Cosmos::NameToken::emptyToken()) 
		for(auto &entry : _entryTbl) // Clear all entries
			entry.second.setDesired();
}

// Internal method
void HwStateTable::HwState::setDesiredState(Core::TesterBus::HwDesiredState *item,
											HwStateTable::EntryState code, const Cosmos::BitMask &sites)
{
    HwEntry &entry(_entryTbl.emplace(item->getKey(), item->getKeyToken()).first->second);

	if (item->needsValidation() && 
		((code == LoadComplete) ||
		 //(code == FinalValidateDone) ||
		 (code == FinalSetupDone)))
		std::cout <<"Warning:: HwStateTable["<<getIterId()<<"].setDesiredState("<<item->getKeyName()
				  <<") called with invalid item. state="<<entry.entryStateName(code)<<std::endl;

	/*
	if ((code == LoadComplete) ||
		(code == FinalSetupDone)) {
		Cosmos::BitMask cSites(configSites());
		if (item->isHwLoadSiteAware())
			cSites &= sites; // Adjust for current context sitemask

		if (code == LoadComplete) 
			entry.setLoaded(item, cSites); // Mark as loaded.
		else if (!entry.isCorrupt(item, cSites)) 
			entry.setDesired(item, code);  // Already marked as loaded, assure state is FinalSetupDone as requested.
		else {
			HwStateItem *lded(entry.getLoaded()); // Check for parent / child  loaded items.
			if ((!lded) || 
				(lded->getParent() != item) || 
				(entry.isCorrupt(lded, cSites))) { //  Drivers should have reported the HwState as loaded before this.
				// ?? Log this ??. 
				entry.setLoaded(item, cSites); // Mark as loaded.
			}
			else 
				entry.setDesired(item, code);  // Set parent to desired state as requested.
		}
	}
	else */
	entry.setDesired(item, code);
}

// Internal method
void HwStateTable::HwState::getDesiredState(const Cosmos::NameToken &area, HwStateTable::HwDesiredList &list) const
{
    auto fitr(_entryTbl.find(area.key()));
    if (fitr != _entryTbl.end()) {
        if (fitr->second.isValid())
            list._list.push_back(fitr->second.getDesired());
	}
	else if (area == Cosmos::NameToken::emptyToken())
		for(auto &entry : _entryTbl)  // Get all valid entries.
			if (entry.second.isValid()) 
				list._list.push_back(entry.second.getDesired());
}

// Internal method
Core::TesterBus::HwDesiredState *HwStateTable::HwState::getDesiredState(const Cosmos::NameToken &area) const
{
    auto fitr(_entryTbl.find(area.key()));
    if (fitr != _entryTbl.end())
        return fitr->second.getDesired();

    return 0;
}

//-----------------------------------------------------------------------------
// Internal method
void HwStateTable::HwState::corruptLoadedState(const Cosmos::NameToken &area)
{
    auto fitr(_entryTbl.find(area.key()));
    if (fitr != _entryTbl.end()) 
        fitr->second.setCorrupt();

	else if (area == Cosmos::NameToken::emptyToken())
		for(auto &entry : _entryTbl)  // Corrupt all loaded entries.
			entry.second.setCorrupt();
}

// Internal method
bool HwStateTable::HwState::isLoadCorrupt(const Core::TesterBus::HwStateItem *item, const Cosmos::BitMask &sites) const
{
    auto fitr(_entryTbl.find(item->getKey()));
    if (fitr == _entryTbl.end()) 
        return true; // EntryTbl does not have entry yet == isCorrupt.

    if (!item->isHwLoadSiteAware()) 
        return fitr->second.isCorrupt(item, configSites());

    Cosmos::BitMask cSites(configSites());
    cSites &= sites;
    return fitr->second.isCorrupt(item, cSites);
}

// Internal method
void HwStateTable::HwState::setLoadedState(Core::TesterBus::HwStateItem *item, const Cosmos::BitMask &sites)
{
	if (item->needsValidation())
		std::cout <<"Warning:: HwStateTable["<<getIterId()<<"].setLoadedState("
				  <<item->getKeyName()<<") called with invalid item."<<std::endl;

    HwEntry &entry(_entryTbl.emplace(item->getKey(), item->getKeyToken()).first->second);

	if (!item->isHwLoadSiteAware())
		entry.setLoaded(item, configSites());
	else {
		Cosmos::BitMask cSites(configSites());
		cSites &= sites; // Adjust for context sitemask
		entry.setLoaded(item, cSites);
	}
}

// Internal method
void HwStateTable::HwState::getLoadedState(const Cosmos::NameToken &area, HwStateTable::HwStateList &list) const
{
    auto fitr(_entryTbl.find(area.key()));
    if (fitr != _entryTbl.end()) {
		if (fitr->second.isLoaded())
			list._list.push_back(fitr->second.getLoaded());
    }
	else if (area == Cosmos::NameToken::emptyToken())
		for(auto &entry : _entryTbl)  // Get all loaded entries.
            if (entry.second.isLoaded())
				list._list.push_back(entry.second.getLoaded());
}

// Internal method
Core::TesterBus::HwStateItem *HwStateTable::HwState::getLoadedState(const Cosmos::NameToken &area) const
{
    auto fitr(_entryTbl.find(area.key()));
    if (fitr != _entryTbl.end())
        return fitr->second.getLoaded();

    return 0;
}

//-----------------------------------------------------------------------------
// Internal method
void HwStateTable::HwState::clearGlobalState(const Cosmos::NameToken &area)
{
	if (area.key()) _globalMap.erase(area.key());
	else 
		_globalMap.clear();
}

// Internal method
void HwStateTable::HwState::setGlobalState(Core::TesterBus::InstrumentStorage *iStore)
{
	_globalMap.insert(iStore->getKey(), iStore);
	// XXXXXXXXXXXX Temp
	iStore->incRefCount(); // Temp, keeps items from being deleted.
}

// Internal method
void HwStateTable::HwState::getGlobalState(HwStateTable::InstrStorageList &list, const Cosmos::NameToken &area) const
{
	if (area.key() != 0) {
		InstrumentStorage *item(_globalMap.find(area.key()));
		if (item)
			list._list.push_back(item);
	}
	else // Get all global entries.
		for(GlobalMap::const_iterator itr(_globalMap.begin()), end(_globalMap.end()); itr != end; ++itr)
			if (itr->second) list._list.push_back(itr->second);
}

// Internal method
Core::TesterBus::InstrumentStorage *HwStateTable::HwState::getGlobalState(const Cosmos::NameToken &area) const
{
	return _globalMap.find(area.key());
}

//-----------------------------------------------------------------------------
// Internal method
void HwStateTable::HwState::display(std::ostream &ostr, bool deep, const std::string &offs, const Cosmos::NameToken &area) const
{
	ostr<<offs<<"HwStateTable["<<getIterId()<<"] sites:"<<configSites()<<std::endl;
	std::string poffs = offs+"  ";

	if (area == Cosmos::NameToken::emptyToken()) {
		if (deep) ostr<<offs<<" HwEntries: "<<std::endl;
		for(auto const &entry : _entryTbl)
			entry.second.display(ostr, deep, poffs);

		if (deep) ostr<<offs<<" Storage: "<<std::endl;
		for(auto const &gdat : _globalMap)
			if (gdat.second) {
				if (deep) gdat.second->display(ostr, true, poffs);
				else ostr<<poffs<<"Storage:Key["<<gdat.second->getKeyName()<<"]: "<<*gdat.second<<std::endl;
			}
			else
				ostr<<poffs<<"Storage:Key["<<Cosmos::KeyNameToken::getName(gdat.first)<<"]=<Null>"<<std::endl;
    }
    else {
        auto fitr(_entryTbl.find(area.key()));
        if (fitr != _entryTbl.end())
			fitr->second.display(ostr, deep, poffs);

		InstrumentStorage *item(_globalMap.find(area.key()));
		if (item) {
			if (deep) {
				ostr<<offs<<" Storage: "<<std::endl;
				item->display(ostr, true, poffs);
			}
			else
				ostr<<poffs<<"Storage: "<<*item<<std::endl;
		}
	}
}

//-----------------------------------------------------------------------------
// Internal method
HwStateTable::HwState &HwStateTable::_getThreadableItemHwState(int tItemId)
{
	auto fitr(_hwStateTbl.find(tItemId));
	if (fitr != _hwStateTbl.end()) return fitr->second;
	COSMOS_THROW(Cosmos::RuntimeError, "HwStateTable:: Non existent threadableItem access detected.","");
}

//-----------------------------------------------------------------------------
namespace {
	std::string toHexStr(unsigned int v) {
		std::string s;
		while (v > 0) {
		}
		return s;
	}
};

// Internal method
HwStateTable::HwEntry::~HwEntry() {
}

// Internal method
HwStateTable::HwEntry::HwEntry(const Cosmos::KeyNameToken &t): 
	_key(&t), _state(NotUsed), _bldCount(0), _uniqueId(0) {
}

// Internal method
HwStateTable::HwEntry::HwEntry(const HwEntry &rhs) : 
	_key(rhs._key), _state(rhs._state), _desiredItem(rhs._desiredItem), 
	_loadedItem(rhs._loadedItem), _siteMask(rhs._siteMask), 
	_bldCount(rhs._bldCount), _uniqueId(rhs._uniqueId) {
}

// Internal method
void HwStateTable::HwEntry::setCorrupt() {
	_bldCount = 0; 
}

// Internal method
void HwStateTable::HwEntry::setDesired(Core::TesterBus::HwDesiredState *item, EntryState sCode) {
	_desiredItem = item; 
	_state = !item ? NotUsed : sCode;
}

// Internal method
void HwStateTable::HwEntry::setLoaded(Core::TesterBus::HwStateItem *item, const Cosmos::BitMask &sites) {
	if (!item) setCorrupt();
	else {
		_loadedItem  = item; 
		_desiredItem = item->getParent(); 
		_state    = LoadComplete;
		_bldCount = item->getBuildCount();
		_uniqueId = item->getUniqueId();
		_siteMask = sites;
	}
}

// Internal method
HwStateTable::EntryState HwStateTable::HwEntry::accumCode(EntryState code1, EntryState code2) {
	return ((code1 == MaxStateType) ? code2 :
			(code2 == MaxStateType) ? code1 :
			(code1 != code2) ? Mixed : code1);
}

// Internal method
std::string HwStateTable::HwEntry::entryStateName(EntryState key) 
{
	switch (key) {
	case Core::TesterBus::HwStateTable::NotUsed                   : return "NotUsed";
	case Core::TesterBus::HwStateTable::Used                      : return "Used";
	case Core::TesterBus::HwStateTable::Mixed                     : return "Mixed";
	case Core::TesterBus::HwStateTable::ValidateDone              : return "ValidateDone";
	case Core::TesterBus::HwStateTable::FinalValidateStarted      : return "FinalValidateStarted";
	case Core::TesterBus::HwStateTable::FinalValidateDone         : return "FinalValidateDone";
	case Core::TesterBus::HwStateTable::SetupStarted              : return "SetupStarted";
	case Core::TesterBus::HwStateTable::SetupDone                 : return "SetupDone";
	case Core::TesterBus::HwStateTable::FinalSetupStarted         : return "FinalSetupStarted";
	case Core::TesterBus::HwStateTable::FinalSetupDone            : return "FinalSetupDone";
	case Core::TesterBus::HwStateTable::LoadComplete              : return "LoadComplete";
	case Core::TesterBus::HwStateTable::MaxStateType              : return "MaxStateType";
	}
	return std::string("*Unknown<")+toHexStr(key)+">*";
}

// Internal method
bool HwStateTable::HwEntry::isValid() const {
	return _desiredItem.valid();
}

// Internal method
bool HwStateTable::HwEntry::isLoaded() const {
	return _loadedItem.valid() && _loadedItem->getUniqueId() == _uniqueId;
}

// Internal method
Core::TesterBus::HwDesiredState *HwStateTable::HwEntry::getDesired() const {
	return isValid() ? _desiredItem.get() : 0;
}

// Internal method
Core::TesterBus::HwStateItem *HwStateTable::HwEntry::getLoaded() const {
	return isLoaded() ? _loadedItem.get() : 0;
}

// Internal method
bool HwStateTable::HwEntry::isCorrupt(const Core::TesterBus::HwStateItem *item, const Cosmos::BitMask &sites) const {
	return (!item ||
			(_loadedItem.get() != item) ||
			(_bldCount != item->getBuildCount()) ||
			(_uniqueId != item->getUniqueId()) ||
			(item->isHwLoadSiteAware() && !_siteMask.fullyContains(sites)) ||
			(item->needsValidation()));	// Just-in-case user tries rebuilt with corrupt state.
}

// Internal method
void HwStateTable::HwEntry::display(std::ostream &ostr, bool deep, const std::string &offs) const {
	ostr<<offs<<"HwEntry:Key["<<_key->str();
	if (_desiredItem.valid() || _loadedItem.valid()) {
		ostr<<"] Desired:";
		if (!_desiredItem.valid()) ostr<<"<Null>";
		else ostr<<*_desiredItem;
		ostr<<", State="<<entryStateName(_state);

		ostr<<"; Loaded";
		if (_loadedItem.valid()) {
			HwDesiredState *par(_loadedItem->getParent());
			if (_desiredItem.valid() && (par != 0) && (par->getUniqueId() == _desiredItem->getUniqueId()))
				ostr << "==Desired";
			else ostr<<":"<<*_loadedItem;
			ostr<<", LdCnt="<<_bldCount<<", Sites="<<_siteMask<<std::endl;
		}
		else ostr<<":<Null>"<<std::endl;
	}
	else ostr<<"]=<Null>, State="<<entryStateName(_state)<<std::endl;
	if (deep) {
		if (_desiredItem.valid()) _desiredItem->display(ostr, deep, offs+"  ");
		if (_loadedItem.valid())  _loadedItem->display (ostr, deep, offs+"  ");
	}
}

//-----------------------------------------------------------------------------
