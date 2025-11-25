//*******************************************************************
//
// Revision Information:
//
//*******************************************************************
//
//	$Workfile: CSCVISPerSignalInterface.h $
//
//-------------------------------------------------------------------
//
// Copyright (C) 2004 Credence Systems Corporation
//
// Version: 1.0
// 
// Date: June 8, 2004
//
// Author: Regine Tai
//
//-------------------------------------------------------------------
#ifndef INCLUDE_RTOM_CSCVISPERSIGNALINTERFACE_H_HEADER_INCLUDED_BF3EFA5C
#define INCLUDE_RTOM_CSCVISPERSIGNALINTERFACE_H_HEADER_INCLUDED_BF3EFA5C

#include "CscDmdApi.h"
#include <vector>



/**
 CSCVISPerSignalInterface is the abstract class with which the user can 
 access the VIS information represented in the test program.
 This class documents the contract between the user and the system for
 VIS access.
*/ 
//##ModelId=40BCFA570029
class CSCVISPerSignalInterface
{
 public:
#ifndef DOXYGEN_SHOULD_SKIP_THIS
  virtual ~CSCVISPerSignalInterface() {}
#endif
   /**
      Writes to the hardware the specified VIS force output DAC voltage value for the 
      specified signal or signal group.
      \n
      \n Note: The force voltage takes effect when the Voltage and Clamp gates are on. 
      Program the V Force DAC value first by using setVoltage and then turn the VI gates 
      on by calling gateOn(). 
      \par Synopsis cscTester->VIS()->Signal()->setVoltage(const double voltage, const double range)
      \param[in] voltage The force voltage value to set
      \arg UNIT volt
      \arg CONDITION - must be within the specified range
      \param[in] range Force voltage range.
      \arg CONDITION VIS16_VFORCE_2V (2.0)
      \arg MIN -2.0V
      \arg MAX 2.0V
      \arg RESOLUTION 61uV
      \arg CONDITION VIS16_VFORCE_6V (6.0)
      \arg MIN -6.0V
      \arg MAX 6.0V
      \arg RESOLUTION 183uV for 6V range
      \arg CONDITION VIS16_VFORCE_20V (20.0)
      \arg MIN -20.0V
      \arg MAX 20.0V
      \arg RESOLUTION 610uV for 20V range
      \arg CONDITION VIS16_VFORCE_60V (60.0)
      \arg MIN -60.0V
      \arg MAX 60.0V
      \arg RESOLUTION 1.83mV for 60V range
      \return void
      \pre  Default Conditions: force voltage value is set to 0.0V with a range of 20.0V at SOT
      \par Example 
      \code
      // Set VIS to force 5V @ 10mA MAX current
      cscTester->VIS()->Signal("Vdd")->setVoltage(5.0, VIS16_VFORCE_RANGE_6V);
      cscTester->VIS()->Signal("Vdd")->setCurrent(10.0e-3, VIS16_IRANGE_30MA);
      cscTester->VIS()->Signal("Vdd")->gateOn();
      cscTester->VIS()->Signal("Vdd")->connect(); 
      cscUtil->wait(2.0e-3);
      \endcode
   */ 
   //##ModelId=40BCFFE60085
   virtual void setVoltage(
      // The voltage force value.
      // Direction: Pass In
      // Unit: Volts
      // Range: 
      //     Min: -60 v
      //     Max: 60 v
      // Resolution: 
      //     61uV for 2V range
      //     183uV for 6V range
      //     610uV for 20V range
      //     1.83mV for 60V range
      //     
      //     
      //      
      const double voltage, 
      // Description: range of forced voltage. The value can be 2, 6, 20 or 60
      // v.
      // Unit: Volts
      const double range) = 0;

   /**
      Reads back the VIS force voltage value from the hardware for the specified signal or signal 
      group of the first active site. If a signal group is specified, the first signal element 
      of the first active site in the group is used.  
      \par Synopsis cscTester->VIS()->Signal()->getVoltage()
      \return double - the programmed force voltage value 
      \arg UNIT volt 
      \see setVoltage()
   */ 
   //##ModelId=40BCFFE600A3
   virtual double getVoltage() = 0;

   /**
      Writes to the hardware the specified VIS current clamp value for the specified signal or signal group.
      \n
      \n Note: The positive and negative clamp values are set to +/- the specified current value.
      \n
      \n Note: The current clamp takes effect when the Voltage and Clamp gates are on. 
      Program the current clamp DAC values first by using setCurrent and then turn the VI gates 
      on by calling gateOn().
      \par Synopsis cscTester->VIS()->Signal()->setCurrent(const double current, const double range)
      \param[in] current The current clamp value. The clamp is set to +/- the specified value.
      \arg UNIT amp
      \arg CONDITION - must be within the specified range
      \param[in] range The current clamp range
      \arg UNIT amp
      \arg CONDITION VIS16_IRANGE_300NA (300.0nA)
      \arg MIN -300nA
      \arg MAX 300nA
      \arg RESOLUTION 9.15 pA @ 300nA range
      \arg CONDITION VIS16_IRANGE_3UA (3.0uA)
      \arg MIN -3uA
      \arg MAX 3uA
      \arg RESOLUTION 91.5 pA @ 3uA range
      \arg CONDITION VIS16_IRANGE_300UA (300.0uA)
      \arg MIN -300uA
      \arg MAX 300uA
      \arg RESOLUTION 9.15 nA @ 300uA range
      \arg CONDITION VIS16_IRANGE_3MA (3.0mA)
      \arg MIN -3mA
      \arg MAX 3mA
      \arg RESOLUTION 91.5 nA @ 3mA range
      \arg CONDITION VIS16_IRANGE_30MA (30.0mA)
      \arg MIN -30mA
      \arg MAX 30mA
      \arg RESOLUTION 915 nA @ 30mA range
      \arg CONDITION VIS16_IRANGE_100MA (100.0mA)
      \arg MIN -100mA
      \arg MAX 100mA
      \arg RESOLUTION 9.15 uA @ 100mA range
      \arg CONDITION VIS16_IRANGE_300MA (300.0mA)
      \arg MIN -300mA
      \arg MAX 300mA
      \arg RESOLUTION 9.15 uA @ 300mA range
      \return void
      \pre  Default Conditions: current value is 0.0A with a range of 300uA at SOT
      \par Example 
      \code
      // Set VIS to force 1V @ 1.25uA MAX current
      cscTester->VIS()->Signal("Vdd")->setVoltage(1.0, VIS16_VFORCE_RANGE_6V);
      cscTester->VIS()->Signal("Vdd")->setCurrent(1.25e-6, VIS16_IRANGE_3UA);
      cscTester->VIS()->Signal("Vdd")->gateOn();
      cscTester->VIS()->Signal("Vdd")->connect(); 
      cscUtil->wait(2.0e-3);
      \endcode
   */ 
   //##ModelId=40BCFFE600AD
   virtual void setCurrent(
      // Description: The positive current clamp value
      // Direction: Pass In
      // Unit: Amps
      // Range:
      //     Min: 0uA
      //     Max: 300mA
      // Resolution: 
      //     9.15 pA @ 300nA range
      //     91.5 pA @ 3uA range
      //     9.15 nA @ 300uA range
      //     91.5 nA @ 3mA range
      //     915 nA @ 30mA range
      //     9.15 uA @ 300mA/100mA range
      // 
      //     
      const double current, 
      // The current clamp range. The valid ranges are 300mA, 100mA, 30mA,
      // 3mA, 300uA, 3uA, and 300nA. 
      // Direction: Pass In
      // Unit: Amps
      const double range) = 0;

   /**
      Reads back the positive VIS current clamp value from the hardware for the specified signal or signal 
      group of the first active site. If a signal group is specified, the first signal element of
      the first active site in the group is used. 
      \par Synopsis cscTester->VIS()->Signal()->getCurrentPos()
      \return double - the programmed positive current clamp value 
      \arg UNIT amp
      \see setCurrent()
      \n getCurrentNeg()
      \n getCurrent()
   */ 
   //##ModelId=40BCFFE600CB
   virtual double getCurrentPos() = 0;

   /**
      Selects the measurement filter frequency for the specified signal or signal group. Use this filter
      to reduce noise by filtering out all frequencies above the selected value.
      \par Synopsis cscTester->VIS()->Signal()->setMeasFilter(const double bandwidth)
      \param[in] bandwidth The filter bandwidth
      \arg UNIT Hz
      \arg CONDITION VIS16_NO_FILTER (0 Hz)
      \arg CONDITION VIS16_FAST_FILTER (21 kHz)
      \arg CONDITION VIS16_SLOW_FILTER (5 kHz)
      \return void
      \see Detailed description in getMeasData()
    */ 
   //##ModelId=40BCFFE60111
   virtual void setMeasFilter(
      // Description: The filter time can be 0 (VIS16_NO_FILTER), 25kHz
      // (VIS16_FAST_FILTER), or 12.5kHz (VIS16_SLOW_FILTER).
      // Direction: Pass in
      // Unit: Hz
      const double bandwidth) = 0;

   /**
      Reads back the VIS measure filter value from the hardware for the specified signal or 
      signal group of the first active site. If a signal group is specified, the first signal element
      of the first active site in the group is used. 
      \par Synopsis cscTester->VIS()->Signal()->getMeasFilter()
      \return double - the programmed measure filter value
      \arg UNIT Hz 
      \see setMeasFilter()
   */ 
   //##ModelId=40BCFFE6012F
   virtual double getMeasFilter() = 0;

   /**
      Invokes the trigger() and the getMeasData() functions.
      Starts the ADC conversion and waits for the measurement to complete. 
      If a signal group is specified, it returns the measurement value for the first signal 
      element of the first active site in the group.
      \par Synopsis cscTester->VIS()->Signal()->measure() 
      \return double - the returned measurement value
      \arg UNIT Amp/Volt depending on the measurment mode (MEAS_CURRENT or MEAS_VOLTAGE)
      \par Example
      \code
      // VIS16 Measure Current Test
      double negIClamp = -VIS16_IRANGE_300MA;
      double forceV = 20.0;
      double vRange = VIS16_VFORCE_RANGE_20V;
      double iLoad = 64; // 64 Ohms

      // Set the limits      
      double limitLo, limitHi;
      limitHi = forceV / iLoad + (forceV / iLoad) * 0.2;
      limitLo = forceV / iLoad - (forceV / iLoad) * 0.2;

      // Get the signal access
      CSCVISPerSignalInterface *visSig;
      visSig = cscTester->VIS()->Signal("visSigX");

      // Setup the signal
      visSig->setVoltage(forceV, vRange);
      visSig->setCurrent(VIS16_IRANGE_300MA, VIS16_IRANGE_300MA); 
      visSig->setOGateLo(GATE_ON);
      visSig->setOGateHi(GATE_ON);
      visSig->gateOn(); 

      // Setup the measurement      
      visSig->setMeasMode(MEAS_CURRENT);
      visSig->setMeasSampleCount(10, SAMPLE_AVERAGE);
      visSig->setMeasFrequency(20000); // 20 KHz.
      visSig->setMeasFilter(VIS16_SLOW_FILTER); // 5 kHz
      visSig->setMeasDelay(.004); // 4 msec.

      // Make the measurement
      double result = visSig->measure();

      // Display the result
      string resultStr;
      cscUtil->dblToEng(result, "A", resultStr, 6, -3);

      if ((result < limitLo || result > limitHi)) {
	  std::cout << "VIS Measure Current Result = " << resultStr << " **FAIL**" << std::endl;
      } else {
	  std::cout << "VIS Measure Current Result = " << resultStr << " **PASS**" << std::endl;
      }  

      // Shutdown
      visSig->setVoltage(0.0, vRange);
      visSig->setOGateHi(GATE_OFF);
      visSig->setOGateLo(GATE_OFF);
      visSig->gateOff();
      \endcode
    */ 
   virtual double measure() = 0;

   /**
      Returns the measurement result for the specified signal on the specified site.
      If a signal group is specified, the first signal element in the group is used.  
      The function waits until the measurement is done before reading the ADC
      result from the hardware. If the number of samples for the measurements
      is greater than 1, the result is the average of all sample values.
      \n 
      \n Note: Should be called after trigger(). 
      \par Synopsis cscTester->VIS()->Signal()->getMeasDataBySite(const unsigned int siteNum)
      \param[in] siteNum Site number of interest
      \return double - the returned measurement value
      \arg UNIT Amp/Volt depending on the measurment mode (MEAS_CURRENT or MEAS_VOLTAGE)
      \see Detailed example in getMeasData()
      \n Replace getMeasData() with getMeasDataBySite()
    */ 
   //##ModelId=40BCFFE60180
   virtual double getMeasDataBySite(
      // The site number is according to the job. It can be 0 to the
      // job site count.
      // Direction: Pass in
      const unsigned int siteNum) = 0;

   /**
    Returns the measurement value from the hardware for the specified signal on the first active site.
    If a signal group is specified, the first signal element of the first active site in the group is used.  
    \n The function waits until the measurement is done before reading the ADC result from the hardware. 
    \par Synopsis cscTester->VIS()->Signal()->getMeasData()
    \return double - the returned measurement value
    \arg UNIT Amp/Volt depending on the measurment mode (MEAS_CURRENT or MEAS_VOLTAGE)
    \par Example 1
    \code
    // VIS16 Measure Voltage Test
    double negIClamp = -VIS16_IRANGE_100MA;
    double vRange = VIS16_VFORCE_RANGE_2V;

    // Set the limits
    double forceV = 2.0;
    double limitLo, limitHi;
    limitHi = forceV + (vRange*0.03);
    limitLo = forceV - (vRange*0.03);

    // Get the signal access
    CSCVISPerSignalInterface *visSig;
    visSig = cscTester->VIS()->Signal("visSigX");

    // Setup the signal
    visSig->setVoltage(forceV, vRange);
    visSig->setCurrent(VIS16_IRANGE_100MA, VIS16_IRANGE_100MA); 
    visSig->setOGateLo(GATE_ON);
    visSig->setOGateHi(GATE_ON);
    visSig->gateOn(); 

    // Setup the measurement
    visSig->setMeasMode(MEAS_VOLTAGE);
    visSig->setMeasSampleCount(10, SAMPLE_AVERAGE);
    visSig->setMeasFrequency(20000); // 20 KHz.
    visSig->setMeasFilter(VIS16_SLOW_FILTER); // 5 kHz
    visSig->setMeasDelay(.004); // 4 msec.

    // Make the measurement
    visSig->trigger();
    double result = visSig->getMeasData();

    // Display the result
    string resultStr;
    cscUtil->dblToEng(result, "V", resultStr, 6, -3);
    if ((result < limitLo || result > limitHi)) {
	std::cout << "VIS Measure Voltage Result = " << resultStr << " **FAIL**" << std::endl;
    } else {
	std::cout << "VIS Measure Voltage Result = " << resultStr << " **PASS**" << std::endl;
    }

    // Shutdown
    visSig->setVoltage(0.0, vRange);
    visSig->setOGateHi(GATE_OFF);
    visSig->setOGateLo(GATE_OFF);
    visSig->gateOff();
    \endcode
    \par Example 2
    \code
    // VIS16 Differential Measurement Test
    double limitLo, limitHi;
    double wait;

    double vRange = VIS16_VFORCE_RANGE_2V;

    // Get the signal access
    CSCVISPerSignalInterface *visSig;
    visSig = cscTester->VIS()->Signal("visSigX");

    CSCVISPerSignalInterface *nextSig;
    nextSig = cscTester->VIS()->Signal("visSigY");

    // Setup the VIS for the first signal
    visSig->setVoltage(0.0, VIS16_VFORCE_RANGE_2V);
    visSig->setCurrent(.005, VIS16_IRANGE_30MA); // 5 mA
    visSig->connect();
    visSig->gateOn(); 

    // Setup VIS for the differntial measurement
    visSig->setMeasMode(MEAS_DIFF_V);
    visSig->setMeasSampleCount(1, SAMPLE_AVERAGE);
    visSig->setMeasFrequency(VIS16_SAMPLE_FREQ_MAX); // 250 kHz
    visSig->setMeasDelay(.001); // 1ms
    visSig->setMeasFilter(VIS16_NO_FILTER); // 0

    // Setup the VIS for the second signal
    nextSig->setVoltage(0.0, VIS16_VFORCE_RANGE_2V);
    nextSig->setCurrent(.005, VIS16_IRANGE_30MA); // 5 mA
    nextSig->connect();
    nextSig->gateOn(); 

    // Make the Kelvin connection
    visSig->close(VIS_KELVIN_LINK);
    nextSig->open(VIS_KELVIN_LINK);
    cscUtil->wait(0.001); // 1ms


    // Make the measurement
    visSig->setDiffVMeasRange(VIS16_DIFF_VFORCE_RANGE_2V);
    visSig->setVoltage(0.0, VIS16_VFORCE_RANGE_2V);
    nextSig->setVoltage(0.5, VIS16_VFORCE_RANGE_2V);
    visSig->trigger();
    double result = visSig->getMeasData();

    // Display the result
    string resultStr;
    cscUtil->dblToEng(result, "V", resultStr, 6, -3);
    limitHi = -0.5 + (VIS16_DIFF_VFORCE_RANGE_2V * 0.01 + 0.2);
    limitLo = -0.5 - (VIS16_DIFF_VFORCE_RANGE_2V * 0.01 + 0.2);
    if ((result < limitLo || result > limitHi)) {
	std::cout << "VIS Diff Measure Voltage Result = " << resultStr << " **FAIL**" << std::endl;
    } else {
	std::cout << "VIS Diff Measure Voltage Result = " << resultStr << " **PASS**" << std::endl;

    }
    
    // Shutdown
    visSig->setVoltage(0.0, vRange);
    nextSig->setVoltage(0.0, vRange);
    visSig->open(VIS_KELVIN_LINK);
    visSig->disconnect();
    visSig->gateOff();
    nextSig->disconnect();
    nextSig->gateOff();
    \endcode
    */ 
   //##ModelId=40BCFFE6020C
   virtual double getMeasData() = 0;

   /**
    Returns the sample measurement values of the last measurement for the specified signal or signal 
    group of the first active site. If a signal group is specified, the first signal element 
    of the first active site in the group is used.  
    \n The function waits until the measurement is done before reading the ADC result from the hardware. 
    \n 
    \n Note: Should be called after trigger(). 
    \par Synopsis cscTester->VIS()->Signal()->getMeasSampleData(std::vector<double> & sampleData)
    \param[out] sampleData A vector of sample measurement values
    \arg UNIT Amp/Volt depending on the measurement mode (MEAS_CURRENT or MEAS_VOLTAGE)
    \return void
    \par Example 
    \code
    // VIS16 Get Sample Data Test

    unsigned int measCount = 10;
    double measFreq = VIS16_SAMPLE_FREQ_MAX; // 250kMHz
    double delay = 1.0e-3; 
    double forceV = 1.0;
    double iLoad = 64; // 64 Ohms

    // Set the limits
    double limitLo, limitHi;
    limitLo = (forceV / iLoad) - (forceV / iLoad) * 0.028;
    limitHi = (forceV / iLoad) + (forceV / iLoad) * 0.028;

    // Get the signal access
    CSCVISPerSignalInterface *visSig;
    visSig = cscTester->VIS()->Signal("visSigX");

    // Setup the signal
    visSig->setCurrent(0.025, VIS16_IRANGE_30MA); // 25 mA
    visSig->setVoltage(forceV, VIS16_VFORCE_RANGE_2V);
    visSig->setOGateLo(GATE_ON);
    visSig->setOGateHi(GATE_ON);
    visSig->gateOn(); 

    // Setup the measurement
    visSig->setMeasMode(MEAS_VOLTAGE);
    visSig->setMeasSampleCount(measCount, SAMPLE_CAPTURE);
    visSig->setMeasFrequency(measFreq); // 250 kHz
    visSig->setMeasFilter(VIS16_SLOW_FILTER); // 5 kHz
    visSig->setMeasDelay(delay); // 1 msec.

    // Make the measurement
    visSig->trigger();
    vector<double> samples;
    visSig->getMeasSampleData(samples);

    // Display the results
    string resultStr;
    for (int i = 0; i < samples.size(); i++) {
        cscUtil->dblToEng(samples[i], "A", resultStr, 6, -4);
        if ((samples[i] < limitLo || samples[i] > limitHi)) {
	    std::cout << "Sample " << i << ": = " << resultStr << " **FAILED**" << std::endl;
	} else {
	    std::cout << "Sample " << i << ": = " << resultStr << " **PASSED**" << std::endl;
        }
    }

    // Shutdown
    visSig->setVoltage(0.0, VIS16_VFORCE_RANGE_2V);
    visSig->setOGateHi(GATE_OFF);
    visSig->setOGateLo(GATE_OFF);
    visSig->gateOff();
    \endcode
   */ 
   //##ModelId=40DCD87101B6
   virtual void getMeasSampleData(
      // A vector of sample measurement values
      // Direction: Pass out
      std::vector<double> &sampleData) = 0;

  /**
   Same as getMeasSampleData() but the site can be specified.
   */
   virtual void getMeasSampleDataBySite(
      const unsigned int siteNum,
      // A vector of sample measurement values
      // Direction: Pass out
      std::vector<double> &sampleData) = 0;

   /**
    Returns the sample measurement values for the specified offset index and signal or signal
    group of the first active site. If a signal group is specified, the first
    signal element of the first active site in the group is used.
    \n The function is useful mostly in the case where SetMeasDataAutoClear() is set to false so that samples from multiple measurements are appended in the sample RAM memory.
    \n The function waits until the measurement is done before reading the ADC result from the hardware.
    \n
    \n Note: Should be called after trigger().
    \n Note: The values are converted from the internal number representation to double values during upload. This conversion depends on measurement mode and range setting. This means that the uploaded values are only correct if the same measurement mode and range is set that was set when the data was acquired.
    \par Synopsis cscTester->VIS()->Signal()->getMeasSampleData(unsigned int offset, unsigned int count, std::vector<double> &sampleData)
    \param[in] offset Sample offset index.
    \param[in] count Number of sample measurement values to retrieve. Count is automatically limited to the available number of samples.
    \param[out] sampleData A vector of sample measurement values
    \arg UNIT Amp/Volt depending on the measurement mode (MEAS_CURRENT or MEAS_VOLTAGE)
    \return void
    \par Example 
    \code
    // VIS16 Get Sample Data Test

    // Get the signal access
    CSCVISPerSignalInterface *visSig;
    visSig = cscTester->VIS()->Signal("visSigX");

    // capture three measurements:
    //  - first  with 10 samples, Voltage mode,  2 V range
    //  - second with 20 samples, Current mode, 30mA range
    //  - third  with 40 samples, Voltage mode,  6 V range
    const int measMax = 3;
    unsigned int measCount[measMax] = {10, 20, 40};
    CSC::DMD::CSCMeasMode measMode[measMax] = {MEAS_VOLTAGE, MEAS_CURRENT, MEAS_VOLTAGE};
    double rangeV[measMax] = {VIS16_VFORCE_RANGE_2V, VIS16_VFORCE_RANGE_2V, VIS16_VFORCE_RANGE_6V};
    double measFreq = VIS16_SAMPLE_FREQ_MAX; // 250kMHz
    double delay = 1.0e-3; // 1 msec.
    double forceV = 1.0;

    // need to be in cummulative measurement mode, thus no samples overwrite (no auto clear)
    bool isAutoClear = visSig->getMeasDataAutoClear();
    visSig->clearMeasSampleData();
    visSig->setMeasDataAutoClear(false);

    // Setup the first measurement
    visSig->setCurrent(0.025, VIS16_IRANGE_30MA); // 25 mA
    visSig->setVoltage(forceV, rangeV[0]);
    visSig->setOGateLo(GATE_ON);
    visSig->setOGateHi(GATE_ON);
    visSig->gateOn(); 
    visSig->setMeasMode(measMode[0]);
    visSig->setMeasSampleCount(measCount[0], SAMPLE_CAPTURE);
    visSig->setMeasFrequency(measFreq); // 250 kHz
    visSig->setMeasFilter(VIS16_SLOW_FILTER); // 5 kHz
    visSig->setMeasDelay(delay);
    // settling time
    double wait = delay + measCount[0] * (1 / measFreq) + 1.0e-3;
    cscUtil->wait(wait);
    // Make the first measurement
    visSig->trigger();
    cscUtil->wait(wait);

    // no need to shutdown between first and second measurements since range does not change

    // Setup the second measurement
    visSig->setMeasMode(measMode[1]);
    visSig->setMeasSampleCount(measCount[1], SAMPLE_CAPTURE);
    wait = delay + measCount[1] * (1 / measFreq) + 1.0e-3;
    cscUtil->wait(wait);
    // Make the second measurement
    visSig->trigger();
    cscUtil->wait(wait);

    // Need to Shutdown between second and third measurements since range changes
    visSig->setVoltage(0.0, VIS16_VFORCE_RANGE_2V);
    visSig->setOGateHi(GATE_OFF);
    visSig->setOGateLo(GATE_OFF);
    visSig->gateOff();
    cscUtil->wait(wait);

    // Setup the third measurement
    visSig->setVoltage(forceV, rangeV[2]);
    visSig->setOGateLo(GATE_ON);
    visSig->setOGateHi(GATE_ON);
    visSig->gateOn(); 
    visSig->setMeasMode(measMode[2]);
    visSig->setMeasSampleCount(measCount[2], SAMPLE_CAPTURE);
    wait = delay + measCount[2] * (1 / measFreq) + 1.0e-3;
    cscUtil->wait(wait);
    // Make the third measurement
    visSig->trigger();
    cscUtil->wait(wait);

    // Shutdown
    visSig->setVoltage(0.0, rangeV[2]);
    visSig->setOGateHi(GATE_OFF);
    visSig->setOGateLo(GATE_OFF);
    visSig->gateOff();

    // get total number of measurement samples of all sets
    signed int countMax = visSig->getMeasSampleDataCount();
    signed int measCountMax = measCount[0];
    for (int idx = 1; idx < measMax; ++idx)
      measCountMax += measCount[idx];
    // countMax should match measCountMax if all samples are captured

    // Retrieve all measurements
    //     set  |           offset           |     count
    //   -------+----------------------------+----------------
    //   first  |                          0 | measCount[0]=10
    //   second | previous + measCount[0]=10 | measCount[1]=20
    //   third  | previous + measCount[1]=30 | measCount[1]=40
    // The following is equivalent to:
    // visSig->getMeasSampleData( 0, 10, samples); // 1st measurement
    // visSig->getMeasSampleData(10, 20, samples); // 2nd measurement
    // visSig->getMeasSampleData(30, 40, samples); // 3rd measurement

    // Compute the limits
    double iLoad = 64; // 64 Ohms
    double ilimitLo, ilimitHi;
    ilimitLo = (forceV / iLoad) - (forceV / iLoad) * 0.028;
    ilimitHi = (forceV / iLoad) + (forceV / iLoad) * 0.028;
    double limitLo[measMax] = {ilimitLo * iLoad, ilimitLo, ilimitLo * iLoad};
    double limitHi[measMax] = {ilimitHi * iLoad, ilimitHi, ilimitHi * iLoad};
    std::string unit[measMax] = {"V", "A", "V"};

    unsigned int offset = 0;
    for (int idx = 0; idx < measMax; ++idx) {
      // make sure mode and range are same as when captured
      visSig->setVoltage(0.0, rangeV[idx]);
      visSig->setMeasMode(measMode[idx]);

      // retrieve samples
      vector<double> samples;
      visSig->getMeasSampleData(offset, measCount[idx], samples);

      // Display the results
      std::string resultStr;
      for (int jdx = 0; jdx < samples.size(); ++jdx) {
        cscUtil->dblToEng(samples[jdx], unit[idx], resultStr, 6, -4);
        std::cout << "Set " << idx << " Sample " << jdx << ": = " << resultStr;
        if (samples[jdx] < limitLo || samples[jdx] > limitHi)
          std::cout << " **FAILED**" << std::endl;
        else
          std::cout << " **PASSED**" << std::endl;
      }

      // cummulate offset for next measurement set
      offset += measCount[idx];
    }

    // cleanup
    visSig->clearMeasSampleData();
    visSig->setMeasDataAutoClear(isAutoClear);
    \endcode
   */ 
   virtual void getMeasSampleData(
      unsigned int offset,
      unsigned int count,
      // A vector of sample measurement values
      // Direction: Pass out
      std::vector<double> &sampleData) = 0;

   /**
   Same as getMeasSampleData() but the site can be specified.
   */
   virtual void getMeasSampleDataBySite(
      const unsigned int siteNum,
      unsigned int offset,
      unsigned int count,
      // A vector of sample measurement values
      // Direction: Pass out
      std::vector<double> &sampleData) = 0;

   /**
      Reads back the force voltage range from the hardware for the specified signal or signal 
      group of the first active site. If a signal group is specified, the first signal element 
      of the first active site in the group is used.   
      \par Synopsis cscTester->VIS()->Signal()->getVRange()
      \return double - the programmed force voltage value
      \arg UNIT Volts 
      \see setVoltage()
   */ 
   //##ModelId=40BCFFE60310
   virtual double getVRange() = 0;

   /**
      Reads back the current range value from the hardware for the specified signal or signal 
      group of the first active site. If a signal group is specified, the first signal element 
      of the first active site in the group is used.    
      \par Synopsis cscTester->VIS()->Signal()->getIRange()
      \return double - the programmed current range value
      \arg UNIT Amps 
      \see setCurrent()
      \n setCurrentBipolar()
    */ 
   //##ModelId=40BCFFE6032E
   virtual double getIRange() = 0;

   /**
    Invokes the trigger() and the getMeasDataBySite() functions.
    Starts the ADC conversion and waits for the measurement(s) to complete. 
    If a signal group is specified, it returns the measurement value for the first signal 
    element of the group.
    \par Synopsis cscTester->VIS()->Signal()->measureBySite() 
    \param[in] siteNum Site number of interest
    \return double - the returned measurement value
    \arg UNIT Amp/Volt depending on the measurment mode (MEAS_CURRENT or MEAS_VOLTAGE)
    \see Detailed example in measure()
    \n Replace measure() with measureBySite()
   */
   virtual double measureBySite(
      // The site number can be from 0 to the job site count.
      // Direction: Pass in
      const unsigned int siteNum) = 0;

   /**
      Reads back the negative VIS current clamp value from the hardware for the specified signal or signal 
      group of the first active site. If a signal group is specified, the first signal element of
      the first active site in the group is used. 
      \par Synopsis cscTester->VIS()->Signal()->getCurrentNeg()
      \return double - the programmed negative current clamp value 
      \arg UNIT amp
      \see setCurrent()
      \n setCurrentBipolar()
      \n getCurrentPos()
      \n getCurrent()
   */ 
   //##ModelId=40BD2ECA03BA
   virtual double getCurrentNeg() = 0;

#ifndef DOXYGEN_SHOULD_SKIP_THIS
   /**
   \remark concealed
      Sets the positive and negative voltages of the supply. 
      \n Therefore limiting The maximum power dissipation of the source.
      \par Synospis cscTester->VIS()->Signal()->setPowerAmpRange(const double range)
      \param [in] range
      \arg CONDITION 24
      \arg CONDITION 36
      \arg CONDITION 72
      // It takes the positive and negative voltage value of the supply. There are
      // 24V, 36V and 72V source selections for each channel. If the given value
      // is not 24, 36 or 72, the higher and most close one would be chosen. For
      // example if the given negative voltage of the supply is -15, then the 24V
      // supply source would be chosen. If the given postive value is greater than
      // 72V or the given negative value is less than -60V, the error would be
      // issued.
      // 
      // Power limitation if more channels active:
      // 24V (not defined yet)
      // 36V/300mA - max 14 channels
      // 72V/100mA - max 16 channels
      // 
      */
   virtual void setPowerAmpRange(
      // The positive voltage of the supply. The values can be 32V or 72V.
      // Direction: Pass In
      // Unit: Volts
      // 
      //      
     const double range) = 0;
#endif //DOXYGEN_SHOULD_SKIP_THIS 

   // The function gets the negative supply voltage value from the hardware. 
   //
   //##ModelId=40BE1AEA000F
   //virtual double getNegativeSupply() = 0;

   /**
      Reads back the supply power amp range from the hardware for the specified signal or signal 
      group of the first active site. If a signal group is specified, the first signal element 
      of the first active site in the group is used. The total supply power amp range is from the
      negative of the returned value to the positive of the returned value.
      \n
      \n Note: The supply power amp range is automatically selected when the voltage range is set. 
      That is, if the 60V range is selected, then the +/-72V supply power amp range is selected.
      Otherwise, if voltage range 2V, 6V or 20V is selected, then the +/-32V supply power amp range is selected. 
      \par Synopsis cscTester->VIS()->Signal()->getPowerAmpRange()
      \return double - the positive supply power amp voltage range value
      \arg UNIT Volts 
      \par Example 
      \code
      double posSupply = cscTester->VIS()->Signal("Vcc")->getPowerAmpRange(); 
      \endcode
    */ 
   //##ModelId=40BE1B160030
   virtual double getPowerAmpRange() = 0;

   /**
      Selects the slew rate of the source output signal.
      For stable operation at complex loads (inductive or capacitive) the
      source provides the possibility of programming the slew rate and settling
      time. This allows the program to avoid overshoot and oscilation on those loads.
      The slew rate is controlled by a hardware switch, not by the software.
      \n
      \n Note: SLEW_FAST is same as SLEW_NORMAL.
      \par Synopsis cscTester->VIS()->Signal()->setVoltageSlewRate(const CSCSlewRateSetting slewrate)
      \param[in] slewRate - Enum:
      \arg SLEW_FAST - fast slew rate
      \arg SLEW_NORMAL - normal slew rate (same as fast)
      \arg SLEW_SLOW - slow slew rate
      \return void
      \pre  Default Condition: slew rate = SLEW_NORMAL
      \par Example 
      \code
      // Ramp up slowly
      cscTester->VIS()->Signal("Vcc")->setVoltageSlewRate(SLEW_SLOW);
      cscTester->VIS()->Signal("Vcc")->setCompensation(COMP_FAST);
      cscTester->VIS()->Signal("Vcc")->setVoltage(1.5, VIS16_VFORCE_RANGE_2V);
      \endcode
   */ 
   //##ModelId=40BE1B3F02C4
   virtual void setVoltageSlewRate(
      // The slew rate.
      // Direction: Pass In
      // Enum:  SLEWRATE_FAST,   SLEWRATE_NORMAL
      // The SLEWRATE_SLOW is slower than SLEWRATE_NORMAL
      //      
      const CSC::DMD::CSCSlewRateSetting slewRate) = 0;

   /**
      Reads back the slew rate mode from the hardware for the specified signal or signal 
      group of the first active site. If a signal group is specified, the first signal element 
      of the first active site in the group is used. 
      \par Synopsis cscTester->VIS()->Signal()->getVoltageSlewRate()
      \return CSCSlewRateSetting - Enum.
      \arg SLEW_FAST - fast slew rate
      \arg SLEW_NORMAL - normal slew rate (same as fast)
      \arg SLEW_SLOW - slow slew rate
      \par Example 
      \code
      CSCSlewRateSetting slewRate = cscTester->VIS()->Signal("Vcc")->getVoltageSlewRate(); 
      \endcode
      \see setVoltageSlewRate()
    */ 
   //##ModelId=40BE1FA0003B
   virtual CSC::DMD::CSCSlewRateSetting getVoltageSlewRate() = 0;

   /**
    Selects the output signal settling mode. 
    \n For standard applications it is useful to use the COMP_FAST or COMP_VERY_FAST (shortest) settling modes. 
    For stable operation at complex loads (inductive or capacitive) the source provides the possibility of programming both
    the slew rate and settling time to avoid causing overshoot and oscillation (ringing) to achieve accurate and predictable
    source voltage behavior.
    \n
    \n Note: COMP_FAST is same as COMP_NORMAL for VIS16
    \par Synopsis cscTester->VIS()->Signal()->setCompensation(const CSCCompensationSetting compensation)
    \param[in] compensation - Enum.
    \arg COMP_VERY_SLOW
    \arg COMP_SLOW
    \arg COMP_NORMAL
    \arg COMP_FAST
    \arg COMP_VERY_FAST
    \return void
    \pre  Default Condition: slew rate = COMP_NORMAL
    \par Example 
    \code
    // Ramp up quickly
    cscTester->VIS()->Signal("Vcc")->setCompensation(COMP_FAST);
    cscTester->VIS()->Signal("Vcc")->setVoltageSlewRate(SLEW_NORMAL);
    cscTester->VIS()->Signal("Vcc")->setVoltage(1.5, VIS16_VFORCE_RANGE_2V);
    \endcode
    \see setVoltageSlewRate()
    */ 
   //##ModelId=40BE211F0244
   virtual void setCompensation(
      const CSC::DMD::CSCCompensationSetting compensation) = 0;

   /**
    Reads back the output signal settling mode from the hardware.
    \par Synopsis cscTester->VIS()->Signal()->getCompensation()
    \return CSCCompensationSetting - Enum.
    \arg COMP_VERY_SLOW
    \arg COMP_SLOW
    \arg COMP_NORMAL
    \arg COMP_FAST
    \arg COMP_VERY_FAST
    \par Example 
    \code
    CSCCompensationSetting compensation = cscTester->VIS()->Signal("Vcc")->getCompensation(); 
    \endcode
   */ 
   //##ModelId=40BE248F029E
   virtual CSC::DMD::CSCCompensationSetting getCompensation() = 0;

   /**
    Turns on the source voltage gate and the current clamp gate for the specified signal or signal group.  
    \par Synopsis cscTester->VIS()->Signal()->gateOn()
    \return void
    \pre Default Condition: VGate = IGate = GATE_OFF 
    \see Detailed example in getMeasData()
   */ 
   //##ModelId=40BE2540032D
   virtual void gateOn() = 0;

   /**
    Turns off the source voltage gate and the clamp gate. 
    \par Synopsis cscTester->VIS()->Signal()->gateOff()
    \return void
    \pre Default Condition: VGate = IGate = GATE_OFF 
    \see Detailed example in getMeasData()
    */ 
   virtual void gateOff() = 0;

   /** 
    Reads back the source voltage gate control setting from the hardware for the specified signal or signal 
    group of the first active site. If a signal group is specified, the first signal element 
    of the first active site in the group is used. 
    \par Synopsis cscTester->VIS()->Signal()->getVGate()
    \return CSCGateControl - Enum.
    \arg GATE_ON  - voltage gate is on
    \arg GATE_OFF - voltage gate is off
    \arg GATE_TIMER - voltage gate is under control of the VGateTimer()
    \pre Default Condition: gate = OFF 
    \par Example 
    \code
    CSCGateControl gateState = cscTester->VIS()->Signal("Vcc")->getVGate(); 
    \endcode
    \see setVGate()
   */ 
   //##ModelId=40BE367402A4
   virtual CSC::DMD::CSCGateControl getVGate() = 0;

   /**
    Reads back the clamp gate control setting from the hardware for the specified signal or signal 
    group of the first active site. If a signal group is specified, the first signal element 
    of the first active site in the group is used.
    \par Synopsis cscTester->VIS()->Signal()->getIGate()
    \return CSCGateControl - Enum.
    \arg GATE_ON  - clamp gate is on
    \arg GATE_OFF - clamp gate is off
    \arg GATE_TIMER - clamp gate is under control of the IGateTimer()
    \pre Default Condition: gate = GATE_OFF
    \par Example 
    \code
    CSCGateControl gateState = cscTester->VIS()->Signal("Vcc")->getIGate(); 
    \endcode
    \see setIGate()
    */ 
   //##ModelId=40BE36D1004E
   virtual CSC::DMD::CSCGateControl getIGate() = 0;

   /**
    Writes to the hardware the specified high output gate control setting for the specified signal or signal group.
    \par Synopsis cscTester->VIS()->Signal()->setOGateHi(const CSCGateControl gate)
    \param[in] gate High output gate - Enum.
    \arg GATE_ON : gate is active
    \arg GATE_OFF : gate is inactive
    \arg GATE_TIMER : control by a timer. See also the setOGateHiTimer().
    \arg GATE_UNCHANGED : gate remains un-changed
    \return void
    \pre Default Condition: gate = GATE_OFF
    \par Example 
    \code
    cscTester->VIS()->Signal("Vcc")->setOGateHi(GATE_ON); 
    \endcode
    \see setOGateHiTimer()
    */ 
   //##ModelId=40BE37C80352
   virtual void setOGateHi(
      // Description: The high output gate
      // Direction: Pass In
      // enum CSCGateControl {
      //     GATE_ON,      // gate is active
      //     GATE_OFF,    // gate is inactive
      //     GATE_TIMER, // Control by a timer. See also the
      // setOGateHiTimer().
      //     GATE_UNCHANGED // gate remains un-changed
      // }
      //     
      //  
      const CSC::DMD::CSCGateControl gate) = 0;

   /**
    Reads back the high output gate control setting from the hardware for the specified signal or signal 
    group of the first active site. If a signal group is specified, the first signal element 
    of the first active site in the group is used. 
    \par Synopsis cscTester->VIS()->Signal()->getOGateHi()
    \return The high output gate - Enum.
    \arg GATE_ON: gate is active
    \arg GATE_OFF: gate is inactive
    \arg GATE_TIMER: control by a timer. See also the setOGateHiTimer().
    \pre Default Condition: gate = GATE_OFF
    \par Example 
    \code
    CSCGateControl gateState = cscTester->VIS()->Signal("Vcc")->getOGateHi(); 
    \endcode
    \see setOGateHi()
   */ 
   //##ModelId=40BE3962023B
   virtual CSC::DMD::CSCGateControl getOGateHi() = 0;

   /**
    Writes to the hardware the low output gate control setting for the specified signal or signal group.
    \par Synopsis cscTester->VIS()->Signal()->setOGateLo(const CSCGateControl gate)
    \param[in] gate Low output gate - Enum.
    \arg GATE_ON: gate is active
    \arg GATE_OFF: gate is inactive
    \arg GATE_TIMER: control by a timer. See also the setOGateLoTimer().
    \arg GATE_UNCHANGED : gate remains un-changed
    \return void
    \pre Default Condition: gate = GATE_OFF
    \par Example 
     cscTester->VIS()->Signal("Vcc")->setOGateLo(GATE_ON); 
    */ 
   //##ModelId=40BE397D0347
   virtual void setOGateLo(
      // Description: The low output gate
      // Direction: Pass In
      // enum CSCGateControl {
      //     GATE_ON,      // gate is active
      //     GATE_OFF,    // gate is inactive
      //     GATE_TIMER, // Control by a timer. See also the
      // setOGateLoTimer().
      //     GATE_UNCHANGED // gate remains un-changed
      // }
      //     
      //  
      const CSC::DMD::CSCGateControl gate) = 0;

   /**
    Reads back the low output gate control setting from the hardware for the specified signal or signal 
    group of the first active site. If a signal group is specified, the first signal element 
    of the first active site in the group is used. 
    \par Synopsis cscTester->VIS()->Signal()->getOGateLo()
    \return The low output gate - Enum.
    \arg GATE_ON: gate is active
    \arg GATE_OFF: gate is inactive
    \arg GATE_TIMER: control by a timer. See also the setOGateHiTimer().
    \pre Default Condition: gate = GATE_OFF
    \par Example 
    \code
    CSCGateControl gateState = cscTester->VIS()->Signal("Vcc")->getOGateLo(); 
    \endcode
    \see setOGateLo()
   */
   //##ModelId=40BE397D0370
   virtual CSC::DMD::CSCGateControl getOGateLo() = 0;

   /**
    Triggers the ADC conversion to start or triggers the timers to start if GATE_TIMER mode is selected.
    See also setVGateTimer(), setIGateTimer(), setOGateHiTimer(), or
    setOGateLoTimer() for timer set up.
    \par Synopsis cscTester->VIS()->Signal()->trigger()
    \return void
    \see 
    \n Detailed examples in getMeasData(), measure(), getMeasSampleData()
   */ 
   //##ModelId=40BE3E340201
   virtual void trigger() = 0;

   /**
    Resets the hardware back to the condition that existed before the timer was triggered.
    \n Stops all timers immediately. Sometimes this is necessary for proper recovery from a
    'Stop at Fail' condition. This function restores the state that existed before the timer was started. 
    The measurement is not guaranteed to be correct if timers are stopped during measurement.
    \par Synopsis cscTester->VIS()->Signal()->stopTimers()
    \return void
    \par Example 
    \code
    cscTester->VIS()->Signal("Vcc")->stopTimers(); 
    \endcode
   */ 
   //##ModelId=40BE3F0D005B
   virtual void stopTimers() = 0;

   /**
    Sets the voltage gate timer using the specified pulse delay and pulse duration.
    The gate will be closed   when the timer is triggered and stay closed for the specified delay then open 
    for the pulse duration and then go back the the closed state until the
    measurement is completed.
    \n Note: The gate control setting must be set using setVGate(GATE_TIMER) if the timer is to be used
    to control the gate.
    \par Synopsis cscTester->VIS()->Signal()->setVGateTimer(const double delay, const double duration, const CSCTimerTrigger triggerSource)
    \param[in] delay Pulse delay time
    \arg MIN 0s
    \arg MAX 6.7s
    \arg RESOLUTION 100ns
    \param[in] duration Duration time for the timer
    \arg MIN 0s
    \arg MAX 6.7s
    \arg RESOLUTION 100ns
    \param[in] triggerSource Trigger source line selection - Enum.
    \arg TIMER_SOFTWARE trigger by software
    \arg TIMER_RISING trigger by external trigger line on rising edge
    \arg TIMER_FALLING trigger by external trigger line on falling edge
    \arg TIMER_ANY trigger by external trigger line on rising or falling edge
    \arg TIMER_EXTERNAL = TIMER_RISING
    \arg TIMER_NOCHANGE trigger line not changed
    \return void
    \par Example 
    \code
    CSCVISPerSignalInterface *visSig = cscTester->VIS()->Signal("visSigX");

    // Set the limits
    double limitHi = 0.05;
    double limitLo = -0.05;

    double iRange = VIS16_IRANGE_30MA;
    double posIClamp = 0.025, negIClamp = -0.020;
    double vForce = 5, vRange = VIS16_VFORCE_RANGE_6V;

    unsigned int measCount = 1;
    double measFreq = VIS16_SAMPLE_FREQ_MAX; // 250kMHz
    double filter = 0; 
    double delay = 1.0e-3; // 1ms
    double v_duration = 2.0e-3; // 2ms
    double i_duration = 3.0e-3; // 2ms
    CSCMeasMode mode = MEAS_VOLTAGE;

    visSig->setVoltage(5.0, VIS16_VFORCE_RANGE_6V);
    visSig->setCurrent(25e-3, VIS16_IRANGE_30MA);
    visSig->setOGateLo(GATE_ON);
    visSig->setOGateHi(GATE_ON);
    visSig->setVGate(GATE_TIMER); 
    visSig->setIGate(GATE_TIMER); 

    visSig->setMeasMode(MEAS_VOLTAGE);
    visSig->setMeasSampleCount(1, SAMPLE_AVERAGE);
    visSig->setMeasFrequency(VIS16_SAMPLE_FREQ_MAX);
    visSig->setMeasFilter(0);              

    visSig->setVGateTimer(1.0e-3, 2.0e-3, TIMER_SOFTWARE); // delay,duration,...
    visSig->setIGateTimer(1.0e-3, 3.0e-3, TIMER_SOFTWARE); // delay,duration,...

    // measure before the pause width
    visSig->setMeasDelay(0.5e-3);
    visSig->trigger();
    double result = visSig->getMeasData();

    // Display the result
    string resultStr;
    cscUtil->dblToEng(result, "V", resultStr, 6, -3);

    if ((result < limitLo || result > limitHi)) {
        std::cout << "VIS Before Pause Measure Voltage Result = " << resultStr << " **FAIL**" << std::endl;
    } else {
	std::cout << "VIS Before Pause Measure Voltage Result = " << resultStr << " **PASS**" << std::endl;
    }  
   
    // measure in the middle of the pause width
    visSig->setMeasDelay(2.0e-3);
    visSig->trigger();
    result = visSig->getMeasData();

    // Display the result
    resultStr;
    cscUtil->dblToEng(result, "V", resultStr, 6, -3);

    if ((result < limitLo || result > limitHi)) {
        std::cout << "VIS Middle of Pause Measure Voltage Result = " << resultStr << " **FAIL**" << std::endl;
    } else {
	std::cout << "VIS Middle of Pause Measure Voltage Result = " << resultStr << " **PASS**" << std::endl;
    }  

    // measure after the pause width
    visSig->setMeasDelay(4.0e-3);
    visSig->trigger();
    result = visSig->getMeasData();

    // Display the result
    resultStr;
    cscUtil->dblToEng(result, "V", resultStr, 6, -3);

    if ((result < limitLo || result > limitHi)) {
        std::cout << "VIS Middle of Pause Measure Voltage Result = " << resultStr << " **FAIL**" << std::endl;
    } else {
	std::cout << "VIS Middle of Pause Measure Voltage Result = " << resultStr << " **PASS**" << std::endl;
    }  

    visSig->setVoltage(0.0, VIS16_VFORCE_RANGE_6V);
    visSig->setOGateHi(GATE_OFF);
    visSig->setOGateLo(GATE_OFF);
    visSig->gateOff();
    \endcode
    */ 
   //##ModelId=40BE3FBE0252
   virtual void setVGateTimer(const double delay, const double duration, 
                                 const CSC::DMD::CSCTimerTrigger triggerSource) = 0;
   /** 
    \brief \a This API is deprecated 
   **/
   virtual void setVGateTimer(
      // The pulse delay time
      // Direction: Pass In
      // Min: 0s
      // Max: 6.7s
      // Resolution: 100ns
      //  
      const double delay, 
      // The duration time for the timer
      // Direction: Pass In
      // Min: 0s
      // Max: 6.7s
      // Resolution: 100ns
      //  
      //  
      const double duration, 
      // Description: The trigger source line selection
      // Direction: Pass In
      // Enum: CSCTimerTrigger = {
      //          TIMER_NOCHANGE,
      //          TIMER_SOFTWARE,
      //          TIMER_RISING,
      //          TIMER_FALLING,
      //          TIMER_ANY
      //       }
      const CSC::DMD::CSCTimerTrigger triggerSource,
      // Description: The trigger line mode of the timer controller. It controls
      // the logic of output of the timer. If the invert is set to true, it activates
      // the gate state immediately.
      // Direction: Pass In
      //  
      const bool inverted) __attribute__ ((deprecated)) = 0;
      
   /**
    Sets the current clamp gate timer using the specified pulse delay and pulse duration.
    The gate will be closed when the timer is triggered and stay closed for the specified delay then open 
    for the pulse duration and then go back the the closed state until the
    measurement is completed.
    \n Note: The gate control setting must be set using setIGate(GATE_TIMER) if the timer is to be used
    to control the gate.
    \par Synopsis cscTester->VIS()->Signal()->setIGateTimer(const double delay, const double duration, const CSCTimerTrigger triggerSource)
   \param[in] delay Pulse delay time.
   \arg MIN 0s
   \arg MAX 6.7s
   \arg RESOLUTION 100ns
   \param[in] duration Duration time for the timer.
   \arg MIN 0s
   \arg MAX 6.7s
   \arg RESOLUTION 100ns
   \param[in] triggerSource Trigger source line selection - Enum.
   \arg TIMER_SOFTWARE trigger by software
   \arg TIMER_RISING trigger by external trigger line on rising edge
   \arg TIMER_FALLING trigger by external trigger line on falling edge
   \arg TIMER_ANY trigger by external trigger line on rising or falling edge
   \arg TIMER_EXTERNAL = TIMER_RISING
   \arg TIMER_NOCHANGE trigger line not changed.
   \return void
   \see Detailed example in setVGateTimer()
   */
   //##ModelId=40BE44B20357
   virtual void setIGateTimer(const double delay, const double duration, 
                              const CSC::DMD::CSCTimerTrigger triggerSource) = 0;
   /** 
    \brief \a This API is deprecated 
   **/
   virtual void setIGateTimer(
      // The pulse delay time
      // Direction: Pass In
      // Min: 0s
      // Max: 6.7s
      // Resolution: 100ns
      //  
      const double delay, 
      // The duration time for the timer
      // Direction: Pass In
      // Min: 0s
      // Max: 6.7s
      // Resolution: 100ns
      //  
      const double duration, 
      // Description: The trigger source line selection
      // Direction: Pass In
      // Enum: CSCTimerTrigger = {
      //          TIMER_SOFTWARE,
      //          TIMER_EXTERNAL,
      //          TIMER_NOCHANGE
      //       }
      const CSC::DMD::CSCTimerTrigger triggerSource,
      // Description: The trigger line mode of the timer controller. It controls
      // the logic of output of the timer. If the invert is set to true, it activates
      // the gate state immediately.
      // Direction: Pass In
      //  
      const bool inverted) __attribute__ ((deprecated)) = 0;
      
   /**
    Sets the high output gate timer using the specified pulse delay and pulse duration.
    The gate will be closed when the timer is triggered and stay closed for the specified delay then open 
    for the pulse duration and then go back the the closed state until the
    measurement is completed.
    \n Note: The gate control setting must be set using setOGateHi(GATE_TIMER) if the timer is to be used
    to control the gate.
    \par Synopsis cscTester->VIS()->Signal()->setOGateHiTimer(const double delay, const double duration, const CSCTimerTrigger triggerSource)
   \param[in] delay Pulse delay time
   \arg MIN 0s
   \arg MAX 6.7s
   \arg RESOLUTION 100ns
   \param[in] duration Duration time for the timer
   \arg MIN 0s
   \arg MAX 6.7s
   \arg RESOLUTION 100ns
   \param[in] triggerSource Trigger source line selection - Enum.
   \arg TIMER_SOFTWARE trigger by software
   \arg TIMER_RISING trigger by external trigger line on rising edge
   \arg TIMER_FALLING trigger by external trigger line on falling edge
   \arg TIMER_ANY trigger by external trigger line on rising or falling edge
   \arg TIMER_EXTERNAL = TIMER_RISING
   \arg TIMER_NOCHANGE trigger line not change
   \return void
   \see Detailed example in setVGateTimer()
   */ 
   //##ModelId=40BE47F60006
   virtual void setOGateHiTimer(const double delay, const double duration, 
                                const CSC::DMD::CSCTimerTrigger triggerSource) = 0;

   /** 
    \brief \a This API is deprecated 
   **/
   virtual void setOGateHiTimer(
      // The pulse delay time
      // Direction: Pass In
      // Min: 0s
      // Max: 6.7s
      // Resolution: 100ns
      //  
      const double delay, 
      // The duration time for the timer
      // Direction: Pass In
      // Min: 0s
      // Max: 6.7s
      // Resolution: 100ns
      //  
      const double duration, 
      // Description: The trigger source line selection
      // Direction: Pass In
      // Enum: CSCTimerTrigger = {
      //          TIMER_SOFTWARE,
      //          TIMER_EXTERNAL,
      //          TIMER_NOCHANGE
      //       }
      const CSC::DMD::CSCTimerTrigger triggerSource,
      // Description: The trigger line mode of the timer controller. It controls
      // the logic of output of the timer. If the invert is set to true, it activates
      // the gate state immediately.
      // Direction: Pass In
      //  
      const bool inverted) __attribute__ ((deprecated)) = 0;

   /**
    Sets the low output gate timer using the specified pulse delay and pulse duration.
    The gate will be closed when the timer is triggered and stay closed for the specified delay then open 
    for the pulse duration and then go back the the closed state until the
    measurement is completed.
    \n Note: The gate control setting must be set using setOGateLo(GATE_TIMER) if the timer is to be used
    to control the gate.
    \par Synopsis cscTester->VIS()->Signal()->setOGateLoTimer(const double delay, const double duration, const CSCTimerTrigger triggerSource)
   \param[in] delay Pulse delay time
   \arg MIN 0s
   \arg MAX 6.7s
   \arg RESOLUTION 100ns
   \param[in] duration Duration time for the timer
   \arg MIN 0s
   \arg MAX 6.7s
   \arg RESOLUTION 100ns
   \param[in] triggerSource Trigger source line selection - Enum.
   \arg TIMER_SOFTWARE trigger by software
   \arg TIMER_RISING trigger by external trigger line on rising edge
   \arg TIMER_FALLING trigger by external trigger line on falling edge
   \arg TIMER_ANY trigger by external trigger line on rising or falling edge
   \arg TIMER_EXTERNAL = TIMER_RISING
   \arg TIMER_NOCHANGE trigger line not change
   \return void
   \see Detailed example in setVGateTimer()
   */ 
   //##ModelId=40BE4852022F
   virtual void setOGateLoTimer(const double delay, const double duration, 
                                const CSC::DMD::CSCTimerTrigger triggerSource) = 0;
   /** 
    \brief \a This API is deprecated 
   **/
   virtual void setOGateLoTimer(
      // The pulse delay time
      // Direction: Pass In
      // Range: if delay is <= 65.535ms
      //     Min: 1us
      //     Max: 65.535ms
      //     Resolution: 1us
      // Range: if delay is > 65.535ms
      //     Min: 100us
      //     Max: 6.5535s
      //     Resolution: 100us
      //  
      //  
      const double delay, 
      // Description: The duration time for the timer.
      // Direction: Pass In
      // Range: if delay is <= 65.535ms
      //     Min: 1us
      //     Max: 65.535ms
      //     Resolution: 1us
      // Range: if delay is > 65.535ms
      //     Min: 100us
      //     Max: 6.5535s
      //     Resolution: 100us
      //  
      const double duration, 
      // Description: The trigger source line selection.
      // Direction: Pass In
      // Enum: CSCTimerTrigger = {
      //          TIMER_SOFTWARE,
      //          TIMER_EXTERNAL,
      //          TIMER_NOCHANGE
      //       }
      const CSC::DMD::CSCTimerTrigger triggerSource,
      // Description: The trigger line mode of the timer controller. It controls
      // the logic of output of the timer. If the invert is set to true, it activates
      // the gate state immediately.
      // Direction: Pass In
      //  
      const bool inverted) __attribute__ ((deprecated)) = 0;


   /**
    Reads back the voltage gate timer setting from the hardware for the specified signal or signal 
    group of the first active site. If a signal group is specified, the first signal element 
    of the first active site in the group is used. 
    \par Synopsis cscTester->VIS()->Signal()->getVGateTimer(double & delay, double & duration, CSCTimerTrigger & triggerSource)
    \param[out] delay Delay time before the timer gets triggered
    \param[out] duration Duration time for the timer
    \param[out] triggerSource Trigger source line selection - Enum.
    \arg TIMER_SOFTWARE trigger by software
    \arg TIMER_RISING trigger by external trigger line on rising edge
    \arg TIMER_FALLING trigger by external trigger line on falling edge
    \arg TIMER_ANY trigger by external trigger line on rising or falling edge
    \arg TIMER_EXTERNAL = TIMER_RISING
    \return void
    \par Example 
    \code 
    double delay;
    double duration;
    CSCTimerTrigger timerTrig;
    cscTester->VIS()->Signal("Vcc")->getVGateTimer(delay, duration, timerTrig);
    \endcode
    \see setVGateTimer()
   */ 
   virtual void getVGateTimer(double &delay, double &duration, 
                              CSC::DMD::CSCTimerTrigger &triggerSource) = 0;
   //##ModelId=40BE48940298
   /** 
    \brief \a This API is deprecated 
   **/
   virtual void getVGateTimer(
      // Description: The delay time before the timer being triggered
      // Direction: Pass Out
      // 
      //  
      double &delay, 
      // Description: The duration time for the timer.
      // Direction: Pass Out
      double &duration, 
      // Description: The trigger source line selection.
      // Direction: Pass Out
      CSC::DMD::CSCTimerTrigger &triggerSource,
      // Description: The trigger line mode of the timer controller.
      // Direction: Pass Out
      //  
      bool &inverted) __attribute__ ((deprecated)) = 0;


   /**
    Reads back the clamp gate timer setting from the hardware for the specified signal or signal 
    group of the first active site. If a signal group is specified, the first signal element 
    of the first active site in the group is used. 
    \par Synopsis cscTester->VIS()->Signal()->getIGateTimer(double & delay, double & duration, CSCTimerTrigger & triggerSource)
    \param[out] delay Delay time before the timer gets triggered
    \param[out] duration Duration time for the timer
    \param[out] triggerSource Trigger source line selection - Enum.
    \arg TIMER_SOFTWARE trigger by softwaren
    \arg TIMER_RISING trigger by external trigger line on rising edge
    \arg TIMER_FALLING trigger by external trigger line on falling edge
    \arg TIMER_ANY trigger by external trigger line on rising or falling edge
    \arg TIMER_EXTERNAL = TIMER_RISING
    \return void
    \par Example 
    \code 
    double delay;
    double duration;
    CSCTimerTrigger timerTrig;
    cscTester->VIS()->Signal("Vcc")->getIGateTimer(delay, duration, timerTrig);
    \endcode
    \see setIGateTimer()
   */ 
   virtual void getIGateTimer(double &delay, double &duration, 
                              CSC::DMD::CSCTimerTrigger &triggerSource) = 0;
   //##ModelId=40BE4950027A
   /** 
    \brief \a This API is deprecated 
   **/
   virtual void getIGateTimer(
      // Description: The delay time before the timer gets triggered
      // Direction: Pass Out
      double &delay, 
      // Description: The duration time for the timer
      // Direction: Pass Out
      double &duration, 
      // Description: The trigger source line selection
      // Direction: Pass Out
      CSC::DMD::CSCTimerTrigger &triggerSource,
      // Description: The trigger line mode of the timer controller.
      // Direction: Pass Out
      bool &inverted) __attribute__ ((deprecated)) = 0;


   /**
    Reads back the high output gate timer setting from the hardware for the specified signal or signal 
    group of the first active site. If a signal group is specified, the first signal element 
    of the first active site in the group is used. 
    \par Synopsis cscTester->VIS()->Signal()->getOGateHiTimer(double & delay, double & duration, CSCTimerTrigger & triggerSource)
    \param[out] delay Delay time before the timer gets triggered
    \param[out] duration Duration time for the timer
    \param[out] triggerSource Trigger source line selection - Enum.
    \arg TIMER_SOFTWARE trigger by software
    \arg TIMER_RISING trigger by external trigger line on rising edge
    \arg TIMER_FALLING trigger by external trigger line on falling edge
    \arg TIMER_ANY trigger by external trigger line on rising or falling edge
    \arg TIMER_EXTERNAL = TIMER_RISING
    \return void
    \par Example 
    \code 
    double delay;
    double duration;
    CSCTimerTrigger timerTrig;
    cscTester->VIS()->Signal("Vcc")->getOGateHiTimer(delay, duration, timerTrig);
    \endcode
    \see setOGateHiTimer()
   */ 
   virtual void getOGateHiTimer(double &delay, double &duration, 
                                CSC::DMD::CSCTimerTrigger &triggerSource) = 0;
   //##ModelId=40BE49670147
   /** 
    \brief \a This API is deprecated 
   **/
   virtual void getOGateHiTimer(
      // Description: The delay time before the timer gets triggered
      // Direction: Pass Out
      double &delay, 
      // Description: The duration time for the timer
      // Direction: Pass Out
      double &duration, 
      // Description: The trigger source line selection
      // Direction: Pass Out
      CSC::DMD::CSCTimerTrigger &triggerSource,
      // Description: The trigger line mode of the timer controller.
      // Direction: Pass Out
      bool &inverted) __attribute__ ((deprecated)) = 0;


   /**
    Reads back the low output gate timer setting from the hardware for the specified signal or signal 
    group of the first active site. If a signal group is specified, the first signal element 
    of the first active site in the group is used. 
    \par Synopsis cscTester->VIS()->Signal()->getOGateLoTimer(double & delay, double & duration, CSCTimerTrigger & triggerSource)
    \param[out] delay Delay time before the timer gets triggered
    \param[out] duration Duration time for the timer
    \param[out] triggerSource Trigger source line selection - Enum.
    \arg TIMER_SOFTWARE: trigger by software
    \arg TIMER_RISING trigger by external trigger line on rising edge
    \arg TIMER_FALLING trigger by external trigger line on falling edge
    \arg TIMER_ANY trigger by external trigger line on rising or falling edge
    \arg TIMER_EXTERNAL = TIMER_RISING
    \return void
    \par Example 
    \code 
    double delay;
    double duration;
    CSCTimerTrigger timerTrig;
    cscTester->VIS()->Signal("Vcc")->getOGateLoTimer(delay, duration, timerTrig);
    \endcode
    \see setOGateLoTimer()
   */ 
   virtual void getOGateLoTimer(double &delay, double &duration, 
                                CSC::DMD::CSCTimerTrigger &triggerSource) = 0;
   //##ModelId=40BE4982034E
   /** 
    \brief \a This API is deprecated 
   **/
   virtual void getOGateLoTimer(
      // Description: The delay time before the timer being triggered
      // Direction: Pass Out
      double &delay, 
      // Description: The duration time for the timer
      // Direction: Pass Out
      double &duration, 
      // Description: The trigger source line selection
      // Direction: Pass Out
      CSC::DMD::CSCTimerTrigger &triggerSource,
      // Description: The trigger line mode of the timer controller.
      // Direction: Pass Out
      bool &inverted) __attribute__ ((deprecated)) = 0;

   // The function closes the relay between force and sense lines (high force,
   // high sense and low force, low sense)  to short internal force and sense
   // line. It is for measuring differential voltage between two channels.
   //##ModelId=40BE49EF0069
   //virtual void connectKelvinLink() = 0;

   // The function opens the relay between force and sense lines (high force,
   // high sense and low force, low sense)  
   //##ModelId=40BE4A85016A
   //virtual void disconnectKelvinLink() = 0;

   // The function closes the clamp relay between force and sense lines (high
   // force, high sense and low force, low sense)  
   //##ModelId=40BE4AAE01A3
   //virtual void connectKelvinClamp() = 0;

   // The function opens the clamp relay between force and sense lines (high
   // force, high sense and low force, low sense)  
   //##ModelId=40BE4B40017A
   //virtual void disconnectKelvinClamp() = 0;

   // The function gets the relay connect/disconnect status.
   //##ModelId=40BE4B7D02DF
   //virtual CSCConnectStatus getKelvinLinkConnectStatus() = 0;

   // The function gets the clamp relay connect/disconnect status.
   //##ModelId=40BE4C3A009A
   //virtual CSCConnectStatus getKelvinClampConnectStatus() = 0;

   /**
    Writes to the hardware the specified ADC measurement mode for the specified signal or signal group.
    \par Synopsis cscTester->VIS()->Signal()->setMeasMode(const CSCMeasMode mode)
    \param[in] mode Measurement mode - Enum.
    \arg MEAS_VOLTAGE - measure voltage
    \arg MEAS_CURRENT - measure current
    \arg MEAS_DIFF_V - measure differential voltage
    \return void
    \see Detailed description in getMeasData()
    \par Example
   */ 
   //##ModelId=40BE569F02F7
   virtual void setMeasMode(
      // Description: The measurement mode. 
      // Direction: Pass In
      // Enum: 
      //     MEAS_VOLTAGE - measure the voltage
      //     MEAS_CURRENT - measure the current
      //     MEAS_DIFF_V - measure the differential voltage
      const CSC::DMD::CSCMeasMode mode) = 0;

   /**
   Gets the measurement mode from the hardware.
    \par Synopsis cscTester->VIS()->Signal()->getMeasMode()
    \return CSCMeasMode 
    \arg MEAS_VOLTAGE - measure the voltage.
    \arg MEAS_CURRENT - measure the current.
    \arg MEAS_DIFF_V - measure the differential voltage. 
    \pre 
    \par Example 
     CSCMeasMode mode = cscTester->VIS()->Signal("Vcc")->getMeasMode(); 
    */ 
   //##ModelId=40BE794402F9
   virtual CSC::DMD::CSCMeasMode getMeasMode() = 0;

   /**
    Writes to the hardware the specified differential voltage measurement range
    for the specified signal or signal group.
    \par Synopsis cscTester->VIS()->Signal()->setDiffVMeasRange(const double range)
    \param[in] range Differential voltage measurement range 
    \arg UNIT Volts
    \arg Valid Ranges:  20mV, 200mV, 2V, 5V
    \n CONDITION If the specified range is none of the above, the value is set to the higher of the two closest settings.
    \n For example, if the range parameter is 25mV, the 200mV range will be set.
    \n CONDITION If the specified range is greater than 5V, the error is issued.
    \return void
    \see Detailed example in getMeasData Example 2
   */ 
   //##ModelId=40BE79F000C4
   virtual void setDiffVMeasRange(
      // Description: The differential voltage range. The valid ranges are
      // 20mV, 200mV, 2V and 5V.
      // Direction: Pass In
      // 
      // Unit: Volts
      const double range) = 0;

   /**
      Reads back the differential voltage measurement range value from the hardware for the 
      specified signal or signal group of the first active site. If a signal group is specified, 
      the first signal element of the first active site in the group is used. 
      \par Synopsis cscTester->VIS()->Signal()->getDiffVMeasRange()
      \return double - the programmed differential voltage measurement range value 
      \see setDiffVMeasRange()
    */ 
   //##ModelId=40BE7B7D011B
   virtual double getDiffVMeasRange() = 0;

   /**
    Writes to the hardware the specified number of samples for ADC measurements for the specified signal or signal group.
    \par Synopsis cscTester->VIS()->Signal()->setMeasSampleCount(const unsigned int numberOfSamples, const CSCSampleMode sampleMode)
    \param[in] numberOfSamples Number of samples
    \arg MIN 1
    \arg MAX 65535 - for sample mode = SAMPLE_AVERAGE.
    \arg MAX 4096 - for sample mode = SAMPLE_CAPTURE
    \param[in] sampleMode - Enum.
    \arg SAMPLE_AVERAGE - get the average of the sample
    \arg SAMPLE_CAPTURE - get the individual sample data
    \return void
    \par Example 
    \code
    // For SAMPLE_AVERAGE
    cscTester->VIS()->Signal("Vcc")->setMeasSampleCount(100, SAMPLE_AVERAGE); 
    ...
    double result = cscTester->VIS()->Signal("Vcc")->getMeasData();

    // Or for SAMPLE_CAPTURE
    cscTester->VIS()->Signal("Vcc")->setMeasSampleCount(100, SAMPLE_CAPTURE);    
    ...
    vector<double> samples;
    cscTester->VIS()->Signal("Vcc")->getMeasSampleData(samples);
    \endcode
   */ 
   //##ModelId=40BE7C14012A
   virtual void setMeasSampleCount(
      // Description: The number of samples
      // Direction: Pass In
      // Range:
      //       Min: 1
      //       Max: 65535 when sample mode is AVERAGE
      //            4096 when sample mode is SAMPLE
      const unsigned int numberOfSamples,
      // Description: The sample mode
      // Direction: Pass In
      // Enum: CSCSampleMode = {
      //         SAMPLE_AVERAGE,  // get get sample average
      //         SAMPLE_CAPTURE   // get individual sample data
      //       }
      const CSC::DMD::CSCSampleMode sampleMode) = 0;

   /**
      Reads back the number of samples for ADC measurements from the hardware for the specified signal or signal 
      group of the first active site. If a signal group is specified, the first signal element 
      of the first active site in the group is used.     
      \par Synopsis cscTester->VIS()->Signal()->getMeasSampleCount()
      \return unsigned int - the programmed sample count value
      \see setMeasSampleCount()
   */ 
   //##ModelId=40BE7D2C00D0
   virtual unsigned int getMeasSampleCount() = 0;

   /**
    Writes to the hardware the number of periods to measure for ADC measurements for the specified signal or signal group.
    The ADC does as many measurements as required to cover the specified number of periods. The result is an average
    of the measured values. The period is defined by the setMeasFrequency() function.
    The default is set to 60Hz, which means a period lasts about 16.67ms.
    (The right hand side of "LineFreq" in $DMD/sys/dmd.env file defines line frequency in Hz.) 
    Based on the number of periods, this function changes the measurement count and the frequency to the required values.
    It gives users an alternate way to do a measurement, instead of specifying the sample count.
    Number of samples for one period = (1/line frequency) * sample frequency.
    For example, when sample frequency is set to 100kHz, and setMeasPeriodic(1) is invoked, the sample count will be
    1667 samples at 60Hz or 2000 samples at 50Hz.

    \par Synopsis cscTester->VIS()->Signal()->setMeasPeriodic(const unsigned int periodic)
    \param[in] periodic Number of periods
    \arg MIN 1
    \arg MAX 26
    \return void
    \see setMeasFrequency()
   */ 
   //##ModelId=40BE7D77027C
   virtual void setMeasPeriodic(
      // Description: The number of periods.
      // Direction: Pass In
      // Range:
      //       Min: 1
      //       Max: 26
      const unsigned int periodic) = 0;

   /**
      Reads back the number of periods to measure from the hardware for the 
      specified signal or signal group of the first active site. If a signal group is specified, 
      the first signal element of the first active site in the group is used. 
      \par Synopsis cscTester->VIS()->Signal()->getMeasPeriodic()
      \return unsigned int - the programmed number of periods to measure
      \see setMeasPeriodic()
   */ 
   //##ModelId=40BE7F0E03B3
   virtual unsigned int getMeasPeriodic() = 0;

   /**
    Writes to the hardware the specified delay time before a measurement starts after the ADC has been triggered
    for the specified signal or signal group.
    \par Synopsis cscTester->VIS()->Signal()->setMeasDelay(const double delayTime)
    \param[in] delayTime Delay time
    \arg Units: Seconds
    \arg MIN 0s
    \arg MAX 6.7s
    \arg RESOLUTION 100ns
    \return void
    \see Detailed description in getMeasData()
    */ 
   //##ModelId=40BE8102005A
   virtual void setMeasDelay(
      // The delay time
      // Direction: Pass In
      // Units: Seconds
      // Min: 0s
      // Max: 6.7s
      // Resolution: 100ns
      //  
      //  
      const double delayTime) = 0;

   /**
      Reads back the delay time for ADC measurements from the hardware for the specified signal or signal 
      group of the first active site. If a signal group is specified, the first signal element 
      of the first active site in the group is used.      
      \par Synopsis cscTester->VIS()->Signal()->getMeasDelay()
      \return double - the programmed delay value
      \arg UNIT Seconds 
      \see setMeasDelay()
   */ 
   //##ModelId=40BE82F0005C
   virtual double getMeasDelay() = 0;

   /**
      Writes to the hardware the measurement frequency for ADC measurements for the specified signal or signal group.
      Determines the interval for measurement samples whether using setMeasSampleCount() or setMeasPeriodic().
      \par Synopsis cscTester->VIS()->Signal()->setMeasFrequency(const double frequency)
      \param[in] frequency Measurement frequency
      \arg UNIT Hz
      \arg MIN 1Hz
      \arg MAX 250kHz (10us interval)
      \arg RESOLUTION 50MHz (20ns)
      \return void
      \see Detailed description in getMeasData()
    */ 
   //##ModelId=40BE836F01D0
   virtual void setMeasFrequency(
      // The measurement frequency
      // Direction: Pass In
      // Unit: Hz
      // Range:
      //       Min: 1Hz
      //       Max: 250kHz (10us interval)
      //       Resolution: 50MHz (20ns)
      const double frequency) = 0;

   /**
      Reads back the measurement frequency for ADC measurements from the hardware for the specified signal or signal 
      group of the first active site. If a signal group is specified, the first signal element 
      of the first active site in the group is used.       
      \par Synopsis cscTester->VIS()->Signal()->getMeasFrequency()
      \return double - the programmed measurement frequency value
      \arg UNIT Hz
      \see setMeasFrequency()
   */ 
   //##ModelId=40BE853F0309
   virtual double getMeasFrequency() = 0;

   /**
   Sets the high limit for a VIS test for the specified signal or signal group.
   If the measured result is greater than the high limit, the VIS test fails.
   \par Synopsis cscTester->VIS()->Signal()->setLimitHi(const double limit)
   \param[in] limit High limit
   \arg UNIT Amp/Volt depending on the measurment mode (MEAS_CURRENT or MEAS_VOLTAGE)
   \return void
   \par Example 
   \code
      // VIS16 Measure Current Test
      double negIClamp = -VIS16_IRANGE_300MA;
      double forceV = 20.0;
      double vRange = VIS16_VFORCE_RANGE_20V;
      double iLoad = 64; // 64 Ohms
      
      // Set the limits
      double limitLo, limitHi;
      limitHi = forceV / iLoad + (forceV / iLoad) * 0.2;
      limitLo = forceV / iLoad - (forceV / iLoad) * 0.2;

      // Get the signal access
      CSCVISPerSignalInterface *visSig;
      visSig = cscTester->VIS()->Signal("visSigX");

      // Setup the signal
      visSig->setVoltage(forceV, vRange);
      visSig->setCurrent(VIS16_IRANGE_300MA, VIS16_IRANGE_300MA); 
      visSig->setOGateLo(GATE_ON);
      visSig->setOGateHi(GATE_ON);
      visSig->gateOn(); 
      
      // Setup the measurement
      visSig->setLimitHi(limitHi);
      visSig->setLimitLo(limitLo);
      visSig->setMeasMode(MEAS_CURRENT);
      visSig->setMeasSampleCount(10, SAMPLE_AVERAGE);
      visSig->setMeasFrequency(20000); // 20 KHz.
      visSig->setMeasFilter(VIS16_SLOW_FILTER); // 5 kHz
      visSig->setMeasDelay(.004); // 4 msec.

      // Execute the VIS test
      cscExec->Test()->vis("visSigX");
      if (cscExec->Test()->getResult() == FAIL) {
         cscExec->Bin()->set("FAIL_VIS", STOP);
	 cout << "visSigX VIS Test Failed" << endl;
      }

      // Shutdown
      visSig->setVoltage(0.0, vRange);
      visSig->setOGateHi(GATE_OFF);
      visSig->setOGateLo(GATE_OFF);
      visSig->gateOff();
      \endcode
    */ 
   //##ModelId=41E5B2B20321
   virtual void setLimitHi(
      // Description: the current limit high. All values are allowed.
      // Direction: Pass in
      // Unit: Amps
      const double limit) = 0;

   /**
      Reads back the high limit value for the specified signal or signal 
      group of the first active site. If a signal group is specified, the first signal element 
      of the first active site in the group is used.  
      \par Synopsis cscTester->VIS()->Signal()->getLimitHi()
      \return double - the programmed high limit
      \arg UNIT Amp/Volt depending on the measurment mode (MEAS_CURRENT or MEAS_VOLTAGE)
      \see setLimitHi()
   */ 
   //##ModelId=41E5B2B3003E
   virtual double getLimitHi() = 0;

   /**
      Sets the low limit for a VIS test for the specified signal or signal group.
      If the measured result is less than the low limit, the VIS test fails.
      \par Synopsis cscTester->VIS()->Signal()->setLimitLo(const double limit)
      \param[in] limit Low limit
      \arg UNIT Amp/Volt depending on the measurment mode (MEAS_CURRENT or MEAS_VOLTAGE)
      \return void
      \see Detailed example in setLimitHi()
   */ 
   //##ModelId=41E5B2B300C0
   virtual void setLimitLo(
      // Description: the low current limit. All values are allowed.
      // Direction: Pass in
      // Unit: Amps
      const double limit) = 0;

   /**
      Reads back the low limit value for the specified signal or signal 
      group of the first active site. If a signal group is specified, the first signal element 
      of the first active site in the group is used.  
      \par Synopsis cscTester->VIS()->Signal()->getLimitLo()
      \return double - the programmed low limit
      \arg UNIT Amp/Volt depending on the measurment mode (MEAS_CURRENT or MEAS_VOLTAGE)
      \see setLimitLo()
   */ 
   //##ModelId=41E5B2B301C4
   virtual double getLimitLo() = 0;

   /**
      Connects all of the force, sense and guard switches on the high and low sides of the VIS.
      \n 
      \n Note: Use the close() API to control individual swithes.
      \par Synopsis cscTester->VIS()->Signal()->connect()
      \return void
      \see close()
    */ 
   virtual void connect() = 0; 

   /**
      Disconnects all of the force, sense, and guard switches on the high and low sides of the VIS.
      \n
      \n Note: Use the open() API to control individual swithes.
      \par Synopsis cscTester->VIS()->Signal()->disconnect()
      \return void
      \see open()
   */
   virtual void disconnect() = 0;

   /**
      Reads back the connection status of the specified switch from the hardware for the specified 
      signal or signal group of the first active site. If a signal group is specified, the first 
      signal element of the first active site in the group is used.   
      \par Synopsis cscTester->VIS()->Signal()->getConnectStatus(const CSCVISConns connection)
      \param[in] connection Gate connection to read back - Enum.
      \arg VIS_HI_FORCE
      \arg VIS_HI_SENSE
      \arg VIS_HI_GUARD
      \arg VIS_LO_FORCE
      \arg VIS_LO_SENSE
      \arg VIS_BUS_FORCE
      \arg VIS_BUS_SENSE
      \arg VIS_DIFF_CHAN_SHORT
      \arg VIS_KELVIN_LINK
      \arg VIS_KELVIN_CLAMP
      \arg VIS_MODULATION
      \return CSCConnectStatus - Enum.
      \arg DISCONNECT
      \arg CONNECT
      \par Example 
      \code
      CSCConnectStatus status = cscTester->VIS()->Signal("Vcc")->getConnectStatus(VIS_HI_FORCE); 
      if (status == CONNECT)
        std::cout << "VIS_HI_FORCE is Connected" << std::endl;
      else
        std::cout << "VIS_HI_FORCE is Disconnected" << std::endl;
      \endcode
      \see close()
      \n open()
      \n connect()
      \n disconnect()
   */ 
   virtual CSC::DMD::CSCConnectStatus getConnectStatus(const CSC::DMD::CSCVISConns connection) = 0;

   /**
      Disconnect the specified relay/switch for the specified signal or signal group.
      \par Synopsis cscTester->VIS()->Signal()->open(const CSCVISConns connection)
      \param[in] connection Switch to disconnect - Enum.
      \arg VIS_HI_FORCE
      \arg VIS_HI_SENSE
      \arg VIS_HI_GUARD
      \arg VIS_LO_FORCE
      \arg VIS_LO_SENSE
      \arg VIS_BUS_FORCE
      \arg VIS_BUS_SENSE
      \arg VIS_DIFF_CHAN_SHORT
      \arg VIS_KELVIN_LINK
      \arg VIS_KELVIN_CLAMP
      \arg VIS_MODULATION
      \return void
      \par Example 
      \code 
      cscTester->VIS()->Signal("Vcc")->open(VIS_KELVIN_LINK); 
      \endcode
   */
   virtual void open(const CSC::DMD::CSCVISConns connection) = 0;

   /**
      Connects the specified relay/switch for the specified signal or signal group.
      \par Synopsis cscTester->VIS()->Signal()->close(const CSCVISConns connection)
      \param[in] connection Switch to connect - Enum.
      \arg VIS_HI_FORCE
      \arg VIS_HI_SENSE
      \arg VIS_HI_GUARD
      \arg VIS_LO_FORCE
      \arg VIS_LO_SENSE
      \arg VIS_BUS_FORCE
      \arg VIS_BUS_SENSE
      \arg VIS_DIFF_CHAN_SHORT
      \arg VIS_KELVIN_LINK
      \arg VIS_KELVIN_CLAMP
      \arg VIS_MODULATION
      \return void
      \par Example 
      \code
      cscTester->VIS()->Signal("Vcc")->close(VIS_KELVIN_LINK); 
      \endcode
   */
   virtual void close(const CSC::DMD::CSCVISConns connection) = 0;

   /**
      Writes to the hardware the specified current clamp value and current clamp range for the 
      specified signal or signal group.

      The clamp range is the same as the measure current range. The function takes a positive
      clamp value, a negative clamp value, and a current range value as input. The clamp values need
      to be within the current range. The valid current ranges are 300mA, 100mA,
      30mA, 3mA, 300uA, 3uA, and 300nA for VIS16.

      \par Synopsis cscTester->VIS()->Signal()->setCurrentBipolar(const double currentPos, const double currentNeg, const double range)
      \param[in] currentPos Positive current clamp value
      \arg CONDITION - must be within the specified range
      \arg UNIT Amps
      \param[in] currentNeg Negative current clamp value
      \arg CONDITION - must be within the specified range
      \arg UNIT Amps
      \param[in] range Current clamp range
      \arg UNIT amp
      \arg CONDITION VIS16_IRANGE_300NA (300.0nA)
      \arg MIN -300nA
      \arg MAX 300nA
      \arg RESOLUTION 9.15 pA @ 300nA range
      \arg CONDITION VIS16_IRANGE_3UA (3.0uA)
      \arg MIN -3uA
      \arg MAX 3uA
      \arg RESOLUTION 91.5 pA @ 3uA range
      \arg CONDITION VIS16_IRANGE_300UA (300.0uA)
      \arg MIN -300uA
      \arg MAX 300uA
      \arg RESOLUTION 9.15 nA @ 300uA range
      \arg CONDITION VIS16_IRANGE_3MA (3.0mA)
      \arg MIN -3mA
      \arg MAX 3mA
      \arg RESOLUTION 91.5 nA @ 3mA range
      \arg CONDITION VIS16_IRANGE_30MA (30.0mA)
      \arg MIN -30mA
      \arg MAX 30mA
      \arg RESOLUTION 915 nA @ 30mA range
      \arg CONDITION VIS16_IRANGE_100MA (100.0mA)
      \arg MIN -100mA
      \arg MAX 100mA
      \arg RESOLUTION 9.15 uA @ 100mA range
      \arg CONDITION VIS16_IRANGE_300MA (300.0mA)
      \arg MIN -300mA
      \arg MAX 300mA
      \arg RESOLUTION 9.15 uA @ 300mA range
      \return void
      \pre Default Conditions: currentPos and currentNeg = 0 at SOT. Iclamp range = 300uA after Load.
      \par Example 
      \code
      double iClampVal = 1.0e-6;
      cscTester->VIS()->Signal("Vcc")->setCurrentBipolar(iClampVal/2.0, -iClampVal, VIS16_IRANGE_3UA);
      \endcode
   */ 
   virtual void setCurrentBipolar(const double currentPos, const double currentNeg, const double range) = 0;

   /**
      Resets all the alarm status values to zero for the specified signal or signal group.
      \par Synopsis cscTester->VIS()->Signal()->resetAlarms()
      \return void
      \see getAlarmStatus()
   */ 
   virtual void resetAlarms() = 0;

   /**
      Reads back the alarm status bits from the hardware for the specified signal or signal 
      group of the first active site. If a signal group is specified, the first signal element 
      of the first active site in the group is used.  
      \par Synopsis cscTester->VIS()->Signal()->getAlarmStatus()
      \return unsigned int - alarm bits
      \arg VIS_CURRENT_CLAMP = 0x1
      \arg VIS_VOLTAGE_CLAMP = 0x2 
      \arg VIS_TEMPERATURE_ALARM = 0x4
      \arg VIS_ADC_OVERFLOW = 0x8
      \arg VIS_ADC_UNDERFLOW = 0x10
      \par Example 
      \code
      unsigned int status = cscTester->VIS()->Signal("Vcc")->getAlarmStatus(); 
      //check current clamp alarm
      if ((status & VIS_ADC_UNDERFLOW) || (status & VIS_ADC_OVERFLOW))
        std::cout << "VIS Underflow/Overflow Alarm" << std::endl;
      if (status & VIS_CURRENT_CLAMP)
        std::cout << "VIS Current_Clamp Alarm" << std::endl;
      \endcode
      \see resetAlarms()
    */ 
   virtual unsigned int getAlarmStatus() = 0;

   /**
      Turns on or off the source voltage gate for the specified signal or signal group. 
      If the gate state is set to GATE_TIMER, the gate is set to the GATE_OFF and the gate state will be
      changed depending on the settings specified by setVGateTimer().
      \par Synopsis cscTester->VIS()->Signal()->setVGate(const CSCGateControl gate)
      \param[in] gate Source voltage gate - Enum.
      \arg GATE_ON: set gate active
      \arg GATE_OFF: set gate inactive
      \arg GATE_TIMER:  set gate inactive and turn control over the the VGateTimer
      \arg GATE_NOCHANGE: gate state remains unchanged
      \return void
      \pre Default Condition: VGate = GATE_OFF
      \see setVGateTimer()
    */ 
   virtual void setVGate(const CSC::DMD::CSCGateControl gate) = 0;

   /**
    Turns on or off the source current clamp gate for the specified signal or signal group.
    If the gate state is set to GATE_TIMER, the gate is set to the GATE_OFF and the gate state will be 
    changed depending on the settings specified by setIGateTimer().
    \par Synopsis cscTester->VIS()->Signal()->setIGate(const CSCGateControl gate)
    \param[in] gate Source voltage gate - CSCGateControl
    \arg GATE_ON: set gate active
    \arg GATE_OFF: set gate inactive
    \arg GATE_TIMER: set gate inactive and turn control over to the IGateTimer()
    \arg GATE_NOCHANGE: gate state remains unchanged
    \return void
    \pre Default Condition: IGate = GATE_OFF
    \see setIGateTimer()
    */ 
   virtual void setIGate(const CSC::DMD::CSCGateControl gate) = 0;

   /**
      Reads back the positive VIS current clamp value from the hardware for the specified signal or signal 
      group of the first active site. If a signal group is specified, the first signal element of
      the first active site in the group is used. 
      \n
      \n Note: Same as getCurrentPos()
      \par Synopsis cscTester->VIS()->Signal()->getCurrent()
      \return double - the programmed positive current clamp value 
      \arg UNIT amp
      \par Example 
      \code
      double iPos = cscTester->VIS()->Signal("Vcc")->getCurrent(); 
      \endcode
      \see setCurrent()
      \n setCurrentBipolar()
      \n getCurrentPos()
      \n getCurrentNeg()
    */ 
   virtual double getCurrent() = 0;
   
   
   // VIS16 Advanced Features
   /**
     Retrieve data from measurement memory for the first active site.
     \par Synopsis cscTester->VIS()->Signal()->getMeasData(values)
     \param[out] measData vector of double values, one entry per measurement result, read from measurement memory.
     \return void
     \par Example
     \code
     std:vector<double> myMeasValues;
     cscTester->VIS()->Signal()->getMeasData(myMeasValues);
     \endcode
   */
   virtual void getMeasData (std::vector< double > &measData) = 0;
   
   /**
     Retrieve data from measurement memory for the specified site.
     \par Synopsis cscTester->VIS()->Signal()->getMeasDataBySite(unsigned int siteNum, std::vector<double> &measData)
     \param[in] siteNum : Site to read data from
     \param[out] measData : vector of double values, one entry per measurement result, read from measurement memory.
     \return void
     \par Example
     \code
     std:vector<double> myMeasValues;
     cscTester->VIS()->Signal()->getMeasDataBySite(1, myMeasValues);
     \endcode
   */
   virtual void getMeasDataBySite (unsigned int siteNum, std::vector< double > &measData) = 0;
   
   /**
   Get the number of measurement values currently in memory for the first active site.
   This is especially useful when measurement is controlled by external signals.
   It can be used to check if measurements are complete or are still pending.
   \par Synopsis cscTester->VIS()->Signal()->getMeasDataCount()
   \return signed int - the number of measurement values in memory
   */
   virtual signed int getMeasDataCount() = 0;
   
   /**
   Get the number of measurement values currently in memory for a site.
   This is especially useful when measurement is controlled by external signals.
   It can be used to check if measurements are complete or are still pending.
   \par Synopsis cscTester->VIS()->Signal()->getMeasDataCountbySite(unsigned int siteNum)
   \param[in] siteNum : Site to read data from
   \return signed int - the number of measurement values in memory
   */
   virtual signed int getMeasDataCountBySite(unsigned int siteNum) = 0;
   
   /**
   Enable/disable automatic reset of meas/sample counter.
   This function controls whether the measurement and sample counter is to be automatically reset
   after each measurement.
   If true (default), sample memory only contains the samples of the 
   last measurement and measurement memory only contains a single value.
   If false, repeated measurements are appended to measurement memory and sample memory.
   This is most useful if measurement is started by external events, so it is possible
   to make multiple measurements and read all values after all measurements are complete.
   \par Synopsis cscTester->VIS()->Signal()->setMeasDataAutoClear(bool autoClear)
   \param[in] auto 
   \arg true Enable  automatic reset of meas/sample counter
   \arg false Disable automatic reset of meas/sample counter
   \return void
   */
   virtual void setMeasDataAutoClear(bool autoClear) = 0;
   
   /**
   Retrieve the current measurement data auto clear setting previously set with setMeasDataAutoClear().
   \par Synopsis cscTester->VIS()->Signal()->getMeasDataAutoClear()
   \return bool
   \arg true  automatic reset of meas/sample counter is enabled
   \arg false automatic reset of meas/sample counter is disabled
   */
   virtual bool getMeasDataAutoClear() = 0;
   
   /**
   Configure per channel memory allocation.\n
   There is 8Kbytes of memory available for each channel, which can be used for
   waveforms, measurements, samples and TMU events.\n
   The memory is assigned in blocks of 1Kbyte (1024 bytes). Any combination of
   memory configuration between the four memory types is possible as long as
   the total memory size does not exceed 8Kbytes.\n
   A memory type can be of size 0, in this case no memory is allocated for
   that memory type.\n
   If the total allocated memory (sum of all four memory sizes) is less than
   8Kbytes, the memory in excess will not be used.\n
   The default waveform memory allocation is 4Kbytes,
   measurement result is 1Kbyte (512 data, since each value uses 2 words),
   sample memory is 1Kbyte and the TMU memory is 2Kbytes.\n
   Note: TMU memory is not implemented, but is reserved for future use.
   \par Synopsis cscTester->VIS()->Signal()->setMemoryConfiguration(unsigned int waveMem, unsigned int measMem, unsigned int sampleMem, unsigned int tmuMem)
   \param[in] waveMem Memory allocated (in Kbyte) for generator waveforms.
   \arg 0 thru 8 representing the number of 1K blocks to allocate
   \param[in] measMem Memory allocated (in Kbyte) for measurement results.
   \arg 0 thru 8 representing the number of 1K blocks to allocate
   \param[in] sampleMem Memory allocated (in Kbyte) for measurement samples.
   \arg 0 thru 8 representing the number of 1K blocks to allocate
   \param[in] tmuMem Memory allocated (in Kbyte) for TMU timer events (not implemented)
   \arg 0 thru 8 representing the number of 1K blocks to allocate
   \return void
   \par Example
   \code
// Allocate 1Kbyte waveform memory, 6Kbytes measurement memory, 1Kbyte sample memory and zero for tmu memory
cscTester->VIS()->Signal("visSigX")->setMemoryConfiguration(1, 6, 1, 0);
   \endcode
   \see getMemoryConfiguration()
   */
   virtual void setMemoryConfiguration(unsigned int waveMem, unsigned int measMem, unsigned int sampleMem, unsigned int tmuMem) = 0;
   
   /**
   Retrieve per channel memory allocation.\n
   There is 8Kbytes of memory available for each channel, which can be used for
   waveforms, measurements, samples and TMU events.\n
   The memory is assigned in blocks of 1Kbyte (1024 bytes). Any combination of
   memory configuration between the four memory types is possible as long as
   the total memory size does not exceed 8Kbytes.\n
   A memory type can be of size 0, in this case no memory is allocated for
   that memory type.\n
   If the total allocated memory (sum of all four memory sizes) is less than
   8Kbytes, the memory in excess will not be used.\n
   The default waveform memory allocation is 4Kbytes,
   measurement result is 1Kbyte (512 data, since each value uses 2 words),
   sample memory is 1Kbyte and the TMU memory is 2Kbytes.\n
   Note: TMU memory is not implemented, but is reserved for future use.
   \par Synopsis cscTester->VIS()->Signal()->getMemoryConfiguration(unsigned int &waveMem, unsigned int &measMem, unsigned int &sampleMem, unsigned int &tmuMem)
   \param[out] waveMem Memory allocated (in Kbyte) for generator waveforms.
   \arg 0 thru 8 representing the number of 1K blocks allocated
   \param[out] measMem Memory allocated (in Kbyte) for measurement results.
   \arg 0 thru 8 representing the number of 1K blocks allocated
   \param[out] sampleMem Memory allocated (in Kbyte) for measurement samples.
   \arg 0 thru 8 representing the number of 1K blocks allocated
   \param[out] tmuMem Memory allocated (in Kbyte) for TMU timer events.
   \arg 0 thru 8 representing the number of 1K blocks allocated
   \return void
   \par Example
   \code
// Read the memory configuration
unsigned int waveMem, measMem, sampleMem, tumMem;
cscTester->VIS()->Signal("visSigX")->getMemoryConfiguration(waveMem, measMem, sampleMem, tmuMem);
std::cout << "visSigX VIS Memory Configuration: waveform="
          << waveMem << "K, measure=" << measMem << "K, sample="
          << sampleMem << "K, tmu=" << tmuMem << "K." << std::endl;
   \endcode
   \see setMemoryConfiguration()
   */
   virtual void getMemoryConfiguration(unsigned int &waveMem, unsigned int &measMem, unsigned int &sampleMem, unsigned int &tmuMem) = 0;
   
   /**
   Set voltage high comparator value.
   \param[in] range The same voltage range used with setVoltage()
   \param[in] voltage Voltage limit of voltage high comparator
   \return void
   */
   virtual void setVLimitHi(double voltage, double range) = 0;
   
   /**
   Retrieve voltage high comparator value.
   \par Synopsis cscTester->VIS()->Signal()->getVLimitHi()
   \return double voltage high comparator value.
   */
   virtual double getVLimitHi() = 0;
   
   /**
   Set voltage low comparator value.
   \par Synopsis cscTester->VIS()->Signal()->setVLimitLo(double voltage, double range)
   \param[in] range The same voltage range set with setVoltage()
   \param[in] voltage Voltage limit of voltage low comparator.
   \return void
   */
   virtual void setVLimitLo(double voltage, double range) = 0;
   
   /**
   Retrieve voltage low comparator value.
   \par Synopsis cscTester->VIS()->Signal()->getVLimitLo()
   \return double Voltage low comparator value.
   */
   virtual double getVLimitLo() = 0;
   
   /**
   Set current high comparator value.
   \par Synopsis cscTester->VIS()->Signal()->setILimitHi(double voltage, double range)
   \param[in] range The same current range set with setCurrent()
   \param[in] current limit of current high comparator
   \return void
   */
   virtual void setILimitHi(double current, double range) = 0;
   
   /**
   Retrieve current high comparator value.
   \par Synopsis cscTester->VIS()->Signal()->getILimitHi()
   \return double Current high comparator value.
   */
   virtual double getILimitHi() = 0;
   
   /**
   Set current low comparator value.
   \par Synopsis cscTester->VIS()->Signal()->setILimitLo(double voltage, double range)
   \param[in] range The same current range set with setCurrent()
   \param[in] current limit of current low comparator.
   \return void
   */
   virtual void setILimitLo(double current, double range)= 0;
   
   /**
   Retrieve current low comparator value.
   \par Synopsis cscTester->VIS()->Signal()->getILimitLo()
   \return double Current low comparator value.
   */
   virtual double getILimitLo() = 0;
   
     
   /**
   Retrieve voltage comparator status for the first active site.
   \par Synopsis cscTester->VIS()->Signal()->getVComp()
   \return CSC::DMD::CSCCompareState comparator status
   \arg CMPSTATE_H
   \arg CMPSTATE_L
   \arg CMPSTATE_Z
   */
   virtual CSC::DMD::CSCCompareState getVComp() = 0;
   
   
   /**
    Retrieve current comparator status for the first active site.
   \par Synopsis cscTester->VIS()->Signal()->getIComp()
   \return CSC::DMD::CSCCompareState comparator status
   \arg CMPSTATE_H
   \arg CMPSTATE_L
   \arg CMPSTATE_Z
   */
   virtual CSC::DMD::CSCCompareState getIComp() = 0;
   
   /**
   Retrieve voltage comparator status for the specified site.
   \par Synopsis cscTester->VIS()->Signal()->getVCompBySite(unsigned int siteNum)
   \return CSC::DMD::CSCCompareState comparator status enum.
   \arg CMPSTATE_H
   \arg CMPSTATE_L
   \arg CMPSTATE_Z
   */
   virtual CSC::DMD::CSCCompareState getVCompBySite(unsigned int siteNum) = 0;
   
   
   /**
   Retrieve current comparator status for the specified site.
   \par Synopsis cscTester->VIS()->Signal()->getICompBySite(unsigned int siteNum)
   \return CSC::DMD::CSCCompareState comparator status enum.
   \arg CMPSTATE_H
   \arg CMPSTATE_L
   \arg CMPSTATE_Z
   */
   virtual CSC::DMD::CSCCompareState getICompBySite(unsigned int siteNum) = 0;
   
   /**
   Perform open/short test to cCheck the connection to the DUT. 
   This test only detects severe problems like broken prober needles.
   \par Synopsis cscTester->VIS()->Signal()->doKelvinTest()
   \return void
   */
   virtual void doKelvinTest() = 0;
   
   /**
   Retrieve result of open/short test for the first active site.
   \par Synopsis cscTester->VIS()->Signal()->getKelvinTestData()
   \return CSC::DMD::CSCKelvinResult
   \arg KELVIN_PASSED
   \arg KELVIN_FAILED_LOW - short detected 
   \arg KELVIN_FAILED_HIGH - missing connection detected
   \arg KELVIN_FAILED - either KELVIN_FAILED_LOW or KELVIN_FAILED_HIGH
   */
   virtual CSC::DMD::CSCKelvinResult getKelvinTestData() = 0;
   
    /**
   Retrieve result of open/short test for a site.
   \par Synopsis cscTester->VIS()->Signal()->getKelvinTestDataBySite(unsigned int siteNum)
   \param[in] siteNum Site to be used for readout.
   \return CSC::DMD::CSCKelvinResult
   \arg KELVIN_PASSED
   \arg KELVIN_FAILED_LOW - short detected 
   \arg KELVIN_FAILED_HIGH - missing connection detected
   \arg KELVIN_FAILED - either KELVIN_FAILED_LOW or KELVIN_FAILED_HIGH
   */
   virtual CSC::DMD::CSCKelvinResult getKelvinTestDataBySite(unsigned int siteNum) = 0;
   
   
   /** 
       Sets the Modulation Gate state. 
       Allows signals from the generator to be added to the VIS output voltage or current
       clamps depending on the generated waveforms modulation mode (MODULATION_VOLTAGE or MODULATION_CURRENT).
       The modulation gate can be turned on or off or triggered by a timer. 
       \n There are two gates related to the generator, the modulation gate and the 
       generator gate. See: setGenerator()
       \n The generator gate controls whether the generator is running or not. 
       When the generator gate is switched on, the generator is set to the start value 
       (depends on waveform type and waveform specific setting, phaseOffset for sine etc.) 
       and starts running. When the generator is stopped the existing output voltage/current 
       is maintained. 
       \n The modulation gate controls whether the generator output is added to the VIS output
       voltage/current or not. So a running generator keeps running when the modulation gate is 
       switched off, but the generator output voltage/current is not visible on the VIS output 
       until the modulation gate is switched on again.
       \par Synopsis cscTester->VIS()->Signal()->setMGate( const CSC::DMD::CSCGateControl gate)
       \param[in] gate CSCGateControl 
       \arg GATE_ON signals from the generator are added to the output voltage or current clamps 
       \arg GATE_OFF the generator output voltage/current is no longer visible on the VIS output
       \arg GATE_TIMER passes modulation gate control to the modulation gate timer. See: setMGateTimer()
       \return void
   */
   virtual void setMGate( const CSC::DMD::CSCGateControl gate) = 0;
   
   /**
    Retrieves the modulation gate state value.
    \par Synopsis cscTester->VIS()->Signal()->getMGate()
    \return CSCGateControl
    \arg GATE_ON signals from the generator are added to the output voltage or current clamps 
    \arg GATE_OFF the generator output voltage/current is no longer visible on the VIS output
    \arg GATE_TIMER passes modulation gate control to the modulation gate timer. See: setMGateTimer()
    \arg GATE_UNCHANGED setMGate has not been called
    */
   virtual CSC::DMD::CSCGateControl getMGate() = 0;
   
   /**
   Configures the modulation gate timer.
   \par Synopsis cscTester->VIS()->Signal()->setMGateTimer(const double delay, const double duration, const CSCTimerTrigger triggerSource)
   \param[in] delay The pulse delay time
   \arg MIN 0s
   \arg MAX 6.7s
   \arg RESOLUTION 100ns
   \param[in] duration The duration time for the timer pulse
   \arg MIN 0s
   \arg MAX 6.7s
   \arg RESOLUTION 100ns
   \param[in] triggerSource The trigger source line selection
   \arg TIMER_SOFTWARE trigger by software
   \arg TIMER_RISING trigger by external trigger line on rising edge
   \arg TIMER_FALLING trigger by external trigger line on falling edge
   \arg TIMER_ANY trigger by external trigger line on rising or falling edge
   \arg TIMER_EXTERNAL = TIMER_RISING
   \arg TIMER_NOCHANGE trigger line not changed
   \return void
   \par Example
   \code
   double delay = 1.0e-3 1ms;
   double duration = 400.0e-6 400us;
   cscTester->VIS()->Signal("Vcc")->setMGateTimer(delay, duration, TIMER_SOFTWARE); 
   \endcode
    */ 
   virtual void setMGateTimer( const double delay,  const double duration, 
      const CSC::DMD::CSCTimerTrigger triggerSource) = 0;
      
   /**
   Retrieve the modulation gate timer settings.
   \par Synopsis cscTester->VIS()->Signal()->getMGateTimer(double & delay, double & duration, CSCTimerTrigger & triggerSource)
   \param[out] delay The delay time before the timer triggers
   \param[out] duration The duration time for the timer pulse
   \param[out] triggerSource The trigger source line selection
   \arg TIMER_SOFTWARE trigger by software
   \arg TIMER_RISING trigger by external trigger line on rising edge
   \arg TIMER_FALLING trigger by external trigger line on falling edge
   \arg TIMER_ANY trigger by external trigger line on rising or falling edge
   \arg TIMER_EXTERNAL = TIMER_RISING
   \arg TIMER_NOCHANGE trigger line not changed
   \return void  
   \par Example 
   \code
   double delay;
   double duration;
   CSCTimerTrigger timerTrig;
   cscTester->VIS()->Signal("Vcc")->getMGateTimer(delay, duration, timerTrig); 
   \endcode
   \see setMGateTimer()
    */ 
   virtual void getMGateTimer( double &delay, double &duration,  CSC::DMD::CSCTimerTrigger 
                                &triggerSource) = 0;
      
   /** 
   Sets the generator gate state.
   The generator gate controls whether the generator is running or not. 
   When the generator gate is switched on, the generator is set to the start value 
   (depends on waveform type and waveform specific setting, phaseOffset for sine etc.) 
   and starts running. When the generator is stopped the existing output voltage/current 
   is maintained. 
   \par Synopsis cscTester->VIS()->Signal()->setGenerator (const CSC::DMD::CSCGateControl gate)
   \param[in] gate CSCGateControl 
   \arg  GATE_ON the waveform is being generated
   \arg  GATE_OFF the output voltage/current at the time the gate is turned off is being maintained
   \arg  GATE_TIMER the output is controlled by the timer. See: setGeneratorTimer()
   */
   virtual void setGenerator (const CSC::DMD::CSCGateControl gate) = 0;
   
   /**
    Retrieves the generator gate status.
    \par Synopsis cscTester->VIS()->Signal()->getGenerator()
    \return CSCGateControl
    \arg  GATE_ON the waveform is being generated
    \arg  GATE_OFF the output voltage/current at the time the gate was turned off is being maintained
    \arg  GATE_TIMER the output is controlled by the timer. See: setGeneratorTimer()
    \arg  GATE_UNCHANGED gate remains unchanged
    */
   virtual CSC::DMD::CSCGateControl getGenerator() = 0;
   
   /**
   Sets the generator timer values.
   \par Synopsis cscTester->VIS()->Signal()->setGeneratorTimer(const double delay, const double duration, const CSCTimerTrigger triggerSource)
   \param[in] delay The pulse delay time
   \arg MIN 0s
   \arg MAX 6.7s
   \arg RESOLUTION 100ns
   \param[in] duration The duration time for the timer
   \arg MIN 0s
   \arg MAX 6.7s
   \arg RESOLUTION 100ns
   \param[in] triggerSource: The trigger source line selection
   \arg TIMER_SOFTWARE trigger by software using the trigger()
   \arg TIMER_RISING trigger by external trigger line on rising edge
   \arg TIMER_FALLING trigger by external trigger line on falling edge
   \arg TIMER_ANY trigger by external trigger line on rising or falling edge
   \arg TIMER_EXTERNAL = TIMER_RISING
   \arg TIMER_NOCHANGE trigger line not change
   \return void
   \par Example
   \code
   double delay = 1.0e-3 1ms
   double duration = 400.0e-6 400us
   cscTester->VIS()->Signal("Vcc")->setGeneratorTimer(delay, duration, TIMER_SOFTWARE); 
   \endcode
    */ 
   virtual void setGeneratorTimer (const double delay, const double duration, 
                                   const CSC::DMD::CSCTimerTrigger triggerSource) = 0;
   
   /**
   Retrieve generator timer settings.
   \par Synopsis cscTester->VIS()->Signal()->getGeneratorTimer(double & delay, double & duration, CSCTimerTrigger & triggerSource)
   \param[out] delay The delay time before the timer gets triggered
   \param[out] duration The duration time for the timer pulse
   \param[out] triggerSource The trigger source line selection.
   \arg TIMER_SOFTWARE trigger by software
   \arg TIMER_RISING trigger by external trigger line on rising edge
   \arg TIMER_FALLING trigger by external trigger line on falling edge
   \arg TIMER_ANY trigger by external trigger line on rising or falling edge
   \arg TIMER_EXTERNAL = TIMER_RISING
   \arg TIMER_NOCHANGE trigger line not change
   \return void
   \par Example
   \code
   double delay;
   double duration;
   CSCTimerTrigger timerTrig;
   cscTester->VIS()->Signal("Vcc")->getGeneratorTimer(delay, duration, timerTrig); 
   \endcode
   \see setGeneratorTimer()
    */ 
   virtual void getGeneratorTimer(double &delay, double &duration, 
                                  CSC::DMD::CSCTimerTrigger &triggerSource) = 0;


   /**
   Set the waveform to be used by the generator. The specified waveform must be previously defined.
   \par Synopsis cscTester->VIS()->Signal()->setGeneratorWaveform(const std::string& name)
   \param[in] name Name of waveform to be used.
   \n Note: The waveform used here must have already been created using one of the following API's:
   \n cscTester->VIS()->createSineWave()
   \n cscTester->VIS()->createRampWave()
   \n cscTester->VIS()->createArbitraryWave()
   \return void
   */
   virtual void setGeneratorWaveform(const std::string& name) = 0;
   
   /**
   Retrieve generator waveform name.
   \par Synopsis cscTester->VIS()->Signal()->getGeneratorWaveform()
   \return Waveform name set by setGeneratorWaveform()
   */
   virtual const std::string getGeneratorWaveform() = 0;
   
   /**
   Load arbitrary waveform data.
   The specified waveform must have a DspWaveform assigned that holds the data to be loaded.
   The amplitude for the waveform must not be explicitely set. The amplitude is taken directly from the 
   DspWaveform that is assigned to the specified VISArbitraryWave. 
   This function only loads the data, therefore setGeneratorWaveform() must be subsequently called.
   Each call to this function overwrites existing data in the waveform memory.
   If the available waveform memory is smaller than the waveform to be loaded,
   the waveform is truncated without warning. This will also happen if the memory
   configuration is changed with setMemoryConfiguration().
   \par Synopsis cscTester->VIS()->Signal()->loadWaveform(const std::string& wave)
   \param[in] wave The name of an arbitrary waveform that was already loaded in waveform memory using cscTester->VIS()->createArbitraryWave()
   \return void
   */
   virtual void loadWaveform(const std::string& wave) = 0;
   
   
   /**
   Defines the trigger input used for ADC measurements. If set to TIMER_RISING,
   TIMER_FALLING or TIMER_ANY, an external event source must be connected
   to the ADC trigger input to trigger a measurement. The trigger() command is 
   only recognized when TIMER_SOFTWARE is set, which is the default.
   \par Synopsis cscTester->VIS()->Signal()->setADCTriggerControl(CSC::DMD::CSCTimerTrigger triggerSource)
   \param[out] triggerSource The trigger source line selection.
   \arg TIMER_SOFTWARE trigger by software (default)
   \arg TIMER_RISING trigger by external trigger line on rising edge
   \arg TIMER_FALLING trigger by external trigger line on falling edge
   \arg TIMER_ANY trigger by external trigger line on rising or falling edge
   \arg TIMER_EXTERNAL = TIMER_RISING
   */
   virtual void setADCTriggerControl(CSC::DMD::CSCTimerTrigger triggerSource) = 0;
   
   /**
   Retrieve the trigger control setting.
   \par Synopsis cscTester->VIS()->Signal()->getADCTriggerControl()
   \return CSCTimerTrigger - the trigger source line selection
   \arg TIMER_SOFTWARE  (default)
   \arg TIMER_RISING trigger by external trigger line on rising edge
   \arg TIMER_FALLING trigger by external trigger line on falling edge
   \arg TIMER_ANY trigger by external trigger line on rising or falling edge
   \arg TIMER_EXTERNAL = TIMER_RISING
   **************************************************************************/
   virtual CSC::DMD::CSCTimerTrigger getADCTriggerControl() = 0;
   
   
   /**
   Clear ADC measurement and sample memory.
   Calling this function is only necessary if setMeasDataAutoClear() is diabled.
   Otherwise sample and measurement memory is automatically cleared at the start of 
   each measurement. This function does not change the memory contents but simply
   resets the pointer that holds the current position for storing sample and measurement
   data to 0. Therefore the sample measurement memory content is overwritten during the 
   next measurement.
   \par Synopsis cscTester->VIS()->Signal()->clearMeasSampleData()
   \return void
   **************************************************************************/
   virtual void clearMeasSampleData() = 0;

   /**
   Retrieve the total number of samples in the sample RAM for the first active site.
   In the case of multiple measurement samples in the sample RAM memory 
   (getMeasDataAutoClear() is false), the total number of samples of all measurements is returned.
   \par Synopsis cscTester->VIS()->Signal()->getMeasSampleDataCount()
   \return total number of samples of all measurements in the sample RAM
   **************************************************************************/
   virtual signed int getMeasSampleDataCount() = 0;

   /**
   Retrieve the total number of samples in the sample RAM for the specified site.
   In the case of multiple measurement samples in the sample RAM memory 
   (getMeasDataAutoClear() is false), the total number of samples of all measurements is returned.
   \par Synopsis cscTester->VIS()->Signal()->getMeasSampleDataCountBySite()
   \param[in] siteNum Site to be used for readout.
   \return total number of samples of all measurements in the sample RAM for the specified site
   **************************************************************************/
   virtual signed int getMeasSampleDataCountBySite(unsigned int siteNum) = 0;
};



#endif /* INCLUDE_RTOM_CSCVISPERSIGNALINTERFACE_H_HEADER_INCLUDED_BF3EFA5C */

