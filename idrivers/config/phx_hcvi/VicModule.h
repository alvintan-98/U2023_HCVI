#pragma once
/*************************************************************************\
* (c) Copyright 2025-2025, Cohu Inc.                                      *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in writing *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.  All Rights Reserved.               *
\*************************************************************************/
#include "config/infrastructures/PhxInfrastruc/databus/CpiI2c.h"
#include "instrument_generic/fpga/CpldFpga.h"
#include "instrument_generic/fpga/JTagFpga.h"
#include "instrument_generic/generic/InstrumentModule.h"
#include "testerbus/hwaccess/HwStatus.h"
#include "testerbus/instrument/InstrumentConfig.h"
#include "testerbus/instrument/InstrumentInfo.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/manager/ThreadInfo.h"
#include <memory>

namespace LTXC {
  namespace PHX_HCVI {

    class VicModule : public Core::InstrumentModule
    {
    public:
      VicModule(const Core::InstrumentInfo &iInfo, Core::RegisterBus &rBus, Core::JTagPort &jportVic, Core::JTagPort *jportFcPtr = nullptr, Core::JTagFpga *fpga = nullptr);
      ~VicModule();
      
      void finalizeConstruction();

      bool isAlive(Core::HWContext &, std::ostream *str=0) const;

      bool checkAndClearStatus(Core::TesterBus::ErrorStatus &);

      void addTestRegisters(Core::TestSupport::RegisterSet &) const;
      void addTestHydrants(Core::TestSupport::HydrantSet &) const;

    protected:
      // One time call after FPGA loading to finalize the config.
      void configFinalize(Core::HWContext &, Core::InstrumentConfig::ConfigMode);
      // Initialize / reset our hw.
      void selfInit(Core::HWContext &);
      void selfReset(Core::HWContext &);

    private:
      Core::RegisterBus &myBus;
      Cosmos::Mutex serialBusMutex; // mutex for I2C bus access
      std::unique_ptr<Phoenix::CpiI2c> i2c; // I2C bus on seg1 only, not seg2

      // The JTagFpga is dynamic loading, CpldFpga not.
      // vicFpga is on seg1, not seg2.
      std::unique_ptr<Core::JTagFpga> vicFpga;
      std::unique_ptr<Core::CpldFpga> fcFpga1;
      std::unique_ptr<Core::CpldFpga> fcFpga2;

      Core::HwStatus::ItemPtr _iCaptureBsy;
      Core::HwStatus::ItemPtr _iCaptureBsyCh1;
      Core::HwStatus::ItemPtr _iCaptureBsyCh2;
      Core::HwStatus::ItemPtr _iAwgTrErr;
      Core::HwStatus::ItemPtr _iAwgBusy;
      Core::HwStatus::ItemPtr _iRailDacBusy;
      Core::HwStatus::ItemPtr _iSysBusy;
      Core::HwStatus::ItemPtr _iLbPresent;
      Core::HwStatus::ItemPtr _iLbPresentErr;

      // Disallow copies of any kind.
      VicModule(VicModule const &) = delete;
      VicModule &operator=(VicModule const &) = delete;
    };
  }
}

