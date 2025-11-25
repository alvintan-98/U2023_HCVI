#include "Wrap_UTL_FunctionCall.h"

namespace stgcore { namespace PrivacyWrappers {

    bool Access<UTL_FunctionCall>::AppendArrayOfElem(int row, int col)
    {
        return ptr()->::UTL_FunctionCall::AppendArrayOfElem(row, col);
    }

    bool Access<UTL_FunctionCall>::DeleteArrayOfElem(int row, int col)
    {
        return ptr()->::UTL_FunctionCall::DeleteArrayOfElem(row, col);
    }

    void Access<UTL_FunctionCall>::DoExecute()
    {
        return ptr()->::UTL_FunctionCall::DoExecute();
    }

    UTL_ToolCellData Access<UTL_FunctionCall>::GetCellData(int row, int col)
    {
        return ptr()->::UTL_FunctionCall::GetCellData(row, col);
    }

    const char* Access<UTL_FunctionCall>::GetFunctionName() const
    {
        return ptr()->::UTL_FunctionCall::GetFunctionName();
    }

    int Access<UTL_FunctionCall>::GetMaxNumCellCols() const
    {
        return ptr()->::UTL_FunctionCall::GetMaxNumCellCols();
    }

    int Access<UTL_FunctionCall>::GetNumCellCols(int row) const
    {
        return ptr()->::UTL_FunctionCall::GetNumCellCols(row);
    }

    int Access<UTL_FunctionCall>::GetNumCellRows() const
    {
        return ptr()->::UTL_FunctionCall::GetNumCellRows();
    }

    const Expr* Access<UTL_FunctionCall>::GetReturnValueExpr() const
    {
        return ptr()->::UTL_FunctionCall::GetReturnValueExpr();
    }

    const char* Access<UTL_FunctionCall>::GetReturnValueExprStr(ev_ExprDisplayMode displayMode) const
    {
        return ptr()->::UTL_FunctionCall::GetReturnValueExprStr(displayMode);
    }

    bool Access<UTL_FunctionCall>::InsertArrayOfElem(int row, int col)
    {
        return ptr()->::UTL_FunctionCall::InsertArrayOfElem(row, col);
    }

    void Access<UTL_FunctionCall>::IsBeingLoadedByTheTool()
    {
        return ptr()->::UTL_FunctionCall::IsBeingLoadedByTheTool();
    }

    bool Access<UTL_FunctionCall>::PutFuncDescriptor(const char* objName, bool makeCellMatrix)
    {
        return ptr()->::UTL_FunctionCall::PutFuncDescriptor(objName, makeCellMatrix);
    }

    bool Access<UTL_FunctionCall>::SetCellValue(int row, int col, const char* newValue)
    {
        return ptr()->::UTL_FunctionCall::SetCellValue(row, col, newValue);
    }

    void Access<UTL_FunctionCall>::SetShowTagName(bool show)
    {
        return ptr()->::UTL_FunctionCall::SetShowTagName(show);
    }

    void Access<UTL_FunctionCall>::TurnWrappingOff()
    {
        return ptr()->::UTL_FunctionCall::TurnWrappingOff();
    }

    void Access<UTL_FunctionCall>::TurnWrappingOn()
    {
        return ptr()->::UTL_FunctionCall::TurnWrappingOn();
    }

    bool Access<UTL_FunctionCall>::ValidCellMatrixIndices(int row, int col) const
    {
        return ptr()->::UTL_FunctionCall::ValidCellMatrixIndices(row, col);
    }

    bool Access<UTL_FunctionCall>::WrappingIsOn() const
    {
        return ptr()->::UTL_FunctionCall::WrappingIsOn();
    }

    template class Access<::UTL_FunctionCall>;
    template class BaseObjectCaster<::UTL_FunctionCall>;
}}
