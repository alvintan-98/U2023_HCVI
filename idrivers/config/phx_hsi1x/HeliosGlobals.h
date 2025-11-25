#pragma once
/****************************************************************************\
* (c) Copyright 2014-2014, LTX-Credence Corporation                          *
*   This computer program includes Confidential, Proprietary Information and *
*   is a trade secret of LTX-Credence. Unless otherwise agreed to in writing *
*   by LTX-Credence, you have no license to use or exploit this program, and *
*   all use, disclosure, and/or reproduction is prohibited unless authorized *
*   in writing by an officer of LTX-Credence. All Rights Reserved.           *
\****************************************************************************/
namespace LTXC {
    namespace Helios {
        int const LANES_PER_SEGMENT(16);
        int const SEGMENTS_PER_BOARD(2);
        int const MAX_SERDES_LANES_PER_BOARD(LANES_PER_SEGMENT*SEGMENTS_PER_BOARD);
        int const NUM_DUTCHANNELS_PER_LANE(4); // Txp/n + Rxp/n per lane.
        int const MAX_TX_DUTCHANNELS_PER_BOARD(MAX_SERDES_LANES_PER_BOARD * 2);
        int const MAX_RX_DUTCHANNELS_PER_BOARD(MAX_SERDES_LANES_PER_BOARD * 2);
        int const MAX_DUTCHANNELS_PER_BOARD(MAX_TX_DUTCHANNELS_PER_BOARD + MAX_RX_DUTCHANNELS_PER_BOARD);

        int const MAX_ADC_SAMPLES(1024);
        int const MAX_DUTCHANNELS_PER_PORT(12);
        int const MAX_PORTS_PER_BOARD(10);

        int const HELIOS_COARSE_DELAY_DEFAULT ( +768 );  // Default coarse DriveOffset setting (full range; range is +768 to -768 (note polarity is opposite from fine-delay register as a function of FW))
        int const HELIOS_FINE_DELAY_DEFAULT ( -300000 ); // Default fine DriveOffset setting (min range; range is -300000 to +300000 (note polarity is opposite from coarse-delay register as a function of FW))

        char const *const UTL_PHX_BOARD_NAME_HSI1x = "PHX_HSI1x";
        char const *const UTL_PHX_BOARD_NAME_HSI2x = "PHX_HSI2x";

        // globals needed for Helios resource descriptors
        char const *const UTL_INSTR_NAME_HSI1x = "HSI1x"; // All HSI1x channels are of this base name.
        char const *const UTL_HWTYPE_HSI1x_TX  = "HSI1x_TX";
        char const *const UTL_HWTYPE_HSI1x_RX  = "HSI1x_RX";

        char const *const UTL_INSTR_NAME_HSI2x = "HSI2x"; // All HSI2x channels are of this base name.
        char const *const UTL_HWTYPE_HSI2x_TX  = "HSI2x_TX";
        char const *const UTL_HWTYPE_HSI2x_RX  = "HSI2x_RX";
        char const *const UTL_HWTYPE_HSI2x_PGEN_TX = "HSI2x_PGEN_TX";
        char const *const UTL_HWTYPE_HSI2x_PGEN_RX = "HSI2x_PGEN_RX";
        char const *const UTL_HWTYPE_HSI2x_PMU_TX  = "HSI2x_PMU_TX";
        char const *const UTL_HWTYPE_HSI2x_PMU_RX  = "HSI2x_PMU_RX";
        char const *const UTL_HWTYPE_HSI2x_MBD_TX  = "HSI2x_MBD_TX";
        char const *const UTL_HWTYPE_HSI2x_MBD_RX  = "HSI2x_MBD_RX";

        char const *const UTL_INSTR_NAME_HSI_COMMON = "HSI_COMMON"; // All HSI1x and HSI2x channels are of this base name.
        char const *const UTL_HWTYPE_HSI_COMMON_TX  = "HSI_COMMON_TX";
        char const *const UTL_HWTYPE_HSI_COMMON_RX  = "HSI_COMMON_RX";

        char const *const UTL_HSI1x_FPGA_NAME  = "Helios";
        char const *const UTL_HSI2x_FPGA_NAME  = "HS2";
        char const *const UTL_HSI_PATTERN_GENERATOR  = "HSI1PG";
        char const *const UTL_HELIOS2_BOARD  = "Helios2";

        double const UTL_HELIOS_LEVEL_RESOLUTION ( 1e-6 );
        double const UTL_HELIOS_VSWING_MIN ( 0.02 );
        double const UTL_HELIOS_VSWING_MAX ( 1.0 );
        double const UTL_HELIOS_VSWING_DEFAULT ( UTL_HELIOS_VSWING_MIN );
    }
    char const *const UTL_PHX_DIGITAL_TYPE_HSI = "HSI";
}
