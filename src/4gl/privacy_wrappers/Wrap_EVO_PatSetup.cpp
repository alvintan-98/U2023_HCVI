#include "Wrap_EVO_PatSetup.h"

namespace stgcore { namespace PrivacyWrappers {

    const char* Access<EVO_PatSetup>::GetDefaultSourcePath() const
    {
        return ptr()->::EVO_PatSetup::GetDefaultSourcePath();
    }

    int Access<EVO_PatSetup>::GetNumPatternListRows() const
    {
        return ptr()->::EVO_PatSetup::GetNumPatternListRows();
    }

    int Access<EVO_PatSetup>::GetNumPatternListSubRows(int row_index) const
    {
        return ptr()->::EVO_PatSetup::GetNumPatternListSubRows(row_index);
    }

    const char* Access<EVO_PatSetup>::GetPatternListRowObjectName(int row_index) const
    {
        return ptr()->::EVO_PatSetup::GetPatternListRowObjectName(row_index);
    }

    const char* Access<EVO_PatSetup>::GetPatternListRowSourceFile(int row_index, int sub_row_index, ev_ExprDisplayMode mode) const
    {
        return ptr()->::EVO_PatSetup::GetPatternListRowSourceFile(row_index, sub_row_index, mode);
    }

    const char* Access<EVO_PatSetup>::GetPatternListRowSourcePath(int row_index, int sub_row_index, bool substituteDefault, ev_ExprDisplayMode mode) const
    {
        return ptr()->::EVO_PatSetup::GetPatternListRowSourcePath(row_index, sub_row_index, substituteDefault, mode);
    }

    template class Access<::EVO_PatSetup>;
    template class BaseObjectCaster<::EVO_PatSetup>;
}}
