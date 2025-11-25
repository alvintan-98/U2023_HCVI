


/* *****************************************************************************
    Copyright (C) LTX 1989.  All rights reserved.      

    File: tpat1_support.cxx

    Created:  Todd Kemmerling, Date 8/17/92

    Purpose: RTTS routines that access download tpat1 buss timing info.

    Example:

    Performance:

    Bugs:

    Limitations and Side Effects:

    Coding and Maintenance Information:

    History:
    8/17/92 Creation
       04-07-97  vas  Revised for Delta NT TPAT/TPATNT usage (SPR LTXtr08407).
       06-17-97  vas  Revised for improved register R/W handling (SPR LTXtr11584)
       07-17-97  vas  Revised for Delta NT (SPR LTXtr12059)

   ***************************************************************************** */

#include <tpa_context.h>
#include <rtts_stubs.h>

extern void DSAnalogMap(int tpa);    
extern void MMDigtalMap();
extern void DSDigtalMap();
extern void GenDSAnalog(int tpa);
extern void GenMMTiming();
extern void GenDSTiming();
void 
evTpatReset( int Board )
{
}


void evLoadTPAT_TIMING(int tpa)
{
    TR_DEBUG1(TR_DWN_TPAT_TIM,  BIT_0, 0,"Entering evLoadTPAT_TIMING(%d)", tpa);

// There is no TPAT in VX4 and later testers, so don't do anything here.
   evC_board_types_t tpat_bid = EVb_BD_NOT_INSTALLED;  // To get rid of compiler warning. 

    TR_DEBUG0(TR_DWN_TPAT_TIM,  BIT_0, 0,"Exiting evLoadTPAT_TIMING()");

}

void tr_download_tpat_timing()
{
	
    TR_DEBUG0(TR_DWN_TPAT_TIM,  BIT_0, 0,"Entering tr_download_tpat_timing()" );
    if (!ev_GPCI_System) {
	    evLoadTPAT_TIMING(0);
    } else {
	    fprintf(stderr,"GPCI timing \n");
    }
    TR_DEBUG0(TR_DWN_TPAT_TIM,  BIT_0, 0,"Exiting tr_download_tpat_timing()");
}
