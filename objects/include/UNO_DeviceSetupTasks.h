#pragma once

#include <string>
#include <vector>

namespace DeviceSetupLookup {

    // Which finder to use for this task's parameter
    enum class FinderType
    {
        NO_FINDER,
        DEVICE_SETUP,  // Finder for DeviceSetup objects
        SPEC,          // Finder for Spec variables
        ENUM,          // Finder for enumerated type members
        PATTERN,       // Finder for pattern objects
        FUNCTION_CALL, // Finder for FunctionCall objects
    };

    // This enum corresponds to a list of UTL_ModelInterface calls that handle
    // DeviceSetups
    enum class TaskCategory
    {
        PINLEVELS,        // UTL_DeviceSetup_PinLevels
        PINMODES,         // UTL_DeviceSetup_PinModes
        PATTERN,          // UTL_DeviceSetup_Pattern
        FORCEV,           // UTL_DeviceSetup_ForceV
        CBIT,             // UTL_DeviceSetup_CBit
        DELAY,            // UTL_DeviceSetup_Delay
        DEVICE_SETUP,
        FUNCTION_CALL,    // UTL_DeviceSetup_FunctionCall
        INVALID_CATEGORY, // For clearing
    };

    // Whether or not a task requires a value.
    enum class ValueRequired
    {
        Yes,
        No,
        Optional,
    };

    struct TaskInfo
    {
        TaskCategory  taskCategory; // Which ModelInterface call to use for this task
        bool          hasPins;      // Task uses the Pins parameter
        std::string   exprType;     // Optional expression type
        ValueRequired hasValue;     // Whether or not a value of the given type is mandatory
        bool          isSyncPoint;  // Task is a sync point
        FinderType    finder;       // Which finder to use for this task
        std::string   tooltip;      // hover over tooltip 
    };

    TaskInfo                 getTaskInfo(std::string const& taskName);
    std::vector<std::string> getTaskNames();
    bool                     isValidTask(std::string const& taskName);
    std::string              GetTaskLookupAsYAML(); // for use by Composer

} // namespace DeviceSetupLookup
