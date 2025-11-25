#pragma once
/****************************************************************************\
* (c) Copyright 2016-2016, LTX-Credence Corporation                          *
*   This computer program includes Confidential, Proprietary Information and *
*   is a trade secret of LTX-Credence. Unless otherwise agreed to in writing *
*   by LTX-Credence, you have no license to use or exploit this program, and *
*   all use, disclosure, and/or reproduction is prohibited unless authorized *
*   in writing by an officer of LTX-Credence. All Rights Reserved.           *
\****************************************************************************/
/*! @file
 *
 *  Implementation of X-Series PADps1Instrument
 *
 */
#include "config/infrastructures/XseriesInfrastruc/databus/BusSM.h"
#include "instrument_generic/generic/Instrument.h"
#include "PADps1Board.h"

namespace LTXC {
  namespace Xseries {

    class PADps1Instrument : public Core::Instrument {
    public:
      PADps1Instrument(Core::InstrumentId const &, Core::RegisterBus &, Core::RegisterBus *);
      ~PADps1Instrument();

      static void identifyUnisonIDrivers();
      std::string const &getInstallDir() const;
      std::string const &getFactoryName() const;

      int getResourceSpaceSize() const;
      void getThreadableRsrcTable(Core::InstrumentBase::ThreadableRsrcTable &);

      bool checkAndClearStatus(Core::TesterBus::ErrorStatus &);

      // Instrument runtime init/reset.
      //  Must iterate for Resource(in HWContext) across all selected slots.
      void initialize(Core::HWContext &);
      void fullReset (Core::HWContext &);
      void fastReset (Core::HWContext &);

    protected:
      // Instrument one-time configuration per-type:
      void instantiateDrivers();

      // Instrument one-time configuration per-slot:
      //       (as referenced by Resource (in HWContext)).
      //  powerOnReset, reset handling to recover from clk resyncing, prior to config.
      //  hwProbe,     find modules and create resources
      //  createSpecialGroups, create special ResourceGroups for the instrument
      //  configFinalize, post FPGA loading cleanup
      // void powerOnReset(Core::HWContext &hwc) { base-class provides: getBus.powerOnReset(hwc); }
      void hwProbe(Core::HWContext &);
      void createSpecialGroups();
      void configFinalize(Core::HWContext &, Core::InstrumentConfig::ConfigMode);

      // Initialize / reset any top-level instrument SW items.
      //  Associated modules should take care of the hardware.
      void selfInit(Core::HWContext &);
      void selfReset(Core::HWContext &);

    private:
      BusSM myBus;
      PADps1Board board;

      // Disallow copies of any kind.
      PADps1Instrument(PADps1Instrument const &);
      PADps1Instrument &operator=(PADps1Instrument const &);
    };
  }
}
