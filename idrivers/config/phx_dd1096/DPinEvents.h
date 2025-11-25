#ifndef _PHOENIX_DPIN_EVENT_ACTION_H_
#define _PHOENIX_DPIN_EVENT_ACTION_H_
/*************************************************************************\    
* (c) Copyright 2010-2011 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
/*! @file
 *
 *  **** Temporary setup.  Dpin events should be defined on the
 *    actual DPin96 board module and translated by the CPId adapter.
 *    At this point, this object will move to the dmd_dd1096 directory.
 * 
*/
#include "config/infrastructures/PhxInfrastruc/eventbus/ImaEvent.h"

namespace LTXC
{
	namespace Phoenix {

		class DPinEvent : public Core::EventMessage::Action {
		protected:
			CpiEventLink &_instrLink;
			ImaEvent &_parMsg;
			bool _actNGen;
		public:
			DPinEvent(const Core::Resource&, bool, 
					  const Core::EventMessage::Intent&, 
					  ImaEvent&, CpiEventLink&);
			virtual ~DPinEvent();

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

			// Register the DPin EventCapabilities to the link.
			static void registerToLink(CpiEventLink&);

		private: // Disallow copies of any kind.
			DPinEvent(const DPinEvent&);
			DPinEvent &operator=(const DPinEvent&);
		};

		class DPinPatCtl : public DPinEvent {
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
			virtual ~DPinPatCtl();
		public:
			DPinPatCtl(const Cosmos::TokenCode&, bool, const Core::Resource&, 
					   const Core::EventMessage::Intent&, ImaEvent&, CpiEventLink&);
		private: // Disallow copies of any kind.
			DPinPatCtl(const DPinPatCtl&);
			DPinPatCtl &operator=(const DPinPatCtl&);
		};

		class DPinPatStart : public DPinPatCtl {
			Core::HwStatus::ItemPtr _omni0Busy;
			Core::HwStatus::ItemPtr _omni1Busy;
			void re_arm(Core::HWContext&);
			bool needsCpuAction() const { return true; }
			void doCpuPostAction(Core::HWContext&);
			~DPinPatStart();
		public:
			DPinPatStart(const Cosmos::TokenCode&, bool, const Core::Resource&, 
						 const Core::EventMessage::Intent&, ImaEvent&, CpiEventLink&);
		private: // Disallow copies of any kind.
			DPinPatStart(const DPinPatStart&);
			DPinPatStart &operator=(const DPinPatStart&);
		};

		//  MSync object exist to perform the PreAction / PostAction 
		//    (for selected resources) with system MSync command.
		class DPinMoonSync : public DPinEvent {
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
			~DPinMoonSync();
		public:
			DPinMoonSync(const Cosmos::TokenCode&, bool, const Core::Resource&,
						 const Core::EventMessage::Intent&, ImaEvent&, CpiEventLink&);
		private: // Disallow copies of any kind.
			DPinMoonSync(const DPinMoonSync&);
			DPinMoonSync &operator=(const DPinMoonSync&);
		};

		class DPinPatBusy : public DPinEvent {
			class PBusy : public Core::HwStatus::Item {
				Phoenix::CpiEventLink &_instrLink;
				Core::HwStatus::ItemPtr _omni0Busy;
				Core::HwStatus::ItemPtr _omni1Busy;
				mutable bool _active;
				~PBusy(); // Only deletable by baseclass destroy method.
			public:
				PBusy(const Core::Resource&, Phoenix::CpiEventLink&);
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
			~DPinPatBusy();
		public:
			DPinPatBusy(bool, const Core::Resource&, const Core::EventMessage::Intent&, ImaEvent&, CpiEventLink&);
		private: // Disallow copies of any kind.
			DPinPatBusy(const DPinPatBusy&);
			DPinPatBusy &operator=(const DPinPatBusy&);
		};

		class DPinPatFail : public DPinEvent { // All interfaces accessed from baseclass.
			const int _fcode;
			int _allocId;
			int neededType() const { return ImaEvent::EOpFail; }
			bool validMode() const { return true; } // Can be either actor/generator.
			void setup(Core::HWContext&);
			void release(Core::HWContext&);
			void describeMapping(std::ostream&) const;
			int getHwId() const;
			~DPinPatFail();
		public:
			DPinPatFail(const Cosmos::TokenCode&, bool, const Core::Resource&,
						const Core::EventMessage::Intent&, ImaEvent&, CpiEventLink&);
		private: // Disallow copies of any kind.
			DPinPatFail(const DPinPatFail&);
			DPinPatFail &operator=(const DPinPatFail&);
		};

		class DPinUserEv : public DPinEvent {
			const int _usrId;
			int _allocId;
			int _lnkEv;
			int neededType() const { return ImaEvent::EOpEvent; }
			bool validMode() const;
			void setup(Core::HWContext&); // Setup HW for execution: folder->register()
			void release(Core::HWContext&);
			void describeMapping(std::ostream&) const;
			int getHwId() const;
			~DPinUserEv();
		public:
			DPinUserEv(const Cosmos::TokenCode&, bool, const Core::Resource&, 
					   const Core::EventMessage::Intent&, ImaEvent&, CpiEventLink&);
		private: // Disallow copies of any kind.
			DPinUserEv(const DPinUserEv&);
			DPinUserEv &operator=(const DPinUserEv&);
		};

                class DPinPatFrame : public DPinEvent { // All interfaces accessed from baseclass.
                        int neededType() const { return Phoenix::ImaEvent::EOpFrame; }
                        bool validMode() const { return !_actNGen;; } // Must be generator type.
                        virtual void setup(Core::HWContext&);
                        virtual void release(Core::HWContext&);
                        void describeMapping(std::ostream&) const;
                        int getHwId() const;
                        virtual ~DPinPatFrame();
                public:
                        DPinPatFrame(bool, const Core::Resource&, const Core::EventMessage::Intent&, Phoenix::ImaEvent&, Phoenix::CpiEventLink&);
                private: // Disallow copies of any kind.
                        DPinPatFrame(const DPinPatFrame&);
                        DPinPatFrame &operator=(const DPinPatFrame&);
                };
	}
}
#endif //_PHOENIX_DPIN_EVENT_ACTION_H_
