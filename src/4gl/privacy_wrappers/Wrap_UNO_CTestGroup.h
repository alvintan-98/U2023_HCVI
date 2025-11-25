#pragma once
#include "BaseObject.h"
#include "UNO_TestGroup.hxx"

namespace stgcore { namespace PrivacyWrappers {

    template <>
    class Access<::UNO_CTestGroup> : public BaseObjectCaster<::UNO_CTestGroup>
    {
    public:
        using BaseObjectCaster::BaseObjectCaster;
        using BaseObjectCaster::type;
        using BaseObjectCaster::operator=;
        using BaseObjectCaster::operator==;
        using BaseObjectCaster::operator!=;
        using BaseObjectCaster::operator->;

        void IsBeingLoadedByTestTool();
    };

    extern template class Access<::UNO_CTestGroup>;
    extern template class BaseObjectCaster<::UNO_CTestGroup>;
}}
