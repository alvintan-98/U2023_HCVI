#ifndef _CSC_BIN_DEFS_H_
#define _CSC_BIN_DEFS_H_

#include <vector>
#include <string>
#include "CSCBinCategoryInterface.h"

/**
   Bin Definition Interface class.
   Gives the user access to the Soft Bins defined in the .bindef file associated with
   the loaded Job. A bin definition consists of the following information:
   \n Soft Bin Name, Soft Bin Number, Bin Attribute (PASS/FAIL) and Description.
   \n The bin definitions may be categorized however there is a global bin definition 
   with no category name created by default that defines the soft bin name "CSC_UNDEFINED"
   with soft bin number zero assigned to it. Therefore bin number zero is reserved and
   cannot be reassigned. The user may add bin definitions to the default category 
   as well as add categories with their own bin definitions to the .bindef file.
   \n
   \n Note: A Bin Map file that maps every Soft Bin Name to a single hard bin number works in 
   conjunction with the Bin Definitions. The Bin Map file must also be associated with the loaded job.
   \see CSCBinMapInterface *
 */
class CSCBinDefsInterface {
public:
    virtual ~CSCBinDefsInterface() {}

    /**
       Returns the soft bin name list. It includes the soft bin names from the global bin definition
       and the bin names from all categories. The soft bin names that are part of a category
       definition use the following syntax: "<category name>.<soft bin name>".
       \par Synopsis cscExec->BinDefs()->getSoftBinNames(std::vector<std::string> &nameList).
       \param[out] nameList soft bin names
       \return void
       \par Example 
       \code
       vector<string> softNames;
       vector<string>::iterator names;
       cscExec->BinDefs()->getSoftBinNames(softNames);
       for (names = softNames.begin(); names != softNames.end(); ++names)
       {
           cout << *names << endl;
       }
       \endcode
       Output:
       \n CSC_UNDEFINED
       \n PASS_1
       \n FAIL_1
       \n cat1.PASS_1
       \n cat1.PASS_2
       \n cat1.FAIL_1
       \n cat1.FAIL_2
    */
    virtual void getSoftBinNames(std::vector<std::string> &nameList) = 0;

    /**
       Returns the soft bin number associated with the specified soft bin name.
     \par Synopsis cscExec->BinDefs()->getSoftBinNumber(const std::string &softBinName).
     \param[in]  softBinName soft bin name of interest
     \return int soft bin number
     \par Example 
     \code
     vector<string> softNames;
     vector<string>::iterator names;
     cscExec->BinDefs()->getSoftBinNames(softNames);
     for (names = softNames.begin(); names != softNames.end(); ++names)
     {
         cout << *names << ":" << cscExec->BinDefs()->getSoftBinNumber(*names) << endl;
     }
     \endcode
       Output:
       \n CSC_UNDEFINED:0
       \n PASS_1:1
       \n FAIL_1:10
       \n cat1.PASS_1:2
       \n cat1.PASS_2:3
       \n cat1.FAIL_1:11
       \n cat1.FAIL_2:12
    */
    virtual signed int getSoftBinNumber(const std::string &softBinName) const = 0;

    /**
       Returns the soft bin attribute associated with the specified soft bin name.
    \par Synopsis cscExec->BinDefs()->getAttribute(const std::string &softBinName).
    \param[in]  softBinName soft bin name of interest
    \return CSCControlFlags 
    \arg PASS a pass bin
    \arg FAIL a fail bin
     \par Example 
     \code
     vector<string> softNames;
     vector<string>::iterator names;
     cscExec->BinDefs()->getSoftBinNames(softNames);
     for (names = softNames.begin(); names != softNames.end(); ++names)
     {
         if (cscExec->BinDefs()->getAttribute(*names) == PASS)
             cout << *names << ":" << cscExec->BinDefs()->getSoftBinNumber(*names) << ":PASS" << endl;
	 else
             cout << *names << ":" << cscExec->BinDefs()->getSoftBinNumber(*names) << ":FAIL" << endl;
     }
     \endcode
       Output:
       \n CSC_UNDEFINED:0:FAIL
       \n PASS_1:1:PASS
       \n FAIL_1:10:FAIL
       \n cat1.PASS_1:2:PASS
       \n cat1.PASS_2:3:PASS
       \n cat1.FAIL_1:11:FAIL
       \n cat1.FAIL_2:12:FAIL
   */
    virtual CSC::DMD::CSCControlFlags getAttribute(const std::string &softBinName) const = 0;

    /**
       Returns the category name list.
      \par Synopsis cscExec->BinDefs()->getCategoryNames(std::vector<std::string> &nameList).
      \param[out] nameList category names
      \return void
      \par Example 
      \code
      vector<string> catNames;
      vector<string>::iterator names;
      cscExec->BinDefs()->getCategoryNames(catNames);
      for (names = catNames.begin(); names != catNames.end(); ++names)
      {
          cout << *names << endl;
      }
      \endcode
      Output:
      \n Fast_Bins
      \n Normal_Bins
      \n FA_Bins
     */
    virtual void getCategoryNames(std::vector<std::string> &nameList) = 0;
    
    /**
       Retrieves the category interface object for the specified category name.
       \par Synopsis cscExec->BinDefs()->Category(const std::string &binCategoryName).
       \param[in]  binCategoryName bin category name
       \return CSCBinCategoryInterface * bin category pointer
       \par Example 
       \code
       CSCBinCategoryInterface * binCat cscExec->BinDefs()->Category("open_short");
       if (binCat->getAttribute() == PASS) {
       ...
       }
   
       // Or it can be used in combination as follows
       if (cscExec->BinDefs()->Category("open_short")->getAttribute("FA_slow") == PASS) {
       ...
       }
       \endcode
    */
    virtual CSCBinCategoryInterface * Category(const std::string &binCategoryName) = 0;

    /**
     Modifies the soft bin description associated with the specified soft bin name.
     \par Synopsis cscExec->BinDefs()->setDescription(const std::string &softBinName, const std::string &descript)
     \param[in] softBinName the soft bin name of interest
     \param[in] descript bin description to set
     \return void
     \see Detailed example in getDescription()
    */
    virtual void setDescription(const std::string &softBinName, const std::string &descript) = 0;

    /**
       Returns the soft bin description associated with the specified soft bin name.
       \par Synopsis cscExec->BinDefs()->getDescription(const std::string &softBinName)
       \param[in] softBinName the soft bin name of interest
       \return std::string bin description
       \par Example
       \code
       vector<string> softNames;
       vector<string>::iterator names;
       cscExec->BinDefs()->getSoftBinNames(softNames);
       for (names = softNames.begin(); names != softNames.end(); ++names)
       {
           // If description is emtpy provide a default
	   if (cscExec->BinDefs()->getDescription(*names).empty())
	      cscExec->BinDefs()->setDescription(*names, "default bin");
	   cout << *names << ":" << cscExec->BinDefs()->getDescription(*names) << endl;
       }
       \endcode
       Output:
       \n CSC_UNDEFINED:default bin
       \n PASS_1::priority pass
       \n FAIL_1:hard fail
       \n cat1.PASS_1:default bin
       \n cat1.PASS_2:secondary pass
       \n cat1.FAIL_1:soft fail
       \n cat1.FAIL_2:default bin
     */
    virtual std::string getDescription(const std::string &softBinName) const = 0;
};
#endif
