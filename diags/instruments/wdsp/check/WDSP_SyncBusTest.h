#pragma once

/****************************************************************************\
* (c) Copyright 2019-2020, Cohu, Inc.                                        *
*   This computer program includes Confidential, Proprietary Information and *
*   is a trade secret of Cohu. Unless otherwise agreed to in writing         *
*   by Cohu, you have no license to use or exploit this program, and         *
*   all use, disclosure, and/or reproduction is prohibited unless authorized *
*   in writing by an officer of Cohu. All Rights Reserved.                   *
\****************************************************************************/

//////////////////////////////////////////////////////////////////////////
//
// Module: WDSP_SyncBusTest.h
//
// Purpose: Tests the connectivity from the backplane to Kayak. Also tests
//          connectivity from Kayak to Sailboat Seg 1, Kayak to Sailboat Seg 2
//          and vice versa.
//
// History:
//          10/11/2019 Eric Lau  Rev. 1.0  Created
//
//////////////////////////////////////////////////////////////////////////

#include "dev/DcvTaskBase.h"

class WDSP_SyncBusTest : public LTXC::DCVAPI::DcvTaskBase
{
    public:
        virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& Pins);
        virtual void TaskSetup(const utl_IPinML&) {};
        virtual void TaskCleanup(const utl_IPinML&);
};


