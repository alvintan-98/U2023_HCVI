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
 *  XSeries PADps1 Board as a TesterBus::InstrumentModule
 *   This represent the physical structure of the XSeries board
 *    which is then use in the XSeries system, 
 *    via the associate "Instrument" object.
 *
 */
#include "instrument_generic/generic/InstrumentModule.h"
#include "instrument_generic/fpga/JTagFpga.h"

namespace LTXC {
  namespace Xseries {

    class PADps1Board : public Core::InstrumentModule {
    public:
      PADps1Board(Core::InstrumentInfo const &, Core::RegisterBus &);
      ~PADps1Board();

      bool isAlive(Core::HWContext&, std::ostream *str=0) const;

      // One time call after configFinalize to instantiate legacy drivers.
      void instantiateDrivers(Core::InstrumentTypeInfo &);

      bool checkAndClearStatus(Core::TesterBus::ErrorStatus &);

      // Databus integrity check support (BusSmash items).
      void addTestRegisters(Core::TestSupport::RegisterSet &) const;
      void addTestHydrants(Core::TestSupport::HydrantSet &) const;

    private:
      // The FPGAs that can be programed for software release updates.
      Core::JTagFpga biFpga;
      Core::RegisterBus &myBus;

      // no mirrored status

      // One time call after FPGA loading to finalize the config.
      void configFinalize(Core::HWContext &, Core::InstrumentConfig::ConfigMode);
      // Initialize / reset our hw.
      void selfInit(Core::HWContext &);
      void selfReset(Core::HWContext &);

      // Disallow copies of any kind.
      PADps1Board(PADps1Board const &);
      PADps1Board &operator=(PADps1Board const &);
    };
  }
}
