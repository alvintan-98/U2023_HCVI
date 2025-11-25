//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DIGHBGlobals.h
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// 2013-02-12
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
#pragma once

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// CONSTANTS
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
namespace LTXC
{
	namespace PHX_DIGHB
	{
		// board definitions
		const unsigned short RESOURCES_PER_CHANNEL	    = 4;   // 4 resources per channel - A,B,C,D
		const unsigned short CHANNELS_PER_SEGMENT			= 2; 																					// 2 channels per segment
		const unsigned short SEGMENTS_PER_BOARD				= 2;																					// 2 segments per board
		const unsigned short CHANNELS_PER_BOARD				= SEGMENTS_PER_BOARD * CHANNELS_PER_SEGMENT; 	// 4 channels per board
		const unsigned short RESOURCES_PER_BOARD			= CHANNELS_PER_BOARD * RESOURCES_PER_CHANNEL;	// 16 resources per board

        // start and end byte address for eeprom switch count in DIGHB instrument
        const unsigned DIGHB_EEPROM_SWITCH_COUNT_START = 512;
        const unsigned DIGHB_EEPROM_SWITCH_COUNT_END = 848;
    
        const unsigned DIGHB_NUM_RELAYS = 84;

		// IU
		static const char* IU_NAME_DIGHB = "dighb";

		 // hardware type
		static const char* UTL_HWTYPE_DIGHB = "DIGHB";

		// driver name
		static const char* DRIVER_NAME_DIGHB = "dighb";

	}
}

