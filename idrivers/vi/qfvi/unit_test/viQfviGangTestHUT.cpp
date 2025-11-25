#include <unit_test/LtxHutMacros.h>
#include <iostream>

// need a ".una" unison session
// need to modify first line of the ".una" file to start with "enVision-Unison"
// probably can remove the "./"
const char *utsoList[] = {
                   // Add more lib Tests here, e.g. "FX1TestLib.utso",
		  "viQfviGangTestLIB.utso",
                   ""
};

bool CompileAppLib(const char* unafile)
{
  if (unafile == NULL) return false;
  char buff[4096];

  sprintf(buff, "$CUSTOMER_DIR/bin/MethodCompiler -f %s", unafile);

  system(buff);
  return true;
}

bool PreSetup(void) {

  if (!CompileAppLib("viQfviGangTestHUT.una")) {
    return false;
  }

  return true;
}

LOAD_RUN_APPLICATION_WITH_UTSO_WITH_PRE_SETUP("viQfviGangTestHUT.una", utsoList, PreSetup)
