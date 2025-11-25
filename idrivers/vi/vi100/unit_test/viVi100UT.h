#pragma once
/*************************************************************************\
* (c) Copyright 2021-2025, Cohu Inc.                                      *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in writing *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.                                     *
*   All Rights Reserved.                                                  *
\*************************************************************************/
//-----------------------------------------------------------------------------
// viVi100UT.h
// - the contents of various items in this file are also in /vobs/idrivers/tmu/vi100_tmu/unit_test/tmuVi100UT.h
// - endeavor to keep the common items in sync. 
//-----------------------------------------------------------------------------
#include "UnisonDriver.h"
#include "XDB/Phoenix/derived/registers/PHX_VI100.h"
#include "config/phx_vi100/VI100Globals.h"
#include "support_lib/vi100/vi100UnitTestDebug.h"
#include "support_lib/vi100/config/vi100CommonUtil.h"
#include "support_lib/vi100/config/vi100ConfigSupport.h"
#include "support_lib/vi100/config/vi100ChannelGangSupport.h"
#include "instrument_generic/generic/Instrument.h"
#include "testerbus/manager/InstrumentTable.h"
#include "testerbus/resource/SlotRsrcIter.h"
#include "testerbus/resource/RsrcItemIter.h"
#include "testerbus/resource/SitelessHwResource.h"
#include "utl_PinML.h"   // for utl_IPinML and utl_PinMCast
#include <functional>
#include <sys/stat.h>
#include <unistd.h>
#include <fcntl.h>
#include <bitset>
#include <sys/utsname.h>

using namespace LTXC;
using namespace LTXC::PHX_VI100;

using LTXC::VI100_SUP_LIB::isDxV;
using LTXC::VI100_SUP_LIB::isDMDx;
using LTXC::VI100_SUP_LIB::constmax;
using LTXC::VI100_SUP_LIB::constmin;
using LTXC::VI100_SUP_LIB::ClampsV;
using LTXC::VI100_SUP_LIB::ClampsI;
// A channels Measure trigger can not be connected to more than 1 trigger type; similarly for a channels Source trigger.
// Use this to set the type of trigger for default/non-default checking: VI_TRIGGER_START or VI_TRIGGER_STEP.
#define TEST_NON_DEFAULT_TRIGGER_TYPE  VI_TRIGGER_START  // use VI_TRIGGER_START because AWG internal timer usage happens with Start not Step triggering.
#define ENABLE_HOT_SWITCH_CHK // This can only be enabled with VIC 3.1.9 or newer version
//#define ENABLE_HOT_SWITCH_DEBUG
//#define DEBUG_SET_CHANNEL_SWITCHES

namespace VI100_VI_UT
{
    //----------------------------------------------------------------------------
    // Global pointers
    // Initialization of these pointers can occur here since this is a utso
    //----------------------------------------------------------------------------
    UTL_DRIVER_MANAGER *dvrMgr = UTL_DRIVER_MANAGER::GetDriverManager();
    UTL_DRIVER *drvVi100 = dvrMgr->GetDriver(LTXC::VI100_VI::DRIVER_NAME);

    //----------------------------------------------------------------------------
    // Global constants
    //----------------------------------------------------------------------------
    double constexpr VIC_RTC_TICK(500.0e-9);
    double constexpr DIG_STEP_LSB(10e-9);

    double constexpr VI100_DEF_FCM_IRNG      (5.0e-3);
    double constexpr VI100_MAX_RAIL_VMAX     (100.0);
    double constexpr VI100_MIN_RAIL_VMAX     (  0.0);
    double constexpr VI100_DEF_RAIL_VMAX     (  1.5);
    double constexpr VI100_MAX_RAIL_VMIN     (  0.0);
    double constexpr VI100_MIN_RAIL_VMIN     (-45.0);
    double constexpr VI100_DEF_RAIL_VMIN     ( -1.5);
    double constexpr VI100_BALANCED_RAIL_VMAX( 25.0);
    double constexpr VI100_BALANCED_RAIL_VMIN(-25.0);
    double constexpr VI100_NEGATIVE_RAIL_VMAX(  0.0);
    double constexpr VI100_NEGATIVE_RAIL_VMIN(-45.0);
    double constexpr VI100_POSITIVE_RAIL_VMAX( 45.0);
    double constexpr VI100_POSITIVE_RAIL_VMIN(  0.0);
    double constexpr VI100_HIGH_POSITIVE_RAIL_VMAX(100.0);
    double constexpr VI100_HIGH_POSITIVE_RAIL_VMIN(  0.0);

    double constexpr VI100_MAX_FORCEV(100.0);
    double constexpr VI100_MIN_FORCEV(-45.0);
    double constexpr VI100_DEF_FORCEV(  0.0);

    double constexpr VI100_MAX_FORCE_VRANGE(100.0);
    double constexpr VI100_MIN_FORCE_VRANGE(-45.0);
    double constexpr VI100_DEF_FORCE_VRANGE(  2.5);

    double constexpr VI100_MAX_FORCEI( 0.5);
    double constexpr VI100_MIN_FORCEI(-0.5);
    double constexpr VI100_DEF_FORCEI( 0.0);

    double constexpr VI100_MAX_FORCE_IRANGE( 0.5             );
    double constexpr VI100_MIN_FORCE_IRANGE(-0.5             );
    double constexpr VI100_DEF_FORCE_IRANGE(VI100_DEF_FCM_IRNG);

    double const     VI100_DEF_INVALID_MEASURE_VALUE(UTL_FAIL_VALUE   );
    double constexpr VI100_MAX_MEASURE_IRANGE       ( 0.5             );
    double constexpr VI100_MIN_MEASURE_IRANGE       (-0.5             );
    double constexpr VI100_DEF_MEASURE_IRANGE       (VI100_DEF_FCM_IRNG);

    double constexpr VI100_MAX_MEASURE_VRANGE       (100.0         );
    double constexpr VI100_MIN_MEASURE_VRANGE       (-45.0         );
    double constexpr VI100_DEF_MEASURE_VRANGE       (100.0         );

    double constexpr VI100_MAX_MEASURE_DIFF_VRANGE  ( 6.0          );
    double constexpr VI100_MIN_MEASURE_DIFF_VRANGE  (-6.0          );
    double constexpr VI100_DEF_MEASURE_DIFF_VRANGE  ( 6.0          );

    double constexpr VI100_MAX_MEASURE_TRIGGER_DELAY(1.31071e-3    );
    double constexpr VI100_MIN_MEASURE_TRIGGER_DELAY(-512.0e-6     );
    double constexpr VI100_DEF_MEASURE_TRIGGER_DELAY(0.0           );
    double constexpr VI100_MEASURE_TRIGGER_DELAY_LSB(10.0e-9       );

    double constexpr VI100_MAX_MEASURE_DELAY        (20.97201e-3   );
    double constexpr VI100_MIN_MEASURE_DELAY        (VIC_RTC_TICK  );
    double constexpr VI100_DEF_MEASURE_DELAY        (VIC_RTC_TICK  );

    double constexpr VI100_MIN_MEASURE_DELAY_MVD    (5.0e-6        ); // MVD_SAMPLE_INT_VAL_RESET * 1e-8
    double constexpr VI100_DEF_MEASURE_DELAY_MVD    (5.0e-6        ); // MVD_SAMPLE_INT_VAL_RESET * 1e-8

    unsigned constexpr VI100_DEF_MVD_SAMPLE_INT     (LTXC::PHX_VI100::SEG1::VIC::MVD_SAMPLE_INT_VAL_RESET);
    unsigned constexpr VI100_DEF_MVD1_ADC_ACT       (LTXC::PHX_VI100::SEG1::VIC::MVD_ADC_CSR_MVD1_ADC_ACT >> LTXC::PHX_VI100::SEG1::VIC::MVD_ADC_CSR_MVD1_ADC_ACT_OFFSET);
    unsigned constexpr VI100_DEF_MVD2_ADC_ACT       (LTXC::PHX_VI100::SEG1::VIC::MVD_ADC_CSR_MVD2_ADC_ACT >> LTXC::PHX_VI100::SEG1::VIC::MVD_ADC_CSR_MVD2_ADC_ACT_OFFSET);

    unsigned constexpr VI100_MAX_MEASURE_SAMPLES    (1 << 18       );
    unsigned constexpr VI100_MIN_MEASURE_SAMPLES    (1             );
    unsigned constexpr VI100_DEF_MEASURE_SAMPLES    (1             );

    unsigned constexpr VI100_SIM_MAX_DDRDAT_DEPTH   (1 << 17       );
    unsigned constexpr VI100_SIM_MAX_MEASURE_SAMPLES(VI100_SIM_MAX_DDRDAT_DEPTH / LTXC::PHX_VI100::MAX_CHANNELS_PER_SEGMENT - 1);

    unsigned constexpr VI100_MAX_SAMPLES_AVG_COUNT  ((1 << 11));
    unsigned constexpr VI100_MIN_SAMPLES_AVG_COUNT  (1        );
    unsigned constexpr VI100_DEF_SAMPLES_AVG_COUNT  (1        );

    unsigned constexpr VI100_MAX_SAMPLES_FW_ACCUMULATION (VI100_MAX_SAMPLES_AVG_COUNT + 1);

    double constexpr VI100_MAX_BANDWIDTH(640.0e3);
    double constexpr VI100_MIN_BANDWIDTH(5.0e3  );
    double constexpr VI100_DEF_BANDWIDTH(5.0e3  );

    double constexpr VI100_MAX_COMPENSATION_VCLOAD(100.0e-6);
    double constexpr VI100_MIN_COMPENSATION_VCLOAD(0.0     );
    double constexpr VI100_DEF_COMPENSATION_VCLOAD(0.0     );

    double constexpr VI100_MAX_TIMEOUT(120.0);
    double constexpr VI100_MIN_TIMEOUT(  0.0);
    double constexpr VI100_DEF_TIMEOUT(  1.0);

    double constexpr VI100_MAX_CONFIG_I( 0.5);
    double constexpr VI100_MIN_CONFIG_I(-0.5);
    double constexpr VI100_DEF_CONFIG_I( 0.5);

    double constexpr VI100_MAX_CONFIG_V(  100);
    double constexpr VI100_MIN_CONFIG_V(-45.0);
    double constexpr VI100_DEF_CONFIG_V(  100);

    double constexpr VI100_MAX_CLAMPI_MAX(0.5              );
    double constexpr VI100_MIN_CLAMPI_MAX(0.0              );
    double constexpr VI100_DEF_CLAMPI_MAX(VI100_DEF_FCM_IRNG);

    double constexpr VI100_MAX_CLAMPI_MIN( 0.0              );
    double constexpr VI100_MIN_CLAMPI_MIN(-0.5              );
    double constexpr VI100_DEF_CLAMPI_MIN(-VI100_DEF_FCM_IRNG);

    double constexpr VI100_MAX_CLAMPV_MAX(100.0         );
    double constexpr VI100_MIN_CLAMPV_MAX(  0.0         );
    double constexpr VI100_DEF_CLAMPV_MAX(  2.5         );

    double constexpr VI100_MAX_CLAMPV_MIN(  0.0          );
    double constexpr VI100_MIN_CLAMPV_MIN(-45.0          );
    double constexpr VI100_DEF_CLAMPV_MIN( -2.5          );

    VI_MEASURE_MODE constexpr VI100_DEF_MEASURE_MODE(VI_MEASURE_AVERAGE);
    VI_MEASURE_TYPE constexpr VI100_DEF_MEASURE_TYPE(VI_MEASURE_V);

    double constexpr VI100_DEF_MEASURE_FILTER_FREQUENCY (1e+06  );
    bool   constexpr VI100_DEF_AMMETERCOMPENSATION_STATE(false  );
    double constexpr VI100_DEF_WAVEFORM_RANGE           (2.5    );
    double constexpr VI100_MAX_WAVEFORM_SAMPLE_RATE     (500.0e3);
    double constexpr VI100_MIN_WAVEFORM_SAMPLE_RATE     (1.0 / (2e-6 + (LTXC::PHX_VI100::SEG1::VIC::AWG_TRG_TIMER_VAL_LSB * LTXC::PHX_VI100::SEG1::VIC::AWG_TRG_TIMER_VAL)));
    double constexpr VI100_DEF_WAVEFORM_SAMPLE_RATE     (500.0e3);
    unsigned constexpr VI100_MAX_WAVEFORM_SAMPLE        (65536  );
    unsigned constexpr VI100_MIN_WAVEFORM_SAMPLE        (2      );
    unsigned constexpr VI100_DEF_WAVEFORM_SAMPLE        (2      );
    unsigned constexpr VI100_MAX_WAVEFORM_LOOP_COUNT    (262144 );
    unsigned constexpr VI100_MIN_WAVEFORM_LOOP_COUNT    (0      );
    unsigned constexpr VI100_DEF_WAVEFORM_LOOP_COUNT    (0      );
    unsigned constexpr VI100_MAX_WAVEFORM_MEM_SIZE      (8 * 1024 * 1024);
    double constexpr VI100_MAX_GATE_TIME                (8.38   );
    double constexpr VI100_MIN_GATE_TIME                (0.5e-3 );
    bool   constexpr VI100_DEF_TRANSIENT_ENABLE         (false  );
    double constexpr VI100_DEF_TRANSIENT_HIGH_LIMIT     (100.0  );
    double constexpr VI100_DEF_TRANSIENT_LOW_LIMIT      (-45.0  );
    double constexpr VI100_MAX_TRANSIENT_VLIMIT         (100.0  );
    double constexpr VI100_MIN_TRANSIENT_VLIMIT         (-45.0  );
    double constexpr VI100_MAX_TRANSIENT_ILIMIT         (0.5    );
    double constexpr VI100_MIN_TRANSIENT_ILIMIT         (-0.5   );
    bool   constexpr VI100_DEF_AUTO_RAILS_STATE         (true   );

    VI_RAILS_MODE        const     VI100_DEF_RAILS_MODE       (static_cast<VI_RAILS_MODE>((int)UTL_VOID_VALUE));
    VI_COMPENSATION_TYPE constexpr VI100_DEF_COMPENSATION_TYPE(VI_COMP_MIN_OVERSHOOT );
    VI_ACCURACY_MODE     constexpr VI100_DEF_ACCURACY_MODE    (VI_ACCURACY_HIGH      );
    VI_MEASURE_TYPE      constexpr VI100_DEF_TRANSIENT_TYPE   (VI_MEASURE_V          );
    VI_TRANSIENT_STATUS  constexpr VI100_DEF_TRANSIENT_MODE   (VI_TRANSIENT_TRIP_NONE);
    char                 constexpr VI100_DEF_SYNC_REF[]       = "";
    unsigned constexpr  VI100_DEF_ALARM_MASK(VI_ALARM_NONE);
    unsigned constexpr  VI100_DEF_ALARM_UNMASK(VI_ALARM_CLAMP_MAX | VI_ALARM_CLAMP_MIN | VI_ALARM_CLAMP | VI_ALARM_DUTY_CYCLE | VI_ALARM_GATE | VI_ALARM_UNDERCURRENT | VI_ALARM_TEMP | VI_ALARM_MEASURE_OVERFLOW |
                                        VI_ALARM_MEASURE_UNDERFLOW | VI_ALARM_TRANSIENT_HIGHLIMIT | VI_ALARM_TRANSIENT_LOWLIMIT | VI_ALARM_KELVIN_LOW | VI_ALARM_KELVIN_HIGH | VI_ALARM_TRIGGER |
                                        VI_ALARM_MEASURE_TRIGGER | VI_ALARM_SOURCE_TRIGGER | VI_ALARM_OVERCURRENT);

    char   constexpr ITRG_CSR_REG_NAME[]            = "ITRG_CSR";
    char   constexpr ITRG_CSR_P_REG_NAME[]          = "ITRG_CSR_P";
    char   constexpr FCM_CSR_REG_NAME[]             = "FCM_CSR";
    char   constexpr CONNECT_CSR_REG_NAME[]         = "CONNECT_CSR";
    char   constexpr DUT_CONNECT_REG_NAME[]         = "DUT_CONNECT";
    char   constexpr FV_REF_REG_NAME[]              = "FV_REF";
    char   constexpr FV_COR_REG_NAME[]              = "FV_COR";
    char   constexpr FI_REF_REG_NAME[]              = "FI_REF";
    char   constexpr FI_COR_REG_NAME[]              = "FI_COR";
    char   constexpr ICL_REF_REG_NAME[]             = "ICL_REF";
    char   constexpr ICL_COR_REG_NAME[]             = "ICL_COR";
    char   constexpr VCL_REF_REG_NAME[]             = "VCL_REF";
    char   constexpr VCL_COR_REG_NAME[]             = "VCL_COR";
    char   constexpr DIG_AVG_REG_NAME[]             = "DIG_AVG";
    char   constexpr DIG_START_REG_NAME[]           = "DIG_START";
    char   constexpr DIG_STEP_REG_NAME[]            = "DIG_STEP";
    char   constexpr DIG_CSR_REG_NAME[]             = "DIG_CSR";
    char   constexpr DIG_MV_DATA_REG_NAME[]         = "DIG_MV_DATA";
    char   constexpr DIG_MI_DATA_REG_NAME[]         = "DIG_MI_DATA";
    char   constexpr VIC_AWG_TR_STAT_REG_NAME[]     = "VIC_AWG_TR_STAT";
    char   constexpr VIC_STAT_REG_NAME[]            = "VIC_STAT";
    char   constexpr VIC_SAFETY_REG_NAME[]          = "VIC_SAFETY";
    char   constexpr DBG_CON_REG_NAME[]             = "DBG_CON";
    char   constexpr HOTSWITCH_CHK_REG_NAME[]       = "HOTSWITCH_CHK";
    char   constexpr VIC_GCSR_REG_NAME[]            = "VIC_GCSR";
    char   constexpr VIC_CAPTURE_TD_STAT_REG_NAME[] = "VIC_CAPTURE_TD_STAT";
    char   constexpr VIC_OVF_STAT_REG_NAME[]        = "VIC_OVF_STAT";
    char   constexpr VIC_CHAN_BSY_REG_NAME[]        = "VIC_CHAN_BSY";
    char   constexpr VIC_SETTLE_REG_NAME[]          = "VIC_SETTLE";
    char   constexpr SETTLE_CTL_REG_NAME[]          = "SETTLE_CTL";
    char   constexpr PULSE_STAT_REG_NAME[]          = "PULSE_STAT";
    char   constexpr VIC_DIG_TR_STAT_REG_NAME[]     = "VIC_DIG_TR_STAT";
    char   constexpr VIC_AWG_BSY_REG_NAME[]         = "VIC_AWG_BSY";
    char   constexpr VIC_FASTCLP_FCM_ERR_REG_NAME[] = "VIC_FASTCLP_FCM_ERR";
    char   constexpr VIC_ICL_ALM_REG_NAME[]         = "VIC_ICL_ALM";
    char   constexpr VIC_VCL_ALM_REG_NAME[]         = "VIC_VCL_ALM";
    char   constexpr RAIL_CSR_REG_NAME[]            = "RAIL_CSR";
    char   constexpr RAIL_REF_REG_NAME[]            = "RAIL_REF";
    char   constexpr RAIL_COR_REG_NAME[]            = "RAIL_COR";
    char   constexpr SAMPLE_CNT_REG_NAME[]          = "SAMPLE_CNT";
    char   constexpr DBG_SCRATCH_REG_NAME[]         = "DBG_SCRATCH";
    char   constexpr DDR_CH_P_REG_NAME[]            = "DDR_CH_P";
    char   constexpr MVD_ADC_CSR_REG_NAME[]         = "MVD_ADC_CSR";
    char   constexpr MVD_SAMPLE_INT_REG_NAME[]      = "MVD_SAMPLE_INT";
    char   constexpr ACT_SETTLE_REG_NAME[]          = "ACT_SETTLE";
    char   constexpr AWG_START_REG_NAME[]           = "AWG_START";
    char   constexpr AWG_END_REG_NAME[]             = "AWG_END";
    char   constexpr AWG_STEP_SZ_REG_NAME[]         = "AWG_STEP_SZ";
    char   constexpr AWG_NUM_POINTS_REG_NAME[]      = "AWG_NUM_POINTS";
    char   constexpr AWG_NUM_LOOPS_REG_NAME[]       = "AWG_NUM_LOOPS";
    char   constexpr AWG_CSR_REG_NAME[]             = "AWG_CSR";
    char   constexpr AWG_TRG_TIMER_REG_NAME[]       = "AWG_TRG_TIMER";
    char   constexpr DDR_BIST_CSR_REG_NAME[]        = "DDR_BIST_CSR";
    char   constexpr EVRDBG_REG_NAME[]              = "EVRDBG";
    char   constexpr SEG0_CTL_REG_NAME[]            = "SEG0";
    double constexpr VI100_RAILS_REG_OVERHEAD_POS(3.3);
    double constexpr VI100_RAILS_REG_OVERHEAD_POS2(0.7);
    double constexpr VI100_RAILS_REG_OVERHEAD_NEG(-3.3);
    double constexpr VI100_RAILS_POWER_OVERHEAD_POS(VI100_RAILS_REG_OVERHEAD_POS);
    double constexpr VI100_RAILS_POWER_OVERHEAD_NEG(VI100_RAILS_REG_OVERHEAD_NEG);
    double constexpr VI100_RAILS_VPOS_MIN(3.0);
    double constexpr VI100_RAILS_VNEG_MAX(-3.0);
    double constexpr VI100_RAILS_MIN_SPAN(3.0);
    double constexpr VI100_RAILS_MAX_REGULAR_VOLTAGE(VI100_POSITIVE_RAIL_VMAX     );
    double constexpr VI100_RAILS_MAX_HIGH_VOLTAGE   (VI100_HIGH_POSITIVE_RAIL_VMAX);
    double constexpr VI100_RAILS_POS_EN100(110.0);
    double constexpr VI100_RAILS_MAX_I(VI100_MAX_FORCE_IRANGE);
    double constexpr VI100_RAILS_MAX_I_EN100(0.02);
    double constexpr VI100_RAILS_MIN_I(VI100_MIN_FORCE_IRANGE);
    double constexpr VI100_RAILS_MIN_I_EN100(-0.02);
    double constexpr VI100_BOOST_SUPPLY_OVERHEAD_VOLTAGE(24.0); // 24V
    double constexpr VI100_SUPPLY_CIRCUITRY_QUIESCENT_CURRENT(0.001); // 1mA
    double constexpr VI100_BOOST_CIRCUITRY_QUIESCENT_CURRENT(0.004); // 4mA
    double constexpr VI100_DEF_MAX_DISSIPATED_POWER(3.4); // 3.4W (FW uses 3.5W)
    uint32_t constexpr VI100_RAIL_REF_POS_EN100_ENDPOINT_VALUE(0x2F03);  // DAC code 12034.566 rounded for 49.0v (45.0 + overheadPos + overheadPos2)
    double constexpr VI100_GANG_FACTOR_MIN(1.0);
    double constexpr VI100_GANG_FACTOR_MAX(4.0);
    double constexpr VI100_DEF_TEST_KELVIN_TOLERANCE_RATIO(0.05);
    double constexpr VI100_DEF_TEST_KELVIN_TOLERANCE_OFFSET(2e-3);

    unsigned constexpr VI100_FORCE_CHANGE_TIME_US(15000);               // 15ms
    unsigned constexpr VI100_CAL_SWITCH_CONNECT_SETTLE_TIME_US(300);    // 0.3ms
    unsigned constexpr VI100_CAL_SWITCH_DISCONNECT_SETTLE_TIME_US(50);  // 0.05ms
    unsigned constexpr ACTIVE_SETTLE_MIN_TIMEOUT_US(100);               // FIXME: actual is 80uS but for now use guardbanded value
    unsigned constexpr ACTIVE_SETTLE_MAX_TIMEOUT_US(500000);            // 500ms

    unsigned constexpr NUM_TESTS_VG(2);

    double constexpr PRECISION(0.0);

    //----------------------------------------------------------------------------
    // FW values and limits

    //----------------------------------------------------------------------------
    // Default values

    //----------------------------------------------------------------------------
    // General purpose values
    bool isSimMode = isSim();
    bool isCalRelayHotSwitchDebugging = false;
    bool runningOnValgrind = getenv("DO_VALGRIND");

    //----------------------------------------------------------------------------
    // Helper functions and classes
    //----------------------------------------------------------------------------

    void setExtendedValidation(bool value)
    {
        dvrMgr->SetExtendedValidation(value);
        EV_CURTP->SetExtendedValidationMode(value);
    }

    uint32_t isDebug()
    {
        // FIXME: Waiting for the implementation of VI100DebugManager in support_lib/vi100/VI100Support.h
        // uint32_t debug(WDSPDebugManager::reference().getVerboseLevel());
        // return((0 == debug) ? verboseLevel() : debug);
        return 0x01;
    }

    void EnableCalRelayHotSwitchDebug(bool enable = true)
    {
        isCalRelayHotSwitchDebugging = enable;
    }

    bool GetCalRelayHotSwitchDebuggingStatus()
    {
        return isCalRelayHotSwitchDebugging;
    }

    Core::Resource getAllVI100Resources()
    {
        Core::Resource rsrc(LTXC::PHX_VI100::UTL_PHX_BOARD_NAME_VI100_16);
        rsrc |= Core::Resource(LTXC::PHX_VI100::UTL_PHX_BOARD_NAME_VI100_32);
        return rsrc;
    }

    //----------------------------------------------------------------------------
    void processEvent(UTL_DRIVER_EVENT event)
    {
        drvVi100->ProcessEvent(event);
    }

    //----------------------------------------------------------------------------
    void InitInstanceMap()
    {
        drvVi100->ProcessEvent(UTL_DRIVER_EVENT_PROGRAM_PINMAP);
    }

    //----------------------------------------------------------------------------
    void InitPropertyCache()
    {
        // calls InitializeEntirePropertyCache();
        drvVi100->ProcessEvent(UTL_DRIVER_EVENT_PROGRAM_POST_LOAD);
    }

    //----------------------------------------------------------------------------
    void InitAtEndOfTestBlock()
    {
        // calls InitializeEntirePropertyCache();
        drvVi100->ProcessEvent(UTL_DRIVER_EVENT_PROGRAM_POST_LOAD);
        // calls lastSelections.clear()
        drvVi100->ProcessEvent(UTL_DRIVER_EVENT_RESET_TEST);
    }

    //----------------------------------------------------------------------------
    void DumpCapture(const FloatM1D &fresult1D, const char* fileName)
    {
        ofstream myFile;
        myFile.open(fileName);

        // Create csv header
        myFile << "indx";
        const Sites savedSites(ActiveSites);
        for (SiteIter sItr(savedSites.Begin()); !sItr.End(); ++sItr) {
            SITE site(sItr.GetValue());
            myFile << ",S" << site << "_meas";
        }
        myFile << std::endl;

        // Add values
        FloatM1D val(fresult1D);  // need to do this since SetPrecision fails to compile when used on const fresult1D
        val.SetPrecision(20);
        for (int idx(0); idx < fresult1D.GetSize(1); ++idx) {
            myFile << idx << ", " << val[idx] << std::endl;
        }
        myFile.close();
    }

    //----------------------------------------------------------------------------
    void DumpCapture(const FloatM1D &fresult1D, const FloatM1D &fresult1Dexp)
    {
        for (int idx(0); idx < fresult1D.GetSize(1); ++idx)
            std::cout<<" "<<idx<<":"<<fresult1D[idx]<<" vs exp "<<fresult1Dexp[idx]<<std::endl;
    }

    //----------------------------------------------------------------------------
    void DumpCapture(const FloatM1D &fresult1D, const FloatM1D &fresult1Dexp, const char* fileName)
    {
        ofstream myFile;
        myFile.open(fileName);

        // Create csv header
        myFile << "indx";
        const Sites savedSites(ActiveSites);
        for (SiteIter sItr(savedSites.Begin()); !sItr.End(); ++sItr) {
            SITE site(sItr.GetValue());
            myFile << ",S" << site << "_meas";
        }
        for (SiteIter sItr(savedSites.Begin()); !sItr.End(); ++sItr) {
            SITE site(sItr.GetValue());
            myFile << ",S" << site << "_exp";
        }
        myFile << std::endl;

        // Add measured and expected values
        for (int idx(0); idx < fresult1D.GetSize(1); ++idx)
            myFile<<idx<<", "<<fresult1D[idx]<<", "<<fresult1Dexp[idx]<<std::endl;
        myFile.close();
    }

    //----------------------------------------------------------------------------
    void DumpCapture(FloatM2D &fresult2D)
    {
        fresult2D.SetPrecision(10);
        for (int pdx(0); pdx < fresult2D.GetSize(2); ++pdx) {
            std::cout<<"P"<<pdx<<std::endl;
            for (int idx(0); idx < fresult2D.GetSize(1); ++idx)
                std::cout<<" "<<std::setw(4)<<std::setfill('0')<<idx<<": "<<fresult2D[pdx][idx]<<std::endl;
        }
    }

    //----------------------------------------------------------------------------
    void DumpCapture(FloatM2D &fresult2D, const char* fileName)
    {
        int numPins(fresult2D.GetSize(2));
        int numData(fresult2D.GetSize(1));

        ofstream myFile;
        myFile.open(fileName);
        fresult2D.SetPrecision(20);

        const Sites savedSites(ActiveSites);
        for (SiteIter sItr(savedSites.Begin()); !sItr.End(); ++sItr) {
            SITE site(sItr.GetValue());

            FloatS2DRef dataS2D(fresult2D[site]);
            double *dataPtr, *dataPtrEnd;
            dataS2D.GetPointers(dataPtr, dataPtrEnd); // much faster than using dataS2D[pdx][idx]

            for (int pdx(0); pdx < numPins; ++pdx) {
                myFile <<"S"<< site << "P"<<pdx << std::endl;
                for (int idx(0); idx < numData; ++idx) {
                    myFile << std::fixed << std::setprecision(20) << *dataPtr++ << std::endl;
                }
                myFile << std::endl;
            }
            myFile << std::endl;
        }
        myFile.close();
    }

    //----------------------------------------------------------------------------
    void DumpCaptureVI(FloatM2D &fresult2D, const char* fileName)
    {
        int numPins(fresult2D.GetSize(2));
        int numData(fresult2D.GetSize(1));

        ofstream myFile;
        myFile.open(fileName);
        fresult2D.SetPrecision(20);

        const Sites savedSites(ActiveSites);
        for (SiteIter sItr(savedSites.Begin()); !sItr.End(); ++sItr) {
            SITE site(sItr.GetValue());

            FloatS2DRef dataS2D(fresult2D[site]);
            double *dataPtr, *dataPtrEnd;
            dataS2D.GetPointers(dataPtr, dataPtrEnd); // much faster than using dataS2D[pdx][idx]

            for (int pdx(0); pdx < numPins; ++pdx) {
                myFile << "S" << site << "P" << pdx << std::endl;
                myFile << "sample," << "MV," << "MI" << std::endl;
                for (int idx(0); idx < numData; ++idx) {
                    myFile << std::setw(6) << idx << ",";
                    myFile << std::fixed << std::setprecision(20) << *dataPtr++ << ",";
                    myFile << std::fixed << std::setprecision(20) << *dataPtr++ << std::endl;
                }
                myFile << std::endl;
            }
            myFile << std::endl;
        }
        myFile.close();
    }

    //----------------------------------------------------------------------------
    void DumpCapture(FloatM2D &fresult2D, FloatM2D &fresult2Dexp)
    {
        fresult2D.SetPrecision(10); fresult2Dexp.SetPrecision(10);
        for (int pdx(0); pdx < fresult2D.GetSize(2); ++pdx) {
            std::cout<<"P"<<pdx<<std::endl;
            for (int idx(0); idx < fresult2D.GetSize(1); ++idx)
                std::cout<<" "<<std::setw(4)<<std::setfill('0')<<idx<<": "<<fresult2D[pdx][idx]<<" vs exp "<<fresult2Dexp[pdx][idx]<<std::endl;
        }
    }

    //----------------------------------------------------------------------------
    void DumpCapture(FloatM2D &fresult2D, FloatM2D &fresult2Dexp, const char* fileName)
    {
        ofstream myFile;
        myFile.open(fileName);
        fresult2D.SetPrecision(10); fresult2Dexp.SetPrecision(10);
        for (int pdx(0); pdx < fresult2D.GetSize(2); ++pdx) {
            myFile <<"P"<<pdx<<std::endl;

            // Create csv header
            myFile << "indx";
            const Sites savedSites(ActiveSites);
            for (SiteIter sItr(savedSites.Begin()); !sItr.End(); ++sItr) {
                SITE site(sItr.GetValue());
                myFile << ",S" << site << "_meas";
            }
            for (SiteIter sItr(savedSites.Begin()); !sItr.End(); ++sItr) {
                SITE site(sItr.GetValue());
                myFile << ",S" << site << "_exp";
            }
            myFile << std::endl;

            // Add measured and expected values
            for (int idx(0); idx < fresult2D.GetSize(1); ++idx)
                myFile <<std::setw(4)<<std::setfill('0')<<idx<<", "<<fresult2D[pdx][idx]<<","<<fresult2Dexp[pdx][idx]<<std::endl;
        }
        myFile.close();
    }

    //----------------------------------------------------------------------------
    class ExecutionTime
    {
    private:
        std::string msg;
        LTXC::Cosmos::CpuTickTime StartTime;
    public:
    ExecutionTime(std::string msg)  : msg(msg)
        {
            std::cout << "-- Entering " << msg << std::endl;
        }
        ~ExecutionTime()
        {
            std::cout << "-- Exiting  " << msg << " elapsed time (sec) = " << LTXC::Cosmos::CpuTickTime().time(StartTime) << std::endl;
        }
    };

    // check the template argument deduction for M1D
    static_assert(std::is_same<UTL::BoolM1D::type    , bool    >::value, "Fail to deduce BoolM1D::type as bool for template function");
    static_assert(std::is_same<UTL::UnsignedM1D::type, unsigned>::value, "Fail to deduce UnsignedM1D::type as unsigned for template function");
    static_assert(std::is_same<UTL::FloatM1D::type   , double  >::value, "Fail to deduce FloatM1D::type as double for template function");

    //----------------------------------------------------------------------------
    template<int x>
    double constexpr Gang(double const value)
    {
        // Make it determined in compile time
        return value * (double)x;
    }

    int constexpr Higher(int const value)
    {
        // Make it determined in compile time
        return value + 1;
    }

    int constexpr Lower(int const value)
    {
        // Make it determined in compile time
        return value - 1;
    }

    unsigned constexpr Higher(unsigned const value)
    {
        // Make it determined in compile time
        return value + 1;
    }

    unsigned constexpr Lower(unsigned const value)
    {
        // Make it determined in compile time
        return value > 0 ? (value - 1) : (throw std::logic_error("An unsigned value passed in Lower() must be > 0"));
    }

    double constexpr OUT_OF_RANGE_AMOUNT   (1.0e-12);
    double constexpr Higher(double const value)
    {
        // Make it determined in compile time
        return value + OUT_OF_RANGE_AMOUNT;
    }

    double constexpr Lower(double const value)
    {
        // Make it determined in compile time
        return value - OUT_OF_RANGE_AMOUNT;
    }

    double constexpr GetGangCurrent(double const current, double const gangMultpiplier)
    {
        return current * gangMultpiplier;
    }

    double constexpr GetGangCurrent(double const current, int const gangFactor)
    {
        return GetGangCurrent(current, (double)gangFactor);
    }

    double constexpr GetTestKelvinMaxLimit(double const value)
    {
        return value + (fabs(value) * VI100_DEF_TEST_KELVIN_TOLERANCE_RATIO + VI100_DEF_TEST_KELVIN_TOLERANCE_OFFSET);
    }

    double constexpr GetTestKelvinMinLimit(double const value)
    {
        return value - (fabs(value) * VI100_DEF_TEST_KELVIN_TOLERANCE_RATIO + VI100_DEF_TEST_KELVIN_TOLERANCE_OFFSET);
    }

    double constexpr GetMaxKelvinSpan(double const value)
    {
        return GetTestKelvinMaxLimit(value) - OUT_OF_RANGE_AMOUNT;
    }

    double constexpr GetMinKelvinSpan(double const value)
    {
        return GetTestKelvinMinLimit(value) + OUT_OF_RANGE_AMOUNT;
    }

    double PromoteToHardwareForceVRange(const double userRange)
    {
        IMPORT_UT_CONTEXT(); // This allows us to use CHECK macros
        using LTXC::VI100_SUP_LIB::HW_VRANGE_ARRAY_SIZE;
        using LTXC::VI100_SUP_LIB::HW_VRANGE;

        static double constexpr EPSILON   = 1.0e-12;
        double const val = fabs(userRange);
        for (int i = 0; i < HW_VRANGE_ARRAY_SIZE; ++i)
            if (val < (HW_VRANGE[i] + EPSILON)) return HW_VRANGE[i];
        VERBOSE_TEXT(std::cerr << __PRETTY_FUNCTION__
                  << ": userRange: "
                  << userRange
                  << ", couldn't find suitable force voltage range, returning last element of array"
                  << std::endl);
        VERBOSE_CHECK(val < (HW_VRANGE[HW_VRANGE_ARRAY_SIZE - 1] + EPSILON));
        return HW_VRANGE[HW_VRANGE_ARRAY_SIZE - 1];
    }

    double PromoteToHardwareMeasureVRange(const double userRange)
    {
        IMPORT_UT_CONTEXT(); // This allows us to use CHECK macros
        using LTXC::VI100_SUP_LIB::HW_VRANGE_ARRAY_SIZE;
        using LTXC::VI100_SUP_LIB::HW_VRANGE;

        static double constexpr EPSILON = 1.0e-12;
        double const val = fabs(userRange);
        for (auto v : HW_VRANGE)
            if (val <= (v + EPSILON)) return v;
        VERBOSE_TEXT(std::cerr << __PRETTY_FUNCTION__
                  << ": userRange: "
                  << userRange
                  << ", couldn't find suitable measure voltage range, returning last element of array"
                  << std::endl);
        VERBOSE_CHECK(val <= (HW_VRANGE[HW_VRANGE_ARRAY_SIZE - 1] + EPSILON));
        return HW_VRANGE[HW_VRANGE_ARRAY_SIZE - 1];
    }

    double PromoteToHardwareFCMIRange(const double userRange, const double gangFactor, const bool suppressCheck = false)
    {
        IMPORT_UT_CONTEXT(); // This allows us to use CHECK macros
        using LTXC::VI100_SUP_LIB::HW_IRANGE;
        using LTXC::VI100_SUP_LIB::HW_IRANGE_ARRAY_SIZE;
        static double constexpr EPSILON = 1.0e-12;
        double const val = fabs(userRange / gangFactor);
        for (auto v : HW_IRANGE) {
            if (val <= v + EPSILON) return v * gangFactor;
        }
        VERBOSE_TEXT(std::cerr << __PRETTY_FUNCTION__
                  << ": userRange: "
                  << userRange
                  << ", gangFactor: "
                  << gangFactor
                  << ", val: "
                  << val
                  << ", couldn't find suitable force current measure current range, returning last element of array"
                  << std::endl);
        if (false == suppressCheck) VERBOSE_CHECK(val <= (HW_IRANGE[HW_IRANGE_ARRAY_SIZE - 1] + EPSILON));
        return HW_IRANGE[HW_IRANGE_ARRAY_SIZE - 1] * gangFactor;
    }

    double GetIRangeByIndex(const uint32_t irngIndex, const double gangFactor)
    {
        IMPORT_UT_CONTEXT(); // This allows us to use CHECK macros
        using LTXC::VI100_SUP_LIB::HW_IRANGE_ARRAY_SIZE;
        using LTXC::VI100_SUP_LIB::HW_IRANGE;
        using LTXC::VI100_SUP_LIB::constmax;
        using LTXC::VI100_SUP_LIB::constmin;
        if (irngIndex > (HW_IRANGE_ARRAY_SIZE - 1)) {
            std::string message(__PRETTY_FUNCTION__);
            message += ": irngIndex: " + std::to_string(irngIndex) + " is beyond end of array, returning last element of array";
            VERBOSE_TEXT(message.c_str());
        }
        VERBOSE_CHECK((VI100_GANG_FACTOR_MIN <= gangFactor) && (VI100_GANG_FACTOR_MAX >= gangFactor));
        return GetGangCurrent(
                    HW_IRANGE[constmax((uint32_t)0, constmin((uint32_t)HW_IRANGE_ARRAY_SIZE - 1, irngIndex))], gangFactor);
    }

    uint32_t GetRailPOSDac(const double railVmax)
    {
        IMPORT_UT_CONTEXT(); // This allows us to use CHECK macros
        const bool lessThanMinSpan(railVmax < 0.0);
        const bool railRefEn100(railVmax > 45.0);
        if (railRefEn100) return VI100_RAIL_REF_POS_EN100_ENDPOINT_VALUE;
        if (lessThanMinSpan) {
            VERBOSE_TEXT(std::cerr << __PRETTY_FUNCTION__
                      << ": lessThanMinSpan:"
                      << lessThanMinSpan
                      << ", railVmax:"
                      << railVmax
                      << " < (VI100_RAILS_MIN_SPAN / 2.0)"
                      << std::endl);
            VERBOSE_CHECK(!lessThanMinSpan);
        }
        const bool greaterThanMax(railVmax > VI100_POSITIVE_RAIL_VMAX);
        if (greaterThanMax) {
            VERBOSE_TEXT(std::cerr << __PRETTY_FUNCTION__
                      << ": greaterThanMax:"
                      << greaterThanMax
                      << ", railVmax:"
                      << railVmax
                      << " > VI100_POSITIVE_RAIL_VMAX"
                      << std::endl);
            VERBOSE_CHECK(!greaterThanMax);
        }
        return llround((railVmax + VI100_RAILS_REG_OVERHEAD_POS + VI100_RAILS_REG_OVERHEAD_POS2) / LTXC::PHX_VI100::SEG1::VIC::RAIL_REF_POS_LSB);
    }

    uint32_t GetRailNEGDac(const double railVmin)
    {
        IMPORT_UT_CONTEXT(); // This allows us to use CHECK macros
        using LTXC::PHX_VI100::SEG1::VIC::RAIL_REF_NEG_LSB;
        if (railVmin < VI100_NEGATIVE_RAIL_VMIN) VERBOSE_CHECK(!(railVmin < VI100_NEGATIVE_RAIL_VMIN));
        if (railVmin > VI100_NEGATIVE_RAIL_VMAX) VERBOSE_CHECK(!(railVmin > VI100_NEGATIVE_RAIL_VMAX));
        return llround((railVmin + VI100_RAILS_REG_OVERHEAD_NEG) / RAIL_REF_NEG_LSB);
    }

    class ForceV
    {
        public:
            static uint16_t GetForceVREF(const double forceV, const int rngIndex)
            {
                IMPORT_UT_CONTEXT(); // This allows us to use CHECK macros
                using LTXC::PHX_VI100::SEG1::VIC::FV_REF_SET_VAL_LSB_arr;
                if (forceV < VI100_MIN_RAIL_VMIN) VERBOSE_CHECK(!(forceV < VI100_MIN_RAIL_VMIN));
                if (forceV > VI100_MAX_RAIL_VMAX) VERBOSE_CHECK(!(forceV > VI100_MAX_RAIL_VMAX));
                if (rngIndex > (sizeof FV_REF_SET_VAL_LSB_arr / sizeof FV_REF_SET_VAL_LSB_arr[0])) {
                    VERBOSE_CHECK(!(rngIndex > (sizeof FV_REF_SET_VAL_LSB_arr / sizeof FV_REF_SET_VAL_LSB_arr[0])));
                    return 0;
                }
                if (rngIndex < 1) {
                    VERBOSE_CHECK(!(rngIndex < 1));
                    return 0;
                }
                return llround(forceV / FV_REF_SET_VAL_LSB_arr[rngIndex-1]);
            }
    };

    class ForceI
    {
        public:
            static uint16_t GetForceIREF(const double forceI, const double gangFactor, const int rngIndex)
            {
                IMPORT_UT_CONTEXT(); // This allows us to use CHECK macros
                using LTXC::PHX_VI100::SEG1::VIC::FI_REF_SET_VAL_LSB_arr;
                const double gangedCurrent(forceI / gangFactor);
                const bool gangedCurrentOutsideOfMinMaxForceI((gangedCurrent > VI100_MAX_FORCEI)
                                                           || (gangedCurrent < VI100_MIN_FORCEI));
                const bool gangFactorLessThanMin(VI100_GANG_FACTOR_MIN > gangFactor);
                const bool gangFactorGreaterThanMax(VI100_GANG_FACTOR_MAX < gangFactor);
                if (gangedCurrentOutsideOfMinMaxForceI) VERBOSE_CHECK(!gangedCurrentOutsideOfMinMaxForceI);
                if (gangFactorLessThanMin) VERBOSE_CHECK(!gangFactorLessThanMin);
                if (gangFactorGreaterThanMax) VERBOSE_CHECK(!gangFactorGreaterThanMax);
                if (rngIndex < 0) {
                    VERBOSE_CHECK(!(rngIndex < 0));
                    return 0;
                }
                constexpr size_t sizeOfFI_REF_LSB(sizeof FI_REF_SET_VAL_LSB_arr / sizeof FI_REF_SET_VAL_LSB_arr[0]);
                const bool indexOutsideOfFI_REF_LSB_ARR(rngIndex >= sizeOfFI_REF_LSB);
                if (indexOutsideOfFI_REF_LSB_ARR) {
                    VERBOSE_CHECK(!indexOutsideOfFI_REF_LSB_ARR);
                    return 0;
                }
                return llround(gangedCurrent / FI_REF_SET_VAL_LSB_arr[rngIndex]);
            }
    };

    class KelvinTest
    {
        public:
            static double constexpr HF_HS_LS(double const setForceIVal = 10e-6, double const setRload = 0)
            {
                return ((setRload == 0) ? (20000 * setForceIVal) : (setForceIVal * 20000 * setRload / (20000 + setRload)));
            }

            static double constexpr hf_HS_LS(double const setForceIVal = 10e-6, double const setRload = 0)
            {
                return ((setRload == 0) ? (39231 * setForceIVal) : (setForceIVal * (20000 * setRload / (20000 + setRload) + 19231)));
            }

            static double constexpr HF_hs_LS(double const setForceIVal = 10e-6, double const setRload = 0)
            {
                return ((setRload == 0) ? (39231 * setForceIVal) : (setForceIVal * (setRload / (58462 + setRload) * 39231)));
            }

            static double constexpr HF_HS_ls(double const setForceIVal = 10e-6, double const setRload = 0)
            {
                return ((setRload == 0) ? (39231 * setForceIVal) : (setForceIVal * (39231 * setRload) / (58462 + setRload)));
            }

            static double constexpr HF_hs_ls(double const setForceIVal = 10e-6, double const setRload = 0)
            {
                return ((setRload == 0) ? (58462 * setForceIVal) : (setForceIVal * setRload / (96923 + setRload) * 58462));
            }

            static double constexpr hf_HS_ls(double const setForceIVal = 10e-6, double const setRload = 0)
            {
                return ((setRload == 0) ? (58462 * setForceIVal) : (setForceIVal * (39231 * setRload / (58462 + setRload) + 19231)));
            }

            static double constexpr hf_hs_LS(double const setForceIVal = 10e-6)
            {
                return (39231 * setForceIVal);
            }

            static double constexpr hf_hs_ls(double const setForceIVal = 10e-6)
            {
                return (58462 * setForceIVal);
            }
    };

    //----------------------------------------------------------------------------
    // RailsPower keeps the information of rails and calculates the V, I values in power compliance
    class RailsPower
    {
    protected:
        static const double iMaxEN100; //  20mA
        static const double iMinEN100; // -20mA
        static const double iOutRoundOffMultiply;
        static const double iOutPrecision;

    protected:
        static double maxDissipatedPower;

    public:
        double userVMax; // only available for expert mode
        double userVMin; // only available for expert mode
        double railVMax;
        double railVMin;
        double vPosValue;
        double vNegValue;
        double power;

    public:
        static double UpdatePMax(double pmax)
        {
            RailsPower::maxDissipatedPower = pmax;
            return RailsPower::maxDissipatedPower;
        }

    protected:
        static bool checkRails(double userRailVMax, double userRailVMin, const bool isEN100 = false, const double overhead = 0.0)
        {
            IMPORT_UT_CONTEXT(); // This allows us to use CHECK macros
            double vmaxRail( isEN100 ? VI100_RAILS_POS_EN100 : VI100_MAX_RAIL_VMAX);
            userRailVMax += overhead;

            const bool userRailVMaxGreaterThanvmaxRail(userRailVMax > vmaxRail);
            const bool userRailVMaxLessThanMinRailVMax(userRailVMax < VI100_MIN_RAIL_VMAX);
            const bool userRailVMinGreaterThanMaxRailVMin(userRailVMin > VI100_MAX_RAIL_VMIN);
            const bool userRailVMinLessThanMinRailVMin(userRailVMin < VI100_MIN_RAIL_VMIN);
            if (userRailVMaxGreaterThanvmaxRail) {
                VERBOSE_CHECK(!userRailVMaxGreaterThanvmaxRail);
                return false;
            }
            if (userRailVMaxLessThanMinRailVMax) {
                VERBOSE_CHECK(!userRailVMaxLessThanMinRailVMax);
                return false;
            }
            if (userRailVMinGreaterThanMaxRailVMin) {
                VERBOSE_CHECK(!userRailVMinGreaterThanMaxRailVMin);
                return false;
            }
            if (userRailVMinLessThanMinRailVMin) {
                VERBOSE_CHECK(!userRailVMinLessThanMinRailVMin);
                return false;
            }
            return true;
        }

        static const double GetRailVMax(const double userRailVMax, const double userRailVMin)
        {
            IMPORT_UT_CONTEXT();
            const bool railCheck(checkRails(userRailVMax, userRailVMin));
            if (!railCheck) VERBOSE_CHECK(railCheck);
            return (userRailVMax > VI100_RAILS_MAX_REGULAR_VOLTAGE) ? VI100_RAILS_MAX_HIGH_VOLTAGE :
                ((userRailVMax - userRailVMin < VI100_RAILS_MIN_SPAN) ? ((userRailVMax + userRailVMin + VI100_RAILS_MIN_SPAN) * 0.5) : userRailVMax);
        }

        static const double GetRailVMin(const double userRailVMax, const double userRailVMin)
        {
            IMPORT_UT_CONTEXT();
            const bool railCheck(checkRails(userRailVMax, userRailVMin));
            if (!railCheck) VERBOSE_CHECK(railCheck);
            return ((userRailVMax - userRailVMin < VI100_RAILS_MIN_SPAN) ?
                    ((userRailVMax + userRailVMin - VI100_RAILS_MIN_SPAN) * 0.5) : userRailVMin);
        }

        static const double GetRailPosValue(const double userRailVMax, const double userRailVMin)
        {
            IMPORT_UT_CONTEXT();
            const bool railCheck(checkRails(userRailVMax, userRailVMin, userRailVMax > VI100_RAILS_MAX_REGULAR_VOLTAGE, VI100_RAILS_POWER_OVERHEAD_POS));
            if (!railCheck) VERBOSE_CHECK(railCheck);
            return (userRailVMax > VI100_RAILS_MAX_REGULAR_VOLTAGE) ? VI100_RAILS_POS_EN100 :
                ((userRailVMax - userRailVMin < VI100_RAILS_MIN_SPAN) ? ((userRailVMax + userRailVMin + VI100_RAILS_MIN_SPAN) * 0.5) : userRailVMax) + VI100_RAILS_POWER_OVERHEAD_POS;
        }

        static const double GetRailNegValue(const double userRailVMax, const double userRailVMin)
        {
            IMPORT_UT_CONTEXT();
            const bool railCheck(checkRails(userRailVMax, userRailVMin, false));
            if (!railCheck) VERBOSE_CHECK(railCheck);
            return ((userRailVMax - userRailVMin < VI100_RAILS_MIN_SPAN) ?
                    ((userRailVMax + userRailVMin - VI100_RAILS_MIN_SPAN) * 0.5) : userRailVMin) + VI100_RAILS_POWER_OVERHEAD_NEG;
        }

        //static constexpr double RailSpan(const double userRailVMax, const double userRailVMin)
        //{
        //    return GetRailPosValue(userRailVMax, userRailVMin) - GetRailNegValue(userRailVMax, userRailVMin);
        //}

        // static constexpr double GetRailsPower(const double userRailVMax, const double userRailVMin)
        // {
        //     return RailsPower::maxDissipatedPower - RailSpan(userRailVMax, userRailVMin) * (VI100_SUPPLY_CIRCUITRY_QUIESCENT_CURRENT + VI100_BOOST_CIRCUITRY_QUIESCENT_CURRENT) - VI100_BOOST_SUPPLY_OVERHEAD_VOLTAGE * VI100_BOOST_CIRCUITRY_QUIESCENT_CURRENT;
        // }

        static double GetRailsPower(const double railPosValue, const double railNegValue)
        {
            return RailsPower::maxDissipatedPower - (railPosValue - railNegValue) * (VI100_SUPPLY_CIRCUITRY_QUIESCENT_CURRENT + VI100_BOOST_CIRCUITRY_QUIESCENT_CURRENT) - VI100_BOOST_SUPPLY_OVERHEAD_VOLTAGE * VI100_BOOST_CIRCUITRY_QUIESCENT_CURRENT;
        }

        // static constexpr RailsPower AutoRails(const double clampVMax, const double clampVMin)
        // {
        //     return RailsPower(GetAutoRailVMax(clampVMax), GetAutoRailVMin(clampVMin));
        // }

    public:
        static double IOutRoundOff(const double iOut)
        {
            // return iOut;
            // return roundf(iOut * iOutRoundOffMultiply) * iOutPrecision;
            // return iOut > iOutPrecision ? trunc(iOut * iOutRoundOffMultiply) * iOutPrecision : iOut;
            return fabs(iOut) > iOutPrecision ? trunc(iOut * iOutRoundOffMultiply) * iOutPrecision : iOut;
        }

        static double HigherIOut(const double iOut, const bool suppressCheck = false)
        {
            // IMPORT_UT_CONTEXT(); // This allows us to use CHECK macros
            double result(iOut + iOutPrecision);
            // if (result > VI100_RAILS_MAX_I) {
            //     if (false == suppressCheck) CHECK(result <= VI100_RAILS_MAX_I);
            //     else VERBOSE_TEXT(std::cerr<<__PRETTY_FUNCTION__<<": result > VI100_RAILS_MAX_I, iOut: " << iOut << ", result: " << result << std::endl);
            // } else if (result < VI100_RAILS_MIN_I) {
            //     if (false == suppressCheck) CHECK(result >= VI100_RAILS_MIN_I);
            //     else VERBOSE_TEXT(std::cerr<<__PRETTY_FUNCTION__<<": result < VI100_RAILS_MIN_I, iOut: " << iOut << ", result: " << result << std::endl);
            // }
            return result;
        }

        static double LowerIOut(const double iOut, const bool suppressCheck = false)
        {
            // IMPORT_UT_CONTEXT(); // This allows us to use CHECK macros
            double result(iOut - iOutPrecision);
            // if (result > VI100_RAILS_MAX_I) {
            //     if (false == suppressCheck) CHECK(result <= VI100_RAILS_MAX_I);
            //     else VERBOSE_TEXT(std::cerr<<__PRETTY_FUNCTION__<<": result > VI100_RAILS_MAX_I, iOut: " << iOut << ", result: " << result << std::endl);
            // } else if (result < VI100_RAILS_MIN_I) {
            //     if (false == suppressCheck) CHECK(result >= VI100_RAILS_MIN_I);
            //     else VERBOSE_TEXT(std::cerr<<__PRETTY_FUNCTION__<<": result < VI100_RAILS_MIN_I, iOut: " << iOut << ", result: " << result << std::endl);
            // }
            return result;
        }

    protected:
        double IsEN100() const
        {
            return railVMax > VI100_RAILS_MAX_REGULAR_VOLTAGE;
        }

        double GetIRawMaxQ1() const
        {
            return IOutRoundOff(power / vPosValue);
        }

        double GetIRawMaxQ2(const double v) const
        {
            return IOutRoundOff(power / (vPosValue - v));
        }

        double GetIRawMinQ3() const
        {
            return IOutRoundOff(power / vNegValue);
        }

        double GetIRawMinQ4(const double v) const
        {
            return IOutRoundOff(power / (vNegValue - v));
        }

        double TruncateIOutMaxEn100(const double iRawMax, const double gangFactor = 1.0) const
        {
            using LTXC::VI100_SUP_LIB::constmin;
            using LTXC::VI100_SUP_LIB::constmax;
            return !IsEN100() ? iRawMax : constmin(iRawMax, iMaxEN100 * gangFactor);
        }

        double TruncateIOutMinEn100(const double iRawMin, const double gangFactor = 1.0) const
        {
            using LTXC::VI100_SUP_LIB::constmin;
            using LTXC::VI100_SUP_LIB::constmax;
            return !IsEN100() ? iRawMin : constmax(iRawMin, iMinEN100 * gangFactor);
        }

        double TruncateIOutMax1(const double iRawMax) const
        {
            IMPORT_UT_CONTEXT(); // This allows us to use CHECK macros
            using LTXC::VI100_SUP_LIB::constmin;
            using LTXC::VI100_SUP_LIB::constmax;
            double result(iRawMax);
            if (iRawMax > 0) {
                if (VI100_RAILS_MAX_I <= result) {
                    VERBOSE_TEXT(std::cerr << __PRETTY_FUNCTION__ << ", iRawMax: " << iRawMax << std::endl);
                }
            } else {
                if (VI100_RAILS_MIN_I >= result) {
                    VERBOSE_TEXT(std::cerr << __PRETTY_FUNCTION__ << ", iRawMax: " << iRawMax << std::endl);
                }
            }
            return result;
        }

        double TruncateIOutMax2(const double iRawMax) const
        {
            IMPORT_UT_CONTEXT(); // This allows us to use CHECK macros
            using LTXC::VI100_SUP_LIB::constmin;
            using LTXC::VI100_SUP_LIB::constmax;
            double result(iRawMax);
            if (iRawMax > 0) {
                if (VI100_RAILS_MAX_I <= result) {
                    VERBOSE_TEXT(std::cerr << __PRETTY_FUNCTION__ << ", iRawMax: " << iRawMax << std::endl);
                }
            } else {
                if (VI100_RAILS_MIN_I >= result) {
                    VERBOSE_TEXT(std::cerr << __PRETTY_FUNCTION__ << ", iRawMax: " << iRawMax << std::endl);
                }
            }
            return result;
        }

        double TruncateIOutMin3(const double iRawMin) const
        {
            IMPORT_UT_CONTEXT(); // This allows us to use CHECK macros
            using LTXC::VI100_SUP_LIB::constmin;
            using LTXC::VI100_SUP_LIB::constmax;
            double result(iRawMin);
            if (iRawMin > 0) {
                if (VI100_RAILS_MAX_I <= result) {
                    VERBOSE_TEXT(std::cerr << __PRETTY_FUNCTION__ << ", iRawMin: " << iRawMin << std::endl);
                }
            } else {
                if (VI100_RAILS_MIN_I >= result) {
                    VERBOSE_TEXT(std::cerr << __PRETTY_FUNCTION__ << ", iRawMin: " << iRawMin << std::endl);
                }
            }
            return result;
        }

        double TruncateIOutMin4(const double iRawMin, const double v) const
        {
            IMPORT_UT_CONTEXT(); // This allows us to use CHECK macros
            using LTXC::VI100_SUP_LIB::constmin;
            using LTXC::VI100_SUP_LIB::constmax;
            double result(iRawMin);
            if (iRawMin > 0) {
                if (VI100_RAILS_MAX_I <= result) {
                    VERBOSE_TEXT(std::cerr << __PRETTY_FUNCTION__ << ", iRawMin: " << iRawMin << std::endl);
                }
            } else {
                if (VI100_RAILS_MIN_I >= result) {
                    VERBOSE_TEXT(std::cerr << __PRETTY_FUNCTION__ << ", iRawMin: " << iRawMin << std::endl);
                }
            }
            return result;
        }

        RailsPower()
            : userVMax(0), userVMin(0), railVMax(0), railVMin(0), vPosValue(0), vNegValue(0), power(0)
        {
        }

        RailsPower(const double railVMax, const double railVMin, const double vPosValue, const double vNegValue, const double power)
            : userVMax(railVMax), userVMin(railVMax), railVMax(railVMax), railVMin(railVMin), vPosValue(vPosValue), vNegValue(vNegValue), power(power)
        {
        }

    public:
        // vMax and vMin are the user inputs for VI.SetRailsV()
        RailsPower(const double vMax, const double vMin)
            : userVMax(vMax), userVMin(vMin)
            , railVMax(GetRailVMax(vMax, vMin)), railVMin(GetRailVMin(vMax, vMin))
            , vPosValue(GetRailPosValue(vMax, vMin)), vNegValue(GetRailNegValue(vMax, vMin))
            , power(GetRailsPower(GetRailPosValue(vMax, vMin), GetRailNegValue(vMax, vMin)))
        {
        }

        RailsPower(const RailsPower& that)
            : userVMax(that.userVMax), userVMin(that.userVMin), railVMax(that.railVMax), railVMin(that.railVMin), vPosValue(that.vPosValue), vNegValue(that.vNegValue), power(that.power)
        {
        }

        virtual void operator=(const RailsPower& that)
        {
            userVMax  = that.userVMax;
            userVMin  = that.userVMin;
            railVMax  = that.railVMax;
            railVMin  = that.railVMin;
            vPosValue = that.vPosValue;
            vNegValue = that.vNegValue;
            power     = that.power;
        }

        // Quadrant 1, v >= 0
        double GetIMaxQ1(const double gangFactor) const
        {
            return TruncateIOutMax1(GetIRawMaxQ1()) * gangFactor;
        }

        // Quadrant 2, v < 0
        double GetIMaxQ2(const double v, const double gangFactor) const
        {
            return TruncateIOutMax2(GetIRawMaxQ2(v)) * gangFactor;
        }

        // Quadrant 3, v < 0
        double GetIMinQ3(const double gangFactor) const
        {
            return TruncateIOutMin3(GetIRawMinQ3()) * gangFactor;
        }

        // Quadrant 4, v >= 0
        double GetIMinQ4(const double v, const double gangFactor) const
        {
            return TruncateIOutMin4(GetIRawMinQ4(v), v) * gangFactor;
        }

        // Quadrant 1, v >= 0
        double GetIOutMaxQ1(const double irange, const double gangFactor) const
        {
            return std::min(std::fabs(irange), TruncateIOutMaxEn100(GetIMaxQ1(gangFactor), gangFactor));
        }

        // Quadrant 2, v < 0
        double GetIOutMaxQ2(const double irange, const double v, const double gangFactor) const
        {
            return std::min(std::fabs(irange), TruncateIOutMaxEn100(GetIMaxQ2(v, gangFactor), gangFactor));
        }

        // Quadrant 3, v < 0
        double GetIOutMinQ3(const double irange, const double gangFactor) const
        {
            return std::max(-std::fabs(irange), TruncateIOutMinEn100(GetIMinQ3(gangFactor), gangFactor));
        }

        // Quadrant 4, v >= 0
        double GetIOutMinQ4(const double irange, const double v, const double gangFactor) const
        {
            return std::max(-std::fabs(irange), TruncateIOutMinEn100(GetIMinQ4(v, gangFactor), gangFactor));
        }

        // Quadrant 1, v >= 0
        double GetClampImaxQ1(const double irange, const double gangFactor, bool& valid) const
        {
            // When EN100 is enabled, the Irange can't be 0.5A.
            // The adjusted clamp should be greater than 4%*Irange or the unadjusted clamp will be a negative value.
            using LTXC::VI100_SUP_LIB::constmin;
            using LTXC::VI100_SUP_LIB::constmax;
            using LTXC::VI100_SUP_LIB::ClampsI;
            const double promotedIrange = PromoteToHardwareFCMIRange(irange, gangFactor, false) / gangFactor; // per channel
            const double adjustedClamp = constmin(std::fabs(promotedIrange), GetIMaxQ1(1)); // per channel
            valid = (!IsEN100() || promotedIrange < 0.5) && (adjustedClamp >= ClampsI::GetAdjustedClampImax(0, promotedIrange));
            // std::cout << __FILE__ << ", " << __LINE__
            //     << ": irange " << irange
            //     << ": promotedIrange " << promotedIrange
            //     << ": GetIMaxQ1(1) " << GetIMaxQ1(1)
            //     << ": adjustedClamp " << adjustedClamp
            //     << ": ClampsI::GetUnadjustedClampImax(adjustedClamp, promotedIrange, 1) " << ClampsI::GetUnadjustedClampImax(adjustedClamp, promotedIrange, 1)
            //     << std::endl;
            return TruncateIOutMaxEn100(ClampsI::GetUnadjustedClampImax(adjustedClamp, promotedIrange, 1)) * gangFactor;
        }

        // Quadrant 2, v < 0
        double GetClampImaxQ2(const double irange, const double v, const double gangFactor, bool& valid) const
        {
            // When EN100 is enabled, the Irange can't be 0.5A.
            // The adjusted clamp should be greater than 4%*Irange or the unadjusted clamp will be a negative value.
            using LTXC::VI100_SUP_LIB::constmin;
            using LTXC::VI100_SUP_LIB::constmax;
            using LTXC::VI100_SUP_LIB::ClampsI;
            const double promotedIrange = PromoteToHardwareFCMIRange(irange, gangFactor, false) / gangFactor;
            const double adjustedClamp = constmin(std::fabs(promotedIrange), GetIMaxQ2(v, 1));
            valid = (!IsEN100() || promotedIrange < 0.5) && (adjustedClamp >= ClampsI::GetAdjustedClampImax(0, promotedIrange));
            return TruncateIOutMaxEn100(ClampsI::GetUnadjustedClampImax(adjustedClamp, promotedIrange, 1)) * gangFactor;
        }

        // Quadrant 3, v < 0
        double GetClampIminQ3(const double irange, const double gangFactor, bool& valid) const
        {
            // When EN100 is enabled, the Irange can't be 0.5A.
            // The adjusted clamp should be greater than 4%*Irange or the unadjusted clamp will be a positive value.
            using LTXC::VI100_SUP_LIB::constmin;
            using LTXC::VI100_SUP_LIB::constmax;
            using LTXC::VI100_SUP_LIB::ClampsI;
            const double promotedIrange = PromoteToHardwareFCMIRange(irange, gangFactor, false) / gangFactor;
            const double adjustedClamp = constmax(-std::fabs(promotedIrange), GetIMinQ3(1));
            valid = (!IsEN100() || promotedIrange < 0.5) && (adjustedClamp <= ClampsI::GetAdjustedClampImin(0, promotedIrange));
            return TruncateIOutMinEn100(ClampsI::GetUnadjustedClampImin(adjustedClamp, promotedIrange, 1)) * gangFactor;
        }

        // Quadrant 4, v >= 0
        double GetClampIminQ4(const double irange, const double v, const double gangFactor, bool& valid) const
        {
            // When EN100 is enabled, the Irange can't be 0.5A.
            // The adjusted clamp should be greater than 4%*Irange or the unadjusted clamp will be a positive value.
            using LTXC::VI100_SUP_LIB::constmin;
            using LTXC::VI100_SUP_LIB::constmax;
            using LTXC::VI100_SUP_LIB::ClampsI;
            const double promotedIrange = PromoteToHardwareFCMIRange(irange, gangFactor, false) / gangFactor;
            const double adjustedClamp = constmax(-std::fabs(promotedIrange), GetIMinQ4(v, 1));
            valid = (!IsEN100() || promotedIrange < 0.5) && (adjustedClamp <= ClampsI::GetAdjustedClampImin(0, promotedIrange));
            return TruncateIOutMinEn100(ClampsI::GetUnadjustedClampImin(adjustedClamp, promotedIrange, 1)) * gangFactor;
        }

        // Quadrant 1, 4, V >= 0. Get an invalid Iclamps that are slightly greater than the possible Iclamps. The irange will be automatically selected. Generally used in negative test.
        void GetExceedingClampIQ14(const double v, const double gangFactor, double& irange, double& clampIMax, double& clampIMin) const
        {
            using LTXC::VI100_SUP_LIB::constmin;
            using LTXC::VI100_SUP_LIB::constmax;
            using LTXC::VI100_SUP_LIB::ClampsI;
            double iUpper = GetIRawMaxQ1();
            double iLower = GetIRawMinQ4(v);
            irange = irange / gangFactor;
            double iOutMax = HigherIOut(ClampsI::GetUnadjustedClampImax(iUpper, irange, 1), true);
            double iOutMin = LowerIOut (ClampsI::GetUnadjustedClampImin(iLower, irange, 1), true);
            const double newIrange = constmax(PromoteToHardwareFCMIRange(iOutMax, 1, true), PromoteToHardwareFCMIRange(iOutMin, 1, true));
            if (newIrange > irange && ClampsI::GetAdjustedClampImax(0, newIrange) <= iUpper && ClampsI::GetAdjustedClampImin(0, newIrange) >= iLower) {
                irange = newIrange;
                iOutMax = HigherIOut(ClampsI::GetUnadjustedClampImax(iUpper, irange, 1), true);
                iOutMin = LowerIOut (ClampsI::GetUnadjustedClampImin(iLower, irange, 1), true);
            }

            irange = gangFactor * irange;
            if (IsEN100()) {
                clampIMax = gangFactor * constmin(iOutMax, HigherIOut(iMaxEN100));
                clampIMin = gangFactor * constmax(iOutMin, LowerIOut (iMinEN100));
            }
            else {
                clampIMax = gangFactor * iOutMax;
                clampIMin = gangFactor * iOutMin;
            }
        }

        // Quadrant 2, 3, V < 0. Get an invalid Iclamps that are slightly greater than the possible Iclamps. The irange will be automatically selected. Generally used in negative test.
        void GetExceedingClampIQ23(const double v, const double gangFactor, double& irange, double& clampIMax, double& clampIMin) const
        {
            using LTXC::VI100_SUP_LIB::constmin;
            using LTXC::VI100_SUP_LIB::constmax;
            using LTXC::VI100_SUP_LIB::ClampsI;
            double iUpper = GetIRawMaxQ2(v);
            double iLower = GetIRawMinQ3();
            irange = irange / gangFactor;
            double iOutMax = HigherIOut(ClampsI::GetUnadjustedClampImax(iUpper, irange, 1), true);
            double iOutMin = LowerIOut (ClampsI::GetUnadjustedClampImin(iLower, irange, 1), true);
            const double newIrange = constmax(PromoteToHardwareFCMIRange(iOutMax, 1, true), PromoteToHardwareFCMIRange(iOutMin, 1, true));
            if (newIrange > irange && ClampsI::GetAdjustedClampImax(0, newIrange) <= iUpper && ClampsI::GetAdjustedClampImin(0, newIrange) >= iLower) {
                irange = newIrange;
                iOutMax = HigherIOut(ClampsI::GetUnadjustedClampImax(iUpper, irange, 1), true);
                iOutMin = LowerIOut (ClampsI::GetUnadjustedClampImin(iLower, irange, 1), true);
            }

            irange = gangFactor * irange;
            if (IsEN100()) {
                clampIMax = gangFactor * constmin(iOutMax, HigherIOut(iMaxEN100));
                clampIMin = gangFactor * constmax(iOutMin, LowerIOut (iMinEN100));
            }
            else {
                clampIMax = gangFactor * iOutMax;
                clampIMin = gangFactor * iOutMin;
            }
        }
    };
    double const RailsPower::iMaxEN100            =  0.02;  //  20mA
    double const RailsPower::iMinEN100            = -0.02; // -20mA
    double const RailsPower::iOutRoundOffMultiply = 1.0e6;
    double const RailsPower::iOutPrecision        = 1.0e-6;
    double RailsPower::maxDissipatedPower = VI100_DEF_MAX_DISSIPATED_POWER;

    //----------------------------------------------------------------------------
    // RailsPower specific for automaticat rails with power optimization strategy
    class TimeOptimizationAutoRailsPower;
    class HybridAutoRailsPower;
    class PowerOptimizationAutoRailsPower : public RailsPower
    {
        friend TimeOptimizationAutoRailsPower;
        friend HybridAutoRailsPower;
    protected:
        static const double GetAutoRailVMax(const double fv)
        {
            // return fv > VI100_RAILS_MAX_REGULAR_VOLTAGE ? VI100_RAILS_MAX_HIGH_VOLTAGE :
            //     (fv == 0.0 ? (VI100_RAILS_MIN_SPAN / 2) :
            //         (fv < 0.0 ? 0.0 :
            //             (fv < VI100_RAILS_VPOS_MIN ? VI100_RAILS_VPOS_MIN : fv)
            //         )
            //     );
            using namespace LTXC::VI100_SUP_LIB;
            return RailsPower::GetRailVMax(constmax(fv, 0.0), constmin(fv, 0.0));
        }

        static const double GetAutoRailVMin(const double fv)
        {
            // return fv == 0.0 ? (-VI100_RAILS_MIN_SPAN / 2) :
            //     (fv > 0.0 ? 0.0 :
            //         (fv > VI100_RAILS_VNEG_MAX ? VI100_RAILS_VNEG_MAX : fv)
            //     );
            using namespace LTXC::VI100_SUP_LIB;
            return RailsPower::GetRailVMin(constmax(fv, 0.0), constmin(fv, 0.0));
        }

        static const double GetAutoRailPosValue(const double fv)
        {
            // return fv > VI100_RAILS_MAX_REGULAR_VOLTAGE ? VI100_RAILS_POS_EN100 :
            //     (fv == 0.0 ? (VI100_RAILS_MIN_SPAN / 2) :
            //         (fv < 0.0 ? 0.0 :
            //             (fv < VI100_RAILS_VPOS_MIN ? VI100_RAILS_VPOS_MIN : fv)
            //         )
            //     ) + VI100_RAILS_POWER_OVERHEAD_POS;
            using namespace LTXC::VI100_SUP_LIB;
            return RailsPower::GetRailPosValue(constmax(fv, 0.0), constmin(fv, 0.0));
        }

        static const double GetAutoRailNegValue(const double fv)
        {
            // return (fv == 0.0 ? (-VI100_RAILS_MIN_SPAN / 2) :
            //     (fv > 0.0 ? 0.0 :
            //         (fv > VI100_RAILS_VNEG_MAX ? VI100_RAILS_VNEG_MAX : fv)
            //     )) + VI100_RAILS_POWER_OVERHEAD_NEG;
            using namespace LTXC::VI100_SUP_LIB;
            return RailsPower::GetRailNegValue(constmax(fv, 0.0), constmin(fv, 0.0));
        }

        static const double GetAutoRailVMax(const double clampVMax, const double clampVMin)
        {
            // return clampVMax > VI100_RAILS_MAX_REGULAR_VOLTAGE ? VI100_RAILS_MAX_HIGH_VOLTAGE :
            //     (clampVMax <= 0.0 ? 0.0 : constmax(clampVMax, VI100_RAILS_VPOS_MIN));
            return RailsPower::GetRailVMax(clampVMax, clampVMin);
        }

        static const double GetAutoRailVMin(const double clampVMax, const double clampVMin)
        {
            // return clampVMin >= 0.0 ? 0.0 : constmin(clampVMin, VI100_RAILS_VNEG_MAX);
            return RailsPower::GetRailVMin(clampVMax, clampVMin);
        }

        static const double GetAutoRailPosValue(const double clampVMax, const double clampVMin)
        {
            // return clampVMax > VI100_RAILS_MAX_REGULAR_VOLTAGE ? VI100_RAILS_POS_EN100 :
            //     ((clampVMax <= 0.0 ? 0.0 : constmax(clampVMax, VI100_RAILS_VPOS_MIN)) + VI100_RAILS_POWER_OVERHEAD_POS);
            return RailsPower::GetRailPosValue(clampVMax, clampVMin);
        }

        static const double GetAutoRailNegValue(const double clampVMax, const double clampVMin)
        {
            // return (clampVMin >= 0.0 ? 0.0 : constmin(clampVMin, VI100_RAILS_VNEG_MAX)) + VI100_RAILS_POWER_OVERHEAD_NEG;
            return RailsPower::GetRailNegValue(clampVMax, clampVMin);
        }

    public:
        PowerOptimizationAutoRailsPower(const double forceVVal)
            : RailsPower(GetAutoRailVMax(forceVVal), GetAutoRailVMin(forceVVal),
                         GetAutoRailPosValue(forceVVal), GetAutoRailNegValue(forceVVal),
                         GetRailsPower(GetAutoRailPosValue(forceVVal), GetAutoRailNegValue(forceVVal)))
        {
            using namespace LTXC::VI100_SUP_LIB;
            userVMax = constmax(0.0, forceVVal);
            userVMin = constmin(0.0, forceVVal);
        }

        PowerOptimizationAutoRailsPower(const double clampVMax, const double clampVMin)
            : RailsPower(GetAutoRailVMax(clampVMax, clampVMin), GetAutoRailVMin(clampVMax, clampVMin),
                         GetAutoRailPosValue(clampVMax, clampVMin), GetAutoRailNegValue(clampVMax, clampVMin),
                         GetRailsPower(GetAutoRailPosValue(clampVMax, clampVMin), GetAutoRailNegValue(clampVMax, clampVMin)))
        {
            using namespace LTXC::VI100_SUP_LIB;
            userVMax = constmax(0.0, clampVMax);
            userVMin = constmin(0.0, clampVMin);
        }
    };

    //----------------------------------------------------------------------------
    // RailsPower specific for automaticat rails with time optimization strategy
    class TimeOptimizationAutoRailsPower : public RailsPower
    {
        friend HybridAutoRailsPower;
    protected:
        static constexpr double GetAutoRailVMax(const RailsPower& previous, const double fv)
        {
            //return fv >= 0 ? (PowerOptimizationAutoRailsPower::GetAutoRailVMax(fv) <= previous.railVMax ? previous.railVMax : PowerOptimizationAutoRailsPower::GetAutoRailVMax(fv)) : previous.railVMax;
            using namespace LTXC::VI100_SUP_LIB;
            return fv >= 0 ? constmax(previous.railVMax, PowerOptimizationAutoRailsPower::GetAutoRailVMax(fv)) : previous.railVMax;
        }

        static constexpr double GetAutoRailVMin(const RailsPower& previous, const double fv)
        {
            //return fv < 0 ? (PowerOptimizationAutoRailsPower::GetAutoRailVMin(fv) >= previous.railVMin ? previous.railVMin : PowerOptimizationAutoRailsPower::GetAutoRailVMin(fv)) : previous.railVMin;
            using namespace LTXC::VI100_SUP_LIB;
            return fv < 0 ? constmin(previous.railVMin, PowerOptimizationAutoRailsPower::GetAutoRailVMin(fv)) : previous.railVMin;
        }

    public:
        TimeOptimizationAutoRailsPower(const RailsPower& that)
            : RailsPower(that)
        {
        }

        TimeOptimizationAutoRailsPower(const RailsPower& previous, const double forceVVal)
        {
            // userVMax = constmax(0.0, forceVVal);
            // userVMin = constmin(0.0, forceVVal);
            //
            // if (forceVVal >= 0) {
            //     if (forceVVal > previous.railVMax) {
            //         railVMax = PowerOptimizationAutoRailsPower::GetAutoRailVMax(forceVVal);
            //         railVMin = previous.railVMin;
            //         vPosValue = PowerOptimizationAutoRailsPower::GetAutoRailPosValue(forceVVal);
            //         vNegValue = previous.vNegValue;
            //         power = GetRailsPower(vPosValue, vNegValue);
            //     }
            //     else {
            //         railVMax = previous.railVMax;
            //         railVMin = previous.railVMin;
            //         vPosValue = previous.vPosValue;
            //         vNegValue = previous.vNegValue;
            //         power = previous.power;
            //     }
            // }
            // else {
            //     if (forceVVal < previous.railVMin) {
            //         railVMax  = previous.railVMax;
            //         railVMin  = PowerOptimizationAutoRailsPower::GetAutoRailVMin(forceVVal);
            //         vPosValue = previous.vPosValue;
            //         vNegValue = PowerOptimizationAutoRailsPower::GetAutoRailNegValue(forceVVal);
            //         power     = GetRailsPower(vPosValue, vNegValue);
            //     }
            //     else {
            //         railVMax  = previous.railVMax;
            //         railVMin  = previous.railVMin;
            //         vPosValue = previous.vPosValue;
            //         vNegValue = previous.vNegValue;
            //         power     = previous.power;
            //     }
            // }

            using namespace LTXC::VI100_SUP_LIB;
            userVMax = constmax(0.0, forceVVal);
            userVMin = constmin(0.0, forceVVal);

            if (forceVVal >= 0) {
                if (forceVVal > previous.railVMax) {
                    railVMax  = RailsPower::GetRailVMax(forceVVal, previous.railVMin);
                    railVMin  = previous.railVMin;
                    vPosValue = RailsPower::GetRailPosValue(forceVVal, previous.railVMin);
                    vNegValue = previous.vNegValue;
                    power     = GetRailsPower(vPosValue, vNegValue);
                }
                else {
                    railVMax  = previous.railVMax;
                    railVMin  = previous.railVMin;
                    vPosValue = previous.vPosValue;
                    vNegValue = previous.vNegValue;
                    power     = previous.power;
                }
            }
            else {
                if (forceVVal < previous.railVMin) {
                    railVMax  = previous.railVMax;
                    railVMin  = RailsPower::GetRailVMin(previous.railVMax, forceVVal);
                    vPosValue = previous.vPosValue;
                    vNegValue = RailsPower::GetRailNegValue(previous.railVMax, forceVVal);
                    power     = GetRailsPower(vPosValue, vNegValue);
                }
                else {
                    railVMax  = previous.railVMax;
                    railVMin  = previous.railVMin;
                    vPosValue = previous.vPosValue;
                    vNegValue = previous.vNegValue;
                    power     = previous.power;
                }
            }
        }

        TimeOptimizationAutoRailsPower(const RailsPower& previous, const double clampVMax, const double clampVMin)
        {
            using namespace LTXC::VI100_SUP_LIB;
            bool needUpdatePower = false;

            userVMax = constmax(0.0, clampVMax);
            userVMin = constmin(0.0, clampVMin);

            if (clampVMax > previous.railVMax) {
                railVMax  = PowerOptimizationAutoRailsPower::GetAutoRailVMax(clampVMax, clampVMin);
                vPosValue = PowerOptimizationAutoRailsPower::GetAutoRailPosValue(clampVMax, clampVMin);
                needUpdatePower = true;
            }
            else {
                railVMax  = previous.railVMax;
                vPosValue = previous.vPosValue;
            }

            if (clampVMin < previous.railVMin) {
                railVMin  = PowerOptimizationAutoRailsPower::GetAutoRailVMin(clampVMax, clampVMin);
                vNegValue = PowerOptimizationAutoRailsPower::GetAutoRailNegValue(clampVMax, clampVMin);
                needUpdatePower = true;
            }
            else {
                railVMin  = previous.railVMin;
                vNegValue = previous.vNegValue;
            }

            power = (needUpdatePower ? GetRailsPower(vPosValue, vNegValue) : previous.power);
        }
    };

    //----------------------------------------------------------------------------
    // RailsPower specific for automaticat rails with hybrid of time and power optimization strategy
    class HybridAutoRailsPower : public RailsPower
    {
    protected:
    public:
        // vMax and vMin are the user inputs for VI.SetRailsV()
        HybridAutoRailsPower(const double vMax, const double vMin)
            : RailsPower(vMax, vMin)
        {
        }

        HybridAutoRailsPower(const RailsPower& that)
            : RailsPower(that)
        {
        }

        // Use the time optimization strategy when voltage goes up and power optimization strategy when voltage goes down.
        HybridAutoRailsPower(const RailsPower& previous, const double forceVVal)
            : RailsPower(TimeOptimizationAutoRailsPower(previous, forceVVal))
            // : RailsPower((forceVVal >= previous.railVMax || forceVVal <= previous.railVMin) ? TimeOptimizationAutoRailsPower(previous, forceVVal) : PowerOptimizationAutoRailsPower(forceVVal))
        {
            // const TimeOptimizationAutoRailsPower  timeOptRailsPower  = TimeOptimizationAutoRailsPower(previous, forceVVal);
            // const PowerOptimizationAutoRailsPower powerOptRailsPower = PowerOptimizationAutoRailsPower(forceVVal);
            //
            // // // if (constmax(powerOptRailsPower.GetIRawMaxQ1(), powerOptRailsPower.GetIRawMaxQ1()) > constmax(timeOptRailsPower.GetIRawMaxQ1(), timeOptRailsPower.GetIRawMaxQ2()) || constmin(powerOptRailsPower.GetIRawMinQ3(), powerOptRailsPower.GetIRawMinQ4()) < constmin(timeOptRailsPower.GetIRawMinQ3(), timeOptRailsPower.GetIRawMinQ4())) {
            // // if (powerOptRailsPower.GetIRawMaxQ1() > timeOptRailsPower.GetIRawMaxQ1() || powerOptRailsPower.GetIRawMinQ3() < timeOptRailsPower.GetIRawMinQ3()) {
            // //     *this = powerOptRailsPower;
            // // }
            // // else {
            // //     *this = timeOptRailsPower;
            // // }
            //
            // // When voltage goes down, the rails may go down if it can get more power
            // // const double timeOptIRawMax  = constmin(timeOptRailsPower.GetIRawMaxQ1() , timeOptRailsPower.GetIRawMaxQ2 (forceVVal >= 0.0 ? 0.0       : forceVVal));
            // // const double timeOptIRawMin  = constmax(timeOptRailsPower.GetIRawMinQ3() , timeOptRailsPower.GetIRawMinQ4 (forceVVal >= 0.0 ? forceVVal : 0.0      ));
            // // const double powerOptIRawMax = constmin(powerOptRailsPower.GetIRawMaxQ1(), powerOptRailsPower.GetIRawMaxQ2(forceVVal >= 0.0 ? 0.0       : forceVVal));
            // // const double powerOptIRawMin = constmax(powerOptRailsPower.GetIRawMinQ3(), powerOptRailsPower.GetIRawMinQ4(forceVVal >= 0.0 ? forceVVal : 0.0      ));
            // const double timeOptIMax  = constmin(timeOptRailsPower.GetIMaxQ1(1.0) , timeOptRailsPower.GetIMaxQ2 (forceVVal >= 0.0 ? 0.0       : forceVVal, 1.0));
            // const double timeOptIMin  = constmax(timeOptRailsPower.GetIMinQ3(1.0) , timeOptRailsPower.GetIMinQ4 (forceVVal >= 0.0 ? forceVVal : 0.0      , 1.0));
            // const double powerOptIMax = constmin(powerOptRailsPower.GetIMaxQ1(1.0), powerOptRailsPower.GetIMaxQ2(forceVVal >= 0.0 ? 0.0       : forceVVal, 1.0));
            // const double powerOptIMin = constmax(powerOptRailsPower.GetIMinQ3(1.0), powerOptRailsPower.GetIMinQ4(forceVVal >= 0.0 ? forceVVal : 0.0      , 1.0));
            // std::cout << "TimeOpt : " << timeOptIMax << ", " << timeOptIMin << std::endl;
            // std::cout << "TimeOpt : " << timeOptRailsPower.power << ", " << timeOptRailsPower.vPosValue << ", " << timeOptRailsPower.vNegValue << std::endl;
            // std::cout << "PowerOpt: " << powerOptIMax << ", " << powerOptIMin << std::endl;
            // std::cout << "PowerOpt: " << powerOptRailsPower.power << ", " << powerOptRailsPower.vPosValue << ", " << powerOptRailsPower.vNegValue << std::endl;
            // if (forceVVal < previous.railVMax && forceVVal > previous.railVMin && (powerOptIMax > timeOptIMax || powerOptIMin < timeOptIMin)) {
            //     *this = powerOptRailsPower;
            // }
            // else {
            //     *this = timeOptRailsPower;
            // }
        }

        HybridAutoRailsPower(const RailsPower& previous, const double clampVMax, const double clampVMin)
            : RailsPower(TimeOptimizationAutoRailsPower(previous, clampVMax, clampVMin))
        {
            // const TimeOptimizationAutoRailsPower  timeOptRailsPower  = TimeOptimizationAutoRailsPower(previous, clampVMax, clampVMin);
            // const PowerOptimizationAutoRailsPower powerOptRailsPower = PowerOptimizationAutoRailsPower(clampVMax, clampVMin);
            //
            // //if (constmax(powerOptRailsPower.GetIRawMaxQ1(), powerOptRailsPower.GetIRawMaxQ1()) > constmax(timeOptRailsPower.GetIRawMaxQ1(), timeOptRailsPower.GetIRawMaxQ2()) || constmin(powerOptRailsPower.GetIRawMinQ3(), powerOptRailsPower.GetIRawMinQ4()) < constmin(timeOptRailsPower.GetIRawMinQ3(), timeOptRailsPower.GetIRawMinQ4())) {
            // if (powerOptRailsPower.GetIRawMaxQ1() > timeOptRailsPower.GetIRawMaxQ1() || powerOptRailsPower.GetIRawMinQ3() < timeOptRailsPower.GetIRawMinQ3()) {
            //     *this = powerOptRailsPower;
            // }
            // else {
            //     *this = timeOptRailsPower;
            // }
            // // if (clampVMax > previous.railVMax && clampVMin < previous.railVMin) {
            // //     // *this = TimeOptimizationAutoRailsPower(previous, clampVMax, clampVMin);
            // //     *this = timeOptRailsPower;
            // // }
            // // else {
            // //     const PowerOptimizationAutoRailsPower powerOptRailsPower = PowerOptimizationAutoRailsPower(clampVMax, clampVMin);
            // //     *this = (powerOptRailsPower.power > timeOptRailsPower.power) ? powerOptRailsPower : timeOptRailsPower;
            // //     // *this = PowerOptimizationAutoRailsPower(clampVMax, clampVMin);
            // //     // const double newRailVMax  = PowerOptimizationAutoRailsPower::GetAutoRailVMax(clampVMax);
            // //     // const double newRailVMin  = PowerOptimizationAutoRailsPower::GetAutoRailVMin(clampVMin);
            // //     // if (newRailVMax < previous
            // // }
        }

        bool TryToGetHigherCurrent(const double iRange, const double forceVVal, const int gangFactor)
        {
            // const PowerOptimizationAutoRailsPower powerOptRailsPower = PowerOptimizationAutoRailsPower(forceVVal);
            // if (forceVVal >= 0.0) {
            //     const double vQ4 = (forceVVal >= 0.0 ? forceVVal : 0.0      );
            //     const double iMaxQ1 = GetIMaxQ1(gangFactor);
            //     const double iMinQ4 = GetIMinQ4(vQ4, gangFactor);
            //     const double optIMaxQ1 = powerOptRailsPower.GetIMaxQ1(gangFactor);
            //     const double optIMinQ4 = powerOptRailsPower.GetIMinQ4(vQ4, gangFactor);
            //     if (optIMaxQ1 > iMaxQ1 || optIMinQ4 < iMinQ4) {
            //         *this = powerOptRailsPower;
            //         return true;
            //     }
            // }
            // else {
            //     const double vQ2 = (forceVVal >= 0.0 ? 0.0       : forceVVal);
            //     const double iMaxQ2 = GetIMaxQ2(vQ2, gangFactor);
            //     const double iMinQ3 = GetIMinQ3(gangFactor);
            //     const double optIMaxQ2 = powerOptRailsPower.GetIMaxQ2(vQ2, gangFactor);
            //     const double optIMinQ3 = powerOptRailsPower.GetIMinQ3(gangFactor);
            //     if (optIMaxQ2 > iMaxQ2 || optIMinQ3 < iMinQ3) {
            //         *this = powerOptRailsPower;
            //         return true;
            //     }
            // }
            // return false;
            using namespace LTXC::VI100_SUP_LIB;
            const PowerOptimizationAutoRailsPower powerOptRailsPower = PowerOptimizationAutoRailsPower(forceVVal);
            const double vQ2 = (forceVVal >= 0.0 ? 0.0       : forceVVal);
            const double vQ4 = (forceVVal >= 0.0 ? forceVVal : 0.0      );
            const double iOutMax = constmin(GetIOutMaxQ1(iRange, gangFactor), GetIOutMaxQ2(iRange, vQ2, gangFactor));
            const double iOutMin = constmax(GetIOutMinQ3(iRange, gangFactor), GetIOutMinQ4(iRange, vQ4, gangFactor));
            const double powerOptIOutMax = constmin(powerOptRailsPower.GetIOutMaxQ1(iRange, gangFactor), powerOptRailsPower.GetIOutMaxQ2(iRange, vQ2, gangFactor));
            const double powerOptIOutMin = constmax(powerOptRailsPower.GetIOutMinQ3(iRange, gangFactor), powerOptRailsPower.GetIOutMinQ4(iRange, vQ4, gangFactor));
            // std::cout << __FILE__ << ", " << __LINE__
            //     << ": vQ2 " << vQ2
            //     << ", vQ4 " << vQ4
            //     << ", forceVVal " << forceVVal
            //     << ", iRange " << iRange
            //     // << ", GetIOutMaxQ1(iRange, gangFactor) " << GetIOutMaxQ1(iRange, gangFactor)
            //     // << ", GetIOutMaxQ2(iRange, vQ2, gangFactor) " << GetIOutMaxQ2(iRange, vQ2, gangFactor)
            //     << ", iOutMax " << iOutMax
            //     // << ", GetIOutMinQ3(iRange, gangFactor) " << GetIOutMinQ3(iRange, gangFactor)
            //     // << ", GetIOutMinQ4(iRange, vQ4, gangFactor) " << GetIOutMinQ4(iRange, vQ4, gangFactor)
            //     << ", iOutMin " << iOutMin
            //     // << ", powerOptRailsPower.GetIOutMaxQ1(iRange, gangFactor) " << powerOptRailsPower.GetIOutMaxQ1(iRange, gangFactor)
            //     // << ", powerOptRailsPower.GetIOutMaxQ2(iRange, vQ2, gangFactor) " << powerOptRailsPower.GetIOutMaxQ2(iRange, vQ2, gangFactor)
            //     << ", powerOptIOutMax " << powerOptIOutMax
            //     // << ", powerOptRailsPower.GetIOutMinQ3(iRange, gangFactor) " << powerOptRailsPower.GetIOutMinQ3(iRange, gangFactor)
            //     // << ", powerOptRailsPower.GetIOutMinQ4(iRange, vQ4, gangFactor) " << powerOptRailsPower.GetIOutMinQ4(iRange, vQ4, gangFactor)
            //     << ", powerOptIOutMin " << powerOptIOutMin
            //     << ", (powerOptIOutMax > iOutMax || powerOptIOutMin < iOutMin) " << (powerOptIOutMax > iOutMax || powerOptIOutMin < iOutMin)
            //     << std::endl;

            if (powerOptIOutMax > iOutMax || powerOptIOutMin < iOutMin) {
                *this = powerOptRailsPower;
                return true;
            }
            return false;
        }

        bool TryToGetHigherPosCurrent(const double iRange, const double clampVMax, const double clampVMin, const int gangFactor)
        {
            using namespace LTXC::VI100_SUP_LIB;
            if (clampVMax >= railVMax && clampVMin <= railVMin) {
                return false;
            }

            const PowerOptimizationAutoRailsPower powerOptRailsPower = PowerOptimizationAutoRailsPower(clampVMax, clampVMin);
            const double vQ2 = ClampsV::GetAdjustedClampVmin(clampVMin);
            // const double vQ4 = ClampsV::GetAdjustedClampVmax(clampVMax);
            const double iOutMax = constmin(GetIOutMaxQ1(iRange, gangFactor), GetIOutMaxQ2(iRange, vQ2, gangFactor));
            // const double iOutMin = constmax(GetIOutMinQ3(iRange, gangFactor), GetIOutMinQ4(iRange, vQ4, gangFactor));
            const double powerOptIOutMax = constmin(powerOptRailsPower.GetIOutMaxQ1(iRange, gangFactor), powerOptRailsPower.GetIOutMaxQ2(iRange, vQ2, gangFactor));
            // const double powerOptIOutMin = constmax(powerOptRailsPower.GetIOutMinQ3(iRange, gangFactor), powerOptRailsPower.GetIOutMinQ4(iRange, vQ4, gangFactor));
            if (powerOptIOutMax > iOutMax) {
                *this = powerOptRailsPower;
                return true;
            }
            return false;
        }

        bool TryToGetLowerNegCurrent(const double iRange, const double clampVMax, const double clampVMin, const int gangFactor)
        {
            using namespace LTXC::VI100_SUP_LIB;
            if (clampVMax >= railVMax && clampVMin <= railVMin) {
                return false;
            }

            const PowerOptimizationAutoRailsPower powerOptRailsPower = PowerOptimizationAutoRailsPower(clampVMax, clampVMin);
            const double vQ4 = ClampsV::GetAdjustedClampVmax(clampVMax);
            const double iOutMin = constmax(GetIOutMinQ3(iRange, gangFactor), GetIOutMinQ4(iRange, vQ4, gangFactor));
            const double powerOptIOutMin = constmax(powerOptRailsPower.GetIOutMinQ3(iRange, gangFactor), powerOptRailsPower.GetIOutMinQ4(iRange, vQ4, gangFactor));
            if (powerOptIOutMin < iOutMin) {
                *this = powerOptRailsPower;
                return true;
            }
            return false;
        }
    };

    //----------------------------------------------------------------------------
    // array initialization settings
    // type of Value ("T") must be the same with type of element in array
    template <typename T>
    struct ArrayInit {
        int Size;
        T Value;
    };

    template<typename M1DT, typename FundT = typename M1DT::type>
    void FillArray(M1DT& array, const unsigned InitBegin, const std::vector<ArrayInit<FundT> > &Inits)
    {
        const unsigned numInits = Inits.size();
        const Sites savedSites(ActiveSites);
        for (SiteIter siteIter = savedSites.Begin(); !siteIter.End(); ++siteIter) {
            const SITE site(siteIter.GetValue());
            FundT* ptrElem = nullptr;
            FundT* ptrEnd = nullptr;
            array[site].GetPointers(ptrElem, ptrEnd);
            ptrElem += InitBegin;

            for(unsigned i = 0; i < numInits; ++i) {
                const unsigned size = Inits[i].Size;
                const FundT& value  = Inits[i].Value;
                FundT* fillEnd = std::min(ptrElem + size, ptrEnd);
                while (ptrElem < fillEnd) {
                    (*ptrElem) = value;
                    ++ptrElem;
                }
            }
        }
    }

    template<typename VT>
    void FillArray(UTL::EnumM1D<VT>& array, const unsigned InitBegin, const std::vector<ArrayInit<VT> > &Inits)
    {
        unsigned idx = InitBegin;
        unsigned numInits = Inits.size();
        for(unsigned i = 0; i < numInits; ++i) {
            int Size = Inits[i].Size;
            const VT &Value = Inits[i].Value;
            for(unsigned j = 0; j < Size; ++j) {
                array.SetValue(idx, Value);
                ++idx;
            }
        }
    }

    template<typename M1DT, typename FundT = typename M1DT::type>
    void FillArray(M1DT& array, const std::vector<ArrayInit<FundT> > &Inits)
    {
        return FillArray(array, 0, Inits);
    }

    //----------------------------------------------------------------------------
    template<typename M1DT, typename FundT = typename M1DT::type>
    void FillArray(M1DT& array, unsigned const start, unsigned const length, FundT const value)
    {
        const Sites savedSites(ActiveSites);
        for (SiteIter siteIter = savedSites.Begin(); !siteIter.End(); ++siteIter) {
            const SITE site(siteIter.GetValue());
            FundT* ptrElem = nullptr;
            FundT* ptrEnd = nullptr;
            array[site].GetPointers(ptrElem, ptrEnd);
            ptrElem += start;
            FundT* fillEnd = std::min(ptrElem + length, ptrEnd);
            while (ptrElem < fillEnd) {
                (*ptrElem) = value;
                ++ptrElem;
            }
        }
    }

    //----------------------------------------------------------------------------
    template<typename VT>
    void FillArray(UTL::EnumM1D<VT>& array, unsigned const start, unsigned const length, VT const value)
    {
        int const end = start + length;
        for (int i = start; i < end; ++i) {
            array.SetValue(i, value);
        }
    }

    //----------------------------------------------------------------------------
    template<typename M1DT, typename FundT = typename M1DT::type>
    void FillArrayWith2Values(M1DT& array, unsigned const start, unsigned const length, FundT const value1, FundT const value2)
    {
        const Sites savedSites(ActiveSites);
        for (SiteIter siteIter = savedSites.Begin(); !siteIter.End(); ++siteIter) {
            const SITE site(siteIter.GetValue());
            FundT* ptrElem = nullptr;
            FundT* ptrEnd = nullptr;
            array[site].GetPointers(ptrElem, ptrEnd);
            ptrElem += start;

            const unsigned long fillLength  = std::min((unsigned long)length, (unsigned long)(ptrEnd - ptrElem));
            const unsigned long fill2Length = ((fillLength >> 1) << 1);
            FundT const* fillEnd  = ptrElem + fillLength;
            FundT const* fill2End = ptrElem + fill2Length;
            while (ptrElem < fill2End) {
                (*ptrElem) = value1;
                ++ptrElem;
                (*ptrElem) = value2;
                ++ptrElem;
            }
            if (ptrElem < fillEnd) {
                (*ptrElem) = value1;
            }
        }
    }

    //----------------------------------------------------------------------------
    template<typename VT>
    void FillArrayWith2Values(UTL::EnumM1D<VT>& array, unsigned const start, unsigned const length, VT const value1, VT const value2)
    {
        int const end = start + length;
        for (int i = start; i < end; ++i) {
            !((i-start) & 1) ? array.SetValue(i, value1) : array.SetValue(i, value2);
        }
    }

    //----------------------------------------------------------------------------
    template<typename M1DT, typename FundT = typename M1DT::type>
    bool FillArrayWithBank(PinML const& pins, M1DT& array, int const start, int const length, std::initializer_list<FundT> const Inits)
    {
        IMPORT_UT_CONTEXT(); // This allows us to use CHECK macros
        using namespace VI100_SUP_LIB;

        std::map<int, FundT> InitsMap;
        std::vector<FundT> InitsVector(Inits);
        int const numInits = InitsVector.size();
        int const numPins  = pins.GetNumPins();
        SITE site = *ActiveSites.Begin();
        utl_IPinML const ipins(UTL_GetInternalPinML(pins));

        int const end = start + length;
        if (numPins < end) {
            VERBOSE_TEXT(std::cerr << "Start value or length is out of range."
                                   << ", pins: " << pins
                                   << ", start: " << start
                                   << ", length: " << length << std::endl);
            return false;
        }

        for (int i = start; i < end; ++i) {
            utl_PinSRec const& pinSrec(ipins.GetFilteredPinRec(site, i));
            if (!pinSrec.Valid()) {
                continue;
            }
            Core::ResourceItem const& rsrcItem = pinSrec.GetTesterBusResourceItem();
            int const channelId = VI100ConfigSupport::getRelChannelId(rsrcItem);
            int bankId = (channelId - 1) / LTXC::PHX_VI100::NUM_CHANNEL_PER_BANK;

            // if ((bankId + 1) <= numInits) {
            //     if (InitsMap.find(bankId+1) == InitsMap.end()) {
            //         InitsMap.insert(std::pair<int, FundT>(bankId+1, InitsVector[0]));
            //         InitsVector.erase(InitsVector.begin());
            //     }
            //     array.SetValue(i, InitsMap.find(bankId+1)->second);
            // } else { // if value is not enough for bank, need to report error
            //     VERBOSE_TEXT(std::cerr << "warning: Set value is not enough for bank." << std::endl);
            //     return false;
            // }

            bankId = bankId%numInits;
            if (InitsMap.find(bankId+1) == InitsMap.end()) {
                InitsMap.insert(std::pair<int, FundT>(bankId+1, InitsVector[0]));
                InitsVector.erase(InitsVector.begin());
            }
            array.SetValue(i, InitsMap.find(bankId+1)->second);
            // if value is not enough for bank, repeat the value.
        }
        return true;
    }

    template<typename M1DT, typename FundT = typename M1DT::type>
    bool FillArrayWithBank(PinML const& pins, M1DT& array, std::initializer_list<FundT> const Inits) {
        return FillArrayWithBank(pins, array, 0, pins.GetNumPins(), Inits);
    }

    template<typename VT>
    bool FillArrayWithBank(PinML const& pins, UTL::EnumM1D<VT>& array, int const start, int const length, std::initializer_list<VT> const Inits)
    {
        IMPORT_UT_CONTEXT(); // This allows us to use CHECK macros
        using namespace VI100_SUP_LIB;

        std::map<int, VT> InitsMap;
        std::vector<VT> InitsVector(Inits);
        int const numInits = InitsVector.size();
        int const numPins  = pins.GetNumPins();
        SITE site = *ActiveSites.Begin();
        utl_IPinML const ipins(UTL_GetInternalPinML(pins));

        int const end = start + length;
        if (numPins < end) {
            VERBOSE_TEXT(std::cerr << "Start value or length is out of range."
                                   << ", pins: " << pins
                                   << ", start: " << start
                                   << ", length: " << length << std::endl);
            return false;
        }

        for (int i = start; i < end; ++i) {
            utl_PinSRec const& pinSrec(ipins.GetFilteredPinRec(site, i));
            if (!pinSrec.Valid()) {
                continue;
            }
            Core::ResourceItem const& rsrcItem = pinSrec.GetTesterBusResourceItem();
            int const channelId = VI100ConfigSupport::getRelChannelId(rsrcItem);
            int bankId = (channelId - 1) / LTXC::PHX_VI100::NUM_CHANNEL_PER_BANK;

            // if ((bankId + 1) <= numInits) {
            //     if (InitsMap.find(bankId+1) == InitsMap.end()) {
            //         InitsMap.insert(std::pair<int, VT>(bankId+1, InitsVector[0]));
            //         InitsVector.erase(InitsVector.begin());
            //     }
            //     array.SetValue(i, InitsMap.find(bankId+1)->second);
            // } else { // if value is not enough for bank, need to report error
            //     VERBOSE_TEXT(std::cerr << "Set value is not enough for bank." << std::endl);
            //     return false;
            // }

            bankId = bankId%numInits;
            if (InitsMap.find(bankId+1) == InitsMap.end()) {
                InitsMap.insert(std::pair<int, VT>(bankId+1, InitsVector[0]));
                InitsVector.erase(InitsVector.begin());
            }
            array.SetValue(i, InitsMap.find(bankId+1)->second);
            // if value is not enough for bank, repeat the value.
        }
        return true;
    }

    template<typename M1DT, typename FundT = typename M1DT::type>
    bool FillArrayWithBank(PinML const& pins, M1DT& array, int const start, int const length, std::map<int, FundT> const InitsMap)
    {
        IMPORT_UT_CONTEXT(); // This allows us to use CHECK macros
        using namespace VI100_SUP_LIB;

        int const numPins  = pins.GetNumPins();
        SITE site = *ActiveSites.Begin();
        utl_IPinML const ipins(UTL_GetInternalPinML(pins));

        int const end = start + length;
        if (numPins < end) {
            VERBOSE_TEXT(std::cerr << "Start value or length is out of range."
                                   << ", pins: " << pins
                                   << ", start: " << start
                                   << ", length: " << length << std::endl);
            return false;
        }

        for (int i = start; i < end; ++i) {
            utl_PinSRec const& pinSrec(ipins.GetFilteredPinRec(site, i));
            if (!pinSrec.Valid()) {
                continue;
            }
            Core::ResourceItem const& rsrcItem = pinSrec.GetTesterBusResourceItem();
            int const channelId = VI100ConfigSupport::getRelChannelId(rsrcItem);
            int bankId = (channelId - 1) / LTXC::PHX_VI100::NUM_CHANNEL_PER_BANK;

            if (InitsMap.find(bankId+1) != InitsMap.end()) {
                array.SetValue(i, InitsMap.find(bankId+1)->second);
            }
        }
        return true;
    }

    template<typename M1DT, typename FundT = typename M1DT::type>
    bool FillArrayWithBank(PinML const& pins, M1DT& array, std::map<int, FundT> const InitsMap) {
        return FillArrayWithBank(pins, array, 0, pins.GetNumPins(), InitsMap);
    }

    template<typename VT>
    bool FillArrayWithBank(PinML const& pins, UTL::EnumM1D<VT>& array, int const start, int const length, std::map<int, VT> const InitsMap)
    {
        IMPORT_UT_CONTEXT(); // This allows us to use CHECK macros
        using namespace VI100_SUP_LIB;

        int const numPins  = pins.GetNumPins();
        SITE site = *ActiveSites.Begin();
        utl_IPinML const ipins(UTL_GetInternalPinML(pins));

        int const end = start + length;
        if (numPins < end) {
            VERBOSE_TEXT(std::cerr << "Start value or length is out of range."
                                   << ", pins: " << pins
                                   << ", start: " << start
                                   << ", length: " << length << std::endl);
            return false;
        }

        for (int i = start; i < end; ++i) {
            utl_PinSRec const& pinSrec(ipins.GetFilteredPinRec(site, i));
            if (!pinSrec.Valid()) {
                continue;
            }
            Core::ResourceItem const& rsrcItem = pinSrec.GetTesterBusResourceItem();
            int const channelId = VI100ConfigSupport::getRelChannelId(rsrcItem);
            int bankId = (channelId - 1) / LTXC::PHX_VI100::NUM_CHANNEL_PER_BANK;

            if (InitsMap.find(bankId+1) != InitsMap.end()) {
                array.SetValue(i, InitsMap.find(bankId+1)->second);
            }
        }
        return true;
    }

    //----------------------------------------------------------------------------
    template<typename M1DT, typename FundT = typename M1DT::type>
    void FillArrayBySetValue(M1DT& array, std::vector<FundT> const Value)
    {
        unsigned const length = array.GetSize();
        int index = 0;
        for (int i = 0; i < length; ++i) {
            array.SetValue(i, Value[index]);
            index ++;
            if (index > Value.size()-1) {
                index = 0;
            }
        }
    }

    template<typename VT>
    void FillArrayBySetValue(UTL::EnumM1D<VT>& array, std::vector<VT> const Value)
    {
        unsigned const length = array.GetSize();
        int index = 0;
        for (int i = 0; i < length; ++i) {
            array.SetValue(i, Value[index]);
            index ++;
            if (index > Value.size()-1) {
                index = 0;
            }
        }
    }

    //----------------------------------------------------------------------------
    template<typename M1DT, typename FundT = typename M1DT::type>
    void Fill2SiteArray(M1DT& array, int const newSize, FundT const site1Value, FundT const site2Value)
    {
        UTL::UnsignedM val;
        val[SITE_1] = site1Value;
        val[SITE_2] = site2Value;
        array.Resize(newSize, val, SV_CONTENT_LOSE);
    }

    //----------------------------------------------------------------------------
    template<typename VT>
    void Fill2SiteArray(UTL::EnumM1D<VT>& array, int const newSize, VT const site1Value, VT const site2Value)
    {
        UTL::EnumM<VT> val;
        val[SITE_1] = site1Value;
        val[SITE_2] = site2Value;
        array.Resize(newSize, val, SV_CONTENT_LOSE);
    }

    //----------------------------------------------------------------------------
    template<typename M1DT, typename FundT = typename M1DT::type>
    FundT GetFirstValue(M1DT const& array)
    {
        unsigned const size = array.GetSize();
        const Sites savedSites(ActiveSites);
        for (SiteIter sItr(savedSites.Begin()); !sItr.End(); ++sItr) {
            SITE site(sItr.GetValue());
            for (int idx(0); idx < size; ++idx) {
                return array[site][idx];
            }
        }
        return (FundT)0;
    }

    //----------------------------------------------------------------------------
    // Element-wise minimum
    template<typename M1DT, typename FundT = typename M1DT::type>
    void ElementWiseMin(M1DT& result, const M1DT& a, const M1DT& b)
    {
        const Sites savedSites(ActiveSites);
        const unsigned length(min(a.GetSize(), b.GetSize()));
        result = M1DT(length, 0);
        for (SiteIter siteIter = savedSites.Begin(); !siteIter.End(); ++siteIter) {
            const SITE site(siteIter.GetValue());
            FundT* ptrElem = nullptr;
            FundT* ptrEnd = nullptr;
            const FundT* ptrAElem = nullptr;
            const FundT* ptrAEnd = nullptr;
            const FundT* ptrBElem = nullptr;
            const FundT* ptrBEnd = nullptr;
            result[site].GetPointers(ptrElem, ptrEnd);
            a[site].GetPointers(ptrAElem, ptrAEnd);
            b[site].GetPointers(ptrBElem, ptrBEnd);
            while (ptrElem < ptrEnd) {
                *ptrElem = std::min(*ptrAElem, *ptrBElem);
                ++ptrElem;
                ++ptrAElem;
                ++ptrBElem;
            }
        }
    }

    //----------------------------------------------------------------------------
    // Element-wise maximum
    template<typename M1DT, typename FundT = typename M1DT::type>
    void ElementWiseMax(M1DT& result, const M1DT& a, const M1DT& b)
    {
        const Sites savedSites(ActiveSites);
        const unsigned length(min(a.GetSize(), b.GetSize()));
        result = M1DT(length, 0);
        for (SiteIter siteIter = savedSites.Begin(); !siteIter.End(); ++siteIter) {
            const SITE site(siteIter.GetValue());
            FundT* ptrElem = nullptr;
            FundT* ptrEnd = nullptr;
            const FundT* ptrAElem = nullptr;
            const FundT* ptrAEnd = nullptr;
            const FundT* ptrBElem = nullptr;
            const FundT* ptrBEnd = nullptr;
            result[site].GetPointers(ptrElem, ptrEnd);
            a[site].GetPointers(ptrAElem, ptrAEnd);
            b[site].GetPointers(ptrBElem, ptrBEnd);
            while (ptrElem < ptrEnd) {
                *ptrElem = std::max(*ptrAElem, *ptrBElem);
                ++ptrElem;
                ++ptrAElem;
                ++ptrBElem;
            }
        }
    }

    //----------------------------------------------------------------------------
    template<typename TM1DT, typename SM1DT, typename TFundT = typename TM1DT::type>
    TM1DT StructuredVariableCast(SM1DT const& srcM1D)
    {
        unsigned const size = srcM1D.GetSize();
        TM1DT resultM1D(size);
        const Sites savedSites(ActiveSites);
        for (SiteIter sItr(savedSites.Begin()); !sItr.End(); ++sItr) {
            SITE site(sItr.GetValue());
            for (int idx(0); idx < size; ++idx) {
                resultM1D[site][idx] = (TFundT)srcM1D[site][idx];
            }
        }

        return resultM1D;
    }

    //----------------------------------------------------------------------------
    template<typename TM1DT, typename SM1DT, typename TFundT = typename TM1DT::type>
        TM1DT& StructuredVariableCast(SM1DT const& srcM1D, TM1DT& resultM1D)
    {
        unsigned const size = srcM1D.GetSize();
        resultM1D.Resize(size, SV_CONTENT_LOSE);
        const Sites savedSites(ActiveSites);
        for (SiteIter sItr(savedSites.Begin()); !sItr.End(); ++sItr) {
            SITE site(sItr.GetValue());
            for (int idx(0); idx < size; ++idx) {
                resultM1D[site][idx] = (TFundT)srcM1D[site][idx];
            }
        }

        return resultM1D;
    }

    //----------------------------------------------------------------------------
    // Can not input the pins which have multiple sites in one board
    void SplitPinsByBoard(PinML const& pins, std::vector<PinML>& pinsByBoard)
    {
        int const numPins = pins.GetNumPins();
        std::set<int> usedPgId;
        std::map<int, PinML> usedBoard;
        utl_IPinML const ipins(UTL_GetInternalPinML(pins));
        int numBoards = 0;

        for (utl_IPinMLIter pinIter = ipins.Begin(); !pinIter.End(); ++pinIter) {
            const utl_PinSRec &pinSRec = *pinIter;
            int board = pinSRec.GetBoardSlot();
            int pgId = pinSRec.GetPgid();

            if (usedPgId.count(pgId) > 0) {
                // skip the PinM which was already processed
                continue;
            }
            usedPgId.insert(pgId);

            auto it(usedBoard.find(board));
            if (it != usedBoard.end()) {
                it->second += pins[pinSRec.GetPinIndex()];
            }
            else {
                usedBoard.emplace(std::pair<int, PinML>(board, pins[pinSRec.GetPinIndex()]));
                numBoards ++;
            }
        }

        pinsByBoard.resize(numBoards);
        int i = 0;
        for (auto it = usedBoard.begin(); it != usedBoard.end(); ++it)
        {
            PinML& result = pinsByBoard[i];
            result = it->second;
            i++;
        }
    }

    //----------------------------------------------------------------------------
    class PinGroupContainer
    {
        static const unsigned numBanksPerBoard = LTXC::PHX_VI100::NUM_BANKS_PER_BOARD_32;
        static bool enabledBanks[numBanksPerBoard];
        static std::list<PinGroupContainer*> pgList;
        static const PinML dummyPinML;

    protected:
        // bool  initialized;
        PinML pins;
        PinML pinsA;
        PinML pinsB;

        PinML filteredPins;
        PinML filteredPinsA;
        PinML filteredPinsB;

        std::array<PinML, numBanksPerBoard> pinBanks;
        std::array<PinML, numBanksPerBoard> pinBanksA;
        std::array<PinML, numBanksPerBoard> pinBanksB;

    public:
        //PinGroupContainer() : initialized(false) {}

        PinGroupContainer(const std::string& pinGroupName, const std::string& pinGroupNameA, const std::string& pinGroupNameB)
        : pins(pinGroupName.c_str()), pinsA(pinGroupNameA.c_str()), pinsB(pinGroupNameB.c_str())
        {
            PinGroupContainer::pgList.push_back(this);
            PinGroupContainer::UpdateFilteredPins(*this);
        }

        virtual ~PinGroupContainer()
        {
            PinGroupContainer::pgList.remove(this);
        }

        // bool Initialize(char const pinGroupName[], char const pinAGroupName[], char const pinBGroupName[])
        // {
        //     if (!initialized) {
        //         pins  = PinML(pinGroupName);
        //         pinsA = PinML(pinAGroupName);
        //         pinsB = PinML(pinBGroupName);
        //         PinGroupContainer::pgList.push_back(this);
        //         PinGroupContainer::UpdateFilteredPins(*this);
        //         initialized = true;
        //     }
        //     return initialized;
        // }

        // default is the whole group
        operator PinML const&() const { return filteredPins ; }
        PinML const& GetAll  () const { return filteredPins ; }
        PinML const& GetPortA() const { return filteredPinsA; }
        PinML const& GetPortB() const { return filteredPinsB; }
        PinML const& GetBank     (int bankId) const { const int bankIndex = bankId - 1; return (bankIndex < 0 || bankIndex >= PinGroupContainer::numBanksPerBoard) ? pinBanks[bankIndex]  : PinGroupContainer::dummyPinML; }
        PinML const& GetBankPortA(int bankId) const { const int bankIndex = bankId - 1; return (bankIndex < 0 || bankIndex >= PinGroupContainer::numBanksPerBoard) ? pinBanksA[bankIndex] : PinGroupContainer::dummyPinML; }
        PinML const& GetBankPortB(int bankId) const { const int bankIndex = bankId - 1; return (bankIndex < 0 || bankIndex >= PinGroupContainer::numBanksPerBoard) ? pinBanksB[bankIndex] : PinGroupContainer::dummyPinML; }
        PinML const& GetBank1     () const { return  pinBanks[0]; }
        PinML const& GetBank1PortA() const { return pinBanksA[0]; }
        PinML const& GetBank1PortB() const { return pinBanksB[0]; }
        PinML const& GetBank2     () const { return  pinBanks[1]; }
        PinML const& GetBank2PortA() const { return pinBanksA[1]; }
        PinML const& GetBank2PortB() const { return pinBanksB[1]; }
        PinML const& GetBank3     () const { return  pinBanks[2]; }
        PinML const& GetBank3PortA() const { return pinBanksA[2]; }
        PinML const& GetBank3PortB() const { return pinBanksB[2]; }
        PinML const& GetBank4     () const { return  pinBanks[3]; }
        PinML const& GetBank4PortA() const { return pinBanksA[3]; }
        PinML const& GetBank4PortB() const { return pinBanksB[3]; }
        PinML const& GetBank5     () const { return  pinBanks[4]; }
        PinML const& GetBank5PortA() const { return pinBanksA[4]; }
        PinML const& GetBank5PortB() const { return pinBanksB[4]; }
        PinML const& GetBank6     () const { return  pinBanks[5]; }
        PinML const& GetBank6PortA() const { return pinBanksA[5]; }
        PinML const& GetBank6PortB() const { return pinBanksB[5]; }
        PinML const& GetBank7     () const { return  pinBanks[6]; }
        PinML const& GetBank7PortA() const { return pinBanksA[6]; }
        PinML const& GetBank7PortB() const { return pinBanksB[6]; }
        PinML const& GetBank8     () const { return  pinBanks[7]; }
        PinML const& GetBank8PortA() const { return pinBanksA[7]; }
        PinML const& GetBank8PortB() const { return pinBanksB[7]; }
        bool         IsEmpty () const { return filteredPins.GetNumPins() < 1; }
        virtual bool IsEqual(const PinGroupContainer& that) const { return filteredPins == that.filteredPins && filteredPinsA == that.filteredPinsA && filteredPinsB == that.filteredPinsB; }

    public:
        static const PinGroupContainer NullPinGroupContainer;

        // Update all PinGroupContainer based on the enabled banks indiciated in commaSeparatedBankNoList.
        static void UpdateEnabledBanks(std::string commaSeparatedBankNoList)
        {
            IMPORT_UT_CONTEXT();
            using namespace LTXC::PHX_VI100;
            bool enables[numBanksPerBoard];
            std::fill(&enables[0], (&enables[0]) + numBanksPerBoard, false);

            int bankNo = 0;
            // int count = 0;
            if (commaSeparatedBankNoList.empty()) VERBOSE_CHECK(!commaSeparatedBankNoList.empty());
            std::stringstream ss(commaSeparatedBankNoList);
            while (!ss.eof()) {
                while (!std::isdigit(ss.peek()) && !ss.eof()) {
                    ss.ignore();
                }

                ss >> bankNo;
                const bool validBankNum((bankNo > 0) && (bankNo <= numBanksPerBoard));
                if (validBankNum) {
                    enables[bankNo - 1] = true;
                } else VERBOSE_CHECK(validBankNum);
            }

            PinGroupContainer::UpdateEnabledBanks(enables);
        }

        // Update all PinGroupContainer based on the enabled banks indiciated in the bool array enables.
        static void UpdateEnabledBanks(bool enables[numBanksPerBoard])
        {
            bool needUpdate = false;
            for (int i = 0; i < numBanksPerBoard; ++i) {
                needUpdate |= (PinGroupContainer::enabledBanks[i] ^ enables[i]);
                PinGroupContainer::enabledBanks[i] = enables[i];
            }

            if (needUpdate) {
                for (auto pg : PinGroupContainer::pgList) {
                    PinGroupContainer::UpdateFilteredPins(*pg);
                }
            }
        }

    private:
        // The bank index is zero-based, so the index of Bank1 is 0, Bank2 is 1 and so on.
        static int GetBankIndex(int channelId)
        {
            //IMPORT_UT_CONTEXT();
            const bool invalidChannelId(channelId < 1);
            if (invalidChannelId) {
                //VERBOSE_CHECK(!channelIdIsNegative);
                std::cerr << __PRETTY_FUNCTION__ << ": Invalid channelId " << channelId << std::endl;
                return -1;
            }
            return (channelId - 1) / LTXC::PHX_VI100::NUM_CHANNEL_PER_BANK;
        }

        static void UpdateFilteredPins(PinGroupContainer& pg)
        {
            using namespace VI100_SUP_LIB;

            pg.filteredPins  = pg.pins;
            pg.filteredPinsA = pg.pinsA;
            pg.filteredPinsB = pg.pinsB;
            std::vector<std::reference_wrapper<PinML>> filteredPinsVector = { pg.filteredPins, pg.filteredPinsA, pg.filteredPinsB};
            SITE site = *ActiveSites.Begin();
            // Exclude pins of bank with this bankIndex
            for (PinML& pins : filteredPinsVector) {
                int const numPins = pins.GetNumPins();
                utl_IPinML const ipins(UTL_GetInternalPinML(pins));
                for (int i = numPins - 1; i > -1; --i) {
                    utl_PinSRec const& pinSrec(ipins.GetFilteredPinRec(site, i));
                    if (!pinSrec.Valid()) {
                        std::cerr << __PRETTY_FUNCTION__ << ": Invalid utl_PinSRec of " << pins[i] << std::endl;
                        continue;
                    }
                    Core::ResourceItem const& rsrcItem = pinSrec.GetTesterBusResourceItem();
                    int const channelId = VI100ConfigSupport::getRelChannelId(rsrcItem);
                    int const bankIndex = PinGroupContainer::GetBankIndex(channelId);
                    if (bankIndex < 0 || bankIndex >= PinGroupContainer::numBanksPerBoard) {
                        std::cerr << __PRETTY_FUNCTION__ << ": Fail to determine bank ID of resource item " << rsrcItem << ". channelId " << channelId << std::endl;
                        continue;
                    }
                    if (!PinGroupContainer::enabledBanks[bankIndex]) {
                        pins.Erase(i);
                    }
                }
            }

            // Update bank pins
            std::vector<std::reference_wrapper<std::array<PinML, numBanksPerBoard>>> bankPinsVector = { pg.pinBanks, pg.pinBanksA, pg.pinBanksB };
            for (std::size_t vectorIdx = 0; vectorIdx < bankPinsVector.size(); ++vectorIdx) {
                PinML const& pins = filteredPinsVector[vectorIdx];
                std::array<PinML, numBanksPerBoard>& banks = bankPinsVector[vectorIdx];
                for (std::size_t bankIndex = 0; bankIndex < PinGroupContainer::numBanksPerBoard; ++bankIndex) {
                    banks[bankIndex].Erase();
                }
                int const numPins = pins.GetNumPins();
                utl_IPinML const ipins(UTL_GetInternalPinML(pins));
                for (int i = 0; i < numPins; ++i) {
                    utl_PinSRec const& pinSrec(ipins.GetFilteredPinRec(site, i));
                    if (!pinSrec.Valid()) {
                        std::cerr << __PRETTY_FUNCTION__ << ": Invalid utl_PinSRec of " << pins[i] << std::endl;
                        continue;
                    }
                    Core::ResourceItem const& rsrcItem = pinSrec.GetTesterBusResourceItem();
                    int const channelId = VI100ConfigSupport::getRelChannelId(rsrcItem);
                    int const bankIndex = PinGroupContainer::GetBankIndex(channelId);
                    if (bankIndex < 0 || bankIndex >= PinGroupContainer::numBanksPerBoard) {
                        std::cerr << __PRETTY_FUNCTION__ << ": Fail to determine bank ID of resource item " << rsrcItem << ". channelId " << channelId << std::endl;
                        continue;
                    }
                    banks[bankIndex] += pins[i];
                }
            }
        }

        // Disallow copies of any kind
        PinGroupContainer(const PinGroupContainer&) = delete;
        PinGroupContainer& operator=(const PinGroupContainer&) = delete;
    };
    bool PinGroupContainer::enabledBanks[PinGroupContainer::numBanksPerBoard] = { true, true, true, true, true, true, true, true };
    std::list<PinGroupContainer*> PinGroupContainer::pgList;
    const PinML PinGroupContainer::dummyPinML;

    const PinGroupContainer PinGroupContainer::NullPinGroupContainer("", "", "");

    //----------------------------------------------------------------------------
    struct DefaultVector
    {
        double configV;
        double configI;
        double clampVmax;
        double clampVmin;
        double clampImax;
        double clampImin;
        double forceIRange;
        double measureIRange;
        double compensationVCload;
    };

    struct LimitVector
    {
        double configVMax;
        double configVMin;
        double configIMax;
        double configIMin;
        double clampVmaxMax;
        double clampVmaxMin;
        double clampVminMax;
        double clampVminMin;
        double clampImaxMax;
        double clampImaxMin;
        double clampIminMax;
        double clampIminMin;
        double forceVMax;
        double forceVMin;
        double forceIMax;
        double forceIMin;
        double forceVRangeMax;
        double forceVRangeMin;
        double forceIRangeMax;
        double forceIRangeMin;
        double measureVRangeMax;
        double measureVRangeMin;
        double measureIRangeMax;
        double measureIRangeMin;
        double compensationVCloadMax;
        double compensationVCloadMin;
        double transientVLimitMax;
        double transientVLimitMin;
        double transientILimitMax;
        double transientILimitMin;

        LimitVector& operator&=(const LimitVector& that)
        {
            configVMax = std::min(configVMax, that.configVMax);
            configVMin = std::max(configVMin, that.configVMin);
            configIMax = std::min(configIMax, that.configIMax);
            configIMin = std::max(configIMin, that.configIMin);
            clampVmaxMax = std::min(clampVmaxMax, that.clampVmaxMax);
            clampVmaxMin = std::max(clampVmaxMin, that.clampVmaxMin);
            clampVminMax = std::min(clampVminMax, that.clampVminMax);
            clampVminMin = std::max(clampVminMin, that.clampVminMin);
            clampImaxMax = std::min(clampImaxMax, that.clampImaxMax);
            clampImaxMin = std::max(clampImaxMin, that.clampImaxMin);
            clampIminMax = std::min(clampIminMax, that.clampIminMax);
            clampIminMin = std::max(clampIminMin, that.clampIminMin);
            forceVMax = std::min(forceVMax, that.forceVMax);
            forceVMin = std::max(forceVMin, that.forceVMin);
            forceIMax = std::min(forceIMax, that.forceIMax);
            forceIMin = std::max(forceIMin, that.forceIMin);
            forceVRangeMax = std::min(forceVRangeMax, that.forceVRangeMax);
            forceVRangeMin = std::max(forceVRangeMin, that.forceVRangeMin);
            forceIRangeMax = std::min(forceIRangeMax, that.forceIRangeMax);
            forceIRangeMin = std::max(forceIRangeMin, that.forceIRangeMin);
            measureVRangeMax = std::min(measureVRangeMax, that.measureVRangeMax);
            measureVRangeMin = std::max(measureVRangeMin, that.measureVRangeMin);
            measureIRangeMax = std::min(measureIRangeMax, that.measureIRangeMax);
            measureIRangeMin = std::max(measureIRangeMin, that.measureIRangeMin);
            compensationVCloadMax = std::min(compensationVCloadMax, that.compensationVCloadMax);
            compensationVCloadMin = std::max(compensationVCloadMin, that.compensationVCloadMin);
            transientVLimitMax = std::min(transientVLimitMax, that.transientVLimitMax);
            transientVLimitMin = std::max(transientVLimitMin, that.transientVLimitMin);
            transientILimitMax = std::min(transientILimitMax, that.transientILimitMax);
            transientILimitMin = std::max(transientILimitMin, that.transientILimitMin);
            return *this;
        }
    };

    struct TestPinStruct
    {
        const PinML& pinsA;
        const PinML& pinsB;
        const PinML& pinsAB;
        const int    expectedNumPins;

        TestPinStruct(const PinML& pinsA, const PinML& pinsB, const PinML& pinsAB, const int expectedNumPins) :
            pinsA(pinsA), pinsB(pinsB), pinsAB(pinsAB), expectedNumPins(expectedNumPins){}
    };

    struct TestPinBankStruct
    {
        const PinML& pinsBankA;
        const PinML& pinsBankB;
        const PinML& pinsBankAB;

        TestPinBankStruct(const PinML& pinsBankA, const PinML& pinsBankB, const PinML& pinsBankAB) :
            pinsBankA(pinsBankA), pinsBankB(pinsBankB), pinsBankAB(pinsBankAB){}
    };

    struct PinTypeData
    {
        const PinML& pinGroup;
        const int gangFactor;
        const double minPinCurrent;
        const double minPinVoltage;
        const double maxPinCurrent;
        const double maxPinVoltage;
        const double maxLoadCapacitance;
        const double minLoadCapacitance;
        PinTypeData(const PinML& pinGroup, const int gangFactor, double minCurrent, double minVoltage, double maxCurrent, double maxVoltage, double maxLoadCapacitance, double minLoadCapacitance)
            : pinGroup(pinGroup), gangFactor(gangFactor), minPinCurrent(minCurrent), minPinVoltage(minVoltage), maxPinCurrent(maxCurrent), maxPinVoltage(maxVoltage), maxLoadCapacitance(maxLoadCapacitance), minLoadCapacitance(minLoadCapacitance) {}
    };

    int GetBankIndex(int channelId)
    {
        //IMPORT_UT_CONTEXT();
        const bool invalidChannelId(channelId < 1);
        if (invalidChannelId) {
            //VERBOSE_CHECK(!channelIdIsNegative);
            std::cerr << __PRETTY_FUNCTION__ << ": Invalid channelId " << channelId << std::endl;
            return -1;
        }
        return (channelId - 1) / LTXC::PHX_VI100::NUM_CHANNEL_PER_BANK;
    }

    std::vector<PinML> GetPinsBanks(const PinML& pinGroup, const int gangFactor) {
        using namespace VI100_SUP_LIB;
        const unsigned numBanksPerBoard(LTXC::PHX_VI100::NUM_BANKS_PER_BOARD_32);
        // bool enabledBanks[numBanksPerBoard](true); // TODO: Use HUT TestBank opvar to open and close banks

        std::vector<PinML> bankPinsVector(numBanksPerBoard);

        SITE site = *ActiveSites.Begin();
        const int numPins(pinGroup.GetNumPins());
        const utl_IPinML ipins(UTL_GetInternalPinML(pinGroup));
        for (int i = 0; i < numPins; ++i) {
            utl_PinSRec const& pinSrec(ipins.GetFilteredPinRec(site, i));
            if (!pinSrec.Valid()) {
                std::cerr << __PRETTY_FUNCTION__ << ": Invalid utl_PinSRec of " << pinGroup[i] << std::endl;
                continue;
            }
            Core::ResourceItem const& rsrcItem = pinSrec.GetTesterBusResourceItem();
            int const channelId = VI100ConfigSupport::getRelChannelId(rsrcItem);
            int const bankIndex = GetBankIndex(channelId);
            if (bankIndex < 0 || bankIndex >= numBanksPerBoard) {
                std::cerr << __PRETTY_FUNCTION__ << ": Fail to determine bank ID of resource item " << rsrcItem << ". channelId " << channelId << std::endl;
                continue;
            }
            bankPinsVector[bankIndex] += pinGroup[i];
        }

        return bankPinsVector;
    }

    double GetDefConfigV(const PinML& pinGroup, const int gangFactor, const PinTypeData pinTypeValues)
    {
        const double configVMax (pinTypeValues.maxPinVoltage);
        const double configVMin (pinTypeValues.minPinVoltage);
        double configV (VI100_MAX_CONFIG_V);


        if (configVMax > VI100_MAX_CONFIG_V && configVMin < VI100_MIN_CONFIG_V) {
            configV = VI100_MAX_CONFIG_V;
        } else if (configVMax <= VI100_MAX_CONFIG_V && configVMin < VI100_MIN_CONFIG_V) {
            configV = configVMax;
        } else if (configVMax > VI100_MAX_CONFIG_V && configVMin >= VI100_MIN_CONFIG_V) {
            configV = configVMin;
        } else if (configVMax <= VI100_MAX_CONFIG_V && configVMin >= VI100_MIN_CONFIG_V) {
            configV = configVMax >= -configVMin ? configVMax : configVMin;
       }

        return configV;
    }

    double GetDefConfigI(const PinML& pinGroup, const int gangFactor, const PinTypeData pinTypeValues)
    {
        const double configIMax (pinTypeValues.maxPinCurrent);
        const double configIMin (pinTypeValues.minPinCurrent);
        double configI (VI100_MAX_CONFIG_I);


        if (configIMax > VI100_MAX_CONFIG_I && configIMin < VI100_MIN_CONFIG_I) {
            configI = VI100_MAX_CONFIG_I;
        } else if (configIMax <= VI100_MAX_CONFIG_I && configIMin < VI100_MIN_CONFIG_I) {
            configI = configIMax;
        } else if (configIMax > VI100_MAX_CONFIG_I && configIMin >= VI100_MIN_CONFIG_I) {
            configI = configIMin;
        } else if (configIMax <= VI100_MAX_CONFIG_I && configIMin >= VI100_MIN_CONFIG_I) {
            configI = configIMax > -configIMin ? configIMax : configIMin;
       }

       return configI * gangFactor;
    }

    double GetDefaultClampVmax(const PinML& pinGroup, const int gangFactor, const PinTypeData pinTypeValues)
    {
        const double configV  (GetDefConfigV(pinGroup, gangFactor, pinTypeValues));
        const double clampVmax(configV > 0 ? std::min(VI100_MAX_CLAMPV_MAX, configV) : VI100_MAX_CLAMPV_MAX);

        return clampVmax;
    }

    double GetDefaultClampVmin(const PinML& pinGroup, const int gangFactor, const PinTypeData pinTypeValues)
    {
        const double configV  (GetDefConfigV(pinGroup, gangFactor, pinTypeValues));
        const double clampVmin(configV < 0 ? std::max(VI100_MIN_CLAMPV_MIN, configV) : VI100_MIN_CLAMPV_MIN);

        return clampVmin;
    }

    const DefaultVector GetDefaultVector(const PinML& pinGroup, const int gangFactor, const PinTypeData pinTypeValues, const double compensationVCload)
    {
        const double configV  (GetDefConfigV(pinGroup, gangFactor, pinTypeValues));
        const double configI  (GetDefConfigI(pinGroup, gangFactor, pinTypeValues));
        const double clampVmax(configV > 0 ? std::min(VI100_DEF_CLAMPV_MAX, configV) : VI100_DEF_CLAMPV_MAX);
        const double clampVmin(configV < 0 ? std::max(VI100_DEF_CLAMPV_MIN, configV) : VI100_DEF_CLAMPV_MIN);
        return DefaultVector(
            {
            // ConfigV,                                 ConfigI,                                 ClampVmax,                                 ClampVmin,
                configV,                                 configI,                                 clampVmax,                                 clampVmin,
            // ClampImax,                               ClampImin,                               ForceIRange,                               MeasureIRange,                               CompensationVCload
                VI100_DEF_CLAMPI_MAX*gangFactor,         VI100_DEF_CLAMPI_MIN*gangFactor,         VI100_DEF_FORCE_IRANGE*gangFactor,         VI100_DEF_MEASURE_IRANGE*gangFactor,         compensationVCload
            });
    }

    const DefaultVector GetDefaultVector(const PinML& pinGroup, int gangFactor, const PinTypeData pinTypeValues)
    {
        return GetDefaultVector(pinGroup, gangFactor, pinTypeValues, VI100_DEF_COMPENSATION_VCLOAD);
    }


    double GetConfigVMax(const PinML& pinGroup, const int gangFactor, const PinTypeData pinTypeValues)
    {
        const double defConfigV (GetDefConfigV(pinGroup, gangFactor, pinTypeValues));

        double configV (defConfigV);

        if (defConfigV < 0) {
            if (-defConfigV > VI100_MAX_CONFIG_V)
                configV = VI100_MAX_CONFIG_V;
            else
                configV = -defConfigV;
        }

        return configV;
    }

    double GetConfigVMin(const PinML& pinGroup, const int gangFactor, const PinTypeData pinTypeValues)
    {
        const double defConfigV (GetDefConfigV(pinGroup, gangFactor, pinTypeValues));

        double configV (defConfigV);

        if (defConfigV > 0) {
            if (-defConfigV < VI100_MIN_CONFIG_V)
                configV = VI100_MIN_CONFIG_V;
            else
                configV = -defConfigV;
        }

        return configV;
    }

    double GetConfigIMax(const PinML& pinGroup, const int gangFactor, const PinTypeData pinTypeValues)
    {
        const double defConfigI(GetDefConfigI(pinGroup, gangFactor, pinTypeValues));

        double configI (defConfigI);

        if (defConfigI < 0) {
            if (-defConfigI > VI100_MAX_CONFIG_I * gangFactor)
                configI = VI100_MAX_CONFIG_I * gangFactor;
            else
                configI = -defConfigI;
        }

        return configI;
    }

    double GetConfigIMin(const PinML& pinGroup, const int gangFactor, const PinTypeData pinTypeValues)
    {
        const double defConfigI(GetDefConfigI(pinGroup, gangFactor, pinTypeValues));

        double configI (defConfigI);

        if (defConfigI > 0) {
            if (-defConfigI < VI100_MIN_CONFIG_I * gangFactor)
                configI = VI100_MIN_CONFIG_I * gangFactor;
            else
                configI = -defConfigI;
        }

        return configI;
    }

    double GetClampVmaxMax(const PinML& pinGroup, const int gangFactor, const PinTypeData pinTypeValues)
    {
        const double maxPinV (pinTypeValues.maxPinVoltage);

        return maxPinV > VI100_MAX_CLAMPV_MAX ? VI100_MAX_CLAMPV_MAX : maxPinV;
    }

    double GetClampVminMin(const PinML& pinGroup, const int gangFactor, const PinTypeData pinTypeValues)
    {
        const double minPinV (pinTypeValues.minPinVoltage);

        return minPinV < VI100_MIN_CLAMPV_MIN ? VI100_MIN_CLAMPV_MIN : minPinV;
    }

    double GetClampImaxMax(const PinML& pinGroup, const int gangFactor, const PinTypeData pinTypeValues)
    {
        const double defConfigI(GetDefConfigI(pinGroup, gangFactor, pinTypeValues));

        return defConfigI < 0 ? -defConfigI : defConfigI;
    }

    double GetClampIminMin(const PinML& pinGroup, const int gangFactor, const PinTypeData pinTypeValues)
    {
        const double defConfigI(GetDefConfigI(pinGroup, gangFactor, pinTypeValues));

        return defConfigI > 0 ? -defConfigI : defConfigI;
    }

    double GetForceVMax(const PinML& pinGroup, const int gangFactor, const PinTypeData pinTypeValues)
    {
        const double maxConfigV(GetConfigVMax(pinGroup, gangFactor, pinTypeValues));;
        const double maxPinV (pinTypeValues.maxPinVoltage);

        return maxConfigV > maxPinV ? maxPinV : maxConfigV;
    }

    double GetForceVMin(const PinML& pinGroup, const int gangFactor, const PinTypeData pinTypeValues)
    {
        const double minConfigV(GetConfigVMin(pinGroup, gangFactor, pinTypeValues));
        const double minPinV (pinTypeValues.minPinVoltage);

        return minConfigV < minPinV ? minPinV : minConfigV;
    }

    double GetForceIMax(const PinML& pinGroup, const int gangFactor, const PinTypeData pinTypeValues)
    {
        const double defConfigI(GetDefConfigI(pinGroup, gangFactor, pinTypeValues));
        const double maxPinI (pinTypeValues.maxPinCurrent);

        double maxForceI(defConfigI < 0 ? -defConfigI : defConfigI);

        return maxForceI > maxPinI ? maxPinI : maxForceI;
    }

    double GetForceIMin(const PinML& pinGroup, const int gangFactor, const PinTypeData pinTypeValues)
    {
        const double defConfigI(GetDefConfigI(pinGroup, gangFactor, pinTypeValues));
        const double minPinI (pinTypeValues.minPinCurrent);

         double minForceI(defConfigI > 0 ? -defConfigI : defConfigI);

        return minForceI < minPinI ? minPinI : minForceI;
    }

     double GetVCloadMax(const PinML& pinGroup, const int gangFactor, const PinTypeData pinTypeValues)
    {
        const double maxVCload (pinTypeValues.maxLoadCapacitance);

        return maxVCload > VI100_MAX_COMPENSATION_VCLOAD ? VI100_MAX_COMPENSATION_VCLOAD : maxVCload;
    }

    double GetVCloadMin(const PinML& pinGroup, const int gangFactor, const PinTypeData pinTypeValues)
    {
        const double minVCload (pinTypeValues.minLoadCapacitance);

        return minVCload < VI100_MIN_COMPENSATION_VCLOAD ? VI100_MIN_COMPENSATION_VCLOAD : minVCload;
    }

    // TODO: need to mix FindCommonLimits function
    const LimitVector GetLimitVector(const PinML& pinGroup, const int gangFactor, const PinTypeData pinTypeValues)
    {
        const double configI              (GetDefConfigI  (pinGroup, gangFactor, pinTypeValues));
        const double configVMax           (GetConfigVMax  (pinGroup, gangFactor, pinTypeValues));
        const double configVMin           (GetConfigVMin  (pinGroup, gangFactor, pinTypeValues));
        const double configIMax           (GetConfigIMax  (pinGroup, gangFactor, pinTypeValues));
        const double configIMin           (GetConfigIMin  (pinGroup, gangFactor, pinTypeValues));
        const double clampVmaxMax         (GetClampVmaxMax(pinGroup, gangFactor, pinTypeValues));
        const double clampVminMin         (GetClampVminMin(pinGroup, gangFactor, pinTypeValues));
        const double clampImaxMax         (GetClampImaxMax(pinGroup, gangFactor, pinTypeValues));
        const double clampIminMin         (GetClampIminMin(pinGroup, gangFactor, pinTypeValues));
        const double ForceVMax            (GetForceVMax   (pinGroup, gangFactor, pinTypeValues));
        const double ForceVMin            (GetForceVMin   (pinGroup, gangFactor, pinTypeValues));
        const double ForceIMax            (GetForceIMax   (pinGroup, gangFactor, pinTypeValues));
        const double ForceIMin            (GetForceIMin   (pinGroup, gangFactor, pinTypeValues));
        const double compensationVCloadMax(GetVCloadMax   (pinGroup, gangFactor, pinTypeValues));
        const double compensationVCloadMin(GetVCloadMin   (pinGroup, gangFactor, pinTypeValues));

        return LimitVector(
        {
            //ConfigVMax,                      ConfigVMin,                  ConfigIMax,                                   ConfigIMin,
                configVMax,                     configVMin,                  configIMax,                                   configIMin,
            //ClampVmaxMax,                    ClampVmaxMin,                ClampVminMax,                                 ClampVminMin,
                clampVmaxMax,                   VI100_MIN_CLAMPV_MAX,        VI100_MAX_CLAMPV_MIN,                         clampVminMin,
            //ClampImaxMax,                    ClampImaxMin,                ClampIminMax,                                 ClampIminMin,
                clampImaxMax,                   VI100_MIN_CLAMPI_MAX,        VI100_MAX_CLAMPI_MIN,                         clampIminMin,
            //ForceVMax,                       ForceVMin,                   ForceIMax,                                    ForceIMin,
                ForceVMax,                      ForceVMin,                   ForceIMax,                                    ForceIMin,
            //ForceVRangeMax,                  ForceVRangeMin,              ForceIRangeMax,                               ForceIRangeMin,
                VI100_MAX_FORCE_VRANGE,         VI100_MIN_FORCE_VRANGE,      VI100_MAX_FORCE_IRANGE*gangFactor,            VI100_MIN_FORCE_IRANGE*gangFactor,
            //MeasureVRangeMax,                MeasureVRangeMin,            MeasureIRangeMax,                             MeasureIRangeMin,
                VI100_MAX_MEASURE_VRANGE,       VI100_MIN_MEASURE_VRANGE,    VI100_MAX_MEASURE_IRANGE*gangFactor,          VI100_MIN_MEASURE_IRANGE*gangFactor,
            //CompensationVCloadMax,                                        CompensationVCloadMin,
                compensationVCloadMax,                                       compensationVCloadMin,
            //TransientVLimitmax,              TransientVLimitmin,          TransientVLimitmax,                            TransientVLimitmi
                VI100_MAX_TRANSIENT_VLIMIT,     VI100_MIN_TRANSIENT_VLIMIT,  VI100_MAX_TRANSIENT_ILIMIT*gangFactor,        VI100_MIN_TRANSIENT_ILIMIT*gangFactor
        });
    }

    void GetMostMeasureVdiffPins(const PinML& pins, unsigned mostMVD1Inputs, unsigned mostMVD2Inputs, PinML& lowerNoPins, PinML& higherNoPins)
    {
        using namespace LTXC::PHX_VI100;
        using namespace LTXC::VI100_SUP_LIB;

        lowerNoPins.Erase();
        higherNoPins.Erase();

        std::set<int> usedPgId;
        std::set<int> refUsedPgId; // case 1, pins = [1A 1B 2A 2B] -> 1A-2A, 1B-2B // case 2, pins = [1A 1B 2A] -> 1A-2A
        std::set<unsigned> countedChannel;
        std::map<unsigned, unsigned> mvd1InputCountMap;
        std::map<unsigned, unsigned> mvd2InputCountMap;

        const utl_IPinML ipins(UTL_GetInternalPinML(pins));
        for (utl_IPinMLIter pinIter = ipins.Begin(); !pinIter.End(); ++pinIter) {
            const utl_PinSRec &pinSRec = *pinIter;
            const SITE site = pinSRec.GetSite();
            const int board = pinSRec.GetBoardSlot();
            const int pgId = pinSRec.GetPgid();

            if (usedPgId.count(pgId) > 0) {
                // skip the PinM which was already processed
                continue;
            }

            usedPgId.insert(pgId);
            const Core::ResourceItem& rsrcItem = pinSRec.GetTesterBusResourceItem();
            const int gangFactor = ChannelGangMgr::GetReference().GetGangMultiplier(rsrcItem);
            const int channelId = VI100ConfigSupport::getRelChannelId(rsrcItem);
            const unsigned key  = (channelId << 16) | board;
            const int channelOffset((gangFactor < 3) ? gangFactor : 4);
            const int higherChannelId = channelId + channelOffset;

            // no cross segment.
            const int segment = (channelId - 1) / MAX_CHANNELS_PER_SEGMENT;
            if (((channelId - 1) / MAX_CHANNELS_PER_SEGMENT) != ((higherChannelId - 1) / MAX_CHANNELS_PER_SEGMENT)) {
                continue;
            }
            const unsigned mvdKey = (segment << 16) | board;

            // search in the refPins for that matches the channel NO. and is in the same site as well.
            const Core::ResourceItem& higherNoRsrcItem = VI100ConfigSupport::getChannelOffsetRsrcItem(rsrcItem, channelOffset);
            for (utl_IPinMLIter refPinIter = ipins.Begin(); !refPinIter.End(); ++refPinIter) {
                const utl_PinSRec &refPinSRec = *refPinIter;
                const int refBoard = refPinSRec.GetBoardSlot();
                const SITE refSite = refPinSRec.GetSite();
                const int refPgId = refPinSRec.GetPgid();

                if (refUsedPgId.count(refPgId) > 0) {
                    // skip the PinM which was already picked as a reference pin
                    continue;
                }

                // must be in the same site
                if (refBoard == board && refSite == site) {
                    const Core::ResourceItem& refRsrcItem = refPinSRec.GetTesterBusResourceItem();
                    if (refRsrcItem.getRsrcNum() == higherNoRsrcItem.getRsrcNum()) {
                        if (channelId%MAX_CHANNELS_PER_SEGMENT < 8) {
                            unsigned& mvd1Count = mvd1InputCountMap[mvdKey];
                            bool found = true;
                            if (countedChannel.count(key) < 1) {
                                if (mvd1Count < mostMVD1Inputs) {
                                    countedChannel.insert(key);
                                    ++mvd1Count;
                                }
                                else {
                                    found = false;
                                }
                            }
                            if (found) {
                                lowerNoPins  += pins[pinSRec.GetPinIndex()   ];
                                higherNoPins += pins[refPinSRec.GetPinIndex()];
                                refUsedPgId.insert(refPgId);
                                break;
                            }
                        }
                        else {
                            unsigned& mvd2Count = mvd2InputCountMap[mvdKey];
                            bool found = true;
                            if (countedChannel.count(key) < 1) {
                                if (mvd2Count < mostMVD2Inputs) {
                                    countedChannel.insert(key);
                                    ++mvd2Count;
                                }
                                else {
                                    found = false;
                                }
                            }
                            if (found) {
                                lowerNoPins  += pins[pinSRec.GetPinIndex()   ];
                                higherNoPins += pins[refPinSRec.GetPinIndex()];
                                refUsedPgId.insert(refPgId);
                                break;
                            }
                        }
                    }
                }
            }
        }
    }

    void GetMostMeasureVdiffPins(const PinML& pins, PinML& lowerNoPins, PinML& higherNoPins)
    {
        GetMostMeasureVdiffPins(pins, 7, 8, lowerNoPins, higherNoPins);
    }

    void GetMostMeasureVdiffPins(const PinML& pins, const int gangFactor, unsigned mostMVD1Inputs, unsigned mostMVD2Inputs, PinML& lowerNoPins, PinML& higherNoPins)
    {
        using namespace LTXC::PHX_VI100;
        using namespace LTXC::VI100_SUP_LIB;

        lowerNoPins.Erase();
        higherNoPins.Erase();

        std::set<int> usedPgId;
        std::set<int> refUsedPgId; // case 1, pins = [1A 1B 2A 2B] -> 1A-2A, 1B-2B // case 2, pins = [1A 1B 2A] -> 1A-2A
        std::set<unsigned> countedChannel;
        std::map<unsigned, unsigned> mvd1InputCountMap;
        std::map<unsigned, unsigned> mvd2InputCountMap;

        const utl_IPinML ipins(UTL_GetInternalPinML(pins));
        for (utl_IPinMLIter pinIter = ipins.Begin(); !pinIter.End(); ++pinIter) {
            const utl_PinSRec &pinSRec = *pinIter;
            const SITE site = pinSRec.GetSite();
            const int board = pinSRec.GetBoardSlot();
            const int pgId = pinSRec.GetPgid();

            if (usedPgId.count(pgId) > 0) {
                // skip the PinM which was already processed
                continue;
            }

            usedPgId.insert(pgId);
            const Core::ResourceItem& rsrcItem = pinSRec.GetTesterBusResourceItem();
            const int channelId = VI100ConfigSupport::getRelChannelId(rsrcItem);
            const unsigned key  = (channelId << 16) | board;
            const int channelOffset((gangFactor < 3) ? gangFactor : 4);
            const int higherChannelId = channelId + channelOffset;

            // no cross segment.
            const int segment = (channelId - 1) / MAX_CHANNELS_PER_SEGMENT;
            if (((channelId - 1) / MAX_CHANNELS_PER_SEGMENT) != ((higherChannelId - 1) / MAX_CHANNELS_PER_SEGMENT)) {
                continue;
            }
            const unsigned mvdKey = (segment << 16) | board;

            // search in the refPins for that matches the channel NO. and is in the same site as well.
            const Core::ResourceItem& higherNoRsrcItem = VI100ConfigSupport::getChannelOffsetRsrcItem(rsrcItem, channelOffset);
            for (utl_IPinMLIter refPinIter = ipins.Begin(); !refPinIter.End(); ++refPinIter) {
                const utl_PinSRec &refPinSRec = *refPinIter;
                const int refBoard = refPinSRec.GetBoardSlot();
                const SITE refSite = refPinSRec.GetSite();
                const int refPgId = refPinSRec.GetPgid();

                if (refUsedPgId.count(refPgId) > 0) {
                    // skip the PinM which was already picked as a reference pin
                    continue;
                }

                // must be in the same site
                if (refBoard == board && refSite == site) {
                    const Core::ResourceItem& refRsrcItem = refPinSRec.GetTesterBusResourceItem();
                    if (refRsrcItem.getRsrcNum() == higherNoRsrcItem.getRsrcNum()) {
                        if (channelId%MAX_CHANNELS_PER_SEGMENT < 8) {
                            unsigned& mvd1Count = mvd1InputCountMap[mvdKey];
                            bool found = true;
                            if (countedChannel.count(key) < 1) {
                                if (mvd1Count < mostMVD1Inputs) {
                                    countedChannel.insert(key);
                                    ++mvd1Count;
                                }
                                else {
                                    found = false;
                                }
                            }
                            if (found) {
                                lowerNoPins  += pins[pinSRec.GetPinIndex()   ];
                                higherNoPins += pins[refPinSRec.GetPinIndex()];
                                refUsedPgId.insert(refPgId);
                                break;
                            }
                        }
                        else {
                            unsigned& mvd2Count = mvd2InputCountMap[mvdKey];
                            bool found = true;
                            if (countedChannel.count(key) < 1) {
                                if (mvd2Count < mostMVD2Inputs) {
                                    countedChannel.insert(key);
                                    ++mvd2Count;
                                }
                                else {
                                    found = false;
                                }
                            }
                            if (found) {
                                lowerNoPins  += pins[pinSRec.GetPinIndex()   ];
                                higherNoPins += pins[refPinSRec.GetPinIndex()];
                                refUsedPgId.insert(refPgId);
                                break;
                            }
                        }
                    }
                }
            }
        }
    }

    void GetMostMeasureVdiffPins(const PinML& pins, const int gangFactor, PinML& lowerNoPins, PinML& higherNoPins)
    {
        GetMostMeasureVdiffPins(pins, gangFactor, 7, 8, lowerNoPins, higherNoPins);
    }

    PinML GetPinsA(const TestPinStruct& pinsAB) { return pinsAB.pinsA; }
    PinML GetPinsB(const TestPinStruct& pinsAB) { return pinsAB.pinsB; }

    bool IsEqual(const PinML& pins, const PinML& comparePins) { return pins == comparePins; }

    class SetDynamicGanging
    {
        const PinML& pinsMaster;
        const int gangFactor;
    public:
        SetDynamicGanging(const PinML& pins, const double maxV, const double maxI, const int gangFactor)
        : pinsMaster(pins), gangFactor(gangFactor)
        {
            if (gangFactor > 1)
                VI.SetConfig(pinsMaster, maxI, maxV);
        }

        ~SetDynamicGanging()
        {
            if (gangFactor > 1)
                VI.SetConfigIndependent(pinsMaster);
        }
    };

    struct PinTestFixture
    {
        const PinGroupContainer& pinGroup; // the pins in this group should be with the same gang factor
        const int                gangFactor;
        const int                expectedNumPins;   //the expected number of pins in each pingroup
        const DefaultVector      defaultVector;
        const LimitVector        limitVector;

        static const PinTestFixture NullPinTestFixture;

        PinTestFixture(const PinGroupContainer& pinGroup, const int gangFactor, const int expectedNumPins, const DefaultVector& defaultVector, const LimitVector& limitVector)
        : pinGroup(pinGroup), gangFactor(gangFactor), expectedNumPins(expectedNumPins), defaultVector(defaultVector), limitVector(limitVector)
        {
        }

        // Retrieve as many MVD pairs as possible from this PinTestFixture
        static void GetMostMeasureVdiffPins(const PinML& pins, const int gangFactor, unsigned mostMVD1Inputs, unsigned mostMVD2Inputs, PinML& lowerNoPins, PinML& higherNoPins);
        void GetMostMeasureVdiffPins(unsigned mostMVD1Inputs, unsigned mostMVD2Inputs, PinML& lowerNoPins, PinML& higherNoPins) const;
        void GetMostMeasureVdiffPinsPortA(unsigned mostMVD1Inputs, unsigned mostMVD2Inputs, PinML& lowerNoPins, PinML& higherNoPins) const;
        void GetMostMeasureVdiffPinsPortB(unsigned mostMVD1Inputs, unsigned mostMVD2Inputs, PinML& lowerNoPins, PinML& higherNoPins) const;
        static void GetMostMeasureVdiffPins(const PinML& pins, const int gangFactor, PinML& lowerNoPins, PinML& higherNoPins);
        void GetMostMeasureVdiffPins(PinML& lowerNoPins, PinML& higherNoPins) const;
        void GetMostMeasureVdiffPinsPortA(PinML& lowerNoPins, PinML& higherNoPins) const;
        void GetMostMeasureVdiffPinsPortB(PinML& lowerNoPins, PinML& higherNoPins) const;

        // Separate odd and even pins into two pin groups
        static void GetOddEvenPins(const PinML& pins, PinML& oddPins, PinML& evenPins);
    };

    const PinTestFixture PinTestFixture::NullPinTestFixture = {
      //pinGroup,                  gangFactor,                expectedNumPins,
        std::ref(PinGroupContainer::NullPinGroupContainer), 1, 0, {
      //ConfigV,                   ConfigI,                   ClampVmax,                 ClampVmin,
        VI100_DEF_CONFIG_V,         VI100_DEF_CONFIG_I,         VI100_DEF_CLAMPV_MAX,       VI100_DEF_CLAMPV_MIN,
      //ClampImax,                 ClampImin,                 ForceIRange,               MeasureIRange,     CompensationVCload
        VI100_DEF_CLAMPI_MAX,       VI100_DEF_CLAMPI_MIN,       VI100_DEF_FORCE_IRANGE,     VI100_DEF_MEASURE_IRANGE,      VI100_DEF_COMPENSATION_VCLOAD
        }, {
      //ConfigVMax,                ConfigVMin,                ConfigIMax,                ConfigIMin,
        VI100_MAX_CONFIG_V,         VI100_MIN_CONFIG_V,         VI100_MAX_CONFIG_I,         VI100_MIN_CONFIG_I,
      //ClampVmaxMax,              ClampVmaxMin,              ClampVminMax,              ClampVminMin,
        VI100_MAX_CLAMPV_MAX,       VI100_MIN_CLAMPV_MAX,       VI100_MAX_CLAMPV_MIN,       VI100_MIN_CLAMPV_MIN,
      //ClampImaxMax,              ClampImaxMin,              ClampIminMax,              ClampIminMin,
        VI100_MAX_CLAMPI_MAX,       VI100_MIN_CLAMPI_MAX,       VI100_MAX_CLAMPI_MIN,       VI100_MIN_CLAMPI_MIN,
      //ForceVMax,                 ForceVMin,                 ForceIMax,                 ForceIMin,
        VI100_MAX_FORCEV,           VI100_MIN_FORCEV,           VI100_MAX_FORCEI,           VI100_MIN_FORCEI,
      //ForceVRangeMax,            ForceVRangeMin,            ForceIRangeMax,            ForceIRangeMin,
        VI100_MAX_FORCE_VRANGE,     VI100_MIN_FORCE_VRANGE,     VI100_MAX_FORCE_IRANGE,     VI100_MIN_FORCE_IRANGE,
      //MeasureVRangeMax,          MeasureVRangeMin,          MeasureIRangeMax,          MeasureIRangeMin,
        VI100_MAX_MEASURE_VRANGE,   VI100_MIN_MEASURE_VRANGE,   VI100_MAX_MEASURE_IRANGE,   VI100_MIN_MEASURE_IRANGE,
      //CompensationVCloadMax,                                CompensationVCloadMin,
        VI100_MAX_COMPENSATION_VCLOAD,                         VI100_MIN_COMPENSATION_VCLOAD,
      //TransientVLimitmax,        TransientVLimitmin,        TransientVLimitmax,                           TransientVLimitmi
        VI100_MAX_TRANSIENT_VLIMIT, VI100_MIN_TRANSIENT_VLIMIT, VI100_MAX_TRANSIENT_ILIMIT,                    VI100_MIN_TRANSIENT_ILIMIT }
    };

    void PinTestFixture::GetMostMeasureVdiffPins(const PinML& pins, const int gangFactor, unsigned mostMVD1Inputs, unsigned mostMVD2Inputs, PinML& lowerNoPins, PinML& higherNoPins)
    {
        using namespace LTXC::PHX_VI100;
        using namespace LTXC::VI100_SUP_LIB;

        lowerNoPins.Erase();
        higherNoPins.Erase();

        std::set<int> usedPgId;
        std::set<int> refUsedPgId; // case 1, pins = [1A 1B 2A 2B] -> 1A-2A, 1B-2B // case 2, pins = [1A 1B 2A] -> 1A-2A
        std::set<unsigned> countedChannel;
        std::map<unsigned, unsigned> mvd1InputCountMap;
        std::map<unsigned, unsigned> mvd2InputCountMap;

        const utl_IPinML ipins(UTL_GetInternalPinML(pins));
        for (utl_IPinMLIter pinIter = ipins.Begin(); !pinIter.End(); ++pinIter) {
            const utl_PinSRec &pinSRec = *pinIter;
            const SITE site = pinSRec.GetSite();
            const int board = pinSRec.GetBoardSlot();
            const int pgId = pinSRec.GetPgid();

            if (usedPgId.count(pgId) > 0) {
                // skip the PinM which was already processed
                continue;
            }

            usedPgId.insert(pgId);
            const Core::ResourceItem& rsrcItem = pinSRec.GetTesterBusResourceItem();
            const int channelId = VI100ConfigSupport::getRelChannelId(rsrcItem);
            const unsigned key  = (channelId << 16) | board;
            const int channelOffset((gangFactor < 3) ? gangFactor : 4);
            const int higherChannelId = channelId + channelOffset;

            // no cross segment.
            const int segment = (channelId - 1) / MAX_CHANNELS_PER_SEGMENT;
            if (((channelId - 1) / MAX_CHANNELS_PER_SEGMENT) != ((higherChannelId - 1) / MAX_CHANNELS_PER_SEGMENT)) {
                continue;
            }
            const unsigned mvdKey = (segment << 16) | board;

            // search in the refPins for that matches the channel NO. and is in the same site as well.
            const Core::ResourceItem& higherNoRsrcItem = VI100ConfigSupport::getChannelOffsetRsrcItem(rsrcItem, channelOffset);
            for (utl_IPinMLIter refPinIter = ipins.Begin(); !refPinIter.End(); ++refPinIter) {
                const utl_PinSRec &refPinSRec = *refPinIter;
                const int refBoard = refPinSRec.GetBoardSlot();
                const SITE refSite = refPinSRec.GetSite();
                const int refPgId = refPinSRec.GetPgid();

                if (refUsedPgId.count(refPgId) > 0) {
                    // skip the PinM which was already picked as a reference pin
                    continue;
                }

                // must be in the same site
                if (refBoard == board && refSite == site) {
                    const Core::ResourceItem& refRsrcItem = refPinSRec.GetTesterBusResourceItem();
                    if (refRsrcItem.getRsrcNum() == higherNoRsrcItem.getRsrcNum()) {
                        if (channelId%MAX_CHANNELS_PER_SEGMENT < 8) {
                            unsigned& mvd1Count = mvd1InputCountMap[mvdKey];
                            bool found = true;
                            if (countedChannel.count(key) < 1) {
                                if (mvd1Count < mostMVD1Inputs) {
                                    countedChannel.insert(key);
                                    ++mvd1Count;
                                }
                                else {
                                    found = false;
                                }
                            }
                            if (found) {
                                lowerNoPins  += pins[pinSRec.GetPinIndex()   ];
                                higherNoPins += pins[refPinSRec.GetPinIndex()];
                                refUsedPgId.insert(refPgId);
                                break;
                            }
                        }
                        else {
                            unsigned& mvd2Count = mvd2InputCountMap[mvdKey];
                            bool found = true;
                            if (countedChannel.count(key) < 1) {
                                if (mvd2Count < mostMVD2Inputs) {
                                    countedChannel.insert(key);
                                    ++mvd2Count;
                                }
                                else {
                                    found = false;
                                }
                            }
                            if (found) {
                                lowerNoPins  += pins[pinSRec.GetPinIndex()   ];
                                higherNoPins += pins[refPinSRec.GetPinIndex()];
                                refUsedPgId.insert(refPgId);
                                break;
                            }
                        }
                    }
                }
            }
        }
    }

    void PinTestFixture::GetMostMeasureVdiffPins(unsigned mostMVD1Inputs, unsigned mostMVD2Inputs, PinML& lowerNoPins, PinML& higherNoPins) const
    {
        GetMostMeasureVdiffPins(pinGroup.GetAll(), gangFactor, mostMVD1Inputs, mostMVD2Inputs, lowerNoPins, higherNoPins);
    }

    void PinTestFixture::GetMostMeasureVdiffPinsPortA(unsigned mostMVD1Inputs, unsigned mostMVD2Inputs, PinML& lowerNoPins, PinML& higherNoPins) const
    {
        GetMostMeasureVdiffPins(pinGroup.GetPortA(), gangFactor, mostMVD1Inputs, mostMVD2Inputs, lowerNoPins, higherNoPins);
    }

    void PinTestFixture::GetMostMeasureVdiffPinsPortB(unsigned mostMVD1Inputs, unsigned mostMVD2Inputs, PinML& lowerNoPins, PinML& higherNoPins) const
    {
        GetMostMeasureVdiffPins(pinGroup.GetPortB(), gangFactor, mostMVD1Inputs, mostMVD2Inputs, lowerNoPins, higherNoPins);
    }

    void PinTestFixture::GetMostMeasureVdiffPins(const PinML& pins, const int gangFactor, PinML& lowerNoPins, PinML& higherNoPins)
    {
        GetMostMeasureVdiffPins(pins, gangFactor, 7, 8, lowerNoPins, higherNoPins);
    }

    void PinTestFixture::GetMostMeasureVdiffPins(PinML& lowerNoPins, PinML& higherNoPins) const
    {
        GetMostMeasureVdiffPins(pinGroup.GetAll(), gangFactor, 7, 8, lowerNoPins, higherNoPins);
    }

    void PinTestFixture::GetMostMeasureVdiffPinsPortA(PinML& lowerNoPins, PinML& higherNoPins) const
    {
        GetMostMeasureVdiffPins(pinGroup.GetPortA(), gangFactor, 7, 8, lowerNoPins, higherNoPins);
    }

    void PinTestFixture::GetMostMeasureVdiffPinsPortB(PinML& lowerNoPins, PinML& higherNoPins) const
    {
        GetMostMeasureVdiffPins(pinGroup.GetPortB(), gangFactor, 7, 8, lowerNoPins, higherNoPins);
    }

    // Separate odd and even pins into two pin groups
    void PinTestFixture::GetOddEvenPins(const PinML& pins, PinML& oddPins, PinML& evenPins)
    {
        using namespace LTXC::PHX_VI100;
        using namespace LTXC::VI100_SUP_LIB;

        oddPins.Erase();
        evenPins.Erase();

        std::set<int> usedPgId;
        const utl_IPinML ipins(UTL_GetInternalPinML(pins));
        for (utl_IPinMLIter pinIter = ipins.Begin(); !pinIter.End(); ++pinIter) {
            const utl_PinSRec &pinSRec = *pinIter;

            const int pgId = pinSRec.GetPgid();
            if (usedPgId.count(pgId) > 0) {
                // skip the PinM which was already processed
                continue;
            }
            usedPgId.insert(pgId);

            const int  channelId(VI100_SUP_LIB::VI100ConfigSupport::getRelChannelId(pinSRec.GetTesterBusResourceItem()));
            const bool odd(channelId & 0x01 != 0);
            if (odd) {
                oddPins += pins[pinSRec.GetPinIndex()];
            }
            else {
                evenPins += pins[pinSRec.GetPinIndex()];
            }
        }
    }

    //----------------------------------------------------------------------------
    const PinTestFixture MakePinTestFixture(const PinGroupContainer& pinGroup, const double configV, const double configI, const int gangFactor, const double compensationVCload)
    {
        const double configVmax (std::abs(configV));
        const double configImax (std::abs(configI));
        const double configVmin (std::max(-configVmax, VI100_MIN_CONFIG_V));
        const double configImin (-configImax);
        // const double clampVmax  (configV > 0 ? (std::min(VI100_DEF_CLAMPV_MAX, configVmax)) : (VI100_DEF_CLAMPV_MAX)             );
        // const double clampVmin  (configV < 0 ? (std::max(VI100_DEF_CLAMPV_MIN, configVmin)) : (VI100_DEF_CLAMPV_MIN)             );
        // const double clampImax  (configI > 0 ? (configImax                               ) : (VI100_DEF_CLAMPI_MAX * gangFactor));
        // const double clampImin  (configI < 0 ? (configImin                               ) : (VI100_DEF_CLAMPI_MIN * gangFactor));
        const double clampVmax  (std::min(VI100_DEF_CLAMPV_MAX, configVmax));
        const double clampVmin  (std::max(VI100_DEF_CLAMPV_MIN, configVmin));
        const double clampImax  (std::min(GetGangCurrent(VI100_DEF_CLAMPI_MAX, gangFactor), configImax));
        const double clampImin  (std::max(GetGangCurrent(VI100_DEF_CLAMPI_MIN, gangFactor), configImin));
        const double forceIRange(GetGangCurrent(VI100_DEF_FORCE_IRANGE,   gangFactor));
        const double measIRange (GetGangCurrent(VI100_DEF_MEASURE_IRANGE, gangFactor));

        return PinTestFixture({
          //pinGroup,                  gangFactor,                expectedNumPins,
            std::ref(pinGroup),        gangFactor,                pinGroup.GetAll().GetNumPins(), {
          //ConfigV,                   ConfigI,                   ClampVmax,                 ClampVmin,
            configV,                   configI,                   clampVmax,                 clampVmin,
          //ClampImax,                 ClampImin,                 ForceIRange,               MeasureIRange,     CompensationVCload
            clampImax,                 clampImin,                 forceIRange,               measIRange,        compensationVCload
            }, {
          //ConfigVMax,                ConfigVMin,                ConfigIMax,                ConfigIMin,
            VI100_MAX_CONFIG_V,         VI100_MIN_CONFIG_V,         GetGangCurrent(VI100_MAX_CONFIG_I, gangFactor), GetGangCurrent(VI100_MIN_CONFIG_I, gangFactor),
          //ClampVmaxMax,              ClampVmaxMin,              ClampVminMax,              ClampVminMin,
            configVmax,                VI100_MIN_CLAMPV_MAX,       VI100_MAX_CLAMPV_MIN,       configVmin,
          //ClampImaxMax,              ClampImaxMin,              ClampIminMax,              ClampIminMin,
            configImax,                VI100_MIN_CLAMPI_MAX,       VI100_MAX_CLAMPI_MIN,       configImin,
          //ForceVMax,                 ForceVMin,                 ForceIMax,                 ForceIMin,
            configVmax,                configVmin,                configImax,                configImin,
          //ForceVRangeMax,            ForceVRangeMin,            ForceIRangeMax,            ForceIRangeMin,
            VI100_MAX_FORCE_VRANGE,     VI100_MIN_FORCE_VRANGE,     GetGangCurrent(VI100_MAX_FORCE_IRANGE, gangFactor), GetGangCurrent(VI100_MIN_FORCE_IRANGE, gangFactor),
          //MeasureVRangeMax,          MeasureVRangeMin,          MeasureIRangeMax,          MeasureIRangeMin,
            VI100_MAX_MEASURE_VRANGE,   VI100_MIN_MEASURE_VRANGE,   GetGangCurrent(VI100_MAX_MEASURE_IRANGE, gangFactor), GetGangCurrent(VI100_MIN_MEASURE_IRANGE, gangFactor),
          //CompensationVCloadMax,                                CompensationVCloadMin,
            VI100_MAX_COMPENSATION_VCLOAD*gangFactor,              VI100_MIN_COMPENSATION_VCLOAD*gangFactor,
          //TransientVLimitmax,        TransientVLimitmin,        TransientVLimitmax,                           TransientVLimitmi
            VI100_MAX_TRANSIENT_VLIMIT, VI100_MIN_TRANSIENT_VLIMIT, VI100_MAX_TRANSIENT_ILIMIT*gangFactor,         VI100_MIN_TRANSIENT_ILIMIT*gangFactor }
        });
    }

    const PinTestFixture MakePinTestFixture(const PinGroupContainer& pinGroup, const double configV, const double configI, const int gangFactor)
    {
        return MakePinTestFixture(pinGroup, configV, configI, gangFactor, VI100_DEF_COMPENSATION_VCLOAD);
    }

    //----------------------------------------------------------------------------
    // the pin test fixture reference vector
    class PinTestFixtureReferenceVectorFactory;
    class PinTestFixtureReferenceVector
    {
        friend class PinTestFixtureReferenceVectorFactory;
    protected:
        std::vector<std::reference_wrapper<const PinTestFixture>> refVector;

        // PinTestFixtureReferenceVector(const std::vector<PinTestFixture>& pinTestFixtures, const int gangFactor)
        // {
        //     std::for_each(pinTestFixtures.begin(), pinTestFixtures.end(), [this, &gangFactor] (const PinTestFixture& v) {
        //         if (v.gangFactor == gangFactor) {
        //             refVector.push_back(std::ref(v));
        //         }
        //     });
        // }

        PinTestFixtureReferenceVector(const std::vector<std::reference_wrapper<const PinTestFixture>>& refVector)
            : refVector(refVector)
        {
        }

    public:
        PinTestFixtureReferenceVector() {}
        PinTestFixtureReferenceVector(const PinTestFixtureReferenceVector& that) : refVector(that.refVector) {}
        virtual ~PinTestFixtureReferenceVector() {}
        // const std::vector<std::reference_wrapper<const PinTestFixture>>& GetReferenceVector() const
        // {
        //     return refVector;
        // }
        const std::vector<std::reference_wrapper<const PinTestFixture>> GetReferenceVector() const
        {
            std::vector<std::reference_wrapper<const PinTestFixture>> filteredRefVector;
            for (const auto refObj : refVector) {
                if (!refObj.get().pinGroup.IsEmpty()) {
                    filteredRefVector.push_back(refObj);
                }
            }
            return filteredRefVector;
        }

        const PinTestFixture& Find(const PinGroupContainer& pinGroup) const
        {
            for (const PinTestFixture& fixture : refVector) {
                if (fixture.pinGroup.GetAll() == pinGroup.GetAll()) {
                    return fixture;
                }
            }
            return PinTestFixture::NullPinTestFixture;
        }

        const LimitVector FindCommonLimits(const PinML& pins) const
        {
            LimitVector limits = PinTestFixture::NullPinTestFixture.limitVector;
            for (const PinTestFixture& fixture : refVector) {
                if (fixture.pinGroup.GetAll().HasIntersection(pins)) {
                    limits &= fixture.limitVector;
                }
            }
            return limits;
        }
    };

    //----------------------------------------------------------------------------
    // the reference vector of pin test fixture with general dynamic ganging
    class PinTestFixtureWithDynamicGangingReferenceVector : public PinTestFixtureReferenceVector
    {
        friend class PinTestFixtureReferenceVectorFactory;
        const PinML& pinsMaster;
        PinTestFixture dynamicGangingPinTestFixture;

        PinTestFixtureWithDynamicGangingReferenceVector(const PinTestFixtureReferenceVector& original, const int gangFactor, const PinGroupContainer& pgGangableMaster, const double maxV, const double maxI)
            : PinTestFixtureReferenceVector(original), pinsMaster(pgGangableMaster.GetAll()), dynamicGangingPinTestFixture(MakePinTestFixture(pgGangableMaster, maxV, maxI, gangFactor))
        {
            if (dynamicGangingPinTestFixture.gangFactor > 1) {
                refVector.push_back(dynamicGangingPinTestFixture);
                VI.SetConfig(pinsMaster, VI_CONFIG_CONTINUOUS, maxI, maxV);
            }
        }

    public:
        virtual ~PinTestFixtureWithDynamicGangingReferenceVector()
        {
            if (dynamicGangingPinTestFixture.gangFactor > 1) {
                VI.SetConfigIndependent(pinsMaster);
            }
        }
    };

    //----------------------------------------------------------------------------
    // pin test fixture reference vector factory
    class PinTestFixtureReferenceVectorFactory
    {
    public:
        // Make a reference vector to the pin test fixtures
        static PinTestFixtureReferenceVector GetReferenceVector(const std::vector<PinTestFixture>& allPinTestFixtures)
        {
            std::vector<std::reference_wrapper<const PinTestFixture>> refVector;
            std::for_each(allPinTestFixtures.begin(), allPinTestFixtures.end(), [&refVector] (const PinTestFixture& v) {
                refVector.push_back(std::ref(v));
            });
            return PinTestFixtureReferenceVector(refVector);
        }

        // Make a reference vector to the pin test fixtures where the pins are ganged by the specific gang factor
        static PinTestFixtureReferenceVector GetReferenceVectorOfSpecificGangFactor(const std::vector<PinTestFixture>& allPinTestFixtures, const int gangFactor)
        {
            std::vector<std::reference_wrapper<const PinTestFixture>> refVector;
            std::for_each(allPinTestFixtures.begin(), allPinTestFixtures.end(), [&refVector, &gangFactor] (const PinTestFixture& v) {
                if (v.gangFactor == gangFactor) {
                    refVector.push_back(std::ref(v));
                }
            });
            return PinTestFixtureReferenceVector(refVector);
        }

        // This will make the pins in pgGangableMaster ganged as master according to maxV and maxI and then returns a new reference vector including the new test fixtures for the dynamic ganging pins.
        // After the reference vector destructed the dynamic ganging pins will be restored back to independent.
        static PinTestFixtureWithDynamicGangingReferenceVector AddDynamicGangingTestFixture(const PinTestFixtureReferenceVector& original, const int gangFactor, const PinGroupContainer& pgGangableMaster, const double maxV, const double maxI)
        {
            return PinTestFixtureWithDynamicGangingReferenceVector(original, gangFactor, pgGangableMaster, maxV, maxI);
        }

        // Make a reference vector to the pin test fixtures where the pins are ganged by the specific gang factor and conditions
        static PinTestFixtureReferenceVector GetReferenceVectorOfSpecificGangFactorAndConditions(const std::vector<PinTestFixture>& allPinTestFixtures, const int gangFactor, const std::function<bool(const PinTestFixture&)>& filter)
        {
            std::vector<std::reference_wrapper<const PinTestFixture>> refVector;
            std::for_each(allPinTestFixtures.begin(), allPinTestFixtures.end(), [&refVector, &gangFactor, &filter] (const PinTestFixture& v) {
                if (v.gangFactor == gangFactor && filter(v)) {
                    refVector.push_back(std::ref(v));
                }
            });
            return PinTestFixtureReferenceVector(refVector);
        }
    };

    //----------------------------------------------------------------------------
    // collect slave resource items of the master pins
    class GangedSlaveResource
    {
        static const int GangingChannelOfBank[LTXC::PHX_VI100::NUM_CHANNEL_PER_BANK + 1][LTXC::PHX_VI100::NUM_CHANNEL_PER_BANK];
        struct ResourceOfMaster
        {
            SITE siteIndex;
            uint32_t const pinMLIndex;
            Core::ResourceItem const& masterRsrcItem;
            Core::SitelessHwResource slaveRsrc;
            ResourceOfMaster(SITE siteNo, uint32_t pinNo, Core::ResourceItem const& master)
                : siteIndex(siteNo), pinMLIndex(pinNo), masterRsrcItem(master)
            {
            }
        };

        // a map that maps from site index to all resource items of this site
        std::map<SITE, Core::SitelessHwResource> siteRsrcMap;
        // a list keeps resource of each master
        std::list<ResourceOfMaster> rsrcOfMasterList;
    public:
        GangedSlaveResource(PinML const& pinsMaster)
        {
            using namespace VI100_SUP_LIB;
            utl_IPinML const pins(UTL_GetInternalPinML(pinsMaster));
            uint32_t const numPins(pinsMaster.GetNumPins());

            // get the slave resource items of the each master pin based on each site
            const Sites savedSites(ActiveSites);
            for (SiteIter siteIter = savedSites.Begin(); !siteIter.End(); ++siteIter) {
                SITE siteNo = siteIter.GetValue();

                // new item for map
                siteRsrcMap.emplace(std::piecewise_construct, std::forward_as_tuple(siteNo), std::make_tuple());
                SitelessHwResource& siteRsrcSlave(siteRsrcMap[siteNo]);

                for (uint32_t pinNo = 0; pinNo < numPins; pinNo++) {
                    utl_PinSRec const& pinSrec(pins.GetFilteredPinRec(siteNo, pinNo));
                    if (!pinSrec.Valid()) {
                        continue;
                    }

                    // new item for list
                    Core::ResourceItem const& masterRsrcItem(pinSrec.GetTesterBusResourceItem());
                    rsrcOfMasterList.emplace_back(siteNo, pinNo, masterRsrcItem);
                    SitelessHwResource& rsrcSlave(rsrcOfMasterList.back().slaveRsrc);

                    const int& channelId(VI100ConfigSupport::getRelChannelId(masterRsrcItem));
                    const int gangFactor(ChannelGangMgr::GetReference().GetGangMultiplier(masterRsrcItem));
                    for (int chIndex = 1; chIndex < gangFactor; ++chIndex) {
                        const int slaveIdOffset = -1 + GangingChannelOfBank[gangFactor][chIndex];
                        Core::ResourceItem const& slaveRsrcItem(VI100ConfigSupport::getChannelOffsetRsrcItem(masterRsrcItem, slaveIdOffset));
                        siteRsrcSlave |= slaveRsrcItem;
                        rsrcSlave |= slaveRsrcItem;
                    }
                }
            }
        }

        GangedSlaveResource(PinML const& pinsMaster, int const& gangFactor)
        {
            using namespace VI100_SUP_LIB;
            if (gangFactor < 2) {
                return;
            }

            utl_IPinML const pins(UTL_GetInternalPinML(pinsMaster));
            uint32_t const numPins(pinsMaster.GetNumPins());

            // get the slave resource items of each master pin based on each site
            const Sites savedSites(ActiveSites);
            for (SiteIter siteIter = savedSites.Begin(); !siteIter.End(); ++siteIter) {
                SITE siteNo = siteIter.GetValue();

                // new item for map
                siteRsrcMap.emplace(std::piecewise_construct, std::forward_as_tuple(siteNo), std::make_tuple());
                SitelessHwResource& siteRsrcSlave(siteRsrcMap[siteNo]);

                for (uint32_t pinNo = 0; pinNo < numPins; pinNo++) {
                    utl_PinSRec const& pinSrec(pins.GetFilteredPinRec(siteNo, pinNo));
                    if (!pinSrec.Valid()) {
                        continue;
                    }

                    // new item for list
                    Core::ResourceItem const& masterRsrcItem(pinSrec.GetTesterBusResourceItem());
                    rsrcOfMasterList.emplace_back(siteNo, pinNo, masterRsrcItem);
                    SitelessHwResource& rsrcSlave(rsrcOfMasterList.back().slaveRsrc);

                    int const& channelId(VI100ConfigSupport::getRelChannelId(masterRsrcItem));
                    for (int chIndex = 1; chIndex < gangFactor; ++chIndex) {
                        const int slaveIdOffset = -1 + GangingChannelOfBank[gangFactor][chIndex];
                        Core::ResourceItem const& slaveRsrcItem(VI100ConfigSupport::getChannelOffsetRsrcItem(masterRsrcItem, slaveIdOffset));
                        siteRsrcSlave |= slaveRsrcItem;
                        rsrcSlave |= slaveRsrcItem;
                    }
                }
            }
        }

        // bool HasSite(SITE siteNo) const
        // {
        //     return siteRsrcMap.end() != siteRsrcMap.find(siteNo);
        // }
        //
        // Core::SitelessHwResource const& operator[](SITE siteNo) const
        // {
        //     return siteRsrcMap.at(siteNo);
        // }

        void ForEach(std::function<void(SITE, Core::SitelessHwResource const&)> const& callback) const
        {
            for (auto it : siteRsrcMap) {
                if (!it.second.empty()) {
                    callback(it.first, it.second);
                }
            }
        }

        void ForEachMaster(std::function<void(SITE, uint32_t, Core::ResourceItem const&, Core::SitelessHwResource const&)> const& callback) const
        {
            for (auto rsrcOfMaster : rsrcOfMasterList) {
                if (!rsrcOfMaster.slaveRsrc.empty()) {
                    callback(rsrcOfMaster.siteIndex, rsrcOfMaster.pinMLIndex, rsrcOfMaster.masterRsrcItem, rsrcOfMaster.slaveRsrc);
                }
            }
        }
    };
    const int GangedSlaveResource::GangingChannelOfBank[LTXC::PHX_VI100::NUM_CHANNEL_PER_BANK + 1][LTXC::PHX_VI100::NUM_CHANNEL_PER_BANK] = {
        {},            // dummy
        { 1, },        // gang by 1, non-gang
        { 1, 2, },     // gang by 2
        { 1, 2, 4, },  // gang by 3
        { 1, 2, 3, 4 } // gang by 4
    };

    typedef GangedSlaveResource StaticGangedSlaveResource;
    typedef GangedSlaveResource DynamicGangedSlaveResource;

    //----------------------------------------------------------------------------
    // Get gang multiplier of each pin in the list
    IntM1D GetGangMultiplier(PinML pinML)
    {
        const uint32_t numPins(pinML.GetNumPins());
        unsigned multiplierBits(0); // to record each gang multipliers in the pin list
        IntM1D gangMultiplierM1D(numPins, 0);
        utl_IPinML ipins = UTL_GetInternalPinML(pinML);
        const Sites savedSites(ActiveSites);
        for (SiteIter siteIter = savedSites.Begin(); !siteIter.End(); ++siteIter)
        {
            SITE siteNo(siteIter.GetValue());
            for (uint32_t pinNo = 0; pinNo < numPins; pinNo++)
            {
                const utl_PinSRec& pinSrec = ipins.GetFilteredPinRec(siteNo, pinNo);
                if (pinSrec.Valid())
                {
                    const int gangMultiplier(LTXC::VI100_SUP_LIB::ChannelGangMgr::GetReference().GetGangMultiplier(pinSrec.GetTesterBusResourceItem()));
                    gangMultiplierM1D[siteNo][pinNo] = gangMultiplier;
                    multiplierBits |= (1 << gangMultiplier);
                }
            }
        }
        // check if all pins have the same gang multiplier
        const unsigned scalarMultiplierBits(multiplierBits & (static_cast<bool>(multiplierBits & (multiplierBits - 1)) - 1));
        if (scalarMultiplierBits) {
            // a scalar UnsignedM1D instance
            const unsigned scalarGangMultiplier(std::bit_width(scalarMultiplierBits) - 1);
            return IntM1D(numPins, static_cast<int>(scalarGangMultiplier));
        }
        else {
            // non-scalar
           return gangMultiplierM1D;
        }
    }

    bool IsScalar (const BasicVar& rV) { return rV.GetDataConfig() == SV_SCALAR_S; }

    //----------------------------------------------------------------------------
    class RestoreExtendedValidation
    {
    public:
        RestoreExtendedValidation() {mode = UTL_DRIVER_MANAGER::IsExtendedValidation(); }
        ~RestoreExtendedValidation() { setExtendedValidation(mode); }

    private:
        bool mode;
    };

    //----------------------------------------------------------------------------
    class SiteSetRestore
    {
    public:
        SiteSetRestore(Sites site)
        {
        SavedSites = ActiveSites;
        RunTime.SetActiveSites(site);
        VERBOSE_TEXT(std::cout << "SiteSetRestore " << site << std::endl);
        }

        ~SiteSetRestore()
        {
        RunTime.SetActiveSites(SavedSites);
        VERBOSE_TEXT(std::cout << "~SiteSetRestore " << SavedSites << std::endl);
        }

    private:
        Sites SavedSites;
    };

    UnsignedM1D regRead(PinML pinML, uint32_t regNo, uint32_t mask, uint32_t offset)
    {
        IMPORT_UT_CONTEXT();
        utl_IPinML pins = UTL_GetInternalPinML(pinML);
        Register &reg = TesterBusIf().getThreadInfo().getHWContext().getRegister();

        uint32_t numPins = pinML.GetNumPins();
        UnsignedM1D value(numPins, 0xDEADBEEF);

        const Sites savedSites(ActiveSites);
        for (SiteIter siteIter = savedSites.Begin(); !siteIter.End(); ++siteIter)
        {
            SITE siteNo = siteIter.GetValue();

            for (uint32_t pinNo = 0; pinNo < numPins; pinNo++)
            {
                const utl_PinSRec& pinSrec = pins.GetFilteredPinRec(siteNo, pinNo);

                if (pinSrec.Valid())
                {
                    reg.setResource(pinSrec.GetTesterBusResourceItem());
                    value[siteNo][pinNo] = (reg.read(regNo) & mask) >> offset;
                } else VERBOSE_CHECK(pinSrec.Valid());

            }
        }
        return value;
    }

    //----------------------------------------------------------------------------
    struct RegisterFieldTest
    {
        uint32_t mask;
        uint32_t offset;
        uint32_t expectedValue;
    };

    //----------------------------------------------------------------------------
    struct RegisterFieldTestM1D
    {
        uint32_t    mask;
        uint32_t    offset;
        UnsignedM1D expectedValueM1D;
    };

    //----------------------------------------------------------------------------
    // check multiple fields values in the same register of each pin. This overload is to avoid reading the same register multiple times when more than one field is going to be tested.
    bool checkRegister(const PinML& pinML, const char* regName, uint32_t regNo, const std::vector<RegisterFieldTest>& fieldExpectedVector)
    {
        bool           pass(true);
        const uint32_t numPins(pinML.GetNumPins());
        if (numPins < 1) {
            return pass;
        }
        const uint32_t maxRecords(verboseCount());
        const uint32_t verboseLvl(verboseLevel());
        uint32_t       displayRecords(0);

        // tuple <pin name, siteNo, rsrcName, actual value>
        std::vector<std::tuple<std::string, SITE, std::string, uint32_t>> rsrcNameAndRegValues;
        size_t   pinColumnWidth(10);
        size_t   resourceColumnWidth(10);
        size_t   registerColumnWidth(std::max((size_t)10, (size_t)strlen(regName)));
        uint32_t expectedRegValue(0);
        uint32_t testFieldMask   (0);

        Register& reg(TesterBusIf().getThreadInfo().getHWContext().getRegister());
        utl_IPinML pins = UTL_GetInternalPinML(pinML);

        // combine the expected values of every fields and the total mask of the test fields.
        for (const auto& field : fieldExpectedVector) {
            expectedRegValue |= (field.expectedValue << field.offset);
            testFieldMask |= field.mask;
        }

        // for each resource item, get the name and register value, and then test the value against the expected one.
        // the results are collected and the appropriate column width for resource name is determined.
        const Sites savedSites(ActiveSites);
        for (SiteIter siteIter = savedSites.Begin(); !siteIter.End(); ++siteIter) {
            SITE siteNo = siteIter.GetValue();

            for (uint32_t pinNo = 0; (pinNo < numPins); pinNo++) {
                const utl_PinSRec& pinSrec = pins.GetFilteredPinRec(siteNo, pinNo);
                if (!pinSrec.Valid()) {
                    continue;
                }

                reg.setResource(pinSrec.GetTesterBusResourceItem());
                uint32_t const actualRegValue = reg.read(regNo);
                rsrcNameAndRegValues.push_back(std::make_tuple(std::string(pinSrec.GetPinName()), siteNo, std::string(pinSrec.GetResourceName()), actualRegValue));
                pinColumnWidth = std::max(pinColumnWidth, std::get<0>(rsrcNameAndRegValues.back()).length());
                resourceColumnWidth = std::max(resourceColumnWidth, std::get<2>(rsrcNameAndRegValues.back()).length());
                pass &= (expectedRegValue == (actualRegValue & testFieldMask));
            }
        }

        // only print the results when either any of them didn't pass the test or the verbose level is greater than 4
        if (pass && verboseLevel() < 5)
            return pass;

        // print the test result of each tested field for each resource item
        const char* passFail[] = { "*F*", " P " };
        dprintf("Check register:\n");
        dprintf("    %-*s%5s %-*s %-*s  %10s %6s %10s %10s %5s\n", pinColumnWidth, "pin", "site", resourceColumnWidth, "resource", registerColumnWidth, "register", "mask", "shift", "actual", "expected", "P/F");
        dprintf("    %-*s%5s %-*s %-*s  %10s %6s %10s %10s %5s\n", pinColumnWidth, "---", "----", resourceColumnWidth, "--------", registerColumnWidth, "--------", "----", "-----", "------", "--------", "---");

        for (auto rsrcNameAndRegValue : rsrcNameAndRegValues) {
            std::string const& pinName         (std::get<0>(rsrcNameAndRegValue));
            uint32_t    const& siteNo          (std::get<1>(rsrcNameAndRegValue));
            std::string const& rsrcName        (std::get<2>(rsrcNameAndRegValue));
            uint32_t    const& regValue        (std::get<3>(rsrcNameAndRegValue));
            for (const auto& field : fieldExpectedVector) {
                uint32_t const actualValue  ((regValue & field.mask) >> field.offset);
                bool     const result       (field.expectedValue == actualValue     );
                dprintf("    %-*s%5d %-*s %-*s  0x%08x %6d 0x%08x 0x%08x %5s\n",
                    pinColumnWidth     , pinName.c_str(),
                    siteNo,
                    resourceColumnWidth, rsrcName.c_str(),
                    registerColumnWidth, regName,
                    field.mask,
                    field.offset, actualValue, field.expectedValue, passFail[result]);
                ++displayRecords;
                if (displayRecords >= maxRecords) {
                    break;
                }
            }
            if (displayRecords >= maxRecords) {
                break;
            }
        }
        dprintf("\n");

        return pass;
    }

    //----------------------------------------------------------------------------
    // check multiple fields values in the same register of each pin. This overload is to avoid reading the same register multiple times when more than one field is going to be tested.
    bool checkRegister(const PinML& pinML, const char* regName, uint32_t regNo, const std::vector<RegisterFieldTestM1D>& fieldExpectedM1DVector)
    {
        bool           pass(true);
        const uint32_t numPins(pinML.GetNumPins());
        if (numPins < 1) {
            return pass;
        }
        const uint32_t maxRecords(verboseCount());
        const uint32_t verboseLvl(verboseLevel());
        uint32_t       displayRecords(0);

        // tuple <pin name, siteNo, rsrcName, actual value, expected value>
        std::vector<std::tuple<std::string, SITE, std::string, uint32_t, uint32_t>> rsrcNameAndRegValues;
        size_t   pinColumnWidth(10);
        size_t   resourceColumnWidth(10);
        size_t   registerColumnWidth(std::max((size_t)10, (size_t)strlen(regName)));
        uint32_t testFieldMask   (0);

        Register& reg(TesterBusIf().getThreadInfo().getHWContext().getRegister());
        utl_IPinML pins = UTL_GetInternalPinML(pinML);

        // combine the expected values of every fields and the total mask of the test fields.
        for (const auto& field : fieldExpectedM1DVector) {
            testFieldMask |= field.mask;
        }

        // for each resource item, get the name and register value, and then test the value against the expected one.
        // the results are collected and the appropriate column width for resource name is determined.
        const Sites savedSites(ActiveSites);
        for (SiteIter siteIter = savedSites.Begin(); !siteIter.End(); ++siteIter) {
            SITE siteNo = siteIter.GetValue();

            for (uint32_t pinNo = 0; (pinNo < numPins); pinNo++) {
                const utl_PinSRec& pinSrec = pins.GetFilteredPinRec(siteNo, pinNo);
                if (!pinSrec.Valid()) {
                    continue;
                }

                uint32_t expectedRegValue(0);
                for (const auto& field : fieldExpectedM1DVector) {
                    expectedRegValue |= (field.expectedValueM1D[siteNo][pinNo] << field.offset);
                }

                reg.setResource(pinSrec.GetTesterBusResourceItem());
                uint32_t const actualRegValue = reg.read(regNo);
                rsrcNameAndRegValues.push_back(std::make_tuple(std::string(pinSrec.GetPinName()), siteNo, std::string(pinSrec.GetResourceName()), actualRegValue, expectedRegValue));
                pinColumnWidth = std::max(pinColumnWidth, std::get<0>(rsrcNameAndRegValues.back()).length());
                resourceColumnWidth = std::max(resourceColumnWidth, std::get<2>(rsrcNameAndRegValues.back()).length());
                pass &= (expectedRegValue == (actualRegValue & testFieldMask));
            }
        }

        // only print the results when either any of them didn't pass the test or the verbose level is greater than 4
        if (pass && verboseLvl < 5)
            return pass;

        // print the test result of each tested field for each resource item
        const char* passFail[] = { "*F*", " P " };
        dprintf("Check register:\n");
        dprintf("    %-*s%5s %-*s %-*s  %10s %6s %10s %10s %5s\n", pinColumnWidth, "pin", "site", resourceColumnWidth, "resource", registerColumnWidth, "register", "mask", "shift", "actual", "expected", "P/F");
        dprintf("    %-*s%5s %-*s %-*s  %10s %6s %10s %10s %5s\n", pinColumnWidth, "---", "----", resourceColumnWidth, "--------", registerColumnWidth, "--------", "----", "-----", "------", "--------", "---");

        for (auto rsrcNameAndRegValue : rsrcNameAndRegValues) {
            std::string const& pinName         (std::get<0>(rsrcNameAndRegValue));
            uint32_t    const& siteNo          (std::get<1>(rsrcNameAndRegValue));
            std::string const& rsrcName        (std::get<2>(rsrcNameAndRegValue));
            uint32_t    const& regValue        (std::get<3>(rsrcNameAndRegValue));
            uint32_t    const& expectedRegValue(std::get<4>(rsrcNameAndRegValue));
            for (const auto& field : fieldExpectedM1DVector) {
                uint32_t const actualValue  ((regValue         & field.mask) >> field.offset);
                uint32_t const expectedValue((expectedRegValue & field.mask) >> field.offset);
                bool     const result       (expectedValue == actualValue                );
                dprintf("    %-*s%5d %-*s %-*s  0x%08x %6d 0x%08x 0x%08x %5s\n",
                    pinColumnWidth     , pinName.c_str(),
                    siteNo,
                    resourceColumnWidth, rsrcName.c_str(),
                    registerColumnWidth, regName,
                    field.mask,
                    field.offset, actualValue, expectedValue, passFail[result]);
                ++displayRecords;
                if (displayRecords >= maxRecords) {
                    break;
                }
            }
            if (displayRecords >= maxRecords) {
                break;
            }
        }
        dprintf("\n");

        return pass;
    }

    //----------------------------------------------------------------------------
    // check multiple fields values in the same register of each resource item. This overload is to avoid reading the same register multiple times
    // when more than one fields are going to be tested.
    bool checkRegister(unsigned int slot, unsigned int segment, const char* regName, uint32_t regAddr, std::vector<RegisterFieldTest> const& fieldExpectedVector)
    {
        IMPORT_UT_CONTEXT(); // This allows us to use CHECK macros

        bool           pass(true);
        const uint32_t maxRecords(verboseCount());
        const uint32_t verboseLvl(verboseLevel());
        uint32_t       displayRecords(0);

        // tuple <slot, segment, actual value>
        std::vector<std::tuple<unsigned int, unsigned int, uint32_t>> rsrcNameAndRegValues;
        size_t   slotColumnWidth    (10);
        size_t   segmentColumnWidth (10);
        size_t   registerColumnWidth(std::max((size_t)10, (size_t)strlen(regName)));
        uint32_t expectedRegValue   (0);
        uint32_t testFieldMask      (0);

        Core::Instrument*  instr (Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
        Core::RegisterBus& regBus(instr->getRegisterBusByIndex(segment));
        Core::Register&    reg   (Core::TesterBusIf().getThreadInfo().getHWContext().getRegister());

        // combine the expected values of every fields and the total mask of the test fields.
        for (const auto& field : fieldExpectedVector) {
            expectedRegValue |= (field.expectedValue << field.offset);
            testFieldMask |= field.mask;
        }

        // Test the value against the expected one.
        reg.setRegisterBus(regBus);
        uint32_t const actualRegValue = reg.read(regAddr);
        pass = (expectedRegValue == (actualRegValue & testFieldMask));

        // only print the results when either anye of them didn't pass the test or the verbose level is greater than 4
        if (pass && verboseLevel() < 5)
            return pass;

        // print the test result of each tested field for each resource item
        const char* passFail[] = { "*F*", " P " };
        dprintf("Check register:\n");
        dprintf("    %-*s %-*s %-*s  %10s %6s %10s %10s %5s\n", slotColumnWidth, "slot", segmentColumnWidth, "segment", registerColumnWidth, "register", "mask", "shift", "actual", "not be  ", "P/F");
        dprintf("    %-*s %-*s %-*s  %10s %6s %10s %10s %5s\n", slotColumnWidth, "----", segmentColumnWidth, "-------", registerColumnWidth, "--------", "----", "-----", "------", "--------", "---");
        for (const auto& field : fieldExpectedVector) {
            uint32_t const actualValue  ((actualRegValue & field.mask) >> field.offset);
            bool     const result       (field.expectedValue == actualValue     );
            dprintf("    %-*d %-*d %-*s  0x%08x %6d 0x%08x 0x%08x %5s\n",
                slotColumnWidth    , slot,
                segmentColumnWidth , segment,
                registerColumnWidth, regName,
                field.mask,
                field.offset, actualValue, field.expectedValue, passFail[result]);
            ++displayRecords;
            if (displayRecords >= maxRecords) {
                break;
            }
        }
        dprintf("\n");

        return pass;
    }

    //----------------------------------------------------------------------------
    // check multiple fields in the same register of each pin that their actual values are not equal to the given values.
    // This overload is to avoid reading the same register multiple times when more than one fields are going to be tested.
    bool checkRegisterNotEqual(const PinML& pinML, const char* regName, uint32_t regNo, const std::vector<RegisterFieldTest>& fieldExpectedVector)
    {
        bool           pass(true);
        const uint32_t numPins(pinML.GetNumPins());
        if (numPins < 1) {
            return pass;
        }
        const uint32_t maxRecords(verboseCount());
        const uint32_t verboseLvl(verboseLevel());
        uint32_t       displayRecords(0);

        // tuple <pin name, siteNo, rsrcName, actual value>
        std::vector<std::tuple<std::string, SITE, std::string, uint32_t>> rsrcNameAndRegValues;
        size_t   pinColumnWidth(10);
        size_t   resourceColumnWidth(10);
        size_t   registerColumnWidth(std::max((size_t)10, (size_t)strlen(regName)));
        uint32_t expectedRegValue(0);
        uint32_t testFieldMask   (0);

        Register& reg(TesterBusIf().getThreadInfo().getHWContext().getRegister());
        utl_IPinML pins = UTL_GetInternalPinML(pinML);

        // combine the expected values of every fields and the total mask of the test fields.
        for (const auto& field : fieldExpectedVector) {
            expectedRegValue |= (field.expectedValue << field.offset);
            testFieldMask |= field.mask;
        }

        // for each resource item, get the name and register value, and then test the value against the expected one.
        // the results are collected and the appropriate column width for resource name is determined.
        const Sites savedSites(ActiveSites);
        for (SiteIter siteIter = savedSites.Begin(); !siteIter.End(); ++siteIter) {
            SITE siteNo = siteIter.GetValue();

            for (uint32_t pinNo = 0; (pinNo < numPins); pinNo++) {
                const utl_PinSRec& pinSrec = pins.GetFilteredPinRec(siteNo, pinNo);
                if (!pinSrec.Valid()) {
                    continue;
                }

                reg.setResource(pinSrec.GetTesterBusResourceItem());
                uint32_t const actualRegValue = reg.read(regNo);
                rsrcNameAndRegValues.push_back(std::make_tuple(std::string(pinSrec.GetPinName()), siteNo, std::string(pinSrec.GetResourceName()), actualRegValue));
                pinColumnWidth = std::max(pinColumnWidth, std::get<0>(rsrcNameAndRegValues.back()).length());
                resourceColumnWidth = std::max(resourceColumnWidth, std::get<2>(rsrcNameAndRegValues.back()).length());
                pass &= (expectedRegValue != (actualRegValue & testFieldMask));
            }
        }

        // only print the results when either any of them didn't pass the test or the verbose level is greater than 4
        if (pass && verboseLevel() < 5)
            return pass;

        // print the test result of each tested field for each resource item
        const char* passFail[] = { "*F*", " P " };
        dprintf("Check register:\n");
        dprintf("    %-*s%5s %-*s %-*s  %10s %6s %10s %10s %5s\n", pinColumnWidth, "pin", "site", resourceColumnWidth, "resource", registerColumnWidth, "register", "mask", "shift", "actual", "not be  ", "P/F");
        dprintf("    %-*s%5s %-*s %-*s  %10s %6s %10s %10s %5s\n", pinColumnWidth, "---", "----", resourceColumnWidth, "--------", registerColumnWidth, "--------", "----", "-----", "------", "--------", "---");

        for (auto rsrcNameAndRegValue : rsrcNameAndRegValues) {
            std::string const& pinName         (std::get<0>(rsrcNameAndRegValue));
            uint32_t    const& siteNo          (std::get<1>(rsrcNameAndRegValue));
            std::string const& rsrcName        (std::get<2>(rsrcNameAndRegValue));
            uint32_t    const& regValue        (std::get<3>(rsrcNameAndRegValue));
            for (const auto& field : fieldExpectedVector) {
                uint32_t const actualValue  ((regValue & field.mask) >> field.offset);
                bool     const result       (field.expectedValue != actualValue     );
                dprintf("    %-*s%5d %-*s %-*s  0x%08x %6d 0x%08x 0x%08x %5s\n",
                    pinColumnWidth     , pinName.c_str(),
                    siteNo,
                    resourceColumnWidth, rsrcName.c_str(),
                    registerColumnWidth, regName,
                    field.mask,
                    field.offset, actualValue, field.expectedValue, passFail[result]);
                ++displayRecords;
                if (displayRecords >= maxRecords) {
                    break;
                }
            }
            if (displayRecords >= maxRecords) {
                break;
            }
        }
        dprintf("\n");

        return pass;
    }

    //----------------------------------------------------------------------------
    // check multiple fields in the same register of each pin that their actual values are not equal to the given values.
    // This overload is to avoid reading the same register multiple times when more than one fields are going to be tested.
    bool checkRegisterNotEqual(const PinML& pinML, const char* regName, uint32_t regNo, const std::vector<RegisterFieldTestM1D>& fieldExpectedM1DVector)
    {
        bool           pass(true);
        const uint32_t numPins(pinML.GetNumPins());
        if (numPins < 1) {
            return pass;
        }
        const uint32_t maxRecords(verboseCount());
        const uint32_t verboseLvl(verboseLevel());
        uint32_t       displayRecords(0);

        // tuple <pin name, siteNo, rsrcName, actual value, expected value>
        std::vector<std::tuple<std::string, SITE, std::string, uint32_t, uint32_t>> rsrcNameAndRegValues;
        size_t   pinColumnWidth(10);
        size_t   resourceColumnWidth(10);
        size_t   registerColumnWidth(std::max((size_t)10, (size_t)strlen(regName)));
        uint32_t testFieldMask   (0);

        Register& reg(TesterBusIf().getThreadInfo().getHWContext().getRegister());
        utl_IPinML pins = UTL_GetInternalPinML(pinML);

        // combine the expected values of every fields and the total mask of the test fields.
        for (const auto& field : fieldExpectedM1DVector) {
            testFieldMask |= field.mask;
        }

        // for each resource item, get the name and register value, and then test the value against the expected one.
        // the results are collected and the appropriate column width for resource name is determined.
        const Sites savedSites(ActiveSites);
        for (SiteIter siteIter = savedSites.Begin(); !siteIter.End(); ++siteIter) {
            SITE siteNo = siteIter.GetValue();

            for (uint32_t pinNo = 0; (pinNo < numPins); pinNo++) {
                const utl_PinSRec& pinSrec = pins.GetFilteredPinRec(siteNo, pinNo);
                if (!pinSrec.Valid()) {
                    continue;
                }

                uint32_t expectedRegValue(0);
                for (const auto& field : fieldExpectedM1DVector) {
                    expectedRegValue |= (field.expectedValueM1D[siteNo][pinNo] << field.offset);
                }

                reg.setResource(pinSrec.GetTesterBusResourceItem());
                uint32_t const actualRegValue = reg.read(regNo);
                rsrcNameAndRegValues.push_back(std::make_tuple(std::string(pinSrec.GetPinName()), siteNo, std::string(pinSrec.GetResourceName()), actualRegValue, expectedRegValue));
                pinColumnWidth = std::max(pinColumnWidth, std::get<0>(rsrcNameAndRegValues.back()).length());
                resourceColumnWidth = std::max(resourceColumnWidth, std::get<2>(rsrcNameAndRegValues.back()).length());
                pass &= (expectedRegValue != (actualRegValue & testFieldMask));
            }
        }

        // only print the results when either any of them didn't pass the test or the verbose level is greater than 4
        if (pass && verboseLvl < 5)
            return pass;

        // print the test result of each tested field for each resource item
        const char* passFail[] = { "*F*", " P " };
        dprintf("Check register:\n");
        dprintf("    %-*s%5s %-*s %-*s  %10s %6s %10s %10s %5s\n", pinColumnWidth, "pin", "site", resourceColumnWidth, "resource", registerColumnWidth, "register", "mask", "shift", "actual", "not be  ", "P/F");
        dprintf("    %-*s%5s %-*s %-*s  %10s %6s %10s %10s %5s\n", pinColumnWidth, "---", "----", resourceColumnWidth, "--------", registerColumnWidth, "--------", "----", "-----", "------", "--------", "---");

        for (auto rsrcNameAndRegValue : rsrcNameAndRegValues) {
            std::string const& pinName         (std::get<0>(rsrcNameAndRegValue));
            uint32_t    const& siteNo          (std::get<1>(rsrcNameAndRegValue));
            std::string const& rsrcName        (std::get<2>(rsrcNameAndRegValue));
            uint32_t    const& regValue        (std::get<3>(rsrcNameAndRegValue));
            uint32_t    const& expectedRegValue(std::get<4>(rsrcNameAndRegValue));
            for (const auto& field : fieldExpectedM1DVector) {
                uint32_t const actualValue  ((regValue         & field.mask) >> field.offset);
                uint32_t const expectedValue((expectedRegValue & field.mask) >> field.offset);
                bool     const result       (expectedValue != actualValue                );
                dprintf("    %-*s%5d %-*s %-*s  0x%08x %6d 0x%08x 0x%08x %5s\n",
                    pinColumnWidth     , pinName.c_str(),
                    siteNo,
                    resourceColumnWidth, rsrcName.c_str(),
                    registerColumnWidth, regName,
                    field.mask,
                    field.offset, actualValue, expectedValue, passFail[result]);
                ++displayRecords;
                if (displayRecords >= maxRecords) {
                    break;
                }
            }
            if (displayRecords >= maxRecords) {
                break;
            }
        }
        dprintf("\n");

        return pass;
    }

    //----------------------------------------------------------------------------
    // check multiple fields values in the same register of each resource item.
    // This overload is to avoid reading the same register multiple times when more than one fields are going to be tested.
    bool checkRsrcRegister(SitelessHwResource const& resource, const char* regName, uint32_t regNo, std::vector<RegisterFieldTest> const& fieldExpecteds)
    {

        IMPORT_UT_CONTEXT(); // This allows us to use CHECK macros

        bool                     pass(true);
        size_t const             numItems(resource.getNumResourceItems());
        if (numItems < 1) {
            return pass;
        }
        const uint32_t maxRecords(verboseCount());
        const uint32_t verboseLvl(verboseLevel());
        uint32_t       displayRecords(0);

        std::vector<std::tuple<std::string, uint32_t>> rsrcNameAndRegValues;
        size_t    resourceColumnWidth(10);
        size_t    registerColumnWidth(std::max((size_t)10, (size_t)strlen(regName)));
        Register& reg(TesterBusIf().getThreadInfo().getHWContext().getRegister());
        uint32_t  expectedRegValue(0);
        uint32_t  testFieldMask   (0);

        // combine the expected values of every fields and the total mask of the test fields.
        for (const auto& field : fieldExpecteds) {
            expectedRegValue |= (field.expectedValue << field.offset);
            testFieldMask |= field.mask;
        }

        // for each resource item, get the name and register value, and then test the value against the expected one.
        // the results are collected and the appropriate column width for resource name is determined.
        rsrcNameAndRegValues.reserve(numItems);
        for (RsrcItemIter rsrcItr(resource); !rsrcItr.atEnd(); ++rsrcItr) {
            ResourceItem const& rsrcItem(rsrcItr.getResourceItem()    );
            utl_PinSRec  const& pinSrec (utl_PinSRec::Lookup(rsrcItem));
            if (!pinSrec.Valid()) {
                return false;
            }

            reg.setResource(rsrcItem);
            uint32_t const actualRegValue = reg.read(regNo);
            rsrcNameAndRegValues.push_back(std::make_tuple(std::string(pinSrec.GetResourceName()), actualRegValue));
            resourceColumnWidth = std::max(resourceColumnWidth, std::get<0>(rsrcNameAndRegValues.back()).length());
            pass &= (expectedRegValue == (actualRegValue & testFieldMask));
            // VERBOSE_CHECK(expectedRegValue == (actualRegValue & testFieldMask));
        }

        // only print the results when either any of them didn't pass the test or the verbose level is greater than 4
        if (pass && verboseLvl < 5)
            return pass;

        // print the test result of each tested field for each resource item
        const char* passFail[] = { "*F*", " P " };
        dprintf("Check register:\n");
        dprintf("    %-*s %-*s  %10s %6s %10s %10s %5s\n", resourceColumnWidth, "resource", registerColumnWidth, "register", "mask", "shift", "actual", "expected", "P/F");
        dprintf("    %-*s %-*s  %10s %6s %10s %10s %5s\n", resourceColumnWidth, "--------", registerColumnWidth, "--------", "----", "-----", "------", "--------", "---");
        for (const auto& rsrcNameAndRegValue : rsrcNameAndRegValues) {
            std::string const& rsrcName(std::get<0>(rsrcNameAndRegValue));
            uint32_t    const& regValue(std::get<1>(rsrcNameAndRegValue));
            for (const auto& field : fieldExpecteds) {
                uint32_t const actualValue((regValue & field.mask) >> field.offset);
                bool     const result     (field.expectedValue == actualValue     );
                dprintf("    %-*s %-*s  0x%08x %6d 0x%08x 0x%08x %5s\n",
                    resourceColumnWidth, rsrcName.c_str(),
                    registerColumnWidth, regName,
                    field.mask,
                    field.offset, actualValue, field.expectedValue, passFail[result]);
                ++displayRecords;
                if (displayRecords >= maxRecords) {
                    break;
                }
            }
            if (displayRecords >= maxRecords) {
                break;
            }
        }
        dprintf("\n");

        return pass;
    }

    //----------------------------------------------------------------------------
    bool checkRsrcRegister(SitelessHwResource const& resource, const char* regName, uint32_t regNo, uint32_t mask, uint32_t offset, uint32_t expectedValue)
    {
        std::vector<RegisterFieldTest> fieldExpecteds = {{ mask, offset, expectedValue }};
        return checkRsrcRegister(resource, regName, regNo, {{ mask, offset, expectedValue }});
    }

    //----------------------------------------------------------------------------
    // check multiple fields in the same register of each resource item that their actual values are not equal to the given values.
    // This overload is to avoid reading the same register multiple times when more than one fields are going to be tested.
    bool checkRsrcRegisterNotEqual(SitelessHwResource const& resource, const char* regName, uint32_t regNo, std::vector<RegisterFieldTest> const& fieldExpecteds)
    {

        IMPORT_UT_CONTEXT(); // This allows us to use CHECK macros

        bool                     pass(true);
        size_t const             numItems(resource.getNumResourceItems());
        if (numItems < 1) {
            return pass;
        }
        const uint32_t maxRecords(verboseCount());
        const uint32_t verboseLvl(verboseLevel());
        uint32_t       displayRecords(0);

        std::vector<std::tuple<std::string, uint32_t>> rsrcNameAndRegValues;
        size_t    resourceColumnWidth(10);
        size_t    registerColumnWidth(std::max((size_t)10, (size_t)strlen(regName)));
        Register& reg(TesterBusIf().getThreadInfo().getHWContext().getRegister());
        uint32_t  expectedRegValue(0);
        uint32_t  testFieldMask   (0);

        // combine the expected values of every fields and the total mask of the test fields.
        for (const auto& field : fieldExpecteds) {
            expectedRegValue |= (field.expectedValue << field.offset);
            testFieldMask |= field.mask;
        }

        // for each resource item, get the name and register value, and then test the value against the expected one.
        // the results are collected and the appropriate column width for resource name is determined.
        rsrcNameAndRegValues.reserve(numItems);
        for (RsrcItemIter rsrcItr(resource); !rsrcItr.atEnd(); ++rsrcItr) {
            ResourceItem const& rsrcItem(rsrcItr.getResourceItem()    );
            utl_PinSRec  const& pinSrec (utl_PinSRec::Lookup(rsrcItem));
            if (!pinSrec.Valid()) {
                return false;
            }

            reg.setResource(rsrcItem);
            uint32_t const actualRegValue = reg.read(regNo);
            rsrcNameAndRegValues.push_back(std::make_tuple(std::string(pinSrec.GetResourceName()), actualRegValue));
            resourceColumnWidth = std::max(resourceColumnWidth, std::get<0>(rsrcNameAndRegValues.back()).length());
            pass &= (expectedRegValue != (actualRegValue & testFieldMask));
            // VERBOSE_CHECK(expectedRegValue != (actualRegValue & testFieldMask));
        }

        // only print the results when either any of them didn't pass the test or the verbose level is greater than 4
        if (pass && verboseLvl < 5)
            return pass;

        // print the test result of each tested field for each resource item
        const char* passFail[] = { "*F*", " P " };
        dprintf("Check register:\n");
        dprintf("    %-*s %-*s  %10s %6s %10s %10s %5s\n", resourceColumnWidth, "resource", registerColumnWidth, "register", "mask", "shift", "actual", "not be  ", "P/F");
        dprintf("    %-*s %-*s  %10s %6s %10s %10s %5s\n", resourceColumnWidth, "--------", registerColumnWidth, "--------", "----", "-----", "------", "--------", "---");
        for (const auto& rsrcNameAndRegValue : rsrcNameAndRegValues) {
            std::string const& rsrcName(std::get<0>(rsrcNameAndRegValue));
            uint32_t    const& regValue(std::get<1>(rsrcNameAndRegValue));
            for (const auto& field : fieldExpecteds) {
                uint32_t const actualValue((regValue & field.mask) >> field.offset);
                bool     const result     (field.expectedValue != actualValue     );
                dprintf("    %-*s %-*s  0x%08x %6d 0x%08x 0x%08x %5s\n",
                    resourceColumnWidth, rsrcName.c_str(),
                    registerColumnWidth, regName,
                    field.mask,
                    field.offset, actualValue, field.expectedValue, passFail[result]);
                ++displayRecords;
                if (displayRecords >= maxRecords) {
                    break;
                }
            }
            if (displayRecords >= maxRecords) {
                break;
            }
        }
        dprintf("\n");

        return pass;
    }

    //----------------------------------------------------------------------------
    bool checkRsrcRegisterNotEqual(SitelessHwResource const& resource, const char* regName, uint32_t regNo, uint32_t mask, uint32_t offset, uint32_t expectedValue)
    {
        std::vector<RegisterFieldTest> fieldExpecteds = {{ mask, offset, expectedValue }};
        return checkRsrcRegisterNotEqual(resource, regName, regNo, {{ mask, offset, expectedValue }});
    }

    //----------------------------------------------------------------------------
    // Check different values of the same register based on M1D of expected values.
    //----------------------------------------------------------------------------
    typedef std::map<int, std::tuple<SITE, int>> RsrcNumToSiteIndexMap; // key = rsrcNum. tuple : <site, pin_index>
    bool checkRsrcRegister(SitelessHwResource const& resource, const char* regName, uint32_t regNo, uint32_t mask, uint32_t offset, RsrcNumToSiteIndexMap const& rsrcNumToSiteIndexMap, UnsignedM1D const& expectedValueM1D)
    {
        bool         pass(true);
        size_t const numItems(resource.getNumResourceItems());
        if (numItems < 1) {
            return pass;
        }

        IMPORT_UT_CONTEXT(); // This allows us to use CHECK macros

        std::vector<std::string> rsrcNames;
        std::vector<uint32_t>    actualValues;
        std::vector<uint32_t>    expectedValues;
        size_t                   resourceColumnWidth(10);
        size_t                   registerColumnWidth(std::max((size_t)10, (size_t)strlen(regName)));
        Register&                reg(TesterBusIf().getThreadInfo().getHWContext().getRegister());

        // for each resource item, get the name and register value and then test the value of the specific field against the expected value.
        // the results are collected and the appropriate column width for resource name is determined.
        rsrcNames.reserve(numItems);
        actualValues.reserve(numItems);
        for (RsrcItemIter rsrcItr(resource); !rsrcItr.atEnd(); ++rsrcItr) {
            ResourceItem const& rsrcItem(rsrcItr.getFirstResourceItem()    );
            utl_PinSRec  const& pinSrec (utl_PinSRec::Lookup(rsrcItem));
            if (!pinSrec.Valid()) {
                VERBOSE_CHECK(pinSrec.Valid());
                return false;
            }

            // siteless resources don't have a site or pin_index.
            int masterRsrcNum(LTXC::VI100_SUP_LIB::ChannelGangMgr::GetReference().GetMasterResourceItem(rsrcItem).getRsrcNum());
            RsrcNumToSiteIndexMap::const_iterator it = rsrcNumToSiteIndexMap.find(masterRsrcNum);
            if (it != rsrcNumToSiteIndexMap.end()) {
                SITE site(std::get<0>(it->second));
                int pin_index = std::get<1>(it->second);
                // VERBOSE_TEXT(std::cout << "rsrcItem.getRsrcNum():" << rsrcItem.getRsrcNum() << " masterRsrcNum:" << masterRsrcNum
                //          << " site " << site << " pin_index " << pin_index << std::endl);
                unsigned expectedValue = (expectedValueM1D[site][pin_index]);

                rsrcNames.push_back(std::string(pinSrec.GetResourceName()));
                resourceColumnWidth = std::max(resourceColumnWidth, rsrcNames.back().length());

                reg.setResource(rsrcItem);
                actualValues.push_back((reg.read(regNo) & mask) >> offset);
                expectedValues.push_back(expectedValue);
                pass &= (expectedValues.back() == actualValues.back());
                // VERBOSE_CHECK(expectedValues.back() == actualValues.back());

            }
            else {
                VERBOSE_TEXT(std::cout << "Could not find masterRsrcNum rsrcItem.getRsrcNum():" << rsrcItem.getRsrcNum() << " masterRsrcNum:" << masterRsrcNum << std::endl);
                VERBOSE_CHECK(it != rsrcNumToSiteIndexMap.end());
            }
        }

        // print the test result of each resource item when either any of them didn't pass the test or the verbose level is greater than 4
        if (!pass || verboseLevel() >= 5) {
            const char* passFail[] = { "*F*", " P " };
            dprintf("Check register:\n");
            dprintf("    %-*s %-*s  %10s %6s %10s %10s %5s\n", resourceColumnWidth, "resource", registerColumnWidth, "register", "mask", "shift", "actual", "expected", "P/F");
            dprintf("    %-*s %-*s  %10s %6s %10s %10s %5s\n", resourceColumnWidth, "--------", registerColumnWidth, "--------", "----", "-----", "------", "--------", "---");
            for (size_t i = 0; i < numItems; ++i) {
                bool const result(expectedValues[i] == actualValues[i]);
                dprintf("    %-*s %-*s  0x%08x %6d 0x%08x 0x%08x %5s\n",
                        resourceColumnWidth, rsrcNames[i].c_str(),
                        registerColumnWidth, regName,
                        mask,
                        offset, actualValues[i], expectedValues[i], passFail[result]);
            }
            dprintf("\n");
        }
        return pass;
    }

    //----------------------------------------------------------------------------
    //----------------------------------------------------------------------------
    int CalcMeasureTriggerDelayRegVal(double delay)
    {
        bool negVal(delay < 0.0);
        double absDelay(fabs(delay));
        int delayRegVal(absDelay / VI100_MEASURE_TRIGGER_DELAY_LSB);

        if (negVal) {
            int compVal((~delayRegVal) + 1);
            delayRegVal = compVal;
        }

        return delayRegVal;
    }

    constexpr double GetRailRefPosEn100EndpointVoltage() {
        return VI100_RAIL_REF_POS_EN100_ENDPOINT_VALUE * LTXC::PHX_VI100::SEG1::VIC::RAIL_REF_POS_LSB;
    }

    // A wrap to LTXC::VI100_SUP_LIB::GetAcqTime, handling the MVD cases.
    double GetMvdAcqTime(const double sampleCount, const double avgCount, double delay, const bool shouldConsiderOptimization, bool printMsg = true)
    {
        return LTXC::VI100_SUP_LIB::GetAcqTime(sampleCount, avgCount, delay, LTXC::PHX_VI100::SEG1::VIC::MVD_SAMPLE_INT_VAL_RESET, shouldConsiderOptimization, printMsg);
    }

    double GetMvdAcqTime(const double sampleCount, const double avgCount, const FloatM1D measureDelayM1D, const bool shouldConsiderOptimization, bool printMsg = true)
    {
        FloatM maxMeasureDelayM(MATH.Max(measureDelayM1D));
        double maxMeasureDelay(0);
        const Sites savedSites(ActiveSites);
        for (SiteIter sItr(savedSites.Begin()); !sItr.End(); ++sItr) {
            SITE site(sItr.GetValue());
            maxMeasureDelay = std::max(static_cast<double>(maxMeasureDelayM[site]), maxMeasureDelay);
        }

        return LTXC::VI100_SUP_LIB::GetAcqTime(sampleCount, avgCount, maxMeasureDelay, LTXC::PHX_VI100::SEG1::VIC::MVD_SAMPLE_INT_VAL_RESET, shouldConsiderOptimization, printMsg);
    }

    //----------------------------------------------------------------------------
    // EUT-used capture memory operator to write prepared values directly:
    //   1. existing capture memory data will be overwritten
    //   2. fixed max capture memory size (specification)
    class VI100CaptureMemory
    {
    public:
        enum { IsDev = 0 }; // set to 1 for development, set to 0 for delivery
        typedef std::vector<FloatM1D> DataVector;
        typedef std::vector<IntM1D> IntVector;

        class SegmentSampleCount
        {
            friend VI100CaptureMemory;
        public:
            unsigned UpdateMaxSampleCount(const Core::ResourceItem& rsrcItem, const unsigned numSamples)
            {
                const int segId(rsrcItem.getRegisterBus().getUid());

                std::map<const int, unsigned>::iterator segToSample = numSamplesBySeg.find(segId);
                if (numSamplesBySeg.end() != segToSample) {
                    segToSample->second = std::max((unsigned)segToSample->second, numSamples);
                    return segToSample->second;
                }

                numSamplesBySeg.emplace(segId, numSamples);
                return numSamples;
            }

            unsigned UpdateMaxSampleCount(const utl_PinSRec& pinSRec, const unsigned numSamples)
            {
                return UpdateMaxSampleCount(pinSRec.GetTesterBusResourceItem(), numSamples);
            }

        private:
            std::map<const int, unsigned> numSamplesBySeg;
        };

    protected:
        enum { Invalid = -1 }; // invalid value

        // max number of samples per channel
        // first location per channel is header data
        static constexpr unsigned MaxSamplesPerCh = VI100_SIM_MAX_MEASURE_SAMPLES;
        // used to fill capture memory location if load not success
        static constexpr double Dummy = 888.77e-3;
        // special header value denotes simulation
        static constexpr unsigned SimHeader = 0x8DEADBADUL;

    protected:
        utl_IPinML imeasPins; // measurement pins
        utl_IPinML irefPins;  // reference pins for differential capture (if has)
        IntVector  integers;  // aligned converted integers to capture memory, MV/MI pairs are interleaved
        IntM1D numOrigins;    // original number of samples
        const uint32_t isPair : 1; // we are loading MV/MI or MVD/MI interleaved sample pairs
        const uint32_t isMVD  : 1; // we are loading VI_MEASURE_VDIFF/VI_MEASURE_I_VDIFF captured samples
        const uint32_t isMI   : 1; // we are loading MI samples (with VI_MEASURE_I or VI_MEASURE_V_I or VIMEASURE_I_VDIFF type)
        const uint32_t : 5;
        uint32_t maxChannel : 8;  // for debugging, max channel to load
        uint32_t numAligned : 16; // for debugging, aligned storage value per channel

    protected:
        // prepare aligned initialized list for all channels
        //    - all channels have aligned 'numSamples' number of initialized values.
        //    - element in 'data' will be used as initialized values of corresponding channel.
        //    - element in 'data' will be shrinked or padded (with value 'pad') to 'numSamples'.
        void GetAlignedIntegers(IntVector& results, const std::map<const int, unsigned>& numSamplesBySeg, DataVector &valSamples, const double pad, const FloatM1D &lsbOne, const FloatM1D &lsbTwo, VI_MEASURE_TYPE type) {
            unsigned numPins(imeasPins.GetNumPins()); // number of pins
            unsigned sizeData(valSamples.size());
            results.resize(numPins); // prepared dac values for capture memory

            for (utl_IPinMLIter pIter = imeasPins.Begin(); !pIter.End(); ++pIter) {
                const unsigned pinIndex(pIter->GetPinIndex());
                const SITE site(pIter->GetSite());
                const int segId(pIter->GetTesterBusResourceItem().getRegisterBus().getUid());
                const utl_PinSRec &pinSRec(*pIter);
                const Core::ResourceItem& rsrcItem(pinSRec.GetTesterBusResourceItem());
                const int gangFactor(LTXC::VI100_SUP_LIB::ChannelGangMgr::GetReference().GetGangMultiplier(rsrcItem));
                const double valLSB1(lsbOne[site][pinIndex]);
                const double valLSB2(lsbTwo[site][pinIndex]);
                const int padOne(Encode(pad, valLSB1, type == VI_MEASURE_I ? false : true)); // converted padding value with first lsb
                const int padTwo(Encode(pad, valLSB2)); // converted padding value with second lsb

                if (numSamplesBySeg.count(segId) < 1) {
                    VERBOSE_TEXT(std::cout << "Failed to determine the max number of samples for the segment of resource item" << rsrcItem << "." << std::endl);
                    continue;
                }
                const unsigned numSamples(numSamplesBySeg.at(segId));

                results[pinIndex].Resize(numSamples, 0, SV_CONTENT_KEEP);
                if (pinIndex >= sizeData) { // user samples not available, initialized with paddings
                    IntS1DRef integerS1D(results[pinIndex][site]);
                    int *ptrInteger = nullptr;
                    int *ptrIntegerEnd = nullptr;
                    integerS1D.GetPointers(ptrInteger, ptrIntegerEnd);

                    for (unsigned idx = 0; idx < numSamples; ++idx) {
                        if ((type == VI_MEASURE_V) || (type == VI_MEASURE_I) || (type == VI_MEASURE_VDIFF) ) {
                            ptrInteger[idx] = padOne;
                        } else if ((type == VI_MEASURE_V_I) || (type == VI_MEASURE_I_VDIFF) ) {
                            ptrInteger[idx] = (idx % 2) ? padTwo : padOne;
                        } else {
                            ptrInteger[idx] = 0;
                        }
                    }
                } else {
                    // FloatS1D  sampleS1D(valSamples[pinIndex][site]);
                    FloatS1DRef sampleS1D (valSamples[pinIndex][site]);
                    IntS1DRef   integerS1D(results[pinIndex][site]   );
                    unsigned  sizeSampleS1D = sampleS1D.GetSize();
                    double *ptrSample = nullptr;
                    double *ptrSampleEnd = nullptr;
                    int *ptrInteger = nullptr;
                    int *ptrIntegerEnd = nullptr;

                    numOrigins.SetValue(pinIndex, sizeSampleS1D); // keep original size as actual measured number
                    sampleS1D.GetPointers(ptrSample, ptrSampleEnd);
                    integerS1D.GetPointers(ptrInteger, ptrIntegerEnd);

                    for (unsigned idx = 0; idx < numSamples; ++idx) {
                        int &integer(ptrInteger[idx]);

                        if (idx < sizeSampleS1D) { // initialized with converted user sample
                            double sample(ptrSample[idx]);

                            if ((type == VI_MEASURE_V) || (type == VI_MEASURE_VDIFF)) {
                                integer = Encode(sample, valLSB1, true);
                            } else if (type == VI_MEASURE_I) {
                                integer = Encode(sample / gangFactor, valLSB1);
                            } else if ((type == VI_MEASURE_V_I) || (type == VI_MEASURE_I_VDIFF) ) {
                                if (idx % 2) {
                                    integer = Encode(sample / gangFactor, valLSB2); // MI sample
                                } else {
                                    integer = Encode(sample, valLSB1, true); // MV or MVD sample
                                }
                            } else {
                                integer = 0;
                            }

                            if (IsDev && (verboseLevel() >= 4) ) {
                                char buffer[64];
                                const double sample = ptrSample[idx];
                                if ((sample != 0.0) && (sample < 1.0e-4)) {
                                    sprintf(buffer, "%.*f", DECIMAL_DIG, sample);
                                } else {
                                    sprintf(buffer, "%f", sample);
                                }
                                VERBOSE_TEXT(fprintf(stdout, "[debug] VI100CaptureMemory::GetAlignedIntegers(), valSamples[site: %d][pinIndex: %d][idx: %d]: %s -> 0x%X, lsb: %.*f\n", site, pinIndex, idx, buffer, integer, DECIMAL_DIG, (((type == VI_MEASURE_V_I) || (type == VI_MEASURE_I_VDIFF)) && (idx % 2 != 0))? valLSB2: valLSB1));
                            }
                        } else { // initialized with padding
                            if ((type == VI_MEASURE_V) || (type == VI_MEASURE_I) || (type == VI_MEASURE_VDIFF) ) {
                                integer = padOne;
                            } else if ((type == VI_MEASURE_V_I) || (type == VI_MEASURE_I_VDIFF) ) {
                                integer = (idx % 2) ? padTwo : padOne;
                            } else {
                                integer = 0;
                            }

                            if (IsDev) {
                                VERBOSE_TEXT(fprintf(stdout, "[debug] VI100CaptureMemory::GetAlignedIntegers(), valSamples[site: %d][pinIndex: %d][idx: %d]: padding -> 0x%X, lsb: %f\n", site, pinIndex, idx, integer, (((type == VI_MEASURE_V_I) || (type == VI_MEASURE_I_VDIFF)) && (idx % 2 != 0))? valLSB2: valLSB1));
                            }
                        }
                    }
                }
            }
        }

        void GetAlignedIntegers(IntVector& results, DataVector &valSamples, const double pad, const FloatM1D &lsbOne, const FloatM1D &lsbTwo, VI_MEASURE_TYPE type) {
            std::map<const int, unsigned> numSamplesBySeg;
            for (utl_IPinMLIter pIter = imeasPins.Begin(); !pIter.End(); ++pIter) {
                const unsigned pinIndex(pIter->GetPinIndex());
                const int segId(pIter->GetTesterBusResourceItem().getRegisterBus().getUid());

                for (const auto& sampleData : valSamples) {
                    const unsigned numSamples(sampleData.GetSize());
                    if (numSamplesBySeg.count(segId) < 1) {
                        numSamplesBySeg.emplace(segId, numSamples);
                    }
                }
            }
            GetAlignedIntegers(results, numSamplesBySeg, valSamples, pad, lsbOne, lsbTwo, type);
        }

        //Deprecated?
        void GetAlignedIntegers(IntVector& results, const unsigned numSamples, DataVector &valSamples, const double pad, const FloatM1D &lsbOne, const FloatM1D &lsbTwo, VI_MEASURE_TYPE type) {
            std::map<const int, unsigned> numSamplesBySeg;
            for (utl_IPinMLIter pIter = imeasPins.Begin(); !pIter.End(); ++pIter) {
                const int segId(pIter->GetTesterBusResourceItem().getRegisterBus().getUid());
                if (numSamplesBySeg.count(segId) < 1) {
                    numSamplesBySeg.emplace(segId, numSamples);
                }
            }
            GetAlignedIntegers(results, numSamplesBySeg, valSamples, pad, lsbOne, lsbTwo, type);
        }

        // merge VSample and ISample interleaved
        unsigned MergeVISamples(FloatM1D& result, const FloatM1D &vSamples, const FloatM1D &iSamples, double pad) {
            const unsigned numVSamples = vSamples.GetSize();
            const unsigned numISamples = iSamples.GetSize();
            const unsigned maxVISamples = LTXC::VI100_SUP_LIB::constmax(numVSamples, numISamples);
            result.Resize(maxVISamples * 2, pad, SV_CONTENT_LOSE);

            const Sites savedSites(ActiveSites);
            for (SiteIter siteIter = savedSites.Begin(); !siteIter.End(); ++siteIter) {
                const SITE site(siteIter.GetValue());
                double* ptrStart = nullptr;
                double* ptrEnd = nullptr;
                double* ptrCurFilling = nullptr;
                const double* ptrVSampleStart = nullptr;
                const double* ptrVSampleEnd = nullptr;
                const double* ptrISampleStart = nullptr;
                const double* ptrISampleEnd = nullptr;
                result[site].GetPointers(ptrStart, ptrEnd);
                vSamples[site].GetPointers(ptrVSampleStart, ptrVSampleEnd);
                iSamples[site].GetPointers(ptrISampleStart, ptrISampleEnd);

                // fill vSamples into resulted array
                ptrCurFilling = ptrStart;
                while (ptrVSampleStart < ptrVSampleEnd) {
                    *ptrCurFilling = *ptrVSampleStart;
                    ptrCurFilling   += 2;
                    ptrVSampleStart += 1;
                }

                // fill iSamples into resulted array
                ptrCurFilling = ptrStart + 1;
                while (ptrISampleStart < ptrISampleEnd) {
                    *ptrCurFilling = *ptrISampleStart;
                    ptrCurFilling   += 2;
                    ptrISampleStart += 1;
                }
            }

            return result.GetSize();
        }

        int Encode(double val, double lsb, bool isV = false) const {
            if (lsb == 0.0) { return 0; }

            return ((int)(val / lsb)) & (~0x80000000UL);
        }

        IntM Encode(const FloatM &valM, const FloatM &lsbM, bool isV = false) const {
            IntM resultM(0);

            const Sites savedSites(ActiveSites);
            for (SiteIter sIter(savedSites.Begin()); !sIter.End(); ++sIter) {
                SITE site(sIter.GetValue());
                IntSRef resultS(resultM[site]);
                resultS = Encode((double)valM[site], (double)lsbM[site], isV);
            }
            return resultM;
        }

        // load data to capture memory
        // channel - channel, to compute proper address offset
        // sizeSim - aligned storage size per channel for simulation
        // sizeHw  - aligned sotrage size per channel for HW
        void LoadData(const unsigned channel, const unsigned sizeSim, const unsigned sizeHw, Cosmos::ArrayOfInt &data, Core::Register &reg) {
            using namespace LTXC::PHX_VI100::SEG1::VIC;

            maxChannel = std::max(channel, maxChannel);
            if (numAligned == 0) {
                numAligned = isSimMode ? sizeSim : sizeHw;
            }

            if (isSimMode) {
                const unsigned addr = ((channel - 1) % LTXC::PHX_VI100::MAX_CHANNELS_PER_SEGMENT) * sizeSim; // beginning address of channel (0-base)

                if (IsDev) {
                    char msg[512];
                    if (data.size() > 2) {
                        sprintf(msg, "data: {0x%X, 0x%X, ...}", data[1], data[2]);
                    } else if (data.size() > 1) {
                        sprintf(msg, "data: {0x%X}", data[1]);
                    } else {
                        sprintf(msg, "data: {}");
                    }
                    VERBOSE_TEXT(fprintf(stdout, "[debug] VI100CaptureMemory::LoadData(), write data to addr: 0x%X, size: %d, sizeSim: %d, %s\n",
                                         addr, data.size(), sizeSim, msg));
                }
                reg.write(DDRDAT_P, addr);
                reg.dmaWrite(DDRDAT, data);
            } else {
                // skip the header, don't want to overwrite the header that FW has written.
                const unsigned addr = ((channel - 1) % LTXC::PHX_VI100::MAX_CHANNELS_PER_SEGMENT) * sizeHw; // beginning address of channel (0-base)
                Cosmos::ArrayOfInt noHeaderData(data.getBuffer() + 1, data.size() - 1, false);

                if (IsDev) {
                    char msg[512];
                    if (data.size() > 2) {
                        sprintf(msg, "data: {0x%X, 0x%X, ...}", data[1], data[2]);
                    } else if (data.size() > 1) {
                        sprintf(msg, "data: {0x%X}", data[1]);
                    } else {
                        sprintf(msg, "data: {}");
                    }
                    VERBOSE_TEXT(fprintf(stdout, "[debug] VI100CaptureMemory::LoadData(), write data to addr: 0x%X, size: %d, sizeHw: %d, %s\n",
                                         addr + 1, noHeaderData.size(), sizeHw, msg));
                }
                reg.write(DDRDAT_P, addr + 1);
                reg.dmaWrite(DDRDAT, noHeaderData);
            }
        }

    public:
        // initialized with MV or MI values per channel, measure type is VI_MEASURE_V or VI_MEASURE_I
        // imeasPins  - user pins that need data (may not be all channels on a segment).
        // lsbs       - the lsb used to convert the data into a 31-bits int.
        // valSamples - a vector of M1D data. The M1D is an array of ganged sample Data. The vector is number of pins.
        // pad        - padding value.
        // type       - measure type for all user pins
        VI100CaptureMemory(const PinML &measPins, VI_MEASURE_TYPE type,
                          const FloatM1D &lsbs, DataVector &valSamples,
                          double pad = Dummy):
            imeasPins(UTL_GetInternalPinML(measPins)), numOrigins(measPins.GetNumPins(), 0), isPair(false), isMVD(false), isMI(type == VI_MEASURE_I), maxChannel(0), numAligned(0) {
            for (const auto& sampleData : valSamples) {
                if (sampleData.GetSize() > MaxSamplesPerCh) {
                    return; // makes IsValid() = false
                }
            }

            const unsigned numPins = measPins.GetNumPins();
            const FloatM initM(0.0); // initial value
            FloatM1D lsbOne(lsbs);
            lsbOne.Resize(numPins, initM); // aligned

            GetAlignedIntegers(integers, valSamples, pad, lsbOne, FloatM1D(numPins, initM), type);
        }

        // initialized with MV or MI values per channel, measure type is VI_MEASURE_V or VI_MEASURE_I
        // imeasPins  - user pins that need data (may not be all channels on a segment).
        // segSampleCount - a map that map segId to the number of sample locations to be used in memory.  The same number is used for all channels in the segment.
        // lsbs       - the lsb used to convert the data into a 31-bits int.
        // valSamples - a vector of M1D data. The M1D is an array of ganged sample Data. The vector is number of pins.
        // pad        - padding value.
        // type       - measure type for all user pins
        VI100CaptureMemory(const PinML &measPins, VI_MEASURE_TYPE type, const SegmentSampleCount& segSampleCount,
                          const FloatM1D &lsbs, DataVector &valSamples,
                          double pad = Dummy):
            imeasPins(UTL_GetInternalPinML(measPins)), numOrigins(measPins.GetNumPins(), 0), isPair(false), isMVD(false), isMI(type == VI_MEASURE_I), maxChannel(0), numAligned(0) {
            for (const auto& it : segSampleCount.numSamplesBySeg) {
                if (it.second > MaxSamplesPerCh) {
                    // makes IsValid() = false
                    return;
                }
            }

            const unsigned numPins = measPins.GetNumPins();
            const FloatM initM(0.0); // initial value
            FloatM1D lsbOne(lsbs);
            lsbOne.Resize(numPins, initM); // aligned

            GetAlignedIntegers(integers, segSampleCount.numSamplesBySeg, valSamples, pad, lsbOne, FloatM1D(numPins, initM), type);
        }

        // initialized with both MV/MI pairs per channel, measure type is fixed to VI_MEASURE_V_I
        // measPins   - user pins that need data (may not be all channels on a segment).
        // vlsbs      - the MV lsb used to convert the data into a 31-bits int.
        // vSamples   - a vector of MV M1D data. The M1D is an array of ganged sample Data. The vector is number of pins.
        // ilsbs      - the MI lsb used to convert the data into a 31-bits int.
        // iSamples   - a vector of MI M1D data. The M1D is an array of ganged sample Data. The vector is number of pins.
        // pad        - padding value.
        VI100CaptureMemory(const PinML &measPins,
                          const FloatM1D &vlsbs, DataVector &vSamples,
                          const FloatM1D &ilsbs, DataVector &iSamples,
                          double pad = Dummy):
            imeasPins(UTL_GetInternalPinML(measPins)), numOrigins(measPins.GetNumPins(), 0), isPair(true), isMVD(false), isMI(true), maxChannel(0), numAligned(0) {
            const unsigned MaxSamplesPerChPerType(MaxSamplesPerCh / 2);
            for (const auto& sampleData : vSamples) {
                if (sampleData.GetSize() > MaxSamplesPerChPerType) {
                    return; // makes IsValid() = false
                }
            }
            for (const auto& sampleData : iSamples) {
                if (sampleData.GetSize() > MaxSamplesPerChPerType) {
                    return; // makes IsValid() = false
                }
            }

            const unsigned numPins = measPins.GetNumPins();
            const unsigned numVArrays = vSamples.size();
            const unsigned numIArrays = iSamples.size();
            const unsigned maxVIArrays = LTXC::VI100_SUP_LIB::constmax(numVArrays, numIArrays);

            const FloatM initM(0.0); // initial value
            const FloatM1D emptyM1D(0.0); // no user sample available
            FloatM1D lsbOne(vlsbs);
            FloatM1D lsbTwo(ilsbs);
            lsbOne.Resize(numPins, initM); // aligned
            lsbTwo.Resize(numPins, initM); // aligned
            DataVector valSamples;
            for (unsigned i = 0; i < maxVIArrays; ++i) {
                FloatM1D merged;
                MergeVISamples(merged, (i < numVArrays) ? vSamples[i] : emptyM1D,
                                       (i < numIArrays) ? iSamples[i] : emptyM1D, pad);
                valSamples.push_back(merged);
            }
            GetAlignedIntegers(integers, valSamples, pad, lsbOne, lsbTwo, VI_MEASURE_V_I);
        }

        // initialized with both MV/MI pairs per channel, measure type is fixed to VI_MEASURE_V_I
        // measPins   - user pins that need data (may not be all channels on a segment).
        // segSampleCount - a map that map segId to the number of sample locations to be used in memory.  The same number is used for all channels in the segment.
        // vlsbs      - the MV lsb used to convert the data into a 31-bits int.
        // vSamples   - a vector of MV M1D data. The M1D is an array of ganged sample Data. The vector is number of pins.
        // ilsbs      - the MI lsb used to convert the data into a 31-bits int.
        // iSamples   - a vector of MI M1D data. The M1D is an array of ganged sample Data. The vector is number of pins.
        // pad        - padding value.
        VI100CaptureMemory(const PinML &measPins, const SegmentSampleCount& segSampleCount,
                          const FloatM1D &vlsbs, DataVector &vSamples,
                          const FloatM1D &ilsbs, DataVector &iSamples,
                          double pad = Dummy):
            imeasPins(UTL_GetInternalPinML(measPins)), numOrigins(measPins.GetNumPins(), 0), isPair(true), isMVD(false), isMI(true), maxChannel(0), numAligned(0) {
            std::map<const int, unsigned> numSamplesBySeg = segSampleCount.numSamplesBySeg;
            for (auto& it : numSamplesBySeg) {
                it.second = it.second * 2;
                if (it.second > MaxSamplesPerCh) {
                    // makes IsValid() = false
                    return;
                }
            }

            const unsigned numPins = measPins.GetNumPins();
            const unsigned numVArrays = vSamples.size();
            const unsigned numIArrays = iSamples.size();
            const unsigned maxVIArrays = LTXC::VI100_SUP_LIB::constmax(numVArrays, numIArrays);

            const FloatM initM(0.0); // initial value
            const FloatM1D emptyM1D(0.0); // no user sample available
            FloatM1D lsbOne(vlsbs);
            FloatM1D lsbTwo(ilsbs);
            lsbOne.Resize(numPins, initM); // aligned
            lsbTwo.Resize(numPins, initM); // aligned
            DataVector valSamples;
            for (unsigned i = 0; i < maxVIArrays; ++i) {
                FloatM1D merged;
                MergeVISamples(merged, (i < numVArrays) ? vSamples[i] : emptyM1D,
                                       (i < numIArrays) ? iSamples[i] : emptyM1D, pad);
                valSamples.push_back(merged);
            }
            GetAlignedIntegers(integers, numSamplesBySeg, valSamples, pad, lsbOne, lsbTwo, VI_MEASURE_V_I);
        }

        // initialized with both MV/MI pairs per channel, measure type is fixed to VI_MEASURE_VDIFF
        // measPins   - user pins that need data (may not be all channels on a segment).
        // refPins    - reference pins that generate Vdiff pairs with measPins
        // lsbs       - the MVDIFF lsb used to convert the data into a 31-bits int.
        // valSamples - a vector of MVDIFF M1D data. The M1D is an array of ganged sample Data. The vector is number of pins.
        // pad        - padding value.
        VI100CaptureMemory(const PinML &measPins, const PinML &refPins,
                          const FloatM1D &lsbs, DataVector &valSamples,
                          double pad = Dummy) :
            imeasPins(UTL_GetInternalPinML(measPins)), irefPins(UTL_GetInternalPinML(refPins)), numOrigins(measPins.GetNumPins(), 0), isPair(false), isMVD(true), isMI(false), maxChannel(0), numAligned(0) {

            if (IsDev) {
                VERBOSE_TEXT(fprintf(stdout, "[debug] VI100CaptureMemory::VI100CaptureMemory(), call measPins.GetNumPins(): %d, refPins.GetNumPins(): %d\n",
                                     measPins.GetNumPins(), refPins.GetNumPins()));
            }

            for (const auto& sampleData : valSamples) {
                if (sampleData.GetSize() > MaxSamplesPerCh) {
                    return; // makes IsValid() = false
                }
            }

            const unsigned numPins(measPins.GetNumPins());
            const FloatM initM(0.0); // initial value
            FloatM1D lsbOne(lsbs);
            lsbOne.Resize(numPins, initM); // aligned

            GetAlignedIntegers(integers, valSamples, pad, lsbOne, FloatM1D(numPins, initM), VI_MEASURE_VDIFF);
        }

        // initialized with both MV/MI pairs per channel, measure type is fixed to VI_MEASURE_VDIFF
        // measPins   - user pins that need data (may not be all channels on a segment).
        // refPins    - reference pins that generate Vdiff pairs with measPins
        // segSampleCount - a map that map segId to the number of sample locations to be used in memory.  The same number is used for all channels in the segment.
        // lsbs       - the MVDIFF lsb used to convert the data into a 31-bits int.
        // valSamples - a vector of MVDIFF M1D data. The M1D is an array of ganged sample Data. The vector is number of pins.
        // pad        - padding value.
        VI100CaptureMemory(const PinML &measPins, const PinML &refPins, const SegmentSampleCount& segSampleCount,
                          const FloatM1D &lsbs, DataVector &valSamples,
                          double pad = Dummy) :
            imeasPins(UTL_GetInternalPinML(measPins)), irefPins(UTL_GetInternalPinML(refPins)), numOrigins(measPins.GetNumPins(), 0), isPair(false), isMVD(true), isMI(false), maxChannel(0), numAligned(0) {

            if (IsDev) {
                VERBOSE_TEXT(fprintf(stdout, "[debug] VI100CaptureMemory::VI100CaptureMemory(), call measPins.GetNumPins(): %d, refPins.GetNumPins(): %d\n",
                                     measPins.GetNumPins(), refPins.GetNumPins()));
            }

            for (const auto& it : segSampleCount.numSamplesBySeg) {
                if (it.second > MaxSamplesPerCh) {
                    // makes IsValid() = false
                    return;
                }
            }

            const unsigned numPins(measPins.GetNumPins());
            const FloatM initM(0.0); // initial value
            FloatM1D lsbOne(lsbs);
            lsbOne.Resize(numPins, initM); // aligned

            GetAlignedIntegers(integers, segSampleCount.numSamplesBySeg, valSamples, pad, lsbOne, FloatM1D(numPins, initM), VI_MEASURE_VDIFF);
        }

        // initialized with both MVDIFF/MI pairs per channel, measure type is fixed to VI_MEASURE_I_VDIFF
        // measPins  - user pins that need data (may not be all channels on a segment).
        // refPins    - reference pins that generate Vdiff pairs with measPins
        // vlsbs      - the MVDIFF lsb used to convert the data into a 31-bits int.
        // vSamples   - a vector of MVDIFF M1D data. The M1D is an array of ganged sample Data. The vector is number of pins.
        // ilsbs      - the MI lsb used to convert the data into a 31-bits int.
        // iSamples   - a vector of MI M1D data. The M1D is an array of ganged sample Data. The vector is number of pins.
        // pad        - padding value.
        VI100CaptureMemory(const PinML &measPins, const PinML &refPins,
                          const FloatM1D &vlsbs, DataVector &vSamples,
                          const FloatM1D &ilsbs, DataVector &iSamples,
                          double pad = Dummy) :
            imeasPins(UTL_GetInternalPinML(measPins)), irefPins(UTL_GetInternalPinML(refPins)), numOrigins(measPins.GetNumPins(), 0), isPair(true), isMVD(true), isMI(true), maxChannel(0), numAligned(0) {
            const unsigned MaxSamplesPerChPerType(MaxSamplesPerCh / 2);
            for (const auto& sampleData : vSamples) {
                if (sampleData.GetSize() > MaxSamplesPerChPerType) {
                    return; // makes IsValid() = false
                }
            }
            for (const auto& sampleData : iSamples) {
                if (sampleData.GetSize() > MaxSamplesPerChPerType) {
                    return; // makes IsValid() = false
                }
            }

            const unsigned numPins(measPins.GetNumPins());
            const unsigned numVArrays = vSamples.size();
            const unsigned numIArrays = iSamples.size();
            const unsigned maxVIArrays = LTXC::VI100_SUP_LIB::constmax(numVArrays, numIArrays);

            const FloatM initM(0.0); // initial value
            const FloatM1D emptyM1D(0.0); // no user sample available
            FloatM1D lsbOne(vlsbs);
            FloatM1D lsbTwo(ilsbs);
            lsbOne.Resize(numPins, initM); // aligned
            lsbTwo.Resize(numPins, initM); // aligned

            DataVector valSamples;
            for (unsigned i = 0; i < maxVIArrays; ++i) {
                FloatM1D merged;
                MergeVISamples(merged, (i < numVArrays) ? vSamples[i] : emptyM1D,
                                       (i < numIArrays) ? iSamples[i] : emptyM1D, pad);
                valSamples.push_back(merged);
            }
            GetAlignedIntegers(integers, valSamples, pad, lsbOne, lsbTwo, VI_MEASURE_I_VDIFF);
        }

        // initialized with both MVDIFF/MI pairs per channel, measure type is fixed to VI_MEASURE_I_VDIFF
        // measPins  - user pins that need data (may not be all channels on a segment).
        // refPins    - reference pins that generate Vdiff pairs with measPins
        // segSampleCount - a map that map segId to the number of sample locations to be used in memory.  The same number is used for all channels in the segment.
        // vlsbs      - the MVDIFF lsb used to convert the data into a 31-bits int.
        // vSamples   - a vector of MVDIFF M1D data. The M1D is an array of ganged sample Data. The vector is number of pins.
        // ilsbs      - the MI lsb used to convert the data into a 31-bits int.
        // iSamples   - a vector of MI M1D data. The M1D is an array of ganged sample Data. The vector is number of pins.
        // pad        - padding value.
        VI100CaptureMemory(const PinML &measPins, const PinML &refPins, const SegmentSampleCount& segSampleCount,
                          const FloatM1D &vlsbs, DataVector &vSamples,
                          const FloatM1D &ilsbs, DataVector &iSamples,
                          double pad = Dummy) :
            imeasPins(UTL_GetInternalPinML(measPins)), irefPins(UTL_GetInternalPinML(refPins)), numOrigins(measPins.GetNumPins(), 0), isPair(true), isMVD(true), isMI(true), maxChannel(0), numAligned(0) {
            std::map<const int, unsigned> numSamplesBySeg = segSampleCount.numSamplesBySeg;
            for (auto& it : numSamplesBySeg) {
                it.second = it.second * 2;
                if (it.second > MaxSamplesPerCh) {
                    // makes IsValid() = false
                    return;
                }
            }

            const unsigned numPins(measPins.GetNumPins());
            const unsigned numVArrays = vSamples.size();
            const unsigned numIArrays = iSamples.size();
            const unsigned maxVIArrays = LTXC::VI100_SUP_LIB::constmax(numVArrays, numIArrays);

            const FloatM initM(0.0); // initial value
            const FloatM1D emptyM1D(0.0); // no user sample available
            FloatM1D lsbOne(vlsbs);
            FloatM1D lsbTwo(ilsbs);
            lsbOne.Resize(numPins, initM); // aligned
            lsbTwo.Resize(numPins, initM); // aligned

            DataVector valSamples;
            for (unsigned i = 0; i < maxVIArrays; ++i) {
                FloatM1D merged;
                MergeVISamples(merged, (i < numVArrays) ? vSamples[i] : emptyM1D,
                                       (i < numIArrays) ? iSamples[i] : emptyM1D, pad);
                valSamples.push_back(merged);
            }
            GetAlignedIntegers(integers, numSamplesBySeg, valSamples, pad, lsbOne, lsbTwo, VI_MEASURE_I_VDIFF);
        }

    public:
        bool IsValid() const { return integers.size() > 0; }
        bool IsInvalid() const { return !IsValid(); }
        const IntVector &GetDacValues() const { return integers; }

        // write data to capture memory
        bool Write() {
            using namespace LTXC::PHX_VI100::SEG1::VIC;
            using LTXC::VI100_SUP_LIB::VI100ConfigSupport;
            using LTXC::VI100_SUP_LIB::ChannelGangMgr;
            if(IsInvalid()) { return false; }

            if (IsDev && (verboseLevel() >= 4) ) {
                const Core::Resource &measRsrc(imeasPins.GetFilteredTesterBusResource());
                const Core::Resource &refRsrc(irefPins.GetFilteredTesterBusResource());
                Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
                Core::Register &reg(hwc.getRegister());
                const Sites savedSites(ActiveSites);
                for (SiteIter sIter(savedSites.Begin()); !sIter.End(); ++sIter) {
                    SITE site(sIter.GetValue());
                    SiteSetRestore siteSetRestore(site);

                    utl_IPinMLIter measPinIter(imeasPins.Begin());
                    utl_IPinMLIter refPinIter(irefPins.Begin());

                    while (!measPinIter.End()) {
                        std::stringstream strs;
                        strs.str(""); strs.clear();
                        strs << "[debug] measPinIter: " << measPinIter->GetPinName() << ", site: " << measPinIter->GetSite();
                        if (!refPinIter.End()) {
                            strs << ", refPinIter: " << refPinIter->GetPinName() << ", site: " << refPinIter->GetSite();
                        }
                        VERBOSE_TEXT(std::cout << strs.str() << "\n");

                        ++measPinIter;
                        ++refPinIter;
                    }
                }
            }

            Core::Resource rsrc(imeasPins.GetFilteredTesterBusResource());
            rsrc += irefPins.GetFilteredTesterBusResource();
            Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
            Core::Register &reg(hwc.getRegister());
            utl_IPinMLIter measPinIter;
            utl_IPinMLIter refPinIter;

            for (Core::SegmentRsrcIter segIter(rsrc); !segIter.atEnd(); ++segIter) {
                int const numRsrc((*segIter).getNumResourceItems());
                utl_IPinML segMeasPins(imeasPins);
                utl_IPinML segRefPins(irefPins);
                segMeasPins.FilterToTesterBusRsrc(*segIter);
                segRefPins.FilterToTesterBusRsrc(*segIter);

                Cosmos::ArrayOfInt loadData; // add 1 for header
                unsigned sizeData = loadData.size();

                auto findControlRsrc = [] (const utl_IPinMLIter &measPinIter, const utl_IPinMLIter &refPinIter) -> const Core::ResourceItem& {
                    // SE: use master channel
                    if (refPinIter.End()) {
                        const Core::ResourceItem &ctrlRsrc(measPinIter->GetTesterBusResourceItem());
                        if (IsDev) {
                            VERBOSE_TEXT(fprintf(stdout, "[debug] VI100CaptureMemory::Write(), SE-measurement, channel: %d\n", VI100ConfigSupport::getRelChannelId(ctrlRsrc)));
                        }
                        return ctrlRsrc;
                    }
                    // MVD: find low master channel, use last slave channel
                    const Core::ResourceItem &measRsrc(measPinIter->GetTesterBusResourceItem());
                    const Core::ResourceItem &refRsrc(refPinIter->GetTesterBusResourceItem());
                    const int measChannel = VI100ConfigSupport::getRelChannelId(measRsrc);
                    const int refChannel  = VI100ConfigSupport::getRelChannelId(refRsrc);
                    const Core::ResourceItem &lowRsrc((measChannel < refChannel) ? measRsrc : refRsrc);
                    const int lowChannel  = (measChannel > refChannel) ? refChannel : measChannel;
                    const int ctrlChannel = ((measChannel > refChannel) ? measChannel : refChannel) - 1; // lower neighbor channel
                    if (IsDev) {
                        const int measGang = ChannelGangMgr::GetReference().GetGangMultiplier(measRsrc);
                        const int refGang  = ChannelGangMgr::GetReference().GetGangMultiplier(refRsrc);
                        VERBOSE_TEXT(fprintf(stdout, "[debug] VI100CaptureMemory::Write(), MVD-measurement, measChannel: %d(x%d), refChannel: %d(x%d), lowChannel: %d, ctrlChannel: %d\n",
                                             measChannel, measGang, refChannel, refGang, lowChannel, ctrlChannel));
                    }
                    return VI100ConfigSupport::getChannelOffsetRsrcItem(lowRsrc, ctrlChannel - lowChannel);
                };

                // flag channels which contain mixed captured data from VI_MEASURE_I_VDIFF measurements
                // for example, measPins = {2,3,4,5,6,7,8}, refPins = {1,2,3,4,5,6,7}
                // test pair 1: {measPin, refPin} = {2,1}, MVD in {1} & MI in {2}
                // test pair 2: {measPin, refPin} = {3,2}, MVD in {2} & MI in {3}
                //
                // issue: channel 2 would be filled with MI samples in test pair 1, then MVD samples in test pair2
                struct CapturedBits {
                    uint32_t vBits = 0;
                    uint32_t iBits = 0;

                    void SetMVD(int ch) {
                        if (ch > 0) {
                            vBits |= (0x1 << (ch - 1));
                            }
                    }
                    void SetMI (int ch) {
                        if (ch > 0) {
                            iBits |= (0x1 << (ch - 1));
                            }
                    }
                    bool HasMVD(int ch) const {
                        return (ch > 0) ? ((vBits >> (ch - 1)) & 0x1) : false;
                    }
                    bool HasMI(int ch) const {
                        return (ch > 0) ? ((iBits >> (ch - 1)) & 0x1) : false;
                    }
                    bool AllMvdMiIndependent() const {
                        return !(vBits & iBits);
                    }
                } capturedBits;

                if (isMVD && isPair) { // traverse each VI_MEASURE_I_VIDFF pair to find out mix captured channels
                    // MI samples would be loaded in first measurement, then MVD samples in second measurement
                    // however DDR keeps captured sample pair in {MVD, MI} order
                    // we have to know mix captured channels info to prepare captured data layout properly in data-load loop
                    int maxChannel = 0;
                    measPinIter = segMeasPins.Begin();
                    refPinIter  = segRefPins.Begin();
                    while (!measPinIter.End()) {
                        const Core::ResourceItem &ctrlRsrc(findControlRsrc(measPinIter, refPinIter));
                        const Core::ResourceItem &measRsrc(measPinIter->GetTesterBusResourceItem());
                        const int mvdChannel = VI100ConfigSupport::getRelChannelId(ctrlRsrc);
                        const int miChannel  = VI100ConfigSupport::getRelChannelId(measRsrc);
                        if (IsDev) {
                            VERBOSE_TEXT(fprintf(stdout, "[debug] mvdChannel: %d, miChannel: %d\n", mvdChannel, miChannel));
                        }

                        capturedBits.SetMVD(mvdChannel);
                        capturedBits.SetMI(miChannel);
                        // consider ganging
                        {
                            const int gangFactor = ChannelGangMgr::GetReference().GetGangMultiplier(measRsrc);
                            const auto &vectGangOffset = ChannelGangMgr::GetReference().GetGangOffsetList(gangFactor);
                            const unsigned size = vectGangOffset.size();
                            for (unsigned idx = 0; idx < size; ++idx) {
                                const int slaveChannel = miChannel + vectGangOffset[idx];
                                capturedBits.SetMI(slaveChannel);
                            }
                        }
                        ++measPinIter;
                        ++refPinIter;

                        maxChannel = std::max(maxChannel, mvdChannel);
                        maxChannel = std::max(maxChannel, miChannel);
                    }

                    if (IsDev) {
                        for (unsigned i = 1; i <= maxChannel; ++i) {
                            VERBOSE_TEXT(fprintf(stdout, "[debug] VI100CaptureMemory::Write(), capturedBits, channel: %d, hasMVD: %d, hasMI: %d\n",
                                                i, capturedBits.HasMVD(i), capturedBits.HasMI(i)));
                        }
                    }
                }

                std::map<int, unsigned> rsrcItemToPrevCountMap;
                measPinIter = segMeasPins.Begin();
                refPinIter  = segRefPins.Begin();
                while (!measPinIter.End()) {
                    if (IsDev) {
                        const char *measName(measPinIter->GetPinName());
                        const char *refName(refPinIter.End() ? "<empty>" : refPinIter->GetPinName());
                        VERBOSE_TEXT(fprintf(stdout, "[debug] VI100CaptureMemory::Write(), measName: %s, refName: %s\n", measName, refName));
                    }
                    const Core::ResourceItem &ctrlRsrc(findControlRsrc(measPinIter, refPinIter));
                    const int channel = VI100ConfigSupport::getRelChannelId(ctrlRsrc);
                    const unsigned pinIndex = measPinIter->GetPinIndex();
                    const unsigned slot = measPinIter->GetBoardSlot();
                    const SITE site(measPinIter->GetSite());

                    const IntS1D &integersS1D(integers[pinIndex][site]);
                    const unsigned numIntegers = integersS1D.GetSize();
                    const unsigned numOrigin = numOrigins[pinIndex][site];
                    const int *ptrInteger = nullptr;
                    const int *ptrIntegerEnd = nullptr;
                    integersS1D.GetPointers(ptrInteger, ptrIntegerEnd);

                    const unsigned ddrChanDepth = reg.read(DDR_CH_OFFSET);
                    const unsigned loadLimit = (isPair ? (ddrChanDepth / 2) : ddrChanDepth) - 1;
                    unsigned loadCount = isPair ? (numOrigin / 2) : numOrigin;
                    if (loadCount > loadLimit) {
                        loadCount = loadLimit; // DBG_SCRATCH cannot larger than storage size per channel
                    }
                    const int rsrcNum(ctrlRsrc.getRsrcNum());
                    const Core::ResourceItem &measRsrc(measPinIter->GetTesterBusResourceItem());
                    const int measRsrcNum(measRsrc.getRsrcNum());
                    if (isPair && measRsrcNum != rsrcNum && rsrcItemToPrevCountMap.find(measRsrcNum) == rsrcItemToPrevCountMap.end()) {
                        // first write to measChannel's count for MI which is not the same one as ctrlRsrc
                        rsrcItemToPrevCountMap.emplace(std::make_pair(measRsrcNum, loadCount));
                        reg.setResource(measRsrc);
                        reg.write(DBG_SCRATCH, loadCount);
                        // std::cout << __FILE__ << ", " << __LINE__ << ": reg.write(DBG_SCRATCH @ rsrc " << measRsrc << " loadCount " << loadCount << std::endl;
                    }

                    if (rsrcItemToPrevCountMap.find(rsrcNum) == rsrcItemToPrevCountMap.end()) {
                        // first write
                        rsrcItemToPrevCountMap.emplace(std::make_pair(rsrcNum, loadCount));
                        reg.setResource(ctrlRsrc);
                        reg.write(DBG_SCRATCH, loadCount);
                        // std::cout << __FILE__ << ", " << __LINE__ << ": reg.write(DBG_SCRATCH @ rsrc " << ctrlRsrc << " loadCount " << loadCount << std::endl;
                        // if (isMI) {
                        //     const int gangFactor = ChannelGangMgr::GetReference().GetGangMultiplier(ctrlRsrc);
                        //     const auto &vectGangOffset = ChannelGangMgr::GetReference().GetGangOffsetList(gangFactor);
                        //     const unsigned size = vectGangOffset.size();
                        //     for (unsigned idx = 0; idx < size; ++idx) {
                        //         const Core::ResourceItem &slaveRsrc = VI100ConfigSupport::getChannelOffsetRsrcItem(measRsrc, vectGangOffset[idx]);
                        //         reg.setResource(slaveRsrc);
                        //         reg.write(DBG_SCRATCH, loadCount);
                        //         std::cout << __FILE__ << ", " << __LINE__ << ": reg.write(DBG_SCRATCH @ rsrc " << slaveRsrc << " loadCount " << loadCount << std::endl;
                        //     }
                        // }
                    }

                    if (isMI) {
                        const int gangFactor = ChannelGangMgr::GetReference().GetGangMultiplier(measRsrc);
                        const auto &vectGangOffset = ChannelGangMgr::GetReference().GetGangOffsetList(gangFactor);
                        const unsigned size = vectGangOffset.size();
                        for (unsigned idx = 0; idx < size; ++idx) {
                            const Core::ResourceItem &slaveRsrc = VI100ConfigSupport::getChannelOffsetRsrcItem(measRsrc, vectGangOffset[idx]);
                            reg.setResource(slaveRsrc);
                            reg.write(DBG_SCRATCH, loadCount);
                            // std::cout << __FILE__ << ", " << __LINE__ << ": reg.write(DBG_SCRATCH @ rsrc " << slaveRsrc << " loadCount " << loadCount << std::endl;
                        }
                        // for (int chanOffset = 1; chanOffset < gangFactor; ++chanOffset) {
                        //     const Core::ResourceItem &slaveRsrc = VI100ConfigSupport::getChannelOffsetRsrcItem(measRsrc, chanOffset);
                        //     reg.setResource(slaveRsrc);
                        //     reg.write(DBG_SCRATCH, loadCount);
                        //     // std::cout << __FILE__ << ", " << __LINE__ << ": reg.write(DBG_SCRATCH @ rsrc " << slaveRsrc << " loadCount " << loadCount << std::endl;
                        // }
                    }

                    if (numIntegers == 0) { continue; } // empty initialized data

                    sizeData = (numIntegers <= (isPair ? (loadLimit * 2) : loadLimit)) ? numIntegers : loadLimit;
                    loadData.resize(sizeData + 1); // plus one entry for header
                    int *ptrData = loadData.getBuffer();

                    ptrData[0] = SimHeader; // tell driver we are in simulation
                    ++ptrData; // begin from first sample

                    for (unsigned idx = 0; idx < sizeData;) {
                        ptrData[idx] = ptrInteger[idx];
                        ++idx;

                        if (isPair) {
                            ptrData[idx] = ptrInteger[idx];
                            ++idx;
                        }
                    }

                    auto fillMIChannels = [&](const int skipChannel) {
                        const Core::ResourceItem &measRsrc(measPinIter->GetTesterBusResourceItem());
                        const int gangFactor = ChannelGangMgr::GetReference().GetGangMultiplier(measRsrc);

                        if (!isMI) {
                            return; // no MI samples, life is easy
                        }

                        const int measChannel = VI100ConfigSupport::getRelChannelId(measRsrc);
                        const auto &vectGangOffset = ChannelGangMgr::GetReference().GetGangOffsetList(gangFactor);
                        const unsigned size = vectGangOffset.size();
                        if (IsDev) {
                            VERBOSE_TEXT(fprintf(stdout, "[debug] VI100CaptureMemory::Write()::fillMIChannels, skipChannel: %d, measChannel: %d, gangFactor: %d\n",
                                    skipChannel, measChannel, gangFactor));
                        }

                        if (isPair) {
                            // for VI_MEASURE_V_I and VI_MEASURE_I_VDIFF, load (header + MI values) to other ganged channels
                            const unsigned sizeDataI = sizeData / 2;
                            Cosmos::ArrayOfInt loadDataI(sizeDataI + 1);
                            int *ptrDataI = loadDataI.getBuffer();

                            ptrDataI[0] = SimHeader; // tell driver we are in simulation
                            ++ptrDataI;
                            for (unsigned idx = 0; idx < sizeDataI; ++idx) {
                                ptrDataI[idx] = ptrInteger[idx * 2 + 1]; // copy current samples only
                            }

                            for (unsigned idx = 0; idx < size; ++idx) {
                                const int loadChannel = measChannel + vectGangOffset[idx];
                                if (loadChannel == skipChannel) {
                                    continue; // skipChannel has captured samples loadded
                                }

                                if (IsDev) {
                                    VERBOSE_TEXT(fprintf(stdout, "[debug] VI100CaptureMemory::Write()::fillMIChannels, loadChannel: %d, sizeDataI: %d\n", loadChannel, sizeDataI));
                                }

                                if (isMVD) {
                                    Core::ResourceItem const& loadRsrc = VI100ConfigSupport::getChannelOffsetRsrcItem(measRsrc, vectGangOffset[idx]);

                                    // we are handling VI_MEASURE_I_VDIFF, and MVD samples are loaded to skipChannel
                                    if (capturedBits.HasMVD(loadChannel)) {
                                        // channel contains previous MVD samples
                                        if (IsDev) {
                                            VERBOSE_TEXT(fprintf(stdout, "[debug] write interleaved MI samples to channel: %d\n", loadChannel));
                                        }
                                        Cosmos::ArrayOfInt mixedData(loadData);
                                        int *ptrMixedData = mixedData.getBuffer();
                                        ptrMixedData[0] = SimHeader; // tell driver we are in simulation
                                        ++ptrMixedData; // begin from first sample

                                        reg.setResource(loadRsrc);
                                        const unsigned prevCount = reg.read(DBG_SCRATCH);

                                        if (loadCount > prevCount) {
                                            reg.write(DBG_SCRATCH, loadCount); // use bigger one since we do not wish to miss MI samples
                                            // std::cout << __FILE__ << ", " << __LINE__ << ": reg.write(DBG_SCRATCH @ rsrc " << loadRsrc << " loadCount " << loadCount << std::endl;
                                        }

                                        const unsigned aligned = isSimMode ? (sizeData + 1): ddrChanDepth;
                                        const unsigned addr = ((loadChannel - 1) % LTXC::PHX_VI100::MAX_CHANNELS_PER_SEGMENT) * aligned;
                                        Cosmos::ArrayOfInt readData(aligned);
                                        int *ptrReadData = readData.getBuffer() + 1; // begin from first sample
                                        reg.setResource(segIter.getFirstResourceItem());
                                        reg.write(DDRDAT_P, addr);
                                        reg.dmaRead(DDRDAT, readData);

                                        for (unsigned idx = 0; idx < (aligned - 1); ++idx) {
                                            if (idx % 2) {
                                                ptrMixedData[idx] = ptrInteger[idx]; // copy MI samples from encoded integer array
                                            } else {
                                                ptrMixedData[idx] = ptrReadData[idx]; // copy MVD samples from read data
                                            }
                                        }
                                        LoadData(loadChannel, sizeData + 1, ddrChanDepth, mixedData, reg);
                                    } else {
                                        if (loadChannel == measChannel) {
                                            reg.setResource(loadRsrc);
                                            reg.write(DBG_SCRATCH, loadCount); // set master channel only
                                            // std::cout << __FILE__ << ", " << __LINE__ << ": reg.write(DBG_SCRATCH @ rsrc " << loadRsrc << " loadCount " << loadCount << std::endl;
                                        }
                                        const unsigned sizeSim(capturedBits.AllMvdMiIndependent() ? loadDataI.size() : sizeData + 1);
                                        LoadData(loadChannel, sizeSim, ddrChanDepth, loadDataI, reg);
                                    }
                                } else {
                                    LoadData(loadChannel, sizeData + 1, ddrChanDepth, loadDataI, reg);
                                }
                            }
                        } else {
                            for (unsigned idx = 0; idx < size; ++idx) {
                                const int loadChannel = measChannel + vectGangOffset[idx];
                                // std::cout << __FILE__ << ", " << __LINE__ << ": idx " << idx << std::endl;
                                // std::cout << __FILE__ << ", " << __LINE__ << ": measChannel " << measChannel << std::endl;
                                // std::cout << __FILE__ << ", " << __LINE__ << ": loadChannel " << loadChannel << std::endl;
                                if (loadChannel == skipChannel) {
                                    // std::cout << __FILE__ << ", " << __LINE__ << ": loadChannel == skipChannel " << skipChannel << std::endl;
                                    continue; // skipChannel has captured samples loadded
                                }

                                if (IsDev) {
                                    VERBOSE_TEXT(fprintf(stdout, "[debug] VI100CaptureMemory::Write()::fillMIChannels, loadChannel: %d, sizeData: %d\n", loadChannel, sizeData));
                                }
                                LoadData(loadChannel, sizeData + 1, ddrChanDepth, loadData, reg);
                            }
                        }
                    };

                    // copy/paste master channel values to slave channels
                    if (!isMVD) { // single-end measurement
                        reg.setResource(segIter.getFirstResourceItem());
                        const unsigned ddrChanDepth = reg.read(DDR_CH_OFFSET);
                        // for simulation, data layout is the same with what driver received from FW
                        LoadData(channel, sizeData + 1, ddrChanDepth, loadData, reg);
                        // for ganged channel, load slave channels with the same values
                        const int gangFactor = ChannelGangMgr::GetReference().GetGangMultiplier(ctrlRsrc);
                        fillMIChannels(channel);
                    } else { // differential measurement
                        if (IsDev) {
                            const int gangFactor = ChannelGangMgr::GetReference().GetGangMultiplier(ctrlRsrc);
                            VERBOSE_TEXT(fprintf(stdout, "[debug] VI100CaptureMemory::Write(), MVD channel: %d, gangFactor: %d\n", channel, gangFactor));
                        }

                        // consider VI_MEASURE_I_VDIFF with high channel as measPin, low channel as refPin
                        // MVD samples would be loaded to low channel (refPin), while MI samples would be
                        // loaded to high channel (measPin)
                        const Core::ResourceItem &measRsrc(measPinIter->GetTesterBusResourceItem());
                        const int measChannel = VI100ConfigSupport::getRelChannelId(measRsrc);
                        // if refPin is ganged, last slave channel of refPin to be control channel
                        // ex: {3,4} vs {1,2}, MVD: {2}, MI: {3,4}, measPin master channel: {3}, refPin master channel: {1}
                        // ex: {3,4} vs {1}  , MVD: {1}, MI: {3,4}, measPin master channel: {3}, refPin master channel: {1}
                        // measRsrc != ctrlRsrc And ctrlRsrc's master != measRsrc
                        if (isPair && (measChannel != channel) && measChannel != VI100ConfigSupport::getRelChannelId(ChannelGangMgr::GetReference().GetMasterResourceItem(ctrlRsrc))) {
                            // MVD samples at reference pin, MI samples at user pins
                            const unsigned sizeDataMVD = sizeData / 2;
                            Cosmos::ArrayOfInt loadDataMVD(sizeDataMVD + 1);
                            int *ptrDataMVD = loadDataMVD.getBuffer();

                            ptrDataMVD[0] = SimHeader; // tell driver we are in simulation
                            ++ptrDataMVD;
                            for (unsigned idx = 0; idx < sizeDataMVD; ++idx) {
                                ptrDataMVD[idx] = ptrInteger[idx * 2]; // copy differential voltage samples only
                            }

                            if (capturedBits.HasMI(channel)) {
                                // channel contains previous MI samples
                                if (IsDev) {
                                    VERBOSE_TEXT(fprintf(stdout, "[debug] write interleaved MVD samples to channel: %d\n", channel));
                                }
                                Cosmos::ArrayOfInt mixedData(loadData);
                                int *ptrMixedData = mixedData.getBuffer();
                                ptrMixedData[0] = SimHeader; // tell driver we are in simulation
                                ++ptrMixedData; // begin from first sample

                                const int rsrcNum(ctrlRsrc.getRsrcNum());
                                auto it(rsrcItemToPrevCountMap.find(rsrcNum));
                                unsigned prevCount = 0;
                                reg.setResource(ctrlRsrc);
                                if (it != rsrcItemToPrevCountMap.end()) {
                                    // update
                                    prevCount = it->second;
                                    it->second = std::max(prevCount, loadCount);
                                }

                                if (loadCount != prevCount) {
                                    reg.write(DBG_SCRATCH, it->second); // use bigger one since we do not want to miss MI samples
                                    // std::cout << __FILE__ << ", " << __LINE__ << ": reg.write(DBG_SCRATCH @ rsrc " << ctrlRsrc << " loadCount " << loadCount << std::endl;
                                }

                                const unsigned prevDataSize = prevCount * 2;
                                const unsigned aligned = isSimMode ? (sizeData + 1): ddrChanDepth;
                                const unsigned addr = ((channel - 1) % LTXC::PHX_VI100::MAX_CHANNELS_PER_SEGMENT) * aligned;
                                Cosmos::ArrayOfInt readData(aligned);
                                int *ptrReadData = readData.getBuffer() + 1; // begin from first sample
                                reg.setResource(segIter.getFirstResourceItem());
                                reg.write(DDRDAT_P, addr);
                                reg.dmaRead(DDRDAT, readData);

                                for (unsigned idx = 0; idx < (aligned - 1); ++idx) {
                                    if (idx % 2) {
                                        ptrMixedData[idx] = ptrReadData[idx]; // copy MI samples from read data
                                    } else {
                                        ptrMixedData[idx] = ptrInteger[idx]; // copy MVD samples from encoded integer array
                                    }
                                }
                                LoadData(channel, sizeData + 1, ddrChanDepth, mixedData, reg);
                            } else {
                                // load MVD samples to control channel
                                const unsigned sizeSim(capturedBits.AllMvdMiIndependent() ? loadDataMVD.size() : sizeData + 1);
                                LoadData(channel, sizeSim, ddrChanDepth, loadDataMVD, reg);
                            }
                            fillMIChannels(channel);
                        } else {
                            // load MVD & values to control channel
                            LoadData(channel, sizeData + 1, ddrChanDepth, loadData, reg);
                            fillMIChannels(channel);
                        }
                    }

                    ++measPinIter;
                    ++refPinIter;
                }

                // dump capture memory contents to /tmp/file
                if (IsDev && (maxChannel > 0)) {
                    static unsigned runCounter = 0;
                    char rptFile[512];
                    char binFile[512];
                    if ((sprintf(rptFile, "/tmp/captured_slot%02d_run%d.rpt", segIter->getSlotId(), runCounter) > 0) &&
                        (sprintf(binFile, "/tmp/captured_slot%02d_run%d.bin", segIter->getSlotId(), runCounter) > 0) ) {
                        FILE *fpRPT = fopen(rptFile, "wb");
                        FILE *fpBIN = fopen(binFile, "wb");

                        const Core::ResourceItemList &itemList = segMeasPins.GetFilteredTesterBusResource().getInstrument().getResourceItemList();
                        const Core::ResourceItem &firstRsrc = *itemList[1]; // use itemList[1] since itemList[0] is non-pin resource
                        const int firstChannel = VI100ConfigSupport::getRelChannelId(firstRsrc);

                        fprintf(fpRPT, "maxChannel: %d, numAligned: %d, firstChannel: %d\n", maxChannel, numAligned, firstChannel);
                        const unsigned numChannels = maxChannel;
                        fwrite(&numChannels, sizeof(numChannels), 1, fpBIN);
                        Cosmos::ArrayOfInt data(numAligned); // contains header
                        int *ptrData = data.getBuffer();

                        reg.setResource(segIter.getFirstResourceItem());
                        for (unsigned channel = firstChannel; channel <= maxChannel; ++channel) {
                            const Core::ResourceItem &loadRsrc = VI100ConfigSupport::getChannelOffsetRsrcItem(firstRsrc, channel - firstChannel);
                            unsigned addr = ((channel - 1) % LTXC::PHX_VI100::MAX_CHANNELS_PER_SEGMENT) * numAligned;

                            reg.write(DDRDAT_P, addr);
                            reg.dmaRead(DDRDAT, data);
                            for (unsigned i = 0; i < numAligned; ++i) {
                                fprintf(fpRPT, "channel: %2d, data[%4d]: 0x%08X\n", channel, i, ptrData[i]);
                            }
                            fprintf(fpRPT, "\n");
                            fwrite(ptrData, sizeof(int), numAligned, fpBIN);
                        }
                        fclose(fpRPT);
                        fclose(fpBIN);
                    }
                    ++runCounter;
                }
            }

            return true;
        }
    };

    //----------------------------------------------------------------------------
    // EUT-used MVD force value sequence generator
    class VI100MVDSequence {
        public:
            enum { IsDev = 0, ResultLog = 0 }; // enable to show logs and result logs
            typedef std::vector<double> DoubleVector;
            typedef std::vector<FloatM1D> DataVector; // same with class VI100CaptureMemory

        protected:
            void SetValue(FloatM1D &valueM1D, const unsigned idx, const FloatM &valueM) {
                if (valueM1D[idx] != valueM) {
                    valueM1D.SetValue(idx, valueM);
                }
            }

            void SetValue(FloatM1D &valueM1D, const unsigned idx, const double value) {
                SetValue(valueM1D, idx, FloatM(value));
            }

            void SetValue(FloatS1DRef &valueS1D, const unsigned idx, const double value) {
                double *ptrValue = nullptr, *ptrValueEnd = nullptr;
                valueS1D.GetPointers(ptrValue, ptrValueEnd);
                ptrValue[idx] = value;
            }

            void PrintResult()
            {
                if (!ResultLog) {
                    return;
                }

                utl_IPinML iforcePins(UTL_GetInternalPinML(forcePins));
                for (utl_IPinMLIter pinIter = iforcePins.Begin(); !pinIter.End(); ++pinIter) {
                    const utl_PinSRec &pinSRec = *pinIter;
                    const SITE site = pinSRec.GetSite();
                    const int forcePinIdx = pinSRec.GetPinIndex();
                    const int measPinIdx  = measLowPins.Find(forcePins[forcePinIdx]);
                    if (measPinIdx > -1) {
                        std::cout << "[VI100MVDSequence_PrintResult]"
                            << "Pin " << std::string(pinSRec.GetResourceName())
                            << ", forceVal " << valueM1D[site][forcePinIdx]
                            << ", measPinIdx " << measPinIdx
                            << ", diff " << diffM1D[site][measPinIdx]
                            << std::endl;
                    }
                    else {
                        std::cout << "[VI100MVDSequence_PrintResult]"
                            << "Pin " << std::string(pinSRec.GetResourceName())
                            << ", forceVal " << valueM1D[site][forcePinIdx]
                            << std::endl;
                    }
                }
            }

            void DetermineForceValues(const FloatM beginM)
            {
                using namespace LTXC::VI100_SUP_LIB;
                utl_IPinML iforcePins(UTL_GetInternalPinML(forcePins));
                for (Core::SegmentRsrcIter segIter(iforcePins.GetFilteredTesterBusResource()); !segIter.atEnd(); ++segIter) {
                    std::bitset<LTXC::PHX_VI100::MAX_CHANNELS_PER_SEGMENT + 1> processedChan; // Reserve 1 extra channel to prevent out-of-bounds access from invalid input
                    std::vector<double> chanForceVals(LTXC::PHX_VI100::MAX_CHANNELS_PER_SEGMENT + 1, 0); // Reserve 1 extra channel to prevent out-of-bounds access from invalid input
                    utl_IPinML segForcePins(iforcePins);
                    segForcePins.FilterToTesterBusRsrc(*segIter);
                    for (utl_IPinMLIter pinIter = segForcePins.Begin(); !pinIter.End(); ++pinIter) {
                        const utl_PinSRec& pinSRec = *pinIter;
                        const SITE site = pinSRec.GetSite();
                        const int channel = pinSRec.GetBoardChannel() % LTXC::PHX_VI100::MAX_CHANNELS_PER_SEGMENT;
                        const int pinIdx = pinSRec.GetPinIndex();

                        // if not adjacent to previous processed channel
                        if (channel < 1 || !processedChan[channel - 1]) {
                            chanForceVals[channel] = beginM[site];
                        }

                        // get current channel's force value
                        valueM1D[site][pinIdx] = chanForceVals[channel];

                        // calculate and keep next channel's force value (will update to valueM1D later)
                        const int measLowPinIdx  = measLowPins.Find(forcePins[pinIdx]);
                        // std::cout << __FILE__ << ", " << __LINE__
                        //     << ": forcePins[pinIdx] " << forcePins[pinIdx]
                        //     << ", measLowPinIdx " << measLowPinIdx
                        //     << ", pinIdx " << pinIdx
                        //     << ", valueM1D.GetSize() " << valueM1D.GetSize()
                        //     << std::endl;
                        if (measLowPinIdx < 0) {
                            continue;
                        }

                        const Core::ResourceItem &rsrcItem(pinSRec.GetTesterBusResourceItem());
                        const int& gangFactor(ChannelGangMgr::GetReference().GetGangMultiplier(rsrcItem));
                        const auto &vectGangOffset(ChannelGangMgr::GetReference().GetGangOffsetList(gangFactor));
                        const int lastSlaveChannel(channel + vectGangOffset[vectGangOffset.size() - 1]);
                        const int nextChannel(lastSlaveChannel + 1);
                        processedChan[lastSlaveChannel] = true;
                        if (parallelGanged) {
                            chanForceVals[lastSlaveChannel] = chanForceVals[channel];
                        }
                        chanForceVals[nextChannel] = chanForceVals[lastSlaveChannel] + diffM1D[site][measLowPinIdx];

                        // std::cout << __FILE__ << ", " << __LINE__
                        //     << ": channel " << channel
                        //     << ", lastSlaveChannel " << lastSlaveChannel
                        //     << ", nextChannel " << nextChannel
                        //     << ", chanForceVals[channel] " << chanForceVals[channel]
                        //     << ", chanForceVals[lastSlaveChannel] " << chanForceVals[lastSlaveChannel]
                        //     << ", diffM1D[site][measLowPinIdx] " << diffM1D[site][measLowPinIdx]
                        //     << ", chanForceVals[nextChannel] " << chanForceVals[nextChannel]
                        //     << std::endl;
                    }
                }

                PrintResult();
            }

            void DetermineForceValuesWithConstraints(FloatM beginM, const double forceVMin, const double forceVMax)
            {
                using namespace LTXC::VI100_SUP_LIB;
                // restrict generated value in range [forceVMin, forceVMax]
                beginM = MATH.Max(beginM, FloatM(forceVMin));
                beginM = MATH.Min(beginM, FloatM(forceVMax));

                // std::cout << __FILE__ << ", " << __LINE__
                //     << ", LTXC::PHX_VI100::MAX_CHANNELS_PER_SEGMENT " << LTXC::PHX_VI100::MAX_CHANNELS_PER_SEGMENT
                //     << std::endl;
                utl_IPinML iforcePins(UTL_GetInternalPinML(forcePins));
                for (Core::SegmentRsrcIter segIter(iforcePins.GetFilteredTesterBusResource()); !segIter.atEnd(); ++segIter) {
                    std::bitset<LTXC::PHX_VI100::MAX_CHANNELS_PER_SEGMENT + 1> processedChan; // Reserve 1 extra channel to prevent out-of-bounds access from invalid input
                    std::vector<double> chanForceVals(LTXC::PHX_VI100::MAX_CHANNELS_PER_SEGMENT + 1, 0); // Reserve 1 extra channel to prevent out-of-bounds access from invalid input
                    utl_IPinML segForcePins(iforcePins);
                    segForcePins.FilterToTesterBusRsrc(*segIter);
                    for (utl_IPinMLIter pinIter = segForcePins.Begin(); !pinIter.End(); ++pinIter) {
                        const utl_PinSRec& pinSRec = *pinIter;
                        const SITE site = pinSRec.GetSite();
                        const int channel = pinSRec.GetBoardChannel() % LTXC::PHX_VI100::MAX_CHANNELS_PER_SEGMENT;
                        const int pinIdx = pinSRec.GetPinIndex();

                        // if not adjacent to previous processed channel
                        if (channel < 1 || !processedChan[channel - 1]) {
                            chanForceVals[channel] = beginM[site];
                        }

                        // get current channel's force value
                        valueM1D[site][pinIdx] = chanForceVals[channel];

                        // calculate and keep next channel's force value (will update to valueM1D later)
                        const int measLowPinIdx  = measLowPins.Find(forcePins[pinIdx]);
                        // std::cout << __FILE__ << ", " << __LINE__
                        //     << ": forcePins[pinIdx] " << forcePins[pinIdx]
                        //     << ", measLowPinIdx " << measLowPinIdx
                        //     << ", channel " << channel
                        //     << ", pinIdx " << pinIdx
                        //     << ", valueM1D.GetSize() " << valueM1D.GetSize()
                        //     << std::endl;
                        if (measLowPinIdx < 0) {
                            continue;
                        }

                        const Core::ResourceItem &rsrcItem(pinSRec.GetTesterBusResourceItem());
                        const int& gangFactor(ChannelGangMgr::GetReference().GetGangMultiplier(rsrcItem));
                        const auto &vectGangOffset(ChannelGangMgr::GetReference().GetGangOffsetList(gangFactor));
                        const int lastSlaveChannel(channel + vectGangOffset[vectGangOffset.size() - 1]);
                        const int nextChannel(lastSlaveChannel + 1);
                        processedChan[lastSlaveChannel] = true;
                        if (parallelGanged) {
                            chanForceVals[lastSlaveChannel] = chanForceVals[channel];
                        }

                        chanForceVals[nextChannel] = chanForceVals[lastSlaveChannel] + diffM1D[site][measLowPinIdx];
                        if (chanForceVals[nextChannel] < forceVMin) {
                            chanForceVals[nextChannel] = forceVMin;
                            diffM1D[site][measLowPinIdx] = chanForceVals[nextChannel] - chanForceVals[lastSlaveChannel];
                        }
                        else if (chanForceVals[nextChannel] > forceVMax) {
                            chanForceVals[nextChannel] = forceVMax;
                            diffM1D[site][measLowPinIdx] = chanForceVals[nextChannel] - chanForceVals[lastSlaveChannel];
                        }

                        // std::cout << __FILE__ << ", " << __LINE__
                        //     << ": channel " << channel
                        //     << ", lastSlaveChannel " << lastSlaveChannel
                        //     << ", nextChannel " << nextChannel
                        //     << ", chanForceVals[channel] " << chanForceVals[channel]
                        //     << ", chanForceVals[lastSlaveChannel] " << chanForceVals[lastSlaveChannel]
                        //     << ", diffM1D[site][measLowPinIdx] " << diffM1D[site][measLowPinIdx]
                        //     << ", chanForceVals[nextChannel] " << chanForceVals[nextChannel]
                        //     << std::endl;
                    }
                }

                PrintResult();
            }

        protected:
            const PinML& forcePins;
            const PinML& measLowPins;
            FloatM1D valueM1D; // force values
            FloatM1D diffM1D;  // differential values
            const bool parallelGanged;

        public:
            // generate Vdiff pattern from given beginning and single diff value
            // generated sequence would be {begin, begin+diff*1, beginV+diff*2, ...}
            VI100MVDSequence(const PinML& forcePins, const PinML& measLowPins, const double begin, const double diff, const bool parallelGanged = false)
                : forcePins(forcePins), measLowPins(measLowPins), valueM1D(forcePins.GetNumPins(), begin), diffM1D(measLowPins.GetNumPins(), diff), parallelGanged(parallelGanged)
            {
                DetermineForceValues(begin);
            }

            // generate Vdiff pattern from given beginning begin value and circular diff sequence
            // generated sequence would be {begin, begin+diff*1, beginV+diff*2, ...}
            VI100MVDSequence(const PinML& forcePins, const PinML& measLowPins, const double begin, const DoubleVector &diffs, const bool parallelGanged = false)
                : forcePins(forcePins), measLowPins(measLowPins), valueM1D(forcePins.GetNumPins(), begin), diffM1D(measLowPins.GetNumPins(), 0), parallelGanged(parallelGanged)
            {
                const unsigned sizeDiffs = diffs.size();
                const unsigned sizeDiffM1D = diffM1D.GetSize();
                for (unsigned i = 0; i < sizeDiffM1D; ++i) {
                    diffM1D.SetValue(i, diffs[i % sizeDiffs]);
                }

                DetermineForceValues(begin);
            }

            // generate Vdiff pattern from given [forceVMin, forceVMax] limitation, beginning and diff values
            // generated sequence would be {beginV, (beginV)+diffV1, (beginV+diffV1)+diffV2, ...}
            VI100MVDSequence(const PinML& forcePins, const PinML& measLowPins, const double forceVMin, const double forceVMax, double begin, const DoubleVector &diffs, const bool parallelGanged = false)
                : forcePins(forcePins), measLowPins(measLowPins), valueM1D(forcePins.GetNumPins(), begin), diffM1D(measLowPins.GetNumPins(), 0), parallelGanged(parallelGanged)
            {
                const unsigned sizeDiffs = diffs.size();
                const unsigned sizeDiffM1D = diffM1D.GetSize();
                for (unsigned i = 0; i < sizeDiffM1D; ++i) {
                    diffM1D.SetValue(i, diffs[i % sizeDiffs]);
                }

                DetermineForceValuesWithConstraints(begin, forceVMin, forceVMax);
            }

            VI100MVDSequence(const PinML& forcePins, const PinML& measLowPins, const double forceVMin, const double forceVMax, FloatM begin, const FloatM1D &userDiffM1D, const bool parallelGanged = false)
                : forcePins(forcePins), measLowPins(measLowPins), valueM1D(forcePins.GetNumPins(), begin), diffM1D(userDiffM1D), parallelGanged(parallelGanged)
            {
                DetermineForceValuesWithConstraints(begin, forceVMin, forceVMax);
            }

            // generate 'numValues' values of Vdiff sequence in range [forceVMin, forceVMax],
            // if 'ascending' true, sequence would be {forceVMin, forceVMin+diff*1, forceVMin+diff*2, ...}
            // if 'ascending' false, sequence would be {forceVMax, forceVMax-diff*1, forceVMax-diff*2, ...}
            // where the value 'diff' is a selected Vdiff value such that generated sequence would not out of range [forceVMin, forceVMax]
            // 'diff' value can be computed with expression: min((forceVMax - forceVMin) / (numValues - 1), userDiff)
            // consider below example:
            //    VI100MVDSequence sequence1(10, 0,  9, 2, true); // userDiff would exceed given range [0, 9]
            //    VI100MVDSequence sequence2(10, 0, 25, 2, true); // userDiff is OK
            // sequence1 would be {0,1,2,...,9}, while sequence2 would be {0,2,4,...,18}
            VI100MVDSequence(const PinML& forcePins, const PinML& measLowPins, const double forceVMin, const double forceVMax, const double userDiff, const bool ascending = true, const bool parallelGanged = false)
                : forcePins(forcePins), measLowPins(measLowPins), valueM1D(forcePins.GetNumPins(), 0), diffM1D(measLowPins.GetNumPins(), (ascending ? std::fabs(userDiff) : -std::fabs(userDiff))), parallelGanged(parallelGanged)
            {
                const double begin(ascending ? forceVMin : forceVMax);
                DetermineForceValuesWithConstraints(begin, forceVMin, forceVMax);
            }

        public:
            const FloatM1D &GetValues() const { return valueM1D; }
            const FloatM1D &GetDiffs() const { return diffM1D; }

            // get samples for capture memory load
            DataVector GetSamples(unsigned numSamples, unsigned avgCount) const {
                DataVector samples;
                const FloatM1D &diffs(GetDiffs());
                const unsigned numDiffs = diffs.GetSize();

                for (unsigned i = 0; i < numDiffs; ++i) {
                    samples.push_back(FloatM1D(numSamples, diffs[i] * avgCount));
                }
                return samples;
            }

            // get samples for capture memory load
            DataVector GetSamples(const UnsignedS1D &samplesS1D, const UnsignedS1D &averageS1D) const {
                DataVector samples;
                const FloatM1D &diffs(GetDiffs());
                const unsigned numDiffs = std::min({diffs.GetSize(), samplesS1D.GetSize(), averageS1D.GetSize()});
                const unsigned *ptrSamples = nullptr;
                const unsigned *ptrSamplesEnd = nullptr;
                const unsigned *ptrAverage = nullptr;
                const unsigned *ptrAverageEnd = nullptr;
                samplesS1D.GetPointers(ptrSamples, ptrSamplesEnd);
                averageS1D.GetPointers(ptrAverage, ptrAverageEnd);

                for (unsigned i = 0; i < numDiffs; ++i) {
                    const FloatM &sampleM(diffs[i]);
                    FloatM1D sampleM1D(ptrSamples[i], sampleM * ptrAverage[i]);
                    if (IsDev) {
                        VERBOSE_TEXT(std::cout << "[debug] VI100MVDSequence, i: << " << i << ", samples.size(): " << samples.size() << ", average: " << ptrAverage[i]
                                               << ", sampleM: " << sampleM
                                               << ", sampleM1D: " << sampleM1D << "\n");
                    }
                    samples.push_back(sampleM1D);
                }
                return samples;
            }
    };

    //----------------------------------------------------------------------------
    // compose expected result from driver
    FloatM2D GetExpMeasureSamples(const PinML &pins, unsigned numSamples, const std::vector<FloatM1D> &data, double invalid, bool isSim = true) {
        FloatM2D results(pins.GetNumPins(), numSamples, invalid);

        unsigned num = data.size();
        for (unsigned i = 0; i < num; ++i) {
            const FloatM1D &values = data[i];

            if (values.GetSize() >= numSamples) {
                results.SetValue(i, values.Slice(0, numSamples - 1));
            } else {
                unsigned size = values.GetSize();
                for (unsigned j = 0; j < size; ++j) {
                    results.SetValue(i, j, values[j]);
                }
            }
        }
        return results;
    }

    //----------------------------------------------------------------------------
    void ClearDbgScratch(const PinML& pins)
    {
        using namespace LTXC::PHX_VI100::SEG1::VIC;

        constexpr unsigned cleanValue(0);
        Core::Register& reg(TesterBusIf().getThreadInfo().getHWContext().getRegister());
        utl_IPinML ipins(UTL_GetInternalPinML(pins));

        for (Core::SegmentRsrcIter segItr(ipins.GetFilteredTesterBusResource()); !segItr.atEnd(); ++segItr) {
            Core::SitelessHwResource rsrc(*segItr);
            VI100_SUP_LIB::ChannelGangMgr::GetReference().ExpandGangResource(rsrc);
            reg.setResource(rsrc);
            reg.write(DBG_SCRATCH, cleanValue);
            // std::cout << __FILE__ << ", " << __LINE__ << ": reg.write(DBG_SCRATCH, @ resource " << rsrc << " clean value " << cleanValue << std::endl;
        }
    }

    //----------------------------------------------------------------------------
    // Differential measure resource
    class DifferentialMeasureResource
    {
    public:
        // Self test
        static void SelfTestMixedGangChannels();

        // Constructor / destructor. The parameters pins, refPins, and measureType are the same meaning in the usage of differential measure API's.
        DifferentialMeasureResource(const PinML& pins, const PinML& refPins, const VI_MEASURE_TYPE measureType);
        ~DifferentialMeasureResource()
        {
        }

        // The instance of this class should never be copied.
        DifferentialMeasureResource(const DifferentialMeasureResource& that) = delete;
        DifferentialMeasureResource& operator=(const DifferentialMeasureResource& that) = delete;

        // For each site, pair, run callback to process the MVDIFF programmed resource.
        void ForEachMVDiffProgrammedResource(const std::function<void(const SITE&, const uint32_t&, const Core::SitelessHwResource&)>& callback) const
        {
            for (auto it : rsrcPairs) {
                if (!it.vdiffProgrammedRsrc.empty()) {
                    callback(it.site, it.pairIndex, it.vdiffProgrammedRsrc);
                }
            }
        }

        // For each site, pair, run callback to process the MVDIFF programmed resource.
        // callback(const SITE& site, const uint32_t& pairIndex, mvdiffResource)
        void ForEachPairResource(const std::function<void(const SITE&, const uint32_t&, const Core::SitelessHwResource&)>& callback) const
        {
            for (const auto& it : rsrcPairs) {
                if (ActiveSites >= it.site && !it.vdiffProgrammedRsrc.empty()) {
                    callback(it.site, it.pairIndex, it.vdiffProgrammedRsrc);
                }
            }
        }

        // For each site, pair, run callback to process the resources programmed as MI, MVDIFF, and both.
        // callback(const SITE& site, const uint32_t& pairIndex, miResource, mvdiffResource, mimvdiffResource)
        void ForEachPairResource(const std::function<void(const SITE&, const uint32_t&, const Core::SitelessHwResource&, const Core::SitelessHwResource&, const Core::SitelessHwResource&)>& callback) const
        {
            for (const auto& it : rsrcPairs) {
                if (ActiveSites >= it.site) {
                    callback(it.site, it.pairIndex, it.iProgrammedRsrc, it.vdiffProgrammedRsrc, it.ivdiffProgrammedRsrc);
                }
            }
        }

    private:
        // static vectors for gang offsets
        static constexpr unsigned maxGangFactor = 4;
        static const std::vector<int> gangOffsetLists[maxGangFactor + 1];
        static const unsigned gangOffsetListSizes[maxGangFactor + 1];

        // Each site, pair item to keep the programmed/non-programmed resource.
        struct ResourceOfDifferentialPair
        {
            const SITE site;
            const uint32_t pairIndex;
            Core::SitelessHwResource iProgrammedRsrc;
            Core::SitelessHwResource vdiffProgrammedRsrc;
            Core::SitelessHwResource ivdiffProgrammedRsrc;
            Core::SitelessHwResource nonProgrammedRsrc;
            ResourceOfDifferentialPair(const SITE site, const uint32_t pairIndex)
                : site(site), pairIndex(pairIndex)
            {
            }
        };
        std::vector<ResourceOfDifferentialPair> rsrcPairs;
        // Core::SitelessHwResource allMIVdiffProgrammedRsrc;

        // To determine the channel offsets from pins, including MVDIFF programmed and non-programmed channel offsets.
        static bool DetermineRsrcOffsets(const int chId, const int gangFactor, const int refChId, const int refGangFactor, int& mvdiffChOffset, std::vector<int>& nonProgrammedChOffsets);
        static bool DetermineRsrcOffsets(const int chId, const int gangFactor, const int refChId, const int refGangFactor, const bool mimvdiff, int& mvdiffChOffset, int& mimvdiffChOffset, std::vector<int>& miChOffsets, std::vector<int>& nonProgrammedChOffsets);
    };

    const std::vector<int> DifferentialMeasureResource::gangOffsetLists[DifferentialMeasureResource::maxGangFactor + 1] = {
        {}, // dummy
        VI100_SUP_LIB::ChannelGangMgr::GetReference().GetGangOffsetList(1),
        VI100_SUP_LIB::ChannelGangMgr::GetReference().GetGangOffsetList(2),
        VI100_SUP_LIB::ChannelGangMgr::GetReference().GetGangOffsetList(3),
        VI100_SUP_LIB::ChannelGangMgr::GetReference().GetGangOffsetList(4),
    };

    const unsigned DifferentialMeasureResource::gangOffsetListSizes[DifferentialMeasureResource::maxGangFactor + 1] = {
        static_cast<unsigned>(DifferentialMeasureResource::gangOffsetLists[0].size()), // dummy
        static_cast<unsigned>(DifferentialMeasureResource::gangOffsetLists[1].size()),
        static_cast<unsigned>(DifferentialMeasureResource::gangOffsetLists[2].size()),
        static_cast<unsigned>(DifferentialMeasureResource::gangOffsetLists[3].size()),
        static_cast<unsigned>(DifferentialMeasureResource::gangOffsetLists[4].size()),
    };

    DifferentialMeasureResource::DifferentialMeasureResource(const PinML& pins, const PinML& refPins, const VI_MEASURE_TYPE measureType)
    {
        using namespace VI100_SUP_LIB;
        IMPORT_UT_CONTEXT(); // This allows us to use CHECK macros

        // Check measure type
        const bool validMeasureType(VI_MEASURE_VDIFF == measureType || VI_MEASURE_I_VDIFF == measureType);
        if (!validMeasureType) {
            VERBOSE_TEXT(std::cerr << __PRETTY_FUNCTION__
                << ": measure type "
                << measureType
                << " is neither VI_MEASURE_VDIFF nor VI_MEASURE_I_VDIFF"
                << std::endl);
            VERBOSE_CHECK(validMeasureType);
            return;
        }

        // Check number of pairs
        const uint32_t numPairs(pins.GetNumPins());
        if (numPairs != refPins.GetNumPins()) {
            VERBOSE_TEXT(std::cerr << __PRETTY_FUNCTION__
                << ": number of pins "
                << pins
                << ": "
                << numPairs
                << ", is not same as number of refPins "
                << refPins
                << ": "
                << refPins.GetNumPins()
                << std::endl);
            VERBOSE_CHECK(numPairs != refPins.GetNumPins());
            return;
        }
        rsrcPairs.reserve(numPairs);

        // For each site and each pair.
        const utl_IPinML iallPins   (UTL_GetInternalPinML(pins   ));
        const utl_IPinML iallRefPins(UTL_GetInternalPinML(refPins));
        const Sites savedSites(ActiveSites);
        for (SiteIter siteIter = savedSites.Begin(); !siteIter.End(); ++siteIter) {
            const SITE site(siteIter.GetValue());
            SiteSetRestore siteSetRestore(site);
            for (Core::SegmentRsrcIter segIter(iallPins.GetFilteredTesterBusResource()); !segIter.atEnd(); ++segIter) {
                // Each segment
                utl_IPinML ipins   (iallPins);
                ipins.FilterToTesterBusRsrc(*segIter);
                // Channel bitsets
                std::bitset<LTXC::PHX_VI100::MAX_CHANNELS_PER_BOARD_32> miChSet;
                std::bitset<LTXC::PHX_VI100::MAX_CHANNELS_PER_BOARD_32> mvdChSet;
                // Resulted rsrcPairs
                const unsigned rsrcPairItrStart = rsrcPairs.size();
                for (utl_IPinMLIter pinIter = ipins.Begin(); !pinIter.End(); ++pinIter) {
                    const utl_PinSRec& pinSrec = *pinIter;
                    const int iPair = pinSrec.GetPinIndex();
                    if (!pinSrec.Valid()) {
                        VERBOSE_TEXT(std::cerr << __PRETTY_FUNCTION__
                            << ": invalid utl_PinSRec of index "
                            << iPair
                            << " of pins: "
                            << pins
                            << std::endl);
                        continue;
                    }
                    const utl_PinSRec& refPinSrec(iallRefPins.GetFilteredPinRec(site, iPair));
                    if (!refPinSrec.Valid()) {
                        VERBOSE_TEXT(std::cerr << __PRETTY_FUNCTION__
                            << ": invalid utl_PinSRec of index "
                            << iPair
                            << " of pins: "
                            << refPins
                            << std::endl);
                        continue;
                    }

                    // Resource items, channel IDs, and gang factors of pin and refPin
                    const Core::ResourceItem& rsrcItem   (pinSrec.GetTesterBusResourceItem()   );
                    const Core::ResourceItem& refRsrcItem(refPinSrec.GetTesterBusResourceItem());
                    const int  masterChannelId   (VI100ConfigSupport::getRelChannelId(rsrcItem)                );
                    const int  refMasterChannelId(VI100ConfigSupport::getRelChannelId(refRsrcItem)             );
                    const int& gangFactor        (ChannelGangMgr::GetReference().GetGangMultiplier(rsrcItem)   );
                    const int& refGangFactor     (ChannelGangMgr::GetReference().GetGangMultiplier(refRsrcItem));
                    const int  slotId            (rsrcItem.getSlotId());

                    // The pair of resource item
                    rsrcPairs.emplace_back(site, iPair);
                    auto& rsrcPair = rsrcPairs.back();

                    // Offsets
                    const int miChOffset    (0); // always be 0
                    int       mvdiffChOffset(0);
                    std::vector<int> nonProgrammedChOffsets;
                    const bool validPair(DifferentialMeasureResource::DetermineRsrcOffsets(masterChannelId, gangFactor, refMasterChannelId, refGangFactor, mvdiffChOffset, nonProgrammedChOffsets));
                    CHECK(validPair);
                    if (!validPair) {
                        continue;
                    }
                    // miChSet.set (masterChannelId - 1 + miChOffset);
                    mvdChSet.set(masterChannelId - 1 + mvdiffChOffset);
                    for (const int& gangOffset : gangOffsetLists[gangFactor]) {
                        miChSet.set(masterChannelId - 1 + miChOffset + gangOffset);
                    }
                    // for (int gangOffset = 1; gangOffset < gangFactor; ++gangOffset) {
                    //     miChSet.set(masterChannelId - 1 + miChOffset + gangOffset);
                    // }

                    // Collect the resource item by each offset from the master of pin
                    rsrcPair.vdiffProgrammedRsrc += VI100ConfigSupport::getChannelOffsetRsrcItem(rsrcItem, mvdiffChOffset);
                    if (VI_MEASURE_I_VDIFF == measureType) {
                        for (const int& offset : nonProgrammedChOffsets) {
                            if (miChOffset != offset) {
                                rsrcPair.nonProgrammedRsrc += VI100ConfigSupport::getChannelOffsetRsrcItem(rsrcItem, offset);
                            }
                        }
                        rsrcPair.iProgrammedRsrc += rsrcItem;
                        ChannelGangMgr::GetReference().ExpandGangResource(rsrcPair.iProgrammedRsrc);
                        rsrcPair.nonProgrammedRsrc -= rsrcPair.iProgrammedRsrc;
                    }
                    else {
                        for (const int& offset : nonProgrammedChOffsets) {
                            rsrcPair.nonProgrammedRsrc += VI100ConfigSupport::getChannelOffsetRsrcItem(rsrcItem, offset);
                        }
                    }
                }

                // Deal with the MI_MVDIFF channel caused by the different pairs
                if (VI_MEASURE_I_VDIFF == measureType) {
                    for (auto it = rsrcPairs.begin() + rsrcPairItrStart; it != rsrcPairs.end(); ++it) {
                        ResourceOfDifferentialPair& rsrcPair = *it;
                        if (rsrcPair.site != site) {
                            continue;
                        }
                        for (RsrcItemIter rsrcItr(rsrcPair.iProgrammedRsrc); !rsrcItr.atEnd(); ++rsrcItr) {
                            const ResourceItem& rsrcItem(rsrcItr.getResourceItem());
                            const int channelId(VI100ConfigSupport::getRelChannelId(rsrcItem));
                            if (mvdChSet[channelId - 1]) {
                                rsrcPair.ivdiffProgrammedRsrc += rsrcItem;
                            }
                        }
                        for (RsrcItemIter rsrcItr(rsrcPair.vdiffProgrammedRsrc); !rsrcItr.atEnd(); ++rsrcItr) {
                            const ResourceItem& rsrcItem(rsrcItr.getResourceItem());
                            const int channelId(VI100ConfigSupport::getRelChannelId(rsrcItem));
                            if (miChSet[channelId - 1]) {
                                rsrcPair.ivdiffProgrammedRsrc += rsrcItem;
                            }
                        }
                    }
                }
            }
        }
    }

    void DifferentialMeasureResource::SelfTestMixedGangChannels()
    {
        IMPORT_UT_CONTEXT(); // This allows us to use CHECK macros

        struct MixedGangChTestCase
        {
            int chId;
            int gangFactor;
            int refChId;
            int refGangFactor;
            int expMvdiffCh;
            std::vector<int> expNonProgrammedChOffsets;
        };

        const MixedGangChTestCase testCases[] = {
            // x1 vs x2
            { 1, 2, 3, 1, 2, { 1, 3 } },
            { 3, 1, 1, 2, 2, { 1, 3 } },
            { 2, 1, 3, 2, 2, { 3, 4 } },
            { 3, 2, 2, 1, 2, { 3, 4 } },

            { 3, 2, 5, 1, 4, { 3, 5 } },
            { 5, 1, 3, 2, 4, { 3, 5 } },
            { 4, 1, 5, 2, 4, { 5, 6 } },
            { 5, 2, 4, 1, 4, { 5, 6 } },

            { 5, 2, 7, 1, 6, { 5, 7 } },
            { 7, 1, 5, 2, 6, { 5, 7 } },
            { 6, 1, 7, 2, 6, { 7, 8 } },
            { 7, 2, 6, 1, 6, { 7, 8 } },

            // x1 vs x3
            { 1, 3, 3, 1, 2, { 1, 3, 4 } },
            { 3, 1, 1, 3, 2, { 1, 3, 4 } },
            { 1, 3, 5, 1, 4, { 1, 2, 5 } },
            { 5, 1, 1, 3, 4, { 1, 2, 5 } },
            { 4, 1, 5, 3, 4, { 5, 6, 8 } },
            { 5, 3, 4, 1, 4, { 5, 6, 8 } },
            { 5, 3, 7, 1, 6, { 5, 7, 8 } },
            { 7, 1, 5, 3, 6, { 5, 7, 8 } },

            // x1 vs x4
            { 1, 4, 5, 1, 4, { 1, 2, 3, 5 } },
            { 5, 1, 1, 4, 4, { 1, 2, 3, 5 } },
            { 4, 1, 5, 4, 4, { 5, 6, 7, 8 } },
            { 5, 4, 4, 1, 4, { 5, 6, 7, 8 } },

            // x2 vs. x2
            { 1, 2, 3, 2, 2, { 1, 3, 4 } },
            { 3, 2, 1, 2, 2, { 1, 3, 4 } },
            { 3, 2, 5, 2, 4, { 3, 5, 6 } },
            { 5, 2, 3, 2, 4, { 3, 5, 6 } },
            { 5, 2, 7, 2, 6, { 5, 7, 8 } },
            { 7, 2, 5, 2, 6, { 5, 7, 8 } },

            // x2 vs. x3
            { 1, 3, 5, 2, 4, { 1, 2, 5, 6 } },
            { 5, 2, 1, 3, 4, { 1, 2, 5, 6 } },
            { 3, 2, 5, 3, 4, { 3, 5, 6, 8 } },
            { 5, 3, 3, 2, 4, { 3, 5, 6, 8 } },

            // x2 vs. x4
            { 1, 4, 5, 2, 4, { 1, 2, 3, 5, 6 } },
            { 5, 2, 1, 4, 4, { 1, 2, 3, 5, 6 } },
            { 3, 2, 5, 4, 4, { 3, 5, 6, 7, 8 } },
            { 5, 4, 3, 2, 4, { 3, 5, 6, 7, 8 } },

            // x3 vs. x3
            { 1, 3, 5, 3, 4, { 1, 2, 5, 6, 8 } },
            { 5, 3, 1, 3, 4, { 1, 2, 5, 6, 8 } },

            // x3 vs. x4
            { 1, 3, 5, 4, 4, { 1, 2, 5, 6, 7, 8 } },
            { 5, 4, 1, 3, 4, { 1, 2, 5, 6, 7, 8 } },
            { 1, 4, 5, 3, 4, { 1, 2, 3, 5, 6, 8 } },
            { 5, 3, 1, 4, 4, { 1, 2, 3, 5, 6, 8 } },

            // x4 vs. x4
            { 1, 4, 5, 4, 4, { 1, 2, 3, 5, 6, 7, 8 } },
            { 5, 4, 1, 4, 4, { 1, 2, 3, 5, 6, 7, 8 } },
        };

        for (const auto& testCase : testCases) {
            int miChOffset(0);
            int mvdiffChOffset(0);
            std::vector<int> nonProgrammedChOffsets;

            VERBOSE_TEXT(std::cout << "MVD on channel " << testCase.chId << " of ganged by " << testCase.gangFactor << " and reference channel " << testCase.refChId << " of ganged by " << testCase.refGangFactor << std::endl);

            VERBOSE_CHECK(DifferentialMeasureResource::DetermineRsrcOffsets(testCase.chId, testCase.gangFactor, testCase.refChId, testCase.refGangFactor, mvdiffChOffset, nonProgrammedChOffsets));
            const int mvdiffCh(testCase.chId + mvdiffChOffset);
            std::sort(nonProgrammedChOffsets.begin(), nonProgrammedChOffsets.end());
            std::transform(nonProgrammedChOffsets.begin(), nonProgrammedChOffsets.end(), nonProgrammedChOffsets.begin(), [&testCase] (const int& offset) -> int { return testCase.chId + offset; });

            VERBOSE_CHECK(mvdiffCh == testCase.expMvdiffCh);
            VERBOSE_CHECK(std::equal(testCase.expNonProgrammedChOffsets.begin(), testCase.expNonProgrammedChOffsets.end(), nonProgrammedChOffsets.begin()));

            VERBOSE_TEXT(std::cout << "Expected MVDIFF channel: " << testCase.expMvdiffCh << ", actual channel: " << mvdiffCh << std::endl);
            VERBOSE_TEXT(std::cout << "Expected nonprogrammed channels: " << testCase.expNonProgrammedChOffsets << std::endl);
            VERBOSE_TEXT(std::cout << "Actual   nonprogrammed channels: " << nonProgrammedChOffsets << std::endl);
        }
    }

    bool DifferentialMeasureResource::DetermineRsrcOffsets(const int chId, const int gangFactor, const int refChId, const int refGangFactor, int& mvdiffChOffset, std::vector<int>& nonProgrammedChOffsets)
    {
        using namespace LTXC::PHX_VI100;

        // check channel IDs
        if (chId < 1 || chId > MAX_CHANNELS_PER_BOARD_32) {
            VERBOSE_TEXT(std::cerr << __PRETTY_FUNCTION__
                << ": invalid channel number of the pin: "
                << chId
                << std::endl);
            return false;
        }

        if (refChId < 1 || refChId > MAX_CHANNELS_PER_BOARD_32) {
            VERBOSE_TEXT(std::cerr << __PRETTY_FUNCTION__
                << ": invalid channel number of the refPin: "
                << refChId
                << std::endl);
            return false;
        }

        // no cross segment.
        if (((chId - 1) / MAX_CHANNELS_PER_SEGMENT) != ((refChId - 1) / MAX_CHANNELS_PER_SEGMENT)) {
            VERBOSE_TEXT(std::cerr << __PRETTY_FUNCTION__
                << ": pin and refPin are not in the same segment: pin "
                << chId
                << "; refPin "
                << refChId
                << std::endl);
            return false;
        }

        // check gang factors
        if (gangFactor < 1 || gangFactor > maxGangFactor) {
            VERBOSE_TEXT(std::cerr << __PRETTY_FUNCTION__
                << ": invalid gang factor of the pin: "
                << gangFactor
                << std::endl);
            return false;
        }

        if (refGangFactor < 1 || refGangFactor > maxGangFactor) {
            VERBOSE_TEXT(std::cerr << __PRETTY_FUNCTION__
                << ": invalid gang factor of the refPin: "
                << refGangFactor
                << std::endl);
            return false;
        }

        // Determine the channel with lower channel# between the resources of pin and refPin
        int loChId(0);
        int hiChId(0);
        int loGangFactor(0);
        int hiGangFactor(0);
        if (chId - refChId < 0) {
            loChId = chId;
            hiChId = refChId;
            loGangFactor = gangFactor;
            hiGangFactor = refGangFactor;
        }
        else {
            loChId = refChId;
            hiChId = chId;
            loGangFactor = refGangFactor;
            hiGangFactor = gangFactor;
        }

        const int loChDelta = loChId - chId;
        const int hiChDelta = hiChId - chId;
        mvdiffChOffset = hiChId - 1 - chId;
        const std::vector<int>& loGangOffsets = gangOffsetLists[loGangFactor];
        const std::vector<int>& hiGangOffsets = gangOffsetLists[hiGangFactor];

        // MVDIFF programmed channel is always be the channel with lower channel#
        bool mvdiffChOffsetFound(false);
        nonProgrammedChOffsets.clear();
        for (const int& offset : loGangOffsets) {
            const int chOffset = offset + loChDelta;
            if (chOffset != mvdiffChOffset) {
                nonProgrammedChOffsets.push_back(chOffset);
            }
            else {
                mvdiffChOffsetFound = true;
            }
        }

        // Channels group with higher channel# are non-programmed channels
        std::transform(hiGangOffsets.begin(), hiGangOffsets.end(), std::back_inserter(nonProgrammedChOffsets), [&hiChDelta](const int& offset) -> int { return offset + hiChDelta; });

        if (!mvdiffChOffsetFound) {
            VERBOSE_TEXT(std::cerr << __PRETTY_FUNCTION__
                << ": fail to find out the channel offset of MVDIFF programmed resource item"
                << std::endl);
            return false;
        }

        return true;
    }

    bool DifferentialMeasureResource::DetermineRsrcOffsets(const int chId, const int gangFactor, const int refChId, const int refGangFactor, const bool mimvdiff, int& mvdiffChOffset, int& mimvdiffChOffset, std::vector<int>& miChOffsets, std::vector<int>& nonProgrammedChOffsets)
    {
        using namespace LTXC::PHX_VI100;

        // check channel IDs
        if (chId < 1 || chId > MAX_CHANNELS_PER_BOARD_32) {
            VERBOSE_TEXT(std::cerr << __PRETTY_FUNCTION__
                << ": invalid channel number of the pin: "
                << chId
                << std::endl);
            return false;
        }

        if (refChId < 1 || refChId > MAX_CHANNELS_PER_BOARD_32) {
            VERBOSE_TEXT(std::cerr << __PRETTY_FUNCTION__
                << ": invalid channel number of the refPin: "
                << refChId
                << std::endl);
            return false;
        }

        // no cross segment.
        if (((chId - 1) / MAX_CHANNELS_PER_SEGMENT) != ((refChId - 1) / MAX_CHANNELS_PER_SEGMENT)) {
            VERBOSE_TEXT(std::cerr << __PRETTY_FUNCTION__
                << ": pin and refPin are not in the same segment: pin "
                << chId
                << "; refPin "
                << refChId
                << std::endl);
            return false;
        }

        // check gang factors
        if (gangFactor < 1 || gangFactor > maxGangFactor) {
            VERBOSE_TEXT(std::cerr << __PRETTY_FUNCTION__
                << ": invalid gang factor of the pin: "
                << gangFactor
                << std::endl);
            return false;
        }

        if (refGangFactor < 1 || refGangFactor > maxGangFactor) {
            VERBOSE_TEXT(std::cerr << __PRETTY_FUNCTION__
                << ": invalid gang factor of the refPin: "
                << refGangFactor
                << std::endl);
            return false;
        }

        // Determine the channel with lower channel# between the resources of pin and refPin
        int loChId(0);
        int hiChId(0);
        int loGangFactor(0);
        int hiGangFactor(0);
        if (chId - refChId < 0) {
            loChId = chId;
            hiChId = refChId;
            loGangFactor = gangFactor;
            hiGangFactor = refGangFactor;
        }
        else {
            loChId = refChId;
            hiChId = chId;
            loGangFactor = refGangFactor;
            hiGangFactor = gangFactor;
        }

        const int loChDelta = loChId - chId;
        const int hiChDelta = hiChId - chId;
        mvdiffChOffset = hiChId - 1 - chId;
        const std::vector<int>& loGangOffsets = gangOffsetLists[loGangFactor];
        const std::vector<int>& hiGangOffsets = gangOffsetLists[hiGangFactor];

        // MVDIFF programmed channel is always be the channel with lower channel#
        bool mvdiffChOffsetFound(false);
        miChOffsets.clear();
        nonProgrammedChOffsets.clear();
        for (const int& offset : loGangOffsets) {
            const int chOffset = offset + loChDelta;
            if (chOffset != mvdiffChOffset) {
                nonProgrammedChOffsets.push_back(chOffset);
            }
            else {
                mvdiffChOffsetFound = true;
            }
        }

        // Channels group with higher channel# are non-programmed channels
        std::transform(hiGangOffsets.begin(), hiGangOffsets.end(), std::back_inserter(nonProgrammedChOffsets), [&hiChDelta](const int& offset) -> int { return offset + hiChDelta; });

        if (!mvdiffChOffsetFound) {
            VERBOSE_TEXT(std::cerr << __PRETTY_FUNCTION__
                << ": fail to find out the channel offset of MVDIFF programmed resource item"
                << std::endl);
            return false;
        }

        return true;
    }

    //----------------------------------------------------------------------------
    class TestFinalizer
    {
        std::function<void()> const f;
    public:
        TestFinalizer(std::function<void()> const& finalizer)
            : f(finalizer)
        {
        }
        ~TestFinalizer()
        {
            f();
        }
    };

    //----------------------------------------------------------------------------
    // This class is taken from /vobs/diags/libdiags/phx_DcvUtil/PinGroupFilter.cpp
    // and /vobs/diags/include/dev/PinGroupFilter.h
    //----------------------------------------------------------------------------
    class PinGroupFilter
    {
        UTL::PinML testPins_PinMl;
        utl_IPinML m_pg;

        // Stores slots and corresponding utl_IPinMl
        typedef std::map<int, utl_IPinML> SlotIPinMLMap; // slot, IpinMl
        // Stores crate or IMA and corresponding utl_IPinMl
        typedef std::map<int, utl_IPinML> CageIPinMLMap; // cage, IpinMl
        // Stores the partition number index (as provided by the constructor parameter "grpBy") and corresponding utl_IPinMl
        typedef std::map<int, utl_IPinML> PartitionIPinMLMap; // partition, IpinMl

        typedef std::map<int, UTL::PinML> SlotTestPinsMap_PinML ; // slot, pinML
        SlotTestPinsMap_PinML slotTestPinsMap_PinMl;
        SlotIPinMLMap m_slotIPinMLMap;

        typedef std::map<unsigned int, UTL::PinML> CageTestPinsMap_PinML ; // maps cage number index to a pin list
        CageTestPinsMap_PinML cageTestPinsMap_PinMl;
        CageIPinMLMap m_cageIPinMLMap;

        typedef std::map<unsigned int, UTL::PinML> PartitionTestPinsMap_PinML ; // maps the partition number index to the partition pin list
        PartitionTestPinsMap_PinML partitionTestPinsMap_PinMl;
        PartitionIPinMLMap m_partitionIPinMLMap;

    public:
        // by default the filter will choose the first available pin.
        PinGroupFilter(utl_IPinML source, std::vector <int> pinsToInclude); // takes in a vector of integers of pins to include
        ~PinGroupFilter(void) { };
        utl_IPinML PinMLGroup (void) { return m_pg; };

    private:
        unsigned int getCageNumFromSlot(int  slot); // given a slot, return a cage number 0,1,..
    };

    //----------------------------------------------------------------------------
    // given a slot, return a cage number 0,1
    unsigned int PinGroupFilter::getCageNumFromSlot(int slot)
    {
        const int NumslotsPerCages = UTL_RESOURCE_MANAGER::instance () -> GetSlotsPerCage ();
        unsigned int cage=0;
        cage = slot/NumslotsPerCages;
        return cage;
    }

    //----------------------------------------------------------------------------
    // This is the same method as in /vobs/diags/libdiags/phx_DcvUtil/PinGroupFilter.cpp
    // generate a utl_IPinML list from the channels in the vector given.
    PinGroupFilter::PinGroupFilter(utl_IPinML source, std::vector <int> pinsToInclude)
    {
        bool verbose(true);
        int chNum, slot, cageNum=0, thisPartitionNum=-1;
        std::set<int> chSlotSet;
        int numOfPinsToInclude = pinsToInclude.size() ;

        if (verbose) {
            VERBOSE_TEXT(std::cout << " numOfPinsToInclude: " <<  numOfPinsToInclude<< std::endl);
            for (auto it = pinsToInclude.begin(); it != pinsToInclude.end(); it++)
                VERBOSE_TEXT(std::cout << "pinsToInclude : " << *it << std::endl);
        }

        //  We need to iterate over the IPinML to build a PinML
        for (utl_IPinMLIter tempIter (source.Begin()); !tempIter.End(); ++tempIter) {
            const Core::ResourceItem &rItem(tempIter->GetTesterBusResourceItem());
            slot  =rItem.getSlotId();
            chNum =rItem.getInstrRelativeId();

            bool pinFound(false);
            for (auto it = pinsToInclude.begin(); it != pinsToInclude.end(); it++) {
                if (chNum==*it){
                    pinFound=true;
                    break; // when a pin is found, stop searching
                }
            }

            if (!pinFound)
                continue;

            int slotGrpNum= (slot<<16) | ( chNum); // grp by is the first 16 bits and should be < 64k which is a lot
            if (chSlotSet.find(slotGrpNum) == chSlotSet.end()) { // we don't want to add the channel if it has been added before
                thisPartitionNum++; // save the partition number index. 0,1,2,3.., Only increment for the next group.
                PinM tempPinM(utl_PinMCast((*tempIter).GetPgid()));
                if (tempPinM.ValidPin()) {
                    testPins_PinMl+= tempPinM; //  Add this pin to the list
                    slotTestPinsMap_PinMl[slot]+=tempPinM; //Add this to the slot map
                    cageNum = getCageNumFromSlot( slot); //get cage number for this slot. ie: for Phx we have 2 Ima's (0, 1)
                    cageTestPinsMap_PinMl[cageNum]+=tempPinM; //Add this to the cage map
                }

                if (verbose) {
                    VERBOSE_TEXT(std::cout << "rsrcItem   : " << rItem
                                           << ", chNum  : " << chNum << std::endl);
                }
            }

            PinM tempPinM(utl_PinMCast((*tempIter).GetPgid()));
            if (tempPinM.ValidPin()) {
                partitionTestPinsMap_PinMl[thisPartitionNum]+=tempPinM; //Add this to the partition map
            }

            chSlotSet.insert(slotGrpNum);
        }

        m_pg= UTL_GetInternalPinML(testPins_PinMl);

        //iterate on all the slots and get the internal IPinML per slot
        SlotTestPinsMap_PinML::iterator slotItr;
        for (slotItr =slotTestPinsMap_PinMl.begin(); slotItr!= slotTestPinsMap_PinMl.end(); slotItr++ )
        {
            int thisSlot = (*slotItr).first;
            m_slotIPinMLMap[thisSlot]= UTL_GetInternalPinML((*slotItr).second);
        }

        //iterate on all cages and get the internal IPinML per cage
        CageTestPinsMap_PinML::iterator cageItr;
        for (cageItr =cageTestPinsMap_PinMl.begin(); cageItr!= cageTestPinsMap_PinMl.end(); cageItr++ )
        {
            int thisCage = (*cageItr).first;
            m_cageIPinMLMap[thisCage]= UTL_GetInternalPinML((*cageItr).second);
        }

        //iterate on all partitions and get the internal IPinML per partition
        PartitionTestPinsMap_PinML::iterator partitionItr;
        for (partitionItr =partitionTestPinsMap_PinMl.begin(); partitionItr!= partitionTestPinsMap_PinMl.end(); partitionItr++ )
        {
            int thisPartition = (*partitionItr).first;
            m_partitionIPinMLMap[thisPartition]= UTL_GetInternalPinML((*partitionItr).second);
        }

    }

    //----------------------------------------------------------------------------
    // This is the same method as in /vobs/diags/instruments/vi100/common/VI100_DiagUtil.cpp
    void GetOneSpecificPinPerSegment(const utl_IPinML &iPins, PinML &viAPins, utl_IPinML &viAiPins, int viChan, int offset)
    {
        int relativeResource((viChan * 2) + offset); // should give 0 thru 63, resource on a board.
        std::vector<int> pinVector;
        int pinArray[2] = {relativeResource, relativeResource + PHX_VI100::MAX_RESOURCES_PER_SEGMENT}; // find segment1 and segment2 resource.
        int size = sizeof(pinArray)/sizeof(pinArray[0]);
        for(int i = 0; i <= size-1; i++)
        {
            pinVector.push_back(pinArray[i]);
        }
        PinGroupFilter filtGrpVi(iPins, pinVector);

        viAiPins = filtGrpVi.PinMLGroup();

        viAPins = UTL_GetPinMLFromPgid(viAiPins.GetPgid());
        VERBOSE_TEXT(std::cout << "GetOneSpecificPinPerSegment Pins: " << viAPins << std::endl);
    }

    // Wait for VIC_STAT.CON_BSY being inactive, up to 500ms.
    // Returns true if it was active after timeout_us (then may not be safe to do IO to the FW FCM block)
    BoolM1D WaitForConBsy(const UTL::PinML& pinML, const unsigned timeout_us = 500000, bool verbose = false)
    {
        using namespace LTXC::PHX_VI100::SEG1::VIC;
        static const unsigned POLL_INTERVAL_US(10);

        // This line should be the very first. It's very time sensitive used for checking timeout.
        const std::chrono::steady_clock::time_point begin = std::chrono::steady_clock::now();
        //===================================================================================
        // lambda: calculate elapsed time since stepping into this function (borrowed from vi100 driver)
        auto calculateElapsedTime = [&begin]() -> int {
            const std::chrono::steady_clock::time_point now = std::chrono::steady_clock::now();
            return std::chrono::duration_cast<std::chrono::microseconds>(now - begin).count();
        };

        BoolM1D resultM1D(pinML.GetNumPins(), false);

        if ( !isSimMode ) {
            Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
            Core::Register &reg(hwc.getRegister());
            const utl_IPinML ipins(UTL_GetInternalPinML(pinML));
            Core::Resource const &pinRsrcs(ipins.GetFilteredTesterBusResource());
            Core::Resource timeoutRsrcs;
            utl_IPinMLIter pinIter;
            do {
                bool anyBusy(false);
                for ( Core::SegmentRsrcIter segIter(pinRsrcs); !segIter.atEnd(); ++segIter ) {
                    reg.setResource(segIter.getFirstResourceItem());
                    const unsigned int status(reg.read(VIC_STAT)); // Read the raw status
                    // Only wait for con_bsy not all busy. const bool busy(status & VIC_STAT_BUSY);
                    const bool busy(status & VIC_STAT_CON_BSY);
                    const bool timeout(status & VIC_STAT_TIMEOUT);
                    if (verbose && (busy || timeout)) {
                        std::stringstream strs;
                        if (timeout) strs << " TIMEOUT";
                        if (busy) strs << " CON_BSY";
                        VERBOSE_TEXT(std::cout << segIter.getRegisterBus().getName() << " VIC_STAT,0x" << std::hex << status << std::dec << strs.str() << std::endl);
                    }
                    anyBusy |= busy;
                    if ( timeout )
                        timeoutRsrcs += *segIter;

                    utl_IPinML segPins(ipins);
                    segPins.FilterToTesterBusRsrc(*segIter);
                    for (pinIter = segPins.Begin(); !pinIter.End(); ++pinIter) {
                        const utl_PinSRec& pinSRec = *pinIter;
                        resultM1D[pinSRec.GetSite()][pinSRec.GetPinIndex()] = busy;
                    }
                }
                if (!anyBusy) {
                    if (verbose) VERBOSE_TEXT(std::cout << "WaitForConBsy elapsed time " << calculateElapsedTime() << "us" << std::endl);
                    break;
                }
                if (((int)timeout_us - calculateElapsedTime()) < 1) {
                    if (verbose) VERBOSE_TEXT(std::cout << "WaitForConBsy Time Out! Elapsed time " << calculateElapsedTime() << "us" << std::endl);
                    break;
                }
                hwc.usDelay().wait(reg.getTag(POLL_INTERVAL_US).get());
            } while (true);

            if ( timeoutRsrcs.any() ) {
                if (verbose) VERBOSE_TEXT(std::cout << "WaitForConBsy is Clearing Active Settle Timeout on: " << timeoutRsrcs << std::endl);
                VI100_CommonUtil::ClearActSettleTimeout(timeoutRsrcs);
            }
        }
        return resultM1D;
    }

    void PrintSegReg(const PinML& pins, const std::string& name, const unsigned addr)
    {
        LTXC::Core::HWContext &hwc(LTXC::Core::HWContext::getCurrentThreadHWContext());
        LTXC::Core::Register &reg(hwc.getRegister());
        const utl_IPinML ipins(UTL_GetInternalPinML(pins));
        const Core::Resource& pinRsrcs(ipins.GetFilteredTesterBusResource());
        for ( Core::SegmentRsrcIter segIter(pinRsrcs); !segIter.atEnd(); ++segIter ) {
            reg.setResource(segIter.getFirstResourceItem());
            std::cout << segIter.getRegisterBus().getName() << " " << name << ": 0x" << std::hex << reg.read(addr) << std::dec << std::endl;
        }
    };

    //----------------------------------------------------------------------------
#ifdef ENABLE_HOT_SWITCH_CHK
    // Helper for hot switch check
    class ChkHotSwitch
    {
        std::string headInfo;
    public:
        ChkHotSwitch(std::string const& cxt, const char* file, const int line)
        {
            IMPORT_UT_CONTEXT(); // This allows us to use CHECK macros

            std::ostringstream ss;
            ss << ", TEST(" << cxt << "), File: " << file << ", Line: " << line;
            headInfo = ss.str();

            using namespace LTXC::PHX_VI100::SEG1::VIC;
            Core::Register& reg(TesterBusIf().getThreadInfo().getHWContext().getRegister());
            const Core::Resource& rsrc(getAllVI100Resources());
            for ( Core::SegmentRsrcIter segIter(rsrc); !segIter.atEnd(); ++segIter ) {
                reg.setResource(segIter.getFirstResourceItem());
                const unsigned hotSwitchChk(reg.read(HOTSWITCH_CHK));
                if (hotSwitchChk != 0) {
                    CHECK(hotSwitchChk == 0);
                    const unsigned hotSwitchChkOpenErr ((hotSwitchChk & HOTSWITCH_CHK_OPEN_ERR)  >> HOTSWITCH_CHK_OPEN_ERR_OFFSET );
                    const unsigned hotSwitchChkCloseErr((hotSwitchChk & HOTSWITCH_CHK_CLOSE_ERR) >> HOTSWITCH_CHK_CLOSE_ERR_OFFSET);
                    std::cout << headInfo << ": Before this line, hot Switching already happened in segment " << segIter.getFirstResourceItem() << ".";
                    if (hotSwitchChkOpenErr) {
                        std::cout << " Open error bits for channels in the segment: 0x" << std::hex << hotSwitchChkOpenErr << std::dec;
                    }
                    if (hotSwitchChkCloseErr) {
                        std::cout << " Close error bits for channels in the segment: 0x" << std::hex << hotSwitchChkCloseErr << std::dec;
                    }
                    std::cout << std::endl;

                    // Clear HOTSWITCH_CHK
                    // reg.write(HOTSWITCH_CHK, ((hotSwitchChkOpenErr << HOTSWITCH_CHK_OPEN_ERR_OFFSET) | (hotSwitchChkCloseErr << HOTSWITCH_CHK_CLOSE_ERR_OFFSET)));
                    reg.write(HOTSWITCH_CHK, hotSwitchChk);
                    const unsigned hotSwitchErr(reg.read(VIC_STAT) & VIC_STAT_HOTSWITCH_ERR);
                    if (hotSwitchErr != 0) {
                        CHECK(hotSwitchErr == 0);
                        std::cout << headInfo << " Failed to clear HOTSWITCH_CHK" << std::endl;
                    }
                }
            }
        }

        ~ChkHotSwitch()
        {
            IMPORT_UT_CONTEXT(); // This allows us to use CHECK macros

            using namespace LTXC::PHX_VI100::SEG1::VIC;
            Core::Register& reg(TesterBusIf().getThreadInfo().getHWContext().getRegister());
            const Core::Resource& rsrc(getAllVI100Resources());
            for ( Core::SegmentRsrcIter segIter(rsrc); !segIter.atEnd(); ++segIter ) {
                // Check each segment and print out the hot switchings
                reg.setResource(segIter.getFirstResourceItem());
                const unsigned hotSwitchChk(reg.read(HOTSWITCH_CHK));
                if (hotSwitchChk != 0) {
                    CHECK(hotSwitchChk == 0);
                    const unsigned hotSwitchChkOpenErr ((hotSwitchChk & HOTSWITCH_CHK_OPEN_ERR)  >> HOTSWITCH_CHK_OPEN_ERR_OFFSET );
                    const unsigned hotSwitchChkCloseErr((hotSwitchChk & HOTSWITCH_CHK_CLOSE_ERR) >> HOTSWITCH_CHK_CLOSE_ERR_OFFSET);
                    std::cout << headInfo << ": Hot Switching detected in segment " << segIter.getFirstResourceItem() << ".";
                    if (hotSwitchChkOpenErr) {
                        std::cout << " Open error bits for channels in the segment: 0x" << std::hex << hotSwitchChkOpenErr << std::dec;
                    }
                    if (hotSwitchChkCloseErr) {
                        std::cout << " Close error bits for channels in the segment: 0x" << std::hex << hotSwitchChkCloseErr << std::dec;
                    }
                    std::cout << std::endl;
                }
            }
        }
    };
#endif

    bool EnsureGateOffBeforeCalRelaySwitch(
        const UTL::PinML& pinML,
        const bool debug,
        const std::string& cxt = "",
        const std::string& file = "",
        const int line = 0)
    {
        static const int      gateOffTimeout_us  (500000);
        static const int      dischargeTimeout_us(5500); // The slew rate is 0.02V/us at bandwidth 5kHz. It will take at most 110V/(0.02V/us)=5500us to discharge from 110V to 0V.
        static const double   measureIRange      (500e-9);
        // static const double   measureITolerance  (0.8 * measureIRange);
        static const double   measureVTolerance  (0.5); // 500mV
        static const double   invalidMeasureValue(888777);
        static const unsigned measureSamples     (1);
        static const unsigned measureAvgCount    (128);
        const int numPins(pinML.GetNumPins());

        const Sites savedSites(ActiveSites);
        for (SiteIter sItr(savedSites.Begin()); !sItr.End(); ++sItr) {
            SITE site(sItr.GetValue());
            SiteSetRestore siteSetRestore(site);
            PinML fvPins;
            PinML fiPins;
            for (int i = 0; i < numPins; ++i) {
                if (VI.GetGateState(pinML[i]) == VI_GATE_ON) {
                    if (VI.GetForceType(pinML[i]) == VI_FORCE_V) {
                        fvPins += pinML[i];
                    }
                    else {
                        fiPins += pinML[i];
                    }
                }
            }
            if (fvPins.GetNumPins() > 0) {
                VERBOSE(VI.Gate(fvPins, VI_GATE_OFF_LOZ));
            }
            if (fiPins.GetNumPins() > 0) {
                VERBOSE(VI.Gate(fiPins, VI_GATE_OFF_HIZ));
                VERBOSE(VI.SetClampsV(fiPins, 1.0, -1.0)); // Get Vclamps to 1.0V to prevent hot switching
            }
        }

        const BoolM1D gateOffTimeout(WaitForConBsy(pinML, gateOffTimeout_us, debug));
        if (gateOffTimeout.AnyEqual(true)) {
            IMPORT_UT_CONTEXT(); // This allows us to use CHECK macros
            VERBOSE_CHECK(checkEqual(pinML, false, gateOffTimeout));
            std::cerr << cxt << ", File: " << file << ", Line: " << line << ": " << "failed waiting for CON_BSY completion after Gate Off" << std::endl;
            return false;
        }

        if (debug) {
            using namespace LTXC::PHX_VI100::SEG1::VIC;
            IMPORT_UT_CONTEXT(); // This allows us to use CHECK macros

            // This line should be the very first. It's very time sensitive used for checking timeout.
            const std::chrono::steady_clock::time_point begin = std::chrono::steady_clock::now();
            //===================================================================================
            // lambda: calculate elapsed time since stepping into this function (borrowed from vi100 driver)
            auto calculateElapsedTime = [&begin]() -> int {
                const std::chrono::steady_clock::time_point now = std::chrono::steady_clock::now();
                return std::chrono::duration_cast<std::chrono::microseconds>(now - begin).count();
            };

            const FloatM1D    expResultsM1D   (numPins, 0);
            const FloatM1D    toleranceM1D    (numPins, measureVTolerance);
            // const FloatM1D    toleranceM1D    (numPins, measureITolerance);
            const UnsignedM1D priorMeasSamples(VI.GetMeasureSamples(pinML));
            const UnsignedM1D priorAvgCount   (VI.GetSamplesAverageCount(pinML));
            const FloatM1D    priorInvalidMeas(VI.GetInvalidMeasureValue(pinML));
            const FloatM1D    simResultsM1D   (numPins, 0);
            FloatM1D resultsM1D(numPins, 0);
            bool passing(false);
            int  elapsedTime_us(0);
            VI.SetMeasureSamples     (pinML, measureSamples);
            VI.SetSamplesAverageCount(pinML, measureAvgCount);
            VI.SetInvalidMeasureValue(pinML, invalidMeasureValue);
            do {
                elapsedTime_us = calculateElapsedTime();
                VI.MeasureVAverage(pinML, resultsM1D, simResultsM1D);
                passing = (MATH.Abs(expResultsM1D - resultsM1D) < toleranceM1D);
                // VI.MeasureIAverage(pinML, resultsM1D, simResultsM1D);
                // passing = (MATH.Abs(expResultsM1D - resultsM1D) < toleranceM1D);
                BREAKPOINT("CalRelayHotSwitchDebug", "Cal relay hot switch debug", 1);
                if (passing) {
                    break;
                }
                if (elapsedTime_us > dischargeTimeout_us) {
                    VERBOSE_CHECK(checkClose(pinML, expResultsM1D, resultsM1D, toleranceM1D));
                    BREAKPOINT("CalRelayHotSwitchHappened", "Cal relay hot switch debug", 1);
                    std::cerr << cxt << ", File: " << file << ", Line: " << line << ": " << "There is a risk of hot switch. The Cal Relay states will not change" << std::endl;
                    break;
                }
                VERBOSE_TEXT(std::cout << "Hot Switch Check (MV < 500mV) is not passing. " << elapsedTime_us << "us elapsed. Voltage: " << resultsM1D << " (" << invalidMeasureValue << " is an invalid measure value), will try again." << std::endl);
                // VERBOSE_TEXT(std::cout << "Hot Switch Check (MI < " << measureITolerance << ") is not passing. " << elapsedTime_us << "us elapsed. Current: " << resultsM1D << " (" << invalidMeasureValue << " is an invalid measure value), will try again." << std::endl);
            } while (true);
            VERBOSE_TEXT(std::cout << "Total Hot Switch Check (MV < 500mV) elapsed time: " << elapsedTime_us << "us" << std::endl);
            // VERBOSE_TEXT(std::cout << "Total Hot Switch Check (" << resultsM1D <<  " < " << measureITolerance << ") elapsed time: " << elapsedTime_us << "us" << std::endl);
            VI.ClearMeasurements     (pinML);
            VI.SetMeasureSamples     (pinML, priorMeasSamples);
            VI.SetSamplesAverageCount(pinML, priorAvgCount);
            VI.SetInvalidMeasureValue(pinML, priorInvalidMeas);

            return passing;
        }

        return true;
    }

    // SetChannelSwitches() and ResetChannelSwitches() retrieves the SW-cached values, all of which are from a GOOD state.
    // However, float-point error may be stored in the SW. For example, below is a valid call. 
    //    VI.ForceI(pins, IforceVal = 0.05, IforceRange = 0.05);
    // The passed IforceVal is cached as                          0.05000000000000001.
    // The passed IforceRange is promted to HW spec and cached as 0.050000000000000003.
    //
    // Trying to call the API again with the cached value will cause VI100 idriver report an error for IforceValue is not within IforceRange.
    // To fix this type of issue, PatchForceRangeIfNeed() is designed to recognize the error propagation and patch the range value with force value.
    //
    // For cached forceVal and forceRange, if abs(forceVal) > abs(forceRange) and abs(forceVal) / abs(forceRange) is less than 1.0001, the function
    //   consider the case is caught, and then set the magnitude of forceRange by the magnitude of forceVal.
    void PatchForceRangeIfNeed(const FloatM1D& forceVal, FloatM1D& forceRange)
    {
        if (forceVal.GetSize() != forceRange.GetSize())
            return;

        const int size = forceVal.GetSize();
        const Sites savedSites(ActiveSites);
        for (SiteIter sItr(savedSites.Begin()); !sItr.End(); ++sItr) {
            SITE site(sItr.GetValue());
            SiteSetRestore siteSetRestore(site);
            for (int i = 0; i < size; ++i) {
                const double force = forceVal[site][i];
                double& range = forceRange[site][i];
                const double ratio = fabs(force) / fabs(range);
                if ( (1 < ratio) && (ratio < 1.0001) ) {
                    range = fabs(force) * (range > 0.0 ? 1.0: -1.0);
                }
            }
        }
    }

    // Put VI100 board switches in state to connect cal resistors to channels.
    // For each property of concern, upon return each pin in the pinML will be restored to the same state it was in upon entry.
    // This will change channels' state to be gated off first and wait for active settling completion to avoid hot switch.
    // Return true if the channel switched successfully.
    bool SetChannelSwitches(const UTL::PinML& pinML, const double resistor, const std::string& cxt = "", const std::string& file = "", const int line = 0)
    {
        Core::Resource pinRsrc(UTL_GetInternalPinML(pinML).GetFilteredTesterBusResource());
        Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
        Core::Register &reg(hwc.getRegister());

        const int      numPins           (pinML.GetNumPins());
        const VIGateStateM1D priorGateState    (VI.GetGateState(pinML));
        const VIForceTypeM1D priorForceType    (VI.GetForceType(pinML));
        const FloatM1D priorForceVval    (VI.GetForceV(pinML));
              FloatM1D priorForceVrng    (VI.GetForceVRange(pinML));
        const FloatM1D priorForceIval    (VI.GetForceI(pinML));
              FloatM1D priorForceIrng    (VI.GetForceIRange(pinML));
        const FloatM1D priorClampImax    (VI.GetClampImax(pinML));
        const FloatM1D priorClampImin    (VI.GetClampImin(pinML));
        const FloatM1D priorMeasureIRange(VI.GetMeasureIRange(pinML));
        const FloatM1D priorClampVmax    (VI.GetClampVmax(pinML));
        const FloatM1D priorClampVmin    (VI.GetClampVmin(pinML));
        const FloatM1D priorMeasureVRange(VI.GetMeasureVRange(pinML));

        PatchForceRangeIfNeed(priorForceVval, priorForceVrng);
        PatchForceRangeIfNeed(priorForceIval, priorForceIrng);

#if defined(DEBUG_SET_CHANNEL_SWITCHES)
        std::cerr << "SetChanelSwitches [On Entry] : numPins = " << numPins << ", resistor = " << resistor << std::endl;
        std::cerr << "  priorGateState     = " << priorGateState << std::endl;
        std::cerr << "  priorForceType     = " << priorForceType << std::endl;
        std::cerr << "  priorForceVval     = " << priorForceVval << std::endl;
        std::cerr << "  priorForceVrng     = " << priorForceVrng << std::endl;
        std::cerr << "  priorMeasureVRange = " << priorMeasureVRange << std::endl;
        std::cerr << "  priorClampVmax     = " << priorClampVmax << std::endl;
        std::cerr << "  priorClampVmin     = " << priorClampVmin << std::endl;
        std::cerr << "  priorForceIval     = " << priorForceIval << std::endl;
        std::cerr << "  priorForceIrng     = " << priorForceIrng << std::endl;
        std::cerr << "  priorMeasureIRange = " << priorMeasureIRange << std::endl;
        std::cerr << "  priorClampImax     = " << priorClampImax << std::endl;
        std::cerr << "  priorClampImin     = " << priorClampImin << std::endl;
#endif

        hwc.usDelay().wait(reg.getTag(VI100_FORCE_CHANGE_TIME_US).get());
        if (!EnsureGateOffBeforeCalRelaySwitch(pinML, isCalRelayHotSwitchDebugging, cxt, file, line)) {
            // risk of hot switch
            return false;
        }

        using namespace VI100_SUP_LIB;
        using namespace LTXC::PHX_VI100::SEG1::VIC;
        std::map<const int, uint32_t> numHotSwitchBySegMap;
        uint32_t dbgConValue(0);
        uint32_t hotSwitchChk(0);
#ifdef ENABLE_HOT_SWITCH_DEBUG
        bool hotSwitchDetected(false);
#endif

        for (Core::SegmentRsrcIter segItr(pinRsrc); !segItr.atEnd(); ++segItr) {
            const int segId(segItr.getRegisterBus().getUid());
            reg.setResource(segItr.getFirstResourceItem());
            dbgConValue = reg.read(DBG_CON);
            numHotSwitchBySegMap.insert(std::make_pair(segId, dbgConValue));
        }

        // Go to 400nA clamps and 500nA Irange to avoid hot switch
        VERBOSE(VI.Force(pinML, VI_FORCE_V, VI100_DEF_FORCEV, VI100_DEF_FORCE_VRANGE, 500e-9, 400e-9, -400e-9, UTL_VOID));

        // Change the Cal connections
        LTXC::VI100_SUP_LIB::ChannelGangMgr::GetReference().ExpandGangResource(pinRsrc);

        VI100_CommonUtil::ConnectChannelSwitches(pinRsrc, VI100_CommonUtil::HF_CAL | VI100_CommonUtil::HS_CAL | VI100_CommonUtil::LS_CAL, VI100_CommonUtil::CONNECT);
        VI100_CommonUtil::ConnectVI100CalResistor(pinRsrc, resistor, VI100_CommonUtil::CONNECT);
        VI100_CommonUtil::ConnectKelvinSwitches (pinRsrc, VI100_CommonUtil::KELVIN_RLY_ALL, VI100_CommonUtil::DISCONNECT);
        hwc.usDelay().wait(reg.getTag(VI100_CAL_SWITCH_CONNECT_SETTLE_TIME_US).get());

        // Restore the prior setting
        const Sites savedSites(ActiveSites);
        for (SiteIter sItr(savedSites.Begin()); !sItr.End(); ++sItr) {
            SITE site(sItr.GetValue());
            SiteSetRestore siteSetRestore(site);
            for (int i = 0; i < numPins; ++i) {
                if ( VI_FORCE_I == priorForceType[site][i] ) {
                    VERBOSE(VI.Force(pinML[i], VI_FORCE_V, priorForceVval[site][i], priorForceVrng[site][i], std::max(priorClampImax[site][i], -priorClampImin[site][i]), priorClampImax[site][i], priorClampImin[site][i], UTL_VOID));
                    VERBOSE(VI.Force(pinML[i], VI_FORCE_I, priorForceIval[site][i], priorForceIrng[site][i], priorMeasureVRange[site][i], priorClampVmax[site][i], priorClampVmin[site][i], UTL_VOID));
                } else {
                    VERBOSE(VI.Force(pinML[i], VI_FORCE_I, priorForceIval[site][i], priorForceIrng[site][i], VI100_DEF_MEASURE_VRANGE,    priorClampVmax[site][i], priorClampVmin[site][i], UTL_VOID));
                    VERBOSE(VI.Force(pinML[i], VI_FORCE_V, priorForceVval[site][i], priorForceVrng[site][i], priorMeasureIRange[site][i], priorClampImax[site][i], priorClampImin[site][i], UTL_VOID));
                    VERBOSE(VI.SetMeasureVRange(pinML[i], priorMeasureVRange[site][i]));
                }
            }
        }
        VERBOSE(VI.Gate(pinML, priorGateState));

        for (Core::SegmentRsrcIter segItr(pinRsrc); !segItr.atEnd(); ++segItr) {
            const int segId(segItr.getRegisterBus().getUid());
            reg.setResource(segItr.getFirstResourceItem());
            dbgConValue = reg.read(DBG_CON);
            hotSwitchChk = reg.read(HOTSWITCH_CHK);

            auto it(numHotSwitchBySegMap.find(segId));
            if ( it != numHotSwitchBySegMap.end() ) {
                if ( ((it->second >> DBG_CON_CNT_OFFSET) & DBG_CON_CNT) != ((dbgConValue >> DBG_CON_CNT_OFFSET) & DBG_CON_CNT) ) {
#ifdef ENABLE_HOT_SWITCH_DEBUG
                    hotSwitchDetected = true;
#endif
                    const int channel = VI100ConfigSupport::getRelChannelId(segItr.getFirstResourceItem());
                    const unsigned hotSwitchChkOpenErr ((hotSwitchChk & HOTSWITCH_CHK_OPEN_ERR)  >> HOTSWITCH_CHK_OPEN_ERR_OFFSET );
                    const unsigned hotSwitchChkCloseErr((hotSwitchChk & HOTSWITCH_CHK_CLOSE_ERR) >> HOTSWITCH_CHK_CLOSE_ERR_OFFSET);
                    std::cerr << cxt << ", File: " << file << ", Line: " << line << ", Hot Switch Detected! " << segItr.getRegisterBus().getName() << ", Chan: " << channel
                              << "; before switching DBG_CON=0x" << std::setw(8) << std::setfill('0') << std::hex << it->second << std::dec
                              << ", after switching DBG_CON=0x" << std::setw(8) << std::setfill('0') << std::hex << dbgConValue << std::dec
                              << "; HOTSWITCH_CHK[OPEN_ERR=0x" << std::setw(4) << std::setfill('0') << std::hex << hotSwitchChkOpenErr << std::dec
                              << ", CLOSE_ERR=0x" << std::setw(4) << std::setfill('0') << std::hex << hotSwitchChkCloseErr << std::dec << "]" << std::endl;
                    BREAKPOINT("CalRelayHotSwitchHappened", "SetChannelSwitches", 1);
                }
            } else {
                std::cerr << "SW Error! Can't find numHotSwitchBySegMap entry for SegId: " << segId << std::endl;
            }
        }

#ifdef DEBUG_SET_CHANNEL_SWITCHES
        const VIGateStateM1D restoredGateState    (VI.GetGateState(pinML));
        const VIForceTypeM1D restoredForceType    (VI.GetForceType(pinML));
        const FloatM1D restoredForceVval    (VI.GetForceV(pinML));
        const FloatM1D restoredForceVrng    (VI.GetForceVRange(pinML));
        const FloatM1D restoredForceIval    (VI.GetForceI(pinML));
        const FloatM1D restoredForceIrng    (VI.GetForceIRange(pinML));
        const FloatM1D restoredClampImax    (VI.GetClampImax(pinML));
        const FloatM1D restoredClampImin    (VI.GetClampImin(pinML));
        const FloatM1D restoredMeasureIRange(VI.GetMeasureIRange(pinML));
        const FloatM1D restoredClampVmax    (VI.GetClampVmax(pinML));
        const FloatM1D restoredClampVmin    (VI.GetClampVmin(pinML));
        const FloatM1D restoredMeasureVRange(VI.GetMeasureVRange(pinML));

        std::cerr << "SetChanelSwitches [After restore] : " << std::endl;
        if (restoredGateState != priorGateState)
            std::cerr << " [Restore Mismatch!]""  restoredGateState     = " << restoredGateState
                << "; priorGateState     = " << priorGateState << std::endl;
        if (restoredForceType != priorForceType)
            std::cerr << " [Restore Mismatch!]""  restoredForceType     = " << restoredForceType
                << "; priorForceType     = " << priorForceType << std::endl;
        if (restoredForceVval != priorForceVval)
            std::cerr << " [Restore Mismatch!]""  restoredForceVval     = " << restoredForceVval
                << "; priorForceVval     = " << priorForceVval << std::endl;
        if (restoredForceVrng != priorForceVrng)
            std::cerr << " [Restore Mismatch!]""  restoredForceVrng     = " << restoredForceVrng
                << "; priorForceVrng     = " << priorForceVrng << std::endl;
        if (restoredMeasureVRange != priorMeasureVRange)
            std::cerr << " [Restore Mismatch!]""  restoredMeasureVRange = " << restoredMeasureVRange
                << "; priorMeasureVRange = " << priorMeasureVRange << std::endl;
        if (restoredClampVmax != priorClampVmax)
            std::cerr << " [Restore Mismatch!]""  restoredClampVmax     = " << restoredClampVmax
                << "; priorClampVmax     = " << priorClampVmax << std::endl;
        if (restoredClampVmin != priorClampVmin)
            std::cerr << " [Restore Mismatch!]""  restoredClampVmin     = " << restoredClampVmin
                << "; priorClampVmin     = " << priorClampVmin << std::endl;
        if (restoredForceIval != priorForceIval)
            std::cerr << " [Restore Mismatch!]""  restoredForceIval     = " << restoredForceIval
                << "; priorForceIval     = " << priorForceIval << std::endl;
        if (restoredForceIrng != priorForceIrng)
            std::cerr << " [Restore Mismatch!]""  restoredForceIrng     = " << restoredForceIrng
                << "; priorForceIrng     = " << priorForceIrng << std::endl;
        if (restoredMeasureIRange != priorMeasureIRange )
            std::cerr << " [Restore Mismatch!]""  restoredMeasureIRange = " << restoredMeasureIRange
                << "; priorMeasureIRange = " << priorMeasureIRange << std::endl;
        if (restoredClampImax != priorClampImax)
            std::cerr << " [Restore Mismatch!]""  restoredClampImax     = " << restoredClampImax
                << "; priorClampImax     = " << priorClampImax << std::endl;
        if (restoredClampImin != priorClampImin)
            std::cerr << " [Restore Mismatch!]""  restoredClampImin     = " << restoredClampImin
                << "; priorClampImin     = " << priorClampImin << std::endl;
#endif
#ifdef ENABLE_HOT_SWITCH_DEBUG
        return(hotSwitchDetected == false);
#else
        return(true);
#endif
    }

    // Put VI100 board switches back to default state after being used to connect cal resistor.
    // For each property of concern, upon return each pin in the pinML will be restored to the same state it was in upon entry.
    // This will change channels' state to be gated off first and wait for active settling completion to avoid hot switch.
    // Return true if the channel switched successfully.
    bool ResetChannelSwitches(const UTL::PinML& pinML, const double resistor, const std::string& cxt = "", const std::string& file = "", const int line = 0)
    {
        Core::Resource pinRsrc(UTL_GetInternalPinML(pinML).GetFilteredTesterBusResource());
        Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
        Core::Register &reg(hwc.getRegister());

        const int      numPins           (pinML.GetNumPins());
        const VIGateStateM1D priorGateState    (VI.GetGateState(pinML));
        const VIForceTypeM1D priorForceType    (VI.GetForceType(pinML));
        const FloatM1D priorForceVval    (VI.GetForceV(pinML));
              FloatM1D priorForceVrng    (VI.GetForceVRange(pinML));
        const FloatM1D priorForceIval    (VI.GetForceI(pinML));
              FloatM1D priorForceIrng    (VI.GetForceIRange(pinML));
        const FloatM1D priorClampImax    (VI.GetClampImax(pinML));
        const FloatM1D priorClampImin    (VI.GetClampImin(pinML));
        const FloatM1D priorMeasureIRange(VI.GetMeasureIRange(pinML));
        const FloatM1D priorClampVmax    (VI.GetClampVmax(pinML));
        const FloatM1D priorClampVmin    (VI.GetClampVmin(pinML));
        const FloatM1D priorMeasureVRange(VI.GetMeasureVRange(pinML));

        PatchForceRangeIfNeed(priorForceVval, priorForceVrng);
        PatchForceRangeIfNeed(priorForceIval, priorForceIrng);

#if defined(DEBUG_SET_CHANNEL_SWITCHES)
        std::cerr << "ResetChanelSwitches [On Entry] : numPins = " << numPins << ", resistor = " << resistor << std::endl;
        std::cerr << "  priorGateState     = " << priorGateState << std::endl;
        std::cerr << "  priorForceType     = " << priorForceType << std::endl;
        std::cerr << "  priorForceVval     = " << priorForceVval << std::endl;
        std::cerr << "  priorForceVrng     = " << priorForceVrng << std::endl;
        std::cerr << "  priorMeasureVRange = " << priorMeasureVRange << std::endl;
        std::cerr << "  priorClampVmax     = " << priorClampVmax << std::endl;
        std::cerr << "  priorClampVmin     = " << priorClampVmin << std::endl;
        std::cerr << "  priorForceIval     = " << priorForceIval << std::endl;
        std::cerr << "  priorForceIrng     = " << priorForceIrng << std::endl;
        std::cerr << "  priorMeasureIRange = " << priorMeasureIRange << std::endl;
        std::cerr << "  priorClampImax     = " << priorClampImax << std::endl;
        std::cerr << "  priorClampImin     = " << priorClampImin << std::endl;
#endif

        hwc.usDelay().wait(reg.getTag(VI100_FORCE_CHANGE_TIME_US).get());
        if (!EnsureGateOffBeforeCalRelaySwitch(pinML, isCalRelayHotSwitchDebugging, cxt, file, line)) {
            // risk of hot switch
            return false;
        }

        using namespace VI100_SUP_LIB;
        using namespace LTXC::PHX_VI100::SEG1::VIC;
        std::map<const int, uint32_t> numHotSwitchBySegMap;
        uint32_t dbgConValue(0);
        uint32_t hotSwitchChk(0);
#ifdef ENABLE_HOT_SWITCH_DEBUG
        bool hotSwitchDetected(false);
#endif

        for (Core::SegmentRsrcIter segItr(pinRsrc); !segItr.atEnd(); ++segItr) {
            const int segId(segItr.getRegisterBus().getUid());
            reg.setResource(segItr.getFirstResourceItem());
            dbgConValue = reg.read(DBG_CON);
            numHotSwitchBySegMap.insert(std::make_pair(segId, dbgConValue));
        }

        // Go to 400nA clamps and 500nA Irange to avoid hot switch
        VERBOSE(VI.Force(pinML, VI_FORCE_V, VI100_DEF_FORCEV, VI100_DEF_FORCE_VRANGE, 500e-9, 400e-9, -400e-9, UTL_VOID));

        // Change the Cal connections
        LTXC::VI100_SUP_LIB::ChannelGangMgr::GetReference().ExpandGangResource(pinRsrc);

        VI100_CommonUtil::ConnectKelvinSwitches (pinRsrc, VI100_CommonUtil::HS_LCL | VI100_CommonUtil::LS_GND, VI100_CommonUtil::CONNECT);
        VI100_CommonUtil::ConnectVI100CalResistor(pinRsrc, resistor, VI100_CommonUtil::DISCONNECT);;
        VI100_CommonUtil::ConnectChannelSwitches(pinRsrc, VI100_CommonUtil::HF_CAL | VI100_CommonUtil::HS_CAL | VI100_CommonUtil::LS_CAL, VI100_CommonUtil::DISCONNECT);

        using namespace LTXC::PHX_VI100::SEG1::VIC;
        for (Core::SegmentRsrcIter segItr(pinRsrc); !segItr.atEnd(); ++segItr) {
            reg.setResource(segItr.getFirstResourceItem());
            reg.write(DUT_CONNECT, DUT_CONNECT_UPD_INV);
        }
        hwc.usDelay().wait(reg.getTag(VI100_CAL_SWITCH_DISCONNECT_SETTLE_TIME_US).get());

        // Restore the prior setting
        const Sites savedSites(ActiveSites);
        for (SiteIter sItr(savedSites.Begin()); !sItr.End(); ++sItr) {
            SITE site(sItr.GetValue());
            SiteSetRestore siteSetRestore(site);
            for (int i = 0; i < numPins; ++i) {
                if ( VI_FORCE_I == priorForceType[site][i] ) {
                    VERBOSE(VI.Force(pinML[i], VI_FORCE_V, priorForceVval[site][i], priorForceVrng[site][i], std::max(priorClampImax[site][i], -priorClampImin[site][i]), priorClampImax[site][i], priorClampImin[site][i], UTL_VOID));
                    VERBOSE(VI.Force(pinML[i], VI_FORCE_I, priorForceIval[site][i], priorForceIrng[site][i], priorMeasureVRange[site][i], priorClampVmax[site][i], priorClampVmin[site][i], UTL_VOID));
                } else {
                    VERBOSE(VI.Force(pinML[i], VI_FORCE_I, priorForceIval[site][i], priorForceIrng[site][i], VI100_DEF_MEASURE_VRANGE,    priorClampVmax[site][i], priorClampVmin[site][i], UTL_VOID));
                    VERBOSE(VI.Force(pinML[i], VI_FORCE_V, priorForceVval[site][i], priorForceVrng[site][i], priorMeasureIRange[site][i], priorClampImax[site][i], priorClampImin[site][i], UTL_VOID));
                    VERBOSE(VI.SetMeasureVRange(pinML[i], priorMeasureVRange[site][i]));
                }
            }
        }
        VERBOSE(VI.Gate(pinML, priorGateState));

        for (Core::SegmentRsrcIter segItr(pinRsrc); !segItr.atEnd(); ++segItr) {
            const int segId(segItr.getRegisterBus().getUid());
            reg.setResource(segItr.getFirstResourceItem());
            dbgConValue = reg.read(DBG_CON);
            hotSwitchChk = reg.read(HOTSWITCH_CHK);

            auto it(numHotSwitchBySegMap.find(segId));
            if ( it != numHotSwitchBySegMap.end() ) {
                if ( ((it->second >> DBG_CON_CNT_OFFSET) & DBG_CON_CNT) != ((dbgConValue >> DBG_CON_CNT_OFFSET) & DBG_CON_CNT) ) {
#ifdef ENABLE_HOT_SWITCH_DEBUG
                    hotSwitchDetected = true;
#endif
                    const int channel = VI100ConfigSupport::getRelChannelId(segItr.getFirstResourceItem());
                    const unsigned hotSwitchChkOpenErr ((hotSwitchChk & HOTSWITCH_CHK_OPEN_ERR)  >> HOTSWITCH_CHK_OPEN_ERR_OFFSET );
                    const unsigned hotSwitchChkCloseErr((hotSwitchChk & HOTSWITCH_CHK_CLOSE_ERR) >> HOTSWITCH_CHK_CLOSE_ERR_OFFSET);
                    std::cerr << cxt << ", File: " << file << ", Line: " << line << ", Hot Switch Detected! " << segItr.getRegisterBus().getName() << ", Chan: " << channel
                              << "; before switching DBG_CON=0x" << std::setw(8) << std::setfill('0') << std::hex << it->second << std::dec
                              << ", after switching DBG_CON=0x" << std::setw(8) << std::setfill('0') << std::hex << dbgConValue << std::dec
                              << "; HOTSWITCH_CHK[OPEN_ERR=0x" << std::setw(4) << std::setfill('0') << std::hex << hotSwitchChkOpenErr << std::dec
                              << ", CLOSE_ERR=0x" << std::setw(4) << std::setfill('0') << std::hex << hotSwitchChkCloseErr << std::dec << "]" << std::endl;
                    BREAKPOINT("CalRelayHotSwitchHappened", "ResetChannelSwitches", 1);
                }
            } else {
                std::cerr << "SW Error! Can't find numHotSwitchBySegMap entry for SegId: " << segId << std::endl;
            }
        }

#ifdef DEBUG_SET_CHANNEL_SWITCHES
        const VIGateStateM1D restoredGateState    (VI.GetGateState(pinML));
        const VIForceTypeM1D restoredForceType    (VI.GetForceType(pinML));
        const FloatM1D restoredForceVval    (VI.GetForceV(pinML));
        const FloatM1D restoredForceVrng    (VI.GetForceVRange(pinML));
        const FloatM1D restoredForceIval    (VI.GetForceI(pinML));
        const FloatM1D restoredForceIrng    (VI.GetForceIRange(pinML));
        const FloatM1D restoredClampImax    (VI.GetClampImax(pinML));
        const FloatM1D restoredClampImin    (VI.GetClampImin(pinML));
        const FloatM1D restoredMeasureIRange(VI.GetMeasureIRange(pinML));
        const FloatM1D restoredClampVmax    (VI.GetClampVmax(pinML));
        const FloatM1D restoredClampVmin    (VI.GetClampVmin(pinML));
        const FloatM1D restoredMeasureVRange(VI.GetMeasureVRange(pinML));

        std::cerr << "ResetChanelSwitches [After restore] : " << std::endl;
        if (restoredGateState != priorGateState)
            std::cerr << " [Restore Mismatch!]""  restoredGateState     = " << restoredGateState
                << "; priorGateState     = " << priorGateState << std::endl;
        if (restoredForceType != priorForceType)
            std::cerr << " [Restore Mismatch!]""  restoredForceType     = " << restoredForceType
                << "; priorForceType     = " << priorForceType << std::endl;
        if (restoredForceVval != priorForceVval)
            std::cerr << " [Restore Mismatch!]""  restoredForceVval     = " << restoredForceVval
                << "; priorForceVval     = " << priorForceVval << std::endl;
        if (restoredForceVrng != priorForceVrng)
            std::cerr << " [Restore Mismatch!]""  restoredForceVrng     = " << restoredForceVrng
                << "; priorForceVrng     = " << priorForceVrng << std::endl;
        if (restoredMeasureVRange != priorMeasureVRange)
            std::cerr << " [Restore Mismatch!]""  restoredMeasureVRange = " << restoredMeasureVRange
                << "; priorMeasureVRange = " << priorMeasureVRange << std::endl;
        if (restoredClampVmax != priorClampVmax)
            std::cerr << " [Restore Mismatch!]""  restoredClampVmax     = " << restoredClampVmax
                << "; priorClampVmax     = " << priorClampVmax << std::endl;
        if (restoredClampVmin != priorClampVmin)
            std::cerr << " [Restore Mismatch!]""  restoredClampVmin     = " << restoredClampVmin
                << "; priorClampVmin     = " << priorClampVmin << std::endl;
        if (restoredForceIval != priorForceIval)
            std::cerr << " [Restore Mismatch!]""  restoredForceIval     = " << restoredForceIval
                << "; priorForceIval     = " << priorForceIval << std::endl;
        if (restoredForceIrng != priorForceIrng)
            std::cerr << " [Restore Mismatch!]""  restoredForceIrng     = " << restoredForceIrng
                << "; priorForceIrng     = " << priorForceIrng << std::endl;
        if (restoredMeasureIRange != priorMeasureIRange )
            std::cerr << " [Restore Mismatch!]""  restoredMeasureIRange = " << restoredMeasureIRange
                << "; priorMeasureIRange = " << priorMeasureIRange << std::endl;
        if (restoredClampImax != priorClampImax)
            std::cerr << " [Restore Mismatch!]""  restoredClampImax     = " << restoredClampImax
                << "; priorClampImax     = " << priorClampImax << std::endl;
        if (restoredClampImin != priorClampImin)
            std::cerr << " [Restore Mismatch!]""  restoredClampImin     = " << restoredClampImin
                << "; priorClampImin     = " << priorClampImin << std::endl;
#endif
#ifdef ENABLE_HOT_SWITCH_DEBUG
        return(hotSwitchDetected == false);
#else
        return(true);
#endif
    }

    //----------------------------------------------------------------------------
    // read segment register
    void readSegmentRegister(PinML const &pins, unsigned int func, const char* regName = "EVRDBG") {
        if (!pins.ValidGroup())
          return;
        IMPORT_UT_CONTEXT();
        Core::Register &reg(Core::HWContext::getCurrentThreadHWContext().getRegister());
        utl_IPinML const iPins(UTL_GetInternalPinML(pins));
        for (Core::SegmentRsrcIter segIter(iPins.GetFilteredTesterBusResource()); !segIter.atEnd(); ++segIter) {
            RegisterBus &regbus(segIter.getRegisterBus());
            reg.setRegisterBus(regbus);
            std::cout << "  " << regName << ", " << regbus.getName() << ",0x" << std::hex << reg.read(func) << std::dec;
            if (verboseLevel() >= 5 && !strcmp(regName, "EVRDBG")) { // also dump evt line mod16 counter ITRG_CSR_CTR (EVRDBG_EV=last received evt line)
              std::cout << ",   ITRG_CSR_P,ITRG_CSR,CTR";
              reg.write(PHX_VI100::SEG1::VIC::ITRG_CSR_P, PHX_VI100::SEG1::VIC::ITRG_CSR_P_NUM_WE);
              for (int edx(0); edx < LTXC::PHX_VI100::ITRG_CSR_DEPTH; ++edx) {
                std::cout << ", P" << (reg.read(PHX_VI100::SEG1::VIC::ITRG_CSR_P) & PHX_VI100::SEG1::VIC::ITRG_CSR_P_NUM);
                unsigned regVal(reg.read(PHX_VI100::SEG1::VIC::ITRG_CSR)); // separate line because ITRG_CSR_P auto-incr
                std::cout << ",0x" << std::hex << regVal << "," << std::dec << ((regVal & PHX_VI100::SEG1::VIC::ITRG_CSR_CTR)>>PHX_VI100::SEG1::VIC::ITRG_CSR_CTR_OFFSET);
              }
            }
            std::cout << std::endl;
        }
    }

    //----------------------------------------------------------------------------
    // write segment register - defered until FW needed it.
    // void writeSegmentItrgCsrDly(PinML const &pins, uint32_t val) {
    //     if (!pins.ValidGroup()){
    //         VERBOSE_TEXT(std::cout << "Pins are invalid." << std::endl);
    //         return;
    //     }
    //     Core::Register &reg(Core::HWContext::getCurrentThreadHWContext().getRegister());
    //     utl_IPinML const iPins(UTL_GetInternalPinML(pins));
    //     for (Core::SegmentRsrcIter segIter(iPins.GetFilteredTesterBusResource()); !segIter.atEnd(); ++segIter) {
    //         RegisterBus &regbus(segIter.getRegisterBus());
    //         reg.setRegisterBus(regbus);
    //         reg.write(PHX_VI100::SEG1::VIC::ITRG_CSR_P, PHX_VI100::SEG1::VIC::ITRG_CSR_P_NUM_WE);
    //         for (int edx(0); edx < LTXC::PHX_VI100::ITRG_CSR_DEPTH; ++edx) {
    //             reg.write(PHX_VI100::SEG1::VIC::ITRG_CSR, PHX_VI100::SEG1::VIC::ITRG_CSR_DLY_WE | val);
    //         }
    //     }
    // }

    //--------------------------------------------------------------------------
    void DisplayEventConfig(int line)
    {
        VERBOSE_TEXT(std::cout << "-- DisplayEventConfig line " << line << std::endl);
        LTXC::Core::TesterBusIf().displayEventConfig(std::cout);
    }

    //--------------------------------------------------------------------------
    void DisplayEvents(int line)
    {
        VERBOSE_TEXT(std::cout << "-- DisplayEvents line " << line << std::endl);
        LTXC::Core::TesterBusIf().displayEvents(std::cout);
    }

    //----------------------------------------------------------------------------
    // Source/Measure trigger helper for HUT
    // This class is meant for SYSTRIGOUT pins to generate triggers from THCTL
    class TriggerGenerator
    {
    public:
        TriggerGenerator(PinML const &trOutMsr, PinML const &trOutSrc, unsigned numTriggers, double trInterval_s, StringS const &syncRefMsr = UTL_VOID, StringS const &syncRefSrc = UTL_VOID, double const trSrcDelay_s = 0) :
            startSeqName("StartSyncBurst"), stepSeqName("StepSyncBurst"),
            trOutMsr(trOutMsr), trOutSrc(trOutSrc),
            isSyncRefMsr(syncRefMsr.Length() > 0 && trOutMsr.ValidGroup()),
            isSyncRefSrc(syncRefSrc.Length() > 0 && trOutSrc.ValidGroup()),
            numTriggers(numTriggers),
            trSrcDelay(trSrcDelay_s),
            trInterval(trInterval_s) {
            trSrcDelay = (trOutSrc.ValidGroup() ? std::max(trSrcDelay, 0.0) : 0.0);
            trInterval = (std::max(trInterval - trSrcDelay, 0.0));
            bool const isTrSrcDelayAboveMin(trSrcDelay >= 5e-7); // min seq wait delay
            bool const isTrIntervalAboveMin(trInterval >= 5e-7); // min seq wait delay
            if (isSyncRefMsr)
                VERBOSE(SYS.ConnectSyncRef(trOutMsr, syncRefMsr));
            if (isSyncRefSrc)
                VERBOSE(SYS.ConnectSyncRef(trOutSrc, syncRefSrc));
            if (verboseLevel() >= 5)
                std::cout <<"TriggerGenerator trOutMsr,"<<trOutMsr<<", trOutSrc,"<<trOutSrc<<", numTriggers,"<<numTriggers<<", trInterval,"<<trInterval<<", syncRefMsr,"<<syncRefMsr<<", syncRefSrc,"<<syncRefSrc<<", isSyncRefMsr,"<<isSyncRefMsr<<", isSyncRefSrc,"<<isSyncRefSrc<<std::endl;
            Resource evsLinks("IMA0_EVSLINKS"); // THCTL event switch links resources
            LTXC::Core::HWContext &hwc(LTXC::Core::HWContext::getCurrentThreadHWContext());

            { // Create data sequence for StartSyncBurst: trig trOutMsr, trig trOutSrc
                // do not VERBOSE within time sensitive seq recording
                VERBOSE(SEQ.BeginRecording(startSeqName));
                LTXC::Core::Register &reg(hwc.getRegister());
                reg.setResource(evsLinks); // This will allocate the HW data sequencer
                // SEQ.Wait(1.0e-3); // FIXME dlam is it needed? which value?
                if (trOutMsr.ValidGroup())
                    SYS.GenerateTrigger(trOutMsr); // trigger measure
                if (trOutSrc.ValidGroup()) {
                    if (isTrSrcDelayAboveMin)
                        SEQ.Wait(trSrcDelay);
                    SYS.GenerateTrigger(trOutSrc); // trigger source
                }
                VERBOSE(SEQ.EndRecording());
            }

            { // Create data sequence to StepSyncBurst: loop numTriggers { trig trOutMsr, trig trOutSrc, wait trInterval }
                // do not VERBOSE within time sensitive seq recording
                VERBOSE(SEQ.BeginRecording(stepSeqName));
                LTXC::Core::Register &reg(hwc.getRegister());
                reg.setResource(evsLinks); // This will allocate the HW data sequencer
                // SEQ.Wait(1.0e-3); // FIXME dlam is it needed? which value?
                for (int idx(0); idx < numTriggers; ++idx) {
                    if (trOutMsr.ValidGroup())
                        SYS.GenerateTrigger(trOutMsr); // trigger measure
                    if (trOutSrc.ValidGroup()) {
                        if (isTrSrcDelayAboveMin)
                            SEQ.Wait(trSrcDelay);
                        SYS.GenerateTrigger(trOutSrc); // trigger source
                    }
                    if (isTrIntervalAboveMin)
                        SEQ.Wait(trInterval);
                }
                VERBOSE(SEQ.EndRecording());
            }
        }

        ~TriggerGenerator() {
            if (isSyncRefMsr)
                VERBOSE(SYS.DisconnectSyncRef(trOutMsr));
            if (isSyncRefSrc)
                VERBOSE(SYS.DisconnectSyncRef(trOutSrc));
            VERBOSE(SEQ.DeleteAll());
        }

        // useSeq=false for debug to use direct SYS calls instead of time controlled data sequencer
        // pins for debug to dump seg register EVRDBG readback
        bool run(VITriggerTypeS const &trigType, bool useSeq = true, PinML const &pins = UTL_VOID) {
            bool timedOut(false);
            using LTXC::PHX_VI100::SEG1::VIC::EVRDBG;
            if (useSeq) { // run data sequencer
                double timeOut(numTriggers * (trSrcDelay + trInterval) * 2); // Multiply by 2 for padding.
                VERBOSE(SEQ.SetTimeout(timeOut <= 5e-7 ? 3.0 : timeOut));
                if (trigType == VI_TRIGGER_START)
                    VERBOSE(SEQ.Start(startSeqName));
                else
                    VERBOSE(SEQ.Start(stepSeqName));

                // For THCTL Sequencer to see the event folders need to dump EventConfig and DisplayEvents before SEQ.Wait,
                // otherwise the sequencer will clear them.
                if(verboseLevel() >= 5) {
                    LTXC::Cosmos::MicroSecDelay::wait(10000);
                    readSegmentRegister(pins, EVRDBG);
                    DisplayEventConfig(__LINE__);
                    DisplayEvents(__LINE__);
                    BREAKPOINT("AfterTrigger", "Before SEQ.Stop", 1);
                }

                VERBOSE(timedOut = SEQ.Wait());
                VERBOSE(SEQ.Stop());
            }
            // The generated triggers might have some jitter that could reach more than 200us depending on many factors (CPU load, etc.).
            // Please check and select a sufficient measure delay value to avoid failures that sometimes occur during loop testing.
            // (In the failed log, there might be a 1 or 2-sample delay between the actual results and the expected results.)
            else if (trigType == VI_TRIGGER_START) { // direct start trigger
                if (verboseLevel() >= 5) {
                   if (trOutMsr.ValidGroup())
                       VERBOSE(SYS.GenerateTrigger(trOutMsr));
                   readSegmentRegister(pins, EVRDBG);
                   if (trOutSrc.ValidGroup()) {
                       VERBOSE(TIME.Wait(trSrcDelay));
                       VERBOSE(SYS.GenerateTrigger(trOutSrc));
                   }
                }
                else { // no VERBOSE to minimize time distortion
                   if (trOutMsr.ValidGroup())
                       SYS.GenerateTrigger(trOutMsr);
                   if (trOutSrc.ValidGroup()) {
                       TIME.Wait(trSrcDelay);
                       SYS.GenerateTrigger(trOutSrc);
                   }
                }
            }
            else { // direct step trigger
                if (verboseLevel() >= 5)
                   for (int idx(0); idx < numTriggers; ++idx) {
                       if (trOutMsr.ValidGroup())
                           VERBOSE(SYS.GenerateTrigger(trOutMsr)); // trigger measure
                       readSegmentRegister(pins, EVRDBG);
                       //VERBOSE(TIME.Wait(trInterval)); // FIXME dlam need to rework timing once trOutSrc is used for waveform sampling
                       if (trOutSrc.ValidGroup()) {
                            VERBOSE(TIME.Wait(trSrcDelay));
                           VERBOSE(SYS.GenerateTrigger(trOutSrc)); // trigger source
                       }
                       readSegmentRegister(pins, EVRDBG);
                       VERBOSE(TIME.Wait(trInterval));
                   }
                else // no VERBOSE to minimize time distortion
                   for (int idx(0); idx < numTriggers; ++idx) {
                       if (trOutMsr.ValidGroup())
                           SYS.GenerateTrigger(trOutMsr); // trigger measure
                       //TIME.Wait(trInterval); // FIXME dlam need to rework timing once trOutSrc is used for waveform sampling
                       if (trOutSrc.ValidGroup()) {
                           TIME.Wait(trSrcDelay);
                           SYS.GenerateTrigger(trOutSrc); // trigger source
                       }
                       TIME.Wait(trInterval);
                   }
            }
            return timedOut;
        }

    private:
        const StringS startSeqName, stepSeqName;
        PinML const trOutMsr, trOutSrc;
        bool const isSyncRefMsr, isSyncRefSrc;
        unsigned const numTriggers;
        double trSrcDelay;
        double trInterval;
    };

    //----------------------------------------------------------------------------
    class KillCout
    {
    public:
        KillCout() { std::cout.setstate(std::ios_base::badbit); }
        ~KillCout() { std::cout.clear(); }
    };

    //----------------------------------------------------------------------------
    void ClearEvents()
    {
        KillCout kc;
        LTXC::Core::TesterBusIf().displayEvents(std::cout);
    }

    bool PrepSyncTable(const char *Name)
    {
        bool ret = false;
        BaseSymbol *symb = TR_FindSymbol(Name);
        if (symb != NULL)
            ret = ((EVO_SyncReference *) symb)->Execute();
        return ret;
    }

    //----------------------------------------------------------------------------
#ifdef ACTIVE_SETTLE_CONTROL_ENABLED
    class ActiveSettleControlRestore
    {
    public:
      ActiveSettleControlRestore(PinML const &pins, unsigned actSettleTime_us)
        {
            // Need pins to get and store the previous ACT_SETTLE value for destructor to use.
            using namespace LTXC::PHX_VI100::SEG1::VIC;
            numPins = pins.GetNumPins();
            pinML = pins;
            iPins = UTL_GetInternalPinML(pins);
            prevActSettleVal = regRead(pins, ACT_SETTLE, ACT_SETTLE_VAL, ACT_SETTLE_VAL_OFFSET);

            constexpr uint32_t actSettleTimeLsb(4);
            uint32_t actSettleTimeVal = static_cast<uint32_t>((actSettleTime_us + (actSettleTimeLsb - 1))/actSettleTimeLsb);
            VERBOSE_TEXT(std::cout << "ActiveSettleControlRestore actSettleTime_us: " << actSettleTime_us << " actSettleTimeVal: " << actSettleTimeVal << std::endl);
            bool result = LTXC::VI100_SUP_LIB::ActiveSettleControl::GetInstance().SetActiveSettle(actSettleTime_us);
            if ( false == result ) {
                IMPORT_UT_CONTEXT(); // This allows us to use CHECK macros
                std::ostringstream stm;
                stm << "The value of ActSettleTime_us results in an invalid ACT_SETTLE.VAL=0x"
                    << std::setw(8) << std::setfill('0') << std::hex << actSettleTimeVal << std::dec << ".\nSkipping modification of ACT_SETTLE!";
                VERBOSE_TEXT(std::cout << stm.str().c_str() << std::endl);
                CHECK(false);
            }
         }

        ~ActiveSettleControlRestore()
        {
            // all values of prevActSettleVal should be the same.  Use the first value.
            using namespace LTXC::PHX_VI100::SEG1::VIC;
            constexpr uint32_t actSettleTimeLsb(4);
            utl_IPinMLIter pinItr;
            utl_IRUnsignedM1DIter prevActSettleIter(prevActSettleVal, pinItr);
            pinItr = iPins.Begin();
            unsigned actSettleTimeVal = *prevActSettleIter;
            unsigned actSettleTime_us = actSettleTimeVal * actSettleTimeLsb;
            VERBOSE_TEXT(std::cout << "ActiveSettleControlRestore destructor actSettleTime_us: " << actSettleTime_us << " actSettleTimeVal: " << actSettleTimeVal << std::endl);

            bool result = LTXC::VI100_SUP_LIB::ActiveSettleControl::GetInstance().SetActiveSettle(actSettleTime_us);
            if ( false == result ) {
                IMPORT_UT_CONTEXT(); // This allows us to use CHECK macros
                std::ostringstream stm;
                stm << "The value of ActSettleTime_us results in an invalid ACT_SETTLE.VAL=0x"
                    << std::setw(8) << std::setfill('0') << std::hex << actSettleTimeVal << std::dec << ".\nSkipping modification of ACT_SETTLE!";
                VERBOSE_TEXT(std::cout << stm.str().c_str() << std::endl);
                CHECK(false);
            }
        }

    private:
        uint32_t numPins;
        PinML pinML;
        utl_IPinML iPins;
        UnsignedM1D prevActSettleVal;
    };
#endif

    void ClearActSettleTimeout(PinML const &pins)
    {
        utl_IPinML iPinML (UTL_GetInternalPinML(pins));
        VI100_CommonUtil::ClearActSettleTimeout(iPinML);
    }

    //----------------------------------------------------------------------------
    // Provide and cache some of the segment information
    class SegmentInfo
    {
    public:
        static constexpr int CPIN_SEG_INDEX = 0;
        static constexpr int VIC_SEG1_INDEX  = 1;
        static constexpr int VIC_SEG2_INDEX  = 2;
        static char const *const CPIN_SEG_NAME;
        static char const *const VIC_SEG1_NAME;
        static char const *const VIC_SEG2_NAME;

    private:
        static std::map<int, Core::RegisterBus&> cpinSegRegisterBusMap;
        static std::map<int, Core::RegisterBus&> vicSeg1RegisterBusMap;
        static std::vector<std::pair<int, std::reference_wrapper<Core::RegisterBus>>> cpinSegRegisterBuses;
        static std::vector<std::pair<int, std::reference_wrapper<Core::RegisterBus>>> vicSeg1RegisterBuses;

    public:
        static void CacheCpinSegRegisterBus(int slotId, Core::RegisterBus& regBus)
        {
            if (cpinSegRegisterBusMap.find(slotId) == cpinSegRegisterBusMap.end()) {
                cpinSegRegisterBusMap.emplace(slotId, regBus);
            }
        }

        static void CacheVicSeg1RegisterBus(int slotId, Core::RegisterBus& regBus)
        {
            if (vicSeg1RegisterBusMap.find(slotId) == vicSeg1RegisterBusMap.end()) {
                vicSeg1RegisterBusMap.emplace(slotId, regBus);
            }
        }

        static std::reference_wrapper<Core::RegisterBus> GetCpinSegRegisterBus(int slotId)
        {
            auto found = cpinSegRegisterBusMap.find(slotId);
            if (found != cpinSegRegisterBusMap.end()) {
                return found->second;
            }
            std::stringstream ss;
            ss << "Can't find CPIN register bus of slot " << slotId << ".";
            COSMOS_THROW(Cosmos::RuntimeError, "VI100 registerBus access error", ss.str().c_str());
        }

        static std::reference_wrapper<Core::RegisterBus> GetVicSeg1RegisterBus(int slotId)
        {
            auto found = vicSeg1RegisterBusMap.find(slotId);
            if (found != vicSeg1RegisterBusMap.end()) {
                return found->second;
            }
            std::stringstream ss;
            ss << "Can't find VIC SEG1 register bus of slot " << slotId << ".";
            COSMOS_THROW(Cosmos::RuntimeError, "VI100 registerBus access error", ss.str().c_str());
        }

        static const std::vector<std::pair<int, std::reference_wrapper<Core::RegisterBus>>>& GetAllCpinSegRegisterBuses()
        {
            if (cpinSegRegisterBusMap.empty()) {
                COSMOS_THROW(Cosmos::RuntimeError, "VI100 registerBus access error", "Need to cache the CPIN register buses first.");
            }

            const auto size(cpinSegRegisterBusMap.size());
            if (cpinSegRegisterBuses.size() != size) {
                std::vector<std::pair<int, std::reference_wrapper<Core::RegisterBus>>>().swap(cpinSegRegisterBuses);
                cpinSegRegisterBuses.reserve(size);
                for (auto it = cpinSegRegisterBusMap.begin(); it != cpinSegRegisterBusMap.end(); ++it) {
                    cpinSegRegisterBuses.emplace_back(it->first, it->second);
                }
            }
            return cpinSegRegisterBuses;
        }

        static const std::vector<std::pair<int, std::reference_wrapper<Core::RegisterBus>>>& GetAllVicSeg1RegisterBuses()
        {
            if (vicSeg1RegisterBusMap.empty()) {
                COSMOS_THROW(Cosmos::RuntimeError, "VI100 registerBus access error", "Need to cache the VIC SEG1 register buses first.");
            }

            const auto size(vicSeg1RegisterBusMap.size());
            if (vicSeg1RegisterBuses.size() != size) {
                std::vector<std::pair<int, std::reference_wrapper<Core::RegisterBus>>>().swap(vicSeg1RegisterBuses);
                vicSeg1RegisterBuses.reserve(size);
                for (auto it = vicSeg1RegisterBusMap.begin(); it != vicSeg1RegisterBusMap.end(); ++it) {
                    vicSeg1RegisterBuses.emplace_back(it->first, it->second);
                }
            }
            return vicSeg1RegisterBuses;
        }
    };
    char const *const SegmentInfo::CPIN_SEG_NAME = "Seg0";
    char const *const SegmentInfo::VIC_SEG1_NAME = "Seg1";
    char const *const SegmentInfo::VIC_SEG2_NAME = "Seg2";
    std::map<int, Core::RegisterBus&> SegmentInfo::cpinSegRegisterBusMap;
    std::map<int, Core::RegisterBus&> SegmentInfo::vicSeg1RegisterBusMap;
    std::vector<std::pair<int, std::reference_wrapper<Core::RegisterBus>>> SegmentInfo::cpinSegRegisterBuses;
    std::vector<std::pair<int, std::reference_wrapper<Core::RegisterBus>>> SegmentInfo::vicSeg1RegisterBuses;

    //----------------------------------------------------------------------------
    // Helper for high voltage support
    class HVHelper
    {
    public:
        enum HvAuthzdOvrState {
            Bypass,
            OvrDrive0,
            OvrDrive1,
        };

    private:
        static constexpr double HIGH_VOLTAGE = 45.0; // skip HUT tests that try FV > 45v or VClampHi > 45v when skipHVTesting is active
                                                     // - not so much for safety reasons as we would expect a test to fail if it was looking for more than 45V
                                                     //   when the 100v power source is disabled due to the high voltage not being authorized.
        HvAuthzdOvrState hvAuthzdOvrState;
        int32_t powerUpDelay_us;
        int32_t powerDownDelay_us;
        bool highVoltageOverrideAllowed;
        bool skipHVTesting;

        void AlterHvAuthorized(Core::Register& reg, int slotId, Core::RegisterBus& cpinRegBus, const HvAuthzdOvrState state)
        {
            using namespace LTXC::PHX_VI100;

            uint32_t hvAuthzdOvr = 0;
            switch(state) {
                case Bypass:
                    hvAuthzdOvr = SEG0::CPIN::SEG0_CTL_HVAUTHZD_OVR_WE;
                    break;
                case OvrDrive0:
                    hvAuthzdOvr = SEG0::CPIN::SEG0_CTL_HVAUTHZD_OVR_WE | (0x2 << LTXC::PHX_VI100::SEG0::CPIN::SEG0_CTL_HVAUTHZD_OVR_OFFSET);
                    break;
                case OvrDrive1:
                    hvAuthzdOvr = SEG0::CPIN::SEG0_CTL_HVAUTHZD_OVR_WE | LTXC::PHX_VI100::SEG0::CPIN::SEG0_CTL_HVAUTHZD_OVR;
                    break;
            }

            reg.setRegisterBus(cpinRegBus);
            reg.write(LTXC::PHX_VI100::SEG0::CPIN::SEG0_CTL, hvAuthzdOvr);
        }

    public:
        // To read the VIC_STAT.HVAUTHZD
        static uint32_t ReadVicStatHvAuthzd(Core::Register& reg, Core::RegisterBus& vicRegBus, bool displayVicStatValue = false)
        {
            using namespace LTXC::PHX_VI100::SEG1::VIC;
            reg.setRegisterBus(vicRegBus);
            const uint32_t vicStat(reg.read(VIC_STAT));
            if (displayVicStatValue) {
                dprintf("VIC_STAT: 0x%08x\n", vicStat);
            }
            return ((vicStat & VIC_STAT_HVAUTHZD) >> VIC_STAT_HVAUTHZD_OFFSET);
        }

        HVHelper()
            : hvAuthzdOvrState(Bypass), highVoltageOverrideAllowed(false), skipHVTesting(false)
        {
        }

        bool Setup(Core::Register& reg, bool allowingHighVoltageOverride, int hVPowerUpDelay_us, int hVPowerDownDelay_us, bool checkVicStatValue, bool displayVicStatValue)
        {
            static constexpr int32_t MIN_HV_POWER_UP_DOWN_DELAY_US = 1; // 1 us
            static constexpr int32_t MAX_HV_POWER_UP_DOWN_DELAY_US = 600000000; // 10 minutes

            bool successfulSetup(true);
            hvAuthzdOvrState = Bypass;
            highVoltageOverrideAllowed = allowingHighVoltageOverride;
            powerUpDelay_us   = std::min(MAX_HV_POWER_UP_DOWN_DELAY_US, std::max(MIN_HV_POWER_UP_DOWN_DELAY_US, hVPowerUpDelay_us));
            powerDownDelay_us = std::min(MAX_HV_POWER_UP_DOWN_DELAY_US, std::max(MIN_HV_POWER_UP_DOWN_DELAY_US, hVPowerDownDelay_us));

            skipHVTesting = false;
            for (auto& slotRegBusPair : SegmentInfo::GetAllVicSeg1RegisterBuses()) {
                const int slotId(slotRegBusPair.first);
                Core::RegisterBus& vicRegBus(slotRegBusPair.second);
                uint32_t vicStatHvAuthzd(ReadVicStatHvAuthzd(reg, vicRegBus, displayVicStatValue));
                if (vicStatHvAuthzd != 1) {
                    if (highVoltageOverrideAllowed) {
                        Core::RegisterBus& cpinRegBus(SegmentInfo::GetCpinSegRegisterBus(slotId));
                        AlterHvAuthorized(reg, slotId, cpinRegBus, OvrDrive1);
                        if (checkVicStatValue && (vicStatHvAuthzd = ReadVicStatHvAuthzd(reg, vicRegBus, displayVicStatValue)) != 1) {
                            successfulSetup = false;
                        }
                        else {
                            hvAuthzdOvrState = OvrDrive1;
                        }
                    }
                    else { // EnableHighVoltageOverride is false
                        dprintf("%s:%d: warning: %s\n", __FILE__, __LINE__, "HV is not authorized and HV testing will be skipped.");
                    }
                }
                skipHVTesting = skipHVTesting || (vicStatHvAuthzd != 1);
            }

            return successfulSetup;
        }

        bool Reset(Core::Register& reg)
        {
            if (Bypass == hvAuthzdOvrState) {
                return true;
            }

            EnableHvAuthorized(reg, Bypass);
            skipHVTesting = false;
            for (auto& slotRegBusPair : SegmentInfo::GetAllVicSeg1RegisterBuses()) {
                const int slotId(slotRegBusPair.first);
                Core::RegisterBus& vicRegBus(slotRegBusPair.second);
                uint32_t vicStatHvAuthzd(ReadVicStatHvAuthzd(reg, vicRegBus));
                skipHVTesting = skipHVTesting || (vicStatHvAuthzd != 1);
            }
            return true;
        }

        HvAuthzdOvrState GetHvAuthzdOvrState()
        {
            return hvAuthzdOvrState;
        }

        void EnableHvAuthorized(Core::Register& reg, HvAuthzdOvrState state)
        {
            using namespace LTXC::PHX_VI100;
            if (!highVoltageOverrideAllowed) {
                return;
            }

            if (state == hvAuthzdOvrState) {
                return;
            }

            // For each slot, set its CPIN SEG0 register bit to enable the high voltage override
            for (auto& slotRegBusPair : SegmentInfo::GetAllCpinSegRegisterBuses()) {
                const int slotId(slotRegBusPair.first);
                Core::RegisterBus& cpinRegBus(slotRegBusPair.second);
                AlterHvAuthorized(reg, slotId, cpinRegBus, state);
            }

            //
            Core::HWContext& hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
            if (state == Bypass || state == OvrDrive0) {
                hwc.usDelay().wait(powerDownDelay_us);
                skipHVTesting = true;
            } else if (state == 1) {
                hwc.usDelay().wait(powerUpDelay_us);
                skipHVTesting = false;
            }

            hvAuthzdOvrState = state;
        }

        bool IsSkipping(double voltage)
        {
            return skipHVTesting && (voltage > HIGH_VOLTAGE);
        }

        bool IsSkipping(const FloatM1D& voltageM1D)
        {
            return skipHVTesting && (voltageM1D > HIGH_VOLTAGE);
        }

        // If skipHVTesting is true, the test case which has a force voltage higher than HIGH_VOLTAGE will be filtered out
        std::vector<double> HVFilter(std::initializer_list<double> l)
        {
            std::vector<double> result;
            for (const double& elem : l) {
                if (!IsSkipping(elem)) {
                    result.push_back(elem);
                }
            }
            return result;
        }

        // If skipHVTesting is true, the test case which has a force voltage higher than HIGH_VOLTAGE will be filtered out
        template<class Type>
        std::vector<Type> HVFilter(std::initializer_list<Type> l, std::function<double(const Type&)> getVoltageFromElem)
        {
            std::vector<Type> result;
            for (const Type& elem : l) {
                if (!IsSkipping(getVoltageFromElem(elem))) {
                    result.push_back(elem);
                }
            }
            return result;
        }

        // If skipHVTesting is true, the test case which has a force voltage higher than HIGH_VOLTAGE will be filtered out
        template<class Type>
        std::vector<Type> HVFilter(std::vector<Type> l, std::function<double(const Type&)> getVoltageFromElem)
        {
            std::vector<Type> result;
            for (const Type& elem : l) {
                if (!IsSkipping(getVoltageFromElem(elem))) {
                    result.push_back(elem);
                }
            }
            return result;
        }
    };

    // Check the actual against the minimum FPGA revisions
    class FpgaRev
    {
    public:
        const std::string Name;
        const unsigned Major, Minor, Rev;

    public:
        FpgaRev(const std::string& Name, unsigned Major, unsigned Minor, unsigned Rev)
            : Name(Name), Major(Major), Minor(Minor), Rev(Rev)
        {}

        bool operator >=(const FpgaRev &rhs) const
        {
            static constexpr unsigned eachNumberBits  (8);
            // If it is a debug revision, the Major number counts down from 255 to 128.
            static constexpr unsigned debugVersionMask(0x80);
// std::cout << "@Major: " << Major << ", debugVersionMask: " << debugVersionMask << std::endl;
            if (isSimMode) {
                return true;
            }

            // Debug revision have the same Minor and Rev. The Major number should be less than rhs.
            if (Major & debugVersionMask) {
                return Minor == rhs.Minor && Rev == rhs.Rev && Major <= rhs.Major;
            }

            const unsigned revision   ((Major     << eachNumberBits | Minor    ) << eachNumberBits | Rev    );
            const unsigned rhsRevision((rhs.Major << eachNumberBits | rhs.Minor) << eachNumberBits | rhs.Rev);
            return revision >= rhsRevision;
        }

        void Display() const
        {
            std::cout << "        " << Name << ": " << Major << "." << Minor << "." << Rev << std::endl;
        }

        void Display(int slot) const
        {
            std::cout << "       Slot " << std::setw(2) << std::setfill(' ') << slot << ", ";
            BoolS slotValid(false);
            StringS1D Info = SYS.GetHardwareType(slot, slotValid);
            //CHECK_EQUAL(true, slotValid);
            if ( slotValid ) {
                //CHECK_EQUAL(1, Info.GetSize());
                RStringS1DIter instr = Info.Begin();
                std::cout << "HWType " << *instr << ", ";
            }
            std::cout << Name << ": " << Major << "." << Minor << "." << Rev << std::endl;
        }
    };

    //----------------------------------------------------------------------------
    struct DefaultRegList
    {
        const char*    regName;
        const uint32_t regNo;
        const std::vector<RegisterFieldTest> regFieldTest;
    };

    const std::list<DefaultRegList> getRegDefValLists(const bool isCheckMeasureDiff, const bool isCheckWaveformLevel)
    {
        using namespace SEG1::VIC;
        using namespace SEG1::CPIN;

        std::list<DefaultRegList> regDefValLists = {
#if 0 // FIXME: will complete in Sprint25. [Driver: (Sprint25) - ITRG_CSR should be used for positive measure trigger delays.]
            { ITRG_CSR_REG_NAME,        ITRG_CSR,       {{ ITRG_CSR_CTRM,               ITRG_CSR_CTRM_OFFSET,               0 },
                                                         { ITRG_CSR_CTR,                ITRG_CSR_CTR_OFFSET,                0 },
                                                         { ITRG_CSR_DLY,                ITRG_CSR_DLY_OFFSET,               10 }}},
            { ITRG_CSR_P_REG_NAME,      ITRG_CSR_P,     {{ ITRG_CSR_P_ENEVA,            ITRG_CSR_P_ENEVA_OFFSET,            0 },
                                                         { ITRG_CSR_P_NUM,              ITRG_CSR_P_NUM_OFFSET,              0 }}},
#endif
            { FCM_CSR_REG_NAME,         FCM_CSR,        {{ FCM_CSR_BW,                  FCM_CSR_BW_OFFSET,                  0 },
                                                         { FCM_CSR_CAL_BYPASS,          FCM_CSR_CAL_BYPASS_OFFSET,          1 }, //NOTE: FCM_CSR.CAL_BYPASS default is 0, set it to 1, because we don't want the CAL behavior to affect the HUT.
                                                         { FCM_CSR_GANG,                FCM_CSR_GANG_OFFSET,                0 },
                                                         { FCM_CSR_AMC,                 FCM_CSR_AMC_OFFSET,                 0 },
                                                         { FCM_CSR_FV_RNG,              FCM_CSR_FV_RNG_OFFSET,              1 },
                                                         { FCM_CSR_MVD_RNG,             FCM_CSR_MVD_RNG_OFFSET,             2 },
                                                         { FCM_CSR_MV_RNG,              FCM_CSR_MV_RNG_OFFSET,              6 },
                                                         { FCM_CSR_IRNG,                FCM_CSR_IRNG_OFFSET,                4 },
                                                         { FCM_CSR_FV_MODE,             FCM_CSR_FV_MODE_OFFSET,             1 }}},
            { FV_REF_REG_NAME,          FV_REF,         {{ FV_REF_SET_VAL,              FV_REF_SET_VAL_OFFSET,              0 }}},
            { FI_REF_REG_NAME,          FI_REF,         {{ FI_REF_SET_VAL,              FI_REF_SET_VAL_OFFSET,              0 }}},
            { ICL_REF_REG_NAME,         ICL_REF,        {{ ICL_REF_SRC,                 ICL_REF_SRC_OFFSET,                 ClampsI::GetIclSrc(VI100_DEF_CLAMPI_MAX, VI100_DEF_MEASURE_IRANGE, 1) },
                                                         { ICL_REF_SNK,                 ICL_REF_SNK_OFFSET,                 ClampsI::GetIclSnk(VI100_DEF_CLAMPI_MIN, VI100_DEF_MEASURE_IRANGE, 1) }}},
            { VCL_REF_REG_NAME,         VCL_REF,        {{ VCL_REF_HI,                  VCL_REF_HI_OFFSET,                  ClampsV::GetVclHi(VI100_DEF_CLAMPV_MAX) },
                                                         { VCL_REF_LO,                  VCL_REF_LO_OFFSET,                  ClampsV::GetVclLo(VI100_DEF_CLAMPV_MIN) }}},
            { DIG_CSR_REG_NAME,         DIG_CSR,        {{ DIG_CSR_ARM,                 DIG_CSR_ARM_OFFSET,                 0 },
                                                         { DIG_CSR_EN,                  DIG_CSR_EN_OFFSET,                  0 },
                                                         { DIG_CSR_TRE,                 DIG_CSR_TRE_OFFSET,                 0 },
                                                         { DIG_CSR_TR,                  DIG_CSR_TR_OFFSET,                  0 },
                                                         { DIG_CSR_COUNT,               DIG_CSR_COUNT_OFFSET,               1 }}},
#if 0 // FIXME: will complete in Sprint25. [Driver: (Sprint25) - DIG_START should be used for negative measure trigger delays.]
            { DIG_START_REG_NAME,       DIG_START,      {{ DIG_START_DLY,               DIG_START_DLY_OFFSET,               0 }}},
#endif
            { DIG_STEP_REG_NAME,        DIG_STEP,       {{ DIG_STEP_STEP,               DIG_STEP_STEP_OFFSET,               0 },
                                                         { DIG_STEP_DLY,                DIG_STEP_DLY_OFFSET,                0 }}},
            { DIG_AVG_REG_NAME,         DIG_AVG,        {{ DIG_AVG_COUNT,               DIG_AVG_COUNT_OFFSET,               0 }}},
            { RAIL_REF_REG_NAME,        RAIL_REF,       {{ RAIL_REF_EN100,              RAIL_REF_EN100_OFFSET,              0 },
                                                         { RAIL_REF_POS,                RAIL_REF_POS_OFFSET,                GetRailPOSDac(VI100_DEF_RAIL_VMAX) },
                                                         { RAIL_REF_NEG,                RAIL_REF_NEG_OFFSET,                GetRailNEGDac(VI100_DEF_RAIL_VMIN) }}},
            { DUT_CONNECT_REG_NAME,     DUT_CONNECT,    {{ DUT_CONNECT_KELVIN_TEST_EN,  DUT_CONNECT_KELVIN_TEST_EN_OFFSET,  0 },
                                                         { DUT_CONNECT_MODE,            DUT_CONNECT_MODE_OFFSET,            0 },
                                                         { DUT_CONNECT_GATE_MODE,       DUT_CONNECT_GATE_MODE_OFFSET,       0 },
                                                         { DUT_CONNECT_GATE,            DUT_CONNECT_GATE_OFFSET,            0 },
                                                         { DUT_CONNECT_CON_H,           DUT_CONNECT_CON_H_OFFSET,           0 },
                                                         { DUT_CONNECT_CON_L,           DUT_CONNECT_CON_L_OFFSET,           0 }}},
            { AWG_CSR_REG_NAME,         AWG_CSR,        {{ AWG_CSR_NUM_LOOPS_EN,        AWG_CSR_NUM_LOOPS_EN_OFFSET,        0 },
                                                         { AWG_CSR_TR,                  AWG_CSR_TR_OFFSET,                  0 },
                                                         { AWG_CSR_TYPE,                AWG_CSR_TYPE_OFFSET,                0 },
                                                         { AWG_CSR_TR_SRC,              AWG_CSR_TR_SRC_OFFSET,              0 },
                                                         { AWG_CSR_ARM,                 AWG_CSR_ARM_OFFSET,                 0 },
                                                         { AWG_CSR_RUN,                 AWG_CSR_RUN_OFFSET,                 0 }}},
            { AWG_TRG_TIMER_REG_NAME,   AWG_TRG_TIMER,  {{ AWG_TRG_TIMER_VAL,           AWG_TRG_TIMER_VAL_OFFSET,           0 }}},
        };

        if (isCheckMeasureDiff) {
            std::list<DefaultRegList> measureDiffRegDefValLists = {
                { MVD_ADC_CSR_REG_NAME,     MVD_ADC_CSR,    {{ MVD_ADC_CSR_MVD2_ADC_ACT, MVD_ADC_CSR_MVD2_ADC_ACT_OFFSET, MVD_ADC_CSR_MVD2_ADC_ACT >> MVD_ADC_CSR_MVD2_ADC_ACT_OFFSET },
                                                             { MVD_ADC_CSR_MVD1_ADC_ACT, MVD_ADC_CSR_MVD1_ADC_ACT_OFFSET, MVD_ADC_CSR_MVD1_ADC_ACT >> MVD_ADC_CSR_MVD1_ADC_ACT_OFFSET }}},
                { MVD_SAMPLE_INT_REG_NAME,  MVD_SAMPLE_INT, {{ MVD_SAMPLE_INT_VAL,       MVD_SAMPLE_INT_VAL_OFFSET,       MVD_SAMPLE_INT_VAL_RESET }}}
            };

            regDefValLists.insert(regDefValLists.end(), measureDiffRegDefValLists.begin(), measureDiffRegDefValLists.end());
        };

        if (isCheckWaveformLevel) {
            std::list<DefaultRegList> waveFormRegDefValLists = {
                { AWG_START_REG_NAME,       AWG_START,      {{ AWG_START_VAL,         AWG_START_VAL_OFFSET,         0 }}},
                { AWG_END_REG_NAME,         AWG_END,        {{ AWG_END_VAL,           AWG_END_VAL_OFFSET,           0 }}},
                { AWG_STEP_SZ_REG_NAME,     AWG_STEP_SZ,    {{ AWG_STEP_SZ_VAL,       AWG_STEP_SZ_VAL_OFFSET,       0 }}},
                { AWG_NUM_POINTS_REG_NAME,  AWG_NUM_POINTS, {{ AWG_NUM_POINTS_POINTS, AWG_NUM_POINTS_POINTS_OFFSET, 0 }}},
                { AWG_NUM_LOOPS_REG_NAME,   AWG_NUM_LOOPS,  {{ AWG_NUM_LOOPS_LOOPS,   AWG_NUM_LOOPS_LOOPS_OFFSET,   0 }}}
            };

            regDefValLists.insert(regDefValLists.end(), waveFormRegDefValLists.begin(), waveFormRegDefValLists.end());
        };

        return regDefValLists;
    }

    // NOTE: This lists is only for non-simulation
    const std::list<DefaultRegList> getFwUpdateOnlyRegDefValLists(const bool includeVCLALM = false)
    {
        using namespace SEG1::VIC;
        using namespace SEG0::CPIN;
        using namespace SEG1::CPIN;
        std::list<DefaultRegList> fwUpdateOnlyRegDefValLists = {
            // VIC
#if 0 // FIXME: will complete in Sprint25. [Driver: (Sprint25) - ITRG_CSR should be used for positive measure trigger delays.]
            { ITRG_CSR_REG_NAME,            ITRG_CSR,            {{ ITRG_CSR_ERRB,                          ITRG_CSR_ERRB_OFFSET,                          0 },
                                                                  { ITRG_CSR_ERRA,                          ITRG_CSR_ERRA_OFFSET,                          0 },
                                                                  { ITRG_CSR_DLYIP,                         ITRG_CSR_DLYIP_OFFSET,                         0 },
                                                                  { ITRG_CSR_ARMED,                         ITRG_CSR_ARMED_OFFSET,                         0 },
                                                                  { ITRG_CSR_BUSY,                          ITRG_CSR_BUSY_OFFSET,                          0 }}},
#endif
            { VIC_STAT_REG_NAME,            VIC_STAT,            {{ VIC_STAT_PRIME_BSY,                     VIC_STAT_PRIME_BSY_OFFSET,                     0 },
                                                                  { VIC_STAT_HOTSWITCH_ERR,                 VIC_STAT_HOTSWITCH_ERR_OFFSET,                 0 },
                                                                  { VIC_STAT_SETTLE_CAP_BSY,                VIC_STAT_SETTLE_CAP_BSY_OFFSET,                0 },
                                                                  { VIC_STAT_HVAUTHZD_ERR,                  VIC_STAT_HVAUTHZD_ERR_OFFSET,                  0 },
                                                                  { VIC_STAT_LB_PRESENT,                    VIC_STAT_LB_PRESENT_OFFSET,                    1 }, //NOTE: override LB_PRESENT because HUT doesn't test with a loadboard
                                                                  { VIC_STAT_LB_PRESENT_ERR,                VIC_STAT_LB_PRESENT_ERR_OFFSET,                0 },
                                                                  { VIC_STAT_ICL_ALM,                       VIC_STAT_ICL_ALM_OFFSET,                       0 },
                                                                //   { VIC_STAT_VCL_ALM,                       VIC_STAT_VCL_ALM_OFFSET,                       0 }, // NOTE: Clamp alarm may occur because the slave pins were not connected with resistor
                                                                  { VIC_STAT_FASTCLP,                       VIC_STAT_FASTCLP_OFFSET,                       0 },
                                                                  { VIC_STAT_FCM_PAGE_ERR,                  VIC_STAT_FCM_PAGE_ERR_OFFSET,                  0 },
                                                                  { VIC_STAT_AWG_TR_ERR,                    VIC_STAT_AWG_TR_ERR_OFFSET,                    0 },
                                                                  { VIC_STAT_AWG_BUSY,                      VIC_STAT_AWG_BUSY_OFFSET,                      0 },
                                                                  { VIC_STAT_DIG_TR_ERR,                    VIC_STAT_DIG_TR_ERR_OFFSET,                    0 },
                                                                  { VIC_STAT_UPD_INV,                       VIC_STAT_UPD_INV_OFFSET,                       0 },
                                                                  { VIC_STAT_CON_FIFO_AFUL,                 VIC_STAT_CON_FIFO_AFUL_OFFSET,                 0 },
                                                                  { VIC_STAT_TIMEOUT,                       VIC_STAT_TIMEOUT_OFFSET,                       0 },
                                                                  { VIC_STAT_RAIL_OVF_UNF,                  VIC_STAT_RAIL_OVF_UNF_OFFSET,                  0 },
                                                                  { VIC_STAT_RAIL_BSY,                      VIC_STAT_RAIL_BSY_OFFSET,                      0 },
                                                                  { VIC_STAT_PLL_LOCK,                      VIC_STAT_PLL_LOCK_OFFSET,                      1 },
                                                                  { VIC_STAT_OVERPOWER,                     VIC_STAT_OVERPOWER_OFFSET,                     0 },
                                                                  { VIC_STAT_OVF_UNF,                       VIC_STAT_OVF_UNF_OFFSET,                       0 },
                                                                  { VIC_STAT_HVAUTHZD,                      VIC_STAT_HVAUTHZD_OFFSET,                      1 },
                                                                  { VIC_STAT_CON_BSY,                       VIC_STAT_CON_BSY_OFFSET,                       0 },
                                                                  { VIC_STAT_CAPTURE_BSY,                   VIC_STAT_CAPTURE_BSY_OFFSET,                   0 },
                                                                  { VIC_STAT_DDR_INIT,                      VIC_STAT_DDR_INIT_OFFSET,                      1 }, //NOTE: 1: DDR initialization complete
                                                                  { VIC_STAT_BIST_ERR,                      VIC_STAT_BIST_ERR_OFFSET,                      0 },
                                                                  { VIC_STAT_TD_TRANSIENT,                  VIC_STAT_TD_TRANSIENT_OFFSET,                  0 },
//                                                                { VIC_STAT_CONVERT_BSY,                   VIC_STAT_CONVERT_BSY_OFFSET,                   0 }, // ADC's are constantly strobing so can't know state of this bit
                                                                  { VIC_STAT_TMR_BSY,                       VIC_STAT_TMR_BSY_OFFSET,                       0 },
                                                                  { VIC_STAT_FRW_ERR,                       VIC_STAT_FRW_ERR_OFFSET,                       0 },
                                                                  { VIC_STAT_BUSY,                          VIC_STAT_BUSY_OFFSET,                          0 }}},
            { VIC_GCSR_REG_NAME,            VIC_GCSR,            {{ VIC_GCSR_PULSE_BUSY,                    VIC_GCSR_PULSE_BUSY_OFFSET,                    0 },
                                                                  { VIC_GCSR_LB_PRESENT_OVR,                VIC_GCSR_LB_PRESENT_OVR_OFFSET,                1 }, //NOTE: override LB_PRESENT because HUT doesn't test with a loadboard
                                                                  { VIC_GCSR_LB_PRESENT_OVR_VAL,            VIC_GCSR_LB_PRESENT_OVR_VAL_OFFSET,            1 }, //NOTE: override LB_PRESENT because HUT doesn't test with a loadboard
                                                                  { VIC_GCSR_FCM_PAGE_ERR_EN,               VIC_GCSR_FCM_PAGE_ERR_EN_OFFSET,               1 }}}, //NOTE: HUT will enable FCM_PAGE_ERR checking in the FW
            { VIC_CAPTURE_TD_STAT_REG_NAME, VIC_CAPTURE_TD_STAT, {{ VIC_CAPTURE_TD_STAT_CAPTURE_BSY,        VIC_CAPTURE_TD_STAT_CAPTURE_BSY_OFFSET,        0 }}},
            { VIC_OVF_STAT_REG_NAME,        VIC_OVF_STAT,        {{ VIC_OVF_STAT_OVF_UNF,                   VIC_OVF_STAT_OVF_UNF_OFFSET,                   0 }}},
#ifdef ACTIVE_SETTLE_CONTROL_ENABLED
            { VIC_CHAN_BSY_REG_NAME,        VIC_CHAN_BSY,        {{ VIC_CHAN_BSY_CH16_BSY,                  VIC_CHAN_BSY_CH16_BSY_OFFSET,                  0 },
                                                                  { VIC_CHAN_BSY_CH15_BSY,                  VIC_CHAN_BSY_CH15_BSY_OFFSET,                  0 },
                                                                  { VIC_CHAN_BSY_CH14_BSY,                  VIC_CHAN_BSY_CH14_BSY_OFFSET,                  0 },
                                                                  { VIC_CHAN_BSY_CH13_BSY,                  VIC_CHAN_BSY_CH13_BSY_OFFSET,                  0 },
                                                                  { VIC_CHAN_BSY_CH12_BSY,                  VIC_CHAN_BSY_CH12_BSY_OFFSET,                  0 },
                                                                  { VIC_CHAN_BSY_CH11_BSY,                  VIC_CHAN_BSY_CH11_BSY_OFFSET,                  0 },
                                                                  { VIC_CHAN_BSY_CH10_BSY,                  VIC_CHAN_BSY_CH10_BSY_OFFSET,                  0 },
                                                                  { VIC_CHAN_BSY_CH9_BSY,                   VIC_CHAN_BSY_CH9_BSY_OFFSET,                   0 },
                                                                  { VIC_CHAN_BSY_CH8_BSY,                   VIC_CHAN_BSY_CH8_BSY_OFFSET,                   0 },
                                                                  { VIC_CHAN_BSY_CH7_BSY,                   VIC_CHAN_BSY_CH7_BSY_OFFSET,                   0 },
                                                                  { VIC_CHAN_BSY_CH6_BSY,                   VIC_CHAN_BSY_CH6_BSY_OFFSET,                   0 },
                                                                  { VIC_CHAN_BSY_CH5_BSY,                   VIC_CHAN_BSY_CH5_BSY_OFFSET,                   0 },
                                                                  { VIC_CHAN_BSY_CH4_BSY,                   VIC_CHAN_BSY_CH4_BSY_OFFSET,                   0 },
                                                                  { VIC_CHAN_BSY_CH3_BSY,                   VIC_CHAN_BSY_CH3_BSY_OFFSET,                   0 },
                                                                  { VIC_CHAN_BSY_CH2_BSY,                   VIC_CHAN_BSY_CH2_BSY_OFFSET,                   0 },
                                                                  { VIC_CHAN_BSY_CH1_BSY,                   VIC_CHAN_BSY_CH1_BSY_OFFSET,                   0 }}},
#endif
            { VIC_DIG_TR_STAT_REG_NAME,     VIC_DIG_TR_STAT,     {{ VIC_DIG_TR_STAT_CH16_ERR,               VIC_DIG_TR_STAT_CH16_ERR_OFFSET,               0 },
                                                                  { VIC_DIG_TR_STAT_CH15_ERR,               VIC_DIG_TR_STAT_CH15_ERR_OFFSET,               0 },
                                                                  { VIC_DIG_TR_STAT_CH14_ERR,               VIC_DIG_TR_STAT_CH14_ERR_OFFSET,               0 },
                                                                  { VIC_DIG_TR_STAT_CH13_ERR,               VIC_DIG_TR_STAT_CH13_ERR_OFFSET,               0 },
                                                                  { VIC_DIG_TR_STAT_CH12_ERR,               VIC_DIG_TR_STAT_CH12_ERR_OFFSET,               0 },
                                                                  { VIC_DIG_TR_STAT_CH11_ERR,               VIC_DIG_TR_STAT_CH11_ERR_OFFSET,               0 },
                                                                  { VIC_DIG_TR_STAT_CH10_ERR,               VIC_DIG_TR_STAT_CH10_ERR_OFFSET,               0 },
                                                                  { VIC_DIG_TR_STAT_CH9_ERR,                VIC_DIG_TR_STAT_CH9_ERR_OFFSET,                0 },
                                                                  { VIC_DIG_TR_STAT_CH8_ERR,                VIC_DIG_TR_STAT_CH8_ERR_OFFSET,                0 },
                                                                  { VIC_DIG_TR_STAT_CH7_ERR,                VIC_DIG_TR_STAT_CH7_ERR_OFFSET,                0 },
                                                                  { VIC_DIG_TR_STAT_CH6_ERR,                VIC_DIG_TR_STAT_CH6_ERR_OFFSET,                0 },
                                                                  { VIC_DIG_TR_STAT_CH5_ERR,                VIC_DIG_TR_STAT_CH5_ERR_OFFSET,                0 },
                                                                  { VIC_DIG_TR_STAT_CH4_ERR,                VIC_DIG_TR_STAT_CH4_ERR_OFFSET,                0 },
                                                                  { VIC_DIG_TR_STAT_CH3_ERR,                VIC_DIG_TR_STAT_CH3_ERR_OFFSET,                0 },
                                                                  { VIC_DIG_TR_STAT_CH2_ERR,                VIC_DIG_TR_STAT_CH2_ERR_OFFSET,                0 },
                                                                  { VIC_DIG_TR_STAT_CH1_ERR,                VIC_DIG_TR_STAT_CH1_ERR_OFFSET,                0 }}},
            { VIC_AWG_BSY_REG_NAME,         VIC_AWG_BSY,         {{ VIC_AWG_BSY_CH16_BSY,                   VIC_AWG_BSY_CH16_BSY_OFFSET,                   0 },
                                                                  { VIC_AWG_BSY_CH15_BSY,                   VIC_AWG_BSY_CH15_BSY_OFFSET,                   0 },
                                                                  { VIC_AWG_BSY_CH14_BSY,                   VIC_AWG_BSY_CH14_BSY_OFFSET,                   0 },
                                                                  { VIC_AWG_BSY_CH13_BSY,                   VIC_AWG_BSY_CH13_BSY_OFFSET,                   0 },
                                                                  { VIC_AWG_BSY_CH12_BSY,                   VIC_AWG_BSY_CH12_BSY_OFFSET,                   0 },
                                                                  { VIC_AWG_BSY_CH11_BSY,                   VIC_AWG_BSY_CH11_BSY_OFFSET,                   0 },
                                                                  { VIC_AWG_BSY_CH10_BSY,                   VIC_AWG_BSY_CH10_BSY_OFFSET,                   0 },
                                                                  { VIC_AWG_BSY_CH9_BSY,                    VIC_AWG_BSY_CH9_BSY_OFFSET,                    0 },
                                                                  { VIC_AWG_BSY_CH8_BSY,                    VIC_AWG_BSY_CH8_BSY_OFFSET,                    0 },
                                                                  { VIC_AWG_BSY_CH7_BSY,                    VIC_AWG_BSY_CH7_BSY_OFFSET,                    0 },
                                                                  { VIC_AWG_BSY_CH6_BSY,                    VIC_AWG_BSY_CH6_BSY_OFFSET,                    0 },
                                                                  { VIC_AWG_BSY_CH5_BSY,                    VIC_AWG_BSY_CH5_BSY_OFFSET,                    0 },
                                                                  { VIC_AWG_BSY_CH4_BSY,                    VIC_AWG_BSY_CH4_BSY_OFFSET,                    0 },
                                                                  { VIC_AWG_BSY_CH3_BSY,                    VIC_AWG_BSY_CH3_BSY_OFFSET,                    0 },
                                                                  { VIC_AWG_BSY_CH2_BSY,                    VIC_AWG_BSY_CH2_BSY_OFFSET,                    0 },
                                                                  { VIC_AWG_BSY_CH1_BSY,                    VIC_AWG_BSY_CH1_BSY_OFFSET,                    0 }}},
            { VIC_AWG_TR_STAT_REG_NAME,     VIC_AWG_TR_STAT,     {{ VIC_AWG_TR_STAT_CH16_ERR,               VIC_AWG_TR_STAT_CH16_ERR_OFFSET,               0 },
                                                                  { VIC_AWG_TR_STAT_CH15_ERR,               VIC_AWG_TR_STAT_CH15_ERR_OFFSET,               0 },
                                                                  { VIC_AWG_TR_STAT_CH14_ERR,               VIC_AWG_TR_STAT_CH14_ERR_OFFSET,               0 },
                                                                  { VIC_AWG_TR_STAT_CH13_ERR,               VIC_AWG_TR_STAT_CH13_ERR_OFFSET,               0 },
                                                                  { VIC_AWG_TR_STAT_CH12_ERR,               VIC_AWG_TR_STAT_CH12_ERR_OFFSET,               0 },
                                                                  { VIC_AWG_TR_STAT_CH11_ERR,               VIC_AWG_TR_STAT_CH11_ERR_OFFSET,               0 },
                                                                  { VIC_AWG_TR_STAT_CH10_ERR,               VIC_AWG_TR_STAT_CH10_ERR_OFFSET,               0 },
                                                                  { VIC_AWG_TR_STAT_CH9_ERR,                VIC_AWG_TR_STAT_CH9_ERR_OFFSET,                0 },
                                                                  { VIC_AWG_TR_STAT_CH8_ERR,                VIC_AWG_TR_STAT_CH8_ERR_OFFSET,                0 },
                                                                  { VIC_AWG_TR_STAT_CH7_ERR,                VIC_AWG_TR_STAT_CH7_ERR_OFFSET,                0 },
                                                                  { VIC_AWG_TR_STAT_CH6_ERR,                VIC_AWG_TR_STAT_CH6_ERR_OFFSET,                0 },
                                                                  { VIC_AWG_TR_STAT_CH5_ERR,                VIC_AWG_TR_STAT_CH5_ERR_OFFSET,                0 },
                                                                  { VIC_AWG_TR_STAT_CH4_ERR,                VIC_AWG_TR_STAT_CH4_ERR_OFFSET,                0 },
                                                                  { VIC_AWG_TR_STAT_CH3_ERR,                VIC_AWG_TR_STAT_CH3_ERR_OFFSET,                0 },
                                                                  { VIC_AWG_TR_STAT_CH2_ERR,                VIC_AWG_TR_STAT_CH2_ERR_OFFSET,                0 },
                                                                  { VIC_AWG_TR_STAT_CH1_ERR,                VIC_AWG_TR_STAT_CH1_ERR_OFFSET,                0 }}},
            { VIC_FASTCLP_FCM_ERR_REG_NAME, VIC_FASTCLP_FCM_ERR, {{ VIC_FASTCLP_FCM_ERR_FASTCLP,            VIC_FASTCLP_FCM_ERR_FASTCLP_OFFSET,            0 },
                                                                  { VIC_FASTCLP_FCM_ERR_FCM_PAGE_ERR,       VIC_FASTCLP_FCM_ERR_FCM_PAGE_ERR_OFFSET,       0 }}},
            { VIC_ICL_ALM_REG_NAME,         VIC_ICL_ALM,         {{ VIC_ICL_ALM_SRC,                        VIC_ICL_ALM_SRC_OFFSET,                        0 },
                                                                  { VIC_ICL_ALM_SNK,                        VIC_ICL_ALM_SNK_OFFSET,                        0 }}},
            // { VIC_VCL_ALM_REG_NAME,         VIC_VCL_ALM,         {{ VIC_VCL_ALM_HIGH,                       VIC_VCL_ALM_HIGH_OFFSET,                       0 }, // NOTE: Clamp alarm may occur because the slave pins were not connected with resistor, will just check the master pins
            //                                                       { VIC_VCL_ALM_LOW,                        VIC_VCL_ALM_LOW_OFFSET,                        0 }}},
            { VIC_SAFETY_REG_NAME,          VIC_SAFETY,          {{ VIC_SAFETY_LB_PRESENT_ERR,              VIC_SAFETY_LB_PRESENT_ERR_OFFSET,              0 }}},
            { HOTSWITCH_CHK_REG_NAME,       HOTSWITCH_CHK,       {{ HOTSWITCH_CHK_OPEN_ERR,                 HOTSWITCH_CHK_OPEN_ERR_OFFSET,                 0 },
                                                                  { HOTSWITCH_CHK_CLOSE_ERR,                HOTSWITCH_CHK_CLOSE_ERR_OFFSET,                0 }}},
            { PULSE_STAT_REG_NAME,          PULSE_STAT,          {{ PULSE_STAT_BUSY,                        PULSE_STAT_BUSY_OFFSET,                        0 }}},
            { VIC_SETTLE_REG_NAME,          VIC_SETTLE,          {{ VIC_SETTLE_TIMEOUT,                     VIC_SETTLE_TIMEOUT_OFFSET,                     0 },
                                                                  { VIC_SETTLE_BUSY,                        VIC_SETTLE_BUSY_OFFSET,                        0 }}},
            { FCM_CSR_REG_NAME,             FCM_CSR,             {{ FCM_CSR_TMR_BSY,                        FCM_CSR_TMR_BSY_OFFSET,                        0 }}},
            { FV_COR_REG_NAME,              FV_COR,              {{ FV_COR_OVF_UNF,                         FV_COR_OVF_UNF_OFFSET,                         0 }}},
            { FI_COR_REG_NAME,              FI_COR,              {{ FI_COR_OVF_UNF,                         FI_COR_OVF_UNF_OFFSET,                         0 }}},
            { ICL_COR_REG_NAME,             ICL_COR,             {{ ICL_COR_OVF_UNF,                        ICL_COR_OVF_UNF_OFFSET,                        0 }}},
            { VCL_COR_REG_NAME,             VCL_COR,             {{ VCL_COR_OVF_UNF,                        VCL_COR_OVF_UNF_OFFSET,                        0 }}},
            { DIG_MV_DATA_REG_NAME,         DIG_MV_DATA,         {{ DIG_MV_DATA_OVF_UNF,                    DIG_MV_DATA_OVF_UNF_OFFSET,                    0 }}},
            { DIG_MI_DATA_REG_NAME,         DIG_MI_DATA,         {{ DIG_MI_DATA_OVF_UNF,                    DIG_MI_DATA_OVF_UNF_OFFSET,                    0 }}},
            { SAMPLE_CNT_REG_NAME,          SAMPLE_CNT,          {{ SAMPLE_CNT_DIG_TR_ERR,                  SAMPLE_CNT_DIG_TR_ERR_OFFSET,                  0 },
                                                                  { SAMPLE_CNT_VAL,                         SAMPLE_CNT_VAL_OFFSET,                         0 }}},
#ifdef ACTIVE_SETTLE_CONTROL_ENABLED
            { ACT_SETTLE_REG_NAME,          ACT_SETTLE,          {{ ACT_SETTLE_TIMEOUT,                     ACT_SETTLE_TIMEOUT_OFFSET,                     0 },
                                                                  { ACT_SETTLE_VAL,                         ACT_SETTLE_VAL_OFFSET,                        10 }}},
#else
            { ACT_SETTLE_REG_NAME,          ACT_SETTLE,          {{ ACT_SETTLE_TIMEOUT,                     ACT_SETTLE_TIMEOUT_OFFSET,                     0 }}},
#endif
            { RAIL_CSR_REG_NAME,            RAIL_CSR,            {{ RAIL_CSR_HVAUTHZD_ERR4,                 RAIL_CSR_HVAUTHZD_ERR4_OFFSET,                 0 },
                                                                  { RAIL_CSR_HVAUTHZD_ERR3,                 RAIL_CSR_HVAUTHZD_ERR3_OFFSET,                 0 },
                                                                  { RAIL_CSR_HVAUTHZD_ERR2,                 RAIL_CSR_HVAUTHZD_ERR2_OFFSET,                 0 },
                                                                  { RAIL_CSR_HVAUTHZD_ERR1,                 RAIL_CSR_HVAUTHZD_ERR1_OFFSET,                 0 }}},
            { RAIL_COR_REG_NAME,            RAIL_COR,            {{ RAIL_COR_OVF_UNF,                       RAIL_COR_OVF_UNF_OFFSET,                       0 }}},
            { SETTLE_CTL_REG_NAME,          SETTLE_CTL,          {{ SETTLE_CTL_RANGE_ERR,                   SETTLE_CTL_RANGE_ERR_OFFSET,                   0 }}},
            { CONNECT_CSR_REG_NAME,         CONNECT_CSR,         {{ CONNECT_CSR_CON_BSY,                    CONNECT_CSR_CON_BSY_OFFSET,                    0 }}},
            { DUT_CONNECT_REG_NAME,         DUT_CONNECT,         {{ DUT_CONNECT_UPD_INV,                    DUT_CONNECT_UPD_INV_OFFSET,                    0 }}},
            { AWG_CSR_REG_NAME,             AWG_CSR,             {{ AWG_CSR_TR_ERR,                         AWG_CSR_TR_ERR_OFFSET,                         0 },
                                                                  { AWG_CSR_BUSY,                           AWG_CSR_BUSY_OFFSET,                           0 }}},
            { DDR_BIST_CSR_REG_NAME,        DDR_BIST_CSR,        {{ DDR_BIST_CSR_ERR,                       DDR_BIST_CSR_ERR_OFFSET,                       0 }}},
            // CPIN
            { EVRDBG_REG_NAME,              EVRDBG,              {{ EVRDBG_ALGN_EN,                         EVRDBG_ALGN_EN_OFFSET,                         0 },
                                                                  { EVRDBG_FRC,                             EVRDBG_FRC_OFFSET,                             0 },
                                                                  { EVRDBG_FAIL,                            EVRDBG_FAIL_OFFSET,                            0 },
                                                                  { EVRDBG_OPC,                             EVRDBG_OPC_OFFSET,                             0 },
                                                                  { EVRDBG_OPR,                             EVRDBG_OPR_OFFSET,                             0 }}},
                                                             //   { EVRDBG_EV,                              EVRDBG_EV_OFFSET,                              0 }  // FIXME: need to recheck why this register is not a reset value
            { SEG0_CTL_REG_NAME,            SEG0_CTL,            {{ SEG0_CTL_HVAUTHZD_OVR,                  SEG0_CTL_HVAUTHZD_OVR_OFFSET,                  0 },
                                                                  { SEG0_CTL_TMO,                           SEG0_CTL_TMO_OFFSET,                          10 }}}
        };

        if (includeVCLALM) {
            std::list<DefaultRegList> cvlRegDefValLists = {
                 { VIC_STAT_REG_NAME,   VIC_STAT,    {{ VIC_STAT_VCL_ALM, VIC_STAT_VCL_ALM_OFFSET, 0 }}},
                { VIC_VCL_ALM_REG_NAME, VIC_VCL_ALM, {{ VIC_VCL_ALM_HIGH, VIC_VCL_ALM_HIGH_OFFSET, 0 },
                                                      { VIC_VCL_ALM_LOW,  VIC_VCL_ALM_LOW_OFFSET,  0 }}},
            };

            fwUpdateOnlyRegDefValLists.insert(fwUpdateOnlyRegDefValLists.end(), cvlRegDefValLists.begin(), cvlRegDefValLists.end());         
        }

        return fwUpdateOnlyRegDefValLists;
    }

    const std::list<DefaultRegList> getRegDefValLists(const PinTestFixture& pinTestFixture, const bool isCheckMeasureDiff, const bool isCheckWaveformLevel)
    {
        using namespace SEG1::VIC;
        using namespace SEG1::CPIN;

        DefaultVector const& defVector(pinTestFixture.defaultVector);
        int           const  GANG_FACTOR(pinTestFixture.gangFactor);

        PinML measPins;
        PinML refPins;
        pinTestFixture.GetMostMeasureVdiffPins(measPins, refPins);

        std::list<DefaultRegList> regDefValLists = {
#if 0 // FIXME: will complete in Sprint25. [Driver: (Sprint25) - ITRG_CSR should be used for positive measure trigger delays.]
            { ITRG_CSR_REG_NAME,        ITRG_CSR,       {{ ITRG_CSR_CTRM,               ITRG_CSR_CTRM_OFFSET,               0 },
                                                         { ITRG_CSR_CTR,                ITRG_CSR_CTR_OFFSET,                0 },
                                                         { ITRG_CSR_DLY,                ITRG_CSR_DLY_OFFSET,               10 }}},
            { ITRG_CSR_P_REG_NAME,      ITRG_CSR_P,     {{ ITRG_CSR_P_ENEVA,            ITRG_CSR_P_ENEVA_OFFSET,            0 },
                                                         { ITRG_CSR_P_NUM,              ITRG_CSR_P_NUM_OFFSET,              0 }}},
#endif
            { FCM_CSR_REG_NAME,         FCM_CSR,        {{ FCM_CSR_BW,                  FCM_CSR_BW_OFFSET,                  0 },
                                                         { FCM_CSR_CAL_BYPASS,          FCM_CSR_CAL_BYPASS_OFFSET,          1 }, //NOTE: FCM_CSR.CAL_BYPASS default is 0, set it to 1, because we don't want the CAL behavior to affect the HUT.
                                                         { FCM_CSR_GANG,                FCM_CSR_GANG_OFFSET,                0 },
                                                         { FCM_CSR_AMC,                 FCM_CSR_AMC_OFFSET,                 0 },
                                                         { FCM_CSR_FV_RNG,              FCM_CSR_FV_RNG_OFFSET,              1 },
                                                         { FCM_CSR_MVD_RNG,             FCM_CSR_MVD_RNG_OFFSET,             2 },
                                                         { FCM_CSR_MV_RNG,              FCM_CSR_MV_RNG_OFFSET,              6 },
                                                         { FCM_CSR_IRNG,                FCM_CSR_IRNG_OFFSET,                4 },
                                                         { FCM_CSR_FV_MODE,             FCM_CSR_FV_MODE_OFFSET,             1 }}},
            { FV_REF_REG_NAME,          FV_REF,         {{ FV_REF_SET_VAL,              FV_REF_SET_VAL_OFFSET,              0 }}},
            { FI_REF_REG_NAME,          FI_REF,         {{ FI_REF_SET_VAL,              FI_REF_SET_VAL_OFFSET,              0 }}},
            { ICL_REF_REG_NAME,         ICL_REF,        {{ ICL_REF_SRC,                 ICL_REF_SRC_OFFSET,                 ClampsI::GetIclSrc(defVector.clampImax, defVector.measureIRange, GANG_FACTOR) },
                                                         { ICL_REF_SNK,                 ICL_REF_SNK_OFFSET,                 ClampsI::GetIclSnk(defVector.clampImin, defVector.measureIRange, GANG_FACTOR) }}},
            { VCL_REF_REG_NAME,         VCL_REF,        {{ VCL_REF_HI,                  VCL_REF_HI_OFFSET,                  ClampsV::GetVclHi(defVector.clampVmax) },
                                                         { VCL_REF_LO,                  VCL_REF_LO_OFFSET,                  ClampsV::GetVclLo(defVector.clampVmin) }}},
            { DIG_CSR_REG_NAME,         DIG_CSR,        {{ DIG_CSR_ARM,                 DIG_CSR_ARM_OFFSET,                 0 },
                                                         { DIG_CSR_EN,                  DIG_CSR_EN_OFFSET,                  0 },
                                                         { DIG_CSR_TRE,                 DIG_CSR_TRE_OFFSET,                 0 },
                                                         { DIG_CSR_TR,                  DIG_CSR_TR_OFFSET,                  0 },
                                                         { DIG_CSR_COUNT,               DIG_CSR_COUNT_OFFSET,               1 }}},
#if 0 // FIXME: will complete in Sprint25. [Driver: (Sprint25) - DIG_START should be used for negative measure trigger delays.]
            { DIG_START_REG_NAME,       DIG_START,      {{ DIG_START_DLY,               DIG_START_DLY_OFFSET,               0 }}},
#endif
            { DIG_STEP_REG_NAME,        DIG_STEP,       {{ DIG_STEP_STEP,               DIG_STEP_STEP_OFFSET,               0 },
                                                         { DIG_STEP_DLY,                DIG_STEP_DLY_OFFSET,                0 }}},
            { DIG_AVG_REG_NAME,         DIG_AVG,        {{ DIG_AVG_COUNT,               DIG_AVG_COUNT_OFFSET,               0 }}},
            { RAIL_REF_REG_NAME,        RAIL_REF,       {{ RAIL_REF_EN100,              RAIL_REF_EN100_OFFSET,              0 },
                                                         { RAIL_REF_POS,                RAIL_REF_POS_OFFSET,                GetRailPOSDac(VI100_DEF_RAIL_VMAX) },
                                                         { RAIL_REF_NEG,                RAIL_REF_NEG_OFFSET,                GetRailNEGDac(VI100_DEF_RAIL_VMIN) }}},
            { DUT_CONNECT_REG_NAME,     DUT_CONNECT,    {{ DUT_CONNECT_KELVIN_TEST_EN,  DUT_CONNECT_KELVIN_TEST_EN_OFFSET,  0 },
                                                         { DUT_CONNECT_MODE,            DUT_CONNECT_MODE_OFFSET,            0 },
                                                         { DUT_CONNECT_GATE_MODE,       DUT_CONNECT_GATE_MODE_OFFSET,       0 },
                                                         { DUT_CONNECT_GATE,            DUT_CONNECT_GATE_OFFSET,            0 },
                                                         { DUT_CONNECT_CON_H,           DUT_CONNECT_CON_H_OFFSET,           0 },
                                                         { DUT_CONNECT_CON_L,           DUT_CONNECT_CON_L_OFFSET,           0 }}},
            { AWG_CSR_REG_NAME,         AWG_CSR,        {{ AWG_CSR_NUM_LOOPS_EN,        AWG_CSR_NUM_LOOPS_EN_OFFSET,        0 },
                                                         { AWG_CSR_TR,                  AWG_CSR_TR_OFFSET,                  0 },
                                                         { AWG_CSR_TYPE,                AWG_CSR_TYPE_OFFSET,                0 },
                                                         { AWG_CSR_TR_SRC,              AWG_CSR_TR_SRC_OFFSET,              0 },
                                                         { AWG_CSR_ARM,                 AWG_CSR_ARM_OFFSET,                 0 },
                                                         { AWG_CSR_RUN,                 AWG_CSR_RUN_OFFSET,                 0 }}},
            { AWG_TRG_TIMER_REG_NAME,   AWG_TRG_TIMER,  {{ AWG_TRG_TIMER_VAL,           AWG_TRG_TIMER_VAL_OFFSET,           0 }}},
        };

        if (isCheckMeasureDiff) {
            std::list<DefaultRegList> measureDiffRegDefValLists = {
                { MVD_ADC_CSR_REG_NAME,     MVD_ADC_CSR,    {{ MVD_ADC_CSR_MVD2_ADC_ACT, MVD_ADC_CSR_MVD2_ADC_ACT_OFFSET, MVD_ADC_CSR_MVD2_ADC_ACT >> MVD_ADC_CSR_MVD2_ADC_ACT_OFFSET },
                                                             { MVD_ADC_CSR_MVD1_ADC_ACT, MVD_ADC_CSR_MVD1_ADC_ACT_OFFSET, MVD_ADC_CSR_MVD1_ADC_ACT >> MVD_ADC_CSR_MVD1_ADC_ACT_OFFSET }}},
                { MVD_SAMPLE_INT_REG_NAME,  MVD_SAMPLE_INT, {{ MVD_SAMPLE_INT_VAL,       MVD_SAMPLE_INT_VAL_OFFSET,       MVD_SAMPLE_INT_VAL_RESET }}}
            };

            regDefValLists.insert(regDefValLists.end(), measureDiffRegDefValLists.begin(), measureDiffRegDefValLists.end());
        };

        if (isCheckWaveformLevel) {
            std::list<DefaultRegList> waveFormRegDefValLists = {
                { AWG_START_REG_NAME,       AWG_START,      {{ AWG_START_VAL,         AWG_START_VAL_OFFSET,         0 }}},
                { AWG_END_REG_NAME,         AWG_END,        {{ AWG_END_VAL,           AWG_END_VAL_OFFSET,           0 }}},
                { AWG_STEP_SZ_REG_NAME,     AWG_STEP_SZ,    {{ AWG_STEP_SZ_VAL,       AWG_STEP_SZ_VAL_OFFSET,       0 }}},
                { AWG_NUM_POINTS_REG_NAME,  AWG_NUM_POINTS, {{ AWG_NUM_POINTS_POINTS, AWG_NUM_POINTS_POINTS_OFFSET, 0 }}},
                { AWG_NUM_LOOPS_REG_NAME,   AWG_NUM_LOOPS,  {{ AWG_NUM_LOOPS_LOOPS,   AWG_NUM_LOOPS_LOOPS_OFFSET,   0 }}}
            };

            regDefValLists.insert(regDefValLists.end(), waveFormRegDefValLists.begin(), waveFormRegDefValLists.end());
        };

        return regDefValLists;
    }

    // NOTE: This list is only for non-simulation
    const std::list<DefaultRegList> getFwUpdateOnlyRegDefValLists(const PinTestFixture& pinTestFixture)
    {
        using namespace SEG1::VIC;
        using namespace SEG0::CPIN;
        using namespace SEG1::CPIN;
        const std::list<DefaultRegList> fwUpdateOnlyRegDefValLists = {
            // VIC
#if 0 // FIXME: will complete in Sprint25. [Driver: (Sprint25) - ITRG_CSR should be used for positive measure trigger delays.]
            { ITRG_CSR_REG_NAME,            ITRG_CSR,            {{ ITRG_CSR_ERRB,                          ITRG_CSR_ERRB_OFFSET,                          0 },
                                                                  { ITRG_CSR_ERRA,                          ITRG_CSR_ERRA_OFFSET,                          0 },
                                                                  { ITRG_CSR_DLYIP,                         ITRG_CSR_DLYIP_OFFSET,                         0 },
                                                                  { ITRG_CSR_ARMED,                         ITRG_CSR_ARMED_OFFSET,                         0 },
                                                                  { ITRG_CSR_BUSY,                          ITRG_CSR_BUSY_OFFSET,                          0 }}},
#endif
            { VIC_STAT_REG_NAME,            VIC_STAT,            {{ VIC_STAT_PRIME_BSY,                     VIC_STAT_PRIME_BSY_OFFSET,                     0 },
                                                                  { VIC_STAT_HOTSWITCH_ERR,                 VIC_STAT_HOTSWITCH_ERR_OFFSET,                 0 },
                                                                  { VIC_STAT_SETTLE_CAP_BSY,                VIC_STAT_SETTLE_CAP_BSY_OFFSET,                0 },
                                                                  { VIC_STAT_HVAUTHZD_ERR,                  VIC_STAT_HVAUTHZD_ERR_OFFSET,                  0 },
                                                                  { VIC_STAT_LB_PRESENT,                    VIC_STAT_LB_PRESENT_OFFSET,                    1 }, //NOTE: override LB_PRESENT because HUT doesn't test with a loadboard
                                                                  { VIC_STAT_LB_PRESENT_ERR,                VIC_STAT_LB_PRESENT_ERR_OFFSET,                0 },
                                                                  { VIC_STAT_ICL_ALM,                       VIC_STAT_ICL_ALM_OFFSET,                       0 },
                                                                  { VIC_STAT_VCL_ALM,                       VIC_STAT_VCL_ALM_OFFSET,                       0 },
                                                                  { VIC_STAT_FASTCLP,                       VIC_STAT_FASTCLP_OFFSET,                       0 },
                                                                  { VIC_STAT_FCM_PAGE_ERR,                  VIC_STAT_FCM_PAGE_ERR_OFFSET,                  0 },
                                                                  { VIC_STAT_AWG_TR_ERR,                    VIC_STAT_AWG_TR_ERR_OFFSET,                    0 },
                                                                  { VIC_STAT_AWG_BUSY,                      VIC_STAT_AWG_BUSY_OFFSET,                      0 },
                                                                  { VIC_STAT_DIG_TR_ERR,                    VIC_STAT_DIG_TR_ERR_OFFSET,                    0 },
                                                                  { VIC_STAT_UPD_INV,                       VIC_STAT_UPD_INV_OFFSET,                       0 },
                                                                  { VIC_STAT_CON_FIFO_AFUL,                 VIC_STAT_CON_FIFO_AFUL_OFFSET,                 0 },
                                                                  { VIC_STAT_TIMEOUT,                       VIC_STAT_TIMEOUT_OFFSET,                       0 },
                                                                  { VIC_STAT_RAIL_OVF_UNF,                  VIC_STAT_RAIL_OVF_UNF_OFFSET,                  0 },
                                                                  { VIC_STAT_RAIL_BSY,                      VIC_STAT_RAIL_BSY_OFFSET,                      0 },
                                                                  { VIC_STAT_PLL_LOCK,                      VIC_STAT_PLL_LOCK_OFFSET,                      1 },
                                                                  { VIC_STAT_OVERPOWER,                     VIC_STAT_OVERPOWER_OFFSET,                     0 },
                                                                  { VIC_STAT_OVF_UNF,                       VIC_STAT_OVF_UNF_OFFSET,                       0 },
                                                                  { VIC_STAT_HVAUTHZD,                      VIC_STAT_HVAUTHZD_OFFSET,                      1 },
                                                                  { VIC_STAT_CON_BSY,                       VIC_STAT_CON_BSY_OFFSET,                       0 },
                                                                  { VIC_STAT_CAPTURE_BSY,                   VIC_STAT_CAPTURE_BSY_OFFSET,                   0 },
                                                                  { VIC_STAT_DDR_INIT,                      VIC_STAT_DDR_INIT_OFFSET,                      1 }, //NOTE: 1: DDR initialization complete
                                                                  { VIC_STAT_BIST_ERR,                      VIC_STAT_BIST_ERR_OFFSET,                      0 },
                                                                  { VIC_STAT_TD_TRANSIENT,                  VIC_STAT_TD_TRANSIENT_OFFSET,                  0 },
//                                                                { VIC_STAT_CONVERT_BSY,                   VIC_STAT_CONVERT_BSY_OFFSET,                   0 }, // ADC's are constantly strobing so can't know state of this bit
                                                                  { VIC_STAT_TMR_BSY,                       VIC_STAT_TMR_BSY_OFFSET,                       0 },
                                                                  { VIC_STAT_FRW_ERR,                       VIC_STAT_FRW_ERR_OFFSET,                       0 },
                                                                  { VIC_STAT_BUSY,                          VIC_STAT_BUSY_OFFSET,                          0 }}},
            { VIC_GCSR_REG_NAME,            VIC_GCSR,            {{ VIC_GCSR_PULSE_BUSY,                    VIC_GCSR_PULSE_BUSY_OFFSET,                    0 },
                                                                  { VIC_GCSR_LB_PRESENT_OVR,                VIC_GCSR_LB_PRESENT_OVR_OFFSET,                1 }, //NOTE: override LB_PRESENT because HUT doesn't test with a loadboard
                                                                  { VIC_GCSR_LB_PRESENT_OVR_VAL,            VIC_GCSR_LB_PRESENT_OVR_VAL_OFFSET,            1 }, //NOTE: override LB_PRESENT because HUT doesn't test with a loadboard
                                                                  { VIC_GCSR_FCM_PAGE_ERR_EN,               VIC_GCSR_FCM_PAGE_ERR_EN_OFFSET,               1 }}}, //NOTE: HUT will enable FCM_PAGE_ERR checking in the FW
            { VIC_CAPTURE_TD_STAT_REG_NAME, VIC_CAPTURE_TD_STAT, {{ VIC_CAPTURE_TD_STAT_CAPTURE_BSY,        VIC_CAPTURE_TD_STAT_CAPTURE_BSY_OFFSET,        0 }}},
            { VIC_OVF_STAT_REG_NAME,        VIC_OVF_STAT,        {{ VIC_OVF_STAT_OVF_UNF,                   VIC_OVF_STAT_OVF_UNF_OFFSET,                   0 }}},
#ifdef ACTIVE_SETTLE_CONTROL_ENABLED
            { VIC_CHAN_BSY_REG_NAME,        VIC_CHAN_BSY,        {{ VIC_CHAN_BSY_CH16_BSY,                  VIC_CHAN_BSY_CH16_BSY_OFFSET,                  0 },
                                                                  { VIC_CHAN_BSY_CH15_BSY,                  VIC_CHAN_BSY_CH15_BSY_OFFSET,                  0 },
                                                                  { VIC_CHAN_BSY_CH14_BSY,                  VIC_CHAN_BSY_CH14_BSY_OFFSET,                  0 },
                                                                  { VIC_CHAN_BSY_CH13_BSY,                  VIC_CHAN_BSY_CH13_BSY_OFFSET,                  0 },
                                                                  { VIC_CHAN_BSY_CH12_BSY,                  VIC_CHAN_BSY_CH12_BSY_OFFSET,                  0 },
                                                                  { VIC_CHAN_BSY_CH11_BSY,                  VIC_CHAN_BSY_CH11_BSY_OFFSET,                  0 },
                                                                  { VIC_CHAN_BSY_CH10_BSY,                  VIC_CHAN_BSY_CH10_BSY_OFFSET,                  0 },
                                                                  { VIC_CHAN_BSY_CH9_BSY,                   VIC_CHAN_BSY_CH9_BSY_OFFSET,                   0 },
                                                                  { VIC_CHAN_BSY_CH8_BSY,                   VIC_CHAN_BSY_CH8_BSY_OFFSET,                   0 },
                                                                  { VIC_CHAN_BSY_CH7_BSY,                   VIC_CHAN_BSY_CH7_BSY_OFFSET,                   0 },
                                                                  { VIC_CHAN_BSY_CH6_BSY,                   VIC_CHAN_BSY_CH6_BSY_OFFSET,                   0 },
                                                                  { VIC_CHAN_BSY_CH5_BSY,                   VIC_CHAN_BSY_CH5_BSY_OFFSET,                   0 },
                                                                  { VIC_CHAN_BSY_CH4_BSY,                   VIC_CHAN_BSY_CH4_BSY_OFFSET,                   0 },
                                                                  { VIC_CHAN_BSY_CH3_BSY,                   VIC_CHAN_BSY_CH3_BSY_OFFSET,                   0 },
                                                                  { VIC_CHAN_BSY_CH2_BSY,                   VIC_CHAN_BSY_CH2_BSY_OFFSET,                   0 },
                                                                  { VIC_CHAN_BSY_CH1_BSY,                   VIC_CHAN_BSY_CH1_BSY_OFFSET,                   0 }}},
#endif
            { VIC_DIG_TR_STAT_REG_NAME,     VIC_DIG_TR_STAT,     {{ VIC_DIG_TR_STAT_CH16_ERR,               VIC_DIG_TR_STAT_CH16_ERR_OFFSET,               0 },
                                                                  { VIC_DIG_TR_STAT_CH15_ERR,               VIC_DIG_TR_STAT_CH15_ERR_OFFSET,               0 },
                                                                  { VIC_DIG_TR_STAT_CH14_ERR,               VIC_DIG_TR_STAT_CH14_ERR_OFFSET,               0 },
                                                                  { VIC_DIG_TR_STAT_CH13_ERR,               VIC_DIG_TR_STAT_CH13_ERR_OFFSET,               0 },
                                                                  { VIC_DIG_TR_STAT_CH12_ERR,               VIC_DIG_TR_STAT_CH12_ERR_OFFSET,               0 },
                                                                  { VIC_DIG_TR_STAT_CH11_ERR,               VIC_DIG_TR_STAT_CH11_ERR_OFFSET,               0 },
                                                                  { VIC_DIG_TR_STAT_CH10_ERR,               VIC_DIG_TR_STAT_CH10_ERR_OFFSET,               0 },
                                                                  { VIC_DIG_TR_STAT_CH9_ERR,                VIC_DIG_TR_STAT_CH9_ERR_OFFSET,                0 },
                                                                  { VIC_DIG_TR_STAT_CH8_ERR,                VIC_DIG_TR_STAT_CH8_ERR_OFFSET,                0 },
                                                                  { VIC_DIG_TR_STAT_CH7_ERR,                VIC_DIG_TR_STAT_CH7_ERR_OFFSET,                0 },
                                                                  { VIC_DIG_TR_STAT_CH6_ERR,                VIC_DIG_TR_STAT_CH6_ERR_OFFSET,                0 },
                                                                  { VIC_DIG_TR_STAT_CH5_ERR,                VIC_DIG_TR_STAT_CH5_ERR_OFFSET,                0 },
                                                                  { VIC_DIG_TR_STAT_CH4_ERR,                VIC_DIG_TR_STAT_CH4_ERR_OFFSET,                0 },
                                                                  { VIC_DIG_TR_STAT_CH3_ERR,                VIC_DIG_TR_STAT_CH3_ERR_OFFSET,                0 },
                                                                  { VIC_DIG_TR_STAT_CH2_ERR,                VIC_DIG_TR_STAT_CH2_ERR_OFFSET,                0 },
                                                                  { VIC_DIG_TR_STAT_CH1_ERR,                VIC_DIG_TR_STAT_CH1_ERR_OFFSET,                0 }}},
            { VIC_AWG_BSY_REG_NAME,         VIC_AWG_BSY,         {{ VIC_AWG_BSY_CH16_BSY,                   VIC_AWG_BSY_CH16_BSY_OFFSET,                   0 },
                                                                  { VIC_AWG_BSY_CH15_BSY,                   VIC_AWG_BSY_CH15_BSY_OFFSET,                   0 },
                                                                  { VIC_AWG_BSY_CH14_BSY,                   VIC_AWG_BSY_CH14_BSY_OFFSET,                   0 },
                                                                  { VIC_AWG_BSY_CH13_BSY,                   VIC_AWG_BSY_CH13_BSY_OFFSET,                   0 },
                                                                  { VIC_AWG_BSY_CH12_BSY,                   VIC_AWG_BSY_CH12_BSY_OFFSET,                   0 },
                                                                  { VIC_AWG_BSY_CH11_BSY,                   VIC_AWG_BSY_CH11_BSY_OFFSET,                   0 },
                                                                  { VIC_AWG_BSY_CH10_BSY,                   VIC_AWG_BSY_CH10_BSY_OFFSET,                   0 },
                                                                  { VIC_AWG_BSY_CH9_BSY,                    VIC_AWG_BSY_CH9_BSY_OFFSET,                    0 },
                                                                  { VIC_AWG_BSY_CH8_BSY,                    VIC_AWG_BSY_CH8_BSY_OFFSET,                    0 },
                                                                  { VIC_AWG_BSY_CH7_BSY,                    VIC_AWG_BSY_CH7_BSY_OFFSET,                    0 },
                                                                  { VIC_AWG_BSY_CH6_BSY,                    VIC_AWG_BSY_CH6_BSY_OFFSET,                    0 },
                                                                  { VIC_AWG_BSY_CH5_BSY,                    VIC_AWG_BSY_CH5_BSY_OFFSET,                    0 },
                                                                  { VIC_AWG_BSY_CH4_BSY,                    VIC_AWG_BSY_CH4_BSY_OFFSET,                    0 },
                                                                  { VIC_AWG_BSY_CH3_BSY,                    VIC_AWG_BSY_CH3_BSY_OFFSET,                    0 },
                                                                  { VIC_AWG_BSY_CH2_BSY,                    VIC_AWG_BSY_CH2_BSY_OFFSET,                    0 },
                                                                  { VIC_AWG_BSY_CH1_BSY,                    VIC_AWG_BSY_CH1_BSY_OFFSET,                    0 }}},
            { VIC_AWG_TR_STAT_REG_NAME,     VIC_AWG_TR_STAT,     {{ VIC_AWG_TR_STAT_CH16_ERR,               VIC_AWG_TR_STAT_CH16_ERR_OFFSET,               0 },
                                                                  { VIC_AWG_TR_STAT_CH15_ERR,               VIC_AWG_TR_STAT_CH15_ERR_OFFSET,               0 },
                                                                  { VIC_AWG_TR_STAT_CH14_ERR,               VIC_AWG_TR_STAT_CH14_ERR_OFFSET,               0 },
                                                                  { VIC_AWG_TR_STAT_CH13_ERR,               VIC_AWG_TR_STAT_CH13_ERR_OFFSET,               0 },
                                                                  { VIC_AWG_TR_STAT_CH12_ERR,               VIC_AWG_TR_STAT_CH12_ERR_OFFSET,               0 },
                                                                  { VIC_AWG_TR_STAT_CH11_ERR,               VIC_AWG_TR_STAT_CH11_ERR_OFFSET,               0 },
                                                                  { VIC_AWG_TR_STAT_CH10_ERR,               VIC_AWG_TR_STAT_CH10_ERR_OFFSET,               0 },
                                                                  { VIC_AWG_TR_STAT_CH9_ERR,                VIC_AWG_TR_STAT_CH9_ERR_OFFSET,                0 },
                                                                  { VIC_AWG_TR_STAT_CH8_ERR,                VIC_AWG_TR_STAT_CH8_ERR_OFFSET,                0 },
                                                                  { VIC_AWG_TR_STAT_CH7_ERR,                VIC_AWG_TR_STAT_CH7_ERR_OFFSET,                0 },
                                                                  { VIC_AWG_TR_STAT_CH6_ERR,                VIC_AWG_TR_STAT_CH6_ERR_OFFSET,                0 },
                                                                  { VIC_AWG_TR_STAT_CH5_ERR,                VIC_AWG_TR_STAT_CH5_ERR_OFFSET,                0 },
                                                                  { VIC_AWG_TR_STAT_CH4_ERR,                VIC_AWG_TR_STAT_CH4_ERR_OFFSET,                0 },
                                                                  { VIC_AWG_TR_STAT_CH3_ERR,                VIC_AWG_TR_STAT_CH3_ERR_OFFSET,                0 },
                                                                  { VIC_AWG_TR_STAT_CH2_ERR,                VIC_AWG_TR_STAT_CH2_ERR_OFFSET,                0 },
                                                                  { VIC_AWG_TR_STAT_CH1_ERR,                VIC_AWG_TR_STAT_CH1_ERR_OFFSET,                0 }}},
            { VIC_FASTCLP_FCM_ERR_REG_NAME, VIC_FASTCLP_FCM_ERR, {{ VIC_FASTCLP_FCM_ERR_FASTCLP,            VIC_FASTCLP_FCM_ERR_FASTCLP_OFFSET,            0 },
                                                                  { VIC_FASTCLP_FCM_ERR_FCM_PAGE_ERR,       VIC_FASTCLP_FCM_ERR_FCM_PAGE_ERR_OFFSET,       0 }}},
            { VIC_ICL_ALM_REG_NAME,         VIC_ICL_ALM,         {{ VIC_ICL_ALM_SRC,                        VIC_ICL_ALM_SRC_OFFSET,                        0 },
                                                                  { VIC_ICL_ALM_SNK,                        VIC_ICL_ALM_SNK_OFFSET,                        0 }}},
            { VIC_VCL_ALM_REG_NAME,         VIC_VCL_ALM,         {{ VIC_VCL_ALM_HIGH,                       VIC_VCL_ALM_HIGH_OFFSET,                       0 },
                                                                  { VIC_VCL_ALM_LOW,                        VIC_VCL_ALM_LOW_OFFSET,                        0 }}},
            { VIC_SAFETY_REG_NAME,          VIC_SAFETY,          {{ VIC_SAFETY_LB_PRESENT_ERR,              VIC_SAFETY_LB_PRESENT_ERR_OFFSET,              0 }}},
            { HOTSWITCH_CHK_REG_NAME,       HOTSWITCH_CHK,       {{ HOTSWITCH_CHK_OPEN_ERR,                 HOTSWITCH_CHK_OPEN_ERR_OFFSET,                 0 },
                                                                  { HOTSWITCH_CHK_CLOSE_ERR,                HOTSWITCH_CHK_CLOSE_ERR_OFFSET,                0 }}},
            { PULSE_STAT_REG_NAME,          PULSE_STAT,          {{ PULSE_STAT_BUSY,                        PULSE_STAT_BUSY_OFFSET,                        0 }}},
            { VIC_SETTLE_REG_NAME,          VIC_SETTLE,          {{ VIC_SETTLE_TIMEOUT,                     VIC_SETTLE_TIMEOUT_OFFSET,                     0 },
                                                                  { VIC_SETTLE_BUSY,                        VIC_SETTLE_BUSY_OFFSET,                        0 }}},
            { FCM_CSR_REG_NAME,             FCM_CSR,             {{ FCM_CSR_TMR_BSY,                        FCM_CSR_TMR_BSY_OFFSET,                        0 }}},
            { FV_COR_REG_NAME,              FV_COR,              {{ FV_COR_OVF_UNF,                         FV_COR_OVF_UNF_OFFSET,                         0 }}},
            { FI_COR_REG_NAME,              FI_COR,              {{ FI_COR_OVF_UNF,                         FI_COR_OVF_UNF_OFFSET,                         0 }}},
            { ICL_COR_REG_NAME,             ICL_COR,             {{ ICL_COR_OVF_UNF,                        ICL_COR_OVF_UNF_OFFSET,                        0 }}},
            { VCL_COR_REG_NAME,             VCL_COR,             {{ VCL_COR_OVF_UNF,                        VCL_COR_OVF_UNF_OFFSET,                        0 }}},
            { DIG_MV_DATA_REG_NAME,         DIG_MV_DATA,         {{ DIG_MV_DATA_OVF_UNF,                    DIG_MV_DATA_OVF_UNF_OFFSET,                    0 }}},
            { DIG_MI_DATA_REG_NAME,         DIG_MI_DATA,         {{ DIG_MI_DATA_OVF_UNF,                    DIG_MI_DATA_OVF_UNF_OFFSET,                    0 }}},
            { SAMPLE_CNT_REG_NAME,          SAMPLE_CNT,          {{ SAMPLE_CNT_DIG_TR_ERR,                  SAMPLE_CNT_DIG_TR_ERR_OFFSET,                  0 },
                                                                  { SAMPLE_CNT_VAL,                         SAMPLE_CNT_VAL_OFFSET,                         0 }}},
#ifdef ACTIVE_SETTLE_CONTROL_ENABLED
            { ACT_SETTLE_REG_NAME,          ACT_SETTLE,          {{ ACT_SETTLE_TIMEOUT,                     ACT_SETTLE_TIMEOUT_OFFSET,                     0 },
                                                                  { ACT_SETTLE_VAL,                         ACT_SETTLE_VAL_OFFSET,                        10 }}},
#else
            { ACT_SETTLE_REG_NAME,          ACT_SETTLE,          {{ ACT_SETTLE_TIMEOUT,                     ACT_SETTLE_TIMEOUT_OFFSET,                     0 }}},
#endif
            { RAIL_CSR_REG_NAME,            RAIL_CSR,            {{ RAIL_CSR_HVAUTHZD_ERR4,                 RAIL_CSR_HVAUTHZD_ERR4_OFFSET,                 0 },
                                                                  { RAIL_CSR_HVAUTHZD_ERR3,                 RAIL_CSR_HVAUTHZD_ERR3_OFFSET,                 0 },
                                                                  { RAIL_CSR_HVAUTHZD_ERR2,                 RAIL_CSR_HVAUTHZD_ERR2_OFFSET,                 0 },
                                                                  { RAIL_CSR_HVAUTHZD_ERR1,                 RAIL_CSR_HVAUTHZD_ERR1_OFFSET,                 0 }}},
            { RAIL_COR_REG_NAME,            RAIL_COR,            {{ RAIL_COR_OVF_UNF,                       RAIL_COR_OVF_UNF_OFFSET,                       0 }}},
            { SETTLE_CTL_REG_NAME,          SETTLE_CTL,          {{ SETTLE_CTL_RANGE_ERR,                   SETTLE_CTL_RANGE_ERR_OFFSET,                   0 }}},
            { CONNECT_CSR_REG_NAME,         CONNECT_CSR,         {{ CONNECT_CSR_CON_BSY,                    CONNECT_CSR_CON_BSY_OFFSET,                    0 }}},
            { DUT_CONNECT_REG_NAME,         DUT_CONNECT,         {{ DUT_CONNECT_UPD_INV,                    DUT_CONNECT_UPD_INV_OFFSET,                    0 }}},
            { AWG_CSR_REG_NAME,             AWG_CSR,             {{ AWG_CSR_TR_ERR,                         AWG_CSR_TR_ERR_OFFSET,                         0 },
                                                                  { AWG_CSR_BUSY,                           AWG_CSR_BUSY_OFFSET,                           0 }}},
            { DDR_BIST_CSR_REG_NAME,        DDR_BIST_CSR,        {{ DDR_BIST_CSR_ERR,                       DDR_BIST_CSR_ERR_OFFSET,                       0 }}},
            // CPIN
            { EVRDBG_REG_NAME,              EVRDBG,              {{ EVRDBG_ALGN_EN,                         EVRDBG_ALGN_EN_OFFSET,                         0 },
                                                                  { EVRDBG_FRC,                             EVRDBG_FRC_OFFSET,                             0 },
                                                                  { EVRDBG_FAIL,                            EVRDBG_FAIL_OFFSET,                            0 },
                                                                  { EVRDBG_OPC,                             EVRDBG_OPC_OFFSET,                             0 },
                                                                  { EVRDBG_OPR,                             EVRDBG_OPR_OFFSET,                             0 }}},
                                                             //   { EVRDBG_EV,                              EVRDBG_EV_OFFSET,                              0 }  // FIXME: need to recheck why this register is not a reset value
            { SEG0_CTL_REG_NAME,            SEG0_CTL,            {{ SEG0_CTL_HVAUTHZD_OVR,                  SEG0_CTL_HVAUTHZD_OVR_OFFSET,                  0 },
                                                                  { SEG0_CTL_TMO,                           SEG0_CTL_TMO_OFFSET,                          10 }}}
        };

        return fwUpdateOnlyRegDefValLists;
    }

    char const *const DefaultSyncRefName = "";

    // NOTE: These helpers will define and use waveforms with the given waveform name if the name is not empty.
    // So, after the intended test finished, the caller should take responsibility for deleting the waveforms.
    void CheckDefaultsByAPIs(const PinML& pins, const int gangFactor, const StringS& waveform)
    {
        IMPORT_UT_CONTEXT();
        using namespace VI100_SUP_LIB;

        //Config
        FloatM1D maxIM1D;
        FloatM1D minIM1D;
        FloatM1D maxVM1D;
        FloatM1D minVM1D;
        FloatM1D chanLimitIM1D;
        FloatM1D chanLimitVM1D;
        VERBOSE_CHECK(checkClose(pins, VI100_DEF_CONFIG_V,                VI.GetConfigV(pins), PRECISION));
        VERBOSE_CHECK(checkClose(pins, VI100_DEF_CONFIG_I * gangFactor,   VI.GetConfigI(pins), PRECISION));
        VERBOSE_CHECK(checkEqual(pins, VI_CONFIG_CONTINUOUS,              VI.GetConfigMode(pins)));
        VERBOSE(VI.GetConfigI(pins, maxIM1D, minIM1D, chanLimitIM1D));
        VERBOSE(VI.GetConfigV(pins, maxVM1D, minVM1D, chanLimitVM1D));
        VERBOSE_CHECK(checkClose(pins, VI100_MAX_CONFIG_I * gangFactor, maxIM1D,       PRECISION));
        VERBOSE_CHECK(checkClose(pins, VI100_MIN_CONFIG_I * gangFactor, minIM1D,       PRECISION));
        VERBOSE_CHECK(checkClose(pins, VI100_MAX_CONFIG_V,              maxVM1D,       PRECISION));
        VERBOSE_CHECK(checkClose(pins, VI100_MIN_CONFIG_V,              minVM1D,       PRECISION));
        VERBOSE_CHECK(checkClose(pins, VI100_MAX_CONFIG_I             , chanLimitIM1D, PRECISION));
        VERBOSE_CHECK(checkClose(pins, VI100_MAX_CONFIG_V,              chanLimitVM1D, PRECISION));

        //Connection
        VERBOSE_CHECK(checkEqual(pins, VI_MODE_LOCAL,   VI.GetConnectDZMode(pins)));
        VERBOSE_CHECK(checkEqual(pins, VI_MODE_LOCAL,   VI.GetConnectMode(pins)  ));
        VERBOSE_CHECK(checkEqual(pins, VI_DISCONNECTED, VI.GetConnectPath(pins)  ));
        VERBOSE_CHECK(checkEqual(pins, CONNECT_OFF,     SYS.GetConnectState(pins)));
        VERBOSE_CHECK(checkEqual(pins, VI_GATE_OFF_LOZ, VI.GetGateState(pins)    ));
        VERBOSE_CHECK(checkEqual(pins, VI_SWITCH_AUTO , VI.GetSwitchMode(pins)   ));

        //Trigger
        VERBOSE_CHECK(checkEqual(pins, CONNECT_OFF,                     VI.GetMeasureTriggerConnectState(pins, VI_TRIGGER_START)));
        VERBOSE_CHECK(checkEqual(pins, CONNECT_OFF,                     VI.GetMeasureTriggerConnectState(pins, VI_TRIGGER_STEP) ));
        VERBOSE_CHECK(checkClose(pins, VI100_DEF_MEASURE_TRIGGER_DELAY, VI.GetMeasureTriggerDelay(pins),       PRECISION        ));
        VERBOSE_CHECK(checkEqual(pins, "",                              VI.GetMeasureTriggerSyncRef(pins,      VI_TRIGGER_START)));
        VERBOSE_CHECK(checkEqual(pins, "",                              VI.GetMeasureTriggerSyncRef(pins,      VI_TRIGGER_STEP) ));
        VERBOSE_CHECK(checkEqual(pins, CONNECT_OFF,                     VI.GetSourceTriggerConnectState(pins,  VI_TRIGGER_START)));
        VERBOSE_CHECK(checkEqual(pins, CONNECT_OFF,                     VI.GetSourceTriggerConnectState(pins,  VI_TRIGGER_STEP) ));
        VERBOSE_CHECK(checkEqual(pins, "",                              VI.GetSourceTriggerSyncRef(pins,       VI_TRIGGER_START)));
        VERBOSE_CHECK(checkEqual(pins, "",                              VI.GetSourceTriggerSyncRef(pins,       VI_TRIGGER_STEP) ));

        //Clamp
        VERBOSE_CHECK(checkClose(pins, VI100_DEF_CLAMPI_MAX * gangFactor, VI.GetClampImax(pins), PRECISION));
        VERBOSE_CHECK(checkClose(pins, VI100_DEF_CLAMPI_MIN * gangFactor, VI.GetClampImin(pins), PRECISION));
        VERBOSE_CHECK(checkClose(pins, VI100_DEF_CLAMPV_MAX, VI.GetClampVmax(pins), PRECISION));
        VERBOSE_CHECK(checkClose(pins, VI100_DEF_CLAMPV_MIN, VI.GetClampVmin(pins), PRECISION));

        //Force
        VERBOSE_CHECK(checkClose(pins, VI100_DEF_FORCEI,       VI.GetForceI(pins),      PRECISION));
        VERBOSE_CHECK(checkClose(pins, VI100_DEF_FORCE_IRANGE * gangFactor, VI.GetForceIRange(pins), PRECISION));
        VERBOSE_CHECK(checkEqual(pins, VI_FORCE_V,             VI.GetForceType(pins)));
        VERBOSE_CHECK(checkClose(pins, VI100_DEF_FORCEV,       VI.GetForceV(pins),      PRECISION));
        VERBOSE_CHECK(checkClose(pins, VI100_DEF_FORCE_VRANGE, VI.GetForceVRange(pins), PRECISION));

        //Measurement
        PinML measPins;
        PinML refPins;
        GetMostMeasureVdiffPins(pins, gangFactor, measPins, refPins);
        if (measPins.GetNumPins() > 0 && refPins.GetNumPins() > 0) {
            FloatM1D actResultsVdiffM1D;
            const double defMeasureDiffDelay(VI100_MIN_MEASURE_DELAY_MVD * VI100_DEF_SAMPLES_AVG_COUNT);
            VI.MeasureVdiffAverage(measPins, refPins, actResultsVdiffM1D, static_cast<FloatM1D>(UTL_VOID));
            VERBOSE_CHECK(checkClose(measPins, defMeasureDiffDelay          , VI.GetMeasureDelay(measPins),  PRECISION));
            VERBOSE_CHECK(checkClose(measPins, VI100_DEF_MEASURE_DIFF_VRANGE, VI.GetMeasureVRange(measPins), PRECISION));
        }

        FloatM1D actResultsVM1D;
        VI.MeasureVAverage(pins, actResultsVM1D, static_cast<FloatM1D>(UTL_VOID));
        VI.ClearMeasurements(pins);
        VERBOSE_CHECK(checkClose(pins, UTL_FAIL_VALUE,                     VI.GetInvalidMeasureValue(pins),    PRECISION));
        VERBOSE_CHECK(checkClose(pins, VI100_DEF_MEASURE_DELAY,            VI.GetMeasureDelay(pins),           PRECISION));
        VERBOSE_CHECK(checkClose(pins, VI100_DEF_MEASURE_FILTER_FREQUENCY, VI.GetMeasureFilterFrequency(pins), PRECISION));
        VERBOSE_CHECK(checkEqual(pins, VI_FILTER_BYPASS,                   VI.GetMeasureFilterType(pins)));
        VERBOSE_CHECK(checkClose(pins, VI100_DEF_MEASURE_IRANGE * gangFactor, VI.GetMeasureIRange(pins),          PRECISION));
        VERBOSE_CHECK(checkEqual(pins, VI100_DEF_MEASURE_MODE,             VI.GetMeasureMode(pins)));
        VERBOSE_CHECK(checkClose(pins, VI100_DEF_MEASURE_SAMPLES,          VI.GetMeasureSamples(pins),         PRECISION));
        VERBOSE_CHECK(checkEqual(pins, VI100_DEF_MEASURE_TYPE,             VI.GetMeasureType(pins)));
        VERBOSE_CHECK(checkClose(pins, VI100_DEF_MEASURE_VRANGE,           VI.GetMeasureVRange(pins),          PRECISION));
        VERBOSE_CHECK(checkEqual(pins, VI100_DEF_SAMPLES_AVG_COUNT,        VI.GetSamplesAverageCount(pins)));

        //Ammeter and Load Compensation
        VERBOSE_CHECK(checkEqual(pins, VI100_DEF_AMMETERCOMPENSATION_STATE, VI.GetAmmeterCompensationState(pins)));
        VERBOSE_CHECK(checkClose(pins, VI100_DEF_BANDWIDTH,                 VI.GetBandwidth(pins),          PRECISION));
        VERBOSE_CHECK(checkClose(pins, VI100_DEF_COMPENSATION_VCLOAD,       VI.GetCompensationVCload(pins), PRECISION));
        VERBOSE_CHECK(checkEqual(pins, VI_COMP_MIN_OVERSHOOT,               VI.GetCompensationVType(pins)));

        //Waveform
        // NOTE: No need to check VI_PR_WAVEFORM_LOOP_COUNT, VI_PR_WAVEFORM_SAMPLES, and waveform force type, since they are handled by the generic waveform manager.
        if (waveform.Length() != 0) {
            VERBOSE_CHECK(checkClose(pins, VI100_DEF_WAVEFORM_RANGE,       VI.GetWaveformRange(waveform, pins),      PRECISION));
            VERBOSE_CHECK(checkClose(pins, VI100_DEF_WAVEFORM_SAMPLE_RATE, VI.GetWaveformSampleRate(waveform, pins), PRECISION));
        }

        //Transient Detect
        VERBOSE_CHECK(checkEqual(pins, VI100_DEF_TRANSIENT_ENABLE,     VI.GetTransientEnable(pins)));
        VERBOSE_CHECK(checkClose(pins, VI100_DEF_TRANSIENT_HIGH_LIMIT, VI.GetTransientHighLimit(pins), PRECISION));
        VERBOSE_CHECK(checkClose(pins, VI100_DEF_TRANSIENT_LOW_LIMIT,  VI.GetTransientLowLimit(pins),  PRECISION));
        VERBOSE_CHECK(checkEqual(pins, VI100_DEF_TRANSIENT_MODE,       VI.GetTransientMode(pins)));
        VERBOSE_CHECK(checkEqual(pins, VI100_DEF_TRANSIENT_TYPE,       VI.GetTransientType(pins)));

        //Miscellaneous
        VERBOSE_CHECK(checkEqual(pins, VI100_DEF_ACCURACY_MODE,    VI.GetAccuracy(pins)));
        VERBOSE_CHECK(checkEqual(pins, VI100_DEF_AUTO_RAILS_STATE, VI.GetAutoRailsState(pins)));
        VERBOSE_CHECK(checkEqual(pins, VI100_DEF_RAILS_MODE,       VI.GetRailsMode(pins)));
        VERBOSE_CHECK(checkClose(pins, VI100_DEF_RAIL_VMAX,        VI.GetRailVmax(pins), PRECISION));
        VERBOSE_CHECK(checkClose(pins, VI100_DEF_RAIL_VMIN,        VI.GetRailVmin(pins), PRECISION));
        VERBOSE_CHECK(checkClose(      VI100_DEF_TIMEOUT,          VI.GetTimeout(),      PRECISION));
        
        IntM1D ExpAlarmsM1D(pins.GetNumPins(), VI_ALARM_NONE);
        IntM1D GetAlarmsM1D = VI.ReadAlarms(pins, VI_ALARM_NONE);
        if (gangFactor > 1) // NOTE: Clamp alarm may occur because the slave pins were not connected with resistor, just ignore for ganged pins
            GetAlarmsM1D &= ~(VI_ALARM_CLAMP | VI_ALARM_CLAMP_MAX | VI_ALARM_CLAMP_MIN);
        VERBOSE_CHECK(checkEqual(pins, ExpAlarmsM1D, GetAlarmsM1D));
        if (GetAlarmsM1D != VI_ALARM_NONE)
            VERBOSE(VI.ManageAlarms(pins, VI_ALARM_ACTION_DISPLAY_REPORT));
    }

    // NOTE: Those helpers will define and use waveforms with the given waveform name if the name is not empty.
    // So, after the intended test finished, the caller should take responsibility for deleting the waveforms.
    void CheckDefaultsByAPIs(const TestPinStruct& testPins, const int gangFactor, const StringS& waveform, const PinTypeData pinTypeValues)
    {
        IMPORT_UT_CONTEXT();

        PinML const& pins (testPins.pinsAB);
        PinML const& pinsA(testPins.pinsA );
        DefaultVector const& defVector(GetDefaultVector(pins, gangFactor, pinTypeValues));

#if 0 // FIXME: deferred until Ganging sprint
        //Ganging Configuration
        VERBOSE_CHECK(checkClose(pins, defVector.configI,    VI.GetConfigI(pins), PRECISION));
        VERBOSE_CHECK(checkEqual(pins, VI_CONFIG_CONTINUOUS, VI.GetConfigMode(pins)        ));
        VERBOSE_CHECK(checkClose(pins, defVector.configV,    VI.GetConfigV(pins), PRECISION));
#endif

        //Connection
        VERBOSE_CHECK(checkEqual(pins, VI_MODE_LOCAL,   VI.GetConnectDZMode(pins)));
        VERBOSE_CHECK(checkEqual(pins, VI_MODE_LOCAL,   VI.GetConnectMode(pins)  ));
        VERBOSE_CHECK(checkEqual(pins, VI_DISCONNECTED, VI.GetConnectPath(pins)  ));
        VERBOSE_CHECK(checkEqual(pins, CONNECT_OFF,     SYS.GetConnectState(pins)));
        VERBOSE_CHECK(checkEqual(pins, VI_GATE_OFF_LOZ, VI.GetGateState(pins)    ));
        VERBOSE_CHECK(checkEqual(pins, VI_SWITCH_AUTO , VI.GetSwitchMode(pins)   ));

        //Trigger
        VERBOSE_CHECK(checkEqual(pins, CONNECT_OFF,                     VI.GetMeasureTriggerConnectState(pins, VI_TRIGGER_START)));
        VERBOSE_CHECK(checkEqual(pins, CONNECT_OFF,                     VI.GetMeasureTriggerConnectState(pins, VI_TRIGGER_STEP) ));
        VERBOSE_CHECK(checkClose(pins, VI100_DEF_MEASURE_TRIGGER_DELAY, VI.GetMeasureTriggerDelay(pins),       PRECISION        ));
        VERBOSE_CHECK(checkEqual(pins, "",                              VI.GetMeasureTriggerSyncRef(pins,      VI_TRIGGER_START)));
        VERBOSE_CHECK(checkEqual(pins, "",                              VI.GetMeasureTriggerSyncRef(pins,      VI_TRIGGER_STEP) ));
        VERBOSE_CHECK(checkEqual(pins, CONNECT_OFF,                     VI.GetSourceTriggerConnectState(pins,  VI_TRIGGER_START)));
        VERBOSE_CHECK(checkEqual(pins, CONNECT_OFF,                     VI.GetSourceTriggerConnectState(pins,  VI_TRIGGER_STEP) ));
        VERBOSE_CHECK(checkEqual(pins, "",                              VI.GetSourceTriggerSyncRef(pins,       VI_TRIGGER_START)));
        VERBOSE_CHECK(checkEqual(pins, "",                              VI.GetSourceTriggerSyncRef(pins,       VI_TRIGGER_STEP) ));

        //Clamp
        VERBOSE_CHECK(checkClose(pins, defVector.clampImax, VI.GetClampImax(pins), PRECISION));
        VERBOSE_CHECK(checkClose(pins, defVector.clampImin, VI.GetClampImin(pins), PRECISION));
        VERBOSE_CHECK(checkClose(pins, defVector.clampVmax, VI.GetClampVmax(pins), PRECISION));
        VERBOSE_CHECK(checkClose(pins, defVector.clampVmin, VI.GetClampVmin(pins), PRECISION));

        //Force
        VERBOSE_CHECK(checkClose(pins, VI100_DEF_FORCEI,       VI.GetForceI(pins),      PRECISION));
        VERBOSE_CHECK(checkClose(pins, defVector.forceIRange,  VI.GetForceIRange(pins), PRECISION));
        VERBOSE_CHECK(checkEqual(pins, VI_FORCE_V,             VI.GetForceType(pins)));
        VERBOSE_CHECK(checkClose(pins, VI100_DEF_FORCEV,       VI.GetForceV(pins),      PRECISION));
        VERBOSE_CHECK(checkClose(pins, VI100_DEF_FORCE_VRANGE, VI.GetForceVRange(pins), PRECISION));

        //Measurement
        PinML measPinsA;
        PinML refPinsA;
        GetMostMeasureVdiffPins(pinsA, gangFactor, measPinsA, refPinsA);
        if (measPinsA.GetNumPins() > 0 && refPinsA.GetNumPins() > 0) {
            FloatM1D actResultsVdiffM1D;
            const double defMeasureDiffDelay(VI100_MIN_MEASURE_DELAY_MVD * VI100_DEF_SAMPLES_AVG_COUNT);
            VI.MeasureVdiffAverage(measPinsA, refPinsA, actResultsVdiffM1D, static_cast<FloatM1D>(UTL_VOID));
            VERBOSE_CHECK(checkClose(measPinsA, defMeasureDiffDelay          , VI.GetMeasureDelay(measPinsA),  PRECISION));
            VERBOSE_CHECK(checkClose(measPinsA, VI100_DEF_MEASURE_DIFF_VRANGE, VI.GetMeasureVRange(measPinsA), PRECISION));
        }

        FloatM1D actResultsVM1D;
        VI.MeasureVAverage(pinsA, actResultsVM1D, static_cast<FloatM1D>(UTL_VOID));
        VI.ClearMeasurements(pins);
        VERBOSE_CHECK(checkClose(pins, UTL_FAIL_VALUE,                     VI.GetInvalidMeasureValue(pins),    PRECISION));
        VERBOSE_CHECK(checkClose(pins, VI100_DEF_MEASURE_DELAY,            VI.GetMeasureDelay(pins),           PRECISION));
        VERBOSE_CHECK(checkClose(pins, VI100_DEF_MEASURE_FILTER_FREQUENCY, VI.GetMeasureFilterFrequency(pins), PRECISION));
        VERBOSE_CHECK(checkEqual(pins, VI_FILTER_BYPASS,                   VI.GetMeasureFilterType(pins)));
        VERBOSE_CHECK(checkClose(pins, defVector.measureIRange,            VI.GetMeasureIRange(pins),          PRECISION));
        VERBOSE_CHECK(checkEqual(pins, VI100_DEF_MEASURE_MODE,             VI.GetMeasureMode(pins)));
        VERBOSE_CHECK(checkClose(pins, VI100_DEF_MEASURE_SAMPLES,          VI.GetMeasureSamples(pins),         PRECISION));
        VERBOSE_CHECK(checkEqual(pins, VI100_DEF_MEASURE_TYPE,             VI.GetMeasureType(pins)));
        VERBOSE_CHECK(checkClose(pins, VI100_DEF_MEASURE_VRANGE,           VI.GetMeasureVRange(pins),          PRECISION));
        VERBOSE_CHECK(checkEqual(pins, VI100_DEF_SAMPLES_AVG_COUNT,        VI.GetSamplesAverageCount(pins)));

        //Ammeter and Load Compensation
        VERBOSE_CHECK(checkEqual(pins, VI100_DEF_AMMETERCOMPENSATION_STATE, VI.GetAmmeterCompensationState(pins)));
        VERBOSE_CHECK(checkClose(pins, VI100_DEF_BANDWIDTH,                 VI.GetBandwidth(pins),          PRECISION));
        VERBOSE_CHECK(checkClose(pins, defVector.compensationVCload,       VI.GetCompensationVCload(pins), PRECISION));
        VERBOSE_CHECK(checkEqual(pins, VI_COMP_MIN_OVERSHOOT,              VI.GetCompensationVType(pins)));

        //Waveform
        // NOTE: No need to check VI_PR_WAVEFORM_LOOP_COUNT, VI_PR_WAVEFORM_SAMPLES, and waveform force type, since they are handled by the generic waveform manager.
        if (waveform.Length() != 0) {
            VERBOSE_CHECK(checkClose(pins, VI100_DEF_WAVEFORM_RANGE,       VI.GetWaveformRange(waveform, pins),      PRECISION));
            VERBOSE_CHECK(checkClose(pins, VI100_DEF_WAVEFORM_SAMPLE_RATE, VI.GetWaveformSampleRate(waveform, pins), PRECISION));
        }

        //Transient Detect
        VERBOSE_CHECK(checkEqual(pins, VI100_DEF_TRANSIENT_ENABLE,     VI.GetTransientEnable(pins)));
        VERBOSE_CHECK(checkClose(pins, VI100_DEF_TRANSIENT_HIGH_LIMIT, VI.GetTransientHighLimit(pins), PRECISION));
        VERBOSE_CHECK(checkClose(pins, VI100_DEF_TRANSIENT_LOW_LIMIT,  VI.GetTransientLowLimit(pins),  PRECISION));
        VERBOSE_CHECK(checkEqual(pins, VI100_DEF_TRANSIENT_MODE,       VI.GetTransientMode(pins)));
        VERBOSE_CHECK(checkEqual(pins, VI100_DEF_TRANSIENT_TYPE,       VI.GetTransientType(pins)));

        //Miscellaneous
        VERBOSE_CHECK(checkEqual(pins, VI100_DEF_ACCURACY_MODE,    VI.GetAccuracy(pins)));
        VERBOSE_CHECK(checkEqual(pins, VI100_DEF_AUTO_RAILS_STATE, VI.GetAutoRailsState(pins)));
        VERBOSE_CHECK(checkEqual(pins, VI100_DEF_RAILS_MODE,       VI.GetRailsMode(pins)));
        VERBOSE_CHECK(checkClose(pins, VI100_DEF_RAIL_VMAX,        VI.GetRailVmax(pins), PRECISION));
        VERBOSE_CHECK(checkClose(pins, VI100_DEF_RAIL_VMIN,        VI.GetRailVmin(pins), PRECISION));
        VERBOSE_CHECK(checkClose(      VI100_DEF_TIMEOUT,          VI.GetTimeout(),      PRECISION));
        IntM1D GetAlarmsM1D = VI.ReadAlarms(pins);
        VERBOSE_CHECK(checkEqual(pins, VI_ALARM_NONE,              GetAlarmsM1D));
        if (GetAlarmsM1D != VI_ALARM_NONE)
            VERBOSE(VI.ManageAlarms(pins, VI_ALARM_ACTION_DISPLAY_REPORT));
    }

    // NOTE: Those helpers will define and use waveforms with the given waveform name if the name is not empty.
    // So, after the intended test finished, the caller should take responsibility for deleting the waveforms.
    void CheckDefaultsByAPIs(const PinTestFixture& pinTestFixture, const StringS& waveform)
    {
        IMPORT_UT_CONTEXT();

        PinML const& pins (pinTestFixture.pinGroup           );
        PinML const& pinsA(pinTestFixture.pinGroup.GetPortA());
        PinML const& pinsB(pinTestFixture.pinGroup.GetPortB());
        DefaultVector const& defVector(pinTestFixture.defaultVector);

#if 0 // FIXME: deferred until Ganging sprint
        //Ganging Configuration
        VERBOSE_CHECK(checkClose(pins, defVector.configI,    VI.GetConfigI(pins), PRECISION));
        VERBOSE_CHECK(checkEqual(pins, VI_CONFIG_CONTINUOUS, VI.GetConfigMode(pins)        ));
        VERBOSE_CHECK(checkClose(pins, defVector.configV,    VI.GetConfigV(pins), PRECISION));
#endif

        //Connection
        VERBOSE_CHECK(checkEqual(pins, VI_MODE_LOCAL,   VI.GetConnectDZMode(pins)));
        VERBOSE_CHECK(checkEqual(pins, VI_MODE_LOCAL,   VI.GetConnectMode(pins)  ));
        VERBOSE_CHECK(checkEqual(pins, VI_DISCONNECTED, VI.GetConnectPath(pins)  ));
        VERBOSE_CHECK(checkEqual(pins, CONNECT_OFF,     SYS.GetConnectState(pins)));
        VERBOSE_CHECK(checkEqual(pins, VI_GATE_OFF_LOZ, VI.GetGateState(pins)    ));
        VERBOSE_CHECK(checkEqual(pins, VI_SWITCH_AUTO , VI.GetSwitchMode(pins)   ));

        //Trigger
        VERBOSE_CHECK(checkEqual(pins, CONNECT_OFF,                     VI.GetMeasureTriggerConnectState(pins, VI_TRIGGER_START)));
        VERBOSE_CHECK(checkEqual(pins, CONNECT_OFF,                     VI.GetMeasureTriggerConnectState(pins, VI_TRIGGER_STEP) ));
        VERBOSE_CHECK(checkClose(pins, VI100_DEF_MEASURE_TRIGGER_DELAY, VI.GetMeasureTriggerDelay(pins),       PRECISION        ));
        VERBOSE_CHECK(checkEqual(pins, "",                              VI.GetMeasureTriggerSyncRef(pins,      VI_TRIGGER_START)));
        VERBOSE_CHECK(checkEqual(pins, "",                              VI.GetMeasureTriggerSyncRef(pins,      VI_TRIGGER_STEP) ));
        VERBOSE_CHECK(checkEqual(pins, CONNECT_OFF,                     VI.GetSourceTriggerConnectState(pins,  VI_TRIGGER_START)));
        VERBOSE_CHECK(checkEqual(pins, CONNECT_OFF,                     VI.GetSourceTriggerConnectState(pins,  VI_TRIGGER_STEP) ));
        VERBOSE_CHECK(checkEqual(pins, "",                              VI.GetSourceTriggerSyncRef(pins,       VI_TRIGGER_START)));
        VERBOSE_CHECK(checkEqual(pins, "",                              VI.GetSourceTriggerSyncRef(pins,       VI_TRIGGER_STEP) ));

        //Clamp
        VERBOSE_CHECK(checkClose(pins, defVector.clampImax, VI.GetClampImax(pins), PRECISION));
        VERBOSE_CHECK(checkClose(pins, defVector.clampImin, VI.GetClampImin(pins), PRECISION));
        VERBOSE_CHECK(checkClose(pins, defVector.clampVmax, VI.GetClampVmax(pins), PRECISION));
        VERBOSE_CHECK(checkClose(pins, defVector.clampVmin, VI.GetClampVmin(pins), PRECISION));

        //Force
        VERBOSE_CHECK(checkClose(pins, VI100_DEF_FORCEI,       VI.GetForceI(pins),      PRECISION));
        VERBOSE_CHECK(checkClose(pins, defVector.forceIRange,  VI.GetForceIRange(pins), PRECISION));
        VERBOSE_CHECK(checkEqual(pins, VI_FORCE_V,             VI.GetForceType(pins)));
        VERBOSE_CHECK(checkClose(pins, VI100_DEF_FORCEV,       VI.GetForceV(pins),      PRECISION));
        VERBOSE_CHECK(checkClose(pins, VI100_DEF_FORCE_VRANGE, VI.GetForceVRange(pins), PRECISION));

        //Measurement
        PinML measPinsA;
        PinML refPinsA;
        pinTestFixture.GetMostMeasureVdiffPinsPortA(measPinsA, refPinsA);
        if (measPinsA.GetNumPins() > 0 && refPinsA.GetNumPins() > 0) {
            FloatM1D actResultsVdiffM1D;
            const double defMeasureDiffDelay(VI100_MIN_MEASURE_DELAY_MVD * VI100_DEF_SAMPLES_AVG_COUNT);
            VI.MeasureVdiffAverage(measPinsA, refPinsA, actResultsVdiffM1D, static_cast<FloatM1D>(UTL_VOID));
            VERBOSE_CHECK(checkClose(measPinsA, defMeasureDiffDelay          , VI.GetMeasureDelay(measPinsA),  PRECISION));
            VERBOSE_CHECK(checkClose(measPinsA, VI100_DEF_MEASURE_DIFF_VRANGE, VI.GetMeasureVRange(measPinsA), PRECISION));
        }

        FloatM1D actResultsVM1D;
        VI.MeasureVAverage(pinsA, actResultsVM1D, static_cast<FloatM1D>(UTL_VOID));
        VI.ClearMeasurements(pins);
        VERBOSE_CHECK(checkClose(pins, UTL_FAIL_VALUE,                     VI.GetInvalidMeasureValue(pins),    PRECISION));
        VERBOSE_CHECK(checkClose(pins, VI100_DEF_MEASURE_DELAY,            VI.GetMeasureDelay(pins),           PRECISION));
        VERBOSE_CHECK(checkClose(pins, VI100_DEF_MEASURE_FILTER_FREQUENCY, VI.GetMeasureFilterFrequency(pins), PRECISION));
        VERBOSE_CHECK(checkEqual(pins, VI_FILTER_BYPASS,                   VI.GetMeasureFilterType(pins)));
        VERBOSE_CHECK(checkClose(pins, defVector.measureIRange,            VI.GetMeasureIRange(pins),          PRECISION));
        VERBOSE_CHECK(checkEqual(pins, VI100_DEF_MEASURE_MODE,             VI.GetMeasureMode(pins)));
        VERBOSE_CHECK(checkClose(pins, VI100_DEF_MEASURE_SAMPLES,          VI.GetMeasureSamples(pins),         PRECISION));
        VERBOSE_CHECK(checkEqual(pins, VI100_DEF_MEASURE_TYPE,             VI.GetMeasureType(pins)));
        VERBOSE_CHECK(checkClose(pins, VI100_DEF_MEASURE_VRANGE,           VI.GetMeasureVRange(pins),          PRECISION));
        VERBOSE_CHECK(checkEqual(pins, VI100_DEF_SAMPLES_AVG_COUNT,        VI.GetSamplesAverageCount(pins)));

        //Ammeter and Load Compensation
        VERBOSE_CHECK(checkEqual(pins, VI100_DEF_AMMETERCOMPENSATION_STATE, VI.GetAmmeterCompensationState(pins)));
        VERBOSE_CHECK(checkClose(pins, VI100_DEF_BANDWIDTH,                 VI.GetBandwidth(pins),          PRECISION));
        VERBOSE_CHECK(checkClose(pins, defVector.compensationVCload,       VI.GetCompensationVCload(pins), PRECISION));
        VERBOSE_CHECK(checkEqual(pins, VI_COMP_MIN_OVERSHOOT,              VI.GetCompensationVType(pins)));

        //Waveform
        // NOTE: No need to check VI_PR_WAVEFORM_LOOP_COUNT, VI_PR_WAVEFORM_SAMPLES, and waveform force type, since they are handled by the generic waveform manager.
        if (waveform.Length() != 0) {
            VERBOSE_CHECK(checkClose(pins, VI100_DEF_WAVEFORM_RANGE,       VI.GetWaveformRange(waveform, pins),      PRECISION));
            VERBOSE_CHECK(checkClose(pins, VI100_DEF_WAVEFORM_SAMPLE_RATE, VI.GetWaveformSampleRate(waveform, pins), PRECISION));
        }

        //Transient Detect
        VERBOSE_CHECK(checkEqual(pins, VI100_DEF_TRANSIENT_ENABLE,     VI.GetTransientEnable(pins)));
        VERBOSE_CHECK(checkClose(pins, VI100_DEF_TRANSIENT_HIGH_LIMIT, VI.GetTransientHighLimit(pins), PRECISION));
        VERBOSE_CHECK(checkClose(pins, VI100_DEF_TRANSIENT_LOW_LIMIT,  VI.GetTransientLowLimit(pins),  PRECISION));
        VERBOSE_CHECK(checkEqual(pins, VI100_DEF_TRANSIENT_MODE,       VI.GetTransientMode(pins)));
        VERBOSE_CHECK(checkEqual(pins, VI100_DEF_TRANSIENT_TYPE,       VI.GetTransientType(pins)));

        //Miscellaneous
        VERBOSE_CHECK(checkEqual(pins, VI100_DEF_ACCURACY_MODE,    VI.GetAccuracy(pins)));
        VERBOSE_CHECK(checkEqual(pins, VI100_DEF_AUTO_RAILS_STATE, VI.GetAutoRailsState(pins)));
        VERBOSE_CHECK(checkEqual(pins, VI100_DEF_RAILS_MODE,       VI.GetRailsMode(pins)));
        VERBOSE_CHECK(checkClose(pins, VI100_DEF_RAIL_VMAX,        VI.GetRailVmax(pins), PRECISION));
        VERBOSE_CHECK(checkClose(pins, VI100_DEF_RAIL_VMIN,        VI.GetRailVmin(pins), PRECISION));
        VERBOSE_CHECK(checkClose(      VI100_DEF_TIMEOUT,          VI.GetTimeout(),      PRECISION));
        IntM1D GetAlarmsM1D = VI.ReadAlarms(pins);
        VERBOSE_CHECK(checkEqual(pins, VI_ALARM_NONE,              GetAlarmsM1D));
        if (GetAlarmsM1D != VI_ALARM_NONE)
            VERBOSE(VI.ManageAlarms(pins, VI_ALARM_ACTION_DISPLAY_REPORT));
    }

    void CheckNonDefaultsByAPIs(const PinML& staticPins, const PinML& dynaGangMasterPins, const int gangFactor, const StringS& waveform)
    {
        IMPORT_UT_CONTEXT();

        //Ganging Configuration
        if (dynaGangMasterPins != UTL_VOID) {
            FloatM1D maxIM1D;
            FloatM1D minIM1D;
            FloatM1D maxVM1D;
            FloatM1D minVM1D;
            FloatM1D chanLimitIM1D;
            FloatM1D chanLimitVM1D;
            VERBOSE_CHECK(checkNotClose(dynaGangMasterPins, VI100_DEF_CONFIG_V,                VI.GetConfigV(dynaGangMasterPins), PRECISION));
            VERBOSE_CHECK(checkNotClose(dynaGangMasterPins, VI100_DEF_CONFIG_I * gangFactor,   VI.GetConfigI(dynaGangMasterPins), PRECISION));
            VERBOSE(VI.GetConfigI(dynaGangMasterPins, maxIM1D, minIM1D, chanLimitIM1D));
            VERBOSE(VI.GetConfigV(dynaGangMasterPins, maxVM1D, minVM1D, chanLimitVM1D));
            VERBOSE_CHECK(checkNotClose(dynaGangMasterPins, VI100_MAX_CONFIG_I * gangFactor, maxIM1D,       PRECISION));
            VERBOSE_CHECK(checkNotClose(dynaGangMasterPins, VI100_MIN_CONFIG_I * gangFactor, minIM1D,       PRECISION));
            VERBOSE_CHECK(checkNotClose(dynaGangMasterPins, VI100_MAX_CONFIG_V,              maxVM1D,       PRECISION));
            VERBOSE_CHECK(checkNotClose(dynaGangMasterPins, VI100_MIN_CONFIG_V,              minVM1D,       PRECISION));
            VERBOSE_CHECK(checkNotClose(dynaGangMasterPins, VI100_MAX_CONFIG_I * gangFactor, chanLimitIM1D, PRECISION));
            VERBOSE_CHECK(checkNotClose(dynaGangMasterPins, VI100_MAX_CONFIG_V,              chanLimitVM1D, PRECISION));
        }

        const PinML& allPins(staticPins+dynaGangMasterPins);

        //Connection
        VERBOSE_CHECK(checkNotEqual(allPins, VI_MODE_LOCAL,   VI.GetConnectDZMode(allPins)));
        VERBOSE_CHECK(checkNotEqual(allPins, VI_MODE_LOCAL,   VI.GetConnectMode(allPins)  ));
        VERBOSE_CHECK(checkNotEqual(allPins, VI_DISCONNECTED, VI.GetConnectPath(allPins)  ));
        VERBOSE_CHECK(checkNotEqual(allPins, VI_GATE_OFF_LOZ, VI.GetGateState(allPins)    ));
        VERBOSE_CHECK(checkNotEqual(allPins, VI_SWITCH_AUTO,  VI.GetSwitchMode(allPins)   ));

#if 0 //FIXME: deferred until Trigger Delay sprint 25
        //Trigger
        VERBOSE_CHECK(checkNotClose(pins, VI100_DEF_MEASURE_TRIGGER_DELAY, VI.GetMeasureTriggerDelay(pins), PRECISION));
#endif
        VERBOSE_CHECK(checkNotEqual(allPins, CONNECT_OFF,        VI.GetMeasureTriggerConnectState(allPins, TEST_NON_DEFAULT_TRIGGER_TYPE)));
        VERBOSE_CHECK(checkNotEqual(allPins, DefaultSyncRefName, VI.GetMeasureTriggerSyncRef     (allPins, TEST_NON_DEFAULT_TRIGGER_TYPE)));
        VERBOSE_CHECK(checkNotEqual(allPins, CONNECT_OFF,        VI.GetSourceTriggerConnectState (allPins, TEST_NON_DEFAULT_TRIGGER_TYPE)));
        VERBOSE_CHECK(checkNotEqual(allPins, DefaultSyncRefName, VI.GetSourceTriggerSyncRef      (allPins, TEST_NON_DEFAULT_TRIGGER_TYPE)));

        //Clamp
        VERBOSE_CHECK(checkNotClose(allPins, VI100_DEF_CLAMPI_MAX, VI.GetClampImax(allPins), PRECISION));
        VERBOSE_CHECK(checkNotClose(allPins, VI100_DEF_CLAMPI_MIN, VI.GetClampImin(allPins), PRECISION));
        VERBOSE_CHECK(checkNotClose(allPins, VI100_DEF_CLAMPV_MAX, VI.GetClampVmax(allPins), PRECISION));
        VERBOSE_CHECK(checkNotClose(allPins, VI100_DEF_CLAMPV_MIN, VI.GetClampVmin(allPins), PRECISION));

        //Force
        VERBOSE_CHECK(checkNotClose(allPins, VI100_DEF_FORCEI,       VI.GetForceI(allPins),      PRECISION));
        VERBOSE_CHECK(checkNotClose(allPins, VI100_DEF_FORCE_IRANGE, VI.GetForceIRange(allPins), PRECISION));
        VERBOSE_CHECK(checkNotEqual(allPins, VI_FORCE_V,             VI.GetForceType(allPins)             ));
        VERBOSE_CHECK(checkNotClose(allPins, VI100_DEF_FORCEV,       VI.GetForceV(allPins),      PRECISION));
        VERBOSE_CHECK(checkNotClose(allPins, VI100_DEF_FORCE_VRANGE, VI.GetForceVRange(allPins), PRECISION));

        //Measurement
        VERBOSE_CHECK(checkNotClose(allPins, UTL_FAIL_VALUE,              VI.GetInvalidMeasureValue(allPins), PRECISION));
        VERBOSE_CHECK(checkNotClose(allPins, VI100_DEF_MEASURE_DELAY,     VI.GetMeasureDelay(allPins),        PRECISION));
        VERBOSE_CHECK(checkNotClose(allPins, VI100_DEF_MEASURE_IRANGE,    VI.GetMeasureIRange(allPins),       PRECISION));
        VERBOSE_CHECK(checkNotEqual(allPins, VI_MEASURE_AVERAGE,          VI.GetMeasureMode(allPins)                   ));
        // VERBOSE_CHECK(checkNotEqual(      MEASURE_PARALLEL,            VI.GetMeasureMethod()                     ));
        VERBOSE_CHECK(checkNotClose(allPins, VI100_DEF_MEASURE_SAMPLES,   VI.GetMeasureSamples(allPins),      PRECISION));
        VERBOSE_CHECK(checkNotEqual(allPins, VI_MEASURE_V,                VI.GetMeasureType(allPins)                   ));
        VERBOSE_CHECK(checkNotClose(allPins, VI100_DEF_MEASURE_VRANGE,    VI.GetMeasureVRange(allPins),       PRECISION));
        VERBOSE_CHECK(checkNotEqual(allPins, VI100_DEF_SAMPLES_AVG_COUNT, VI.GetSamplesAverageCount(allPins)           ));

        //Ammeter and Load Compensation
        VERBOSE_CHECK(checkNotEqual(allPins, VI100_DEF_AMMETERCOMPENSATION_STATE, VI.GetAmmeterCompensationState(allPins)));
        VERBOSE_CHECK(checkNotClose(allPins, VI100_DEF_BANDWIDTH,                 VI.GetBandwidth(allPins),          PRECISION));
        VERBOSE_CHECK(checkNotClose(allPins, VI100_DEF_COMPENSATION_VCLOAD,       VI.GetCompensationVCload(allPins), PRECISION));
        VERBOSE_CHECK(checkNotEqual(allPins, VI_COMP_MIN_OVERSHOOT,               VI.GetCompensationVType(allPins)));

        //Waveform
         if (waveform.Length() != 0) {
            // NOTE: No need to check VI_PR_WAVEFORM_LOOP_COUNT and VI_PR_WAVEFORM_SAMPLES, since they are handled by the generic waveform manager.
            VERBOSE_CHECK(checkNotClose(allPins, VI100_DEF_WAVEFORM_RANGE,       VI.GetWaveformRange(waveform, allPins),      PRECISION));
            VERBOSE_CHECK(checkNotClose(allPins, VI100_DEF_WAVEFORM_SAMPLE_RATE, VI.GetWaveformSampleRate(waveform, allPins), PRECISION));
         }

#if TEST_TRANSIENT // FIXME: Theses were deferred until Transient sprint
        //Transient Detect
        VERBOSE_CHECK(checkNotEqual(allPins, VI100_DEF_TRANSIENT_ENABLE,     VI.GetTransientEnable(allPins)));
        VERBOSE_CHECK(checkNotClose(allPins, VI100_DEF_TRANSIENT_HIGH_LIMIT, VI.GetTransientHighLimit(allPins), PRECISION));
        VERBOSE_CHECK(checkNotClose(allPins, VI100_DEF_TRANSIENT_LOW_LIMIT,  VI.GetTransientLowLimit(allPins),  PRECISION));
        VERBOSE_CHECK(checkNotEqual(allPins, VI100_DEF_TRANSIENT_MODE,       VI.GetTransientMode(allPins)));
        VERBOSE_CHECK(checkNotEqual(allPins, VI100_DEF_TRANSIENT_TYPE,       VI.GetTransientType(allPins)));
#endif

        //Miscellaneous
        VERBOSE_CHECK(checkNotEqual(allPins, VI100_DEF_ACCURACY_MODE,    VI.GetAccuracy(allPins)));
        VERBOSE_CHECK(checkNotEqual(allPins, VI100_DEF_AUTO_RAILS_STATE, VI.GetAutoRailsState(allPins)));
        // VERBOSE_CHECK(checkNotClose(      VI100_DEF_TIMEOUT,          VI.GetTimeout(),      PRECISION));
        // Not test railsMode since it is not the non default state
        // VERBOSE_CHECK(checkNotEqual(pins, VI100_DEF_RAILS_MODE,       VI.GetRailsMode(allPins)));
        VERBOSE_CHECK(checkNotClose(allPins, VI100_DEF_RAIL_VMAX,        VI.GetRailVmax(allPins), PRECISION));
        VERBOSE_CHECK(checkNotClose(allPins, VI100_DEF_RAIL_VMIN,        VI.GetRailVmin(allPins), PRECISION));
    }

    void CheckNonDefaultsByAPIs(const TestPinStruct& testPins, const int gangFactor, const StringS& waveform, const PinTypeData pinTypeValues)
    {
        IMPORT_UT_CONTEXT();

        PinML const& pins (testPins.pinsAB);
        DefaultVector const& defVector(GetDefaultVector(pins, gangFactor, pinTypeValues));

#if 0 //FIXME: deferred until Ganging sprint
        //Ganging Configuration
        VERBOSE_CHECK(checkNotClose(pins, defVector.configI, VI.GetConfigI(pins), PRECISION));
        VERBOSE_CHECK(checkNotEqual(pins, VI_CONFIG_CONTINUOUS,  VI.GetConfigMode(pins)));
        VERBOSE_CHECK(checkNotClose(pins, defVector.configV, VI.GetConfigV(pins), PRECISION));
#endif

        //Connection
        VERBOSE_CHECK(checkNotEqual(pins, VI_MODE_LOCAL,   VI.GetConnectDZMode(pins)));
        VERBOSE_CHECK(checkNotEqual(pins, VI_MODE_LOCAL,   VI.GetConnectMode(pins)  ));
        VERBOSE_CHECK(checkNotEqual(pins, VI_DISCONNECTED, VI.GetConnectPath(pins)  ));
        VERBOSE_CHECK(checkNotEqual(pins, VI_GATE_OFF_LOZ, VI.GetGateState(pins)    ));
        VERBOSE_CHECK(checkNotEqual(pins, VI_SWITCH_AUTO,  VI.GetSwitchMode(pins)   ));

#if 0 //FIXME: deferred until Trigger Delay sprint 25
        //Trigger
        VERBOSE_CHECK(checkNotClose(pins, VI100_DEF_MEASURE_TRIGGER_DELAY, VI.GetMeasureTriggerDelay(pins), PRECISION));
#endif
        VERBOSE_CHECK(checkNotEqual(pins, CONNECT_OFF,        VI.GetMeasureTriggerConnectState(pins, TEST_NON_DEFAULT_TRIGGER_TYPE)));
        VERBOSE_CHECK(checkNotEqual(pins, DefaultSyncRefName, VI.GetMeasureTriggerSyncRef     (pins, TEST_NON_DEFAULT_TRIGGER_TYPE)));
        VERBOSE_CHECK(checkNotEqual(pins, CONNECT_OFF,        VI.GetSourceTriggerConnectState (pins, TEST_NON_DEFAULT_TRIGGER_TYPE)));
        VERBOSE_CHECK(checkNotEqual(pins, DefaultSyncRefName, VI.GetSourceTriggerSyncRef      (pins, TEST_NON_DEFAULT_TRIGGER_TYPE)));

        //Clamp
        VERBOSE_CHECK(checkNotClose(pins, defVector.clampImax, VI.GetClampImax(pins), PRECISION));
        VERBOSE_CHECK(checkNotClose(pins, defVector.clampImin, VI.GetClampImin(pins), PRECISION));
        VERBOSE_CHECK(checkNotClose(pins, defVector.clampVmax, VI.GetClampVmax(pins), PRECISION));
        VERBOSE_CHECK(checkNotClose(pins, defVector.clampVmin, VI.GetClampVmin(pins), PRECISION));

        //Force
        VERBOSE_CHECK(checkNotClose(pins, VI100_DEF_FORCEI,       VI.GetForceI(pins),      PRECISION));
        VERBOSE_CHECK(checkNotClose(pins, defVector.forceIRange,  VI.GetForceIRange(pins), PRECISION));
        VERBOSE_CHECK(checkNotEqual(pins, VI_FORCE_V,             VI.GetForceType(pins)             ));
        VERBOSE_CHECK(checkNotClose(pins, VI100_DEF_FORCEV,       VI.GetForceV(pins),      PRECISION));
        VERBOSE_CHECK(checkNotClose(pins, VI100_DEF_FORCE_VRANGE, VI.GetForceVRange(pins), PRECISION));

        //Measurement
        VERBOSE_CHECK(checkNotClose(pins, UTL_FAIL_VALUE,              VI.GetInvalidMeasureValue(pins), PRECISION));
        VERBOSE_CHECK(checkNotClose(pins, VI100_DEF_MEASURE_DELAY,     VI.GetMeasureDelay(pins),        PRECISION));
        VERBOSE_CHECK(checkNotClose(pins, defVector.measureIRange,     VI.GetMeasureIRange(pins),       PRECISION));
        VERBOSE_CHECK(checkNotEqual(pins, VI_MEASURE_AVERAGE,          VI.GetMeasureMode(pins)                   ));
        // VERBOSE_CHECK(checkNotEqual(      MEASURE_PARALLEL,            VI.GetMeasureMethod()                     ));
        VERBOSE_CHECK(checkNotClose(pins, VI100_DEF_MEASURE_SAMPLES,   VI.GetMeasureSamples(pins),      PRECISION));
        VERBOSE_CHECK(checkNotEqual(pins, VI_MEASURE_V,                VI.GetMeasureType(pins)                   ));
        VERBOSE_CHECK(checkNotClose(pins, VI100_DEF_MEASURE_VRANGE,    VI.GetMeasureVRange(pins),       PRECISION));
        VERBOSE_CHECK(checkNotEqual(pins, VI100_DEF_SAMPLES_AVG_COUNT, VI.GetSamplesAverageCount(pins)           ));

        //Ammeter and Load Compensation
        VERBOSE_CHECK(checkNotEqual(pins, VI100_DEF_AMMETERCOMPENSATION_STATE, VI.GetAmmeterCompensationState(pins)));
        VERBOSE_CHECK(checkNotClose(pins, VI100_DEF_BANDWIDTH,                 VI.GetBandwidth(pins),          PRECISION));
        VERBOSE_CHECK(checkNotClose(pins, defVector.compensationVCload,        VI.GetCompensationVCload(pins), PRECISION));
        VERBOSE_CHECK(checkNotEqual(pins, VI_COMP_MIN_OVERSHOOT,               VI.GetCompensationVType(pins)));

        //Waveform
         if (waveform.Length() != 0) {
            // NOTE: No need to check VI_PR_WAVEFORM_LOOP_COUNT and VI_PR_WAVEFORM_SAMPLES, since they are handled by the generic waveform manager.
            VERBOSE_CHECK(checkNotClose(pins, VI100_DEF_WAVEFORM_RANGE,       VI.GetWaveformRange(waveform, pins),      PRECISION));
            VERBOSE_CHECK(checkNotClose(pins, VI100_DEF_WAVEFORM_SAMPLE_RATE, VI.GetWaveformSampleRate(waveform, pins), PRECISION));
         }

#if TEST_TRANSIENT // FIXME: Theses were deferred until Transient sprint
        //Transient Detect
        VERBOSE_CHECK(checkNotEqual(pins, VI100_DEF_TRANSIENT_ENABLE,     VI.GetTransientEnable(pins)));
        VERBOSE_CHECK(checkNotClose(pins, VI100_DEF_TRANSIENT_HIGH_LIMIT, VI.GetTransientHighLimit(pins), PRECISION));
        VERBOSE_CHECK(checkNotClose(pins, VI100_DEF_TRANSIENT_LOW_LIMIT,  VI.GetTransientLowLimit(pins),  PRECISION));
        VERBOSE_CHECK(checkNotEqual(pins, VI100_DEF_TRANSIENT_MODE,       VI.GetTransientMode(pins)));
        VERBOSE_CHECK(checkNotEqual(pins, VI100_DEF_TRANSIENT_TYPE,       VI.GetTransientType(pins)));
#endif

        //Miscellaneous
        VERBOSE_CHECK(checkNotEqual(pins, VI100_DEF_ACCURACY_MODE,    VI.GetAccuracy(pins)));
        VERBOSE_CHECK(checkNotEqual(pins, VI100_DEF_AUTO_RAILS_STATE, VI.GetAutoRailsState(pins)));
        // VERBOSE_CHECK(checkNotClose(      VI100_DEF_TIMEOUT,          VI.GetTimeout(),      PRECISION));
        // Not test railsMode since it is not the non default state
        // VERBOSE_CHECK(checkNotEqual(pins, VI100_DEF_RAILS_MODE,       VI.GetRailsMode(pins)));
        VERBOSE_CHECK(checkNotClose(pins, VI100_DEF_RAIL_VMAX,        VI.GetRailVmax(pins), PRECISION));
        VERBOSE_CHECK(checkNotClose(pins, VI100_DEF_RAIL_VMIN,        VI.GetRailVmin(pins), PRECISION));
    }

    void CheckNonDefaultsByAPIs(const PinTestFixture& pinTestFixture, const StringS& waveform)
    {
        IMPORT_UT_CONTEXT();

        PinML const& pins (pinTestFixture.pinGroup           );
        PinML const& pinsA(pinTestFixture.pinGroup.GetPortA());
        PinML const& pinsB(pinTestFixture.pinGroup.GetPortB());
        DefaultVector const& defVector(pinTestFixture.defaultVector);

#if 0 //FIXME: deferred until Ganging sprint
        //Ganging Configuration
        VERBOSE_CHECK(checkNotClose(pins, defVector.configI, VI.GetConfigI(pins), PRECISION));
        VERBOSE_CHECK(checkNotEqual(pins, VI_CONFIG_CONTINUOUS,  VI.GetConfigMode(pins)));
        VERBOSE_CHECK(checkNotClose(pins, defVector.configV, VI.GetConfigV(pins), PRECISION));
#endif

        //Connection
        VERBOSE_CHECK(checkNotEqual(pins, VI_MODE_LOCAL,   VI.GetConnectDZMode(pins)));
        VERBOSE_CHECK(checkNotEqual(pins, VI_MODE_LOCAL,   VI.GetConnectMode(pins)  ));
        VERBOSE_CHECK(checkNotEqual(pins, VI_DISCONNECTED, VI.GetConnectPath(pins)  ));
        VERBOSE_CHECK(checkNotEqual(pins, VI_GATE_OFF_LOZ, VI.GetGateState(pins)    ));
        VERBOSE_CHECK(checkNotEqual(pins, VI_SWITCH_AUTO,  VI.GetSwitchMode(pins)   ));

#if 0 //FIXME: deferred until Trigger Delay sprint 25
        //Trigger
        VERBOSE_CHECK(checkNotClose(pins, VI100_DEF_MEASURE_TRIGGER_DELAY, VI.GetMeasureTriggerDelay(pins), PRECISION));
#endif
        VERBOSE_CHECK(checkNotEqual(pins, CONNECT_OFF,        VI.GetMeasureTriggerConnectState(pins, TEST_NON_DEFAULT_TRIGGER_TYPE)));
        VERBOSE_CHECK(checkNotEqual(pins, DefaultSyncRefName, VI.GetMeasureTriggerSyncRef     (pins, TEST_NON_DEFAULT_TRIGGER_TYPE)));
        VERBOSE_CHECK(checkNotEqual(pins, CONNECT_OFF,        VI.GetSourceTriggerConnectState (pins, TEST_NON_DEFAULT_TRIGGER_TYPE)));
        VERBOSE_CHECK(checkNotEqual(pins, DefaultSyncRefName, VI.GetSourceTriggerSyncRef      (pins, TEST_NON_DEFAULT_TRIGGER_TYPE)));

        //Clamp
        VERBOSE_CHECK(checkNotClose(pins, defVector.clampImax, VI.GetClampImax(pins), PRECISION));
        VERBOSE_CHECK(checkNotClose(pins, defVector.clampImin, VI.GetClampImin(pins), PRECISION));
        VERBOSE_CHECK(checkNotClose(pins, defVector.clampVmax, VI.GetClampVmax(pins), PRECISION));
        VERBOSE_CHECK(checkNotClose(pins, defVector.clampVmin, VI.GetClampVmin(pins), PRECISION));

        //Force
        VERBOSE_CHECK(checkNotClose(pins, VI100_DEF_FORCEI,       VI.GetForceI(pins),      PRECISION));
        VERBOSE_CHECK(checkNotClose(pins, defVector.forceIRange,  VI.GetForceIRange(pins), PRECISION));
        VERBOSE_CHECK(checkNotEqual(pins, VI_FORCE_V,             VI.GetForceType(pins)             ));
        VERBOSE_CHECK(checkNotClose(pins, VI100_DEF_FORCEV,       VI.GetForceV(pins),      PRECISION));
        VERBOSE_CHECK(checkNotClose(pins, VI100_DEF_FORCE_VRANGE, VI.GetForceVRange(pins), PRECISION));

        //Measurement
        VERBOSE_CHECK(checkNotClose(pins, UTL_FAIL_VALUE,              VI.GetInvalidMeasureValue(pins), PRECISION));
        VERBOSE_CHECK(checkNotClose(pins, VI100_DEF_MEASURE_DELAY,     VI.GetMeasureDelay(pins),        PRECISION));
        VERBOSE_CHECK(checkNotClose(pins, defVector.measureIRange,     VI.GetMeasureIRange(pins),       PRECISION));
        VERBOSE_CHECK(checkNotEqual(pins, VI_MEASURE_AVERAGE,          VI.GetMeasureMode(pins)                   ));
        // VERBOSE_CHECK(checkNotEqual(      MEASURE_PARALLEL,            VI.GetMeasureMethod()                     ));
        VERBOSE_CHECK(checkNotClose(pins, VI100_DEF_MEASURE_SAMPLES,   VI.GetMeasureSamples(pins),      PRECISION));
        VERBOSE_CHECK(checkNotEqual(pins, VI_MEASURE_V,                VI.GetMeasureType(pins)                   ));
        VERBOSE_CHECK(checkNotClose(pins, VI100_DEF_MEASURE_VRANGE,    VI.GetMeasureVRange(pins),       PRECISION));
        VERBOSE_CHECK(checkNotEqual(pins, VI100_DEF_SAMPLES_AVG_COUNT, VI.GetSamplesAverageCount(pins)           ));

        //Ammeter and Load Compensation
        VERBOSE_CHECK(checkNotEqual(pins, VI100_DEF_AMMETERCOMPENSATION_STATE, VI.GetAmmeterCompensationState(pins)));
        VERBOSE_CHECK(checkNotClose(pins, VI100_DEF_BANDWIDTH,                 VI.GetBandwidth(pins),          PRECISION));
        VERBOSE_CHECK(checkNotClose(pins, defVector.compensationVCload,        VI.GetCompensationVCload(pins), PRECISION));
        VERBOSE_CHECK(checkNotEqual(pins, VI_COMP_MIN_OVERSHOOT,               VI.GetCompensationVType(pins)));

        //Waveform
         if (waveform.Length() != 0) {
            // NOTE: No need to check VI_PR_WAVEFORM_LOOP_COUNT and VI_PR_WAVEFORM_SAMPLES, since they are handled by the generic waveform manager.
            VERBOSE_CHECK(checkNotClose(pins, VI100_DEF_WAVEFORM_RANGE,       VI.GetWaveformRange(waveform, pins),      PRECISION));
            VERBOSE_CHECK(checkNotClose(pins, VI100_DEF_WAVEFORM_SAMPLE_RATE, VI.GetWaveformSampleRate(waveform, pins), PRECISION));
         }

#if TEST_TRANSIENT // FIXME: Theses were deferred until Transient sprint
        //Transient Detect
        VERBOSE_CHECK(checkNotEqual(pins, VI100_DEF_TRANSIENT_ENABLE,     VI.GetTransientEnable(pins)));
        VERBOSE_CHECK(checkNotClose(pins, VI100_DEF_TRANSIENT_HIGH_LIMIT, VI.GetTransientHighLimit(pins), PRECISION));
        VERBOSE_CHECK(checkNotClose(pins, VI100_DEF_TRANSIENT_LOW_LIMIT,  VI.GetTransientLowLimit(pins),  PRECISION));
        VERBOSE_CHECK(checkNotEqual(pins, VI100_DEF_TRANSIENT_MODE,       VI.GetTransientMode(pins)));
        VERBOSE_CHECK(checkNotEqual(pins, VI100_DEF_TRANSIENT_TYPE,       VI.GetTransientType(pins)));
#endif

        //Miscellaneous
        VERBOSE_CHECK(checkNotEqual(pins, VI100_DEF_ACCURACY_MODE,    VI.GetAccuracy(pins)));
        VERBOSE_CHECK(checkNotEqual(pins, VI100_DEF_AUTO_RAILS_STATE, VI.GetAutoRailsState(pins)));
        // VERBOSE_CHECK(checkNotClose(      VI100_DEF_TIMEOUT,          VI.GetTimeout(),      PRECISION));
        // Not test railsMode since it is not the non default state
        // VERBOSE_CHECK(checkNotEqual(pins, VI100_DEF_RAILS_MODE,       VI.GetRailsMode(pins)));
        VERBOSE_CHECK(checkNotClose(pins, VI100_DEF_RAIL_VMAX,        VI.GetRailVmax(pins), PRECISION));
        VERBOSE_CHECK(checkNotClose(pins, VI100_DEF_RAIL_VMIN,        VI.GetRailVmin(pins), PRECISION));
    }

    void SetNonDefaultsByAPIs(const PinML& staticPins, const PinML& staticPinsA, const PinML& staticPinsB, const PinML& dynaGangMasterPins, const PinML& dynaGangMasterPinsA, const PinML& dynaGangMasterPinsB, const int gangFactor, const StringS& notDefSyncRef, const StringS& waveform)
    {
        IMPORT_UT_CONTEXT();
        using namespace SEG1::VIC;

        // This helper is focused on getting the properties and certain registers to their default state without
        // major concern for the correct HW ordering of the operations and without concern for successful active settling of the channel output.
        // The HUT execution is not guaranteed to be DUT SAFE!
        // The order of the API's should not violate instrument rules that protect the instrument from damage. Otherwise, they are ordered by area of functionality.
#ifdef ACTIVE_SETTLE_CONTROL_ENABLED
        // This helper will disable active settling during its execution and then restore the active settling setup to its prior state at the conclusion of its execution.
        ActiveSettleControlRestore activeSettleControlRestore(pins,0);
#endif

        // Ganging Configuration
        if (dynaGangMasterPinsA != UTL_VOID) {
            const double chanLimitI(Lower(VI100_DEF_CONFIG_I));
            const double chanLimitV(Lower(VI100_MAX_CONFIG_V));
            const double maxI( chanLimitI * gangFactor); // ganging
            const double minI(-chanLimitI * gangFactor);
            const double maxV(Lower(VI100_MAX_CONFIG_V));
            const double minV(Higher(VI100_MIN_CONFIG_V));
            VERBOSE(VI.SetConfig(dynaGangMasterPinsA, VI_CONFIG_CONTINUOUS, maxI, maxV, minI, minV, chanLimitI, chanLimitV));
        }

        const PinML& allPins(staticPins+dynaGangMasterPins);
        const PinML& allPinsA(staticPinsA+dynaGangMasterPinsA);
        const PinML& allPinsB(staticPinsB+dynaGangMasterPinsB);

        // To prevent hot switching, get Irange, Iclamps to 500nA and Vclamps to 1.0V firstly before connection
        VERBOSE(VI.SetClampsV(allPins, 1.0, -1.0));
        VERBOSE(VI.SetClampsI(allPins, 500e-9, -500e-9));
        VERBOSE(VI.ForceI(allPins, 0, 500e-9));
        VERBOSE(VI.ForceV(allPins, 0));

        // Connection
        VI_CONNECT_PATH constexpr notDefConnectPath  (VI_TO_DUT     );
        VI_CONNECT_MODE constexpr notDefConnectMode  (VI_MODE_REMOTE);
        VI_CONNECT_MODE constexpr notDefConnectDZMode(VI_MODE_REMOTE);
        VI_GATE_STATE   constexpr notDefGateState    (VI_GATE_ON    );
        VI_SWITCH_MODE  constexpr notDefSwitchMode   (VI_SWITCH_HOT );
#if 0   // FIXME: test trigger delay API's with sprint 25
        // Trigger
        double constexpr notDefMeasureTriggerDelay(Higher(VI100_DEF_MEASURE_TRIGGER_DELAY));
        VERBOSE(VI.SetMeasureTriggerDelay(allPins, notDefMeasureTriggerDelay                ));
#endif
        VERBOSE(VI.ConnectMeasureTrigger(allPins,  TEST_NON_DEFAULT_TRIGGER_TYPE, notDefSyncRef    ));
        VERBOSE(VI.ConnectSourceTrigger (allPins,  TEST_NON_DEFAULT_TRIGGER_TYPE, notDefSyncRef    ));
        VERBOSE(VI.Connect              (allPinsA, notDefConnectPath,             notDefConnectMode));
        VERBOSE(VI.ConnectDZ            (allPinsB, notDefConnectDZMode                             ));
        VERBOSE(VI.SetSwitchMode        (allPins , notDefSwitchMode                                ));
        VERBOSE(VI.Gate                 (allPins , notDefGateState                                 ));

        // Clamp
        double const notDefForceIRange   (40e-6 * gangFactor                                       );
        double const expNotDefForceIRange(PromoteToHardwareFCMIRange(notDefForceIRange, gangFactor));
        double const notDefClampIMax     (constmin(VI100_MAX_CLAMPI_MAX,  notDefForceIRange * 0.1 ));
        double const notDefClampIMin     (constmax(VI100_MIN_CLAMPI_MIN, -notDefForceIRange * 0.1 ));
        double const notDefClampVMax     (constmin(VI100_DEF_CLAMPV_MAX,  1.0                     ));
        double const notDefClampVMin     (constmax(VI100_DEF_CLAMPV_MIN, -1.0                     ));
        VERBOSE(VI.SetMeasureIRange(allPins, notDefForceIRange               )); // so that clampsI won't exceed Irange
        VERBOSE(VI.SetClampsI      (allPins, notDefClampIMax, notDefClampIMin));
        VERBOSE(VI.SetClampsV      (allPins, notDefClampVMax, notDefClampVMin));

        // Ammeter and Load Compensation
        bool                 constexpr notDefAmmeterCompensationState(!VI100_DEF_AMMETERCOMPENSATION_STATE );
        double               constexpr notDefBandwidth               (VI100_DEF_BANDWIDTH * 2              );
        double               const     notDefCompensationVCload      (10.0e-6                              );
        VI_COMPENSATION_TYPE constexpr notDefCompensationType        (VI_COMP_MIN_SETTLING_TIME           );
        VERBOSE(VI.SetAmmeterCompensation(allPins, notDefAmmeterCompensationState                           ));
        VERBOSE(VI.SetBandwidth          (allPins, notDefBandwidth                                          ));
        VERBOSE(VI.SetBandwidthV         (allPins, notDefCompensationType,         notDefCompensationVCload ));

#if TEST_TRANSIENT // FIXME: Theses were deferred until Transient sprint
        // Transient Detect
        bool                constexpr notDefTransientEnable   (!VI100_DEF_TRANSIENT_ENABLE           );
        double              constexpr notDefTransientHighLimit(Lower (VI100_DEF_TRANSIENT_HIGH_LIMIT));
        double              constexpr notDefTransientLowLimit (Higher(VI100_DEF_TRANSIENT_LOW_LIMIT ));
        VI_TRANSIENT_STATUS constexpr notDefTransientMode     (VI_TRANSIENT_TRIP_BOTH               );
        VI_MEASURE_TYPE     constexpr notDefTransientType     (VI_MEASURE_I                         );
        if (notDefTransientEnable)
            VERBOSE(VI.EnableTransientDetect(allPins));
        else
            VERBOSE(VI.DisableTransientDetect(allPins));
        VERBOSE(VI.SetTransientLimits(allPins, notDefTransientType,      notDefTransientMode,            notDefTransientHighLimit, notDefTransientLowLimit));
#endif
        // Force
        double        const     notDefForceI     (FI_REF_SET_VAL_LSB_arr[2] * gangFactor         ); // very small current
        double        constexpr notDefForceV     (FV_REF_SET_VAL_LSB_arr[1]                      );
        double        constexpr notDefForceVRange(Higher(Higher(VI100_DEF_FORCE_VRANGE))         );
        double        const     expForceVRange   (PromoteToHardwareForceVRange(notDefForceVRange));
        VI_FORCE_TYPE constexpr notDefForceType  (VI_FORCE_I                                     );
        VERBOSE(VI.SetClampsV      (allPins, VI100_MIN_CLAMPV_MAX, VI100_MAX_CLAMPV_MIN)); // in VM mode or VI_GATE_OFF_HIZ the MVrange will depend on the force value, if ForceV < ClampVMax will report error
        VERBOSE(VI.ForceV          (allPins, notDefForceV, notDefForceVRange           ));
        VERBOSE(VI.SetMeasureVRange(allPins, VI100_DEF_MEASURE_VRANGE                  )); // still use default MVrange here
        VERBOSE(VI.ForceI          (allPins, notDefForceI, notDefForceIRange           ));

        // Measurement
        PinML measPins;
        PinML refPins;
        GetMostMeasureVdiffPins(allPins, gangFactor, 1, 7, measPins, refPins); //FIXME: should solve it for multi-ganging
        double          const     notDefInvalidMeasValue(888.77e-3                          );
        double          constexpr notDefMeasDelay       (Higher(1e-06                      ));
        double          constexpr notDefMeasVRange      (VI100_DEF_MEASURE_VRANGE / 4       );  // Needs to be a promoted value so check will pass.
        unsigned        constexpr notDefMeasSamples     (Higher(VI100_DEF_MEASURE_SAMPLES  ));
        unsigned        constexpr notDefSamplesAvgCount (Higher(VI100_DEF_SAMPLES_AVG_COUNT));
        MEASURE_METHOD  constexpr notDefMeasMethod      (MEASURE_SERIAL                     );
        VI_MEASURE_MODE constexpr notDefMeasMode        (VI_MEASURE_SAMPLES                 );
        VI_MEASURE_TYPE constexpr notDefMeasType        (VI_MEASURE_I                       );
        VI_MEASURE_TYPE constexpr notDefMeasDiffType    (VI_MEASURE_VDIFF                   );
        VERBOSE(VI.SetInvalidMeasureValue(allPins, notDefInvalidMeasValue                      ));
        VERBOSE(VI.SetMeasureDelay       (allPins, notDefMeasDelay                             ));
        VERBOSE(VI.SetMeasureVRange      (allPins, notDefMeasVRange                            ));
        VERBOSE(VI.SetMeasureMethod      (      notDefMeasMethod                               ));
        VERBOSE(VI.ClearMeasurements     (allPins                                              ));
        VERBOSE(VI.SetMeasureSamples     (allPins, notDefMeasSamples                           ));
        VERBOSE(VI.SetSamplesAverageCount(allPins, notDefSamplesAvgCount                       ));
        VERBOSE(VI.StartMeasureDiff      (measPins, refPins, notDefMeasDiffType, notDefMeasMode));
        VERBOSE(VI.ClearMeasurements     (measPins                                             ));
        VERBOSE(VI.StartMeasure          (allPins, notDefMeasType,         notDefMeasMode      ));
        VERBOSE_CHECK(checkEqual         (      notDefMeasMethod,       VI.GetMeasureMethod()  ));

        // Miscellaneous
        bool             constexpr notDefAutoRailsState(!VI100_DEF_AUTO_RAILS_STATE );
        double           const     notDefRailVmax      (Higher(VI100_DEF_CLAMPV_MAX));
        double           const     notDefRailVmin      (Lower (VI100_DEF_CLAMPV_MIN));
        double           constexpr notDefTimeout       (Higher(VI100_DEF_TIMEOUT   ));
        VI_ACCURACY_MODE constexpr notDefAccuracyMode  (VI_ACCURACY_LOW             );
        VI_RAILS_MODE    constexpr notDefRailsMode     (VI_RAILS_BALANCED           );
        double           const     notDefRailsModeVmax (VI100_BALANCED_RAIL_VMAX    );
        double           const     notDefRailsModeVmin (VI100_BALANCED_RAIL_VMIN    );

        const RailsPower railsPower(notDefRailsModeVmax, notDefRailsModeVmin);
        bool dummyValid(true);
        const double clampImaxLimit(constmin(railsPower.GetClampImaxQ1(expNotDefForceIRange, gangFactor, dummyValid), railsPower.GetClampImaxQ2(expNotDefForceIRange, notDefForceV, gangFactor, dummyValid)));
        const double clampIminLimit(constmax(railsPower.GetClampIminQ4(expNotDefForceIRange, notDefForceV, gangFactor, dummyValid), railsPower.GetClampIminQ3(expNotDefForceIRange, gangFactor, dummyValid)));

        VERBOSE(VI.SetAccuracy  (allPins, notDefAccuracyMode                                       ));
        VERBOSE(VI.SetTimeout   (      notDefTimeout                                               ));
        VERBOSE_CHECK(checkClose(      notDefTimeout,        VI.GetTimeout(),             PRECISION));

        VERBOSE(VI.ForceV          (allPins, notDefForceV,    notDefForceVRange                    ));
        VERBOSE(VI.SetMeasureVRange(allPins, notDefMeasVRange                                      )); // keep MVrange unchanged
        if (VI.GetClampImax(allPins) <= clampImaxLimit && VI.GetClampImin(allPins) >= clampIminLimit) {
            VERBOSE(VI.SetRailsV(allPins, notDefRailVmax, notDefRailVmin, notDefRailsMode)); // set rails by rail mode
        }
        VERBOSE(VI.ForceI   (allPins, notDefForceI,    notDefForceIRange)); // back to nondefault force type

        // This needs to be performed after the Miscellaneous API's otherwise the Waveform Glitch Protection feature will cause errors
        // to be reported for VI.SetRailsV(), VI.ForceI() and VI.ForceV() calls in the section above.
        if (waveform.Length() != 0) {
            // pins are already in FI mode and gated on in prior steps.
            double const& notDefWaveformRange     (expNotDefForceIRange);
            double const& notDefWaveformSampleRate(VI100_MIN_WAVEFORM_SAMPLE_RATE);
            VERBOSE(VI.DefineTriangleWaveform(waveform, allPins, 8e-9, 24e-9, VI100_MAX_WAVEFORM_SAMPLE, VI_FORCE_I));
            VERBOSE(VI.SetWaveformLoopCount  (waveform, Higher(VI100_DEF_WAVEFORM_LOOP_COUNT)));
            VERBOSE(VI.SetWaveformRange      (waveform, notDefWaveformRange));
            VERBOSE(VI.SetWaveformSampleRate (waveform, notDefWaveformSampleRate));
            VERBOSE(VI.LoadWaveform          (waveform));
            VERBOSE(VI.SelectWaveform        (waveform, allPins));
            VERBOSE(VI.PrepareWaveform       ());
            VERBOSE(VI.StartWaveform         (allPins));
        }
    }

    void SetNonDefaultsByAPIs(const TestPinStruct& testPins, const int gangFactor, const StringS& notDefSyncRef, const StringS& waveform, const PinTypeData pinTypeValues)
    {
        IMPORT_UT_CONTEXT();
        using namespace SEG1::VIC;

        PinML const& pins (testPins.pinsAB);
        PinML const& pinsA(testPins.pinsA );
        PinML const& pinsB(testPins.pinsB);
        DefaultVector const& defaults(GetDefaultVector(pins, gangFactor, pinTypeValues));
        LimitVector   const& limits  (GetLimitVector(pins, gangFactor, pinTypeValues)  );

        // This helper is focused on getting the properties and certain registers to their default state without
        // major concern for the correct HW ordering of the operations and without concern for successful active settling of the channel output.
        // The HUT execution is not guaranteed to be DUT SAFE!
        // The order of the API's should not violate instrument rules that protect the instrument from damage. Otherwise, they are ordered by area of functionality.
#ifdef ACTIVE_SETTLE_CONTROL_ENABLED
        // This helper will disable active settling during its execution and then restore the active settling setup to its prior state at the conclusion of its execution.
        ActiveSettleControlRestore activeSettleControlRestore(pins,0);
#endif

#if 0 // FIXME: deferred until Ganging sprint
        // Ganging Configuration
        // double constexpr notDefConfigV(Lower(VI100_DEF_FORCE_VRANGE      ));
        // double const     notDefConfigI(Lower(defaults.forceIRange));
        // This is no-op
        // VERBOSE(VI.SetConfig    (pins, notDefConfigV, notDefConfigI                 ));
        // VERBOSE_CHECK(checkClose(pins, notDefConfigI, VI.GetConfigI(pins), PRECISION));
        // VERBOSE_CHECK(checkClose(pins, notDefConfigV, VI.GetConfigV(pins), PRECISION));
#endif
        // To prevent hot switching, get Irange, Iclamps to 500nA and Vclamps to 1.0V firstly before connection
        VERBOSE(VI.SetClampsV(pins, 1.0, -1.0));
        VERBOSE(VI.SetClampsI(pins, 500e-9, -500e-9));
        VERBOSE(VI.ForceI(pins, 0, 500e-9));
        VERBOSE(VI.ForceV(pins, 0));

        // Connection
        VI_CONNECT_PATH constexpr notDefConnectPath  (VI_TO_DUT      );
        VI_CONNECT_MODE constexpr notDefConnectMode  (VI_MODE_REMOTE );
        VI_CONNECT_MODE constexpr notDefConnectDZMode(VI_MODE_REMOTE );
        VI_GATE_STATE   constexpr notDefGateState    (VI_GATE_ON     );
        VI_SWITCH_MODE  constexpr notDefSwitchMode   (VI_SWITCH_HOT  );
#if 0   // FIXME: test trigger delay API's with sprint 25
        // Trigger
        double constexpr notDefMeasureTriggerDelay(Higher(VI100_DEF_MEASURE_TRIGGER_DELAY));
        VERBOSE(VI.SetMeasureTriggerDelay(pins, notDefMeasureTriggerDelay                ));
#endif
        VERBOSE(VI.ConnectMeasureTrigger(pins, TEST_NON_DEFAULT_TRIGGER_TYPE, notDefSyncRef));
        VERBOSE(VI.ConnectSourceTrigger (pins, TEST_NON_DEFAULT_TRIGGER_TYPE, notDefSyncRef));
        VERBOSE(VI.Connect      (pinsA, notDefConnectPath,  notDefConnectMode));
        VERBOSE(VI.ConnectDZ    (pinsB, notDefConnectDZMode                  ));
        VERBOSE(VI.SetSwitchMode(pins , notDefSwitchMode                     ));
        VERBOSE(VI.Gate         (pins , notDefGateState                      ));

        // Clamp
        double const notDefForceIRange   (40e-6 * gangFactor                                          );
        double const expNotDefForceIRange(PromoteToHardwareFCMIRange(notDefForceIRange, gangFactor   ));
        double const notDefClampIMax     (constmin(limits.clampImaxMax, notDefForceIRange  * 0.1));
        double const notDefClampIMin     (constmax(limits.clampIminMin, -notDefForceIRange * 0.1));
        double const notDefClampVMax     (constmin(defaults.clampVmax, 1.0                          ));
        double const notDefClampVMin     (constmax(defaults.clampVmin, -1.0                         ));
        VERBOSE(VI.SetMeasureIRange(pins, notDefForceIRange               )); // so that clampsI won't exceed Irange
        VERBOSE(VI.SetClampsI      (pins, notDefClampIMax, notDefClampIMin));
        VERBOSE(VI.SetClampsV      (pins, notDefClampVMax, notDefClampVMin));

        // Ammeter and Load Compensation
        bool                 constexpr notDefAmmeterCompensationState(!VI100_DEF_AMMETERCOMPENSATION_STATE );
        double               constexpr notDefBandwidth               (VI100_DEF_BANDWIDTH * 2              );
        double               const     notDefCompensationVCload      (10.0e-6                              );
        VI_COMPENSATION_TYPE constexpr notDefCompensationType        (VI_COMP_MIN_SETTLING_TIME           );
        VERBOSE(VI.SetAmmeterCompensation(pins, notDefAmmeterCompensationState                           ));
        VERBOSE(VI.SetBandwidth          (pins, notDefBandwidth                                          ));
        VERBOSE(VI.SetBandwidthV         (pins, notDefCompensationType,         notDefCompensationVCload ));

#if TEST_TRANSIENT // FIXME: Theses were deferred until Transient sprint
        // Transient Detect
        bool                constexpr notDefTransientEnable   (!VI100_DEF_TRANSIENT_ENABLE           );
        double              constexpr notDefTransientHighLimit(Lower (VI100_DEF_TRANSIENT_HIGH_LIMIT));
        double              constexpr notDefTransientLowLimit (Higher(VI100_DEF_TRANSIENT_LOW_LIMIT ));
        VI_TRANSIENT_STATUS constexpr notDefTransientMode     (VI_TRANSIENT_TRIP_BOTH               );
        VI_MEASURE_TYPE     constexpr notDefTransientType     (VI_MEASURE_I                         );
        if (notDefTransientEnable)
            VERBOSE(VI.EnableTransientDetect(pins));
        else
            VERBOSE(VI.DisableTransientDetect(pins));
        VERBOSE(VI.SetTransientLimits(pins, notDefTransientType,      notDefTransientMode,            notDefTransientHighLimit, notDefTransientLowLimit));
#endif
        // Force
        double        const     notDefForceI     (FI_REF_SET_VAL_LSB_arr[2] * gangFactor         ); // very small current
        double        constexpr notDefForceV     (FV_REF_SET_VAL_LSB_arr[1]                      );
        double        constexpr notDefForceVRange(Higher(Higher(VI100_DEF_FORCE_VRANGE))         );
        double        const     expForceVRange   (PromoteToHardwareForceVRange(notDefForceVRange));
        VI_FORCE_TYPE constexpr notDefForceType  (VI_FORCE_I                                     );
        VERBOSE(VI.SetClampsV      (pins, VI100_MIN_CLAMPV_MAX, VI100_MAX_CLAMPV_MIN)); // in VM mode or VI_GATE_OFF_HIZ the MVrange will depend on the force value, if ForceV < ClampVMax will report error
        VERBOSE(VI.ForceV          (pins, notDefForceV, notDefForceVRange           ));
        VERBOSE(VI.SetMeasureVRange(pins, VI100_DEF_MEASURE_VRANGE                  )); // still use default MVrange here
        VERBOSE(VI.ForceI          (pins, notDefForceI, notDefForceIRange           ));

        // Measurement
        PinML measPins;
        PinML refPins;
        GetMostMeasureVdiffPins(pins, gangFactor, 1, 7, measPins, refPins); //FIXME: should solve it for multi-ganging
        double          const     notDefInvalidMeasValue(888.77e-3                          );
        double          constexpr notDefMeasDelay       (Higher(1e-06                      ));
        double          constexpr notDefMeasVRange      (VI100_DEF_MEASURE_VRANGE / 4       );  // Needs to be a promoted value so check will pass.
        unsigned        constexpr notDefMeasSamples     (Higher(VI100_DEF_MEASURE_SAMPLES  ));
        unsigned        constexpr notDefSamplesAvgCount (Higher(VI100_DEF_SAMPLES_AVG_COUNT));
        MEASURE_METHOD  constexpr notDefMeasMethod      (MEASURE_SERIAL                     );
        VI_MEASURE_MODE constexpr notDefMeasMode        (VI_MEASURE_SAMPLES                 );
        VI_MEASURE_TYPE constexpr notDefMeasType        (VI_MEASURE_I                       );
        VI_MEASURE_TYPE constexpr notDefMeasDiffType    (VI_MEASURE_VDIFF                   );
        VERBOSE(VI.SetInvalidMeasureValue(pins, notDefInvalidMeasValue                         ));
        VERBOSE(VI.SetMeasureDelay       (pins, notDefMeasDelay                                ));
        VERBOSE(VI.SetMeasureVRange      (pins, notDefMeasVRange                               ));
        VERBOSE(VI.SetMeasureMethod      (      notDefMeasMethod                               ));
        VERBOSE(VI.ClearMeasurements     (pins                                                 ));
        VERBOSE(VI.SetMeasureSamples     (pins, notDefMeasSamples                              ));
        VERBOSE(VI.SetSamplesAverageCount(pins, notDefSamplesAvgCount                          ));
        VERBOSE(VI.StartMeasureDiff      (measPins, refPins, notDefMeasDiffType, notDefMeasMode));
        VERBOSE(VI.ClearMeasurements     (measPins                                             ));
        VERBOSE(VI.StartMeasure          (pins, notDefMeasType,         notDefMeasMode         ));
        VERBOSE_CHECK(checkEqual         (      notDefMeasMethod,       VI.GetMeasureMethod()  ));

        // Miscellaneous
        bool             constexpr notDefAutoRailsState(!VI100_DEF_AUTO_RAILS_STATE);
        double           const     notDefRailVmax      (Higher(defaults.clampVmax));
        double           const     notDefRailVmin      (Lower (defaults.clampVmin));
        double           constexpr notDefTimeout       (Higher(VI100_DEF_TIMEOUT  ));
        VI_ACCURACY_MODE constexpr notDefAccuracyMode  (VI_ACCURACY_LOW            );
        VI_RAILS_MODE    constexpr notDefRailsMode     (VI_RAILS_BALANCED          );
        double           const     notDefRailsModeVmax (VI100_BALANCED_RAIL_VMAX   );
        double           const     notDefRailsModeVmin (VI100_BALANCED_RAIL_VMIN   );

        const RailsPower railsPower(notDefRailsModeVmax, notDefRailsModeVmin);
        bool dummyValid(true);
        const double clampImaxLimit(constmin(railsPower.GetClampImaxQ1(expNotDefForceIRange, gangFactor, dummyValid), railsPower.GetClampImaxQ2(expNotDefForceIRange, notDefForceV, gangFactor, dummyValid)));
        const double clampIminLimit(constmax(railsPower.GetClampIminQ4(expNotDefForceIRange, notDefForceV, gangFactor, dummyValid), railsPower.GetClampIminQ3(expNotDefForceIRange, gangFactor, dummyValid)));

        VERBOSE(VI.SetAccuracy  (pins, notDefAccuracyMode                                          ));
        VERBOSE(VI.SetTimeout   (      notDefTimeout                                               ));
        VERBOSE_CHECK(checkClose(      notDefTimeout,        VI.GetTimeout(),             PRECISION));

        VERBOSE(VI.ForceV          (pins, notDefForceV,    notDefForceVRange                 ));
        VERBOSE(VI.SetMeasureVRange(pins, notDefMeasVRange                                   )); // keep MVrange unchanged
        if (VI.GetClampImax(pins) <= clampImaxLimit && VI.GetClampImin(pins) >= clampIminLimit) {
            VERBOSE(VI.SetRailsV(pins, notDefRailVmax, notDefRailVmin, notDefRailsMode)); // set rails by rail mode
        }
        VERBOSE(VI.ForceI   (pins, notDefForceI,    notDefForceIRange)); // back to nondefault force type

        // This needs to be performed after the Miscellaneous API's otherwise the Waveform Glitch Protection feature will cause errors
        // to be reported for VI.SetRailsV(), VI.ForceI() and VI.ForceV() calls in the section above.
        if (waveform.Length() != 0) {
            // pins are already in FI mode and gated on in prior steps.
            double const& notDefWaveformRange     (expNotDefForceIRange);
            double const& notDefWaveformSampleRate(VI100_MIN_WAVEFORM_SAMPLE_RATE);
            VERBOSE(VI.DefineTriangleWaveform(waveform, pins, 8e-9, 24e-9, VI100_MAX_WAVEFORM_SAMPLE, VI_FORCE_I));
            VERBOSE(VI.SetWaveformLoopCount  (waveform, Higher(VI100_DEF_WAVEFORM_LOOP_COUNT)));
            VERBOSE(VI.SetWaveformRange      (waveform, notDefWaveformRange));
            VERBOSE(VI.SetWaveformSampleRate (waveform, notDefWaveformSampleRate));
            VERBOSE(VI.LoadWaveform          (waveform));
            VERBOSE(VI.SelectWaveform        (waveform, pins));
            VERBOSE(VI.PrepareWaveform       ());
            VERBOSE(VI.StartWaveform         (pins));
        }
    }

    void SetNonDefaultsByAPIs(const PinTestFixture& pinTestFixture, const StringS& notDefSyncRef, const StringS& waveform)
    {
        IMPORT_UT_CONTEXT();
        using namespace SEG1::VIC;

        PinML const& pins (pinTestFixture.pinGroup           );
        PinML const& pinsA(pinTestFixture.pinGroup.GetPortA());
        PinML const& pinsB(pinTestFixture.pinGroup.GetPortB());
        DefaultVector const& defVector(pinTestFixture.defaultVector);
        LimitVector const& limitVector(pinTestFixture.limitVector);
        int   const& gangFactor(pinTestFixture.gangFactor);

        // This helper is focused on getting the properties and certain registers to their default state without
        // major concern for the correct HW ordering of the operations and without concern for successful active settling of the channel output.
        // The HUT execution is not guaranteed to be DUT SAFE!
        // The order of the API's should not violate instrument rules that protect the instrument from damage. Otherwise, they are ordered by area of functionality.
#ifdef ACTIVE_SETTLE_CONTROL_ENABLED
        // This helper will disable active settling during its execution and then restore the active settling setup to its prior state at the conclusion of its execution.
        ActiveSettleControlRestore activeSettleControlRestore(pins,0);
#endif

#if 0 // FIXME: deferred until Ganging sprint
        // Ganging Configuration
        // double constexpr notDefConfigV(Lower(VI100_DEF_FORCE_VRANGE      ));
        // double const     notDefConfigI(Lower(defVector.forceIRange));
        // This is no-op
        // VERBOSE(VI.SetConfig    (pins, notDefConfigV, notDefConfigI                 ));
        // VERBOSE_CHECK(checkClose(pins, notDefConfigI, VI.GetConfigI(pins), PRECISION));
        // VERBOSE_CHECK(checkClose(pins, notDefConfigV, VI.GetConfigV(pins), PRECISION));
#endif
        // To prevent hot switching, get Irange, Iclamps to 500nA and Vclamps to 1.0V firstly before connection
        VERBOSE(VI.SetClampsV(pins, 1.0, -1.0));
        VERBOSE(VI.SetClampsI(pins, 500e-9, -500e-9));
        VERBOSE(VI.ForceI(pins, 0, 500e-9));
        VERBOSE(VI.ForceV(pins, 0));

        // Connection
        VI_CONNECT_PATH constexpr notDefConnectPath  (VI_TO_DUT      );
        VI_CONNECT_MODE constexpr notDefConnectMode  (VI_MODE_REMOTE );
        VI_CONNECT_MODE constexpr notDefConnectDZMode(VI_MODE_REMOTE );
        VI_GATE_STATE   constexpr notDefGateState    (VI_GATE_ON     );
        VI_SWITCH_MODE  constexpr notDefSwitchMode   (VI_SWITCH_HOT  );
#if 0   // FIXME: test trigger delay API's with sprint 25
        // Trigger
        double constexpr notDefMeasureTriggerDelay(Higher(VI100_DEF_MEASURE_TRIGGER_DELAY));
        VERBOSE(VI.SetMeasureTriggerDelay(pins, notDefMeasureTriggerDelay                ));
#endif
        VERBOSE(VI.ConnectMeasureTrigger(pins, TEST_NON_DEFAULT_TRIGGER_TYPE, notDefSyncRef));
        VERBOSE(VI.ConnectSourceTrigger (pins, TEST_NON_DEFAULT_TRIGGER_TYPE, notDefSyncRef));
        VERBOSE(VI.Connect      (pinsA, notDefConnectPath,  notDefConnectMode));
        VERBOSE(VI.ConnectDZ    (pinsB, notDefConnectDZMode                  ));
        VERBOSE(VI.SetSwitchMode(pins , notDefSwitchMode                     ));
        VERBOSE(VI.Gate         (pins , notDefGateState                      ));

        // Clamp
        double const notDefForceIRange   (40e-6 * gangFactor                                          );
        double const expNotDefForceIRange(PromoteToHardwareFCMIRange(notDefForceIRange, gangFactor   ));
        double const notDefClampIMax     (constmin(limitVector.clampImaxMax, notDefForceIRange  * 0.1));
        double const notDefClampIMin     (constmax(limitVector.clampIminMin, -notDefForceIRange * 0.1));
        double const notDefClampVMax     (constmin(defVector.clampVmax, 1.0                          ));
        double const notDefClampVMin     (constmax(defVector.clampVmin, -1.0                         ));
        VERBOSE(VI.SetMeasureIRange(pins, notDefForceIRange               )); // so that clampsI won't exceed Irange
        VERBOSE(VI.SetClampsI      (pins, notDefClampIMax, notDefClampIMin));
        VERBOSE(VI.SetClampsV      (pins, notDefClampVMax, notDefClampVMin));

        // Ammeter and Load Compensation
        bool                 constexpr notDefAmmeterCompensationState(!VI100_DEF_AMMETERCOMPENSATION_STATE );
        double               constexpr notDefBandwidth               (VI100_DEF_BANDWIDTH * 2              );
        double               const     notDefCompensationVCload      (10.0e-6                              );
        VI_COMPENSATION_TYPE constexpr notDefCompensationType        (VI_COMP_MIN_SETTLING_TIME           );
        VERBOSE(VI.SetAmmeterCompensation(pins, notDefAmmeterCompensationState                           ));
        VERBOSE(VI.SetBandwidth          (pins, notDefBandwidth                                          ));
        VERBOSE(VI.SetBandwidthV         (pins, notDefCompensationType,         notDefCompensationVCload ));

#if TEST_TRANSIENT // FIXME: Theses were deferred until Transient sprint
        // Transient Detect
        bool                constexpr notDefTransientEnable   (!VI100_DEF_TRANSIENT_ENABLE           );
        double              constexpr notDefTransientHighLimit(Lower (VI100_DEF_TRANSIENT_HIGH_LIMIT));
        double              constexpr notDefTransientLowLimit (Higher(VI100_DEF_TRANSIENT_LOW_LIMIT ));
        VI_TRANSIENT_STATUS constexpr notDefTransientMode     (VI_TRANSIENT_TRIP_BOTH               );
        VI_MEASURE_TYPE     constexpr notDefTransientType     (VI_MEASURE_I                         );
        if (notDefTransientEnable)
            VERBOSE(VI.EnableTransientDetect(pins));
        else
            VERBOSE(VI.DisableTransientDetect(pins));
        VERBOSE(VI.SetTransientLimits(pins, notDefTransientType,      notDefTransientMode,            notDefTransientHighLimit, notDefTransientLowLimit));
#endif
        // Force
        double        const     notDefForceI     (FI_REF_SET_VAL_LSB_arr[2] * gangFactor         ); // very small current
        double        constexpr notDefForceV     (FV_REF_SET_VAL_LSB_arr[1]                      );
        double        constexpr notDefForceVRange(Higher(Higher(VI100_DEF_FORCE_VRANGE))         );
        double        const     expForceVRange   (PromoteToHardwareForceVRange(notDefForceVRange));
        VI_FORCE_TYPE constexpr notDefForceType  (VI_FORCE_I                                     );
        VERBOSE(VI.SetClampsV      (pins, VI100_MIN_CLAMPV_MAX, VI100_MAX_CLAMPV_MIN)); // in VM mode or VI_GATE_OFF_HIZ the MVrange will depend on the force value, if ForceV < ClampVMax will report error
        VERBOSE(VI.ForceV          (pins, notDefForceV, notDefForceVRange           ));
        VERBOSE(VI.SetMeasureVRange(pins, VI100_DEF_MEASURE_VRANGE                  )); // still use default MVrange here
        VERBOSE(VI.ForceI          (pins, notDefForceI, notDefForceIRange           ));

        // Measurement
        PinML measPins;
        PinML refPins;
        PinTestFixture::GetMostMeasureVdiffPins(pins, pinTestFixture.gangFactor, 1, 7, measPins, refPins); //FIXME: should solve it for multi-ganging
        double          const     notDefInvalidMeasValue(888.77e-3                          );
        double          constexpr notDefMeasDelay       (Higher(1e-06                      ));
        double          constexpr notDefMeasVRange      (VI100_DEF_MEASURE_VRANGE / 4       );  // Needs to be a promoted value so check will pass.
        unsigned        constexpr notDefMeasSamples     (Higher(VI100_DEF_MEASURE_SAMPLES  ));
        unsigned        constexpr notDefSamplesAvgCount (Higher(VI100_DEF_SAMPLES_AVG_COUNT));
        MEASURE_METHOD  constexpr notDefMeasMethod      (MEASURE_SERIAL                     );
        VI_MEASURE_MODE constexpr notDefMeasMode        (VI_MEASURE_SAMPLES                 );
        VI_MEASURE_TYPE constexpr notDefMeasType        (VI_MEASURE_I                       );
        VI_MEASURE_TYPE constexpr notDefMeasDiffType    (VI_MEASURE_VDIFF                   );
        VERBOSE(VI.SetInvalidMeasureValue(pins, notDefInvalidMeasValue                         ));
        VERBOSE(VI.SetMeasureDelay       (pins, notDefMeasDelay                                ));
        VERBOSE(VI.SetMeasureVRange      (pins, notDefMeasVRange                               ));
        VERBOSE(VI.SetMeasureMethod      (      notDefMeasMethod                               ));
        VERBOSE(VI.ClearMeasurements     (pins                                                 ));
        VERBOSE(VI.SetMeasureSamples     (pins, notDefMeasSamples                              ));
        VERBOSE(VI.SetSamplesAverageCount(pins, notDefSamplesAvgCount                          ));
        VERBOSE(VI.StartMeasureDiff      (measPins, refPins, notDefMeasDiffType, notDefMeasMode));
        VERBOSE(VI.ClearMeasurements     (measPins                                             ));
        VERBOSE(VI.StartMeasure          (pins, notDefMeasType,         notDefMeasMode         ));
        VERBOSE_CHECK(checkEqual         (      notDefMeasMethod,       VI.GetMeasureMethod()  ));

        // Miscellaneous
        bool             constexpr notDefAutoRailsState(!VI100_DEF_AUTO_RAILS_STATE);
        double           const     notDefRailVmax      (Higher(defVector.clampVmax));
        double           const     notDefRailVmin      (Lower (defVector.clampVmin));
        double           constexpr notDefTimeout       (Higher(VI100_DEF_TIMEOUT  ));
        VI_ACCURACY_MODE constexpr notDefAccuracyMode  (VI_ACCURACY_LOW            );
        VI_RAILS_MODE    constexpr notDefRailsMode     (VI_RAILS_BALANCED          );
        double           const     notDefRailsModeVmax (VI100_BALANCED_RAIL_VMAX   );
        double           const     notDefRailsModeVmin (VI100_BALANCED_RAIL_VMIN   );

        const RailsPower railsPower(notDefRailsModeVmax, notDefRailsModeVmin);
        bool dummyValid(true);
        const double clampImaxLimit(constmin(railsPower.GetClampImaxQ1(expNotDefForceIRange, gangFactor, dummyValid), railsPower.GetClampImaxQ2(expNotDefForceIRange, notDefForceV, gangFactor, dummyValid)));
        const double clampIminLimit(constmax(railsPower.GetClampIminQ4(expNotDefForceIRange, notDefForceV, gangFactor, dummyValid), railsPower.GetClampIminQ3(expNotDefForceIRange, gangFactor, dummyValid)));

        VERBOSE(VI.SetAccuracy  (pins, notDefAccuracyMode                                          ));
        VERBOSE(VI.SetTimeout   (      notDefTimeout                                               ));
        VERBOSE_CHECK(checkClose(      notDefTimeout,        VI.GetTimeout(),             PRECISION));

        VERBOSE(VI.ForceV          (pins, notDefForceV,    notDefForceVRange                 ));
        VERBOSE(VI.SetMeasureVRange(pins, notDefMeasVRange                                   )); // keep MVrange unchanged
        if (VI.GetClampImax(pins) <= clampImaxLimit && VI.GetClampImin(pins) >= clampIminLimit) {
            VERBOSE(VI.SetRailsV(pins, notDefRailVmax, notDefRailVmin, notDefRailsMode)); // set rails by rail mode
        }
        VERBOSE(VI.ForceI   (pins, notDefForceI,    notDefForceIRange)); // back to nondefault force type

        // This needs to be performed after the Miscellaneous API's otherwise the Waveform Glitch Protection feature will cause errors
        // to be reported for VI.SetRailsV(), VI.ForceI() and VI.ForceV() calls in the section above.
        if (waveform.Length() != 0) {
            // pins are already in FI mode and gated on in prior steps.
            double const& notDefWaveformRange     (expNotDefForceIRange);
            double const& notDefWaveformSampleRate(VI100_MIN_WAVEFORM_SAMPLE_RATE);
            VERBOSE(VI.DefineTriangleWaveform(waveform, pins, 8e-9, 24e-9, VI100_MAX_WAVEFORM_SAMPLE, VI_FORCE_I));
            VERBOSE(VI.SetWaveformLoopCount  (waveform, Higher(VI100_DEF_WAVEFORM_LOOP_COUNT)));
            VERBOSE(VI.SetWaveformRange      (waveform, notDefWaveformRange));
            VERBOSE(VI.SetWaveformSampleRate (waveform, notDefWaveformSampleRate));
            VERBOSE(VI.LoadWaveform          (waveform));
            VERBOSE(VI.SelectWaveform        (waveform, pins));
            VERBOSE(VI.PrepareWaveform       ());
            VERBOSE(VI.StartWaveform         (pins));
        }
    }

    void CheckDefaultRegisters(const PinML& pins, const bool isCheckMeasureDiff, const StringS& waveform)
    {
        IMPORT_UT_CONTEXT();

        using namespace SEG1::VIC;

        std::list<DefaultRegList> regDefValLists = getRegDefValLists(isCheckMeasureDiff, waveform.Length()!=0 ? false : true);
        for (DefaultRegList defRegList : regDefValLists) {
            VERBOSE_CHECK(checkRegister(pins, defRegList.regName, defRegList.regNo, defRegList.regFieldTest));
        }

        if (!isSimMode) {
            std::list<DefaultRegList> fwUpdateOnlyRegDefValLists = getFwUpdateOnlyRegDefValLists();
            for (DefaultRegList defRegList : fwUpdateOnlyRegDefValLists) {
                VERBOSE_CHECK(checkRegister(pins, defRegList.regName, defRegList.regNo, defRegList.regFieldTest));
            }

            // NOTE: Clamp alarm may occur because the slave pins were not connected with resistor, will just check the master pins
            utl_IPinML pinsAB(UTL_GetInternalPinML(pins));
            Core::Register& reg(TesterBusIf().getThreadInfo().getHWContext().getRegister());
            int cnt(0);
            for (Core::SegmentRsrcIter segIter(pinsAB.GetFilteredTesterBusResource()); !segIter.atEnd(); ++segIter) {
                const int slotId(segIter.getSlotId());
                reg.setResource(segIter.getFirstResourceItem());
                const uint32_t vclAlm = reg.read(VIC_VCL_ALM);
                // dprintf("@@VIC_VCL_ALM: 0x%08x\n", vclAlm);
                
                utl_IPinML segPins(pinsAB);
                segPins.FilterToTesterBusRsrc(*segIter);
                uint32_t vclAlmMask(0);
                for (utl_IPinMLIter pinIter = segPins.Begin(); !pinIter.End(); ++pinIter) {
                    const utl_PinSRec& pinSRec = *pinIter;
                    const int pinIdx = pinSRec.GetPinIndex();
                    const int channel = pinSRec.GetBoardChannel();
                    const int chId0BaseRelSeg = channel % MAX_CHANNELS_PER_SEGMENT; // channel id relative to segment
                    vclAlmMask |= (1 << chId0BaseRelSeg << VIC_VCL_ALM_HIGH_OFFSET) | (1 << chId0BaseRelSeg << VIC_VCL_ALM_LOW_OFFSET);
                }
                cnt++;

                bool pass((vclAlm & vclAlmMask) == 0);

                if (!pass) {
                    dprintf("Check register:\n");
                    dprintf("%6s %10s %10s %10s %5s\n",      "slot",  "segment", "channelBits", "VIC_VCL_ALM", "P/F");
                    dprintf("%6s %10s %10s %10s %5s\n",      "----", "--------", "-----------", "-----------", "---");
                    dprintf("%6d %10d 0x%08x 0x%08x %5s\n",  slotId,        cnt,    vclAlmMask,        vclAlm, "*F*");
                    
                    VERBOSE_CHECK(pass);
                }
            }
        }
    }

    void CheckDefaultRegisters(const PinTestFixture& pinTestFixture, const bool isCheckMeasureDiff, const StringS& waveform)
    {
        IMPORT_UT_CONTEXT();

        PinML const& pins (pinTestFixture.pinGroup           );

        std::list<DefaultRegList> regDefValLists = getRegDefValLists(pinTestFixture, isCheckMeasureDiff, waveform.Length()!=0 ? false : true);
        for (DefaultRegList defRegList : regDefValLists) {
            VERBOSE_CHECK(checkRegister(pins, defRegList.regName, defRegList.regNo, defRegList.regFieldTest));
        }

        if (!isSimMode) {
            std::list<DefaultRegList> fwUpdateOnlyRegDefValLists = getFwUpdateOnlyRegDefValLists(pinTestFixture);
            for (DefaultRegList defRegList : fwUpdateOnlyRegDefValLists) {
                VERBOSE_CHECK(checkRegister(pins, defRegList.regName, defRegList.regNo, defRegList.regFieldTest));
            }
        }
    }

    void CheckNonDefaultRegisters(const PinML& pins, const StringS& waveform)
    {
        IMPORT_UT_CONTEXT();

        const bool isCheckMeasureDiff(false); // MVD_SAMPLE_INT_VAL, MVD_ADC_CSR_MVD1_ADC_ACT, and MVD_ADC_CSR_MVD2_ADC_ACT are fixed
        std::list<DefaultRegList> regDefValLists = getRegDefValLists(isCheckMeasureDiff, waveform.Length()!=0 ? true : false);

        for (DefaultRegList defRegList : regDefValLists) {
            VERBOSE_CHECK(checkRegisterNotEqual(pins, defRegList.regName, defRegList.regNo, defRegList.regFieldTest));
        }
    }

    void CheckNonDefaultRegisters(const PinTestFixture& pinTestFixture, const StringS& waveform)
    {
        IMPORT_UT_CONTEXT();

        PinML const& pins (pinTestFixture.pinGroup);

        const bool isCheckMeasureDiff(false); // MVD_SAMPLE_INT_VAL, MVD_ADC_CSR_MVD1_ADC_ACT, and MVD_ADC_CSR_MVD2_ADC_ACT are fixed
        std::list<DefaultRegList> regDefValLists = getRegDefValLists(pinTestFixture, isCheckMeasureDiff, waveform.Length()!=0 ? true : false);

        for (DefaultRegList defRegList : regDefValLists) {
            VERBOSE_CHECK(checkRegisterNotEqual(pins, defRegList.regName, defRegList.regNo, defRegList.regFieldTest));
        }
    }

    // Check if this is belong to a -02 board
    inline bool IsO2Variant(const Core::ResourceItem& rsrcItem) {
        const auto& boardId = rsrcItem.getInstrInfo().getInstr().getId();
        const std::string& partNum = boardId.partNum();
        const int variationId = std::stoul (boardId.variationId(), nullptr, 0);
        if (partNum == PHX_VI100::UTL_INSTRUMENT_PARTNUM_VI100_16 && variationId == PHX_VI100::MINIMUM_NEW_VI100_16_VARIATION_ID)
            return true;
        if (partNum == PHX_VI100::UTL_INSTRUMENT_PARTNUM_VI100_32 && variationId == PHX_VI100::MINIMUM_NEW_VI100_32_VARIATION_ID)
            return true;
        return false;
    }

    UTL_WAVEFORM_MANAGER* viWfMgr(UTL_WAVEFORM_MANAGER::GetVIInstance());
    class WaveformStruct {
    public:
        WaveformStruct(const VIWaveformTypeS type, const StringS &name, const VIForceTypeS forceType, const double init_forceVal, double minLevel, double maxLevel, double range, unsigned samples, const unsigned loopCount, double sampleRate)
            : type(type), name(name), forceType(forceType), init_forceVal(init_forceVal), minLevel(minLevel), maxLevel(maxLevel), range(range), samples(samples), loopCount(loopCount), sampleRate(sampleRate)
        {
        }

        ~WaveformStruct() {}

        virtual void define(const PinML &pins) = 0;
        virtual FloatM1D getWfM1Data() = 0;
        virtual const unsigned getWfSelectStart() { return 0; }
        virtual const unsigned getWfSelectCount() { return 0; }
        virtual const double getWfAvgVal() { return 0; }

        void setup() {
            VERBOSE(VI.SetWaveformRange(name, range));
            VERBOSE(VI.SetWaveformSampleRate(name, sampleRate));
            VERBOSE(VI.SetWaveformLoopCount(name, loopCount));
        }

        void setRange() { VERBOSE(VI.SetWaveformRange(name, range)); }
        void setSampleRate() { VERBOSE(VI.SetWaveformSampleRate(name, sampleRate)); }
        void setLoopCount() { VERBOSE(VI.SetWaveformLoopCount(name, loopCount)); }

        virtual void load() { VERBOSE(VI.LoadWaveform(name)); }
        virtual void select() { VERBOSE(VI.SelectWaveform(name, testPins)); }
        virtual void prepare() { VERBOSE(VI.PrepareWaveform()); }
        virtual void start() { VERBOSE(VI.StartWaveform(testPins)); }
        virtual void stop() { VERBOSE(VI.StopWaveform(testPins)); }
        virtual void deletewf() { VERBOSE(VI.DeleteWaveform(name)); }

        virtual void checkCache() {
            IMPORT_UT_CONTEXT();
            VERBOSE_CHECK(checkEqual(testPins, samples, VI.GetWaveformSamples(name)));
            VERBOSE(CHECK_EQUAL(type, VI.GetWaveformType(name)));
            VERBOSE(CHECK_EQUAL(forceType, VI.GetWaveformForceType(name)));
            if (VI.GetWaveformRange(name, testPins) != UTL_VOID)
                VERBOSE_CHECK(checkClose(testPins, FloatM1D(testPins.GetNumPins(), range), VI.GetWaveformRange(name, testPins), PRECISION));
            if (VI.GetWaveformLoopCount(name) != UTL_VOID)
                VERBOSE_CHECK(checkEqual(testPins, loopCount, VI.GetWaveformLoopCount(name)));
            if (VI.GetWaveformSampleRate(name, testPins) != UTL_VOID)
                VERBOSE_CHECK(checkClose(testPins, (sampleRate == 0 ? VI100_DEF_WAVEFORM_SAMPLE_RATE : sampleRate), VI.GetWaveformSampleRate(name, testPins), PRECISION));
        }

        virtual void checkRegistersAfterPrepare() {
            using namespace SEG1::VIC;
            IMPORT_UT_CONTEXT();
            uint32_t awgNumLoops(loopCount);
            uint32_t awgTrgTimer(loopCount == 0 ? 0 : 1);
            if (loopCount != 0) VERBOSE_CHECK(checkRegister(testPins, AWG_NUM_LOOPS_REG_NAME, AWG_NUM_LOOPS, {{AWG_NUM_LOOPS_LOOPS, AWG_NUM_LOOPS_LOOPS_OFFSET, awgNumLoops}}));
            VERBOSE_CHECK(checkRegister(testPins, AWG_CSR_REG_NAME,        AWG_CSR,        {{AWG_CSR_NUM_LOOPS_EN, AWG_CSR_NUM_LOOPS_EN_OFFSET, awgTrgTimer},
                                                                                        {AWG_CSR_TR_SRC,       AWG_CSR_TR_SRC_OFFSET,        0}, // 0:cpu trigger
                                                                                        {AWG_CSR_TYPE,         AWG_CSR_TYPE_OFFSET,          getAwgCsrTypeRegVal()}}));
            VERBOSE_CHECK(checkRegister(testPins, AWG_TRG_TIMER_REG_NAME,  AWG_TRG_TIMER,  {{AWG_TRG_TIMER_VAL,      AWG_TRG_TIMER_VAL_OFFSET,     LTXC::VI100_SUP_LIB::Waveform::GetWfAwgTrgTimer(sampleRate)}}));
        }

        virtual void checkAverageResult(const FloatM2D& resultM2D, double lsb, double Meas_Precision) {
            IMPORT_UT_CONTEXT();

            const unsigned numTestPins(testPins.GetNumPins());
            const unsigned measSamples(resultM2D.GetSize(1));
            FloatM1D resultM1D(numTestPins);
            const double expected = getWfAvgVal();
            double tolerance;
            if (forceType == VI_FORCE_I && lsb <= 192.623263726e-12)
                tolerance = (fabs(expected * Meas_Precision) < fabs(100 * lsb)) ? (range *  Meas_Precision) : (expected * Meas_Precision);
            else
                tolerance = (fabs(expected * Meas_Precision) < fabs(10 * lsb)) ? (range *  Meas_Precision) : (expected * Meas_Precision);

            const SITE activeSite(ActiveSites.Begin().GetValue());
            for (int pIdx = 0; pIdx < numTestPins; pIdx++) {
                double average = 0;
                for (int i = 0; i < measSamples; i++) {
                    average += resultM2D[pIdx][i][activeSite];
                }
                average /= measSamples;
                resultM1D.SetValue(pIdx, average);
            }
            VERBOSE_CHECK_CLOSE(testPins, expected, resultM1D, tolerance);
        }

        virtual void debug(const PinML &pins) {
            std::stringstream ss;
            ss.str(""); ss.clear();
            ss << "Pins " << pins <<
                " WfType " << type <<
                " ForceType " << forceType <<
                " ForceValue " << init_forceVal <<
                " ForceRange " << range <<
                " WfMinValue " << minLevel <<
                " WfMaxValue " << maxLevel <<
                " WfSamples " << samples <<
                " WfSampleRate " << sampleRate <<
                " WfLoopCount " << loopCount;
            subTestHeader(ss.str());
        }

        const StringS& getName() { return name; }
        const double getWFRange() { return range; }
        const double getWFMinLevel() { return minLevel; }
        const double getWFMaxLevel() { return maxLevel; }
        const VIForceTypeS getWFforceType() { return forceType; }
        const double getInitValue() { return init_forceVal; }
        const unsigned getSamples() const { return samples; }
        const double getSampleRate() const { return sampleRate; }
        const unsigned getLoopCount() const { return loopCount; }
        const VIWaveformTypeS getWFType() { return type; }

        virtual void setGangFactor(int factor) {
            if (forceType == VI_FORCE_I && gangFactor != factor)
                gangFactor = factor;
        }

    protected:
        const VIWaveformTypeS type;
        const StringS name;
        const VIForceTypeS forceType;
        double init_forceVal;
        double minLevel;
        double maxLevel;
        double range;
        unsigned samples;
        const unsigned loopCount;
        double sampleRate;
        PinML testPins;
        int gangFactor;

        unsigned getAwgCsrTypeRegVal() {
            switch(type) {
                case VI_WAVEFORM_RAMP:
                    return 0; // 00
                case VI_WAVEFORM_SINE:
                case VI_WAVEFORM_ARBITRARY:
                    return 2; // 10
                case VI_WAVEFORM_TRIANGLE:
                    return 3; // 11
                default:
                    return 0;
            }
        }
    };

    class ArbitraryWaveform : public WaveformStruct {
    public:
        struct WFData {
            WFData(FloatM1D &valM1D, double min, double max, unsigned size) : valM1D(valM1D), min(min), max(max), size(size), isScalar(false) {}
            WFData(FloatS1D &valS1D, double min, double max, unsigned size) : valS1D(valS1D), min(min), max(max), size(size), isScalar(true) {}

            FloatM1D valM1D;
            FloatS1D valS1D;
            double min;
            double max;
            unsigned size;
            bool isScalar;
        };

        ArbitraryWaveform(const StringS &name, const VIForceTypeS forceType, const double init_forceVal, const WFData &data, double range, const unsigned loopCount, double sampleRate, unsigned selectOffset = 0, unsigned selectCount = 0)
            : WaveformStruct(VI_WAVEFORM_ARBITRARY, name, forceType, init_forceVal, 0, 0, range, 0, loopCount, sampleRate), data(data), selectOffset(selectOffset), selectCount(selectCount)
        {
            samples = data.size;
            minLevel = data.min;
            maxLevel = data.max;
            gangFactor = 1;
        }

        ~ArbitraryWaveform() {}

        void define(const PinML &pins) override {
            testPins = pins;
            VERBOSE(VI.DefineWaveform(name, pins, forceType));
        }

        void load() override {
            if (data.isScalar)
                VERBOSE(VI.LoadWaveform(name, data.valS1D));
            else
                VERBOSE(VI.LoadWaveform(name, data.valM1D));
        }

        void select() override {
            if (selectOffset == 0 && selectCount == 0)
                VERBOSE(VI.SelectWaveform(name, testPins));
            else
                VERBOSE(VI.SelectWaveform(name, testPins, selectOffset, selectCount));
        }

        FloatM1D getWfM1Data() override {
            if (data.isScalar)
                return FloatM1D(data.valS1D);
            else
                return data.valM1D;
        }
        const unsigned getWfSelectStart() override { return selectOffset; }
        const unsigned getWfSelectCount() override { return selectCount; }

        const double getWfAvgVal() override {
            const unsigned wfDataCount = (selectCount == 0) ? samples : selectCount;
            double avgVal(0.0);
            for (int i = 0; i < wfDataCount; ++i) {
                avgVal += data.valS1D[selectOffset+i];
            }
            return avgVal / wfDataCount;
        }

        const FloatM getWfAvgValM() {
            const unsigned wfDataCount = (selectCount == 0) ? samples : selectCount;
            FloatM avgVal(0.0);
            for (int i = 0; i < wfDataCount; ++i) {
                avgVal += data.valM1D[selectOffset+i];
            }
            return avgVal / wfDataCount;
        }

        void setGangFactor(int factor) override {
            if (forceType == VI_FORCE_I && gangFactor != factor) {
                // back to gangX1 values
                init_forceVal /= gangFactor;
                range         /= gangFactor;
                minLevel      /= gangFactor;
                maxLevel      /= gangFactor;
                if (data.isScalar)
                    data.valS1D   /= gangFactor;
                else
                    data.valM1D   /= gangFactor;
                // go to new gangFactor values
                init_forceVal *= factor;
                range         *= factor;
                minLevel      *= factor;
                maxLevel      *= factor;
                if (data.isScalar)
                    data.valS1D   *= factor;
                else
                    data.valM1D   *= factor;
                gangFactor = factor;
            }
        }

    private:
        WFData data;
        unsigned selectOffset;
        unsigned selectCount;
    };

    class SineWaveform : public WaveformStruct {
    public:
        SineWaveform(const StringS &name, const VIForceTypeS forceType, const double init_forceVal, const FloatM amplitude, const double offset, const double frequency, const double phase, unsigned samples, const unsigned loopCount, double range)
            : WaveformStruct(VI_WAVEFORM_SINE, name, forceType, init_forceVal, 0, 0, range, samples, loopCount, 0), amplitude(amplitude), offset(offset), frequency(frequency), phase(phase)
        {
            const FloatM posLevel = offset + amplitude;
            const FloatM negLevel = offset - amplitude;
            sampleRate = frequency * samples;
            const SITE activeSite(ActiveSites.Begin().GetValue());
            minLevel = std::min(double(posLevel[activeSite]), double(negLevel[activeSite]));
            maxLevel = std::max(double(posLevel[activeSite]), double(negLevel[activeSite]));
            const Sites savedSites(ActiveSites);
            for (SiteIter site_iter = savedSites.Begin(); !site_iter.End(); ++site_iter) {
                SITE site(site_iter.GetValue());
                minLevel = std::min({minLevel, double(posLevel[site]), double(negLevel[site])});
                maxLevel = std::max({maxLevel, double(posLevel[site]), double(negLevel[site])});
            }
            gangFactor = 1;
        }

        ~SineWaveform() {}

        void define(const PinML &pins) override {
            testPins = pins;
            VERBOSE(VI.DefineSineWaveform(name, pins, amplitude, offset, frequency, phase, samples, forceType));
        }

        void load() override {
            VERBOSE(VI.LoadWaveform(name));
        }

        FloatM1D getWfM1Data() override { return dynamic_cast<UTL_DSP_WAVEFORM*>(viWfMgr->FindWaveform(name))->GenerateData(); }

        void debug(const PinML &pins) override {
            WaveformStruct::debug(pins);
            std::stringstream ss;
            ss.str(""); ss.clear();
            ss << "amplitude " << amplitude <<
                " offset " << offset <<
                " frequency " << frequency <<
                " phase " << phase;
            subTestHeader(ss.str());
        }

        const double getWfAvgVal() override {
            return offset;
        }

        void checkAverageResult(const FloatM2D& resultM2D, double lsb, double Meas_Precision) override {
            IMPORT_UT_CONTEXT();

            const unsigned numTestPins(testPins.GetNumPins());
            const unsigned measSamples(resultM2D.GetSize(1));
            const IntS numHarms = 5;
            FloatM2D dataM2D(numTestPins, measSamples - 1);
            FloatM1D resultM1D(numTestPins);
            FloatM1D expToleranceM1D(numTestPins);

            if (amplitude.GetDataConfig() == SV_SCALAR_S) {
                const double amplitudeS(amplitude.GetScalarValue());
                const double amplTolerance(amplitudeS * Meas_Precision);
                expToleranceM1D = (amplTolerance == 0) ? 1e-2 : amplTolerance; // 25%
            }
            else {
                const Sites savedSites(ActiveSites);
                for (SiteIter site_iter = savedSites.Begin(); !site_iter.End(); ++site_iter) {
                    SITE site(site_iter.GetValue());
                    const double amplitudeS = double(amplitude[site]);
                    const double amplTolerance(amplitudeS * Meas_Precision);
                    expToleranceM1D[site] = (amplTolerance == 0) ? 1e-2 : amplTolerance; // 25%
                }
            }

            for (int pIdx = 0; pIdx < numTestPins; pIdx++) {
                FloatM1D data = resultM2D[pIdx].Slice(2, measSamples - 1); // eliminate the pre force value
                FloatM1D resultfft = MATH.DFTHarmonics(data, frequency, sampleRate, numHarms);
                FloatM snr(CONV.MagRatioTodB(resultfft[0] / resultfft[1]));
                dataM2D.SetValue(pIdx, resultM2D[pIdx].Slice(1, measSamples - 1)); // eliminate the pre force value

                if (verboseLevel() >= 4 && snr < 50.0) {
                    std::cout << "fft results: pin " << testPins.GetName()
                            << "\n  DC       = " << resultfft[2]
                            << "\n  RMS      = " << resultfft[0]
                            << "\n  noise    = " << resultfft[1]
                            << "\n  SNR (dB) = " << snr;
                    for (int idx = 1; idx <= numHarms; ++idx)
                        cout << "\n  Harm" << idx << " = " << resultfft[idx * 3];
                    cout << std::endl;
                    // dump(pins[idx], data);
                    // dump(pins[idx], getWfM1Data());
                }

                resultM1D.SetValue(pIdx, resultfft[0]);
            }

            VERBOSE_CHECK_CLOSE(testPins, FloatM1D(numTestPins, amplitude), resultM1D, expToleranceM1D); // 25%
        }

        void setGangFactor(int factor) override {
            if (forceType == VI_FORCE_I && gangFactor != factor) {
                // back to gangX1 values and set to new gangFactor values
                init_forceVal = (init_forceVal / gangFactor) * factor;
                range         = (range         / gangFactor) * factor;
                minLevel      = (minLevel      / gangFactor) * factor;
                maxLevel      = (maxLevel      / gangFactor) * factor;
                amplitude     = (amplitude     / gangFactor) * factor;
                offset        = (offset        / gangFactor) * factor;
                gangFactor = factor;
            }
        }

    private:
        FloatM amplitude;
        double offset;
        double frequency;
        double phase;
    };
} // namespace VI100_VI_UT
