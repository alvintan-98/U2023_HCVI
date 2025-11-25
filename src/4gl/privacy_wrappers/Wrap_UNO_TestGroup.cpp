#include "Wrap_UNO_TestGroup.h"

namespace stgcore { namespace PrivacyWrappers {

    Access<UNO_TestGroup> Access<UNO_TestGroup>::GetInheritsFrom() const
    {
        return Access<UNO_TestGroup>(ptr()->::UNO_TestGroup::GetInheritsFrom());
    }

    void Access<UNO_TestGroup>::Inherit(UNO_TestGroup* testGrp)
    {
        if (IsDisplayAccessAllowed())
            return ptr()->::UNO_TestGroup::Inherit(testGrp);
    }

    bool Access<UNO_TestGroup>::IsAllBlocksLocal() const
    {
        return ptr()->::UNO_TestGroup::IsAllBlocksLocal();
    }

    void Access<UNO_TestGroup>::IsBeingLoadedByTestTool()
    {
        return ptr()->::UNO_TestGroup::IsBeingLoadedByTestTool();
    }

    bool Access<UNO_TestGroup>::IsGlobalResultLocal() const
    {
        return ptr()->::UNO_TestGroup::IsGlobalResultLocal();
    }

    bool Access<UNO_TestGroup>::IsInherited() const
    {
        return ptr()->::UNO_TestGroup::IsInherited();
    }

    bool Access<UNO_TestGroup>::IsLocal(evt_object_type type) const
    {
        return ptr()->::UNO_TestGroup::IsLocal(type);
    }

    bool Access<UNO_TestGroup>::IsPortDefinitionLocal() const
    {
        return ptr()->::UNO_TestGroup::IsPortDefinitionLocal();
    }

    void Access<UNO_TestGroup>::MakeAllBlocksLocal()
    {
        if (IsDisplayAccessAllowed())
            return ptr()->::UNO_TestGroup::MakeAllBlocksLocal();
    }

    void Access<UNO_TestGroup>::MakeGlobalResultLocal()
    {
        if (IsDisplayAccessAllowed())
            return ptr()->::UNO_TestGroup::MakeGlobalResultLocal();
    }

    void Access<UNO_TestGroup>::MakeLocal()
    {
        if (IsDisplayAccessAllowed())
            return ptr()->::UNO_TestGroup::MakeLocal();
    }

    void Access<UNO_TestGroup>::MakePortDefinitionLocal()
    {
        if (IsDisplayAccessAllowed())
            return ptr()->::UNO_TestGroup::MakePortDefinitionLocal();
    }

    void Access<UNO_TestGroup>::MakeSetupObjectLocal(evt_object_type type)
    {
        if (IsDisplayAccessAllowed())
            return ptr()->::UNO_TestGroup::MakeSetupObjectLocal(type);
    }

    template class Access<::UNO_TestGroup>;
    template class BaseObjectCaster<::UNO_TestGroup>;
}}
