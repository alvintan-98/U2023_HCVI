#pragma once
#include "BaseObject.h"
#include "NewFlow.hxx"

namespace stgcore { namespace PrivacyWrappers {

    template <>
    class Access<::EVO_SharedFlowNode> : public BaseObjectCaster<::EVO_SharedFlowNode>
    {
    public:
        using BaseObjectCaster::BaseObjectCaster;
        using BaseObjectCaster::type;
        using BaseObjectCaster::operator=;
        using BaseObjectCaster::operator==;
        using BaseObjectCaster::operator!=;
        using BaseObjectCaster::operator->;

        void               DeleteExitPortMap(int port_index);
        int                ExecSpec();
        BaseSymbol*        GetExecuteObj();
        ev_SharedExitPort* GetExitPortMap(int port_index);
        EVO_FlowNode*      GetFirstFlowNode() const;
        EVO_SharedSubFlow* GetSharedSubFlowParent();
        UTL_UTest*         GetTestGroupExecObj();
        bool               IsCTestGroup() const;
        bool               IsTempObj() const;
        bool               IsTestGroup() const;
    };

    extern template class Access<::EVO_SharedFlowNode>;
    extern template class BaseObjectCaster<::EVO_SharedFlowNode>;
}}
