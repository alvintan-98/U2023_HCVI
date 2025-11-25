#pragma once
/****************************************************************************\
* (c) Copyright 2012-2013, LTX-Credence Corporation                          *
*   This computer program includes Confidential, Proprietary Information and *
*   is a trade secret of LTX-Credence. Unless otherwise agreed to in writing *
*   by LTX-Credence, you have no license to use or exploit this program, and *
*   all use, disclosure, and/or reproduction is prohibited unless authorized *
*   in writing by an officer of LTX-Credence. All Rights Reserved.           *
\****************************************************************************/
/*! @file
 *
 *  Helios SD1 instrument configDriver implementation:
 *   Tailor based BowTie instrument.
 *
 */
#include "core/testerbus/instrument/InstrumentConfig.h"
#include "tailor/config/infrastructure/TailorInstrModule.h"
#include "SV3RegBus.h"
#include "SV3DModule.h"

namespace LTXC 
{
  namespace Helios {

    class HSI1xInstrument : public Tailor::TailorInstrModule {
      Core::JTagFpga _heliosFpga;
      Core::RegisterBus &_regBus;
      SV3RegBus  _rawA; // Channels 1-16
      SV3RegBus  _rawB; // Channels 17-32
      SV3DModule _sv3d; // Introspect module;

    public:
      HSI1xInstrument(const Core::InstrumentId&, Tailor::TailorHwInterface&);
      virtual ~HSI1xInstrument();

      void finalizeConstruction();

      // DUT directly connected to FPGA, Never DUT safe to reload FPGA with loadboard on.
      bool dutSafe (Core::HWContext&) { return false; }

      // Our required methods to implement.
      static void identifyUnisonIDrivers();

      void instantiateDrivers();
      const std::string &getInstallDir() const;
      const std::string &getFactoryName() const;

      int getResourceSpaceSize() const;
      void initBus(const Cosmos::BitMask&);
      void createSpecialGroups();
      bool isAlive( Core::HWContext&, std::ostream *str=0) const;
      void configFinalize( Core::HWContext&, Core::InstrumentConfig::ConfigMode cmode);
      bool checkAndClearStatus(Core::TesterBus::ErrorStatus &);
      // Fully initialize / reset module.
      void selfReset(Core::HWContext&);

      // Adds IP defined registers to test set.
      void addTestRegisters(Core::TestSupport::RegisterSet&, const std::string &modName="") const;
      void addTestHydrants(Core::TestSupport::HydrantSet&, const std::string &modName="") const;

      private: // Disallow copies of any kind.
        HSI1xInstrument(const HSI1xInstrument&);
        HSI1xInstrument &operator=(const HSI1xInstrument&);
    };
  }
}
