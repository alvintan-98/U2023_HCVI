#include "Wrap_EVO_SharedFlowNode.h"

namespace stgcore { namespace PrivacyWrappers {

    void Access<EVO_SharedFlowNode>::DeleteExitPortMap(int port_index)
    {
        return ptr()->::EVO_SharedFlowNode::DeleteExitPortMap(port_index);
    }

    int Access<EVO_SharedFlowNode>::ExecSpec()
    {
        return ptr()->::EVO_SharedFlowNode::ExecSpec();
    }

    BaseSymbol* Access<EVO_SharedFlowNode>::GetExecuteObj()
    {
        return ptr()->::EVO_SharedFlowNode::GetExecuteObj();
    }

    ev_SharedExitPort* Access<EVO_SharedFlowNode>::GetExitPortMap(int port_index)
    {
        return ptr()->::EVO_SharedFlowNode::GetExitPortMap(port_index);
    }

    EVO_FlowNode* Access<EVO_SharedFlowNode>::GetFirstFlowNode() const
    {
        return ptr()->::EVO_SharedFlowNode::GetFirstFlowNode();
    }

    EVO_SharedSubFlow* Access<EVO_SharedFlowNode>::GetSharedSubFlowParent()
    {
        return ptr()->::EVO_SharedFlowNode::GetSharedSubFlowParent();
    }

    UTL_UTest* Access<EVO_SharedFlowNode>::GetTestGroupExecObj()
    {
        return ptr()->::EVO_SharedFlowNode::GetTestGroupExecObj();
    }

    bool Access<EVO_SharedFlowNode>::IsCTestGroup() const
    {
        return ptr()->::EVO_SharedFlowNode::IsCTestGroup();
    }

    bool Access<EVO_SharedFlowNode>::IsTempObj() const
    {
        return ptr()->::EVO_SharedFlowNode::IsTempObj();
    }

    bool Access<EVO_SharedFlowNode>::IsTestGroup() const
    {
        return ptr()->::EVO_SharedFlowNode::IsTestGroup();
    }

    template class Access<::EVO_SharedFlowNode>;
    template class BaseObjectCaster<::EVO_SharedFlowNode>;
}}
