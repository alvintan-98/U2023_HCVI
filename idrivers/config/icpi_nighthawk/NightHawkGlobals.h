#pragma once
/*************************************************************************\
* (c) Copyright 2013-2013 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Credence.  All use, disclosure, and/or       *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/

namespace LTXC {
  int const MAX_NH_BRICK_PER_BUCKET(2); // brick Ch1 and brick Ch2
  int const MAX_NH_RESOURCES_PER_BRICK(4); // 4 ports

  char const *const UTL_NH_HWTYPE_AWGNH   = "AWGNH";
  char const *const UTL_NH_HWTYPE_DIGNH   = "DIGNH";
  char const *const UTL_NH_HWTYPE_RFNH    = "RFNH";
  char const *const UTL_NH_HWTYPE_RFNHCLK = "RFNHCLK";

  char const *const UTL_NH_IUNAME_AWGNH   = "awgnh";
  char const *const UTL_NH_IUNAME_DIGNH   = "dignh";
  char const *const UTL_NH_IUNAME_RFNH    = "rfnh";
  char const *const UTL_NH_IUNAME_RFNHCLK = "rfnhclk";

  char const *const BOARD_NAME_NIGHTHAWK = "NIGHTHAWK";
}
