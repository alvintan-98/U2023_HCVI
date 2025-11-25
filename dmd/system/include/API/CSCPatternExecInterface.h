#ifndef CSC_PATTERN_EXEC_INTERFACE_H
#define CSC_PATTERN_EXEC_INTERFACE_H

#include <string>
#include <vector>
#include "CscDmdApi.h"

/**
   The Pattern Exec interface class defines the interfaces allowing users to access 
   the PatternExec APIs. It is a pure abstract interface class which gets exposed 
   and included in the end user's test program to enable access to the Pattern Exec API's.
   \n The Pattern Execs are defined in Pattern Exec blocks in the STIL files loaded with the Job.
   A Pattern Exec block defines the Timing and Pattern Burst to execute and may also define
   DCLevels, Selectors and Spec Categories.
*/
class CSCPatternExecInterface 
{
public:
    virtual ~CSCPatternExecInterface() {}

    /**
       Executes each block defined in the Pattern Exec.
       \n First the DCLevels and Timing values are evaluated using the 
       variable values determined by their equations and the specified
       selectors and spec categories. The DCLevels and then the Timing values are set
       in the hardware. Then, if a delay value has been set using the setDelay() API, the
       system will wait the delay time before executing the Pattern Burst.
       \n Once the hardware is setup, the specified Pattern Burst is executed.
       \n
       \n Note: All DC Levels and Timing are set for the first Pattern Exec executed after SOT.
       Then, subsequent Pattern Exec executions only set the DCLevels and Timing that change
       unless the "force" parameter is true.
       \par Synopsis cscExec->PatternExec()->execute(const bool force)
       \param[in] force always write the DCLevels and Timing to the hardware
       \par Example
       \code
       // Run a functional test using pattern exec with specs
       cscExec->Test()->setCurrentName("Func_SpecExec");
       cscExec->Test()->setCurrentNumber(200);
       cscExec->PatternExec("SpecExec")->setDelay(1.0 MS); // 1 milisecond
       ** cscExec->PatternExec("SpecExec")->execute(false);
       if (cscExec->PatternExec("SpecExec")->getResult() == FAIL) {
	    cscExec->Bin()->set("ffail_bin", STOP);
       }
       \endcode
    */
    virtual void execute(const bool force = false)=0;

    /**
       Returns the timing block name specified in the Pattern Exec
       Only one timing  block name may be defined in a Pattern Exec block.
       \par Synopsis std::string cscExec->PatternExec()->getTimingName()
       \return std::string - timing block name
    */
    virtual std::string getTimingName()const=0;

    /** 
	Returns the DCLevels block name specified in the Pattern Exec
	Only one DCLevels block name may be defined in a Pattern Exec block.
	\par Synopsis std::string cscExec->PatternExec()->getDCLevelsName()
	\return std::string - DCLevels block name
	\see CSCDCLevelsInterface *
    */
    virtual std::string getDCLevelsName() const =0;

    /**
       Returns the Pattern Burst block name specified in the Pattern Exec.
       Only one Pattern Burst block name may be defined in a Pattern Exec block.
       \par Synopsis std::string cscExec->PatternExec()->getPatternBurstName()
       \return std::string - Patten Burst block name
       \see CSCPatternBurstInterface *
    */
    virtual std::string getPatternBurstName() const = 0;

    /**
       Returns the Selector names specified in the Pattern Exec
       \par Synopsis cscExec->PatternExec()->getSelectorNames(std::vector<std::string> &names)
       \param[out] names vector containing the selector names
       \return void
       \par Example
       \code
       std::vector <std::string> selNames;
       std::vector <std::string>::iterator selector;
       cscExec->PatternExec("myPatternExec")->getSelectorNames(selNames);
       std::cout << "Selector Names specified in myPatternExec:" << std::endl;
       for (selector = selNames.begin(); selector != selNames.end(); ++ selector)
       std::cout << *selector << std::endl;
       \endcode
       \see CSCSelectorInterface *
    */
    virtual void getSelectorNames(std::vector<std::string> &names) =0;

    /**
       Returns the Spec Category names specified in the Pattern Exec
       \par Synopsis cscExec->PatternExec()->getCategoryNames(std::vector<std::string> &names)
       \param[out] names vector containing the spec category names
       \return void
       \par Example
       \code
       std::vector <std::string> catNames;
       std::vector <std::string>::iterator category;
       cscExec->PatternExec("myPatternExec")->getCategoryNames(catNames);
       std::cout << "Spec Category Names specified in myPatternExec:" << std::endl;
       for (category = catNames.begin(); category != catNames.end(); ++ category)
       std::cout << *category << std::endl;
       \endcode
       \see CSCSpecCategoryInterface *
    */
    virtual void getCategoryNames(std::vector<std::string> &names) =0;

    /**
       Sets the delay time for the Pattern Exec execute() API.
       The execute() API will wait the specified amount of time 
       for the DCLevels to settle before starting the pattern burst.
       Therfore if a DCLevels block is specified, an appropriate delay
       value should be set prior to executing the Pattern Exec.
       \par Synopsis cscExec->PatternExec()->setDelay(const double delay)
       \param[in] delay delay time
       \arg UNIT Seconds
       \return void
       \pre Default Condition: delay is zero (0.0 sec.)
    */ 
    virtual void setDelay(const double delay) = 0;

    /**
       Returns the delay time that has been set for the patternExec.
       \par Synopsis double cscExec->PatternExec()->getDelay()
       \return double - delay time that has been set 
       \par Example
       \code
       cscExec->PatternExec("myPatternExec")->setDelay(1.0 MS); // 1 milisecond
       std::cout << myPatternExec delay = << 
           cscExec->PatternExec("myPatternExec")->getDelay() << std::endl;
       \endcode
       Output: myPatternExec delay = 1.0e-3
    */
    virtual double getDelay() const =0;

    /**
       Returns the test result for the Pattern Exec.
       If there are multiple patterns in the pattern burst and any of the patterns fail
       then the result will a FAIL.
       \par Synopsis CSCControlFlags cscExec->PatternExec()->getResult()
       \return CSCControlFlags - Enum:
       \arg PASS - all patterns in the pattern burst passed
       \arg FAIL - one or more patterns in the pattern burst failed
       \par Example
       \code
       // Run a functional test using pattern exec with specs
       cscExec->Test()->setCurrentName("Func_SpecExec");
       cscExec->Test()->setCurrentNumber(200);
       cscExec->PatternExec("SpecExec")->setDelay(1.0 MS); // 1 milisecond
       cscExec->PatternExec("SpecExec")->execute(false);
       if (cscExec->PatternExec("SpecExec")->getResult() == FAIL) {
	    cscExec->Bin()->set("ffail_bin",STOP);
       }
       \endcode
    */
    virtual CSC::DMD::CSCControlFlags getResult() const = 0;

    /**
       Write the Timing and DCLevels from the Pattern Exec to the hardware.
       This API does not execute the pattern burst.
       The Timing and DCLevels values are evaluated using the 
       variable values determined by their equations and the specified
       selectors and spec categories. The DCLevels and Timing are then written
       to the hardware. 
       \n
       \n Note: All DC Levels and Timing are set for the first Pattern Exec updated after SOT.
       Then, subsequent Pattern Exec updates only set the DCLevels and Timing that change
       unless the "force" parameter is true.
       \par Synopsis void cscExec->PatternExec()->update(const bool force)
       \param[in] force always write the DCLevels and Timing to the hardware
       \code
       // Setup the hardware to run the functional tests
       cscExec->PatternExec("SpecExec")->setDelay(1.0 MS); // 1 milisecond
       cscExec->PatternExec("SpecExec")->update(true);

       // Run functional tests using the setup from the above pattern exec with specs
       cscExec->Test()->setCurrentName("FuncPat1");
       cscExec->Test()->setCurrentNumber(100);
       cscTester->Seq()->setStartAddress("FuncPat1");
       cscExec->Test()->func();
       if (cscExec->Test()->getResult() == FAIL) {
	    cscExec->Bin()->set("ffail_bin", STOP);
       }

       cscExec->Test()->setCurrentName("FuncPat2");
       cscExec->Test()->setCurrentNumber(200);
       cscTester->Seq()->setStartAddress("FuncPat2");
       cscExec->Test()->func();
       if (cscExec->Test()->getResult() == FAIL) {
	    cscExec->Bin()->set("ffail_bin", STOP);
       }
       
       ...
       \endcode
    */
    virtual void update(const bool force = false)=0;

    /**
     Returns the APG steering name specified in the Pattern Exec.
     Only one APG steering name may be defined in a Pattern Exec block.
     \par Synopsis std::string cscExec->PatternExec()->getAPGSteeringName()
     \return std::string - APG steering name
    */
    virtual std::string getAPGSteeringName() const = 0;

    /**
     Returns the DSM config name specified in the Pattern Exec.
     Only one DSM config name may be defined in a Pattern Exec block.
     \par Synopsis std::string cscExec->PatternExec()->getDSMConfigName()
     \return std::string - DSM config name
    */
    virtual std::string getDSMConfigName() const = 0;

    /**
     Returns the APG capture config name specified in the Pattern Exec.
     Only one APG capture config name may be defined in a Pattern Exec block.
     \par Synopsis std::string cscExec->PatternExec()->getAPGCaptureConfigName()
     \return std::string - device config name
    */
    virtual std::string getAPGCaptureConfigName() const = 0;

    /**
     Returns the DCM capture set namespecified in the Pattern Exec.
     Only one DCM capture set name may be defined in a Pattern Exec block.
     \par Synopsis std::string cscExec->PatternExec()->getDCMCaptureSetName()
     \return std::string - DCM capture set name
    */
    virtual std::string getDCMCaptureSetName() const = 0;

    /**
       Returns the name of PinPMU block specified in the Pattern Exec block.
       Only one PinPMU block name may be defined in a Pattern Exec block.
       \par Synopsis std::string cscExec->PatternExec()->getPinPMUName()
       \return std::string - PinPMU block name
    */
    virtual std::string getPinPMUName()const=0;

    /**
       Returns the name of DPS block specified in the Pattern Exec block.
       Only one DPS block name may be defined in a Pattern Exec block.
       \par Synopsis std::string cscExec->PatternExec()->getDPSName()
       \return std::string - DPS block name
    */
    virtual std::string getDPSName()const=0;

    /**
       Returns the name of VIS block specified in the Pattern Exec block.
       Only one VIS block name may be defined in a Pattern Exec block.
       \par Synopsis std::string cscExec->PatternExec()->getVISName()
       \return std::string - VIS block name
    */
    virtual std::string getVISName()const=0;

    /**
       Returns the name of HDVI block specified in the Pattern Exec block.
       Only one HDVI block name may be defined in a Pattern Exec block.
       \par Synopsis std::string cscExec->PatternExec()->getHDVIName()
       \return std::string - HDVI block name
    */
    virtual std::string getHDVIName()const=0;

    /**
       Returns the name of HDVIVIS block specified in the Pattern Exec block.
       Only one HDVIVIS block name may be defined in a Pattern Exec block.
       \par Synopsis std::string cscExec->PatternExec()->getHDVIVISName()
       \return std::string - HDVIVIS block name
    */
    virtual std::string getHDVIVISName()const=0;

    /**
       Returns the name of HDVIPAS block specified in the Pattern Exec block.
       Only one HDVIPAS block name may be defined in a Pattern Exec block.
       \par Synopsis std::string cscExec->PatternExec()->getHDVIPASName()
       \return std::string - HDVIPAS block name
    */
    virtual std::string getHDVIPASName()const=0;

};

#endif
