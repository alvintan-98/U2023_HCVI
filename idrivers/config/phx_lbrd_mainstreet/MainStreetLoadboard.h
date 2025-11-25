#pragma once
/*************************************************************************\
* (c) Copyright 2010-2013 Ltx-Credence Inc, unpublished work.
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of Ltx-Credence.  All use, disclosure, and/or
*   reproduction is prohibited unless authorized in writing by an officer
*   of Ltx-Credence.  All Rights Reserved.
\*************************************************************************/

/*! @file
 *
 *  DCV Modular "Finger&Chicklet" LoadBoard driver for the Phoenix system
 *   A specialized loadboard with plug-in modules for each slot.
 *    The loadboard provides an I2C bus to each slot.
 *     If the Finger / Chicklet is present it will contain a ID/GPIO device.
 *      FingerId   = device 0xB0.
 *      ChickletId = device 0xB1.
 *
*/
#include "core/instrument_generic/i2c/I2cExpander.h"
#include "core/instrument_generic/i2c/I2cGpio.h"
#include "core/instrument_generic/i2c/I2cMAX1239Adc.h"
#include "config/infrastructures/PhxInfrastruc/loadboard/LoadBoard.h"

namespace LTXC 
{
    namespace Phoenix {

		class MainStreetLbrd : public LoadBoard {

		public:
			MainStreetLbrd(const Core::InstrumentId&, LoadBoard::HwInterface&);
			~MainStreetLbrd();

			static void identifyUnisonIDrivers();
			const std::string &getInstallDir() const;
			const std::string &getFactoryName() const;
			const std::string &getName() const;

			// Determine what Fingers/Chicklets are present.
			void hwProbe   (Core::HWContext&);
			void configFinalize(Core::HWContext&, Core::InstrumentConfig::ConfigMode);

			void initialize(Core::HWContext&);
			void fullReset (Core::HWContext&);
			void fastReset(Core::HWContext&) {};

        protected:
			virtual bool applyPowerAndReset(Core::HWContext&, bool forceReset=true);
			virtual int NumSlots() const = 0;
			virtual Core::I2C_Bus  &_getI2cBus(int) = 0;
			virtual Core::I2C_Gpio &powerGPIO() = 0;

		private:
			void selfReset(Core::HWContext&);
			// Disallow copies of any kind.
			MainStreetLbrd(const MainStreetLbrd&);
			MainStreetLbrd &operator=(const MainStreetLbrd&);
		};


		class MainStreetLbrdDmdx : public MainStreetLbrd {
		public:
			MainStreetLbrdDmdx(const Core::InstrumentId&, LoadBoard::HwInterface&);

		private:
			Core::I2C_Expander _i2cExpd0;
			Core::I2C_Expander _i2cExpd1;
			Core::I2C_Expander _i2cExpd2;
			Core::I2C_Gpio _pwrGpio;

			int NumSlots() const;
			Core::I2C_Bus &_getI2cBus(int);
			Core::I2C_Gpio &powerGPIO() { return _pwrGpio; }

			// Disallow copies of any kind.
			MainStreetLbrdDmdx(const MainStreetLbrdDmdx&);
			MainStreetLbrdDmdx &operator=(const MainStreetLbrdDmdx&);
		};

		class MainStreetLbrdVtap5 : public MainStreetLbrd {
		public:
			MainStreetLbrdVtap5(const Core::InstrumentId&, LoadBoard::HwInterface&);

            // Diag reaches in for access to these methods.
			double readSupply(Core::HWContext&, int);
			const std::string &getSupplyName(int chan) const;

		private:
			Core::I2C_Expander _i2cExpd0;
			Core::I2C_Gpio _pwrGpio;
			Core::I2C_MAX1239Adc _i2cAdc;

			bool applyPowerAndReset(Core::HWContext&, bool forceReset=true);

			int NumSlots() const;
			Core::I2C_Bus &_getI2cBus(int);
			Core::I2C_Gpio &powerGPIO() { return _pwrGpio; }

			// Disallow copies of any kind.
			MainStreetLbrdVtap5(const MainStreetLbrdVtap5&);
			MainStreetLbrdVtap5 &operator=(const MainStreetLbrdVtap5&);
		};
    }
}
