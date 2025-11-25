#pragma once
/****************************************************************************\
* (c) Copyright 2021-, Cohu, Inc.                                            *
*   This computer program includes Confidential, Proprietary Information and *
*   is a trade secret of Cohu. Unless otherwise agreed to in writing         *
*   by Cohu, you have no license to use or exploit this program, and         *
*   all use, disclosure, and/or reproduction is prohibited unless authorized *
*   in writing by an officer of Cohu. All Rights Reserved.                   *
\****************************************************************************/

// Description: Test ID reservations for each Dlog Title

#include "diagRegistryClass.hxx"

// ---------------------------------------------------------------------------

static DiagRegistry VI100_ck_Registry[] = {
    //////////////////////////////////////////////////////////////////////////
    // Description                              First           Last
    // ---------------------------------------  ---------       ---------
    { "LB Present Bypass",                       10000000,       10100000 },
    { "HVAUTHZD Enable",                        100000000,      100100000 },
    { "Gate Chk",                               100100000,      100500000 },
    { "Rail Chk",                               100500000,      101000000 },
    { "Databus Chk",                            101000000,      101500000 },
    { "Register Chk",                           101500000,      102000000 },
    { "Power Monitor Chk",                      102000000,      102500000 },
    { "DDR BIST Chk",                           102500000,      103000000 },
    { "DDR Memory Chk",                         103000000,      103500000 },
    { "HVAUTHZD and LB_PRESENT Chk",            103500000,      104000000 },
    { "Event Bus Chk",                          104000000,      104500000 },
    { "Voltage Clamp Chk",                      104500000,      105000000 },
    { "Temperature Monitor Chk",                105000000,      105500000 },
    { "Bus Access Chk",                         105500000,      106000000 },
    { "IV Channel Corner Test Chk",             106000000,      106500000 },
    { "Internal Switch Chk",                    106500000,      107000000 },
    { "DUT IO Chk",                             107000000,      107500000 },
    { "Alarm Test Chk",                         107500000,      108000000 },
    { "Ganging Test Chk",                       108000000,      108500000 },
    { "Measure Voltage Chk",                    200000000,      210000000 },
    { "Current Clamps Chk",                     210000000,      220000000 },
    { "Force Voltage Chk",                      250000000,      300000000 },
    { "Resistor Chk",                           300000000,      350000000 },
    { "Transient Detect Chk",                   350000000,      400000000 },
    { "Differential Measure Voltage Chk",       400000000,      410000000 },
    { "Differential Measure Voltage Cmrr Chk",  410000000,      420000000 },
    { "Force Current Measure Current Chk",      420000000,      430000000 },
    { "Engr Noise Chk",                         430000000,      440000000 },
    { "Noise Chk",                              440000000,      450000000 },
    { "Bandwidth Chk",                          450000000,      460000000 },
    { "LeakageTest Chk",                        470000000,      480000000 },
    { "Voltmeter Mode Chk",                     480000000,      490000000 },
    { "Measure Current Cmrr Chk",               490000000,      500000000 },
    { "Force Voltage Measure Current Chk",      500000000,      510000000 },
    { "Slewrate Chk",                           510000000,      520000000 },
    { "Force Current Cmrr Chk",                 520000000,      530000000 },
    { "Relays Cycle Count Chk",                 530000000,      540000000 },
    { "Relays Cycle Count Reset",               540000000,      550000000 },
    { "Voltage Stability Chk",                  550000000,      560000000 },
    { "Differential Measure Voltage Noise Chk", 560000000,      570000000 },
    //EDVT Tasks
    { "Force Voltage Ranging And Full Scale Level",   610000000,      620000000 },
    { "Measure Voltage Ranging And Full Scale Level", 620000000,      630000000 },
    { "Force Current Measure Current Ranging And Full Scale Level", 630000000,      640000000 },
    { "Measure Current Ranging And Full Scale Level", 640000000,      650000000 },
    { "Differential Measure Voltage Ranging",   650000000,      660000000 },
    { "Force Voltage Current Clamp Range",      660000000,      670000000 },
    { "Force Current Voltage Clamp Range",      670000000,      680000000 },
    { "Task 2.1 - Force Voltage and Settling Time", 680000000,  680500000 },
    { "Task 2.2 - Force Voltage Transients",    680500000,      681000000 },
    { "Task 4.1 - Force Current Settling Time", 681000000,      681500000 },
    { "Task 2.6 - Force Voltage Capacitive Load Settling Time", 681500000, 682000000 },
    { "Task 9.1 - Full Power Test",             682000000,      682500000 },
    { "DUT Task 2.1 - Low Force to Low Sense Fault Voltage",         682500000,      683000000 },
    { "Task 3.1 - Measure Voltage and Settling Time", 690000000, 690500000 },
    { "Task 5.1 - Measure Current and Settling Time", 695000000, 695500000 },
    { "Task 4.3 - Force Current Transients",    695500000,      696000000 },
    { "Task 7.1 - Force Voltage Short Circuit Test",  697500000,      698000000 },
    { "Task 8.1 - Kelvin Circuit Test",         698000000,      699000000 },
    { "Resistor Measurements",                  699000000,      700000000 },
    { "Task 10.1 - Input Impedance Voltage Mode And Input Bias Current", 710000000, 720000000 },
    { "Task 12.1 - Measure Over Range Recovery",            720000000,      721000000 },
    { "DUT Task 2.2 - Absolute Max Ratings HF To HS",          750000000,      751000000 },
    { "Task 2.8 - Force Voltage Bandwidth Transients", 751000000, 752000000 },
    { "PR 1 Programmable Rail Bring Up",        752000000,      753000000 },
    { "PR 2.4 Programmable Rail Linearity",     753000000,      754000000 },
    { "DUT Task 3.1 - Voltage Between HF To HS",754000000,      755000000 },
    { "DUT Task 3.2 - Voltage Between LF To LS",755000000,      756000000 },
    { "Task 9.2 - Full Current Accuracy Test",  756000000,      757000000 },
    { "DUT Task 8.1 - High Force Path Resistance",     757000000, 758000000 },
    { "Task 8.2 - Kelvin Circuit Test With Resistive Load",     758000000,      759000000 },
    { "PR 2.2 Programmable Rail Voltage Noise Verify At No Load",       759000000,      760000000 },
    { "PR 2.3 Programmable Rail Voltage Step Transient At No Load",     760000000,      761000000 },
    { "PR 3.2 Programmable Rail Voltage Noise Verify At Load",          761000000,      762000000 },
    { "PR 3.3 Programmable Rail Load Transient Verify At Load",         762000000,      763000000 },
    { "PR 3.4 Programmable Rail Accuracy Verify At Load",               763000000,      764000000 },
    { "Ammeter 1.1 Ammeter Leakage",            764000000,      765000000 },
    { "Ammeter 2.1 Ammeter Dielectric Absorption",     765000000,      766000000 },
    { "Task 13.1 - Mode Switching Transients",         766000000,      767000000 },
    { "Task 14.1 - Measure Current Cmrr Vrf (Engr Mode Only)",  767000000,      768000000},
    { "Task 14.2 - Force Current Cmrr Vrf (Engr Mode Only)",    768000000,      769000000},
    { "Task 18.1 - PA164 Voltage Stability Sweep",     769000000,      770000000},
    { "Task 19.1 - PA164 Voltage Stability Phase margin",       770000000,      771000000},
    { "Task 16.1 - Force Voltage Short Circuit Clamp Test",     771000000,      772000000 },
    { "Task 8.3 - Kelvin Circuit Test With Capacitive Load",    772000000,      773000000 },
    { "Task 8.4 - Kelvin Circuit Test With Resistive Load And 100uA FI",773000000,      774000000 },
    { "Task 15.1 - Force Dac Waveform Performance",    774000000,      775000000 },
    { "Task 20.1 - Pulsed Force Current With Resistive Load",   775000000,      776000000 },
    { "Task 17.1 - Guard Trace Rising Time",    776000000,      777000000 },
    { "Task 21.1 - Tmu",                        777000000,      778000000 },


    
    { "Ammeter Compensation Chk",               800000000,      801000000 },
    { "Extended Temperature Monitor Chk",       801000000,      802000000 },

    { "LoadDefaultCal",                         700000000,      710000000 },
    { "HVAUTHZD Disable",                       900000000,      910000000 },
    { "LB Present Reset",                       910000000,      920000000 },
    { "Cleanup",                                920000000,      930000000 },
    ///////////////////////////////////////////////////////////////////////

    { "", 0, 0 } // Array terminator

};

// ---------------------------------------------------------------------------
