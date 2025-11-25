////////////////////////////////////////////////////////////////////////////
//                                                                        //
//      Confidential and Proprietary.  Copyright 2009 by LTXC,            //
//                     Milpitas, California.                              //
//  Unpublished -- All Rights Reserved Under Copyright Laws Of The        //
//  United States.  All Rights Reserved.                                  //
//                                                                        //
//                                                                        //
//    LTXC reserves all rights, title and interest with respect to        //
//    copying, modification or the distribution of such software          //
//    programs and associated documentation.                              //
//                                                                        //
////////////////////////////////////////////////////////////////////////////
//
// Description:
//              Utility functions shared by TMU cal, vrf and checker.  The
//              cal and verify programs live in
//              /vobs/src/diags/timecal, while the checker lives in
//              /vobs/src/diags/x_series/fx_tmu, and is compiled as a
//              test method.
//
// History:
//            090122  -bjw- Created.
//
////////////////////////////////////////////////////////////////////////////


#if !defined(EVM_TMU_HXX)
#include <EVm_TMU.h>
#endif

#if !defined(IDrivers_H)
#include "IDriver.h"
#endif

#if !defined(_TMUUTIL_HXX_)
#endif


#define EVt_CONNECTED_TO_TESTER tr_sp->hwp_to_hw



bool get_tmu_config(bool tmu_present[4])
{
   MSD_STATUS msd_status;

	if (EVt_CONNECTED_TO_TESTER) {
		msd_status = EVm_InstalledTMUs(tmu_present);
		if (msd_status != MSD_OK) {
			printf("EVm_InstalledTMUs returned %d\n", msd_status);
			return false;
		}
	}
	else {
		// EVm_InstalledTMUs() doesn't work right in simulation, so
		// here we will assume that all TMU's are present.
		tmu_present[0] = tmu_present[1] = tmu_present[2] = tmu_present[3] = true;
	}

   return true;
}

// SPR 124182:  Check to make sure the installed TMU configuration is legal.
// For an EX, the following are legal:
//		crate 0
//		crate 0,2
//		crate 0,1,2,3
// For MX40, the following are legal:
//		crate 0
//		crate 0,1
// For LX, MX20C:  crate 0
bool check_tmu_config(bool tmu_present[4])
{
	SYS_TYPE sysType = StiIDriver::GetSysType();

	switch (sysType) {
	case SYS_EX:
		// EX is a 4-crate system
		if (tmu_present[0] && tmu_present[1] &&
			tmu_present[2] && tmu_present[3] ) {
			return true;
		}
		else if (tmu_present[0] && tmu_present[2]) {
			return true;
		}
		else if (tmu_present[0]) {
			return true;
		}
		break;

	case SYS_MX:
		// No need to check the state of crates 2 and 3, since they do not
		// exist in an MX.
		if (tmu_present[0] && tmu_present[1]) {
			return true;
		}
		else if (tmu_present[0]) {
			return true;
		}
		break;

	case SYS_MX20C:
		// MX20C is a one-crate system.
		if (tmu_present[0]) {
			return true;
		}
		break;

	case SYS_CX:
		// CX cannot have an FXTMU
		return false;
		break;

	default:
		// For all the obscure tester types where the rules aren't
		// well-defined, return 'true' to indicate the TMU configuration is
		// legal.  LX falls in this category, since the drivers don't identify
		// LX as a unique tester type.
		return true;
		break;
	}

	// If one of the above rules does not apply, then return false:  the
	// TMU configuration is illegal.
	return false;
}


