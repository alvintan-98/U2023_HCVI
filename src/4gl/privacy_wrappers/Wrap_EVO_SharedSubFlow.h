#pragma once
#include "BaseObject.h"
#include "NewFlow.hxx"

namespace stgcore { namespace PrivacyWrappers {

    template <>
    class Access<::EVO_SharedSubFlow> : public BaseObjectCaster<::EVO_SharedSubFlow>
    {
    public:
        using BaseObjectCaster::BaseObjectCaster;
        using BaseObjectCaster::type;
        using BaseObjectCaster::operator=;
        using BaseObjectCaster::operator==;
        using BaseObjectCaster::operator!=;
        using BaseObjectCaster::operator->;

        EVO_SubFlow* GetFirstSubFlow() const;
        EVO_SubFlow* GetSubFlow(int which);
    };

    extern template class Access<::EVO_SharedSubFlow>;
    extern template class BaseObjectCaster<::EVO_SharedSubFlow>;
}}
