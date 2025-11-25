#pragma once
#include "BaseObject.h"
#include "include/Breakpoint.h" // needed for UTL_BreakpointList
#include "EVO_CTest.hxx"

namespace stgcore { namespace PrivacyWrappers {

    template <>
    class Access<::EVO_CTest> : public BaseObjectCaster<::EVO_CTest>
    {
    public:
        using BaseObjectCaster::BaseObjectCaster;
        using BaseObjectCaster::type;
        using BaseObjectCaster::operator=;
        using BaseObjectCaster::operator==;
        using BaseObjectCaster::operator!=;
        using BaseObjectCaster::operator->;

        bool               AutoComputeBase() const;
        void               AutomaticSort();
        void               DeleteSectionCellCol(int col);
        void               DeleteSectionCellRow(int row, int col);
        bool               DoExecute();
        UTL_ToolCellData   GetAttrCellData(int row, int col);
        UTL_ToolCellData   GetDigitalCellData(int row, int col);
        bool               GetDisplayPeriod() const;
        UTL_ToolCellData   GetExecCellData(int row, int col);
        UTL_ToolCellData   GetInstrCellData(int row, int col);
        int                GetMaxNumAttrCellCols() const;
        int                GetMaxNumDigitalCellCols() const;
        int                GetMaxNumExecCellCols() const;
        int                GetMaxNumInstrCellCols() const;
        int                GetMaxNumSectionCellCols() const;
        int                GetMaxNumSyncCellCols() const;
        EVO_CTest::Metrics GetMetricsMode() const;
        void               GetMetricsOptions(EVO_CTest::Options& options) const;
        int                GetNumAttrCellRows() const;
        int                GetNumDigitalCellRows() const;
        int                GetNumExecCellRows() const;
        int                GetNumExecCellSectionCols() const;
        int                GetNumInstrCellRows() const;
        int                GetNumSectionCellRows() const;
        int                GetNumSyncCellRows() const;
        UTL_ToolCellData   GetSectionCellData(int row, int col);
        void               GetSerialOptions(EVO_CTest::Options& options) const;
        EVCT_Status::State GetState() const;
        UTL_ToolCellData   GetSyncCellData(int row, int col);
        const char*        GetTotalCTestTimeStr() const;
        void               InsertSectionCellCol(int col, const char* section);
        void               InsertSectionCellRow(int row, int col, const char* testGrp);
        void               IsBeingLoadedByTestTool();
        bool               IsButtonEnabled(EVO_CTest::EXEC_BUTTONS button) const;
        bool               IsPrimaryDigitalCell(int col) const;
        bool               IsPrimaryInstrCell(int col) const;
        bool               IsPrimarySyncCell(int col) const;
        bool               IsSectionEnabled(int sectionIndex) const;
        bool               IsUserValDigitalCell(int col) const;
        bool               IsUserValInstrCell(int col) const;
        bool               IsUserValSyncCell(int col) const;
        bool               MoveAfterExecCellRows(int startRow, int numRows, int toRow);
        bool               MoveBeforeExecCellRows(int startRow, int numRows, int toRow);
        bool               MoveDownExecCellRows(int startRow, int numRows);
        bool               MoveUpExecCellRows(int startRow, int numRows);
        void               ResyncExecuteTable(bool warnUser = true);
        bool               SerialEnabled() const;
        void               SetAllDigitalPrimary(bool on);
        void               SetAllInstrPrimary(bool on);
        void               SetAllSyncPrimary(bool on);
        bool               SetAttrCellValue(int row, int col, const char* newValue);
        void               SetAutoComputeBase(bool autoCompute);
        bool               SetDigitalCellValue(int row, int col, const char* newValue);
        void               SetDisplayPeriod(bool period);
        bool               SetExecCellSectionEnable(int col, bool enable);
        bool               SetInstrCellValue(int row, int col, const char* newValue);
        void               SetMetricsMode(EVO_CTest::Metrics m);
        bool               SetSectionCellValue(int row, int col, const char* newValue);
        void               SetSerialEnable(bool enable);
        bool               SetSyncCellValue(int row, int col, const char* newValue);

        UTL_BreakpointList GetBreakpointList();
        bool               SetBreakpointList(const UTL_BreakpointList& blist);
        bool               AddNewBreakpoint(const char* bname);
        Expr*              ChangeGlobalResultExpr(const char*);
        bool               UsesGlobalResult() const;
        const ev_type*     GetSetupObjectTypes(evt_object_type) const;
    };

    extern template class Access<::EVO_CTest>;
    extern template class BaseObjectCaster<::EVO_CTest>;
}}
