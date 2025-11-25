
#pragma once
namespace LTXC {
  int const MAX_BOARDS_X( 64 ); 					// Total of  64  DVM_CHCD boards allowed in maximum sized XSeries system
  int const MAX_CHANNELS_PER_BOARD_DVM_CHCD( 2 ); 	// Four physical channels per DVM_CHCD board
  int const MAX_RESOURCES_PER_CHANNEL_DVM_CHCD( 1 );
  int const MAX_RESOURCES_PER_BOARD_DVM_CHCD(MAX_CHANNELS_PER_BOARD_DVM_CHCD * MAX_RESOURCES_PER_CHANNEL_DVM_CHCD);

  // Lower case to match IU names in OpTool/Help/AboutThisTester
  char const IU_NAME_DVM_CHCD[] = "dvm_chcd";

  char const *const UTL_HWTYPE_DVM_CHCD = "DVM_CHCD"; // original hw type
}


