#pragma once
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DIGHBFPGA.h
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
/*************************************************************************\
* (c) Copyright 2010-2011 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Credence.  All use, disclosure, and/or       *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/
/*! @file
 *   DIGHB FPGA Module
*/
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------


//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// INCLUDES
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// core
#include "instrument_generic/generic/InstrumentModule.h"
#include "config/infrastructures/PhxInfrastruc/databus/CpiSpi.h"
#include "instrument_generic/spi/SpiFlashX25.h"
#include "instrument_generic/fpga/SpiFlashFpga.h"


//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DIGHBFPGA class
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
namespace LTXC 
{
	namespace Phoenix
	{
		class DIGHBFPGA : public Core::InstrumentModule 
		{
			public:
				DIGHBFPGA(const std::string& name, const Core::InstrumentInfo&, Core::RegisterBus&);
				bool isAlive(Core::HWContext &, std::ostream *str=0) const;
				bool checkAndClearStatus(Core::TesterBus::ErrorStatus &);
				void finalizeConstruction(Core::JTagDevice*);
				Core::Eeprom *findEeprom(const std::string&, std::string*);
				static const Core::JTagDevice::DevControl &getJTagDevControl();
                void addTestRegisters(Core::TestSupport::RegisterSet &) const;
				void addTestHydrants(Core::TestSupport::HydrantSet &) const;

			private:
				void configFinalize(Core::HWContext&, Core::InstrumentConfig::ConfigMode);
				void selfReset(Core::HWContext&);
				void probeWrapup(Core::HWContext&);

				// Spi for ADC / Flash access.
				class HBLocalSpi : public Phoenix::CpiSpi 
				{
					public:
						HBLocalSpi(Cosmos::Mutex&, int id, const std::string&, Core::RegisterBus&);
						~HBLocalSpi();
						unsigned int _calcFunc(unsigned int func);
						Core::RegisterBus &regBus() { return _regBus; }
						void init (Core::HWContext&, int, SpiMode=SPIMode0);

					private: // Disallow copies of any kind.
						HBLocalSpi(const HBLocalSpi&);
						HBLocalSpi &operator=(const HBLocalSpi&);
				};

				class HBLoadAssist : public Core::Fpga::LoadAssist 
				{
					public:
						HBLoadAssist();
						~HBLoadAssist();
						bool isValid() const  { return _fpga != 0; }
						void validate(Core::Fpga &f) { _fpga = &f; }
						void triggerLoad(Core::HWContext&);

					private:
						// Disallow copies of any kind.
						HBLoadAssist(const HBLoadAssist&);
						HBLoadAssist &operator=(const HBLoadAssist&);

						Core::Fpga *_fpga;
				};

				// Disallow copies of any kind.
				DIGHBFPGA(DIGHBFPGA const &);
				DIGHBFPGA &operator=(DIGHBFPGA const &);

				Core::RegisterBus&			_bus;
				Core::JTagFpga 				  _fpga;          // JTag loadable version of FPGA.
				Cosmos::Mutex           _mutex;
				HBLocalSpi              _adcSpi;
				HBLocalSpi              _flashSpi;      // Only valid with some images.
				Core::SPI_FlashX25      _hbFlash;
				HBLoadAssist            _hbLoader;
				Core::SpiFlashFpga  		_spiFpga;       // Spi Flash loadable version of FPGA.
				Core::HwStatus::ItemPtr _status_error;
				Core::HwStatus::ItemPtr _status_busy;
		};
	}
}

