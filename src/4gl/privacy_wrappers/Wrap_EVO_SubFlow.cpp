#include "Wrap_EVO_SubFlow.h"

namespace stgcore { namespace PrivacyWrappers {

    int Access<EVO_SubFlow>::AllocBack()
    {
        return ptr()->::EVO_SubFlow::AllocBack();
    }

    void Access<EVO_SubFlow>::DeleteBack(int which)
    {
        return ptr()->::EVO_SubFlow::DeleteBack(which);
    }

    void Access<EVO_SubFlow>::DeleteFlowNode(EVO_FlowNode* flownode)
    {
        return ptr()->::EVO_SubFlow::DeleteFlowNode(flownode);
    }

    void Access<EVO_SubFlow>::DestroySubFlow()
    {
        return ptr()->::EVO_SubFlow::DestroySubFlow();
    }

    int Access<EVO_SubFlow>::GetBackInt(int index, int which) const
    {
        if (IsDisplayAccessAllowed())
            return ptr()->::EVO_SubFlow::GetBackInt(index, which);
        return 0;
    }

    const char* Access<EVO_SubFlow>::GetBackStr(int index) const
    {
        return ptr()->::EVO_SubFlow::GetBackStr(index);
    }

    EVO_FlowNode* Access<EVO_SubFlow>::GetFlowNode(int which)
    {
        if (IsDisplayAccessAllowed())
            return ptr()->::EVO_SubFlow::GetFlowNode(which);
        return nullptr;
    }

    const EVO_FlowNodeArray* Access<EVO_SubFlow>::GetFlowNodeArray() const
    {
        if (IsDisplayAccessAllowed())
            return ptr()->::EVO_SubFlow::GetFlowNodeArray();
        return nullptr;
    }

    int Access<EVO_SubFlow>::GetNumberOfNodes() const
    {
        if (IsDisplayAccessAllowed())
            return ptr()->::EVO_SubFlow::GetNumberOfNodes();
        return 0;
    }

    EVO_SharedSubFlow* Access<EVO_SubFlow>::GetSharedSubFlow()
    {
        return ptr()->::EVO_SubFlow::GetSharedSubFlow();
    }

    int Access<EVO_SubFlow>::GetStartState() const
    {
        return ptr()->::EVO_SubFlow::GetStartState();
    }

    ev_FlowTimers* Access<EVO_SubFlow>::GetSubFlowTimer()
    {
        return ptr()->::EVO_SubFlow::GetSubFlowTimer();
    }

    bool Access<EVO_SubFlow>::GetVerifyBin() const
    {
        return ptr()->::EVO_SubFlow::GetVerifyBin();
    }

    bool Access<EVO_SubFlow>::IsSameName(const char* name) const
    {
        return ptr()->::EVO_SubFlow::IsSameName(name);
    }

    int Access<EVO_SubFlow>::NumOfBacks() const
    {
        if (IsDisplayAccessAllowed())
            return ptr()->::EVO_SubFlow::NumOfBacks();
        return 0;
    }

    void Access<EVO_SubFlow>::PutBackInt(int index, int which, int data)
    {
        return ptr()->::EVO_SubFlow::PutBackInt(index, which, data);
    }

    void Access<EVO_SubFlow>::PutBackStr(int index, const char* str)
    {
        return ptr()->::EVO_SubFlow::PutBackStr(index, str);
    }

    void Access<EVO_SubFlow>::PutFlowNode(EVO_FlowNode* flownode)
    {
        return ptr()->::EVO_SubFlow::PutFlowNode(flownode);
    }

    void Access<EVO_SubFlow>::SetStartState(int state)
    {
        if (IsDisplayAccessAllowed())
            return ptr()->::EVO_SubFlow::SetStartState(state);
    }

    void Access<EVO_SubFlow>::SetVerifyBin(bool enable)
    {
        return ptr()->::EVO_SubFlow::SetVerifyBin(enable);
    }

    template class Access<::EVO_SubFlow>;
    template class BaseObjectCaster<::EVO_SubFlow>;
}}
