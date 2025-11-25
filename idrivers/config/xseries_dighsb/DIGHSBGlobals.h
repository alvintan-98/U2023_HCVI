#pragma once
namespace LTXC {
  //TODO is it max 10 dsp slots * 4 cages = 40?
  int const MAX_BOARDS_XSERIES_DIGHSB(48); // Total of 48 (12 non FX slots * 4 cages) DIGHSB boards allowed in maximum sized XSeries system but Unison considers XSeries as 1 cage
  int const MAX_CHANNELS_PER_BOARD_DIGHSB(2); // Two physical channels per DIGHSB board (ch1 and ch2)
  int const MAX_RESOURCES_PER_CHANNEL_DIGHSB(4); // AP, AN, BP, BN
  int const MAX_RESOURCES_PER_BOARD_DIGHSB(MAX_CHANNELS_PER_BOARD_DIGHSB * MAX_RESOURCES_PER_CHANNEL_DIGHSB);

  char const *const UTL_HWTYPE_DIGHSB = "DIGHSB"; // original hw type
  char const *const UTL_HWTYPE_DIGHSB_BL3 = "DIGHSB_BASELINE_3"; // baseline 3
}
