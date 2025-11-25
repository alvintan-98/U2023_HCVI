#pragma once
/*************************************************************************\
* (c) Copyright 2010-2013 Ltx-Credence Inc, unpublished work.
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of Ltx-Credence.  All use, disclosure, and/or
*   reproduction is prohibited unless authorized in writing by an officer
*   of Ltx-Credence.  All Rights Reserved.
\*************************************************************************/

namespace LTXC {
  int const MAX_CHANNELS_PER_BOARD_TMBDFX(3);
  int const MAX_RESOURCES_PER_CHANNEL_TMBDFX(1);
  int const MAX_RESOURCES_PER_BOARD_TMBDFX(MAX_CHANNELS_PER_BOARD_TMBDFX * MAX_RESOURCES_PER_CHANNEL_TMBDFX);

	
  char const *const UTL_HWTYPE_TH_TMBDFX_DIR_TMP_REFCLK = "TH_TMBDFX_DIR_TMP_REFCLK";
  char const *const UTL_HWTYPE_TH_TMBDFX_DIR_TMP        = "TH_TMBDFX_DIR_TMP";
  char const *const UTL_HWTYPE_TH_TMBDFX_DIR_REFCLK     = "TH_TMBDFX_DIR_REFCLK";
  char const *const UTL_HWTYPE_TH_TMBDFX_DIR            = "TH_TMBDFX_DIR";
  char const *const UTL_HWTYPE_TH_TMBDFX_TMU_REFCLK     = "TH_TMBDFX_TMU_REFCLK";
  char const *const UTL_HWTYPE_TH_TMBDFX_TMU            = "TH_TMBDFX_TMU";
  char const *const UTL_HWTYPE_TH_TMBDFX_REFCLK         = "TH_TMBDFX_REFCLK";
  char const *const UTL_HWTYPE_TH_TMBDFX                = "TH_TMBDFX";
}
