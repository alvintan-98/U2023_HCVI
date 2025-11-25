#pragma once
namespace LTXC {
  //TODO is it max 10 dsp slots * 4 cages = 40?
  int const MAX_BOARDS_XSERIES_AWGHSB(48); // Total of 48 (12 non FX slots * 4 cages) AWGHSB boards allowed in maximum sized XSeries system but Unison considers XSeries as 1 cage
  int const MAX_CHANNELS_PER_BOARD_AWGHSB(2); // Two physical channels per AWGHSB board (ch1 and ch2)
  int const MAX_RESOURCES_PER_CHANNEL_AWGHSB(4); // AP, AN, BP, BN
  int const MAX_RESOURCES_PER_BOARD_AWGHSB(MAX_CHANNELS_PER_BOARD_AWGHSB * MAX_RESOURCES_PER_CHANNEL_AWGHSB);

  char const *const UTL_HWTYPE_AWGHSB = "AWGHSB"; // original hw type
  char const *const UTL_HWTYPE_AWGHSB_BL2 = "AWGHSB_BASELINE_2"; // baseline 2
  char const *const UTL_HWTYPE_AWGHSB_BL3 = "AWGHSB_BASELINE_3"; // baseline 3
  char const *const UTL_HWTYPE_SWGHSB = "SWGHSB"; // sequence cabability + baseline 3
}
