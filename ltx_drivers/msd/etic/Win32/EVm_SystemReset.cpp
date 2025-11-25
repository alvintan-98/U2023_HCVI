//
// Copyright (C) LTX 2004
//               ALL RIGHTS RESERVED
//
// Author: Paul Tomashevskyi
// Module: EVm_SystemReset.cxx
// Created: Mar 7, 2005
// Description:
//
// History:
//    03-07-05  ptomashe  Initial version (win)


#include "EVm_SystemReset.h"
#include "EVm_WriteReg.h"
#include "EVm_Clocks.h"
#include "IDrivers.h"
#include "hwp.h"

//void evR_reset_PWT ()
//{
//  // Fusion_HF PWT reset/initilization
//
//  TR_DEBUG2(TR_SYSTEM_RESET,BIT_1,0,"    trSR - evR_reset_PWT, TOTAL_TIME_SETS = %d, TOTAL_GLOBAL_PERIODS = %d", TOTAL_TIMING_SETS, TOTAL_GLOBAL_PERIODS);
//#if defined (VX6_TEMPNT)
//  ev_ProgramDPMRestartVector ();       
//  PatternManagement::CacheReservedCpm ();
//#endif
//  evReg.Write(BIALL, 0, 3);
//  // initialize Local Time Set Memory
//  int ii = 0;
//  for (ii = 0; ii < TOTAL_TIMING_SETS; ii++) {
//    evReg.Write(FATSPTR, 0, ii | EVr_FATSPTR_WP);
//    evReg.Write(FATG1, 0, 0x0);             // 0nS
//    evReg.Write(FATG2, 0, 0x0);             // 0nS
//    evReg.Write(FATG3, 0, 0x0);             // 0nS
//    evReg.Write(FATG4, 0, 0x0);             // 0nS
//    evReg.Write(TGD12EV, 0, 0x00A000A0);   // no action, clear marker range, no Extended marker
//    evReg.Write(TGD34EV, 0, 0x00A000A0);   // no action, clear marker range, no Extended marker       
//    evReg.Write(TGR12EV, 0, 0x00A000A0);   // no action, clear marker range, no Extended marker
//    evReg.Write(TGR34EV, 0, 0x00A000A0);   // no action, clear marker range, no Extended marker
//  }
//
//  evReg.Write(FATSPTR, 0, EVr_FATSPTR_WP | 0x0);
//
//  // initialize Sync Clock Period And Period Vernier Time Sets
//#if defined (VX6_TEMPNT)   
//  for (ii = 0; ii < TOTAL_GLOBAL_PERIODS; ii++)
//  {
//    evReg.Write(TSPLTSA, 0, ii);
//    evReg.Write(FASCPER, 0, 0xA0000080);  // Set Sync-Clock period to 2.5nS + 2.5nS offset = 5nS
//  }  
//  evReg.Write(TSPLTSA, 0, 0);
//#endif  
//  //Moved to hardware reset.  Also, this is NOT the "SCGEN Sync Clock Mode Delay"!  -mpb- 11/25/97
//  //    evReg.Write(FASCMD, 0, 0x20);    // set SCGEN Sync Clock Mode Delay to 0
//
//  evReg.Write(BIALL, 0, 2);
//
//  // initialize Period Time Sets
//#if defined (VX6_TEMPNT)    
//  for (ii = 0; ii < TOTAL_GLOBAL_PERIODS; ii++) {
//    evReg.Write(TSPLTSA, 0, ii);
//    evReg.Write(TSPER, 0, 0x400);    // 20nS + 2.5nS offset = 22.5nS
//  }
//#endif       
//  evReg.Write(TSPLTSA, 0, 0);
//#if defined (VX6_TEMPNT)
//  // Temporary code - This need to be updated for FX1
//  // VX6 does not have Scope Sync Time Set RAM
//  evReg.Write(BIALL,  0, 3);
//  evReg.Write(PMDG, 0, 0x005523A8);   // reset Logging modes and Fail Only Mode; set SVM mode
//  evReg.Write(BIALL,  0, 2);
//  //  evReg.Write(_PMDGAB, 0, 0x005522A8);    // reset AB Logging modes to LOGC and SVM.
//  //  evReg.Write(_PMDGAC, 0, 0x005522A8);    // reset AB Logging modes to LOGC and SVM.
//#endif      
//  // initialize TGENX Mode Registers not cleared by tester hardware reset
//  evReg.Write(BIALL, 0, 3);
//#if defined (VX6_TEMPNT)  
//  evReg.Write(TGMODE, 0, 0x00004000);    //Reset TMM, QMM                                            
//  evReg.Write(FAFMTMD, 0, 0x80);     // Reset the response mode HILO formatter to 0
//#endif    
//  evReg.Write(BIALL, 0, 2);
//
//}  //evR_reset_PWT
//
//
//void ev_write_TTSCLR () {
//
//  /* Ensure that busy is off prior to writing TSSCLR. A hw problem was
//   * discovered that would corrupt CPM memory when writing TSSCLR while
//   * the pattern is still running.
//   */
//  
//  evReg.Write (RESET, 0, 0x2);		/* SCLR signal */
//  evReg.Write (PMDG, 0, 0xE15423A8);	//  Changed 0xc0000000 to 0xe0000000 as per Mike Davis - JNN
//  evReg.Write (TSDLY, 0, 0x000341A0);  //  Values supplied by Mike Davis - jnn 040916
//  evReg.Write (FCMASKA, 0, ev_conf.GetFCMask (0));
//
//}//void ev_write_TTSCLR ()
//
//
//void tr_system_reset(int32 resource)
//{
//  
//  if (resource & (INIT_HW | DCV_SS))    // Power Initialize Hardware
//  {
//    if (resource & (DCV_SS))    //  Do this reset only for DCV reasons
//    {
//      evReg.Write (RESET, 0, 2);	       //  SCLR
//      evReg.Write (RESET, 0, 1);	       //  PCLR
//      evReg.Write(TSSMODE, 0, 0x00140A8A);  //  restart and busy
//    }
//
//    else
//    {  
//      evReg.Write(CBALL, 0, 3); // PURST
//   
//      ev_init_refclk();                         // Initialize master clock
//      evReg.Write (PEPWRCNTL, 0,0x3FF);         //  Enable RCEN, WFCEN, 1.8 and 3.3V
//      evReg.Write (_PELVOFF, 0, 0x4000);        //  set DAC offsets
//      sleep(1);
//      evReg.Write (RESET, 0, 0xE0000000);       //  PLL Reference Clock 1/0 Clear  & PATGEN DLL Reset
//      evReg.Write (RESET, 0, 0x08000000);       //  Bus Interface 50MHz PLL Reset
//      evReg.Write (RESET, 0, 0x10000000);       //  REF25 reset  25mZ sync
//      evReg.Write (DCLCR, 0, 0x54A);            //  clear DCL
//      evReg.Write (VXAMSU, 0, 0xC001000A);      //  set Patgen PLL band 
//      evReg.Write (_VXAMSU16, 0, 0xC001000A);     
//      evReg.Write (CBALL, 0, 2);                //  -jnn-  Turn All Pin off for the TGMODE writes      
//      evReg.Write (RESET, 0, 2);                //  SCLR
//      evReg.Write (RESET, 0, 1);	        //  PCLR              
//    }
//
//    ev_write_TTSCLR ();
//
//   
//    for (int ii = 0; ii < PINS_PER_TPAT; ii+=16)
//    {
//       evReg.Write(_PSTT4, ii+0,  0x04000000);  //  jnn- Values as per Mike Davis and Joe Anzik and Tim Alton
//       evReg.Write(_PSTT4, ii+4,  0x04400000);  //  jnn- values as per Mike Davis and Joe Anzik and Tim Alton
//       evReg.Write(_PSTT4, ii+8,  0x04800000);  //  jnn- values as per Mike Davis and Joe Anzik and Tim Alton
//       evReg.Write(_PSTT4, ii+12, 0x04C00000);  //  jnn- values as per Mike Davis and Joe Anzik and Tim Alton
//       evReg.Write(_PSTREV4, ii+0,  0x10000000);  //  jnn- values as per Mike Davis and Joe Anzik and Tim Alton
//       evReg.Write(_PSTREV4, ii+4,  0x11000000);  //  jnn- values as per Mike Davis and Joe Anzik and Tim Alton
//       evReg.Write(_PSTREV4, ii+8,  0x12000000);  //  jnn- values as per Mike Davis and Joe Anzik and Tim Alton
//       evReg.Write(_PSTREV4, ii+12, 0x13000000);  //  jnn- values as per Mike Davis and Joe Anzik and Tim Alton
////jnn-these bits do not seem to be defined for the VX6      evReg.Write(TGMODE,ii,0x80000000);    //set bit 30 to 0 for first 2 channels on a PATI.
////jnn-these bits do not seem to be defined for the VX6      evReg.Write(TGMODE,ii+2,0xC0000000);  //set bit 30 to 1 for last 2 channels on a PATI.
//    }
//    evReg.Write(CBALL, 0, 3);  //  -jnn-  Turn All Pin back on for the rest of this init code
//
//    evReg.Write(FAFMTMD, 0, 0x00200080);  // reset the 'Force Pass' & 'Response=State' bits
//
//	evReg.Write(FAPFM, 0, 0xFFFFFFFF);    // set fails masked for all pins
//
//    // initialize Local Time Set Memory for LTSA address 0
//    evReg.Write(FATSPTR, 0, EVr_FATSPTR_WP | 0x0);
//    evReg.Write(FATG1, 0, 0x0);             // 0nS
//    evReg.Write(FATG2, 0, 0x0);             // 0nS
//    evReg.Write(FATG3, 0, 0x0);             // 0nS
//    evReg.Write(FATG4, 0, 0x0);             // 0nS
//    evReg.Write(TGD12EV, 0, 0x00A000A0);   // no action, clear marker range, no Extended marker      
//    evReg.Write(TGD34EV, 0, 0x00A000A0);   // no action, clear marker range, no Extended marker      
//    evReg.Write(TGR12EV, 0, 0x00A000A0);   // no action, clear marker range, no Extended marker
//    evReg.Write(TGR34EV, 0, 0x00A000A0);   // no action, clear marker range, no Extended marker
//   
//    evReg.Write(SETUP,   0, 0x00011200);  //set RTD delay to default of 3.2nS.
//    //evReg.Write(VXFPSD,  0, 0x00000000); //Need FPSD delay value (depends on RTD value of the channel)?????????(VX6)
//    // evReg.Write(PEVCOCA, 0, 0x1E);  //  LTXun24767 -mpb- Update with new default value = 30
//    //evReg.Write(PEVCOFA, 0, 0);
//
//	evReg.Write(CBALL, 0, 2);
//
//	evReg.Write (TSDLY, 0, 0x000341A0);  //  Values supplied by Mike Davis - jnn 040916
////    evReg.Write (CBALL, 0, 0x3);       //  Seperate values not needed as per Mike Davis - jnn 040916
////    evReg.Write (_TSDLY4, 0, 0x2DD64);
////    evReg.Write (CBALL, 0, 0x2);
////    evReg.Write (_TSDLYAB, 0, 0x2DD64);
//    evReg.Write (FCMASKA, 0, ev_conf.GetFCMask (0));
//    evR_reset_PWT ();
//  }  //if (resource & INIT_HW) Power init HW
//
//  if (resource & (TESTHEAD_SS | INIT_HW))  // if resetting testhead
//  {
//    TR_DEBUG0(TR_SYSTEM_RESET,BIT_1,0,"    trSR - RESETTING TESTHEAD");
//
//    int th_pin_max;
//
//		th_pin_max = PINS_PER_TPAT;
//
//    if ((resource & (INIT_HW | DCV_SS)) == 0) {
//
//      evReg.Write (RESET, 0, 0x1);				// PEIC reset - PCLR
//
//      /* Enable CLAMPS by default */
//    }
//    /* Since the PECHF reset (above) resets all tester channels, all pin cards, we
//     * must move all the tester channels clamp values out to their max values.
//     * The order is still very critical, nothing must go between this and the
//     * following block.
//     */
//    for (int ii = 0; ii < th_pin_max; ii++)
//    {
//
//      // Temporary code - This need to be updated for FX1
//      // evReg.Write (PEMODE, ii, 0x4000);//disable clamps
//      evReg.Write(PETCH,ii,wr_std_cal(PETCH,0,4.0,0));
//      evReg.Write(PETCL,ii,wr_std_cal(PETCL,0,-2.5,0));
//      //evReg.Write (PEMODE, ii, 0x6000);//enable clamps
//      evReg.Write (PPBUG, ii, 0x80);//disable sample and hold(PPMU)
//
//    }//for
//    
//	for (int ii = 0; ii < th_pin_max; ii++)
//    {
//
//      evReg.Write(PEDVL,ii,wr_std_cal(PEDVL,0,0.0,0));
//      evReg.Write(PEDVH,ii,wr_std_cal(PEDVH,0,0.5,0));
//      evReg.Write(PECVH,ii,wr_std_cal(PECVH,0,0.5,0));
//      evReg.Write(PECVL,ii,wr_std_cal(PECVL,0,0.0,0));
//      evReg.Write(PEVREF,ii,wr_std_cal(PEVREF,0,0.0,0));
//      // Temporary code - This need to be updated for FX1
//      //evReg.Write(PEMODE,ii,0xA1800);       /* load high range */
//      evReg.Write(PEISNK,ii,wr_std_cal(PEISNK,0,0.0,0));
//      evReg.Write(PEISRC,ii,wr_std_cal(PEISRC,0,0.0,0));
//      evReg.Write(PEPPMU,ii,wr_std_cal(PEPPMU,0,0.0,0)); 
//      //NOTE:  If you change the value written to PESLEW you need to notify the
//      //       DCV group so timing calibration can be updated to use the same value
//      //evReg.Write(PESLEW,ii,0xF000);
//      evReg.Write(PPRNG,ii,0x0CE8);           
//      evReg.Write(PEPPCH,ii,wr_std_cal(PEPPCH,0,7.75,0));
//      evReg.Write(PEPPCL,ii,wr_std_cal(PEPPCL,0,-3.25,0));
//      evReg.Write(PEVTRM,ii,wr_std_cal(PEVTRM,0,0.0,0));
//
//    }//else for
//
//    for (int jj = 0; jj < th_pin_max; jj++)
//      evReg.Write(PEPINFUN,jj,0xAA8); //relays open; iomode 0 
//    evReg.Write(CBALL, 0, 3);
//    evReg.Write(FAFMTMD, 0, EVr_LS_ON_BITS | EVr_LS_HI_BITS);
//    evReg.Write(FAFMTMD, 0, EVr_LS_OFF_BITS | EVr_LS_LO_BITS);
//	evReg.Write(CBALL, 0, 2);
//
//  }//if resetting testhead 
//
//  if (resource & (TIMING_SS | INIT_HW))
//  {
//    TR_DEBUG0(TR_SYSTEM_RESET,BIT_1, 0,"    trSR - RESETTING TIMING");
//
//    ev_write_TTSCLR ();
//
//    // For VX6 diagnostis purposes
//    // initialize Local Time Set Memory for LTSA address 0
//    evReg.Write(CBALL, 0, 3);
//    evReg.Write(FATSPTR, 0, EVr_FATSPTR_WP | 0x0);
//    evReg.Write(FATG1, 0, 0x0);             // 0nS
//    evReg.Write(FATG2, 0, 0x0);             // 0nS
//    evReg.Write(FATG3, 0, 0x0);             // 0nS
//    evReg.Write(FATG4, 0, 0x0);             // 0nS
//
//    evReg.Write(TGD12EV, 0, 0x00A000A0);   // no action, clear marker range, no Extended marker      
//    evReg.Write(TGD34EV, 0, 0x00A000A0);   // no action, clear marker range, no Extended marker      
//    evReg.Write(TGR12EV, 0, 0x00A000A0);   // no action, clear marker range, no Extended marker      
//    evReg.Write(TGR34EV, 0, 0x00A000A0);   // no action, clear marker range, no Extended marker    
//    evReg.Write(CBALL, 0, 2);
//#if defined (VX6_TEMPNT)   
//    // Set EXECMODE to SVM after test.
//    evReg.Write(EXECMODE, 0, EVr_EXECMD_WP);
//
//    evReg.Write(PMDG, 0, 0x02300);               //Reset log select bits to log D
//    // Temporary code - This need to be updated for FX1
//    // evReg.Write(_PMDGAB, 0, 0x2200);    // reset AB Logging modes to LOGC.
//    // evReg.Write(_PMDGAC, 0, 0x2200);    // reset AB Logging modes to LOGC.
//#endif
//    evReg.Write(CBALL, 0, 3);
//    evReg.Write(FAPFM, 0, 0xFFFFFFFF);       // set fails masked for all pins
//#if defined (VX6_TEMPNT)    
//    evReg.Write(FAFMTMD, 0, 0x0);            //Tester normal mode
//    evReg.Write(PMDG, 0, 0xA0);              //Select single vector, disable stop on fail count, reset
//    // Temporary code - This need to be updated for FX1
//    // evReg.Write(_PMDGAB, 0, 0xA0);
//    //evReg.Write(_PMDGAC, 0, 0xA0);
//    //evReg.Write(PETRFCA, 0, 0x0d);  // jnn - Set delay value for TGEN ref as per Wai-kong Chen = 13
//    //evReg.Write(PEPRFCA, 0, 0x1C);  // jnn - Set delay value for Peti ref as per Wai-kong Chen = 28
//#endif    
//    evReg.Write(CBALL, 0, 2);
//#if defined (VX6_TEMPNT)
//    evReg.Write(TSSMODE, 0,  0x200);         // disable Stop On FailCount Mode
//#endif    
//
//  }  //TIMING_S | INIT_HWS
//
//
//
//  if (resource & RESET_PWT)    // Initialize PWT Only
//  {
//    TR_DEBUG0(TR_SYSTEM_RESET,BIT_1,0,"    trSR - RESET PWT");
//    evR_reset_PWT ();
//  }
//
//
//  TR_DEBUG0(TR_SYSTEM_RESET,BIT_0,0,"tr_system_reset complete");
//}//void tr_system_reset(int32 resource)



int msd_system_reset(ev_RTLS_sys_resources type)
{
	tr_system_reset(type);
/*
	// All Power and Clocks ON
	msd_write_int (CBALL ,0x3);
	msd_write_int (PEPWRCNTL,TCH(0),0xfff);

    //  Wait 1000ms after power on to continue
	IDriver::WaitmSec(1000);

    // SCLR reset
    msd_write_int (RESET,0x2);

    //  Wait 100ms after power on to continue
    IDriver::WaitmSec(100);
    
    // Power LED on (GREEN left top edge of board), turn off ERR, STA LEDs and debug LEDs on BI FPGA
	msd_write_int (TESTLED,TCH(0),0x2BA);
        
    // ----------------------------------------------------------------------

    // Enable TMBD Clocks
    // Enable Clock 0 to PEC (mux select)
    EVm_InitClocks ();

	// --------------------------------- BOJAN SET DAC OFFSET, CLEAR DCLs, Set PLL Band

	// Set ALLPIN Mode 
	 msd_write_int (CBALL,0x3);
    // Configure BI FPGA to use the new CAL-DAC - must be done before any DAC access
    msd_write_int (_PELVCONF,TCH(0),0x30000);

	 //Set DAC Offsets
	 msd_write_int (_PELVOFF  ,TCH(0),0x4000);

 // Clear DCLs
    msd_write_int (DCLCR ,TCH(0),0x54A);

	// Set Patgen PLL Band to 10
    msd_write_int (VXAMSU, TCH(0), 0xC001000A); // sub reg 64

	// Reset ALLPIN Mode 

	msd_write_int (CBALL ,0x2);
    // ------------------------------------------------------------------------------------
    for (int ii = 0; ii < 512; ii+=16)
    {
       msd_write_int (_PSTT4, TCH(ii+0),  0x04000000);  //  jnn- Values as per Mike Davis and Joe Anzik and Tim Alton
       msd_write_int (_PSTT4, TCH(ii+4),  0x04400000);  //  jnn- values as per Mike Davis and Joe Anzik and Tim Alton
       msd_write_int (_PSTT4, TCH(ii+8),  0x04800000);  //  jnn- values as per Mike Davis and Joe Anzik and Tim Alton
       msd_write_int (_PSTT4, TCH(ii+12), 0x04C00000);  //  jnn- values as per Mike Davis and Joe Anzik and Tim Alton
       msd_write_int (_PSTREV4, TCH(ii+0),  0x10000000);  //  jnn- values as per Mike Davis and Joe Anzik and Tim Alton
       msd_write_int (_PSTREV4, TCH(ii+4),  0x11000000);  //  jnn- values as per Mike Davis and Joe Anzik and Tim Alton
       msd_write_int (_PSTREV4, TCH(ii+8),  0x12000000);  //  jnn- values as per Mike Davis and Joe Anzik and Tim Alton
       msd_write_int (_PSTREV4, TCH(ii+12), 0x13000000);  //  jnn- values as per Mike Davis and Joe Anzik and Tim Alton
//jnn-these bits do not seem to be defined for the VX6      evReg.Write(TGMODE,ii,0x80000000);    //set bit 30 to 0 for first 2 channels on a PATI.
//jnn-these bits do not seem to be defined for the VX6      evReg.Write(TGMODE,ii+2,0xC0000000);  //set bit 30 to 1 for last 2 channels on a PATI.
    }
 msd_write_int (CBALL, 3);  //  -jnn-  Turn All Pin back on for the rest of this init code

 //fx1->msd_write_int (FAFMTMD, 0x00200080);  // reset the 'Force Pass' & 'Response=State' bits
  // initialize LFSR and VCO tables
 //fx1->msd_write_int (FAFMTMD, 0xC00);       // force initialization of LFSR circuitry
 Sleep(1);  // wait for download to complete.

 msd_write_int (FAPFM, TCH(0), 0xFFFFFFFF);    // set fails masked for all pins

 // initialize Local Time Set Memory for LTSA address 0
 msd_write_int (FATSPTR, 0x80);
 msd_write_int (FATG1, 0x0);             // 0nS
 msd_write_int (FATG2, 0x0);             // 0nS
 msd_write_int (FATG3, 0x0);             // 0nS
 msd_write_int (FATG4, 0x0);             // 0nS
 msd_write_int (TGD12EV, 0x00A000A0);   // no action, clear marker range, no Extended marker      
 msd_write_int (TGD34EV, 0x00A000A0);   // no action, clear marker range, no Extended marker      
 msd_write_int (TGR12EV, 0x00A000A0);   // no action, clear marker range, no Extended marker
 msd_write_int (TGR34EV, 0x00A000A0);   // no action, clear marker range, no Extended marker
 msd_write_int (SETUP, 0x00011200);  //set RTD delay to default of 3.2nS.
 msd_write_int (CBALL, 2);

 msd_write_int (TSDLY, 0x000341A0);  //  Values supplied by Mike Davis - jnn 04091
*/
 return 0;
};

void msd_apply_levels_cal(struct EVk_levels_cal_t* CalTable)
{
//ev_std_levels_load (int32 pin, EVk_levels_cal_t *rec, int32 size)
//	evK_load_caltable(EVk_LEVELS_KEY,  CalTable,  sizeof(CalTable[0]),  FX1_PINS, 0);	
}


void msd_save_levels_cal(struct EVk_levels_cal_t* CalTable)
{
//	evK_save_std_cal (EVk_LEVELS_KEY,  CalTable,  0);
}

void msd_load_levels_cal(struct EVk_levels_cal_t* CalTable)
{
//	evK_diskloadinit_std_cal(EVk_LEVELS_KEY,  CalTable,  0);
}

void msd_init_levels_cal(struct EVk_levels_cal_t* CalTable)
{
//	init_levels_array (CalTable, FX1_PINS);
}

void msd_reset_default_levels_cal()
{
//	EVk_levels_cal_t CalTable[4096];
//	msd_init_levels_cal(CalTable);
//	msd_apply_levels_cal(CalTable);
}

void msd_use_levels_cal()
{
//	EVk_levels_cal_t CalTable[4096];
//	msd_load_levels_cal(CalTable);
//	msd_apply_levels_cal(CalTable);
}
