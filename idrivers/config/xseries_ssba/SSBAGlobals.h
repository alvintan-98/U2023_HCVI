#ifndef _SSBA_GLOBALS_H
#define _SSBA_GLOBALS_H

namespace LTXC {
	int const MAX_SSBA_BOARDS_X(4); // Total number of SSBA boards allowed in maximum sized XSeries system

	// Per-board numbers:
	// TODO: Get these from the idriver
	unsigned int const NUM_SSBA_RELAYS       = 4;
	unsigned int const NUM_SSBA_SYSTRIG      = 16;
	unsigned int const NUM_SSBA_SYNC         = 4;
	unsigned int const NUM_SSBA_RESOURCES    =  (NUM_SSBA_RELAYS + NUM_SSBA_SYSTRIG + NUM_SSBA_SYNC);

	// Lower case to match IU names in OpTool/Help/AboutThisTester
	char const IU_NAME_SSBA[] = "ssba";

	char const *const UTL_HWTYPE_SSBA = "SSBA"; // original hw type
}
#endif
