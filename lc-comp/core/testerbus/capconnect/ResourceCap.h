#ifndef _CORE_TESTERBUS_CAP_RESOURCE_H_
#define _CORE_TESTERBUS_CAP_RESOURCE_H_
/*************************************************************************\    
* (c) Copyright 2010-2011 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
/*! @file
 *
 *  CAP drivers for:
 *    TesterBus.Resource
 *    TesterBus.Resource.InstrItemIter
 *    TesterBus.Resource.InstrTypeIter
 *    TesterBus.Resource.RsrcItemIter
 *    TesterBus.Resource.SegmentIter
 *    TesterBus.Resource.SiteIter
 *    TesterBus.Resource.SlotIter
 *
*/
#include "TesterBusCap.h"

namespace LTXC
{
	namespace Core {
		namespace TesterBus { namespace Cap {

			//-----------------------------------------------------------------------
			// Resource driver, supports the various Resource interfaces,
			//  using the local resource in the TesterBusCap::HWContext
			class ResourceCap : public Cosmos::CapDriver {
				Cosmos::ManagedObjectPointer<TesterBusCap> _parentTBC;

				~ResourceCap(); // Only deleted by base-class definition.

				ResourceCap(TesterBusCap&);
				//----------------------------------------------------

				Resource &accessRsrc();

				// The CAP interfaces:
				void setName(const Cosmos::Token&, const std::string&, Cosmos::CapContext&, bool);
				void findName(const Cosmos::Token&, const std::string&, Cosmos::CapContext&, bool);
				void getName(const Cosmos::Token&, std::string&, Cosmos::CapContext&);

				void doDisplay (const Cosmos::Token&, const std::string&, Cosmos::CapContext&, bool);
				void getDisplay(const Cosmos::Token&, std::string&, Cosmos::CapContext&);

				void setRsrc(const Cosmos::Token&, Cosmos::CapContext&, Cosmos::CapContext&);

				// Logic operations:
				//   By Resource(Area)
				void andRsrc(const Cosmos::Token&, Cosmos::CapContext&, Cosmos::CapContext&);
				void orRsrc (const Cosmos::Token&, Cosmos::CapContext&, Cosmos::CapContext&);
				void subRsrc(const Cosmos::Token&, Cosmos::CapContext&, Cosmos::CapContext&);
				//   By ResourceName
				void andRsrc(const Cosmos::Token&, const std::string&, Cosmos::CapContext&, bool);
				void orRsrc (const Cosmos::Token&, const std::string&, Cosmos::CapContext&, bool);
				void subRsrc(const Cosmos::Token&, const std::string&, Cosmos::CapContext&, bool);

                // Parse name: (name1+name2)-name3&(name4+name5) : presidence is simple left->right supporting nested ()'s.
				void parseName(const Cosmos::Token&, const std::string&, Cosmos::CapContext&, bool);

				// Make a named ResourceGroup from the given contents and re-assign self to new group.
				void makeGroup(const Cosmos::Token&, const std::string&, Cosmos::CapContext&, bool);
                void growGroup(const Cosmos::Token&, const std::string&, Cosmos::CapContext&, bool);

				// Test operations:
				void isEmpty (const Cosmos::Token&, bool&, Cosmos::CapContext&);
				void isValid (const Cosmos::Token&, bool&, Cosmos::CapContext&);
				
				// GetArea access to the RsrcIter types.
				//  Iters maintain the linkage to the hierarchy parent resource, if not modification.
				//  Iters access never exception but can return an "atEnd" iter.
				const Cosmos::CapRoute::Node *getITypeRItr(const Cosmos::Token&, Cosmos::CapContext&, Cosmos::CapContext&);
				const Cosmos::CapRoute::Node *getIItemRItr(const Cosmos::Token&, Cosmos::CapContext&, Cosmos::CapContext&);
				const Cosmos::CapRoute::Node *getSlotRItr (const Cosmos::Token&, Cosmos::CapContext&, Cosmos::CapContext&);
				const Cosmos::CapRoute::Node *getSiteRItr (const Cosmos::Token&, Cosmos::CapContext&, Cosmos::CapContext&);
				const Cosmos::CapRoute::Node *getSegmRItr (const Cosmos::Token&, Cosmos::CapContext&, Cosmos::CapContext&);
				const Cosmos::CapRoute::Node *getRItemItr (const Cosmos::Token&, Cosmos::CapContext&, Cosmos::CapContext&);

				// GetArea access to the various objects.
				//  NullRsrc Item is returned if rsrc is empty.
				const Cosmos::CapRoute::Node *getFirstRItem(const Cosmos::Token&, Cosmos::CapContext&, Cosmos::CapContext&);
				//  All issue an exception if the resource is not focused to a individual item.
				const Cosmos::CapRoute::Node *getInstrument(const Cosmos::Token&, Cosmos::CapContext&, Cosmos::CapContext&);
				const Cosmos::CapRoute::Node *getITypeInfo (const Cosmos::Token&, Cosmos::CapContext&, Cosmos::CapContext&);
				const Cosmos::CapRoute::Node *getInstrInfo (const Cosmos::Token&, Cosmos::CapContext&, Cosmos::CapContext&);
				const Cosmos::CapRoute::Node *getRegBus    (const Cosmos::Token&, Cosmos::CapContext&, Cosmos::CapContext&);
				// Get value interfaces:
				void getSlotId(const Cosmos::Token&, int&, Cosmos::CapContext&);
				void getSiteId(const Cosmos::Token&, int&, Cosmos::CapContext&);

				// List interfaces to see what is available, by resourceId name.
				void listITypes(const Cosmos::Token&, Cosmos::ArrayOfString&, int,int, Cosmos::CapContext&);
				void listIItems(const Cosmos::Token&, Cosmos::ArrayOfString&, int,int, Cosmos::CapContext&);
				void listSegms (const Cosmos::Token&, Cosmos::ArrayOfString&, int,int, Cosmos::CapContext&);
				void listRItems(const Cosmos::Token&, Cosmos::ArrayOfString&, int,int, Cosmos::CapContext&);
				void listSlots (const Cosmos::Token&, Cosmos::ArrayOfString&, int,int, Cosmos::CapContext&);
				void listSites (const Cosmos::Token&, Cosmos::ArrayOfString&, int,int, Cosmos::CapContext&);
				void listRNums (const Cosmos::Token&, Cosmos::ArrayOfInt&,    int,int, Cosmos::CapContext&);
				void listSlotNs(const Cosmos::Token&, Cosmos::ArrayOfInt&,    int,int, Cosmos::CapContext&);
				void listSiteNs(const Cosmos::Token&, Cosmos::ArrayOfInt&,    int,int, Cosmos::CapContext&);

				// For given resource, find other intersecting resources.
				void listItrsec(const Cosmos::Token&, Cosmos::ArrayOfString&, int,int, Cosmos::CapContext&);

				// size interfaces to see numItems available.
				void numITypes(const Cosmos::Token&, int&, Cosmos::CapContext&);
				void numIItems(const Cosmos::Token&, int&, Cosmos::CapContext&);
				void numSlots (const Cosmos::Token&, int&, Cosmos::CapContext&);
				void numSites (const Cosmos::Token&, int&, Cosmos::CapContext&);
				void numSegms (const Cosmos::Token&, int&, Cosmos::CapContext&);
				void numRItems(const Cosmos::Token&, int&, Cosmos::CapContext&);

			public:
				//----------------------------------------------------
				// All access is thru registered cap interface which is
				//  managed by our Factory which is only object with access.
				class Factory : public Cosmos::CapFactory {
				public:
					Factory(); // Only supported as singleton, exception otherwise.
					~Factory();

					const Cosmos::CapImpl::DriverDesc &getDescription() const;
					ResourceCap *driverTokenHandler (Cosmos::CapContext&, Cosmos::CapImpl::CallBack*);
					static const Core::Resource *find(Cosmos::CapContext&);
					static const Cosmos::CapRoute::Node *stuff(Cosmos::CapContext&, const Core::Resource&);

					void doInit(Cosmos::CapContext&);
					void doReset(Cosmos::CapContext&);

				private: // Disallow any copies.
					Factory(const Factory&);
					Factory &operator=(const Factory&);
				};

				const Resource &getRsrc();

			private: // Disallow copies of any kind.
				ResourceCap(const ResourceCap&);
				ResourceCap &operator=(const ResourceCap&);
			};

			//-----------------------------------------------------------------------
			// Resource iterator driver, subclassed for the various drivers.
			//  Only accessable via the ResourceCap object.
			class RsrcIterCap : public Cosmos::CapDriver {
				Cosmos::ManagedObjectPointer<TesterBusCap> _parentTBC;

				// The CAP interfaces:
				// Steps to next (if !atEnd()) and returns valid status.
				void incNext(const Cosmos::Token&, Cosmos::CapContext&);
				void incNext(const Cosmos::Token&, bool&, Cosmos::CapContext&);
				// Returns valid-status without movement.
				void isValid(const Cosmos::Token&, bool&, Cosmos::CapContext&);
				// Returns end-status without movement.
				void atEnd  (const Cosmos::Token&, bool&, Cosmos::CapContext&);

				// GetArea access to the various objects.

				// Returns the iterated Resource object. 
				//  A null resource is returned if the iter is atEnd.
				const Cosmos::CapRoute::Node *getResource(const Cosmos::Token&, Cosmos::CapContext&, Cosmos::CapContext&);
				const Cosmos::CapRoute::Node *getFirstRItem(const Cosmos::Token&, Cosmos::CapContext&, Cosmos::CapContext&);

				// Get value interfaces:
				//  Get object versions issue an exception if the resource is not focused to a individual item.
				const Cosmos::CapRoute::Node *getInstrument(const Cosmos::Token&, Cosmos::CapContext&, Cosmos::CapContext&);
				const Cosmos::CapRoute::Node *getITypeInfo (const Cosmos::Token&, Cosmos::CapContext&, Cosmos::CapContext&);
				const Cosmos::CapRoute::Node *getInstrInfo (const Cosmos::Token&, Cosmos::CapContext&, Cosmos::CapContext&);
				const Cosmos::CapRoute::Node *getRegBus    (const Cosmos::Token&, Cosmos::CapContext&, Cosmos::CapContext&);
				//  Get value versions return -1 if resource is not focused to a individual item.
				void getSlotId(const Cosmos::Token&, int&, Cosmos::CapContext&);
				void getSiteId(const Cosmos::Token&, int&, Cosmos::CapContext&);
				void getIterIndex(const Cosmos::Token&, int&, Cosmos::CapContext&);

				void getNumItems(const Cosmos::Token&, int&, Cosmos::CapContext&);
				void listItems(const Cosmos::Token&, Cosmos::ArrayOfString&, int,int, Cosmos::CapContext&);

				// Each iter type has a unique (within type) set of Id's.
				void getIterId (const Cosmos::Token&, int&, Cosmos::CapContext&);
				void getIterId (const Cosmos::Token&, std::string&, Cosmos::CapContext&);
				const Cosmos::CapRoute::Node *getIterId(const Cosmos::Token&, Cosmos::CapContext&, Cosmos::CapContext&);

			protected:
				RsrcIterCap(TesterBusCap&);
				virtual ~RsrcIterCap(); // Only deleted by base-class definition.

				// RsrcIterCap is sub-classed with the appropriate ResourceIter type.
				virtual Core::ResourceIter &getRItr() =0;

			public:
				//----------------------------------------------------
				// All access is thru registered cap interface which is
				//  managed by our Factory which is only object with access.
				class Factory : public Cosmos::CapFactory {
				public:
					Factory(); // Only supported as singleton, exception otherwise.
					~Factory();

					const Cosmos::CapImpl::DriverDesc &getDescription() const;
					RsrcIterCap *driverTokenHandler (Cosmos::CapContext&, Cosmos::CapImpl::CallBack*);
					static const Cosmos::CapRoute::Node *stuff(Cosmos::CapContext&, RsrcIterCap&);

					void doInit(Cosmos::CapContext&);
					void doReset(Cosmos::CapContext&);

				private: // Disallow any copies.
					Factory(const Factory&);
					Factory &operator=(const Factory&);
				};

			private: // Disallow copies of any kind.
				RsrcIterCap(const RsrcIterCap&);
				RsrcIterCap &operator=(const RsrcIterCap&);
			};

			//-----------------------------------------------------------------------
			// ResourceItem driver.
			//  Only accessable via the Resource and ResourceIter Cap objects.
			class RsrcItemCap : public Cosmos::CapDriver {
				const Core::ResourceItem *_rItem; // Always points to a valid item.
				virtual ~RsrcItemCap(); // Only deleted by base-class definition.

				RsrcItemCap(Cosmos::CapContext&, const Core::ResourceItem&);
				//----------------------------------------------------

				void setRsrcNum(const Cosmos::Token&, int, Cosmos::CapContext&, bool);

				// GetArea access to the various objects.
				const Cosmos::CapRoute::Node *getResource  (const Cosmos::Token&, Cosmos::CapContext&, Cosmos::CapContext&);
				const Cosmos::CapRoute::Node *getInstrument(const Cosmos::Token&, Cosmos::CapContext&, Cosmos::CapContext&);
				const Cosmos::CapRoute::Node *getITypeInfo (const Cosmos::Token&, Cosmos::CapContext&, Cosmos::CapContext&);
				const Cosmos::CapRoute::Node *getInstrInfo (const Cosmos::Token&, Cosmos::CapContext&, Cosmos::CapContext&);
				const Cosmos::CapRoute::Node *getRegBus    (const Cosmos::Token&, Cosmos::CapContext&, Cosmos::CapContext&);
				void getSlotId   (const Cosmos::Token&, int&, Cosmos::CapContext&);
				void getSiteId   (const Cosmos::Token&, int&, Cosmos::CapContext&);
				void getTypeId   (const Cosmos::Token&, int&, Cosmos::CapContext&);
				void getIItemId  (const Cosmos::Token&, int&, Cosmos::CapContext&);
				void getRsrcNum  (const Cosmos::Token&, int&, Cosmos::CapContext&);
				void getInstRelId(const Cosmos::Token&, int&, Cosmos::CapContext&);
				void getName     (const Cosmos::Token&, std::string&, Cosmos::CapContext&);
				void getPogoName (const Cosmos::Token&, std::string&, Cosmos::CapContext&);

			public:
				//----------------------------------------------------
				// All access is thru registered cap interface which is
				//  managed by our Factory which is only object with access.
				class Factory : public Cosmos::CapFactory {
				public:
					Factory(); // Only supported as singleton, exception otherwise.
					~Factory();

					const Cosmos::CapImpl::DriverDesc &getDescription() const;
					RsrcItemCap *driverTokenHandler (Cosmos::CapContext&, Cosmos::CapImpl::CallBack*);
					static const Cosmos::CapRoute::Node *stuff(Cosmos::CapContext&, const Core::ResourceItem&);

					void doInit(Cosmos::CapContext&);
					void doReset(Cosmos::CapContext&);

				private: // Disallow any copies.
					Factory(const Factory&);
					Factory &operator=(const Factory&);
				};

			private: // Disallow copies of any kind.
				RsrcItemCap(const RsrcItemCap&);
				RsrcItemCap &operator=(const RsrcItemCap&);
			};

			//-----------------------------------------------------------------------
			//-----------------------------------------------------------------------
			// ResourceCreator driver.
			//  Operates within the Resource area.
			class RsrcCreatCap : public Cosmos::CapDriver {
				Cosmos::BitMask _bitmask; // Build up mask for the resources.

				virtual ~RsrcCreatCap(); // Only deleted by base-class definition.

				RsrcCreatCap();
				//----------------------------------------------------

				void selectNames(const Cosmos::Token&, const Cosmos::ConstArrayOfString&, int,int, Cosmos::CapContext&, bool);
				void selectItems(const Cosmos::Token&, const Cosmos::ConstArrayOfInt&, int,int, Cosmos::CapContext&, bool);
				void selectMask (const Cosmos::Token&, const std::string&, Cosmos::CapContext&, bool);
				void shiftMask  (const Cosmos::Token&, int,                Cosmos::CapContext&, bool);
				void createRsrc (const Cosmos::Token&, const std::string&, Cosmos::CapContext&, bool);

			public:
				//----------------------------------------------------
				// All access is thru registered cap interface which is
				//  managed by our Factory which is only object with access.
				class Factory : public Cosmos::CapFactory {
				public:
					Factory(); // Only supported as singleton, exception otherwise.
					~Factory();

					const Cosmos::CapImpl::DriverDesc &getDescription() const;
					RsrcCreatCap *driverTokenHandler (Cosmos::CapContext&, Cosmos::CapImpl::CallBack*);

					void doInit(Cosmos::CapContext&);
					void doReset(Cosmos::CapContext&);

				private: // Disallow any copies.
					Factory(const Factory&);
					Factory &operator=(const Factory&);
				};

			private: // Disallow copies of any kind.
				RsrcCreatCap(const RsrcCreatCap&);
				RsrcCreatCap &operator=(const RsrcCreatCap&);
			};

			//-----------------------------------------------------------------------
		}}
	}
}
#endif //_CORE_TESTERBUS_CAP_RESOURCE_H_
