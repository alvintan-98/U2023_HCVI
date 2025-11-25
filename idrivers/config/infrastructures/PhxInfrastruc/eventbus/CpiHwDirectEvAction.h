#pragma once
/*************************************************************************\
* (c) Copyright 2011-2011 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Credence.  All use, disclosure, and/or       *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
/*! @file
 *
 *  CPI-HwDirect EventMessage::Action interface.
 *    HwDirect control of the instrument Event actions.
 *
 *  **** HwDirect implies no management (allocation) of the instrument 
 *  **** eventId.  It is the users responsibility to assure there are 
 *  **** mutually exclusive instrument side even definitions requested.
 *
 *     This interface is mainly intended for diag usage.
 * 
*/
#include "testerbus/eventbus/EventLink.h"
#include "ImaEvent.h"

namespace LTXC
{
	namespace Phoenix {

		class CpiHwDirectEvent : public Core::EventMessage::Action {
		protected:
			CpiEventLink &_instrLink;
			ImaEvent &_parMsg;
			const int _segNum;
			const int _hwEI; // Hw event intent, includes Actor/Generator encoding.
			int _lnkEv;  // Assigned link event (not used if _parMsg type != event)
		public:
			enum {
				ActCode= 0x00, GenCode= 0x10, OpcCode= 0x20, DGenCode= 0x50, CodeMask= 0x70, 
				OSync= 0x21, OStrt= 0x22, OResu= 0x23, OStop= 0x24, ODone= 0x25, OFram= 0x26,
				DGen0= 0x40, DGen1= 0x41, DGen2= 0x42, DGen3= 0x43,
				SegNumMask = 0x180,
				Seg1Mask = 0x000,
				Seg2Mask = 0x080,
				Seg3Mask = 0x100,
				Seg4Mask = 0x180 };

			CpiHwDirectEvent(const Cosmos::TokenCode&, bool actNGen, const Core::Resource&, 
							 const Core::EventMessage::Intent&, ImaEvent&, CpiEventLink&, int segNum=1);
			virtual ~CpiHwDirectEvent();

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

			// Register EventCapabilities
			static void registerToLink(CpiEventLink&, const Core::EventLink::ActionCreator&,
									   const Core::EventLink::Capability::AttributeMap &evAtts,
									   const Core::EventLink::Capability::AttributeMap &opcAtts);

			// Support user definition as: Allow definition as:
			//  EventMessage name = Sync#, 
			//    or attribute:  HwDirect=HwEv# / HwOpc#.
			static const Cosmos::TokenCode *matchUserIntent(const Core::EventMessage::Intent&,
															const Core::EventLink::Capability&);

		private: // Disallow copies of any kind.
			CpiHwDirectEvent(const CpiHwDirectEvent&);
			CpiHwDirectEvent &operator=(const CpiHwDirectEvent&);
		};
	}
}
