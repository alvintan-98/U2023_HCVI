//////////////////////////////////////////////////////////////////////////
// File:  dmd_system_diag.cpp
//        System physical driver for Unison with Diamond hardware.
//
//////////////////////////////////////////////////////////////////////////

#include <ostream>

// xseries_dcv_task.h must come before dmd_dcv_task.h, due to ambiguous
// declarations.
#include "support_lib/dcv_support/xseries_dcv_task.h"
#include "support_lib/dcv_support/dmd_dcv_task.h"
#include "include/dev/UTLSystem.h"
#include "utl_support/UTLDMDHelpers.h" // including UnisonDriver.h
#include "dmd_system.h"


#undef  DEBUG_PRINT
//#define DEBUG_PRINT 1

// DMD System physical driver properties for diags / DCV.


// ***************************************************************************** 

void SYSTEM_DMD_DRIVER::InitializeDiags()
{

   // Here are the diag driver properties.  By convention, the trailing "DMD"
   // in the name indicates the property belongs to the DMD physical driver.
   // The "DMD" in the middle is carried over from the generic driver property
   // ID, and is just a coincidence.

   // Make sure you only register diag properties in the physical driver when
   // the diag generic driver is loaded (registration will fail if the apps
   // driver is loaded instead). 
   if ( UTL_DRIVER_MANAGER::GetDriverManager()->GetDriverType ( GetGenericName ( ) ) == UTL_DRIVER_TYPE_GENERIC_DIAG ) {
      RegisterProperty(new SYSTEM_PR_DCV_DMD_TASK_DMD());
      RegisterProperty(new SYSTEM_PR_DCV_XS_MS_TASK_XS());
   }
}
