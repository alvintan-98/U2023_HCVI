#pragma once
/*************************************************************************\
* (c) Copyright 2016-2017, LTX-Credence Corporation
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in
*   writing by LTX-Credence, you have no license to use or exploit this
*   program, and all use, disclosure, and/or reproduction is prohibited
*   unless authorized in writing by an officer of LTX-Credence.
*   All Rights Reserved.
\*************************************************************************/

namespace LTXC {
    namespace PHX_AT1x {
        int const RESOURCE_CHANNEL_OFFSET(1);
        // 4 segments of 16 channels each.
        int const NUM_SEGMENTS(4);
        int const MAX_RESOURCES_PER_SEGMENT(16); 
        int const MAX_RESOURCES_PER_BOARD(MAX_RESOURCES_PER_SEGMENT * NUM_SEGMENTS);
        int const MAX_HW_TYPES(1); // AT1x

        // globals needed for resource groups
        char const *const UTL_PHX_AT1x_NAME_PREFIX = "AT";
        char const *const UTL_PHX_MODULE_AT1x = "AT1x";
        char const *const UTL_PHX_BOARD_NAME_AT1x = "PHX_AT1x";
        char const *const UTL_PHX_INSTRUMENT_FAC_AT1x = "LTXC_PHX_AT1x";
        char const *const UTL_PHX_HWTYPE_AT1x = "AT1x";
        char const *const UTL_PHX_HWTYPE_AT1x_DIGITAL = "AT1xDIGITAL";
        char const *const UTL_PHX_HWTYPE_AT1x_DC = "AT1xDC";
    }
}
