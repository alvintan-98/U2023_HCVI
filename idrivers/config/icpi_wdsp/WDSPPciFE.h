#pragma once
/*************************************************************************\
* (c) Copyright 2019      Cohu Inc,         unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.      All use, disclosure, and/or       *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Cohu.          All Rights Reserved.                                *
\*************************************************************************/
/*! @file
 *
 *   WDSP_DIG PCIe front-end module.
 *    A 8724 PCIe switch which is used to:
 *     . Isolate the CPU SSC (Spread Spectrum Clock) 
 *     . Provide fanout to DirectLink high speed data port direct to Sailboat
 *     . GPIO used to trigger CPI reload signaling.
 *
*/
#include "instrument_generic/generic/InstrumentModule.h"
#include "config/infrastructures/PhxInfrastruc/configurator/ClaimableDevice.h"
#include "config/infrastructures/PhxInfrastruc/independent/ICpiFabric.h"
#include "config/infrastructures/PhxInfrastruc/databus/CpiSpi.h"
#include "instrument_generic/pci/Plx8724.h"
#include "instrument_generic/spi/SpiFlashX25.h"

namespace LTXC {
	namespace WDSP_DIG {

		class WDSPPciFE : public Core::InstrumentModule {
		public:
			//----------------------------------------------------
			// GPIO loadport used by Wdsp to trigger FPGA reload from flash.
			class GpioLoadPort : public Phoenix::CpiFpga::LoadPort {
				Core::SPI_Bus &_spiBus;
				Core::Plx8724 &_p8724;
			public:
				GpioLoadPort(Core::Plx8724&, Core::SPI_Bus&);
				~GpioLoadPort();
				Core::SPI_Bus &getSpiBus() { return _spiBus; }
				void triggerLoad(Core::HWContext&);
			private: // Disallow copies of any kind.
				GpioLoadPort(const GpioLoadPort&);
				GpioLoadPort &operator=(const GpioLoadPort&);
			};
		private:
			//----------------------------------------------------
			// 8724 bit-bang SPI interface.
			class P8724_Spi : public Core::SPI_Bus {
				Core::Plx8724 &_p8724;
				Cosmos::Mutex &_mutex;
				int _speed;		 // CurrentSpeed.
				int _mode;		 // CurrentMode.
			public:
				P8724_Spi(Core::Plx8724&, Cosmos::Mutex&);
				~P8724_Spi();

				void finalize(Cosmos::Mutex&);
				Cosmos::Mutex &getMutex() { return _mutex; }

				void init (Core::HWContext&, int, SpiMode);
				void disable(Core::HWContext&);
				bool hasError(Core::HWContext&, std::string *s=0);
				void write(Core::HWContext&, const unsigned char data[], int, bool);
				void read (Core::HWContext&, unsigned char data[], int, bool);

			private: // Disallow copies of any kind.
				P8724_Spi(const P8724_Spi&);
				P8724_Spi &operator=(const P8724_Spi&);
			};
			//---------------------------------------------------------
			Cosmos::Mutex                _mutex;
			Core::Plx8724                _plxSwitch;
			P8724_Spi                    _bitBangSpi;
			GpioLoadPort                 *_cpiLoadPort;
			Phoenix::ICpi::SupportFabric *_cpiFabric;
			Core::Plx8724::CfgEeprom     _plxEep;
			Core::SPI_FlashX25           _codeFlash;

		public:
			WDSPPciFE(const Core::InstrumentInfo&, Phoenix::ClaimablePciDevice*,
						   const Phoenix::ClaimablePciDevice::PciMap* = 0, Phoenix::InstrumentPciFabric* = 0);
			~WDSPPciFE();

			const std::string &getUniqueId() const { return _codeFlash.getUid(); }      
			Core::Eeprom *findEeprom(const std::string&, std::string*);

			Phoenix::ICpi::SupportFabric &getFabric() { return *_cpiFabric; }
			void finalizeConstruction();

			bool isAlive(Core::HWContext&, std::ostream *str=0) const;
			bool checkAndClearStatus(Core::TesterBus::ErrorStatus &);
			void displayConfig(Core::HWContext&, std::ostream&, Core::ConfigDisplay::Flags, const std::string&) const;

		private:
			void configFinalize(Core::HWContext &hwc, Core::InstrumentModule::ConfigMode);

			// Initialize / reset our hw.
			void selfInit(Core::HWContext&);
			void selfReset(Core::HWContext&);

			// Disallow copies of any kind.
			WDSPPciFE(const WDSPPciFE&);
			WDSPPciFE &operator=(const WDSPPciFE&);
		};
	}
}
