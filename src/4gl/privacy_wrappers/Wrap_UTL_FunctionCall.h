#pragma once
#include "BaseObject.h"
#include "UTL_FunctionCall.h"

namespace stgcore { namespace PrivacyWrappers {

    template <>
    class Access<::UTL_FunctionCall> : public BaseObjectCaster<::UTL_FunctionCall>
    {
    public:
        using BaseObjectCaster::BaseObjectCaster;
        using BaseObjectCaster::type;
        using BaseObjectCaster::operator=;
        using BaseObjectCaster::operator==;
        using BaseObjectCaster::operator!=;
        using BaseObjectCaster::operator->;

        bool             AppendArrayOfElem(int row, int col);
        bool             DeleteArrayOfElem(int row, int col);
        void             DoExecute();
        UTL_ToolCellData GetCellData(int row, int col);
        const char*      GetFunctionName() const;
        int              GetMaxNumCellCols() const;
        int              GetNumCellCols(int row) const;
        int              GetNumCellRows() const;
        const Expr*      GetReturnValueExpr() const;
        const char*      GetReturnValueExprStr(ev_ExprDisplayMode displayMode = ev_ShowExpr) const;
        bool             InsertArrayOfElem(int row, int col);
        void             IsBeingLoadedByTheTool();
        bool             PutFuncDescriptor(const char* objName, bool makeCellMatrix = true);
        bool             SetCellValue(int row, int col, const char* newValue);
        void             SetShowTagName(bool show);
        void             TurnWrappingOff();
        void             TurnWrappingOn();
        bool             ValidCellMatrixIndices(int row, int col) const;
        bool             WrappingIsOn() const;
    };

    extern template class Access<::UTL_FunctionCall>;
    extern template class BaseObjectCaster<::UTL_FunctionCall>;
}}
