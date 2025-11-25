
/* *****************************************************************************

    File:     FX1_system_reset.cxx

    Created:  Rajshri Kumar

    Purpose:  Implementation of the system_reset() RTLS and call_back routine. 

    Example:

    Performance:

    Bugs:

    Limitations and Side Effects:

       ***************************************************************************** */
#include <stdio.h> 
#include <math.h>

#if !defined(TR_TYPEDEFS)
#endif

#if !defined(TESTPROG_HXX)
#endif

#if !defined(RTLS_STUBS_H)
#endif

#if !defined(RTUS_STUBS_H)
#endif

#if !defined(RTTS_STUBS_H)
#endif

#if !defined(STANDARD_CAL_H)
#include <standard_cal.h>
#endif

#if !defined(TESTHEADSETUP_HXX)
#include "stdlib.h"
#include "stdio.h"
#include "string.h"
#include "tm_globals.hxx"
#include "include/etic/EVe_TestPins.hxx"
#include "include/etic/EVe_VoltagePs.hxx"
#include "include/etic/EVe_WriteFloat.hxx"
#include "include/gpib.hxx"
#include "include/etic/EVe_VXControl.hxx"
#include "include/hp34401a.hxx"
#include "include/etic/EVe_WriteInt.hxx"
#include "include/etic/EVe_VoltageAdc.hxx"
#include "include/etic/EVe_VoltageCalibrator.hxx"
#include "include/etic/EVe_VoltagePmu.hxx"
#include "include/hp3458a.hxx"
#include "include/etic/BaseEtic.hxx"
#include "include/etic/EVe_TestPinType.hxx"
#include "stdarg.h"
#endif

#include <include/hssbox.h>
#include <errno.h>
#include <sys/types.h>
#include <semaphore.h>
#include <sys/ipc.h>
#include <unistd.h>
#include <sys/shm.h>
#include <string.h>
#include <sys/time.h>
#include <pthread.h>
#include <signal.h>

extern void ev_ReadyCalLoad();  // load calibration files tp TPA server

/* ***************************************************************************** */
/* Fusion RTLS */
/* ***************************************************************************** */

//#include <tms/DPRO_Interface.hxx>

tr_error_codes_t evC_BASE_PER (reg_names, int32, double value, ev_value_type type);

void system_reset(ev_RTLS_sys_resources resource, const char *source_file, unsigned32 line_num, boolean param_check)
{
   if (source_file == NULL) ;  //Shut up compiler until param check is put back in
   if (line_num == 0) ;        //Ditto
   if (param_check) ;          //Ditto

   TR_DEBUG1(STD_CAL, BIT_0, FALSE, "Enter -- system_reset RTLS -- resource = %s", EV_NS(evR_get_resource(resource)));

   if ((resource & INIT_HW) | (resource & LOAD_SPAN))
   {	

	   /// Clear hss box buffers
       if(hssinterface::get().hwIsAvailable() &&
          ! hssinterface::get().configDmaBuffer()) {
		  tr_error_handler( ERR_FATAL, SYSTEM_RESET, ERR_TR,
                                          "ERROR_1_STR", 0, __FILE__, __LINE__,
                                          "Error! HSS ring buffer configuration failure."
                                          "Please, reboot your workstation.");
	   }
		
      if (resource & INIT_HW)
      {
	 if (ev_ts->TesterHWConfig.GetCTMUStatus()) {
	    eVt_wtdts* EV_TMU_pointer = eVt_wtdts::allocateTmu();
	    if (EV_TMU_pointer != NULL) {
		EV_TMU_pointer->initialize();
	    }
	 }
      }
   }  //If INIT_HW or LOAD_SPAN
   else if (resource & DCV_SS)
   {
//      tr_system_reset(DCV_SS | TESTHEAD_SS | TIMING_SS);
//       ev_ReadyCalLoad();   // Load cal factors from files into the TPA
   }  //  Reset for the DCV programs

   if (resource != LOAD_SPAN)
   {
//      tr_system_reset(int32(resource & (~(INIT_HW | DCV_SS))));  //Reset everything else.
//      ev_DPROIntf &DPRO = ev_GetDPROInfo ();
//      DPRO.EndOfTest ();
   }

//   TR_DEBUG0(STD_CAL, BIT_0, FALSE, "Exit -- system_reset RTLS");
//   int err;
//   tr_read_int(0, _FCTEST2, 0, &err); 
//   write_int(BASE_PER, TCH(0), 0);
//   tr_read_int(0, _FCTEST2, 0, &err);     

//   EVe_BaseEtic::ClearLastTest();
//   EVe_BaseEtic::ClearLastDlogTest();
//   int num_collision = HWBusSemaphore::GetCounter();
//   if (num_collision > 0) {
//        if (TR_DEBUG(SYSTEM_RESET, BIT_16, 0))
//            fprintf(stdout, "Number of times evtc had to wait for bus semaphore : %d\n", num_collision);
//        HWBusSemaphore::Reset();
//   }
   if (resource == RESET_NORM) {
       // Clear the PWT context only when system_reset is called with RESET_NORM.
       // This is done to reduce the risk of change, since system_reset is getting called from number of places.
       EV_CURTP->ResetPWTExecContext();
   } // if (resource == RESET_NORM)
   EV_CURTP->SetBreakId(0);
   
   return;
}  // system_reset()

/* ***************************************************************************** */















