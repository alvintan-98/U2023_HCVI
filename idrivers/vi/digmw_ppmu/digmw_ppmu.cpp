///////////////////////////////////////////////////////
// PPMU driver for MULTIWAVE DIG on Diamond
///////////////////////////////////////////////////////

// .h is intentionally a non self contained (see comment in .h)
// and requires prior necessary inclusions.
#include "UTLDMDHelpers.h" // including UnisonDriver.h
#include "multiwave_ppmu.h"

namespace {
  UTL_DRIVER *driverInstance = NULL;
}

// function name must be get_<unique_driver_directory_name>_driver_instance
extern "C" UTL_DRIVER *get_digmw_ppmu_driver_instance()
{
  if (!driverInstance) {
    // driver name is the unique driver directory name
    driverInstance = new MWPPMU_DRIVER("digmw_ppmu", UTL_DMD_HWTYPE_DIGMW, UTL_DMD_HWTYPE_DIGMW);
  }
  return driverInstance;
}
