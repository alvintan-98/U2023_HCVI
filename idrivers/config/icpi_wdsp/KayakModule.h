#pragma once
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// KayakModule.h
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
/*************************************************************************\
* (c) Copyright 2019-2020 Cohu Inc,         unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.      All use, disclosure, and/or       *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Cohu.          All Rights Reserved.                                *
\*************************************************************************/
/*! @file
 *   WDSP_DIG Kayak Module
*/
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------


//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// INCLUDES
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// core
#include "instrument_generic/generic/InstrumentModule.h"
#include "instrument_generic/spi/SpiBus.h"
#include "config/infrastructures/PhxInfrastruc/databus/SpiCpiRegBus.h"
#include "instrument_generic/fpga/Fpga.h"
#include "instrument_generic/fpga/SpiFlashFpga.h"
#include "instrument_generic/spi/SpiFlashX25.h"
#include "testerbus/hwaccess/HwStatus.h"
#include "config/infrastructures/PhxInfrastruc/databus/CpiSpi.h"
#include "ClkJesdRegBus.h"

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// KayakModule class
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
namespace LTXC
{
  namespace WDSP_DIG
  {
    class KayakModule : public Core::InstrumentModule
    {
      public:
        class KayakFlashSpi : public Phoenix::CpiShadowSpi
        {
          Core::RegisterBus &_cpiBus;
          public:
            KayakFlashSpi(const Core::InstrumentInfo&, Core::SPI_Bus&, Core::RegisterBus&);
            ~KayakFlashSpi();
            void triggerLoad(Core::HWContext&);
            void init (Core::HWContext&, int, Core::SPI_Bus::SpiMode);
            void disable(Core::HWContext&);

          private:
            KayakFlashSpi(KayakFlashSpi const &);
            KayakFlashSpi &operator=(KayakFlashSpi const &);
        };

        class KayakLoadAssist : public Core::Fpga::LoadAssist
        {
          Core::RegisterBus &_cpiBus;
          public:
            KayakLoadAssist(Core::RegisterBus&);
            ~KayakLoadAssist();
            void triggerLoad(Core::HWContext&);

          private:
            KayakLoadAssist(KayakLoadAssist const &);
            KayakLoadAssist &operator=(KayakLoadAssist const &);
        };

        KayakModule(Core::InstrumentInfo&, Core::SPI_Bus&, Core::RegisterBus&, Core::RegisterBus&, bool isDmdx = false);
        ~KayakModule();
        bool isAlive(Core::HWContext&, std::ostream *str=0);
        //bool checkAndClearStatus(Core::TesterBus::ErrorStatus&);
        void finalizeConstruction(Core::JTagPort &);
        int getSlotId() const;
        void addTestRegisters(Core::TestSupport::RegisterSet &) const;

      private:
        void configFinalize(Core::HWContext&, Core::InstrumentConfig::ConfigMode);
        void configInitialize(Core::HWContext&, Core::InstrumentConfig::ConfigMode) {_state = Core::InstrumentConfig::Configured;}
        void selfReset(Core::HWContext&);

        Core::RegisterBus&  _myBus;
        KayakFlashSpi       *_flashSpi;
        Core::SPI_FlashX25  *_kayakFlash;
        KayakLoadAssist     *_loadAssist;
        Core::JTagFpga  *_kayakFpga;
        Core::Fpga    *_cmiCpld;
        Cosmos::Mutex _clkMutex;
        ClkJesdRegBus _rawDigClk;
        Core::RegisterBus &_digClkBus;
        Core::HwStatus::ItemPtr _status_error;
        Core::HwStatus::ItemPtr _status_busy;
        bool _isDmdx;

        // Disallow copies of any kind.
        KayakModule(KayakModule const &);
        KayakModule &operator=(KayakModule const &);
    };
  }
}

