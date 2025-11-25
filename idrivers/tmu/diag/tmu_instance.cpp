//-----------------------------------------------------------------------------
// tmu.cpp		TMU APPS DRIVER
//-----------------------------------------------------------------------------
// SYNOPSIS:
// Return an instance (pointer) of the tmu driver object.  This is intended
// for use by the UTL driver manager.
//
// dd-MMM-yy  
// 12-May-10  B.White    created.
//-----------------------------------------------------------------------------


#include "UnisonDriver.h"
#include "tmu_diag_driver.h"



//
//		keep instance name below lower case
//

//-------------------------------------------------------------------------------------------------
// get_tmu_driver_instance
//-------------------------------------------------------------------------------------------------

TMU_DRIVER	*TMUDiagDriver = NULL;
// SPR 129740:  this object is now declared elsewhere, so the definition
// changes to an extern declaration.
extern UTL_PROPERTY_MANAGER* tmuPropertyManager ;

extern "C" UTL_DRIVER* get_tmu_driver_instance()
{
 	if ( TMUDiagDriver == NULL )
	{
		TMUDiagDriver = new TMU_DIAG_DRIVER();
		tmuPropertyManager = TMUDiagDriver->GetPropertyManager();
	}
	return TMUDiagDriver;
}


