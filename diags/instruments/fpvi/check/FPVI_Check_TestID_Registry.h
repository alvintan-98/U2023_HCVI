#pragma once
/****************************************************************************\
* (c) Copyright 2023-2023, Cohu, Inc.                                        *
*   This computer program includes Confidential, Proprietary Information and *
*   is a trade secret of Cohu. Unless otherwise agreed to in writing         *
*   by Cohu, you have no license to use or exploit this program, and         *
*   all use, disclosure, and/or reproduction is prohibited unless authorized *
*   in writing by an officer of Cohu. All Rights Reserved.                   *
\****************************************************************************/

// Description: Test ID reservations for each Dlog Title

#include "diagRegistryClass.hxx"

// ---------------------------------------------------------------------------

static DiagRegistry FPVI_ck_Registry[] = {
    //////////////////////////////////////////////////////////////////////////
    // Description                              First           Last
    // ---------------------------------------  ---------       ---------
    { "Register Chk",                           100000000,      101000000 },
    { "Databus Chk",                            101000000,      102000000 },
    { "Event Bus Chk",                          102000000,      103000000 },
    { "Relays Cycle Count Chk",                 103000000,      104000000 },
    { "Relays Cycle Count Reset",               104000000,      105000000 },
    { "LB_PRESENT Chk",                         205000000,      206000000 },
    { "Cleanup",                                910000000,      920000000 },
    ///////////////////////////////////////////////////////////////////////

    { "", 0, 0 } // Array terminator

};

// ---------------------------------------------------------------------------
