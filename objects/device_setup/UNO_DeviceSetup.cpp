#include <sstream>
#include <map>
#include "UNO_DeviceSetupTasks.h"
#include "UNO_DeviceSetup.h"
#include "UNO_DeviceSetupCommon.h"
#include "TestProg.hxx"
#include "UTL_UTest.h"
#include "EVRegExpr.hxx"
#include "UTL_UTest.h"
#include "evIterator.hxx"

using namespace DeviceSetupGUICommon;
using namespace DeviceSetupGUICommon::DeviceSetupLocal;
using PinMap = std::map<int, std::set<std::string>>;


namespace {
    bool dumpTaskLookup(getenv("DEVICE_SETUP_DUMP_TASK_LOOKUP") != nullptr);
    const int   InvalidId   = -1;
    const char* pinExprName = "Pins";
    const char* valExprName = "Value";

    void setString(sm_chrptr& field, std::string const& value)
    {
        if (value.empty())
            field.free();
        else
            field.strcpy(value.c_str(), BASE_SHARED_SHMINFO);
    }

    inline const char* displayExpr(Expr const* expr, ev_ExprDisplayMode mode = ev_ShowExpr)
    {
        return (expr ? (expr->DisplayCell(mode) ?: "") : "");
    }

    void TaskInfoError(std::string const& taskName, std::string const& fullName)
    {
        std::string errorMessage
            = std::string("Task '") + taskName
              + "' not found in '" + fullName + "'";
        UTL_ReportError(UTL_ERR_GENERIC_ADVISORY, errorMessage.c_str());
    }

    void DeviceSetupRowError(std::string const& tagName, std::string const& fullName)
    {
        std::string errorMessage
            = std::string("Row '") + tagName
              + "' is NULL in '" + fullName + "'";
        UTL_ReportError(UTL_ERR_GENERIC_ADVISORY, errorMessage.c_str());
    }

    void ResolveAdvisory(std::string const& message)
    {
        UTL_ReportError(UTL_ERR_GENERIC_ADVISORY,
                        message.c_str());
    }

    std::string pgidToString(const EV_Pgid& pgid)
    {
        return std::string(EV_Pgid::PgidToName(pgid));
    }

    /// @brief Add a row's pins to a PinMap.
    ///
    /// @param pins A constant reference to the row's EV_Pgid of pins.
    /// @param rowTag A constant reference to the string of the row's tag name.
    /// @param map A reference to the PinMap to add to.
    ///
    /// @return This function returns no value.
    void addPinsToPinMap(
        const EV_Pgid &pins, const std::string& rowTag, PinMap &map
    ) {
        if (!pins.Valid())
        {
            // Not a valid pin group.  Do nothing.
            return;
        }

        evPinIterator pinIter(pins);
        pinIter.Start();
        for (EV_Pgid pin = pinIter.Next(); !pinIter.Done(); pin = pinIter.Next())
        {
            map[pin].insert(rowTag);
        }
    
        return;
    }
    
    /// @brief Compute the intersection of an EV_Pgid and a PinMap.  The
    /// intersection is defined as the map of pins in the EV_Pgid that have
    /// non-empty values in the PinMap.
    ///
    /// @param pins The EV_Pgid to consider in the intersection.
    /// @param pinMap The PinMap to consider in the intersection.
    ///
    /// @return Returns a PinMap with the overlapping pins.  The values of the
    /// map will be the set of strings (row tags) from the input PinMap.
    PinMap pgidPinMapIntersection(const EV_Pgid& pins, PinMap &pinMap) {
        PinMap intersection;

        if (!pins.Valid())
        {
            // Not a valid pin group.  Do nothing.
            return intersection;
        }

        evPinIterator pinIter(pins);
        pinIter.Start();
        for (EV_Pgid pin = pinIter.Next(); !pinIter.Done(); pin = pinIter.Next())
        {
            const auto &pinMapTags = pinMap.find(pin);
            if (pinMapTags == pinMap.end())
            {
                // No overlap.  Move on.
                continue;
            }

            intersection[pin] = pinMapTags->second;
        }
    
        return intersection;
    }

    /// @brief Display all the necessary fault messages for a given error
    /// PinMap.
    ///
    /// @param deviceSetupName The name of the DeviceSetup object.
    /// @param rowTag The tag of the row currently being examined that is in
    ///   error in some way.
    /// @param pinMap The PinMap that contains the pin and row information that
    ///   is in error.
    /// @param errorMessage The error message to be injected into the advisory.
    ///
    /// @return This function returns no value.
    void displayFaultErrorMessages(
        const std::string &deviceSetupName, const std::string &rowTag,
        const PinMap &pinMap, const std::string &errorMessage
    ) {
        // The PinMap has EV_Pgid values as keys and sets of tags as values.
        // For this routine, we need tags as keys and sets of pins as values.
        // So, step one is to reverse our input.
        std::map<std::string, std::set<int>> rowPins;
        for (const auto &pinAndTags : pinMap)
        {
            const EV_Pgid &pin = pinAndTags.first;
            const std::set<std::string> &tags = pinAndTags.second;
            for (const auto &tag : tags)
            {
                rowPins[tag].insert(pin);
            }
        }

        // We now need to iterate through our new data structure and display
        // an error message to the user for each entry.
        for (const auto &tagAndPins : rowPins)
        {
            const std::string &conflictingRowTag = tagAndPins.first;
            const std::set<int> &pins = tagAndPins.second;
            size_t setSize = pins.size();

            // Generate a string identifying all the pins.
            std::string pinsString = "";
            size_t setIndex = 0;
            for (int pinId : pins)
            {
                EV_Pgid pin(pinId);
                if (setIndex > 0)
                {
                    if (setIndex < setSize - 1)
                    {
                        pinsString += ", ";
                    }
                    else
                    {
                        pinsString += " and ";
                    }
                }

                pinsString += pgidToString(pin);
                setIndex++;
            }

            std::string advisory = "Unable to resolve DeviceSetup \""
                + deviceSetupName + "\" due to rows \"" + rowTag + "\" and \""
                + conflictingRowTag + "\".  " + errorMessage + " for Pins \""
                + pinsString + "\".";
            ResolveAdvisory(advisory);
        }

        return;
    }

    /// @brief Display all the necessary fault messages for a given incomplete
    /// PinMap.
    ///
    /// @param deviceSetupName The name of the DeviceSetup object.
    /// @param pinMap The PinMap that contains the pin and row information that
    ///   is incomplete.
    /// @param errorMessage The error message to be injected into the advisory.
    ///
    /// @return This function returns no value.
    void displayFaultIncompleteMessages(
        const std::string &deviceSetupName,
        const PinMap &pinMap, const std::string &errorMessage
    ) {
        // The PinMap has EV_Pgid values as keys and sets of tags as values.
        // For this routine, we need tags as keys and sets of pins as values.
        // So, step one is to reverse our input.
        std::map<std::string, std::set<int>> rowPins;
        for (const auto &pinAndTags : pinMap)
        {
            const EV_Pgid &pin = pinAndTags.first;
            const std::set<std::string> &tags = pinAndTags.second;
            for (const auto &tag : tags)
            {
                rowPins[tag].insert(pin);
            }
        }

        // We now need to iterate through our new data structure and display
        // an error message to the user for each entry.
        for (const auto &tagAndPins : rowPins)
        {
            const std::string &rowTag = tagAndPins.first;
            const std::set<int> &pins = tagAndPins.second;
            size_t setSize = pins.size();

            // Generate a string identifying all the pins.
            std::string pinsString = "";
            size_t setIndex = 0;
            for (int pinId : pins)
            {
                EV_Pgid pin(pinId);
                if (setIndex > 0)
                {
                    if (setIndex < setSize - 1)
                    {
                        pinsString += ", ";
                    }
                    else
                    {
                        pinsString += " and ";
                    }
                }

                pinsString += pgidToString(pin);
                setIndex++;
            }

            std::string advisory = "Unable to resolve DeviceSetup \""
                + deviceSetupName + "\" due to row \"" + rowTag + "\".  "
                + errorMessage + " for Pins \"" + pinsString + "\".";
            ResolveAdvisory(advisory);
        }

        return;
    }

    /// @brief Add the contents of one PinMap to another.  At the end of this
    /// call, the destination parameter will contain the union of the original
    /// source and destination parameters.
    ///
    /// @param dest The destination PinMap.
    /// @param src The source PinMap.
    ///
    /// @return Returns a reference to the dest parameter.
    PinMap& pinMapAdd(PinMap &dest, const PinMap &src)
    {
        for (const auto &pinAndTags : src)
        {
            const EV_Pgid &pin = pinAndTags.first;
            const std::set<std::string> &tags = pinAndTags.second;
            dest[pin].insert(tags.begin(), tags.end());
        }

        return dest;
    }

#ifdef UNUSED_CODE
    /// @brief Convert a PinMap data structure to a string representation.
    ///
    /// @param pinMap The PinMap to convert.
    ///
    /// @return Returns a string representation of the PinMap.
    std::string pinMapToString(PinMap &pinMap)
    {
        std::string pinMapString = "";
        for (const auto &pinAndTags : pinMap)
        {
            const EV_Pgid &pin = pinAndTags.first;
            const std::set<std::string> &tags = pinAndTags.second;
            if (!pinMapString.empty())
            {
                pinMapString += "\n";
            }

            pinMapString += std::string("    Pin[") + std::to_string((int) pin) + "] = {";
            std::string tagString = "";
            for (const auto &tag : tags)
            {
                if (!tagString.empty())
                {
                    tagString += ", ";
                }

                tagString += tag;
            }
            pinMapString += tagString + "}";
        }

        return pinMapString;
    }
#endif
}

UNO_DeviceSetup::UNO_DeviceSetup()
    : BaseSymbol(EV_DEVICE_SETUP)
    , rows(BASE_SYMBOL_SHMINFO)
    , setupCache(BASE_SYMBOL_SHMINFO)
    , structureTC()
    , nextBlockId(1)
    , inDestruct(false)
    , deviceSetupResolver(nullptr)
{
    needCacheRebuildTracker.AddTransactionCounter(&structureTC);
    guiResolveTracker.AddTransactionCounter(&structureTC);
    needDriverPrepTracker.AddTransactionCounter(&structureTC);
    needDriverPrepTracker.AddTransactionCounter(&valueTC);
}

UNO_DeviceSetup::UNO_DeviceSetup(const char* name)
    : BaseSymbol(name, EV_DEVICE_SETUP)
    , rows(BASE_SYMBOL_SHMINFO)
    , setupCache(BASE_SYMBOL_SHMINFO)
    , structureTC()
    , nextBlockId(1)
    , inDestruct(false)
    , deviceSetupResolver(nullptr)
{
    needCacheRebuildTracker.AddTransactionCounter(&structureTC);
    guiResolveTracker.AddTransactionCounter(&structureTC);
    needDriverPrepTracker.AddTransactionCounter(&structureTC);
    needDriverPrepTracker.AddTransactionCounter(&valueTC);
}

UNO_DeviceSetup::UNO_DeviceSetup(const UNO_DeviceSetup& setup)
    : BaseSymbol(setup)
    , rows(BASE_SYMBOL_SHMINFO, 1, setup.getNumRows())
    , setupCache(BASE_SYMBOL_SHMINFO)
    , structureTC()
    , nextBlockId(1)
    , inDestruct(false)
    , deviceSetupResolver(nullptr)
{
    int num = setup.getNumRows();
    for (int idx = 0; idx < num; ++idx)
    {
        rows[idx] = new (BASE_SYMBOL_SHMINFO) UNO_DeviceSetupRow(*setup.getRow(idx), *this);
    }

    needCacheRebuildTracker.AddTransactionCounter(&structureTC);
    guiResolveTracker.AddTransactionCounter(&structureTC);
    needDriverPrepTracker.AddTransactionCounter(&structureTC);
    needDriverPrepTracker.AddTransactionCounter(&valueTC);
}

int UNO_DeviceSetup::getNumRows() const
{
    return rows.LargestDefined() + 1;
}

int UNO_DeviceSetup::getNumBlocks() const
{
    return setupCache.LargestDefined() + 1;
}

void UNO_DeviceSetup::updatePins(UNO_DeviceSetupRow& row, const std::string& pinsValue)
{
    Expr* expr = row.createPinsExpr(*this);
    expr->SetParentLookupId(InvalidId); // mark as invalid for SetExprChange__vtl
    expr->Change(pinsValue.c_str());
    expr->SetParentLookupId(0); // restore
    expr->FixType(EXPR_PIN);

    if (pinsValue.empty())
        expr->SetStatusFlag(SYSTEM_DEFAULTED_VALUE);
}

bool UNO_DeviceSetup::setCell(int row, UNO_DeviceSetupRowField field, std::string const& value, bool fromGui)
{
    bool rval = true;
    auto setupRow = getRow(row);
    if (!setupRow)
        return rval;

    switch (field)
    {
    case UNO_DeviceSetupRowField::Tag:
        if (!updateTag(*setupRow, value))
            return false;
        break;
    case UNO_DeviceSetupRowField::Task:
        // Kind of a dual responsibility
        // rval will only be true if a value was changed
        rval = updateTask(*setupRow, value);
        break;
    case UNO_DeviceSetupRowField::Pins:
    {
        auto currentTask = setupRow->getTask();
        if (currentTaskHasPins(*setupRow))
            updatePins(*setupRow, value);
        break;
    }
    case UNO_DeviceSetupRowField::Value:
    {
        if (!updateValue(*setupRow, value))
            return false;
        break;
    }
    case UNO_DeviceSetupRowField::Comment:
        setString(setupRow->comment, value.c_str());
        rval = true;
        break;
    }

    if (field != UNO_DeviceSetupRowField::Comment)
    {
        if (field == UNO_DeviceSetupRowField::Value)
        {
            if (!isDeviceSetupTask(*setupRow))
                notifyChange(VALUE_CHANGED, setupRow->getTag());
            else
                notifyChange(STRUCTURE_CHANGED, setupRow->getTag());
        }
        else if (field == UNO_DeviceSetupRowField::Task && rval)
            notifyChange(STRUCTURE_CHANGED, setupRow->getTag());
        else
        {
            notifyChange(VALUE_CHANGED, setupRow->getTag());
        }
    }

    return rval;
}

const char* const UNO_DeviceSetup::getCellCstr(int row, UNO_DeviceSetupRowField field, ev_ExprDisplayMode mode) const
{
    auto setupRow = getRow(row);
    if (!setupRow)
        return "";

    switch (field)
    {
    case UNO_DeviceSetupRowField::Tag:
        return (setupRow->getTag());
    case UNO_DeviceSetupRowField::Task:
        return (setupRow->getTask());
    case UNO_DeviceSetupRowField::Pins:
        return displayExpr(setupRow->getPins(), mode);
    case UNO_DeviceSetupRowField::Value:
        return displayExpr(setupRow->getValue(), mode);
    case UNO_DeviceSetupRowField::Comment:
        return (setupRow->getComment());
    }
    return "";
}

std::string const UNO_DeviceSetup::getCell(int row, UNO_DeviceSetupRowField field, ev_ExprDisplayMode mode) const
{
    return getCellCstr(row, field, mode);
}

Expr* UNO_DeviceSetup::getCellExpr(int row, UNO_DeviceSetupRowField field) const
{
    auto setupRow = getRow(row);
    if (!setupRow)
        return nullptr;

    switch (field)
    {
    case UNO_DeviceSetupRowField::Pins:
        return setupRow->getPins();
    case UNO_DeviceSetupRowField::Value:
        return setupRow->getValue();
    }
    return nullptr;
}

bool UNO_DeviceSetup::insertRow(int row, std::string const& taskValue, bool fromGui)
{
    auto setupRow = new (BASE_SYMBOL_SHMINFO) UNO_DeviceSetupRow();

    // build a new tag name
    std::string uniqueTagName = FindUniqueTagName(*this);
    setString(setupRow->tag, uniqueTagName);

    if (!taskValue.empty())
        updateTask(*setupRow, taskValue);

    if (row < 0) // append
        row = getNumRows();
    else
        rows.Skootch(row);
    rows[row] = *setupRow;

    notifyChange(STRUCTURE_CHANGED, setupRow->getTag());

    structureTC++; // TODO: remove

    return true;
}

bool UNO_DeviceSetup::deleteRow(int row, bool fromGui)
{
    auto setupRow = getRow(row);
    if (!setupRow)
        return false;

    bool updateDerivedPrivacy = false;
    std::string deletedTagName = setupRow->getTag();
    if (isDeviceSetupTask(*setupRow))
    {
        deleteAnc(*setupRow);
        updateDerivedPrivacy = true;
    }

    if (!inDestruct)
        rows.Squeeze(row);
    delete setupRow;

    if (!inDestruct)
        notifyChange(STRUCTURE_CHANGED, deletedTagName);

    structureTC++; // TODO: remove

    if (updateDerivedPrivacy)
        EV_CURTP->UpdateDerivedPrivacy();

    return true;
}

Expr* UNO_DeviceSetup::createRowPinsExpr(int row, Expr* src)
{
    auto setupRow = getRow(row);
    return (setupRow ? setupRow->createPinsExpr(*this, src) : nullptr);
}

Expr* UNO_DeviceSetup::createRowValueExpr(int row, Expr* src)
{
    auto setupRow = getRow(row);
    return (setupRow ? setupRow->createValueExpr(*this, src) : nullptr);
}

void UNO_DeviceSetup::processRowObject(int row)
{
    auto setupRow = getRow(row);
    if (!setupRow || !isDeviceSetupTask(*setupRow) || !setupRow->getValue())
        return;

    // validate object and clear expr if invalid
    Expr*       expr = setupRow->getValue();
    BaseSymbol* obj  = expr->GetObjectRefValue().dref();
    if (!validateObject(*setupRow, obj, displayExpr(expr), false))
    {
        expr->Change("");
        expr->SetStatusFlag(SYSTEM_DEFAULTED_VALUE);
    }
}

std::string UNO_DeviceSetup::GetLastBlockRow(int blockIndex) const
{
    auto block = getBlock(blockIndex);
    return (block ? block->GetLastRowTag() : std::string());
}

std::vector<std::string> UNO_DeviceSetup::allBlockRows(int blockIndex) const
{
    auto block = getBlock(blockIndex);
    return (block ? block->getRowTags() : std::vector<std::string>());
}

UNO_DeviceSetupRow* UNO_DeviceSetup::getRow(int row) const
{
    if (row >= 0 && row < getNumRows())
        return rows[row].dref();
    return nullptr;
}

SetupCacheBlock* UNO_DeviceSetup::getBlock(int blockIndex) const
{
    if (blockIndex >= 0 && blockIndex < getNumBlocks())
        return setupCache[blockIndex].dref();
    return nullptr;
}

const UNO_DeviceSetupRow* UNO_DeviceSetup::findRowConst(const std::string& tag) const
{
    int num = getNumRows();
    for (int idx = 0; idx < num; ++idx)
    {
        auto setupRow = getRow(idx);
        if (setupRow && setupRow->getTag() == tag)
            return setupRow;
    }
    return nullptr;
}

UNO_DeviceSetupRow* UNO_DeviceSetup::findRow(const std::string& tag) const
{
    int num = getNumRows();
    for (int idx = 0; idx < num; ++idx)
    {
        auto setupRow = getRow(idx);
        if (setupRow && setupRow->getTag() == tag)
            return setupRow;
    }
    return nullptr;
}

bool UNO_DeviceSetup::updateTag(UNO_DeviceSetupRow& row, const std::string& tag)
{
    if (tag == row.getTag() || tag.empty())
        return false;

    if (findRow(tag))
    {
        char buf[512];
        snprintf(buf, 512, "Row '%s' already defined in '%s'", tag.c_str(), EV_NS(GetDisplayName()));
        tr_error_handler(ERR_EVERROR, TEST_SUPPORT, TR, "ERROR_1_STR", 0, __FILE__, __LINE__, buf);
        return false;
    }

    EVRegExpr regExpr("[_a-zA-Z][_a-zA-Z0-9]*");
    if (!regExpr.ExactMatch(tag.c_str()))
    {
        char buf[512];
        snprintf(buf, 512, "Invalid Row name '%s': Name rule is [_a-zA-Z][_a-zA-Z0-9]*", tag.c_str());
        tr_error_handler(ERR_EVERROR, TEST_SUPPORT, TR, "ERROR_1_STR", 0, __FILE__, __LINE__, buf);
        return false;
    }

    setString(row.tag, tag);

    // rename expressions
    Expr* pins  = row.getPins();
    Expr* value = row.getValue();
    if (!pins && !value)
        return true;

    auto                type = GetType();
    const SharedString* str1 = (!tag.empty() ? EV_CURTP->GetSharedStringTable().Submit(type, tag.c_str()) : nullptr);
    if (pins)
    {
        const SharedString* str2 = EV_CURTP->GetSharedStringTable().Submit(type, pinExprName);
        pins->ReName(*this, str1, str2);
    }
    if (value)
    {
        const SharedString* str2 = EV_CURTP->GetSharedStringTable().Submit(type, valExprName);
        value->ReName(*this, str1, str2);
    }
    return true;
}

// Return true/false depending if ancestors must be notified of structure change
bool UNO_DeviceSetup::updateTask(UNO_DeviceSetupRow& row, const std::string& task)
{
    if (task == row.getTask())
        return false;

    if (!task.empty() && !DeviceSetupLookup::isValidTask(task))
    {
        char buf[512];
        snprintf(buf, 512, "Unknown task '%s' in '%s'", task.c_str(), EV_NS(GetDisplayName()));
        tr_error_handler(ERR_EVERROR, TEST_SUPPORT, TR, "ERROR_1_STR", 0, __FILE__, __LINE__, buf);
        return false;
    }

    std::string curTask = row.getTask();
    setString(row.task, task);

    // if new task is not a Task Type that contains pins, clear out the pins data if one exists
    // else if task can have pins and pins ExprPtr is not set, create the ExprPtr
    if (!currentTaskHasPins(row))
    {
        if (row.pins.dref())
        {
            auto expr = row.pins.dref();
            expr->Reset();
            expr->FixType(EXPR_PIN);
            expr->SetStatusFlag(SYSTEM_DEFAULTED_VALUE);
        }
        else
            updatePins(row, "");
    }
    else if(row.pins.dref() == nullptr)
            updatePins(row, "");

    if (curTask.empty() || row.value.IsNull())
    {
        updateValue(row, "");
    }

    // clear value if finder type is different
    DeviceSetupLookup::TaskInfo curInfo({DeviceSetupLookup::TaskCategory::INVALID_CATEGORY, false, "", DeviceSetupLookup::ValueRequired::No, false, DeviceSetupLookup::FinderType::NO_FINDER, "" });
    if (!curTask.empty())
    {
        curInfo = DeviceSetupLookup::getTaskInfo(curTask);
    }
    DeviceSetupLookup::TaskInfo newInfo;
    if (task.empty())
    {
        newInfo.finder = DeviceSetupLookup::FinderType::NO_FINDER;
    }
    else
    {
        // keep the value if same finder type
        newInfo = DeviceSetupLookup::getTaskInfo(task);
        if ((newInfo.finder == curInfo.finder)
            && (newInfo.exprType == curInfo.exprType)
        ) {
            return true;
        }
    }

    // clear value if not cleared
    Expr* expr = row.getValue();
    if (!expr->IsStatusFlagSet(SYSTEM_DEFAULTED_VALUE))
        updateValue(row, "");

    // clear current fixed type
    if (expr->IsStatusFlagSet(FIXED_TYPE))
    {
        expr->ResetStatusFlag(FIXED_TYPE);
        expr->FixType(EXPR_ANY);
    }

    // fix type if defined
    if (!newInfo.exprType.empty())
        expr->FixType(newInfo.exprType.c_str());

    // If we get to this point, we know we want to do some sort of ancestor update
    return true;
}

bool UNO_DeviceSetup::updateValue(UNO_DeviceSetupRow& row, const std::string& value)
{
    // if task is DeviceSetup, check if value is a valid detup setup object
    bool updateDerivedPrivacy = false;
    if (isDeviceSetupTask(row) && !value.empty())
    {
        std::string name = (value.front() == '&' ? value.substr(1) : value);
        BaseSymbol* obj  = TR_FindSymbol(name.c_str(), EV_DEVICE_SETUP);
        if (!validateObject(row, obj, name))
            return false;
        updateDerivedPrivacy = true;
    }
    else // delete ancestor if current value is DeviceSetup object
    {
        deleteAnc(row);
        updateDerivedPrivacy = true;
    }

    Expr* expr = row.createValueExpr(*this);
    expr->SetParentLookupId(InvalidId); // mark as invalid for SetExprChange__vtl
    if (value.empty())
    {
        expr->Change("");
        expr->SetStatusFlag(SYSTEM_DEFAULTED_VALUE);
    }
    else
    {
        if ((isDeviceSetupTask(row)
                || (strcmp(row.getTask(), "FunctionCall") == 0))
            && (value.front() != '&')
        ) {
            expr->Change(("&" + value).c_str());
        }
        else
        {
            bool changed = false;
            try
            {
                // add single quotes if string type
                DeviceSetupLookup::TaskInfo info = DeviceSetupLookup::getTaskInfo(row.getTask());
                if (info.exprType == "STRING")
                {
                    std::string handleValue = value;
                    bool hasFront = (handleValue.front() == '\'');
                    bool hasBack = (handleValue.back() == '\'');
                    if (!hasFront)
                    {
                        handleValue = "'" + handleValue;
                        changed = true;
                    }
                    if (!hasBack)
                    {
                        handleValue = handleValue + "'";
                        changed = true;
                    }
                    if (changed)
                        expr->Change(handleValue.c_str());
                }
            }
            catch (const std::exception& e)
            {
            }
            if (!changed)
                expr->Change(value.c_str());
        }
    }
    expr->SetParentLookupId(0); // restore

    if (updateDerivedPrivacy)
        EV_CURTP->UpdateDerivedPrivacy();

    return true;
}

bool UNO_DeviceSetup::validateObject(UNO_DeviceSetupRow& row, BaseSymbol* newObj, const std::string& value, bool checkCurrent)
{
    if (!newObj || newObj->GetType() != EV_DEVICE_SETUP)
    {
        char buf[512];
        snprintf(buf, 512, "Cannot set invalid DeviceSetup object '%s' in row '%s' DeviceSetup '%s'", value.c_str(), row.getTag(), EV_NS(GetDisplayName()));
        tr_error_handler(ERR_EVERROR, TEST_SUPPORT, TR, "ERROR_1_STR", 0, __FILE__, __LINE__, buf);
        return false;
    }

    if (this == newObj)
    {
        char buf[512];
        snprintf(buf, 512, "Cannot set DeviceSetup '%s' to itself", EV_NS(GetDisplayName()));
        tr_error_handler(ERR_EVERROR, TEST_SUPPORT, TR, "ERROR_1_STR", 0, __FILE__, __LINE__, buf);
        return false;
    }

    // check for circular dependency
    if (hasCircularDependency(newObj))
    {
        char buf[512];
        snprintf(buf, 512, "Cannot set DeviceSetup '%s' to '%s' because it creates a circular dependency", value.c_str(), EV_NS(GetDisplayName()));
        tr_error_handler(ERR_EVERROR, TEST_SUPPORT, TR, "ERROR_1_STR", 0, __FILE__, __LINE__, buf);
        return false;
    }

    if (checkCurrent) // delete ancestor if current value is DeviceSetup object
        deleteAnc(row);

    if (newObj)
        newObj->AddAncestor(this);

    return true;
}

void UNO_DeviceSetup::deleteAnc(UNO_DeviceSetupRow& row)
{
    // delete ancestor if current value is DeviceSetup object
    Expr* expr = row.getValue();
    if (expr && !expr->IsStatusFlagSet(SYSTEM_DEFAULTED_VALUE))
    {
        BaseSymbol* obj = expr->GetObjectRefValue().dref();
        if (obj && obj->GetType() == EV_DEVICE_SETUP)
            obj->DelAncestor(this);
    }
}

bool UNO_DeviceSetup::hasCircularDependency(const BaseSymbol* setup)
{
    std::set<BaseStatusObj*> ancestors = GetUniqueAncestors();
    for (auto anc : ancestors)
    {
        if (anc->GetType() != EV_DEVICE_SETUP)
            continue;

        if (anc == setup) // found same object
            return true;

        if (static_cast<UNO_DeviceSetup*>(anc)->hasCircularDependency(setup))
            return true;
    }
    return false;
}

void UNO_DeviceSetup::getTopAncestors(std::set<BaseStatusObj*>& topAncs)
{
    std::set<BaseStatusObj*> ancestors = GetUniqueAncestors();
    for (auto anc : ancestors)
    {
         // used as entry object or as Block inline object
        if (anc->GetType() == EV_UTEST || anc->GetType() == EV_UTEST_BLOCK)
        {
            if (getNumBlocks() > 0) // if block caches are created
                topAncs.insert(this);
        }
        else if (anc->GetType() == EV_DEVICE_SETUP)
            static_cast<UNO_DeviceSetup*>(anc)->getTopAncestors(topAncs);
    }
}

void UNO_DeviceSetup::getFullTagNames(std::set<std::string>& tags, const std::string& parentTag, const UNO_DeviceSetup* setup, const std::string& rowTag)
{
    std::string prefix;
    if (!parentTag.empty())
        prefix = parentTag + ".";

    int num = getNumRows();
    for (int idx = 0; idx < num; ++idx)
    {
        auto setupRow = getRow(idx);
        if (!setupRow || !isDeviceSetupTask(*setupRow) || setupRow->tag.IsNull() || setupRow->value.IsNull())
            continue;

        Expr*       expr = setupRow->getValue();
        BaseSymbol* obj  = expr->GetObjectRefValue().dref();
        if (!obj)
            continue;

        if (obj == setup)
            tags.insert(prefix + setupRow->getTag() + "." + rowTag);
        else
            static_cast<UNO_DeviceSetup*>(obj)->getFullTagNames(tags, prefix + setupRow->getTag(), setup, rowTag);
    }
}

std::vector<BaseStatusObj*> UNO_DeviceSetup::getTestGroupAncs() const
{
    std::vector<BaseStatusObj*> ancs;
    int                         num = NumAncestors();
    for (int idx = 0; idx < num; ++idx)
    {
        auto anc = GetAncestor(idx);
        if (anc && (anc->GetType() == EV_UTEST || anc->GetType() == EV_UTEST_BLOCK))
            ancs.push_back(anc);
    }
    return ancs;
}

void UNO_DeviceSetup::notifyChange(UIEvent event, std::string const& rowTag)
{
    DeviceSetupStatusData data;
    data.isStructureChange = (event == STRUCTURE_CHANGED);
    data.isCacheRebuilt = (event == CACHE_REBUILT);
    data.isValueChange = (event == VALUE_CHANGED);
    data.obj = this;
    data.rowTag = rowTag;

    EVO_Status         status(EVO_Status::ChangedSubObj);
    SetAncChange(nullptr, status, &data);
    Notify(EV_INTERTOOL, event);
}

const UNO_DeviceSetupRow* UNO_DeviceSetup::getRowConst(int row) const
{
    if (row >= 0 && row < getNumRows())
        return rows[row].dref();
    return nullptr;
}

void UNO_DeviceSetup::AddAncestor__vtl(const BaseStatusObj* obj)
{
    if (Expr::GetProcessType() != EXPR_PROC_LOADER && obj->GetType() == EV_UTEST)
    {
        std::vector<BaseStatusObj*> ancs = getTestGroupAncs();
        if (ancs.empty()) // becomes a top level object
            structureTC++;
        else if (std::find(ancs.begin(), ancs.end(), obj) == ancs.end())
            // already a top object by other test group, just need to add a new per node cache
            EV_CURTP->SetChangeFlags(EVG_PWT_CHANGE);
    }
    BaseSymbol::AddAncestor__vtl(obj);
}

void UNO_DeviceSetup::DelAncestor__vtl(const BaseStatusObj* obj)
{
    if (Expr::GetProcessType() != EXPR_PROC_LOADER && obj->GetType() == EV_UTEST)
    {
        std::vector<BaseStatusObj*> ancs = getTestGroupAncs();
        if (ancs.size() == 1 && ancs.front() == obj) // becomes non top level object
            structureTC++;
    }
    BaseSymbol::DelAncestor__vtl(obj);
}

void UNO_DeviceSetup::SetExprChange__vtl(const EVO_Status& status, const Expr* expr)
{
    // cout << "SetExprChange__vtl=" << expr->GetName() << ", " << displayExpr(expr, ev_ShowExpr)
    //      << ", status=" << status.Print() << ", lookupid=" << expr->GetParentLookupId() << " processIsLoader=" << ((Expr::GetProcessType() == EXPR_PROC_LOADER) ? "T":"F") << std::endl;

    if (Expr::GetProcessType() == EXPR_PROC_LOADER
        || (!status.IsChangeBitSet(EVO_Status::ChangedExprEquation) && !status.IsChangeBitSet(EVO_Status::ChangedExprValue))
        || expr->GetParentLookupId() == InvalidId)
        return;

    auto name = expr->GetName();
    if (!name)
        return;

    // split name by '.'
    std::stringstream        strm(name);
    std::string              str;
    std::vector<std::string> names;
    while (std::getline(strm, str, '.'))
        names.push_back(str);

    // expects DeviceSetup.tag.exprname
    if (names.size() != 3)
        return;

    if (names.back() == pinExprName)
        notifyChange(VALUE_CHANGED, names[1]);
    else if (names.back() == valExprName)
    {
        auto row = findRow(names[1]);
        if (!row)
            return;
        if (isDeviceSetupTask(*row))
            notifyChange(STRUCTURE_CHANGED, names[1]);
        else // one row change
            notifyChange(VALUE_CHANGED, names[1]);
    }
}

namespace {
    // unlike other objects DeviceSetup nests, so a deletedSubObj in the local DeviceSetup is actually a changedSubObj to 
    // some above if it's another DeviceSetup or UUT_Block 
    // (checking in case we allow top-level DeviceSetups in other places in the future)
    EVO_Status GetAncStatus(BaseStatusObj* ancestor, const EVO_Status& status)
    {
        EVO_Status newStatus = status;
        if (ancestor->GetType() == EV_DEVICE_SETUP || ancestor->GetType() == EV_UTEST_BLOCK)
        {
            if (newStatus.IsChangeBitSet(EVO_Status::DeletedSubObj))
            {
                newStatus.ResetChangeBit(EVO_Status::DeletedSubObj);
                newStatus.SetChangeBit(EVO_Status::ChangedSubObj);
            }
        }
        return newStatus;
    }
}

// PURPOSE: If obj is being removed/overlay, need to modify the member data
void UNO_DeviceSetup::SetAncChange__vtl(BaseStatusObj* obj, const EVO_Status& status, EVO_StatusData* data)
{
        // cout << __FUNCTION__ << " " << GetName() << " from: " << (obj ? static_cast<BaseSymbol*>(obj)->GetName() : "self") << endl;
        
    DeviceSetupStatusData* deviceSetupStatusData(dynamic_cast<DeviceSetupStatusData*>(data));
    if (deviceSetupStatusData)
    {
        // Make a copy of the status data so that we can modify it
        DeviceSetupStatusData localDeviceSetupStatusData(*deviceSetupStatusData);
        if (obj && status.IsChangeBitSet(EVO_Status::DeletedSubObj))
        {
            if (!EV_CURTP->GetSymbolTable().IsInsideTableDestroy())
            {
                structureTC++;

                // const BaseSymbol* oldobj = static_cast<const BaseSymbol*>(obj);
                // if (oldobj->GetType() == EV_DEVICE_SETUP)
                //     notifyChange(STRUCTURE_CHANGED, "", true, obj);
            }
        }
        else if (status.IsChangeBitSet(EVO_Status::ChangedSubObj) && data && data->GetType() == EVO_StatusData::DeviceSetupStatusData)
        {
            if (obj)
            {
                // This notification was passed along from another DeviceSetup.
                // Find the in the row values and add that row to the tags
                int numRows = getNumRows();
                for (int rowIdx = 0; rowIdx < numRows; ++rowIdx)
                {
                    const UNO_DeviceSetupRow* setupRow = getRowConst(rowIdx);
                    if (isDeviceSetupTask(*setupRow) && obj == getDeviceSetup(*setupRow))
                    {          
                        if (localDeviceSetupStatusData.rowTag.empty())
                            localDeviceSetupStatusData.rowTag = setupRow->getTag();
                        else
                            localDeviceSetupStatusData.rowTag = setupRow->getTag() + ("." + localDeviceSetupStatusData.rowTag);
                        break;
                    }
                }
            }
            // There is a cache, update it
            if (getNumBlocks() > 0)
            {
                // If structure changed, rebuild caches
                if (localDeviceSetupStatusData.isStructureChange)
                    structureTC++;

                // if value changed, bump TC on single cache row
                else if (localDeviceSetupStatusData.isValueChange)
                {
                    auto tags = localDeviceSetupStatusData.rowTag;
                    int numBlocks = getNumBlocks();
                    bool done = false;
                    for (int blockIdx = 0; !done && blockIdx < numBlocks; ++blockIdx)
                    {
                        auto block = getBlock(blockIdx);
                        auto blockRows = allBlockRows(blockIdx);
                        int numBlockRows = static_cast<int>(blockRows.size());
                        for (int blockRowIdx = 0; !done && blockRowIdx < numBlockRows; ++blockRowIdx)
                        {
                            if (blockRows[blockRowIdx] == tags)
                            {
                                (*block->rowTagsTC[blockRowIdx].dref())++;
                                block->transactionCount++;
                                valueTC++;
                                done = true;
                            }
                        }
                    }
                }
            }
        }
        //
        // propagate notification upward
        int num = NumAncestors();
        for (int idx = 0; idx < num; ++idx)
        {
            BaseStatusObj* anc = GetAncestor(idx);
            auto newStatus = GetAncStatus(anc, status);
            anc -> SetAncChange(this, newStatus, dynamic_cast<EVO_StatusData*>(&localDeviceSetupStatusData));
        }
    }
    else
    {
        //
        // propagate notification upward
        int num = NumAncestors();
        for (int idx = 0; idx < num; ++idx)
        {
            BaseStatusObj* anc = GetAncestor(idx);
            auto newStatus = GetAncStatus(anc, status);
            anc -> SetAncChange(this, newStatus, data);
        }
    }
}

void UNO_DeviceSetup::DebugDump__vtl(FILE* file, unsigned int indent, const char*) const
{
    fprintf(file, "%sDebugDump of %s, %s:\n",
            EV_NS(Indent(indent)), EV_NS(ev_GetTypeStr(GetType())), EV_NS(GetDisplayName()));

    BaseSymbol::DebugDump__vtl(file, indent + 1);

    int numRows = getNumRows();
    fprintf(file, "%sNumber of Rows = %d\n", EV_NS(Indent(indent + 1)), numRows);
    for (int idx = 0; idx < numRows; ++idx)
    {
        auto row = getRow(idx);
        fprintf(file, "%sRow[%d]\n", EV_NS(Indent(indent + 2)), idx);
        if (!row->tag.IsNull())
            fprintf(file, "%s  Tag     = %s\n", EV_NS(Indent(indent + 2)), row->getTag());
        if (!row->task.IsNull())
            fprintf(file, "%s  Task    = %s\n", EV_NS(Indent(indent + 2)), row->getTask());
        Expr* expr = row->getPins();
        if (expr)
            fprintf(file, "%s  Pins    = %s\n", EV_NS(Indent(indent + 2)), expr->DisplayCell());
        expr = row->getValue();
        if (expr)
            fprintf(file, "%s  Value   = %s\n", EV_NS(Indent(indent + 2)), expr->DisplayCell());
        if (!row->comment.IsNull())
            fprintf(file, "%s  Comment = %s\n", EV_NS(Indent(indent + 2)), row->getComment());
    }

    int numBlocks = getNumBlocks();
    fprintf(file, "%sNumber of Blocks = %d\n", EV_NS(Indent(indent + 1)), numBlocks);
    for (int idx = 0; idx < numBlocks; ++idx)
    {
        fprintf(file, "%sBlock[%d]\n", EV_NS(Indent(indent + 2)), idx);
        auto block = getBlock(idx);
        fprintf(file, "%s  Property         = %d\n", EV_NS(Indent(indent + 2)), block->property);
        fprintf(file, "%s  BlockId          = %d\n", EV_NS(Indent(indent + 2)), block->blockId);
        fprintf(file, "%s  Pgid             = %d\n", EV_NS(Indent(indent + 2)), (int)block->pgid);
        fprintf(file, "%s  HasRTV           = %s\n", EV_NS(Indent(indent + 2)), (block->hasRTV ? "true" : "false"));
        auto tags = block->getRowTags();
        fprintf(file, "%s  Number of Tags = %ld\n", EV_NS(Indent(indent + 2)), tags.size());
        for (int tidx = 0; tidx < tags.size(); ++tidx)
            fprintf(file, "%s    Tag[%d] = %s\n", EV_NS(Indent(indent + 2)), tidx, tags[tidx].c_str());
    }

    fprintf(file, "%s needCacheRebuildTracker: IsCurrent = %s, HasError = %s\n", EV_NS(Indent(indent + 1)),
            (needCacheRebuildTracker.IsCurrent() ? "true" : "false"), (needCacheRebuildTracker.HasError() ? "true" : "false"));
    fprintf(file, "%s needDriverPrepTracker: IsCurrent = %s, HasError = %s\n", EV_NS(Indent(indent + 1)),
            (needDriverPrepTracker.IsCurrent() ? "true" : "false"), (needDriverPrepTracker.HasError() ? "true" : "false"));

    if (dumpTaskLookup)
    {
        fprintf(file, "-------------- Begin DeviceSetup Task Lookup Table ----------------------\n");
        std::string taskLookupDump(DeviceSetupLookup::GetTaskLookupAsYAML());
        fprintf(file, "%s\n", taskLookupDump.c_str());
        fprintf(file, "-------------- End DeviceSetup Task Lookup Table ----------------------\n");
    }

    fprintf(file, "%sEnd of DebugDump of %s, %s\n",
            EV_NS(Indent(indent)), EV_NS(ev_GetTypeStr(GetType())), EV_NS(GetName()));
}

/// @brief Traverse the rows and make sure this object and all its subordinate
/// DeviceSetup objects are valid.
///
/// @param fromGui Whether or not we abort without printing an advisory
///   on error.  The default is false.
///
/// @return Returns true if this objet and all its subordinate DeviceSetup objects
/// are valid, false otherwise.
bool UNO_DeviceSetup::rowsAreNonNull() const
{
    bool valid = true;

    int numRows = rows.LargestDefined() + 1;

    for (int rowIndex = 0; rowIndex < numRows; ++rowIndex)
    {
        const UNO_DeviceSetupRow* row = rows[rowIndex].dref();
        if (row == nullptr)
        {
            valid = false;
            break;
        }

        std::string task = row->getTask();
        if (task != "DeviceSetup")
        {
            // Row is a regular task.
            continue;
        }

        // Row is a DeviceSetup object.  Get it and process it.
        UNO_DeviceSetup* subSetup = getDeviceSetup(*row);
        if (subSetup == nullptr)
        {
            valid = false;
            break;
        }

        if (!subSetup->rowsAreNonNull())
        {
            // The subordinate DeviceSetup object has already logged its error.
            // No need to log it again here.
            valid = false;
            break;
        }
    }

    return valid;
}

/// @brief Get a DeviceSetup object from a UNO_DeviceSetupRow.
///
/// @param row A const reference to a UNO_DeviceSetupRow object.
///
/// @return Returns a pointer to a UNO_DeviceSetup object on success,
/// nullptr on failure.
UNO_DeviceSetup* UNO_DeviceSetup::getDeviceSetup(const UNO_DeviceSetupRow& row) const
{
    UNO_DeviceSetup* setupObject = nullptr;

    // Row is a DeviceSetup object.
    Expr* expression = row.getValue();
    if (expression == nullptr)
        return setupObject; // nullptr

    setupObject
        = static_cast<UNO_DeviceSetup*>(expression->GetObjectRefValue().dref());

    return setupObject;
}

//------------------------------------------------------------------------------
// UNO_DeviceSetupRow class
//------------------------------------------------------------------------------

UNO_DeviceSetupRow::UNO_DeviceSetupRow()
    : BaseSharedObject()
{
}

UNO_DeviceSetupRow::~UNO_DeviceSetupRow()
{
    tag.free();
    task.free();
    comment.free();
    delete pins.dref();
    delete value.dref();
}

UNO_DeviceSetupRow::UNO_DeviceSetupRow(const UNO_DeviceSetupRow& row, const UNO_DeviceSetup& parent)
    : BaseSharedObject()
    , tag(row.tag, BASE_SHARED_SHMINFO)
    , task(row.task, BASE_SHARED_SHMINFO)
    , comment(row.comment, BASE_SHARED_SHMINFO)
{
    Expr* expr = nullptr;
    if (row.getPins())
        expr = row.getPins();

        createPinsExpr(parent, expr);

    expr = row.getValue();
    if (expr)
        createValueExpr(parent, expr);
}

Expr* UNO_DeviceSetupRow::createPinsExpr(const UNO_DeviceSetup& parent, Expr* src)
{
    Expr* expr = getPins();
    if (!expr)
    {
        const char*         name = tag.GetString();
        const SharedString* str1 = (name ? EV_CURTP->GetSharedStringTable().Submit(parent.GetType(), name) : nullptr);
        const SharedString* str2 = EV_CURTP->GetSharedStringTable().Submit(parent.GetType(), "Pins");
        if (src)
            expr = new (BASE_SHARED_SHMINFO) Expr(*src, parent, str1, str2);
        else
            expr = new (BASE_SHARED_SHMINFO) Expr(parent, str1, str2);
        expr->FixType(EXPR_PIN);
        pins = *expr;
    }
    return expr;
}

Expr* UNO_DeviceSetupRow::createValueExpr(const UNO_DeviceSetup& parent, Expr* src)
{
    Expr* expr = getValue();
    if (!expr)
    {
        const char*         name = tag.GetString();
        const SharedString* str1 = (name ? EV_CURTP->GetSharedStringTable().Submit(parent.GetType(), name) : nullptr);
        const SharedString* str2 = EV_CURTP->GetSharedStringTable().Submit(parent.GetType(), "Value");
        if (src)
            expr = new (BASE_SHARED_SHMINFO) Expr(*src, parent, str1, str2);
        else
        {
            expr = new (BASE_SHARED_SHMINFO) Expr(parent, str1, str2);
            try
            {
                DeviceSetupLookup::TaskInfo info = DeviceSetupLookup::getTaskInfo(getTask());
                if (!info.exprType.empty())
                    expr->FixType(info.exprType.c_str());
            }
            catch (const std::exception& e)
            {
            }
        }
        value = *expr;
    }
    return expr;
}


//------------------------------------------------------------------------------
// SetupCacheBlock class
//------------------------------------------------------------------------------

SetupCacheBlock::SetupCacheBlock(int blkId, DeviceSetupLookup::TaskCategory cat)
    : BaseSharedObject()
    , rowTags(BASE_SHARED_SHMINFO)
    , rowTagsTC(BASE_SHARED_SHMINFO)
    , property(0)
    , blockId(blkId)
    , hasRTV(false)
    , transactionCount(EVG_PWT_CHANGE) // set the EVG_PWT_CHANGE global flag when counter gets bumped
    , taskCategory(cat)
{
}

SetupCacheBlock::~SetupCacheBlock()
{
    int num = getNumTagsTC();
    for (int idx = 0; idx < num; ++idx)
        delete rowTagsTC[idx].dref();
    rowTagsTC.Zap();
}

int SetupCacheBlock::getNumTags() const
{
    return rowTags.LargestDefined() + 1;
}

int SetupCacheBlock::getNumTagsTC() const
{
    return rowTagsTC.LargestDefined() + 1;
}

std::vector<std::string> SetupCacheBlock::getRowTags() const
{
    std::vector<std::string> tags;
    int                      num = getNumTags();
    for (int idx = 0; idx < num; ++idx)
    {
        const char* tag = rowTags.Get(idx);
        if (tag)
            tags.push_back(tag);
    }
    return tags;
}

std::string SetupCacheBlock::GetLastRowTag() const
{
    int numTags = getNumTags();
    if (numTags <= 0)
        return "";

    return rowTags.Get((numTags - 1));
}

// This is a mini resolve so the GUI has a cache to tell it where the 
// breakpoints go. Error messages will be skipped in this resolve, so we
// won't mark the main transaction counter as current. That way the resolve
// will run again when the flow executes.
void UNO_DeviceSetup::miniExecPrepForBreakpoints()
{
    if (guiResolveTracker.IsCurrent() || guiResolveTracker.HasError())
        return; // Nothing to do here

    if (resolve(true))
        guiResolveTracker.MakeCurrent();
    else
        guiResolveTracker.FlagError();
}


/// @brief Resolve all the globlal cache blocks (if needed) and the cache blocks
/// for the current flow node (if needed).
///
/// @return Returns true on success, false on failure.
bool UNO_DeviceSetup::resolve(bool fromGui)
{
    // Internal-only timer
    Region_Timer rt("UNO_DeviceSetup::resolve", __FILE__, __LINE__, this);

    bool          successful = true;

    successful = rowsAreNonNull();
    if (!successful)
    {
        // We can't proceed in this case.
        ResolveAdvisory(
            "Cannot resolve cache due to NULL rows.");
        return successful; // false
    }

    const std::vector<std::string> flatRows = flattenDeviceSetup("", fromGui);
    successful                        = (rows.LargestDefined() > -1) ? flatRows.size() : true;

    std::vector<std::vector<std::string>> blocks;
    if ((successful) || (!fromGui))
    {
        blocks     = identifySyncPointBlocks(flatRows, fromGui);
        successful = (rows.LargestDefined() > -1) ? (blocks.size() > 0) : true;
    }

    if ((successful) || (!fromGui))
        successful = trimDuplicates(blocks, fromGui);

    PropertyBlocks propertyBlocks;
    if ((successful) || (!fromGui))
    {
        propertyBlocks = identifyPropertyBlocks(blocks, fromGui);
        successful     = (rows.LargestDefined() > -1) ? (propertyBlocks.size() > 0) : true;
    }

    if ((successful) || (!fromGui))
    {
        setupCache.Zap();
        successful &= populateSetupCache(propertyBlocks, fromGui);
    }

    notifyChange(CACHE_REBUILT);

    return successful;
}

/// @brief Recursively go through all rows in a UNO_DeviceSetup object and
/// concatenate them all into one std::vector that contains the full names of
/// the tags of the rows.
///
/// @details This function is called as part of ExecPrep__vtl to traverse all
/// the members of the rows variable and concatenate them.  Each element of the
/// rows member of the UNO_DeviceSetup object is examined.  If the element is a
/// task, its full tag is added to the output vector.  If it is a UNO_DeviceSetup
/// object, this function is called recursively on the object to get another
/// vector of tags that will be concatenated to the output.
///
/// @param currentTag The tag the parent caller is currently working with.
/// @param fromGui Whether or not we abort without printing an advisory
///   on error.  The default is false.
///
/// @return Returns a std:vector of std::strings with the full tag names of the
/// rows.
const std::vector<std::string> UNO_DeviceSetup::flattenDeviceSetup(const std::string& currentTag, bool fromGui)
{
    UNO_DeviceSetup& deviceSetup = *this;

    int                      numRows        = rows.LargestDefined() + 1;
    std::vector<std::string> outputRows     = std::vector<std::string>(0);
    int                      outputRowIndex = 0;

    for (int rowIndex = 0; rowIndex < numRows; ++rowIndex)
    {
        const UNO_DeviceSetupRow* row = rows[rowIndex].dref();
        if (row == nullptr)
        {
            if (fromGui)
            {
                outputRows.clear();
                break;
            }

            DeviceSetupRowError(std::to_string(rowIndex), EV_NS(GetDisplayName()));
            continue;
        }

        std::string rowTag = (row->getTag()) ?: "";
        if (currentTag != "")
            rowTag = currentTag + "." + rowTag;

        std::string task = (row->getTask()) ?: "";
        if (task != "DeviceSetup")
        {
            // Row is a regular task.  This is the normal case.
            outputRows.push_back(rowTag);
            ++outputRowIndex;
            continue; // No futher processing is necessary.
        }

        // Row is a DeviceSetup object.  Get it and process it.
        UNO_DeviceSetup* subSetup = getDeviceSetup(*row);
        if (subSetup == nullptr)
        {
            // We want to continue as much as we can of this step for the
            // GUI, so don't alert the user and just move on to the next
            // thing.
            if (fromGui)
                continue;

            DeviceSetupRowError(rowTag, EV_NS(GetDisplayName()));
            continue;
        }

        std::vector<std::string> flattenedRows = subSetup->flattenDeviceSetup(rowTag, fromGui);

        int flattenedRowsSize = flattenedRows.size();
        int newOutputSize     = outputRowIndex + flattenedRowsSize;
        outputRows.resize(newOutputSize);

        for (int flattenedRowIndex = 0; flattenedRowIndex < flattenedRowsSize; ++flattenedRowIndex)
            outputRows[outputRowIndex++] = flattenedRows[flattenedRowIndex];
    }

    return outputRows;
}

/// @brief Go through flatRows and divide it into blocks separated by the tasks
/// that are sync points.
///
/// @param flatRows A vector of strings containing the full tag names of all
///   the rows.
/// @param fromGui Whether or not we abort without printing an advisory
///   on error.  The default is false.
///
/// @return Returns a vector of vectors of strings.  The top level vector
/// identifies the blocks, the second level vector identifies the tags of the
/// rows.
std::vector<std::vector<std::string>> UNO_DeviceSetup::identifySyncPointBlocks(
    const std::vector<std::string>& flatRows, bool fromGui)
{
    UNO_DeviceSetup&                         deviceSetup = *this;
    std::vector<std::vector<std::string>> outputBlocks(0);
    int                                   numRows = flatRows.size();
    if (numRows == 0)
    {
        // Nothing to do.  Bail.
        return outputBlocks; // empty blocks
    }

    int blockIndex = 0;
    outputBlocks.resize(1);
    std::vector<std::string>* activeRowTags      = &outputBlocks[0];
    int                       activeRowTagsIndex = 0;

    for (int rowIndex = 0; rowIndex < numRows; ++rowIndex)
    {
        std::string taskName = flatRows[rowIndex];
        if (!taskIsSyncPoint(taskName, fromGui))
        {
            // Normal case.
            activeRowTags->resize(activeRowTagsIndex + 1);
            (*activeRowTags)[activeRowTagsIndex++] = taskName;
        }
        else
        {
            // Task is a sync point.  If the current block has rows in it,
            // start a new block, put the row in it, then start another block.
            // If the current block is empty, add this row to it, then start
            // another block.
            if (activeRowTagsIndex > 0)
            {
                // Current block has rows in it.  Normal case.
                // Add the row to its own block.
                ++blockIndex;
                outputBlocks.resize(blockIndex + 1);
                activeRowTags = &outputBlocks[blockIndex];
                activeRowTags->resize(1);
                (*activeRowTags)[0] = taskName;
            }
            else
            {
                // Current block is empty.
                // Set the one row in this block to this row.
                activeRowTags->resize(1);
                (*activeRowTags)[0] = taskName;
            }

            if (rowIndex < numRows - 1)
            {
                // Get the next block.
                ++blockIndex;
                outputBlocks.resize(blockIndex + 1);
                activeRowTags      = &outputBlocks[blockIndex];
                activeRowTagsIndex = 0;
                activeRowTags->resize(1);
            }
        }
    }

    return outputBlocks;
}

/// @brief Look up the task by its tag name and determine whether or not it's a
/// sync point.
///
/// @param tagName The full tag name of the row.
/// @param fromGui Whether or not we abort without printing an advisory
///   on error.  The default is false.
///
/// @return Returns true if the task is a sync point, false if not.
bool UNO_DeviceSetup::taskIsSyncPoint(const std::string& tagName, bool fromGui)
{
    UNO_DeviceSetup&          deviceSetup    = *this;
    bool                   isSyncPoint = false;
    const UNO_DeviceSetupRow* row         = getRowByTag(tagName);
    if (row == nullptr)
    {
        if (!fromGui)
        {
            DeviceSetupRowError(tagName, EV_NS(GetDisplayName()));
        }

        return isSyncPoint; // false
    }
    std::string taskName = (row->getTask()) ?: "";

    try
    {
        isSyncPoint = DeviceSetupLookup::getTaskInfo(taskName).isSyncPoint;
    }
    catch (std::exception&)
    {
        if (!fromGui)
        {
            TaskInfoError(taskName, EV_NS(GetDisplayName()));
        }
    }

    return isSyncPoint;
}

/// @brief Remove the duplicate rows from each of the cache blocks.
///
/// @param syncPointBlocks The sync point-delineated blocks of vectors of
///   strings.
/// @param fromGui Whether or not we abort without printing an advisory
///   on error.  The default is false.
///
/// @return Returns true on success, false on failure.
bool UNO_DeviceSetup::trimDuplicates(
    std::vector<std::vector<std::string>>& syncPointBlocks, bool fromGui)
{
    UNO_DeviceSetup& deviceSetup   = *this;
    bool          successful = true;

    int numBlocks = syncPointBlocks.size();

    for (int blockIndex = 0; blockIndex < numBlocks; ++blockIndex)
    {
        std::vector<std::string>& activeRowTags = syncPointBlocks[blockIndex];
        int                       numRows       = activeRowTags.size();
        for (int rowIndex = 0; rowIndex < numRows; ++rowIndex)
        {
            UNO_DeviceSetupRow const* row
                = deviceSetup.getRowByTag(activeRowTags[rowIndex]);
            if (row == nullptr)
            {
                if (!fromGui)
                {
                    DeviceSetupRowError(activeRowTags[rowIndex], EV_NS(deviceSetup.GetDisplayName()));
                }

                successful = false;
                return successful; // false
            }
            std::string rowTaskName = (row->getTask()) ?: "";
            std::string rowTagName  = activeRowTags[rowIndex];
            EV_Pgid     rowPins     = (row->getPins())
                                  ? row->getPins()->GetPgid()
                                  : EV_Pgid();

            bool rowIsDuplicate = false;
            if (taskRequiresPins(rowTagName, fromGui))
            {
                for (int candidateIndex = rowIndex + 1;
                     candidateIndex < numRows;
                     ++candidateIndex)
                {
                    UNO_DeviceSetupRow const* possibleDup
                        = deviceSetup.getRowByTag(activeRowTags[candidateIndex]);
                    if (possibleDup == nullptr)
                    {
                        if (!fromGui)
                        {
                            DeviceSetupRowError(activeRowTags[rowIndex], EV_NS(deviceSetup.GetDisplayName()));
                        }

                        successful = false;
                        return successful; // false
                    }
                    std::string possibleDupTaskName
                        = (possibleDup->getTask()) ?: "";
                    EV_Pgid possibleDupPins = (possibleDup->getPins())
                                                  ? possibleDup->getPins()->GetPgid()
                                                  : EV_Pgid();
                    if ((possibleDupTaskName == rowTaskName)
                        && (possibleDupPins == rowPins))
                    {
                        rowIsDuplicate = true;
                        break;
                    }
                }
            }
            // else Rows that don't require pins cannot be duplicates.

            if (rowIsDuplicate)
            {
                activeRowTags.erase(activeRowTags.begin() + rowIndex);
                // We now need to consider this row again, so decrement
                // our index.
                --rowIndex;
                // We have fewer rows to consider now, so decrement our bound.
                --numRows;
            }
        }
    }

    return successful;
}

/// Create a vector of vectors of tags where the top-level vector is delineated
/// by sync point and then by task category in order of encounter.
///
/// @param syncPointBlocks A vector of vectors of strings holding the tags of
///   the rows where the top-level vector is delineated by sync points.
/// @param fromGui Whether or not we abort without printing an advisory
///   on error.  The default is false.
///
/// @return Returns a PropertyBlocks object that has the blocks broken down.
PropertyBlocks UNO_DeviceSetup::identifyPropertyBlocks(std::vector<std::vector<std::string>>& syncPointBlocks, bool fromGui)
{
    UNO_DeviceSetup&  deviceSetup           = *this;
    PropertyBlocks propertyBlocks     = PropertyBlocks();
    int            numSyncPointBlocks = syncPointBlocks.size();

    for (int syncPointBlockIndex = 0; syncPointBlockIndex < numSyncPointBlocks; ++syncPointBlockIndex)
    {
        // Go through all the rows in the block and divide them by task.
        std::vector<std::string> const& syncPointBlockTags = syncPointBlocks[syncPointBlockIndex];
        int numSyncPointBlockTags = syncPointBlockTags.size();

        std::map<DeviceSetupLookup::TaskCategory, std::vector<std::string>> categoryMap
            = std::map<DeviceSetupLookup::TaskCategory, std::vector<std::string>>();
        std::vector<DeviceSetupLookup::TaskCategory> categoryOrder
            = std::vector<DeviceSetupLookup::TaskCategory>();

        for (int tagIndex = 0; tagIndex < numSyncPointBlockTags; ++tagIndex)
        {
            const std::string&     tagName = syncPointBlockTags[tagIndex];
            UNO_DeviceSetupRow const* row     = deviceSetup.getRowByTag(tagName);
            if (row == nullptr)
            {
                if (fromGui)
                    return propertyBlocks;

                DeviceSetupRowError(tagName, EV_NS(deviceSetup.GetDisplayName()));
                continue;
            }

            std::string taskName = (row->getTask() ?: "");
            try
            {
                const DeviceSetupLookup::TaskInfo& taskInfo = DeviceSetupLookup::getTaskInfo(taskName);
                categoryMap[taskInfo.taskCategory].push_back(tagName);

                std::vector<DeviceSetupLookup::TaskCategory>::iterator it = std::find(categoryOrder.begin(), categoryOrder.end(), taskInfo.taskCategory);
                if (it == categoryOrder.end())
                    categoryOrder.push_back(taskInfo.taskCategory);
            }
            catch (std::exception&)
            {
                if (fromGui)
                    return propertyBlocks;

                TaskInfoError(taskName, EV_NS(deviceSetup.GetDisplayName()));
            }
        }

        // Add the items in the map according to the order in which they
        // were encountered above.
        int numCategoryBlocks = categoryMap.size();
        for (int tagBlock = 0; tagBlock < numCategoryBlocks; ++tagBlock)
        {
            DeviceSetupLookup::TaskCategory    taskCategory = categoryOrder[tagBlock];
            std::vector<std::string> const& blockTags    = categoryMap[taskCategory];
            propertyBlocks.push_back(std::make_pair(taskCategory, blockTags));
        }
    }

    return propertyBlocks;
}

/// @brief Look up the task by its tag name and determine whether or not it
/// requires pins.
///
/// @param tagName The full tag name of the row.
/// @param fromGui Whether or not we abort without printing an advisory
///   on error.  The default is false.
///
/// @return Returns true if the task requires pins, false if not.
bool UNO_DeviceSetup::taskRequiresPins(const std::string& tagName, bool fromGui)
{
    UNO_DeviceSetup&          deviceSetup     = *this;
    bool                   requiresPins = false;
    const UNO_DeviceSetupRow* row          = deviceSetup.getRowByTag(tagName);
    if (row == nullptr)
    {
        if (!fromGui)
        {
            DeviceSetupRowError(tagName, EV_NS(deviceSetup.GetDisplayName()));
        }

        return requiresPins; // false
    }
    std::string taskName = (row->getTask()) ?: "";

    try
    {
        requiresPins = DeviceSetupLookup::getTaskInfo(taskName).hasPins;
    }
    catch (std::runtime_error & e)
    {
        if (!fromGui)
        {
            TaskInfoError(taskName, EV_NS(deviceSetup.GetDisplayName()));
        }
    }

    return requiresPins;
}

/// @brief Get a UNO_DeviceSetupRow given the row's tag name.  This function will
/// be needed by the per-node resolve when processing SetupCacheBlock.
///
/// @param rowTag A hierarchical reference in the form tag.tag.tag ...

/// Returns the UNO_DeviceSetupRow corresponding to the tag name.
UNO_DeviceSetupRow const* UNO_DeviceSetup::getRowByTag(std::string const& rowTag) const
{
    const UNO_DeviceSetupRow* returnValue = nullptr;

    if (rowTag == "")
    {
        return returnValue; // nullptr
    }

    size_t      dotPosition  = rowTag.find(".");
    std::string objectName   = rowTag;
    std::string tagRemaining = "";
    if (dotPosition != std::string::npos)
    {
        objectName   = rowTag.substr(0, dotPosition);
        tagRemaining = rowTag.substr(dotPosition + 1);
    }

    int numRows = rows.LargestDefined() + 1;
    for (int rowIndex = 0; rowIndex < numRows; ++rowIndex)
    {
        const UNO_DeviceSetupRow* row = rows[rowIndex].dref();
        if (row == nullptr)
            continue;

        const char* rowTag = row->getTag() ?: "";
        if (objectName == rowTag)
        {
            if (dotPosition != std::string::npos)
            {
                // Object at this level is a DeviceSetup object.  Get it and call this
                // method on that object with the remainder of the string.
                UNO_DeviceSetup* subSetup = getDeviceSetup(*row);
                if (subSetup == nullptr)
                    continue;

                returnValue = subSetup->getRowByTag(tagRemaining);
            }
            else
            {
                // This is the final level.  Get the row.
                returnValue = row;
            }

            break;
        }
    }

    return returnValue;
}

int UNO_DeviceSetup::getRowIndexByTag(std::string const& rowTag) const
{
    size_t dotPosition  = rowTag.find(".");
    std::string tagName = rowTag.substr(0, dotPosition);
    std::string tagRemaining = (dotPosition != std::string::npos) ? rowTag.substr(dotPosition + 1) : "";

    int numRows = getNumRows();
    int overallCount = 0;
    for (int index = 0; index < numRows; ++index)
    {
        UNO_DeviceSetupRow* row = getRow(index);
        if (!row) continue; // should not happen
        std::string rowTagName = row->getTag();
        std::string rowTask = row->getTask();
        UNO_DeviceSetup* deviceSetup = (rowTask == "DeviceSetup") ? getDeviceSetup(*row) : nullptr;

        // Match, we are done
        if (rowTagName == tagName && tagRemaining.empty())
            return overallCount;

        ++overallCount; // add one for this line

        if (deviceSetup)
        {
            if (rowTagName == tagName)
                return overallCount + deviceSetup->getRowIndexByTag(tagRemaining);
            else
                overallCount += deviceSetup->getNumRows();
        }
    }
    return -1;
}

/// Add the pins in one pin group to another.
///
/// @param destination The previously allocated EV_Pgid to add pins to.
/// @param source The previously allocated EV_Pgid to add pins from.
///
/// @return Returns a reference to destination.
EV_Pgid& addPgid(EV_Pgid& destination, const EV_Pgid& source)
{
    ev_PG_Union_Equals(destination.GetGroupIndex(), source.GetGroupIndex());
    return destination;
}

/// Calculate the Pin information that is missing from one PinMap given another.
///
/// @param haystack The PinMap that we're searching within.
/// @param needle The PinMap whose contents we're searching for.
///
/// @return Returns a PinMap of the contents of needle that were not found in
/// haystack.
PinMap getMissingPins(PinMap& haystack, const PinMap& needle)
{
    PinMap missing;
    for (const auto &pinAndTags : needle)
    {
        const EV_Pgid &pin = pinAndTags.first;
        const std::set<std::string> &needleTags = pinAndTags.second;
        const auto &haystackTags = haystack.find(pin);
        if (haystackTags == haystack.end())
        {
            missing[pin] = needleTags;
        }
    }

    return missing;
}

/// @brief Determine whether or not a new task and set of pins is in conflict
/// with the rest of the setup in a block.
///
/// @param deviceSetupName The name of the DUT Setup object being resolved.
/// @param rowTag The tag of the current row being examined.
/// @param taskName The name of the task.  Only tasks that have the possibility
///   of conflict will be considered.  All others will be ignored.
/// @param pins A EV_Pgid with the pins for the row of this task.
/// @param fromGui Whether or not this call is being made from the GUI.
/// @param removeSupplyPins A PinMap with the union of pins for all
///   RemoveSupply tasks thus far.  This parameter will be updated if the
///   taskName is "RemoveSupply".
/// @param applyVoltagePins A PinMap with the union of pins for all
///   SetVoltage tasks thus far.  This parameter will be updated if the
///   taskName is "SetVoltage".
/// @param applyCurrentPins A PinMap with the union of pins for all
///   SetCurrent tasks thus far.  This parameter will be updated if the
///   taskName is "SetCurrent".
/// @param maxExpectedVoltagePins A PinMap with the union of pins for all
///   MaxExpectedVoltage tasks thus far.  This parameter will be updated if the
///   taskName is "MaxExpectedVoltage".
/// @param maxExpectedCurrentPins A PinMap with the union of pins for all
///   MaxExpectedCurrent tasks thus far.  This parameter will be updated if the
///   taskName is "MaxExpectedCurrent".
/// @param maxAllowedCurrentPins A PinMap with the union of pins for all
///   MaxAllowedCurrent tasks thus far.  This parameter will be updated if the
///   taskName is "MaxAllowedCurrent".
/// @param minAllowedCurrentPins A PinMap with the union of pins for all
///   MinAllowedCurrent tasks thus far.  This parameter will be updated if the
///   taskName is "MinAllowedCurrent".
/// @param maxAllowedVoltagePins A PinMap with the union of pins for all
///   MaxAllowedVoltage tasks thus far.  This parameter will be updated if the
///   taskName is "MaxAllowedVoltage".
/// @param minAllowedVoltagePins A PinMap with the union of pins for all
///   MinAllowedVoltage tasks thus far.  This parameter will be updated if the
///   taskName is "MinAllowedVoltage".
///
/// @return Returns true if the input taskName and pins conflict with the
/// current sets of pins, false otherwise.
bool doesTaskConflict(
    const std::string deviceSetupName, const std::string& rowTag,
    const std::string& taskName, const EV_Pgid& pins,
    bool fromGui,
    PinMap& removeSupplyPins, PinMap& applyVoltagePins,
    PinMap& applyCurrentPins,
    PinMap& maxExpectedVoltagePins,
    PinMap& maxExpectedCurrentPins, PinMap& maxAllowedCurrentPins,
    PinMap& minAllowedCurrentPins, PinMap& maxAllowedVoltagePins,
    PinMap& minAllowedVoltagePins)
{
    bool returnValue = false;

    if (taskName == "RemoveSupply")
    {
        PinMap applyVoltagePinsIntersection  = pgidPinMapIntersection(pins, applyVoltagePins);
        PinMap applyCurrentPinsIntersection  = pgidPinMapIntersection(pins, applyCurrentPins);

        if (applyVoltagePinsIntersection.size() > 0)
        {
            if (!fromGui)
            {
                displayFaultErrorMessages(
                    deviceSetupName, rowTag, applyVoltagePinsIntersection,
                    "The RemoveSupply and SetVoltage tasks cannot be resolved together");
            }
            returnValue = true;
        }
        if (applyCurrentPinsIntersection.size() > 0)
        {
            if (!fromGui)
            {
                displayFaultErrorMessages(
                    deviceSetupName, rowTag, applyCurrentPinsIntersection,
                    "The RemoveSupply and SetCurrent tasks cannot be resolved together");
            }
            returnValue = true;
        }
        addPinsToPinMap(pins, rowTag, removeSupplyPins);
    }
    else if (taskName == "SetVoltage")
    {
        PinMap removeSupplyPinsIntersection       = pgidPinMapIntersection(pins, removeSupplyPins);
        PinMap maxExpectedCurrentPinsIntersection = pgidPinMapIntersection(pins, maxExpectedCurrentPins);
        PinMap applyCurrentPinsIntersection       = pgidPinMapIntersection(pins, applyCurrentPins);

        if (removeSupplyPinsIntersection.size() > 0)
        {
            if (!fromGui)
            {
                displayFaultErrorMessages(
                    deviceSetupName, rowTag, removeSupplyPinsIntersection,
                    "The SetVoltage and RemoveSupply tasks cannot be resolved together");
            }
            returnValue = true;
        }
        if (maxExpectedCurrentPinsIntersection.size() > 0)
        {
            if (!fromGui)
            {
                displayFaultErrorMessages(
                    deviceSetupName, rowTag, maxExpectedCurrentPinsIntersection,
                    "The SetVoltage is a voltage setup task, while the MaxExpectedCurrent "
                    "is a current setup task.  Therefore these tasks cannot be resolved together");
            }
            returnValue = true;
        }
        if (applyCurrentPinsIntersection.size() > 0)
        {
            if (!fromGui)
            {
                displayFaultErrorMessages(
                    deviceSetupName, rowTag, applyCurrentPinsIntersection,
                    "The SetVoltage and SetCurrent tasks cannot be resolved together");
            }
            returnValue = true;
        }

        addPinsToPinMap(pins, rowTag, applyVoltagePins);
    }
    else if (taskName == "SetCurrent")
    {
        PinMap removeSupplyPinsIntersection       = pgidPinMapIntersection(pins, removeSupplyPins);
        PinMap maxExpectedVoltagePinsIntersection = pgidPinMapIntersection(pins, maxExpectedVoltagePins);
        PinMap applyVoltagePinsIntersection       = pgidPinMapIntersection(pins, applyVoltagePins);

        if (removeSupplyPinsIntersection.size() > 0)
        {
            if (!fromGui)
            {
                displayFaultErrorMessages(
                    deviceSetupName, rowTag, removeSupplyPinsIntersection,
                    "The SetCurrent and RemoveSupply tasks cannot be resolved together");
            }
            returnValue = true;
        }
        if (maxExpectedVoltagePinsIntersection.size() > 0)
        {
            if (!fromGui)
            {
                displayFaultErrorMessages(
                    deviceSetupName, rowTag, maxExpectedVoltagePinsIntersection,
                    "The SetCurrent is a current setup task, while the MaxExpectedVoltage "
                    "is a voltage setup task.  Therefore these tasks cannot be resolved together");
            }
            returnValue = true;
        }
        if (applyVoltagePinsIntersection.size() > 0)
        {
            if (!fromGui)
            {
                displayFaultErrorMessages(
                    deviceSetupName, rowTag, applyVoltagePinsIntersection,
                    "The SetCurrent and SetVoltage tasks cannot be resolved together");
            }
            returnValue = true;
        }

        addPinsToPinMap(pins, rowTag, applyCurrentPins);
    }
    else if (taskName == "MaxExpectedCurrent")
    {
        PinMap applyVoltagePinsIntersection  = pgidPinMapIntersection(pins, applyVoltagePins);

        if (applyVoltagePinsIntersection.size() > 0)
        {
            if (!fromGui)
            {
                displayFaultErrorMessages(
                    deviceSetupName, rowTag, applyVoltagePinsIntersection,
                    "The SetVoltage is a voltage setup task, while the MaxExpectedCurrent "
                    "is a current setup task.  Therefore these tasks cannot be resolved together");
            }
            returnValue = true;
        }

        addPinsToPinMap(pins, rowTag, maxExpectedCurrentPins);
    }
    else if (taskName == "MaxExpectedVoltage")
    {
        PinMap applyCurrentPinsIntersection  = pgidPinMapIntersection(pins, applyCurrentPins);

        if (applyCurrentPinsIntersection.size() > 0)
        {
            if (!fromGui)
            {
                displayFaultErrorMessages(
                    deviceSetupName, rowTag, applyCurrentPinsIntersection,
                    "The SetCurrent is a current setup task, while the MaxExpectedVoltage "
                    "is a voltage setup task.  Therefore these tasks cannot be resolved together");
            }
            returnValue = true;
        }
        addPinsToPinMap(pins, rowTag, maxExpectedVoltagePins);
    }
    // These next 4 will be used in checks after all tasks have been added.
    else if (taskName == "MaxAllowedCurrent")
    {
        addPinsToPinMap(pins, rowTag, maxAllowedCurrentPins);
    }
    else if (taskName == "MinAllowedCurrent")
    {
        addPinsToPinMap(pins, rowTag, minAllowedCurrentPins);
    }
    else if (taskName == "MaxAllowedVoltage")
    {
        addPinsToPinMap(pins, rowTag, maxAllowedVoltagePins);
    }
    else if (taskName == "MinAllowedVoltage")
    {
        addPinsToPinMap(pins, rowTag, minAllowedVoltagePins);
    }
    // else this is not a task we care about, so there's no conflict here.

    return returnValue;
}

/// @brief Go through the property blocks and use them to initialize the
/// setupCache array of the UNO_DeviceSetup object.
///
/// @param propertyBlocks A propertyBlocks structure that holds the details of
///   the blocks to add, broken down by sync point and task category.
/// @param fromGui Whether or not we abort without printing an advisory
///   on error.  The default is false.
///
/// @return Returns true on success, false on failure.
bool UNO_DeviceSetup::populateSetupCache(PropertyBlocks const& propertyBlocks, bool fromGui)
{
    int  blockIndex  = 0;
    bool returnValue = true;

    for (const auto& propertyBlock : propertyBlocks)
    {
        DeviceSetupLookup::TaskCategory taskCategory = propertyBlock.first;
        const std::vector<std::string>& tags         = propertyBlock.second;

        PinMap removeSupplyPins;
        PinMap applyVoltagePins;
        PinMap applyCurrentPins;
        PinMap maxExpectedVoltagePins;
        PinMap maxExpectedCurrentPins;
        PinMap maxAllowedCurrentPins;
        PinMap minAllowedCurrentPins;
        PinMap maxAllowedVoltagePins;
        PinMap minAllowedVoltagePins;

        setupCache[blockIndex]                   = new (BASE_SHARED_SHMINFO) SetupCacheBlock(nextBlockId++, taskCategory);
        SetupCacheBlock*         activeBlock     = setupCache[blockIndex].dref();
        ShmStringArray&          activeRowTags   = activeBlock->rowTags;
        TransactionCounterArray& activeRowTagsTC = activeBlock->rowTagsTC;
        int                      tagIndex        = 0;

        activeRowTagsTC.PreSize(tags.size());
        if (nextBlockId == 0)
        {
            // Wrap-around.  Block ID 0 is invalid, so reset.
            nextBlockId = 1;
        }
        std::set<EV_Pgid> blockPins;
        for (const auto& tag : tags)
        {
            UNO_DeviceSetupRow const* row = getRowByTag(tag);
            if (row == nullptr)
                return false;

            if (row->getPins())
            {
                blockPins.insert(row->getPins()->GetPgid());
            }

            if ((row->getPins()) && (row->getPins()->IsRunTimeVariant()))
            {
                if (fromGui)
                    return false;

                std::string errorMessage
                    = std::string("Pins for row '") + tag
                      + "' are runtime variant in '" + EV_NS(GetDisplayName()) + "'";
                UTL_ReportError(UTL_ERR_GENERIC_ADVISORY, errorMessage.c_str());
                returnValue = false;
                continue;
            }

            if ((row->getValue()) && (row->getValue()->IsRunTimeVariant()))
            {
                activeBlock->hasRTV = true;
            }

            activeRowTags.Submit(tagIndex, tag.c_str());
            activeRowTagsTC[tagIndex]
                = new (BASE_SHARED_SHMINFO) LTXC::TransactionCounterShm(EVG_PWT_CHANGE);
            ++tagIndex;

            // Error check
            EV_Pgid pins = (row->getPins())
                         ? row->getPins()->GetPgid()
                         : EV_Pgid();
            std::string taskName = (row->getTask()) ?: "";
            returnValue &= !doesTaskConflict(
                EV_NS(GetDisplayName()), tag, taskName, pins, fromGui,
                removeSupplyPins, applyVoltagePins,
                applyCurrentPins,
                maxExpectedVoltagePins,
                maxExpectedCurrentPins, maxAllowedCurrentPins,
                minAllowedCurrentPins, maxAllowedVoltagePins,
                minAllowedVoltagePins);
        }

        std::string deviceSetupName = (EV_NS(GetDisplayName())) ?: "";
        // Check for situations where we don't have enough information for a
        // complete setup.
        PinMap allowedCurrentPins = minAllowedCurrentPins; // Copy
        pinMapAdd(allowedCurrentPins, maxAllowedCurrentPins);
        PinMap missingPins = getMissingPins(allowedCurrentPins, applyVoltagePins);
        if (missingPins.size() > 0)
        {
            if (!fromGui)
            {
                displayFaultIncompleteMessages(
                    deviceSetupName, missingPins,
                    "The SetVoltage task requires an associated "
                    "MaxAllowedCurrent task or a MinAllowedCurrent task "
                    "or both");
            }
            returnValue = false;
        }

        PinMap allowedVoltagePins = minAllowedVoltagePins; // Copy
        pinMapAdd(allowedVoltagePins, maxAllowedVoltagePins);
        missingPins = getMissingPins(allowedVoltagePins, applyCurrentPins);
        if (missingPins.size() > 0)
        {
            if (!fromGui)
            {
                displayFaultIncompleteMessages(
                    deviceSetupName, missingPins,
                    "The SetCurrent task requires an associated "
                    "MaxAllowedVoltage task or a MinAllowedVoltage task "
                    "or both");
            }
            returnValue = false;
        }

        PinMap setVoltagePins = applyVoltagePins; // Copy
        missingPins = getMissingPins(setVoltagePins, maxExpectedVoltagePins);
        if (missingPins.size() > 0)
        {
            if (!fromGui)
            {
                displayFaultIncompleteMessages(
                    deviceSetupName, missingPins,
                    "The MaxExpectedVoltage task requires an associated "
                    "SetVoltage task");
            }
            returnValue = false;
        }

        PinMap setCurrentPins = applyCurrentPins;
        missingPins = getMissingPins(setCurrentPins, maxExpectedCurrentPins);
        if (missingPins.size() > 0)
        {
            if (!fromGui)
            {
                displayFaultIncompleteMessages(
                    deviceSetupName, missingPins,
                    "The MaxExpectedCurrent task requires an associated "
                    "SetCurrent task");
            }
            returnValue = false;
        }

        if (blockPins.size() > 0)
        {
            EV_Pgid blockPgid = EV_Pgid();
            blockPgid.Allocate();
            for (const auto& pin : blockPins)
                blockPgid += pin;

            activeBlock->pgid = blockPgid;
        } // else there are no pins and the pgid remains invalid.

        ++blockIndex;
    }

    return returnValue;
}

/// @brief Compute and return the display name of the DeviceSetup object.
///
/// @return Returns a character pointer with the display name of this
/// DeviceSetup object.
const char* UNO_DeviceSetup::GetDisplayName__vtl() const
{
    // Use the name of the block plus its role in the block if this is an
    // anonymous object or the full name otherwise.  If we're an anonymous
    // member of the test block, there can only be one UTL_UTest in our
    // ancestors.  Find that one and go through its blocks until we find
    // ourselves.
    std::set<BaseStatusObj*> ancestors
        = const_cast<UNO_DeviceSetup*>(this)->GetUniqueAncestors();
    UTL_UTest const*         utest     = nullptr;
    UUT_Block const*         block     = nullptr;
    for (auto anc : ancestors)
    {
        // UTest as direct ancestor, this is an entry/exit object
        if (anc->GetType() == EV_UTEST)
        {
            // We're an entry object.  Use the value of GetFullName.
            return GetFullName();
        }
        // Block as direct ancestor, this is an anonymous inline DeviceSetup
        if (anc->GetType() == EV_UTEST_BLOCK)
        {
            block = static_cast<UUT_Block*>(anc);
            utest = block->GetParent();
            break;
        }
    }
    if (block == nullptr || utest == nullptr)
    {
        // No UTest or Block ancestors, this shouldn't really happen
        return GetFullName();
    }

    std::string tempDisplayName = (block->GetTitle()) ?: "";
    if (tempDisplayName == "")
    {
        // Blocks start at 1.
        tempDisplayName = std::string("Block") + std::to_string(block->GetBlockNumber());
    }
    tempDisplayName = std::string(EV_NS(utest->GetDisplayName()))
        + "." + tempDisplayName;
    if (this == block->GetDeviceSetup())
    {
        tempDisplayName += ".Setup";
    }
    else if (this == block->GetExit())
    {
        tempDisplayName += ".Exit";
    }
    else
    {
        // This is an entry object that's also used as a row in a setup/exit
        // object.  Use the full name.
        tempDisplayName = GetFullName();
    }
    displayNameString.strcpy(tempDisplayName.c_str(), BASE_SHARED_SHMINFO);
    return displayNameString.GetStringSafe();
}

/// @brief Get the UTest that this DeviceSetup is part of.
///
/// @reutrn Returns the DeviceSetup's parent UTest on success, nullptr on
/// failure.
UTL_UTest* UNO_DeviceSetup::GetUTest()
{
    std::set<BaseStatusObj*> ancestors
        = const_cast<UNO_DeviceSetup*>(this)->GetUniqueAncestors();
    UTL_UTest *utest = nullptr;
    UUT_Block *block = nullptr;
    for (auto anc : ancestors)
    {
        // UTest as direct ancestor, this is an entry/exit object
        if (anc->GetType() == EV_UTEST)
        {
            // We're an entry object.  Use the value of GetFullName.
            utest = static_cast<UTL_UTest*>(anc);
            break;
        }
        // Block as direct ancestor, this is an anonymous inline DeviceSetup
        if (anc->GetType() == EV_UTEST_BLOCK)
        {
            block = static_cast<UUT_Block*>(anc);
            utest = block->GetParent();
            break;
        }
    }

    return utest;
}

/// @brief Get the Block that this DeviceSetup is part of, if any.
///
/// @return Returns the DeviceSetup's parent Block on success, nullptr on
/// failure.
UUT_Block* UNO_DeviceSetup::GetBlock()
{
    std::set<BaseStatusObj*> ancestors
        = const_cast<UNO_DeviceSetup*>(this)->GetUniqueAncestors();
    UUT_Block *block = nullptr;
    for (auto anc : ancestors)
    {
        if (anc->GetType() == EV_UTEST_BLOCK)
        {
            block = static_cast<UUT_Block*>(anc);
            break;
        }
    }

    return block;
}

/// @brief Check to see if object is an anonymous, top-level DeviceSetup
///
/// @return If object contains a UUT_Block parent object, returns true.
/// Else, returns false
bool UNO_DeviceSetup::IsAnonymous()
{
    return (GetBlock() != nullptr ? true : false);
}

