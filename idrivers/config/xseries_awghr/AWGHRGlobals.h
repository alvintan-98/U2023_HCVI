#pragma once
namespace LTXC {
  //TODO is it max 10 dsp slots * 4 cages = 40?
  int const MAX_BOARDS_XSERIES_AWGHR(32); //TODO how was this computed?
  int const MAX_CHANNELS_PER_BOARD_AWGHR(2); // 2 AWGHRs
  int const MAX_RESOURCES_PER_CHANNEL_AWGHR(2); // 2 High/Low sides
  int const MAX_RESOURCES_PER_BOARD_AWGHR(MAX_CHANNELS_PER_BOARD_AWGHR * MAX_RESOURCES_PER_CHANNEL_AWGHR); // 2 AWGHRs * 2 High/Low sides

  char const *const UTL_HWTYPE_AWGHR = "AWGHR"; // original hw type
}
