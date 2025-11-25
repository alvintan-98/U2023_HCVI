#pragma once
#include "BaseObject.h"
#include "UTL_UTest.h"

namespace stgcore { namespace PrivacyWrappers {

    template <>
    class Access<::UTL_UTest> : public BaseObjectCaster<::UTL_UTest>
    {
    public:
        using BaseObjectCaster::BaseObjectCaster;
        using BaseObjectCaster::type;
        using BaseObjectCaster::operator=;
        using BaseObjectCaster::operator==;
        using BaseObjectCaster::operator!=;
        using BaseObjectCaster::operator->;

        BaseSymbol*        GetFullyVisibleBasePtr();
        bool               AddNewBlockBreakpoint(const int block_index, const char* bname);
        bool               AppendArrayOfElem(int blockNum, int row, int col, EVO_FlowNode* flowNodeContext = nullptr);
        UUT_Block*         AppendBlock(UUT_Block* block = NULL);
        void               Close(int blockNum);
        bool               DeleteArrayOfElem(int blockNum, int row, int col, EVO_FlowNode* flowNodeContext = nullptr);
        void               DeleteBlock(int index, bool forInheritancePropagation = false);
        bool               DoExecute(EVO_FlowNode* fn, UUT_Block* block = NULL);
        bool               CallReExecuteBlock(int blockNumber);
        bool               DoInitialize(EVO_FlowNode* fn, UUT_Block* block = NULL);
        bool               DoParamCheck(EVO_FlowNode* fn, UUT_Block* block = NULL);
        UUT_Block*         GetBlock(int index) const;
        UUT_Block*         GetFullyVisibleBlock(int index) const;
        UUT_Block*         GetBlockIfFullyVisibleTest(int index) const;
        UTL_BreakpointList GetBlockBreakpointList(const int block_index);
        const char*        GetBlockBreakpointState(const int block_index);
        UTL_ToolCellData   GetCellData(int blockNum, int row, int col);
        int                GetMaxNumCellCols(int blockNum) const;
        int                GetNumBlocks(bool includeDummyBlock = true) const;
        int                GetNumCellCols(int blockNum, int rowNum) const;
        int                GetNumCellRows(int blockNum) const;
        int                GetNumRowsInColForGroup(int blockNum, int row, int col) const;
        int                GetParamGroupIndex(int blockNum, int row, int col) const;
        bool               InputParamsAreInContext(EVO_FlowNode* fn) const;
        bool               InsertArrayOfElem(int blockNum, int row, int col, EVO_FlowNode* flowNodeContext = nullptr);
        UUT_Block*         InsertBlock(int index, UUT_Block* block = NULL, bool forInheritancePropagation = false);
        void               IsBeingLoadedByTestTool();
        bool               IsBlockEnabled(int index, ev_SiteNumber site = Expr::GetDisplaySite()) const;
        bool               IsOpen(int blockNum) const;
        void               Open(int blockNum);
        bool               OutputParamsAreInContext(EVO_FlowNode* fn) const;
        bool               SetBlockBreakpointList(const int block_index, const UTL_BreakpointList& blist);
        bool               SetCellValue(int blockNum, int row, int col, const char* newValue, EVO_FlowNode* flowNodeContext = NULL);
        void               SetShowTagName(bool showName);
        void               TurnWrappingOff(int blockNum);
        void               TurnWrappingOn(int blockNum);
        bool               ValidBlockIndex(int index) const;
        bool               WrappingIsOn(int blockNum) const;
        void               SureTestExpandEnabledBreakpoints();
        bool               AddDeviceSetupRow(int blockNum, int row, int col, bool appendRow, bool suppressCellMatrix = false);
        bool               DeleteDeviceSetupRow(int blockNum, int row, int col);
        bool               AddResultsProcessingRow(int blockNum, int row, int col, bool appendRow, const char* inputValue, bool forInheritancePropagation = false);
        bool               DeleteResultsProcessingRow(int blockNum, int row, int col, bool forInheritancePropagation = false);
        bool               CellExecuteSetup(int blockNum, int row, int col);
        bool               CellExecuteRow(int blockNum, int row, int col);
        bool               CellDebugExecuteRow(int blockNum, int row, int col, bool debugAndExecute);
        UTL::StringS       CellDisplayValue(int blockNum, int row, int col);

        UTL_BreakpointList GetBreakpointList();
        bool               SetBreakpointList(const UTL_BreakpointList& blist);
        bool               AddNewBreakpoint(const char* bname);
        Expr*              ChangeGlobalResultExpr(const char*);
        bool               UsesGlobalResult() const;
        const ev_type*     GetSetupObjectTypes(evt_object_type) const;
        int                ExecMasks(boolean section = FALSE);
        bool               DebugMethod(int blockNum);

    };

    extern template class Access<::UTL_UTest>;
    extern template class BaseObjectCaster<::UTL_UTest>;
}}
