// TestRF32HmmEUT.cpp

#include <unit_test/LtxEutMacros.h>
#include "dev/UTLDriverManager.h"


// PreSetup
bool PreSetup(void) {
    return true;
}

bool PostSetup(void) {
    return true;
}

LOAD_OBJECT_RUN_UTSO_WITH_PRE_AND_POST_SETUP("HmmLibEUT2.utso", "HmmEUT2.uno", PreSetup, PostSetup);
