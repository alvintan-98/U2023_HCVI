#pragma once
#include "UNO_DeviceSetup.h"

// Helper functions
inline bool currentTaskHasPins(UNO_DeviceSetupRow const& objRow)
{
    bool rval = true;
    try
    {
        DeviceSetupLookup::TaskInfo taskInfo = DeviceSetupLookup::getTaskInfo(objRow.getTask());
        rval = taskInfo.hasPins;
    }
    catch (std::exception&)
    {
        rval = false;
    }

    return rval;
};

inline bool currentTaskHasPins(UNO_DeviceSetupRow & objRow)
{
    bool rval = true;
    try
    {
        DeviceSetupLookup::TaskInfo taskInfo = DeviceSetupLookup::getTaskInfo(objRow.getTask());
        rval = taskInfo.hasPins;
    }
    catch (std::exception&)
    {
        rval = false;
    }

    return rval;
};
inline bool currentTaskHasValue(UNO_DeviceSetupRow const& objRow)
{
    bool rval = false;
    try
    {
        DeviceSetupLookup::TaskInfo taskInfo = DeviceSetupLookup::getTaskInfo(objRow.getTask());
        rval = (taskInfo.hasValue != DeviceSetupLookup::ValueRequired::No);
    }
    catch (std::exception&)
    {
        rval = false;
    }

    return rval;
};

inline bool currentTaskHasValue(UNO_DeviceSetupRow & objRow)
{
    bool rval = false;
    try
    {
        DeviceSetupLookup::TaskInfo taskInfo = DeviceSetupLookup::getTaskInfo(objRow.getTask());
        rval = (taskInfo.hasValue != DeviceSetupLookup::ValueRequired::No);
    }
    catch (std::exception&)
    {
        rval = false;
    }

    return rval;
};

inline bool isDeviceSetupTask(UNO_DeviceSetupRow const& objRow)
{
    bool rval = true;
    try
    {
        rval = (std::string(objRow.getTask()) == "DeviceSetup");
    }
    catch (std::exception&)
    {
        rval = false;
    }

    return rval;
};

//
