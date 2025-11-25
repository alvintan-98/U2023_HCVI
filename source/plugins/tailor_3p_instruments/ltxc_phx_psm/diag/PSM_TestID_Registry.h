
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
// Module: PSM_TestID_Registry.h
//
// Purpose: TestIDs for PSM1 and PSM5 tasks
//
// History:
//          07/30/2021 Anthony Thongkham  Rev. 1.0  Created
//
//////////////////////////////////////////////////////////////////////////

#pragma once

#include <diagRegistryClass.hxx>

static DiagRegistry PSM_Registry[]
= {
//////////////////////////////////////////////////////////////////////////
// Description                                     First           Last
// ---------------------------------------         ------          ------
// ---------------------------------------         ------          ------
    { "Board ID Chk",                               100000000,      105000000 },
    { "Temperature Sensor Chk",                     105000000,      110000000 },
    { "Data Path Chk",                              110000000,      120000000 },
    { "HDVI Disconnect Chk",                        120000000,      130000000 },
    { "DPIN96 Disconnect Chk",                      130000000,      135000000 },
    { "Load GX1 Cal",                               135000000,      140000000 },
    { "GX1 Disconnect Vrf",                         140000000,      150000000 },
    { "GX1 Attenuate Switch Vrf",                   150000000,      160000000 },
    { "GX1 Attenuate Accuracy Vrf",                 160000000,      170000000 },
    { "GX1 Continuity Resistance Vrf",              170000000,      180000000 },
    { "GX1 Current Leakage Vrf",                    180000000,      190000000 },
    { "GX1 Fixture Measure",                        190000000,      200000000 },
    { "GX1 Timing Vrf",                             200000000,      210000000 },
    { "VIS16 Path Resistance Vrf",                  210000000,      220000000 },
    { "VIS16 Current Leakage Vrf",                  220000000,      230000000 },
    { "VI1x Path Resistance Vrf",                   230000000,      240000000 },
    { "VI1x Current Leakage Vrf",                   240000000,      250000000 },
    { "HDVI Path Resistance Vrf",                   250000000,      260000000 },
    { "HDVI Current Leakage Vrf",                   260000000,      265000000 },
    { "HDVI Load Resistance Vrf",                   265000000,      270000000 },
    { "PMVIx Path Resistance Vrf",                  270000000,      280000000 },
    { "PMVIx Current Leakage Vrf",                  280000000,      285000000 },
    { "PMVIx Load Resistance Vrf",                  285000000,      290000000 },
    { "HSI2x Path Resistance Vrf",                  290000000,      300000000 },
    { "HSI2x Current Leakage Vrf",                  300000000,      310000000 },
    { "PD2x Noise Tests Vrf",                       310000000,      320000000 },
    { "PD2x Path Capacitance Vrf",                  320000000,      330000000 },
    { "PD2x Current Leakage Vrf",                   330000000,      340000000 },
    { "PD2x Path Resistance Vrf",                   340000000,      350000000 },
    { "PD2x Crosstalk Vrf",                         350000000,      360000000 },
    { "PD2x Voltage Measure Accuracy Vrf",          360000000,      370000000 },
    { "Load CalData",                               370000000,      380000000 },
    { "SDU CBits Test Vrf",                         380000000,      390000000 },
    { "Loadboard Chk",                              390000000,      400000000 },
    { "MP1 DC Resistance Vrf",                      400000000,      410000000 },
    { "GX1 Stabilize Temperature",                  410000000,      420000000 },
    { "PD2x Noise Tests Vrf for no PSM5",           430000000,      440000000 },
    { "PD2x Path Capacitance Vrf for no PSM5",      440000000,      450000000 },
    { "GX1 Stabilize Temperature for no PSM5",      450000000,      460000000 },
    { "GX1 Fixture Measure for no PSM5",            460000000,      470000000 },
    { "GX1 Current Leakage Vrf for no PSM5",        470000000,      480000000 },
    { "VIS16 Current Leakage Vrf for no PSM5",      480000000,      490000000 },
    { "VI1x Current Leakage Vrf for no PSM5",       490000000,      500000000 },
    { "HDVI Current Leakage Vrf for no PSM5",       500000000,      510000000 },
    { "PMVIx Current Leakage Vrf for no PSM5",      510000000,      520000000 },
    { "HSI2x Current Leakage Vrf for no PSM5",      520000000,      530000000 },
    { "SDU CBits Test Vrf for no PSM5",             530000000,      540000000 },
    { "PD2x Path Resistance Vrf for no PSM5",       540000000,      550000000 },
    { "PD2x Crosstalk Vrf for no PSM5",             550000000,      560000000 },
    { "PD2x Voltage Measure Accuracy Vrf for no PSM5",560000000,    570000000 },
    { "GX1 Continuity Resistance Vrf for no PSM5",  570000000,      580000000 },
    { "GX1 Timing Vrf for no PSM5",                 580000000,      590000000 },
    { "VIS16 Path Resistance Vrf for no PSM5",      590000000,      600000000 },
    { "VI1x Path Resistance Vrf for no PSM5",       600000000,      610000000 },
    { "HDVI Path Resistance Vrf for no PSM5",       610000000,      620000000 },
    { "HDVI Load Resistance Vrf for no PSM5",       620000000,      630000000 },
    { "PMVIx Path Resistance Vrf for no PSM5",      630000000,      640000000 },
    { "PMVIx Load Resistance Vrf for no PSM5",      640000000,      650000000 },
    { "MP1 DC Resistance Vrf for no PSM5",          650000000,      660000000 },
    { "HSI2x Path Resistance Vrf for no PSM5",      660000000,      670000000 },

    ///////////////////////////////////////////////////////////////////////

    { "", 0, 0 } // Array terminator

};
