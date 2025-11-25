#pragma once
#include "BaseObject.h"
#include "Device.hxx"

namespace stgcore { namespace PrivacyWrappers {

    template <>
    class Access<::Loadboard> : public BaseObjectCaster<::Loadboard>
    {
    public:
        using BaseObjectCaster::BaseObjectCaster;
        using BaseObjectCaster::type;
        using BaseObjectCaster::operator=;
        using BaseObjectCaster::operator==;
        using BaseObjectCaster::operator!=;
        using BaseObjectCaster::operator->;

        int         GetMaxSite() const;
        PackagePin* GetPin(int index, bool is_pgid = false);
        int         NumOfPins() const;
        void        UpdateUnison();
    };

    extern template class Access<::Loadboard>;
    extern template class BaseObjectCaster<::Loadboard>;
}}
