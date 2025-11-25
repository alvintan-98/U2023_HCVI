#pragma once
#include "BaseObject.h"
#include "TestProgData.hxx"

namespace stgcore { namespace PrivacyWrappers {

    template <>
    class Access<::EVO_TestProgData> : public BaseObjectCaster<::EVO_TestProgData>
    {
    public:
        using BaseObjectCaster::BaseObjectCaster;
        using BaseObjectCaster::type;
        using BaseObjectCaster::operator=;
        using BaseObjectCaster::operator==;
        using BaseObjectCaster::operator!=;
        using BaseObjectCaster::operator->;

        const char* GetCalMethod(ev_ExprDisplayMode = Expr::GetDisplayMode()) const;
        void        SetCalMethod(const char* method);
    };

    extern template class Access<::EVO_TestProgData>;
    extern template class BaseObjectCaster<::EVO_TestProgData>;
}}
