#pragma once
/*************************************************************************\    
* (c) Copyright 2002-2010 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    

/*! @file
 *
 *  Implementation of LTXC::Xseries::BusSM stub
 *
*/

#include "instrument_generic/generic/InstrumentBusSM.h"
#include "testerbus/instrument/InstrumentBase.h"
#include "instrument_generic/i2c/I2cEepromT0.h"
#include "instrument_generic/i2c/I2cTempDS1621.h" // Standard tempsensor at position 0x92
#include "SoftwareI2c.h"
#include "XseriesIdTranslator.h"

namespace LTXC {

	// The HUGEBUS resource combines all HSIO and FX digital resources
	const char *const UTL_HWTYPE_HUGEBUS = "HUGEBUS";

	namespace Core { class InstrumentHistory; }
	namespace Xseries {

		class BusSM : public Core::InstrumentBusSM {
		public:
			BusSM(const Core::InstrumentInfo&, Core::RegisterBus&, Core::RegisterBus* = 0);
			~BusSM();

			bool isAlive(Core::HWContext&, std::ostream *str=0) const;

			Core::IdEeprom          &idEeprom();
			Core::I2C_EepromT0      &idI2C_Eeprom();
			Core::InstrumentHistory &instrHistory();
			Core::Eeprom            &calDataStore();
			Core::EventLink         &getEventLink();

		private:
			Cosmos::Mutex                 _IdEepromMutex; // locks the i2c bus
			Xseries::SoftwareI2c          _i2c_bus1;      // used in I2C_EepromT0
			Core::I2C_EepromT0            _idI2C_Eeprom;  // used in IdEeprom
			Core::EepromSection          *_idSection;     // used in _idTranslator

		public:
			XseriesIdTranslator           _idTranslator;  // Convert iInfo to/from eeprom

			Core::RegisterBus &getAssignedRegBus(int sysRsrcNum);
			Core::RegisterBus &getBigBus();
			Core::RegisterBus &getHugeBus();

			bool checkAndClearStatus(Core::TesterBus::ErrorStatus&);

			// Default for validation of FPGA's for an instrument on X-series is revision match GE.
			virtual Core::Fpga::MatchType getFpgaMatchType(const Core::Fpga *f=0) const { return Core::Fpga::MatchDflt; }
			// Instanciation support. Issue exceptions once set/allocated.
			void finalizeConstruction();

			Core::IdEeprom *findIdEeprom();
			bool validId(Core::HWContext&);

			Core::Eeprom *findEeprom(const std::string&, std::string *fillList=0);

			void powerOnReset(Core::HWContext&);

			// Begin of HwProbe, validate JTag chains, will determine Hw existence.
			void initBus(const Cosmos::BitMask&);
			void updateRegTbl(const XDB::RegisterTable &, bool huge=false);

			void addTestRegisters(Core::TestSupport::RegisterSet&) const;
			void addTestHydrants(Core::TestSupport::HydrantSet&) const;
			void getThreadableRsrcTable(Core::InstrumentBase::ThreadableRsrcTable&);

			double getTemp(Core::HWContext&, bool) const;
			bool hasTemp(bool) const;

			void displayExtra(Core::HWContext&, std::ostream &str, 
							  Core::ConfigDisplay::Flags, const std::string&) const;

		private:
			//--------------------------------------------------------------
			// Instrument BusSM initialization
			//   Activated via TesterBusItf->initialize(context);
			void busInit ();
			void enableMultiSite(int numSites) {}
			void setupSiteMapping(int numSites, const Cosmos::BitMask &allSites) {}

			// One time call after FPGA loading to finalize the config.
			void configFinalize(Core::HWContext&, Core::InstrumentConfig::ConfigMode);
			// Initialize / reset our hw.
			void selfInit(Core::HWContext&);
			void selfReset(Core::HWContext&);

			// For system validation checks.
			void proValidateState(Core::HWContext&, Core::InstrumentConfig::SystemState);
			void proStoreStateValues(Core::HWContext&, Core::InstrumentConfig::SystemState);

			//----------------------------------------
			Core::RegisterBus  &_bigBus; // Registered version of bus, could be shadowed.
			Core::RegisterBus  *_hugeBus; // Registered version of huge bus, could be shadowed.

			Core::EventLink    _eventLink;

			Cosmos::BitMask _rsrcMsk;

			// Disallow copies of any kind.
			BusSM(const BusSM&);
			BusSM &operator=(const BusSM&);
		};
	}
}
