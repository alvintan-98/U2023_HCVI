#pragma once
/*************************************************************************\    
* (c) Copyright 2014-2015 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
/*! @file
 *
 *  Tailor::ClipOnInstrument derived from a TailorInstrModule:
 *    Provides the support to Tailor::TopHat instruments.
 *
 *    The modules is responsible to get the ClipOn FPGA loaded.
 *     and register the IDriver diagnostic driver.
*/

#include "config/infrastructures/PhxInfrastruc/databus/CpiI2c.h"
#include "instrument_generic/fpga/JTagFpga.h"
#include "tailor/config/infrastructure/TailorInstrModule.h"
#include "tailor/config/infrastructure/TailorSpi.h"

namespace LTXC
{
	namespace Tailor {

		//-------------------------------------------------------------------
		class ClipOnInstrument : public Tailor::TailorInstrModule {
            class BowTieI2c : public Phoenix::CpiI2c { // same IP as CpiI2c, just need different register offset
            public:
                BowTieI2c(Cosmos::Mutex&, int, const std::string&, Core::RegisterBus&);
	            protected:
                virtual unsigned int _calcFunc(unsigned int func);
            private: // Disallow copies of any kind.
                BowTieI2c(const BowTieI2c&);
                BowTieI2c &operator=(const BowTieI2c&);
            };

            class TopHatInterface : public TailorHwInterface {
	            ClipOnInstrument    &_parent;
                TailorHwInterface   &_parentItf;
                Cosmos::Mutex _serialMutex;
                TailorSpi _spi0; // Spi ports are per-device not a bus like I2c/JTag.
                TailorSpi _spi1;
                BowTieI2c _i2c;

            public:
                TopHatInterface(ClipOnInstrument&, TailorHwInterface&);
                ~TopHatInterface();
                void finalizeConstruction();
                
                double measTemp(Core::HWContext &hwc, int id) { 
                    return _parentItf.measTemp(hwc, id);
                }
                double adcPowerMeas(Core::HWContext &hwc, const std::string& id) { 
                    return _parentItf.adcPowerMeas(hwc, id);
                }

                virtual TailorHwInterface &getParentInterface() { return _parentItf; }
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
		// Used by the TopHat instrument to enable the segbus to the TopHat. Pass true if the segbus is used.
		virtual void enableRegBusInterface(Core::HWContext&, bool);

            private: // Disallow copies of any kind.
                TopHatInterface(const TopHatInterface&);
                TopHatInterface &operator=(const TopHatInterface&);
            };
            TopHatInterface _topHatItf;

		public:
			ClipOnInstrument(const Core::InstrumentId&, Tailor::TailorHwInterface&);
			virtual ~ClipOnInstrument();

			void finalizeConstruction();

            // Our required methods to implement.
			static void identifyUnisonIDrivers();

			void instantiateDrivers();
			const std::string &getInstallDir() const;
			const std::string &getFactoryName() const;
			bool isAlive(Core::HWContext&, std::ostream *str=0) const;

			// createSpecialGroups, create special ResourceGroups for the instrument
			virtual void createSpecialGroups();

			virtual void configFinalize(Core::HWContext&, ConfigMode cmode);

            // Fully initialize / reset module.
			virtual void selfReset(Core::HWContext&);

		private:
			Core::JTagFpga _myFpga;

			//< Disallowed copies of any type.
			ClipOnInstrument(const ClipOnInstrument&);
			ClipOnInstrument &operator=(const ClipOnInstrument&);
		};

		//-------------------------------------------------------------------
	}
}
