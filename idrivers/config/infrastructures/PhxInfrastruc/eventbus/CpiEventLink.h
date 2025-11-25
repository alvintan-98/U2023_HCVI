#pragma once
/*************************************************************************\
* (c) Copyright 2002-2012 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Credence.  All use, disclosure, and/or       *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/
/*! @file
 *
 *  CPI EventLink interface 
 *   CpiEventLink provides the basic link control used by all CPI versions.
 *    CPI specific specializations are in the associated CPI modules.
 * 
*/
#include "testerbus/eventbus/EventLink.h"
namespace LTXC
{
	namespace Phoenix {
		class CpiRegBus;
        class ImaEvent;
        class InstrumentPciFabric;
		class CpiEventLink : public Core::EventLink {
			mutable Cosmos::Mutex   _allocMutex; // Lock for allocation table.
			// Typical Act  /  Gen   allocation tbl layout.
			//   Bits  0- 7    8-15 == eventLink assignment.
			//   Bits 16-19   20-23 == Seg1 DSeq assignment.
			//   ...
			//  Bits 16-N defined by instrManageMask at configuration time
			Cosmos::BitMask _instrManageMask;
			Cosmos::BitMask _allocTbl;

			const Core::ResourceId *_evsRId;
			int _linkId;

			Core::RegisterBus &_rBus0;
			Core::RegisterBus &_rBus1;
			Core::RegisterBus &_rBus2;
			Core::RegisterBus &_rBus3;
			Core::RegisterBus &_rBus4;

			InstrumentPciFabric &_instrPci;

		protected:
			virtual void _segDefault(Core::HWContext&, Core::RegisterBus&);
            virtual bool _downStreamSegAlign(Core::HWContext&, int segId, std::ostream *str) { return false; }

		public:
			CpiEventLink(const Core::InstrumentInfo&, InstrumentPciFabric &,
			             Core::RegisterBus &s0, Core::RegisterBus &s1,
			             Core::RegisterBus &s2=Core::RegisterBus::getNullBus(),
			             Core::RegisterBus &s3=Core::RegisterBus::getNullBus(),
			             Core::RegisterBus &s4=Core::RegisterBus::getNullBus());
			virtual ~CpiEventLink();

            InstrumentPciFabric &getPciFabric() const;
            int      imaSlot() const;
            int        imaId() const;
            bool isMasterIma() const;

			Core::RegisterBus &getRegisterBus(int segId) const;  
			const Core::ResourceId &evsRsrcId() const; // The EVS link ResourceItem
			int evLinkId() const; // The EvsEventHandler link ID.

			void setEvsRsrcId(const Core::ResourceId&);	// Assigned by ThctlImaFabric.
			void setEvLinkId(int); // Assigned by EvsEventHandler.

			virtual void defaultSetup(Core::HWContext&) =0;

			virtual void disableLink(Core::HWContext&);

			// All methods:  Run in sequence: 1 start, waitfordone, checkforErr; 2 .. 6
			//   bool:  ostr:
			//   true   null = start.         Return true if wait needed.
			//   false  null = wait.          Return true if not done, re-wait.
			//   false  ptr  = check&cleanup. Return true if failed, detail in ostr.
			virtual bool syncClocks (Core::HWContext&, bool, std::ostream*); // 1 SyncClocks
			virtual bool eyeCenterRx(Core::HWContext&, bool, std::ostream*); // 2 Center Data/Clk Evs->slotRx
			virtual bool eyeCenterTx(Core::HWContext&, bool, std::ostream*); // 3 Center Data/Clk slotTx->Evs
			virtual bool dataAlignRx(Core::HWContext&, bool, std::ostream*); // 4 Data boundary align, check.
			virtual bool localAlign (Core::HWContext&, bool, std::ostream*); // 5 Local segment align, (if any)
			virtual unsigned int captureTickRTC(Core::HWContext&);
			
			//---------------------------------------------------------
			// Event link management interface.
			// Configuration definition support.
			void addManagedEventIds(const Cosmos::BitMask&); // Overlap issues exception.

			// Runtime allocation, mutex locked access.
			void clearAllocations();

            //---------------------------------------------------------------------
            // ** For boards with Instancing support, Allocation counter needs to be used rather than this interface.
			int allocateEv(bool actNgen); // Get next available 0-7 actor, 8-15 generation, -1 == nothing.
			void releaseEv(int); // Release link event#, actor/generator.

            //- For instruments that support instancing across segments.
            class AllocationCounter { 
                CpiEventLink &_parent;
                const int _limit;
                // Counts how many event lines are available for each instance.
                // 1 instance using whole instrument= 8 events,  Otherwise:
                // 2 segment instrument: 1 seg in instance == 4 events per instance.
                // 3 segment instrument: 1 seg in instance == 2 events per instance
                //                       2 seg in instance == 6 events per instance. 
                // 4 segment instrument: 1 seg in instance == 2 events per instance
                //                       2 seg in instance == 4 events per instance
                //                       3 seg in instance == 6 events per instance
                int _actCount; // Counter for Actor     (to instrument)
                int _genCount; // Counter for Generator (from instrument)
            public:
                AllocationCounter(CpiEventLink&, int lim);
                virtual ~AllocationCounter();
                int      limit() const { return _limit; }
                int  count(bool isAct) const;
                int allocateEv(bool actNgen); // Get next available 0-7 actor, 8-15 generation, -1 == nothing available.
                void releaseEv(int);          // Release link event#, actor/generator.
                void _clear(); // Reset count to 0, called within lock.
                AllocationCounter(const AllocationCounter&) = delete; // No copies
                AllocationCounter &operator=(const AllocationCounter&) = delete; // No assignment
            };
            // For instrument supporting instancing, this AllocationCounter needs to be attached to EventMessage::Action object.
            // Without instancing enabled, one object is utlized for all segments on Instrument with 8 lines available.
            AllocationCounter &getEvCounter(Phoenix::ImaEvent&, int segNum);
		private:
            int _activeSegments;
            AllocationCounter *_segEvCounter[4];
		public:
            //--------------------------------------------------------------------------
            
			// Instrument specific usage.  Must exist in InstrSpecificAllocMask or error condition.
			int  allocateId(const Cosmos::BitMask&, bool from_top=false); // Returns next available or -1. search up or down
			bool registerId(int); // Assigns specific bit.  Returns true if available, false if used.
			void  releaseId(int); // Releases ID. 
			bool idAllocated(int) const;

			void displayConfig(std::ostream&, const std::string&) const;
			//---------------------------------------------------------

			CpiEventLink(const CpiEventLink&) = delete; // No copies
			CpiEventLink &operator=(const CpiEventLink&) = delete; // No assignment.
		};
		typedef std::vector<CpiEventLink*> CpiEvLinkTable;
	}
}
