#ifndef _STDF_DATALOG_INTERFACE_H_

#include <string>
#include <vector>

/**
 Description:
 \n The STDF Datalog interface class defines the interfaces allowing the user 
 to access the STDF Datalog APIs. 
 It is a pure abstract interface class which gets exposed and included in the end 
 user's test program to allow access to STDF Datalog APIs.
*/                       
class CSCSTDFDatalogInterface
{
public:
    virtual ~CSCSTDFDatalogInterface() {}

	/**
	Sets the mode of the STDF datalog. The modes can be OR'ed together to enable
	multiple datalog types.
	 \par Synopsis cscExec->Datalog()->STDF()->setMode(const unsigned int mode)
	 \param[in] mode Datalog mode
	 \arg  OFF Turns off all datalogging
	 \arg  FCPASS: Log the functional test pass only
	 \arg  FCFAIL: Log the functional test fail only
	 \arg  FCTEST: Log the functional test only, includes the pass and fail
	 \arg  DCPASS: Log the DC test pass only
	 \arg  DCFAIL: Log the DC test fail only
	 \arg  DCTEST: Log the DC test only, includes the pass and fail
	 \arg  DCMEAS: Log the DC measure only
	 \arg  ACPASS: Log the AC test pass only
	 \arg  ACFAIL: Log the AC test fail only
	 \arg  ACTEST: Log the AC test only, includes the pass and fail
	 \arg  ACMEAS: Log the AC measure only
	 \arg  VPASS: Log the variable test pass only
	 \arg  VFAIL: Log the variable test fail only
	 \arg  VTEST: Log the variable test only, includes the pass and fail
	 \arg  TESTS: Log all tests
	 \arg  PASS: Log all pass only
	 \arg  FAIL: Log all fail only
	 \arg  MEAS: Log all measure only
	 \arg  SOL: Log start of lot
	 \arg  SOM: Log start of map
	 \arg  SOT: Log start of test
	 \arg  EOT: Log end of test.
	 \arg  EOM: Log end of map
	 \arg  EOL: Log end of lot
	 \arg  EVENTS: Log all events
	 \arg  ALL: Log all
	 \return void
	 \pre Default Conditions: mode = OFF
	 \par Example 
	 \code
	 cscExec->Datalog()->STDF()->setMode(FCTEST|DCTEST|EVENTS); 
	 \endcode
	 \see Detailed example in getMode()
	 \n Detailed example in addLogTestNumbers()
	*/ 
	virtual void setMode(const unsigned int mode) = 0;

	/**
	   Returns the current STDF datalog mode. Use this API to retrieve the 
	   current datalog mode. The mode returned can be a combination of 
	   multiple datalog types.
	   \par Synopsis cscExec->Datalog()->STDF()->getMode()
	   \return unsigned int - enabled datalog mode(s) 
	   \par Example 
	   \code
	   cscExec->Datalog()->STDF()->setMode(FCFAIL|DCPASS|EVENTS); 
	   unsigned int mode = cscExec->Datalog()->STDF()->getMode();
	   if (mode != OFF) {
	       std::cout << "Enabled STDF Datalog Modes:" << std::endl;
	       if (mode & FCTEST)
	           std::cout << "All Functional Tests" << std::endl;
	       else if (mode & FCPASS)
	           std::cout << "Passing Functional Tests" << std::endl;
	       else if (mode & FCFAIL)
	           std::cout << "Failing Functional Tests" << std::endl;

	       if (mode & DCTEST)
	           std::cout << "All DC Tests" << std::endl;
	       else if (mode & FCPASS)
	           std::cout << "Passing DC Tests" << std::endl;
	       else if (mode & FCFAIL)
	           std::cout << "Failing DC Tests" << std::endl;

	       if (mode & EVENTS) {
	           std::cout << "All Events" << std::endl;
	       } else {
	           if (mode & SOT)
	               std::cout << "Start of Test" << std::endl;
	           if (mode & EOT)
	               std::cout << "End of Test" << std::endl;
		   ...
	       }
	   } else {
	       std::cout << "STDF Datalogs are disabled:" << std::endl;
           }
	   \endcode
	   Output:
	   \n Enabled STDF Datalog Modes:
	   \n Failing Functional Tests
	   \n Passing DC Tests
	   \n All Events
	 */ 
	virtual unsigned int getMode() const = 0;

	/**
	   Adds a single test number to the STDF datalog test filter list.
	   The datalog test filter list works in conjunction with the datalog 
	   modes. If the test mode (Functional, DC, AC, Variable: PASS/FAIL/TEST)
	   is enabled and any test number(s) and/or test name(s) associated with 
	   that mode are on the test filter list, then only those test numbers
	   and/or test names will be datalogged.
	   \par Synopsis cscExec->Datalog()->STDF()->addLogTestNumber(const unsigned int testNum)
	   \param[in] testNum Number of the test to add to the test filter list
	   \return void
	   \par Example 
	   \code
	   // Datalog Functional Tests
	   cscExec->Datalog()->RealTime()->setMode(FCTEST);
	   // Assume test numbers 2 and 4 are functional tests and that
	   // there are actually functional tests numbering from 1 thru 5
	   cscExec->Datalog()->RealTime()->addLogTestNumber(2); 
	   cscExec->Datalog()->RealTime()->addLogTestNumber(4); 
	   ...

	   STDF Records Output:
	   Site TestNo Description Status
	   ---- ------ ----------- ------
	    0        2 FuncPat2    Pass
	    1        2 FuncPat2    Pass
	    0        4 FuncPat4    Fail
	    1        4 FuncPat4    Pass
	   \endcode
	   \see setMode()
	   \n cscExec->Test()->setCurrentNumber()
	*/ 
	virtual void addLogTestNumber(const unsigned int testNum) = 0;

	/**
	   Adds a range of test numbers to the STDF datalog test filter list.
	   All tests between firstNum and lastNum are added to the filter list.
	   The datalog test filter list works in conjunction with the datalog 
	   modes. If the test mode (Functional, DC, AC, Variable: PASS/FAIL/TEST)
	   is enabled and any test number(s) and/or test name(s) associated with 
	   that mode are on the test filter list, then only those test numbers
	   and/or test names will be datalogged.
	 \par Synopsis cscExec->Datalog()->STDF()->addLogTestNumbers(const unsigned int firstNum, const unsigned int lastNum)
	   \param[in] firstNum First number in the range of tests to add to the test filter list
	   \param[in] lastNum Last number in the range of tests to add to the test filter list
	   \return void
	   \par Example 
	   \code
	   // Datalog Functional Tests
	   cscExec->Datalog()->STDF()->setMode(FCTEST);
	   // Assume test numbers 2 thru 4 are functional tests and that
	   // there are actually functional tests numbering from 1 thru 5
	   cscExec->Datalog()->STDF()->addLogTestNumbers(2, 4); 
	   ...

	   STDF Records Output:
	   Site TestNo Description Status
	   ---- ------ ----------- ------
	    0        2 FuncPat2    Pass
	    1        2 FuncPat2    Pass
	    0        3 FuncPat3    Fail
	    1        3 FuncPat3    Pass
	    0        4 FuncPat4    Fail
	    1        4 FuncPat4    Pass
	   \endcode
	   \see setMode()
	   \n cscExec->Test()->setCurrentNumber()
	*/ 
	virtual void addLogTestNumbers(const unsigned int firstNum,
	  const unsigned int lastNum) = 0;

	/**
	   Remove a single test number from the STDF datalog test filter list.
	   The datalog test filter list works in conjunction with the datalog 
	   modes. If the test mode (Functional, DC, AC, Variable: PASS/FAIL/TEST)
	   is enabled and any test number(s) and/or test name(s) associated with 
	   that mode are on the test filter list, then only those test numbers
	   and/or test names will be datalogged.
	 \par Synopsis cscExec->Datalog()->STDF()->removeLogTestNumber(const unsigned int testNum)
	 \param[in] testNum Number of the test to remove from the test filter list
	 \return void
	 \see addLogTestNumber()
	 \n setMode
	*/ 
	virtual void removeLogTestNumber(const unsigned int testNum) = 0;

	/**
	   Removes a range of test numbers from the STDF datalog test filter list.
	   All tests between firstNum and lastNum are removed from the filter list.
	   The datalog test filter list works in conjunction with the datalog 
	   modes. If the test mode (Functional, DC, AC, Variable: PASS/FAIL/TEST)
	   is enabled and any test number(s) and/or test name(s) associated with 
	   that mode are on the test filter list, then only those test numbers
	   and/or test names will be datalogged.
	 \par Synopsis cscExec->Datalog()->STDF()->removeLogTestNumbers(const unsigned int firstNum, const unsigned int lastNum)
	 \param[in] firstNum First number in the range of tests to remove from the test filter list
	 \param[in] lastNum Last number of the range of tests to remove from the test filter list
	 \return void
	 \par Example
	 \code
	 cscExec->Datalog()->STDF()->removeLogTestNumbers(200, 300);
	 \endcode
	 \see addLogTestNumbers()
	 \n setMode
	*/ 
	virtual void removeLogTestNumbers(const unsigned int firstNum,
	  const unsigned int lastNum) = 0;

	/**
	   Clears (removes) all test numbers from the STDF datalog test filter list.
	   The datalog test filter list works in conjunction with the datalog 
	   modes. If the test mode (Functional, DC, AC, Variable: PASS/FAIL/TEST)
	   is enabled and any test number(s) and/or test name(s) associated with 
	   that mode are on the test filter list, then only those test numbers
	   and/or test names will be datalogged.
	 \par Synopsis cscExec->Datalog()->STDF()->clearLogTestNumbers()
	 \return void
	 \see addLogTestNumber()
	 \n removeLogTestNumber()
	*/ 
	virtual void clearLogTestNumbers() = 0;

	/**
	Retrieves the list of test numbers on the STDF datalog test filter list.
	The test number filter list is stored as a set of ranges. If a single test is
	on the list, the first and last numbers for that test are the same. The add and
	remove APIs automatically combine and expand the ranges as they are added or
	removed. The set of ranges returned is always inclusive with no overlapping.
	 \par Synopsis cscExec->Datalog()->STDF()->getLogTestNumbers(std::vector<unsigned int>& firstNums, std::vector<unsigned int>& lastNums)
	 \param[out] firstNums Starting numbers of all the ranges
	 \param[out] lastNums Ending numbers of all the ranges
	 \return void
	 \par Example
	 \code
	 std::vector<unsigned int>firstNums;
	 std::vector<unsigned int>lastNums;
	 cscExec->Datalog()->STDF()->getLogTestNumbers(firstNums, lastNums); 
	 std::vector<unsigned int>::const_iterator firstPos;
	 std::vector<unsigned int>::const_iterator lastPos;
	 std::cout << "STDF datalog test number filter list:";
	 for (firstPos = firstNums.begin(), lastPos = lastNums.begin();
	     firstPos != firstNums.end(); ++firstPos, ++lastPos) {
	     if (*firstPos == *lastPos) {
	         std::cout << "  " << *firstPos;
	     } else {
	         std::cout << "  " << *firstPos << "-" << *lastPos;
	     }
	 }
	 std::cout << std::endl;
	 \endcode
	 Output:
	 \n STDF datalog test number filter list: 2-4  100  120-130
	*/ 
	virtual void getLogTestNumbers(std::vector<unsigned int>& firstNums,
	  std::vector<unsigned int>& lastNums) const = 0;

	/**
	   Adds a single test name to the STDF datalog test filter list.
	   The datalog test filter list works in conjunction with the datalog 
	   modes. If the test mode (Functional, DC, AC, Variable: PASS/FAIL/TEST)
	   is enabled and any test number(s) and/or test name(s) associated with 
	   that mode are on the test filter list, then only those test numbers
	   and/or test names will be datalogged.
	 \par Synopsis cscExec->Datalog()->STDF()->addLogTestName(const std::string& testName)
	 \param[in] testName Name of the test to add to the filter list
	 \return void
	 \par Example
	 \code
	 // Datalog Functional Tests
	 cscExec->Datalog()->STDF()->setMode(FCTEST);
	 // Assume tests FuncPat2 and FuncPat4 are functional tests and that there
	 // are actually functional tests named FuncPat1, FuncPat2 ... FuncPat5
	 cscExec->Datalog()->STDF()->addLogTestName(FuncPat2); 
	 cscExec->Datalog()->STDF()->addLogTestName(FuncPat4); 
	 ...

	 STDF Records Output:
	 Site TestNo Description Status
	 ---- ------ ----------- ------
	 0         2 FuncPat2    Pass
	 1         2 FuncPat2    Pass
	 0         4 FuncPat4    Fail
	 1         4 FuncPat4    Pass
	 \endcode
	 \see setMode()
	 \n cscExec->Test()->setCurrentName()
	*/ 
	virtual void addLogTestName(const std::string& testName) = 0;

	/**
	   Remove a test name from the STDF datalog test filter list.
	   The datalog test filter list works in conjunction with the datalog 
	   modes. If the test mode (Functional, DC, AC, Variable: PASS/FAIL/TEST)
	   is enabled and any test number(s) and/or test name(s) associated with 
	   that mode are on the test filter list, then only those test numbers
	   and/or test names will be datalogged.
	 \par Synopsis cscExec->Datalog()->STDF()->removeLogTestName(const std::string& testName)
	 \param[in] testName Name of the test to remove from the filter list
	 \return void
	 \par Example
	 \code
	 cscExec->Datalog()->STDF()->removeLogTestName("FuncPat3"); 
	 \endcode
	 \see addLogTestName()
	*/ 
	virtual void removeLogTestName(const std::string& testName) = 0;

	/**
	   Clears (removes) all test names from the STDF datalog test filter list.
	   The datalog test filter list works in conjunction with the datalog 
	   modes. If the test mode (Functional, DC, AC, Variable: PASS/FAIL/TEST)
	   is enabled and any test number(s) and/or test name(s) associated with 
	   that mode are on the test filter list, then only those test numbers
	   and/or test names will be datalogged.
	 \par Synopsis cscExec->Datalog()->STDF()->clearLogTestNames()
	 \return void
	 \see addLogTestName()
	 \n removeLogTestName()
	*/ 
	virtual void clearLogTestNames() = 0;

	/**
	   Retrieves the list of test names in the STDF datalog test filter list.
	 \par Synopsis cscExec->Datalog()->STDF()->getLogTestNames(std::vector<std::string>& testNames)
	 \param[out] testNames Test names on the filter list
	 \return void
	 \par Example
	 \code
	 std::vector<std::string>testNames;
	 cscExec->Datalog()->STDF()->getLogTestNames(testNames); 
	 std::cout << "STDF datalog test name filter list:" << std::endl;
	 for (std::vector<std::string>::const_iterator pos = testNames.begin();
	     pos != testNames.end(); ++pos) {
	     std::cout << "  " << *pos << std::endl;
	 }
	 \endcode
	 Output:
	 \n STDF datalog test name filter list:
	 \n FuncTest2
	 \n FuncTest3
	*/ 
	virtual void getLogTestNames(std::vector<std::string>& testNames) const = 0;

	/**
	   Set the file name for the STDF datalog. The file is created at
	   Lot Start, therefore, in order for the name to take effect, it must be set
	   before Lot Start.  If no file name has been set, the path will be created by the system
	   using the default tester file spec: "Job_<job name>_LotID_Default_<date>.std".
	 \par Synopsis unsigned int cscExec->Datalog()->STDF()->setFileName(const std::string& path)
	 \param[in] path: The path for the STDF datalog file.
	 \return void
	 \par Example 
	 \code
	 cscExec->Datalog()->STDF()->setFileName("myDatalog.std");
	 \endcode
	 \see cscExec->Production()->startLot()
	 */
	virtual void setFileName(const std::string& path) = 0;
};

#define  _STDF_DATALOG_INTERFACE_H_
#endif //_STDF_DATALOG_INTERFACE_H_
