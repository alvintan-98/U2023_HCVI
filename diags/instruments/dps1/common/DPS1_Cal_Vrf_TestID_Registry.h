#pragma once
/*************************************************************************\
* (c) Copyright 2015-2015, LTX-Credence Corporation
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in
*   writing by LTX-Credence, you have no license to use or exploit this
*   program, and all use, disclosure, and/or reproduction is prohibited
*   unless authorized in writing by an officer of LTX-Credence.
*   All Rights Reserved.
\*************************************************************************/

///////////////////////////////////////////////////////////////////////////
//
// Module : DPS1_Check_TestID_Registry.h
// Created: 10/22/2015
// Description:
//            Test ID reservations for each Dlog Title
//
// History:
//            10/22/2015  - Created.
//
///////////////////////////////////////////////////////////////////////////

#include "diagRegistryClass.hxx"

static DiagRegistry DPS1_cal_vrf_Registry[]
= {
//////////////////////////////////////////////////////////////////////////
// Description                                 First           Last
// ---------------------------------------     -----           ------
   { "Measure Voltage Cal",                    540000000,      542000000 },
   { "Force Voltage Cal",                      560000000,      562000000 },
   { "Measure Current Cal",                    580000000,      582000000 },
   { "Current Clamp Cal",                      600000000,      602000000 },
   { "Cal Resistor Cal",                       200100000,      200105000 },

   { "Measure Voltage Vrf",                    130000000,      130100000 },
   { "Force Voltage Vrf",                      150000000,      150100000 },
   { "Measure Current Vrf",                    170000000,      175000000 },
   { "Current Clamp Vrf",                      190000000,      195000000 },
   { "Cal Resistor Vrf",                       300100000,      300105000 },
   { "Current Ganging Vrf",                    210000000,      215000000 },
   { "Ganging IClamp Vrf",                     215000000,      216000000 },
   ///////////////////////////////////////////////////////////////////////

   { "", 0, 0 } // Array terminator

};
