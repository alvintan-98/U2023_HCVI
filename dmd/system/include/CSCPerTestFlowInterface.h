#ifndef _CSC_PER_TEST_FLOW_INTERFACE_H_
#define _CSC_PER_TEST_FLOW_INTERFACE_H_

#include <limits>
#include <string>
#include <vector>
#include "CSCFlowNodeInterface.h"

#ifdef max
#undef max
#endif

class CSCPerTestFlowInterface
{
public:
#ifndef DOXYGEN_SHOULD_SKIP_THIS
	virtual ~CSCPerTestFlowInterface() {}
#endif /* DOXYGEN_SHOULD_SKIP_THIS */

	/**
	Execute the test flow once.
	\par Synopsis cscExec->TestFlow()->execute()
	\return void
	*/
	virtual void execute() = 0;

	/**
	Execute the test flow in a loop.
	\par Synopsis cscExec->TestFlow()->loop()
	\param[in] count: The number of times to loop the test flow.  If no
	count is specified, the loop is infinite.
	\return void
	*/
	virtual void loop(unsigned int count = std::numeric_limits<unsigned int>::max()) = 0;

	/**
	Fills the given container of strings with the names of all the flow node
	names.  This function clears the string vector parameter, if necessary,
	and adds the flow node names to the list.
	\par synopsis cscExec->TestFlow()->getFlowNodeNames(std::vector<std::string>& nameList)
	\param [out] nameList - container to receive the names of the flow nodes.
	\return nothing
	\par Example 
	\code
	string flowName("myFlow");
	vector<string>::iterator iter; vector<string> myNameList; 
	cscExec->TestFlow(flowName)->getFlowNodeNames(myNameList); 
	cout << "Flow node names for " << flowName << ": "
	for(iter = myNameList.begin(); iter != myNameList.end(); ++iter) { 
	  cout << *iter;
	}
	cout << endl; 
	\endcode
	
	Output: Flow node names for myFlow: Node1 Node2 ...
	*/
	virtual void getFlowNodeNames(std::vector<std::string>& nameList) const = 0;

	/**
	Returns a pointer to the specified FlowNode object where the user can
	access the flow node functions.
	\par Synopsis cscExec->TestFlow()->FlowNode(const std::string &name)
	\param[in] name - test flow name name
	\return CSCFlowNodeInterface *
	*/
	virtual CSCFlowNodeInterface *FlowNode(const std::string &name) const = 0;
};

#endif //_CSC_PER_TEST_FLOW_INTERFACE_H_
