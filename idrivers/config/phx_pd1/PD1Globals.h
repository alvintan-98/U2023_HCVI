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
  int const MAX_VI_CHANNELS_PER_BOARD_PD1(320);
  int const MAX_RESOURCES_PER_BOARD_PD1(322); // VI channels + 2 alt PMU IN resources

  // globals needed for PD1 resource groups
  char const *const UTL_PHX_HWTYPE_PD1 = "PD1";
  char const *const UTL_PHX_HWTYPE_PD2 = "PD2";
  char const *const UTL_PHX_BOARD_NAME_PD1 = "PHX_PD1x";
  char const *const UTL_PHX_BOARD_NAME_PD2 = "PHX_PD2x";
}
