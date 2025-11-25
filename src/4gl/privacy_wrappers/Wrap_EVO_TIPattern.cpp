#include "Wrap_EVO_TIPattern.h"

namespace stgcore { namespace PrivacyWrappers {

    boolean Access<EVO_TIPattern>::GetGenericPatternFlag() const
    {
        return ptr()->::EVO_TIPattern::GetGenericPatternFlag();
    }

    PatternLV* Access<EVO_TIPattern>::GetGenericPatternLVI(int domain_index) const
    {
        return ptr()->::EVO_TIPattern::GetGenericPatternLVI(domain_index);
    }

    template class Access<::EVO_TIPattern>;
    template class BaseObjectCaster<::EVO_TIPattern>;
}}
