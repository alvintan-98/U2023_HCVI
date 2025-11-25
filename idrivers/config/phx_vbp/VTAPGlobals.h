#pragma once
namespace LTXC {
  int const MAX_CHANNELS_PER_BOARD_SDU3CBIT(32);
  int const MAX_CHANNELS_PER_BOARD_VTAPPS    (3);
  int const MAX_CHANNELS_PER_BOARD_VTAPP5V   (1);
  int const MAX_CHANNELS_PER_BOARD_VTAPP15V  (1);
  int const MAX_CHANNELS_PER_BOARD_VTAPN15V  (1);
  int const MAX_CHANNELS_PER_BOARD_VTAPI2CID (1);
  int const MAX_CHANNELS_PER_BOARD_VTAPI2C   (1);
  int const MAX_CHANNELS_PER_BOARD_VTAPSPI   (1);
  int const MAX_CHANNELS_PER_BOARD_VTAPCAL   (1);
  int const MAX_CHANNELS_PER_BOARD_VTAPSYNC  (1); // event bus
}

char const *const RSC_GRP_SDU3CBIT  = "SDU3CBIT"; // CBIT Outputs and Inputs [31:0]
char const *const UTL_PHX_HWTYPE_SDU3CBIT  = RSC_GRP_SDU3CBIT;
