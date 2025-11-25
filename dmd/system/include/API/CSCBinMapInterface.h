#ifndef _BIN_MAP_INTERFACE_H_
#define _BIN_MAP_INTERFACE_H_

#include <string>
#include <vector>

/**
   Bin Map interface class.
   Gives the user access to the Soft Bin to Hard Bin mappings as defined 
   in the .binmap file associated with the loaded Job. 
   A bin map consists of the following information:
   \n Soft Bin Name, Hard Bin Number and Description.
   \n Note: There must be exactly one bin map for each of the Soft Bins defined in the .bindef
   Bin Definition file that is also associated with the loaded job.
   \n Categorized bin definitions use the syntax: "<category name>.<soft bin name>"
   in the bin map file.
   \n
   \n Note: There is a global bin definition named "CSC_UNDEFINED" with hard bin zero
   assigned to it.
   \see CSCBinDefsInterface *
 */
class CSCBinMapInterface {
public:
    virtual ~CSCBinMapInterface() {}

    /**
     Returns the hard bin number assigned to the specified soft bin name.
     \par Synopsis cscExec->BinMap()->getHardBinNumber(const std::string &softBinName)
     \param[in] softBinName soft bin name
     \par Example
     \code
     unsigned int binNum = cscExec->BinMap()->getHardBinNumber("pass_1");
     \endcode
     */
    virtual unsigned int getHardBinNumber(const std::string &softBinName) = 0;

    /**
       Returns a list of all hard bin numbers defined in the Bin Map.
       \par Synopsis cscExec->BinMap()->getHardBinNumbers(std::vector<unsigned int> &hardBinNumbers);
       \param[out] hardBinNumbers hard bin numbers that are defined
       \par Example
       \code
       std::vector<unsigned int> hardBins;
       std::vector<unsigned int>::iterator hPos;
       cscExec->BinMap()->getHardBinNumbers(hardBins);
       cout << "Hard Bins Defined: ";
       for (hPos* = hardBins.begin(); hPos* != hardBins.end(); ++hPos)
       {
           cout << *hPos << " ";
       }
       cout << endl;
       \endcode
       Output:
       Hard Bins Defined: 0 1 2 10 11
    */
    virtual void getHardBinNumbers(std::vector<unsigned int> &hardBinNumbers) = 0;
};

#endif
