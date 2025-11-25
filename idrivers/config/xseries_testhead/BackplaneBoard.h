#pragma once
/*************************************************************************\
* (c) Copyright 2010-2012 Ltx-Credence Inc, unpublished work.
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of Ltx-Credence.  All use, disclosure, and/or
*   reproduction is prohibited unless authorized in writing by an officer
*   of Ltx-Credence.  All Rights Reserved.
\*************************************************************************/

/*! @file
 *
 *  XSeries Backplane (Testhead) Board as a TesterBus::InstrumentModule
 *   This represent the physical structure of the XSeries backplane,
 *   which consists mostly of the eeprom (plus passive components).
 *   It is not used in Phoenix and cannot be placed on an "adapter".
*/
#include "infrastructures/XseriesInfrastruc/databus/SoftwareI2c.h"
#include "infrastructures/XseriesInfrastruc/loadboard/XseriesDutBus.h"
#include "config/infrastructures/InfrastrucSupport/loadboard/LoadBoard.h"

namespace LTXC {
namespace Xseries {

		class BackplaneBoard : public Core::InstrumentModule {

			Core::RegisterBus &_bigBus;
			std::string _systemTypeName; // "CX", "MX20C", etc.

			//--------------------------------------------------------
			// An X-series compatible 8-bit parallel data bus (on the loadboard)
			XseriesDutBus _regBus;

			// The Xseries loadboard has 2 I2C busses (no SPI serial bus)
			// the SW will deal with them using a common data-flow interlock mechanism
			// so the interfaces are only used 1 at a time.
			Cosmos::Mutex _serialBusMutex;

			// These are the 2 I2C busses
			// _i2cBusMain accesses the "Main" Id Eeprom(s)
			// _i2cBusAux  accesses the "Aux" Id Eeprom(s)
			Xseries::SoftwareI2c _i2cBusMain; // Main Id
			Xseries::SoftwareI2c _i2cBusAux;  // Aux Id

			// The Xseries loadboard does not have an SPI interface.
			// Core::SPI_Bus _spiBus0; // Loadboard general purpose user SPI interface

			//--------------------------------------------------------
			class LbrdIf : public CommonSys::LoadBoard::HwInterface {
				BackplaneBoard  *_parent;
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

				// Xseries loadboards do not have CBIT's, but these are mandatory (pure virtual)
				void cBitControl(Core::HWContext&, const Cosmos::BitMask&, const Cosmos::BitMask&) {};
				void cBitStatus (Core::HWContext&, const Cosmos::BitMask&, Cosmos::BitMask&) {};

				Core::Instrument &getHandler();
				const Core::InstrumentInfo &getProvider() const { return _parent->getInstrInfo(); }

				Core::I2C_Bus &idI2c()    {
					return _parent->_i2cBusMain;
				}
				Core::I2C_Bus &i2cBus()     { 
					return _parent->_i2cBusAux;
				}
				Core::SPI_Bus &spiBus()     { 
					return Core::SPI_Bus::getNullBus();
				}
				Core::RegisterBus &regBus() { 
					return _parent->_regBus;
				}

			public:
				LbrdIf();
				~LbrdIf();
				void setParent(BackplaneBoard &par);
				void setHandler(Core::Instrument&);

			private: // Disallow copies of any kind;
				LbrdIf(const LbrdIf &);
				LbrdIf &operator=(const LbrdIf &);
			};
			LbrdIf _lbrdInterface;

		public:
			// Constructor and Destructor
			BackplaneBoard(const Core::InstrumentInfo&, Core::RegisterBus &bigBus);
			~BackplaneBoard();


			CommonSys::LoadBoard::HwInterface &getLbrdIf();
			void setLbrdHandler(Core::Instrument&);

			bool isAlive(Core::HWContext&, std::ostream *str=0) const;

			// One time call after configFinalize to instantiate legacy drivers.
			void instantiateDrivers();

			bool checkAndClearStatus(Core::TesterBus::ErrorStatus&);

			void addTestRegisters(Core::TestSupport::RegisterSet&) const;
			void addTestHydrants(Core::TestSupport::HydrantSet&) const;
			void constructJtagChain(Core::JTagPort&);

		private:
			// One time call after FPGA loading to finalize the config.
			void configFinalize(Core::HWContext&, Core::InstrumentConfig::ConfigMode);
			// Initialize / reset our hw.
			void selfInit(Core::HWContext&);
			void selfReset(Core::HWContext&);

			// For system validation checks.
			void proValidateState(Core::HWContext&, Core::InstrumentConfig::SystemState);
			void proStoreStateValues(Core::HWContext&, Core::InstrumentConfig::SystemState);

			// Disallow copies of any kind.
			BackplaneBoard(const BackplaneBoard&);
			BackplaneBoard &operator=(const BackplaneBoard&);
		};

} // end namespace Xseries
} // end namespace LTXC
