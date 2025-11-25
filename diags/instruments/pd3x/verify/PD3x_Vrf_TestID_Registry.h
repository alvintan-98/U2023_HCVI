#pragma once
/*************************************************************************\
* (c) Copyright 2020, Cohu Inc.                                          *
*   This computer program includes Confidential, Proprietary Information *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in        *
*   writing by Cohu, you have no license to use or exploit this          *
*   program, and all use, disclosure, and/or reproduction is prohibited  *
*   unless authorized in writing by an officer of Cohu.                  *
*   All Rights Reserved.                                                 *
\*************************************************************************/

///////////////////////////////////////////////////////////////////////////
//
// Description:
//            Test ID reservations for each Dlog Title
//
///////////////////////////////////////////////////////////////////////////

#include "diagRegistryClass.hxx"

// ---------------------------------------------------------------------------

static DiagRegistry PD3x_vrf_Registry[] = {
    //////////////////////////////////////////////////////////////////////////
    // Description                                        First           Last
    // ----------------------------------------------  --------       --------
    { "Resistor Vrf",                                  200000000,      210000000 },
    { "Measure Voltage Range A Mode1 Vrf",             300000000,      310000000 },
    { "Measure Voltage Range B Mode1 Vrf",             310000000,      320000000 },
    { "Force Voltage Mode1 Vrf",                       330000000,      340000000 },
    { "Measure Current Range A Mode1 Vrf",             340000000,      350000000 },
    { "Measure Current Range B Mode1 Vrf",             350000000,      360000000 },
    { "Measure Current Range C Mode1 Vrf",             360000000,      370000000 },
    { "Measure Current Range D Mode1 Vrf",             370000000,      380000000 },
    { "Current Load Source Mode1 Vrf",                 390000000,      400000000 },
    { "Current Load Sink Mode1 Vrf",                   400000000,      410000000 },
    { "Master DAC Mode1 Vrf",                          410000000,      420000000 },
    { "Comparator Mode1 Vrf",                          430000000,      450000000 },
    { "Force Voltage for MI Mode1 Vrf",                450000000,      460000000 },
    { "TMU Vrf",                                       460000000,      470000000 },
    { "Connection Resistance Vrf",                     470000000,      480000000 },
    { "Capacitance Vrf",                               480000000,      490000000 },
    { "Capacitance Factory Vrf",                       490000000,      500000000 },
    { "Load Board Capacitance Measurement Vrf",        500000000,      510000000 },

    { "Measure Voltage Range A Mode2 Vrf",             600000000,      610000000 },
    { "Measure Voltage Range B Mode2 Vrf",             610000000,      620000000 },
    { "Force Voltage MinV Mode2 Vrf",                  620000000,      630000000 },
    { "Force Voltage Mode2 Vrf",                       630000000,      640000000 },
    { "Measure Current Range A Mode2 Vrf",             640000000,      650000000 },
    { "Measure Current Range B Mode2 Vrf",             650000000,      660000000 },
    { "Measure Current Range C Mode2 Vrf",             660000000,      670000000 },
    { "Measure Current Range D Mode2 Vrf",             670000000,      680000000 },
    { "Current Load Source Mode2 Vrf",                 690000000,      700000000 },
    { "Current Load Sink Mode2 Vrf",                   700000000,      710000000 },
    { "Master DAC Mode2 Vrf",                          710000000,      720000000 },
    { "Comparator Mode2 Vrf",                          730000000,      750000000 },
    { "Force Voltage for MI Mode2 Vrf",                750000000,      760000000 },

    { "DMM Rear Terminals Vrf",                        900000000,      910000000 },
    { "Set Rail Power Supplies Mode1",                 930000000,      940000000 },
    { "Set Rail Power Supplies Mode2",                 940000000,      950000000 },
    ///////////////////////////////////////////////////////////////////////

    { "", 0, 0 } // Array terminator
};

// ---------------------------------------------------------------------------


