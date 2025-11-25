//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// tmu_driver.h
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// 2010-01-29 klevis
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
#ifndef TMU_DRIVER_H
#define TMU_DRIVER_H

#include "UTLDriver.h"
#include "target_name.h"

class TMU_DRIVER : public UTL_DRIVER
{
	public:
  	// constructor creates single object 
  	TMU_DRIVER (UTL_DRIVER_TYPE driver_type) : UTL_DRIVER( "tmu", BUILD_ID, driver_type )
	{
	}
  
  	// create and register resource and properties
	void Initialize( UTL_DRIVER_MODE driver_mode );
};

#endif








