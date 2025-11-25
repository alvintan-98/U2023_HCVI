#include "Wrap_ShmBaseMid.h"

namespace stgcore { namespace PrivacyWrappers {

    const char* Access<ShmBaseMid>::get_dll_path() const
    {
        return ptr()->::ShmBaseMid::get_dll_path();
    }

    template class Access<::ShmBaseMid>;
    template class BaseObjectCaster<::ShmBaseMid>;
}}
