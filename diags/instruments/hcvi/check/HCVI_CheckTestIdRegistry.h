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

static DiagRegistry HCVI_ck_Registry[] = {
    //////////////////////////////////////////////////////////////////////////
    // Description                              First           Last
    // ---------------------------------------  ---------       ---------
    { "LB Present Bypass",                        1000000,      1010000 },
    { "HVAUTHZD Enable",                         10000000,     10010000 },
    { "Safety Chk",                              10100000,     10200000 },
    { "Power Monitor Chk",                       10200000,     10300000 },
    { "Temperature Monitor Chk",                 10400000,     10500000 },
    { "Databus Chk",                             11000000,     12000000 },
    { "DDR BIST Chk",                            12000000,     13000000 },
    { "DDR Memory Chk",                          13000000,     14000000 },
    { "Event Bus Chk",                           14000000,     15000000 },
    { "Bus Access Chk",                          15000000,     16000000 },
    { "Register Chk",                            16000000,     17000000 },
    { "Relay Chk",                               17000000,     18000000 },
    { "Resistor Chk",                            18000000,     19000000 },
    { "Gate Chk",                                19000000,     20000000 },
    { "Measure Voltage Chk",                     20000000,     21000000 },
    { "Force Voltage Chk",                       21000000,     22000000 },
    { "Force Current Measure Current Chk",       22000000,     23000000 },
    { "Voltage Clamp Chk",                       23000000,     24000000 },
    { "Current Clamp Chk",                       24000000,     25000000 },
    { "Alarm Chk",                               25000000,     26000000 },
    { "Bandwidth Chk",                           26000000,     27000000 },
    { "FVMV Float Chk",                          27000000,     28000000 },
    { "Voltage Monitor Chk",                     28000000,     29000000 },
    { "Current Monitor Chk",                     29000000,     30000000 },
    { "Credit Chk",                              30000000,     31000000 },
    { "Current Limiter Chk",                     31000000,     32000000 },
    { "Rail Chk",                                32000000,     33000000 },
    { "Relays Cycle Count Chk",                  33000000,     34000000 },
    { "Relays Cycle Count Reset",                34000000,     35000000 },
    { "30A Power Domain Chk",                    35000000,     36000000 },
    { "Noise Chk",                               40000000,     50000000 },
    { "Engr Noise Chk",                         100000000,    110000000 },
    { "Dut IO Chk",                              50000000,     51000000 },
    { "Engr Noise Chk",                         110000000,    120000000 },
    { "Ammeter Compensation Chk",               120000000,    130000000 },

    { "HVAUTHZD Disable",                       990000000,    991000000 },
    { "LB Present Reset",                       991000000,    992000000 },
    { "Cleanup",                                992000000,    993000000 },

    ///////////////////////////////////////////////////////////////////////

    { "", 0, 0 } // Array terminator

};

// ---------------------------------------------------------------------------
