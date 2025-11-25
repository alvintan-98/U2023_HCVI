#include <boost/test/unit_test.hpp>
#include "UipcInterfaces.h"
#include "ubi/FlowInterface.h"
#include <vector>

using namespace std;
using namespace LTXC::UBI;

// Test of the Flow API.
void UBIFlowTest()
{
    try
    {
        UipcInterfaces& interface = UipcInterfaces::instance();
        BOOST_CHECK_EQUAL("Flow", interface.baseSymbolLookup().GetBaseSymbolTypeName(UBIFlow::uipcClassId));
        vector<UBIReference> Flows = interface.baseSymbolLookup().GetBaseSymbolList(UBIFlow::uipcClassId);
        set<string> expectedFlowNames = { "Flow1", "Flow2", "Flow3", "Flow4"};
        set<string> actualFlowNames;
        for (auto entry : Flows)
        {
            actualFlowNames.insert(entry.Name);
            if (entry.Name == "Flow4")
            {
                UBIFlow flow(entry.Object);
                // subscribe to events about this object
                interface.eventPublisher().Subscribe(flow, interface.eventSubscriber());
                AllFlowData flowData = flow.GetData(GetDataContext());
                vector<string> expectedEntryPoints { "SubFlow_OnStart__0", "SubFlow_OnRestart__0", "SubFlow_OnLoad__0", "SubFlow_OnUnload__0", "SubFlow_OnReset__0", "SubFlow_OnRunTimeError__0", "SubFlow_OnHalt__0", "SubFlow_OnFault__0", "SubFlow_OnPowerDown__0", "SubFlow_OnBeginLot__0", "SubFlow_OnEndLot__0", "SubFlow_OnDebug__0", "SubFlow_OnGpibSrq__0", "SubFlow_OnInitFlow__0", "SubFlow_OnAfterBin__0", "SubFlow_OnWaferStart__0", "SubFlow_OnWaferEnd__0", "SubFlow_OnBinOverflow__0", "SubFlow_Suspend__0", "SubFlow_Resume__0", "SubFlow_UsrCal__0", "SubFlow_OnEndSite__0", "SubFlow_OnUsr0__0", "SubFlow_OnUsr1__0", "SubFlow_OnUsr2__0", "SubFlow_OnUsr3__0", "SubFlow_OnUsr4__0", "SubFlow_OnUsr5__0", "SubFlow_OnUsr6__0", "SubFlow_OnUsr7__0", "SubFlow_OnUsr8__0", "SubFlow_OnUsr9__0" };
                vector<string> actualEntryPoints;
                for (auto subFlow : flowData.EntrySubFlows)
                    actualEntryPoints.push_back(subFlow.Name);
                BOOST_CHECK_EQUAL_COLLECTIONS(expectedEntryPoints.begin(), expectedEntryPoints.end(), actualEntryPoints.begin(), actualEntryPoints.end());
                // Test the entrypoint set function
                flow.PutStringEntryPoint(flow_entry_point::ON_LOAD, "SubFlow_OnUnload__0");
                flow.PutObjectEntryPoint(flow_entry_point::ON_UNLOAD, flowData.EntrySubFlows[(int)flow_entry_point::ON_LOAD].Object);
                // Check that the new entry points were set correctly
                flowData = flow.GetData(GetDataContext());
                BOOST_CHECK_EQUAL(flowData.EntrySubFlows[(int)flow_entry_point::ON_LOAD].Name, "SubFlow_OnUnload__0");
                BOOST_CHECK_EQUAL(flowData.EntrySubFlows[(int)flow_entry_point::ON_UNLOAD].Name, "SubFlow_OnLoad__0");
                // Check that we received a change notification
                int timeoutCounter = 0;
                for (; timeoutCounter < 100; ++timeoutCounter)
                {
                    if (interface.eventSubscriber().lastObject() == flow)
                        break;
                    usleep(10000);
                }
                if (timeoutCounter >= 100)
                    BOOST_ERROR("notification of flow change was not received");
                
                BOOST_CHECK_EQUAL(interface.eventSubscriber().lastObject(), flow);
                BOOST_CHECK_EQUAL((int)interface.eventSubscriber().lastEvent(), (int)EventType::EventTypeChanged);
            }
        }
        BOOST_CHECK_EQUAL_COLLECTIONS(expectedFlowNames.begin(), expectedFlowNames.end(), actualFlowNames.begin(), actualFlowNames.end());
    }
    catch (std::exception& e)
    {
        ostringstream errMsg;
        errMsg << "Error in " << __FUNCTION__ << " " << e.what();
        BOOST_ERROR(errMsg.str());
    }
}
