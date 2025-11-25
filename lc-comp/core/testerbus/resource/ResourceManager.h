/*************************************************************************\
* (c) Copyright 2002-2012, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

#pragma once

/*! @file
 *
 *  ResourceManager for the testerbus area. It is a singleton object, 
 *   being a single point-of-contact for all resource/group/site 
 *   information.  It has many helper objects, which are all
 *   privately owned and managed to help in it's tasks.
 *
 *   ALL information externally viewable is static-const from a 
 *   multiThreading standpoint, therefore no access restrictions 
 *   are needed.  This info is created at System BootTime and 
 *   TestProgram NameMap setup time. Only the "XetCurrThreadSiteXX()" 
 *   methods are multiThread using the using the (ThreadLocalStorage)
 *   OS-TLS for maintaining per-thread site information if indeed 
 *   this is actually needed.  IE. Single-Site setup does not require 
 *   per-thread TLS usage.
 *
 * ** ResourceManager is tied to the BusManager for re-initialization.  
 *    IE. Destroy all contents and re-create from scratch.  From a 
 *    TestProgram standpoint this occures at the beginning of the 
 *    Install flow in the InstallNameMap/setupSignals template, 
 *    using:: ITA.getArea("config/BusIface")
 *               .setD("AllSystemRsrcs", "Reset", "Initialize");
*/
/*
Acknowledgments: Copied from XTOS system SW.
*/

#include "cosmlib/bitmask/BitMask.h"
#include "cosmlib/token/NameToken.h"
#include "testerbus/instrument/InstrumentInfo.h"
#include "testerbus/manager/TesterItf.h"
#include <iostream>
#include <map>
#include <set>
#include <vector>

namespace LTXC
{
	namespace Core {
		class Resource;
		class ResourceGroup;
		class ResourceItem;
		class RegisterBus;

		class ResourceManager : public TesterBus::TesterItf {
		public:
			static ResourceManager &Reference();

			//---------------------------------------------------------------
			// Map tables visible externally as static-const tables.
			typedef std::pair<const InstrumentTypeInfo*, const ResourceGroup*> ITypePair;
			typedef std::pair<InstrumentBase*,     const ResourceGroup*> InstrPair;
			typedef std::pair<RegisterBus*,        const ResourceGroup*> BusGroupPair;
			typedef std::pair<RegisterBus*,        const ResourceGroup*> SegmentPair;

			// Map tables visible externally as static-const tables.
			//  Order is in resource / slot order as configured.
			//  REM Order defines iteration order.
			typedef std::map<std::string, ITypePair> InstrTypeGroups; // InstrType/Group map, instrTypeName is index.
			typedef std::map<int, InstrPair> InstrItemGroups; // Instr/Group map, index is instrument ItemId.
			typedef std::map<int, InstrPair> SlotGroups; // Instr/Group map, index is slotId.
			typedef std::map<int, SegmentPair> SegmentGroups;  // Segment(Bus)/Group map, index is SegmentId (RegBusUID).
			typedef std::map<int, BusGroupPair> BroadcastGroups; // Broadcast(Bus)/Group map, Index is RegBusUID.
			typedef std::map<int, const ResourceGroup *> RsrcGroupMap; // Generic Int/Group map.
			typedef std::map<int, ResourceItem  *> RsrcItemTable;    // Index it the resource#.
			typedef std::map<int, ResourceGroup *> SiteGroups;       // Index is Site#
			typedef std::vector<ResourceItem  *> RsrcItemArr;    // Index it the resource#.

			const InstrTypeGroups &getInstrTypeGroups() const { return _iTypeGrps;  }
			const SegmentGroups   &getSegmentGroups()   const { return _segBusGrps; }
			const InstrItemGroups &getInstrItemGroups() const { return _iItemGrps;  }
			const SlotGroups      &getSlotGroups()      const { return _slotGrps;   }
			const SiteGroups      &getSiteGroups()      const { return _siteGrps;   }
			const RsrcItemTable   &getRsrcItemTable()   const { return _rsrcItems;  }

			//  Only contains Broadcast groups, could be empty / partial.
			const BroadcastGroups &getBroadcastGroups() const { return _broadcastGrps; }

			//  Full system merged Broadcast / Segment groups for BroadcastRsrcIter.
			const BroadcastGroups &getMergedBroadcastSegmentGroups() const { return _mergedBcstSegGrps; }

			//---------------------------------------------------------------
			// Get functions, mainly for use by the ResourceObject, but available
			//  to all.  However correct resource setting / site handling is only
			//  guarenteed if the ResourceObject is used for this activity.
			// All getXXX routines returns a valid object.  But it could be a Null object.

			// Generic name look up facility for getting a ResourceId.
			// NOTE:: Usage of this method is discouraged unless a ResourceId is explictly needed.
			//  If a Resource is needed, let it do the string/char* to Resource conversion.
			// Does a normal name-match, but also allows indexing into a group
			//  to access an individual resource, as in:: AllBusPins[10].
			//  ** Always returns a usable ResourceId, but possibly a NullGroup.
			//  The [optional] valid flag is returned True if a valid resource.
			const ResourceId &getResourceId(const Cosmos::NameToken &name, bool *valid=0);
			const ResourceId *findResourceId(const Cosmos::NameToken &name);
			//Reverse look-up needed for Simulator (only) integration with BitMask resources
			const ResourceId &getResourceId(int rsrcNum, bool *valid=0);

			const ResourceGroup &getInstrTypeGroup(InstrumentBase *instr);
			const ResourceGroup &getSegmentGroup(int segId);
			const ResourceGroup &getBroadcastGroup(int busId);
			const ResourceGroup &getInstrItemGroup(int itemId);
			const ResourceGroup &getSlotGroup(int slotId);
			const ResourceGroup &getSiteGroup(int site);

			ResourceItem  &getResourceItem(int rsrcNum);
			ResourceItem *findResourceItem(int rsrcNum);

			// Builds up a list of resources that intersect with the given Resource.
			void findIntersectingResources(const Resource&, std::vector<const ResourceId*>&);

			//---------------------------------------------------------------
			// Failsafe return object for objects needing to return a resourceObject reference.
			ResourceItem        &getNullResourceItem() const;
			const ResourceGroup &getNullResourceGroup() const;
			const ResourceGroup &getAllSystemResourceGroup() const;
			const Resource      &getNullResource() const;
			const Resource      &getAllSystemResource() const;

			//---------------------------------------------------------------
			// Resource modification routines, intended only for Name-Map processing
			//  after a config/BusIface.set(allpins, Initialize, Full); 
			//  which clears the ResourceFreeze-Lock.  
			//  Updating of resource information is 
			// Once the lock is set calls to these routines will produce exceptions.
			// Note calling the lock also triggers hardware setup of the 
			//  Resource/site assignements.
			void initResourceAssignment();
			void setResourceSite (ResourceItem &id, int site);
			void setResourceName (ResourceItem &id, const std::string &name);
			void setResourceInfo (ResourceItem &id, const std::string &name, int site,
								  const std::map<std::string,std::set<std::string> > &atMap);

			typedef std::vector<Cosmos::BitMask> BitMaskList;
			void freezeResourceModifications(const BitMaskList &threadSiteMap);

			// Broadcast setup, processed at end of Step5-ResourceManager::init() by the active configurators.
			void setBroadcastGroup(RegisterBus&, const ResourceGroup&);

			//---------------------------------------------------------------
			// Site related info access, based on froze Resource information.
			int getNumSitesSetup() const;
			const Cosmos::BitMask &getLoadedSites() const;
			const Cosmos::BitMask &getAllSiteMappedRsrcs() const;

			int getNumSiteMappedThreads() const;
			const Cosmos::BitMask &getThreadMappedSites(int threadId) const;

			//---------------------------------------------------------------
			// General purpose Resource group creation.  
			//  Can be called at runtime, **Multi-ThreadSafe** however once a 
			//  rsrcGroup is created it cannot be deleted, but it can be modified.
			//  It is important for per-Thread groups to be named uniquely 
			//  (responsibility of caller) so there is no cross thread interference.
			const ResourceId &createResourceGroup(const std::string &name, 
												  const Cosmos::BitMask &rlist);
			//  Same as create except or's bits into existing info (if any).
			//   For initial creation is same as create.
			const ResourceId &growResourceGroup(const std::string &name, 
												const Cosmos::BitMask &addlist);

			//---------------------------------------------------------------
			// Multi-ThreadSafe, allowing the user to provide a list of RsrcGroups
			//  to create a new "name" resource group from.
			const ResourceId &createResourceGroup(const std::string &groupName, 
												  const std::vector<std::string> &rsrcNameList);

			//---------------------------------------------------------------
			void setCurrThreadSiteMask(const Cosmos::BitMask &siteMask);

			void displayConfig(std::ostream &str, 
							   ConfigDisplay::Flags flags = ConfigDisplay::Normal,
							   const std::string &offs = "");
			void validateHwParticipate(std::ostream &ostr);

			// Config / initialization control.
			void clear();
			void initialize(); // Clear out all tables, bus-reinit will rebuild them.

		private:
			ResourceManager();	// Only instanciated statically by self.cpp object.
			~ResourceManager();

			//---------------------------------------------------------------
			// Type/Item/Bus/Rsrc tables are filled during system configuration.
			//  They become static-const once this has occured.
			//  The only exception is a Resource can be updated from a NameMap 
			//  load to assign a site and userName to the resource, but this is 
			//  also a const-static operation once the NameMap is installed.
			InstrTypeGroups _iTypeGrps;
			InstrItemGroups _iItemGrps;
			SlotGroups      _slotGrps;
			SegmentGroups   _segBusGrps;
			BroadcastGroups _broadcastGrps;
			BroadcastGroups _mergedBcstSegGrps;
			RsrcItemTable   _rsrcItems;
			RsrcItemArr     _rsrcItemsArr;
			bool            _resourceUpdateFrozen;

			//---------------------------------------------------------------
			// Site information is filled in from testProgram - NameMap 
			//  configuration.  This become static-const once this has occured
			//  and is independent of multi-threading.  Each SiteId refers to
			//  a ResourceGroup containing all the Resources for that site.
			//  NOTE:: For single site operation siteGrp table has one entry
			//  using _allSystemRsrcs, and _allSites being an Empty BitMask.
			int             _numSites;
			SiteGroups      _siteGrps;
			Cosmos::BitMask _allSites;
			Cosmos::BitMask _allSitedRsrcs;
			Cosmos::BitMask _siteSharedRsrcs; // Resources with shared across sites.
			Cosmos::BitMask _globalRsrcs;     // Nonloaded resources.
			BitMaskList     _threadSiteTbl;

			typedef std::map<int, Cosmos::BitMask> SiteRsrcMap;
			SiteRsrcMap     _siteRsrcMap; // Table used for resource Site mapping definition.

			//---------------------------------------------------------------
			// ResourceManager is a singleton, so other data is defined static in .cpp.
			//  This allows internal data type changes/optimizations 
			//  without affecting external dependencies.
			//---------------------------------------------------------------
			const ResourceId *_findIndexId(const Cosmos::NameToken &name);

			//---------------------------------------------------------------
			// Disallow copying of any type.
			ResourceManager(const ResourceManager&);
			ResourceManager &operator = (const ResourceManager&);
		};
	}
}
