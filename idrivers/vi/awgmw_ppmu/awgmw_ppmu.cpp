///////////////////////////////////////////////////////
// PPMU driver for MULTIWAVE AWG on Diamond
///////////////////////////////////////////////////////

// .h is intentionally a non self contained (see comment in .h)
// and requires prior necessary inclusions.
#include "UTLDMDHelpers.h" // including UnisonDriver.h
#include "multiwave_ppmu.h"

namespace {
  UTL_DRIVER *driverInstance = NULL;
}

// function name must be get_<unique_driver_directory_name>_driver_instance
extern "C" UTL_DRIVER *get_awgmw_ppmu_driver_instance()
{
  if (!driverInstance) {
    // driver name is the unique driver directory name
    driverInstance = new MWPPMU_DRIVER("awgmw_ppmu", UTL_DMD_HWTYPE_AWGMW, UTL_DMD_HWTYPE_AWGMW);
  }
  return driverInstance;
}
