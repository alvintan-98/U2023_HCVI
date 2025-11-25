#pragma once

#include "UTLDriverSupport.h"

class GX1_DRIVESTATE_STORED : public UTL_PROPERTY_ENUM_PM1D<DIGITAL_DRV_STATE>
{
    public:
        GX1_DRIVESTATE_STORED (int maxChannels, DIGITAL_DRV_STATE drvState = DIGITAL_DRV_STATE_OFF): UTL_PROPERTY_ENUM_PM1D<DIGITAL_DRV_STATE>(
            DIGITAL_PR_DRVSTATE_STORED,
            UTL_PROPERTY_DESCRIPTION(UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_GLOBAL_SS),
            maxChannels,
            drvState)
            {
            }
};

// *****************************************************************************
//    GX1_DRIVESTATE Property.
//    Description:
//        Set/Get the pin driver state for the specified digital pins, independent of a pattern burst.
//    Supported modes:
//        DIGITAL_DRV_STATE_OFF
//        DIGITAL_DRV_STATE_LOW
//        DIGITAL_DRV_STATE_HIGH
// *****************************************************************************
class GX1_DRIVESTATE : public UTL_PROPERTY_ENUM_PM1D<DIGITAL_DRV_STATE>
{
    public:
        enum ConnectCriteriaId
        {
            CRITERIA_ID_DRV_STATE,
            CRITERIA_ID_DRV_STATE_STORED,
            CRITERIA_ID_DRV_MODE
        };

        GX1_DRIVESTATE(int maxChannels, DIGITAL_DRV_STATE drvState = DIGITAL_DRV_STATE_OFF);
        ~GX1_DRIVESTATE() { delete GX1DriveStateStored; }
        void Write(const utl_IPinML& pins, const DigitalDrvStateM1D& value);
        void Read(const utl_IPinML& pins, DigitalDrvStateM1D& value);
        GX1_DRIVESTATE_STORED* getDriveStateStored();
    protected:
        UTL_SERIALIZE_CRITERIA ConnectCriteria;
        GX1_DRIVESTATE_STORED* GX1DriveStateStored;
};

