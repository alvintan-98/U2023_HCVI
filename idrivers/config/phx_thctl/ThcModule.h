#ifndef _PHOENIX_THCTL_THC_MODULE_H_
#define _PHOENIX_THCTL_THC_MODULE_H_
/*************************************************************************\    
* (c) Copyright 2010-2010 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
/*! @file
 *
 *  THCTL_Instrument THC_Module
 *    The config object for the THC control fpga on the THCTL.
 *     This FPGA is responsible to control the IMA-Module 
 *     power and monitor the system tempature status.
 *
 *    THC fpga as an embedded config EEprom handled transparently.
 *
*/
#include "instrument_generic/spi/SpiFlashXilinx.h"
#include "config/infrastructures/PhxInfrastruc/configurator/ThcSlotLoadPort.h"
#include "config/infrastructures/PhxInfrastruc/databus/CPInModule.h"

namespace LTXC
{
	namespace Phoenix {
		class ThctlImaFabric;

		class ThcModule : public Core::InstrumentModule {

			// The loadPort for the CPI, containing both the loadAssist and SPI bus to the flash.
			class LoadPort : public Core::Fpga::LoadAssist {
			        Core::RegisterBus &_thBus;
			public:
				LoadPort(Core::RegisterBus &myBus) : _thBus(myBus) { }
				virtual ~LoadPort() { }
				void triggerLoad(Core::HWContext &hwc) { 	// Issue a reset on our external interface, Not the HW / Instrument itself.
				  static_cast<CpiRegBus&>(_thBus.wrappedBus()).resetExternalInterface(hwc.getRegister());
				}
			private: // Disallow copies of any kind.
				LoadPort(const LoadPort&);
				LoadPort &operator=(const LoadPort&);
			};

			// The loadPort for the CPI, containing both the loadAssist and SPI bus to the flash.
			class ThcFpga : public Core::JTagFpga {
			        Core::Fpga::LoadAssist &_loadPort;
			public:
				ThcFpga(const Core::InstrumentInfo &iInfo, const std::string &name, LoadPort &ldPort) :
				  Core::JTagFpga(iInfo, name),
				  _loadPort(ldPort) { }
				virtual ~ThcFpga() { }
				virtual Core::Fpga::LoadAssist *getLoadAssist() const { return &_loadPort; }

			private: // Disallow copies of any kind.
				ThcFpga(const ThcFpga&);
				ThcFpga &operator=(const ThcFpga&);
			};

			Core::RegisterBus &_myBus;
			LoadPort _ldPort;
			ThcFpga     _myFpga;
			ThctlImaFabric    *_imaFabric;
			// registered mirrored status used in checkStatus interface.
			Core::HwStatus::ItemPtr _iStatusErr;
			Core::SpiFlash* _codeFlash;
			ThcSlotLoadPort _thcLoadPort;
			Core::SpiFlashFpga* _spiFpga;
			bool _isThctl3;

		public:
			ThcModule(Core::InstrumentInfo&, Core::RegisterBus&, bool isThctl3);
			~ThcModule();

			void establishImaFabric(ThctlImaFabric&);

			bool isAlive(Core::HWContext&, std::ostream *str=0) const;

			bool checkAndClearStatus(Core::TesterBus::ErrorStatus&);

			void addTestRegisters(Core::TestSupport::RegisterSet&) const;
			void addTestHydrants(Core::TestSupport::HydrantSet&) const;

			void setJTagDev(Core::JTagDevice*);
			static const Core::JTagDevice::DevControl &getJTagDevControl(bool isThctl3);

			void displayConfig(Core::HWContext&, std::ostream&, 
							   Core::ConfigDisplay::Flags flags = Core::ConfigDisplay::Normal, 
							   const std::string &offs = "") const;

		private:
			// Called prior to FPGA loading.
			void configInitialize(Core::HWContext&, Core::InstrumentConfig::ConfigMode);
			// One time call after FPGA loading to finalize the config.
			void configFinalize(Core::HWContext&, Core::InstrumentConfig::ConfigMode);

			// Disallow copies of any kind.
			ThcModule(const ThcModule&);
			ThcModule &operator=(const ThcModule&);
		};
	}
}

#endif //_PHOENIX_THCTL_THC_MODULE_H_
