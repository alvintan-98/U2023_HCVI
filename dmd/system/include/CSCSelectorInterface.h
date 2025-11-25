#ifndef _CSCSelectorInterface_header_
#define _CSCSelectorInterface_header_

#include <string>
#include "CscDmdApi.h"

/**
   Description:
   \n The Selector interface class defines the interfaces allowing users to access 
   the Selector APIs. It is a pure abstract interface class which gets exposed 
   and included in the end user's test program to enable access to the Selector API's.
   \n The Selector API's allow the user to access/modify the variable types set in the
   Selector blocks in the STIL files loaded with the Job.
   \see CSCSpecCategoryInterface
*/
class CSCSelectorInterface {
public :
    virtual ~CSCSelectorInterface() {}

        /**
	   Sets the selector type for the specified Spec variable in the selector block.
	   \par Synopsis cscExec->Selector()->set(const std::string &name, CSCSpecValueType type)
	   \param[in] name Spec variable name
	   \param[in] type selector type to choose when evaluating the Spec variable
	   \return void
	   \par Example
	   \code
	   // Choose the SPEC_MIN selector for all the Spec's
	   std::vector<std::string> varList;
	   std::vector<std::string>::iterator vars;
	   cscExec->Spec()->Category("myCategory")->getVariableNames(varList);
	   for (vars = varList.begin(); vars != varList.end(); ++vars {
	       cscExec->Selector("worstCase")->set(*vars, SPEC_MIN);
	   }
	   \endcode
         */
        virtual void set(const std::string &name, CSC::DMD::CSCSpecValueType type) = 0;

        /**
         Returns the selector currently chosen for the specified variable in the selector block.
         \par Synopsis cscExec->Selector()->get(const std::string &name)
         \param[in] name variable name to get
         \return CSCSpecValueType 
         \arg SPEC_MIN: min value type is selected
         \arg SPEC_MAX: max value type is selected
         \arg SPEC_TYP: typical value type is selected
         \arg SPEC_MEAS: meas value type is selected
         \par Example
	 \code
         CSCSpecValueType type = cscExec->Selector("tmode_mix")->get("sp");
	 if (type == SPEC_MEAS) {
	     std::cout << cscExec->Spec()->Category("myCategory")->getMeasValue("sp");
	 } else {
	     std::cout << cscExec->Spec()->Category("myCategory")->getExprValue("sp", type);
	 }
	 \endcode
         */
        virtual CSC::DMD::CSCSpecValueType get(const std::string &name) = 0;
};

#endif

