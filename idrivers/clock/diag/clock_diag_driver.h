#pragma once

#include "clock.h"

class CLOCK_DIAG_DRIVER : public CLOCK_DRIVER
{
  public:

  // constructor creates single object 
  CLOCK_DIAG_DRIVER( )  : CLOCK_DRIVER (UTL_DRIVER_TYPE_GENERIC_DIAG)
  {
  }

  // create and register resource and properties
  virtual void Initialize( UTL_DRIVER_MODE driver_mod, bool hwInstalled = true );

};


