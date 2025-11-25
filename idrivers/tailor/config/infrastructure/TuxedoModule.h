#pragma once
/*************************************************************************\    
* (c) Copyright 2015-2015 XCerra Inc, unpublished work.                   *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of XCerra.  All use, disclosure, and/or         *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of XCerra.  All Rights Reserved.                                      *
\*************************************************************************/    
/*! @file
 *
 *   TuxedoModule for the Tailor instrument.
 *    This controls / monitors the power for a tailor based instrument.
 *    It also contains the front-end PCIe switch / USB host, 
 *    The parent TailorInstrument owns the CPIn.
 *
*/
#include "config/infrastructures/PhxInfrastruc/databus/CPInModule.h"
#include "core/testerbus/hwaccess/RegisterBus.h"
#include "core/instrument_generic/jtag/JTagPort.h"
#include "cosmos/cosmlib/thread_support/AsyncFifo.h"
#include "cosmos/cosmlib/array/ArrayDefinitions.h"
#include "core/instrument_generic/jtag/JTagAccess.h"
#include "cosmos/cosmlib/bitmask/BitMask.h"
#include "cosmos/cosmlib/exception/Exceptions.h"
#include "core/testerbus/instrument/InstrumentInfo.h"
#include "cosmos/cosmlib/numeric/AutoValues.h"
#include "cosmos/cosmlib/thread_support/Mutex.h"
#include "cosmos/cosmlib/token/Token.h"
#include "cosmos/cosmlib/string_util/PooledString.h"
#include "core/instrument_generic/testsupport/TestHydrant.h"
#include "instrument_generic/pci/Plx8604.h"
#include "instrument_generic/usb/USB_TI73x0.h"
#include "TailorHwInterface.h"

namespace LTXC {
	namespace Tailor {

        class TuxedoModule : public Core::InstrumentModule {
			Core::Plx8604                _plxSwitch;
			Core::Plx8604::CfgEeprom     _plxEep;

			Core::TI_USBHost             _usbHost;
			Core::TI_USBHost::CfgEeprom  _usbEep;

            Core::InstrumentId _tuxId;  // Tuxedo ID, used when instrument is a BowTie or TopHat
            Core::IdEeprom    *_idEep;  // IdEeprom programmer from CPI.

            //------------------------------------------------------------
            class BowTieInterface : public TailorHwInterface {
                TuxedoModule      &_parent;
                Phoenix::CPInModule &_cpi;
                TailorHwInterface *_layered;
                Core::SPI_Bus  &_spi1; // Spi buss's are allocated 1 time at instantiation time.
                Core::SPI_Bus  &_spi2;

            public:
                BowTieInterface(TuxedoModule&, Phoenix::CPInModule&);
                ~BowTieInterface();

                void registerLayeredInterface(TailorHwInterface&);
                TailorHwInterface &getLayeredInterface();

                double measTemp(Core::HWContext&, int i=0);
                double adcPowerMeas(Core::HWContext&, const std::string&);

                const Core::InstrumentInfo &parentInstrInfo();
                Core::RegisterBus &getRegisterBus();
                Core::I2C_Bus    &getI2cBus(int idx=0);
                Core::SPI_Bus    &getSpiBus(int idx=0);
                Core::JTagPort &getJTagPort(int idx=0);
                Core::USB_Port  &getUsbPort(int idx=0);
                int numI2cBuses()  const;
                int numSpiBuses()  const;
                int numJTagPorts() const;
                int numUsbPorts()  const;

                void connectToCalBus(Core::HWContext&, bool, unsigned int);

            private: // Disallow copies of any kind.
                BowTieInterface(const BowTieInterface&);
                BowTieInterface &operator=(const BowTieInterface&);
            };

            BowTieInterface _bowTieItf;
	    
            //------------------------------------------------------------

		public:
			TuxedoModule(const Core::InstrumentInfo&, Phoenix::InstrumentPciFabric&, Phoenix::CPInModule&);
			~TuxedoModule();

			void finalizeConstruction(Core::IdEeprom*, const Core::InstrumentId&);

			TailorHwInterface &getBowTieHwItf(); // Interface given to bowTie for construction.

			const Core::InstrumentId &getId() const;
			Core::IdEeprom *findIdEeprom();
			bool validId(Core::HWContext&);

			void configFinalize(Core::HWContext&, Core::InstrumentModule::ConfigMode);
			void selfReset(Core::HWContext&);

			bool isAlive(Core::HWContext&, std::ostream *str=0) const;
			bool checkAndClearStatus(Core::TesterBus::ErrorStatus &);
			void displayConfig(Core::HWContext&, std::ostream&, Core::ConfigDisplay::Flags, const std::string&) const;

		private: // Disallow copies of any kind.
			TuxedoModule(const TuxedoModule&);
			TuxedoModule &operator=(const TuxedoModule&);
		};
	}
}
