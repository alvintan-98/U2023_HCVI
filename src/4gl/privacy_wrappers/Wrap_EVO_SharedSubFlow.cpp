#include "Wrap_EVO_SharedSubFlow.h"

namespace stgcore { namespace PrivacyWrappers {

    EVO_SubFlow* Access<EVO_SharedSubFlow>::GetFirstSubFlow() const
    {
        return ptr()->::EVO_SharedSubFlow::GetFirstSubFlow();
    }

    EVO_SubFlow* Access<EVO_SharedSubFlow>::GetSubFlow(int which)
    {
        return ptr()->::EVO_SharedSubFlow::GetSubFlow(which);
    }

    template class Access<::EVO_SharedSubFlow>;
    template class BaseObjectCaster<::EVO_SharedSubFlow>;
}}
