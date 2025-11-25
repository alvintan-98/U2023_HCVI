#pragma once
/*************************************************************************\
* (c) Copyright 2010-2025, Cohu Inc.                                      *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in writing *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.                                     *
*   All Rights Reserved.                                                  *
\*************************************************************************/
/*! @file
 *
 *  StepBus3 CPI implementation of the Instrument Bus / StatusMonitor interface.
 *
*/
#include "instrument_generic/generic/InstrumentBusSM.h"
#include "instrument_generic/generic/InstrumentHistory.h"
#include "instrument_generic/jtag/JTagMaster.h"
#include "instrument_generic/i2c/I2cEepromT0.h"
#include "instrument_generic/spi/SpiFlashX25.h"
#include "testerbus/instrument/InstrumentBase.h"
#include "config/infrastructures/PhxInfrastruc/databus/CpiI2c.h"
#include "config/infrastructures/PhxInfrastruc/databus/CpiJTagPort.h"
#include "config/infrastructures/PhxInfrastruc/databus/CpiRegisterBus.h"
#include "config/infrastructures/PhxInfrastruc/databus/CpiSpi.h"
#include "infrastructures/XseriesInfrastruc/databus/XseriesIdTranslator.h"
#include "infrastructures/XseriesInfrastruc/databus/SoftwareI2c.h"

namespace LTXC
{
	namespace Xseries {

		class CPI3 : public Core::InstrumentBusSM {
		public:
			CPI3(const Core::InstrumentInfo&, Phoenix::InstrumentPciFabric&, Core::RegisterBus&);
			virtual ~CPI3();

			//---------------------------------------------------------------
			//  All public methods operate on an individual/per-slot/instance.
			//---------------------------------------------------------------
			bool isAlive(Core::HWContext&, std::ostream *str=0) const;

			double getTemp(Core::HWContext&, bool hot=true) const;

			Core::IdEeprom          &idEeprom()     { return _idTranslator; }
			Core::InstrumentHistory &instrHistory();
			Core::Eeprom            &calDataStore();

			bool checkAndClearStatus(Core::TesterBus::ErrorStatus&);

			Phoenix::InstrumentPciFabric &getPciFabric();

			// Instanciation support. Issue exceptions once set/allocated.
			void finalizeConstruction();
			void initializeMirror(Core::HWContext&, bool instReady);

			// Ita driver instanciation, call once per Instrument TYPE.
			void instantiateDrivers(Core::InstrumentTypeInfo&);

			bool validId(Core::HWContext&);
			
			Core::IdEeprom *findIdEeprom();
			
			Core::Eeprom *findEeprom(const std::string&, std::string *fillList=0);

			void powerOnReset(Core::HWContext&);

			// Begin of HwProbe, validate SB3 checks JTag chains and CPIx config, determing Hw existence.
			void validateSB3(Core::HWContext&);
			void initBus(const Cosmos::BitMask&);

			void addTestRegisters(Core::TestSupport::RegisterSet&) const;
			void addTestHydrants(Core::TestSupport::HydrantSet&) const;
			void getThreadableRsrcTable(Core::InstrumentBase::ThreadableRsrcTable&);

			void displayExtra(Core::HWContext&, std::ostream &str, 
							  Core::ConfigDisplay::Flags, const std::string&) const;

			Core::RegisterBus& getAssignedRegBus(int);
			
			void print(std::ostream&) const;

			Core::EventLink& getEventLink() { return _emptyEventLink; }
			//-------------------------------------------------
			// BusAccess module allowing local determination
			//  of real / simulation (Mirror / Verlog) mode.
			class BusAccess {
			public:
				BusAccess() {}
				virtual ~BusAccess() {}
				virtual Phoenix::InstrumentPciFabric &instrFabric() =0;
				virtual Phoenix::CpiRegBus &cpiBus0() =0;
				virtual Phoenix::CpiRegBus &cpiBus1() =0;
			private: // Disallow copies of any kind.
				BusAccess(const BusAccess&);
				BusAccess &operator=(const BusAccess&);
			};
		protected:
			//--------------------------------------------------------------
			// Instrument BusSM initialization
			//   Activated via TesterBusItf->initialize(context);
			virtual void busInit ();
			virtual void enableMultiSite(int numSites) {}
			virtual void setupSiteMapping(int numSites, const Cosmos::BitMask &allSites) {}

			// One time call after FPGA loading to finalize the config.
			virtual void configInitialize(Core::HWContext&, Core::InstrumentConfig::ConfigMode);
			virtual void configFinalize(Core::HWContext&, Core::InstrumentConfig::ConfigMode);
			// Initialize / reset our hw.
			virtual void selfInit(Core::HWContext&);
			virtual void selfReset(Core::HWContext&);

			virtual void disablePoller(Core::HWContext&);

            // SSB3 FPGA is ECO released and must be GE the version the SW expects.
			virtual Core::Fpga::MatchType getFpgaMatchType(const Core::Fpga *f=0) const { return Core::Fpga::MatchDflt; }

			//----------------------------------------
		private:
			BusAccess *_busAccess; 
			Core::RegisterBus &_segBus0; // Registered version of bus, could be shadowed.
			Core::RegisterBus &_segBus1; // Specialized Seg1 bus for SSB3
			Core::RegisterBus &_bigBus;
			Core::PciConfigBus _pciCfgBus; // Regbus access mechansim to the CPIx configSpace.

			//----------------------------------------
			// Various busses supplied by Seg1.
			Cosmos::Mutex _serialMutex;
			Phoenix::CpiI2c _i2cPort0;
			Phoenix::CpiI2c _i2cPort1;
			Phoenix::CpiI2c _i2cPort2;

			Phoenix::CpiSpi _spiPort0; // Spi ports are per-device not a bus like I2c/JTag.
			Phoenix::CpiSpi _spiPort1;
			Phoenix::CpiSpi _spiPort2;
			std::vector<Phoenix::CpiSpi*> _availSpi; // List of available Spi Ports.
			
			Core::JTagMaster _jtagMaster;   // Instr JTag controller
			Phoenix::CpiJTagPort      _jtagPort0;
			Phoenix::CpiJTagPort      _jtagPort1;
			
			//----------------------------------------
			// The common devices required by the CPI.
			Core::SPI_FlashX25 _codeFlash;

			Xseries::SoftwareI2c          _i2c_bus1;      // used in I2C_EepromT0
			Core::I2C_EepromT0            _idI2C_Eeprom;  // used in IdEeprom
			Core::EepromSection          *_idSection;     // used in _idTranslator
			XseriesIdTranslator           _idTranslator;  // Convert iInfo to/from eeprom

			Phoenix::CpiFpga _cpiFpga; // Our Fpga.

			Core::EventLink _emptyEventLink;

			//----------------------------------------
		private: // Disallow copies of any kind.
			CPI3(const CPI3&);
			CPI3 &operator=(const CPI3&);
		};
	}
}
