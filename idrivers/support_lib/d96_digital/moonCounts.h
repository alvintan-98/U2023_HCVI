/*************************************************************************\
* (c) Copyright 2014-2014, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

#pragma once

// Converts DPIN96 sequencer periods (expressed as 1/10 femto second, or base
// units of 1E-16) to count values for the Ref50 moon counter.
//

typedef struct {
 unsigned int const period;
 unsigned short const ref50MoonCount;   // counter runs at 100 MHz
 unsigned short const moonPeriod;
} moonCountStruct;

moonCountStruct d96MoonCounts[] = {
// Note that the period values given here will all fit within a 32 bit
// unsigned integer.
{100000000, 100, 1000 },
};
unsigned const numMoonPeriods = sizeof(d96MoonCounts) / sizeof(d96MoonCounts[0]);
