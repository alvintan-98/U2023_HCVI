/*************************************************************************\
* (c) Copyright 2025-2025, Cohu Inc.                                      *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in         *
*   writing by Cohu, you have no license to use or exploit this           *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of Cohu.                   *
*   All Rights Reserved.                                                  *
\*************************************************************************/
// Description: Test ID reservations for each Dlog Title

#include "diagRegistryClass.hxx"

// ---------------------------------------------------------------------------

static DiagRegistry HCVI_cal_vrf_Registry[] = {
    //////////////////////////////////////////////////////////////////////////
    // Description                              First           Last
    // ---------------------------------------  ---------       ---------
    { "LB Present Bypass",                        1000000,        1010000 },
    { "HVAUTHZD Enable",                         10000000,       10010000 },
    { "Safety Cal",                              10010000,       10020000 },
    { "Safety Vrf",                              10020000,       10030000 },
    { "Temperature Monitor Cal",                 10030000,       10040000 },
    { "Temperature Monitor Vrf",                 10040000,       10050000 },
    { "Force Voltage Measure Voltage Cal",       20000000,       21000000 },
    { "Force Voltage Measure Voltage Vrf",       21000000,       22000000 },
    { "Resistor Cal",                            23000000,       24000000 },
    { "Resistor Vrf",                            24000000,       25000000 },
    { "Force Current Measure Current Cal",       25000000,       26000000 },
    { "Force Current Measure Current Vrf",       26000000,       27000000 },
    { "Full Load Vrf",                           27000000,       28000000 },
    { "Rail Vrf",                                28000000,       29000000 },

    { "Load Calfile",                           960000000,      971000000 },
    { "Save Calfile",                           971000000,      972000000 },
    { "HVAUTHZD Disable",                       990000000,      991000000 },
    { "LB Present Reset",                       991000000,      992000000 },
    { "Cleanup",                                992000000,      993000000 },
    ///////////////////////////////////////////////////////////////////////

    { "", 0, 0 } // Array terminator

};

// ---------------------------------------------------------------------------
