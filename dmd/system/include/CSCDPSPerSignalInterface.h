//*******************************************************************
//
// Revision Information:
//
//*******************************************************************
//
//	$Workfile: CSCDPSPerSignalInterface.h $
//
//-------------------------------------------------------------------
//
// Copyright (C) 2003 Credence Systems Corporation
//
// Version: 1.0
// 
// Date: Nov 12, 2003
//
// Author: Regine Tai
//
// History:
//
// 11/12/03 RT: Created.
//
//-------------------------------------------------------------------
#ifndef INCLUDE_RTOM_CSCDPSPERSIGNALINTERFACE_H_HEADER_INCLUDED_C04E5778
#define INCLUDE_RTOM_CSCDPSPERSIGNALINTERFACE_H_HEADER_INCLUDED_C04E5778

#include "CscDmdApi.h"
/**
 CSCDPSPerSignalInterface is the abstract class with which the user can 
 access the DPS information represented in the test program.
 This class documents the contract between the user and the system for
 DPS access.
*/ 
//##ModelId=3FB17060024E
class CSCDPSPerSignalInterface
{
 public:
     virtual ~CSCDPSPerSignalInterface() {}

   /**
    Connects the DPS circuitry to the DUT for the specified signal or signal group.
    If a signal group is specified, all member signals in the group will be connected. 
    \n
    \n Note: Before using this function, ensure that the voltage, measure current range, 
    and current clamps are set up properly.
    \par Synopsis cscTester->DPS()->Signal()->connect()
    \return void
    \par Example 
    \code
    // Set DPS to force 5V @ 1mA Max.
    cscTester->DPS()->Signal("Vdd")->setIClamp(1.0e-3, DPS16_ICLAMP_RANGE);
    cscTester->DPS()->Signal("Vdd")->setVForce(5.0, DPS16_VFORCE_MAX);
    cscTester->DPS()->Signal("Vdd")->setIRange(200e-3); // if measuring current
    cscTester->DPS()->Signal("Vdd")->connect(); 
    cscUtil->wait(2.0e-3);
    \endcode
    */
   //##ModelId=3FB17426024C
     virtual void connect() = 0;
   /**
      Reads back the Connect/Disconnect status of the DPS for the specified signal or signal group
      on the first active site. If a signal group is specified, the first signal element of the 
      first active site is used to get the status.
      \par Synopsis cscTester->DPS()->Signal()->getConnectStatus()
      \return CSCConnectStatus -  Enum:
      \arg CONNECT The DPS is connected to the signal
      \arg DISCONNECT The DPS is disconnected from the signal
      \par Example 
      \code
      CSCConnectStatus conStatus = cscTester->DPS()->Signal("Vdd")->getConnectStatus(); 
      \endcode
      \see connect();
      \n disconnect()
   */
   //##ModelId=403F99C9007D
   virtual CSC::DMD::CSCConnectStatus getConnectStatus() = 0;

   /**
    Disconnects the DPS circuitry from the DUT for the specified signal or signal group.
    If a signal group is specified, all member signals in the group will be disconnected. 
    \n
    \n Note: At the Start Of Test/End Of Test, all the DPSs are disconnected and VForce is set to zero.
    \par Synopsis cscTester->DPS()->Signal()->disconnect()
    \return void
    \par Example 
    \code
    cscTester->DPS()->Signal("Vdd")->setVForce(0.0, DPS_VFORCE_RANGE);
    cscTester->DPS()->Signal("Vdd")->disconnect(); 
    \endcode
    \see connect();
    */
   //##ModelId=3FB174350239
   virtual void disconnect() = 0;


   /**
      Writes to the hardware the specified DPS force voltage value for the 
      specified signal or signal group.
      \n
      \n Note: After connecting the DPS to force a voltage, there is delay required to allow the voltage
      level to become stablized. The hardware slew rate is 1V/100us. For example, the ramping time 
      is 200us when forcing 2V. An additional delay of 500us is recommended after the ramping,
      so the total settling time would be 700us. The required delay may vary depending on the 
      specific device. 
      \par Synopsis cscTester->DPS()->Signal()->setVForce(const double vForce, const double range)
      \param[in] vForce: The force voltage value to set
      \arg UNIT volt
      \arg CONDITION - must be within the specified range
      \param[in] range: voltage force range. The value must be 6.0 for the DPS16.
      \arg UNIT volt
      \arg CONDITION DPS16_VFORCE_MAX (6.0)
      \arg MIN 0.0V
      \arg MAX 6.0V
      \return void
      \pre Default Conditions: force voltage value is set to 0.0V at SOT
      \par Example
      \code
      // Set DPS to force 5V @ 3mA Max.
      cscTester->DPS()->Signal("Vdd")->setIClamp(3.0e-3, DPS16_ICLAMP_RANGE);
      cscTester->DPS()->Signal("Vdd")->setVForce(5.0, DPS16_VFORCE_MAX);
      cscTester->DPS()->Signal("Vdd")->connect(); 
      cscUtil->wait(2.0e-3);
      \endcode
   */ 
   //##ModelId=3FB1743D00A0
   virtual void setVForce(
      // Description: The voltage force value.
      // Direction: Pass In
      // Unit: Volts
      // Range: 
      //     Min: 0 v
      //     Max: 6 v
      //      
      const double vForce,
      // Description: voltage force range. The value must be 6.0 for the DPS16.
      // Unit: Volts
      const double range) = 0;

   /**
      Reads back the DPS force voltage value from the hardware for the specified signal or signal 
      group of the first active site. If a signal group is specified, the first signal element 
      of the first active site in the group is used.  
      \par Synopsis cscTester->DPS()->Signal()->getVForce()
      \return double - the programmed force voltage value 
      \arg UNIT volt 
      \par Example 
      \code
      double vForce = cscTester->DPS()->Signal("Vdd")->getVForce();
      \endcode
      \see setVForce()
   */
   //##ModelId=3FB1745B037F
   virtual double getVForce() = 0;

   /**
      Reads back the DPS force voltage range value from the hardware for the specified signal 
      or signal group of the first active site. If a signal group is specified, the first signal 
      element of the first active site in the group is used.
      \n
      \n Note: The forcing voltage range is 6V for the DPS16.
      \par Synopsis cscTester->DPS()->Signal()->getVRange()
      \return double - the programmed force voltage range
      \arg UNIT volt 
      \pre setVForce() must be called before getVRange() in order to initialize the range
      \par Example
      \code
      double value = cscTester->DPS()->Signal("Vdd")->getVRange(); 
      \endcode
      \see setVForce()
    */
   //##ModelId=407756DB03C9
   virtual double getVRange() = 0;

   /**
    Writes to the hardware the specified DPS current clamp value. 
    The clamp value can range from 10mA to 2A for single DPS mode.
    For "ganged" mode, the maximum clamp value is 2A times the number of ganged DPS's. 
    \par Synopsis cscTester->DPS()->Signal()->setIClamp(const double current, const double Irange)
    \param[in] current: The current clamp value
    \arg UNIT amp
    \arg CONDITION - must be within the specified range
    \param[in] Irange The current clamp range
    \arg UNIT amp
    \arg CONDITION DPS16_ICLAMP_RANGE (2.0)
    \arg MIN 10mA
    \arg MAX 2A
    \arg RESOLUTION 245uA
    \return void
    \pre  Default Conditions: current clamp value is 10mA at SOT 
    \par Example 
    \code
    // Set DPS to force 5V @ 3mA Max.
    cscTester->DPS()->Signal("Vdd")->setIClamp(3.0e-3, DPS16_ICLAMP_RANGE);
    cscTester->DPS()->Signal("Vdd")->setVForce(5.0, DPS16_VFORCE_MAX);
    cscTester->DPS()->Signal("Vdd")->connect(); 
    cscUtil->wait(2.0e-3);
    \endcode
   */ 
   //##ModelId=3FB1746401B5
   virtual void setIClamp(
      // Description: The current clamp value.
      // Direction: Pass In
      // Unit: Amps
      // Range:
      //     Min: 245uA
      //     Max: 2A
      //     Resolution: 245uA
      const double current,
      // Description: The current clamp range. The range is 2A for DPS16.
      // Direction: Pass In
      // Unit: Amps
      const double Irange) = 0;

   /**
      Reads back the DPS current clamp value from the hardware for the specified signal or signal 
      group of the first active site. If a signal group is specified, the first signal element of
      the first active site in the group is used. 
      \par Synopsis cscTester->DPS()->Signal()->getIClamp()
      \return double - the programmed current clamp value 
      \arg UNIT amp
      \par Example 
      \code
      double Iclamp = cscTester->DPS()->Signal("Vdd")->getIClamp(); 
      \endcode
   */ 
   //##ModelId=3FB17475021E
   virtual double getIClamp() = 0;

   /**
      Reads back the DPS current clamp range value from the hardware for the specified signal or signal 
      group of the first active site. If a signal group is specified, the first signal element of
      the first active site in the group is used. 
      \par Synopsis cscTester->DPS()->Signal()->getIClampRange()
      \return double - the programmed current range
      \arg UNIT amp
      \par Example 
      \code
      double value = cscTester->DPS()->Signal("Vdd")->getIClampRange(); 
      \endcode
   */ 
   //##ModelId=407756DC003B
   virtual double getIClampRange() = 0;

   /**
      Sets the range for making a DPS current measurement.
      \par Synopsis cscTester->DPS()->Signal()->setIRange(const double current)
      \param[in] current - the current measure range to set
      \arg UNIT amp
      \arg UNIT amp
      \arg CONDITION DPS16_IRANGE_200UA (200.0e-6)
      \arg MIN -200.0e-6
      \arg MAX +200.0e-6
      \arg CONDITION DPS16_IRANGE_2MA (2.0e-3)
      \arg MIN -2.0e-3
      \arg MAX +2.0e-3
      \arg CONDITION DPS16_IRANGE_200MA (200.0e-3)
      \arg MIN -200.0e-3
      \arg MAX +200.0e-3
      \arg CONDITION DPS16_IRANGE_2A (2.0)
      \arg MIN -2.0
      \arg MAX +2.0
      \return void 
      \pre  The default current measure range is 2mA at SOT/EOT. 
      \see Detailed example in measure()
   */
   //##ModelId=3FB174860273
   virtual void setIRange(
      // Description: The current measure range. The range can be 2A, 200mA,
      // 2mA or 200uA.
      // Direction: Pass in
      // Unit: Amps
      const double current) = 0;

   /**
      Reads back the DPS measure current range value from the hardware for the specified signal or 
      signal group of the first active site. If a signal group is specified, the first signal element
      of the first active site in the group is used. 
      \par Synopsis cscTester->DPS()->Signal()->getIRange()
      \return double - the programmed measure current range
      \arg UNIT amp
      \par Example
      \code
      double iRange =cscTester->DPS()->Signal("Vdd")->getIRange(); 
      \endcode
      \see setIRange()
   */ 
   //##ModelId=3FB1749102F1
   virtual double getIRange() = 0;

   /**
      Selects the measure filter time constant. The output
      settling time effect for the fast filter can be derived using a single
      pole filter time constant of 15 us. The slow filter can be derived using
      a single pole filter time constant of 80 us for the DPS16: 
   
      Vout (t) = Vfinal (1 - (-t)/eRC)
   
      Increasing the number of samples used in each measurement can reduce the
      fluctuation of measurement results due to excessive noise. The filter
      can be used for Iddq test or Idd dynamic test to reduce the current draw
      noises. It is suggested that you use the fast filter with 15us for the Iddq
      test and the slow filter with 80us for the Idd dynamic test. See the
      table below.
   
      \arg Fast   (15us) -	For Iddq test or with measure current range at 200uA or 2mA. 
      \arg Medium (80us) - 	For Idd dynamic test or with measure range at 200mA or full range.
   
      \par Synopsis cscTester->DPS()->Signal()->setMeasFilter(const double time)
      \param[in] time: The filter time can be 15us, 80us, or 270us.
      \arg UNIT seconds
      \arg CONDITION DPS16_FAST_FILTER (15.0e-6)
      \arg CONDITION DPS16_MED_FILTER (80.0e-6)
      \arg CONDITION DPS16_SLOW_FILTER (270.0e-6)
      \return void
      \pre  Default Conditions: initial measure filter time is set to 80us
      \see Detailed example in measure()
   */ 
   //##ModelId=3FB174990202
   virtual void setMeasFilter(
      // Description: The filter time can be 15us, 80us.
      // Direction: Pass in
      // Unit: Seconds
      const double time) = 0;

   /**
      Reads back the DPS measure filter value from the hardware for the specified signal or 
      signal group of the first active site. If a signal group is specified, the first signal element
      of the first active site in the group is used. 
      \par Synopsis cscTester->DPS()->Signal()->getMeasFilter()
      \return double - the programmed measure filter value
      \arg UNIT seconds
      \par Example 
      \code
      double filter = cscTester->DPS()->Signal("Vdd")->getMeasFilter(); 
      \endcode
      \see setMeasFilter()
   */ 
   //##ModelId=3FB174A901DD
   virtual double getMeasFilter() = 0;

   /**
      Sets the ADC measurement timing information values, including the delay,
      sample interval, and the number of samples. There are eight different
      setups that can be programmed. The parameters must be setup
      prior to calling measure().
      \par Synopsis cscTester->DPS()->Signal()->setMeasParam(const unsigned int paramIndx, const double delay, const double sampleInterval, const unsigned int numOfSamples)
      \param[in] paramIndx: The parameter set index value 
      \arg UNIT integer
      \arg MIN 0
      \arg MAX 7
      \param[in] delay: The ADC measurement delay to set
      \arg UNIT seconds
      \arg MIN 10us
      \arg MAX 100ms
      \arg RESOLUTION 10us
      \arg UNIT seconds
      \param[in] sampleInterval: The ADC measurement sample interval to set
      \arg UNIT seconds
      \arg MIN 10us
      \arg MAX 100us
      \arg RESOLUTION 10us
      \arg UNIT seconds
      \param[in] numOfSamples: The ADC measurement number of samples to seg
      \arg UNIT integer
      \arg MIN 1
      \arg MAX 4095
      \return void
      \pre Default Conditions: initially, delays are set to 100us, sample intervals are set to 10us,
      and number of samples are set to 1
      \see Detailed example in measure()
   */ 
   //##ModelId=3FB174C3020D
   virtual void setMeasParam(
      // Description: The index location value can range from 0 to 7. This function allows users to
      // set up 8 different sets of ADC measurement parameters.
      // Direction: Pass in
      // Range:
      //     Min: 0
      //     Max: 7
      const unsigned int paramIndx, 
      // Description: The ADC measurement delay.
      // Direction: Pass in
      // Unit: seconds
      // Range:
      //     Min: 10us
      //     Max: 100ms
      //     Resolution: 10us
      //     Unit: seconds
                     const double delay,
      // Description: The ADC measurement sample interval.
      // Direction: Pass in
      // Unit: seconds
      // Range:
      //     Min: 10us
      //     Max: 100us
      //     Resolution: 10us
      //     Unit: seconds
                     const double sampleInterval,
      // Description: The ADC measurement number of samples.
      // Direction: Pass in
      // Range:
      //     Min: 1
      //     Max: 4095
                     const unsigned int numOfSamples) = 0;

   /**

      Reads back the DPS measurement parameter information including the delay, sample interval and
      number of samples for the specified index. If a signal group is specified, the first signal element
      of the first active site in the group is used. 
      \par Synopsis cscTester->DPS()->Signal()->getMeasParam(const unsigned int paramIndx, double & delay, double & sampleInterval, unsigned int & numOfSamples)
      \param[in] paramIndx: The parameter set index value 
      \arg UNIT integer
      \arg MIN 0
      \arg MAX 7
      \param[out] delay: The ADC measurement delay
      \arg UNIT seconds
      \param[out] sampleInterval: The ADC measurement sample interval
      \arg UNIT seconds
      \param[out] numOfSamples: The ADC measurement number of samples
      \arg UNIT integer
      \return void
      \par Example 
      \code
      double delay, sampleInterval;
      unsigned int numOfSamples;
      cscTester->DPS()->Signal("Vdd")->getMeasParam(0, delay, sampleInterval, numOfSamples); 
      \endcode
      \see setMeasParam()
   */ 
   //##ModelId=3FB5900C003C
   virtual void getMeasParam(
      // Description: The index location value can range from 0 to 7. This function allows users to
      // set up 8 different sets of ADC measurement parameters.
      // Direction: Pass in
      // Range:
      //     Min: 0
      //     Max: 7
      const unsigned int paramIndx, 
      // Description: The ADC measurement delay.
      // Direction: Pass out
      // Unit: seconds
      // Range:
      //     Min: 10us
      //     Max: 100ms
      //     Resolution: 10us
      //     Unit: seconds
      double &delay,
      // Description: The ADC measurement sample interval.
      // Direction: Pass out
      // Unit: seconds
      // Range:
      //     Min: 10us
      //     Max: 100us
      //     Resolution: 10us
      //     Unit: seconds
      double &sampleInterval,
      // Description: The ADC measurement number of samples.
      // Direction: Pass out
      // Range:
      //     Min: 1
      //     Max: 4095
      unsigned int &numOfSamples) = 0;

   /**
      Starts the ADC conversion using the values from the specified measure parameter index
      and waits for the measurement(s) to complete. If a signal group is specified, it returns 
      the measurement value for the first signal element of the first active site in the group.
      \n
      \n Note: To get the results for a signal group, use the startMeas() API in conjunction with
      calls to getMeasData() or getMeasDataBySite().
      \par Synopsis cscTester->DPS()->Signal()->measure(const unsigned int paramIndex)
      \param[in] paramIndex: The parameter set index value to use for converting the measurement
      \arg UNIT integer
      \arg MIN 0
      \arg MAX 7
      \return double - the returned measuerment value
      \arg UNIT amp/volt depending on the measure mode
      \code
      // Measure Voltage on a signal
      CSCDPSPerSignalInterface *dpsSig = cscTester->DPS()->Signal("Vdd"); 
      dpsSig->setIClamp(100e-3, DPS16_ICLAMP_RANGE); // 100mA
      // Delay = 5ms, Interval = 20us, Samples = 100
      dpsSig->setMeasParam(0, 5.0e-3, 20.0e-6, 100);
      dpsSig->setMeasMode(MEAS_VOLTAGE);
      dpsSig->setMeasVRange(4.0); 
      dpsSig->connect();
      dpsSig->setVForce(1.0, DPS_VFORCE_RANGE);
      double result = dpsSig->measure(0);
      cout << "DPS ADC Measure for Signal Vdd: " << result << " V" << endl;
      // shutdown
      dpsSig->setVForce(0.0, DPS_VFORCE_RANGE);
      dpsSig->disconnect();
      \endcode
      \code
      // Measure Current on a signal
      CSCDPSPerSignalInterface *dpsSig = cscTester->DPS()->Signal("Vdd"); 
      dpsSig->setIRange(200e-3); // 200ma measure range
      dpsSig->setMeasFilter(DPS16_MED_FILTER);
      dpsSig->setIClamp(200e-3, DPS16_ICLAMP_RANGE); // 200mA
      // Delay = 20us, Interval = 10us, Samples = 100
      dpsSig->setMeasParam(0, 20.0e-6, 20.0e-6, 100);
      dpsSig->setMeasMode(MEAS_CURRENT);
      dpsSig->connect();
      dpsSig->setVForce(50.0e-3, DPS_VFORCE_RANGE);
      double result = dpsSig->measure(0);
      cout << "DPS ADC Measure for Signal Vdd: " << result << " A" << endl;
      // shutdown
      dpsSig->setVForce(0.0, DPS_VFORCE_RANGE);
      dpsSig->disconnect();
      \endcode
      \see startMeas()
   */ 
   //##ModelId=3FB174CD01D5
   virtual double measure(
      // Description: The index location ranges from 0 to 7. It allows users to
      // select 8 different set of ADC measurement parameters to start the ADC
      // conversion.
      // Direction: Pass in
      // Range:
      //     Min: 0
      //     Max: 7
      const unsigned int paramIndex) = 0;

   // Starts the ADC conversion using a given measure parameter
   // index and waits for the measurements to be done. It then returns the measurement
   // value for the given the site number.
   // If the result is outside of the range boundary, the INVALID value (-9999.999)
   // is returned. This could happen in the Cal constant is not loaded into the
   // EEPROM properly. In that case, users may need to do a Re-Calibration.
   //virtual double measureBySite(
      // Description: The index location can range from 0 to 7. This function allows users to
      // select 8 different set of ADC measurement parameters with which to start the ADC
      // conversion.
      // Direction: Pass in
      // Range:
      //     Min: 0
      //     Max: 7
      //const unsigned int paramIndex,
      // Description: The site number depends on the job. It can range from 0 to the
      // job site count.
      // Direction: Pass in
      //const unsigned int siteNum) = 0;

   /**
      Starts the ADC conversion using the values from the specified measure parameter index
      and waits for the measurement(s) to complete. If a signal group is specified, measurements
      are made for all elements on all active sites in the group.
      \n
      \n Note: To get the results for a signal elemental signal, use the measure() API
      \par Synopsis cscTester->DPS()->Signal()->startMeas(const unsigned int paramIndex)
      \param[in] paramIndex: The parameter set index value to use for converting the measurement
      \arg UNIT integer
      \arg MIN 0
      \arg MAX 7
      \return void
      \code
      // Measure Voltage for a signal group
      CSCDPSPerSignalInterface *dpsSig = cscTester->DPS()->Signal("AllPowerSigs"); 
      dpsSig->setIClamp(100e-3, DPS16_ICLAMP_RANGE); // 100mA
      // Delay = 5ms, Interval = 20us, Samples = 100
      dpsSig->setMeasParam(0, 5.0e-3, 20.0e-6, 100);
      dpsSig->setMeasMode(MEAS_VOLTAGE);
      dpsSig->setMeasVRange(4.0);
      dpsSig->connect();
      dpsSig->setVForce(1.0, DPS_VFORCE_RANGE);
      dpsSig->startMeas(0);
      // loop through each signal in the group
      std::vector<std::string> elemNames;
      std::vector<std::string>::iterator elemItr;
      cscTester->SignalMap()->Signal("AllPowerSigs")->getMemberNames(elemNames);
      for (elemIter = elemNames.begin(); elemIter != elemNames.end(); ++elemIter)
      {
          result = cscTester->DPS()->Signal(elemIter)->getMeasData(); 
          cout << "DPS ADC Measure for Signal << *elemIter << ": " << result << " V" << endl;
      }
      // shutdown
      dpsSig->setVForce(0.0, DPS_VFORCE_RANGE);
      dpsSig->disconnect();
      \endcode
      \code
      // Measure Current on a signal group
      CSCDPSPerSignalInterface *dpsSig = cscTester->DPS()->Signal("Vdd"); 
      dpsSig->setIRange(200e-3); // 200ma measure range
      dpsSig->setMeasFilter(DPS16_MED_FILTER);
      dpsSig->setIClamp(200e-3, DPS16_ICLAMP_RANGE); // 200mA
      // Delay = 20us, Interval = 10us, Samples = 100
      dpsSig->setMeasParam(0, 20.0e-6, 20.0e-6, 100);
      dpsSig->setMeasMode(MEAS_CURRENT);
      dpsSig->connect();
      dpsSig->setVForce(50.0e-3, DPS_VFORCE_RANGE);
      dpsSig->startMeas(0);
      // loop through each signal in the group
      std::vector<std::string> elemNames;
      std::vector<std::string>::iterator elemItr;
      cscTester->SignalMap()->Signal("AllPowerSigs")->getMemberNames(elemNames);
      for (elemIter = elemNames.begin(); elemIter != elemNames.end(); ++elemIter)
      {
          result = cscTester->DPS()->Signal(elemIter)->getMeasData(); 
          cout << "DPS ADC Measure for Signal << *elemIter << ": " << result << " V" << endl;
      }
      // shutdown
      dpsSig->setVForce(0.0, DPS_VFORCE_RANGE);
      dpsSig->disconnect();
      \endcode
      \see measure()
   */ 
   //##ModelId=407756DC01D6
   virtual void startMeas(
      // Description: The index location can be 0 to 7. It allows users to
      // select 8 different set of ADC measurement parameters to start the ADC
      // conversion.
      // Direction: Pass in
      // Range:
      //     Min: 0
      //     Max: 7
      const unsigned int paramIndex) = 0;

   /**
      Returns the measurement result for the specified signal on the specified site.
      It should be called after startMeas(). 
      If the measurment mode is set to MEAS_CURRENT, the return value unit is 'amp'.
      If the measurment mode is set to MEAS_VOLTAGE, the return value unit is 'volt'.
      \par Synopsis cscTester->DPS()->Signal()->getMeasDataBySite(const unsigned int siteNum)
      \param[in] siteNum: The active site number of interest
      \return double - the measurement result
      \arg UNIT amp/volt - Depending on the measure mode
      \pre 
      \par Example 
      double data = cscTester->DPS()->Signal("Vdd")->getMeasDataBySite(0); 
      \see Detailed example in startMeas()
      \n setMeasMode()
   */ 
   //##ModelId=3FB174F002DA
   virtual double getMeasDataBySite(
      // Description: The site number is according the job. It can be 0 to the
      // site count that is the job site count.
      // Direction: Pass in
      const unsigned int siteNum) = 0;

   /**
      Returns the measurement result for the specified signal on the first active site.
      It should be called after startMeas(). 
      If the measurment mode is set to MEAS_CURRENT, the return value unit is 'amp'.
      If the measurment mode is set to MEAS_VOLTAGE, the return value unit is 'volt'.
      \par Synopsis cscTester->DPS()->Signal()->getMeasData()
      \return double - the measurement result
      \arg UNIT amp/volt - Depending on the measure mode
      \pre 
      \par Example 
      double data = cscTester->DPS()->Signal("Vdd")->getMeasData(); 
      \see Detailed example in startMeas()
      \n setMeasMode()
   */ 
   //##ModelId=40356B86032F
   virtual double getMeasData() = 0;

   /**
      Returns the over current latch status for the specified signal or signal group.
      If a signal group is specified, the first signal element in the group is used. 
      \par Synopsis cscTester->DPS()->Signal()->getOverCurrentLatchStatusBySite(const unsigned int siteNum)
      \param[in] siteNum: The active site number of interest
      \return bool - true if the test measurement triggered the over current latch 
      \par Example 
      \code
      // reset the over current latch status before a pattern burst
      cscTester->DPS()->CheckOverCurrentLatchStatus();
      \n ...
      // start a pattern burst
      cscTester->Seq()->start("Pattern1");
      ...
      // check if there is any site gets over current latch
      unsigned int siteCount = cscTester->SignalMap()->getSiteCount();		
      for (int siteNum = 0; siteNum <siteCount; siteNum++) {
          //  get over current latch status
          if (cscTester->DPS()->Signal("Vdd")->getOverCurrentLatchStatusBySite(siteNum) == true) {
	      // handle the condition
	     ...
	  }
      }
      \endcode
   */ 
   //##ModelId=3FB174FB0073
   virtual bool getOverCurrentLatchStatusBySite(
      // Description: The site number according the job. It can be 0 to the
      // site count that is the job site count.
      // Direction: Pass in
      const unsigned int siteNum) = 0;

   /**
      Returns the over current latch status for the specified signal or signal group on the first active site.
      If a signal group is specified, the first signal element on the first active site in the group is used. 
      \par Synopsis cscTester->DPS()->Signal()->getOverCurrentLatchStatus()
      \return bool - true if the test measurement triggered the over current latch 
      \par Example 
      \code
      // reset the over current latch status before a pattern burst
      cscTester->DPS()->CheckOverCurrentLatchStatus();
      \n ...
      // start a pattern burst
      cscTester->Seq()->start("Pattern1");
      ...
      if (cscTester->DPS()->Signal("Vdd")->getOverCurrentLatchStatusBySite() == true) {
	  // handle the condition
	  ...
      }
      \endcode
   */ 
   //##ModelId=40356B860389
   virtual bool getOverCurrentLatchStatus() = 0;

   /**
      The function sets the high limit for a DPS test. If the measured result is greater than the high limit, 
      the DPS test will fail.
      \par Synopsis cscTester->DPS()->Signal()->setLimitHi(const double limit)
      \param[in] limit: the high limit
      \arg UNIT amp/volt depending on the measure mode
      \return void 
      \pre  Default Condition: default Hi Limit is zero (0.0)  
      \par Example 
      \code
      // Measure Current on a signal group
      CSCDPSPerSignalInterface *dpsSig = cscTester->DPS()->Signal("Vdd"); 
      dpsSig->setIRange(200e-3); // 200ma measure range
      dpsSig->setMeasFilter(DPS16_MED_FILTER);
      dpsSig->setIClamp(200e-3, DPS16_ICLAMP_RANGE); // 200mA
      // Delay = 20us, Interval = 10us, Samples = 100
      dpsSig->setMeasParam(0, 20.0e-6, 20.0e-6, 100);
      dpsSig->setMeasMode(MEAS_CURRENT);
      dpsSig->connect();
      dpsSig->setVForce(50.0e-3, DPS_VFORCE_RANGE);

      // Set the limits for Test()
      dpsSig->setLimitHi(10e-3);
      dpsSig->setLimitLo(-10e-3);
      // Make the measurement using the parameters from index 0
      cscExec->Test()->dps("Vdd", 0);
      if (cscExec->Test()->getResult() == FAIL) {
         cscExec->Bin()->set("FAIL_DPS", STOP);
	 cout << "Vdd DPS Test Failed" << endl;
      }
      \endcode
   */ 
   //##ModelId=403BF6880204
   virtual void setLimitHi(
      const double limit) = 0;

   /**
      The function sets the low limit for a DPS test. If the measured result is less than the low limit, 
      the DPS test will fail.
      \par Synopsis cscTester->DPS()->Signal()->setLimitLo(const double lowLimit)
      \param[in] lowLimit: the low limit
      \arg UNIT amp/volt depending on the measure mode
      \return void 
      \pre  Default Condition: default Lo Limit is zero (0.0)  
      \see Detailed example in setLimitHi()
   */ 
   //##ModelId=403BF68802E0
   virtual void setLimitLo(
      const double lowLimit) = 0;

   /**
      Reads back the DPS high limit value for the specified signal or signal 
      group of the first active site. If a signal group is specified, the first signal element 
      of the first active site in the group is used.  
      \par Synopsis cscTester->DPS()->Signal()->getLimitHi()
      \return double - the programmed high limit value 
      \arg UNIT amp/volt - depending on the measure mode
      \pre  Default Condition: default Hi Limit is zero (0.0)  
      \par Example 
      \code
      double highLimit = cscTester->DPS()->Signal("Vdd")->getLimitHi(); 
      \endcode
   */ 
   //##ModelId=403BF688029A
   virtual double getLimitHi() = 0;

   /**
      Reads back the DPS low limit value for the specified signal or signal 
      group of the first active site. If a signal group is specified, the first signal element 
      of the first active site in the group is used.  
      \par Synopsis cscTester->DPS()->Signal()->getLimitLo()
      \return double - the programmed low limit value 
      \arg UNIT amp/volt - depending on the measure mode
      \pre  Default Condition: default Lo Limit is zero (0.0)  
      \par Example 
      \code
      double lowLimit = cscTester->DPS()->Signal("Vdd")->getLimitLo(); 
      \endcode
   */ 
   //##ModelId=403BF6880376
   virtual double getLimitLo() = 0;

#ifndef DOXYGEN_SHOULD_SKIP_THIS
   /**
   \concealed
   */
   // This is obsolete and 

   virtual void setILimitHi(
      const double limit) = 0;

   /**
   \concealed
   */
   // This is obsolete and concealed
   virtual double getILimitHi() = 0;

   /**
   \concealed
   */
   // This is obsolete and concealed
   virtual void setILimitLo(
      const double lowLimit) = 0;

   /**
   \concealed
   */
   // This is obsolete and concealed
   virtual double getILimitLo() = 0;
#endif // DOXYGEN_SHOULD_SKIP_THIS   
   
   /**
      Sets the measure mode which can be voltage (MEAS_VOLTAGE) or current (MEAS_CURRENT).
      When the voltage mode is specified,  the 8 volt range is automaticall set regardless of 
      which mode and measure voltage range was previously in effect before. 
      \par Synopsis void cscTester->DPS()->Signal()->setMeasMode(CSCMeasMode mode)
      \param[in] mode - the measure mode
      \arg MEAS_VOLTAGE measure voltage
      \arg MEAS_CURRENT measure current
      \return void
      \pre  Default Conditions: MEAS_CURRENT  
      \par Example 
      cscTester->DPS()->Signal("Vdd")->setMeasMode(MEAS_VOLTAGE); 
      \see Detailed example in measure()
   */ 
   virtual void setMeasMode(const CSC::DMD::CSCMeasMode mode) = 0;

   /**
      Reads back the measure mode of the DPS for the specified signal or signal group 
      on the first active site. If a signal group is specified, the first signal element of the 
      first active site is used.
      \par Synopsis cscTester->DPS()->Signal()->getMeasMode()
      \return CSCMeasMode - Enum:
      \arg MEAS_VOLTAGE measuring voltage
      \arg MEAS_CURRENT measuring current
      \par Example 
      \code
      CSCMeasMode mode = cscTester->DPS()->Signal("Vdd")->getMeasMode(); 
      \endcode
      \see setMeasMode()
   */ 
   virtual CSC::DMD::CSCMeasMode getMeasMode() = 0;

   /**
      Sets the measure voltage range clamps.
      \par Synopsis cscTester->DPS()->Signal()->setMeasVRange(double range)
      \param[in] range - the measure voltage range
      \arg UNIT volt
      \arg CONDITION DPS16_MEAS_8V_RANGE
      \arg CONDITION DPS16_MEAS_4V_RANGE
      \return void
      \pre Default Conditions: DPS16_MEAS_8V_RANGE
      \see Detailed example in startMeas()
   */ 
   virtual void setMeasVRange(const double range) = 0;

   /**
      Reads back the measure voltage range for the specified signal or signal group 
      on the first active site. If a signal group is specified, the first signal element of the 
      first active site is used.
      \par Synopsis cscTester->DPS()->Signal()->getMeasVRange()
      \return double - the measure voltage range
      \pre Default Conditions: 8.0 volts
      \par Example 
      \code
      double range = cscTester->DPS()->Signal("Vdd")->getMeasVRange(); 
      \endcode
   */ 
   virtual double getMeasVRange() = 0;

};



#endif /* INCLUDE_RTOM_CSCDPSPERSIGNALINTERFACE_H_HEADER_INCLUDED_C04E5778 */
