 /* *****************************************************************************
    Copyright (C) LTX 1989.  All rights reserved.

    File: VX6_tr_system_reset.cxx (Derived from tr_system_reset)

    Created: Rajshri Kumar

    Purpose: RTTS routine for system_reset function.

    Example:

    Performance:

    Bugs:

    Limitations and Side Effects:

    Coding and Maintenance Information:

    History:


      *******************************************************************************/
#include <stdio.h>
#include <unistd.h>

//NOTE:  Include files with a *** after their name can possibly be removed from this file due to either
//       no longer being used, or being included in another file.
#if !defined(TR_TYPEDEFS)
#endif

#if !defined(TESTER_CONFIG_H)
#endif


#if !defined(PRIMITIVES_H)
#endif

#if !defined(RTLS_BIT_CODES_H)
#endif

#if !defined(TR_MAGIC_H)
#endif

#if !defined(TR_REG_BIT_VALUES_H)
#endif

#if !defined(TPA_H)
#include <tpa_stage3.h>  //***
#endif

#if !defined(PACKET_H)
#endif

#if !defined(RTTS_MACROS_H)
#endif

#if !defined(RTTS_STUBS_H)
#include <rtts_stubs.h>  //***
#endif

#if !defined(__HWP_H__)
#endif

#if !defined(TPA_BUS_H)
#include <tpa_bus.h>  //***
#endif

#if !defined(PATTERN_LOAD_H)
#endif

#if !defined(TPA_BUS_H)
#endif

#if !defined(TPA_CONTEXT_H)
#include <tpa_context.h>  //For cxt
#endif

#if !defined(UTILITY_MACRO_H)
#endif

#if !defined(TSEQ_INIT_HXX)
#include <tseq_init.hxx>  //For TSEQ start-up/shut-down sequence
#endif

#if !defined(EV_LTSMAP_H)
#endif

#include <ev_TM_vi.hxx>
#include <mtplib/HWBusSemaphore.h>
#include <simreg.hxx>

static boolean evR_PWT_reset_done = FALSE;

extern int32 ev_first_pid;	// Defined and assigned in $ms/rtts/pattern/management/ev_pt_reset.cxx

/*
  The ev_SetupFastMarkerLoad function generates the CPM pattern mentioned above.

  D = timeset 00, pattern select DPM - Restart Code
  C = timeset 00, pattern select CPM - PS Capture Code

  *DDDDDDDDDDDDDDDDDDDDDDDDDDDD* <JMP .+1, SDP>
  *DDDDDDDDDDDDDDDDDDDDDDDDDDDD* <JMP ., SDP>
  *CCCCCCCCCCCCCCCCCCCCCCCCCCCC* <JMP .>
*/

void ev_ProgramDPMRestartVector ()
{
    TR_DEBUG0 (TR_SYSTEM_RESET, BIT_1, 0, "Enter ev_ProgramDPMRestartVector ()");

    int Addr = PatternManagement::GetPidAddr (ev_first_pid);
    /* Program the vector information */
    unsigned int word = 0x40400000;			/* Timeset - 00, Patern Select = DPM (for Vector 0 and 1) */
							/* Timeset - 00, Patern Select = CPM (for Vector 2 and 3) */
    evReg.Write (CPMPTR_D2, 0, Addr);
    evReg.Write (BIALL, 0, 3);
    evReg.Write (FACPM, 0, word);
    evReg.Write (BIALL, 0, 2);
    // For the PECs which are in 32 channel mode, writing FACPM inside CBALL does not work (unless we are writing 0) - Its a known PATGEN2 bug.
    // Hence for each of the channels, write FACPM
    for (int ii = 0; ii < (MAX_TESTER_PINS_LIMIT / PINS_PER_PE); ii++) {
	if (ev_conf.FXSlot32ModeChanMap [ii]) {
	    for (int jj = 0; jj < PINS_PER_PE; jj++) {
		int lower_channel =  (ii * PINS_PER_PE) + jj;
		int upper_channel =  lower_channel + FX1_MAX_TESTER_PINS;
		evReg.Write (FACPM, lower_channel, word);
		evReg.Write (FACPM, upper_channel, word);
	    } // for (int jj = 0; ...)
	} // if (ev_conf.FXSlot32ModeChanMap [ii])
    } // for (int ii = 0; ...)
    /* Program the period timeset and waveform select */
    evReg.Write (TSCLTSA, 0, 0x40400000);		/* PLTS 0 - DPM, 0 - DPM */
    /* Program the micro instructions */
    /* Do not know if it's still used as Restart vector (but program it anyway to be safe) */
    evReg.Write (IGSTART, 0, Addr);
    evReg.Write (IGINS, 0, 0x2004);			/* JMP */
    evReg.Write (IGDAT, 0, Addr + 1);			/* JMP .+1 */
    evReg.Write (CPMPTR, 0, Addr);
    evReg.Write (DPACM, 0, 0x40000000);			/* SDP */
    /* Current restart vector, reserved */
    evReg.Write (IGSTART, 0, Addr + 1);
    evReg.Write (IGINS, 0, 0x2004);			/* JMP */
    evReg.Write (IGDAT, 0, Addr + 1);			/* JMP . */
    evReg.Write (CPMPTR, 0, Addr + 1);
    evReg.Write (DPACM, 0, 0x40000000);			/* SDP */
    /* Current PS Capture vector, reserved */
    evReg.Write (IGSTART, 0, Addr + 2);
    evReg.Write (IGINS, 0, 0x2004);			/* JMP */
    evReg.Write (IGDAT, 0, Addr + 2);			/* JMP . */
    evReg.Write (CPMPTR, 0, Addr + 2);
    evReg.Write (DPACM, 0, 0x00000000);			/* NOP */
    TR_DEBUG0 (TR_SYSTEM_RESET, BIT_1, 0, "Exit  ev_ProgramDPMRestartVector ()");
}

static int dig_bus_ok(void)
{
    int32 test1, test2;
    reg_names reg_used;
    reg_used = _TMTEST1;
    evReg.Write(reg_used,0,0xffffffff);
    test1 = evReg.Read(reg_used,0);
    evReg.Write(reg_used,0,0x00000000);
    test2 = evReg.Read(reg_used,0);
    if ((test1 != 0xFFFFFFFF) || (test2 != 0x00000000)) fprintf(stderr,"test1 = %08X test2 = %08X\n", test1, test2);
    if ((test1 == 0xFFFFFFFF) && (test2 == 0x00000000))
	return(1);
    else
	return(0);
}

struct evR_RestartUCodeT
{
    uint32_t Igins;
    uint32_t Igdat;
    uint32_t Vmcb0d;
    uint32_t Vmcb1d;
    uint32_t Vmcb2d;
    uint32_t Vmdamd;
    uint32_t Vmdamf;
    uint32_t Vmcb0f;
    uint32_t Vmcb1f;
    uint32_t Vmcb2f;
};

struct evR_RestartUCodeT evR_Restarts[]	=
{
    /*   IGINS       IGDAT       VMCB0D      VMCB1D      VMCB2D      VMDAMD      VMDAMF      VMCB0F      VMCB1F      VMCB2F  */
    { 0x00000000, 0x00000000, 0x0000001F, 0x0000001F, 0x00001014, 0x00000000, 0x00000000, 0x00000000, 0xFFFFFFFF, 0x00000000 },
    { 0x00000020, 0x00000011, 0x0000001F, 0x0000001F, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0xFFFFFFFF, 0x00000000 },
    { 0x00000000, 0x00000000, 0x0000001F, 0x0000001F, 0x00000001, 0x00000000, 0x00000000, 0x00000000, 0xFFFFFFFF, 0x00000000 },
    { 0x00800004, 0x00000003, 0x0000001F, 0x0000001F, 0x00000809, 0x00000000, 0x00000000, 0xFFFFFFFF, 0xFFFFFFFF, 0x00000000 },
};


void evR_reset_PWT ()
{
   // Fusion_HF PWT reset/initilization

   TR_DEBUG2(TR_SYSTEM_RESET,BIT_1,0,"    trSR - evR_reset_PWT, TOTAL_WAVEFORM_SETS = %d, TOTAL_GLOBAL_PERIODS = %d", TOTAL_WAVEFORM_SETS, TOTAL_GLOBAL_PERIODS);

   ev_ProgramDPMRestartVector ();
   PatternManagement::CacheReservedCpm ();

   evReg.Write(BIALL, 0, 3);
   // initialize Local Time Set Memory
   int ii = 0;
   for (ii = 0; ii < TOTAL_WAVEFORM_SETS; ii++) {
      evReg.Write(FATSPTR, 0, ii | EVr_FATSPTR_WP);
      evReg.Write(FATG1, 0, 0x0);             // 0nS
      evReg.Write(FATG2, 0, 0x0);             // 0nS
      evReg.Write(FATG3, 0, 0x0);             // 0nS
      evReg.Write(FATG4, 0, 0x0);             // 0nS
      evReg.Write(TGD12EV, 0, 0x00A000A0);   // no action, clear marker range, no Extended marker
      evReg.Write(TGD34EV, 0, 0x00A000A0);   // no action, clear marker range, no Extended marker
      evReg.Write(TGR12EV, 0, 0x00A000A0);   // no action, clear marker range, no Extended marker
      evReg.Write(TGR34EV, 0, 0x00A000A0);   // no action, clear marker range, no Extended marker
      evReg.Write(TGBUMPD, 0, 0x100);         // 0nS
      evReg.Write(TGBUMPR, 0, 0x100);         // 0nS
   }

   evReg.Write(FATSPTR, 0, EVr_FATSPTR_WP | 0x0);

   // initialize Sync Clock Period And Period Vernier Time Sets
   for (ii = 0; ii < TOTAL_GLOBAL_PERIODS; ii++)
   {
      evReg.Write(TSPLTSA, 0, ii);
      evReg.Write(FASCPER, 0, 0xA0000080);  // Set Sync-Clock period to 2.5nS + 2.5nS offset = 5nS
   }
   evReg.Write(TSPLTSA, 0, 0);
   //Moved to hardware reset.  Also, this is NOT the "SCGEN Sync Clock Mode Delay"!  -mpb- 11/25/97
   //    evReg.Write(FASCMD, 0, 0x20);    // set SCGEN Sync Clock Mode Delay to 0

   evReg.Write (MKMASK, 0, 0x50505050);  // This write will enable all CT[1..4] fail for PFCNT updates
                                         // Note: Under HFM modes only single edge strobes are allowed. Also no window strobes are allowed.
                                         //       MKMASK is only used by PECHS when operating in HFM modes.
   evReg.Write (PMDP, 0, 0xA00000);  // This write will enable native DVM fail counter for FX2 Patgen. This
                                     // change is required because the FX1-compatible fail counter is
                                     // broken in the FX2 patgen in DVM mode. 12/23/08 HZ
   evReg.Write(BIALL, 0, 2);

   // initialize Period Time Sets
   for (ii = 0; ii < TOTAL_GLOBAL_PERIODS; ii++) {
      evReg.Write(TSPLTSA, 0, ii);
      evReg.Write(TSPER, 0, 0x400);    // 20nS + 2.5nS offset = 22.5nS
   }
   evReg.Write(TSPLTSA, 0, 0);

   // Temporary code - This need to be updated for FX1
   // VX6 does not have Scope Sync Time Set RAM
   evReg.Write(BIALL,  0, 3);
   evReg.Write(PMDG, 0, 0x005523A8);   // reset Logging modes and Fail Only Mode; set SVM mode
   evReg.Write(BIALL,  0, 2);
   //  evReg.Write(_PMDGAB, 0, 0x005522A8);    // reset AB Logging modes to LOGC and SVM.
   //  evReg.Write(_PMDGAC, 0, 0x005522A8);    // reset AB Logging modes to LOGC and SVM.

   // initialize TGENX Mode Registers not cleared by tester hardware reset
   evReg.Write(BIALL, 0, 3);
   evReg.Write(TGMODE, 0, 0x00004000);    //Reset TMM, QMM
   evReg.Write(FAFMTMD, 0, 0x80);     // Reset the response mode HILO formatter to 0
   evReg.Write(VXSCMD, 0, 0x4AA);     // Return pin to non-sync-clock mode
   evReg.Write(BIALL, 0, 2);


   /* Initialize the CT PATGEN Channels C & D. Without this initialization
    * the channels lock up with the first pattern execution. This HW bug
    * is not fully understood at this time. Writing to these registers
    * appears to clear the condition, the content of the register is
    * arbitrary.
    * The code below is a HW bug work around. HZ 5/23/2005
    */
   evReg.Write (CBALL, 0, 0x3);              // All Pin Write ON

   /* Init channel C */
   evReg.Write (TSPTRCTC, 0, 0x80);          // Program timeset 0
   evReg.Write (TGD1CTC, 0, 0);
   evReg.Write (TGD2CTC, 0, 200);
   evReg.Write (TGD3CTC, 0, 0);
   evReg.Write (TGD4CTC, 0, 0);
   evReg.Write (TGD12EVCTC, 0, 0x00A300A2);  // T1 DrLow, T2 DrHigh
   evReg.Write (TGD34EVCTC, 0, 0x00A000A5);  // T3 DrOn,  T4 NOA
   evReg.Write (TGR12EVCTC, 0, 0x00A000A0);
   evReg.Write (TGR34EVCTC, 0, 0x00A000A0);

   evReg.Write (TSPTRCTC, 0, 0x81);          // Program timeset 1
   evReg.Write (TGD1CTC, 0, 0x0);
   evReg.Write (TGD2CTC, 0, 0x200);
   evReg.Write (TGD3CTC, 0, 0x0);
   evReg.Write (TGD4CTC, 0, 0x0);
   evReg.Write (TGD12EVCTC, 0, 0x00A300A2);  // T1 DrLow, T2 DrHigh
   evReg.Write (TGD34EVCTC, 0, 0x00A200A4);  // T3 DrOn,  T4 NOA
   evReg.Write (TGR12EVCTC, 0, 0x00A000A0);
   evReg.Write (TGR34EVCTC, 0, 0x00A000A0);

   /* Init channel D */
   evReg.Write (TSPTRCTD, 0, 0x80);          // Program timeset 0
   evReg.Write (TGD1CTD, 0, 0);              // Program CT TG1-4 to 0s
   evReg.Write (TGD2CTD, 0, 0);
   evReg.Write (TGD3CTD, 0, 0);
   evReg.Write (TGD4CTD, 0, 0);
   evReg.Write (TGD12EVCTD, 0, 0x00A000A2);
   evReg.Write (TGD34EVCTD, 0, 0x00A000A0);
   evReg.Write (TGR12EVCTD, 0, 0x00A000A0);
   evReg.Write (TGR34EVCTD, 0, 0x00A000A0);

   evReg.Write (TSPTRCTD, 0, 0x81);          // Program timeset 1
   evReg.Write (TGD1CTD, 0, 0x0);            // Program DUAL CLOCK i.e HIGH at 0s, LOW at 1.25ns, HIGH at 2.5ns, LOW at 3.75ns
   evReg.Write (TGD2CTD, 0, 0x40);
   evReg.Write (TGD3CTD, 0, 0x80);
   evReg.Write (TGD4CTD, 0, 0xC0);
   evReg.Write (TGD12EVCTD, 0, 0x00A200A3);
   evReg.Write (TGD34EVCTD, 0, 0x00A200A3);
   evReg.Write (TGR12EVCTD, 0, 0x00A000A0);
   evReg.Write (TGR34EVCTD, 0, 0x00A000A0);
   evReg.Write (CBALL, 0, 0x2);              // All Pin Write OFF

   /* End of initialization of CT HW bug work around; HZ 5/23/2005 */

   /* Write to WFCPSYNC to enable the PEBIBB code which:
    *    a) enables TSSCLR functionality
    *    b) fixes/hides the FATSPTR bit 5/6 swap bug
    *    c) ensures that the SQCN.PS field of the CT is always 0
    *    d) moves the HLD bit from 4 to bit 22 for reg FAFMTMD
    * This hardware workaround was added for release R14.0.1 10/2005
    */
   evReg.Write (WFCPSYNC, 0, 0xa0);


   //SPR 121291 - SCLR clobbers bits 17 & 18 of SETUP which control the through delay of
   //the PATGEN markers.  We need to make sure that these bits are set up correctly.
   int32 brWrval;
   int32 strtPin/*, stpPin*/;
   for (int ii = 0; ii < (MAX_TESTER_PINS_LIMIT / PINS_PER_PE); ii++)
   {
      brWrval = 0x80000;
      if (ev_conf.GetFXBoardChanMap (ii * PINS_PER_PE) == EVb_BD_NOT_INSTALLED)
         continue;

      strtPin = ii * PINS_PER_PE;
      /*if ((ev_conf.GetFXBoardChanMap (ii * PINS_PER_PE) == EVb_PECFX) ||
	  (ev_conf.GetFXBoardChanMap (ii * PINS_PER_PE) == EVb_PECFXHV))
      {
         stpPin = strtPin + PINS_PER_PE;
      }*/

      if (ev_conf.GetFXBoardChanMap (ii * PINS_PER_PE) == EVb_PECFXHV)
      {
         brWrval |= 0x40000;  //Remove 2 stages from drive marker path.
         TR_DEBUG2(STD_CAL, BIT_15, FALSE, "trSR - evR_reset_PWT, Channel %4d -- Setting Drive Path Delay to -10nS (0x%X) for PECHV", strtPin, brWrval);
      }
      else if ((ev_conf.GetFXBoardChanMap (ii * PINS_PER_PE) == EVb_PECHS) ||
               (ev_conf.GetFXBoardChanMap (ii * PINS_PER_PE) == EVb_PECFX2))
      {
         brWrval |= 0x20000;  //Remove 1 stage1 from drive marker path.
         TR_DEBUG2(STD_CAL, BIT_15, FALSE, "trSR - evR_reset_PWT, Channel %4d -- Setting Drive Path Delay to -5nS (0x%X) for PECHS/PECFX2", strtPin, brWrval);
      }
      else
      {
         TR_DEBUG2(STD_CAL, BIT_15, FALSE, "trSR - evR_reset_PWT, Channel %4d -- Setting Drive Path Delay to default (0x%X)", strtPin, brWrval);
      }

      for (int jj = 0; jj < PINS_PER_PE; jj++)
      {
         int channel =  (ii * PINS_PER_PE) + jj;
         evReg.Write(SETUP, channel, brWrval);
      }

      if (ev_conf.GetFXBoardChanMap (ii) == EVb_PECFX2)
      {
         strtPin = (ii * PINS_PER_PE) +  FX1_MAX_TESTER_PINS;
         TR_DEBUG2(STD_CAL, BIT_15, FALSE, "trSR - evR_reset_PWT, Channel %4d -- Setting Drive Path Delay to -5nS (0x%X) for PECFX2", strtPin, brWrval);
         for (int jj = 0; jj < PINS_PER_PE; jj++)
         {
            int channel =  (ii * PINS_PER_PE) + jj + FX1_MAX_TESTER_PINS;
            evReg.Write(SETUP, channel, brWrval);
         }
      }
   }  //Board loop

}  //evR_reset_PWT

/* ***************************************************************************** */


static int32 ev_GetAMVCO(int channel, boolean CT = FALSE)
{
    int code = (CT == TRUE) ? ev_conf.GetAMVCO16(channel) : ev_conf.GetAMVCO4(channel);
    if ((code < 0) || (code > 16))
	code = 10;
    return code;
}

static void ev_local_PURST()
{
//    double start = get_system_time();
    // Note: The following check to abort the pattern system (if running, even KeepAlive)
    //       is added, as during the FX2 checkout of KeepAlive it was observed that
    //       if the last user test ends in DVM/evX2 KeepAlive, on next program execution
    //       SVM tests would fail (at rate of 1/2 in 100 loop test)
    //       enVision protects user by not allowing change in ExecMode when KeepAlive
    //       is running, but when program ends, system reset changes the ExecMode to SVM.
    if ((evReg.Read(TSSMODE, 0) & EVr_AC_BUSY_BIT) && dig_bus_ok()) {
	TR_DEBUG0 (TR_SYSTEM_RESET, BIT_1, 0, "    trSR - WAITING FOR BUSY TO GO AWAY");
	evReg.Write (TSSMODE, 0, 0xA);
	ev_delay (64e-9);
	TR_DEBUG1 (TR_SYSTEM_RESET, BIT_1, 0, "    trSR - TSSMODE STATUS: 0x%X", evReg.Read (TSSMODE, 0));
    }
    evReg.Write( RESET, 0, 0xE0000000);
    evReg.Write( RESET, 0, 0x08000000);
    evReg.Write( RESET, 0, 0x14000000);
    ev_delay(5e-3);
    evReg.Write (PSTREVMODE, 0, 0);
    evReg.Write( CBALL, 0, 3);
    evReg.Write( VXAMSU, 0, 0xC001000A);
    evReg.Write( _VXAMSU16, 0, 0xC001000A);
    evReg.Write( CBALL, 0, 2);
    evReg.Write( TSSMODE, 0, 0x00140A8A);
    evReg.Write( PMDG, 0, 0xBD5423A8);
    evReg.Write( TSDLY, 0, 0x000341A0);
    evReg.Write( CBALL, 0, 3);
    evReg.Write( _TSDLY16, 0, 0x00037200);
    evReg.Write( FAFMTMDCTA, 0, 0x00300000);
    evReg.Write( FAFMTMDCTB, 0, 0x00300000);
    evReg.Write( FAFMTMDCTC, 0, 0x00300000);
    evReg.Write( FAFMTMDCTD, 0, 0x00300000);
    evReg.Write( FAPFMCT, 0, 0xFF);
    evReg.Write( CBALL, 0, 2);
    evReg.Write( TSSOF, 0, 1);
    int th_pin_max = 0;
    if (!tpatnt && !second_tpat && (tpa_cf->max_installed_pins > PINS_PER_TPAT))
        th_pin_max = PINS_PER_TPAT;
    else
        th_pin_max = tpa_cf->max_installed_pins;

    int amvco = 10;
    int ii = 0;
    for (ii = 0; ii < th_pin_max; ii += 16) {
        evReg.Write( _PSTT4, ii + 0, 0x04000000);
        evReg.Write( _PSTT4, ii + 4, 0x04400000);
        evReg.Write( _PSTT4, ii + 8, 0x04800000);
        evReg.Write( _PSTT4, ii + 12, 0x04C00000);
        evReg.Write( _PSTREV4, ii + 0, 0x10000000);
        evReg.Write( _PSTREV4, ii + 4, 0x11000000);
        evReg.Write( _PSTREV4, ii + 8, 0x12000000);
        evReg.Write( _PSTREV4, ii + 12, 0x13000000);
	evReg.Write( _VXAMSU16, ii + 0, 0xC0010000 | ev_GetAMVCO(ii, TRUE));
        if ( ii >= FX1_MAX_TESTER_PINS) {
	    evReg.Write( VXAMSU, ii + 0, 0xC3010000 | ev_GetAMVCO(ii + 0));
	    evReg.Write( VXAMSU, ii + 4, 0xC3010000 | ev_GetAMVCO(ii + 4));
	    evReg.Write( VXAMSU, ii + 8, 0xC3010000 | ev_GetAMVCO(ii + 8));
	    evReg.Write( VXAMSU, ii + 12, 0xC3010000 | ev_GetAMVCO(ii + 12));
	}
	else {
	  evReg.Write( VXAMSU, ii + 0, 0xC0010000 | ev_GetAMVCO(ii + 0));
	  evReg.Write( VXAMSU, ii + 4, 0xC0010000 | ev_GetAMVCO(ii + 4));
	  evReg.Write( VXAMSU, ii + 8, 0xC0010000 | ev_GetAMVCO(ii + 8));
	  evReg.Write( VXAMSU, ii + 12, 0xC0010000 | ev_GetAMVCO(ii + 12));
	}
    }
    int32 *cached_FAFFLGS = ev_conf.GetCachedFAFFLGS();
    if (cached_FAFFLGS != NULL) {
	for (ii = 0; ii < (MAX_TESTER_PINS/4); ii++)
	    if (cached_FAFFLGS[ii] != 0)
		tr_write(FAFFLGS, ii * 4, cached_FAFFLGS[ii]);	/* go around the exception at this stage */
    }
    ev_conf.ResetRTD();
    ev_VLSI_clear_upper_timesets ();
//    double end = get_system_time();
//    fprintf(stderr, "ev_local_PURST() took %sS\n", feng(end - start, 0));
}

/* ***************************************************************************** */
/* Delta NT RTTS */
/* ***************************************************************************** */

#define EVs_MEM_SIZE(xmem_size)	(xmem_size)


void ev_write_TTSCLR () {

   /* Ensure that busy is off prior to writing TSSCLR. A hw problem was
    * discovered that would corrupt CPM memory when writing TSSCLR while
    * the pattern is still running.
    */

   //Need clarification on implementation of KAL reset stuff-----------------------???
   if ((evReg.Read(TSSMODE, 0) & EVr_AC_BUSY_BIT) && dig_bus_ok()) {
      TR_DEBUG0 (TR_SYSTEM_RESET, BIT_1, 0, "    trSR - WAITING FOR BUSY TO GO AWAY");
      if (evReg.Read(TSSMODE, 0) & 0x4)
	 evReg.Write(TSSMODE, 0, 0xB);

      int32 tmout = 0;
      while ((evReg.Read (TSSMODE, 0) & EVr_AC_BUSY_BIT) && (tmout < 0x3000))
	 tmout++;
      evReg.Write (TSSMODE, 0, 0xA);
      TR_DEBUG1 (TR_SYSTEM_RESET, BIT_1, 0, "    trSR - TSSMODE STATUS: 0x%X", evReg.Read (TSSMODE, 0));
      ev_delay (64e-9);
   }
   evReg.Write (RESET, 0, 0x2);		/* SCLR signal */
   ev_conf.ResetRTD ();                 //  SCLR resets the SETUP (rtd) register on the PATGENs; ResetRTD restores it.
   evReg.Write (PMDG, 0, 0xBD5423A8);	//  Changed 0xc0000000 to 0xe0000000 as per Mike Davis - JNN
   evReg.Write (TSDLY, 0, 0x000341A0);  //  Values supplied by Mike Davis - jnn 040916

   evReg.Write (CBALL, 0, 0x3);       //  Seperate values needed for control PATGEN as per Mike Davis - jnn 050316
   evReg.Write (_TSDLY16, 0, 0x00037200);

   //  make CT PATGENs always pass -jnn-
   evReg.Write(FAFMTMDCTA, 0, 0x00300000);
   evReg.Write(FAFMTMDCTB, 0, 0x00300000);
   evReg.Write(FAFMTMDCTC, 0, 0x00300000);
   evReg.Write(FAFMTMDCTD, 0, 0x00300028); // force low to prevent erroneous wfcapture sampling clocks
   evReg.Write(FAPFMCT,    0, 0x000000FF);

   evReg.Write (MKMASK, 0, 0x50505050);  // This write will enable all CT[1..4] fail for PFCNT updates
                                         // Note: Under HFM modes only single edge strobes are allowed. Also no window strobes are allowed.
                                         //       MKMASK is only used by PECHS when operating in HFM modes.
   evReg.Write (PMDP, 0, 0xA00000);  // This write will enable native DVM fail counter for FX2 Patgen. This
                                     // change is required because the FX1-compatible fail counter is
                                     // broken in the FX2 patgen in DVM mode. 12/23/08 HZ
   evReg.Write (CBALL, 0, 0x2);

   ev_SCM_reset ();
   evReg.Write (FCMASKA, 0, ev_conf.GetFCMask (0));
   evReg.Write (TSSOF, 0, 0x1);	//  050314 jnn- write TSSOF = 1 as per Mike Davis

   //pt - is it present on FX1?
   //evReg.Write (FCMASKB, 0, ev_conf.GetFCMask (1));
   // Temporary code - This need to be updated for FX1
   // evReg.Write (FCMASKB, 0, ev_conf.GetFCMask (1));
   // evReg.Write(_PMDGAB, 0, 0xE15422A8);    // reset AB Logging modes to LOGC and SVM.
   //evReg.Write(_PMDGAC, 0, 0xE15422A8);    // reset AB Logging modes to LOGC and SVM.
   if (cxt != NULL) {
      cxt -> SetTestSegmentSetId (-1);	// Reset the software test   context
      cxt -> SetSegmentContextId (-1);	// Reset the software domain context
   }
   /* Reset the cached Source Synchronous clock & data modes.
    * Pass in TRUE or FALSE depending on the cal id. By passing
    * in true (i.e. a pwr down routine is present with a fcal
    * setting), then InitSSCache will reset RTD to the non
    * source sync RTD value.
    */
   ev_conf.InitSSCache(cxt->CurrentFocusCal->GetCalID() != 0);
}//void ev_write_TTSCLR ()

extern int32 global_base_steps;

void tr_system_reset(int32 resource)
{
   TR_DEBUG5(TR_SYSTEM_RESET,BIT_0, 0,
	     "tr_system_reset(0x%X) tpa_cf = %x max pins = %d PinsPerTPA = %d ev_conf = %x",
	     resource, tpa_cf, tpa_cf->max_installed_pins, PinsPerTPA, &ev_conf);

   if (TR_DEBUG(TR_SYSTEM_RESET, BIT_15, 0))   // need a capability to override reset
   {
      TR_DEBUG0(TR_SYSTEM_RESET, BIT_15, 0, "**** SYSTEM RESET NOT EXECUTED ****");
      return;
   }

    if (resource & (INIT_HW)) {
        // Perform two reads from the bus for repower_tester - SPR 108933
        evReg.BusReset();

        // Program the BasePeriod to default value
        float BPer = MIN_BASE_PERIOD + 0.01e-9;
        evWrite (BASE_PER_2, (evTestCh)0, BPer, 0);
        evWrite (BASE_PER, (evTestCh)0, BPer, 0);
        BPer = MIN_BASE_PERIOD;
        evWrite (BASE_PER_2, (evTestCh)0, BPer, 0);
        evWrite (BASE_PER, (evTestCh)0, BPer, 0);

        evReg.Write (CBALL, 0, 0x3);
        evReg.Write (PEPWRCNTL, 0, 0xFFF);
        evReg.Write (_PELVOFF, 0, 0x4000);
        evReg.Write (CBALL, 0, 0x2);

        for (int ii = 0; ii < (MAX_TESTER_PINS / PINS_PER_PE); ii++) {
            if ((ev_ts != NULL) && (ev_ts->UserConfigBds[ii].bd_type == EVb_PECFX) && ((ev_ts->UserConfigBds[ii].status == INSTALLED) || (ev_ts->UserConfigBds[ii].status == AVAILABLE))) {
                char gbuffer[256];
                sprintf (gbuffer, "%c%c", (char)((ev_ts->UserConfigBds[ii].rev >> 8) & 0xFF), (char)(ev_ts->UserConfigBds[ii].rev & 0xFF));
                if ((strcmp(gbuffer,"AA") == 0) && (ev_ts->UserConfigBds[ii].var == 0)) {
                    for (int kk = 0, channel = (ev_ts->UserConfigBds[ii].instance * PINS_PER_PE); kk < PINS_PER_PE; kk = kk + 2) {
                        evReg.Write (_PELVCONF, channel + kk, 0x30000);
                    }
                }
            }
        }

        extern void ev_ReadyCalLoad ();  // Function to load calibration files to TPA server
        // Load cal factors from files into the TPA
        ev_ReadyCalLoad ();
    } // if (resource & (INIT_HW))

   if (resource != 0)
   {
      evReg.Write(SEGEN, 0, 0x1FFFF);	// turn all segment on so to insure they react
      evReg.Write(CBALL, 0, 0x3);
      evReg.Write(SEGID, 0, 0x10);      // assign all boards to first segment
      evReg.Write(CBALL, 0, 0x2);
      evReg.Write(XSEGF, 0, 0x10001);   //  assign all cross segment flags to first segment
      					// need to reset SEGID later .MED. 6-11-05
   }

   if (resource & (INIT_HW | DCV_SS))    // Power Initialize Hardware
   {
      TR_DEBUG0(TR_SYSTEM_RESET,BIT_1,0,"    trSR - HARDWARE INITIALIZE ROUTINE");
      ev_tpa_t_reset();			// reset Trillium Bus

      if (resource & (DCV_SS))    //  Do this reset only for DCV reasons
      {
	 TR_DEBUG0(TR_SYSTEM_RESET,BIT_1,0,"    trSR - DCV HARDWARE INITIALIZE ROUTINE");
	 evReg.Write (RESET, 0, 2);	       //  SCLR
	 evReg.Write (RESET, 0, 1);	       //  PCLR
	 evReg.Write(TSSMODE, 0, 0x00140A8A);  //  restart and busy
      }
      else
      {
	 TR_DEBUG0(TR_SYSTEM_RESET,BIT_1,0,"    trSR - HARDWARE INITIALIZE WITH PURST ROUTINE");

	 evReg.Write(CBALL, 0, 3);

	 ev_init_refclk();                         // Initialize master clock
	 sleep(1);
	 evReg.Write (RESET, 0, 0xE0000000);       //  PLL Reference Clock 1/0 Clear  & PATGEN DLL Reset
	 evReg.Write (RESET, 0, 0x09000000);       //  Bus Interface 50MHz PLL Reset
	 evReg.Write (RESET, 0, 0x10000000);       //  REF25 reset  25mZ sync
	 evReg.Write (DCLCR, 0, 0x0288054E);       //  clear DCL
	 evReg.Write (VXAMSU, 0, 0xC001000A);      //  set Patgen PLL band
	 evReg.Write (_VXAMSU16, 0, 0xC001000A);
	 evReg.Write (PECHIDEL, 0, 0x90);
	 evReg.Write (PECLODEL, 0, 0x80);

	 evReg.Write (CBALL, 0, 2);

	 evReg.Write (RESET, 0, 2);                //  SCLR
	 evReg.Write (RESET, 0, 1);	        //  PCLR
      }

      global_base_steps = -1;	// reset the global_base_steps
      ev_conf.PresetCachedPEDIFF (0);	/* Reset the cached PEDIFF values upon PEC reset */
      /* Reset the cached Source Synchronous clock & data modes.
       * Pass in TRUE or FALSE depending on the cal id. By passing
       * in true (i.e. a pwr down routine is present with a fcal
       * setting), then InitSSCache will reset RTD to the non
       * source sync RTD value.
       */
      ev_conf.InitSSCache(cxt->CurrentFocusCal->GetCalID() != 0);
      ev_conf.ResetDCTestCache (-1);	/* Reset the cached values for DCTest */
      ev_conf.ResetDCRefCache (-1);     /* Reset the cached values for DCRef */
      tpa_dpr->ResetCachedCmpDiffMode (); /* Reset the cached Compare Differential Mode */
      tpa_dpr->ResetCachedTermMode (); /* Reset the cached Compare Differential Mode */
      ev_conf.ResetCachedPEMODE ();	/* Reset the cached values for PEMODE */
      ev_conf.ResetCachedFAFMTMD ();	/* Reset the cached values for FAFMTMD */
      ev_conf.ResetCachedPSeqFAFMTMD ();	/* Reset the PSeq cached values for FAFMTMD */
      ev_conf.PresetCachedPEVTRM (0);	/* Preset the cached values for PEVTRM */
      ev_conf.PresetCachedPEVPUP (0);	/* Preset the cached values for PEVPUP */
      ev_conf.PresetCachedPEVPDN (0);	/* Preset the cached values for PEVPDN */

      // If the tester is still busy after the above TPA reset then do the following.
      if ((evReg.Read(TSSMODE,0) & EVr_AC_BUSY_BIT) & dig_bus_ok())
      {
	 evReg.Write(TSSMODE, 0, 0x00140A8A); // , restart and busy
      }

      ev_write_TTSCLR ();

      // initialize FARMNT Pin Electronics Drive/Compare
      // all Drive and Response Formatters are off by tester reset
      int th_pin_max;
      if (!tpatnt && !second_tpat && (tpa_cf->max_installed_pins > PINS_PER_TPAT))
	 th_pin_max = PINS_PER_TPAT;
      else
	 th_pin_max = tpa_cf->max_installed_pins;

      for (int ii = 0; ii < th_pin_max; ii+=16)
      {
	 evReg.Write(_PSTT4, ii+0,  0x04000000);  //  jnn- Values as per Mike Davis and Joe Anzik and Tim Alton
	 evReg.Write(_PSTT4, ii+4,  0x04400000);  //  jnn- values as per Mike Davis and Joe Anzik and Tim Alton
	 evReg.Write(_PSTT4, ii+8,  0x04800000);  //  jnn- values as per Mike Davis and Joe Anzik and Tim Alton
	 evReg.Write(_PSTT4, ii+12, 0x04C00000);  //  jnn- values as per Mike Davis and Joe Anzik and Tim Alton
	 evReg.Write(_PSTREV4, ii+0,  0x10000000);  //  jnn- values as per Mike Davis and Joe Anzik and Tim Alton
	 evReg.Write(_PSTREV4, ii+4,  0x11000000);  //  jnn- values as per Mike Davis and Joe Anzik and Tim Alton
	 evReg.Write(_PSTREV4, ii+8,  0x12000000);  //  jnn- values as per Mike Davis and Joe Anzik and Tim Alton
	 evReg.Write(_PSTREV4, ii+12, 0x13000000);  //  jnn- values as per Mike Davis and Joe Anzik and Tim Alton
	 //  jnn- As per Mike Bruno - value of 10 written to VXASMU:64
	 evReg.Write(_VXAMSU16, ii+0,  0xC0000000);  //  still need to determine if AllPinWrite will work for these registers
	 evReg.Write(_VXAMSU16, ii+0,  0x0001000A);
	 evReg.Write(VXAMSU,    ii+0,  0xC0000000);
	 evReg.Write(VXAMSU,    ii+0,  0x0001000A);
	 evReg.Write(VXAMSU,    ii+4,  0xC0000000);
	 evReg.Write(VXAMSU,    ii+4,  0x0001000A);
	 evReg.Write(VXAMSU,    ii+8,  0xC0000000);
	 evReg.Write(VXAMSU,    ii+8,  0x0001000A);
	 evReg.Write(VXAMSU,    ii+12, 0xC0000000);
	 evReg.Write(VXAMSU,    ii+12, 0x0001000A);
	 evReg.Write(FAPFMCT,   ii,    0x000000FF);  //  050317 jnn - Mask fails coming from all control PATGENs
      }  //  for (int ii = 0; ii < th_pin_max; ii+=16)

      //  jnn- Initializing cal dacs
      for (int ii = 0; ii < th_pin_max; ii++)
      {
	if (( ev_conf.GetFXBoardChanMap(ii) == EVb_PECHS ) || ( ev_conf.GetFXBoardChanMap(ii) == EVb_PECFX2 )){
	     evReg.Write(PEVTRMOF, ii, 0x0590);
	     evReg.Write(PEVTRMGN, ii, 0xEC80);
	     evReg.Write(PECVHOF, ii,  0x0570);
	     evReg.Write(PECVHGN, ii,  0xE778);
	     evReg.Write(PECVLOF, ii,  0x0570);
	     evReg.Write(PECVLGN, ii,  0xE778);
	     evReg.Write(PEDVHOF, ii,  0x0590);
	     evReg.Write(PEDVHGN, ii,  0xEC80);
	     evReg.Write(PEDVLOF, ii,  0x0590);
	     evReg.Write(PEDVLGN, ii,  0xEC80);
	     evReg.Write(PETCHOF, ii,  0x0174);
	     evReg.Write(PETCHGN, ii,  0xEFFC);
	     evReg.Write(PETCLOF, ii,  0x0514);
	     evReg.Write(PETCLGN, ii,  0xEFFC);
	     evReg.Write(PEISNKOF, ii, 0x07C0);
	     evReg.Write(PEISNKGN, ii, 0x9B24);
	     evReg.Write(PEISRCOF, ii, 0x07C0);
	     evReg.Write(PEISRCGN, ii, 0x9B24);
	     evReg.Write(PEPPCHOF, ii, 0x0304);
	     evReg.Write(PEPPCHGN, ii, 0xF9EC);
	     evReg.Write(PEPPCLOF, ii, 0x0304);
	     evReg.Write(PEPPCLGN, ii, 0xF9EC);
	     evReg.Write(PEPPMUFIOA, ii, 0x1338);
	     evReg.Write(PEPPMUFIGA, ii, 0xCC74);
	     evReg.Write(PEPPMUFIOB, ii, 0x07F0);
	     evReg.Write(PEPPMUFIGB, ii, 0xE308);
	     evReg.Write(PEPPMUFIOC, ii, 0x0B88);
	     evReg.Write(PEPPMUFIGC, ii, 0xDBB8);
	     evReg.Write(PEPPMUFIOD, ii, 0x09FC);
	     evReg.Write(PEPPMUFIGD, ii, 0xDE1C);
	     evReg.Write(PEPPMUFIOE, ii, 0x06E8);
	     evReg.Write(PEPPMUFIGE, ii, 0xDD64);
	     evReg.Write(PEPPMUFVOF, ii, 0x02E4);
	     evReg.Write(PEPPMUFVGN, ii, 0xEEA1);
	     evReg.Write(PEVREFOF, ii, 0x0DC0);
	     evReg.Write(PEVREFGN, ii, 0xE9F4);
	     evReg.Write(PEHVTRMOF, ii, 0x0A2C);
	     evReg.Write(PEHVTRMGN, ii, 0xDA28);
	     evReg.Write(PMUMAXOA, ii, 0x097B);
	     evReg.Write(PMUMAXGA, ii, 0xED04);
	     evReg.Write(PMUMAXOB, ii, 0x097B);
	     evReg.Write(PMUMAXGB, ii, 0xED04);
	     evReg.Write(PMUMAXOC, ii, 0x097B);
	     evReg.Write(PMUMAXGC, ii, 0xED04);
	     evReg.Write(PMUMAXOD, ii, 0x097B);
	     evReg.Write(PMUMAXGD, ii, 0xED04);
	     evReg.Write(PMUMAXOE, ii, 0x097B);
	     evReg.Write(PMUMAXGE, ii, 0xED04);
	     evReg.Write(PMUMAXOV, ii, 0x0307);
	     evReg.Write(PMUMAXGV, ii, 0xF9EC);
	     evReg.Write(PMUMINOA, ii, 0x097B);
	     evReg.Write(PMUMINGA, ii, 0xED04);
	     evReg.Write(PMUMINOB, ii, 0x097B);
	     evReg.Write(PMUMINGB, ii, 0xED04);
	     evReg.Write(PMUMINOC, ii, 0x097B);
	     evReg.Write(PMUMINGC, ii, 0xED04);
	     evReg.Write(PMUMINOD, ii, 0x097B);
	     evReg.Write(PMUMINGD, ii, 0xED04);
	     evReg.Write(PMUMINOE, ii, 0x097B);
	     evReg.Write(PMUMINGE, ii, 0xED04);
	     evReg.Write(PMUMINOV, ii, 0x0307);
	     evReg.Write(PMUMINGV, ii, 0xF9EC);
	     evReg.Write(PEVREFADJ, ii, 0xC0008288);  //this value came from HW dept - SPR124895
	     evReg.Write(PPBUG, ii, 0xC000);//do 8x averaging on the ADC
	 }
	else if ( ev_conf.GetFXBoardChanMap(ii) == EVb_PECFXHV ){
	     evReg.Write(PECVHOF, ii, 0x247B);
	     evReg.Write(PECVHGN, ii, 0xB74D);
	     evReg.Write(PECVHOFB, ii, 0x7FFF);
	     evReg.Write(PECVHGNB, ii, 0x7FFF);
	     evReg.Write(PECVLOF, ii, 0x23D9);
	     evReg.Write(PECVLGN, ii, 0xB774);
	     evReg.Write(PECVLOFB, ii, 0x7FFF);
	     evReg.Write(PECVLGNB, ii, 0x7FFF);
	     evReg.Write(PEDVHOF, ii, 0x20EB);
	     evReg.Write(PEDVHGN, ii, 0xC751);
	     evReg.Write(PEDVLOF, ii, 0x20EB);
	     evReg.Write(PEDVLGN, ii, 0xB88D);
	     evReg.Write(PETCHOF, ii, 0x22CF);
	     evReg.Write(PETCHGN, ii, 0xBE7C);
	     evReg.Write(PETCLOF, ii, 0x1D6E);
	     evReg.Write(PETCLGN, ii, 0xBC31);
	     evReg.Write(PEISNKOF, ii, 0x10C0);
	     evReg.Write(PEISNKGN, ii, 0xBB7F);
	     evReg.Write(PEISRCOF, ii, 0x10C0);
	     evReg.Write(PEISRCGN, ii, 0xCE87);
	     evReg.Write(PEPPCHOF, ii, 0x1D6E);
	     evReg.Write(PEPPCHGN, ii, 0xBB84);
	     evReg.Write(PEPPCLOF, ii, 0x1D6E);
	     evReg.Write(PEPPCLGN, ii, 0xBB84);
	     evReg.Write(PEPPMUFIOA, ii, 0x1EB8);
	     evReg.Write(PEPPMUFIGA, ii, 0xC1E5);
	     evReg.Write(PEPPMUFIOB, ii, 0x15A2);
	     evReg.Write(PEPPMUFIGB, ii, 0xD1CB);
	     evReg.Write(PEPPMUFIOC, ii, 0x15A2);
	     evReg.Write(PEPPMUFIGC, ii, 0xD409);
	     evReg.Write(PEPPMUFIOD, ii, 0x15A2);
	     evReg.Write(PEPPMUFIGD, ii, 0xD212);
	     evReg.Write(PEPPMUFVOF, ii, 0x247B);
	     evReg.Write(PEPPMUFVGN, ii, 0xB856);
	     evReg.Write(PEVREFOFH, ii, 0x1F99);
	     evReg.Write(PEVREFGNH, ii, 0xBE8E);
	     evReg.Write(PEVREFOFL, ii, 0x21DB);
	     evReg.Write(PEVREFGNL, ii, 0xBB5E);
	     evReg.Write(PEISNKPMUC, ii, 0xF300);
	     evReg.Write(PEISNKTRMC, ii, 0xF300);
	     evReg.Write(PEISRCPMUC, ii, 0xF300);
	     evReg.Write(PEISRCTRMC, ii, 0xF300);

	     evReg.Write(PMUMAXOA, ii, 0x7FFF);
	     evReg.Write(PMUMAXGA, ii, 0x7FFF);
	     evReg.Write(PMUMAXOB, ii, 0x7FFF);
	     evReg.Write(PMUMAXGB, ii, 0x7FFF);
	     evReg.Write(PMUMAXOC, ii, 0x7FFF);
	     evReg.Write(PMUMAXGC, ii, 0x7FFF);
	     evReg.Write(PMUMAXOD, ii, 0x7FFF);
	     evReg.Write(PMUMAXGD, ii, 0x7FFF);
	     evReg.Write(PMUMAXOV, ii, 0x7FFF);
	     evReg.Write(PMUMAXGV, ii, 0x7FFF);
	     evReg.Write(PMUMINOA, ii, 0x7FFF);
	     evReg.Write(PMUMINGA, ii, 0x7FFF);
	     evReg.Write(PMUMINOB, ii, 0x7FFF);
	     evReg.Write(PMUMINGB, ii, 0x7FFF);
	     evReg.Write(PMUMINOC, ii, 0x7FFF);
	     evReg.Write(PMUMINGC, ii, 0x7FFF);
	     evReg.Write(PMUMINOD, ii, 0x7FFF);
	     evReg.Write(PMUMINGD, ii, 0x7FFF);
	     evReg.Write(PMUMINOV, ii, 0x7FFF);
	     evReg.Write(PMUMINGV, ii, 0x7FFF);
	     evReg.Write(PMUMINOVB, ii, 0x7FFF);
	     evReg.Write(PMUMINGVB, ii, 0x7FFF);
	     evReg.Write(PMUMAXOVB, ii, 0x7FFF);
	     evReg.Write(PMUMAXGVB, ii, 0x7FFF);
	     evReg.Write(PEVREFADJ, ii, 0xC000828F);  //this value came from HW dept - SPR125072
	 }
	 else {
	     evReg.Write(PEVTRMOF, ii, 0x0CCC);
	     evReg.Write(PEVTRMGN, ii, 0xE665);
	     evReg.Write(PECVHOF, ii, 0x0CCC);
	     evReg.Write(PECVHGN, ii, 0xE665);
	     evReg.Write(PECVLOF, ii, 0x0CCC);
	     evReg.Write(PECVLGN, ii, 0xE665);
	     evReg.Write(PEDVHOF, ii, 0x0CCC);
	     evReg.Write(PEDVHGN, ii, 0xE665);
	     evReg.Write(PEDVLOF, ii, 0x0CCC);
	     evReg.Write(PEDVLGN, ii, 0xE665);
	     evReg.Write(PETCHOF, ii, 0x0CCC);
	     evReg.Write(PETCHGN, ii, 0xE665);
	     evReg.Write(PETCLOF, ii, 0x0CCC);
	     evReg.Write(PETCLGN, ii, 0xE665);
	     evReg.Write(PEISNKOF, ii, 0x0CCC);
	     evReg.Write(PEISNKGN, ii, 0xE665);
	     evReg.Write(PEISRCOF, ii, 0x0CCC);
	     evReg.Write(PEISRCGN, ii, 0xE665);
	     evReg.Write(PEPPCHOF, ii, 0x0CCC);
	     evReg.Write(PEPPCHGN, ii, 0xE665);
	     evReg.Write(PEPPCLOF, ii, 0x0CCC);
	     evReg.Write(PEPPCLGN, ii, 0xE665);
	     evReg.Write(PEPPMUFIOA, ii, 0x0CCC);
	     evReg.Write(PEPPMUFIGA, ii, 0xE665);
	     evReg.Write(PEPPMUFIOB, ii, 0x0CCC);
	     evReg.Write(PEPPMUFIGB, ii, 0xE665);
	     evReg.Write(PEPPMUFIOC, ii, 0x0CCC);
	     evReg.Write(PEPPMUFIGC, ii, 0xE665);
	     evReg.Write(PEPPMUFIOD, ii, 0x0CCC);
	     evReg.Write(PEPPMUFIGD, ii, 0xE665);
	     evReg.Write(PEPPMUFIOE, ii, 0x0CCC);
	     evReg.Write(PEPPMUFIGE, ii, 0xE665);
	     evReg.Write(PEPPMUFVOF, ii, 0x0CCC);
	     evReg.Write(PEPPMUFVGN, ii, 0xE665);
	     evReg.Write(PEVREFOF, ii, 0x0CCC);
	     evReg.Write(PEVREFGN, ii, 0xE665);
	     evReg.Write(PMUMAXOA, ii, 0x0CCC);
	     evReg.Write(PMUMAXGA, ii, 0xE665);
	     evReg.Write(PMUMAXOB, ii, 0x0CCC);
	     evReg.Write(PMUMAXGB, ii, 0xE665);
	     evReg.Write(PMUMAXOC, ii, 0x0CCC);
	     evReg.Write(PMUMAXGC, ii, 0xE665);
	     evReg.Write(PMUMAXOD, ii, 0x0CCC);
	     evReg.Write(PMUMAXGD, ii, 0xE665);
	     evReg.Write(PMUMAXOE, ii, 0x0CCC);
	     evReg.Write(PMUMAXGE, ii, 0xE665);
	     evReg.Write(PMUMAXOV, ii, 0x0CCC);
	     evReg.Write(PMUMAXGV, ii, 0xE665);
	     evReg.Write(PMUMINOA, ii, 0x0CCC);
	     evReg.Write(PMUMINGA, ii, 0xE665);
	     evReg.Write(PMUMINOB, ii, 0x0CCC);
	     evReg.Write(PMUMINGB, ii, 0xE665);
	     evReg.Write(PMUMINOC, ii, 0x0CCC);
	     evReg.Write(PMUMINGC, ii, 0xE665);
	     evReg.Write(PMUMINOD, ii, 0x0CCC);
	     evReg.Write(PMUMINGD, ii, 0xE665);
	     evReg.Write(PMUMINOE, ii, 0x0CCC);
	     evReg.Write(PMUMINGE, ii, 0xE665);
	     evReg.Write(PMUMINOV, ii, 0x0CCC);
	     evReg.Write(PMUMINGV, ii, 0xE665);
	 }

      }  //  for (int ii = 0; ii < th_pin_max; ii++)  //  jnn- Initializing cal dacs

      evReg.Write(CBALL, 0, 3);  //  -jnn-  Turn All Pin back on for the rest of this init code
      evReg.Write(FAFMTMD, 0, 0x00200080);  // reset the 'Force Pass' & 'Response=State' bits

      evReg.Write(FAPFM, 0, 0xFFFFFFFF);    // set fails masked for all pins

      // initialize Local Time Set Memory for LTSA address 0
      evReg.Write(FATSPTR, 0, EVr_FATSPTR_WP | 0x0);
      evReg.Write(FATG1, 0, 0x0);             // 0nS
      evReg.Write(FATG2, 0, 0x0);             // 0nS
      evReg.Write(FATG3, 0, 0x0);             // 0nS
      evReg.Write(FATG4, 0, 0x0);             // 0nS
      evReg.Write(TGD12EV, 0, 0x00A000A0);   // no action, clear marker range, no Extended marker
      evReg.Write(TGD34EV, 0, 0x00A000A0);   // no action, clear marker range, no Extended marker
      evReg.Write(TGR12EV, 0, 0x00A000A0);   // no action, clear marker range, no Extended marker
      evReg.Write(TGR34EV, 0, 0x00A000A0);   // no action, clear marker range, no Extended marker

      evReg.Write(SETUP,   0, 0x00011200);  //set RTD delay to default of 3.2nS.
      //evReg.Write(VXFPSD,  0, 0x00000000); //Need FPSD delay value (depends on RTD value of the channel)?????????(VX6)
      // evReg.Write(PEVCOCA, 0, 0x1E);  //  LTXun24767 -mpb- Update with new default value = 30
      //evReg.Write(PEVCOFA, 0, 0);
      evReg.Write(CBALL, 0, 2);
      evReg.Write (TSDLY, 0, 0x000341A0);  //  Values supplied by Mike Davis - jnn 040916
      evReg.Write (CBALL, 0, 0x3);       //  Seperate values needed for control PATGEN as per Mike Davis - jnn 050316
      evReg.Write (_TSDLY16, 0, 0x00037200);
      evReg.Write (CBALL, 0, 0x2);
//    evReg.Write (_TSDLYAB, 0, 0x2DD64);
      evReg.Write (FCMASKA, 0, ev_conf.GetFCMask (0));
      // evReg.Write (FCMASKB, 0, ev_conf.GetFCMask (1));
      //evReg.Write (ABRATIO, 0, 5);  // AB Divisor ratio.
      evReg.Write (TMCBITS, 0, 0x01000100);     // Clear out TMCBITS
      evR_reset_PWT ();
   }  //if (resource & INIT_HW) Power init HW
   else if (resource & TIMING_SS)
      ev_local_PURST();

   if (cxt == NULL) // no context, then no reset
   {
      return;
   }

   if (resource & (ANALOG_SS | INIT_HW))
   {
       TR_DEBUG0(TR_SYSTEM_RESET, BIT_1, 0, "    trSR - RESETTING ANALOG");
       ev_VI_TM::ResetPowerSupplies(cxt->init_dps_pins);
   }

   if (resource & (TESTHEAD_SS | INIT_HW))  // if resetting testhead
   {
      TR_DEBUG0(TR_SYSTEM_RESET,BIT_1,0,"    trSR - RESETTING TESTHEAD");

      evReg.Write (DCLCR, 0, 0x0288054E);            //  clear DCL
      int th_pin_max;
      // if total pins is GT 256 and TPATNT or second TPAT is not installed, reduce the pins to initialize to 256
      if (!tpatnt && !second_tpat && (tpa_cf->max_installed_pins > PINS_PER_TPAT))
	 th_pin_max = PINS_PER_TPAT;
      else
	 th_pin_max = tpa_cf->max_installed_pins;

      EVe_ClearRunTimeErrorFlags();	// includes EVe_ClearPECInterruptError()
      // EVe_ClearPECInterruptError ();                  // Clear PECHF interrupt bit
      EVe_EnableRunTimeErrorCheck ();             // Enable interrupt checking

      if ((resource & (INIT_HW | DCV_SS)) == 0) {
	 evReg.Write (RESET, 0, 0x1);				// PEIC reset - PCLR
	 ev_delay (10e-3);		// give hardware time to settle
//	 global_base_steps = -1;	// Removed because it causes 20ms hit on first PatSetup - believed to be required only for VX4   .MED. 5/2/2011
	 ev_conf.PresetCachedPEDIFF (0);	/* Reset the cached PEDIFF values upon PEC reset */
      }
      ev_conf.ResetDCTestCache (-1);	/* Reset the cached values for DCTest */
      ev_conf.ResetDCRefCache (-1);     /* Reset the cached values for DCRef */
      tpa_dpr->ResetCachedCmpDiffMode (); /* Reset the cached Compare Differential Mode */
      ev_conf.ResetCachedPEMODE ();	/* Reset the cached values for PEMODE */
      ev_conf.ResetCachedFAFMTMD ();	/* Reset the cached values for FAFMTMD */
      ev_conf.ResetCachedPSeqFAFMTMD ();	/* Reset the PSeq cached values for FAFMTMD */
      ev_conf.PresetCachedPEVTRM (0);	/* Preset the cached values for PEVTRM */
      ev_conf.PresetCachedPEVPUP (0);	/* Preset the cached values for PEVPUP */
      ev_conf.PresetCachedPEVPDN (0);	/* Preset the cached values for PEVPDN */

      // Uninhibit the PPMU measurements on all channels.
      evReg.Write (CBALL,  0, 0x3);
      evReg.Write (PEMINH, 0, 0x10000);
      evReg.Write (CBALL,  0, 0x2);

      /* Since the PECHF reset (above) resets all tester channels, all pin cards, we
       * must move all the tester channels clamp values out to their max values.
       * The order is still very critical, nothing must go between this and the
       * following block.
       */
      for (int ii = 0; ii < th_pin_max; ii++)
      {
         float max_limit = 7.0;
         float min_limit = -2.0;
	 if ( ev_conf.GetFXBoardChanMap(ii) == EVb_PECFXHV ) { max_limit = 20.0; min_limit = -1.5; }
	 if (( ev_conf.GetFXBoardChanMap(ii) == EVb_PECHS ) ||( ev_conf.GetFXBoardChanMap(ii) == EVb_PECFX2 ))
          { max_limit = 13.0;
	    min_limit = -2.25;
	  }

	 evReg.Write(PETCH,ii,reg_info[PETCH].write_cal(PETCH,ii,max_limit,0));
	 evReg.Write(PETCL,ii,reg_info[PETCL].write_cal(PETCL,ii,min_limit,0));
	 evReg.Write (PPBUG, ii, 0x80);//disable sample and hold(PPMU)
      }//for
      if (EV_ValidGroup(cxt->init_dcl_pins)) // if valid DCL relay group
      {
	 /* The three writes above set all the following levels to mid point but
	    the CATCH memory does not reflect it. If these levels are not restored
	    in the order shown below, the Pin Electronics will assert. But if one
	    of the sites is turned off, we will fault when that site is turned back
	    on so we must reset all sites at this point */
	 ev_PackedSiteInfo SaveSites = cxt -> ActiveSites;
	 cxt -> SetActiveSites (cxt -> LoadedSites);
	 evTestChAttr PgidChAttr = ev_conf.GetPinAttr (cxt->init_dcl_pins, cxt -> LoadedSites);

      if (PgidChAttr.IsAttrFlagSet (evAttr_PECFX)) {
	 evTestChAttrFilter fx_filter (evAttr_PECFX);
	 tr_write_b(PEDVL,cxt->init_dcl_pins,reg_info[PEDVL].write_cal(PEDVL,ev_conf.first_board_tch[evAttr_PECFX],0.0,0));  // insure DVL is < DVH
	 tr_write_b(PEDVH,cxt->init_dcl_pins,reg_info[PEDVH].write_cal(PEDVH,ev_conf.first_board_tch[evAttr_PECFX],0.3,0));
	 tr_write_b(PECVH,cxt->init_dcl_pins,reg_info[PECVH].write_cal(PECVH,ev_conf.first_board_tch[evAttr_PECFX],0.5,0));
	 tr_write_b(PECVL,cxt->init_dcl_pins,reg_info[PECVL].write_cal(PECVL,ev_conf.first_board_tch[evAttr_PECFX],0.0,0));
	 tr_write_b(PEVREF,cxt->init_dcl_pins,reg_info[PEVREF].write_cal(PEVREF,ev_conf.first_board_tch[evAttr_PECFX],0.0,0));
	 tr_write_b(PEISNK,cxt->init_dcl_pins,reg_info[PEISNK].write_cal(PEISNK,ev_conf.first_board_tch[evAttr_PECFX],0.0,0));
	 tr_write_b(PEISRC,cxt->init_dcl_pins,reg_info[PEISRC].write_cal(PEISRC,ev_conf.first_board_tch[evAttr_PECFX],0.0,0));
	 tr_write_b(PEPPMUFI,cxt->init_dcl_pins,reg_info[PEPPMUFI].write_cal(PEPPMUFI,ev_conf.first_board_tch[evAttr_PECFX],0.0,0));
	 tr_write_b(PEPPMUFV,cxt->init_dcl_pins,reg_info[PEPPMUFV].write_cal(PEPPMUFV,ev_conf.first_board_tch[evAttr_PECFX],0.0,0));
	 //NOTE:  If you change the value written to PESLEW you need to notify the
	 //       DCV group so timing calibration can be updated to use the same value
	 //tr_write_b(PESLEW,cxt->init_dcl_pins,0xF000);
	 tr_write_b(PPMUCR,cxt->init_dcl_pins,0xA800);  // FVMI
	 tr_write_b(PEPPCH,cxt->init_dcl_pins,reg_info[PEPPCH].write_cal(PEPPCH,ev_conf.first_board_tch[evAttr_PECFX],7.0,0));
	 tr_write_b(PEPPCL,cxt->init_dcl_pins,reg_info[PEPPCL].write_cal(PEPPCL,ev_conf.first_board_tch[evAttr_PECFX],-2.0,0));
	 tr_write_b(PEVTRM,cxt->init_dcl_pins,reg_info[PEVTRM].write_cal(PEVTRM,ev_conf.first_board_tch[evAttr_PECFX],0.0,0));
	 }
     if (PgidChAttr.IsAttrFlagSet (evAttr_PECHV)) {
         evTestChAttrFilter fx_filter (evAttr_PECHV);
	 tr_write_b(PEDVL,cxt->init_dcl_pins,reg_info[PEDVL].write_cal(PEDVL,ev_conf.first_board_tch[evAttr_PECHV],0.0,0));  // insure DVL is < DVH
	 tr_write_b(PEDVH,cxt->init_dcl_pins,reg_info[PEDVH].write_cal(PEDVH,ev_conf.first_board_tch[evAttr_PECHV],1.0,0));
	 tr_write_b(PECVH,cxt->init_dcl_pins,reg_info[PECVH].write_cal(PECVH,ev_conf.first_board_tch[evAttr_PECHV],0.5,0));
	 tr_write_b(PECVL,cxt->init_dcl_pins,reg_info[PECVL].write_cal(PECVL,ev_conf.first_board_tch[evAttr_PECHV],0.0,0));
	 tr_write_b(PEVREF,cxt->init_dcl_pins,reg_info[PEVREF].write_cal(PEVREF,ev_conf.first_board_tch[evAttr_PECHV],0.0,0));
	 tr_write_b(PEISNK,cxt->init_dcl_pins,reg_info[PEISNK].write_cal(PEISNK,ev_conf.first_board_tch[evAttr_PECHV],0.0,0));
	 tr_write_b(PEISRC,cxt->init_dcl_pins,reg_info[PEISRC].write_cal(PEISRC,ev_conf.first_board_tch[evAttr_PECHV],0.0,0));
	 tr_write_b(PEPPMUFI,cxt->init_dcl_pins,reg_info[PEPPMUFI].write_cal(PEPPMUFI,ev_conf.first_board_tch[evAttr_PECHV],0.0,0));
	 tr_write_b(PEPPMUFV,cxt->init_dcl_pins,reg_info[PEPPMUFV].write_cal(PEPPMUFV,ev_conf.first_board_tch[evAttr_PECHV],0.0,0));
	 //NOTE:  If you change the value written to PESLEW you need to notify the
	 //       DCV group so timing calibration can be updated to use the same value
	 //tr_write_b(PESLEW,cxt->init_dcl_pins,0xF000);
	 tr_write_b(PPMUCR,cxt->init_dcl_pins,0xA800);  // FVMI
	 tr_write_b(PEPPCH,cxt->init_dcl_pins,reg_info[PEPPCH].write_cal(PEPPCH,ev_conf.first_board_tch[evAttr_PECHV],20.0,0));
	 tr_write_b(PEPPCL,cxt->init_dcl_pins,reg_info[PEPPCL].write_cal(PEPPCL,ev_conf.first_board_tch[evAttr_PECHV],-1.5,0));
	 tr_write_b(PEVTRM,cxt->init_dcl_pins,reg_info[PEVTRM].write_cal(PEVTRM,ev_conf.first_board_tch[evAttr_PECHV],0.0,0));
	 tr_write_b(DCLCR,cxt->init_dcl_pins, EVr_TERMINTAION_CLAMP_DISABLE);  // FVMI
        }
     if (PgidChAttr.IsAttrFlagSet (evAttr_PECHS)) {
         evTestChAttrFilter fx_filter (evAttr_PECHS);
	 tr_write_b(PEDVL,cxt->init_dcl_pins,reg_info[PEDVL].write_cal(PEDVL,ev_conf.first_board_tch[evAttr_PECHS],0.0,0));  // insure DVL is < DVH, keeping the FX1 values
	 tr_write_b(PEDVH,cxt->init_dcl_pins,reg_info[PEDVH].write_cal(PEDVH,ev_conf.first_board_tch[evAttr_PECHS],0.25,0));  // PECHS hardware does not require it.
	 tr_write_b(PECVH,cxt->init_dcl_pins,reg_info[PECVH].write_cal(PECVH,ev_conf.first_board_tch[evAttr_PECHS],0.5,0));
	 tr_write_b(PECVL,cxt->init_dcl_pins,reg_info[PECVL].write_cal(PECVL,ev_conf.first_board_tch[evAttr_PECHS],0.0,0));
	 tr_write_b(PEVREF,cxt->init_dcl_pins,reg_info[PEVREF].write_cal(PEVREF,ev_conf.first_board_tch[evAttr_PECHS],0.0,0));
	 tr_write_b(PEISNK,cxt->init_dcl_pins,reg_info[PEISNK].write_cal(PEISNK,ev_conf.first_board_tch[evAttr_PECHS],0.0,0));
	 tr_write_b(PEISRC,cxt->init_dcl_pins,reg_info[PEISRC].write_cal(PEISRC,ev_conf.first_board_tch[evAttr_PECHS],0.0,0));
	 tr_write_b(PEPPMUFI,cxt->init_dcl_pins,reg_info[PEPPMUFI].write_cal(PEPPMUFI,ev_conf.first_board_tch[evAttr_PECHS],0.0,0));
	 tr_write_b(PEPPMUFV,cxt->init_dcl_pins,reg_info[PEPPMUFV].write_cal(PEPPMUFV,ev_conf.first_board_tch[evAttr_PECHS],0.0,0));
	 //NOTE:  If you change the value written to PESLEW you need to notify the
	 //       DCV group so timing calibration can be updated to use the same value
	 //tr_write_b(PESLEW,cxt->init_dcl_pins,0xF000);
	 tr_write_b(PPMUCR,cxt->init_dcl_pins,0xA800);  // FVMI
	 tr_write_b(PEPPCH,cxt->init_dcl_pins,reg_info[PEPPCH].write_cal(PEPPCH,ev_conf.first_board_tch[evAttr_PECHS],13.25,0));
	 tr_write_b(PEPPCL,cxt->init_dcl_pins,reg_info[PEPPCL].write_cal(PEPPCL,ev_conf.first_board_tch[evAttr_PECHS],-2.25,0));
	 tr_write_b(PEVTRM,cxt->init_dcl_pins,reg_info[PEVTRM].write_cal(PEVTRM,ev_conf.first_board_tch[evAttr_PECHS],0.0,0));
	 tr_write_b(PEHVTRM,cxt->init_dcl_pins,reg_info[PEHVTRM].write_cal(PEHVTRM,ev_conf.first_board_tch[evAttr_PECHS],0.0,0));
        }
     if (PgidChAttr.IsAttrFlagSet (evAttr_PECHD)) {
         evTestChAttrFilter fx_filter (evAttr_PECHD);
	 tr_write_b(PEDVL,cxt->init_dcl_pins,reg_info[PEDVL].write_cal(PEDVL,ev_conf.first_board_tch[evAttr_PECHD],0.0,0));   // insure DVL is < DVH, keeping the FX1 values
	 tr_write_b(PEDVH,cxt->init_dcl_pins,reg_info[PEDVH].write_cal(PEDVH,ev_conf.first_board_tch[evAttr_PECHD],0.25,0));   // PECHS hardware does not require it.
	 tr_write_b(PECVH,cxt->init_dcl_pins,reg_info[PECVH].write_cal(PECVH,ev_conf.first_board_tch[evAttr_PECHD],0.5,0));
	 tr_write_b(PECVL,cxt->init_dcl_pins,reg_info[PECVL].write_cal(PECVL,ev_conf.first_board_tch[evAttr_PECHD],0.0,0));
	 tr_write_b(PEVREF,cxt->init_dcl_pins,reg_info[PEVREF].write_cal(PEVREF,ev_conf.first_board_tch[evAttr_PECHD],0.0,0));
	 tr_write_b(PEISNK,cxt->init_dcl_pins,reg_info[PEISNK].write_cal(PEISNK,ev_conf.first_board_tch[evAttr_PECHD],0.0,0));
	 tr_write_b(PEISRC,cxt->init_dcl_pins,reg_info[PEISRC].write_cal(PEISRC,ev_conf.first_board_tch[evAttr_PECHD],0.0,0));
	 tr_write_b(PEPPMUFI,cxt->init_dcl_pins,reg_info[PEPPMUFI].write_cal(PEPPMUFI,ev_conf.first_board_tch[evAttr_PECHD],0.0,0));
	 tr_write_b(PEPPMUFV,cxt->init_dcl_pins,reg_info[PEPPMUFV].write_cal(PEPPMUFV,ev_conf.first_board_tch[evAttr_PECHD],0.0,0));
	 //NOTE:  If you change the value written to PESLEW you need to notify the
	 //       DCV group so timing calibration can be updated to use the same value
	 //tr_write_b(PESLEW,cxt->init_dcl_pins,0xF000);
	 tr_write_b(PPMUCR,cxt->init_dcl_pins,0xA800);  // Turn off the termination clamps
	 tr_write_b(PEPPCH,cxt->init_dcl_pins,reg_info[PEPPCH].write_cal(PEPPCH,ev_conf.first_board_tch[evAttr_PECHD],13.25,0));
	 tr_write_b(PEPPCL,cxt->init_dcl_pins,reg_info[PEPPCL].write_cal(PEPPCL,ev_conf.first_board_tch[evAttr_PECHD],-2.25,0));
	 tr_write_b(PEVTRM,cxt->init_dcl_pins,reg_info[PEVTRM].write_cal(PEVTRM,ev_conf.first_board_tch[evAttr_PECHD],0.0,0));
	 tr_write_b(PEHVTRM,cxt->init_dcl_pins,reg_info[PEHVTRM].write_cal(PEHVTRM,ev_conf.first_board_tch[evAttr_PECHD],0.0,0));
        }

      cxt -> SetActiveSites (SaveSites);
      }//if valid DCL relay group
      else for (int ii = 0; ii < th_pin_max; ii++)
      {
	if ( ev_conf.GetFXBoardChanMap(ii) == EVb_PECFX ){
	 evReg.Write(PEDVL,ii,reg_info[PEDVL].write_cal(PEDVL,ii,0.0,0));
	 evReg.Write(PEDVH,ii,reg_info[PEDVH].write_cal(PEDVH,ii,0.3,0));
	 evReg.Write(PECVH,ii,reg_info[PECVH].write_cal(PECVH,ii,0.5,0));
	 evReg.Write(PECVL,ii,reg_info[PECVL].write_cal(PECVL,ii,0.0,0));
	 evReg.Write(PEVREF,ii,reg_info[PEVREF].write_cal(PEVREF,ii,0.0,0));
	 evReg.Write(PEISNK,ii,reg_info[PEISNK].write_cal(PEISNK,ii,0.0,0));
	 evReg.Write(PEISRC,ii,reg_info[PEISRC].write_cal(PEISRC,ii,0.0,0));
	 evReg.Write(PEPPMUFI,ii,reg_info[PEPPMUFI].write_cal(PEPPMUFI,ii,0.0,0));
	 evReg.Write(PEPPMUFV,ii,reg_info[PEPPMUFV].write_cal(PEPPMUFV,ii,0.0,0));
	 //NOTE:  If you change the value written to PESLEW you need to notify the
	 //       DCV group so timing calibration can be updated to use the same value
	 //evReg.Write(PESLEW,ii,0xF000);
	 evReg.Write(PPMUCR,ii,0xA800);
	 evReg.Write(PEPPCH,ii,reg_info[PEPPCH].write_cal(PEPPCH,ii,7.0,0));
	 evReg.Write(PEPPCL,ii,reg_info[PEPPCL].write_cal(PEPPCL,ii,-2.0,0));
	 evReg.Write(PEVTRM,ii,reg_info[PEVTRM].write_cal(PEVTRM,ii,0.0,0));
	}
	else if ( ev_conf.GetFXBoardChanMap(ii) == EVb_PECFXHV ){
	 evReg.Write(PEDVL,ii,reg_info[PEDVL].write_cal(PEDVL,ii,0.0,0));
	 evReg.Write(PEDVH,ii,reg_info[PEDVH].write_cal(PEDVH,ii,1.0,0));
	 evReg.Write(PECVH,ii,reg_info[PECVH].write_cal(PECVH,ii,0.5,0));
	 evReg.Write(PECVL,ii,reg_info[PECVL].write_cal(PECVL,ii,0.0,0));
	 evReg.Write(PEVREF,ii,reg_info[PEVREF].write_cal(PEVREF,ii,0.0,0));
	 evReg.Write(PEISNK,ii,reg_info[PEISNK].write_cal(PEISNK,ii,0.0,0));
	 evReg.Write(PEISRC,ii,reg_info[PEISRC].write_cal(PEISRC,ii,0.0,0));
	 evReg.Write(PEPPMUFI,ii,reg_info[PEPPMUFI].write_cal(PEPPMUFI,ii,0.0,0));
	 evReg.Write(PEPPMUFV,ii,reg_info[PEPPMUFV].write_cal(PEPPMUFV,ii,0.0,0));
	 //NOTE:  If you change the value written to PESLEW you need to notify the
	 //       DCV group so timing calibration can be updated to use the same value
	 //evReg.Write(PESLEW,ii,0xF000);
	 evReg.Write(PPMUCR,ii,0xA800);
	 evReg.Write(PEPPCH,ii,reg_info[PEPPCH].write_cal(PEPPCH,ii,20.0,0));
	 evReg.Write(PEPPCL,ii,reg_info[PEPPCL].write_cal(PEPPCL,ii,-1.5,0));
	 evReg.Write(PEVTRM,ii,reg_info[PEVTRM].write_cal(PEVTRM,ii,0.0,0));
         //SPR 128449 - Change tr_write_b to evReg.Write
         evReg.Write(DCLCR,ii,EVr_TERMINTAION_CLAMP_DISABLE); // Turn off the termination clamps
	}

	else if (( ev_conf.GetFXBoardChanMap(ii) == EVb_PECHS ) || ( ev_conf.GetFXBoardChanMap(ii) == EVb_PECFX2 )){
	 evReg.Write(PEDVL,ii,reg_info[PEDVL].write_cal(PEDVL,ii,0.0,0));
	 evReg.Write(PEDVH,ii,reg_info[PEDVH].write_cal(PEDVH,ii,0.25,0));
	 evReg.Write(PECVH,ii,reg_info[PECVH].write_cal(PECVH,ii,0.5,0));
	 evReg.Write(PECVL,ii,reg_info[PECVL].write_cal(PECVL,ii,0.0,0));
	 evReg.Write(PEVREF,ii,reg_info[PEVREF].write_cal(PEVREF,ii,0.0,0));
	 evReg.Write(PEISNK,ii,reg_info[PEISNK].write_cal(PEISNK,ii,0.0,0));
	 evReg.Write(PEISRC,ii,reg_info[PEISRC].write_cal(PEISRC,ii,0.0,0));
	 evReg.Write(PEPPMUFI,ii,reg_info[PEPPMUFI].write_cal(PEPPMUFI,ii,0.0,0));
	 evReg.Write(PEPPMUFV,ii,reg_info[PEPPMUFV].write_cal(PEPPMUFV,ii,0.0,0));
	 //NOTE:  If you change the value written to PESLEW you need to notify the
	 //       DCV group so timing calibration can be updated to use the same value
	 //evReg.Write(PESLEW,ii,0xF000);
	 evReg.Write(PPMUCR,ii,0xA800);
	 evReg.Write(PEPPCH,ii,reg_info[PEPPCH].write_cal(PEPPCH,ii,13.25,0));
	 evReg.Write(PEPPCL,ii,reg_info[PEPPCL].write_cal(PEPPCL,ii,-2.25,0));
	 evReg.Write(PEVTRM,ii,reg_info[PEVTRM].write_cal(PEVTRM,ii,0.0,0));
	 evReg.Write(PEHVTRM,ii,reg_info[PEHVTRM].write_cal(PEHVTRM,ii,0.0,0));
	}
      }//else for

      for (int jj = 0; jj < th_pin_max; jj++){
	 evReg.Write(PERLY,jj,0xAA);   // PPMU, Bus, Meas and  DCL relays
      }

      evReg.Write(CBALL, 0, 3);
      evReg.Write(FAFMTMD, 0, EVr_LS_ON_BITS | EVr_LS_HI_BITS);
      evReg.Write(FAFMTMD, 0, EVr_LS_OFF_BITS | EVr_LS_LO_BITS);
      // Temporary code - This need to be updated for FX1
      // evReg.Write(PETMUCH, 0, 0x24);
      //evReg.Write(PESSCTL, 0, 0xAAAA);  //  jnn - reset Source Sync settings
      evReg.Write(CBALL, 0, 2);

      ev_PPMU_Cache_Reset();
   }//if resetting testhead

   if (resource & (TIMING_SS | INIT_HW))
   {
      TR_DEBUG0(TR_SYSTEM_RESET,BIT_1, 0,"    trSR - RESETTING TIMING");

      ev_tpa_t_reset();			/* reset Trillium Bus */
      ev_write_TTSCLR ();

      // For VX6 diagnostis purposes
      // initialize Local Time Set Memory for LTSA address 0
      evReg.Write(CBALL, 0, 3);
      evReg.Write(FATSPTR, 0, EVr_FATSPTR_WP | 0x0);
      evReg.Write(FATG1, 0, 0x0);             // 0nS
      evReg.Write(FATG2, 0, 0x0);             // 0nS
      evReg.Write(FATG3, 0, 0x0);             // 0nS
      evReg.Write(FATG4, 0, 0x0);             // 0nS

      evReg.Write(TGD12EV, 0, 0x00A000A0);   // no action, clear marker range, no Extended marker
      evReg.Write(TGD34EV, 0, 0x00A000A0);   // no action, clear marker range, no Extended marker
      evReg.Write(TGR12EV, 0, 0x00A000A0);   // no action, clear marker range, no Extended marker
      evReg.Write(TGR34EV, 0, 0x00A000A0);   // no action, clear marker range, no Extended marker

      evReg.Write(MSFMM, 0, 0x37C7F0F7);    // MSD marker masks
      evReg.Write(CBALL, 0, 2);
      // Set EXECMODE to SVM after test.
      evReg.Write(EXECMODE, 0, EVr_EXECMD_WP | 0x20000);

      evReg.Write(PMDG, 0, 0x02300);               //Reset log select bits to log D
      // Temporary code - This need to be updated for FX1
      // evReg.Write(_PMDGAB, 0, 0x2200);    // reset AB Logging modes to LOGC.
      // evReg.Write(_PMDGAC, 0, 0x2200);    // reset AB Logging modes to LOGC.
      evReg.Write(CBALL, 0, 3);
      evReg.Write(FAPFM, 0, 0xFFFFFFFF);       // set fails masked for all pins
      evReg.Write(FAFMTMD, 0, 0x0);            //Tester normal mode
      evReg.Write(PMDG, 0, 0xA0);              //Select single vector, disable stop on fail count, reset
      // Temporary code - This need to be updated for FX1
      // evReg.Write(_PMDGAB, 0, 0xA0);
      //evReg.Write(_PMDGAC, 0, 0xA0);
      //evReg.Write(PETRFCA, 0, 0x0d);  // jnn - Set delay value for TGEN ref as per Wai-kong Chen = 13
      //evReg.Write(PEPRFCA, 0, 0x1C);  // jnn - Set delay value for Peti ref as per Wai-kong Chen = 28
      evReg.Write(CBALL, 0, 2);
      evReg.Write(TSSMODE, 0,  0x200);         // disable Stop On FailCount Mode
      ev_reset_cached_pseq_ss_ids ();	// reset the cached ss ids of the PatternSequence
      if (EVt_DPR_NAME != NULL)
	 EVt_DPR_NAME->ExecComm.Reset ();
   }  //TIMING_SS | INIT_HW

   int32 dest_addr = 0, mem_max = 0, t_pin_max;

   if (tpatnt || second_tpat) t_pin_max = PINS_PER_TPAT * 2; else t_pin_max = PINS_PER_TPAT;
   TR_DEBUG2(TR_SYSTEM_RESET,BIT_1, 0, "    trSR - taptnt = %d, second_tpat = %d", tpatnt, second_tpat);

   if (resource & (CPM_MEM | DCV_SS))	//reset CPM memory
   {
      mem_max = EVs_MEM_SIZE(ev_conf.GetMaxCPM());
      TR_DEBUG1(TR_SYSTEM_RESET,BIT_1, 0, "    trSR - RESETTING CPM vectors 0 to %d", mem_max - 1);
      ev_tpa_t_set_exec(TRUE);		// enable execute bit
      // Under simulation there is no need to waste time in clearing the
      // individual vector for all pins. Instead clear them all together.
     if (tr_sp->hwp_to_hw == 0)
      memset ((void *)(registerbuf.get_tester_mem()->cpm_vec), 0, sizeof (registerbuf.get_tester_mem()->cpm_vec));
     else {
      // clear instructions
      evReg.Write(IGSTART, 0, 0);
      tr_all_reg_write_same_data(IGINS, 0, mem_max, 0);		// write all IGINS registers

      evReg.Write(IGSTART, 0, 0);
      tr_all_reg_write_same_data(IGDAT, 0, mem_max, 0);		// write all IGDAT registers

      // clear CPM Control Memory
      evReg.Write(CPMPTR, 0, 0);
      tr_all_reg_write_same_data(DPACM, 0, mem_max, 0);		// write all DPACM registers

      int ii;
      int32 t_pin;
      for (t_pin = 0; t_pin < t_pin_max; t_pin += PINS_PER_TPAT)
      {
	 TR_DEBUG1(TR_SYSTEM_RESET,BIT_1, 0, "    trSR - Clearing CPM - t_pin = %d", t_pin);
	 EVr_PT_CALC_ADDR(dest_addr, FACPM, t_pin);
	 evReg.Write(FACPMA, t_pin, 0);
	 evReg.Write(CBALL, 0, 3);                     // set all_pin write

	 for (ii = 0; ii < mem_max; ii++)
	    EVr_PT_WRITE(FACPM, t_pin, dest_addr, 0x0);   // clear memory to zero
	 evReg.Write(CBALL, 0, 2);                     // reset all_pin write
      }

      evReg.Write(CPMPTR, 0, 0);                      // Set address for autoincrement
      for (ii = 0; ii < mem_max; ii++) evReg.Write(TSCLTSA, 0, 0);

      evReg.Write(CPMPTR, 0, 0);// Set address for autoincrement
      /* Need to update for FX1 tester */
      //  for (ii = 0; ii < mem_max; ii++) evReg.Write(CPSYNC, 0, 0);

      // CTCCON is not GLOBAL, it is a PECVX register
      evReg.Write(CBALL, 0, 3);                     // set all_pin write
      evReg.Write(CPMPTR, 0, 0);                      // Set address for autoincrement
      for (ii = 0; ii < mem_max; ii++) evReg.Write(CTCCON, 0, 0);
      evReg.Write(CBALL, 0, 2);                     // reset all_pin write

      evReg.Write(CPMPTR_APG, 0, 0);                      // Set address for autoincrement
      for (ii = 0; ii < mem_max; ii++) evReg.Write(APGINS, 0, 0);

      evReg.Write(CPMPTR, 0, 0);                      // Set address for autoincrement
      /* Need to update for FX1 tester */
      // for (ii = 0; ii < mem_max; ii++) evReg.Write(CPACBS0, 0, 0);

      evReg.Write(CPMPTR, 0, 0);                      // Set address for autoincrement
      /* Need to update for FX1 tester */
      // for (ii = 0; ii < mem_max; ii++) evReg.Write(CPACBS1, 0, 0);

      evReg.Write(CPMPTR, 0, 0);                      // Set address for autoincrement
      /* Need to update for FX1 tester */
      // for (ii = 0; ii < mem_max; ii++) evReg.Write(CPACBS2, 0, 0);
      }
      ev_tpa_t_set_exec(FALSE);		// disable execute bit
      evR_reset_PWT ();
   }  //CPM_MEM

   if (resource & DPM_MEM)   //reset DPM memory
   {
      mem_max = EVs_MEM_SIZE(ev_conf.GetMaxDPM());
      TR_DEBUG1(TR_SYSTEM_RESET,BIT_1, 0, "    trSR - RESETTING DPM vectors 0 to %d", mem_max - 1);
      ev_tpa_t_set_exec(TRUE);		// enable execute bit
      // Under simulation there is no need to waste time in clearing the
      // individual vector for all pins. Instead clear them all together.
     if (tr_sp->hwp_to_hw == 0)
      memset ((void *)(registerbuf.get_tester_mem()->dpm_vec), 0, sizeof (registerbuf.get_tester_mem()->dpm_vec));
     else {
      //  do not use tr_all_reg_write_same_data() for global VX6 registers - it uses AllPinWrite
      int dpm_addr = 0;
      int ii;

      evReg.Write (DPASTR, 0, dpm_addr);
      EVr_PT_CALC_ADDR(dest_addr, SQSO, 0);
      for (ii = 0; ii < mem_max/4; ii++)
	 EVr_PT_WRITE(SQSO, 0, dest_addr, 0x0);

      evReg.Write (DPASTR, 0, dpm_addr);
      EVr_PT_CALC_ADDR(dest_addr, SQSA, 0);
      for (ii = 0; ii < mem_max/4; ii++)
	 EVr_PT_WRITE(SQSA, 0, dest_addr, 0x0);

      evReg.Write (DPASTR, 0, dpm_addr);
      EVr_PT_CALC_ADDR(dest_addr, SQCN, 0);
      for (ii = 0; ii < mem_max/4; ii++)
	 EVr_PT_WRITE(SQCN, 0, dest_addr, 0x0);

      evReg.Write (DPASTR, 0, dpm_addr);
      EVr_PT_CALC_ADDR(dest_addr, DPAIM0, 0);
      for (ii = 0; ii < mem_max/4; ii++)
	 EVr_PT_WRITE(DPAIM0, 0, dest_addr, 0x0);

      evReg.Write (DPASTR, 0, dpm_addr);
      EVr_PT_CALC_ADDR(dest_addr, DPAIM1, 0);
      for (ii = 0; ii < mem_max/4; ii++)
	 EVr_PT_WRITE(DPAIM1, 0, dest_addr, 0x0);

      // clear DPM Scope Sync LSTA Memory 1
      evReg.Write(TSDPSTR,0,0);
      /* Need to update for FX1 tester */
      //  EVr_PT_CALC_ADDR(dest_addr, TSDSCSN, 0);
      //  for (ii = 0; ii < mem_max/4; ii++)
      //    EVr_PT_WRITE(TSDSCSN, 0, dest_addr, 0x0);

      int DPACB0_addr = 0;
      evReg.Write (DPASTR, 0, dpm_addr);
      /* Need to update for FX1 tester */
      //   EVr_PT_CALC_ADDR(DPACB0_addr, DPACB0, 0);
      //  for (ii = 0; ii < mem_max/4; ii++)
      //   EVr_PT_WRITE(DPACB0, 0, DPACB0_addr, 0x0);

      int DPACB1_addr = 0;
      evReg.Write (DPASTR, 0, dpm_addr);
      /* Need to update for FX1 tester */
      //  EVr_PT_CALC_ADDR(DPACB1_addr, DPACB1, 0);
      //   for (ii = 0; ii < mem_max/4; ii++)
      //   EVr_PT_WRITE(DPACB1, 0, DPACB1_addr, 0x0);

      int DPACB2_addr = 0;
      evReg.Write (DPASTR, 0, dpm_addr);
      /* Need to update for FX1 tester */
      //  EVr_PT_CALC_ADDR(DPACB2_addr, DPACB2, 0);
      //  for (ii = 0; ii < mem_max/4; ii++)
      //   EVr_PT_WRITE(DPACB2, 0, DPACB2_addr, 0x0);
     }
      ev_tpa_t_set_exec(FALSE);		// disable execute bit
   }  //DPM_MEM

   if (resource & RESET_PWT)    // Initialize PWT Only
   {
      TR_DEBUG0(TR_SYSTEM_RESET,BIT_1,0,"    trSR - RESET PWT");
      evR_reset_PWT ();
   }

   if ((tr_sp->hwp_to_hw == 0) && (evR_PWT_reset_done == FALSE)) {
      evR_reset_PWT ();
      evR_PWT_reset_done = TRUE;
   }
   int num_collision = HWBusSemaphore::GetCounter();
   if (num_collision > 0) {
     if (TR_DEBUG(TR_SYSTEM_RESET, BIT_16, 0))
       fprintf(stdout, "Number of times TPA had to wait for bus semaphore : %d\n", num_collision);
     HWBusSemaphore::Reset();
   }

   TR_DEBUG0(TR_SYSTEM_RESET,BIT_0,0,"tr_system_reset complete");
}//void tr_system_reset(int32 resource)
