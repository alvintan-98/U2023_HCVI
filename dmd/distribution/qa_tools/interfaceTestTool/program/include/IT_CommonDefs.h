#ifndef _H_IT_COMMON_DEFS
#define _H_IT_COMMON_DEFS

enum IT_TEST_RESULTS
{
	IT_PASS = 0,
	IT_FAIL,
	IT_SEG_FAULT,		// caught outside API test
	IT_UNKNOWN,		// for internal problems
	IT_ACCESS_VIOLATION,	// accessor problems
	IT_NOT_RUN
};

#endif
