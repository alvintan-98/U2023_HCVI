#pragma once
/****************************************************************************\
* (c) Copyright 2016-2016, LTX-Credence Corporation                          *
*   This computer program includes Confidential, Proprietary Information and *
*   is a trade secret of LTX-Credence. Unless otherwise agreed to in writing *
*   by LTX-Credence, you have no license to use or exploit this program, and *
*   all use, disclosure, and/or reproduction is prohibited unless authorized *
*   in writing by an officer of LTX-Credence. All Rights Reserved.           *
\****************************************************************************/
namespace LTXC {
  int const MAX_CHANNELS_PER_BOARD_PADPS1(4);
  int const MAX_RESOURCES_PER_BOARD_PADPS1(MAX_CHANNELS_PER_BOARD_PADPS1 << 1);

  char const *const UTL_HWTYPE_PADPS1 = "PADPS1"; // original hw type
  char const *const UTL_XS_BOARD_NAME_PADPS1 = "PADPS1";
}
