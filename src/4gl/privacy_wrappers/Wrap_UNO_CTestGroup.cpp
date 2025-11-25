#include "Wrap_UNO_CTestGroup.h"

namespace stgcore { namespace PrivacyWrappers {

    void Access<UNO_CTestGroup>::IsBeingLoadedByTestTool()
    {
        return ptr()->::UNO_CTestGroup::IsBeingLoadedByTestTool();
    }

    template class Access<::UNO_CTestGroup>;
    template class BaseObjectCaster<::UNO_CTestGroup>;
}}
