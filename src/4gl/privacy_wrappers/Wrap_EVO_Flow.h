#pragma once
#include "BaseObject.h"
#include "NewFlow.hxx"

namespace stgcore { namespace PrivacyWrappers {

    template <>
    class Access<::EVO_Flow> : public BaseObjectCaster<::EVO_Flow>
    {
    public:
        using BaseObjectCaster::BaseObjectCaster;
        using BaseObjectCaster::type;
        using BaseObjectCaster::operator=;
        using BaseObjectCaster::operator==;
        using BaseObjectCaster::operator!=;
        using BaseObjectCaster::operator->;

        boolean                 GetCompileInfo(GetCompileInfoTransport* trans_obj);
        Expr*                   GetCumulativeTimeExpr();
        EVO_SubFlow*            GetEntryPoint(evo_flow_entry_point entry);
        ev_FlowTimers*          GetFlowTimer();
        Expr*                   GetLastExecTimeExpr();
        const EVO_Mask*         GetMask() const;
        const UTL_FunctionCall* GetProgramConfig();
        int                     GetRunNumber() const;
        void                    PutEntryPoint(EVO_SubFlow* subflow_ptr, evo_flow_entry_point entry);
        void                    PutMask(EVO_Mask* mask);
        void                    SetProgramConfig(const UTL_FunctionCall* programConfig);
    };

    extern template class Access<::EVO_Flow>;
    extern template class BaseObjectCaster<::EVO_Flow>;
}}
