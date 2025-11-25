// |The Sequencer API interface exposes the sequencer functions to the
// user.
//##ModelId=3F4BFD160084
#ifndef __CSCSEQUENCERINTERFACE_H__
#define __CSCSEQUENCERINTERFACE_H__

#include <string>
#include "CscDmdApi.h"

/**
   The Sequencer interface class defines the interfaces allowing the user to access the Seq API's.
*/
class CSCSequencerInterface{
public:
    virtual ~CSCSequencerInterface() {}

    //##ModelId=3F4BFD180163
    /**
    Sets the Sequencer Program Counter of the sequencer to a specified vector memory address. 
    \par Synopsis cscTester->Seq()->setStartAddress(const unsigned long long address)
    \param [in] address Vector memory address to start execution from
    \arg CONDITION For DPIN96 instruments
    \arg MIN 0
    \arg MAX 0xFFFFFF (16M vmem) or 0x1FFFFFF (32M vmem)
    \return void
    \pre   Default Conditions: The initial value of the Program Counter equals zero. 
    \par Example 
    \code
    cscTester->Seq()->setStartAddress(100);
    std::cout << "Program Counter is set to " << cscTester->Seq()->getStartAddress() << std::endl;
    \endcode
    Output: Counter is set to 100
    */
    virtual void setStartAddress(const unsigned long long address) = 0;

    //##ModelId=3F4BFD18016E
    /**
    Sets the Sequencer Program Counter to the vector memory address corresponding to the specified pattern label.
    \n The label should be formatted in one of the following two ways: 
    \n "<PatternBlockName>" if the counter is to start from the beginning of a pattern block named PatternBlockName. 
    \n "<PatternBlockName>.<LabelName>" if the count is to start from a label named LabelName inside a pattern block named PatternBlockName. 
    \par Synopsis cscTester->Seq()->setStartAddress(const std::string& labelName)
    \param [in] labelName Label name in a form of "<PatBlock>[.<Label>]" to start execution from
    \return void
    \pre   Default Conditions: Initial value of Program Counter is 0 
    \par Example
    \code
    // This example assumes the following:
    //   Pat1 is located at address 100
    //   Pat2 is located at address 200
    //   Lbl1 is located at address 220
    // Set the Program Counter to start at the beginning of the pattern block Pat1
    cscTester->Seq()->setStartAddress("Pat1");
    std::cout << "Start address is at Pat1 = " << cscTester->Seq()->getStartAddress() << std::endl; 
    // Set the Program Counter to start at the label, Lbl1, inside pattern block Pat2.
    cscTester->Seq()->setStartAddress("Pat2.Lbl1"); 
    std::cout << "Start address is at Pat2.Lbl1 = " << cscTester->Seq()->getStartAddress() << std::endl; 
    \endcode
    Output: 
    \n Start address is at Pat1 = 100
    \n Start address is at Pat2.Lbl1 = 220
    */
    virtual void setStartAddress(const std::string& labelName) = 0;

    //##ModelId=3F4BFD180177
    /**
    Start Pattern Generator execution from the current Program Counter vector memory address.
    \par Synopsis cscTester->Seq()->start()
    \return void
    \pre The Program Counter value should be set, using the setStartAddress() function, prior to 
    calling the start() API; otherwise, execution starts from vector memory address 0.
    \par Example 
    \code
    cscTester->Seq()->setStartAddress(0x100);
    cscTester->Seq()->start();
    \endcode
    */
    virtual void start() = 0;

    //##ModelId=3F4BFD180179
    /**
    Starts Pattern Generator execution from the specified vector memory address.
    \par Synopsis cscTester->Seq()->start(const unsigned long long address)
    \param [in] address Vector memory address to start execution from
    \arg CONDITION For DPIN96 instruments
    \arg MIN 0
    \arg MAX 0xFFFFFF (16M vmem) or 0x1FFFFFF (32M vmem)
    \return void
    \par Example
    \code
    // Start the Pattern Generator from address 0x100.
    cscTester->Seq()->start(0x100);
    \endcode
    */
    virtual void start(const unsigned long long address) = 0;

    //##ModelId=3F4BFD180182
    /**
    Starts Pattern Generator execution from the vector memory address corresponding to the specified pattern label.
    \n The label should be formatted in one of the following two ways: 
    \n "<PatternBlockName>" if the counter is to start from the beginning of a pattern block named PatternBlockName. 
    \n "<PatternBlockName>.<LabelName>" if the counter is to start from a label named LabelName inside a pattern block named PatternBlockName. 
    \par Synopsis cscTester->Seq()->start(const std::string& labelName)
    \param [in] labelName Label name in a form of "<PatBlock>[.<Label>]" to start execution from
    \return void
    \par Example 
    \code
    // Start pattern generator execution from the beginning of the pattern block Pat1
    cscTester->Seq()->start("Pat1");
    // Start pattern generator execution from pattern label Lbl1 in pattern block Pat2
    cscTester->Seq()->start("Pat2.Lbl1"); 
    \endcode
    */
    virtual void start(const std::string& labelName) = 0;

#ifndef DOXYGEN_SHOULD_SKIP_THIS
    //##ModelId=3F4BFD18018B
    /**
       \remarks Conceal
    */
   // Returns the current read out from the Cycle counter that resides in the sequencer. 
   // This function does not check for whether the sequencer is busy. The user 
   // must check that the sequencer is not running before calling 
   // this function. This function returns the value from the first resource 
   // defined in resource map. A 1-based value is returned.
   // \par Synopsis cscTester->Seq()->getCurrentCycleCount()
   // \return unsigned long long - The Current Cycle Count 
   // \arg UNIT Cycle count (1-based)
   // \par Example 
   //  Descrition: This example shows how the function could be used in a test program with 
   // assumption that the current cycle count is 1.
   // <pre>
   // user_main()
   // {
   //     unsigned long long cycleCount;
   //     cycleCount = cscTester->Seq()->getCurrentCycleCount();
   //     std::cout << "Current cycle count is: " cycleCount << std::endl;
   // } 
   //  Output: Current cycle count is: 1
   // </pre>
   //
    virtual unsigned long long getCurrentCycleCount() = 0;

    //##ModelId=3F4BFD18018D
    /**
       \remarks Conceal
    */
   // The function returns current read out from Fail memory address pointer
   // \par Synopsis cscTester->Seq()->getCurrentFailMemoryAddress()
   // \return unsigned long long - Fail memory address
   // \par Example 
   //  Descrition: This example shows function usage in a test program with 
   // assumption that current fail memory address is 10.
   // <pre>
   // user_main()
   // {
   //     unsigned long long failMemAddr;
   //     failMemAddr = cscTester->Seq()->getCurrentFailMemoryAddress();
   //     std::cout << "Current fail memory address is: " failMemAddr << std::endl;
   // }
   //  Output: Current fail memory address is: 10
   // </pre>
   //
    virtual unsigned long long getCurrentFailMemoryAddress() = 0;
#endif /* DOXYGEN_SHOULD_SKIP_THIS */

    //##ModelId=3F4BFD18018F
    /**
    Returns the running status of the Pattern Generator. This function reads from all the boards to check
    that all sequencers have stopped.
    \par Synopsis cscTester->Seq()->getRunStatus()
    \return CSCRunStatus -  Enum:
    \arg BUSY -  Pattern Generator is running
    \arg READY: Pattern Generator is not running 
    \par Example 
    \code
    // Assuming that the pattern generator is running...
    switch (cscTester->Seq()->getRunStatus())
    {
        case BUSY:
            std::cout << "Program Generator is currently busy" << std::endl;
            break;
        case READY:
            std::cout << "Program Generator is currently ready" << std::endl;
            break;
     }
     \endcode
     Output: Program Generator is currently ready
    */
    virtual CSC::DMD::CSCRunStatus getRunStatus() = 0;


   /**
    Returns the match-time-out status of the Pattern Generator. This function reads from all the boards to check
    that all sequencers have match-timed-out.
    \par Synopsis cscTester->Seq()->getMatchTimeOutStatus()
    \return CSCMatchStatus -  Enum:
    \arg NOMATCH:  Pattern Generator match-timed-out during last burst
    \arg MATCH:  No Pattern Generator match-time-out during last burst
    \par Example 
    \code
    // Assume that the pattern generator is running...
    switch (cscTester->Seq()->getMatchTimeOutStatus())
    {
        case NOMATCH:
            std::cout << "Program Generator did match time out " << std::endl;
            break;
        case MATCH:
            std::cout << "Program Generator did not match time out " << std::endl;
            break;
     }
     \endcode
    \par Example
     \code
    //Check if any site with match-time-out for Multiple Sites Match loop pattern
    if (cscTester->Seq()->getMatchTimeOutStatus() == NOMATCH){
        cscExec->Datalog()->printf("MULTI-DUTS Pattern Generator did match time out during last burst\n ");
        CSCDCLevelsPerSignalInterface* ptrAllout = cscTester->DCLevels()->Signal("allout");
        ptrAllout->disableComparator();
       // Cycle through the sites and set the fail bin for each site that failed with match-time-out
      CSC_SERIAL_BLOCK_BEGIN

            ptrAllout->enableComparator();
            cscExec->PatternExec("EasyExec_fail")->execute(false);
            if (cscTester->Seq()->getMatchTimeOutStatus() == NOMATCH){
                if (cscExec->Test()->getResult() == FAIL) {
                    cscExec->Bin()->set("ffail_bin", STOP); //STOP is to update the eos (end of site) 
                }
            }
            else{
               cout << "Pattern Generator did not match time out during last burst " << endl;
            }
            ptrAllout->disableComparator();
      CSC_SERIAL_BLOCK_END

        ptrAllout->enableComparator();
    }
    else{
	  cout << "Pattern Generator did not match time out during last burst " << endl;
   }
   \endcode
    */
    virtual CSC::DMD::CSCMatchStatus getMatchTimeOutStatus() = 0;



    //##ModelId=3F4BFD180196
    /**
    Returns the status of the master PASS/FAIL bit, which indicates if a failure occurred during the last
    functional test burst.
    \n
    \n Note: This function does not check if the sequencer is busy. 
    \par Synopsis cscTester->Seq()->getFailStatus()
    \pre The user must first check that the sequencer is not running before calling this function.
    \return CSCControlFlags -  Fail indicator
    \arg PASS: No fail occured
    \arg FAIL: Fail occured on one or more of the functinal test capable boards 
    \par Example 
    \code
    //  Aassuming that no fails occured during pattern execution...
    while (cscTester->Seq()->getRunStatus())
    ;

    switch (cscTester->Seq()->getFailStatus())
    {
        case PASS:
            std::cout << "Test passed" << std::endl;
            break;
        case FAIL:
            std::cout << "Fail failed" << std::endl;
            break;
    }
    \endcode
    Output: Test passed
    */
    virtual CSC::DMD::CSCControlFlags getFailStatus() = 0;

#ifndef DOXYGEN_SHOULD_SKIP_THIS
    //##ModelId=3F4BFD180198
    /**
       \remarks Conceal
    */
   // Function sets up amount of cycle count for continuous time out. If sequencer 
   // dwells for more than the specified amount of cycles, it is advanced to the next 
   // vector or stopped).
   // \par Synopsis cscTester->Seq()->setContinuousTimeout(const unsigned long long cycleCount)
   // \param [in] cycleCount: Amount of cycle count for continuous time out
   // \arg UNIT Cycle count (1-based)
   // \return void -   N/A 
   // \pre   Default Conditions: TBD
   // \par Example 
   //  Descrition: This example shows function usage in a test program to set continuous 
   // timeout to 1000 cycles
   // <pre>
   // user_main()
   // {
   //     cscTester->Seq()->setContinuousTimeout(1000);
   // }
   // </pre>
   //
    virtual void setContinuousTimeout(const unsigned long long cycleCount) = 0;
#endif /* DOXYGEN_SHOULD_SKIP_THIS */

    //##ModelId=3FDDFCA603B9
    /**
    Returns the value of the Program Counter.
    \n
    \n Note: Use the setStartAddress() API to change the Program Counter.
    \par Synopsis cscTester->Seq()->getStartAddress()
    \return unsigned long long - Value of the Program Counter at execution start.
    \pre   Default Conditions: The initial value of the Program Counter equals zero. 
    \par Example 
    \code
    cscTester->Seq()->setStartAddress(100);
    std::cout << "Program Counter is set to " << cscTester->Seq()->getStartAddress() << std::endl;
    \endcode
    //  Output: Counter is set to 100
    */
    virtual unsigned long long getStartAddress() = 0;

#ifndef DOXYGEN_SHOULD_SKIP_THIS
    //##ModelId=3FDDFCA603E1
    /**
       \remarks Conceal
    */
   // The function returns the current value of Program Counter. 
   // Function returns read back of Program Counter at the time of this function is 
   // invoked. Checking for sequencer busy is not done in this function. It is user's 
   // responsibility to check if the sequencer is running or not before calling this 
   // function. This function returns the value from the very first resource defined 
   // in resource map. 
   // \par Synopsis cscTester->Seq()->getCurrentAddress()
   // \return unsigned long long -   Current value of Program Counter
   // \par Example 
   //  Descrition: This example shows function usage in a test program to assuming 
   // that at the time of function invocation value of the Program Counter is 100.
   // <pre>
   // user_main()
   // {
   //     cscTester->Seq()->start(10);
   //     std::cout << "Program Counter's current value is " << cscTester->Seq()->getCurrentAddress() << std::endl;
   // }
   //  Output: Program Counter's current value is 100
   // </pre>
   //
    virtual unsigned long long getCurrentAddress() = 0;
#endif /* DOXYGEN_SHOULD_SKIP_THIS */

    //##ModelId=40C4F76C03DF
    /**
    Sets the timeout value used by cscExec->Test()->func() and 
    cscExec->PatternExec()->execute() functions. If the pattern is still
    running when the timeout period expires, calls to these two functions
    will return to the caller. However, the sequencer will continue to run
    and the cscTester->Seq()->getRunStatus() function will still indicate that the
    sequence is BUSY, however subsequent calls to cscExec->Test()->func(),
    cscExec->PatternExec()->execute() or cscTester->Seq()->start() will return
    errors.
    \par Synopsis cscTester->Seq()->setTimeOut(const double timeOut)
    \param [in] timeOut Timeout value
    \arg UNIT seconds
    \return void -   N/A 
    \pre   Default Conditions: Initial timeout value is 30 seconds
    \par Example 
    \code
    cscTester->Seq()->setTimeOut(100);
    std::cout << "Timeout for functional test run is set to " << cscTester->Seq()->getTimeOut() << " seconds" << std::endl;
    cscExec->PatternExec("myPatternExec")->execute(false);
    \endcode
    Output: Timeout for sequencer run is set to 100 seconds.

    */
    virtual void setTimeOut(const double timeOut) = 0;

    //##ModelId=40C4F76D0098
    /**
    Reads back the current timeout value for a sequencer run.
    \par Synopsis cscTester->Seq()->getTimeOut()
    \return double -  Value of sequencer run timeout
    \arg UNIT seconds
    \par Example 
    \code
    cscTester->Seq()->setTimeOut(100);
    std::cout << "Timeout for sequencer run is set to " << cscTester->Seq()->getTimeOut() << " seconds" << std::endl;
    \endcode
    Output: Timeout for sequencer run is set to 100 seconds
    */
    virtual double getTimeOut() = 0;

    //##ModelId=417E972903B1
    /**
    Tells the pattern generator to stop when the first test failure occurs. 
    \par Synopsis cscTester->Seq()->enableStopOnFail()
    \return void
    \par Example 
    \code
    //  Enable stop on fail then re-run the test without stop on fail if it fails
    cscTester->Seq()->setStartAddress(0);
    cscTester->Seq()->enableStopOnFail();
    cscTester->Seq()->start();

    while (cscTester->Seq()->getRunStatus())
    ;

    cscTester->Seq()->disableStopOnFail();

    switch (cscTester->Seq()->getFailStatus())
    {
        case PASS:
            break;
        case FAIL:
	    cscTester->Seq()->start();
    }
    \endcode
    */
    virtual void enableStopOnFail() = 0;

    //##ModelId=417E972903CF
    /**
    Tells the pattern generator not to stop when the first test failure occurs. 
    In other words to keep running until the stop vector is encountered.
    \par Synopsis cscTester->Seq()->disableStopOnFail()
    \return void
    \par Example 
    \code
    //  Enable stop on fail then re-run the test without stop on fail if it fails
    cscTester->Seq()->setStartAddress(0);
    cscTester->Seq()->enableStopOnFail();
    cscTester->Seq()->start();

    while (cscTester->Seq()->getRunStatus())
    ;

    cscTester->Seq()->disableStopOnFail();

    switch (cscTester->Seq()->getFailStatus())
    {
        case PASS:
            break;
        case FAIL:
	    cscTester->Seq()->start();
    }
    \endcode
    */
    virtual void disableStopOnFail() = 0;

    /**
    Reads back the current stop control status from the pattern generator. 
    \n
    \n Note: This strictly returns the current setup which should not be confused with the live 
    status of each pattern burst.
    \par Synopsis cscTester->Seq()->getStopControlStatus()
    \return CSCStopStatus - Enum:
    \arg SEQ_STOPONSTOP - Pattern Generator will stop when a stop vector has been reached
    \arg SEQ_STOPONFAIL - Pattern Generator will stop when a failure occurs
    \arg SEQ_STOPONCYCLE - Pattern Generator will stop when a specified cycle has been reached
    \par Example 
    \code
    cscTester->Seq()->setStartAddress(0);
    cscTester->Seq()->enableStopOnFail();
    if (cscTester->Seq()->getStopControlStatus() & SEQ_STOPONFAIL)
    {
            std::cout << "StopOnFail is set." << std::endl;
    } else {
            std::cout << "StopOnFail is not set." << std::endl;
    }
    \endcode
    Output: StopOnFail is set.
    */
    virtual CSC::DMD::CSCStopStatus getStopControlStatus() = 0;

    //##ModelId=4182D0A803C6
    /**
    Programs the relevant hardware to have the sequencer stop at the specifed address.
    \par Synopsis cscTester->Seq()->insertStop(const unsigned long long vmemAddress)
    \param [in] vmemAddress vector memory address to insert stop instruction
    \arg CONDITION For DPIN96 instruments
    \arg MIN 0x0
    \arg MAX 0xFFFFFF (16M vmem) or 0x1FFFFFF (32M vmem)
    \return void
    \par Example 
    \code
    // Insert a Halt bit at vector memory address 5
    unsigned long long addr = 5;
    cscTester->Seq()->insertStop(addr);

    // Get sequencer instruction at address 5
    CSCSeqInstrunctionFlags instructions = cscTester->PatternMemory()->getSeqInstructionAtAddress(addr);
    if (instructions & SEQ_HALT)
    {
        std::cout << "Stop instruction is set" << std::endl;
    }
    else
    {
        std::cout << "Stop instruction is not set" << std::endl;
    }
    \endcode
    Output: Stop instruction is set
    */
    virtual void insertStop(const unsigned long long vmemAddress) = 0;

    //##ModelId=4182D0A90074
    /**
    Programs the relevant hardware to make sure the sequencer doesn't stop at the specifed address.       
    \par Synopsis cscTester->Seq()->removeStop(const unsigned long long vmemAddress)
    \param [in] vmemAddress vector memory address to remove the stop instruction
    \arg CONDITION For DPIN96 instruments
    \arg MIN 0x0
    \arg MAX 0xFFFFFF (16M vmem) or 0x1FFFFFF (32M vmem)
    \return void
    \par Example 
    \code
    // Remove the Stop bit at vector memory address 5
    unsigned long long addr = 5;
    cscTester->Seq()->removeStop(addr);

    // Get sequencer instruction at address 5
    CSCSeqInstrunctionFlags instructions = cscTester->PatternMemory()->getSeqInstructionAtAddress(addr);
    if (instructions & SEQ_HALT)
    {
        std::cout << "Stop instruction is set" << std::endl;
    }
    else
    {
        std::cout << "Stop instruction is not set" << std::endl;
    }
    \endcode
    Output: Stop instruction is not set
    */
    virtual void removeStop(const unsigned long long vmemAddress) = 0;

    /**
    Programs the relevant hardware to stop at the specifed label.
    \par Synopsis cscTester->Seq()->insertStop(const std::string& labelName)
    \param [in] labelName Label name to insert stop instruction
    \return void
    \par Example 
    \code
    // Insert a Halt instruction at label name "label1" in pattern "pattern1"
    cscTester->Seq()->insertStop("pattern1.label1");

    // Get sequencer instruction at label
    unsigned long long addr = cscTester->PatternMemory()->getLabelAddress("pattern1.label1");
    CSCSeqInstrunctionFlags instructions = cscTester->PatternMemory()->getSeqInstructionAtAddress(addr);
    // Output should be "Halt bit is set"
    if (instructions & SEQ_HALT)
    {
        std::cout << "Stop instruction is set" << std::endl;
    }
    else
    {
        std::cout << "Stop instruction is not set" << std::endl;
    }
    \endcode
    Output: Stop instruction is set
    */
    virtual void insertStop(const std::string& labelName) = 0;

    /**
    Programs the relevant hardware to not stop at the specifed label.
    \par Synopsis cscTester->Seq()->removeStop(const std::string& labelName)
    \param [in] labelName Label name to remove the stop instruction
    \return void
    \par Example 
    \code
    // Remove the Stop instruction at label name "label1" of pattern "pattern1"
    cscTester->Seq()->removeStop("pattern1.label1");

    // Get sequencer instruction at label
    unsigned long long addr = cscTester->PatternMemory()->getLabelAddress("pattern1.label1");
    CSCSeqInstrunctionFlags instructions = cscTester->PatternMemory()->getSeqInstructionAtAddress(addr);
    if (instructions & SEQ_HALT)
    {
        std::cout << "Stop instruction is set" << std::endl;
    }
    else
    {
        std::cout << "Stop instruction is not set" << std::endl;
    }
    \endcode
    Output: Stop instruction is not set
    */
    virtual void removeStop(const std::string& labelName) = 0;

    /**
    Forces all sequencers to stop. 
    The test program must use cscTester()->Seq()->getRunStatus() to check that all the sequencers are stopped.
    \n
    \n Note: There is no guarantee that all the sequencers will stop at the same address or on the same cycle.
    \par Synopsis cscTester->Seq()->forceStop()
    \return void
    \par Example
    \code
    // Force sequencer to stop and wait until all sequencers have stopped
    cscTester->Seq()->start();
    cscTester->Seq()->forceStop();
    while (cscTester->Seq()->getRunStatus() == BUSY)
    ;
    \endcode
    */
    virtual void forceStop() = 0;

    /**
    Returns true if the sequencer is PAUSED because it has reached a pause vector.
    \par Synopsis cscTester->Seq()->isPaused()
    \return bool - true if paused state, false otherwise
    \par Example 
    \code
    // Assume that there is a "pause" vector in the pattern being run...
    cscTester->Seq()->start();
    while (cscTester->Seq()->getRunStatus() == BUSY){
        if (cscTester->Seq()->isPaused()){
            std::cout << "Sequencer PAUSED.  Restarting..." << std::endl;
	    cscTester->Seq()->resume();
        }
    }
    \endcode
    Output: Sequence PAUSED. Restarting...
    */
    virtual bool isPaused() = 0;

    /**
    Resumes the pattern from the pause state and lets the pattern generator proceed to the next instruction.
    \n
    \n Note: This function only has an effect when the sequencer is PAUSED.
    \par Synopsis cscTester->Seq()->resume()
    \return void
    \par Example 
    \code
    // Check if in paused state then resume
    cscTester->Seq()->start();
    while (cscTester->Seq()->getRunStatus() == BUSY) {
        if (cscTester->Seq()->isPaused()){
	    cscTester->Seq()->resume();
	}
    }
    \endcode
    */
    virtual void resume() = 0;

    /**
    Returns the total cycle count run by the previous pattern burst.
    \par Synopsis cscTester->Seq()->getExecutedCycleCount()
    \return unsigned long long - Cycle Count
    */
    // This function gets the cycle count from the master functional board. 
    virtual unsigned long long getExecutedCycleCount() = 0;

    /**
    Retrieves sequencer tagged cycle counter value from hardware.
    \par synopsis cscTester->Seq()->getTaggedCycleCount();
    \return unsigned int 
    \par Example
    \code
    cout << "Number of sequencer tagged cycles = " << cscTester->Seq()->getTaggedCycleCount() << endl;
    \endcode
    */
    virtual unsigned int getTaggedCycleCount() = 0;
};

#endif
