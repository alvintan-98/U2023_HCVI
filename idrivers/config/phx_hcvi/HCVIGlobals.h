#pragma once
/*************************************************************************\
* (c) Copyright 2025-2025, Cohu Inc.                                      *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in writing *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.  All Rights Reserved.               *
\*************************************************************************/
#include "cosmlib/bitmask/BitMask.h"

namespace LTXC {
  namespace PHX_HCVI {    
    Cosmos::BitMask const SW_SEG_RSRCS("0-5"); // Mapped to SegBus, 2 channels/seg, Ports A, B, AB

    constexpr int NUM_RESOURCES_PER_CHANNEL_HCVI(3); // 3 ports (A, B, AB)
    const int NUM_RESOURCES_PER_SEGMENT_HCVI(SW_SEG_RSRCS.numBits());
    constexpr int RESOURCES_SPACE_SIZE_PER_SEGMENT_HCVI(8); // 2 channel/seg * 3 ports/channel + 2 unused
    constexpr int NUM_CHANNELS_PER_SEGMENT_HCVI(2);
    constexpr int NUM_SEGMENTS_PER_BOARD_HCVI(2);
    constexpr int NUM_CHANNELS_PER_BOARD_HCVI(NUM_CHANNELS_PER_SEGMENT_HCVI * NUM_SEGMENTS_PER_BOARD_HCVI);
    constexpr int NUM_RESOURCES_PER_BOARD_HCVI(NUM_RESOURCES_PER_CHANNEL_HCVI * NUM_CHANNELS_PER_BOARD_HCVI);

    char const *const UTL_BOARD_NAME_HCVI("PHX_HCVI");
    char const *const UTL_BOARD_NAME_HCVI_EMUL("PHX_HCVI_EMUL");
    char const *const UTL_BOARD_FULLNAME_HCVI("LTXC_PHX_HCVI");
    char const *const UTL_BOARD_FULLNAME_HCVI_EMUL("LTXC_PHX_HCVI_EMUL");
    char const *const UTL_HWTYPE_HCVI("HCVI");

    char const *const UTL_DRIVER_NAME_HCVI("hcvi");

    constexpr int ITRG_CSR_DEPTH(8); // fixed hydrant depth (derived from CPI); for HCVI rd ITRG_CSR_P_MAX=8 (may differ on other instrument)
    constexpr int EVMAP_DEPTH(8);    // fixed hydrant depth; for HCVI rd ITRG_CSR_P_MAX=8 (may differ on other instrument)
  }
}
