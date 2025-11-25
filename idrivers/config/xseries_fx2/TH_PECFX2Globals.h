#pragma once
/*************************************************************************\
* (c) Copyright 2012-2013 Ltx-Credence Inc, unpublished work.
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of Ltx-Credence.  All use, disclosure, and/or
*   reproduction is prohibited unless authorized in writing by an officer
*   of Ltx-Credence.  All Rights Reserved.
\*************************************************************************/

namespace LTXC {
  int const MAX_BOARDS_X(48); // Total of 48 TH_PECFX2 boards allowed in maximum sized XSeries system
  int const MAX_CHANNELS_PER_BOARD_TH_PECFX2(16);
  int const MAX_RESOURCES_PER_CHANNEL_TH_PECFX2(2); 
  int const MAX_RESOURCES_PER_BOARD_TH_PECFX2(MAX_CHANNELS_PER_BOARD_TH_PECFX2 * MAX_RESOURCES_PER_CHANNEL_TH_PECFX2);

  // Lower case to match IU names in OpTool/Help/AboutThisTester
  char const IU_NAME_TH_PECFX2[] = "fx2";

  char const *const UTL_HWTYPE_TH_PECFX2 = "FX2"; // original hw type
}
