////////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//          Confidential and Proprietary.  Copyright 2006 by LTX,                 //
//                         San Jose, California.                                  //
//  Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                         All Rights Reserved.                                   //
//                                                                                //
//    LTX reserves all rights, title and interest with respect to copying,        //
//    modification or the distribution of such software programs and associated   //
//    documentation.                                                              //
//                                                                                //
////////////////////////////////////////////////////////////////////////////////////
//
// Module:  FX1_testScape_obj.cxx
//
// Purpose: Source file that has Testscape objects use in checkers.
//
// History:
//          060613 -mpb- Rev. 1.0  Created
//          060623 -mpb- Rev. 1.1  Add functions for RegCap burst mode test.
//          060803 -mpb- Rev. 1.2  SPR 107986 - Add capability to loadSinglePattern
//                                 to enable loading a local .do file.
//
////////////////////////////////////////////////////////////////////////////////////

#if !defined(TESTSCAPE_OBJ_HXX)
#include <testScape_obj.hxx>
#endif

#if !defined(diagFindFile_hxx)
#endif

#include "Source/IDrivers/IDrivers.h"
#include "Source/IDrivers/FX1/Fx.h"

#include <sys/utsname.h>
#include <sys/stat.h>
#include "Source/IDrivers/InitTester.h"

int TestscapeObjs::
getSlotForPin(EV_Pgid pgid, int site)
{
   LtxFx *fx1  = (LtxFx *)GetIDriverPointer(TH_SLOT_LTXFX);

   return(fx1->GetSlotForPin(pgid, site));
}

// =============================================================================
// =============================================================================
// PECFX Checker Specific Functions
// =============================================================================
// =============================================================================


void TestscapeObjs::
setPinRelay(const EV_Pgid pgid, FX1_RELAY ctype, boolean close, int index )
{
   LtxFx *fx1 = (LtxFx *)GetIDriverPointer(TH_SLOT_LTXFX);

   fx1->SetPinRelay(pgid, ctype, close, index);
}


void TestscapeObjs::
disconnectRelays()
{
   LtxFx *fx1 = (LtxFx *)GetIDriverPointer(TH_SLOT_LTXFX);

   fx1->DisconnectRelays();
}

void TestscapeObjs::
ppmuSet_V_Measure_I(EV_Pgid pinsUT, int irange, double progVval)
{
   LtxFx *fx1 = (LtxFx *)GetIDriverPointer(TH_SLOT_LTXFX);

   fx1->PPMUSetVMeasureI(pinsUT, (FX1_PPMU_I_RANGE)irange, progVval);
}
