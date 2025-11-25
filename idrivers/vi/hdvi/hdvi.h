#pragma once
#ifndef VI_DMD_HDVI_DRIVER_H
#define VI_DMD_HDVI_DRIVER_H
///////////////////////////////////////////////////////
// VI driver for HDVI on Diamond
///////////////////////////////////////////////////////

#include "UTLDriver.h"

namespace {
  const double MAX_VOLTAGE(CSCHDVI::VIS_VRANGE_7V);      // +7.0 V
  const double MIN_VOLTAGE(-CSCHDVI::VIS_VRANGE_7V);     // -7.0 V
  const double MAX_VOLTAGE_PAS(CSCHDVI::PAS_VRANGE_6V);  // +6.0 V
  const double MIN_VOLTAGE_PAS(-CSCHDVI::PAS_VRANGE_6V); // -6.0 V
  const double MAX_CURRENT(CSCHDVI::VIS_IRANGE_256mA);   // +256 mA
  const double MIN_CURRENT(-CSCHDVI::VIS_IRANGE_256mA);  // -256 mA
  const double MAX_IRANGE(CSCHDVI::VIS_IRANGE_256mA);    // max current range for none ganged mode
  const double MIN_IRANGE(-CSCHDVI::VIS_IRANGE_256mA);   // mix current range for none ganged mode
  const double MAX_VRANGE(CSCHDVI::VIS_VRANGE_7V);       // +7.0 V
  const double MIN_VRANGE(-CSCHDVI::VIS_VRANGE_7V);      // -7.0 V
  const double MAX_VRANGE_PAS(CSCHDVI::PAS_VRANGE_6V);   // +6.0 V
  const double MIN_VRANGE_PAS(-CSCHDVI::PAS_VRANGE_6V);  // -6.0 V
  const double MAX_VCLAMP(CSCHDVI::VIS_VRANGE_7V);       // +7.0 V
  const double MIN_VCLAMP(-CSCHDVI::VIS_VRANGE_7V);      // -7.0 V
  const double MAX_ICLAMP(CSCHDVI::VIS_IRANGE_256mA);    // +256 mA
  const double MIN_ICLAMP(-CSCHDVI::VIS_IRANGE_256mA);   // -256 mA
  const double ICLAMP_THRESHOLD(0.032);                  // hardware cannot support iclamp below 32mA accurately
  const double DEFAULT_VCLAMP(CSCHDVI::VIS_VRANGE_7V);   // +7.0 V
  const double DEFAULT_ICLAMP(CSCHDVI::DEFAULT_USR_ICLAMP_VALUE_SRC); // 200 mA
  const double DEFAULT_VOLTAGE(0.0);
  const double DEFAULT_CURRENT(0.0);
  const double MAX_INIT(0.0);
  const double MIN_INIT(0.0);
  const double DEFAULT_VRANGE(CSCHDVI::VIS_VRANGE_7V);     // 7.0 V
  const double DEFAULT_VRANGE_PAS(CSCHDVI::PAS_VRANGE_6V); // 6.0 V
  const double DEFAULT_IRANGE(CSCHDVI::VIS_IRANGE_256mA);  // 256 mA
  const double DEFAULT_INVALID_MEASURE_VALUE(UTL_FAIL_VALUE);
  const double DEFAULT_FILTER_FREQUENCY(0.0); // TBD: need to figure out the value
  const double MEASURE_DELAY(5e-6);
  const int PER_AVG_SAMPLE_SETTLING_TIME(6); // per average sample settling time (6 usec)
  const int BASE_SETTLING_TIME(55); // base settling delay between CPU triggers per pin (55 usec)
  const unsigned int MAX_ADC_PINS(8); // max of 8 pins per ADC

  const unsigned int INVALID_CAPTURED_SAMPLE_COUNT(CSCHDVI::MAX_AVG_COUNT + 0xBAD);  // 0x8BAD (35757)
  const unsigned int MIN_MEASURE_SAMPLES_AVERAGE_COUNT(1);
  const unsigned int MAX_MEASURE_SAMPLES_AVERAGE_COUNT(CSCHDVI::MAX_AVG_COUNT); // max average sample count: 32768
  const unsigned int DEFAULT_MEASURE_SAMPLES_AVERAGE_COUNT(1);
  const unsigned int MAX_MEASURE_SAMPLES(CSCHDVI::VIS_CAPTURE_SIZE);  // max capture memory: 1024
  const unsigned int MIN_MEASURE_SAMPLES(1); // min average sample count
  const unsigned int DEFAULT_MEASURE_SAMPLES(1); // default average sample count

  const unsigned int MIN_WAVEFORM_SIZE_VIS(1);
  const unsigned int MAX_WAVEFORM_SIZE_VIS(CSCHDVI::VIS_WAVEFORM_SIZE);
  const unsigned int MIN_WAVEFORM_SIZE_PAS(1);
  const unsigned int MAX_WAVEFORM_SIZE_PAS(CSCHDVI::PAS_WAVEFORM_SIZE);
  const unsigned int MIN_WAVEFORM_LOOP_COUNT(0);
  const unsigned int MAX_WAVEFORM_LOOP_COUNT(1);
  const double       MIN_SAMPLE_RATE_PAS(CSCHDVI::PAS_MIN_FREQUENCY); // 1 Hz
  const double       MAX_SAMPLE_RATE_PAS(CSCHDVI::PAS_MAX_FREQUENCY); // 100 KHz
  const int          INVALID_SYNCREF_LINE(-1);
  const double       CLOAD_50uF(50.0e-6); // 50 uF
  const double       CLOAD_1uF(1.0e-6);   // 1 uF
  const double       CLOAD_20nF(20.0e-9); // 20 nF
  const double       DEFAULT_CLOAD(CLOAD_20nF); // for CSC::DMD::COMP_NORMAL
  const double       MIN_CLOAD(0);
  const double       MAX_CLOAD(100.0e-6); // TBD: need to get a max cload from Salland
  const VI_COMPENSATION_TYPE DEFAULT_COMP_TYPE(VI_COMP_MIN_SETTLING_TIME); // for CSC::DMD::SLEW_NORMAL
  const double       MIN_TIMEOUT(0.0);
  const double       MAX_TIMEOUT(120.0);
  const double       DEFAULT_TIMEOUT(1.0);
  const double       DEFAULT_DUTY_CYCLE_CREDIT(1.0);
  const int          MIN_STEP_DELAY(5);   // 5 micro sec
  const int          MAX_STEP_DELAY(50);  // 50 micro sec
  const double       MAX_STABLE_DELAY(100e-3);  // 100 mS.
};

// This is intentionally a non self contained header file
// in order to minimize header files dependencies.
// This is acceptable with header files non visible to the user.
class CSCInstrumentType;
class VI_HDVI_DRIVER : public UTL_DRIVER
{
private:

  friend class HDVI_GDT_Instrument;

public:
  VI_HDVI_DRIVER();

  void Initialize(UTL_DRIVER_MODE mode);
  void SetBoardIDs(UTL_BOARD_ENTRY_LIST &crate_board_info, bool &OkayToUnload);
  void ProcessEvent(UTL_DRIVER_EVENT event);

  static void ClearInstrumentPtr() 
  {
    m_instrument = 0;
  }
  static CSCInstrumentType *GetInstrumentPtr();
  static int GetHardwareType(){return hwType;}
  static utl_HWAttr &GetHdviHWAttrFilter();
  static bool CapSupport(const std::string& key, const std::string& value);

private:

  static int hwType;
  static CSCInstrumentType * m_instrument;
  static bool m_isSotCalledFirstTime;

  void initPropertyCachesForGang();
  void initDeviceSetup(int MaxResources);
};

#endif
