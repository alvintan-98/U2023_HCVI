#ifndef _PHOENIX_CPIX_BASICUSER_EVENT_ACTION_H_
#define _PHOENIX_CPIX_BASICUSER_EVENT_ACTION_H_
/*************************************************************************\    
* (c) Copyright 2011-2022 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
/*! @file
 *
 *  Specialized CPIx UserEvent EventMessage::Action interface.
 *    Adds control of the CPIx::Seg1::XSYNCEN register 
 *     in addition to the CPI-Segment setup.
 * 
*/
#include "config/infrastructures/PhxInfrastruc/eventbus/CpiBasicUserEvAction.h"
#include "core/testerbus/hwaccess/HWContext.h"
#include "cosmos/cosmlib/exception/Exceptions.h"
#include "cosmos/cosmlib/thread_support/AsyncFifo.h"
#include "cosmos/cosmlib/string_util/PooledString.h"

namespace LTXC
{
	namespace Phoenix {

		class CPIxBasicUserEvent : public CpiBasicUserEvent {
			int _otherOfs;	// Id offset of other side (Act/Gen).
			bool genSyncEnable; // if false, will not enable generator sync, needs to be handled by idriver code
		public:

			//-------------------------------------------------------------------------
			// BasicEvent ActionCreator, 
			//   creates the CPIxBasicUserEvent instead of standard Cpi version.
			class ActionCtr : public BasicAcc {
			protected:
				bool genSyncEnable; // if false, will not enable generator sync, needs to be handled by idriver code
			public: 
				ActionCtr(int agCode=(ActMask|GenMask), bool gSyncEn=false);
				virtual ~ActionCtr();
				void createAction(Core::EventMessage&, Core::EventLink&, 
								  const Core::EventLink::Capability&, bool actNGen,
								  const Core::EventMessage::Intent&) const;

			private: // Disallow copies of any kind.
				ActionCtr(const ActionCtr&);
				ActionCtr &operator=(const ActionCtr&);
			};
			//-------------------------------------------------------------------------

			CPIxBasicUserEvent(const Cosmos::TokenCode&, bool actNGen, const Cosmos::BitMask&, 
							   int otherOfs, const Core::Resource&, Core::RegisterBus&, 
							   const Core::EventMessage::Intent&, ImaEvent&, CpiEventLink&, bool gSyncEn);
			virtual ~CPIxBasicUserEvent();

			//-------------------------------------------------
			// HW execution, add write to the XSYNCEN register as needed.
			void    setup(Core::HWContext&);
			void  release(Core::HWContext&);

		private: // Disallow copies of any kind.
			CPIxBasicUserEvent(const CPIxBasicUserEvent&);
			CPIxBasicUserEvent &operator=(const CPIxBasicUserEvent&);
		};

	}
}
#endif //_PHOENIX_CPIX_BASICUSER_EVENT_ACTION_H_
