#ifndef EXEUTIL_INCLUDE_EXECTESTINTERFACE_H_HEADER_INCLUDED_C10DD028
#define EXEUTIL_INCLUDE_EXECTESTINTERFACE_H_HEADER_INCLUDED_C10DD028

#include "Tester.h"
#include <string>

/**
 Description:
 \n The Test interface class defines the interfaces allowing users to access the Test APIs. 
 It is a pure abstract interface class which gets exposed and included in the end
 user's test program to enable access to the Test API's.
 */
class CSCTestInterface
{
 public:
     virtual ~CSCTestInterface() {}

    /**
      Sets the current test name. This test name will be applied for all tests until setCurrentName() is called again. 
      \par Synopsis cscExec->Test()->setCurrentName()
      \param[in] testName - the test name
      \return void 
      \par Example 
      \code
      cscExec->Test()->setCurrentName("Leakage Test");
      \endcode
    */
    virtual void setCurrentName(
      // Description: The passed in test name will set for following tests.
      // Direction: Pass-In
      // Unit:
      const std::string &testName) = 0;

    /**
      Gets the current test name. 
      \par Synopsis cscExec->Test()->getCurrentName()
      \return testName - the name of the current test
      \pre Default Condition: If no test name has been set, an empty string is returned.
      \par Example 
      \code
      cscExec->Test()->setCurrentName("Leakage Test");
      ...
      std::string testName = cscExec->Test()->getCurrentName();
      \endcode
      \see setCurrentName()
    */
    virtual std::string  getCurrentName() = 0;

    /**
      Sets the current test number counter. The next test will start from
      this value, and each subsequent test will increment the counter. 
      A single test number is should be associated with each individual test.
      \par Synopsis cscExec->Test()->setCurrentNumber()
      \param[in] testNum - test number
      \return void
      \pre Default Condition: The test number starts with 1 at SOT
      \par Example 
      \code
      cscExec->Test()->setCurrentNumber(100);
      \endcode
    */
    virtual void setCurrentNumber(
      // Description: the test number counter to be set.
      // Direction: Pass-In
      // Unit:
      const unsigned int testNum) = 0;

    /**
      Gets the current test number. 
      \par Synopsis cscExec->Test()->getCurrentNumber()
      \return unsigned int - the current test number setting
      \pre Default Condition: The test number starts with 1 at SOT
      \par Example 
      \code
      unsigned int testNumber = cscExec->Test()->getCurrentNumber();
      \endcode
      \see setCurrentNumber()
    */
    virtual unsigned int getCurrentNumber() = 0;

   /**
      Sets the high limit for subsequent variable tests to determine the PASS/FAIL conditions.
      \par Synopsis cscExec->Test()->setLimitHi()
      \param[in] highLimit - Specifies the maximum allowable value for a PASS indication.
      \return void
      \pre Default Condition: high limit is zero
      \see Detailed example in variable()
      \n setLimitLo()
    */
    virtual void setLimitHi(
      // Description: Specified the maximum allowable value for a PASS
      // indication.
      // Direction: Pass-In
      // Unit:
      const double highLimit) = 0;

    /**
       Reads back the test high limit value setting used to determine the PASS/FAIL conditions of a variable test.
       \par Synopsis cscExec->Test()->getLimitHi()
       \return double -  the programmed high limit value
       \pre Default Condition: high limit is zero
       \par Example 
       \code
       cscExec->Test()->setLimitHi (1.5);
       ...
       double value = cscExec->Test()->getLimitHi();
       \endcode
       \see setLimitHi()
    */
    virtual double getLimitHi() = 0;

    /**
      Sets the low limit for subsequent variable tests to determine the PASS/FAIL conditions.
      \par Synopsis cscExec->Test()->setLimitLo()
      \param[in] lowLimit - Specifies the minimum allowable value for a PASS indication.
      \return void 
      \pre Default Condition: low limit is zero
      \par Example 
      \see Detailed example in variable()
      \n setLimitHi()
     */
    virtual void setLimitLo(
      // Description: Specified the minimum allowable value for a PASS
      // indication.
      // Direction: Pass-In
      // Unit:
      const double lowLimit) = 0;

    /**
       Reads back the test low limit value setting used to determine the PASS/FAIL conditions of a variable test.
       \par Synopsis cscExec->Test()->getLimitLi()
       \return double -  the programmed low limit value
       \pre Default Condition: low limit is zero
       \par Example 
       \code
       cscExec->Test()->setLimitLi (0.5);
       ...
       double value = cscExec->Test()->getLimitLi();
       \endcode
       \see setLimitLo()
    */
    virtual double getLimitLo() = 0;

    /**
     Performs a functional test by starting the sequencer at the programmed address and waiting for it to stop.
     It also logs a functional datalog record if the applicable FCTEST datalogging flags are enabled.
     \n
     \n Note: A fail result will be stored for each site that detects a functional test failure. Use
     getResult() to access the PASS/FAIL status for each site (see example below).
     \par Synopsis cscExec->Test()->func()
     \return void
     \pre   Prerequisite: Setup for the sequencer start address, timing and DC Levels before calling this API.
     \par Example 
     \code
     cscExec->Bin()->set("PASS_BIN", CONTINUE); // setup default pass bin
     ...
     // DC Levels setup 
     cscTester->DCLevels()->Signal("busA")->setVIH(3.0V, DPIN96_VRANGE_8V);
     ...
     cscExec->Test()->setCurrentName("Pat1FuncTest");
     cscExec->Test()->setCurrentNumber(100);
     cscTester->Seq()->setStartAddress("Pat1");
     cscExec->Test()->func();

     // Loop through each active site to test for failures
     CSC_SERIAL_BLOCK_BEGIN
     if (cscExec->Test()->getResult() == FAIL) {
	  cscExec->Bin()->set("ffail_bin", STOP);
     }
     CSC_SERIAL_BLOCK_END
     \endcode
    */
    virtual void func()  = 0;

   /**
      Starts a DPS ADC conversion and waits for the measurment to complete.
      It also logs a DC datalog record if the applicable DCTEST datalogging flags are enabled.
      \n
      \n Note: Assumes that the measurement setup values for the specified signal
      or signal group have been specified in previous calls to the DPS API's.
      A fail result for each active site is stored based on the DPS High and Low Limits that
      are active when this API is called.
      \n
      \n Note: If a signal group is specified then a fail result will be stored for each site that
      detects a failure on one or more of the elemental signals in the group.
      \par Synopsis cscExec->Test()->dps(const std::string& signalName, const unsigned int paramIndex)
      \param[in] signalName : The signal or signal group name to test
      \param[in] paramIndex: The DPS parameter set index value 
      \arg UNIT integer
      \arg MIN 0
      \arg MAX 7
      \return void
      \pre   Prerequisites: DPS setup prior to calling this API
      \par Example 
      \code
      // Measure Current on a DPS signal
      CSCDPSPerSignalInterface *dpsSig = cscTester->DPS()->Signal("Vdd"); 
      dpsSig->setIRange(200e-3); // 200ma measure range
      dpsSig->setMeasFilter(DPS16_MED_FILTER);
      dpsSig->setIClamp(200e-3, DPS16_ICLAMP_RANGE); // 200mA
      // Delay = 20us, Interval = 10us, Samples = 100
      dpsSig->setMeasParam(0, 20.0e-6, 20.0e-6, 100);
      dpsSig->setMeasMode(MEAS_CURRENT);
      dpsSig->connect();
      dpsSig->setVForce(50.0e-3, DPS_VFORCE_RANGE);

      // Set the limits for Test()->dps() call
      dpsSig->setLimitHi(10e-3);
      dpsSig->setLimitLo(-10e-3);

      // Make the measurement using the parameters from index 0
      cscExec->Test()->dps("Vdd", 0);

     // Loop through each active site to test for failures
      CSC_SERIAL_BLOCK_BEGIN
      if (cscExec->Test()->getResult() == FAIL) {
         cscExec->Bin()->set("FAIL_DPS", STOP)
	 count << "Vdd DPS Test Failed" << endl;
      }
      CSC_SERIAL_BLOCK_END
      \endcode
    */
    virtual void dps(
      // Description: The signal name
      // Direction: Pass In
      const std::string &signalName,
      // Description: the measurement parameter index
      // Direction: Pass In
      const unsigned int paramIndex) = 0;

   /**
     Using the high and low limits previously specified, performs a PASS/FAIL test on the
     specified value (usually obtained from a measurement made by another function).
     It also logs a variable datalog record if the applicable VTEST datalogging flags are enabled.
     \par Synopsis cscExec->Test()->variable(const double value, const std::string &unit)
     \param[in] value : the value to be tested
     \param[in] unit : the measurement unit to be associated with the datalog record
     \arg CONDITION "A", "V", "S", "Hz", "dB" or any other string
     \return void
     \pre   Prerequisites: The High and Low limits should be set prior to calling this API.
     \par Example 
      \code
      double value;
      cscExec->Test()->setLimitHi (1.5);
      cscExec->Test()->setLimitLo (-1.5);

      // Setup the ADC Test (for example)
      ...
      value = cscTester->ADC()->get(); 

      cscExec->Test()->variable(value, "V");  
      if (cscExec->Test()->getResult() == FAIL) {
          // Fail Binning, etc.
      }
      \endcode
    */
    virtual void variable(
      // Description: Specified value to be tested
      // Direction: Pass-In
      // Unit: N/A
      const double value, 
      // Description: the unit can be "A", "V", "S", "Hz", "dB" or any other string
      // Direction: Pass-In
      // Unit: N/A
      const std::string &unit) = 0;

   /**
      Performs a Pin PMU test and waits for the measurement to complete. The test can
      be a go-nogo test where only a PASS/FAIL status is stored or it can be ADC test
      where the measurement values are also stored. In either case DC datalog records are
      created when the applicable DCTEST datalogging flags are enabled.
      \n
      \n Note: Assumes that the measurement setup values for the specified signal
      or signal group have been specified in previous calls to the PinPMU API's.
      A fail result for each active site is stored based on the PinPMU High and Low limits that
      are active when this API is called.
      \n
      \n Note: If a signal group is specified then a fail result will be stored for each site that
      detects a failure on one or more of the elemental signals in the group. Use
      getResult() to access the PASS/FAIL status for each site (see example below).
      \par Synopsis cscExec->Test()->pinPmu(const std::string& signalName, const CSCPinPmuTestType testType)
      \param[in] signalName signal or signal group name to test
      \param[in] testType - Enum:
      \arg PINPMU_GONOGO: Do a Pin PMU go-nogo test and create a datalog for each elemental 
      signal if a signal group is specified.
      \arg PINPMU_INDIVIDUAL: same as PINPMU_GONOGO
      \arg PINPMU_GANGED: Do a go-nogo test and create a signle datalog result even
      if a signal group is specified.
      \arg PINPMU_ADC: Do an ADC measurement and create a datalog for each elemental 
      signal if a signal group is specified. 
      \arg PINPMU_BOTH: Do both a go-nogo and an ADC measurement and create a datalog 
      for each elemental signal if a signal group is specified. 
      \return void
      \pre Prerequisites: Pin PMU setup prior to calling this API
      \par Example 
      \code
      // setup Pin PMU for negative contact test using IFVM Mode
      cscTester->PinPMU()->Signal("allnopower")->setForceMode(IFVM);
      cscTester->PinPMU()->Signal("allnopower")->setIForce(-100.0e-6, DPIN96_IRANGE_128UA);
      cscTester->PinPMU()->Signal("allnopower")->setVLimitHi(-0.1, DPIN96_VRANGE_8V);			
      cscTester->PinPMU()->Signal("allnopower")->setVLimitLo(-0.8, DPIN96_VRANGE_8V);
      cscTester->PinPMU()->Signal("allnopower")->setVClampHi(1.0, DPIN96_VRANGE_8V);
      cscTester->PinPMU()->Signal("allnopower")->setVClampLo(-1.0, DPIN96_VRANGE_8V);
      cscTester->PinPMU()->Signal("allnopower")->enableVClamp();

      // connect and turn on PinPMU
      cscTester->PinPMU()->Signal("allnopower")->connect();						
      cscTester->PinPMU()->Signal("allnopower")->turnOn();				
      // delay for current soak time
      cscUtil->wait(1.0 MS);
        
      // do PinPMU gonogo test 
      cscExec->Test()->pinPmu("allnopower", PINPMU_GONOGO);

      // Loop through each active site to test for failures
      CSC_SERIAL_BLOCK_BEGIN
      if (cscExec->Test()->getResult() == FAIL) {
         cscExec->Bin()->set("FAIL_PPMU", STOP)
      }
      CSC_SERIAL_BLOCK_END
      \endcode
   */
   virtual void pinPmu(
      // Description: Signal name to perform the pin pmu test.
      // Direction: Pass-In
      // Unit: N/A   
     const std::string &signalName,       
       // Description: Signal name to perform the pin pmu test.
      // Direction: Pass-In
      // Unit: N/A
      // Description: The test to be performed: PINPMU_ADC/PINPMU_GONOGO. Base
      // on CSCPinPmuTestType { PINPMU_ADC, PINPMU_GONOGO}, the value could be
      // ORed together.
      // Direction: Pass-In
      // 
      // Enum:
      //    Value:                  PINPMU_GONOGO
      //    Description:  Do pin pmu go-nogo test
      // 
      // Enum:
      //    Value:                 PINPMU_ADC
      //    Description: Do ADC measurement
      // 
      // Enum:                    
      //      Value:              PINPMU_BOTH
      //     Description:     Do both pin pmu go-nogo test and adc measurement.
      // 
      //
      const CSC::DMD::CSCPinPmuTestType testType) = 0;

    virtual void pinPmu(
      // Description: Signal name to perform the pin pmu test.
      // Direction: Pass-In
      // Unit: N/A   
     const std::string &signalName,       
      // Description: Signal name to perform the pin pmu test.
      // Direction: Pass-In
      // Unit: N/A
      // Description: The test to be performed: PINPMU_ADC/PINPMU_GONOGO. Base
      // on CSCPinPmuTestType { PINPMU_ADC, PINPMU_GONOGO}, the value could be
      // ORed together.
      // Direction: Pass-In
      // 
      // Enum:
      //    Value:                  PINPMU_GONOGO
      //    Description:  Do pin pmu go-nogo test
      // 
      // Enum:
      //    Value:                 PINPMU_ADC
      //    Description: Do ADC measurement
      // 
      // Enum:                    
      //      Value:              PINPMU_BOTH
      //     Description:     Do both pin pmu go-nogo test and adc measurement.
      // 
      //
      const CSC::DMD::CSCPinPmuTestType testType,
      // Description: enable path resistance
      // Direction: Pass-In
      const bool enable_path_resistance                ) = 0;
      
   /**
      Starts a VIS ADC conversion and waits for the measurment to complete.
      It also logs a DC datalog record if the applicable DCTEST datalogging flags are enabled.
      \n Note: Assumes that the measurement setup values for the specified signal
      or signal group have been specified in previous calls to the VIS API's.
      A fail result for each active site is stored based on the VIS High and Low Limits that
      are active when this API is called.
      \n
      \n Note: If a signal group is specified then a fail result will be stored for each site that
      detects a failure on one or more of the elemental signals in the group. Use
      getResult() to access the PASS/FAIL status for each site (see example below).
      \par Synopsis cscExec->Test()->vis(const std::string &signalName)
      \param[in] signalName : The signal or signal group name to test
      \return void
      \pre   Prerequisites: VIS setup prior to calling this API
      \par Example 
      \code
      // setup 
      CSCVISInterface *vis = cscTester->VIS()->Signal("VCC");
      vis->setCompensation(COMP_NORMAL);
      vis->setVoltage(2.0, 6.0);
      vis->setCurrent(0.2, 0.3);  
      vis->setLimitHi(0.15); 
      vis->setLimitLo(0.10); 
      vis->setMeasMode(MEAS_CURRENT); 
      vis->setMeasDelay(0); 
      vis->setMeasFilter(0);
      vis->setMeasSampleCount(3,SAMPLE_AVERAGE);
      vis->setMeasFrequency(25000); // 25kHz
      vis->setVoltageSlewRate(SLEW_NORMAL);
      vis->connect();
      vis->gateOn();
      // run vis test 
      cscExec->Test()->setCurrentName("vis test");
      cscExec->Test()->vis("Vcc"); 

      // Loop through each active site to test for failures
      CSC_SERIAL_BLOCK_BEGIN
      if (cscExec->Test()->getResult() == FAIL) {
         cscExec->Bin()->set("FAIL_VIS", STOP);
      }
      CSC_SERIAL_BLOCK_END
      \endcode
   */
    virtual void vis(
      // Description: The signal name
      // Direction: Pass In
      const std::string &signalName) = 0;

    /**
       Sets the display format for the values printed in Variable Test Datalogs only.
       \n The value format consists of:  ##.###PU
       \n Where: # = number (0-9); <b>.</b> = decimal point; P = precision (p,u,m, M ...); U = unit (V, A, HZ ...)
       \par Synopsis cscExec->Test()->setFormat(const unsigned int width, const signed int displayResolution)
       \param[in] width : the number of digits to display not including the decimal point, precision and units.
       \n Note: The ditits will be cut off from the right if the width is not big enough to show the full display resolution.
       \param[in] displayResolution : the number of digits to display to the right of the decimal point
       \arg CONDITION - only zero and negative numbers make sense
       \arg MIN -24: print 24 digits to the right of the decimal point
       \arg MAX   0: round off to the nearest integer
       \par Example
       \code
       cscExec->setFormat(6, -4);
       // For 789.123456 V, displayed value: "789.123V" (cutoff on the right because width of 6 was exceeded)
       cscExec->setFormat(6, -5);
       // For 6.234567e-3 Hz, displayed value: "6.23457mHZ" 
       cscExec->setFormat(10, -5);
       // For 6.234567e-5 A, displayed value: "    6.23457uA" (added spaces on left for width of 10)
       cscExec->setFormat(3, 0);
       // For 22.78 V, displayed value: " 23V" (rounded to nearest integer for resolution of 0)
       \endcode
    */
    virtual void setFormat(
        // Description: the minimum number of digits to display including dot and
        // precision
        // For example: if the width is 5, the display format could be X.XXX, 
        // XX.XX, XXX.X or XXXXX
        // Direction: Pass In
        const unsigned int width, 
        // Description: the display resolution in exponent of 10
        // If the display resolution is -3 which means E-3, the Least
        // Significant Digit resolution is 0.001.
        // Direction: Pass In
        const signed int displayResolution) = 0;

    /**
       Returns the display format for the variable test datalog.
       \n The value format consists of:  ##.###PU
       \n Where: # = number (0-9);  <b>.</b> = decimal point; P = precision (p,u,m, M ...); U = unit (V, A, HZ ...)
       \par Synopsis cscExec->Test()->getFormat(unsigned int &width, signed int &displayResolution)
       \param[out] width: the number of digits to display not including the decimal point, precision and units.
       \param[out] displayResolution: the number of digits to display to the right of the decimal point
       \return void
       \see Detailed example in setFormat()
    */
    virtual void getFormat(
        // Description: the minimum number of digits to display including dot and
        // precision
        // For example: if the width is 5, the display format could be X.XXX, 
        // XX.XX, XXX.X or XXXXX
        // Direction: Pass Out
        unsigned int &width, 
        // Description: the display resolution in exponent of 10
        // If the display resolution is -3 which means E-3, the Least
        // Significant Digit resolution is 0.001.
        // Direction: Pass Out
        signed int &displayResolution) = 0;

    /**
       Returns the test result (Pass or Fail) for the first active site after a test has been 
       performed using func(), pinPmu(), dps(), vis() or variable().
       \par Synopsis cscExec->Test()->getResult()
       \return CSCControlFlags Enum:
       \arg PASS - the site passed the test
       \arg FAIL - the site failed the test
       \arg OFF  - there are no active sites
       \see Detailed example in func()
    */
    virtual CSC::DMD::CSCControlFlags getResult() const = 0;

    /**
     Returns a list of the failed test sites after the last test that has been 
     performed using func(), pinPmu(), dps(), vis() or variable().
     \par Synopsis cscExec->Test()->getFailSites(std::vector<unsigned int> &siteList)
     \param[out] siteList - The failed sites list
     \return void
     \par Example
     \code
     ...
     cscExec->Test()->resetCumulativeResult(); // clear fail status'
     ...
     cscExec->Test()->func();

     std::vector<unsigned int> siteList;
     std::vector<unsigned int>::iterator siteIter;
     cscExec->Test()->getFailSites(siteList);
     if (!siteList.empty())
	 cout << "Func test failed on site(s): ";
	 for (siteIter = siteList.begin(); siteIter != siteList.end(); ++siteIter) {
	     cout << *siteIter << " " << endl;
	 }
	 cout << endl;
     }
     \endcode
     Output: Func test failed on site: 2 4 7
    */
    virtual void getFailSites(std::vector<unsigned int> &siteList) = 0;

    /**
       Returns the cumulative result status value for the first active site.
       If any test has failed on the first active site since the last call
       to resetCumulativeResult() or SOT then FAIL will be returned, otherwise PASS is returned.
       \par Synopsis cscExec->Test()->getCumulativeResult()
       \return CSCControlFlags - Enum:
       \arg PASS - there are no failures to report
       \arg FAIL - there have been failures on one or more sites
       \arg OFF  - there are no active sites
       \par Example
       \code
       ...
       cscExec->Test()->resetCumulativeResult(); // clear fail status'

       // Run DC Tests and check for failures
       ...
       cscExec->Test()->vis("Vcc"); 
       ...
       cscExec->Test()->pinPmu("mySig", PINPMU_BOTH);
       ...
       cscExec->Test()->dps("Vdd", 0);
       ...

       // Handle multi-site
       CSC_SERIAL_BLOCK_BEGIN       
       if (cscExec->Test()->getCumulativeResult() == FAIL)
       {
           cscExec->Bin()->set("dc_fail_bin", STOP);
       }
       CSC_SERIAL_BLOCK_END 

       cscExec->Test()->resetCumulativeResult(); // clear fail status

       // Run Variable Tests and check for failures
       ...
       CSC_SERIAL_BLOCK_BEGIN       
       value = cscTester->ADC()->get();
       cscExec->Test()->variable (value, V);
       ...
       value2 = cscTester->ADC()->get(); 
       cscExec->Test()->variable (value2, V);
       if (cscExec->Test()->getCumulativeResult() = FAIL)
       {
           cscExec->Bin()->set("var_fail_bin", STOP);
       }
       CSC_SERIAL_BLOCK_END
       cscExec->Test()->resetCumulativeResult(); // clear fail status

       // Run Functional Tests and check for failures
       ...
       cscExec->Test()->func();
       ...
       cscExec->Test()->func();
       ...
       cscExec->Test()->func();

       CSC_SERIAL_BLOCK_BEGIN       
       if (cscExec->Test()->getCumulativeResult() == FAIL)
       {
           cscExec->Bin()->set("func_fail_bin", STOP);
       }
       CSC_SERIAL_BLOCK_END
       \endcode
    */
    virtual CSC::DMD::CSCControlFlags getCumulativeResult() const = 0;

    /**
     Returns the cumulative list of test sites that have had any failures by performing func(), pinPmu(), dps(), vis() or variable().
     If any of these tests has failed on any active site since the last call to resetCumulativeResult() or SOT 
     then the failing site number will be added to the returned vector.
     \par Synopsis cscExec->Test()->getCumulativeFailSites(std::vector<unsigned int> &siteList)
     \param[out] siteList - The failed sites list
     \return void
     \par Example
     \code
     cscExec->Test()->resetCumulativeResult(); // clear fail status'
     ...
     cscExec->Test->func();
     ...
     cscExec->Test->dps();
     ...
     std::vector<unsigned int> siteList;
     std::vector<unsigned int>::iterator siteIter;
     cscExec->Test()->getCumulativeFailSites(siteList);
     if (!siteList.empty()) {
	  std::cout << "Some tests failed on site(s): ";
	  for (siteIter = siteList.begin(); siteIter != siteList.end(); ++siteIter) {
	    std::cout << *siteIter << " ";
	  }
	  std::cout << std::endl;
     }
     \endcode
     Output: Some tests failed on site(s): 2 5 16
    */
    virtual void getCumulativeFailSites(std::vector<unsigned int> &siteList) = 0;

    /**
       Resets the cumulative result status to PASS indication for all active sites.
       \par Synopsis cscExec->Test()->resetCumulativeResult()
       \return void
       \par Example
       \code
       cscExec->Test()->resetCumulativeResult();
       \endcode
       \see getCumulativeResult()
       \n getCumulativeFailSites()
     */
    virtual void resetCumulativeResult() = 0;

	/**
      Starts a VIS ADC conversion and waits for the measurment to complete.
      It also logs a DC datalog record if the applicable DCTEST datalogging flags are enabled.
      \n Note: Assumes that the measurement setup values for the specified signal
      or signal group have been specified in previous calls to the HDVI API's.
      A fail result for each active site is stored based on the HDVI_VIS High and Low Limits that
      are active when this API is called.
      \n
      \n Note: If a signal group is specified then a fail result will be stored for each site that
      detects a failure on one or more of the elemental signals in the group. Use
      getResult() to access the PASS/FAIL status for each site (see example below).
      \par Synopsis cscExec->Test()->hdvi(const std::string &signalName)
      \param[in] signalName : The signal or signal group name to test
      \return void
      \pre   Prerequisites: HDVI setup prior to calling this API
      \par Example 
      \code
      // setup 
      CSCHDVIVISPerSignalInterface *hdvi_vis = cscTester->HDVI()->Signal("VCC")->VIS();
	  hdvi_vis->setForceMode(VFIM);
      hdvi_vis->setVForce(2.0, 6.0);
	  hdvi_vis->setVClampHi(3, 4.0);
	  hdvi_vis->setVClampLo(-3, 4.0);
	  hdvi_vis->setVLimitHi(2.0, 6.0);
	  hdvi_vis->setVLimitLo(-2.0, 6.0);
	  hdvi_vis->setVoltageSlewRate(SLEW_NORMAL);
      // run vis test 
      cscExec->Test()->setCurrentName("hdvi test");
      cscExec->Test()->hdvi("Vcc"); 

      // Loop through each active site to test for failures
      CSC_SERIAL_BLOCK_BEGIN
      if (cscExec->Test()->getResult() == FAIL) {
         cscExec->Bin()->set("FAIL_HDVI", STOP);
      }
      CSC_SERIAL_BLOCK_END
      \endcode
   */
    virtual void hdvi(
      // Description: The signal name
      // Direction: Pass In
      const std::string &signalName) = 0;


    /**
     Enables concurrent cycle count checking. 
     Concurrent cycle counting is applicible for APG patterns requiring DSM.
     \n
     \n Note: Patterns must be compiled with "concurrent cycle counting" enabled.
     (see -CC STIL compiler switch).
     \pre Default Condition: enabled
     \par Synopsis cscExec->PatternExec(const std::string &patExecName)->enableConcurrentCycleCheck();
     \return void
     \par Example 
     \code
     cscExec->Test()->enableConcurrentCycleCheck();
     ...
     cscExec->Test()->func();   // concurrency check will be performed
     cscExec->Test()->disableConcurrentCycleCheck();
     ...
     cscExec->Test()->func();   // concurrency check will not be performed
     \endcode
    */
    virtual void enableConcurrentCycleCheck() = 0;

    /**
     Disables concurrent cycle count checking. 
     Concurrent cycle counting is applicible for APG patterns requiring DSM.
     \n
     \n Note: Patterns must be compiled with "concurrent cycle counting" enabled.
     (see -CC STIL compiler switch).
     \pre Default Condition: enabled
     \par Synopsis cscExec->PatternExec(const std::string &patExecName)->disableConcurrentCycleCheck();
     \return void
     \par Example 
     \code
     cscExec->Test()->disableConcurrentCycleCheck();
     ...
     cscExec->Test()->func();   // concurrency check will not be performed
     cscExec->Test()->enableConcurrentCycleCheck();
     ...
     cscExec->Test()->func();   // concurrency check will be performed
     \endcode
    */
    virtual void disableConcurrentCycleCheck() = 0;

    /**
     Retuns the state of concurrent cycle count checking.
     Concurrent cycle counting is applicible for APG patterns requiring DSM.
     \n
     \n Note: Patterns must be compiled with "concurrent cycle counting" enabled.
     (see -CC STIL compiler switch).
     \pre Default Condition: enabled
     \par Synopsis bool cscExec->PatternExec(const std::string &patExecName)->isConcurrentCycleCheckEnabled();
     \return bool - State of concurrent cycle counting check
     \par Example 
     \code
     if (cscExec->Test()->isConcurrentCycleCheckEnabled())
     {
         cscExec->Test()->disableConcurrentCycleCheck();
     }
     ...
     cscExec->Test()->func();   // concurrency check will not be performed
     \endcode
    */
    virtual bool isConcurrentCycleCheckEnabled() const = 0;
};	



#endif /* EXEUTIL_INCLUDE_EXECTESTINTERFACE_H_HEADER_INCLUDED_C10DD028 */

