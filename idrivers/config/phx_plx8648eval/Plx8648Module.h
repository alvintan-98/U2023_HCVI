#ifndef _PHOENIX_PLX8648_MODULE_H_
#define _PHOENIX_PLX8648_MODULE_H_
/*************************************************************************\    
* (c) Copyright 2002-2009 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
/*! @file
 *
 * Implementation of the Plx8648 module
 * This is used only for development and testing of the instrument configuration process
 * This allows us to recognize and instantiate an instrument based on the Plx8648 evaluation board in lieu of an actual
 * Phoenix instrument since the hardware was not ready as of the time of the software development
 * It is lightweight so no harm leaving it in
 *
*/
#include "instrument_generic/generic/InstrumentBusSM.h"
#include "instrument_generic/generic/InstrumentHistory.h"
#include "pci/Plx8664.h"
#include "instrument_generic/generic/IdEeprom.h"

namespace LTXC
{
	namespace Phoenix {

		class Plx8648Module : public Core::InstrumentBusSM {

			Core::Plx8664 _busDevice;

			Core::PlxRegisterBus _plxBus0; // Base bus object.
			Core::RegisterBus &_segBus0; // Registered version of bus, could be shadowed.

			Core::Plx8664::CfgEeprom _eep; // Real storage object.
			Core::EepromSection     _cfgEep; // Definition of space.
			Core::IdEeprom          _instrId;
			Core::InstrumentHistory _instrHist;
			Core::EepromSection     _calStore;
			Core::EventLink         _eventLink;

			Core::IdEeprom *findIdEeprom() { return &_instrId; }
			bool validId(Core::HWContext&) { return true; }

			//--------------------------------------------------------------
			// Instrument BusSM initialization
			//   Activated via TesterBusItf->initialize(context);
			void busInit () {std::cout << "In Plx8648Module::busInit" << std::endl;};
			//----------------------------------------
			virtual void print(std::ostream &str) const;
			//----------------------------------------
		public:
			  
			Plx8648Module(const Core::InstrumentInfo&, Core::PciDevice&);
			virtual ~Plx8648Module() {};

			//---------------------------------------------------------------
			//  All public methods operate on an individual/per-slot/instance.
			//---------------------------------------------------------------
			bool isAlive(Core::HWContext&, std::ostream *str=0) const;

			Core::IdEeprom          &idEeprom()     { return _instrId;   }
			Core::InstrumentHistory &instrHistory() { return _instrHist; }
			Core::Eeprom            &calDataStore() { return _calStore;  }
			Core::EventLink         &getEventLink() { return _eventLink; }
			Core::RegisterBus &getAssignedRegBus(int sysRsrcNum) { return _segBus0; }

			void displayExtra(Core::HWContext&, std::ostream&,
							  Core::ConfigDisplay::Flags, const std::string&) const;

			void displayConfig(Core::HWContext&, std::ostream&, 
							   Core::ConfigDisplay::Flags, const std::string&) const;

			bool checkAndClearStatus(Core::TesterBus::ErrorStatus&);

		private: // Disallow copies of any kind.
			Plx8648Module(const Plx8648Module&);
			Plx8648Module &operator=(const Plx8648Module&);
		};

	}
}
#endif // _PHOENIX_PLX8648_MODULE_H_
