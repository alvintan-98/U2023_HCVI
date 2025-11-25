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
// Module: WDSP_RegisterTest.h
//
// Purpose:  
//
// History:
//          01/29/2019 Eric Lau  Rev. 1.0  Created
//
//////////////////////////////////////////////////////////////////////////

#include "dev/DcvTaskBase.h"
#include "dev/DcvReg.h"

struct phxRegInfo;

class wdsp_dcvReg : public LTXC::DCVAPI::dcvReg
{
    protected:
        virtual bool  recoverReg(int slot, LTXC::Core::Register &reg, LTXC::Core::HWContext &hwc);
        virtual int getChannelToLog(int instrumentRelativeId);
};

class WDSP_RegisterTest : public LTXC::DCVAPI::DcvTaskBase
{
    public:
        static LTXC::DCVAPI::DiagStatus WDSPRegisterTest(
                const utl_IPinML& iPins,
                int   max_channels_per_segment,
                const struct phxRegInfo *phxInfo);
        virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& Pins);
        virtual void TaskSetup(const utl_IPinML&) {};
        virtual void TaskCleanup(const utl_IPinML&) {};
        static int m_verbose;
};


