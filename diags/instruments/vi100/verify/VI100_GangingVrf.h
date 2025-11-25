#pragma once
/*************************************************************************\
 * (c) Copyright 2021, Cohu, Inc.                                          *
 *   This computer program includes Confidential, Proprietary Information  *
 *   and is a trade secret of Cohu.  Unless otherwise agreed to in         *
 *   writing by Cohu, you have no license to use or exploit this           *
 *   program, and all use, disclosure, and/or reproduction is prohibited   *
 *   unless authorized in writing by an officer of Cohu, Inc.              *
 *   All Rights Reserved.                                                  *
 \*************************************************************************/
//////////////////////////////////////////////////////////////////////////
//
// Module: VI100_GangingVrf.h
//
// Purpose:
//
// History:
//
//////////////////////////////////////////////////////////////////////////

#include "dev/DcvTaskBase.h"

// ---------------------------------------------------------------------------

class VI100_GangingVrf : public LTXC::DCVAPI::DcvTaskBase
{
public:
    virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& iPins);
    virtual void TaskSetup(const utl_IPinML&) {};
    virtual void TaskCleanup(const utl_IPinML&) {};
    // Subtask
    bool FVMITest(const utl_IPinML& iPins, double rLoad, double vForce, double iClamp, int iRange, int rLoadIdx, bool useStartMeasure);
    bool FIMITest(const utl_IPinML& iPins, double rLoad, double iForce, double vClamp, int iRange, int rLoadIdx, bool useStartMeasure);
};
// ---------------------------------------------------------------------------
