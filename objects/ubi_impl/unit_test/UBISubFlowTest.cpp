#include <boost/test/unit_test.hpp>
#include "UipcInterfaces.h"
#include "ubi/SubFlowInterface.h"
#include <vector>

using namespace std;
using namespace LTXC::UBI;

// Test of the SubFlow API.


void UBISubFlowTest()
{
    try
    {
        UipcInterfaces& interface = UipcInterfaces::instance();
        BOOST_CHECK_EQUAL("SubFlow", interface.baseSymbolLookup().GetBaseSymbolTypeName(UBISubFlow::uipcClassId));
        vector<UBIReference> SubFlows = interface.baseSymbolLookup().GetBaseSymbolList(UBISubFlow::uipcClassId);
        set<string> expectedSubFlowNames { "SubFlow_OnStart__0", "SubFlow_OnReset__0", "SubFlow_OnStart__0", "SubFlow_OnRestart__0", "SubFlow_OnLoad__0", "SubFlow_OnUnload__0", "SubFlow_OnReset__0", "SubFlow_OnRunTimeError__0", "SubFlow_OnHalt__0", "SubFlow_OnFault__0", "SubFlow_OnPowerDown__0", "SubFlow_OnBeginLot__0", "SubFlow_OnEndLot__0", "SubFlow_OnDebug__0", "SubFlow_OnGpibSrq__0", "SubFlow_OnInitFlow__0", "SubFlow_OnAfterBin__0", "SubFlow_OnWaferStart__0", "SubFlow_OnWaferEnd__0", "SubFlow_OnBinOverflow__0", "SubFlow_Suspend__0", "SubFlow_Resume__0", "SubFlow_UsrCal__0", "SubFlow_OnEndSite__0", "SubFlow_OnUsr0__0", "SubFlow_OnUsr1__0", "SubFlow_OnUsr2__0", "SubFlow_OnUsr3__0", "SubFlow_OnUsr4__0", "SubFlow_OnUsr5__0", "SubFlow_OnUsr6__0", "SubFlow_OnUsr7__0", "SubFlow_OnUsr8__0", "SubFlow_OnUsr9__0", "QAFlow__0" };
        set<string> actualSubFlowNames;
        for (auto entry : SubFlows)
        {
            actualSubFlowNames.insert(entry.Name);
            if (entry.Name == "SubFlow_OnStart__0")
            {
                UBISubFlow subFlow(entry.Object);
                AllSubFlowData subFlowData = subFlow.GetData(LTXC::UBI::GetDataContext());
                std::vector<std::string> expectedSubFlowNodes = { "Simple_Tests1__0" };
                std::vector<std::string> actualSubFlowNodes;

                for (auto node : subFlowData.Nodes)
                    actualSubFlowNodes.push_back(node.Name);
                BOOST_CHECK_EQUAL_COLLECTIONS(expectedSubFlowNodes.begin(), expectedSubFlowNodes.end(), actualSubFlowNodes.begin(), actualSubFlowNodes.end());
                BOOST_CHECK_EQUAL(subFlowData.StartNode.Name, "Simple_Tests1__0");
            }
        }
        BOOST_CHECK_EQUAL_COLLECTIONS(expectedSubFlowNames.begin(), expectedSubFlowNames.end(), actualSubFlowNames.begin(), actualSubFlowNames.end());
    }
    catch (std::exception& e)
    {
        ostringstream errMsg;
        errMsg << "Error in " << __FUNCTION__ << " " << e.what();
        BOOST_ERROR(errMsg.str());
    }
}
