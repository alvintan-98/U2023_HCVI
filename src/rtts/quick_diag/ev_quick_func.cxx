/* *****************************************************************************
    Copyright (C) LTX 1991.  All rights reserved.      

    File: ev_quick_func.cxx

    Created:  Michael P. Bruno,  Date 9-12-91.

    Purpose: RTTS routine for system quick diagnostic functional test.

    Example:

    Performance:

    Bugs:

    Limitations and Side Effects:

    Coding and Maintenance Information:

    History:
	10/11/91 -mpb-  Added TCPER writes.
	  6-2-93  vas   Reversed 'tch' and 'tcl' parameters in call of "tr_levels()"
         1-25-95  vas   Revised to use EV_ALLPIN_WRITE macro
	06-17-97  vas   Revised for improved register R/W handling (SPR LTXtr11584)

   ***************************************************************************** */
#include <stdio.h>
#include "q_diag_dat.h"
#include <tpa_context.h>

extern void ev_qdiag_breakpoint(char *file, unsigned32 line);

#ifdef MM
// ******************************************************************************
// * Micromaster RTTS
// ******************************************************************************
void load_my_pattern()
{
  fprintf(stderr, "Entering load_my_pattern!\n");
    int32 address;
    evReg.Write(WCSMP, 0, 0);
    evReg.Write(TCPER, 0, 0x14);  // 100nS period
    evReg.Write(BIALL, 0, 0x1);
      evReg.Write(FTWCM, 0, 0x11111111);  // RZ, Driver ON
      evReg.Write(REWCM, 0, 0x30303030);  // Precision edge strobe mode
      evReg.Write(FTLSC, 0, 0xD57A);  // ANRZ 
      evReg.Write(RELSC, 0, 0x00AA);  // Mask FLOAT strobe. 
      for (address = 0; address < 32; address++)
      {
	  int32 mapval = (address | (address << 8) | (address << 16) | (address << 24));
//fprintf(stderr, "address = %x, mapval = %x!\n", address, mapval);
	  evReg.Write(WCSMP, 0, address);
	  evReg.Write(FTMAP, 0, mapval);
	  evReg.Write(REMAP, 0, mapval);
	  evReg.Write(CPDAT, 0, 0xFFFFFFFF);
	  evReg.Write(CPPSD, 0, 0x00000000);  // Select CPM
      }
    evReg.Write(BIALL, 0, 0x0);
    for (address = 0; address < 20; address++)
    {
	evReg.Write(CPAMAP, 0, address);
	evReg.Write(WCSM, 0, ((address / 5) << 16));
	evReg.Write(IGINS, 0, 0x00000000);
	evReg.Write(IGDAT, 0, 0x00000000);
    }
    evReg.Write(BIALL, 0, 0x1);
      evReg.Write(WCSMP, 0, 0);
      evReg.Write(TCPER, 0, 100.0e-9);
      evReg.Write(FTDT1, 0, 30.0e-9);
      evReg.Write(FTDT2, 0, 60.0e-9);
      evReg.Write(FTDT3, 0, 0.0);
      evReg.Write(FTDT4, 0, 0.0);
      evReg.Write(RECT1, 0, 10.0e-9);
      evReg.Write(RECT2, 0, 0.0);
      evReg.Write(WCSMP, 0, 1);
      evReg.Write(TCPER, 0, 100.0e-9);
      evReg.Write(FTDT1, 0, 30.0e-9);
      evReg.Write(FTDT2, 0, 60.0e-9);
      evReg.Write(FTDT3, 0, 0.0);
      evReg.Write(FTDT4, 0, 0.0);
      evReg.Write(RECT1, 0, 45.0e-9);
      evReg.Write(RECT2, 0, 0.0);
      evReg.Write(WCSMP, 0, 2);
      evReg.Write(TCPER, 0, 100.0e-9);
      evReg.Write(FTDT1, 0, 30.0e-9);
      evReg.Write(FTDT2, 0, 60.0e-9);
      evReg.Write(FTDT3, 0, 0.0);
      evReg.Write(FTDT4, 0, 0.0);
      evReg.Write(RECT1, 0, 90.0e-9);
      evReg.Write(RECT2, 0, 0.0);
    evReg.Write(BIALL, 0, 0x0);
}
#endif		// *** ifdef MM
#ifdef NGM
#endif		// *** ifdef NGM


#ifdef MM
// ******************************************************************************
// * Micromaster RTTS
// ******************************************************************************
void my_test_pattern(int32 start, int32 stop)
{
  fprintf(stderr, "Entering my_test_pattern!\n");
  evReg.Write(BIALL, 0, 1);
    evReg.Write(RELOGP, 0, 0);  // Reset the log pointer
  evReg.Write(BIALL, 0, 0);
  evReg.Write(CPATM1, 0, 0xAABE);      // Stop on count, ignore fail by address
  evReg.Write(DPASMD, 0, 0x02000000);  // AGEN mode
  evReg.Write(WCDMD, 0, 0x0000000A);
  evReg.Write(IGSTART, 0, start);
  evReg.Write(CPAMAP, 0, start);
  evReg.Write(CPASOC, 0, stop);
  evReg.Write(CPAIFA, 0, stop + 5);
  evReg.Write(SEQSMR, 0, 0x0003);  // Execute pattern
  ev_delay(0.05);
  if ((tr_read_b(SEQSMR, 0) & 0x0001) != 0)
    fprintf(stderr, "#### ERROR in TEST_PATTERN : SEQR Busy did not clear!\n");

  if (TR_DEBUG(EV_QUICK_DIAG, BIT_31, 0))
      ev_qdiag_breakpoint(__FILE__, __LINE__);

}
#endif		// *** ifdef MM
#ifdef NGM
// ******************************************************************************
// * NGM RTTS
// ******************************************************************************
int32 my_test_pattern()
  {
    printf("Not Implemented at this time.\n");
    return(-1);
    
  }
#endif		// *** ifdef NGM



#ifdef MM
// ******************************************************************************
// * Micromaster RTTS
// ******************************************************************************
void tr_quick_func(int32 headnum)
{
    int32 allpins = tr_grp_alloc((tr_tpa_number)(cxt->this_tpa), TR_NULL_GROUP);   // allocate any pin_group number
    for (int counter = 0; counter < PINS_PER_TPA; counter++)
        tr_grp_change((tr_tpa_number)(cxt->this_tpa), allpins, TR_NO_INT, counter);  // append to the end

    /*                , dvl, dvh,  cvl, cvh, ioh,   ioh_rng, iol,  iol_rng, vref */
    tr_levels( allpins, 0.0, 5.0, -1.0, 1.0,-0.010, -0.020  , 0.010 ,
              0.020, -1.0 , -10.0 , 10.0 );
    tr_disconnect( allpins, ALL_RELAYS, 0.01);
    evReg.Write( PEREL, allpins, 0x000FFFBC);
    load_my_pattern();
    my_test_pattern(0, 15);
    for (int count = 0; count < 15; count++)
      {
	evReg.Write(RELOGP, 0, count);
	int32 result = tr_read_b(RELOG, 0);
	fprintf(stderr, "RELOG value for address %x = %x\n", count, result);
      }

    tr_grp_dealloc((tr_tpa_number)(cxt->this_tpa), allpins);
}
#endif		// *** ifdef MM
#ifdef NGM
// ******************************************************************************
// * NGM RTTS
// ******************************************************************************
int32 tr_quick_func()
  {
    printf("Not Implemented at this time.\n");
    return(-1);
    
  }
#endif		// *** ifdef NGM
