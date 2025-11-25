#include <unit_test/LtxHutMacros.h>
#include "BaseSharedObject.hxx"
#include "symtab.hxx"
#include "array_typedefs.hxx"
#include "Chrptr1dArray.hxx"
#include "SiteSegmentMap.hxx"
#include "set"
#include "iosfwd"
#include "PinType.hxx"

#include "IDrivers.h"

#include "UTLDriverManager.h"
#include <iostream>

// need a ".una" unison session
// need to modify first line of the ".una" file to start with "enVision-Unison"
// probably can remove the "./"
const char *utsoList[] = {
                   // Add more lib Tests here, e.g. "FX1TestLib.utso",
		  "viQfviLIB.utso",
                   ""
};

bool CompileAppLib(const char* unafile)
{
std::cout << "UNA_file = " << unafile << std::endl;
  if (unafile == NULL) return false;
  char buff[4096];

  sprintf(buff, "$CUSTOMER_DIR/bin/MethodCompiler -f %s", unafile);

  system(buff);
  return true;
}

bool PreSetup(void) {
    return CompileAppLib("viQfviHUT.una");
}

LOAD_RUN_APPLICATION_WITH_UTSO_WITH_PRE_SETUP("viQfviHUT.una", utsoList, PreSetup)
