#pragma once

/****************************************************************************\
* (c) Copyright 2020, Cohu, Inc.                                             *
*   This computer program includes Confidential, Proprietary Information and *
*   is a trade secret of Cohu. Unless otherwise agreed to in writing         *
*   by Cohu, you have no license to use or exploit this program, and         *
*   all use, disclosure, and/or reproduction is prohibited unless authorized *
*   in writing by an officer of Cohu. All Rights Reserved.                   *
\****************************************************************************/

//////////////////////////////////////////////////////////////////////////
//
// Module: WDSP_JesdSyncPerformanceTests.h
//
// Purpose: Measure the time it takes to change converter rate 
// and decimation since this is important to test time.  
// This test will sequence through a number of converter rates 
// and decimations that checks each decimation at min and max 
// converter rates.It also checks within group decimation changes.
//
// History:
//          05/30/2020 Sukhjot Bassi  Rev. 1.0  Created
//
//////////////////////////////////////////////////////////////////////////

#include "dev/DcvTaskBase.h"

class WDSP_JesdSync: public LTXC::DCVAPI::DcvTaskBase
{
    public:
        virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& Pins);
        virtual void TaskSetup(const utl_IPinML&) {};
        virtual void TaskCleanup(const utl_IPinML&);
};

