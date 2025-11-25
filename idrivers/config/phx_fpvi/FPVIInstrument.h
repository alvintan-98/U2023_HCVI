#pragma once
/*************************************************************************\
* (c) Copyright 2022-2023, Cohu Inc.                                      *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in writing *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.  All Rights Reserved.               *
\*************************************************************************/
#include "instrument_generic/generic/Instrument.h"
#include "config/infrastructures/PhxInfrastruc/databus/CPInModule.h"
#include "config/infrastructures/PhxInfrastruc/databus/CPInxJTagPort.h"
#include "FPVIModule.h"
#include "FPVISmartMatrix.h"
#include "BigBusRegBusDcv.h"

namespace LTXC {
  namespace PHX_FPVI {

    class FPVIInstrument : public Core::Instrument {
    public:
      FPVIInstrument(Core::InstrumentId const &, Phoenix::InstrumentPciFabric &);
      ~FPVIInstrument();

      static void identifyUnisonIDrivers();
      std::string const &getInstallDir() const;
      std::string const &getFactoryName() const;
      std::string const &getMarketingName() const;

      int getResourceSpaceSize() const;
      void getThreadableRsrcTable(Core::InstrumentBase::ThreadableRsrcTable &);

      bool checkAndClearStatus(Core::TesterBus::ErrorStatus&);

      // Instrument runtime init/reset.
      void initialize(Core::HWContext &);
      void fullReset (Core::HWContext &);
      void fastReset (Core::HWContext &);

      // ***** TODO Begin this is to be deleted when FPVISegBusRsrcWriter is used in U2109 (BOBCAT)
      class CPInxModule : public Phoenix::CPInativeModule {
      public:
        CPInxModule(Core::InstrumentInfo const &iInfo, Phoenix::InstrumentPciFabric &instrPci, std::string const &name, Phoenix::CPInativeModule::BusAccess *const busAccess);

        //---------------------------------------------------------------
        //  All public methods operate on an individual/per-slot/instance.
        //---------------------------------------------------------------
        Phoenix::CpiEventLink &getEventLink() override { return _eventLink; }

        // Instanciation support. Issue exceptions once set/allocated.
        void finalizeConstruction(Core::JTagDevice* jdev) override;

        // Begin of HwProbe, validate JTag chains, will determine Hw existence.
        void validateJTag(Core::HWContext& hwc) override;

        void displayExtra(Core::HWContext& hwc, std::ostream &str, Core::ConfigDisplay::Flags flgs, const std::string& offs) const override;
      
      protected:
        void selfInit(Core::HWContext& hwc) override;

      private:
        Phoenix::CPInEvents _eventLink; // Event Link control for slot.

        Core::JTagMaster _jtagMaster1;
        Phoenix::CpiJTagPort _jtagPort1A;
        Phoenix::CpiJTagPort _jtagPort1B;

        Cosmos::Mutex _serialMutexS2;
        Core::JTagMaster _jtagMaster2;
        Phoenix::CpiJTagPort _jtagPort2A;
        Phoenix::CpiJTagPort _jtagPort2B;

        // Disallow copies of any kind.
        CPInxModule(CPInxModule const &) = delete;
        CPInxModule &operator=(CPInxModule const &) = delete;
      };
    // ***** TODO End this is to be deleted when FPVISegBusRsrcWriter is used in U2109 (BOBCAT)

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

    private:
      // FPVI is equivalent of FPVIx (using CPIxp thus stepbus) but using CPInx with segment bus.
      // FPVI cannot use CPIn (that has 2 JTag master ports) because it derived from CPIxp (that has 1 JTag master port with MUX devices U13,U14) (see p14 http://pdeng.ltx.com/projects/Osprey/Hardware_Development/QFVIx_Information/QFVIx_Info_03112014.pdf)
      // Thus FPVI must use CPInx (CPIn with MUX controls) that uses only JTag master port 1
      CPInxModule cpinx;
      Phoenix::CPInxExtJTagPort jtagPort1_E2; // Xilinx JTag to Smart Matrix and BI FPGA
      Phoenix::CPInxExtJTagPort jtagPort1_E3; // Altera JTag to Channel's CPLDs
      FPVIModule board;
      FPVISmartMatrix matrix;
      BigBusRegisterBus bigBus;

      // Disallow copies of any kind.
      FPVIInstrument(FPVIInstrument const &) = delete;
      FPVIInstrument(FPVIInstrument &&) = delete;
      FPVIInstrument &operator=(FPVIInstrument const &) = delete;
    };
  }
}
