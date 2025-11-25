#pragma once
#include "BaseObject.h"
#include "UNO_TestGroup.hxx"

namespace stgcore { namespace PrivacyWrappers {

    template <>
    class Access<::UNO_TestGroup> : public BaseObjectCaster<::UNO_TestGroup>
    {
    public:
        using BaseObjectCaster::BaseObjectCaster;
        using BaseObjectCaster::type;
        using BaseObjectCaster::operator=;
        using BaseObjectCaster::operator==;
        using BaseObjectCaster::operator!=;
        using BaseObjectCaster::operator->;

        Access<::UNO_TestGroup> GetInheritsFrom() const;
        void           Inherit(UNO_TestGroup* testGrp);
        bool           IsAllBlocksLocal() const;
        void           IsBeingLoadedByTestTool();
        bool           IsGlobalResultLocal() const;
        bool           IsInherited() const;
        bool           IsLocal(evt_object_type type) const;
        bool           IsPortDefinitionLocal() const;
        void           MakeAllBlocksLocal();
        void           MakeGlobalResultLocal();
        void           MakeLocal();
        void           MakePortDefinitionLocal();
        void           MakeSetupObjectLocal(evt_object_type type);
    };

    extern template class Access<::UNO_TestGroup>;
    extern template class BaseObjectCaster<::UNO_TestGroup>;
}}
