#ifndef INCLUDE_SHMOOENGINE_CSCSHMOOTEST_H_HEADER_INCLUDED_BFA7449E
#define INCLUDE_SHMOOENGINE_CSCSHMOOTEST_H_HEADER_INCLUDED_BFA7449E
#include "CscDmdApi.h"
#include <string>

// The base class for all test methods.
class CSCShmooTestMethod
{
  public:
    // set the test name.
    void setTestName(
        // Direction: IN.
        // The test name.FunctionalTest, PinPmuTest, DPSTest, PinPmuMeas, DPSMeas, ADCMeas
        std::string &name)
    {
	    m_testName = name;
    }

    // get test name.
    std::string getTestName() const
    {
	    return m_testName;
    }

    // set test type
    void setTestType(
        // Direction: IN.
	// The test method type.
        // Enum:
	//    FUNC_TEST - return the PASS/FAIL for the functional test method.
        //    PINPMU_TEST - return PASS/FAIL pin pmu test.
        //    DPS_TEST - return PASS/FAIL dps test.
        //    PINPMU_MEAS - return double measure value for pin pmu.
	//    DPS_MEAS - return double measure value for dps.
        //    ADC_MEAS - return double measure value for ADC.
	//    USER_TEST - user defined the test that returns PASS/FAIL.
	//    USER_MEASURE - user defined measure test that return double value.
        CSC::DMD::CSCShmooTestMethods type)
    {
	    m_testType = type;
    }

    // return the test type. It can be func, dps, pinPmu or user defined test routine.
  
    CSC::DMD::CSCShmooTestMethods getTestType() const 
    {
	    return m_testType;
    }

    void setTestMethodData(void *data) { m_testMethod = data; }

    void * getTestMethodData() { return m_testMethod; }

    void setSignalName(const std::string &signalName) { m_signalName = signalName; }

    std::string getSignalName() const { return m_signalName; }


    CSCShmooTestMethod();

	CSCShmooTestMethod(const std::string &name) { m_testName = name; }

	virtual void begin() {}
    virtual CSC::DMD::CSCControlFlags test() { return CSC::DMD::PASS; }
    virtual double measure() { return 0;}
	virtual void end() {}

    virtual ~CSCShmooTestMethod() {}
  private:
    std::string m_testName;
    CSC::DMD::CSCShmooTestMethods m_testType;
    void *m_testMethod;

    std::string m_signalName;

};



#endif /* INCLUDE_SHMOOENGINE_CSCSHMOOTEST_H_HEADER_INCLUDED_BFA7449E */
