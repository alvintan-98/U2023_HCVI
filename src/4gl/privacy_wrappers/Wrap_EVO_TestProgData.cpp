#include "Wrap_EVO_TestProgData.h"
#include "include/Breakpoint.h"

namespace stgcore { namespace PrivacyWrappers {

    const char* Access<EVO_TestProgData>::GetCalMethod(ev_ExprDisplayMode arg1) const
    {
        return ptr()->::EVO_TestProgData::GetCalMethod(arg1);
    }

    void Access<EVO_TestProgData>::SetCalMethod(const char* method)
    {
        return ptr()->::EVO_TestProgData::SetCalMethod(method);
    }

    template class Access<::EVO_TestProgData>;
    template class BaseObjectCaster<::EVO_TestProgData>;
}}
