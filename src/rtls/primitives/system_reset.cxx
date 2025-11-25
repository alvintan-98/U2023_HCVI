
/* *****************************************************************************
    Copyright (C) LTX 1989.  All rights reserved.      

    File: system_reset.cxx

    Created:  Mark Deome, 3-23-90.

    Purpose: Implementation of the system_reset() RTLS and call_back routine. 

    Example:

    Performance:

    Bugs:

    Limitations and Side Effects:

    Coding and Maintenance Information:

    History:
	5-1-90  .MED.	Added rtls_id class interface to for id, trace, semaphore, and datalog calling.
       3-17-93   vas    Revised for Delta Series
	9-3-93   vas    Removed unecessary check EVr_NOT_RTLS_TEST()
       9-14-94   SHN    Added call to Load_Linearity_DACs for the D100 since the PROMs are still suspect. commented out the load from proms that occurs in tr_system_reset.
                        The functions get_word_until_term, load_linearity_dacs, issp, get_line will be removed when the PROMS are working for the D100.
                        Removed the writes to the PROMs and the 5mS delay for D50. Modified the TimingCalibration.cxx to not check that the PROM data matches the file.
        4/04/94   SHN   changed load of proms from 256 to 512 for D50
       12/06/95   SNN   fixed load of D100 linearity data from only loading first DAC on each board to all DACs on each board.
       12/07/95   SHN   replaced explicit reference to usr/local/envision to EVk_cal_path
        3/26/96  -mpb-  Update system_reset to use new system information cal file.
        4/24/96 -mpb-   Added Delta ET code.  Re-wrote the code to load VDLY DACs.
        7/22/97  vas    Revised for Delta NT (SPR LTXtr12059)
        9/29/99  vas    Provide for diagnostic two headed execution (SPR LTXun06519)
       10/08/99  vas    Revised diagnostic two headed execution cal file load (SPR LTXun06519)
       12/10/99  vas    Revised to call ev_ReadyCalLoad() for cal file load (SPR LTXun06519)
       16/03/00 -mpb-   LTXun09633 - Removed D50 code.
       12/04/01  Hadi   Updated for VX4 support

       ***************************************************************************** */
#include <stdio.h> 
#include <math.h>

#if !defined(TR_TYPEDEFS)
#include <tr_typedefs.h>
#endif

#if !defined(TESTPROG_HXX)
#include <TestProg.hxx>
#endif

#if !defined(RTLS_STUBS_H)
#include <rtls_stubs.h>
#endif

#if !defined(RTUS_STUBS_H)
#include <rtus_stubs.h>  //For evR_get_resource
#endif

#if !defined(RTTS_STUBS_H)
#include <rtts_stubs.h>
#endif

#if !defined(STANDARD_CAL_H)
#include <standard_cal.h>
#endif

#if !defined(TESTHEADSETUP_HXX)
#include <TestHeadSetup.hxx>
#endif

#include <mtplib/HWBusSemaphore.h>

#include <include/hssbox.h>

extern void ev_ReadyCalLoad();  // load calibration files tp TPA server

/* ***************************************************************************** */
/* Fusion RTLS */
/* ***************************************************************************** */

#include <tms/DPRO_Interface.hxx>

tr_error_codes_t evC_BASE_PER (reg_names, int32, double value, ev_value_type type);

void system_reset(ev_RTLS_sys_resources resource, const char *source_file, unsigned32 line_num, boolean param_check)
{
   if (source_file == NULL) ;  //Shut up compiler until param check is put back in
   if (line_num == 0) ;        //Ditto
   if (param_check) ;          //Ditto

   TR_DEBUG1(STD_CAL, BIT_0, FALSE, "Enter -- system_reset RTLS -- resource = %s", EV_NS(evR_get_resource(resource)));

   if ((resource & INIT_HW) | (resource & LOAD_SPAN))
   {
   	
   	if (evC_TesterType == EVX_CX)
	{
	   /// Do burst write to clear hss box buffers
	   // This needs to be performed only for X-series testers
	   hssbox *hss;
	   hss = new hssbox(256);
	   unsigned short data[2];
	    data[0]=1;
		data[1]=2;
	   if(! hss->errored())
	   {
		hss->block_write_bcmd(0x4, 1, data);   
		if (hss->errored()) // SPR 115006 - Fatal error: we can't configure ring buffers
		{
		  tr_error_handler( ERR_FATAL, SYSTEM_RESET, ERR_TR,
                                          "ERROR_1_STR", 0, __FILE__, __LINE__,
                                          "Error! HSS ring buffer configuration failure."
                                          "Please, reboot your workstation.");
		}	
	   }	
	   delete hss;	
	}
	
      if (resource & INIT_HW)
      {
#if 0
	  float BPer = MIN_BASE_PERIOD + 0.01e-9;
	  write_float (BASE_PER, BPer);
	  BPer = MIN_BASE_PERIOD;
	  write_float (BASE_PER, BPer);
#elif defined (VX4) || defined (VX6)
          if (evC_TesterType != EVX_FX1)
          {
	      float BPer = MIN_BASE_PERIOD + 0.01e-9;
	      write_float (BASE_PER_2, BPer);
	      write_float (BASE_PER, BPer);
	      BPer = MIN_BASE_PERIOD;
	      write_float (BASE_PER_2, BPer);
	      write_float (BASE_PER, BPer);
	  }
	 // The FX1 clocks will be initialized by tr_system_reset on the TPA side.
#endif
//         tr_system_reset(RESET_NORM | INIT_HW);
	 ev_ReadyCalLoad();   // Load cal factors from files into the TPA
	 if (ev_ts->TesterHWConfig.GetCTMUStatus()) {
            eVt_wtdts* EV_TMU_pointer = eVt_wtdts::allocateTmu();
        if(EV_TMU_pointer){      
            EV_TMU_pointer->initialize();
        }
	 }
#if 0 || 0
         tr_write_int_tpa(TPA_0, ADCSTS, -1, 0x2, 0);  //Run Self-cal on ADC 0-255
         if (ev_ts->GetUserBdStatus(ADBID, -1, 1) == INSTALLED)
	    tr_write_int_tpa(TPA_0, ADCSTS, -256, 0x2, 0);  //Run Self-cal on ADC 256-511
#endif

      }
   }  //If INIT_HW or LOAD_SPAN
   else if (resource & DCV_SS)
   {
//      tr_system_reset(DCV_SS | TESTHEAD_SS | TIMING_SS);
      ev_ReadyCalLoad();   // Load cal factors from files into the TPA
   }  //  Reset for the DCV programs

   if (resource != LOAD_SPAN)
   {
#if 0
      int pprng = 0;
      for (pprng = 0; pprng < MAX_TESTER_PINS; pprng = pprng + PINS_PER_PE)
         tr_read_int(TPA_0, PPRNG, ~pprng, 0);// Dummy read to fix the FPGA race problem
#endif
//      tr_system_reset(int32(resource & (~(INIT_HW | DCV_SS))));  //Reset everything else.
      ev_DPROIntf &DPRO = ev_GetDPROInfo ();
      DPRO.EndOfTest ();
   }

   TR_DEBUG0(STD_CAL, BIT_0, FALSE, "Exit -- system_reset RTLS");
   int err; 
#if 0 || 0 
   tr_read_int(0, TTBID, 0, &err);

#elif defined (VX4)   
   //  if (evC_TesterType != EVX_FX1)
   
	   tr_read_int(0, TLBBID, 0, &err); 
	   write_int(BASE_PER, TCH(0), 0);
	   tr_read_int(0, TLBBID, 0, &err); 
#elif defined (VX6)
   	   tr_read_int(0, _FCTEST2, 0, &err); 
	   write_int(BASE_PER, TCH(0), 0);
	   tr_read_int(0, _FCTEST2, 0, &err); 
#endif	        

   EVe_BaseEtic::ClearLastTest();
   EVe_BaseEtic::ClearLastDlogTest();
#ifdef UNUSED_CADENCE
   EV_CURTP->ResetInCadence();
#endif // UNUSED_CADENCE
   if (resource == RESET_NORM) {
       // Clear the PWT context only when system_reset is called with RESET_NORM.
       // This is done to reduce the risk of change, since system_reset is getting called from number of places.
       EV_CURTP->ResetPWTExecContext();
   } // if (resource == RESET_NORM)
   int num_collision = HWBusSemaphore::GetCounter();
   if (num_collision > 0) {
	if (TR_DEBUG(SYSTEM_RESET, BIT_16, 0))
	    fprintf(stdout, "Number of times evtc had to wait for bus semaphore : %d\n", num_collision);
	HWBusSemaphore::Reset();
   }
   EV_CURTP->SetBreakId(0);

   return;
}  // system_reset()


/* ***************************************************************************** */

char *evC_system_reset(EV_TRIG_BIT_FIELD mode, const char *source_file, unsigned32 line_num, va_list args)
{
  static char buff[256];
  boolean *status = va_arg(args, boolean *);
  ev_RTLS_sys_resources resource = (ev_RTLS_sys_resources) va_arg(args, int /*ev_RTLS_sys_resources*/);
  va_end(args);

  if (mode & EV_DO_DLOG) {
  }
  if (mode & (EV_DO_TRACE | EV_TRACE_BEFORE)) {
      sprintf(buff,"system_reset(%s); [ %s . %d ]", 
		EV_NS(evR_get_resource(resource)), EV_NS(source_file), line_num);
      return(buff);				/* return string */
  }
  return(NULL);
}

/* ***************************************************************************** */















