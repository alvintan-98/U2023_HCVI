#ifndef __CSCPM_PATTERNMEMORYINTERFACE_H__
#define __CSCPM_PATTERNMEMORYINTERFACE_H__

#include <string>
#include <vector>
#include "CscDmdApi.h"
#include "CSCPatternMemoryPerSignalInterface.h"

class CSCPatternMemoryInterface
{
public:
    virtual ~CSCPatternMemoryInterface() {}

    /**
    Returns the number of patterns currently loaded into the vector memory. 
    \n
    \n Note: If no patterns have been loaded yet, the function returns 0. 
    \par Synopsis cscTester->PatternMemory()->getPatternCount()
    \return unsigned int int -   Number of loaded patterns 
    \par Example
    \code
    // Assume that there are 3 patterns loaded.
    unsigned int int ulPatternCount;
    ulPatternCount = cscTester->PatternMemory()->getPatternCount();
    std::cout << ulPatternCount << " patterns have been loaded" << std::endl;
    \endcode
    Output: 3 patterns have been loaded
    */
    virtual unsigned int getPatternCount() const = 0;

    /**
    This function returns a list of pattern names that has been loaded into the vector 
    memory so far. If there is no pattern in the vector memory, the returned list 
    will be empty. 
    \par Synopsis cscTester->PatternMemory()->getPatternNames(std::vector<std::string> & nameList)
    \param[out] nameList Pattern names
    \return void
    \par Example 
    \code
    // Assume that there are Pat1.pat, Pat2.pat and Pat3.pat patterns loaded 
    // into the vector memory.
    std::vector<std::string> nameList;
    cscTester->PatternMemory()->getPatternNames(nameList);
    std::vector<std::string>::const_iterator iter;
    for(iter = nameList.begin(); iter != nameList.end(); ++iter)
    {
        std::cout << *iter << std::endl;
    }
    \endcode
    Output: 
    \n Pat1
    \n Pat2
    \n Pat3
    */
    virtual void getPatternNames(std::vector<std::string> & nameList) const = 0;

    /**
    Returns a list of the label names contained in the specified pattern. 
    If a pattern doesn't contain any label names, the returned list will be empty. 
    Note that label names are constructed as "<Pattern Block Name>.<Label Name>". 
    Pattern Block Name is the name of the Pattern section in the STIL source file. 
    A "<Pattern Block Name>" label pointing to the beginning of the Pattern Block 
    is generated automatically . 
    \par Synopsis cscTester->PatternMemory()->getLabels(const std::string& patternName, std::vector<std::string>& labelList)
    \param[in] patternName Pattern name to get the labels for
    \param[out] labelList Label names
    \return void
    \par Example 
    \code
    // Assume that there is a Pat1.pat pattern loaded, that there is one pattern 
    // block named Pattern1, and that the Label1, Label2, and Label3 labels are inside 
    // that pattern block.
    std::vector<std::string> nameList;
    cscTester->PatternMemory()->getLabels("Pattern1", nameList);
    std::vector<std::string>::const_iterator iter;
    for(iter = nameList.begin(); iter != nameList.end(); ++iter)
    {
        std::cout << "Found label: " << *iter << std::endl;
    }
    \endcode
    Output: 
    \n Found label: Pattern1 
    \n Found label: Pattern1.Label1 
    \n Found label: Pattern1.Label2 
    \n Found label: Pattern1.Label3 
    */
    virtual void getLabels(const std::string& patternName, std::vector<std::string>& labelList) const = 0;

    /**
    Returns the vector memory address where the specified pattern has been loaded. 
    Even if the pattern has been overwritten with another pattern, this information is 
    still available. 
    \par Synopsis cscTester->PatternMemory()->getStartVmemAddress(const std::string& patternName)
    \param[in] patternName Pattern name to get the start address
    \return unsigned long long -   Vector memory address of the pattern beginning 
    \par Example 
    \code
    // Assume that there is a pattern Pat1.pat loaded into the vector memory at the address 100.
    unsigned long long addr;
    addr = cscTester->PatternMemory()->getStartVmemAddress("Pat1");
    std::cout << "Pattern Pat1 is loaded at address " << addr << std::endl;
    \endcode
    Output: Pattern Pat1 is loaded at address 100
    */
    virtual unsigned long long getStartVmemAddress(const std::string& patternName) const = 0;

    /**
    This function returns the vector memory address of the first stop to be encountered when the pattern is started 
    from the given vector memory address. This function takes into consideration any user specified 
    stops inserted by cscTester->Seq()->insertStop() function as well as the 'Stop' instruction in the 
    original STIL file.
    \par Synopsis cscTester->PatternMemory()->getStopVmemAddress(const unsigned long long startVmemAddress)
    \param[in] startVmemAddress Start vector memory address
    \return unsigned long long -   Vector memory address of first stop 
    \par Example 
    \code
    // Assume that after vector memory address 5 the first stop instruction is at vector memory address 100.
    unsigned long long addr, startAddr = 5;
    addr = cscTester->PatternMemory()->getStopVmemAddress(startAddr);
    std::cout << "First stop instruction after address " << startAddr << " is at address " << addr << std::endl;
    \endcode
    Output: First stop instruction after address 5 is at address 100
    */
    virtual unsigned long long getStopVmemAddress(const unsigned long long startVmemAddress) const = 0;

    /**
    Returns the number of vectors in the specified pattern. 
    \par Synopsis cscTester->PatternMemory()->getSize(const std::string& patternName)
    \param[in] patternName Pattern name to get the size for
    \return unsigned long long -   Number of vectors in the pattern 
    \par Example 
    \code
    // Assume that there is a Pat1.pat pattern loaded into vector memory and that it 
    // contains 300 vectors.
    unsigned long long size;
    size = cscTester->PatternMemory()->getSize("Pat1");
    std::cout << size << " vectors in pattern Pat1" << std::endl;
    \endcode
    Output: 300 vectors in pattern Pat1
    */
    virtual unsigned long long getSize(const std::string& patternName) const = 0;

    /**
    Returns the name of the pattern that occupies the specified vector memory location. 
    \n The address could be specified for any position in the pattern from its beginning up 
    to the last vector. If the address is more than the pattern start address and less 
    than the pattern start address + pattern size, the address is inside the area occupied  by the pattern.
    If there are no patterns at the specified location, the function throws an exception.
    \par Synopsis cscTester->PatternMemory()->getPatternNameAtAddress(const unsigned long long vmemAddress)
    \param[in] vmemAddress Vector memory address
    \return std::string -   Name of the pattern 
    \par Example 
    \code
    // Assume that there is a Pat1.pat pattern loaded into vector memory at address 100 and that it contains 
    // 300 vectors.
    unsigned long long addr;
    addr = 100;
    std::cout << "Address " << addr << " is occupied by pattern " << cscTester->PatternMemory()->getPatternNameAtAddress(addr) << std::endl;
    addr = 399;
    std::cout << "Address " << addr << " is occupied by pattern " << cscTester->PatternMemory()->getPatternNameAtAddress(addr) << std::endl;
    addr = 400; 
    std::cout << "Address " << addr << " is occupied by pattern " << cscTester->PatternMemory()->getPatternNameAtAddress(addr) << std::endl;
    \endcode
    Output:
    \n Address 100 is occupied by pattern Pat1
    \n Address 399 is occupied by pattern Pat1
    \n CSCERROR:TestExec: No pattern found at vector memory address 0x190
    */
    virtual std::string getPatternNameAtAddress(const unsigned long long vmemAddress) const = 0;

    /**
    Returns the cycle count(s) at the specified vector of interest relative to the specified starting
    vector memory address. If the vector of interest is in a loop or repeat, then the returned vector
    will contain all the cycle counts that would be executed by the vector memory address of interest.
    \par Synopsis cscTester->PatternMemory()->getCycleCounts(const unsigned long long startVmemAddress, 
    <b>const unsigned long long vmemAddressOfInterest, std::vector<unsigned long long>& cycleCountList)</b>
    \param[in] startVmemAddress Vector memory start address
    \param[in] vmemAddressOfInterest Vector memory address relative to startVmemAddress
    \param[out] cycleCountList Cycle counts
    \arg CONDITION Cycle number 1 is associated with the parameter: startVmemAddress.
    \return void 
    \par Example 
    \code
    // Get the cycle count(s) that corresponds to the vector memory address 10 
    // relative to two different vector memory addresses.
    // Assume that vector 10 is repeated 5 times
    std::vector<unsigned long long> cycles;
    std::vector<unsigned long long>::iterator iter;
    cscTester->PatternMemory()->getCycleCounts(0,10, cycles);
    std::cout << "Cycle Counts for Vec: 10 relative to Vec: 0 - ";
    for (iter = cycles.begin(); iter < cycles.end(); iter++)
        std::cout << *iter << " ";
    }
    std::cout << std::endl;
    cscTester->PatternMemory()->getCycleCounts(10,10, cycles);
    cout << "Cycle Counts for Vec: 10 relative to Vec: 10 - ";
    for (iter = cycles.begin(); iter < cycles.end(); iter++)
        std::cout << *iter << " ";
    }
    std::cout << std::endl;
    \endcode
    Output:
    \n Cycle Counts for Vec: 10 relative to Vec: 0 - 11 12 13 14 15";
    \n Cycle Counts for Vec: 10 relative to Vec: 10 - 1 2 3 4 5";
    \n 
    */
    virtual void getCycleCounts(const unsigned long long startVmemAddress, const unsigned long long vmemAddressOfInterest,
        std::vector<unsigned long long>& cycleCountList) const = 0;
   
    /**
    Returns the vector memory address at the specified Cycle Count.
    \n
    \n Note: Cycle 1 is associated with vector memory address zero (0).
    \par Synopsis cscTester->PatternMemory()->getVmemAddressAtCycle(const unsigned long long startVmemAddress, 
    <b>const unsigned long long cycleCount)</b>
    \param[in] startVmemAddress Vector memory start address
    \param[in] cycleCount Cycle count
    \return unsigned long long -  Vector memory address corresponding to the specified cycle count
    \par Example 
    \code
    // Output the vector memory address that corresponds to cycle count 10
    // when the pattern burst starts from vector memory address 0.
    std::cout << cscTester->PatternMemory()->getVmemAddressAtCycle(0,10) << std::endl;
    std::cout << cscTester->PatternMemory()->getVmemAddressAtCycle(1,10) << std::endl;
    std::cout << cscTester->PatternMemory()->getVmemAddressAtCycle(5,0) << std::endl;
    std::cout << cscTester->PatternMemory()->getVmemAddressAtCycle(0,0) << std::endl;
    \endcode
    Output:  
    \n 10
    \n 11
    \n  6
    \n CSCERROR: TestExec: Cycle count 0 is invalid
    */
    virtual unsigned long long getVmemAddressAtCycle(
      const unsigned long long startVmemAddress,
      const unsigned long long cycleCount) const = 0;

#ifndef DOXYGEN_SHOULD_SKIP_THIS
   // This API is concealed
   // \par Conceal
   // Loads the specified pattern into the specified vector memory address and 
   // returns the next available vector memory address. 
   // 
   // The pattern should be listed in the 
   // job file currently loaded and should be linked with rest of the patterns listed 
   // in the job file. It's not allowed to load the same pattern into two different 
   // locations. A pattern can be reloaded only into the same vector memory location. 
   // \par Synopsis cscTester->PatternMemory()->load(const std::string & patternFileName, const unsigned long long vmemAddress)
   // \param[in] patternFileName: Name of the pattern file to load
   // \param[in] vmemAddress: Vector memory address to load at
   // \return unsigned long long -   Next available vector memory address 
   // \par Example 
   //  Description: This example shows the function's usage in a test program with 
   // the assumption that the Pat1.pat pattern is listed in the current job file, that it has not 
   // been loaded before, and that its size is 300.
   // <pre>
   // user_main()
   // {
   //     unsigned long long nextAddr;
   //     nextAddr = cscTester->PatternMemory()->load("Pat1.pat",5);
   //     std::cout << "Pattern Pat1.pat is loaded and next available vector memory address is " << nextAddr << std::endl;
   // } 
   //  Output: Pattern Pat1.pat is loaded and next available vector memory address is 305
   // </pre>
   //
    virtual unsigned long long load(const std::string & patternFileName, const unsigned long long vmemAddress) = 0;
#endif /* DOXYGEN_SHOULD_SKIP_THIS */

    /**
    This function returns the per-signal information object.
    \n
    \n Note: It accepts only elemental signals (not signal groups).
    \par Synopsis cscTester->PatternMemory()->Signal(const std::string& name)
    \param[in] name Signal name
    \return CSCPatternMemoryPerSignalInterface* - Object to access pattern memory information for individual signal
    \par Example 
    \code
    // Obtain object pointer for signal "Sig0"
    CSCPatternMemoryPerSignalInterface* pSignal = cscTester->Signal("Sig0");
    // Output the cross-reference name, scan chain name and scan cell offset. 
    // Here we assume that signal "Sig0" is a scan signal.
    std::string xrefName, chain;
    unsigned int cell;
    pSignal->getEDAFeedback(0,10, xrefName, chain, cell);
    std::cout <<  "EDA feedback information is :" << xrefName << ", " chain << ", " << cell << std::endl;
    \endcode
    */
    virtual CSCPatternMemoryPerSignalInterface* Signal(const std::string& name) = 0;

    /**
    Returns the address inside pattern memory of the given label. The label name should 
    be given in this form: "<pattern name>.<label name>". To get the pattern start address, 
    use "<pattern name>" as the label name parameter. If the label name is not found, 
    an exception is thrown. 
    \par Synopsis cscTester->PatternMemory()->getLabelAddress(const std::string& labelName)
    \param[in] labelName Label name in a form of "<pattern name>.<label name>"
    \return unsigned long long - Address of the specified label
    \par Example 
    \code
    // Returns vector memory address of label1 from pattern1
    unsigned long long labelAddr = cscTester->PatternMemory()->getLabelAddress("pattern1.label1");
    // Returns vector memory address where pattern1 starts
    unsigned long long patternAddr = cscTester->PatternMemory()->getLabelAddress("pattern1");
    \endcode
    */
    virtual unsigned long long getLabelAddress(const std::string& labelName) = 0;

    /**
    Associates a given label name with a given vector memory address. 
    \n
    \n Note: If the label name is already used, the name is associated 
    with the new location. If a name has not been used before, then a new 
    label is created.
    \par Synopsis cscTester->PatternMemory()->setLabelAtAddress(const unsigned long long vmemAddress, const std::string& labelName)
    \param[in] vmemAddress Vector memory address to be assigned to the label
    \param[in] labelName Label name
    \return void 
    \par Example 
    \code
    // Assume that pattern "pattern1" contains vector memory addresses 5 and 10.
    // Associate label "label1" with vector memory address 5
    cscTester->PatternMemory()->setLabelAtAddress(5, "label1");
    std::cout << "Label label1 is at address: " << cscTester->PatternMemory()->getLabelAddress("pattern1.label1") << std::endl;
    // Associate label "label1" with vector memory address 10
    cscTester->PatternMemory()->setLabelAtAddress(10, "label1");
    std::cout << "Label label1 is at address: " << cscTester->PatternMemory()->getLabelAddress("pattern1.label1") << std::endl;
    \endcode
    Output:
    \n Label label1 is at address: 5
    \n Label label1 is at address: 10
    */
    virtual void setLabelAtAddress(const unsigned long long vmemAddress, const std::string& labelName) = 0;

    /**
    Removes a given label name. If the label name doesn't exist, nothing happens. 
    \n
    \n Note: The label name should be given in this form: "<pattern name>.<label name>". 
    \n If the label name is given as simply "<pattern name>", nothing happens since 
    pattern name labels cannot be removed.
    \par Synopsis cscTester->PatternMemory()->removeLabel(const std::string& labelName)
    \param[in] labelName Label name in a form: "<pattern name>.<label name>"
    \return void 
    \par Example 
    \code
    // Assume that the pattern1 pattern contains vector memory address 5.
    // Add label1 label at vector memory address 5
    cscTester->PatternMemory()->setLabelAtAddress(5, "label1");
    std::vector<std::string> labels;
    // Get labels names at address 5
    cscTester->PatternMemory()->getLabelNamesAtAddress(5, labels);
    std::cout << "Number of labels at address 5 = " << labels.size() << std::endl;
    // Remove newly added label
    cscTester->PatternMemory()->removeLabel("pattern1.label1");
    // Get labels names at address 5
    cscTester->PatternMemory()->getLabelNamesAtAddress(5, labels);
    std::cout << "Number of labels at address 5 = " << labels.size() << std::endl;
    \endcode
    Output:
    \n Number of labels at address 5 = 1 - (if there were no other labels at the same address before)
    \n Number of labels at address 5 = 0 - (if there were no other labels at the same address before)
    */
    virtual void removeLabel(const std::string& labelName) = 0;

    /**
    This function returns the label names associated with the given vector memory address. Label names 
    are returned in this form: "<pattern name>.<label name>".
    \n
    \n Note: Returns an empty vector if the address is not associated with any label.
    \par Synopsis cscTester->PatternMemory()->getLabelNamesAtAddress(const unsigned long long vmemAddress, 
    <b>std::vector<std::string>& labelList)</b>
    \param[in] vmemAddress Vector memory address
    \param[out] labelList List of label names associated with the given vector memory address
    \return void 
    \par Example 
    \code
    // Associate label "label1" with vector memory address 5
    cscTester->PatternMemory()->setLabelAtAddress(5, "label1");
    // Associate label "label2" with vector memory address 5 (same address)
    cscTester->PatternMemory()->setLabelAtAddress(5, "label2");

    // Get label names at vector memory address 5
    std::vector<string> labels;
    cscTester->PatternMemory()->getLabelNamesAtAddress(5, labels);
    // Print them out
    std::vector<std::string>::iterator iter;
    for (iter = labels.begin(); iter != labels.end(); ++iter)
    {
        std::cout << "Found label " << *iter << std::endl;
    }
    \endcode
    Output:
    \n Found label pattern1.label1
    \n Found label pattern1.label2
    */
    virtual void getLabelNamesAtAddress(const unsigned long long vmemAddress,
        std::vector<std::string>& labelList) = 0;

#ifndef DOXYGEN_SHOULD_SKIP_THIS
   // This API is concealed
   // \par Conceal
   // Returns cross-reference number at given vector memory address.
   // TBD
   //
    virtual unsigned int getTagAtAddress(const unsigned long long vmemAddress) = 0;
#endif /* DOXYGEN_SHOULD_SKIP_THIS */

    /**
    Returns the sequencer instructions currently set at the specified vector memory address. 
    \n
    \n Note: Returns an OR'd mask of the possible instructions. The instructions 
    include, Halt bit, I,C,S bits, etc.
    \par Synopsis cscTester->PatternMemory()->getSeqInstructionAtAddress(const unsigned long long vmemAddress)
    \param[in] vmemAddress Vector memory address to get instructions
    \return CSCSeqInstrunctionFlags -  Sequencer instruction
    \arg SEQ_NONE - No sequencer instructions are found at the given address
    \arg SEQ_HALT - "Halt" bit is set at the given address
    \arg SEQ_IBIT - "Ignore" bit is set at the given address
    \arg SEQ_CBIT - "Compare" bit is set at the given address
    \arg SEQ_SBIT - "Strobe" bit is set at the given address 
    \par Example 
    \code
    // Insert a Halt bit at vector memory address 5
    cscTester->Seq()->insertStop(5);
    // Get sequencer instruction at address 5
    CSCSeqInstrunctionFlags instructions = cscTester->PatternMemory()->getSeqInstructionAtAddress(5);
    if (instructions & SEQ_HALT)
    {
        std::cout << "Halt bit is set" << std::endl;
    }
    else
    {
        std::cout << "Halt bit is not set" << std::endl;
    }
    \endcode
    Output: Halt bit is set
    */
    virtual CSC::DMD::CSCSeqInstrunctionFlags getSeqInstructionAtAddress(const unsigned long long vmemAddress) = 0;

    /**
    Sets the loop count at the specified vector memory address for the given nesting level. 
    \n
    \n Note: Only modifications of the loop count are allowed. No creation of a loop is supported.
    \par Synopsis cscTester->PatternMemory()->setLoopCountAtAddress(const unsigned long long vmemAddress, 
    <b>const unsigned int nestingLevel, const unsigned int loopCount)</b>
    \param[in] vmemAddress Vector memory address of the loop to modify
    \param[in] nestingLevel Nesting level of the loop to modify. 0 - the outermost loop, 1 - loop nested in the outermost level, etc.
    \param[in] loopCount New loop count value
    \return void 
    \par Example 
    \code
    // Assume that vector memory address 5 contains a loop.
    // Change loop count at vector memory address 5 to loop count 10
    cscTester->PatternMemory()->setLoopCountAtAddress(5, 0, 10);
    std::vector<unsigned int> loopCount;
    // Get loop count values for all nesting levels at the vector memory address 5
    cscTester->PatternMemory()->getLoopCountsAtAddress(5, loopCount);
    std::cout << "Loop count for nesting level 0 is " << loopCount[0] << std::endl;
    \endcode
    Output: Loop count for nesting level 0 is 10
    */
    virtual void setLoopCountAtAddress(const unsigned long long vmemAddress, 
        const unsigned int nestingLevel, const unsigned int loopCount) = 0;

    /**
    This function returns the loop count(s) at the specified vector memory address.
    \n
    \n Note: The vector returns the counts in nesting level order with the rule that the "Outer level 
    comes first".
    \par Synopsis cscTester->PatternMemory()->getLoopCountsAtAddress(const unsigned long long vmemAddress,
    <b>std::vector<unsigned int>& loopCount)</b>
    \param[in] vmemAddress Vector memory address of the loop to get
    \param[out] loopCount List of loop counts at all nesting levels. The first item 
    in the list represents the loop count at the outermost loop, second item - at the 
    loop nested inside the outmost loop, etc.
    \return void 
    \par Example 
    \code
    // Assume that vector memory address 5 contains a loop with count 10 ending at vector 20,
    // and that vector memory address 10 contains a loop with count 5 ending at vector 18.
    // Get loop count values for all nesting levels at the vector memory address 12
    std::vector<unsigned int> loopCount;
    cscTester->PatternMemory()->getLoopCountsAtAddress(12, loopCount);
    std::vector<unsigned int>::iterator iter;
    int count = 0;
    for (iter = loopCount.begin(); iter != loopCount.end(); ++iter)
    {
        std::cout << "Loop count for Address 12: "nesting level " << count << " = " << *iter << std::endl;
        count++;
    }
    \endcode
    Output:
    \n Loop count for Address 12: nesting level 0 = 10
    \n Loop count for Address 12: nesting level 1 =  5
    */
    virtual void getLoopCountsAtAddress(const unsigned long long vmemAddress, 
        std::vector<unsigned int>& loopCount) = 0;

    /**
    This function returns the name of the stil waveform table used to compile
    the vector loaded at a specified vector memory address.
    \par Synopsis cscTester->PatternMemory()->getWFTNameAtAddress(const unsigned long long vmemAddress, 
    <b>std::string& timingName, std::string& WFTName)</b>
    \param[in] vmemAddress Vector memory address
    \param[out] timingName Timing block used to compile this vector
    \param[out] WFTName WFT block used to compile this vector
    \return void 
    \par Example 
    \code
    std::string timingName;
    std::string WFTName;
    cscTester->PatternMemory()->getWFTNameAtAddress(5, timingName, WFTName);
    std::cout << "Timing Table: " << timingName << "; Waveform Table: " << WFTName << std::endl;
    \endcode
    Output: Timing Table: myFuncTiming; Waveform Table: wftstbPass
    */
    virtual void getWFTNameAtAddress(const unsigned long long vmemAddress,
        std::string& timingName, std::string& WFTName) = 0;

    /**
    Sets the specified WFCs to the specified absolute VMEM address in the order 
    used in the specified signal name list. If the space character or empty string 
    is given, the corresponding signal(s) will not be changed.
    \n
    \n Note: Data is changed for active sites only.
    \par Synopsis cscTester->PatternMemory()->setVectorDataAtAddress(const unsigned long long vmemAddress, 
    <b>const std::vector<std::string>& signalNameList, const std::vector<char>& WFCList)</b>
    \param[in] vmemAddress Vector memory address
    \param[in] signalNameList The list of signals to which the WFCs will be set
    \param[in] WFCList The list of WFCs to set the specified signals
    \return void 
    \par Example 
    \code
    std::vector<std::string> signalNameList;
    std::vector<char> WFCList;
    signalNameList.push_back("dp1_ch0");
    signalNameList.push_back("dp1_ch1");
    WFCList.push_back('0');
    WFCList.push_back('L');
    cscTester->PatternMemory()->setVectorDataAtAddress(5, signalNameList, WFCList);
    \endcode
    \see setVectorDataAtAddressAllSites
    */
    virtual void setVectorDataAtAddress(const unsigned long long vmemAddress,
        const std::vector<std::string>& signalNameList, const std::vector<char>& WFCList) = 0;

    /**
    Returns WFCs at the specified absolute VMEM address in the order specified in the signal name list.
    \n
    \n Note: In some cases the WFC returned may be different than what was entered in the STIL file.
    This is because the hardware interprets the WFC based on the programmed data and not the STIL file entry.
    For example, if a "P" is found in the STIL file and the previous vector for the signal is a "0", 
    the API may return "0" if that is the first WFC in the waveform table that matches the actual 
    programmed data.
    
    \par Synopsis cscTester->PatternMemory()->getVectorDataAtAddress(const unsigned long long vmemAddress, 
    <b>const std::vector<std::string>& signalNameList, std::vector<char>& WFCList)</b>
    \param[in] vmemAddress Vector memory address
    \param[in] signalNameList The list signals
    \param[out] WFCList The list of WFCs returned for the signalNameList
    \return void 
    \par Example 
    \code
    std::vector<std::string> signalNameList;
    std::vector<std::string>::iterator Spos;
    std::vector<char> WFCList;
    signalNameList.push_back("dp1_ch0");
    signalNameList.push_back("dp1_ch1");
    cscTester->PatternMemory()->getVectorDataAtAddress(5, signalNameList, WFCList);
    unsigned int i = 0;
    for (Spos = signalNameList.begin(); Spos != signalNameList.end(); ++Spos) {
        std::cout << *Spos << " = " << WFCList[i] << std::endl;
        i++;
    }
    \endcode
    Output:
    \n dp1_ch0 = 0
    \n dp1_ch1 = L
    */
    virtual void getVectorDataAtAddress(const unsigned long long vmemAddress,
        const std::vector<std::string>& signalNameList, std::vector<char>& WFCList) = 0;

    /**
    Returns the WFCs that can be assigned to the specified signal at the specified absolute 
    vector memory address.
    \par Synopsis cscTester->PatternMemory()->getCandidateVectorDataAtAddress(const unsigned long long vmemAddress,
    <b>const std::string& signalName, std::vector<char>& WFCList)</b>
    \param[in] vmemAddress Vector memory address
    \param[in] signalName The name of the signal
    \param[out] WFCList The list of WFCs
    \return void 
    \par Example
    \code
    std::string signalName;
    std::vector<char> WFCList;
    std::vector<char>::iterator wfcPos;
    cscTester->PatternMemory()->getCandidateVectorDataAtAddress(5, "dp1_ch1", WFCList);
    std::cout << "WFC's for dp1_ch1 = ";
    for (wfcPos = WFCList.begin(); wfcPos != WFCList.end(); ++wfcPos) {
        std::cout << *wfcPos;
    }
    std::cout << std::endl;
    \endcode
    */
    virtual void getCandidateVectorDataAtAddress(
                                               // Description: The absolute VMEM address
                                               // Direction: Pass-In
                                               // Unit: N/A
                                               const unsigned long long vmemAddress,
                                               // Description: The signal for which the candidate WFCs are to be taken
                                               // Direction: Pass-In
                                               // Unit: N/A
                                               const std::string& signalName,
                                               // Description: The list of possible WFCs that can be set to the hardware
                                               // Direction: Pass-Out
                                               // Unit: N/A
                                               std::vector<char>& WFCList) = 0;

    /**
    Returns the file name of the STIL file that contains the specified pattern. 
    Only the file name and not its location is returned.
    If the pattern is not found, an exception is thrown.
    \par Synopsis cscTester->PatternMemory()->getPatternFileName(const std::string& patternName)
    \param[in] patternName Pattern name to search for
    \return std::string - Pattern file name
    \par Example 
    \code
    // Assume that /user/local/my.stil file contains myPat pattern
    std::string fileName = cscTester->PatternMemory()->getPatternFileName("myPat");
    std::cout << "myPat pattern is contained in " << fileName << " file" << std::endl; 
    \endcode
    Output:
    \n myPat pattern is contained in my.stil file 
    */
    virtual std::string getPatternFileName(const std::string& patternName) = 0;

    /**
    Sets the Ignore fail bit masking failures at the specified vector memory address.
    \par Synopsis cscTester->PatternMemory()->maskFailAtAddress(const unsigned long long vmemAddress)
    \param[in] vmemAddress Vector memory address to set the bit
    \return void 
    \par Example 
    \code
    // Set Ignore fail bit at vector memory address 5
    cscTester->PatternMemory()->maskFailAtAddress(5);

    // print status
    if (cscTester->PatternMemory()->getFailMaskStatus(5) == MASK_SET)
        std::cout << "Ignore fail mask is set" << std::endl;
    else
        std::cout << "Ignore fail mask is not set" << std::endl;

    // Reset Ignore fail bit at vector memory address 5
    cscTester->PatternMemory()->unmaskFailAtAddress(5);

    // print status
    if (cscTester->PatternMemory()->getFailMaskStatus(5) == MASK_SET)
        std::cout << "Ignore fail mask is set" << std::endl;
    else
        std::cout << "Ignore fail mask is not set" << std::endl;
    \endcode
    Output:
    \n Ignore fail mask is set
    \n Ignore fail mask is not set
    \see unmaskFailAtAddress()
    */
    virtual void maskFailAtAddress(const unsigned long long vmemAddress) = 0;

    /**
    Resets the Ignore fail bit unmasking failures at the specified vector memory address.
    \par Synopsis cscTester->PatternMemory()->unmaskFailAtAddress(const unsigned long long vmemAddress)
    \param[in] vmemAddress Vector memory address to reset the bit
    \return void 
    \par Example 
    \see Detailed example in maskFailAtAddress()
    */
    virtual void unmaskFailAtAddress(const unsigned long long vmemAddress) = 0;

    /**
    Reads back the hardware and returns the current status of the fail mask at the specified address.
    \par Synopsis cscTester->PatternMemory()->getFailMaskStatus(const unsigned long long vmemAddress)
    \param[in] vmemAddress Vector memory address to get bit status
    \return CSCMaskStatus -  Fail bit status
    \arg MASK_SET - Ignore fail mask is set
    \arg MASK_UNSET - Ignore fail mask is not set
    \see Detailed example in maskFailAtAddress()
    \n unmaskFailAtAddress()
    */
    virtual CSC::DMD::CSCMaskStatus getFailMaskStatus(const unsigned long long vmemAddress) = 0;

    /**
    Returns the list of the STIL file names loaded into pattern memory. Only the file names and not their
    locations are returned.
    \par Synopsis cscTester->PatternMemory()->getLoadedPatternFileNames(std::vector<std::string>& fileNameList)
    \param[out] fileNameList List of STIL file names loaded in current job
    \return void
    \par Example 
    \code
    // Assume that /user/local/dpinFuncTest1.pat, dpinFuncTest2.pat and dpinFuncTest3.pat are loaded
    std::vector<std::string> fileNameList;
    std::vector<std::string>::iterator fpos;
    cscTester->PatternMemory()->getLoadedPatternFileNames(fileNameList);
    for (fpos = fileNameList.begin(); fpos != fileNameList.end(); ++fpos) {
        std::cout << *fpos << std::endl;
    }
    \endcode
    Output:
    \n dpinFuncTest1.pat
    \n dpinFuncTest2.pat
    \n dpinFuncTest3.pat
    */
   virtual void getLoadedPatternFileNames(std::vector<std::string>& fileNameList) = 0;

    /**
    Returns the list of the pattern block names as loaded by the specified STIL file.
    \par Synopsis cscTester->PatternMemory()->getPatternNamesInFile(const std::string& patternFileName,
    <b>std::vector<std::string>& patternNameList)</b>
    \param[in] patternFileName Name of the STIL file name
    \param[out] patternNameList List of pattern names
    \return void
    \par Example     
    \code
    std::vector<std::string> fileNameList;
    std::vector<std::string>::iterator fpos;
    cscTester->PatternMemory()->getLoadedPatternFileNames(fileNameList);
    for (fpos = fileNameList.begin(); fpos != fileNameList.end(); ++fpos) {
        std::vector<std::string> patNameList;
        std::vector<std::string>::iterator ppos;
        std::cout << *fpos << endl;
        cscTester->PatternMemory()->getPatternNamesInFile(*fpos, patNameList);
        for (ppos = patNameList.begin(); ppos != patNameList.end(); ++ppos) {
            std::cout << "\t" << *ppos << endl;
        }
    }
    \endcode
    Output:
    \n dpinFuncTest1.pat
    \n     FuncPattern1
    \n dpinFuncTest2.pat
    \n     FuncPattern2
    \n dpinFuncTest3.pat
    \n     FuncPattern3
    */
   virtual void getPatternNamesInFile(const std::string& patternFileName, 
        std::vector<std::string>& patternNameList) = 0;

    /**
    Returns the list of the scan chain names as loaded by the scan structure block(s) in the specified 
    STIL file name. If there are no scan structure blocks for a scan chain, default names are applied.
    \par Synopsis cscTester->PatternMemory()->getScanChainNamesInFile(const std::string& patternFileName, 
    <b>std::vector<std::string>& scanChainNameList)</b>
    \param[in] patternFileName Name of the STIL file name
    \param[out] scanChainNameList List of scan chain names
    \return void
    \par Example
    \code
    std::vector<std::string> fileNameList;
    std::vector<std::string>::iterator fpos;
    cscTester->PatternMemory()->getLoadedPatternFileNames(fileNameList);
    for (fpos = fileNameList.begin(); fpos != fileNameList.end(); ++fpos) {
        std::vector<std::string> scanChainList;
        std::vector<std::string>::iterator spos;
        std::cout << *fpos << std::endl;
        cscTester->PatternMemory()->getScanChainNamesInFile(*fpos, scanChainList);
        for (spos = scanChainList.begin(); spos != scanChainList.end(); ++spos) {
            std::cout << "\t" << *spos << std::endl;
        }
    }
    \endcode
    Output:
    \n dpinScanTest1.pat
    \n     test1_scan_chain_01
    \n     test1_scan_chain_02
    \n     test1_scan_chain_03
    \n dpinScanTest2.pat
    \n     test2_scan_chain_04
    \n dpinFuncTest3.pat
    \n     test3_scan_chain_05
    \n     test3_scan_chain_06
    */
    virtual void getScanChainNamesInFile(const std::string& patternFileName, std::vector<std::string>& scanChainNameList) = 0;

    /**
    This sets the specified WFCs to a specified absolute VMEM address in the order 
    specified in the signal name list. If the space character or empty string 
    is given, the corresponding signal will not be changed. Data is changed
    in all sites, even disabled and inactive ones.
    \par Synopsis cscTester->PatternMemory()->setVectorDataAtAddressAllSites(const unsigned long long vmemAddress, 
    <b>const std::vector<std::string>& signalNameList, const std::vector<char>& WFCList)</b>
    \param[in] vmemAddress Vector memory address
    \param[in] signalNameList The list of signals to which the WFCs will be set
    \param[in] WFCList The list of WFCs to set the specified signals
    \return void 
    \par Example
    \code
    std::vector<std::string> signalNameList;
    std::vector<char> WFCList;
    signalNameList.push_back("dp1_ch0");
    signalNameList.push_back("dp1_ch1");
    WFCList.push_back('0');
    WFCList.push_back('L');
    cscTester->PatternMemory()->setVectorDataAtAddressAllSites(5, signalNameList, WFCList);
    \endcode
    \see setVectorDataAtAddress
    */
    virtual void setVectorDataAtAddressAllSites(const unsigned long long vmemAddress,
        const std::vector<std::string>& signalNameList, const std::vector<char>& WFCList) = 0;

    /**
    Determine if the specified vector memory address is the start of a loop.
    \par Synopsis cscTester->PatternMemory()->isAddressLoopStart(const unsigned long long vmemAddress)
    \param[in] vmemAddress Vector memory address
    \return bool - True if the address is the start of a loop; false otherwise
    */
    virtual bool isAddressLoopStart(const unsigned long long vmemAddress) const = 0;

    /**
    Determine if the specified vector memory address is the end of a loop. For single
    vector loops (repeats), the same address is both a loop start and a loop end.
    \par Synopsis cscTester->PatternMemory()->isAddressLoopEnd(const unsigned long long vmemAddress)
    \param[in] vmemAddress Vector memory address
    \return bool - True if the address is the end of a loop; false otherwise
    */
    virtual bool isAddressLoopEnd(const unsigned long long vmemAddress) const = 0;

    /**
    Determine if there is scan data associated with the specified vector memory address.
    \par Synopsis cscTester->PatternMemory()->isScanAtAddress(const unsigned long long vmemAddress)
    \param[in] vmemAddress Vector memory address
    \return bool - True if there is scan data asscociated with the address; false otherwise
    */
    virtual bool isScanAtAddress(const unsigned long long vmemAddress) const = 0;

    /**
    Determine if there is DSM data associated with the specified vector memory address.
    \par Synopsis bool cscTester->PatternMemory()->isAddressDSM(const unsigned long long vmemAddress)
    \param[in] vmemAddress Vector memory address
    \return bool - true if there is DSM data associated with the address; false otherwise
    */
    virtual bool isAddressDSM(const unsigned long long vmemAddress) const = 0;

    /**
    Get the number of cycles sourced from DSM at at the specified vector memory address.
    \par Synopsis unsigned int cscTester->PatternMemory()->getDataSourceCyclesAtAddress(const unsigned long long vmemAddress)
    \param[in] vmemAddress vector memory address
    \return unsigned int - number of DSM cycles 
    */
    virtual unsigned int getDataSourceCyclesAtAddress(const unsigned long long vmemAddress) = 0;

    /**
    Get the active scan signals at the specified vector memory address.
    \par Synopsis cscTester->PatternMemory()->getScanSignalsNamesAtAddress(const unsigned long long vmemAddress, 
    <b>std::vector<std::string>&signalNames)</b>
    \param[in] vmemAddress Vector memory address
    \param[out] signalNames The active scan signal names
    \return void 
    */
    virtual void getScanSignalNamesAtAddress(
      const unsigned long long vmemAddress,
      std::vector<std::string>& signalNames) const = 0;

    /**
    Get the scan data for a single scan channel at the specified vector memory address.
    \par Synopsis cscTester->PatternMemory()->getScanDataAtAddress(const unsigned long long vmemAddress, 
    <b>const std::string& signalName, std::vector<char>& data)</b>
    \param[in] vmemAddress Vector memory address
    \param[in] signalName The scan signal name
    \param[out] data The scan data
    \return void 
    */
    virtual void getScanDataAtAddress(const unsigned long long vmemAddress,
      const std::string& signalName, std::string& data) const = 0;

    /**
    Sets the data for the scan signal at the specified address.  The
    scan data must be the same length as currently loaded in memory.
    \n
    \n Note: Data is changed for active sites only.
    \par Synopsis cscTester->PatternMemory()->setScanDataAtAddress(const unsigned long long vmemAddress, 
    <b>const std::string& signalName, const std::string& data)</b>
    \param[in] vmemAddress Vector memory address
    \param[in] signalName Scan signal name
    \param[in] data Scan data
    \return void 
    \par Example 
    \code
    // Assume the scan chain length for ScanIn1 is three (3)
    std::string scanData;
    cscTester->PatternMemory()->getScanDataAtAddress(5, "ScanIn1", scanData);
    scanData.replace(0, 3, "HLH");
    cscTester->PatternMemory()->setScanDataAtAddress(5, "ScanIn1", scanData);
    \endcode
    \see setScanDataAtAddressAllSites
    */
    virtual void setScanDataAtAddress(const unsigned long long vmemAddress,
     const std::string& signalName, const std::string& data) = 0;

    /**
    Sets the data for the scan signal at the specified address.  The scan
    data must be the same length as currently loaded in memory.
    \n
    \n Note: Data is changed for all sites, even disabled and inactive ones.
    \par Synopsis cscTester->PatternMemory()->setScanDataAtAddressAllSites(const unsigned long long vmemAddress, 
    <b>const std::string& signalName, const std::string& data)</b>
    \param[in] vmemAddress Vector memory address
    \param[in] signalName Scan signal name
    \param[in] data Scan data
    \return void 
    \par Example 
    \code
    // Assume the scan chain length for ScanIn1 is three (3)
    std::string scanData;
    cscTester->PatternMemory()->getScanDataAtAddress(5, "ScanIn1", scanData);
    scanData.replace(0, 3, "HLH");
    cscTester->PatternMemory()->setScanDataAtAddressAllSites(5, "ScanIn1", scanData);
    \endcode
    \see setScanDataAtAddress
    */
    virtual void setScanDataAtAddressAllSites(const unsigned long long vmemAddress,
     const std::string& signalName, const std::string& data) = 0;

    /**
    Determine if vector memory address is an APG launch point.
    \par Synopsis cscTester->PatternMemory()->isAddressAPGLaunch(const unsigned long long vmemAddress)
    \param[in] vmemAddress Vector memory address
    \return bool - True if vector memory address is an APG launch point
    */
    virtual bool isAddressAPGLaunch(const unsigned long long vmemAddress) const = 0;

    /**
    Get the APG pattern name to launch at this vector memory address
    \par Synopsis cscTester->PatternMemory()->getAPGPatternNameAtAddress(const unsigned long long vmemAddress)
    \param[in] vmemAddress Vector memory address
    \return std::string - The APG pattern to launch at this vector memory adddress
    \par Example 
    \code
    if (cscTester->PatternMemory()->isAddressAPGLaunch(vmemAddr) == true) {
        std::cout << "vmemAddr: " << vmemAddr << " APG Pattern Name: "
          << cscTester->PatternMemory()->getAPGPatternNameAtAddress(vmemAddr)
          << std::endl;
    }
    \endcode
    */
    virtual std::string getAPGPatternNameAtAddress(const unsigned long long vmemAddress) const = 0;

    /**
    Get the APG waveform table names.
    \par Synopsis cscTester->PatternMemory()->getAPGWFTNamesAtAddress(const unsigned long long vmemAddress, std::vector<std::string>& WFTNames)
    \param[in] vmemAddress Vector memory address
    \param[out] WFTNames List of waveform table names
    \return void 
    \par Example 
    \code
    if (cscTester->PatternMemory()->isAddressAPGLaunch(vmemAddr) == true) {
        std::cout << "vmemAddr: " << vmemAddr << " WaveformTables: ";
        std::vector<std::string>WFTNames;
        cscTester->PatternMemory()->getAPGWFTNamesAtAddress(vmemAddr, WFTNames);
        for (std::vector<std::string>::const_iterator pos = WFTNames.begin();
          pos != WFTNames.end(); ++pos) {
            if (pos != WFTNames.begin()) {
                std::cout << ", ";
            }
            std::cout << *pos;
        }
        std::cout << std::endl;
    }
    \endcode
    */
	virtual void getAPGWFTNamesAtAddress(const unsigned long long vmemAddress,
      std::vector<std::string>& WFTNames) const = 0;

    /**
    Returns WFCs for the APG condition vector at the specified absolute VMEM address in the order specified in the signal name list.
    \par Synopsis cscTester->PatternMemory()->getAPGConditionVectorDataAtAddress(const unsigned long long vmemAddress, 
    <b>const std::vector<std::string>& signalNameList, std::vector<char>& WFCList)</b>
    \param[in] vmemAddress Vector memory address
    \param[in] signalNameList The list signals
    \param[out] WFCList The list of WFCs returned for the signalNameList
    \return void 
    */
    virtual void getAPGConditionVectorDataAtAddress(const unsigned long long
      vmemAddress, const std::vector<std::string>& signalNameList,
      std::vector<char>& WFCList) const = 0;

    /**
    Determine if the specified vector memory address is the start of a match loop.
    \par Synopsis cscTester->PatternMemory()->isAddressMatchLoopStart(const unsigned long long vmemAddress)
    \param[in] vmemAddress Vector memory address
    \return bool - True if the address is the start of a match loop; false otherwise
    */
    virtual bool isAddressMatchLoopStart(const unsigned long long vmemAddress) const = 0;

    /**
    Determine if the specified vector memory address is the end of a match loop. For match loops of a single vector,
    the same address is both a match loop start and a match loop end.
    \par Synopsis cscTester->PatternMemory()->isAddressMatchLoopEnd(const unsigned long long vmemAddress)
    \param[in] vmemAddress Vector memory address
    \return bool - True if the address is the end of a match loop; false otherwise
    */
    virtual bool isAddressMatchLoopEnd(const unsigned long long vmemAddress) const = 0;

    /**
    Returns timeout of a match loop.
    \par Synopsis cscTester->PatternMemory()->getMatchTimeoutAtAddress(const unsigned long long vmemAddress)
    \param[in] vmemAddress Vector memory address
    \return unsigned int - The match loop timeout count 
    */
    virtual unsigned int getMatchTimeoutAtAddress(const unsigned long long
      vmemAddress) const = 0;

    /**
    Returns the cycle count(s) at the specified vector of interest relative to the specified starting
    vector memory address. If the vector of interest is in a loop or repeat, then the returned vector
    will contain the cycle counts that would be executed by the vector memory address of interest.
    \n \n Note: The maximum size of the returned vector can be specified using the listLengthLimit parameter.
    \par Synopsis cscTester->PatternMemory()->getCycleCounts(const unsigned long long startVmemAddress, 
    <b>const unsigned long long vmemAddressOfInterest, std::vector<unsigned long long>& cycleCountList, const unsigned int listLengthLimit)</b>
    \param[in] startVmemAddress Vector memory start address
    \param[in] vmemAddressOfInterest Vector memory address relative to startVmemAddress
    \param[out] cycleCountList Cycle counts
    \arg CONDITION Cycle number 1 is associated with the parameter: startVmemAddress.
    \param[in] listLengthLimit maximum number of cycle counts to return in cycleCountList
    \return void 
    \par Example 
    \code
    // Get the cycle count(s) that corresponds to the vector memory address 10 
    // relative to two different vector memory addresses.
    // Assume that vector 10 is repeated 100 times
    std::vector<unsigned long long> cycles;
    std::vector<unsigned long long>::iterator iter;
    cscTester->PatternMemory()->getCycleCounts(0,10, cycles, 5); // up to first 5 only
    std::cout << "Cycle Counts for Vec: 10 relative to Vec: 0 - ";
    for (iter = cycles.begin(); iter < cycles.end(); iter++)
        std::cout << *iter << " ";
    }
    std::cout << std::endl;
    cscTester->PatternMemory()->getCycleCounts(10,10, cycles, 5); // up to first 5 only
    cout << "Cycle Counts for Vec: 10 relative to Vec: 10 - ";
    for (iter = cycles.begin(); iter < cycles.end(); iter++)
        std::cout << *iter << " ";
    }
    std::cout << std::endl;
    \endcode
    Output:
    \n Cycle Counts for Vec: 10 relative to Vec: 0 - 11 12 13 14 15";
    \n Cycle Counts for Vec: 10 relative to Vec: 10 - 1 2 3 4 5";
    \n 
    */

#ifndef DOXYGEN_SHOULD_SKIP_THIS
	/**
	Learn an pattern in pattern memory.
    \par Synopsis cscTester->PatternMemory()->learn(const std::string&
	  patternName, const std::string& wfcMapFile, const std::string&
	  wfcMapName, const std::string& logFile)
	\param [in] patternName Name of pattern to learn.
	\param [in] wfcMapFile Path to the WFC replacement map file. If empty, the
	            automatic WFC replacement algorithm will be used.
	\param [in] wfcMapName Name of WFC replacement map. If empty and wfcMapFile
                is specified, the unnamed map will be used if found.
	\param [in] logFile Path to optional log file.
    \return void 
	*/
	virtual void learn(const std::string& patternName, const std::string&
	  wfcMapFile, const std::string& wfcMapName, const std::string& logFile)
	  = 0;
#endif /* DOXYGEN_SHOULD_SKIP_THIS */

    /**
    Determine if the specified vector memory address is an idle vector.
    \par Synopsis cscTester->PatternMemory()->isAddressIdleVector(const unsigned long long vmemAddress)
    \param[in] vmemAddress Vector memory address
    \return bool - True if the address is an idle vector; false otherwise
    */
    virtual bool isAddressIdleVector(const unsigned long long vmemAddress) const = 0;

   /**
   This is a public interface. It replaces memory vectors with loops. Only 2 nested levels of loops are supported. 
   The function does not allow creating more than one loop starting from the same vector memory address. 
   Also, loops cannot end on the same vector either. At least one vector before loop end needs to be a regular parallel vector.
   \par Synopsis cscTester->PatternMemory()->insertLoop(const unsigned long long startAddr, const unsigned long long  endAddr, const unsigned int count )
   \param[in] startAddr    Start vector memory address of loop / repeat.
   \param[in] endAddr      End vector memory address of loop / repeat. If startAddr and endAddr are the same address, then this is a repeat.
   \param[in] count        Loop count. Count must be greater one.
   */
   virtual void insertLoop(
       const unsigned long long startAddr, 
       const unsigned long long  endAddr, 
       const unsigned int count ) = 0;

   /**
   This is a public interface. It removes any loop/repeats, if existed, at the specified address. 
   This function works both with loops created with via replaceVectorWithLoop function or by STIL data.
   \par Synopsis cscTester->PatternMemory()->removeLoop( const unsigned long long startAddr )
   \param[in] startAddr    Start vector memory address of loop / repeat.
   */
   virtual void removeLoop( const unsigned long long startAddr ) = 0;
    virtual void getCycleCounts(const unsigned long long startVmemAddress, const unsigned long long vmemAddressOfInterest,
       std::vector<unsigned long long>& cycleCountList, const unsigned int listLengthLimit) const = 0;


};

#endif  //  __CSCPM_PATTERNMEMORYINTERFACE_H__


