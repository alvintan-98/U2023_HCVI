#pragma once
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// WDSPInstrument.h
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
/*************************************************************************\
* (c) Copyright 2019      Cohu Inc,         unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.      All use, disclosure, and/or       *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Cohu.          All Rights Reserved.                                *
\*************************************************************************/
/*! @file
 *	WDSP_DIG Instrument 
 */
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------


//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// INCLUDES
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// core
#include "instrument_generic/generic/Instrument.h"
#include "testerbus/instrument/InstrumentId.h"
#include <string>
#include "config/infrastructures/PhxInfrastruc/configurator/ClaimableDevice.h"
#include "testerbus/hwaccess/HWContext.h"
#include "testerbus/instrument/InstrumentBase.h"
#include "testerbus/instrument/InstrumentConfig.h"

// config
#include "config/infrastructures/PhxInfrastruc/independent/ICpiFrontEnd.h"
#include "WDSPPciFE.h"
#include "WDSPCPIn.h"
#include "ClockModule.h"
#include "SailboatModule.h"
#include "KayakModule.h"


//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// WDSPInstrument class
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
namespace LTXC
{
	namespace WDSP_DIG
	{
		class WDSPInstrument : public Core::Instrument
		{
			public:
				WDSPInstrument(const Core::InstrumentId&, Phoenix::ClaimablePciDevice&, const Phoenix::ClaimablePciDevice::PciMap&);
				const std::string& getFactoryName() const;
				const std::string& getInstallDir() const;
				int getResourceSpaceSize() const;
				void initialize(Core::HWContext&);
				bool checkAndClearStatus(Core::TesterBus::ErrorStatus&);
				void fastReset(Core::HWContext&);
				void fullReset(Core::HWContext&);
				void getThreadableRsrcTable(Core::InstrumentBase::ThreadableRsrcTable&);
				void instantiateDrivers();
				static void identifyUnisonIDrivers();
				void createSpecialGroups();

			protected:
				void hwProbe(Core::HWContext&);
				void configFinalize(Core::HWContext&, Core::InstrumentConfig::ConfigMode);
				void powerOnReset(Core::HWContext&);
				void selfInit(Core::HWContext &);

			private:
				WDSPInstrument(const WDSPInstrument&);
				WDSPInstrument&operator = (const WDSPInstrument&);

				WDSPPciFE      _pci; // Isolates CPU SSC clk
				WDSPCPIn	_cpin;
				Phoenix::SpiCpiRegBus _spiBus;
				Core::RegisterBus &_kayakBus;
				WdspClockModule _clkMod;
				SailboatModule	_seg1;
				SailboatModule	_seg2;
				KayakModule	_kayak;
		};
	}
}

