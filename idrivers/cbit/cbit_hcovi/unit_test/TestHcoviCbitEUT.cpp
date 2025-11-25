//-----------------------------------------------------------------------------
// TestProperty.cpp
//-----------------------------------------------------------------------------

// testscape includes - must come before unison includes
#include "IDrivers.h"
        
// unison includes
#include <unit_test/LtxEutMacros.h>
#include <mtplib/mtp_client.hxx>
#include "dev/UTLDriverManager.h"


//-----------------------------------------------------------------------------
// PreSetup
//-----------------------------------------------------------------------------
bool PreSetup(void) {
    
    return true;
}

//-----------------------------------------------------------------------------
// PostSetup
//-----------------------------------------------------------------------------
bool PostSetup(void) {
    return true;
}

LOAD_OBJECT_RUN_UTSO_WITH_PRE_SETUP("cbitHCOVILIB.utso", "TestHcoviCbitEUT.uno", PreSetup);

