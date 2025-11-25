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
 *  Phoenix CPIx implementation of the Instrument Bus / StatusMonitor interface.
 *
*/
#include "instrument_generic/generic/InstrumentBusSM.h"
#include "instrument_generic/generic/IdEeprom.h"
#include "instrument_generic/generic/InstrumentHistory.h"
#include "instrument_generic/jtag/JTagMaster.h"
#include "instrument_generic/i2c/I2cEepromT1.h"
#include "testerbus/instrument/InstrumentBase.h"
#include "instrument_generic/spi/SpiFlashX25.h"
#include "config/infrastructures/PhxInfrastruc/databus/CpiEep.h"
#include "config/infrastructures/PhxInfrastruc/databus/CpiI2c.h"
#include "config/infrastructures/PhxInfrastruc/databus/CpiSpi.h"
#include "CPIxEvents.h"
#include "CPIxJTag.h"
#include "CPIxRegisterMapper.h"

namespace LTXC
{
	namespace Phoenix {

		class AdapterCPIx : public Core::InstrumentBusSM {
		public:
			AdapterCPIx(const Core::InstrumentInfo&, InstrumentPciFabric&, 
						CPIxRegisterMapper::StrapMode, CPIxRegisterMapper::BigRemapper *bigBus = NULL, unsigned int xSlot = 2);
			virtual ~AdapterCPIx();

			//---------------------------------------------------------------
			//  All public methods operate on an individual/per-slot/instance.
			//---------------------------------------------------------------
			bool isAlive(Core::HWContext&, std::ostream *str=0) const;

			double getTemp(Core::HWContext&, bool hot=true) const;
			bool hasTemp(bool hot=true) const;
			std::string getUid(Core::HWContext&);

			Core::IdEeprom          &idEeprom()     { return _instIdEep; }
			Core::InstrumentHistory &instrHistory() { return _instrHist; }
			Core::Eeprom            &calDataStore() { return _calStore;  }
			CpiEventLink            &getEventLink() { return _eventLink; }

			Core::RegisterBus &getAssignedRegBus(int sysRsrcNum);
			Core::RegisterBus &getHugeXBus();
			Core::RegisterBus &getBigXBus();
			Core::RegisterBus &getBigXBus2();

			bool checkAndClearStatus(Core::TesterBus::ErrorStatus&);

			InstrumentPciFabric &getPciFabric();

			// Instanciation support. Issue exceptions once set/allocated.
			Core::SPI_Bus &allocateSpiPort(int portId);
			void establishXBusSM(Core::InstrumentBusSM&);
			void assignHugeBus(Core::InstrumentModule&);
			void assignBigXBus(Core::InstrumentModule&, bool bus2=false);
			void finalizeConstruction(bool needXBusSM=true);
			void initializeMirror(Core::HWContext&, bool instReady);

			// Ita driver instanciation, call once per Instrument TYPE.
			void instantiateDrivers(Core::InstrumentTypeInfo&, bool registerPwr=true);

			const Core::InstrumentId &getId() const { return _adapterId; }
			Core::IdEeprom *findIdEeprom() { return &_adaptIdEep; }
			bool validId(Core::HWContext&);

			Core::Eeprom *findEeprom(const std::string&, std::string *fillList=0);

			void powerOnReset(Core::HWContext&);

			// Begin of HwProbe, validate CPIx checks JTag chains and CPIx config, determing Hw existence.
			void validateCPIx(Core::HWContext&);
			void initBus(const Cosmos::BitMask &seg1Msk,  // Establish our bus/resource assignment.
						 const Cosmos::BitMask &big1Msk,
						 const Cosmos::BitMask &big2Msk,
						 const Cosmos::BitMask &hugeMsk);
			void updateXRegTbl(const XDB::RegisterTable &, bool hugeBus2=false);

			void addTestRegisters(Core::TestSupport::RegisterSet&) const;
			void addTestHydrants(Core::TestSupport::HydrantSet&) const;
			void getThreadableRsrcTable(Core::InstrumentBase::ThreadableRsrcTable&);

			void displayExtra(Core::HWContext&, std::ostream &str, 
							  Core::ConfigDisplay::Flags, const std::string&) const;
			void print(std::ostream&) const;

			//-------------------------------------------------
			// BusAccess module allowing local determination
			//  of real / simulation (Mirror / Verlog) mode.
			class BusAccess {
			public:
				BusAccess() {}
				virtual ~BusAccess() {}
				virtual InstrumentPciFabric &instrFabric() =0;
				virtual CpiRegBus &cpiBus0() =0;
				virtual CpiRegBus &cpiBus1() =0;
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

			// For system validation checks.
			virtual void proValidateState(Core::HWContext&, Core::InstrumentConfig::SystemState);
			virtual void proStoreStateValues(Core::HWContext&, Core::InstrumentConfig::SystemState);

			virtual void disablePoller(Core::HWContext&);
			//----------------------------------------
		private:
			BusAccess *_busAccess; 
			Core::RegisterBus &_segBus0; // Registered version of bus, could be shadowed.
			Core::RegisterBus &_segBus1;

			CPIxRegisterMapper _xRegMapper; // CPIx mapper to Huge/Big register bus.
			Core::RegisterBus &_bigBus1;
			Core::RegisterBus &_bigBus2;
			Core::RegisterBus &_hugeBus;

			Core::InstrumentBusSM *_xBusSM; // The adapted instrument Bus object.

			Core::PciConfigBus _pciCfgBus; // Regbus access mechansim to the CPIx configSpace.

			CPIxEvents _eventLink; // Event Link control for slot.

			//----------------------------------------
			// Various busses supplied by Seg1.
			Cosmos::Mutex _serialMutexS1;
			CpiI2c _i2cPort0;
			CpiI2c _i2cPort1;
			CpiI2c _i2cPort2;

			CpiSpi _spiPort0; // Spi ports are per-device not a bus like I2c/JTag.
			CpiSpi _spiPort1;
			CpiSpi _spiPort2;
			std::vector<CpiSpi*> _availSpi; // List of available Spi Ports.

			Core::JTagMaster _jtagMaster;   // Instr JTag controller
			CPIxJTag         _jtagPort0;
			CPIxJTag         _jtagPort1;

			//----------------------------------------
			// The common devices required by the CPI.
			Core::I2C_EepromT1       _brdIdEep;
			Core::SPI_FlashX25 _dataFlash;
			Core::SPI_FlashX25 _codeFlash;

			Core::IdEeprom          _instIdEep;
			Core::InstrumentHistory _instrHist;
			CpiFlash                _calStore;

			CpiFpga _cpiFpga; // Our Fpga.

			Core::InstrumentId      _adapterId;
			Core::IdEeprom          _adaptIdEep;
			unsigned int            _xSlot;

			//----------------------------------------
		private: // Disallow copies of any kind.
			AdapterCPIx(const AdapterCPIx&);
			AdapterCPIx &operator=(const AdapterCPIx&);
		};

		//--------------------------------------------------------------------------
		//--------------------------------------------------------------------------
		// Specialized for boards implemented with the CPIx 
		//  in a native Phoenix format without an AdapterBoard Id.
		class NativeCPIx : public AdapterCPIx {
		public:
			NativeCPIx(const Core::InstrumentInfo&, InstrumentPciFabric&, 
					   CPIxRegisterMapper::StrapMode, CPIxRegisterMapper::BigRemapper *bigBus = NULL, unsigned int xSlot = 2);
			virtual ~NativeCPIx();

			Core::IdEeprom    *findIdEeprom()       { return InstrumentBusSM::findIdEeprom(); }
			const Core::InstrumentId &getId() const { return InstrumentBusSM::getId(); }
			void     print(std::ostream &str) const { InstrumentBusSM::print(str); }

		private: // Disallow copies of any kind.
			NativeCPIx(const NativeCPIx&);
			NativeCPIx &operator=(const NativeCPIx&);
		};
	}
}
