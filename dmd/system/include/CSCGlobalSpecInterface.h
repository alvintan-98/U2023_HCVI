#ifndef CSC_GLOBALSPEC_INTERFACE_H
#define CSC_GLOBALSPEC_INTERFACE_H

#include "CSCGlobalSpecCategoryInterface.h"
#include <string>

/**
   Description:
   \n The Global Spec interface class defines the interfaces allowing users to access 
   the Spec APIs gor global spec block. It is a pure abstract interface class which gets exposed 
   and included in the end user's test program to enable access to the global Spec API's.
 */

class CSCGlobalSpecInterface 
{
public:
    virtual ~CSCGlobalSpecInterface() {}

    /**
       Retrieves the Global Spec Category object pointer where you can access the 
       CSCGlobalSpecCategoryInterface API's.
       \par Synopsis cscExec->GlobalSpec()->Category(const * std::string &name)
       \param[in] name the category name.
       \return CSCGlobalSpecCategoryInterface *
       \par Example
       \code
       CSCGlobalSpecCategoryInterface *specCat;
       specCat = cscExec->GlobalSpec("myGlobalSpec")->Category("myCat");
       \endcode
    */
    virtual CSCGlobalSpecCategoryInterface *Category(const std::string &name)=0;

    /**
       Evaluate all global spec variables 
       \par Synopsis cscExec->GlobalSpec()->eval()
       \return void
       \par Example
       \code
       ...... 
       cscExec->GlobalSpec()->eval();
       ......
       \endcode
    */
    virtual void eval()=0;

    /** 
	Reads back the list of variable names used in patterns
	\par Synopsis cscExec->GlobalSpec()->Category()->getPatternVariableNames(std::vector<std::string> &varNameList)
	\param[out] varNameList list of variable names
	\return void
	\par Example
	\code
	// Print vars from one of the Spec blocks defined in the STIL files.
	std::vector<std::string> varList;
	std::vector<std::string>::iterator vars;
	cscExec->GlobalSpec()->getPatternVariableNames(varList);
	std::cout << "Variables used in patterns:" << std::endl;
	for (vars = varList.begin(); vars != varList.end(); ++vars {
	    std::cout << *vars << std::endl;
	}
	\endcode
     */
    virtual void getPatternVariableNames(std::vector<std::string> &varNameList) =0;

    /**
    Applies specified global spec variables which are used inside patterns
    \par Synopsis cscExec->GlobalSpec()->applyPatternVariables(const std::vector<std::string> &varNameList)
	\param[in] varNameList list of variable names to be applied to the hardware
    \return void
    \par Example
    \code
	std::vector<std::string> varList;
	cscExec->GlobalSpec()->getPatternVariableNames(varList);
    cscExec->GlobalSpec()->applyPatternVariables(varList);
    \endcode
    */
    virtual void applyPatternVariables(const std::vector<std::string> &varNameList)=0;

    /**
    Applies all global spec variables which are used inside patterns
    \par Synopsis cscExec->GlobalSpec()->applyPatternVariables()
    \return void
    \par Example
    \code
    ...... 
    cscExec->GlobalSpec()->applyPatternVariables();
    ......
    \endcode
    */
    virtual void applyPatternVariables()=0;
};

#endif
