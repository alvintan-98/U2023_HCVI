#include "Wrap_EVO_CTest.h"

namespace stgcore { namespace PrivacyWrappers {

    bool Access<EVO_CTest>::AutoComputeBase() const
    {
        return ptr()->::EVO_CTest::AutoComputeBase();
    }

    void Access<EVO_CTest>::AutomaticSort()
    {
        return ptr()->::EVO_CTest::AutomaticSort();
    }

    void Access<EVO_CTest>::DeleteSectionCellCol(int col)
    {
        if (IsDisplayAccessAllowed())
            return ptr()->::EVO_CTest::DeleteSectionCellCol(col);
    }

    void Access<EVO_CTest>::DeleteSectionCellRow(int row, int col)
    {
        if (IsDisplayAccessAllowed())
            return ptr()->::EVO_CTest::DeleteSectionCellRow(row, col);
    }

    bool Access<EVO_CTest>::DoExecute()
    {
        return ptr()->::EVO_CTest::DoExecute();
    }

    UTL_ToolCellData Access<EVO_CTest>::GetAttrCellData(int row, int col)
    {
        // not sure this is secure-worthy data...not even really implemented currently in CTestEditor GUI as it is 
        // ifdef-ed out with '#ifdef SUPPORT_ATTRIBUTES', so don't know intent behind the data content
        if (IsDisplayAccessAllowed())
            return ptr()->::EVO_CTest::GetAttrCellData(row, col);
        else
            return UTL_ToolCellData(ptr(), NULL);
    }

    UTL_ToolCellData Access<EVO_CTest>::GetDigitalCellData(int row, int col)
    {
        if (IsDisplayAccessAllowed())
            return ptr()->::EVO_CTest::GetDigitalCellData(row, col);
        else
            return UTL_ToolCellData(ptr(), NULL);
    }

    bool Access<EVO_CTest>::GetDisplayPeriod() const
    {
        return ptr()->::EVO_CTest::GetDisplayPeriod();
    }

    UTL_ToolCellData Access<EVO_CTest>::GetExecCellData(int row, int col)
    {
        return ptr()->::EVO_CTest::GetExecCellData(row, col);
    }

    UTL_ToolCellData Access<EVO_CTest>::GetInstrCellData(int row, int col)
    {
        if (IsDisplayAccessAllowed())
            return ptr()->::EVO_CTest::GetInstrCellData(row, col);
        else
            return UTL_ToolCellData(ptr(), NULL);
    }

    int Access<EVO_CTest>::GetMaxNumAttrCellCols() const
    {
        return ptr()->::EVO_CTest::GetMaxNumAttrCellCols();
    }

    int Access<EVO_CTest>::GetMaxNumDigitalCellCols() const
    {
        return ptr()->::EVO_CTest::GetMaxNumDigitalCellCols();
    }

    int Access<EVO_CTest>::GetMaxNumExecCellCols() const
    {
        return ptr()->::EVO_CTest::GetMaxNumExecCellCols();
    }

    int Access<EVO_CTest>::GetMaxNumInstrCellCols() const
    {
        return ptr()->::EVO_CTest::GetMaxNumInstrCellCols();
    }

    int Access<EVO_CTest>::GetMaxNumSectionCellCols() const
    {
        return ptr()->::EVO_CTest::GetMaxNumSectionCellCols();
    }

    int Access<EVO_CTest>::GetMaxNumSyncCellCols() const
    {
        return ptr()->::EVO_CTest::GetMaxNumSyncCellCols();
    }

    EVO_CTest::Metrics Access<EVO_CTest>::GetMetricsMode() const
    {
        return ptr()->::EVO_CTest::GetMetricsMode();
    }

    void Access<EVO_CTest>::GetMetricsOptions(EVO_CTest::Options& options) const
    {
        return ptr()->::EVO_CTest::GetMetricsOptions(options);
    }

    int Access<EVO_CTest>::GetNumAttrCellRows() const
    {
        return ptr()->::EVO_CTest::GetNumAttrCellRows();
    }

    int Access<EVO_CTest>::GetNumDigitalCellRows() const
    {
        return ptr()->::EVO_CTest::GetNumDigitalCellRows();
    }

    int Access<EVO_CTest>::GetNumExecCellRows() const
    {
        return ptr()->::EVO_CTest::GetNumExecCellRows();
    }

    int Access<EVO_CTest>::GetNumExecCellSectionCols() const
    {
        return ptr()->::EVO_CTest::GetNumExecCellSectionCols();
    }

    int Access<EVO_CTest>::GetNumInstrCellRows() const
    {
        return ptr()->::EVO_CTest::GetNumInstrCellRows();
    }

    int Access<EVO_CTest>::GetNumSectionCellRows() const
    {
        return ptr()->::EVO_CTest::GetNumSectionCellRows();
    }

    int Access<EVO_CTest>::GetNumSyncCellRows() const
    {
        return ptr()->::EVO_CTest::GetNumSyncCellRows();
    }

    UTL_ToolCellData Access<EVO_CTest>::GetSectionCellData(int row, int col)
    {
        return ptr()->::EVO_CTest::GetSectionCellData(row, col);
    }

    void Access<EVO_CTest>::GetSerialOptions(EVO_CTest::Options& options) const
    {
        return ptr()->::EVO_CTest::GetSerialOptions(options);
    }

    EVCT_Status::State Access<EVO_CTest>::GetState() const
    {
        return ptr()->::EVO_CTest::GetState();
    }

    UTL_ToolCellData Access<EVO_CTest>::GetSyncCellData(int row, int col)
    {
        if (IsDisplayAccessAllowed())
            return ptr()->::EVO_CTest::GetSyncCellData(row, col);
        else
            return UTL_ToolCellData(ptr(), NULL);
    }

    const char* Access<EVO_CTest>::GetTotalCTestTimeStr() const
    {
        return ptr()->::EVO_CTest::GetTotalCTestTimeStr();
    }

    void Access<EVO_CTest>::InsertSectionCellCol(int col, const char* section)
    {
        if (IsDisplayAccessAllowed())
            return ptr()->::EVO_CTest::InsertSectionCellCol(col, section);
    }

    void Access<EVO_CTest>::InsertSectionCellRow(int row, int col, const char* testGrp)
    {
        if (IsDisplayAccessAllowed())
            return ptr()->::EVO_CTest::InsertSectionCellRow(row, col, testGrp);
    }

    void Access<EVO_CTest>::IsBeingLoadedByTestTool()
    {
        return ptr()->::EVO_CTest::IsBeingLoadedByTestTool();
    }

    bool Access<EVO_CTest>::IsButtonEnabled(EVO_CTest::EXEC_BUTTONS button) const
    {
        return ptr()->::EVO_CTest::IsButtonEnabled(button);
    }

    bool Access<EVO_CTest>::IsPrimaryDigitalCell(int col) const
    {
        return ptr()->::EVO_CTest::IsPrimaryDigitalCell(col);
    }

    bool Access<EVO_CTest>::IsPrimaryInstrCell(int col) const
    {
        return ptr()->::EVO_CTest::IsPrimaryInstrCell(col);
    }

    bool Access<EVO_CTest>::IsPrimarySyncCell(int col) const
    {
        return ptr()->::EVO_CTest::IsPrimarySyncCell(col);
    }

    bool Access<EVO_CTest>::IsSectionEnabled(int sectionIndex) const
    {
        return ptr()->::EVO_CTest::IsSectionEnabled(sectionIndex);
    }

    bool Access<EVO_CTest>::IsUserValDigitalCell(int col) const
    {
        return ptr()->::EVO_CTest::IsUserValDigitalCell(col);
    }

    bool Access<EVO_CTest>::IsUserValInstrCell(int col) const
    {
        return ptr()->::EVO_CTest::IsUserValInstrCell(col);
    }

    bool Access<EVO_CTest>::IsUserValSyncCell(int col) const
    {
        return ptr()->::EVO_CTest::IsUserValSyncCell(col);
    }

    bool Access<EVO_CTest>::MoveAfterExecCellRows(int startRow, int numRows, int toRow)
    {
        if (IsDisplayAccessAllowed())
            return ptr()->::EVO_CTest::MoveAfterExecCellRows(startRow, numRows, toRow);
        else
            return false;
    }

    bool Access<EVO_CTest>::MoveBeforeExecCellRows(int startRow, int numRows, int toRow)
    {
        if (IsDisplayAccessAllowed())
            return ptr()->::EVO_CTest::MoveBeforeExecCellRows(startRow, numRows, toRow);
        else
            return false;
    }

    bool Access<EVO_CTest>::MoveDownExecCellRows(int startRow, int numRows)
    {
        if (IsDisplayAccessAllowed())
            return ptr()->::EVO_CTest::MoveDownExecCellRows(startRow, numRows);
        else
            return false;

    }

    bool Access<EVO_CTest>::MoveUpExecCellRows(int startRow, int numRows)
    {
        if (IsDisplayAccessAllowed())
            return ptr()->::EVO_CTest::MoveUpExecCellRows(startRow, numRows);
        else
            return false;

    }

    void Access<EVO_CTest>::ResyncExecuteTable(bool warnUser)
    {
        if (IsDisplayAccessAllowed())
            return ptr()->::EVO_CTest::ResyncExecuteTable(warnUser);
    }

    bool Access<EVO_CTest>::SerialEnabled() const
    {
        return ptr()->::EVO_CTest::SerialEnabled();
    }

    void Access<EVO_CTest>::SetAllDigitalPrimary(bool on)
    {
        if (IsDisplayAccessAllowed())
            return ptr()->::EVO_CTest::SetAllDigitalPrimary(on);
    }

    void Access<EVO_CTest>::SetAllInstrPrimary(bool on)
    {
        if (IsDisplayAccessAllowed())
            return ptr()->::EVO_CTest::SetAllInstrPrimary(on);
    }

    void Access<EVO_CTest>::SetAllSyncPrimary(bool on)
    {
        if (IsDisplayAccessAllowed())
            return ptr()->::EVO_CTest::SetAllSyncPrimary(on);
    }

    bool Access<EVO_CTest>::SetAttrCellValue(int row, int col, const char* newValue)
    {
        if (IsDisplayAccessAllowed())
            return ptr()->::EVO_CTest::SetAttrCellValue(row, col, newValue);
        else
            return false;
    }

    void Access<EVO_CTest>::SetAutoComputeBase(bool autoCompute)
    {
        if (IsDisplayAccessAllowed())
            return ptr()->::EVO_CTest::SetAutoComputeBase(autoCompute);
    }

    bool Access<EVO_CTest>::SetDigitalCellValue(int row, int col, const char* newValue)
    {
        if (IsDisplayAccessAllowed())
            return ptr()->::EVO_CTest::SetDigitalCellValue(row, col, newValue);
        else
            return false;
    }

    void Access<EVO_CTest>::SetDisplayPeriod(bool period)
    {
        return ptr()->::EVO_CTest::SetDisplayPeriod(period);
    }

    bool Access<EVO_CTest>::SetExecCellSectionEnable(int col, bool enable)
    {
        return ptr()->::EVO_CTest::SetExecCellSectionEnable(col, enable);
    }

    bool Access<EVO_CTest>::SetInstrCellValue(int row, int col, const char* newValue)
    {
        if (IsDisplayAccessAllowed())
            return ptr()->::EVO_CTest::SetInstrCellValue(row, col, newValue);
        else
            return false;
    }

    void Access<EVO_CTest>::SetMetricsMode(EVO_CTest::Metrics m)
    {
        return ptr()->::EVO_CTest::SetMetricsMode(m);
    }

    bool Access<EVO_CTest>::SetSectionCellValue(int row, int col, const char* newValue)
    {
        if (IsDisplayAccessAllowed())
            return ptr()->::EVO_CTest::SetSectionCellValue(row, col, newValue);
        else
            return false;
    }

    void Access<EVO_CTest>::SetSerialEnable(bool enable)
    {
        return ptr()->::EVO_CTest::SetSerialEnable(enable);
    }

    bool Access<EVO_CTest>::SetSyncCellValue(int row, int col, const char* newValue)
    {
        if (IsDisplayAccessAllowed())
            return ptr()->::EVO_CTest::SetSyncCellValue(row, col, newValue);
        else
            return false;
    }

    UTL_BreakpointList Access<EVO_CTest>::GetBreakpointList()
    {
        if (IsDisplayAccessAllowed())
            return ptr()->::EVO_CTest::GetBreakpointList();
        else
            return UTL_BreakpointList();
    }

    bool Access<EVO_CTest>::SetBreakpointList(const UTL_BreakpointList& blist)
    {
        if (IsDisplayAccessAllowed())
            return ptr()->::EVO_CTest::SetBreakpointList(blist);
        else
            return false;
    }

    bool Access<EVO_CTest>::AddNewBreakpoint(const char* bname)
    {
        if (IsDisplayAccessAllowed())
            return ptr()->::EVO_CTest::AddNewBreakpoint(bname);
        else
            return false;
    }

    Expr* Access<EVO_CTest>::ChangeGlobalResultExpr(const char* arg1)
    {
        if (IsDisplayAccessAllowed())
            return ptr()->::EVO_CTest::ChangeGlobalResultExpr(arg1);
        else
            return NULL;
    }

    bool Access<EVO_CTest>::UsesGlobalResult() const
    {
        return ptr()->::EVO_CTest::UsesGlobalResult();
    }

    const ev_type* Access<EVO_CTest>::GetSetupObjectTypes(evt_object_type arg1) const
    {
        return ptr()->::EVO_CTest::GetSetupObjectTypes(arg1);
    }
    
    template class Access<::EVO_CTest>;
    template class BaseObjectCaster<::EVO_CTest>;
}}
