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
// Module: MMW_SLOT_TriggerTest.h
//
// Purpose: MMW_SLOT Trigger test to test communications between the 
//          SSBA, syncbus, PXIe trigger ports.
//
// History:
//  11/04/2021
//      Created
//
//////////////////////////////////////////////////////////////////////////

#include "dev/DcvTaskBase.h"
#include "instrument_generic/generic/Instrument.h"

class MMW_SLOT_TriggerTest : public LTXC::DCVAPI::DcvTaskBase
{
    public:
        virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& iPins);
        virtual void TaskSetup(const utl_IPinML&) {};
        virtual void TaskCleanup(const utl_IPinML&);
        MMW_SLOT_TriggerTest() {};
        virtual ~MMW_SLOT_TriggerTest() {};
        void triggerConnect(LTXC::Core::Register &reg, int portDrv, int lineDrv);
        void triggerConnectLocal(LTXC::Core::Register &reg, int portDrv);
        void triggerGenerate(LTXC::Core::Register &reg, int portDrv);
        void triggerDisconnect(LTXC::Core::Register &reg, int portDrv);
        void triggerDetectClear(LTXC::Core::Register &reg, int portDrv);
        int triggerDetect(LTXC::Core::Register &reg, int portRcv);

};


