#pragma once
/*************************************************************************\
* (c) Copyright 2012-2013, LTX-Credence Corporation
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in
*   writing by LTX-Credence, you have no license to use or exploit this
*   program, and all use, disclosure, and/or reproduction is prohibited
*   unless authorized in writing by an officer of LTX-Credence.
*   All Rights Reserved.
\*************************************************************************/

///////////////////////////////////////////////////////////////////////////
//
// Author : Ming Fu
// Module : GX1_Check_TestID_Registry.h
// Created: 03/27/2013
// Description:
//            Test ID reservations for each Dlog Title
//
// History:
//            03/27/2013  -mfu- Created.
//
///////////////////////////////////////////////////////////////////////////

#include "diagRegistryClass.hxx"

static DiagRegistry GX1_ck_Registry[]
= {
//////////////////////////////////////////////////////////////////////////
// Description                                 First           Last
// ---------------------------------------     -----           ------
   { "GX1 Temperature Chk",                    110000000,      110500000 }, 
   { "Stabilize Temperature",                  110500000,      110600000 }, 
   { "GX1 Delta Temperature Chk",              110600000,      120000000 }, 
   { "Spearless Temperature",                  510000000,      520000000 }, 
   { "Register",                               120000000,      130000000 }, 
   { "Spearless Register",                     120000000,      130000000 }, 
   { "Spearlet Register",                      120000000,      130000000 }, 
   { "Power Monitor Chk",                      130000000,      131000000 }, 
   { "Spearlet Power Monitor",                 131000000,      140000000 }, 
   { "Capture Memory",                         140000000,      150000000 },
   { "Vmc Memory",                             150000000,      160000000 }, 
   { "SpearHydrantTest",                       160000000,      170000000 }, 
   { "Register Smasher",                       170000000,      180000000 }, 
   { "VMC and CM BIST Chk",                    200000000,      210000000 }, 
   { "Databus",                                220000000,      230000000 }, 
   { "Spearless Databus",                      620000000,      630000000 }, 
   { "Spearlet Databus",                       660000000,      670000000 }, 
   { "ADC",                                    230000000,      240000000 }, 
   { "Spearless ADC",                          630000000,      640000000 }, 
   { "Spearlet ADC",                           650000000,      660000000 }, 
   { "DUT IO Chk",                             660000000,      670000000 }, 
   { "GX1 DGS Chk",                            670000000,      670002000 }, 
   { "Cal Resistor",                           240000000,      250000000 }, 
   { "Spearless Cal Resistor",                 640000000,      650000000 }, 
   { "HeatSink",                               250000000,      260000000 }, 
   { "GX1 Data Path Chk",                      260000000,      265000000 }, 
   { "Event Bus Chk",                          265000000,      270000000 }, 
   { "Current Leakage Chk",                    270000000,      270001000 }, 
   { "Pattern",                                670002000,      680000000 }, 
   { "Vernier FIFO screen",                    680000000,      690000000 }, 
   { "Clean Up",                               690000000,      690001000 }, 
   { "Enable DUT safe mode",                   690001000,      690002000 }, 
   { "Disable DUT safe mode",                  690002000,      690003000 }, 
   { "Restore Normal Cal Mode",                690003000,      690004000 }, 
   { "LoadDefaultCal",                         690004000,      690005000 }, 
   { "LoadCal",                                690005000,      690006000 }, 
   { "Init DAC Control",                       690006000,      690007000 }, 
   { "SaveCal",                                690007000,      690008000 }, 

   ///////////////////////////////////////////////////////////////////////

   { "", 0, 0 } // Array terminator

};
