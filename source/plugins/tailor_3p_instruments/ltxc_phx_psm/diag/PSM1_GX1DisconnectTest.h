#pragma once
/*************************************************************************\
* (c) Copyright 2015-2015 Ltx-Credence Inc, unpublished work.
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of Ltx-Credence.  All use, disclosure, and/or
*   reproduction is prohibited unless authorized in writing by an officer
*   of Ltx-Credence.  All Rights Reserved.
\*************************************************************************/

//////////////////////////////////////////////////////////////////////////
//
// Module: PSM1_GX1DisconnectTest.h
//
// Purpose: Class declarations for Board IS check tasks.
//
// History: 11/17/2015   Rev. 1.0  Created
//
//////////////////////////////////////////////////////////////////////////

#include "dev/DcvTaskBase.h"                                    // for DCVAPI

class PSM1_LoadGX1Cal : public LTXC::DCVAPI::DcvTaskBase
{
public:
    PSM1_LoadGX1Cal();
    virtual ~PSM1_LoadGX1Cal() {};

    virtual void TaskSetup(const utl_IPinML&) {};
    virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& psm1Ipins) ;
    virtual void TaskCleanup(const utl_IPinML&) {};
};

// Data Bus Test
class PSM1_GX1DisconnectTest : public LTXC::DCVAPI::DcvTaskBase
{
    typedef enum { nonTestChan, discTestChan, attnTestChan } TestChanType;
    virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& Pins);
    virtual void TaskSetup(const utl_IPinML&) {};
    virtual void TaskCleanup(const utl_IPinML&);
};

