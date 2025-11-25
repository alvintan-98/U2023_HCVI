#pragma once
#include "BaseObject.h"
#include "UTL_BaseMid.h"

namespace stgcore { namespace PrivacyWrappers {

    template <>
    class Access<::UTL_BaseMid> : public BaseObjectCaster<::UTL_BaseMid>
    {
    public:
        using BaseObjectCaster::BaseObjectCaster;
        using BaseObjectCaster::type;
        using BaseObjectCaster::operator=;
        using BaseObjectCaster::operator==;
        using BaseObjectCaster::operator!=;
        using BaseObjectCaster::operator->;

        bool HasNeverBeenLoaded() const;
    };

    extern template class Access<::UTL_BaseMid>;
    extern template class BaseObjectCaster<::UTL_BaseMid>;
}}
