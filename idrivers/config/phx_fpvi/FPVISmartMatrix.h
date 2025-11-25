#pragma	once
/*************************************************************************\
* (c) Copyright 2022-2023, Cohu Inc.                                      *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in writing *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.  All Rights Reserved.               *
\*************************************************************************/
#include "config/infrastructures/PhxInfrastruc/databus/SpiCpiRegBus.h"

namespace LTXC {
  namespace PHX_FPVI {

    class FPVISmartMatrix : public Core::InstrumentModule
    {
    public:
      FPVISmartMatrix(Core::InstrumentInfo &, Core::SPI_Bus &, Core::JTagPort &,
                      Core::RegisterBus &, XDB::RegisterTable const &);
      ~FPVISmartMatrix();

      void finalizeConstruction();

      bool isAlive(Core::HWContext &, std::ostream *str=0) const;
      bool checkAndClearStatus(Core::TesterBus::ErrorStatus &);

      void initBus(Cosmos::BitMask const &);
      void createMatrixHwResources();

      void addTestRegisters(Core::TestSupport::RegisterSet &) const;
      void addTestHydrants(Core::TestSupport::HydrantSet &) const;

    private:
      Core::JTagFpga _myFpga;
      Phoenix::SpiCpiRegBus _rawBus;
      Core::RegisterBus &_mtxBus; // The registered version of the rawSBus.

      // registered mirrored status used in checkStatus interface.
      Core::HwStatus::ItemPtr _iMtxErr;
      Core::HwStatus::ItemPtr _iMtxBusyDly;

      // One time call after FPGA loading to finalize the config.
      void configFinalize(Core::HWContext &, Core::InstrumentConfig::ConfigMode);

      // Initialize / reset our hw.
      void selfInit(Core::HWContext &);
      void selfReset(Core::HWContext &);

      // Disallow copies of any kind.
      FPVISmartMatrix(FPVISmartMatrix const &) = delete;
      FPVISmartMatrix &operator=(FPVISmartMatrix const &) = delete;
    };
  }
}

