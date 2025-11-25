#pragma once
#include "BaseObject.h"
#include "EVO_Parameter.hxx"

namespace stgcore { namespace PrivacyWrappers {

    template <>
    class Access<::EVO_Parameter> : public BaseObjectCaster<::EVO_Parameter>
    {
    public:
        using BaseObjectCaster::BaseObjectCaster;
        using BaseObjectCaster::type;
        using BaseObjectCaster::operator=;
        using BaseObjectCaster::operator==;
        using BaseObjectCaster::operator!=;
        using BaseObjectCaster::operator->;

        Expr* GetExpr(const int value_index) const;
    };

    extern template class Access<::EVO_Parameter>;
    extern template class BaseObjectCaster<::EVO_Parameter>;
}}
