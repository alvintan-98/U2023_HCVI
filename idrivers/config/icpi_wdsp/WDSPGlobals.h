#pragma once
/*************************************************************************\
* (c) Copyright 2019-2020, Cohu Inc.                                      *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in writing *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.                                     *
*   All Rights Reserved.                                                  *
\*************************************************************************/
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// WDSPGlobals.h
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// 2019-01-20
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

// CONSTANTS
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
namespace LTXC
{
  namespace WDSP_DIG 
  {
    // board definitions
    // - A wdsp_dig board contains 2 slices/segments.
    // - Each slice contains 2 ADC (each is a DIG)
    const unsigned short MAX_RESOURCES_PER_CHANNEL(2); // 2: A,B
    const unsigned short MAX_CHANNELS_PER_SEGMENT (2); // 2: 1,2 ; 3,4
    const unsigned short MAX_SEGMENTS_PER_BOARD   (2);
    const unsigned short MAX_CHANNELS_PER_BOARD   (MAX_SEGMENTS_PER_BOARD * MAX_CHANNELS_PER_SEGMENT); // 4=2*2
    const unsigned short MAX_RESOURCES_PER_BOARD  (MAX_CHANNELS_PER_BOARD * MAX_RESOURCES_PER_CHANNEL); // 8=2*2*2
    const unsigned short MAX_RESOURCES_PER_SEGMENT(MAX_CHANNELS_PER_SEGMENT * MAX_RESOURCES_PER_CHANNEL); // 4=2*2

    const unsigned short MIN_SLOT                  = 13;  // first valid PAx digital slot in cage 0 (PAx is a single cage system)
    const unsigned short MAX_SLOT                  = 21;  // last valid PAx digital slot in cage 0 (PAx is a single cage system)

    // factory and board names
    char const *const UTL_BOARD_NAME_WDSP_DIG = "WDSP_DIG";
    char const *const UTL_BOARD_NAME_WDSP = "WDSP";
    char const *const UTL_BOARD_NAME_PHX_WDSP = "PHX_WDSP";
    char const *const UTL_INSTRUMENT_FAC_WDSP_DIG = "LTXC_WDSP_DIG";
    char const *const UTL_INSTRUMENT_FAC_WDSP = "LTXC_WDSP"; // Small footprint Sailboat instrument name
    char const *const UTL_INSTRUMENT_PARTNUM_WDSP_DIG = "974-1801";
    char const *const UTL_INSTRUMENT_PARTNUM_WDSP = "979-1817";
    char const *const UTL_INSTRUMENT_PARTNUM_PHX_WDSP = "979-1847";

    // hardware type
    char const *const UTL_HWTYPE_WDSP_DIG = "WDSPDIG";  // Digitizer instrument

    // driver name
    char const *const UTL_DRIVER_NAME_WDSP_DIG = "wdsp";

  }
}

