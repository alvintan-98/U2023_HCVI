#pragma once
/*************************************************************************\    
* (c) Copyright 2010-2011 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
/*! @file
 *
 *  SDU Lbrd EventBus EventMessage::Action interface.
 *   Connects user defined EventMessage::Events to the Loadbord EventA / EventB lines.
 * 
*/
#include "config/infrastructures/PhxInfrastruc/eventbus/ImaEvent.h"

namespace LTXC
{
	namespace Phoenix {

		class SysTrigEvents : public Core::EventMessage::Action {
			CpiEventLink &_instrLink;
			ImaEvent &_parMsg;
			const int _evId; // EventA/B (0/1).
		public:
			SysTrigEvents(bool actNGen, const Core::Resource&, 
							const Core::EventMessage::Intent&, ImaEvent&, CpiEventLink&);
			virtual ~SysTrigEvents();

			const Core::EventMessage &getMessage() const { return _parMsg; }
			int getHwId() const;

			//-------------------------------------------------
			// Allocation performed after all actions are instanciated.
			void configure();   // Configure / compute any needed info.
			// Validation performed after all actions are allocated.
			bool validate(std::ostream &errDetail); // Validate allocation.
			//-------------------------------------------------
			// HW execution
			void    setup(Core::HWContext&) {}; // nothing for setup
			void   re_arm(Core::HWContext&) {}  // Nothing for reArm.
			void  release(Core::HWContext&) {}; // nothing for release

			void describeMapping(std::ostream&) const;

			// SysTrigEvents registration to CpiEventLink.
			static void registerToLink(Phoenix::CpiEventLink&);

		private: // Disallow copies of any kind.
			SysTrigEvents(const SysTrigEvents&);
			SysTrigEvents &operator=(const SysTrigEvents&);
		};
	}
}

