#include "Wrap_UUT_Block.h"
#include "IsDisplayAccessAllowed.h"

namespace stgcore { namespace PrivacyWrappers {

    // bool Access<UUT_Block>::IsDisplayAccessAllowed() const
    // {
    //     return stgcore::PrivacyWrappers::IsDisplayAccessAllowed(GetDerivedPrivacy());
    // }

    // bool Access<UUT_Block>::ChangeBuiltInArgExpr(UUTB_BuiltInArgInfo::ArgIdentifier argId, const char* newValue)
    // {
    //     return ptr()->::UUT_Block::ChangeBuiltInArgExpr(argId, newValue);
    // }

    // int Access<UUT_Block>::GetBlockNumber() const
    // {
    //     return ptr()->::UUT_Block::GetBlockNumber();
    // }

    // const char* Access<UUT_Block>::GetBuiltInArgExprStr(UUTB_BuiltInArgInfo::ArgIdentifier argId, ev_ExprDisplayMode displayMode) const
    // {
    //     return ptr()->::UUT_Block::GetBuiltInArgExprStr(argId, displayMode);
    // }

    // stgcore::Privacy Access<UUT_Block>::GetDerivedPrivacy() const
    // {
    //     return ptr()->::UUT_Block::GetDerivedPrivacy();
    // }

    // std::vector<const char*> Access<UUT_Block>::GetDerivedPrivacyTrail() const
    // {
    //     return ptr()->::UUT_Block::GetDerivedPrivacyTrail();
    // }

    // int Access<UUT_Block>::GetNumCellRows() const
    // {
    //     return ptr()->::UUT_Block::GetNumCellRows();
    // }

    // const char* Access<UUT_Block>::GetTitle() const
    // {
    //     return ptr()->::UUT_Block::GetTitle();
    // }

    // stgcore::Privacy Access<UUT_Block>::GetUserPrivacy() const
    // {
    //     return ptr()->::UUT_Block::GetUserPrivacy();
    // }

    // bool Access<UUT_Block>::IsArrayOfArgLocal(int row, int col)
    // {
    //     return ptr()->::UUT_Block::IsArrayOfArgLocal(row, col);
    // }

    // bool Access<UUT_Block>::PutExecObject(const char* objName, bool makeCellMatrix, bool forLibraryReload)
    // {
    //     return ptr()->::UUT_Block::PutExecObject(objName, makeCellMatrix, forLibraryReload);
    // }

    // void Access<UUT_Block>::SetUserPrivacy(stgcore::Privacy privacy)
    // {
    //     return ptr()->::UUT_Block::SetUserPrivacy(privacy);
    // }

    template class Access<::UUT_Block>;
    template class BaseObjectCaster<::UUT_Block>;
}}
