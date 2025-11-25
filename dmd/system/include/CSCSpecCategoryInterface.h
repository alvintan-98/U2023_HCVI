#ifndef CSC_SPEC_CAT_INTERFACE_H
#define CSC_SPEC_CAT_INTERFACE_H

#include <string>
#include <map>
#include <vector>
#include "CscDmdApi.h"

/**
   The Spec Category interface class defines the interfaces allowing users to access 
   the Spec Category APIs. It is a pure abstract interface class which gets exposed 
   and included in the end user's test program to enable access to the Spec Category API's.
   \n The Spec Catagories are defined in Spec blocks in the STIL files loaded with the Job.
   \n
   \n Note: The CSCSelectorInterface class is used in conjuction with these API's to select
   which of the values defined in the Spec Catagory variables are to be used by the system.
*/
class CSCSpecCategoryInterface 
{
public:
    virtual ~CSCSpecCategoryInterface() {}
   
   /** 
       Sets the Measured value for the specified variable. If the Selector is set to SPEC_MEAS in
       the Selector block for the Pattern Exec being executed, then this value will be used when 
       the variable is accessed.
       \par Synopsis cscExec->Spec()->Category()->setMeasValue(const std::string &name, const double value)
       \param[in] name spec variable name to set
       \param[in] value value to set
       \return void
       \par Example
       \code
       // Compute the value from measurements or user input.
       // In this case, myGetMeasValue() is a user routine that performs
       // a measurment of some kind.
       value = myGetMeasValue();
       cscExec->Spec()->Category("myCategory")->setMeasValue("sp1", value);
       \endcode
       \see CSCSelectorInterface *
   */
    virtual void setMeasValue(const std::string &name, const double value)=0;

    /**
       Reads back the measured value for the specified variable. Assumes that the variable 
       was set previously using setMeasValue().
       \par Synopsis cscExec->Spec()->Category()->getMeasValue(const std::string &name)
       \param[in] name variable name to get
       \return double value of the variable
       \par Example
       \code
       // Compute the value from measurements or user input
       value = myGetMeasValue();
       cscExec->Spec()->Category("myCategory")->setMeasValue("sp1", value);
       ...
       double value = cscExec->Spec()->Category("myCategory")->getMeasValue("sp1");
       \endcode
    */
    virtual double getMeasValue(const std::string &name) const = 0;

    /**
       Changes the expression used to evaluate the specified variable.
       \par Synopsis cscExec->Spec()->Category()->setExpr(const std::string &varName, const CSCSpecValueType type, const std::string &expr)
       \param[in] varName variable name to set
       \param[in] type - Enum:
       \arg SPEC_TYP - set the expression for the Typical selector
       \arg SPEC_MIN - set the expression for the Minimum selector
       \arg SPEC_MAX - set the expression for the Typical selector
       \param[in] expr expression to evaluate to set the variable value
       \return void
       \par Example
       \code
       cscExec->Spec()->Category("myCategory")->setExpr("sp1", SPEC_TYP, "period + 10ns");
       \endcode
    */
    virtual void setExpr(const std::string &varName, const CSC::DMD::CSCSpecValueType type, const std::string& expr) = 0;

    /**
       Reads back the expression used to evaluate the specified variable. 
       \par Synopsis cscExec->Spec()->Category()->getExpr(const std::string &varName, const CSCSpecValueType type)
       \param[in] varName variable name to get
       \param[in] type - Enum:
       \arg SPEC_TYP - get the expression for the Typical selector
       \arg SPEC_MIN - get the expression for the Minimum selector
       \arg SPEC_MAX - get the expression for the Typical selector
       \return std::string - expression used to evaluate the variable
       \par Example
       \code
       std::string exprStr = cscExec->Spec()->Category("myCategory")->getExpr("sp1", SPEC_TYP);
       \endcode
    */
    virtual std::string getExpr(const std::string &varName, const CSC::DMD::CSCSpecValueType type) const = 0;

    /**
       Evaluates the current value for the specified variable. 
       \par Synopsis cscExec->Spec()->Category()->getExprValue(const std::string &varName, const CSCSpecValueType type)
       \param[in] varName variable name to get
       \param[in] type - Enum.
       \arg SPEC_TYP - evaluate the value for the Typical selector
       \arg SPEC_MIN - evaluate the value for the Minimum selector
       \arg SPEC_MAX - evaluate the value for the Typical selector
       \return double - the expression value.
       \par Example
       \code
       double value = cscExec->Spec()->Category("myCategory")->getExprValue("sp1", SPEC_TYP);
       \endcode
    */
    virtual double getExprValue(const std::string &varName, const CSC::DMD::CSCSpecValueType type) const = 0;

    /**
       Performs a spec search using the specified parameters on all active sites.
       \par Synopsis cscExec->Spec()->Category()->search(const std::string &var, double start, double stop, double resolution, CSCSearchMethod method, std::vector<double> &result)
       \param[in] var spec variable to modify and search
       \param[in] start search start point
       \param[in] stop search stop point
       \param[in] resolution step increment to use between the start and stop points
       \param[in] method search method 
       \arg BINARY perform a binary search
       \arg LINAER perform a inear search
       \param[out] result values at the first transision from PASS to FAIL or FAIL to PASS for each site.
       If no transition is found UNUSED_VALUE (999999999.9) is returned for the site.
       \return void
       \par Example
       \code
       ...
       cscExec->PatternExec("myPatExec1")->execute();

       // Use the pattern exec test from above to find the transition in the spec
       std::vector<double> results;
       cscExec->Spec("mySpec")->Category("myCategory")->search(-2, 2, 0.1, BINARY, results);
       \endcode
    */
    virtual void search(const std::string &var, double start, double stop, double resolution, CSC::DMD::CSCSearchMethod method, std::vector<double> &result) = 0;

    /** 
	Reads back the list of variable names defined for the specified category
	\par Synopsis cscExec->Spec()->Category()->getVariableNames(std::vector<std::string> &names)
	\param[out] names list of variable names
	\return void
	\par Example
	\code
	// Print vars from one of the Spec blocks defined in the STIL files.
	std::vector<std::string> varList;
	std::vector<std::string>::iterator vars;
	** cscExec->Spec("mySpec")->Category("myCategory")->getVariableNames(varList);
	std::cout << "Defined Variables in Spec Block: mySpec" << std::endl;
	for (vars = varList.begin(); vars != varList.end(); ++vars {
	    std::cout << *vars << std::endl;
	}

	// Print vars from all the Spec blocks defined in the STIL files.
	std::vector<std::string> varList;
	std::vector<std::string>::iterator vars;
	** cscExec->Spec()->Category("myCategory")->getVariableNames(varList);
	std::cout << "Defined Variables in All Spec Blocks" << std::endl;
	for (vars = varList.begin(); vars != varList.end(); ++vars {
	    std::cout << *vars << std::endl;
	}
	\endcode
     */
    virtual void getVariableNames(std::vector<std::string> &names) =0;

    /** 
    Evaluate the specific spec variable under the specified category
    \par Synopsis cscExec->Spec()->Category()->Eval(std::string &names)
    \param[in] names variable names
    \return void
    \par Example
    \code
    // if sp2 = sp1 + 5ns, when sp1 is changed, the sp2 will get changed when Eval("sp2") is called 
    cscExec->Spec("mySpec")->Category("myCategory")->setExpr("sp1", SPEC_TYP, "period + 10ns");
    cscExec->Spec("mySpec")->Category("myCategory")->eval("sp2");
    \endcode
     */
    virtual void eval(const std::string &names) =0;

    /** 
    Evaluate all the spec variables under the specified category
    \par Synopsis cscExec->Spec()->Category()->eval()
    \return void
    \par Example
    \code
    cscExec->Spec("mySpec")->Category("myCategory")->setExpr("sp1", SPEC_TYP, "period + 10ns");
    cscExec->Spec("mySpec")->Category("myCategory")->eval();
    \endcode
     */
    virtual void eval() =0;
};

#endif
