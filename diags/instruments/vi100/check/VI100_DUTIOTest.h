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
// Module: VI100_DUTIOTest.h
//
// Purpose: Check the board's paths to the DUT per channel 
//          by doing a continuity test using FV/FI and ADCs with Fingerboard.
// History:
//          07/15/2021  -Wayne Wang  -Rev. 1.0  Created
//
//////////////////////////////////////////////////////////////////////////

#include "dev/DcvTaskBase.h"
#include "dev/DcvReg.h"

// ------------------------------------------------------------------------

class VI100_DUTIOTest : public LTXC::DCVAPI::DcvTaskBase
{
public:
    virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& iPins);
    virtual void TaskSetup(const utl_IPinML&) {};
    virtual void TaskCleanup(const utl_IPinML&) {};
    // Subtask
    bool TestAllDutIoOpen(const utl_IPinML& iPins);
    bool TestHighForcePath(const utl_IPinML& iPins);
    bool TestHighSensePath(const utl_IPinML& iPins);
    bool TestHighGuardPath(const utl_IPinML& iPins);
};

// -----------------------------------------------------------------------

