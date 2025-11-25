#if !defined(_cbit_diag_driver_h_)
#define _cbit_diag_driver_h_

#include "cbit.h"

class CBIT_DIAG_DRIVER : public CBIT_DRIVER
{
  public:

  // constructor creates single object 
  CBIT_DIAG_DRIVER( )  : CBIT_DRIVER (UTL_DRIVER_TYPE_GENERIC_DIAG)
  {
  }

  // create and register resource and properties
  virtual void Initialize( UTL_DRIVER_MODE driver_mod );

};

#endif
