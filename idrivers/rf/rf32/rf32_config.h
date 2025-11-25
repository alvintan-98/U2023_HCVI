//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// rf32_config.h
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// 2011-02-09 jfulco 
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
#ifndef RF32_CONFIG_H
#define RF32_CONFIG_H

#include "rf32_common.h"

namespace UTL
{
  //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  // CONSTANTS
  //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  // BRICKS
  //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  // # of RF32 ports
  const unsigned short RF32_PORTS = 32;

  //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  // BRICKS
  //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  // # of 1st RF32 slot
  const unsigned short RF32_FIRST_SLOT = 228;				//	only applies to X series

  // # of system bricks
  const unsigned short RF32_SYSTEM_BRICKS = 4;

  // # of test bricks
  const unsigned short RF32_TEST_BRICKS = 2;

  // # of bricks
  const unsigned short RF32_BRICKS = RF32_SYSTEM_BRICKS + RF32_TEST_BRICKS;

  //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  // MODULES
  //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  // # of modules
  const unsigned short RF32_MAX_MODULES = 8;

  // # of mux modules
  const unsigned short RF32_MUX_MODULES = 3;

  // # of port modules per brick
  const unsigned short RF32_PORT_MODULES = 4;

	// # of actual modules in RF32
	const unsigned short RF32_MODULES = RF32_MUX_MODULES + RF32_PORT_MODULES;

  //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  // SOURCE GENERATORS
  //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  // # of source generators
  const unsigned short RF32_SOURCE_GENERATORS = 8;

  // # of LO generators
  const unsigned short RF32_LO_GENERATORS = 2;

  // # of generators
  const unsigned short RF32_GENERATORS = RF32_SOURCE_GENERATORS + RF32_LO_GENERATORS;

  //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  // AWG
  //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  // # of awg boards
  const unsigned short RF32_AWG_BOARDS = 8;

  // # of awg channels
  const unsigned short RF32_AWG_CHANNELS = RF32_AWG_BOARDS * 2;

  //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  // DIG
  //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  // # of dig boards
  const unsigned short RF32_DIG_BOARDS = 4;

  // # of dig channels
  const unsigned short RF32_DIG_CHANNELS = RF32_DIG_BOARDS * 2;

  // # of digitizer options
  const unsigned short RF32_DIG_OPTIONS = 6;


  //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  // INLINES
  //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  // brick # (RF_BRICK_1..RF_BRICK_2) based on generator # (RF_GENERATOR_1..RF_GENERATOR_4)
  inline RF_BRICK RF32_BRICK_GEN(const RF_GENERATOR generator) { return (RF_BRICK)(((generator - RF_GENERATOR_1) % 2) + 1); }

  // brick # (RF_BRICK_1..RF_BRICK_2) based on port # (RF_PORT_1..RF_PORT_32)
  inline RF_BRICK RF32_BRICK_PORT(const RF_PORT port) { return (RF_BRICK)(((port - RF_PORT_1) % 2) + 1); }

  // brick # (RF_BRICK_1..RF_BRICK_2) based on other brick # (1-2)
  inline RF_BRICK RF32_OTHER_BRICK(const RF_BRICK brick) { return (brick == RF_BRICK_1 ? RF_BRICK_2 : RF_BRICK_1); }
  
  // port module # (RF_MODULE_1..RF_MODULE_4) based on port # (RF_PORT_1..RF_PORT_32)
  inline RF_MODULE RF32_PORT_MOD_PORT(const RF_PORT port) { return (RF_MODULE)(((port - RF_PORT_1) / 2 % 4) + 1); }
  
  // adjacent port module # (RF_MODULE_1..RF_MODULE_4) based on port # (RF_PORT_1..RF_PORT_32)
  inline RF_MODULE RF32_ADJ_PORT_MOD_PORT(const RF_PORT port) { return (RF_MODULE)(RF32_PORT_MOD_PORT(port) + (RF32_PORT_MOD_PORT(port) % 2 ? 1 : -1)); }
  
  // mux module # (RF_MODULE_1..RF_MODULE_2) based on generator # (RF_GENERATOR_1..RF_GENERATOR_4)
  inline RF_MODULE RF32_MUX_GEN(const RF_GENERATOR generator) { return (RF_MODULE)(((generator - RF_GENERATOR_1) / 2) + 1); }
  
  // mux module # (RF_MODULE_1..RF_MODULE_2) based on other mux # (RF_MODULE_1..RF_MODULE_2)
  inline RF_MODULE RF32_OTHER_MUX(const RF_MODULE module) { return (module == RF_MODULE_1 ? RF_MODULE_2 : RF_MODULE_1); }
  
  // 1st generator # (RF_GENERATOR_1..RF_GENERATOR_4) based on brick # (RF_BRICK_1..RF_BRICK_2) and mux module # (RF_MODULE_1..RF_MODULE_2)
  inline RF_GENERATOR RF32_GEN_MUX(const RF_BRICK brick, const RF_MODULE module) { return (RF_GENERATOR)((brick - RF_BRICK_1) + (module - RF_MODULE_1) * 2 + RF_GENERATOR_1); }
  
  // 2nd generator # (RF_GENERATOR_1..RF_GENERATOR_4) based on brick # (1..2) and mux # (1..2)
  inline RF_GENERATOR RF32_OTHER_GEN_MUX(const RF_BRICK brick, const RF_MODULE module) { return (RF_GENERATOR)(5 - RF32_GEN_MUX(brick, module)); }
  
  // tone (RF_TONE_1..RF_TONE_2) based on other tone # (RF_TONE_1..RF_TONE_2)
  inline RF_TONE RF32_OTHER_TONE(const RF_TONE tone) { return (tone == RF_TONE_1 ? RF_TONE_2 : RF_TONE_1); }

  // mux module port # (RF_PORT_1..RF_PORT_4) based on port # (RF_PORT_1..RF_PORT_32)
  inline RF_PORT RF32_MUX_MOD_PORT_PORT(const RF_PORT port) { return (RF_PORT)(((port - RF_PORT_1) / 2 % 4) + 1); }
  
  // port module port # (RF_PORT_1..RF_PORT_4) based on port # (RF_PORT_1..RF_PORT_32)
  inline RF_PORT RF32_PORT_MOD_PORT_PORT(const RF_PORT port) { return (RF_PORT)(((port - RF_PORT_1) / 8) + 1); }
  
  // first port module's port # (RF_PORT_1..RF_PORT_8) based on brick # (RF_BRICK_1..RF_BRICK_2) and port module # (RF_MODULE_1..RF_MODULE_4)
  inline RF_PORT RF32_FIRST_PORT(const RF_BRICK brick, const RF_MODULE module) { return (RF_PORT)(brick + (module - RF_MODULE_1) * 2); }

  // IF matrix ouput # (RF_MODULE_1..RF_MODULE_4) based on dig index (1..8) and brick # (RF_BRICK_1..RF_BRICK_2)
  inline RF_MODULE RF32_MATRIX_OUT_MOD(const unsigned short dig_index, const RF_BRICK brick) { return (RF_MODULE)((dig_index - 1) / 2 + ((dig_index % 2) == (brick % 2) ? 0 : 2) + RF_MODULE_1); }

  // digitizer index # (0-7) based on instance
  //unsigned short RF32_DIG_INDEX(const int instance);

  // awg index # (0-7) based on resource
  unsigned short RF32_AWG_INDEXR(int resource);

  // digitizer index # (1-8) based on the other channel's index # (1-8) on the same board
  inline unsigned short RF32_DIG_OTHER_INDEX(const int index) { return (index + (index % 2) * 2 - 1); }


  //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  // class RF32_CONFIG
  //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  class RF32_CONFIG
  {
    public:
  
      // constructor
      RF32_CONFIG() {};

      // returns awg resource based on generator # (RF_GENERATOR_1..RF_GENERATOR_4) and the option modulation mode (I/Q)
      static int GetAWGResource(const RF_GENERATOR generator, const RF_MODULATION_MODE modulation );

      // returns digitizer index (1-8, 0 if invalid) based on brick # (RF_BRICK_1..RF_BRICK_2), module # (RF_MODULE_1..RF_MODULE_4) and option # (1-6)
      static unsigned short GetDIGIndex(const RF_BRICK brick, const RF_MODULE module, const unsigned short option);

      // return diplexer based on frequency
      static RF_PORT_DIPLEXER GetRcvDiplexer(const double diplexer_frequency);

      // return filter based on frequency and filter type
      static RF_PORT_FILTER GetRcvFilter(const RF_FILTER_TYPE filter_type, const double filter_frequency);

      // returns the full path total gain based on frequency, gain stage and dsas
      static double GetGain(const double frequency, const RF32_SRC_FACTORS factors);

      // returns the gain based on the given input and frequency
      static double GetGain(const double frequency, const RF_MUX_MODE mode);
  };

}

#endif

