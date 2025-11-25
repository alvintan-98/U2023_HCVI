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
// Module: HCVI_FullLoad.h
//
// Purpose: 
//
//////////////////////////////////////////////////////////////////////////

#include "dev/DcvTaskBase.h"

class utl_IPinML;

// ---------------------------------------------------------------------------
class HCVI_FullLoad : public LTXC::DCVAPI::DcvTaskBase
{
public:
    virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& iPins);
    virtual void TaskSetup(const utl_IPinML&) {};
    virtual void TaskCleanup(const utl_IPinML&) {};
    bool checkAndDlogAlarms(const int testID, const utl_IPinML& testiPins, const utl_IPinML& loadiPins, const std::string& msg);
private:
    struct fullLoadStruct
    {
        double vForce;
        double iForce;
        double negVClamp;
        double posVClamp;
        double iClamp;
        double negRail;
        double posRail;
        std::string msgStr;

        // Constructor
        fullLoadStruct(
            double vForce,
            double iForce,
            double negVClamp,
            double posVClamp,
            double iClamp,
            double negRail,
            double posRail,
            std::string msgStr) :
        vForce(vForce),
        iForce(iForce),
        negVClamp(negVClamp),
        posVClamp(posVClamp),
        iClamp(iClamp),
        negRail(negRail),
        posRail(posRail),
        msgStr(msgStr)
        {}
    };
};