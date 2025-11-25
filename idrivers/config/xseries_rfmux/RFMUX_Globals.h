/*
 * @file RFMUX_Globals.h
 * @par  Package: RFMUX
 * @par  Project: RFMUX
 * @par  Copyright (c) 2022, Cohu,  Inc.
 *
 *        Author                    Date                Description of change
 *===========================================================================
 *@author Venkat Kandasamy          12/13/2022           Created skeleton config driver based on HMM.
 *
 */

#pragma once
namespace LTXC
{
	int const MAX_CHANNELS_PER_RFMUX_PORT(4);
	int const MAX_PORTS_PER_RFMUX(8);
	int const MAX_CHANNELS_PER_RFMUX(MAX_CHANNELS_PER_RFMUX_PORT * MAX_PORTS_PER_RFMUX);
	int const MAX_MODULE_SLOTS_RFMUX_MSB(8);

    int const SOURCE_RF_CHANNELS_PER_BRICK = 16;
    int const MAX_CHANNELS_SOURCE_RF = 32;

	// Lower case to match IU names in OpTool/Help/AboutThisTester
	char const IU_NAME_RFMUX[] = "portexp";

	char const *const UTL_BOARD_NAME_RFMUX = "PORTEXP";
	char const *const UTL_HWTYPE_RFMUX = "PORTEXP"; // original hw type

	char const *const UTL_BOARD_PARTNUM_RFMUX = "974-2026";
}