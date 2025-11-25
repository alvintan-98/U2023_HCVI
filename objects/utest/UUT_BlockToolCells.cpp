//
// Copyright (C) LTX Corporation 2007
//               ALL RIGHTS RESERVED
//
// Author: Diana Snitily
// Module: UUT_BlockToolCells.cpp
// Created: Jul 11, 2007
// Description:
//   This file contains all the UTL_UTest and UUT_Block functions that provide all
//   the information for the cells in the blockto the tool, along with all of their
//   support classes. 
//


#include <sstream>
#include <utility>
#include <UTL_UTest.h>
#include <UTL_BaseMid.h>
#include <UTL_TMBaseExec.h>
#include <UTL_LimitTable.h>
#include "BaseStatusObj.hxx"
#include "ExprFinderMetaData.h"
#include "MemoryDescriptor.hxx"
#include "ShmDebugInfo.hxx"
#include "UNO_DeviceSetup.h"
#include "UNO_DeviceSetupGUICommon.h"
#include "UTL_ToolCellMatrix.h"
#include "include/PrivacyEnum.h"
#include "UNO_DeviceSetupCommon.h"
#include "GhostExec.hxx"
#include <bits/stdc++.h>
#include <boost/algorithm/string.hpp>

using namespace std;
using namespace DeviceSetupGUICommon;
using namespace DeviceSetupGUICommon::DeviceSetupShared;


static const char* UUT_BLOCK_CLASS_NAME = "UUT_Block";


////////////////////////////////////////////////////////////////////////////////
//
//  Miscellaneous labels for some of the cells in the block
//
enum BlockCells {
  TITLE_CELL = 0, 
  EXEC_CELL,
  BREAKPOINT_CELL,
  NUM_BLOCK_CELLS
};

static const char *BlockCellLabels[NUM_BLOCK_CELLS] = {
  "Block Title",
  "Exec",
  "Breakpoints"
};

// This is for the NO_CELLs that are in the rows of any of the parameter groups
// I could use UTL_StaticCellInfo::NullRow, but 1) it is better if all the rows in
// the cell matrix know what class they belong to and this version has the block
// class name, and 2) I need the IS_PARAM_GROUP_CELL attribute set so that the
// GetParamGroupIndex function knows the cell is in a group.
static const UTL_StaticCellInfo BLOCK_NULL_CELL = 
{ 
  -1,
  -1,
  UTL_ToolCellInfo::NO_CELL,
  UTL_ToolCellInfo::IS_PARAM_GROUP_CELL,
  UUT_BLOCK_CLASS_NAME,
  -1
};


////////////////////////////////////////////////////////////////////////////////
//
//
// These functions are the callbacks that are referenced in the cell info
// structures below.
//
// Note that these are intentionally not member functions for two reasons:
// 1. First we believe this cell matrix structure will very likely be reused to
//    represent the tool cells of other objects, so making the callbacks pointers to
//    members of UUT_Block would ultimately have required reworking it to be
//    more generic.
// 2. Pointers to members would have required the member functions to be public in
//    order to be able to reference them in the static structures below and I wanted 
//    to avoid that.
//

namespace {

    // Use this function to check and get the current DeviceSetup's row info
    // block: The block, of course
    // whichDeviceSetup: The integer value that references either the "Setup" or "Exit" DeviceSetup
    //      0: Setup
    //      1: Exit
    // rowIndex: The integer value extracted from the cell or UTC_CallbackArgs for row index reference
    // isSetCall: If true, we are attempting to do modifications to the UNO_DeviceSetup object
    VisualInfoShared* GetVisualInfo(UUT_Block& block, int whichDeviceSetup, int rowIndex, bool isSetCall = false)
    {
        VisualInfoShared* rval = nullptr;
        if (whichDeviceSetup == 0)
        {
            rval = block.GetSetupVisualInfo(rowIndex);
            if (!rval || !rval->objOwner.dref() || rval->objRow < 0)
                return nullptr;

            // Make local if we are making modifications and if is top level DeviceSetup
            // and is inherited, rebuild visual info for new anonymous DeviceSetup
            if (isSetCall && !block.IsDeviceSetupLocal() && rval->layersDeep == 0)
            {
                block.MakeDeviceSetupLocal();
                block.InitializeDeviceSetupVisualInfo();
                rval = block.GetSetupVisualInfo(rowIndex);
            }
        }
        else
        {
            rval = block.GetExitVisualInfo(rowIndex);
            if (!rval || !rval->objOwner.dref() || rval->objRow < 0)
                return nullptr;

            // Make local if we are making modifications and if is top level DeviceSetup
            // and is inherited, rebuild visual info for new anonymous DeviceSetup
            if (isSetCall && !block.IsExitLocal() && rval->layersDeep == 0)
            {
                block.MakeExitLocal();
                block.InitializeDeviceExitVisualInfo();
                rval = block.GetExitVisualInfo(rowIndex);
            }
        }

        return rval;
    }

    /*////////////////////////////////////////////////////*/
    int ENCODE_COL(int column)
    {
        return column;
    }

    int ENCODE_ROW(int row)
    {
        return row << 16;
    }
    /*////////////////////////////////////////////////////*/

    int MAKE_ADDR_RC(int row, int column)
    {
        return (ENCODE_ROW(row) | ENCODE_COL(column));
    }

    /*////////////////////////////////////////////////////*/
    int EXTRACT_DUT_INDEX(const UTC_CallbackArgs &args)
    {
        int addr = args.GetIndex1();
        return (0x0000FFFF & addr);
    }

    int EXTRACT_DUT_INDEX(UTL_ToolCellInfo const* cellInfo)
    {
        int addr = cellInfo->GetCellId1();
        return (0x0000FFFF & addr);
    }
    /*////////////////////////////////////////////////////*/

    /*////////////////////////////////////////////////////*/
    int EXTRACT_DUT_ROW(const UTC_CallbackArgs &args)
    {
        int addr = args.GetIndex2();
        return (0xFFFF0000 & addr) >> 16;
    }

    int EXTRACT_DUT_ROW(UTL_ToolCellInfo const* cellInfo)
    {
        int addr = cellInfo->GetCellId2();
        return (0xFFFF0000 & addr) >> 16;
    }
    /*////////////////////////////////////////////////////*/

    /*////////////////////////////////////////////////////*/
    int EXTRACT_DUT_COL(const UTC_CallbackArgs &args)
    {
        int addr = args.GetIndex2();
        return (0x0000FFFF & addr);
    }
    /*////////////////////////////////////////////////////*/

    // I want to enforce passing in the entire cell class rather than the int from GetSpare3()
    // Reason being is to ensure that GetSpare3 is used rather than any integer being passed through
    inline int EXTRACT_DUT_GROUP(UTL_ToolCellInfo const* cellInfo)
    {
        if (!cellInfo)
            return -1;
        int addr = cellInfo->GetCellId1();
        return (0xFFFF0000 & addr) >> 16;
    }

    // RESULTS PROCESSING FUNCTIONS

    // Wrapper with same functionality
    int EXTRACT_RP_ROW(const UTC_CallbackArgs &args)
    {
        return EXTRACT_DUT_ROW(args);
    }

    // Wrapper with same functionality
    int EXTRACT_RP_PARAM_COL(const UTC_CallbackArgs &args)
    {
        return EXTRACT_DUT_COL(args);
    }
}

static const char* GetResultsProcessingExecObjectName(const UTC_CallbackArgs &args)
{
    const char* execName = nullptr;
    UUT_Block *block = (UUT_Block *)args.GetObject();
    if (block != nullptr)
        execName = block->GetResultsProcessingExecName(args.GetIndex2());

    return execName;
}
static ev_type GetResultsProcessingExecObjectType(const UTC_CallbackArgs &args)
{
    return EV_MID_FUNC_DESCRIPTOR;
}

static const BaseSymbol* GetResultsProcessingExecObject(const UTC_CallbackArgs &args)
{
    const BaseSymbol* execObject = nullptr;
    UUT_Block *block = (UUT_Block *)args.GetObject();
    if (block != nullptr)
        execObject = block->GetResultsProcessingExec(args.GetIndex2());

    return execObject;
}

static bool SetResultsProcessingExecExpr(const UTC_CallbackArgs &args)
{
    bool rval = false;
    UUT_Block *block = (UUT_Block *)args.GetObject();
    if (block != nullptr)
        rval = block->SetResultsProcessingExecExpr(args.GetIndex2(), args.GetString());

    return rval;
}

static bool GetResultsProcessingExecIsInherited(const UTC_CallbackArgs &args)
{
    bool rval = false;
    UUT_Block *block = (UUT_Block *)args.GetObject();
    if (block != nullptr)
        rval = block->GetResultsProcessingExecIsInherited(args.GetIndex2());

    return rval;
}

static const char* GetResultsProcessingTagName(const UTC_CallbackArgs &args)
{
    const char* tagName = nullptr;
    UUT_Block *block = (UUT_Block *)args.GetObject();
    if (block != nullptr)
        tagName = block->GetResultsProcessingTagName(args.GetIndex2());

    return tagName;
}

static bool SetResultsProcessingTagName(const UTC_CallbackArgs &args)
{
    bool rval = false;
    UUT_Block *block = (UUT_Block *)args.GetObject();
    if (block != nullptr)
        rval = block->SetResultsProcessingTagName(args.GetIndex2(), args.GetString());

    return rval;
}

const char* GetResultsProcessingEnableStr(const UTC_CallbackArgs &args)
{
    const char* enableStr = nullptr;
    UUT_Block *block = (UUT_Block *)args.GetObject();
    if (block != nullptr)
        enableStr = block->GetResultsProcessingEnableStr(args.GetIndex2());

    return enableStr;
}

static Expr* GetResultsProcessingEnableExpr(const UTC_CallbackArgs &args)
{
    Expr *rval = nullptr;
    UUT_Block *block = (UUT_Block *)args.GetObject();
    if (block != nullptr)
        rval = block->GetResultsProcessingEnableExpr(args.GetIndex2());

    return rval;
}

static const ExprType& GetResultsProcessingEnableExprType(const UTC_CallbackArgs &args)
{
    static ExprType rval;
    UUT_Block *block = (UUT_Block *)args.GetObject();
    if (block != nullptr)
        rval = block->GetResultsProcessingEnableExprType(args.GetIndex2());

    return rval;
}

static bool SetResultsProcessingEnableExpr(const UTC_CallbackArgs &args)
{
    bool rval = false;
    UUT_Block *block = (UUT_Block *)args.GetObject();
    if (block != nullptr)
        rval = block->SetResultsProcessingEnableExpr(args.GetIndex2(), args.GetString());

    return rval;
}

static const char* GetResultsProcessingResultStr(const UTC_CallbackArgs &args)
{
    const char* rval = nullptr;
    UUT_Block *block = (UUT_Block *)args.GetObject();
    if (block != nullptr)
        rval = block->GetResultsProcessingResultStr(args.GetIndex2(), args.GetDisplayMode());

    return rval;
}

static Expr* GetResultsProcessingResult(const UTC_CallbackArgs &args)
{
    Expr *rval = nullptr;
    UUT_Block *block = (UUT_Block *)args.GetObject();
    if (block != nullptr)
        rval = block->GetResultsProcessingResult(args.GetIndex2());

    return rval;
}

static bool SetResultsProcessingResult(const UTC_CallbackArgs &args)
{
    bool rval = false;
    UUT_Block *block = (UUT_Block *)args.GetObject();
    if (block != nullptr)
        rval = block->SetResultsProcessingResult(args.GetIndex2(), args.GetString());

    return rval;
}

static const ExprType & GetResultsProcessingResultExprType(const UTC_CallbackArgs &args)
{
    static ExprType rval;
    UUT_Block *block = (UUT_Block *)args.GetObject();
    if (block != nullptr)
        rval = block->GetResultsProcessingResultExprType(args.GetIndex2());

    return rval;
}

static const char* GetResultsProcessingComment(const UTC_CallbackArgs &args)
{
    const char* rval = nullptr;
    UUT_Block *block = (UUT_Block *)args.GetObject();
    if (block != nullptr)
        rval = block->GetResultsProcessingComment(args.GetIndex2());

    return rval;
}

static bool SetResultsProcessingComment(const UTC_CallbackArgs &args)
{
    bool rval = false;
    UUT_Block *block = (UUT_Block *)args.GetObject();
    if (block != nullptr)
        rval = block->SetResultsProcessingComment(args.GetIndex2(), args.GetString());

    return rval;
}

static const char* GetResultsProcessingExecParamLabel(const UTC_CallbackArgs &args)
{
    const char* rval = nullptr;
    UUT_Block *block = (UUT_Block *)args.GetObject();
    if (block != nullptr)
    {
        int rpIndex = EXTRACT_RP_ROW(args);
        int paramIndex = EXTRACT_RP_PARAM_COL(args);
        rval = block->GetResultsProcessingExecParamLabel(rpIndex, paramIndex);
    }

    return rval;
}

static const char* GetResultsProcessingExecParamLabelToolTip(const UTC_CallbackArgs &args)
{
    const char* rval = nullptr;
    UUT_Block *block = (UUT_Block *)args.GetObject();
    if (block != nullptr)
    {
        int rpIndex = EXTRACT_RP_ROW(args);
        int paramIndex = EXTRACT_RP_PARAM_COL(args);
        rval = block->GetResultsProcessingExecParamLabelToolTip(rpIndex, paramIndex);
    }

    return rval;
}

static const char* GetResultsProcessingExecParamLabelDescription(const UTC_CallbackArgs &args)
{
    const char* rval = nullptr;
    UUT_Block *block = (UUT_Block *)args.GetObject();
    if (block != nullptr)
    {
        int rpIndex = EXTRACT_RP_ROW(args);
        int paramIndex = EXTRACT_RP_PARAM_COL(args);
        rval = block->GetResultsProcessingExecParamLabelDescription(rpIndex, paramIndex);
    }

    return rval;
}

static const char* GetResultsProcessingExecParamStr(const UTC_CallbackArgs &args)
{
    const char* rval = nullptr;
    UUT_Block *block = (UUT_Block *)args.GetObject();
    if (block != nullptr)
    {
        int rpIndex = EXTRACT_RP_ROW(args);
        int paramIndex = EXTRACT_RP_PARAM_COL(args);
        rval = block->GetResultsProcessingExecParamStr(rpIndex, paramIndex, args.GetDisplayMode());
    }

    return rval;
}

static Expr* GetResultsProcessingExecParamExpr(const UTC_CallbackArgs &args)
{
    Expr* rval = nullptr;
    UUT_Block *block = (UUT_Block *)args.GetObject();
    if (block != nullptr)
    {
        int rpIndex = EXTRACT_RP_ROW(args);
        int paramIndex = EXTRACT_RP_PARAM_COL(args);
        rval = block->GetResultsProcessingExecParamExpr(rpIndex, paramIndex);
    }

    return rval;
}

static bool SetResultsProcessingExecParamExpr(const UTC_CallbackArgs &args)
{
    bool rval = false;
    UUT_Block *block = (UUT_Block *)args.GetObject();
    if (block != nullptr)
    {
        int rpIndex = EXTRACT_RP_ROW(args);
        int paramIndex = EXTRACT_RP_PARAM_COL(args);
        rval = block->SetResultsProcessingExecParamExpr(rpIndex, paramIndex, args.GetString());
    }

    return rval;
}

static bool IsResultsProcessingParamLocal(const UTC_CallbackArgs &args)
{
    bool rval = false;
    UUT_Block *block = (UUT_Block *)args.GetObject();
    if (block == nullptr)
        return rval;

    const UTL_UTest *blockParent = block->GetParent();
    if (blockParent != nullptr && blockParent->IsInherited())
    {
        int rpIndex = EXTRACT_RP_ROW(args);
        int paramIndex = EXTRACT_RP_PARAM_COL(args);
        rval = block->IsResultsProcessingParamLocal(rpIndex, paramIndex);
    }

    return rval;
}

static const ExprType& GetResultsProcessingExecParamExprType(const UTC_CallbackArgs &args)
{
    static ExprType rval;
    UUT_Block *block = (UUT_Block *)args.GetObject();
    if (block != nullptr)
    {
        int rpIndex = EXTRACT_RP_ROW(args);
        int paramIndex = EXTRACT_RP_PARAM_COL(args);
        rval = block->GetResultsProcessingExecParamExprType(rpIndex, paramIndex);
    }

    return rval;
}

static const char* GetResultsProcessingHeaderLabel(const UTC_CallbackArgs &args)
{
    int labelIndex = args.GetIndex2();
    if (labelIndex < 0 || labelIndex >= ResultsProcessingLabels().size())
        return "";
    return ResultsProcessingLabels().at(labelIndex).labelStr.c_str();
}

static const char* GetResultsProcessingHeaderLabelToolTip(const UTC_CallbackArgs &args)
{
    int labelIndex = args.GetIndex2();
    if (labelIndex < 0 || labelIndex >= ResultsProcessingLabels().size())
        return "";
    return ResultsProcessingLabels().at(labelIndex).toolTipStr.c_str();
}

static const char* GetResultsProcessingHeaderLabelToolDescription(const UTC_CallbackArgs &args)
{
    int labelIndex = args.GetIndex2();
    if (labelIndex < 0 || labelIndex >= ResultsProcessingLabels().size())
        return "";
    return ResultsProcessingLabels().at(labelIndex).descriptionStr.c_str();
}

static const char* GetDeviceSetupArgLabel(const UTC_CallbackArgs &args)
{
    int labelIndex = args.GetIndex2();
    if (labelIndex < 0 || labelIndex >= DeviceSetupColLabels().size())
        return "";
    return DeviceSetupColLabels().at(labelIndex).labelStr.c_str();
}

static const char* GetDeviceSetupLabelToolTip(const UTC_CallbackArgs &args)
{
    int labelIndex = args.GetIndex2();
    if (labelIndex < 0 || labelIndex >= DeviceSetupColLabels().size())
        return "";
    return DeviceSetupColLabels().at(labelIndex).toolTipStr.c_str();
}

static const char* GetDeviceSetupLabelDescription(const UTC_CallbackArgs &args)
{
    int labelIndex = args.GetIndex2();
    if (labelIndex < 0 || labelIndex >= DeviceSetupColLabels().size())
        return "";
    return DeviceSetupColLabels().at(labelIndex).descriptionStr.c_str();
}

static const char* GetBlockDeviceSetupExprStr(const UTC_CallbackArgs &args)
{
    const char *rval = "";
    try
    {
        UUT_Block *block = (UUT_Block*) args.GetObject();
        if (block != nullptr)
        {
            int index2 = args.GetIndex2();
            // if value is -1, we know we are in the extra row of the DeviceSetup.  We can just return the default value
            if (index2 == -1)
                return rval;

            int rowIndex = EXTRACT_DUT_ROW(args);
            int whichDeviceSetup = EXTRACT_DUT_INDEX(args);
            auto vInfo = GetVisualInfo(*block, whichDeviceSetup, rowIndex);

            if (!vInfo)
                return rval;

            int colIndex = EXTRACT_DUT_COL(args);
            UNO_DeviceSetupRowField rowField = static_cast<UNO_DeviceSetupRowField>(colIndex);

            auto deviceSetup = vInfo->objOwner.dref();
            rval = deviceSetup->getCellCstr(vInfo->objRow, rowField, args.GetDisplayMode());
        }
    }
    catch (std::exception&) { }
    return rval;
}

static Expr* GetBlockDeviceSetupExpr(const UTC_CallbackArgs &args)
{
    Expr *rval = nullptr;
    try
    {
        UUT_Block *block = (UUT_Block*) args.GetObject();
        if (block != nullptr)
        {
            int index2 = args.GetIndex2();
            // if value is -1, we know we are in the extra row of the DeviceSetup.  We can just return the default value
            // Should never happen here, though
            if (index2 == -1)
                return rval;

            int whichDeviceSetup = EXTRACT_DUT_INDEX(args);
            int rowIndex = EXTRACT_DUT_ROW(args);
            auto vInfo = GetVisualInfo(*block, whichDeviceSetup, rowIndex);

            if (!vInfo)
                return rval;

            int colIndex = EXTRACT_DUT_COL(args);
            UNO_DeviceSetupRowField rowField = static_cast<UNO_DeviceSetupRowField>(colIndex);

            auto deviceSetup = vInfo->objOwner.dref();
            rval = deviceSetup->getCellExpr(vInfo->objRow, rowField);
        }
    }
    catch (std::exception&) { }
  
  return rval;
}

static const ExprType & GetBlockDeviceSetupExprType(const UTC_CallbackArgs &args)
{
  static ExprType rval;
    try
    {
        UUT_Block *block = (UUT_Block*) args.GetObject();
        if (block != nullptr)
        {
            int whichDeviceSetup = EXTRACT_DUT_INDEX(args);
            int rowIndex = EXTRACT_DUT_ROW(args);
            auto vInfo = GetVisualInfo(*block, whichDeviceSetup, rowIndex);

            if (!vInfo)
                return rval;

            int colIndex = EXTRACT_DUT_COL(args);
            UNO_DeviceSetupRowField rowField = static_cast<UNO_DeviceSetupRowField>(colIndex);
            auto deviceSetup = vInfo->objOwner.dref();
            auto ee = deviceSetup->getCellExpr(vInfo->objRow, rowField);
            if (ee)
                rval = ee->GetExprType();
        }
    }
    catch (std::exception&) { }
  
  return rval;
}

static ExprFinderMetaObject* GetBlockDeviceSetupArgExprFinders(const UTC_CallbackArgs& args)
{
    ExprFinderMetaObject* rval = nullptr;
    try
    {
        UUT_Block *block = (UUT_Block*) args.GetObject();
        if (block != nullptr)
        {
            int whichDeviceSetup = EXTRACT_DUT_INDEX(args);
            int rowIndex = EXTRACT_DUT_ROW(args);
            auto vInfo = GetVisualInfo(*block, whichDeviceSetup, rowIndex);

            if (!vInfo)
                return rval;

            std::string taskName = vInfo->objOwner->getCell(vInfo->objRow, UNO_DeviceSetupRowField::Task, args.GetDisplayMode());
            DeviceSetupLookup::TaskInfo taskInfo = DeviceSetupLookup::getTaskInfo(taskName);
            // We want to return the expression finder only for exprType's of "STRING" and the FinderType is "PATTERN"... For now.
            if (taskInfo.exprType == "STRING" && taskInfo.finder == DeviceSetupLookup::FinderType::PATTERN)
            {
                static ExprFinderMetaObject* staticFinder = new (BASE_SHMINFO) ExprFinderMetaObject();
                if (staticFinder->NumFinders() != 2)
                {
                    staticFinder->PutFinder(ExprFinderMetaData::FinderType::PATTERN);
                    staticFinder->PutFinder(ExprFinderMetaData::FinderType::PATTERN_BURST);
                }
                rval = staticFinder;
            }
        }
    }
    catch(std::exception&) { }
    return rval;
}

static bool SetBlockDeviceSetupExpr(const UTC_CallbackArgs &args)
{
    bool rval = false;
    try
    {
        UUT_Block *block = (UUT_Block*) args.GetObject();
        if (block != nullptr)
        {
            int whichDeviceSetup = EXTRACT_DUT_INDEX(args);

            // if index2 is -1, we know we are changing the task value of top level DeviceSetup's last row
            if (args.GetIndex2() == -1)
            {
                if (whichDeviceSetup == 0)
                {
                    // Make DeviceSetup local before making modifications
                    // and rebuild visual info
                    if (!block->IsDeviceSetupLocal())
                    {
                        block->MakeDeviceSetupLocal();
                        block->InitializeDeviceSetupVisualInfo();
                    }
                    auto topDeviceSetup = block->GetDeviceSetup();
                    rval = topDeviceSetup->insertRow(-1, args.GetString(), true);
                }
                else
                {
                    // Make DeviceSetup local before making modifications
                    // and rebuild visual info
                    if (!block->IsExitLocal())
                    {
                        block->MakeExitLocal();
                        block->InitializeDeviceExitVisualInfo();
                    }
                    auto topDeviceExit = block->GetExit();
                    rval = topDeviceExit->insertRow(-1, args.GetString(), true);
                }
                block->GetParent()->DoInterToolNotify(UTL_UTest::STRUCTURE_CHANGED);
            }
            else
            {
                int rowIndex = EXTRACT_DUT_ROW(args);
                auto vInfo = GetVisualInfo(*block, whichDeviceSetup, rowIndex, true);

                if (!vInfo)
                    return rval;

                int colIndex = EXTRACT_DUT_COL(args);
                UNO_DeviceSetupRowField rowField = static_cast<UNO_DeviceSetupRowField>(colIndex);

                auto deviceSetup = vInfo->objOwner.dref();
                rval = deviceSetup->setCell(vInfo->objRow, rowField, args.GetString(), true);
                block->GetParent()->DoInterToolNotify(UTL_UTest::VALUE_CHANGED);
            }
        }
    }
    catch (std::exception&) { }

    return rval;
}

const char* GetDeviceSetupArgDescription(const UTC_CallbackArgs& args)
{
    const char* rval = nullptr;
    try
    {
        UUT_Block *block = (UUT_Block*) args.GetObject();
        if (block != nullptr)
        {

            int colIndex = EXTRACT_DUT_COL(args);
            UNO_DeviceSetupRowField rowField = static_cast<UNO_DeviceSetupRowField>(colIndex);

            // Only have tooltips for Tasks
            if (rowField != UNO_DeviceSetupRowField::Task)
                return rval;

            int whichDeviceSetup = EXTRACT_DUT_INDEX(args);
            int rowIndex = EXTRACT_DUT_ROW(args);
            auto vInfo = GetVisualInfo(*block, whichDeviceSetup, rowIndex);

            if (!vInfo)
                return rval;

            std::string taskName = vInfo->objOwner->getCell(vInfo->objRow, UNO_DeviceSetupRowField::Task, args.GetDisplayMode());
            DeviceSetupLookup::TaskInfo taskInfo = DeviceSetupLookup::getTaskInfo(taskName);
            rval = taskInfo.tooltip.c_str();
        }
    }
    catch(std::exception&) { }
    return rval;
}

static int GetDeviceSetupLayeredIndex(const UTC_CallbackArgs& args)
{
    int rval = 0;
    try
    {
        UUT_Block *block = (UUT_Block*) args.GetObject();
        if (block != nullptr)
        {
            int whichDeviceSetup = EXTRACT_DUT_INDEX(args);
            int rowIndex = EXTRACT_DUT_ROW(args);
            auto vInfo = GetVisualInfo(*block, whichDeviceSetup, rowIndex);

            if (!vInfo)
                return rval;

            rval = vInfo->layersDeep;
        }
    }
    catch (std::exception&) { }
    return rval;
}

static bool GetIsDeviceSetupCellInherited(const UTC_CallbackArgs &args)
{
    bool rval = false;
    try
    {
        UUT_Block *block = (UUT_Block*) args.GetObject();
        if (block != nullptr)
        {
            int whichDeviceSetup = EXTRACT_DUT_INDEX(args);
            int rowIndex = EXTRACT_DUT_ROW(args);
            auto vInfo = GetVisualInfo(*block, whichDeviceSetup, rowIndex);
            bool isLocal = (whichDeviceSetup == 0 ? block->IsDeviceSetupLocal() : block->IsExitLocal());

            // shortcircuit here for additional checking
            if (!vInfo)
            {
                // If DeviceSetup is not local and index2 is -1, we know we are trying to modify the last row cell value
                if (!isLocal && args.GetIndex2() == -1)
                    rval = true;   
            }
            else
                if (!isLocal && vInfo->layersDeep == 0)
                    rval = true;
        }
    }
    catch (std::exception&) { }

    return rval;
}

static const char* GetBlockCellLabel(const UTC_CallbackArgs &args)
{
  const char *label = NULL;
  int index = args.GetIndex1();
  if (index >= 0 && index < NUM_BLOCK_CELLS)
    label =  BlockCellLabels[index];
  return label;
}


static const char* GetBlockTitle(const UTC_CallbackArgs &args)
{
  const char *title = NULL;
  UUT_Block *block = (UUT_Block *)args.GetObject();
  if (block != NULL)
    title = block->GetTitle();
  
  return title;
}

static bool SetBlockTitle(const UTC_CallbackArgs &args)
{
  bool status = false;
  UUT_Block *block = (UUT_Block *)args.GetObject();
  if (block != NULL)
    status = block->SetTitle(args.GetString());
  
  return status;
}

static const char* GetBlockExecObjectName(const UTC_CallbackArgs &args)
{
  const char *nm = NULL;
  UUT_Block *block = (UUT_Block *)args.GetObject();
  if (block != NULL)
    nm = block->GetExecObjectName();

  return nm;
}

static const BaseSymbol* GetBlockExecObject(const UTC_CallbackArgs &args)
{
  const BaseSymbol *obj = NULL;
  UUT_Block *block = (UUT_Block *)args.GetObject();
  if (block != NULL)
    obj = block->GetExecObject();
  
  return obj;
}

static bool SetBlockExecObject(const UTC_CallbackArgs &args)
{
  bool status = false;
  
  UUT_Block *block = (UUT_Block *)args.GetObject();
  if (block != NULL) 
    status = block->PutExecObject(args.GetString());
  
  return status;  
}

static const char* GetBlockBuiltInArgName(const UTC_CallbackArgs &args)
{
  return UUT_Block::GetBuiltInArgName(args.GetIndex1());
}

static Expr* GetBlockBuiltInArgExpr(const UTC_CallbackArgs &args)
{
  Expr *expr = NULL;
  UUT_Block *block = (UUT_Block *)args.GetObject();
  if (block != NULL)
    expr = block->GetBuiltInArgExpr(args.GetIndex1());
  
  return expr;
}

static const ExprType &GetBlockBuiltInArgExprType(const UTC_CallbackArgs &args)
{
  static ExprType default_rtn;
  UUT_Block *block = (UUT_Block *)args.GetObject();
  if (block != NULL)
    return block->GetBuiltInArgExprType(args.GetIndex1());
  
  return default_rtn;
}

static const char* GetBlockBuiltInArgExprStr(const UTC_CallbackArgs &args)
{
  const char *exprStr = NULL;
  UUT_Block *block = (UUT_Block *)args.GetObject();
  if (block != NULL)
    exprStr = block->GetBuiltInArgExprStr(args.GetIndex1(), args.GetDisplayMode());

  return exprStr;
}

static bool SetBlockBuiltInArgExpr(const UTC_CallbackArgs &args)
{
  bool status = false;
  UUT_Block *block = (UUT_Block *)args.GetObject();
  if (block != NULL)
    status = block->ChangeBuiltInArgExpr(args.GetIndex1(), args.GetString());
  
  return status;
}

static const char* GetBlockParamGroupLabel(const UTC_CallbackArgs &args)
{
  const char *gLabel = NULL;
  UUT_Block *block = (UUT_Block *)args.GetObject();
  if (block != NULL)
    gLabel = block->GetParamGroupLabel(args.GetIndex1());
  return gLabel;
}

static const char* GetBlockExecObjArgName(const UTC_CallbackArgs &args)
{
  const char *exprStr = NULL;
  UUT_Block *block = (UUT_Block *)args.GetObject();
  if (block != NULL)
    exprStr = block->GetArgName(args.GetIndex1());
  
  return exprStr;
}

static Expr* GetBlockExecObjArgExpr(const UTC_CallbackArgs &args)
{
  Expr *expr = NULL;
  UUT_Block *block = (UUT_Block *)args.GetObject();
  if (block != NULL)
    expr = block->GetArg(args.GetIndex1());
  
  return expr;
}

static const ExprType &GetBlockExecObjArgExprType(const UTC_CallbackArgs &args)
{
  static ExprType default_rtn;
  UUT_Block *block = (UUT_Block *)args.GetObject();
  if (block != NULL)
      return block->GetArgType(args.GetIndex1());
  
  return default_rtn;
}

static const ExprTypeArray* GetBlockExecObjArgExprTypes(const UTC_CallbackArgs &args)
{
  const ExprTypeArray *exprTypes = NULL;
  UUT_Block *block = (UUT_Block *)args.GetObject();
  if (block != NULL)
      exprTypes = block->GetArgTypes(args.GetIndex1());
  
  return exprTypes;
}

static ExprFinderMetaObject* 
GetBlockExecObjArgExprFinders(const UTC_CallbackArgs &args)
{
  ExprFinderMetaObject *exprFinders = NULL;
  UUT_Block *block = (UUT_Block *)args.GetObject();
  if (block != NULL)
    exprFinders = block->GetArgFinders(args.GetIndex1());
  
  return exprFinders;
}

static const char* GetBlockExecObjArgExprStr(const UTC_CallbackArgs &args)
{
  const char *exprStr = NULL;
  UUT_Block *block = (UUT_Block *)args.GetObject();
  if (block != NULL)
    exprStr = block->GetArgExprStr(args.GetIndex1(), args.GetDisplayMode());

  return exprStr;
}

static bool SetBlockExecObjArgExpr(const UTC_CallbackArgs &args)
{
  bool status = false;
  UUT_Block *block = (UUT_Block *)args.GetObject();
  if (block != NULL)
    status = block->ChangeArgExpr(args.GetString(), args.GetIndex1());
  
  return status;
}

static Expr* GetBlockExecObjArrayOfExpr(const UTC_CallbackArgs &args)
{
  Expr *expr = NULL;
  UUT_Block *block = (UUT_Block *)args.GetObject();
  if (block != NULL)
    expr = block->GetArg(args.GetIndex1(), args.GetIndex2());
  
  return expr;
}

static const ExprType &GetBlockExecObjArrayOfExprType(const UTC_CallbackArgs &args)
{
  static ExprType default_rtn;
  UUT_Block *block = (UUT_Block *)args.GetObject();
  if (block != NULL)
    return block->GetArgType(args.GetIndex1());
  
  return default_rtn;
}

static const ExprTypeArray* GetBlockExecObjArrayOfExprTypes(const UTC_CallbackArgs &args)
{
  const ExprTypeArray* exprArray = NULL;
  UUT_Block *block = (UUT_Block *)args.GetObject();
  if (block != NULL)
    exprArray = block->GetArgTypes(args.GetIndex1());
  
  return exprArray;
}

static const char* GetBlockExecObjArrayOfExprStr(const UTC_CallbackArgs &args)
{
  const char *exprStr = NULL;
  UUT_Block *block = (UUT_Block *)args.GetObject();
  if (block != NULL)
    exprStr = 
      block->GetArgExprStr(args.GetIndex1(), args.GetIndex2(), args.GetDisplayMode());

  return exprStr;
}


// this one is not static because it needs to be a friend of the UUT_Block class
bool SetBlockExecObjArrayOfExpr(const UTC_CallbackArgs &args)
{
    bool       status = false;
    UUT_Block* block  = (UUT_Block*)args.GetObject();
    if (block != NULL)
    {
        status         = true;
        int argIndex   = args.GetIndex1();
        int arrayIndex = args.GetIndex2();

        // I have to provide one blank row for arrays that don't have any elements yet.
        // So if the array does not have any elements and this is setting index 0, then
        // insert a new element
        int arrLen = block->GetArgArrayLen(argIndex);
        UTL_BaseMid* midPtr = block->GetExecObject();
        if (arrLen == arrayIndex && (midPtr && midPtr->ParamHasExtraRow(argIndex)))
        {
            // edit the last empty row
            UTL_TMBaseExec* execObj = block->execObject.dref();
            if (execObj == NULL)
                status = false;
            else
            {
                int          groupIndex   = -1;
                int          indexInGroup = -1;
                UTL_BaseMid* mid          = execObj->GetMid();
                mid->ParamIndexToGroup(argIndex, groupIndex, indexInGroup);

                // for current group row number
                int row = -1;
                if (!block->GetIsSureTest())
                    row = UUT_Block::GetStaticNumRows() + 1 + arrayIndex;
                else
                {
                    // get number of entry Setup rows since the UTL_BaseMid doesn't really care what is in the cellMatrix
                    // an additional 2.  One for the DeviceSetup header and one for the empty last row
                    int entrySetupNumRows = block->GetSetupVisualInfoSize() + UUT_Block::DEVICE_SETUP_PADDING_ROWS + UUT_Block::AFTER_SETUP_PADDING_ROW;
                    row                   = UUT_Block::GetStaticNumRows() + 1 + arrayIndex + entrySetupNumRows;
                }
                // Then scan thru all groups prior to this, count the number of rows for each,
                // to come up with current row #
                // SPR142138 -- true passed to block->GetMaxDataRowsInGroup tells it to take
                // display-if into account so it passes in paramDisplayIf array to the
                // execObject GetMaxDataRowsInGroup so it will ignore any params in the group
                // that are not displayed
                for (int g = 0; g < groupIndex; g++)
                {
                    int numRowsInGroup = block->GetMaxDataRowsInGroup(g, true);
                    if (numRowsInGroup > 0)
                        row += numRowsInGroup + 1; // add one for the label row;
                }

                int col = block->GetColumnIndexForGroupAndParamIndex(groupIndex, indexInGroup);
                status  = block->InsertArrayOfElem(row, col);
            }
        }
        else if (arrLen == 0)
            // then bad arrayIndex
            status = false;

        if (status)
            status = block->ChangeArgExpr(args.GetString(), argIndex, arrayIndex);
    }

  return status;
}

const char* GetBreakpointState(const UTC_CallbackArgs &args) 
{
    UUT_Block *block = (UUT_Block *)args.GetObject();
    if (block != NULL) {
	const char* bpstring = block->GetBreakpointState();
	return bpstring;
    }	
    return "";
}

const char *GetArrayOfGroupTagLabel(const UTC_CallbackArgs &args)
{
    return "Tag Name";
}

const char *GetArrayOfGroupTagName(const UTC_CallbackArgs &args)
{
    const char *tagName = NULL;
    UUT_Block *block = (UUT_Block *)args.GetObject();
    if (block != NULL)
       tagName = block->GetArrayOfGroupTagName(args.GetIndex1(), args.GetIndex2());
    return tagName;
}


bool SetArrayOfGroupTagName(const UTC_CallbackArgs &args)
{
    bool status = false;
    UUT_Block *block = (UUT_Block *)args.GetObject();
    if (block != NULL) 
       status = block->SetArrayOfGroupTagName(args.GetIndex1(), args.GetIndex2(), args.GetString()); 
    return status;
}

const char* GetTooltipStr(const UTC_CallbackArgs &args) 
{
    UUT_Block* block = (UUT_Block*)args.GetObject();
    if (block != NULL)
    {
       UTL_BaseMid* midPtr = block->GetExecObject();
       if (midPtr != NULL)
       {
            int         argIndex = args.GetIndex1();
            const char* tooltip  = midPtr->GetParamTooltipStr(argIndex);

            // if object is LimitStruct add low/high limits
            Expr* expr = block->GetArg(argIndex);
            if (expr)
            {
                UTL_LimitStruct* limit = UTL_LimitTable::GetLimitStruct(expr->GetObjectRefValue().dref());
                if (limit)
                {
                    ostringstream strm;
                    if (tooltip)
                        strm << tooltip << endl;

                    strm << "TestNumber = " << limit->GetTestNumber() << endl;

                    const char* low = limit->GetLowLimitStr(ev_ShowValue);
                    strm << "LowLimit   = " << (low ? low : "<no value>") << endl;

                    const char* high = limit->GetHighLimitStr(ev_ShowValue);
                    strm << "HighLimit  = " << (high ? high : "<no value>");

                    return EV_Buffer::Submit(strm.str().c_str());
                }
            }

            return tooltip;
       }
    }
    return "";
}


const char* GetDescriptionStr(const UTC_CallbackArgs &args) 
{
    UUT_Block *block = (UUT_Block *)args.GetObject();
    if (block != NULL) {
	UTL_BaseMid *midPtr = block->GetExecObject();
	if (midPtr != NULL) {
	    const char* desc = midPtr->GetParamDescriptionStr(args.GetIndex1());
	    return desc;
	}
    }
    return "";
}


bool TitleOrExecNeedsAllBlocksMadeLocal(const UTC_CallbackArgs &args) 
{
    UUT_Block *block = (UUT_Block *)args.GetObject();
    if (block != NULL) {
      const UTL_UTest *blockParent = block->GetParent();

      // changes to these require all the blocks to be made local in inherited tests
      // if the blocks are already local there is nothing to do and we don't want the
      // warning to the user again
      // blocks are local by default in non-inherited tests so it 
      if (blockParent != NULL  &&  !blockParent->BlocksAreLocal())
        return true;
    }
    
    return false;
}


bool TagNameNeedsArrayOfMadeLocal(const UTC_CallbackArgs &args) 
{
  UUT_Block *block = (UUT_Block *)args.GetObject();
  if (block != NULL) {
    const UTL_UTest *blockParent = block->GetParent();
    if (blockParent != NULL  &&  blockParent->IsInherited())
      if (!block->IsArrayOfArgLocal(args.GetIndex1()))
        // if the array-of arg is not already local, then tag name changes in
        // inherited tests always require making the array-of group local 
        return true;
  }

  return false;
}

bool ArrayOfNeedsMadeLocal(const UTC_CallbackArgs &args) 
{
    UUT_Block *block = (UUT_Block *)args.GetObject();
    if (block != NULL) {
      const UTL_UTest *blockParent = block->GetParent();
      if (blockParent != NULL  &&  blockParent->IsInherited()) {
        int arrayLen = block->GetArgArrayLen(args.GetIndex1());
        if (args.GetIndex2() == arrayLen   &&  
            !block->IsArrayOfArgLocal(args.GetIndex1()))
          // a new value is being added to the end of the array that is not local 
          // and that changes the size which requires that all the blocks ArrayOfs in
          // this group be made local
          return true;
      }
    }
    
    return false;
}


////////////////////////////////////////////////////////////////////////////////
//
// Initialization which places the functions above by groups into a
// UTC_CallbackFuncs object which puts itself into a table it manages
//
enum BlockCallbackGroupIndex {
    BLOCK_CELL_LABEL = 0,
    BLOCK_TITLE_CELL,
    BLOCK_EXEC_OBJ_CELL,
    BUILTIN_ARG_LABEL,
    BLOCK_BUILTIN_ARG_CELL,
    BLOCK_GROUP_LABEL,
    BLOCK_EXEC_OBJ_ARG_LABEL,
    BLOCK_EXEC_OBJ_ARG_CELL,
    BLOCK_EXEC_OBJ_ARRAY_OF_CELL,
    BLOCK_BREAKPOINT_CELL,
    BLOCK_ARRAYOF_TAG_LABEL,
    BLOCK_ARRAYOF_TAGNAME_CELL,
    BLOCK_DEVICE_SETUP_GROUP_LABEL,
    BLOCK_DEVICE_SETUP_ARG_LABEL,
    BLOCK_DEVICE_SETUP_ARG_CELL,
    BLOCK_RP_GROUP_LABEL,
    BLOCK_RP_PARAM_LABEL,
    BLOCK_RP_TAG_NAME_CELL,
    BLOCK_RP_ENABLE_CELL,
    BLOCK_RP_EXEC_OBJ_CELL,
    BLOCK_RP_RESULT_CELL,
    BLOCK_RP_COMMENT_CELL,
    BLOCK_RP_EXEC_PARAM_LABEL,
    BLOCK_RP_EXEC_PARAM_ARG_CELL,
    BLOCK_AFTERSETUP_GROUP_LABEL,
    BLOCK_AFTERSETUP_PARAM_CELL,
    BLOCK_AFTERTEST_GROUP_LABEL,
    BLOCK_AFTERTEST_PARAM_CELL,
    NUM_BLOCK_CALLBACK_GROUPS
};

struct BlockCallbackFuncGroup {
  BlockCallbackGroupIndex tableIndex;
  UTC_CallbackFuncs::DisplayStrFn displayStrFn;
  UTC_CallbackFuncs::ExprFn       exprFn;
  UTC_CallbackFuncs::ExprTypeFn   exprTypeFn;
  UTC_CallbackFuncs::ExprTypesFn  exprTypesFn;
  UTC_CallbackFuncs::ExprFindersFn  exprFindersFn;
  UTC_CallbackFuncs::ObjectFn     objFn;
    UTC_CallbackFuncs::ObjectTypeFn     objTypeFn;
  UTC_CallbackFuncs::SetValueFn   setValueFn;
  UTC_CallbackFuncs::BreakpointFn breakpointFn;
  UTC_CallbackFuncs::TooltipFn tooltipFn;
  UTC_CallbackFuncs::DescriptionFn descriptionFn;
  UTC_CallbackFuncs::SubObjectFn subObjFn;
  UTC_CallbackFuncs::BlockLocalFn blockLocalFn;
};

static BlockCallbackFuncGroup CallbackGroups[NUM_BLOCK_CALLBACK_GROUPS] =
{
    {
        BLOCK_CELL_LABEL,             // Label for Block Title and Block Exec Object
        &GetBlockCellLabel,           // DisplayStrFn gets the cell label
        NULL,
        NULL,
        NULL,
        NULL,
        NULL,
        NULL,
        NULL,
        NULL,
        NULL,
        NULL,
        NULL
    },
    {
        BLOCK_TITLE_CELL,            // Value cell for Block Title 
        &GetBlockTitle,              // DisplayStrFn gets the block title
        NULL,
        NULL,
        NULL,
        NULL,
        NULL,
        NULL,
        &SetBlockTitle,              // SetValueFn sets the block title
        NULL,
        NULL,
        NULL,
        NULL,
        &TitleOrExecNeedsAllBlocksMadeLocal
    },
    {
        BLOCK_EXEC_OBJ_CELL,         // Value cell for Block Exec Object
        &GetBlockExecObjectName,     // DisplayStrFn gets the object name
        NULL,
        NULL,
        NULL,
        NULL,
        &GetBlockExecObject,         // ObjectFn returns a pointer to the object
        NULL,
        &SetBlockExecObject,
        NULL,
        NULL,
        NULL,
        NULL,
        &TitleOrExecNeedsAllBlocksMadeLocal
    },
    {
        BUILTIN_ARG_LABEL,           // Label for a Built-in Arg Expression
        &GetBlockBuiltInArgName,     // DisplayStrFn gets the expression name
        NULL,
        NULL,
        NULL,
        NULL,
        NULL,
        NULL,
        NULL,
        NULL,
        NULL,
        NULL
    },
    {
        BLOCK_BUILTIN_ARG_CELL,      // Value cell for Built-in Arg Expression
        &GetBlockBuiltInArgExprStr,  // DisplayStrFn gets the expression string
        &GetBlockBuiltInArgExpr,     // ExprFn returns pointer to the Expr
        &GetBlockBuiltInArgExprType, // return expression type
        NULL,
        NULL,
        NULL,
        NULL,
        &SetBlockBuiltInArgExpr,     // SetValueFn changes the Expr
        NULL,
        NULL,
        NULL,
        NULL
    },
    {
        BLOCK_GROUP_LABEL,            // Label for start of parameter row 
        &GetBlockParamGroupLabel,     // DisplayStrFn gets the expression name
        NULL,
        NULL,
        NULL,
        NULL,
        NULL,
        NULL,
        NULL,
        NULL,
        NULL,
        NULL
    },
    {
        BLOCK_EXEC_OBJ_ARG_LABEL,    // Label for Exec Object Argument 
        &GetBlockExecObjArgName,     // DisplayStrFn gets the expression name
        NULL,
        NULL,
        NULL,
        NULL,
        NULL,
        NULL,
        NULL,
        NULL,
        &GetTooltipStr,
        &GetDescriptionStr,
        NULL
    },
    {
        BLOCK_EXEC_OBJ_ARG_CELL,    // Value for Exec Object Argument 
        &GetBlockExecObjArgExprStr, // DisplayStrFn gets the expression string
        &GetBlockExecObjArgExpr,    // ExprFn returns pointer to the Expr
        &GetBlockExecObjArgExprType,// return expression type
        &GetBlockExecObjArgExprTypes,// return expression types array
        &GetBlockExecObjArgExprFinders, // return expression finders
        NULL,
        NULL,
        &SetBlockExecObjArgExpr,    // SetValueFn changes the Expr
        NULL,
        NULL, 
        NULL,
        NULL
    },
    {
        BLOCK_EXEC_OBJ_ARRAY_OF_CELL,   // Value for Exec Object Array-ofArgument 
        &GetBlockExecObjArrayOfExprStr, // DisplayStrFn gets the expression string
        &GetBlockExecObjArrayOfExpr,    // ExprFn returns pointer to the Expr
        &GetBlockExecObjArrayOfExprType,// return expression type
        &GetBlockExecObjArrayOfExprTypes,// return expression types array
        &GetBlockExecObjArgExprFinders, // return expression finders
        NULL,
        NULL,
        &SetBlockExecObjArrayOfExpr,    // SetValueFn changes the Expr
        NULL,
        NULL,
        NULL,
        NULL,
        &ArrayOfNeedsMadeLocal
    },
    {
        BLOCK_BREAKPOINT_CELL,      // Value for the block breakpoint
        NULL,
        NULL,
        NULL,
        NULL,
        NULL,
        NULL,
        NULL,
        NULL,
        &GetBreakpointState,           // Get the BreakpointSet State
        NULL,
        NULL,
        NULL
    },
    {
        BLOCK_ARRAYOF_TAG_LABEL,
        &GetArrayOfGroupTagLabel,
        NULL,
        NULL,
        NULL,
        NULL,
        NULL,
        NULL,
        NULL,
        NULL,
        NULL,
        NULL
    },
    {
        BLOCK_ARRAYOF_TAGNAME_CELL,     // Tagname cell
        &GetArrayOfGroupTagName,     // Display tagname
        NULL,
        NULL,
        NULL,
        NULL,
        NULL,
            NULL,
        &SetArrayOfGroupTagName,
        NULL,
        NULL,
        NULL,
        NULL,
        &TagNameNeedsArrayOfMadeLocal
    },
    {
        BLOCK_DEVICE_SETUP_GROUP_LABEL,
        [](const UTC_CallbackArgs &args) -> const char*
        {
            UUT_Block *block = (UUT_Block*) args.GetObject();
            if (args.GetIndex2() == 0)
                return "Setup";
            else
                return "Exit";
        },
        NULL,
        NULL,
        NULL,
        NULL,
        NULL,
        NULL,
        NULL,
        NULL,
        NULL,
        NULL,
        NULL
    },
    {
        BLOCK_DEVICE_SETUP_ARG_LABEL,
        &GetDeviceSetupArgLabel,
        NULL,
        NULL,
        NULL,
        NULL,
        NULL,
        NULL,
        NULL,
        NULL,
        &GetDeviceSetupLabelToolTip,
        &GetDeviceSetupLabelDescription,
        NULL
    },
    {
        BLOCK_DEVICE_SETUP_ARG_CELL,
        &GetBlockDeviceSetupExprStr,
        &GetBlockDeviceSetupExpr,
        &GetBlockDeviceSetupExprType,
        NULL,
        &GetBlockDeviceSetupArgExprFinders,
        NULL,
        NULL,
        &SetBlockDeviceSetupExpr,
        NULL,
        &GetDeviceSetupArgDescription,
        NULL,
        &GetDeviceSetupLayeredIndex,
        &GetIsDeviceSetupCellInherited
    },
    {
        BLOCK_RP_GROUP_LABEL,
        [](const UTC_CallbackArgs &args) -> const char*
        {
            return "Results";
        },
        NULL,
        NULL,
        NULL,
        NULL,
        NULL,
        NULL,
        NULL,
        NULL,
        NULL,
        NULL,
        NULL,
        NULL
    },
    {
        BLOCK_RP_PARAM_LABEL,
        &GetResultsProcessingHeaderLabel,
        NULL,
        NULL,
        NULL,
        NULL,
        NULL,
        NULL,
        NULL,
        NULL,
        &GetResultsProcessingHeaderLabelToolTip,
        &GetResultsProcessingHeaderLabelToolDescription,
        NULL,
        NULL
    },
    {
        BLOCK_RP_TAG_NAME_CELL,
        &GetResultsProcessingTagName,
        NULL,
        NULL,
        NULL,
        NULL,
        NULL,
        NULL,
        &SetResultsProcessingTagName,
        NULL,
        NULL,
        NULL,
        NULL,
        NULL
    },
    {
        BLOCK_RP_ENABLE_CELL,
        &GetResultsProcessingEnableStr,
        &GetResultsProcessingEnableExpr,
        &GetResultsProcessingEnableExprType,
        NULL,
        NULL,
        NULL,
        NULL,
        &SetResultsProcessingEnableExpr,
        NULL,
        NULL,
        NULL,
        NULL
    },
    {
        BLOCK_RP_EXEC_OBJ_CELL,
        &GetResultsProcessingExecObjectName,
        NULL,
        NULL,
        NULL,
        NULL,
        &GetResultsProcessingExecObject,
        &GetResultsProcessingExecObjectType,
        &SetResultsProcessingExecExpr,
        NULL,
        NULL,
        NULL,
        NULL,
        &GetResultsProcessingExecIsInherited
    },
    {
        BLOCK_RP_RESULT_CELL,
        &GetResultsProcessingResultStr,
        &GetResultsProcessingResult,
        &GetResultsProcessingResultExprType,
        NULL,
        NULL,
        NULL,
        NULL,
        &SetResultsProcessingResult,
        NULL,
        NULL,
        NULL,
        NULL,
        NULL
    },
    {
        BLOCK_RP_COMMENT_CELL,
        &GetResultsProcessingComment,
        NULL,
        NULL,
        NULL,
        NULL,
        NULL,
        NULL,
        &SetResultsProcessingComment,
        NULL,
        NULL,
        NULL,
        NULL,
        NULL
    },
    {
        BLOCK_RP_EXEC_PARAM_LABEL,
        &GetResultsProcessingExecParamLabel,
        NULL,
        NULL,
        NULL,
        NULL,
        NULL,
        NULL,
        NULL,
        NULL,
        &GetResultsProcessingExecParamLabelToolTip,
        &GetResultsProcessingExecParamLabelDescription,
        NULL,
        NULL
    },
    {
        BLOCK_RP_EXEC_PARAM_ARG_CELL,
        &GetResultsProcessingExecParamStr,
        &GetResultsProcessingExecParamExpr,
        &GetResultsProcessingExecParamExprType,
        NULL,
        NULL,
        NULL,
        NULL,
        &SetResultsProcessingExecParamExpr,
        NULL,
        NULL,
        NULL,
        NULL,
        &IsResultsProcessingParamLocal
    },
    {
        BLOCK_AFTERSETUP_GROUP_LABEL,
        [](const UTC_CallbackArgs &args) -> const char*
        {
            return "AfterSetup";
        },
        NULL,
        NULL,
        NULL,
        NULL,
        NULL,
        NULL,
        NULL,
        NULL,
        NULL,
        NULL,
        NULL
    },
    {
        BLOCK_AFTERSETUP_PARAM_CELL,
        NULL,
        NULL,
        NULL,
        NULL,
        NULL,
        NULL,
        NULL,
        NULL,
        [](const UTC_CallbackArgs &args) -> const char*
        {
            return "AfterSetup";
        },
        NULL,
        NULL,
        NULL
    },
    {
        BLOCK_AFTERTEST_GROUP_LABEL,
        [](const UTC_CallbackArgs &args) -> const char*
        {
            return "AfterTest";
        },
        NULL,
        NULL,
        NULL,
        NULL,
        NULL,
        NULL,
        NULL,
        NULL,
        NULL,
        NULL,
        NULL
    },
    {
        BLOCK_AFTERTEST_PARAM_CELL,
        NULL,
        NULL,
        NULL,
        NULL,
        NULL,
        NULL,
        NULL,
        NULL,
        [](const UTC_CallbackArgs &args) -> const char*
        {
            return "AfterTest";
        },
        NULL,
        NULL,
        NULL
    }
};

static void InitializeBlockCallbackFunctions()
{
  static bool initialized = false;
  if (initialized) return;

  for (int i = 0; i < NUM_BLOCK_CALLBACK_GROUPS; i++)
    {
    new UTC_CallbackFuncs(UUT_BLOCK_CLASS_NAME,
                          CallbackGroups[i].displayStrFn,
                          CallbackGroups[i].exprFn,
                          CallbackGroups[i].exprTypeFn,
                          CallbackGroups[i].exprTypesFn,
                          CallbackGroups[i].exprFindersFn,
                          CallbackGroups[i].objFn,
            CallbackGroups[i].objTypeFn,
                          CallbackGroups[i].setValueFn,
                          CallbackGroups[i].breakpointFn,
			  CallbackGroups[i].tooltipFn,
			  CallbackGroups[i].descriptionFn,
            CallbackGroups[i].subObjFn,
                          CallbackGroups[i].blockLocalFn
                          );
    }
                          
  
  initialized = true;
}


////////////////////////////////////////////////////////////////////////////////
//
//  Statically initialized data that is used to construct the entries in the 
//  UTL_ToolCellMatrix that are always there.
//
////////////////////////////////////////////////////////////////////////////////

// SetCellValue calls param check when input arguments are changed and we don't want
// it to do that for the built-in values, so I added an attribute for that.


namespace {

    UTL_ToolCellInfo::CellAttributes BUILT_IN_INPUT_VALUE = 
    (UTL_ToolCellInfo::CellAttributes)(UTL_ToolCellInfo::INPUT_VALUE | 
                                    UTL_ToolCellInfo::IS_BUILT_IN_VALUE);
    UTL_ToolCellInfo::CellAttributes GROUP_CELL_COLLAPSE = (UTL_ToolCellInfo::CellAttributes) (UTL_ToolCellInfo::PARAM_GROUP_LABEL | UTL_ToolCellInfo::COLLAPSIBLE);

    UTL_StaticCellInfo blockHeaderRow[] = 
    { // This is the first row of labels
        // Note: the DisplayStrFn is the only callback needed for the label cells
        {
            TITLE_CELL,                // Block Title
            -1,
            UTL_ToolCellInfo::LABEL,   // Type: Label Cell
            UTL_ToolCellInfo::NO_ATTRIBUTES,
            UUT_BLOCK_CLASS_NAME,
            BLOCK_CELL_LABEL
        },
        {
            (int)UUTB_BuiltInArgInfo::ENABLE, // Enable Expression
            -1,
            UTL_ToolCellInfo::LABEL,          // Type: Label Cell
            BUILT_IN_INPUT_VALUE,
            UUT_BLOCK_CLASS_NAME,
            BUILTIN_ARG_LABEL
        },
        {
            EXEC_CELL,                 // Block Exec Object
            -1,
            UTL_ToolCellInfo::LABEL,   // Type: Label Cell
            BUILT_IN_INPUT_VALUE,
            UUT_BLOCK_CLASS_NAME,
            BLOCK_CELL_LABEL
        },
        {
            (int)UUTB_BuiltInArgInfo::VALUE,  // Value Expression
            -1,
            UTL_ToolCellInfo::LABEL,          // Type: Label Cell
            UTL_ToolCellInfo::OUTPUT_VALUE,
            UUT_BLOCK_CLASS_NAME,
            BUILTIN_ARG_LABEL
        },
        {
            (int)UUTB_BuiltInArgInfo::RESULT, // Result Expression
            -1,
            UTL_ToolCellInfo::LABEL,          // Type: Label Cell
            UTL_ToolCellInfo::OUTPUT_VALUE,
            UUT_BLOCK_CLASS_NAME,
            BUILTIN_ARG_LABEL
        },
        {
            (int)UUTB_BuiltInArgInfo::CONTINUE_ON_FAIL, // ContinueOnFail Expression
            -1,
            UTL_ToolCellInfo::LABEL,          // Type: Label Cell
            BUILT_IN_INPUT_VALUE,
            UUT_BLOCK_CLASS_NAME,
            BUILTIN_ARG_LABEL
        },
        {
            BREAKPOINT_CELL,                 // Breakpoint Cell
            -1,
            UTL_ToolCellInfo::LABEL,   // Type: Label Cell
            UTL_ToolCellInfo::NO_ATTRIBUTES,
            UUT_BLOCK_CLASS_NAME,
            BLOCK_CELL_LABEL
        }
    };

    UTL_StaticCellInfo blockHeaderDataRow[] = 
    {
        {
            TITLE_CELL,                       // Block Title
            -1,
            UTL_ToolCellInfo::STRING,         // Type: String Cell
            UTL_ToolCellInfo::NO_ATTRIBUTES,
            UUT_BLOCK_CLASS_NAME,
            BLOCK_TITLE_CELL
        },
        {
            (int)UUTB_BuiltInArgInfo::ENABLE, // Enable Expression
            -1,
            UTL_ToolCellInfo::EXPR,           // Type: Expression Cell
            BUILT_IN_INPUT_VALUE,
            UUT_BLOCK_CLASS_NAME,
            BLOCK_BUILTIN_ARG_CELL
        },
        {
            EXEC_CELL,                        // Block Exec Object
            -1,
            UTL_ToolCellInfo::OBJECT,         // Type: Object Cell
            BUILT_IN_INPUT_VALUE,
            UUT_BLOCK_CLASS_NAME,
            BLOCK_EXEC_OBJ_CELL
        },
        {
            (int)UUTB_BuiltInArgInfo::VALUE,  // Value Expression
            -1,
            UTL_ToolCellInfo::EXPR,           // Type: Expression Cell
            UTL_ToolCellInfo::OUTPUT_VALUE,
            UUT_BLOCK_CLASS_NAME,
            BLOCK_BUILTIN_ARG_CELL
        },
        {
            (int)UUTB_BuiltInArgInfo::RESULT, // Result Expression
            -1,
            UTL_ToolCellInfo::EXPR,           // Type: Expression Cell
            UTL_ToolCellInfo::OUTPUT_VALUE,
            UUT_BLOCK_CLASS_NAME,
            BLOCK_BUILTIN_ARG_CELL
        },
        {
            (int)UUTB_BuiltInArgInfo::CONTINUE_ON_FAIL, // ContinueOnFail Expression
            -1,
            UTL_ToolCellInfo::EXPR,           // Type: Expression Cell
            BUILT_IN_INPUT_VALUE,
            UUT_BLOCK_CLASS_NAME,
            BLOCK_BUILTIN_ARG_CELL
        },
        {
            BREAKPOINT_CELL,                  // Breakpoints
            -1,
            UTL_ToolCellInfo::BREAKPOINT,     // Type: Breakpoint Cell
            UTL_ToolCellInfo::NO_ATTRIBUTES,
            UUT_BLOCK_CLASS_NAME,
            BLOCK_BREAKPOINT_CELL
        }
    };

    UTL_StaticCellRow staticCellInfoMatrix[] =
    {
        { blockHeaderRow, sizeof(blockHeaderRow)/sizeof(UTL_StaticCellInfo) },
        { blockHeaderDataRow, sizeof(blockHeaderDataRow)/sizeof(UTL_StaticCellInfo) },
        { UTL_StaticCellInfo::NullRow, UTL_StaticCellInfo::NumNullRows }
    };
}



//////////////////////////////////////////////////////////////////////////////
// 
// static cell rows to use when inherited
//

static UTL_ToolCellInfo::CellAttributes BUILT_IN_INPUT_VALUE_INHERITED = 
(UTL_ToolCellInfo::CellAttributes)(UTL_ToolCellInfo::INPUT_VALUE | 
                                   UTL_ToolCellInfo::IS_BUILT_IN_VALUE |
                                   UTL_ToolCellInfo::IS_INHERITED);

static UTL_ToolCellInfo::CellAttributes BUILT_IN_OUTPUT_VALUE_INHERITED = 
(UTL_ToolCellInfo::CellAttributes)(UTL_ToolCellInfo::OUTPUT_VALUE | 
                                   UTL_ToolCellInfo::IS_INHERITED);

// we don't need a special Row1, we only need the values row
static UTL_StaticCellInfo InheritedCellInfoRow2[] = 
{ // These are the data cells corresponding to blockHeaderRow labels
  {
    TITLE_CELL,                       // Block Title
    -1,
    UTL_ToolCellInfo::STRING,         // Type: String Cell
    UTL_ToolCellInfo::IS_INHERITED,
    UUT_BLOCK_CLASS_NAME,
    BLOCK_TITLE_CELL
  },
  {
    (int)UUTB_BuiltInArgInfo::ENABLE, // Enable Expression
    -1,
    UTL_ToolCellInfo::EXPR,           // Type: Expression Cell
    BUILT_IN_INPUT_VALUE_INHERITED,
    UUT_BLOCK_CLASS_NAME,
    BLOCK_BUILTIN_ARG_CELL
  },
  {
    EXEC_CELL,                        // Block Exec Object
    -1,
    UTL_ToolCellInfo::OBJECT,         // Type: Object Cell
    BUILT_IN_INPUT_VALUE_INHERITED,
    UUT_BLOCK_CLASS_NAME,
    BLOCK_EXEC_OBJ_CELL
  },
  {
    (int)UUTB_BuiltInArgInfo::VALUE,  // Value Expression
    -1,
    UTL_ToolCellInfo::EXPR,           // Type: Expression Cell
    BUILT_IN_OUTPUT_VALUE_INHERITED,
    UUT_BLOCK_CLASS_NAME,
    BLOCK_BUILTIN_ARG_CELL
  },
  {
    (int)UUTB_BuiltInArgInfo::RESULT, // Result Expression
    -1,
    UTL_ToolCellInfo::EXPR,           // Type: Expression Cell
    BUILT_IN_OUTPUT_VALUE_INHERITED,
    UUT_BLOCK_CLASS_NAME,
    BLOCK_BUILTIN_ARG_CELL
  },
  {
    (int)UUTB_BuiltInArgInfo::CONTINUE_ON_FAIL, // ContinueOnFail Expression
    -1,
    UTL_ToolCellInfo::EXPR,           // Type: Expression Cell
    BUILT_IN_INPUT_VALUE_INHERITED,
    UUT_BLOCK_CLASS_NAME,
    BLOCK_BUILTIN_ARG_CELL
  },
  {
    BREAKPOINT_CELL,                  // Breakpoints
    -1,
    UTL_ToolCellInfo::BREAKPOINT,     // Type: Breakpoint Cell
    UTL_ToolCellInfo::NO_ATTRIBUTES,
    UUT_BLOCK_CLASS_NAME,
    BLOCK_BREAKPOINT_CELL
  }
};

// I only need the value row in this one
static UTL_StaticCellRow InheritedStaticCellInfoMatrix[] =
{
    { InheritedCellInfoRow2, sizeof(blockHeaderRow)/sizeof(UTL_StaticCellInfo) },
    { UTL_StaticCellInfo::NullRow, UTL_StaticCellInfo::NumNullRows}
};



////////////////////////////////////////////////////////////////////////////////
//
//  UUT_Block TestTool API
//
////////////////////////////////////////////////////////////////////////////////

void UUT_Block::Open() 
{ 
  if (!isOpen)
    parent->DoInterToolNotify(UTL_UTest::STRUCTURE_CHANGED);

  isOpen = true; 
}


void UUT_Block::Close() 
{ 
  if (isOpen)
    parent->DoInterToolNotify(UTL_UTest::STRUCTURE_CHANGED);

  isOpen = false; 
}


bool UUT_Block::IsOpen() const 
{ 
  return isOpen; 
}


void UUT_Block::TurnWrappingOn() 
{ 
  if (!wrapArgs)
    parent->DoInterToolNotify(UTL_UTest::STRUCTURE_CHANGED);

  wrapArgs = true; 
}


void UUT_Block::TurnWrappingOff() 
{ 
  if (wrapArgs)
    parent->DoInterToolNotify(UTL_UTest::STRUCTURE_CHANGED);
  wrapArgs = false; 
}

bool UUT_Block::IsSectionDeviceSetup(UUT_Block::Section section)
{
    return (section == Section::Setup || section == Section::ExitSetup);
}

bool UUT_Block::FindAndExpandEnabledDeviceSetupBreakpoint(ActiveBreakPointHelper* breakpointHelper)
{
    bool rval = false;
    bool isSetup = (breakpointHelper->section == Section::Setup ? true : false);
    UNO_DeviceSetup* theDeviceSetup = (isSetup ? GetDeviceSetup() : GetExit());

    std::string breakpointFullTagName = theDeviceSetup->GetLastBlockRow(breakpointHelper->index);
    if (breakpointFullTagName.empty())
        return rval;

    auto flattenedRows = theDeviceSetup->flattenDeviceSetup("", true);
    for (int ii = 0; ii < flattenedRows.size(); ++ii)
    {
        std::string rowFullTag = flattenedRows[ii];
        // If current row tag does not exist in known full tag breakpoints
        if (breakpointFullTagName != rowFullTag)
            continue;

        // second check to see if the breakpoint is enabled
        if (!breakpointHelper->isStopped && (GetBreakpointEnableState(breakpointHelper->section, breakpointHelper->index) != BreakpointState::Off))
            continue;

        std::vector<std::string> rowSplitTagNames {};
        boost::split(rowSplitTagNames, rowFullTag, boost::is_any_of("."));
        // if the split contains only one element, then we know we are the topmost anonymous device setup level
        if (rowSplitTagNames.size() == 1)
            continue;

        std::string incrementalExpansionTagString;
        for (int ii = 0; ii < rowSplitTagNames.size() - 1; ++ii)
        {
            if (ii == 0)
                incrementalExpansionTagString = rowSplitTagNames[ii];
            else
                incrementalExpansionTagString += "." + rowSplitTagNames[ii];
            
            if (isSetup)
            {
                if (!FindIsDeviceSetupExpanded(incrementalExpansionTagString))
                {
                    int next = GetDeviceSetupCollapseSize();
                    deviceSetupCollapseHandler[next] = new (BASE_SHARED_SHMINFO) ExpandInfoShared(incrementalExpansionTagString);
                    rval = true; // recreate cell matrix
                }
            }
            else
            {
                if (!FindIsDeviceExitExpanded(incrementalExpansionTagString))
                {
                    int next = GetDeviceExitCollapseSize();
                    deviceExitCollapseHandler[next] = new (BASE_SHARED_SHMINFO) ExpandInfoShared(incrementalExpansionTagString);
                    rval = true; // recreate cell matrix
                }
            }
        }
    }
    return rval;
}

bool UUT_Block::FindAndExpandEnabledSureTestBreakpoints(ActiveBreakPointHelper* breakpointHelper)
{
    bool rval = false; // intertool notification
    if (IsSectionDeviceSetup(breakpointHelper->section))
        rval = FindAndExpandEnabledDeviceSetupBreakpoint(breakpointHelper);

    if (rval)
        ReCreateCellMatrix(false);
    return rval;
}

bool UUT_Block::IsDeviceSetupExpanded(int row, int col)
{
    const UTL_ToolCellInfo *cellInfo = cellInfoMatrix.GetCellInfo(row, col);
    if (!cellInfo)
        return false;

    int whichDeviceSetup = EXTRACT_DUT_INDEX(cellInfo);
    int rowIndex = EXTRACT_DUT_ROW(cellInfo);
    auto vInfo = GetVisualInfo(*this, whichDeviceSetup, rowIndex);
    if (!vInfo)
        return false;

    std::string fullTag = vInfo->fullTag.GetStringSafe();
    
    if (whichDeviceSetup == 0)
        return FindIsDeviceSetupExpanded(fullTag);

    return FindIsDeviceExitExpanded(fullTag);
}

void UUT_Block::OpenDeviceSetup(int row, int col)
{
    const UTL_ToolCellInfo *cellInfo = cellInfoMatrix.GetCellInfo(row, col);
    if (!cellInfo)
        return;

    int whichDeviceSetup = EXTRACT_DUT_INDEX(cellInfo);
    int rowIndex = EXTRACT_DUT_ROW(cellInfo);
    auto vInfo = GetVisualInfo(*this, whichDeviceSetup, rowIndex);
    if (!vInfo)
        return;
    
    if (whichDeviceSetup == 0)
    {
        int next = GetDeviceSetupCollapseSize();
        deviceSetupCollapseHandler[next] = new (BASE_SHARED_SHMINFO) ExpandInfoShared(vInfo->fullTag.GetStringSafe());
    }
    else
    {
        int next = GetDeviceExitCollapseSize();
        deviceExitCollapseHandler[next] = new (BASE_SHARED_SHMINFO) ExpandInfoShared(vInfo->fullTag.GetStringSafe());
    }

    ReCreateCellMatrix(false);
    parent->DoInterToolNotify(UTL_UTest::STRUCTURE_CHANGED);
}

void UUT_Block::CloseDeviceSetup(int row, int col)
{
    const UTL_ToolCellInfo *cellInfo = cellInfoMatrix.GetCellInfo(row, col);
    if (!cellInfo)
        return;

    int whichDeviceSetup = EXTRACT_DUT_INDEX(cellInfo);
    int rowIndex = EXTRACT_DUT_ROW(cellInfo);
    auto vInfo = GetVisualInfo(*this, whichDeviceSetup, rowIndex);
    if (!vInfo)
        return;

    if (whichDeviceSetup == 0)
        RemoveDeviceSetupExpanded(vInfo->fullTag.GetStringSafe());
    else
        RemoveDeviceExitExpanded(vInfo->fullTag.GetStringSafe());

    ReCreateCellMatrix(false);
    parent->DoInterToolNotify(UTL_UTest::STRUCTURE_CHANGED);
}

void UUT_Block::ToggleSureTestBreakpoint(int row, int col, bool failMode)
{
    const UTL_ToolCellInfo *cellInfo = cellInfoMatrix.GetCellInfo(row, col);
    if (!cellInfo)
        return;

    UUT_Block::Section sectionEnum;
    {
        int section = GetCurrentSection(cellInfo);
        if (section == -1)
            return;
        sectionEnum = static_cast<UUT_Block::Section>(section);

        // Don't allow Fail Only toggle for AfterSetup, since it is not eligible.  Just force it as a regular toggle
        // DeviceSetup resolver API handles all those errors
        if (sectionEnum == UUT_Block::Section::AfterSetup)
            failMode = false;
    }

    int breakpointIndex = GetCurrentSectionIndex(cellInfo, sectionEnum);

    if (IsSectionDeviceSetup(sectionEnum))
    {
        int whichDeviceSetup = EXTRACT_DUT_INDEX(cellInfo);
        int rowIndex = EXTRACT_DUT_ROW(cellInfo);
        auto vInfo = GetVisualInfo(*this, whichDeviceSetup, breakpointIndex);
        if (!vInfo)
            return;

        // Update and find the currently GUI breakpoint in the flattened DeviceSetup rows
        // since utlrt references the flattened version
        breakpointIndex = vInfo->blockIndex;
    }

    // No index found, just return
    if (breakpointIndex == -1)
        return;

    BreakpointState bpState = GetBreakpointEnableState(sectionEnum, breakpointIndex);
    BreakpointState newBpState = BreakpointState::Off;
    switch (bpState) {
        case BreakpointState::Off:      newBpState = failMode ? BreakpointState::FailOnly : BreakpointState::On; break;
        case BreakpointState::On:       newBpState = failMode ? BreakpointState::FailOnly : BreakpointState::Off; break;
        case BreakpointState::FailOnly: newBpState = failMode ? BreakpointState::Off : BreakpointState::On; break;
    }
    SetBreakpointEnable(sectionEnum, breakpointIndex, newBpState);

    // Device Setup sections are a special case where the breakpoints have to be re-added
    ReCreateCellMatrix(false);
    parent->DoInterToolNotify(UTL_UTest::VALUE_CHANGED);
}

int UUT_Block::GetDeviceSetupBreakPointBlockIndex(int row, int col)
{
    const UTL_ToolCellInfo *cellInfo = cellInfoMatrix.GetCellInfo(row, col);
    if (!cellInfo)
        return -1;

    UUT_Block::Section sectionEnum;
    {
        int section = GetCurrentSection(cellInfo);
        if (section == -1)
            return -1;
        sectionEnum = static_cast<UUT_Block::Section>(section);
    }

    if (!IsSectionDeviceSetup(sectionEnum))
        return -1;

    bool isSetup = (sectionEnum == UUT_Block::Section::Setup);
    auto sectionDSetup = (isSetup ? GetDeviceSetup() : GetExit());
    int whichDeviceSetup = (isSetup ? 0 : 1);
    int sectionIndex = GetCurrentSectionIndex(cellInfo, sectionEnum);

    auto vInfo = GetVisualInfo(*this, whichDeviceSetup, sectionIndex);
    if (!vInfo)
        return -1;

    return vInfo->blockIndex;
}

bool UUT_Block::IsSureTestBreakpointEnabled(int row, int col)
{
    const UTL_ToolCellInfo *cellInfo = cellInfoMatrix.GetCellInfo(row, col);
    if (!cellInfo)
        return false;

    UUT_Block::Section sectionEnum;
    {
        int section = GetCurrentSection(cellInfo);
        if (section == -1)
            return false;
        sectionEnum = static_cast<UUT_Block::Section>(section);
    }

    int breakpointIndex = GetCurrentSectionIndex(cellInfo, sectionEnum);

    if (IsSectionDeviceSetup(sectionEnum))
    {
        int whichDeviceSetup = EXTRACT_DUT_INDEX(cellInfo);
        int rowIndex = EXTRACT_DUT_ROW(cellInfo);
        auto vInfo = GetVisualInfo(*this, whichDeviceSetup, breakpointIndex);
        if (!vInfo)
            return false;

        // Update and find the currently GUI breakpoint in the flattened DeviceSetup rows
        // since utlrt references the flattened version
        breakpointIndex = vInfo->blockIndex;
    }

    if (breakpointIndex == -1)
        return false;

    return (GetBreakpointEnableState(sectionEnum, breakpointIndex) != BreakpointState::Off);
}

int UUT_Block::GetCurrentSection(int row, int col)
{
    const UTL_ToolCellInfo *cellInfo = cellInfoMatrix.GetCellInfo(row, col);
    if (!cellInfo)
        return -1;

    return GetCurrentSection(cellInfo);
}

int UUT_Block::GetCurrentSectionIndex(int row, int col)
{
    const UTL_ToolCellInfo *cellInfo = cellInfoMatrix.GetCellInfo(row, col);
    if (!cellInfo)
        return -1;

    int section = GetCurrentSection(cellInfo);
    if (section == -1)
        return -1;

    return GetCurrentSectionIndex(cellInfo, static_cast<UUT_Block::Section>(section));
}

int UUT_Block::GetCurrentSection(UTL_ToolCellInfo const* cellInfo)
{
    auto attributes = cellInfo->GetCellAttributes();
    int offsetIndex = cellInfo->GetOffsetIndex();
    if (attributes & UTL_ToolCellInfo::DEVICE_SETUP_CELL)
    {
        if (EXTRACT_DUT_INDEX(cellInfo) == 0)
            return static_cast<int>(Section::Setup);
        return static_cast<int>(Section::ExitSetup);
    }
    else if (attributes & UTL_ToolCellInfo::ARRAY_OF_ELEMENT)
        return static_cast<int>(Section::Exec);
    else if (attributes & UTL_ToolCellInfo::RESULT_PROCESSING_CELL)
        return static_cast<int>(Section::ResultsProcessing);
    else
    {
        // If here, then we may be searching for the "AfterSetup" or "AfterTest" sections
        // Use the "offsetIndex" to see if it is one of those
        if (offsetIndex == BLOCK_AFTERSETUP_PARAM_CELL)
            return static_cast<int>(Section::AfterSetup);
        else if (offsetIndex == BLOCK_AFTERTEST_PARAM_CELL)
            return static_cast<int>(Section::AfterTest);
    }

    return -1;
}

int UUT_Block::GetCurrentSectionIndex(UTL_ToolCellInfo const* cellInfo, Section section)
{
    int rval = -1;
    if (IsSectionDeviceSetup(section))
        rval = EXTRACT_DUT_ROW(cellInfo);
    else if (section == Section::ResultsProcessing)
    {
        int offset = cellInfo->GetOffsetIndex();
        // If: cell is a results processing exec object parameter, we need to parse the row index from it
        // Else: we can just grab call GetCellId2
        if (offset == BLOCK_RP_EXEC_PARAM_ARG_CELL)
            rval = EXTRACT_DUT_ROW(cellInfo);
        else
            rval = cellInfo->GetCellId2();
    }
    else if (section == Section::Exec)
        rval = cellInfo->GetCellId2();
    else if (section == Section::AfterSetup || section == Section::AfterTest)
        rval = 0; // Default value is just zero for block level breakpoints

    return rval;
}

bool UUT_Block::WrappingIsOn() const 
{ 
  return wrapArgs; 
}
bool UUT_Block::HasCellMatrix() const
{
  return (GetNumCellRows() > UUT_Block::GetStaticNumRows());
}

int UUT_Block::GetStaticNumRows()
{
    // - 1 since staticCellInfoMatrix has a null row at the end
    return (sizeof(staticCellInfoMatrix) / sizeof(UTL_StaticCellRow)) - 1;
}

int UUT_Block::GetNumCellRows() const
{
  return cellInfoMatrix.GetNumRows();
}


int UUT_Block::GetNumCellCols(int row) const
{
  return cellInfoMatrix.GetNumCols(row);
}


int UUT_Block::GetMaxNumCellCols() const
{
  return cellInfoMatrix.GetMaxNumCols();
}


UTL_ToolCellData UUT_Block::GetCellData(int row, int col)
{
  InitializeBlockCallbackFunctions();
  return UTL_ToolCellData(this, cellInfoMatrix.GetCellInfo(row, col));
}


bool UUT_Block::SetCellValue(int row, int col, const char* newValue,
                             EVO_FlowNode* flowNodeContext)
{
  bool status = false;

  // It is unlikely that any process would call SetCellValue without having first
  // called GetCellData - but just in case make sure the callbacks are initialized
  InitializeBlockCallbackFunctions();

  const UTL_ToolCellInfo* cellInfo = cellInfoMatrix.GetCellInfo(row, col);
  if (cellInfo != NULL)
  {
        UTC_CallbackFuncs::SetValueFn fn = cellInfo->GetSetValueCB();
        if (fn != NULL)
        {
            UTC_CallbackArgs args(this, cellInfo->GetCellId1(), cellInfo->GetCellId2(), newValue);
            status = (*fn)(args);

            // if we were passed in a FlowNode context, and we changed an input parameter,
            // then need to param check
            bool isInputCell = (cellInfo->HasCellAttribute(UTL_ToolCellInfo::INPUT_VALUE) && !cellInfo->HasCellAttribute(UTL_ToolCellInfo::IS_BUILT_IN_VALUE));
            /*
                NOTE: SureTest param checks should only be kicked off if the cell being modified is an ARRAY_OF_ELEMENT cell (AKA: Exec section)

                If exec object is not a SureTest
                    THEN, just do input value check
                else if exec object is a SureTest
                    THEN, do input value check and cell is an ARRAY_OF_ELEMENT
            */

            bool doCheck = (GetIsSureTest() == false ? isInputCell : (isInputCell && cellInfo->HasCellAttribute(UTL_ToolCellInfo::ARRAY_OF_ELEMENT)));

            if (status && flowNodeContext != NULL && doCheck)
                parent->DoParamCheck(flowNodeContext, this);
        }
  }

  return status;
}

bool UUT_Block::IsDeviceSetupArgCell(UTL_ToolCellInfo const* cellInfo) const
{
    auto cellAttr = cellInfo->GetCellAttributes();
    int identifier = cellInfo->GetOffsetIndex();
    if
    (
        cellAttr & UTL_ToolCellInfo::DEVICE_SETUP_CELL
        && // and
        (
            identifier == int(BlockCallbackGroupIndex::BLOCK_DEVICE_SETUP_ARG_CELL)
            || // or
            identifier == int(BlockCallbackGroupIndex::BLOCK_DEVICE_SETUP_ARG_LABEL)
        )
    )
        return true;
    return false;
}

bool UUT_Block::IsNamedSureTestBreakpoint(UTL_ToolCellInfo const* cellInfo) const
{
    int offsetIndex = cellInfo->GetOffsetIndex();
    if (offsetIndex == BLOCK_AFTERSETUP_GROUP_LABEL || offsetIndex == BLOCK_AFTERTEST_GROUP_LABEL || offsetIndex == BLOCK_AFTERSETUP_PARAM_CELL || offsetIndex == BLOCK_AFTERTEST_PARAM_CELL)
        return true;
    return false;
}

bool UUT_Block::IsResultsProcessingArgCell(UTL_ToolCellInfo const* cellInfo) const
{
    auto cellAttr = cellInfo->GetCellAttributes();
    int identifier = cellInfo->GetOffsetIndex();
    if
    (
        cellAttr & UTL_ToolCellInfo::RESULT_PROCESSING_CELL
        && // and
        (
            identifier == -1
            || // or
            identifier == int(BlockCallbackGroupIndex::BLOCK_RP_PARAM_LABEL)
            || // or
            identifier == int(BlockCallbackGroupIndex::BLOCK_RP_EXEC_OBJ_CELL)
            || // or
            identifier == int(BlockCallbackGroupIndex::BLOCK_RP_TAG_NAME_CELL)
            || // or
            identifier == int(BlockCallbackGroupIndex::BLOCK_RP_COMMENT_CELL)
            || // or
            identifier == int(BlockCallbackGroupIndex::BLOCK_RP_ENABLE_CELL)
            || // or
            identifier == int(BlockCallbackGroupIndex::BLOCK_RP_RESULT_CELL)
            || // or
            identifier == int(BlockCallbackGroupIndex::BLOCK_RP_EXEC_PARAM_LABEL)
            || // or
            identifier == int(BlockCallbackGroupIndex::BLOCK_RP_EXEC_PARAM_ARG_CELL)
        )
    )
        return true;
    return false;
}


int UUT_Block::GetParamGroupIndex(int row, int col) const
{
    int gIndex = -1;
    const UTL_ToolCellInfo *cellInfo = cellInfoMatrix.GetCellInfo(row, col);
    if (cellInfo != NULL)
    {
        int groupId = cellInfo->GetCellId1();
        bool isSureTest = GetIsSureTest();
        if (cellInfo->HasCellAttribute(UTL_ToolCellInfo::PARAM_GROUP_LABEL))
            gIndex = groupId;
        else if (isSureTest && IsDeviceSetupArgCell(cellInfo))
        {
            // With the help of GetOffsetIndex(), we know the current cell is for DeviceSetup display
            groupId = EXTRACT_DUT_GROUP(cellInfo);

            if (deviceSetupGroupIds[groupId] == TRUE)
                gIndex = groupId;
        }
        else if (isSureTest && IsResultsProcessingArgCell(cellInfo))
            gIndex = groupId;
        else if (isSureTest && IsNamedSureTestBreakpoint(cellInfo))
            gIndex = groupId;
        else if (!execObject.IsNull() && cellInfo->HasCellAttribute(UTL_ToolCellInfo::IS_PARAM_GROUP_CELL))
        {
            int pIndex = groupId;
            UTL_BaseMid *mid = execObject->GetMid();
            if (mid != NULL)
            {
                int groupIndex = -1;
                int indexInGroup = -1;
                bool status = mid->ParamIndexToGroup(pIndex, groupIndex, indexInGroup);
                if (status)
                    gIndex = groupIndex;
            }
        }
    }

  return gIndex;
}



int UUT_Block::GetNumRowsInColForGroup(int row, int col) const
{
    int numRows = -1;

    const UTL_ToolCellInfo *cellInfo = cellInfoMatrix.GetCellInfo(row, col);

    // the row has to be at or after UUT_Block::GetStaticNumRows() -- the rows before that are the 
    // built-ins and this function is not relevant for them
    if (row >= UUT_Block::GetStaticNumRows() && cellInfo != nullptr)
    {
        int whichRow = row;

        // The functions I have that find the arg index assume that they are being
        // called only for data cells and this will need to be able to be called for
        // the label row too. So first see if it is a label and if it is then
        // add one so that GetArgIndex will work.
        if (cellInfo->GetCellType() == UTL_ToolCellInfo::LABEL)
            whichRow = row + 1;

        int groupId = cellInfo->GetCellId1();
        bool isSureTest = GetIsSureTest();
        if (isSureTest && IsDeviceSetupArgCell(cellInfo))
        {
            numRows = UUT_Block::DEVICE_SETUP_PADDING_ROWS;
            // With the help of GetOffsetIndex(), we know the current cell is for DeviceSetup display
            int whichDeviceSetup = EXTRACT_DUT_INDEX(cellInfo);
            int dutFlattenedSize = 0;
            if (whichDeviceSetup == 0)
                dutFlattenedSize = GetSetupVisualInfoSize();
            else
                dutFlattenedSize = GetExitVisualInfoSize();

            numRows += dutFlattenedSize;
        }
        else if (isSureTest && IsResultsProcessingArgCell(cellInfo))
        {
            numRows = 0;
            int numRPRows = GetNumResultsProcessing();
            for (int ii = 0; ii < numRPRows; ++ii)
            {
                auto const resultProcessing = GetResultsProcessing(ii);
                if (!resultProcessing)
                    continue;

                // If exec object has params, add height of 4
                // else exec object has no params, add height of 2
                numRows += (resultProcessing->GetNumParams() > 0 ? 4 : 2);
            }
            numRows += 2; // + 2 for the empty exec object row
        }
        else if (isSureTest && IsNamedSureTestBreakpoint(cellInfo))
            numRows = 1;
        else
        {
            int argIndex = GetArgIndex(whichRow, col);
            if (argIndex >= 0)
            {
                if (ArgIsArray(argIndex))
                {
                    numRows = GetArgArrayLen(argIndex);
                    UTL_BaseMid* midPtr = GetExecObject();
                    numRows += ((midPtr && midPtr->ParamHasExtraRow(argIndex)) ? 1 : 0); // make sure there is always an extra empty row
                }
                else
                    numRows = 1;
                numRows = numRows + 1; // add 1 for the label
            }
        }
    }

  return numRows;
}



//-----------------------------------------------------------------------------------
// These functions do not interact with the cell callbacks, but since they are
// intended for GUI support, it is more consistent to put them in this file.

bool UUT_Block::EditArrayOf(ArrayOfAction editAction, int row, int col, EVO_FlowNode *flowNodeContext,
                             int argIndex1, int labelRow, bool forInheritancePropagation)
{
    if (forInheritancePropagation && IsArrayOfArgLocal(row, col))
        return true;

    // make sure being asked to either insert or delete
    // so that in checks below I know if it is not one of them it must be the other
    if (editAction != INSERT_ROW && editAction != DELETE_ROW)
        return false;

    // make sure we have an execObject and it has a mid -- I don't see how it is
    // possible to not have it or else there are no ArrayOfs to edit, but check it anyway
    if (execObject.IsNull() || execObject->GetMid() == NULL)
            return false;


    bool status = false;
    if (argIndex1 == -1)
        argIndex1 = GetArgIndex(row, col);

    if (argIndex1 >= 0)
    {
        // gather everything we need to be able to insert/delete the row for all the
        // arrays in the group
        int groupIndex   = -1;
        int indexInGroup = -1;
        int beginIndex   = -1;
        int endIndex     = -1;
        int labRow       = labelRow;
        if (labRow == -1)
            labRow = FindCellLabelRow(row, col);

        // get all the group boundaries and the length
        bool found = FindArrayOfGroupBoundaries(argIndex1, groupIndex, indexInGroup,
                                                beginIndex, endIndex);

        int arrLen = GetArgArrayLen(argIndex1);

        // make sure we found everything and that row is either within the array
        // boundaries or for insert is at most a new entry at the end
        // Always have one extra row for editing
        UTL_BaseMid* midPtr = GetExecObject();
        int maxPossibleRow = arrLen + ((midPtr && midPtr->ParamHasExtraRow(argIndex1)) ? 1 : 0); // one blank row at the end
        if (editAction == INSERT_ROW)
            maxPossibleRow += 1; // one more row after insert
        if (found && groupIndex >= 0 && beginIndex >= 0 && endIndex >= beginIndex && row > labRow && row - labRow <= maxPossibleRow)
            status = true; // if all this was true the insert/delete has to work

        if (status)
        {
            int arrIndex = row - labRow - 1; // index in arrays for row being inserted/deleted

            // insert/delete the row in all the columns in the group
            // diana, SPR134340 -- there was code here that was adjusting the start/stop
            // using the index of the col that was moused over. But that doesn't make any
            // sense -- the editAction should be done to all the elements in the ArrayOf
            // and we already got those from the boundaries call above.
            for (int colIndex = beginIndex; colIndex <= endIndex; colIndex++)
            {

                // get arg index
                // diana, SPR134340 -- can't use GetArgIndex here because that is based on
                // the column being displayed in the block, and that means we will skip any
                // of the ArrayOf members that are display-if'd off
                int argIndex = execObject->GetMid()->GetGroupParamIndex(groupIndex, colIndex);

                // Insert/Delete array element
                if (editAction == INSERT_ROW)
                {
                    if (colIndex == beginIndex)
                    {
                        execObject->InsertArrayOfGroupTagName(argIndex, arrIndex);
                        if (GetIsSureTest())
                        {
                            std::string tagName = GetNextExecuteRowTagName();
                            execObject->SetArrayOfGroupTagName(argIndex, arrIndex, tagName.c_str());
                            SkootchBreakpoints(Section::Exec, arrIndex);
                        }
                    }
                    execObject->InsertParamArrayElem(argIndex, arrIndex);
                }
                else
                {
                    if (colIndex == beginIndex)
                    {
                        if (GetIsSureTest())
                        {
                            const char* tagName = execObject->GetArrayOfGroupTagName(argIndex, arrIndex);
                            if (tagName)
                                ReleaseExecuteRowTag(tagName);
                            SqueezeBreakpoints(Section::Exec, arrIndex);
                        }

                        execObject->DeleteArrayOfGroupTagName(argIndex, arrIndex);
                    }
                    execObject->DeleteParamArrayElem(argIndex, arrIndex);
                }

                // Array-of row additions/deletions in inherited blocks require all of the
                // array-of expr in this array-of group to be local. If we are inherited and
                // we just deleted the last row, then reinherit.
                // We also need to inherit if the insert is forInheritancePropagation
                if ((editAction == DELETE_ROW && GetArgArrayLen(argIndex) == 0 && parent->IsInherited()) || (editAction == INSERT_ROW && forInheritancePropagation))
                {
                    UTL_UTest*      otherTest  = (UTL_UTest*)parent->GetInheritsFrom();
                    UUT_Block*      otherBlock = otherTest->GetBlock(blockNumber);
                    UTL_TMBaseExec* otherExec  = otherBlock->execObject.dref();
                    execObject->Inherit(*otherExec, argIndex);
                    arrayOfArgIsLocal[argIndex] = false;
                }
                else if (!forInheritancePropagation)
                {
                    execObject->MakeLocal(argIndex);
                    arrayOfArgIsLocal[argIndex] = true;
                }
            }

            // Propagate insert/delete to tests that inherit from me
            // Note that we don't need to do this at load time
            if (parent->NumInheritsFromMe() > 0 && Expr::GetProcessType() != EXPR_PROC_LOADER)
            {
                int numInherits = parent->NumInheritsFromMe();
                for (int fromMe = 0; fromMe < numInherits; fromMe++)
                {
                    UTL_UTest* inheritsFromMe      = (UTL_UTest*)(parent->GetInheritsFromMe(fromMe));
                    UUT_Block* inheritsFromMeBlock = inheritsFromMe->GetBlock(blockNumber);
                    inheritsFromMeBlock->EditArrayOf(editAction, row, col, flowNodeContext, argIndex1,
                                                     labelRow, true);
                }
            }

            // diana, SPR134340 -- not related to the SPR, but this was being done for
            // every column in the ArrayOf -- so I got rid of the dead code that was here
            // and moved the code below out of the loop.
            //
            // Clear the matrix and rebuild it.
            // If the array length is 0 and we are inserting then this is filling in the
            // empty cell we have in place and if the length is 1, and we are deleting
            // then we need to maintain that empty cell, so for these cases the matrix
            // does not need to be updated
            if ((editAction == INSERT_ROW && arrLen >= 0) || (editAction == DELETE_ROW && arrLen >= 1))
            {
                cellInfoMatrix.Clear(UUT_Block::GetStaticNumRows());
                InsertRowsAfterHeaderStaticRows();
            }

            // if we filled in the empty cell that was already there, then we didn't
            // actually change the structure - so this could be streamlined for that case
            // if we need to but this is simpler for now
            if (flowNodeContext)
                parent->DoParamCheck(flowNodeContext, this);
            parent->DoInterToolNotify(UTL_UTest::STRUCTURE_CHANGED);
        }
    }

    return status;
}

bool UUT_Block::AddDeviceSetupRow(int row, int col, bool appendRow)
{
    const UTL_ToolCellInfo *cellInfo = cellInfoMatrix.GetCellInfo(row, col);
    if (!cellInfo)
        return false;

    int whichDeviceSetup = EXTRACT_DUT_INDEX(cellInfo);
    // If cellInfo index2 does not equal -1, then we know it is not the fake last row
    int rowIndex = (cellInfo->GetCellId2() != -1 ? EXTRACT_DUT_ROW(cellInfo) : -1);
    bool rval = false;
    // If rowIndex is NOT -1, then we know we are not adding a row at the very end
    if (rowIndex != -1)
    {
        auto vInfo = GetVisualInfo(*this, whichDeviceSetup, rowIndex, true);
        if (!vInfo)
            return false;

        int offset = (appendRow) ? 1 : 0;

        rval = vInfo->objOwner->insertRow(vInfo->objRow + offset, "", true);

        if (parent->GetSuppressedRecreationCellMatrix() == false)
        {
            ReCreateCellMatrix(false);
            parent->DoInterToolNotify(UTL_UTest::STRUCTURE_CHANGED);
        }
    }
    else
    {
        // else, we are adding a row at the very end
        auto deviceSetup = (whichDeviceSetup == 0 ? GetDeviceSetup() : GetExit());
        rval = deviceSetup->insertRow(-1, "", true);
    }

    return rval;
}

bool UUT_Block::DeleteDeviceSetupRow(int row, int col)
{
    const UTL_ToolCellInfo *cellInfo = cellInfoMatrix.GetCellInfo(row, col);
    if (!cellInfo)
        return false;

    int whichDeviceSetup = EXTRACT_DUT_INDEX(cellInfo);
    int rowIndex = EXTRACT_DUT_ROW(cellInfo);
    auto vInfo = GetVisualInfo(*this, whichDeviceSetup, rowIndex, true);
    if (!vInfo)
        return false;

    bool rval = vInfo->objOwner->deleteRow(vInfo->objRow, true);

    ReCreateCellMatrix(false);
    parent->DoInterToolNotify(UTL_UTest::STRUCTURE_CHANGED);

    return rval;
}


bool UUT_Block::AddResultsProcessingRow(int row, int col, bool appendRow, const char* inputValue)
{
    bool rval = false;
    const UTL_ToolCellInfo *cellInfo = cellInfoMatrix.GetCellInfo(row, col);
    if (!cellInfo)
        return rval;

    int rpIndex = GetCurrentSectionIndex(cellInfo, Section::ResultsProcessing);

    if (rpIndex == -1)
        return rval;

    int offset = (appendRow) ? 1 : 0;
    rval = InsertResultsProcessingRow(rpIndex + offset, inputValue);

    return rval;
}

bool UUT_Block::DeleteResultsProcessingRow(int row, int col)
{
    bool rval = false;
    const UTL_ToolCellInfo *cellInfo = cellInfoMatrix.GetCellInfo(row, col);
    if (!cellInfo)
        return rval;

    int rpIndex = GetCurrentSectionIndex(cellInfo, Section::ResultsProcessing);

    if (rpIndex == -1)
        return rval;

    rval = DeallocateResultsProcessing(rpIndex);

    return rval;
}

bool UUT_Block::InsertArrayOfElem(int row, int col, EVO_FlowNode* flowNodeContext)
{
  return EditArrayOf(INSERT_ROW, row, col, flowNodeContext);
}


// 
// this function always append to the end of the array
// but row can be the row of any data cell in the array
//
bool UUT_Block::AppendArrayOfElem(int row, int col, EVO_FlowNode* flowNodeContext)
{
  bool status = false;

  int argIndex = GetArgIndex(row, col);
  int len = GetArgArrayLen(argIndex);
  int labelRow = FindCellLabelRow(row, col);
  if (len >= 0  &&  labelRow >= 0)
    status = EditArrayOf(INSERT_ROW, labelRow + len + 1, col, flowNodeContext, argIndex, labelRow);

  return status;
}


bool UUT_Block::DeleteArrayOfElem(int row, int col, EVO_FlowNode* flowNodeContext)
{ 
  bool result = EditArrayOf(DELETE_ROW, row, col, flowNodeContext);
  if (result && flowNodeContext != nullptr)
      flowNodeContext->SetAncChange(parent.dref(), EVO_Status::ChangedExpr, NULL);
  return result;
}


void UUT_Block::CreateCellMatrix(int startingRow)
{
    if (!HasCellMatrix())
    {
        if (startingRow == 0)
        {
            bool isSureTest = GetIsSureTest();
            // put back static rows for built-in args
            UTL_StaticCellRow cellMatrixHeaderRow = staticCellInfoMatrix[0];

            // If exec object is a SureTest, we don't want to display the Breakpoint Label and data cell
            if (isSureTest)
                cellMatrixHeaderRow.numCols = staticCellInfoMatrix[0].numCols - 1;;
            cellInfoMatrix.InsertRow(0, cellMatrixHeaderRow);

            if (parent->BlocksAreLocal())
            {
                UTL_StaticCellRow cellMatrixDataRow = staticCellInfoMatrix[1];
                // If exec object is a SureTest, we don't want to display the Breakpoint Label and data cell
                if (isSureTest)
                    cellMatrixDataRow.numCols = staticCellInfoMatrix[1].numCols - 1;
                cellInfoMatrix.InsertRow(1, cellMatrixDataRow);
            }
            else
            {
                // must be inherited
                // there is only the value row needed in the inherited static data
                UTL_StaticCellRow cellMatrixDataRow = InheritedStaticCellInfoMatrix[0];
                // If exec object is a SureTest, we don't want to display the Breakpoint Label and data cell
                if (isSureTest)
                    cellMatrixDataRow.numCols = InheritedStaticCellInfoMatrix[0].numCols - 1;
                cellInfoMatrix.InsertRow(1, cellMatrixDataRow);
            }
        }
        InsertRowsAfterHeaderStaticRows();
    }
}

void UUT_Block::InsertRowsAfterHeaderStaticRows()
{

    // When we query the display-if parameters it can cause us to get notified that
    // they are changing and since we haven't set their display state yet it can cause
    // that code, UUT_Block::ExprChangedValue, to try to recreate the matrix again.
    // Set this so it know that matrix creation is in progress.
    matrixCreationInProgress = true;

    bool isSureTest = GetIsSureTest();
    int nextGroupIndex = NUM_BLOCK_CELLS;
    deviceSetupGroupIds.Zap(); // ensure all deviceSetup group id's are cleared for every case
    if (isSureTest)
    {
        // To not interfere with the group handling in the exec object,
        // find the largest group number within there and add to the NUM_BLOCK_CELLS
        if (!execObject.IsNull())
        {
            UTL_BaseMid *mid = execObject->GetMid();
            // If mid exists, grab the length of the vector and use that as our starting group number
            if (mid)
                nextGroupIndex += mid->GetNumParamGroups();
            else
                ++nextGroupIndex;
        }

        InsertDeviceSetupCells(true, nextGroupIndex);
        ++nextGroupIndex;

        InsertAfterSetupBreakpointCells(nextGroupIndex);
        ++nextGroupIndex;
    }

    InsertExecObjParamRows();

    if (isSureTest)
    {
        // Insert ResultsProcessing section
        InsertResultsProcessing(nextGroupIndex);
        ++nextGroupIndex;

        InsertAfterTestBreakpointCells(nextGroupIndex);
        ++nextGroupIndex;

        // Insert Exit DeviceSetup
        InsertDeviceSetupCells(false, nextGroupIndex);
        ++nextGroupIndex;
    }

    matrixCreationInProgress = false;
}

void UUT_Block::InsertAfterSetupBreakpointCells(int groupIndex)
{
    int startRow = GetNumCellRows();
    cellInfoMatrix.InsertRow(startRow, 2);
    cellInfoMatrix.AddCellInfo(startRow, 0,
                            UTL_ToolCellInfo(
                                groupIndex,
                                -1,
                                UTL_ToolCellInfo::LABEL,
                                UTL_ToolCellInfo::PARAM_GROUP_LABEL,
                                UUT_BLOCK_CLASS_NAME,
                                BLOCK_AFTERSETUP_GROUP_LABEL
                            )
    );
    UTL_ToolCellInfo::CellAttributes cellAttr = UTL_ToolCellInfo::IS_PARAM_GROUP_CELL;
    cellAttr = (UTL_ToolCellInfo::CellAttributes)(cellAttr | UTL_ToolCellInfo::SURE_TEST_BREAKPOINT);
    cellInfoMatrix.AddCellInfo(startRow, 1,
                            UTL_ToolCellInfo(
                                groupIndex,
                                -1,
                                UTL_ToolCellInfo::BREAKPOINT,
                                cellAttr,
                                UUT_BLOCK_CLASS_NAME,
                                BLOCK_AFTERSETUP_PARAM_CELL
                            )
    );
}

void UUT_Block::InsertAfterTestBreakpointCells(int groupIndex)
{
    int startRow = GetNumCellRows();
    cellInfoMatrix.InsertRow(startRow, 2);
    cellInfoMatrix.AddCellInfo(startRow, 0,
                            UTL_ToolCellInfo(
                                groupIndex,
                                -1,
                                UTL_ToolCellInfo::LABEL,
                                UTL_ToolCellInfo::PARAM_GROUP_LABEL,
                                UUT_BLOCK_CLASS_NAME,
                                BLOCK_AFTERTEST_GROUP_LABEL
                            )
    );
    UTL_ToolCellInfo::CellAttributes cellAttr = UTL_ToolCellInfo::IS_PARAM_GROUP_CELL;
    cellAttr = (UTL_ToolCellInfo::CellAttributes)(cellAttr | UTL_ToolCellInfo::SURE_TEST_BREAKPOINT);
    cellInfoMatrix.AddCellInfo(startRow, 1,
                            UTL_ToolCellInfo(
                                groupIndex,
                                -1,
                                UTL_ToolCellInfo::BREAKPOINT,
                                cellAttr,
                                UUT_BLOCK_CLASS_NAME,
                                BLOCK_AFTERTEST_PARAM_CELL
                            )
    );
}

void UUT_Block::InsertResultsProcessing(int rpGroupIndex)
{
    int numResults = GetNumResultsProcessing();
    for (int rpIndex = 0; rpIndex < numResults; ++rpIndex)
        InsertResultsProcessingCells(rpIndex, rpGroupIndex);

    InsertResultsProcessingEmptyRows(rpGroupIndex);
}

void UUT_Block::InsertResultsProcessingEmptyRows(int rpGroupIndex)
{
    bool isFirstRow = (GetNumResultsProcessing() == 0);
    // Insert header row
    InsertResultsProcessingHeaderRow(GetNumResultsProcessing(), rpGroupIndex, true);

    int startRow = GetNumCellRows();
    UTL_ToolCellInfo blankCell(BLOCK_NULL_CELL);
    blankCell.SetCellId1(rpGroupIndex);

    // Insert empty additional row
    cellInfoMatrix.InsertRow(startRow, ResultsProcessingLabels().size() + 1); // + 1 for the column 0, group cell
    cellInfoMatrix.AddCellInfo(startRow, 0, blankCell);

    for (int jj = 0; jj < ResultsProcessingLabels().size(); ++jj)
    {
        // Do the basic attributes first
        UTL_ToolCellInfo::CellType cellType = UTL_ToolCellInfo::NO_CELL;
        UTL_ToolCellInfo::CellAttributes cellAttr = UTL_ToolCellInfo::IS_PARAM_GROUP_CELL;
        // cellAttr = (UTL_ToolCellInfo::CellAttributes)(cellAttr | UTL_ToolCellInfo::INPUT_VALUE);
        cellAttr = (UTL_ToolCellInfo::CellAttributes)(cellAttr | UTL_ToolCellInfo::RESULT_PROCESSING_CELL);

        // jj + 1 because we already added the first column as an empty cell in the row
        /*
            IMPORTANT:
            use jj as the indexer to return the correct ResultsProcessing column value
        */
        int column = (jj + 1);
        int callbackIndex;
        switch (jj)
        {
            case 0: // Tag
            case 1: // Enable
            case 3: // Result
            case 4: // Comment
                cellType = UTL_ToolCellInfo::NO_CELL;
                cellAttr = (UTL_ToolCellInfo::CellAttributes)(cellAttr | UTL_ToolCellInfo::INPUT_VALUE);
                cellAttr = (UTL_ToolCellInfo::CellAttributes)(cellAttr | UTL_ToolCellInfo::REDUNDANT_DATA);
                callbackIndex = -1;
            break;
            case 2:
                // Exec
                cellType = UTL_ToolCellInfo::OBJECT;
                cellAttr = (UTL_ToolCellInfo::CellAttributes)(cellAttr | UTL_ToolCellInfo::INPUT_VALUE);
                cellAttr = (UTL_ToolCellInfo::CellAttributes)(cellAttr | UTL_ToolCellInfo::REDUNDANT_DATA);
                callbackIndex = BlockCallbackGroupIndex::BLOCK_RP_EXEC_OBJ_CELL;
            break;
            default:
                cellType = UTL_ToolCellInfo::STRING;
                cellAttr = (UTL_ToolCellInfo::CellAttributes)(cellAttr | UTL_ToolCellInfo::INPUT_VALUE);
                cellAttr = (UTL_ToolCellInfo::CellAttributes)(cellAttr | UTL_ToolCellInfo::REDUNDANT_DATA);
                callbackIndex = BlockCallbackGroupIndex::BLOCK_RP_TAG_NAME_CELL;
            break;
        }

        auto cellInfo = UTL_ToolCellInfo(
                            rpGroupIndex,
                            -1, // indexer for ResultsProcessing
                            cellType,
                            cellAttr,
                            UUT_BLOCK_CLASS_NAME,
                            callbackIndex
        );
        cellInfoMatrix.AddCellInfo(startRow, column, cellInfo);
    }
}

void UUT_Block::InsertResultsProcessingCells(int rpIndex, int rpGroupIndex)
{
    auto const resultProcessing = GetResultsProcessing(rpIndex);
    if (!resultProcessing)
        return;

    InsertResultsProcessingHeaderRow(rpIndex, rpGroupIndex);
    InsertResultsProcessingExecRow(rpIndex, rpGroupIndex);
    InsertResultsProcessingParamsRow(rpIndex, rpGroupIndex);
}

void UUT_Block::InsertResultsProcessingHeaderRow(int rpIndex, int rpGroupIndex, bool isLastEmptyRow)
{
    int column = 0;
    UTL_ToolCellInfo blankCell(BLOCK_NULL_CELL);
    blankCell.SetCellId1(rpGroupIndex);

    int startRow = GetNumCellRows();
    cellInfoMatrix.InsertRow(startRow, ResultsProcessingLabels().size() + 1); // + 1 for the column 0, group cell
    if (rpIndex == 0)
    {
        cellInfoMatrix.AddCellInfo(startRow, 0,
                                UTL_ToolCellInfo(
                                    rpGroupIndex,
                                    -1,
                                    UTL_ToolCellInfo::LABEL,
                                    UTL_ToolCellInfo::PARAM_GROUP_LABEL,
                                    UUT_BLOCK_CLASS_NAME,
                                    BLOCK_RP_GROUP_LABEL
                                )
        );
    }
    else
        cellInfoMatrix.AddCellInfo(startRow, 0, blankCell);

    bool isEnabled = true; // default to true
    if (!isLastEmptyRow)
    {
        auto resultProcessing = GetResultsProcessing(rpIndex);
        if (resultProcessing)
            isEnabled = resultProcessing->IsEnabled();
    }

    ++column;
    for (int ii = 0; ii < ResultsProcessingLabels().size(); ++ii, ++column)
    {
        UTL_ToolCellInfo::CellAttributes cellAttr = UTL_ToolCellInfo::IS_PARAM_GROUP_CELL;
        cellAttr = (UTL_ToolCellInfo::CellAttributes)(cellAttr | UTL_ToolCellInfo::RESULT_PROCESSING_CELL);

        if (ResultsProcessingLabels()[ii].labelStr != RESULT_NAME)
            cellAttr = (UTL_ToolCellInfo::CellAttributes)(cellAttr | UTL_ToolCellInfo::INPUT_VALUE);
        else
            cellAttr = (UTL_ToolCellInfo::CellAttributes)(cellAttr | UTL_ToolCellInfo::OUTPUT_VALUE);
        
        if (!isEnabled)
            cellAttr = (UTL_ToolCellInfo::CellAttributes)(cellAttr | UTL_ToolCellInfo::DISABLED);

        cellInfoMatrix.AddCellInfo(startRow, column,
                            UTL_ToolCellInfo(
                                rpGroupIndex,
                                ii, // use "ii" as GetCellId2() array identifier to get label string
                                UTL_ToolCellInfo::LABEL,
                                cellAttr,
                                UUT_BLOCK_CLASS_NAME,
                                BLOCK_RP_PARAM_LABEL
                            )
        );
    }
}

void UUT_Block::InsertResultsProcessingExecRow(int rpIndex, int rpGroupIndex)
{
    auto const resultProcessing = GetResultsProcessing(rpIndex);
    int startRow = GetNumCellRows();

    // startRow should always be right after GetStaticNumRows() + 1 since the DeviceSetup header row adds 1 row
    UTL_ToolCellInfo blankCell(BLOCK_NULL_CELL);
    blankCell.SetCellId1(rpGroupIndex);

    cellInfoMatrix.InsertRow(startRow, ResultsProcessingLabels().size() + 1); // + 1 for the column 0, group cell
    cellInfoMatrix.AddCellInfo(startRow, 0, blankCell);

    bool isEnabled = resultProcessing->IsEnabled();

    for (int jj = 0; jj < ResultsProcessingLabels().size(); ++jj)
    {
        // Do the basic attributes first
        UTL_ToolCellInfo::CellType cellType = UTL_ToolCellInfo::NO_CELL;
        UTL_ToolCellInfo::CellAttributes cellAttr = UTL_ToolCellInfo::IS_PARAM_GROUP_CELL;
        // cellAttr = (UTL_ToolCellInfo::CellAttributes)(cellAttr | UTL_ToolCellInfo::INPUT_VALUE);
        cellAttr = (UTL_ToolCellInfo::CellAttributes)(cellAttr | UTL_ToolCellInfo::RESULT_PROCESSING_CELL);
        
        if (!isEnabled)
            cellAttr = (UTL_ToolCellInfo::CellAttributes)(cellAttr | UTL_ToolCellInfo::DISABLED);

        // jj + 1 because we already added the first column as an empty cell in the row
        /*
            IMPORTANT:
            use jj as the indexer to return the correct ResultsProcessing column value
        */
        int column = (jj + 1);
        BlockCallbackGroupIndex callbackIndex;
        switch (jj)
        {
            case 0:
                // Tag
                cellType = UTL_ToolCellInfo::STRING;
                cellAttr = (UTL_ToolCellInfo::CellAttributes)(cellAttr | UTL_ToolCellInfo::INPUT_VALUE);
                if (IsBreakpointAvailable(UUT_Block::Section::ResultsProcessing, rpIndex))
                    cellAttr = (UTL_ToolCellInfo::CellAttributes)(cellAttr | UTL_ToolCellInfo::SURE_TEST_BREAKPOINT);
                if (!resultProcessing->IsTagLocal())
                    cellAttr = (UTL_ToolCellInfo::CellAttributes)(cellAttr | UTL_ToolCellInfo::IS_INHERITED);
                callbackIndex = BlockCallbackGroupIndex::BLOCK_RP_TAG_NAME_CELL;
            break;
            case 1:
                // Enable
                cellType = UTL_ToolCellInfo::EXPR;
                cellAttr = (UTL_ToolCellInfo::CellAttributes)(cellAttr | UTL_ToolCellInfo::INPUT_VALUE);
                callbackIndex = BlockCallbackGroupIndex::BLOCK_RP_ENABLE_CELL;
            break;
            case 2:
                // Exec
                cellType = UTL_ToolCellInfo::OBJECT;
                cellAttr = (UTL_ToolCellInfo::CellAttributes)(cellAttr | UTL_ToolCellInfo::INPUT_VALUE);
                callbackIndex = BlockCallbackGroupIndex::BLOCK_RP_EXEC_OBJ_CELL;
            break;
            case 3:
                // Result
                cellType = UTL_ToolCellInfo::EXPR;
                cellAttr = (UTL_ToolCellInfo::CellAttributes)(cellAttr | UTL_ToolCellInfo::OUTPUT_VALUE);
                callbackIndex = BlockCallbackGroupIndex::BLOCK_RP_RESULT_CELL;
            break;
            case 4:
                // Comment
                cellType = UTL_ToolCellInfo::STRING;
                cellAttr = (UTL_ToolCellInfo::CellAttributes)(cellAttr | UTL_ToolCellInfo::INPUT_VALUE);
                if (!resultProcessing->IsCommentLocal())
                    cellAttr = (UTL_ToolCellInfo::CellAttributes)(cellAttr | UTL_ToolCellInfo::IS_INHERITED);
                callbackIndex = BlockCallbackGroupIndex::BLOCK_RP_COMMENT_CELL;
            break;
            default:
                cellType = UTL_ToolCellInfo::STRING;
                cellAttr = (UTL_ToolCellInfo::CellAttributes)(cellAttr | UTL_ToolCellInfo::INPUT_VALUE);
                callbackIndex = BlockCallbackGroupIndex::BLOCK_RP_TAG_NAME_CELL;
            break;
        }

        auto cellInfo = UTL_ToolCellInfo(
                            rpGroupIndex,
                            rpIndex, // indexer for ResultsProcessing
                            cellType,
                            cellAttr,
                            UUT_BLOCK_CLASS_NAME,
                            callbackIndex
        );
        cellInfoMatrix.AddCellInfo(startRow, column, cellInfo);
    }
}

void UUT_Block::InsertResultsProcessingParamsRow(int rpIndex, int rpGroupIndex)
{
    auto const resultProcessing = GetResultsProcessing(rpIndex);
    auto execObject = resultProcessing->GetFunction();
    int rpNumParams = resultProcessing->GetNumParams();
    if (!execObject || rpNumParams <= 0)
        return;

    int startRow = GetNumCellRows();
    int column = 0;
    bool isEnabled = resultProcessing->IsEnabled();


    UTL_ToolCellInfo::CellAttributes groupCellAttr = UTL_ToolCellInfo::IS_PARAM_GROUP_CELL;
    groupCellAttr = (UTL_ToolCellInfo::CellAttributes)(groupCellAttr | UTL_ToolCellInfo::INPUT_VALUE);
    groupCellAttr = (UTL_ToolCellInfo::CellAttributes)(groupCellAttr | UTL_ToolCellInfo::RESULT_PROCESSING_CELL);
    auto groupCellHandler = UTL_ToolCellInfo(
            rpGroupIndex,
            -1,
            UTL_ToolCellInfo::NO_CELL,
            groupCellAttr,
            UUT_BLOCK_CLASS_NAME,
            -1
    );

    // param cell headers
    cellInfoMatrix.InsertRow(startRow, rpNumParams + 2); // + 1 for the column 0 and one for under Tag Cell
    cellInfoMatrix.AddCellInfo(startRow, column++, groupCellHandler);
    cellInfoMatrix.AddCellInfo(startRow, column++, groupCellHandler);
    for (int ii = 0; ii < rpNumParams; ++ii, ++column)
    {
        UTL_ToolCellInfo::CellAttributes cellAttr = UTL_ToolCellInfo::IS_PARAM_GROUP_CELL;
        cellAttr = (UTL_ToolCellInfo::CellAttributes)(cellAttr | UTL_ToolCellInfo::RESULT_PROCESSING_CELL);
        if (execObject->GetParamDirection(ii) == UTL_MidData::INPUT)
            cellAttr = (UTL_ToolCellInfo::CellAttributes)(cellAttr | UTL_ToolCellInfo::INPUT_VALUE);
        else
            cellAttr = (UTL_ToolCellInfo::CellAttributes)(cellAttr | UTL_ToolCellInfo::OUTPUT_VALUE);
        
        if (!isEnabled)
            cellAttr = (UTL_ToolCellInfo::CellAttributes)(cellAttr | UTL_ToolCellInfo::DISABLED);

        cellInfoMatrix.AddCellInfo(startRow, column,
                            UTL_ToolCellInfo(
                                rpGroupIndex,
                                MAKE_ADDR_RC(rpIndex, ii), // bitwise arithmetic for additional arguments passed in
                                UTL_ToolCellInfo::LABEL,
                                cellAttr,
                                UUT_BLOCK_CLASS_NAME,
                                BLOCK_RP_EXEC_PARAM_LABEL
                            )
        );
    }

    // param cell input values
    ++startRow;
    column = 0;
    cellInfoMatrix.InsertRow(startRow, rpNumParams + 2); // + 1 for the column 0 and one for under Tag Cell
    cellInfoMatrix.AddCellInfo(startRow, column++, groupCellHandler);
    cellInfoMatrix.AddCellInfo(startRow, column++, groupCellHandler);

    for (int ii = 0; ii < rpNumParams; ++ii, ++column)
    {
        UTL_ToolCellInfo::CellType cellType =   (resultProcessing->ParamIsExpr(ii)
                                                    ? UTL_ToolCellInfo::EXPR
                                                    : UTL_ToolCellInfo::STRING
                                                );
        UTL_ToolCellInfo::CellAttributes cellAttr = UTL_ToolCellInfo::IS_PARAM_GROUP_CELL;
        cellAttr = (UTL_ToolCellInfo::CellAttributes)(cellAttr | UTL_ToolCellInfo::RESULT_PROCESSING_CELL);
        if (execObject->GetParamDirection(ii) == UTL_MidData::INPUT)
            cellAttr = (UTL_ToolCellInfo::CellAttributes)(cellAttr | UTL_ToolCellInfo::INPUT_VALUE);
        else
            cellAttr = (UTL_ToolCellInfo::CellAttributes)(cellAttr | UTL_ToolCellInfo::OUTPUT_VALUE);
        
        if (!isEnabled)
            cellAttr = (UTL_ToolCellInfo::CellAttributes)(cellAttr | UTL_ToolCellInfo::DISABLED);

        cellInfoMatrix.AddCellInfo(startRow, column,
                            UTL_ToolCellInfo(
                                rpGroupIndex,
                                MAKE_ADDR_RC(rpIndex, ii), // bitwise arithmetic for additional arguments passed in
                                cellType,
                                cellAttr,
                                UUT_BLOCK_CLASS_NAME,
                                BLOCK_RP_EXEC_PARAM_ARG_CELL
                            )
        );
    }
}

void UUT_Block::InsertDeviceSetupCells(bool isSetup, int nextGroupIndex)
{
    if (isSetup)
        InitializeDeviceSetupVisualInfo();
    else
        InitializeDeviceExitVisualInfo();

    InsertDeviceSetup(isSetup, nextGroupIndex);
}

void UUT_Block::InitializeDeviceSetupVisualInfo()
{
    int num = GetSetupVisualInfoSize();
    for (int idx = 0; idx < num; ++idx)
        delete deviceSetupVisualInfo[idx].dref();
    deviceSetupVisualInfo.Zap();

    UNO_DeviceSetup* dTemp = GetDeviceSetup();

    // Recursively build Device Setup visual info
    BuildDeviceSetupVisualInfo(dTemp, "", true, 0, true);
    AddBreakpointsToVisualInfo(true);
}

void UUT_Block::InitializeDeviceExitVisualInfo()
{
    int num = GetExitVisualInfoSize();
    for (int idx = 0; idx < num; ++idx)
        delete deviceExitVisualInfo[idx].dref();
    deviceExitVisualInfo.Zap();

    UNO_DeviceSetup* dTemp = GetExit();

    // Recursively build Device Setup visual info
    BuildDeviceSetupVisualInfo(dTemp, "", true, 0, false);
    AddBreakpointsToVisualInfo(false);
}

void UUT_Block::InsertDeviceSetup(bool isSetup, int deviceGroupIndex)
{
    // Keep track of group id's for TestEditor group id reference requests TestEditor later on
    deviceSetupGroupIds[deviceGroupIndex] = TRUE;
    InsertDeviceSetupParamHeaderRow(isSetup, deviceGroupIndex);
    InsertDeviceSetupDataRows(isSetup, deviceGroupIndex);
}

void UUT_Block::AddToSetupVisualInfo(UNO_DeviceSetup* dSetup, int objRow, int layer, std::string const& fullTag)
{
    int next = GetSetupVisualInfoSize();
    deviceSetupVisualInfo[next] = new (BASE_SHARED_SHMINFO) VisualInfoShared(dSetup, objRow, layer, fullTag);
}

void UUT_Block::AddToExitVisualInfo(UNO_DeviceSetup* dSetup, int objRow, int layer, std::string const& fullTag)
{
    int next = GetExitVisualInfoSize();
    deviceExitVisualInfo[next] = new (BASE_SHARED_SHMINFO) VisualInfoShared(dSetup, objRow, layer, fullTag);
}

void UUT_Block::BuildDeviceSetupVisualInfo(UNO_DeviceSetup* dSetup, const string & parentTag, bool isExpanded, int embeddedLayers, bool isSetup)
{
    if (!dSetup)
        return;

    for (int ii = 0; ii < dSetup->getNumRows(); ++ii)
    {
        string tag = dSetup->getCell(ii, UNO_DeviceSetupRowField::Tag, ev_ShowValue);
        string fullTag = parentTag.empty() ? tag : parentTag + '.' + tag;
        if (isExpanded)
        {
            if (isSetup)
                AddToSetupVisualInfo(dSetup, ii, embeddedLayers, fullTag);
            else
                AddToExitVisualInfo(dSetup, ii, embeddedLayers, fullTag);

            auto dSetupRow = dSetup->getRowConst(ii);
            if (isDeviceSetupTask(*dSetupRow))
            {
                UNO_DeviceSetup* embedded = (UNO_DeviceSetup *) TR_FindSymbol(dSetup->getCell(ii, UNO_DeviceSetupRowField::Value, ev_ShowValue).c_str(), EV_DEVICE_SETUP);
                bool isExpanded = (isSetup ? FindIsDeviceSetupExpanded(fullTag) : FindIsDeviceExitExpanded(fullTag));
                if (embedded && isExpanded)
                    BuildDeviceSetupVisualInfo(embedded, fullTag, true, (embeddedLayers + 1), isSetup);
            }
        }
    }
}

void UUT_Block::AddBreakpointsToVisualInfo(bool isSetup, bool ancestorPropagation)
{
    Section section = (isSetup) ? Section::Setup : Section::ExitSetup;
    VisualInfoArray& info = (isSetup) ? deviceSetupVisualInfo : deviceExitVisualInfo;
    UNO_DeviceSetup *setup = (isSetup) ? GetDeviceSetup() : GetExit();
    std::set<int> breakpointRows;

    // first row of each block is where we can put a breakpoint. Get the tags for each first row
    std::map<std::string, int> lastRowFullTags {};
    setup->miniExecPrepForBreakpoints(); // run resolve to generate the cache if needed
    int numBlocks = setup->getNumBlocks();
    for (int blockIndex = 0; blockIndex < numBlocks; ++blockIndex)
    {
        breakpointRows.emplace(blockIndex);
        std::string blockFullTag = setup->GetLastBlockRow(blockIndex);
        lastRowFullTags.emplace(blockFullTag, blockIndex);
    }
    DeclareBreakpointRows(section, breakpointRows);

    // after getting the cached breakpoints, disable all of them and use the cached breakpoints
    /*
        Scenarios:
            Inserting row
            Deleting row
    */
    std::set<std::string> cachedBPs {};
    if (GetSetupBpPropagation() && isSetup)
    {
        GetSetupEnabledBreakPoints(cachedBPs);
        DisableAllBreakpoints(section);
    }
    else if (GetExitSetupBpPropagation() && !isSetup)
    {
        GetExitEnabledBreakPoints(cachedBPs);
        DisableAllBreakpoints(section);
    }

    // go through each of the rows of the table and figure out whether each is eligible for a breakpoint
    int numRows = info.LargestDefined() + 1;
    for (int rowIndex = 0; rowIndex < numRows; ++rowIndex)
    {
        auto infoRow = info[rowIndex].dref();
        std::string rowFullTag = infoRow->fullTag.dref() ?: "";
        if (lastRowFullTags.count(rowFullTag))
        {
            infoRow->canHaveBreakpoint = true;
            infoRow->blockIndex = lastRowFullTags.find(rowFullTag)->second;
        }
        else
            infoRow->canHaveBreakpoint = false;
    }

    // Now go through each row and figure out whether the breakpoint is enabled.
    // This needs to happen after we declare which rows are eligible for breakpoints.
    for (int rowIndex = 0; rowIndex < numRows; ++rowIndex)
    {
        auto infoRow = info[rowIndex].dref();
        std::string rowFullTag = infoRow->fullTag.GetStringSafe();
        if (lastRowFullTags.count(rowFullTag))
        {
            // int dSetupBlockBpSearch = lastRowFullTags.find(rowFullTag)->second;
            // TODO: Update to handle the FailOnly state
            bool isBpEnabled = (GetBreakpointEnableState(section, infoRow->blockIndex) != BreakpointState::Off);
            infoRow->breakpointEnabled = isBpEnabled;
            if (!isBpEnabled && cachedBPs.size() > 0 && cachedBPs.count(rowFullTag))
            {
                SetBreakpointEnable(section, infoRow->blockIndex, BreakpointState::On);
                infoRow->breakpointEnabled = (GetBreakpointEnableState(section, infoRow->blockIndex) != BreakpointState::Off);
            }
        }
    }
}

void UUT_Block::GetSetupEnabledBreakPoints(std::set<std::string> & cachedBPs)
{
    for (int ii = 0; ii < cacheSetupEnabledBreakpoints.LargestDefined() + 1; ++ii)
        cachedBPs.insert(cacheSetupEnabledBreakpoints[ii]);

    // Clear out after inserting to an easier data structure
    for (int ii = 0; ii < cacheSetupEnabledBreakpoints.LargestDefined() + 1; ++ii)
        cacheSetupEnabledBreakpoints.Clear(ii);

    UpdateSetupBpPropagation(false);
}

void UUT_Block::GetExitEnabledBreakPoints(std::set<std::string> & cachedBPs)
{
    for (int ii = 0; ii < cacheExitEnabledBreakpoints.LargestDefined() + 1; ++ii)
        cachedBPs.insert(cacheExitEnabledBreakpoints[ii]);

    // Clear out after inserting to an easier data structure
    for (int ii = 0; ii < cacheExitEnabledBreakpoints.LargestDefined() + 1; ++ii)
        cacheExitEnabledBreakpoints.Clear(ii);

    UpdateExitSetupBpPropagation(false);
}

void UUT_Block::CacheSetupBreakPoints()
{
    if (Expr::GetProcessType() == EXPR_PROC_LOADER)
        return;

    for (int ii = 0; ii < cacheSetupEnabledBreakpoints.LargestDefined() + 1; ++ii)
        cacheSetupEnabledBreakpoints.Clear(ii);

    VisualInfoArray& info = deviceSetupVisualInfo;

    int numRows = info.LargestDefined() + 1;
    int bpIndex = 0;
    for (int rowIndex = 0; rowIndex < numRows; ++rowIndex)
    {
        auto infoRow = info[rowIndex].dref();
        if (infoRow->canHaveBreakpoint && infoRow->breakpointEnabled)
        {
            cacheSetupEnabledBreakpoints.Submit(bpIndex, infoRow->fullTag.GetStringSafe());
            ++bpIndex;
        }
    }

    UpdateSetupBpPropagation(true);
}

void UUT_Block::CacheExitSetupBreakPoints()
{
    if (Expr::GetProcessType() == EXPR_PROC_LOADER)
        return;

    for (int ii = 0; ii < cacheExitEnabledBreakpoints.LargestDefined() + 1; ++ii)
        cacheExitEnabledBreakpoints.Clear(ii);

    VisualInfoArray& info = deviceExitVisualInfo;

    int numRows = info.LargestDefined() + 1;
    int bpIndex = 0;
    for (int rowIndex = 0; rowIndex < numRows; ++rowIndex)
    {
        auto infoRow = info[rowIndex].dref();
        if (infoRow->canHaveBreakpoint && infoRow->breakpointEnabled)
        {
            cacheExitEnabledBreakpoints.Submit(bpIndex, infoRow->fullTag.GetStringSafe());
            ++bpIndex;
        }
    }

    UpdateExitSetupBpPropagation(true);
}

void UUT_Block::FindAndCollapseDeletedDeviceSetupSubObject(std::string const& fullRowTag)
{
    auto searchDeviceSetup = [&](bool isSetup, std::string const& fullRowTag) -> void
    {
        // Start with "Setup" DeviceSetup
        VisualInfoArray& info = (isSetup ? deviceSetupVisualInfo : deviceExitVisualInfo);

        int numRows = info.LargestDefined() + 1;
        for (int rowIndex = 0; rowIndex < numRows; ++rowIndex)
        {
            auto infoRow = info[rowIndex].dref();
            if (infoRow == nullptr || infoRow->objOwner.dref() == nullptr)
                continue;
            
            Expr* exprValue = infoRow->objOwner->getCellExpr(infoRow->objRow, UNO_DeviceSetupRowField::Value);
            if (exprValue == nullptr)
                continue;

            // For cases where a device setup is deleted, we have to collapse it
            // BaseStatusObj* obj  = exprValue->GetObjectRefValue().dref();
            std::string fullTag = infoRow->fullTag.GetStringSafe();
            if (fullTag == fullRowTag)
            {
                if (isSetup)
                {
                    if (FindIsDeviceSetupExpanded(fullTag))
                        RemoveDeviceSetupExpanded(fullTag);
                }
                else
                {
                    if (FindIsDeviceExitExpanded(fullTag))
                        RemoveDeviceExitExpanded(fullTag);
                }

                break;
            }
        }
    };

    searchDeviceSetup(true, fullRowTag);
    searchDeviceSetup(false, fullRowTag);
}

bool UUT_Block::FindIsDeviceSetupExpanded(std::string const& fullTag)
{
    using namespace DeviceSetupGUICommon::DeviceSetupShared;
    bool found = false;
    int size = GetDeviceSetupCollapseSize();
    for (int ii = 0; ii < size; ++ii)
    {
        ExpandInfoShared* expandInfo = deviceSetupCollapseHandler[ii].dref();
        if (expandInfo)
        {
            std::string currentTag = expandInfo->fullTag.GetStringSafe();
            if (currentTag == fullTag)
            {
                found = true;
                break;
            }
        }
    }
    return found;
}

void UUT_Block::RemoveDeviceSetupExpanded(std::string const& fullTag)
{
    using namespace DeviceSetupGUICommon::DeviceSetupShared;
    int size = GetDeviceSetupCollapseSize();
    int ii;
    for (ii = 0; ii < size; ++ii)
    {
        ExpandInfoShared* expandInfo = deviceSetupCollapseHandler[ii].dref();
        if (expandInfo)
        {
            std::string currentTag = expandInfo->fullTag.GetStringSafe();
            if (currentTag == fullTag)
                break;
        }
    }
    deviceSetupCollapseHandler.Squeeze(ii);
}

bool UUT_Block::FindIsDeviceExitExpanded(std::string const& fullTag)
{
    using namespace DeviceSetupGUICommon::DeviceSetupShared;
    bool found = false;
    int size = GetDeviceExitCollapseSize();
    for (int ii = 0; ii < size; ++ii)
    {
        ExpandInfoShared* expandInfo = deviceExitCollapseHandler[ii].dref();
        if (expandInfo)
        {
            std::string currentTag = expandInfo->fullTag.GetStringSafe();
            if (currentTag == fullTag)
            {
                found = true;
                break;
            }
        }
    }

    return found;
}

void UUT_Block::RemoveDeviceExitExpanded(std::string const& fullTag)
{
    using namespace DeviceSetupGUICommon::DeviceSetupShared;
    int size = GetDeviceExitCollapseSize();
    int ii;
    for (ii = 0; ii < size; ++ii)
    {
        ExpandInfoShared* expandInfo = deviceExitCollapseHandler[ii].dref();
        if (expandInfo)
        {
            std::string currentTag = expandInfo->fullTag.GetStringSafe();
            if (currentTag == fullTag)
                break;
        }
    }
    deviceExitCollapseHandler.Squeeze(ii);
}

void UUT_Block::InsertDeviceSetupParamHeaderRow(bool isSetup, int deviceGroupIndex)
{
    int column = 0;
    int whichDeviceSetup = isSetup ? 0 : 1;
    int startRow = GetNumCellRows();

    int length = DeviceSetupColLabels().size() + 1;
    cellInfoMatrix.InsertRow(startRow, length);
    cellInfoMatrix.AddCellInfo(startRow, 0,
                            UTL_ToolCellInfo(
                                MAKE_ADDR_RC(deviceGroupIndex, whichDeviceSetup), // bitwise arithmetic for additional arguments passed in
                                whichDeviceSetup,
                                UTL_ToolCellInfo::LABEL,
                                UTL_ToolCellInfo::PARAM_GROUP_LABEL,
                                UUT_BLOCK_CLASS_NAME,
                                BLOCK_DEVICE_SETUP_GROUP_LABEL
                            )
    );

    ++column;
    UTL_ToolCellInfo::CellAttributes cellAttr = UTL_ToolCellInfo::IS_PARAM_GROUP_CELL;
    cellAttr = (UTL_ToolCellInfo::CellAttributes)(cellAttr | UTL_ToolCellInfo::INPUT_VALUE);
    cellAttr = (UTL_ToolCellInfo::CellAttributes)(cellAttr | UTL_ToolCellInfo::DEVICE_SETUP_CELL);
    for (int ii = 0; ii < DeviceSetupColLabels().size(); ++ii, ++column)
    {
        cellInfoMatrix.AddCellInfo(startRow, column,
                            UTL_ToolCellInfo(
                                MAKE_ADDR_RC(deviceGroupIndex, whichDeviceSetup), // bitwise arithmetic for additional arguments passed in
                                ii, // use "ii" as GetCellId2() array identifier to get label string
                                UTL_ToolCellInfo::LABEL,
                                cellAttr,
                                UUT_BLOCK_CLASS_NAME,
                                BLOCK_DEVICE_SETUP_ARG_LABEL
                            )
        );
    }
}

void UUT_Block::InsertDeviceSetupDataRows(bool isSetup, int deviceGroupIndex)
{
    int dutFlattenedSize = (isSetup ? GetSetupVisualInfoSize() : GetExitVisualInfoSize());
    int whichDeviceSetup = (isSetup ? 0 : 1);
    int startRow = GetNumCellRows();
    int numRows = startRow + dutFlattenedSize;

    // startRow should always be right after GetStaticNumRows() + 1 since the DeviceSetup header row adds 1 row
    UTL_ToolCellInfo blankCell(BLOCK_NULL_CELL);
    blankCell.SetCellId1(MAKE_ADDR_RC(deviceGroupIndex, whichDeviceSetup));
    blankCell.SetCellId2(whichDeviceSetup);

    int dutRowIndex = 0;
    int ii;
    for (ii = startRow; ii <= numRows; ++ii, ++dutRowIndex)
    {
        bool isLastRow = (ii == numRows);
        // add new row with +1 column size for the first empty cell in the row
        cellInfoMatrix.InsertRow(ii, (DeviceSetupColLabels().size() + 1));
        // add empty cell with group identifier for column 0
        cellInfoMatrix.AddCellInfo(ii, 0, blankCell);

        for (int jj = 0; jj < DeviceSetupColLabels().size(); ++jj)
        {
            // Do the basic attributes first
            UTL_ToolCellInfo::CellType cellType = UTL_ToolCellInfo::NO_CELL;
            UTL_ToolCellInfo::CellAttributes cellAttr = UTL_ToolCellInfo::IS_PARAM_GROUP_CELL;
            cellAttr = (UTL_ToolCellInfo::CellAttributes)(cellAttr | UTL_ToolCellInfo::INPUT_VALUE);
            cellAttr = (UTL_ToolCellInfo::CellAttributes)(cellAttr | UTL_ToolCellInfo::DEVICE_SETUP_CELL);

            // jj + 1 because we already added the first column as an empty cell in the row
            /*
                IMPORTANT:
                use dutIndex as the indexer to access the correct DeviceSetup Row data
                use jj as the indexer to return the correct DeviceSetup column value
            */
            int column = (jj + 1);

            if (isLastRow)
            {
                cellAttr = (UTL_ToolCellInfo::CellAttributes)(cellAttr | UTL_ToolCellInfo::REDUNDANT_DATA);
                if (jj == int(UNO_DeviceSetupRowField::Tag))
                {
                    auto cellInfo = UTL_ToolCellInfo(
                            MAKE_ADDR_RC(deviceGroupIndex, whichDeviceSetup), // bitwise arithmetic for additional arguments passed in
                            -1,
                            UTL_ToolCellInfo::NO_CELL,
                            cellAttr,
                            UUT_BLOCK_CLASS_NAME,
                            BLOCK_DEVICE_SETUP_ARG_CELL
                    );
                    cellInfoMatrix.AddCellInfo(ii, column, cellInfo);
                }
                else if (jj == int(UNO_DeviceSetupRowField::Task))
                {
                    auto cellInfo = UTL_ToolCellInfo(
                                        MAKE_ADDR_RC(deviceGroupIndex, whichDeviceSetup), // bitwise arithmetic for additional arguments passed in
                                        -1,
                                        UTL_ToolCellInfo::STRING,
                                        cellAttr,
                                        UUT_BLOCK_CLASS_NAME,
                                        BLOCK_DEVICE_SETUP_ARG_CELL
                    );
                    cellInfoMatrix.AddCellInfo(ii, column, cellInfo);
                }
                else
                    cellInfoMatrix.AddCellInfo(ii, column, blankCell);

                continue;
            }

            switch (jj)
            {
                case int(UNO_DeviceSetupRowField::Task):
                    cellType = UTL_ToolCellInfo::STRING;
                break;
                case int(UNO_DeviceSetupRowField::Tag):
                case int(UNO_DeviceSetupRowField::Comment):
                    cellType = UTL_ToolCellInfo::STRING;
                break;
                case int(UNO_DeviceSetupRowField::Pins):
                case int(UNO_DeviceSetupRowField::Value):
                    cellType = UTL_ToolCellInfo::EXPR;
                break;
                default:
                    cellType = UTL_ToolCellInfo::STRING;
                break;
            }

            // if task is of type "DeviceSetup", add a collapse to the tag
            VisualInfoShared* vInfo = nullptr;
            if (isSetup)
                vInfo = GetSetupVisualInfo(dutRowIndex);
            else
                vInfo = GetExitVisualInfo(dutRowIndex);

            if (vInfo && vInfo->objOwner.dref() && vInfo->objRow >= 0)
            {
                UNO_DeviceSetup* deviceSetup = vInfo->objOwner.dref();
                if (deviceSetup)
                {
                    if (jj == int(UNO_DeviceSetupRowField::Tag))
                    {
                        auto dSetupRow = deviceSetup->getRowConst(vInfo->objRow);
                        if (isDeviceSetupTask(*dSetupRow))
                            cellAttr = (UTL_ToolCellInfo::CellAttributes)(cellAttr | UTL_ToolCellInfo::COLLAPSIBLE);
                        if (vInfo->canHaveBreakpoint)
                            cellAttr = (UTL_ToolCellInfo::CellAttributes)(cellAttr | UTL_ToolCellInfo::SURE_TEST_BREAKPOINT);
                    }
                    else if (jj == int(UNO_DeviceSetupRowField::Pins))
                    {
                        const UNO_DeviceSetupRow * deviceSetupRow = deviceSetup->getRowConst(vInfo->objRow);
                        if (deviceSetupRow && !currentTaskHasPins(*deviceSetupRow))
                            cellAttr = (UTL_ToolCellInfo::CellAttributes)(cellAttr | UTL_ToolCellInfo::NOT_EDITABLE);
                    }
                    else if (jj == int(UNO_DeviceSetupRowField::Value))
                    {
                        const UNO_DeviceSetupRow * deviceSetupRow = deviceSetup->getRowConst(vInfo->objRow);
                        if (deviceSetupRow && !currentTaskHasValue(*deviceSetupRow))
                            cellAttr = (UTL_ToolCellInfo::CellAttributes)(cellAttr | UTL_ToolCellInfo::NOT_EDITABLE);
                    }
                }
            }

            auto cellInfo = UTL_ToolCellInfo(
                                MAKE_ADDR_RC(deviceGroupIndex, whichDeviceSetup), // bitwise arithmetic for additional arguments passed in
                                MAKE_ADDR_RC(dutRowIndex, jj), // bitwise arithmetic for additional arguments passed in
                                cellType,
                                cellAttr,
                                UUT_BLOCK_CLASS_NAME,
                                BLOCK_DEVICE_SETUP_ARG_CELL
            );
            cellInfoMatrix.AddCellInfo(ii, column, cellInfo);
        }
    }
}


void UUT_Block::InsertExecObjParamRows()
{
    if (execObject.IsNull())
            return;

    UTL_BaseMid *mid = execObject->GetMid();
    if (mid == nullptr)
        return;

    int numGroups = mid->GetNumParamGroups();
    if (numGroups <= 0)
    {
        return;
    }
    // Make a copy of the null cell info and update it below 
    // The null cells still need to know which param they are associated with
    UTL_ToolCellInfo blankCell(BLOCK_NULL_CELL);

    // the first new row starts at UUT_Block::GetStaticNumRows()
    // int firstNewRow = UUT_Block::GetStaticNumRows();
    int firstNewRow = GetNumCellRows();

    // use this to calculate where the first row of each group begins
    int prevFirstRow = firstNewRow;

    // need to know what the last group displayed was
    int prevGroupDisplayed = -1;

    for (int group = 0; group < numGroups; group ++)
    {
        // after the first group, need to calculate where this group begins
        // for each group, the number of rows is MaxDataRowsInGroup + one for the label
        // if we didn't display the previous group, then these row numbers don't change
        //
        // SPR142138: added paramDisplayIf array as arg to GetMaxDataRowsInGroup (in
        // exec object) to fix bug in SetBlockExecObjArrayOfExpr when entire group is
        // display-if'd off, but realized we could just have an array-of in the group
        // display-if'd off and that would be a problem here too. So pass in true to
        // GetMaxDataRowsInGroup -- that tells it to take display-if into account. 
        if (group > 0 && prevGroupDisplayed >= 0 && prevGroupDisplayed == group-1)
        {
            int prevNumDataRows = GetMaxDataRowsInGroup(group-1, true);
            firstNewRow = prevFirstRow + prevNumDataRows + 1;
            prevFirstRow = firstNewRow;
        }

        // for now I am storing this in the block so that I do not have to copy the
        // group info into the shared memory mid
        paramGroupLabels.Submit(group, mid->GetParamGroupName(group));

        // For now I am going to assume that if none of the params in the group are
        // being displayed, that they don't want to see the group label either
        // Find out how many params in group are displayed
        int numParamsInGroup = mid->GetNumParamsInGroup(group);
        int numParamsDisplayedInGroup = 0;
        int numArrayOfGroupForParamGroup = 0;

        for (int p = 0; p < numParamsInGroup; p++)
        {
            // get the actual param index from the group
            int pIndex = mid->GetGroupParamIndex(group, p);

            // Count how many params in the group are to be displayed -- we don't put
            // anything in the matrix if none of the params in the group are displayed
            // Also, need to reset the display status of each param here -- use to do it in 
            // the for loop below but then in the case where none are displayed their
            // display status wasn't getting updated
            if (!paramDisplayIf[pIndex].IsNull())
            {
                if (paramDisplayIf[pIndex]->DisplayParam())
                {
                    numParamsDisplayedInGroup++;
                    paramDisplayIf[pIndex]->IsDisplayed(true);
                }
                else
                    paramDisplayIf[pIndex]->IsDisplayed(false);
            }
            else  // no display-if expression so display the param
            numParamsDisplayedInGroup++;
        }
            if (numParamsDisplayedInGroup == 0)
                continue;

        // there are params to display in this group
        prevGroupDisplayed = group;

        if (showTagName == true) 
            numArrayOfGroupForParamGroup = execObject->GetNumArrayOfGroupForParamGroup(group);

        // Init columnMapGroupParamIndex: the # of tool param group col = numParamInGroup + 1 (paramGroupLabel) + # of tag (1 tag per arrofGrp)
        columnMapGroupParamIndex[group].PreSize(numParamsInGroup+numArrayOfGroupForParamGroup + 1);

        // Make all the rows and setup all the cells in the first column
        // Note there is one more column than number of args for label +
        // numArrayOfGroupForParamGroup for tagname
        int numDataRows = GetMaxDataRowsInGroup(group, true);
        blankCell.SetCellId1(group);
        for (int i = 0; i <= numDataRows; i++)
        {
            cellInfoMatrix.InsertRow(firstNewRow+i, numParamsDisplayedInGroup+1+numArrayOfGroupForParamGroup);

            // the group label is in the first row, and all the rest are no_cell
            if (i == 0)
            {
                cellInfoMatrix.AddCellInfo(firstNewRow, 0,
                                UTL_ToolCellInfo(
                                    group,
                                    -1,
                                    UTL_ToolCellInfo::LABEL,
                                    UTL_ToolCellInfo::PARAM_GROUP_LABEL,
                                    UUT_BLOCK_CLASS_NAME,
                                    BLOCK_GROUP_LABEL
                                )
                );
            }
            else
            {
                cellInfoMatrix.AddCellInfo(firstNewRow+i, 0, blankCell);
            }
        }

        // add columns for each parameter in the group that's displayed
        // Column 0 which has the group label was done in the loop above
        int col = 0;

        columnMapGroupParamIndex[group][col] = -1;  // for group param label

        for (int p = 0; p < numParamsInGroup; p++)
        {
            // get the actual param index from the group
            int pIndex = mid->GetGroupParamIndex(group, p);

            // update the blank cell info with this param index -- this is so
            // GetParamGroupIndex can associate even blank cells with the group they are in
            blankCell.SetCellId1(pIndex);

            // see if we are suppose to display this parameter
            if (!paramDisplayIf[pIndex].IsNull() &&  !paramDisplayIf[pIndex]->DisplayParam())
            continue;
            
            // we are displaying this parameter -- increment the column
            col++;

            // all the cells are part of the param group - so start with that set
            UTL_ToolCellInfo::CellAttributes cellAttr = UTL_ToolCellInfo::IS_PARAM_GROUP_CELL;
            UTL_MidData::ParamDirection paramDir = execObject->GetParamDirection(pIndex);
            int attrWithDirection;
            switch (paramDir)
            {
                case UTL_MidData::INPUT:
                    attrWithDirection = cellAttr | UTL_ToolCellInfo::INPUT_VALUE;
                    cellAttr = (UTL_ToolCellInfo::CellAttributes)attrWithDirection;
                break;
                case UTL_MidData::OUTPUT:
                    attrWithDirection = cellAttr | UTL_ToolCellInfo::OUTPUT_VALUE;
                    cellAttr = (UTL_ToolCellInfo::CellAttributes)attrWithDirection;
                break;
            }

            // used for ArrayOf boundaries in two places below -- for arg label and for data
            int groupIndex = -1;
            int indexInGroup = -1;
            int beginIndex = -1;
            int endIndex = -1;
            int attrWithTopEdge, attrWithBottomEdge, attrWithLeftEdge, attrWithRightEdge;

            // Special for tagname
            UTL_ToolCellInfo::CellAttributes cellAttrNextToTag;
            UTL_ToolCellInfo::CellAttributes labelAttrNextToTag;
            UTL_ToolCellInfo::CellAttributes labelAttr;

            labelAttr = cellAttr;

            bool isArray = execObject->ParamIsArray(pIndex);
            int arrLen = -1;

            // If is arrayof, build the cellattribute left/right, top/bottom border
            if (isArray)
            {
                arrLen = execObject->GetParamArrayLen(pIndex);
                // make sure there is atleast one empty cell for arrayof is created
                arrLen += 1;  // make sure there is alway one extra blank row

                // fill out the array specific cell attributes
                int attrWithArrayOf = cellAttr |  UTL_ToolCellInfo::ARRAY_OF_ELEMENT;
                cellAttr = (UTL_ToolCellInfo::CellAttributes)attrWithArrayOf;
                cellAttrNextToTag = cellAttr;
                labelAttrNextToTag = cellAttr;
            
                FindArrayOfGroupBoundaries(pIndex, groupIndex, indexInGroup,
                                        beginIndex, endIndex);

                // Build left border if it is first param in array of group
                if (indexInGroup == beginIndex)
                {
                    // The cells for the first column in the ArrayOf group are the left edge
                    attrWithLeftEdge = cellAttr | UTL_ToolCellInfo::HAS_LEFT_EDGE;
                    cellAttr = (UTL_ToolCellInfo::CellAttributes)attrWithLeftEdge;
                }

                // Build right border for the last param in array of group
                if ( indexInGroup == endIndex )
                {
                    // Check if this is the only arg in the group then RIGH_EDGE should be for nextTotag
                    if ( showTagName && (indexInGroup == beginIndex) )
                    {
                        attrWithRightEdge = cellAttrNextToTag | UTL_ToolCellInfo::HAS_RIGHT_EDGE;
                        cellAttrNextToTag = (UTL_ToolCellInfo::CellAttributes)attrWithRightEdge;
                    }
                    else
                    {
                        // The cells for the last column in the ArrayOf group are the right edge
                        attrWithRightEdge = cellAttr | UTL_ToolCellInfo::HAS_RIGHT_EDGE;
                        cellAttr = (UTL_ToolCellInfo::CellAttributes)attrWithRightEdge;
                    }
                }
                labelAttr = cellAttr;

                // The label cell for ArrayOf needs the top edge attribute turned on
                attrWithTopEdge = labelAttr | UTL_ToolCellInfo::HAS_TOP_EDGE;
                labelAttr = (UTL_ToolCellInfo::CellAttributes)attrWithTopEdge;
                if (showTagName)
                {
                    // Build and create column cells of tag name
                    labelAttrNextToTag = (UTL_ToolCellInfo::CellAttributes)(labelAttrNextToTag | UTL_ToolCellInfo::HAS_TOP_EDGE);
                    if ((indexInGroup == beginIndex) && (indexInGroup == endIndex))
                        labelAttrNextToTag = (UTL_ToolCellInfo::CellAttributes)(labelAttrNextToTag | UTL_ToolCellInfo::HAS_RIGHT_EDGE);
                
                    // Now create the label cell for tagname based on above attributes
                    if (indexInGroup == beginIndex)
                    {
                        cellInfoMatrix.AddCellInfo(firstNewRow, col,
                                            UTL_ToolCellInfo(pIndex,
                                            -1,
                                            UTL_ToolCellInfo::LABEL,
                                            labelAttr,
                                            UUT_BLOCK_CLASS_NAME,
                                            BLOCK_ARRAYOF_TAG_LABEL
                                            )
                        );

                        // then draw the tag name column first
                        for (int row = 0; row < numDataRows; row++)
                        {
                            if (row < arrLen)
                            {
                                // The (row < arrLen) is needed because numDataRows is the max for this
                                // parameter group, but this particular array group could have fewer rows.
                                // for arrLen = 1 or row =0 and row is the last item in arrayof, we need to
                                // build the bottom attributes
                                if (row == arrLen - 1)
                                {
                                    // add bottom edge attribute
                                    attrWithBottomEdge = cellAttr | UTL_ToolCellInfo::HAS_BOTTOM_EDGE;
                                    cellAttr = (UTL_ToolCellInfo::CellAttributes)attrWithBottomEdge;
                                }
                                // fill out the array specific cell attributes
                                int attrWithArrayOf = cellAttr |  UTL_ToolCellInfo::ARRAY_OF_ELEMENT;
                                cellAttr = (UTL_ToolCellInfo::CellAttributes)attrWithArrayOf;

                                // add INHERITED attribute if needed
                                if (!IsArrayOfArgLocal(pIndex))
                                    cellAttr = (UTL_ToolCellInfo::CellAttributes)(cellAttr | UTL_ToolCellInfo::IS_INHERITED);

                                // Only want to add breakpoints for ArrayOfs that are contained in SureTest Methods
                                if (GetIsSureTest())
                                {
                                    // Add SureTest breakpoint for eligible rows with the exception of the last "Empty Row"
                                    UTL_BaseMid* midPtr = GetExecObject();
                                    if (IsBreakpointAvailable(UUT_Block::Section::Exec, row) && row != (arrLen - ((midPtr && midPtr->ParamHasExtraRow(pIndex)) ? 1 : 0)))
                                        cellAttr = (UTL_ToolCellInfo::CellAttributes)(cellAttr | UTL_ToolCellInfo::SURE_TEST_BREAKPOINT);
                                    else if (cellAttr & UTL_ToolCellInfo::SURE_TEST_BREAKPOINT)
                                    {
                                        // negate SURE_TEST_BREAKPOINT since cellAttr is not reinstantiated for every cell
                                        cellAttr = (UTL_ToolCellInfo::CellAttributes)(cellAttr ^ UTL_ToolCellInfo::SURE_TEST_BREAKPOINT);
                                    }
                                }

                                // Create array of element tagname cell
                                cellInfoMatrix.AddCellInfo(firstNewRow+row+1, col,
                                                UTL_ToolCellInfo(
                                                    pIndex,
                                                    row, 
                                                    UTL_ToolCellInfo::STRING,
                                                    cellAttr, 
                                                    UUT_BLOCK_CLASS_NAME,
                                                    BLOCK_ARRAYOF_TAGNAME_CELL
                                                )
                                );

                            }
                            else
                            {
                                // fill with empty cells
                                cellInfoMatrix.AddCellInfo(firstNewRow+row+1, col, blankCell);
                            }
                        }
                        // arg number for tag name column
                        columnMapGroupParamIndex[group][col] = p;  
                        col++;
                        labelAttr = labelAttrNextToTag;
                        cellAttr = cellAttrNextToTag;
                    }
                }
            }
            // Create the label cell for param
            cellInfoMatrix.AddCellInfo(firstNewRow, col,
                                    UTL_ToolCellInfo(
                                        pIndex,
                                        -1,
                                        UTL_ToolCellInfo::LABEL,
                                        labelAttr,
                                        UUT_BLOCK_CLASS_NAME,
                                        BLOCK_EXEC_OBJ_ARG_LABEL
                                    )
            );

            columnMapGroupParamIndex[group][col] = p;

            // add PARAM_CHECK_FAILED if needed -- setting this here will color all the
            // cells in and ArrayOf
            // if this is an ArrayOf and the row index has been set then only that cell
            // is highlighted
            if (pIndex == failParamIndex && (!isArray || failParamIndexRow < 0))
                cellAttr = (UTL_ToolCellInfo::CellAttributes)(cellAttr | UTL_ToolCellInfo::PARAM_CHECK_FAILED);

            // Create element's cell (whether it is array of or just an expr
            for (int row = 0; row < numDataRows; row++)
            {
                if (isArray && (row < arrLen))
                {
                    // The (row < arrLen) is needed because numDataRows is the max for this
                    // parameter group, but this particular array group could have fewer rows.
                    // for arrLen = 1 or row =0 and row is the last item in arrayof, we need to
                    // build the bottom attributes
                    if (row == arrLen - 1)
                    {
                        // add bottom edge attribute
                        attrWithBottomEdge = cellAttr | UTL_ToolCellInfo::HAS_BOTTOM_EDGE;
                        cellAttr = (UTL_ToolCellInfo::CellAttributes)attrWithBottomEdge;
                    }

                    // add INHERITED attribute if needed
                    Expr *expr = execObject->GetParam(pIndex, row);
                    if (expr != NULL  &&  !expr->IsValueLocal())
                        cellAttr = (UTL_ToolCellInfo::CellAttributes)(cellAttr | UTL_ToolCellInfo::IS_INHERITED);

                    // add PARAM_CHECK_FAILED if needed
                    if (pIndex == failParamIndex)
                    {
                        if(failParamIndexRow == row) 
                        cellAttr = (UTL_ToolCellInfo::CellAttributes)(cellAttr | UTL_ToolCellInfo::PARAM_CHECK_FAILED);
                        else if (failParamIndexRow != -1  &&  row > failParamIndexRow)
                        // I understand why I have to do this but I don't understand why
                        // this isn't an issue for any of the other attributes while in
                        // this array loop. But if I don't clear this then everything
                        // after the failing row also has the attribute set.
                        cellAttr = (UTL_ToolCellInfo::CellAttributes)(cellAttr & ~UTL_ToolCellInfo::PARAM_CHECK_FAILED);;
                    }

                    // Create array of element cell for this param
                    cellInfoMatrix.AddCellInfo(firstNewRow+row+1, col, 
                                            UTL_ToolCellInfo(pIndex, row, 
                                                                UTL_ToolCellInfo::EXPR, 
                                                                cellAttr, 
                                                                UUT_BLOCK_CLASS_NAME,
                                                                BLOCK_EXEC_OBJ_ARRAY_OF_CELL));
                }
                else
                {
                    if (row == 0) 
                    {
                        // add INHERITED attribute if needed
                        Expr *expr = execObject->GetParam(pIndex);
                        if (expr != NULL  &&  !expr->IsValueLocal())
                            cellAttr = (UTL_ToolCellInfo::CellAttributes)(cellAttr | UTL_ToolCellInfo::IS_INHERITED);

                        cellInfoMatrix.AddCellInfo(firstNewRow+row+1, col, 
                                            UTL_ToolCellInfo(
                                                pIndex,
                                                -1,
                                                UTL_ToolCellInfo::EXPR,
                                                cellAttr,
                                                UUT_BLOCK_CLASS_NAME,
                                                BLOCK_EXEC_OBJ_ARG_CELL
                                            )
                        );
                    }
                    else
                        cellInfoMatrix.AddCellInfo(firstNewRow+row+1, col, blankCell);
                }
            }
        } // end param loops
    } // end group loops
}


//------------------------------------------------------------------------------
// This function will create a unique block title by appending "Block" with its
// block order number.
// It first start out with current blk order, then check if this blk name already
// exist, if so, it will increment blk# and check again till nothing is found
// If fromName is not NULL, uses that instead of "Block"
EV_String UUT_Block::CreateUniqueBlockName(const char *fromName)
{
  EV_String tempTitle("Block");
  bool found = false;
  int numToAppend = (blockNumber == InvalidBlockNumber) ? 1 :  blockNumber+1; 

  bool goodName = true;
  bool duplicateName = false;
  if (fromName != NULL  &&  *fromName != '\0') {

    tempTitle = fromName;

    numToAppend = 1;      // for names other than the default, always start at 1

    // see if the name is already exists
    UUT_Block *otherBlock = parent->GetBlock(fromName);
    if (otherBlock != NULL)
      // the name already exists which means it has to conform to the rules
      // so we don't need to do the check below
      duplicateName = true;
    else {
      // Make sure the name conforms to the rule that it must consist of only letters,
      // digits and underscores, and it must begin with a letter. Remove any leading
      // invalid characters, and replace any internal or trailing invalid characters
      // with underscores. 
      int len = strlen(fromName);
      int firstGoodChar = -1;
      for (int i = 0; i < len; i++) {
        bool goodChar = false;
        if (i == 0) {
          if (isalpha(fromName[i]))
            goodChar = true;
        }
        else if (isalnum(fromName[i])  ||  fromName[i] == '_')
          goodChar = true;
        
        if (!goodChar) {
          goodName = false;
          if (i > 0)
            tempTitle.replace(i, '_');
        }
        else if (firstGoodChar == -1) 
          firstGoodChar = i;
      }
      if (firstGoodChar != 0)
        tempTitle.removeHead(firstGoodChar + 1);
      
      // see if the name is already unique
      UUT_Block *otherBlock = parent->GetBlock(tempTitle.getString());
      if (otherBlock == NULL)
        found = true;
    }
  }

  int tempLen = tempTitle.length();
  while (!found) {
    EV_String digit;
    digit.sprintf("%d", numToAppend++);
    if (tempTitle.length() == tempLen)
      tempTitle.concat(digit);
    else 
      tempTitle.replace(tempLen, digit);
    
     UUT_Block *block = parent->GetBlock(tempTitle.getString());

     // If the name does not exist we have found a good name
     // Note that I removed the comparison to the original name from here and put it
     // in SetTitle so it does not call this at all for that case.
     if (block == NULL)
         found = true;
  }

  // if we were given a bad name or a duplicate name, inform the user
  if (duplicateName || !goodName) {
    EV_String msg("Error in Block Name:\n");
    if (duplicateName) {
      msg.concatSprintf("There is already a block named %s in the test named %s.\n",
                        fromName, parent->GetDisplayName());
      msg.concatSprintf("Block names within the same test must be unique.\n");
    }
    else { // bad name
      msg.concatSprintf("%s is an invalid block name. \n%s\n%s\n", fromName,
                        "Block names must contain only letters, digits",
                        "and underscores, and must begin with a letter.");
    }
    msg.concatSprintf("Block has been named %s.", tempTitle.getString());

    tr_error_handler(EVERROR, TEST_TOOL, ERR_TR, "ERROR_1_STR", 0,
                     __FILE__, __LINE__, msg.getString());
  }

  return tempTitle;
}


//------------------------------------------------------------------------------
// The UUT_Block constructors are here so that it can pass in the static matrix
// defined above to the cellInfoMatrix
UUT_Block::UUT_Block(UTL_UTest &parentTest, bool isDummyBlock)
  : BaseStatusObj(EV_UTEST_BLOCK),
    parent(parentTest),
    title(),
    blockNumber(InvalidBlockNumber),
    isOpen(true),
    wrapArgs(false),
    builtInArgs(this),
    cellInfoMatrix(staticCellInfoMatrix),
    matrixCreationInProgress(false),
    execObject(),
    resultsProcessing(BASE_SHARED_SHMINFO),
    paramGroupLabels(BASE_SHARED_SHMINFO),
    paramDisplayIf(BASE_SHARED_SHMINFO),
    columnMapGroupParamIndex(BASE_SHARED_SHMINFO),
    execObjectName(),
    BlockBPSet(),
    arrayOfArgIsLocal(BASE_SHARED_SHMINFO, -1),
    execData(NULL),
    needsToExecute(true),
    failParamIndex(-1),
    failParamIndexRow(-1),
    charResultEnableNames(BASE_SHARED_SHMINFO),
    charResultEnables(BASE_SHARED_SHMINFO, 0),
    isDeviceSetupLocal(true),
    isExitLocal(true),
    deviceSetup(),
    exitSetup(),
    deviceSetupGroupIds(BASE_SHARED_SHMINFO, 0),
    deviceSetupVisualInfo(BASE_SHARED_SHMINFO),
    deviceSetupCollapseHandler(BASE_SHARED_SHMINFO),
    deviceExitVisualInfo(BASE_SHARED_SHMINFO),
    deviceExitCollapseHandler(BASE_SHARED_SHMINFO),
    UserPrivacy(stgcore::Privacy::Inherit),
    DerivedPrivacy(stgcore::Privacy::Inherit),
    singleStepBreakpointEnables(BASE_TYPED_SHMINFO, -1),
    singleStepBreakpointRows(BASE_TYPED_SHMINFO, -1),
    cacheSetupEnabledBreakpoints(BASE_SHARED_SHMINFO),
    cacheExitEnabledBreakpoints(BASE_SHARED_SHMINFO),
    nextResultsProcessingTagIndex(0),
    nextExecuteRowTagIndex(0)
{
    // By default, the block title will be empty, We will generate a title
    // for it after it's assigned with a block number -- This will be done
    // in InsertBlock()

    UTL_UTest* utest = (UTL_UTest*)GetParent();
    BlockBPSet  = new(BASE_SHARED_SHMINFO) UTL_BreakpointSet(utest, this);
    AddAncestor(&parentTest);
    doExitBpProgagation = false;
    doSetupBpProgagation = false;
    showTagName = (!GetIsSureTest() ? parent->GetShowTagName() : true);
}

//
// 11/2012, diana - this is who calls this and what values they pass for the flags
// that were added for inheritance support.  The E in front means it is passed in
// explicitly, the D means it comes in as the default.
//   1. UTL_UTest copy ctor when being cloned
//        E  inherit = false
//        E  maintainInheritance = true
//        D  doExecObjPropagation = true     
//            doExecObjPropagation meaningless in this case, no one inherits this yet
//            this is also the case for some of the other contexts below
//   2. UTL_UTestBlockClipboard for block copy
//        D  inherit = false
//        D  maintainInheritance = false
//        D  doExecObjPropagation = true     definitely needed for this case
//   3. UTL_UTest::Inherit__vtl
//        E  inherit = true
//        D  maintainInheritance = false
//        D  doExecObjPropagation = true     
//   4. UTL_UTest::InsertBlock
//      if called for inheritance propagation
//        E  inherit = true
//        E  maintainInheritance = true 
//        E  doExecObjPropagation = false
//      if called for paste lock
//        E  inherit = false
//        E  maintainInheritance = true 
//        E  doExecObjPropagation = false
//
UUT_Block::UUT_Block(const UUT_Block &other, UTL_UTest &parentTest, int blockNum, 
                     const char *newTitle, bool inherit, bool maintainInheritance,
                     bool doExecObjPropagation)
  : BaseStatusObj(EV_UTEST_BLOCK),
    parent(parentTest),
//  title(other.title.GetString(), BASE_SHARED_SHMINFO),
    blockNumber(blockNum),
    isOpen(true),
    wrapArgs(other.wrapArgs),
    builtInArgs(this),
    cellInfoMatrix(staticCellInfoMatrix),
    matrixCreationInProgress(false),
    execObject(),
    resultsProcessing(BASE_SHARED_SHMINFO),
    paramGroupLabels(BASE_SHARED_SHMINFO),
    paramDisplayIf(BASE_SHARED_SHMINFO),
    columnMapGroupParamIndex(BASE_SHARED_SHMINFO),
    execObjectName(),
    BlockBPSet(),
    arrayOfArgIsLocal(BASE_SHARED_SHMINFO, -1),
    execData(NULL),
    needsToExecute(true),
    failParamIndex(other.failParamIndex),
    failParamIndexRow(other.failParamIndexRow),
    charResultEnableNames(other.charResultEnableNames, BASE_SHARED_SHMINFO),
    charResultEnables(other.charResultEnables, BASE_SHARED_SHMINFO),
    deviceSetup(),
    isDeviceSetupLocal(false),
    exitSetup(),
    isExitLocal(false),
    deviceSetupGroupIds(BASE_SHARED_SHMINFO, 0),
    deviceSetupVisualInfo(BASE_SHARED_SHMINFO),
    deviceSetupCollapseHandler(BASE_SHARED_SHMINFO),
    deviceExitVisualInfo(BASE_SHARED_SHMINFO),
    deviceExitCollapseHandler(BASE_SHARED_SHMINFO),
    UserPrivacy(other.UserPrivacy),
    DerivedPrivacy(other.DerivedPrivacy),
    singleStepBreakpointEnables(BASE_TYPED_SHMINFO, -1),
    singleStepBreakpointRows(BASE_TYPED_SHMINFO, -1),
    cacheSetupEnabledBreakpoints(BASE_SHARED_SHMINFO),
    cacheExitEnabledBreakpoints(BASE_SHARED_SHMINFO),
    nextResultsProcessingTagIndex(0),
    nextExecuteRowTagIndex(0)
{
  // if this is inheritance and a newTitle was passed in, ignore it
  if (!inherit  &&  newTitle != NULL  &&  *newTitle != '\0' ) 
    title.SetString(newTitle, BASE_SHARED_SHMINFO);
  else
    title.SetString(other.title.GetString(), BASE_SHARED_SHMINFO);

  if (!other.execObject.IsNull()) {
    UTL_TMBaseExec *otherExec = other.execObject.dref();
    UTL_BaseMid *mid = otherExec->GetMid();

    // put the mid and fill out the display-if 
    PutExecObject(*mid, false, false, false, doExecObjPropagation);

    // inherit/copy the params 
    if (inherit)
      execObject->Inherit(*otherExec);
    else
      // the "false" tells CopyParams that this is not for mid replacement
      execObject->CopyParams(*otherExec, false, maintainInheritance);

    // set all the entries in arrayOfArgIsLocal to false if inheriting, trueotherwise
    // note that this has an entry for every arg because it is indexed with the arg
    // index, but only the entries for the array-of args are meaningful 
    int numArgs = GetNumArgs();
    arrayOfArgIsLocal.PreSize(numArgs - 1);
    for (int i = 0; i < numArgs; i++)
      arrayOfArgIsLocal[i] = !inherit;
 }


  // I have to do this after I put the exec object in case Value or Result in the
  // block being copied have been changed by the user
  if (inherit)
    builtInArgs.Inherit(other.builtInArgs);
  else
    builtInArgs = other.builtInArgs;
  builtInArgs.DoInheritanceBookeepingAfterClone(other.builtInArgs);

  UTL_UTest* utest = (UTL_UTest*)GetParent();
  BlockBPSet = new(BASE_SHARED_SHMINFO) UTL_BreakpointSet(utest, this);
  UTL_BreakpointSet* bpset = GetBlockBreakpointSet();
  UUT_Block &nc_other = (UUT_Block &) other;
  UTL_BreakpointSet* other_bpset = nc_other.GetBlockBreakpointSet();
  bpset->AddBreakpointSet(*other_bpset, true);

  // if we aren't inheriting copy the other device setup, if we are just reference it
  auto otherDeviceSetup = other.GetDeviceSetup();
  if (otherDeviceSetup)
  {
    auto copyOfDeviceSetup = (inherit) ? otherDeviceSetup : new(BASE_SHMINFO) UNO_DeviceSetup(*otherDeviceSetup);
    SetDeviceSetup(copyOfDeviceSetup, inherit);
  }
  auto otherExitSetup = other.GetExit();
  if (otherExitSetup)
  {
    auto copyOfExitSetup = (inherit) ? otherExitSetup : new(BASE_SHMINFO) UNO_DeviceSetup(*otherExitSetup);
    SetExit(copyOfExitSetup, inherit);
  }

  int num = other.GetNumResultsProcessing();
  for (int idx = 0; idx < num; ++idx)
  {
      auto otherRsltProc = other.GetResultsProcessing(idx);
      if (otherRsltProc)
      {
          resultsProcessing[idx] = new(BASE_SHARED_SHMINFO) UUT_ResultsProcessing(*otherRsltProc, *this, nullptr, inherit, maintainInheritance, doExecObjPropagation);
      }
  }
  AddAncestor(&parentTest);
  doExitBpProgagation = false;
  doSetupBpProgagation = false;
  showTagName = (!GetIsSureTest() ? parent->GetShowTagName() : true);
}


UUT_Block* UUT_Block::MakeDummyBlock(UTL_UTest &parent)
{
    UUT_Block *dummyBlock = new(BASE_SHARED_SHMINFO) UUT_Block(parent, true);

    // Just clear everything in the Dummy Test Block and re-insert the Test Block Header
    dummyBlock->cellInfoMatrix.Clear(0);
    dummyBlock->cellInfoMatrix.InsertRow(0, staticCellInfoMatrix[0]);
    return dummyBlock;
}

void UUT_Block::SetShowTagName(bool showName)
{
    if (!GetIsSureTest())
        showTagName = showName;
    else
        showTagName = true; // Sure Tests will always show Tag Name

    if (HasCellMatrix()) 
        ReCreateCellMatrix();
}


////////////////////////////////////////////////////////////////////////////////
//
//  UTL_UTest TestTool API
//
////////////////////////////////////////////////////////////////////////////////

//------------------------------------------------------------------------------
void UTL_UTest::SetShowTagName(bool showName)
{
    if (showTagName != showName)
    {
        showTagName   = showName;
        int numBlocks = GetNumBlocks();
        for (int b = 0; b < numBlocks; b++)
            blocks[b]->SetShowTagName(showTagName);
    }
    DoInterToolNotify(STRUCTURE_CHANGED);
}

void UTL_UTest::Open(int blockNum)
{
  UUT_Block *block = GetBlock(blockNum);
  if (block != NULL)
    block->Open();
}


void UTL_UTest::Close(int blockNum) 
{
  UUT_Block *block = GetBlock(blockNum);
  if (block != NULL)
    block->Close();
}


bool UTL_UTest::IsOpen(int blockNum) const
{
  bool isOpen = false;
  UUT_Block *block = GetBlock(blockNum);
  if (block != NULL)
    isOpen = block->IsOpen();
  return isOpen;
}                                           


void UTL_UTest::TurnWrappingOn(int blockNum)
{
  UUT_Block *block = GetBlock(blockNum);
  if (block != NULL)
    block->TurnWrappingOn();
}


void UTL_UTest::TurnWrappingOff(int blockNum)
{
  UUT_Block *block = GetBlock(blockNum);
  if (block != NULL)
    block->TurnWrappingOff();
}


bool UTL_UTest::WrappingIsOn(int blockNum) const
{
  bool isOn = false;
  UUT_Block *block = GetBlock(blockNum);
  if (block != NULL)
    isOn = block->WrappingIsOn();
  return isOn;
}


int UTL_UTest::GetNumCellRows(int blockNum) const
{
  int numRows = 0;

  UUT_Block *block = GetBlock(blockNum);
  if (block != NULL)
    numRows = block->GetNumCellRows();

  return numRows;
}


int UTL_UTest::GetNumCellCols(int blockNum, int rowNum) const
{
  int numCols = 0;

  UUT_Block *block = GetBlock(blockNum);
  if (block != NULL)
    numCols = block->GetNumCellCols(rowNum);
  
  return numCols;
}


int UTL_UTest::GetMaxNumCellCols(int blockNum) const
{
  int maxCols = 0;
  UUT_Block *block = GetBlock(blockNum);
  if (block != NULL)
    maxCols = block->GetMaxNumCellCols();

  return maxCols;
}


UTL_ToolCellData UTL_UTest::GetCellData(int blockNum, int row, int col)
{
  UUT_Block *block = GetBlock(blockNum);
  if (block != NULL)
    return block->GetCellData(row, col);

  return UTL_ToolCellData(this, NULL);
}


bool UTL_UTest::SetCellValue(int blockNum, int row, int col, const char *newValue,
                             EVO_FlowNode *flowNodeContext)
{
  bool status = false;
  auto breakpointHelper = std::unique_ptr<ActiveBreakPointHelper>(new ActiveBreakPointHelper());
  
  UUT_Block *block = GetBlock(blockNum);
  if (block != NULL)
  {
    // Only allow edits in SureTest blocks
    if (breakpointHelper->isStopped && !block->GetIsSureTest())
        return false;
    status = block->SetCellValue(row, col, newValue, flowNodeContext);
  }

  return status;
}

void UTL_UTest::SureTestExpandEnabledBreakpoints()
{
    auto breakpointHelper = std::unique_ptr<ActiveBreakPointHelper>(new ActiveBreakPointHelper());
    if (!GetDisplayName() || (GetDisplayName() != breakpointHelper->testGroupName))
        return;

    auto block = GetBlock(breakpointHelper->blockNumber);
    if (block == nullptr || !block->GetIsSureTest()) // if nullptr or block contains a NON SureTest Method, return
        return;

    bool intertoolNotifyNeeded = block->FindAndExpandEnabledSureTestBreakpoints(breakpointHelper.get());
    if (intertoolNotifyNeeded)
        DoInterToolNotify(UTL_UTest::STRUCTURE_CHANGED);
}

bool UTL_UTest::AddDeviceSetupRow(int blockNum, int row, int col, bool appendRow, bool suppressMatrixRecreation)
{
    bool status = false;

    try
    {
        SuppressMatrixRecreation(suppressMatrixRecreation);
        UUT_Block* block = GetBlock(blockNum);
        if (block != nullptr)
            status = block->AddDeviceSetupRow(row, col, appendRow);

        SuppressMatrixRecreation(false);
    }
    catch (std::exception& ex)
    {
        // if exception occurs, be sure to reset the matrix recreation to its default value
        // and rethrow the original exception
        SuppressMatrixRecreation(false);
        throw;
    }

    return status;
}

bool UTL_UTest::DeleteDeviceSetupRow(int blockNum, int row, int col)
{
    bool status = false;

    UUT_Block* block = GetBlock(blockNum);
    if (block != nullptr)
        status = block->DeleteDeviceSetupRow(row, col);

    return status;
}

bool UTL_UTest::AddResultsProcessingRow(int blockNum, int row, int col, bool appendRow, const char * inputValue, bool forInheritancePropagation)
{
    bool rval = false;

    UUT_Block* block = GetBlock(blockNum);
    if (block != nullptr)
        rval = block->AddResultsProcessingRow(row, col, appendRow, inputValue);

    // If we were not called to propagate inheritance, then inserting a block requires
    // making all blocks local in an inherited test 
    if (!forInheritancePropagation) 
        MakeAllInheritedBlocksLocal();

    return rval;
}

bool UTL_UTest::DeleteResultsProcessingRow(int blockNum, int row, int col, bool forInheritancePropagation)
{
    bool status = false;

    UUT_Block* block = GetBlock(blockNum);
    if (block != nullptr)
        status = block->DeleteResultsProcessingRow(row, col);

    // If we were not called to propagate inheritance, then inserting a block requires
    // making all blocks local in an inherited test 
    if (!forInheritancePropagation) 
        MakeAllInheritedBlocksLocal();

    return status;
}

void UTL_UTest::DisableAllSureTestBreakpoints()
{
    int numBlocks = GetNumBlocks(false);
    for (int ii = 0; ii < numBlocks; ++ii)
    {
        UUT_Block* blockObject = GetBlock(ii);
        if (!blockObject || blockObject->GetIsSureTest() == false)
            continue;

        blockObject->DisableAllSureTestBreakpoints();
    }
}

bool UTL_UTest::CallReExecuteBlock(int blockNumber)
{
    return ExecuteBlock(blockNumber);
}

bool UTL_UTest::CellExecuteSetup(int blockNum, int row, int col)
{
    bool status = false;

    UUT_Block* block = GetBlock(blockNum);
    status = EV_Command(EXEC_OBJECT, block->GetDeviceSetup());

    return status;
}

bool UTL_UTest::CellExecuteRow(int blockNum, int row, int col)
{
    bool status = false;

    UUT_Block* block = GetBlock(blockNum);
    const UTL_ToolCellInfo *cellInfo = (block) ? block->cellInfoMatrix.GetCellInfo(row, col) : nullptr;
    if (!cellInfo)
        return status;

    UUT_Block::Section sectionEnum;
    int section = block->GetCurrentSection(cellInfo);
    if (section == -1)
        return status;
    sectionEnum = static_cast<UUT_Block::Section>(section);

    int sectionIndex = block->GetCurrentSectionIndex(cellInfo, sectionEnum);

    // No index found, just return
    if (sectionIndex == -1)
        return status;
 
    if (sectionEnum == UUT_Block::Section::Exec)
        status = ExecuteRow(blockNum, sectionIndex);
    else if (sectionEnum == UUT_Block::Section::ResultsProcessing)
        status = ExecuteResultsProcessingRow(blockNum, sectionIndex);
    
    return status;
}

bool UTL_UTest::CellDebugExecuteRow(int blockNum, int row, int col, bool debugAndExecute)
{
    bool status = false;

    UUT_Block* block = GetBlock(blockNum);
    const UTL_ToolCellInfo *cellInfo = (block) ? block->cellInfoMatrix.GetCellInfo(row, col) : nullptr;
    if (!cellInfo)
        return status;

    UUT_Block::Section sectionEnum;
    int section = block->GetCurrentSection(cellInfo);
    if (section == -1)
        return status;

    sectionEnum = static_cast<UUT_Block::Section>(section);
    if (sectionEnum != UUT_Block::Section::Exec)
        return status;

    int sectionIndex = block->GetCurrentSectionIndex(cellInfo, sectionEnum);

    // No index found, just return
    if (sectionIndex == -1)
        return status;
 
    status = DebugAndExecuteRow(blockNum, sectionIndex, debugAndExecute);

    return status;
}

UTL::StringS UTL_UTest::CellDisplayValue(int blockNum, int row, int col)
{
    UTL::StringS status = "";

    UUT_Block* block = GetBlock(blockNum);
    const UTL_ToolCellInfo *cellInfo = (block) ? block->cellInfoMatrix.GetCellInfo(row, col) : nullptr;
    if (!cellInfo)
        return status;

    UUT_Block::Section sectionEnum;
    int section = block->GetCurrentSection(cellInfo);
    if (section == -1)
        return status;

    sectionEnum = static_cast<UUT_Block::Section>(section);
    if (sectionEnum != UUT_Block::Section::Exec)
        return status;

    int sectionIndex = block->GetCurrentSectionIndex(cellInfo, sectionEnum);
    // No index found, just return
    if (sectionIndex == -1)
        return status;
    
    auto execObject = block->GetExecObjectForLoad();
    if (!execObject)
        return status;

    int argIndex = cellInfo->GetCellId1();
    status = DisplayValue(blockNum, sectionIndex, execObject->GetParamName(argIndex));
    
    return status;
}


bool UTL_UTest::InsertArrayOfElem(int blockNum, int row, int col, EVO_FlowNode* flowNodeContext)
{
  bool status = false;
  
  UUT_Block *block = GetBlock(blockNum);
  if (block != NULL)
    status = block->InsertArrayOfElem(row, col, flowNodeContext);

  return status;
}


bool UTL_UTest::AppendArrayOfElem(int blockNum, int row, int col, EVO_FlowNode* flowNodeContext)
{
  bool status = false;
  
  UUT_Block *block = GetBlock(blockNum);
  if (block != NULL)
    status = block->AppendArrayOfElem(row, col, flowNodeContext);

  return status;
}


bool UTL_UTest::DeleteArrayOfElem(int blockNum, int row, int col, EVO_FlowNode* flowNodeContext)
{
  bool status = false;
  
  UUT_Block *block = GetBlock(blockNum);
  if (block != NULL)
    status = block->DeleteArrayOfElem(row, col, flowNodeContext);

  return status;
}


int UTL_UTest::GetParamGroupIndex(int blockNum, int row, int col) const
{
  int groupIndex = -1;

  UUT_Block *block = GetBlock(blockNum);
  if (block != NULL)
    groupIndex = block->GetParamGroupIndex(row, col);

  return groupIndex;
}


int UTL_UTest::GetNumRowsInColForGroup(int blockNum, int row, int col) const
{
  int numRows = -1;
  UUT_Block *block = GetBlock(blockNum);
  if (block != NULL)
    numRows = block->GetNumRowsInColForGroup(row, col);

  return numRows;
}
