#pragma once
/*************************************************************************\
* (c) Copyright 2010-2013 Ltx-Credence Inc, unpublished work.
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of Ltx-Credence.  All use, disclosure, and/or
*   reproduction is prohibited unless authorized in writing by an officer
*   of Ltx-Credence.  All Rights Reserved.
\*************************************************************************/
namespace LTXC {
  int const MAX_BOARDS_X(48); // Total of 48 FX boards allowed in maximum sized XSeries system
  int const MAX_CHANNELS_PER_BOARD_FX(16);
  int const MAX_RESOURCES_PER_CHANNEL_FX(1); 
  int const MAX_RESOURCES_PER_BOARD_FX(MAX_CHANNELS_PER_BOARD_FX * MAX_RESOURCES_PER_CHANNEL_FX);

  // Lower case to match IU names in OpTool/Help/AboutThisTester
  char const IU_NAME_TH_PECFX[] = "fx1";
  char const IU_NAME_TH_FACFX[] = "fx1_faxb";

  char const *const UTL_HWTYPE_TH_PECFX = "FX1"; // original hw type
  char const *const UTL_HWTYPE_TH_FACFX = "TH_FACFX"; // original hw type
}
