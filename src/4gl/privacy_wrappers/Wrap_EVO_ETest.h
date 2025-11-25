#pragma once
#include "BaseObject.h"
#include "EVO_ETest.hxx"

namespace stgcore { namespace PrivacyWrappers {

    template <>
    class Access<::EVO_ETest> : public BaseObjectCaster<::EVO_ETest>
    {
    public:
        using BaseObjectCaster::BaseObjectCaster;
        using BaseObjectCaster::type;
        using BaseObjectCaster::operator=;
        using BaseObjectCaster::operator==;
        using BaseObjectCaster::operator!=;
        using BaseObjectCaster::operator->;

        EVET_Block* AppendBlock(int index = EVET_APPEND_TO_END, EVET_Block* block = NULL);
        EVET_Block* GetBlock(int index) const;
        int         GetNumBlocks() const;
    };

    extern template class Access<::EVO_ETest>;
    extern template class BaseObjectCaster<::EVO_ETest>;
}}
