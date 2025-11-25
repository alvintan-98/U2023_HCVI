#pragma once
/*************************************************************************\
* (c) Copyright 2022-2023, Cohu Inc.                                      *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in writing *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.  All Rights Reserved.               *
\*************************************************************************/
#include "instrument_generic/fpga/CpldFpga.h"
#include "instrument_generic/fpga/JTagFpga.h"
#include "instrument_generic/generic/InstrumentModule.h"
#include "testerbus/hwaccess/HwStatus.h"

namespace LTXC {
  namespace PHX_FPVI {

    class FPVIModule : public Core::InstrumentModule
    {
    public:
      FPVIModule(Core::InstrumentInfo const &, Core::RegisterBus &);
      ~FPVIModule();

      bool isAlive(Core::HWContext &, std::ostream *str=0) const;

      bool checkAndClearStatus(Core::TesterBus::ErrorStatus &);

      void addTestRegisters(Core::TestSupport::RegisterSet &) const;
      void addTestHydrants(Core::TestSupport::HydrantSet &) const;
      void constructJtagChain(Core::JTagPort &);

    protected:
      // One time call after FPGA loading to finalize the config.
      void configFinalize(Core::HWContext &, Core::InstrumentConfig::ConfigMode);
      // Initialize / reset our hw.
      void selfInit(Core::HWContext &);
      void selfReset(Core::HWContext &);

    private:
      // The FPGAs that can be programed for software release updates.
      Core::JTagFpga _BI_Fpga;
      Core::CpldFpga _cpld1;
      Core::CpldFpga _cpld2;
      Core::CpldFpga _cpld3;
      Core::CpldFpga _cpld4;
      Core::CpldFpga _cpld5;
      Core::CpldFpga _cpld6;
      Core::CpldFpga _cpld7;
      Core::CpldFpga _cpld8;
      Core::RegisterBus &_myBus;

      // Status poller items
      Core::HwStatus::ItemPtr _iAdcBusy; // ADC_BUSY: Measure busy for each channel.
      Core::HwStatus::ItemPtr _iAdcBusyCh1; // ADC_BUSY: Measure busy for channel 1.
      Core::HwStatus::ItemPtr _iAdcBusyCh2; // ADC_BUSY: Measure busy for channel 2.
      Core::HwStatus::ItemPtr _iAdcBusyCh3; // ADC_BUSY: Measure busy for channel 3.
      Core::HwStatus::ItemPtr _iAdcBusyCh4; // ADC_BUSY: Measure busy for channel 4.
      Core::HwStatus::ItemPtr _iAdcBusyCh5; // ADC_BUSY: Measure busy for channel 5.
      Core::HwStatus::ItemPtr _iAdcBusyCh6; // ADC_BUSY: Measure busy for channel 6.
      Core::HwStatus::ItemPtr _iAdcBusyCh7; // ADC_BUSY: Measure busy for channel 7.
      Core::HwStatus::ItemPtr _iAdcBusyCh8; // ADC_BUSY: Measure busy for channel 8.
      Core::HwStatus::ItemPtr _iAwgBusy; // AWG_CTL_BUSY: AWG control busy for each channel.
      Core::HwStatus::ItemPtr _iChCtlBusy; // CH_CTL_BUSY:  Channel control busy for each channel. It's triggered by channel register read/write request.
      Core::HwStatus::ItemPtr _iRailDacBusy; // RAIL_DAC_BUSY: One of the rail DAC ramping in process.
      Core::HwStatus::ItemPtr _iChanMasterErr; // CHANMSTR_ERR: Related to the register RLY_I_SHARE_ERR.
      Core::HwStatus::ItemPtr _iLbPresent; // LB_PRESENT: Check if the loadboard is on.
      Core::HwStatus::ItemPtr _iLbPresentErr; // LB_PRESENT_ERR: Loadboard is not on and the hardware state is reset.

      // Disallow copies of any kind.
      FPVIModule(FPVIModule const &) = delete;
      FPVIModule &operator=(FPVIModule const &) = delete;
    };
  }
}
