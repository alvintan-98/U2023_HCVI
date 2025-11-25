#pragma once
/*************************************************************************\
* (c) Copyright 2020-2020, Cohu Inc.
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of Cohu.  Unless otherwise agreed to in
*   writing by Cohu, you have no license to use or exploit this
*   program, and all use, disclosure, and/or reproduction is prohibited
*   unless authorized in writing by an officer of Cohu.
*   All Rights Reserved.
\*************************************************************************/

namespace LTXC {
namespace PHX_PD3x {
    int const RESOURCE_CHANNEL_OFFSET(1);

    // 4 segments of 80 channels each.
    int const MAX_RESOURCES_PER_SEGMENT(80);
    int const NUM_SEGMENTS(4);
    int const MAX_RESOURCES_PER_BOARD(MAX_RESOURCES_PER_SEGMENT * NUM_SEGMENTS);
    int const NUM_SECTIONS(NUM_SEGMENTS);
    int const MAX_CHANNELS_PER_BOARD(MAX_RESOURCES_PER_BOARD);
    int const MAX_ADCS_PER_BOARD(40); // max ADCs or PMUs per board

    // globals needed for resource groups
    char const *const UTL_PHX_PD3x_NAME_PREFIX = "VI";
    char const *const UTL_PHX_MODULE_PD3x = "PD3x";
    char const *const UTL_PHX_FPGA_NAME_PD3x = "PD3";
    char const *const UTL_PHX_DIGITAL_TYPE_PD = "PD";

    char const *const UTL_PHX_HWTYPE_PD3x = "PD3x";
    char const *const UTL_PHX_BOARD_NAME_PD3x = "PHX_PD3x";
    char const *const UTL_PHX_INSTRUMENT_FAC_PD3x = "LTXC_PHX_PD3x";
    char const *const PD3x_PART_NUMBER = "979-1816";

    // Need a 2 sec wait when switching the compliance mode
    const int COMPLIANCE_MODE_SWITCHING_DELAY(2000000);

} // namespace PHX_PD3x
} // namespace LTXC

