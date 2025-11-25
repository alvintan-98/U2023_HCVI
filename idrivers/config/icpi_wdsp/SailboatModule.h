#pragma once
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// SailboatModule.h
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
/*************************************************************************\
* (c) Copyright 2019-2020 Cohu Inc,         unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.      All use, disclosure, and/or       *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Cohu.          All Rights Reserved.                                *
\*************************************************************************/
/*! @file
 *   WDSP_DIG FPGA Module
*/
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------


//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// INCLUDES
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// core
#include "AD9689RegBus.h" // Assure can compile standalone
#include "instrument_generic/generic/InstrumentModule.h"
#include "testerbus/instrument/InstrumentConfig.h"
#include "config/infrastructures/PhxInfrastruc/databus/CpiSpi.h"
#include "config/infrastructures/PhxInfrastruc/databus/CpiDFARegisterBus.h"
#include "instrument_generic/fpga/JTagFpga.h"
#include "instrument_generic/fpga/SpiFlashFpga.h"
#include "instrument_generic/spi/SpiFlashX25.h"
#include "testerbus/hwaccess/HwStatus.h"


//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// SailboatModule class
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
namespace LTXC 
{
  namespace WDSP_DIG
  {
    class SailboatModule : public Core::InstrumentModule {
    public:

      SailboatModule(const Core::InstrumentInfo&, Core::RegisterBus&, Core::RegisterBus&);
      ~SailboatModule();
      bool isAlive(Core::HWContext &, std::ostream *str=0) const;
      bool checkAndClearStatus(Core::TesterBus::ErrorStatus &);
      void finalizeConstruction(Core::JTagDevice*);
      Core::Eeprom *findEeprom(const std::string&, std::string*);
      static const Core::JTagDevice::DevControl &getJTagDevControl();
      void addTestHydrants(Core::TestSupport::HydrantSet &) const;
      void addTestRegisters(Core::TestSupport::RegisterSet &) const;
      AD9689RegBus &getRawADCBus() { return _rawDgADCBus; }
      Phoenix::CpiDFARegBus &getDFABus() { return _dfaBus; }
      void displayExtra(Core::HWContext&, std::ostream&, 
       Core::ConfigDisplay::Flags flags = Core::ConfigDisplay::Normal, 
       const std::string &offs = "") const;

    private:
      void configFinalize(Core::HWContext&, Core::InstrumentConfig::ConfigMode);
      void selfInit(Core::HWContext&);
      void probeWrapup(Core::HWContext&);

      class SBFlashSpi : public Phoenix::CpiSpi { // Spi for Flash access.
      public:
        SBFlashSpi(Cosmos::Mutex&, int id, const std::string&, Core::RegisterBus&);
        ~SBFlashSpi();
        unsigned int _calcFunc(unsigned int func);

        Core::RegisterBus &regBus() { return _regBus; }
        void init (Core::HWContext&, int, SpiMode=SPIMode0); //  Adds a clk flush.

      private: // Disallow copies of any kind.
        SBFlashSpi(const SBFlashSpi&);
        SBFlashSpi &operator=(const SBFlashSpi&);
      };

      class SBAdcSpi : public Phoenix::CpiSpi { // Spi for ADC access.
      public:
        SBAdcSpi(Cosmos::Mutex&, int id, const std::string&, Core::RegisterBus&);
        ~SBAdcSpi();
        unsigned int _calcFunc(unsigned int func);
        unsigned int _calcSpeed(int speed);

        Core::RegisterBus &regBus() { return _regBus; }

      private: // Disallow copies of any kind.
        SBAdcSpi(const SBAdcSpi&);
        SBAdcSpi &operator=(const SBAdcSpi&);
      };

      // Create a code section for the last 64K (size of eraseable sector) of the Sailboat FLASH to store the FW rev
      // The Sailboat image is ~36M. EEPROM size is 64M
      class CodeSection : public Core::EepromSection {
      public:
        CodeSection(Core::Eeprom &eep) : Core::EepromSection(eep, "Rev", eep.getSize()-65536, 65536) {}; // Reserve last sector
        virtual int clear(Core::HWContext& hwc, int addr, int size) { return Core::EepromSection::clear(hwc, addr, size); }
        virtual int read (Core::HWContext& hwc, int addr, unsigned char *buf, int size) { return Core::EepromSection::read(hwc, addr, buf, size); }
        virtual int write(Core::HWContext& hwc, int addr, const unsigned char *buf, int size, bool a, bool b) { return Core::EepromSection::write(hwc, addr, buf, size, a, b); }
      private:
        // Disallow copies of any kind.
        CodeSection(const CodeSection&);
        CodeSection &operator=(const CodeSection&);
      };

      // Assist the FPGA loader in loading the Sailboat FLASH
      // Trigger the Sailboat to reload by toggling a CPIn GPIO pin
      class SBLoadAssist : public Core::Fpga::LoadAssist {
        const Core::InstrumentInfo &_iInfo;
        Core::RegisterBus &_cpiBus;

      public:
        SBLoadAssist(const Core::InstrumentInfo&, Core::RegisterBus&);
        ~SBLoadAssist();

        bool isValid() const  { return _fpga != 0; }
        void validate(Core::Fpga &f) { _fpga = &f; }

        void triggerLoad(Core::HWContext&);

      private:
        Core::Fpga *_fpga;

        // Disallow copies of any kind.
        SBLoadAssist(const SBLoadAssist&);
        SBLoadAssist &operator=(const SBLoadAssist&);
      };

      Core::RegisterBus&      _bus;
      Phoenix::CpiRegBus&     _cpiBus;
      Core::JTagFpga          _fpga; // JTag loadable version of FPGA.

      Cosmos::Mutex           _mutex;
      SBFlashSpi              _flashSpi; // Only valid with some images.
      SBAdcSpi              _adcSpi; // Interface to the dual ADC device

      Core::SPI_FlashX25      _sbFlash;
      SBLoadAssist            _sbLoader;
      Core::SpiFlashFpga      _spiFpga; // Spi Flash loadable version of FPGA.

      AD9689RegBus            _rawDgADCBus;
      Core::RegisterBus       &_dgADCBus;
      Phoenix::CpiDFARegBus   _dfaBus;
      Core::RegisterBus& _dBus;
      Core::HwStatus::ItemPtr _status_dig_ddr_done;
      Core::HwStatus::ItemPtr _status_dig_ddr_bist_busy;
      Core::HwStatus::ItemPtr _status_dig_freq_cntr_busy;
      Core::HwStatus::ItemPtr _status_dig_spi_busy;
      Core::HwStatus::ItemPtr _status_dig_capture_busy;
      Core::HwStatus::ItemPtr _status_dig_capture_ch1_busy;
      Core::HwStatus::ItemPtr _status_dig_capture_ch2_busy;
      Core::HwStatus::ItemPtr _status_dig_prbs23_busy;
      Core::HwStatus::ItemPtr _status_dig_jesd_rst_busy;
      Core::HwStatus::ItemPtr _status_switch_busy;
      Core::HwStatus::ItemPtr _status_utp_read_busy;
      Core::HwStatus::ItemPtr _status_utp_read_rdy;
      Core::HwStatus::ItemPtr _status_xseg_utp_sync_busy;

      // Disallow copies of any kind.
      SailboatModule(SailboatModule const &);
      SailboatModule &operator=(SailboatModule const &);
    };
  }
}
