/*************************************************************************\    
* (c) Copyright 2002-2010 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
#include "ResourceManager.h" // Assure can build standalone.
#include "RsrcItemIter.h"
#include "cosmlib/thread_support/ThreadTagger.h"
#include "cosmlib/token/NameTokenTree.h"
#include "testerbus/hwaccess/RegisterBus.h"
#include "testerbus/hwstate/HwStateTable.h"
#include "testerbus/manager/BusManager.h"
#include "testerbus/manager/InstanceTable.h"
#include "testerbus/manager/InstrumentTable.h"
#include "testerbus/instrument/InstrumentBase.h"
#include "testerbus/instrument/InstrConfigurator.h"
#include <sstream>
#include <iomanip>

using namespace LTXC;
using Core::ResourceManager;
using Core::TesterBus::BusManager;

//-----------------------------------------------------------------------------
// ResourceManager is a singleton, so all data contained in private static space.
//  This allows internal data type changes/optimizations without affecting others.
namespace {
	// Mutex Lock for NameTable and GroupList access, 
	//  since these are runtime update-able.
	Cosmos::Mutex rsrcMutex;

	//---------------------------------------------------------------
	// _groupList is just a simple container of ResourceGroups.  A
	//  ResourceGroup once created, is a static object with many
	//  other objects/maps maintaining a reference to it.  
	//  NOTE:: This list can grow at runtime, with new ResourceGroups
	//  added dynamically.  A group once created cannot be deleted.
	//  However it's contents may be modified by the ResourceManager
	//  in specific (no needs defined as of yet) conditions, updates
	//  are tracked via the updCount in the resource map.
	typedef std::vector <Core::ResourceGroup*> GroupList;
	GroupList& _groupList()
	{
		static GroupList* instance = new GroupList;
		return *instance;
	}

	//---------------------------------------------------------------
	// The name / ResourceId table is a "Name" / ResourceId lookup
	//  table used by the ResourceManager for locating ResourceId's
	//  by name.  All ResourceId's maintain a pointer back to the
	//  name in this table.  Like ResourceGroups, once a name is 
	//  created it cannot be deleted.
	typedef Cosmos::NameTokenTree<Core::ResourceId> NameTable;
	NameTable _nameTable;

	//-----------------------------------------------------------------------------
	Core::ResourceId *_findId(const Cosmos::NameToken &token)
	{ // Assumes CsLock protection by caller if needed.
		return _nameTable.find(token);
	}
	//-----------------------------------------------------------------------------
	Core::ResourceId *_findUnique(const Cosmos::NameToken &token)
	{ // Assumes CsLock protection by caller if needed.
		return _nameTable.findUnique(token);
	}
	//-----------------------------------------------------------------------------
	Core::ResourceId &_getId(const Cosmos::NameToken &token)
	{ // Assumes CsLock protection by caller if needed.
		Core::ResourceId *rId = _findId(token);
		if (rId) return *rId;
		COSMOS_THROW(Cosmos::RuntimeError, 
					 "ResourceManager::getId(), resourceId not found", ("Name="+token.str()));
	}
	//---------------------------------------------------------------
	void _insertId(const Cosmos::NameToken &token, Core::ResourceId *id, bool update)
	{ // Assumes CsLock protection by caller if needed.
		if (!update && (_findUnique(token) != 0))
			COSMOS_THROW(Cosmos::RuntimeError, 
						 "ResourceManager:: Error duplicate nameTable-resourceId", ("Name="+token.str()));
		_nameTable.insert(token, id);
	}
	//-----------------------------------------------------------------------------
	typedef std::vector<std::string> StrTbl;
	void _listNames(StrTbl &nTbl)
	{
		_nameTable.list(nTbl,false);
	}
	//-----------------------------------------------------------------------------
	std::string itos(int v)
	{
		std::stringstream sstr;
		sstr<<v;
		return sstr.str();
	}
	//-----------------------------------------------------------------------------
	//-----------------------------------------------------------------------------
	// A special resource group representing AllSystemRsrcs or NoSystemRsrcs. 
	//  By Sapphire HW architecture the all group Hardwired to RsrcNum 0xffff.
	//  For SW usage, the null group is hardwired to 0x7fff.
	class FixedResourceGroup : public Core::ResourceGroup {
	public:
		FixedResourceGroup(const std::string &name): ResourceGroup(name) {
			_updCount =1; }
		~FixedResourceGroup() { }

	private: // Disallow copying of any type.
		FixedResourceGroup(const FixedResourceGroup&);
		FixedResourceGroup &operator=(const FixedResourceGroup&);
	};
	FixedResourceGroup _allSystemRsrcs(Core::AllSystemResources);
	FixedResourceGroup _nullGroup     (Core::NullResourceGroup);

	//-----------------------------------------------------------------------------
	//-----------------------------------------------------------------------------
	// A special resource object representing a NullRsrcs. 
	// For SW usage, the null resource is hardwired to 0x7fff where no instruments are mapped.
	class NullResource : public Core::ResourceItem {
	public:
		NullResource():	ResourceItem(-1, Core::InstrumentInfo::getNullInfo(),
									 Core::RegisterBus::getNullBus()) {
			_name = Core::NullResourceItem; }
		~NullResource() { }

		void print(std::ostream &ostr) const {
			ostr << "NullRsrc: "<<getName();
		}

	private: // Disallow copying of any type.
		NullResource(const NullResource&);
		NullResource &operator=(const NullResource&);
	};

	// Special fail-safe return object for use by any object 
	//  wanting to return a Resource reference.
	Core::Resource _allRsrc (_allSystemRsrcs);

} // End of internal private namespace items.

//-----------------------------------------------------------------------------
ResourceManager &ResourceManager::Reference() 
{
	static ResourceManager *instance = new ResourceManager;

	return *instance;
}

//-----------------------------------------------------------------------------
Core::ResourceItem &ResourceManager::getNullResourceItem() const
{
	static NullResource *nullRsrcItem = new NullResource();

	return *nullRsrcItem;
}


const Core::Resource &ResourceManager::getNullResource() const
{ 
	static Core::Resource *nullRsrc = new Core::Resource(getNullResourceItem());

	return *nullRsrc;
}


const Core::Resource      &ResourceManager::getAllSystemResource()      const { return _allRsrc;        }
const Core::ResourceGroup &ResourceManager::getNullResourceGroup()      const { return _nullGroup;      }
const Core::ResourceGroup &ResourceManager::getAllSystemResourceGroup() const { return _allSystemRsrcs; }

//-----------------------------------------------------------------------------
void ResourceManager::displayConfig(std::ostream &ostr, Core::ConfigDisplay::Flags flags,
									const std::string &offsIn)
{
	int iTypeCount(_iTypeGrps.size());
	int iItemCount(_iItemGrps.size());
	int slotCount(_slotGrps.size());
	int segCount(_segBusGrps.size());
	int bcastCount(_broadcastGrps.size());
	int rcount(_rsrcItems.size());
	int gcount(0);
	int ncount(0);
	{
		Cosmos::Mutex::Lock lock(rsrcMutex); // Lock during group and name table access.
		gcount = _groupList().size();
		ncount = _nameTable.size();
	}
	ostr << offsIn << "ResourceManager:: InstrTypes=" << iTypeCount
	     << ", Items=" << iItemCount<< ", Groups=" << gcount
	     << ", Names=" << ncount << ", Rsrcs=" << rcount << std::endl;
	std::string offs(offsIn+"  ");
	ostr << offs << "Sites=" << _numSites
		 << ", Segments=" << segCount
		 << ", Broadcast=" << bcastCount
		 << ", Slots=" << slotCount 
	     << ", ResourcesFrozen=" << ((_resourceUpdateFrozen) ? "True" : "False");
	ostr << offs << _allSystemRsrcs << std::endl;
	ostr << std::endl;
	if (flags & ConfigDisplay::Extra) {
		int max = 0, num = 0, len = 0;
		double sum = 0;

		typedef std::set<std::string> StrSet;
		StrTbl nTbl;
		StrSet nSet;			// Use set to sort in alpha order.
		_listNames(nTbl);
		for(StrTbl::iterator itr = nTbl.begin(); itr != nTbl.end(); ++itr, ++num) {
			sum += (len = itr->length());
			if (len > max) max = len;
			nSet.insert(*itr);
		}
		len = ((int)(sum/num)) + 5;
		if (len > max) len = max;
		ostr <<offs<<"NameTbl::"
			 <<std::endl;
		for(StrSet::iterator itr(nSet.begin()); itr != nSet.end(); ++itr) 
			ostr <<offs<<" "<<std::left<< std::setw(len)<< *itr<<std::right<<" == "<<_getId(itr->c_str())
				 <<std::endl;
		ostr <<std::endl
			 <<offs<<"InstrTbl::"
			 <<std::endl;
		for(InstrTypeGroups::const_iterator itr(_iTypeGrps.begin()); itr != _iTypeGrps.end(); ++itr) 
			ostr <<offs<<" "<<std::left<<std::setw(len)<<itr->first<<std::right<<" == "<<*itr->second.second
				 <<std::endl;
		ostr <<std::endl;
	}
}

//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
ResourceManager::ResourceManager(): 
	_resourceUpdateFrozen(false), _numSites(0)
{
	// Must init here so object calls are valid
	_insertId(AllSystemResources, &_allSystemRsrcs, false);
	_insertId(NullResourceGroup,  &_nullGroup,      false);
}

ResourceManager::~ResourceManager() 
{
	// Skip shutdown cleanup, this is done at process shutdown time anyway
	//  The problem is that it runs before all the threads are shutdown which results in 
	//  memory access errors if the ResourceManager is shutdown before all the threads go away.
}

//-----------------------------------------------------------------------------
void ResourceManager::clear()
{
	// NOTE:: Thread Locks added here as we found some race conditions using the intel thread checker tool
	//        This routine causes all the ResourceArea data 
	//        to be wiped out, which is not thread safe even if this were locked.
	// REM:: The ResourceItemTable is expected to be "const static" from a runtime threadview.

	//  Clear out all current data.
	Cosmos::Mutex::Lock lock(rsrcMutex); // Lock during initialization process.
	for(RsrcItemTable::iterator iter = _rsrcItems.begin(); (iter != _rsrcItems.end()); ++iter)
		iter->second->_name = unNamedRsrc; // Re-default ResourceName before deleting table.

	_allSystemRsrcs._mask = 0;

	_iTypeGrps.clear();
	_iItemGrps.clear();
	_slotGrps.clear();
	_segBusGrps.clear();
	_broadcastGrps.clear();
	_mergedBcstSegGrps.clear();
	_rsrcItems.clear();
	_rsrcItemsArr.clear();
	_resourceUpdateFrozen = false;

	_siteGrps.clear();
	_allSites.clear();
	_allSitedRsrcs.clear();
	_globalRsrcs.clear();
	_siteSharedRsrcs.clear();
	_threadSiteTbl.clear();
	_numSites = 0;

	// Free all the current Group objects.
	for(GroupList::iterator iter = _groupList().begin(); (iter != _groupList().end()); ++iter)
		delete *iter;
	_groupList().clear();
	_nameTable.clear();
}

//-----------------------------------------------------------------------------
void ResourceManager::initialize()
{
	// NOTE:: Thread Locks are not used here, since this must be done at TP install 
	//        Main-Thread setup time.  This routine causes all the ResourceArea data 
	//        to be wiped out, which is not thread safe even if this were locked.
	// REM:: The ResourceItemTable is expected to be "const static" from a runtime threadview.

	// Re-initialize, 
	//  First clear out all current data.
	clear();

	TesterBus::InstrumentTable const &instrTbl = TesterBus::InstrumentTable::getInstrumentTable();
	TesterBus::InstrumentTable::InstrBaseList const &typeList(instrTbl.getInstrTypes());

	// Start rebuild based on the current InstrumentTable.
	//  Rebuild by InstrType / instance.
	Cosmos::BitMask allRsrcs, uniqueRsrcs;
	for(TesterBus::InstrumentTable::InstrBaseList::const_iterator itype(typeList.begin()); 
		(itype != typeList.end()); ++itype) {
		Cosmos::BitMask typeRsrcs, iSlots(instrTbl.getSlots(*itype));
		for(Cosmos::BitMask::iterator slot = iSlots.begin(); !slot.atEnd(); ++slot) {
			InstrumentBase *instr(instrTbl.getInstrBase(*slot));
			Cosmos::BitMask instRsrcs(instr->getRsrcList());
			if (uniqueRsrcs.hasIntersect(instRsrcs)) {
				Cosmos::BitMask overlap(instRsrcs);
				overlap &= uniqueRsrcs;
				std::ostringstream detail;
				detail<<"Instrument(" <<instr->getName()<<").Slot["<<*slot
							   <<"] has overlapping resource: " <<overlap
					  <<", this is an illegal condition. InstrRsrc: "<<instRsrcs;
				COSMOS_USER_THROW(Cosmos::RuntimeError,"TesterBus::ResourceConfig: failed to set up test program resources", 
								  detail.str());
			}
			uniqueRsrcs |= instRsrcs;
			typeRsrcs   |= instRsrcs;
		}
		allRsrcs |= typeRsrcs; // Accumulate resources for the system.
	}
	// Init the special AllSystemRsrcs with all available rsrcs.
	_allSystemRsrcs._mask = allRsrcs;

	const Cosmos::BitMask slotRMask("0-255");
	int maxRsrcNum(0);
	// Create InstrType / InstrItem / Slot ResourceGroups, and also create the resource table.
	for(TesterBus::InstrumentTable::InstrBaseList::const_iterator iTypeItr(typeList.begin()), 
			iTypeEnd(typeList.end()); iTypeItr != iTypeEnd; ++iTypeItr) {
		Cosmos::BitMask typeRsrcs, instrSlots(instrTbl.getSlots(*iTypeItr));
		const InstrumentTypeInfo &tInfo((*iTypeItr)->getInstrTypeInfo());
		std::string typeName(tInfo.getTypeName());
		for(Cosmos::BitMask::iterator slotItr(instrSlots.begin()); !slotItr.atEnd(); ++slotItr) {
			// First insert the instruments resources
			InstrumentBase *instr(instrTbl.getInstrBase(*slotItr));
			const ResourceItemList &rList = instr->getResourceItemList();
			for(ResourceItemList::const_iterator rItr(rList.begin()), rEnd(rList.end()); rItr != rEnd; ++rItr) {
				ResourceItem *rsrc(*rItr);
				_rsrcItems.insert(RsrcItemTable::value_type(rsrc->getRsrcNum(), rsrc));
				if (rsrc->getRsrcNum() > maxRsrcNum)
				        maxRsrcNum = rsrc->getRsrcNum();
				rsrc->_name = unNamedRsrc; // Stops bad accesses from crashing.
			}

			// Then create a resource group for the slot.
			Cosmos::BitMask instrRsrcs(instr->getRsrcList());
			typeRsrcs |= instrRsrcs; // Accumulate resources for the type.
			std::string grpName;
			std::string sName("Slot"+itos(*slotItr));
			const ResourceId *mngId(0);
			if (!slotRMask.fullyContains(instrRsrcs)) {
								// User version of Group, with pogo only resources.
				mngId = &createResourceGroup(sName, (instrRsrcs-slotRMask));
				grpName = '_'+sName; // SlotGroup Table must use full Rsrc definition, including slot# Rsrc's.
			}
			else 
				grpName = sName; // Instr only has slot Rsrc#, it is used for users and slot Table.

			ResourceGroup &slotGroup((ResourceGroup &) createResourceGroup(grpName, instrRsrcs));
			const InstrumentInfo &iInfo(instr->getInstrInfo());
			_slotGrps[*slotItr] = InstrPair(instr, &slotGroup);

			int itemId (iInfo.getInstrItemId()); // Create an Item# alias for the instrRsrc also.
			ResourceGroup &itemGroup((ResourceGroup &) createResourceGroup(("Item"+itos(itemId)), instrRsrcs));
			_iItemGrps[itemId] = InstrPair(instr, &itemGroup);

			if (!mngId) mngId = &slotGroup;
			instrTbl.setInstrItemRsrcId(instr, slotGroup, *mngId); // Use slot group for slotName to carry thru.

			if (instr->getName() != typeName) { // Instrument Id name does not match typeName,
				Cosmos::BitMask gRsrcs(instrRsrcs); // Create a group matching the instrument ID name.
				gRsrcs -= slotRMask;
				const Core::ResourceId *gId(findResourceId(instr->getName().c_str()));
				if (gId) gRsrcs |= gId->getMask(); // Grow the group associated with this name.
				createResourceGroup(instr->getName(), gRsrcs);
			}
		}
		// Create a resource group for the instrument type.
		std::string grpName;
		if (!slotRMask.fullyContains(typeRsrcs)) {
			// User version of Group, with pogo only resources.
			createResourceGroup(typeName, (typeRsrcs-slotRMask));
			grpName = '_' + typeName; // InstrGroup Table must use full Rsrc definition, including slot# Rsrc's.
		}
		else grpName = typeName;	// Instr only has slot Rsrcs#, it is used for users and instr Table.

		ResourceGroup &typeGroup = (ResourceGroup &) createResourceGroup(grpName, typeRsrcs);
		_iTypeGrps[tInfo.getFactoryName()] = ITypePair(&tInfo, &typeGroup);
		instrTbl.setInstrTypeRsrcId(*iTypeItr, typeGroup);
	}
	_rsrcItemsArr.resize(maxRsrcNum+1,0); // Set size and clear them
	// Create the RegisterBus ResourceGroups now that the resourceItem table exists.
	std::map<RegisterBus*, Cosmos::BitMask> busMap;
	for(RsrcItemTable::const_iterator itr(_rsrcItems.begin()); itr != _rsrcItems.end(); ++itr) {
		busMap[&itr->second->getRegisterBus()] += itr->second->getRsrcNum();
		_rsrcItemsArr[itr->first] = itr->second;
	}
	for(std::map<RegisterBus*,Cosmos::BitMask>::iterator itr(busMap.begin()); itr != busMap.end(); ++itr) {
		int busId(itr->first->getUid());
		ResourceGroup &busGroup((ResourceGroup &) createResourceGroup(("SegmentBus"+itos(busId)), itr->second));
		_segBusGrps[busId] = SegmentPair(itr->first, &busGroup);
		itr->first->wrappedBus().assignRsrcId(busGroup);
	}

	{				// Add the special groups to the group table also.
		Cosmos::Mutex::Lock lock(rsrcMutex); // Lock during name insertion.
		_insertId(AllSystemResources, &_allSystemRsrcs, false);
		_allRsrc = _allSystemRsrcs;	// Update the allRsrc object.

		_insertId(NullResourceGroup,  &_nullGroup,      false);
		// Do NOT insert the NullRsrc into the table, it must maintain consistency at all times
		//  and if put in the nameTable, it goes non-consistent during clear/init operations.
		//_insertId(NullResourceItem, &_nullRsrcItem, false); Do not insert NullRsrc.
	}
	// Default the SiteTable to Site0 = _allSystemRsrcs.
	_siteGrps.insert(SiteGroups::value_type (0, &_allSystemRsrcs));

	//  Then disable site masks on bus / instruments.
	Cosmos::BitMask initSiteMask("0");
	BusManager &bmgr(BusManager::getInstance());
	bmgr.initSiteMapping(initSiteMask, _allSystemRsrcs.getMask());
	bmgr.setProcessingMode(TesterBus::ThreadDisabled);
	setCurrThreadSiteMask(initSiteMask);

    const TesterBus::InstanceTable &instanceTbl(TesterBus::InstanceTable::Reference());
	// Create instrument specific special groups.
    for(auto iBase : instrTbl.getInstruments()) {
		iBase->createSpecialGroups();
        // Handle generic instrument Instancing support if slot is instance active.
        //  Instruments with per-segment support manage there resources in createSpecialGroups.
        Resource instanceRsrcs(TesterBus::CurrInstanceResources);
        if (instanceTbl.isSlotActive(iBase->getSlotId()) && 
            !instanceRsrcs.hasIntersect(iBase->getInstrInfo().getManagedResources()))
            growResourceGroup(TesterBus::CurrInstanceResources, iBase->getInstrInfo().getManagedResources().getMask());
    }

	for(auto cfgr : bmgr.getActiveConfigurators())
        cfgr->setupRegisterBroadcast();

    // Build mergedBcstGrp for the BroadcastRsrcIter.
    SegmentGroups segTbl(_segBusGrps); // Get copy of segBus table.
    for(auto const &bgPr : _broadcastGrps) { // For each broadcast group.
        _mergedBcstSegGrps.emplace(bgPr.first, bgPr.second);
        for(auto itr(segTbl.begin()); itr != segTbl.end(); ) {
            if (itr->second.second->getMask().hasIntersect(bgPr.second.second->getMask()))
                itr = segTbl.erase(itr); // Overlap, remove segment entry.
            else ++itr; // Increment to next segbus item.
        }
    }
    for(auto const &segPr : segTbl)  // Add remaining segments to the merged table.
        _mergedBcstSegGrps.emplace(segPr.first, segPr.second);

    // Done with Resource initialization.
    TesterBus::HwStateTable::Reference().initialize();
	bmgr.setTBusState(TesterBus::RsrcInit);
}

//-----------------------------------------------------------------------------
void ResourceManager::setBroadcastGroup(RegisterBus &rbus, const ResourceGroup &rgrp)
{
    _broadcastGrps.emplace(rbus.getUid(), BusGroupPair(&rbus, &rgrp));
}

//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
const Core::ResourceId &ResourceManager::getResourceId(const Cosmos::NameToken &token, bool *valid)
{
	Cosmos::Mutex::Lock lock(rsrcMutex); // Lock during name lookup process.

	const ResourceId *id = _findId(token);
	if (!id) id = _findIndexId(token);
	if ((!id) && (token.hasDot())) { // try to see if separating the . operator from the signal...
		const Cosmos::NameToken sToken(token.dotToken());
		id = _findId(sToken);
		if (!id) id = _findIndexId(sToken);
	}
	if (id) {
		if (valid) *valid = true;
		return *id;
	}
	if (valid) *valid = false;
	return getNullResourceItem();		// Not found, return null resource.
}

//-----------------------------------------------------------------------------
const Core::ResourceId *ResourceManager::_findIndexId(const Cosmos::NameToken &token)
{
	// Check for a indexed group as in:: "namexxx[y]"
	if (!token.hasIndex()) return 0;

	// Yes, find base group, if exists.
	ResourceId *id = _findId(token.indexToken());
	if (!id) return 0;

	// Base group found, extract index.
	int x = token.index();
	// Offset into the bitMask to find RsrcNum.
	Cosmos::BitMask::iterator iter(id->getMask().begin());
	iter += x;
	// If Index is valid and rsrc exists, return it.
	if (iter != id->getMask().end()) return findResourceItem(*iter);
	return 0;
}

//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
const Core::ResourceId &ResourceManager::getResourceId(int rsrcNum, bool *valid)
{
	const ResourceId *id(findResourceItem(rsrcNum));
	if (id) {
		if (valid) *valid = true;
		return *id;
	}
	if (valid) *valid = false;
	return getNullResourceItem();		// Not found, return null resource.
}

//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
const Core::ResourceGroup &ResourceManager::getInstrTypeGroup(Core::InstrumentBase *instr)
{
	if (instr) {
		// InstrType map is one of the static-const maps not needing locked.
		//  If it needs locked, the other tables (rsrc,instr,site,slot,part) need locked also.
		//  By design non of these need locked because they are all initialized 
		//   at startup time before anything else can touch the resource area.
		const std::string &fName(instr->getInstrTypeInfo().getFactoryName());
		InstrTypeGroups::const_iterator iter = _iTypeGrps.find(fName);
		if (iter != _iTypeGrps.end()) return *iter->second.second;
	}
	return _nullGroup;
}

//-----------------------------------------------------------------------------
const Core::ResourceGroup &ResourceManager::getInstrItemGroup(int id)
{
	if (id >= 0) {
		// InstrItem map is one of the static-const maps not needing locked.
		//  If it needs locked, the other tables (rsrc,instr,site,slot,part) need locked also.
		//  By design non of these need locked because they are all initialized 
		//   at startup time before anything else can touch the resource area.
		InstrItemGroups::const_iterator iter = _iItemGrps.find(id);
		if (iter != _iItemGrps.end()) return *iter->second.second;
	}
	return _nullGroup;
}

//-----------------------------------------------------------------------------
const Core::ResourceGroup &ResourceManager::getSlotGroup(int id)
{
	if (id >= 0) {
		// Slot map is one of the static-const maps not needing locked.
		//  If it needs locked, the other tables (rsrc,instr,site,slot,part) need locked also.
		//  By design non of these need locked because they are all initialized 
		//   at startup time before anything else can touch the resource area.
		SlotGroups::const_iterator iter = _slotGrps.find(id);
		if (iter != _slotGrps.end()) return *iter->second.second;
	}
	return _nullGroup;
}

//-----------------------------------------------------------------------------
const Core::ResourceGroup &ResourceManager::getSegmentGroup(int id)
{
	if (id >= 0) {
		// Segment map is one of the static-const maps not needing locked.
		//  If it needs locked, the other tables (rsrc,instr,site,slot,part) need locked also.
		//  By design non of these need locked because they are all initialized 
		//   at startup time before anything else can touch the resource area.
		SegmentGroups::const_iterator iter = _segBusGrps.find(id);
		if (iter != _segBusGrps.end()) return *iter->second.second;
	}
	return _nullGroup;
}

//-----------------------------------------------------------------------------
const Core::ResourceGroup &ResourceManager::getBroadcastGroup(int id)
{
	if (id >= 0) {
		// Broadcast map is one of the static-const maps not needing locked.
		//  If it needs locked, the other tables (rsrc,instr,site,slot,part) need locked also.
		//  By design non of these need locked because they are all initialized 
		//   at startup time before anything else can touch the resource area.
        BroadcastGroups::const_iterator iter = _broadcastGrps.find(id);
        if (iter != _broadcastGrps.end())
            return *iter->second.second;
	}
	return _nullGroup;
}

//-----------------------------------------------------------------------------
const Core::ResourceGroup &ResourceManager::getSiteGroup(int site)
{
	if (site >= 0) {
		// Site map is one of the static-const maps not needing locked.
		//  If it needs locked, the other tables (rsrc,instr,site,slot,part) need locked also.
		//  By design non of these need locked because they are all initialized 
		//   at startup time before anything else can touch the resource area.
		SiteGroups::const_iterator iter = _siteGrps.find(site);
		if (iter != _siteGrps.end()) return *iter->second;
		if (_siteGrps.size() <= 1) // Single site setup, regardless of site#
			return _allSystemRsrcs;	// has all resources assigned to it.
	}
	return _nullGroup;
}

//-----------------------------------------------------------------------------
Core::ResourceItem &ResourceManager::getResourceItem(int rsrcNum)
{
	ResourceItem *item = findResourceItem(rsrcNum);
	if (item) return *item;
	return getNullResourceItem();
}

//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
const Core::ResourceId *ResourceManager::findResourceId(const Cosmos::NameToken &token)
{
	Cosmos::Mutex::Lock lock(rsrcMutex); // Lock during name lookup process.
	return _findId(token);
}

//-----------------------------------------------------------------------------
Core::ResourceItem *ResourceManager::findResourceItem(int rsrcNum)
{
        if (rsrcNum < 0 || rsrcNum >= _rsrcItemsArr.size()) return 0;
	//   Optimized interface to eliminate the map find, use the vector instead for direct access
	return _rsrcItemsArr[rsrcNum];
}

// Builds up a list of resources that intersect with the given Resource.
void ResourceManager::findIntersectingResources(const Core::Resource &rsrc, std::vector<const Core::ResourceId*> &idTbl)
{
	for(int i(idTbl.size()); --i >= 0; idTbl.pop_back()); // Assure idTable is empty (without free).
	if (rsrc.empty()) return;							  //  No rsrc items, is an empty list.

	for(RsrcItemIter rItr(rsrc); !rItr.atEnd(); ++rItr) 
		idTbl.push_back(&rItr.getResourceItem()); // Each item is part of parent, by definition.

	Cosmos::Mutex::Lock lock(rsrcMutex); // Lock group table access.
	for(GroupList::const_iterator itr(_groupList().begin()), etr(_groupList().end()); itr != etr; ++itr)
		if (rsrc.hasIntersect(*(*itr)))
			idTbl.push_back(*itr);
}

//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
void ResourceManager::initResourceAssignment()
{
	// Initialization for resource re-setup / re-assignment cannot destroy any
	//  resource objects. Since they could be reference by some one.  
	//  The site-group context can be change though and 
	//  and the name-table resource references cleared.
	Cosmos::Mutex::Lock lock(rsrcMutex); // Lock during initialization process.

	_numSites = 0;
	_allSites.clear();			// Clear site group contents, keeping group object intact.
	_allSitedRsrcs.clear();
	_globalRsrcs.clear();
	_siteSharedRsrcs.clear();
	_threadSiteTbl.clear();
	_siteRsrcMap.clear();

	// For all the currently defined siteGroups, clear the ResourceGroup bitMasks.
	//  The defined / existing ResourceGroups cannot be deleted to maintain ResourecID object existence.
	for(SiteGroups::iterator itr = _siteGrps.begin(); (itr != _siteGrps.end()); ++itr) 
		if (itr->second != &_allSystemRsrcs) { // Only clear if not the default allSystemRsrcs.
			itr->second->_mask.clear();
			itr->second->_updCount++;
		}
	_siteGrps.clear();			// Now clear the sitetable.

	// Default the SiteTable to Site0 = _allSystemRsrcs.
	_siteGrps.insert(SiteGroups::value_type (0, &_allSystemRsrcs));

	for(RsrcItemTable::iterator rsrc = _rsrcItems.begin(); (rsrc != _rsrcItems.end()); ++rsrc) {
		Cosmos::NameToken nToken(rsrc->second->getName().c_str());
		ResourceId *rId = _findId(nToken); // Clear name-table pointer to resource.
		if (rId == rsrc->second) _insertId(nToken, 0, true);
		// Reset the resource name to the unNamedRsrc.
		rsrc->second->_name = unNamedRsrc; // Stops bad accesses from crashing.
		rsrc->second->_site = -1;
	}
	lock.unlock();			// Done with critical area.
	
	//  Then disable site masks on bus / instruments.
	Cosmos::BitMask initSiteMask("0"); // Enable site 0 as default.
	BusManager::getInstance().setProcessingMode(TesterBus::ThreadDisabled);
	BusManager::getInstance().initSiteMapping(initSiteMask, _allSystemRsrcs.getMask());
	setCurrThreadSiteMask(initSiteMask);

	_resourceUpdateFrozen = false; // Done, unlock so resource setup can be re-done.
}

//-----------------------------------------------------------------------------
void ResourceManager::setResourceSite (Core::ResourceItem &id, int site)
{
	if (_resourceUpdateFrozen) 
		COSMOS_THROW(Cosmos::RuntimeError, "ResourceManager:: Resource modification frozen.", "");

	id._site  = site;
	_allSites += site;			// Accumulate all used/defined sites.
	_siteRsrcMap[site] += id.getRsrcNum();
}

//-----------------------------------------------------------------------------
void ResourceManager::setResourceName(Core::ResourceItem &id, std::string const &name)
{
	if (_resourceUpdateFrozen) 
		COSMOS_THROW(Cosmos::RuntimeError, "ResourceManager:: Resource modification frozen.", "");

	Cosmos::Mutex::Lock lock(rsrcMutex); // Lock during name insertion.
	id._name = name;			// Set ResourceItem name to user signal name.
	_insertId(name.c_str(), &id, true);
}

//-----------------------------------------------------------------------------
void ResourceManager::setResourceInfo(Core::ResourceItem &id, std::string const &name, int site,
                                      std::map<std::string, std::set<std::string> > const &atMap)
{
	if (_resourceUpdateFrozen) 
		COSMOS_THROW(Cosmos::RuntimeError, "ResourceManager:: Resource modification frozen.", "");

	Cosmos::Mutex::Lock lock(rsrcMutex); // Lock during name insertion.
	id._name  = name;			// Set ResourceItem name to user signal name.
	_insertId(name.c_str(), &id, true);
	id._site  = site;

        // merge attribute map into the existing attribute map
        for (std::map<std::string, std::set<std::string> >::const_iterator atMapIter = atMap.begin(); atMapIter != atMap.end(); atMapIter++)
            id._atMap[atMapIter->first].insert(atMapIter->second.begin(), atMapIter->second.end());

	_allSites += site;			// Accumulate all used/defined sites.
	_siteRsrcMap[site] += id.getRsrcNum();
}

//-----------------------------------------------------------------------------
void ResourceManager::freezeResourceModifications(const BitMaskList &threadSites)
{
	if (_resourceUpdateFrozen)
		COSMOS_THROW(Cosmos::RuntimeError, "ResourceManager:: Resource modification already frozen.", "");
	_resourceUpdateFrozen = true;	

	if (_allSites.any() && !_allSites.isSingle()) {
		_numSites = _allSites.last() +1; 

		_siteGrps.clear();		// Clear default and rebuild full site table.
		for(SiteRsrcMap::iterator itr(_siteRsrcMap.begin()), etr(_siteRsrcMap.end()); itr != etr; ++itr) {
			int site(itr->first);
			// Create a resource group for the site.
			ResourceGroup &siteGroup((ResourceGroup&)createResourceGroup(("Site"+itos(site)), itr->second));
			_siteGrps.insert(SiteGroups::value_type (site, &siteGroup));
			_allSitedRsrcs |= siteGroup.getMask();

			// See if there are shared rsrcs.
			for(SiteRsrcMap::iterator xtr(_siteRsrcMap.begin()); xtr != etr; ++xtr)
				if ((xtr != itr) && itr->second.hasIntersect(xtr->second)) {
					Cosmos::BitMask shared(itr->second);
					shared &= xtr->second;
					_siteSharedRsrcs |= shared;
				}
		}
		_globalRsrcs  = _allSystemRsrcs.getMask();
		_globalRsrcs -= _allSitedRsrcs; 

		_threadSiteTbl = threadSites;
	}
	else {						
		// Single site setup, not nessecarily site0.  But from a HW setup there
		//  is no difference.  HW-SiteMasking is disabled in HW terms, with all 
		//  pins assigned in the given site.
		_numSites = 1;
		int baseSite = 0;
		if (_allSites.any()) baseSite = _allSites.first();
		_siteGrps.clear();		// Clear out the default table.
		_allSites.clear();
		_siteSharedRsrcs.clear();
		_threadSiteTbl.clear();

		_allSitedRsrcs = _siteRsrcMap[baseSite];

		// Create a resource group for the site.
		ResourceGroup &siteGroup((ResourceGroup&) createResourceGroup(("Site"+itos(baseSite)), _allSystemRsrcs._mask));
		_siteGrps.insert(SiteGroups::value_type (baseSite, &siteGroup));

		//---------------------------------------------------------
		// Disable site selection but use the baseSite as the single site setup
		_allSites += baseSite;
	}
    createResourceGroup(Core::allPins, _allSitedRsrcs); // (re)Define the "_AllPins" resource group.
	//-----------------------------------------------------------------------------------
	// Done with build, send data to the BusManager and configurator for Multi-Site HW setup needed.
	BusManager::getInstance().initSiteMapping(_allSites, _allSystemRsrcs.getMask());
	BusManager::getInstance().setProcessingMode(TesterBus::SingleThread);

	//  Then set current thread to access all sites.
	setCurrThreadSiteMask(_allSites);

	{
		Cosmos::ThreadTagger tagger;
		if (tagger) {
			tagger<<"Resource setup frozen:"
				  <<" LoadedSites= "<<_allSites
				  <<", SiteMappedRsrcs= "<<_allSitedRsrcs;
			if (_siteSharedRsrcs.any())
				tagger<<", SiteSharedRsrcs= "<<_siteSharedRsrcs;
			if ((_threadSiteTbl.size() > 1) && _allSites.isMulti()) {
				tagger<<"\n ThreadSiteMapping:";
				const char *sep=" ";
				for(int i(0); i < _threadSiteTbl.size(); ++i, sep=", ")
					tagger<<sep<<"T"<<i<<"="<<_threadSiteTbl[i];
			}
			tagger<<std::endl;
		}
	}

	_siteRsrcMap.clear(); // Done with construction. delete the rsrcMap.

    TesterBus::HwStateTable::Reference().updateSiteConfig();
	BusManager::getInstance().setTBusState(TesterBus::SiteMapFrozen);
}

//-----------------------------------------------------------------------------
int ResourceManager::getNumSitesSetup() const { return _numSites; }
const Cosmos::BitMask &ResourceManager::getLoadedSites() const { return _allSites; }
const Cosmos::BitMask &ResourceManager::getAllSiteMappedRsrcs()  const { return _allSitedRsrcs; }
int ResourceManager::getNumSiteMappedThreads() const { return _threadSiteTbl.size(); }

Cosmos::BitMask const &ResourceManager::getThreadMappedSites(int thread) const
{
	if (BusManager::getInstance().getProcessingMode() != TesterBus::MultiThread)
		return getLoadedSites();

	if (thread < 0 || thread >= static_cast<int>(_threadSiteTbl.size())) {
		std::ostringstream msg;
		msg << "in " << BusManager::getInstance().getProcessingModeTCodes().name(BusManager::getInstance().getProcessingMode())
		    << " processing mode, thread group '" << thread
		    << "' is requested but there are " << _threadSiteTbl.size()
		    <<  " loaded thread groups:";
		for(int idx(0), len(_threadSiteTbl.size()); idx < len; ++idx)
			msg << "\n  loadedSites[" << idx << "]=" << _threadSiteTbl[idx];
		COSMOS_THROW(Cosmos::RuntimeError, "TesterBus:: Thread group does not exist", msg.str());
	}
	return _threadSiteTbl[thread];
}

//-----------------------------------------------------------------------------
void ResourceManager::setCurrThreadSiteMask(Cosmos::BitMask const &siteMask)
{
	if (_numSites > 1) {		// MultiSite enabled.
		if (!_allSites.isInclusive(siteMask)) {
			std::ostringstream detail;
			detail << "Sites: " << siteMask;
			COSMOS_THROW(Cosmos::RuntimeError, "TesterBus:: Undefined site selected", detail.str());
		}
		Cosmos::BitMask tmpMask = _globalRsrcs;
		for(Cosmos::BitMask::iterator site(siteMask.begin()); !site.atEnd(); ++site)
			tmpMask |= getSiteGroup(*site).getMask();

		BusManager::getInstance().setCurrThreadSiteMask(siteMask, tmpMask);
	}
	else 
		BusManager::getInstance().setCurrThreadSiteMask(siteMask, getSiteGroup(siteMask.first()).getMask());
}

//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
const Core::ResourceId &ResourceManager::createResourceGroup(std::string const &gName, std::vector<std::string> const &nameList)
{
	Cosmos::BitMask rsrcList; // Use getResourceId to assure a valid rsrcId is always returned.
	for(std::vector<std::string>::const_iterator rName(nameList.begin()), rNameEnd(nameList.end()); rName != rNameEnd; ++rName) 
		rsrcList |= getResourceId(rName->c_str()).getMask();

	return createResourceGroup(gName, rsrcList);		
}

//-----------------------------------------------------------------------------
const Core::ResourceId &ResourceManager::growResourceGroup(std::string const &name, Cosmos::BitMask const &newBits)
{
	const Core::ResourceId *existId(findResourceId(name.c_str()));
	if (!existId)
		return createResourceGroup(name, newBits);

	if (existId->getMask().fullyContains(newBits)) 
		return *existId;

	Cosmos::BitMask fullMask(newBits);
	fullMask |= existId->getMask();
	return createResourceGroup(name, fullMask);
}

//-----------------------------------------------------------------------------
const Core::ResourceId &ResourceManager::createResourceGroup(std::string const &name, Cosmos::BitMask const &rMask)
{
	Cosmos::Mutex::Lock lock(rsrcMutex); // Lock during creation process, unlocks on destruction.

	if (rMask.any() && _allSystemRsrcs._mask.empty())
		COSMOS_THROW(Cosmos::RuntimeError, "ResourceManager::createResourceGroup Manager not initialized",
					 ("Trying to create GroupId: "+name));

	Cosmos::NameToken nToken(name.c_str());
	ResourceId *rId = _findUnique(nToken);
	ResourceGroup *rGrp = 0;
	if (rId) {					// Existing name, check and update mask as needed.
		if (rId->getMask() != rMask) {
			if (nToken != rId->getName().c_str()) { // Update of a multi-named object.
				rId = rGrp = new ResourceGroup(name); // Create a new group object.
				_groupList().push_back(rGrp);
				_insertId(nToken, rId, true); // Repoint current nameTable position to point to the new group.  
			}
			else {
				rGrp = dynamic_cast<ResourceGroup*>(rId);
				if (rGrp == 0) // Alteration of a named system object is an error.
					COSMOS_THROW(Cosmos::RuntimeError, "ResourceManager:: Update of system RsrcId not allowed.",
								 ("RsrcId: "+rId->getName()));
			}
			rGrp->_mask = rMask;
			++(rGrp->_updCount);	// Always update count if change made.
		}
	}
	else if (!rMask.any()) {	// Multi-name of a null resource, do not overRide name.
		_insertId(nToken, rId = &getNullResourceItem(), false);
	}
	else {						// New group, create it and add to table.
		rId = rGrp = new ResourceGroup(name);
		rGrp->_mask = rMask;
		rGrp->_updCount++;
		_groupList().push_back(rGrp);
		_insertId(nToken, rId = rGrp, false);
		if (_siteGrps.size() != 0) { // this is so the first names will be from the signal map.
			for(Cosmos::BitMask::iterator itr(rMask.begin()), itrEnd(rMask.end()); itr!= itrEnd; ++itr) {
				if (!_rsrcItems.count(*itr))
					continue;
				ResourceItem *rsrc(_rsrcItems[*itr]);
				if (rsrc->getName() == unNamedRsrc)
					rsrc->_name = rGrp->getName();
			}
		}
	}
	return *rId;				// Return reference to group.
}

//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
