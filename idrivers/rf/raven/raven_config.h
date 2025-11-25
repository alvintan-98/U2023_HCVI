//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// raven_config.h
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// 2016-08-10 jfulco
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
#pragma once

#include "rf/diag/UTLRFCommon.h"

namespace RAVEN
{
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// CONSTANTS
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// BRICKS
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// # of RAVEN ports
	const unsigned short RAVEN_PORTS = 16;

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// BRICKS
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// # of 1st RAVEN slot
	const unsigned short RAVEN_X_FIRST_SLOT = 228;
	const unsigned short RAVEN_DMDX_FIRST_SLOT = 20;

	// max # of system bricks
	const unsigned short RAVEN_SYSTEM_BRICKS = 2;

	// total # of bricks
	const unsigned short RAVEN_BRICKS = RAVEN_SYSTEM_BRICKS;

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// MODULES
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// max # of modules in a brick
	const unsigned short RAVEN_MAX_MODULES = 8;

	// # of port modules per brick
	const unsigned short RAVEN_PORT_MODULES = 4;

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// SOURCE GENERATORS
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// max # of source generators
	const unsigned short RAVEN_SOURCE_GENERATORS = 2;

	// # of LO generators
	const unsigned short RAVEN_LO_GENERATORS = 1;

	// # of generators
	const unsigned short RAVEN_GENERATORS = RAVEN_SOURCE_GENERATORS + RAVEN_LO_GENERATORS;

	// 1st generator slot
	//const int RAVEN_1ST_GEN_SLOT = 3;

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// AWG
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// max # of awg boards
	const unsigned short RAVEN_AWG_BOARDS = 2;

	// max # of awg channels
	const unsigned short RAVEN_AWG_CHANNELS = RAVEN_AWG_BOARDS * 2;

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// DIG
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// # of dig channels
	const unsigned short RAVEN_DIG_CHANNELS = 8; // RFS::MAX_DIG_CHANS;

    // # of digitizer options
    const unsigned short RAVEN_DIG_OPTIONS = 16;
    
    const int MAX_DIGHB_BOARDS = 2;

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// INLINES
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// brick # (RF_BRICK_1..RF_BRICK_2) based on generator # (RF_GENERATOR_1..RF_GENERATOR_2)
	inline UTL::RF_BRICK RAVEN_BRICK_GEN(const UTL::RF_GENERATOR generator) {return (UTL::RF_BRICK)((generator - UTL::RF_GENERATOR_1) + UTL::RF_BRICK_1); }

	// brick # (RF_BRICK_1..RF_BRICK_2) based on port # (RF_PORT_1..RF_PORT_16)
	inline UTL::RF_BRICK RAVEN_BRICK_PORT(const UTL::RF_PORT port) {return (UTL::RF_BRICK)(((port - UTL::RF_PORT_1) % 2) + UTL::RF_BRICK_1); }

	// port module # (RF_MODULE_1..RF_MODULE_4) based on port # (RF_PORT_1..RF_PORT_16)
	inline UTL::RF_MODULE RAVEN_PORT_MOD(const UTL::RF_PORT port)  { return (UTL::RF_MODULE)((port - UTL::RF_PORT_1) / 2 % 4 + UTL::RF_MODULE_1); }

	// mux module port # (RF_PORT_1..RF_PORT_4) based on port # (RF_PORT_1..RF_PORT_16)
	inline UTL::RF_PORT RAVEN_MUX_MOD_PORT(const UTL::RF_PORT port) { return (UTL::RF_PORT)((((port - UTL::RF_PORT_1) / 2) % 4) + UTL::RF_PORT_1); }

    // port module port # (RF_PORT_1..RF_PORT_2) based on port # (RF_PORT_1..RF_PORT_16)
    inline UTL::RF_PORT RAVEN_PORT_MOD_PORT(const UTL::RF_PORT port)                      { return (UTL::RF_PORT)(((port - UTL::RF_PORT_1) / 8) + 1); }
    
	// first port module's port # (RF_PORT_1..RF_PORT_8) based on brick # (RF_BRICK_1..RF_BRICK_2) and port module # (RF_MODULE_1..RF_MODULE_4)
	inline UTL::RF_PORT RAVEN_FIRST_PORT(const UTL::RF_BRICK brick, const UTL::RF_MODULE module) {return (UTL::RF_PORT)(brick -UTL::RF_BRICK_1 + (module - UTL::RF_MODULE_1) * 2 + UTL::RF_PORT_1); }

  // dig index based on brick (RF_BRICK_1 or RF_BRICK_2)
  inline int RAVEN_DIG_INDEX(const UTL::RF_BRICK brick) {return (int)(brick - UTL::RF_BRICK_1) + 1;}
  
  // digitizer index # (1-8) based on the other channel's index # (1-8) on the same board/segment
    inline unsigned short RAVEN_DIG_OTHER_INDEX(const int instance) { return (instance + (instance % 2) * 2 - 1); }
    
    // IF matrix ouput # (RF_MODULE_1..RF_MODULE_4) based on dig index (1..8) and brick # (RF_BRICK_1..RF_BRICK_2)
    extern UTL::RF_MODULE RAVEN_MATRIX_OUT_MOD(const unsigned short dig_index, const UTL::RF_BRICK brick);
    
    
   //get port module number (RF_MODULE_1...RF_MODULE_8) from port (accounting for dual brick) (ex. Port 1 or 9 = 1, Port 2 or 10 = 2 ... Port 8 or 16 = 8)
   inline UTL::RF_MODULE RAVEN_IF_PORT_MODULE_NUM (const UTL::RF_PORT port) { return (UTL::RF_MODULE)(port > UTL::RF_PORT_8? port - UTL::RF_PORT_8 : port); }
  
   // adjacent port module # (RF_MODULE_1..RF_MODULE_4) based on port # (RF_PORT_1..RF_PORT_32)
  inline UTL::RF_MODULE RAVEN_ADJ_PORT_MOD(const UTL::RF_PORT port) { return (UTL::RF_MODULE)(RAVEN_PORT_MOD(port) + (RAVEN_PORT_MOD(port) % 2 ? 1 : -1)); }

   inline UTL::RF_MODULE RAVEN_MUX_BRICK(const UTL::RF_BRICK brick) { return (brick == UTL::RF_BRICK_1? UTL::RF_MODULE_1 : UTL::RF_MODULE_2); }
  
    class RAVEN_CONFIG
    {
        public:
            //constructor
            RAVEN_CONFIG() {};
            
            // returns digitizer index (1-8, 0 if invalid) based on brick # (RF_BRICK_1..RF_BRICK_2), module # (RF_MODULE_1..RF_MODULE_4) and option # (1-6)
            static unsigned short GetDIGIndexOneDIG(const UTL::RF_BRICK brick, const UTL::RF_MODULE module, const unsigned short option);
            
            static unsigned short GetDIGIndexTwoDIG(const UTL::RF_BRICK brick, const UTL::RF_MODULE module, const unsigned short option);
    };
  



}
