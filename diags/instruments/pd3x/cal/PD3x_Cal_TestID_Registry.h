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

static DiagRegistry PD3x_cal_Registry[] = {
    //////////////////////////////////////////////////////////////////////////
    // Description                                        First           Last
    // ----------------------------------------------  --------       ---------
    { "Resistor Cal",                                  200000000,      210000000 },
    { "Measure Voltage Range A Mode1 Cal",             300000000,      310000000 },
    { "Measure Voltage Range B Mode1 Cal",             310000000,      320000000 },
    { "Master DAC Mode1 Cal",                          320000000,      330000000 },
    { "Force Voltage Mode1 Cal",                       330000000,      340000000 },
    { "Measure Current Range A Mode1 Cal",             340000000,      350000000 },
    { "Measure Current Range B Mode1 Cal",             350000000,      360000000 },
    { "Measure Current Range C Mode1 Cal",             360000000,      370000000 },
    { "Measure Current Range D Mode1 Cal",             370000000,      380000000 },
    { "Current Load Source Mode1 Cal",                 390000000,      400000000 },
    { "Current Load Sink Mode1 Cal",                   400000000,      410000000 },
    { "Force Voltage for MI Mode1 Cal",                410000000,      420000000 },
    { "Force Voltage Mode1 Pre Cal",                   530000000,      540000000 },
    { "Comparator Mode1 Pre Cal",                      540000000,      550000000 },
    { "Comparator Mode1 Cal",                          550000000,      570000000 },

    { "Measure Voltage Range A Mode2 Cal",             600000000,      610000000 },
    { "Measure Voltage Range B Mode2 Cal",             610000000,      620000000 },
    { "Master DAC Mode2 Cal",                          620000000,      630000000 },
    { "Force Voltage Mode2 Cal",                       630000000,      640000000 },
    { "Measure Current Range A Mode2 Cal",             640000000,      650000000 },
    { "Measure Current Range B Mode2 Cal",             650000000,      660000000 },
    { "Measure Current Range C Mode2 Cal",             660000000,      670000000 },
    { "Measure Current Range D Mode2 Cal",             670000000,      680000000 },
    { "Current Load Source Mode2 Cal",                 690000000,      700000000 },
    { "Current Load Sink Mode2 Cal",                   700000000,      710000000 },
    { "Force Voltage for MI Mode2 Cal",                710000000,      720000000 },
    { "Force Voltage Mode2 Pre Cal",                   830000000,      840000000 },
    { "Comparator Mode2 Pre Cal",                      840000000,      850000000 },
    { "Comparator Mode2 Cal",                          850000000,      870000000 },

    { "Load Calfile",                                  900000000,      905000000 },
    { "Load Calfile V",                                905000000,      910000000 },
    { "Save Calfile",                                  910000000,      920000000 },
    { "DMM Rear Terminals Cal",                        920000000,      930000000 },
    { "Set Rail Power Supplies Mode1",                 930000000,      940000000 },
    { "Set Rail Power Supplies Mode2",                 940000000,      950000000 },
    ///////////////////////////////////////////////////////////////////////

    { "", 0, 0 } // Array terminator
};

// ---------------------------------------------------------------------------


