#pragma once
#include "BaseObject.h"
#include "Bin.hxx"

namespace stgcore { namespace PrivacyWrappers {

    template <>
    class Access<::EVO_Bin> : public BaseObjectCaster<::EVO_Bin>
    {
    public:
        using BaseObjectCaster::BaseObjectCaster;
        using BaseObjectCaster::type;
        using BaseObjectCaster::operator=;
        using BaseObjectCaster::operator==;
        using BaseObjectCaster::operator!=;
        using BaseObjectCaster::operator->;

        evb_bin_type GetBinType() const;
        int          GetCount() const;
        bool         GetEditable() const;
        int          GetHWBin() const;
        int          GetMaxCount() const;
        boolean      GetOverFlow() const;
        int          GetSoftBinNumber() const;
        int          GetXColorMapIndex() const;
        void         PutHWBin(int number);
        void         PutMaxCount(int max);
        void         PutSoftBinNumber(int bin_num);
        void         PutXColorMapIndex(int index);
        void         SetBinType(evb_bin_type type);
        void         SetOverFlow(boolean overflow);
    };

    extern template class Access<::EVO_Bin>;
    extern template class BaseObjectCaster<::EVO_Bin>;
}}
