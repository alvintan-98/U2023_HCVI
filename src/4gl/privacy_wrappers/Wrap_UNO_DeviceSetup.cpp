#include "Wrap_UNO_DeviceSetup.h"

namespace stgcore { namespace PrivacyWrappers {

    int Access<UNO_DeviceSetup>::getNumRows() const
    {
        if (IsDisplayAccessAllowed())
            return ptr()->::UNO_DeviceSetup::getNumRows();
        return 0;
    }
    bool Access<UNO_DeviceSetup>::setCell(int row, UNO_DeviceSetupRowField field, std::string const& value, bool fromGUI)
    {
        if (IsDisplayAccessAllowed())
            return ptr()->::UNO_DeviceSetup::setCell(row, field, value, fromGUI);
        return false;
    }
    bool Access<UNO_DeviceSetup>::insertRow(int row, std::string taskValue, bool fromGui)
    {
        if (IsDisplayAccessAllowed())
            return ptr()->::UNO_DeviceSetup::insertRow(row, taskValue, fromGui);
        return false;
    }
    bool Access<UNO_DeviceSetup>::deleteRow(int row, bool fromGUI)
    {
        if (IsDisplayAccessAllowed())
            return ptr()->::UNO_DeviceSetup::deleteRow(row, fromGUI);
        return false;
    }
    std::string const Access<UNO_DeviceSetup>::getCell(int row, UNO_DeviceSetupRowField field, ev_ExprDisplayMode mode) const
    {
        if (IsDisplayAccessAllowed())
            return ptr()->::UNO_DeviceSetup::getCell(row, field, mode);
        return "";
    }
    Expr* Access<UNO_DeviceSetup>::getCellExpr(int row, UNO_DeviceSetupRowField field) const 
    {
        if (IsDisplayAccessAllowed())
            return ptr()->::UNO_DeviceSetup::getCellExpr(row, field);
        return NULL;
    }
    Expr* Access<UNO_DeviceSetup>::createRowPinsExpr(int row, Expr* src)
    {
        if (IsDisplayAccessAllowed())
            return ptr()->::UNO_DeviceSetup::createRowPinsExpr(row, src);
        return NULL;
    }
    Expr* Access<UNO_DeviceSetup>::createRowValueExpr(int row, Expr* src)
    {
        if (IsDisplayAccessAllowed())
            return ptr()->::UNO_DeviceSetup::createRowValueExpr(row, src);
        return NULL;
    }

    int Access<UNO_DeviceSetup>::getNumBlocks() const 
    {
        if (IsDisplayAccessAllowed())
            return ptr()->::UNO_DeviceSetup::getNumBlocks();
        return 0;
    }
    std::string Access<UNO_DeviceSetup>::GetLastBlockRow(int blockId) const 
    {
        if (IsDisplayAccessAllowed())
            return ptr()->::UNO_DeviceSetup::GetLastBlockRow(blockId);
        return "";
    }
    std::vector<std::string> Access<UNO_DeviceSetup>::allBlockRows(int blockId) const 
    {
        if (IsDisplayAccessAllowed())
            return ptr()->::UNO_DeviceSetup::allBlockRows(blockId);
        return std::vector<std::string>();
    }

    const UNO_DeviceSetupRow* Access<UNO_DeviceSetup>::findRowConst(std::string name) const
    {
        if (IsDisplayAccessAllowed())
            return ptr()->::UNO_DeviceSetup::findRowConst(name);
        return nullptr;
    }
    
    
    template class Access<::UNO_DeviceSetup>;
    template class BaseObjectCaster<::UNO_DeviceSetup>;
}}
