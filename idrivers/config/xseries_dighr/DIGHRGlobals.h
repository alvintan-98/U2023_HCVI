#pragma once
namespace LTXC {
  //TODO is it max 10 dsp slots * 4 cages = 40?
  int const MAX_BOARDS_XSERIES_DIGHR(32); //TODO how was this computed?
  int const MAX_CHANNELS_PER_BOARD_DIGHR(2); // 2 DIGHRs
  int const MAX_RESOURCES_PER_CHANNEL_DIGHR(2); // 2 High/Low sides
  int const MAX_RESOURCES_PER_BOARD_DIGHR(MAX_CHANNELS_PER_BOARD_DIGHR * MAX_RESOURCES_PER_CHANNEL_DIGHR); // 2 DIGHRs * 2 High/Low sides

  char const *const UTL_HWTYPE_DIGHR = "DIGHR"; // original hw type
}
