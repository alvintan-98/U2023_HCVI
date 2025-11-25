#pragma once
/*************************************************************************\
* (c) Copyright 2025-2025, Cohu Inc.                                      *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in         *
*   writing by Cohu, you have no license to use or exploit this           *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of Cohu.                   *
*   All Rights Reserved.                                                  *
\*************************************************************************/

//////////////////////////////////////////////////////////////////////////
//
// Module: HCVI_RelayTests.h
//
// Purpose: Check all internal relays/switches/resistors on the HCVI board
// For Setups see Vizio diagrams:
// https://cohuinc.sharepoint.com/:u:/r/sites/STGHighCurrentInstrument/Shared%20Documents/General/HW/block%20diagram/HCVI%20Cal%20Block%20Diagrams.vsdx?d=w245ca0f60d7b421590eaf929b0903afd&csf=1&web=1&e=SW4N0i
//
//////////////////////////////////////////////////////////////////////////

#include "dev/DcvTaskBase.h"

class utl_IPinML;

// ---------------------------------------------------------------------------
class HCVI_RelayTests : public LTXC::DCVAPI::DcvTaskBase
{
public:

   struct rlyTestInfo
    {
        /*RelayIdx*/ const char *testName;
        /*testId*/ const int testId;
        /*Irange*/ double iRange;
        /*Iforce*/ double iForce;
        /*ExpCloseMeasV*/ double expClMeasV;
        /*ExpOpenMeasV*/ double expOpMeasV;
        /*HiLimCloseMeasV*/ double hiLimClMeasV;
        /*LoLimCloseMeasV*/ double loLimClMeasV;
        /*HiLimOpenMeasV*/ double hiLimOpMeasV;
        /*LoLimOpenMeasV*/ double loLimOpMeasV;
        /*RloasRelayVal*/ double rLoadRlyVal;
    };

    virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& iPins);
    virtual void TaskSetup(const utl_IPinML&) {};
    virtual void TaskCleanup(const utl_IPinML&) {};

private:
    void DlogThctlFIMV(bool rlyStatus, int slot, int chan, rlyTestInfo dLogInfo, const char *commoment, int testId);
    bool TestPerSlotCalbusRelays1(const utl_IPinML& iPins); // Test BLF_SLF and RLY_GND (Visio Tab: RelayChk1)
    bool TestPerSlotCalbusRelays2(const utl_IPinML& iPins); // Test BLS_SLS and RLY_LS_CAL_xxA (Visio Tab: RelayChk2)
    bool TestPerSlotCalbusRelays3(const utl_IPinML& iPins); // Test BHF_SHF and RLY_HF_CAL_xxA (Visio Tab: RelayChk3)
    bool TestPerSlotCalbusRelays4(const utl_IPinML &iPins); // Test BHS_SHS and RLY_HS_CAL_xxA (Visio Tab: RelayChk4)
    bool TestPerChanRelays1(const utl_IPinML& iPins); // Test HF_CAL, HS_CAL and LOCAL_HS (Visio Tab: RelayChk5)
    bool TestPerChanRelays2(const utl_IPinML& iPins); // Test LS_CAL and HS_LS (Visio Tab: RelayChk6)
    bool TestPerChanRelays3(const utl_IPinML &iPins); // Test  LF_CAL and LOCAL_LS (Visio Tab: NewLFCalAndLSLocal)
    bool TestPerChanRelaysHfCal(const utl_IPinML &iPins); // Test  HF_CAL (Visio Tab: RelayChkHfCal)
    bool TestKelvinRly(const utl_IPinML &iPins); // Test Kelvin Rly (Visio Tab: RelayChkKelvin (TBD))
};
