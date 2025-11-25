#ifndef EXEUTIL_INCLUDE_EXECOVERRIDEINTERFACE_H_HEADER_INCLUDED_C10DD046
#define EXEUTIL_INCLUDE_EXECOVERRIDEINTERFACE_H_HEADER_INCLUDED_C10DD046

#include "Tester.h"

//##ModelId=3EEF4EE60087
/**
   The CSCOverrideInterface class is used to override API test failures.
*/
class CSCOverrideInterface
{
 public:
     virtual ~CSCOverrideInterface() {}

	//##ModelId=3EEF4F1D0052
   /**
    Sets the override mode. 
    Override mode affects the cscExec->Bin()->set(binNum, STOP). 
    If override mode is on, when a test fails, the program will continue to next test.
    This is used to check test flow in both PASS and FAIL conditions.
    \par Synopsis cscExec->Override()->SetMode(const unsigned int mode)
    \param[in] mode - The override mode to set. The mode can be multiple enum or together.
    \arg FCFAIL Override the functional test fails.
    \arg DCFAIL Override the DC test fails.
    \arg ACFAIL Override the AC test fails
    \arg VFAIL Override the variable test fails
    \arg FAIL Override all fail tests.
    \arg OFF  Override is off.
    \return void
    \par Example
    \code
    // ignore DC and AC test failures and continue to run.
    cscExec->Override()->setMode(DCFAIL | ACFAIL);
    \endcode
   
   */
   virtual void setMode(const unsigned int mode) = 0;

   //##ModelId=3EEF4F340167
   /**
    Returns the override mode. 
    The override mode can be all flags. 
    \par Synopsis cscExec->Override()->GetMode()
    \return - override mode
    \code
    // see if Functional test failures are being overrided
    if (cscExec->Override()->getMode() & FCFAIL)
        std::cout << "Functional Tests Failures will be ignored" << std::endl; 
    \endcode
   */
   virtual  unsigned int getMode() = 0;

  /**  
       Sets the override flag. 
    If the flag is set to PASS, all tests will always return a PASS status.
    If the flag set to FAIL, all tests will return the actual status, PASS or FAIL.
    This is used to test flow both PASS and FAIL.
    \par Synopsis cscExec->Override()->SetFlag(const CSCControlFlags flag)
    \param[in] flag Determines the cscExec->Test()->getResult() status for all tests.
    \arg PASS - all tests will always return PASS
    \arg FAIL - tests will return the actual test result
    \par Example
    \code
    cscExec->Override()->setFlag(PASS);
    \endcode
   */
   virtual void setFlag(const CSC::DMD::CSCControlFlags flag) = 0;

   /** 
    Returns the override flag.
    \par Synopsis cscExec->Override()->getFlag()
    \return CSCCOntrolFlags 
    \arg PASS - all tests return PASS
    \arg FAIL - tests return the actual test result
    \par Example 
    \code
    if (cscExec->Override()->getFlag() == PASS)
        std::cout << "All tests will return PASS" << std::endl;
    \endcode
   */
   virtual CSC::DMD::CSCControlFlags getFlag() const = 0;

   //##ModelId=3F29A7F301D6a
   /**
    Turns off all override modes and flags.
    \par Synopsis cscExec->Override()->resetMode()
    \return void
   */
   virtual void resetMode() = 0;
       /**
	   Adds the specified test number to the override test list.
	   The test number(s) on the override test list will ignore FAIL and continue to run.
	   \par Synopsis cscExec->Override()->addTestNumber(const unsigned int testNum)
	   \param[in] testNum - test number to add to the override test list
	   \return void
	   \par Example 
	   \code
	   // Assume there are Functional tests numbering from 1 thru 5
	   cscExec->Override()->addTestNumber(1); 
	   cscExec->Override()->addTestNumber(3); 
	   ...
	   Test number 1 and 3 will ignore FAIL and continue to run.
	   \endcode
	   \see cscExec->Test()->setCurrentNumber()
	*/ 
	virtual void addTestNumber(const unsigned int testNum) = 0;

	/**
	   Remove the specified test number from the override test list.
	 \par Synopsis cscExec->Override()->removeTestNumber(const unsigned int testNum)
	 \param[in] testNum - test number to remove from the override test list
	 \return void
	 \see addTestNumber()
     
	*/ 
	virtual void removeTestNumber(const unsigned int testNum) = 0;


	/**
	   Retrieves the list of test numbers on the override test list.
	   The test number(s) on the override test list will ignore FAIL and continue to run.
	 \par Synopsis cscExec->Override()->getTestNumbers(std::vector<unsigned int>& TestNums)
	 \param[out] TestNums - Test numbers on the override test list
	 \return void
	 \par Example 
	 \code
	 std::vector<unsigned int>testNums;
	 cscExec->Override()->getTestNumbers(testNums); 
	 std::cout << " Override test numbers list:" << std::endl;
	 for (std::vector<std::string>::const_iterator pos = testNums.begin();
	     pos != testNums.end(); ++pos) {
	     std::cout << "test number = " << *pos << std::endl;
	 }
	 \endcode
	 Output:
	 \n Override test numbers list:
	 \n test number = 1
	 \n test number = 3
	*/ 
	virtual void getTestNumbers(std::vector<unsigned int>& TestNums)=0;


	/**
	   Adds the specified test name to the override test list.
	   The test name(s) on the override test list will ignore FAIL and continue to run.
	   \par Synopsis cscExec->Override()->addTestName(const std::string testName)
	   \param[in] testName- Name of the test to add to the override test list
	   \return void
	   \par Example 
	   \code
	   // Assume there are five Functional tests named FuncPat1, FuncPat2 ... FuncPat5
	   cscExec->Override()->addLogTestName(FuncPat1);
	   cscExec->Override()->addLogTestName(FuncPat2);
	   Tests named FuncPat1 and FuncPat2 will ignore FAIL and continue to run.
	   \endcode
	   \see cscExec->Test()->setCurrentName()
	*/ 
	virtual void addTestName(const std::string& testName) = 0;

	/**
	   Remove the specified test name from the override test list.
	 \par Synopsis cscExec->Override()->removeTestName(const std::string& testName)
	 \param[in] testName- Name of the test to remove from the override test list
	 \return void
	 \par Example 
	 \code
	 cscExec->Override()->removeTestName("Continuity Test"); 
	 \endcode
	 \see addTestName()
	*/ 
	virtual void removeTestName(const std::string& testName) = 0;

	/**
	   Retrieves the list of test names on the override test list.
	   The test name(s) on the override test list will ignore FAIL and continue to run.
	 \par Synopsis cscExec->Override()->getTestName(std::vector<std::string>& testNames)
	 \param[out] testNames- Test names on the override test list
	 \return void
	 \par Example 
	 \code
	 std::vector<std::string>testNames;
	 cscExec->Override()->getTestNames(testNames); 
	 std::cout << "Get Override test name list:" << std::endl;
	 for (std::vector<std::string>::const_iterator pos = testNames.begin();
	     pos != testNames.end(); ++pos) {
	     std::cout << "Test Name=" << *pos << std::endl;
	 }
	 \endcode
	 Output:
	 \n Get Override test name list:
	 \n  Test Name= Continuity Test
	 \n  Test Name= FuncTest1
	*/ 
	virtual void getTestNames(std::vector<std::string>& testNames)= 0;

};



#endif /* EXEUTIL_INCLUDE_EXECOVERRIDEINTERFACE_H_HEADER_INCLUDED_C10DD046 */
