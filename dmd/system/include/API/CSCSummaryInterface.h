#ifndef _CSC_SUMMARY_INTERFACE_H_
#define _CSC_SUMMARY_INTERFACE_H_

#include <string>
#include <vector>

/**
 * summary interface class. It defines all summary get APIs.
 */
class CSCSummaryInterface {

public:
    virtual ~CSCSummaryInterface() {}

    /**
    Returns the soft bin count.
    \par Synopsis cscExec->Summary()->getSoftBinCount(const unsigned int siteNum, const std::string &softBinName)
    \param[in] siteNum the site to get the data.
    \param[in] softBinName the soft bin name.
    \return the soft bin count.
    \par Example
    \n unsigned int binCount = cscExec->Summary()->getSoftBinCount(1, "PASS_1");
    */
    virtual unsigned int getSoftBinCount(const unsigned int siteNum, const std::string &softBinName) = 0;
    /**
     * Returns the hard bin count.
     * \par Synopsis cscExec->Summary()->getSoftBinCount(const unsigned int siteNum, const signed int hardBinNum)
     * \param[in] siteNum the site to get the data.
     * \param[in] hardBinNum the hard bin number.
     * \return hard bin number.
     * \par Example
     * \n unsigned int count = cscExec->Summary()->getHardBinCount(1, 2);
     */
    virtual unsigned int getHardBinCount(const unsigned int siteNum, const signed int hardBinNum) = 0;
    /**
     * Returns the total device count for one site.
     * \par Synopsis cscExec->Summary()->getTotalDevice(const unsigned int  siteNum)
     * \param[in] siteNum the site to get the data.
     * \return the total device count.
     * \par Example
     * \n unsigned int count = cscExec->Summary()->getTotalDevice(1);
     */
    virtual unsigned int getTotalDevice(const unsigned int siteNum) = 0;
    /**
     * Returns the total device PASS count for one site.
     * \par Synopsis cscExec->Summary()->getTotalDevicePass(const unsigned int  siteNum)
     * \param[in] siteNum the site to get the data.
     * \return the total pass device count.
     * \par Example
     * \n unsigned int count = cscExec->Summary()->getTotalDevicePass(1);
     */
    virtual unsigned int getTotalDevicePass(const unsigned int siteNum) = 0;
    /**
     * Returns the total device FAIL count for one site.
     * \par Synopsis cscExec->Summary()->getTotalDeviceFail(const unsigned int  siteNum)
     * \param[in] siteNum the site to get the data.
     * \return the total fail device count.
     * \par Example
     * \n unsigned int count = cscExec->Summary()->getTotalDeviceFail(1);
     */
    virtual unsigned int getTotalDeviceFail(const unsigned int siteNum) = 0;
    /**
     * Returns the total device retest count for one site.
     * \par Synopsis cscExec->Summary()->getTotalDeviceRetest(const unsigned int siteNum)
     * \param[in] siteNum the site to get the data.
     * \return the total retest device count.
     * \par Example
     * \n unsigned int count = cscExec->Summary()->getTotalDeviceRetest(1);
     */
     virtual unsigned int getTotalDeviceAbort(const unsigned int siteNum) = 0 ;
    /**
     * Returns the total device retest count for one site.
     * \par Synopsis cscExec->Summary()->getTotalDeviceRetest(const unsigned int  siteNum)
     * \param[in] siteNum the site to get the data.
     * \return the total retest device count.
     * \par Example
     * \n unsigned int count = cscExec->Summary()->getTotalDeviceRetest(1);
     */
    virtual unsigned int getTotalDeviceRetest(const unsigned int siteNum) = 0;
    /**
     * Returns the total device retest and PASS count for one site.
     * \par Synopsis cscExec->Summary()->getTotalDeviceRetestPass(const unsigned int siteNum)
     * \param[in] siteNum the site to get the data.
     * \return the total retest pass device count.
     * \par Example
     * \n unsigned int count = cscExec->Summary()->getTotalDeviceRetestPass(1);
     */ 
    virtual unsigned int getTotalDeviceRetestPass(const unsigned int siteNum) = 0;
    /**
     * Returns the total device retest and also FAIL count for one site.
     * \par Synopsis cscExec->Summary()->getTotalDeviceRetestFail(const unsigned int siteNum)
     * \param[in] siteNum the site to get the data.
     * \return the total retest fail device count.
     * \par Example
     * \n unsigned int count = cscExec->Summary()->getTotalDeviceRetestFail(1);
     */
    virtual unsigned int getTotalDeviceRetestFail(const unsigned int siteNum) = 0;
    /**
     * Returns the total excution count for one test.
     * \par Synopsis cscExec->Summary()->getTotalTest(const unsigned int siteNum, const unsigned int testNum)
     * \param[in] siteNum the site to get the data.
     * \param[in] testNum the test number to get data.
     * \return the total count for test execution.
     * \par Example
     * \n unsigned int count = cscExec->Summary()->getTotalTest(1);
     */
    virtual unsigned int getTotalTest(const unsigned int siteNum, const unsigned int testNum) = 0;
    /**
     * Returns the total PASS count for one test.
     * \par Synopsis cscExec->Summary()->getTotalTestPass(const unsigned int siteNum, const unsigned int testNum)
     * \param[in] siteNum the site to get the data.
     * \param[in] testNum the test number to get data.
     * \return the total pass count for all test execution.
     * \par Example
     * \n unsigned int count = cscExec->Summary()->getTotalTestPass(1);
     */
    virtual unsigned int getTotalTestPass(const unsigned int siteNum, const unsigned int testNum) = 0;
    /**
     * Returns the total FAIL count for one test.
     * \par Synopsis cscExec->Summary()->getTotalTestFail(const unsigned int siteNum, const unsigned int testNum)
     * \param[in] siteNum the site to get the data.
     * \param[in] testNum the test number to get data.
     * \return the total fail count for all test execution.
     * \par Example
     * \n unsigned int count = cscExec->Summary()->getTotalTestFail(1);
     */
    virtual unsigned int getTotalTestFail(const unsigned int siteNum, const unsigned int testNum) = 0;
    /**
     *Returns the total test count of current devices for one site.
     * \par Synopsis cscExec->Summary()->getTotalTestCount(const unsigned int siteNum)
     * \param[in] siteNum the site to get the data.
     * \return the total test count.
     * \par Example
     * \n unsigned int count = cscExec->Summary()->getTotalTestCount(0);
     */
    virtual unsigned int getTotalTestCount(const unsigned int siteNum) = 0;
    /**
     * Returns the test number list.
     * \par Synopsis cscExec->Summary()->getTestNumbers(std::vector<unsigned int> &numbers)
     * \param[out] numbers the vector of test number.
     * \return void
     * \par Example
     * \n vector<unsigned int> numbers;
     * \n cscExec->Summary()->getTestNumbers(numbers);
     */
    virtual void  getTestNumbers(std::vector<unsigned int> &numbers) = 0;

    /**
     * Returns the test name for a given test number.
     * \par Synopsis cscExec->Summary()->getTestName(const unsigned int testNumber)
     * \param[in] testNumber the test number to get the test name of.
     * \return std::string the test name.
     * \par Example
     * \n cscExec->Summary()->getTestName(10);
     */
    virtual std::string getTestName(const unsigned int testNumber) const = 0;
    /**
     * Opens the summary file. Only one file can be opened. If a new file is openned,
     * the old file will be closed.
     * \par Synopsis cscExec->Summary()->openFile(const std::string &name)
     * \param[in] name the file name.
     * \return void
     * \par Example
     * \n cscExec->Summary()->openFile("mySummary");
     */
    virtual void openFile(const std::string &name) = 0;
    /**
     * Closes the summary file. If no file is open, the function does nothing.
     * \par Synopsis cscExec->Summary()->closeFile()
     * \return void
     * \par Example
     * \n cscExec->Summary()->closeFile();
     */
    virtual void closeFile() = 0;
    /**
     * Outputs the summary data to a file and standard out. The format is same as
     * for the printf command in C.
     * \par Synopsis cscExec->Summary()->printf(const char *format, ...)
     * \param[in] format the display format.
     * \return void
     * \par Example
     * \n cscExec->Summary()->printf("Summary Name: %s", "mySummary");
     */
    virtual void printf(const char *format, ...) = 0;

    /**
     * Resets the summary data count to 0.
     * \par Synopsis cscExec->Summary()->reset()
     * \return void
     * \par Example
     * \n cscExec->Summary()->reset();
     */
    virtual void reset() = 0;
};

#endif
