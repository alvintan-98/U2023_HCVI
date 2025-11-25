//#ifndef RUNTIMEDATA_HXX
//#include "RunTimeData.hxx"
//#endif

//#include "Unison.h"
#include "unit_test/LtxHutMacros.h"
//#include "UTL_ModelInterface.h" // for UTL_ProcessEvent

#define UNO_FILE "MPWFCapTestHUT.una"

bool PreSetup(void)
{
  return CompilePatterns(UNO_FILE, "MP1");
}

bool PostSetup(void)
{
  return true;
}

LOAD_RUN_APPLICATION_WITH_UTSO_WITH_PRE_SETUP(UNO_FILE, "MPWFCapTestLIB.utso", PreSetup);
