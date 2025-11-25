#include "UnisonVars.h"

  const double IRANGE_2uA(2.0e-6);           //  2 uA
  const double IRANGE_20uA(20.0e-6);         // 20 uA
  const double IRANGE_200uA(200.0e-6);        // 200 uA
  const double IRANGE_2mA(2.0e-3);           //  2 mA
  const double IRANGE_50mA(50.0e-3);         //  50 mA

  const double ICLAMP_2uA (30e-6);
  const double ICLAMP_20uA (300e-6);
  const double ICLAMP_200uA (3e-3);
  const double ICLAMP_2mA (15e-3);
  const double ICLAMP_50mA (75e-3);

  const double MAX_VOLTAGE(5.7);
  const double MIN_VOLTAGE(-1.0);
  const double MAX_VFORCE(5.7);
  const double MIN_VFORCE(-1.0);
  const double MAX_VFORCE_RANGE(5.8);
  const double MIN_VFORCE_RANGE(-1.4);
  const double MAX_VMEAS_RANGE(5.7);
  const double MIN_VMEAS_RANGE(-1.5);
  const double MAX_MI_RANGE(IRANGE_50mA);            // +50 mA
  const double MIN_MI_RANGE(-IRANGE_50mA);            // -50 mA
  const double MAX_FI_RANGE(IRANGE_50mA);            // +50 mA
  const double MIN_FI_RANGE(-IRANGE_50mA);            // -50 mA
  const double MAX_VCLAMP_POS(5.8);
  const double MIN_VCLAMP_POS(0.0);
  const double MAX_VCLAMP_NEG(4.0);
  const double MIN_VCLAMP_NEG(-1.6);
  const double MAX_ICLAMP(ICLAMP_50mA);           // +/-75 mA
  const double MAX_ICLAMP_RLOAD(15e-3);           // +/- 15 mA current clamp in term mode
  const double DEFAULT_VCLAMP_POS(MAX_VCLAMP_POS); // +5.75 V
  const double DEFAULT_VCLAMP_NEG(MIN_VCLAMP_NEG); // -1.6 V
  const double DEFAULT_ICLAMP(MAX_ICLAMP);         // +75 mA
  const double DEFAULT_VOLTAGE(0.0);               // 0 V
  const double DEFAULT_CURRENT(0.0);               // 0 mA
  const double DEFAULT_VFORCE_RANGE(MAX_VFORCE_RANGE);
  const double DEFAULT_VMEAS_RANGE(MAX_VMEAS_RANGE);
  const double MAX_INIT(0.0);
  const double MIN_INIT(0.0);

  const unsigned int MAX_MEASURE_SAMPLES(1024);
  const unsigned int MIN_MEASURE_SAMPLES(1);  // min average sample count
  const unsigned int DEFAULT_MEASURE_SAMPLES(1);
  const double DEFAULT_INVALID_MEASURE_VALUE(UTL::UTL_FAIL_VALUE);
  const double DEFAULT_FILTER_FREQUENCY(0.0); //not supported
  const double MEASURE_DELAY(0.015); // delay between raw samples, not supported
  const double MEASURE_DELAY_MIN(0.0); // not supported

  const int    INVALID_SYNCREF_LINE(-1);

  const double MIN_TIMEOUT(0.0);
  const double MAX_TIMEOUT(120.0);
  const double DEFAULT_TIMEOUT(1.0);
  const unsigned int MAX_ADC_PINS(8); // max of 8 channels per ADC

  const double DEFAULT_DUTY_CYCLE_CREDIT(1.0);
  const useconds_t   MIN_STEP_DELAY(5);    // 5 micro sec
  const useconds_t   MAX_STEP_DELAY(5000); // 5 mili sec

  const double Data_Tolerence = 1.0e-9;           // tolerence when compare float point value

  inline double getIClampFromIRange(double iRange)
  {
    double iClamp(0.0);
    if (iRange <= IRANGE_2uA)
      iClamp = ICLAMP_2uA;
    else if (iRange <= IRANGE_20uA)
      iClamp = ICLAMP_20uA;
    else if (iRange <= IRANGE_200uA)
      iClamp = ICLAMP_200uA;
    else if (iRange <= IRANGE_2mA)
      iClamp = ICLAMP_2mA;
    else if (iRange <= IRANGE_50mA)
      iClamp = ICLAMP_50mA; 
    return iClamp;
  }

