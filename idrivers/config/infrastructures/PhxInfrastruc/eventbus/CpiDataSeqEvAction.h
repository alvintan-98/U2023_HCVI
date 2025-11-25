/*************************************************************************\
* (c) Copyright 2010-2013 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Credence.  All use, disclosure, and/or       *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/
/*! @file
 *
 *  CPI-DataSequencer EventMessage::Action interface.
 *    Implementations for the DataSeq-Step event.
 * 
*/
#include "testerbus/eventbus/EventLink.h"
#include "ImaEvent.h"

namespace LTXC
{
	namespace Phoenix {

		class CpiDataSeqEvent : public Core::EventMessage::Action {
			CpiEventLink &_instrLink;
			ImaEvent &_parMsg;
			int _segNum;
			const int _dseqEI; // DataSeq event intent, includes Actor/Generator encoding.
			int _lnkEv;  // Assigned link event.
			int _aId;    // Allocated seg Id.
			int _shrId;  // ShareId for this CPI.
		public:
			CpiDataSeqEvent(const Cosmos::TokenCode&, bool actNGen, const Core::Resource&, 
							const Core::EventMessage::Intent&, ImaEvent&, CpiEventLink&, int segNum = 1);
			virtual ~CpiDataSeqEvent();

			const Core::EventMessage &getMessage() const { return _parMsg; }
			int getHwId() const;
			int getShrId() const { return _shrId; }
			void setShrId(int);

			//-------------------------------------------------
			// Allocation performed after all actions are instanciated.
			void configure();   // Configure / compute any needed info.
			// Validation performed after all actions are allocated.
			bool validate(std::ostream &errDetail); // Validate allocation.
			//-------------------------------------------------
			// HW execution
			void    setup(Core::HWContext&); // Assign HW : folder->register()
			void setupFinalize(Core::HWContext&); // Setup Hw for execution, with sharing.
			void   re_arm(Core::HWContext&) {} // Nothing for Re_Arm.
			void  release(Core::HWContext&);

			void describeMapping(std::ostream&) const;

			// Register DataSequence EventCapabilities, default is 1 segment, can be up to 4 for Cpiq
			static void registerToLink(CpiEventLink&, const Core::EventLink::ActionCreator&, int numSegments=1);

			// Support user definition as: Allow definition as:
			//  EventMessage name = Sync#, 
			//    or attribute:  DSeqStep=Sync# / HwEvent=Sync#.
			static const Cosmos::TokenCode *matchUserIntent(const Core::EventMessage::Intent&,
															const Core::EventLink::Capability&);

		private: // Disallow copies of any kind.
			CpiDataSeqEvent(const CpiDataSeqEvent&);
			CpiDataSeqEvent &operator=(const CpiDataSeqEvent&);
		};
	}
}
