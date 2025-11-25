#pragma once
/*************************************************************************\
* (c) Copyright 2011-2013, LTX-Credence Corporation
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in
*   writing by LTX-Credence, you have no license to use or exploit this
*   program, and all use, disclosure, and/or reproduction is prohibited
*   unless authorized in writing by an officer of LTX-Credence.
*   All Rights Reserved.
\*************************************************************************/

namespace LTXC {
	namespace PHX_GX1 {
		int const MAX_CHANNELS_PER_SECTION(64);
		// 3 segments of 64 channels each.
		int const NUM_SECTIONS(3);
		int const MAX_CHANNELS_PER_BOARD(MAX_CHANNELS_PER_SECTION * NUM_SECTIONS);
		int const MAX_RESOURCES_PER_BOARD(MAX_CHANNELS_PER_BOARD);
	}
	namespace PHX_GX1_SPEARLET {
		// Currently configured as 2 segments of 64 channels each.
		int const MAX_CHANNELS_PER_SECTION(64);
		int const NUM_SECTIONS(2);
		int const MAX_CHANNELS_PER_BOARD(PHX_GX1::MAX_CHANNELS_PER_SECTION * NUM_SECTIONS);
		int const MAX_RESOURCES_PER_BOARD(MAX_CHANNELS_PER_BOARD);
	}

	// globals needed for resource groups
	char const *const UTL_PHX_HWTYPE_GX1 = "GX1";
	char const *const UTL_PHX_HWTYPE_GX1_256 = "GX1_256";
	char const *const UTL_PHX_HWTYPE_GX1_SPEARLET = "GX1_SPEARLET";
	char const *const UTL_PHX_BOARD_NAME_GX1 = "PHX_GX1";
	char const *const UTL_PHX_BOARD_NAME_GX1_256 = "PHX_GX1_256";
	char const *const UTL_PHX_BOARD_NAME_GX1_SPEARLET = "PHX_GX1_SPEARLET";
	char const *const UTL_PHX_DIGITAL_TYPE_GX1 = "GX";
}
