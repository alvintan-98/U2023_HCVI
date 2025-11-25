
/*******************************************************************************
 *  Copyright (C) LTX 1989.  All rights reserved.
 *
 *  Routine	: CalFileSave, CalFileRestore, DumpTCal
 *
 *  Created	: Keith Grimes
 *  Date   	: May 3, 1993
 *
 *  Purpose	: calls to Copy/Load contents of all BFT's in tpa memory to/from a file..
 *
 *  History	:
 *	6-7-93  vas  Added external routines for RPC wrappers
 *      5-3-94  kg   Added DumpTCal routine to be used by HardwareTool.   
 *      5-31-94 kg   Changed name from DumpTCal to DumpTimingCal.
 *      3/17/95 SHN  Multisite updates DumpTimingCal() changed to use iterator
 *      8/26/95 -mpb- Added more TR_DEBUG statements and comments to improve readability.
 *      9/06/95 -mpb- Added ChangeFlags calls to FocReCalibrate.
 *     12/04/95 -mpb- Rewrote CalFileSave and CalFileRestore to deal with new cal strucure for MM.
 *      7/31/97 MWS   Remove `#ifdef S_TPA #else' code.
 *                    Remove unneeded S_TPA #defines.
 *    08-20-99  RST  change exec_fp[xx] to get_execfp( xx ) because of possible
 *                   NULL pointer.
 *
 ******************************************************************************/
#include <stdio.h>
#include <stdlib.h>

#include <unistd.h>
#include <sys/stat.h>
#include <fcntl.h>

#include <TestProg.hxx>
#include <ev_bft.h>
#include <evIterator.hxx>

inline ev_tpa_num TPA_NUMBER(int pgid)
{
    if (pgid == 0);  //Shut up compiler.
    return TPA_0;
}


// void  evX_ev_caldata_save(caldata_save_struct *param)
// {
//     void *Stream = evFOpen(tr_tpa[param->tpa_num].tpa_to_tc_fifo);
//     evFRead((unsigned char *)param->tcptr, param->size, 1, Stream);
//     evFClose(Stream);
// }


// // external routine called by TPA RPC wrapper for "ev_caldata_restore()" RTTS

// void  evX_ev_caldata_restore(ev_caldata_restore_struct *param)
// {
//     void *Stream = evFOpen(tr_tpa[param->tpa_num].tc_to_tpa_fifo);
//     evFWrite((unsigned char *)param->tcptr, param->size, 1, Stream);
//     evFClose(Stream);   
// }


// external routine called by TPA RPC wrapper for "ev_caldata_save()" RTTS

//void DumpTimingCal(evc_Pgid pin_group, int32 bft_num, int tss_from, int tss_to)
void DumpTimingCal(evc_Pgid pin_group, int32 bft_num, int tss_from, int tss_to)
{
    int32     chnl, ts_num;
    EV_Pgid pin, local_group;
//  boolean SinglePin = (boolean)FALSE;
//  boolean OnePin    = (boolean)FALSE;
//  tr_float_t  ret   = 0.0;  
//  int32 reg	      = 0;
    FILE *fp = get_execfp( IO_HWT );
    local_group	      = EV_Pgid(pin_group); 
    evPinIterator PGloop(local_group);

    if ((int)pin_group != TR_NO_INT) { 
	if (tss_from == TR_NO_INT) tss_from = 0;
	if (tss_to == TR_NO_INT)   tss_to = tss_from;
	if (bft_num == TR_NO_INT)  bft_num = 1;
	
	for(ts_num = tss_from; ts_num <= tss_to; ts_num++) {
	    fprintf(fp, "Timing Set #%d\t                     T1          T2          T3          T4          CT1         CT2 \n",ts_num);

	    PGloop.Start();
	    while ((pin = PGloop.Next()) != EV_Pgid(TR_NULL_PIN)) {
		evSinglePinIterator SPloop(pin);
		while((chnl = SPloop.Next()) != TR_NULL_PIN) {
//	    for (pin = 0; pin < MAX_TESTER_PINS; pin++)  {
//                if ((pin_group).IsGroup())
//		    temp_pin = (pin_group).GetPgid(pin);
//                else {
//		    temp_pin  = pin_group;
//		    SinglePin = (boolean)TRUE;
//                }
//                if ((!temp_pin.Valid()) | (OnePin))  break;
//                OnePin	= SinglePin;
//                channel	= temp_pin.GetTCNum(); 
		    fprintf(fp,"Channel: %3d(%10s)\t", chnl, EV_NS(ev_PG_GetPinName(pin)));
  // add code here for DeltaNT
		    //#else
		    //		    for (int marker = 1; marker <= 6; marker++)  {
		    //			switch (marker) {
		    //			  case 1: reg = FAT1;  break;
		    //			  case 2: reg = FAT2;  break;
		    //			  case 3: reg = FAT3;  break;
		    //			  case 4: reg = FAT4;  break;
		    //			  case 5: reg = FACT1; break;
		    //			  case 6: reg = FACT2; break;
		    //			}
		    //			ret = ev_bft_get((ev_tpa_num)ev_PG_GetTPAs(pin), bft_num, reg, chnl, ts_num);
		    //			if (ret != TR_NO_FLOAT ) {
		    //			    if (ret < 0.0) ret = -ret;
		    //			    fprintf(fp, "  %9.4e", ret);
		    //			} else fprintf(fp,"   Standard ");
		    //		    }
		    fprintf(fp,"\n");
		}
	    }
	    fprintf(fp,"\n");
	}
    }
    else fprintf(fp,"NO PINS passes to dump cal factors for\n");
}



