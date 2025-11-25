#pragma once
/*************************************************************************\
* (c) Copyright 2015-2022, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/
namespace LTXC {
  namespace TailorUcst { // cannot use Ucst (already a class name) or UCST (already a global Ucst instance name)
    // Per-channel UCST has 12 registers for HV_MODE, NODE_SW, DISC;
    // for example, HV_MODE_0 .. HV_MODE_11, NODE_0_SW .. NODE_11_SW, and DISC_0 .. DISC_11
    int const MAX_NUM_OF_PER_CHAN_UCST_REGISTERS(12);
    int const MAX_ALL_GX_SLOTS(32); // max number of all GX slots in the first IMA
    int const MAX_ASSOC_GX_SLOTS(8);
    // Here is the mapping from the GX slot numbers (in first IMA) to the UCST channel indexes (where -1 is invalid index):
    // GX1 slot numbers:                                0  1  2  3  4  5  6  7  8  9 10 11 12 13 14 15 16 17 18 19 20 21 22 23 24 25 26 27 28 29 30 31
    //                                                 -----------------------------------------------------------------------------------------------
    // UCST channel indexes:                           -1 -1  0,-1 -1  2  1 -1 -1  3  4 -1 -1  6  5 -1 -1  7 -1 -1 -1 -1 -1 -1 -1 -1 -1 -1 -1 -1 -1 -1
    int const gxSlotsToUcstChannels[MAX_ALL_GX_SLOTS] {-1,-1, 0,-1,-1, 2, 1,-1,-1, 3, 4,-1,-1, 6, 5,-1,-1, 7,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1};

    // Here is the mapping from the UCST channel indexes to the GX slot numbers:
    // UCST Channel indexes:                             0  1  2  3   4   5   6   7
    //                                                   --------------------------
    // GX1 slot numbers:                                 2  6  5  9  10  14  13  17
    int const ucstChannelsToGxSlots[MAX_ASSOC_GX_SLOTS] {2, 6, 5, 9, 10, 14, 13, 17};
    //static int const associatedGxSlots[MAX_ASSOC_GX_SLOTS] {2, 6, 5, 9, 10, 14, 13, 17};
    int const *const aEnd(ucstChannelsToGxSlots + MAX_ASSOC_GX_SLOTS);
  }
}
