#ifndef HSI2x_PPMU_H
#define HSI2x_PPMU_H
///////////////////////////////////////////////////////
// PPMU driver for MP1 on Pheonix
///////////////////////////////////////////////////////

// This is intentionally a non self contained header file
// in order to minimize header files dependencies.
// This is acceptable with header files non visible to the user.

#include "XDB/Phoenix/derived/registers/PHX_HSI2x.h"
#include "UTLDriver.h"
#include <math.h>

  const double ICLAMP_4uA(6e-6);                   // 6 uA
  const double ICLAMP_40uA(60e-6);                 // 60 uA
  const double ICLAMP_400uA(600e-6);               // 600 uA
  const double ICLAMP_4mA(6e-3);                   // 6 mA
  const double ICLAMP_25mA(31.25e-3);              // 31.25 mA

  const double MAX_ICLAMP(ICLAMP_25mA);            // +31.25 mA (25% more than the 25 mA irange)
  const double MIN_ICLAMP(-ICLAMP_25mA);           // -31.25 mA (25% more than the 25 mA irange)

  const double IRANGE_4p096uA(4.096e-6);           // 4.096 uA
  const double IRANGE_40p96uA(40.96e-6);           // 40.96 uA
  const double IRANGE_409p6uA(409.6e-6);           // 409.6 uA
  const double IRANGE_4p096mA(4.096e-3);           // 4.096 mA
  const double IRANGE_25mA(25e-3);                 // 25 mA)

  const double IMIN_4p096uA(4.096e-6*2.5/100.0);   // 102.4 nA
  const double IMIN_40p96uA(40.96e-6*2.5/100.0);   // 1.024 uA
  const double IMIN_409p6uA(409.6e-6*2.5/100.0);   // 10.24 uA
  const double IMIN_4p096mA(4.096e-3*2.5/100.0);   // 102.4 uA
  const double IMIN_25mA(40.96e-3*2.5/100.0);      // 1.024 mA (still use 40 mA range)

  const double MAX_VOLTAGE(3.5);                   // +3.5 V
  const double MIN_VOLTAGE(-1.0);                  // -1.0 V
  const double MAX_CURRENT(IRANGE_25mA);           // +25 mA
  const double MIN_CURRENT(-IRANGE_25mA);          // -25 mA

  const double MAX_VFORCE_RANGE(MAX_VOLTAGE);      // +3.5 V
  const double MIN_VFORCE_RANGE(MIN_VOLTAGE);      // -1.0 V
  const double MAX_VMEAS_RANGE(MAX_VOLTAGE);       // +3.5 V
  const double MIN_VMEAS_RANGE(MIN_VOLTAGE);       // -1.0 V
  const double MAX_IRANGE(MAX_CURRENT);            // +25.0 mA
  const double MIN_IRANGE(MIN_CURRENT);            // -25.0 mA
  const double MAX_VCLAMP(3.65);                   // +3.65 V
  const double MIN_VCLAMP(-1.5);                   // -1.5 V
  const double DEFAULT_MAX_VCLAMP(MAX_VCLAMP);     // +3.65 V
  const double DEFAULT_MIN_VCLAMP(MIN_VCLAMP);     // -1.5 V
  const double DEFAULT_ICLAMP(ICLAMP_25mA);        // +31.25 mA
  const double DEFAULT_VOLTAGE(0.0);               // 0 V
  const double DEFAULT_CURRENT(IMIN_4p096mA);      // 102.4 uA
  const double DEFAULT_VFORCE_RANGE(MAX_VOLTAGE);  // +3.5 V
  const double DEFAULT_VMEAS_RANGE(MAX_VOLTAGE);   // +3.5 V
  const double DEFAULT_IRANGE(IRANGE_4p096mA);     // 4.096 mA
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

  // the lsb of the smallest current range
  const double ADC_ACCUM_ADC_READ_I_LSB(LTXC::PHX_HSI2x::SEG1::HS2::ADC_ACCUM_ADC_READ_LSB_arr[1]);

  // use the highest range LSB
  const double ICLAMP_LSB(LTXC::PHX_HSI2x::SEG1::HS2::PMU_IC_REF_VAL_LSB_arr[4]);

  inline double getILsbWeight(double lsbVal, double iRange)
  {
    double lsb(lsbVal);
    if (iRange <= IRANGE_4p096uA)
      lsb *= 1.0;
    else if (iRange <= IRANGE_40p96uA)
      lsb *= 10.0;
    else if (iRange <= IRANGE_409p6uA)
      lsb *= 100.0;
    else if (iRange <= IRANGE_4p096mA)
      lsb *= 1000.0;
    else if (iRange <= IRANGE_25mA)
      lsb *= 10000.0;

    return lsb;
  }

  inline unsigned int getIForceRangeSel(double iRange)
  {
    unsigned int iRangeSel(0);
    if (iRange <= IRANGE_4p096uA)
      iRangeSel = 0;
    else if (iRange <= IRANGE_40p96uA)
      iRangeSel = 1;
    else if (iRange <= IRANGE_409p6uA)
      iRangeSel = 2;
    else if (iRange <= IRANGE_4p096mA)
      iRangeSel = 3;
    else if (iRange <= IRANGE_25mA)
      iRangeSel = 4;
    return iRangeSel;
  }

  inline double getIForceRange(unsigned int iRangeSel)
  {
    double iRange(IRANGE_4p096uA);
    if (iRangeSel == 0)
      iRange = IRANGE_4p096uA;
    else if (iRangeSel == 1)
      iRange = IRANGE_40p96uA;
    else if (iRangeSel == 2)
      iRange = IRANGE_409p6uA;
    else if (iRangeSel == 3)
      iRange = IRANGE_4p096mA;
    else if (iRangeSel == 4)
      iRange = IRANGE_25mA;
    return iRange;
  }

  inline unsigned int getIMeasRangeSel(double iRange)
  {
    unsigned int iRangeSel(0);
    if (iRange <= IRANGE_4p096uA)
      iRangeSel = 1;
    else if (iRange <= IRANGE_40p96uA)
      iRangeSel = 2;
    else if (iRange <= IRANGE_409p6uA)
      iRangeSel = 4;
    else if (iRange <= IRANGE_4p096mA)
      iRangeSel = 8;
    else if (iRange <= IRANGE_25mA)
      iRangeSel = 16; 
    return iRangeSel;
  }

  inline double getIMeasRange(unsigned int iRangeSel)
  {
    double iRange(IRANGE_4p096uA);
    if (iRangeSel == 1)
      iRange = IRANGE_4p096uA;
    else if (iRangeSel == 2)
      iRange = IRANGE_40p96uA;
    else if (iRangeSel == 4)
      iRange = IRANGE_409p6uA;
    else if (iRangeSel == 8)
      iRange = IRANGE_4p096mA;
    else if (iRangeSel == 16)
      iRange = IRANGE_25mA;
    return iRange;
  }

  inline unsigned int convertFromIC(double val, double lsb, int usedBits)
  {
    unsigned int hwVal(round(fabs(val)/lsb));
    return (hwVal & usedBits);
  }

  inline unsigned int convertDouble2Int(double val, double lsb, unsigned int usedBits)
  {
    unsigned int hwVal(round(fabs(val)/lsb));
    if (val < 0)
      hwVal = ~hwVal + 1;
    hwVal &= usedBits;

    return hwVal;
  }

  inline double convertSignInt2Double(int hwVal, double lsb, unsigned int usedBits)
  {
    unsigned int const signedBit((~usedBits >> 1) & usedBits);
    bool neg(false);
    if (hwVal & signedBit) {
      hwVal = ~hwVal + 1;
      neg = true;
    }
    double fVal((hwVal & usedBits) * lsb);
    if (neg)
      fVal = -fVal;
    return fVal;
  }

class CSCInstrumentType;
class HSI2xPPMU_DRIVER : public UTL_DRIVER
{
public:
  HSI2xPPMU_DRIVER();

  void Initialize(UTL_DRIVER_MODE driver_mode );
  void SetBoardIDs(UTL_BOARD_ENTRY_LIST &crate_board_info, bool &OkayToUnload);
  void ProcessEvent(UTL_DRIVER_EVENT event);

  static CSCInstrumentType *GetInstrumentPtr();
  static int GetHardwareType() { return _txHWType; }

private:
  friend class MP1PPMU_GDT_Instrument;
  static int _txHWType;
  static int _rxHWType;

};
#endif
