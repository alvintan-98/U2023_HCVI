#pragma once
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DIGHBCPIn.h
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
/*************************************************************************\
* (c) Copyright 2010-2011 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Credence.  All use, disclosure, and/or       *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/
/*! @file
 *   DIGHB CPIn Module
*/
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------


//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// INCLUDES
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
#include "config/infrastructures/PhxInfrastruc/databus/CPInModule.h"
#include "config/infrastructures/PhxInfrastruc/eventbus/CpiEventLink.h"

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DIGHBCPIn class
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
namespace LTXC 
{
	namespace DIGHB
	{
		class DIGHBCPIn : public Phoenix::CPInModule {

			class MappedEvLink : public Phoenix::CpiEventLink {
				void defaultSetup(Core::HWContext&);
			public:
				MappedEvLink(const Core::InstrumentInfo&, Phoenix::InstrumentPciFabric &); // We map our HWEvent request to the XAdapter slot.
				~MappedEvLink();						   //  This occurs with our capapbilty::ActionCreator.
			private: // Disallow copies of any kind.
				MappedEvLink(const MappedEvLink&);
				MappedEvLink &operator=(const MappedEvLink&);
			};
			MappedEvLink _mappedLink; // On Phx version, handle mapping XAdapter user events.
			int _detectedSlot;

		public:
			DIGHBCPIn(const Core::InstrumentInfo& info, Phoenix::InstrumentPciFabric& fabric);
			virtual ~DIGHBCPIn();

			MappedEvLink &getEventLink() { return _mappedLink; }
			int getSlotId() const;
			void detectedSlot(int slot) { _detectedSlot = slot; }
			virtual Core::Fpga::MatchType getFpgaMatchType(const Core::Fpga *f=0) const { return Core::Fpga::MatchDflt; }

            // Disallow copies of any kind;
			DIGHBCPIn(const DIGHBCPIn&) = delete;
			DIGHBCPIn &operator=(const DIGHBCPIn&) = delete;
		};
	}
}

