#pragma once
/****************************************************************************\
* (c) Copyright 2015-2016, LTX-Credence Corporation                          *
*   This computer program includes Confidential, Proprietary Information and *
*   is a trade secret of LTX-Credence. Unless otherwise agreed to in writing *
*   by LTX-Credence, you have no license to use or exploit this program, and *
*   all use, disclosure, and/or reproduction is prohibited unless authorized *
*   in writing by an officer of LTX-Credence. All Rights Reserved.           *
\****************************************************************************/
/*! @file
 *
 *  DPS1 Board HW management Module.
 *   This objects primary responsibility is to provide a health status and
 *   assist the FPGA load process by defining the FPGA and associated JTagDevice.
 *
*/
#include "instrument_generic/generic/InstrumentModule.h"
#include "instrument_generic/fpga/JTagFpga.h"
#include "testerbus/hwaccess/HwStatus.h"

namespace LTXC {
  namespace Phoenix {

    class DPS1Board : public Core::InstrumentModule {
      Core::JTagFpga     hHog;
      Core::RegisterBus &myBus;

      // registered mirrored status used in checkStatus interface.
      Core::HwStatus::ItemPtr iConnectBusy;
      Core::HwStatus::ItemPtr iCalSWBusy;
      Core::HwStatus::ItemPtr iCalSWPending;
      Core::HwStatus::ItemPtr iGangSWBusy;
      Core::HwStatus::ItemPtr iMeasBusy;
      Core::HwStatus::ItemPtr iMeasArmed;
      Core::HwStatus::ItemPtr iMeasCfgBusy;
      Core::HwStatus::ItemPtr iDacBusy;
      Core::HwStatus::ItemPtr iDacRngBusy;
      Core::HwStatus::ItemPtr iTrigStatus;
      Core::HwStatus::ItemPtr iPowerCalcBusy;
      Core::HwStatus::ItemPtr iPowerAlarm;
      Core::HwStatus::ItemPtr iPowerError;
      Core::HwStatus::ItemPtr iClampIStatus;
      Core::HwStatus::ItemPtr iKDacBusy;
      Core::HwStatus::ItemPtr iKelvinStatus;
      Core::HwStatus::ItemPtr iDacSerAct;
      Core::HwStatus::ItemPtr iMeasErr;
      Core::HwStatus::ItemPtr iSinkBusy;
      Core::HwStatus::ItemPtr iMeasOverflow;

    public:
      DPS1Board(Core::InstrumentInfo const &, Core::RegisterBus &, Core::JTagPort &);
      ~DPS1Board();

      bool isAlive(Core::HWContext &, std::ostream *str = 0) const;

      bool checkAndClearStatus(Core::TesterBus::ErrorStatus &);

      // Databus integrity check support (BusSmash items).
      void addTestRegisters(Core::TestSupport::RegisterSet &) const;
      void addTestHydrants(Core::TestSupport::HydrantSet &) const;

    private:
      // One time call after FPGA loading to finalize the config.
      void configFinalize(Core::HWContext &, Core::InstrumentConfig::ConfigMode);
      // Initialize / reset our hw.
      void selfInit(Core::HWContext &);
      void selfReset(Core::HWContext &);

      // Disallow copies of any kind.
      DPS1Board(DPS1Board const &) = delete;
      DPS1Board &operator=(DPS1Board const &) = delete;
    };
  }
}
