#pragma once
#include "BaseObject.h"
#include "EVO_Spec.hxx"

namespace stgcore { namespace PrivacyWrappers {

    template <>
    class Access<::EVO_Spec> : public BaseObjectCaster<::EVO_Spec>
    {
    public:
        using BaseObjectCaster::BaseObjectCaster;
        using BaseObjectCaster::type;
        using BaseObjectCaster::operator=;
        using BaseObjectCaster::operator==;
        using BaseObjectCaster::operator!=;
        using BaseObjectCaster::operator->;

        const char*    GetCategoryName(int cat_number) const;
        EVO_Parameter* GetParameter(const int which) const;
        int            LookupCategory(const char* name) const;
        int            NumberOfCategories() const;
        int            NumberOfParameters() const;
    };

    extern template class Access<::EVO_Spec>;
    extern template class BaseObjectCaster<::EVO_Spec>;
}}
