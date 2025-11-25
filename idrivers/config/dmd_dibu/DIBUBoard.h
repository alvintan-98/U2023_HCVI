#pragma once
/*************************************************************************\
* (c) Copyright 2010-2012 LTX-Credence Inc, unpublished work.
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of LTX-Credence.  All use, disclosure, and/or
*   reproduction is prohibited unless authorized in writing by an officer
*   of LTX-Credence.  All Rights Reserved.
\*************************************************************************/
/*! @file
 *
 *  Diamond DIBU Board as a TesterBus::InstrumentModule
 *   This represent the physical structure of the Diamond board
 *    which is then use in the Diamond system, 
 *    via the associate "Instrument" object.
 *
*/
#include "instrument_generic/fpga/JTagFpga.h"
#include "config/infrastructures/DmdInfrastruc/loadboard/LoadBoard.h"
#include "config/infrastructures/InfrastrucSupport/loadboard/LBEepSec.h"
#include "core/instrument_generic/generic/InstrumentBusSM.h"
#include "core/instrument_generic/generic/IdEeprom.h"
#include "core/instrument_generic/spi/SpiBus.h"
#include "core/instrument_generic/eeprom/Eeprom.h"
#include "core/instrument_generic/generic/Instrument.h"
#include "cosmos/cosmlib/silo/SiloFactoryInterface.h"
#include "core/instrument_generic/testsupport/TestHydrant.h"
#include "DIBUI2cBus.h"

namespace LTXC {
namespace Diamond {

		class DIBUBoard : public Core::InstrumentModule {
			// The FPGAs that can be programed for software release updates.
			Core::JTagFpga _BI_Fpga;
			Core::JTagFpga _IC_Fpga;

			Core::RegisterBus &_myBus;

			//--------------------------------------------------------
			// The DIBU does not provide an X-series compatible 8-bit parallel data bus.
			// DIBULbrdBus _lbrdBus;

			// The DIBU provides 2 I2C busses and I2C and SPI serial busses
			// the SW will deal with them using a common data-flow interlock mechanism
			// so the interfaces are only used 1 at a time.
			Cosmos::Mutex _serialBusMutex;

			// The DIBU provides two loadboard I2C interfaces.
			// _i2cBusID accesses an identification (ID) PROM,
			// _12cBusGP is a general purpose user I2C that a customer can use for whatever they wish.
			DIBUI2cBus _i2cBusID; // Id EEPROM
			DIBUI2cBus _i2cBusGP; // General purpose

			// The DIBU provides an SPI interface.
			// SPI interface to give the customer flexibility of devices
			// they can place on the loadboard.
			// DIBUSpiBus _spiBus0; // Loadboard general purpose user SPI interface

			//--------------------------------------------------------
			class LbrdIf : public LoadBoard::HwInterface {
				DIBUBoard  *_parent;
				Core::Instrument *_handler;

				// All methods are accessed via the baseclass.
				bool isLbrdPresent(Core::HWContext &);
				bool isHvAuthorized(Core::HWContext &);
				bool isLbrdPowerOk(Core::HWContext &);
				bool isLbrdPowerEnable(Core::HWContext &);
				bool isCalBusBusy(Core::HWContext &);

				int  lbrdPowerAvailable() const;
				bool lbrdPowerEnable(Core::HWContext&, int pwrMask);
				bool lbrdPowerCheck (Core::HWContext&, int pwrMask);

				void cBitControl(Core::HWContext&, const Cosmos::BitMask&, const Cosmos::BitMask&);
				void cBitStatus (Core::HWContext&, const Cosmos::BitMask&, Cosmos::BitMask&);

				Core::Instrument &getHandler();
				const Core::InstrumentInfo &getProvider() const { return _parent->getInstrInfo(); }
				Core::I2C_Bus &idI2c()      { return _parent->_i2cBusID; }
				Core::I2C_Bus &i2cBus()     { return _parent->_i2cBusGP; }
				Core::SPI_Bus &spiBus()     { return Core::SPI_Bus::getNullBus(); }
				Core::RegisterBus &regBus() { return Core::RegisterBus::getNullBus(); }

			public:
				LbrdIf();
				~LbrdIf();
				void setParent(DIBUBoard &);
				void setHandler(Core::Instrument&);

			private: // Disallow copies of any kind;
				LbrdIf(const LbrdIf &);
				LbrdIf &operator=(const LbrdIf &);
			};
			LbrdIf _lbrdInterface;

		public:
			DIBUBoard(const Core::InstrumentInfo&, Core::RegisterBus&);
			~DIBUBoard();

			LoadBoard::HwInterface &getLbrdIf();

			bool isAlive(Core::HWContext &, std::ostream *str=0) const;

			// One time call after configFinalize to instantiate legacy drivers.
			void instantiateDrivers(Core::InstrumentTypeInfo&);

			bool checkAndClearStatus(Core::TesterBus::ErrorStatus &);

			void addTestRegisters(Core::TestSupport::RegisterSet &) const;
			void addTestHydrants(Core::TestSupport::HydrantSet &) const;
			void constructJtagChains(Core::JTagPort &chain1, Core::JTagPort &chain2);
			void setLbrdHandler(Core::Instrument&);

		private:
			// One time call after FPGA loading to finalize the config.
			void configFinalize(Core::HWContext &, Core::InstrumentConfig::ConfigMode);
			// Initialize / reset our hw.
			void selfInit(Core::HWContext &);
			void selfReset(Core::HWContext &);

			// For system validation checks.
			void proValidateState(Core::HWContext &, Core::InstrumentConfig::SystemState);
			void proStoreStateValues(Core::HWContext &, Core::InstrumentConfig::SystemState);

			// Disallow copies of any kind.
			DIBUBoard(const DIBUBoard&);
			DIBUBoard &operator=(const DIBUBoard&);
		};

} // end namespace Diamond
} // end namespace LTXC
