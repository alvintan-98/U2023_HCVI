//-----------------------------------------------------------------------------
// cmpu.cpp
//-----------------------------------------------------------------------------
// SYNOPSIS:
// CPMU generic diag driver.
// This class is derived from the generic apps driver, and has no additional
// functionality at this time.
// 
// IMPLEMENTATION:
// 
// 2010-05-04 B. White
//-----------------------------------------------------------------------------

#include "cpmu_diag.h"



void CPMU_DIAG_DRIVER::Initialize( UTL_DRIVER_MODE driver_mode )
{
    //  Setups

    // register property names
    CPMU_DRIVER::Initialize( driver_mode );

    // cpmuPropertyManager = CPMUDriver->GetPropertyManager();

};



