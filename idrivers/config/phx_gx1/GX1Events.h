#pragma once
/*************************************************************************\
* (c) Copyright 2013-2013 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
/*! @file
 *
 *  GX1 events interface.
 * 
*/
/*
 * History:
 *   20130812 Lew Mullen
 *     Originally copied from ../phx_dd1096/DPinEvents.h@@/main/UTL_integration/2
 *     Removed everything except pattern control.
*/
#include "core/testerbus/eventbus/EventLink.h"
#include "core/testerbus/hwaccess/HWContext.h"
#include "core/testerbus/hwaccess/HwStatus.h"
#include "config/infrastructures/PhxInfrastruc/eventbus/CPIqEvents.h"
#include "config/infrastructures/PhxInfrastruc/eventbus/ImaEvent.h"

#include <vector>                                               // for std::vector

namespace LTXC {
namespace PHX_GX1 {

		// A GX1Event is associated with exactly 1 segment
		class GX1Event : public Core::EventMessage::Action {
		protected:
			Phoenix::CpiEventLink &_instrLink;
			Phoenix::ImaEvent &_parMsg;
			bool _actNGen;
			int _segNum;
			Core::RegisterBus &_actionBus;
			Phoenix::CpiEventLink::AllocationCounter &_allocCount;
		public:
			GX1Event(const Core::Resource&, bool isActor,
				const Core::EventMessage::Intent&, 
				Phoenix::ImaEvent&, Phoenix::CpiEventLink&,
				int segNum);
			virtual ~GX1Event();

			const Core::EventMessage &getMessage() const { return _parMsg; }

			//-------------------------------------------------
			virtual int neededType() const = 0;
			virtual bool validMode() const = 0;
			// Allocation performed after all actions are instanciated.
			void configure();   // Configure / compute any needed info.
			// Validation performed after all actions are allocated.
			bool validate(std::ostream &errDetail); // Validate allocation.
			//-------------------------------------------------
			// HW execution
			virtual void    setup(Core::HWContext&); // Setup HW for execution: folder->register()
			virtual void   re_arm(Core::HWContext&); // Nothing for reArm.
			virtual void  release(Core::HWContext&); // Release slotId.

			// Register the EventCapabilities to the link.
			static void registerToLink(Phoenix::CpiEventLink&);

		private: // Disallow copies of any kind.
			GX1Event(const GX1Event&);
			GX1Event &operator=(const GX1Event&);
		};

		class GX1PatCtl : public GX1Event {
		protected:
			const int _evId;
			int _trigDly;
			int _allocId;
			int _lnkEv;
			double getTrigDlyLsb() const; // LSB = 10ns based on clockRef50.
			int neededType() const;
			bool validMode() const { return _actNGen; } // Must be actor type.
			void configure();   // Configure / compute any needed info.
			bool validate(std::ostream &errDetail); // Validate allocation.
			virtual void setup(Core::HWContext&); // Setup HW for execution: folder->register()
			virtual void release(Core::HWContext&);
			void describeMapping(std::ostream&) const;
			int getHwId() const;
			virtual ~GX1PatCtl();
		public:
			GX1PatCtl(const Cosmos::TokenCode&, bool, const Core::Resource&,
					   const Core::EventMessage::Intent&, Phoenix::ImaEvent&, Phoenix::CpiEventLink&, int segNum);
		private: // Disallow copies of any kind.
			GX1PatCtl(const GX1PatCtl&);
			GX1PatCtl &operator=(const GX1PatCtl&);
		};

		class GX1PatStart : public GX1PatCtl {
			Core::HwStatus::ItemPtr patBusy;

			virtual void re_arm(Core::HWContext&);
			bool needsCpuAction() const { return true; }
			void doCpuPostAction(Core::HWContext&);
			virtual ~GX1PatStart();
		public:
			GX1PatStart(const Cosmos::TokenCode&, bool, const Core::Resource&, 
						 const Core::EventMessage::Intent&, Phoenix::ImaEvent&, Phoenix::CpiEventLink&, int segNum);
		private: // Disallow copies of any kind.
			GX1PatStart(const GX1PatStart&);
			GX1PatStart &operator=(const GX1PatStart&);
		};

		//  MSync object exist to perform the PreAction / PostAction 
		//    (for selected resources) with system MSync command.
		class GX1MoonSync : public GX1Event {
			int _tcode; // Msync type.
		    int neededType() const { return Phoenix::ImaEvent::EOpCpuMSync; } // Cpu MSync 
			bool validMode() const { return _actNGen; } // Must be actor type.
			void configure();   // Configure / compute any needed info.
			bool validate(std::ostream &errDetail); // Validate allocation.
			void setup(Core::HWContext&); // Setup HW for execution: folder->register()
			bool needsCpuAction() const { return true; }
			void doCpuPreAction(Core::HWContext&);
			void doCpuPostAction(Core::HWContext&);
			int  getHwId() const; // Non allocated event, no HW resources required.
			void describeMapping(std::ostream&) const;
			~GX1MoonSync();
		public:
			GX1MoonSync(const Cosmos::TokenCode&, bool, const Core::Resource&,
						const Core::EventMessage::Intent&, Phoenix::ImaEvent&, 
						Phoenix::CpiEventLink&, int);
		private: // Disallow copies of any kind.
			GX1MoonSync(const GX1MoonSync&);
			GX1MoonSync &operator=(const GX1MoonSync&);
		};
		
		class GX1PatBusy : public GX1Event {
			class PBusy : public Core::HwStatus::Item {
				Phoenix::CpiEventLink &_instrLink;
				Core::HwStatus::ItemPtr patBusy;
				int _segNum;

				mutable bool _active;
				~PBusy(); // Only deletable by baseclass destroy method.
			public:
				PBusy(const Core::Resource &, Phoenix::CpiEventLink&, int segNum);
				void arm(Core::HWContext&);
				Core::HwStatus::Condition activeState() const;
				bool isSet() const;
				bool operator==(const Item&) const;
			private: // Disallow copies of any kind.
				PBusy(const PBusy&);
				PBusy &operator=(const PBusy&);
			};
			Cosmos::ManagedObjectPointer<PBusy> _busy;
			int neededType() const { return Phoenix::ImaEvent::EOpCpuPoll; } // Cpu manually polled.
			bool validMode() const { return !_actNGen; } // Must be generator type.
			virtual void re_arm(Core::HWContext&);
			bool needsCpuPoll() const { return true; }
			Core::HwStatus::Event getCpuStatus();
			void describeMapping(std::ostream&) const;
			int getHwId() const;
			virtual ~GX1PatBusy();
		public:
			GX1PatBusy(bool, const Core::Resource&, const Core::EventMessage::Intent&, 
					   Phoenix::ImaEvent&, Phoenix::CpiEventLink&, int segNum);
		private: // Disallow copies of any kind.
			GX1PatBusy(const GX1PatBusy&);
			GX1PatBusy &operator=(const GX1PatBusy&);
		};

		class GX1PatFail : public GX1Event { // All interfaces accessed from baseclass.
			const int _fcode;
			int _allocId;
			int neededType() const { return Phoenix::ImaEvent::EOpFail; }
			bool validMode() const { return true; } // Can be either actor/generator.
			virtual void setup(Core::HWContext&);
			virtual void release(Core::HWContext&);
			void describeMapping(std::ostream&) const;
			int getHwId() const;
			virtual ~GX1PatFail();
		public:
			GX1PatFail(const Cosmos::TokenCode&, bool, const Core::Resource&,
						const Core::EventMessage::Intent&, Phoenix::ImaEvent&, Phoenix::CpiEventLink&, int segNum);
		private: // Disallow copies of any kind.
			GX1PatFail(const GX1PatFail&);
			GX1PatFail &operator=(const GX1PatFail&);
		};

		class GX1UserEv : public GX1Event {
			const int _usrId;
			int _allocId;
			int _lnkEv;
			int neededType() const { return Phoenix::ImaEvent::EOpEvent; }
			bool validMode() const { return true; } // Can be either actor/generator.
			void setup(Core::HWContext&); // Setup HW for execution: folder->register()
			void release(Core::HWContext&);
			void describeMapping(std::ostream&) const;
			int getHwId() const;
			~GX1UserEv();
		public:
			GX1UserEv(const Cosmos::TokenCode&, bool, const Core::Resource&,
					  const Core::EventMessage::Intent&, Phoenix::ImaEvent&, Phoenix::CpiEventLink&, int segNum);
		private: // Disallow copies of any kind.
			GX1UserEv(const GX1UserEv&);
			GX1UserEv &operator=(const GX1UserEv&);
			void createErrDetails(std::stringstream& detail);
		};

		class GX1PatFrame : public GX1Event { // All interfaces accessed from baseclass.
			int _shrId;
			int _fcode; // function code (0x11 for Frame, 0x12 for USeqFrame)
			int neededType() const { return Phoenix::ImaEvent::EOpFrame; }
			bool validMode() const { return !_actNGen;; } // Must be generator type.
			virtual void setup(Core::HWContext&);
			virtual void setupFinalize(Core::HWContext&);
			virtual void release(Core::HWContext&);
			void describeMapping(std::ostream&) const;
			int getHwId() const;
			virtual ~GX1PatFrame();
		public:
			GX1PatFrame(bool, const Core::Resource&, const Core::EventMessage::Intent&, Phoenix::ImaEvent&, Phoenix::CpiEventLink&, int segNum, int fCode);
		private: // Disallow copies of any kind.
			GX1PatFrame(const GX1PatFrame&);
			GX1PatFrame &operator=(const GX1PatFrame&);
		};

}; // end namespace PHX_GX1
}; // end namespace LTXC
