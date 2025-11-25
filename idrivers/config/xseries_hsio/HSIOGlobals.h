#pragma once
namespace LTXC {
  int const MAX_BOARDS_XSERIES_HSIO(8); // Total of 8 HSIO boards allowed in maximum sized XSeries system
  int const MAX_CHANNELS_PER_BOARD_HSIO(8); // Eight lanes  per HSIO board
  int const MAX_RESOURCES_PER_CHANNEL_HSIO(4); // TXP, TXN, RXP, RXN
  int const MAX_RESOURCES_PER_BOARD_HSIO(MAX_CHANNELS_PER_BOARD_HSIO * MAX_RESOURCES_PER_CHANNEL_HSIO);

  char const *const UTL_HWTYPE_HSIO = "HSIO"; // original hw type
  char const *const UTL_HWTYPE_HSIO_TX = "HSIO_TX"; // TX hw type
  char const *const UTL_HWTYPE_HSIO_RX = "HSIO_RX"; // RX hw type
}
