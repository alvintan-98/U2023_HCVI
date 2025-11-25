#pragma once
/*************************************************************************\
* (c) Copyright 2025-2025, Cohu Inc.                                      *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in writing *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.  All Rights Reserved.               *
\*************************************************************************/

#include "unit_test/UnitTestDebug.h"
#include "XDB/Phoenix/derived/registers/PHX_HCVI.h"
#include "config/phx_hcvi/HCVIGlobals.h"
#include "instrument_generic/generic/Instrument.h"
#include "testerbus/manager/InstrumentTable.h"
#include "vi/support/hcvi/config/hcviCalData.h"

namespace {
  /* verbose levels:
     0 - test names
     1 - subtest names + all of above
     4 - all calls + all of above
  */
using namespace LTXC::UT_DEBUG;
using namespace LTXC::PHX_HCVI::SEG1::HCVI;
}

namespace HCVI_VI_UT
{
  //----------------------------------------------------------------------------
  // Global pointers
  // Initialization of these pointers can occur here since this is a utso
  //----------------------------------------------------------------------------
  UTL_DRIVER_MANAGER *dvrMgr = UTL_DRIVER_MANAGER::GetDriverManager();

  //----------------------------------------------------------------------------
  // Global constants
  //----------------------------------------------------------------------------

  // Clamp
  //TODO: TBC inside spec and driver for the exact value
  double constexpr PRECISION(0.0);
  constexpr double EPSILON(1e-12);
  constexpr double HCVI_CURRENT_MIN(-30.0);
  constexpr double HCVI_CURRENT_MAX(30.0);
  constexpr double HCVI_VOLTAGE_MIN(-60.0);
  constexpr double HCVI_VOLTAGE_MAX(60.0);
  constexpr double HCVI_FVRANGE_DEF(2.5);
  constexpr double HCVI_IRANGE_DEF(5.0e-3);
  constexpr unsigned HCVI_FVRANGE_DEF_REG(1);
  constexpr unsigned HCVI_IRANGE_DEF_REG(3);
  constexpr double HCVI_MVRANGE_MIN(HCVI_VOLTAGE_MIN); // TODO: Check minimum voltage range value for the instrument
  constexpr double HCVI_MVRANGE_MAX(HCVI_VOLTAGE_MAX); // TODO: Check maximum voltage range value for the instrument
  constexpr double HCVI_MVRANGE_DEF(HCVI_VOLTAGE_MAX);
  constexpr double HCVI_CON_CURRENT_DEF(2.5);
  constexpr double HCVI_CON_CURRENT_MIN(-10.0);
  constexpr double HCVI_CON_CURRENT_MAX(10.0);

  // TODO
  constexpr double HCVI_FV_DEF(0.0);
  constexpr double HCVI_FI_DEF(0.0);
  constexpr double HCVI_CV_MIN_DEF(-25.0);
  constexpr double HCVI_CV_MIN_MAX(0.0);
  constexpr double HCVI_CV_MAX_DEF(25.0);
  constexpr double HCVI_CV_MAX_MIN(0.0);
  constexpr double HCVI_CI_MIN_DEF(-HCVI_IRANGE_DEF);
  constexpr double HCVI_CI_MAX_DEF(HCVI_IRANGE_DEF);
  constexpr double HCVI_CV_LSB(62.53 / LTXC::PHX_HCVI::SEG1::HCVI::CH_CDAC_C_DATA);
  constexpr double HCVI_CI_LSB(5.693 / LTXC::PHX_HCVI::SEG1::HCVI::CH_CDAC_C_DATA);
  constexpr double HCVI_CI_COERCION_RATIO(1.0025);

  constexpr double HCVI_BANDWIDTH_MIN(5.0e3);
  constexpr double HCVI_BANDWIDTHV_MAX(160.0e3);
  constexpr double HCVI_BANDWIDTHI_MAX(640.0e3);
  constexpr double HCVI_BANDWIDTH_DEF(HCVI_BANDWIDTH_MIN);
  constexpr double HCVI_COMPENSATION_VCLOAD_DEF(0.0);

  // Misc Rails
  constexpr double HCVI_RAILSV_BAL_MIN(-25.0);
  constexpr double HCVI_RAILSV_BAL_MAX( 25.0);
  constexpr double HCVI_RAILSV_POS_MIN( -1.0);
  constexpr double HCVI_RAILSV_POS_MAX( 60.0);
  constexpr double HCVI_RAILSV_NEG_MIN(-60.0);
  constexpr double HCVI_RAILSV_NEG_MAX(  1.0);
  constexpr double HCVI_RAILSV_HC_MIN(-5.0);
  constexpr double HCVI_RAILSV_HC_MAX( 5.0);
  constexpr double HCVI_RAIL_VMIN_DEF(HCVI_RAILSV_BAL_MIN);
  constexpr double HCVI_RAIL_VMAX_DEF(HCVI_RAILSV_BAL_MAX);
  constexpr bool   HCVI_AUTO_RAILS_STATE_DEF(true);

  constexpr bool   HCVI_AMMETERCOMPENSATION_STATE_DEF(false);
  constexpr double HCVI_TIMEOUT_DEF(1.0);
  constexpr double HCVI_TIMEOUT_MIN(0.0);
  constexpr double HCVI_TIMEOUT_MAX(120.0);

  constexpr double VIC_RTC_TICK(500.0e-9);
  constexpr double DIG_STEP_LSB(10e-9);
  constexpr double HCVI_MEASURE_VRANGE_DEF          (HCVI_VOLTAGE_MAX);
  constexpr int    HCVI_MEASURE_SAMPLES_DEF         (1               );
  constexpr int    HCVI_MEASURE_SAMPLES_MIN         (1               );
  constexpr int    HCVI_MEASURE_SAMPLES_MAX         (262144          );
  constexpr int    HCVI_SAMPLES_AVG_COUNT_DEF       (1               );
  constexpr int    HCVI_SAMPLES_AVG_COUNT_MIN       (1               );
  constexpr int    HCVI_SAMPLES_AVG_COUNT_MAX       (4096            );
  constexpr double HCVI_MEASURE_DELAY_DEF           (VIC_RTC_TICK    );
  constexpr double HCVI_MEASURE_DELAY_MIN           (VIC_RTC_TICK    );
  constexpr double HCVI_MEASURE_DELAY_MAX           (VIC_RTC_TICK+(LTXC::PHX_HCVI::SEG1::HCVI::DIG_STEP_DLY * DIG_STEP_LSB));
  constexpr double HCVI_MEASURE_IRANGE_DEF          (HCVI_IRANGE_DEF );
  constexpr double HCVI_MEASURE_IRANGE_MAX          (HCVI_CURRENT_MAX);
  constexpr double HCVI_MEASURE_IRANGE_MIN          (HCVI_CURRENT_MIN);
  constexpr double HCVI_MEASURE_FILTER_FREQUENCY_DEF(1e6             );
  constexpr double HCVI_MEASURE_TRIGGER_DELAY_DEF   (0.0             );
  constexpr unsigned HCVI_MEASURE_SAMPLES_AVERAGE_COUNT_DEF(1);

  constexpr double   AWG_TRG_TIMER_VAL_MIN        (4e-6   ); // min wf sample period
  constexpr double   AWG_TRG_TIMER_VAL_LSB        (10e-9  ); // wf sample period step
  constexpr double   HCVI_WAVEFORM_RANGE_DEF      (HCVI_FVRANGE_DEF);
  constexpr unsigned HCVI_WF_SAMPLE_POINTS_MIN    (2      );  // Ramp need at least 2 points
  constexpr unsigned HCVI_WF_SAMPLE_POINTS_MAX    (1 + (AWG_NUM_POINTS_POINTS >> 1)); // 64K, not all bitfield values is usable
  constexpr unsigned HCVI_ARB_WAVEFORM_SAMPLE_MAX (4096   );
  constexpr unsigned HCVI_SINE_WAVEFORM_SAMPLES   (1024   );
  constexpr unsigned HCVI_SINE_WAVEFORM_INDEX_DEF (HCVI_SINE_WAVEFORM_SAMPLES - 1);
  constexpr double   HCVI_WAVEFORM_SAMPLE_RATE_MAX(1.0 / AWG_TRG_TIMER_VAL_MIN); // 250kHz
  constexpr double   HCVI_WF_SRATE_MIN            (1.0 / (AWG_TRG_TIMER_VAL_MIN + AWG_TRG_TIMER_VAL_LSB * LTXC::PHX_HCVI::SEG1::HCVI::AWG_TRG_TIMER_VAL));
  constexpr double   HCVI_WF_SRATE_MAX            (1.0 / AWG_TRG_TIMER_VAL_MIN);
  constexpr double   HCVI_WF_SRATE_DEF            (HCVI_WF_SRATE_MAX); // 250kHz
  constexpr unsigned HCVI_WAVEFORM_LOOP_COUNT_DEF (0      );
  constexpr unsigned HCVI_WAVEFORM_LOOP_COUNT_MIN (0      );
  constexpr unsigned HCVI_WAVEFORM_LOOP_COUNT_MAX (1 + (AWG_NUM_LOOPS_LOOPS >> 1));
  constexpr unsigned CH_FDAC_F_DATA_ZERO          (0x8000); // zero value for CH_FDAC_F_DATA register

  constexpr double DOUBLE_MAX = std::numeric_limits<double>::max();

  constexpr double LSB_FDAC_5UA  ( 1.126e-5 / CH_FDAC_F_DATA);
  constexpr double LSB_FDAC_50UA (11.26e-5  / CH_FDAC_F_DATA);
  constexpr double LSB_FDAC_500UA(11.273e-4 / CH_FDAC_F_DATA);
  constexpr double LSB_FDAC_5MA  ( 1.138e-2 / CH_FDAC_F_DATA);
  constexpr double LSB_FDAC_50MA ( 0.114 / CH_FDAC_F_DATA);
  constexpr double LSB_FDAC_500MA( 1.139 / CH_FDAC_F_DATA);
  constexpr double LSB_FDAC_5A   (11.386 / CH_FDAC_F_DATA);
  constexpr double LSB_FDAC_30A  (LSB_FDAC_5A * 6); // TODO: need review after 30A lsb available

  constexpr double LSB_FDAC_2P5V(2.56  * 2.0 / CH_FDAC_F_DATA);
  constexpr double LSB_FDAC_5V  (5.2   * 2.0 / CH_FDAC_F_DATA);
  constexpr double LSB_FDAC_10V (10.502 * 2.0 / CH_FDAC_F_DATA);
  constexpr double LSB_FDAC_25V (25.60  * 2.0 / CH_FDAC_F_DATA);
  constexpr double LSB_FDAC_60V (61.44  * 2.0 / CH_FDAC_F_DATA);

  constexpr double LSB_CDAC_5UA  (6.5283e-6 / CH_CDAC_C_DATA);
  constexpr double LSB_CDAC_50UA (65.284e-6 / CH_CDAC_C_DATA);
  constexpr double LSB_CDAC_500UA(652.89e-6 / CH_CDAC_C_DATA);
  constexpr double LSB_CDAC_5MA  (6.5348e-3 / CH_CDAC_C_DATA);
  constexpr double LSB_CDAC_50MA (65.936e-3 / CH_CDAC_C_DATA);
  constexpr double LSB_CDAC_500MA(659.36e-3 / CH_CDAC_C_DATA);
  constexpr double LSB_CDAC_5A   (6.5935744 / CH_CDAC_C_DATA);
  constexpr double LSB_CDAC_30A  (39.482481 / CH_CDAC_C_DATA);

  constexpr double LSB_CDAC_60V (77.115176 / CH_CDAC_C_DATA);

  const     VI_RAILS_MODE    HCVI_RAILS_MODE_DEF   (VI_RAILS_BALANCED );
  constexpr VI_ACCURACY_MODE HCVI_ACCURACY_MODE_DEF(VI_ACCURACY_HIGH  );
  constexpr VI_MEASURE_MODE  HCVI_MEASURE_MODE_DEF (VI_MEASURE_AVERAGE);
  constexpr VI_MEASURE_TYPE  HCVI_MEASURE_TYPE_DEF (VI_MEASURE_V      );

  // Register names
  constexpr char CH_FMODE_REG_NAME[]= "CH_FMODE";
  constexpr char CH_FDAC_REG_NAME[]= "CH_FDAC";
  constexpr char CH_CDAC_REG_NAME[]= "CH_CDAC";
  constexpr char CH_MMODE_REG_NAME[]= "CH_MMODE";
  constexpr char CH_MSMPL_REG_NAME[]= "CH_MSMPL";
  constexpr char CH_MDLY_REG_NAME[]= "CH_MDLY";
  constexpr char CH_GATE_OFF_REG_NAME[]= "CH_GATE_OFF";
  constexpr char AWG_CSR_REG_NAME[]= "AWG_CSR";
  constexpr char AWG_TRG_TIMER_REG_NAME[]= "AWG_TRG_TIMER";
  constexpr char AWG_START_REG_NAME[]= "AWG_START";
  constexpr char AWG_END_REG_NAME[]= "AWG_END";
  constexpr char AWG_STEP_SZ_REG_NAME[]= "AWG_STEP_SZ";
  constexpr char AWG_NUM_POINTS_REG_NAME[]= "AWG_NUM_POINTS";
  constexpr char AWG_NUM_LOOPS_REG_NAME[]= "AWG_NUM_LOOPS";
  constexpr char AWG_AMPL_REG_NAME[]= "AWG_AMPL";
  constexpr char RAIL_MISC_NAME[]= "RAIL_MISC";
  constexpr char RDAC_DATA_NAME[] = "RDAC_DATA";
  constexpr char GATE_ON_REG_NAME[]= "GATE_ON";
  constexpr char DIG_CSR_REG_NAME[]= "DIG_CSR";
  constexpr char DIG_START_REG_NAME[]= "DIG_START";
  constexpr char DIG_STEP_REG_NAME[]= "DIG_STEP";
  constexpr char DIG_AVG_REG_NAME[]= "DIG_AVG";
  constexpr char DIG_MV_DATA_REG_NAME[]= "DIG_MV_DATA";
  constexpr char DIG_MI_DATA_REG_NAME[]= "DIG_MI_DATA";
  constexpr char SAMPLE_CNT_REG_NAME[]= "SAMPLE_CNT";
  constexpr char ACT_SETTLE_REG_NAME[]= "ACT_SETTLE";
  constexpr char DDR_BIST_CSR_REG_NAME[]= "DDR_BIST_CSR";
  constexpr char CH_CSR2_REG_NAME[]  = "CH_CSR2";
  constexpr char RLY_REG_NAME[]      = "RLY";

  using namespace LTXC::PHX_HCVI;

  struct RangeInfo {
    unsigned const calIdx;  // index of the range in the HCVICalData
    double const dval;      // sw max range [-dval, +dval]
    double const fullScale; // dac fullscale max range [-fullScale, +fullScale]
    double const lsb;       // dac lsb
    unsigned const uval;    // range register value
  };
  // last entry is default RangeInfo
  std::vector<RangeInfo> const rangesFI = {
    //calIdx          dval    fullScale   lsb                                uval
    { FI_RANGE_5UA  ,   5e-6, 5.63040e-6, 5.63040e-6 * 2.0 / CH_FDAC_F_DATA, CH_FMODE_F_RANGE_WE | (CH_FMODE_F_RANGE & (6 << CH_FMODE_F_RANGE_OFFSET)) | (CH_FMODE_I_RANGE_WE | (CH_FMODE_I_RANGE & (0 << CH_FMODE_I_RANGE_OFFSET)))},
    { FI_RANGE_50UA ,  50e-6, 56.3092e-6, 56.3092e-6 * 2.0 / CH_FDAC_F_DATA, CH_FMODE_F_RANGE_WE | (CH_FMODE_F_RANGE & (6 << CH_FMODE_F_RANGE_OFFSET)) | (CH_FMODE_I_RANGE_WE | (CH_FMODE_I_RANGE & (1 << CH_FMODE_I_RANGE_OFFSET)))},
    { FI_RANGE_500UA, 500e-6, 563.645e-6, 563.645e-6 * 2.0 / CH_FDAC_F_DATA, CH_FMODE_F_RANGE_WE | (CH_FMODE_F_RANGE & (6 << CH_FMODE_F_RANGE_OFFSET)) | (CH_FMODE_I_RANGE_WE | (CH_FMODE_I_RANGE & (2 << CH_FMODE_I_RANGE_OFFSET)))},
    { FI_RANGE_5MA  ,   5e-3, 5.69236e-3, 5.69236e-3 * 2.0 / CH_FDAC_F_DATA, CH_FMODE_F_RANGE_WE | (CH_FMODE_F_RANGE & (6 << CH_FMODE_F_RANGE_OFFSET)) | (CH_FMODE_I_RANGE_WE | (CH_FMODE_I_RANGE & (3 << CH_FMODE_I_RANGE_OFFSET)))},
    { FI_RANGE_50MA ,  50e-3, 56.8779e-3, 56.8779e-3 * 2.0 / CH_FDAC_F_DATA, CH_FMODE_F_RANGE_WE | (CH_FMODE_F_RANGE & (6 << CH_FMODE_F_RANGE_OFFSET)) | (CH_FMODE_I_RANGE_WE | (CH_FMODE_I_RANGE & (4 << CH_FMODE_I_RANGE_OFFSET)))},
    { FI_RANGE_500MA, 500e-3, 569.287e-3, 569.287e-3 * 2.0 / CH_FDAC_F_DATA, CH_FMODE_F_RANGE_WE | (CH_FMODE_F_RANGE & (6 << CH_FMODE_F_RANGE_OFFSET)) | (CH_FMODE_I_RANGE_WE | (CH_FMODE_I_RANGE & (5 << CH_FMODE_I_RANGE_OFFSET)))},
    { FI_RANGE_5A   ,   5.0 , 5.69287   , 5.69287    * 2.0 / CH_FDAC_F_DATA, CH_FMODE_F_RANGE_WE | (CH_FMODE_F_RANGE & (6 << CH_FMODE_F_RANGE_OFFSET)) | (CH_FMODE_I_RANGE_WE | (CH_FMODE_I_RANGE & (6 << CH_FMODE_I_RANGE_OFFSET)))},
    { FI_RANGE_30A  ,  30.0 , 34.1572   , 34.1572    * 2.0 / CH_FDAC_F_DATA, CH_FMODE_F_RANGE_WE | (CH_FMODE_F_RANGE & (6 << CH_FMODE_F_RANGE_OFFSET)) | (CH_FMODE_I_RANGE_WE | (CH_FMODE_I_RANGE & (7 << CH_FMODE_I_RANGE_OFFSET)))}, // TODO need to be checked
  };
  // TODO: Waiting for FW documentation to be finalized.
  // last entry is default RangeInfo
  std::vector<RangeInfo> const rangesFV {
    //calIdx         dval  fullScale lsb                            uval
    { FV_RANGE_2P5V,  2.5,    2.56 ,  2.56  * 2.0 / CH_FDAC_F_DATA, CH_FMODE_F_RANGE_WE | (CH_FMODE_F_RANGE & (1 << CH_FMODE_F_RANGE_OFFSET))},
    { FV_RANGE_5V,    5.0,    5.20 ,  5.2   * 2.0 / CH_FDAC_F_DATA, CH_FMODE_F_RANGE_WE | (CH_FMODE_F_RANGE & (2 << CH_FMODE_F_RANGE_OFFSET))},
    { FV_RANGE_10V,  10.0,   10.502, 10.502 * 2.0 / CH_FDAC_F_DATA, CH_FMODE_F_RANGE_WE | (CH_FMODE_F_RANGE & (3 << CH_FMODE_F_RANGE_OFFSET))},
    { FV_RANGE_25V,  25.0,   25.60 , 25.60  * 2.0 / CH_FDAC_F_DATA, CH_FMODE_F_RANGE_WE | (CH_FMODE_F_RANGE & (4 << CH_FMODE_F_RANGE_OFFSET))},
    { FV_RANGE_60V,  60.0,   61.44 , 61.44  * 2.0 / CH_FDAC_F_DATA, CH_FMODE_F_RANGE_WE | (CH_FMODE_F_RANGE & (5 << CH_FMODE_F_RANGE_OFFSET))},
  };

  //----------------------------------------------------------------------------
  // Helper functions and classes
  //----------------------------------------------------------------------------
  void setExtendedValidation(bool value)
  {
      dvrMgr->SetExtendedValidation(value);
      EV_CURTP->SetExtendedValidationMode(value);
  }
  class RestoreExtendedValidation
  {
  public:
    RestoreExtendedValidation() {mode = UTL_DRIVER_MANAGER::IsExtendedValidation(); }
    ~RestoreExtendedValidation() { setExtendedValidation(mode); }

  private:
    bool mode;
  };

  const RangeInfo& getRangeInfo(double userRange, double multiplier, VI_FORCE_TYPE type) {
    std::vector<RangeInfo> const &ranges = type == VI_FORCE_V ? rangesFV : rangesFI;
    // TODO not taking into account lsb (see padps1 getHwRangeI() as example)
    double actualGangedRange(0.0);
    for (RangeInfo const &range : ranges) {
      actualGangedRange = range.dval * multiplier; // TODO working on ganged values are slower (*mult per pin)
      if (userRange >= -actualGangedRange && userRange <= actualGangedRange) // TODO faster than fabs?
        return range;
    }
    return ranges[0]; // should never reach here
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

    // only print the results when either anyone of them didn't pass the test or the verbose level is greater than 4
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
  void fillArrayWith2Values(M1DT& array, unsigned const start, unsigned const length, FundT const value1, FundT const value2)
  {
    const Sites savedSites(ActiveSites);
    for (SiteIter siteIter = savedSites.Begin(); !siteIter.End(); ++siteIter) {
      const SITE site(siteIter.GetValue());
      FundT* ptrElem = nullptr;
      FundT* ptrEnd = nullptr;
      array[site].GetPointers(ptrElem, ptrEnd);
      ptrElem += start;

      const unsigned long fillLength = std::min((unsigned long)length, (unsigned long)(ptrEnd - ptrElem));
      const unsigned long fill2Length = ((fillLength >> 1) << 1);
      FundT const* fillEnd = ptrElem + fillLength;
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
  void fillArrayWith2Values(UTL::EnumM1D<VT>& array, unsigned const start, unsigned const length, VT const value1, VT const value2)
  {
    int const end = start + length;
    for (int i = start; i < end; ++i) {
      !((i - start) & 1) ? array.SetValue(i, value1) : array.SetValue(i, value2);
    }
  }

	// -----------------------------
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

	struct DefaultRegList
	{
		const char*    regName;
		const uint32_t regNo;
		const std::vector<RegisterFieldTest> regFieldTest;
	};

	std::list<DefaultRegList> connectionRegDefValLists = {
		{ GATE_ON_REG_NAME,        GATE_ON,       {{ GATE_ON_GATE_ON,           GATE_ON_GATE_ON_OFFSET,           GATE_ON_GATE_ON_RESET           }}},
	};

	std::list<DefaultRegList> triggerRegDefValLists = {
		{ AWG_CSR_REG_NAME,        AWG_CSR,        {{ AWG_CSR_TR_ERR,           AWG_CSR_TR_ERR_OFFSET,          AWG_CSR_TR_ERR_RESET            },
																								{ AWG_CSR_TR,               AWG_CSR_TR_OFFSET,              AWG_CSR_TR_RESET                },
																								{ AWG_CSR_TR_SRC,           AWG_CSR_TR_SRC_OFFSET,          AWG_CSR_TR_SRC_RESET            }}},
	};

	std::list<DefaultRegList> clampRegDefValLists = {
		{ CH_CDAC_REG_NAME,        CH_CDAC,       {{ CH_CDAC_C_DATA,            CH_CDAC_C_DATA_OFFSET,            0x3fff                          }}}, // use SW default value
	};

	std::list<DefaultRegList> forceRegDefValLists = {
		{ CH_FMODE_REG_NAME,       CH_FMODE,      {{ CH_FMODE_I_RANGE,          CH_FMODE_I_RANGE_OFFSET,          CH_FMODE_I_RANGE_RESET          },
																							 { CH_FMODE_BW_MUX,           CH_FMODE_BW_MUX_OFFSET,           CH_FMODE_BW_MUX_RESET           }
																							}},
		{ CH_FDAC_REG_NAME,        CH_FDAC,       {{ CH_FDAC_F_DATA,            CH_FDAC_F_DATA_OFFSET,            0x8000                          }}}
	};

	std::list<DefaultRegList> measurementRegDefValLists = {
		{ CH_MMODE_REG_NAME,       CH_MMODE,      {{ CH_MMODE_MEAS_MODE,        CH_MMODE_MEAS_MODE_OFFSET,        CH_MMODE_MEAS_MODE_RESET        },
																							 { CH_MMODE_MEAS_GAIN,        CH_MMODE_MEAS_GAIN_OFFSET,        CH_MMODE_MEAS_GAIN_RESET        }}},
		{ DIG_CSR_REG_NAME,        DIG_CSR,       {{ DIG_CSR_ARM,               DIG_CSR_ARM_OFFSET,               DIG_CSR_ARM_RESET               },
																							 { DIG_CSR_EN,                DIG_CSR_EN_OFFSET,                DIG_CSR_EN_RESET                },
																							 { DIG_CSR_TRE,               DIG_CSR_TRE_OFFSET,               DIG_CSR_TRE_RESET               },
																							 { DIG_CSR_TR,                DIG_CSR_TR_OFFSET,                DIG_CSR_TR_RESET                },
																							 { DIG_CSR_COUNT,             DIG_CSR_COUNT_OFFSET,             DIG_CSR_COUNT_RESET             }}},
		{ DIG_STEP_REG_NAME,       DIG_STEP,      {{ DIG_STEP_STEP,             DIG_STEP_STEP_OFFSET,             DIG_STEP_STEP_RESET             },
																							 { DIG_STEP_DLY,              DIG_STEP_DLY_OFFSET,              DIG_STEP_DLY_RESET              }}},
		{ DIG_AVG_REG_NAME,        DIG_AVG,       {{ DIG_AVG_COUNT,             DIG_AVG_COUNT_OFFSET,             DIG_AVG_COUNT_RESET             }}},
		// { DIG_MV_DATA_REG_NAME,    DIG_MV_DATA,   {{ DIG_MV_DATA_OVF_UNF,       DIG_MV_DATA_OVF_UNF_OFFSET,       DIG_MV_DATA_OVF_UNF_RESET       }}}, // The bit field never been changed/takes effect on the simulator
		// { DIG_MI_DATA_REG_NAME,    DIG_MI_DATA,   {{ DIG_MI_DATA_OVF_UNF,       DIG_MI_DATA_OVF_UNF_OFFSET,       DIG_MI_DATA_OVF_UNF_RESET       }}}, // The bit field never been changed/takes effect on the simulator
		// { SAMPLE_CNT_REG_NAME,     SAMPLE_CNT,    {{ SAMPLE_CNT_VAL,            SAMPLE_CNT_VAL_OFFSET,            SAMPLE_CNT_VAL_RESET            }}}, // The bit field never been changed/takes effect on the simulator
	};

	std::list<DefaultRegList> ammeterAndLoadCompensationRegDefValLists = {
		{ CH_FMODE_REG_NAME,       CH_FMODE,      {{ CH_FMODE_AC,               CH_FMODE_AC_OFFSET,               CH_FMODE_AC_RESET               },
																								{ CH_FMODE_BW_MUX,           CH_FMODE_BW_MUX_OFFSET,           CH_FMODE_BW_MUX_RESET           },}}
	};

	std::list<DefaultRegList> miscellaneousRegDefValLists = {
			{ RAIL_MISC_NAME,          RAIL_MISC,     {{ RAIL_MISC_RAIL_SW_A,       RAIL_MISC_RAIL_SW_A_OFFSET,       RAIL_MISC_RAIL_SW_A_RESET       }}},
	};

	std::list<DefaultRegList> waveformRegDefValLists = {
		{ AWG_CSR_REG_NAME,        AWG_CSR,        {// { AWG_CSR_BUSY,             AWG_CSR_BUSY_OFFSET,            AWG_CSR_BUSY_RESET              }, // The bit field never been changed/takes effect on the simulator
																								{ AWG_CSR_NUM_LOOPS_EN,     AWG_CSR_NUM_LOOPS_EN_OFFSET,    AWG_CSR_NUM_LOOPS_EN_RESET      },
																								{ AWG_CSR_TYPE,             AWG_CSR_TYPE_OFFSET,            AWG_CSR_TYPE_RESET              },
																								{ AWG_CSR_ARM,              AWG_CSR_ARM_OFFSET,             AWG_CSR_ARM_RESET               },
																								{ AWG_CSR_RUN,              AWG_CSR_RUN_OFFSET,             AWG_CSR_RUN_RESET               }}},
		{ AWG_TRG_TIMER_REG_NAME,  AWG_TRG_TIMER,  {{ AWG_TRG_TIMER_VAL,        AWG_TRG_TIMER_VAL_OFFSET,       AWG_TRG_TIMER_VAL_RESET         }}},
		{ AWG_START_REG_NAME,      AWG_START,      {{ AWG_START_VAL,            AWG_START_VAL_OFFSET,           AWG_START_VAL_RESET             }}},
		{ AWG_END_REG_NAME,        AWG_END,        {{ AWG_END_VAL,              AWG_END_VAL_OFFSET,             AWG_END_VAL_RESET               }}},
		{ AWG_STEP_SZ_REG_NAME,    AWG_STEP_SZ,    {{ AWG_STEP_SZ_VAL,          AWG_STEP_SZ_VAL_OFFSET,         AWG_STEP_SZ_VAL_RESET           }}},
		{ AWG_NUM_POINTS_REG_NAME, AWG_NUM_POINTS, {{ AWG_NUM_POINTS_POINTS,    AWG_NUM_POINTS_POINTS_OFFSET,   AWG_NUM_POINTS_POINTS_RESET     }}},
		{ AWG_NUM_LOOPS_REG_NAME,  AWG_NUM_LOOPS,  {{ AWG_NUM_LOOPS_LOOPS,      AWG_NUM_LOOPS_LOOPS_OFFSET,     AWG_NUM_LOOPS_LOOPS_RESET       }}},
	};

	void SetNonDefaultsConnection(const PinML& pinsA, const PinML& pinsB, const PinML& pinAB) {
	  IMPORT_UT_CONTEXT();
	  VI_REMOTE_SENSE_MODE constexpr nonDefremoteSenseA (VI_REMOTE_SENSE_HS);
    VI_REMOTE_SENSE_MODE constexpr nonDefremoteSenseB (VI_REMOTE_SENSE_LS);
	  VI_CONNECT_PATH      constexpr nonDefConnectPath  (VI_TO_DUT         );
	  VI_CONNECT_MODE      constexpr nonDefConnectMode  (VI_MODE_REMOTE    );
	  VI_CONNECT_MODE      constexpr nonDefConnectDZMode(VI_MODE_REMOTE    ); // need to check
	  VI_GATE_STATE        constexpr nonDefGateState    (VI_GATE_ON        );
	  VI_SWITCH_MODE       constexpr nonDefSwitchMode   (VI_SWITCH_HOT     );
    VERBOSE(VI.SetRemoteSenseMode(pinsA, nonDefremoteSenseA));
    VERBOSE(VI.SetRemoteSenseMode(pinsB, nonDefremoteSenseB));
    VERBOSE(VI.Connect(pinAB, nonDefConnectPath, nonDefConnectMode));
    VERBOSE(VI.Gate((pinsA+pinsB+pinAB), nonDefGateState));
	}

	void SetNonDefaultsTrigger(const PinML& pins, const StringS& nonDefSyncRef) {
	  IMPORT_UT_CONTEXT();

    VERBOSE(VI.ConnectMeasureTrigger(pins, VI_TRIGGER_START, nonDefSyncRef));
    VERBOSE(VI.ConnectSourceTrigger (pins, VI_TRIGGER_START, nonDefSyncRef));
	}

  void SetNonDefaultsClamp(const PinML& pins) {
	  IMPORT_UT_CONTEXT();
	  double constexpr nonDefForceIRange(5.0                     );
	  double const     nonDefClampIMax  (nonDefForceIRange * 0.5 );
	  double const     nonDefClampIMin  (-nonDefForceIRange * 0.5);
	  double constexpr nonDefClampVMax  (5.0                     );
	  double constexpr nonDefClampVMin  (-5.0                    );

    VERBOSE(VI.SetClampsV      (pins, nonDefClampVMax, nonDefClampVMin));
    VERBOSE(VI.SetMeasureIRange(pins, nonDefForceIRange               ));
    VERBOSE(VI.SetClampsI      (pins, nonDefClampIMax, nonDefClampIMin));
	}

  void SetNonDefaultsForce(const PinML& pins) {
	  IMPORT_UT_CONTEXT();
	  double constexpr nonDefForceI     (5.0                     );
	  double constexpr nonDefForceV     (Higher(HCVI_FV_DEF)     );
	  double constexpr nonDefForceVRange(Higher(HCVI_FVRANGE_DEF));
	  double const     nonDefForceIRange(nonDefForceI            );

    VERBOSE(VI.ForceV(pins, nonDefForceV, nonDefForceVRange));
    VERBOSE(VI.ForceI(pins, nonDefForceI, nonDefForceIRange));
	}

  void SetNonDefaultsMeasurement(const PinML& pins) {
	  IMPORT_UT_CONTEXT();
	  double          const     nonDefInvalidMeasValue(888.77e-3                          );
	  double          constexpr nonDefMeasDelay       (4.75e-6                            );
	  unsigned        constexpr nonDefMeasSamples     (4000                               );
	  unsigned        constexpr nonDefSamplesAvgCount (10                                 );
	  VI_MEASURE_MODE constexpr nonDefMeasMode        (VI_MEASURE_SAMPLES                 );
	  VI_MEASURE_TYPE constexpr nonDefMeasType        (VI_MEASURE_I                       );

    VERBOSE(VI.SetInvalidMeasureValue(pins, nonDefInvalidMeasValue                      ));
    VERBOSE(VI.SetMeasureDelay       (pins, nonDefMeasDelay                             ));
    VERBOSE(VI.ClearMeasurements     (pins                                              ));
    VERBOSE(VI.SetMeasureSamples     (pins, nonDefMeasSamples                           ));
    VERBOSE(VI.SetSamplesAverageCount(pins, nonDefSamplesAvgCount                       ));
    VERBOSE(VI.StartMeasure          (pins, nonDefMeasType,         nonDefMeasMode      ));
	}

  void SetNonDefaultsAmmeterAndLoadCompensation(const PinML& pins) {
	  IMPORT_UT_CONTEXT();
	  bool                 constexpr nonDefAmmeterCompensationState(!HCVI_AMMETERCOMPENSATION_STATE_DEF );
	  double               constexpr nonDefBandwidth               (HCVI_BANDWIDTH_DEF * 2              );
	  double               const     nonDefCompensationVCload      (10.0e-6                             );
	  VI_COMPENSATION_TYPE constexpr nonDefCompensationType        (VI_COMP_MIN_SETTLING_TIME           );

    VERBOSE(VI.SetAmmeterCompensation(pins, nonDefAmmeterCompensationState                           ));
    VERBOSE(VI.SetBandwidth          (pins, nonDefBandwidth                                          ));
	}

  void SetNonDefaultsMiscellaneous(const PinML& pins) {
	  IMPORT_UT_CONTEXT();
	  double constexpr nonDefForceV     (Higher(HCVI_FV_DEF)        );
	  double constexpr nonDefForceVRange(Higher(HCVI_FVRANGE_DEF)   );
	  double constexpr nonDefForceI     (5.0                        );
	  double const     nonDefForceIRange(nonDefForceI               );
	  double constexpr nonDefMeasVRange (HCVI_MEASURE_VRANGE_DEF / 4);
	  double constexpr nonDefTimeout    (Higher(HCVI_TIMEOUT_DEF)   );
	  double const     nonDefRailVmax   (HCVI_RAILSV_POS_MAX        );
	  double const     nonDefRailVmin   (HCVI_RAILSV_POS_MIN        );
	  double const     nonDefClampVMax  (nonDefRailVmax / 4         );
	  double const     nonDefClampVMin  (nonDefRailVmin             );
	  VI_RAILS_MODE constexpr nonDefRailsMode  (VI_RAILS_POSITIVE   );

    VERBOSE(VI.SetMeasureVRange(pins, HCVI_MEASURE_VRANGE_DEF           )); // To makesure that VClamp values should be within the MeasureVrange
    VERBOSE(VI.SetClampsV      (pins, nonDefClampVMax, nonDefClampVMin  ));
    VERBOSE(VI.ForceV          (pins, nonDefForceV,    nonDefForceVRange));
    VERBOSE(VI.SetMeasureVRange(pins, nonDefMeasVRange                  ));
    VERBOSE(VI.SetRailsV       (pins, nonDefRailVmax,  nonDefRailVmin   ));
    VERBOSE(VI.ForceI          (pins, nonDefForceI,    nonDefForceIRange));
	}

  void SetNonDefaultsWaveform(const PinML& pins, const StringS& waveform) {
	  IMPORT_UT_CONTEXT();
    
    double const nonDefWaveformRange     (5.0);
		double const nonDefWaveformSampleRate(HCVI_WF_SRATE_MIN);

    VERBOSE(VI.DefineRampWaveform(waveform, pins, -5.0, 5.0, HCVI_WF_SAMPLE_POINTS_MAX, VI_FORCE_I));
    // VERBOSE(VI.DefineTriangleWaveform(waveform, pins, 8e-9, 24e-9, HCVI_WF_SAMPLE_POINTS_MAX, VI_FORCE_I)); // These setting might give the waveform more time to finish, and then the aborting capture would not happen.
    VERBOSE(VI.SetWaveformRange      (waveform, nonDefWaveformRange));
    VERBOSE(VI.SetWaveformSampleRate (waveform, nonDefWaveformSampleRate));
    VERBOSE(VI.SetWaveformLoopCount  (waveform, Higher(2000)));
    VERBOSE(VI.LoadWaveform          (waveform));
    VERBOSE(VI.SelectWaveform        (waveform, pins));
    VERBOSE(VI.PrepareWaveform       ());
    VERBOSE(VI.StartWaveform         (pins));
	}

	void CheckNonDefaultsConnection(const PinML& pinsA, const PinML& pinsB, const PinML& pinAB)
	{
		IMPORT_UT_CONTEXT();

    const PinML allPins(pinsA+pinsB+pinAB);

    // TODO: Not supported yet, need to revisit after ConnectDZ implementation.
    // VERBOSE_CHECK(checkNotEqual(pinsA, VI_MODE_LOCAL,   VI.GetConnectDZMode(pinsA)));
    VERBOSE_CHECK(checkNotEqual(pinsA,   VI_REMOTE_SENSE_BOTH, VI.GetRemoteSenseMode(pinsA)));
    VERBOSE_CHECK(checkNotEqual(pinsB,   VI_REMOTE_SENSE_NONE, VI.GetRemoteSenseMode(pinsB)));
    VERBOSE_CHECK(checkNotEqual(pinAB,   VI_MODE_LOCAL,        VI.GetConnectMode(pinAB)    ));
    VERBOSE_CHECK(checkNotEqual(pinAB,   VI_DISCONNECTED,      VI.GetConnectPath(pinAB)    ));
    VERBOSE_CHECK(checkNotEqual(allPins, VI_GATE_OFF_LOZ,      VI.GetGateState(allPins)    ));
    // TODO: Not supported yet, need to revisit after SwitchMode implementation.
    // VERBOSE_CHECK(checkNotEqual(pinsA, VI_SWITCH_AUTO,  VI.GetSwitchMode(pinsA)   ));

    for (DefaultRegList defRegList : connectionRegDefValLists) {
      VERBOSE_CHECK(checkRegisterNotEqual(allPins, defRegList.regName, defRegList.regNo, defRegList.regFieldTest));
    }
	}

  void CheckNonDefaultsTrigger(const PinML& pins)
	{
		IMPORT_UT_CONTEXT();

		char const *const DefaultSyncRefName = "";

    VERBOSE_CHECK(checkNotEqual(pins, CONNECT_OFF,        VI.GetMeasureTriggerConnectState(pins, VI_TRIGGER_START)));
    VERBOSE_CHECK(checkNotEqual(pins, DefaultSyncRefName, VI.GetMeasureTriggerSyncRef     (pins, VI_TRIGGER_START)));
    VERBOSE_CHECK(checkNotEqual(pins, CONNECT_OFF,        VI.GetSourceTriggerConnectState (pins, VI_TRIGGER_START)));
    VERBOSE_CHECK(checkNotEqual(pins, DefaultSyncRefName, VI.GetSourceTriggerSyncRef      (pins, VI_TRIGGER_START)));

    for (DefaultRegList defRegList : triggerRegDefValLists) {
    	VERBOSE_CHECK(checkRegisterNotEqual(pins, defRegList.regName, defRegList.regNo, defRegList.regFieldTest));
    }
	}

  void CheckNonDefaultsClamp(const PinML& pins)
	{
		IMPORT_UT_CONTEXT();

    VERBOSE_CHECK(checkNotClose(pins, HCVI_CI_MAX_DEF, VI.GetClampImax(pins), PRECISION));
    VERBOSE_CHECK(checkNotClose(pins, HCVI_CI_MIN_DEF, VI.GetClampImin(pins), PRECISION));
    VERBOSE_CHECK(checkNotClose(pins, HCVI_CV_MAX_DEF, VI.GetClampVmax(pins), PRECISION));
    VERBOSE_CHECK(checkNotClose(pins, HCVI_CV_MIN_DEF, VI.GetClampVmin(pins), PRECISION));

    for (DefaultRegList defRegList : clampRegDefValLists) {
      VERBOSE_CHECK(checkRegisterNotEqual(pins, defRegList.regName, defRegList.regNo, defRegList.regFieldTest));
    }
	}

  void CheckNonDefaultsForce(const PinML& pins)
	{
		IMPORT_UT_CONTEXT();

    VERBOSE_CHECK(checkNotClose(pins, HCVI_FI_DEF,      VI.GetForceI(pins),      PRECISION));
    VERBOSE_CHECK(checkNotClose(pins, HCVI_IRANGE_DEF,  VI.GetForceIRange(pins), PRECISION));
    VERBOSE_CHECK(checkNotEqual(pins, VI_FORCE_V,       VI.GetForceType(pins)             ));
    VERBOSE_CHECK(checkNotClose(pins, HCVI_FV_DEF,      VI.GetForceV(pins),      PRECISION));
    VERBOSE_CHECK(checkNotClose(pins, HCVI_FVRANGE_DEF, VI.GetForceVRange(pins), PRECISION));

    for (DefaultRegList defRegList : forceRegDefValLists) {
      VERBOSE_CHECK(checkRegisterNotEqual(pins, defRegList.regName, defRegList.regNo, defRegList.regFieldTest));
    }
	}

  void CheckNonDefaultsMeasurement(const PinML& pins)
	{
		IMPORT_UT_CONTEXT();

    VERBOSE_CHECK(checkNotClose(pins, UTL_FAIL_VALUE,             VI.GetInvalidMeasureValue(pins), PRECISION));
    VERBOSE_CHECK(checkNotClose(pins, HCVI_MEASURE_DELAY_DEF,     VI.GetMeasureDelay(pins),        PRECISION));
    VERBOSE_CHECK(checkNotClose(pins, HCVI_MEASURE_IRANGE_DEF,    VI.GetMeasureIRange(pins),       PRECISION));
    VERBOSE_CHECK(checkNotEqual(pins, VI_MEASURE_AVERAGE,         VI.GetMeasureMode(pins)                   ));
    VERBOSE_CHECK(checkNotClose(pins, HCVI_MEASURE_SAMPLES_DEF,   VI.GetMeasureSamples(pins),      PRECISION));
    VERBOSE_CHECK(checkNotEqual(pins, VI_MEASURE_V,               VI.GetMeasureType(pins)                   ));
    VERBOSE_CHECK(checkNotClose(pins, HCVI_MEASURE_VRANGE_DEF,    VI.GetMeasureVRange(pins),       PRECISION));
    VERBOSE_CHECK(checkNotEqual(pins, HCVI_SAMPLES_AVG_COUNT_DEF, VI.GetSamplesAverageCount(pins)           ));

    for (DefaultRegList defRegList : measurementRegDefValLists) {
      VERBOSE_CHECK(checkRegisterNotEqual(pins, defRegList.regName, defRegList.regNo, defRegList.regFieldTest));
    }
	}

  void CheckNonDefaultsAmmeterAndLoadCompensation(const PinML& pins)
	{
		IMPORT_UT_CONTEXT();

    VERBOSE_CHECK(checkNotEqual(pins, HCVI_AMMETERCOMPENSATION_STATE_DEF, VI.GetAmmeterCompensationState(pins)));
    VERBOSE_CHECK(checkNotClose(pins, HCVI_BANDWIDTH_DEF,                 VI.GetBandwidth(pins),          PRECISION));
    // TODO: Not supported yet, need to revisit if BandwidthV is implemented in the future.
    // VERBOSE_CHECK(checkNotClose(pins, HCVI_COMPENSATION_VCLOAD_DEF,       VI.GetCompensationVCload(pins), PRECISION));
    // VERBOSE_CHECK(checkNotEqual(pins, VI_COMP_MIN_OVERSHOOT,              VI.GetCompensationVType(pins)));

    for (DefaultRegList defRegList : ammeterAndLoadCompensationRegDefValLists) {
      VERBOSE_CHECK(checkRegisterNotEqual(pins, defRegList.regName, defRegList.regNo, defRegList.regFieldTest));
    }
	}

  void CheckNonDefaultsWaveform(const PinML& pins, const StringS& waveform)
	{
		IMPORT_UT_CONTEXT();

    VERBOSE_CHECK(checkNotClose(pins, HCVI_WAVEFORM_RANGE_DEF, VI.GetWaveformRange(waveform, pins),      PRECISION));
    VERBOSE_CHECK(checkNotClose(pins, HCVI_WF_SRATE_DEF,       VI.GetWaveformSampleRate(waveform, pins), PRECISION));

    for (DefaultRegList defRegList : waveformRegDefValLists) {
      VERBOSE_CHECK(checkRegisterNotEqual(pins, defRegList.regName, defRegList.regNo, defRegList.regFieldTest));
    }
	}

  void CheckNonDefaultsMiscellaneous(const PinML& pins)
	{
		IMPORT_UT_CONTEXT();

    VERBOSE_CHECK(checkNotEqual(pins, HCVI_AUTO_RAILS_STATE_DEF, VI.GetAutoRailsState(pins)));
    // VERBOSE_CHECK(checkNotClose(      HCVI_TIMEOUT_DEF,          VI.GetTimeout(),      PRECISION)); // TODO: Not supported yet, need to revisit after Timeout implementation.
    VERBOSE_CHECK(checkNotEqual(pins, HCVI_RAILS_MODE_DEF,       VI.GetRailsMode(pins)));
    VERBOSE_CHECK(checkNotClose(pins, HCVI_RAIL_VMAX_DEF,        VI.GetRailVmax(pins), PRECISION));
    VERBOSE_CHECK(checkNotClose(pins, HCVI_RAIL_VMIN_DEF,        VI.GetRailVmin(pins), PRECISION));

    for (DefaultRegList defRegList : miscellaneousRegDefValLists) {
      VERBOSE_CHECK(checkRegisterNotEqual(pins, defRegList.regName, defRegList.regNo, defRegList.regFieldTest));
    }
	}

  void CheckDefaultsConnection(const PinML& pins)
	{
		IMPORT_UT_CONTEXT();

    // TODO: Not supported yet, need to revisit after ConnectDZ implementation.
    // VERBOSE_CHECK(checkEqual(pins, VI_MODE_LOCAL,   VI.GetConnectDZMode(pins)));
    VERBOSE_CHECK(checkEqual(pins, VI_MODE_LOCAL,   VI.GetConnectMode(pins)  ));
    VERBOSE_CHECK(checkEqual(pins, VI_DISCONNECTED, VI.GetConnectPath(pins)  ));
    VERBOSE_CHECK(checkEqual(pins, CONNECT_OFF,     SYS.GetConnectState(pins)));
    VERBOSE_CHECK(checkEqual(pins, VI_GATE_OFF_LOZ, VI.GetGateState(pins)    ));
    // TODO: Not supported yet, need to revisit after SwitchMode implementation.
    // VERBOSE_CHECK(checkEqual(pins, VI_SWITCH_AUTO , VI.GetSwitchMode(pins)   ));

    for (DefaultRegList defRegList : connectionRegDefValLists) {
      VERBOSE_CHECK(checkRegister(pins, defRegList.regName, defRegList.regNo, defRegList.regFieldTest));
    }
	}

  void CheckDefaultsTrigger(const PinML& pins)
	{
		IMPORT_UT_CONTEXT();

    VERBOSE_CHECK(checkEqual(pins, CONNECT_OFF,                     VI.GetMeasureTriggerConnectState(pins, VI_TRIGGER_START)));
    VERBOSE_CHECK(checkEqual(pins, CONNECT_OFF,                     VI.GetMeasureTriggerConnectState(pins, VI_TRIGGER_STEP) ));
    VERBOSE_CHECK(checkEqual(pins, "",                              VI.GetMeasureTriggerSyncRef(pins,      VI_TRIGGER_START)));
    VERBOSE_CHECK(checkEqual(pins, "",                              VI.GetMeasureTriggerSyncRef(pins,      VI_TRIGGER_STEP) ));
    VERBOSE_CHECK(checkEqual(pins, CONNECT_OFF,                     VI.GetSourceTriggerConnectState(pins,  VI_TRIGGER_START)));
    VERBOSE_CHECK(checkEqual(pins, CONNECT_OFF,                     VI.GetSourceTriggerConnectState(pins,  VI_TRIGGER_STEP) ));
    VERBOSE_CHECK(checkEqual(pins, "",                              VI.GetSourceTriggerSyncRef(pins,       VI_TRIGGER_START)));
    VERBOSE_CHECK(checkEqual(pins, "",                              VI.GetSourceTriggerSyncRef(pins,       VI_TRIGGER_STEP) ));

    for (DefaultRegList defRegList : triggerRegDefValLists) {
    	VERBOSE_CHECK(checkRegister(pins, defRegList.regName, defRegList.regNo, defRegList.regFieldTest));
    }
	}

  void CheckDefaultsClamp(const PinML& pins)
	{
		IMPORT_UT_CONTEXT();

    VERBOSE_CHECK(checkClose(pins, HCVI_CI_MAX_DEF, VI.GetClampImax(pins), PRECISION));
    VERBOSE_CHECK(checkClose(pins, HCVI_CI_MIN_DEF, VI.GetClampImin(pins), PRECISION));
    VERBOSE_CHECK(checkClose(pins, HCVI_CV_MAX_DEF, VI.GetClampVmax(pins), PRECISION));
    VERBOSE_CHECK(checkClose(pins, HCVI_CV_MIN_DEF, VI.GetClampVmin(pins), PRECISION));

    for (DefaultRegList defRegList : clampRegDefValLists) {
      VERBOSE_CHECK(checkRegister(pins, defRegList.regName, defRegList.regNo, defRegList.regFieldTest));
    }
	}

  void CheckDefaultsForce(const PinML& pins)
	{
		IMPORT_UT_CONTEXT();

    VERBOSE_CHECK(checkClose(pins, HCVI_FI_DEF,      VI.GetForceI(pins),      PRECISION));
    VERBOSE_CHECK(checkClose(pins, HCVI_IRANGE_DEF,  VI.GetForceIRange(pins), PRECISION));
    VERBOSE_CHECK(checkEqual(pins, VI_FORCE_V,       VI.GetForceType(pins)));
    VERBOSE_CHECK(checkClose(pins, HCVI_FV_DEF,      VI.GetForceV(pins),      PRECISION));
    VERBOSE_CHECK(checkClose(pins, HCVI_FVRANGE_DEF, VI.GetForceVRange(pins), PRECISION));

    for (DefaultRegList defRegList : forceRegDefValLists) {
      VERBOSE_CHECK(checkRegister(pins, defRegList.regName, defRegList.regNo, defRegList.regFieldTest));
    }
	}

  void CheckDefaultsMeasurement(const PinML& pins)
	{
		IMPORT_UT_CONTEXT();

    VERBOSE_CHECK(checkClose(pins, UTL_FAIL_VALUE,                    VI.GetInvalidMeasureValue(pins),    PRECISION));
    VERBOSE_CHECK(checkClose(pins, HCVI_MEASURE_DELAY_DEF,            VI.GetMeasureDelay(pins),           PRECISION));
    // VERBOSE_CHECK(checkClose(pins, HCVI_MEASURE_FILTER_FREQUENCY_DEF, VI.GetMeasureFilterFrequency(pins), PRECISION)); // TODO: Not supported yet, need to revisit after all measure driver update has been completed
    // VERBOSE_CHECK(checkEqual(pins, VI_FILTER_BYPASS,                  VI.GetMeasureFilterType(pins)));                 // TODO: Not supported yet, need to revisit after all measure driver update has been completed
    VERBOSE_CHECK(checkClose(pins, HCVI_MEASURE_IRANGE_DEF,           VI.GetMeasureIRange(pins),          PRECISION));
    VERBOSE_CHECK(checkEqual(pins, HCVI_MEASURE_MODE_DEF,             VI.GetMeasureMode(pins)));
    VERBOSE_CHECK(checkClose(pins, HCVI_MEASURE_SAMPLES_DEF,          VI.GetMeasureSamples(pins),         PRECISION));
    VERBOSE_CHECK(checkEqual(pins, HCVI_MEASURE_TYPE_DEF,             VI.GetMeasureType(pins)));
    VERBOSE_CHECK(checkClose(pins, HCVI_MEASURE_VRANGE_DEF,           VI.GetMeasureVRange(pins),          PRECISION));
    VERBOSE_CHECK(checkEqual(pins, HCVI_SAMPLES_AVG_COUNT_DEF,        VI.GetSamplesAverageCount(pins)));

    for (DefaultRegList defRegList : measurementRegDefValLists) {
      VERBOSE_CHECK(checkRegister(pins, defRegList.regName, defRegList.regNo, defRegList.regFieldTest));
    }
	}

  void CheckDefaultsAmmeterAndLoadCompensation(const PinML& pins)
	{
		IMPORT_UT_CONTEXT();

    VERBOSE_CHECK(checkEqual(pins, HCVI_AMMETERCOMPENSATION_STATE_DEF, VI.GetAmmeterCompensationState(pins)          ));
    VERBOSE_CHECK(checkClose(pins, HCVI_BANDWIDTH_DEF,                 VI.GetBandwidth(pins),               PRECISION));
    // TODO: Not supported yet, need to revisit if BandwidthV is implemented in the future.
    // VERBOSE_CHECK(checkClose(pins, HCVI_COMPENSATION_VCLOAD_DEF,       VI.GetCompensationVCload(pins),      PRECISION));
    // VERBOSE_CHECK(checkEqual(pins, VI_COMP_MIN_OVERSHOOT,              VI.GetCompensationVType(pins)                 ));

    for (DefaultRegList defRegList : ammeterAndLoadCompensationRegDefValLists) {
      VERBOSE_CHECK(checkRegister(pins, defRegList.regName, defRegList.regNo, defRegList.regFieldTest));
    }
	}
  
	void CheckDefaultsMiscellaneous(const PinML& pins)
	{
		IMPORT_UT_CONTEXT();

    VERBOSE_CHECK(checkEqual(pins, HCVI_AUTO_RAILS_STATE_DEF, VI.GetAutoRailsState(pins)          ));
    VERBOSE_CHECK(checkEqual(pins, HCVI_RAILS_MODE_DEF,       VI.GetRailsMode(pins)               ));
    VERBOSE_CHECK(checkClose(pins, HCVI_RAIL_VMAX_DEF,        VI.GetRailVmax(pins),      PRECISION));
    VERBOSE_CHECK(checkClose(pins, HCVI_RAIL_VMIN_DEF,        VI.GetRailVmin(pins),      PRECISION));
    VERBOSE_CHECK(checkClose(      HCVI_TIMEOUT_DEF,          VI.GetTimeout(),           PRECISION)); // TODO: Not supported yet, need to revisit after Timeout implementation.
    for (DefaultRegList defRegList : miscellaneousRegDefValLists) {
      VERBOSE_CHECK(checkRegister(pins, defRegList.regName, defRegList.regNo, defRegList.regFieldTest));
    }
	}

  void CheckDefaultsWaveform(const PinML& pins, const StringS& waveform)
	{
		IMPORT_UT_CONTEXT();

    // The value should be the same as when defining the waveform in SetNonDefaultsWaveform after VI.Initilize is called
    // Get the value from defined waveform parameters
    auto definedWf = (UTL_DSP_WAVEFORM *)UTL_WAVEFORM_MANAGER::GetVIInstance()->FindWaveform(waveform);
    FloatM const wfRangeM = definedWf->GetRange();
    FloatM const wfSampleRateM = definedWf->GetSampleRate();

    FloatM1D const wfRangeM1D(pins.GetNumPins(), wfRangeM);
    FloatM1D const wfSampleRateM1D(pins.GetNumPins(), wfSampleRateM);
    VERBOSE_CHECK(checkClose(pins, wfRangeM1D,      VI.GetWaveformRange(waveform, pins),      PRECISION));
    VERBOSE_CHECK(checkClose(pins, wfSampleRateM1D, VI.GetWaveformSampleRate(waveform, pins), PRECISION));

    for (DefaultRegList defRegList : waveformRegDefValLists) {
      VERBOSE_CHECK(checkRegister(pins, defRegList.regName, defRegList.regNo, defRegList.regFieldTest));
    }
  }

  //----------------------------------------------------------------------------
  // Check if measure need to be optimized.
  // Will return true if (SamplesAvgCount * 500ns) <= MeasureDelay <= ((SamplesAvgCount+1) * 500ns) and (SamplesCount * SamplesAverageCount) <= 4096
  //----------------------------------------------------------------------------
  bool WillMeasureAcquisitionBeOptimized(const double sampleCount, const double avgCount, const double delay)
  {
    if (avgCount * sampleCount <= 2048 && (delay - (avgCount + 1) * 500e-9) <= EPSILON && (delay - avgCount * 500e-9) >= 0) {
      return true;
    }
    return false;
  }

  //----------------------------------------------------------------------------
  // Calculate the time to wait for a measurement (capture acquisition) to complete.
  // shouldConsiderOptimization: If true, it will use WillMeasureAcquisitionBeOptimized() function to check if sampleCount and avgCount need to be optimized or not.
  //----------------------------------------------------------------------------
  double GetAcqTime(const double sampleCount, const double avgCount, const double delay, const bool shouldConsiderOptimization, bool printMsg = false)
  {
    double sampleCount_act = sampleCount;
    double avgCount_act    = avgCount;

    if (shouldConsiderOptimization && WillMeasureAcquisitionBeOptimized(sampleCount, avgCount, delay)) {
      sampleCount_act = 1;
      avgCount_act    = sampleCount * avgCount;
    }

    const double T_additional = 50e-6; // FW take up to an additional 50uS from the time of the last sample
    const double T_acq_ss = avgCount_act * 500e-9; // acquisition time for single samples
    const double T_s_period = std::max(T_acq_ss, delay); // delay between the start of samples
    double       calculated_time = 0.0;

    if (sampleCount_act == 1) {
      calculated_time = T_acq_ss + T_additional;
    } else {
      calculated_time = ((sampleCount_act - 1) * T_s_period + T_acq_ss) + T_additional;
    }

    if (printMsg && calculated_time > 3.0) {
      std::cout << "The capture is expected to take " << calculated_time << " seconds" << std::endl;
    }

    return calculated_time;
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
        reg.write(PHX_HCVI::SEG1::HCVI::ITRG_CSR_P, PHX_HCVI::SEG1::HCVI::ITRG_CSR_P_NUM_WE);
        for (int edx(0); edx < LTXC::PHX_HCVI::ITRG_CSR_DEPTH; ++edx) {
          std::cout << ", P" << (reg.read(PHX_HCVI::SEG1::HCVI::ITRG_CSR_P) & PHX_HCVI::SEG1::HCVI::ITRG_CSR_P_NUM);
          unsigned regVal(reg.read(PHX_HCVI::SEG1::HCVI::ITRG_CSR)); // separate line because ITRG_CSR_P auto-incr
          std::cout << ",0x" << std::hex << regVal << "," << std::dec << ((regVal & PHX_HCVI::SEG1::HCVI::ITRG_CSR_CTR)>>PHX_HCVI::SEG1::HCVI::ITRG_CSR_CTR_OFFSET);
        }
      }
      std::cout << std::endl;
    }
  }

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
        using LTXC::PHX_HCVI::SEG1::CPIN::EVRDBG;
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

  class Waveform {
  public:
    Waveform(const VIWaveformTypeS type, const StringS &name, const PinML &pins, double startLevel, double endLevel, const unsigned samples, const unsigned loopCount, double forceValue, double range, const double sampleRate, const VIForceTypeS forceType, VITriggerTypeS triggerType = EnumS<VI_TRIGGER_TYPE>(UTL_VOID_VALUE), StringS syncRef = "", const int gangFactor = 1)
      : type(type), name(name), pins(pins), startLevel(startLevel), endLevel(endLevel), samples(samples), loopCount(loopCount), forceValue(forceValue), range(range), sampleRate(sampleRate), forceType(forceType), triggerType(triggerType), syncRef(syncRef), multiplier((forceType == VI_FORCE_V) ? 1 : gangFactor),
        instrInfo(UTL_GetInternalPinML(pins).GetFilteredTesterBusResource().getFirstResourceItem().getInstrInfo())
    {
      if (multiplier == 0) {
        std::cout << "multiplier should not be zero" << std::endl;
      }
      startLevel *= multiplier;
      endLevel *= multiplier;
      forceValue *= multiplier;
      range *= multiplier;
    }

    ~Waveform() {};

    const StringS& getName() { return name; }
    const PinML&   getPins() { return pins; }
    const unsigned getSamples() const { return samples; }
    const unsigned getLoopCnt() const { return loopCount; }
    const double getRange() const { return range; }
    const double getSampleRate() const { return sampleRate; }
    const VI_FORCE_TYPE getForceType() const { return forceType; }
    const int getMultiplier() const { return multiplier; }
    const double getForceValue() const { return forceValue; }

    virtual double getTolerence(double expVal, double lsb) const {
      const static double precision(0.25);
      const double tolerence(expVal * precision);
      return (std::fabs(tolerence) > lsb * 10) ? tolerence : precision;
    }

    virtual std::string print() const {
      std::ostringstream stm;
      stm << "loopCnt," << loopCount << ", sampleRate," << sampleRate << ", wfRng," << range << ", " << forceType;
      return stm.str();
    }

    virtual unsigned getLoadedSize() const { return 0; }

    virtual FloatM1D generateData() const {
      static UTL_WAVEFORM_MANAGER* viWfMgr(UTL_WAVEFORM_MANAGER::GetVIInstance());
      return dynamic_cast<UTL_DSP_WAVEFORM*>(viWfMgr->FindWaveform(name))->GenerateData();
    }

    virtual void setup() {
      // setup force value/range and rails if needed
      const double minLevel(std::min(startLevel, endLevel));
      const double maxLevel(std::max(startLevel, endLevel));
      if (forceType == VI_FORCE_V && HCVI_VOLTAGE_MAX >= range && HCVI_VOLTAGE_MAX >= maxLevel && HCVI_VOLTAGE_MIN <= minLevel) {
        VERBOSE(VI.ForceV(pins, forceValue, range));
        // debug
        std::cout << "[dbg]  Waveform::setup ForceV: forceValue=" << forceValue << ", range=" << range << std::endl;
      }
      else if (forceType == VI_FORCE_I && HCVI_CURRENT_MAX * multiplier >= range && HCVI_CURRENT_MAX * multiplier >= maxLevel && HCVI_CURRENT_MIN * multiplier <= minLevel) {
        const bool isHCMode = (range > 5.0 * multiplier) || (range < -5.0 * multiplier);
        if (isHCMode) {
          VERBOSE(VI.ForceV(pins, 0.0));
          VERBOSE(VI.SetRailsV(pins, HCVI_RAILSV_HC_MAX, HCVI_RAILSV_HC_MIN, VI_RAILS_HIGH_CURRENT));
          VERBOSE(VI.SetClampsV(pins, HCVI_RAILSV_HC_MAX, HCVI_RAILSV_HC_MIN));
        }
        else {
          VERBOSE(VI.SetClampsV(pins, HCVI_CV_MAX_DEF, HCVI_CV_MIN_DEF));
        }
        VERBOSE(VI.SetMeasureVRange(pins, HCVI_MEASURE_VRANGE_DEF));
        VERBOSE(VI.ForceI(pins, forceValue, range));
      }
      else {
        std::cout << "Start or end values are not allowed to do force setup " << std::endl;
      }

      if (triggerType == VI_TRIGGER_START || triggerType == VI_TRIGGER_STEP) {
        VERBOSE(VI.ConnectSourceTrigger(pins, triggerType, syncRef));
      }

      define();
      VERBOSE(VI.SetWaveformRange(name, range));
      VERBOSE(VI.SetWaveformSampleRate(name, sampleRate));
      VERBOSE(VI.SetWaveformLoopCount(name, loopCount));
      load();
    }

    void select() { VERBOSE(VI.SelectWaveform(name, pins)); }
    void start() { VERBOSE(VI.Gate(pins, VI_GATE_ON)); VERBOSE(VI.StartWaveform(pins)); }
    void stop() {
      VERBOSE(VI.StopWaveform(pins));
      if (triggerType == VI_TRIGGER_START || triggerType == VI_TRIGGER_STEP) {
        VERBOSE(VI.DisconnectSourceTrigger(pins, triggerType));
      }
      if (forceType == VI_FORCE_I) {
        const bool isHCMode = (range > 5.0 * multiplier) || (range < -5.0 * multiplier);
        if (isHCMode) {
          VERBOSE(VI.ForceI(pins, 0.0));
          VERBOSE(VI.SetRailsV(pins, HCVI_RAILSV_BAL_MAX, HCVI_RAILSV_BAL_MIN, VI_RAILS_BALANCED));
          VERBOSE(VI.EnableAutomaticRails(pins));
        }
      }
    }
    void deleteWf() { VERBOSE(VI.DeleteWaveform(name)); }

    virtual double getAvgVal() const = 0;
    virtual void checkCache() {
      IMPORT_UT_CONTEXT();
      checkLevelCache();
      VERBOSE(CHECK_EQUAL(type, VI.GetWaveformType(name)));
      VERBOSE(CHECK_EQUAL(forceType, VI.GetWaveformForceType(name)));
      VERBOSE_CHECK(checkClose(pins, samples, VI.GetWaveformSamples(name), PRECISION));
      if (VI.GetWaveformLoopCount(name) != UTL_VOID) {
        VERBOSE(checkEqual(pins, loopCount, VI.GetWaveformLoopCount(name)));
      }
      if (VI.GetWaveformRange(name, pins) != UTL_VOID) {
        VERBOSE_CHECK(checkClose(pins, getRangeInfo(range, multiplier, forceType).dval * multiplier, VI.GetWaveformRange(name, pins), PRECISION));
      }
      if (VI.GetWaveformSampleRate(name, pins) != UTL_VOID) {
        VERBOSE_CHECK(checkClose(pins, (sampleRate == 0 ? HCVI_WF_SRATE_DEF : sampleRate), VI.GetWaveformSampleRate(name, pins), PRECISION));
      }
    }

    virtual void checkRegisterAfterPrepare(unsigned loadedSize) {
      IMPORT_UT_CONTEXT();

      VERBOSE_CHECK(checkRegister(pins, AWG_START_REG_NAME, AWG_START, {{AWG_START_VAL, AWG_START_VAL_OFFSET, getAwgStartRegVal() & AWG_START_VAL}}));
      VERBOSE_CHECK(checkRegister(pins, AWG_END_REG_NAME, AWG_END, {{AWG_END_VAL, AWG_END_VAL_OFFSET, getAwgEndRegVal() & AWG_END_VAL}}));
      VERBOSE_CHECK(checkRegister(pins, AWG_STEP_SZ_REG_NAME, AWG_STEP_SZ, {{AWG_STEP_SZ_VAL, AWG_STEP_SZ_VAL_OFFSET, getAwgStepSzRegVal()}}));
      VERBOSE_CHECK(checkRegister(pins, AWG_NUM_POINTS_REG_NAME, AWG_NUM_POINTS, {{AWG_NUM_POINTS_POINTS, AWG_NUM_POINTS_POINTS_OFFSET, getAwgNumPointsRegVal()}}));
      if (loopCount != 0) {
        VERBOSE_CHECK(checkRegister(pins, AWG_NUM_LOOPS_REG_NAME, AWG_NUM_LOOPS, {{AWG_NUM_LOOPS_LOOPS, AWG_NUM_LOOPS_LOOPS_OFFSET, loopCount}}));
      }
      if (triggerType != VI_TRIGGER_STEP) {
        VERBOSE_CHECK(checkRegister(pins, AWG_TRG_TIMER_REG_NAME, AWG_TRG_TIMER, {{AWG_TRG_TIMER_VAL, AWG_TRG_TIMER_VAL_OFFSET, getAwgTrgTimerRegVal()}}));
      }
      VERBOSE_CHECK(checkRegister(pins, AWG_CSR_REG_NAME, AWG_CSR, {
        {AWG_CSR_NUM_LOOPS_EN, AWG_CSR_NUM_LOOPS_EN_OFFSET, (loopCount == 0 ? 0U : 1U)},
        {AWG_CSR_TYPE, AWG_CSR_TYPE_OFFSET, getAwgCsrTypeRegVal()},
        {AWG_CSR_TR_SRC, AWG_CSR_TR_SRC_OFFSET, (triggerType == VI_TRIGGER_START ? 1U : triggerType == VI_TRIGGER_STEP ? 2U : 0U)},
      }));
    }

    void checkRegisterAfterPrepare() { checkRegisterAfterPrepare(0); }

    virtual void checkRegisterAfterStart() {
      IMPORT_UT_CONTEXT();
      VERBOSE_CHECK(checkRegister(pins, AWG_CSR_REG_NAME, AWG_CSR, {
        {AWG_CSR_ARM, AWG_CSR_ARM_OFFSET, 1}, // 1: ready to start
        {AWG_CSR_RUN, AWG_CSR_RUN_OFFSET, triggerType == EnumS<VI_TRIGGER_TYPE>(UTL_VOID_VALUE) ? 1U : 0U}
      }));
    }

    virtual void checkRegisterAfterStop() {
      IMPORT_UT_CONTEXT();
      VERBOSE_CHECK(checkRegister(pins, AWG_CSR_REG_NAME, AWG_CSR, {{AWG_CSR_RUN, AWG_CSR_RUN_OFFSET, 0}})); // 0: AWG has not been started
    }

    virtual void checkCpuTriggerResult(const FloatM2D& resultM2D, const double lsb) {
      IMPORT_UT_CONTEXT();
      const int numPins(pins.GetNumPins());
      const unsigned samples(resultM2D.GetSize(1));
      const SITE activeSite(ActiveSites.Begin().GetValue());
      const double expVal(getAvgVal());
      FloatM1D resultM1D(numPins);
      for (int i(0); i < numPins; ++i) {
        double avgVal(0.0);
        for (int j(0); j < samples; ++j) {
          avgVal += resultM2D[i][j][activeSite];
        }
        resultM1D.SetValue(i, avgVal / samples);
      }
      VERBOSE_CHECK_CLOSE(pins, expVal, resultM1D, getTolerence(expVal, lsb));

      // DUMP(pins, resultM2D);
    }

  protected:
    const VIWaveformTypeS type;
    const StringS name;
    const PinML pins;
    const unsigned samples;
    const unsigned loopCount;
    const double sampleRate;
    const VIForceTypeS forceType;
    const int multiplier;
    double startLevel;
    double endLevel;
    double forceValue;
    double range;
    const VITriggerTypeS triggerType;
    const StringS syncRef;
    const Core::InstrumentInfo &instrInfo;

    void debug() const {
      std::cout << "[debug] Waveform::debug"
        ", type," << type <<
        ", name," << name <<
        ", pins," << pins <<
        ", samples," << samples <<
        ", loopCount," << loopCount <<
        ", sampleRate," << sampleRate <<
        ", forceType," << forceType <<
        ", multiplier," << multiplier <<
        ", startLevel," << startLevel <<
        ", endLevel," << endLevel <<
        ", forceValue," << forceValue <<
        ", range," << range << "\n";
    }

    virtual void define() const = 0;
    virtual void checkLevelCache() const = 0;
    virtual unsigned getAwgStepSzRegVal() const = 0;
    virtual unsigned getAwgNumPointsRegVal() const = 0;

    void load() {
      VERBOSE(VI.LoadWaveform(name));
    }

    // used for CH_FDAC_F_DATA and AWG_RAMDAT_VAL
    unsigned d2uFDAC(double fval, Cosmos::ConstArrayOfDouble const &calCoeff, double fullLsb) const
    {
      const double halfLsb = fullLsb / 2.0;
      double fact(fval);
      double val(calCoeff[Core::InstrCal::COEFF_C0] + calCoeff[Core::InstrCal::COEFF_C1] * fact);
      // TODO: need review
      // fact *= fval;
      // if (calCoeff[Core::InstrCal::COEFF_C2]) {
      //   val += calCoeff[Core::InstrCal::COEFF_C2] * fact;
      // }
      // fact *= fval;
      // if (calCoeff[Core::InstrCal::COEFF_C3]) {
      //   val += calCoeff[Core::InstrCal::COEFF_C3] * fact;
      // }
      val = (val + halfLsb) / fullLsb;
      return static_cast<unsigned>(static_cast<int>(val + CH_FDAC_F_DATA_ZERO));
    }

    unsigned int encodeAwgVal(double val, int calIdx, double lsb) const
    {
      const HCVICalData &calData(HCVICalData::reference(instrInfo, Core::InstrCal::READONLY_CAL));
      const Core::InstrCal::DArray &coeff(forceType == VI_FORCE_V ? calData.dac.fv : calData.dac.fi);
      const Cosmos::ConstArrayOfDouble &calCoeff(calData.useDefaults[forceType == VI_FORCE_V ? HCVICalData::HCVI_FV : HCVICalData::HCVI_FI] ? coeff.getDefault() : coeff.getElement()[calIdx][0].getDArray());
      return d2uFDAC(val, calCoeff, lsb);
    }

    unsigned getAwgStartRegVal() const {
      double start = startLevel / multiplier;
      const RangeInfo &rangeInfo(getRangeInfo(range, multiplier, forceType));
      const unsigned val = encodeAwgVal(start, rangeInfo.calIdx, rangeInfo.lsb);
      return val;
    }

    unsigned getAwgEndRegVal() const {
      double end = endLevel / multiplier;
      const RangeInfo &rangeInfo(getRangeInfo(range, multiplier, forceType));
      return encodeAwgVal(end, rangeInfo.calIdx, rangeInfo.lsb);
    }

    unsigned getAwgTrgTimerRegVal() const {
      double sr = sampleRate;
      if (sr == 0) {
        sr = HCVI_WF_SRATE_DEF;
      }
      else if (sr < HCVI_WF_SRATE_MIN) {
        sr = HCVI_WF_SRATE_MIN; // ~2.98Hz
      }
      else if (sr > HCVI_WF_SRATE_MAX) {
        sr = HCVI_WF_SRATE_MAX; // 250Khz
      }
      return (unsigned)round(((1 / sr) - AWG_TRG_TIMER_VAL_MIN) / AWG_TRG_TIMER_VAL_LSB) << AWG_TRG_TIMER_VAL_OFFSET;
    }

    unsigned getAwgCsrTypeRegVal() const {
      switch (type) {
      case VI_WAVEFORM_RAMP:
        return 0; // 00
      case VI_WAVEFORM_SINE:
        return 1; // 01
      case VI_WAVEFORM_ARBITRARY:
        return 2; // 10
      case VI_WAVEFORM_TRIANGLE:
        return 3; // 11
      default:
        return 0;
      }
    }
  };

  class RampWaveform : public Waveform {
  public:
    RampWaveform(const StringS &name, const PinML &pins, double startLevel, double stopLevel, const unsigned samples, const unsigned loopCount, double forceValue, double range, const double sampleRate, const VIForceTypeS forceType, VITriggerTypeS triggerType = EnumS<VI_TRIGGER_TYPE>(UTL_VOID_VALUE), StringS syncRef = "", const int gangFactor = 1)
      : Waveform(VI_WAVEFORM_RAMP, name, pins, startLevel, stopLevel, samples, loopCount, forceValue, range, sampleRate, forceType, triggerType, syncRef, gangFactor) {}

    double getAvgVal() const override {
      return (startLevel + endLevel) / 2;
    }

  protected:
    void define() const override {
      VERBOSE(VI.DefineRampWaveform(name, pins, startLevel, endLevel, samples, forceType));
    }

    void checkLevelCache() const override {
      IMPORT_UT_CONTEXT();
      VERBOSE_CHECK(checkClose(pins, startLevel, VI.GetRampWaveformStartLevel(name), PRECISION));
      VERBOSE_CHECK(checkClose(pins, endLevel,   VI.GetRampWaveformStopLevel(name),  PRECISION));
    }

    unsigned getAwgStepSzRegVal() const override {
      const double start = startLevel / multiplier;
      const double end   = endLevel   / multiplier;
      const RangeInfo &rangeInfo(getRangeInfo(range, multiplier, forceType));
      return encodeAwgVal((end - start) / (samples - 1), rangeInfo.calIdx, rangeInfo.lsb / std::pow(2, 16));
    }

    unsigned getAwgNumPointsRegVal() const override {
      return samples;
    }

    std::string print() const override {
      std::ostringstream stm;
      stm << VIWaveformTypeS(VI_WAVEFORM_RAMP) << ", wfName," << name << ", startLevel," << startLevel << ", endLevel," << endLevel << ", samples," << samples << ", " << Waveform::print();
      return stm.str();
    }
  };

  class TriangleWaveform : public Waveform {
  public:
    TriangleWaveform(const StringS &name, const PinML &pins, const double startLevel, const double peakLevel, const unsigned samples, const unsigned loopCount, const double forceValue, const double range, const double sampleRate, const VIForceTypeS forceType, VITriggerTypeS triggerType = EnumS<VI_TRIGGER_TYPE>(UTL_VOID_VALUE), StringS syncRef = "", const int gangFactor = 1)
      : Waveform(VI_WAVEFORM_TRIANGLE, name, pins, startLevel, peakLevel, samples, loopCount, forceValue, range, sampleRate, forceType, triggerType, syncRef, gangFactor) {}

    double getAvgVal() const override {
      return (startLevel + endLevel) / 2;
    }

  protected:
    void define() const {
      VERBOSE(VI.DefineTriangleWaveform(name, pins, startLevel, endLevel, samples, forceType));
    }

    void checkLevelCache() const {
      IMPORT_UT_CONTEXT();
      VERBOSE_CHECK_CLOSE(pins, startLevel, VI.GetTriangleWaveformStartLevel(name), PRECISION);
      VERBOSE_CHECK_CLOSE(pins, endLevel, VI.GetTriangleWaveformPeakLevel(name), PRECISION);
    }

    unsigned getAwgStepSzRegVal() const {
      const double start = startLevel / multiplier;
      const double end = endLevel / multiplier;
      const RangeInfo &rangeInfo(getRangeInfo(range, multiplier, forceType));
      return encodeAwgVal((end - start) / (samples / 2), rangeInfo.calIdx, rangeInfo.lsb / std::pow(2, 16));
    }

    unsigned getAwgNumPointsRegVal() const {
      return round(samples / 2);
    }

    std::string print() const override {
      std::ostringstream stm;
      stm << VIWaveformTypeS(VI_WAVEFORM_TRIANGLE) << ", wfName," << name << ", startLevel," << startLevel << ", peakLevel," << endLevel << ", samples," << samples << ", " << Waveform::print();
      return stm.str();
    }
  };

  class ArbitraryWaveform : public Waveform {
  public:
    struct WFData {
      unsigned getSize() const { return vals.size(); }

      void multiply(int multiplier) {
        const unsigned numData(vals.size());
        for (unsigned i(0); i < numData; ++i) {
          vals[i] *= multiplier;
        }

        min *= multiplier;
        max *= multiplier;
      }

      std::vector<double> vals;
      double min;
      double max;
    };

    ArbitraryWaveform(const StringS &name, const PinML &pins, const WFData &data, const unsigned samples, const unsigned loopCount, double forceValue, double range, const double sampleRate, const VIForceTypeS forceType, VITriggerTypeS triggerType = EnumS<VI_TRIGGER_TYPE>(UTL_VOID_VALUE), StringS syncRef = "", const int gangFactor = 1)
      : Waveform(VI_WAVEFORM_ARBITRARY, name, pins, 0, data.getSize(), data.getSize(), loopCount, forceValue, range, sampleRate, forceType, triggerType, syncRef, gangFactor), data(data) {
      if (multiplier == 0) {
        std::cout << "multiplier should not be zero" << std::endl;
      }

      // overwrite, different definition when using arbi wf
      startLevel = 0;
      endLevel = samples;

      if (multiplier > 1) {
        this->data.multiply(multiplier);
      }
    }

    virtual unsigned getLoadedSize() const override { return data.getSize(); }

    virtual FloatM1D generateData() const override {
      const unsigned size = data.getSize();
      const std::vector<double> &vals(data.vals);
      FloatS1D wfData(size, 0);
      for (unsigned i(0); i < size; ++i) {
        wfData[i] = vals[i];
      }
      return wfData;
    }

    std::string print() const override {
      std::ostringstream stm;
      stm << VIWaveformTypeS(VI_WAVEFORM_ARBITRARY) << ", wfName," << name << ", samples," << samples << ", " << Waveform::print();
      return stm.str();
    }

    const std::vector<double> &getData() const { return data.vals; }

    virtual void setup() {
      const double minLevel(data.min);
      const double maxLevel(data.max);
      if (forceType == VI_FORCE_V && HCVI_VOLTAGE_MAX >= range && HCVI_VOLTAGE_MAX >= maxLevel && HCVI_VOLTAGE_MIN <= minLevel) {
        VERBOSE(VI.ForceV(pins, forceValue, range));
      }
      else if (forceType == VI_FORCE_I && HCVI_CURRENT_MAX * multiplier >= range && HCVI_CURRENT_MAX * multiplier >= maxLevel && HCVI_CURRENT_MIN * multiplier <= minLevel) {
        const bool isHCMode = (range > 5.0 * multiplier) || (range < -5.0 * multiplier);
        if (isHCMode) {
          VERBOSE(VI.ForceV(pins, 0.0));
          VERBOSE(VI.SetRailsV(pins, HCVI_RAILSV_HC_MAX, HCVI_RAILSV_HC_MIN, VI_RAILS_HIGH_CURRENT));
          VERBOSE(VI.SetClampsV(pins, HCVI_RAILSV_HC_MAX, HCVI_RAILSV_HC_MIN));
        }
        else {
          VERBOSE(VI.SetClampsV(pins, HCVI_CV_MAX_DEF, HCVI_CV_MIN_DEF));
        }
        VERBOSE(VI.SetMeasureVRange(pins, HCVI_MEASURE_VRANGE_DEF));
        VERBOSE(VI.ForceI(pins, forceValue, range));
      }
      else {
        std::cout << "Start or end values are not allowed to do force setup " << std::endl;
      }

      if (triggerType == VI_TRIGGER_START || triggerType == VI_TRIGGER_STEP) {
        VERBOSE(VI.ConnectSourceTrigger(pins, triggerType, syncRef));
      }

      define();
      VERBOSE(VI.SetWaveformRange(name, range));
      VERBOSE(VI.SetWaveformSampleRate(name, sampleRate));
      VERBOSE(VI.SetWaveformLoopCount(name, loopCount));

      const unsigned size = data.getSize();
      const std::vector<double> &vals(data.vals);
      FloatS1D wfData(size, 0);
      for (unsigned i(0); i < size; ++i) {
        wfData[i] = vals[i];
      }

      VERBOSE(VI.LoadWaveform(name, FloatM1D(wfData)));
    }

    virtual void checkRegisterAfterPrepare(unsigned loadedSize) override {
      IMPORT_UT_CONTEXT();
      VERBOSE_CHECK(checkRegister(pins, AWG_START_REG_NAME, AWG_START, {{AWG_START_VAL, AWG_START_VAL_OFFSET, loadedSize & AWG_START_VAL}}));
      VERBOSE_CHECK(checkRegister(pins, AWG_END_REG_NAME, AWG_END, {{AWG_END_VAL, AWG_END_VAL_OFFSET, (loadedSize + data.getSize() - 1) & AWG_END_VAL}}));
      // AWG_NUM_POINTS is ignored for arbitrary waveforms.
      if (loopCount != 0) {
        VERBOSE_CHECK(checkRegister(pins, AWG_NUM_LOOPS_REG_NAME, AWG_NUM_LOOPS, {{AWG_NUM_LOOPS_LOOPS, AWG_NUM_LOOPS_LOOPS_OFFSET, loopCount}}));
      }
      if (triggerType != VI_TRIGGER_STEP) {
        VERBOSE_CHECK(checkRegister(pins, AWG_TRG_TIMER_REG_NAME, AWG_TRG_TIMER, {{AWG_TRG_TIMER_VAL, AWG_TRG_TIMER_VAL_OFFSET, getAwgTrgTimerRegVal()}}));
      }
      VERBOSE_CHECK(checkRegister(pins, AWG_CSR_REG_NAME, AWG_CSR, {
        {AWG_CSR_NUM_LOOPS_EN, AWG_CSR_NUM_LOOPS_EN_OFFSET, (loopCount == 0 ? 0U : 1U)},
        {AWG_CSR_TYPE, AWG_CSR_TYPE_OFFSET, getAwgCsrTypeRegVal()},
        {AWG_CSR_TR_SRC, AWG_CSR_TR_SRC_OFFSET, (triggerType == VI_TRIGGER_START ? 1U : triggerType == VI_TRIGGER_STEP ? 2U : 0U)} // 0:cpu trigger
      }));
    }

    double getAvgVal() const override {
      double avgVal(0.0);
      const unsigned size = data.getSize();
      const std::vector<double> &vals(data.vals);
      for (unsigned i(0); i < size; ++i) {
        avgVal += vals[i];
      }
      return avgVal / size;
    }

  protected:
    virtual void define() const {
      VERBOSE(VI.DefineWaveform(name, pins, forceType));
    }

    void checkLevelCache() const {}
    unsigned getAwgStepSzRegVal() const { return 1; }
    unsigned getAwgNumPointsRegVal() const { return data.getSize(); };

  private:
    WFData data;
  };

  class SineWaveform : public Waveform {
  public:
    SineWaveform(const StringS &name, const PinML &pins, const double amplitude, const double offset, const double frequency, const double phase, const unsigned samples, const unsigned loopCount, double forceValue, double range, const VIForceTypeS forceType, VITriggerTypeS triggerType = EnumS<VI_TRIGGER_TYPE>(UTL_VOID_VALUE), StringS syncRef = "", const int gangFactor = 1)
      : Waveform(VI_WAVEFORM_SINE, name, pins, 0, 1023, samples, loopCount, forceValue, range, frequency * samples, forceType, triggerType, syncRef, gangFactor), amplitude(amplitude * gangFactor), offset(offset * gangFactor), frequency(frequency), phase(phase)
    {}

    double getAvgVal() const override {
      return offset;
    }

    virtual unsigned getLoadedSize() const override {
      return isArbitrary() ? samples : 0; // 0 means using built-in table
    }

    virtual void setup() {
      const double posLevel = offset + amplitude;
      const double negLevel = offset - amplitude;
      const double minLevel(std::min(posLevel, negLevel));
      const double maxLevel(std::max(posLevel, negLevel));
      if (forceType == VI_FORCE_V && HCVI_VOLTAGE_MAX >= range && HCVI_VOLTAGE_MAX >= maxLevel && HCVI_VOLTAGE_MIN <= minLevel) {
        VERBOSE(VI.ForceV(pins, forceValue, range));
      }
      else if (forceType == VI_FORCE_I && HCVI_CURRENT_MAX * multiplier >= range && HCVI_CURRENT_MAX * multiplier >= maxLevel && HCVI_CURRENT_MIN * multiplier <= minLevel) {
        const bool isHCMode = (range > 5.0 * multiplier) || (range < -5.0 * multiplier);
        if (isHCMode) {
          VERBOSE(VI.ForceV(pins, 0.0));
          VERBOSE(VI.SetRailsV(pins, HCVI_RAILSV_HC_MAX, HCVI_RAILSV_HC_MIN, VI_RAILS_HIGH_CURRENT));
          VERBOSE(VI.SetClampsV(pins, HCVI_RAILSV_HC_MAX, HCVI_RAILSV_HC_MIN));
        }
        else {
          VERBOSE(VI.SetClampsV(pins, HCVI_CV_MAX_DEF, HCVI_CV_MIN_DEF));
        }
        VERBOSE(VI.SetMeasureVRange(pins, HCVI_MEASURE_VRANGE_DEF));
        VERBOSE(VI.ForceI(pins, forceValue, range));
      }
      else {
        std::cout << "Start or end values are not allowed to do force setup " << std::endl;
      }

      define();
      VERBOSE(VI.SetWaveformRange(name, range));
      VERBOSE(VI.SetWaveformSampleRate(name, sampleRate));
      VERBOSE(VI.SetWaveformLoopCount(name, loopCount));
      load();
    }

  protected:
    void define() const {
      VERBOSE(VI.DefineSineWaveform(name, pins, amplitude, offset, frequency, phase, samples, forceType));
    }

    bool isArbitrary() const {
      const bool useTable = (samples >= 4) && (samples <= HCVI_SINE_WAVEFORM_SAMPLES) && (HCVI_SINE_WAVEFORM_SAMPLES % samples == 0);
      return (offset != 0.0) || (!useTable);
    }

    virtual void checkRegisterAfterPrepare(unsigned loadedSize) override {
      IMPORT_UT_CONTEXT();

      auto amp2RegVal = [] (double amplitude, double range, VI_FORCE_TYPE forceType, int multiplier) -> unsigned {
        const RangeInfo &rangeInfo(getRangeInfo(range, multiplier, forceType));
        const double fullScale = rangeInfo.fullScale;
        const double dVal = (fullScale == 0.0) ? 0.0 : (0x10000 * (amplitude / multiplier / fullScale));
        const unsigned iVal = static_cast<unsigned>(static_cast<int>(dVal));
        return iVal;
      };

      if (isArbitrary()) {
        VERBOSE_CHECK(checkRegister(pins, AWG_START_REG_NAME, AWG_START, {{AWG_START_VAL, AWG_START_VAL_OFFSET, loadedSize & AWG_START_VAL}}));
        VERBOSE_CHECK(checkRegister(pins, AWG_END_REG_NAME, AWG_END, {{AWG_END_VAL, AWG_END_VAL_OFFSET, (loadedSize + samples - 1) & AWG_END_VAL}}));
        VERBOSE_CHECK(checkRegister(pins, AWG_STEP_SZ_REG_NAME, AWG_STEP_SZ, {{AWG_STEP_SZ_VAL, AWG_STEP_SZ_VAL_OFFSET, 1}}));
        VERBOSE_CHECK(checkRegister(pins, AWG_NUM_POINTS_REG_NAME, AWG_NUM_POINTS, {{AWG_NUM_POINTS_POINTS, AWG_NUM_POINTS_POINTS_OFFSET, getAwgNumPointsRegVal()}}));
        if (loopCount != 0) {
          VERBOSE_CHECK(checkRegister(pins, AWG_NUM_LOOPS_REG_NAME, AWG_NUM_LOOPS, {{AWG_NUM_LOOPS_LOOPS, AWG_NUM_LOOPS_LOOPS_OFFSET, loopCount}}));
        }
        VERBOSE_CHECK(checkRegister(pins, AWG_CSR_REG_NAME, AWG_CSR, {{AWG_CSR_NUM_LOOPS_EN, AWG_CSR_NUM_LOOPS_EN_OFFSET, loopCount == 0 ? 0U : 1U}}));
        VERBOSE_CHECK(checkRegister(pins, AWG_CSR_REG_NAME, AWG_CSR, {{AWG_CSR_TYPE, AWG_CSR_TYPE_OFFSET, 2}}));
      }
      else {
        const int awgStart = [] (double phase, unsigned length) -> int {
            constexpr double PI(M_PI);
            return static_cast<unsigned>(static_cast<int>(phase * length / (2 * PI)));
          } (phase, HCVI_SINE_WAVEFORM_SAMPLES);

        VERBOSE_CHECK(checkRegister(pins, AWG_START_REG_NAME, AWG_START, {{AWG_START_VAL, AWG_START_VAL_OFFSET, awgStart & AWG_START_VAL}}));
        VERBOSE_CHECK(checkRegister(pins, AWG_END_REG_NAME, AWG_END, {{AWG_END_VAL, AWG_END_VAL_OFFSET, HCVI_SINE_WAVEFORM_INDEX_DEF & AWG_END_VAL}}));
        VERBOSE_CHECK(checkRegister(pins, AWG_STEP_SZ_REG_NAME, AWG_STEP_SZ, {{AWG_STEP_SZ_VAL, AWG_STEP_SZ_VAL_OFFSET, HCVI_SINE_WAVEFORM_SAMPLES / samples}}));
        VERBOSE_CHECK(checkRegister(pins, AWG_NUM_POINTS_REG_NAME, AWG_NUM_POINTS, {{AWG_NUM_POINTS_POINTS, AWG_NUM_POINTS_POINTS_OFFSET, getAwgNumPointsRegVal()}}));
        VERBOSE_CHECK(checkRegister(pins, AWG_AMPL_REG_NAME, AWG_AMPL, {{AWG_AMPL_VAL, AWG_AMPL_VAL_OFFSET, amp2RegVal(amplitude, range, forceType, multiplier)}}));
        if (loopCount != 0) {
          VERBOSE_CHECK(checkRegister(pins, AWG_NUM_LOOPS_REG_NAME, AWG_NUM_LOOPS, {{AWG_NUM_LOOPS_LOOPS, AWG_NUM_LOOPS_LOOPS_OFFSET, loopCount}}));
        }
        VERBOSE_CHECK(checkRegister(pins, AWG_CSR_REG_NAME, AWG_CSR, {{AWG_CSR_NUM_LOOPS_EN, AWG_CSR_NUM_LOOPS_EN_OFFSET, loopCount == 0 ? 0U : 1U}}));
        VERBOSE_CHECK(checkRegister(pins, AWG_CSR_REG_NAME, AWG_CSR, {{AWG_CSR_TYPE, AWG_CSR_TYPE_OFFSET, getAwgCsrTypeRegVal()}}));
      }

      if (triggerType != VI_TRIGGER_STEP) {
        VERBOSE_CHECK(checkRegister(pins, AWG_TRG_TIMER_REG_NAME, AWG_TRG_TIMER, {{AWG_TRG_TIMER_VAL, AWG_TRG_TIMER_VAL_OFFSET, getAwgTrgTimerRegVal()}}));
      }
      VERBOSE_CHECK(checkRegister(pins, AWG_CSR_REG_NAME, AWG_CSR, {{AWG_CSR_TR_SRC, AWG_CSR_TR_SRC_OFFSET, (triggerType == VI_TRIGGER_START ? 1U : triggerType == VI_TRIGGER_STEP ? 2U : 0U)}})); // 0:cpu trigger
      VERBOSE_CHECK(checkRegister(pins, AWG_NUM_POINTS_REG_NAME, AWG_NUM_POINTS, {{AWG_NUM_POINTS_POINTS, AWG_NUM_POINTS_POINTS_OFFSET, getAwgNumPointsRegVal()}}));
    }

    void checkLevelCache() const {}
    unsigned getAwgStepSzRegVal() const { return 1; }
    unsigned getAwgNumPointsRegVal() const {
      return samples;
    }

    void debug() const {
      Waveform::debug();
      std::cout << "[debug] SineWaveform::debug"
        ", amplitude," << amplitude <<
        ", offset," << offset <<
        ", frequency," << frequency <<
        ", phase," << phase << "\n";
    }

    std::string print() const override {
      std::ostringstream stm;
      stm << VIWaveformTypeS(VI_WAVEFORM_SINE) << ", wfName," << name << ", amplitude," << amplitude << ", offset," << offset << ", frequency," << frequency << ", phase," << phase << ", samples," << samples << ", " << Waveform::print();
      return stm.str();
    }

  private:
    double amplitude;
    double offset;
    double frequency;
    double phase;
  };

  class SiteSetRestore
  {
  public:
    SiteSetRestore(Sites site) {
      SavedSites = ActiveSites;
      RunTime.SetActiveSites(site);
      VERBOSE_TEXT(std::cout << "SiteSetRestore " << site << std::endl);
    }

    ~SiteSetRestore() {
      RunTime.SetActiveSites(SavedSites);
      VERBOSE_TEXT(std::cout << "~SiteSetRestore " << SavedSites << std::endl);
    }

  private:
    Sites SavedSites;
  };
}

#undef PrintTestName // use local newer one taking in bool
#define PrintTestName(doNotSkipFlag) \
  LTXC::UT_DEBUG::PrologueEpilogue prologueEpilogue(__FILE__, __LINE__, __CLASS_NAME__, doNotSkipFlag); \
  if (!prologueEpilogue.mEnabled) return;
