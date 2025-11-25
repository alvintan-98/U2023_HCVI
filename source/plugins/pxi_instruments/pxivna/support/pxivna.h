#pragma once
/*************************************************************************\
* (c) Copyright 2020-2020, Cohu Inc.                                      *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in         *
*   writing by Cohu, you have no license to use or exploit this           *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of Cohu.                   *
*   All Rights Reserved.                                                  *
\*************************************************************************/

namespace LTXC
{
namespace PXIVNA
{
    const char BOARD_NAME[]             = "KS_PXI_M9037A";
    const int MAX_SLOTS_PER_IMA_PHX     = 20;    // max # slots per IMA (crate)
                                                 // on a PHX tester Infrastructure
    const int MAX_CHANNELS_PER_BOARD    = 72;    // max # channels board (slot)
    const int MAX_CALSEGMENTS_PER_BOARD = 3;    // max # calsegments board (slot)
    const int MAX_CHANNELS_PER_IMA_PHX  = MAX_CHANNELS_PER_BOARD * MAX_SLOTS_PER_IMA_PHX;
    const int MAX_CHANNELS_PER_IMA      = MAX_CHANNELS_PER_IMA_PHX;

    // TODO:  change this to better reflect the PXI instrument name.
    const char HARDWARE_TYPENAME[]   = "KS_PXI_M9037A";
    // Must match driver name in Makefile.3pdi
    const char PHYSICAL_DRIVERNAME[] = "pxivna_rf";
    const char GENERIC_DRIVERNAME[]  = "rf";
    const char IU_NAME[]             = "pxivna";

    // Other instrument specific constants and enums go here.

}
}
