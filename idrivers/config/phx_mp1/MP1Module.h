#pragma once
/****************************************************************************\
* (c) Copyright 2012-2014, LTX-Credence Corporation                          *
*   This computer program includes Confidential, Proprietary Information and *
*   is a trade secret of LTX-Credence. Unless otherwise agreed to in writing *
*   by LTX-Credence, you have no license to use or exploit this program, and *
*   all use, disclosure, and/or reproduction is prohibited unless authorized *
*   in writing by an officer of LTX-Credence. All Rights Reserved.           *
\****************************************************************************/
/*! @file
 *
 *  MP1 Board HW management Module.
 *   This objects primary responsibility is to provide a health status and
 *   assist the FPGA load process by defining the FPGA and associated JTagDevice.
 *   It implements:
 *     <constructor> -> instantiate / register FPGA / JTag device(s)
 *                      matching HW topology.
 *                      register status poll items for alarm / busy check support.
 *
 *     isAlive()             -> Fpga is data access is working
 *     checkAndClearStatus() -> Display any latched (and clear) data path
 *                              / alarm conditions (temp/power) warnings.
 *     configFinalize() -> runs after FPGA load and saves FPGA HW Rev info.
 *
 *     selfInit() / selfReset() ->
 *       Reset == Clear any possible lockup conditions
 *                WITHOUT persistent DataLoss.
 *                IE. DO not clear pattern memories.
 *       Init == RESET + Persistent memory initialization.
 *               Reload CalData from file / eeprom as needed.
 *
 *   There are many other methods provided by the base class:
 *     InstrumentConfig -> InstrumentModule which can be overriden
 *                         when further specializations are needed.
 *
*/
#include "instrument_generic/generic/InstrumentBusSM.h"
#include "instrument_generic/fpga/JTagFpga.h"

namespace LTXC {
  namespace Phoenix {
    namespace MP1Instr {

      class MP1Module : public Core::InstrumentModule {
        Core::JTagFpga     _myMPAT;
        Core::JTagFpga     _myXPAT;
        Core::RegisterBus &_myBus;
        Core::Fpga     _cpld1;
        Core::Fpga     _cpld2;
        Core::Fpga     _cpld3;
        Core::Fpga     _cpld4;

        // registered mirrored status used in checkStatus interface.
        Core::HwStatus::ItemPtr _iClockStatus;
        Core::HwStatus::ItemPtr _iBurstErr;
        Core::HwStatus::ItemPtr _iPatBusy;
        Core::HwStatus::ItemPtr _iPatBurstBusy;
        Core::HwStatus::ItemPtr _iPatRunen;
        Core::HwStatus::ItemPtr _iPatKap;
        Core::HwStatus::ItemPtr _iLvlBusy;
        Core::HwStatus::ItemPtr _iPhaseAdjustLoopBusy;
        Core::HwStatus::ItemPtr _iMoonControlMask;
        Core::HwStatus::ItemPtr iVldBusy;
        Core::HwStatus::ItemPtr iVldStatus;
        Core::HwStatus::ItemPtr iDcmpBusy;
        Core::HwStatus::ItemPtr iDcmpStatus;
        Core::HwStatus::ItemPtr iCscBusy;

      public:
        MP1Module(const Core::InstrumentInfo &, Core::RegisterBus &, Core::InstrumentBusSM&);
        ~MP1Module();

        bool validId(Core::HWContext &) { return true /*TODO*/; }
        bool isAlive(Core::HWContext &, std::ostream *str = 0) const;

        bool checkAndClearStatus(Core::TesterBus::ErrorStatus &);

        // Databus integrity check support (BusSmash items).
        void addTestRegisters(Core::TestSupport::RegisterSet &) const;
        void addTestHydrants(Core::TestSupport::HydrantSet &) const;

        void readFpgaRevs(Core::HWContext& hwc, unsigned fpgaRevs[]) const;
        void displayExtra(Core::HWContext&, std::ostream &str, 
                          Core::ConfigDisplay::Flags, const std::string&) const;

      private:
        // One time call after FPGA loading to finalize the config.
        void configFinalize(Core::HWContext &, Core::InstrumentConfig::ConfigMode);
        // Initialize / reset our hw.
        void selfInit(Core::HWContext &);
        void selfReset(Core::HWContext &);

        void initDDS(Core::HWContext &hwc);
        void initOther(Core::HWContext &hwc);
        void initPEs(Core::HWContext &hwc);
        // Disallow copies of any kind.
        MP1Module(MP1Module const &);
        MP1Module &operator=(MP1Module const &);
      };
    }
  }
}
