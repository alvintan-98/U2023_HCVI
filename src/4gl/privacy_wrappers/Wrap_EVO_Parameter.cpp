#include "Wrap_EVO_Parameter.h"

namespace stgcore { namespace PrivacyWrappers {

    Expr* Access<EVO_Parameter>::GetExpr(const int value_index) const
    {
        return ptr()->::EVO_Parameter::GetExpr(value_index);
    }

    template class Access<::EVO_Parameter>;
    template class BaseObjectCaster<::EVO_Parameter>;
}}
