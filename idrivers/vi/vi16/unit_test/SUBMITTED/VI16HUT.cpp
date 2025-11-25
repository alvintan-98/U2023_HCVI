#include <unit_test/LtxHutMacros.h>

// need a ".una" unison session
// need to modify first line of the ".una" file to start with "enVision-Unison"
// probably can remove the "./"
const char *utsoList[] = {
                   // Add more lib Tests here, e.g. "FX1TestLib.utso",
		  "VI16HUTLib.utso", 
                   ""
};

bool PresetupPattern()
{
    return true;
}


LOAD_RUN_APPLICATION_WITH_UTSO("VI16HUT.una", utsoList)
