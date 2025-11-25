#include "UNO_DeviceSetupTasks.h"
#include <map>
#include <sstream>
#include <iostream>

using namespace DeviceSetupLookup;

// Note: All information in this table still needs to be verified and
// TODO: Look up proper types for all parameters
static std::map<std::string, TaskInfo> taskLookup = {
    // taskName,            {taskCategory,                hasPins, exprType,                        hasValue,                 isSyncPoint, finder,                    tooltip}
    { "Vih",                {TaskCategory::PINLEVELS,     true,    "V",                             ValueRequired::Yes,       false,       FinderType::SPEC,          "Set digital Vih"}},
    { "Vil",                {TaskCategory::PINLEVELS,     true,    "V",                             ValueRequired::Yes,       false,       FinderType::SPEC,          "Set digital Vil"}},
    { "Voh",                {TaskCategory::PINLEVELS,     true,    "V",                             ValueRequired::Yes,       false,       FinderType::SPEC,          "Set digital Voh"}},
    { "Vol",                {TaskCategory::PINLEVELS,     true,    "V",                             ValueRequired::Yes,       false,       FinderType::SPEC,          "Set digital Vol"}},
    { "Rlv",                {TaskCategory::PINLEVELS,     true,    "Ohm",                           ValueRequired::Yes,       false,       FinderType::SPEC,          "Set digital Rlv"}},
    { "Vref",               {TaskCategory::PINLEVELS,     true,    "V",                             ValueRequired::Yes,       false,       FinderType::SPEC,          "Set digital Vref"}},
    { "Iol",                {TaskCategory::PINLEVELS,     true,    "I",                             ValueRequired::Yes,       false,       FinderType::SPEC,          "Set digital Iol"}},
    { "Ioh",                {TaskCategory::PINLEVELS,     true,    "I",                             ValueRequired::Yes,       false,       FinderType::SPEC,          "Set digital Ioh"}},
    { "DriveMode",          {TaskCategory::PINMODES,      true,    "DS_DriveMode:",                 ValueRequired::Yes,       false,       FinderType::ENUM,          "Set digital driver mode"}},
    { "CompareMode",        {TaskCategory::PINMODES,      true,    "DS_CompareMode:",               ValueRequired::Yes,       false,       FinderType::ENUM,          "Set digital comparator"}},
    { "LoadMode",           {TaskCategory::PINMODES,      true,    "DS_LoadMode:",                  ValueRequired::Yes,       false,       FinderType::ENUM,          "Set digital load mode"}},
    { "DriveState",         {TaskCategory::PINMODES,      true,    "DS_DriveState:",                ValueRequired::Yes,       false,       FinderType::ENUM,          "Set digital driver state"}},
    { "KeepAlivePattern",   {TaskCategory::PATTERN,       false,   "STRING",                        ValueRequired::Optional,  true,        FinderType::PATTERN,       "Set Keep Alive pattern"}},
    { "ExecutePattern",     {TaskCategory::PATTERN,       false,   "STRING",                        ValueRequired::Yes,       true,        FinderType::PATTERN,       "Execute pattern - no test"}},
    { "HaltPattern",        {TaskCategory::PATTERN,       false,   "STRING",                        ValueRequired::No,        true,        FinderType::PATTERN,       "Stop the current pattern execution"}},
    { "SupplyConnectMode",  {TaskCategory::FORCEV,        true,    "DS_SupplyConnectMode:",         ValueRequired::Yes,       false,       FinderType::ENUM,          "Set supply connection mode"}},
    { "RemoveSupply",       {TaskCategory::FORCEV,        true,    "",                              ValueRequired::No,        false,       FinderType::NO_FINDER,     "Disconnect supply from DUT"}},
    { "SetVoltage",         {TaskCategory::FORCEV,        true,    "V",                             ValueRequired::Yes,       false,       FinderType::SPEC,          "Set voltage to DUT"}},
    { "MaxExpectedVoltage", {TaskCategory::FORCEV,        true,    "V",                             ValueRequired::Yes,       false,       FinderType::SPEC,          "Set voltage range"}},
    { "MaxAllowedCurrent",  {TaskCategory::FORCEV,        true,    "A",                             ValueRequired::Yes,       false,       FinderType::SPEC,          "Set max current clamp"}},
    { "MinAllowedCurrent",  {TaskCategory::FORCEV,        true,    "A",                             ValueRequired::Yes,       false,       FinderType::SPEC,          "Set min current clamp"}},
    { "SetCurrent",         {TaskCategory::FORCEV,        true,    "A",                             ValueRequired::Yes,       false,       FinderType::SPEC,          "Set current to DUT"}},
    { "MaxExpectedCurrent", {TaskCategory::FORCEV,        true,    "A",                             ValueRequired::Yes,       false,       FinderType::SPEC,          "Set current range"}},
    { "MaxAllowedVoltage",  {TaskCategory::FORCEV,        true,    "V",                             ValueRequired::Yes,       false,       FinderType::SPEC,          "Set max voltage clamp"}},
    { "MinAllowedVoltage",  {TaskCategory::FORCEV,        true,    "V",                             ValueRequired::Yes,       false,       FinderType::SPEC,          "Set min voltage clamp"}},
    { "CBit",               {TaskCategory::CBIT,          true,    "DS_CBit:",                      ValueRequired::Yes,       false,       FinderType::ENUM,          "Change CBit state"}},
    { "Delay",              {TaskCategory::DELAY,         false,   "s",                             ValueRequired::Yes,       true,        FinderType::SPEC,          "Add delay"}},
    { "DeviceSetup",        {TaskCategory::DEVICE_SETUP,  false,   "EXPR_OBJECT_REF<DeviceSetup>",  ValueRequired::Yes,       false,       FinderType::DEVICE_SETUP,  "Execute a nested DeviceSetup"}},
    { "FunctionCall",       {TaskCategory::FUNCTION_CALL, false,   "EXPR_OBJECT_REF<FunctionCall>", ValueRequired::Yes,       true,        FinderType::FUNCTION_CALL, "Execute a custom function"}},
};


namespace
{
std::ostream& operator<< (std::ostream& out, DeviceSetupLookup::FinderType value)
{
    switch (value) {
    case DeviceSetupLookup::FinderType::NO_FINDER:
        out << "NO_FINDER";
        break;
    case DeviceSetupLookup::FinderType::DEVICE_SETUP:
        out << "DEVICE_SETUP";
        break;
    case DeviceSetupLookup::FinderType::SPEC:
        out << "SPEC";
        break;
    case DeviceSetupLookup::FinderType::ENUM:
        out << "ENUM";
        break;
    case DeviceSetupLookup::FinderType::PATTERN:
        out << "PATTERN";
        break;
    case DeviceSetupLookup::FinderType::FUNCTION_CALL:
        out << "FUNCTION_CALL";
        break;
    };
    return out;
}

std::ostream& operator<< (std::ostream& out, DeviceSetupLookup::TaskCategory value)
{
    switch (value) {
    case DeviceSetupLookup::TaskCategory::PINLEVELS:
        out << "PINLEVELS";
        break;
    case DeviceSetupLookup::TaskCategory::PINMODES:
        out << "PINMODES";
        break;
    case DeviceSetupLookup::TaskCategory::PATTERN:
        out << "PATTERN";
        break;
    case DeviceSetupLookup::TaskCategory::FORCEV:
        out << "FORCEV";
        break;
    case DeviceSetupLookup::TaskCategory::CBIT:
        out << "CBIT";
        break;
    case DeviceSetupLookup::TaskCategory::DELAY:
        out << "DELAY";
        break;
    case DeviceSetupLookup::TaskCategory::DEVICE_SETUP:
        out << "DEVICE_SETUP";
        break;
    case DeviceSetupLookup::TaskCategory::FUNCTION_CALL:
        out << "FUNCTION_CALL";
        break;
    case DeviceSetupLookup::TaskCategory::INVALID_CATEGORY:
        out << "INVALID_CATEGORY";
        break;
    };
    return out;
}

std::ostream& operator<< (std::ostream& out, DeviceSetupLookup::ValueRequired value)
{
    switch (value) {
    case DeviceSetupLookup::ValueRequired::Yes:
        out << "Yes";
        break;
    case DeviceSetupLookup::ValueRequired::No:
        out << "No";
        break;
    case DeviceSetupLookup::ValueRequired::Optional:
        out << "Optional";
        break;
    };
    return out;
}
}

TaskInfo DeviceSetupLookup::getTaskInfo(std::string const& taskName)
{
    auto entry = taskLookup.find(taskName);
    if (entry != taskLookup.end())
        return entry->second;
    throw std::runtime_error("getTaskInfo error: " + taskName + " is not a known task.");
}

std::vector<std::string> DeviceSetupLookup::getTaskNames()
{
    std::vector<std::string> taskNames = std::vector<std::string>();

    for (const auto &task : taskLookup)
    {
        taskNames.push_back(task.first);
    }

    return taskNames;
}

bool DeviceSetupLookup::isValidTask(std::string const& taskName)
{
    return (taskLookup.find(taskName) != taskLookup.end());
}

std::string DeviceSetupLookup::GetTaskLookupAsYAML()
{
    std::ostringstream out;

    for (auto task : taskLookup)
    {
        out << task.first << ":" << std::endl;
        out << "    taskCategory: \"" << task.second.taskCategory << "\"" << std::endl;
        out << "    hasPins: " << (task.second.hasPins ? "true" : "false") << std::endl;
        out << "    exprType: \"" << task.second.exprType << "\"" << std::endl;
        out << "    hasValue: \"" << task.second.hasValue << "\"" << std::endl;
        out << "    isSyncPoint: " << (task.second.isSyncPoint ? "true" : "false") << std::endl;
        out << "    finder: \"" << task.second.finder << "\"" << std::endl;
        out << "    tooltip: \"" << task.second.tooltip << "\"" << std::endl;
    }
    return out.str();
}
