#pragma once
/*************************************************************************\
* (c) Copyright 2013-2013, LTX-Credence Corporation
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in
*   writing by LTX-Credence, you have no license to use or exploit this
*   program, and all use, disclosure, and/or reproduction is prohibited
*   unless authorized in writing by an officer of LTX-Credence.
*   All Rights Reserved.
\*************************************************************************/

/*! @file
 *
 *  GX1Board HW management Module.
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
#include "core/instrument_generic/generic/InstrumentModule.h"
#include "core/instrument_generic/fpga/JTagFpga.h"
#include "testerbus/hwaccess/HwStatus.h"

namespace LTXC {
  namespace Phoenix {
    namespace GX1Instr {

      class GX1BrdHwSection : public Core::InstrumentModule {
        Core::JTagFpga     _myFpga;
        Core::RegisterBus &_myBus;

        // registered mirrored status used in checkStatus interface.
		Core::HwStatus::ItemPtr _iBurstErr; // BURST_ERR
		Core::HwStatus::ItemPtr _iLvlBusy;  // LEVEL_BUSY
		Core::HwStatus::ItemPtr _iCapDone;  // CAPTURE_DONE
		Core::HwStatus::ItemPtr _iCpuFlag;  // CPU_FLAG
		Core::HwStatus::ItemPtr _iPatFlag3; // PAT_FLAG3
		Core::HwStatus::ItemPtr _iPatFlag2; // PAT_FLAG2
		Core::HwStatus::ItemPtr _iPatFlag1; // PAT_FLAG1
		Core::HwStatus::ItemPtr _iPatDone;  // PAT_DONE
		Core::HwStatus::ItemPtr _iPriming;  // PAT_PRIMING
		Core::HwStatus::ItemPtr _iKapBusy;  // KEEP_ALIVE
		Core::HwStatus::ItemPtr _iPatBusy;  // PAT_BUSY    = Pattern busy from segment order table:
		Core::HwStatus::ItemPtr _iPatRunEn; // PAT_RUN_EN  = Pattern primed or running
		Core::HwStatus::ItemPtr _iAdcBusy;  // ADC_BUSY in register LVL_STATUS
		Core::HwStatus::ItemPtr _iVldBusy;  // BUSY status from VLD_CSR
		Core::HwStatus::ItemPtr _iVldCrc;   // BAD_CRC32 status from VLD_CSR
		Core::HwStatus::ItemPtr _iVldCnt;   // V_CNT_MISMATCH status from VLD_CSR
		Core::HwStatus::ItemPtr _iVldCache; // CACHE_ERROR status from VLD_CSR
		Core::HwStatus::ItemPtr _iVldSm;    // VLD_CSR_VLD_SM status from VLD_CSR


      public:
        GX1BrdHwSection(const Core::InstrumentInfo &, Core::RegisterBus &, Core::JTagPort &);
        ~GX1BrdHwSection();
        void finalizeConstruction();

        bool validId(Core::HWContext &) { return true; }
        bool isAlive(Core::HWContext &, std::ostream *str = 0) const;

        bool checkAndClearStatus(Core::TesterBus::ErrorStatus &);

        // Databus integrity check support (BusSmash items).
        void addTestRegisters(Core::TestSupport::RegisterSet &) const;
        void addTestHydrants(Core::TestSupport::HydrantSet &) const;
	void displayExtra(Core::HWContext& context, std::ostream &str, 
			  Core::ConfigDisplay::Flags flgs, const std::string &offsIn) const;

      private:
        // One time call after FPGA loading to finalize the config.
        void configFinalize(Core::HWContext &, Core::InstrumentConfig::ConfigMode);
        // Initialize / reset our hw.
        void selfInit(Core::HWContext &);
        void selfReset(Core::HWContext &);
        // initDDS is called from selfReset(), for segment 1 only
        void initDDS(Core::HWContext &);
        void testProgUnload(Core::HWContext &);

        // Disallow copies of any kind.
        GX1BrdHwSection(GX1BrdHwSection const &);
        GX1BrdHwSection &operator=(GX1BrdHwSection const &);
      };
    }
  }
}
