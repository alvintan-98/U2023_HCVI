#pragma once

/*************************************************************************\
* (c) Copyright 2017 Ltx-Credence Inc, unpublished work.                  *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Credence.  All use, disclosure, and/or       *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/
/*! @file
 *
 *  Phoenix implementation of Diamondx VI1 FRU
 *
 */
#include "config/dmd_vis16/VIS16Board.h"
#include "config/dmd_vis16/VIS16BIModule.h"
#include "core/instrument_generic/generic/Instrument.h"
#include "config/infrastructures/PhxAdaptDInfra/AdapterCPId.h"
#include "config/infrastructures/PhxAdaptDInfra/DmdRegisterDirector.h"
#include "config/infrastructures/PhxAdaptDInfra/BIFpga.h"
#include "VI1SmartMatrix.h"
#include "VI1MezzModule.h"

namespace LTXC
{
  namespace Phoenix {

    class VI1Instrument : public Core::Instrument {
    public:
      VI1Instrument(const Core::InstrumentId&, InstrumentPciFabric&);
      ~VI1Instrument();

      static void identifyUnisonIDrivers();
      const std::string &getInstallDir() const;
      const std::string &getFactoryName() const;

      int getResourceSpaceSize() const;
      void getThreadableRsrcTable(Core::InstrumentBase::ThreadableRsrcTable&);

      bool checkAndClearStatus(Core::TesterBus::ErrorStatus&);

      // Instrument runtime init/reset.
      void initialize(Core::HWContext&);
      void fullReset (Core::HWContext&);
      void fastReset (Core::HWContext&);

    protected:
      // Instrument one-time configuration per-type:
      void instantiateDrivers();

      // Handle powerOn reset special to wait for FPGA flash load to complete
      void powerOnReset(Core::HWContext&);

      // Instrument one-time configuration per-slot:
      //  hwProbe,     find modules and create resources
      //  createSpecialGroups, create special ResourceGroups for the instrument
      //  configFinal, post FPGA loading cleanup
      void hwProbe(Core::HWContext&);
      void createSpecialGroups();
      void configFinalize(Core::HWContext&, Core::InstrumentConfig::ConfigMode);

      void selfFinalReset(Core::HWContext&);

    private:
      DmdRegisterDirector::RegStarter _dmdAccess;
      AdapterCPId         _myBus;
      Phoenix::BIFpga    _BIFpga;
      Diamond::VIS16BIModule _BI;
      Core::InstrumentId  _brdId;
      Diamond::VIS16Board _board;
      VI1SmartMatrix     _matrix;
      VI1MezzanineModule _mezzMod;

      // Disallow copies of any kind.
      VI1Instrument(VI1Instrument const &) = delete;
      VI1Instrument &operator=(VI1Instrument const &) = delete;
    };
  }
}
