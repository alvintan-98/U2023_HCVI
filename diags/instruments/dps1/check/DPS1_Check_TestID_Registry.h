#pragma once
/*************************************************************************\
* (c) Copyright 2015-2017, LTX-Credence Corporation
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

static DiagRegistry DPS1_ck_Registry[]
= {
//////////////////////////////////////////////////////////////////////////
// Description                                 First           Last
// ---------------------------------------     -----           ------
   { "Temperature",                            100000000,      100500000 },
   { "Register",                               105000000,      110000000 },
   { "Power Monitor",                          110000000,      110050000 },
   { "BIST",                                   110050000,      110100000 },
   { "FPGA Revision Chk",                      110100000,      110110000 },
   { "DUT IO",                                 110110000,      110150000 },
   { "Cal Resistor",                           110150000,      110160000 },
   { "Measure Voltage Chk",                    120000000,      130000000 },
   { "Force Voltage Chk",                      130000000,      140000000 },
   { "Measure Current Chk",                    140000000,      150000000 },
   { "Current Clamp Chk",                      150000000,      160000000 },
   { "Cal Resistor Chk",                       160000000,      160005000 },
   { "Cal Bus Connect Chk",                    160005000,      160010000 },
   { "Current Sink Chk",                       160010000,      160020000 },
   { "Inter-Sample Delay Chk",                 160020000,      160320000 },
   { "Trigger Bus Chk",                        160320000,      160340000 },
   { "Power Calculation Chk",                  160340000,      160350000 },
   { "Data Memory Chk",                        160350000,      160360000 },
   { "Cal Factor Chk",                         160360000,      160370000 },
   { "Ref 3.0V Chk",                           160370000,      160380000 },
   { "DUT IO Chk",                             160380000,      160390000 },
   { "Kelvin Chk",                             160390000,      160400000 },
   { "Gang Switch Chk",                        160400000,      160500000 },
   { "IClamp Gang Switch Chk",                 160500000,      160600000 },
   { "Switch Amplifier Chk",                   160600000,      160700000 },
   { "Low Sense CMR Chk",                      160700000,      160710000 },
   { "Power Chk",                              160710000,      160740000 },

   ///////////////////////////////////////////////////////////////////////

   { "", 0, 0 } // Array terminator

};
