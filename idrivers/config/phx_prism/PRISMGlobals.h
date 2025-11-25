#pragma once
/*************************************************************************\
* (c) Copyright 2018-2018, LTX-Credence Corporation
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in
*   writing by LTX-Credence, you have no license to use or exploit this
*   program, and all use, disclosure, and/or reproduction is prohibited
*   unless authorized in writing by an officer of LTX-Credence.
*   All Rights Reserved.
\*************************************************************************/

namespace LTXC {
    namespace PHX_PRISM {
        int const MAX_RESOURCES_PER_SEGMENT_AWGPRISM(8);
        int const MAX_RESOURCES_PER_SEGMENT_DIGPRISM(8);
        int const MAX_ALT_RESOURCES_PER_SEGMENT_AWGPRISM(4);
        int const MAX_ALT_RESOURCES_PER_SEGMENT_DIGPRISM(4);
        int const MAX_VCOM_RESOURCES_PER_SEGMENT_AWGPRISM(4);
        int const MAX_VCOM_RESOURCES_PER_SEGMENT_DIGPRISM(4);
        int const MAX_VCOM_ALT_RESOURCES_PER_SEGMENT_AWGPRISM(2);
        int const MAX_VCOM_ALT_RESOURCES_PER_SEGMENT_DIGPRISM(2);
        //int const MAX_RESOURCES_PER_SEGMENT(MAX_RESOURCES_PER_SEGMENT_AWGPRISM + MAX_RESOURCES_PER_SEGMENT_DIGPRISM + MAX_VCOM_RESOURCES_PER_SEGMENT_AWGPRISM + MAX_VCOM_RESOURCES_PER_SEGMENT_DIGPRISM);
        int const MAX_RESOURCES_PER_SEGMENT(64); // out of which 28 are unused
        int const MAX_SEGMENTS_PRISM(4);
        int const MAX_SEGMENTS_AWGPRISM(MAX_SEGMENTS_PRISM); // 4
        int const MAX_SEGMENTS_DIGPRISM(MAX_SEGMENTS_PRISM); // 4
        int const MAX_RESOURCES_PER_BOARD_AWGPRISM(MAX_RESOURCES_PER_SEGMENT_AWGPRISM * MAX_SEGMENTS_AWGPRISM); // 32=8*4
        int const MAX_RESOURCES_PER_BOARD_DIGPRISM(MAX_RESOURCES_PER_SEGMENT_DIGPRISM * MAX_SEGMENTS_DIGPRISM); // 32=8*4
        int const MAX_VCOM_RESOURCES_PER_BOARD_AWGPRISM(MAX_VCOM_RESOURCES_PER_SEGMENT_AWGPRISM * MAX_SEGMENTS_AWGPRISM); // 16=4*4
        int const MAX_VCOM_RESOURCES_PER_BOARD_DIGPRISM(MAX_VCOM_RESOURCES_PER_SEGMENT_DIGPRISM * MAX_SEGMENTS_DIGPRISM); // 16=4*4
        int const MAX_RESOURCES_PER_BOARD(MAX_RESOURCES_PER_SEGMENT * MAX_SEGMENTS_PRISM); // 256=64*4
        int const MAX_CHANNELS_PER_SEGMENT_PRISM(2);
        int const MAX_CHANNELS_PER_SEGMENT_AWGPRISM(MAX_CHANNELS_PER_SEGMENT_PRISM); // 2
        int const MAX_CHANNELS_PER_SEGMENT_DIGPRISM(MAX_CHANNELS_PER_SEGMENT_PRISM); // 2
        int const MAX_CHANNELS_PER_BOARD_AWGPRISM(MAX_SEGMENTS_AWGPRISM*MAX_CHANNELS_PER_SEGMENT_AWGPRISM); // 8=4*2
        int const MAX_CHANNELS_PER_BOARD_DIGPRISM(MAX_SEGMENTS_DIGPRISM*MAX_CHANNELS_PER_SEGMENT_DIGPRISM); // 8=4*2
        int const MAX_RESOURCES_PER_CHANNEL_AWGPRISM(4);
        int const MAX_RESOURCES_PER_CHANNEL_DIGPRISM(4);
        int const MAX_ALT_PORTS_PER_CHANNEL_AWGPRISM(2);
        int const MAX_ALT_PORTS_PER_CHANNEL_DIGPRISM(2);
        int const MAX_VCM_RESOURCES_PER_CHANNEL_AWGPRISM(2);
        int const MAX_VCM_RESOURCES_PER_CHANNEL_DIGPRISM(2);
        int const MAX_VCM_ALT_RESOURCES_PER_CHANNEL_AWGPRISM(1);
        int const MAX_VCM_ALT_RESOURCES_PER_CHANNEL_DIGPRISM(1);

        char const *const UTL_PHX_MODULE_PRISM = "PRISM";
        char const *const UTL_PHX_HWTYPE_AWGPRISM = "AWGPRISM";
        char const *const UTL_PHX_HWTYPE_DIGPRISM = "DIGPRISM";
        char const *const UTL_PHX_HWTYPE_AWGPRISM_ALT = "AWGPRISM_ALT";
        char const *const UTL_PHX_HWTYPE_DIGPRISM_ALT = "DIGPRISM_ALT";
        char const *const UTL_PHX_HWTYPE_AWGPRISM_VCOM = "AWGPRISM_VCM";
        char const *const UTL_PHX_HWTYPE_DIGPRISM_VCOM = "DIGPRISM_VCM";
        char const *const UTL_PHX_HWTYPE_AWGPRISM_VCOM_ALT = "AWGPRISM_VCM_ALT";
        char const *const UTL_PHX_HWTYPE_DIGPRISM_VCOM_ALT = "DIGPRISM_VCM_ALT";
        char const *const UTL_PHX_BOARD_NAME_PRISM = "PHX_PRISM";
        char const *const UTL_PHX_INSTRUMENT_FAC_PRISM = "LTXC_PHX_PRISM";

        char const *const UTL_DRIVER_NAME_AWGPRISM = "awgprism";
        char const *const UTL_DRIVER_NAME_DIGPRISM = "digprism";
        char const *const UTL_DRIVER_NAME_MTXPRISM = "prism_mtx";

        char const *const PRISM_DSP_RESOURCE_GROUP = "PRISM_DSP";
        char const *const PRISM_VCM1_RESOURCE_GROUP = "PRISM_VCM1";
        char const *const PRISM_VCM2_RESOURCE_GROUP = "PRISM_VCM2";

        char const *const PRISM_AWG_CHAN1_RESOURCE_GROUP = "PRISM_AWG_CHAN1";
        char const *const PRISM_AWG_CHAN2_RESOURCE_GROUP = "PRISM_AWG_CHAN2";
        char const *const PRISM_DIG_CHAN1_RESOURCE_GROUP = "PRISM_DIG_CHAN1";
        char const *const PRISM_DIG_CHAN2_RESOURCE_GROUP = "PRISM_DIG_CHAN2";
        char const *const PRISM_AWG_ALT_CHAN1_RESOURCE_GROUP = "PRISM_AWG_ALT_CHAN1";
        char const *const PRISM_AWG_ALT_CHAN2_RESOURCE_GROUP = "PRISM_AWG_ALT_CHAN2";
        char const *const PRISM_DIG_ALT_CHAN1_RESOURCE_GROUP = "PRISM_DIG_ALT_CHAN1";
        char const *const PRISM_DIG_ALT_CHAN2_RESOURCE_GROUP = "PRISM_DIG_ALT_CHAN2";
        char const *const PRISM_AWG_VCM_ALT_CHAN1_RESOURCE_GROUP = "PRISM_AWG_VCM_ALT_CHAN1";
        char const *const PRISM_AWG_VCM_ALT_CHAN2_RESOURCE_GROUP = "PRISM_AWG_VCM_ALT_CHAN2";
        char const *const PRISM_DIG_VCM_ALT_CHAN1_RESOURCE_GROUP = "PRISM_DIG_VCM_ALT_CHAN1";
        char const *const PRISM_DIG_VCM_ALT_CHAN2_RESOURCE_GROUP = "PRISM_DIG_VCM_ALT_CHAN2";

        char const *const PRISM_AWG_A_RESOURCE_GROUP = "PRISM_AWG_A";
        char const *const PRISM_AWG_B_RESOURCE_GROUP = "PRISM_AWG_B";
        char const *const PRISM_AWG_P_RESOURCE_GROUP = "PRISM_AWG_P";
        char const *const PRISM_AWG_N_RESOURCE_GROUP = "PRISM_AWG_N";
        char const *const PRISM_DIG_A_RESOURCE_GROUP = "PRISM_DIG_A";
        char const *const PRISM_DIG_B_RESOURCE_GROUP = "PRISM_DIG_B";
        char const *const PRISM_DIG_P_RESOURCE_GROUP = "PRISM_DIG_P";
        char const *const PRISM_DIG_N_RESOURCE_GROUP = "PRISM_DIG_N";

        char const *const PRISM_ALTP_RESOURCE_GROUP = "PRISM_ALTP";
        char const *const PRISM_ALTN_RESOURCE_GROUP = "PRISM_ALTN";
        char const *const PRISM_AWGPRISM_WITH_ALT_RESOURCE_GROUP = "PRISM_AWG_WITH_ALT";
        char const *const PRISM_DIGPRISM_WITH_ALT_RESOURCE_GROUP = "PRISM_DIG_WITH_ALT";

        // constants to complement XDB registers
        enum {
            SRC_TONE_SEQ_DATA_LSB_FTW = 0,
            SRC_TONE_SEQ_DATA_LSB_POW = 2,
            SRC_TONE_SEQ_DATA_LSB_ASF = 1,
        };
        unsigned const SRC_TONE_SEQ_DATA_FTW_MASK  (0xFFFFFFFF);
        unsigned const SRC_TONE_SEQ_DATA_FTW_OFFSET(0);
        unsigned const SRC_TONE_SEQ_DATA_POW_MASK  (0x0000FFFF);
        unsigned const SRC_TONE_SEQ_DATA_POW_OFFSET(0);
        unsigned const SRC_TONE_SEQ_DATA_ASF_MASK  (0x3FFF0000);
        unsigned const SRC_TONE_SEQ_DATA_ASF_OFFSET(16);
    }
}
