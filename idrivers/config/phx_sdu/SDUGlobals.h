#pragma once
#ifndef _SDU_GLOBALS_H
#define _SDU_GLOBALS_H
namespace LTXC {
  int const MAX_CHANNELS_PER_BOARD_SDUCBIT(128);
  int const MAX_CHANNELS_PER_BOARD_SDUPS    (7);
  int const MAX_CHANNELS_PER_BOARD_SDUP5V   (1);
  int const MAX_CHANNELS_PER_BOARD_SDUN5V   (1);
  int const MAX_CHANNELS_PER_BOARD_SDUR5V   (1);
  int const MAX_CHANNELS_PER_BOARD_SDUP12V  (1);
  int const MAX_CHANNELS_PER_BOARD_SDUP15V  (1);
  int const MAX_CHANNELS_PER_BOARD_SDUN15V  (1);
  int const MAX_CHANNELS_PER_BOARD_SDUP48V  (1);
  int const MAX_CHANNELS_PER_BOARD_SDUI2CID (1);
  int const MAX_CHANNELS_PER_BOARD_SDUIO    (1);
  int const MAX_CHANNELS_PER_BOARD_SDUI2C   (1);
  int const MAX_CHANNELS_PER_BOARD_SDUSPI   (1);
  int const MAX_CHANNELS_PER_BOARD_SDUCAL   (1);
  int const MAX_CHANNELS_PER_BOARD_SDUABUS  (4);
  int const MAX_CHANNELS_PER_BOARD_SDUSYNC  (2); // ebus
  int const MAX_CHANNELS_PER_BOARD_SDUSTP   (2);
  int const MAX_CHANNELS_PER_BOARD_SDUTMU   (3);

  // globals needed for SDU resource groups
  char const *const RSC_GRP_SDUCBIT  = "SDUCBIT"; // CBIT Outputs and Inputs [127:0]
  char const *const RSC_GRP_SDUPS    = "SDUPS";   // Power Supplies [6:0]
  char const *const RSC_GRP_SDUP5V   = "SDUP5V";  // Power Supply 5V
  char const *const RSC_GRP_SDUN5V   = "SDUN5V";  // Power Supply -5V
  char const *const RSC_GRP_SDUR5V   = "SDUR5V";  // Power Supply 5VR
  char const *const RSC_GRP_SDUP12V  = "SDUP12V"; // Power Supply 12V
  char const *const RSC_GRP_SDUP15V  = "SDUP15V"; // Power Supply 15V
  char const *const RSC_GRP_SDUN15V  = "SDUN15V"; // Power Supply -15V
  char const *const RSC_GRP_SDUP48V  = "SDUP48V"; // Power Supply 48V
  char const *const RSC_GRP_SDUI2CID = "SDUI2CID";// EEPROM ID I2C
  char const *const RSC_GRP_SDUIO    = "SDUIO";   // User LoadBoard I/O Bus
  char const *const RSC_GRP_SDUI2C   = "SDUI2C";  // User LoadBoard I2C
  char const *const RSC_GRP_SDUSPI   = "SDUSPI";  // User LoadBoard SPI
  char const *const RSC_GRP_SDUCAL   = "SDUCAL";  // Calibration Bus
  char const *const RSC_GRP_SDUABUS  = "SDUABUS"; // Analog Bus [3:0]
  char const *const RSC_GRP_SDUSYNC  = "SDUSYNC"; // Event Bus [1:0]
  char const *const RSC_GRP_SDUSTP   = "SDUSTP";  // Scope Test Point [1:0]
  char const *const RSC_GRP_SDUTMU   = "SDUTMU";  // TMU [2:0]

  // globals needed for the SDU wrapper for UTL/UOP
  char const *const UTL_PHX_HWTYPE_SDUCBIT  = RSC_GRP_SDUCBIT;
  char const *const UTL_PHX_HWTYPE_SDUP5V   = RSC_GRP_SDUP5V;
  char const *const UTL_PHX_HWTYPE_SDUN5V   = RSC_GRP_SDUN5V;
  char const *const UTL_PHX_HWTYPE_SDUR5V   = RSC_GRP_SDUR5V;
  char const *const UTL_PHX_HWTYPE_SDUP12V  = RSC_GRP_SDUP12V;
  char const *const UTL_PHX_HWTYPE_SDUP15V  = RSC_GRP_SDUP15V;
  char const *const UTL_PHX_HWTYPE_SDUN15V  = RSC_GRP_SDUN15V;
  char const *const UTL_PHX_HWTYPE_SDUP48V  = RSC_GRP_SDUP48V;
  char const *const UTL_PHX_HWTYPE_SDUIO    = RSC_GRP_SDUIO;
  char const *const UTL_PHX_HWTYPE_SDUI2C   = RSC_GRP_SDUI2C;
  char const *const UTL_PHX_HWTYPE_SDUSPI   = RSC_GRP_SDUSPI;
  char const *const UTL_PHX_HWTYPE_SDUCAL   = RSC_GRP_SDUCAL;
  char const *const UTL_PHX_HWTYPE_SDUABUS  = RSC_GRP_SDUABUS;
  char const *const UTL_PHX_HWTYPE_SDUSYNC  = RSC_GRP_SDUSYNC;

  char const *const UTL_PHX_HWTYPE_SYSTRIGIN = "SYSTRIGIN";
  char const *const UTL_PHX_HWTYPE_SYSTRIGOUT = "SYSTRIGOUT";
  char const *const UTL_PHX_HWTYPE_SYSPXISYNC = "PXISYNC";
}
#endif // _SDU_GLOBALS_H
