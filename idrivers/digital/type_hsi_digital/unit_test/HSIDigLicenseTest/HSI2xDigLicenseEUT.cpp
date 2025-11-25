#include "unit_test/LtxEutMacros.h"

bool isEUT;

//-----------------------------------------------------------------------------
// PreSetup
//-----------------------------------------------------------------------------
bool PreSetup (void)
{
    return CompilePatterns("HSI2xDigLicenseEUT.uno", "");
}

bool PostSetup (void)
{
  isEUT = true;
  return true;
}

LOAD_OBJECT_RUN_UTSO_WITH_PRE_AND_POST_SETUP ("HSI2xDigLicenseEUTLIB.utso", "HSI2xDigLicenseEUT.uno", PreSetup, PostSetup);
