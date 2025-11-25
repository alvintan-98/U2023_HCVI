#pragma once
/****************************************************************************\
* (c) Copyright 2020, Cohu, Inc.                                             *
*   This computer program includes Confidential, Proprietary Information and *
*   is a trade secret of Cohu. Unless otherwise agreed to in writing         *
*   by Cohu, you have no license to use or exploit this program, and         *
*   all use, disclosure, and/or reproduction is prohibited unless authorized *
*   in writing by an officer of Cohu. All Rights Reserved.                   *
\****************************************************************************/

// Description: Test ID reservations for each Dlog Title

#include "diagRegistryClass.hxx"

// ---------------------------------------------------------------------------

static DiagRegistry PD3x_ck_Registry[] = {
    //////////////////////////////////////////////////////////////////////////
    // Description                              First           Last
    // ---------------------------------------  ---------       ---------
    { "Databus Chk",                            100000000,      110000000 },
    { "Register Chk",                           110000000,      120000000 },
    { "Event Bus Chk",                          130000000,      140000000 },
    { "Bus Access Chk",                         140000000,      150000000 },
    { "DDR BIST Chk",                           150000000,      155000000 },
    { "DDR Memory Chk",                         155000000,      160000000 },
    { "Temperature Mode1 Chk",                  190000000,      200000000 },
    { "Power Monitor Mode1 Chk",                200000000,      210000000 },
    { "Interconnection Chk",                    210000000,      220000000 },
    { "CDAC Mode1 Chk",                         220000000,      230000000 },
    { "ADC Path Chk",                           230000000,      240000000 },
    { "ADC Noise Mode1 Chk",                    240000000,      250000000 },
    { "ADC Sample Rate Chk",                    250000000,      260000000 },
    { "Measure Voltage Range A Mode1 Chk",      260000000,      270000000 },
    { "Measure Voltage Range B Mode1 Chk",      270000000,      280000000 },
    { "Force Voltage Mode1 Chk",                280000000,      290000000 },
    { "Measure Current Range A Mode1 Chk",      290000000,      300000000 },
    { "Measure Current Range B Mode1 Chk",      300000000,      310000000 },
    { "Measure Current Range C Mode1 Chk",      310000000,      320000000 },
    { "Measure Current Range D Mode1 Chk",      320000000,      330000000 },
    { "Current Load Source Mode1 Chk",          340000000,      350000000 },
    { "Current Load Sink Mode1 Chk",            350000000,      360000000 },
    { "Leakage Chk",                            360000000,      370000000 },
    { "Comparator Mode1 Chk",                   370000000,      380000000 },
    { "DUT IO Chk",                             450000000,      460000000 },
    { "Interconnection Screening Chk",          460000000,      470000000 },

    { "Temperature Mode2 Chk",                  590000000,      600000000 },
    { "Power Monitor Mode2 Chk",                600000000,      610000000 },
    { "CDAC Mode2 Chk",                         610000000,      620000000 },
    { "ADC Noise Mode2 Chk",                    620000000,      630000000 },
    { "Measure Voltage Range A Mode2 Chk",      630000000,      640000000 },
    { "Measure Voltage Range B Mode2 Chk",      640000000,      650000000 },
    { "Force Voltage Mode2 Chk",                650000000,      660000000 },
    { "Measure Current Range A Mode2 Chk",      660000000,      670000000 },
    { "Measure Current Range B Mode2 Chk",      670000000,      680000000 },
    { "Measure Current Range C Mode2 Chk",      680000000,      690000000 },
    { "Measure Current Range D Mode2 Chk",      690000000,      700000000 },
    { "Current Load Source Mode2 Chk",          710000000,      720000000 },
    { "Current Load Sink Mode2 Chk",            720000000,      730000000 },
    { "Comparator Mode2 Chk",                   730000000,      740000000 },

    { "Set Rail Power Supplies Mode1",          900000000,      910000000 },
    { "Set Rail Power Supplies Mode2",          910000000,      920000000 },
    { "LoadDefaultCal",                         920000000,      930000000 },
    ///////////////////////////////////////////////////////////////////////

    { "", 0, 0 } // Array terminator

};

// ---------------------------------------------------------------------------
