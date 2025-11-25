#include "Wrap_EVO_Spec.h"

namespace stgcore { namespace PrivacyWrappers {

    const char* Access<EVO_Spec>::GetCategoryName(int cat_number) const
    {
        return ptr()->::EVO_Spec::GetCategoryName(cat_number);
    }

    EVO_Parameter* Access<EVO_Spec>::GetParameter(const int which) const
    {
        return ptr()->::EVO_Spec::GetParameter(which);
    }

    int Access<EVO_Spec>::LookupCategory(const char* name) const
    {
        return ptr()->::EVO_Spec::LookupCategory(name);
    }

    int Access<EVO_Spec>::NumberOfCategories() const
    {
        return ptr()->::EVO_Spec::NumberOfCategories();
    }

    int Access<EVO_Spec>::NumberOfParameters() const
    {
        return ptr()->::EVO_Spec::NumberOfParameters();
    }

    template class Access<::EVO_Spec>;
    template class BaseObjectCaster<::EVO_Spec>;
}}
