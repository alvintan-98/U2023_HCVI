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
// Module: WDSP_DigSampleMemoryTest.cpp
//
// Purpose: Tests the data memory to set the prime13 & prime13_not pattern 
// and read the memory to verify if the memory is set to what is written. 
//
// History:
//          04/15/2019 Eric Lau  Rev. 1.0  Created
//
//////////////////////////////////////////////////////////////////////////

#include "dev/DcvTaskBase.h"
#include "dev/DcvMemory.h"

class wdsp_dcvMemory : public LTXC::DCVAPI::dcvMemory
{
  public:
  wdsp_dcvMemory(LTXC::DCVAPI::dcvMemoryInfo memInfo):dcvMemory(memInfo) {}
  protected:
        virtual int getChannelToLog(int instrumentRelativeId);
};

class WDSP_DigSampleMemoryTest : public LTXC::DCVAPI::DcvTaskBase
{
    public:
        virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& Pins);
        virtual void TaskSetup(const utl_IPinML&) {};
        virtual void TaskCleanup(const utl_IPinML&);
};

