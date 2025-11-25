#pragma once
/*************************************************************************\
* (c) Copyright 2013-2014 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Credence.  All use, disclosure, and/or       *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/
/*! @file
 *
 *  MP1 events interface.
 *
*/
#include "config/infrastructures/PhxInfrastruc/eventbus/CPInEvents.h"

namespace LTXC
{
	namespace Phoenix {

		class MP1Events : public CPInEvents {
			bool _segAlign(Core::HWContext&, int, std::ostream*);
		public:
			MP1Events(const Core::InstrumentInfo&, InstrumentPciFabric &, Core::RegisterBus&, Core::RegisterBus&, Core::RegisterBus&);
			~MP1Events();

		private: // Disallow copies of any kind.
			MP1Events(const MP1Events&);
			MP1Events &operator=(const MP1Events&);
		};

		class MP1Event : public Core::EventMessage::Action {
		protected:
			CpiEventLink &_instrLink;
			ImaEvent &_parMsg;
			bool _actNGen;
		public:
			MP1Event(const Core::Resource&, bool,
					  const Core::EventMessage::Intent&,
					  ImaEvent&, CpiEventLink&);
			virtual ~MP1Event();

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
			void    setup(Core::HWContext&); // Setup HW for execution: folder->register()
			void   re_arm(Core::HWContext&); // Nothing for reArm.
			void  release(Core::HWContext&); // Release slotId.

			// Register the EventCapabilities to the link.
			static void registerToLink(CpiEventLink&);

		private: // Disallow copies of any kind.
			MP1Event(const MP1Event&);
			MP1Event &operator=(const MP1Event&);
		};

		class MP1PatCtl : public MP1Event {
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
			void setup(Core::HWContext&); // Setup HW for execution: folder->register()
			void release(Core::HWContext&);
			void describeMapping(std::ostream&) const;
			int getHwId() const;
			virtual ~MP1PatCtl();
		public:
			MP1PatCtl(const Cosmos::TokenCode&, bool, const Core::Resource&,
					   const Core::EventMessage::Intent&, ImaEvent&, CpiEventLink&);
		private: // Disallow copies of any kind.
			MP1PatCtl(const MP1PatCtl&);
			MP1PatCtl &operator=(const MP1PatCtl&);
		};

		class MP1PatStart : public MP1PatCtl {
			Core::HwStatus::ItemPtr patBusy;

			void re_arm(Core::HWContext&);
			bool needsCpuAction() const { return true; }
			void doCpuPostAction(Core::HWContext&);
			~MP1PatStart();
		public:
			MP1PatStart(const Cosmos::TokenCode&, bool, const Core::Resource&,
						 const Core::EventMessage::Intent&, ImaEvent&, CpiEventLink&);
		private: // Disallow copies of any kind.
			MP1PatStart(const MP1PatStart&);
			MP1PatStart &operator=(const MP1PatStart&);
		};

		//  MSync object exist to perform the PreAction / PostAction 
		//    (for selected resources) with system MSync command.
		class MP1MoonSync : public MP1Event {
			int _tcode; // Msync type.
			int neededType() const { return ImaEvent::EOpCpuMSync; } // Cpu MSync 
			bool validMode() const { return _actNGen; } // Must be actor type.
			void configure();   // Configure / compute any needed info.
			bool validate(std::ostream &errDetail); // Validate allocation.
			void setup(Core::HWContext&); // Setup HW for execution: folder->register()
			bool needsCpuAction() const { return true; }
			void doCpuPreAction(Core::HWContext&);
			void doCpuPostAction(Core::HWContext&);
			int  getHwId() const; // Non allocated event, no HW resources required.
			void describeMapping(std::ostream&) const;
			~MP1MoonSync();
		public:
			MP1MoonSync(const Cosmos::TokenCode&, bool, const Core::Resource&,
						 const Core::EventMessage::Intent&, ImaEvent&, CpiEventLink&);
		private: // Disallow copies of any kind.
			MP1MoonSync(const MP1MoonSync&);
			MP1MoonSync &operator=(const MP1MoonSync&);
		};

		// Discuss with Tim Alton to make sure MP1PatBusy works efficiently.
		class MP1PatBusy : public MP1Event {
			class PBusy : public Core::HwStatus::Item {
				Phoenix::CpiEventLink &_instrLink;
				Core::HwStatus::ItemPtr patBusy;

				mutable bool _active;
				~PBusy(); // Only deletable by baseclass destroy method.
			public:
				PBusy(Phoenix::CpiEventLink&);
				void arm(Core::HWContext&);
				Core::HwStatus::Condition activeState() const;
				bool isSet() const;
				bool operator==(const Item&) const;
			private: // Disallow copies of any kind.
				PBusy(const PBusy&);
				PBusy &operator=(const PBusy&);
			};
			Cosmos::ManagedObjectPointer<PBusy> _busy;
			int neededType() const { return ImaEvent::EOpCpuPoll; } // Cpu manually polled.
			bool validMode() const { return !_actNGen; } // Must be generator type.
			void re_arm(Core::HWContext&);
			bool needsCpuPoll() const { return true; }
			Core::HwStatus::Event getCpuStatus();
			void describeMapping(std::ostream&) const;
			int getHwId() const;
			~MP1PatBusy();
		public:
			MP1PatBusy(bool, const Core::Resource&, const Core::EventMessage::Intent&, ImaEvent&, CpiEventLink&);
		private: // Disallow copies of any kind.
			MP1PatBusy(const MP1PatBusy&);
			MP1PatBusy &operator=(const MP1PatBusy&);
		};

		class MP1PatFail : public MP1Event { // All interfaces accessed from baseclass.
			const int _fcode;
			int _allocId;
			int neededType() const { return ImaEvent::EOpFail; }
			bool validMode() const { return true; } // Can be either actor/generator.
			void setup(Core::HWContext&);
			void release(Core::HWContext&);
			void describeMapping(std::ostream&) const;
			int getHwId() const;
			~MP1PatFail();
		public:
			MP1PatFail(const Cosmos::TokenCode&, bool, const Core::Resource&,
						const Core::EventMessage::Intent&, ImaEvent&, CpiEventLink&);
		private: // Disallow copies of any kind.
			MP1PatFail(const MP1PatFail&);
			MP1PatFail &operator=(const MP1PatFail&);
		};

		class MP1UserEv : public MP1Event {
			const int _usrId;
			int _allocId;
			int _lnkEv;
			int neededType() const { return ImaEvent::EOpEvent; }
			bool validMode() const { return true; } // Can be either actor/generator.
			void setup(Core::HWContext&); // Setup HW for execution: folder->register()
			void release(Core::HWContext&);
			void describeMapping(std::ostream&) const;
			int getHwId() const;
			~MP1UserEv();
		public:
			MP1UserEv(const Cosmos::TokenCode&, bool, const Core::Resource&,
					   const Core::EventMessage::Intent&, ImaEvent&, CpiEventLink&);
		private: // Disallow copies of any kind.
			MP1UserEv(const MP1UserEv&);
			MP1UserEv &operator=(const MP1UserEv&);
		};

                class MP1PatFrame : public MP1Event { // All interfaces accessed from baseclass.
                        int neededType() const { return Phoenix::ImaEvent::EOpFrame; }
                        bool validMode() const { return !_actNGen;; } // Must be generator type.
                        virtual void setup(Core::HWContext&);
                        virtual void release(Core::HWContext&);
                        void describeMapping(std::ostream&) const;
                        int getHwId() const;
                        virtual ~MP1PatFrame();
                public:
                        MP1PatFrame(bool, const Core::Resource&, const Core::EventMessage::Intent&, Phoenix::ImaEvent&, Phoenix::CpiEventLink&);
                private: // Disallow copies of any kind.
                        MP1PatFrame(const MP1PatFrame&);
                        MP1PatFrame &operator=(const MP1PatFrame&);
                };

	}
}
