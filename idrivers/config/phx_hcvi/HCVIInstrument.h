#pragma once
/*************************************************************************\
* (c) Copyright 2025-2025, Cohu Inc.                                      *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in writing *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.  All Rights Reserved.               *
\*************************************************************************/
#include "instrument_generic/generic/Instrument.h"
#include "config/infrastructures/PhxInfrastruc/databus/CPInModule.h"
#include "instrument_generic/pci/Plx8724.h"
#include "VicModule.h"

namespace LTXC {
  namespace Core {
    class JTagPort;
  }
  namespace PHX_HCVI {

    class HCVIBase : public Core::Instrument {
    public:
      HCVIBase(Core::InstrumentId const &, Phoenix::InstrumentPciFabric &);
      ~HCVIBase();

      static void identifyUnisonIDrivers();
      virtual std::string const &getInstallDir() const = 0;
      virtual std::string const &getFactoryName() const = 0;

      int getResourceSpaceSize() const;
      void getThreadableRsrcTable(Core::InstrumentBase::ThreadableRsrcTable &);

      virtual bool checkAndClearStatus(Core::TesterBus::ErrorStatus&);

      // Instrument runtime init/reset.
      void initialize(Core::HWContext &);
      void fullReset (Core::HWContext &);
      void fastReset (Core::HWContext&);

    protected:
      // Instrument one-time configuration per-type:
      void instantiateDrivers() override;

      // Instrument one-time configuration per-slot:
      //  hwProbe,     find modules and create resources
      //  createSpecialGroups, create special ResourceGroups for the instrument
      //  configFinal, post FPGA loading cleanup
      void hwProbe(Core::HWContext &) override;
      void createSpecialGroups() override;
      void configFinalize(Core::HWContext &, Core::InstrumentConfig::ConfigMode) override;

      // Initialize any top-level instrument SW items.
      // Associated modules should take care of the hardware.
      void selfInit(Core::HWContext &) override;

    protected:
      Phoenix::CPInModule cpin;
      std::unique_ptr<VicModule> pSection1;
      std::unique_ptr<VicModule> pSection2;

    private:
      // Disallow copies of any kind.
      HCVIBase(HCVIBase const &) = delete;
      HCVIBase(HCVIBase &&) = delete;
      HCVIBase &operator=(HCVIBase const &) = delete;
    };

    class HCVIInstrument : public HCVIBase {
    public:
      HCVIInstrument(Core::InstrumentId const &, Phoenix::InstrumentPciFabric &);
      ~HCVIInstrument();

      std::string const &getInstallDir() const override;
      std::string const &getFactoryName() const override;

    private:
      Core::JTagPort &jportVic;
      Core::JTagPort &jportFc;

      // Disallow copies of any kind.
      HCVIInstrument(HCVIInstrument const &) = delete;
      HCVIInstrument(HCVIInstrument &&) = delete;
      HCVIInstrument &operator=(HCVIInstrument const &) = delete;
    };

    class HCVIEmul : public HCVIBase {
    public:
      HCVIEmul(Core::InstrumentId const &, Phoenix::InstrumentPciFabric &);
      ~HCVIEmul();

      std::string const &getInstallDir() const override;
      std::string const &getFactoryName() const override;
      bool checkAndClearStatus(Core::TesterBus::ErrorStatus&) override;

    private:
      class PciFe : public Core::InstrumentModule {
      public:
        PciFe(const Core::InstrumentInfo&, Phoenix::InstrumentPciFabric* = 0);
        ~PciFe();

        void finalizeConstruction();

        bool isAlive(Core::HWContext&, std::ostream *str=0) const;
        bool checkAndClearStatus(Core::TesterBus::ErrorStatus &);
        void displayConfig(Core::HWContext&, std::ostream&, Core::ConfigDisplay::Flags, const std::string&) const;

      private:
        Core::Plx8724                _plxSwitch;
        Core::Plx8724::CfgEeprom     _plxEep;

        void configFinalize(Core::HWContext &hwc, Core::InstrumentModule::ConfigMode);
        // Initialize / reset our hw.
        void selfInit(Core::HWContext&);
        void selfReset(Core::HWContext&);

        // Disallow copies of any kind.
        PciFe(PciFe const &) = delete;
        PciFe(PciFe &&) = delete;
        PciFe &operator=(PciFe const &) = delete;
      };

    private:
      PciFe wdspPci;

      // Disallow copies of any kind.
      HCVIEmul(HCVIEmul const &) = delete;
      HCVIEmul(HCVIEmul &&) = delete;
      HCVIEmul &operator=(HCVIEmul const &) = delete;
    };
  }
}

