#pragma once
/*************************************************************************\
* (c) Copyright 2022-2023, Cohu Inc.                                      *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in writing *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.  All Rights Reserved.               *
\*************************************************************************/

namespace LTXC {
  namespace PHX_FPVI {

    int const NUM_RESOURCES_PER_SIDE_FPVI(6); // mtx rscs per side
    int const NUM_SIDES_FPVI(2); // mtx rscs sides HS/LS
    int const NUM_RESOURCES_PER_CHANNEL_FPVI(NUM_RESOURCES_PER_SIDE_FPVI * NUM_SIDES_FPVI); // mtx rscs
    int const NUM_CHANNELS_PER_BOARD_FPVI(8);
    int const NUM_RESOURCES_PER_BOARD_FPVI_MTX(32); // 4 (HF/LF/HS/LS) * 8 channels
    int const NUM_RESOURCES_PER_BOARD_FPVI_VI(NUM_RESOURCES_PER_CHANNEL_FPVI * NUM_CHANNELS_PER_BOARD_FPVI); // 96+32=12*8
    int const NUM_RESOURCES_PER_BOARD_FPVI(NUM_RESOURCES_PER_BOARD_FPVI_VI + NUM_RESOURCES_PER_BOARD_FPVI_MTX);
    int const AWG_RAM_PER_CHANNEL_FPVI(65536); // channel ram size

    char const *const UTL_BOARD_NAME_FPVI("PHX_FPVI");
    char const *const UTL_BOARD_FULLNAME_FPVI("LTXC_PHX_FPVI");
    char const *const UTL_HWTYPE_FPVI("FPVI");

    char const *const UTL_DRIVER_NAME_FPVI("fpvi");
    char const *const UTL_DRIVER_NAME_FPVIMTX("fpvi_mtx");
  }
}
