#pragma once
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// WDSPInstrument.h
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
/*************************************************************************\
* (c) Copyright 2021      Cohu Inc,         unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.      All use, disclosure, and/or       *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Cohu.          All Rights Reserved.                                *
\*************************************************************************/
/*! @file
 *    WDSP Instrument 
 */
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------


//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// INCLUDES
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
#include <string>

// core
#include "instrument_generic/generic/Instrument.h"
#include "testerbus/instrument/InstrumentConfig.h"

// config
#include "config/infrastructures/PhxInfrastruc/databus/CPInModule.h"
#include "config/icpi_wdsp/WDSPPciFE.h"
#include "config/icpi_wdsp/ClockModule.h"
#include "config/icpi_wdsp/SailboatModule.h"
#include "config/icpi_wdsp/KayakModule.h"

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// WDSPInstrument class
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
namespace LTXC
{
    namespace Phoenix
    {
        class WDSPInstrument : public Core::Instrument
        {
            public:
                WDSPInstrument(const Core::InstrumentId&, Phoenix::InstrumentPciFabric&);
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

            private:
                WDSPInstrument(const WDSPInstrument&);
                WDSPInstrument&operator = (const WDSPInstrument&);

                Phoenix::CPInModule         _cpin;
                WDSP_DIG::WDSPPciFE         _pci;
                Phoenix::SpiCpiRegBus       _spiBus;
                Core::RegisterBus &         _kayakBus;
                WDSP_DIG::WdspClockModule   _clkMod;
                WDSP_DIG::SailboatModule    _seg1;
                WDSP_DIG::SailboatModule    _seg2;
                WDSP_DIG::KayakModule       _kayak;
        }; // class WDSPInstrument
    } // namespace Phoenix
} // namespace LTXC
