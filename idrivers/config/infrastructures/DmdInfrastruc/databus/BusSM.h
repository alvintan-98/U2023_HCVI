#pragma once
/*************************************************************************\    
* (c) Copyright 2002-2012 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
/*! @file
 *
 *  Implementation of LTXC::Diamond::BusSM 
 *
*/
#include "instrument_generic/generic/InstrumentBusSM.h"
#include "testerbus/instrument/InstrumentBase.h"
#include "instrument_generic/pci/Plx9656.h"
#include "DmdIdTranslator.h"

namespace LTXC {
	namespace Core { class InstrumentHistory; }
	namespace Diamond {

		class BusSM : public Core::InstrumentBusSM {
		public:
			BusSM(const Core::InstrumentInfo&, Core::PciDevice&, Core::RegisterBus &dbus);
			~BusSM();

			bool isAlive(Core::HWContext&, std::ostream *str=0) const;

			Core::IdEeprom          &idEeprom();
			Core::InstrumentHistory &instrHistory();
			Core::Eeprom            &calDataStore();
			Core::EventLink         &getEventLink();

			Core::RegisterBus &getAssignedRegBus(int sysRsrcNum);
			Core::RegisterBus &getInstrBus();

			Core::PciDevice &getPciDevice() const;

			bool checkAndClearStatus(Core::TesterBus::ErrorStatus&);

			// Instanciation support. Issue exceptions once set/allocated.
			void finalizeConstruction();

			Core::IdEeprom *findIdEeprom();
			bool validId(Core::HWContext&);

			Core::Eeprom *findEeprom(const std::string&, std::string *fillList=0);

			void powerOnReset(Core::HWContext&);

			// Begin of HwProbe, validate JTag chains, will determine Hw existence.
			void initBus(const Cosmos::BitMask&);
			void updateRegTbl(const XDB::RegisterTable &);

			void addTestRegisters(Core::TestSupport::RegisterSet&) const;
			void addTestHydrants(Core::TestSupport::HydrantSet&) const;
			void getThreadableRsrcTable(Core::InstrumentBase::ThreadableRsrcTable&);

			void displayExtra(Core::HWContext&, std::ostream &str, 
							  Core::ConfigDisplay::Flags, const std::string&) const;

		protected:
			//--------------------------------------------------------------
			// Instrument BusSM initialization
			//   Activated via TesterBusItf->initialize(context);
			void busInit ();
			void enableMultiSite(int numSites) {}
			void setupSiteMapping(int numSites, const Cosmos::BitMask &allSites) {}

			// One time call after FPGA loading to finalize the config.
			void hwProbe(Core::HWContext&);
			void configInitialize(Core::HWContext&, Core::InstrumentConfig::ConfigMode);

			// Initialize / reset our hw.
			void selfInit(Core::HWContext&);
			void selfReset(Core::HWContext&);

			// For system validation checks.
			void proValidateState(Core::HWContext&, Core::InstrumentConfig::SystemState);
			void proStoreStateValues(Core::HWContext&, Core::InstrumentConfig::SystemState);

			// On DMD system, the default FPGA revision check is to be GE.
			virtual Core::Fpga::MatchType getFpgaMatchType(const Core::Fpga *f=0) const { return Core::Fpga::MatchGE; }

		private: 
			//----------------------------------------
			Core::Plx9656      _plxFrontEnd;
			Core::Plx9656::CfgEeprom _cfgEep; // Contains Plx setup and BoardId info.

			Core::PciConfigBus _dmdCfgBus; // Regbus access mechansim to the CPIn configSpace.
			Core::RegisterBus &_instrBus;  // Registered version of bus, could be shadowed.

			DmdIdTranslator    _instrId; // Translator TesterBus(SW) <-> Diamond(HW) format.

			Core::EventLink    _eventLink;

			Cosmos::BitMask    _rsrcMsk;

			// Disallow copies of any kind.
			BusSM(const BusSM&);
			BusSM &operator=(const BusSM&);
		};
	}
}
