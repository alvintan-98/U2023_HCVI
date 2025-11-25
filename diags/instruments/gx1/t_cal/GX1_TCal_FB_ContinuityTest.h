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
// Module: GX1_TCal_FB_Continuity.h
//
// Purpose: GX1 Timing Cal FingerBoard continuity test
//
// History:
//  05/20/2021
//      Created
//
//////////////////////////////////////////////////////////////////////////

#include "dev/DcvTaskBase.h"

class GX1_TCal_FB_Continuity : public LTXC::DCVAPI::DcvTaskBase
{
    public:
        virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& iPins);
        virtual void TaskSetup(const utl_IPinML&) {};
        virtual void TaskCleanup(const utl_IPinML&);
        GX1_TCal_FB_Continuity() {};
        virtual ~GX1_TCal_FB_Continuity() {};

        bool runtest(const utl_IPinML& iPins);

};
