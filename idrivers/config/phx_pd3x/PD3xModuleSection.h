#pragma once
/*************************************************************************\
* (c) Copyright 2020-2020, Cohu Inc.
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of Cohu.  Unless otherwise agreed to in
*   writing by Cohu, you have no license to use or exploit this
*   program, and all use, disclosure, and/or reproduction is prohibited
*   unless authorized in writing by an officer of Cohu.
*   All Rights Reserved.
\*************************************************************************/

/*! @file
 *
 *  PD3x Board HW management Module.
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
#include <sys/time.h>
#include "core/instrument_generic/generic/InstrumentModule.h"
#include "core/instrument_generic/fpga/JTagFpga.h"
#include "testerbus/hwaccess/HwStatus.h"

namespace LTXC {
namespace Phoenix {
namespace PD3xInstr {

    class PD3xModuleSection : public Core::InstrumentModule {
        Core::JTagFpga     _myFpga;
        Core::RegisterBus &_myBus;

       // To minimize the test time overhead when waiting the status busy bit, comment out the unuse status bits.
       // If any commented out status bit is needed, just uncomment out for that bit

        // registered mirrored status used in checkStatus interface.
        //Core::HwStatus::ItemPtr _iClockStatus;  // PLL_ERR
        Core::HwStatus::ItemPtr _iMeasBusy;     // MEASURE
        Core::HwStatus::ItemPtr _iDacBusy;      // DAC0
        Core::HwStatus::ItemPtr _iCpswBusy;     // CPSW
        Core::HwStatus::ItemPtr _iChswBusy;     // CHSW
        Core::HwStatus::ItemPtr _iAdcModeBusy;  // SS_PEND
        Core::HwStatus::ItemPtr _iAdcPdBusy;    // ADC_PD_BUSY
        //Core::HwStatus::ItemPtr _iCnvStatus;    // CNV_ERR
        Core::HwStatus::ItemPtr _iPmuSpiBusy;   // PMU_SPI
        Core::HwStatus::ItemPtr _iPeBusy;       // PE_BUSY
	Core::HwStatus::ItemPtr _iBurstErr;     // BURST_ERR
	Core::HwStatus::ItemPtr _iCpuFlag;      // CPU_FLAG
	//Core::HwStatus::ItemPtr _iPatFlag3;     // PAT_FLAG3
	//Core::HwStatus::ItemPtr _iPatFlag2;     // PAT_FLAG2
	//Core::HwStatus::ItemPtr _iPatFlag1;     // PAT_FLAG1
	//Core::HwStatus::ItemPtr _iPatDone;      // PAT_DONE
	//Core::HwStatus::ItemPtr _iPriming;      // PAT_PRIMING
	Core::HwStatus::ItemPtr _iKapBusy;      // KEEP_ALIVE
	Core::HwStatus::ItemPtr _iPatBusy;      // PAT_BUSY    = Pattern busy from segment order table:
	Core::HwStatus::ItemPtr _iPatRunEn;     // PAT_RUN_EN  = Pattern primed or running
        Core::HwStatus::ItemPtr _iDdrInit;      // DDR_INIT
        Core::HwStatus::ItemPtr _iVldBusy;      // VLD_CSR_BUSY
        Core::HwStatus::ItemPtr _iVldCrc;       // VLD_CRC
        Core::HwStatus::ItemPtr _iVldCnt;       // VLD_CNT
        Core::HwStatus::ItemPtr _iVldCache;     // VLD_CACHE
        Core::HwStatus::ItemPtr _iVldSm;        // VLD_SM

    public:
        PD3xModuleSection(const Core::InstrumentInfo &, Core::RegisterBus &, Core::JTagPort &);
        ~PD3xModuleSection();
        void finalizeConstruction();

        bool validId(Core::HWContext &) { return true; }
        bool isAlive(Core::HWContext &, std::ostream *str = 0) const;

        bool checkAndClearStatus(Core::TesterBus::ErrorStatus &);

        // Databus integrity check support (BusSmash items).
        void addTestRegisters(Core::TestSupport::RegisterSet &) const;
        void addTestHydrants(Core::TestSupport::HydrantSet &) const;

    private:
        // One time call after FPGA loading to finalize the config.
        void configFinalize(Core::HWContext &, Core::InstrumentConfig::ConfigMode);
        // Initialize / reset our hw.
        int buildPmuCmd(int rw, int parallel, int regBit, int centBit, int dacFunc, int rsrcAddr);
        void selfInit(Core::HWContext &);
        void selfReset(Core::HWContext &);

        // Disallow copies of any kind.
        PD3xModuleSection(PD3xModuleSection const &);
        PD3xModuleSection &operator=(PD3xModuleSection const &);
    };

    // The PD3xTimer untility is used to calculate the elapse time between switching the compliance mode
    // in the configFinalize() function and before resetting ADC in the selfReset() function.
    // It requires 2 sec after switching the compliance mode of the last slot and before resetting ADC of the
    // first slot. Since configFinalize() and selfReset() are called per slot, we cannot tell what is the
    // configFinalize() call of the last slot and the selfReset() call of the first slot.
    // To solve this problem, we need to call startTimer() after switching compliance mode in each 
    // configFinalize() call and then call elapseTime() before resetting ADC in selfReset() of the first
    // slot. If the elapse time is less than 2 sec, we need to wait for the amount (2 sec - elapseTime);
    // otherwise, we don't need to wait. Then we need to call resetTimer() to set the start time to 0 sec.
    // This way, the elapse time will be bigger the 2 sec in selfReset() of the next slots and we don't 
    // need to wait.
    //
    // Note: we don't want to wait 2 sec each time when switching the compliance mode in configFinalize().
    // If many PD3x insturments on the tester, this will cause a lot of test time.

    class PD3xTimer
    {
    private:
        PD3xTimer(); // Singleton existence.
        ~PD3xTimer() {}
        PD3xTimer(const PD3xTimer&);
        PD3xTimer &operator=(const PD3xTimer&);

        timeval m_startTime;

    public:
        static PD3xTimer &Reference(); // Get Singleton reference.

        void startTimer();
        // elapse time is in seconds
        double elapseTime() const;
        void resetTimer();
    };

} // namespace PD3xInstr
} // namespace Phoenix
} // namespace LTXC
