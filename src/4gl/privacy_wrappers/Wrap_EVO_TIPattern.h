#pragma once
#include "BaseObject.h"
#include "TIPattern.hxx"

namespace stgcore { namespace PrivacyWrappers {

    template <>
    class Access<::EVO_TIPattern> : public BaseObjectCaster<::EVO_TIPattern>
    {
    public:
        using BaseObjectCaster::BaseObjectCaster;
        using BaseObjectCaster::type;
        using BaseObjectCaster::operator=;
        using BaseObjectCaster::operator==;
        using BaseObjectCaster::operator!=;
        using BaseObjectCaster::operator->;

        boolean    GetGenericPatternFlag() const;
        PatternLV* GetGenericPatternLVI(int domain_index = 0) const;
    };

    extern template class Access<::EVO_TIPattern>;
    extern template class BaseObjectCaster<::EVO_TIPattern>;
}}
