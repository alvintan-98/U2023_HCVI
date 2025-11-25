

///////////////////////////////////////////////////////
//
//		TMU DIAG DRIVER
//
//	replace CBIT below with the name of the driver
//
//	properties below are as samples only and should
//	modified and added to for the driver being created
//
///////////////////////////////////////////////////////



#include "tmu_diag_driver.h"        // diag tmu driver
#include "include/dev/UnisonDriver.h"



void TMU_DIAG_DRIVER::Initialize( UTL_DRIVER_MODE driver_mode )
{
	TMU_DRIVER::Initialize( driver_mode );	 // register property names
}
