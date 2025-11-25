#pragma once
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// WDSPCPIn.h
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
/*************************************************************************\
* (c) Copyright 2019-2021   Cohu Inc,         unpublished work.           *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.      All use, disclosure, and/or       *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Cohu.          All Rights Reserved.                                *
\*************************************************************************/
/*! @file
 *   WDSP_DIG CPIn Module
*/
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------


//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// INCLUDES
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
#include "config/infrastructures/PhxInfrastruc/databus/CPInModule.h"
#include "instrument_generic/eeprom/Eeprom.h"
#include "WDSPPciFE.h"

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// WDSPCPIn class
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
namespace LTXC 
{
	namespace WDSP_DIG
	{
		class WDSPCPIn : public Phoenix::CPInModule {
		    WDSPPciFE &_pciFE;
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
            Core::InstrumentModule *_slotOwner;

		public:
			WDSPCPIn(const Core::InstrumentInfo& info, WDSPPciFE &);
			~WDSPCPIn();
			MappedEvLink &getEventLink() { return _mappedLink; }
            void setSlotOwner(Core::InstrumentModule &mod) { _slotOwner = &mod; }
			int getSlotId() const;
			void initEvents(int slot);
                        // SPR183409. Allow dynamic loading of Sailboat on WDSP
                        // See other notes for this SPR in /vobs/sys/phoenix/cmi/service/CmiService.cpp
			virtual Core::Fpga::MatchType getFpgaMatchType(const Core::Fpga *f=0) const { return f->getName() == "Sailboat" ? Core::Fpga::MatchEQ : Core::Fpga::MatchDflt; }
			Core::Eeprom *findEeprom(const std::string &name, std::string *fillList=0) { return _pciFE.findEeprom(name, fillList); }

		private: // Disallow copies of any kind;
			WDSPCPIn(const WDSPCPIn&);
			WDSPCPIn &operator=(const WDSPCPIn&);
		};
	}
}

