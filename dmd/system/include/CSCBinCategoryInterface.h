#ifndef _CSC_BIN_CATEGORY_H_
#define _CSC_BIN_CATEGORY_H_

#include <vector>
#include <string>
#include "CscDmdApi.h"

/**
   Description:
   \n The Bin Category interface class defines the interfaces allowing users to access 
   the Bin Category APIs. It is a pure abstract interface class which gets exposed 
   and included in the end user's test program to enable access to the Bin Category API's.
 */
class CSCBinCategoryInterface 
{
public:
    virtual ~CSCBinCategoryInterface() {}

  /**
       Returns the soft bin names for all bin definition in the category.
       \par Synopsis cscExec->BinDefs()->Category()->getSoftBinNames(std::vector<std::string> &nameList).
       \param[out] nameList soft bin names
       \return void
       \par Example 
       \code
       vector<string> softNames;
       vector<string>::iterator names;
       cscExec->BinDefs()->Category("Cat1")->getSoftBinNames(softNames);
       for (names = softNames.begin(); names != softNames.end(); ++names)
       {
           cout << *names << endl;
       }
       \endcode
       Output:
       \n PASS_1
       \n PASS_2
       \n FAIL_1
       \n FAIL_2
    */
    virtual void getSoftBinNames(std::vector<std::string> &nameList) = 0;

    /**
       Returns the soft bin number associated with the specifed soft bin name in the category.
     \par Synopsis cscExec->BinDefs()->Category()->getSoftBinNumber(const std::string &name).
     \param[in] name soft bin name of interest
     \return int soft bin number
     \par Example 
     \code
     vector<string> softNames;
     vector<string>::iterator names;
     cscExec->BinDefs()->Category("Cat1")->getSoftBinNames(softNames);
     for (names = softNames.begin(); names != softNames.end(); ++names)
     {
         cout << *names << ":" << 
	     cscExec->BinDefs()->Category("myCategory")->getSoftBinNumber(*names) << endl;
     }
     \endcode
       Output:
       \n PASS_1:2
       \n PASS_2:3
       \n FAIL_1:11
       \n FAIL_2:12
    */
    virtual signed int getSoftBinNumber(const std::string &name) const = 0;

    /**
       Returns the soft bin attribute associated with the specified soft bin name in the category.
    \par Synopsis cscExec->BinDefs()->Category()->getAttribute(const std::string &name).
    \param[in] name soft bin name of interest
    \return CSCControlFlags 
    \arg PASS a pass bin
    \arg FAIL a fail bin
     \par Example 
     \code
     vector<string> softNames;
     vector<string>::iterator names;
     cscExec->BinDefs()->Category("Cat1")->getSoftBinNames(softNames);
     for (names = softNames.begin(); names != softNames.end(); ++names)
     {
         if (cscExec->BinDefs()->Category("Cat1")->getAttribute(*names) == PASS)
             cout << *names << ":" << 
	        cscExec->BinDefs()->Category("Cat1")->getSoftBinNumber(*names) << ":PASS" << endl;
	 else
	        cscExec->BinDefs()->Category("Cat1")->getSoftBinNumber(*names) << ":FAIL" << endl;
     }
     \endcode
       Output:
       \n PASS_1:2:PASS
       \n PASS_2:3:PASS
       \n FAIL_1:11:FAIL
       \n FAIL_2:12:FAIL
   */
    virtual CSC::DMD::CSCControlFlags getAttribute(const std::string &name) const = 0;

    /**
       Returns the soft bin description associated with the specified soft bin name in the category.
       \par Synopsis cscExec->BinDefs()->Category()->getDescription(const std::string &softBinName)
       \param[in] softBinName the soft bin name of interest
       \return std::string bin description
       \par Example
       \code
       vector<string> softNames;
       vector<string>::iterator names;
       cscExec->BinDefs()->Category("Cat1")->getSoftBinNames(softNames);
       for (names = softNames.begin(); names != softNames.end(); ++names)
       {
           // If description is emtpy provide a default
	   if (cscExec->BinDefs()->Category("Cat1")->getDescription(*names).empty())
	     cout << *names << ":default bin" << endl;
	   else 
	     cout << *names << ":" << 
	       cscExec->BinDefs()->Category("Cat1")->getDescription(*names) << endl;
       }
       \endcode
       Output:
       \n PASS_1:default bin
       \n PASS_2:secondary pass
       \n FAIL_1:soft fail
       \n FAIL_2:default bin
     */
    virtual std::string getDescription(const std::string &softBinName) const = 0;
};

#endif
