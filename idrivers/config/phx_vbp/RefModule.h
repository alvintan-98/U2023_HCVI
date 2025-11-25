#pragma once
/*************************************************************************\    
* (c) Copyright 2010-2010 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
/*! @file
 *
 *  VBP_Instrument REF_Module
 *    The config object for the reference card control fpga on the VBP.
 *     This FPGA is responsible to control the cal bus relays and DDS control 
 *     and monitor the system fans.
 *
 *
*/
#include "core/instrument_generic/generic/Instrument.h"
#include "instrument_generic/generic/InstrumentBusSM.h"
#include "instrument_generic/generic/InstrumentHistory.h"
#include "core/instrument_generic/fpga/JTagFpga.h"
#include "core/instrument_generic/spi/SpiFlashX25.h"
#include "core/instrument_generic/generic/IdEeprom.h"
#include "core/instrument_generic/i2c/I2cEepromT1.h"
#include "instrument_generic/i2c/I2cTempLM75.h"
#include "config/infrastructures/PhxInfrastruc/databus/CpiSpi.h"
#include "config/infrastructures/PhxInfrastruc/databus/CpiEep.h"
#include "ModI2cBus.h"

namespace LTXC
{
	namespace Phoenix {
		class RefModule : public Core::InstrumentModule {
	                class RefSpi : public CpiSpi {
	                protected:
			        virtual unsigned int _calcSpeed(int speed);

		          public:
				RefSpi(Cosmos::Mutex&, int portId, const std::string &name, Core::RegisterBus&);
				virtual ~RefSpi();

				void read (Core::HWContext&, unsigned char data[], int, bool);
				void blockWrite(Core::HWContext &cxt,
						const unsigned char wcmd[], int cmdSize,
						const unsigned char data[], int size) {
				  write(cxt, wcmd, cmdSize, true); // No DMA, break it up.
				  write(cxt, data, size, false);
				}
				void blockRead(Core::HWContext &cxt,
					       const unsigned char wcmd[], int cmdSize,
					       unsigned char data[], int size) {
				  write(cxt, wcmd, cmdSize, true); // No DMA, break it up.
				  read (cxt, data, size, false); 
				}

	                  private: // Disallow copies of any kind.
				RefSpi(const RefSpi&);
				RefSpi &operator=(const RefSpi&);
	                };

			Core::JTagFpga     _myFpga;
			Core::RegisterBus  &_myBus;
			Cosmos::Mutex _serialBusMutex;

			// The VTRef FPGA provides one I2C interface to the power sequencer module.
			ModI2cBus _i2cBus; // Power sequencer
			RefSpi    _spiBus; // CAL EEPROM SPI bus
			Core::SPI_FlashX25 _dataFlash;
			Core::I2C_LM75TempSensor _hotTemp; // hot air exit temp

		public:
			RefModule(const Core::InstrumentInfo&, Core::RegisterBus&, Core::I2C_Bus&, Core::JTagPort&);
			~RefModule();
			void finalizeConstruction();

			bool validId(Core::HWContext&) { return true; }
			void setJTagDev(Core::JTagDevice*);
			static const Core::JTagDevice::DevControl &getJTagDevControl();

			bool isAlive(Core::HWContext&, std::ostream *str=0) const;

			bool checkAndClearStatus(Core::TesterBus::ErrorStatus&);

			void addTestRegisters(Core::TestSupport::RegisterSet&) const;
			void addTestHydrants(Core::TestSupport::HydrantSet&) const;
			double getTemp(Core::HWContext&, bool hot=true) const;
			bool hasTemp(bool hot=true) const { return hot; } // Only one sensor
			// One time call after FPGA loading to finalize the config.
			void configFinalize(Core::HWContext&, Core::InstrumentConfig::ConfigMode);

		private:
			// Disallow copies of any kind.
			RefModule(const RefModule&);
			RefModule &operator=(const RefModule&);
		};

		class RefInstr : public Core::Instrument {
			// Dummy Bus module, returns a NullBus.
			class BusModule : public Core::InstrumentBusSM {
				Core::EventLink _eLink;
				Core::RegisterBus &_segBus;
			public:
				BusModule(Core::InstrumentInfo&, Core::RegisterBus&);
				~BusModule();

				Core::RegisterBus &getAssignedRegBus(int) { return _segBus; };
				Core::EventLink &getEventLink() { return _eLink; }

				// A RefInstr Bus Module is always alive and has no errors.
				bool isAlive(Core::HWContext&, std::ostream *str=0) const { return true; }
				bool checkAndClearStatus(Core::TesterBus::ErrorStatus&) { return false; }
				void busInit () {}

			private: // Disallow copies of any kind.
				BusModule(const BusModule&);
				BusModule &operator=(const BusModule&);
			};

			BusModule               _myBus;
			Core::I2C_EepromT1      _refEep;
			enum eeDefines { IdSize=256, ScratchStart=0, ScratchSize=IdSize,
							 IdStart=ScratchSize, HistoryStart=IdStart+IdSize };
			Core::EepromSection     _refDiag;
			Core::IdEeprom          _refId;
			Core::InstrumentHistory _refHist;
			RefModule               _refMod;
			const std::string       &_installDir;

		public:
			RefInstr(const Core::InstrumentId&, Core::RegisterBus&, Core::I2C_Bus&, Core::JTagPort&, const std::string &installDir);
			~RefInstr();

			Core::IdEeprom *findIdEeprom() { return &_refId; }
			bool validId(Core::HWContext&) { return true; }
			Core::Eeprom *findEeprom(const std::string&, std::string*);

			int    getResourceSpaceSize() const { return 0; }
			void getThreadableRsrcTable(ThreadableRsrcTable &threadRsrcs) {}
			bool checkAndClearStatus(Core::TesterBus::ErrorStatus&);
			static const Core::InstrumentId &getDefaultId();
			const std::string &getInstallDir() const;
			const std::string &getFactoryName() const;

			void hwProbe (Core::HWContext&);
			void instantiateDrivers();

			void initialize(Core::HWContext&);
			void fullReset (Core::HWContext&);
			void fastReset (Core::HWContext&);

	        protected:
			// Handle powerOn reset special to perform DDS / clock reset.
			void powerOnReset(Core::HWContext&);
			void configFinalize(Core::HWContext&, Core::InstrumentConfig::ConfigMode);
			void selfInit (Core::HWContext&);
			void selfReset(Core::HWContext&);

		private:
			// Disallow copies of any kind.
			RefInstr(const RefInstr&);
			RefInstr &operator=(const RefInstr&);
		};

	}
}
