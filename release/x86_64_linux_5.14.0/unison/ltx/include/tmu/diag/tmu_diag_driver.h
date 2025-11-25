//-----------------------------------------------------------------------------
// tmu_diag_driver.h		TMU DIAGS DRIVER
//-----------------------------------------------------------------------------
//
// dd-MMM-yy
// 12-May-10  B.White  created
//-----------------------------------------------------------------------------

#if !defined(_tmu_diag_driver_h_)
#define _tmu_diag_driver_h_

#include "tmu_driver.h"   // apps driver class def'n



class TMU_DIAG_DRIVER : public TMU_DRIVER
{
	public:


  	// Invoke the base class xtor with driver type = "diag"
   TMU_DIAG_DRIVER( )
      : TMU_DRIVER( UTL_DRIVER_TYPE_GENERIC_DIAG )
      { } ;

  	virtual ~TMU_DIAG_DRIVER( )  { } ;

  	// create and register resource and properties
	void Initialize( UTL_DRIVER_MODE driver_mode );
};

extern TMU_DRIVER* TMUDriver;


#endif
