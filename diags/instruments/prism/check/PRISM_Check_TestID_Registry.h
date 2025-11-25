#pragma once
/****************************************************************************\
* (c) Copyright 2018-2018, Cohu, Inc.                                        *
*   This computer program includes Confidential, Proprietary Information and *
*   is a trade secret of Cohu. Unless otherwise agreed to in writing         *
*   by Cohu, you have no license to use or exploit this program, and         *
*   all use, disclosure, and/or reproduction is prohibited unless authorized *
*   in writing by an officer of Cohu. All Rights Reserved.                   *
\****************************************************************************/

// Description: Test ID reservations for each Dlog Title

#include "diagRegistryClass.hxx"

// ---------------------------------------------------------------------------

static DiagRegistry PRISM_ck_Registry[] = {
    //////////////////////////////////////////////////////////////////////////
    // Description                              First           Last
    // ---------------------------------------  ---------       ---------
    { "Event Bus Chk",                          100000000,      100500000 },
    { "Databus Chk",                            100500000,      110000000 },
    { "Register Chk",                           110000000,      110500000 },
    { "DIG Memory Chk",                         110500000,      120000000 },
    { "Src Vcm Dac Data Bits Chk",              120000000,      120500000 },
    { "Src Offset Dac Data Bits Chk",           120500000,      130000000 },
    { "Dig Vcm Dac Data Bits Chk",              130000000,      130500000 },
    { "Adc Data Bits Chk",                      130500000,      139000000 },
    { "Relay Chk",                              140000000,      150000000 },
    { "DutIo Chk",                              150000000,      150500000 },
    { "Overrange Detect Chk",                   150500000,      150600000 },
    { "Internal Loopback Chk",                  150600000,      160000000 },
    { "Digitizer ADC Chk",                      160000000,      170000000 },
    { "Digitizer VCM Chk",                      170000000,      180000000 },
    { "DDS Amplitude Chk",                      180000000,      190000000 },
    { "SRC VCM DAC Chk",                        190000000,      200000000 },
    { "SRC Offset DAC Chk",                     200000000,      210000000 },
    { "DIG Clock Gen Chk",                      210000000,      220000000 },
    { "Impedance Chk",                          230000000,      240000000 },
    { "DDS SRC ASF Chk",                        240000000,      250000000 },
    { "Power Monitor Chk",                      250000000,      260000000 },
    { "Noise Density Chk",                      260000000,      270000000 },
    { "Peak Excursion Chk",                     270000000,      280000000 },
    { "MEMs Leakage Chk",                       280000000,      290000000 },

    { "Clean Up",                               690000000,      690001000 },
    { "LoadDefaultCal",                         700000000,      710000000 },

    ///////////////////////////////////////////////////////////////////////

    { "", 0, 0 } // Array terminator

};

// ---------------------------------------------------------------------------
