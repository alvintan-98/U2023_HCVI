#include "Wrap_UTL_UTest.h"
#include "IsDisplayAccessAllowed.h"
#include "/vobs/src/include/expr.hxx"

namespace stgcore { namespace PrivacyWrappers {

    BaseSymbol* Access<UTL_UTest>::GetFullyVisibleBasePtr()
    {
        if (IsDisplayAccessAllowed())
            return GetBasePointer();
        else
            return NULL;
    }

    bool Access<UTL_UTest>::AddNewBlockBreakpoint(const int block_index, const char* bname)
    {
        return GetFullyVisibleBlock(block_index) ? ptr()->::UTL_UTest::AddNewBlockBreakpoint(block_index, bname) : false;
    }

    bool Access<UTL_UTest>::AppendArrayOfElem(int blockNum, int row, int col, EVO_FlowNode* flowNodeContext)
    {
        return GetFullyVisibleBlock(blockNum) ? ptr()->::UTL_UTest::AppendArrayOfElem(blockNum, row, col, flowNodeContext) : false;
    }

    UUT_Block* Access<UTL_UTest>::AppendBlock(UUT_Block* block)
    {
        if (IsDisplayAccessAllowed())
            return ptr()->::UTL_UTest::AppendBlock(block);
        else
            return NULL;
    }

    void Access<UTL_UTest>::Close(int blockNum)
    {
        return ptr()->::UTL_UTest::Close(blockNum);
    }

    bool Access<UTL_UTest>::DeleteArrayOfElem(int blockNum, int row, int col, EVO_FlowNode* flowNodeContext)
    {
        return GetFullyVisibleBlock(blockNum) ? ptr()->::UTL_UTest::DeleteArrayOfElem(blockNum, row, col, flowNodeContext) : false;
    }

    void Access<UTL_UTest>::DeleteBlock(int index, bool forInheritancePropagation)
    {
        if (IsDisplayAccessAllowed())
            return ptr()->::UTL_UTest::DeleteBlock(index, forInheritancePropagation);
        else
            return;
    }

    bool Access<UTL_UTest>::DoExecute(EVO_FlowNode* fn, UUT_Block* block)
    {
        return ptr()->::UTL_UTest::DoExecute(fn, block);
    }

    bool Access<UTL_UTest>::CallReExecuteBlock(int blockNumber)
    {
        return ptr()->::UTL_UTest::CallReExecuteBlock(blockNumber);
    }

    bool Access<UTL_UTest>::DoInitialize(EVO_FlowNode* fn, UUT_Block* block)
    {
        return ptr()->::UTL_UTest::DoInitialize(fn, block);
    }

    bool Access<UTL_UTest>::DoParamCheck(EVO_FlowNode* fn, UUT_Block* block)
    {
        return ptr()->::UTL_UTest::DoParamCheck(fn, block);
    }

    UUT_Block* Access<UTL_UTest>::GetBlock(int index) const
    {
        return ptr()->::UTL_UTest::GetBlock(index);
    }

    UUT_Block* Access<UTL_UTest>::GetFullyVisibleBlock(int index) const
    {
        UUT_Block* ret = GetBlock(index);
        if (ret && stgcore::PrivacyWrappers::IsDisplayAccessAllowed(ret->GetDerivedPrivacy()))
            return ret;
        else
            return NULL;
    }

    UUT_Block* Access<UTL_UTest>::GetBlockIfFullyVisibleTest(int index) const
    {
        if (IsDisplayAccessAllowed())
            return GetBlock(index);
        else
            return NULL;
    }

    UTL_BreakpointList Access<UTL_UTest>::GetBlockBreakpointList(const int block_index)
    {
        if (IsDisplayAccessAllowed())
            return ptr()->::UTL_UTest::GetBlockBreakpointList(block_index);
        else
            return UTL_BreakpointList();
    }

    const char* Access<UTL_UTest>::GetBlockBreakpointState(const int block_index)
    {
        return ptr()->::UTL_UTest::GetBlockBreakpointState(block_index);
    }

    UTL_ToolCellData Access<UTL_UTest>::GetCellData(int blockNum, int row, int col)
    {
        auto block = GetFullyVisibleBlock(blockNum);
        // row = 0 is the 'header' row 
        // col = 0 is name, col = 1 is Enable, col = 4 is Result and should be displayed even if Private
        if (row == 0 || (row == 1 && (col <= 1 || col == 4)) || block)
        {
            auto cellData =  ptr()->::UTL_UTest::GetCellData(blockNum, row, col);
            auto *expr = cellData.GetExpr();
            if (expr && !expr->IsStatusFlagSet(FORCE_PUBLIC_DISPLAY))
                expr->SetStatusFlag(FORCE_PUBLIC_DISPLAY);

            return cellData;
        }
        return UTL_ToolCellData(nullptr, nullptr);
    }

    int Access<UTL_UTest>::GetMaxNumCellCols(int blockNum) const
    {
        auto block = GetFullyVisibleBlock(blockNum);
        int maxCol = ptr()->::UTL_UTest::GetMaxNumCellCols(blockNum);
        if (block)
            return maxCol;
        else
            // Most we'll display is up to Result, but lesson learned from dummy block
            // on row...guard against crashes just in case
            return std::min(5, maxCol); 
    }

    int Access<UTL_UTest>::GetNumBlocks(bool includeDummyBlock) const
    {
        return ptr()->::UTL_UTest::GetNumBlocks(includeDummyBlock);
    }

    int Access<UTL_UTest>::GetNumCellCols(int blockNum, int rowNum) const
    {
        auto block = GetFullyVisibleBlock(blockNum);
        int numCols = ptr()->::UTL_UTest::GetNumCellCols(blockNum, rowNum);
        if (block)
            return numCols;
        else
            // Most we'll display is up to Result, but lesson learned from dummy block
            // on row...guard against crashes just in case
            return std::min(5, numCols);
    }

    int Access<UTL_UTest>::GetNumCellRows(int blockNum) const
    {
        auto block = GetFullyVisibleBlock(blockNum);
        int numRows = ptr()->::UTL_UTest::GetNumCellRows(blockNum);
        if (block)
            return numRows;
        else
            // only show header and Enable/Result row, but beware dummy block
            return std::min(2, numRows); 
    }

    int Access<UTL_UTest>::GetNumRowsInColForGroup(int blockNum, int row, int col) const
    {
        return ptr()->::UTL_UTest::GetNumRowsInColForGroup(blockNum, row, col);
    }

    int Access<UTL_UTest>::GetParamGroupIndex(int blockNum, int row, int col) const
    {
        return ptr()->::UTL_UTest::GetParamGroupIndex(blockNum, row, col);
    }

    bool Access<UTL_UTest>::InputParamsAreInContext(EVO_FlowNode* fn) const
    {
        return ptr()->::UTL_UTest::InputParamsAreInContext(fn);
    }

    bool Access<UTL_UTest>::InsertArrayOfElem(int blockNum, int row, int col, EVO_FlowNode* flowNodeContext)
    {
        return GetFullyVisibleBlock(blockNum) ? ptr()->::UTL_UTest::InsertArrayOfElem(blockNum, row, col, flowNodeContext) : false;
    }

    UUT_Block* Access<UTL_UTest>::InsertBlock(int index, UUT_Block* block, bool forInheritancePropagation)
    {
        if (IsDisplayAccessAllowed())
            return ptr()->::UTL_UTest::InsertBlock(index, block, forInheritancePropagation);
        else
            return NULL;
    }

    void Access<UTL_UTest>::IsBeingLoadedByTestTool()
    {
        return ptr()->::UTL_UTest::IsBeingLoadedByTestTool();
    }

    bool Access<UTL_UTest>::IsBlockEnabled(int index, ev_SiteNumber site) const
    {
        return ptr()->::UTL_UTest::IsBlockEnabled(index, site);
    }

    bool Access<UTL_UTest>::IsOpen(int blockNum) const
    {
        return ptr()->::UTL_UTest::IsOpen(blockNum);
    }

    void Access<UTL_UTest>::Open(int blockNum)
    {
        return ptr()->::UTL_UTest::Open(blockNum);
    }

    bool Access<UTL_UTest>::OutputParamsAreInContext(EVO_FlowNode* fn) const
    {
        return ptr()->::UTL_UTest::OutputParamsAreInContext(fn);
    }

    bool Access<UTL_UTest>::SetBlockBreakpointList(const int block_index, const UTL_BreakpointList& blist)
    {
        return GetFullyVisibleBlock(block_index) ? ptr()->::UTL_UTest::SetBlockBreakpointList(block_index, blist) : false;
    }

    bool Access<UTL_UTest>::SetCellValue(int blockNum, int row, int col, const char* newValue, EVO_FlowNode* flowNodeContext)
    { 
        auto block = GetFullyVisibleBlock(blockNum);
        // allow change to Enable
        if (block || (row==1 && col == 1))
            return ptr()->::UTL_UTest::SetCellValue(blockNum, row, col, newValue, flowNodeContext);
        else
            return false;
    }

    void Access<UTL_UTest>::SetShowTagName(bool showName)
    {
        return ptr()->::UTL_UTest::SetShowTagName(showName);
    }

    void Access<UTL_UTest>::TurnWrappingOff(int blockNum)
    {
        return ptr()->::UTL_UTest::TurnWrappingOff(blockNum);
    }

    void Access<UTL_UTest>::TurnWrappingOn(int blockNum)
    {
        return ptr()->::UTL_UTest::TurnWrappingOn(blockNum);
    }

    bool Access<UTL_UTest>::ValidBlockIndex(int index) const
    {
        return ptr()->::UTL_UTest::ValidBlockIndex(index);
    }

    bool Access<UTL_UTest>::WrappingIsOn(int blockNum) const
    {
        return ptr()->::UTL_UTest::WrappingIsOn(blockNum);
    }

    void Access<UTL_UTest>::SureTestExpandEnabledBreakpoints()
    {
        return ptr()->UTL_UTest::SureTestExpandEnabledBreakpoints();
    }

    bool Access<UTL_UTest>::AddDeviceSetupRow(int blockNum, int row, int col, bool appendRow, bool suppressCellMatrix)
    {
        return GetFullyVisibleBlock(blockNum) ? ptr()->::UTL_UTest::AddDeviceSetupRow(blockNum, row, col, appendRow, suppressCellMatrix) : false;
    }

    bool Access<UTL_UTest>::DeleteDeviceSetupRow(int blockNum, int row, int col)
    {
        return GetFullyVisibleBlock(blockNum) ? ptr()->::UTL_UTest::DeleteDeviceSetupRow(blockNum, row, col) : false;
    }

    bool Access<UTL_UTest>::AddResultsProcessingRow(int blockNum, int row, int col, bool appendRow, const char* inputValue, bool forInheritancePropagation)
    {
        return GetFullyVisibleBlock(blockNum) ? ptr()->::UTL_UTest::AddResultsProcessingRow(blockNum, row, col, appendRow, inputValue, forInheritancePropagation) : false;
    }

    bool Access<UTL_UTest>::DeleteResultsProcessingRow(int blockNum, int row, int col, bool forInheritancePropagation)
    {
        return GetFullyVisibleBlock(blockNum) ? ptr()->::UTL_UTest::DeleteResultsProcessingRow(blockNum, row, col, forInheritancePropagation) : false;
    }

    bool Access<UTL_UTest>::CellExecuteSetup(int blockNum, int row, int col)
    {
        return GetFullyVisibleBlock(blockNum) ? ptr()->::UTL_UTest::CellExecuteSetup(blockNum, row, col) : false;
    }

    bool Access<UTL_UTest>::CellExecuteRow(int blockNum, int row, int col)
    {
        return GetFullyVisibleBlock(blockNum) ? ptr()->::UTL_UTest::CellExecuteRow(blockNum, row, col) : false;
    }

    bool Access<UTL_UTest>::CellDebugExecuteRow(int blockNum, int row, int col, bool debugAndExecute)
    {
        return GetFullyVisibleBlock(blockNum) ? ptr()->::UTL_UTest::CellDebugExecuteRow(blockNum, row, col, debugAndExecute) : false;
    }

    UTL::StringS Access<UTL_UTest>::CellDisplayValue(int blockNum, int row, int col)
    {
        return GetFullyVisibleBlock(blockNum) ? ptr()->::UTL_UTest::CellDisplayValue(blockNum, row, col) : UTL::UTL_VOID;
    }
 
    UTL_BreakpointList Access<UTL_UTest>::GetBreakpointList()
    {
        if (IsDisplayAccessAllowed())
            return ptr()->::UTL_UTest::GetBreakpointList();
        else
            return UTL_BreakpointList();
    }

    bool Access<UTL_UTest>::SetBreakpointList(const UTL_BreakpointList& blist)
    {
        if (IsDisplayAccessAllowed())
            return ptr()->::UTL_UTest::SetBreakpointList(blist);
        else
            return false;
    }

    bool Access<UTL_UTest>::AddNewBreakpoint(const char* bname)
    {
        if (IsDisplayAccessAllowed())
            return ptr()->::UTL_UTest::AddNewBreakpoint(bname);
        else
            return false;
    }

    Expr* Access<UTL_UTest>::ChangeGlobalResultExpr(const char* arg1)
    {
        if (IsDisplayAccessAllowed())
            return ptr()->::UTL_UTest::ChangeGlobalResultExpr(arg1);
        else
            return NULL;
    }

    bool Access<UTL_UTest>::UsesGlobalResult() const
    {
        return ptr()->::UTL_UTest::UsesGlobalResult();
    }

    const ev_type* Access<UTL_UTest>::GetSetupObjectTypes(evt_object_type arg1) const
    {
        return ptr()->::UTL_UTest::GetSetupObjectTypes(arg1);
    }

    int Access<UTL_UTest>::ExecMasks(boolean section)
    {
        return ptr()->::UTL_UTest::ExecMasks(section);
    }

    bool Access<UTL_UTest>::DebugMethod(int blockNum)
    {
        return ptr()->::UTL_UTest::DebugMethod(blockNum);
    }

    template class Access<::UTL_UTest>;
    template class BaseObjectCaster<::UTL_UTest>;
}}
