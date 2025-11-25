#ifndef PPMU_MP1_DRIVER_H
#define PPMU_MP1_DRIVER_H
///////////////////////////////////////////////////////
// PPMU driver for MP1 on Pheonix
///////////////////////////////////////////////////////

// This is intentionally a non self contained header file
// in order to minimize header files dependencies.
// This is acceptable with header files non visible to the user.

#include "XDB/Phoenix/derived/registers/PHX_MP1.h"
#include "UTLDriver.h"

  unsigned int const SIGNED_BIT_08(0x00000080);
  unsigned int const SIGNED_BIT_16(0x00008000);
  unsigned int const SIGNED_BIT_32(0x80000000);

  const double FULL_SCALE_VOLT(6.0);
  const double MID_VOLT(1.5);
  const double MIN_VOLT(MID_VOLT - FULL_SCALE_VOLT / 2);
  const unsigned int MIN_CURRENT_HEX(0x8000);

  const double ICLAMP_LSB(LTXC::PHX_MP1::SEG1::PAT::PMU_IC_REF_VAL_LSB * 10000.0); // ICLAMP MAX LSB = 16e-9*10000=160e-6
  const double IFORCE_LSB(LTXC::PHX_MP1::SEG1::PAT::PMU_FI_REF_VAL_LSB * 10000.0); // IFORCE MAX LSB = 0.125e-9*10000=1.25e-6

  const double ICLAMP_4uA(6e-6);                   // 6 uA
  const double ICLAMP_40uA(60e-6);                 // 60 uA
  const double ICLAMP_400uA(600e-6);               // 600 uA
  const double ICLAMP_4mA(6e-3);                   // 6 mA
  const double ICLAMP_40mA(50e-3);                 // 50 mA

  const double MAX_ICLAMP(ICLAMP_40mA);            // +50 mA
  const double MIN_ICLAMP(-ICLAMP_40mA);           // -50 mA

  const double IRANGE_4p096uA(4.096e-6);           // 4.096 uA
  const double IRANGE_40p96uA(40.96e-6);           // 40.96 uA
  const double IRANGE_409p6uA(409.6e-6);           // 409.6 uA
  const double IRANGE_4p096mA(4.096e-3);           // 4.096 mA
  const double IRANGE_40p96mA(40.96e-3);           // 40.96 mA)

  const double IMIN_4p096uA(4.096e-6*2.5/100.0);   // 102.4 nA
  const double IMIN_40p96uA(40.96e-6*2.5/100.0);   // 1.024 uA
  const double IMIN_409p6uA(409.6e-6*2.5/100.0);   // 10.24 uA
  const double IMIN_4p096mA(4.096e-3*2.5/100.0);   // 102.4 uA
  const double IMIN_40p96mA(40.96e-3*2.5/100.0);   // 1.024 mA

  const double MAX_VOLTAGE(3.5);                   // +3.5 V
  const double MIN_VOLTAGE(-1.0);                  // -1.0 V
  const double MAX_CURRENT(IRANGE_40p96mA);        // +40.8 mA
  const double MIN_CURRENT(-IRANGE_40p96mA);       // -40.8 mA

  const double MAX_VFORCE_RANGE(MAX_VOLTAGE);      // +3.5 V
  const double MIN_VFORCE_RANGE(MIN_VOLTAGE);      // -1.0 V
  const double MAX_VMEAS_RANGE(MAX_VOLTAGE);       // +3.5 V
  const double MIN_VMEAS_RANGE(MIN_VOLTAGE);       // -1.0 V
  const double MAX_IRANGE(MAX_CURRENT);            // +40.8 mA
  const double MIN_IRANGE(MIN_CURRENT);            // -40.8 mA
  const double MAX_VCLAMP(3.65);                   // +3.65 V
  const double MIN_VCLAMP(-1.5);                   // -1.5 V
  const double DEFAULT_MAX_VCLAMP(MAX_VCLAMP);     // +3.65 V
  const double DEFAULT_MIN_VCLAMP(MIN_VCLAMP);     // -1.5 V
  const double DEFAULT_ICLAMP(MAX_ICLAMP);         // +50 mA
  const double DEFAULT_VOLTAGE(0.0);               // 0 V
  const double DEFAULT_CURRENT(IMIN_4p096uA);      // 102.4 nA
  const double DEFAULT_VFORCE_RANGE(MAX_VOLTAGE);  // +3.5 V
  const double DEFAULT_VMEAS_RANGE(MAX_VOLTAGE);   // +3.5 V
  const double DEFAULT_IRANGE(IRANGE_40p96mA);     // 40 mA
  const double MAX_INIT(0.0);
  const double MIN_INIT(0.0);

  const unsigned int MIN_MEASURE_SAMPLES_AVERAGE_COUNT(1);
  const unsigned int MAX_MEASURE_SAMPLES_AVERAGE_COUNT(1);
  const unsigned int DEFAULT_MEASURE_SAMPLES_AVERAGE_COUNT(1);
  const unsigned int MAX_MEASURE_SAMPLES(1024);
  const unsigned int MIN_MEASURE_SAMPLES(1);  // min average sample count
  const unsigned int DEFAULT_MEASURE_SAMPLES(MIN_MEASURE_SAMPLES);
  const unsigned int MAX_ADC_PINS(12); // max of 12 channels per ADC (or PE and 7 PE's per board)
  const double DEFAULT_INVALID_MEASURE_VALUE(UTL::UTL_FAIL_VALUE);
  const double DEFAULT_FILTER_FREQUENCY(0.0); // TBD: need to figure out the value
  const double MEASURE_DELAY(0.0); // not supported

  const int    INVALID_SYNCREF_LINE(-1);

  const double MIN_TIMEOUT(0.0);
  const double MAX_TIMEOUT(120.0);
  const double DEFAULT_TIMEOUT(1.0);
  const double DEFAULT_DUTY_CYCLE_CREDIT(1.0);
  const useconds_t   MIN_STEP_DELAY(5);    // 5 micro sec
  const useconds_t   MAX_STEP_DELAY(5000); // 5 mili sec

  //const char * PMU_ADC_ADC_READ_I_LSB = "I-LSB: 150e-12";
  const double PMU_ADC_ADC_READ_I_LSB = 170e-12;

class CSCInstrumentType;
class MP1PPMU_DRIVER : public UTL_DRIVER
{
public:
  MP1PPMU_DRIVER();

  void Initialize(UTL_DRIVER_MODE driver_mode );
  void SetBoardIDs(UTL_BOARD_ENTRY_LIST &crate_board_info, bool &OkayToUnload);
  void ProcessEvent(UTL_DRIVER_EVENT event);

  static CSCInstrumentType *GetInstrumentPtr();
  static int GetHardwareType() { return hwType; }

private:
  friend class MP1PPMU_GDT_Instrument;
  static int hwType;
  static CSCInstrumentType * m_instrument;

};
#endif
