//-----------------------------------------------------------------------------
// cmpu_diag.h
//-----------------------------------------------------------------------------

#if !defined(_cpmu_diag_h_)
#define _cpmu_diag_h_

#include "cpmu.h"


extern const	char *CPMU_VERSION;

class CPMU_DIAG_DRIVER : public CPMU_DRIVER
{
    public:
      // constructor creates single object 
      CPMU_DIAG_DRIVER() : CPMU_DRIVER(
            UTL_DRIVER_TYPE_GENERIC_DIAG )
      { };
      virtual ~CPMU_DIAG_DRIVER() {} ;
      // create and register resource and properties
	  void Initialize( UTL_DRIVER_MODE driver_mode );
};

extern CPMU_DRIVER	*CPMUDriver;


#endif
