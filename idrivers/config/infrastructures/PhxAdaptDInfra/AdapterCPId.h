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
 *  Phoenix CPId implementation of the Instrument Bus / StatusMonitor interface.
 *
*/
#include "instrument_generic/generic/InstrumentBusSM.h"
#include "instrument_generic/generic/IdEeprom.h"
#include "instrument_generic/generic/InstrumentHistory.h"
#include "instrument_generic/jtag/JTagMaster.h"
#include "instrument_generic/i2c/I2cEepromT1.h"
#include "testerbus/instrument/InstrumentBase.h"
#include "instrument_generic/pci/Plx8112.h"
#include "instrument_generic/spi/SpiEeprom.h"
#include "instrument_generic/spi/SpiFlashX25.h"
#include "config/infrastructures/PhxInfrastruc/databus/CpiEep.h"
#include "config/infrastructures/PhxInfrastruc/databus/CpiI2c.h"
#include "config/infrastructures/PhxInfrastruc/databus/CpiJTagPort.h"
#include "config/infrastructures/PhxInfrastruc/databus/CpiRegisterBus.h"
#include "config/infrastructures/PhxInfrastruc/databus/CpiSpi.h"
#include "CPIdEvents.h"

namespace LTXC
{
	namespace Phoenix {

		namespace CpidSeg0_Mirror {
			XDB__REG_STRING_TYPE OVALL_ERR  = "SEG0_OVAL_ERR";   // Overall error indicator for SEG0.
			XDB__REG_STRING_TYPE TOUT_STAT  = "SEG0_TOUT_STAT";  // Seg0 had an access timeout.
			XDB__REG_STRING_TYPE INT_WCHDOG = "SEG0_INT_WCHDOG"; // Interupt swarm detected.
			XDB__REG_STRING_TYPE PTIFC_ERR  = "SEG0_PTIFC_ERR";  // PTP Interface Error.
			XDB__REG_STRING_TYPE PTBEN_ERR  = "SEG0_PTBEN_ERR";  // PTP Byte Enable Error.
			XDB__REG_STRING_TYPE PTENA_STAT = "SEG0_PTENA_STAT"; // PTP Log enabled.
			XDB__REG_STRING_TYPE PTTRG_STAT = "SEG0_PTTRG_STAT"; // PTP Log triggered.
			XDB__REG_STRING_TYPE POCMD_ERR  = "SEG0_POCMD_ERR";  // POA Bad command recieved.
			XDB__REG_STRING_TYPE POARB_ERR  = "SEG0_POARB_ERR";  // POA Arbitrator Error
			XDB__REG_STRING_TYPE POABT_ERR  = "SEG0_POABT_ERR";  // POA PCI Abort Error.
			XDB__REG_STRING_TYPE POETE_STAT = "SEG0_POETE_STAT"; // POA Early-Termination-End detection status.
			XDB__REG_STRING_TYPE POENA_STAT = "SEG0_POENA_STAT"; // POA Log enabled.
			XDB__REG_STRING_TYPE POTRG_STAT = "SEG0_POTRG_STAT"; // POA Log triggered.
			XDB__REG_STRING_TYPE EVLNK_ERR  = "SEG0_EVLNK_ERR";  // Event LinkErr detected.
			XDB__REG_STRING_TYPE EVCHK_ERR  = "SEG0_EVCHK_ERR";  // Event CheckErr detected.
			XDB__REG_STRING_TYPE EVADN_STAT = "SEG0_EVADN_STAT"; // Event allDone signal detected.
			XDB__REG_STRING_TYPE EVALC_STAT = "SEG0_EVALC_STAT"; // Event all plls locked.
			XDB__REG_STRING_TYPE EVPLC_STAT = "SEG0_EVPLC_STAT"; // Event internal pll locked.
		}

		namespace CpidSeg_Mirror {
			XDB__REG_STRING_TYPE SEG_ERR  = "CPID_SEG_ERR";  // An error on the Seg interface.
			XDB__REG_STRING_TYPE CAL_BUSY = "CPID_CAL_BUSY"; // The CAL circuit is busy.
			XDB__REG_STRING_TYPE RA_ERR   = "CPID_RA_ERR";   // ReadAssist has an error.
			XDB__REG_STRING_TYPE RA_BUSY  = "CPID_RA_BUSY";  // ReadAssist is busy.
		}

		class AdapterCPId : public Core::InstrumentBusSM {
		public:
			AdapterCPId(const Core::InstrumentInfo&, InstrumentPciFabric&, Core::RegisterBus &dmdBus, 
						bool fixedClk=true); // ClkRef50 or fixed. Default is fixed. DPIN uses Variable ClkRef.
			virtual ~AdapterCPId();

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
			Core::RegisterBus &getDmdBus() { return _dmdBus; }

			bool checkAndClearStatus(Core::TesterBus::ErrorStatus&);

			InstrumentPciFabric &getPciFabric();

			// Instanciation support. Issue exceptions once set/allocated.
			Core::SPI_Bus &allocateSpiPort(int portId);

			void establishDBusSM(Core::InstrumentBusSM&);
			void assignDmdBus(Core::InstrumentModule&);
			virtual void finalizeConstruction();
			void initializeMirror(Core::HWContext&, bool instReady);

			// Ita driver instanciation, call once per Instrument TYPE.
			void instantiateDrivers(Core::InstrumentTypeInfo&);

			const Core::InstrumentId &getId() const { return _adapterId; }
			Core::IdEeprom *findIdEeprom()  { return &_adaptIdEep; }
			bool validId(Core::HWContext&);

			Core::Eeprom *findEeprom(const std::string&, std::string *fillList=0);

			void powerOnReset(Core::HWContext&);

			// Begin of HwProbe, validate JTag chains, will determine Hw existence.
			virtual void validateJTag(Core::HWContext&);
			void busConfig(Core::InstrumentConfig::ConfigMode);
			void initBus(const Cosmos::BitMask &seg1, const Cosmos::BitMask &dmd);

			void addTestRegisters(Core::TestSupport::RegisterSet&) const;
			void addTestHydrants(Core::TestSupport::HydrantSet&) const;
			void getThreadableRsrcTable(Core::InstrumentBase::ThreadableRsrcTable&);

			void displayExtra(Core::HWContext&, std::ostream &str, 
							  Core::ConfigDisplay::Flags, const std::string&) const;

			void updateSegRegTbl(int segId, const XDB::RegisterTable &); // SegId 0-1.
			void updateDmdRegTbl(const XDB::RegisterTable &);

			void print(std::ostream&) const;

			//-----------------------------------------------------------------------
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

			//----------------------------------------
			// CPId hard-wired to use 32bit access since it sits on a 32bit PCI bus.
			//  64bit access inc's the address in the PCI bridge device for upper word.
			class CPIdRegBus : public CpiRegBus {
			public:
				CPIdRegBus(const Core::InstrumentInfo &iInfo, int id, 
						   InstrumentPciFabric&, const XDB::RegisterTable &);
				~CPIdRegBus();
				void write64(unsigned int hwaddr, Cosmos::ulong64 value);
				Cosmos::ulong64 read64(unsigned int hwaddr);
			private: // Disallow copying of any type.
				CPIdRegBus(const CPIdRegBus&);
				CPIdRegBus &operator=(const CPIdRegBus&);
			};
			//----------------------------------------

			// The loadPort for the Diamond BI, containing both the loadAssist and register bus
			class LoadPort : public Core::Fpga::LoadAssist {
			        Core::RegisterBus &_segBus;

			public:
				LoadPort(Core::RegisterBus &segBus) : Core::Fpga::LoadAssist(), _segBus(segBus) {};
				virtual ~LoadPort() {};
				void triggerLoad(Core::HWContext &hwc);

			private: // Disallow copies of any kind.
				LoadPort(const LoadPort&);
				LoadPort &operator=(const LoadPort&);
			};

			Core::Fpga::LoadAssist &getLoadPort() { return _BILoadPort; }
			//----------------------------------------

			void definePollerPrioritizer(CpiRegBus::PollerPrioritizer&);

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
			// Page1 JTag Port support.
			class Seg1JTagPort : public CpiJTagPort {
				unsigned int _calcFunc(unsigned int func) const;
			public:
				Seg1JTagPort(Core::JTagMaster &jTagMaster, int portId, 
							  const std::string &name, Core::RegisterBus&);
				~Seg1JTagPort();
			private: // Disallow copies of any kind
				Seg1JTagPort(const Seg1JTagPort&);
				Seg1JTagPort &operator=(const Seg1JTagPort&);
			};

			Core::InstrumentBusSM *_dBusSM; // The adapted instrument Bus object.

			BusAccess *_busAccess; 
			Core::RegisterBus &_segBus0; // Registered version of bus, could be shadowed.
			Core::RegisterBus &_segBus1;

			Cosmos::BitMask _dmdBusMask;
			Core::RegisterBus  &_dmdBus;

			Core::PciConfigBus _pciCfgBus; // Regbus access mechansim to the CPId configSpace.

			Core::Plx8112      _pcieBridge; // The 8112 providing the PCIe bridge.


			CPIdEvents _eventLink; // Event Link control for slot.

			//----------------------------------------
			Cosmos::Mutex _serialMutexS1;
			// Various busses supplied by Seg1.
			CpiI2c _i2cPort0;
			CpiI2c _i2cPort1;
			CpiI2c _i2cPort2;

			CpiSpi _spiPort0; // Spi ports are per-device not a bus like I2c/JTag.
			CpiSpi _spiPort1;
			CpiSpi _spiPort2;
			std::vector<CpiSpi*> _availSpi; // List of available Spi Ports.

			Core::JTagMaster _jtagMasterA; // Seg1-Page0 JTag controller
			CpiJTagPort      _jtagPortA0; // Internal chain 0
			CpiJTagPort      _jtagPortA1; // Internal chain 1

			Core::JTagMaster _jtagMasterB; // Seg1-Page1 JTag controller
			Seg1JTagPort     _jtagPortB0; // Umbillical chain 0 for adapted board.
			Seg1JTagPort     _jtagPortB1; // Umbillical chain 1 for adapted board.

			//----------------------------------------
			// The common devices required by the CPI.
			Core::I2C_EepromT1 _brdIdEep;
			Core::SPI_FlashX25 _dataFlash;
			Core::SPI_FlashX25 _codeFlash;

			Core::IdEeprom          _instIdEep;
			Core::InstrumentHistory _instrHist;
			CpiFlash                _calStore;

			CpiFpga _cpiFpga;	// Our Fpga.

			Core::InstrumentId _adapterId; // Id for the adapterBoard.
			Core::IdEeprom     _adaptIdEep;

			//----------------------------------------
			// The 8112 SpiBus and config eeprom.
			Core::Plx8112::Spi _spi8112;
			Core::SPI_Eeprom   _cfg8112;

			//----------------------------------------
			// The BI Load Assist
			LoadPort _BILoadPort;
			bool _fixedClk;

			//----------------------------------------
		private: // Disallow copies of any kind.
			AdapterCPId(const AdapterCPId&);
			AdapterCPId &operator=(const AdapterCPId&);
		};
	}
}
