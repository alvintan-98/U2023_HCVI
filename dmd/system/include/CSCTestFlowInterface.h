#ifndef _CSC_TEST_FLOW_INTERFACE_H_
#define _CSC_TEST_FLOW_INTERFACE_H_

#include <string>

class CSCTestFlowInterface
{
public:
#ifndef DOXYGEN_SHOULD_SKIP_THIS
    virtual ~CSCTestFlowInterface() {}
#endif /* DOXYGEN_SHOULD_SKIP_THIS */

	/**
	Sets the exit port for the first active site.
	\par Synopsis cscExec->TestFlow()->->ExitPort(const std::string& exitPort)
	\param[in] exitPort  the name of the exit port
	\return void
	*/ 
	virtual void setExitPort(const std::string& exitPort) = 0;

	/**
	Returns the exit port name for the first active site.
	\par Synopsis cscExec->TestFlow()->getExitPort()
	\return std::string - the exit port name
	*/ 
	virtual std::string getExitPort() const = 0;

	/**
	Enables the logging of the names of each flow node that is executed.
	\par Synopsis cscExec->TestFlow()->enableLogging()
	\return void
	\pre	Default Conditions: Logging is disabled.
	*/ 
	virtual void enableLogging() = 0;

	/**
	Disables the logging of the names of each flow node that is executed.
	\par Synopsis cscExec->TestFlow()->disableLogging()
	\return void
	\pre	Default Conditions: Logging is disabled.
	*/ 
	virtual void disableLogging() = 0;

	/**
	Returns the test flow logging mode.
	\par Synopsis cscExec->TestFlow()->getLoggingMode()
	\return bool
	\arg true - enabled
	\arg false - disabled
	*/ 
	virtual bool getLoggingMode() const = 0;

	/**
	Generate a summary of the flow execution.
	\par Synopsis cscExec->TestFlow()->generateSummary()
	\return void
	*/ 
	virtual void generateSummary() const = 0;
};

#endif //_CSC_TEST_FLOW_INTERFACE_H_
