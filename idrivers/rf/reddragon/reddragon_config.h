#pragma once
/*************************************************************************\
* (c) Copyright 2019-2020, Cohu Inc.                                      *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu. Unless otherwise agreed to in writing  *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.                                     *
*   All Rights Reserved.                                                  *
\*************************************************************************/
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// reddragon_config.h
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

#include "dev/UTLRFCommon.h"                // UTL::RF_BRICK

namespace REDDRAGON
{
  //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  // CONSTANTS
  //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  // BRICKS
  //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  // # of REDDRAGON ports
  const unsigned short REDDRAGON_PORTS = 32;
  
  const unsigned short REDDRAGON_FIRST_REF_PORT = 25; // reference ports 25-32 are used with the PORTEXP overlay system

  //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  // BRICKS
  //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  // # of 1st REDDRAGON slot
  const unsigned short REDDRAGON_X_FIRST_SLOT = 228;
  const unsigned short REDDRAGON_DMDX_FIRST_SLOT = 20;

  // max # of system bricks
  const unsigned short REDDRAGON_SYSTEM_BRICKS = 2;

  // total # of bricks
  const unsigned short REDDRAGON_BRICKS = REDDRAGON_SYSTEM_BRICKS;

  //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  // MODULES
  //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  // max # of modules in a brick
  const unsigned short REDDRAGON_MAX_MODULES = 8;

  // # of port modules per brick
  const unsigned short REDDRAGON_PORT_MODULES = 4;

  //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  // SOURCE GENERATORS
  //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  // max # of source generators
  const unsigned short REDDRAGON_SOURCE_GENERATORS = 4;

  // # of LO generators
  const unsigned short REDDRAGON_LO_GENERATORS = 1;

  // # of generators
  const unsigned short REDDRAGON_GENERATORS = REDDRAGON_SOURCE_GENERATORS + REDDRAGON_LO_GENERATORS;

  // 1st generator slot
  //const int REDDRAGON_1ST_GEN_SLOT = 3;

  //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  // AWG
  //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  // max # of awg boards
  const unsigned short REDDRAGON_AWG_BOARDS = 2;

  // max # of awg channels
  const unsigned short REDDRAGON_AWG_CHANNELS = REDDRAGON_AWG_BOARDS * 2;

  //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  // DIG
  //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  // # of dig channels
  const unsigned short REDDRAGON_DIG_CHANNELS = 8;

  // # of digitizer options
  const unsigned short REDDRAGON_DIG_OPTIONS = 16;

  // # of supported digitizer types
  const unsigned short REDDRAGON_DIG_TYPES = 2;

  //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  // INLINES
  //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  // brick # (RF_BRICK_1..RF_BRICK_2) based on generator # (RF_GENERATOR_1..RF_GENERATOR_4)
  inline UTL::RF_BRICK REDDRAGON_BRICK_GEN(UTL::RF_GENERATOR generator) {return (UTL::RF_BRICK)(((generator - UTL::RF_GENERATOR_1) % 2) + UTL::RF_BRICK_1); }

  // brick # (RF_BRICK_1..RF_BRICK_2) based on port # (RF_PORT_1..RF_PORT_32)
  inline UTL::RF_BRICK REDDRAGON_BRICK_PORT(UTL::RF_PORT port) {return (UTL::RF_BRICK)(((port - UTL::RF_PORT_1) % 2) + UTL::RF_BRICK_1); }

  // port module # (RF_MODULE_1..RF_MODULE_4) based on port # (RF_PORT_1..RF_PORT_32)
  inline UTL::RF_MODULE REDDRAGON_PORT_MOD(UTL::RF_PORT port)  { return (UTL::RF_MODULE)(((port - UTL::RF_PORT_1) / 2 % 4) + UTL::RF_MODULE_1); }

   // adjacent port module # (RF_MODULE_1..RF_MODULE_4) based on port # (RF_PORT_1..RF_PORT_32)
  inline UTL::RF_MODULE REDDRAGON_ADJ_PORT_MOD(const UTL::RF_PORT port) { return (UTL::RF_MODULE)(REDDRAGON_PORT_MOD(port) + (REDDRAGON_PORT_MOD(port) % 2 ? 1 : -1)); }
  
  // brick # (RF_BRICK_1..RF_BRICK_2) based on other brick # (1-2)
  inline UTL::RF_BRICK REDDRAGON_OTHER_BRICK(UTL::RF_BRICK brick) { return (brick == UTL::RF_BRICK_1 ? UTL::RF_BRICK_2 : UTL::RF_BRICK_1); }

  // mux module # (RF_MODULE_1..RF_MODULE_2) based on other mux # (RF_MODULE_1..RF_MODULE_2) - copied from RF32_CONFIG TODO what about module>2, bug?
  inline UTL::RF_MODULE REDDRAGON_OTHER_MUX(UTL::RF_MODULE module) { return (module == UTL::RF_MODULE_1 ? UTL::RF_MODULE_2 : UTL::RF_MODULE_1); }

  // 1st generator # (RF_GENERATOR_1..RF_GENERATOR_4) based on brick # (RF_BRICK_1..RF_BRICK_2) and mux module # (RF_MODULE_1..RF_MODULE_2)
  inline UTL::RF_GENERATOR REDDRAGON_GEN_MUX(UTL::RF_BRICK brick, UTL::RF_MODULE module) { return (UTL::RF_GENERATOR)((brick - UTL::RF_BRICK_1) + (module - UTL::RF_MODULE_1) * 2 + UTL::RF_GENERATOR_1); }

  // 2nd generator # (RF_GENERATOR_1..RF_GENERATOR_4) of other brick based on brick # (1..2) and mux # (1..2)
  //copied from Dragon, not sure of intended use- returns the generator for the other brick AND other mux
  //Brick 1, Mod 1 = 4 (Brick 2 Mux 2 Gen), Brick 1, Mod 2 = 2 (Brick 2 Mux 1 Gen), Brick 2, Mod 1 = 3 (Brick 1, Mod 2 Gen), Brick 2, Mod 2 = 1 (Brick 1 Mux 1 Gen), 
  inline UTL::RF_GENERATOR REDDRAGON_OTHER_GEN_MUX(UTL::RF_BRICK brick, UTL::RF_MODULE module) { return (UTL::RF_GENERATOR)(5 - REDDRAGON_GEN_MUX(brick, module)); }

  // mux module # (RF_MODULE_1..RF_MODULE_2) based on generator # (RF_GENERATOR_1..RF_GENERATOR_4)
  //(gen 1 = mux 1 of Brick1, gen2 = mux1 of brick2, gen3 = mux2 of brick 1, gen4 = mux2 of brick2)
  inline UTL::RF_MODULE REDDRAGON_MUX_GEN(const UTL::RF_GENERATOR generator) { return (UTL::RF_MODULE)(((generator - UTL::RF_GENERATOR_1) / 2) + 1); }

  // mux module port # (RF_PORT_1..RF_PORT_4) based on port # (RF_PORT_1..RF_PORT_32)
  inline UTL::RF_PORT REDDRAGON_MUX_MOD_PORT(UTL::RF_PORT port) { return (UTL::RF_PORT)((((port - UTL::RF_PORT_1) / 2) % 4) + UTL::RF_PORT_1); }

  // port module port # (RF_PORT_1..RF_PORT_4) based on port # (RF_PORT_1..RF_PORT_32)
  inline UTL::RF_PORT REDDRAGON_PORT_MOD_PORT(UTL::RF_PORT port) { return (UTL::RF_PORT)(((port - UTL::RF_PORT_1) / 8) + 1); }

  // first port module's port # (RF_PORT_1..RF_PORT_8) based on brick # (RF_BRICK_1..RF_BRICK_2) and port module # (RF_MODULE_1..RF_MODULE_4)
  inline UTL::RF_PORT REDDRAGON_FIRST_PORT(UTL::RF_BRICK brick, UTL::RF_MODULE module) {return (UTL::RF_PORT)(brick -UTL::RF_BRICK_1 + (module - UTL::RF_MODULE_1) * 2 + UTL::RF_PORT_1); }

  //get port module number (RF_MODULE_1...RF_MODULE_8) from port (accounting for dual brick) (ex. Port 1 or 9 = 1, Port 2 or 10 = 2 ... Port 8 or 16 = 8)
  inline UTL::RF_MODULE REDDRAGON_IF_PORT_MODULE_NUM(UTL::RF_PORT port) { return (UTL::RF_MODULE)(REDDRAGON_PORT_MOD(port) * 2 + (port % 2? -1 : 0)); }

  // For some reason the module# key for IFF calfactor was done differently than the IF_DSA_DELTA key
  // IF_DSA_DELTA uses the correct macro REDDRAGON_IF_PORT_MODULE_NUM() to get a module value of:
  // module 1 of brick1 = 1, module 1 of brick2 = 2, module 2 of brick1 = 3, module 2 of brick2 = 4,.. , module 4 of brick 2 = 8.
  //
  // IF_FREQ_DELTA_GAIN cal uses this formula instead: (brick - 1) * 4 + module;
  // where the modules of brick 1 are 1-4, and the modules of brick 2 are 5-8
  // to avoid backwards incompatibility with the cal, we will fetch the two module keys differently in the driver
  // get port module number (RF_MODULE_1...RF_MODULE_8) from port (accounting for dual brick) (ex. Port 1 or 9 = 1, Port 3 or 11 = 2 ... Port 2 or 10 = 5 ... Port 8 or 16 = 8)
  inline UTL::RF_MODULE REDDRAGON_PORT_MOD_IFF_DELTA_GAIN(UTL::RF_PORT port) { return (UTL::RF_MODULE)((REDDRAGON_BRICK_PORT(port) - 1) * 4 + REDDRAGON_PORT_MOD(port)); }
}
