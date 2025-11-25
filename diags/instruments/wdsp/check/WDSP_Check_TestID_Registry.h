#pragma once
/****************************************************************************\
* (c) Copyright 2019-2020, Cohu, Inc.                                        *
*   This computer program includes Confidential, Proprietary Information and *
*   is a trade secret of Cohu. Unless otherwise agreed to in writing         *
*   by Cohu, you have no license to use or exploit this program, and         *
*   all use, disclosure, and/or reproduction is prohibited unless authorized *
*   in writing by an officer of Cohu. All Rights Reserved.                   *
\****************************************************************************/

 // Description: Test ID reservations for each Dlog Title 

#include <diagRegistryClass.hxx>

static DiagRegistry WDSP_ck_Registry[] 
= {
//////////////////////////////////////////////////////////////////////////
// Description                                 First           Last
// ---------------------------------------     -----           ------
   { "Databus Chk",                            100000000,      100500000 },
   { "Power Monitor Chk",                      110000000,      110500000 },
   { "DFA Status Chk",                         120000000,      120500000 },
   { "Memory Initialization Chk",              130000000,      130500000 },
   { "DIG BIST Memory Chk",                    140000000,      140500000 },
   { "DIG Sample Memory RW Chk",               150000000,      150500000 },
   { "DIG Clock Module Connectivity Chk",      160000000,      160500000 },
   { "DIG DDS Register RW Chk",                170000000,      170500000 },
   { "DIG JESD Lane Clock Chk",                180000000,      180500000 },
   { "DIG JESD Interface Chk",                 190000000,      190500000 },
   { "DIG Overrange Communication Chk",        200000000,      200500000 },
   { "Sync Bus Chk",                           210000000,      210500000 },
   { "Cross Segment Connectivity Chk",         220000000,      220500000 },
   { "ADC Sysref Alignment Chk",               230000000,      230500000 },
   { "FPGA Sysref Alignment Chk",              300000000,      300500000 },
   { "PCIe Cable Chk",                         300600000,      300700000 },
   { "Register Chk",                           310000000,      310500000 },
//   { "Clean Up",                               690000000,      690001000 },

   ///////////////////////////////////////////////////////////////////////

   { "", 0, 0 } // Array terminator

};
