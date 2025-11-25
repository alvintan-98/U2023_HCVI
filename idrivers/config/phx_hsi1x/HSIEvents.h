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
 *  HSI events interface.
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
namespace PHX_HSI2x {

		// A HSIEvent is associated with exactly 1 segment
		class HSIEvent : public Core::EventMessage::Action {
		protected:
			Phoenix::CpiEventLink &_instrLink;
			Phoenix::ImaEvent &_parMsg;
			bool _actNGen;
			int _segNum;
			Core::RegisterBus &_actionBus;
		public:
			HSIEvent(const Core::Resource&, bool isActor,
				const Core::EventMessage::Intent&, 
				Phoenix::ImaEvent&, Phoenix::CpiEventLink&,
				int segNum);
			virtual ~HSIEvent();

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
			HSIEvent(const HSIEvent&);
			HSIEvent &operator=(const HSIEvent&);
		};

		class HSIPatCtl : public HSIEvent {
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
			virtual ~HSIPatCtl();
		public:
			HSIPatCtl(const Cosmos::TokenCode&, bool, const Core::Resource&,
					   const Core::EventMessage::Intent&, Phoenix::ImaEvent&, Phoenix::CpiEventLink&, int segNum);
		private: // Disallow copies of any kind.
			HSIPatCtl(const HSIPatCtl&);
			HSIPatCtl &operator=(const HSIPatCtl&);
		};

		class HSIPatStart : public HSIPatCtl {
			Core::HwStatus::ItemPtr patBusy;

			virtual void re_arm(Core::HWContext&);
			bool needsCpuAction() const { return true; }
			void doCpuPostAction(Core::HWContext&);
			virtual ~HSIPatStart();
		public:
			HSIPatStart(const Cosmos::TokenCode&, bool, const Core::Resource&, 
						 const Core::EventMessage::Intent&, Phoenix::ImaEvent&, Phoenix::CpiEventLink&, int segNum);
		private: // Disallow copies of any kind.
			HSIPatStart(const HSIPatStart&);
			HSIPatStart &operator=(const HSIPatStart&);
		};

		//  MSync object exist to perform the PreAction / PostAction 
		//    (for selected resources) with system MSync command.
		class HSIMoonSync : public HSIEvent {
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
			~HSIMoonSync();
		public:
			HSIMoonSync(const Cosmos::TokenCode&, bool, const Core::Resource&,
						const Core::EventMessage::Intent&, Phoenix::ImaEvent&, 
						Phoenix::CpiEventLink&, int);
		private: // Disallow copies of any kind.
			HSIMoonSync(const HSIMoonSync&);
			HSIMoonSync &operator=(const HSIMoonSync&);
		};

		class HSIPatBusy : public HSIEvent {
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
			virtual ~HSIPatBusy();
		public:
			HSIPatBusy(bool, const Core::Resource&, const Core::EventMessage::Intent&, 
					   Phoenix::ImaEvent&, Phoenix::CpiEventLink&, int segNum);
		private: // Disallow copies of any kind.
			HSIPatBusy(const HSIPatBusy&);
			HSIPatBusy &operator=(const HSIPatBusy&);
		};

		class HSIUserEv : public HSIEvent {
			const int _usrId;
			int _allocId;
			int _lnkEv;
			int neededType() const { return Phoenix::ImaEvent::EOpEvent; }
			bool validMode() const { return true; } // Can be either actor/generator.
			void setup(Core::HWContext&); // Setup HW for execution: folder->register()
			void release(Core::HWContext&);
			void describeMapping(std::ostream&) const;
			int getHwId() const;
			~HSIUserEv();
		public:
			HSIUserEv(const Cosmos::TokenCode&, bool, const Core::Resource&,
					  const Core::EventMessage::Intent&, Phoenix::ImaEvent&, Phoenix::CpiEventLink&, int segNum);
		private: // Disallow copies of any kind.
			HSIUserEv(const HSIUserEv&);
			HSIUserEv &operator=(const HSIUserEv&);
		};



}; // end namespace PHX_HSI
}; // end namespace LTXC
