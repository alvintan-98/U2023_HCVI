#pragma once
/*************************************************************************\
* (c) Copyright 2010-2015 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Credence.  All use, disclosure, and/or       *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/
/*! @file
 *
 *  Phoenix SDU implementation of the System DUT Utility Module.
 *
*/
#include "instrument_generic/fpga/JTagFpga.h"
#include "config/infrastructures/PhxInfrastruc/databus/CpiSpi.h"
#include "config/infrastructures/PhxInfrastruc/loadboard/LoadBoard.h"
#include "SDUI2cBus.h"
#include "SDULbrdBus.h"

namespace LTXC {
	namespace Phoenix {

		namespace SduCtl_Mirror {
			XDB__REG_STRING_TYPE LBRD_DETECT = "LBRD:DETECT"; // Loadboard detected status item.
			XDB__REG_STRING_TYPE LBRD_HVAUTH = "LBRD:HVAUTH"; // Loadboard detected status item.
		}

		class SDUModule : public Core::InstrumentModule {
			Core::JTagFpga     _myFpga;
			Core::RegisterBus &_myBus;

			//--------------------------------------------------------
			// The SDU FPGA supports an X-series compatible 8-bit parallel data bus.
			// This is a general purpose bus that can connect to a custom device
			// on the loadboard. This allows for the expansion of the CBITs or
			// other functionality that a customer may wish to add.
			SDULbrdBus _lbrdBus;

			// The I2C and SPI serial busses are both on the same segment so
			// the SW will deal with them using a common data-flow interlock mechanism
			// so the interfaces are only used 1 at a time.
			Cosmos::Mutex _serialBusMutex;

			// The SDU FPGA provides two loadboard I2C interfaces.
			// One specific purpose bus for access to an identification (ID) PROM,
			// and another general purpose user I2C that a customer can use for whatever they wish.
			SDUI2cBus _i2cBus0; // Id EEPROM
			SDUI2cBus _i2cBus1; // General purpose

			class LbrdSpi : public CpiSpi {
			public:
			        LbrdSpi(Cosmos::Mutex&, int portId, const std::string &name, Core::RegisterBus&);
				virtual ~LbrdSpi();

			protected:
			        // The CPI SPI module is re-used on multiple FPGAs with various speeds.
			        // The _calcSpeed method allows for this common class to be used with all.
			        // The available speeds for the SDU Loadboard SPI are:
			        // register value : speed
			        //             0 : 3.125MHz
			        //             1 : 6.25MHz
			        //             2 : 12.5MHz
			        //             3 : 1.5625MHz
			        virtual unsigned int _calcSpeed(int speed);
			private: // Disallow copies of any kind.
			        LbrdSpi(const LbrdSpi&);
				LbrdSpi &operator=(const LbrdSpi&);
			};

			// The SDU FPGA will provide a general purpose 4-bit user
			// SPI interface to give the customer flexibility of devices
			// they can place on the loadboard.
			LbrdSpi _spiBus0; // Loadboard general purpose user SPI interface

			//--------------------------------------------------------
			class LbrdIf : public LoadBoard::HwInterface {
				SDUModule  *_parent;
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

                bool isDutSiteEnableOn(Core::HWContext&);
                DutSiteForce setDutSiteEnable(Core::HWContext&, DutSiteForce);

				Core::Instrument &getHandler();
				const Core::InstrumentInfo &getProvider() const { return _parent->getInstrInfo(); }
				Core::I2C_Bus &idI2c()      { return _parent->_i2cBus0; }
				Core::I2C_Bus &i2cBus()     { return _parent->_i2cBus1; }
				Core::SPI_Bus &spiBus()     { return _parent->_spiBus0; }
				Core::RegisterBus &regBus() { return _parent->_lbrdBus; }

			public:
				LbrdIf();
				~LbrdIf();
				void setParent(SDUModule &);
				void setHandler(Core::Instrument&);

			private: // Disallow copies of any kind;
				LbrdIf(const LbrdIf &);
				LbrdIf &operator=(const LbrdIf &);
			};
			LbrdIf _lbrdInterface;

			// registered mirrored status used in checkStatus interface.
			Core::HwStatus::ItemPtr _iStatusErr;
			Core::HwStatus::ItemPtr _iStatusLbrdDetect;
			Core::HwStatus::ItemPtr _iStatusLbrdHvauth;
			Core::HwStatus::ItemPtr _iStatusLbrdPwrOk;
			Core::HwStatus::ItemPtr _iStatusLbrdPwrEna;
			Core::HwStatus::ItemPtr _iStatusCalBusBsy;

		public:
			SDUModule(const Core::InstrumentInfo &, Core::RegisterBus &);
			~SDUModule();
			void finalizeConstruction();

			LoadBoard::HwInterface &getLbrdIf();

			bool isAlive(Core::HWContext &, std::ostream *str=0) const;

			bool checkAndClearStatus(Core::TesterBus::ErrorStatus &);

			void addTestRegisters(Core::TestSupport::RegisterSet &) const;
			void addTestHydrants(Core::TestSupport::HydrantSet &) const;

			void setJTagDev(Core::JTagDevice*);
			static const Core::JTagDevice::DevControl &getJTagDevControl();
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
			SDUModule(SDUModule const &);
			SDUModule &operator=(SDUModule const &);
		};
	}
}
