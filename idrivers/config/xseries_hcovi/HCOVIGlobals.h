#ifndef _HCOVI_GLOBALS_H
#define _HCOVI_GLOBALS_H
namespace LTXC {
  int const MAX_CHANNELS_PER_BOARD_HCOVI(8);
  int const NUM_HCOVI_FORCE( MAX_CHANNELS_PER_BOARD_HCOVI );
  int const NUM_HCOVI_SENSE( MAX_CHANNELS_PER_BOARD_HCOVI );
  int const NUM_HCOVI_GROUND_SENSE( 1 );
  int const NUM_HCOVI_CBITS( 8 );
  //int const MAX_RESOURCES_PER_BOARD_HCOVI(NUM_HCOVI_FORCE + NUM_HCOVI_SENSE + NUM_HCOVI_GROUND_SENSE + NUM_HCOVI_CBITS);
  int const MAX_RESOURCES_PER_BOARD_HCOVI(MAX_CHANNELS_PER_BOARD_HCOVI);

  // Lower case to match IU names in OpTool/Help/AboutThisTester
  char const IU_NAME_HCOVI[] = "hcovi";

  char const *const UTL_HWTYPE_HCOVI = "HCOVI"; // original hw type
}
#endif
