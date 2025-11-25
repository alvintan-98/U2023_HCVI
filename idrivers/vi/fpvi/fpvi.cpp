/*************************************************************************\
* (c) Copyright 2023-2024, Cohu Inc.                                      *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in writing *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.  All Rights Reserved.               *
\*************************************************************************/

#include "fpvi.h"
#include <bitset>
#include <cmath>
//#include <map>
#include <memory>
#include <unordered_map>
#include <type_traits>
#include "UTLConnectionManager.h"
#include "fpviCompensationMap.h"
#include "config/infrastructures/PhxInfrastruc/databus/CpiStatusPoolerSupport.h"
#include "config/phx_fpvi/FPVI_MatrixDefines.h"
#include "config/phx_fpvi/FPVIGlobals.h"
#include "config/xseries_qfvi/QFVIGlobals.h"
#include "cosmlib/time/MicroSecDelay.h"
#include "dev/UTLDriverSupport.h"
#include "dev/UTLLevelsDriverSupport.h"
#include "dev/UTLDataSeqManager.h"
#include "instrument_generic/generic/Instrument.h"
#include "instrument_generic/generic/InstrumentBusSM.h"
#include "instrument_generic/i2c/I2cBus.h"
#include "matrix/fpvi_mtx/fpvi_mtx.h"
#include "target_name.h" // for BUILD_ID
#include "testerbus/manager/ThreadInfo.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/manager/InstrumentTable.h"
#include "testerbus/resource/ResourceMemory.h"
#include "testerbus/resource/InstrItemRsrcIter.h"
#include "testerbus/resource/RsrcItemIter.h"
#include "testerbus/resource/SiteHelper.h"
#include "testerbus/resource/SitelessHwResource.h"
#include "testerbus/resource/SlotRsrcIter.h"
//#include "utl_PinML.h"
#include "XDB/Phoenix/derived/registers/PHX_FPVI.h"
#include "BaseObjSupport.h"
#include "Qfvi/QfviIDriver.h"
#include "Qfvi/QfviBoardEnums.h"
#include "cosmlib/time/CpuTickTime.h"
#include "BasicTable.h"
#include "fpviGDT.h"

//#define FPVI_DEBUG
//#define FPVI_DEBUG_TIME_CONN
//#define FPVI_DEBUG_TIME_CI
//#define FPVI_DO_PROFILE

//#include "cosmlib/autolog/AutoLog.h"
#ifdef FPVI_DEBUG_TIME_CONN
#define DO_TIME_CONN(text)  text
#else
#define DO_TIME_CONN(text)
#endif
#ifdef FPVI_DEBUG_TIME_CI
#define DO_TIME_CI(text)  text
#else
#define DO_TIME_CI(text)
#endif

#ifdef FPVI_DO_PROFILE
#define DO_PROFILE(text)  text
#else
#define DO_PROFILE(text)
#endif

using namespace LTXC;
using namespace LTXC::PHX_FPVI;
using namespace LTXC::PHX_FPVI::SEG1;
using namespace LTXC::PHX_FPVI::SEG1::FPVI;

using FPVI_MATRIX_PR_STATE = UTL_PROPERTY_ENUM_PM1D<MATRIX_PATH>;

namespace {
  constexpr double TOLERANCE(0.999);
  constexpr int    FPVI_MAX_REPORT_ERROR_COUNT(9);
  constexpr int    FPVI_PAIRED_CHANNEL_OFFSET(4); // CH[n] <-> CH[n+4]
  constexpr int    FPVI_PAIRED_CHANNEL_INSTANCE_OFFSET(FPVI_PAIRED_CHANNEL_OFFSET * NUM_RESOURCES_PER_CHANNEL_FPVI); // inst offset = chan offset * resource per chan
  constexpr unsigned FPVI_MEASURE_SAMPLES_MIN(1);
  constexpr unsigned FPVI_MEASURE_SAMPLES_MAX(8192);
  constexpr unsigned FPVI_MEASURE_SAMPLES_DEF(FPVI_MEASURE_SAMPLES_MIN);
  constexpr unsigned SET_MEASURE_DELAY(25e-6);
  constexpr unsigned FPVI_SAMPLE_PERIOD_MIN_HW(110); // mininum sample period hw reg value (offset)
  constexpr double FPVI_SAMPLE_PERIOD_LSB(30.0e-9); // 1/(100MHz/3) = 30.0ns
  constexpr double FPVI_SAMPLE_PERIOD_MIN(FPVI_SAMPLE_PERIOD_LSB * (FPVI_SAMPLE_PERIOD_MIN_HW + 0)); // min value (110 + 0x0) * 30.0ns = 3.3us
  constexpr double FPVI_SAMPLE_PERIOD_MAX(FPVI_SAMPLE_PERIOD_LSB * (FPVI_SAMPLE_PERIOD_MIN_HW + CH_MDLY_INTERVAL)); // max value (110 + 0x7FFF) * 30.0ns = 986.31us
  constexpr double FPVI_SAMPLE_PERIOD_MAX_QFVI(QFVI_SAMPLE_PERIOD_MAXIMUM); // Erroneously calculated as 0x1001d*30.0ns=1.96695ms in QFVI (SPR176183), keeping to maintain VI.SetMeasureDelay() behavior
  constexpr double FPVI_SAMPLE_PERIOD_DEF(FPVI_SAMPLE_PERIOD_MIN);

  constexpr double FPVI_RIPPLE_GAIN_DEF(1.0);
  constexpr double FPVI_MEASURE_FILTER_FREQUENCY_DEF(20e3);

  constexpr int FPVI_SET_CH_CTL_DELAY_US(5);
  constexpr int FPVI_SET_MEASV_RANGE_DELAY_US(15);
  constexpr int FPVI_SET_MEASURE_DELAY_US(20);
  constexpr int FPVI_SMTX_RLY_USTIMEOUT(8000); // smart relays busy status poller timeout

  //register value
  constexpr unsigned MEAS_GATE_GATE_ON_MODE_SYNC_TRG(2);
  constexpr unsigned MSMPL_REQ_ARM_VAL(MSMPL_REQ_ARM_WE | (MSMPL_REQ_ARM & (0x1 << MSMPL_REQ_ARM_OFFSET)));
  constexpr unsigned CH_GATE_OFF_G_OFF_MODE_HIZ(2);
  constexpr unsigned CH_GATE_OFF_G_OFF_MODE_LOZ(0);
  constexpr unsigned CH_GATE_OFF_MEAS_TYPE_SEL_MV(0);
  constexpr unsigned CH_GATE_OFF_MEAS_TYPE_SEL_MI(1);
  constexpr unsigned CH_MMODE_MEAS_MODE_CPU(0);
  constexpr unsigned CH_MMODE_MEAS_MODE_START(2);
  constexpr unsigned CH_MMODE_MEAS_MODE_STEP(3);
  constexpr unsigned CH_MMODE_FILTER_DIR_FILTER_OUT(1);
  constexpr unsigned CH_MMODE_FILTER_DIR_FILTER_IN(0);
  constexpr unsigned AWG_CSR_TR_SRC_EXT_TRG(1);
  constexpr unsigned AWG_CSR_TR_SRC_EXT_TRG_STEP(1);
  constexpr unsigned CH_CSR2_MOD_IN_RLY_CLOSE(1);
  constexpr unsigned CH_CSR2_PULSE_MODE_CONTINUOUS(0);
  constexpr unsigned CH_GDAC_G_DATA_DEF(0x8000); // This is the default value of GDAC without calibration data.
  constexpr unsigned CH_CSR1_MEAS_ERR_CLR(1);
  constexpr unsigned CH_CSR1_WDOG_ERR_CLR(1);
  constexpr unsigned CH_CSR1_CLAMP_ERR_NEG(2);
  constexpr unsigned CH_CSR1_CLAMP_ERR_POS(1); // same as CH_CSR1_CLAMP_ERR_CLR, but explicitly named for read clamp err
  constexpr unsigned CH_CSR1_CLAMP_ERR_CLR(1);
  constexpr unsigned CH_CSR1_WDOG_DUTY_CYCLE_ERR(1);
  constexpr unsigned CH_CSR1_WDOG_GATE_ON_ERR(1);
  constexpr unsigned RLY_LFC_OPEN(0);
  constexpr unsigned RAIL_MISC_SW_A_SPLIT(0);
  constexpr unsigned RAIL_MISC_SW_A_POS(1);
  constexpr unsigned RAIL_MISC_SW_A_NEG(2);
  constexpr unsigned CH_FDAC_F_DATA_ZERO(0x8000); // 16 bits offset binary: midscale=0x8000->0.0

  constexpr double FPVI_GATE_FREQ(33.0e6); // FPVI gate time clock frequency is 33MHz
  constexpr double FPVI_GATE_TIME_MIN(1e-6); // TODO This value is copy from QFVIGlobals.h, it inconsistant with FS 20ns=(0 + 1) / clock freq 50MHz. Need further investigation
  constexpr double FPVI_GATE_TIME_MAX((GATE_TIME_TIME + 1.0) / FPVI_GATE_FREQ); // (max 23bits + 1) / clock freq 33MHz ~= 254.20024ms (FPVIx hardcoded the gate time as 0.25420024)

  constexpr double FPVI_RAILSV_BAL_MIN(-25.0);
  constexpr double FPVI_RAILSV_BAL_MAX( 25.0);
  constexpr double FPVI_RAILSV_POS_MIN(- 1.0);
  constexpr double FPVI_RAILSV_POS_MAX( 60.0);
  constexpr double FPVI_RAILSV_NEG_MIN(-60.0);
  constexpr double FPVI_RAILSV_NEG_MAX(  1.0);
  constexpr double FPVI_RAILSV_BAL_SEPARATION_MIN(20.0);
  constexpr double FPVI_RAILSV_POS_CONTINUOUS_MIN(9.0);
  constexpr double FPVI_RAILSV_NEG_CONTINUOUS_MAX(-9.0);
  constexpr double FPVI_RAILS_VOLTAGE_SHIFT(9.0); // It's the headroom of rails, it's used to calculate the rails register value.
  constexpr double FPVI_RAILS_CONTINUOUS_VOLTAGE_SHIFT(11.0); // It's the headroom of rails, it's used to calculate the rails register value.
  constexpr double FPVI_RAILS_VFORCE(0.0);
  constexpr double FPVI_RAILS_VFORCE_RANGE(5.0);
  constexpr unsigned int FPVI_RAILS_FV_SETTLING_TIMEOUT(500000); // 5 sec = 10us(interval) * 500000
  constexpr unsigned int FPVI_RAILS_FV_SETTLING_INTERVAL(10); // 10 us
  constexpr int FPVI_RAILS_CALIBRATION_INDEX_NEGATIVE(1);
  constexpr int FPVI_RAILS_CALIBRATION_INDEX_POSITIVE(2);

  // wait for charge
  constexpr unsigned int FPVI_WAIT_FOR_CHARGE_TIMEOUT(50000); // 0.5 sec
  constexpr unsigned int FPVI_WAIT_FOR_CHARGE_INTERVAL(10); // 10us

  constexpr double FPVI_VOLTAGE_MIN(FPVI_RAILSV_NEG_MIN);
  constexpr double FPVI_VOLTAGE_MAX(FPVI_RAILSV_POS_MAX);
  constexpr double FPVI_FV_DEF(0.0);
  constexpr double FPVI_FVRANGE_DEF(FPVI_VOLTAGE_MAX);
  constexpr double FPVI_MVRANGE_DEF(FPVI_VOLTAGE_MAX);
  constexpr double FPVI_CURRENT_MIN(-5.0);
  constexpr double FPVI_CURRENT_MAX( 5.0);
  constexpr double FPVI_CURRENT_CONTINUOUS_MODE_MIN(-0.75);
  constexpr double FPVI_CURRENT_CONTINUOUS_MODE_MAX( 2.5);
  constexpr double FPVI_FI_DEF(0.0);
  constexpr double FPVI_IRANGE_DEF(FPVI_CURRENT_MAX); // MIRange = FIRange
  constexpr double FPVI_CV_MIN_DEF(FPVI_RAILSV_BAL_MIN);
  constexpr double FPVI_CV_MAX_DEF(FPVI_RAILSV_BAL_MAX);

  constexpr double FPVI_COMP_MIN(0.0);
  constexpr double FPVI_COMP_MAX(DBL_MAX);
  constexpr double FPVI_COMP_DEF(FPVI_COMP_MIN);
  constexpr double FPVI_BANDWIDTH_MIN(5000.0); // BANDWIDTHV_MIN is same as BANDWIDTHI_MIN
  constexpr double FPVI_BANDWIDTHI_MAX(640000.0);
  constexpr double FPVI_BANDWIDTHV_MAX(160000.0);
  constexpr double FPVI_BANDWIDTH_DEF(FPVI_BANDWIDTH_MIN);
  constexpr double FPVI_BANDWIDTH_GAIN_MIN(0.0);
  constexpr double FPVI_BANDWIDTH_GAIN_MAX(4.0);
  constexpr double FPVI_BANDWIDTH_GAIN_DEF(FPVI_BANDWIDTH_GAIN_MIN);
  constexpr double FPVI_MAX_GATE_ON_COUNTER(200.0);

  // Waveform
  unsigned constexpr FPVI_WF_LOOP_MIN(0);
  unsigned constexpr FPVI_WF_LOOP_MAX(1+(AWG_NUM_LOOPS_LOOPS>>1)); // 256k, not all bitfield values is usable
  unsigned constexpr FPVI_WF_LOOP_DEF(0);
  unsigned constexpr FPVI_WF_SAMPLES_MIN(2); // TODO why?
  unsigned constexpr FPVI_WF_SAMPLES_MAX(1+(AWG_NUM_POINTS_POINTS>>1)); // 64K, not all bitfield values is usable
  //unsigned constexpr FPVI_WF_SAMPLES_SINE(1024); // 1K fixed
  unsigned constexpr FPVI_WF_ARBITRARY_INDEX_MAX(4096); // 4K
  unsigned constexpr FPVI_WF_SINE_SAMPLES(1024);
  unsigned constexpr FPVI_WF_SINE_INDEX_DEF(FPVI_WF_SINE_SAMPLES - 1);
  unsigned constexpr FPVI_WF_SAMPLES_DEF(FPVI_WF_SAMPLES_MIN);
  double constexpr AWG_TRG_TIMER_VAL_MIN(4e-6); // min wf sample period
  double constexpr AWG_TRG_TIMER_VAL_LSB(20e-9); // wf sample period step
  double constexpr FPVI_WF_SRATE_MIN(1.0 / (AWG_TRG_TIMER_VAL_MIN + AWG_TRG_TIMER_VAL_LSB * AWG_TRG_TIMER_VAL)); // ~2.98 Hz
  double constexpr FPVI_WF_SRATE_MAX(1.0 / AWG_TRG_TIMER_VAL_MIN); // 250kHz
  double constexpr FPVI_WF_SRATE_DEF(FPVI_WF_SRATE_MAX);
  double constexpr FPVI_WF_RANGE_DEF(FPVI_FVRANGE_DEF);
  const VI_TRIGGER_TYPE FPVI_TRIGGER_TYPE_DEF(static_cast<VI_TRIGGER_TYPE>((int)UTL_VOID_VALUE));

  unsigned constexpr CH_TDAC_DATA_TH_DATA_DAC_MAX_MASKED(CH_TDAC_DATA_TH_DATA & (0x7FFF << CH_TDAC_DATA_TH_DATA_OFFSET)); // masked max output value in 2s complement of DAC A in the AD5752
  unsigned constexpr CH_TDAC_DATA_TH_DATA_DAC_MIN(0x8000); // min output value in 2s complement of DAC B in the AD5752
  unsigned constexpr CH_TDAC_DATA_TH_DATA_DAC_MIN_MASKED(CH_TDAC_DATA_TH_DATA & (CH_TDAC_DATA_TH_DATA_DAC_MIN << CH_TDAC_DATA_TH_DATA_OFFSET)); // masked min output value in 2s complement of DAC B in the AD5752
  unsigned constexpr CH_THR_CTRL_DAC_SOURCE_USDELAY(20); // 500us on FPVIx, circuitry only needs 20us to settle
  unsigned constexpr CH_THR_CTRL_DAC_SETTLE_USDELAY(11); // 11us on FPVIx 
  unsigned constexpr CH_THR_CTRL_DAC_SEND_USDELAY(2); // 1.6us on FPVIx
  unsigned constexpr CH_THR_CTRL_DAC_ADR_A(CH_THR_CTRL_DAC_ADR & (0 << CH_THR_CTRL_DAC_ADR_OFFSET));
  unsigned constexpr CH_THR_CTRL_DAC_ADR_B(CH_THR_CTRL_DAC_ADR & (2 << CH_THR_CTRL_DAC_ADR_OFFSET));
  unsigned constexpr CH_THR_CTRL_LTCH_H_L(CH_THR_CTRL_LTCH_H | CH_THR_CTRL_LTCH_L);
  unsigned constexpr CH_THR_CTRL_MUX_GND(CH_THR_CTRL_MUX & (CH_THR_CTRL_MUX_RESET << CH_THR_CTRL_MUX_OFFSET)); // transient input mux control to ground
  unsigned constexpr CH_THR_CTRL_MUX_V(CH_THR_CTRL_MUX & (2 << CH_THR_CTRL_MUX_OFFSET)); // transient input mux control to voltage transient detect
  unsigned constexpr CH_THR_CTRL_MUX_I(CH_THR_CTRL_MUX & (4 << CH_THR_CTRL_MUX_OFFSET)); // transient input mux control to current transient detect

  const std::vector<std::string> adcBusyItems{"ADC_BUSY_CH1", "ADC_BUSY_CH2", "ADC_BUSY_CH3", "ADC_BUSY_CH4", "ADC_BUSY_CH5", "ADC_BUSY_CH6", "ADC_BUSY_CH7", "ADC_BUSY_CH8"};

  unsigned constexpr STATUS_LB_NOT_PRESENT(1);
  unsigned constexpr STATUS_LB_PRESENT_ERR(2);

  // enery costs, (B for balanced, P for positive, N for negative)
  //   1. ENERGY_BALANCED
  //      B to P
  //      B to N
  //      P to B
  //      N to B
  //   2. ENERGY_POS_NEG
  //      P to N
  //      N to P
  constexpr double ENERGY_BALANCED(0.128);   // in [J]oules
  constexpr double ENERGY_POS_NEG(0.328);    // in [J]oules
  constexpr double ENERGY_COOLING_RATE(3.0); // in [W]atts or [J]oules/[s]econd
  constexpr double ENERGY_LIMITATION(5.0);   // in J, A maximum amount of energy allowed to be in the Zener(s) at any given time.

  int maxSlotPerTester(0);
  int maxChannelIndex(0);

  UTL_PROPERTY_MANAGER *prMgr(nullptr);
  UTL_DELAY_MANAGER *delayMgr(nullptr);
  Core::ResourceManager *rsrcMgr(nullptr);
  UTL_WAVEFORM_MANAGER *wfMgr(nullptr);

  bool IsSeqRecord() {
    return UTL_STORED_STATES_MANAGER::GetStoredStatesManager()->IsSequenceRecording();
  }

  // Singleton pattern for thread safety and destruction safety:
  std::recursive_mutex &mtx() {
    static std::recursive_mutex *instance(new std::recursive_mutex);
    return *instance;
  }

  const int getPairedInstance(const utl_PinSRec& pinSRec) { // Pairs CH1-CH5, CH2-CH6, CH3-CH7, CH4-CH8
    const int instance(pinSRec.GetInstance());
    return pinSRec.GetBoardChannel() > FPVI_PAIRED_CHANNEL_OFFSET ? (instance - FPVI_PAIRED_CHANNEL_INSTANCE_OFFSET) : (instance + FPVI_PAIRED_CHANNEL_INSTANCE_OFFSET);
  }

  const Core::ResourceItem& getPairedRsrcItem(const Core::ResourceItem& rItem) { // Pairs CH1-CH5, CH2-CH6, CH3-CH7, CH4-CH8
    const int channel(FPVI_MatrixDefines::calcChanId(rItem.getInstrRelativeId()));
    const int rsrcIdOffset(channel >= FPVI_PAIRED_CHANNEL_OFFSET ? -FPVI_PAIRED_CHANNEL_OFFSET : FPVI_PAIRED_CHANNEL_OFFSET);
    return rsrcMgr->getResourceItem(rItem.getRsrcNum() + rsrcIdOffset);
  }

  void writeRegisterThroughSegmentIter(Core::Register& reg, const Core::Resource& rsrc, const unsigned regValue, const unsigned regAddr)
  {
    for (Core::SegmentRsrcIter segItr(rsrc); !segItr.atEnd(); ++segItr) {
      reg.setResource(*segItr);
      reg.write(regAddr, regValue);
    }
  }

  void writeRegisterThroughSegmentIter(Core::Register& reg, const Core::ResourceMemory<unsigned>& rsrcMemory, const unsigned regAddr)
  {
    for (auto regItr(rsrcMemory.iteratePerValue()); !regItr.atEnd(); ++regItr) {
      writeRegisterThroughSegmentIter(reg, regItr.getResource(), regItr.data(), regAddr);
    }
  }
  
  constexpr unsigned RANGEMV_1V  (0);
  constexpr unsigned RANGEMV_2p5V(1);
  constexpr unsigned RANGEMV_5V  (2);
  constexpr unsigned RANGEMV_10V (3);
  constexpr unsigned RANGEMV_25V (4);
  constexpr unsigned RANGEMV_60V (5);

  constexpr unsigned RANGEFV_2p5V(0);
  constexpr unsigned RANGEFV_5V  (1);
  constexpr unsigned RANGEFV_10V (2);
  constexpr unsigned RANGEFV_25V (3);
  constexpr unsigned RANGEFV_60V (4);

  // FPVI force and measure current ranges
  constexpr unsigned RANGEI_5uA (0);
  constexpr unsigned RANGEI_50uA (1);
  constexpr unsigned RANGEI_500uA(2);
  constexpr unsigned RANGEI_5mA  (3);
  constexpr unsigned RANGEI_50mA (4);
  constexpr unsigned RANGEI_500mA(5);
  constexpr unsigned RANGEI_5A   (6);

  struct RangeInfo {
    unsigned const idx; // index = unique id
    double const dval; // sw max range [-dval, +dval]
    double const fullScale; // dac fullscale max range [-fullScale, +fullScale]
    double const lsb; // dac lsb
    int const calIdx; // index to StiQfviCalibration methods
    unsigned const awgIdx; // index to FS AWG_{START/END/STEP_SZ}_VAL lsb tables
    unsigned const uval; // range register value
  };
  using RangeInfoList = std::vector<RangeInfo>;

  // last entry is default RangeInfo
  // calIdx for cal.GetMeasure{Offset/Gain}
  RangeInfoList const rangesMI { // -fullScale, -lsb because the current flows the other direction
    //        idx    dval    fullScale                                 lsb calIdx awgIdx uval // awgIdx unused
    {RANGEI_5uA  ,   5e-6, -5.63040e-6, -5.63040e-6 * 2.0 / FIFO_RD_DATA_DATA, 12, 0, 0}, // using rangeCI.uval instead
    {RANGEI_50uA ,  50e-6, -56.3092e-6, -56.3092e-6 * 2.0 / FIFO_RD_DATA_DATA, 11, 0, 0},
    {RANGEI_500uA, 500e-6, -563.645e-6, -563.645e-6 * 2.0 / FIFO_RD_DATA_DATA, 10, 0, 0},
    {RANGEI_5mA  ,   5e-3, -5.69236e-3, -5.69236e-3 * 2.0 / FIFO_RD_DATA_DATA,  9, 0, 0},
    {RANGEI_50mA ,  50e-3, -56.8779e-3, -56.8779e-3 * 2.0 / FIFO_RD_DATA_DATA,  8, 0, 0},
    {RANGEI_500mA, 500e-3, -569.287e-3, -569.287e-3 * 2.0 / FIFO_RD_DATA_DATA,  7, 0, 0},
    {RANGEI_5A   ,   5.0 , -5.69287   , -5.69287    * 2.0 / FIFO_RD_DATA_DATA,  6, 0, 0},
  };

  // last entry is default RangeInfo
  // calIdx for cal.GetMeasure{Offset/Gain}
  RangeInfoList const rangesMV {
    //        idx  dval fullScale                         lsb calIdx awgIdx uval // awgIdx unused
    {RANGEMV_1V  ,  1.0,  1.05 ,  1.05  * 2.0 / FIFO_RD_DATA_DATA, 5, 0, CH_MMODE_MEAS_GAIN_WE | (CH_MMODE_MEAS_GAIN & (6 << CH_MMODE_MEAS_GAIN_OFFSET))},
    {RANGEMV_2p5V,  2.5,  2.56 ,  2.56  * 2.0 / FIFO_RD_DATA_DATA, 4, 0, CH_MMODE_MEAS_GAIN_WE | (CH_MMODE_MEAS_GAIN & (7 << CH_MMODE_MEAS_GAIN_OFFSET))},
    {RANGEMV_5V  ,  5.0,  5.2  ,  5.2   * 2.0 / FIFO_RD_DATA_DATA, 3, 0, CH_MMODE_MEAS_GAIN_WE | (CH_MMODE_MEAS_GAIN & (3 << CH_MMODE_MEAS_GAIN_OFFSET))},
    {RANGEMV_10V , 10.0, 10.502, 10.502 * 2.0 / FIFO_RD_DATA_DATA, 2, 0, CH_MMODE_MEAS_GAIN_WE | (CH_MMODE_MEAS_GAIN & (2 << CH_MMODE_MEAS_GAIN_OFFSET))},
    {RANGEMV_25V , 25.0, 25.6  , 25.6   * 2.0 / FIFO_RD_DATA_DATA, 1, 0, CH_MMODE_MEAS_GAIN_WE | (CH_MMODE_MEAS_GAIN & (1 << CH_MMODE_MEAS_GAIN_OFFSET))},
    {RANGEMV_60V , 60.0, 61.44 , 61.44  * 2.0 / FIFO_RD_DATA_DATA, 0, 0, CH_MMODE_MEAS_GAIN_WE | (CH_MMODE_MEAS_GAIN & (CH_MMODE_MEAS_GAIN_RESET << CH_MMODE_MEAS_GAIN_OFFSET))},
  };

  // last entry is default RangeInfo
  // calIdx for cal.GetForce{Offset/Gain}
  RangeInfoList const rangesFV {
    //        idx dval fullScale                      lsb calIdx awgIdx uval
    {RANGEFV_2p5V, 2.5,  2.56 ,  2.56  * 2.0 / CH_FDAC_F_DATA, 4, 0, CH_FMODE_F_RANGE_WE | (CH_FMODE_F_RANGE & (1 << CH_FMODE_F_RANGE_OFFSET))},
    {RANGEFV_5V,   5.0,  5.20 ,  5.2   * 2.0 / CH_FDAC_F_DATA, 3, 1, CH_FMODE_F_RANGE_WE | (CH_FMODE_F_RANGE & (2 << CH_FMODE_F_RANGE_OFFSET))},
    {RANGEFV_10V, 10.0, 10.502, 10.502 * 2.0 / CH_FDAC_F_DATA, 2, 2, CH_FMODE_F_RANGE_WE | (CH_FMODE_F_RANGE & (3 << CH_FMODE_F_RANGE_OFFSET))},
    {RANGEFV_25V, 25.0, 25.60 , 25.60  * 2.0 / CH_FDAC_F_DATA, 1, 3, CH_FMODE_F_RANGE_WE | (CH_FMODE_F_RANGE & (4 << CH_FMODE_F_RANGE_OFFSET))},
    {RANGEFV_60V, 60.0, 61.44 , 61.44  * 2.0 / CH_FDAC_F_DATA, 0, 4, CH_FMODE_F_RANGE_WE | (CH_FMODE_F_RANGE & (5 << CH_FMODE_F_RANGE_OFFSET))},
  };

  // last entry is default RangeInfo
  // calIdx for cal.GetForce{Offset/Gain}
  RangeInfoList const rangesFI {
    //        idx    dval  fullScale                               lsb calIdx awgIdx uval
    {RANGEI_5uA  ,   5e-6, 5.63040e-6, 5.63040e-6 * 2.0 / CH_FDAC_F_DATA, 12,  5, CH_FMODE_F_RANGE_WE | (CH_FMODE_F_RANGE & (6 << CH_FMODE_F_RANGE_OFFSET)) | (CH_FMODE_I_RANGE_WE | (CH_FMODE_I_RANGE & (CH_FMODE_I_RANGE_RESET << CH_FMODE_I_RANGE_OFFSET)))},
    {RANGEI_50uA ,  50e-6, 56.3092e-6, 56.3092e-6 * 2.0 / CH_FDAC_F_DATA, 11,  6, CH_FMODE_F_RANGE_WE | (CH_FMODE_F_RANGE & (6 << CH_FMODE_F_RANGE_OFFSET)) | (CH_FMODE_I_RANGE_WE | (CH_FMODE_I_RANGE & (1 << CH_FMODE_I_RANGE_OFFSET)))},
    {RANGEI_500uA, 500e-6, 563.645e-6, 563.645e-6 * 2.0 / CH_FDAC_F_DATA, 10,  7, CH_FMODE_F_RANGE_WE | (CH_FMODE_F_RANGE & (6 << CH_FMODE_F_RANGE_OFFSET)) | (CH_FMODE_I_RANGE_WE | (CH_FMODE_I_RANGE & (2 << CH_FMODE_I_RANGE_OFFSET)))},
    {RANGEI_5mA  ,   5e-3, 5.69236e-3, 5.69236e-3 * 2.0 / CH_FDAC_F_DATA,  9,  8, CH_FMODE_F_RANGE_WE | (CH_FMODE_F_RANGE & (6 << CH_FMODE_F_RANGE_OFFSET)) | (CH_FMODE_I_RANGE_WE | (CH_FMODE_I_RANGE & (3 << CH_FMODE_I_RANGE_OFFSET)))},
    {RANGEI_50mA ,  50e-3, 56.8779e-3, 56.8779e-3 * 2.0 / CH_FDAC_F_DATA,  8,  9, CH_FMODE_F_RANGE_WE | (CH_FMODE_F_RANGE & (6 << CH_FMODE_F_RANGE_OFFSET)) | (CH_FMODE_I_RANGE_WE | (CH_FMODE_I_RANGE & (4 << CH_FMODE_I_RANGE_OFFSET)))},
    {RANGEI_500mA, 500e-3, 569.287e-3, 569.287e-3 * 2.0 / CH_FDAC_F_DATA,  7, 10, CH_FMODE_F_RANGE_WE | (CH_FMODE_F_RANGE & (6 << CH_FMODE_F_RANGE_OFFSET)) | (CH_FMODE_I_RANGE_WE | (CH_FMODE_I_RANGE & (5 << CH_FMODE_I_RANGE_OFFSET)))},
    {RANGEI_5A   ,   5.0 , 5.69287   , 5.69287    * 2.0 / CH_FDAC_F_DATA,  6, 11, CH_FMODE_F_RANGE_WE | (CH_FMODE_F_RANGE & (6 << CH_FMODE_F_RANGE_OFFSET)) | (CH_FMODE_I_RANGE_WE | (CH_FMODE_I_RANGE & (6 << CH_FMODE_I_RANGE_OFFSET)))},
  };

  struct RangeCalInfo {
    unsigned const idx; // index = unique id
    double const dval; // sw max range [-dval, +dval]
    double const fullScale; // dac fullscale max range [-fullScale, +fullScale]
    double const lsb; // dac lsb
    double const offset; // cal offset
    double const gain; // cal gain
    unsigned const uval; // range register value
  };
  using RangeCalInfoList = std::vector<RangeCalInfo>;

  // last entry is default RangeInfo
  // clamp pr does not change force type thus no need to set CH_FMODE_F_RANGE to irange (6)
  RangeCalInfoList const rangesCI {
    //        idx    dval  fullScale                         lsb calOffset calGain uval
    {RANGEI_5uA  ,   5e-6, 5.6364e-6, 5.6364e-6 / CH_CDAC_C_DATA, 61.3e-9, 1.0225, CH_FMODE_I_RANGE_WE | (CH_FMODE_I_RANGE & (CH_FMODE_I_RANGE_RESET << CH_FMODE_I_RANGE_OFFSET))},
    {RANGEI_50uA ,  50e-6, 56.364e-6, 56.364e-6 / CH_CDAC_C_DATA,  613e-9, 1.0225, CH_FMODE_I_RANGE_WE | (CH_FMODE_I_RANGE & (1 << CH_FMODE_I_RANGE_OFFSET))},
    {RANGEI_500uA, 500e-6, 563.64e-6, 563.64e-6 / CH_CDAC_C_DATA, 6.13e-6, 1.0225, CH_FMODE_I_RANGE_WE | (CH_FMODE_I_RANGE & (2 << CH_FMODE_I_RANGE_OFFSET))},
    {RANGEI_5mA  ,   5e-3, 5.6930e-3, 5.6930e-3 / CH_CDAC_C_DATA, 61.3e-6, 1.0225, CH_FMODE_I_RANGE_WE | (CH_FMODE_I_RANGE & (3 << CH_FMODE_I_RANGE_OFFSET))},
    {RANGEI_50mA ,  50e-3, 56.930e-3, 56.930e-3 / CH_CDAC_C_DATA,  613e-6, 1.0225, CH_FMODE_I_RANGE_WE | (CH_FMODE_I_RANGE & (4 << CH_FMODE_I_RANGE_OFFSET))},
    {RANGEI_500mA, 500e-3, 569.30e-3, 569.30e-3 / CH_CDAC_C_DATA, 6.13e-3, 1.0225, CH_FMODE_I_RANGE_WE | (CH_FMODE_I_RANGE & (5 << CH_FMODE_I_RANGE_OFFSET))},
    {RANGEI_5A   ,   5.0 , 5.693    , 5.693     / CH_CDAC_C_DATA, 61.3e-3, 1.0225, CH_FMODE_I_RANGE_WE | (CH_FMODE_I_RANGE & (6 << CH_FMODE_I_RANGE_OFFSET))},
  };

  //                                   idx  dval fullScale                  lsb calOffset calGain uval
  RangeCalInfo const rangeC60V {RANGEFV_60V, 60.0, 62.53, 62.53 / CH_CDAC_C_DATA, 456e-3, 1.015, 0/*NA*/};

  unsigned d2uCDAC(double fval, RangeCalInfo const &range) {
    fval *= range.gain;
    fval += range.offset;
    if (fval < 0.0)
      fval = 0.0;
    if (fval > range.fullScale)
      fval = range.fullScale;
    // TODO conversion double to int is the one from FPVIx which does not convert at midpoint.
    return CH_CDAC_C_DATA & (static_cast<unsigned>(static_cast<int>(fval / range.lsb)) << CH_CDAC_C_DATA_OFFSET);
  }

  // cannot be called from Validate because there is no protection against out of range (TTR)
  double getActualRange(double userRange, double multiplier, RangeInfoList const &ranges) { 
    // TODO not taking into account lsb (see padps1 getHwRangeI() as example)
    double actualGangedRange(0.0);
    for (RangeInfo const &range : ranges) {
      actualGangedRange = range.dval * multiplier; // TODO working on ganged values are slower (*mult per pin)
      if (userRange >= -actualGangedRange && userRange <= actualGangedRange) // TODO faster than fabs?
        break;
    }
    return actualGangedRange;
  }

  // cannot be called from Validate because there is no protection against out of range (TTR)
  template<typename RANGE>
  RANGE const &getHwRange(double userRange, std::vector<RANGE> const &ranges) { // userRange unganged (not checked)
    // TODO not really taking into account lsb (see padps1 getHwRangeI() as example)
    userRange = fabs(userRange) * TOLERANCE;
    for (RANGE const &range : ranges) {
      if (userRange <= range.dval)
        return range;
    }
    return ranges.back(); // last entry is default RangeInfo
  }

  struct MeasTag {
    const VI_MEASURE_TYPE measType;
    const double range;
    unsigned samples;
  };
  typedef std::deque<MeasTag> MeasTagFifo;
  typedef std::map<int, MeasTagFifo> MeasTagMap;
  typedef MeasTagMap::iterator MeasTagItr;

  // promoted HW FI/MI range, support ganging
  class HwIRangeInfo {
  public:
    // use ganged current value
    HwIRangeInfo(double userRange, unsigned gangFactor = 1) : 
      rangeFI(getHwRange(userRange / gangFactor, rangesFI)), gangFactor(gangFactor) {}

    double getRange() const { return rangeFI.dval; } // HW promoted current range
    int    getGangFactor() const { return gangFactor; }
    double getGangRange () const { return rangeFI.dval * gangFactor; } // return ganged range

  private:
    RangeInfo const &rangeFI;
    int gangFactor;
  };

  class HwFVRangeInfo {
  public:
    // use stacked voltage value
    HwFVRangeInfo(double userRange, unsigned stackFactor = 1) : 
      rangeFV(getHwRange(userRange / stackFactor, rangesFV)), stackFactor(stackFactor) {}

    double getRange() const { return rangeFV.dval; } // HW promoted voltage range
    int    getStackFactor() const { return stackFactor; }
    double getStackRange () const { return rangeFV.dval * stackFactor; } // return stacked range

  private:
    RangeInfo const &rangeFV;
    int stackFactor;
  };

  struct Bandwidth {
    const double maxFreq;
    const unsigned uval;
  };

  // last entry is default Bandwidth
  std::vector<Bandwidth> const bandwidths {
    {  5000.0, 0x0},
    { 10000.0, 0x1},
    { 20000.0, 0x2},
    { 40000.0, 0x3},
    { 80000.0, 0x4},
    {160000.0, 0x5},
    {320000.0, 0x6},
    {640000.0, 0x7}
  };

  Bandwidth const &getHwBandwidth(double value) {
    for (Bandwidth const &bandwidth : bandwidths) {
      if (value <= bandwidth.maxFreq) // TODO not taking into account lsb
        return bandwidth;
    }
    return bandwidths.back(); // last entry is default Bandwidth
  }

  // last entry is default RangeInfo
  // fullScale is fullScale of input of comparator (used for DAC conversion)
  // lsb is inverted comparator lsb (*= of inverted is faster than /=)
  // calIdx for cal.GetTransientDetect{High/Low}{Offset/Gain}
  RangeInfoList const rangesTDI {
    //               idx    dval fullScaleComp  lsbInv calIdx awgIdx uval // awgIdx unused
    {RANGEI_5uA  ,   5e-6, 2.425, 2.425 /   5e-6, 12, 0, 0}, // using rangeCI.uval instead
    {RANGEI_50uA ,  50e-6, 2.425, 2.425 /  50e-6, 11, 0, 0},
    {RANGEI_500uA, 500e-6, 2.423, 2.423 / 500e-6, 10, 0, 0},
    {RANGEI_5mA  ,   5e-3, 2.399, 2.399 /   5e-3,  9, 0, 0},
    {RANGEI_50mA ,  50e-3, 2.401, 2.401 /  50e-3,  8, 0, 0},
    {RANGEI_500mA, 500e-3, 2.399, 2.399 / 500e-3,  7, 0, 0},
    {RANGEI_5A   ,   5.0 , 2.399, 2.399 /   5.0 ,  6, 0, 0},
  };
  // fullScale is fullScale of input of comparator (used for DAC conversion)
  // lsb is inverted comparator lsb (*= of inverted is faster than /=)
  // calIdx for cal.GetTransientDetect{High/Low}{Offset/Gain}
  //                                                idx  dval fullScale      lsbInv calIdx awgIdx uval
  RangeInfo const rangeTD60V {RANGEFV_60V, 60.0, 2.5927, 2.5927 / 60.0, 0, 0/*NA*/, 0/*NA*/};

  // use object from legacy QFVI driver to avoid creating a new one
  // Warning: can only be called after FPVI_DRIVER::Initialize() which inits maxSlotPerTester
  // Warning: user is not warned whether defcal is used or not
  const StiQfviCalibration &GetCalibration(int slot) {
    static StiQfviCalibration defCal;
    static std::vector<StiQfviCalibration*> cals(maxSlotPerTester, nullptr);

    if ((slot < 0) || (slot >= maxSlotPerTester)) {
      return defCal;
    }

    StiQfviCalibration* &cal(cals[slot]);
    if (!cal) { // cal is either pass or not for the lifetime of the testprogram
      StiQfviBoard* board = QfviGetTestHeadBoard(slot);
      cal = (board && board->GetCalibrated() == CCV_PASSED) ? board->GetCalibration() : &defCal;
    }
    return *cal;
  }

  // TODO why unsigned long regVal when reg bitfield is only 16 bits?
  // TODO why get rangeInfo when all slaves are of same range?
  inline double regToDouble(const Core::ResourceItem& rItem, VI_MEASURE_TYPE measType, unsigned long regVal, double measRange)
  {
    RangeInfo const &rangeInfo(getHwRange(measRange, (measType == VI_MEASURE_V) ? rangesMV : rangesMI));
    double result(rangeInfo.lsb * regVal - rangeInfo.fullScale); // for MI, fullScale<0 because the current flows the other direction

    StiQfviCalibration const &cal(GetCalibration(rItem.getSlotId())); // TODO pass in cal?
    int const channel(FPVI_MatrixDefines::calcChanId(rItem.getInstrRelativeId()));
    result -= cal.GetMeasureOffset(channel, rangeInfo.calIdx);
    result *= cal.GetMeasureGain(channel, rangeInfo.calIdx);
    return result;
  }

  // used for CH_FDAC_F_DATA and AWG_RAMDAT_VAL
  unsigned d2uFDAC(double fval, double calOffset, double calGain, double rangeLsb) {
    fval -= calOffset;
    fval *= calGain;
    fval /= rangeLsb;
    return static_cast<unsigned>(static_cast<int>(fval + CH_FDAC_F_DATA_ZERO));
  }

  FloatS addUnitForValue(double value, const StringS& unit) {
      FloatS valueS(value);
      valueS.SetUnitsIfUndefined(unit);
      return valueS;
  }

  VI_RAILS_MODE getDesiredRailsMode(double vMin, double vMax) {
    if (vMax > FPVI_RAILSV_BAL_MAX) {
      return VI_RAILS_POSITIVE;
    }
    else if (vMin < FPVI_RAILSV_BAL_MIN) {
      return VI_RAILS_NEGATIVE;
    }
    else {
      return VI_RAILS_BALANCED;
    }
  }

  unsigned railsDouble2reg(double dval) {
    static constexpr unsigned rDacDataStep(RDAC_DATA_DATA + 1);
    unsigned const regval(static_cast<unsigned>(static_cast<int>(rDacDataStep * (45.9 - dval) / 37.7))); // hardcode in 1 place ok
    return (((regval & RDAC_DATA_DATA) != regval)
            ? RDAC_DATA_DATA // use maximum if the value exceeds the bit field
            : regval);
  }

  enum CHANNEL_MODE { // TODO why not reuse force type?
    VOLTAGE_MODE = 0,
    CURRENT_MODE,
  };

  // represents both Gang and Stack
  enum class GANG_MULTIPLIER: int {
      GANG_XINVALID = 0,
      GANG_X1,
      GANG_X2,
      GANG_X3,
      GANG_X4,
      GANG_MAX = GANG_X4,
  };
  
  enum class GANG_TYPE: int {
      NO_GANGANDSTACK = 0,
      GANG,
      STACK,
      MIX,
  };

  constexpr double NON_GANG_MULTIPLIER(1);

  // Manage all Gang and Stack methods, most of the "Gang" name here represents both Gang and Stack except for getGangMultiplier() which is gang specified.
  class ChannelGangMgr {
  public:
    static bool isGanged(GANG_MULTIPLIER const e) { return (e > GANG_MULTIPLIER::GANG_X1); }
    static bool isGanged(int const gangNumber) { return (gangNumber > static_cast<int>(GANG_MULTIPLIER::GANG_X1)); }
    static bool isValidGang(GANG_MULTIPLIER const e) { return (e > GANG_MULTIPLIER::GANG_XINVALID) && (e <= GANG_MULTIPLIER::GANG_MAX); }
    static Core::Resource createGangResourceGroup(std::string const &masterRsrcName, Cosmos::BitMask const &gangMask);
    static const Core::ResourceItem& getFirstRsrcItemOfChannel(Core::ResourceItem const &rItem);
    static bool isLegalMasterChannel(const int channel, const int multiplier);
  
    int getMultiplier(Core::ResourceItem const &rItem); // return 1 if non-ganged and non-stacked
    int getGangMultiplier(Core::ResourceItem const &rItem); // return 1 if non-ganged 
    int getStackMultiplier(Core::ResourceItem const &rItem); // return 1 if non-stacked
    bool isResourceUsed(Core::Resource const &rsrcs) const;
    const Core::ResourceItem& getMasterResource(Core::Resource &rsrcs) const;
    void clear();
    void insertGangedResource(Core::ResourceItem const &masterRsrc, Core::Resource const &gangRsrc, GANG_TYPE const gangType);
    void removeGangedResource(Core::ResourceItem const &masterRsrc);
    bool isAllMasterPins(utl_IPinML const &pins) const;
    bool isNotGanged(Core::Resource const &rsrc) const;
    bool isGanged(Core::ResourceItem const &rItem) const;
    bool isMaster(Core::ResourceItem const &rItem) const;
    bool isNotGangedAtAll() const;
    void expandRsrc(Core::Resource &expandedRsrc, Core::Resource const &rsrc);
    void expandRsrc(Core::Resource &expandedRsrc, Core::ResourceItem const &rItem);
    void expandRsrc(Core::Resource &expandedRsrc, Core::Resource const &rsrc, VI_MEASURE_TYPE const measType);
    bool isSameConfig(Core::ResourceItem const &rItem, Core::ResourceItem const &pairedRItem);
  
  private:
    Core::SitelessHwResource rsrcGangAll;
    Core::SitelessHwResource rsrcGangMasterAll;
    typedef std::unordered_map<int, std::pair<Core::SitelessHwResource, GANG_TYPE>> RsrcGangMap; // <master resID, (ganged rsrcgrp, ganged type)>
    RsrcGangMap rsrcGangMap;
  };
  ChannelGangMgr channelGangMgrInst;

  Core::Resource waitForAdcBusy(Core::HWContext& hwc, int usTimeout) {
    const bool isSim(hwc.isSimMode());
    Core::Register& reg(hwc.getRegister());

    //Collect all essential information relevant busyResources segment by segment.
    std::unordered_map<int, std::pair<Core::HwStatus::ItemPtr, Core::Resource>> busyInfo;
    int segmentIdx(0);
    for (Core::SegmentRsrcIter segItr(hwc.getResource()); !segItr.atEnd(); ++segItr) {
      reg.setResource(segItr->getFirstResourceItem());
      Core::HwStatus::TagPtr tag(reg.getTag(0));
      Cosmos::BitMask usedChannel;
      for (Core::RsrcItemIter rItr(*segItr); !rItr.atEnd(); ++rItr) {
        const Core::ResourceItem& rItem(rItr.getFirstResourceItem());
        int channel(FPVI_MatrixDefines::calcChanId(rItem.getInstrRelativeId()));
        Core::HwStatus::ItemPtr item(reg.getStatusItem(adcBusyItems[channel]));
        if (!usedChannel[channel]) {
          usedChannel += channel;
          busyInfo[segmentIdx * NUM_CHANNELS_PER_BOARD_FPVI + channel] = std::make_pair(item, Core::Resource(rItem));
          if (!isSim) {
            tag->append(Core::HwStatus::Event(item, Core::HwStatus::IsClear), usTimeout);
          }
        }
        else { 
          busyInfo[segmentIdx * NUM_CHANNELS_PER_BOARD_FPVI + channel].second += rItem;
        } 
      }
      hwc.usDelay() |= tag.get();
      ++segmentIdx;
    }

    hwc.usDelay().wait(); // wait on all segments
    Core::Resource busyRsrcs;
    for (auto info : busyInfo) {
      if (info.second.first->isSet()) {
        busyRsrcs += info.second.second;
      }
    }
    return busyRsrcs;
  }

  // ********** Idriver Property helpers **********
  // A safe way to use local cache is declare derived class with private inheritance.
  // The connotation of private inheritance is to disable calling the base member functions
  // rather than SetCache and GetCache. A local cache doesn't connect to PropertyManager. Trying to access
  // PropertyManager will cause segment fault.
  VI_PR FPVI_PR_LOCAL(static_cast<VI_PR>(-1));

  // declaration list in order of API doc
  class FPVI_PR_CONFIG_SETUP;
  using FPVI_PR_CONFIG_MODE = UTL_PROPERTY_ENUM_MUX_PM1D<VI_CONFIG_MODE>;
  class FPVI_PR_CONNECT_SETUP; 
  class FPVI_PR_CONNECT_PATH;
  using FPVI_PR_CONNECT_MODE = UTL_PROPERTY_ENUM_MUX_PM1D<VI_CONNECT_MODE>;
  class FPVI_PR_GATE_STATE;
  using FPVI_PR_GATE_MODE = UTL_PROPERTY_ENUM_MUX_PM1D<VI_GATE_MODE>;
  class FPVI_PR_TRIGGER_CONNECT;
  using FPVI_PR_TRIGGER_STATUS = UTL_PROPERTY_ENUM_MUX_PM1D<CONNECT_STATE>;
  using FPVI_PR_CHANNEL_MODE = UTL_PROPERTY_ENUM_MUX_PM1D<CHANNEL_MODE>;
  class FPVI_PR_FORCEV_SETUP;
  using FPVI_PR_VFORCE = UTL_PROPERTY_FLOAT_MUX_PM1D; // may needs to implement based on gang info.
  class FPVI_PR_CLAMP_MIN;
  class FPVI_PR_CLAMP_MAX;
  class FPVI_PR_FORCEI_SETUP;
  using FPVI_PR_FORCE_TYPE = UTL_PROPERTY_ENUM_MUX_PM1D<VI_FORCE_TYPE>;
  class FPVI_PR_MEASURE_INITIALIZE;
  class FPVI_PR_MEASURE_SETUP;
  class FPVI_PR_MEASURE_METHOD;
  using FPVI_PR_MEASURE_TYPE = UTL_PROPERTY_ENUM_MUX_PM1D<VI_MEASURE_TYPE>;
  using FPVI_PR_MEASURE_MODE = UTL_PROPERTY_ENUM_MUX_PM1D<VI_MEASURE_MODE>;
  class FPVI_PR_MEASURE_CLEAR;
  using FPVI_PR_MEASURE_FILTER_TYPE = UTL_PROPERTY_ENUM_MUX_PM1D<VI_FILTER_TYPE>;
  class FPVI_PR_READ_MEASURE_AVERAGE;
  class FPVI_PR_READ_MEASURE_SAMPLES;
  class FPVI_PR_READ_MEASURE_COUNT;
  class FPVI_PR_CONNECT_RIPPLE_SETUP;
  using FPVI_PR_RIPPLE_CONNECT_PATH = UTL_PROPERTY_ENUM_MUX_PM1D<VI_RIPPLE_CONNECT_PATH>;
  using FPVI_PR_RIPPLE_MODE = UTL_PROPERTY_ENUM_MUX_PM1D<VI_RIPPLE_MODE>;
  using FPVI_PR_AMMETER_COMPENSATION = UTL_PROPERTY_BOOL_MUX_PM1D;
  using FPVI_PR_COMPENSATIONV_TYPE = UTL_PROPERTY_ENUM_MUX_PM1D<VI_COMPENSATION_TYPE>;
  class FPVI_PR_BANDWIDTH_FREQUENCY;
  class FPVI_PR_BANDWIDTH_FACTORS_SETUP;
  class FPVI_PR_BANDWIDTHV_SETUP;
  class FPVI_PR_DEFAULT_BANDWIDTH;
  class FPVI_PR_TRANSIENTDETECT_SETUP;
  using FPVI_PR_TRANSIENTDETECT_ENABLE = UTL_PROPERTY_BOOL_MUX_PM1D;
  using FPVI_PR_TRANSIENTDETECT_MODE = UTL_PROPERTY_ENUM_MUX_PM1D<VI_TRANSIENT_STATUS>;
  class FPVI_PR_TRANSIENTDETECT_VOLTAGE_LIMIT;
  class FPVI_PR_TRANSIENTDETECT_CURRENT_LIMIT;
  class FPVI_PR_TIMEOUT;
  class FPVI_PR_RAILSV_SETUP;
  class FPVI_PR_WAIT;
  class FPVI_PR_WAIT_FOR_CHARGE;
  class FPVI_PR_ALARM_STATUS;
  class FPVI_PR_DUTY_CYCLE_CREDIT;
  using FPVI_PR_RAILS_AUTO_ENABLED = UTL_PROPERTY_BOOL_MUX_PM1D;
  using FPVI_PR_ACCURACY = UTL_PROPERTY_ENUM_PM1D<VI_ACCURACY_MODE>;
  using FPVI_PR_RAILS_MODE = UTL_PROPERTY_ENUM_MUX_PM1D<VI_RAILS_MODE>;
  using FPVI_PR_PREPARED_SOURCE_TRIGGER_TYPE = UTL_PROPERTY_ENUM_MUX_PM1D<VI_TRIGGER_TYPE>;

  // When LB_PRESENT_ERR is raised, the firmware will go to GATE_OFF_LOZ, DISCONNECTED, and stop the AWG.
  class LbPresentChecker {
  public:
    static LbPresentChecker& getInstance() {
      static LbPresentChecker instance;
      return instance;
    }

    void setProperties(FPVI_PR_GATE_STATE *lprGateState,
                       FPVI_PR_CONNECT_PATH *lprConnectPath,
                       FPVI_PR_CONNECT_MODE *lprHSConnectMode,
                       FPVI_PR_CONNECT_MODE *lprLSConnectMode) {
      prGateState = lprGateState;
      prConnectPath = lprConnectPath;
      prHSConnectMode = lprHSConnectMode;
      prLSConnectMode = lprLSConnectMode;
    }
    unsigned checkLbPresent(const Core::Resource& rsrc);
    
  private:
    LbPresentChecker() : prGateState(nullptr), prConnectPath(nullptr), prHSConnectMode(nullptr), prLSConnectMode(nullptr) {}

    FPVI_PR_GATE_STATE *prGateState;
    FPVI_PR_CONNECT_PATH *prConnectPath;
    FPVI_PR_CONNECT_MODE *prHSConnectMode;
    FPVI_PR_CONNECT_MODE *prLSConnectMode;
  };

  // retrieve from prConnectSetup
  class ConnectHelper {
    public:
      ConnectHelper(const int numPins, VI_CONNECT_PATH path, VI_CONNECT_MODE mode);
      void prepare(const utl_PinSRec& pinSRec); //collect rsrcs needed to write for register
      void write();
      void setProperties(FPVI_PR_CONNECT_PATH *lprConnectPath,
                         FPVI_PR_CONNECT_SETUP *lprConnectSetup,
                         FPVI_PR_CONNECT_MODE *lprHSConnectMode);
    private:
      int numPins;
      VI_CONNECT_PATH path;
      VI_CONNECT_MODE mode;
      FPVI_PR_CONNECT_PATH *prConnectPath;
      FPVI_PR_CONNECT_MODE *prHSConnectMode;
      FPVI_PR_CONNECT_SETUP *prConnectSetup;
      unsigned numMuxPath;
      static UTL_PROPERTY_ENUM_PM1D<MATRIX_PATH> *prMtxState;
  
      union ResourcePair { // to access master/slave resource quickly
        ResourcePair(int master, int slave) : master(master), slave(slave) {}
  
        int value;
        struct {
          short master;
          short slave;
        };
      };
      std::map<int, int> relayTable; // std::map<mtxInstance, rlyData> relayTable (for the cache)
      std::vector<ResourcePair> mtxResourcePairs;
      using MatrixRelayData = Core::SitelessResourceMemory<int>;
      MatrixRelayData mtxRelayData; // Organize data by unique values.
      // Handle Matrix control if HW is present.
      Core::SitelessHwResource frcRsrcs; // Accumulation of mtx force Rsrcs (siteless). PinSRec loop handles selected site(s).
      Core::SitelessHwResource snsRsrcs; // and matrix SenseRsrcs
      Core::SitelessHwResource tmpRsrc;
  
      struct InstanceMode {
        int instance;
        VI_CONNECT_MODE mode;
      };
      std::vector<InstanceMode> instanceModes;
  
      Core::Resource fclRsrc;    // for connect, resource to open RLY_FORCE_CAL_L
      Core::Resource localRsrc;  // for connect, VI_MODE_LOCAL resource for relays operation
      Core::Resource vmRsrc;     // for connect, VI_MODE_VM resource for relays operation
      Core::Resource remoteRsrc; // for connect, VI_MODE_REMOTE resource for relays operation
      std::vector<int> fclInstances;
      std::vector<int> localInstances;
      std::vector<int> vmInstances;
      std::vector<int> remoteInstances;
  
      Cosmos::BitMask progDutPins; // programmed DUT paths to differentiate duplicate paths from matrix re-usage (an error).
      Cosmos::BitMask hiPrimary; // accumulated user defined high primary rsrcItems
      Cosmos::BitMask loPrimary; // accumulated user defined low primary rsrcItems
      //static UTL_PROPERTY_PINBASE_INDEXER const &mtxIndexer;
  };

  UTL_PROPERTY_ENUM_PM1D<MATRIX_PATH> *ConnectHelper::prMtxState = nullptr;

  // must be define prior to template class FPVI_PR_NUM_PM1D in order to compile
  class FPVI_PR_CONFIG: public UTL_PROPERTY_FLOAT_MUX_PM1D 
  {
  public:
    FPVI_PR_CONFIG(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION description, int numRsrcPerBucket, double init, unsigned numMuxPath) :
      UTL_PROPERTY_FLOAT_MUX_PM1D(propertyId, description, numRsrcPerBucket, init, numMuxPath) {}

    void GetConstraints(utl_IPinML const &pins, FloatM1D &mini, FloatM1D &maxi) const override;
    //void GetConstraints(int hwType, double &mini, double &maxi) const override; does not seem to be called
  };

  // cannot apply to Xxx_S because Xxx_S::TFund does not exist
  template<typename TBase, typename TValue>
  class FPVI_PR_NUM_PM1D : public TBase
  {
  protected:
    typedef typename TBase::TFund TFund;

  public:
    // ctor for _PM1D
    FPVI_PR_NUM_PM1D(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxRsrcPerBucket, TFund mini, TFund maxi, TFund init) :
      TBase(propertyId, usageFlags, maxRsrcPerBucket, init),
      _min(mini), _max(maxi),
      prConfig(nullptr) {
    }

    // ctor for _MUX_PM1D
    FPVI_PR_NUM_PM1D(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxRsrcPerBucket, unsigned maxMuxPath, TFund mini, TFund maxi, TFund init, FPVI_PR_CONFIG const *prConfig=0) :
      TBase(propertyId, usageFlags, maxRsrcPerBucket, init, maxMuxPath),
      _min(mini), _max(maxi),
      prConfig(nullptr) {
    }
    virtual ~FPVI_PR_NUM_PM1D() {}

    // cannot be called with prConfig!=0
    void GetConstraints(TFund &mini, TFund &maxi) const {
      mini = _min; maxi = _max;
    }

    void GetConstraints(utl_IPinML const &pins, TValue &mini, TValue &maxi) const {
      if (prConfig)
        prConfig->GetConstraints(pins, mini, maxi);
    }

    void GetConstraints(int hwType, TFund &mini, TFund &maxi) const {
      // TODO the following follows qfvi behavior, but gang by 8 instead of the max of 4
      mini = _min * NUM_CHANNELS_PER_BOARD_FPVI;
      maxi = _max * NUM_CHANNELS_PER_BOARD_FPVI;
    }

    // prConfig is valid only for FLOAT_MUX_PM1D with UTL_PROPERTY_WITHOUT_CONSTANT_CONSTRAINTS
    void setProperties(FPVI_PR_CONFIG const *const lprConfig) {
      prConfig = lprConfig;
    }

  private:
    TFund _min, _max;
    FPVI_PR_CONFIG const *prConfig;
  };
  typedef FPVI_PR_NUM_PM1D<UTL_PROPERTY_FLOAT_PM1D, FloatM1D> FPVI_PR_FLOAT_PM1D;
  typedef FPVI_PR_NUM_PM1D<UTL_PROPERTY_FLOAT_MUX_PM1D, FloatM1D> FPVI_PR_FLOAT_MUX_PM1D;
  typedef FPVI_PR_NUM_PM1D<UTL_PROPERTY_UNSIGNED_MUX_PM1D, FloatM1D> FPVI_PR_UNSIGNED_MUX_PM1D;

  // Initialize
  class FPVI_PR_INITIALIZE: public UTL_PROPERTY_INT_PINML
  {
  public:
    FPVI_PR_INITIALIZE(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION description) :
      UTL_PROPERTY_INT_PINML(propertyId, description) {}

    void Write(const utl_IPinML& pins, const int& value) override;

  private:
    friend class ::FPVI_DRIVER;

    FPVI_PR_CONFIG *prConfigV;
    FPVI_PR_CONFIG *prConfigI;
    FPVI_PR_CONFIG_MODE *prConfigMode;
    FPVI_PR_CONNECT_PATH *prConnectPath;
    FPVI_PR_CONNECT_MODE *prHSConnectMode;
    FPVI_PR_CONNECT_MODE *prLSConnectMode;
    FPVI_PR_GATE_STATE *prGateState;
    FPVI_PR_GATE_MODE *prGateMode;
    FPVI_PR_FLOAT_MUX_PM1D *prGateTime;
    FPVI_PR_TRIGGER_STATUS *prMeasureTriggerStatusStart;
    FPVI_PR_TRIGGER_STATUS *prMeasureTriggerStatusStep;
    UTL_PROPERTY_STRING_MUX_PM1D *prMeasureTriggerSyncRefStart;
    UTL_PROPERTY_STRING_MUX_PM1D *prMeasureTriggerSyncRefStep;
    UTL_PROPERTY_INT_MUX_PM1D *prMeasureTriggerSyncRefLineStart;
    UTL_PROPERTY_INT_MUX_PM1D *prMeasureTriggerSyncRefLineStep;
    FPVI_PR_CLAMP_MAX *prClampIMax;
    FPVI_PR_CLAMP_MIN *prClampIMin;
    FPVI_PR_CLAMP_MAX *prClampVMax;
    FPVI_PR_CLAMP_MIN *prClampVMin;
    FPVI_PR_FLOAT_MUX_PM1D *prForceV;
    FPVI_PR_FORCEV_SETUP *prForceVSetup;
    FPVI_PR_FLOAT_MUX_PM1D *prForceVRange;
    FPVI_PR_FLOAT_MUX_PM1D *prForceI;
    FPVI_PR_FORCEI_SETUP *prForceISetup;
    FPVI_PR_FLOAT_MUX_PM1D *prForceIRange;
    FPVI_PR_FORCE_TYPE *prForceType;
    FPVI_PR_MEASURE_INITIALIZE *prMeasureInitialize;
    UTL_PROPERTY_FLOAT_MUX_PM1D *prInvalidMeasureValue;
    FPVI_PR_MEASURE_SETUP *prMeasureSetup;
    FPVI_PR_FLOAT_MUX_PM1D *prMeasureVRange;
    UTL_PROPERTY_FLOAT_MUX_PM1D *prMeasureVRangeHw;
    FPVI_PR_FLOAT_MUX_PM1D *prMeasureIRange;
    FPVI_PR_UNSIGNED_MUX_PM1D *prMeasureSamples;
    FPVI_PR_FLOAT_MUX_PM1D *prMeasureDelay;
    FPVI_PR_MEASURE_FILTER_TYPE *prMeasureFilterType;
    FPVI_PR_MEASURE_METHOD *prMeasureMethod;
    FPVI_PR_MEASURE_TYPE *prMeasureType;
    FPVI_PR_MEASURE_MODE *prMeasureMode;
    FPVI_PR_READ_MEASURE_AVERAGE *prReadMeasureAverage;
    FPVI_PR_RIPPLE_CONNECT_PATH *prRippleConnectPath;
    FPVI_PR_RIPPLE_MODE *prRippleMode;
    FPVI_PR_FLOAT_PM1D *prRippleGain;
    FPVI_PR_BANDWIDTH_FREQUENCY *prBandwidthFrequency;
    FPVI_PR_AMMETER_COMPENSATION *prAmmeterCompensation;
    FPVI_PR_COMPENSATIONV_TYPE *prCompensationVType;
    FPVI_PR_FLOAT_MUX_PM1D *prCompensationVCLoad;
    FPVI_PR_TRANSIENTDETECT_SETUP *prTransientDetectSetup;
    FPVI_PR_TRANSIENTDETECT_ENABLE *prTransientDetectEnable;
    FPVI_PR_TRANSIENTDETECT_MODE *prTransientDetectMode;
    FPVI_PR_MEASURE_TYPE *prTransientDetectType;
    FPVI_PR_FLOAT_MUX_PM1D *prTransientDetectHiLim;
    FPVI_PR_FLOAT_MUX_PM1D *prTransientDetectLoLim;
    FPVI_PR_RAILS_AUTO_ENABLED *prRailsAutoEnabled;
    FPVI_PR_FLOAT_MUX_PM1D *prVrailMax;
    FPVI_PR_FLOAT_MUX_PM1D *prVrailMin;
    FPVI_PR_RAILS_MODE *prRailsMode;
    UTL_PROPERTY_FLOAT_MUX_PM1D *prPerChannelClampVMax;
    UTL_PROPERTY_FLOAT_MUX_PM1D *prPerChannelClampVMin;
    UTL_PROPERTY_FLOAT_MUX_PM1D *prPerChannelClampIMax;
    UTL_PROPERTY_FLOAT_MUX_PM1D *prPerChannelClampIMin;
    UTL_PROPERTY_FLOAT_MUX_PM1D *prPerChannelIRange;
    UTL_PROPERTY_INT_MUX_PM1D *prNumStackSlaves;
  };

  // Ganging Config
  class FPVI_PR_CONFIG_SETUP : public UTL_PROPERTY_STRUCT_PINML
  {
  public:
    FPVI_PR_CONFIG_SETUP(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION description);
    bool Validate(utl_IPinML const &pins, const UTL_GENERIC_STRUCT& value) const override;
    void Write(utl_IPinML const &pins, const UTL_GENERIC_STRUCT& value) override;
    void setProperties(FPVI_PR_CONFIG *lprConfigV,
                       FPVI_PR_FLOAT_MUX_PM1D *lprMeasureVRange,
                       FPVI_PR_CLAMP_MIN *lprClampVMin,
                       FPVI_PR_CLAMP_MAX *lprClampVMax,
                       FPVI_PR_CONFIG *lprConfigI,
                       FPVI_PR_FLOAT_MUX_PM1D *lprMeasureIRange,
                       FPVI_PR_CLAMP_MIN *lprClampIMin,
                       FPVI_PR_CLAMP_MAX *lprClampIMax,
                       FPVI_PR_CONFIG_MODE *prConfigMode, 
                       FPVI_PR_GATE_STATE *prGateState,
                       FPVI_PR_CONNECT_SETUP *prConnectSetup,
                       UTL_PROPERTY_INT_MUX_PM1D *prNumStackSlaves,
                       FPVI_PR_RAILSV_SETUP *prRailsVSetup,
                       UTL_PROPERTY_BOOL_MUX_PM1D *prRailsAutoEnabled,
                       UTL_PROPERTY_FLOAT_MUX_PM1D *lprPerChannelClampVMax,
                       UTL_PROPERTY_FLOAT_MUX_PM1D *lprPerChannelClampVMin,
                       UTL_PROPERTY_FLOAT_MUX_PM1D *lprPerChannelClampIMax,
                       UTL_PROPERTY_FLOAT_MUX_PM1D *lprPerChannelClampIMin,
                       UTL_PROPERTY_BOOL_MUX_PM1D *lprConfigVChanged,
                       UTL_PROPERTY_FLOAT_MUX_PM1D* prMeasureVRangeHw);

  private:
    void SetPinsIndependent(utl_IPinML const &pins);

    FPVI_PR_CONFIG *prConfigV;
    FPVI_PR_FLOAT_MUX_PM1D *prMeasureVRange;
    FPVI_PR_CLAMP_MIN *prClampVMin;
    FPVI_PR_CLAMP_MAX *prClampVMax;
    FPVI_PR_CONFIG *prConfigI;
    FPVI_PR_FLOAT_MUX_PM1D *prMeasureIRange;
    FPVI_PR_CLAMP_MIN *prClampIMin;
    FPVI_PR_CLAMP_MAX *prClampIMax;
    FPVI_PR_CONFIG_MODE *prConfigMode;
    FPVI_PR_GATE_STATE *prGateState;
    FPVI_PR_CONNECT_SETUP *prConnectSetup;
    UTL_PROPERTY_INT_MUX_PM1D *prNumStackSlaves;
    FPVI_PR_RAILSV_SETUP *prRailsVSetup;
    UTL_PROPERTY_BOOL_MUX_PM1D *prRailsAutoEnabled;
    UTL_PROPERTY_FLOAT_MUX_PM1D* prPerChannelClampVMax;
    UTL_PROPERTY_FLOAT_MUX_PM1D* prPerChannelClampVMin;
    UTL_PROPERTY_FLOAT_MUX_PM1D* prPerChannelClampIMax;
    UTL_PROPERTY_FLOAT_MUX_PM1D* prPerChannelClampIMin;
    UTL_PROPERTY_BOOL_MUX_PM1D* prConfigVChanged;
    UTL_PROPERTY_FLOAT_MUX_PM1D* prMeasureVRangeHw;
  };

  // Connect
  class FPVI_PR_CONNECT_SETUP : public UTL_PROPERTY_STRUCT_PINML
  {
  public:
    FPVI_PR_CONNECT_SETUP(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION description, int maxResources, unsigned numMuxPath);
    ~FPVI_PR_CONNECT_SETUP();

    bool Validate(utl_IPinML const &pins, const UTL_GENERIC_STRUCT& value) const;
    void Write(utl_IPinML const &pins, const UTL_GENERIC_STRUCT& value);

    void setProperties(FPVI_PR_CONNECT_MODE *prHSConnectMode,
                       FPVI_PR_CONNECT_MODE *prLSConnectMode,
                       FPVI_PR_CONNECT_PATH *prConnectPath,
                       FPVI_PR_GATE_STATE *prGateState);
    static void updateConnectSettlingDelay(CONNECT_STATE state, double &currentUs);
    // segRsrc must be resources in same segment
    void updateRlyGndCommon(const Core::Resource &segRsrc);
    // update relay open/close states for resources
    void setRelayCache(const Core::Resource &rsrc, uint32_t mask, uint32_t val);
    // returns settling delay us for relay connect
    double connectRelays(const Core::Resource &fclRsrc, const Core::Resource &localRsrc, const Core::Resource &vmRsrc, const Core::Resource &remoteRsrc, const std::vector<int> &fclInstances, const std::vector<int> &localInstances, const std::vector<int> &vmInstances, const std::vector<int> &remoteInstances);

  private:

    void setRelayCache(int instance, uint32_t mask, uint32_t val);
    uint32_t getRelayCache(int instance) { return aryRelayCache[instance / numMuxPath]; }

    FPVI_PR_CONNECT_MODE *prHSConnectMode;
    FPVI_PR_CONNECT_MODE *prLSConnectMode;
    FPVI_PR_CONNECT_PATH *prConnectPath;
    FPVI_PR_GATE_STATE *prGateState;

    const unsigned numMuxPath;
    uint32_t *aryRelayCache; // a fixed array to keep previous relay value
  };

  class FPVI_PR_CONNECT_PATH: public UTL_PROPERTY_ENUM_MUX_PM1D<VI_CONNECT_PATH>
  {
  public:
    FPVI_PR_CONNECT_PATH(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION description, int numRsrcPerBucket, int numRsrcPerChannel, VI_CONNECT_PATH init, const std::vector<VI_CONNECT_PATH> &constraints):
      UTL_PROPERTY_ENUM_MUX_PM1D<VI_CONNECT_PATH> (propertyId, description, numRsrcPerBucket, init, numRsrcPerChannel, constraints), prHSConnectMode(nullptr) {}

    void Get(const utl_IPinML& pins, VIConnectPathM1D& value) override;

    void setProperties(FPVI_PR_CONNECT_MODE const *lprHSConnectMode) {
      prHSConnectMode = lprHSConnectMode;
    }

  private:
    FPVI_PR_CONNECT_MODE const *prHSConnectMode;
  };

  class FPVI_PR_GATE_STATE : public UTL_PROPERTY_ENUM_MUX_PM1D<VI_GATE_STATE>
  {
  public:
    FPVI_PR_GATE_STATE(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION description, int numRsrcPerBucket, VI_GATE_STATE init, unsigned numMuxPath, std::vector<VI_GATE_STATE> const &constraints);

    void SetCache(int instance, const int value) override;
    bool Validate(utl_IPinML const &pins, VIGateStateM1D const &value) const override;
    void Write(utl_IPinML const &pins, VIGateStateM1D const &value) override;

    void setProperties(FPVI_PR_CONFIG_MODE const *prConfigMode,
                       FPVI_PR_CONNECT_MODE const *prHSConnectMode,
                       FPVI_PR_FORCE_TYPE *prForceType,
                       FPVI_PR_FORCEV_SETUP *prForceVSetup, // TODO maybe the force related information could be retrieve from this property.
                       FPVI_PR_FLOAT_MUX_PM1D const *prForceV,
                       FPVI_PR_FLOAT_MUX_PM1D const *prMeasureIRange,
                       FPVI_PR_CLAMP_MIN const *prClampIMin,
                       FPVI_PR_CLAMP_MAX const *prClampIMax,
                       FPVI_PR_FORCEI_SETUP *lprForceISetup,
                       FPVI_PR_BANDWIDTH_FREQUENCY const *prBandwidthFrequency,
                       FPVI_PR_FLOAT_MUX_PM1D const *prGateTime,
                       FPVI_PR_FLOAT_MUX_PM1D const *prForceVRange,
                       FPVI_PR_RIPPLE_CONNECT_PATH *prRippleConnectPath);

    void connectGateOff(const Core::Resource &offRsrc, const Core::Resource &hizRsrc);
    void connectGateOn(const Core::Resource &onRsrc);
    void connectSetCache(int instance, const int value, bool isModeVM);
    void setGateState(UTL_SERIALIZER_PHX_ITER &itr, double &settlingTime);

  private:
    FPVI_PR_CONFIG_MODE const *prConfigMode;
    FPVI_PR_CONNECT_MODE const *prHSConnectMode;
    FPVI_PR_FORCE_TYPE *prForceType;
    FPVI_PR_FORCEV_SETUP *prForceVSetup;
    FPVI_PR_FLOAT_MUX_PM1D const *prForceV;
    FPVI_PR_FLOAT_MUX_PM1D const *prMeasureIRange;
    FPVI_PR_CLAMP_MIN const *prClampIMin;
    FPVI_PR_CLAMP_MAX const *prClampIMax;
    FPVI_PR_FORCEI_SETUP *prForceISetup;
    FPVI_PR_BANDWIDTH_FREQUENCY const *prBandwidthFrequency;
    FPVI_PR_FLOAT_MUX_PM1D const *prGateTime;
    FPVI_PR_FLOAT_MUX_PM1D const *prForceVRange;
    UTL_PROPERTY_ENUM_MUX_PM1D<VI_GATE_STATE> prevGateOffState; // keep last user gate off value
    FPVI_PR_RIPPLE_CONNECT_PATH *prRippleConnectPath;

    UTL_SERIALIZE_CRITERIA criteriaGate;
    enum CRITERIA_ID_GATE
    {
      CRITERIA_ID_GATE_GATE_STATE,
      CRITERIA_ID_GATE_GATE_STATE_CACHE,
      CRITERIA_ID_GATE_FORCE_TYPE_CACHE,
      CRITERIA_ID_RIPPLE_CONNECT_PATH_CACHE
    };
  };

  // Trigger
  StringS const emptyString("");
  IntS const disconnectedSyncLine(-1);

  class FPVI_PR_TRIGGER_CONNECT : public UTL_PROPERTY_STRUCT_PINML
  {
  public:
    FPVI_PR_TRIGGER_CONNECT(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION description);

    bool Validate(utl_IPinML const &pins, const UTL_GENERIC_STRUCT &value) const;
    void Write   (utl_IPinML const &pins, const UTL_GENERIC_STRUCT &value);

    void setProperties(FPVI_PR_TRIGGER_STATUS *prMeasureTriggerStatusStart,
                       FPVI_PR_TRIGGER_STATUS *prMeasureTriggerStatusStep,
                       UTL_PROPERTY_STRING_MUX_PM1D *prMeasureTriggerSyncRefStart,
                       UTL_PROPERTY_STRING_MUX_PM1D *prMeasureTriggerSyncRefStep,
                       UTL_PROPERTY_INT_MUX_PM1D *prMeasureTriggerSyncRefLineStart,
                       UTL_PROPERTY_INT_MUX_PM1D *prMeasureTriggerSyncRefLineStep,
                       FPVI_PR_TRIGGER_STATUS *prSourceTriggerStatusStart,
                       FPVI_PR_TRIGGER_STATUS *prSourceTriggerStatusStep,
                       FPVI_PR_TRIGGER_STATUS *prSourceTriggerStatusGate,
                       UTL_PROPERTY_STRING_MUX_PM1D *prSourceTriggerSyncRefStart,
                       UTL_PROPERTY_STRING_MUX_PM1D *prSourceTriggerSyncRefStep,
                       UTL_PROPERTY_STRING_MUX_PM1D *prSourceTriggerSyncRefGate,
                       UTL_PROPERTY_INT_MUX_PM1D *prSourceTriggerSyncRefLineStart,
                       UTL_PROPERTY_INT_MUX_PM1D *prSourceTriggerSyncRefLineStep,
                       UTL_PROPERTY_INT_MUX_PM1D *prSourceTriggerSyncRefLineGate,
                       FPVI_PR_GATE_MODE *prGateMode,
                       FPVI_PR_FLOAT_MUX_PM1D *prGateTime);

  private:
    FPVI_PR_TRIGGER_STATUS *prMeasureTriggerStatusStart;
    FPVI_PR_TRIGGER_STATUS *prMeasureTriggerStatusStep;
    UTL_PROPERTY_STRING_MUX_PM1D *prMeasureTriggerSyncRefStart;
    UTL_PROPERTY_STRING_MUX_PM1D *prMeasureTriggerSyncRefStep;
    UTL_PROPERTY_INT_MUX_PM1D *prMeasureTriggerSyncRefLineStart;
    UTL_PROPERTY_INT_MUX_PM1D *prMeasureTriggerSyncRefLineStep;
    FPVI_PR_TRIGGER_STATUS *prSourceTriggerStatusStart;
    FPVI_PR_TRIGGER_STATUS *prSourceTriggerStatusStep;
    FPVI_PR_TRIGGER_STATUS *prSourceTriggerStatusGate;
    UTL_PROPERTY_STRING_MUX_PM1D *prSourceTriggerSyncRefStart;
    UTL_PROPERTY_STRING_MUX_PM1D *prSourceTriggerSyncRefStep;
    UTL_PROPERTY_STRING_MUX_PM1D *prSourceTriggerSyncRefGate;
    UTL_PROPERTY_INT_MUX_PM1D *prSourceTriggerSyncRefLineStart;
    UTL_PROPERTY_INT_MUX_PM1D *prSourceTriggerSyncRefLineStep;
    UTL_PROPERTY_INT_MUX_PM1D *prSourceTriggerSyncRefLineGate;
    FPVI_PR_GATE_MODE *prGateMode;
    FPVI_PR_FLOAT_MUX_PM1D *prGateTime;
  };

  // Clamps
  // The current clamps depend on the measure range in two ways:
  // - Can't be bigger than it, but the desired behavior is that we are silent
  // about it and restore the clamps when the range allows that.
  // - Can't be closer to zero than 4% of the measure range.
  class FPVI_PR_CLAMP_MIN: public UTL_PROPERTY_FLOAT_MUX_PM1D
  {
  public:
    FPVI_PR_CLAMP_MIN (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION description, int numRsrcPerBucket, double mini, double init, unsigned numMuxPath):
        UTL_PROPERTY_FLOAT_MUX_PM1D (propertyId, description, numRsrcPerBucket, init, numMuxPath),
        prConfig(nullptr),
        _min(mini) {}

    void GetConstraints(utl_IPinML const &pins, FloatM1D &mini, FloatM1D &maxi) const override;
    //TODO: investigate whether ganging need to be considered
    void GetConstraints(int hwType, double &mini, double &maxi) const override {mini = _min; maxi = 0;}

    void setProperties(UTL_PROPERTY_FLOAT_MUX_PM1D *lprConfig) {prConfig = lprConfig;}

    private:
    UTL_PROPERTY_FLOAT_MUX_PM1D *prConfig;
    double _min;
  };

  class FPVI_PR_CLAMP_MAX: public UTL_PROPERTY_FLOAT_MUX_PM1D
  {
  public:
    FPVI_PR_CLAMP_MAX (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION description, int numRsrcPerBucket, double maxi, double init, unsigned numMuxPath):
        UTL_PROPERTY_FLOAT_MUX_PM1D (propertyId, description, numRsrcPerBucket, init, numMuxPath),
        prConfig(nullptr),
        _max(maxi) {}

    void GetConstraints(utl_IPinML const &pins, FloatM1D &mini, FloatM1D &maxi) const override;
    //TODO: investigate whether ganging need to be considered
    void GetConstraints(int hwType, double &mini, double &maxi) const override {mini = 0; maxi = _max;}

    void setProperties(UTL_PROPERTY_FLOAT_MUX_PM1D *lprConfig) {prConfig = lprConfig;}
    
    private:
    UTL_PROPERTY_FLOAT_MUX_PM1D *prConfig;
    double _max;
  };

  class ClampIHelper {
    public:
    ClampIHelper(FPVI_PR_CHANNEL_MODE *lprChannelMode, UTL_PROPERTY_FLOAT_MUX_PM1D *lprChannelForceV):
                 prChannelMode(lprChannelMode),
                 prChannelForceV(lprChannelForceV){}

    // getClampRegValuesForGanged: use when clampMax, clampMin, and range are ganged values
    void getClampRegValuesForGanged(const utl_PinSRec &pinRsrc, double clampMax, double clampMin, const double range, const VI_CONFIG_MODE configMode);
    // getClampRegValues: use when clampMax, clampMin, and range are channel values
    void getClampRegValues(const Core::Resource &rsrc, double clampMax, double clampMin, double range, const VI_CONFIG_MODE configMode, double force);
    // writeClampRegValues: writes the clampRegValues and forceRegValues that were set (during getClampRegValues) to hw
    void writeClampRegValues(Core::Register &reg);

    private:
    FPVI_PR_CHANNEL_MODE *prChannelMode;
    UTL_PROPERTY_FLOAT_MUX_PM1D *prChannelForceV;
    Core::ResourceMemory<unsigned> clampRegR0Values; //Negitive Clamp
    Core::ResourceMemory<unsigned> clampRegR1Values; //Positive Clamp
    Core::ResourceMemory<unsigned> forceRegValues;
  };

  // Force
  // FPVI_PR_FORCE_TYPE predeclared above due to dependency
  // This property implements the force voltage setup.
  // The current clamps are tied to the measure current range. If a value outside of that
  // range is passed, the corresponding clamp will be set to the maximum possible absolute
  // value for the range and if a higher range that can accommodate the clamp setting is
  // selected later on, the correct clamp value will be set automatically. In other words, the
  // driver will always try to accommodate the clamp setting while clamps, ranges and modes
  // are being changed, and if it can not, it will use the maximum possible absolute value for the
  // current range.
  class FPVI_PR_FORCEV_SETUP : public UTL_PROPERTY_STRUCT_PINML
  {
  public:
    FPVI_PR_FORCEV_SETUP(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION description);

    bool Validate(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value) const override;
    void Write(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value) override;
    void setProperties(FPVI_PR_FLOAT_MUX_PM1D *lprForceV,
                       FPVI_PR_FLOAT_MUX_PM1D *lprForceVRange,
                       FPVI_PR_FORCE_TYPE *lprForceType,
                       FPVI_PR_FLOAT_MUX_PM1D *lprMeasureIRange,
                       FPVI_PR_CLAMP_MIN *lprClampIMin,
                       FPVI_PR_CLAMP_MAX *lprClampIMax,
                       FPVI_PR_GATE_STATE *lprGateState,
                       FPVI_PR_CONFIG_MODE *lprConfigMode,
                       FPVI_PR_CONFIG *lprConfigI,
                       FPVI_PR_BANDWIDTH_FREQUENCY *lprBandwidthFrequency,
                       UTL_PROPERTY_BOOL_MUX_PM1D *lprRailsAutoEnabled,
                       FPVI_PR_FLOAT_MUX_PM1D *lprVrailMin,
                       FPVI_PR_FLOAT_MUX_PM1D *lprVrailMax,
                       FPVI_PR_RAILS_MODE *prRailsMode,
                       FPVI_PR_RAILSV_SETUP *prRailsVSetup,
                       FPVI_PR_AMMETER_COMPENSATION *lprAmmeterCompensation,
                       FPVI_PR_CHANNEL_MODE *prChannelMode,
                       UTL_PROPERTY_FLOAT_MUX_PM1D *prChannelForceV,
                       UTL_PROPERTY_FLOAT_MUX_PM1D *lprPerChannelClampIMax,
                       UTL_PROPERTY_FLOAT_MUX_PM1D *lprPerChannelClampIMin,
                       UTL_PROPERTY_FLOAT_MUX_PM1D *lprPerChannelIRange);

    void trimClampsToRange(double& clampMax, double& clampMin, double irange);
    void trimClampsToRange(double& clampMax, double& clampMin, double irange, bool positive, int multiplier = 1.0);
    void forceVSetup(const utl_PinSRec &pinRsrc, const double vforce, const double vrange, const bool continuous, const int stackMultiplier, const int gangMultiplie, Core::Register& reg) const;
    void clampISetup(const Core::Resource &rsrc, double clampMax, double clampMin, const double chanForceV, double range, const VI_CONFIG_MODE configMode, Core::Register &reg);
    void setForceVWithIClamps(const utl_PinSRec& pinSRec, const double vforce, const double vrange, const double clampMin, const double clampMax, const int stackMultiplier, double &settlingTime, Core::Register &reg);

  private:
    FPVI_PR_FLOAT_MUX_PM1D *prForceV;
    FPVI_PR_FLOAT_MUX_PM1D *prForceVRange;
    FPVI_PR_FORCE_TYPE *prForceType;
    FPVI_PR_FLOAT_MUX_PM1D *prMeasureIRange;
    FPVI_PR_CLAMP_MIN *prClampIMin;
    FPVI_PR_CLAMP_MAX *prClampIMax;
    FPVI_PR_GATE_STATE *prGateState;
    FPVI_PR_CONFIG_MODE *prConfigMode;
    FPVI_PR_CONFIG *prConfigI;
    FPVI_PR_BANDWIDTH_FREQUENCY *prBandwidthFrequency;
    UTL_PROPERTY_BOOL_MUX_PM1D *prRailsAutoEnabled;
    FPVI_PR_FLOAT_MUX_PM1D *prVrailMin;
    FPVI_PR_FLOAT_MUX_PM1D *prVrailMax;
    FPVI_PR_RAILS_MODE *prRailsMode;
    FPVI_PR_RAILSV_SETUP *prRailsVSetup;
    FPVI_PR_AMMETER_COMPENSATION *prAmmeterCompensation;
    FPVI_PR_CHANNEL_MODE *prChannelMode;
    UTL_PROPERTY_FLOAT_MUX_PM1D *prChannelForceV;
    UTL_PROPERTY_FLOAT_MUX_PM1D *prPerChannelClampIMax;
    UTL_PROPERTY_FLOAT_MUX_PM1D *prPerChannelClampIMin;
    UTL_PROPERTY_FLOAT_MUX_PM1D *prPerChannelIRange;
  };

  class FPVI_PR_FORCEI_SETUP : public UTL_PROPERTY_STRUCT_PINML
  {
  public:
    FPVI_PR_FORCEI_SETUP(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION description);

    bool Validate(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value) const override;
    void Write(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value) override;

    void setProperties(FPVI_PR_CONFIG_MODE *lprConfigMode,
                       FPVI_PR_CLAMP_MIN *lprClampVMin,
                       FPVI_PR_CLAMP_MAX *lprClampVMax,
                       FPVI_PR_CLAMP_MIN *lprClampIMin,
                       FPVI_PR_CLAMP_MAX *lprClampIMax,
                       FPVI_PR_FORCE_TYPE *lprForceType,
                       FPVI_PR_FLOAT_MUX_PM1D *lprForceI,
                       FPVI_PR_FLOAT_MUX_PM1D *lprForceIRange,
                       FPVI_PR_CHANNEL_MODE *lprChannelMode,
                       FPVI_PR_FLOAT_MUX_PM1D *lprMeasureVRange,
                       FPVI_PR_FLOAT_MUX_PM1D *lprMeasureIRange,
                       UTL_PROPERTY_BOOL_MUX_PM1D *lprRailsAutoEnabled,
                       FPVI_PR_AMMETER_COMPENSATION *lprAmmeterCompensation,
                       FPVI_PR_TRANSIENTDETECT_SETUP *lprTransientDetectSetup,
                       FPVI_PR_RAILS_MODE *lprRailsMode,
                       FPVI_PR_RAILSV_SETUP *lprRailsVSetup,
                       UTL_PROPERTY_FLOAT_MUX_PM1D* lprChannelForceV,
                       FPVI_PR_FORCEV_SETUP *lprForceVSetup,
                       UTL_PROPERTY_FLOAT_MUX_PM1D *lprPerChannelClampVMax,
                       UTL_PROPERTY_FLOAT_MUX_PM1D *lprPerChannelClampVMin);

    bool checkVClamps(const double vClampMin, const double vClampMax, const int multiplier) const;
    void forceISetup(const Core::ResourceItem &rItem, const Core::Resource &rsrc, const double iforce, const double irange, const int stackMultiplier, const int gangMultiplier, Core::Register &reg);
    void clampVSetup(const Core::ResourceItem &rsrcItem, const Core::Resource &rsrc, double clampMax, double clampMin, Core::Register &reg);
    void setForceIWithVClamps(const utl_PinSRec& pinSRec, const double iForce, const double iRange, double clampMin, double clampMax, const bool isCalledFromMclExecutive, Core::Register &reg);
  private:
    double channelRatio(const double gangMultiplier, const double stackMultiplier) const;
  private:
    FPVI_PR_CONFIG_MODE *prConfigMode;
    FPVI_PR_CLAMP_MIN *prClampVMin;
    FPVI_PR_CLAMP_MAX *prClampVMax;
    FPVI_PR_CLAMP_MIN *prClampIMin;
    FPVI_PR_CLAMP_MAX *prClampIMax;
    FPVI_PR_FORCE_TYPE *prForceType;
    FPVI_PR_FLOAT_MUX_PM1D *prForceI;
    FPVI_PR_FLOAT_MUX_PM1D *prForceIRange;
    FPVI_PR_CHANNEL_MODE *prChannelMode;
    FPVI_PR_FLOAT_MUX_PM1D *prMeasureVRange;
    FPVI_PR_FLOAT_MUX_PM1D *prMeasureIRange;
    UTL_PROPERTY_BOOL_MUX_PM1D *prRailsAutoEnabled;
    FPVI_PR_AMMETER_COMPENSATION *prAmmeterCompensation;
    FPVI_PR_TRANSIENTDETECT_SETUP *prTransientDetectSetup;
    FPVI_PR_RAILS_MODE *prRailsMode;
    FPVI_PR_RAILSV_SETUP *prRailsVSetup;
    UTL_PROPERTY_FLOAT_MUX_PM1D* prChannelForceV;
    FPVI_PR_FORCEV_SETUP *prForceVSetup;
    UTL_PROPERTY_FLOAT_MUX_PM1D* prPerChannelClampVMax;
    UTL_PROPERTY_FLOAT_MUX_PM1D* prPerChannelClampVMin;
  };

  // Measure
  class FPVI_PR_MEASURE_INITIALIZE : public UTL_PROPERTY_INT_PINML
  {
  public:
    FPVI_PR_MEASURE_INITIALIZE(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION description);

    bool Validate(const utl_IPinML& pins, int const &value) const override;
    void Write(const utl_IPinML& pins, const int& value) override;

    void setProperties(FPVI_PR_CONFIG_MODE *lprConfigMode,
                       FPVI_PR_CHANNEL_MODE *lprChannelMode,
                       UTL_PROPERTY_FLOAT_MUX_PM1D *lprChannelForceV,
                       FPVI_PR_FORCEV_SETUP *lprForceVSetup,
                       FPVI_PR_FLOAT_MUX_PM1D *lprForceIRange,
                       UTL_PROPERTY_FLOAT_MUX_PM1D *lprInvalidMeasureValue,
                       FPVI_PR_FLOAT_MUX_PM1D *lprMeasureVRange,
                       UTL_PROPERTY_FLOAT_MUX_PM1D *lprMeasureVRangeHw,
                       FPVI_PR_FLOAT_MUX_PM1D *lprMeasureIRange,
                       FPVI_PR_UNSIGNED_MUX_PM1D *lprMeasureSamples,
                       FPVI_PR_FLOAT_MUX_PM1D *lprMeasureDelay,
                       FPVI_PR_MEASURE_TYPE *lprMeasureType,
                       FPVI_PR_MEASURE_FILTER_TYPE *lprMeasureFilterType,
                       FPVI_PR_FORCE_TYPE const *lprForceType,
                       FPVI_PR_CLAMP_MIN const *lprClampIMin,
                       FPVI_PR_CLAMP_MAX const *lprClampIMax);

  private:
    FPVI_PR_CONFIG_MODE *prConfigMode;
    FPVI_PR_CHANNEL_MODE *prChannelMode;
    UTL_PROPERTY_FLOAT_MUX_PM1D *prChannelForceV;
    FPVI_PR_FORCEV_SETUP *prForceVSetup;
    FPVI_PR_FLOAT_MUX_PM1D *prForceIRange;
    UTL_PROPERTY_FLOAT_MUX_PM1D *prInvalidMeasureValue;
    FPVI_PR_FLOAT_MUX_PM1D *prMeasureVRange;
    UTL_PROPERTY_FLOAT_MUX_PM1D *prMeasureVRangeHw;
    FPVI_PR_FLOAT_MUX_PM1D *prMeasureIRange;
    FPVI_PR_UNSIGNED_MUX_PM1D *prMeasureSamples;
    FPVI_PR_FLOAT_MUX_PM1D *prMeasureDelay;
    FPVI_PR_MEASURE_TYPE *prMeasureType;
    FPVI_PR_MEASURE_FILTER_TYPE *prMeasureFilterType;
    FPVI_PR_FORCE_TYPE const *prForceType;
    FPVI_PR_CLAMP_MIN const *prClampIMin;
    FPVI_PR_CLAMP_MAX const *prClampIMax;
  };

  class FPVI_PR_MEASURE_SETUP : public UTL_PROPERTY_STRUCT_PINML
  {
  public:
    FPVI_PR_MEASURE_SETUP(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION description);

    bool Validate(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const override;
    void Write   (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) override;

    void setProperties(FPVI_PR_MEASURE_FILTER_TYPE *prMeasureFilterType,
                       FPVI_PR_MEASURE_METHOD      *prMeasureMethod,
                       FPVI_PR_FLOAT_MUX_PM1D      *prMeasureDelay,
                       FPVI_PR_READ_MEASURE_COUNT *prReadMeasureCount,
                       FPVI_PR_MEASURE_TYPE        *prMeasureType,
                       FPVI_PR_MEASURE_MODE        *prMeasureMode,
                       FPVI_PR_GATE_STATE          *prGateState,
                       FPVI_PR_CONNECT_MODE        *prHSConnectMode,
                       FPVI_PR_FORCE_TYPE          *prForceType,
                       FPVI_PR_FORCEV_SETUP        *prForceVSetup,
                       FPVI_PR_FLOAT_MUX_PM1D      *prMeasureVRange,
                       FPVI_PR_FLOAT_MUX_PM1D      *prMeasureIRange,
                       FPVI_PR_FLOAT_MUX_PM1D      *prForceIRange,
                       FPVI_PR_CLAMP_MIN           *prClampIMin,
                       FPVI_PR_CLAMP_MAX           *prClampIMax,
                       FPVI_PR_CONFIG_MODE         *prConfigMode,
                       FPVI_PR_UNSIGNED_MUX_PM1D   *prMeasureSamples,
                       FPVI_PR_TIMEOUT             *prTimeout,
                       UTL_PROPERTY_INT_MUX_PM1D   *prNumStackSlaves,
                       FPVI_PR_CHANNEL_MODE        *prChannelMode,
                       UTL_PROPERTY_FLOAT_MUX_PM1D *prChannelForceV,
                       UTL_PROPERTY_FLOAT_MUX_PM1D *prMeasureVRangeHw,
                       FPVI_PR_TRIGGER_STATUS *prMeasureTriggerStatusStart,
                       FPVI_PR_TRIGGER_STATUS *prMeasureTriggerStatusStep,
                       UTL_PROPERTY_INT_MUX_PM1D *prMeasureTriggerSyncRefLineStart,
                       UTL_PROPERTY_INT_MUX_PM1D *prMeasureTriggerSyncRefLineStep);

    void StartMeasure(const utl_IPinML& pins, const UTL_VI_MEASURE_SETUP_STRUCT& val);
    void StartAtomicMeasure(const utl_IPinML& pins, const UTL_VI_MEASURE_SETUP_STRUCT& val);

    MeasTagItr getMeasureTagItr(const int instance);
    void addMeasureTag(const int instance, const MeasTag tag);
    MeasTag *getNextMeasureTag(MeasTagItr tagItr);
    void popMeasureTags(MeasTagItr tagItr, const unsigned samples);
    void clearMeasureTags(const int instance);
    void enableSwAveraging(const bool enable);

    bool useSwAveraging{false};

  private:
    FPVI_PR_MEASURE_FILTER_TYPE *prMeasureFilterType;
    FPVI_PR_MEASURE_METHOD      *prMeasureMethod;
    FPVI_PR_FLOAT_MUX_PM1D      *prMeasureDelay;
    FPVI_PR_READ_MEASURE_COUNT *prReadMeasureCount;
    FPVI_PR_MEASURE_TYPE        *prMeasureType;
    FPVI_PR_MEASURE_MODE        *prMeasureMode;
    FPVI_PR_GATE_STATE          *prGateState;
    FPVI_PR_CONNECT_MODE        *prHSConnectMode;
    FPVI_PR_FORCE_TYPE          *prForceType;
    FPVI_PR_FORCEV_SETUP        *prForceVSetup;
    FPVI_PR_FLOAT_MUX_PM1D      *prMeasureVRange;
    FPVI_PR_FLOAT_MUX_PM1D      *prMeasureIRange;
    FPVI_PR_FLOAT_MUX_PM1D      *prForceIRange;
    FPVI_PR_CLAMP_MIN           *prClampIMin;
    FPVI_PR_CLAMP_MAX           *prClampIMax;
    FPVI_PR_CONFIG_MODE         *prConfigMode;
    FPVI_PR_UNSIGNED_MUX_PM1D   *prMeasureSamples;
    FPVI_PR_TIMEOUT             *prTimeout;
    UTL_PROPERTY_INT_MUX_PM1D   *prNumStackSlaves;
    FPVI_PR_CHANNEL_MODE        *prChannelMode;
    UTL_PROPERTY_FLOAT_MUX_PM1D *prChannelForceV;
    UTL_PROPERTY_FLOAT_MUX_PM1D *prMeasureVRangeHw;
    FPVI_PR_TRIGGER_STATUS *prMeasureTriggerStatusStart;
    FPVI_PR_TRIGGER_STATUS *prMeasureTriggerStatusStep;
    UTL_PROPERTY_INT_MUX_PM1D *prMeasureTriggerSyncRefLineStart;
    UTL_PROPERTY_INT_MUX_PM1D *prMeasureTriggerSyncRefLineStep;

    UTL_SERIALIZE_CRITERIA criteriaMvAtomic;
    UTL_SERIALIZE_CRITERIA criteriaMiAtomic;

    enum CRITERIA_ID_MEAS_ATOMIC // TODO why the word atomic?
    {
      CRITERIA_ID_MEAS_ATOMIC_MEASURE_SAMPLES_CACHE, // keep the order of first three criteria because MI only uses these three
      CRITERIA_ID_MEAS_ATOMIC_FILTER_TYPE_CACHE,
      CRITERIA_ID_MEAS_ATOMIC_MEASURE_DELAY_CACHE,
      CRITERIA_ID_MEAS_ATOMIC_MEASURE_TYPE_CACHE,
      CRITERIA_ID_MEAS_ATOMIC_MEASURE_VRANGE_CACHE,
      CRITERIA_ID_MEAS_ATOMIC_NUM_STACK_SLAVES_CACHE,
      CRITERIA_ID_MEAS_ATOMIC_MEASURE_VRANGE_HW_CACHE,
    };

    void measureAvgSamplesSetup(const utl_IPinML& pins, const VI_MEASURE_TYPE measType, const VI_MEASURE_MODE measMode);
    void extendedValidateMeasureDelay(const utl_IPinML& pins, const FloatM1D& delay) const;

    //keep track of samples, range, and type for each measurment per pin(instance)
    MeasTagMap fpviMeasureTags;
  };

  class FPVI_PR_MEASURE_METHOD : public UTL_PROPERTY_ENUM_S<MEASURE_METHOD>
  {
  public:
    FPVI_PR_MEASURE_METHOD(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION description, MEASURE_METHOD init, std::vector<MEASURE_METHOD> constraints);
  };

  class FPVI_PR_MEASURE_CLEAR : public UTL_PROPERTY_INT_PINML
  {
  public:
    FPVI_PR_MEASURE_CLEAR(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION description):
      UTL_PROPERTY_INT_PINML(propertyId, description),
      prMeasureSetup(nullptr) {}

    bool Validate(const utl_IPinML& pins, int const &value) const override;
    void Write(utl_IPinML const &pins, int const &value) override;
    void setProperties(FPVI_PR_MEASURE_SETUP *lprMeasureSetup){
      prMeasureSetup = lprMeasureSetup;
    }
  private:
    FPVI_PR_MEASURE_SETUP *prMeasureSetup;
  };

  class FPVI_PR_READ_MEASURE_AVERAGE : public UTL_PROPERTY_FLOAT_PM1D
  {
  public:
    FPVI_PR_READ_MEASURE_AVERAGE(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION description, int numRsrcPerBucket, double init);

    void Read(const utl_IPinML& pins, FloatM1D& value) override;
    void setProperties(FPVI_PR_FLOAT_MUX_PM1D *prMeasureVRange,
                       FPVI_PR_FLOAT_MUX_PM1D *prMeasureIRange,
                       FPVI_PR_UNSIGNED_MUX_PM1D *prMeasureSamples,
                       FPVI_PR_MEASURE_SETUP *lprMeasureSetup,
                       FPVI_PR_READ_MEASURE_COUNT *lprReadMeasureCount,
                       UTL_PROPERTY_FLOAT_MUX_PM1D *prInvalidMeasureValue,
                       FPVI_PR_MEASURE_TYPE *prMeasureType,
                       FPVI_PR_TIMEOUT *prTimeout);

  private:
    FPVI_PR_FLOAT_MUX_PM1D *prMeasureVRange;
    FPVI_PR_FLOAT_MUX_PM1D *prMeasureIRange;
    FPVI_PR_UNSIGNED_MUX_PM1D *prMeasureSamples;
    FPVI_PR_MEASURE_SETUP *prMeasureSetup;
    FPVI_PR_READ_MEASURE_COUNT *prReadMeasureCount;
    UTL_PROPERTY_FLOAT_MUX_PM1D *prInvalidMeasureValue;
    FPVI_PR_MEASURE_TYPE *prMeasureType;
    FPVI_PR_TIMEOUT *prTimeout;
  };

  class FPVI_PR_READ_MEASURE_SAMPLES : public UTL_PROPERTY_FLOAT_PM2D
  {
  public:
    FPVI_PR_READ_MEASURE_SAMPLES(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION description) :
      UTL_PROPERTY_FLOAT_PM2D(propertyId, description),
      prMeasureVRange(nullptr),
      prMeasureIRange(nullptr),
      prMeasureSamples(nullptr),
      prMeasureSetup(nullptr),
      prReadMeasureCount(nullptr),
      prInvalidMeasureValue(nullptr),
      prMeasureType(nullptr),
      prTimeout(nullptr) {};
    
    void Read(const utl_IPinML& pins, FloatM2D& value) override;
    void setProperties(FPVI_PR_FLOAT_MUX_PM1D      *lprMeasureVRange,
                       UTL_PROPERTY_FLOAT_MUX_PM1D *lprMeasureIRange,
                       FPVI_PR_UNSIGNED_MUX_PM1D   *lprMeasureSamples,
                       FPVI_PR_MEASURE_SETUP *lprMeasureSetup,
                       FPVI_PR_READ_MEASURE_COUNT *lprReadMeasureCount,
                       UTL_PROPERTY_FLOAT_MUX_PM1D *lprInvalidMeasureValue,
                       FPVI_PR_MEASURE_TYPE        *lprMeasureType,
                       FPVI_PR_TIMEOUT             *lprTimeout)
    {
      prMeasureVRange = lprMeasureVRange;
      prMeasureIRange = lprMeasureIRange;
      prMeasureSamples = lprMeasureSamples;
      prMeasureSetup = lprMeasureSetup;
      prReadMeasureCount = lprReadMeasureCount;
      prInvalidMeasureValue = lprInvalidMeasureValue;
      prMeasureType = lprMeasureType;
      prTimeout = lprTimeout;
    }

  private:
    FPVI_PR_FLOAT_MUX_PM1D *prMeasureVRange;
    UTL_PROPERTY_FLOAT_MUX_PM1D *prMeasureIRange;
    FPVI_PR_UNSIGNED_MUX_PM1D *prMeasureSamples;
    FPVI_PR_MEASURE_SETUP *prMeasureSetup;
    FPVI_PR_READ_MEASURE_COUNT *prReadMeasureCount;
    UTL_PROPERTY_FLOAT_MUX_PM1D *prInvalidMeasureValue;
    FPVI_PR_MEASURE_TYPE *prMeasureType;
    FPVI_PR_TIMEOUT *prTimeout;

    void readDmaFifo(const Core::Resource &rsrc, const unsigned int regAddr, const unsigned int count, std::unordered_map<int, Cosmos::ArrayOfInt> &resultmap);
  };

  class FPVI_PR_READ_MEASURE_COUNT : public UTL_PROPERTY_UNSIGNED_MUX_PM1D
  {
  public:
    FPVI_PR_READ_MEASURE_COUNT(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION description, int numRsrcPerBucket, int init, int numMuxPaths) :
      UTL_PROPERTY_UNSIGNED_MUX_PM1D(propertyId, description, numRsrcPerBucket, init, numMuxPaths),
      prTimeout(nullptr) {}

    void Read(const utl_IPinML& pins, UnsignedM1D& value) override;
    void setProperties(FPVI_PR_TIMEOUT* lprTimeout)
    {
      prTimeout = lprTimeout;
    }
  
  private:
    FPVI_PR_TIMEOUT *prTimeout;
  };

  // Ripple
  class FPVI_PR_CONNECT_RIPPLE_SETUP : public UTL_PROPERTY_STRUCT_PINML
  {
  public:
    FPVI_PR_CONNECT_RIPPLE_SETUP(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION description);

    bool Validate(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const override;
    void Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) override;

    void setProperties(FPVI_PR_RIPPLE_CONNECT_PATH* prRippleConnectPath,
                       FPVI_PR_RIPPLE_MODE* prRippleMode,
                       FPVI_PR_GATE_STATE* prGateState);

  private:
    FPVI_PR_RIPPLE_CONNECT_PATH* prRippleConnectPath;
    FPVI_PR_RIPPLE_MODE* prRippleMode;
    FPVI_PR_GATE_STATE* prGateState;
  };

  // Ammeter & Load Compensation
  class FPVI_PR_BANDWIDTH_FREQUENCY : public UTL_PROPERTY_FLOAT_MUX_PM1D
  {
  public:
    FPVI_PR_BANDWIDTH_FREQUENCY(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION description, int numRsrcPerBucket, int numMuxPaths, double mini, double maxi, double init);

    void GetConstraints(double& min, double& max) const { min = _min; max = _max; }

    bool Validate(const utl_IPinML& pins, const FloatM1D& value) const override;
    void Write(const utl_IPinML& pins, const FloatM1D& value) override;

    void setProperties(FPVI_PR_FORCE_TYPE* prForceType,
                       FPVI_PR_FLOAT_MUX_PM1D* prBandwidthGain);

  private:
    double _min, _max;
    FPVI_PR_FORCE_TYPE* prForceType;
    FPVI_PR_FLOAT_MUX_PM1D* prBandwidthGain;
  };

  class FPVI_PR_BANDWIDTH_FACTORS_SETUP : public UTL_PROPERTY_STRUCT_PINML
  {
  public:
    FPVI_PR_BANDWIDTH_FACTORS_SETUP(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION description) :
      UTL_PROPERTY_STRUCT_PINML(propertyId, description),
      prBandwidthGain(nullptr) {}

    bool Validate(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const override;
    void Write   (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) override;

    void setProperties(FPVI_PR_FLOAT_MUX_PM1D *lprBandwidthGain) { prBandwidthGain = lprBandwidthGain; }

  private:
    FPVI_PR_FLOAT_MUX_PM1D* prBandwidthGain;
  };

  class FPVI_PR_BANDWIDTHV_SETUP : public UTL_PROPERTY_STRUCT_PINML
  {
  public:
    FPVI_PR_BANDWIDTHV_SETUP(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION description);

    bool Validate(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const override;
    void Write   (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) override;

    void setProperties(FPVI_PR_FLOAT_MUX_PM1D* prCompensationVCLoad,
                       FPVI_PR_COMPENSATIONV_TYPE* prCompensationVType);

  private:
    FPVI_PR_FLOAT_MUX_PM1D* prCompensationVCLoad;
    FPVI_PR_COMPENSATIONV_TYPE* prCompensationVType;
  };

  class FPVI_PR_DEFAULT_BANDWIDTH: public UTL_PROPERTY_INT_PINML
  {
  public:
    FPVI_PR_DEFAULT_BANDWIDTH(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION description);

    void Write(const utl_IPinML& pins, const int& value) override;
    void setProperties(FPVI_PR_BANDWIDTH_FREQUENCY* prBandwidthFrequency,
                       FPVI_PR_FLOAT_MUX_PM1D* prBandwidthGain);

  private:
    FPVI_PR_BANDWIDTH_FREQUENCY* prBandwidthFrequency;
    FPVI_PR_FLOAT_MUX_PM1D* prBandwidthGain;
  };

  // Waveform
  class FPVI_PR_WAVEFORM_RANGE : public UTL_PROPERTY_FLOAT_MUX_PM1D
  {
  public:
    FPVI_PR_WAVEFORM_RANGE(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxRsrcPerBucket, unsigned maxMuxPath, TFund vmin, TFund vmax, TFund vdef, TFund imin, TFund imax, TFund idef) :
      UTL_PROPERTY_FLOAT_MUX_PM1D(propertyId, usageFlags, maxRsrcPerBucket, UTL_VOID_VALUE, maxMuxPath), // UTL_VOID_VALUE init value indicates no waveform range has been determined // TODO is this used anywhere?
      vmin(vmin), vmax(vmax), imin(imin), imax(imax), vdef(vdef), idef(idef) {
    }
    virtual ~FPVI_PR_WAVEFORM_RANGE() {}

    double GetInitValue(const VI_FORCE_TYPE wfForceType) const; // hides base class version
    void getConstraints(const VI_FORCE_TYPE wfForceType, double &mini, double &maxi) const;

  private:
    double vmin, vmax, imin, imax, vdef, idef;
  };

  class FPVI_PR_WAVEFORM_DELETE : public UTL_PROPERTY_STRUCT_PINML
  {
  public:
    FPVI_PR_WAVEFORM_DELETE(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) :
      UTL_PROPERTY_STRUCT_PINML(propertyId, usageFlags) {}
    virtual ~FPVI_PR_WAVEFORM_DELETE() {}

    bool Validate(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value) const override;
    void Write(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value) override;

    void setProperties(FPVI_PR_TIMEOUT *prTimeout);

  private:
    FPVI_PR_TIMEOUT *prTimeout;
  };

  class FPVI_PR_WAVEFORM_LOAD : public UTL_PROPERTY_STRUCT_PINML
  {
  public:
    FPVI_PR_WAVEFORM_LOAD(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags);
    virtual ~FPVI_PR_WAVEFORM_LOAD() {}

    bool Validate(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value) const override;
    void Write(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value) override;

    void setProperties(FPVI_PR_TIMEOUT *prTimeout,
                       FPVI_PR_UNSIGNED_MUX_PM1D const *prWfLoop,
                       FPVI_PR_UNSIGNED_MUX_PM1D const *prWfSamples,
                       FPVI_PR_FLOAT_MUX_PM1D const *prWfSrate,
                       FPVI_PR_WAVEFORM_RANGE const *prWfRange);

  private:
    FPVI_PR_TIMEOUT *prTimeout;
    FPVI_PR_UNSIGNED_MUX_PM1D const *prWfLoop;
    FPVI_PR_UNSIGNED_MUX_PM1D const *prWfSamples;
    FPVI_PR_FLOAT_MUX_PM1D const *prWfSrate;
    FPVI_PR_WAVEFORM_RANGE const *prWfRange;
  };

  class FPVI_PR_WAVEFORM_PREPARE : public UTL_PROPERTY_INT_PINML
  {
  public:
    FPVI_PR_WAVEFORM_PREPARE(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags);
    virtual ~FPVI_PR_WAVEFORM_PREPARE() {}

    bool Validate(utl_IPinML const &pins, int const &value) const override;
    void Write(utl_IPinML const &pins, int const &value) override;

    void setProperties(FPVI_PR_UNSIGNED_MUX_PM1D *prWfLoop,
                       FPVI_PR_UNSIGNED_MUX_PM1D *prWfSamples,
                       FPVI_PR_FLOAT_MUX_PM1D *prWfSrate,
                       FPVI_PR_WAVEFORM_RANGE *prWfRange,
                       FPVI_PR_PREPARED_SOURCE_TRIGGER_TYPE *prPreparedSourceTriggerType,
                       UTL_PROPERTY_INT_MUX_PM1D *prPreparedSourceTriggerSyncLine,
                       UTL_PROPERTY_STRING_MUX_PM1D *prPreparedSourceTriggerSyncRef,
                       FPVI_PR_TIMEOUT *prTimeout,
                       FPVI_PR_FLOAT_MUX_PM1D const *prForceIRange,
                       FPVI_PR_FLOAT_MUX_PM1D const *prForceVRange,
                       FPVI_PR_FORCE_TYPE const *prForceType,
                       FPVI_PR_TRIGGER_STATUS const *prSourceTriggerStatusStart,
                       FPVI_PR_TRIGGER_STATUS const *prSourceTriggerStatusStep,
                       FPVI_PR_TRIGGER_STATUS const *prSourceTriggerStatusGate,
                       UTL_PROPERTY_STRING_MUX_PM1D const *prSourceTriggerSyncRefStart,
                       UTL_PROPERTY_STRING_MUX_PM1D const *prSourceTriggerSyncRefStep,
                       UTL_PROPERTY_STRING_MUX_PM1D const *prSourceTriggerSyncRefGate,
                       UTL_PROPERTY_INT_MUX_PM1D const *prSourceTriggerSyncRefLineStart,
                       UTL_PROPERTY_INT_MUX_PM1D const *prSourceTriggerSyncRefLineStep,
                       UTL_PROPERTY_INT_MUX_PM1D const *prSourceTriggerSyncRefLineGate);

  private:
    double computeCalVal(Core::ResourceItem const &rsrcItem, int rangeCalIdx, double val) const;
    unsigned encodeAwgVal(double val, double lsb, unsigned mask, unsigned offset) const;

    mutable std::map<int, UTL_DSP_WAVEFORM*> instWFMap;
    mutable bool isPrepareWaveformScalar;
    mutable double   scalarPrepareWfSampleRate;
    mutable unsigned scalarPrepareWfLoopCnt;
    mutable unsigned scalarPrepareWfPoints;
    mutable VIForceTypeS scalarPrepareWfForceType;
    mutable bool   scalarPrepareWfIsRangeSetByUser;
    mutable bool   scalarExpandedSineWaveform;
    mutable double scalarPrepareWfRange;
    mutable double scalarPrepareWfStartLevel;
    mutable double scalarPrepareWfEndLevel;
    mutable double scalarPrepareWfStepSize;
    mutable double scalarPrepareWfAmplitude;
    mutable unsigned int scalarPrepareWfHwWFTypeVal;

    FPVI_PR_UNSIGNED_MUX_PM1D *prWfLoop;
    FPVI_PR_UNSIGNED_MUX_PM1D *prWfSamples;
    FPVI_PR_FLOAT_MUX_PM1D *prWfSrate;
    FPVI_PR_WAVEFORM_RANGE *prWfRange;
    FPVI_PR_TIMEOUT *prTimeout;
    FPVI_PR_FLOAT_MUX_PM1D const *prForceIRange;
    FPVI_PR_FLOAT_MUX_PM1D const *prForceVRange;
    FPVI_PR_FORCE_TYPE const *prForceType;
    FPVI_PR_PREPARED_SOURCE_TRIGGER_TYPE *prPreparedSourceTriggerType;
    UTL_PROPERTY_INT_MUX_PM1D *prPreparedSourceTriggerSyncLine;
    UTL_PROPERTY_STRING_MUX_PM1D *prPreparedSourceTriggerSyncRef;
    FPVI_PR_TRIGGER_STATUS const *prSourceTriggerStatusStart;
    FPVI_PR_TRIGGER_STATUS const *prSourceTriggerStatusStep;
    FPVI_PR_TRIGGER_STATUS const *prSourceTriggerStatusGate;
    UTL_PROPERTY_STRING_MUX_PM1D const *prSourceTriggerSyncRefStart;
    UTL_PROPERTY_STRING_MUX_PM1D const *prSourceTriggerSyncRefStep;
    UTL_PROPERTY_STRING_MUX_PM1D const *prSourceTriggerSyncRefGate;
    UTL_PROPERTY_INT_MUX_PM1D const *prSourceTriggerSyncRefLineStart;
    UTL_PROPERTY_INT_MUX_PM1D const *prSourceTriggerSyncRefLineStep;
    UTL_PROPERTY_INT_MUX_PM1D const *prSourceTriggerSyncRefLineGate;
  };

  class FPVI_PR_WAVEFORM_START : public UTL_PROPERTY_INT_PINML
  {
  public:
    FPVI_PR_WAVEFORM_START(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) :
      UTL_PROPERTY_INT_PINML(propertyId, usageFlags) {}
    virtual ~FPVI_PR_WAVEFORM_START() {}

    bool Validate(utl_IPinML const &pins, int const &value) const override;
    void Write(utl_IPinML const &pins, int const &value) override;

    void setProperties(FPVI_PR_FLOAT_MUX_PM1D *prForceI,
                       FPVI_PR_FLOAT_MUX_PM1D *prForceV,
                       FPVI_PR_TIMEOUT *prTimeout,
                       FPVI_PR_GATE_STATE const *prGateState,
                       FPVI_PR_CONNECT_MODE const *lprHSConnectMode,
                       FPVI_PR_FORCE_TYPE const *prForceType,
                       FPVI_PR_PREPARED_SOURCE_TRIGGER_TYPE const *prPreparedSourceTriggerType,
                       UTL_PROPERTY_INT_MUX_PM1D const *prPreparedSourceSyncLine,
                       UTL_PROPERTY_STRING_MUX_PM1D const *prPreparedSourceSyncRef);

  private:
    FPVI_PR_FLOAT_MUX_PM1D *prForceI;
    FPVI_PR_FLOAT_MUX_PM1D *prForceV;
    FPVI_PR_TIMEOUT *prTimeout;
    FPVI_PR_GATE_STATE const *prGateState;
    FPVI_PR_CONNECT_MODE const *prHSConnectMode;
    FPVI_PR_FORCE_TYPE const *prForceType;
    FPVI_PR_PREPARED_SOURCE_TRIGGER_TYPE const *prPreparedSourceTriggerType;
    UTL_PROPERTY_INT_MUX_PM1D const *prPreparedSourceTriggerSyncLine;
    UTL_PROPERTY_STRING_MUX_PM1D const *prPreparedSourceTriggerSyncRef;
  };

  class FPVI_PR_WAVEFORM_STOP : public UTL_PROPERTY_INT_PINML
  {
  public:
    FPVI_PR_WAVEFORM_STOP(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) :
      UTL_PROPERTY_INT_PINML(propertyId, usageFlags) {}
    virtual ~FPVI_PR_WAVEFORM_STOP() {}

    void Write(utl_IPinML const &pins, int const &value) override;
  };

  class FPVI_PR_WAVEFORM_SETUP_READ : public UTL_PROPERTY_STRUCT_PINML
  {
  public:
    FPVI_PR_WAVEFORM_SETUP_READ(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags);
    virtual ~FPVI_PR_WAVEFORM_SETUP_READ() {}

    bool Validate(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value) const override;
    void Write(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value) override;

    void setProperties(FPVI_PR_FLOAT_MUX_PM1D *prWfSrate,
                       FPVI_PR_WAVEFORM_RANGE *prWfRange);

  private:
    FPVI_PR_FLOAT_MUX_PM1D *prWfSrate;
    FPVI_PR_WAVEFORM_RANGE *prWfRange;
  };

  // Transient Detect
  class FPVI_PR_TRANSIENTDETECT_SETUP : public UTL_PROPERTY_STRUCT_PINML
  {
  public:
    FPVI_PR_TRANSIENTDETECT_SETUP(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION description);

    bool Validate(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value) const override;
    void Write   (utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value) override;

    unsigned d2uTDAC(double limit, RangeInfo const &range, double calOffset, double calGain, bool isVRange);
    void setTransientDetect(Core::Register &reg, double highLimit, double lowLimit, RangeInfo const &range, bool isMeasV, VI_TRANSIENT_STATUS limMode, int slotId, int instrRelId);
    void disableTransientDetect(Core::Register &reg, bool isMeasV);
    void enableTransientDetectILimits(Core::Register &reg, double highLimit, double lowLimit, RangeInfo const &range, VI_TRANSIENT_STATUS limMode, int slotId, int instrRelId); // for use in forceVSetup and forceISetup
    void disableTransientDetectILimits(Core::Register &reg); // for use in forceVSetup and forceISetup

    void setProperties(FPVI_PR_CONFIG *prConfigV,
                       FPVI_PR_CONFIG *prConfigI,
                       FPVI_PR_FLOAT_MUX_PM1D *prMeasureIRange,
                       FPVI_PR_TRANSIENTDETECT_ENABLE *prTransientDetectEnable,
                       FPVI_PR_FLOAT_MUX_PM1D *prTransientDetectHiLim,
                       FPVI_PR_FLOAT_MUX_PM1D *prTransientDetectLoLim,
                       FPVI_PR_TRANSIENTDETECT_MODE *prTransientDetectMode,
                       FPVI_PR_MEASURE_TYPE *prTransientDetectType);

    // These properties are public for TransientDetectHandler
    FPVI_PR_TRANSIENTDETECT_ENABLE *prTransientDetectEnable;
    FPVI_PR_TRANSIENTDETECT_MODE *prTransientDetectMode;
    FPVI_PR_FLOAT_MUX_PM1D *prMeasureIRange;
    FPVI_PR_FLOAT_MUX_PM1D *prTransientDetectHiLim;
    FPVI_PR_FLOAT_MUX_PM1D *prTransientDetectLoLim;

  private:
    FPVI_PR_CONFIG *prConfigV;
    FPVI_PR_CONFIG *prConfigI;
    FPVI_PR_MEASURE_TYPE *prTransientDetectType;
  };

  class FPVI_PR_TRANSIENTDETECT_VOLTAGE_LIMIT : public UTL_PROPERTY_FLOAT_MUX_PM1D
  {
  public:
    FPVI_PR_TRANSIENTDETECT_VOLTAGE_LIMIT (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION description, int numRsrcPerBucket, int numMuxPaths, double mini, double maxi, double init) :
      UTL_PROPERTY_FLOAT_MUX_PM1D(propertyId, description, numRsrcPerBucket, init, numMuxPaths), _min(mini), _max(maxi) {}

    void GetConstraints(utl_IPinML const& pins, FloatM1D& mini, FloatM1D& maxi) const override;

  private:
    double _min, _max;
  };

  class FPVI_PR_TRANSIENTDETECT_CURRENT_LIMIT : public UTL_PROPERTY_FLOAT_MUX_PM1D
  {
  public:
    FPVI_PR_TRANSIENTDETECT_CURRENT_LIMIT (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION description, int numRsrcPerBucket, int numMuxPaths, double mini, double maxi, double init) :
      UTL_PROPERTY_FLOAT_MUX_PM1D(propertyId, description, numRsrcPerBucket, init, numMuxPaths), _min(mini), _max(maxi) {}

    void GetConstraints(utl_IPinML const& pins, FloatM1D& mini, FloatM1D& maxi) const override;

  private:
    double _min, _max;
  };

  // Sequence - none

  // Miscellaneous Instructions
  class FPVI_PR_TIMEOUT: public UTL_PROPERTY_FLOAT_S
  {
  public:
    FPVI_PR_TIMEOUT(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION description, double mini, double maxi, double init) :
      UTL_PROPERTY_FLOAT_S(propertyId, description, init), _min(mini), _max(maxi) {}
    void GetConstraints(double& mini, double& maxi) const { mini = _min; maxi = _max; }
  private:
    double _min, _max;
  };

  class FPVI_PR_ALARM_STATUS : public UTL_PROPERTY_STRUCT_PINML
  {
  public:
    FPVI_PR_ALARM_STATUS(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION description) :
      UTL_PROPERTY_STRUCT_PINML(propertyId, description) {}
    void Read(const utl_IPinML& pins, UTL_GENERIC_STRUCT& value) override;
  };

  class FPVI_PR_RAILSV_SETUP : public UTL_PROPERTY_STRUCT_PINML
  {
  public:
    FPVI_PR_RAILSV_SETUP(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION description);

    bool Validate(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const override;
    void Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) override;
    void setPowerRailsMode(const Core::Resource& rsrc, bool isContinuousMode);
    void programPowerRails(const Core::Resource& masterRsrc, const Core::Resource& rsrc, Core::Register& reg, VI_GATE_STATE gateState, VI_MEASURE_TYPE measType, VI_FORCE_TYPE forceType, double forceIRange, double minRail, double maxRail, VI_RAILS_MODE railsMode, bool isAutoRailMode, bool isContinuousMode = false);
    void setPowerRailsVoltage(const Core::ResourceItem& rItem, const Core::Resource& rsrc, double minRail, double maxRail);
    void setProperties(UTL_PROPERTY_BOOL_MUX_PM1D *prRailsAutoEnabled,
                       FPVI_PR_RAILS_MODE *prRailsMode,
                       FPVI_PR_FLOAT_MUX_PM1D *prVrailMin,
                       FPVI_PR_FLOAT_MUX_PM1D *prVrailMax,
                       FPVI_PR_CONFIG_MODE *prConfigMode,
                       FPVI_PR_GATE_STATE *prGateState,
                       FPVI_PR_MEASURE_TYPE *prMeasureType,
                       FPVI_PR_FLOAT_MUX_PM1D *prForceIRange,
                       FPVI_PR_FORCE_TYPE *prForceType,
                       FPVI_PR_FLOAT_MUX_PM1D *prForceVRange,
                       FPVI_PR_FLOAT_MUX_PM1D *prVForce,
                       UTL_PROPERTY_INT_MUX_PM1D *prNumStackSlaves,
                       FPVI_PR_FORCEV_SETUP *prForceVSetup,
           UTL_PROPERTY_BOOL_MUX_PM1D *prConfigVChanged);

    class GateOnOffHandler
    {
    public:
      GateOnOffHandler(FPVI_PR_RAILSV_SETUP& prRailsVSetup, Core::Register& reg, const Core::Resource& masterRsrc, const Core::Resource& expandedRsrc, VI_GATE_STATE gateState, VI_MEASURE_TYPE measType);
      ~GateOnOffHandler();

      bool isSettleDown();

    private:
      void gateOffAndForceZero(const Core::Resource& rsrc);

      FPVI_PR_RAILSV_SETUP& prRailsVSetup;
      Core::SitelessHwResource rsrc;
      Core::Register& reg;
      Core::SitelessHwResource gateOffRsrc;
      bool isMeasTypeChanged;
    };

  private:
    UTL_PROPERTY_BOOL_MUX_PM1D *prRailsAutoEnabled;
    FPVI_PR_RAILS_MODE *prRailsMode;
    FPVI_PR_FLOAT_MUX_PM1D *prVrailMin;
    FPVI_PR_FLOAT_MUX_PM1D *prVrailMax;
    FPVI_PR_CONFIG_MODE *prConfigMode;
    FPVI_PR_GATE_STATE *prGateState;
    FPVI_PR_MEASURE_TYPE *prMeasureType;
    FPVI_PR_FLOAT_MUX_PM1D *prForceIRange;
    FPVI_PR_FORCE_TYPE *prForceType;
    FPVI_PR_FLOAT_MUX_PM1D *prForceVRange;
    FPVI_PR_FLOAT_MUX_PM1D *prVForce;
    FPVI_PR_FORCEV_SETUP *prForceVSetup;
    UTL_PROPERTY_INT_MUX_PM1D *prNumStackSlaves;
    UTL_PROPERTY_BOOL_MUX_PM1D *prContinuousRailsMode;
    UTL_PROPERTY_BOOL_MUX_PM1D *prConfigVChanged;

    UTL_SERIALIZE_CRITERIA criteriaRails;
    enum CRITERIA_ID_RAILS
    {
      CRITERIA_ID_RAILS_MODE,
      CRITERIA_ID_RAILS_MIN,
      CRITERIA_ID_RAILS_MAX,
      CRITERIA_ID_RAILS_AUTO_ENABLED,
      CRITERIA_ID_RAILS_CONFIG_V_CHANGED,
      CRITERIA_ID_RAILS_GATE_STATE_CACHE,
      CRITERIA_ID_RAILS_MEASURE_TYPE_CACHE,
      CRITERIA_ID_RAILS_FORCE_I_RANGE_CACHE,
      CRITERIA_ID_RAILS_FORCE_TYPE_CACHE,
      CRITERIA_ID_RAILS_NUM_STACK_SLAVES_CACHE
    };

    struct EnergyState {
      Cosmos::CpuTickTime time;
      double energy;
      EnergyState(): energy(0.0) {}
    };
    using EnergyStateList = std::vector<EnergyState>; // [channel pairs]=EnergyStates, size=4
    std::unordered_map<int, EnergyStateList> lastEnergyStates; // [Slot][channel pairs]=EnergyStates
    std::vector<bool> continuousRailsModeCache; // [unpairedChanIdx] TODO Core::SitelessHwResource as cache may be faster
  };

  class FPVI_PR_READ_OUTPUT_RESISTANCE : public UTL_PROPERTY_FLOAT_PM1D
  {
  public:
    FPVI_PR_READ_OUTPUT_RESISTANCE(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION description, int numRsrcPerBucket, int init) :
      UTL_PROPERTY_FLOAT_PM1D(propertyId, description, numRsrcPerBucket, init) {}
    void Read(const utl_IPinML& pins, FloatM1D& value) override;
  };

  double const FPVI_TIMEOUT_MIN = 0.0;   // comply with all other idriver
  double const FPVI_TIMEOUT_MAX = 120.0; // comply with all other idriver 
  double const FPVI_TIMEOUT_DEF = 1.0;   // comply with all other idriver 

  class FPVI_PR_WAIT: public UTL_PROPERTY_BOOL_PM1D
  {
  public:
    FPVI_PR_WAIT (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION description, int numRsrcPerBucket, int init):
      UTL_PROPERTY_BOOL_PM1D (propertyId, description, numRsrcPerBucket, init),
      prTimeout(nullptr) {}

    void Read (const utl_IPinML& pins, BoolM1D& value) override;
    void setProperties(FPVI_PR_TIMEOUT* lprTimeout) {prTimeout = lprTimeout;}

  private:
    FPVI_PR_TIMEOUT *prTimeout; 
  };

  class FPVI_PR_WAIT_FOR_CHARGE : public UTL_PROPERTY_BOOL_PM1D
  {
  public:
    FPVI_PR_WAIT_FOR_CHARGE (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION description, int numRsrcPerBucket, int init) :
      UTL_PROPERTY_BOOL_PM1D (propertyId, description, numRsrcPerBucket, init),
      prRailsAutoEnabled(nullptr) {}

    void Read (utl_IPinML const &pins, BoolM1D &value) override;
    void setProperties(UTL_PROPERTY_BOOL_MUX_PM1D *lprRailsAutoEnabled, FPVI_PR_GATE_STATE *lprGateState) 
    {
      prRailsAutoEnabled = lprRailsAutoEnabled;
      prGateState = lprGateState;
    }

  private:
    UTL_PROPERTY_BOOL_MUX_PM1D *prRailsAutoEnabled;
    FPVI_PR_GATE_STATE *prGateState;
    
    class GateOffHandler 
    {
    public:
      GateOffHandler(Core::Register& reg, const Core::Resource& lrsrc, UTL_PROPERTY_BOOL_MUX_PM1D * prRailsAutoEnabled, FPVI_PR_GATE_STATE *prGateState);
      ~GateOffHandler();

    private:
      Core::Resource rsrc;
      Core::Register& reg;
    };
  };

  class FPVI_PR_DUTY_CYCLE_CREDIT : public UTL_PROPERTY_FLOAT_PM1D
  {
  public:
    FPVI_PR_DUTY_CYCLE_CREDIT(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION description, int numRsrcPerBucket, double init) :
      UTL_PROPERTY_FLOAT_PM1D(propertyId, description, numRsrcPerBucket, init) {}

    void Read(utl_IPinML const &pins, FloatM1D &value) override;
  };

  // Levels object and pin type support
  class FPVI_PIN_TYPE_INTERPRETER : public VI_PIN_TYPE_INTERPRETER
  {
  public:
    FPVI_PIN_TYPE_INTERPRETER(UTL_DRIVER *driver, int hwType);
    void Write(const utl_IPinML &pins, const UTL_GENERIC_STRUCT &value) override;
    void updateCaches(int instance, double iccMax, double vccMax, int stackMultiplier);
    void setProperties(FPVI_PR_CONFIG *lprConfigV,
                       FPVI_PR_FLOAT_MUX_PM1D *lprMeasureVRange,
                       FPVI_PR_CLAMP_MIN *lprClampVMin,
                       FPVI_PR_CLAMP_MAX *lprClampVMax,
                       FPVI_PR_CONFIG *lprConfigI,
                       FPVI_PR_FLOAT_MUX_PM1D *lprMeasureIRange,
                       FPVI_PR_CLAMP_MIN *lprClampIMin,
                       FPVI_PR_CLAMP_MAX *lprClampIMax,
                       UTL_PROPERTY_INT_MUX_PM1D * lprNumStackSlaves,
                       UTL_PROPERTY_FLOAT_MUX_PM1D *lprPerChannelClampVMax,
                       UTL_PROPERTY_FLOAT_MUX_PM1D *lprPerChannelClampVMin,
                       UTL_PROPERTY_FLOAT_MUX_PM1D *lprPerChannelClampIMax,
                       UTL_PROPERTY_FLOAT_MUX_PM1D *lprPerChannelClampIMin);
  private:
    FPVI_PR_CONFIG *prConfigV;
    FPVI_PR_FLOAT_MUX_PM1D *prMeasureVRange;
    FPVI_PR_CLAMP_MIN *prClampVMin;
    FPVI_PR_CLAMP_MAX *prClampVMax;
    FPVI_PR_CONFIG *prConfigI;
    FPVI_PR_FLOAT_MUX_PM1D *prMeasureIRange;
    FPVI_PR_CLAMP_MIN *prClampIMin;
    FPVI_PR_CLAMP_MAX *prClampIMax;
    UTL_PROPERTY_INT_MUX_PM1D *prNumStackSlaves;
    UTL_PROPERTY_FLOAT_MUX_PM1D* prPerChannelClampVMax;
    UTL_PROPERTY_FLOAT_MUX_PM1D* prPerChannelClampVMin;
    UTL_PROPERTY_FLOAT_MUX_PM1D* prPerChannelClampIMax;
    UTL_PROPERTY_FLOAT_MUX_PM1D* prPerChannelClampIMin;
  };

  class FPVI_PR_CFM : public UTL_PROPERTY_STRUCT_PINML
  {
    public:
      FPVI_PR_CFM(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION description);
      bool Validate(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
      void Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);
      //void setPropertiesAndCriteria(UTL_PROPERTY_ENUM_PM1D<UTL::TMU_MEASURE_MODE>* prVis72TmuMeasureMode);
      void setProperties(FPVI_PR_FORCEV_SETUP *lprForceVSetup,
                         FPVI_PR_FORCEI_SETUP *lprForceISetup,
                         FPVI_PR_FORCE_TYPE *lprForceType,
                         FPVI_PR_UNSIGNED_MUX_PM1D *lprMeasureSamples,
                         FPVI_PR_FLOAT_MUX_PM1D *lprMeasureDelay,
                         FPVI_PR_FLOAT_MUX_PM1D *lprForceV,
                         FPVI_PR_FLOAT_MUX_PM1D *lprForceI,
                         FPVI_PR_FLOAT_MUX_PM1D *lprForceVRange,
                         FPVI_PR_FLOAT_MUX_PM1D *lprForceIRange,
                         FPVI_PR_CLAMP_MAX *lprClampVMax,
                         FPVI_PR_CLAMP_MIN *lprClampVMin,
                         FPVI_PR_CLAMP_MIN *lprClampIMin,
                         FPVI_PR_CLAMP_MAX *lprClampIMax,
                         FPVI_PR_FLOAT_MUX_PM1D *lprMeasureVRange,
                         FPVI_PR_FLOAT_MUX_PM1D *lprMeasureIRange,
                         FPVI_PR_CONNECT_SETUP *lprConnectSetup,
                         FPVI_PR_CONNECT_PATH *lprConnectPath,
                         FPVI_PR_CONNECT_MODE *lprHSConnectMode,
                         FPVI_PR_GATE_STATE *lprGateState,
                         FPVI_PR_MEASURE_SETUP *lprMeasureSetup,
                         FPVI_PR_MEASURE_CLEAR *lprMeasureClear,
                         FPVI_PR_MEASURE_TYPE *lprMeasureType,
                         FPVI_PR_MEASURE_MODE *lprMeasureMode,
                         FPVI_PR_MEASURE_FILTER_TYPE *lprMeasureFilterType,
                         UTL_PROPERTY_FLOAT_MUX_PM1D *lprChannelForceV,
                         FPVI_PR_RIPPLE_CONNECT_PATH *lprRippleConnectPath,
                         FPVI_PR_CONFIG_MODE *lprConfigMode);
    private:
      void writeGateState(const utl_IPinML& pins, const VI_GATE_STATE gateState);
      void setMeasureIRange(const utl_PinSRec& pinSRec, const double range);
      void startAtomicMeasure(const utl_IPinML& pins, VI_MEASURE_TYPE measType);

      FPVI_PR_FORCEV_SETUP *prForceVSetup;
      FPVI_PR_FORCEI_SETUP *prForceISetup;
      FPVI_PR_FORCE_TYPE *prForceType;
      FPVI_PR_UNSIGNED_MUX_PM1D *prMeasureSamples;
      FPVI_PR_FLOAT_MUX_PM1D *prMeasureDelay;
      FPVI_PR_FLOAT_MUX_PM1D *prForceV;
      FPVI_PR_FLOAT_MUX_PM1D *prForceI;
      FPVI_PR_FLOAT_MUX_PM1D *prForceVRange;
      FPVI_PR_FLOAT_MUX_PM1D *prForceIRange;
      FPVI_PR_CLAMP_MAX *prClampVMax;
      FPVI_PR_CLAMP_MIN *prClampVMin;
      FPVI_PR_CLAMP_MIN *prClampIMin;
      FPVI_PR_CLAMP_MAX *prClampIMax;
      FPVI_PR_FLOAT_MUX_PM1D *prMeasureVRange;
      FPVI_PR_FLOAT_MUX_PM1D *prMeasureIRange;
      FPVI_PR_CONNECT_SETUP *prConnectSetup;
      FPVI_PR_CONNECT_PATH *prConnectPath;
      FPVI_PR_CONNECT_MODE *prHSConnectMode;
      FPVI_PR_GATE_STATE *prGateState;
      FPVI_PR_MEASURE_SETUP *prMeasureSetup;
      FPVI_PR_MEASURE_CLEAR *prMeasureClear;
      FPVI_PR_MEASURE_TYPE *prMeasureType;
      FPVI_PR_MEASURE_MODE *prMeasureMode;
      FPVI_PR_MEASURE_FILTER_TYPE *prMeasureFilterType;
      UTL_PROPERTY_FLOAT_MUX_PM1D *prChannelForceV;
      FPVI_PR_RIPPLE_CONNECT_PATH *prRippleConnectPath;
      FPVI_PR_CONFIG_MODE *prConfigMode;

      UTL_SERIALIZE_CRITERIA criteriaGate;
      enum CRITERIA_ID_GATE
      {
        CRITERIA_ID_GATE_GATE_STATE,
        CRITERIA_ID_GATE_GATE_STATE_CACHE,
        CRITERIA_ID_GATE_FORCE_TYPE_CACHE,
        CRITERIA_ID_RIPPLE_CONNECT_PATH_CACHE
      };
  };

  // Create the S/W Power Monitor
  
  // Calibration Bus ans Analog Bus
  enum FPVI_ABUS_CONNECTION_ID
  {
    //FPVI_ABUS_CONNECTION_ABUS_LOCAL,       // not supported
    //FPVI_ABUS_CONNECTION_ABUS_REMOTE,      // not supported
    //FPVI_ABUS_CONNECTION_ABUS_REMOTE_HIZ,  // not supported
    //FPVI_ABUS_CONNECTION_ABUS_VM,          // not supported
    FPVI_ABUS_CONNECTION_CALBUS_LOCAL_HF,    // supported - only cal bus is supported
    FPVI_ABUS_CONNECTION_CALBUS_LOCAL_HFLF   // supported - only cal bus is supported
  };

  class FPVI_PR_ABUS_CONNECT_QUERY : public UTL_PROPERTY_STRUCT_PINML
  {
  public:
    FPVI_PR_ABUS_CONNECT_QUERY(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION description) :
      UTL_PROPERTY_STRUCT_PINML(propertyId, description) {}
    void Read(const utl_IPinML& pins, UTL_GENERIC_STRUCT& value) override;
  };
  
  class FPVI_PR_ABUS_CONNECT_SETUP : public UTL_PROPERTY_STRUCT_PINML
  {
  public:
    FPVI_PR_ABUS_CONNECT_SETUP(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION description);
    bool Validate(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const override;
    void Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) override;
    void setProperties(FPVI_PR_CONNECT_SETUP* lprConnectSetup,
                       FPVI_PR_CONNECT_PATH* lprConnectPath,
                       FPVI_PR_CONNECT_MODE* lprHSConnectMode);
  private:
    void updateConnectSettlingDelay(CONNECT_STATE state, double &settlingTime);
    FPVI_PR_CONNECT_SETUP* prConnectSetup;
    FPVI_PR_CONNECT_PATH* prConnectPath;
    FPVI_PR_CONNECT_MODE* prHSConnectMode;
  };

  // matrix relay state pr singleton
  FPVI_MATRIX_PR_STATE *getPrMtxState() {
    static FPVI_MATRIX_PR_STATE *prMtxState(0);
    if (!prMtxState) { // thread unlocked
      std::lock_guard<std::recursive_mutex> lock(mtx());
      if (!prMtxState) { // thread locked
        UTL_PROPERTY_MANAGER *prMgrMtx(UTL_DRIVER_MANAGER::GetDriverManager()->GetPropertyManager(MATRIX_NAME));
        if (prMgrMtx) {
          UTL_DRIVER *driverMtx(prMgrMtx->GetDriver(MATRIX_PR_STATE, FPVI_MTX_DRIVER::GetHardwareType()));
          if (driverMtx)
            prMtxState = dynamic_cast<FPVI_MATRIX_PR_STATE *>(driverMtx->GetProperty(MATRIX_PR_STATE));
        }
      }
    }
    return prMtxState;
  }

  // This eliminates the "extern C get_<>_driver_instance() method.
  class FPVIFactory : public UTL_DRIVER_MANAGER::PluginFactory<FPVI_DRIVER> {
  public:
    FPVIFactory() : UTL_DRIVER_MANAGER::PluginFactory<FPVI_DRIVER>(UTL_DRIVER_NAME_FPVI) {
      prMgr = getPropertyManager();
      delayMgr = UTL_DELAY_MANAGER::GetDelayManager();
      rsrcMgr = &Core::ResourceManager::Reference();
      wfMgr = UTL_WAVEFORM_MANAGER::GetVIInstance();
    }
    ~FPVIFactory() {}
  };
  FPVIFactory myFac;  // Our load-time instantiator. Replaces the extern C get_driver interface.

  // keep mapping between res and instance to lookup quickly
  struct ResourceMap {
    struct Values {
      int instance;
      const utl_PinSRec &pinSRec;
    };

    ResourceMap() : maxRsrcNum(-1) {}

    void collect(const utl_PinSRec& pinSRec) {
      const int instance = pinSRec.GetInstance();
      const int res = pinSRec.GetResource();

      theMap.insert(MapRes2Values::value_type(res, Values{instance, pinSRec}));
      if (maxRsrcNum < res) {
        maxRsrcNum = res;
      }
    }

    void reset() {
      maxRsrcNum = -1;
      theMap.clear();
    }

    int getMaxRsrcNum() const { return maxRsrcNum; }

    int findInstance(Core::ResourceItem const &rsrcItem) {
      return find(rsrcItem).instance;
    }

    const utl_PinSRec &findPinSRec(Core::ResourceItem const &rsrcItem) {
      return find(rsrcItem).pinSRec;
    }

  protected:
    const Values &find(Core::ResourceItem const &rsrcItem) {
      const int rsrcNum = rsrcItem.getRsrcNum();

      MapRes2Values::iterator iter = theMap.find(rsrcNum);
      if (iter != theMap.end()) {
        return iter->second;
      }

      const utl_PinSRec &pinSRec(utl_PinSRec::Lookup(rsrcItem));
      const int instance = pinSRec.GetInstance();
      iter = theMap.insert(MapRes2Values::value_type(rsrcNum, Values{instance, pinSRec})).first;
      return iter->second;
    }

    typedef std::map<int, Values> MapRes2Values;
    int maxRsrcNum;

    MapRes2Values theMap; // mapping from resNum(key) and instance(value)
  } resourceMap;

  // manage FPVI channel RAM
  class FPVIMemoryMgr {
  public:
    enum { Invalid = -1, InitNumBlocks = 128 };

    // to keep status of continuous RAM memory space
    struct Block {
      Block() : begin(0), size(0) {}
      Block(unsigned size) : begin(0), size(size) {}

      unsigned begin;
      unsigned size;
    };

    // an index of Block list to access Block object so that no warry about when to new/free.
    // 
    typedef int BlockID;
    typedef std::vector<BlockID> BlockIDList;

    static bool isValidBlockID(BlockID id) { return static_cast<int>(id) != Invalid; }

    FPVIMemoryMgr() : numAllocated(0), numUsed(0) {}
    FPVIMemoryMgr(unsigned sizeRam) : 
      numAllocated(0), numUsed(0) {
      if (sizeRam > 0) {
        storage.insert(storage.end(), InitNumBlocks, Block());
        numAllocated = InitNumBlocks;

        BlockID id(acquire());
        if (id != Invalid) {
          Block &block(storage[id]);
          block.begin = 0;
          block.size = sizeRam;

          freeBlockIds.push_back(id);
        }
      }
    }

    bool isValid() const { return storage.size() == 0; }

    unsigned getUsedMemory() const {
      unsigned total(0);
      for (const BlockID &id : usedBlockIds) {
        if (id != Invalid) {
          const Block &block(storage[id]);
          total += block.size;
        }
      }
      return total;
    }

    Block &getBlock(const BlockID &id) {
      if (static_cast<unsigned>(id) < numUsed) {
        return storage[id];
      }

      static Block invalid;
      return invalid;
    }

    void debug() const {
      fprintf(stdout, "[debug] usedBlockIds");
      for (const BlockID &id : usedBlockIds) {
        if (id != Invalid) {
          const Block &block(storage[id]);
          fprintf(stdout, ", %d {begin=%d, size=%d}", id, block.begin, block.size);
        }
        else {
          fprintf(stdout, ", %d", id);
        }
      }
      fprintf(stdout, "\n");

      fprintf(stdout, "[debug] freeBlockIds");
      for (const BlockID &id : freeBlockIds) {
        if (id != Invalid) {
          const Block &block(storage[id]);
          fprintf(stdout, ", %d {begin=%d, size=%d}", id, block.begin, block.size);
        }
        else {
          fprintf(stdout, ", %d", id);
        }
      }
      fprintf(stdout, "\n");
    }

    BlockID allocate(unsigned size) {
      for (BlockID &freeId : freeBlockIds) {
        if (static_cast<int>(freeId) == Invalid) continue; // skip invalid BlockID

        Block &allocateBlock(storage[freeId]); // a large enough free block to allocate RAM
        if (allocateBlock.size > size) { // bingo
          bool isReallocated(false);
          // free space larger than acquired, create used block and reduce space of free block
          BlockID usedId(acquire(isReallocated));
          Block &freeBlock(isReallocated ? storage[freeId] : allocateBlock); // if realloc happened, need to get free block again
          Block &usedBlock(storage[usedId]);

          usedBlock.begin = freeBlock.begin;
          usedBlock.size = size;
          usedBlockIds.push_back(usedId);

          freeBlock.begin += size;
          freeBlock.size -= size;
          return usedId;
        }
        else if (allocateBlock.size == size) { // bingo
          // free space is equal to acquired, move free block to used list
          BlockID usedId(freeId);
          usedBlockIds.push_back(usedId);
          freeId = Invalid;
          return usedId;
        }
      }
      return Invalid;
    }

    void release(BlockID id) {
      if (id == Invalid) return;

      for (BlockID &usedId : usedBlockIds) {
        if (usedId == id) {
          // search neighboring free block for merging
          if (!findNeighborAndMerge(id, freeBlockIds)) {
            freeBlockIds.emplace(freeBlockIds.begin(), id);
          }
          else {
            releasedIds.push_back(id);
          }
          usedId = Invalid;
        }
      }

      // remove Invalid item, compact userBlockIds to avoid growing infinitely
      if (usedBlockIds.size() > 0) {
        int index(0);
        for (BlockID &usedId : usedBlockIds) {
          if (usedId != Invalid) {
            usedBlockIds[index] = usedId;
            usedId = Invalid;
            ++index;
          }
        }
        usedBlockIds.resize(index);
      }
    }

  private:
    BlockIDList freeBlockIds;
    BlockIDList usedBlockIds;
    BlockIDList releasedIds; // collect released blocks, reduce frequency of storage realloc

    std::vector<Block> storage;
    unsigned numAllocated;
    unsigned numUsed;

    BlockID acquire(bool &isReallocated) {
      if (releasedIds.size() > 0) { // reuse released block
        BlockID id = releasedIds.back();
        releasedIds.pop_back();
        return id;
      }

      if (numUsed < numAllocated) {
        BlockID id = numUsed;
        ++numUsed;
        isReallocated |= false;
        return id;
      }

      // enlarge storage to keep more blocks
      storage.insert(storage.end(), numAllocated, Block());

      numAllocated *= 2;
      isReallocated |= true;
      return acquire(isReallocated);
    }

    BlockID acquire() {
      bool isReallocated;
      return acquire(isReallocated);
    }

    // true if find and merge successfully; otherwise false
    bool findNeighborAndMerge(BlockID thisId, BlockIDList &otherIds) {
      const Block &thisBlock(getBlock(thisId));
      const unsigned lowerLoc = thisBlock.begin;
      const unsigned upperLoc = lowerLoc + thisBlock.size;

      for (BlockID otherId : otherIds) {
        if (otherId != Invalid) {
          Block &otherBlock(storage[otherId]);
          if (otherBlock.begin == upperLoc) { // extend lower bound
            otherBlock.begin -= thisBlock.size;
            otherBlock.size += thisBlock.size;
            return true;
          }
          else if ((otherBlock.begin + otherBlock.size) == lowerLoc) { // extend upper bound
            otherBlock.size += thisBlock.size;
            return true;
          }
        }
      }
      return false;
    }
  };

  // there are 8 FPVIMemoryMgr objects for each channels of FPVI instrument
  // access object by channel index (hash by relative channel index and slot number)
  FPVIMemoryMgr &getMemoryMgr(int channelIndex) {
    static std::vector<FPVIMemoryMgr> fpviMemoryMgrs(maxChannelIndex + 1, FPVIMemoryMgr(AWG_RAM_PER_CHANNEL_FPVI));

    if (channelIndex <= maxChannelIndex) {
      return fpviMemoryMgrs[channelIndex];
    }

    static FPVIMemoryMgr invalidMemoryMgr;
    return invalidMemoryMgr;
  }

  //Singleton
  //  It stores the waveform object pointers managed by UTL_WAVEFORM_MANAGER.
  //  WARNING: Be careful, those pointers might be dangling if they are deleted by UTL_WAVEFORM_MANAGER.
  //  PRESUMPTION: the address of waveform object is not reused as other waveform object.
  class FPVIWFMgr {
  public:
    static FPVIWFMgr& getInstanceNC() { return _getInstance(); }
    static const FPVIWFMgr& getInstance() { return _getInstance(); }

    enum { Invalid = FPVIMemoryMgr::Invalid };
    typedef FPVIMemoryMgr::BlockID BlockID;
    typedef FPVIMemoryMgr::BlockIDList BlockIDList;
    typedef std::map<BlockID, Core::SitelessHwResource> BlockIDMap;
    typedef std::pair<BlockID, Core::SitelessHwResource> BlockIDPair;
    typedef std::map<int, int> ChannelConfigMap;
    typedef std::pair<int, int> ChannelConfigPair;

    struct WFInfo {
      WFInfo() : wfObj(nullptr), isDangling(false) {}

      WFInfo(UTL_DSP_WAVEFORM *wfObj, const Core::Resource& definedRsrcs) :
        wfObj(wfObj), definedRsrcs(definedRsrcs), wfName(wfObj->GetName()), isDangling(false)
        {}

      // The waveform obj pointer might be dangling because it could have been deleted by UTL_WAVEFORM_MANAGER
      // but VI_PR_WAVEFORM_DELETE wasn't invoked.
      bool checkDangling() const {
        if (!isDangling) {
          isDangling = ((void *)wfObj != (void *)UTL_WAVEFORM_MANAGER::GetVIInstance()->FindWaveform(wfName.c_str()));
        }
        return isDangling;
      }

      void markDangling() const {
        isDangling = true;
      }

      BlockID findBlockID(const Core::ResourceItem& rsrcItem) const {
        if (activedMap.size() > 0) {
          // TODO: could be faster?
          for (BlockIDMap::const_iterator iter(activedMap.begin()); iter != activedMap.end(); ++iter) {
            const Core::SitelessHwResource &rsrc = iter->second;
            if (rsrc.hasIntersect(rsrcItem)) {
              return iter->first;
            }
          }
        }
        return Invalid;
      }

      UTL_DSP_WAVEFORM *wfObj; // the object is owned by UTL_WAVEFORM_MANAGER
      Core::SitelessHwResource definedRsrcs; // the defined resources of the waveform object
      std::string wfName;
      BlockIDMap activedMap;
      FloatM1D wfData; // used for GDT wf min/max levels computation, only keep arbitrary wf data since it's only available at VI.LoadWaveform
      ChannelConfigMap loadGangMap; // enabled if extended valitaion: gang multiplier when wf loaded
      ChannelConfigMap loadStackMap; // enabled if extended valitaion: stack multiplier when wf loaded

    private:
      mutable bool isDangling; // once it's dangling, it'll always be.
    };
    
    struct SelectedInfo {
      unsigned selectedStart = 0;
      unsigned selectedCount = 0;
      bool isSelectedUsed = false;
    };

    // ASSERTION: if a waveform is prepared, it must be loaded before.
    using WFKey = const UTL_DSP_WAVEFORM *;
    using WFData = WFInfo;
    ~FPVIWFMgr() = default;
    FPVIWFMgr(const FPVIWFMgr&) = delete;
    FPVIWFMgr(FPVIWFMgr&&) = delete;
    FPVIWFMgr& operator = (const FPVIWFMgr&) = delete;
    FPVIWFMgr& operator = (FPVIWFMgr&&) = delete;

  public:
    std::vector<UTL_DSP_WAVEFORM *> getSafeLoadedWf(const Core::ResourceItem& rsrcItem, bool bSort = false) const {
      const Core::Resource& rsrc = rsrcItem;
      std::vector<UTL_DSP_WAVEFORM *> ret;

      for (auto& v : loadedWfMap) {
        auto& wfInfo = v.second;
        if (wfInfo.definedRsrcs.isInclusive(rsrc) && !wfInfo.checkDangling()) {
          ret.push_back(wfInfo.wfObj);
        }
      }

      if (bSort && ret.size()) {
        std::sort(ret.begin(), ret.end(), 
          [](UTL_DSP_WAVEFORM *wf1, UTL_DSP_WAVEFORM *wf2) -> bool 
            { return (std::strcmp(wf1->GetName(), wf2->GetName()) < 0); }
        );
      }

      return ret;
    }

    // delete the loaded waveform and make it unselected
    void doDelete(const UTL_DSP_WAVEFORM *wf) {
      auto iteF = loadedWfMap.find(getKey(wf));
      if (iteF == loadedWfMap.end()) return;

      // 1. unselect
      for (Core::RsrcItemIter rItr(iteF->second.definedRsrcs); !rItr.atEnd(); ++rItr) {
        const Core::ResourceItem &rsrcItem = rItr.getFirstResourceItem();
        if (preparedWfTable[rsrcItem] == &iteF->second)
          preparedWfTable[rsrcItem] = nullptr;
      }

      WFData *wfData = getDataNC(wf);
      if (wfData) {
        BlockIDMap &activedMap(wfData->activedMap);
        // remove RAM data record
        if (activedMap.size() > 0) {
          for (BlockIDMap::const_iterator iter(activedMap.begin()); iter != activedMap.end(); ++iter) {
            BlockID id = iter->first;
            const Core::SitelessHwResource &rsrc = iter->second;
            for (Core::RsrcItemIter rItr(rsrc); !rItr.atEnd(); ++rItr) {
              const Core::ResourceItem &rsrcItem(rItr->getFirstResourceItem());
              const int instance(resourceMap.findInstance(rsrcItem));
              const int channelIndex(instance / NUM_RESOURCES_PER_CHANNEL_FPVI);
              FPVIMemoryMgr &chMemoryMgr(getMemoryMgr(channelIndex));

              chMemoryMgr.release(id);
            }
          }
          activedMap.clear();
        }
      }

      // 2. delete from the map
      loadedWfMap.erase(iteF);
    }

    void load(Core::Resource& rsrcs, UTL_DSP_WAVEFORM *wf) {
      if (!wf || rsrcs.empty()) return;

#ifdef SELF_TESTING
      if (getData(wf)) {
        UTL_ReportError(UTL_ERR_GENERIC_WARNING,
          "FPVIWFMgr error #1, notify driver developer: conflict on loading a waveform. Same-named waveform exists which should have been deleted",
          NO_SITES, UTL_VOID, __FILE__, __LINE__);
      }
#endif
      { // if dangling pointer, erase element from map
        auto iter = loadedWfMap.find(getKey(wf));
        if (iter != loadedWfMap.end()) {
          const WFData &wfData(iter->second);
          if (wfData.checkDangling()) {
            loadedWfMap.erase(iter);
          }
        }
      }

      auto resultItr = loadedWfMap.emplace(getKey(wf), WFData(wf, rsrcs));
      if (!resultItr.second) {
        loadedWfMap.erase(resultItr.first);
        resultItr = loadedWfMap.emplace(std::pair<WFKey, WFData>(getKey(wf), WFData(wf, rsrcs)));
      }

      if (UTL_DRIVER_MANAGER::IsExtendedValidation()) {
        WFData &wfData = resultItr.first->second;
        if (wfData.loadGangMap.size() > 0) {
          wfData.loadGangMap.clear();
        }
        if (wfData.loadStackMap.size() > 0) {
          wfData.loadStackMap.clear();
        }

        Cosmos::BitMask usedChannel;
        for (Core::RsrcItemIter rItr(rsrcs); !rItr.atEnd(); ++rItr) {
          const Core::ResourceItem &rsrcItem(rItr->getFirstResourceItem());
          const int instance(resourceMap.findInstance(rsrcItem));
          const int channelIndex(instance / NUM_RESOURCES_PER_CHANNEL_FPVI);
          if (!usedChannel[channelIndex]) {
            usedChannel += channelIndex;
            const int gangMultiplier = channelGangMgrInst.getGangMultiplier(rsrcItem);
            const int stackMultiplier = channelGangMgrInst.getStackMultiplier(rsrcItem);
            wfData.loadGangMap[channelIndex] = gangMultiplier;
            wfData.loadStackMap[channelIndex] = stackMultiplier;
          }
        }
      }
    }

    void prepare(const Core::Resource& rsrcs, const UTL_DSP_WAVEFORM *wf) {
      const WFData *wfData = getData(wf);
      if (!wfData) return;
      
      //the rsrcs is the subset of the resources defined on the waveform. It's promised by generic layer.
      for (Core::RsrcItemIter rItr(rsrcs); !rItr.atEnd(); ++rItr) {
        preparedWfTable[rItr.getFirstResourceItem()] = wfData;
      }
    }

    // used in VI.Initialize()
    void unprepare(const Core::ResourceItem& rsrcItem) {
      preparedWfTable[rsrcItem] = nullptr;
    }

    void reset() {
      preparedWfTable.reset();
      loadedWfMap.clear();
      wfSelectedInfoMap.clear();
    }

    // WARNING: the return resources is PortA only.
    Core::Resource getPrepared(const UTL_DSP_WAVEFORM *wf) const {
      Core::Resource retRsrcs;
      const WFData *wfData = getData(wf);
      if (wfData) {
        for (Core::RsrcItemIter rItr(wfData->definedRsrcs); !rItr.atEnd(); ++rItr) {
          const Core::ResourceItem &rsrcItem = rItr.getFirstResourceItem();
          if (preparedWfTable[rsrcItem] == wfData)
            retRsrcs += rsrcItem;
        }
      }

      return retRsrcs;
    }

    // The waveform prepared/setup on the rsrcItem might be dangling. Use the second parameter to get the info
    const WFData* getPrepared(const Core::ResourceItem& rsrcItem, bool *pIsDangling = nullptr) const {
      const WFData* wf = preparedWfTable[rsrcItem];
      if (pIsDangling && wf)
        *pIsDangling = wf->checkDangling();
      return wf;
    }

    const WFData* getWfData(const UTL_DSP_WAVEFORM *wf) const {
      return getData(wf);
    }

    void writeRAM(const Core::Resource &rsrc, Core::Register &reg, const UTL_DSP_WAVEFORM *wf, const FloatM &rangeM, const FloatM1D &dataM1D) {
      WFData* wfData = getDataNC(wf);
      if (!wfData) return;

      BlockIDMap &activedMap(wfData->activedMap);

      if (wf->GetType() == UTL_WAVEFORM_TYPE_ARBITRARY) {
        wfData->wfData = dataM1D;
      }
      // remove existing data
      if (activedMap.size() > 0) {
        for (BlockIDMap::const_iterator iter(activedMap.begin()); iter != activedMap.end(); ++iter) {
          BlockID id = iter->first;
          const Core::SitelessHwResource &rsrc = iter->second;
          for (Core::RsrcItemIter rItr(rsrc); !rItr.atEnd(); ++rItr) {
            const Core::ResourceItem &rsrcItem(rItr->getFirstResourceItem());
            const int instance(resourceMap.findInstance(rsrcItem));
            const int channelIndex(instance / NUM_RESOURCES_PER_CHANNEL_FPVI);
            FPVIMemoryMgr &chMemoryMgr(getMemoryMgr(channelIndex));

            chMemoryMgr.release(id);
          }
        }
        activedMap.clear();
      }

      bool const isForceI(wf->GetForceType() == VI_FORCE_I);
      RangeInfoList const &rangesF((isForceI) ? rangesFI : rangesFV);
      Cosmos::BitMask usedChannel;
      for (Core::RsrcItemIter rItr(rsrc); !rItr.atEnd(); ++rItr) {
        const Core::ResourceItem &rsrcItem(rItr->getFirstResourceItem());
        const SITE site = static_cast<SITE>(rsrcItem.getSiteId());
        const int instance(resourceMap.findInstance(rsrcItem));
        const int channelIndex(instance / NUM_RESOURCES_PER_CHANNEL_FPVI);

        if (!usedChannel[channelIndex]) {
          const StiQfviCalibration &cal(GetCalibration(rsrcItem.getSlotId()));
          const FloatS1D &dataS1D(dataM1D[site]);
          const unsigned size(dataS1D.GetSize());

          Core::Resource expandedRsrc;
          if (channelGangMgrInst.isGanged(rsrcItem)) { // write wf data to ganged/stacked master/slave channels
            channelGangMgrInst.expandRsrc(expandedRsrc, rsrcItem);
            const double multiplier(isForceI ? channelGangMgrInst.getGangMultiplier(rsrcItem) : 
                                               channelGangMgrInst.getStackMultiplier(rsrcItem));

            for (Core::RsrcItemIter expandedItr(expandedRsrc); !expandedItr.atEnd(); ++expandedItr) {
              const Core::ResourceItem &rItem(expandedItr->getFirstResourceItem());
              const int inst(resourceMap.findInstance(rItem));
              const int chIdx(inst / NUM_RESOURCES_PER_CHANNEL_FPVI);
              usedChannel += chIdx;
              FPVIMemoryMgr &chMemoryMgr(getMemoryMgr(chIdx));
              FPVIMemoryMgr::BlockID blockId(chMemoryMgr.allocate(size));
              FPVIMemoryMgr::Block &block(chMemoryMgr.getBlock(blockId));

              reg.setResource(rItem);
              reg.write(AWG_RAMDAT_P, block.begin);

              int const channel(FPVI_MatrixDefines::calcChanId(rItem.getInstrRelativeId()));
              RangeInfo const &rangeF(getHwRange(rangeM[site] / multiplier, rangesF));
              int const calIdx(rangeF.calIdx);
              for (unsigned ddx(0); ddx < size; ++ddx) {
                // ok to call d2uFDAC because AWG_RAMDAT and FDAC have same format, fields and behavior
                reg.write(AWG_RAMDAT, AWG_RAMDAT_VAL & (d2uFDAC(dataS1D[ddx] / multiplier, cal.GetForceOffset(channel, calIdx), cal.GetForceGain(channel, calIdx), rangeF.lsb) << AWG_RAMDAT_VAL_OFFSET));
              }

              BlockIDMap::iterator iter = activedMap.find(blockId);
              if (iter == activedMap.end()) {
                iter = activedMap.insert(BlockIDPair(blockId, Core::Resource())).first;
              }

              Core::Resource &collectedRsrc(iter->second);
              collectedRsrc += rItem;
            }
          }
          else {
            usedChannel += channelIndex;
            FPVIMemoryMgr &chMemoryMgr(getMemoryMgr(channelIndex));
            FPVIMemoryMgr::BlockID blockId(chMemoryMgr.allocate(size));
            FPVIMemoryMgr::Block &block(chMemoryMgr.getBlock(blockId));

            reg.setResource(rsrcItem);
            reg.write(AWG_RAMDAT_P, block.begin);
            int const channel(FPVI_MatrixDefines::calcChanId(rsrcItem.getInstrRelativeId()));
            RangeInfo const &rangeF(getHwRange(rangeM[site], rangesF));
            int const calIdx(rangeF.calIdx);
            for (unsigned ddx(0); ddx < size; ++ddx) {
              // ok to call d2uFDAC because AWG_RAMDAT and FDAC have same format, fields and behavior
              reg.write(AWG_RAMDAT, AWG_RAMDAT_VAL & (d2uFDAC(dataS1D[ddx], cal.GetForceOffset(channel, calIdx), cal.GetForceGain(channel, calIdx), rangeF.lsb) << AWG_RAMDAT_VAL_OFFSET));
            }

            BlockIDMap::iterator iter = activedMap.find(blockId);
            if (iter == activedMap.end()) {
              iter = activedMap.insert(BlockIDPair(blockId, Core::Resource())).first;
            }

            Core::Resource &collectedRsrc(iter->second);
            collectedRsrc += rsrcItem;
          }
        }
      }
    }

    void setSelectedInfo(const UTL_DSP_WAVEFORM* wf, unsigned start, unsigned count, bool used) {
        wfSelectedInfoMap[wf] = { start, count, used };
    }

    SelectedInfo getSelectedInfo(const UTL_DSP_WAVEFORM* wf) const {
        auto iter = wfSelectedInfoMap.find(wf);
        return (iter != wfSelectedInfoMap.end()) ? iter->second : SelectedInfo{};
    }

  private:
    // no sanity check for nullptr, the caller should cover it.
    WFKey getKey(const UTL_DSP_WAVEFORM *wf) const {
      return wf;
    }

    WFData* getDataNC(const UTL_DSP_WAVEFORM *wf) {
      if (!wf) return nullptr;
      auto iteF = loadedWfMap.find(getKey(wf));
      return iteF == loadedWfMap.end() ? nullptr : &iteF->second;
    }

    const WFData* getData(const UTL_DSP_WAVEFORM *wf) const {
      if (!wf) return nullptr;
      auto iteF = loadedWfMap.find(getKey(wf));
      return iteF == loadedWfMap.end() ? nullptr : &iteF->second;
    }

  private:
    using WFTable = LTXC::FPVI_LIB::N_BasicTable::AbsChIdTable<const WFData *>;

    WFTable preparedWfTable; // FW state
    std::map<WFKey, WFData> loadedWfMap; // [UTL_WAVEFORM *] = WFInfo

  private:
    static FPVIWFMgr& _getInstance() {
      static FPVIWFMgr instance;
      return instance;
    }

    // map to store the selected info
    std::map<const UTL_DSP_WAVEFORM*, SelectedInfo> wfSelectedInfoMap;

    FPVIWFMgr() = default;
  };

  //FIXME: This is a workaround. Once VI_PR_WAVEFORM_SELECT exists, it will be removed.
  //  A resource item might connect to multiple waveform by multiple VI.SelectWaveform().
  //  The caller should determine which one should be used and pass it as the 2nd argument to select().
  //  The return vector keeps the order of waveform pointers as the way of itetrating them.
  std::vector<std::pair<UTL_DSP_WAVEFORM*, Core::Resource>> genSelectInfoFromUtlWaveformMgr() {
    // Iterate through selected waveforms
    UTL_CONST_WAVEFORM_ITERATOR wItr;
    // no need to check for nil mgr since already used in generic driver
    UTL_DSP_WAVEFORM *wf = dynamic_cast<UTL_DSP_WAVEFORM *> (wfMgr->GetFirstSelectedWaveform(wItr));
    std::vector<std::pair<UTL_DSP_WAVEFORM*, Core::Resource>> ret;
    ret.reserve(wfMgr->GetSelectedWaveformCount());
    while (wf) {
      const static utl_HWAttr fpviHwAttr(FPVI_DRIVER::GetHardwareType());
      const PinML& selectedPins = wf->GetSelectedPins();
      utl_IPinML wpins(UTL_GetInternalPinML(selectedPins));
      wpins.DisableInvalidPins();
      wpins.SetFilter(fpviHwAttr);
      if (!wpins.Begin().End()) { // any FPVI pins for this waveform
        const Core::Resource& wRsrcs = wpins.GetFilteredTesterBusResource();
        ret.push_back(std::make_pair(wf, wRsrcs));
      }
      wf = dynamic_cast<UTL_DSP_WAVEFORM *>(wfMgr->GetNextSelectedWaveform(wItr));
    }

    return ret;
  }

  struct WfGdtHelper {
    static struct PrNames {
        FPVI_PR_UNSIGNED_MUX_PM1D *prWaveformLoops = nullptr;
        FPVI_PR_FLOAT_MUX_PM1D *prWaveformSampleRate = nullptr;
        FPVI_PR_WAVEFORM_RANGE *prWaveformRange = nullptr;
        UTL_PROPERTY_STRING_MUX_PM1D *prPreparedSourceTriggerSyncref = nullptr;
        FPVI_PR_PREPARED_SOURCE_TRIGGER_TYPE *prPreparedSourceTriggerType = nullptr;
    } pr;
  };
  WfGdtHelper::PrNames WfGdtHelper::pr = {};

#ifdef FPVI_DEBUG_TIME
  // The cowork:
  // ExecutionTime constructor acquires unused ExecutionTimeLog object from unique ExecutionTimeLogTable object

  struct ExecutionTimeLog {
    ExecutionTimeLog() : val(0.0) {}

    void active(const char *userMsg) {
      if (userMsg) {
        msg = userMsg;
      }
      else {
        static const std::string def("<null>");
        msg = def;
      }
    }

    void print() const {
      if (val > 1.0) {
        fprintf(stdout, "[debug] %s, %fs", msg.c_str(), val);
      }
      else if (val > 1.0e-3) {
        fprintf(stdout, "[debug] %s, %fms", msg.c_str(), val * 1.0e3);
      }
      else if (val > 1.0e-6) {
        fprintf(stdout, "[debug] %s, %fus", msg.c_str(), val * 1.0e6);
      }
      else {
        fprintf(stdout, "[debug] %s, %fns", msg.c_str(), val * 1.0e9);
      }
    }

    std::string msg;
    Cosmos::CpuTickTime begin;
    Cosmos::CpuTickTime end;
    double val; // output execution time in sec
  };

  struct ExecutionTimeLogTable {
    static constexpr unsigned ALLOCATED_ITEMS_NUM = 64;

    ExecutionTimeLogTable() : logs(ALLOCATED_ITEMS_NUM, ExecutionTimeLog()) {}

    ExecutionTimeLog &acquire(const char *msg) {
      unsigned size = logs.size();
      if (used >= size) {
        logs.reserve(size * 2);
        logs.insert(logs.end(), size, ExecutionTimeLog());
      }

      ExecutionTimeLog &log(logs[used]);
      log.active(msg);
      ++used;
      return log;
    }

    void debug() {
      if (used > 0) {
        for (unsigned i(0); i < used; ++i) {
          logs[i].print();
          fprintf(stdout, "\n");
        }
      }
      used = 0;
    }

    void clear() { used = 0; }

    std::vector<ExecutionTimeLog> logs;
    unsigned used; // number of used items
  } executionTimeLogTable;

  // helper to measure execution time using cpu tick
  struct ExecutionTime { // keep beginning and ending time tags for each stable runs
    ExecutionTime(const char *msg) : log(executionTimeLogTable.acquire(msg)) {
      log.begin.tag();
    }

    ~ExecutionTime() {
      log.end.tag();
      log.val = log.end.time(log.begin);
    }

    ExecutionTimeLog &log;
  };
#endif // FPVI_DEBUG_TIME
}

/* extern "C" { */
  std::vector<UTL_DSP_WAVEFORM *> fpviGetLoadedWf(const Core::ResourceItem& rsrcItem) {
    return FPVIWFMgr::getInstance().getSafeLoadedWf(rsrcItem, true);
  }

  UTL_DSP_WAVEFORM * fpviGetPreparedWf(const utl_PinSRec& pinSRec) {
    bool isDangling = false;
    const Core::ResourceItem& rsrcItem(pinSRec.GetTesterBusResourceItem());
    auto *wfInfo = FPVIWFMgr::getInstance().getPrepared(rsrcItem, &isDangling);
    if (wfInfo && !isDangling) {
      const SITE site = pinSRec.GetSite();
      const int  pgid = pinSRec.GetPgid();
      UTL_DSP_WAVEFORM *wf = wfInfo->wfObj;
      return (wf->GetStatus(pgid, site) < UTL_WAVEFORM_STATUS_PREPARED) ? nullptr : wf;
    }

    return nullptr;
  }

  unsigned fpviGetConsumedRAM(const utl_PinSRec& pinSRec) {
    const Core::ResourceItem& rsrcItem(pinSRec.GetTesterBusResourceItem());
    const int instance(resourceMap.findInstance(rsrcItem));
    const int channelIndex(instance / NUM_RESOURCES_PER_CHANNEL_FPVI);
    FPVIMemoryMgr &chMemoryMgr(getMemoryMgr(channelIndex));

    return chMemoryMgr.getUsedMemory();
  }

  // LoopCounts, SampleRate, Range, SyncRef, MinLevel, MaxLevel
  std::tuple<unsigned, double, double, StringS, double, double> fpviGetPreparedWfInfo(const Core::ResourceItem& rsrcItem) {
    unsigned selectedIndex(0);
    unsigned selectedCount(0);
    const int instance(resourceMap.findInstance(rsrcItem));
    unsigned numLoops = WfGdtHelper::pr.prWaveformLoops->GetCache(instance);
    double sampleRate = WfGdtHelper::pr.prWaveformSampleRate->GetCache(instance);
    double waveformRange = WfGdtHelper::pr.prWaveformRange->GetCache(instance);
    const StringS &syncRef = [&rsrcItem, &instance]() -> StringS {
      enum { cpuTrigFieldVal = 0 };
      static const StringS emptySyncRef("");

      if (WfGdtHelper::pr.prPreparedSourceTriggerType->GetCache(instance) == FPVI_TRIGGER_TYPE_DEF) {
        return emptySyncRef;
      }

      return WfGdtHelper::pr.prPreparedSourceTriggerSyncref->GetCache(instance);
    }();

    double minLevel(FPVI_GDT_Instrument::InvalidLevel);
    double maxLevel(-FPVI_GDT_Instrument::InvalidLevel);
    bool isDangling = false;
    auto *wfInfo = FPVIWFMgr::getInstance().getPrepared(rsrcItem, &isDangling);
    if (wfInfo && !isDangling) {
      const utl_PinSRec &pinSRec(resourceMap.findPinSRec(rsrcItem));
      const SITE site = pinSRec.GetSite();
      const int  pgid = pinSRec.GetPgid();
      UTL_DSP_WAVEFORM *wf = wfInfo->wfObj;
      auto selectedInfo = FPVIWFMgr::getInstance().getSelectedInfo(wf);

      if (true == selectedInfo.isSelectedUsed) {
        selectedIndex = selectedInfo.selectedStart;
        selectedCount = selectedInfo.selectedCount;
      }

      if (wf->GetStatus(pgid, site) == UTL_WAVEFORM_STATUS_PREPARED) {
        // generic arbitrary wf does not keep wf data, we need to get from FPVI wf object 
        FloatM1D wfDataM1D = (wf->GetType() == UTL_WAVEFORM_TYPE_ARBITRARY) ? wfInfo->wfData : wf->GenerateData();
        const FloatS1DRef wfDataS1D(wfDataM1D[site]);
        const unsigned size = wfDataS1D.GetSize();

        // min/max levels consider selected offset/count
        const unsigned begin = selectedIndex;
        const unsigned end = begin + ((selectedCount == 0) ? size : selectedCount);
        for (unsigned idx(begin); idx < end; ++idx) {
          const double val = wfDataS1D[idx];
          if (val < minLevel) {
            minLevel = val;
          }
          if (val > maxLevel) {
            maxLevel = val;
          }
        }
      }
    }

    return std::tuple<unsigned, double, double, StringS, double, double>(numLoops, sampleRate, waveformRange, syncRef, minLevel, maxLevel);
  }

  FloatS1D fpviGetPreparedWfData(const utl_PinSRec& pinSRec, unsigned selectedIndex, unsigned selectedCount, unsigned numLoop) {
    const Core::ResourceItem& rsrcItem(pinSRec.GetTesterBusResourceItem());
    bool isDangling = false;
    auto *wfInfo = FPVIWFMgr::getInstance().getPrepared(rsrcItem, &isDangling);
    if (wfInfo && !isDangling) {
      const utl_PinSRec &pinSRec(resourceMap.findPinSRec(rsrcItem));
      const SITE site = pinSRec.GetSite();
      const int  pgid = pinSRec.GetPgid();
      UTL_DSP_WAVEFORM *wf = wfInfo->wfObj;

      if (wf->GetStatus(pgid, site) == UTL_WAVEFORM_STATUS_PREPARED) {
        // generic arbitrary wf does not keep wf data, we need to get from FPVI wf object 
        FloatM1D wfDataM1D = (wf->GetType() == UTL_WAVEFORM_TYPE_ARBITRARY) ? wfInfo->wfData : wf->GenerateData();
        FloatS1DRef wfDataS1D(wfDataM1D[site]);

        const unsigned samples = wfDataM1D.GetSize();
        const unsigned userBegin = (selectedIndex > 0) ? selectedIndex : 0;
        unsigned userEnd = (selectedCount > 0) ? (userBegin + selectedCount) : samples;
        if (userEnd > samples) {
          std::ostringstream stm;
          stm << "Warning: User selected end index = " <<
            selectedIndex << " (Selected Start Index) + " <<
            selectedCount << " (Selected Sample Count) = " <<
            userEnd << ", out of waveform data samples (" <<
            samples << "), generated waveform data would be reduced\n";
          UTL_ReportWarning(stm.str().c_str());

          userEnd = samples;
        }

        const unsigned userSize = userEnd - userBegin;
        FloatS1D plotWfDataS1D(userSize * numLoop);
        for (unsigned loopCount(0); loopCount < numLoop; ++loopCount) {
          for (unsigned i(0); i < userSize; ++i) {
            plotWfDataS1D[userSize * loopCount + i] = wfDataS1D[i];
          }
        }

        return plotWfDataS1D;
      }
    }

    return FloatS1D(UTL_VOID);
  }
/* } */

void FPVI_PR_INITIALIZE::Write(const utl_IPinML& pins, const int& value)
{
  utl_IPinMLIter pinItr;
  Cosmos::BitMask usedChannels;

  Core::Resource forceRsrcs; // collected force resources
  Core::Resource senseRsrcs; // collected sense resources
  std::vector<int> mtxInstances; // collected SMTX instances for cache updating

  auto checkConfiguration = [] (const utl_PinSRec& pinSRec, bool &isGanged, bool &isStacked) {
    unsigned pinTypeID = pinSRec.GetPinTypeID();
    UTLPinTypeStruct ptStruct(pinTypeID);
    UTLPinType pinType(ptStruct.PinTypeObjID);
    UTLVIPinType viPinType = pinType.GetVIPinType();

    if (viPinType.Valid() && viPinType.CheckControlFlag(UTLVIPinType::AllowGanging)) {
      UTL::Expression expr = pinType.GetMaxAbsExpr(PINTYPE_VOLTAGE);

      isGanged = (viPinType.GetMaxAbsoluteCurrent() > FPVI_CURRENT_MAX);
      isStacked = (expr.Valid() && expr.GetFloatValue().GetScalarValue() > FPVI_VOLTAGE_MAX);
    }
  };

  static const RangeCalInfo &rangeCIdef(rangesCI[RANGEI_5A]);
  static unsigned const regValCIdef(static_cast<unsigned>(static_cast<int>(rangeCIdef.fullScale / rangeCIdef.lsb)));

  // iterate channels in active sites only (diff to FPVIx)
  Core::Resource rsrc;
  std::vector<int> instances;
  std::vector<int> nonGangInstances; // not static ganged rsrc
  std::vector<int> nonStackInstances; // not static stacked rsrc
  for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
    const utl_PinSRec& pinSRec(*pinItr);
    const int instance(pinSRec.GetInstance());
    const int channelIndex(instance / NUM_RESOURCES_PER_CHANNEL_FPVI);
    const Core::ResourceItem& rsrcItem(pinSRec.GetTesterBusResourceItem());

    FPVIWFMgr::getInstanceNC().unprepare(rsrcItem);
    bool isStaticGanged(false);
    bool isStaticStacked(false);
    // initialize channel based properties 
    if (!usedChannels[channelIndex]) {
      if (!channelGangMgrInst.isMaster(rsrcItem)) {
        continue;
      }

      usedChannels += channelIndex;
      checkConfiguration(pinSRec, isStaticGanged, isStaticStacked);

      Core::Resource expandRsrc;
      channelGangMgrInst.expandRsrc(expandRsrc, rsrcItem);
      rsrc += expandRsrc;
      for (Core::RsrcItemIter rItr(expandRsrc); !rItr.atEnd(); ++rItr) {
        const Core::ResourceItem& rItem(rItr->getFirstResourceItem());
        instances.push_back(resourceMap.findInstance(rItem));

        if (!isStaticStacked) { // not static stacked
          nonStackInstances.push_back(resourceMap.findInstance(rItem));
        }
        if (!isStaticGanged) { // not static ganged
          nonGangInstances.push_back(resourceMap.findInstance(rItem));
        }

        { // SMTX properties
          const int insRelId(rItem.getInstrRelativeId());
          const int mtxHfRsrc(FPVI_MatrixDefines::calcChanId(insRelId) + FPVI_MatrixDefines::MatrixBaseOffs + rItem.getInstrInfo().getBaseRsrc());
          const Core::ResourceItem& mtxHfRtm(rsrcMgr->getResourceItem(mtxHfRsrc));
          const Core::ResourceItem& mtxHsRtm(rsrcMgr->getResourceItem(mtxHfRsrc + FPVI_MatrixDefines::FSRsrcOffs));
          const Core::ResourceItem& mtxLfRtm(rsrcMgr->getResourceItem(mtxHfRsrc + FPVI_MatrixDefines::HLRsrcOffs));
          const Core::ResourceItem& mtxLsRtm(rsrcMgr->getResourceItem(mtxHfRsrc + FPVI_MatrixDefines::HLRsrcOffs + FPVI_MatrixDefines::FSRsrcOffs));

          forceRsrcs += mtxHfRtm;
          forceRsrcs += mtxLfRtm;
          senseRsrcs += mtxHsRtm;
          senseRsrcs += mtxLsRtm;
          mtxInstances.push_back(FPVI_MatrixDefines::calcChanId(insRelId) + rItem.getInstrInfo().getInstanceIndex() * FPVI_MatrixDefines::ChanSize);
        }
      }
    }

    if (!isStaticGanged && !isStaticStacked) { // ignore the static ganging/stacking pins.
      const unsigned pinTypeID = pinSRec.GetPinTypeID();
      UTLPinTypeStruct ptStruct(pinTypeID);
      UTLPinType pinType(ptStruct.PinTypeObjID);

      const int hwType(FPVI_DRIVER::GetHardwareType());
      pinType.UpdateHWConstraint(hwType, PINTYPE_CURRENT, FPVI_CURRENT_MIN, FPVI_CURRENT_MAX);
      pinType.UpdateHWConstraint(hwType, PINTYPE_VOLTAGE, FPVI_VOLTAGE_MIN, FPVI_VOLTAGE_MAX);
      channelGangMgrInst.removeGangedResource(rsrcItem);
    }
  }

  // open SmartMatrix relays
  Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
  Core::Register &reg(hwc.getRegister());

  for (Core::SegmentRsrcIter segItr(rsrc); !segItr.atEnd(); ++segItr) {
    Core::Resource segRsrc(*segItr);
    StiQfviCalibration const &cal(GetCalibration(segItr.getSlotId()));

    // init rails and transient
    for (Core::RsrcItemIter rItr(segRsrc); !rItr.atEnd(); ++rItr) {
      const Core::ResourceItem &rItem(rItr->getFirstResourceItem());
      int channel(FPVI_MatrixDefines::calcChanId(rItem.getInstrRelativeId()));
      double hwPosRailVal(FPVI_RAILSV_BAL_MAX + FPVI_RAILS_VOLTAGE_SHIFT);
      double hwNegRailVal(-(FPVI_RAILSV_BAL_MIN - FPVI_RAILS_VOLTAGE_SHIFT));

      hwPosRailVal -= cal.GetPowerSupplyOffset(channel, FPVI_RAILS_CALIBRATION_INDEX_POSITIVE);
      hwPosRailVal *= cal.GetPowerSupplyGain(channel, FPVI_RAILS_CALIBRATION_INDEX_POSITIVE);
      hwNegRailVal -= cal.GetPowerSupplyOffset(channel, FPVI_RAILS_CALIBRATION_INDEX_NEGATIVE);
      hwNegRailVal *= cal.GetPowerSupplyGain(channel, FPVI_RAILS_CALIBRATION_INDEX_NEGATIVE);

      reg.setResource(rItem);
      reg.write(RAIL_MISC, RAIL_MISC_RAIL_SW_A_WE); // VI_RAILS_BALANCED
      reg.write(RDAC_DATA, RDAC_DATA_R0 | (railsDouble2reg(hwNegRailVal) << RDAC_DATA_DATA_OFFSET)); // write neg rail to buffer first
      reg.write(RDAC_DATA, RDAC_DATA_R1 | (railsDouble2reg(hwPosRailVal) << RDAC_DATA_DATA_OFFSET)); // write pos rail and apply neg rail as well
    }

DO_TIME_CI(Cosmos::CpuTickTime tsBegin);
    reg.setResource(segRsrc);
DO_TIME_CI(Cosmos::CpuTickTime tsSetRsrc);
    reg.write(GATE_ON, GATE_ON_GATE_ON_WE); // gate off
DO_TIME_CI(Cosmos::CpuTickTime tsGateoff);
    reg.write(CH_CDAC,               CH_CDAC_C_DATA & (regValCIdef << CH_CDAC_C_DATA_OFFSET)); //Negative Clamp
DO_TIME_CI(Cosmos::CpuTickTime tsCmin);
    reg.write(CH_CDAC, CH_CDAC_R1 | (CH_CDAC_C_DATA & (regValCIdef << CH_CDAC_C_DATA_OFFSET))); //Positive Clamp
DO_TIME_CI(Cosmos::CpuTickTime tsCmax);
    reg.write(CH_FDAC, CH_FDAC_F_DATA & (CH_FDAC_F_DATA_ZERO << CH_FDAC_F_DATA_OFFSET)); //FV 0V // TODO not calibrated
DO_TIME_CI(Cosmos::CpuTickTime tsFdac);
    reg.write(CH_FMODE, CH_FMODE_LD |
                        rangeCIdef.uval | // set Force I range 5A
                        CH_FMODE_BW_MUX_WE | (CH_FMODE_BW_MUX & (CH_FMODE_BW_MUX_RESET << CH_FMODE_BW_MUX_OFFSET)) | //Set bandwidth 5k
                        rangesFV[RANGEFV_60V].uval);
DO_TIME_CI(Cosmos::CpuTickTime tsFmode;
           hwc.getCOut()<<"FPVI_PR_INITIALIZE::Write, segRsrc,\""<<segRsrc<<"\", ustotal,"<<(tsFmode.time(tsBegin)*1e6)
           <<", ussetRsrc,"<<(tsSetRsrc.time(tsBegin)*1e6)/*<<", uswrGateoff,"<<(tsGateoff.time(tsSetRsrc)*1e6)*/<<", uswrCmin,"<<(tsCmin.time(tsGateoff)*1e6)<<", usWrCmax,"<<(tsCmax.time(tsCmin)*1e6)/*<<", uswrFdac,"<<(tsFdac.time(tsCmax)*1e6)*/<<", uswrFmode,"<<(tsFmode.time(tsFdac)*1e6)<<std::endl);
    reg.write(CH_GATE_OFF, CH_GATE_OFF_MEAS_TYPE_SEL_WE | // VI_MEASURE_V
                           CH_GATE_OFF_G_OFF_MODE_WE); // VI_GATE_OFF_LOZ
    reg.write(CH_MMODE, rangesMV[RANGEMV_60V].uval |
                        CH_MMODE_FILTER_DIR_WE); // VI_FILTER_LOW_PASS
    reg.write(CH_MDLY, CH_MDLY_INTERVAL_RESET); // meas delay = 3.33us
    reg.write(CH_CSR1, CH_CSR1_SAMPLE_ST |
                       (CH_CSR1_MEAS_ERR & (CH_CSR1_MEAS_ERR_CLR << CH_CSR1_MEAS_ERR_OFFSET)) | // clear meas errors
                       (CH_CSR1_CLAMP_ERR & (CH_CSR1_CLAMP_ERR_CLR << CH_CSR1_CLAMP_ERR_OFFSET)) | // clear clamp alarms
                       (CH_CSR1_WDOG_ERR & (CH_CSR1_WDOG_ERR_CLR << CH_CSR1_WDOG_ERR_OFFSET))); // clear gate alarms
    reg.write(CH_MSMPL, CH_MSMPL_VAL & (FPVI_MEASURE_SAMPLES_DEF << CH_MSMPL_VAL_OFFSET)); // meas samples = 1
    reg.write(CH_CSR2, CH_CSR2_MOD_IN_RLY_WE | (CH_CSR2_MOD_IN_RLY & (CH_CSR2_MOD_IN_RLY_RESET << CH_CSR2_MOD_IN_RLY_OFFSET))); // Ripple disconnect
    reg.write(CH_CSR, CH_CSR_FIFO_RST); // FIFO reset

    // reset transient hw and caches for master and slave rsrcs
    // set max limit DAC code so no high alarms trigger on DAC A
    reg.write(CH_TDAC_DATA, CH_TDAC_DATA_TH_DATA_DAC_MAX_MASKED);
    reg.write(CH_THR_CTRL, CH_THR_CTRL_DAC_REG_WE | CH_THR_CTRL_DAC_ADR_WE); // DAC A
    reg.waitForTag(reg.getTag(CH_THR_CTRL_DAC_SEND_USDELAY));
    // set min limit DAC code so no low alarms trigger on DAC B
    reg.write(CH_TDAC_DATA, CH_TDAC_DATA_TH_DATA_DAC_MIN_MASKED);
    reg.write(CH_THR_CTRL, CH_THR_CTRL_DAC_REG_WE |
                            CH_THR_CTRL_DAC_ADR_WE | CH_THR_CTRL_DAC_ADR_B); // DAC B
    reg.waitForTag(reg.getTag(CH_THR_CTRL_DAC_SEND_USDELAY));
    // update outputs for A&B DACs & init to GND
    reg.write(CH_THR_CTRL, CH_THR_CTRL_LDAC | // load/update output DAC A&B
                            CH_THR_CTRL_MUX_WE | CH_THR_CTRL_MUX_GND); // input mux to GND
    reg.waitForTag(reg.getTag(CH_THR_CTRL_DAC_SETTLE_USDELAY)); // update delay
    reg.write(CH_THR_CTRL, CH_THR_CTRL_LTCH_H_L); // reset Transient Detect alarms after all DACs are loaded
  }

DO_TIME_CONN(Cosmos::CpuTickTime tsBegin);
  for (Core::SegmentRsrcIter segItr(senseRsrcs); !segItr.atEnd(); ++segItr) {
    reg.setResource(*segItr); // Point to all sense relays
    reg.write(PHX_FPVI::SPIBUS::SMTX::RLY, 0xFF00); // Open sense relays first
    reg.write(PHX_FPVI::SPIBUS::SMTX::WAIT, 1);
  }
DO_TIME_CONN(Cosmos::CpuTickTime tsWrSense);
  for (Core::SegmentRsrcIter segItr(forceRsrcs); !segItr.atEnd(); ++segItr) {
    reg.setResource(*segItr); // Point to all force relays
    reg.write(PHX_FPVI::SPIBUS::SMTX::RLY, 0xFF00); // Open force relays

    Core::HwStatus::TagPtr tag(reg.getTag(0));
    tag->append(Core::HwStatus::Event(reg.getStatusItem("MtxBusyDly"), Core::HwStatus::IsClear), FPVI_SMTX_RLY_USTIMEOUT);
    hwc.usDelay() |= tag.get();
  }
DO_TIME_CONN(Cosmos::CpuTickTime tsWrForce);
  // update SMTX caches
  FPVI_MATRIX_PR_STATE *prMtxPRState = getPrMtxState();
  for (const int mtxInstance : mtxInstances) {
    prMtxPRState->SetCache(mtxInstance, 0x0); // update the cache HF, LF
  }
DO_TIME_CONN(Cosmos::CpuTickTime tsCache);
  hwc.usDelay().wait();
DO_TIME_CONN(Cosmos::CpuTickTime tsWait;
        hwc.usDelay().wait();
        Cosmos::CpuTickTime tsWaitNone1;
        hwc.usDelay().wait();
        Cosmos::CpuTickTime tsWaitNone2;
        hwc.usDelay().wait();
        Cosmos::CpuTickTime tsWaitNone3;
        hwc.getCOut()<<"FPVI_PR_INITIALIZE::Write, ustotal,"<<(tsWait.time(tsBegin)*1e6)
                     <<", uswrSns,"<<(tsWrSense.time(tsBegin)*1e6)<<", uswrFrca,"<<(tsWrForce.time(tsWrSense)*1e6)<<", uscache,"<<(tsCache.time(tsWrForce)*1e6)<<", uswait,"<<(tsWait.time(tsCache)*1e6)
                     <<", uswaitNone1,"<<(tsWaitNone1.time(tsWait)*1e6)<<", uswaitNone2,"<<(tsWaitNone2.time(tsWaitNone1)*1e6)<<", uswaitNone3,"<<(tsWaitNone3.time(tsWaitNone2)*1e6)<<std::endl);

  for (const int instance : nonGangInstances) {
    prConfigI->SetCache(instance, FPVI_CURRENT_MAX);
    prClampIMin->SetCache(instance, FPVI_CURRENT_MIN);
    prClampIMax->SetCache(instance, FPVI_CURRENT_MAX);
    prPerChannelClampIMin->SetCache(instance, FPVI_CURRENT_MIN);
    prPerChannelClampIMax->SetCache(instance, FPVI_CURRENT_MAX);
    prMeasureIRange->SetCache(instance, FPVI_IRANGE_DEF);
  }

  for (const int instance : nonStackInstances) {
    prConfigV->SetCache(instance, FPVI_VOLTAGE_MAX); // initialize also reset the rails, no needs to set configV changed flag
    prClampVMin->SetCache(instance, FPVI_CV_MIN_DEF);
    prClampVMax->SetCache(instance, FPVI_CV_MAX_DEF);
    prPerChannelClampVMin->SetCache(instance, FPVI_CV_MIN_DEF);
    prPerChannelClampVMax->SetCache(instance, FPVI_CV_MAX_DEF);
    prMeasureVRange->SetCache(instance, FPVI_MVRANGE_DEF);
    prMeasureVRangeHw->SetCache(instance, FPVI_MVRANGE_DEF);
    prNumStackSlaves->SetCache(instance, 1);
  }

  for (const int instance : instances) {
    prConfigMode->SetCache(instance, VI_CONFIG_PULSED);
    // prChannelState->SetCache(instance, CS_ALONE ); // internal
    // prSwitchMode->SetCache(instance, VI_SWITCH_AUTO); // read only
    prConnectPath->SetCache(instance, VI_DISCONNECTED);
    prHSConnectMode->SetCache(instance, VI_MODE_LOCAL);
    prLSConnectMode->SetCache(instance, VI_MODE_REMOTE);
    prGateState->SetCache(instance, VI_GATE_OFF_LOZ);
    prGateMode->SetCache(instance, VI_GATE_NO_AUTO_OFF);
    prGateTime->SetCache(instance, FPVI_GATE_TIME_MIN);
    prMeasureTriggerStatusStart->SetCache(instance, CONNECT_OFF);
    prMeasureTriggerStatusStep->SetCache(instance, CONNECT_OFF);
    prMeasureTriggerSyncRefStart->SetCache(instance, emptyString);
    prMeasureTriggerSyncRefStep->SetCache(instance, emptyString);
    prMeasureTriggerSyncRefLineStart->SetCache(instance, disconnectedSyncLine);
    prMeasureTriggerSyncRefLineStep->SetCache(instance, disconnectedSyncLine);
    // no source trigger caches init in FPVIx
    prRailsAutoEnabled->SetCache(instance, true);
    prRailsMode->SetCache(instance, VI_RAILS_BALANCED);
    prVrailMax->SetCache(instance, FPVI_RAILSV_BAL_MAX);
    prVrailMin->SetCache(instance, FPVI_RAILSV_BAL_MIN);
    prForceV->SetCache(instance, FPVI_FV_DEF);
    prForceVRange->SetCache(instance, FPVI_FVRANGE_DEF);
    prForceType->SetCache(instance, VI_FORCE_V);
    prForceI->SetCache(instance, FPVI_FI_DEF);
    prForceIRange->SetCache(instance, FPVI_IRANGE_DEF);
    prPerChannelIRange->SetCache(instance, FPVI_IRANGE_DEF);
    prMeasureSamples->SetCache(instance, FPVI_MEASURE_SAMPLES_DEF);
    prMeasureSetup->clearMeasureTags(instance);
    prMeasureDelay->SetCache(instance, FPVI_SAMPLE_PERIOD_DEF);
    prMeasureFilterType->SetCache(instance, VI_FILTER_LOW_PASS);
    prInvalidMeasureValue->SetCache(instance, UTL_FAIL_VALUE);
    prMeasureType->SetCache(instance, VI_MEASURE_UNDEFINED);
    prMeasureMode->SetCache(instance, VI_MEASURE_AVERAGE);
    prReadMeasureAverage->SetCache(instance, 0);
    prRippleConnectPath->SetCache(instance, VI_RIPPLE_DISCONNECTED);
    prRippleMode->SetCache(instance, VI_RIPPLE_INVERTED);
    prRippleGain->SetCache(instance, FPVI_RIPPLE_GAIN_DEF);
    prBandwidthFrequency->SetCache(instance, FPVI_BANDWIDTH_DEF);
    prAmmeterCompensation->SetCache(instance, false);
    prCompensationVCLoad->SetCache(instance, FPVI_COMP_DEF);
    prCompensationVType->SetCache(instance, VI_COMP_MIN_OVERSHOOT);
    prTransientDetectEnable->SetCache(instance, false);
    prTransientDetectHiLim->SetCache(instance, FPVI_VOLTAGE_MAX);
    prTransientDetectLoLim->SetCache(instance, FPVI_VOLTAGE_MIN);
    prTransientDetectMode->SetCache(instance, VI_TRANSIENT_TRIP_BOTH);
    prTransientDetectType->SetCache(instance, VI_MEASURE_V);
  }
}

int FPVI_DRIVER::hwType(0);

// constructor creates single object
FPVI_DRIVER::FPVI_DRIVER() :
  UTL_DRIVER(UTL_DRIVER_NAME_FPVI, "vi", BUILD_ID, UTL_DRIVER_TYPE_PHYSICAL)
{
  // register all supported hardware types
  hwType = RegisterHardwareType(UTL_HWTYPE_FPVI);
}

FPVI_DRIVER::~FPVI_DRIVER()
{
  for (auto property : needResetLocalProperties) {
    delete property;
  }

  if (prPinType != nullptr) {
    delete prPinType;
  }
}

void FPVI_DRIVER::SetBoardIDs(UTL_BOARD_ENTRY_LIST &crateBoardInfo, bool &okayToUnload)
{
  okayToUnload = true;
  // Determine tester type
  // This must be done only after board inventory in UTLDriverManager::bootTP()
  std::string const &testerType(Core::TesterBusIf().getSystemConfiguratorName());
  if (testerType.empty() || testerType.compare("PHX"))
    return; // non PHX or no tester type found or unsupported tester type

  // BoardIDs is defined in the driver base class.
  UTL_DRIVER::SetBoardIDs(crateBoardInfo, okayToUnload, BoardIDs, UTL_BOARD_NAME_FPVI);
}

void FPVI_DRIVER::Initialize(UTL_DRIVER_MODE mode)
{
  // Determine tester type
  // This must be done only after board inventory in UTLDriverManager::bootTP()
  std::string const &testerType(Core::TesterBusIf().getSystemConfiguratorName());
  if (testerType.empty() || testerType.compare("PHX"))
    return; // non PHX or no tester type found or unsupported tester type

  if (UTL_DRIVER_MODE_RUNTIME == mode) {
    // register the resource descriptor
    std::vector<std::string> fpviSuffixes { "A_HF", "B_HF", "C_HF", "D_HF", "AltA_HF", "AltB_HF",
                                             "A_LF", "B_LF", "C_LF", "D_LF", "AltA_LF", "AltB_LF" };

    UTL_RESOURCE_DESCRIPTOR *rsrcs(new UTL_RESOURCE_DESCRIPTOR(UTL_HWTYPE_FPVI, NUM_CHANNELS_PER_BOARD_FPVI, fpviSuffixes.size(), 1, EVc_AnalogPin, PINTYPE_VI_PIN));
    rsrcs->AddHardwareType(hwType, UTL_RESOURCE_BOARD_INFO(UTL_BOARD_NAME_FPVI, "979-2034", "", 0, 255, hwType));
    rsrcs->SetPrefix("VI");
    rsrcs->SetSuffixes(fpviSuffixes);
    RegisterResource(rsrcs);
  }

  Core::TesterBus::UserSystemTranslator const &translator(Core::TesterBusIf().getUserSystemTranslator());
  int const numRsrcPerBucket(translator.getMaxPhysicalSlotsPerCage() * NUM_RESOURCES_PER_BOARD_FPVI);
  int const maxResources(numRsrcPerBucket * UTL_RESOURCE_MANAGER::instance()->GetCagesPerTester());
  unsigned const numRsrcPerChannel(NUM_RESOURCES_PER_CHANNEL_FPVI);
  maxSlotPerTester = translator.getMaxPhysicalSlotsPerCage() * UTL_RESOURCE_MANAGER::instance()->GetCagesPerTester();

  // Properties that perform a read need the attribute UTL_PROPERTY_WITHOUT_GLOBAL_SS until the method can be re-implemented to avoid
  // performing the read so that bus sequences will not be precluded from using the property with DPS1 resources. Methods that depend
  // on Status Poller reads are allowed to be used in bus sequences.

  // criteria for a property to be UTL_PROPERTY_THREAD_SAFE:
  //  - default is not thread safe
  //  - thread safe only for properties that modify hardware with (potentially) at least 2 register accesses
  // Thus not thread safe for noop props, sw only props (cache only...), one reg access props

#if 0
// UTL_PROPERTY_THREAD_SAFE can not be used for properties that use indexerBoard until SPR 155663 is fixed.
// UTL_PROPERTY_THREAD_SAFE can not be used for properties that use UTL_SERIALIZER until
//   1. utl_PgidTable has mutex protected, which is the root cause of SPR 166884.
//   2. IDriver PM1D properties with Cache support need to be updated to consider UTL_SERIALIZER usage, SPR 155663.
#define USE_THREAD_SAFE  UTL_PROPERTY_THREAD_SAFE
#else
#define USE_THREAD_SAFE  UTL_PROPERTY_NORMAL
#endif
  // Threading disabled for any FPVI setup since this is used with the Data-Sequencer in many cases.
  // The DataSequencer currently is not thread-safe. SPR157524 and SPR157511 are triggered when threading is enabled.
  // When the data-sequencer is used, some reasons denoted in SPR154385 cause User level data sequencer usage automatically disables multi-thread idriver support via UTLPropertyManager::isThreadingEnabled.
  // Disable threading: UTL_PROPERTY_DESCRIPTION FPVI_PROPERTY_THREAD_SAFE(UTL_PROPERTY_THREAD_SAFE);
  UTL_PROPERTY_DESCRIPTION FPVI_PROPERTY_THREAD_SAFE(UTL_PROPERTY_NORMAL);
  UTL_PROPERTY_DESCRIPTION FPVI_READ_THREAD_SAFE(UTL_PROPERTY_THREAD_SAFE);

  // local caches
  //UTL_PROPERTY_FLOAT_PM1D *prChanPowerUsed(new UTL_PROPERTY_FLOAT_PM1D(FPVI_PR_LOCAL, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_VALIDATE), maxRsrcPerBucket, 0.0));
  UTL_PROPERTY_INT_MUX_PM1D *prNumStackSlaves(new UTL_PROPERTY_INT_MUX_PM1D(FPVI_PR_LOCAL, UTL_PROPERTY_CACHE_ONLY, numRsrcPerBucket, 1, numRsrcPerChannel));
  needResetLocalProperties.push_back(prNumStackSlaves);
  UTL_PROPERTY_FLOAT_MUX_PM1D *prMeasureVRangeHw(new UTL_PROPERTY_FLOAT_MUX_PM1D(FPVI_PR_LOCAL, UTL_PROPERTY_CACHE_ONLY, numRsrcPerBucket, FPVI_MVRANGE_DEF, numRsrcPerChannel));
  needResetLocalProperties.push_back(prMeasureVRangeHw);
  FPVI_PR_PREPARED_SOURCE_TRIGGER_TYPE *prPreparedSourceTriggerType(new FPVI_PR_PREPARED_SOURCE_TRIGGER_TYPE(FPVI_PR_LOCAL, UTL_PROPERTY_CACHE_ONLY, numRsrcPerBucket, FPVI_TRIGGER_TYPE_DEF, numRsrcPerChannel, {VI_TRIGGER_START, VI_TRIGGER_STEP, VI_TRIGGER_GATE}));
  needResetLocalProperties.push_back(prPreparedSourceTriggerType);
  UTL_PROPERTY_INT_MUX_PM1D *prPreparedSourceTriggerSyncLine(new UTL_PROPERTY_INT_MUX_PM1D(FPVI_PR_LOCAL, UTL_PROPERTY_CACHE_ONLY, numRsrcPerBucket, disconnectedSyncLine, numRsrcPerChannel));
  needResetLocalProperties.push_back(prPreparedSourceTriggerSyncLine);
  UTL_PROPERTY_STRING_MUX_PM1D *prPreparedSourceTriggerSyncRef(new UTL_PROPERTY_STRING_MUX_PM1D(FPVI_PR_LOCAL, UTL_PROPERTY_CACHE_ONLY, numRsrcPerBucket, emptyString, numRsrcPerChannel));
  needResetLocalProperties.push_back(prPreparedSourceTriggerSyncRef);
  UTL_PROPERTY_FLOAT_MUX_PM1D *prPerChannelClampVMax(new UTL_PROPERTY_FLOAT_MUX_PM1D(FPVI_PR_LOCAL, UTL_PROPERTY_CACHE_ONLY, numRsrcPerBucket, FPVI_VOLTAGE_MAX, numRsrcPerChannel));
  needResetLocalProperties.push_back(prPerChannelClampVMax);
  UTL_PROPERTY_FLOAT_MUX_PM1D *prPerChannelClampVMin(new UTL_PROPERTY_FLOAT_MUX_PM1D(FPVI_PR_LOCAL, UTL_PROPERTY_CACHE_ONLY, numRsrcPerBucket, FPVI_VOLTAGE_MIN, numRsrcPerChannel));
  needResetLocalProperties.push_back(prPerChannelClampVMin);
  UTL_PROPERTY_FLOAT_MUX_PM1D *prPerChannelClampIMax(new UTL_PROPERTY_FLOAT_MUX_PM1D(FPVI_PR_LOCAL, UTL_PROPERTY_CACHE_ONLY, numRsrcPerBucket, FPVI_CURRENT_MAX, numRsrcPerChannel));
  needResetLocalProperties.push_back(prPerChannelClampIMax);
  UTL_PROPERTY_FLOAT_MUX_PM1D *prPerChannelClampIMin(new UTL_PROPERTY_FLOAT_MUX_PM1D(FPVI_PR_LOCAL, UTL_PROPERTY_CACHE_ONLY, numRsrcPerBucket, FPVI_CURRENT_MIN, numRsrcPerChannel));
  needResetLocalProperties.push_back(prPerChannelClampIMin);
  UTL_PROPERTY_FLOAT_MUX_PM1D *prPerChannelIRange(new UTL_PROPERTY_FLOAT_MUX_PM1D(FPVI_PR_LOCAL, UTL_PROPERTY_CACHE_ONLY, numRsrcPerBucket, FPVI_IRANGE_DEF, numRsrcPerChannel));
  needResetLocalProperties.push_back(prPerChannelIRange);
  UTL_PROPERTY_BOOL_MUX_PM1D *prConfigVChanged(new UTL_PROPERTY_BOOL_MUX_PM1D(FPVI_PR_LOCAL, UTL_PROPERTY_CACHE_ONLY, numRsrcPerBucket, false, numRsrcPerChannel));
  needResetLocalProperties.push_back(prConfigVChanged);

  // channel cache (non-ganged value)
  FPVI_PR_CHANNEL_MODE *prChannelMode(new FPVI_PR_CHANNEL_MODE(FPVI_PR_LOCAL, UTL_PROPERTY_CACHE_ONLY, numRsrcPerBucket, CURRENT_MODE, numRsrcPerChannel, {VOLTAGE_MODE, CURRENT_MODE}));
  needResetLocalProperties.push_back(prChannelMode);
  UTL_PROPERTY_FLOAT_MUX_PM1D *prChannelForceV(new UTL_PROPERTY_FLOAT_MUX_PM1D(FPVI_PR_LOCAL, UTL_PROPERTY_CACHE_ONLY, numRsrcPerBucket, FPVI_FV_DEF, numRsrcPerChannel));
  needResetLocalProperties.push_back(prChannelForceV);

  // Initialize, does not support data SEQ since this property changes SMTX relays
  FPVI_PR_INITIALIZE *prInitialize(new FPVI_PR_INITIALIZE(VI_PR_INITIALIZE, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_GLOBAL_SS)));
  RegisterProperty(prInitialize);

  // Ganging Config
  FPVI_PR_CONFIG *prConfigV(new FPVI_PR_CONFIG(VI_PR_CONFIG_V, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_CONSTANT_CONSTRAINTS), numRsrcPerBucket, FPVI_VOLTAGE_MAX, numRsrcPerChannel));
  RegisterProperty(prConfigV);
  FPVI_PR_CONFIG *prConfigI(new FPVI_PR_CONFIG(VI_PR_CONFIG_I, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_CONSTANT_CONSTRAINTS), numRsrcPerBucket, FPVI_CURRENT_MAX, numRsrcPerChannel));
  RegisterProperty(prConfigI);
  FPVI_PR_CONFIG_MODE *prConfigMode(new FPVI_PR_CONFIG_MODE(VI_PR_CONFIG_MODE, UTL_PROPERTY_CACHE_ONLY, numRsrcPerBucket, VI_CONFIG_PULSED, numRsrcPerChannel, {VI_CONFIG_PULSED, VI_CONFIG_CONTINUOUS}));
  RegisterProperty(prConfigMode);
  FPVI_PR_CONFIG_SETUP *prConfigSetup(new FPVI_PR_CONFIG_SETUP(VI_PR_CONFIG_SETUP, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WRITE_ONLY | FPVI_PROPERTY_THREAD_SAFE)));
  RegisterProperty(prConfigSetup);
  
  // Connect
  FPVI_PR_CONNECT_PATH *prConnectPath(new FPVI_PR_CONNECT_PATH(VI_PR_CONNECT_PATH, UTL_PROPERTY_CACHE_ONLY, numRsrcPerBucket, numRsrcPerChannel, VI_DISCONNECTED, {VI_TO_DUT}));
  RegisterProperty(prConnectPath);
  FPVI_PR_CONNECT_MODE *prHSConnectMode(new FPVI_PR_CONNECT_MODE(VI_PR_HS_CONNECT_MODE, UTL_PROPERTY_CACHE_ONLY, numRsrcPerBucket, VI_MODE_LOCAL, numRsrcPerChannel, {VI_MODE_LOCAL, VI_MODE_REMOTE, VI_MODE_VM}));
  RegisterProperty(prHSConnectMode);

  FPVI_PR_CONNECT_MODE *prLSConnectMode(new FPVI_PR_CONNECT_MODE(VI_PR_LS_CONNECT_MODE, UTL_PROPERTY_CACHE_ONLY, numRsrcPerBucket, VI_MODE_REMOTE, numRsrcPerChannel, {VI_MODE_LOCAL, VI_MODE_REMOTE}));
  RegisterProperty(prLSConnectMode);
  FPVI_PR_GATE_STATE *prGateState(new FPVI_PR_GATE_STATE(VI_PR_GATE_STATE, UTL_PROPERTY_WRITE_ONLY, numRsrcPerBucket, VI_GATE_OFF_LOZ, numRsrcPerChannel, {VI_GATE_ON, VI_GATE_OFF_LOZ, VI_GATE_OFF_HIZ}));
  RegisterProperty(prGateState);
  FPVI_PR_GATE_MODE *prGateMode(new FPVI_PR_GATE_MODE(VI_PR_GATE_MODE, UTL_PROPERTY_CACHE_ONLY, numRsrcPerBucket, VI_GATE_NO_AUTO_OFF, numRsrcPerChannel, {VI_GATE_NO_AUTO_OFF, VI_GATE_TRIGGERED}));
  RegisterProperty(prGateMode);
  FPVI_PR_FLOAT_MUX_PM1D *prGateTime(new FPVI_PR_FLOAT_MUX_PM1D(VI_PR_GATE_TIME, UTL_PROPERTY_CACHE_ONLY, numRsrcPerBucket, numRsrcPerChannel, FPVI_GATE_TIME_MIN, FPVI_GATE_TIME_MAX, FPVI_GATE_TIME_MIN));
  RegisterProperty(prGateTime);
  FPVI_PR_CONNECT_SETUP *prConnectSetup(new FPVI_PR_CONNECT_SETUP(VI_PR_CONNECT_SETUP, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WRITE_ONLY | FPVI_PROPERTY_THREAD_SAFE), maxResources, numRsrcPerChannel));
  RegisterProperty(prConnectSetup);
  RegisterProperty(new UTL_PROPERTY_ENUM_PM1D<VI_SWITCH_MODE>(VI_PR_SWITCH_MODE, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_WRITE), 0, VI_SWITCH_AUTO, UTL_PROPERTY_PINBASE_INDEXER::GetDefaultIndexer(), {VI_SWITCH_AUTO}));

  // Trigger
  FPVI_PR_TRIGGER_STATUS *prMeasureTriggerStatusStart(new FPVI_PR_TRIGGER_STATUS(VI_PR_MEASURE_TRIGGER_STATUS_START, UTL_PROPERTY_CACHE_ONLY, numRsrcPerBucket, CONNECT_OFF, numRsrcPerChannel, {CONNECT_OFF, CONNECT_ON}));
  RegisterProperty(prMeasureTriggerStatusStart);
  FPVI_PR_TRIGGER_STATUS *prMeasureTriggerStatusStep(new FPVI_PR_TRIGGER_STATUS(VI_PR_MEASURE_TRIGGER_STATUS_STEP, UTL_PROPERTY_CACHE_ONLY, numRsrcPerBucket, CONNECT_OFF, numRsrcPerChannel, {CONNECT_OFF, CONNECT_ON}));
  RegisterProperty(prMeasureTriggerStatusStep);
  UTL_PROPERTY_STRING_MUX_PM1D *prMeasureTriggerSyncRefStart(new UTL_PROPERTY_STRING_MUX_PM1D(VI_PR_MEASURE_TRIGGER_SYNCREF_START, UTL_PROPERTY_CACHE_ONLY, numRsrcPerBucket, emptyString, numRsrcPerChannel));
  RegisterProperty(prMeasureTriggerSyncRefStart);
  UTL_PROPERTY_STRING_MUX_PM1D *prMeasureTriggerSyncRefStep(new UTL_PROPERTY_STRING_MUX_PM1D(VI_PR_MEASURE_TRIGGER_SYNCREF_STEP, UTL_PROPERTY_CACHE_ONLY, numRsrcPerBucket, emptyString, numRsrcPerChannel));
  RegisterProperty(prMeasureTriggerSyncRefStep);
  UTL_PROPERTY_INT_MUX_PM1D *prMeasureTriggerSyncRefLineStart(new UTL_PROPERTY_INT_MUX_PM1D(VI_PR_MEASURE_TRIGGER_SYNCREF_LINE_START, UTL_PROPERTY_CACHE_ONLY, numRsrcPerBucket, disconnectedSyncLine, numRsrcPerChannel));
  UTL_PROPERTY_INT_MUX_PM1D *prMeasureTriggerSyncRefLineStep(new UTL_PROPERTY_INT_MUX_PM1D(VI_PR_MEASURE_TRIGGER_SYNCREF_LINE_STEP, UTL_PROPERTY_CACHE_ONLY, numRsrcPerBucket, disconnectedSyncLine, numRsrcPerChannel));

  FPVI_PR_TRIGGER_STATUS *prSourceTriggerStatusStart(new FPVI_PR_TRIGGER_STATUS(VI_PR_SOURCE_TRIGGER_STATUS_START, UTL_PROPERTY_CACHE_ONLY, numRsrcPerBucket, CONNECT_OFF, numRsrcPerChannel, {CONNECT_OFF, CONNECT_ON}));
  RegisterProperty(prSourceTriggerStatusStart);
  FPVI_PR_TRIGGER_STATUS *prSourceTriggerStatusStep(new FPVI_PR_TRIGGER_STATUS(VI_PR_SOURCE_TRIGGER_STATUS_STEP, UTL_PROPERTY_CACHE_ONLY, numRsrcPerBucket, CONNECT_OFF, numRsrcPerChannel, {CONNECT_OFF, CONNECT_ON}));
  RegisterProperty(prSourceTriggerStatusStep);
  FPVI_PR_TRIGGER_STATUS *prSourceTriggerStatusGate(new FPVI_PR_TRIGGER_STATUS(VI_PR_SOURCE_TRIGGER_STATUS_GATE, UTL_PROPERTY_CACHE_ONLY, numRsrcPerBucket, CONNECT_OFF, numRsrcPerChannel, {CONNECT_OFF, CONNECT_ON}));
  RegisterProperty(prSourceTriggerStatusGate);
  UTL_PROPERTY_STRING_MUX_PM1D *prSourceTriggerSyncRefStart(new UTL_PROPERTY_STRING_MUX_PM1D(VI_PR_SOURCE_TRIGGER_SYNCREF_START, UTL_PROPERTY_CACHE_ONLY, numRsrcPerBucket, emptyString, numRsrcPerChannel));
  RegisterProperty(prSourceTriggerSyncRefStart);
  UTL_PROPERTY_STRING_MUX_PM1D *prSourceTriggerSyncRefStep(new UTL_PROPERTY_STRING_MUX_PM1D(VI_PR_SOURCE_TRIGGER_SYNCREF_STEP, UTL_PROPERTY_CACHE_ONLY, numRsrcPerBucket, emptyString, numRsrcPerChannel));
  RegisterProperty(prSourceTriggerSyncRefStep);
  UTL_PROPERTY_STRING_MUX_PM1D *prSourceTriggerSyncRefGate(new UTL_PROPERTY_STRING_MUX_PM1D(VI_PR_SOURCE_TRIGGER_SYNCREF_GATE, UTL_PROPERTY_CACHE_ONLY, numRsrcPerBucket, emptyString, numRsrcPerChannel));
  RegisterProperty(prSourceTriggerSyncRefGate);
  UTL_PROPERTY_INT_MUX_PM1D *prSourceTriggerSyncRefLineStart(new UTL_PROPERTY_INT_MUX_PM1D(VI_PR_SOURCE_TRIGGER_SYNCREF_LINE_START, UTL_PROPERTY_CACHE_ONLY, numRsrcPerBucket, disconnectedSyncLine, numRsrcPerChannel));
  UTL_PROPERTY_INT_MUX_PM1D *prSourceTriggerSyncRefLineStep(new UTL_PROPERTY_INT_MUX_PM1D(VI_PR_SOURCE_TRIGGER_SYNCREF_LINE_STEP, UTL_PROPERTY_CACHE_ONLY, numRsrcPerBucket, disconnectedSyncLine, numRsrcPerChannel));
  UTL_PROPERTY_INT_MUX_PM1D *prSourceTriggerSyncRefLineGate(new UTL_PROPERTY_INT_MUX_PM1D(VI_PR_SOURCE_TRIGGER_SYNCREF_LINE_GATE, UTL_PROPERTY_CACHE_ONLY, numRsrcPerBucket, disconnectedSyncLine, numRsrcPerChannel));

  FPVI_PR_TRIGGER_CONNECT *prTriggerConnect(new FPVI_PR_TRIGGER_CONNECT(VI_PR_TRIGGER_CONNECT, UTL_PROPERTY_WRITE_ONLY));
  RegisterProperty(prTriggerConnect);

  // Clamps
  FPVI_PR_CLAMP_MIN *prClampIMin(new FPVI_PR_CLAMP_MIN(VI_PR_ICLAMP_MIN, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_CONSTANT_CONSTRAINTS), numRsrcPerBucket, FPVI_CURRENT_MIN, FPVI_CURRENT_MIN, numRsrcPerChannel));
  RegisterProperty(prClampIMin);
  FPVI_PR_CLAMP_MAX *prClampIMax(new FPVI_PR_CLAMP_MAX(VI_PR_ICLAMP_MAX, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_CONSTANT_CONSTRAINTS), numRsrcPerBucket, FPVI_CURRENT_MAX, FPVI_CURRENT_MAX, numRsrcPerChannel));
  RegisterProperty(prClampIMax);
  FPVI_PR_CLAMP_MIN *prClampVMin(new FPVI_PR_CLAMP_MIN(VI_PR_VCLAMP_MIN, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_CONSTANT_CONSTRAINTS), numRsrcPerBucket, FPVI_VOLTAGE_MIN, FPVI_CV_MIN_DEF, numRsrcPerChannel));
  RegisterProperty(prClampVMin);
  FPVI_PR_CLAMP_MAX *prClampVMax(new FPVI_PR_CLAMP_MAX(VI_PR_VCLAMP_MAX, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_CONSTANT_CONSTRAINTS), numRsrcPerBucket, FPVI_VOLTAGE_MAX, FPVI_CV_MAX_DEF, numRsrcPerChannel));
  RegisterProperty(prClampVMax);

  // Force
  FPVI_PR_FORCE_TYPE *prForceType(new FPVI_PR_FORCE_TYPE(VI_PR_FORCE_TYPE, UTL_PROPERTY_CACHE_ONLY, numRsrcPerBucket, VI_FORCE_V, numRsrcPerChannel, {VI_FORCE_V, VI_FORCE_I}));
  RegisterProperty(prForceType);
  FPVI_PR_FLOAT_MUX_PM1D *prForceV(new FPVI_PR_FLOAT_MUX_PM1D(VI_PR_VFORCE, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_CONSTANT_CONSTRAINTS), numRsrcPerBucket, numRsrcPerChannel, FPVI_VOLTAGE_MIN, FPVI_VOLTAGE_MAX, FPVI_FV_DEF));
  RegisterProperty(prForceV);
  FPVI_PR_FLOAT_MUX_PM1D *prForceI(new FPVI_PR_FLOAT_MUX_PM1D(VI_PR_IFORCE, UTL_PROPERTY_CACHE_ONLY, numRsrcPerBucket, numRsrcPerChannel, FPVI_CURRENT_MIN * NUM_CHANNELS_PER_BOARD_FPVI, FPVI_CURRENT_MAX * NUM_CHANNELS_PER_BOARD_FPVI, FPVI_FI_DEF)); // TODO are min/max correct? max is gangx4 not 8, also is it not dependent on gang?
  RegisterProperty(prForceI);
  FPVI_PR_FORCEV_SETUP *prForceVSetup(new FPVI_PR_FORCEV_SETUP(VI_PR_FORCEV_SETUP, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WRITE_ONLY | FPVI_PROPERTY_THREAD_SAFE)));
  RegisterProperty(prForceVSetup);
  FPVI_PR_FORCEI_SETUP *prForceISetup(new FPVI_PR_FORCEI_SETUP(VI_PR_FORCEI_SETUP, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WRITE_ONLY | FPVI_PROPERTY_THREAD_SAFE)));
  RegisterProperty(prForceISetup);
  FPVI_PR_FLOAT_MUX_PM1D *prForceVRange(new FPVI_PR_FLOAT_MUX_PM1D(VI_PR_VFORCE_RANGE, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_CONSTANT_CONSTRAINTS), numRsrcPerBucket, numRsrcPerChannel, FPVI_VOLTAGE_MIN, FPVI_VOLTAGE_MAX, FPVI_FVRANGE_DEF));
  RegisterProperty(prForceVRange);
  FPVI_PR_FLOAT_MUX_PM1D *prForceIRange(new FPVI_PR_FLOAT_MUX_PM1D(VI_PR_IFORCE_RANGE, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_CONSTANT_CONSTRAINTS), numRsrcPerBucket, numRsrcPerChannel, FPVI_CURRENT_MIN, FPVI_CURRENT_MAX, FPVI_IRANGE_DEF));
  RegisterProperty(prForceIRange);

  // Measure
  FPVI_PR_MEASURE_INITIALIZE *prMeasureInitialize(new FPVI_PR_MEASURE_INITIALIZE(VI_PR_MEASURE_INITIALIZE, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_READ)));
  RegisterProperty(prMeasureInitialize);
  FPVI_PR_MEASURE_CLEAR *prMeasureClear(new FPVI_PR_MEASURE_CLEAR(VI_PR_MEASURE_CLEAR, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WRITE_ONLY | UTL_PROPERTY_WITHOUT_CACHE)));
  RegisterProperty(prMeasureClear);
  RegisterProperty(new UTL_PROPERTY_FLOAT_PM1D(VI_PR_MEASURE_FILTER_FREQUENCY, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_WRITE | UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_CACHE), 0, FPVI_MEASURE_FILTER_FREQUENCY_DEF));
  FPVI_PR_MEASURE_FILTER_TYPE *prMeasureFilterType(new FPVI_PR_MEASURE_FILTER_TYPE(VI_PR_MEASURE_FILTER_TYPE, UTL_PROPERTY_CACHE_ONLY, numRsrcPerBucket, VI_FILTER_LOW_PASS, numRsrcPerChannel, {VI_FILTER_BYPASS, VI_FILTER_LOW_PASS}));
  RegisterProperty(prMeasureFilterType);
  FPVI_PR_MEASURE_METHOD *prMeasureMethod(new FPVI_PR_MEASURE_METHOD(VI_PR_MEASURE_METHOD, UTL_PROPERTY_CACHE_ONLY, MEASURE_PARALLEL, {MEASURE_PARALLEL, MEASURE_SERIAL}));
  RegisterProperty(prMeasureMethod);
  FPVI_PR_FLOAT_MUX_PM1D *prMeasureDelay(new FPVI_PR_FLOAT_MUX_PM1D(VI_PR_MEASURE_DELAY, UTL_PROPERTY_CACHE_ONLY, numRsrcPerBucket, numRsrcPerChannel, FPVI_SAMPLE_PERIOD_MIN, FPVI_SAMPLE_PERIOD_MAX_QFVI, FPVI_SAMPLE_PERIOD_DEF));
  RegisterProperty(prMeasureDelay);
  FPVI_PR_MEASURE_TYPE *prMeasureType(new FPVI_PR_MEASURE_TYPE(VI_PR_MEASURE_TYPE, UTL_PROPERTY_CACHE_ONLY, numRsrcPerBucket, VI_MEASURE_UNDEFINED, numRsrcPerChannel, {VI_MEASURE_I, VI_MEASURE_V}));
  RegisterProperty(prMeasureType);
  FPVI_PR_MEASURE_MODE *prMeasureMode(new FPVI_PR_MEASURE_MODE(VI_PR_MEASURE_MODE, UTL_PROPERTY_CACHE_ONLY, numRsrcPerBucket, VI_MEASURE_AVERAGE, numRsrcPerChannel, {VI_MEASURE_AVERAGE, VI_MEASURE_SAMPLES}));
  RegisterProperty(prMeasureMode);
  FPVI_PR_FLOAT_MUX_PM1D *prMeasureIRange(new FPVI_PR_FLOAT_MUX_PM1D(VI_PR_MEASURE_IRANGE, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_CONSTANT_CONSTRAINTS), numRsrcPerBucket, numRsrcPerChannel, FPVI_CURRENT_MIN, FPVI_CURRENT_MAX, FPVI_IRANGE_DEF));
  RegisterProperty(prMeasureIRange);
  FPVI_PR_FLOAT_MUX_PM1D *prMeasureVRange(new FPVI_PR_FLOAT_MUX_PM1D(VI_PR_MEASURE_VRANGE, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_CONSTANT_CONSTRAINTS), numRsrcPerBucket, numRsrcPerChannel, FPVI_VOLTAGE_MIN, FPVI_VOLTAGE_MAX, FPVI_MVRANGE_DEF));
  RegisterProperty(prMeasureVRange);
  UTL_PROPERTY_FLOAT_MUX_PM1D *prInvalidMeasureValue(new UTL_PROPERTY_FLOAT_MUX_PM1D(VI_PR_INVALID_MEASURE_VALUE, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_VALIDATE), numRsrcPerBucket, UTL_FAIL_VALUE, numRsrcPerChannel));
  RegisterProperty(prInvalidMeasureValue);
  FPVI_PR_UNSIGNED_MUX_PM1D *prMeasureSamples(new FPVI_PR_UNSIGNED_MUX_PM1D(VI_PR_MEASURE_SAMPLES, UTL_PROPERTY_CACHE_ONLY, numRsrcPerBucket, numRsrcPerChannel, FPVI_MEASURE_SAMPLES_MIN, FPVI_MEASURE_SAMPLES_MAX, FPVI_MEASURE_SAMPLES_DEF));
  RegisterProperty(prMeasureSamples);
  FPVI_PR_READ_MEASURE_COUNT *prReadMeasureCount(new FPVI_PR_READ_MEASURE_COUNT(VI_PR_READ_MEASURE_COUNT, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_GLOBAL_SS), numRsrcPerBucket, 0, numRsrcPerChannel));
  RegisterProperty(prReadMeasureCount);
  FPVI_PR_MEASURE_SETUP *prMeasureSetup(new FPVI_PR_MEASURE_SETUP(VI_PR_MEASURE_SETUP, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WRITE_ONLY | FPVI_PROPERTY_THREAD_SAFE)));
  RegisterProperty(prMeasureSetup);
  FPVI_PR_READ_MEASURE_AVERAGE *prReadMeasureAverage(new FPVI_PR_READ_MEASURE_AVERAGE(VI_PR_READ_MEASURE_AVERAGE, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_READ_ONLY | FPVI_READ_THREAD_SAFE | UTL_PROPERTY_WITHOUT_GLOBAL_SS), numRsrcPerBucket, 0));
  RegisterProperty(prReadMeasureAverage);
  FPVI_PR_READ_MEASURE_SAMPLES *prReadMeasureSamples(new FPVI_PR_READ_MEASURE_SAMPLES(VI_PR_READ_MEASURE_SAMPLES, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_READ_ONLY | FPVI_READ_THREAD_SAFE | UTL_PROPERTY_WITHOUT_GLOBAL_SS)));
  RegisterProperty(prReadMeasureSamples);

  // Ripple
  FPVI_PR_RIPPLE_CONNECT_PATH *prRippleConnectPath(new FPVI_PR_RIPPLE_CONNECT_PATH(VI_PR_RIPPLE_CONNECT_PATH, UTL_PROPERTY_CACHE_ONLY, numRsrcPerBucket, VI_RIPPLE_DISCONNECTED, numRsrcPerChannel, {VI_RIPPLE_TO_DUT, VI_RIPPLE_DISCONNECTED}));
  RegisterProperty(prRippleConnectPath);
  FPVI_PR_RIPPLE_MODE *prRippleMode(new FPVI_PR_RIPPLE_MODE(VI_PR_RIPPLE_MODE, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WITHOUT_WRITE | UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_CACHE), 0, VI_RIPPLE_INVERTED, numRsrcPerChannel, {VI_RIPPLE_INVERTED}));
  RegisterProperty(prRippleMode);
  FPVI_PR_FLOAT_PM1D *prRippleGain(new FPVI_PR_FLOAT_PM1D(VI_PR_RIPPLE_GAIN, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WITHOUT_WRITE | UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_CACHE), 0, FPVI_RIPPLE_GAIN_DEF, FPVI_RIPPLE_GAIN_DEF, FPVI_RIPPLE_GAIN_DEF));
  RegisterProperty(prRippleGain);
  FPVI_PR_CONNECT_RIPPLE_SETUP *prRippleConnectSetup(new FPVI_PR_CONNECT_RIPPLE_SETUP(VI_PR_CONNECT_RIPPLE_SETUP, UTL_PROPERTY_WRITE_ONLY));
  RegisterProperty(prRippleConnectSetup);

  // Ammeter & Load Compensation
  FPVI_PR_AMMETER_COMPENSATION *prAmmeterCompensation(new FPVI_PR_AMMETER_COMPENSATION(VI_PR_AMMETER_COMPENSATION, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_VALIDATE), numRsrcPerBucket, false, numRsrcPerChannel));
  RegisterProperty(prAmmeterCompensation);
  FPVI_PR_BANDWIDTH_FREQUENCY *prBandwidthFrequency(new FPVI_PR_BANDWIDTH_FREQUENCY(VI_PR_BANDWIDTH_FREQUENCY, UTL_PROPERTY_WRITE_ONLY, numRsrcPerBucket, numRsrcPerChannel, FPVI_BANDWIDTH_MIN, FPVI_BANDWIDTHI_MAX, FPVI_BANDWIDTH_DEF));
  RegisterProperty(prBandwidthFrequency);
  FPVI_PR_BANDWIDTH_FACTORS_SETUP *prBandwidthFactorsSetup(new FPVI_PR_BANDWIDTH_FACTORS_SETUP(VI_PR_BANDWIDTH_FACTORS_SETUP, UTL_PROPERTY_WRITE_ONLY));
  RegisterProperty(prBandwidthFactorsSetup);
  RegisterProperty(new UTL_PROPERTY_FLOAT_PM1D(VI_PR_BANDWIDTH_T1, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_WRITE | UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_CACHE), 0, 0.0));
  RegisterProperty(new UTL_PROPERTY_FLOAT_PM1D(VI_PR_BANDWIDTH_T2, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_WRITE | UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_CACHE), 0, 0.0));
  FPVI_PR_FLOAT_MUX_PM1D *prBandwidthGain(new FPVI_PR_FLOAT_MUX_PM1D(VI_PR_BANDWIDTH_GAIN, UTL_PROPERTY_CACHE_ONLY, numRsrcPerBucket, numRsrcPerChannel, FPVI_BANDWIDTH_GAIN_MIN, FPVI_BANDWIDTH_GAIN_MAX, FPVI_BANDWIDTH_GAIN_DEF));
  RegisterProperty(prBandwidthGain);
  FPVI_PR_FLOAT_MUX_PM1D *prCompensationVCLoad(new FPVI_PR_FLOAT_MUX_PM1D(VI_PR_COMPENSATIONV_CLOAD, UTL_PROPERTY_CACHE_ONLY, numRsrcPerBucket, numRsrcPerChannel, FPVI_COMP_MIN, FPVI_COMP_MAX, FPVI_COMP_DEF));
  RegisterProperty(prCompensationVCLoad);
  FPVI_PR_COMPENSATIONV_TYPE *prCompensationVType(new FPVI_PR_COMPENSATIONV_TYPE(VI_PR_COMPENSATIONV_TYPE, UTL_PROPERTY_CACHE_ONLY, numRsrcPerBucket, VI_COMP_MIN_OVERSHOOT, numRsrcPerChannel, {VI_COMP_MIN_RISE_TIME, VI_COMP_MIN_SETTLING_TIME, VI_COMP_MIN_OVERSHOOT}));
  RegisterProperty(prCompensationVType);
  FPVI_PR_BANDWIDTHV_SETUP *prBandwidthVSetup(new FPVI_PR_BANDWIDTHV_SETUP(VI_PR_BANDWIDTHV_SETUP, UTL_PROPERTY_WRITE_ONLY));
  RegisterProperty(prBandwidthVSetup);
  FPVI_PR_DEFAULT_BANDWIDTH *prDefaultBandwidth(new FPVI_PR_DEFAULT_BANDWIDTH(VI_PR_DEFAULT_BANDWIDTH, UTL_PROPERTY_WITHOUT_VALIDATE));
  RegisterProperty(prDefaultBandwidth);

  // Waveform  - not affected by VI.Initialize(Pins)
  FPVI_PR_UNSIGNED_MUX_PM1D *prWfLoop(new FPVI_PR_UNSIGNED_MUX_PM1D(VI_PR_WAVEFORM_LOOP_COUNT, UTL_PROPERTY_CACHE_ONLY, numRsrcPerBucket, numRsrcPerChannel, FPVI_WF_LOOP_MIN, FPVI_WF_LOOP_MAX, FPVI_WF_LOOP_DEF));
  RegisterProperty(prWfLoop);
  FPVI_PR_UNSIGNED_MUX_PM1D *prWfSamples(new FPVI_PR_UNSIGNED_MUX_PM1D(VI_PR_WAVEFORM_SAMPLES, UTL_PROPERTY_CACHE_ONLY, numRsrcPerBucket, numRsrcPerChannel, FPVI_WF_SAMPLES_MIN, FPVI_WF_SAMPLES_MAX, FPVI_WF_SAMPLES_DEF));
  RegisterProperty(prWfSamples);
  FPVI_PR_FLOAT_MUX_PM1D *prWfSrate(new FPVI_PR_FLOAT_MUX_PM1D(VI_PR_WAVEFORM_SAMPLE_RATE, UTL_PROPERTY_CACHE_ONLY, numRsrcPerBucket, numRsrcPerChannel, FPVI_WF_SRATE_MIN, FPVI_WF_SRATE_MAX, FPVI_WF_SRATE_DEF));
  RegisterProperty(prWfSrate);
  // Since the waveform range is [a] non-const constraints, [b] not a separate programmable item, [c] based on a waveform definition and at driver initialization time there are no waveforms loaded - use UTL_VOID_VALUE as the initial value to indicate no waveform range has been determined.
  // prWfRange registered as without validate but it will be validated by prWfLoad
  FPVI_PR_WAVEFORM_RANGE *prWfRange(new FPVI_PR_WAVEFORM_RANGE(VI_PR_WAVEFORM_RANGE, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_VALIDATE), numRsrcPerBucket, numRsrcPerChannel, FPVI_VOLTAGE_MIN, FPVI_VOLTAGE_MAX, FPVI_FVRANGE_DEF, FPVI_CURRENT_MIN, FPVI_CURRENT_MAX, FPVI_IRANGE_DEF));
  RegisterProperty(prWfRange);
  FPVI_PR_WAVEFORM_DELETE *prWfDelete(new FPVI_PR_WAVEFORM_DELETE(VI_PR_WAVEFORM_DELETE, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WITHOUT_READ |UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_GLOBAL_SS)));
  RegisterProperty(prWfDelete);
  FPVI_PR_WAVEFORM_LOAD *prWfLoad(new FPVI_PR_WAVEFORM_LOAD(VI_PR_WAVEFORM_LOAD, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WITHOUT_READ |UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_GLOBAL_SS)));
  RegisterProperty(prWfLoad);
  FPVI_PR_WAVEFORM_PREPARE *prWfPrepare(new FPVI_PR_WAVEFORM_PREPARE(VI_PR_WAVEFORM_PREPARE, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_GLOBAL_SS)));
  RegisterProperty(prWfPrepare);
  FPVI_PR_WAVEFORM_START *prWfStart(new FPVI_PR_WAVEFORM_START(VI_PR_WAVEFORM_START, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_CACHE /*TODO | UTL_PROPERTY_WITHOUT_GLOBAL_SS*/)));
  RegisterProperty(prWfStart);
  RegisterProperty(new FPVI_PR_WAVEFORM_STOP(VI_PR_WAVEFORM_STOP, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_VALIDATE /*TODO | UTL_PROPERTY_WITHOUT_GLOBAL_SS*/)));
  FPVI_PR_WAVEFORM_SETUP_READ *prWfSetupRead(new FPVI_PR_WAVEFORM_SETUP_READ(VI_PR_WAVEFORM_SETUP_READ, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WITHOUT_READ |UTL_PROPERTY_WITHOUT_CACHE /*TODO | UTL_PROPERTY_WITHOUT_GLOBAL_SS*/)));
  RegisterProperty(prWfSetupRead);

  // Transient Detect
  FPVI_PR_TRANSIENTDETECT_SETUP *prTransientDetectSetup(new FPVI_PR_TRANSIENTDETECT_SETUP(VI_PR_TRANSIENTDETECT_SETUP, UTL_PROPERTY_WRITE_ONLY));
  RegisterProperty(prTransientDetectSetup);
  FPVI_PR_TRANSIENTDETECT_ENABLE *prTransientDetectEnable(new FPVI_PR_TRANSIENTDETECT_ENABLE(VI_PR_TRANSIENTDETECT_ENABLE, UTL_PROPERTY_CACHE_ONLY, numRsrcPerBucket, false, numRsrcPerChannel));
  RegisterProperty(prTransientDetectEnable);
  FPVI_PR_FLOAT_MUX_PM1D *prTransientDetectHiLim(new FPVI_PR_FLOAT_MUX_PM1D(VI_PR_TRANSIENTDETECT_HILIM, UTL_PROPERTY_CACHE_ONLY, numRsrcPerBucket, numRsrcPerChannel, FPVI_VOLTAGE_MIN, FPVI_VOLTAGE_MAX, FPVI_VOLTAGE_MAX));
  RegisterProperty(prTransientDetectHiLim);
  FPVI_PR_FLOAT_MUX_PM1D *prTransientDetectLoLim(new FPVI_PR_FLOAT_MUX_PM1D(VI_PR_TRANSIENTDETECT_LOLIM, UTL_PROPERTY_CACHE_ONLY, numRsrcPerBucket, numRsrcPerChannel, FPVI_VOLTAGE_MIN, FPVI_VOLTAGE_MAX, FPVI_VOLTAGE_MIN));
  RegisterProperty(prTransientDetectLoLim);
  FPVI_PR_TRANSIENTDETECT_MODE *prTransientDetectMode(new FPVI_PR_TRANSIENTDETECT_MODE(VI_PR_TRANSIENTDETECT_MODE, UTL_PROPERTY_CACHE_ONLY, numRsrcPerBucket, VI_TRANSIENT_TRIP_BOTH, numRsrcPerChannel, {VI_TRANSIENT_TRIP_HIGH, VI_TRANSIENT_TRIP_LOW, VI_TRANSIENT_TRIP_BOTH, VI_TRANSIENT_TRIP_NONE}));
  RegisterProperty(prTransientDetectMode);
  FPVI_PR_MEASURE_TYPE *prTransientDetectType(new FPVI_PR_MEASURE_TYPE(VI_PR_TRANSIENTDETECT_TYPE, UTL_PROPERTY_CACHE_ONLY, numRsrcPerBucket, VI_MEASURE_V, numRsrcPerChannel, {VI_MEASURE_V, VI_MEASURE_I}));
  RegisterProperty(prTransientDetectType);
  RegisterProperty(new FPVI_PR_TRANSIENTDETECT_VOLTAGE_LIMIT(VI_PR_TRANSIENTDETECT_VOLTAGE_LIMIT, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_CONSTANT_CONSTRAINTS), numRsrcPerBucket, numRsrcPerChannel, FPVI_VOLTAGE_MIN, FPVI_VOLTAGE_MAX, FPVI_VOLTAGE_MAX));
  RegisterProperty(new FPVI_PR_TRANSIENTDETECT_CURRENT_LIMIT(VI_PR_TRANSIENTDETECT_CURRENT_LIMIT, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_CONSTANT_CONSTRAINTS), numRsrcPerBucket, numRsrcPerChannel, FPVI_CURRENT_MIN, FPVI_CURRENT_MAX, FPVI_CURRENT_MAX));

  // Sequence - none

  // Miscellaneous Instructions
  RegisterProperty(new FPVI_PR_ALARM_STATUS(VI_PR_ALARM_STATUS, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_READ_ONLY | UTL_PROPERTY_WITHOUT_CACHE)));
  UTL_PROPERTY_BOOL_MUX_PM1D *prRailsAutoEnabled(new UTL_PROPERTY_BOOL_MUX_PM1D(VI_PR_RAILS_AUTO_ENABLED, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_VALIDATE), numRsrcPerBucket, true, numRsrcPerChannel));
  RegisterProperty(prRailsAutoEnabled);
  RegisterProperty(new FPVI_PR_ACCURACY(VI_PR_ACCURACY, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WITHOUT_WRITE | UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_CACHE), 0, VI_ACCURACY_HIGH));
  FPVI_PR_RAILS_MODE *prRailsMode(new FPVI_PR_RAILS_MODE(VI_PR_RAILS_MODE, UTL_PROPERTY_CACHE_ONLY, numRsrcPerBucket, VI_RAILS_BALANCED, numRsrcPerChannel, {VI_RAILS_POSITIVE, VI_RAILS_BALANCED, VI_RAILS_NEGATIVE}));
  RegisterProperty(prRailsMode);
  FPVI_PR_FLOAT_MUX_PM1D *prVrailMin(new FPVI_PR_FLOAT_MUX_PM1D(VI_PR_VRAIL_MIN, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_CONSTANT_CONSTRAINTS), numRsrcPerBucket, numRsrcPerChannel, 0.0, 0.0, FPVI_RAILSV_BAL_MIN));
  RegisterProperty(prVrailMin);
  FPVI_PR_FLOAT_MUX_PM1D *prVrailMax(new FPVI_PR_FLOAT_MUX_PM1D(VI_PR_VRAIL_MAX, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_CONSTANT_CONSTRAINTS), numRsrcPerBucket, numRsrcPerChannel, 0.0, 0.0, FPVI_RAILSV_BAL_MAX));
  RegisterProperty(prVrailMax);
  FPVI_PR_DUTY_CYCLE_CREDIT *prDutyCycleCredit(new FPVI_PR_DUTY_CYCLE_CREDIT(VI_PR_DUTY_CYCLE_CREDIT, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_READ_ONLY | UTL_PROPERTY_WITHOUT_CACHE), numRsrcPerBucket, 0));
  RegisterProperty(prDutyCycleCredit);
  RegisterProperty(new FPVI_PR_READ_OUTPUT_RESISTANCE(VI_PR_READ_OUTPUT_RESISTANCE, UTL_PROPERTY_READ_ONLY, numRsrcPerBucket, 0.0));
  FPVI_PR_RAILSV_SETUP *prRailsVSetup(new FPVI_PR_RAILSV_SETUP(VI_PR_RAILSV_SETUP, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WRITE_ONLY | UTL_PROPERTY_WITHOUT_GLOBAL_SS)));
  RegisterProperty(prRailsVSetup);
  FPVI_PR_TIMEOUT *prTimeout(new FPVI_PR_TIMEOUT(VI_PR_TIMEOUT, UTL_PROPERTY_CACHE_ONLY, FPVI_TIMEOUT_MIN, FPVI_TIMEOUT_MAX, FPVI_TIMEOUT_DEF));
  RegisterProperty(prTimeout);
  FPVI_PR_WAIT *prWait(new FPVI_PR_WAIT(VI_PR_WAIT, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_READ_ONLY | UTL_PROPERTY_WITHOUT_CACHE), numRsrcPerBucket, false));
  RegisterProperty(prWait);
  FPVI_PR_WAIT_FOR_CHARGE *prWaitForCharge(new FPVI_PR_WAIT_FOR_CHARGE(VI_PR_WAIT_FOR_CHARGE, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_READ_ONLY | UTL_PROPERTY_WITHOUT_CACHE), numRsrcPerBucket, false));
  RegisterProperty(prWaitForCharge);

  // Levels object and pin type support
  prPinType = new FPVI_PIN_TYPE_INTERPRETER(this, hwType);
  RegisterProperty(prPinType);
  RegisterProperty(new VI_LEVELS_INTERPRETER(this, hwType));
  RegisterProperty(new VI_MCL_EXECUTIVE(this, hwType));

  // Create the S/W Power Monitor
  
  // Calibration Bus ans Analog Bus
  RegisterProperty(new FPVI_PR_ABUS_CONNECT_QUERY(VI_PR_ABUS_CONNECT_QUERY, UTL_PROPERTY_READ_ONLY));
  FPVI_PR_ABUS_CONNECT_SETUP *prAbusConnectSetup(new FPVI_PR_ABUS_CONNECT_SETUP(VI_PR_ABUS_CONNECT_SETUP, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WRITE_ONLY | UTL_PROPERTY_WITHOUT_GLOBAL_SS)));
  RegisterProperty(prAbusConnectSetup);

  // DC Test: CFM (Connect, Force, Measure)
  FPVI_PR_CFM *prCFM(new FPVI_PR_CFM(VI_PR_CFM, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_GLOBAL_SS)));
  RegisterProperty(prCFM);

  prConfigSetup->setProperties(prConfigV, prMeasureVRange, prClampVMin, prClampVMax, prConfigI, prMeasureIRange, prClampIMin, prClampIMax, prConfigMode, prGateState, prConnectSetup, prNumStackSlaves, prRailsVSetup, prRailsAutoEnabled, prPerChannelClampVMax, prPerChannelClampVMin, prPerChannelClampIMax, prPerChannelClampIMin, prConfigVChanged, prMeasureVRangeHw);
  prConnectPath->setProperties(prHSConnectMode);
  prGateState->setProperties(prConfigMode, prHSConnectMode, prForceType, prForceVSetup, prForceV, prMeasureIRange, prClampIMin, prClampIMax, prForceISetup, prBandwidthFrequency, prGateTime, prForceVRange, prRippleConnectPath);
  prConnectSetup->setProperties(prHSConnectMode, prLSConnectMode, prConnectPath, prGateState);
  prTriggerConnect->setProperties(prMeasureTriggerStatusStart, prMeasureTriggerStatusStep, prMeasureTriggerSyncRefStart, prMeasureTriggerSyncRefStep, prMeasureTriggerSyncRefLineStart, prMeasureTriggerSyncRefLineStep, 
                                  prSourceTriggerStatusStart, prSourceTriggerStatusStep, prSourceTriggerStatusGate, prSourceTriggerSyncRefStart, prSourceTriggerSyncRefStep, prSourceTriggerSyncRefGate, prSourceTriggerSyncRefLineStart, prSourceTriggerSyncRefLineStep, prSourceTriggerSyncRefLineGate, 
                                  prGateMode, prGateTime);
  prClampIMin->setProperties(prConfigI);
  prClampIMax->setProperties(prConfigI);
  prClampVMin->setProperties(prConfigV);
  prClampVMax->setProperties(prConfigV);
  prForceV->setProperties(prConfigV);
  prForceVRange->setProperties(prConfigV);
  prForceVSetup->setProperties(prForceV, prForceVRange, prForceType, prMeasureIRange, prClampIMin, prClampIMax, prGateState, prConfigMode, prConfigI, prBandwidthFrequency, prRailsAutoEnabled, prVrailMin, prVrailMax, prRailsMode, prRailsVSetup, prAmmeterCompensation, prChannelMode, prChannelForceV, prPerChannelClampIMax, prPerChannelClampIMin, prPerChannelIRange);
  prForceIRange->setProperties(prConfigI);
  prForceISetup->setProperties(prConfigMode, prClampVMin, prClampVMax, prClampIMin, prClampIMax, prForceType, prForceI, prForceIRange, prChannelMode, prMeasureVRange, prMeasureIRange, prRailsAutoEnabled, prAmmeterCompensation, prTransientDetectSetup, prRailsMode, prRailsVSetup, prChannelForceV, prForceVSetup, prPerChannelClampVMax, prPerChannelClampVMin);
  prMeasureInitialize->setProperties(prConfigMode, prChannelMode, prChannelForceV, prForceVSetup, prForceIRange, prInvalidMeasureValue, prMeasureVRange, prMeasureVRangeHw, prMeasureIRange, prMeasureSamples, prMeasureDelay, prMeasureType, prMeasureFilterType, prForceType, prClampIMin, prClampIMax);
  prMeasureClear->setProperties(prMeasureSetup);
  prMeasureIRange->setProperties(prConfigI);
  prMeasureVRange->setProperties(prConfigV);
  prReadMeasureAverage->setProperties(prMeasureVRange, prMeasureIRange, prMeasureSamples, prMeasureSetup, prReadMeasureCount, prInvalidMeasureValue, prMeasureType, prTimeout);
  prReadMeasureSamples->setProperties(prMeasureVRange, prMeasureIRange, prMeasureSamples, prMeasureSetup, prReadMeasureCount, prInvalidMeasureValue, prMeasureType, prTimeout);
  prMeasureSetup->setProperties(prMeasureFilterType, prMeasureMethod, prMeasureDelay, prReadMeasureCount, prMeasureType, prMeasureMode, prGateState, prHSConnectMode, prForceType, prForceVSetup, prMeasureVRange, prMeasureIRange, prForceIRange, prClampIMin, prClampIMax, prConfigMode, prMeasureSamples, prTimeout, prNumStackSlaves, prChannelMode, prChannelForceV, prMeasureVRangeHw, prMeasureTriggerStatusStart, prMeasureTriggerStatusStep, prMeasureTriggerSyncRefLineStart, prMeasureTriggerSyncRefLineStep);
  prRippleConnectSetup->setProperties(prRippleConnectPath, prRippleMode, prGateState);
  prBandwidthFrequency->setProperties(prForceType, prBandwidthGain);
  prBandwidthFactorsSetup->setProperties(prBandwidthGain);
  prBandwidthVSetup->setProperties(prCompensationVCLoad, prCompensationVType);
  prDefaultBandwidth->setProperties(prBandwidthFrequency, prBandwidthGain);
  prWfDelete->setProperties(prTimeout);
  prWfLoad->setProperties(prTimeout, prWfLoop, prWfSamples, prWfSrate, prWfRange);
  prWfPrepare->setProperties(prWfLoop, prWfSamples, prWfSrate, prWfRange, prPreparedSourceTriggerType, prPreparedSourceTriggerSyncLine, prPreparedSourceTriggerSyncRef, prTimeout, prForceIRange, prForceVRange, prForceType, prSourceTriggerStatusStart, prSourceTriggerStatusStep, prSourceTriggerStatusGate, prSourceTriggerSyncRefStart, prSourceTriggerSyncRefStep, prSourceTriggerSyncRefGate, prSourceTriggerSyncRefLineStart, prSourceTriggerSyncRefLineStep, prSourceTriggerSyncRefLineGate);
  prWfStart->setProperties(prForceI, prForceV, prTimeout, prGateState, prHSConnectMode, prForceType, prPreparedSourceTriggerType, prPreparedSourceTriggerSyncLine, prPreparedSourceTriggerSyncRef);
  prWfSetupRead->setProperties(prWfSrate, prWfRange);
  prTransientDetectSetup->setProperties(prConfigV, prConfigI, prMeasureIRange, prTransientDetectEnable, prTransientDetectHiLim, prTransientDetectLoLim, prTransientDetectMode, prTransientDetectType);
  static_cast<FPVI_PIN_TYPE_INTERPRETER*>(prPinType)->setProperties(prConfigV, prMeasureVRange, prClampVMin, prClampVMax, prConfigI, prMeasureIRange, prClampIMin, prClampIMax, prNumStackSlaves, prPerChannelClampVMax, prPerChannelClampVMin, prPerChannelClampIMax, prPerChannelClampIMin);
  prVrailMin->setProperties(prConfigV);
  prVrailMax->setProperties(prConfigV);
  prRailsVSetup->setProperties(prRailsAutoEnabled, prRailsMode, prVrailMin, prVrailMax, prConfigMode, prGateState, prMeasureType, prForceIRange, prForceType, prForceVRange, prForceV, prNumStackSlaves, prForceVSetup, prConfigVChanged);
  prWait->setProperties(prTimeout);
  prWaitForCharge->setProperties(prRailsAutoEnabled, prGateState);
  prAbusConnectSetup->setProperties(prConnectSetup, prConnectPath, prHSConnectMode);
  prReadMeasureCount->setProperties(prTimeout);

  prInitialize->prConfigV = prConfigV;
  prInitialize->prConfigI = prConfigI;
  prInitialize->prConfigMode = prConfigMode;
  prInitialize->prConnectPath = prConnectPath;
  prInitialize->prHSConnectMode = prHSConnectMode;
  prInitialize->prLSConnectMode = prLSConnectMode;
  prInitialize->prGateState = prGateState;
  prInitialize->prGateMode = prGateMode;
  prInitialize->prGateTime = prGateTime;
  prInitialize->prMeasureTriggerStatusStart = prMeasureTriggerStatusStart;
  prInitialize->prMeasureTriggerStatusStep = prMeasureTriggerStatusStep;
  prInitialize->prMeasureTriggerSyncRefStart = prMeasureTriggerSyncRefStart;
  prInitialize->prMeasureTriggerSyncRefStep = prMeasureTriggerSyncRefStep;
  prInitialize->prMeasureTriggerSyncRefLineStart = prMeasureTriggerSyncRefLineStart;
  prInitialize->prMeasureTriggerSyncRefLineStep = prMeasureTriggerSyncRefLineStep;
  prInitialize->prClampIMax = prClampIMax;
  prInitialize->prClampIMin = prClampIMin;
  prInitialize->prClampVMax = prClampVMax;
  prInitialize->prClampVMin = prClampVMin;
  prInitialize->prPerChannelClampVMax = prPerChannelClampVMax;
  prInitialize->prPerChannelClampVMin = prPerChannelClampVMin;
  prInitialize->prPerChannelClampIMax = prPerChannelClampIMax;
  prInitialize->prPerChannelClampIMin = prPerChannelClampIMin;
  prInitialize->prPerChannelIRange = prPerChannelIRange;
  prInitialize->prForceVSetup = prForceVSetup;
  prInitialize->prForceVRange = prForceVRange;
  prInitialize->prForceV = prForceV;
  prInitialize->prForceISetup = prForceISetup;
  prInitialize->prForceIRange = prForceIRange;
  prInitialize->prForceI = prForceI;
  prInitialize->prForceType = prForceType;
  prInitialize->prMeasureInitialize = prMeasureInitialize;
  prInitialize->prInvalidMeasureValue = prInvalidMeasureValue;
  prInitialize->prMeasureVRange = prMeasureVRange;
  prInitialize->prMeasureVRangeHw = prMeasureVRangeHw;
  prInitialize->prMeasureIRange = prMeasureIRange;
  prInitialize->prMeasureSamples = prMeasureSamples;
  prInitialize->prMeasureSetup = prMeasureSetup;
  prInitialize->prMeasureDelay = prMeasureDelay;
  prInitialize->prMeasureFilterType = prMeasureFilterType;
  prInitialize->prMeasureMethod = prMeasureMethod;
  prInitialize->prMeasureType = prMeasureType;
  prInitialize->prMeasureMode = prMeasureMode;
  prInitialize->prReadMeasureAverage = prReadMeasureAverage;
  prInitialize->prRippleConnectPath = prRippleConnectPath;
  prInitialize->prRippleMode = prRippleMode;
  prInitialize->prRippleGain = prRippleGain;
  prInitialize->prBandwidthFrequency = prBandwidthFrequency;
  prInitialize->prAmmeterCompensation = prAmmeterCompensation;
  prInitialize->prCompensationVType = prCompensationVType;
  prInitialize->prCompensationVCLoad = prCompensationVCLoad;
  prInitialize->prTransientDetectSetup = prTransientDetectSetup;
  prInitialize->prTransientDetectEnable = prTransientDetectEnable;
  prInitialize->prTransientDetectMode = prTransientDetectMode;
  prInitialize->prTransientDetectType = prTransientDetectType;
  prInitialize->prTransientDetectHiLim = prTransientDetectHiLim;
  prInitialize->prTransientDetectLoLim = prTransientDetectLoLim;
  prInitialize->prRailsAutoEnabled = prRailsAutoEnabled;
  prInitialize->prVrailMax = prVrailMax;
  prInitialize->prVrailMin = prVrailMin;
  prInitialize->prRailsMode = prRailsMode;
  prInitialize->prNumStackSlaves = prNumStackSlaves;

  prCFM->setProperties(prForceVSetup, prForceISetup, prForceType, prMeasureSamples, prMeasureDelay, prForceV, prForceI, prForceVRange, prForceIRange, prClampVMax, prClampVMin, prClampIMin, prClampIMax, prMeasureVRange, prMeasureIRange, prConnectSetup, prConnectPath, prHSConnectMode, prGateState, prMeasureSetup, prMeasureClear, prMeasureType, prMeasureMode, prMeasureFilterType, prChannelForceV, prRippleConnectPath, prConfigMode);
  LbPresentChecker::getInstance().setProperties(prGateState, prConnectPath, prHSConnectMode, prLSConnectMode);

  WfGdtHelper::pr.prWaveformLoops = prWfLoop;
  WfGdtHelper::pr.prWaveformSampleRate = prWfSrate;
  WfGdtHelper::pr.prWaveformRange = prWfRange;
  WfGdtHelper::pr.prPreparedSourceTriggerSyncref = prPreparedSourceTriggerSyncRef;
  WfGdtHelper::pr.prPreparedSourceTriggerType = prPreparedSourceTriggerType;

  RegisterGDTInstrument(new FPVI_GDT_Instrument(*prMgr, hwType)); // Register the GDTs
}

namespace {
  // helper to store all rsc with wait and I2c protection
  // on FPVI CPInx CALBUS_STORE_ALL performs read/modify/write to IdEeprom via I2C port0.
  // Thus need to protect the I2C transaction with mutex lock per slot (follow procedure in I2C_Bus.h)
  class RelaySwitchCounterStoreAll {
  public:
    RelaySwitchCounterStoreAll(Core::HWContext &hwc, Core::Instrument const &instr) :
      hwc(hwc), instr(instr),
      i2c(instr.getBus().getI2cBus("CpiId")),
      lock(i2c.getMutex()) { // take ownership of I2C CPI bus for the slot
      i2c.init(hwc, Core::I2C_Bus::S400k); // FPVI IdEeprom is I2C_EepromT1 with default speed

      Core::Register &reg(hwc.getRegister());
      reg.setRegisterBus(instr.getRegisterBusByIndex(0));
      reg.write(SEG0::CPIN::CALBUS, SEG0::CPIN::CALBUS_STORE_ALL);
      hwc.usDelay() |= reg.getTag(0).get(); // sync 
    }
    ~RelaySwitchCounterStoreAll() {
      i2c.disable(hwc); // release I2C CPI bus for the slot
    } // release lock

    bool isBusy() const {
      Core::Register &reg(hwc.getRegister());
      reg.setRegisterBus(instr.getRegisterBusByIndex(1)); // seg1
      hwc.usDelay().wait(1000); // read every 1ms. No need for reg.getTag() to minimize reg burden
      return reg.read(SEG1::CPIN::I2C_CSR) & SEG1::CPIN::I2C_CSR_RSC_BUSY;
    }

  private:
    Core::HWContext &hwc;
    Core::Instrument const &instr;
    Core::I2C_Bus &i2c;
    Cosmos::Mutex::Lock lock;
  };
}

void FPVI_DRIVER::ProcessEvent(UTL_DRIVER_EVENT event)
{
  switch (event) {
  case UTL_DRIVER_EVENT_PROGRAM_PRE_LOAD:
    break; // hw already inited with config fullreset
  case UTL_DRIVER_EVENT_PROGRAM_PINMAP: { // In between the test program pre load and post load
    if (!FPVI_LIB::BasicTableInfo::GetInstance().IsInitialized()) {
      // WARNING: all objects of the classes derived from those in namespace
      // N_BasicTable are REQUIRED to be instantiated
      // before UTL_DRIVER_EVENT_PROGRAM_PINMAP event handled in the driver (FPVI_DRIVER::ProcessEvent).

      // Summon the singletons to ensure all their members instanitated so that
      // BasicTableInfo::GetInstance().Initialize() will initialize the member variables correctly.

      //===== Summon the related singletons=========
      FPVIWFMgr::getInstance();

      const Core::Resource fpviRsrc(UTL_BOARD_NAME_FPVI);
      FPVI_LIB::BasicTableInfo::GetInstanceNC().Initialize(fpviRsrc);

      maxChannelIndex = FPVI_LIB::BasicTableInfo::GetInstance().GetMaxInstance() / NUM_RESOURCES_PER_CHANNEL_FPVI;
    }

    // Board initialization
    const PinML& allPins(TestProg.GetActiveAdapterboard().GetPinList());
    if (allPins.Valid()) {
      Cosmos::BitMask loadedSites;
      for (UTL::SiteIter siteIter = UTL::LoadedSites.Begin(); !siteIter.End(); ++siteIter) {
        loadedSites += (*siteIter);
      }
      Core::SiteHelper siteHelper;
      siteHelper.changeSites(loadedSites);
      utl_IPinML iPins(UTL_GetInternalPinML(allPins));
      iPins.SetFilter(GetHardwareType());
      Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());

      Core::TesterBus::ErrorStatus errStatus;
      for (Core::InstrItemRsrcIter itr(iPins.GetFilteredTesterBusResource()); !itr.atEnd(); ++itr) {
        Core::Instrument &instr(itr.getInstrument());
        Core::HWContext::ResourcePusher push(hwc, *itr);
        instr.fullReset(hwc);
        instr.checkAndClearStatus(errStatus);
      }

      // construct mapping between res and instance
      resourceMap.reset();
      for (utl_IPinMLIter pinItr(iPins.Begin()); !pinItr.End() ; ++pinItr) {
        const utl_PinSRec& pinSRec(*pinItr);
        resourceMap.collect(pinSRec);
      }

      bool hasError = false;
      std::ostringstream ostr;
      for (auto sitr(errStatus.msgMap().begin()), seitr(errStatus.msgMap().end()); sitr != seitr; ++sitr) {
        for (auto mitr(sitr->second.begin()), meItr(sitr->second.end()); mitr != meItr; ++mitr) {
          hasError = true;
          if (sitr->first < 0) ostr <<" System: 0x";
          else ostr <<" Slot[" << sitr->first << "]: 0x";
          ostr << std::hex << mitr->first << std::dec << " " << mitr->second << std::endl;
        }
      }
      if (hasError) {
        UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, ostr.str().c_str(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
      }
      else {
        // initialize all property cache to match the hardware
        for (int idx = GetPropertiesNum(); --idx >= 0;)
          if (GetProperty(idx))
            GetProperty(idx)->InitializeCache();

        // initilize all local property cache to match the hardware
        for (auto property : needResetLocalProperties) {
          property->InitializeCache();
        }
      }
    }
    break;
  }
  case UTL_DRIVER_EVENT_PROGRAM_POST_UNLOAD: {
    // do not use active adapterboard FPVI resources as active adapterboard may change many times before unload.
    // use all installed FPVI resources. Untouched boards have nothing to store and immediately return as not busy.
    Core::Resource rsrc(UTL_HWTYPE_FPVI); // guaranteed to be valid if idriver exists
    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    using RSCStoreAllList = std::list<RelaySwitchCounterStoreAll>;
    RSCStoreAllList rscStoreAlls;
    for (Core::InstrItemRsrcIter instItr(rsrc); !instItr.atEnd(); ++instItr) { // loop per fpvi slot
      rscStoreAlls.emplace_back(hwc, instItr.getInstrument());
    }

    // separate into another loop for parallel wait across multiple boards
    int timeout(1000);// 1ms(interval) * 1000 = 1 sec (103 relay info * 5ms interval + extra delay)
    do {
      RSCStoreAllList::const_iterator rtr(rscStoreAlls.cbegin());
      RSCStoreAllList::const_iterator const &rEnd(rscStoreAlls.cend());
      while (rtr != rEnd) {
        if (!rtr->isBusy())
          rtr = rscStoreAlls.erase(rtr); // remove board from list
        else
          ++rtr;
      }
    } while (!rscStoreAlls.empty() && (--timeout > 0));
    break;
  }
  case UTL_DRIVER_EVENT_RESET_TEST: { // When user press reset button
    PinML const &allPins(TestProg.GetActiveAdapterboard().GetPinList());
    if (allPins.Valid()) {
      Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
      utl_IPinML pins(UTL_GetInternalPinML(allPins));
      pins.DisableInvalidPins();
      pins.SetFilter(GetHardwareType());
      const Core::Resource& rsrc(pins.GetFilteredTesterBusResource());
      for (Core::InstrItemRsrcIter instItr(rsrc); !instItr.atEnd(); ++instItr) {
        Core::Instrument& inst(instItr.getInstrument());
        Core::HWContext::ResourcePusher push(hwc, *instItr);
        inst.fullReset(hwc);
      }

      // initialize all property cache to match the hardware
      for (int idx = GetPropertiesNum(); --idx >= 0;)
        if (GetProperty(idx))
          GetProperty(idx)->InitializeCache();
      
      // initilize all local property cache to match the hardwaare
      for (auto property : needResetLocalProperties) {
        property->InitializeCache();
      }

      // Update the ganging related caches for static ganging pins
      // TODO reuse pin interpreter code and enhance
      for (utl_IPinMLIter pinItr(pins.Begin()); !pinItr.End() ; ++pinItr) {
        const utl_PinSRec& pinSRec(*pinItr);
        UTLPinTypeStruct ptStruct(pinSRec.GetPinTypeID());
        UTLPinType pinType(ptStruct.PinTypeObjID);
        UTLVIPinType viPinType = pinType.GetVIPinType();

        if (viPinType.Valid() && viPinType.CheckControlFlag(UTLVIPinType::AllowGanging)) {
          FloatS iccMax(FPVI_CURRENT_MAX);
          FloatS vccMax(FPVI_VOLTAGE_MAX);

          // current
          iccMax = viPinType.GetMaxAbsoluteCurrent();
          if (iccMax == UTL_VOID) 
            iccMax = FPVI_CURRENT_MAX; // user not defined current

          // voltage
          UTL::Expression expr = pinType.GetMaxAbsExpr(PINTYPE_VOLTAGE);
          if (expr.Valid())
            vccMax = expr.GetFloatValue().GetScalarValue();
          if (vccMax == UTL_VOID)
            vccMax = FPVI_VOLTAGE_MAX; // user not defined voltage

          if (iccMax > FPVI_CURRENT_MAX || vccMax > FPVI_VOLTAGE_MAX)
            static_cast<FPVI_PIN_TYPE_INTERPRETER*>(prPinType)->updateCaches(pinSRec.GetInstance(), iccMax, vccMax, std::ceil(fabs(vccMax / FPVI_VOLTAGE_MAX)));
        }
      }
    }
    break;
  }
  case UTL_DRIVER_EVENT_PROGRAM_START: // = SOT
    break;
  case UTL_DRIVER_EVENT_END_OF_TEST: // = EOT
    // A decision was made to not disconnect stuff upon the end of test and let the user do that in the OnPowerDown flow.
    // CheckAndClearStatus
    if (UTL_DRIVER_MANAGER::IsExtendedValidation()) {
      const PinML& allPins(TestProg.GetActiveAdapterboard().GetPinList());
      if (allPins.Valid()) {
        Cosmos::BitMask loadedSites;
        for (UTL::SiteIter siteIter = UTL::LoadedSites.Begin(); !siteIter.End(); ++siteIter) {
          loadedSites += (*siteIter);
        }
        Core::SiteHelper siteHelper;
        siteHelper.changeSites(loadedSites);
        utl_IPinML iPins(UTL_GetInternalPinML(allPins));
        iPins.SetFilter(GetHardwareType());
        Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());

        Core::TesterBus::ErrorStatus errStatus;
        for (Core::InstrItemRsrcIter itr(iPins.GetFilteredTesterBusResource()); !itr.atEnd(); ++itr) {
          Core::Instrument &instr(itr.getInstrument());
          Core::HWContext::ResourcePusher push(hwc, *itr);
          instr.checkAndClearStatus(errStatus);
        }

        bool hasError = false;
        std::ostringstream ostr;
        for (auto sitr(errStatus.msgMap().begin()), seitr(errStatus.msgMap().end()); sitr != seitr; ++sitr) {
          for (auto mitr(sitr->second.begin()), meItr(sitr->second.end()); mitr != meItr; ++mitr) {
            hasError = true;
            if (sitr->first < 0) ostr <<" System: 0x";
            else ostr <<" Slot[" << sitr->first << "]: 0x";
            ostr << std::hex << mitr->first << std::dec << " " << mitr->second << std::endl;
          }
        }
        if (hasError) {
          UTL_ReportExtValidationWarning(ostr.str().c_str());
        }
      }
    }
    break;
  case UTL_DRIVER_EVENT_TRANSIENT_DETECT: {
    // UTL_DRIVER (FPVI_DRIVER) owns all properties, so it knows about prTransientDetectEnable
    FPVI_PR_TRANSIENTDETECT_ENABLE *prTransientDetectEnable(dynamic_cast<FPVI_PR_TRANSIENTDETECT_ENABLE *>(GetProperty(VI_PR_TRANSIENTDETECT_ENABLE)));
    if (!prTransientDetectEnable)
      break; // should never reach here as UTL_DRIVER_EVENT_TRANSIENT_DETECT should be called after pr ctor in driver initialize

    PinML const &allPins(TestProg.GetActiveAdapterboard().GetPinList());
    if (allPins.Valid()) {
      Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
      Core::Register &reg(hwc.getRegister());
      utl_IPinML pins(UTL_GetInternalPinML(allPins));
      pins.DisableInvalidPins();
      pins.SetFilter(GetHardwareType());

      int numTransientError(0);
      const int NUM_RESOURCE_ERROR_MAX(4);
      std::ostringstream stm;
      utl_IPinMLIter pinItr;
      for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
        if (prTransientDetectEnable->GetCache(pinItr->GetInstance())) {
          // read transient detect alarms and clear both if either one/both are latched and print message of transient detect alarms
          const Core::ResourceItem &rsrcItem(pinItr->GetTesterBusResourceItem());
          Core::Resource rsrc(rsrcItem);
          if (channelGangMgrInst.isGanged(rsrcItem))
            channelGangMgrInst.expandRsrc(rsrc, rsrcItem);
          reg.setResource(rsrc);
          unsigned const CTRLLatchData(reg.read(CH_THR_CTRL) & CH_THR_CTRL_LTCH_H_L);
          if (CTRLLatchData) {
            reg.write(CH_THR_CTRL, CH_THR_CTRL_LTCH_H_L); // reset transient detect alarms
            // if either CH_THR_CTRL_LTCH_H or CH_THR_CTRL_LTCH_L are set, then transient detected
            if (numTransientError < NUM_RESOURCE_ERROR_MAX) {
              stm  << "*** Transient Detect Alarm in FPVI ***  Flow Node: " << RunTime.GetActiveFlowNode().GetName() 
                        << ", Test Group: " << RunTime.GetActiveTest().GetName()
                        << ", Test Block: " << RunTime.GetActiveTestBlockName() 
                        << ", Pin: " << pinItr->GetPinName() << ", SITE_" << pinItr->GetSite();

              if (CTRLLatchData == CH_THR_CTRL_LTCH_H_L)
                stm << ", Both alarm bits set\n";
              else if ((CTRLLatchData & CH_THR_CTRL_LTCH_H) == CH_THR_CTRL_LTCH_H)
                stm << ", High alarm bit set\n";
              else
                stm << ", Low alarm bit set\n";
            }
            else if (++numTransientError == NUM_RESOURCE_ERROR_MAX)
              stm << "...\n";
          }
        }
      }
      std::cout << stm.str().c_str(); // print message of transient detect alarms
/* TODO match FPVIx behavior now, consider using error or warning instead
      UTL_ReportError (UTL_ERR_GENERIC_WARNING, stm.str().c_str(),
                       *pinItr, UTL_VOID, __FILE__, __LINE__);
*/
    }
    break;
  }
  case UTL_DRIVER_EVENT_POWER_CYCLED:
  case UTL_DRIVER_EVENT_PROGRAM_POST_LOAD:
  case UTL_DRIVER_EVENT_PROGRAM_PRE_UNLOAD:
  case UTL_DRIVER_GLOBAL_STORED_STATE_OPENED:
  case UTL_DRIVER_GLOBAL_STORED_STATE_EXECUTED:
  case UTL_DRIVER_GLOBAL_STORED_STATE_CLOSED:
  case UTL_DRIVER_MESSAGE_SYNCBUS_FREE:
  case UTL_DRIVER_EVENT_POST_INITIALIZE:
  default:
    break;
  }
}

void FPVI_PR_CONFIG::GetConstraints(utl_IPinML const &pins, FloatM1D &mini, FloatM1D &maxi) const
{
  utl_IPinMLIter pinItr(pins.Begin());
  utl_IRWFloatM1DIter minItr(mini, pinItr);
  utl_IRWFloatM1DIter maxItr(maxi, pinItr);
  for (; !pinItr.End() ; ++pinItr) {
    int const instance(pinItr->GetInstance());
    *minItr = -GetCache(instance);
    *maxItr =  GetCache(instance);
  }
}

FPVI_PR_CONFIG_SETUP::FPVI_PR_CONFIG_SETUP(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION description) :
  UTL_PROPERTY_STRUCT_PINML(propertyId, description),
  prConfigV(nullptr),
  prMeasureVRange(nullptr),
  prClampVMin(nullptr),
  prClampVMax(nullptr),
  prConfigI(nullptr),
  prMeasureIRange(nullptr),
  prClampIMin(nullptr),
  prClampIMax(nullptr),
  prConfigMode(nullptr),
  prGateState(nullptr),
  prConnectSetup(nullptr),
  prNumStackSlaves(nullptr),
  prRailsVSetup(nullptr),
  prPerChannelClampVMax(nullptr), 
  prPerChannelClampVMin(nullptr),
  prPerChannelClampIMax(nullptr),
  prPerChannelClampIMin(nullptr),
  prConfigVChanged(nullptr)
{
}

bool FPVI_PR_CONFIG_SETUP::Validate(utl_IPinML const &pins, const UTL_GENERIC_STRUCT& value) const
{
  DO_PROFILE(Profiler profiler("FPVI_PR_CONFIG_SETUP::Validate"));

  const UTL_VI_CONFIG_SETUP_STRUCT& st(static_cast<const UTL_VI_CONFIG_SETUP_STRUCT&>(value));
  bool ret(true);

  auto isValidPinType = [&] (utl_IPinMLIter const &piter) -> bool {
    bool ret(true);
    unsigned pinTypeID = (*piter).GetPinTypeID();
    UTLPinTypeStruct ptStruct(pinTypeID);
    UTLPinType pinType(ptStruct.PinTypeObjID);
    UTLVIPinType viPinType = pinType.GetVIPinType();
    if (viPinType.Valid() && viPinType.CheckControlFlag(UTLVIPinType::AllowGanging)) {
      // FPVIx doesn't check the Voltage
      UTL::Expression expr = pinType.GetMaxAbsExpr(PINTYPE_VOLTAGE);
      if ((viPinType.GetMaxAbsoluteCurrent() > FPVI_CURRENT_MAX) || (expr.Valid() && expr.GetFloatValue().GetScalarValue() > FPVI_VOLTAGE_MAX)) {
        UTL_ReportError(UTL_ERR_INVALID_PIN, "Invalid Pin for Ganging specified. Pin has already ganged via the Adapterboard", *piter, UTL_VOID, __FILE__, __LINE__);
        ret = false;
      }
    }
    return ret;
  };

  auto isValidConfiguration = [&] (double vMax, double iMax, bool continuous, int &multiplier) -> bool {
    double currentMax = continuous ? FPVI_CURRENT_CONTINUOUS_MODE_MAX : FPVI_CURRENT_MAX;
  
    GANG_MULTIPLIER gangMultiplier = static_cast<GANG_MULTIPLIER>(std::ceil(fabs(iMax / currentMax)));
    if (!ChannelGangMgr::isValidGang(gangMultiplier)) {
      return false;
    }
  
    GANG_MULTIPLIER stackMultiplier = static_cast<GANG_MULTIPLIER>(std::ceil(fabs(vMax / FPVI_VOLTAGE_MAX)));
    if (!ChannelGangMgr::isValidGang(stackMultiplier)) {
      return false;
    }
  
    multiplier += ChannelGangMgr::isGanged(gangMultiplier) ? static_cast<int>(gangMultiplier) : 0;
    multiplier += ChannelGangMgr::isGanged(stackMultiplier) ? static_cast<int>(stackMultiplier) : 0;
  
    if (multiplier > static_cast<int>(GANG_MULTIPLIER::GANG_MAX)) {
      return false;
    }
    return true;
  };

  switch (st.Task) {
  case UTL_VI_SET_CONFIG_INDEPENDENT_TASK:
  case UTL_VI_SET_CONFIG_NO_MODE_TASK:
  case UTL_VI_SET_CONFIG_WITH_MODE_TASK:
  {
    int numPins(pins.GetNumPins());
    FloatM1D maxV(numPins, st.MaxV);
    FloatM1D maxI(numPins, st.MaxI);
    VIConfigModeM1D configMode(numPins, (st.Task == UTL_VI_SET_CONFIG_NO_MODE_TASK) ? VIConfigModeM(VI_CONFIG_PULSED) : st.Config);
    utl_IPinMLIter piter;
    utl_IRWFloatM1DIter maxVIter(maxV, piter);
    utl_IRWFloatM1DIter maxIIter(maxI, piter);
    utl_IREnumM1DIter configModeIter(configMode, piter);

    Cosmos::BitMask usedChannels;
    for (piter = pins.RBegin(); !piter.End(); --piter) {
      const int channelIndex(piter->GetInstance() / NUM_RESOURCES_PER_CHANNEL_FPVI);

      if (usedChannels[channelIndex]) continue;
      usedChannels += channelIndex;
      
      // different behavior with FPVIx which allows apart channels which has previously ganged via the Adapterboard.
      if (!isValidPinType(piter)) {
        ret = false;
      }

      int multiplier(0);
      if ((st.Task == UTL_VI_SET_CONFIG_NO_MODE_TASK) || (st.Task == UTL_VI_SET_CONFIG_WITH_MODE_TASK)) {
        double vmax = *maxVIter;
        double imax = *maxIIter;
        VI_CONFIG_MODE configMode = (VI_CONFIG_MODE)*configModeIter;
        bool continuous = (configMode == VI_CONFIG_CONTINUOUS); 

        if (!isValidConfiguration(vmax, imax, continuous, multiplier)) {
          UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE, "Invalid parameters: Not a valid combination of MaxV and MaxI.",
                  *piter,
                  "Vmax", (FloatS)vmax,
                  "Imax", (FloatS)imax,
                  "Config Mode", (VIConfigModeS)configMode,
                  __FILE__, __LINE__);
          ret = false;
        }
      } 
      else { //UTL_VI_SET_CONFIG_INDEPENDENT_TASK
        Core::ResourceItem const &rsrcItem(piter->GetTesterBusResourceItem());
        multiplier = channelGangMgrInst.getMultiplier(rsrcItem);
      }

      const int channel(channelIndex % NUM_CHANNELS_PER_BOARD_FPVI + 1); // 1 base
      if (!ChannelGangMgr::isLegalMasterChannel(channel, multiplier)) {
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                        "Channel usage error - specified pin is not master channel of ganged group",
                        UTL_GetPinMLFromPgid((*piter).GetPgid()),
                        (*piter).GetSite(),
                        "Gang Multiplier",
                        IntS(multiplier),
                        __FILE__,
                        __LINE__);
        ret = false;
      }
    } // for (piter = pins.RBegin(); !piter.End(); --piter)

    if(ret && st.Task == UTL_VI_SET_CONFIG_WITH_MODE_TASK) {
      VIConfigModeM1D configMode(pins.GetNumPins(), st.Config);
      if (!prMgr->ValidateProperty(VI_PR_CONFIG_MODE, pins, configMode))
        ret = false;
    }
    break;
  }
  default:
    ret = false;
    break;
  }
  return ret;
}

void FPVI_PR_CONFIG_SETUP::Write(utl_IPinML const &pins, const UTL_GENERIC_STRUCT& value)
{
  DO_PROFILE(Profiler profiler("FPVI_PR_CONFIG_SETUP::Write"));
  const UTL_VI_CONFIG_SETUP_STRUCT& st(static_cast<const UTL_VI_CONFIG_SETUP_STRUCT&>(value));

  switch (st.Task) {
  case UTL_VI_SET_CONFIG_INDEPENDENT_TASK:
    SetPinsIndependent(pins);
    break;
  case UTL_VI_SET_CONFIG_NO_MODE_TASK:
  case UTL_VI_SET_CONFIG_WITH_MODE_TASK:
  {
    int numPins(pins.GetNumPins());
    FloatM1D maxV(numPins, st.MaxV);
    FloatM1D maxI(numPins, st.MaxI);
    VIConfigModeM1D configMode(numPins, (st.Task == UTL_VI_SET_CONFIG_NO_MODE_TASK) ? VIConfigModeM(VI_CONFIG_PULSED) : st.Config);

    bool redundant = true;
    utl_IPinMLIter piter;
    utl_IRWFloatM1DIter maxVIter(maxV, piter);
    utl_IRWFloatM1DIter maxIIter(maxI, piter);
    utl_IREnumM1DIter configModeIter(configMode, piter);
    Cosmos::BitMask usedChannels;

    for (piter = pins.RBegin(); !piter.End(); --piter) {
      const int instance(piter->GetInstance());
      const int channelIndex(instance / NUM_RESOURCES_PER_CHANNEL_FPVI);

      if (usedChannels[channelIndex]) continue;
      usedChannels += channelIndex;

      if (!prConfigV->IsRedundant(instance, *maxVIter) ||
          !prConfigI->IsRedundant(instance, *maxIIter) ||
          ((st.Task == UTL_VI_SET_CONFIG_WITH_MODE_TASK) && !prConfigMode->IsRedundant(instance, *configModeIter)))
      {
        redundant = false;
        break;
      }
    }

    if (redundant) break;  // values does not change, no need to do anything

    SetPinsIndependent(pins);

    auto lambda = [&] (int instance, double vMax, double iMax, bool continuous, int &multiplier, GANG_TYPE &gangType) {
      double currentMax = continuous ? FPVI_CURRENT_CONTINUOUS_MODE_MAX : FPVI_CURRENT_MAX;
     
      GANG_MULTIPLIER gangMultiplier = static_cast<GANG_MULTIPLIER>(std::ceil(fabs(iMax / currentMax)));
      GANG_MULTIPLIER stackMultiplier = static_cast<GANG_MULTIPLIER>(std::ceil(fabs(vMax / FPVI_VOLTAGE_MAX)));
     
      if (ChannelGangMgr::isGanged(gangMultiplier)) {
        multiplier += static_cast<int>(gangMultiplier);
        gangType = GANG_TYPE::GANG;
      }
      if (ChannelGangMgr::isGanged(stackMultiplier)) {
        const int stackNum(static_cast<int>(stackMultiplier));
        multiplier += stackNum;
        gangType = (gangType == GANG_TYPE::NO_GANGANDSTACK) ? GANG_TYPE::STACK : GANG_TYPE::MIX;
        prNumStackSlaves->SetCache(instance, stackNum);
      }
      if (multiplier == 0) multiplier = 1;
    };

    usedChannels.clear();
    for (piter = pins.RBegin(); !piter.End(); --piter) {
      const int instance(piter->GetInstance());
      const int channelIndex(instance / NUM_RESOURCES_PER_CHANNEL_FPVI);

      if (usedChannels[channelIndex]) continue;
      usedChannels += channelIndex;

      double vmax = *maxVIter;
      double imax = *maxIIter;
      VI_CONFIG_MODE configMode = (VI_CONFIG_MODE)*configModeIter;
      bool continuous = (configMode == VI_CONFIG_CONTINUOUS); 
      int multiplier(0);
      GANG_TYPE gangType(GANG_TYPE::NO_GANGANDSTACK);
      lambda(instance, vmax, imax, continuous, multiplier, gangType);

      if (ChannelGangMgr::isGanged(multiplier)) {
        Core::ResourceItem const &firstRItem(ChannelGangMgr::getFirstRsrcItemOfChannel(piter->GetTesterBusResourceItem()));
        int const rsrcItemId(firstRItem.getRsrcNum());
        std::ostringstream mask;
        mask <<  "0-" << (multiplier-1);
        Cosmos::BitMask gangMask(mask.str());
  
        gangMask.shift((rsrcItemId));
        Core::Resource gangRsrc(ChannelGangMgr::createGangResourceGroup(firstRItem.getName(), gangMask));
        gangMask.clear();
        
        channelGangMgrInst.insertGangedResource(firstRItem, gangRsrc, gangType);
      }

      for (int idx(0), incr = instance; idx < multiplier; idx++, incr+=NUM_RESOURCES_PER_CHANNEL_FPVI) {
        prConfigV->SetCache(incr, vmax);
        prConfigVChanged->SetCache(incr, true);
        prConfigI->SetCache(incr, imax);
        if (st.Task == UTL_VI_SET_CONFIG_WITH_MODE_TASK) {
          prConfigMode->SetCache(incr, configMode);
        }
      }

      UTLPinTypeStruct ptStruct((*piter).GetPinTypeID());
      UTLPinType pinType(ptStruct.PinTypeObjID);
      int hwType = (*piter).GetHardwareType();

      // update hw constraints
      std::lock_guard<std::recursive_mutex> lock(mtx());
      pinType.UpdateHWConstraint(hwType, PINTYPE_CURRENT, -imax, imax);
      pinType.UpdateHWConstraint(hwType, PINTYPE_VOLTAGE, -vmax, vmax);
    }  // for (piter = pins.RBegin(); !piter.End(); --piter)
    VIGateStateM1D gateStateM1D(numPins, VI_GATE_OFF_LOZ);
    prGateState->Write(pins, gateStateM1D);

    VIConnectPathM1D pathM1D(numPins, UTL::VI_DISCONNECTED);
    VIConnectModeM1D modeM1D(numPins, VI_MODE_LOCAL);
    prConnectSetup->Write(pins, UTL_VI_CONNECT_STRUCT(UTL_VI_DISCONNECT_TASK, pathM1D, modeM1D, UTL_VOID));
    break;
  }
  default:
    break;
  }
}

void FPVI_PR_CONFIG_SETUP::setProperties(FPVI_PR_CONFIG *lprConfigV,
                                         FPVI_PR_FLOAT_MUX_PM1D *lprMeasureVRange,
                                         FPVI_PR_CLAMP_MIN *lprClampVMin,
                                         FPVI_PR_CLAMP_MAX *lprClampVMax,
                                         FPVI_PR_CONFIG *lprConfigI,
                                         FPVI_PR_FLOAT_MUX_PM1D *lprMeasureIRange,
                                         FPVI_PR_CLAMP_MIN *lprClampIMin,
                                         FPVI_PR_CLAMP_MAX *lprClampIMax,
                                         FPVI_PR_CONFIG_MODE *lprConfigMode,
                                         FPVI_PR_GATE_STATE *lprGateState,
                                         FPVI_PR_CONNECT_SETUP *lprConnectSetup,
                                         UTL_PROPERTY_INT_MUX_PM1D *lprNumStackSlaves,
                                         FPVI_PR_RAILSV_SETUP *lprRailsVSetup,
                                         UTL_PROPERTY_BOOL_MUX_PM1D *lprRailsAutoEnabled,
                                         UTL_PROPERTY_FLOAT_MUX_PM1D *lprPerChannelClampVMax,
                                         UTL_PROPERTY_FLOAT_MUX_PM1D *lprPerChannelClampVMin,
                                         UTL_PROPERTY_FLOAT_MUX_PM1D *lprPerChannelClampIMax,
                                         UTL_PROPERTY_FLOAT_MUX_PM1D *lprPerChannelClampIMin,
                                         UTL_PROPERTY_BOOL_MUX_PM1D *lprConfigVChanged,
                                         UTL_PROPERTY_FLOAT_MUX_PM1D *lprMeasureVRangeHw)
{

  prConfigV = lprConfigV;
  prMeasureVRange = lprMeasureVRange;
  prClampVMin = lprClampVMin;
  prClampVMax = lprClampVMax;
  prConfigI = lprConfigI;
  prMeasureIRange = lprMeasureIRange;
  prClampIMin = lprClampIMin;
  prClampIMax = lprClampIMax;
  prConfigMode = lprConfigMode;
  prGateState = lprGateState;
  prConnectSetup = lprConnectSetup;
  prNumStackSlaves = lprNumStackSlaves;
  prRailsVSetup = lprRailsVSetup;
  prRailsAutoEnabled = lprRailsAutoEnabled;
  prPerChannelClampVMax = lprPerChannelClampVMax;
  prPerChannelClampVMin = lprPerChannelClampVMin;
  prPerChannelClampIMax = lprPerChannelClampIMax;
  prPerChannelClampIMin = lprPerChannelClampIMin;
  prConfigVChanged = lprConfigVChanged;
  prMeasureVRangeHw = lprMeasureVRangeHw;
}

void FPVI_PR_CONFIG_SETUP::SetPinsIndependent(utl_IPinML const &pins)
{
  int numPins = pins.GetNumPins();
  VIGateStateM1D gateStateM1D(numPins, VI_GATE_OFF_LOZ);
  prGateState->Write(pins, gateStateM1D);

  VIConnectPathM1D pathM1D(numPins, UTL::VI_DISCONNECTED);
  VIConnectModeM1D modeM1D(numPins, VI_MODE_LOCAL);
  prConnectSetup->Write(pins, UTL_VI_CONNECT_STRUCT(UTL_VI_DISCONNECT_TASK, pathM1D, modeM1D, UTL_VOID));

  Core::Resource rsrc;
  channelGangMgrInst.expandRsrc(rsrc, pins.GetFilteredTesterBusResource());
  prRailsVSetup->setPowerRailsMode(rsrc, false); // set pulse mode

  Cosmos::BitMask usedChannels;
  for (utl_IPinMLIter piter(pins.RBegin()); !piter.End(); --piter) {
    const int instance(piter->GetInstance());
    const int channelIndex(instance / NUM_RESOURCES_PER_CHANNEL_FPVI);

    if (usedChannels[channelIndex]) continue;
    usedChannels += channelIndex;

    Core::ResourceItem const &firstRItem(ChannelGangMgr::getFirstRsrcItemOfChannel(piter->GetTesterBusResourceItem()));

    int const multiplier(channelGangMgrInst.getMultiplier(firstRItem));
    if ((!ChannelGangMgr::isGanged(multiplier)) && (prConfigMode->GetCache(instance) == VI_CONFIG_PULSED)) {
      continue;
    }

    for (int i(0), inst = instance; i < multiplier; ++i, inst+=NUM_RESOURCES_PER_CHANNEL_FPVI) {
      prRailsAutoEnabled->SetCache(inst, true);
      prConfigI->SetCache(inst, FPVI_CURRENT_MAX);
      prClampIMax->SetCache(inst, FPVI_CURRENT_MAX);
      prClampIMin->SetCache(inst, -FPVI_CURRENT_MAX);
      prPerChannelClampIMax->SetCache(inst, FPVI_CURRENT_MAX);
      prPerChannelClampIMin->SetCache(inst, -FPVI_CURRENT_MAX);
      prMeasureIRange->SetCache(inst, FPVI_CURRENT_MAX);
  
      prConfigV->SetCache(inst, FPVI_VOLTAGE_MAX);
      prConfigVChanged->SetCache(inst, true);
      prClampVMax->SetCache(inst, FPVI_VOLTAGE_MAX);
      prClampVMin->SetCache(inst, -FPVI_VOLTAGE_MAX);
      prPerChannelClampVMax->SetCache(instance, FPVI_VOLTAGE_MAX);
      prPerChannelClampVMin->SetCache(instance, -FPVI_VOLTAGE_MAX);
      prMeasureVRange->SetCache(inst, FPVI_VOLTAGE_MAX);
      prMeasureVRangeHw->SetCache(instance, FPVI_MVRANGE_DEF);
  
      prConfigMode->SetCache(inst, VI_CONFIG_PULSED);
    }
    
    unsigned pinTypeID(piter->GetPinTypeID());
    UTLPinTypeStruct ptStruct(pinTypeID);
    UTLPinType pinType(ptStruct.PinTypeObjID);
    // update hw constraints
    int hwType(piter->GetHardwareType());
    std::lock_guard<std::recursive_mutex> lock(mtx());
    pinType.UpdateHWConstraint(hwType, PINTYPE_CURRENT, -FPVI_CURRENT_MAX, FPVI_CURRENT_MAX);
    pinType.UpdateHWConstraint(hwType, PINTYPE_VOLTAGE, -FPVI_VOLTAGE_MAX, FPVI_VOLTAGE_MAX);

    channelGangMgrInst.removeGangedResource(firstRItem);
    prNumStackSlaves->SetCache(instance, 1);
  }
}

void FPVI_PR_CONNECT_PATH::Get(const utl_IPinML& pins, VIConnectPathM1D& value)
{
  static UTL_PROPERTY_PINBASE_INDEXER const &mtxIndexer(getPrMtxState()->GetIndexer());

  utl_IPinMLIter pinIter(pins.Begin());
  utl_IRWDataM1DIter<ITER_SVTYPE> ivalue(value, pinIter);
  for (; !pinIter.End(); ++pinIter) {
    const utl_PinSRec& pinSRec(*pinIter);
    const int instance = pinSRec.GetInstance();
    *ivalue = GetCache(instance); // Get connect path per channel from cache

    if ((*ivalue == VI_TO_DUT) && (prHSConnectMode->GetCache(instance) != VI_MODE_VM)) {
      // For matrix connection, check specific port is connected to DUT or not.
      unsigned pinState = getPrMtxState()->GetCache(mtxIndexer.GetPinInstance(pinSRec));
      unsigned chanPort = instance % FPVI_MatrixDefines::PortSize;

      pinState &= ((MATRIX_PATH_A_HF << chanPort) | (MATRIX_PATH_A_LF << chanPort));
      if (!pinState) {
        *ivalue = VI_DISCONNECTED;
      }
    }
  }
}

FPVI_PR_GATE_STATE::FPVI_PR_GATE_STATE(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION description, int numRsrcPerBucket, VI_GATE_STATE init, unsigned numMuxPath, std::vector<VI_GATE_STATE> const &constraints) :
  UTL_PROPERTY_ENUM_MUX_PM1D<VI_GATE_STATE>(propertyId, description, numRsrcPerBucket, init, numMuxPath, constraints),
  prConfigMode(nullptr),
  prHSConnectMode(nullptr),
  prForceType(nullptr),
  prForceVSetup(nullptr),
  prForceV(nullptr),
  prMeasureIRange(nullptr),
  prClampIMin(nullptr),
  prClampIMax(nullptr),
  prForceISetup(nullptr),
  prBandwidthFrequency(nullptr),
  prForceVRange(nullptr),
  prevGateOffState(FPVI_PR_LOCAL, UTL_PROPERTY_CACHE_ONLY, numRsrcPerBucket, VI_GATE_OFF_LOZ, numMuxPath, {VI_GATE_OFF_LOZ, VI_GATE_OFF_HIZ}),
  criteriaGate()
{
}

void FPVI_PR_GATE_STATE::SetCache(int instance, const int value)
{
  const VI_GATE_STATE gateState(static_cast<VI_GATE_STATE>(value));
  if (VI_GATE_ON != gateState) {
    prevGateOffState.SetCache(instance, value);
  }
  UTL_PROPERTY_ENUM_MUX_PM1D::SetCache(instance, value);
}

bool FPVI_PR_GATE_STATE::Validate(utl_IPinML const &pins, VIGateStateM1D const &value) const
{
  DO_PROFILE(Profiler profiler("FPVI_PR_GATE_STATE::Validate"));

  utl_IREnumM1DIter vItr;
  utl_IPinMLIter pinItr(pins.RBegin());
  bool isValueScalar(SV_SCALAR_S == value.GetDataConfig());
  VI_GATE_STATE scalarGateState(VI_GATE_OFF_LOZ);
  if (!isValueScalar) {
    vItr.Install(pinItr);
    vItr.Install(value);
  }
  else {
    scalarGateState = value.GetScalarValue();
  }

  unsigned statusLbPresent(0);
  if (!UTL_DataSeqManager::getInstance().IsSeqRecording()) {
    statusLbPresent = LbPresentChecker::getInstance().checkLbPresent(pins.GetFilteredTesterBusResource());
  }

  Cosmos::BitMask usedChannel;
  for (; !pinItr.End(); --pinItr) {
    const VI_GATE_STATE& gateState(isValueScalar ? scalarGateState : static_cast<const VI_GATE_STATE>(*vItr));
    const utl_PinSRec& pinSRec(*pinItr);
    const int instance(pinSRec.GetInstance());
    const int channelIndex(instance / NUM_RESOURCES_PER_CHANNEL_FPVI);

    if (!usedChannel[channelIndex]) {
      usedChannel += channelIndex;
      const Core::ResourceItem& rItem(pinSRec.GetTesterBusResourceItem());
      switch (gateState) {
      case VI_GATE_ON: {
        if (!UTL_DataSeqManager::getInstance().IsSeqRecording()) {
          if (statusLbPresent) {
            std::ostringstream stm;
            if (statusLbPresent == STATUS_LB_PRESENT_ERR) {
              stm << "LoadBoard error is detected, changing gate state to non-gate-off-LoZ is forbidden. Please use VI.ReadAlarms to clear the error.";
            }
            else {
              stm << "LoadBoard error is detected and LoadBoard is not docked, changing gate state to non-gate-off-LoZ is forbidden. Please dock the LoadBoard and use VI.ReadAlarms to clear the error.";
            }
            UTL_ReportError(UTL_ERR_INVALID_SETUP,
                            stm.str().c_str(),
                            *prMgr->GetCurrentPins(),
                            NO_SITES,
                            UTL_VOID,
                            __FILE__, __LINE__);
            return false;
          }
        }

        if (!channelGangMgrInst.isMaster(rItem)) {
          UTL_ReportError(UTL_ERR_INVALID_PIN, 
                          "It is not allowed to gate on while the pin is non-master pin, there is at least one non-master pin inside.",
                          *prMgr->GetCurrentPins(), NO_SITES, "State", VIGateStateS(gateState), __FILE__, __LINE__);
          return false;
        }

        const int instPair(getPairedInstance(pinSRec));
        // if this instance is in continuous mode, its paired instance must be:
        //  * in pulse mode;
        //  * or continuous mode with same gang multiplier;
        // or do not allow this channel to gate on
        if (GetCache(instPair) == VI_GATE_ON && prConfigMode->GetCache(instance) == VI_CONFIG_CONTINUOUS && prConfigMode->GetCache(instPair) == VI_CONFIG_CONTINUOUS && channelGangMgrInst.isGanged(rItem)) {
          const Core::ResourceItem& pairedRsrcItem(rsrcMgr->getResourceItem(rItem.getRsrcNum() + (instPair - instance) / NUM_RESOURCES_PER_CHANNEL_FPVI));
          int gangMultiplier(channelGangMgrInst.getGangMultiplier(rItem));
          int pairedGangMultipier(channelGangMgrInst.getGangMultiplier(pairedRsrcItem));
          int stackMultiplier(channelGangMgrInst.getStackMultiplier(rItem));
          int pairedStackMultiplier(channelGangMgrInst.getStackMultiplier(pairedRsrcItem));
          if (channelGangMgrInst.isGanged(pairedRsrcItem) && (gangMultiplier != pairedGangMultipier || stackMultiplier != pairedStackMultiplier)) {
            UTL_ReportError(UTL_ERR_INVALID_CONTEXT,
                            "It is not allowed to gate on while the paired pin is Gated ON with a different ganging configuration in Continuous Mode",
                            pinSRec,
                            "Paired pin", StringS(pairedRsrcItem.getName().c_str()),
                            __FILE__, __LINE__);
            return false;
          }
        }

        if (prHSConnectMode->GetCache(instance) == VI_MODE_VM) {// can't gate on in VM mode, we're supposed to force 0A
          UTL_ReportError(UTL_ERR_INVALID_CONTEXT, 
                          "It is not allowed to gate on in VI_MODE_VM, at least one pin inside is in the VI_MODE_VM.",
                          *prMgr->GetCurrentPins(), NO_SITES, "State", VIGateStateS(gateState), __FILE__, __LINE__);
          return false;
        }
        break;
      }
      case VI_GATE_OFF_HIZ:
        if (!UTL_DataSeqManager::getInstance().IsSeqRecording()) {
          if (statusLbPresent) {
            std::ostringstream stm;
            if (statusLbPresent == STATUS_LB_PRESENT_ERR) {
              stm << "LoadBoard error is detected, changing gate state to non-gate-off-LoZ is forbidden. Please use VI.ReadAlarms to clear the error.";
            }
            else {
              stm << "LoadBoard error is detected and LoadBoard is not docked, changing gate state to non-gate-off-LoZ is forbidden. Please dock the LoadBoard and use VI.ReadAlarms to clear the error.";
            }
            UTL_ReportError(UTL_ERR_INVALID_SETUP,
                            stm.str().c_str(),
                            *pinItr,
                            UTL_VOID,
                            __FILE__, __LINE__);
            return false;
          }
        }
      case VI_GATE_OFF_LOZ:
        if (!channelGangMgrInst.isMaster(rItem)) { UTL_ReportError(UTL_ERR_INVALID_PIN, 
                          "It is not allowed to gate off while the pin is non-master pin, there is at least one non-master pin inside.",
                          *prMgr->GetCurrentPins(), NO_SITES, "State", VIGateStateS(gateState), __FILE__, __LINE__);
          return false;
        }
        break;
      default:
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, 
                        "Gate state is invalid. Valid values are VI_GATE_ON, VI_GATE_OFF_LOZ or VI_GATE_OFF_HIZ.",
                        *prMgr->GetCurrentPins(), NO_SITES, 
                        "State", VIGateStateS(gateState), __FILE__, __LINE__);
        return false;
      }
    }
  }
  return true;
}

void FPVI_PR_GATE_STATE::Write(utl_IPinML const &pins, VIGateStateM1D const &value)
{
  DO_PROFILE(Profiler profiler("FPVI_PR_GATE_STATE::Write"));

  double settlingTime = 0.0;
  UTL_SERIALIZER serializer(pins, criteriaGate);
  UTL_SERIALIZER_PHX_ITER itr(serializer);
          
  serializer.SetInt(CRITERIA_ID_GATE_GATE_STATE, value);
  for (itr.Begin(UTL_SERIALIZER_ITER::ALL_GROUPS, false); !itr.End(); ++itr) {
    setGateState(itr, settlingTime);
  }

  if (settlingTime != 0) {
    delayMgr->QueueSystemDelay(settlingTime);
  }
}

void FPVI_PR_GATE_STATE::setGateState(UTL_SERIALIZER_PHX_ITER &itr, double &settlingTime)
{
  FPVICompensationMap *pCompMap = FPVICompensationMap::getInstance();
  auto updateSettlingTime = [&](const utl_PinSRec& pinSRec) {
    const int instance(pinSRec.GetInstance());
    const Core::ResourceItem& rItem(pinSRec.GetTesterBusResourceItem());
    double vforce = prForceV->GetCache(instance);
    double iMultiplier(channelGangMgrInst.getGangMultiplier(rItem));
    double vMultiplier(channelGangMgrInst.getStackMultiplier(rItem));
    double vrange = getActualRange(vforce, vMultiplier, rangesFV);
    double irange = prMeasureIRange->GetCache(instance);
    double clampImin = prClampIMin->GetCache(instance);
    double clampImax = prClampIMax->GetCache(instance);

    // Trim the clamps if necessary, but save the originals in the cache.
    if (prConfigMode->GetCache(instance) == VI_CONFIG_CONTINUOUS)
      prForceVSetup->trimClampsToRange(clampImax, clampImin, irange, vforce >= 0, iMultiplier);
    else
      prForceVSetup->trimClampsToRange(clampImax, clampImin, irange);
      
    double settlingTimeTemp(pCompMap->getFVSettlingTime(vforce / vMultiplier,
                                                        0, prBandwidthFrequency->GetCache(instance), vrange / vMultiplier,
                                                        irange / iMultiplier));
    if (settlingTime < settlingTimeTemp)
      settlingTime = settlingTimeTemp;
  };

  Core::Register& reg(itr.GetRegister());
  Core::Resource rsrc;
  channelGangMgrInst.expandRsrc(rsrc, itr.GetResource());

  bool isGanged(!channelGangMgrInst.isNotGangedAtAll());
  int gateState(itr.GetNewIntValue(CRITERIA_ID_GATE_GATE_STATE));
  int forceType(itr.GetOldIntValue(CRITERIA_ID_GATE_FORCE_TYPE_CACHE));
  int rippleConnectPath(itr.GetOldIntValue(CRITERIA_ID_RIPPLE_CONNECT_PATH_CACHE));

  switch (gateState) {
  case VI_GATE_ON: {
    if (isGanged) reg.setResource(rsrc); // set the resources for master and slave
    reg.write(GATE_ON, GATE_ON_GATE_ON_WE | (GATE_ON_GATE_ON & (GATE_ON_GATE_ON << GATE_ON_GATE_ON_OFFSET)));
    
    if (rippleConnectPath == VI_RIPPLE_TO_DUT) {
      writeRegisterThroughSegmentIter(reg, rsrc, CH_CSR2_MOD_IN_RLY_WE | (CH_CSR2_MOD_IN_RLY & (CH_CSR2_MOD_IN_RLY_CLOSE << CH_CSR2_MOD_IN_RLY_OFFSET)), CH_CSR2);
    }
    break;
  }
  case VI_GATE_OFF_LOZ:
  case VI_GATE_OFF_HIZ: {
    if (isGanged) reg.setResource(rsrc); // recover the resources back for master and slave
    // The register write for GDAC is removed because the value is always 0x8000 in the cal file. The GDAC write will be done in the module self-reset.
    bool isGateOffLoz(gateState == VI_GATE_OFF_LOZ);
    unsigned gateOffMode(isGateOffLoz ? CH_GATE_OFF_G_OFF_MODE_LOZ : CH_GATE_OFF_G_OFF_MODE_HIZ);
    reg.write(CH_GATE_OFF, CH_GATE_OFF_G_OFF_MODE_WE | (CH_GATE_OFF_G_OFF_MODE & (gateOffMode << CH_GATE_OFF_G_OFF_MODE_OFFSET)));
    reg.write(GATE_ON, GATE_ON_GATE_ON_WE); // gateoff

    if (rippleConnectPath == VI_RIPPLE_TO_DUT) {
      writeRegisterThroughSegmentIter(reg, rsrc, CH_CSR2_MOD_IN_RLY_WE | (CH_CSR2_MOD_IN_RLY & (CH_CSR2_MOD_IN_RLY_RESET << CH_CSR2_MOD_IN_RLY_OFFSET)), CH_CSR2);
    }
    break;
  }
  }

  for (Core::RsrcItemIter rItr(rsrc); !rItr.atEnd(); ++rItr) {
    SetCache(resourceMap.findInstance(rItr->getFirstResourceItem()), gateState);
  }

  if (VI_FORCE_V == forceType) {
    if (itr.GetCurrentMode() == UTL_SERIALIZER_ITER::PARALLEL_GROUPS) {
      const utl_IPinML& iPins(itr.GetIPinML());
      for (utl_IPinMLIter pinItr(iPins.Begin()); !pinItr.End(); ++pinItr) {
        updateSettlingTime(*pinItr);
      }
    }
    else { // Serial group
      updateSettlingTime(itr.GetPinSRec());
    }
  }
}

void FPVI_PR_GATE_STATE::setProperties(FPVI_PR_CONFIG_MODE const *lprConfigMode,
                                       FPVI_PR_CONNECT_MODE const *lprHSConnectMode,
                                       FPVI_PR_FORCE_TYPE *lprForceType,
                                       FPVI_PR_FORCEV_SETUP *lprForceVSetup,
                                       FPVI_PR_FLOAT_MUX_PM1D const *lprForceV,
                                       FPVI_PR_FLOAT_MUX_PM1D const *lprMeasureIRange,
                                       FPVI_PR_CLAMP_MIN const *lprClampIMin,
                                       FPVI_PR_CLAMP_MAX const *lprClampIMax,
                                       FPVI_PR_FORCEI_SETUP *lprForceISetup,
                                       FPVI_PR_BANDWIDTH_FREQUENCY const *lprBandwidthFrequency,
                                       FPVI_PR_FLOAT_MUX_PM1D const *lprGateTime,
                                       FPVI_PR_FLOAT_MUX_PM1D const *lprForceVRange,
                                       FPVI_PR_RIPPLE_CONNECT_PATH *lprRippleConnectPath)
{
  prConfigMode                   = lprConfigMode;
  prHSConnectMode                = lprHSConnectMode;
  prForceType                    = lprForceType;
  prForceVSetup                  = lprForceVSetup;
  prForceV                       = lprForceV;
  prMeasureIRange                = lprMeasureIRange;
  prClampIMin                    = lprClampIMin;
  prClampIMax                    = lprClampIMax;
  prForceISetup                  = lprForceISetup;
  prBandwidthFrequency           = lprBandwidthFrequency;
  prGateTime                     = lprGateTime;
  prForceVRange                  = lprForceVRange;
  prRippleConnectPath            = lprRippleConnectPath;

  criteriaGate.AddInt(CRITERIA_ID_GATE_GATE_STATE, UTL_CRITERION_SCALAR, this);
  criteriaGate.AddInt(CRITERIA_ID_GATE_GATE_STATE_CACHE, UTL_CRITERION_SCALAR, this);
  criteriaGate.AddInt(CRITERIA_ID_GATE_FORCE_TYPE_CACHE, UTL_CRITERION_SCALAR, lprForceType);
  criteriaGate.AddInt(CRITERIA_ID_RIPPLE_CONNECT_PATH_CACHE, UTL_CRITERION_SCALAR, lprRippleConnectPath);
}

void FPVI_PR_GATE_STATE::connectGateOff(const Core::Resource &offRsrc, const Core::Resource &hizRsrc)
{
  DO_PROFILE(Profiler profiler("FPVI_PR_GATE_STATE::connectGateOff"));

  double settlingTime = 0.0;
  FPVICompensationMap *pCompMap = FPVICompensationMap::getInstance();
  auto updateSettlingTime = [&](Core::ResourceItem const &rItem, const int instance) {
    double vforce = prForceV->GetCache(instance);
    double vMultiplier(channelGangMgrInst.getGangMultiplier(rItem));
    double iMultiplier(channelGangMgrInst.getStackMultiplier(rItem));
    double vrange = getActualRange(vforce, vMultiplier, rangesFV);
    double irange = prMeasureIRange->GetCache(instance);
    double clampImin = prClampIMin->GetCache(instance);
    double clampImax = prClampIMax->GetCache(instance);

    // Trim the clamps if necessary, but save the originals in the cache.
    if (prConfigMode->GetCache(instance) == VI_CONFIG_CONTINUOUS)
      prForceVSetup->trimClampsToRange(clampImax, clampImin, irange, vforce >= 0, iMultiplier);
    else
      prForceVSetup->trimClampsToRange(clampImax, clampImin, irange);

    double settlingTimeTemp(pCompMap->getFVSettlingTime(vforce / vMultiplier,
                                                        0, prBandwidthFrequency->GetCache(instance), vrange / vMultiplier,
                                                        irange / iMultiplier));
    if (settlingTime < settlingTimeTemp)
      settlingTime = settlingTimeTemp;
  };

  Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
  Core::Register  &reg(hwc.getRegister());

  std::vector<int> lzInstances;
  std::vector<int> hzInstances;

  // resource set to VI_GATE_OFF_LOZ or VI_GATE_OFF_HIZ
  for (Core::SegmentRsrcIter segItr(offRsrc); !segItr.atEnd(); ++segItr) {
    Core::Resource segRsrc(*segItr);
    Core::Resource lzRsrc;
    Core::Resource hzRsrc;

    for (Core::RsrcItemIter rItr(segRsrc); !rItr.atEnd(); ++rItr) {
      Core::ResourceItem const &rItem(rItr->getFirstResourceItem());
      const int instance(resourceMap.findInstance(rItem));
      int preGateState = prevGateOffState.GetCache(instance);
      int forceType = prForceType->GetCache(instance);

      if (preGateState == VI_GATE_OFF_LOZ) {
        lzRsrc += rItem;
        lzInstances.push_back(instance);
      }
      else if (preGateState == VI_GATE_OFF_HIZ) {
        hzRsrc += rItem;
        hzInstances.push_back(instance);
      }

      if (forceType == VI_FORCE_V) {
        updateSettlingTime(rItem, instance);
      }
    }

    reg.setResource(lzRsrc);
    reg.write(CH_GATE_OFF, CH_GATE_OFF_G_OFF_MODE_WE | (CH_GATE_OFF_G_OFF_MODE & (CH_GATE_OFF_G_OFF_MODE_LOZ << CH_GATE_OFF_G_OFF_MODE_OFFSET)));

    reg.setResource(hzRsrc);
    reg.write(CH_GATE_OFF, CH_GATE_OFF_G_OFF_MODE_WE | (CH_GATE_OFF_G_OFF_MODE & (CH_GATE_OFF_G_OFF_MODE_HIZ << CH_GATE_OFF_G_OFF_MODE_OFFSET)));

    reg.setResource(segRsrc);
    reg.write(GATE_ON, GATE_ON_GATE_ON_WE); // gateoff
  }

  // resource set to VI_GATE_OFF_HIZ because of VI_MODE_VM
  for (Core::SegmentRsrcIter segItr(hizRsrc); !segItr.atEnd(); ++segItr) {
    Core::Resource segRsrc(*segItr);

    reg.setResource(segRsrc);
    reg.write(CH_GATE_OFF, CH_GATE_OFF_G_OFF_MODE_WE | (CH_GATE_OFF_G_OFF_MODE & (CH_GATE_OFF_G_OFF_MODE_HIZ << CH_GATE_OFF_G_OFF_MODE_OFFSET)));
    reg.write(GATE_ON, GATE_ON_GATE_ON_WE); // gateoff

    for (Core::RsrcItemIter rItr(segRsrc); !rItr.atEnd(); ++rItr) {
      Core::ResourceItem const &rItem(rItr->getFirstResourceItem());
      const int instance(resourceMap.findInstance(rItem));
      int preGateState = prevGateOffState.GetCache(instance);
      int forceType = prForceType->GetCache(instance);

      if (VI_GATE_OFF_LOZ == preGateState && VI_FORCE_I == forceType) {
        // TODO force v clamps
      }
      else if (VI_GATE_OFF_HIZ == preGateState && VI_FORCE_V == forceType) {
        // TODO force i clamps
      }

      if (forceType == VI_FORCE_V) {
        updateSettlingTime(rItem, instance);
      }
      connectSetCache(instance, VI_GATE_OFF_HIZ, true);
    }
  }

  for (int instance : lzInstances) {
    SetCache(instance, VI_GATE_OFF_LOZ);
  }

  for (int instance : hzInstances) {
    SetCache(instance, VI_GATE_OFF_HIZ);
  }

  if (settlingTime != 0) {
    delayMgr->QueueSystemDelay(settlingTime);
  }
}

void FPVI_PR_GATE_STATE::connectGateOn(const Core::Resource &onRsrc)
{
  DO_PROFILE(Profiler profiler("FPVI_PR_GATE_STATE::connectGateOn"));

  double settlingTime = 0.0;
  FPVICompensationMap *pCompMap = FPVICompensationMap::getInstance();
  auto updateSettlingTime = [&](Core::ResourceItem const &rItem, const int instance) {
    double vforce = prForceV->GetCache(instance);
    double vMultiplier(channelGangMgrInst.getGangMultiplier(rItem));
    double iMultiplier(channelGangMgrInst.getStackMultiplier(rItem));
    double vrange = getActualRange(vforce, vMultiplier, rangesFV);
    double irange = prMeasureIRange->GetCache(instance);
    double clampImin = prClampIMin->GetCache(instance);
    double clampImax = prClampIMax->GetCache(instance);

    // Trim the clamps if necessary, but save the originals in the cache.
    if (prConfigMode->GetCache(instance) == VI_CONFIG_CONTINUOUS)
      prForceVSetup->trimClampsToRange(clampImax, clampImin, irange, vforce >= 0, iMultiplier);
    else
      prForceVSetup->trimClampsToRange(clampImax, clampImin, irange);

    double settlingTimeTemp(pCompMap->getFVSettlingTime(vforce / vMultiplier,
                                                        0, prBandwidthFrequency->GetCache(instance), vrange / vMultiplier,
                                                        irange / iMultiplier));
    if (settlingTime < settlingTimeTemp)
      settlingTime = settlingTimeTemp;
  };

  Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
  Core::Register  &reg(hwc.getRegister());

  // resource set to VI_GATE_ON
  for (Core::SegmentRsrcIter segItr(onRsrc); !segItr.atEnd(); ++segItr) {
    Core::Resource segRsrc(*segItr);

    reg.setResource(segRsrc); // set the resources for master and slave
    reg.write(GATE_ON, GATE_ON_GATE_ON_WE | (GATE_ON_GATE_ON & (GATE_ON_GATE_ON << GATE_ON_GATE_ON_OFFSET)));

    for (Core::RsrcItemIter rItr(segRsrc); !rItr.atEnd(); ++rItr) {
      Core::ResourceItem const &rItem(rItr->getFirstResourceItem());
      const int instance(resourceMap.findInstance(rItem));
      int preGateState = prevGateOffState.GetCache(instance);
      int forceType = prForceType->GetCache(instance);

      if (VI_GATE_OFF_LOZ == preGateState && VI_FORCE_I == forceType) {
        // TODO force v clamps
      }
      else if (VI_GATE_OFF_HIZ == preGateState && VI_FORCE_V == forceType) {
        // TODO force i clamps
      }

      if (VI_FORCE_V == forceType) {
        updateSettlingTime(rItem, instance);
      }
      SetCache(instance, VI_GATE_ON);
    }
  }

  if (settlingTime != 0) {
    delayMgr->QueueSystemDelay(settlingTime);
  }
}

void FPVI_PR_GATE_STATE::connectSetCache(int instance, const int value, bool isModeVM)
{
  const VI_GATE_STATE gateState(static_cast<VI_GATE_STATE>(value));
  if ((VI_GATE_ON != gateState) && (!isModeVM)) {
    prevGateOffState.SetCache(instance, value);
  }
  UTL_PROPERTY_ENUM_MUX_PM1D::SetCache(instance, value);
}

FPVI_PR_TRIGGER_CONNECT::FPVI_PR_TRIGGER_CONNECT(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION description) :
  UTL_PROPERTY_STRUCT_PINML(propertyId, description),
  prMeasureTriggerStatusStart(nullptr),
  prMeasureTriggerStatusStep(nullptr),
  prMeasureTriggerSyncRefStart(nullptr),
  prMeasureTriggerSyncRefStep(nullptr),
  prMeasureTriggerSyncRefLineStart(nullptr),
  prSourceTriggerStatusStart(nullptr),
  prSourceTriggerStatusStep(nullptr),
  prSourceTriggerStatusGate(nullptr),
  prSourceTriggerSyncRefStart(nullptr),
  prSourceTriggerSyncRefStep(nullptr),
  prSourceTriggerSyncRefGate(nullptr),
  prSourceTriggerSyncRefLineStart(nullptr),
  prSourceTriggerSyncRefLineStep(nullptr),
  prGateMode(nullptr),
  prGateTime(nullptr)
{
}

bool FPVI_PR_TRIGGER_CONNECT::Validate(utl_IPinML const &pins, const UTL_GENERIC_STRUCT &value) const
{
  DO_PROFILE(Profiler profiler("FPVI_PR_TRIGGER_CONNECT::Validate"));

  UTL_VI_TRIGGER_CONNECT_STRUCT const &val(static_cast<UTL_VI_TRIGGER_CONNECT_STRUCT const &>(value));
  VI_TRIGGER_TYPE const type = val.Type;
  switch (val.Task) {
    case UTL_VI_MEASURE_TRIGGER_CONNECT_TASK:
      if (type != VI_TRIGGER_START && type != VI_TRIGGER_STEP) {
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Measure trigger Type is not supported. Supported Measure trigger types are VI_TRIGGER_START and VI_TRIGGER_STEP", *prMgr->GetCurrentPins(), NO_SITES, "Type", val.Type, "SyncRef", val.SyncRef, __FILE__, __LINE__);
        return false;
      }
      break;
    case UTL_VI_MEASURE_TRIGGER_DISCONNECT_TASK:
      if (type != VI_TRIGGER_START && type != VI_TRIGGER_STEP) {
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Measure trigger Type is not supported. Supported Measure trigger types are VI_TRIGGER_START and VI_TRIGGER_STEP", *prMgr->GetCurrentPins(), NO_SITES, "Type", val.Type, __FILE__, __LINE__);
        return false;
      }
      break;
    case UTL_VI_SOURCE_TRIGGER_CONNECT_TASK:
    case UTL_VI_SOURCE_TRIGGER_DISCONNECT_TASK:
      // no validation for source trigger connect/disconnect (supports start/step/gate types)
      break;
    default:
      break;
  }
  return true;
}

void FPVI_PR_TRIGGER_CONNECT::Write(utl_IPinML const &pins, const UTL_GENERIC_STRUCT &value)
{
  DO_PROFILE(Profiler profiler("FPVI_PR_TRIGGER_CONNECT::Write"));

  UTL_VI_TRIGGER_CONNECT_STRUCT const &val(static_cast<UTL_VI_TRIGGER_CONNECT_STRUCT const &>(value));
  VI_TRIGGER_TYPE const type = val.Type;
  StringS const &syncRef(val.SyncRef);
  utl_IPinMLIter pinIter(pins.Begin());
  utl_IRIntM1DIter lineIter(val.SyncRefLine, pinIter);

  // Update the cache depending on msr/src connect/disconnect
  // TODO handle dynamic ganging
  switch (val.Task) {
    case UTL_VI_MEASURE_TRIGGER_CONNECT_TASK: {
      if (type == VI_TRIGGER_START) {
        for (; !pinIter.End(); ++pinIter) {
          int const instance(pinIter->GetInstance());
          prMeasureTriggerStatusStart->SetCache(instance, CONNECT_ON);
          prMeasureTriggerStatusStep->SetCache(instance, CONNECT_OFF);
          prMeasureTriggerSyncRefStart->SetCache(instance, syncRef);
          prMeasureTriggerSyncRefStep->SetCache(instance, emptyString);
          prMeasureTriggerSyncRefLineStart->SetCache(instance, *lineIter);
          prMeasureTriggerSyncRefLineStep->SetCache(instance, disconnectedSyncLine);
        }
      }
      else {
        for (; !pinIter.End(); ++pinIter) {
          int const instance(pinIter->GetInstance());
          prMeasureTriggerStatusStart->SetCache(instance, CONNECT_OFF);
          prMeasureTriggerStatusStep->SetCache(instance, CONNECT_ON);
          prMeasureTriggerSyncRefStart->SetCache(instance, emptyString);
          prMeasureTriggerSyncRefStep->SetCache(instance, syncRef);
          prMeasureTriggerSyncRefLineStart->SetCache(instance, disconnectedSyncLine);
          prMeasureTriggerSyncRefLineStep->SetCache(instance, *lineIter);
        }
      }
      break;
    }
    case UTL_VI_MEASURE_TRIGGER_DISCONNECT_TASK: {
      if (type == VI_TRIGGER_START) {
        for (; !pinIter.End(); ++pinIter) {
          int const instance(pinIter->GetInstance());
          prMeasureTriggerStatusStart->SetCache(instance, CONNECT_OFF);
          prMeasureTriggerSyncRefStart->SetCache(instance, emptyString);
          prMeasureTriggerSyncRefLineStart->SetCache(instance, disconnectedSyncLine);
        }
      }
      else {
        for (; !pinIter.End(); ++pinIter) {
          int const instance(pinIter->GetInstance());
          prMeasureTriggerStatusStep->SetCache(instance, CONNECT_OFF);
          prMeasureTriggerSyncRefStep->SetCache(instance, emptyString);
          prMeasureTriggerSyncRefLineStep->SetCache(instance, disconnectedSyncLine);
        }
      }
      break;
    }
    case UTL_VI_SOURCE_TRIGGER_CONNECT_TASK: {
      if (type == VI_TRIGGER_START) {
        for (; !pinIter.End(); ++pinIter) {
          const int instance(pinIter->GetInstance());

          if (!prSourceTriggerStatusStep->IsRedundant(instance, CONNECT_OFF)) {
            prSourceTriggerStatusStep->SetCache(instance, CONNECT_OFF);
            prSourceTriggerSyncRefStep->SetCache(instance, emptyString);
            prSourceTriggerSyncRefLineStep->SetCache(instance, disconnectedSyncLine);
          }

          if (!prSourceTriggerStatusStart->IsRedundant(instance, CONNECT_ON) || !prSourceTriggerSyncRefStart->IsRedundant(instance, syncRef)) {
            prSourceTriggerStatusStart->SetCache(instance, CONNECT_ON);
            prSourceTriggerSyncRefStart->SetCache(instance, syncRef);
            prSourceTriggerSyncRefLineStart->SetCache(instance, *lineIter);
          }
        }
      }
      else if (type == VI_TRIGGER_STEP) {
        for (; !pinIter.End(); ++pinIter) {
          const int instance(pinIter->GetInstance());

          if (!prSourceTriggerStatusStart->IsRedundant(instance, CONNECT_OFF)) {
            prSourceTriggerStatusStart->SetCache(instance, CONNECT_OFF);
            prSourceTriggerSyncRefStart->SetCache(instance, emptyString);
            prSourceTriggerSyncRefLineStart->SetCache(instance, disconnectedSyncLine);
          }

          if (!prSourceTriggerStatusStep->IsRedundant(instance, CONNECT_ON) || !prSourceTriggerSyncRefStep->IsRedundant(instance, syncRef)) {
            prSourceTriggerStatusStep->SetCache(instance, CONNECT_ON);
            prSourceTriggerSyncRefStep->SetCache(instance, syncRef);
            prSourceTriggerSyncRefLineStep->SetCache(instance, *lineIter);
          }
        }
      }
      else { // type == VI_TRIGGER_GATE
        Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
        Core::Register  &reg(hwc.getRegister());
        Core::ResourceMemory<unsigned> gateTimeMemory;
        Core::ResourceMemory<unsigned> measGateMemory;

        for (; !pinIter.End(); ++pinIter) {
          const int instance(pinIter->GetInstance());

          if (!prSourceTriggerStatusGate->IsRedundant(instance, CONNECT_ON) || !prSourceTriggerSyncRefGate->IsRedundant(instance, syncRef)) {
            const Core::ResourceItem& rsrcItem(pinIter->GetTesterBusResourceItem());
            Core::Resource rsrc;
            channelGangMgrInst.expandRsrc(rsrc, rsrcItem);

            // set hardware to connect source trigger here
            int line(*lineIter);
            unsigned gateTime(prGateTime->GetCache(instance) * FPVI_GATE_FREQ); // 33MHZ per tick, FPVI FS: Gate On time = (register + 1) * clk period
            // There used to be an if check for valid pin and timeCount != 8, timeCount < 0x0080000, but unnecessary with prGateTime GetConstraints ensuring valid GateTime values

            unsigned measGateOnModeVal = MEAS_GATE_GATE_ON_MODE_WE | 
                                         (MEAS_GATE_GATE_ON_MODE & (MEAS_GATE_GATE_ON_MODE_SYNC_TRG << MEAS_GATE_GATE_ON_MODE_OFFSET)) |
                                         MEAS_GATE_SYNC_TRG_SEL_WE |
                                         (MEAS_GATE_SYNC_TRG_SEL & (line << MEAS_GATE_SYNC_TRG_SEL_OFFSET));
            gateTimeMemory.assign(rsrc, GATE_TIME_TIME_WE | (GATE_TIME_TIME & (gateTime << GATE_TIME_TIME_OFFSET)));
            measGateMemory.assign(rsrc, measGateOnModeVal);

            for (Core::RsrcItemIter rItr(rsrc); !rItr.atEnd(); ++rItr) {
              const int inst(resourceMap.findInstance(rItr->getFirstResourceItem()));
              prSourceTriggerStatusGate->SetCache(inst, CONNECT_ON);
              prSourceTriggerSyncRefGate->SetCache(inst, syncRef);
              prSourceTriggerSyncRefLineGate->SetCache(inst, line);
            }
          }
        }

        writeRegisterThroughSegmentIter(reg, gateTimeMemory, GATE_TIME);
        writeRegisterThroughSegmentIter(reg, measGateMemory, MEAS_GATE);
      }
      break;
    }
    case UTL_VI_SOURCE_TRIGGER_DISCONNECT_TASK: {
      if (type == VI_TRIGGER_START) {
        for (; !pinIter.End(); ++pinIter) {
          const int instance(pinIter->GetInstance());
          if (!prSourceTriggerStatusStart->IsRedundant(instance, CONNECT_OFF)) {
            prSourceTriggerStatusStart->SetCache(instance, CONNECT_OFF);
            prSourceTriggerSyncRefStart->SetCache(instance, emptyString);
            prSourceTriggerSyncRefLineStart->SetCache(instance, disconnectedSyncLine);
          }
        }
      }
      else if (type == VI_TRIGGER_STEP) {
        for (; !pinIter.End(); ++pinIter) {
          const int instance(pinIter->GetInstance());
          if (!prSourceTriggerStatusStep->IsRedundant(instance, CONNECT_OFF)) {
            prSourceTriggerStatusStep->SetCache(instance, CONNECT_OFF);
            prSourceTriggerSyncRefStep->SetCache(instance, emptyString);
            prSourceTriggerSyncRefLineStep->SetCache(instance, disconnectedSyncLine);
          }
        }
      }
      else { // type == VI_TRIGGER_GATE
        Core::ResourceMemory<unsigned> measGateMemory;

        for (; !pinIter.End(); ++pinIter) {
          int const instance(pinIter->GetInstance());
          if (!prSourceTriggerStatusGate->IsRedundant(instance, CONNECT_OFF)) {
            const Core::ResourceItem& rsrcItem(pinIter->GetTesterBusResourceItem());
            Core::Resource rsrc;
            channelGangMgrInst.expandRsrc(rsrc, rsrcItem);

            for (Core::RsrcItemIter rItr(rsrc); !rItr.atEnd(); ++rItr) {
              const int inst(resourceMap.findInstance(rItr->getFirstResourceItem()));
              prSourceTriggerStatusGate->SetCache(inst, CONNECT_OFF);
              prSourceTriggerSyncRefGate->SetCache(inst, emptyString);
              prSourceTriggerSyncRefLineGate->SetCache(inst, disconnectedSyncLine);
            }

            measGateMemory.assign(rsrc, MEAS_GATE_GATE_ON_MODE_WE);
          }
        }

        Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
        Core::Register  &reg(hwc.getRegister());
        writeRegisterThroughSegmentIter(reg, measGateMemory, MEAS_GATE);
      }
      break;
    }
    default: // We should never reach here
      break;
  }
}

void FPVI_PR_TRIGGER_CONNECT::setProperties(FPVI_PR_TRIGGER_STATUS *lprMeasureTriggerStatusStart,
                                             FPVI_PR_TRIGGER_STATUS *lprMeasureTriggerStatusStep,
                                             UTL_PROPERTY_STRING_MUX_PM1D *lprMeasureTriggerSyncRefStart,
                                             UTL_PROPERTY_STRING_MUX_PM1D *lprMeasureTriggerSyncRefStep,
                                             UTL_PROPERTY_INT_MUX_PM1D *lprMeasureTriggerSyncRefLineStart,
                                             UTL_PROPERTY_INT_MUX_PM1D *lprMeasureTriggerSyncRefLineStep,
                                             FPVI_PR_TRIGGER_STATUS *lprSourceTriggerStatusStart,
                                             FPVI_PR_TRIGGER_STATUS *lprSourceTriggerStatusStep,
                                             FPVI_PR_TRIGGER_STATUS *lprSourceTriggerStatusGate,
                                             UTL_PROPERTY_STRING_MUX_PM1D *lprSourceTriggerSyncRefStart,
                                             UTL_PROPERTY_STRING_MUX_PM1D *lprSourceTriggerSyncRefStep,
                                             UTL_PROPERTY_STRING_MUX_PM1D *lprSourceTriggerSyncRefGate,
                                             UTL_PROPERTY_INT_MUX_PM1D *lprSourceTriggerSyncRefLineStart,
                                             UTL_PROPERTY_INT_MUX_PM1D *lprSourceTriggerSyncRefLineStep,
                                             UTL_PROPERTY_INT_MUX_PM1D *lprSourceTriggerSyncRefLineGate,
                                             FPVI_PR_GATE_MODE *lprGateMode,
                                             FPVI_PR_FLOAT_MUX_PM1D *lprGateTime)
{
  prMeasureTriggerStatusStart = lprMeasureTriggerStatusStart;
  prMeasureTriggerStatusStep = lprMeasureTriggerStatusStep;
  prMeasureTriggerSyncRefStart = lprMeasureTriggerSyncRefStart;
  prMeasureTriggerSyncRefStep = lprMeasureTriggerSyncRefStep;
  prMeasureTriggerSyncRefLineStart = lprMeasureTriggerSyncRefLineStart;
  prMeasureTriggerSyncRefLineStep = lprMeasureTriggerSyncRefLineStep;
  prSourceTriggerStatusStart = lprSourceTriggerStatusStart;
  prSourceTriggerStatusStep = lprSourceTriggerStatusStep;
  prSourceTriggerStatusGate = lprSourceTriggerStatusGate;
  prSourceTriggerSyncRefStart = lprSourceTriggerSyncRefStart;
  prSourceTriggerSyncRefStep = lprSourceTriggerSyncRefStep;
  prSourceTriggerSyncRefGate = lprSourceTriggerSyncRefGate;
  prSourceTriggerSyncRefLineStart = lprSourceTriggerSyncRefLineStart;
  prSourceTriggerSyncRefLineStep = lprSourceTriggerSyncRefLineStep;
  prSourceTriggerSyncRefLineGate = lprSourceTriggerSyncRefLineGate;
  prGateMode = lprGateMode;
  prGateTime = lprGateTime;
}

FPVI_PR_CONNECT_SETUP::FPVI_PR_CONNECT_SETUP(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION description, int maxResources, unsigned numMuxPath):
  UTL_PROPERTY_STRUCT_PINML(propertyId, description),
  prHSConnectMode(nullptr),
  prLSConnectMode(nullptr),
  prConnectPath(nullptr),
  prGateState(nullptr),
  numMuxPath(numMuxPath)
{
  const unsigned maxChannels(maxResources / numMuxPath);
  aryRelayCache = new uint32_t[maxChannels];
  // memset(aryRelayCache, 0, maxChannels * sizeof(uint32_t));

  const unsigned *ptrEnd = aryRelayCache + maxChannels;
  unsigned *ptrVal = aryRelayCache;
  while (ptrVal != ptrEnd) {
    *ptrVal = 0x400U;
    ++ptrVal;
  }
}

FPVI_PR_CONNECT_SETUP::~FPVI_PR_CONNECT_SETUP()
{
  delete[] aryRelayCache;
}

void FPVI_PR_CONNECT_SETUP::setProperties(FPVI_PR_CONNECT_MODE *lprHSConnectMode,
                                           FPVI_PR_CONNECT_MODE *lprLSConnectMode,
                                           FPVI_PR_CONNECT_PATH *lprConnectPath,
                                           FPVI_PR_GATE_STATE *lprGateState)
{
  prHSConnectMode = lprHSConnectMode;
  prLSConnectMode = lprLSConnectMode;
  prConnectPath = lprConnectPath;
  prGateState = lprGateState;
}

bool FPVI_PR_CONNECT_SETUP::Validate(utl_IPinML const &pins, const UTL_GENERIC_STRUCT& value) const
{
  const UTL_VI_CONNECT_STRUCT& st(static_cast<const UTL_VI_CONNECT_STRUCT&>(value));
  bool ret(true);

  if (!channelGangMgrInst.isAllMasterPins(pins)) {
    UTL_ReportError(UTL_ERR_INVALID_PIN,
                    "It is not allowed to connect while the pin is a slave pin.",
                    *prMgr->GetCurrentPins(), NO_SITES,
                    "Connect path", st.Path,
                    "Connect mode", st.HSMode,
                    __FILE__, __LINE__);
    return false;
  }

  switch (st.Task) {
  case UTL_VI_CONNECT_TASK: {
    if (UTL_DataSeqManager::getInstance().IsSeqRecording()) {
      std::ostringstream msg;
      msg << UTL_BOARD_NAME_FPVI << ": VI.Connect() not supported in bus sequences.\n";
      UTL_ReportError(UTL_ERR_INVALID_PARAMETER, msg.str().c_str());
      return false;
    }
    else {
      unsigned statusLbPresent(LbPresentChecker::getInstance().checkLbPresent(pins.GetFilteredTesterBusResource()));
      if (statusLbPresent) {        
        std::ostringstream stm;
        if (statusLbPresent == STATUS_LB_PRESENT_ERR) {
          stm << "LoadBoard error is detected, changing connect state to non-disconnect is forbidden. Please use VI.ReadAlarms to clear the error.";
        }
        else {
          stm << "LoadBoard error is detected and LoadBoard is not docked, changing connect state to non-disconnect is forbidden. Please dock the LoadBoard and use VI.ReadAlarms to clear the error.";
        }
        UTL_ReportError(UTL_ERR_INVALID_SETUP,
                        stm.str().c_str(),
                        *prMgr->GetCurrentPins(),
                        NO_SITES,
                        UTL_VOID,
                        __FILE__, __LINE__);
        return false;
      }
    }

    return prMgr->ValidateProperty(VI_PR_CONNECT_PATH, pins, st.Path) &&
           prMgr->ValidateProperty(VI_PR_HS_CONNECT_MODE, pins, st.HSMode);
  }
  case UTL_VI_CONNECT_DZ_TASK: {
    ret &= prMgr->ValidateProperty(VI_PR_LS_CONNECT_MODE, pins, st.LSMode);
    break;
  }
  case UTL_VI_DISCONNECT_TASK:
    if (UTL_DataSeqManager::getInstance().IsSeqRecording()) {
      std::ostringstream msg;
      msg << UTL_BOARD_NAME_FPVI << ": VI.Disconnect() not supported in bus sequences.\n";
      UTL_ReportError(UTL_ERR_INVALID_PARAMETER, msg.str().c_str());
      return false;
    }
    // nothing is passed in so there is nothing to validate
    break;
  default:
    ret = false;
  }

  return ret;
}

void FPVI_PR_CONNECT_SETUP::Write(utl_IPinML const &pins, const UTL_GENERIC_STRUCT& value)
{
  DO_PROFILE(Profiler profiler("FPVI_PR_CONNECT_SETUP::Write"));

  // Note that we are not waiting for the FV settling time in addition to the
  // relay settling time here. This is because the settling time for the forced
  // voltage has already been queued if the instrument is gated on or will be at
  // the gate on time. The FV does not need the instrument to be connected in
  // order to settle since the scenario for which we have characterized the
  // settling assumes no load.

  static UTL_PROPERTY_ENUM_PM1D<MATRIX_PATH> *prMtxState(getPrMtxState());
  static UTL_PROPERTY_PINBASE_INDEXER const &mtxIndexer(prMtxState->GetIndexer());
  const UTL_VI_CONNECT_STRUCT& st(static_cast<const UTL_VI_CONNECT_STRUCT&>(value));

  // TODO: review feedback for settling time handling, improve the settling delay similar to status poller but still using queued delayt: after wr reg, reg,getTag(0) to sync with BI FIFO, then or delay to local usdelay object. At end of function, queue the remaining time for the local usdelay. Should do a proof of concept at integration time to see if we get better TTR.
  double settlingTimeus = 0.0;

  utl_IPinMLIter pinIter;

  Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
  Core::Register &reg(hwc.getRegister());

  if (st.Task == UTL_VI_CONNECT_DZ_TASK) { // VI.ConnectDZ(PinML, VIConnectModeM1D)
    DO_PROFILE(Profiler p2("FPVI_PR_CONNECT_SETUP::connectDZ_task"));
    utl_IREnumM1DIter modeIter(st.LSMode, pinIter);

    // by FS doc, low-sense control is pin-pair, ConnectDZ follows lat-one-win rule.
    Cosmos::BitMask usedPair; // skip resource which has same pin pair
    for (pinIter = pins.RBegin(); !pinIter.End(); --pinIter) {
      const utl_PinSRec& pinSRec(*pinIter);
      const int instance = pinSRec.GetInstance();
      const int slot = pinSRec.GetBoardSlot();
      const int pairIndex = slot * FPVI_PAIRED_CHANNEL_INSTANCE_OFFSET + (instance % FPVI_PAIRED_CHANNEL_INSTANCE_OFFSET);

      if (!usedPair[pairIndex]) {
        usedPair += pairIndex;

        VI_CONNECT_MODE mode = static_cast<VI_CONNECT_MODE>(*modeIter);
        if (!prLSConnectMode->IsRedundant(instance, mode)) {
          const int pairedInstance = getPairedInstance(pinSRec);

          // TODO: need confirm, VI.ConnectDZ() no need to close/open relays?
          // relay settings for VI.ConnectDZ():
          //   VI_MODE_LOCAL, close RLY_LOCAL_LS_CH
          //   VI_MODE_REMOTE, open RLY_LOCAL_LS_CH

          // TODO: create a indexer to let paired channels have same value
          // update channel pair relays and caches
          prLSConnectMode->SetCache(instance, mode);
          prLSConnectMode->SetCache(pairedInstance, mode);

          // if there is no hw wr, there is no need for settling time
          // updateConnectSettlingDelay((mode == VI_MODE_LOCAL) ? CONNECT_ON : CONNECT_OFF, settlingTimeus);
        }
      }
    }

    if (settlingTimeus != 0.0) {
      delayMgr->QueueSystemDelay(settlingTimeus * 1.0e-6);
    }

    return;
  }

  union ResourcePair { // to access master/slave resource quickly
    ResourcePair(int master, int slave) : master(master), slave(slave) {}

    int value;
    struct {
      short master;
      short slave;
    };
  };

  struct GateOffOnResource {
    // push affected (currently gate on) resource
    void addGateOffRsrc(const Core::ResourceItem &rsrcItem, bool isModeVM) {
      if (isModeVM) {
        channelGangMgrInst.expandRsrc(hizRsrc, rsrcItem);
      }
      else {
        channelGangMgrInst.expandRsrc(offRsrc, rsrcItem);
        channelGangMgrInst.expandRsrc(onRsrc, rsrcItem);
      }
    }

    Core::Resource offRsrc; // resource which need set to VI_GATE_OFF_LOZ or VI_GATE_OFF_HIZ
    Core::Resource hizRsrc; // resource which need set to VI_GATE_OFF_HIZ due to VI_MODE_VM
    Core::Resource onRsrc;  // resource which need set to VI_GATE_ON
  };

  struct GateOffOnMgr {
    GateOffOnMgr(FPVI_PR_GATE_STATE *prGateState, const GateOffOnResource &gateOffOnRsrc) : 
      prGateState(prGateState), gateOffOnRsrc(gateOffOnRsrc), hasGateOff(false) {
      const Core::Resource &offRsrc(gateOffOnRsrc.offRsrc);
      const Core::Resource &hizRsrc(gateOffOnRsrc.hizRsrc);
      if (offRsrc.any() || hizRsrc.any()) {
        prGateState->connectGateOff(offRsrc, hizRsrc);
        hasGateOff = true;
      }
    }

    ~GateOffOnMgr() {
      if (hasGateOff) {
        prGateState->connectGateOn(gateOffOnRsrc.onRsrc);
      }
    }

    FPVI_PR_GATE_STATE *prGateState;
    const GateOffOnResource &gateOffOnRsrc;
    bool hasGateOff;
  };

  DO_PROFILE(Profiler p1("FPVI_PR_CONNECT_SETUP::Write_vars"));
  // VI Connect / Disconnect task. 
  bool isConnect(st.Task == UTL_VI_CONNECT_TASK);
  std::map<int, int> relayTable; // std::map<mtxInstance, rlyData> relayTable (for the cache)
  std::vector<ResourcePair> mtxResourcePairs;
  GateOffOnResource gateOffOnResource;

  // Handle Matrix control if HW is present.
  Core::SitelessHwResource frcRsrcs; // Accumulation of mtx force Rsrcs (siteless). PinSRec loop handles selected site(s).
  Core::SitelessHwResource snsRsrcs; // and matrix SenseRsrcs
  Core::SitelessHwResource dconRsrcs; // Rsrcs to disconnect (force/sense)
  Core::SitelessHwResource tmpRsrc;

  using MatrixRelayData = Core::SitelessResourceMemory<int>;
  MatrixRelayData mtxRelayData; // Organize data by unique values.

  if (!isConnect) { // disconnect
    DO_PROFILE(Profiler p7("FPVI_PR_CONNECT_SETUP::disconnect_task"));
    // write register to open relay connection
    std::vector<int> instances; // keeps vi instances from pins
    std::vector<int> mtxInstances; // keeps smart matrix instances from pins

    Core::Resource updateRsrc; // resources need update relays
    Core::Resource forceLRsrc; // resources need open RLY_FORCE_L
    std::vector<int> updateInstances;
    std::vector<int> forceLInstances;

    if (!st.InstrToMatrixOnly) {
      // VI.Disconnect(instrToMatrix = false), default case
      DO_PROFILE(Profiler p3("FPVI_PR_CONNECT_SETUP::disc_InstrToMatrixOnly"));

      Cosmos::BitMask progDutPins; // programmed DUT paths to differentiate duplicate paths from matrix re-usage (an error).
      Cosmos::BitMask hiPrimary; // accumulated user defined high primary rsrcItems
      Cosmos::BitMask loPrimary; // accumulated user defined low primary rsrcItems

      // Calculate SmartMatrix program table.
      utl_IREnumM1DIter modeIter(st.HSMode, pinIter);
      Cosmos::BitMask usedChannels;
      for (pinIter = pins.Begin(); !pinIter.End(); ++pinIter) { // need to detect multiple pin assginment
        const utl_PinSRec& pinSRec(*pinIter);
        const Core::ResourceItem &rItm(pinSRec.GetTesterBusResourceItem());
        const int insRelId(rItm.getInstrRelativeId());
        const int mtxInstance(mtxIndexer.GetPinInstance(pinSRec));
        const int mtxHwId(FPVI_MatrixDefines::calcMatrixId(insRelId) + rItm.getInstrInfo().getBaseRsrc());

        // push {master, slaves} entry
        const int mtxMasterRid(FPVI_MatrixDefines::calcChanId(insRelId) + 
                               FPVI_MatrixDefines::MatrixBaseOffs + rItm.getInstrInfo().getBaseRsrc());

        const int instance = pinSRec.GetInstance();
        const int channelIndex(instance / NUM_RESOURCES_PER_CHANNEL_FPVI);

        if (!usedChannels[channelIndex]) {
          usedChannels += channelIndex;

          if (!prConnectPath->IsRedundant(instance, VI_DISCONNECTED)) {
            instances.push_back(instance);
            channelGangMgrInst.expandRsrc(updateRsrc, rItm);
            updateInstances.push_back(instance);

            { // QfviDisconnectM
              const int paired = getPairedInstance(pinSRec);
              if (prConnectPath->GetCache(paired) == VI_DISCONNECTED) {
                forceLRsrc += rItm;
                forceLInstances.push_back(instance);
              }
            }
          }

          VI_GATE_STATE gateState = static_cast<VI_GATE_STATE>(prGateState->GetCache(instance));
          if (gateState == VI_GATE_ON) {
            gateOffOnResource.addGateOffRsrc(rItm, false);
          }
        }

        const int gangFactor = channelGangMgrInst.getMultiplier(rItm); // N resources if ganged by N
        for (int chan(1); chan < gangFactor; ++chan) {
          mtxResourcePairs.push_back(ResourcePair(mtxMasterRid, mtxMasterRid + chan));
        }

        const Core::ResourceItem &mtxRItem(rsrcMgr->getResourceItem(mtxHwId));
        progDutPins += rItm.getRsrcNum();

        // Identify lowPrimary defines to determine tracking Lo's.
        if (FPVI_MatrixDefines::isLoForce(insRelId)) {
          loPrimary += mtxRItem.getRsrcNum();
        }
        else {
          hiPrimary += mtxRItem.getRsrcNum();
        }

        const Core::ResourceItem &snsRItem(rsrcMgr->getResourceItem(mtxHwId + FPVI_MatrixDefines::FSRsrcOffs)); // Get tracking sense resource
        frcRsrcs |= mtxRItem;
        snsRsrcs |= snsRItem;

        mtxInstances.push_back(mtxInstance);
      }

      DO_PROFILE(Profiler p4("FPVI_PR_CONNECT_SETUP::Write_SMTX_tracking_rsrcs"));
      // Determine if tracking LoPrimary Matrix connections are needed.
      hiPrimary -= loPrimary; // Subtract user defined loPrimary to find hiPrimary only selections.
      loPrimary.shift(-FPVI_MatrixDefines::HLRsrcOffs);

      hiPrimary -= loPrimary; // Calculate loSide tracking resources we need to add to setup.
      for (Cosmos::BitMask::iterator bIter(hiPrimary.begin()); !bIter.atEnd(); ++bIter) {
        const Core::ResourceItem &lfRtm(rsrcMgr->getResourceItem(*bIter + FPVI_MatrixDefines::HLRsrcOffs));
        const Core::ResourceItem &lsRtm(rsrcMgr->getResourceItem(*bIter + FPVI_MatrixDefines::HLRsrcOffs + FPVI_MatrixDefines::FSRsrcOffs));

        // Add lowForce / Sense to program tables.
        frcRsrcs |= lfRtm;
        snsRsrcs |= lsRtm;
      }

      DO_PROFILE(Profiler p5("FPVI_PR_CONNECT_SETUP::Write_SMTX_slave_rsrcs"));

      // handle tracking (gang/stacked) slave channels.
      for (const ResourcePair &mtxResourcePair : mtxResourcePairs) {
        // const int mstRid = mtxResourcePair.master;
        const int slvRid = mtxResourcePair.slave;

        const Core::ResourceItem &slvHfRtm(rsrcMgr->getResourceItem(slvRid));
        const Core::ResourceItem &slvHsRtm(rsrcMgr->getResourceItem(slvRid + FPVI_MatrixDefines::FSRsrcOffs));
        const Core::ResourceItem &slvLfRtm(rsrcMgr->getResourceItem(slvRid + FPVI_MatrixDefines::HLRsrcOffs));
        const Core::ResourceItem &slvLsRtm(rsrcMgr->getResourceItem(slvRid + FPVI_MatrixDefines::HLRsrcOffs + FPVI_MatrixDefines::FSRsrcOffs));

        frcRsrcs |= slvHfRtm;
        frcRsrcs |= slvLfRtm;
        snsRsrcs |= slvHsRtm;
        snsRsrcs |= slvLsRtm;
      }
    }
    else {
      DO_PROFILE(Profiler p3("FPVI_PR_CONNECT_SETUP::disc_not_InstrToMatrixOnly"));
      // VI.Disconnect(instrToMatrix = truefalse)
      Cosmos::BitMask usedChannels;
      for (pinIter = pins.RBegin(); !pinIter.End(); --pinIter) {
        const utl_PinSRec& pinSRec(*pinIter);
        const Core::ResourceItem& rsrcItem = pinSRec.GetTesterBusResourceItem();
        const int instance = pinSRec.GetInstance();
        const int channelIndex(instance / NUM_RESOURCES_PER_CHANNEL_FPVI);

        if (!usedChannels[channelIndex]) {
          usedChannels += channelIndex;

          if (!prConnectPath->IsRedundant(instance, VI_DISCONNECTED)) {
            instances.push_back(instance);
            channelGangMgrInst.expandRsrc(updateRsrc, rsrcItem);
            updateInstances.push_back(instance);

            { // QfviDisconnectM
              const int paired = getPairedInstance(pinSRec);
              if (prConnectPath->GetCache(paired) == VI_DISCONNECTED) {
                forceLRsrc += rsrcItem;
                forceLInstances.push_back(instance);
              }
            }

            // Accumulate the settling time:
            updateConnectSettlingDelay(CONNECT_OFF, settlingTimeus);
          }

          VI_GATE_STATE gateState = static_cast<VI_GATE_STATE>(prGateState->GetCache(instance));
          if (gateState == VI_GATE_ON) {
            gateOffOnResource.addGateOffRsrc(rsrcItem, false);
          }
        }
      }
    }

    DO_PROFILE(Profiler p8("FPVI_PR_CONNECT_SETUP::Write_Disconnect"));

    GateOffOnMgr gateOffOnMgr(prGateState, gateOffOnResource); // Gate off to prevent hot switching of VI/SMTX relays

DO_TIME_CONN(Cosmos::CpuTickTime tsBegin; Cosmos::CpuTickTime tsWrSense);
    if (snsRsrcs.any()) {
      DO_PROFILE(Profiler p9("FPVI_PR_CONNECT_SETUP::disc_snsRsrcs"));

      // Open "sense" Matrix paths prior to Disconnecting the instrument and force paths.
      Core::SitelessHwResource nsRsrc;
      for (Core::SegmentRsrcIter segItr(snsRsrcs); !segItr.atEnd(); ++segItr) {
        nsRsrc = *segItr; // Convert to a siteless resource to talk to HW.
        reg.setResource(nsRsrc); // Point to sense resources.
        reg.write(PHX_FPVI::SPIBUS::SMTX::RLY, PHX_FPVI::SPIBUS::SMTX::RLY_DATA_WE); // Disconnect opens entire sense node.

        Core::HwStatus::TagPtr tag(reg.getTag(0));
        tag->append(Core::HwStatus::Event(reg.getStatusItem("MtxBusyDly"), Core::HwStatus::IsClear), FPVI_SMTX_RLY_USTIMEOUT);
        hwc.usDelay() |= tag.get(); // Append HW RelayDelay tag for each SmartMatrix programmed, using a 8ms timeout.
      }
DO_TIME_CONN(tsWrSense.tag());
      // Wait for sense Relays to open before changing instrument setting. 
      hwc.usDelay().wait(); // If No HW changes are needed, this is 0 time.
    }
DO_TIME_CONN(Cosmos::CpuTickTime tsSenseWait;
        hwc.usDelay().wait();
        Cosmos::CpuTickTime tsSenseWaitNone1;
        hwc.usDelay().wait();
        Cosmos::CpuTickTime tsSenseWaitNone2;
        hwc.usDelay().wait();
        Cosmos::CpuTickTime tsSenseWaitNone3);

    if (forceLRsrc.any()) {
      for (Core::SegmentRsrcIter segItr(forceLRsrc); !segItr.atEnd(); ++segItr) {
        Core::Resource segRsrc(*segItr);
        reg.setResource(segRsrc);
        reg.write(RLY, RLY_FL1_WE); // open RLY_FORCE_L
        // setRelayCache(segRsrc, RLY_FL1, 0);
      }

      for (const int instance : forceLInstances) {
        setRelayCache(instance, RLY_FL1, 0);
      }
    }
DO_TIME_CONN(Cosmos::CpuTickTime tsWrForcel);

    if (updateRsrc.any()) {
      for (Core::SegmentRsrcIter segItr(updateRsrc); !segItr.atEnd(); ++segItr) {
        const Core::Resource &segRsrc(*segItr);
        reg.setResource(segRsrc);
        reg.write(RLY, RLY_HFC_WE | // open RLY_FORCE_CAL_H
                       RLY_LLS_WE | RLY_LLS | // close RLY_LOCAL_LS_CH
                       RLY_RHS1_WE | // open RLY_HS_CH
                       RLY_RLS1_WE | // open RLY_LS_CH
                       RLY_FH1_WE); // open RLY_FORCE_H
        reg.write(CH_CSR2, CH_CSR2_HS_RLY_WE | CH_CSR2_HS_RLY); // close local high sense relay
        // setRelayCache(segRsrc, RLY_HFC, 0);
        // setRelayCache(segRsrc, RLY_FH1, 0);

        updateRlyGndCommon(segRsrc);
      }

      for (const int instance : updateInstances) {
        setRelayCache(instance, RLY_HFC, 0);
        setRelayCache(instance, RLY_FH1, 0);
      }
    }
DO_TIME_CONN(Cosmos::CpuTickTime tsWrBi; Cosmos::CpuTickTime tsWrForce);

    if (frcRsrcs.any()) {
      DO_PROFILE(Profiler p10("FPVI_PR_CONNECT_SETUP::Write_Disconnect_SMTX"));

      Core::SitelessHwResource frcRsrc;
      for (Core::SegmentRsrcIter segItr(frcRsrcs); !segItr.atEnd(); ++segItr) {
        frcRsrc = *segItr; // Convert to a siteless resource to talk to HW.
        reg.setResource(frcRsrc); // Point to force resources.

        if (settlingTimeus != 0.0) {
          reg.write(PHX_FPVI::SPIBUS::SMTX::WAIT, ((int)settlingTimeus)); // Post delay into SmartMatrix fifo.
        }

        reg.write(PHX_FPVI::SPIBUS::SMTX::RLY, PHX_FPVI::SPIBUS::SMTX::RLY_DATA_WE); // Open the Matrix Force path.
        Core::HwStatus::TagPtr tag(reg.getTag(0));
        tag->append(Core::HwStatus::Event(reg.getStatusItem("MtxBusyDly"), Core::HwStatus::IsClear), FPVI_SMTX_RLY_USTIMEOUT);
        hwc.usDelay() |= tag.get(); // Append HW RelayDelay tag for each SmartMatrix programmed, using a 8ms timeout.
      }
DO_TIME_CONN(tsWrForce.tag());
      for (const int instance : instances) {
        prConnectPath->SetCache(instance, VI_DISCONNECTED);
        prHSConnectMode->SetCache(instance, VI_MODE_LOCAL);
      }

      for (const int mtxInstance : mtxInstances) {
        prMtxState->SetCache(mtxInstance, 0);
      }

      // for disconnect, update slave resources caches
      for (const ResourcePair &mtxResourcePair : mtxResourcePairs) {
        const Core::ResourceItem &slvHfRtm(rsrcMgr->getResourceItem(mtxResourcePair.slave - FPVI_MatrixDefines::MatrixBaseOffs)); //Use non-matrix resource or findInstance will return -1 
        const int mtxInstance = resourceMap.findInstance(slvHfRtm) / NUM_RESOURCES_PER_CHANNEL_FPVI; //There is only one mtxInstance per channel
        prMtxState->SetCache(mtxInstance, 0);
      }

      settlingTimeus = 0.0; // Matrix/relay fifo handles the delay.
    }
DO_TIME_CONN(Cosmos::CpuTickTime tsCache;
        hwc.usDelay().wait();
        Cosmos::CpuTickTime tsWait;
        hwc.usDelay().wait();
        Cosmos::CpuTickTime tsWaitNone2;
        hwc.usDelay().wait();
        Cosmos::CpuTickTime tsWaitNone3;
        hwc.getCOut()<<"FPVI_PR_CONNECT_SETUP::Write disconnect, ustotal,"<<(tsCache.time(tsBegin)*1e6);
        hwc.getCOut()<<", uswrSnsa,"<<(tsWrSense.time(tsBegin)*1e6)<<", usSnsWait,"<<(tsSenseWait.time(tsWrSense)*1e6)<<", usSnsWaitNone1,"<<(tsSenseWaitNone1.time(tsSenseWait)*1e6)<<", usSnsWaitNone2,"<<(tsSenseWaitNone2.time(tsSenseWaitNone1)*1e6)<<", usSnsWaitNone3,"<<(tsSenseWaitNone3.time(tsSenseWaitNone2)*1e6);
        hwc.getCOut()<<", uswrFrcl,"<<(tsWrForcel.time(tsSenseWaitNone3)*1e6)<<", uswrBi,"<<(tsWrBi.time(tsWrForcel)*1e6);
        hwc.getCOut()<<", uswrFrca,"<<(tsWrForce.time(tsWrBi)*1e6)<<", uscache,"<<(tsCache.time(tsWrForce)*1e6);
        hwc.getCOut()<<", uswait,"<<(tsWait.time(tsCache)*1e6)<<", uswaitNone2,"<<(tsWaitNone2.time(tsWait)*1e6)<<", uswaitNone3,"<<(tsWaitNone3.time(tsWaitNone2)*1e6)<<std::endl);

    // gate-on back if any temporary gate-off channel, performed by GateOffOnMgr destructor
  }
  else { // connect
    DO_PROFILE(Profiler p71("FPVI_PR_CONNECT_SETUP::conn_pre_var"));

    // to remember necessary values to update cache after reg write
    // for connect, keeps instance and according mode (one of VI_MODE_REMOTE, VI_MODE_VM and VI_MODE_LOCAL)
    // for disconnect, keeps instance (disconnect sets mode to VI_MODE_LOCAL)
    struct InstanceMode {
      int instance;
      VI_CONNECT_MODE mode;
    };
    std::vector<InstanceMode> instanceModes;
    instanceModes.reserve(pins.GetNumPins()); // reserve a large enough space to avoid realloc

    Core::Resource fclRsrc;    // for connect, resource to open RLY_FORCE_CAL_L
    Core::Resource localRsrc;  // for connect, VI_MODE_LOCAL resource for relays operation
    Core::Resource vmRsrc;     // for connect, VI_MODE_VM resource for relays operation
    Core::Resource remoteRsrc; // for connect, VI_MODE_REMOTE resource for relays operation
    std::vector<int> fclInstances;
    std::vector<int> localInstances;
    std::vector<int> vmInstances;
    std::vector<int> remoteInstances;

    const bool isScalarMode(SV_SCALAR_S == st.HSMode.GetDataConfig());
    // VI_CONNECT_MODE scalarMode(st.HSMode.GetScalarValue());
    VI_CONNECT_MODE scalarMode((VI_CONNECT_MODE)-1);

    {
      // VI.Disconnect(instrToMatrix = false), default case
      DO_PROFILE(Profiler p3("FPVI_PR_CONNECT_SETUP::InstrToMatrixOnly"));

      Cosmos::BitMask progDutPins; // programmed DUT paths to differentiate duplicate paths from matrix re-usage (an error).
      Cosmos::BitMask hiPrimary; // accumulated user defined high primary rsrcItems
      Cosmos::BitMask loPrimary; // accumulated user defined low primary rsrcItems

      // Calculate SmartMatrix program table.
      utl_IREnumM1DIter modeIter(st.HSMode, pinIter); // If the mode is scalar, the value iterator initialize is not required.
      for (pinIter = pins.Begin(); !pinIter.End(); ++pinIter) { // need to detect multiple pin assginment
        const utl_PinSRec& pinSRec(*pinIter);
        const Core::ResourceItem &rItm(pinSRec.GetTesterBusResourceItem());
        const int insRelId(rItm.getInstrRelativeId());
        const int mtxHwId(FPVI_MatrixDefines::calcMatrixId(insRelId) + rItm.getInstrInfo().getBaseRsrc());

        // push {master, slaves} entry
        const int mtxMasterRid(FPVI_MatrixDefines::calcChanId(insRelId) + 
                               FPVI_MatrixDefines::MatrixBaseOffs + rItm.getInstrInfo().getBaseRsrc());

        const int gangFactor = channelGangMgrInst.getMultiplier(rItm); // N resources if ganged by N
        for (int chan(1); chan < gangFactor; ++chan) {
          mtxResourcePairs.push_back(ResourcePair(mtxMasterRid, mtxMasterRid + chan));
        }

        const Core::ResourceItem &mtxRItem(rsrcMgr->getResourceItem(mtxHwId));
        if (isConnect && frcRsrcs.hasIntersect(mtxRItem) && !progDutPins[rItm.getRsrcNum()]) {
          int aRelId(FPVI_MatrixDefines::calcInstrRelId(mtxHwId - mtxRItem.getInstrInfo().getBaseRsrc(), mtxRelayData.find(mtxRItem).data())); // calculate InsRelId from mtxHwId
          const Core::ResourceItem &aRItem(rsrcMgr->getResourceItem(aRelId + mtxRItem.getInstrInfo().getBaseRsrc())); // get proper rsrcItem from instance
          const utl_PinSRec &assignedPsRec(utl_PinSRec::Lookup(aRItem));

          std::ostringstream detail;
          detail << "Pin," << assignedPsRec.GetPinName() << ", Site," << assignedPsRec.GetSite();
          {
            const char *rsrcName(UTL_RESOURCE_MANAGER::instance()->GetResourceName(assignedPsRec.GetResource()));
            if (rsrcName != 0) detail << ", Resource," << rsrcName;
          }

          UTL_ReportError(UTL_ERR_INVALID_SETUP, "At most one SMTX connection is allowed, multiple SMTX connections are detected.", 
                          pinSRec, StringS(detail.str().c_str()), __FILE__, __LINE__);
          return;
        }

        progDutPins += rItm.getRsrcNum();

        // VI resources handling
        const int instance = pinSRec.GetInstance();
        // VI_CONNECT_MODE mode(isScalarMode ? scalarMode : (VI_CONNECT_MODE)*modeIter);
        VI_CONNECT_MODE mode = [&] () -> VI_CONNECT_MODE {
          if (isScalarMode) {
            if (scalarMode == -1) {
              scalarMode = st.HSMode.GetScalarValue();
            }
            return scalarMode;
          }
          return (VI_CONNECT_MODE)*modeIter;
        } ();

        if (!prHSConnectMode->IsRedundant(instance, mode) ||
            !prConnectPath->IsRedundant(instance, VI_TO_DUT) ) {
          instanceModes.push_back(InstanceMode{instance, mode});

          if (mode == VI_MODE_LOCAL) {
            channelGangMgrInst.expandRsrc(localRsrc, rItm);
            for (int i(0); i < gangFactor; ++i) {
              localInstances.push_back(instance + i * numMuxPath);
            }
          }
          else if (mode == VI_MODE_VM) {
            channelGangMgrInst.expandRsrc(vmRsrc, rItm);
            for (int i(0); i < gangFactor; ++i) {
              vmInstances.push_back(instance + i * numMuxPath);
            }
          }
          else if (mode == VI_MODE_REMOTE) {
            channelGangMgrInst.expandRsrc(remoteRsrc, rItm);
            for (int i(0); i < gangFactor; ++i) {
              remoteInstances.push_back(instance + i * numMuxPath);
            }
          }

          for (int i(0); i < gangFactor; ++i) {
            const int viInstance = instance + i * numMuxPath;
            if (prConnectPath->GetCache(viInstance) == VI_DISCONNECTED) {
              channelGangMgrInst.expandRsrc(fclRsrc, rItm);
              fclInstances.push_back(viInstance);
            }
          }

          VI_GATE_STATE gateState = static_cast<VI_GATE_STATE>(prGateState->GetCache(instance));
          if (gateState == VI_GATE_ON) {
            if (mode == VI_MODE_VM) {
              // for VI_MODE_VM, since we don't have HW VM support, perform connect remote and force zero current
              gateOffOnResource.addGateOffRsrc(rItm, true);
            }
            else {
              gateOffOnResource.addGateOffRsrc(rItm, false);
            }
          }
        }

        // Identify lowPrimary defines to determine tracking Lo's.
        if (FPVI_MatrixDefines::isLoForce(insRelId)) {
          loPrimary += mtxRItem.getRsrcNum();
        }
        else {
          hiPrimary += mtxRItem.getRsrcNum();
        }

        const Core::ResourceItem &snsRItem(rsrcMgr->getResourceItem(mtxHwId + FPVI_MatrixDefines::FSRsrcOffs)); // Get tracking sense resource
        frcRsrcs |= mtxRItem;
        snsRsrcs |= snsRItem;

        {
          if (mode == VI_MODE_LOCAL) dconRsrcs |= snsRItem; // Local mode, sns rsrc is to Open.
          if (mode == VI_MODE_VM)    dconRsrcs |= mtxRItem; // VMeas mode, frc rsrc is to Open.

          tmpRsrc  = mtxRItem; // Accumulate user defined paths / datavalue.
          tmpRsrc |= snsRItem;

          int rlyData(FPVI_MatrixDefines::calcRlyData(insRelId));
          mtxRelayData.assign(tmpRsrc, rlyData);

          int reldat = rlyData << 1;
          if (FPVI_MatrixDefines::isLoForce(insRelId))
            reldat += 1;
          relayTable[mtxIndexer.GetPinInstance(pinSRec)] = reldat;
        }
      }

      DO_PROFILE(Profiler p4("FPVI_PR_CONNECT_SETUP::Write_SMTX_tracking_rsrcs"));
      // Determine if tracking LoPrimary Matrix connections are needed.
      hiPrimary -= loPrimary; // Subtract user defined loPrimary to find hiPrimary only selections.
      loPrimary.shift(-FPVI_MatrixDefines::HLRsrcOffs);

      hiPrimary -= loPrimary; // Calculate loSide tracking resources we need to add to setup.
      for (Cosmos::BitMask::iterator bIter(hiPrimary.begin()); !bIter.atEnd(); ++bIter) {
        const Core::ResourceItem &lfRtm(rsrcMgr->getResourceItem(*bIter + FPVI_MatrixDefines::HLRsrcOffs));
        const Core::ResourceItem &lsRtm(rsrcMgr->getResourceItem(*bIter + FPVI_MatrixDefines::HLRsrcOffs + FPVI_MatrixDefines::FSRsrcOffs));

        // Add lowForce / Sense to program tables.
        frcRsrcs |= lfRtm;
        snsRsrcs |= lsRtm;

        if (isConnect) {
          const Core::ResourceItem &hfRtm(rsrcMgr->getResourceItem(*bIter));
          const Core::ResourceItem &hsRtm(rsrcMgr->getResourceItem(*bIter + FPVI_MatrixDefines::FSRsrcOffs));
          // If HiForce is to disconnect, LoForce needs to disconnect also.
          if (dconRsrcs.hasIntersect(hfRtm)) {
            dconRsrcs |= lfRtm;
          }

          // If HiSense is to disconnect, LoSense needs to disconnect also.
          if (dconRsrcs.hasIntersect(hsRtm)) {
            dconRsrcs |= lsRtm;
          }

          tmpRsrc  = lfRtm; // Accumulate user defined paths / datavalue.
          tmpRsrc |= lsRtm;

          int rlyData(mtxRelayData.find(hfRtm).data());
          mtxRelayData.assign(tmpRsrc, rlyData);

          const int insRelId = lfRtm.getInstrRelativeId();
          int reldat = rlyData << 1;
          if (FPVI_MatrixDefines::isLoForce(insRelId))
            reldat += 1;

          int mtxInstance(FPVI_MatrixDefines::calcChanId(insRelId));
          mtxInstance += (lfRtm.getInstrInfo().getInstanceIndex() * FPVI_MatrixDefines::ChanSize);
          relayTable[mtxInstance] = reldat;
        }
      }

      DO_PROFILE(Profiler p5("FPVI_PR_CONNECT_SETUP::Write_SMTX_slave_rsrcs"));

      // handle tracking (gang/stacked) slave channels.
      for (const ResourcePair &mtxResourcePair : mtxResourcePairs) {
        const int mstRid = mtxResourcePair.master;
        const int slvRid = mtxResourcePair.slave;
        const Core::ResourceItem &slvHfRtm(rsrcMgr->getResourceItem(slvRid));
        const Core::ResourceItem &slvHsRtm(rsrcMgr->getResourceItem(slvRid + FPVI_MatrixDefines::FSRsrcOffs));
        const Core::ResourceItem &slvLfRtm(rsrcMgr->getResourceItem(slvRid + FPVI_MatrixDefines::HLRsrcOffs));
        const Core::ResourceItem &slvLsRtm(rsrcMgr->getResourceItem(slvRid + FPVI_MatrixDefines::HLRsrcOffs + FPVI_MatrixDefines::FSRsrcOffs));

        frcRsrcs |= slvHfRtm;
        frcRsrcs |= slvLfRtm;
        snsRsrcs |= slvHsRtm;
        snsRsrcs |= slvLsRtm;

        const Core::ResourceItem &mstHfRtm(rsrcMgr->getResourceItem(mstRid));
        const Core::ResourceItem &mstHsRtm(rsrcMgr->getResourceItem(mstRid + FPVI_MatrixDefines::FSRsrcOffs));
        const Core::ResourceItem &mstLfRtm(rsrcMgr->getResourceItem(mstRid + FPVI_MatrixDefines::HLRsrcOffs));

        {
          if (dconRsrcs.hasIntersect(mstHfRtm)) { // If master Force is to disconnect
            dconRsrcs |= slvHfRtm; // slv HiForce needs to disconnect also.
            dconRsrcs |= slvLfRtm; // slv LoForce needs to disconnect also.
          }

          if (dconRsrcs.hasIntersect(mstHsRtm)) { // If master Sense is to disconnect
            dconRsrcs |= slvHsRtm; // slave HiSense needs to disconnect also.
            dconRsrcs |= slvLsRtm; // slave LoSense needs to disconnect also.
          }

          // accumulate user defined Hi paths / datavalue, slave Hi track aaster Hi
          tmpRsrc  = slvHfRtm;
          tmpRsrc |= slvHsRtm;
          int mHiData(mtxRelayData.find(mstHfRtm).data());
          mtxRelayData.assign(tmpRsrc, mHiData);

          int insRelId = slvHfRtm.getInstrRelativeId();
          int reldat = mHiData << 1;
          if (FPVI_MatrixDefines::isLoForce(insRelId))
            reldat += 1;

          int mtxInstance(FPVI_MatrixDefines::calcChanId(insRelId));
          mtxInstance += (slvHfRtm.getInstrInfo().getInstanceIndex() * FPVI_MatrixDefines::ChanSize);
          relayTable[mtxInstance] = reldat;

          // accumulate user defined Lo paths / datavalue, slave Lo track aaster Lo
          tmpRsrc  = slvLfRtm;
          tmpRsrc |= slvLsRtm;
          int mLoData(mtxRelayData.find(mstLfRtm).data());
          mtxRelayData.assign(tmpRsrc, mLoData);

          insRelId = slvLfRtm.getInstrRelativeId();
          reldat = mLoData << 1;
          if (FPVI_MatrixDefines::isLoForce(insRelId))
            reldat += 1;

          mtxInstance = FPVI_MatrixDefines::calcChanId(insRelId);
          mtxInstance += (slvLfRtm.getInstrInfo().getInstanceIndex() * FPVI_MatrixDefines::ChanSize);
          relayTable[mtxInstance] = reldat;
        }
      }
    }

    DO_PROFILE(Profiler p11("FPVI_PR_CONNECT_SETUP::conn"));

    GateOffOnMgr gateOffOnMgr(prGateState, gateOffOnResource); // Gate off to prevent hot switching of VI/SMTX relays

    if (!mtxRelayData.empty()) {
      DO_PROFILE(Profiler p13("FPVI_PR_CONNECT_SETUP::conn_open_SMTX_rsrcs"));
DO_TIME_CONN(Cosmos::CpuTickTime tsBegin);
      // Open "other" Matrix paths prior to connecting Instrument to Matrix.
      Core::SitelessHwResource nsRsrc;
      bool needDelayTag(false);

      // Open sense first.
      if (snsRsrcs.any()) {
        DO_PROFILE(Profiler p("FPVI_PR_CONNECT_SETUP::open_snsRsrcs"));
        for (Core::SegmentRsrcIter segItr(snsRsrcs); !segItr.atEnd(); ++segItr) {
          nsRsrc = *segItr; // Convert to a siteless resource to talk to HW.
          needDelayTag = false;
          reg.setResource(nsRsrc); // Point to force resources.

          for (MatrixRelayData::iterator valItr(mtxRelayData.findPerValue(nsRsrc)); !valItr.atEnd(); ++valItr) {
            tmpRsrc  = valItr.getResource();
            tmpRsrc &= dconRsrcs;

            if (tmpRsrc.any()) { // Local mode pin Sense paths to open.
              reg.setResource(tmpRsrc); 
              int openRlys(valItr.data() & 0xFF00); // OpenData = program control with data = 0.

              reg.write(PHX_FPVI::SPIBUS::SMTX::RLY, openRlys); // Open sense relays.
              needDelayTag = true;
            }

            tmpRsrc  = valItr.getResource();
            tmpRsrc -= dconRsrcs;

            if (tmpRsrc.any()) { // Active sense pins, needing other paths open.
              reg.setResource(tmpRsrc); 
              int openOtherRlys(~valItr.data() & 0xFF00); // OpenData = invert of program control with data = 0.

              reg.write(PHX_FPVI::SPIBUS::SMTX::RLY, openOtherRlys); // Open 'Other' sense relays.
              needDelayTag = true;
            }
          }

          if (needDelayTag) {
            reg.write(PHX_FPVI::SPIBUS::SMTX::WAIT, 1); // Trigger wait (HW will determine if needed).

            if (!nsRsrc.hasIntersect(frcRsrcs)) { // If no force pins, need to add the tag.
              Core::HwStatus::TagPtr tag(reg.getTag(0));
              tag->append(Core::HwStatus::Event(reg.getStatusItem("MtxBusyDly"), Core::HwStatus::IsClear), FPVI_SMTX_RLY_USTIMEOUT);
              hwc.usDelay() |= tag.get(); // Append HW RelayDelay tag for each SmartMatrix programmed, using a 8ms timeout.
            }
          }
        }
      }
DO_TIME_CONN(Cosmos::CpuTickTime tsWrSense);
      if (frcRsrcs.any()) {
        DO_PROFILE(Profiler p("FPVI_PR_CONNECT_SETUP::open_frcRsrcs"));
        for (Core::SegmentRsrcIter segItr(frcRsrcs); !segItr.atEnd(); ++segItr) {
          nsRsrc = *segItr; // Convert to a siteless resource to talk to HW.
          needDelayTag = false;

          for (MatrixRelayData::iterator valItr(mtxRelayData.findPerValue(nsRsrc)); !valItr.atEnd(); ++valItr) {
            tmpRsrc  = valItr.getResource();
            tmpRsrc &= dconRsrcs;

            bool VMeaspath = false, ActivePath = false;
            if (tmpRsrc.any()) { // VMeas pins to open Force paths.
              reg.setResource(tmpRsrc); 
              int openRlys(valItr.data() & 0xFF00); // OpenData = program control with data = 0.

              reg.write(PHX_FPVI::SPIBUS::SMTX::RLY, openRlys); // Open sense relays.
              VMeaspath = true;
              needDelayTag = true;
            }

            tmpRsrc  = valItr.getResource();
            tmpRsrc -= dconRsrcs;

            if (tmpRsrc.any()) { // Active force pins, needing other paths open.
              reg.setResource(valItr.getResource()); // Point to all force rsrcs.
              int openOtherRlys(~valItr.data() & 0xFF00); // OpenData = invert of program control with data = 0.

              reg.write(PHX_FPVI::SPIBUS::SMTX::RLY, openOtherRlys); // Open 'Other' force relays.
              ActivePath = true;
              needDelayTag = true;
            }

            for (std::map<int,int>::iterator rlyIter = relayTable.begin(); rlyIter != relayTable.end(); ++rlyIter) {
              int mtxInstance = rlyIter->first;
              int openRlys = rlyIter->second;
              int reldat = (openRlys >> 1) & 0x3F;
              unsigned int pinState = prMtxState->GetCache(mtxInstance);

              if (VMeaspath) {
                openRlys = (reldat << 6) | reldat;
                pinState &= ~openRlys;
              }

              if (ActivePath) {
                openRlys = (reldat << 6) | reldat;
                pinState &= openRlys;
              }

              prMtxState->SetCache(mtxInstance, pinState);
            }
          }

          if (needDelayTag) {
            Core::HwStatus::TagPtr tag(reg.getTag(0));
            tag->append(Core::HwStatus::Event(reg.getStatusItem("MtxBusyDly"), Core::HwStatus::IsClear), FPVI_SMTX_RLY_USTIMEOUT);
            hwc.usDelay() |= tag.get(); // Append HW RelayDelay tag for each SmartMatrix programmed, using a 8ms timeout.
          }
        }
      }
DO_TIME_CONN(Cosmos::CpuTickTime tsWrForce);
      DO_PROFILE(Profiler p14("FPVI_PR_CONNECT_SETUP::conn_snsRsrcs_post_wait"));
      // Wait for SmartMatrix Relays to open before changing instrument setting.
      //DO_TIME(ExecutionTime t("FPVI_PR_CONNECT_SETUP::conn_snsRsrcs_post_wait"));
      hwc.usDelay().wait(); // If No HW changes are needed, this is 0 time.
DO_TIME_CONN(Cosmos::CpuTickTime tsWait;
        hwc.usDelay().wait();
        Cosmos::CpuTickTime tsWaitNone1;
        hwc.usDelay().wait();
        Cosmos::CpuTickTime tsWaitNone2;
        hwc.usDelay().wait();
        Cosmos::CpuTickTime tsWaitNone3;
        hwc.getCOut()<<"FPVI_PR_CONNECT_SETUP::Write connect1, ustotal,"<<(tsWait.time(tsBegin)*1e6)
                     <<", uswrSensea,"<<(tsWrSense.time(tsBegin)*1e6)<<", uswrFrca,"<<(tsWrForce.time(tsWrSense)*1e6)<<", usWait,"<<(tsWait.time(tsWrForce)*1e6)
                     <<", uswaitNone1,"<<(tsWaitNone1.time(tsWait)*1e6)<<", uswaitNone2,"<<(tsWaitNone2.time(tsWaitNone1)*1e6)<<", uswaitNone3,"<<(tsWaitNone3.time(tsWaitNone2)*1e6)<<std::endl);
    }

DO_TIME_CONN(Cosmos::CpuTickTime tsBegin);
    if (fclInstances.size() || instanceModes.size()) {
      DO_PROFILE(Profiler p12("FPVI_PR_CONNECT_SETUP::conn_VI_relays"));

      settlingTimeus = connectRelays(fclRsrc, localRsrc, vmRsrc, remoteRsrc, fclInstances, localInstances, vmInstances, remoteInstances);
      for (const InstanceMode &instanceMode : instanceModes) {
        prHSConnectMode->SetCache(instanceMode.instance, instanceMode.mode);
        prConnectPath->SetCache(instanceMode.instance, VI_TO_DUT);
      }
    }
DO_TIME_CONN(Cosmos::CpuTickTime tsWrBi;
        hwc.getCOut()<<"FPVI_PR_CONNECT_SETUP::Write connect2, uswrBi,"<<(tsWrBi.time(tsBegin)*1e6)<<std::endl);

    if (!mtxRelayData.empty()) { // Has SmartMatrix setup.
      DO_PROFILE(Profiler p("FPVI_PR_CONNECT_SETUP::conn_SMTX_relays"));
DO_TIME_CONN(Cosmos::CpuTickTime tsBegin);
      Core::SitelessHwResource nsRsrc;

      if (settlingTimeus != 0.0) {
        tmpRsrc  = frcRsrcs;
        tmpRsrc |= snsRsrcs;

        if (tmpRsrc.any()) {
          for (Core::SegmentRsrcIter segItr(tmpRsrc); !segItr.atEnd(); ++segItr) {
            nsRsrc = *segItr; // Convert to a siteless resource to talk to HW.
            reg.setResource(nsRsrc.getFirstResourceItem()); // Point to each SmartMatrix FPGA that will be written.

            reg.write(PHX_FPVI::SPIBUS::SMTX::WAIT, ((int)settlingTimeus)); // Post delay into SmartMatrix fifo.
          }
        }
      }

      // Assure force path connection is complete prior to closing sense path.
      tmpRsrc  = frcRsrcs;
      tmpRsrc -= dconRsrcs;
DO_TIME_CONN(Cosmos::CpuTickTime tsSmtxWait);
      if (tmpRsrc.any()) {
        DO_PROFILE(Profiler p("FPVI_PR_CONNECT_SETUP::conn_close_frcRsrcs"));
        for (Core::SegmentRsrcIter segItr(tmpRsrc); !segItr.atEnd(); ++segItr) {
          nsRsrc = *segItr; // Convert to a siteless resource to talk to HW.
          for (MatrixRelayData::iterator valItr(mtxRelayData.findPerValue(nsRsrc)); !valItr.atEnd(); ++valItr) {
            reg.setResource(valItr.getResource()); // Point to force side.
            reg.write(PHX_FPVI::SPIBUS::SMTX::RLY, valItr.data()); // Close the path.

            // ******
            for (std::map<int,int>::iterator rlyIter = relayTable.begin(); rlyIter != relayTable.end(); ++rlyIter) {
              int mtxInstance  = rlyIter->first;
              int closeRlys = rlyIter->second;
              int reldat = (closeRlys >>1) & 0x3f;
              unsigned int pinState = prMtxState->GetCache (mtxInstance);
              closeRlys = (reldat << 6) + reldat;
              pinState |= closeRlys;

              prMtxState->SetCache(mtxInstance,pinState);
            }
          }

          reg.write(PHX_FPVI::SPIBUS::SMTX::WAIT, 1); // Post a fifo wait for force connection settling.
        }
      }
DO_TIME_CONN(Cosmos::CpuTickTime tsWrForce);
      if (snsRsrcs.any()) {
        DO_PROFILE(Profiler p("FPVI_PR_CONNECT_SETUP::conn_close_snsRsrcs"));
        for (Core::SegmentRsrcIter segItr(snsRsrcs); !segItr.atEnd(); ++segItr) {
          nsRsrc  = *segItr; // Convert to a siteless resource to talk to HW.
          tmpRsrc  = nsRsrc; // Subtract disconnect sense resources.
          tmpRsrc -= dconRsrcs;

          if (tmpRsrc.empty()) {
            reg.setResource(nsRsrc); // Assure segment is referenced for tag.
          }
          else { // only program active sense resources.
            for (MatrixRelayData::iterator valItr(mtxRelayData.findPerValue(tmpRsrc)); !valItr.atEnd(); ++valItr) {
              reg.setResource(valItr.getResource()); // Point to sense side.

              reg.write(PHX_FPVI::SPIBUS::SMTX::RLY, valItr.data()); // Close the path.
            }
          }

          // Post a relayWait condition into the HWContext.  This is linked to the UTL_DELAY_MANAGER.
          Core::HwStatus::TagPtr tag(reg.getTag(0));
          tag->append(Core::HwStatus::Event(reg.getStatusItem("MtxBusyDly"), Core::HwStatus::IsClear), FPVI_SMTX_RLY_USTIMEOUT);
          hwc.usDelay() |= tag.get(); // Append HW RelayDelay tag for each SmartMatrix programmed, using a 8ms timeout.
        } // the UTL_DelayManager is linked to the HWContext.usDelay();
      }

      settlingTimeus = 0.0; // Matrix/relay fifo handles the delay.
DO_TIME_CONN(Cosmos::CpuTickTime tsWrSense;
        //Cosmos::AutoLog log;
        //log << "dlam, WaitNone1" << std::endl;
        hwc.usDelay().wait();
        Cosmos::CpuTickTime tsWaitNone1;
        //log << "dlam, WaitNone2" << std::endl;
        hwc.usDelay().wait();
        Cosmos::CpuTickTime tsWaitNone2;
        //log << "dlam, WaitNone3" << std::endl;
        hwc.usDelay().wait();
        Cosmos::CpuTickTime tsWaitNone3;
        //log << "dlam, Yield" << std::endl;
        sched_yield();
        Cosmos::CpuTickTime tsYield;
        //log << "dlam, WaitNone4" << std::endl;
        hwc.usDelay().wait();
        Cosmos::CpuTickTime tsWaitNone4;
        //log << "dlam, "
        hwc.getCOut()<<"FPVI_PR_CONNECT_SETUP::Write connect3, ustotal,"<<(tsWrSense.time(tsBegin)*1e6)
                     <<", ussmtxWait,"<<(tsSmtxWait.time(tsBegin)*1e6)<<", uswrFrc,"<<(tsWrForce.time(tsSmtxWait)*1e6)<<", uswrSensea,"<<(tsWrSense.time(tsWrForce)*1e6)
                     <<", uswaitNone1,"<<(tsWaitNone1.time(tsWrSense)*1e6)<<", uswaitNone2,"<<(tsWaitNone2.time(tsWaitNone1)*1e6)<<", uswaitNone3,"<<(tsWaitNone3.time(tsWaitNone2)*1e6)
                     <<", usYield,"<<(tsYield.time(tsWaitNone3)*1e6)<<", uswaitNone4,"<<(tsWaitNone4.time(tsYield)*1e6)<<std::endl;
        //Cosmos::MicroSecDelay::displayState(hwc.getCOut(), hwc.usDelay())
        );
    }

    // gate-on back if any temporary gate-off channel, performed by GateOffOnMgr destructor
  }

  DO_PROFILE(Profiler p14("FPVI_PR_CONNECT_SETUP::Write_settling"));
  if (settlingTimeus != 0.0)
    delayMgr->QueueSystemDelay(settlingTimeus * 1.0e-6);

  // relayTable.clear();
  //DO_TIME(executionTimeLogTable.debug());
}

double FPVI_PR_CONNECT_SETUP::connectRelays(const Core::Resource &fclRsrc, const Core::Resource &localRsrc, const Core::Resource &vmRsrc, const Core::Resource &remoteRsrc, const std::vector<int> &fclInstances, const std::vector<int> &localInstances, const std::vector<int> &vmInstances, const std::vector<int> &remoteInstances)
{
  DO_PROFILE(Profiler p("FPVI_PR_CONNECT_SETUP::connectRelays"));

  // QfviConnect, QfviConnectM
  Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
  Core::Register  &reg(hwc.getRegister());

  const bool hasFclRsrc(fclRsrc.any());
  const bool hasLocalRsrc(localRsrc.any());
  const bool hasVmRsrc(vmRsrc.any());
  const bool hasRemoteRsrc(remoteRsrc.any());
  const bool waitNeeded(hasFclRsrc);

  if (waitNeeded) {
    for (Core::SegmentRsrcIter segItr(fclRsrc); !segItr.atEnd(); ++segItr) {
      const Core::Resource &segRsrc(*segItr);
      reg.setResource(segRsrc);
      reg.write(RLY, RLY_LFC_WE); // open RLY_FORCE_CAL_L
    }

    for (const int instance : fclInstances) {
      setRelayCache(instance, RLY_LFC, 0);
    }
  }

  if (hasLocalRsrc) {
    DO_PROFILE(Profiler p("FPVI_PR_CONNECT_SETUP::connectRelays_local"));
    {
      for (Core::SegmentRsrcIter segItr(localRsrc); !segItr.atEnd(); ++segItr) {
        const Core::Resource &segRsrc(*segItr);

        reg.setResource(segRsrc);
        reg.write(RLY, RLY_LLS_WE  | RLY_LLS | // close RLY_LOCAL_LS_CH
                       RLY_RHS1_WE | // open RLY_HS_CH
                       RLY_RLS1_WE | // open RLY_LS_CH
                       RLY_FH1_WE  | RLY_FH1 |  // close RLY_FORCE_H
                       RLY_FL1_WE  | RLY_FL1 ); // close RLY_FORCE_L
        reg.write(CH_CSR2, CH_CSR2_HS_RLY_WE | CH_CSR2_HS_RLY); // close local high sense relay
      }
    }

    for (const int instance : localInstances) {
      setRelayCache(instance, RLY_FH1, 1);
      setRelayCache(instance, RLY_FL1, 1);
    }
  }

  if (hasVmRsrc) {
    DO_PROFILE(Profiler p("FPVI_PR_CONNECT_SETUP::connectRelays_vm"));
    {
      for (Core::SegmentRsrcIter segItr(vmRsrc); !segItr.atEnd(); ++segItr) {
        const Core::Resource &segRsrc(*segItr);

        reg.setResource(segRsrc);
        reg.write(CH_CSR2, CH_CSR2_HS_RLY_WE); // open local high sense relay
        reg.write(RLY, RLY_LLS_WE | // open RLY_LOCAL_LS_CH
                       RLY_RHS1_WE | RLY_RHS1 | // close RLY_HS_CH
                       RLY_RLS1_WE | RLY_RLS1 | // close RLY_LS_CH
                       RLY_FH1_WE  | RLY_FH1 |  // close RLY_FORCE_H
                       RLY_FL1_WE  | RLY_FL1 ); // close RLY_FORCE_L
      }
    }
    for (const int instance : vmInstances) {
      setRelayCache(instance, RLY_FH1, 1);
      setRelayCache(instance, RLY_FL1, 1);
    }
  }

  if (hasRemoteRsrc) {
    DO_PROFILE(Profiler p("FPVI_PR_CONNECT_SETUP::connectRelays_remote"));
    {
      for (Core::SegmentRsrcIter segItr(remoteRsrc); !segItr.atEnd(); ++segItr) {
        const Core::Resource &segRsrc(*segItr);

        reg.setResource(segRsrc);

        reg.write(CH_CSR2, CH_CSR2_HS_RLY_WE); // open local high sense relay
        reg.write(RLY, RLY_LLS_WE  | // open RLY_LOCAL_LS_CH
                       RLY_RHS1_WE | RLY_RHS1 | // close RLY_HS_CH
                       RLY_RLS1_WE | RLY_RLS1 | // close RLY_LS_CH
                       RLY_FH1_WE  | RLY_FH1 |  // close RLY_FORCE_H
                       RLY_FL1_WE  | RLY_FL1 ); // close RLY_FORCE_L
      }
    }

    for (const int instance : remoteInstances) {
      setRelayCache(instance, RLY_FH1, 1);
      setRelayCache(instance, RLY_FL1, 1);
    }
  }

  if (waitNeeded) {
    DO_PROFILE(Profiler p("FPVI_PR_CONNECT_SETUP::connectRelays_local_waitNeeded"));
    if (hasLocalRsrc || hasVmRsrc || hasRemoteRsrc) {
      Core::Resource affectedRsrc;
      if (hasLocalRsrc) {
        affectedRsrc += localRsrc;
      }
      if (hasVmRsrc) {
        affectedRsrc += vmRsrc;
      }
      if (hasRemoteRsrc) {
        affectedRsrc += remoteRsrc;
      }

      // TIME.Wait(2.0e-3); // delay 2ms
      delayMgr->Wait(2.0e-3);

      for (Core::SegmentRsrcIter segItr(affectedRsrc); !segItr.atEnd(); ++segItr) {
        const Core::Resource &segRsrc(*segItr);
        updateRlyGndCommon(segRsrc);
      }
      // TIME.Wait(3.0e-3); // delay 3ms
      delayMgr->Wait(3.0e-3);
    }
  }

  DO_PROFILE(Profiler p2("FPVI_PR_CONNECT_SETUP::connectRelays_settling"));
  double settlingTimeus(0.0);
  // Accumulate the settling time:
  updateConnectSettlingDelay(CONNECT_ON, settlingTimeus);

  return settlingTimeus;
}

void FPVI_PR_CONNECT_SETUP::updateRlyGndCommon(const Core::Resource &segRsrc)
{
  Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
  Core::Register  &reg(hwc.getRegister());

  Core::Resource openRsrc; // resources to open ground common
  Core::Resource closeRsrc; // resources to close ground common
  std::vector<int> openInstances;
  std::vector<int> closeInstances;

  for (Core::RsrcItemIter rItr(segRsrc); !rItr.atEnd(); ++rItr) {
    const Core::ResourceItem &rsrcItem(rItr.getFirstResourceItem());
    int instance(resourceMap.findInstance(rsrcItem));
    const uint32_t rly(getRelayCache(instance));

    // channel is connected, open RLY_GC
    if ((rly & RLY_FH1) || (rly & RLY_FL1) || (rly & RLY_HFC) || (rly & RLY_LFC) ) {
      openRsrc += rsrcItem;
      openInstances.push_back(instance);
    }
    else {
      // channel is disconnected,
      //   1. paired channel is connected, open RLY_GC
      //   2. otherwise (paired channel is disconnected), close RLY_GC
      const utl_PinSRec &pinSRec(resourceMap.findPinSRec(rsrcItem));
      const uint32_t pairRly(getRelayCache(getPairedInstance(pinSRec)));

      if ((pairRly & RLY_FH1) || (pairRly & RLY_HFC) ) {
        openRsrc += rsrcItem;
        openInstances.push_back(instance);
      }
      // if RLY_GC is open, close it
      else if (rly & RLY_GC) {
        closeRsrc += rsrcItem;
        closeInstances.push_back(instance);
      }
    }
  }

  if (openRsrc.any()) {
    reg.setResource(openRsrc);
    reg.write(RLY, RLY_GC_WE); // open ground common
    // setRelayCache(openRsrc, RLY_GC, 0);
    for (const int openInstance : openInstances) {
      setRelayCache(openInstance, RLY_GC, 0);
    }
  }

  if (closeRsrc.any()) {
    reg.setResource(closeRsrc);
    reg.write(RLY, RLY_GC_WE | RLY_GC); // close ground common
    // setRelayCache(closeRsrc, RLY_GC, 1);
    for (const int closeInstance : closeInstances) {
      setRelayCache(closeInstance, RLY_GC, 1);
    }
  }
}

void FPVI_PR_CONNECT_SETUP::setRelayCache(const Core::Resource &rsrc, uint32_t mask, uint32_t val)
{
  DO_PROFILE(Profiler p2("FPVI_PR_CONNECT_SETUP::setRelayCache_rsrcs"));
  for (Core::RsrcItemIter rItr(rsrc); !rItr.atEnd(); ++rItr) {
    const Core::ResourceItem& rsrcItem(rItr.getFirstResourceItem());
    const int instance = resourceMap.findInstance(rsrcItem);

    setRelayCache(instance, mask, val);
  }
}

void FPVI_PR_CONNECT_SETUP::setRelayCache(int instance, uint32_t mask, uint32_t val)
{
  DO_PROFILE(Profiler p2("FPVI_PR_CONNECT_SETUP::setRelayCache_instance"));

  auto getPairedValue = [this] (int instance) -> uint32_t& {
    static constexpr int instPairOffset = NUM_RESOURCES_PER_BOARD_FPVI_VI / 2;
    const int instRelOffset = instance % NUM_RESOURCES_PER_BOARD_FPVI_VI;
    const int instPair = (instRelOffset > instPairOffset) ? (instance - instPairOffset) : (instance + instPairOffset);
    return aryRelayCache[instPair / numMuxPath];
  };

  uint32_t &regVal(aryRelayCache[instance / numMuxPath]);
  switch (mask) {
    case RLY_FH1 : regVal = (regVal & ~RLY_FH1) + ((val << RLY_FH1_OFFSET) & RLY_FH1); break;
    case RLY_FL1 : {
      uint32_t &paired(getPairedValue(instance));
      regVal = (regVal & ~RLY_FL1) + ((val << RLY_FL1_OFFSET) & RLY_FL1);
      paired = (paired & ~RLY_FL1) + ((val << RLY_FL1_OFFSET) & RLY_FL1);
      break;
    }
    case RLY_HFC : regVal = (regVal & ~RLY_HFC) + ((val << RLY_HFC_OFFSET) & RLY_HFC); break;
    case RLY_LFC : {
      uint32_t &paired(getPairedValue(instance));
      regVal = (regVal & ~RLY_LFC) + ((val << RLY_LFC_OFFSET) & RLY_LFC);
      paired = (paired & ~RLY_LFC) + ((val << RLY_LFC_OFFSET) & RLY_LFC);
      break;
    }
    case RLY_GC : {
      uint32_t &paired(getPairedValue(instance));
      regVal = (regVal & ~RLY_GC ) + ((val << RLY_GC_OFFSET ) & RLY_GC );
      paired = (paired & ~RLY_GC ) + ((val << RLY_GC_OFFSET ) & RLY_GC );
      break;
    }
    default: break;
  }
}

void FPVI_PR_CONNECT_SETUP::updateConnectSettlingDelay(CONNECT_STATE state, double &settlingTime)
{
  const double relaySettlingTimeUs = (state == CONNECT_ON) ? 500.0 : 200.0;
  if (relaySettlingTimeUs > settlingTime)
    settlingTime = relaySettlingTimeUs;
}

void FPVI_PR_CLAMP_MIN::GetConstraints(const utl_IPinML& pins, FloatM1D& min, FloatM1D& max) const
{
  utl_IPinMLIter pinItr(pins.Begin());
  utl_IRWFloatM1DIter minItr(min, pinItr);
  for (; !pinItr.End() ; ++pinItr) {
    *minItr = -prConfig->GetCache((*pinItr).GetInstance());
  }
  max = 0;
}

void FPVI_PR_CLAMP_MAX::GetConstraints(const utl_IPinML& pins, FloatM1D& min, FloatM1D& max) const
{
  utl_IPinMLIter pinItr(pins.Begin());
  utl_IRWFloatM1DIter maxItr(max, pinItr);
  for (; !pinItr.End() ; ++pinItr) {
    *maxItr = prConfig->GetCache((*pinItr).GetInstance());
  }
  min = 0.0;
}

// Corresponding to StiQfvi::SetIClamps 
void FPVI_PR_FORCEV_SETUP::clampISetup(const Core::Resource &rsrc, double clampMax, double clampMin, const double chanForceV, double range, const VI_CONFIG_MODE configMode, Core::Register &reg)
{
  if (configMode == VI_CONFIG_CONTINUOUS){
    if (chanForceV > 0.1) {
      clampMin = (clampMin < FPVI_CURRENT_CONTINUOUS_MODE_MIN) ? FPVI_CURRENT_CONTINUOUS_MODE_MIN : clampMin;
    }
    else {
      clampMin = (clampMin < -FPVI_CURRENT_CONTINUOUS_MODE_MAX) ? -FPVI_CURRENT_CONTINUOUS_MODE_MAX : clampMin;
    }

    if (chanForceV < -0.1) {
      clampMax = (clampMax > -FPVI_CURRENT_CONTINUOUS_MODE_MIN) ? -FPVI_CURRENT_CONTINUOUS_MODE_MIN : clampMax;
    }
    else {
      clampMax = (clampMax > FPVI_CURRENT_CONTINUOUS_MODE_MAX) ? FPVI_CURRENT_CONTINUOUS_MODE_MAX : clampMax;
    }
  }
  
  RangeCalInfo const &rangeCI(getHwRange(range, rangesCI));
DO_TIME_CI(Cosmos::CpuTickTime tsBegin);
  reg.setResource(rsrc);
DO_TIME_CI(Cosmos::CpuTickTime tsSetRsrc);
  reg.write(CH_CDAC,              d2uCDAC(-clampMin, rangeCI));
DO_TIME_CI(Cosmos::CpuTickTime tsCmin);
  reg.write(CH_CDAC, CH_CDAC_R1 | d2uCDAC( clampMax, rangeCI));
DO_TIME_CI(Cosmos::CpuTickTime tsCmax);
  reg.write(CH_FMODE, CH_FMODE_LD | rangeCI.uval);
DO_TIME_CI(Cosmos::CpuTickTime tsFmode;
           std::cout<<"FPVI_PR_FORCEV_SETUP::clampISetup, rsrc,"<<rsrc<<", ustotal,"<<(tsFmode.time(tsBegin)*1e6)
                    <<", ussetRsrc,"<<(tsSetRsrc.time(tsBegin)*1e6)<<", uswrCmin,"<<(tsCmin.time(tsSetRsrc)*1e6)<<", usWrCmax,"<<(tsCmax.time(tsCmin)*1e6)<<", uswrFmode,"<<(tsFmode.time(tsCmax)*1e6)<<std::endl);

#ifdef FPVI_DEBUG
   std::cout << "Write I Clamp Values{ positive clamp (CH_CDAC, CH_CDAC_R1): " << std::hex << d2uCDAC( clampMax, rangeCI) 
             << " negative clamp (CH_CDAC, CH_CDAC_R0): " << d2uCDAC(-clampMin, rangeCI) 
             << "\nload Dac and range (CH_FMODE_LD): " << (CH_FMODE_LD | rangeCI.uval)
             << "}" << std::dec << std::endl;
#endif
}

// TODO: see if it could intergrate with FPVI_PR_FORCEV_SETUP::clampISetup
void ClampIHelper::getClampRegValues(const Core::Resource &rsrc, double clampMax, double clampMin, const double range, const VI_CONFIG_MODE configMode, const double force){
  #ifdef FPVI_DEBUG
    std::cout << "clampMax: " << clampMax << " clampMin: " << clampMin << " range: " << range << std::endl;
  #endif
  if (configMode == VI_CONFIG_CONTINUOUS){
    if (force > 0.1) {
      clampMin = (clampMin < FPVI_CURRENT_CONTINUOUS_MODE_MIN) ? FPVI_CURRENT_CONTINUOUS_MODE_MIN : clampMin;
    }
    else {
      clampMin = (clampMin < -FPVI_CURRENT_CONTINUOUS_MODE_MAX) ? -FPVI_CURRENT_CONTINUOUS_MODE_MAX : clampMin;
    }

    if (force < -0.1) {
      clampMax = (clampMax > -FPVI_CURRENT_CONTINUOUS_MODE_MIN) ? -FPVI_CURRENT_CONTINUOUS_MODE_MIN : clampMax;
    }
    else {
      clampMax = (clampMax > FPVI_CURRENT_CONTINUOUS_MODE_MAX) ? FPVI_CURRENT_CONTINUOUS_MODE_MAX : clampMax;
    }
  }

  RangeCalInfo const &rangeCI(getHwRange(range, rangesCI));
  clampRegR0Values.assign(rsrc,              d2uCDAC(-clampMin, rangeCI));
  clampRegR1Values.assign(rsrc, CH_CDAC_R1 | d2uCDAC( clampMax, rangeCI));
  forceRegValues.assign(rsrc, CH_FMODE_LD | rangeCI.uval);
#ifdef FPVI_DEBUG
  std::cout << "Write I Clamp Values{ positive clamp (CH_CDAC, CH_CDAC_R1): " << std::hex << d2uCDAC( clampMax, rangeCI) 
            << " negative clamp (CH_CDAC, CH_CDAC_R0): " << d2uCDAC(-clampMin, rangeCI) 
            << "\nload Dac and range (CH_FMODE_LD): " << (CH_FMODE_LD | rangeCI.uval)
            << "}" << std::dec << std::endl;
#endif
}

// Corresponding to StiQfvi::SetIClamps 
void ClampIHelper::getClampRegValuesForGanged(const utl_PinSRec &pinRsrc, const double clampMax, const double clampMin, const double range, const VI_CONFIG_MODE configMode){
  const int instance(pinRsrc.GetInstance());
  const Core::ResourceItem &rsrcItem(pinRsrc.GetTesterBusResourceItem());
  Core::Resource rsrc;
  channelGangMgrInst.expandRsrc(rsrc, rsrcItem);

  const int multiplier(channelGangMgrInst.getMultiplier(rsrcItem));
  const int gangMultiplier(channelGangMgrInst.getGangMultiplier(rsrcItem));

  const double chanClampRange(range / gangMultiplier);
  const double chanClampHi(clampMax / gangMultiplier);
  const double chanClampLo(clampMin / gangMultiplier);

  const CHANNEL_MODE masterChannelMode(prChannelMode->GetCache(instance));
  
  const int rsrcNum(rsrcItem.getRsrcNum());
  //set the non-master pins to be the same as the master pin
  for(int i(0), inst = instance; i < multiplier; ++i, inst+=NUM_RESOURCES_PER_CHANNEL_FPVI) {
    // We shouldn't touch Iclamps of the slave channels in FI mode for voltage stacking
    const CHANNEL_MODE channelMode(prChannelMode->GetCache(inst));
    if (masterChannelMode == CURRENT_MODE && channelMode == VOLTAGE_MODE)
      rsrc -= rsrcMgr->getResourceItem(rsrcNum + i);
  }
  getClampRegValues(rsrc, chanClampHi, chanClampLo, chanClampRange, configMode, prChannelForceV->GetCache(instance));
}

void ClampIHelper::writeClampRegValues(Core::Register &reg){
  //Negitive Clamps(R0) need to be writen before the positive Clamps(R1)
DO_TIME_CI(Cosmos::CpuTickTime tsBegin);
  if (!clampRegR0Values.empty())
    writeRegisterThroughSegmentIter(reg, clampRegR0Values, CH_CDAC);
DO_TIME_CI(Cosmos::CpuTickTime tsCmin);
  if (!clampRegR1Values.empty())
    writeRegisterThroughSegmentIter(reg, clampRegR1Values, CH_CDAC);
DO_TIME_CI(Cosmos::CpuTickTime tsCmax);
  if (!forceRegValues.empty())
    writeRegisterThroughSegmentIter(reg, forceRegValues, CH_FMODE);
DO_TIME_CI(Cosmos::CpuTickTime tsFmode;
           std::cout<<"ClampIHelper::writeClampRegValues,,,,,,,,,,,,, ustotal,"<<(tsFmode.time(tsBegin)*1e6)
                    <<", uswrSegCmin,"<<(tsCmin.time(tsBegin)*1e6)<<", usWrSegCmax,"<<(tsCmax.time(tsCmin)*1e6)<<", uswrSegFmode,"<<(tsFmode.time(tsCmax)*1e6)<<std::endl);
}

class TransientDetectHandler
{
public:
  TransientDetectHandler(FPVI_PR_TRANSIENTDETECT_SETUP *prTransientDetectSetup, Core::Register &reg, Core::ResourceItem const &rItem, int const instance, CHANNEL_MODE const channelVIType);
  ~TransientDetectHandler();

private:
  FPVI_PR_TRANSIENTDETECT_SETUP *prTransientDetectSetup;
  Core::Register &reg;
  Core::ResourceItem const &rItem;
  Core::SitelessHwResource rsrc;
  int const instance;
  VI_TRANSIENT_STATUS const transientDetectMode;
};

// ctor only disables TD if needed. rItem must be a master resource or make cache out of sync with hw
TransientDetectHandler::TransientDetectHandler(FPVI_PR_TRANSIENTDETECT_SETUP *prTransientDetectSetup, Core::Register &reg, Core::ResourceItem const &rItem, int const instance, CHANNEL_MODE const channelVIType) :
  prTransientDetectSetup(prTransientDetectSetup),
  reg(reg),
  rItem(rItem),
  rsrc(),
  instance(instance),
  transientDetectMode(prTransientDetectSetup->prTransientDetectMode->GetCache(instance))
{
  // old range compared to new range check done as isRedundant in FPVI_PR_FORCEI/V_SETUP::Write
  if (channelVIType == CURRENT_MODE && prTransientDetectSetup->prTransientDetectEnable->GetCache(instance) && (transientDetectMode != VI_TRANSIENT_TRIP_NONE)) {
    rsrc |= rItem;
    reg.setResource(rsrc);
    prTransientDetectSetup->disableTransientDetectILimits(reg);
    // Warning: caches are now out of sync with hw
  }
}

// dtor re-enables transient detect with the lastest meas I range (could be different from ctor)
// Warning: this is NOT a restore but a re-enable to latest transient detect context
TransientDetectHandler::~TransientDetectHandler()
{
  if (rsrc.any()) {
    const Core::ResourceItem &rItem(rsrc.getFirstResourceItem()); // ok because rsrc contains only 1 rsrc
    int const gangMultiplier(channelGangMgrInst.getGangMultiplier(rItem));
    reg.setResource(rsrc);
    prTransientDetectSetup->enableTransientDetectILimits(reg,
                                                         prTransientDetectSetup->prTransientDetectHiLim->GetCache(instance) / gangMultiplier, // cached limits are ganged, convert back to unganged
                                                         prTransientDetectSetup->prTransientDetectLoLim->GetCache(instance) / gangMultiplier,
                                                         getHwRange((prTransientDetectSetup->prMeasureIRange->GetCache(instance) / gangMultiplier), rangesTDI),
                                                         transientDetectMode, rItem.getSlotId(), rItem.getInstrRelativeId());
  }
}

FPVI_PR_FORCEV_SETUP::FPVI_PR_FORCEV_SETUP(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION description) :
  UTL_PROPERTY_STRUCT_PINML(propertyId, description),
  prForceV(nullptr),
  prForceVRange(nullptr),
  prForceType(nullptr),
  prMeasureIRange(nullptr),
  prClampIMin(nullptr),
  prClampIMax(nullptr),
  prGateState(nullptr),
  prConfigMode(nullptr),
  prConfigI(nullptr),
  prBandwidthFrequency(nullptr),
  prRailsAutoEnabled(nullptr),
  prVrailMin(nullptr),
  prVrailMax(nullptr),
  prRailsMode(nullptr),
  prRailsVSetup(nullptr),
  prAmmeterCompensation(nullptr),
  prChannelMode(nullptr),
  prChannelForceV(nullptr),
  prPerChannelClampIMax(nullptr),
  prPerChannelClampIMin(nullptr),
  prPerChannelIRange(nullptr)
{
}

// The user has direct access to the range and clamp constraints and in both cases it will be fine to do the tighter checks in the setup property.
// checks for the range and the clamps should be silent if overranged.
bool FPVI_PR_FORCEV_SETUP::Validate(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value) const {
  DO_PROFILE(Profiler profiler("FPVI_PR_FORCEV_SETUP::Validate"));
  const UTL_VI_FORCEV_SETUP_STRUCT& val(static_cast<const UTL_VI_FORCEV_SETUP_STRUCT&>(value));
  bool ret(true);

  if (!UTL_DataSeqManager::getInstance().IsSeqRecording()) {
    unsigned statusLbPresent(LbPresentChecker::getInstance().checkLbPresent(pins.GetFilteredTesterBusResource()));
    if (statusLbPresent) {
      std::ostringstream stm;
      if (statusLbPresent == STATUS_LB_PRESENT_ERR) {
        stm << "LoadBoard error is detected, changing force/clamps is forbidden. Please use VI.ReadAlarms to clear the error.";
      }
      else {
        stm << "LoadBoard error is detected and LoadBoard is not docked, changing force/clamps is forbidden. Please dock the LoadBoard and use VI.ReadAlarms to clear the error.";
      }
      UTL_ReportError(UTL_ERR_INVALID_SETUP,
                      stm.str().c_str(),
                      *prMgr->GetCurrentPins(),
                      NO_SITES,
                      UTL_VOID,
                      __FILE__, __LINE__);
      return false;
    }
  }

  switch (val.Task){
    case UTL_VI_FORCEV_TASK:
    {
      if (!prForceV->Validate(pins, val.Vforce))
        return false;

      utl_IPinMLIter piter;
      utl_IRFloatM1DIter fviter(val.Vforce, piter);
      const bool isSeqRecording(UTL_DataSeqManager::getInstance().IsSeqRecording());
      for (piter = pins.Begin(); !piter.End(); ++piter) {
        const int instance = piter->GetInstance();
        const double bandwidth = prBandwidthFrequency->GetCache(instance);

        if (bandwidth > FPVI_BANDWIDTHV_MAX) {
          UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
                          "Please at first set correct Bandwidth frequency value.",
                          *piter,
                          "Value", FloatS(bandwidth),
                          "Max Frequency for ForceV", FloatS(FPVI_BANDWIDTHV_MAX),
                          __FILE__, __LINE__);
          return false;
        }

        const double forceV = *fviter;
        const bool continuous(prConfigMode->GetCache(instance) == VI_CONFIG_CONTINUOUS);
        if (continuous && isSeqRecording) {
          UTL_ReportError (UTL_ERR_INVALID_PIN,
                           "Can't use voltage supply mode when running in sequences.",
                          *prMgr->GetCurrentPins(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
          ret = false;
        }

        const bool railAuto(prRailsAutoEnabled->GetCache(instance));
        if (railAuto && isSeqRecording) {
          UTL_ReportError (UTL_ERR_INVALID_PIN,
                           "Automatic rail voltage setting is not supported when running in sequences. User must explicitly set the rail voltages using VI.SetRailsV (Pins, Vmax, Vmin, RailsMode);, before running the sequence.",
                          *prMgr->GetCurrentPins(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
          ret = false;
        }

        if (!railAuto) {
          const double railMin = prVrailMin->GetCache(instance);
          const double railMax = prVrailMax->GetCache(instance);

          if (forceV < railMin || forceV > railMax) {
            UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
              "Force voltage out of rails range.",
              *piter,
              "Value", FloatS(forceV),
              "Minimum rail", FloatS(railMin),
              "Maximum rail", FloatS(railMax),
              __FILE__, __LINE__);
            return false;
          }

          if (continuous) {
            UTL_ReportError(UTL_ERR_INVALID_SETUP,
              "CONTINUOUS mode only operates with the power rails in the AUTOMATIC mode",
              NO_SITES, UTL_VOID, __FILE__, __LINE__);
            return false;
          }
        }

        // if this instance is in continuous mode, its Paired instance must be:
        //   * in pulse mode;
        //   * or continuous mode using the same pgid/multiplier;
        // or do not allow this channel to either change or gate on
        const int instPair(getPairedInstance(*piter));
        const Core::ResourceItem& rItem(piter->GetTesterBusResourceItem());
        if (continuous && prConfigMode->GetCache(instPair) == VI_CONFIG_CONTINUOUS && channelGangMgrInst.isGanged(rItem) && prGateState->GetCache(instPair) == VI_GATE_ON) {
          // check if the paired channel has the same ganged config in continuous mode
          const Core::ResourceItem& pairedRsrcItem(rsrcMgr->getResourceItem(rItem.getRsrcNum() + (instPair - instance) / NUM_RESOURCES_PER_CHANNEL_FPVI));
          if (!channelGangMgrInst.isSameConfig(rItem, pairedRsrcItem)) {
            UTL_ReportError(UTL_ERR_INVALID_CONTEXT,
                            "It is not allowed to force while the paired pin is Gated ON with a different ganging configuration in Continuous Mode",
                            *piter,
                            "Paired pin", StringS(pairedRsrcItem.getName().c_str()),
                            __FILE__, __LINE__);
            return false;
          }
        }
      }
      break;
    }

    case UTL_VI_FORCEV_WITH_RANGE_TASK:
    {
      // Call this to check against the pin type constraints:  
      if (!prForceVRange->Validate(pins, val.Vrange))
        return false;
  
      if (!prForceV->Validate(pins, val.Vforce))
        return false;

      // Check the force value againval the range:
      utl_IPinMLIter piter;
      utl_IRFloatM1DIter fvIter(val.Vforce, piter);
      utl_IRFloatM1DIter frIter(val.Vrange, piter);
      const bool isSeqRecording(UTL_DataSeqManager::getInstance().IsSeqRecording());
      for (piter = pins.Begin(); !piter.End(); ++piter) {
        const int instance = piter->GetInstance();

        const double bandwidth = prBandwidthFrequency->GetCache(instance);

        if(bandwidth > FPVI_BANDWIDTHV_MAX) {
          UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
                          "Please at first set correct Bandwidth frequency value.",
                          *piter,
                          "Value", FloatS(bandwidth),
                          "Max Frequency for ForceV", FloatS(FPVI_BANDWIDTHV_MAX),
                          __FILE__, __LINE__);
          return false;
        }

        const double forceV = *fvIter;
        const bool continuous(prConfigMode->GetCache(instance) == VI_CONFIG_CONTINUOUS);
        if (continuous && isSeqRecording) {
          UTL_ReportError (UTL_ERR_INVALID_PIN,
                           "Can't use voltage supply mode when running in sequences.",
                          *prMgr->GetCurrentPins(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
          ret = false;
        }

        const bool railAuto(prRailsAutoEnabled->GetCache(instance));
        if (railAuto && isSeqRecording) {
          UTL_ReportError (UTL_ERR_INVALID_PIN,
                           "Automatic rail voltage setting is not supported when running in sequences. User must explicitly set the rail voltages using VI.SetRailsV (Pins, Vmax, Vmin, RailsMode);, before running the sequence.",
                          *prMgr->GetCurrentPins(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
          ret = false;
        }

        if (!railAuto) {
          const double railMin = prVrailMin->GetCache(instance);
          const double railMax = prVrailMax->GetCache(instance);

          if (forceV < railMin || forceV > railMax) {
            UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
              "Force voltage out of rails range.",
              *piter,
              "Value", FloatS(forceV),
              "Minimum rail", FloatS(railMin),
              "Maximum rail", FloatS(railMax),
              __FILE__, __LINE__);
            return false;
          }

          if(continuous) {
            UTL_ReportError(UTL_ERR_INVALID_SETUP,
              "CONTINUOUS mode only operates with the power rails in the AUTOMATIC mode",
              NO_SITES, UTL_VOID, __FILE__, __LINE__);
            return false;
          }
        }

        // if this instance is in continuous mode, its Paired instance must be:
        //   * in pulse mode;
        //   * or continuous mode using the same pgid;
        // or do not allow this channel to either change or gate on
        const int instPair(getPairedInstance(*piter));
        const Core::ResourceItem& rItem(piter->GetTesterBusResourceItem());
        if (continuous && prConfigMode->GetCache(instPair) == VI_CONFIG_CONTINUOUS && channelGangMgrInst.isGanged(rItem) && prGateState->GetCache(instPair) == VI_GATE_ON) {
          // check if the paired channel has the same ganged config in continuous mode
          const Core::ResourceItem& pairedRsrcItem(rsrcMgr->getResourceItem(rItem.getRsrcNum() + (instPair - instance) / NUM_RESOURCES_PER_CHANNEL_FPVI));
          if (!channelGangMgrInst.isSameConfig(rItem, pairedRsrcItem)) {

            UTL_ReportError(UTL_ERR_INVALID_CONTEXT,
                            "It is not allowed to force while the paired pin is Gated ON with a different ganging configuration in Continuous Mode",
                            *piter,
                            "Paired pin", StringS(pairedRsrcItem.getName().c_str()),
                            __FILE__, __LINE__);
            return false;
          }
        }

        const double forceRange = *frIter;
        if(fabs(forceV) > fabs(forceRange)) {
          UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
            "Force voltage out of range.",
            *piter,
            "Value", FloatS(forceV),
            "Range", FloatS(forceRange),
            __FILE__, __LINE__);
          return false;
        }
      }
      break;
    }

    case UTL_VI_FORCEV_WITH_CLAMPS_TASK:
    {
      // Call this to check against the pin type constraints:
      if (!prForceV->Validate(pins, val.Vforce))
        return false;
      
      if (!prForceVRange->Validate(pins, val.Vrange))
        return false;
      
      if (!prClampIMin->Validate(pins, val.Iclampmin))
        return false;
          
      if (!prClampIMax->Validate(pins, val.Iclampmax))
        return false;

      // Check the force value against the range and the clamp spacing:
      utl_IPinMLIter piter;
      utl_IRFloatM1DIter fvIter(val.Vforce, piter);
      utl_IRFloatM1DIter frIter(val.Vrange, piter);
      utl_IRFloatM1DIter cminIter(val.Iclampmin, piter);
      utl_IRFloatM1DIter cmaxIter(val.Iclampmax, piter);
      const bool isSeqRecording(UTL_DataSeqManager::getInstance().IsSeqRecording());
      for (piter = pins.Begin(); !piter.End(); ++piter) {
        const int instance = piter->GetInstance();

        const double bandwidth = prBandwidthFrequency->GetCache(instance);

        if(bandwidth > FPVI_BANDWIDTHV_MAX) {
          UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
                          "Please at first set correct Bandwidth frequency value.",
                          *piter,
                          "Value", FloatS(bandwidth),
                          "Max Frequency for ForceV", FloatS(FPVI_BANDWIDTHV_MAX),
                          __FILE__, __LINE__);
          return false;
        }

        double clampMin = *cminIter;
        double clampMax = *cmaxIter;
        if (clampMax <= clampMin) {
          UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
                          "Max clamp cannot be less than Min clamp.",
                          *piter,
                          "Max Clamp", FloatS(clampMax),
                          "Min Clamp", FloatS(clampMin),
                          __FILE__, __LINE__);
          return false;
        }

        const double forceV = *fvIter;
        const bool continuous(prConfigMode->GetCache(instance) == VI_CONFIG_CONTINUOUS);
        if (continuous && isSeqRecording) {
          UTL_ReportError (UTL_ERR_INVALID_PIN,
                           "Can't use voltage supply mode when running in sequences.",
                          *prMgr->GetCurrentPins(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
          ret = false;
        }

        const bool railAuto(prRailsAutoEnabled->GetCache(instance));
        if (railAuto && isSeqRecording) {
          UTL_ReportError (UTL_ERR_INVALID_PIN,
                           "Automatic rail voltage setting is not supported when running in sequences. User must explicitly set the rail voltages using VI.SetRailsV (Pins, Vmax, Vmin, RailsMode);, before running the sequence.",
                          *prMgr->GetCurrentPins(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
          ret = false;
        }

        if (!railAuto) {
          const double railMin = prVrailMin->GetCache(instance);
          const double railMax = prVrailMax->GetCache(instance);

          if (forceV < railMin || forceV > railMax) {
            UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
              "Force voltage out of rails range.",
              *piter,
              "Value", FloatS(forceV),
              "Minimum rail", FloatS(railMin),
              "Maximum rail", FloatS(railMax),
              __FILE__, __LINE__);
            return false;
          }

          if(continuous) {
            UTL_ReportError(UTL_ERR_INVALID_SETUP,
              "CONTINUOUS mode only operates with the power rails in the AUTOMATIC mode",
              NO_SITES, UTL_VOID, __FILE__, __LINE__);
            return false;
          }
        } else if (continuous) {
          const Core::ResourceItem& rsrcItem(piter->GetTesterBusResourceItem());
          const int gangFactor = channelGangMgrInst.getGangMultiplier(rsrcItem);

          const double minLimit = -FPVI_CURRENT_CONTINUOUS_MODE_MAX * gangFactor;
          const double maxLimit =  FPVI_CURRENT_CONTINUOUS_MODE_MAX * gangFactor;

          if (clampMin < minLimit) {
            clampMin = minLimit;
          }
          if (clampMax > maxLimit) {
            clampMax = maxLimit;
          }
        }

        // if this instance is in continuous mode, its Paired instance must be:
        //  * in pulse mode;
        //  * or continuous mode using the same pgid;
        // or do not allow this channel to either change or gate on
        const int instPair(getPairedInstance(*piter));
        const Core::ResourceItem& rItem(piter->GetTesterBusResourceItem());
        if (continuous && prConfigMode->GetCache(instPair) == VI_CONFIG_CONTINUOUS && channelGangMgrInst.isGanged(rItem) && prGateState->GetCache(instPair) == VI_GATE_ON) {
          // check if the paired channel has the same ganged config in continuous mode
          const Core::ResourceItem& pairedRsrcItem(rsrcMgr->getResourceItem(rItem.getRsrcNum() + (instPair - instance) / NUM_RESOURCES_PER_CHANNEL_FPVI));
          if (!channelGangMgrInst.isSameConfig(rItem, pairedRsrcItem)) {

            UTL_ReportError(UTL_ERR_INVALID_CONTEXT,
                            "It is not allowed to force while the paired pin is Gated ON with a different ganging configuration in Continuous Mode",
                            *piter,
                            "Paired pin", StringS(pairedRsrcItem.getName().c_str()),
                            __FILE__, __LINE__);
            return false;
          }
        }

        const double forceRange = *frIter;
        if(fabs(forceV) > fabs(forceRange)) {
          UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
                          "Force voltage out of range.",
                          *piter,
                          "Value", FloatS(forceV),
                          "Range", FloatS(forceRange),
                          __FILE__, __LINE__);
          return false;
        }
      }
      break;
    }

    case UTL_VI_SET_ICLAMPS_TASK:
    {
      #ifdef FPVI_DEBUG
        std::cout << "Set I Clamp Values{ clampMin: " << val.Iclampmin << " clampMax: " << val.Iclampmax << "}" << std::endl;
      #endif
      // Call this to check against the pin type constraints:
      if (!prClampIMin->Validate(pins, val.Iclampmin))
        return false;
          
      if (!prClampIMax->Validate(pins, val.Iclampmax))
        return false;

      utl_IPinMLIter piter;
      utl_IRFloatM1DIter cmniter(val.Iclampmin, piter);
      utl_IRFloatM1DIter cmxiter(val.Iclampmax, piter);
      Cosmos::BitMask usedChannels;

      for (piter = pins.Begin(); !piter.End(); ++piter){
        const double clampMin = *cmniter;
        const double clampMax = *cmxiter;

        if (clampMax <= clampMin){
          UTL_ReportError (UTL_ERR_PARAMETER_OUT_OF_RANGE, "Iclamp Isrc can't be less than or equal to Isnk", *piter, 
            "Isrc", FloatS( clampMax ), "Isnk", FloatS( clampMin ), __FILE__, __LINE__);
          return false;
        }
      }
      break;
    }
    default:
      UTL_ReportError (UTL_ERR_INVALID_PARAMETER, "Unsupported API (VI.Force/ForceV)", NO_SITES, UTL_VOID, __FILE__, __LINE__);
      return false;
  }
  return ret;
}

void FPVI_PR_FORCEV_SETUP::trimClampsToRange (double& clampMax, double& clampMin, double irange){
  // Trims the current clamp values to not exceed the current range and to
  // TODO:(why 4%) not get closer to zero than 4% of the range.
  if (clampMin < -irange) clampMin = -irange;
  if (clampMin > 0) clampMin = 0;
  if (clampMax > irange) clampMax = irange;
  if (clampMax < 0) clampMax = 0;
}

void FPVI_PR_FORCEV_SETUP::trimClampsToRange(double &clampMax, double &clampMin, double irange, bool positive, int multiplier)
{
  // In the Continuous voltage supply mode current clamp should be
  // in the -0.75A to 2.5A range for positive voltage
  // and in the -2.5A to 0.75A range for negative voltage
  // Trims the current clamp values to not exceed the current range and to
  // TODO:(why 4%) not get closer to zero than 4% of the range.

  float minLimit = positive ? FPVI_CURRENT_CONTINUOUS_MODE_MIN : -FPVI_CURRENT_CONTINUOUS_MODE_MAX;
  float maxLimit = positive ? FPVI_CURRENT_CONTINUOUS_MODE_MAX : -FPVI_CURRENT_CONTINUOUS_MODE_MIN;

  maxLimit *= multiplier;
  minLimit *= multiplier;

  if (clampMin < minLimit) clampMin = minLimit;
  if (clampMax > maxLimit) clampMax = maxLimit;

  if (clampMin < -irange) clampMin = -irange;
  if (clampMin > 0) clampMin = 0;
  if (clampMax > irange) clampMax = irange;
  if (clampMax < 0) clampMax = 0;
}

void FPVI_PR_FORCEV_SETUP::forceVSetup(const utl_PinSRec &pinRsrc, const double vforce, const double vrange, const bool continuous, const int stackMultiplier, const int gangMultiplier, Core::Register& reg) const {
  const Core::ResourceItem &rItem(pinRsrc.GetTesterBusResourceItem());
  const int instance(pinRsrc.GetInstance());
  const bool isAnyGanged(channelGangMgrInst.isGanged(rItem));
  Core::Resource expandRsrc;
  if (isAnyGanged) {
    channelGangMgrInst.expandRsrc(expandRsrc, rItem);
  }
  else {
    expandRsrc += rItem;
  }

  const double chanRatio(1.0 / stackMultiplier);
  const double chanForceV(vforce * chanRatio);

  // Set Rails
  prRailsVSetup->setPowerRailsMode(expandRsrc, continuous);
  if (prRailsAutoEnabled->GetCache(instance)) {
    prRailsVSetup->setPowerRailsVoltage(rItem, expandRsrc, chanForceV, chanForceV);
  }

  const int masterChannel((instance / NUM_RESOURCES_PER_CHANNEL_FPVI) % NUM_CHANNELS_PER_BOARD_FPVI);
  const bool isGang(ChannelGangMgr::isGanged(gangMultiplier));
  RangeInfo const &rangeFV(getHwRange(vrange * chanRatio, rangesFV));
  double const rangeLsb(rangeFV.lsb);
  int const calIdx(rangeFV.calIdx);
  StiQfviCalibration const &cal(GetCalibration(rItem.getSlotId())); // master and slaves are all in same slot
  int channel(masterChannel), inst(instance); // 0-based. Slave channels are always consecutive channels starting at masterChannel
  for (Core::RsrcItemIter rItr(expandRsrc); !rItr.atEnd(); ++rItr, inst += NUM_RESOURCES_PER_CHANNEL_FPVI, ++channel) {
    double const calOffset(cal.GetForceOffset(channel, calIdx)), calGain(cal.GetForceGain(channel, calIdx));

    reg.setResource(*rItr);
    if (isGang && prChannelMode->GetCache(inst) != VOLTAGE_MODE) {
      // handle when the last mode is FI & ganging mode
      // nothing to do for bw freq
      reg.write(CH_FDAC, CH_FDAC_F_DATA & (d2uFDAC(0.0, calOffset, calGain, rangeLsb) << CH_FDAC_F_DATA_OFFSET));
      reg.write(CH_FMODE, CH_FMODE_LD);
      if (channel != masterChannel) { // handle the slave channels
        reg.write(CH_GATE_OFF, CH_GATE_OFF_IS_WE | CH_GATE_OFF_IS);
        const unsigned masterBit(masterChannel + 1);
        switch (channel) { //only write slave channels
        case 1: reg.write(RLY_I_SHARE, RLY_I_SHARE_CH2MSTR_WE | masterBit << RLY_I_SHARE_CH2MSTR_OFFSET); break;
        case 2: reg.write(RLY_I_SHARE, RLY_I_SHARE_CH3MSTR_WE | masterBit << RLY_I_SHARE_CH3MSTR_OFFSET); break;
        case 3: reg.write(RLY_I_SHARE, RLY_I_SHARE_CH4MSTR_WE | masterBit << RLY_I_SHARE_CH4MSTR_OFFSET); break;
        case 5: reg.write(RLY_I_SHARE, RLY_I_SHARE_CH6MSTR_WE | masterBit << RLY_I_SHARE_CH6MSTR_OFFSET); break;
        case 6: reg.write(RLY_I_SHARE, RLY_I_SHARE_CH7MSTR_WE | masterBit << RLY_I_SHARE_CH7MSTR_OFFSET); break;
        case 7: reg.write(RLY_I_SHARE, RLY_I_SHARE_CH8MSTR_WE | masterBit << RLY_I_SHARE_CH8MSTR_OFFSET); break;
        case 0: // can never be a slave channel
        case 4: // can never be a slave channel
        default:
          break;
        }
      }
    }

    reg.write(CH_FDAC, CH_FDAC_F_DATA & (d2uFDAC(chanForceV, calOffset, calGain, rangeLsb) << CH_FDAC_F_DATA_OFFSET));
    unsigned int rangeRegVal(rangeFV.uval);
    rangeRegVal |= (!prAmmeterCompensation->GetCache(instance)) ? CH_FMODE_AC_WE : (CH_FMODE_AC_WE | CH_FMODE_AC); // TODO dashboard decision to leave ammeter conn here or in ammeter pr
    rangeRegVal |= CH_FMODE_LD; //load setting
    reg.write(CH_FMODE, rangeRegVal);

    prChannelForceV->SetCache(inst, chanForceV);
    prChannelMode->SetCache(inst, VOLTAGE_MODE);
  }
}

void FPVI_PR_FORCEV_SETUP::Write(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value) {
  DO_PROFILE(Profiler profiler("FPVI_PR_FORCEV_SETUP::Write"));
  const UTL_VI_FORCEV_SETUP_STRUCT& val(static_cast<const UTL_VI_FORCEV_SETUP_STRUCT&>(value));
  double settlingTime(0);
  Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
  Core::Register &reg(hwc.getRegister());

  switch (val.Task){
    case UTL_VI_FORCEV_TASK:
    {
      utl_IPinMLIter piter;
      utl_IRFloatM1DIter fvIter(val.Vforce, piter);
      bool isGanged(!channelGangMgrInst.isNotGangedAtAll());

      for (piter = pins.Begin(); !piter.End(); ++piter) {
        const Core::ResourceItem &rsrcItem(piter->GetTesterBusResourceItem());
        if(isGanged && !channelGangMgrInst.isMaster(rsrcItem)){ // TODO: fpvix only reports an error if channels are ganged, but not when stacked
          UTL_ReportError (UTL_ERR_INVALID_PIN, "Slave channel can't be used for Force API in ganging mode",
            *prMgr->GetCurrentPins(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
          continue;
        }
        
        const int instance = piter->GetInstance();
        const double stackMultiplier(channelGangMgrInst.getStackMultiplier(rsrcItem));
        const double vforce = *fvIter;
        const double vrange = getActualRange(vforce, stackMultiplier, rangesFV);
        const double perChanVRange(vrange / stackMultiplier);
        const VI_RAILS_MODE desiredRailsMode(getDesiredRailsMode(perChanVRange, perChanVRange));
        if(!prForceV->IsRedundant(instance, vforce) || !prForceVRange->IsRedundant (instance, vrange) || prForceType->GetCache(instance) != VI_FORCE_V || !prRailsMode->IsRedundant(instance, desiredRailsMode)) {
          // Set clamps
          double clampMin = prClampIMin->GetCache(instance);
          double clampMax = prClampIMax->GetCache(instance);
          const double irange = prMeasureIRange->GetCache(instance);
          const VI_CONFIG_MODE configMode(prConfigMode->GetCache(instance));

          int gangMultiplier(1);
          Core::Resource rsrc;
          if (channelGangMgrInst.isGanged(rsrcItem)) {
            channelGangMgrInst.expandRsrc(rsrc, rsrcItem);
            gangMultiplier = channelGangMgrInst.getGangMultiplier(rsrcItem);
          }
          else {
            rsrc += rsrcItem;
          }

          if(configMode == VI_CONFIG_CONTINUOUS)
            trimClampsToRange(clampMax, clampMin, irange, (vforce >= 0), gangMultiplier);
          else
            trimClampsToRange(clampMax, clampMin, irange);

          const double perChannelClampIMax(clampMax/gangMultiplier);
          const double perChannelClampIMin(clampMin/gangMultiplier);
          const double perChannelIRange(irange/gangMultiplier);
          if(!prPerChannelClampIMax->IsRedundant(instance, perChannelClampIMax) || !prPerChannelClampIMin->IsRedundant(instance, perChannelClampIMin) || !prPerChannelIRange->IsRedundant(instance, perChannelIRange) || prForceType->GetCache(instance) != VI_FORCE_V) {
            clampISetup(rsrc, perChannelClampIMax, perChannelClampIMin, prChannelForceV->GetCache(instance), perChannelIRange, configMode, reg);
            prPerChannelClampIMax->SetCache(instance, perChannelClampIMax);
            prPerChannelClampIMin->SetCache(instance, perChannelClampIMin);
            prPerChannelIRange->SetCache(instance, perChannelIRange);
          }

          // Set force voltage 
          const utl_PinSRec& pinSRec(*piter);
          forceVSetup(pinSRec, vforce, vrange, configMode == VI_CONFIG_CONTINUOUS, stackMultiplier, gangMultiplier, reg);

          // Update settling time
          const double vforceOld = prForceV->GetCache(instance);
          const double bandwidth = prBandwidthFrequency->GetCache(instance);
          if (prGateState->GetCache(instance) == VI_GATE_ON) {
            FPVICompensationMap *pCompMap = FPVICompensationMap::getInstance();
            const double settlingTimeTemp(pCompMap->getFVSettlingTime(vforce / stackMultiplier,
                                    vforceOld / stackMultiplier, bandwidth, vrange / stackMultiplier,
                                    irange / gangMultiplier));

            if(settlingTime < settlingTimeTemp)
              settlingTime = settlingTimeTemp;
          }

          prForceV->SetCache(instance, vforce);
          prForceVRange->SetCache(instance, vrange);
          prForceType->SetCache(instance, VI_FORCE_V);
        }
      } // pin loop
      break;
    } // UTL_VI_FORCEV_TASK end

    case UTL_VI_FORCEV_WITH_RANGE_TASK:
    {
      utl_IPinMLIter piter;
      utl_IRFloatM1DIter fvIter(val.Vforce, piter);
      utl_IRFloatM1DIter frIter(val.Vrange, piter);
      bool isGanged(!channelGangMgrInst.isNotGangedAtAll());

      for (piter = pins.Begin(); !piter.End(); ++piter) {
        const Core::ResourceItem &rsrcItem(piter->GetTesterBusResourceItem());
        if(isGanged && !channelGangMgrInst.isMaster(rsrcItem)){ // TODO: fpvix only reports an error if channels are ganged, but not when stacked
          UTL_ReportError (UTL_ERR_INVALID_PIN, "Slave channel can't be used for Force API in ganging mode",
            *prMgr->GetCurrentPins(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
          continue;
        }

        const int instance = piter->GetInstance();
        const double stackMultiplier(channelGangMgrInst.getStackMultiplier(rsrcItem));
        const double vforce = *fvIter;
        const double vrange = getActualRange(*frIter, stackMultiplier, rangesFV);
        const double perChanVRange(vrange / stackMultiplier);
        const VI_RAILS_MODE desiredRailsMode(getDesiredRailsMode(perChanVRange, perChanVRange));
        if(!prForceV->IsRedundant(instance, vforce) || !prForceVRange->IsRedundant (instance, vrange) || prForceType->GetCache(instance) != VI_FORCE_V || !prRailsMode->IsRedundant(instance, desiredRailsMode)) {
          // Set clamps
          double clampMin = prClampIMin->GetCache(instance);
          double clampMax = prClampIMax->GetCache(instance);
          const double irange = prMeasureIRange->GetCache(instance);
          const VI_CONFIG_MODE configMode(prConfigMode->GetCache(instance));

          int gangMultiplier(1);
          Core::Resource rsrc;
          if (channelGangMgrInst.isGanged(rsrcItem)) {
            channelGangMgrInst.expandRsrc(rsrc, rsrcItem);
            gangMultiplier = channelGangMgrInst.getGangMultiplier(rsrcItem);
          }
          else {
            rsrc += rsrcItem;
          }

          if(configMode == VI_CONFIG_CONTINUOUS)
            trimClampsToRange(clampMax, clampMin, irange, (vforce >= 0), gangMultiplier);
          else
            trimClampsToRange(clampMax, clampMin, irange);

          const double perChannelClampIMax(clampMax/gangMultiplier);
          const double perChannelClampIMin(clampMin/gangMultiplier);
          const double perChannelIRange(irange/gangMultiplier);
          if(!prPerChannelClampIMax->IsRedundant(instance, perChannelClampIMax) || !prPerChannelClampIMin->IsRedundant(instance, perChannelClampIMin) || !prPerChannelIRange->IsRedundant(instance, perChannelIRange) || prForceType->GetCache(instance) != VI_FORCE_V) {
            clampISetup(rsrc, perChannelClampIMax, perChannelClampIMin, prChannelForceV->GetCache(instance), perChannelIRange, configMode, reg);
            prPerChannelClampIMax->SetCache(instance, perChannelClampIMax);
            prPerChannelClampIMin->SetCache(instance, perChannelClampIMin);
            prPerChannelIRange->SetCache(instance, perChannelIRange);
          }

          // Set force voltage 
          const utl_PinSRec& pinSRec(*piter);
          forceVSetup(pinSRec, vforce, vrange, configMode == VI_CONFIG_CONTINUOUS, stackMultiplier, gangMultiplier, reg);

          // Update settling time
          const double vforceOld = prForceV->GetCache(instance);
          const double bandwidth = prBandwidthFrequency->GetCache(instance);
          if (prGateState->GetCache(instance) == VI_GATE_ON) {
            FPVICompensationMap *pCompMap = FPVICompensationMap::getInstance();
            const double settlingTimeTemp(pCompMap->getFVSettlingTime(vforce / stackMultiplier,
                                    vforceOld / stackMultiplier, bandwidth, vrange / stackMultiplier,
                                    irange / gangMultiplier));

            if(settlingTime < settlingTimeTemp)
              settlingTime = settlingTimeTemp;
          }

          prForceV->SetCache(instance, vforce);
          prForceVRange->SetCache(instance, vrange);
          prForceType->SetCache(instance, VI_FORCE_V);
        }
      }
      break;
    }

    case UTL_VI_FORCEV_WITH_CLAMPS_TASK:
    {
      utl_IPinMLIter piter;
      utl_IRFloatM1DIter fvIter(val.Vforce, piter);
      utl_IRFloatM1DIter frIter(val.Vrange, piter);
      utl_IRFloatM1DIter cminIter(val.Iclampmin, piter);
      utl_IRFloatM1DIter cmaxIter(val.Iclampmax, piter);
      bool isGanged(!channelGangMgrInst.isNotGangedAtAll());

      for (piter = pins.Begin(); !piter.End(); ++piter) {
        const Core::ResourceItem &rsrcItem(piter->GetTesterBusResourceItem());
        if(isGanged && !channelGangMgrInst.isMaster(rsrcItem)){ // TODO: fpvix only reports an error if channels are ganged, but not when stacked
          UTL_ReportError (UTL_ERR_INVALID_PIN, "Slave channel can't be used for Force API in ganging mode",
            *prMgr->GetCurrentPins(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
          continue;
        }

        const double stackMultiplier(channelGangMgrInst.getStackMultiplier(rsrcItem));
        const double vforce = *fvIter;
        const double vrange = getActualRange(*frIter, stackMultiplier, rangesFV);
        double clampMin = *cminIter;
        double clampMax = *cmaxIter;

        setForceVWithIClamps(*piter, vforce, vrange, clampMin, clampMax, stackMultiplier, settlingTime, reg);
      }
      break;
    }

    case UTL_VI_SET_ICLAMPS_TASK: {
      // IClamps were tested with the Serializer, writing all of the register values after the pin iteration, Direct writes, and reverse iteration
      // The fastest Benchmark data resulted from doing Direct writes during forwad iteration
      // Code for the other versions can be found in /main/U1909_FPVI2_integration/nscheele_U1909_FPVI2_190517/4 starting at line 5603
      utl_IPinMLIter piter;
      utl_IRFloatM1DIter cmniter (val.Iclampmin, piter);
      utl_IRFloatM1DIter cmxiter (val.Iclampmax, piter);
      for (piter = pins.Begin(); !piter.End(); ++piter){
        const int instance(piter->GetInstance());
        const Core::ResourceItem &rsrcItem(piter->GetTesterBusResourceItem());

        const bool isGanged(channelGangMgrInst.isGanged(rsrcItem));
        if(!channelGangMgrInst.isMaster(rsrcItem)){ // TODO: fpvix only reports an error if channels are ganged, but not when stacked
          UTL_ReportError (UTL_ERR_GENERIC_WARNING, "non-master channel can't be used for SetClamp API in ganging mode",
            *piter, UTL_VOID, __FILE__, __LINE__);
          continue;
        }

        // Get the clamps:
        double clampMin = *cmniter;
        double clampMax = *cmxiter;

        if (prForceType->GetCache(instance) != VI_FORCE_V){
          prClampIMin->SetCache(instance, clampMin);
          prClampIMax->SetCache(instance, clampMax);
        }
        else if (!prClampIMin->IsRedundant (instance, clampMin) || !prClampIMax->IsRedundant (instance, clampMax)){
          prClampIMin->SetCache(instance, clampMin);
          prClampIMax->SetCache(instance, clampMax);

          double irange = prMeasureIRange->GetCache(instance);
          trimClampsToRange(clampMax, clampMin, irange);
DO_TIME_CI(Cosmos::CpuTickTime tsBegin);
          if (isGanged){
            Core::Resource rsrc;
            channelGangMgrInst.expandRsrc(rsrc, rsrcItem);
            const int gangMultiplier(channelGangMgrInst.getGangMultiplier(rsrcItem));
            irange /= gangMultiplier;
            clampMax /= gangMultiplier;
            clampMin /= gangMultiplier;

            const CHANNEL_MODE masterChannelMode(prChannelMode->GetCache(instance));
            const int rsrcNum(rsrcItem.getRsrcNum());
            //set the non-master pins to be the same as the master pin
            for(int i(0), inst = instance; i < channelGangMgrInst.getMultiplier(rsrcItem); ++i, inst+=NUM_RESOURCES_PER_CHANNEL_FPVI) {
              // We shouldn't touch Iclamps of the slave channels in FI mode for voltage stacking
              const CHANNEL_MODE channelMode(prChannelMode->GetCache(inst));
              if (masterChannelMode == CURRENT_MODE && channelMode == VOLTAGE_MODE)
                rsrc -= rsrcMgr->getResourceItem(rsrcNum + i);
            }
            reg.setResource(rsrc);
          }else{
            reg.setResource(rsrcItem);
          }
          prPerChannelClampIMax->SetCache(instance, clampMax);
          prPerChannelClampIMin->SetCache(instance, clampMin);
          prPerChannelIRange->SetCache(instance, irange);
DO_TIME_CI(Cosmos::CpuTickTime tsSetRsrc);

          const double chanForceV(prChannelForceV->GetCache(instance));
          if (prConfigMode->GetCache(instance) == VI_CONFIG_CONTINUOUS){
            if (chanForceV > 0.1)
              clampMin = (clampMin < FPVI_CURRENT_CONTINUOUS_MODE_MIN) ? FPVI_CURRENT_CONTINUOUS_MODE_MIN : clampMin;
            else
              clampMin = (clampMin < -FPVI_CURRENT_CONTINUOUS_MODE_MAX) ? -FPVI_CURRENT_CONTINUOUS_MODE_MAX : clampMin;
            if (chanForceV < -0.1)
              clampMax = (clampMax > -FPVI_CURRENT_CONTINUOUS_MODE_MIN) ? -FPVI_CURRENT_CONTINUOUS_MODE_MIN : clampMax;
            else
              clampMax = (clampMax > FPVI_CURRENT_CONTINUOUS_MODE_MAX) ? FPVI_CURRENT_CONTINUOUS_MODE_MAX : clampMax;
          }
          
          RangeCalInfo const &rangeCI(getHwRange(irange, rangesCI));
DO_TIME_CI(Cosmos::CpuTickTime tsCalc);
          reg.write(CH_CDAC,              d2uCDAC(-clampMin, rangeCI));
DO_TIME_CI(Cosmos::CpuTickTime tsCmin);
          reg.write(CH_CDAC, CH_CDAC_R1 | d2uCDAC( clampMax, rangeCI));
DO_TIME_CI(Cosmos::CpuTickTime tsCmax);
          reg.write(CH_FMODE, CH_FMODE_LD | rangeCI.uval);
DO_TIME_CI(Cosmos::CpuTickTime tsFmode;
           std::cout<<"FPVI_PR_FORCEV_SETUP::Write SET_ICLAMPS_TASK, rtem,"<<rsrcItem<<", ustotal,"<<(tsFmode.time(tsBegin)*1e6)
                    <<", ussetRsrc,"<<(tsSetRsrc.time(tsBegin)*1e6)<<", uswrCmin,"<<(tsCmin.time(tsCalc)*1e6)<<", usWrCmax,"<<(tsCmax.time(tsCmin)*1e6)<<", uswrFmode,"<<(tsFmode.time(tsCmax)*1e6)<<std::endl);
        }
      }
      break;
    }
    default:
      break; //This case will bever be reached. Validate will report an error first
  }

  if (settlingTime != 0) {
    delayMgr->QueueSystemDelay(settlingTime); // s
  }
}

void FPVI_PR_FORCEV_SETUP::setForceVWithIClamps(const utl_PinSRec& pinSRec, const double vforce, const double vrange, double clampMin, double clampMax, const int stackMultiplier, double &settlingTime, Core::Register &reg) {

  const int instance(pinSRec.GetInstance());
  const double perChanVRange(vrange / stackMultiplier);
  const VI_RAILS_MODE desiredRailsMode(getDesiredRailsMode(perChanVRange, perChanVRange));
  if(!prForceV->IsRedundant(instance, vforce) || !prForceVRange->IsRedundant (instance, vrange) || prForceType->GetCache(instance) != VI_FORCE_V || !prClampIMin->IsRedundant(instance, clampMin) || !prClampIMax->IsRedundant(instance, clampMax) || !prRailsMode->IsRedundant(instance, desiredRailsMode))
  {
    prClampIMin->SetCache(instance, clampMin);
    prClampIMax->SetCache(instance, clampMax);

    // Set clamps
    const double irange = prMeasureIRange->GetCache(instance);
    const VI_CONFIG_MODE configMode(prConfigMode->GetCache(instance));

    int gangMultiplier(1);
    const Core::ResourceItem &rsrcItem(pinSRec.GetTesterBusResourceItem());
    Core::Resource rsrc;
    if (channelGangMgrInst.isGanged(rsrcItem)) {
      channelGangMgrInst.expandRsrc(rsrc, rsrcItem);
      gangMultiplier = channelGangMgrInst.getGangMultiplier(rsrcItem);
    }
    else {
      rsrc += rsrcItem;
    }
  
    if(configMode == VI_CONFIG_CONTINUOUS)
      trimClampsToRange(clampMax, clampMin, irange, (vforce >= 0), gangMultiplier);
    else
      trimClampsToRange(clampMax, clampMin, irange);

    const double perChannelClampIMax(clampMax/gangMultiplier);
    const double perChannelClampIMin(clampMin/gangMultiplier);
    const double perChannelIRange(irange/gangMultiplier);
    if(!prPerChannelClampIMax->IsRedundant(instance, perChannelClampIMax) || !prPerChannelClampIMin->IsRedundant(instance, perChannelClampIMin) || !prPerChannelIRange->IsRedundant(instance, perChannelIRange) || prForceType->GetCache(instance) != VI_FORCE_V) {
      clampISetup(rsrc, perChannelClampIMax, perChannelClampIMin, prChannelForceV->GetCache(instance), perChannelIRange, configMode, reg);
      prPerChannelClampIMax->SetCache(instance, perChannelClampIMax);
      prPerChannelClampIMin->SetCache(instance, perChannelClampIMin);
      prPerChannelIRange->SetCache(instance, perChannelIRange);
    }
  
    // Set force voltage 
    forceVSetup(pinSRec, vforce, vrange, configMode == VI_CONFIG_CONTINUOUS, stackMultiplier, gangMultiplier, reg);
  
    // Update settling time
    const double vforceOld = prForceV->GetCache(instance);
    const double bandwidth = prBandwidthFrequency->GetCache(instance);
    if (prGateState->GetCache(instance) == VI_GATE_ON) {
      FPVICompensationMap *pCompMap = FPVICompensationMap::getInstance();
      const double settlingTimeTemp(pCompMap->getFVSettlingTime(vforce / stackMultiplier,
                              vforceOld / stackMultiplier, bandwidth, vrange / stackMultiplier,
                              irange / gangMultiplier));

      if(settlingTime < settlingTimeTemp)
        settlingTime = settlingTimeTemp;
    }

    prForceV->SetCache(instance, vforce);
    prForceVRange->SetCache(instance, vrange);
    prForceType->SetCache(instance, VI_FORCE_V);
  }
}

void FPVI_PR_FORCEV_SETUP::setProperties(FPVI_PR_FLOAT_MUX_PM1D *lprForceV,
                                         FPVI_PR_FLOAT_MUX_PM1D *lprForceVRange,
                                         FPVI_PR_FORCE_TYPE *lprForceType,
                                         FPVI_PR_FLOAT_MUX_PM1D *lprMeasureIRange,
                                         FPVI_PR_CLAMP_MIN *lprClampIMin,
                                         FPVI_PR_CLAMP_MAX *lprClampIMax,
                                         FPVI_PR_GATE_STATE *lprGateState,
                                         FPVI_PR_CONFIG_MODE *lprConfigMode,
                                         FPVI_PR_CONFIG *lprConfigI,
                                         FPVI_PR_BANDWIDTH_FREQUENCY *lprBandwidthFrequency,
                                         UTL_PROPERTY_BOOL_MUX_PM1D *lprRailsAutoEnabled,
                                         FPVI_PR_FLOAT_MUX_PM1D *lprVrailMin,
                                         FPVI_PR_FLOAT_MUX_PM1D *lprVrailMax,
                                         FPVI_PR_RAILS_MODE *lprRailsMode,
                                         FPVI_PR_RAILSV_SETUP *lprRailsVSetup,
                                         FPVI_PR_AMMETER_COMPENSATION *lprAmmeterCompensation,
                                         FPVI_PR_CHANNEL_MODE *lprChannelMode,
                                         UTL_PROPERTY_FLOAT_MUX_PM1D *lprChannelForceV,
                                         UTL_PROPERTY_FLOAT_MUX_PM1D *lprPerChannelClampIMax,
                                         UTL_PROPERTY_FLOAT_MUX_PM1D *lprPerChannelClampIMin,
                                         UTL_PROPERTY_FLOAT_MUX_PM1D *lprPerChannelIRange)
{
  prForceV = lprForceV;
  prForceVRange = lprForceVRange;
  prForceType = lprForceType;
  prMeasureIRange = lprMeasureIRange;
  prClampIMin = lprClampIMin;
  prClampIMax = lprClampIMax;
  prGateState = lprGateState;
  prConfigMode = lprConfigMode;
  prConfigI = lprConfigI;
  prBandwidthFrequency = lprBandwidthFrequency;
  prRailsAutoEnabled = lprRailsAutoEnabled;
  prVrailMin = lprVrailMin;
  prVrailMax = lprVrailMax;
  prRailsMode = lprRailsMode;
  prRailsVSetup = lprRailsVSetup;
  prAmmeterCompensation = lprAmmeterCompensation;
  prChannelMode = lprChannelMode;
  prChannelForceV = lprChannelForceV;
  prPerChannelClampIMax = lprPerChannelClampIMax;
  prPerChannelClampIMin = lprPerChannelClampIMin;
  prPerChannelIRange = lprPerChannelIRange;
}

// Corresponding to StiQfvi::SetVClamps 
void FPVI_PR_FORCEI_SETUP::clampVSetup(const Core::ResourceItem &rsrcItem, const Core::Resource &rsrc, double clampMax, double clampMin, Core::Register &reg) {
  // clampMax and clampMin here has already divided by multiplier
  //set rails
  const int instance(resourceMap.findInstance(rsrcItem));
  if (prRailsAutoEnabled->GetCache(instance))
    prRailsVSetup->setPowerRailsVoltage(rsrcItem, rsrc, clampMin, clampMax);


DO_TIME_CI(Cosmos::CpuTickTime tsBegin);
  reg.setResource(rsrc);
DO_TIME_CI(Cosmos::CpuTickTime tsSetRsrc);
  reg.write(CH_CDAC,              d2uCDAC(-clampMin, rangeC60V)); // minClamp must be written first
DO_TIME_CI(Cosmos::CpuTickTime tsCmin);
  reg.write(CH_CDAC, CH_CDAC_R1 | d2uCDAC( clampMax, rangeC60V));
DO_TIME_CI(Cosmos::CpuTickTime tsCmax);
  reg.write(CH_FMODE, CH_FMODE_LD);
DO_TIME_CI(Cosmos::CpuTickTime tsFmode;
           std::cout<<"FPVI_PR_FORCEI_SETUP::clampVSetup, rsrc,"<<rsrc<<", ustotal,"<<(tsFmode.time(tsBegin)*1e6)
                    <<", ussetRsrc,"<<(tsSetRsrc.time(tsBegin)*1e6)<<", uswrCmin,"<<(tsCmin.time(tsSetRsrc)*1e6)<<", usWrCmax,"<<(tsCmax.time(tsCmin)*1e6)<<", uswrFmode,"<<(tsFmode.time(tsCmax)*1e6)<<std::endl);
}

bool FPVI_PR_FORCEI_SETUP::checkVClamps(const double vClampMin, const double vClampMax, const int multiplier) const {
  const double vClampLo = vClampMin / multiplier;
  const double vClampHi = vClampMax / multiplier;
  bool validCalmps(false);
  if (FPVI_RAILSV_POS_MIN <= vClampLo && vClampHi <= FPVI_RAILSV_POS_MAX)
    validCalmps = true;
  else if (FPVI_RAILSV_NEG_MIN <= vClampLo && vClampHi <= FPVI_RAILSV_NEG_MAX)
    validCalmps = true;
  else if (FPVI_RAILSV_BAL_MIN <= vClampLo && vClampHi <= FPVI_RAILSV_BAL_MAX)
    validCalmps = true;
  return validCalmps;
}

FPVI_PR_FORCEI_SETUP::FPVI_PR_FORCEI_SETUP(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION description) :
  UTL_PROPERTY_STRUCT_PINML(propertyId, description),
  prConfigMode(nullptr),
  prClampVMin(nullptr),
  prClampVMax(nullptr),
  prClampIMin(nullptr),
  prClampIMax(nullptr),
  prForceType(nullptr),
  prForceI(nullptr),
  prForceIRange(nullptr),
  prChannelMode(nullptr),
  prMeasureVRange(nullptr),
  prMeasureIRange(nullptr),
  prRailsAutoEnabled(nullptr),
  prAmmeterCompensation(nullptr),
  prTransientDetectSetup(nullptr),
  prRailsMode(nullptr),
  prRailsVSetup(nullptr),
  prChannelForceV(nullptr),
  prForceVSetup(nullptr),
  prPerChannelClampVMax(nullptr),
  prPerChannelClampVMin(nullptr)
{
}

double FPVI_PR_FORCEI_SETUP::channelRatio(const double gangMultiplier, const double stackMultiplier) const
{
  bool isConfigINegative(false);
  if (!isConfigINegative)
    return 1.0 / gangMultiplier;

  // TODO: handle -ConfigI
  double multiplier = 0.5 / gangMultiplier;
  if (ChannelGangMgr::isGanged(gangMultiplier) && ChannelGangMgr::isGanged(stackMultiplier)) {
    multiplier *= 0.5;
  }
  return multiplier;
}

// The user has direct access to the range and clamp constraints and in both cases it will be fine to do the tighter checks in the setup property.
// checks for the range and the clamps should be silent if overranged.
bool FPVI_PR_FORCEI_SETUP::Validate(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value) const
{
  DO_PROFILE(Profiler profiler("FPVI_PR_FORCEI_SETUP::Validate"));
  const UTL_VI_FORCEI_SETUP_STRUCT& val(static_cast<const UTL_VI_FORCEI_SETUP_STRUCT&>(value));

  if (!UTL_DataSeqManager::getInstance().IsSeqRecording()) {
    unsigned statusLbPresent(LbPresentChecker::getInstance().checkLbPresent(pins.GetFilteredTesterBusResource()));
    if (statusLbPresent) {
      std::ostringstream stm;
      if (statusLbPresent == STATUS_LB_PRESENT_ERR) {
        stm << "LoadBoard error is detected, changing force/clamps is forbidden. Please use VI.ReadAlarms to clear the error.";
      }
      else {
        stm << "LoadBoard error is detected and LoadBoard is not docked, changing force/clamps is forbidden. Please dock the LoadBoard and use VI.ReadAlarms to clear the error.";
      }
      UTL_ReportError(UTL_ERR_INVALID_SETUP,
                      stm.str().c_str(),
                      *prMgr->GetCurrentPins(),
                      NO_SITES,
                      UTL_VOID,
                      __FILE__, __LINE__);
      return false;
    }
  }

  switch(val.Task){
    case UTL_VI_FORCEI_TASK:
    {
      if (!prForceI->Validate(pins, val.Iforce))
        return false;

      if (!prForceIRange->Validate(pins, val.Irange))
        return false;

      utl_IPinMLIter piter;
      utl_IRFloatM1DIter fiIter(val.Iforce, piter);
      for (piter = pins.Begin(); !piter.End(); ++piter) {
        const int instance(piter->GetInstance());

        // check ClampsV
        const double clampMin = prClampVMin->GetCache(instance);
        const double clampMax = prClampVMax->GetCache(instance);
        const Core::ResourceItem &rsrcItem(piter->GetTesterBusResourceItem());
        const int stackMultiplier(channelGangMgrInst.getStackMultiplier(rsrcItem));
        if(!(val.IsCalledFromMclExecutive
          && fabs(clampMin / stackMultiplier + FPVI_FVRANGE_DEF ) < FLOAT_TOLLERANCE
          && fabs(clampMax / stackMultiplier - FPVI_FVRANGE_DEF ) < FLOAT_TOLLERANCE) &&
          !checkVClamps(clampMin, clampMax, stackMultiplier))
        {
            UTL_ReportError (UTL_ERR_INVALID_PARAMETER, "FPVI: VClamps don't match any VRails region", *piter,
              "Vmin", FloatS(clampMin), "Vmax", FloatS(clampMax), __FILE__, __LINE__);
            return false;
        }
        
        // check ConfigMode
        if (prConfigMode->GetCache(instance) == VI_CONFIG_CONTINUOUS) {
          UTL_ReportError(UTL_ERR_INVALID_PIN, "Can not force current while pin is in voltage supply mode",
            *prMgr->GetCurrentPins(), NO_SITES, "Current", (FloatS)(*fiIter), __FILE__, __LINE__);
          return false;
        }

        const int instPair(getPairedInstance(*piter));
        if (prConfigMode->GetCache(instPair) == VI_CONFIG_CONTINUOUS) {
          UTL_ReportError(UTL_ERR_INVALID_PIN, "Can not force current while Paired pin is in voltage supply mode",
            *prMgr->GetCurrentPins(), NO_SITES, "Current", (FloatS)(*fiIter), __FILE__, __LINE__);
          return false;
        }
      }

      break;
    }

    case UTL_VI_FORCEI_WITH_RANGE_TASK:
    {
      if (!prForceIRange->Validate(pins, val.Irange))
        return false;

      if (!prForceI->Validate(pins, val.Iforce))
        return false;

      utl_IPinMLIter piter;
      utl_IRFloatM1DIter fiIter(val.Iforce, piter);
      utl_IRFloatM1DIter frIter(val.Irange, piter);
      for (piter = pins.Begin(); !piter.End(); ++piter) {
        const int instance(piter->GetInstance());
        
        // check ClampsV
        const double clampMin = prClampVMin->GetCache(instance);
        const double clampMax = prClampVMax->GetCache(instance);
        const Core::ResourceItem &rsrcItem(piter->GetTesterBusResourceItem());
        const int stackMultiplier(channelGangMgrInst.getStackMultiplier(rsrcItem));
        if(!(val.IsCalledFromMclExecutive
          && fabs(clampMin / stackMultiplier + FPVI_FVRANGE_DEF ) < FLOAT_TOLLERANCE
          && fabs(clampMax / stackMultiplier - FPVI_FVRANGE_DEF ) < FLOAT_TOLLERANCE) &&
          !checkVClamps(clampMin, clampMax, stackMultiplier))
        {
            UTL_ReportError (UTL_ERR_INVALID_PARAMETER, "FPVI: VClamps don't match any VRails region", *piter,
              "Vmin", FloatS(clampMin), "Vmax", FloatS(clampMax), __FILE__, __LINE__);
            return false;
        }
        
        // check ConfigMode
        const double forceI(*fiIter);
        const double forceIRng(*frIter);
        if (prConfigMode->GetCache(instance) == VI_CONFIG_CONTINUOUS) {
          UTL_ReportError(UTL_ERR_INVALID_PIN, "Can not force current while pin is in voltage supply mode",
            *prMgr->GetCurrentPins(), NO_SITES, "Current", (FloatS)(forceI), "Range", (FloatS)(forceIRng), __FILE__, __LINE__);
          return false;
        }

        const int instPair(getPairedInstance(*piter));
        if (prConfigMode->GetCache(instPair) == VI_CONFIG_CONTINUOUS) {
          UTL_ReportError(UTL_ERR_INVALID_PIN, "Can not force current while Paired pin is in voltage supply mode",
            *prMgr->GetCurrentPins(), NO_SITES, "Current", (FloatS)(forceI), "Range", (FloatS)(forceIRng), __FILE__, __LINE__);
          return false;
        }

        // check ForceI & Range
        if (fabs(forceI) > fabs(forceIRng)) {
          UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE, "Force current out of range.",
            *piter, "Value", (FloatS)(forceI), "Range", (FloatS)(forceIRng), __FILE__, __LINE__);
          return false;
        }
      }

      break;
    }

    case UTL_VI_FORCEI_WITH_CLAMPS_TASK:
    {
      if (!prForceI->Validate(pins, val.Iforce))
        return false;

      if (!prForceIRange->Validate(pins, val.Irange))
        return false;

      if (!prClampVMin->Validate(pins, val.Vclampmin))
        return false;

      if (!prClampVMax->Validate(pins, val.Vclampmax))
        return false;

      utl_IPinMLIter piter;
      utl_IRFloatM1DIter fiIter(val.Iforce, piter);
      utl_IRFloatM1DIter frIter(val.Irange, piter);
      utl_IRFloatM1DIter cmniter(val.Vclampmin, piter);
      utl_IRFloatM1DIter cmxiter(val.Vclampmax, piter);
      for (piter = pins.Begin(); !piter.End(); ++piter) {
        const int instance(piter->GetInstance());
        
        // check ClampsV
        const double clampMin(*cmniter);
        const double clampMax(*cmxiter);
        const Core::ResourceItem &rsrcItem(piter->GetTesterBusResourceItem());
        const int stackMultiplier(channelGangMgrInst.getStackMultiplier(rsrcItem));

        if(!(val.IsCalledFromMclExecutive
          && fabs(clampMin / stackMultiplier + FPVI_FVRANGE_DEF ) < FLOAT_TOLLERANCE
          && fabs(clampMax / stackMultiplier - FPVI_FVRANGE_DEF ) < FLOAT_TOLLERANCE) &&
          !checkVClamps(clampMin, clampMax, stackMultiplier))
        {
            UTL_ReportError (UTL_ERR_INVALID_PARAMETER, "FPVI: VClamps don't match any VRails region", *piter,
              "Vmin", FloatS( clampMin ), "Vmax", FloatS( clampMax ), __FILE__, __LINE__);
            return false;
        }

        // check ConfigMode
        const double forceI(*fiIter);
        const double forceIRng(*frIter);
        if (prConfigMode->GetCache(instance) == VI_CONFIG_CONTINUOUS) {
          UTL_ReportError(UTL_ERR_INVALID_PIN, "Can not force current while pin is in voltage supply mode",
            *prMgr->GetCurrentPins(), NO_SITES, "Current", (FloatS)(forceI), "Range", (FloatS)(forceIRng), __FILE__, __LINE__);
          return false;
        }

        const int instPair(getPairedInstance(*piter));
        if (prConfigMode->GetCache(instPair) == VI_CONFIG_CONTINUOUS) {
          UTL_ReportError(UTL_ERR_INVALID_PIN, "Can not force current while Paired pin is in voltage supply mode",
            *prMgr->GetCurrentPins(), NO_SITES, "Current", (FloatS)(forceI), "Range", (FloatS)(forceIRng), __FILE__, __LINE__);
          return false;
        }

        // check ForceI & Range
        if (fabs(forceI) > fabs(forceIRng)) {
          UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE, "Force current out of range.",
            *piter, "Value", (FloatS)(forceI), "Range", (FloatS)(forceIRng), __FILE__, __LINE__);
          return false;
        }

        // check ClampMax & ClampMin
        if (clampMax <= clampMin) {
          UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE, "Max clamp can't be less or equal to Min clamp.",
            *piter, "Max Clamp", (FloatS)(clampMax), "Min Clamp", (FloatS)(clampMin), __FILE__, __LINE__);
          return false;
        }
      }

      break;
    }

    case UTL_VI_SET_VCLAMPS_TASK: {
      // Call this to check againt the pin type constraints:
      if (!prClampVMin->Validate(pins, val.Vclampmin))
        return false;
      if (!prClampVMax->Validate(pins, val.Vclampmax))
        return false;

      utl_IPinMLIter piter;
      utl_IRFloatM1DIter cmniter(val.Vclampmin, piter);
      utl_IRFloatM1DIter cmxiter(val.Vclampmax, piter);
      Cosmos::BitMask usedChannels;

      for (piter = pins.RBegin(); !piter.End(); --piter) {
        const int instance(piter->GetInstance());
        const Core::ResourceItem &rsrcItem(piter->GetTesterBusResourceItem());
        const int channelIndex(instance / NUM_RESOURCES_PER_CHANNEL_FPVI);

        if (!usedChannels[channelIndex]) {
          usedChannels += channelIndex;

          double clampMin = *cmniter;
          double clampMax = *cmxiter;

          const int stackMultiplier(channelGangMgrInst.getStackMultiplier(rsrcItem));

          if(!(val.IsCalledFromMclExecutive
            && fabs(clampMin / stackMultiplier + FPVI_FVRANGE_DEF ) < FLOAT_TOLLERANCE
            && fabs(clampMax / stackMultiplier - FPVI_FVRANGE_DEF ) < FLOAT_TOLLERANCE) &&
            !checkVClamps(clampMin, clampMax, channelGangMgrInst.getStackMultiplier(rsrcItem)))
          {
              UTL_ReportError (UTL_ERR_INVALID_PARAMETER, "FPVI: VClamps don't match any VRails region", *piter,
                "Vmin", FloatS( clampMin ), "Vmax", FloatS( clampMax ), __FILE__, __LINE__);
              return false;
          }

          const int instPair(getPairedInstance(*piter));
          if (prConfigMode->GetCache(instance) == VI_CONFIG_CONTINUOUS) {
            PinML thisPin = UTL_GetPinMLFromPgid((*piter).GetPgid());
            UTL_ReportError (UTL_ERR_INVALID_PARAMETER, "Can not set V clamps while pin is in voltage supply mode",
              thisPin, (*piter).GetSite(), "Vmax", (FloatS)(*cmxiter), "Vmin", (FloatS)(*cmniter), __FILE__, __LINE__);
            return false;
          }
          else if (prConfigMode->GetCache(instPair) == VI_CONFIG_CONTINUOUS) {
            const Core::ResourceItem& pairedRsrcItem(rsrcMgr->getResourceItem(rsrcItem.getRsrcNum() + (instPair - instance) / NUM_RESOURCES_PER_CHANNEL_FPVI));
            UTL_ReportError (UTL_ERR_INVALID_PARAMETER, "Can not set V clamps while Paired pin is in voltage supply mode",
              *piter, "Paired pin", StringS(pairedRsrcItem.getName().c_str()), __FILE__, __LINE__);
            return false;
          }
          if (clampMax <= clampMin) {
            UTL_ReportError (UTL_ERR_PARAMETER_OUT_OF_RANGE, "Vclamp: Vmax can't be less than or equal to Vmin", *piter,
              "Vmax", FloatS(clampMax), "Vmin", FloatS(clampMin), __FILE__, __LINE__);
            return false;
          }
        }
      }
      break;
    }
    default:
      UTL_ReportError (UTL_ERR_INVALID_PARAMETER, "Unsupported API (VI.Force/ForceI)", NO_SITES, UTL_VOID, __FILE__, __LINE__);
      return false;
  }
  return true;
}

void FPVI_PR_FORCEI_SETUP::forceISetup(const Core::ResourceItem &rItem, const Core::Resource &rsrc, const double iforce, const double irange, const int stackMultiplier, const int gangMultiplier, Core::Register &reg)
{
  const int instance(resourceMap.findInstance(rItem));
  TransientDetectHandler transientDetectHandler(prTransientDetectSetup, reg, rItem, instance, prChannelMode->GetCache(instance));  // ctor sets transient DACs to not detect alarms if needed

  prRailsVSetup->setPowerRailsMode(rsrc, false); // set Pulsed mode
  unsigned const chFmodeLdAc(CH_FMODE_LD | ((!prAmmeterCompensation->GetCache(instance)) ? CH_FMODE_AC_WE : (CH_FMODE_AC_WE | CH_FMODE_AC))); // TODO dashboard decision to leave ammeter conn here or in ammeter pr

  const bool isGang(ChannelGangMgr::isGanged(gangMultiplier));
  const bool isStack(ChannelGangMgr::isGanged(stackMultiplier));
  const bool isAnyGanged(isGang || isStack);
  StiQfviCalibration const &cal(GetCalibration(rItem.getSlotId())); // master and slaves are all in same slot
  int const masterChannel((instance / NUM_RESOURCES_PER_CHANNEL_FPVI) % NUM_CHANNELS_PER_BOARD_FPVI);
  if (!isAnyGanged) {
    RangeInfo const &rangeFI(getHwRange(irange, rangesFI));
    int const calIdx(rangeFI.calIdx);
    reg.setResource(rItem);
    reg.write(CH_FDAC, CH_FDAC_F_DATA & (d2uFDAC(iforce, cal.GetForceOffset(masterChannel, calIdx), cal.GetForceGain(masterChannel, calIdx), rangeFI.lsb) << CH_FDAC_F_DATA_OFFSET));
    reg.write(CH_FMODE, chFmodeLdAc | rangeFI.uval);
    prChannelMode->SetCache(instance, CURRENT_MODE);
    return;
  }

  const double chanRatio(channelRatio(gangMultiplier, stackMultiplier));
  const double chanForceI(iforce * chanRatio);
  int channel(masterChannel), inst(instance); // 0-based. Slave channels are always consecutive channels starting at masterChannel
  static RangeInfo const &rangef2p5v(rangesFV[RANGEFV_2p5V]);
  static int const rangef2p5vCalIdx(rangef2p5v.calIdx);
  static double const rangef2p5vLsb(rangef2p5v.lsb);
  static unsigned const rangef2p5vHw(rangef2p5v.uval);

  RangeInfo const &rangeFI(getHwRange(irange * chanRatio, rangesFI));
  int const calIdx(rangeFI.calIdx);

DO_TIME_CI(std::cout<<"FPVI_PR_FORCEI_SETUP::forceISetup"<<std::endl);

  for (Core::RsrcItemIter rItr(rsrc); !rItr.atEnd(); ++rItr, inst += NUM_RESOURCES_PER_CHANNEL_FPVI, ++channel) {
    const Core::ResourceItem& perRItem(rItr.getResourceItem());
    const bool isSlave(inst != instance);
    const CHANNEL_MODE channelMode(prChannelMode->GetCache(inst));
    reg.setResource(perRItem);
    CHANNEL_MODE mode;
    if (isSlave && isStack) {
      // This is to deal with the special situation for voltage stacking
      // Slave channels in FI mode need to force 0 Volts with current clamps opened up
      // to the current being forced on the master channel
      mode = VOLTAGE_MODE;

      prForceVSetup->clampISetup(perRItem, fabs(chanForceI), -fabs(chanForceI), prChannelForceV->GetCache(inst), FPVI_IRANGE_DEF, VI_CONFIG_PULSED, reg);

      if (isGang && channelMode != mode) {
        // handle when the last mode is FI & ganging mode
        // Force 0V, enable current sharing
        // nothing to do for bw freq
        reg.write(CH_GATE_OFF, (CH_GATE_OFF_IS_WE | CH_GATE_OFF_IS));
        const unsigned masterBit(masterChannel + 1);
        switch (channel) { //only write slave channels
        case 1: reg.write(RLY_I_SHARE, RLY_I_SHARE_CH2MSTR_WE | masterBit << RLY_I_SHARE_CH2MSTR_OFFSET); break;
        case 2: reg.write(RLY_I_SHARE, RLY_I_SHARE_CH3MSTR_WE | masterBit << RLY_I_SHARE_CH3MSTR_OFFSET); break;
        case 3: reg.write(RLY_I_SHARE, RLY_I_SHARE_CH4MSTR_WE | masterBit << RLY_I_SHARE_CH4MSTR_OFFSET); break;
        case 5: reg.write(RLY_I_SHARE, RLY_I_SHARE_CH6MSTR_WE | masterBit << RLY_I_SHARE_CH6MSTR_OFFSET); break;
        case 6: reg.write(RLY_I_SHARE, RLY_I_SHARE_CH7MSTR_WE | masterBit << RLY_I_SHARE_CH7MSTR_OFFSET); break;
        case 7: reg.write(RLY_I_SHARE, RLY_I_SHARE_CH8MSTR_WE | masterBit << RLY_I_SHARE_CH8MSTR_OFFSET); break;
        case 0: // can never be a slave channel
        case 4: // can never be a slave channel
        default:
          break;
        }
      }
      reg.write(CH_FDAC, CH_FDAC_F_DATA & (d2uFDAC(0.0, cal.GetForceOffset(channel, rangef2p5vCalIdx), cal.GetForceGain(channel, rangef2p5vCalIdx), rangef2p5vLsb) << CH_FDAC_F_DATA_OFFSET));
      reg.write(CH_FMODE, chFmodeLdAc | rangef2p5vHw);
    } 
    else {
      mode = CURRENT_MODE;

      if (isGang && channelMode != mode) {
        // handle when the last mode is FI & ganging mode
        reg.write(CH_FDAC, CH_FDAC_F_DATA & (d2uFDAC(0.0, cal.GetForceOffset(channel, rangef2p5vCalIdx), cal.GetForceGain(channel, rangef2p5vCalIdx), rangef2p5vLsb) << CH_FDAC_F_DATA_OFFSET));
        reg.write(CH_FMODE, chFmodeLdAc | rangef2p5vHw);

        // disable current sharing
        reg.write(CH_GATE_OFF, CH_GATE_OFF_IS_WE);
        switch (channel) {
        case 1: reg.write(RLY_I_SHARE, RLY_I_SHARE_CH2MSTR_WE); break;
        case 2: reg.write(RLY_I_SHARE, RLY_I_SHARE_CH3MSTR_WE); break;
        case 3: reg.write(RLY_I_SHARE, RLY_I_SHARE_CH4MSTR_WE); break;
        case 4: reg.write(RLY_I_SHARE, RLY_I_SHARE_CH5MSTR_WE); break; // TODO why clear if was never set?
        case 5: reg.write(RLY_I_SHARE, RLY_I_SHARE_CH6MSTR_WE); break;
        case 6: reg.write(RLY_I_SHARE, RLY_I_SHARE_CH7MSTR_WE); break;
        case 7: reg.write(RLY_I_SHARE, RLY_I_SHARE_CH8MSTR_WE); break;
        case 0: // can never be a slave channel
        default:
          break;
        }
      }
      reg.write(CH_FDAC, CH_FDAC_F_DATA & (d2uFDAC(chanForceI, cal.GetForceOffset(channel, calIdx), cal.GetForceGain(channel, calIdx), rangeFI.lsb) << CH_FDAC_F_DATA_OFFSET));
      reg.write(CH_FMODE, chFmodeLdAc | rangeFI.uval);
    }

    if (isSlave)
      reg.write(CH_CSR, CH_CSR_LOAD_DAC); //load channel

    prChannelMode->SetCache(inst, mode);
  }
  // transientDetectHandler dtor re-enables Transient Detect
}

void FPVI_PR_FORCEI_SETUP::Write(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value)
{
  DO_PROFILE(Profiler profiler("FPVI_PR_FORCEI_SETUP::Write"));
  const UTL_VI_FORCEI_SETUP_STRUCT& val(static_cast<const UTL_VI_FORCEI_SETUP_STRUCT&>(value));

  Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
  Core::Register &reg(hwc.getRegister());

  switch (val.Task) {
    case  UTL_VI_FORCEI_TASK:
    {
      utl_IPinMLIter piter;
      utl_IRFloatM1DIter fiIter(val.Iforce, piter);
      bool isAnyGanged(!channelGangMgrInst.isNotGangedAtAll());

      for (piter = pins.Begin(); !piter.End(); ++piter) {
        const Core::ResourceItem &rsrcItem(piter->GetTesterBusResourceItem());
        if(isAnyGanged && !channelGangMgrInst.isMaster(rsrcItem)){ // TODO: fpvix only reports an error if channels are ganged, but not when stacked
          UTL_ReportError (UTL_ERR_INVALID_PIN, "Slave channel can't be used for Force API in ganging mode",
            *prMgr->GetCurrentPins(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
          continue;
        }
        
        const int instance = piter->GetInstance();
        const double gangMultiplier(channelGangMgrInst.getGangMultiplier(rsrcItem));
        const double iforce = *fiIter;
        const double irange = getActualRange(iforce, gangMultiplier, rangesFI);
        // Set clamps
        const double clampMin = prClampVMin->GetCache(instance);
        const double clampMax = prClampVMax->GetCache(instance);

        int stackMultiplier(1);
        Core::Resource rsrc;
        if (channelGangMgrInst.isGanged(rsrcItem)) {
          channelGangMgrInst.expandRsrc(rsrc, rsrcItem);
          stackMultiplier = channelGangMgrInst.getStackMultiplier(rsrcItem);
        }
        else {
          rsrc += rsrcItem;
        }

        const double perChannelClampVMax(clampMax/stackMultiplier);
        const double perChannelClampVMin(clampMin/stackMultiplier);
        const bool isRailSwitchNeeded(!prRailsMode->IsRedundant(instance, getDesiredRailsMode(perChannelClampVMin, perChannelClampVMax)));
        if(!prForceI->IsRedundant(instance, iforce) || !prForceIRange->IsRedundant (instance, irange) || prForceType->GetCache(instance) != VI_FORCE_I || isRailSwitchNeeded) {
          if(!prPerChannelClampVMax->IsRedundant(instance, perChannelClampVMax) || !prPerChannelClampVMin->IsRedundant(instance, perChannelClampVMin) || prForceType->GetCache(instance) != VI_FORCE_I || isRailSwitchNeeded) {
            clampVSetup(rsrcItem, rsrc, perChannelClampVMax, perChannelClampVMin, reg);
            prPerChannelClampVMax->SetCache(instance, perChannelClampVMax);
            prPerChannelClampVMin->SetCache(instance, perChannelClampVMin);
          }

          // Set force current
          forceISetup(rsrcItem, rsrc, iforce, irange, stackMultiplier, gangMultiplier, reg);

          prForceI->SetCache(instance, iforce);
          prForceIRange->SetCache(instance, irange);
          prMeasureIRange->SetCache(instance, irange);
          prForceType->SetCache(instance, VI_FORCE_I);
          prConfigMode->SetCache(instance, VI_CONFIG_PULSED);
        }
      }
      break;
    }

    case UTL_VI_FORCEI_WITH_RANGE_TASK:
    {
      utl_IPinMLIter piter;
      utl_IRFloatM1DIter fiIter(val.Iforce, piter);
      utl_IRFloatM1DIter frIter(val.Irange, piter);
      bool isAnyGanged(!channelGangMgrInst.isNotGangedAtAll());

      for (piter = pins.Begin(); !piter.End(); ++piter) {
        const Core::ResourceItem &rsrcItem(piter->GetTesterBusResourceItem());
        if(isAnyGanged && !channelGangMgrInst.isMaster(rsrcItem)){ // TODO: fpvix only reports an error if channels are ganged, but not when stacked
          UTL_ReportError (UTL_ERR_INVALID_PIN, "Slave channel can't be used for Force API in ganging mode",
            *prMgr->GetCurrentPins(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
          continue;
        }
        
        const int instance = piter->GetInstance();
        const double gangMultiplier(channelGangMgrInst.getGangMultiplier(rsrcItem));
        const double iforce = *fiIter;
        const double irange = getActualRange(*frIter, gangMultiplier, rangesFI);
        // Set clamps
        const double clampMin = prClampVMin->GetCache(instance);
        const double clampMax = prClampVMax->GetCache(instance);

        int stackMultiplier(1);
        Core::Resource rsrc;
        if (channelGangMgrInst.isGanged(rsrcItem)) {
          channelGangMgrInst.expandRsrc(rsrc, rsrcItem);
          stackMultiplier = channelGangMgrInst.getStackMultiplier(rsrcItem);
        }
        else {
          rsrc += rsrcItem;
        }

        const double perChannelClampVMax(clampMax/stackMultiplier);
        const double perChannelClampVMin(clampMin/stackMultiplier);
        const bool isRailSwitchNeeded(!prRailsMode->IsRedundant(instance, getDesiredRailsMode(perChannelClampVMin, perChannelClampVMax)));
        if(!prForceI->IsRedundant(instance, iforce) || !prForceIRange->IsRedundant (instance, irange) || prForceType->GetCache(instance) != VI_FORCE_I || isRailSwitchNeeded) {
          if(!prPerChannelClampVMax->IsRedundant(instance, perChannelClampVMax) || !prPerChannelClampVMin->IsRedundant(instance, perChannelClampVMin) || prForceType->GetCache(instance) != VI_FORCE_I || isRailSwitchNeeded) {
            clampVSetup(rsrcItem, rsrc, perChannelClampVMax, perChannelClampVMin, reg);
            prPerChannelClampVMax->SetCache(instance, perChannelClampVMax);
            prPerChannelClampVMin->SetCache(instance, perChannelClampVMin);
          }

          // Set force current
          forceISetup(rsrcItem, rsrc, iforce, irange, stackMultiplier, gangMultiplier, reg);

          prForceI->SetCache(instance, iforce);
          prForceIRange->SetCache(instance, irange);
          prMeasureIRange->SetCache(instance, irange);
          prForceType->SetCache(instance, VI_FORCE_I);
          prConfigMode->SetCache(instance, VI_CONFIG_PULSED);
        }
      }
      break;
    }

    case UTL_VI_FORCEI_WITH_CLAMPS_TASK:
    {
      utl_IPinMLIter piter;
      utl_IRFloatM1DIter fiIter(val.Iforce, piter);
      utl_IRFloatM1DIter frIter(val.Irange, piter);
      utl_IRFloatM1DIter cminiter(val.Vclampmin, piter);
      utl_IRFloatM1DIter cmaxiter(val.Vclampmax, piter);
      bool isAnyGanged(!channelGangMgrInst.isNotGangedAtAll());

      for (piter = pins.Begin(); !piter.End(); ++piter) {
        const Core::ResourceItem &rsrcItem(piter->GetTesterBusResourceItem());
        if(isAnyGanged && !channelGangMgrInst.isMaster(rsrcItem)){ // TODO: fpvix only reports an error if channels are ganged, but not when stacked
          UTL_ReportError (UTL_ERR_INVALID_PIN, "Slave channel can't be used for Force API in ganging mode",
            *prMgr->GetCurrentPins(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
          continue;
        }
        setForceIWithVClamps(*piter, *fiIter, *frIter, *cminiter, *cmaxiter, val.IsCalledFromMclExecutive, reg);
      }
      break;
    }

    case UTL_VI_SET_VCLAMPS_TASK: {
      utl_IPinMLIter  piter;
      utl_IRFloatM1DIter cmniter (val.Vclampmin, piter);
      utl_IRFloatM1DIter cmxiter (val.Vclampmax, piter);
      
      for (piter = pins.Begin(); !piter.End(); ++piter) {
        const int instance(piter->GetInstance());
        const Core::ResourceItem &rsrcItem(piter->GetTesterBusResourceItem());
        const bool isGanged(channelGangMgrInst.isGanged(rsrcItem));

        if(!channelGangMgrInst.isMaster(rsrcItem)) { // TODO: fpvix only reports an error if channels are ganged, but not when stacked
          UTL_ReportError (UTL_ERR_GENERIC_WARNING, "non-master channel can't be used for SetClamp API in ganging mode",
            *piter, UTL_VOID, __FILE__, __LINE__);
          continue;
        }

        double clampMin = *cmniter;
        double clampMax = *cmxiter;

        const int stackMultiplier(channelGangMgrInst.getStackMultiplier(rsrcItem));
        //SPR 145059
        if( val.IsCalledFromMclExecutive
          && fabs(clampMin / stackMultiplier + FPVI_FVRANGE_DEF ) < FLOAT_TOLLERANCE
          && fabs(clampMax / stackMultiplier - FPVI_FVRANGE_DEF ) < FLOAT_TOLLERANCE)
          switch (prRailsMode->GetCache(instance)) {
            case VI_RAILS_POSITIVE:
              clampMin = FPVI_RAILSV_POS_MIN * stackMultiplier;
              clampMax = FPVI_RAILSV_POS_MAX * stackMultiplier;
              break;
            case VI_RAILS_NEGATIVE:
              clampMin = FPVI_RAILSV_NEG_MIN * stackMultiplier;
              clampMax = FPVI_RAILSV_NEG_MAX * stackMultiplier;
              break;
            case VI_RAILS_BALANCED:
              clampMin = FPVI_RAILSV_BAL_MIN * stackMultiplier;
              clampMax = FPVI_RAILSV_BAL_MAX * stackMultiplier;
              break;
            default:
              break;
          }

        if (prForceType->GetCache(instance) != VI_FORCE_I){
          prClampVMin->SetCache(instance, clampMin);
          prClampVMax->SetCache(instance, clampMax);
        } else if (!prClampVMin->IsRedundant (instance, clampMin) || !prClampVMax->IsRedundant (instance, clampMax)) {
          Core::Resource rsrc;
          channelGangMgrInst.expandRsrc(rsrc, rsrcItem);

          //set rails
          if (prRailsAutoEnabled->GetCache(instance))
            prRailsVSetup->setPowerRailsVoltage(rsrcItem, rsrc, clampMin, clampMax);

          //set Clamps
          double vRange(prMeasureVRange->GetCache(instance));
          const double clampMinCache(*cmniter);
          const double clampMaxCache(*cmxiter);
DO_TIME_CI(Cosmos::CpuTickTime tsBegin);
          if (isGanged){
            reg.setResource(rsrc);

            vRange /= stackMultiplier;
            clampMax /= stackMultiplier;
            clampMin /= stackMultiplier;
          }else{
            reg.setResource(rsrcItem);
          }
          prPerChannelClampVMax->SetCache(instance, clampMax);
          prPerChannelClampVMin->SetCache(instance, clampMin);
DO_TIME_CI(Cosmos::CpuTickTime tsSetRsrc);
          reg.write(CH_CDAC,              d2uCDAC(-clampMin, rangeC60V)); // minClamp must be written first
DO_TIME_CI(Cosmos::CpuTickTime tsCmin);
          reg.write(CH_CDAC, CH_CDAC_R1 | d2uCDAC( clampMax, rangeC60V));
DO_TIME_CI(Cosmos::CpuTickTime tsCmax);
          reg.write(CH_FMODE, CH_FMODE_LD);
DO_TIME_CI(Cosmos::CpuTickTime tsFmode;
           std::cout<<"FPVI_PR_FORCEI_SETUP::Write SET_VCLAMPS_TASK, rtem,"<<rsrcItem<<", ustotal,"<<(tsFmode.time(tsBegin)*1e6)
                    <<", ussetRsrc,"<<(tsSetRsrc.time(tsBegin)*1e6)<<", uswrCmin,"<<(tsCmin.time(tsSetRsrc)*1e6)<<", usWrCmax,"<<(tsCmax.time(tsCmin)*1e6)<<", uswrFmode,"<<(tsFmode.time(tsCmax)*1e6)<<std::endl);

          prClampVMin->SetCache(instance, clampMinCache);
          prClampVMax->SetCache(instance, clampMaxCache);
        } // redundant
      } // pin loop
      break;
    }
    default:
      break; //This case will bever be reached. Validate will report an error first
  }
}

void FPVI_PR_FORCEI_SETUP::setForceIWithVClamps(const utl_PinSRec& pinSRec, const double iForce, const double iRange, double clampMin, double clampMax, const bool isCalledFromMclExecutive, Core::Register &reg)
{
  const int instance = pinSRec.GetInstance();
  const Core::ResourceItem &rsrcItem(pinSRec.GetTesterBusResourceItem());
  const int stackMultiplier(channelGangMgrInst.getStackMultiplier(rsrcItem));
  //SPR 145059
  if( isCalledFromMclExecutive
    && fabs(clampMin / stackMultiplier + FPVI_FVRANGE_DEF ) < FLOAT_TOLLERANCE
    && fabs(clampMax / stackMultiplier - FPVI_FVRANGE_DEF ) < FLOAT_TOLLERANCE)
    switch (prRailsMode->GetCache(instance)) {
      case VI_RAILS_POSITIVE:
        clampMin = FPVI_RAILSV_POS_MIN * stackMultiplier;
        clampMax = FPVI_RAILSV_POS_MAX * stackMultiplier;
        break;
      case VI_RAILS_NEGATIVE:
        clampMin = FPVI_RAILSV_NEG_MIN * stackMultiplier;
        clampMax = FPVI_RAILSV_NEG_MAX * stackMultiplier;
        break;
      case VI_RAILS_BALANCED:
        clampMin = FPVI_RAILSV_BAL_MIN * stackMultiplier;
        clampMax = FPVI_RAILSV_BAL_MAX * stackMultiplier;
        break;
      default:
        break;
  }
  
  const double gangMultiplier(channelGangMgrInst.getGangMultiplier(rsrcItem));
  const double irange = getActualRange(iRange, gangMultiplier, rangesFI);
  const double perChannelClampVMax(clampMax/stackMultiplier);
  const double perChannelClampVMin(clampMin/stackMultiplier);
  const bool isRailSwitchNeeded(!prRailsMode->IsRedundant(instance, getDesiredRailsMode(perChannelClampVMin, perChannelClampVMax)));
  if (!prForceI->IsRedundant(instance, iForce) || !prForceIRange->IsRedundant (instance, irange) || prForceType->GetCache(instance) != VI_FORCE_I || !prClampVMin->IsRedundant(instance, clampMin) || !prClampVMax->IsRedundant(instance, clampMax) || isRailSwitchNeeded) {
    Core::Resource rsrc;
    if (channelGangMgrInst.isGanged(rsrcItem)) {
      channelGangMgrInst.expandRsrc(rsrc, rsrcItem);
    }
    else {
      rsrc += rsrcItem;
    }

    if(!prPerChannelClampVMax->IsRedundant(instance, perChannelClampVMax) || !prPerChannelClampVMin->IsRedundant(instance, perChannelClampVMin) || prForceType->GetCache(instance) != VI_FORCE_I || isRailSwitchNeeded) {
      clampVSetup(rsrcItem, rsrc, perChannelClampVMax, perChannelClampVMin, reg);
      prPerChannelClampVMax->SetCache(instance, perChannelClampVMax);
      prPerChannelClampVMin->SetCache(instance, perChannelClampVMin);
    }

    // Set force current
    forceISetup(rsrcItem, rsrc, iForce, irange, stackMultiplier, gangMultiplier, reg);

    prForceI->SetCache(instance, iForce);
    prForceIRange->SetCache(instance, irange);
    prMeasureIRange->SetCache(instance, irange);
    prForceType->SetCache(instance, VI_FORCE_I);
    prClampVMax->SetCache(instance, clampMax);
    prClampVMin->SetCache(instance, clampMin);
    prConfigMode->SetCache(instance, VI_CONFIG_PULSED);
  }
}

void FPVI_PR_FORCEI_SETUP::setProperties(FPVI_PR_CONFIG_MODE *lprConfigMode,
                                          FPVI_PR_CLAMP_MIN *lprClampVMin,
                                          FPVI_PR_CLAMP_MAX *lprClampVMax,
                                          FPVI_PR_CLAMP_MIN *lprClampIMin,
                                          FPVI_PR_CLAMP_MAX *lprClampIMax,
                                          FPVI_PR_FORCE_TYPE *lprForceType,
                                          FPVI_PR_FLOAT_MUX_PM1D *lprForceI,
                                          FPVI_PR_FLOAT_MUX_PM1D *lprForceIRange,
                                          FPVI_PR_CHANNEL_MODE *lprChannelMode,
                                          FPVI_PR_FLOAT_MUX_PM1D *lprMeasureVRange,
                                          FPVI_PR_FLOAT_MUX_PM1D *lprMeasureIRange,
                                          UTL_PROPERTY_BOOL_MUX_PM1D *lprRailsAutoEnabled,
                                          FPVI_PR_AMMETER_COMPENSATION *lprAmmeterCompensation,
                                          FPVI_PR_TRANSIENTDETECT_SETUP *lprTransientDetectSetup,
                                          FPVI_PR_RAILS_MODE *lprRailsMode,
                                          FPVI_PR_RAILSV_SETUP *lprRailsVSetup,
                                          UTL_PROPERTY_FLOAT_MUX_PM1D *lprChannelForceV,
                                          FPVI_PR_FORCEV_SETUP *lprForceVSetup,
                                          UTL_PROPERTY_FLOAT_MUX_PM1D *lprPerChannelClampVMax,
                                          UTL_PROPERTY_FLOAT_MUX_PM1D *lprPerChannelClampVMin)
{
  prConfigMode = lprConfigMode;
  prClampVMin = lprClampVMin;
  prClampVMax = lprClampVMax;
  prClampIMin = lprClampIMin;
  prClampIMax = lprClampIMax;
  prForceType = lprForceType;
  prForceI = lprForceI;
  prForceIRange = lprForceIRange;
  prChannelMode= lprChannelMode;
  prMeasureVRange = lprMeasureVRange;
  prMeasureIRange = lprMeasureIRange;
  prRailsAutoEnabled = lprRailsAutoEnabled;
  prAmmeterCompensation = lprAmmeterCompensation;
  prTransientDetectSetup = lprTransientDetectSetup;
  prRailsMode = lprRailsMode;
  prRailsVSetup = lprRailsVSetup;
  prChannelForceV = lprChannelForceV;
  prForceVSetup = lprForceVSetup;
  prPerChannelClampVMax = lprPerChannelClampVMax;
  prPerChannelClampVMin = lprPerChannelClampVMin;
}

FPVI_PR_MEASURE_METHOD::FPVI_PR_MEASURE_METHOD(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION description, MEASURE_METHOD init, std::vector<MEASURE_METHOD> constraints) :
  UTL_PROPERTY_ENUM_S<MEASURE_METHOD>(propertyId, description, init)
{
  for (const auto& constraint : constraints)
    AddConstraint(constraint);
}

FPVI_PR_MEASURE_INITIALIZE::FPVI_PR_MEASURE_INITIALIZE(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION description) :
  UTL_PROPERTY_INT_PINML(propertyId, description),
  prForceIRange(nullptr),
  prInvalidMeasureValue(nullptr),
  prMeasureVRange(nullptr),
  prMeasureIRange(nullptr),
  prMeasureSamples(nullptr),
  prMeasureDelay(nullptr),
  prMeasureType(nullptr),
  prMeasureFilterType(nullptr)
{
}

bool FPVI_PR_MEASURE_INITIALIZE::Validate(const utl_IPinML& pins, int const &value) const
{
  bool ret(true);
  utl_IPinMLIter pinItr;
  Cosmos::BitMask usedChannels;

  for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
    const utl_PinSRec& pinSRec(*pinItr);
    const int instance(pinSRec.GetInstance());
    const int channelIndex(instance / NUM_RESOURCES_PER_CHANNEL_FPVI);

    // initialize channel based properties 
    if (!usedChannels[channelIndex]) {
      const Core::ResourceItem& rsrcItem(pinSRec.GetTesterBusResourceItem());
      if (!channelGangMgrInst.isMaster(rsrcItem)) {
        UTL_ReportError(UTL_ERR_INVALID_PIN, 
                        "It is not allowed to initialize measure non-master pin, there is at least one non-master pin inside.",
                        *prMgr->GetCurrentPins(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
        ret &= false;
      }
    }
  }

  return ret;
}

void FPVI_PR_MEASURE_INITIALIZE::Write(utl_IPinML const &pins, int const &value)
{
  // This statement initializes the measure setup with the default values as follows:
  //   [x] Number of samples - 1
  //   [x] Inter-sample delay - set to the instrument minimum delay
  //   [x] Number of averages per sample - minimum value
  //         => not support VI.SetSamplesAverageCount
  //   [x] Measure filter type - VI_FILTER_LOW_PASS (update as exception on API doc)
  //   [x] Measure range - maximum open
  //   [x] Invalid measure value - UTL_FAIL_VALUE
  //   [x] Measure Trigger Delay - minimum constraint value.
  //         => not support VI.SetMeasureTriggerDelay
  //   [+] (FPVI) Clear measure error

  struct InstanceValue {
    int instance;
    double range;
  };

  utl_IPinMLIter pinIter;
  Cosmos::BitMask usedChannels;
  Core::Resource rsrc;
  std::vector<InstanceValue> instanceValues;
  std::vector<InstanceValue> instanceIRanges;
  ClampIHelper clampI(prChannelMode, prChannelForceV);

  for (pinIter = pins.RBegin(); !pinIter.End(); --pinIter) {
    const utl_PinSRec& pinSRec(*pinIter);
    const int instance = pinSRec.GetInstance();
    const int channelIndex(instance / NUM_RESOURCES_PER_CHANNEL_FPVI);

    if (!usedChannels[channelIndex]) {
      const Core::ResourceItem &rsrcItem(pinSRec.GetTesterBusResourceItem());
      rsrc += rsrcItem;

      if (channelGangMgrInst.isNotGangedAtAll()) {
        usedChannels += channelIndex;
        instanceValues.push_back({instance, FPVI_MVRANGE_DEF});
      }
      else {
        Core::Resource expandedRsrc;
        channelGangMgrInst.expandRsrc(expandedRsrc, rsrcItem);

        for (Core::RsrcItemIter rsrcItr(expandedRsrc); !rsrcItr.atEnd(); ++rsrcItr) {
          const Core::ResourceItem &expRsrcItem(rsrcItr.getResourceItem());
          const int expandedInst = resourceMap.findInstance(expRsrcItem);

          usedChannels += (expandedInst / NUM_RESOURCES_PER_CHANNEL_FPVI);
          instanceValues.push_back({expandedInst, FPVI_MVRANGE_DEF * channelGangMgrInst.getStackMultiplier(expRsrcItem)});

          rsrc += expRsrcItem;
        }
      }

      double iRangeGanged = FPVI_CURRENT_MAX * channelGangMgrInst.getGangMultiplier(rsrcItem);
      // Ignore the range in FI mode and update it in FV mode if not redundant
      if (prForceType->GetCache(instance) == VI_FORCE_V && 
          !prMeasureIRange->IsRedundant(instance, iRangeGanged)) {
        double clampIMin(prClampIMin->GetCache(instance));
        double clampIMax(prClampIMax->GetCache(instance));
        prForceVSetup->trimClampsToRange(clampIMax, clampIMin, iRangeGanged);
        clampI.getClampRegValuesForGanged(pinSRec, clampIMax, clampIMin, iRangeGanged, prConfigMode->GetCache(instance));

        instanceIRanges.push_back({instance, iRangeGanged});
      }
    }
  }

  Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
  Core::Register &reg(hwc.getRegister());

DO_TIME_CI(std::cout<<"FPVI_PR_MEASURE_INITIALIZE::Write"<<std::endl);
  clampI.writeClampRegValues(reg);
  for (Core::SegmentRsrcIter segItr(rsrc); !segItr.atEnd(); ++segItr) {
    reg.setResource(*segItr);

    // reg.write(CH_FMODE, CH_FMODE_I_RANGE_WE); // default MIRange(5.0A)
    reg.write(CH_GATE_OFF, CH_GATE_OFF_MEAS_TYPE_SEL_WE); // VI_MEASURE_V
    reg.write(CH_MMODE, rangesMV[RANGEMV_60V].uval |
                        (CH_MMODE_FILTER_DIR_WE | CH_MMODE_FILTER_DIR_WE_RESET)); // VI_FILTER_LOW_PASS, filter in

    // no need to wait for SET_MEASURE_DELAY since not immediately followed by MeasureSetup()
    // Qfvi->ClearSampleMemory(slot, channel);
    reg.write(CH_CSR1, CH_CSR1_SAMPLE_ST | CH_CSR1_MEAS_ERR_CLR << CH_CSR1_MEAS_ERR_OFFSET); // pluse clear
    reg.write(CH_CSR, CH_CSR_FIFO_RST); // FIFO reset
  }

  for (const auto instanceValue : instanceValues) {
    const int instance = instanceValue.instance;
    prInvalidMeasureValue->SetCache(instance, UTL_FAIL_VALUE);
    prMeasureVRange->SetCache(instance, instanceValue.range); // init MVRange
    prMeasureVRangeHw->SetCache(instance, instanceValue.range); // init MVRange for HW
    prMeasureSamples->SetCache(instance, FPVI_MEASURE_SAMPLES_DEF);
    prMeasureDelay->SetCache(instance, FPVI_SAMPLE_PERIOD_DEF);
    prMeasureType->SetCache(instance, VI_MEASURE_V);
    prMeasureFilterType->SetCache(instance, VI_FILTER_LOW_PASS);
  }

  for (const auto instanceIRange : instanceIRanges) { // MIRange = FIRange
    prForceIRange->SetCache(instanceIRange.instance, instanceIRange.range);
    prMeasureIRange->SetCache(instanceIRange.instance, instanceIRange.range);
  }
}

void FPVI_PR_MEASURE_INITIALIZE::setProperties(FPVI_PR_CONFIG_MODE *lprConfigMode,
                                               FPVI_PR_CHANNEL_MODE *lprChannelMode,
                                               UTL_PROPERTY_FLOAT_MUX_PM1D *lprChannelForceV,
                                               FPVI_PR_FORCEV_SETUP *lprForceVSetup,
                                               FPVI_PR_FLOAT_MUX_PM1D *lprForceIRange,
                                               UTL_PROPERTY_FLOAT_MUX_PM1D *lprInvalidMeasureValue,
                                               FPVI_PR_FLOAT_MUX_PM1D *lprMeasureVRange,
                                               UTL_PROPERTY_FLOAT_MUX_PM1D *lprMeasureVRangeHw,
                                               FPVI_PR_FLOAT_MUX_PM1D *lprMeasureIRange,
                                               FPVI_PR_UNSIGNED_MUX_PM1D *lprMeasureSamples,
                                               FPVI_PR_FLOAT_MUX_PM1D *lprMeasureDelay,
                                               FPVI_PR_MEASURE_TYPE *lprMeasureType,
                                               FPVI_PR_MEASURE_FILTER_TYPE *lprMeasureFilterType,
                                               FPVI_PR_FORCE_TYPE const *lprForceType,
                                               FPVI_PR_CLAMP_MIN const *lprClampIMin,
                                               FPVI_PR_CLAMP_MAX const *lprClampIMax)
{
  prConfigMode = lprConfigMode;
  prChannelMode = lprChannelMode;
  prChannelForceV = lprChannelForceV;
  prForceVSetup = lprForceVSetup;
  prForceIRange = lprForceIRange;
  prInvalidMeasureValue = lprInvalidMeasureValue;
  prMeasureVRange = lprMeasureVRange;
  prMeasureVRangeHw = lprMeasureVRangeHw;
  prMeasureIRange = lprMeasureIRange;
  prMeasureSamples = lprMeasureSamples;
  prMeasureDelay = lprMeasureDelay;
  prMeasureType = lprMeasureType;
  prMeasureFilterType = lprMeasureFilterType;
  prForceType = lprForceType;
  prClampIMin = lprClampIMin;
  prClampIMax = lprClampIMax;
}

bool FPVI_PR_MEASURE_CLEAR::Validate(const utl_IPinML& pins, int const &value) const
{
  bool ret(true);
  if (!channelGangMgrInst.isAllMasterPins(pins)) {
    UTL_ReportError(UTL_ERR_INVALID_PIN,
                    "It is not allowed to clear measure non-master pin, there is at least one non-master pin inside.",
                    *prMgr->GetCurrentPins(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
    return false;
  }

  return ret;
}

void FPVI_PR_MEASURE_CLEAR::Write(utl_IPinML const &pins, int const &value)
{
  DO_PROFILE(Profiler profiler("FPVI_PR_MEASURE_CLEAR::Write"));

  // verified all pins are master pins
  Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
  Core::Register &reg(hwc.getRegister());
  Core::Resource rsrc;

  channelGangMgrInst.expandRsrc(rsrc, pins.GetFilteredTesterBusResource());
  for (Core::SegmentRsrcIter segItr(rsrc); !segItr.atEnd(); ++segItr) {
    reg.setResource(*segItr);
    reg.write(CH_CSR1, CH_CSR1_SAMPLE_ST | CH_CSR1_MEAS_ERR_CLR << CH_CSR1_MEAS_ERR_OFFSET);
    reg.write(CH_CSR, CH_CSR_FIFO_RST); // reset FIFO and clear fifo_smpl_cnt
  }
  for (utl_IPinMLIter pIter(pins.Begin()); !pIter.End(); ++pIter){
    prMeasureSetup->clearMeasureTags(pIter->GetInstance());
  }
}

void FPVI_PR_READ_MEASURE_COUNT::Read(const utl_IPinML& pins, UnsignedM1D& value)
{
  DO_PROFILE(Profiler p("FPVI_PR_READ_MEASURE_COUNT::Read"));
  if (!channelGangMgrInst.isAllMasterPins(pins)) {
      UTL_ReportError(UTL_ERR_INVALID_PIN,
                      "It is not allowed to read measure count while the pin is non-master, there is at least one non-master pin inside.",
                      *prMgr->GetCurrentPins(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
    return;
  }

  // no wait, just return actual count

  utl_IPinMLIter pinItr(pins.Begin());
  utl_IRWUnsignedM1DIter vItr(value, pinItr);
  Core::HWContext& hwc(Core::HWContext::getCurrentThreadHWContext());
  Core::Register &reg(hwc.getRegister());
  std::unordered_map<int, unsigned> measureCountMap; // channelIndex, measureCount
  for (; !pinItr.End(); ++pinItr) {
    const utl_PinSRec& pinSRec(*pinItr);
    const int channelIndex(pinSRec.GetInstance() / NUM_RESOURCES_PER_CHANNEL_FPVI);
    const Core::ResourceItem& rItem(pinSRec.GetTesterBusResourceItem());
    auto measCountItr(measureCountMap.find(channelIndex));
    if (measCountItr != measureCountMap.end()) {
      *vItr = measCountItr->second;
    }
    else {
      reg.setResource(rItem);
      unsigned int count(FIFO_SMPL_CNT_FIFO_CNT & (reg.read(FIFO_SMPL_CNT) << FIFO_SMPL_CNT_FIFO_CNT_OFFSET));
      *vItr = count;
      measureCountMap[channelIndex] = count;      
    }
  }
}

FPVI_PR_READ_MEASURE_AVERAGE::FPVI_PR_READ_MEASURE_AVERAGE(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION description, int numRsrcPerBucket, double init) :
  UTL_PROPERTY_FLOAT_PM1D(propertyId, description, numRsrcPerBucket, init),
  prMeasureVRange(nullptr),
  prMeasureIRange(nullptr),
  prMeasureSamples(nullptr),
  prMeasureSetup(nullptr),
  prReadMeasureCount(nullptr),
  prInvalidMeasureValue(nullptr),
  prMeasureType(nullptr),
  prTimeout(nullptr)
{
}

void FPVI_PR_READ_MEASURE_AVERAGE::setProperties(FPVI_PR_FLOAT_MUX_PM1D *lprMeasureVRange,
                                                 FPVI_PR_FLOAT_MUX_PM1D *lprMeasureIRange,
                                                 FPVI_PR_UNSIGNED_MUX_PM1D *lprMeasureSamples,
                                                 FPVI_PR_MEASURE_SETUP *lprMeasureSetup,
                                                 FPVI_PR_READ_MEASURE_COUNT *lprReadMeasureCount,
                                                 UTL_PROPERTY_FLOAT_MUX_PM1D *lprInvalidMeasureValue,
                                                 FPVI_PR_MEASURE_TYPE *lprMeasureType,
                                                 FPVI_PR_TIMEOUT *lprTimeout)
{
  prMeasureVRange = lprMeasureVRange;
  prMeasureIRange = lprMeasureIRange;
  prMeasureSamples = lprMeasureSamples;
  prMeasureSetup = lprMeasureSetup;
  prReadMeasureCount = lprReadMeasureCount;
  prInvalidMeasureValue = lprInvalidMeasureValue;
  prMeasureType = lprMeasureType;
  prTimeout = lprTimeout;
}

void FPVI_PR_READ_MEASURE_AVERAGE::Read(const utl_IPinML& pins, FloatM1D& value)
{
  DO_PROFILE(Profiler p("FPVI_PR_READ_MEASURE_AVERAGE::Read"));

  Core::Resource rsrc;
  channelGangMgrInst.expandRsrc(rsrc, pins.GetFilteredTesterBusResource());
  Core::HWContext& hwc(Core::HWContext::getCurrentThreadHWContext());
  Core::Resource timeoutRsrc;
  {
    Core::HWContext::ResourcePusher push(hwc, rsrc);
    timeoutRsrc = waitForAdcBusy(hwc, prTimeout->GetCache() * 1.0e6);
  }
  std::unordered_map<int, double> resultMapPerCh; // (channelNumPerSystem, measured value)
  std::unordered_map<int, unsigned long> accumulatedResultMapPerCh; // (channelNumPerSystem, accumulated value)
  utl_IPinMLIter pinItr;
  utl_IRWFloatM1DIter resultItr(value, pinItr);

  Core::Register& reg(hwc.getRegister());
  auto readAndFillData = [&] (const utl_IPinMLIter& pinItr) {
    const utl_PinSRec& pinSRec(*pinItr);
    const int instance(pinSRec.GetInstance());
    const int channelIndex(instance / NUM_RESOURCES_PER_CHANNEL_FPVI);

    const auto resultPerChItr(resultMapPerCh.find(channelIndex));
    if (resultPerChItr != resultMapPerCh.end()) {
      *resultItr = prInvalidMeasureValue->GetCache(instance);
    } else {
      const Core::ResourceItem& masterItem(pinSRec.GetTesterBusResourceItem());
      const MeasTagItr tagItr{prMeasureSetup->getMeasureTagItr(instance)};
      const MeasTag *measInfo{prMeasureSetup->getNextMeasureTag(tagItr)};
      const bool hasMeasTag(measInfo != nullptr);
      const VI_MEASURE_TYPE measType((hasMeasTag) ? measInfo->measType : prMeasureType->GetCache(instance));
      const bool isMeasureV(measType == VI_MEASURE_V);
      const double measRange(isMeasureV ? ((hasMeasTag) ? measInfo->range : prMeasureVRange->GetCache(instance)) / channelGangMgrInst.getStackMultiplier(masterItem)
                                        : ((hasMeasTag) ? measInfo->range : prMeasureIRange->GetCache(instance)) / channelGangMgrInst.getGangMultiplier(masterItem));
      unsigned samples{prMeasureSamples->GetCache(instance)};
      reg.setResource(pinSRec.GetTesterBusResourceItem());
      const unsigned int count((FIFO_SMPL_CNT_FIFO_CNT & reg.read(FIFO_SMPL_CNT)) >> FIFO_SMPL_CNT_FIFO_CNT_OFFSET);
      if (samples > count) //requested samples is greater than the number of sampels that has been read.
        samples = count;
      if (samples == 0){ //If no samples have been read return invalid value
        *resultItr = prInvalidMeasureValue->GetCache(pinSRec.GetInstance());
      } else{ //Get the average value
        Core::Resource expandedRsrc;
        channelGangMgrInst.expandRsrc(expandedRsrc, masterItem, measType);
        if (samples == 1) {
          double result(0.0);
          for (Core::RsrcItemIter rItr(expandedRsrc); !rItr.atEnd(); ++rItr) {
            const Core::ResourceItem& rItem(rItr.getFirstResourceItem());
            reg.setResource(rItem);
            result += regToDouble(rItem, measType, reg.read(FIFO_RD_DATA), measRange);
          }
          *resultItr = result;
          resultMapPerCh[channelIndex] = result;
        } else { //More than 1 samples
          double result(0.0);
          if (prMeasureSetup->useSwAveraging){ //StartMeasure requires software averaging
            for (Core::RsrcItemIter rItr(expandedRsrc); !rItr.atEnd(); ++rItr) { //Read sample for each ganged/stacked pin
              const Core::ResourceItem& rItem(rItr.getFirstResourceItem());
              double total(0.0);
              Cosmos::ArrayOfInt results(samples);
              reg.setResource(rItem);
              reg.dmaRead(FIFO_RD_DATA, results);
              for (unsigned i(0); i < samples; ++i) {
                  total += regToDouble(rItem, measType, results[i], measRange);
              }
              result += total;
            }
            result /= samples;
            *resultItr = result;
            resultMapPerCh[channelIndex] = result;
          } else { //MeasureIAverage and MeasureVAverage can use the accumulated measurement
            unsigned long accumulatedValue;
            int masterChannel(channelIndex % NUM_CHANNELS_PER_BOARD_FPVI);
            for (Core::RsrcItemIter rItr(expandedRsrc); !rItr.atEnd(); ++rItr) { //Read sample for each ganged/stacked pin
              const Core::ResourceItem& rItem(rItr.getFirstResourceItem());
              const int slaveChannel(FPVI_MatrixDefines::calcChanId(rItem.getInstrRelativeId()));
              const int channelStart(channelIndex + (slaveChannel - masterChannel));
              const auto accumulatedResultPerChItr(accumulatedResultMapPerCh.find(channelStart));
              reg.setResource(rItem);
              if (accumulatedResultPerChItr == accumulatedResultMapPerCh.end()) { //Get all acumlated values to avoid multiple write to MEAS_ACCU_P
                const int channelIndexOfFirstCh((channelStart / NUM_CHANNELS_PER_BOARD_FPVI) * NUM_CHANNELS_PER_BOARD_FPVI);
                // TODO: improve the way using hydrant register
                reg.write(MEAS_ACCU_P, MEAS_ACCU_P_NUM_WE | (MEAS_ACCU_P_NUM & (0 << MEAS_ACCU_P_NUM_OFFSET)));
                
                for (int i(0); i < NUM_CHANNELS_PER_BOARD_FPVI; ++i) {
                  accumulatedResultMapPerCh[channelIndexOfFirstCh  + i] = reg.read(MEAS_ACCU) & MEAS_ACCU_DAT;
                }
                accumulatedValue = accumulatedResultMapPerCh[channelStart];
              } else { //Get result from map for curent rItem
                accumulatedValue = accumulatedResultPerChItr->second;
              }
              reg.write(CH_CSR, CH_CSR_FIFO_RST); // reset FIFO manully because it won't clear out FIFO by reading MEAS_ACCU instead of FIFO_RD_DATA
              result += regToDouble(rItem, measType, accumulatedValue / samples, measRange);
            }
            *resultItr = result;
            resultMapPerCh[channelIndex] = result;
          }
        }
        if (hasMeasTag){//remove measure Tags associated with the measurements that were read
          prMeasureSetup->popMeasureTags(tagItr, samples);
        }
      }
    }
  };

  for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
    if (timeoutRsrc.empty()) {
      readAndFillData(pinItr);
    } 
    else {
      if (timeoutRsrc.hasIntersect(pinItr->GetTesterBusResourceItem())) {
        *resultItr = prInvalidMeasureValue->GetCache(pinItr->GetInstance());
      }
      else {
        readAndFillData(pinItr);
      }
    }
  }

  if (UTL_DRIVER_MANAGER::IsExtendedValidation()) {
    std::unordered_map<int, std::set<int>> invalidChannel;
    for (Core::SlotRsrcIter slotItr(pins.GetFilteredTesterBusResource()); !slotItr.atEnd(); ++slotItr) {
      std::set<int> usedChannel; //zero-based
      for (Core::RsrcItemIter rItr(*slotItr); !rItr.atEnd(); ++rItr) {
        // Multiple ports of same channel
        int chan(FPVI_MatrixDefines::calcChanId(rItr->getInstrRelativeId()));
        if (0 == usedChannel.count(chan)) {
          usedChannel.insert(chan);
        }
        else {
          int slot(rItr.getFirstResourceItem().getSlotId());
          invalidChannel[slot].emplace(chan + 1); // one-based channel
        }
      }
    }

    if (!invalidChannel.empty()) {
      std::ostringstream stm;
      stm << "PHX_FPVI: VI.ReadMeasureAverage() Invalid pins.\n"
          << "The following channels have multiple ports being used. This reduces test program efficiency.\n";
      for (auto slotItr : invalidChannel) {
        stm << "Slot " << slotItr.first << " Channel ";
        std::set<int> channels(slotItr.second);
        for (auto chanItr(channels.begin()); chanItr != channels.end(); ++chanItr) {
          stm << *chanItr << ",";
        }
        stm << "\n";
      }
      UTL_ReportExtValidationWarning(stm.str().c_str());
    }
  }
}

void FPVI_PR_READ_MEASURE_SAMPLES::Read(const utl_IPinML& pins, FloatM2D& value)
{
  DO_PROFILE(Profiler p("FPVI_PR_READ_MEASURE_SAMPLES::Read"));
  #ifdef FPVI_DEBUG_TIME_READ
  Cosmos::CpuTickTime startTime;
  #endif
  if (!channelGangMgrInst.isAllMasterPins(pins)) {
    UTL_ReportError(UTL_ERR_INVALID_PIN,
                    "It is not allowed to read measure samples while the pin is non-master, there is at least one non-master pin inside.",
                    *prMgr->GetCurrentPins(), NO_SITES, UTL_VOID,
                    __FILE__, __LINE__);
    return;
  }

  if (UTL_DRIVER_MANAGER::IsExtendedValidation()) {
    std::unordered_map<int, std::set<int>> invalidChannel;
    for (Core::SlotRsrcIter slotItr(pins.GetFilteredTesterBusResource()); !slotItr.atEnd(); ++slotItr) {
      std::set<int> usedChannel; //zero-based
      for (Core::RsrcItemIter rItr(*slotItr); !rItr.atEnd(); ++rItr) {
        // Multiple ports of same channel
        int chan(FPVI_MatrixDefines::calcChanId(rItr->getInstrRelativeId()));
        if (0 == usedChannel.count(chan)) {
          usedChannel.insert(chan);
        }
        else {
          int slot(rItr.getFirstResourceItem().getSlotId());
          invalidChannel[slot].emplace(chan + 1); // one-based channel
        }
      }
    }

    if (!invalidChannel.empty()) {
      std::ostringstream stm;
      stm << "PHX_FPVI: VI.ReadMeasureSamples() Invalid pins.\n"
          << "The following channels have multiple ports being used. This reduces test program efficiency.\n";
      for (auto slotItr : invalidChannel) {
        stm << "Slot " << slotItr.first << " Channel ";
        std::set<int> channels(slotItr.second);
        for (auto chanItr(channels.begin()); chanItr != channels.end(); ++chanItr) {
          stm << *chanItr << ",";
        }
        stm << "\n";
      }
      UTL_ReportExtValidationWarning(stm.str().c_str());
    }
  }

  Core::HWContext& hwc(Core::HWContext::getCurrentThreadHWContext());
  Core::Resource rsrc;
  channelGangMgrInst.expandRsrc(rsrc, pins.GetFilteredTesterBusResource());
  Core::Resource timeoutRsrc;
  {
    Core::HWContext::ResourcePusher push(hwc, rsrc);
    timeoutRsrc = waitForAdcBusy(hwc, prTimeout->GetCache() * 1.0e6);
  }
  #ifdef FPVI_DEBUG_TIME_READ
  Cosmos::CpuTickTime afterTimeout;
  #endif

  std::unordered_map<int, double*> resultMapPerCh; // (Channel index, measured value pointer)
  const int valueDim(value.GetSize(1));
  utl_IPinMLIter pinItr;

  Core::Register& reg(hwc.getRegister());
  auto readAndFillData = [&] (const utl_IPinMLIter& pinItr, double* valPtr) {
    const utl_PinSRec& pinSRec(*pinItr);
    const int instance(pinSRec.GetInstance());
    const int channelIndex(instance / NUM_RESOURCES_PER_CHANNEL_FPVI);

    const auto resultPerChItr(resultMapPerCh.find(channelIndex));
    if (resultPerChItr != resultMapPerCh.end()) {
      std::fill(valPtr, valPtr + valueDim, prInvalidMeasureValue->GetCache(instance));
    } else {
      const Core::ResourceItem& masterItem(pinSRec.GetTesterBusResourceItem());
      const MeasTagItr tagItr{prMeasureSetup->getMeasureTagItr(instance)};
      const MeasTag *measInfo{prMeasureSetup->getNextMeasureTag(tagItr)};
      const bool hasMeasTag(measInfo != nullptr);
      const VI_MEASURE_TYPE measType((hasMeasTag) ? measInfo->measType : prMeasureType->GetCache(instance));
      const bool isMeasureV(measType == VI_MEASURE_V);
      const double measRange(isMeasureV ? ((hasMeasTag) ? measInfo->range : prMeasureVRange->GetCache(instance)) / channelGangMgrInst.getStackMultiplier(masterItem)
                                        : ((hasMeasTag) ? measInfo->range : prMeasureIRange->GetCache(instance)) / channelGangMgrInst.getGangMultiplier(masterItem));
      unsigned samples{prMeasureSamples->GetCache(instance)};
      reg.setResource(masterItem);
      const unsigned int count((FIFO_SMPL_CNT_FIFO_CNT & reg.read(FIFO_SMPL_CNT)) >> FIFO_SMPL_CNT_FIFO_CNT_OFFSET);
      if (samples > count) 
        samples = count;
      if (samples == 0){
        double invalidVal(prInvalidMeasureValue->GetCache(instance));
        for (int i(0); i < valueDim; ++i) {
          valPtr[i] = invalidVal;
        }
        if (hasMeasTag){//remove measure Tags associated with the measurements that were read
          prMeasureSetup->popMeasureTags(tagItr, samples);
        }
      } else {
        Core::Resource expandedRsrc;
        channelGangMgrInst.expandRsrc(expandedRsrc, masterItem, measType);
        double invalidVal(prInvalidMeasureValue->GetCache(instance));
        resultMapPerCh[channelIndex] = valPtr;
        if (samples == 1) {
          double result(0.0);
          for (Core::RsrcItemIter rItr(expandedRsrc); !rItr.atEnd(); ++rItr) { //Read sample for each ganged/stacked pin
            const Core::ResourceItem& rItem(rItr.getFirstResourceItem());
            reg.setResource(rItem);
            result += regToDouble(rItem, measType, reg.read(FIFO_RD_DATA), measRange);
          }
          valPtr[0] = result;

          for (int i(1); i < valueDim; ++i) { //User was expecting more than 1 sample, but only 1 samples was in the fifo
            valPtr[i] = invalidVal;
          }
          if (hasMeasTag){//remove measure Tags associated with the measurements that were read
            prMeasureSetup->popMeasureTags(tagItr, samples);
          }
        } else {
          std::vector<MeasTag> tags;
          std::fill(valPtr, valPtr + valueDim, 0.0);

          const unsigned sampleByTag((hasMeasTag) ? measInfo->samples: samples);
          unsigned readSample((samples > sampleByTag) ? sampleByTag : samples);
          tags.push_back({measType, measRange, readSample});
          prMeasureSetup->popMeasureTags(tagItr, readSample);
          
          while (readSample < samples) {
            const MeasTag *_measInfo{prMeasureSetup->getNextMeasureTag(tagItr)};
            const bool _hasMeasTag(_measInfo != nullptr);
            const VI_MEASURE_TYPE _measType((_hasMeasTag) ? _measInfo->measType : prMeasureType->GetCache(instance));
            const double _measRange(_measType == VI_MEASURE_V ? ((_hasMeasTag) ? _measInfo->range : prMeasureVRange->GetCache(instance)) / channelGangMgrInst.getStackMultiplier(masterItem)
                                              : ((_hasMeasTag) ? _measInfo->range : prMeasureIRange->GetCache(instance)) / channelGangMgrInst.getGangMultiplier(masterItem));
            const unsigned _sampleTag((hasMeasTag) ? _measInfo->samples: samples);
            const unsigned _readSample((samples > readSample + _sampleTag) ? _sampleTag : samples - readSample);
            tags.push_back({_measType, _measRange, _readSample});
            prMeasureSetup->popMeasureTags(tagItr, _readSample);
            readSample += _readSample;
          }

          for (Core::RsrcItemIter rItr(expandedRsrc); !rItr.atEnd(); ++rItr) { //Read sample for each ganged/stacked pin
            Cosmos::ArrayOfInt results(samples);
            reg.setResource(rItr.getFirstResourceItem());
            reg.dmaRead(FIFO_RD_DATA, results);

            int s(0);
            for (const MeasTag &tag : tags) {
              for (int i(0); i < static_cast<int>(tag.samples); ++i, ++s) {
                if (s < valueDim) {
                  valPtr[s] += regToDouble(rItr.getFirstResourceItem(), tag.measType, results[s], tag.range);
                }
              }
            }
          }
        }
      }
    }
  };

  for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
    double *valStart(nullptr), *valEnd(nullptr);
    FloatS2DRef valRef(value[pinItr->GetSite()]);
    valRef.GetPointers(valStart, valEnd);
    double *resultPtr(valStart + (valueDim * pinItr->GetPinIndex()));

    if (timeoutRsrc.empty()) {
      readAndFillData(pinItr, resultPtr);
    } 
    else {
      if (timeoutRsrc.hasIntersect(pinItr->GetTesterBusResourceItem())) {
        double invalidVal(prInvalidMeasureValue->GetCache(pinItr->GetInstance()));
        for (int i(0); i < valueDim; ++i) {
          resultPtr[i] = invalidVal;
        }
      } 
      else {
        readAndFillData(pinItr, resultPtr);
      }
    }
  }

  #ifdef FPVI_DEBUG_TIME_READ
  Cosmos::CpuTickTime end;
  std::cout << "beforeTimeout," << beforeTimeout.time(startTime) 
  << " ,afterTimeout1," << afterTimeout1.time(beforeTimeout)
  << " ,afterTimeout," << afterTimeout.time(afterTimeout3)
  << " ,end," << end.time(afterTimeout)
  << std::endl;
  #endif
}

FPVI_PR_MEASURE_SETUP::FPVI_PR_MEASURE_SETUP(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION description) :
  UTL_PROPERTY_STRUCT_PINML(propertyId, description),
  prMeasureFilterType(nullptr),
  prMeasureMethod(nullptr),
  prMeasureDelay(nullptr),
  prReadMeasureCount(nullptr),
  prMeasureType(nullptr),
  prMeasureMode(nullptr),
  prGateState(nullptr),
  prForceType(nullptr),
  prForceVSetup(nullptr),
  prMeasureVRange(nullptr),
  prForceIRange(nullptr),
  prClampIMin(nullptr),
  prClampIMax(nullptr),
  prConfigMode(nullptr),
  prMeasureSamples(nullptr),
  prChannelMode(nullptr),
  prChannelForceV(nullptr),
  prMeasureVRangeHw(nullptr),
  prMeasureTriggerStatusStart(nullptr),
  prMeasureTriggerStatusStep(nullptr),
  prMeasureTriggerSyncRefLineStart(nullptr),
  prMeasureTriggerSyncRefLineStep(nullptr),
  criteriaMvAtomic(false),
  criteriaMiAtomic(false)
{
}

void FPVI_PR_MEASURE_SETUP::setProperties(FPVI_PR_MEASURE_FILTER_TYPE *lprMeasureFilterType,
                                          FPVI_PR_MEASURE_METHOD *lprMeasureMethod,
                                          FPVI_PR_FLOAT_MUX_PM1D *lprMeasureDelay,
                                          FPVI_PR_READ_MEASURE_COUNT *lprReadMeasureCount,
                                          FPVI_PR_MEASURE_TYPE *lprMeasureType,
                                          FPVI_PR_MEASURE_MODE *lprMeasureMode,
                                          FPVI_PR_GATE_STATE *lprGateState,
                                          FPVI_PR_CONNECT_MODE *lprHSConnectMode,
                                          FPVI_PR_FORCE_TYPE *lprForceType,
                                          FPVI_PR_FORCEV_SETUP *lprForceVSetup,
                                          FPVI_PR_FLOAT_MUX_PM1D *lprMeasureVRange,
                                          FPVI_PR_FLOAT_MUX_PM1D *lprMeasureIRange,
                                          FPVI_PR_FLOAT_MUX_PM1D *lprForceIRange,
                                          FPVI_PR_CLAMP_MIN *lprClampIMin,
                                          FPVI_PR_CLAMP_MAX *lprClampIMax,
                                          FPVI_PR_CONFIG_MODE *lprConfigMode,
                                          FPVI_PR_UNSIGNED_MUX_PM1D *lprMeasureSamples,
                                          FPVI_PR_TIMEOUT *lprTimeout,
                                          UTL_PROPERTY_INT_MUX_PM1D *lprNumStackSlaves,
                                          FPVI_PR_CHANNEL_MODE *lprChannelMode,
                                          UTL_PROPERTY_FLOAT_MUX_PM1D *lprChannelForceV,
                                          UTL_PROPERTY_FLOAT_MUX_PM1D *lprMeasureVRangeHw,
                                          FPVI_PR_TRIGGER_STATUS *lprMeasureTriggerStatusStart,
                                          FPVI_PR_TRIGGER_STATUS *lprMeasureTriggerStatusStep,
                                          UTL_PROPERTY_INT_MUX_PM1D *lprMeasureTriggerSyncRefLineStart,
                                          UTL_PROPERTY_INT_MUX_PM1D *lprMeasureTriggerSyncRefLineStep)
{
  prMeasureFilterType = lprMeasureFilterType;
  prMeasureMethod     = lprMeasureMethod;
  prMeasureDelay      = lprMeasureDelay;
  prReadMeasureCount = lprReadMeasureCount;
  prMeasureType       = lprMeasureType;
  prMeasureMode       = lprMeasureMode;
  prGateState         = lprGateState;
  prHSConnectMode     = lprHSConnectMode;
  prForceType         = lprForceType;
  prForceVSetup       = lprForceVSetup;
  prMeasureVRange     = lprMeasureVRange;
  prMeasureIRange     = lprMeasureIRange;
  prForceIRange       = lprForceIRange;
  prClampIMin         = lprClampIMin;
  prClampIMax         = lprClampIMax;
  prConfigMode        = lprConfigMode;
  prMeasureSamples    = lprMeasureSamples;
  prTimeout           = lprTimeout;
  prNumStackSlaves    = lprNumStackSlaves;
  prChannelMode       = lprChannelMode;
  prChannelForceV     = lprChannelForceV;
  prMeasureVRangeHw   = lprMeasureVRangeHw;
  prMeasureTriggerStatusStart = lprMeasureTriggerStatusStart;
  prMeasureTriggerStatusStep = lprMeasureTriggerStatusStep;
  prMeasureTriggerSyncRefLineStart = lprMeasureTriggerSyncRefLineStart;
  prMeasureTriggerSyncRefLineStep = lprMeasureTriggerSyncRefLineStep;

  criteriaMvAtomic.AddDouble(CRITERIA_ID_MEAS_ATOMIC_MEASURE_VRANGE_CACHE, UTL_CRITERION_SCALAR, prMeasureVRange);
  criteriaMvAtomic.AddUnsigned(CRITERIA_ID_MEAS_ATOMIC_MEASURE_SAMPLES_CACHE, UTL_CRITERION_SCALAR, prMeasureSamples);
  criteriaMvAtomic.AddDouble(CRITERIA_ID_MEAS_ATOMIC_MEASURE_DELAY_CACHE, UTL_CRITERION_SCALAR, prMeasureDelay);
  criteriaMvAtomic.AddInt(CRITERIA_ID_MEAS_ATOMIC_FILTER_TYPE_CACHE, UTL_CRITERION_SCALAR, prMeasureFilterType);
  criteriaMvAtomic.AddInt(CRITERIA_ID_MEAS_ATOMIC_NUM_STACK_SLAVES_CACHE, UTL_CRITERION_SCALAR, prNumStackSlaves);
  criteriaMvAtomic.AddDouble(CRITERIA_ID_MEAS_ATOMIC_MEASURE_VRANGE_HW_CACHE, UTL_CRITERION_SCALAR, prMeasureVRangeHw);
  criteriaMvAtomic.AddInt(CRITERIA_ID_MEAS_ATOMIC_MEASURE_TYPE_CACHE, UTL_CRITERION_SCALAR, prMeasureType);

  criteriaMiAtomic.AddUnsigned(CRITERIA_ID_MEAS_ATOMIC_MEASURE_SAMPLES_CACHE, UTL_CRITERION_SCALAR, prMeasureSamples);
  criteriaMiAtomic.AddDouble(CRITERIA_ID_MEAS_ATOMIC_MEASURE_DELAY_CACHE, UTL_CRITERION_SCALAR, prMeasureDelay);
  criteriaMiAtomic.AddInt(CRITERIA_ID_MEAS_ATOMIC_FILTER_TYPE_CACHE, UTL_CRITERION_SCALAR, prMeasureFilterType);
  criteriaMiAtomic.AddInt(CRITERIA_ID_MEAS_ATOMIC_MEASURE_TYPE_CACHE, UTL_CRITERION_SCALAR, prMeasureType);
}

MeasTagItr FPVI_PR_MEASURE_SETUP::getMeasureTagItr(const int instance){
  return fpviMeasureTags.find(instance);
}

MeasTag *FPVI_PR_MEASURE_SETUP::getNextMeasureTag(MeasTagItr tagItr){
  if (tagItr == fpviMeasureTags.end() || tagItr->second.empty())
    return nullptr;//no measurement found
  return &tagItr->second.front();
}

void FPVI_PR_MEASURE_SETUP::popMeasureTags(MeasTagItr tagItr, const unsigned samples){
  if (tagItr == fpviMeasureTags.end() || tagItr->second.empty())
    return;
  MeasTagFifo *fifo{&tagItr->second};
  MeasTag *measInfo{&fifo->front()};
  if (samples == measInfo->samples){
    fifo->pop_front();
  } else if (samples < measInfo->samples){ //if user is requesting less samples than what was measured
    measInfo->samples -= samples;
  } else if (samples > measInfo->samples){ //if user is requesting more samples than what was measured
    int sampleDiff{static_cast<int>(samples-measInfo->samples)};
    for(;sampleDiff > 0; sampleDiff-=measInfo->samples){
      fifo->pop_front();
      if(fifo->empty())
        return;
      measInfo = &fifo->front();
    }
    measInfo->samples = abs(sampleDiff); //samplesDiff will be negitive at this point
    if (measInfo->samples == 0)
      fifo->pop_front();
  }
}

void FPVI_PR_MEASURE_SETUP::clearMeasureTags(const int instance){
  const auto measTagItr(fpviMeasureTags.find(instance));
  if (measTagItr == fpviMeasureTags.end() || measTagItr->second.empty())
    return;
  measTagItr->second.clear();
}

void FPVI_PR_MEASURE_SETUP::addMeasureTag(const int instance, const MeasTag tag){
  //std::map<int, std::deque<MeasTag>> fpviMeasureTags;
  const auto measTagItr(fpviMeasureTags.find(instance));
  if (measTagItr != fpviMeasureTags.end())
    measTagItr->second.push_back(tag);
  else
    fpviMeasureTags[instance].push_back(tag);
}

bool FPVI_PR_MEASURE_SETUP::Validate(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
{
  DO_PROFILE(Profiler p("FPVI_PR_MEASURE_SETUP::Validate"));

  const UTL_VI_MEASURE_SETUP_STRUCT& val(static_cast<const UTL_VI_MEASURE_SETUP_STRUCT&>(value));

  bool ret(true);
  switch (val.Task) {
  case UTL_VI_MEASURE_START_TASK :
  {
    if (!channelGangMgrInst.isAllMasterPins(pins)) {
      UTL_ReportError(UTL_ERR_INVALID_PIN,
                      "It is not allowed to start measure non-master pin, there is at least one non-master pin inside.",
                      *prMgr->GetCurrentPins(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
      return false;
    }

    const VI_MEASURE_TYPE meas_type = val.MeasType;
    if (meas_type != VI_MEASURE_I && meas_type != VI_MEASURE_V) {
      UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid measurement type",
                      FPVI_DRIVER::GetHardwareType(), "Value", val.MeasType, __FILE__, __LINE__);
      return false;
    }

    if (!prMgr->ValidateProperty((meas_type == VI_MEASURE_V) ?
                                        VI_PR_MEASURE_VRANGE : VI_PR_MEASURE_IRANGE, pins, val.Range)) {
          return false;
    }

    if (!prMeasureSamples->Validate(pins, val.Samples))
      return false;

    if (!prMeasureDelay->Validate(pins, val.Delay))
      return false;
    else if (UTL_DRIVER_MANAGER::IsExtendedValidation()) {
      extendedValidateMeasureDelay(pins, val.Delay);
    }

    if(!IsSeqRecord()){//if not in sequence recording
      Core::HWContext& hwc(Core::HWContext::getCurrentThreadHWContext());
      Core::Register& reg(hwc.getRegister());
      utl_IPinMLIter pIter(pins.Begin());
      utl_IRUnsignedM1DIter sampleIter (val.Samples, pIter);
      for (; !pIter.End(); ++pIter) {
        reg.setResource(pIter->GetTesterBusResourceItem());
        const unsigned int count((FIFO_SMPL_CNT_FIFO_CNT & reg.read(FIFO_SMPL_CNT)) >> FIFO_SMPL_CNT_FIFO_CNT_OFFSET);
        if ((*sampleIter+count) > FPVI_MEASURE_SAMPLES_MAX){
          UTL_ReportError (UTL_ERR_INSUFFICIENT_CRITICAL_MEMORY,
            "Insufficient measure memory (shared per board)",
            (*pIter),
            "Available memory", IntS(FPVI_MEASURE_SAMPLES_MAX - count),
            "Requested samples", IntS(*sampleIter),
            __FILE__, __LINE__);
          return false;
        }

        const int instance(pIter->GetInstance());
        VI_CONNECT_MODE mode = prHSConnectMode->GetCache(instance);

        if (prGateState->GetCache(instance) == VI_GATE_ON) {
          if (mode == VI_MODE_VM) {
            UTL_ReportError(UTL_ERR_GENERIC_ADVISORY, 
                            "Cannot gate on if connection mode is VI_MODE_VM, it should be gated off before starting the measurement.",
                            *prMgr->GetCurrentPins(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
            return false;
          }
        }
        else { // VI_GATE_OFF_LOZ or VI_GATE_OFF_HIZ
          if (mode != VI_MODE_VM) {
            UTL_ReportError(UTL_ERR_GENERIC_ADVISORY, 
                            "Instrument FPVI should be gated on before starting the measurement.",
                            *prMgr->GetCurrentPins(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
            return false;
          }
        }
      }
    }
    break;
  }
  case UTL_VI_ATOMIC_MEASURE_START_TASK :
  {
    if (!channelGangMgrInst.isAllMasterPins(pins)) {
      UTL_ReportError(UTL_ERR_INVALID_PIN,
                      "It is not allowed to start measure non-master pin, there is at least one non-master pin inside.",
                      *prMgr->GetCurrentPins(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
      return false;
    }

    const VI_MEASURE_TYPE meas_type = val.MeasType;
    if (meas_type != VI_MEASURE_I && meas_type != VI_MEASURE_V) {
      UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid measurement type",
                      FPVI_DRIVER::GetHardwareType(), "Value", val.MeasType, __FILE__, __LINE__);
      return false;
    }

    if(!IsSeqRecord()){//if not sequencer
      Core::HWContext& hwc(Core::HWContext::getCurrentThreadHWContext());
      Core::Register& reg(hwc.getRegister());
      utl_IPinMLIter pIter(pins.Begin());
      for (; !pIter.End(); ++pIter) {
        reg.setResource(pIter->GetTesterBusResourceItem());
        const unsigned int count((FIFO_SMPL_CNT_FIFO_CNT & reg.read(FIFO_SMPL_CNT)) >> FIFO_SMPL_CNT_FIFO_CNT_OFFSET);
        const int instance(pIter->GetInstance());
        const unsigned requestedSample(prMeasureSamples->GetCache(instance));
        if ((requestedSample+count) > FPVI_MEASURE_SAMPLES_MAX){
          UTL_ReportError (UTL_ERR_INSUFFICIENT_CRITICAL_MEMORY,
            "Insufficient measure memory (shared per board)",
            (*pIter),
            "Available memory", IntS(FPVI_MEASURE_SAMPLES_MAX - count),
            "Requested samples", IntS(requestedSample),
            __FILE__, __LINE__);
          return false;
        }

        VI_CONNECT_MODE mode = prHSConnectMode->GetCache(instance);
        if (prGateState->GetCache(instance) == VI_GATE_ON) {
          if (mode == VI_MODE_VM) {
            UTL_ReportError(UTL_ERR_GENERIC_ADVISORY, 
                            "Cannot gate on if connection mode is VI_MODE_VM, it should be gated off before starting the measurement.",
                            *prMgr->GetCurrentPins(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
            return false;
          }
        }
        else { // VI_GATE_OFF_LOZ or VI_GATE_OFF_HIZ
          if (mode != VI_MODE_VM) {
            UTL_ReportError(UTL_ERR_GENERIC_ADVISORY, 
                            "Instrument FPVI should be gated on before starting the measurement.",
                            *prMgr->GetCurrentPins(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
            return false;
          }
        }
      }
    }
    break;
  }
  case UTL_VI_MEASURE_VRANGE_TASK : {
    ret = prMgr->ValidateProperty(VI_PR_MEASURE_VRANGE, pins, val.Range);
    break;
  }
  case UTL_VI_MEASURE_IRANGE_TASK : {
    ret = prMgr->ValidateProperty(VI_PR_MEASURE_IRANGE, pins, val.Range);
    if (!channelGangMgrInst.isAllMasterPins(pins)) { // From StiQfvi::SetIClamps
      ret = false;
      UTL_ReportError(UTL_ERR_INVALID_PIN,
                      "It is not allowed to set current range while the pin is non-master, there is at least one non-master pin inside.",
                      *prMgr->GetCurrentPins(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
    }
    break;
  }
  case UTL_VI_MEASURE_SAMPLES_TASK :
    ret = prMgr->ValidateProperty(VI_PR_MEASURE_SAMPLES, pins, val.Samples);
    break;
  case UTL_VI_MEASURE_DELAY_TASK : {
    if (!prMgr->ValidateProperty(VI_PR_MEASURE_DELAY, pins, val.Delay))
      ret &= false;
    else if (UTL_DRIVER_MANAGER::IsExtendedValidation()) // Extended validation: Warning the user if measure delay is FPVI_SAMPLE_PERIOD_MAX < x <= FPVI_SAMPLE_PERIOD_MAX_QFVI
      extendedValidateMeasureDelay(pins, val.Delay);
    break;
  }
  case UTL_VI_MEASURE_IAVERAGE_TASK :
  case UTL_VI_MEASURE_VAVERAGE_TASK :
  case UTL_VI_MEASURE_VSAMPLES_TASK :
  case UTL_VI_MEASURE_ISAMPLES_TASK : {
    StringS task(val.Task == UTL_VI_MEASURE_IAVERAGE_TASK ? "Measure I Average" : 
                 val.Task == UTL_VI_MEASURE_VAVERAGE_TASK ? "Measure V Average" : 
                 val.Task == UTL_VI_MEASURE_ISAMPLES_TASK ? "Measure I Samples" : "Measure V Samples");
    if (!channelGangMgrInst.isAllMasterPins(pins)) {
      UTL_ReportError(UTL_ERR_INVALID_PIN,
                      "It is not allowed to start measure while the pin is non-master, there is at least one non-master pin inside.",
                      *prMgr->GetCurrentPins(), NO_SITES,
                      "Task", task,
                      __FILE__, __LINE__);
      return false;
    }
      
    if (UTL_DataSeqManager::getInstance().IsSeqRecording()) {
      std::ostringstream msg;
      msg << UTL_BOARD_NAME_FPVI << ": " << (val.Task == UTL_VI_MEASURE_VAVERAGE_TASK ? "VI.MeasureVAverage()" : "VI.MeasureIAverage()") << " is not supported in bus sequences.\n";
      UTL_ReportError(UTL_ERR_INVALID_PARAMETER, 
                      "Property not supported in bus sequences",
                      FPVI_DRIVER::GetHardwareType(), 
                      "Property", task,
                      __FILE__, __LINE__);
      return false;
    }
    else {
      utl_IPinMLIter pIter(pins.Begin());
      for (; !pIter.atEnd(); ++pIter) {
        const int instance(pIter->GetInstance());
        VI_CONNECT_MODE mode = prHSConnectMode->GetCache(instance);

        if (prGateState->GetCache(instance) == VI_GATE_ON) {
          if (mode == VI_MODE_VM) {
            UTL_ReportError(UTL_ERR_GENERIC_ADVISORY, 
                            "Cannot gate on if connection mode is VI_MODE_VM, it should be gated off before starting the measurement.",
                            *prMgr->GetCurrentPins(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
            return false;
          }
        }
        else { // VI_GATE_OFF_LOZ or VI_GATE_OFF_HIZ
          if (mode != VI_MODE_VM) {
            UTL_ReportError(UTL_ERR_GENERIC_ADVISORY, 
                            "Current gate state is off, it should be gated on before starting the measurement.",
                            *prMgr->GetCurrentPins(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
            return false;
          }
        }
      }
    }
    break;
  }
  case UTL_VI_MEASURE_FILTER_TASK :
  case UTL_VI_MEASURE_SAMPLES_AVERAGE_COUNT_TASK :
    break;
  default :
    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Unsupported measure task.", FPVI_DRIVER::GetHardwareType(), IntS(val.Task), __FILE__, __LINE__);
    ret = false;
    break;
  }
  return ret;
}

void FPVI_PR_MEASURE_SETUP::StartMeasure (const utl_IPinML& pins, const UTL_VI_MEASURE_SETUP_STRUCT& val)
// The start-measure task is isolated here for readability.
{
  utl_IPinMLIter pIter(pins.Begin());
  utl_IRUnsignedM1DIter sampleIter (val.Samples, pIter);
  utl_IRFloatM1DIter delayIter (val.Delay, pIter);
  utl_IREnumM1DIter modeIter (val.MeasMode, pIter);
  utl_IRFloatM1DIter rangeIter (val.Range, pIter);
  VI_MEASURE_TYPE measType {val.MeasType};

  Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
  Core::Register &reg(hwc.getRegister());

  Core::ResourceMemory<unsigned> gateoff;
  Core::ResourceMemory<unsigned> mmode;
  Core::ResourceMemory<unsigned> mdelay;
  Core::ResourceMemory<unsigned> measGate;
  Core::ResourceMemory<unsigned> samplesMem;
  Core::ResourceMemory<unsigned> arm;
  ClampIHelper clampI(prChannelMode, prChannelForceV);
DO_TIME_CI(std::cout<<"FPVI_PR_MEASURE_SETUP::StartMeasure"<<std::endl);

  for (; !pIter.atEnd(); ++pIter){
    const utl_PinSRec& pinSRec(*pIter);
    const int instance(pIter->GetInstance());
    const Core::ResourceItem& rsrcItem(pIter->GetTesterBusResourceItem());
    Core::Resource rsrc;

    const unsigned samples = *sampleIter;
    const double measDelay = *delayIter;
    unsigned multiplier(1);
    unsigned int mModeRegVal{0x0};
    const VI_FILTER_TYPE measFilter{prMeasureFilterType->GetCache(instance)};

    // Update the measure range:
    if (measType == VI_MEASURE_I){
      multiplier = channelGangMgrInst.getGangMultiplier(rsrcItem);
      if (multiplier > 1)
        channelGangMgrInst.expandRsrc(rsrc, rsrcItem, measType);
      else
        rsrc |= rsrcItem;

      // Ignore the range in FI mode and update it in FV mode if not
      // redundant:
      if (prForceType->GetCache (instance) == VI_FORCE_V && !prMeasureIRange->IsRedundant (instance, *rangeIter)){
        // Get the clamps:
        double clampMin = prClampIMin->GetCache(instance);
        double clampMax = prClampIMax->GetCache(instance);

        // Trim the clamps if necessary:
        prForceVSetup->trimClampsToRange(clampMax, clampMin, *rangeIter);
        clampI.getClampRegValuesForGanged(pinSRec, clampMax, clampMin, *rangeIter, prConfigMode->GetCache(instance));
      }
      
      mModeRegVal |= (measFilter == VI_FILTER_LOW_PASS) ? CH_MMODE_FILTER_DIR_WE : CH_MMODE_FILTER_DIR_WE|CH_MMODE_FILTER_DIR;
      
      gateoff.assign(rsrc, CH_GATE_OFF_MEAS_TYPE_SEL_WE | (CH_GATE_OFF_MEAS_TYPE_SEL & (CH_GATE_OFF_MEAS_TYPE_SEL_MI << CH_GATE_OFF_MEAS_TYPE_SEL_OFFSET)));

      if (prForceType->GetCache(instance) == VI_FORCE_I) {
        addMeasureTag(instance,{measType, prMeasureIRange->GetCache(instance), samples}); // Mirange has been decided when doing ForceI in FIMI mode
      }
      else {
        addMeasureTag(instance,{measType, *rangeIter, samples});
      }
    } else {
      multiplier = channelGangMgrInst.getStackMultiplier(rsrcItem);
      if (multiplier > 1)
        channelGangMgrInst.expandRsrc(rsrc, rsrcItem, measType);
      else
        rsrc |= rsrcItem;

      mModeRegVal |= getHwRange(*rangeIter / multiplier, rangesMV).uval | ((measFilter == VI_FILTER_LOW_PASS) ? CH_MMODE_FILTER_DIR_WE : CH_MMODE_FILTER_DIR_WE|CH_MMODE_FILTER_DIR);

      gateoff.assign(rsrc, CH_GATE_OFF_MEAS_TYPE_SEL_WE);
      addMeasureTag(instance,{measType, *rangeIter, samples});
    }

    samplesMem.assign(rsrc, (CH_MSMPL_VAL & (samples << CH_MSMPL_VAL_OFFSET)));
    if (prMeasureTriggerStatusStart->GetCache(instance) == CONNECT_ON) {
      mmode.assign(rsrc, mModeRegVal | (CH_MMODE_MEAS_MODE_WE | (CH_MMODE_MEAS_MODE & (CH_MMODE_MEAS_MODE_START << CH_MMODE_MEAS_MODE_OFFSET))));
      unsigned int delay = static_cast<unsigned>(static_cast<int>(measDelay / FPVI_SAMPLE_PERIOD_LSB));
      if (delay > 110) 
        delay -= 110;
      else 
        delay = 0;
      mdelay.assign(rsrc, delay);
      measGate.assign(rsrc, (MEAS_GATE_MEAS_SYNC_TRG_SEL_WE | (MEAS_GATE_MEAS_SYNC_TRG_SEL & (static_cast<unsigned>(prMeasureTriggerSyncRefLineStart->GetCache(instance)) << MEAS_GATE_MEAS_SYNC_TRG_SEL_OFFSET))));
      arm.assign(rsrc, MSMPL_REQ_ARM_VAL);
    } else if (prMeasureTriggerStatusStep->GetCache(instance) == CONNECT_ON) {
      mmode.assign(rsrc, mModeRegVal | (CH_MMODE_MEAS_MODE_WE | (CH_MMODE_MEAS_MODE & (CH_MMODE_MEAS_MODE_STEP << CH_MMODE_MEAS_MODE_OFFSET))));
      measGate.assign(rsrc, (MEAS_GATE_MEAS_SYNC_TRG_SEL_WE | (MEAS_GATE_MEAS_SYNC_TRG_SEL & (static_cast<unsigned>(prMeasureTriggerSyncRefLineStep->GetCache(instance)) << MEAS_GATE_MEAS_SYNC_TRG_SEL_OFFSET))));
      arm.assign(rsrc, MSMPL_REQ_ARM_VAL);
    } else {
      mmode.assign(rsrc, mModeRegVal | (CH_MMODE_MEAS_MODE_WE)); //Value of 0 or 1 is CPU trigger
      if (samples > 1) {
        unsigned int delay = static_cast<unsigned>(static_cast<int>(measDelay / FPVI_SAMPLE_PERIOD_LSB));
        if (delay > 110) 
          delay -= 110;
        else 
          delay = 0;
        mdelay.assign(rsrc, delay);
      }
      arm.assign(rsrc, MSMPL_REQ_TRG | MSMPL_REQ_ARM_VAL);
    }
  }
  //write to HW
  clampI.writeClampRegValues(reg);
  //Can I make a type that stores all of these value per resource
  if (!gateoff.empty())
    writeRegisterThroughSegmentIter(reg,gateoff,CH_GATE_OFF);
  if (!mmode.empty())
    writeRegisterThroughSegmentIter(reg,mmode,CH_MMODE);
  Core::HwStatus::TagPtr delayTag{reg.getTag(FPVI_SET_MEASURE_DELAY_US)}; //HW requires a wait after setting the MMode and before we arm
  hwc.usDelay() |= delayTag.get();
  if (!mdelay.empty())
    writeRegisterThroughSegmentIter(reg,mdelay,CH_MDLY);
  if (!measGate.empty())
    writeRegisterThroughSegmentIter(reg,measGate,MEAS_GATE);
  if (!samplesMem.empty())
    writeRegisterThroughSegmentIter(reg,samplesMem,CH_MSMPL);
  //Update Cache
  for (pIter = pins.Begin(); !pIter.atEnd(); ++pIter){
    const int instance(pIter->GetInstance());
    prMeasureSamples->SetCache (instance, *sampleIter);
    prMeasureDelay->SetCache (instance, *delayIter);
    prMeasureMode->SetCache (instance, *modeIter);
    prMeasureType->SetCache (instance, measType);
    if (measType == VI_MEASURE_I) {
      // Ignore the range in FI mode and update it in FV mode if not redundant
      if (prForceType->GetCache (instance) == VI_FORCE_V && !prMeasureIRange->IsRedundant (instance, *rangeIter)){
        prMeasureIRange->SetCache(instance, *rangeIter);
        prForceIRange->SetCache(instance, *rangeIter);
      }
    } else {
      prMeasureVRange->SetCache (instance, *rangeIter);
    }
  }
  hwc.usDelay().wait(); //wait for the remaing time in the delayTag
  if (!arm.empty())
    writeRegisterThroughSegmentIter(reg,arm,MSMPL_REQ);
}


void FPVI_PR_MEASURE_SETUP::StartAtomicMeasure (const utl_IPinML& pins, const UTL_VI_MEASURE_SETUP_STRUCT& val)
// The start-atomic-measure task is isolated here for readability.
{
  utl_IPinMLIter pIter(pins.Begin());
  utl_IREnumM1DIter modeIter (val.MeasMode, pIter);
  VI_MEASURE_TYPE measType {val.MeasType};
  Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
  Core::Register &reg(hwc.getRegister());

  Core::ResourceMemory<unsigned> gateoff;
  Core::ResourceMemory<unsigned> mmode;
  Core::ResourceMemory<unsigned> mdelay;
  Core::ResourceMemory<unsigned> measGate;
  Core::ResourceMemory<unsigned> samplesMem;
  Core::ResourceMemory<unsigned> arm;

  for (; !pIter.atEnd(); ++pIter){
    const int instance(pIter->GetInstance());
    const Core::ResourceItem& rsrcItem(pIter->GetTesterBusResourceItem());
    Core::Resource rsrc;

    const unsigned samples = prMeasureSamples->GetCache(instance);
    const double measDelay = prMeasureDelay->GetCache(instance);
    unsigned multiplier(1);
    unsigned int mModeRegVal{0x0};
    const VI_FILTER_TYPE measFilter{prMeasureFilterType->GetCache(instance)};

    // Update the measure range:
    if (measType == VI_MEASURE_I){
      multiplier = channelGangMgrInst.getGangMultiplier(rsrcItem);
      if (multiplier > 1)
        channelGangMgrInst.expandRsrc(rsrc, rsrcItem, measType);
      else
        rsrc |= rsrcItem;

      mModeRegVal |= (measFilter == VI_FILTER_LOW_PASS) ? CH_MMODE_FILTER_DIR_WE : CH_MMODE_FILTER_DIR_WE|CH_MMODE_FILTER_DIR;

      gateoff.assign(rsrc, CH_GATE_OFF_MEAS_TYPE_SEL_WE | (CH_GATE_OFF_MEAS_TYPE_SEL & (CH_GATE_OFF_MEAS_TYPE_SEL_MI << CH_GATE_OFF_MEAS_TYPE_SEL_OFFSET)));
      addMeasureTag(instance,{measType, prMeasureIRange->GetCache(instance), samples});
    }
    else {
      multiplier = channelGangMgrInst.getStackMultiplier(rsrcItem);
      if (multiplier > 1)
        channelGangMgrInst.expandRsrc(rsrc, rsrcItem, measType);
      else
        rsrc |= rsrcItem;

      const double range{prMeasureVRange->GetCache(instance)};
      mModeRegVal |= getHwRange(range / multiplier, rangesMV).uval | ((measFilter == VI_FILTER_LOW_PASS) ? CH_MMODE_FILTER_DIR_WE : CH_MMODE_FILTER_DIR_WE|CH_MMODE_FILTER_DIR);

      gateoff.assign(rsrc, CH_GATE_OFF_MEAS_TYPE_SEL_WE);
      addMeasureTag(instance,{measType, range, samples});
    }

    samplesMem.assign(rsrc, (CH_MSMPL_VAL & (samples << CH_MSMPL_VAL_OFFSET)));
    if (prMeasureTriggerStatusStart->GetCache(instance) == CONNECT_ON) {
      mmode.assign(rsrc, mModeRegVal | (CH_MMODE_MEAS_MODE_WE | (CH_MMODE_MEAS_MODE & (CH_MMODE_MEAS_MODE_START << CH_MMODE_MEAS_MODE_OFFSET))));
      unsigned int delay = static_cast<unsigned>(static_cast<int>(measDelay / FPVI_SAMPLE_PERIOD_LSB));
      if (delay > 110) 
        delay -= 110;
      else 
        delay = 0;
      mdelay.assign(rsrc, delay);
      measGate.assign(rsrc, (MEAS_GATE_MEAS_SYNC_TRG_SEL_WE | (MEAS_GATE_MEAS_SYNC_TRG_SEL & (static_cast<unsigned>(prMeasureTriggerSyncRefLineStart->GetCache(instance)) << MEAS_GATE_MEAS_SYNC_TRG_SEL_OFFSET))));
      arm.assign(rsrc, MSMPL_REQ_ARM_VAL);
    }
    else if (prMeasureTriggerStatusStep->GetCache(instance) == CONNECT_ON) {
      mmode.assign(rsrc, mModeRegVal | (CH_MMODE_MEAS_MODE_WE | (CH_MMODE_MEAS_MODE & (CH_MMODE_MEAS_MODE_STEP << CH_MMODE_MEAS_MODE_OFFSET))));
      measGate.assign(rsrc, (MEAS_GATE_MEAS_SYNC_TRG_SEL_WE | (MEAS_GATE_MEAS_SYNC_TRG_SEL & (static_cast<unsigned>(prMeasureTriggerSyncRefLineStep->GetCache(instance)) << MEAS_GATE_MEAS_SYNC_TRG_SEL_OFFSET))));
      arm.assign(rsrc, MSMPL_REQ_ARM_VAL);
    }
    else {
      mmode.assign(rsrc, mModeRegVal | (CH_MMODE_MEAS_MODE_WE)); //Value of 0 or 1 is CPU trigger
      if (samples > 1) {
        unsigned int delay = static_cast<unsigned>(static_cast<int>(measDelay / FPVI_SAMPLE_PERIOD_LSB));
        if (delay > 110) 
          delay -= 110;
        else 
          delay = 0;
        mdelay.assign(rsrc, delay);
      }
      arm.assign(rsrc, MSMPL_REQ_TRG | MSMPL_REQ_ARM_VAL);
    }
  }
  if (!gateoff.empty())
    writeRegisterThroughSegmentIter(reg,gateoff,CH_GATE_OFF);
  if (!mmode.empty())
    writeRegisterThroughSegmentIter(reg,mmode,CH_MMODE);
  Core::HwStatus::TagPtr delayTag{reg.getTag(FPVI_SET_MEASURE_DELAY_US)}; //HW requires a wait after setting the MMode and before we arm
  hwc.usDelay() |= delayTag.get();
  if (!mdelay.empty())
    writeRegisterThroughSegmentIter(reg,mdelay,CH_MDLY);
  if (!measGate.empty())
    writeRegisterThroughSegmentIter(reg,measGate,MEAS_GATE);
  if (!samplesMem.empty())
    writeRegisterThroughSegmentIter(reg,samplesMem,CH_MSMPL);
  //Update Cache
  for (pIter = pins.Begin(); !pIter.atEnd(); ++pIter){
    const int instance(pIter->GetInstance());
    prMeasureMode->SetCache (instance, *modeIter);
    prMeasureType->SetCache (instance, measType);
  }
  hwc.usDelay().wait(); //wait for the remaing time in the delayTag
  if (!arm.empty())
    writeRegisterThroughSegmentIter(reg,arm,MSMPL_REQ);
}

void FPVI_PR_MEASURE_SETUP::enableSwAveraging(const bool enable) {
  useSwAveraging = enable;
}

void FPVI_PR_MEASURE_SETUP::Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{
  const UTL_VI_MEASURE_SETUP_STRUCT& val = (const UTL_VI_MEASURE_SETUP_STRUCT&)value;

  switch (val.Task) {
  case UTL_VI_MEASURE_START_TASK :
    StartMeasure(pins, val);
    useSwAveraging = true;
    break;
  case UTL_VI_ATOMIC_MEASURE_START_TASK :
    StartAtomicMeasure(pins, val);
    useSwAveraging = true;
    break;
  case UTL_VI_MEASURE_VRANGE_TASK : {
    // Convert the range for gang/stack and save it in the cache:
    utl_IPinMLIter pinItr(pins.RBegin());
    utl_IRFloatM1DIter riter(val.Range, pinItr);
    Cosmos::BitMask usedChannels;
    for (; !pinItr.End(); --pinItr) {
      const int instance(pinItr->GetInstance());
      const int channelIndex(instance / NUM_RESOURCES_PER_CHANNEL_FPVI);
      if(usedChannels[channelIndex]) continue;
      usedChannels += channelIndex;
      prMeasureVRange->SetCache(instance, getActualRange(*riter, channelGangMgrInst.getStackMultiplier(pinItr->GetTesterBusResourceItem()), rangesMV));
    }
    break;
  }
  case UTL_VI_MEASURE_IRANGE_TASK : {
    // Convert the range for gang/stack and save it in the cache:
    const int numPins(pins.GetNumPins());
    utl_IPinMLIter pinItr(pins.RBegin());
    utl_IRFloatM1DIter riter(val.Range, pinItr);
    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    Core::Register &reg(hwc.getRegister());
    Cosmos::BitMask usedChannels;
    ClampIHelper clampI(prChannelMode, prChannelForceV);

    struct CurrentRange {
      const int instance;
      const double iRange;
    };

    std::vector<CurrentRange> currentRanges;
    currentRanges.reserve(numPins);
    
    for (; !pinItr.End(); --pinItr) {
      const int instance(pinItr->GetInstance());
      const int channelIndex(instance / NUM_RESOURCES_PER_CHANNEL_FPVI);

      if(!usedChannels[channelIndex]) {
        usedChannels += channelIndex;

        double iRangeGanged = getActualRange(*riter, channelGangMgrInst.getGangMultiplier(pinItr->GetTesterBusResourceItem()), rangesMI);
        if(prForceType->GetCache(instance) == VI_FORCE_V && !prMeasureIRange->IsRedundant(instance, iRangeGanged)) {
          double clampIMin(prClampIMin->GetCache(instance));
          double clampIMax(prClampIMax->GetCache(instance));
          prForceVSetup->trimClampsToRange(clampIMax, clampIMin, iRangeGanged);

          const utl_PinSRec& pinSRec(*pinItr);
          clampI.getClampRegValuesForGanged(pinSRec, clampIMax, clampIMin, iRangeGanged, prConfigMode->GetCache(instance));
          currentRanges.push_back({instance, iRangeGanged});
        }
      }
    }
DO_TIME_CI(std::cout<<"FPVI_PR_MEASURE_SETUP::Write UTL_VI_MEASURE_IRANGE_TASK"<<std::endl);
    clampI.writeClampRegValues(reg);
      
    for (auto currentRange : currentRanges) {
      prMeasureIRange->SetCache(currentRange.instance, currentRange.iRange);
      prForceIRange->SetCache(currentRange.instance, currentRange.iRange);
    }
    break;
  }
  case UTL_VI_MEASURE_SAMPLES_TASK : {
    utl_IPinMLIter pinIter(pins.Begin());
    utl_IRUnsignedM1DIter sampIter(val.Samples, pinIter);
    for (; !pinIter.End(); ++pinIter) {
      prMeasureSamples->SetCache(pinIter->GetInstance(), *sampIter);
    }
    break;
  }
  case UTL_VI_MEASURE_DELAY_TASK : {
    utl_IPinMLIter pinIter(pins.Begin());
    utl_IRFloatM1DIter dlyIter(val.Delay, pinIter);
    for (; !pinIter.End(); ++pinIter) {
      if (*dlyIter > FPVI_SAMPLE_PERIOD_MAX)
        prMeasureDelay->SetCache(pinIter->GetInstance(), FPVI_SAMPLE_PERIOD_MAX);
      else
        prMeasureDelay->SetCache(pinIter->GetInstance(), *dlyIter);
    }
    break;
  }
  case UTL_VI_MEASURE_VAVERAGE_TASK :
    measureAvgSamplesSetup(pins, VI_MEASURE_V, VI_MEASURE_AVERAGE);
    useSwAveraging = false;
    break;
  case UTL_VI_MEASURE_VSAMPLES_TASK :
    measureAvgSamplesSetup(pins, VI_MEASURE_V, VI_MEASURE_SAMPLES);
    break;
  case UTL_VI_MEASURE_IAVERAGE_TASK :
    measureAvgSamplesSetup(pins, VI_MEASURE_I, VI_MEASURE_AVERAGE);
    useSwAveraging = false;
    break;
  case UTL_VI_MEASURE_ISAMPLES_TASK :
    measureAvgSamplesSetup(pins, VI_MEASURE_I, VI_MEASURE_SAMPLES);
    break;
  case UTL_VI_MEASURE_FILTER_TASK : {
    utl_IPinMLIter pinIter(pins.Begin());
    for (; !pinIter.End(); ++pinIter) {
      prMeasureFilterType->SetCache(pinIter->GetInstance(), val.FilterType); // FilterType is Siteless, don't need utl_IREnumM1DIter
    }
    break;
  }
  case UTL_VI_MEASURE_SAMPLES_AVERAGE_COUNT_TASK :
    break;
  default :
    break; //should never reach here
  }
}

void FPVI_PR_MEASURE_SETUP::measureAvgSamplesSetup(const utl_IPinML& pins, const VI_MEASURE_TYPE measType, const VI_MEASURE_MODE measMode)
{
  DO_PROFILE(Profiler p("FPVI_PR_MEASURE_SETUP::measureAvgSamplesSetup"));
  Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
  const bool isMeasureSerial(prMeasureMethod->GetCache() == MEASURE_SERIAL);

  const bool isMeasureV(measType == VI_MEASURE_V);
  const unsigned chGateOffMeasTypeSel(isMeasureV ? CH_GATE_OFF_MEAS_TYPE_SEL_MV : CH_GATE_OFF_MEAS_TYPE_SEL_MI);
  const unsigned msmplReqTrg(isMeasureSerial ? 0 : MSMPL_REQ_TRG); // Trigger the measuring when parallel, do trigger serially after measure configuration.
  bool isMvRangeChanged(false);
  UTL_SERIALIZER serializer(pins, isMeasureV ? criteriaMvAtomic : criteriaMiAtomic);
  UTL_SERIALIZER_PHX_ITER itr(serializer);
  for (itr.Begin(UTL_SERIALIZER_ITER::ALL_GROUPS, false); !itr.End(); ++itr) {
    Core::Resource rsrc;
    Core::Register& reg(itr.GetRegister());
    channelGangMgrInst.expandRsrc(rsrc, itr.GetResource(), measType);
    reg.setResource(rsrc);
    
    // Serializer will return the cache value of first pin, but the pins will not be updated during segment iteration.
    // It's a workaround to retrieve the correct cache value by resource item since the resource will be updated during segment iteration.
    const Core::ResourceItem& rItemForGetCache(itr.GetResource().getFirstResourceItem());
    const int instanceOfFisrtRsrcItem(resourceMap.findInstance(rItemForGetCache));
    const VI_MEASURE_TYPE measTypeOld(prMeasureType->GetCache(instanceOfFisrtRsrcItem));
    const unsigned samples(itr.GetOldUnsignedValue(CRITERIA_ID_MEAS_ATOMIC_MEASURE_SAMPLES_CACHE));
    const VI_FILTER_TYPE measFilter(static_cast<VI_FILTER_TYPE>(itr.GetOldIntValue(CRITERIA_ID_MEAS_ATOMIC_FILTER_TYPE_CACHE)));
    const double measDelay(itr.GetOldDoubleValue(CRITERIA_ID_MEAS_ATOMIC_MEASURE_DELAY_CACHE));

    unsigned regMeasGain(0);
    double mvRangePerChan(0.0);
    if (isMeasureV) {
      mvRangePerChan = itr.GetOldDoubleValue(CRITERIA_ID_MEAS_ATOMIC_MEASURE_VRANGE_CACHE) / itr.GetOldIntValue(CRITERIA_ID_MEAS_ATOMIC_NUM_STACK_SLAVES_CACHE);
      RangeInfo const &rangeMV(getHwRange(mvRangePerChan, rangesMV));
      regMeasGain = rangeMV.uval;
      isMvRangeChanged = &rangeMV != &getHwRange(prMeasureVRangeHw->GetCache(instanceOfFisrtRsrcItem), rangesMV);
    }
    unsigned regFilterDir(measFilter == VI_FILTER_BYPASS ? CH_MMODE_FILTER_DIR_FILTER_OUT : CH_MMODE_FILTER_DIR_FILTER_IN);
    reg.write(CH_MMODE, CH_MMODE_MEAS_MODE_WE | (CH_MMODE_MEAS_MODE & (CH_MMODE_MEAS_MODE_CPU << CH_MMODE_MEAS_MODE_OFFSET))
                      | regMeasGain
                      | CH_MMODE_FILTER_DIR_WE | (CH_MMODE_FILTER_DIR & (regFilterDir << CH_MMODE_FILTER_DIR_OFFSET)));
    reg.write(CH_GATE_OFF, CH_GATE_OFF_MEAS_TYPE_SEL_WE | (CH_GATE_OFF_MEAS_TYPE_SEL & (chGateOffMeasTypeSel << CH_GATE_OFF_MEAS_TYPE_SEL_OFFSET)));
    if (samples > 1) {
        unsigned regMeasDelay(measDelay / FPVI_SAMPLE_PERIOD_LSB);
        regMeasDelay = (regMeasDelay > FPVI_SAMPLE_PERIOD_MIN_HW ? regMeasDelay - FPVI_SAMPLE_PERIOD_MIN_HW : 0);
        reg.write(CH_MDLY, (CH_MDLY_INTERVAL & (regMeasDelay << CH_MDLY_INTERVAL_OFFSET)));
    }
    if (isMvRangeChanged || (measType != measTypeOld)) {
      reg.waitForTag(reg.getTag(FPVI_SET_MEASV_RANGE_DELAY_US));
    }
    reg.write(CH_MSMPL, CH_MSMPL_VAL & (samples << CH_MSMPL_VAL_OFFSET));
    reg.write(MSMPL_REQ, msmplReqTrg | MSMPL_REQ_ARM_WE | MSMPL_REQ_ARM);

    if (isMvRangeChanged) {
      for (Core::RsrcItemIter rItr(rsrc); !rItr.atEnd(); ++rItr) {
        const int instance(resourceMap.findInstance(rItr.getFirstResourceItem()));
        prMeasureType->SetCache(instance, measType);
        prMeasureMode->SetCache(instance, measMode);
        prMeasureVRangeHw->SetCache(instance, mvRangePerChan);
        prReadMeasureCount->SetCache(instance, samples + prReadMeasureCount->GetCache(instance));
      }
    }
    else {
      for (Core::RsrcItemIter rItr(rsrc); !rItr.atEnd(); ++rItr) {
        const int instance(resourceMap.findInstance(rItr.getFirstResourceItem()));
        prMeasureType->SetCache(instance, measType);
        prMeasureMode->SetCache(instance, measMode);
        prReadMeasureCount->SetCache(instance, samples + prReadMeasureCount->GetCache(instance));
      }
    }
  }

  if (isMeasureSerial) {
    Core::Register  &reg(hwc.getRegister());
    std::vector<std::bitset<NUM_CHANNELS_PER_BOARD_FPVI>> programmedChannels(maxSlotPerTester, 0);
    for (utl_IPinMLIter pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
      const Core::ResourceItem& rItem(pinItr->GetTesterBusResourceItem());
      const int chan(pinItr->GetBoardChannel() - 1);
      if (!programmedChannels[rItem.getSlotId()][chan]) {    
        programmedChannels[rItem.getSlotId()].set(chan);
        
        Core::Resource rsrc;
        channelGangMgrInst.expandRsrc(rsrc, rItem, measType);
        reg.setResource(rsrc);
        reg.write(MSMPL_REQ, MSMPL_REQ_TRG);
        
        const int instance(pinItr->GetInstance());
        const unsigned samples(prMeasureSamples->GetCache(instance));
        const double measDelay(prMeasureDelay->GetCache(instance));
        Phoenix::CpiStatusPooler adcBusyPooler(hwc, adcBusyItems[chan]);
        adcBusyPooler.appendWaitAndCheckTimeout(rItem, (samples * measDelay * 1.05 + FPVI_SAMPLE_PERIOD_MIN) * 1e6);
      }
    }
  }
}

void FPVI_PR_MEASURE_SETUP::extendedValidateMeasureDelay(const utl_IPinML& pins, const FloatM1D& delay) const 
{
  int numResourceError(0);
  const int numResourceErrorMax(5);
  std::ostringstream pinError;
  utl_IPinMLIter pinItr = pins.Begin();
  utl_IRFloatM1DIter delayItr(delay, pinItr);
  for (; !pinItr.End() && numResourceError < numResourceErrorMax; ++pinItr) {
    if ((*delayItr) > FPVI_SAMPLE_PERIOD_MAX) {
      const utl_PinSRec &pRec = *pinItr;
      pinError << "  Pin: " << pRec.GetPinName() << ", Site: SITE_" << pRec.GetSite() << ", Resource: " << pRec.GetResourceName() 
               << ", Requested measure delay: " << addUnitForValue(*delayItr, "s") << std::endl;
      
      if (++numResourceError >= numResourceErrorMax)
        pinError << "..." << std::endl;
    }
  }

  if (numResourceError) {
    std::ostringstream msg;
    msg << UTL_BOARD_NAME_FPVI << ": VI.SetMeasureDelay() Invalid Measure Delay.\n" 
        << "The requested Measure Delay is outside of the valid range for one or more pins. The valid range is between "
        << addUnitForValue(FPVI_SAMPLE_PERIOD_MIN, "s") << " to " << addUnitForValue(FPVI_SAMPLE_PERIOD_MAX, "s")
        << ". The maximum Measure Delay will be used: " << addUnitForValue(FPVI_SAMPLE_PERIOD_MAX, "s") << std::endl
        << pinError.str().c_str();
    UTL_ReportExtValidationWarning(msg.str().c_str());
  }
}

FPVI_PR_CONNECT_RIPPLE_SETUP::FPVI_PR_CONNECT_RIPPLE_SETUP(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION description) :
  UTL_PROPERTY_STRUCT_PINML(propertyId, description),
  prRippleConnectPath(nullptr),
  prRippleMode(nullptr),
  prGateState(nullptr) 
{
}

void FPVI_PR_CONNECT_RIPPLE_SETUP::setProperties(FPVI_PR_RIPPLE_CONNECT_PATH* lprRippleConnectPath,
                                                  FPVI_PR_RIPPLE_MODE* lprRippleMode,
                                                  FPVI_PR_GATE_STATE* lprGateState)
{
  prRippleConnectPath = lprRippleConnectPath;
  prRippleMode = lprRippleMode;
  prGateState = lprGateState;
}

bool FPVI_PR_CONNECT_RIPPLE_SETUP::Validate(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
{
  Profiler p("FPVI_PR_CONNECT_RIPPLE_SETUP::Validate");

  const UTL_VI_CONNECT_RIPPLE_STRUCT& val(static_cast<const UTL_VI_CONNECT_RIPPLE_STRUCT&>(value));
  bool ret(true);
  if (val.Task == UTL_VI_CONNECT_RIPPLE_TASK) {
    ret &= prMgr->ValidateProperty(VI_PR_RIPPLE_CONNECT_PATH, pins, val.Path);
    ret &= prMgr->ValidateProperty(VI_PR_RIPPLE_MODE, pins, val.Mode);

    if (!channelGangMgrInst.isAllMasterPins(pins)) {
      ret = false;
      UTL_ReportError(UTL_ERR_INVALID_PIN,
                      "It is not allowed to connect ripple while the pin is non-master, there is at least one non-master pin inside.",
                      *prMgr->GetCurrentPins(), NO_SITES,
                      "Ripple path", VIRippleConnectPathS(VI_RIPPLE_TO_DUT),
                      "Ripple mode", VIRippleModeS(VI_RIPPLE_INVERTED),
                      __FILE__, __LINE__);
    }

    // VIGateStateM1D gateState(pins.GetNumPins());
    // bool hasGatedOffPin(prGateState->GetScalar(pins, gateState) ? gateState.GetScalarValue() != VI_GATE_ON : true);
    // if (hasGatedOffPin) {
    //   UTL_ReportError(UTL_ERR_INVALID_CONTEXT,
    //                   "It is not allowed to connect ripple while the pin is gated off, there is at least one gated off pin inside.",
    //                   *prMgr->GetCurrentPins(), NO_SITES,
    //                   "Ripple path", VIRippleConnectPathS(VI_RIPPLE_TO_DUT),
    //                   "Ripple mode", VIRippleModeS(VI_RIPPLE_INVERTED),
    //                   __FILE__, __LINE__);
    // }
  }
  else if (val.Task == UTL_VI_DISCONNECT_RIPPLE_TASK) {
    if (!channelGangMgrInst.isAllMasterPins(pins)) {
      ret = false;
      UTL_ReportError(UTL_ERR_INVALID_PIN,
                      "It is not allowed to disconnect ripple while the pin is non-master, there is at least one non-master pin inside.",
                      *prMgr->GetCurrentPins(), NO_SITES,
                      "Ripple path", VIRippleConnectPathS(VI_RIPPLE_TO_DUT),
                      "Ripple mode", VIRippleModeS(VI_RIPPLE_INVERTED),
                      __FILE__, __LINE__);
    }
  }
  return ret;
}

void FPVI_PR_CONNECT_RIPPLE_SETUP::Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{
  Profiler p("FPVI_PR_CONNECT_RIPPLE_SETUP::Write");
  const UTL_VI_CONNECT_RIPPLE_STRUCT& val(static_cast<const UTL_VI_CONNECT_RIPPLE_STRUCT&>(value));
  const VI_RIPPLE_CONNECT_PATH path(val.Task == UTL_VI_CONNECT_RIPPLE_TASK ? VI_RIPPLE_TO_DUT : VI_RIPPLE_DISCONNECTED);
  Core::Resource rsrc;
  Cosmos::BitMask usedChannels;
  for (utl_IPinMLIter pinItr(pins.RBegin()); !pinItr.End(); --pinItr) {
    const int instance(pinItr->GetInstance());
    const int channelIndex(instance / NUM_RESOURCES_PER_CHANNEL_FPVI);
    if (!usedChannels[channelIndex]) {
      usedChannels += channelIndex;
      if (!prRippleConnectPath->IsRedundant(instance, path)) {
        prRippleConnectPath->SetCache(instance, path);
        rsrc += pinItr->GetTesterBusResourceItem();
      }
    }
  }

  Core::Resource expandedRsrc;
  const unsigned regModInRlyVal(path == VI_RIPPLE_TO_DUT ? CH_CSR2_MOD_IN_RLY_CLOSE : CH_CSR2_MOD_IN_RLY_RESET);
  channelGangMgrInst.expandRsrc(expandedRsrc, rsrc);
  writeRegisterThroughSegmentIter(Core::HWContext::getCurrentThreadHWContext().getRegister(), expandedRsrc, CH_CSR2_MOD_IN_RLY_WE | (CH_CSR2_MOD_IN_RLY & (regModInRlyVal << CH_CSR2_MOD_IN_RLY_OFFSET)), CH_CSR2);
}

FPVI_PR_BANDWIDTH_FREQUENCY::FPVI_PR_BANDWIDTH_FREQUENCY(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION description, int numRsrcPerBucket, int numMuxPaths, double mini, double maxi, double init) :
  UTL_PROPERTY_FLOAT_MUX_PM1D(propertyId, description, numRsrcPerBucket, init, numMuxPaths), 
  _min(mini), 
  _max(maxi),
  prForceType(nullptr),
  prBandwidthGain(nullptr)
{
}

bool FPVI_PR_BANDWIDTH_FREQUENCY::Validate(const utl_IPinML& pins, const FloatM1D& value) const
{
  DO_PROFILE(Profiler profiler("FPVI_PR_BANDWIDTH_FREQUENCY::Validate"));

  if (!channelGangMgrInst.isAllMasterPins(pins)) {
    UTL_ReportError(UTL_ERR_INVALID_PIN,
                    "It is not allowed to set bandwidth frequency while the pin is non-master, there is at least one non-master pin inside.",
                    *prMgr->GetCurrentPins(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
    return false;
  }

  utl_IPinMLIter pinItr(pins.Begin());
  utl_IRFloatM1DIter viter(value, pinItr);
  for (; !pinItr.End(); ++pinItr) {
    const bool isForceV(prForceType->GetCache(pinItr->GetInstance()) == VI_FORCE_V);
    const double bandwidth(*viter);
    const double bandwidthMax((isForceV) ? FPVI_BANDWIDTHV_MAX : FPVI_BANDWIDTHI_MAX);
    if (bandwidth < FPVI_BANDWIDTH_MIN || bandwidth > bandwidthMax) {
      UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
                      "Bandwidth frequency out of range.",
                      *pinItr,
                      "Value", FloatS(bandwidth),
                      (isForceV) ? "Minimum constraint for ForceV" : "Minimum constraint", FloatS(FPVI_BANDWIDTH_MIN),
                      (isForceV) ? "Maximum constraint for ForceV" : "Maximum constraint", FloatS(bandwidthMax),
                      __FILE__, __LINE__);
      return false;
    }
  }
  return true;
}

void FPVI_PR_BANDWIDTH_FREQUENCY::Write(const utl_IPinML& pins, const FloatM1D& value)
{
  DO_PROFILE(Profiler profiler("FPVI_PR_BANDWIDTH_FREQUENCY::Write"));

  utl_IPinMLIter pinItr(pins.Begin());
  utl_IRFloatM1DIter viter(value, pinItr);
  Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
  Core::Register &reg(hwc.getRegister());
  for (; !pinItr.End(); ++pinItr) {
    int inst(pinItr->GetInstance());
    Bandwidth const &bandwidth(getHwBandwidth(*viter)); // master & slaves have same bandwidth
    if (!IsRedundant(inst, bandwidth.maxFreq)) {
      const Core::ResourceItem &rsrcItem(pinItr->GetTesterBusResourceItem());
      Core::Resource rsrc(rsrcItem);
      if (channelGangMgrInst.isGanged(rsrcItem))
        channelGangMgrInst.expandRsrc(rsrc, rsrcItem);
      reg.setResource(rsrc); // group wr ok because master & slaves are all in same segment
      reg.write(CH_FMODE, CH_FMODE_BW_MUX_WE | (CH_FMODE_BW_MUX & (bandwidth.uval << CH_FMODE_BW_MUX_OFFSET)));
      for (int idx(channelGangMgrInst.getMultiplier(rsrcItem)); --idx >= 0; inst += NUM_RESOURCES_PER_CHANNEL_FPVI)
        SetCache(inst, bandwidth.maxFreq);
    }
  }
}

void FPVI_PR_BANDWIDTH_FREQUENCY::setProperties(FPVI_PR_FORCE_TYPE* lprForceType,
                                                FPVI_PR_FLOAT_MUX_PM1D* lprBandwidthGain)
{
  prForceType = lprForceType;
  prBandwidthGain = lprBandwidthGain;
}

bool FPVI_PR_BANDWIDTH_FACTORS_SETUP::Validate(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
{
  DO_PROFILE(Profiler profiler("FPVI_PR_BANDWIDTH_FACTORS_SETUP::Validate"));
  const UTL_VI_BANDWIDTH_SETUP_STRUCT &val(static_cast<const UTL_VI_BANDWIDTH_SETUP_STRUCT&>(value));

  if (!channelGangMgrInst.isAllMasterPins(pins)) {
    UTL_ReportError(UTL_ERR_INVALID_PIN,
                    "It is not allowed to set bandwidth factors while the pin is non-master, there is at least one non-master pin inside.",
                    *prMgr->GetCurrentPins(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
    return false;
  }

  return prMgr->ValidateProperty(VI_PR_BANDWIDTH_GAIN, pins, val.Gain);
}

void FPVI_PR_BANDWIDTH_FACTORS_SETUP::Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{
  // Loop Gain (Comp/Compensation Mux) removed in FPVIx/FPVI to save space (see QFVIx FS),
  // but VI_PR_BANDWIDTH_GAIN cache functionality will be kept.
  DO_PROFILE(Profiler profiler("FPVI_PR_BANDWIDTH_FACTORS_SETUP::Write"));
  const UTL_VI_BANDWIDTH_SETUP_STRUCT &val(static_cast<const UTL_VI_BANDWIDTH_SETUP_STRUCT&>(value));

  utl_IPinMLIter pinItr(pins.Begin());
  utl_IRFloatM1DIter gainIter(val.Gain, pinItr);
  for (; !pinItr.End(); ++pinItr) {
    // The proportional gain feature is not available for channel 4 of each FPVI
    if (pinItr->GetBoardChannel() == 4)
      continue;

    int inst(pinItr->GetInstance());
    if (!prBandwidthGain->IsRedundant(inst, *gainIter)) { // TODO dashboard - FPVI updates ganged slave caches
      for (int idx(channelGangMgrInst.getMultiplier(pinItr->GetTesterBusResourceItem())); --idx >= 0; inst += NUM_RESOURCES_PER_CHANNEL_FPVI)
        prBandwidthGain->SetCache(inst, *gainIter);
    }
  }
}

FPVI_PR_BANDWIDTHV_SETUP::FPVI_PR_BANDWIDTHV_SETUP(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION description) :
  UTL_PROPERTY_STRUCT_PINML(propertyId, description), 
  prCompensationVCLoad(nullptr),
  prCompensationVType(nullptr)
{
}

bool FPVI_PR_BANDWIDTHV_SETUP::Validate(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
{
  DO_PROFILE(Profiler profiler("FPVI_PR_BANDWIDTHV_SETUP::Validate"));
  const UTL_VI_BANDWIDTH_SETUP_STRUCT& val(static_cast<const UTL_VI_BANDWIDTH_SETUP_STRUCT&>(value));
  return prMgr->ValidateProperty(VI_PR_COMPENSATIONV_TYPE, pins, val.CompensationType);
}

void FPVI_PR_BANDWIDTHV_SETUP::Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{
  DO_PROFILE(Profiler profiler("FPVI_PR_BANDWIDTHV_SETUP::Write"));
  const UTL_VI_BANDWIDTH_SETUP_STRUCT &val(static_cast<const UTL_VI_BANDWIDTH_SETUP_STRUCT&>(value));

  utl_IPinMLIter pinItr(pins.Begin());
  utl_IREnumM1DIter cTypeItr(val.CompensationType, pinItr);
  utl_IRFloatM1DIter cLoadItr(val.Load, pinItr);
  for (; !pinItr.End(); ++pinItr) {
    const int instance(pinItr->GetInstance());
    if (!prCompensationVCLoad->IsRedundant(instance, *cLoadItr) ||
        !prCompensationVType->IsRedundant(instance, (*cTypeItr == VI_COMP_MIN_RISE_TIME) ? VI_COMP_MIN_SETTLING_TIME : *cTypeItr)) {
      // Update the cache and replace unsupported compensation type. Allow update in FI mode.
      int const multiplier(channelGangMgrInst.getMultiplier(pinItr->GetTesterBusResourceItem()));
      for (int idx(0), incr = instance; idx < multiplier; idx++, incr += NUM_RESOURCES_PER_CHANNEL_FPVI) { // TODO dashboard - FPVI updates ganged slave caches
        if (val.Load != UTL_VOID)
          prCompensationVCLoad->SetCache(incr, *cLoadItr);
        prCompensationVType->SetCache(incr, (*cTypeItr == VI_COMP_MIN_RISE_TIME) ? VI_COMP_MIN_SETTLING_TIME : *cTypeItr);
      }
    }
  }
}

void FPVI_PR_BANDWIDTHV_SETUP::setProperties(FPVI_PR_FLOAT_MUX_PM1D* lprCompensationVCLoad,
                                             FPVI_PR_COMPENSATIONV_TYPE* lprCompensationVType)
{
  prCompensationVCLoad = lprCompensationVCLoad;
  prCompensationVType = lprCompensationVType;
}

FPVI_PR_DEFAULT_BANDWIDTH::FPVI_PR_DEFAULT_BANDWIDTH(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION description) :
  UTL_PROPERTY_INT_PINML(propertyId, description), 
  prBandwidthFrequency(nullptr),
  prBandwidthGain(nullptr)
{
}

void FPVI_PR_DEFAULT_BANDWIDTH::Write(const utl_IPinML& pins, const int& value)
{
  DO_PROFILE(Profiler profiler("FPVI_PR_DEFAULT_BANDWIDTH::Write"));

  if (!channelGangMgrInst.isAllMasterPins(pins)) {
    UTL_ReportError(UTL_ERR_INVALID_PIN,
                    "It is not allowed to set default bandwidth while the pin is non-master, there is at least one non-master pin inside.",
                    *prMgr->GetCurrentPins(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
    return;
  }

  utl_IPinMLIter pinItr(pins.Begin());
  Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
  Core::Register &reg(hwc.getRegister());
  for (; !pinItr.End(); ++pinItr) {
    int const instance(pinItr->GetInstance());
    if (!prBandwidthFrequency->IsRedundant(instance, FPVI_BANDWIDTH_MIN) ||
        !prBandwidthGain->IsRedundant(instance, FPVI_BANDWIDTH_GAIN_MIN)) {
      Core::ResourceItem const &rsrcItem(pinItr->GetTesterBusResourceItem());
      Core::Resource rsrc(rsrcItem);
      if(channelGangMgrInst.isGanged(rsrcItem))
        channelGangMgrInst.expandRsrc(rsrc, rsrcItem);
      reg.setResource(rsrc);
      reg.write(CH_FMODE, CH_FMODE_BW_MUX_WE);
      int const multiplier(channelGangMgrInst.getMultiplier(pinItr->GetTesterBusResourceItem()));
      for (int idx(0), incr(instance); idx < multiplier; idx++, incr += NUM_RESOURCES_PER_CHANNEL_FPVI) {
        prBandwidthFrequency->SetCache(incr, FPVI_BANDWIDTH_MIN);
        prBandwidthGain->SetCache(incr, FPVI_BANDWIDTH_GAIN_MIN);
      }
    }
  }
}

void FPVI_PR_DEFAULT_BANDWIDTH::setProperties(FPVI_PR_BANDWIDTH_FREQUENCY* lprBandwidthFrequency,
                                              FPVI_PR_FLOAT_MUX_PM1D* lprBandwidthGain)
{
  prBandwidthFrequency = lprBandwidthFrequency;
  prBandwidthGain = lprBandwidthGain;
}

double FPVI_PR_WAVEFORM_RANGE::GetInitValue(const VI_FORCE_TYPE wfForceType) const // hides base class version
{
  return (VI_FORCE_V == wfForceType) ? vdef : idef;
}

void FPVI_PR_WAVEFORM_RANGE::getConstraints(const VI_FORCE_TYPE wfForceType, double &mini, double &maxi) const
{
  // This method is intended to be used by FPVI_PR_WAVEFORM_LOAD to determine if the user specified waveform range or waveform min,max values are within the constraints of the instrument;
  // - not dependent on the pinType constraints, ganging nor the channel force type. That is handled by FPVI_PR_WAVEFORM_PREPARE.
  // - This allows the order of execution of the load waveform operation, which is often at program load time, to be independent of ganging and channel setup.
  // TODO dlam: above VI100 rules may not apply here because arbi may have to be gang/stack dependent. there is no concept of normalized data to remove this dependence
  switch (wfForceType) {
  case VI_FORCE_V: mini = vmin; maxi = vmax; break;
  case VI_FORCE_I: mini = imin; maxi = imax; break;
  default:
    UTL_ReportError(UTL_ERR_INTERNAL, "FPVI_PR_WAVEFORM_RANGE::GetConstraints() unsupported Waveform ForceType"); // should never reach here
  }
}

bool FPVI_PR_WAVEFORM_DELETE::Validate(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value) const
{
  DO_PROFILE(Profiler profiler("FPVI_PR_WAVEFORM_DELETE::Validate"));
  UTL_VI_WAVEFORM_DELETE_STRUCT const &val(static_cast<UTL_VI_WAVEFORM_DELETE_STRUCT const &>(value));
  if (UTL_VI_WAVEFORM_DELETE_TASK != val.Task) {
    // should never reach here: vi.cpp only uses UTL_VI_WAVEFORM_DELETE_TASK
    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Unsupported task (FPVI_PR_WAVEFORM_DELETE)", NO_SITES, IntS(val.Task), __FILE__, __LINE__);
    return false;
  }

  if (!channelGangMgrInst.isAllMasterPins(pins)) {
    UTL_ReportError(UTL_ERR_INVALID_PIN,
                    "It is not allowed to delete waveform with non-master pin.",
                    *prMgr->GetCurrentPins(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
    return false;
  }

  bool ret(true);
  Core::Resource concernedRsrc = FPVIWFMgr::getInstance().getPrepared(val.Waveform);
  if (concernedRsrc.any()) {
    Core::HWContext& hwc(Core::HWContext::getCurrentThreadHWContext());
    Phoenix::CpiStatusPooler awgBusyPooler(hwc, "AWG_BUSY");
    concernedRsrc &= awgBusyPooler.appendWaitAndCheckTimeout(concernedRsrc, prTimeout->GetCache() * 1.0e6);
    if (concernedRsrc.any()) {
      unsigned numError(0);
      StringS pinStr;
      for (Core::RsrcItemIter rItr(concernedRsrc); !rItr.atEnd(); ++rItr) {
        const Core::ResourceItem& rsrcItem(rItr.getFirstResourceItem());

        // illegal - report user pin index
        if (numError) {
            pinStr += ", "; // separate existing message
        }

        pinStr += rsrcItem.getName().c_str();
        ++numError;
      }

      if (numError) {
        ret = false;
        UTL_ReportError(UTL_ERR_GENERIC_WARNING,
          "Cannot delete a waveform that is an active waveform.",
          *prMgr->GetCurrentPins(),
          NO_SITES,
           "Active pin resources", pinStr,
          __FILE__, __LINE__);
      }
    }
  }

  return ret;
}

void FPVI_PR_WAVEFORM_DELETE::Write(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value)
{
  DO_PROFILE(Profiler profiler("FPVI_PR_WAVEFORM_DELETE::Write"));
  UTL_VI_WAVEFORM_DELETE_STRUCT const &val(static_cast<UTL_VI_WAVEFORM_DELETE_STRUCT const &>(value));
  // Validate guarantees task is UTL_VI_WAVEFORM_DELETE_TASK

  FPVIWFMgr::getInstanceNC().doDelete(val.Waveform);
}

void FPVI_PR_WAVEFORM_DELETE::setProperties(FPVI_PR_TIMEOUT *lprTimeout)
{
  prTimeout = lprTimeout;
}

FPVI_PR_WAVEFORM_LOAD::FPVI_PR_WAVEFORM_LOAD(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) :
  UTL_PROPERTY_STRUCT_PINML(propertyId, usageFlags),
  prWfLoop(nullptr), prWfSamples(nullptr), prWfSrate(nullptr), prWfRange(nullptr)
{
}

void FPVI_PR_WAVEFORM_LOAD::setProperties(FPVI_PR_TIMEOUT *lprTimeout,
                                          FPVI_PR_UNSIGNED_MUX_PM1D const *lprWfLoop,
                                          FPVI_PR_UNSIGNED_MUX_PM1D const *lprWfSamples,
                                          FPVI_PR_FLOAT_MUX_PM1D const *lprWfSrate,
                                          FPVI_PR_WAVEFORM_RANGE const *lprWfRange)
{
  prTimeout = lprTimeout;
  prWfLoop = lprWfLoop;
  prWfSamples = lprWfSamples;
  prWfSrate = lprWfSrate;
  prWfRange = lprWfRange;
}

bool FPVI_PR_WAVEFORM_LOAD::Validate(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value) const
{
  DO_PROFILE(Profiler profiler("FPVI_PR_WAVEFORM_LOAD::Validate"));

  UTL_VI_WAVEFORM_LOAD_STRUCT const &val(static_cast<UTL_VI_WAVEFORM_LOAD_STRUCT const &>(value));
  if (UTL_VI_WAVEFORM_LOAD_TASK != val.Task) {
    // should never reach here: vi.cpp only uses UTL_VI_WAVEFORM_LOAD_TASK
    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Unsupported task (FPVI_PR_WAVEFORM_LOAD)", NO_SITES, IntS(val.Task), __FILE__, __LINE__);
    return false;
  }

  if (!channelGangMgrInst.isAllMasterPins(pins)) {
    UTL_ReportError(UTL_ERR_INVALID_PIN,
                    "It is not allowed to load waveform with non-master pin.",
                    *prMgr->GetCurrentPins(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
    return false;
  }

  // TODO validate the following:
  // waveformType
  // sampleRate
  // loopCount
  // numPoints
  // triangle even number of points
  // HW range Constraints.
  Core::HWContext& hwc(Core::HWContext::getCurrentThreadHWContext());
  Phoenix::CpiStatusPooler awgBusyPooler(hwc, "AWG_BUSY");
  Core::Resource const &busyRsrcs = awgBusyPooler.appendWaitAndCheckTimeout(pins.GetFilteredTesterBusResource(), prTimeout->GetCache() * 1.0e6);

  const UTL_DSP_WAVEFORM *wf(val.Waveform);
  const FloatM1D &wfData(val.Data);
  const UTL_WAVEFORM_TYPE wfType = wf->GetType();
  const VIForceTypeS wfForceType = (wf->GetForceType() == UTL_VOID) ? (VIForceTypeS)VI_FORCE_V : wf->GetForceType();
  double minConstraint(0.0), maxConstraint(0.0);
  prWfRange->getConstraints(wfForceType, minConstraint, maxConstraint);

  const bool isForceI(wfForceType == VI_FORCE_I);
  const bool isRangeSetByUser = wf->GetIsRangeSetByUser();
  bool ret(true);
  unsigned numGlitchError(0);
  StringS glitchPinStr;
  for (utl_IPinMLIter pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
    const Core::ResourceItem& rsrcItem = pinItr->GetTesterBusResourceItem();
    const SITE site = static_cast<SITE>(rsrcItem.getSiteId());
    const FloatS wfSampleRateS(wf->GetSampleRate()[site]);
    const double wfSampleRate = ((wfSampleRateS == UTL_VOID) || (wfSampleRateS == 0.0)) ? FPVI_WF_SRATE_DEF : (double)wfSampleRateS ; // WFObj
    const UnsignedS wfLoopCntS(wf->GetLoopCount()[site]);
    const unsigned wfLoopCnt = (wfLoopCntS == UTL_VOID) ? FPVI_WF_LOOP_DEF : (unsigned)wfLoopCntS; // WFObj
    const FloatM wfRangeM(wf->GetRange());
    const double wfRange = (wfRangeM == UTL_VOID) ? FPVI_WF_RANGE_DEF : (double)wfRangeM[site] ; // WFObj

    // no default value, if points == UTL_VOID, an error will be reported
    const FloatS wfPoints = [&] () -> FloatS {
      if (wfType == UTL_WAVEFORM_TYPE_ARBITRARY) {
        return FloatS(wfData.GetSize());
      }
      return wf->GetPoints()[site];
    }();

    double minSample(0.0);
    double maxSample(0.0);
    double absMaxSample(0.0);
    bool isLevelValueValid(true);

    if (UTL_WAVEFORM_TYPE_ARBITRARY == wfType) {
      if (wf->GetIsSameDataForAllSites()) {
        const FloatS1D &wfDataS1D(wfData[utl_Sites::GetFirstActiveSite()]);
        const int numData(wfDataS1D.GetSize());

        double val;
        for (int i(0); i < numData; ++i) {
          val = wfDataS1D[i];
          if (val < minSample) {
            minSample = val;
          }
          else if (val > maxSample) {
            maxSample = val;
          }
        }

        absMaxSample = std::max(fabs(minSample), fabs(maxSample));
      }
      else {
        int numSites;
        const SITE *activeSites = utl_Sites::GetActiveSites(numSites);
        for (int siteIdx(0); siteIdx < numSites; ++siteIdx) {
          const SITE site(activeSites[siteIdx]);
          const FloatS1D &wfDataS1D(wfData[site]);
          const int numData(wfDataS1D.GetSize());

          double localMinSample(0.0);
          double localMaxSample(0.0);
          double val;
          for (int i(0); i < numData; ++i) {
            val = wfDataS1D[i];
            if (val < localMinSample) {
              localMinSample = val;
            }
            else if (val > localMaxSample) {
              localMaxSample = val;
            }
          }

          double localAbsMaxSample = std::max(fabs(minSample), fabs(maxSample));
          if (localAbsMaxSample > absMaxSample) {
            minSample = localMinSample;
            maxSample = localMaxSample;
            absMaxSample = localAbsMaxSample;
          }
        }
      }
    }
    else if (UTL_WAVEFORM_TYPE_SINE == wfType) {
      const UTL_DSP_SINE_WAVEFORM *sine(dynamic_cast<UTL_DSP_SINE_WAVEFORM const *> (wf));
      const double wfOffset = (double)(sine->GetOffset()[site]);
      const double wfAmplitude = (double)(sine->GetAmplitude()[site]);
      const double wfFrequency = (double)(sine->GetFrequency()[site]);

      maxSample = (wfOffset + wfAmplitude);
      minSample = (wfOffset - wfAmplitude);
      absMaxSample = std::max(fabs(minSample), fabs(maxSample));

      const double wfSamples = (double)wfPoints;
      const double calcSampleRate = wfSamples * wfFrequency;
      if (calcSampleRate < FPVI_WF_SRATE_MIN || calcSampleRate > FPVI_WF_SRATE_MAX) {
        std::ostringstream stm;
        stm << "Sine Waveform SampleRate (" << calcSampleRate << " = Frequency * Samples) is invalid.";

        UTL_ReportError (UTL_ERR_GENERIC_WARNING,
                        stm.str().c_str(),
                        *pinItr,
                        "Frequency"         , FloatS(wfFrequency),
                        "Samples"           , FloatS(wfSamples),
                        "Minimum SampleRate", FloatS(FPVI_WF_SRATE_MIN),
                        "Maximum SampleRate", FloatS(FPVI_WF_SRATE_MAX),
                        __FILE__, __LINE__);
        ret &= false;
      }
    }
    else {
      FloatS startLevelS(UTL_VOID), endLevelS(UTL_VOID);

      if (UTL_WAVEFORM_TYPE_RAMP == wfType) {
        const UTL_DSP_RAMP_WAVEFORM *ramp(dynamic_cast<UTL_DSP_RAMP_WAVEFORM const *> (wf));
        startLevelS = ramp->GetStartLevel()[site];
        endLevelS = ramp->GetStopLevel()[site];
      }
      else if (UTL_WAVEFORM_TYPE_TRIANGLE == wfType) {
        const UTL_DSP_TRIANGLE_WAVEFORM *triangle(dynamic_cast<UTL_DSP_TRIANGLE_WAVEFORM const *> (wf));
        startLevelS = triangle->GetStartLevel()[site];
        endLevelS = triangle->GetPeakLevel()[site];
      }
      else {
        UTL_ReportError (UTL_ERR_GENERIC_WARNING, "Unsupported Waveform type",
                        NO_SITES, IntS(wfType), __FILE__, __LINE__);
        ret &= false;
      }

      // glitch protection on the selected waveforms associated with the pins
      if (busyRsrcs.hasIntersect(rsrcItem)) {
        if (numGlitchError) {
          glitchPinStr += ", ";   // separate existing message
        }
        glitchPinStr += rsrcItem.getName().c_str();
        ++numGlitchError;
      }

      isLevelValueValid = (UTL_VOID != startLevelS) && (UTL_VOID != endLevelS);
      if ((UTL_WAVEFORM_TYPE_RAMP == wfType) || (UTL_WAVEFORM_TYPE_TRIANGLE == wfType) ) {

        // validate start and end levels valid or not
        if (!isLevelValueValid) {
          UTL_ReportError (UTL_ERR_GENERIC_WARNING,
                          "Invalid start or end level value.",
                          *pinItr,
                          "Start level",        addUnitForValue(startLevelS, isForceI ? "A" : "V"),
                          "Stop or peak level", addUnitForValue(endLevelS  , isForceI ? "A" : "V"),
                          __FILE__, __LINE__);
          ret &= false;
        }

        // validate start and end levels
        if (isLevelValueValid && startLevelS == endLevelS) {
          UTL_ReportError (UTL_ERR_GENERIC_WARNING,
                          "Start and end levels cannot be the same.",
                          *pinItr,
                          "Start level",        addUnitForValue(startLevelS, isForceI ? "A" : "V"),
                          "Stop or peak level", addUnitForValue(endLevelS  , isForceI ? "A" : "V"),
                          __FILE__, __LINE__);
          ret &= false;
        }
      }

      minSample = std::min(startLevelS, endLevelS);
      maxSample = std::max(startLevelS, endLevelS);
      absMaxSample = std::max(fabs(startLevelS), fabs(endLevelS));
    }

    // validate waveform range
    if (isLevelValueValid) {
      const int multiplier = isForceI ?
        channelGangMgrInst.getGangMultiplier(rsrcItem) : 
        channelGangMgrInst.getStackMultiplier(rsrcItem);
      minConstraint *= multiplier;
      maxConstraint *= multiplier;
      if (true == isRangeSetByUser) {
        if ((wfRange < minConstraint) || (wfRange > maxConstraint)) {
          UTL_ReportError (UTL_ERR_GENERIC_WARNING,
                          "User specified waveform range exceeds hardware capability.",
                          *pinItr,
                          "Waveform range", addUnitForValue(wfRange, isForceI ? "A" : "V"),
                          "Min constraint", addUnitForValue(minConstraint, isForceI ? "A" : "V"),
                          "Max constraint", addUnitForValue(maxConstraint, isForceI ? "A" : "V"),
                          __FILE__, __LINE__);
          ret &= false;
        }
        // the magnitube of waveform range should equal to or greater than start/end levels
        if (VI_FORCE_I == wfForceType) {
          const double iRange = HwIRangeInfo(wfRange, channelGangMgrInst.getGangMultiplier(rsrcItem)).getGangRange();

          if (iRange < absMaxSample) {
            UTL_ReportError (UTL_ERR_GENERIC_WARNING,
                            "The magnitude of the waveform data is out of Waveform current range.",
                            *pinItr,
                            "Minimum waveform value", addUnitForValue(minSample, "A"),
                            "Maximum waveform value", addUnitForValue(maxSample, "A"),
                            "Waveform current range", addUnitForValue(iRange, "A"),
                            __FILE__, __LINE__);
          }
        }
        else {
          const double vRange = HwFVRangeInfo(wfRange, channelGangMgrInst.getStackMultiplier(rsrcItem)).getStackRange();
          if (vRange < absMaxSample) {
            UTL_ReportError (UTL_ERR_GENERIC_WARNING,
                            "The magnitude of the waveform data is out of Waveform voltage range.",
                            *pinItr,
                            "Minimum waveform value", addUnitForValue(minSample, "V"),
                            "Maximum waveform value", addUnitForValue(maxSample, "V"),
                            "Waveform voltage range", addUnitForValue(vRange, "V"),
                            __FILE__, __LINE__);
          }
        }
      }
      else {
        // Range determined by min/max start and end levels
        if ((minSample < minConstraint) || (maxSample > maxConstraint)) {
          UTL_ReportError (UTL_ERR_GENERIC_WARNING,
                          "Defined waveform range exceeds hardware capability.",
                          *pinItr,
                          "Waveform Min sample", addUnitForValue(minSample, isForceI ? "A" : "V"),
                          "Waveform Max sample", addUnitForValue(maxSample, isForceI ? "A" : "V"),
                          "Min constraint",      addUnitForValue(minConstraint, isForceI ? "A" : "V"),
                          "Max constraint",      addUnitForValue(maxConstraint, isForceI ? "A" : "V"),
                          __FILE__, __LINE__);
        }
      }
    }

    // validate waveform attributes
    if (UTL_WAVEFORM_TYPE_SINE != wfType) {
      if (wfSampleRate < FPVI_WF_SRATE_MIN || wfSampleRate > FPVI_WF_SRATE_MAX) {
        UTL_ReportError (UTL_ERR_GENERIC_WARNING,
                        "Waveform SampleRate is invalid.",
                        *pinItr,
                        "SampleRate"        , FloatS(wfSampleRate),
                        "Minimum SampleRate", FloatS(FPVI_WF_SRATE_MIN),
                        "Maximum SampleRate", FloatS(FPVI_WF_SRATE_MAX),
                        __FILE__, __LINE__);
        ret &= false;
      }
    }
    if (wfLoopCnt > FPVI_WF_LOOP_MAX) { // loopCnt is unsigned value
      UTL_ReportError (UTL_ERR_GENERIC_WARNING,
                      "Waveform loop count is invalid.",
                      *pinItr,
                      "Loop count"        , FloatS(wfLoopCnt),
                      "Minimum Loop count", FloatS(FPVI_WF_LOOP_MIN),
                      "Maximum Loop count", FloatS(FPVI_WF_LOOP_MAX),
                      __FILE__, __LINE__);
      ret &= false;
    }
    if (UTL_VOID == wfPoints || (UTL_WAVEFORM_TYPE_ARBITRARY == wfType && wfPoints > FPVI_WF_ARBITRARY_INDEX_MAX) || wfPoints < FPVI_WF_SAMPLES_MIN || wfPoints > FPVI_WF_SAMPLES_MAX) {
      if (UTL_WAVEFORM_TYPE_ARBITRARY == wfType) { // error message for arbitrary waveform
        UTL_ReportError (UTL_ERR_GENERIC_WARNING,
                        "Arbitrary waveform number of samples is out of limitation.",
                        *pinItr,
                        "Number of samples"        , FloatS(wfPoints),
                        "Maximum Number of samples", FloatS(FPVI_WF_ARBITRARY_INDEX_MAX),
                        __FILE__, __LINE__);
      }
      else {
        UTL_ReportError (UTL_ERR_GENERIC_WARNING,
                        "Waveform number of samples is invalid.",
                        *pinItr,
                        "Number of samples"        , FloatS(wfPoints),
                        "Minimum Number of samples", FloatS(FPVI_WF_SAMPLES_MIN),
                        "Maximum Number of samples", FloatS(FPVI_WF_SAMPLES_MAX),
                        __FILE__, __LINE__);
      }
      ret &= false;
    }
    // validate triangle waveform should use even number of samples
    if (UTL_VOID != wfPoints && UTL_WAVEFORM_TYPE_TRIANGLE == wfType && ((unsigned)wfPoints & 1)) {
     UTL_ReportError (UTL_ERR_GENERIC_WARNING,
                     "Triangle waveform must have an even number of samples.",
                     *pinItr,
                     "Number of samples", FloatS(wfPoints),
                     __FILE__, __LINE__);
     ret &= false;
    } 
  } // end of pins loop

  // collect all the busy or armed pins and report an error
  if (ret && numGlitchError) {
    UTL_ReportError(UTL_ERR_GENERIC_WARNING,
                    "Cannot load waveform while the waveform is armed or busy.",
                    *prMgr->GetCurrentPins(),
                    NO_SITES,
                    "Busy pin resources", glitchPinStr,
                    __FILE__, __LINE__);
    ret &= false;
  }

  return ret;
}

void FPVI_PR_WAVEFORM_LOAD::Write(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value)
{
  DO_PROFILE(Profiler profiler("FPVI_PR_WAVEFORM_LOAD::Write"));

  UTL_VI_WAVEFORM_LOAD_STRUCT const &val(static_cast<UTL_VI_WAVEFORM_LOAD_STRUCT const &>(value));
  UTL_DSP_WAVEFORM *wf(val.Waveform);  // cannot be const because may set range.
  const FloatM1D &wfData(val.Data);
  UTL_WAVEFORM_TYPE wfType = wf->GetType();

  Core::Resource rsrc(pins.GetFilteredTesterBusResource()); // TODO gang/stack case?
  FPVIWFMgr::getInstanceNC().load(rsrc, wf);

  const bool isRangeSetByUser = wf->GetIsRangeSetByUser();
  FloatM wfRangeM;

  if (false == isRangeSetByUser) {
    FloatM startLevelM, endLevelM;
    double absMaxSample(0.0);
    if (UTL_WAVEFORM_TYPE_RAMP == wfType) {
      const UTL_DSP_RAMP_WAVEFORM *ramp(dynamic_cast<UTL_DSP_RAMP_WAVEFORM const *> (wf));
      startLevelM = ramp->GetStartLevel();
      endLevelM = ramp->GetStopLevel();
    }
    else if (UTL_WAVEFORM_TYPE_TRIANGLE == wfType) {
      const UTL_DSP_TRIANGLE_WAVEFORM *triangle(dynamic_cast<UTL_DSP_TRIANGLE_WAVEFORM const *> (wf));
      startLevelM = triangle->GetStartLevel();
      endLevelM = triangle->GetPeakLevel();
    }
    else if (UTL_WAVEFORM_TYPE_SINE == wfType) {
      const UTL_DSP_SINE_WAVEFORM *sine(dynamic_cast<UTL_DSP_SINE_WAVEFORM const *> (wf));
      const FloatM wfOffsetM = sine->GetOffset();
      const FloatM wfAmplitudeM = sine->GetAmplitude();
      startLevelM = wfOffsetM + wfAmplitudeM; // max level
      endLevelM = wfOffsetM - wfAmplitudeM; // min level

      SITE site = utl_Sites::GetFirstActiveSite();
      const double startLevel = (double)startLevelM[site];
      const double endLevel = (double)endLevelM[site];
      wfRangeM = std::max(fabs(startLevel), fabs(endLevel));

      // points value is multiple of embedded sine wf table, could be generated by FPGA with parameters
      const unsigned wfPoints = sine->GetPoints()[site];
      const bool useTable = (wfPoints >= 4) && (wfPoints <= FPVI_WF_SINE_SAMPLES) && (FPVI_WF_SINE_SAMPLES % wfPoints == 0);

      // if has DC offset, or cannot generate wf by parameters, handle sine wf as arbitrary wf
      if ((wfOffsetM != 0.0) || (!useTable)) {
        // write waveform data to RAM
        Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
        Core::Register &reg(hwc.getRegister());
        FPVIWFMgr::getInstanceNC().writeRAM(rsrc, reg, wf, wfRangeM, wfData);
      }
    }
    else if (UTL_WAVEFORM_TYPE_ARBITRARY == wfType) {
      if (wf->GetIsSameDataForAllSites()) {
        const FloatS1D &wfDataS1D(wfData[utl_Sites::GetFirstActiveSite()]);
        const int numData(wfDataS1D.GetSize());

        double minLevel(0.0);
        double maxLevel(0.0);
        double val;

        for (int i(0); i < numData; ++i) {
          val = wfDataS1D[i];
          if (val < minLevel) {
            minLevel = val;
          }
          else if (val > maxLevel) {
            maxLevel = val;
          }
        }

        startLevelM = minLevel;
        endLevelM = maxLevel;
        wfRangeM = std::max(fabs(minLevel), fabs(maxLevel));
      }
      else {
        int numSites;
        const SITE *activeSites = utl_Sites::GetActiveSites(numSites);
        for (int siteIdx(0); siteIdx < numSites; ++siteIdx) {
          const SITE site(activeSites[siteIdx]);
          const FloatS1D &wfDataS1D(wfData[site]);
          const int numData(wfDataS1D.GetSize());

          double minLevel(0.0);
          double maxLevel(0.0);
          double val;

          for (int i(0); i < numData; ++i) {
            val = wfDataS1D[i];
            if (val < minLevel) {
              minLevel = val;
            }
            else if (val > maxLevel) {
              maxLevel = val;
            }
          }

          startLevelM[site] = minLevel;
          endLevelM[site] = maxLevel;
          absMaxSample = std::max(fabs(minLevel), fabs(maxLevel));
          wfRangeM[site] = absMaxSample;
        }
      }

      // write waveform data to RAM
      Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
      Core::Register &reg(hwc.getRegister());
      FPVIWFMgr::getInstanceNC().writeRAM(rsrc, reg, wf, wfRangeM, wfData);
    }

    bool const isScalarMode(SV_SCALAR_S == startLevelM.GetDataConfig() && SV_SCALAR_S == endLevelM.GetDataConfig());
    double startLevel(0.0), endLevel(0.0);
    if (isScalarMode) {
      startLevel = startLevelM.GetScalarValue();
      endLevel = endLevelM.GetScalarValue();
      absMaxSample = std::max(fabs(startLevel), fabs(endLevel));
      wfRangeM = absMaxSample;
    }

    int numSites;
    const SITE *activeSites = utl_Sites::GetActiveSites(numSites);
    for (int i(0); i < numSites; ++i) {
      SITE site(activeSites[i]); // TODO which way faster? {for(int) sites[]} or SiteIter?

      if (!isScalarMode) {
        startLevel = startLevelM[site];
        endLevel = endLevelM[site];
        absMaxSample = std::max(fabs(startLevel), fabs(endLevel));
        wfRangeM[site] = absMaxSample;
      }

      for (utl_IPinMLIter pinItr = pins.Begin(site); !pinItr.End(); ++pinItr) {
        wf->SetStatus(pinItr->GetPgid(), site, UTL_WAVEFORM_STATUS::UTL_WAVEFORM_STATUS_LOADED);
      }
    }

    wf->SetRange(wfRangeM);
  }
  else {
    if (UTL_WAVEFORM_TYPE_SINE == wfType) {
      const UTL_DSP_SINE_WAVEFORM *sine(dynamic_cast<UTL_DSP_SINE_WAVEFORM const *> (wf));
      const FloatM wfOffsetM = sine->GetOffset();

      // points value is multiple of embedded sine wf table, could be generated by FPGA with parameters
      SITE site = utl_Sites::GetFirstActiveSite();
      const unsigned wfPoints = sine->GetPoints()[site];
      const bool useTable = (wfPoints >= 4) && (wfPoints <= FPVI_WF_SINE_SAMPLES) && (FPVI_WF_SINE_SAMPLES % wfPoints == 0);

      // if has DC offset, or cannot generate wf by parameters, handle sine wf as arbitrary wf
      if ((wfOffsetM != 0.0) || (!useTable)) {
        // write waveform data to RAM
        Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
        Core::Register &reg(hwc.getRegister());
        FPVIWFMgr::getInstanceNC().writeRAM(rsrc, reg, wf, wf->GetRange(), wfData);
      }
    }
    else if (UTL_WAVEFORM_TYPE_ARBITRARY == wfType) {
      wfRangeM = wf->GetRange();
      // write waveform data to RAM
      Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
      Core::Register &reg(hwc.getRegister());
      FPVIWFMgr::getInstanceNC().writeRAM(rsrc, reg, wf, wfRangeM, wfData);
    }

    int numSites;
    const SITE *activeSites = utl_Sites::GetActiveSites(numSites);
    for (int i(0); i < numSites; ++i) {
      SITE site(activeSites[i]);

      for (utl_IPinMLIter pinItr = pins.Begin(site); !pinItr.End(); ++pinItr) {
        wf->SetStatus(pinItr->GetPgid(), site, UTL_WAVEFORM_STATUS::UTL_WAVEFORM_STATUS_LOADED);
      }
    }
  }

  if (UTL_WAVEFORM_TYPE_ARBITRARY == wfType) {
    wf->SetPoints(wfData.GetSize());
  }
}

FPVI_PR_WAVEFORM_PREPARE::FPVI_PR_WAVEFORM_PREPARE(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) :
  UTL_PROPERTY_INT_PINML(propertyId, usageFlags),
  prWfLoop(nullptr), prWfSamples(nullptr), prWfSrate(nullptr), prWfRange(nullptr)
{
}

void FPVI_PR_WAVEFORM_PREPARE::setProperties(FPVI_PR_UNSIGNED_MUX_PM1D *lprWfLoop,
                                             FPVI_PR_UNSIGNED_MUX_PM1D *lprWfSamples,
                                             FPVI_PR_FLOAT_MUX_PM1D *lprWfSrate,
                                             FPVI_PR_WAVEFORM_RANGE *lprWfRange,
                                             FPVI_PR_PREPARED_SOURCE_TRIGGER_TYPE *lprPreparedSourceTriggerType,
                                             UTL_PROPERTY_INT_MUX_PM1D *lprPreparedSourceTriggerSyncLine,
                                             UTL_PROPERTY_STRING_MUX_PM1D *lprPreparedSourceTriggerSyncRef,
                                             FPVI_PR_TIMEOUT *lprTimeout,
                                             FPVI_PR_FLOAT_MUX_PM1D const *lprForceIRange,
                                             FPVI_PR_FLOAT_MUX_PM1D const *lprForceVRange,
                                             FPVI_PR_FORCE_TYPE const *lprForceType,
                                             FPVI_PR_TRIGGER_STATUS const *lprSourceTriggerStatusStart,
                                             FPVI_PR_TRIGGER_STATUS const *lprSourceTriggerStatusStep,
                                             FPVI_PR_TRIGGER_STATUS const *lprSourceTriggerStatusGate,
                                             UTL_PROPERTY_STRING_MUX_PM1D const *lprSourceTriggerSyncRefStart,
                                             UTL_PROPERTY_STRING_MUX_PM1D const *lprSourceTriggerSyncRefStep,
                                             UTL_PROPERTY_STRING_MUX_PM1D const *lprSourceTriggerSyncRefGate,
                                             UTL_PROPERTY_INT_MUX_PM1D const *lprSourceTriggerSyncRefLineStart,
                                             UTL_PROPERTY_INT_MUX_PM1D const *lprSourceTriggerSyncRefLineStep,
                                             UTL_PROPERTY_INT_MUX_PM1D const *lprSourceTriggerSyncRefLineGate)
{
  prWfLoop = lprWfLoop;
  prWfSamples = lprWfSamples;
  prWfSrate = lprWfSrate;
  prWfRange = lprWfRange;
  prPreparedSourceTriggerType = lprPreparedSourceTriggerType;
  prPreparedSourceTriggerSyncLine = lprPreparedSourceTriggerSyncLine;
  prPreparedSourceTriggerSyncRef = lprPreparedSourceTriggerSyncRef;
  prTimeout = lprTimeout;
  prForceIRange = lprForceIRange;
  prForceVRange = lprForceVRange;
  prForceType = lprForceType;
  prSourceTriggerStatusStart = lprSourceTriggerStatusStart;
  prSourceTriggerStatusStep = lprSourceTriggerStatusStep;
  prSourceTriggerStatusGate = lprSourceTriggerStatusGate;
  prSourceTriggerSyncRefStart = lprSourceTriggerSyncRefStart;
  prSourceTriggerSyncRefStep = lprSourceTriggerSyncRefStep;
  prSourceTriggerSyncRefGate = lprSourceTriggerSyncRefGate;
  prSourceTriggerSyncRefLineStart = lprSourceTriggerSyncRefLineStart;
  prSourceTriggerSyncRefLineStep = lprSourceTriggerSyncRefLineStep;
  prSourceTriggerSyncRefLineGate = lprSourceTriggerSyncRefLineGate;
}

bool FPVI_PR_WAVEFORM_PREPARE::Validate(utl_IPinML const &pins, int const &value) const
{
  DO_PROFILE(Profiler profiler("FPVI_PR_WAVEFORM_PREPARE::Validate"));

  if (!channelGangMgrInst.isAllMasterPins(pins)) {
    UTL_ReportError(UTL_ERR_INVALID_PIN,
                    "It is not allowed to prepare waveform with non-master pin.",
                    *prMgr->GetCurrentPins(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
    return false;
  }

  bool ret(true);

  // fill instWFMap
  // no last win for now...
  instWFMap.clear();
  isPrepareWaveformScalar = true;
  auto wfVector = genSelectInfoFromUtlWaveformMgr();
  Core::Resource remainRsrcs(pins.GetFilteredTesterBusResource());

  Cosmos::BitMask usedChannels;
  for (int i = wfVector.size() - 1; i >= 0; --i) {
    Core::Resource rsrcs = wfVector[i].second;
    rsrcs &= remainRsrcs;        // filter processed resources
    if (rsrcs.empty()) continue; // all resources are processed by other waveforms

    for (Core::RsrcItemIter rItr(rsrcs); !rItr.atEnd(); ++rItr) {
      Core::ResourceItem const &rsrcItem(rItr->getFirstResourceItem());
      const int instance(resourceMap.findInstance(rsrcItem));
      const int channelIndex(instance / NUM_RESOURCES_PER_CHANNEL_FPVI);
      if (!usedChannels[channelIndex]) {
        usedChannels += channelIndex;
        instWFMap[instance] = wfVector[i].first;
      }
    }

    remainRsrcs -= rsrcs;
  }

  int numGlitchError(0);
  StringS glitchPinStr;

  Core::HWContext& hwc(Core::HWContext::getCurrentThreadHWContext());
  Phoenix::CpiStatusPooler awgBusyPooler(hwc, "AWG_BUSY");
  Core::Resource const &busyRsrcs = awgBusyPooler.appendWaitAndCheckTimeout(pins.GetFilteredTesterBusResource(), prTimeout->GetCache() * 1.0e6); // wait until measure is done

  bool isFirstChangedPiter(true);
  for (utl_IPinMLIter pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
    const int instance = pinItr->GetInstance();
    auto mapItr = instWFMap.find(instance);
    if (mapItr == instWFMap.end()) continue;

    const Core::ResourceItem& rsrcItem = pinItr->GetTesterBusResourceItem();
    const SITE site = static_cast<SITE>(rsrcItem.getSiteId());
    const UTL_DSP_WAVEFORM* wf = mapItr->second;
    double wfSampleRate = [&] (const FloatS &wfSampleRateS) -> double {
      return (UTL_VOID == wfSampleRateS) ? prWfSrate->GetCache(instance) : // keep the last prepared value, if not prepared, use default
             (0.0      == wfSampleRateS) ? FPVI_WF_SRATE_DEF : // use the default value
                                           (double)wfSampleRateS ; // use the value from WFObj
      } (wf->GetSampleRate()[site]);
    const unsigned wfLoopCnt = [&] (const UnsignedS &wfLoopCntS) {
      return (UTL_VOID == wfLoopCntS) ? prWfLoop->GetCache(instance) : // keep the last prepared value, if not prepared, use default
                                        (unsigned)wfLoopCntS ; // use the value from WFObj
      } (wf->GetLoopCount()[site]);
    unsigned wfPoints = wf->GetPoints()[site];
    const UTL_WAVEFORM_TYPE wfType = wf->GetType();
    const VIForceTypeS wfForceType = (UTL_VOID == wf->GetForceType()) ? (VIForceTypeS)VI_FORCE_V : wf->GetForceType();
    const bool isForceI(wfForceType == VI_FORCE_I);
    const bool isRangeSetByUser = wf->GetIsRangeSetByUser();
    const double wfRange = [&] (const FloatS &wfRangeS) -> double {
      return (UTL_VOID != wfRangeS) ? (double)wfRangeS :
             isForceI ? FPVI_IRANGE_DEF : FPVI_FVRANGE_DEF ;
      } (wf->GetRange()[site]);

    double startLevel(0.0), endLevel(0.0);
    bool isSameForceType(true);
    bool isExpandedSineWaveform(false);
    double stepSize(0.0);
    double amplitude(0.0);
    unsigned int hwWFTypeVal(AWG_CSR_TR_ERR);
    if (UTL_WAVEFORM_TYPE_RAMP == wfType) {
      const UTL_DSP_RAMP_WAVEFORM *ramp(dynamic_cast<UTL_DSP_RAMP_WAVEFORM const *> (wf));
      startLevel = ramp->GetStartLevel()[site];
      endLevel = ramp->GetStopLevel()[site];
      hwWFTypeVal = 0;
      stepSize = (endLevel - startLevel) / (wfPoints - 1);
    }
    else if (UTL_WAVEFORM_TYPE_TRIANGLE == wfType) {
      const UTL_DSP_TRIANGLE_WAVEFORM *triangle(dynamic_cast<UTL_DSP_TRIANGLE_WAVEFORM const *> (wf));
      startLevel = triangle->GetStartLevel()[site];
      endLevel = triangle->GetPeakLevel()[site];
      hwWFTypeVal = 3;
      stepSize = (endLevel - startLevel) / (wfPoints / 2);
    }
    else if (UTL_WAVEFORM_TYPE_SINE == wfType) {
      const UTL_DSP_SINE_WAVEFORM *sine(dynamic_cast<UTL_DSP_SINE_WAVEFORM const *> (wf));
      const FPVIWFMgr::WFData* wfData = FPVIWFMgr::getInstance().getWfData(wf);
      const double wfPhase = (double)(sine->GetPhase()[site]);
      const double wfFrequency = (double)(sine->GetFrequency()[site]);

      auto phase2Start = [] (double phase, unsigned length) -> double {
        constexpr double PI(M_PI);
        return static_cast<unsigned>(static_cast<int>(phase * length / (2 * PI)));
      };

      isExpandedSineWaveform = wfData ? (wfData->activedMap.size() > 0) : false; // sine wf has arbitrary data
      const double wfSamples = (double)wfPoints;
      const double calcSampleRate = wfSamples * wfFrequency;
      if (UTL_DRIVER_MANAGER::IsExtendedValidation()) { // validate samplerate is the same with freq * points
        if (wfSampleRate != calcSampleRate) {
          std::ostringstream stm;
          stm << "FPVI Extended Validation Warning:\n" <<
            "SampleRate from VI.SetWaveformSampleRate is not the same as calculated sine waveform sample rate, the sine waveform sample rate is calculated by samples * frequency" <<
            "Pin: " << pinItr->GetPinName() << "\n" <<
            "Waveform: " << sine->GetName() << "\n" <<
            "Frequency: " << wfFrequency << "\n" <<
            "Samples: " << wfSamples << "\n" <<
            "Calcluated SampleRate: " << calcSampleRate << "\n" <<
            "SampleRate: " << wfSampleRate << "\n";
          UTL_ReportWarning(stm.str().c_str());
        }
      }

      wfSampleRate = calcSampleRate;
      if (isExpandedSineWaveform) {
        startLevel = 0;
        endLevel = wfPoints - 1;
        stepSize = 1;
        hwWFTypeVal = 2;
      }
      else {
        startLevel = phase2Start(wfPhase, FPVI_WF_SINE_SAMPLES);
        endLevel = FPVI_WF_SINE_INDEX_DEF;
        stepSize = FPVI_WF_SINE_SAMPLES / wfPoints;
        amplitude = (double)(sine->GetAmplitude()[site]);
        hwWFTypeVal = 1;
      }
    }
    else if (UTL_WAVEFORM_TYPE_ARBITRARY == wfType) {
      const FPVIWFMgr::WFData* wfData = FPVIWFMgr::getInstance().getWfData(wf);
      if (channelGangMgrInst.isGanged(rsrcItem)) { // write wf data to ganged/stacked master/slave channels
        Core::Resource expandedRsrc;
        channelGangMgrInst.expandRsrc(expandedRsrc, rsrcItem);

        bool isFirstValues(true);
        for (Core::RsrcItemIter expandedItr(expandedRsrc); !expandedItr.atEnd(); ++expandedItr) {
          const Core::ResourceItem &rItem(expandedItr->getFirstResourceItem());
          const int instance(resourceMap.findInstance(rItem));
          const int channelIndex(instance / NUM_RESOURCES_PER_CHANNEL_FPVI);
          FPVIMemoryMgr &chMemoryMgr(getMemoryMgr(channelIndex));
          FPVIMemoryMgr::BlockID id = wfData->findBlockID(rItem);
          FPVIMemoryMgr::Block &block(chMemoryMgr.getBlock(id));

          if (wf->GetIsSelectionUsed()) {
            if (isFirstValues) {
              startLevel = block.begin + wf->GetSelectionStartOffset()[site];
              endLevel = startLevel + wf->GetSelectionCount()[site] - 1;
              wfPoints = wf->GetSelectionCount()[site];
              isFirstValues = false;
            }
            else {
              const double siteStartLevel = block.begin + wf->GetSelectionStartOffset()[site];
              const double siteEndLevel = startLevel + wf->GetSelectionCount()[site] - 1;
              if ((startLevel != siteStartLevel) || (endLevel != siteEndLevel)) {
                isPrepareWaveformScalar = false; // write register in non-scalar way
              }
            }
          }
          else {
            if (isFirstValues) {
              startLevel = block.begin;
              endLevel = startLevel + block.size - 1;
            }
            else {
              const double siteStartLevel = block.begin;
              const double siteEndLevel = siteStartLevel + block.size - 1;
              if ((startLevel != siteStartLevel) || (endLevel != siteEndLevel)) {
                isPrepareWaveformScalar = false; // write register in non-scalar way
              }
            }
          }
        }
      }
      else {
        FPVIMemoryMgr::BlockID id = wfData->findBlockID(rsrcItem);
        if (FPVIMemoryMgr::isValidBlockID(id)) {
          const int instance(resourceMap.findInstance(rsrcItem));
          const int channelIndex(instance / NUM_RESOURCES_PER_CHANNEL_FPVI);
          FPVIMemoryMgr &chMemoryMgr(getMemoryMgr(channelIndex));
          FPVIMemoryMgr::Block &block(chMemoryMgr.getBlock(id));

          if (wf->GetIsSelectionUsed()) {
            startLevel = block.begin + wf->GetSelectionStartOffset()[site];
            endLevel = startLevel + wf->GetSelectionCount()[site] - 1;
            wfPoints = wf->GetSelectionCount()[site];
          }
          else {
            startLevel = block.begin;
            endLevel = startLevel + block.size - 1;
          }
        }
      }
      hwWFTypeVal = 2;
      stepSize = 1;
    }
    else {
      UTL_ReportError(UTL_ERR_GENERIC_WARNING, "Unsupported Waveform type",
                      NO_SITES, IntS(wfType), __FILE__, __LINE__);
      ret &= false;
    }

    if (isFirstChangedPiter) {
      scalarPrepareWfSampleRate = wfSampleRate;
      scalarPrepareWfLoopCnt = wfLoopCnt;
      scalarPrepareWfPoints = wfPoints;
      scalarPrepareWfForceType = wfForceType;
      scalarPrepareWfIsRangeSetByUser = isRangeSetByUser;
      scalarExpandedSineWaveform = isExpandedSineWaveform;
      scalarPrepareWfRange = wfRange;
      scalarPrepareWfStartLevel = startLevel;
      scalarPrepareWfEndLevel = endLevel;
      scalarPrepareWfStepSize = stepSize;
      scalarPrepareWfAmplitude = amplitude;
      scalarPrepareWfHwWFTypeVal = hwWFTypeVal;
      isFirstChangedPiter = !isFirstChangedPiter;
    }
    else if (isPrepareWaveformScalar) {
      if ( // Check most likely things to be different before things least likely to be different
        (startLevel != scalarPrepareWfStartLevel) ||
        (endLevel != scalarPrepareWfEndLevel) ||
        (wfPoints != scalarPrepareWfPoints) ||
        (stepSize != scalarPrepareWfStepSize) ||
        (wfSampleRate != scalarPrepareWfSampleRate) ||
        (wfLoopCnt != scalarPrepareWfLoopCnt) ||
        (wfForceType != scalarPrepareWfForceType) ||
        (hwWFTypeVal != scalarPrepareWfHwWFTypeVal) ||
        (isRangeSetByUser != scalarPrepareWfIsRangeSetByUser) ||
        (isExpandedSineWaveform != scalarExpandedSineWaveform) ||
        (wfRange != scalarPrepareWfRange) ) isPrepareWaveformScalar = false;
    }

    const double minSample = std::min(startLevel, endLevel);
    const double maxSample = std::max(startLevel, endLevel);
    const double absMaxSample = std::max(fabs(startLevel), fabs(endLevel));

    // check the waveform status to make sure it has been loaded before start
    if (wf->GetStatus(pinItr->GetPgid(), pinItr->GetSite()) < UTL_WAVEFORM_STATUS_LOADED) {
      UTL_ReportError(UTL_ERR_INVALID_CONTEXT, "To prepare a waveform, it must be loaded first.",
                      pinItr->GetSite(), UTL_VOID, __FILE__, __LINE__);
      ret &= false;
      continue;
    }

    // glitch protection on the selected waveforms associated with the pins
    if (busyRsrcs.hasIntersect(rsrcItem)) {
      if (numGlitchError) {
        glitchPinStr += ", ";   // separate existing message
      }
      glitchPinStr += rsrcItem.getName().c_str();
      ++numGlitchError;
    }

    // validate forceType
    if (prForceType->GetCache(instance) != wfForceType) {
      UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                      "Waveform force type is different from the pin force type.",
                      *pinItr,
                      "Waveform force type", VIForceTypeS(wfForceType),
                      "Pin force type"     , VIForceTypeS(prForceType->GetCache(instance)),
                      __FILE__, __LINE__);
      ret &= false;
      isSameForceType = false;
    }

    // validate range
    if (isSameForceType && 
        (UTL_WAVEFORM_TYPE_ARBITRARY != wfType) &&
        (UTL_WAVEFORM_TYPE_SINE != wfType) ) { // no need to check the range if the pin force type and waveform force type are different
      if (isForceI) {
        const int gangFactor = channelGangMgrInst.getGangMultiplier(rsrcItem);
        const double chIRange = HwIRangeInfo(prForceIRange->GetCache(instance), gangFactor).getGangRange();
        const double wfIRange = HwIRangeInfo(wfRange, gangFactor).getGangRange();

        if (isRangeSetByUser && wfIRange != chIRange) {
          UTL_ReportError (UTL_ERR_INVALID_SETUP,
                          "Waveform range is different from the force current range.",
                          *pinItr,
                          "Waveform range", addUnitForValue(wfIRange, "A"),
                          "Force range"   , addUnitForValue(chIRange, "A"),
                          __FILE__, __LINE__);
          ret &= false;
        }
        if (absMaxSample > chIRange ) {
          UTL_ReportError (UTL_ERR_PARAMETER_OUT_OF_RANGE,
                          "The magnitude of the waveform data is out of force current range.",
                          *pinItr,
                          "Minimum waveform value", addUnitForValue(minSample, "A"),
                          "Maximum waveform value", addUnitForValue(maxSample, "A"),
                          "Force current range"   , addUnitForValue(chIRange, "A"),
                          __FILE__, __LINE__);
          ret &= false;
        }
      }
      else {
        const int stackFactor = channelGangMgrInst.getStackMultiplier(rsrcItem);
        const double chVRange = HwFVRangeInfo(prForceVRange->GetCache(instance), stackFactor).getStackRange();
        const double wfVRange = HwFVRangeInfo(wfRange, stackFactor).getStackRange();

        if (isRangeSetByUser && chVRange != wfVRange) {
          UTL_ReportError (UTL_ERR_INVALID_SETUP,
                          "Waveform range is different from the force voltage range.",
                          *pinItr,
                          "Waveform range", addUnitForValue(wfVRange, "V"),
                          "Force range",    addUnitForValue(chVRange, "V"),
                          __FILE__, __LINE__);
          ret &= false;
        }
        if (absMaxSample > chVRange) {
          UTL_ReportError (UTL_ERR_PARAMETER_OUT_OF_RANGE,
                          "The magnitude of the waveform data is out of force voltage range.",
                          *pinItr,
                          "Minimum waveform value", addUnitForValue(minSample, "V"),
                          "Maximum waveform value", addUnitForValue(maxSample, "V"),
                          "Force voltage range"   , addUnitForValue(chVRange, "V"),
                          __FILE__, __LINE__);
          ret &= false;
        }
      }
    }

    // validate waveform attributes
    if (UTL_WAVEFORM_TYPE_SINE != wfType) {
      if (wfSampleRate < FPVI_WF_SRATE_MIN || wfSampleRate > FPVI_WF_SRATE_MAX) {
        UTL_ReportError (UTL_ERR_PARAMETER_OUT_OF_RANGE,
                        "Waveform SampleRate out of range.",
                        *pinItr,
                        "SampleRate"        , FloatS(wfSampleRate),
                        "Minimum SampleRate", FloatS(FPVI_WF_SRATE_MIN),
                        "Maximum SampleRate", FloatS(FPVI_WF_SRATE_MAX),
                        __FILE__, __LINE__);
        ret &= false;
      }
    }
    if (wfLoopCnt > FPVI_WF_LOOP_MAX) { // loopCnt is unsigned value
      UTL_ReportError (UTL_ERR_PARAMETER_OUT_OF_RANGE,
                      "Waveform loop count out of range.",
                      *pinItr,
                      "Loop count"        , FloatS(wfLoopCnt),
                      "Minimum Loop count", FloatS(FPVI_WF_LOOP_MIN),
                      "Maximum Loop count", FloatS(FPVI_WF_LOOP_MAX),
                      __FILE__, __LINE__);
      ret &= false;
    }
    if (wfPoints < FPVI_WF_SAMPLES_MIN || wfPoints > FPVI_WF_SAMPLES_MAX) {
      UTL_ReportError (UTL_ERR_PARAMETER_OUT_OF_RANGE,
                      "Waveform number of samples out of range.",
                      *pinItr,
                      "Number of samples"        , FloatS(wfPoints),
                      "Minimum Number of samples", FloatS(FPVI_WF_SAMPLES_MIN),
                      "Maximum Number of samples", FloatS(FPVI_WF_SAMPLES_MAX),
                      __FILE__, __LINE__);
      ret &= false;
    }

    // validate the difference between start and stop level cannot be less than 1 lsb
    if ((UTL_WAVEFORM_TYPE_ARBITRARY != wfType) && (UTL_WAVEFORM_TYPE_SINE != wfType)) {
      int multiplier(1); // gang/stack multiplier
      if (isSameForceType) {
        if (isForceI) {
          const int gangFactor = channelGangMgrInst.getGangMultiplier(rsrcItem);
          RangeInfo const &rangeFI(getHwRange(prForceIRange->GetCache(instance) / gangFactor, rangesFI));

          multiplier = gangFactor;
          // validate the max step size
          const double stepLsb = AWG_STEP_SZ_VAL_LSB_arr[rangeFI.awgIdx];
          const long steps = lround(stepSize / (gangFactor * stepLsb));
          if (steps > INT_MAX || steps < INT_MIN) { // 32bits AWG_STEP_SZ
              UTL_ReportError(UTL_ERR_INVALID_SETUP,
                              "Defined waveform step size exceeds hardware capability.",
                              *pinItr,
                              "User step size"   , FloatS(steps),
                              "Maximum step size", FloatS(INT_MAX * stepLsb),
                              "Minimum step size", FloatS(INT_MIN * stepLsb),
                              __FILE__, __LINE__);
              ret &= false;
          }

          unsigned startRegVal = encodeAwgVal(computeCalVal(rsrcItem, rangeFI.calIdx, startLevel), AWG_START_VAL_LSB_arr[rangeFI.awgIdx], AWG_START_VAL, AWG_START_VAL_OFFSET);
          unsigned endRegVal = encodeAwgVal(computeCalVal(rsrcItem, rangeFI.calIdx, endLevel), AWG_END_VAL_LSB_arr[rangeFI.awgIdx], AWG_END_VAL, AWG_END_VAL_OFFSET);
          if (startRegVal == endRegVal) {
            UTL_ReportError(UTL_ERR_INVALID_SETUP,
                            "The difference between start level and stop(or peak) level cannot be less than 1 lsb.",
                            *pinItr,
                            "Start level",        addUnitForValue(startLevel, "A"),
                            "Stop or peak level", addUnitForValue(endLevel,   "A"),
                            "Lsb value",          FloatS(AWG_END_VAL_LSB_arr[rangeFI.awgIdx]),
                            __FILE__, __LINE__);
            ret &= false;
          }
        }
        else { //VI_FORCE_V == wfForceType
          const int stackFactor = channelGangMgrInst.getStackMultiplier(rsrcItem);
          RangeInfo const &rangeFV(getHwRange(prForceVRange->GetCache(instance) / stackFactor, rangesFV));

          // validate the max step size
          multiplier = stackFactor;
          const double stepLsb = AWG_STEP_SZ_VAL_LSB_arr[rangeFV.awgIdx];
          const long steps = lround(stepSize / stackFactor / stepLsb);
          if (steps > INT_MAX || steps < INT_MIN) { // 32bits AWG_STEP_SZ
              UTL_ReportError(UTL_ERR_INVALID_SETUP,
                              "Defined waveform step size exceeds hardware capability.",
                              *pinItr,
                              "User step size"   , FloatS(steps),
                              "Maximum step size", FloatS(INT_MAX * stepLsb),
                              "Minimum step size", FloatS(INT_MIN * stepLsb),
                              __FILE__, __LINE__);
              ret &= false;
          }

          unsigned startRegVal = encodeAwgVal(computeCalVal(rsrcItem, rangeFV.calIdx, startLevel), AWG_START_VAL_LSB_arr[rangeFV.awgIdx], AWG_START_VAL, AWG_START_VAL_OFFSET);
          unsigned endRegVal = encodeAwgVal(computeCalVal(rsrcItem, rangeFV.calIdx, endLevel), AWG_END_VAL_LSB_arr[rangeFV.awgIdx], AWG_END_VAL, AWG_END_VAL_OFFSET);
          if (startRegVal == endRegVal) {
            UTL_ReportError(UTL_ERR_INVALID_SETUP,
                            "The difference between start level and stop(or peak) level cannot be less than 1 lsb.",
                            *pinItr,
                            "Start level",        addUnitForValue(startLevel, "V"),
                            "Stop or peak level", addUnitForValue(endLevel  , "V"),
                            "Lsb value",          FloatS(AWG_END_VAL_LSB_arr[rangeFV.awgIdx]),
                            __FILE__, __LINE__);
            ret &= false;
          }
        }
      }

      // validate start/end level with range
      if (isForceI) {
        const double iMin = -wfRange * multiplier;
        const double iMax = wfRange * multiplier;
        if (minSample < iMin || maxSample > iMax) {
          UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
                          "Waveform data is out of range.",
                          *pinItr,
                          "Minimum waveform value", addUnitForValue(minSample, "A"),
                          "Maximum waveform value", addUnitForValue(maxSample, "A"),
                          "Minimum constraint"    , addUnitForValue(iMin, "A"),
                          "Maximum constraint"    , addUnitForValue(iMax, "A"),
                          __FILE__, __LINE__);
          ret &= false;
        }
      }
      else { // VI_FORCE_V == wfForceType
        const double vMin = -wfRange * multiplier;
        const double vMax = wfRange * multiplier;
        if (minSample < vMin || maxSample > vMax) {
          UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
                          "Waveform data is out of range.",
                          *pinItr,
                          "Minimum waveform value", addUnitForValue(minSample, "V"),
                          "Maximum waveform value", addUnitForValue(maxSample, "V"),
                          "Minimum constraint"    , addUnitForValue(vMin, "V"),
                          "Maximum constraint"    , addUnitForValue(vMax, "V"),
                          __FILE__, __LINE__);
          ret &= false;
        }
      }
    }

    if (UTL_DRIVER_MANAGER::IsExtendedValidation()) {
      auto getConfigValue = [] (const FPVIWFMgr::ChannelConfigMap &configMap, int channelIndex) -> int {
        FPVIWFMgr::ChannelConfigMap::const_iterator configItr = configMap.find(channelIndex);
        return (configItr != configMap.end()) ? configItr->second : 0; // 0 means the configMap in waveform load is not created or messed up.
      };

      const FPVIWFMgr::WFData* wfData = FPVIWFMgr::getInstance().getWfData(wf);
      const int channelIndex(instance / NUM_RESOURCES_PER_CHANNEL_FPVI);
      const int loadGang = getConfigValue(wfData->loadGangMap, channelIndex);
      const int loadStack = getConfigValue(wfData->loadStackMap, channelIndex);
      const int prepareGang = channelGangMgrInst.getGangMultiplier(rsrcItem);
      const int prepareStack = channelGangMgrInst.getStackMultiplier(rsrcItem);

      if ((loadGang != prepareGang) || (loadStack != prepareStack)) {
        const utl_PinSRec& pinSRec(*pinItr);
        std::ostringstream stm;
        stm << "PHX_FPVI: VI.PrepareWaveform(), the ganging configuration are not consistent between VI.LoadWaveform() and VI.PrepareWaveform(), the ganging configuration shall be the same:\n"
          "Pin:" << *prMgr->GetCurrentPins() << ", Site:" << pinSRec.GetSite() << ", Resource:" << pinSRec.GetResourceName() << "\n"
          "load {Gang, Stack}, {" << loadGang << ", " << loadStack << " }" << "\n"
          "prepare {Gang, Stack}, {" << prepareGang << ", " << prepareStack << " }" ;
        if (loadGang == 0 || loadStack == 0) {
          for (auto iter(wfData->loadGangMap.begin()); iter != wfData->loadGangMap.end(); ++iter) {
            stm << "\nChannelIndex:" << channelIndex << ", Gang by " << iter->second; 
          }
          for (auto iter(wfData->loadStackMap.begin()); iter != wfData->loadStackMap.end(); ++iter) {
            stm << "\nChannelIndex:" << channelIndex << ", Stack by " << iter->second;
          }
        }
        UTL_ReportExtValidationWarning(stm.str().c_str());
      }
    }
  } // end of pins loop

  // collect all the busy or armed pins and report an error
  if (numGlitchError) {
    UTL_ReportError(UTL_ERR_INVALID_SETUP,
                    "Cannot prepare waveform while the waveform is armed or busy.",
                    *prMgr->GetCurrentPins(),
                    NO_SITES,
                    "Busy pin resources", glitchPinStr,
                    __FILE__, __LINE__);
    ret &= false;
  }

  // TODO: FPVI needs local cache?
  return ret;
}

void FPVI_PR_WAVEFORM_PREPARE::Write(utl_IPinML const &pins, int const &value)
{
  DO_PROFILE(Profiler profiler("FPVI_PR_WAVEFORM_PREPARE::Write"));

  // TODO: consider Core::ResourceMemory?
  std::map<unsigned, Core::Resource> awgCsrMap;
  std::map<unsigned, Core::Resource> awgTrgTimerMap;
  std::map<unsigned, Core::Resource> awgNumPointsMap;
  std::map<unsigned, Core::Resource> awgNumLoopsMap;

  // write registers
  Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
  Core::Register &reg(hwc.getRegister());

  unsigned int hwVal(AWG_CSR_TR_ERR);
  unsigned int hwWFTypeVal(AWG_CSR_TR_ERR);
  double   wfSampleRate(FPVI_WF_SRATE_DEF);
  unsigned wfLoopCnt(FPVI_WF_LOOP_DEF);
  unsigned wfPoints(FPVI_WF_SAMPLES_DEF);
  VIForceTypeS wfForceType(VI_FORCE_V);
  bool isRangeSetByUser(false);
  double wfRange(0.0);
  double startLevel(0.0);
  double endLevel(0.0);
  double amplitude(0.0); // sine
  unsigned stepSize(0); // mostly sine

  for (utl_IPinMLIter pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
    const int instance = pinItr->GetInstance();
    auto mapItr = instWFMap.find(instance);
    if (mapItr == instWFMap.end()) continue;

    const Core::ResourceItem& rsrcItem = pinItr->GetTesterBusResourceItem();
    const SITE site = static_cast<SITE>(rsrcItem.getSiteId());
    UTL_DSP_WAVEFORM *wf = mapItr->second;
    UTL_WAVEFORM_TYPE wfType = wf->GetType();

    Core::Resource rsrcs;
    if (channelGangMgrInst.isGanged(rsrcItem)) {
      channelGangMgrInst.expandRsrc(rsrcs, rsrcItem);
    }
    else {
      rsrcs += rsrcItem;
    }

    if (isPrepareWaveformScalar) {
      wfSampleRate = scalarPrepareWfSampleRate;
      wfLoopCnt = scalarPrepareWfLoopCnt;
      wfPoints = scalarPrepareWfPoints;
      wfForceType = scalarPrepareWfForceType;
      isRangeSetByUser = scalarPrepareWfIsRangeSetByUser;
      wfRange = scalarPrepareWfRange;
      startLevel = scalarPrepareWfStartLevel;
      endLevel = scalarPrepareWfEndLevel;
      stepSize = scalarPrepareWfStepSize;
      amplitude = scalarPrepareWfAmplitude;
      hwWFTypeVal = scalarPrepareWfHwWFTypeVal;
    }
    else {
      const FloatS wfSampleRateS(wf->GetSampleRate()[site]);
      if (wfSampleRateS != 0.0) {
        wfSampleRate = (double)wfSampleRateS;
      }
      wfLoopCnt = wf->GetLoopCount()[site];
      wfPoints = wf->GetPoints()[site];
      wfForceType = wf->GetForceType();
      bool const isFI(VI_FORCE_I == wfForceType);
      isRangeSetByUser = wf->GetIsRangeSetByUser();
      const FloatS wfRangeS(wf->GetRange()[site]);
      wfRange = (UTL_VOID != wfRangeS) ? (double)wfRangeS :
                (isFI) ? FPVI_IRANGE_DEF : FPVI_FVRANGE_DEF;

      if (UTL_WAVEFORM_TYPE_RAMP == wfType) {
        const UTL_DSP_RAMP_WAVEFORM *ramp(dynamic_cast<UTL_DSP_RAMP_WAVEFORM const *> (wf));
        startLevel = ramp->GetStartLevel()[site];
        endLevel = ramp->GetStopLevel()[site];
        hwWFTypeVal = 0;
      }
      else if (UTL_WAVEFORM_TYPE_TRIANGLE == wfType) {
        const UTL_DSP_TRIANGLE_WAVEFORM *triangle(dynamic_cast<UTL_DSP_TRIANGLE_WAVEFORM const *> (wf));
        startLevel = triangle->GetStartLevel()[site];
        endLevel = triangle->GetPeakLevel()[site];
        hwWFTypeVal = 3;
      }
      else if (UTL_WAVEFORM_TYPE_SINE == wfType) {
        const UTL_DSP_SINE_WAVEFORM *sine(dynamic_cast<UTL_DSP_SINE_WAVEFORM const *> (wf));
        const double wfOffset = (double)(sine->GetOffset()[site]);
        if (wfOffset != 0.0) {
          const FPVIWFMgr::WFData* wfData = FPVIWFMgr::getInstance().getWfData(wf);
          if (wfData) {
            FPVIMemoryMgr::BlockID id = wfData->findBlockID(rsrcItem);
            if (FPVIMemoryMgr::isValidBlockID(id)) {
              const int instance(resourceMap.findInstance(rsrcItem));
              const int channelIndex(instance / NUM_RESOURCES_PER_CHANNEL_FPVI);
              FPVIMemoryMgr &chMemoryMgr(getMemoryMgr(channelIndex));
              FPVIMemoryMgr::Block &block(chMemoryMgr.getBlock(id));

              startLevel = block.begin;
              endLevel = startLevel + block.size - 1;
            }

            hwWFTypeVal = 2;
          }
        }
        else {
          const double wfPhase = (double)(sine->GetPhase()[site]);
          const double wfAmplitude = (double)(sine->GetAmplitude()[site]);
          const double wfFrequency = (double)(sine->GetFrequency()[site]);

          auto phase2Start = [] (double phase, unsigned length) -> double {
            constexpr double PI(M_PI);
            return static_cast<unsigned>(static_cast<int>(phase * length / (2 * PI)));
          };

          auto amp2Value = [] (double amplitude, double fullRange) -> double {
            return (fullRange == 0.0) ? 0.0 : (0x10000 * (amplitude / fullRange));
          };

          wfSampleRate = wfFrequency * wfPoints;
          amplitude = amp2Value(wfAmplitude, getHwRange(wfRange / (isFI) ? channelGangMgrInst.getGangMultiplier(rsrcItem) : channelGangMgrInst.getStackMultiplier(rsrcItem), (isFI) ? rangesFI : rangesFV).fullScale);
          startLevel = phase2Start(wfPhase, FPVI_WF_SINE_SAMPLES);
          endLevel = FPVI_WF_SINE_INDEX_DEF;
          stepSize = FPVI_WF_SINE_SAMPLES / wfPoints;
          hwWFTypeVal = 1;
        }
      }
      else if (UTL_WAVEFORM_TYPE_ARBITRARY == wfType) {
        // delayed start/end/step computation
        wfPoints = wf->GetSelectionCount()[site];
        hwWFTypeVal = 2;
      }
      else {} // should never reach here
    }

    const bool isForceI(VI_FORCE_I == wfForceType);
    const bool startTrig(CONNECT_ON == prSourceTriggerStatusStart->GetCache(instance));
    const bool stepTrig (CONNECT_ON == prSourceTriggerStatusStep->GetCache(instance));
    const bool gateTrig (CONNECT_ON == prSourceTriggerStatusGate->GetCache(instance));
    const int  syncRefLine(startTrig ? prSourceTriggerSyncRefLineStart->GetCache(instance) :
                           stepTrig  ? prSourceTriggerSyncRefLineStep->GetCache(instance) : 
                           gateTrig  ? prSourceTriggerSyncRefLineGate->GetCache(instance) : 
                           static_cast<int>(disconnectedSyncLine));
    const bool cpuTrig(syncRefLine == disconnectedSyncLine);

    // AWG_CSR ----------------------------------------------------
    // AWG_CSR.TR_ERR 
    constexpr unsigned AwgTrClr = 3;
    hwVal = AwgTrClr << AWG_CSR_TR_ERR_OFFSET;
    // AWG_CSR.NUM_LOOPS_EN
    hwVal += AWG_CSR_NUM_LOOPS_EN_WE | ((wfLoopCnt ? 1 : 0) << AWG_CSR_NUM_LOOPS_EN_OFFSET);
    // AWG_CSR.TYPE
    hwVal += AWG_CSR_TYPE_WE | (hwWFTypeVal << AWG_CSR_TYPE_OFFSET);
    // AWG_CSR.TR_SRC
    hwVal += AWG_CSR_TR_SRC_WE | ((cpuTrig ? AWG_CSR_TR_SRC_RESET : // cpu trigger
                                   startTrig ? 1 /* start trigger */ : 2 /* step trigger */)
                                 << AWG_CSR_TR_SRC_OFFSET);
    // AWG_CSR.TR
    hwVal += AWG_CSR_TR_WE | ((cpuTrig ? AWG_CSR_TR_RESET : syncRefLine) << AWG_CSR_TR_OFFSET);
    // AWG_CSR.ARM, should not be manipulated by this method. The ARM is handled by the VI.StartWaveform()
    // 0: The waveform generator ignores the internal timer, external triggers and the AWG_CSR.RUN bit
    // 1: The waveform generator is ready to be started (see AWG_CSR.RUN)
    // hwVal += AWG_CSR_ARM_WE | (1 << AWG_CSR_ARM_OFFSET);
    awgCsrMap[hwVal] += rsrcs;

    // AWG_TRG_TIMER ----------------------------------------------
    // formula: val = round(((1 / sampleRate) - 4us) / 10e-9)
    if (!stepTrig) { // externel step trigger does not use internal timer
      if (wfSampleRate < FPVI_WF_SRATE_MIN) {
        wfSampleRate = FPVI_WF_SRATE_MIN;
      }
      else if (wfSampleRate > FPVI_WF_SRATE_MAX) {
        wfSampleRate = FPVI_WF_SRATE_MAX;
      }

      hwVal = AWG_TRG_TIMER_VAL_WE | (static_cast<unsigned>(static_cast<int>(((1 / wfSampleRate) - AWG_TRG_TIMER_VAL_MIN) / AWG_TRG_TIMER_VAL_LSB)) << AWG_TRG_TIMER_VAL_OFFSET);
      awgTrgTimerMap[hwVal] += rsrcs;
    }

    unsigned valAwgNumPoints(0); // AWG_NUM_POINTS
    if (UTL_WAVEFORM_TYPE_ARBITRARY == wfType) {
      auto writeAwgIndexRegs = [&reg] (const Core::ResourceItem& rItem, unsigned valAwgStart, unsigned valAwgEnd, unsigned valAwgStepSize)
      { // same segment, no need iteration
        reg.setResource(rItem);
        reg.write(AWG_START, valAwgStart);
        reg.write(AWG_END, valAwgEnd);
        reg.write(AWG_STEP_SZ, valAwgStepSize);
      };

      const FPVIWFMgr::WFData* wfData = FPVIWFMgr::getInstance().getWfData(wf);
      if (wfData) { // delayed start/end/step preparation
        Cosmos::BitMask usedChannels;

        const unsigned selectedStart = wf->GetSelectionStartOffset()[site];
        const unsigned selectedCount = wf->GetSelectionCount()[site];
        const bool isSelectedUsed = wf->GetIsSelectionUsed();

        FPVIWFMgr::getInstanceNC().setSelectedInfo(wf, selectedStart, selectedCount, isSelectedUsed); // keep the selected info

        for (Core::RsrcItemIter expandedItr(rsrcs); !expandedItr.atEnd(); ++expandedItr) {
          const Core::ResourceItem &rItem(expandedItr->getFirstResourceItem());

          FPVIMemoryMgr::BlockID id = wfData->findBlockID(rItem);
          if (FPVIMemoryMgr::isValidBlockID(id)) {
            const int instance(resourceMap.findInstance(rItem));
            const int channelIndex(instance / NUM_RESOURCES_PER_CHANNEL_FPVI);
            if (!usedChannels[channelIndex]) {
              usedChannels += channelIndex;

              FPVIMemoryMgr &chMemoryMgr(getMemoryMgr(channelIndex));
              FPVIMemoryMgr::Block &block(chMemoryMgr.getBlock(id));

              if (isSelectedUsed) {
                startLevel = block.begin + selectedStart;
                endLevel = startLevel + selectedCount - 1;
              }
              else {
                startLevel = block.begin;
                endLevel = startLevel + block.size - 1;
              }

              // for arbitrary wavefor, AWG_START/AWG_END/AWG_STEP_SZ are relative to wf data indexing
              const unsigned valAwgStart = startLevel;
              const unsigned valAwgEnd = endLevel;
              const unsigned valAwgStepSize = 1;

              writeAwgIndexRegs(rItem, valAwgStart, valAwgEnd, valAwgStepSize);
            }
          }
        }
      }

      const unsigned valAwgNumPoints = AWG_NUM_POINTS_POINTS_WE | (AWG_NUM_POINTS_POINTS & (wfPoints << AWG_NUM_POINTS_POINTS_OFFSET));
      awgNumPointsMap[valAwgNumPoints] += rsrcs;
    }
    else if (UTL_WAVEFORM_TYPE_SINE == wfType) {
      auto amp2Value = [] (double amplitude, double fullRange) -> double {
        return (fullRange == 0.0) ? 0.0 : (0x10000 * (amplitude / fullRange));
      };

      auto writeAwgIndexRegs = [&reg] (const Core::Resource& rsrc, unsigned valAwgStart, unsigned valAwgEnd, unsigned valAwgStepSize)
      { // same segment, no need iteration
        reg.setResource(rsrc);
        reg.write(AWG_START, valAwgStart);
        reg.write(AWG_END, valAwgEnd);
        reg.write(AWG_STEP_SZ, valAwgStepSize);
      };

      auto writeAwgAmpl = [&reg] (Core::ResourceItem const &rItem, unsigned val) {
        reg.setResource(rItem);
        reg.write(AWG_AMPL, val);
      };

      const int multiplier(isForceI ? channelGangMgrInst.getGangMultiplier(rsrcItem) : channelGangMgrInst.getStackMultiplier(rsrcItem));
      RangeInfo const &rangeF(getHwRange(wfRange / multiplier, (isForceI) ? rangesFI : rangesFV)); // master and slaves have same range
      for (Core::RsrcItemIter rItr(rsrcs); !rItr.atEnd(); ++rItr) { // usually, channel calibrated values are different
        Core::ResourceItem const &rItem(rItr->getFirstResourceItem());
        double const scaledAmpl(amp2Value(computeCalVal(rItem, rangeF.calIdx, amplitude / multiplier), rangeF.fullScale));
        unsigned valAwgAmpl((scaledAmpl == 0.0) ? 1 : 
                            (scaledAmpl > 65535.0) ? 0 : 
                            static_cast<unsigned>(static_cast<int>(scaledAmpl)));
        writeAwgAmpl(rItem, valAwgAmpl);
      }

      const unsigned selectedStart = wf->GetSelectionStartOffset()[site];
      const unsigned selectedCount = wf->GetSelectionCount()[site];
      const bool isSelectedUsed = wf->GetIsSelectionUsed();

      FPVIWFMgr::getInstanceNC().setSelectedInfo(wf, selectedStart, selectedCount, isSelectedUsed); // keep the selected info

      const unsigned valAwgStart = [&] () -> unsigned {
        if (isSelectedUsed) {
          return startLevel + stepSize * selectedStart;
        }
        return startLevel;
      } ();
      const unsigned valAwgEnd = endLevel;
      const unsigned valAwgStepSize = stepSize;
      const unsigned userNumPoints = isSelectedUsed ? selectedCount : wfPoints ;
      const unsigned valAwgNumPoints = AWG_NUM_POINTS_POINTS_WE | (AWG_NUM_POINTS_POINTS & (userNumPoints << AWG_NUM_POINTS_POINTS_OFFSET));

      writeAwgIndexRegs(rsrcs, valAwgStart, valAwgEnd, valAwgStepSize);
      awgNumPointsMap[valAwgNumPoints] += rsrcs;
    }
    else { // UTL_WAVEFORM_TYPE_RAMP, UTL_WAVEFORM_TYPE_TRIANGLE
      auto writeAwgs = [&reg] (Core::ResourceItem const &rItem, unsigned valAwgStart, unsigned valAwgEnd, unsigned valAwgStepSize) {
        reg.setResource(rItem);
        reg.write(AWG_START, valAwgStart);
        reg.write(AWG_END, valAwgEnd);
        reg.write(AWG_STEP_SZ, valAwgStepSize);
      };

      // expanded gang/stack resources have same multiplier and range
      const int multiplier(isForceI ? channelGangMgrInst.getGangMultiplier(rsrcItem) : channelGangMgrInst.getStackMultiplier(rsrcItem));
      RangeInfo const &rangeF((isForceI)
                              ? getHwRange(prForceIRange->GetCache(instance) / multiplier, rangesFI)
                              : getHwRange(prForceVRange->GetCache(instance) / multiplier, rangesFV));
      double const chanStartLevel(startLevel / multiplier), chanEndLevel(endLevel / multiplier);
      for (Core::RsrcItemIter rItr(rsrcs); !rItr.atEnd(); ++rItr) { // usually, channel calibrated values are different
        Core::ResourceItem const &rItem(rItr->getFirstResourceItem());
        const double calStartLevel = computeCalVal(rItem, rangeF.calIdx, chanStartLevel);
        const double calEndLevel = computeCalVal(rItem, rangeF.calIdx, chanEndLevel);
        const double calStepSize((calEndLevel - calStartLevel) / ((UTL_WAVEFORM_TYPE_RAMP == wfType) ? (wfPoints - 1) : (wfPoints >> 1))); // TODO why ramp to decide?

        const unsigned valAwgStart = encodeAwgVal(calStartLevel, AWG_START_VAL_LSB_arr[rangeF.awgIdx], AWG_START_VAL, AWG_START_VAL_OFFSET);
        const unsigned valAwgEnd = encodeAwgVal(calEndLevel, AWG_END_VAL_LSB_arr[rangeF.awgIdx], AWG_END_VAL, AWG_END_VAL_OFFSET);
        const unsigned valAwgStepSize = encodeAwgVal(calStepSize, AWG_STEP_SZ_VAL_LSB_arr[rangeF.awgIdx], AWG_STEP_SZ_VAL, AWG_STEP_SZ_VAL_OFFSET);
        writeAwgs(rItem, valAwgStart, valAwgEnd, valAwgStepSize);
      }
      valAwgNumPoints = AWG_NUM_POINTS_POINTS_WE | (AWG_NUM_POINTS_POINTS & ((UTL_WAVEFORM_TYPE_TRIANGLE == wfType ? wfPoints / 2 : wfPoints) << AWG_NUM_POINTS_POINTS_OFFSET));
    }

    awgNumPointsMap[valAwgNumPoints] += rsrcs;

    // AWG_NUM_LOOPS --------------------------------------------------
    if (wfLoopCnt) { // ignore AWG_NUM_LOOPS if AWG_CSR.NUM_LOOPS_EN = 0
      hwVal = AWG_NUM_LOOPS_LOOPS_WE | (wfLoopCnt << AWG_NUM_LOOPS_LOOPS_OFFSET);
      awgNumLoopsMap[hwVal] += rsrcs;
    }

    // TODO: update caches after register write
    // update caches
    if (isRangeSetByUser) {
      if (isForceI) {
        const int gangFactor = channelGangMgrInst.getGangMultiplier(rsrcItem);
        const double range = HwIRangeInfo(wfRange, gangFactor).getGangRange();
        prWfRange->SetCache(instance, range);
      }
      else {
        const int stackFactor = channelGangMgrInst.getStackMultiplier(rsrcItem);
        const double range = HwFVRangeInfo(wfRange, stackFactor).getStackRange();
        prWfRange->SetCache(instance, range);
      }
    }
    else {
      prWfRange->SetCache(instance, isForceI ? prForceIRange->GetCache(instance) :
                                               prForceVRange->GetCache(instance));
    }

    prWfLoop->SetCache(instance, wfLoopCnt);
    prWfSamples->SetCache(instance, wfPoints);
    prWfSrate->SetCache(instance, wfSampleRate);
    // update the waveform status to the prepared state
    wf->SetStatus(pinItr->GetPgid(), site, UTL_WAVEFORM_STATUS::UTL_WAVEFORM_STATUS_PREPARED);

    // this method needs to set the cache prPreparedSourceTriggerType and prPreparedSourceSyncLine so WAVEFORM_START can validate
    // prSourceTriggerStatusStart or prSourceTriggerStatusStep and prSourceTrigSyncrefLineStart or prSourceTrigSyncrefLineStep have not changed since being prepared.
    prPreparedSourceTriggerType->SetCache(instance, cpuTrig   ? FPVI_TRIGGER_TYPE_DEF :
                                                    startTrig ? VI_TRIGGER_START : VI_TRIGGER_STEP);
    prPreparedSourceTriggerSyncLine->SetCache(instance, syncRefLine);

    //non-cpu trigger: record the Synref in the local cache
    if (!cpuTrig) {
      const StringS& Syncref = startTrig ? prSourceTriggerSyncRefStart->GetCache(instance) :
                               stepTrig  ? prSourceTriggerSyncRefStep->GetCache(instance) :
                                           prSourceTriggerSyncRefGate->GetCache(instance) ;
      prPreparedSourceTriggerSyncRef->SetCache(instance, Syncref);
    }

    // record the prepared waveforms associated with the pins
    FPVIWFMgr::getInstanceNC().prepare(rsrcItem, wf);
  } // end of pins loop

  if (!awgNumPointsMap.empty()) {
    for (auto& item: awgNumPointsMap)
      writeRegisterThroughSegmentIter(reg, item.second, item.first, AWG_NUM_POINTS);
  }
  if (!awgNumLoopsMap.empty()) {
    for (auto& item: awgNumLoopsMap)
      writeRegisterThroughSegmentIter(reg, item.second, item.first, AWG_NUM_LOOPS);
  }
  if (!awgTrgTimerMap.empty()) {
    for (auto& item: awgTrgTimerMap)
      writeRegisterThroughSegmentIter(reg, item.second, item.first, AWG_TRG_TIMER);
  }
  if (!awgCsrMap.empty()) {
    for (auto& item: awgCsrMap)
      writeRegisterThroughSegmentIter(reg, item.second, item.first, AWG_CSR);
  }
}

double FPVI_PR_WAVEFORM_PREPARE::computeCalVal(Core::ResourceItem const &rsrcItem, int rangeCalIdx, double val) const {
  const StiQfviCalibration &cal(GetCalibration(rsrcItem.getSlotId()));
  const int channel(FPVI_MatrixDefines::calcChanId(rsrcItem.getInstrRelativeId()));
#if FPVI_DEBUG
  double valf(val);
#endif
  val -= cal.GetForceOffset(channel, rangeCalIdx);
  val *= cal.GetForceGain(channel, rangeCalIdx);

#if FPVI_DEBUG
  fprintf(stdout, "[debug] cal.ofst,%f, cal.gain,%f, val,%f, calVal,%f\n", cal.GetForceOffset(channel, rangeCalIdx), cal.GetForceGain(channel, rangeCalIdx), valf, calVal);
#endif
  return val;
}

unsigned FPVI_PR_WAVEFORM_PREPARE::encodeAwgVal(double val, double lsb, unsigned mask, unsigned offset) const {
  unsigned intVal = static_cast<unsigned>(static_cast<int>(round(val / lsb)));

#if FPVI_DEBUG
  fprintf(stdout, "[debug] calVal,%f, intVal,%d(0x%08X), dac,0x%08x\n", calVal, intVal, intVal, (intVal << offset) & mask);
#endif
  return (intVal << offset) & mask;
}

void FPVI_PR_WAVEFORM_START::setProperties(FPVI_PR_FLOAT_MUX_PM1D *lprForceI,
                                           FPVI_PR_FLOAT_MUX_PM1D *lprForceV,
                                           FPVI_PR_TIMEOUT *lprTimeout,
                                           FPVI_PR_GATE_STATE const *lprGateState,
                                           FPVI_PR_CONNECT_MODE const *lprHSConnectMode,
                                           FPVI_PR_FORCE_TYPE const *lprForceType,
                                           FPVI_PR_PREPARED_SOURCE_TRIGGER_TYPE const *lprPreparedSourceTriggerType,
                                           UTL_PROPERTY_INT_MUX_PM1D const *lprPreparedSourceTriggerSyncLine,
                                           UTL_PROPERTY_STRING_MUX_PM1D const *lprPreparedSourceTriggerSyncRef)
{
  prForceI = lprForceI;
  prForceV = lprForceV;
  prTimeout = lprTimeout;
  prGateState = lprGateState;
  prHSConnectMode = lprHSConnectMode;
  prForceType = lprForceType;
  prPreparedSourceTriggerType = lprPreparedSourceTriggerType;
  prPreparedSourceTriggerSyncLine = lprPreparedSourceTriggerSyncLine;
  prPreparedSourceTriggerSyncRef = lprPreparedSourceTriggerSyncRef;
}

bool FPVI_PR_WAVEFORM_START::Validate(utl_IPinML const &pins, int const &value) const
{
  DO_PROFILE(Profiler profiler("FPVI_PR_WAVEFORM_START::Validate"));

  if (!UTL_DataSeqManager::getInstance().IsSeqRecording()) {
    unsigned statusLbPresent(LbPresentChecker::getInstance().checkLbPresent(pins.GetFilteredTesterBusResource()));
    if (statusLbPresent) {
      std::ostringstream stm;
      if (statusLbPresent == STATUS_LB_PRESENT_ERR) {
        stm << "LoadBoard error is detected, VI.StartWaveform is forbidden. Please use VI.ReadAlarms to clear the error.";
      }
      else {
        stm << "LoadBoard error is detected and LoadBoard is not docked, VI.StartWaveform is forbidden. Please dock the LoadBoard and use VI.ReadAlarms to clear the error.";
      }
      UTL_ReportError(UTL_ERR_INVALID_SETUP,
                      stm.str().c_str(),
                      *prMgr->GetCurrentPins(),
                      NO_SITES,
                      UTL_VOID,
                      __FILE__, __LINE__);
      return false;
    }
  }

  if (!channelGangMgrInst.isAllMasterPins(pins)) {
    UTL_ReportError(UTL_ERR_INVALID_PIN,
                    "It is not allowed to start waveform with non-master pin.",
                    *prMgr->GetCurrentPins(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
    return false;
  }

  Core::Resource busyRsrcs;
  if (!UTL_DataSeqManager::getInstance().IsSeqRecording()) { // assume user knows AWG should not be busy in the sequencer recording
    Core::HWContext& hwc(Core::HWContext::getCurrentThreadHWContext());
    Phoenix::CpiStatusPooler awgBusyPooler(hwc, "AWG_BUSY");
    busyRsrcs = awgBusyPooler.appendWaitAndCheckTimeout(pins.GetFilteredTesterBusResource(), prTimeout->GetCache() * 1.0e6); // wait until previous AWG is done
  }

  bool ret(true);
  unsigned numPrepareError(0);
  StringS preparePinStr;
  unsigned numGateError(0);
  StringS gatePinStr;
  std::ostringstream ssCacheGate;
  unsigned numConnectError(0);
  StringS connectPinStr;
  unsigned numGlitchError(0);
  StringS glitchPinStr;

  Cosmos::BitMask usedChannels;
  for (utl_IPinMLIter pinItr = pins.RBegin(); !pinItr.End(); --pinItr) {
    const utl_PinSRec& pinSRec(*pinItr);
    const int instance(pinSRec.GetInstance());
    const int channelIndex(instance / NUM_RESOURCES_PER_CHANNEL_FPVI);

    if (!usedChannels[channelIndex]) {
      const Core::ResourceItem& rsrcItem = pinSRec.GetTesterBusResourceItem();
      const auto* wfInfo = FPVIWFMgr::getInstance().getPrepared(rsrcItem);

      usedChannels += channelIndex;

      if (wfInfo == nullptr) { // error no waveform prepared
        if (numPrepareError) {
          preparePinStr += ", ";  // separate existing message
        }
        preparePinStr += rsrcItem.getName().c_str();
        ++numPrepareError;
        continue;   // If the waveform isn't prepared don't bother checking the rest for this pin.
      }

      VI_GATE_STATE cacheGate = prGateState->GetCache(instance);
      if (VI_GATE_ON != cacheGate) {
        if(numGateError) {
          gatePinStr +=  ", ";    // separate existing message
          ssCacheGate << ", ";    // separate existing message
        }
        gatePinStr += rsrcItem.getName().c_str();
        switch (cacheGate) {
          case VI_GATE_OFF_HIZ:   ssCacheGate << "VI_GATE_OFF_HIZ"; break;
          case VI_GATE_OFF_LOZ:   ssCacheGate << "VI_GATE_OFF_LOZ"; break;
          default:                ssCacheGate << "Not Supported";   break;
        }
        ++numGateError;
      }

      VI_CONNECT_MODE cachedConnectMode = prHSConnectMode->GetCache(instance);
      if (VI_MODE_VM == cachedConnectMode) {
          if (numConnectError) {
              connectPinStr += ", ";      // separate existing message
          }
          connectPinStr += rsrcItem.getName().c_str();
          ++numConnectError;            
      }

      // glitch protection on the selected waveforms associated with the pins
      if (busyRsrcs.hasIntersect(rsrcItem)) {
          if (numGlitchError) {
              glitchPinStr += ", ";   // separate existing message
          }
          glitchPinStr += rsrcItem.getName().c_str();
          ++numGlitchError;
      }
    }
  } // End of pin loop

  if (numPrepareError) {
    ret &= false;
    UTL_ReportError(UTL_ERR_INVALID_SETUP,
                    "Cannot start a waveform that has not been prepared for the pin.",
                    *prMgr->GetCurrentPins(),
                    NO_SITES,
                    "Not prepared pin resources", preparePinStr,
                    __FILE__, __LINE__);
  }

  if (numGateError) {
    ret &= false;
    UTL_ReportError(UTL_ERR_INVALID_SETUP,
                    "Cannot start a waveform that is not GATE_ON for the pin.",
                    *prMgr->GetCurrentPins(),
                    NO_SITES,
                    "Not GATE_ON pin resources", gatePinStr,
                    "Current gate state", StringS(ssCacheGate.str().c_str()),
                    __FILE__, __LINE__);
  }

  if (numConnectError) {
    ret &= false;
    UTL_ReportError(UTL_ERR_INVALID_SETUP,
                    "Cannot start a waveform that is connected in VI_MODE_VM for the pin.",
                    *prMgr->GetCurrentPins(),
                    NO_SITES,
                    "Connect VI_MODE_VM pin resources", connectPinStr,
                    __FILE__, __LINE__);
  }

  if (numGlitchError) {
    ret &= false;
    UTL_ReportError(UTL_ERR_INVALID_SETUP,
                    "Cannot start a waveform while the waveform is armed or busy.",
                    *prMgr->GetCurrentPins(),
                    NO_SITES,
                    "Busy pin resources", glitchPinStr,
                    __FILE__, __LINE__);
  }
  return ret;
}

void FPVI_PR_WAVEFORM_START::Write(utl_IPinML const &pins, int const &value)
{
  DO_PROFILE(Profiler profiler("FPVI_PR_WAVEFORM_START::Write"));

  struct InstanceValue {
    int instance;
    bool isForceI;
  };
  std::vector<InstanceValue> instanceValues;
  instanceValues.reserve(pins.GetNumPins()); // avoid realloc

  // If source start and step trigger properties are CONNECT_OFF then issue arm + cpu start (1 write). Otherwise just ARM.
  // VI100_PR_WAVEFORM_SETOP::Write() always writes AWG_CSR_TR_SRC to 0 (CPU trigger). Here, it should change to the prepared trigger type.
  Core::Resource  rsrcArmRun;   // cpu trigger
  Core::Resource  rsrcArmStart; // start trigger
  Core::Resource  rsrcArmStep;  // step trigger

  for (utl_IPinMLIter pItr(pins.Begin()); !pItr.End(); ++pItr) {
    const utl_PinSRec &pinSRec = *pItr;
    const Core::ResourceItem& rsrcItem = pinSRec.GetTesterBusResourceItem();
    const int instance = pinSRec.GetInstance();
    const VI_TRIGGER_TYPE preparedSourceTriggerType(prPreparedSourceTriggerType->GetCache(instance));
    Core::Resource rsrcs;
    if (channelGangMgrInst.isGanged(rsrcItem)) {
      channelGangMgrInst.expandRsrc(rsrcs, rsrcItem);
    }
    else {
      rsrcs += rsrcItem;
    }

    if (preparedSourceTriggerType == FPVI_TRIGGER_TYPE_DEF) {
      rsrcArmRun |= rsrcs;
    }
    else if (preparedSourceTriggerType == VI_TRIGGER_START) {
      rsrcArmStart |= rsrcs;
    }
    else if (preparedSourceTriggerType == VI_TRIGGER_STEP) {
      rsrcArmStep |= rsrcs;
    }
    //no else

    // update cache dirty bit
    instanceValues.push_back({instance, prForceType->GetCache(instance) == VI_FORCE_I});
  }

  // NOTE: Prepare should have cleared the trigger error.

  Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
  Core::Register &reg(hwc.getRegister());
  enum {START_REG_VAL = 1, STEP_REG_VAL = 2};
  static const unsigned armStartVal(AWG_CSR_ARM_WE | AWG_CSR_ARM | AWG_CSR_TR_SRC_WE | (START_REG_VAL << AWG_CSR_TR_SRC_OFFSET));
  static const unsigned armStepVal(AWG_CSR_ARM_WE  | AWG_CSR_ARM | AWG_CSR_TR_SRC_WE | (STEP_REG_VAL  << AWG_CSR_TR_SRC_OFFSET));
  static const unsigned armRunVal(AWG_CSR_ARM_WE   | AWG_CSR_ARM | AWG_CSR_TR_SRC_WE | AWG_CSR_RUN_WE | AWG_CSR_RUN ); 

  writeRegisterThroughSegmentIter(reg, rsrcArmRun, armRunVal, AWG_CSR);
  writeRegisterThroughSegmentIter(reg, rsrcArmStart, armStartVal, AWG_CSR);
  writeRegisterThroughSegmentIter(reg, rsrcArmStep, armStepVal, AWG_CSR);

  // Create a tag to validate awg received ARM or ARM-RUN request
  Core::Resource tagRsrc(rsrcArmStart);
  tagRsrc += rsrcArmStep;
  tagRsrc += rsrcArmRun;

  // wait for tag to return and that guarantees the writes to awg have occurred
  // FW requires 2us between arm and trigger and this guarantees that
  for (Core::SegmentRsrcIter segItr(tagRsrc); !segItr.atEnd(); ++segItr) {
    reg.setResource(*segItr);
    Core::HwStatus::TagPtr tag(reg.getTag(0));
    hwc.usDelay() |= tag.get();
  }
  hwc.usDelay().wait();

  // Force value of the forced type is no longer valid, mark dirty
  // checking if cache is scalar using GetScalar goes thru pinloop. Better to have 1 pinloop and get cache, and then set cache.
  for (const InstanceValue &instanceValue : instanceValues) {
    if (instanceValue.isForceI) {
      prForceI->SetCacheDirty(instanceValue.instance);
    }
    else {
      prForceV->SetCacheDirty(instanceValue.instance);
    }
  }
}

void FPVI_PR_WAVEFORM_STOP::Write(utl_IPinML const &pins, int const &value)
{
  DO_PROFILE(Profiler profiler("FPVI_PR_WAVEFORM_STOP::Write"));

  Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
  Core::Register &reg(hwc.getRegister());
  Core::Resource rsrc;

  for (utl_IPinMLIter pinIter = pins.Begin(); !pinIter.End(); ++pinIter) {
    const Core::ResourceItem& rsrcItem(pinIter->GetTesterBusResourceItem());
    if (channelGangMgrInst.isGanged(rsrcItem)) {
      channelGangMgrInst.expandRsrc(rsrc, rsrcItem);
    }
    else {
      rsrc += rsrcItem;
    }
  }
  writeRegisterThroughSegmentIter(reg, rsrc, AWG_CSR_TR_SRC_WE | AWG_CSR_RUN_WE, AWG_CSR);

  // Set Force value dirty would be done in the VI.StartWaveform()
}

FPVI_PR_WAVEFORM_SETUP_READ::FPVI_PR_WAVEFORM_SETUP_READ(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) :
  UTL_PROPERTY_STRUCT_PINML(propertyId, usageFlags),
  prWfSrate(nullptr), prWfRange(nullptr)
{
}

void FPVI_PR_WAVEFORM_SETUP_READ::setProperties(FPVI_PR_FLOAT_MUX_PM1D *lprWfSrate, FPVI_PR_WAVEFORM_RANGE *lprWfRange)
{
  prWfSrate = lprWfSrate;
  prWfRange = lprWfRange;
}

bool FPVI_PR_WAVEFORM_SETUP_READ::Validate(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value) const
{
  DO_PROFILE(Profiler profiler("FPVI_PR_WAVEFORM_SETUP_READ::Validate"));
  UTL_VI_WAVEFORM_SETUP_READ_STRUCT const &val(static_cast<UTL_VI_WAVEFORM_SETUP_READ_STRUCT const &>(value));
  switch (val.Task) {
  case UTL_VI_WAVEFORM_SETUP_READ_SAMPLE_RATE_TASK:
  case UTL_VI_WAVEFORM_SETUP_READ_RANGE_TASK:
    // TODO validate master pins
    break;
  default: // should never reach here: vi.cpp only uses the 2 tasks above
    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Unsupported task (FPVI_PR_WAVEFORM_SETUP_READ)", NO_SITES, IntS(val.Task), __FILE__, __LINE__);
    return false;
  }
  return true;
}

void FPVI_PR_WAVEFORM_SETUP_READ::Write(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value)
{
  DO_PROFILE(Profiler profiler("FPVI_PR_WAVEFORM_SETUP_READ::Write"));
  UTL_VI_WAVEFORM_SETUP_READ_STRUCT const &val(static_cast<UTL_VI_WAVEFORM_SETUP_READ_STRUCT const &>(value));
  switch (val.Task) {
  case UTL_VI_WAVEFORM_SETUP_READ_SAMPLE_RATE_TASK: {
    if (!pins.GetNumPins()) { // UTL_VOID or empty pins: return UTL_VOID
      val.SampleRate = UTL_VOID;
      break;
    }

    UTL_DSP_WAVEFORM const *const wf(val.Waveform);
    FloatM const wfSrateM(wf->GetSampleRate());
    utl_IPinMLIter pinItr;
    utl_IRWFloatM1DIter srateItr(val.SampleRate, pinItr);
    for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
      SITE const site(pinItr->GetSite());
      if (UTL_WAVEFORM_STATUS::UTL_WAVEFORM_STATUS_PREPARED == wf->GetStatus(pinItr->GetPgid(), site))
        *srateItr = prWfSrate->GetCache(pinItr->GetInstance());
      else if (UTL_VOID == wfSrateM)
        *srateItr = prWfSrate->GetInitValue();
      else {
        FloatS const &wfSrate(wfSrateM[site]);
        *srateItr = ((UTL_VOID == wfSrate) ? prWfSrate->GetCache(pinItr->GetInstance()) :
                     (     0.0 == wfSrate) ? prWfSrate->GetInitValue() : wfSrate.operator double());
      }
    }
    break;
  }
  case UTL_VI_WAVEFORM_SETUP_READ_RANGE_TASK: {
    // WAVEFORM_LOAD will stuff non-promoted Vrange or IRange into the waveform object.
    // Need to return promoted VRange or IRange depending on Waveform forceType.
    if (!pins.GetNumPins()) { // UTL_VOID or empty pins: return UTL_VOID
      val.Range = UTL_VOID;
      break;
    }

    UTL_DSP_WAVEFORM const *const wf(val.Waveform);
    FloatM const wfRangeM(wf->GetRange());
    VIForceTypeS const wfForceType(wf->GetForceType());
    utl_IPinMLIter pinItr;
    utl_IRWFloatM1DIter rangeItr(val.Range, pinItr);
    for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
      SITE const site(pinItr->GetSite());
      if (UTL_WAVEFORM_STATUS::UTL_WAVEFORM_STATUS_PREPARED == wf->GetStatus(pinItr->GetPgid(), site))
        *rangeItr = prWfRange->GetCache(pinItr->GetInstance());
      else if (UTL_VOID == wfRangeM)
        *rangeItr = prWfRange->GetInitValue(wfForceType);
      else {
        const double wfRange(wfRangeM[site]);
        const Core::ResourceItem& rsrcItem(pinItr->GetTesterBusResourceItem());
        if (VI_FORCE_I == wfForceType) {
          const HwIRangeInfo info(wfRange, channelGangMgrInst.getGangMultiplier(rsrcItem));
          (*rangeItr) = info.getGangRange();
        }
        else {
          const HwFVRangeInfo info(wfRange, channelGangMgrInst.getStackMultiplier(rsrcItem));
          (*rangeItr) = info.getStackRange();
        }
      }
    }
    break;
  }
  default: break; // unreachable: Validate fails first
  }
}

FPVI_PR_TRANSIENTDETECT_SETUP::FPVI_PR_TRANSIENTDETECT_SETUP(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION description) :
  UTL_PROPERTY_STRUCT_PINML(propertyId, description),
  prConfigV(nullptr),
  prConfigI(nullptr),
  prMeasureIRange(nullptr),
  prTransientDetectEnable(nullptr),
  prTransientDetectHiLim(nullptr),
  prTransientDetectLoLim(nullptr),
  prTransientDetectMode(nullptr),
  prTransientDetectType(nullptr)
{
}

void FPVI_PR_TRANSIENTDETECT_SETUP::setProperties(FPVI_PR_CONFIG *lprConfigV,
                                                  FPVI_PR_CONFIG *lprConfigI, 
                                                  FPVI_PR_FLOAT_MUX_PM1D *lprMeasureIRange,
                                                  FPVI_PR_TRANSIENTDETECT_ENABLE *lprTransientDetectEnable,
                                                  FPVI_PR_FLOAT_MUX_PM1D *lprTransientDetectHiLim,
                                                  FPVI_PR_FLOAT_MUX_PM1D *lprTransientDetectLoLim,
                                                  FPVI_PR_TRANSIENTDETECT_MODE *lprTransientDetectMode,
                                                  FPVI_PR_MEASURE_TYPE *lprTransientDetectType)
{
  prConfigV = lprConfigV;
  prConfigI = lprConfigI;
  prMeasureIRange = lprMeasureIRange;
  prTransientDetectEnable = lprTransientDetectEnable;
  prTransientDetectHiLim = lprTransientDetectHiLim;
  prTransientDetectLoLim = lprTransientDetectLoLim;
  prTransientDetectMode = lprTransientDetectMode;
  prTransientDetectType = lprTransientDetectType;
}

unsigned FPVI_PR_TRANSIENTDETECT_SETUP::d2uTDAC(double limit, RangeInfo const &range, double calOffset, double calGain, bool isVRange)
{
  // apply cal
  limit -= calOffset;
  limit *= calGain;
  if (!isVRange)
    limit = -limit; // is range I

  // convert limit value to input of comparator for DAC conversion
  limit += range.dval;
  limit *= range.lsb; // lsb contains inverse of comparator lsb
  limit -= range.fullScale; // comparator fullScale

  // convert limit value to DAC input
  static double const CH_TDAC_DATA_TH_DATA_DMAX(4.096);
  static double const CH_TDAC_DATA_TH_DATA_LSB_INV(CH_TDAC_DATA_TH_DATA / (2 * CH_TDAC_DATA_TH_DATA_DMAX));
  limit += CH_TDAC_DATA_TH_DATA_DMAX;
  limit *= CH_TDAC_DATA_TH_DATA_LSB_INV;

  // convert to DAC reg value with over/underflow handling
  int dacRegVal = static_cast<int>(limit);
  return (dacRegVal > static_cast<int>(CH_TDAC_DATA_TH_DATA)) ? CH_TDAC_DATA_TH_DATA_DAC_MAX_MASKED :
         (dacRegVal < 0)                                      ? CH_TDAC_DATA_TH_DATA_DAC_MIN_MASKED :
                                                                (CH_TDAC_DATA_TH_DATA & (static_cast<unsigned>(dacRegVal + CH_TDAC_DATA_TH_DATA_DAC_MIN)) << CH_TDAC_DATA_TH_DATA_OFFSET);
}

void FPVI_PR_TRANSIENTDETECT_SETUP::setTransientDetect(Core::Register &reg, double highLimit, double lowLimit, RangeInfo const &range, bool isMeasV, VI_TRANSIENT_STATUS limMode, int slotId, int instrRelId)
{
  StiQfviCalibration const &cal(GetCalibration(slotId));
  int const channel(FPVI_MatrixDefines::calcChanId(instrRelId));

  // set the transient input mux control 
  reg.write(CH_THR_CTRL, CH_THR_CTRL_MUX_WE | ((isMeasV) ? CH_THR_CTRL_MUX_V : CH_THR_CTRL_MUX_I));
  reg.waitForTag(reg.getTag(CH_THR_CTRL_DAC_SOURCE_USDELAY)); // TODO can wr mutliple channels and wait once?

  // set high limit DAC (DAC A) if VI_MEASURE_V, else set low limit DAC (DAC B)
  reg.write(CH_TDAC_DATA, ((limMode == VI_TRANSIENT_TRIP_HIGH || limMode == VI_TRANSIENT_TRIP_BOTH)
                           ? d2uTDAC(highLimit, range, cal.GetTransientDetectHighOffset(channel, range.calIdx), cal.GetTransientDetectHighGain(channel, range.calIdx), isMeasV)
                           : (isMeasV) ? CH_TDAC_DATA_TH_DATA_DAC_MAX_MASKED : CH_TDAC_DATA_TH_DATA_DAC_MIN_MASKED));
  reg.write(CH_THR_CTRL, CH_THR_CTRL_DAC_REG_WE | CH_THR_CTRL_DAC_ADR_WE | ((isMeasV) ? CH_THR_CTRL_DAC_ADR_A : CH_THR_CTRL_DAC_ADR_B));
  reg.waitForTag(reg.getTag(CH_THR_CTRL_DAC_SEND_USDELAY));

  // set low limit DAC (DAC B) if VI_MEASURE_V, else set high limit DAC (DAC A)
  reg.write(CH_TDAC_DATA, ((limMode == VI_TRANSIENT_TRIP_LOW || limMode == VI_TRANSIENT_TRIP_BOTH)
                           ? d2uTDAC(lowLimit, range, cal.GetTransientDetectLowOffset(channel, range.calIdx), cal.GetTransientDetectLowGain(channel, range.calIdx), isMeasV)
                           : (!isMeasV) ? CH_TDAC_DATA_TH_DATA_DAC_MAX_MASKED : CH_TDAC_DATA_TH_DATA_DAC_MIN_MASKED));
  reg.write(CH_THR_CTRL, CH_THR_CTRL_DAC_REG_WE | CH_THR_CTRL_DAC_ADR_WE | ((!isMeasV) ? CH_THR_CTRL_DAC_ADR_A : CH_THR_CTRL_DAC_ADR_B));
  reg.waitForTag(reg.getTag(CH_THR_CTRL_DAC_SEND_USDELAY));

  // update outputs for A&B DACs
  reg.write(CH_THR_CTRL, CH_THR_CTRL_LDAC);
  reg.waitForTag(reg.getTag(CH_THR_CTRL_DAC_SETTLE_USDELAY));

  // reset Transient Detect alarms
  reg.write(CH_THR_CTRL, CH_THR_CTRL_LTCH_H_L);
  reg.waitForTag(reg.getTag(CH_THR_CTRL_DAC_SEND_USDELAY));
}

void FPVI_PR_TRANSIENTDETECT_SETUP::disableTransientDetect(Core::Register &reg, bool isMeasV)
{
  // disable means setting limits to widest scope (low limit (DAC B) to min, high limit (DAC A) to max) to not detect or trigger alarms
  // set high limit DAC (DAC A) to DAC max value if VI_MEASURE_V, else set low limit DAC (DAC B) to DAC min value
  reg.write(CH_TDAC_DATA, ((isMeasV) ? CH_TDAC_DATA_TH_DATA_DAC_MAX_MASKED : CH_TDAC_DATA_TH_DATA_DAC_MIN_MASKED));
  reg.write(CH_THR_CTRL, CH_THR_CTRL_DAC_REG_WE | CH_THR_CTRL_DAC_ADR_WE | ((isMeasV) ? CH_THR_CTRL_DAC_ADR_A : CH_THR_CTRL_DAC_ADR_B));
  reg.waitForTag(reg.getTag(CH_THR_CTRL_DAC_SEND_USDELAY));

  // set low limit DAC (DAC B) to DAC min value if VI_MEASURE_V, else set high limit DAC (DAC A) to DAC max value
  reg.write(CH_TDAC_DATA, ((!isMeasV) ? CH_TDAC_DATA_TH_DATA_DAC_MAX_MASKED : CH_TDAC_DATA_TH_DATA_DAC_MIN_MASKED));
  reg.write(CH_THR_CTRL, CH_THR_CTRL_DAC_REG_WE | CH_THR_CTRL_DAC_ADR_WE | ((!isMeasV) ? CH_THR_CTRL_DAC_ADR_A : CH_THR_CTRL_DAC_ADR_B));
  reg.waitForTag(reg.getTag(CH_THR_CTRL_DAC_SEND_USDELAY));
  
  // update outputs for A&B DACs & init to GND
  reg.write(CH_THR_CTRL, CH_THR_CTRL_LDAC | CH_THR_CTRL_MUX_WE | CH_THR_CTRL_MUX_GND);
  reg.waitForTag(reg.getTag(CH_THR_CTRL_DAC_SETTLE_USDELAY));
  reg.write(CH_THR_CTRL, CH_THR_CTRL_LTCH_H_L); // reset Transient Detect alarms after all DACs are loaded
}

void FPVI_PR_TRANSIENTDETECT_SETUP::enableTransientDetectILimits(Core::Register &reg, double highLimit, double lowLimit, RangeInfo const &range, VI_TRANSIENT_STATUS limMode, int slotId, int instrRelId)
{
  // set DAC A&B values for transient detect in current mode
  StiQfviCalibration const &cal(GetCalibration(slotId));
  int const channel(FPVI_MatrixDefines::calcChanId(instrRelId));

  if (limMode == VI_TRANSIENT_TRIP_HIGH || limMode == VI_TRANSIENT_TRIP_BOTH) {
    reg.write(CH_TDAC_DATA, d2uTDAC(highLimit, range, cal.GetTransientDetectHighOffset(channel, range.calIdx), cal.GetTransientDetectHighGain(channel, range.calIdx), false));
    reg.write(CH_THR_CTRL, CH_THR_CTRL_DAC_REG_WE | CH_THR_CTRL_DAC_ADR_WE | CH_THR_CTRL_DAC_ADR_B);
    reg.waitForTag(reg.getTag(CH_THR_CTRL_DAC_SEND_USDELAY));
  }
  if (limMode == VI_TRANSIENT_TRIP_LOW || limMode == VI_TRANSIENT_TRIP_BOTH) {
    reg.write(CH_TDAC_DATA, d2uTDAC(lowLimit, range, cal.GetTransientDetectLowOffset(channel, range.calIdx), cal.GetTransientDetectLowGain(channel, range.calIdx), false));
    reg.write(CH_THR_CTRL, CH_THR_CTRL_DAC_REG_WE | CH_THR_CTRL_DAC_ADR_WE | CH_THR_CTRL_DAC_ADR_A);
    reg.waitForTag(reg.getTag(CH_THR_CTRL_DAC_SEND_USDELAY));
  }
  // update outputs for A&B DACs
  reg.write(CH_THR_CTRL, CH_THR_CTRL_LDAC);
  reg.waitForTag(reg.getTag(CH_THR_CTRL_DAC_SETTLE_USDELAY));
}

void FPVI_PR_TRANSIENTDETECT_SETUP::disableTransientDetectILimits(Core::Register &reg)
{
  // disable means setting limits to widest scope (low limit (DAC B) to min, high limit (DAC A) to max) to not detect or trigger alarms
  // set low limit DAC (DAC B) to DAC min value
  reg.write(CH_TDAC_DATA, CH_TDAC_DATA_TH_DATA_DAC_MIN_MASKED);
  reg.write(CH_THR_CTRL, CH_THR_CTRL_DAC_REG_WE | CH_THR_CTRL_DAC_ADR_WE | CH_THR_CTRL_DAC_ADR_B);
  reg.waitForTag(reg.getTag(CH_THR_CTRL_DAC_SEND_USDELAY));

  // set high limit DAC (DAC A) to DAC max value
  reg.write(CH_TDAC_DATA, CH_TDAC_DATA_TH_DATA_DAC_MAX_MASKED);
  reg.write(CH_THR_CTRL, CH_THR_CTRL_DAC_REG_WE | CH_THR_CTRL_DAC_ADR_WE | CH_THR_CTRL_DAC_ADR_A);
  reg.waitForTag(reg.getTag(CH_THR_CTRL_DAC_SEND_USDELAY));
  
  // update outputs for A&B DACs
  reg.write(CH_THR_CTRL, CH_THR_CTRL_LDAC);
  reg.waitForTag(reg.getTag(CH_THR_CTRL_DAC_SETTLE_USDELAY));
  // no need to reset alarms
}

bool FPVI_PR_TRANSIENTDETECT_SETUP::Validate(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value) const
{
  DO_PROFILE(Profiler profiler("FPVI_PR_TRANSIENTDETECT_SETUP::Validate"));

  if (!channelGangMgrInst.isAllMasterPins(pins)) {
    UTL_ReportError(UTL_ERR_INVALID_PIN,
                    "It is not allowed to set transient limits while the pin is non-master, there is at least one non-master pin inside.",
                    *prMgr->GetCurrentPins(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
    return false;
  }

  UTL_VI_TRANSIENTDETECT_SETUP_STRUCT const &val(static_cast<const UTL_VI_TRANSIENTDETECT_SETUP_STRUCT&>(value));

  switch (val.Task) {
  case UTL_TRANSIENTDETECT_TASK:
  {
    VI_MEASURE_TYPE const viMode(val.VIMode);
    VI_TRANSIENT_STATUS const limMode(val.LimMode);

    if (viMode != VI_MEASURE_I && viMode != VI_MEASURE_V) {
      UTL_ReportError (UTL_ERR_INVALID_PARAMETER, "Invalid Transient Detect measurement type",
                       FPVI_DRIVER::GetHardwareType(), "Value", val.VIMode, __FILE__, __LINE__);
      return false;
    }

    utl_IPinMLIter pinItr(pins.Begin());
    utl_IRFloatM1DIter loLimIter(val.LowLimit, pinItr);
    utl_IRFloatM1DIter hiLimIter(val.HighLimit, pinItr);
    double lowLimit(*loLimIter);
    double highLimit(*hiLimIter);
    for (; !pinItr.End(); ++pinItr) {
      int const instance(pinItr->GetInstance());
      double const max_value((viMode == VI_MEASURE_V) ? prConfigV->GetCache(instance) + 1.0 : prMeasureIRange->GetCache(instance) * 1.1);
      if ((highLimit > max_value || highLimit < -max_value) && (limMode == VI_TRANSIENT_TRIP_HIGH || limMode == VI_TRANSIENT_TRIP_BOTH)) {
        UTL_ReportError (UTL_ERR_PARAMETER_OUT_OF_RANGE, "Maximum limit of Transient Detect is out of range.",
                         *prMgr->GetCurrentPins(), NO_SITES,
                         "Value", FloatS(highLimit),
                         "Minimum constraint", FloatS(-max_value),
                         "Maximum constraint", FloatS(max_value),
                         __FILE__, __LINE__);
        return false;
      }

      if ((lowLimit > max_value || lowLimit < -max_value) && (limMode == VI_TRANSIENT_TRIP_LOW || limMode == VI_TRANSIENT_TRIP_BOTH)) {
        UTL_ReportError (UTL_ERR_PARAMETER_OUT_OF_RANGE, "Minimum limit of Transient Detect is out of range.",
                         *prMgr->GetCurrentPins(), NO_SITES,
                         "Value", FloatS(lowLimit),
                         "Minimum constraint", FloatS(-max_value),
                         "Maximum constraint", FloatS(max_value),
                         __FILE__, __LINE__);
        return false;
      }

      if ((lowLimit >= highLimit) && (limMode == VI_TRANSIENT_TRIP_BOTH)) {
        UTL_ReportError (UTL_ERR_INVALID_PARAMETER, "Minimum limit of Transient Detect cannot be less than the Maximum limit.",
                         *prMgr->GetCurrentPins(), NO_SITES,
                         "Minimum limit", FloatS(lowLimit),
                         "Maximum limit", FloatS(highLimit),
                         __FILE__, __LINE__);
        return false;
      }
    }
    break;
  }
  case UTL_TRANSIENTDETECT_ENABLE_TASK:
  {
    // TODO investigate why noop case for qfvi is faster for 1-3 pins benchmark case since
    // adding IsRedundant to the code below doesn't help the TTR
    for (utl_IPinMLIter pinItr(pins.Begin()); !pinItr.End(); ++pinItr) {
      int const instance(pinItr->GetInstance());
      VI_TRANSIENT_STATUS const limMode(prTransientDetectMode->GetCache(instance));
      if (limMode == VI_TRANSIENT_TRIP_NONE && val.Enable) {
        UTL_ReportError(UTL_ERR_GENERIC_WARNING, "Cannot enable with current Transient Detect status. First set Transient Limits with VI_TRANSIENT_TRIP_HIGH, VI_TRANSIENT_TRIP_LOW, or VI_TRANSIENT_TRIP_BOTH.",
                         *prMgr->GetCurrentPins(), NO_SITES,
                         "LimMode", VITransientStatusS(limMode), 
                         __FILE__, __LINE__);
        return false;
      }
    }
    break;
  }
  default: break; // unreachable
  }
  return true;
}

void FPVI_PR_TRANSIENTDETECT_SETUP::Write(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value)
{
  DO_PROFILE(Profiler profiler("FPVI_PR_TRANSIENTDETECT_SETUP::Write"));
  UTL_VI_TRANSIENTDETECT_SETUP_STRUCT const &val(static_cast<const UTL_VI_TRANSIENTDETECT_SETUP_STRUCT&>(value));

  Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
  Core::Register &reg(hwc.getRegister());
  switch (val.Task) {
  case UTL_TRANSIENTDETECT_TASK:
  {
    VI_MEASURE_TYPE const viMode(val.VIMode);
    VI_TRANSIENT_STATUS const limMode(val.LimMode);
    bool const isEnable(limMode != VI_TRANSIENT_TRIP_NONE);
    bool const isMeasV(viMode == VI_MEASURE_V);

    utl_IPinMLIter pinItr(pins.Begin());
    utl_IRFloatM1DIter loLimIter(val.LowLimit, pinItr);
    utl_IRFloatM1DIter hiLimIter(val.HighLimit, pinItr);
    // TODO add scalar testing
    for (; !pinItr.End(); ++pinItr) {
      int const instance(pinItr->GetInstance());
      double const max_value((isMeasV) ? prConfigV->GetCache(instance) : prConfigI->GetCache(instance));
      double lowLimit(*loLimIter);
      double highLimit(*hiLimIter);

      // Overwrite limit with ConfigV/I in case user sets it
      if (limMode == VI_TRANSIENT_TRIP_HIGH)
        lowLimit = -max_value;
      else if (limMode == VI_TRANSIENT_TRIP_LOW)
        highLimit = max_value;
      else if (limMode == VI_TRANSIENT_TRIP_NONE) {
        lowLimit = -max_value;
        highLimit = max_value;
      }

      if (!prTransientDetectEnable->IsRedundant(instance, isEnable) ||
          !prTransientDetectHiLim->IsRedundant(instance, highLimit) ||
          !prTransientDetectLoLim->IsRedundant(instance, lowLimit) ||
          !prTransientDetectMode->IsRedundant(instance, limMode) ||
          !prTransientDetectType->IsRedundant(instance, viMode)) {
        Core::ResourceItem const &rsrcItem(pinItr->GetTesterBusResourceItem());
        Core::Resource rsrc(rsrcItem);
        if (channelGangMgrInst.isGanged(rsrcItem))
          channelGangMgrInst.expandRsrc(rsrc, rsrcItem);
        reg.setResource(rsrc);
        if (isEnable) {
          int const multiplier((isMeasV) ? channelGangMgrInst.getStackMultiplier(rsrcItem) : channelGangMgrInst.getGangMultiplier(rsrcItem));
          setTransientDetect(reg, highLimit / multiplier, lowLimit / multiplier,
                             (isMeasV) ? rangeTD60V : getHwRange((prMeasureIRange->GetCache(instance) / multiplier), rangesTDI),
                             isMeasV, limMode, rsrcItem.getSlotId(), rsrcItem.getInstrRelativeId());
        }
        else
          disableTransientDetect(reg, isMeasV);

        // Update the cache
        prTransientDetectEnable->SetCache(instance, isEnable);
        prTransientDetectHiLim->SetCache(instance, highLimit); // keep stacked/ganged limits
        prTransientDetectLoLim->SetCache(instance, lowLimit); // keep stacked/ganged limits
        prTransientDetectMode->SetCache(instance, limMode);
        prTransientDetectType->SetCache(instance, viMode);
      }
    }
    break;
  }
  case UTL_TRANSIENTDETECT_ENABLE_TASK:
  {
    bool const isEnable(val.Enable);
    for (utl_IPinMLIter pinItr(pins.Begin()); !pinItr.End() ; ++pinItr) {
      int const instance(pinItr->GetInstance());
      if (!prTransientDetectEnable->IsRedundant(instance, isEnable)) {
        bool const isMeasV(prTransientDetectType->GetCache(instance) == VI_MEASURE_V);
        Core::ResourceItem const &rsrcItem(pinItr->GetTesterBusResourceItem());
        Core::Resource rsrc(rsrcItem);
        if (channelGangMgrInst.isGanged(rsrcItem))
          channelGangMgrInst.expandRsrc(rsrc, rsrcItem);
        reg.setResource(rsrc);
        if (isEnable) {
          int const multiplier((isMeasV) ? channelGangMgrInst.getStackMultiplier(rsrcItem) : channelGangMgrInst.getGangMultiplier(rsrcItem));
          setTransientDetect(reg, prTransientDetectHiLim->GetCache(instance) / multiplier,
                                  prTransientDetectLoLim->GetCache(instance) / multiplier,
                                  (isMeasV) ? rangeTD60V : getHwRange((prMeasureIRange->GetCache(instance) / multiplier), rangesTDI),
                                  isMeasV, prTransientDetectMode->GetCache(instance), rsrcItem.getSlotId(), rsrcItem.getInstrRelativeId());
        }
        else
          disableTransientDetect(reg, isMeasV);

        // Update the cache
        prTransientDetectEnable->SetCache(instance, isEnable);
      }
    }
    break;
  }
  default: break; // unreachable
  }
}

void FPVI_PR_TRANSIENTDETECT_VOLTAGE_LIMIT::GetConstraints(const utl_IPinML& pins, FloatM1D& min, FloatM1D& max) const
{
  utl_IPinMLIter pinItr(pins.Begin());
  utl_IRWFloatM1DIter minItr(min, pinItr);
  utl_IRWFloatM1DIter maxItr(max, pinItr);
  for (; !pinItr.End() ; ++pinItr) {
    double multiplierV(channelGangMgrInst.getStackMultiplier(pinItr->GetTesterBusResourceItem()));
    *minItr = (_min * multiplierV) - 1.0;
    *maxItr = (_max * multiplierV) + 1.0;
  }
}

void FPVI_PR_TRANSIENTDETECT_CURRENT_LIMIT::GetConstraints(const utl_IPinML& pins, FloatM1D& min, FloatM1D& max) const
{
  utl_IPinMLIter pinItr(pins.Begin());
  utl_IRWFloatM1DIter minItr(min, pinItr);
  utl_IRWFloatM1DIter maxItr(max, pinItr);
  for (; !pinItr.End() ; ++pinItr) {
    double multiplierI(channelGangMgrInst.getGangMultiplier(pinItr->GetTesterBusResourceItem()));
    *minItr = (_min * multiplierI) * 1.1;
    *maxItr = (_max * multiplierI) * 1.1;
  }
}

void FPVI_PR_ALARM_STATUS::Read(utl_IPinML const &pins, UTL_GENERIC_STRUCT &value)
{
  DO_PROFILE(Profiler profiler("FPVI_PR_ALARM_STATUS::Read"));

  if (!channelGangMgrInst.isAllMasterPins(pins)) {
    UTL_ReportError(UTL_ERR_INVALID_PIN,
                    "It is not allowed to set transient limits while the pin is non-master, there is at least one non-master pin inside.",
                    *prMgr->GetCurrentPins(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
    return;
  }

  Core::HWContext& hwc(Core::HWContext::getCurrentThreadHWContext());
  Core::Register& reg(hwc.getRegister());

  UTL_VI_READALARM_STRUCT const &val(static_cast<const UTL_VI_READALARM_STRUCT&>(value));
  unsigned const alarmToClear = val.AlarmsToClear;

  utl_IPinMLIter pinItr(pins.Begin());
  utl_IRWIntM1DIter alarmsIter(val.Alarms, pinItr);
  for (; !pinItr.End(); ++pinItr) {
    Core::ResourceItem const &rsrcItem(pinItr->GetTesterBusResourceItem());
    Core::Resource rsrc(rsrcItem);
    if (channelGangMgrInst.isGanged(rsrcItem))
      channelGangMgrInst.expandRsrc(rsrc, rsrcItem);

    if (QfviGetTestHeadBoard(rsrc.getSlotId())) {
      int alarms(VI_ALARM_NONE);
      for (Core::RsrcItemIter rItr(rsrc); !rItr.atEnd(); ++rItr) { // accumulate alarms for ganged configurations
        // Check clamp alarms
        reg.setResource(*rItr);
        unsigned const csr1RegData(reg.read(CH_CSR1));
        unsigned const clampErrData((csr1RegData & CH_CSR1_CLAMP_ERR) >> CH_CSR1_CLAMP_ERR_OFFSET);
        unsigned const wdogErrData((csr1RegData & CH_CSR1_WDOG_ERR) >> CH_CSR1_WDOG_ERR_OFFSET);
        if (clampErrData == CH_CSR1_CLAMP_ERR_POS)
          alarms |= VI_ALARM_CLAMP_MAX | VI_ALARM_CLAMP;
        if (clampErrData == CH_CSR1_CLAMP_ERR_NEG)
          alarms |= VI_ALARM_CLAMP_MIN | VI_ALARM_CLAMP;

        // Check gate alarm and duty cycle error (not used in FPVI anymore)
        if (wdogErrData == CH_CSR1_WDOG_DUTY_CYCLE_ERR)
          alarms |= VI_ALARM_DUTY_CYCLE;
        if (wdogErrData == CH_CSR1_WDOG_GATE_ON_ERR)
          alarms |= VI_ALARM_GATE;

        // Check transient detect latches
        unsigned const ctrlRegData(reg.read(CH_THR_CTRL));
        if ((ctrlRegData & CH_THR_CTRL_LTCH_L) == CH_THR_CTRL_LTCH_L)
          alarms |= VI_ALARM_TRANSIENT_LOWLIMIT;
        if ((ctrlRegData & CH_THR_CTRL_LTCH_H) == CH_THR_CTRL_LTCH_H)
          alarms |= VI_ALARM_TRANSIENT_HIGHLIMIT;
      }

      // Check LB_PRESENT status
      reg.setResource(rsrcItem);
      if ((reg.read(BRD_CSR) & BRD_CSR_LB_PRESENT_ERR) == BRD_CSR_LB_PRESENT_ERR) {
        alarms |= VI_ALARM_GATE;
      }
      // Clear LB_PRESENT latched
      if (alarmToClear & (VI_ALARM_GATE)) {
        reg.write(BRD_CSR, BRD_CSR_LB_PRESENT_ERR);
      }

      // Set utl_IRWIntM1DIter pinIter with the Read alarms
      *alarmsIter = alarms;

      // Clear clamp alarms
      reg.setResource(rsrc); // write to entire rsrc group
      unsigned clearCSR1Val(0);
      if (alarmToClear & (VI_ALARM_CLAMP_MAX + VI_ALARM_CLAMP_MIN + VI_ALARM_CLAMP))
        clearCSR1Val |= CH_CSR1_CLAMP_ERR & (CH_CSR1_CLAMP_ERR_CLR << CH_CSR1_CLAMP_ERR_OFFSET);

      // Clear gate alarms
      if (alarmToClear & (VI_ALARM_DUTY_CYCLE + VI_ALARM_GATE))
        clearCSR1Val |= CH_CSR1_WDOG_ERR & (CH_CSR1_WDOG_ERR_CLR << CH_CSR1_WDOG_ERR_OFFSET);

      // Clear transient detect limit alarms
      unsigned clearCTRLVal(0);
      if (alarmToClear & VI_ALARM_TRANSIENT_HIGHLIMIT)
        clearCTRLVal |= (CH_THR_CTRL_LTCH_H);
      if (alarmToClear & VI_ALARM_TRANSIENT_LOWLIMIT)
        clearCTRLVal |= (CH_THR_CTRL_LTCH_L);

      // Write registers
      reg.write(CH_CSR1, clearCSR1Val);
      reg.write(CH_THR_CTRL, clearCTRLVal);
    }
  }
}

FPVI_PR_RAILSV_SETUP::FPVI_PR_RAILSV_SETUP(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION description) :
  UTL_PROPERTY_STRUCT_PINML(propertyId, description),
  prRailsAutoEnabled(nullptr),
  prRailsMode(nullptr),
  prVrailMin(nullptr),
  prVrailMax(nullptr),
  prConfigMode(nullptr),
  prGateState(nullptr),
  prMeasureType(nullptr),
  prForceIRange(nullptr),
  prForceType(nullptr),
  prForceVRange(nullptr),
  prVForce(nullptr),
  prForceVSetup(nullptr),
  prConfigVChanged(nullptr),
  criteriaRails()
{
  int numSlot(0);
  Core::Resource rsrc("FPVI");
  for (Core::SlotRsrcIter sItr(rsrc); !sItr.atEnd(); ++sItr, ++numSlot) {
    EnergyStateList &energyStates(lastEnergyStates[sItr.getSlotId()]);
    energyStates.emplace_back(EnergyState()); // 4 channel pairs
    energyStates.emplace_back(EnergyState());
    energyStates.emplace_back(EnergyState());
    energyStates.emplace_back(EnergyState());
  }
  continuousRailsModeCache = std::vector<bool>(numSlot * NUM_CHANNELS_PER_BOARD_FPVI, false);
}

bool FPVI_PR_RAILSV_SETUP::Validate(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
{
  const UTL_VI_RAILS_SETUP_STRUCT& val(static_cast<const UTL_VI_RAILS_SETUP_STRUCT&>(value));
  
  switch (val.Task) {
  case UTL_RAILSV_TASK:
    if (!channelGangMgrInst.isAllMasterPins(pins)) {
      UTL_ReportError(UTL_ERR_INVALID_PIN,
                      "It is not allowed to set rails while the pin is non-master, there is at least one non-master pin inside.",
                      *prMgr->GetCurrentPins(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
      return false;
    }

    if (val.RailMode != UTL_VOID) {
      Cosmos::BitMask usedChannel;
      utl_IPinMLIter pinItr(pins.RBegin());
      utl_IRFloatM1DIter minItr(val.RailMin, pinItr);
      utl_IRFloatM1DIter maxItr(val.RailMax, pinItr);
      utl_IREnumM1DIter modeItr(val.RailMode, pinItr);
      for (; !pinItr.End(); --pinItr) {
        const utl_PinSRec& pinSRec(*pinItr);
        const int instance(pinSRec.GetInstance());
        const int instPair(getPairedInstance(pinSRec));
        const int channelIndex(instance / NUM_RESOURCES_PER_CHANNEL_FPVI);
        if (!usedChannel[channelIndex]) {
          usedChannel += channelIndex;

          if (prConfigMode->GetCache(instance) == VI_CONFIG_CONTINUOUS) {
            UTL_ReportError (UTL_ERR_INVALID_PIN,
                            "It is not allowed to change rails while the pin is in voltage supply mode(VI_CONFIG_CONTINUOUS)",
                            *prMgr->GetCurrentPins(), NO_SITES,
                            "Vmax", FloatS(*maxItr),
                            "Vmin", FloatS(*minItr),
                            "RailsMode", VIRailsModeS(*modeItr),
                            __FILE__, __LINE__);  
            return false;
          }
          else if (prConfigMode->GetCache(instPair) == VI_CONFIG_CONTINUOUS) {
            UTL_ReportError (UTL_ERR_INVALID_PIN,
                            "It is not allowed to change rails while the paired pin is in voltage supply mode(VI_CONFIG_CONTINUOUS)",
                            *prMgr->GetCurrentPins(), NO_SITES, 
                            "Vmax", FloatS(*maxItr),
                            "Vmin", FloatS(*minItr),
                            "RailsMode", VIRailsModeS(*modeItr),
                            __FILE__, __LINE__);
            return false;
          }

          switch (*modeItr) {
          case VI_RAILS_POSITIVE:
          case VI_RAILS_NEGATIVE:
          case VI_RAILS_BALANCED:
            break;
          default:
            UTL_ReportError (UTL_ERR_INVALID_PARAMETER,
                            "Unsupported rails mode, the valid rails mode are VI_RAILS_POSITIVE, VI_RAILS_NEGATIVE, and VI_RAILS_BALANCED",
                            *prMgr->GetCurrentPins(), NO_SITES, 
                            "Vmax", FloatS(*maxItr),
                            "Vmin", FloatS(*minItr),
                            "RailsMode", VIRailsModeS(*modeItr),
                            __FILE__, __LINE__);
            return false;
          }
        }
      }
    }
    else {
      if (!prMgr->ValidateProperty(VI_PR_VRAIL_MIN, pins, val.RailMin) || !prMgr->ValidateProperty(VI_PR_VRAIL_MAX, pins, val.RailMax))
        return false;

      Cosmos::BitMask usedChannel;
      utl_IPinMLIter pinItr(pins.RBegin());
      utl_IRFloatM1DIter minItr(val.RailMin, pinItr);
      utl_IRFloatM1DIter maxItr(val.RailMax, pinItr);
      for (; !pinItr.End(); --pinItr) {
        const utl_PinSRec& pinSRec(*pinItr);
        const int instance(pinSRec.GetInstance());
        const int instPair(getPairedInstance(pinSRec));
        const int channelIndex(instance / NUM_RESOURCES_PER_CHANNEL_FPVI);
        if (!usedChannel[channelIndex]) {
          usedChannel += channelIndex;

          const Core::ResourceItem& rItem(pinSRec.GetTesterBusResourceItem());
          const int stackMultiplier(channelGangMgrInst.getStackMultiplier(rItem));

          if (prConfigMode->GetCache(instance) == VI_CONFIG_CONTINUOUS) {
            UTL_ReportError(UTL_ERR_INVALID_PIN,
                            "It is not allowed to change rails while the pin is in voltage supply mode(VI_CONFIG_CONTINUOUS)",
                            *prMgr->GetCurrentPins(), NO_SITES,
                            "Vmax", FloatS(*maxItr),
                            "Vmin", FloatS(*minItr),
                            __FILE__, __LINE__);  
            return false;
          }
          else if (prConfigMode->GetCache(instPair) == VI_CONFIG_CONTINUOUS) {
            UTL_ReportError(UTL_ERR_INVALID_PIN,
                            "It is not allowed to change rails while the paired pin is in voltage supply mode(VI_CONFIG_CONTINUOUS)",
                            *prMgr->GetCurrentPins(), NO_SITES, 
                            "Vmax", FloatS(*maxItr),
                            "Vmin", FloatS(*minItr),
                            __FILE__, __LINE__);
            return false;
          }

          const double minRail(*minItr / stackMultiplier);
          const double maxRail(*maxItr / stackMultiplier);
          if (minRail >= maxRail) {
            UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
                            "The rails setting is invalid, Vmin >= Vmax",
                            *prMgr->GetCurrentPins(), NO_SITES,
                            "Vmax", FloatS(maxRail),
                            "Vmin", FloatS(minRail),
                            __FILE__, __LINE__);
            return false;
          }

          if (!(minRail >= FPVI_RAILSV_BAL_MIN && maxRail <= FPVI_RAILSV_BAL_MAX) &&
              !(minRail >= FPVI_RAILSV_NEG_MIN && maxRail <= FPVI_RAILSV_NEG_MAX) &&
              !(minRail >= FPVI_RAILSV_POS_MIN && maxRail <= FPVI_RAILSV_POS_MAX)) {
            UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
                            "The rails setting is invalid, the rails setting shall be in the range below",
                            *prMgr->GetCurrentPins(), NO_SITES,
                            {{"Vmax", FloatS(maxRail)},
                             {"Vmin", FloatS(minRail)},
                             {"Valid range in VI_RAILS_POSITIVE", StringS("-1V to 60V")},
                             {"Valid range in VI_RAILS_NEGATIVE", StringS("-60V to 1V")},
                             {"Valid range in VI_RAILS_BALANCED", StringS("-25V to 25V")}},
                            __FILE__, __LINE__);
            return false;
          }
        }
      }
    }
    break;
  case UTL_AUTO_RAILS_TASK: {
    if (!channelGangMgrInst.isAllMasterPins(pins)) {
      UTL_ReportError(UTL_ERR_INVALID_PIN,
                      "It is not allowed to enable automatic rails while the pin is non-master, there is at least one non-master pin inside.",
                      *prMgr->GetCurrentPins(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
      return false;
    }

    Cosmos::BitMask usedChannel;
    utl_IPinMLIter pinItr(pins.RBegin());
    for (; !pinItr.End(); --pinItr) {
      const utl_PinSRec& pinSRec(*pinItr);
      const int instance(pinSRec.GetInstance());
      const int instPair(getPairedInstance(pinSRec));
      const int channelIndex(instance / NUM_RESOURCES_PER_CHANNEL_FPVI);
      if (!usedChannel[channelIndex]) {
        usedChannel += channelIndex;

        if (prConfigMode->GetCache(instance) == VI_CONFIG_CONTINUOUS) {
          UTL_ReportError(UTL_ERR_INVALID_PIN,
                          "It is not allowed to enable automatic rails while the pin is in voltage supply mode(VI_CONFIG_CONTINUOUS)",
                          *prMgr->GetCurrentPins(), NO_SITES, UTL_VOID, __FILE__, __LINE__);  
          return false;
        }
        else if (prConfigMode->GetCache(instPair) == VI_CONFIG_CONTINUOUS) {
          UTL_ReportError(UTL_ERR_INVALID_PIN,
                          "It is not allowed to enable automatic rails while the paired pin is in voltage supply mode(VI_CONFIG_CONTINUOUS)",
                          *prMgr->GetCurrentPins(), NO_SITES, 
                          UTL_VOID,
                          __FILE__, __LINE__);
          return false;
        }
      }
    }
    break;
  }
  default:
    return false;
    break;
  }
  return true;
}

void FPVI_PR_RAILSV_SETUP::Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{
  const UTL_VI_RAILS_SETUP_STRUCT& val(static_cast<const UTL_VI_RAILS_SETUP_STRUCT&>(value));

  switch (val.Task) {
  case UTL_RAILSV_TASK: {
    UTL_SERIALIZER serializer(pins, criteriaRails);
    UTL_SERIALIZER_PHX_ITER itr(serializer);

    const bool isAutoRailMode(val.RailMode == UTL_VOID);
    const BoolM1D autoRailsModeM1D(pins.GetNumPins(), false);
    const BoolM1D configVChangedM1D(pins.GetNumPins(), false);
    if (isAutoRailMode) {
      serializer.SetDouble(CRITERIA_ID_RAILS_MIN, val.RailMin);
      serializer.SetDouble(CRITERIA_ID_RAILS_MAX, val.RailMax);
    }
    else {
      serializer.SetInt(CRITERIA_ID_RAILS_MODE, val.RailMode);
    }
    // for VI.SetRailsV, disable auto rails to reflect user intent
    serializer.SetBool(CRITERIA_ID_RAILS_AUTO_ENABLED, autoRailsModeM1D);
    serializer.SetBool(CRITERIA_ID_RAILS_CONFIG_V_CHANGED, configVChangedM1D);

    for (itr.Begin(UTL_SERIALIZER_ITER::ALL_GROUPS, false); !itr.End(); ++itr) {
     // Core::Resource rsrc(itr.GetResource());
      Core::Resource rsrc;
      channelGangMgrInst.expandRsrc(rsrc, itr.GetResource());

      double userMinRail(0.0);
      double userMaxRail(0.0);
      double minRail(0.0);
      double maxRail(0.0);
      VI_RAILS_MODE railsMode(VI_RAILS_BALANCED);
      if (isAutoRailMode) { // Get rails mode by min/max rails.
        int numSlaves(itr.GetOldIntValue(CRITERIA_ID_RAILS_NUM_STACK_SLAVES_CACHE));
        userMinRail = itr.GetNewDoubleValue(CRITERIA_ID_RAILS_MIN);
        userMaxRail = itr.GetNewDoubleValue(CRITERIA_ID_RAILS_MAX);
        minRail = userMinRail / numSlaves;
        maxRail = userMaxRail / numSlaves;
        
        if (minRail >= FPVI_RAILSV_BAL_MIN && maxRail <= FPVI_RAILSV_BAL_MAX) {
          railsMode = VI_RAILS_BALANCED;
        }
        else if (minRail >= FPVI_RAILSV_NEG_MIN && maxRail <= FPVI_RAILSV_NEG_MAX) {
          railsMode = VI_RAILS_NEGATIVE;
        }
        else { // (minRail >= FPVI_RAILSV_POS_MIN && maxRail <= FPVI_RAILSV_POS_MAX)
          railsMode = VI_RAILS_POSITIVE;
        }
      }
      else {
        railsMode = static_cast<VI_RAILS_MODE>(itr.GetNewIntValue(CRITERIA_ID_RAILS_MODE));
        switch (railsMode) {
        case VI_RAILS_POSITIVE:
          minRail = FPVI_RAILSV_POS_MIN;
          maxRail = FPVI_RAILSV_POS_MAX;
          break;
        case VI_RAILS_NEGATIVE:
          minRail = FPVI_RAILSV_NEG_MIN;
          maxRail = FPVI_RAILSV_NEG_MAX;
          break;
        case VI_RAILS_BALANCED:
          minRail = FPVI_RAILSV_BAL_MIN;
          maxRail = FPVI_RAILSV_BAL_MAX;
          break;
        default:
          break;
        }
      }

      const VI_GATE_STATE gateState(static_cast<VI_GATE_STATE>(itr.GetOldIntValue(CRITERIA_ID_RAILS_GATE_STATE_CACHE)));
      const VI_MEASURE_TYPE measType(static_cast<VI_MEASURE_TYPE>(itr.GetOldIntValue(CRITERIA_ID_RAILS_MEASURE_TYPE_CACHE)));
      const VI_FORCE_TYPE forceType(static_cast<VI_FORCE_TYPE>(itr.GetOldIntValue(CRITERIA_ID_RAILS_FORCE_TYPE_CACHE)));
      const double forceIRange(itr.GetOldDoubleValue(CRITERIA_ID_RAILS_FORCE_I_RANGE_CACHE));
      programPowerRails(itr.GetResource(), rsrc, itr.GetRegister(), gateState, measType, forceType, forceIRange, minRail, maxRail, railsMode, false);
    }
    break;
  }
  case UTL_AUTO_RAILS_TASK: {
    Cosmos::BitMask usedChannel;
    utl_IPinMLIter pinItr(pins.RBegin());
    for (; !pinItr.End(); --pinItr) {
      const int instance(pinItr->GetInstance());
      const int channelIndex(instance / NUM_RESOURCES_PER_CHANNEL_FPVI);
      if (!usedChannel[channelIndex]) {
        usedChannel += channelIndex;

        prRailsAutoEnabled->SetCache(instance, true);
        prRailsMode->SetCache(instance, VI_RAILS_BALANCED);
        prVrailMin->SetCache(instance, FPVI_RAILSV_BAL_MIN);
        prVrailMax->SetCache(instance, FPVI_RAILSV_BAL_MAX);
      }
    } 
    break;
  }
  default:
    break;
  }
}

void FPVI_PR_RAILSV_SETUP::setPowerRailsMode(const Core::Resource& rsrc, bool isContinuousMode)
{
  Core::Resource affectedRsrc;
  for (Core::RsrcItemIter rItr(rsrc); !rItr.atEnd(); ++rItr) {
    const Core::ResourceItem& rItem(rItr.getFirstResourceItem());
    const int channel(FPVI_MatrixDefines::calcChanId(rItem.getInstrRelativeId()));
    const int channelIndex(rItem.getInstrInfo().getInstanceIndex() * NUM_CHANNELS_PER_BOARD_FPVI + channel);
    if (continuousRailsModeCache[channelIndex] != isContinuousMode) {
      continuousRailsModeCache[channelIndex] = isContinuousMode;
      affectedRsrc += rItem;
    }
    
    const Core::ResourceItem& pairedItem(getPairedRsrcItem(rItem));
    const int pairedChan(FPVI_MatrixDefines::calcChanId(pairedItem.getInstrRelativeId()));
    const int pairedChanIdx(pairedItem.getInstrInfo().getInstanceIndex() * NUM_CHANNELS_PER_BOARD_FPVI + pairedChan);
    if (continuousRailsModeCache[pairedChanIdx] != isContinuousMode) {
      continuousRailsModeCache[pairedChanIdx] = isContinuousMode;
      affectedRsrc += pairedItem;
    }
  }
  unsigned int regVal(isContinuousMode ? CH_CSR2_PULSE_MODE_CONTINUOUS : CH_CSR2_PULSE_MODE_RESET);
  writeRegisterThroughSegmentIter(Core::HWContext::getCurrentThreadHWContext().getRegister(), affectedRsrc, (CH_CSR2_PULSE_MODE_WE | (CH_CSR2_PULSE_MODE & (regVal << CH_CSR2_PULSE_MODE_OFFSET))), CH_CSR2);
}

void FPVI_PR_RAILSV_SETUP::programPowerRails(const Core::Resource& masterRsrc, const Core::Resource& rsrc, Core::Register& reg, VI_GATE_STATE gateState, VI_MEASURE_TYPE measType, VI_FORCE_TYPE forceType, double forceIRange, double minRail, double maxRail, VI_RAILS_MODE railsMode, bool isAutoRailMode, bool isContinuousMode)
{
  unsigned int railModeRegVal(0);
  double hwPosRailVal(0.0);
  double hwNegRailVal(0.0);
  const double voltageShift(isContinuousMode ? FPVI_RAILS_CONTINUOUS_VOLTAGE_SHIFT : FPVI_RAILS_VOLTAGE_SHIFT);
  const Core::ResourceItem& rItemForRailsModeCache(masterRsrc.getFirstResourceItem());
  switch (railsMode) {
  case VI_RAILS_POSITIVE:
    hwPosRailVal = (maxRail + voltageShift) / 2.0;
    hwNegRailVal = hwPosRailVal;
    railModeRegVal = RAIL_MISC_SW_A_POS;
    break;
  case VI_RAILS_NEGATIVE:
    hwNegRailVal = -(minRail - voltageShift) / 2.0;
    hwPosRailVal = hwNegRailVal;
    railModeRegVal = RAIL_MISC_SW_A_NEG;
    break;
  case VI_RAILS_BALANCED: {
    hwNegRailVal = -(minRail - voltageShift);
    hwPosRailVal = maxRail + voltageShift;
    railModeRegVal = RAIL_MISC_SW_A_SPLIT;

    const int gangFactor = channelGangMgrInst.getGangMultiplier(rItemForRailsModeCache);
    if (forceType == VI_FORCE_I && getHwRange(forceIRange / gangFactor, rangesFI).idx <= RANGEI_50mA) { // maintain rails separation for IRange 5uA to 50mA
      if (hwNegRailVal < FPVI_RAILSV_BAL_SEPARATION_MIN) {
        hwNegRailVal = FPVI_RAILSV_BAL_SEPARATION_MIN;
      }
      if (hwPosRailVal < FPVI_RAILSV_BAL_SEPARATION_MIN) {
        hwPosRailVal = FPVI_RAILSV_BAL_SEPARATION_MIN;
      }
    }
    break;
  }
  default:
    break;
  }

  std::vector<std::unique_ptr<GateOnOffHandler>> gateOnOffHandlers;

  // Serializer will return the cache value of first pin, but the pins will not be updated during segment iteration.
  // It's a workaround to retrieve the correct cache value by resource item since the resource will be updated during segment iteration.
  const VI_RAILS_MODE preRailsMode(prRailsMode->GetCache(resourceMap.findInstance(rItemForRailsModeCache)));
  if (preRailsMode != railsMode) {
    gateOnOffHandlers.emplace_back(new GateOnOffHandler(*this, reg, masterRsrc, rsrc, gateState, measType)); // This class handles the behavior of gate on/off and measure type change
    if (!gateOnOffHandlers.back()->isSettleDown()) { // It's not supported to reach here unless hardware issue.
      UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, "It is timeout to set rails, the hardware could have some errors.", *prMgr->GetCurrentPins(), NO_SITES, UTL_VOID, __FILE__, __LINE__); // TODO why GENERIC_CRITICAL? reword message
      return;
    } // End of check force 0V
  }

  for (Core::RsrcItemIter rsrcItr(rsrc); !rsrcItr.atEnd(); ++rsrcItr) {
    const Core::ResourceItem& rItem(rsrcItr.getResourceItem());
    const StiQfviCalibration &cal(GetCalibration(rItem.getSlotId()));
    int channel(FPVI_MatrixDefines::calcChanId(rItem.getInstrRelativeId()));
    hwPosRailVal -= cal.GetPowerSupplyOffset(channel, FPVI_RAILS_CALIBRATION_INDEX_POSITIVE);
    hwPosRailVal *= cal.GetPowerSupplyGain(channel, FPVI_RAILS_CALIBRATION_INDEX_POSITIVE);
    hwNegRailVal -= cal.GetPowerSupplyOffset(channel, FPVI_RAILS_CALIBRATION_INDEX_NEGATIVE);
    hwNegRailVal *= cal.GetPowerSupplyGain(channel, FPVI_RAILS_CALIBRATION_INDEX_NEGATIVE);

    const VI_RAILS_MODE preRailsMode(prRailsMode->GetCache(resourceMap.findInstance(rItem))); // check not only master channel but also slave channels
    // SPR188025, forced wait for power dissipation to avoid burning diodes
    EnergyState &lastEnergyState(lastEnergyStates[rItem.getSlotId()][channel % FPVI_PAIRED_CHANNEL_OFFSET]);
    if (preRailsMode != railsMode) { // since power accumulation only happen on rail switching, no need to cool down if rail switching does not happen
      const Cosmos::CpuTickTime &lastSwitchTime(lastEnergyState.time);
      const double lastEnergy(lastEnergyState.energy); // accumulated energy of last rail switching
      const double newEnergy((preRailsMode == VI_RAILS_BALANCED || railsMode == VI_RAILS_BALANCED) ? ENERGY_BALANCED : ENERGY_POS_NEG);
      const double dissipatedEnergy = Cosmos::CpuTickTime().time(lastSwitchTime) * ENERGY_COOLING_RATE;

      // 1. if time interval from last rail switching to now is long enough to dissipate last energy, we will have a zero last energy.
      // 2. plus expected energy bump of incoming rail switching
      double accumulatedEnergy = ((lastEnergy > dissipatedEnergy) ? (lastEnergy - dissipatedEnergy) : 0.0) + newEnergy;

      // if accumulated energy after rail switching larger than threshold, force wait until it not over threshold to protect diodes from burning
      if (accumulatedEnergy > ENERGY_LIMITATION) {
        // Force a wait here to prevent any overheating Zeners
        const double usDelay((accumulatedEnergy - ENERGY_LIMITATION) / ENERGY_COOLING_RATE * 1.0e6);
        Cosmos::MicroSecDelay::wait(usDelay);
        accumulatedEnergy = ENERGY_LIMITATION;
      }
      lastEnergyState.energy = accumulatedEnergy;
      reg.setResource(rItem);
      reg.write(RAIL_MISC, RAIL_MISC_RAIL_SW_A_WE | (RAIL_MISC_RAIL_SW_A & (railModeRegVal << RAIL_MISC_RAIL_SW_A_OFFSET)));
    }
    else {
      reg.setResource(rItem);
    }

    reg.write(RDAC_DATA, RDAC_DATA_R0 | (railsDouble2reg(hwNegRailVal) << RDAC_DATA_DATA_OFFSET)); // write neg rail to buffer first
    reg.write(RDAC_DATA, RDAC_DATA_R1 | (railsDouble2reg(hwPosRailVal) << RDAC_DATA_DATA_OFFSET)); // write pos rail and apply neg rail as well

    if (preRailsMode != railsMode) { // since power accumulation only happen on rail switching, no need to update timestamp if rail switching not happen
      lastEnergyState.time.tag(); //set timestamp for last rail switching
    }

    const int instance(resourceMap.findInstance(rItem));
    const int pairedInst(resourceMap.findInstance(getPairedRsrcItem(rItem)));
    const int multiplier(channelGangMgrInst.getStackMultiplier(rItem));
    const double vRailMin(minRail * multiplier);
    const double vRailMax(maxRail * multiplier);
    prVrailMin->SetCache(instance, vRailMin);
    prVrailMin->SetCache(pairedInst, vRailMin); // the rail is shared by channel 1/5, 2/6, 3/7, and 4/8.
    prVrailMax->SetCache(instance, vRailMax);
    prVrailMax->SetCache(pairedInst, vRailMax);
    prRailsMode->SetCache(instance, railsMode);
    prRailsMode->SetCache(pairedInst, railsMode);
    prRailsAutoEnabled->SetCache(instance, isAutoRailMode);
    prRailsAutoEnabled->SetCache(pairedInst, isAutoRailMode);
  }
}

void FPVI_PR_RAILSV_SETUP::setPowerRailsVoltage(const Core::ResourceItem& rItem, const Core::Resource& rsrc, double minRail, double maxRail)
{
  DO_PROFILE(Profiler p("FPVI_PR_RAILSV_SETUP::setPowerRailsVoltage"));

  const int instance(resourceMap.findInstance(rItem));
  const bool isContinuousMode(continuousRailsModeCache[instance / NUM_RESOURCES_PER_CHANNEL_FPVI]);
  VI_RAILS_MODE railsMode(prRailsMode->GetCache(instance));
  double newMinRail(0.0);
  double newMaxRail(0.0);

  // The rails mode need to be changed in auto rails mode
  bool isModeChangeNeeded(false);
  const double negativeMaxV(isContinuousMode ? FPVI_RAILSV_NEG_CONTINUOUS_MAX : FPVI_RAILSV_NEG_MAX);
  const double positiveMinV(isContinuousMode ? FPVI_RAILSV_POS_CONTINUOUS_MIN : FPVI_RAILSV_POS_MIN);
  switch (railsMode) {
  case VI_RAILS_BALANCED:
    isModeChangeNeeded = !(minRail >= FPVI_RAILSV_BAL_MIN && maxRail <= FPVI_RAILSV_BAL_MAX);
    break;
  case VI_RAILS_NEGATIVE:
    isModeChangeNeeded = !(minRail >= FPVI_RAILSV_NEG_MIN && maxRail <= negativeMaxV);
    break;
  case VI_RAILS_POSITIVE:
    isModeChangeNeeded = !(minRail >= positiveMinV && maxRail <= FPVI_RAILSV_POS_MAX);
    break;
  default:
    break;
  }

  if (isModeChangeNeeded) {
    if (minRail >= FPVI_RAILSV_BAL_MIN && maxRail <= FPVI_RAILSV_BAL_MAX) {
      railsMode = VI_RAILS_BALANCED;
      newMinRail = (minRail > 0) ? 0 : std::max(minRail, FPVI_RAILSV_BAL_MIN);
      newMaxRail = (maxRail < 0) ? 0 : std::min(maxRail, FPVI_RAILSV_BAL_MAX);
    }
    else if (minRail >= FPVI_RAILSV_NEG_MIN && maxRail <= negativeMaxV) {
      railsMode = VI_RAILS_NEGATIVE;
      newMinRail = (minRail > 0) ? 0 : std::max(minRail, FPVI_RAILSV_NEG_MIN);
      newMaxRail = (maxRail < 0) ? 0 : std::min(maxRail, negativeMaxV);
    }
    else if (minRail >= positiveMinV && maxRail <= FPVI_RAILSV_POS_MAX) {
      railsMode = VI_RAILS_POSITIVE;
      newMinRail = (minRail > 0) ? 0 : std::max(minRail, positiveMinV);
      newMaxRail = (maxRail < 0) ? 0 : std::min(maxRail, FPVI_RAILSV_POS_MAX);
    }
  }
  else {
    newMinRail = (minRail > 0) ? 0 : minRail;
    newMaxRail = (maxRail < 0) ? 0 : maxRail;
  }

  const int multiplier(channelGangMgrInst.getStackMultiplier(rItem));
  if (prVrailMin->IsRedundant(instance, newMinRail * multiplier) && prVrailMax->IsRedundant(instance, newMaxRail * multiplier)) return;

  Core::Register& reg(Core::HWContext::getCurrentThreadHWContext().getRegister());
  const VI_GATE_STATE gateState(prGateState->GetCache(instance));
  const VI_MEASURE_TYPE measType(prMeasureType->GetCache(instance));
  const VI_FORCE_TYPE forceType(prForceType->GetCache(instance));
  const double forceIRange(prForceIRange->GetCache(instance));
  programPowerRails(rItem, rsrc, reg, gateState, measType, forceType, forceIRange, newMinRail, newMaxRail, railsMode, true, isContinuousMode);
}

void FPVI_PR_RAILSV_SETUP::setProperties(UTL_PROPERTY_BOOL_MUX_PM1D *lprRailsAutoEnabled,
                                         FPVI_PR_RAILS_MODE *lprRailsMode,
                                         FPVI_PR_FLOAT_MUX_PM1D *lprVrailMin,
                                         FPVI_PR_FLOAT_MUX_PM1D *lprVrailMax,
                                         FPVI_PR_CONFIG_MODE *lprConfigMode,
                                         FPVI_PR_GATE_STATE *lprGateState,
                                         FPVI_PR_MEASURE_TYPE *lprMeasureType,
                                         FPVI_PR_FLOAT_MUX_PM1D *lprForceIRange,
                                         FPVI_PR_FORCE_TYPE *lprForceType,
                                         FPVI_PR_FLOAT_MUX_PM1D *lprForceVRange,
                                         FPVI_PR_FLOAT_MUX_PM1D *lprVForce,
                                         UTL_PROPERTY_INT_MUX_PM1D *lprNumStackSlaves,
                                         FPVI_PR_FORCEV_SETUP *lprForceVSetup,
                                         UTL_PROPERTY_BOOL_MUX_PM1D *lprConfigVChanged)
{
  prRailsAutoEnabled = lprRailsAutoEnabled;
  prRailsMode = lprRailsMode;
  prVrailMin = lprVrailMin;
  prVrailMax = lprVrailMax;
  prConfigMode = lprConfigMode;
  prGateState = lprGateState;
  prMeasureType = lprMeasureType;
  prForceIRange = lprForceIRange;
  prForceType = lprForceType;
  prForceVRange = lprForceVRange;
  prVForce = lprVForce;
  prNumStackSlaves = lprNumStackSlaves;
  prForceVSetup = lprForceVSetup;
  prConfigVChanged = lprConfigVChanged;

  criteriaRails.AddInt(CRITERIA_ID_RAILS_MODE, UTL_CRITERION_SCALAR, prRailsMode);
  criteriaRails.AddDouble(CRITERIA_ID_RAILS_MIN, UTL_CRITERION_SCALAR, prVrailMin);
  criteriaRails.AddDouble(CRITERIA_ID_RAILS_MAX, UTL_CRITERION_SCALAR, prVrailMax);
  criteriaRails.AddBool(CRITERIA_ID_RAILS_CONFIG_V_CHANGED, UTL_CRITERION_SCALAR, prConfigVChanged);
  criteriaRails.AddInt(CRITERIA_ID_RAILS_GATE_STATE_CACHE, UTL_CRITERION_SCALAR, prGateState);
  criteriaRails.AddInt(CRITERIA_ID_RAILS_MEASURE_TYPE_CACHE, UTL_CRITERION_SCALAR, prMeasureType);
  criteriaRails.AddDouble(CRITERIA_ID_RAILS_FORCE_I_RANGE_CACHE, UTL_CRITERION_SCALAR, prForceIRange);
  criteriaRails.AddInt(CRITERIA_ID_RAILS_FORCE_TYPE_CACHE, UTL_CRITERION_SCALAR, prForceType);
  criteriaRails.AddInt(CRITERIA_ID_RAILS_NUM_STACK_SLAVES_CACHE, UTL_CRITERION_SCALAR, prNumStackSlaves);
  criteriaRails.AddBool(CRITERIA_ID_RAILS_AUTO_ENABLED, UTL_CRITERION_SCALAR, prRailsAutoEnabled);
}

FPVI_PR_RAILSV_SETUP::GateOnOffHandler::GateOnOffHandler(FPVI_PR_RAILSV_SETUP& prRailsVSetup, Core::Register& reg, const Core::Resource& masterRsrc, const Core::Resource& expandedRsrc, VI_GATE_STATE gateState, VI_MEASURE_TYPE measType) :
  prRailsVSetup(prRailsVSetup), 
  rsrc(expandedRsrc), 
  reg(reg),
  gateOffRsrc(),
  isMeasTypeChanged(false)
{
  // perform gate-off and set FV=0V to ensure pass CH_CSR2:OM checking
  if (gateState == VI_GATE_ON) {
    gateOffRsrc += expandedRsrc;
  }

  for (Core::RsrcItemIter rsrcItr(masterRsrc); !rsrcItr.atEnd(); ++rsrcItr) { // gate off for paired pins
    const Core::ResourceItem& rItem(rsrcItr.getResourceItem());
    const Core::ResourceItem& pairedItem(getPairedRsrcItem(rItem));
    const int instance(resourceMap.findInstance(pairedItem));
    if (prRailsVSetup.prGateState->GetCache(instance) == VI_GATE_ON) {
      Core::Resource gangRsrc;
      channelGangMgrInst.expandRsrc(gangRsrc, pairedItem);
      gateOffRsrc += gangRsrc;
    }
  }

  if (gateOffRsrc.any()) {
    gateOffAndForceZero(gateOffRsrc);
  }

  if (measType != VI_MEASURE_V) {
    isMeasTypeChanged = true;
    reg.setResource(expandedRsrc);
    reg.write(CH_GATE_OFF, CH_GATE_OFF_MEAS_TYPE_SEL_WE | (CH_GATE_OFF_MEAS_TYPE_SEL & (CH_GATE_OFF_MEAS_TYPE_SEL_MV << CH_GATE_OFF_MEAS_TYPE_SEL_OFFSET)));
  }
}

bool FPVI_PR_RAILSV_SETUP::GateOnOffHandler::isSettleDown()
{
  // Check force 0V is settled, the OM register implementation is in CPLD which is not planed to changed, so it can't handle by status poller.
  bool isSettleDown(false);
  bool const isSim(Core::TesterBus::TesterItf::isSimMode());
  unsigned int timer(isSim ? 1 : FPVI_RAILS_FV_SETTLING_TIMEOUT); // 5 sec
  unsigned const OM_SETTLE(isSim ? 0 : FPVI_RAILS_FV_SETTLING_INTERVAL);
  while (!isSettleDown && (--timer > 0)) {
    isSettleDown = true;
    reg.setResource(rsrc);
    reg.write(CH_CSR2, CH_CSR2_OM_WE); // clear measurement
    reg.write(CH_CSR2, CH_CSR2_OM_WE | CH_CSR2_OM); // do measurement
    reg.waitForTag(reg.getTag(OM_SETTLE));
    for (Core::RsrcItemIter rsrcItr(rsrc); !rsrcItr.atEnd(); ++rsrcItr) {
      reg.setResource(rsrcItr.getResourceItem()); // FPVI does not support rsrcgrp read due to CPLD per channel regs
      isSettleDown &= !(reg.read(CH_CSR2) & CH_CSR2_OM);
    }
  }
  return isSim ? true : isSettleDown;
}

void FPVI_PR_RAILSV_SETUP::GateOnOffHandler::gateOffAndForceZero(const Core::Resource& rsrc)
{ // TODO assume rsrc is segExpandedRsrcs? or always segitr if fast (also pass in as hwcontext?)
  reg.setResource(rsrc);
  reg.write(GATE_ON, GATE_ON_GATE_ON_WE); // gateoff

  // force 0V @5VR: rItr because of swcal
  StiQfviCalibration const &cal(GetCalibration(rsrc.getFirstResourceItem().getSlotId())); // master, paired and slaves are all in same slot
  static RangeInfo const &rangef5v(rangesFV[RANGEFV_5V]);
  static int const rangef5vCalIdx(rangef5v.calIdx);
  for (Core::RsrcItemIter rItr(rsrc); !rItr.atEnd(); ++rItr) {
    reg.setResource(*rItr);
    int const channel(FPVI_MatrixDefines::calcChanId(rItr.getInstrRelativeId()));
    reg.write(CH_FDAC, CH_FDAC_F_DATA & (d2uFDAC(0.0, cal.GetForceOffset(channel, rangef5vCalIdx), cal.GetForceGain(channel, rangef5vCalIdx), rangef5v.lsb) << CH_FDAC_F_DATA_OFFSET));
  }
  reg.setResource(rsrc);
  static unsigned const chFmodeLdRangef5v(CH_FMODE_LD | rangef5v.uval);
  reg.write(CH_FMODE, chFmodeLdRangef5v); // load and set to 5VR
}

FPVI_PR_RAILSV_SETUP::GateOnOffHandler::~GateOnOffHandler()
{
  if (gateOffRsrc.any()) {
    reg.setResource(gateOffRsrc);
    reg.write(GATE_ON, GATE_ON_GATE_ON_WE | (GATE_ON_GATE_ON & (GATE_ON_GATE_ON << GATE_ON_GATE_ON_OFFSET)));
  }

  if (isMeasTypeChanged) {
    reg.setResource(rsrc);
    reg.write(CH_GATE_OFF, CH_GATE_OFF_MEAS_TYPE_SEL_WE | (CH_GATE_OFF_MEAS_TYPE_SEL & (CH_GATE_OFF_MEAS_TYPE_SEL_MI << CH_GATE_OFF_MEAS_TYPE_SEL_OFFSET)));
  }
}

void FPVI_PR_READ_OUTPUT_RESISTANCE::Read(const utl_IPinML& pins, FloatM1D& value)
{
  value = 0.0; // Always 0.0, no need for piter
}

void FPVI_PR_WAIT::Read(const utl_IPinML& pins, BoolM1D& val) {
  //This line should be the very first. It's very time sensitive used for checking timeout.
  const std::chrono::steady_clock::time_point begin = std::chrono::steady_clock::now();

  if (!channelGangMgrInst.isAllMasterPins(pins)) {
    UTL_ReportError(UTL_ERR_INVALID_PIN, 
                    "Unable to Wait for a non-master pin, pins contains non-master pin.",
                    *prMgr->GetCurrentPins(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
  }

  Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
  Core::Register &reg(hwc.getRegister());
  Core::Resource busyRsrc;
  // Check if no busy bit is set
  for (Core::SegmentRsrcIter segItr(pins.GetFilteredTesterBusResource()); !segItr.atEnd(); ++segItr) {
    const Core::ResourceItem& rItem(segItr->getFirstResourceItem());
    reg.setResource(rItem);    
    if (reg.getStatusItem("ADC_BUSY")->isSet() || reg.getStatusItem("RAIL_DAC_BUSY")->isSet() || reg.getStatusItem("AWG_BUSY")->isSet()) {
      busyRsrc |= *segItr;
    }
  }

  if (busyRsrc.any()) {
    //lambda: calculate elapsed time since stepping into this function
    auto calculateElapsedTime = [&begin]() -> int {
      const std::chrono::steady_clock::time_point now = std::chrono::steady_clock::now();
      return std::chrono::duration_cast<std::chrono::microseconds>(now - begin).count();
    };

    const int timeoutUs(prTimeout->GetCache() * 1e6);
    const int intervalOfReadRegister(6); // 2 us interval for read a register, and each of resource will read 3 registers
    int remainUs(timeoutUs - calculateElapsedTime());
    while (busyRsrc.any() && remainUs > 0) {
      int intervalUs(busyRsrc.getNumResourceItems() * intervalOfReadRegister);
      hwc.usDelay().wait(intervalUs);

      Core::Resource tmpBusyRsrc(busyRsrc);
      for (Core::RsrcItemIter rItr(tmpBusyRsrc); !rItr.atEnd(); ++rItr) {
        const Core::ResourceItem& rItem(rItr.getFirstResourceItem());
        reg.setResource(rItem);
        
        // check ADC busy
        bool isStillBusy(reg.getStatusItem(adcBusyItems[FPVI_MatrixDefines::calcChanId(rItem.getInstrRelativeId())])->isSet());
        // check Rail DAC busy
        isStillBusy |= (reg.read(RAIL_MISC) & RAIL_MISC_RP);
        // check AWG busy
        isStillBusy |= (reg.read(AWG_CSR) & AWG_CSR_BUSY);

        if (!isStillBusy) {
          busyRsrc -= rItem;
        }
      }

      remainUs = timeoutUs - calculateElapsedTime();
    }
    
    val = false; // set false as default
    if (busyRsrc.any()) {
      utl_IPinML busyPins(pins);
      busyPins.FilterToTesterBusRsrc(busyRsrc);
      utl_IPinMLIter pinItr(busyPins.Begin());
      utl_IRWBoolM1DIter vItr (val, pinItr);
      for (; !pinItr.End(); ++pinItr) {
        *vItr = true;
      }
    }
  }
  else {
    val = false;
  }
}

FPVI_PR_WAIT_FOR_CHARGE::GateOffHandler::GateOffHandler(Core::Register& reg, const Core::Resource& lrsrc, UTL_PROPERTY_BOOL_MUX_PM1D * prRailsAutoEnabled, FPVI_PR_GATE_STATE *prGateState) : 
  reg(reg), 
  rsrc(lrsrc)
{
  for (Core::RsrcItemIter rItr(lrsrc); !rItr.atEnd(); ++rItr) {
    const Core::ResourceItem& rItem(rItr.getFirstResourceItem());
    const int instance(resourceMap.findInstance(rItem));
    if ((VI_GATE_ON != prGateState->GetCache(instance))) {
      rsrc -= rItem;
    }
  }

  if (!rsrc.empty()) {
    for (Core::SegmentRsrcIter segItr(rsrc); !segItr.atEnd(); ++segItr) {
      reg.setResource(*segItr);
      reg.write(GATE_ON, GATE_ON_GATE_ON_WE); // gate off  
    }
  }
}

FPVI_PR_WAIT_FOR_CHARGE::GateOffHandler::~GateOffHandler()
{
  if (!rsrc.empty()) { 
    for (Core::SegmentRsrcIter segItr(rsrc); !segItr.atEnd(); ++segItr) {
      reg.setResource(*segItr);
      reg.write(GATE_ON, GATE_ON_GATE_ON_WE | (GATE_ON_GATE_ON & (GATE_ON_GATE_ON << GATE_ON_GATE_ON_OFFSET))); // recover to gate on
    }
  }
}

void FPVI_PR_WAIT_FOR_CHARGE::Read(utl_IPinML const &pins, BoolM1D &value)
{
  DO_PROFILE(Profiler profiler("FPVI_PR_WAITFOR_CHARGE::Read"));
  if (!channelGangMgrInst.isAllMasterPins(pins)) {
    UTL_ReportError(UTL_ERR_INVALID_PIN, 
                    "Unable to Wait for charge with a non-master pin, pins contains non-master pin.",
                    *prMgr->GetCurrentPins(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
    return;
  }

  Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
  Core::Register &reg(hwc.getRegister());
  utl_IPinMLIter pinItr(pins.Begin());
  utl_IRWBoolM1DIter vItr(value, pinItr);

  // This method is an optimized method to expire the credit/charge/pulse wait-delay of the FPVI.
  // This optimized method breaks down the operation in stages: 
  //    1) expand the resources to include channels that are ganged with the pins that were passed in
  //    2) determine the channels that need recharge
  //    3) gate-off the channels that need recharge
  //    4) wait-for recharge for all the resources
  //    5) gate the channels back on.
  const Core::Resource& rsrc(pins.GetFilteredTesterBusResource());
  Core::Resource needRechargeRsrc;
  Core::Resource timeoutRsrc;
  Core::Resource expandRsrc;
  if (channelGangMgrInst.isNotGanged(rsrc)) {
    expandRsrc += rsrc;
  }
  else {
    channelGangMgrInst.expandRsrc(expandRsrc, rsrc);
  }

  for (Core::RsrcItemIter rItr(expandRsrc); !rItr.atEnd(); ++rItr) {
    const Core::ResourceItem& rItem(rItr.getFirstResourceItem());
    reg.setResource(rItem);
    if (reg.read(CH_MISC) & CH_MISC_DATA) {
      needRechargeRsrc += rItem;
    }
  }

  if (needRechargeRsrc.empty()) { // Return early; no channels need recharge
    value = false;
    return;
  }

  GateOffHandler gateOffHandler(reg, needRechargeRsrc, prRailsAutoEnabled, prGateState); // The resource item has been set to the register. And the gate will be recovered in the destructor.

  for (Core::RsrcItemIter rItr(needRechargeRsrc); !rItr.atEnd(); ++rItr) {
    const Core::ResourceItem& rItem(rItr.getFirstResourceItem());
    reg.setResource(rItem);
    unsigned gateState(reg.read(CH_CSR1) & CH_CSR1_WDOG_SM);
    unsigned gateOnCount(reg.read(CH_MISC) & CH_MISC_DATA);
    int timeoutCounter(FPVI_WAIT_FOR_CHARGE_TIMEOUT); // this counter takes about 0.5s for timeout.
    while (((gateState != 0) || (gateOnCount != 0)) && --timeoutCounter) {
      gateState = reg.read(CH_CSR1) & CH_CSR1_WDOG_SM;
      gateOnCount = reg.read(CH_MISC) & CH_MISC_DATA;
      reg.waitForTag(reg.getTag(FPVI_WAIT_FOR_CHARGE_INTERVAL));
    }

    if (timeoutCounter <= 0) {
      timeoutRsrc += rItem;
    }
  }

  reg.setResource(expandRsrc);
  reg.write(CH_CSR1, CH_CSR1_WDOG_ERR & (CH_CSR1_WDOG_ERR_CLR << CH_CSR1_WDOG_ERR_OFFSET)); // reset watch dog error.

  for (; !pinItr.End(); ++pinItr) {
    const Core::ResourceItem& rItem(pinItr->GetTesterBusResourceItem());
    if (timeoutRsrc.hasIntersect(rItem)) {
      *vItr = true;
    }
    else {
      *vItr = false;
    }
  }
}

void FPVI_PR_DUTY_CYCLE_CREDIT::Read(utl_IPinML const &pins, FloatM1D &value)
{
  DO_PROFILE(Profiler profiler("FPVI_PR_DUTY_CYCLE_CREDIT::Read"));
  if (!channelGangMgrInst.isAllMasterPins(pins)) {
    UTL_ReportError(UTL_ERR_INVALID_PIN, 
                    "Unable to read duty cycle credit by a non-master pin, pins contains non-master pin.",
                    *prMgr->GetCurrentPins(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
    return;
  }

  Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
  Core::Register &reg(hwc.getRegister());
  utl_IPinMLIter pinItr(pins.Begin());
  utl_IRWFloatM1DIter vItr(value, pinItr);
  for (; !pinItr.End() ; ++pinItr) {
    const Core::ResourceItem& rItem(pinItr->GetTesterBusResourceItem());
    Core::Resource expandedRsrc;
    if (channelGangMgrInst.isGanged(rItem)) {
      channelGangMgrInst.expandRsrc(expandedRsrc, rItem);
    }
    else {
      expandedRsrc += rItem;
    }

    bool isGateError(false);
    for (Core::RsrcItemIter rItr(expandedRsrc); !rItr.atEnd() && !isGateError; ++rItr) {
      reg.setResource(rItr->getFirstResourceItem());
      isGateError |= (reg.read(CH_CSR1) & CH_CSR1_WDOG_ERR);
    }

    if (isGateError) {
      *vItr = 0.0;
    }
    else {
      double result(1.0);
      for (Core::RsrcItemIter rItr(expandedRsrc); !rItr.atEnd() && !isGateError; ++rItr) {
        reg.setResource(rItr->getFirstResourceItem());
        double gateOnCounter(static_cast<double>(static_cast<int>(reg.read(CH_MISC) & CH_MISC_DATA)));
        result = std::min(result, 1.0 - (gateOnCounter / FPVI_MAX_GATE_ON_COUNTER));
      }
      *vItr = result;
    }
  }
}

FPVI_PIN_TYPE_INTERPRETER::FPVI_PIN_TYPE_INTERPRETER(UTL_DRIVER *driver, int hwType) :
  VI_PIN_TYPE_INTERPRETER(driver, hwType),
  prConfigV(nullptr),
  prMeasureVRange(nullptr),
  prClampVMin(nullptr),
  prClampVMax(nullptr),
  prConfigI(nullptr),
  prMeasureIRange(nullptr),
  prClampIMin(nullptr),
  prClampIMax(nullptr),
  prPerChannelClampVMax(nullptr), 
  prPerChannelClampVMin(nullptr),
  prPerChannelClampIMax(nullptr),
  prPerChannelClampIMin(nullptr)
{
}

void FPVI_PIN_TYPE_INTERPRETER::setProperties(FPVI_PR_CONFIG *lprConfigV,
                                              FPVI_PR_FLOAT_MUX_PM1D *lprMeasureVRange,
                                              FPVI_PR_CLAMP_MIN *lprClampVMin,
                                              FPVI_PR_CLAMP_MAX *lprClampVMax,
                                              FPVI_PR_CONFIG *lprConfigI,
                                              FPVI_PR_FLOAT_MUX_PM1D *lprMeasureIRange,
                                              FPVI_PR_CLAMP_MIN *lprClampIMin,
                                              FPVI_PR_CLAMP_MAX *lprClampIMax,
                                              UTL_PROPERTY_INT_MUX_PM1D *lprNumStackSlaves,
                                              UTL_PROPERTY_FLOAT_MUX_PM1D *lprPerChannelClampVMax,
                                              UTL_PROPERTY_FLOAT_MUX_PM1D *lprPerChannelClampVMin,
                                              UTL_PROPERTY_FLOAT_MUX_PM1D *lprPerChannelClampIMax,
                                              UTL_PROPERTY_FLOAT_MUX_PM1D *lprPerChannelClampIMin)
{
  prConfigV = lprConfigV;
  prMeasureVRange = lprMeasureVRange;
  prClampVMin = lprClampVMin;
  prClampVMax = lprClampVMax;
  prConfigI = lprConfigI;
  prMeasureIRange = lprMeasureIRange;
  prClampIMin = lprClampIMin;
  prClampIMax = lprClampIMax;
  prNumStackSlaves = lprNumStackSlaves;
  prPerChannelClampVMax = lprPerChannelClampVMax;
  prPerChannelClampVMin = lprPerChannelClampVMin;
  prPerChannelClampIMax = lprPerChannelClampIMax;
  prPerChannelClampIMin = lprPerChannelClampIMin;
}

void FPVI_PIN_TYPE_INTERPRETER::Write(const utl_IPinML &pins, const UTL_GENERIC_STRUCT &value)
{
  // The base class needs to be called first in order to initialize the constraints tracking infrastructure
  VI_PIN_TYPE_INTERPRETER::Write(pins, value);

  // Note this method gets called once per unique pin type name, where __Type = VI and __Instrument contains the token "FPVI"
  UTLPinTypeStruct const &val(static_cast<UTLPinTypeStruct const &>(value));
  if (val.DoReset) { // cleanup for new configuration
    channelGangMgrInst.clear();
    return;
  }

  UTLPinType pinType(val.PinTypeObjID);
  if (!pinType.Valid()) {
    pinType.SetResolveError();
    return;
  }

  FloatS iccMax = FPVI_CURRENT_MAX;
  FloatS vccMax = FPVI_VOLTAGE_MAX;
  if (PINTYPE_VI_PIN == pinType.GetBasicType()) {
    UTLVIPinType viPinType = pinType.GetVIPinType();
    if (viPinType.Valid() && viPinType.CheckControlFlag(UTLVIPinType::AllowGanging))
    {
      // current
      iccMax = viPinType.GetMaxAbsoluteCurrent();
      if (iccMax == UTL_VOID) // user not defined current
      {
        iccMax = FPVI_CURRENT_MAX;
      }

      // voltage 
      UTL::Expression expr = pinType.GetMaxAbsExpr(PINTYPE_VOLTAGE);
      if (expr.Valid()) {
        vccMax = expr.GetFloatValue().GetScalarValue();
      }
      if (vccMax == UTL_VOID) // user not defined voltage 
      {
        vccMax = FPVI_VOLTAGE_MAX;
      }
    }
  }

  GANG_MULTIPLIER gangMultiplier = static_cast<GANG_MULTIPLIER>(std::ceil(fabs(iccMax / FPVI_CURRENT_MAX)));
  GANG_MULTIPLIER stackMultiplier = static_cast<GANG_MULTIPLIER>(std::ceil(fabs(vccMax / FPVI_VOLTAGE_MAX)));

  int totalGangNum(0);
  GANG_TYPE gangType(GANG_TYPE::NO_GANGANDSTACK);
  if (ChannelGangMgr::isGanged(gangMultiplier)) {
    totalGangNum += static_cast<int>(gangMultiplier);
    gangType = GANG_TYPE::GANG;
  }
  if (ChannelGangMgr::isGanged(stackMultiplier)) {
    totalGangNum += static_cast<int>(stackMultiplier);
    gangType = (gangType == GANG_TYPE::NO_GANGANDSTACK) ? GANG_TYPE::STACK : GANG_TYPE::MIX;
  }

  // check constraints
  bool isPass(true);
  if (!ChannelGangMgr::isValidGang(gangMultiplier)) {
    UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
                    "FPVI doesn't allow gang mode with following values.",
                    *prMgr->GetCurrentPins(), NO_SITES,
                    "Request Current", addUnitForValue(iccMax, "A"),
                    "Max constraint", addUnitForValue(FPVI_CURRENT_MAX * static_cast<int>(GANG_MULTIPLIER::GANG_MAX), "A"),
                    __FILE__, __LINE__);
    pinType.SetResolveError();
    isPass = false;
  }

  if (!ChannelGangMgr::isValidGang(stackMultiplier)) {
    UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
                    "FPVI doesn't allow stack mode with following values.",
                    *prMgr->GetCurrentPins(), NO_SITES,
                    "Request Voltage", addUnitForValue(vccMax, "V"),
                    "Max constraint", addUnitForValue(FPVI_VOLTAGE_MAX* static_cast<int>(GANG_MULTIPLIER::GANG_MAX), "V"),
                    __FILE__, __LINE__);
    pinType.SetResolveError();
    isPass = false;
  }

  if (isPass && totalGangNum > static_cast<int>(GANG_MULTIPLIER::GANG_MAX)) {
    //check combination of gang and stack
    UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
                    "FPVI doesn't allow gang and stack mode with following values.",
                    *prMgr->GetCurrentPins(), NO_SITES,
                    "Request Current", addUnitForValue(iccMax, "A"),
                    "Max constraint", addUnitForValue(FPVI_CURRENT_MAX * static_cast<int>(GANG_MULTIPLIER::GANG_MAX), "A"),
                    "Request Voltage", addUnitForValue(vccMax, "V"),
                    "Max constraint", addUnitForValue(FPVI_VOLTAGE_MAX* static_cast<int>(GANG_MULTIPLIER::GANG_MAX), "V"),
                    __FILE__, __LINE__);
    pinType.SetResolveError();
    isPass = false;
  }

  if (!isPass) return; // follow VI100 behavior
  
  // check for improper usage of channel
  utl_IPinMLIter pinItr;
  for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr)
  {
    Core::ResourceItem const &firstRItem(ChannelGangMgr::getFirstRsrcItemOfChannel(pinItr->GetTesterBusResourceItem()));

    if (isPass) {
      const int channel(FPVI_MatrixDefines::calcChanId(firstRItem.getInstrRelativeId()) + 1); // 1 base
      if (!ChannelGangMgr::isLegalMasterChannel(channel, totalGangNum)) {

        UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                        "Channel usage error - specified pin is not master channel of ganged group",
                        UTL_GetPinMLFromPgid((*pinItr).GetPgid()),
                        (*pinItr).GetSite(),
                        "Gang Multiplier",
                        IntS(totalGangNum),
                        __FILE__,
                        __LINE__);
        pinType.SetResolveError();
        isPass = false;
      }
    }

    //check if the ganged channel are used already
    if (ChannelGangMgr::isGanged(totalGangNum)) {
      int const rsrcItemId(firstRItem.getRsrcNum());

      std::ostringstream mask;
      mask <<  "0-" << (totalGangNum-1);
      Cosmos::BitMask gangMask(mask.str());

      gangMask.shift((rsrcItemId));
      Core::Resource gangRsrc(ChannelGangMgr::createGangResourceGroup(firstRItem.getName(), gangMask));
      gangMask.clear();
      
      // check if gangRsrc has existed and given error if multiplier is different
      if (channelGangMgrInst.isResourceUsed(gangRsrc)) { 
        const Core::ResourceItem &masterRsrc(channelGangMgrInst.getMasterResource(gangRsrc)); // it's now the Master of gangRsrc which is rsrcItem
        if (totalGangNum != channelGangMgrInst.getMultiplier(masterRsrc)) {
          const int instrRelId(masterRsrc.getInstrRelativeId());
          if (instrRelId != -1) {
            gangMask += instrRelId;
          }
        }
      }

      if (gangMask.any()) {
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                        "Channel usage error - channel(s) already used by another pin with a different ganging",
                        *pinItr,
                        "Channel(s)", StringS(gangMask.str().c_str()),
                        __FILE__, __LINE__);
        pinType.SetResolveError();
        isPass = false;
      }
      else {
        channelGangMgrInst.insertGangedResource(firstRItem, gangRsrc, gangType);
      }
    }
  } // for piniter

  if (!isPass) return; // follow VI100 behavior, setCache only when all validation are passing.

  Cosmos::BitMask usedChannels;
  for (pinItr = pins.RBegin(); !pinItr.End(); --pinItr) {
    const int instance(pinItr->GetInstance());
    const int channelIndex(instance / NUM_RESOURCES_PER_CHANNEL_FPVI);

    if (usedChannels[channelIndex]) continue;
    usedChannels += channelIndex;

    updateCaches(instance, iccMax, vccMax, static_cast<int>(stackMultiplier));
  }

  pinType.UpdateHWConstraint(GetHWType(), PINTYPE_CURRENT, -iccMax, iccMax); // update my constraint values
  pinType.UpdateHWConstraint(GetHWType(), PINTYPE_VOLTAGE, -vccMax, vccMax); // update my constraint values
}

void FPVI_PIN_TYPE_INTERPRETER::updateCaches(int instance, double iccMax, double vccMax, int stackMultiplier) 
{
  prConfigI->SetCache(instance, iccMax);
  prClampIMax->SetCache(instance, iccMax);
  prClampIMin->SetCache(instance, -iccMax);
  prPerChannelClampIMax->SetCache(instance, iccMax);
  prPerChannelClampIMin->SetCache(instance, -iccMax);
  prMeasureIRange->SetCache(instance, iccMax);
  prConfigV->SetCache(instance, vccMax);
  prClampVMax->SetCache(instance, vccMax);
  prClampVMin->SetCache(instance, -vccMax);
  prPerChannelClampVMax->SetCache(instance, vccMax);
  prPerChannelClampVMin->SetCache(instance, -vccMax);
  prMeasureVRange->SetCache(instance, vccMax);
  prNumStackSlaves->SetCache(instance, stackMultiplier);
}

void FPVI_PR_ABUS_CONNECT_QUERY::Read(const utl_IPinML& pins, UTL_GENERIC_STRUCT& value)
{
  DO_PROFILE(Profiler p("FPVI_PR_ABUS_CONNECT_QUERY::Read"));

  const UTL_ABUS_CONNECT_QUERY_STRUCT& val(static_cast<const UTL_ABUS_CONNECT_QUERY_STRUCT&>(value));

  // Validate the path. We will do the validation here since this is a
  // Read property and the Validate method is not called.
  if (val.Path != SYS_PATH_INSTRUMENT) {
    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid connect path specified. Supported Path1/Path2 is SYS_PATH_INSTRUMENT",
                    *prMgr->GetCurrentPins(), NO_SITES, "Path", val.Path, __FILE__, __LINE__);
    return;
  }

  if (val.Mode != SYS_VI_MODE_LOCAL) {
    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid connect mode specified. Supported Mode1/Mode2 is SYS_VI_MODE_LOCAL",
                    *prMgr->GetCurrentPins(), NO_SITES, "Mode", val.Mode, __FILE__, __LINE__);
    return;
  }

  if (UTL_DataSeqManager::getInstance().IsSeqRecording()) {
    std::ostringstream msg;
    msg << UTL_BOARD_NAME_FPVI << ": SYS.Connect() not supported in bus sequences.\n";
    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, msg.str().c_str());
    return;
  }

  // The instrument supports 2 connections (CALBUS HF, and CALBUS).
  for (utl_IPinMLIter piter(pins.Begin()); !piter.End(); ++piter)
  {
    int pin_index = (*piter).GetPinIndex();
    SITE site = (*piter).GetSite();

    val.ConnectionNum[site][pin_index] = 2;
    val.ConnectionPoints[site][pin_index][0] = UTL_CALBUS_HF | UTL_CALBUS_LF;
    val.ConnectionID[site][pin_index][0] = FPVI_ABUS_CONNECTION_CALBUS_LOCAL_HFLF;
    val.ConnectionPoints[site][pin_index][1] = UTL_CALBUS_HF;
    val.ConnectionID[site][pin_index][1] = FPVI_ABUS_CONNECTION_CALBUS_LOCAL_HF;
  }
}

FPVI_PR_ABUS_CONNECT_SETUP::FPVI_PR_ABUS_CONNECT_SETUP(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION description) :
  UTL_PROPERTY_STRUCT_PINML(propertyId, description),
  prConnectSetup(nullptr),
  prConnectPath(nullptr),
  prHSConnectMode(nullptr)
{
}

void FPVI_PR_ABUS_CONNECT_SETUP::setProperties(FPVI_PR_CONNECT_SETUP* lprConnectSetup,
                                                FPVI_PR_CONNECT_PATH* lprConnectPath,
                                                FPVI_PR_CONNECT_MODE* lprHSConnectMode)
{
  prConnectSetup = lprConnectSetup;
  prConnectPath = lprConnectPath;
  prHSConnectMode = lprHSConnectMode;
}

void FPVI_PR_ABUS_CONNECT_SETUP::updateConnectSettlingDelay(CONNECT_STATE state, double &settlingTime)
{
  const double relaySettlingTimeUs = (state == CONNECT_ON) ? 300.0 : 50.0;
  if (relaySettlingTimeUs > settlingTime)
    settlingTime = relaySettlingTimeUs;
}

bool FPVI_PR_ABUS_CONNECT_SETUP::Validate(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
{
  DO_PROFILE(Profiler p("FPVI_PR_ABUS_CONNECT_SETUP::Validate"));

  const UTL_ABUS_CONNECT_SETUP_STRUCT& val(static_cast<const UTL_ABUS_CONNECT_SETUP_STRUCT&>(value));

  switch (val.Task) {
  case UTL_ABUS_CONNECT_TASK:
    if (!channelGangMgrInst.isAllMasterPins(pins)) {
      UTL_ReportError(UTL_ERR_INVALID_PIN, 
                      "It is not allowed to connect while the pin is non-master pin, pins contains non-master pin.",
                      *prMgr->GetCurrentPins(), NO_SITES,
                      "Path", SYSConnectPathS(val.Path),
                      "Mode", SYSConnectModeS(val.Mode), __FILE__, __LINE__);
      return false;
    }
    break;
  case UTL_ABUS_DISCONNECT_TASK:
    if (!channelGangMgrInst.isAllMasterPins(pins)) {
      UTL_ReportError(UTL_ERR_INVALID_PIN, 
                      "It is not allowed to disconnect while the pin is non-master pin, pins contains non-master pin.",
                      *prMgr->GetCurrentPins(), NO_SITES,
                      "Path", SYSConnectPathS(val.Path),
                      "Mode", SYSConnectModeS(val.Mode), __FILE__, __LINE__);
      return false;
    }
    break;

  default: //unreachable: only when system general layer has issues
    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Unsupported ABUS connect task",
                    NO_SITES, UTL_VOID, __FILE__, __LINE__);
    return false;
  }

  return true;
}

void FPVI_PR_ABUS_CONNECT_SETUP::Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{
  DO_PROFILE(Profiler p("FPVI_PR_ABUS_CONNECT_SETUP::Write"));

  const UTL_ABUS_CONNECT_SETUP_STRUCT& val(static_cast<const UTL_ABUS_CONNECT_SETUP_STRUCT&>(value));

  double settlingTime = 0;
  const int numPins = pins.GetNumPins();
  using namespace SEG0::CPIN;
  Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
  Core::Register &reg(hwc.getRegister());

  // TODO no need to use slot, simplify. Also once a slot is connected to calbus, connection is done and no other channel of the slot can connect
  auto writeCpinxRegister = [&hwc, &reg] (const int slot, const unsigned int regVal) {
    unsigned int calbus_WE_mask = (CALBUS_G_WE | CALBUS_LS_WE | CALBUS_HS_WE | CALBUS_LF_WE | CALBUS_HF_WE);
    Core::Instrument *instr = Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot);
    Core::RegisterBus &regBus(instr->getRegisterBusByIndex(0));
    reg.setRegisterBus(regBus);
    reg.write(CALBUS, calbus_WE_mask | regVal);
  };

  switch (val.Task) {
  case UTL_ABUS_CONNECT_TASK:
  {
    utl_IPinMLIter piter;
    utl_IRUnsignedM1DIter idIter(val.ConnectionID, piter);

    for (piter = pins.Begin(); !piter.End(); ++piter) {
      const int instance(piter->GetInstance());
      const Core::ResourceItem &rsrcItem(piter->GetTesterBusResourceItem());
      const int slot = piter->GetBoardSlot();

      Core::Resource calRsrc;
      if (channelGangMgrInst.isGanged(rsrcItem)) {
        channelGangMgrInst.expandRsrc(calRsrc, rsrcItem);
      }
      else {
        calRsrc += rsrcItem;
      }

      switch (*idIter) {
      case FPVI_ABUS_CONNECTION_CALBUS_LOCAL_HFLF:
      {
        bool guard_hi(false), sense_low(false), sense_hi(false), force_low(true), force_hi(true); // close KB3: BHF, KB4: BHL
        const unsigned int data = ( (!! guard_hi)  << CALBUS_G_OFFSET |
                                    (!! sense_low) << CALBUS_LS_OFFSET |
                                    (!! sense_hi)  << CALBUS_HS_OFFSET |
                                    (!! force_low) << CALBUS_LF_OFFSET |
                                    (!! force_hi)  << CALBUS_HF_OFFSET );
        writeCpinxRegister(slot, data);

        reg.setResource(calRsrc);
        reg.write(RLY, ((RLY_LFC_WE | RLY_LFC) | (RLY_HFC_WE | RLY_HFC)));
        prConnectSetup->setRelayCache(calRsrc, RLY_LFC, 1);
        prConnectSetup->setRelayCache(calRsrc, RLY_HFC, 1);
        prConnectSetup->updateRlyGndCommon(calRsrc);
        break;
      }

      case FPVI_ABUS_CONNECTION_CALBUS_LOCAL_HF:
      {
        bool guard_hi(false), sense_low(false), sense_hi(false), force_low(false), force_hi(true); // close KB3: BHF
        const unsigned int data = ( (!! guard_hi)  << CALBUS_G_OFFSET |
                                    (!! sense_low) << CALBUS_LS_OFFSET |
                                    (!! sense_hi)  << CALBUS_HS_OFFSET |
                                    (!! force_low) << CALBUS_LF_OFFSET |
                                    (!! force_hi)  << CALBUS_HF_OFFSET );
        writeCpinxRegister(slot, data);

        reg.setResource(calRsrc);
        reg.write(RLY, (RLY_HFC_WE | RLY_HFC));
        prConnectSetup->setRelayCache(calRsrc, RLY_HFC, 1);
        prConnectSetup->updateRlyGndCommon(calRsrc);
        break;
      }

      default: //unreachable: only when system general layer has issues
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Analog Bus not supported - use Cal Bus only",
                        NO_SITES, UTL_VOID, __FILE__, __LINE__);
        break;
      }

      prHSConnectMode->SetCache(instance, VI_MODE_LOCAL);
      prConnectPath->SetCache(instance, VI_TO_ABUS);
    }
    break;
  }

  case UTL_ABUS_DISCONNECT_TASK:
  {
    utl_IPinMLIter piter;
    utl_IRUnsignedM1DIter idIter(val.ConnectionID, piter);

    for (piter = pins.Begin(); !piter.End(); ++piter) {
      const Core::ResourceItem &rsrcItem(piter->GetTesterBusResourceItem());
      const int slot = piter->GetBoardSlot();

      Core::Resource calRsrc;
      if (channelGangMgrInst.isGanged(rsrcItem)) {
        channelGangMgrInst.expandRsrc(calRsrc, rsrcItem);
      }
      else {
        calRsrc += rsrcItem;
      }

      switch (*idIter) {
      case FPVI_ABUS_CONNECTION_CALBUS_LOCAL_HFLF:
      {
        writeCpinxRegister(slot, 0);
        reg.setResource(calRsrc);
        reg.write(RLY, ((RLY_LFC_WE | RLY_LFC_OPEN << RLY_LFC_OFFSET) | (RLY_HFC_WE | RLY_HFC_RESET << RLY_HFC_OFFSET)));
        prConnectSetup->setRelayCache(calRsrc, RLY_LFC, 0);
        prConnectSetup->setRelayCache(calRsrc, RLY_HFC, 0);
        prConnectSetup->updateRlyGndCommon(calRsrc);
        break;
      }

      case FPVI_ABUS_CONNECTION_CALBUS_LOCAL_HF:
      {
        writeCpinxRegister(slot, 0);
        reg.setResource(calRsrc);
        reg.write(RLY, (RLY_HFC_WE | RLY_HFC_RESET << RLY_HFC_OFFSET));
        prConnectSetup->setRelayCache(calRsrc, RLY_HFC, 0);
        prConnectSetup->updateRlyGndCommon(calRsrc);
        break;
      }

      default: //unreachable: only when system general layer has issues
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Analog Bus not supported - use Cal Bus only",
                        NO_SITES, UTL_VOID, __FILE__, __LINE__);
        break;
      }

    }

    // Accumulate the settling time:
    updateConnectSettlingDelay(CONNECT_OFF, settlingTime);

    // Call the disconnect property:
    VIConnectPathM1D pathM1D(numPins, UTL::VI_DISCONNECTED);
    VIConnectModeM1D modeM1D(numPins, VI_MODE_LOCAL);
    prConnectSetup->Write(pins, UTL_VI_CONNECT_STRUCT(UTL_VI_DISCONNECT_TASK, pathM1D, modeM1D, UTL_VOID));
    
    break;
  }

  default: //unreachable: has already blocked by Validate()
    break;
  }

  // Queue a settling delay:
  // TODO: test time if multiplier cost much time. Leave it now, because in some other places, it use us.
  if (settlingTime != 0)
    delayMgr->QueueSystemDelay(settlingTime * 1e-6); //us -> s
}

// DC Test
FPVI_PR_CFM::FPVI_PR_CFM(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION description) :
  UTL_PROPERTY_STRUCT_PINML(propertyId, description),
  prForceVSetup(nullptr),
  prForceISetup(nullptr),
  prForceType(nullptr),
  prMeasureSamples(nullptr),
  prMeasureDelay(nullptr),
  prForceV(nullptr),
  prForceI(nullptr),
  prForceVRange(nullptr),
  prForceIRange(nullptr),
  prClampVMax(nullptr),
  prClampVMin(nullptr),
  prClampIMin(nullptr),
  prClampIMax(nullptr),
  prMeasureVRange(nullptr),
  prMeasureIRange(nullptr),
  prConnectSetup(nullptr),
  prConnectPath(nullptr),
  prHSConnectMode(nullptr),
  prGateState(nullptr),
  prMeasureSetup(nullptr),
  prMeasureClear(nullptr),
  prMeasureType(nullptr),
  prMeasureMode(nullptr),
  prMeasureFilterType(nullptr),
  prChannelForceV(nullptr),
  prRippleConnectPath(nullptr),
  prConfigMode(nullptr),
  criteriaGate()
{
}

bool FPVI_PR_CFM::Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
{
  // This is the normal (typical) validation; there is no extended validation.
  const UTL_VI_CFM_STRUCT& val(static_cast<const UTL_VI_CFM_STRUCT&>(value));

  if (val.Task == UTL_VI_CFM_DISCONNECT_TASK)
    return true; // there is nothing to validate for this task

  //------------------------------------------------------------------
  // Validate UTL_VI_CFM_SETUP_AND_START_TASK
  //------------------------------------------------------------------
#ifdef GET_REGION_TIMES
  CFM_RegionTimer rt("FPVI_PR_CFM::Validate UTL_VI_CFM_SETUP_AND_START_TASK", __LINE__);
#endif
 
  //------------------------------------------------------------------
  // Validate the unsupported values
  //------------------------------------------------------------------

  const int numPins = pins.GetNumPins();
  if (!prForceType->Validate(pins, VIForceTypeM1D(numPins, val.ForceType)))
    return false;

  if (!prMeasureType->Validate(pins, VIMeasureTypeM1D(numPins, val.MeasType)))
    return false;

  switch ( val.ConnectSequence ) {
  case VI_CONNECT_BEFORE :
  case VI_DISCONNECT_AFTER :
  case VI_CONNECT_AND_DISCONNECT :
  case VI_NO_CONNECT :
    break;
  default :
    std::ostringstream err;
    err << "Unsupported Connect Sequence " << val.ConnectSequence;
    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, err.str().c_str());
    return false;
  }

  //------------------------------------------------------------------
  // Validate the values that have simple constraints
  //------------------------------------------------------------------
  if (!prMeasureSamples->Validate(pins, UnsignedM1D(numPins, val.Samples)))
    return false;

  if (!prMeasureDelay->Validate(pins, FloatM1D(numPins, val.SettlingTime)))
    return false;

  if (val.ForceType == VI_FORCE_V) {
    if (!prForceV->Validate(pins, FloatM1D(numPins, val.ForceValue)))
      return false;
    if (!prForceVRange->Validate(pins, FloatM1D(numPins, val.ForceRange)))
      return false;
    if (!prClampIMax->Validate(pins, FloatM1D(numPins, val.ClampMax)))
      return false;
    if (!prClampIMin->Validate(pins, FloatM1D(numPins, val.ClampMin)))
      return false;
  }
  else {
    if (!prForceI->Validate(pins, FloatM1D(numPins, val.ForceValue)))
      return false;
    if (!prForceIRange->Validate(pins, FloatM1D(numPins, val.ForceRange)))
      return false;
    if (!prClampVMax->Validate(pins, FloatM1D(numPins, val.ClampMax)))
      return false;
    if (!prClampVMin->Validate(pins, FloatM1D(numPins, val.ClampMin)))
      return false;
  }

  if(val.MeasType == VI_MEASURE_V) {
    if (!prMeasureVRange->Validate(pins, FloatM1D(numPins, val.MeasRange)))
      return false;
  }
  else {
    if (!prMeasureIRange->Validate(pins, FloatM1D(numPins, val.MeasRange)))
      return false;
  }
   
  return true;
}

//------------------------------------------------------------------------------
void FPVI_PR_CFM::Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{
  const UTL_VI_CFM_STRUCT& val(static_cast<const UTL_VI_CFM_STRUCT&>(value));

  const int numPins = pins.GetNumPins();
  if(val.Task == UTL_VI_CFM_DISCONNECT_TASK) {  
    VIConnectPathM1D pathM1D(numPins, VI_DISCONNECTED);
    VIConnectModeM1D modeM1D(numPins, VI_MODE_LOCAL);
    prConnectSetup->Write(pins, UTL_VI_CONNECT_STRUCT(UTL_VI_DISCONNECT_TASK, pathM1D, modeM1D, UTL_VOID)); // Disconnect without hot switching
    return;
  }
  
  //------------------------------------------------------------------
  // UTL_VI_CFM_SETUP_AND_START_TASK
  //------------------------------------------------------------------

  bool doConnect((VI_CONNECT_BEFORE == val.ConnectSequence) || (VI_CONNECT_AND_DISCONNECT == val.ConnectSequence));

  //-----------------------------------------------------
  // Logic similar to VI.Gate(Pins, VI_GATE_OFF_LOZ);
  //-----------------------------------------------------
  if(doConnect) {
    writeGateState(pins, VI_GATE_OFF_LOZ);
  }

  
  ConnectHelper connHelper(numPins, VI_TO_DUT, VI_MODE_REMOTE);
  connHelper.setProperties(prConnectPath, prConnectSetup, prHSConnectMode);
  Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
  Core::Register &reg(hwc.getRegister());

  utl_IPinMLIter piter;
  for (piter = pins.Begin(); !piter.End(); ++piter) {
    const int instance(piter->GetInstance());
    const Core::ResourceItem &rsrcItem(piter->GetTesterBusResourceItem());
    //-----------------------------------------------------
    // Logic similar to VI.Force(Pins, ForceType, ForceValue, ForceRange, ClampMaxValue, ClampMinValue);
    //-----------------------------------------------------
    if(val.ForceType == VI_FORCE_V) {
      double settlingTime(0);
      const double stackMultiplier(channelGangMgrInst.getStackMultiplier(rsrcItem));
      prForceVSetup->setForceVWithIClamps(*piter, val.ForceValue, val.ForceRange, val.ClampMin, val.ClampMax, stackMultiplier, settlingTime, reg);
      if (settlingTime != 0) {
        delayMgr->QueueSystemDelay(settlingTime); // s
      }
    }
    else { // VI_FORCE_I
      prForceISetup->setForceIWithVClamps(*piter, val.ForceValue, val.ForceRange, val.ClampMin, val.ClampMax, false, reg);
    }

    //-----------------------------------------------------
    // Logic similar to VI.Measure*Average(Pins, M1DResults, SimulatedValueM) 
    // - just the setup part
    //-----------------------------------------------------

    // Set the measure range.
    if (val.MeasType == VI_MEASURE_V) {
      prMeasureVRange->SetCache(instance, getActualRange(val.MeasRange, channelGangMgrInst.getStackMultiplier(piter->GetTesterBusResourceItem()), rangesMV));
    }
    else {
      setMeasureIRange(*piter, val.MeasRange); // FVMI, FIMI
    }

    //-----------------------------------------------------
    // Logic similar to  VI.Connect(Pins, VI_TO_DUT, VI_MODE_REMOTE);
    //-----------------------------------------------------
    if(doConnect)
      connHelper.prepare(*piter);

    // set here to reduce the piter loop
    prMeasureSamples->SetCache(instance, val.Samples);
  }

  if(doConnect)
    connHelper.write(); //write register based on what prepare get

  //-----------------------------------------------------
  // Clear the measurements
  //-----------------------------------------------------
  {
#ifdef GET_REGION_TIMES
    CFM_RegionTimer rt("PRMeasClear->Write(pins, value)");
#endif
    int value(0);
    prMeasureClear->Write(pins, value);
  }

  //-----------------------------------------------------
  // Make certain hot switching will not occur; 
  // e.g. in a scenario where the connect was performed prior to the CFM call
  // but its settling time has not yet expired before we start forcing (GATE_ON)
  //-----------------------------------------------------
  {
#ifdef GET_REGION_TIMES
    CFM_RegionTimer rt("DelayManager->WaitForSystem()");
#endif
    delayMgr->WaitForSystem();
  }

  //-----------------------------------------------------
  // Logic similar to VI.Gate(Pins, VI_GATE_ON);
  //-----------------------------------------------------
  writeGateState(pins, VI_GATE_ON);

  //-----------------------------------------------------
  // Wait the user requested amount of time
  //-----------------------------------------------------
  {
#ifdef GET_REGION_TIMES
    CFM_RegionTimer rt("MicroSecDelay::wait(st.SettlingTime*1e6)");
#endif
    LTXC::Cosmos::MicroSecDelay::wait(val.SettlingTime*1e6);
  }

  //-----------------------------------------------------
  // Logic similar to VI.Measure*Average(Pins, M1DResults, SimulatedValueM) 
  // - just Start measure part. 
  //-----------------------------------------------------
  startAtomicMeasure(pins, val.MeasType);
  prMeasureSetup->enableSwAveraging(true);
}

void FPVI_PR_CFM::setProperties(FPVI_PR_FORCEV_SETUP *lprForceVSetup,
                                FPVI_PR_FORCEI_SETUP *lprForceISetup,
                                FPVI_PR_FORCE_TYPE *lprForceType,
                                FPVI_PR_UNSIGNED_MUX_PM1D *lprMeasureSamples,
                                FPVI_PR_FLOAT_MUX_PM1D *lprMeasureDelay,
                                FPVI_PR_FLOAT_MUX_PM1D *lprForceV,
                                FPVI_PR_FLOAT_MUX_PM1D *lprForceI,
                                FPVI_PR_FLOAT_MUX_PM1D *lprForceVRange,
                                FPVI_PR_FLOAT_MUX_PM1D *lprForceIRange,
                                FPVI_PR_CLAMP_MAX *lprClampVMax,
                                FPVI_PR_CLAMP_MIN *lprClampVMin,
                                FPVI_PR_CLAMP_MIN *lprClampIMin,
                                FPVI_PR_CLAMP_MAX *lprClampIMax,
                                FPVI_PR_FLOAT_MUX_PM1D *lprMeasureVRange,
                                FPVI_PR_FLOAT_MUX_PM1D *lprMeasureIRange,
                                FPVI_PR_CONNECT_SETUP *lprConnectSetup,
                                FPVI_PR_CONNECT_PATH *lprConnectPath,
                                FPVI_PR_CONNECT_MODE *lprHSConnectMode,
                                FPVI_PR_GATE_STATE *lprGateState,
                                FPVI_PR_MEASURE_SETUP *lprMeasureSetup,
                                FPVI_PR_MEASURE_CLEAR *lprMeasureClear,
                                FPVI_PR_MEASURE_TYPE *lprMeasureType,
                                FPVI_PR_MEASURE_MODE *lprMeasureMode,
                                FPVI_PR_MEASURE_FILTER_TYPE *lprMeasureFilterType,
                                UTL_PROPERTY_FLOAT_MUX_PM1D *lprChannelForceV,
                                FPVI_PR_RIPPLE_CONNECT_PATH *lprRippleConnectPath,
                                FPVI_PR_CONFIG_MODE *lprConfigMode)

{
  prForceVSetup = lprForceVSetup;
  prForceISetup = lprForceISetup;
  prForceType = lprForceType;
  prMeasureSamples = lprMeasureSamples;
  prMeasureDelay = lprMeasureDelay;
  prForceV = lprForceV;
  prForceI = lprForceI;
  prForceVRange = lprForceVRange;
  prForceIRange = lprForceIRange;
  prClampVMax = lprClampVMax;
  prClampVMin = lprClampVMin;
  prClampIMin = lprClampIMin;
  prClampIMax = lprClampIMax;
  prMeasureVRange = lprMeasureVRange;
  prMeasureIRange = lprMeasureIRange;
  prConnectSetup = lprConnectSetup;
  prConnectPath = lprConnectPath;
  prHSConnectMode = lprHSConnectMode;
  prGateState = lprGateState;
  prMeasureSetup = lprMeasureSetup;
  prMeasureClear = lprMeasureClear;
  prMeasureType = lprMeasureType;
  prMeasureMode = lprMeasureMode;
  prMeasureFilterType = lprMeasureFilterType;
  prChannelForceV = lprChannelForceV;
  prRippleConnectPath = lprRippleConnectPath;
  prConfigMode = lprConfigMode;

  criteriaGate.AddInt(CRITERIA_ID_GATE_GATE_STATE, UTL_CRITERION_SCALAR, prGateState);
  criteriaGate.AddInt(CRITERIA_ID_GATE_GATE_STATE_CACHE, UTL_CRITERION_SCALAR, prGateState);
  criteriaGate.AddInt(CRITERIA_ID_GATE_FORCE_TYPE_CACHE, UTL_CRITERION_SCALAR, lprForceType);
  criteriaGate.AddInt(CRITERIA_ID_RIPPLE_CONNECT_PATH_CACHE, UTL_CRITERION_SCALAR, lprRippleConnectPath);
}

void FPVI_PR_CFM::writeGateState(const utl_IPinML& pins, const VI_GATE_STATE gateState)
{
  double settlingTime = 0.0;
  UTL_SERIALIZER serializer(pins, criteriaGate);
  UTL_SERIALIZER_PHX_ITER itr(serializer);
  VIGateStateM1D gateStateM1D(pins.GetNumPins(), gateState);
          
  serializer.SetInt(CRITERIA_ID_GATE_GATE_STATE, gateStateM1D);

  for (itr.Begin(); !itr.End(); ++itr) {
    prGateState->setGateState(itr, settlingTime);
  }

  if (settlingTime != 0) {
    delayMgr->QueueSystemDelay(settlingTime);
  }
}

void FPVI_PR_CFM::setMeasureIRange(const utl_PinSRec& pinSRec, const double range)
{
  const int instance(pinSRec.GetInstance());
  const Core::ResourceItem &rsrcItem(pinSRec.GetTesterBusResourceItem());
  double iRangeGanged = getActualRange(range, channelGangMgrInst.getGangMultiplier(rsrcItem), rangesMI);

  if(prForceType->GetCache(instance) == VI_FORCE_V && !prMeasureIRange->IsRedundant(instance, iRangeGanged)) {
    double clampIMin(prClampIMin->GetCache(instance));
    double clampIMax(prClampIMax->GetCache(instance));
    prForceVSetup->trimClampsToRange(clampIMax, clampIMin, iRangeGanged);

    prForceVSetup->clampISetup(rsrcItem, clampIMax, clampIMin, prChannelForceV->GetCache(instance), iRangeGanged, prConfigMode->GetCache(instance), Core::HWContext::getCurrentThreadHWContext().getRegister());

    prMeasureIRange->SetCache(instance, iRangeGanged);
    prForceIRange->SetCache(instance, iRangeGanged);
  }
}

ConnectHelper::ConnectHelper(const int numPins, VI_CONNECT_PATH path, VI_CONNECT_MODE mode)
  : numPins(numPins), path(path), mode(mode), numMuxPath(NUM_RESOURCES_PER_CHANNEL_FPVI), prConnectSetup(nullptr), prConnectPath(nullptr), prHSConnectMode(nullptr)
{
  instanceModes.reserve(numPins); // reserve a large enough space to avoid realloc
  prMtxState = getPrMtxState();
}

void ConnectHelper::setProperties(FPVI_PR_CONNECT_PATH *lprConnectPath,
                                  FPVI_PR_CONNECT_SETUP *lprConnectSetup,
                                  FPVI_PR_CONNECT_MODE *lprHSConnectMode)
{
  prConnectPath = lprConnectPath;
  prConnectSetup = lprConnectSetup;
  prHSConnectMode = lprHSConnectMode;
}

void ConnectHelper::prepare(const utl_PinSRec& pinSRec)
{
  if (path == VI_TO_DUT) {
    const Core::ResourceItem &rItm(pinSRec.GetTesterBusResourceItem());
    const int insRelId(rItm.getInstrRelativeId());
    const int mtxHwId(FPVI_MatrixDefines::calcMatrixId(insRelId) + rItm.getInstrInfo().getBaseRsrc());
   
    // push {master, slaves} entry
    const int mtxMasterRid(FPVI_MatrixDefines::calcChanId(insRelId) + 
                           FPVI_MatrixDefines::MatrixBaseOffs + rItm.getInstrInfo().getBaseRsrc());
   
    const int gangFactor = channelGangMgrInst.getMultiplier(rItm); // N resources if ganged by N
  
  
    for (int chan(1); chan < gangFactor; ++chan) {
      mtxResourcePairs.push_back(ResourcePair(mtxMasterRid, mtxMasterRid + chan));
    }
   
    const Core::ResourceItem &mtxRItem(rsrcMgr->getResourceItem(mtxHwId));
   
    if (frcRsrcs.hasIntersect(mtxRItem) && !progDutPins[rItm.getRsrcNum()]) {
      int aRelId(FPVI_MatrixDefines::calcInstrRelId(mtxHwId - mtxRItem.getInstrInfo().getBaseRsrc(), mtxRelayData.find(mtxRItem).data())); // calculate InsRelId from mtxHwId
      const Core::ResourceItem &aRItem(rsrcMgr->getResourceItem(aRelId + mtxRItem.getInstrInfo().getBaseRsrc())); // get proper rsrcItem from instance
      const utl_PinSRec &assignedPsRec(utl_PinSRec::Lookup(aRItem));
   
      std::ostringstream detail;
      detail << "Pin," << assignedPsRec.GetPinName() << ", Site," << assignedPsRec.GetSite();
      {
        const char *rsrcName(UTL_RESOURCE_MANAGER::instance()->GetResourceName(assignedPsRec.GetResource()));
        if (rsrcName != 0) detail << ", Resource," << rsrcName;
      }
   
      UTL_ReportError(UTL_ERR_INVALID_SETUP, "At most one SMTX connection is allowed, multiple SMTX connections are detected.", 
                      pinSRec, StringS(detail.str().c_str()), __FILE__, __LINE__);
      return;
    }
   
    progDutPins += rItm.getRsrcNum();
   
    // VI resources handling
    const int instance = pinSRec.GetInstance();
   
    if (!prHSConnectMode->IsRedundant(instance, mode) ||
        !prConnectPath->IsRedundant(instance, VI_TO_DUT) ) {
      instanceModes.push_back(InstanceMode{instance, mode});
        channelGangMgrInst.expandRsrc(remoteRsrc, rItm);
        for (int i(0); i < gangFactor; ++i) {
          remoteInstances.push_back(instance + i * numMuxPath);
        }
   
      for (int i(0); i < gangFactor; ++i) {
        const int viInstance = instance + i * numMuxPath;
        if (prConnectPath->GetCache(viInstance) == VI_DISCONNECTED) {
          channelGangMgrInst.expandRsrc(fclRsrc, rItm);
          fclInstances.push_back(viInstance);
        }
      }
    }
   
  
    // Identify lowPrimary defines to determine tracking Lo's.
    if (FPVI_MatrixDefines::isLoForce(insRelId)) {
      loPrimary += mtxRItem.getRsrcNum();
    }
    else {
      hiPrimary += mtxRItem.getRsrcNum();
    }
  
    UTL_PROPERTY_PINBASE_INDEXER const &mtxIndexer(prMtxState->GetIndexer());
    const Core::ResourceItem &snsRItem(rsrcMgr->getResourceItem(mtxHwId + FPVI_MatrixDefines::FSRsrcOffs)); // Get tracking sense resource
    frcRsrcs |= mtxRItem;
    snsRsrcs |= snsRItem;
  
    {
      tmpRsrc  = mtxRItem; // Accumulate user defined paths / datavalue.
      tmpRsrc |= snsRItem;
  
      int rlyData(FPVI_MatrixDefines::calcRlyData(insRelId));
      mtxRelayData.assign(tmpRsrc, rlyData);
  
      int reldat = rlyData << 1;
      if (FPVI_MatrixDefines::isLoForce(insRelId))
        reldat += 1;
      relayTable[mtxIndexer.GetPinInstance(pinSRec)] = reldat;
    }
  }
}

void ConnectHelper::write()
{
  double settlingTimeus = 0.0;
  Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
  Core::Register &reg(hwc.getRegister());

  // Determine if tracking LoPrimary Matrix connections are needed.
  hiPrimary -= loPrimary; // Subtract user defined loPrimary to find hiPrimary only selections.
  loPrimary.shift(-FPVI_MatrixDefines::HLRsrcOffs);

  hiPrimary -= loPrimary; // Calculate loSide tracking resources we need to add to setup.
  for (Cosmos::BitMask::iterator bIter(hiPrimary.begin()); !bIter.atEnd(); ++bIter) {
    const Core::ResourceItem &lfRtm(rsrcMgr->getResourceItem(*bIter + FPVI_MatrixDefines::HLRsrcOffs));
    const Core::ResourceItem &lsRtm(rsrcMgr->getResourceItem(*bIter + FPVI_MatrixDefines::HLRsrcOffs + FPVI_MatrixDefines::FSRsrcOffs));

    // Add lowForce / Sense to program tables.
    frcRsrcs |= lfRtm;
    snsRsrcs |= lsRtm;

    // Connect
    const Core::ResourceItem &hfRtm(rsrcMgr->getResourceItem(*bIter));
    tmpRsrc  = lfRtm; // Accumulate user defined paths / datavalue.
    tmpRsrc |= lsRtm;

    int rlyData(mtxRelayData.find(hfRtm).data());
    mtxRelayData.assign(tmpRsrc, rlyData);

    const int insRelId = lfRtm.getInstrRelativeId();
    int reldat = rlyData << 1;
    if (FPVI_MatrixDefines::isLoForce(insRelId))
      reldat += 1;

    int mtxInstance(FPVI_MatrixDefines::calcChanId(insRelId));
    mtxInstance += (lfRtm.getInstrInfo().getInstanceIndex() * FPVI_MatrixDefines::ChanSize);
    relayTable[mtxInstance] = reldat;
  }

  // handle tracking (gang/stacked) slave channels.
  for (const ResourcePair &mtxResourcePair : mtxResourcePairs) {
    const int mstRid = mtxResourcePair.master;
    const int slvRid = mtxResourcePair.slave;
    const Core::ResourceItem &slvHfRtm(rsrcMgr->getResourceItem(slvRid));
    const Core::ResourceItem &slvHsRtm(rsrcMgr->getResourceItem(slvRid + FPVI_MatrixDefines::FSRsrcOffs));
    const Core::ResourceItem &slvLfRtm(rsrcMgr->getResourceItem(slvRid + FPVI_MatrixDefines::HLRsrcOffs));
    const Core::ResourceItem &slvLsRtm(rsrcMgr->getResourceItem(slvRid + FPVI_MatrixDefines::HLRsrcOffs + FPVI_MatrixDefines::FSRsrcOffs));

    frcRsrcs |= slvHfRtm;
    frcRsrcs |= slvLfRtm;
    snsRsrcs |= slvHsRtm;
    snsRsrcs |= slvLsRtm;

    const Core::ResourceItem &mstHfRtm(rsrcMgr->getResourceItem(mstRid));
    const Core::ResourceItem &mstLfRtm(rsrcMgr->getResourceItem(mstRid + FPVI_MatrixDefines::HLRsrcOffs));

    {
      // accumulate user defined Hi paths / datavalue, slave Hi track aaster Hi
      tmpRsrc  = slvHfRtm;
      tmpRsrc |= slvHsRtm;
      int mHiData(mtxRelayData.find(mstHfRtm).data());
      mtxRelayData.assign(tmpRsrc, mHiData);

      int insRelId = slvHfRtm.getInstrRelativeId();
      int reldat = mHiData << 1;
      if (FPVI_MatrixDefines::isLoForce(insRelId))
        reldat += 1;

      int mtxInstance(FPVI_MatrixDefines::calcChanId(insRelId));
      mtxInstance += (slvHfRtm.getInstrInfo().getInstanceIndex() * FPVI_MatrixDefines::ChanSize);
      relayTable[mtxInstance] = reldat;

      // accumulate user defined Lo paths / datavalue, slave Lo track aaster Lo
      tmpRsrc  = slvLfRtm;
      tmpRsrc |= slvLsRtm;
      int mLoData(mtxRelayData.find(mstLfRtm).data());
      mtxRelayData.assign(tmpRsrc, mLoData);

      insRelId = slvLfRtm.getInstrRelativeId();
      reldat = mLoData << 1;
      if (FPVI_MatrixDefines::isLoForce(insRelId))
        reldat += 1;

      mtxInstance = FPVI_MatrixDefines::calcChanId(insRelId);
      mtxInstance += (slvLfRtm.getInstrInfo().getInstanceIndex() * FPVI_MatrixDefines::ChanSize);
      relayTable[mtxInstance] = reldat;
    }
  }

  if (!mtxRelayData.empty()) {
    // Open "other" Matrix paths prior to connecting Instrument to Matrix.
    Core::SitelessHwResource nsRsrc;
    bool needDelayTag(false);

    // Open sense first.
    if (snsRsrcs.any()) {
      for (Core::SegmentRsrcIter segItr(snsRsrcs); !segItr.atEnd(); ++segItr) {
        nsRsrc = *segItr; // Convert to a siteless resource to talk to HW.
        needDelayTag = false;
        reg.setResource(nsRsrc); // Point to force resources.

        for (MatrixRelayData::iterator valItr(mtxRelayData.findPerValue(nsRsrc)); !valItr.atEnd(); ++valItr) {
          //TODO:discuss with YT
          tmpRsrc  = valItr.getResource();
          if (tmpRsrc.any()) { // Local mode pin Sense paths to open.
            reg.setResource(tmpRsrc); 
            int openOtherRlys(~valItr.data() & 0xFF00); // OpenData = invert of program control with data = 0.
            reg.write(PHX_FPVI::SPIBUS::SMTX::RLY, openOtherRlys); // Open 'Other' sense relays.
            needDelayTag = true;
          }
        }

        if (needDelayTag) {
          reg.write(PHX_FPVI::SPIBUS::SMTX::WAIT, 1); // Trigger wait (HW will determine if needed).

          if (!nsRsrc.hasIntersect(frcRsrcs)) { // If no force pins, need to add the tag.
            Core::HwStatus::TagPtr tag(reg.getTag(0));
            tag->append(Core::HwStatus::Event(reg.getStatusItem("MtxBusyDly"), Core::HwStatus::IsClear), FPVI_SMTX_RLY_USTIMEOUT);
            hwc.usDelay() |= tag.get(); // Append HW RelayDelay tag for each SmartMatrix programmed, using a 8ms timeout.
          }
        }
      }
    }

    if (frcRsrcs.any()) {
      for (Core::SegmentRsrcIter segItr(frcRsrcs); !segItr.atEnd(); ++segItr) {
        nsRsrc = *segItr; // Convert to a siteless resource to talk to HW.
        needDelayTag = false;

        for (MatrixRelayData::iterator valItr(mtxRelayData.findPerValue(nsRsrc)); !valItr.atEnd(); ++valItr) {
          //TODO: combine two belows
          tmpRsrc  = valItr.getResource();

          bool VMeaspath = false, ActivePath = false;
          if (tmpRsrc.any()) { // VMeas pins to open Force paths.
            reg.setResource(tmpRsrc); 
            int openRlys(valItr.data() & 0xFF00); // OpenData = program control with data = 0.

            reg.write(PHX_FPVI::SPIBUS::SMTX::RLY, openRlys); // Open sense relays.
            VMeaspath = true;
            needDelayTag = true;
          }

          tmpRsrc  = valItr.getResource();

          if (tmpRsrc.any()) { // Active force pins, needing other paths open.
            reg.setResource(valItr.getResource()); // Point to all force rsrcs.
            int openOtherRlys(~valItr.data() & 0xFF00); // OpenData = invert of program control with data = 0.

            reg.write(PHX_FPVI::SPIBUS::SMTX::RLY, openOtherRlys); // Open 'Other' force relays.
            ActivePath = true;
            needDelayTag = true;
          }

          for (std::map<int,int>::iterator rlyIter = relayTable.begin(); rlyIter != relayTable.end(); ++rlyIter) {
            int mtxInstance = rlyIter->first;
            int openRlys = rlyIter->second;
            int reldat = (openRlys >> 1) & 0x3F;
            unsigned int pinState = prMtxState->GetCache(mtxInstance);

            if (VMeaspath) {
              openRlys = (reldat << 6) | reldat;
              pinState &= ~openRlys;
            }

            if (ActivePath) {
              openRlys = (reldat << 6) | reldat;
              pinState &= openRlys;
            }

            prMtxState->SetCache(mtxInstance, pinState);
          }
        }

        if (needDelayTag) {
          Core::HwStatus::TagPtr tag(reg.getTag(0));
          tag->append(Core::HwStatus::Event(reg.getStatusItem("MtxBusyDly"), Core::HwStatus::IsClear), FPVI_SMTX_RLY_USTIMEOUT);
          hwc.usDelay() |= tag.get(); // Append HW RelayDelay tag for each SmartMatrix programmed, using a 8ms timeout.
        }
      }
    }
    // Wait for SmartMatrix Relays to open before changing instrument setting.
    hwc.usDelay().wait(); // If No HW changes are needed, this is 0 time.
  }

  if (fclInstances.size() || instanceModes.size()) {

    settlingTimeus = prConnectSetup->connectRelays(fclRsrc, localRsrc, vmRsrc, remoteRsrc, fclInstances, localInstances, vmInstances, remoteInstances);
    for (const InstanceMode &instanceMode : instanceModes) {
      prHSConnectMode->SetCache(instanceMode.instance, instanceMode.mode);
      prConnectPath->SetCache(instanceMode.instance, VI_TO_DUT);
    }
  }

  if (!mtxRelayData.empty()) { // Has SmartMatrix setup.
    Core::SitelessHwResource nsRsrc;

    if (settlingTimeus != 0.0) {
      tmpRsrc  = frcRsrcs;
      tmpRsrc |= snsRsrcs;

      if (tmpRsrc.any()) {
        for (Core::SegmentRsrcIter segItr(tmpRsrc); !segItr.atEnd(); ++segItr) {
          nsRsrc = *segItr; // Convert to a siteless resource to talk to HW.
          reg.setResource(nsRsrc.getFirstResourceItem()); // Point to each SmartMatrix FPGA that will be written.

          reg.write(PHX_FPVI::SPIBUS::SMTX::WAIT, ((int)settlingTimeus)); // Post delay into SmartMatrix fifo.
        }
      }
    }

    // Assure force path connection is complete prior to closing sense path.
    tmpRsrc  = frcRsrcs;
    if (tmpRsrc.any()) {
      for (Core::SegmentRsrcIter segItr(tmpRsrc); !segItr.atEnd(); ++segItr) {
        nsRsrc = *segItr; // Convert to a siteless resource to talk to HW.
        for (MatrixRelayData::iterator valItr(mtxRelayData.findPerValue(nsRsrc)); !valItr.atEnd(); ++valItr) {
          reg.setResource(valItr.getResource()); // Point to force side.
          reg.write(PHX_FPVI::SPIBUS::SMTX::RLY, valItr.data()); // Close the path.

          // ******
          for (std::map<int,int>::iterator rlyIter = relayTable.begin(); rlyIter != relayTable.end(); ++rlyIter) {
            int mtxInstance  = rlyIter->first;
            int closeRlys = rlyIter->second;
            int reldat = (closeRlys >>1) & 0x3f;
            unsigned int pinState = prMtxState->GetCache (mtxInstance);
            closeRlys = (reldat << 6) + reldat;
            pinState |= closeRlys;

            prMtxState->SetCache(mtxInstance,pinState);
          }
        }

        reg.write(PHX_FPVI::SPIBUS::SMTX::WAIT, 1); // Post a fifo wait for force connection settling.
      }
    }
    if (snsRsrcs.any()) {
      for (Core::SegmentRsrcIter segItr(snsRsrcs); !segItr.atEnd(); ++segItr) {
        nsRsrc  = *segItr; // Convert to a siteless resource to talk to HW.
        tmpRsrc  = nsRsrc; // Subtract disconnect sense resources.

        if (tmpRsrc.empty()) {
          reg.setResource(nsRsrc); // Assure segment is referenced for tag.
        }
        else { // only program active sense resources.
          for (MatrixRelayData::iterator valItr(mtxRelayData.findPerValue(tmpRsrc)); !valItr.atEnd(); ++valItr) {
            reg.setResource(valItr.getResource()); // Point to sense side.

            reg.write(PHX_FPVI::SPIBUS::SMTX::RLY, valItr.data()); // Close the path.
          }
        }

        // Post a relayWait condition into the HWContext.  This is linked to the UTL_DELAY_MANAGER.
        Core::HwStatus::TagPtr tag(reg.getTag(0));
        tag->append(Core::HwStatus::Event(reg.getStatusItem("MtxBusyDly"), Core::HwStatus::IsClear), FPVI_SMTX_RLY_USTIMEOUT);
        hwc.usDelay() |= tag.get(); // Append HW RelayDelay tag for each SmartMatrix programmed, using a 8ms timeout.
      } // the UTL_DelayManager is linked to the HWContext.usDelay();
    }
    settlingTimeus = 0.0; // Matrix/relay fifo handles the delay.
  }

  if (settlingTimeus != 0.0)
    delayMgr->QueueSystemDelay(settlingTimeus * 1.0e-6);
}

void FPVI_PR_CFM::startAtomicMeasure(const utl_IPinML& pins, VI_MEASURE_TYPE measType)
{
  // retrive from StartAtomicMeasure of prMeasureSetup, only does CPU trigger
  utl_IPinMLIter pIter(pins.Begin());
  Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
  Core::Register &reg(hwc.getRegister());

  Core::ResourceMemory<unsigned> gateoff;
  Core::ResourceMemory<unsigned> mmode;
  Core::ResourceMemory<unsigned> mdelay;
  Core::ResourceMemory<unsigned> measGate;
  Core::ResourceMemory<unsigned> samplesMem;
  Core::ResourceMemory<unsigned> arm;

  for (; !pIter.atEnd(); ++pIter){
    const int instance(pIter->GetInstance());
    const Core::ResourceItem& rsrcItem(pIter->GetTesterBusResourceItem());
    Core::Resource rsrc;

    const unsigned samples = prMeasureSamples->GetCache(instance);
    const double measDelay = prMeasureDelay->GetCache(instance);
    unsigned multiplier(1);
    unsigned int mModeRegVal{0x0};
    const VI_FILTER_TYPE measFilter{prMeasureFilterType->GetCache(instance)};

    // Update the measure range:
    if (measType == VI_MEASURE_I){
      multiplier = channelGangMgrInst.getGangMultiplier(rsrcItem);
      if (multiplier > 1)
        channelGangMgrInst.expandRsrc(rsrc, rsrcItem, measType);
      else
        rsrc |= rsrcItem;

      mModeRegVal |= (measFilter == VI_FILTER_LOW_PASS) ? CH_MMODE_FILTER_DIR_WE : CH_MMODE_FILTER_DIR_WE|CH_MMODE_FILTER_DIR;

      gateoff.assign(rsrc, CH_GATE_OFF_MEAS_TYPE_SEL_WE | (CH_GATE_OFF_MEAS_TYPE_SEL & (CH_GATE_OFF_MEAS_TYPE_SEL_MI << CH_GATE_OFF_MEAS_TYPE_SEL_OFFSET)));
      prMeasureSetup->addMeasureTag(instance,{measType, prMeasureIRange->GetCache(instance), samples});
    }
    else {
      multiplier = channelGangMgrInst.getStackMultiplier(rsrcItem);
      if (multiplier > 1)
        channelGangMgrInst.expandRsrc(rsrc, rsrcItem, measType);
      else
        rsrc |= rsrcItem;

      const double range{prMeasureVRange->GetCache(instance)};
      mModeRegVal |= getHwRange(range / multiplier, rangesMV).uval | ((measFilter == VI_FILTER_LOW_PASS) ? CH_MMODE_FILTER_DIR_WE : CH_MMODE_FILTER_DIR_WE|CH_MMODE_FILTER_DIR);

      gateoff.assign(rsrc, CH_GATE_OFF_MEAS_TYPE_SEL_WE);
      prMeasureSetup->addMeasureTag(instance,{measType, range, samples});
    }

    samplesMem.assign(rsrc, (CH_MSMPL_VAL & (samples << CH_MSMPL_VAL_OFFSET)));
    mmode.assign(rsrc, mModeRegVal | (CH_MMODE_MEAS_MODE_WE)); //Value of 0 or 1 is CPU trigger
    if (samples > 1) {
      unsigned int delay = static_cast<unsigned>(static_cast<int>(measDelay / FPVI_SAMPLE_PERIOD_LSB));
      if (delay > 110) 
        delay -= 110;
      else 
        delay = 0;
      mdelay.assign(rsrc, delay);
    }
    arm.assign(rsrc, MSMPL_REQ_TRG | MSMPL_REQ_ARM_VAL);
    
  }
  if (!gateoff.empty())
    writeRegisterThroughSegmentIter(reg,gateoff,CH_GATE_OFF);
  if (!mmode.empty())
    writeRegisterThroughSegmentIter(reg,mmode,CH_MMODE);
  Core::HwStatus::TagPtr delayTag{reg.getTag(FPVI_SET_MEASURE_DELAY_US)}; //HW requires a wait after setting the MMode and before we arm
  hwc.usDelay() |= delayTag.get();
  if (!mdelay.empty())
    writeRegisterThroughSegmentIter(reg,mdelay,CH_MDLY);
  if (!measGate.empty())
    writeRegisterThroughSegmentIter(reg,measGate,MEAS_GATE);
  if (!samplesMem.empty())
    writeRegisterThroughSegmentIter(reg,samplesMem,CH_MSMPL);
  //Update Cache
  for (pIter = pins.Begin(); !pIter.atEnd(); ++pIter){
    const int instance(pIter->GetInstance());
    prMeasureMode->SetCache(instance, VI_MEASURE_AVERAGE);
    prMeasureType->SetCache (instance, measType);
  }
  hwc.usDelay().wait(); //wait for the remaing time in the delayTag
  if (!arm.empty())
    writeRegisterThroughSegmentIter(reg,arm,MSMPL_REQ);
}

// ChannelGangManager
Core::Resource ChannelGangMgr::createGangResourceGroup(std::string const &masterRsrcName, Cosmos::BitMask const &gangMask)
{
  std::ostringstream gangRsrcName;
  gangRsrcName << masterRsrcName << "_Multiplier";
  std::string gangRsrcNameStr(gangRsrcName.str());
  rsrcMgr->createResourceGroup(gangRsrcNameStr, gangMask);
  return Core::Resource(gangRsrcNameStr);
}

const Core::ResourceItem& ChannelGangMgr::getFirstRsrcItemOfChannel(Core::ResourceItem const &rItem) {
  int const relId(rItem.getInstrRelativeId());
  if (relId / NUM_CHANNELS_PER_BOARD_FPVI == 0) { // already the first item of channels. (VI_1_A_HF, VI_2_A_HF, ...)
    return rItem;
  }
  int const baseRsrc(rItem.getInstrInfo().getBaseRsrc());
  int const firstRsrcItemIdOfChannel(baseRsrc + (relId % NUM_CHANNELS_PER_BOARD_FPVI));
  return rsrcMgr->getResourceItem(firstRsrcItemIdOfChannel);
}

int ChannelGangMgr::getMultiplier(Core::ResourceItem const &rItem) {
  if (rsrcGangAll.empty()) return 1;
  Core::ResourceItem const &firstRItem(getFirstRsrcItemOfChannel(rItem));
  const auto rsrcGangItr(rsrcGangMap.find(firstRItem.getRsrcNum()));
  if (rsrcGangItr == rsrcGangMap.end())
    return 1;
  int num(rsrcGangItr->second.first.getNumResourceItems());
  return num ? num : 1;
}

int ChannelGangMgr::getGangMultiplier(Core::ResourceItem const &rItem) {
  if (rsrcGangAll.empty()) return 1;
  Core::ResourceItem const &firstRItem(getFirstRsrcItemOfChannel(rItem));
  const auto rsrcGangItr(rsrcGangMap.find(firstRItem.getRsrcNum()));
  if (rsrcGangItr == rsrcGangMap.end())
    return 1;

  Core::Resource const &rsrc(rsrcGangItr->second.first);
  GANG_TYPE const type(rsrcGangItr->second.second);
  if (type == GANG_TYPE::GANG) {
    int num(rsrc.getNumResourceItems());
    return num ? num : 1;
  }
  else if (type == GANG_TYPE::MIX)
    return 2;
  else
    return 1;
}

int ChannelGangMgr::getStackMultiplier(Core::ResourceItem const &rItem) {
  if (rsrcGangAll.empty()) return 1;
  Core::ResourceItem const &firstRItem(getFirstRsrcItemOfChannel(rItem));
  const auto rsrcGangItr(rsrcGangMap.find(firstRItem.getRsrcNum()));
  if (rsrcGangItr == rsrcGangMap.end())
    return 1;

  Core::Resource const &rsrc(rsrcGangItr->second.first);
  GANG_TYPE const type(rsrcGangItr->second.second);
  if (type == GANG_TYPE::STACK) {
    int num(rsrc.getNumResourceItems());
    return num ? num : 1;
  }
  else if (type == GANG_TYPE::MIX)
    return 2;
  else
    return 1;
}

void ChannelGangMgr::clear() {
  rsrcGangAll = rsrcMgr->getNullResource();
  rsrcGangMasterAll = rsrcMgr->getNullResource();
  rsrcGangMap.clear();
}

bool ChannelGangMgr::isResourceUsed(Core::Resource const &rsrcs) const {
  if (rsrcGangAll.hasIntersect(rsrcs))
    return true;
  return false;
}

const Core::ResourceItem& ChannelGangMgr::getMasterResource(Core::Resource &rsrcs) const {
  Core::Resource tmpRsrc(rsrcs);
  tmpRsrc &= rsrcGangMasterAll;
  return tmpRsrc.getFirstResourceItem();
}

void ChannelGangMgr::insertGangedResource(Core::ResourceItem const &masterRsrc, Core::Resource const &gangRsrc, GANG_TYPE gangType) {
  rsrcGangAll += gangRsrc;
  rsrcGangMasterAll += masterRsrc; // the rsrcItem here must be the master
  rsrcGangMap.insert(RsrcGangMap::value_type(masterRsrc.getRsrcNum(), std::make_pair(gangRsrc, gangType)));
}

void ChannelGangMgr::removeGangedResource(Core::ResourceItem const &masterRsrc) {
  Core::ResourceItem const &firstRItem(getFirstRsrcItemOfChannel(masterRsrc));

  int const rsrcItemId(firstRItem.getRsrcNum()); 
  const auto rsrcGangItr(rsrcGangMap.find(rsrcItemId));
  if (rsrcGangItr != rsrcGangMap.end()) {
    rsrcGangAll -= rsrcGangItr->second.first;
  }
  rsrcGangMasterAll -= firstRItem;
  rsrcGangMap.erase(rsrcItemId);
}

bool ChannelGangMgr::isAllMasterPins(utl_IPinML const &pins) const
{
  if (rsrcGangAll.empty()) return true;

  Cosmos::BitMask usedChannels;
  for (utl_IPinMLIter piter(pins.RBegin()); !piter.End(); --piter) {
    const int instance(piter->GetInstance());
    const int channelIndex(instance / NUM_RESOURCES_PER_CHANNEL_FPVI);

    if (usedChannels[channelIndex]) continue;
    usedChannels += channelIndex;

    Core::ResourceItem const &rsrcItem(piter->GetTesterBusResourceItem());
    
    if (!isMaster(rsrcItem)) return false;
  }
  return true;
}

bool ChannelGangMgr::isNotGanged(Core::Resource const &rsrc) const
{
  return rsrcGangAll.isAndEmpty(rsrc);
}

bool ChannelGangMgr::isGanged(Core::ResourceItem const &rItem) const
{
  if (rsrcGangAll.empty()) return false;

  Core::ResourceItem const &firstRItem(getFirstRsrcItemOfChannel(rItem));
  return rsrcGangAll.hasIntersect(firstRItem);
}

bool ChannelGangMgr::isMaster(Core::ResourceItem const &rItem) const
{
  if (rsrcGangAll.empty()) return true;

  Core::ResourceItem const &firstRItem(getFirstRsrcItemOfChannel(rItem));
  return isGanged(rItem) ? rsrcGangMasterAll.hasIntersect(firstRItem) : true;
}

bool ChannelGangMgr::isNotGangedAtAll() const
{
  return rsrcGangAll.empty();
}

void ChannelGangMgr::expandRsrc(Core::Resource &expandedRsrc, Core::Resource const &rsrc) {
  for (Core::RsrcItemIter rItr(rsrc); !rItr.atEnd(); ++rItr) {
    Core::ResourceItem const &rItem(rItr.getFirstResourceItem());
    expandRsrc(expandedRsrc, rItem);
  }
}

void ChannelGangMgr::expandRsrc(Core::Resource &expandedRsrc, Core::ResourceItem const &rItem) {
  if (isNotGangedAtAll()) {
    expandedRsrc += rItem;
    return;
  }
    
  Core::ResourceItem const &firstRItem(getFirstRsrcItemOfChannel(rItem));
  if (isGanged(firstRItem)) {
    const auto rsrcGangItr(rsrcGangMap.find(firstRItem.getRsrcNum()));
    if (rsrcGangItr != rsrcGangMap.end()) {
      expandedRsrc += rsrcGangItr->second.first;
    }
  }
  else {
    expandedRsrc += rItem;
  }
}

void ChannelGangMgr::expandRsrc(Core::Resource &expandedRsrc, Core::Resource const &rsrc, VI_MEASURE_TYPE const measType) {
  for (Core::RsrcItemIter rItr(rsrc); !rItr.atEnd(); ++rItr) {
    Core::ResourceItem const &rItem(rItr.getFirstResourceItem());
    Core::ResourceItem const &firstRItem(getFirstRsrcItemOfChannel(rItem));
    if (!isGanged(firstRItem)) {
      expandedRsrc += rItem;
      continue;
    }
    
    const auto rsrcGangItr(rsrcGangMap.find(firstRItem.getRsrcNum()));
    if (rsrcGangItr == rsrcGangMap.end()) continue;
    
    Core::Resource const &rsrcWithSlaves(rsrcGangItr->second.first);
    GANG_TYPE const type(rsrcGangItr->second.second);

    if (measType == VI_MEASURE_V) {
      if (type == GANG_TYPE::STACK)
        expandedRsrc += rsrcWithSlaves;
      else if (type == GANG_TYPE::MIX) {
        int i(0);
        for (Core::RsrcItemIter rsrcItr(rsrcWithSlaves); i < 2; rsrcItr+=2, ++i) {
          expandedRsrc += rsrcItr->getFirstResourceItem();
        }
      }
      else {
        expandedRsrc += rItem;
      }
    }
    else {
      if (type == GANG_TYPE::GANG)
        expandedRsrc += rsrcWithSlaves;
      else if (type == GANG_TYPE::MIX) {
        int i(0);
        for (Core::RsrcItemIter rsrcItr(rsrcWithSlaves); i < 2; ++rsrcItr, ++i) {
          expandedRsrc += rsrcItr->getFirstResourceItem();
        }
      }
      else {
        expandedRsrc += rItem;
      }
    }
  }
}

bool ChannelGangMgr::isLegalMasterChannel(const int channel, const int multiplier) {
  // channel here is 1 base
  int expMasterChannel(channel);

  if (multiplier == 2) {
    if (channel % 2 == 0)
      expMasterChannel = channel - 1;
  }
  else if (multiplier == 3) {
    if ((channel == 2) || (channel == 3))
      expMasterChannel = 1;
    else if ((channel == 6) || (channel == 7))
      expMasterChannel = 5;
    else if ((channel == 4) || (channel == 8))
      expMasterChannel = -1;
  }
  else if (multiplier == 4) {
    expMasterChannel = (channel > 4) ? 5 : 1;
  } 

  if (channel != expMasterChannel) {
    return false;
  }
  return true;
}

bool ChannelGangMgr::isSameConfig(Core::ResourceItem const &rItem, Core::ResourceItem const &pairedRItem) {
  if (isGanged(rItem) && isGanged(pairedRItem))
    return ((getGangMultiplier(rItem) == getGangMultiplier(pairedRItem)) && (getStackMultiplier(rItem) == getStackMultiplier(pairedRItem)));
  return true;
}

// LbPresentChecker
unsigned LbPresentChecker::checkLbPresent(const Core::Resource& rsrc) {
  if (Core::TesterBus::TesterItf::isSimMode()) return 0;

  unsigned checkResult(0);
  Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
  Core::Register  &reg(hwc.getRegister());
  for (Core::SegmentRsrcIter segItr(rsrc); !segItr.atEnd(); ++segItr) {
    reg.setResource(segItr->getFirstResourceItem());
    if (reg.getStatusItem("LB_PRESENT")->isClear()) {
      checkResult |= STATUS_LB_NOT_PRESENT;
    }
    if (reg.getStatusItem("LB_PRESENT_ERR")->isSet()) {
      checkResult |= STATUS_LB_PRESENT_ERR;
      for (Core::RsrcItemIter rItr(*segItr); !rItr.atEnd(); ++rItr) {
        int instance(resourceMap.findInstance(rItr->getFirstResourceItem()));
        prGateState->SetCache(instance, VI_GATE_OFF_LOZ);
        prConnectPath->SetCache(instance, VI_DISCONNECTED);
        prHSConnectMode->SetCache(instance, VI_MODE_LOCAL);
        prLSConnectMode->SetCache(instance, VI_MODE_LOCAL);
      }
    }
  }
  return checkResult;
}
