#pragma once
#include "BaseObject.h"
#include "PatSetup.hxx"

namespace stgcore { namespace PrivacyWrappers {

    template <>
    class Access<::EVO_PatSetup> : public BaseObjectCaster<::EVO_PatSetup>
    {
    public:
        using BaseObjectCaster::BaseObjectCaster;
        using BaseObjectCaster::type;
        using BaseObjectCaster::operator=;
        using BaseObjectCaster::operator==;
        using BaseObjectCaster::operator!=;
        using BaseObjectCaster::operator->;

        const char* GetDefaultSourcePath() const;
        int         GetNumPatternListRows() const;
        int         GetNumPatternListSubRows(int row_index) const;
        const char* GetPatternListRowObjectName(int row_index) const;
        const char* GetPatternListRowSourceFile(int row_index, int sub_row_index = -1, ev_ExprDisplayMode mode = ev_ShowValue) const;
        const char* GetPatternListRowSourcePath(int row_index, int sub_row_index = -1, bool substituteDefault = true, ev_ExprDisplayMode mode = ev_ShowValue) const;
    };

    extern template class Access<::EVO_PatSetup>;
    extern template class BaseObjectCaster<::EVO_PatSetup>;
}}
