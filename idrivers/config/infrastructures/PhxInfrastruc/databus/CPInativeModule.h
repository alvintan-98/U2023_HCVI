#pragma once
/*************************************************************************\
* (c) Copyright 2012-2025, Cohu Inc.                                      *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in writing *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.                                     *
*   All Rights Reserved.                                                  *
\*************************************************************************/
/*! @file
 *
 * Phoenix Native CPI implementation of the Instrument Bus / StatusMonitor interface
 *
*/
#include "instrument_generic/generic/InstrumentBusSM.h"
#include "instrument_generic/generic/IdEeprom.h"
#include "instrument_generic/generic/InstrumentHistory.h"
#include "instrument_generic/i2c/I2cEepromT1.h"
#include "instrument_generic/spi/SpiFlashX25.h"
#include "testerbus/hwaccess/HWContext.h"
#include "testerbus/instrument/InstrumentBase.h"
#include "config/infrastructures/PhxInfrastruc/eventbus/CpiEventLink.h"
#include "CpiEep.h"
#include "CpiI2c.h"
#include "CpiRegisterBus.h"
#include "CpiSpi.h"

namespace LTXC {
	namespace Phoenix {
		class CPInativeModule : public Core::InstrumentBusSM {
		public:

			static Core::JTagDevice::DevControl const &getJTagDevControl();

			//-----------------------------------------------------------------------
			// BusAccess module allowing local determination
			//  of real / simulation (Mirror / Verlog) mode.
			class BusAccess {
			public:
				BusAccess() : _parent(0) {}
				virtual ~BusAccess() {}
				virtual InstrumentPciFabric &instrFabric() = 0;

				Core::RegisterBus &getRegisteredBus(int segId) const;
				CpiRegBus &cpiBus(int segId) const { return *cpiBuses.at(segId); }
				int size() const { return cpiBuses.size(); }
				void setParent(Core::InstrumentBusSM const *parent) { _parent = parent; }

			protected:
				std::vector<CpiRegBus *> cpiBuses;

			private:
				Core::InstrumentBusSM const *_parent;

				// Disallow copies of any kind.
				BusAccess(BusAccess const &);
				BusAccess &operator=(BusAccess const &);
			};

			CPInativeModule(Core::InstrumentInfo const &, InstrumentPciFabric &, std::string const &name, BusAccess *const busAccess);
			virtual ~CPInativeModule();

			//---------------------------------------------------------------
			//  All public methods operate on an individual/per-slot/instance.
			//---------------------------------------------------------------
			bool isAlive(Core::HWContext&, std::ostream *str=0) const;

			bool hasTemp(bool hot=true) const;
			double getTemp(Core::HWContext&, bool hot=true) const;
			double getTemp(Core::HWContext&, unsigned id =0) const;
			std::string getUid(Core::HWContext&);

			Core::IdEeprom          &idEeprom()     { return _instrId;   }
			Core::InstrumentHistory &instrHistory() { return _instrHist; }
			Core::Eeprom            &calDataStore() { return _calStore;  }
			virtual CpiEventLink    &getEventLink() = 0;

			Core::RegisterBus &getAssignedRegBus(int sysRsrcNum);

			bool checkAndClearStatus(Core::TesterBus::ErrorStatus&);
            bool checkAndClearStatus(Core::TesterBus::ErrorStatus&, unsigned busMsk); // Chk/clr on what this instance owns.

			InstrumentPciFabric &getPciFabric();

			// Third party calbus methods.
	                enum { // These names match the backplane schematic names
			  BACKPLANE_HIGH_GUARD = 0x100, BACKPLANE_HIGH_GUARD_WE = 0x200,
			  BACKPLANE_LOW_SENSE = 0x040, BACKPLANE_LOW_SENSE_WE = 0x080,
			  BACKPLANE_HIGH_SENSE = 0x010, BACKPLANE_HIGH_SENSE_WE = 0x020,
			  BACKPLANE_LOW_FORCE = 0x004, BACKPLANE_LOW_FORCE_WE = 0x008,
			  BACKPLANE_HIGH_FORCE = 0x001, BACKPLANE_HIGH_FORCE_WE = 0x002
			};

			void setCalBusState(Core::HWContext&, int);
			int getCalBusState(Core::HWContext&);

			// Instanciation support. Issue exceptions once set/allocated.
			Core::SPI_Bus &allocateSpiPort(int portId);
			Core::Eeprom  &allocateIdSection(CpiIdEep::SecType);
			virtual void finalizeConstruction(Core::JTagDevice*) = 0;
			void initializeMirror(Core::HWContext&, const Cosmos::BitMask &segEnable);

			// Ita driver instanciation, call once per Instrument TYPE.
			void instantiateDrivers(Core::InstrumentTypeInfo&);

			Core::IdEeprom *findIdEeprom() { return &_instrId; }
			bool validId(Core::HWContext&);

			Core::Eeprom *findEeprom(const std::string&, std::string *fillList=0);

			const Cosmos::BitMask &getSegBusMask(int segId) const;

			//------------------------------------------------------------------
			// PowerOnReset to be used by system config process only.
			//  Issues global reset requiring PCI register restore by the kernel.
			void powerOnReset(Core::HWContext&);

			//------------------------------------------------------------------
			// For parent instrument.
			//  Issues local the board reset.
			//  Has no effect on CPI contents other than resetting segbus links
			//   which could recover a segBus off status indication.
			void issueLocalReset(Core::HWContext&);

			// Begin of HwProbe, validate JTag chains, will determine Hw existence.
			virtual void validateJTag(Core::HWContext&) = 0;
			void initBus(int segId, Cosmos::BitMask const &seg, Cosmos::BitMask const &base = Cosmos::BitMask::emptyMask());
			void mergeSegRegTbl(int segId, const XDB::RegisterTable &); // SegId 1-2.
			void assignBusToModule(int segId, Core::InstrumentModule&); // Seg1,2 only

			void addTestRegisters(Core::TestSupport::RegisterSet&) const;
			void addTestHydrants(Core::TestSupport::HydrantSet&) const;
			void getThreadableRsrcTable(Core::InstrumentBase::ThreadableRsrcTable&);

			virtual void displayExtra(Core::HWContext&, std::ostream &str,
							  Core::ConfigDisplay::Flags, const std::string&) const = 0;

		protected:
			BusAccess *_busAccess;
			Core::RegisterBus &_segBus0; // Registered version of bus, could be shadowed.
			Core::RegisterBus &_segBus1;
			Core::RegisterBus &_segBus2;
			Core::RegisterBus &_segBus3;
			Core::RegisterBus &_segBus4;
			Core::RegisterBus &_segBus5;

			Cosmos::Mutex _serialMutexS1;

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

			// For system validation checks.
			virtual void proValidateState(Core::HWContext&, Core::InstrumentConfig::SystemState);
			virtual void proStoreStateValues(Core::HWContext&, Core::InstrumentConfig::SystemState);

			virtual void disablePoller(Core::HWContext&);
			//----------------------------------------
		private:
			Core::PciConfigBus _pciCfgBus; // Regbus access mechansim to the CPIn configSpace.

			// Various busses supplied by Seg1.
			CpiI2c _i2cPort0;
			CpiI2c _i2cPort1;
			CpiI2c _i2cPort2;

			CpiSpi _spiPort0; // Spi ports are per-device not a bus like I2c/JTag.
			CpiSpi _spiPort1;
			CpiSpi _spiPort2;
			std::vector<CpiSpi*> _availSpi; // List of available Spi Ports.

			// The common devices required by the CPI.
			Core::I2C_EepromT1       _brdIdEep;
			Core::SPI_FlashX25 _dataFlash;
			Core::SPI_FlashX25 _codeFlash;

			Core::IdEeprom          _instrId;
			Core::InstrumentHistory _instrHist;
			CpiFlash                _calStore;

			typedef std::map<int, Core::Eeprom*> IdSecMap;
			IdSecMap _availIdSec; // List of available Id EepSections.

			// Sw emulated resource masks for the instrument. Must include the associated HwMask.
			Cosmos::BitMask _segSwResources[6]; // max of 6 segments on a CPI, idx 0 never used

		protected:
			CpiFpga _cpiFpga; // Our Fpga.

			//----------------------------------------
		private: // Disallow copies of any kind.
			CPInativeModule(CPInativeModule const &);
			CPInativeModule &operator=(CPInativeModule const &);
		};
	}
}
