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
// Module: ViperChkRefClocks.h
//
// Purpose: Class declarations for Board IS check tasks.
//
// History: 5/11/2015   Rev. 1.0  Created
//
//////////////////////////////////////////////////////////////////////////

#include "dev/DcvTaskBase.h"                                    // for DCVAPI
#include "dev/DcvReg.h"

#include "ViperBase.h"

// Data Bus Test
class ViperChkRefClocks : public ViperBase
{
    void InitParams(const utl_IPinML& ipins);           // Used to initialize Task data
   
    void TaskSetup(const utl_IPinML& ipins);            // Hardware setup
   
    LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& ipins);        // Used to execute a Task
   
    void TaskCleanup(const utl_IPinML& ipins);          // Cleanup hardware setup
        
    void UpdateCharParams(const utl_IPinML& ipins);     // Used to update Char parameters

};
