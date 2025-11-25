
// Phx_tests.cpp
// Created  2010-07-02,  B. White

// This file contains Phoenix-specific DCV tests that reside in the system
// physical driver.  The reason for doing this is to handle situations where a
// lot of I/O is taking place, such as a deep vector memory test, and the
// overhead of calling the Unison drivers for every I/O transaction would be
// too high.
//
// Reasons not to do this include "driver bloat," and losing access to all of
// the Unison debug features associated with a native Unison diagnostic.
// Datalogging from inside a driver function may also have issues.

#if !defined(_PHX_TESTS_H_)
#include "phx_tests.h"
#endif


int dcv_SimpleTest::runTest()
{
   return 1;    // UDS::PASS
}
