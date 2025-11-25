#pragma once
/****************************************************************************\
* (c) Copyright 2020, Cohu, Inc.                                        *
*   This computer program includes Confidential, Proprietary Information and *
*   is a trade secret of Cohu. Unless otherwise agreed to in writing         *
*   by Cohu, you have no license to use or exploit this program, and         *
*   all use, disclosure, and/or reproduction is prohibited unless authorized *
*   in writing by an officer of Cohu. All Rights Reserved.                   *
\****************************************************************************/

 // Description: Test ID reservations for each Dlog Title 

#include <diagRegistryClass.hxx>

static DiagRegistry WDSP_vrf_Registry[] 
= {
//////////////////////////////////////////////////////////////////////////
// Description                                 First           Last
// ---------------------------------------     -----           ------
   { "Clock Jitter Vrf",                       300000000,      300005000 },
   { "Adc Input Offset Vrf",                   300500000,      400000000 },
   { "Adc Performance Vrf",                    400000000,      400500000 },
   { "Input Path Performance Vrf",             400500000,      500000000 },
   
   // Factory Only Verifies
   { "Adc AC Performance Vrf",                 500000000,      600000000 },
   { "Jesd Sync Performance Vrf",              700000000,      800000000 },
   { "Clock Spurs and Phase Noise Vrf",        800000000,      900000000 },
   { "Adc AC Performance Filter Array Vrf",    900000000,     1000000000 },
   { "Clock Spurs and Phase Noise Filter Array Vrf",1000000000,     1100000000 },

   ///////////////////////////////////////////////////////////////////////

   { "", 0, 0 } // Array terminator

};
