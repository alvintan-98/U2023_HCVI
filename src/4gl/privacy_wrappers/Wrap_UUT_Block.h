#pragma once
#include "BaseObject.h"
#include "UTL_UTest.h"

namespace stgcore { namespace PrivacyWrappers {

    template <>
    class Access<::UUT_Block> : public BaseObjectCaster<::UUT_Block>
    {
    public:
        using BaseObjectCaster::BaseObjectCaster;
        using BaseObjectCaster::type;
        using BaseObjectCaster::operator=;
        using BaseObjectCaster::operator==;
        using BaseObjectCaster::operator!=;
        using BaseObjectCaster::operator->;

        // bool                     ChangeBuiltInArgExpr(UUTB_BuiltInArgInfo::ArgIdentifier argId, const char* newValue);
        // int                      GetBlockNumber() const;
        // const char*              GetBuiltInArgExprStr(UUTB_BuiltInArgInfo::ArgIdentifier argId, ev_ExprDisplayMode displayMode = ev_ShowExpr) const;
        // stgcore::Privacy         GetDerivedPrivacy() const;
        // std::vector<const char*> GetDerivedPrivacyTrail() const;
        // int                      GetNumCellRows() const;
        // const char*              GetTitle() const;
        // stgcore::Privacy         GetUserPrivacy() const;
        // bool                     IsArrayOfArgLocal(int row, int col);
        // bool                     PutExecObject(const char* objName, bool makeCellMatrix = true, bool forLibraryReload = false);
        // void                     SetUserPrivacy(stgcore::Privacy privacy);

        // bool IsDisplayAccessAllowed() const;
    };

    extern template class Access<::UUT_Block>;
    extern template class BaseObjectCaster<::UUT_Block>;
}}
