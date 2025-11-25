#ifndef _CSC_BIN_INTERFACE_HEADER_
#define _CSC_BIN_INTERFACE_HEADER_

#include <string>
#include "CscDmdApi.h"

/**
 Binning interface class.
 */
class CSCBinInterface {
public:
    virtual ~CSCBinInterface() {}

    /**
     Sets the bin for the DUT for all active sites. If the bin action is STOP then this is
     the final bin for the DUT, if the bin action is CONTINUE, the bin for the DUT may be
     changed.
     \par Synopsis cscExec->Bin()->set(const std::string &softBinName, CSCControlFlags binAct)
     \param[in] softBinName Soft bin name to set
     \param[in] binAct Action for active sites
     \arg STOP Set the bin, call eos() (end of the site). 
     \arg CONTINUE Set the bin and continue the test program
     \return void
     \par Example 
     \code
     // Set the default pass bin
     cscExec->Bin()->set("PASS_1", CONTINUE);
     ...
     cscExec->Test()->Func();

     // Cycle through the sites and set the fail bin
     // for each site that failed
CSC_SERIAL_BLOCK_BEGIN
     if (cscExec->Test()->getResult() == FAIL) {
         cscExec->Bin()->set("FAIL_1", STOP);
     }
     CSC_SERIAL_BLOCK_END
     \endcode
    */
    virtual void set(const std::string &softBinName, const CSC::DMD::CSCControlFlags binAct)= 0;

    /**
     Increments the bin count for the specified soft bin by the specified increment count for all
     active sites.
     Historically, this is meant to be used when re-testing a DUT.
     \par Synopsis cscExec->Bin()->increment(const std::string &softBinName, const unsigned long incrementCount)
     \param[in] softBinName Soft bin to be incremented
     \param[in] incrementCount Increment value
     \return void
     \par Example 
     \code
     // Test the device 10 times
     // If it doesn't fail, it PASSED 10 times
     for (int i = 0; i < 10; i++) {
         cscExec->Test()->Func();
	 if (cscExec->Test()->getResult() == FAIL)
	     cscExec->Bin()->set("FAIL_1", STOP);
     }
     if (cscExec->Test()->getResult() == PASS) {
             cscExec->Bin()->set("PASS_1", CONTINUE);
	     cscExec->Bin()->increment("PASS_1", 9);
     }
     \endcode
     */
    virtual void increment(const std::string &softBinName, const unsigned long incrementCount) = 0;

    /**
       Decrements the bin count for the specified soft bin by the specified decrement count.
       Historically, this is meant to be used when re-testing a DUT.
     \par Synopsis cscExec->Bin()->decrement(const std::string &softBinName, const unsigned long decrementCount)
     \param[in] softBinName Soft bin to be decremented
     \param[in] decrementCount Decrement value
     \return void
     \par Example 
     \code
     // Test the device 10 times looking for a failure.
     // Only record one failure though.
     int fail = 0;
     for (int i = 0; i < 10; i++) {
         cscExec->Test()->Func();
	 if (cscExec->Test()->getResult() == FAIL) {
	     cscExec->Bin()->set("FAIL_1", CONTINUE);
	     fail++;
	 }
     }
     if (fail > 0) {
         cscExec->Bin()->decrement("FAIL_1", fail);
         cscExec->Bin()->set("FAIL_1", STOP);
     }
     \endcode
    */
    virtual void decrement(const std::string &softBinName, const unsigned long decrementCount) = 0;
#if 0
    /**
     Resets the bin count.
     \par Synopsis cscExec->Bin()->reset()
     \return void
     \par Example
     \n user_main() {
     \n cscExec->Bin()->reset();
     \n }
    */
    virtual void reset() = 0;
#endif
    /**
       Returns the currently set soft bin name for the first active site.
     \par Synopsis cscExec->Bin()->getCurrentSoftBinName()
     \return void
     \pre Default Condition: Returns the default soft bin "CSC_UNDEFINED"
     \code
     // Test the device 10 times looking for a FAIL
     // Set the default pass bin
     cscExec->Bin()->set("PASS_1", CONTINUE);
     
     for (int i = 0; i < 10; i++) {
         cscExec->Test()->Func();
	 if (cscExec->Test()->getResult() == FAIL) {
	     cscExec->Bin()->set("FAIL_1", CONTINUE);
	 }
     }
     if (cscExec->Bin()->getCurrentSoftBinName() == "FAIL_1")
         std::cout << "Device Failed" << std::endl;
     \endcode
    */
    virtual std::string getCurrentSoftBinName() const = 0;
#if 0
    /**
     Returns the current fail bin name. If no fail bin is specified, it returns an
     empty string.
     \par Synopsis cscExec->Bin()->getCurrentFailSoftBinName(const unsigned long siteNum)
     \param[in] siteNum the site number.
     \return void
     \par Example
     \n user_main() {
     \n string failBin;
     \n failBin = cscExec->Bin()->getCurrentFailSoftBinName(const unsigned long siteNum);
     \n }
     */
    virtual std::string getCurrentFailSoftBinName(const unsigned long siteNum) const = 0;

    /**
     Returns the soft bin count for the specified site.
     \par Synopsis cscExec->Bin()->getSoftBinCount(const unsigned long siteNum, const std::string &softBinName)
     \param[in] siteNum the site number.
     \param[in] softBinName the soft bin name. 
     \return unsigned long the total bin count.
     \par Example
     \n user_main() {
     \n unsigned long binCount;
     \n binCount = cscExec->Bin()->getSoftBinCount(0, "pass_1");
     \n }
     */
    virtual unsigned long getSoftBinCount(const unsigned long siteNum, const std::string &softBinName) const = 0;
    /**
     Returns the hard bin count for the specified site.
     \par Synopsis cscExec->Bin()->getSoftBinCount(const unsigned long siteNum, const std::string &hardBinName)
     \param[in] siteNum the site number.
     \param[in] hardBinNumber the hard bin number.
     \return unsigned long the total bin count.
     \par Example
     \n user_main() {
     \n unsigned long binCount;
     \n binCount = cscExec->Bin()->getHardBinCount(0, 10);
     \n }
     */
    virtual unsigned long getHardBinCount(const unsigned long siteNum, const unsigned long hardBinNumber) const = 0;
#endif
    /**
       Sets the binning mode to either set and increment the soft bin at first fail or last fail.
       This only has an effect when the cscExec->Override() mode for the associated test type is enabled.
     \par Synopsis cscExec->Bin()->setFirstLast(const CSC_BIN_MODE binMode)
     \param[in] binMode
     \arg BIN_FIRST use the first fail bin setting
     \arg BIN_LAST use the last fail bin setting
     \return void
     \pre Default Condition: BIN_FIRST on test program load
     \par Example
     \code
     cscExec->Override()->setMode(FAIL);

     // If both the of the functional tests fail this mode will 
     // tell the system to set the final Bin to "FAIL_2"
     cscExec->Bin()->setFirstLast(BIN_LAST);

     ...
     cscExec->Test()->Func();

     // Cycle through the sites and set the fail bin
     // for each site that failed
     CSC_SERIAL_BLOCK_BEGIN
     if (cscExec->Test()->getResult() == FAIL) {
         cscExec->Bin()->set("FAIL_1", STOP);
     }
     CSC_SERIAL_BLOCK_END

     ...
     cscExec->Test()->Func();

     // Cycle through the sites and set the fail bin
     // for each site that failed
     CSC_SERIAL_BLOCK_BEGIN
     if (cscExec->Test()->getResult() == FAIL) {
         cscExec->Bin()->set("FAIL_2", STOP);
     }
     CSC_SERIAL_BLOCK_END
     \endcode
     \see cscExec->Override()->setMode()
     */
    virtual void setFirstLast(const CSC::DMD::CSCBinMode binMode) = 0;

#ifndef DOXYGEN_SHOULD_SKIP_THIS
    virtual void setOverride(const CSC::DMD::CSCBinMode binMode) = 0;
#endif /* DOXYGEN_SHOULD_SKIP_THIS */

    /**
       Returns the binning mode to use when Override is enabled.
     \par Synopsis cscExec->Bin()->getFirstLast(const CSCBinMode binMode)
     \return CSCBinMode
     \arg BIN_FIRST using the first bin setting
     \arg BIN_LAST using the last bin setting
     \pre Default Condition: BIN_FIRST on test program load
     \see setFirstLast()
    */
    virtual CSC::DMD::CSCBinMode getFirstLast() const = 0;

#ifndef DOXYGEN_SHOULD_SKIP_THIS
    virtual CSC::DMD::CSCBinMode getOverride() const = 0;
#endif /* DOXYGEN_SHOULD_SKIP_THIS */

    /**
     Sets the soft bin to be used for exceptions, CTRL_C or other abnormal termination.
     \n Note: This bin must be unique. When this bin is set the program will automatically
     go to end-of-test (EOT).
     \param[in] softBinName Bin to be set upon abnormal test program termination
     */
    virtual void setException(const std::string &softBinName) = 0;

    /**
     Returns the exception soft bin name.
     \return std::string the exception bin name
    */
    virtual std::string getException() const = 0;
};

#endif
