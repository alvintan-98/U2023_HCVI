#ifndef _ICPISUPPORT_NIGHTHAWK_FRONTEND_MOD_H_
#define _ICPISUPPORT_NIGHTHAWK_FRONTEND_MOD_H_
/*************************************************************************\
* (c) Copyright 2012-2012 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Credence.  All use, disclosure, and/or       *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/
/*! @file
 *
 *   Nighthawk PCIe front-end module.
 *    A 8604 PCIe switch which is used to:
 *     . Isolate the CPU SSC (Spread Spectrum Clock) 
 *     . Provide daisy chain to additional module.
 *     . GPIO used to trigger CPI reload signaling.
 *
*/
#include "config/infrastructures/PhxInfrastruc/configurator/ClaimableDevice.h"
#include "config/infrastructures/PhxInfrastruc/independent/ICpiFabric.h"
#include "instrument_generic/pci/Plx8604.h"
#include "instrument_generic/spi/SpiFlashX25.h"

namespace LTXC {
	namespace ICpiSupport {

		class NightHawkPciFE : public Core::InstrumentModule {
		public:
			//----------------------------------------------------
			// GPIO loadport used by CPI and NightModule to trigger FPGA reload from flash.
			class GpioLoadPort : public Phoenix::CpiFpga::LoadPort {
				Phoenix::CpiShadowSpi _spiBus;
				Core::Plx8604 &_p8604;
				const bool _isCpi; // True if CPI, false for LCRF
			public:
				GpioLoadPort(const Core::InstrumentInfo&, Core::Plx8604&, bool isCpi);
				~GpioLoadPort();
				Core::SPI_Bus &getSpiBus() { return _spiBus; }
				void triggerLoad(Core::HWContext&);
				void finalize(Core::SPI_Bus&);
			private: // Disallow copies of any kind.
				GpioLoadPort(const GpioLoadPort&);
				GpioLoadPort &operator=(const GpioLoadPort&);
			};
		private:
			//----------------------------------------------------
			// 8604 bit-bang SPI interface.
			class P8604_Spi : public Core::SPI_Bus {
				Core::Plx8604 &_p8604;
				Cosmos::Mutex *_mutex;
				int _speed;		 // CurrentSpeed.
				int _mode;		 // CurrentMode.
			public:
				P8604_Spi(Core::Plx8604&);
				~P8604_Spi();

				void finalize(Cosmos::Mutex&);
				Cosmos::Mutex &getMutex() { return *_mutex; }

				void init (Core::HWContext&, int, SpiMode);
				void disable(Core::HWContext&);
				bool hasError(Core::HWContext&, std::string *s=0);
				void write(Core::HWContext&, const unsigned char data[], int, bool);
				void read (Core::HWContext&, unsigned char data[], int, bool);

			private: // Disallow copies of any kind.
				P8604_Spi(const P8604_Spi&);
				P8604_Spi &operator=(const P8604_Spi&);
			};
			//---------------------------------------------------------
			// CPI-SPI_Bus for accessing CPI & LCRF code-flash with Plx8604 GPIO assist.
			class GpioCodeSpi : public Phoenix::CpiSpi {
				Core::Plx8604 &_p8604;
				const bool _isCpi;
			public: 
				GpioCodeSpi(Cosmos::Mutex&, Core::RegisterBus&, Core::Plx8604&,bool isCpi);
				~GpioCodeSpi();
				void init (Core::HWContext&, int, Core::SPI_Bus::SpiMode);
				void disable(Core::HWContext&);
			private: // Disallow copies of any kind.
				GpioCodeSpi(const GpioCodeSpi&);
				GpioCodeSpi &operator=(const GpioCodeSpi&);
			};

			//----------------------------------------------------
			Core::Plx8604                _plxSwitch;
			P8604_Spi                    _bitBangSpi;
		    GpioLoadPort                 _lcrfLoadPort;
			GpioLoadPort                 _cpiLoadPort;
			Phoenix::ICpi::SupportFabric _cpiFabric;
			Core::Plx8604::CfgEeprom     _plxEep;
			Core::SPI_FlashX25           _codeFlash;

		public:
			NightHawkPciFE(const Core::InstrumentInfo&, Phoenix::ClaimablePciDevice&,
						   const Phoenix::ClaimablePciDevice::PciMap&);
			~NightHawkPciFE();

			const std::string &getUniqueId() const { return _codeFlash.getUid(); }      
			Core::Eeprom *findEeprom(const std::string&, std::string*);

			Phoenix::ICpi::SupportFabric &getFabric() { return _cpiFabric; }
			GpioLoadPort           &getLcrfLoadPort() { return _lcrfLoadPort; }
			void finalizeConstruction(Core::SPI_Bus &lcrfSpi);

			bool isAlive(Core::HWContext&, std::ostream *str=0) const;
			bool checkAndClearStatus(Core::TesterBus::ErrorStatus &);
			void displayConfig(Core::HWContext&, std::ostream&, Core::ConfigDisplay::Flags, const std::string&) const;

		private:
			void configFinalize(Core::HWContext &hwc, Core::InstrumentModule::ConfigMode);

			// Initialize / reset our hw.
			void selfInit(Core::HWContext&);
			void selfReset(Core::HWContext&);

			// Disallow copies of any kind.
			NightHawkPciFE(const NightHawkPciFE&);
			NightHawkPciFE &operator=(const NightHawkPciFE&);
		};
	}
}
#endif // _ICPISUPPORT_NIGHTHAWK_FRONTEND_MOD_H_
