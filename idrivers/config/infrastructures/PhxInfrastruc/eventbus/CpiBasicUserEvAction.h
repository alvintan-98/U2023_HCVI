#ifndef _PHOENIX_CPI_BASICUSER_EVENT_ACTION_H_
#define _PHOENIX_CPI_BASICUSER_EVENT_ACTION_H_
/*************************************************************************\    
* (c) Copyright 2011-2011 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
/*! @file
 *
 *  Generic UserEvent EventMessage::Action interface.
 *    Provides a standard object that can be use on any instrument 
 *    which provides basic Event0-7 IN or OUT capability without 
 *    special needs such as delay or other support. 
 *
 *    *Other capabilities can be added by subclassing. 
 *    *Look at CPIxHwDirectEvent :: CpiHwDirectEvent as an example.
 *
 *   NOTE: If event lines are shared across event types, subclassing
 *      will not provide the needed support to identify overloading.
 *      Full specialization is needed in this case, 
 *        See Phx_DD1096/DPinEvents.h as an example of this.
 * 
*/
#include "CpiEventLink.h"
#include "ImaEvent.h"

//-----------------------------------------------------------------------------
// EventLink allocation Ids for Cpin and Cpiq instruments:
// Note:
//    In  = Into the instrument or segment (action)
//    Out = Out of the instrument or segment (generation)
//
// Cpin Reservations:
//   addr size
//     0   16   EventLink  (8 In / 8 Out)
//    16    8   Seg1 DataSequencer (4 In / 4 Out)
//    24    8   Seg2 DataSequencer (4 In / 4 Out)
//    32   16   Seg1 User Events (8 In / 8 Out)
//    48   16   Seg2 User Events (8 In / 8 Out)
//
// Added for instruments using 2 or more segments:
//    64    8   Shared Done / Stop control (4 In / 4 Out). Shared across multiple segments
//    72    8   Seg3 DataSequencer (4 In / 4 Out)
//    80    8   Seg4 DataSequencer (4 In / 4 Out)
//    88    8   Seg5 DataSequencer (4 In / 4 Out)
//    96   16   Seg3 User Events (8 In / 8 out)
//   112   16   Seg4 User Events (8 In / 8 out)
//   128   16   Seg5 User Events (8 In / 8 out)
//   144 (end)
//
// Pattern events for Cpin-based Instruments should start at 72 or higher.
// Pattern events for Cpiq-based Instruments should start at 144.
//-----------------------------------------------------------------------------

namespace LTXC
{
	namespace Phoenix {

		class CpiBasicUserEvent : public Core::EventMessage::Action {
		protected:
			CpiEventLink &_instrLink;
			ImaEvent &_parMsg;
			Core::RegisterBus &_rbus;
			const int _hwEI; // Hw event intent 0-7, includes Actor/Generator encoding.
			const Cosmos::BitMask _idSet; // Allocation Id set.
			CpiEventLink::AllocationCounter &_allocCount;

			int _lnkEv;  // Assigned link event.
			int _aId;    // Assigned id.
			int const segId;

		public:
			enum { ActMask= 0x10, GenMask= 0x20, XMask=0x8, CodeMask=0x7 };

			//-------------------------------------------------------------------------
			// BasicEvent ActionCreator. 
			//  Using instrument type must instantiate statically to pass
			//   into registerToLink interface at instrument instantiation time.
			class BasicAcc : public Core::EventLink::ActionCreator {
			public: 
				enum { LAST_SEGMENT = 4 };
			protected:
				int const numSegments;
				Cosmos::BitMask _segActIds[LAST_SEGMENT+1];  // Element [0] is not used
				Cosmos::BitMask _segGenIds[LAST_SEGMENT+1];
			public: 
				BasicAcc(int agCode, int numSegments=1);
				virtual ~BasicAcc();
				void createAction(Core::EventMessage&, Core::EventLink&, 
								  const Core::EventLink::Capability&, bool actNGen,
								  const Core::EventMessage::Intent&) const;
				void applicableResources(Core::Resource&, const Core::InstrumentInfo&,
										 const Core::EventLink::Capability&) const;

				// Register EventCapabilities with additional (subclass) capabilities, if needed.
				void registerToLink(CpiEventLink&, 
									const Core::EventLink::Capability::AttributeMap 
									&a = Core::EventLink::Capability::getEmptyAttMap());

			private: // Disallow copies of any kind.
				BasicAcc(const BasicAcc&) = delete;
				BasicAcc &operator=(const BasicAcc&) = delete;
			};
			//-------------------------------------------------------------------------
			// segNum defaulted to 0 as a trick to no dump display segnum if numSegments is 1 segment
			CpiBasicUserEvent(const Cosmos::TokenCode&, bool actNGen, const Cosmos::BitMask&, const Core::Resource&, 
			                  Core::RegisterBus&, const Core::EventMessage::Intent&, ImaEvent&, CpiEventLink&, int segId = 0);
			virtual ~CpiBasicUserEvent();

			const Core::EventMessage &getMessage() const { return _parMsg; }
			int getHwId() const;

			//-------------------------------------------------
			// Allocation performed after all actions are instanciated.
			void configure();   // Configure / compute any needed info.
			// Validation performed after all actions are allocated.
			bool validate(std::ostream &errDetail); // Validate allocation.
			//-------------------------------------------------
			// HW execution
			void    setup(Core::HWContext&); // Assign&setup HW for execution: folder->register()
			void   re_arm(Core::HWContext&) {} // Nothing for Re_Arm.
			void  release(Core::HWContext&);

			void describeMapping(std::ostream&) const;

			// Support user definition as: Allow definition as:
			//  EventMessage name = User#, or attribute:  HwEvent=User#.
			static const Cosmos::TokenCode *matchUserIntent(const Core::EventMessage::Intent&,
															const Core::EventLink::Capability&);

		private: // Disallow copies of any kind.
			CpiBasicUserEvent(const CpiBasicUserEvent&) = delete;
			CpiBasicUserEvent &operator=(const CpiBasicUserEvent&) = delete;
		};

	}
}
#endif //_PHOENIX_CPI_BASICUSER_EVENT_ACTION_H_
