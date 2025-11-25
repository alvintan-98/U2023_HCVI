#pragma once
#include "BaseObject.h"
#include "Bin.hxx"

namespace stgcore { namespace PrivacyWrappers {

    template <>
    class Access<::EVO_BinMap> : public BaseObjectCaster<::EVO_BinMap>
    {
    public:
        using BaseObjectCaster::BaseObjectCaster;
        using BaseObjectCaster::type;
        using BaseObjectCaster::operator=;
        using BaseObjectCaster::operator==;
        using BaseObjectCaster::operator!=;
        using BaseObjectCaster::operator->;

        void AddHWBin(const EVO_Bin& Bin, int BinNum = EVB_NullBin);
        int  GetHWBin(const EVO_Bin& Bin) const;
    };

    extern template class Access<::EVO_BinMap>;
    extern template class BaseObjectCaster<::EVO_BinMap>;
}}
