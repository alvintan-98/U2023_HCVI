#pragma once
namespace LTXC {
  int const MAX_BOARDS_X(1); // Only 1 SSB3 board allowed in maximum sized XSeries system

  // Lower case to match IU names in OpTool/Help/AboutThisTester
  char const IU_NAME_SSB3[] = "ssb3";
  char const IU_NAME_SSB3BL3[] = "ssb3l3";

  char const *const UTL_HWTYPE_SSB3 = "SSB3"; // original hw type
  char const *const UTL_HWTYPE_SSB3_BL3 = "SSB3_BASELINE_3"; // baseline 3

  // TODO: Get these from the idriver
  unsigned int const NUM_SSB3_RELAYS       = 4;
  unsigned int const NUM_SSB3_SYSTRIG      = 16;
  unsigned int const NUM_SSB3_SYNC         = 4;
  unsigned int const NUM_SSB3_RESOURCES    =  (NUM_SSB3_RELAYS + NUM_SSB3_SYSTRIG + NUM_SSB3_SYNC);
}
