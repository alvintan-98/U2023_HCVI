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
// Module: VI100_InternalSwitchChk.h
//
// Purpose: This test checks the switches and relays on each channels a subset of Cal Bus switches
//
// History:
//          06/30/2021  -Wayne Wang  -Rev. 1.0  Created
//
//////////////////////////////////////////////////////////////////////////

#include "dev/DcvTaskBase.h"

class VI100_InternalSwitchChk : public LTXC::DCVAPI::DcvTaskBase
{
    public:
     struct rlyTestInfo {
        /*RelayIdx*/        const char*   rlyIdx;
        /*testId*/          const int     testId;
        /*Irange*/          double        iRange;
        /*Iforce*/          double        iForce;
        /*ExpCloseMeasV*/   double    expClMeasV;
        /*ExpOpenMeasV*/    double    expOpMeasV;
        /*HiLimCloseMeasV*/ double  hiLimClMeasV;
        /*LoLimCloseMeasV*/ double  loLimClMeasV;
        /*HiLimOpenMeasV*/  double  hiLimOpMeasV;
        /*LoLimOpenMeasV*/  double  loLimOpMeasV;
        /*RloasRelayVal*/   double   rLoadRlyVal; // only for TestSegRloadRly
    };   
    public:
        virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& iPins);
        virtual void TaskSetup(const utl_IPinML&) {};
        virtual void TaskCleanup(const utl_IPinML&);

        void DlogThctlFIMV(bool rlyStatus, int slot, int chan, rlyTestInfo dLogInfo, const char* commoment, int testId);

        bool TestSlotRlyForm1(const utl_IPinML& iPins);
        bool TestSlotRlyForm2(const utl_IPinML& iPins);

        bool TestSegRloadRlyForm1(const utl_IPinML& iPins);
        bool TestSegRloadRlyForm2(const utl_IPinML& iPins);

        bool TestChannelRlyForm1(const utl_IPinML& iPins);
        bool TestChannelRlyForm2(const utl_IPinML& iPins);
        bool TestChannelRlyForm3(const utl_IPinML& iPins);
        bool TestChannelRlyForm4(const utl_IPinML& iPins);
        bool TestChannelRlyForm5(const utl_IPinML& iPins);
        bool TestChannelRlyForm6(const utl_IPinML& iPins);
        bool TestHFCalRly(const utl_IPinML& iPins);
        bool TestHSCalRly(const utl_IPinML& iPins);
        bool TestKelvinRly(const utl_IPinML& iPins);
};
