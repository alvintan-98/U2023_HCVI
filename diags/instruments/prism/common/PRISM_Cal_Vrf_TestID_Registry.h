#pragma once
/*************************************************************************\
* (c) Copyright 2018-2018, Cohu Inc.                                     *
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

static DiagRegistry PRISM_cal_vrf_Registry[] = {
    //////////////////////////////////////////////////////////////////////////
    // Description                                        First           Last
    // ----------------------------------------------     -----           ------
    { "Digitizer ADC Diff Cal",                        20000000u,      30000000u },
      // Ordinarily, duplicate test ID numbers are not allowed, but because of
      // the way the cal code works, SE cal will not duplicate any Diff cal
      // test numbers.
    { "Digitizer ADC SE Cal",                          20000000u,      30000000u },
    { "Digitizer VCM Cal",                             30000000u,      40000000u },
    { "DDS Amplitude Cal",                             40000000u,      50000000u },
    { "SRC VCM DAC Cal",                               50000000u,      60000000u },
    { "SRC Offset DAC Cal",                            60000000u,      70000000u },
    { "DDS SRC ASF Cal",                               70000000u,      80000000u },

    // It's okay to re-use test numbers here, because cal and verify log to
    // separate STDF files.
    { "Digitizer ADC Vrf",                             20000000u,      30000000u },
    { "Digitizer VCM Vrf",                             30000000u,      40000000u },
    { "DDS Amplitude Vrf",                             40000000u,      50000000u },
    { "SRC VCM DAC Vrf",                               50000000u,      60000000u },
    { "SRC Offset DAC Vrf",                            60000000u,      70000000u },
    { "Internal Loopback Vrf",                         70000000u,      80000000u },
    { "External Loopback Vrf",                         80000000u,      90000000u },
    { "Amplitude Accuracy and Flatness Vrf",           90000000u,     100000000u },
    { "Amplitude Accuracy and Flatness Ext. Loopback Vrf",100000000u,     110000000u },
    { "DDS SRC ASF Vrf",                              110000000u,     120000000u },
    { "Noise Density Vrf",                            120000000u,     130000000u },
    { "SRC Offset vs VCM Vrf",                        140000000u,     150000000u },
    { "Peak Excursion Vrf",                           150000000u,     160000000u },
    { "Cleanup Vrf",                                  950000000u,     960000000u },
    { "Load Calfile",                                 960000000u,     971000000u },
    { "Save Calfile",                                 971000000u,     972000000u },
    { "Cleanup",                                      972000000u,     973000000u },
    ///////////////////////////////////////////////////////////////////////

    { "", 0, 0 } // Array terminator
};

// ---------------------------------------------------------------------------

