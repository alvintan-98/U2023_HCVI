#pragma once

/**************************************************************************
 * (c) Copyright 2020, Cohu, Inc.                                         *
 *   This computer program includes Confidential, Proprietary Information *
 *   and is a trade secret of Cohu.  Unless otherwise agreed to in        *
 *   writing by Cohu, you have no license to use or exploit this          *
 *   program, and all use, disclosure, and/or reproduction is prohibited  *
 *   unless authorized in writing by an officer of Cohu.                  *
 *   All Rights Reserved.                                                 *
 **************************************************************************/

//////////////////////////////////////////////////////////////////////////
//
// Module: PD3x_LeakageTests.h
//
// Purpose: 
//
// History:
//          08/20/2020 Hossein Moghadam  Rev. 1.0  Created
//
//////////////////////////////////////////////////////////////////////////

#include "dev/DcvTaskBase.h"

class PD3x_LeakageTests : public LTXC::DCVAPI::DcvTaskBase
{
    public:
        virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& iPins);
        virtual void TaskSetup(const utl_IPinML&) {};
        virtual void TaskCleanup(const utl_IPinML&);
        PD3x_LeakageTests() {};
        virtual ~PD3x_LeakageTests() {};

        bool testOffsetCalLeakage(const utl_IPinML& iPins);
        bool testPMULeakage(const utl_IPinML& iPins);
        bool testDUTLeakage(const utl_IPinML& iPins);
        bool testForceSenseLeakage(const utl_IPinML& iPins);
        bool testADCLeakage(const utl_IPinML& iPins);
        bool runtest(const utl_IPinML& iPins);

    private:

        double dummyVar;
        bool isSim;
        int verbose;
        bool applyOffsetCal;
        double miRangeCurrent;
        int measSamples;
        double measDelay;
        int waitBeforeMeasMicroSec;
        int numTestPoints;
        double tpFV[2];
        std::map<int,std::map<int,std::map<int,double>>> offseCalChs; //slot[chan[testpointNum[value]]]] 
};
