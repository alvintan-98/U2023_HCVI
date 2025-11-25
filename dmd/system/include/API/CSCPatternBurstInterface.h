#ifndef CSC_PATTERN_BURST_INTERFACE_H
#define CSC_PATTERN_BURST_INTERFACE_H

#include <string>
#include <vector>

/**
   Description:
   \n The Pattern Burst interface class defines the interfaces allowing users to access 
   the PatternBurst APIs. It is a pure abstract interface class which gets exposed 
   and included in the end user's test program to enable access to the Pattern Burst API's.
   \n The Pattern Bursts are defined in Pattern Burst blocks in the STIL files loaded with the Job.
   A Pattern Burst block defines the Patterns to run when a Pattern Exec is executed.
 */
class CSCPatternBurstInterface 
{
public:
    virtual ~CSCPatternBurstInterface() {}

    /**
       Returns the pattern names specified in the Pattern Burst
       \par Synopsis cscExec->PatternBurst()->getPatternNames(std::vector<std::string> &names)
       \param[out] names vector containing the pattern names
       \return void
       \par Example
       \code
       std::vector <std::string> patNames;
       std::vector <std::string>::iterator pattern;
       cscExec->PatternBurst("myPatternBurst")->getPatternNames(patNames);
       std::cout << "Pattern Names specified in myPatternBurst:" << std::endl;
       for (pattern = patNames.begin(); pattern != patNames.end(); ++ pattern)
       std::cout << *pattern << std::endl;
       \endcode
    */
    virtual void getPatternNames(std::vector<std::string> &names) =0;

};

#endif
