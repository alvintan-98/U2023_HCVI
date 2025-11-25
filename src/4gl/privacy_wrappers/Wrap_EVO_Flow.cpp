#include "Wrap_EVO_Flow.h"

namespace stgcore { namespace PrivacyWrappers {

    boolean Access<EVO_Flow>::GetCompileInfo(GetCompileInfoTransport* trans_obj)
    {
        return ptr()->::EVO_Flow::GetCompileInfo(trans_obj);
    }

    Expr* Access<EVO_Flow>::GetCumulativeTimeExpr()
    {
        return ptr()->::EVO_Flow::GetCumulativeTimeExpr();
    }

    EVO_SubFlow* Access<EVO_Flow>::GetEntryPoint(evo_flow_entry_point entry)
    {
        return ptr()->::EVO_Flow::GetEntryPoint(entry);
    }

    ev_FlowTimers* Access<EVO_Flow>::GetFlowTimer()
    {
        return ptr()->::EVO_Flow::GetFlowTimer();
    }

    Expr* Access<EVO_Flow>::GetLastExecTimeExpr()
    {
        return ptr()->::EVO_Flow::GetLastExecTimeExpr();
    }

    const EVO_Mask* Access<EVO_Flow>::GetMask() const
    {
        return ptr()->::EVO_Flow::GetMask();
    }

    const UTL_FunctionCall* Access<EVO_Flow>::GetProgramConfig()
    {
        return ptr()->::EVO_Flow::GetProgramConfig();
    }

    int Access<EVO_Flow>::GetRunNumber() const
    {
        return ptr()->::EVO_Flow::GetRunNumber();
    }

    void Access<EVO_Flow>::PutEntryPoint(EVO_SubFlow* subflow_ptr, evo_flow_entry_point entry)
    {
        return ptr()->::EVO_Flow::PutEntryPoint(subflow_ptr, entry);
    }

    void Access<EVO_Flow>::PutMask(EVO_Mask* mask)
    {
        return ptr()->::EVO_Flow::PutMask(mask);
    }

    void Access<EVO_Flow>::SetProgramConfig(const UTL_FunctionCall* programConfig)
    {
        return ptr()->::EVO_Flow::SetProgramConfig(programConfig);
    }

    template class Access<::EVO_Flow>;
    template class BaseObjectCaster<::EVO_Flow>;
}}
