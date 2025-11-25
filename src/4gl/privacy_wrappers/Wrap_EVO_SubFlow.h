#pragma once
#include "BaseObject.h"
#include "NewFlow.hxx"

namespace stgcore { namespace PrivacyWrappers {

    template <>
    class Access<::EVO_SubFlow> : public BaseObjectCaster<::EVO_SubFlow>
    {
    public:
        using BaseObjectCaster::BaseObjectCaster;
        using BaseObjectCaster::type;
        using BaseObjectCaster::operator=;
        using BaseObjectCaster::operator==;
        using BaseObjectCaster::operator!=;
        using BaseObjectCaster::operator->;

        int                      AllocBack();
        void                     DeleteBack(int which);
        void                     DeleteFlowNode(EVO_FlowNode* flownode);
        void                     DestroySubFlow();
        int                      GetBackInt(int index, int which) const;
        const char*              GetBackStr(int index) const;
        EVO_FlowNode*            GetFlowNode(int which);
        const EVO_FlowNodeArray* GetFlowNodeArray() const;
        int                      GetNumberOfNodes() const;
        EVO_SharedSubFlow*       GetSharedSubFlow();
        int                      GetStartState() const;
        ev_FlowTimers*           GetSubFlowTimer();
        bool                     GetVerifyBin() const;
        bool                     IsSameName(const char* name) const;
        int                      NumOfBacks() const;
        void                     PutBackInt(int index, int which, int data);
        void                     PutBackStr(int index, const char* str);
        void                     PutFlowNode(EVO_FlowNode* flownode);
        void                     SetStartState(int state);
        void                     SetVerifyBin(bool enable);
    };

    extern template class Access<::EVO_SubFlow>;
    extern template class BaseObjectCaster<::EVO_SubFlow>;
}}
