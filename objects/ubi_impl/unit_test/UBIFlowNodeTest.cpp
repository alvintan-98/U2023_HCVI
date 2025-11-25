#include <boost/test/unit_test.hpp>
#include "UipcInterfaces.h"
#include "ubi/FlowNodeInterface.h"
#include <vector>

using namespace std;
using namespace LTXC::UBI;

// Test of the FlowNode API.

void UBIFlowNodeTest()
{
    try
    {
        UipcInterfaces& interface = UipcInterfaces::instance();
        BOOST_CHECK_EQUAL("FlowNode", interface.baseSymbolLookup().GetBaseSymbolTypeName(UBIFlowNode::uipcClassId));
        vector<UBIReference> FlowNodes = interface.baseSymbolLookup().GetBaseSymbolList(UBIFlowNode::uipcClassId);
        set<string> expectedFlowNodeNames = { "SetWaferCoords__0", "Simple_Tests1__0", "FlowNode_9__0", "ClearResetBinValues__0" };
        set<string> actualFlowNodeNames;
        for (auto entry : FlowNodes)
        {
            actualFlowNodeNames.insert(entry.Name);
            if (entry.Name == "Simple_Tests1__0")
            {
                UBIFlowNode flowNode(entry.Object);
                AllFlowNodeData flowNodeData = flowNode.GetData(LTXC::UBI::GetDataContext());
                BOOST_CHECK_EQUAL(flowNodeData.DisplayName, "Simple_Tests1");
                BOOST_CHECK_EQUAL(flowNodeData.ExecuteObject.Name, "Simple_Tests1");
                BOOST_CHECK_EQUAL(flowNodeData.CalibrationObject.Name, "");
                BOOST_CHECK_EQUAL(flowNodeData.Ports.size(), 2);
                BOOST_CHECK_EQUAL(flowNodeData.Specs.size(), 0);
                BOOST_CHECK_EQUAL(flowNodeData.Enabled.Expr, "TRUE");
                BOOST_CHECK_EQUAL(flowNodeData.MajorId.Expr, "2000000");
                BOOST_CHECK_EQUAL(flowNodeData.LastExecTime.Expr, "#");
                BOOST_CHECK_EQUAL(flowNodeData.CumulativeTime.Expr, "#");
                BOOST_CHECK_EQUAL(flowNodeData.IsSyncPoint, false);
            }
        }
        BOOST_CHECK_EQUAL_COLLECTIONS(expectedFlowNodeNames.begin(), expectedFlowNodeNames.end(), actualFlowNodeNames.begin(), actualFlowNodeNames.end());
    }
    catch (std::exception& e)
    {
        ostringstream errMsg;
        errMsg << "Error in " << __FUNCTION__ << " " << e.what();
        BOOST_ERROR(errMsg.str());
    }
}
