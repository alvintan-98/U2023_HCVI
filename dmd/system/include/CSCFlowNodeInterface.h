#ifndef _CSC_FLOW_NODE_INTERFACE_H_
#define _CSC_FLOW_NODE_INTERFACE_H_

#include <string>

class CSCFlowNodeInterface
{
public:
#ifndef DOXYGEN_SHOULD_SKIP_THIS
    virtual ~CSCFlowNodeInterface() {}
#endif /* DOXYGEN_SHOULD_SKIP_THIS */

	/**
	Sets the force exit port.
	\par Synopsis cscExec->TestFlow()->FlowNode()->setForce(const std::string& exitPort)
	\param[in] exitPort  the name of the exit port
	\return void
	*/ 
	virtual void setForce(const std::string& exitPort) = 0;

	/**
	Returns the force exit port name.
	\par Synopsis cscExec->TestFlow()->FlowNode()->getForce()
	\return std::string - the force exit port name
	*/ 
	virtual std::string getForce() const = 0;

	/**
	Sets the bypass exit port.
	\par Synopsis cscExec->TestFlow()->FlowNode()->setBypass(const std::string& exitPort)
	\param[in] exitPort  the name of the exit port
	\return void
	*/ 
	virtual void setBypass(const std::string& exitPort) = 0;

	/**
	Returns the bypass exit port name.
	\par Synopsis cscExec->TestFlow()->FlowNode()->getByPass()
	\return std::string - the bypass exit port name
	*/ 
	virtual std::string getBypass() const = 0;
};

#endif //_CSC_FLOW_NODE_INTERFACE_H_
