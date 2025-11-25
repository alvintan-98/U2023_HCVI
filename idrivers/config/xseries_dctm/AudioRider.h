#pragma once
/*************************************************************************\
* (c) Copyright 2010-2013 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Ltx-Credence.  All use, disclosure, and/or       *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/
/*! @file
 *
 *  Audio rider for the DCTM instrument.
 *   This is an option for the DCTM instrument, providing Audio Source/Measure capability.
 *
*/
#include "instrument_generic/generic/InstrumentModule.h"
#include "instrument_generic/fpga/JTagFpga.h"
#include "instrument_generic/i2c/I2cEepromT0.h"
#include "instrument_generic/i2c/I2cTempDS1621.h"
#include "config/infrastructures/XseriesInfrastruc/databus/SoftwareI2c.h"
#include "config/infrastructures/XseriesInfrastruc/databus/XseriesIdTranslator.h"

namespace LTXC
{
    namespace Xseries {

		class AudioRider : public Core::InstrumentModule {
			Core::JTagFpga   _myFpga;
			Core::RegisterBus  &_myBus; // Reference to BigBus
			Core::InstrumentId  _id;
			Cosmos::Mutex _i2cMutex;
			SoftwareI2c   _i2cBus;
			Core::I2C_EepromT0 _eep;
			XseriesIdTranslator _idEep;
			Core::I2C_DS1621TempSensor _temp;

		public:
			AudioRider(const Core::InstrumentInfo&, Core::RegisterBus&);
			~AudioRider();

			const Core::InstrumentId &getId() const { return _id; }
			bool validId(Core::HWContext&);
			Core::IdEeprom *findIdEeprom();
			Core::Eeprom *findEeprom(const std::string&, std::string*);

			bool hasTemp(bool hot) const;
			double getTemp(Core::HWContext&, bool) const;
			bool isAlive(Core::HWContext&, std::ostream *str=0) const;

			bool checkAndClearStatus(Core::TesterBus::ErrorStatus&);

			// One time call after configFinalize to instantiate legacy drivers.
			void instantiateDrivers(Core::InstrumentTypeInfo&);

		private:
			// Determine if hw exists.
			void hwProbe(Core::HWContext&);
			// One time call after FPGA loading to finalize the config.
			void configFinalize(Core::HWContext&, Core::InstrumentConfig::ConfigMode);
			// Initialize / reset our hw.
			void selfInit(Core::HWContext&);
			void selfReset(Core::HWContext&);
			// Setup for BusSmashing to the ACTM fpga.
 			void addTestRegisters(Core::TestSupport::RegisterSet&) const;
			void addTestHydrants(Core::TestSupport::HydrantSet&) const;

			// Disallow copies of any kind.
			AudioRider(const AudioRider&);
			AudioRider &operator=(const AudioRider&);
		};
	}
}
