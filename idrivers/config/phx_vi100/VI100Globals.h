#pragma once
/*************************************************************************\
* (c) Copyright 2021-2025, Cohu Inc.                                      *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in writing *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.                                     *
*   All Rights Reserved.                                                  *
\*************************************************************************/
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// VI100Globals.h
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

#include<string.h>

#ifndef DO_PROFILE
//#define DO_FULL_PROFILER   // uncomment this line to do profiling deeper than the top level of a property

#ifdef DO_FULL_PROFILER
#define DO_PROFILE(text)  text
#else
#define DO_PROFILE(text)
#endif
#endif

// CONSTANTS
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
namespace LTXC
{
    constexpr unsigned DEADBAD_VAL(0xDEADBAD0);
    constexpr unsigned DEADBAD_MASK(0xFFFFFFF0);

    namespace PHX_VI100
    {
        constexpr double VIC_RTC_LSB (0.5e-6);  // Run Time Clock period = 500ns

        // hardware type
        constexpr char const* UTL_PHX_HWTYPE_VI100 = "VI100";
        constexpr char const* UTL_PHX_HWTYPE_VI100_16 = "VI100_16";
        char const *const UTL_PHX_HWTYPE_VI100_32 = "VI100_32";
        char const *const UTL_PHX_FAMILY_NAME_VI100 = "VI100";
        char const *const VI100_PRIMARY_RESOURCES_SEG1 = "VI100_PRIMARY_RESOURCES_SEG1";
        char const *const VI100_PRIMARY_RESOURCES_SEG2 = "VI100_PRIMARY_RESOURCES_SEG2";
        char const *const VI100_BANK_RESOURCES_SEG1 = "VI100_BANK_RESOURCES_SEG1";
        char const *const VI100_BANK_RESOURCES_SEG2 = "VI100_BANK_RESOURCES_SEG2";

        // 1 segments of 16 channels for VI100_16
        // 2 segments of 16 channels for VI100_32
        constexpr unsigned short NUM_RESOURCES_PER_CHANNEL (2); // port_type A/B per channel
        constexpr unsigned short NUM_CHANNEL_PER_BANK      (4); // number of channel per bank
        constexpr unsigned short MAX_CHANNELS_PER_SEGMENT  (16);
        constexpr unsigned short MAX_RESOURCES_PER_SEGMENT (MAX_CHANNELS_PER_SEGMENT * NUM_RESOURCES_PER_CHANNEL);

        constexpr unsigned short MAX_SEGMENTS_PER_BOARD_16 (1);
        constexpr unsigned short MAX_SEGMENTS_PER_BOARD_32 (2);
        constexpr unsigned short GetMaxSegPerBoard(char const *const hwType)
        {
            return strcmp(hwType, UTL_PHX_HWTYPE_VI100_16) == 0 ?
                   MAX_SEGMENTS_PER_BOARD_16                    :
                   MAX_SEGMENTS_PER_BOARD_32                    ;
        }

        constexpr unsigned short MAX_CHANNELS_PER_BOARD_16 (MAX_SEGMENTS_PER_BOARD_16 * MAX_CHANNELS_PER_SEGMENT);
        constexpr unsigned short MAX_CHANNELS_PER_BOARD_32 (MAX_SEGMENTS_PER_BOARD_32 * MAX_CHANNELS_PER_SEGMENT);
        constexpr unsigned short GetMaxChannelPerBoard(char const *const hwType)
        {
            return strcmp(hwType, UTL_PHX_HWTYPE_VI100_16) == 0 ?
                   MAX_CHANNELS_PER_BOARD_16                    :
                   MAX_CHANNELS_PER_BOARD_32                    ;
        }

        constexpr unsigned short MAX_RESOURCES_PER_BOARD_16 (MAX_SEGMENTS_PER_BOARD_16 * MAX_RESOURCES_PER_SEGMENT);
        constexpr unsigned short MAX_RESOURCES_PER_BOARD_32 (MAX_SEGMENTS_PER_BOARD_32 * MAX_RESOURCES_PER_SEGMENT);
        constexpr unsigned short GetMaxRsrcPerBoard(char const *const hwType)
        {
            return strcmp(hwType, UTL_PHX_HWTYPE_VI100_16) == 0 ?
                   MAX_RESOURCES_PER_BOARD_16                   :
                   MAX_RESOURCES_PER_BOARD_32                   ;
        }

        constexpr unsigned short NUM_BANKS_PER_BOARD_16 (MAX_CHANNELS_PER_BOARD_16 / NUM_CHANNEL_PER_BANK);
        constexpr unsigned short NUM_BANKS_PER_BOARD_32 (MAX_CHANNELS_PER_BOARD_32 / NUM_CHANNEL_PER_BANK);
        constexpr unsigned short GetMaxBankPerBoard(char const *const hwType)
        {
            return strcmp(hwType, UTL_PHX_HWTYPE_VI100_16) == 0 ?
                   NUM_BANKS_PER_BOARD_16                       :
                   NUM_BANKS_PER_BOARD_32                       ;
        }

        constexpr unsigned short NUM_BANKS_SEGMENT      (MAX_CHANNELS_PER_SEGMENT / NUM_CHANNEL_PER_BANK);

        // factory and board names
        char const *const UTL_PHX_BOARD_NAME_VI100_16     = "PHX_VI100_16";
        char const *const UTL_PHX_BOARD_NAME_VI100_32     = "PHX_VI100_32";
        char const *const UTL_PHX_INSTRUMENT_FAC_VI100_16 = "LTXC_PHX_VI100_16";
        char const *const UTL_PHX_INSTRUMENT_FAC_VI100_32 = "LTXC_PHX_VI100_32";
        char const *const UTL_INSTRUMENT_PARTNUM_VI100_16 = "979-1855";
        char const *const UTL_INSTRUMENT_PARTNUM_VI100_32 = "979-1854";
        char const *const UTL_MEZZANINE_PARTNUM           = "974-1859";
        constexpr int MINIMUM_NEW_VI100_16_VARIATION_ID  = 5; // start from 979-1855-05, use the new mechanism for rails handling
        constexpr int MINIMUM_NEW_VI100_32_VARIATION_ID  = 2; // start from 979-1854-02, use the new mechanism for rails handling

        char const *const UTL_PHX_MODULE_VI100    = "VIC";
        char const *const UTL_PHX_FPGA_NAME_VI100 = "VIC";

        constexpr unsigned short NUM_RESOURCE_1A (0);
        constexpr unsigned short NUM_RESOURCE_8A (14);
        
        constexpr unsigned short NUM_RESOURCE_1B (1);
        constexpr unsigned short NUM_RESOURCE_8B (15);
        
        constexpr unsigned short NUM_RESOURCE_9A (16);
        constexpr unsigned short NUM_RESOURCE_16A (30);
        
        constexpr unsigned short NUM_RESOURCE_9B (17);
        constexpr unsigned short NUM_RESOURCE_16B (31);
        
        constexpr unsigned short NUM_RESOURCE_17A (32);
        constexpr unsigned short NUM_RESOURCE_24A (46);
        
        constexpr unsigned short NUM_RESOURCE_17B (33);
        constexpr unsigned short NUM_RESOURCE_24B (47);
        
        constexpr unsigned short NUM_RESOURCE_25A (48);
        constexpr unsigned short NUM_RESOURCE_32A (62);
        
        constexpr unsigned short NUM_RESOURCE_25B (49);
        constexpr unsigned short NUM_RESOURCE_32B (63);

        constexpr int ITRG_CSR_DEPTH(8); // fixed hydrant depth (derived from CPI); for VI100 rd ITRG_CSR_P_MAX=8 (may differ on other instrument)
        constexpr int EVMAP_DEPTH(8);    // fixed hydrant depth; for VI100 rd ITRG_CSR_P_MAX=8 (may differ on other instrument)
    }

    namespace VI100_TMU {
        char const *const  DRIVER_NAME                = "vi100_tmu";
        char const *const  GENERIC_NAME               = "tmu";
    }

    namespace VI100_VI {
        char const *const  DRIVER_NAME                = "vi100_vi";
        char const *const  GENERIC_NAME               = "vi";
    }
}
