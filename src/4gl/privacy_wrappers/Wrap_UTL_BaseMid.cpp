#include "Wrap_UTL_BaseMid.h"

namespace stgcore { namespace PrivacyWrappers {

    bool Access<UTL_BaseMid>::HasNeverBeenLoaded() const
    {
        return ptr()->::UTL_BaseMid::HasNeverBeenLoaded();
    }

    template class Access<::UTL_BaseMid>;
    template class BaseObjectCaster<::UTL_BaseMid>;
}}
