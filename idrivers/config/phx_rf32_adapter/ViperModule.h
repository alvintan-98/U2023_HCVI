#pragma once
/*************************************************************************\    
* (c) Copyright 2016-2016 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
/*! @file
 *
 *  ViperAdapter Clock_Module
 *
*/
#include "config/infrastructures/PhxAdaptXInfra/AdapterCPIx.h"
#include "config/infrastructures/PhxInfrastruc/databus/SpiCpiRegBus.h"
#include "tailor/config/infrastructure/TailorHwInterface.h"

namespace LTXC
{
	namespace Phoenix {

		class ViperModule : public Core::InstrumentModule {

			CPIxJTag _clkJtag;   // Extension jtag bus clkModule.
            CPIxJTag _topJtag;   // TopHat specific JTag port.

			Core::JTagFpga        _myFpga;
            Phoenix::SpiCpiRegBus _rawBus;
			Core::RegisterBus    &_myBus; // The registered version of the rawBus.

            //------------------------------------------------------------
            class TopHatItf : public Tailor::TailorHwInterface {
                AdapterCPIx    &_bus;
                Core::SPI_Bus  &_spi; 

            public:
                TopHatItf(AdapterCPIx&, Core::SPI_Bus&);
                ~TopHatItf();

                double measTemp(Core::HWContext&, int i=0);

                const Core::InstrumentInfo &parentInstrInfo();
                Core::RegisterBus &getRegisterBus(); // Returns CPIx seg1 bus behind I2c/Spi/Jtag support
                Core::I2C_Bus    &getI2cBus(int idx=0);
                Core::SPI_Bus    &getSpiBus(int idx=0);
                Core::JTagPort &getJTagPort(int idx=0);
                int numI2cBuses()  const;
                int numSpiBuses()  const;
                int numJTagPorts() const;

                Core::USB_Port  &getUsbPort(int idx=0); // Returns null Usb bus.
                // Not avaiable default: int numUsbPorts()  const;
                // donothing default: void connectToCalBus(Core::HWContext&, bool, unsigned int); 

            private: // Disallow copies of any kind.
                TopHatItf(const TopHatItf&);
                TopHatItf &operator=(const TopHatItf&);
            };
            TopHatItf _topHatItf;  // Viper specialized communication interface to TopHat.

		public:
			ViperModule(const Core::InstrumentInfo&, bool exists,
                        Phoenix::AdapterCPIx&, const XDB::RegisterTable&);
			~ViperModule();

            // bool doesExist(); from InstrumentConfig base class used for existent test.

            Tailor::TailorHwInterface &getTopHatItf() { return _topHatItf; }
 
			void finalizeConstruction();
            int getResourceSpaceSize() const;
			void initBus(const Cosmos::BitMask&);

			void addTestRegisters(Core::TestSupport::RegisterSet&) const;
			void addTestHydrants(Core::TestSupport::HydrantSet&) const;

			bool isAlive(Core::HWContext &, std::ostream *str=0) const;
			bool checkAndClearStatus(Core::TesterBus::ErrorStatus&);
            void createSpecialGroups();

		private:
			// One time call after FPGA loading to finalize the config.
			void configFinalize(Core::HWContext&, Core::InstrumentConfig::ConfigMode);

			// Initialize / reset our hw.
			void selfInit(Core::HWContext&);
			void selfReset(Core::HWContext&);

			// Disallow copies of any kind.
			ViperModule(const ViperModule&);
			ViperModule &operator=(const ViperModule&);
		};
	}
}

