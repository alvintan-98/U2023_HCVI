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
// Module: HCVI_DutIO.h
//
// Purpose: Contunity and resistance tests for HCVI DUT I/O pins
//
//////////////////////////////////////////////////////////////////////////

#include "dev/DcvTaskBase.h"
#include "UnisonDiag.h"
#include <string>

class utl_IPinML;

// ---------------------------------------------------------------------------
class HCVI_DutIO : public LTXC::DCVAPI::DcvTaskBase
{
public:
    virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& iPins);
    virtual void TaskSetup(const utl_IPinML&){};
    virtual void TaskCleanup(const utl_IPinML&);

    bool HfLfTest(const utl_IPinML &testiPins);
    bool HfLsTest(const utl_IPinML &testiPins);
    bool HsLfTest(const utl_IPinML &testiPins);
    bool HsLsTest(const utl_IPinML &testiPins);
    bool HexSenseTests(const utl_IPinML &testiPins);
    bool ResistanceTests(const utl_IPinML &testiPins);

    void i2cInitialize();
    bool connectHfPhotoRelays(const utl_IPinML& iPins, bool bPins);
    bool disconnectHfPhotoRelays(const utl_IPinML& iPins, bool bPins);
    bool connectLfPhotoRelays(const utl_IPinML& iPins, bool bPins);
    bool disconnectLfPhotoRelays(const utl_IPinML& iPins, bool bPins);
    bool disconnectAllPhotoRelays();
private:
    int sduSlot;
    PinM i2cPin;
    unsigned int hfRelay = 0x10;
    unsigned int lfRelay = 0x20;
    SYSBusExtendedConfigInfoStruct Config;
};

// ---------------------------------------------------------------------------
