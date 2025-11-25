#pragma once
#include "BaseObject.h"
#include "EVO_Option.hxx"

namespace stgcore { namespace PrivacyWrappers {

    template <>
    class Access<::EVO_Option> : public BaseObjectCaster<::EVO_Option>
    {
    public:
        using BaseObjectCaster::BaseObjectCaster;
        using BaseObjectCaster::type;
        using BaseObjectCaster::operator=;
        using BaseObjectCaster::operator==;
        using BaseObjectCaster::operator!=;
        using BaseObjectCaster::operator->;

        void Update(OpVarStruct* op_var);
        void packOpVarStruct(OpVarStruct* op_var);
    };

    extern template class Access<::EVO_Option>;
    extern template class BaseObjectCaster<::EVO_Option>;
}}
