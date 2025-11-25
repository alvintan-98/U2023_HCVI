#ifndef _CSC_TEST_OBJECT_INTERFACE_H_

#include <limits>
#include <string>
#include <vector>

#ifdef max
#undef max
#endif

// TestObject interface class.
class CSCTestObjectInterface
{
public:
#ifndef DOXYGEN_SHOULD_SKIP_THIS
    virtual ~CSCTestObjectInterface() {}
#endif /* DOXYGEN_SHOULD_SKIP_THIS */

    /**
    Execute the test object once calling begin(), main(), end().
    \par Synopsis cscExec->TestObject()->execute()
    \return void
    */
    virtual void execute() = 0;

    /**
    Execute the test object in a loop.  The functions begin() and end()
    are called once. The function, main(), is called for each iteration
    of the loop.
    \par Synopsis cscExec->TestObject()->loop()
    \param[in] count: The number of times to loop the test object.  If no
    count is specified, the loop is infinite.
    \return void
    */
    virtual void loop(unsigned int count = std::numeric_limits<unsigned int>::max()) = 0;

    /**
    Returns a list of parameter names for this test object.
    \par Synopsis cscExec->TestObject()->getParameterNames(std::vector<std::string>& nameList) const
    \param[out] nameList: The parameter names for this test object
    \return void
    \par Example 
    \code
    const std::string objectName("myObject");
    std::vector<std::string>names;
    cscExec->TestObject(objectName)->getParameterNames(names);
    std::cout << "Paremeter names for test object: " << objectName << std::endl;
    for (std::vector<std::string>::const_iterator pos = names.begin();
      pos != names.end(); ++pos) {
        std::cout << "    " << *pos << std::endl;
    }
    \endcode
    */
    virtual void getParameterNames(std::vector<std::string>& nameList) const = 0;

    /**
    Returns true if the parameter has a list of values.
    \par Synopsis cscExec->TestObject()->isListParameter() const
    \return bool - true if the parameter is a list, otherwise false
    */
    virtual bool isListParameter(const std::string& parameterName) const = 0;

    /**
    Set the value of a regular parameter. The values of list parameters
    must be set with setListParameterValues.  All values of parameters
    are set as strings regardless of actual data type. 
    \par Synopsis cscExec->TestObject()->setParameterValue(const std::string& parameterName, const std::string& value)
    \param[in] parameterName: The parameter name
    \param[in] value: The value of the parameter
    \return void
    \par Example 
    See setListParameterValues()
    */
    virtual void setParameterValue(const std::string& parameterName,
      const std::string& value) = 0;

    /**
    Set the values of a list parameter. The value of regular parameters
    must be set with setParameterValues.  All values of parameters are set
    as strings regardless of actual data type. 
    \par Synopsis cscExec->TestObject()->setListParameterValues(const std::string& parameterName, const std::vector<std::string>& valueList)
    \param[in] parameterName The parameter name
    \param[in] valueList A list of values for the parameter 
    \return void
    \par Example 
    \code
    CSCTestObjectInterface *object = cscExec->TestObject("myObject");
    const std::string name(myParam);
    if (object->isListParameter(name) == true) {
        std::vector<std::string>values;
        values.push_back("value1");
        values.push_back("value2");
        values.push_back("value3");
        object->setListParameterValues(name, values);
    } else {
        object->setParameterValue(name, "value1");
    }
    \endcode
    */
    virtual void setListParameterValues(const std::string& parameterName,
      const std::vector<std::string>& valueList) = 0;

    /**
    Add a value to a list parameter.  All values of parameters are set
    as strings regardless of actual data type. 
    \par Synopsis cscExec->TestObject()->addListParameterValue(const std::string& parameterName, const std::string& value)
    \param[in] parameterName: The parameter name
    \param[in] value: Value to add the list of values for this parameter
    \return void
    */
    virtual void addListParameterValue(const std::string& parameterName,
      const std::string& value) = 0;

    /**
    Get the value of a regular parameter. The values of list parameters
    must be gotten with getListParameterValues.  All values of parameters
    are returned as strings regardless of actual data type. 
    \par Synopsis cscExec->TestObject()->getParameterValue(const std::string& parameterName, std::string& value)
    \param[in] parameterName: The parameter name
    \param[out] value: The value of the parameter
    \return void
    \par Example 
    See getListParameterValues()
    */
    virtual void getParameterValue(const std::string& parameterName,
      std::string& value) const = 0;

    /**
    Get the values of a list parameter. The value of regular parameters
    must be gotten with getParameterValues.  All values of parameters are
    returned as strings regardless of actual data type. 
    \par Synopsis cscExec->TestObject()->setListParameterValues(const std::string& parameterName, const std::vector<std::string>& valueList)
    \param[in] parameterName The parameter name
    \param[in] valueList A list of values for the parameter 
    \return void
    \par Example 
    \code
    std::vector<std::string>names;
    CSCTestObjectInterface *object = cscExec->TestObject("myObject");
    object->getParameterNames(names);
    for (std::vector<std::string>::const_iterator namePos = names.begin();
      namePos != names.end(); ++namePos) {
        std::vector<std::string>values;
        std::cout << "Parameter: " << *namePos;
        if (object->isListParameter(*namePos) == true) {
            std::cout << " Values = ";
            object->getListParameterValues(*namePos, values);
        } else {
            std::cout << " Value = ";
            std::string value;
            object->getParameterValue(*namePos, value);
            values.push_back(value);
        }
        for (std::vector<std::string>::const_iterator valuePos = values.begin();
            valuePos != values.end(); ++valuePos) {
            if (valuePos != values.begin()) {
                std::cout << ", ";
            }
            std::cout << *valuePos;
        }
        std::cout << std::endl;
    }
    \endcode
    */
    virtual void getListParameterValues(const std::string& parameterName,
      std::vector<std::string>& valueList) const = 0;
};

#define  _CSC_TEST_OBJECT_INTERFACE_H_
#endif //_CSC_TEST_OBJECT_INTERFACE_H_
