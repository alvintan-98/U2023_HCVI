#pragma once
#include "BaseObject.h"
#include "TMMid_internal.hxx"

namespace stgcore { namespace PrivacyWrappers {

    template <>
    class Access<::ShmBaseMid> : public BaseObjectCaster<::ShmBaseMid>
    {
    public:
        using BaseObjectCaster::BaseObjectCaster;
        using BaseObjectCaster::type;
        using BaseObjectCaster::operator=;
        using BaseObjectCaster::operator==;
        using BaseObjectCaster::operator!=;
        using BaseObjectCaster::operator->;

        const char* get_dll_path() const;
    };

    extern template class Access<::ShmBaseMid>;
    extern template class BaseObjectCaster<::ShmBaseMid>;
}}
