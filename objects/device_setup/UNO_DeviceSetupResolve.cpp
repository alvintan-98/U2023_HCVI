#include "UNO_DeviceSetupResolve.h"
#include "WriteDebugLog.h"
#include "TestProg.hxx"
#include "UTL_UTest.h"
#include "UNO_Shmoo.h"
// UTL_ModelInterface.h is included via UNO_DeviceSetup.h

using namespace DeviceSetupResolve;
using namespace stgcore;

extern bool LtxUnitTestProgram;

namespace {
#ifdef UNUSED_CODE
    void DeviceSetupRowError(std::string const& tagName, std::string const& fullName)
    {
        std::string errorMessage
            = std::string("Row '") + tagName
              + "' is NULL in '" + fullName + "'";
        UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, errorMessage.c_str());
    }
#endif

    void ResolveAdvisory(std::string const& message)
    {
        UTL_ReportError(UTL_ERR_GENERIC_ADVISORY,
                        message.c_str());
    }

    std::map<DeviceSetupLookup::TaskCategory, PerFlowNodeLoadFunction> taskCategoryLoadFunctions = {
        {DeviceSetupLookup::TaskCategory::PINLEVELS, UTL_DeviceSetup_PinLevels},
        {DeviceSetupLookup::TaskCategory::PINMODES, UTL_DeviceSetup_PinModes},
        {DeviceSetupLookup::TaskCategory::PATTERN, UTL_DeviceSetup_Pattern},
        {DeviceSetupLookup::TaskCategory::FORCEV, UTL_DeviceSetup_ForceV},
        {DeviceSetupLookup::TaskCategory::CBIT, UTL_DeviceSetup_CBit},
        {DeviceSetupLookup::TaskCategory::DELAY, UTL_DeviceSetup_Delay},
        {DeviceSetupLookup::TaskCategory::FUNCTION_CALL, UTL_DeviceSetup_FunctionCall},
    };

    std::map<DeviceSetupLookup::TaskCategory, std::string> taskCategoryLoadStrings = {
        {DeviceSetupLookup::TaskCategory::PINLEVELS, "UTL_DeviceSetup_PinLevels"},
        {DeviceSetupLookup::TaskCategory::PINMODES, "UTL_DeviceSetup_PinModes"},
        {DeviceSetupLookup::TaskCategory::PATTERN, "UTL_DeviceSetup_Pattern"},
        {DeviceSetupLookup::TaskCategory::FORCEV, "UTL_DeviceSetup_ForceV"},
        {DeviceSetupLookup::TaskCategory::CBIT, "UTL_DeviceSetup_CBit"},
        {DeviceSetupLookup::TaskCategory::DELAY, "UTL_DeviceSetup_Delay"},
        {DeviceSetupLookup::TaskCategory::FUNCTION_CALL, "UTL_DeviceSetup_FunctionCall"},
    };

    std::map<DeviceSetupLookup::TaskCategory, std::string> taskCategoryFriendlyStrings = {
        {DeviceSetupLookup::TaskCategory::PINLEVELS, "Logic Levels:"},
        {DeviceSetupLookup::TaskCategory::PINMODES, "Pin Modes:"},
        {DeviceSetupLookup::TaskCategory::PATTERN, "Patterns:"},
        {DeviceSetupLookup::TaskCategory::FORCEV, "Analog Levels:"},
        {DeviceSetupLookup::TaskCategory::CBIT, "CBits:"},
        {DeviceSetupLookup::TaskCategory::DELAY, "Delays:"},
        {DeviceSetupLookup::TaskCategory::FUNCTION_CALL, "Function Calls:"},
    };

    std::string GetFriendlyCategoryString(DeviceSetupLookup::TaskCategory enumCategory)
    {
        if (taskCategoryFriendlyStrings.count(enumCategory) > 0)
            return taskCategoryFriendlyStrings.at(enumCategory);
        return "Unknown";
    }

    bool TaskContainsPins(DeviceSetupLookup::TaskCategory enumCategory)
    {
        using namespace DeviceSetupLookup;
        if (enumCategory == TaskCategory::FUNCTION_CALL || enumCategory == TaskCategory::PATTERN || enumCategory == TaskCategory::DELAY)
            return false;

        return true;
    }

    void WriteDebugBlockRowInfo(std::shared_ptr<DeviceSetupResolve::PerFlowNodeRow> row, DeviceSetupLookup::TaskCategory enumCategory)
    {
        std::stringstream strm;
        strm << row->getTag() << ":";
        Expr const* expr = row->getValueExpr();
        if (TaskContainsPins(enumCategory))
        {
            UTL::PinML pins = row->getPins();
            if (!pins.ValidGroup() || !expr)
                return;

            strm << " " << row->getTaskName() << " on Pins: \"";
            std::string pinsString;
            {
                Expr pinsExpr;
                pinsExpr.SetOutputExpr();
                pinsExpr.Change("#");
                UTL::BasicVar const basicVarPins = pins;
                BasicVarToOutputExpr(basicVarPins, pinsExpr, true);
                pinsString = (pinsExpr.DisplayCell(ev_ExprDisplayMode::ev_ShowValue) ? pinsExpr.DisplayCell(ev_ExprDisplayMode::ev_ShowValue) : "UTL_VOID");
                strm << pinsString << "\"";
            }

            if (expr)
            {
                strm << ", at ";
                if (expr->IsStatusFlagSet(MULTI_VALUED))
                    strm << "(" << expr->FormatRange(EV_CURTP->GetActiveSites()) << ")";
                else
                    strm << expr->GetValue(NATURAL_FORMAT);
                strm <<  " (" << expr->DisplayCell(ev_ExprDisplayMode::ev_ShowExpr) << ")";
            }
        }
        else if (enumCategory == DeviceSetupLookup::TaskCategory::FUNCTION_CALL)
            strm << " Calling function: \"" << row->getValue() << "\"";
        else if (enumCategory == DeviceSetupLookup::TaskCategory::PATTERN)
        {
            const std::string taskName = row->getTaskName();
            if (taskName == "ExecutePattern") {
                strm << "Executing Pattern:" << row->getValue() << "\"";
                strm << " (" << (expr ? expr->DisplayCell(ev_ExprDisplayMode::ev_ShowExpr) : "") << ")";
            }
            if (taskName == "KeepAlivePattern") {
                strm << "Setting KeepAlive Pattern: PatName" << row->getValue() << "\"";
                strm << " (" << (expr ? expr->DisplayCell(ev_ExprDisplayMode::ev_ShowExpr) : "") << ")";
            }
            if (taskName == "HaltPattern") {
                strm << "Calling HaltPattern";
            }
        }
        else if (enumCategory == DeviceSetupLookup::TaskCategory::DELAY)
        {
            strm << " Delay " << row->getValue();
            strm << " (" << (expr ? expr->DisplayCell(ev_ExprDisplayMode::ev_ShowExpr) : "") << ")";
        }

        DebugLog::WriteDebugLog(strm.str(), DebugLog::IndentionLevel::Indent3);
    }

    void WriteDebugBlockInfo(PerFlowNodeBlock const& flowNodeBlock)
    {
        const std::vector<PerFlowNodeRowPtr>& rows = flowNodeBlock.getPerFlowNodeRows();
        if (rows.size() == 0)
            return;

        DeviceSetupLookup::TaskCategory enumCategory = rows[0]->getCategory();
        if (DebugLog::WriteDebugLog(GetFriendlyCategoryString(enumCategory), DebugLog::IndentionLevel::Indent2) == false)
        {
            UTL_ReportWarning("Failed to write to Debug IO Stream");
            return;
        }
        for (auto const& row : rows)
        {
            if (!row)
                continue;
            WriteDebugBlockRowInfo(row, enumCategory);
        }
    }
}

std::map<std::string, UTL_DeviceSetupTaskEnum> DeviceSetupResolve::taskNameToTaskEnum = {
    {"Vih", UTL_DeviceSetupTaskEnum::Vih},
    {"Vil", UTL_DeviceSetupTaskEnum::Vil},
    {"Voh", UTL_DeviceSetupTaskEnum::Voh},
    {"Vol", UTL_DeviceSetupTaskEnum::Vol},
    {"Rlv", UTL_DeviceSetupTaskEnum::Rlv},
    {"Vref", UTL_DeviceSetupTaskEnum::Vref},
    {"Iol", UTL_DeviceSetupTaskEnum::Iol},
    {"Ioh", UTL_DeviceSetupTaskEnum::Ioh},
    {"DriveMode", UTL_DeviceSetupTaskEnum::DriveMode},
    {"CompareMode", UTL_DeviceSetupTaskEnum::CompareMode},
    {"LoadMode", UTL_DeviceSetupTaskEnum::LoadMode},
    {"DriveState", UTL_DeviceSetupTaskEnum::DriveState},
    {"KeepAlivePattern", UTL_DeviceSetupTaskEnum::KeepAlivePattern},
    {"ExecutePattern", UTL_DeviceSetupTaskEnum::ExecutePattern},
    {"HaltPattern", UTL_DeviceSetupTaskEnum::HaltPattern},
    {"SetVoltage",   UTL_DeviceSetupTaskEnum::SetVoltage},
    {"MaxExpectedVoltage", UTL_DeviceSetupTaskEnum::MaxExpectedVoltage},
    {"SetCurrent",  UTL_DeviceSetupTaskEnum::SetCurrent},
    {"MaxExpectedCurrent", UTL_DeviceSetupTaskEnum::MaxExpectedCurrent},
    {"CBit", UTL_DeviceSetupTaskEnum::CBit},
    {"Delay", UTL_DeviceSetupTaskEnum::Delay},
    {"MaxAllowedCurrent", UTL_DeviceSetupTaskEnum::MaxAllowedCurrent},
    {"MinAllowedCurrent", UTL_DeviceSetupTaskEnum::MinAllowedCurrent},
    {"MaxAllowedVoltage", UTL_DeviceSetupTaskEnum::MaxAllowedVoltage},
    {"MinAllowedVoltage", UTL_DeviceSetupTaskEnum::MinAllowedVoltage},
    {"SupplyConnectMode", UTL_DeviceSetupTaskEnum::SupplyConnectMode},
    {"RemoveSupply", UTL_DeviceSetupTaskEnum::RemoveSupply},
};

/// @brief Unit test support function to change the callback used for the task
/// categories above.
///
/// @param category The DeviceSetupLookup::TaskCategory to set the function of.
/// @param function The PerFlowNodeLoadFunction to set.
///
/// @return Returns true on success, false on failure.
bool DeviceSetupResolve::setTaskCategoryFunction(DeviceSetupLookup::TaskCategory category, PerFlowNodeLoadFunction function)
{
    bool returnValue = true;

    if (!LtxUnitTestProgram)
    {
        UTL_ReportError(UTL_ERR_INTERNAL,
                        "setTaskCategoryFunction not supported outside of unit tests.");
        returnValue = false;
    }
    else
        taskCategoryLoadFunctions[category] = function;

    return returnValue;
}

/// @brief Send the appropriate DeviceSetupTask structs to the drivers once the
/// flow node cache has been built.
///
/// @return Returns true on success, false on failure.
bool DeviceSetupResolver::prepDrivers()
{
    // Internal-only timer
    Region_Timer rt("DeviceSetupResolver::prepDrivers", __FILE__, __LINE__, &deviceSetup);

    bool          successful     = true;
    int           flowNodeId     = 0;
    EVO_FlowNode* activeFlowNode = EV_CURTP->GetActiveEVOFlowNode();
    if (activeFlowNode != nullptr)
        flowNodeId = activeFlowNode->GetFlowNodeID();

    PerFlowNodeCachePtr node = perFlowNodeCache[flowNodeId];
    if (node == nullptr)
    {
        node                         = PerFlowNodeCachePtr(new PerFlowNodeCache(deviceSetup, deviceSetup.structureTC));
        perFlowNodeCache[flowNodeId] = node;
    }

    if (!node->rebuild())
        return false;

    // The value of hasRtv is always based on the most-recent rebuild.
    hasRtv = node->getHasRtv();

    int numBlocks = node->getNumPerFlowNodeBlocks();
    if (numBlocks > 0)
    {
        // Set the SiteContext to LoadedSites, for PREP action on DeviceSetup so physical driver caches are created / updated for LoadedSites
        UTL::SitesContext site_cxt(UTL::LOADED_SITES_TYPE);           // will cause LoadedSites to be enforced for the duration of this scope

        for (int blockIndex = 0; blockIndex < numBlocks; ++blockIndex)
        {
            const PerFlowNodeBlock& perFlowNodeBlock = node->getPerFlowNodeBlock(blockIndex);
            UTL_DeviceSetupStruct   setupStruct;
            setupStruct.UniqueID               = perFlowNodeBlock.getUniqueId();
            setupStruct.Action                 = UTL_DeviceSetupTaskAction::PREP;
            if (UNO_Shmoo::IsExecutingShmoo())
                const_cast<PerFlowNodeBlock&>(perFlowNodeBlock).getTransactionCounter()++;
            setupStruct.GlobalTransactionCount = perFlowNodeBlock.getTransactionCount();

            const std::vector<PerFlowNodeRowPtr>& rows    = perFlowNodeBlock.getPerFlowNodeRows();
            size_t                                numRows = rows.size();
            for (size_t rowIndex = 0; rowIndex < numRows; rowIndex++)
            {
                const PerFlowNodeRowPtr& flowNodeRow = rows[rowIndex];

                if (UNO_Shmoo::IsExecutingShmoo())
                    flowNodeRow->getTransactionCounter()++;

                UTL_DeviceSetupTask setupTask = UTL_DeviceSetupTask();
                setupTask.TaskEnum         = taskNameToTaskEnum[flowNodeRow->getTaskName()];
                setupTask.Pins             = flowNodeRow->getPins();
                setupTask.Value            = flowNodeRow->getValue();
                setupTask.RtvFlag          = flowNodeRow->getIsRtv();
                setupTask.TransactionCount = flowNodeRow->getTransactionCount();
                setupTask.CxtInfo          = flowNodeRow->getContext();

                setupStruct.Tasks.push_back(setupTask);
            }

            {
                // Internal-only timer
                Region_Timer rt(taskCategoryLoadStrings[rows[0]->getCategory()].c_str(),
                                __FILE__, __LINE__, &deviceSetup);
                successful &= perFlowNodeBlock.getPerFlowNodeLoadFunction()(
                                                                            perFlowNodeBlock.getPins(), setupStruct);
            }

            // Setup the cache for the execDrivers function.
            setupStruct.Action = UTL_DeviceSetupTaskAction::EXECUTE;
            setupStruct.GlobalTransactionCount
                = perFlowNodeBlock.getTransactionTracker().GetCount();
            node->addDeviceSetupStruct(setupStruct);
        }
    }

    return successful;
}

/// @brief Tell the drivers to execute their cached values.
///
/// @return Returns true on success, false on failure.
bool DeviceSetupResolver::execDrivers()
{
    // Internal-only timer
    Region_Timer rt("DeviceSetupResolver::execDrivers", __FILE__, __LINE__, &deviceSetup);

    bool          successful     = true;
    int           flowNodeId     = 0;
    EVO_FlowNode* activeFlowNode = EV_CURTP->GetActiveEVOFlowNode();
    if (activeFlowNode != nullptr)
        flowNodeId = activeFlowNode->GetFlowNodeID();

    PerFlowNodeCachePtr node = perFlowNodeCache[flowNodeId];
    if (!node || (node->getNumPerFlowNodeBlocks() == 0 && deviceSetup.getNumBlocks() > 0))
    {
        if (!prepDrivers())
        {
            std::string errorMessage = "No flow node cache built for node "
                                       + std::to_string(flowNodeId) + ".";
            UTL_ReportError(UTL_ERR_INTERNAL, errorMessage.c_str());
            successful = false;
            return successful; // false
        }

        // perFlowNodeCache[flowNodeId] must be valid now since prepDrivers
        // succeeded.
        node = perFlowNodeCache[flowNodeId];
    }

    std::vector<DeviceSetupStructCache>& deviceSetupStructCacheVector = node->getDeviceSetupStructCache();
    size_t numBlocks = deviceSetupStructCacheVector.size();
    if (!hasRtv || !node->getHasRtv())
    {
        // No RTV values to worry about.
        for (size_t blockIndex = 0; blockIndex < numBlocks; ++blockIndex)
        {
            DeviceSetupStructCache& deviceSetupStructCache = deviceSetupStructCacheVector[blockIndex];
            UTL_DeviceSetupStruct& deviceSetupStruct = deviceSetupStructCache.deviceSetupStruct;

            Region_Timer rt(deviceSetupStructCache.taskCategoryLoadString.c_str(),
                            __FILE__, __LINE__, &deviceSetup);

            std::string blockIndexFullTag = deviceSetup.GetLastBlockRow(blockIndex);
            successful &= deviceSetupStructCache.loadFunction(deviceSetupStructCache.pins, deviceSetupStruct);
            if (EV_CURTP->GetDebugLogEnable())
            {
                const PerFlowNodeBlock& perFlowNodeBlock = node->getPerFlowNodeBlock(blockIndex);
                WriteDebugBlockInfo(perFlowNodeBlock);
            }
            UUT_Block::BreakIfEnabled(blockIndex, blockIndexFullTag);
        }
    }
    else
    {
        // One or more blocks have an RTV value.
        for (size_t blockIndex = 0; blockIndex < numBlocks; ++blockIndex)
        {
            DeviceSetupStructCache& deviceSetupStructCache = deviceSetupStructCacheVector[blockIndex];
            UTL_DeviceSetupStruct& deviceSetupStruct = deviceSetupStructCache.deviceSetupStruct;
            if (deviceSetupStructCache.hasRtv)
            {
                // One or more rows in this block have an RTV.
                const PerFlowNodeBlock& perFlowNodeBlock = node->getPerFlowNodeBlock(blockIndex);
                const std::vector<PerFlowNodeRowPtr>& rows = perFlowNodeBlock.getPerFlowNodeRows();
                std::vector<UTL_DeviceSetupTask>& setupTasks = deviceSetupStruct.Tasks;
                size_t numRows = setupTasks.size();
                for (size_t rowIndex = 0; rowIndex < numRows; rowIndex++)
                {
                    UTL_DeviceSetupTask& setupTask = setupTasks[rowIndex];
                    if (setupTask.RtvFlag)
                        setupTask.Value = rows[rowIndex]->getValue(); // This row is an RTV.  Get the current value.
                }
            }

            Region_Timer rt(deviceSetupStructCache.taskCategoryLoadString.c_str(),
                            __FILE__, __LINE__, &deviceSetup);

            std::string blockIndexFullTag = deviceSetup.GetLastBlockRow(blockIndex);
            successful &= deviceSetupStructCache.loadFunction(deviceSetupStructCache.pins, deviceSetupStruct);
            if (EV_CURTP->GetDebugLogEnable())
            {
                const PerFlowNodeBlock& perFlowNodeBlock = node->getPerFlowNodeBlock(blockIndex);
                WriteDebugBlockInfo(perFlowNodeBlock);
            }
            UUT_Block::BreakIfEnabled(blockIndex, blockIndexFullTag);
        }
    }

    if (EV_CURTP->GetDebugLogEnable())
        stgcore::DebugLog::WriteDebugLog(std::string(""));

    return successful;
}


//------------------------------------------------------------------------------
// PerFlowNodeRow class
//------------------------------------------------------------------------------

/// @brief Constructor for PerFlowNodeRow.
///
/// @param parent A constant reference to the PerFlowNodeBlock that owns this row.
/// @param transactionCount The transaction counter for the corresponding
///   UNO_DeviceSetupRow in the SetupCacheBlock.
/// @param rowTag The full row tag for the UNO_DeviceSetupRow that corresponds to
///   this object.
///
/// @return This function returns no value.
PerFlowNodeRow::PerFlowNodeRow(const PerFlowNodeBlock&      parent,
                               LTXC::TransactionCounterShm& transactionCount,
                               const std::string&           rowTag)
    : parent(parent)
    , rowTag(rowTag)
    , isRtv(false)
    , context("")
    , pins(UTL::UTL_VOID)
    , valueExpression(nullptr)
    , transactionCounter(transactionCount)
{
    const UNO_DeviceSetup& deviceSetup = parent.getParent().getParent();

    int           flowNodeId     = 0;
    EVO_FlowNode* activeFlowNode = EV_CURTP->GetActiveEVOFlowNode();
    if (activeFlowNode != nullptr)
        flowNodeId = activeFlowNode->GetFlowNodeID();

    context = std::string(EV_NS(deviceSetup.GetDisplayName())) + "."
              + std::to_string(flowNodeId) + "."
              + rowTag;
    transactionTracker.AddTransactionCounter(&transactionCount);
}

/// @brief Rebuild the row cache if it's not up to date.
///
/// @return Returns true on success, false if there's an error on the
/// transaction tracker.
bool PerFlowNodeRow::rebuild()
{
    const UNO_DeviceSetup& deviceSetup   = parent.getParent().getParent();
    bool                successful = true;


    if ((!transactionTracker.HasError())
        && (isRtv || UNO_Shmoo::IsExecutingShmoo()|| (!transactionTracker.IsCurrent())))
    {
        const UNO_DeviceSetupRow* row = deviceSetup.getRowByTag(rowTag);
        if (row == nullptr)
        {
            std::string errorMessage
                = std::string(EV_NS(deviceSetup.GetDisplayName())) + "."
                + rowTag + ": Cannot rebuild due to missing row.";
            ResolveAdvisory(errorMessage);
            successful = false;
            return successful;
        }

        taskName                             = (row->getTask()) ?: "";
        DeviceSetupLookup::TaskInfo taskInfo = DeviceSetupLookup::getTaskInfo(taskName);
        taskCategory                         = taskInfo.taskCategory;

        pins = UTL::UTL_VOID;
        if (taskInfo.hasPins && row->getPins())
        {
            pins = UTL_GetPinMLFromPgid(row->getPins()->GetPgid());
            if (!pins.Valid())
            {
                // User should have defined pins and did not.
                pins = UTL::UTL_VOID;
                std::string errorMessage
                    = std::string(EV_NS(deviceSetup.GetDisplayName())) + "."
                    + rowTag + ": Cannot rebuild due to missing pins.";
                ResolveAdvisory(errorMessage);
                successful = false;
            }
        }
        else if (taskInfo.hasPins)
        {
            // User should have defined pins and did not.
            std::string errorMessage
                = std::string(EV_NS(deviceSetup.GetDisplayName())) + "."
                + rowTag + ": Cannot rebuild due to missing pins.";
            ResolveAdvisory(errorMessage);
            successful = false;
        }

        valueExpression = row->getValue();
        if (valueExpression)
        {
            // Expected case
            if ((taskInfo.exprType != "") && (!exprToBasicVar()))
            {
                std::string errorMessage
                    = std::string(EV_NS(deviceSetup.GetDisplayName())) + "."
                    + rowTag + ": Could not convert "
                    + EV_NS(valueExpression->GetString())
                    + " to BasicVar.";
                ResolveAdvisory(errorMessage);
                value      = UTL::UTL_VOID;
                successful = false;
            }
            if (valueExpression->IsRunTimeVariant())
                isRtv = true;
        }
        else
            value = UTL::UTL_VOID;

        if (value == UTL::UTL_VOID && taskInfo.hasValue == DeviceSetupLookup::ValueRequired::Yes)
        {
            std::string errorMessage
                = std::string(EV_NS(deviceSetup.GetDisplayName())) + "."
                + rowTag + ": Expected value for task " + taskName + ".";

            ResolveAdvisory(errorMessage);
            successful = false;
        }
    }
    else if (transactionTracker.HasError())
    {
        std::string errorMessage
            = "Cannot execute due to DeviceSetup configuration error in ";
        errorMessage += EV_NS(deviceSetup.GetDisplayName());
        errorMessage += ".";
        ResolveAdvisory(errorMessage);
        successful = false;
    }

    if (successful)
    {
        transactionTracker.MakeCurrent();
    }

    return successful;
}

/// @brief Get the tag for this row.
///
/// @return Returns a constant reference to the rowTag string member variable.
const std::string& PerFlowNodeRow::getTag() const
{
    return rowTag;
}

/// @brief Get the task name for this row.
///
/// @return Returns a constant reference to the taskName string member variable.
const std::string& PerFlowNodeRow::getTaskName() const
{
    return taskName;
}

/// @brief Get the task category for this row.
///
/// @return Returns a constant reference to the taskCategory TaskCategory
/// member variable.
DeviceSetupLookup::TaskCategory PerFlowNodeRow::getCategory() const
{
    return taskCategory;
}

/// @brief Get the Pins associated with this row.
///
/// @return Returns a constant reference to the pins PinML member variable.
const UTL::PinML& PerFlowNodeRow::getPins() const
{
    return pins;
}

/// @brief Get the value for this row.  If the value is a runtime variant, it
/// will be re-evaluated before returning the value.
///
/// @return Returns a constant reference to the value BasicVar member variable.
const UTL::BasicVar& PerFlowNodeRow::getValue()
{
    if ((isRtv || UNO_Shmoo::IsExecutingShmoo()) && (valueExpression))
    {
        if (!exprToBasicVar())
        {
            std::string errorMessage
                = std::string("Could not convert ")
                  + EV_NS(valueExpression->GetString())
                  + " to BasicVar.";
            ResolveAdvisory(errorMessage);
            value = UTL::UTL_VOID;
        }
    }

    return value;
}

/// @brief Get whether or not this row is a runtime variant.
///
/// @return Returns the value of the isRtv member variable.
bool PerFlowNodeRow::getIsRtv() const
{
    return isRtv;
}

/// @brief Get the context that was generated when the row was created.
///
/// @return Returns a constant reference to the context member variable.
const std::string& PerFlowNodeRow::getContext() const
{
    return context;
}

/// @brief Get the transaction count for the flow node row we're following.
///
/// @return Returns the value of the underlying counter we're tracking.
uint64_t PerFlowNodeRow::getTransactionCount() const
{
    return transactionTracker.GetCount();
}

bool PerFlowNodeRow::exprToBasicVar()
{
    bool ret = true;
    switch (taskCategory)
    {
    case DeviceSetupLookup::TaskCategory::PATTERN:
    {
        UTL::StringS var;
        ret = ExprToBasicVar(*valueExpression, var);
        if (ret)
        {
            value = var;
        }
        break;
    }
    case DeviceSetupLookup::TaskCategory::DELAY:
    {
        UTL::FloatS var;
        ret = ExprToBasicVar(*valueExpression, var);
        if (ret)
        {
            value = var;
        }
        break;
    }
    case DeviceSetupLookup::TaskCategory::FUNCTION_CALL:
    {
        UTL::ObjectS var;
        ret = ExprToBasicVar(*valueExpression, var);
        if (ret && var.GetType() == UTL::SV_OBJECT)
            value = var;
        else 
            ret = false;
        break;
    }
    default: // force M config
        ret = ExprToBasicVar(*valueExpression, value, NULL, false, true, true);
        break;
    }

    return ret;
}


//------------------------------------------------------------------------------
// PerFlowNodeBlock class
//------------------------------------------------------------------------------

/// @brief Constructor for PerFlowNodeBlock.
///
/// @param parent The PerFlowNodeCache that this block is part of.
/// @param transactionCount The TransactionCounter in the SetupCacheBlock that
///   this block corresponds to.
/// @param blockIndex The index of the SetupCacheBlock in the global cache that
///   this block corresponds to.
///
/// @return This function returns no value.
PerFlowNodeBlock::PerFlowNodeBlock(const PerFlowNodeCache&      parent,
                                   LTXC::TransactionCounterShm& transactionCount,
                                   int                          blockIndex)
    : parent(parent)
    , blockIndex(blockIndex)
    , blockId(0)
    , perFlowNodeRows()
    , transactionCount(nullptr)
    , transactionCounter(transactionCount)
    , perFlowNodeLoadFunction(nullptr)
    , pins()
{
    transactionTracker.AddTransactionCounter(&transactionCount);
}

/// @brief Rebuild the block cache if it's not up to date.
///
/// @return Returns true on success, false if there's an error on the
/// transaction tracker or if a row can't be found.
bool PerFlowNodeBlock::rebuild()
{
    const UNO_DeviceSetup& deviceSetup = parent.getParent();
    // Internal-only timer
    Region_Timer rt("PerFlowNodeBlock::rebuild", __FILE__, __LINE__, &deviceSetup);

    bool             successful = true;
    SetupCacheBlock* block      = deviceSetup.getBlock(blockIndex);
    if (block == nullptr)
    {
        // This is an invalid state.
        ResolveAdvisory(
            "Cannot execute due to null block.");
        successful = false;
        return successful; // false
    }
    else if (block->blockId != blockId)
    {
        // Cache has been rebuilt out from under us.  We need to update our
        // internal state.
        blockId = block->blockId;
        if (transactionCount != nullptr)
        {
            transactionTracker.RemoveTransactionCounter(transactionCount);
        }
        transactionCount = &block->transactionCount;
        transactionTracker.AddTransactionCounter(transactionCount);

        // Rebuild our uniueId.
        int           flowNodeId     = 0;
        EVO_FlowNode* activeFlowNode = EV_CURTP->GetActiveEVOFlowNode();
        if (activeFlowNode != nullptr)
        {
            flowNodeId = activeFlowNode->GetFlowNodeID();
        }
        std::string uniqueIdString = std::string(deviceSetup.GetDisplayName()) + "."
                                     + std::to_string(blockId) + "."
                                     + std::to_string(flowNodeId);
        uniqueId = static_cast<uint64_t>(std::hash<std::string> {}(uniqueIdString));

        // We'll need to figure out the PerFlowNodeLoadFunction below.
        perFlowNodeLoadFunction = nullptr;

        // Zero out our PerFlowNodeRow cache.
        perFlowNodeRows.resize(0);
        rowIndex = deviceSetup.getRowIndexByTag(block->GetLastRowTag());
    }

    if ((!transactionTracker.IsCurrent()) && (!transactionTracker.HasError()))
    {
        property = block->property;
        // No need to recompute hasRtv.  Just grab it from the block.
        hasRtv                           = block->hasRTV;
        pins                             = UTL::PinML();
        std::vector<std::string> rowTags = block->getRowTags();

        // Update all the current rows.
        size_t rowIndex = 0;
        for (; rowIndex < rowTags.size(); ++rowIndex)
        {
            std::string&      tag            = rowTags[rowIndex];
            PerFlowNodeRowPtr perFlowNodeRow = nullptr;
            if (rowIndex < perFlowNodeRows.size())
            {
                perFlowNodeRow = perFlowNodeRows[rowIndex];
            }
            if ((perFlowNodeRow != nullptr) && (perFlowNodeRow->getTag() == tag))
            {
                // Existing row in the cache.  Rebuild
                successful &= perFlowNodeRow->rebuild();
            }
            else
            {
                // Cache mismatch.  We have to build a new PerFlowNodeRow.
                UNO_DeviceSetupRow const* row = deviceSetup.getRowByTag(tag);
                if (row == nullptr)
                {
                    ResolveAdvisory(
                        "Cannot rebuild due to null row.");
                    successful = false;
                    continue;
                }

                LTXC::TransactionCounterShm* transactionCount
                    = block->rowTagsTC[rowIndex].dref();
                PerFlowNodeRowPtr perFlowNodeRowPtr(new PerFlowNodeRow(*this, *transactionCount, tag));
                if (perFlowNodeRow == nullptr)
                {
                    // We need to append the new row.
                    perFlowNodeRows.push_back(perFlowNodeRowPtr);
                }
                else
                {
                    // We need to insert a new row at this index.
                    perFlowNodeRows.insert(perFlowNodeRows.begin() + rowIndex, perFlowNodeRowPtr);
                }

                // Rebuild the second level cache for this new row.
                successful &= perFlowNodeRowPtr->rebuild();

                if (perFlowNodeLoadFunction == nullptr)
                {
                    // Recompute the function we're supposed to call.
                    perFlowNodeLoadFunction
                        = taskCategoryLoadFunctions[perFlowNodeRowPtr->getCategory()];
                }

                perFlowNodeRow = perFlowNodeRowPtr;
            }

            if (perFlowNodeRow->getPins().Valid())
            {
                pins += perFlowNodeRow->getPins();
            }
        }

        // Trim any extra from our cached vector.
        if (rowIndex < perFlowNodeRows.size())
        {
            perFlowNodeRows.erase(perFlowNodeRows.begin() + rowIndex, perFlowNodeRows.end());
        }
    }
    else if (transactionTracker.HasError())
    {
        std::string errorMessage
            = "Cannot execute due to DeviceSetup configuration error in ";
        errorMessage += EV_NS(deviceSetup.GetDisplayName());
        errorMessage += ".";
        ResolveAdvisory(errorMessage);
        successful = false;
    }

    if (successful)
    {
        transactionTracker.MakeCurrent();
    }

    return successful;
}

/// @brief Get the property associated with this cache block.  This is the same
/// value as the corresponding SetupCacheBlock's property.
///
/// @return Returns the value of the intger property member variable.
int PerFlowNodeBlock::getProperty() const
{
    return property;
}

/// @brief Get the Pins associated with this cache block.  This is the PinML
/// version of the Pins associated with the corresponding SetupCacheBlock.
///
/// @return Returns a constant reference to the PinML pins member variable.
const UTL::PinML& PerFlowNodeBlock::getPins() const
{
    return pins;
}

/// @brief Get a constant reference to the intneral perFlowNodeRows member variable.
///
/// @return Returns a constant reference to perFlowNodeRows.
const std::vector<PerFlowNodeRowPtr>& PerFlowNodeBlock::getPerFlowNodeRows() const
{
    return perFlowNodeRows;
}

/// @brief Get the block index of the block in the global cache that this
/// PerFlowNodeBlock corresponds to.
///
/// @return Returns the value of the integer blockIndex member variable.
int PerFlowNodeBlock::getBlockIndex() const
{
    return blockIndex;
}

/// @brief Get the block ID of the block in the global cache that this
/// PerFlowNodeBlock corresponds to.
///
/// @return Returns the value of the integer blockIndex member variable.
int PerFlowNodeBlock::getBlockId() const
{
    return blockId;
}

/// @brief Get the PerFlowNodeCache object that owns this block.
///
/// @return Returns a constant reference to the parent PerFlowNodeCache object.
const PerFlowNodeCache& PerFlowNodeBlock::getParent() const
{
    return parent;
}

/// @brief Get the PerFlowNodeLoadFunction associated with this block.
///
/// @return Returns the intenral perFlowNodeLoadFunction function pointer member
/// variable.
PerFlowNodeLoadFunction PerFlowNodeBlock::getPerFlowNodeLoadFunction() const
{
    return perFlowNodeLoadFunction;
}

/// @brief Get the unique ID for this block.
///
/// @return Returns the value of the uniqueId member variable.
uint64_t PerFlowNodeBlock::getUniqueId() const
{
    return uniqueId;
}

/// @brief Get the transaction count for the transaction counter
/// we're following.
///
/// @return Returns the count of the transactionTracker member variable.
uint64_t PerFlowNodeBlock::getTransactionCount() const
{
    return transactionTracker.GetCount();
}

/// @brief Get a reference to the internal transaction tracker member variable.
///
/// @return Returns a constant reference to the transactionTracker member
//variable.
const LTXC::TransactionTracker& PerFlowNodeBlock::getTransactionTracker() const
{
    return transactionTracker;
}

/// @brief Get whether or not this block has an RTV value.
///
/// @return Returns the value of the hasRtv member variable.
bool PerFlowNodeBlock::getHasRtv() const
{
    return hasRtv;
}

int PerFlowNodeBlock::getRowIndex() const
{
    return rowIndex;
}

//------------------------------------------------------------------------------
// PerFlowNodeCache class
//------------------------------------------------------------------------------

/// @brief Constructor for PerFlowNodeCache.
///
/// @param parent The UNO_DeviceSetup object that owns this cache.
/// @param transactionCount The global TransactionCounter on the parent object.
///
/// @return This function returns no value.
PerFlowNodeCache::PerFlowNodeCache(const UNO_DeviceSetup&          parent,
                                   LTXC::TransactionCounterShm& transactionCount)
    : parent(parent)
    , perFlowNodeBlocks()
    , deviceSetupStructCache(0)
    , hasRtv(false)
{
    transactionTracker.AddTransactionCounter(&transactionCount);
}

/// @brief Rebuild the flow node cache if it's not up to date.
///
/// @return Returns true on success, false if there's an error on the
/// transaction tracker or if a block can't be found.
bool PerFlowNodeCache::rebuild()
{
    const UNO_DeviceSetup& deviceSetup = parent;
    // Internal-only timer
    Region_Timer rt("PerFlowNodeCache::rebuild", __FILE__, __LINE__, &deviceSetup);

    bool successful = true;

    if (!transactionTracker.HasError())
    {
        if (!transactionTracker.IsCurrent())
        {
            // Clear the existing driver caches, if any.
            int numBlocks = static_cast<int>(perFlowNodeBlocks.size());
            for (int blockIndex = 0; blockIndex < numBlocks; ++blockIndex)
            {
                const PerFlowNodeBlock& perFlowNodeBlock = getPerFlowNodeBlock(blockIndex);
                UTL_DeviceSetupStruct   setupStruct      = UTL_DeviceSetupStruct();
                setupStruct.UniqueID                     = perFlowNodeBlock.getUniqueId();
                setupStruct.Action                       = UTL_DeviceSetupTaskAction::CLEAR;

                successful &= perFlowNodeBlock.getPerFlowNodeLoadFunction()(perFlowNodeBlock.getPins(), setupStruct);
            }
        }

        // Rebuild our block caches.
        deviceSetupStructCache.clear();
        perFlowNodeBlocks.clear();
        int numCacheBlocks = parent.getNumBlocks();
        int blockIndex = 0;
        for (; blockIndex < numCacheBlocks; ++blockIndex)
        {
            SetupCacheBlock* block = parent.getBlock(blockIndex);
            if (block == nullptr)
            {
                // This is an invalid state.
                ResolveAdvisory(
                    "Cannot execute due to null block.");
                successful = false;
                return successful; // false
            }

            perFlowNodeBlocks.push_back(
                PerFlowNodeBlockPtr(new PerFlowNodeBlock(*this, block->transactionCount, blockIndex)));
            successful &= perFlowNodeBlocks[blockIndex]->rebuild();

            hasRtv |= perFlowNodeBlocks[blockIndex]->getHasRtv();
        }

        // Trim any extra from our cached vector.
        if (blockIndex < perFlowNodeBlocks.size())
        {
            perFlowNodeBlocks.erase(perFlowNodeBlocks.begin() + blockIndex, perFlowNodeBlocks.end());
        }
    }
    else // transactionTracker.HasError()
    {
        std::string errorMessage
            = "Cannot execute due to DeviceSetup configuration error in ";
        errorMessage += EV_NS(deviceSetup.GetDisplayName());
        errorMessage += ".";
        ResolveAdvisory(errorMessage);
        successful = false;
    }

    if (successful)
    {
        transactionTracker.MakeCurrent();
    }

    return successful;
}

/// @brief Get the number of PerFlowNodeBlocks managed by this cache.
///
/// @return Returns the size of the perFlowNodeBlocks member variable.
int PerFlowNodeCache::getNumPerFlowNodeBlocks() const
{
    return static_cast<int>(perFlowNodeBlocks.size());
}

/// @brief Get the specified PerFlowNodeBlock.
///
/// @param index The index into the perFlowNodeBlocks vector to retrieve.
///
/// @return Returns a constant reference to the specified PerFlowNodeBlock.
const PerFlowNodeBlock& PerFlowNodeCache::getPerFlowNodeBlock(size_t index) const
{
    return *perFlowNodeBlocks[index];
}

/// @brief Get the parent UNO_DeviceSetup object that owns this cache.  This is a
/// support function for the subordiante PerFlowNodeBlocks.
///
/// @return Returns a constant reference to the parent UNO_DeviceSetup object.
const UNO_DeviceSetup& PerFlowNodeCache::getParent() const
{
    return parent;
}

/// @brief Get a reference to the internal vecotr of DeviceSetupStructCache objects
/// maintained by this object.
///
/// @return Returns a reference to the internal deviceSetupStructCache
/// member variable.
std::vector<DeviceSetupStructCache>& PerFlowNodeCache::getDeviceSetupStructCache()
{
    return deviceSetupStructCache;
}

/// @brief Add a UTL_DUT_SetupSetupStruct to our internal cache.
///
/// @details
/// This function is called during prepDrivers as UTL_DeviceSetupStructs are being
/// built for the PREP phase.  It is not intended to be called if all cache
/// blocks have already been built and addded.
///
/// @return This function returns no value.
void PerFlowNodeCache::addDeviceSetupStruct(
    const UTL_DeviceSetupStruct& deviceSetupStruct)
{
    size_t currentSize = deviceSetupStructCache.size();
    if (currentSize < perFlowNodeBlocks.size())
    {
        std::shared_ptr<PerFlowNodeBlock> perFlowNodeBlock
            = perFlowNodeBlocks[currentSize];
        deviceSetupStructCache.push_back({deviceSetupStruct,
                                       perFlowNodeBlock->getHasRtv(),
                                       perFlowNodeBlock->getPerFlowNodeLoadFunction(),
                                       taskCategoryLoadStrings[perFlowNodeBlock->getPerFlowNodeRows()[0]->getCategory()],
                                       perFlowNodeBlock->getPins(), 
                                       perFlowNodeBlock->getRowIndex()});
    }
    // else we've already built this cache and we don't care.
}

/// @brief Get whether or not this cache has an RTV value.
///
/// @return Returns the value of the internal hasRtv member variable.
bool PerFlowNodeCache::getHasRtv()
{
    return hasRtv;
}
