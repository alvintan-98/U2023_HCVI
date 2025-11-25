#pragma once
/*************************************************************************\
* (c) Copyright 2019-2019, Cohu Corporation                               *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in writing *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.                All Rights Reserved. *
\*************************************************************************/
namespace LTXC {
	int const MAX_CHANNELS_PER_UDC_PORT(2);
	int const MAX_PORTS_PER_UDC(4);
	int const MAX_CHANNELS_PER_UDC(MAX_CHANNELS_PER_UDC_PORT * MAX_PORTS_PER_UDC);
	int const MAX_RS_MODULES_PER_UDC(4);
	int const MAX_RESOURCES_PER_BOARD_UDC(MAX_CHANNELS_PER_UDC + MAX_RS_MODULES_PER_UDC);

	// Lower case to match IU names in OpTool/Help/AboutThisTester
	char const IU_NAME_UDC[] = "rf_udc";

	char const *const UTL_BOARD_NAME_UDC = "RF_UDC";

	char const *const UTL_HWTYPE_UDC = "UDC";
}
