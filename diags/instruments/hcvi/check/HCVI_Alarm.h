#pragma once
/*************************************************************************\
* (c) Copyright 2025-2025, Cohu Inc.                                      *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in         *
*   writing by Cohu, you have no license to use or exploit this           *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of Cohu.                   *
*   All Rights Reserved.                                                  *
\*************************************************************************/

//////////////////////////////////////////////////////////////////////////
//
// Module: HCVI_Alarm.h
//
// Purpose: Checks the alarms bit set by the FPGA are set when the hardware 
//          conditions trigger them.
//
//////////////////////////////////////////////////////////////////////////

#include "dev/DcvTaskBase.h"

class utl_IPinML;

// ---------------------------------------------------------------------------
class HCVI_Alarm : public LTXC::DCVAPI::DcvTaskBase
{
public:
    virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& iPins);
    virtual void TaskSetup(const utl_IPinML&) {};
    virtual void TaskCleanup(const utl_IPinML&);

    bool AlarmTestOnMV(const utl_IPinML& iPins);
    bool AlarmTestOnMI(const utl_IPinML& iPins);
private:
    struct mvAlarmStruct 
    {
        double iForce;
        double vRange;
        double expectedValue;
        int alarmStatus;
        std::string testMsg;

        mvAlarmStruct(
            double iForce,
            double vRange,
            double expectedValue,
            int alarmStatus,
            std::string testMsg) :
        iForce(iForce),
        vRange(vRange),
        expectedValue(expectedValue),
        alarmStatus(alarmStatus),
        testMsg(testMsg)
        {}
    };

    struct miAlarmStruct 
    {
        double vForce;
        double iRange;
        double expectedValue;
        int alarmStatus;
        std::string testMsg;

        miAlarmStruct(
            double vForce,
            double iRange,
            double expectedValue,
            int alarmStatus,
            std::string testMsg) :
        vForce(vForce),
        iRange(iRange),
        expectedValue(expectedValue),
        alarmStatus(alarmStatus),
        testMsg(testMsg)
        {}
    };
};
