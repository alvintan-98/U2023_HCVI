#pragma once
#include "BaseObject.h"
#include "UNO_DeviceSetup.h"

namespace stgcore { namespace PrivacyWrappers {

    template <>
    class Access<::UNO_DeviceSetup> : public BaseObjectCaster<::UNO_DeviceSetup>
    {
    public:
        using BaseObjectCaster::BaseObjectCaster;
        using BaseObjectCaster::type;
        using BaseObjectCaster::operator=;
        using BaseObjectCaster::operator==;
        using BaseObjectCaster::operator!=;
        using BaseObjectCaster::operator->;

        int getNumRows() const;
        bool setCell(int row, UNO_DeviceSetupRowField field, std::string const& value, bool fromGUI = false);
        bool insertRow(int row = -1, std::string taskValue = "", bool fromGui = false);
        bool deleteRow(int row, bool fromGUI = false);

        std::string const getCell(int row, UNO_DeviceSetupRowField field, ev_ExprDisplayMode mode = ev_ShowExpr) const;
        Expr* getCellExpr(int row, UNO_DeviceSetupRowField field) const;
        Expr* createRowPinsExpr(int row, Expr* src = nullptr);
        Expr* createRowValueExpr(int row, Expr* src = nullptr);

        int getNumBlocks() const;
        std::string GetLastBlockRow(int blockId) const;
        std::vector<std::string> allBlockRows(int blockId) const;

        const UNO_DeviceSetupRow* findRowConst(std::string name) const;
    };

    extern template class Access<::UNO_DeviceSetup>;
    extern template class BaseObjectCaster<::UNO_DeviceSetup>;
}}
