#pragma	once
namespace LTXC {
  int const MAX_CHANNELS_PER_BOARD_HVVI(8);
  int const MAX_RESOURCES_PER_BOARD_HVVI(MAX_CHANNELS_PER_BOARD_HVVI);

  // Lower case to match IU names in OpTool/Help/AboutThisTester
  char const IU_NAME_HVVI[] = "hvvi";

  char const *const UTL_HWTYPE_HVVI = "HVVI"; // original hw type
}
