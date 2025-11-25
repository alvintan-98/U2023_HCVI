#ifndef _CSC_TEST_METHOD_INTERFACE_H_
#define _CSC_TEST_METHOD_INTERFACE_H_

class CSCTestMethodInterface
{
public:
#ifndef DOXYGEN_SHOULD_SKIP_THIS
    virtual ~CSCTestMethodInterface() {}
#endif /* DOXYGEN_SHOULD_SKIP_THIS */

	/**
	Sets the Shmoo measurment result for the first active site.
	\par Synopsis cscExec->TestMethod()->->ExitPort(const std::string& exitPort)
	\param[in] exitPort  the name of the exit port
	\return void
	*/ 
	virtual void setShmooMeasureResult(double result) = 0;

	/**
	Returns the Shmoo measurment result for the first active site.
	\par Synopsis cscExec->TestMethod()->getExitPort()
	\return std::string - the exit port name
	*/ 
	virtual double getShmooMeasureResult() const = 0;
};

#endif //_CSC_TEST_METHOD_INTERFACE_H_
