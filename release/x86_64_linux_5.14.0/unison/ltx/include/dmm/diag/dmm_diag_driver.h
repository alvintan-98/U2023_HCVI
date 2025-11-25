#pragma once

#include "dmm_driver.h"

//----------------------------------------------------------------------------
// dmm_diag_driver.h
//----------------------------------------------------------------------------
//----------------------------------------------------------------------------

//----------------------------------------------------------------------------
// class DMMDIAG_DRIVER
//----------------------------------------------------------------------------
class DMMDIAG_DRIVER : public DMM_DRIVER
{
  public:
    // constructor
    DMMDIAG_DRIVER () : DMM_DRIVER (UTL_DRIVER_TYPE_GENERIC_DIAG)
    {
    }

    // initialize
    void Initialize(UTL_DRIVER_MODE driver_mode);

  private:
};

