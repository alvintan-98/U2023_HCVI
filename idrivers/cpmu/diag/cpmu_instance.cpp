//-----------------------------------------------------------------------------
// cmpu_instance.cpp
//-----------------------------------------------------------------------------
// SYNOPSIS:
// 
// IMPLEMENTATION:
// 
// 2010-05-04 B.White
//-----------------------------------------------------------------------------

#include "cpmu_diag.h"


//-----------------------------------------------------------------------------
// get_cpmu_driver_instance
//-----------------------------------------------------------------------------

CPMU_DRIVER	*CPMUDiagDriver = NULL;

extern "C" UTL_DRIVER* get_cpmu_driver_instance()
{
 	if ( CPMUDiagDriver == NULL )
	{
		CPMUDiagDriver = new CPMU_DIAG_DRIVER();
	}
	return CPMUDiagDriver;
}


