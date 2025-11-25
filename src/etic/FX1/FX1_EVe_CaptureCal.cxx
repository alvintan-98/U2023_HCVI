/****************************************************************************
  
   Created:   Dinesh Kumar
   
   Module:   FX1_EVe_CaptureCal.cxx

   Description:

   History:   03/16/2005 - Ravi Kant Cherukupalli - Ported the etic to FX1.
    
******************************************************************************/
#include <etic/EVe_CaptureCal.hxx>

#if defined(TPA)
#include <wf_capture.h>
#include <reg_exceptions.h>


const double EVr_SETUP_RTD_LSB = 19.53125e-12;
const double EVr_WFCP_PHASE_DELAY = EVr_DNT_MARKER_LSB;

static boolean ExecPat (int t_pin);


struct evW_register_storage_t evC_CCal_globals[] = {
    { TSSMODE },
    { CPATM1 },
    { CPAFTC },
    { CPASOC },
    { CPAFTA }
};

struct evW_register_storage_t evC_CCal_pins[] = {
    { SETUP },
    { PECVL }
};

struct evW_register_storage_t evC_CCal_pinsPMDG[] = {
    { PMDG }  // help - need to add second struct to make run time decision base on PATIQ variable
};


struct evW_register_storage_t evC_CaptureInit_globals[] = {
    { TSSMODE },
    { CPATM1 },
    { CPAFTC },
    { CPASOC },
    { CPAFTA },
    { PMDG }
};

int start_index = 0;

static tr_float_t evW_read_float(reg_names reg, int32 t_pin)
{
    int32 bin_value = evReg.Read (reg, t_pin);
    tr_float_t val = reg_info[reg].read_cal (reg, t_pin, bin_value, 0);
    return val;
}

void evW_SaveRestore (boolean Save, struct evW_register_storage_t * regs, int t_pin, int num_elems)
{
    if (Save == TRUE) {
        for (int ii = 0; ii < num_elems; ii++)
            regs[ii].value = evReg.Read (regs[ii].reg, t_pin);
    }
    else {
        for (int ii = 0; ii < num_elems; ii++) {
            int32 value = regs[ii].value | reg_info[regs[ii].reg].wp_bits;
            evReg.Write (regs[ii].reg, t_pin, value);
        }
    }
}

/* Program timeset0 & timeset1 for channel D on Control PATI (used as waveform capture clock) */
void evW_SetupCapture()
{
    /* All Pin Write ON */
    evReg.Write (CBALL, 0, 0x3);

    /* Program timeset 0 */
    evReg.Write (TSPTRCTD, 0, 0x80);

    /* Program TG1 to fire DR_LOW at 0s */
    evReg.Write (TGD1CTD, 0, 0);
    evReg.Write (TGD2CTD, 0, 0);
    evReg.Write (TGD3CTD, 0, 0);
    evReg.Write (TGD4CTD, 0, 0);

    evReg.Write (TGD12EVCTD, 0, 0x00A000A2);
    evReg.Write (TGD34EVCTD, 0, 0x00A000A0);

    /* Program timeset 1 */
    evReg.Write (TSPTRCTD, 0, 0x81);

    /* Program DUAL CLOCK i.e HIGH at 0s, LOW at 1.25ns, HIGH at 2.5ns, LOW at 3.75ns*/

    evReg.Write (TGD1CTD, 0, 0x0);   
    evReg.Write (TGD2CTD, 0, 0x40);
    evReg.Write (TGD3CTD, 0, 0x80);
    evReg.Write (TGD4CTD, 0, 0xC0);

    evReg.Write (TGD12EVCTD, 0, 0x00A200A3);
    evReg.Write (TGD34EVCTD, 0, 0x00A200A3);

    /* All Pin Write OFF */
    evReg.Write (CBALL, 0, 0x2);
}

/* Set the delay based on resolution and current pass.*/
void evW_SetupCaptureForNewPass(double delay)
{
    int32 binary_val = (int32) (delay * ev_conf.GetMarkerMulti ());

    /* All Pin Write ON */
    evReg.Write (CBALL, 0, 0x3);
    
    evReg.Write (FAFMTMDCTD, 0, 0x20);         // enable the wfc clk output of the CT 
    evReg.Write (WFCPSYNC, 0, 0xC);            // causes resync of wfcapture clock in the CH PATGENS (this is part 
                                               // of the hardware BIBB solution to the PATGEN-00 capture bug)
    ev_delay (20e-6);                          // delay for the BIBB to do its task

    /* Program timeset 1 */
    evReg.Write (TSPTRCTD, 0, 0x81);
    
    /* Program delay for the DUAL CLOCK i.e HIGH at 0s + delay , LOW at 1.25ns + delay , HIGH at 2.5ns + delay, LOW at 3.75ns + delay*/
    
    evReg.Write (TGD1CTD, 0, 0x0  + binary_val);   
    evReg.Write (TGD2CTD, 0, 0x40 + binary_val);
    evReg.Write (TGD3CTD, 0, 0x80 + binary_val);
    evReg.Write (TGD4CTD, 0, 0xC0 + binary_val);

    /* All Pin Write OFF */
    evReg.Write (CBALL, 0, 0x2);
}

static double FixPattern ()
{
    const int TSET = 7;                                // Use this timeset location
    int32 sqst = evReg.Read (SQST, 0);                 // find current sequence table location
    evReg.Write (DPASTR, 0, sqst);                     // set sequence table pointer to current location
    int32 sqcn = evReg.Read (SQCN, 0);                 // read current pattern start
    int32 current_addr = sqcn & 0xFFFF;
    int32 new_addr = current_addr - 1;                 // set new pattern start 1 location earlier
    if (current_addr > 0) {
    	evReg.Write (CPMPTR, 0, current_addr);         // set CPM pointer to new pattern start location
	int32 PLTSA = evReg.Read (TSCLTSA, 0);         // read current period pointer address
	int32 PerLTS = (PLTSA >> 24) & 0x3F;           // set period pointer to current address
	evReg.Write (TSPERIOD_PTR, 0, PerLTS);
	double ret = tr_read_f (TSPERIOD, 0) * 2;      // calculate measurement offset caused by these 2 new cycles
	evReg.Write (DPASTR, 0, sqst);                 // set sequence table pointer (didn't we already do this?)
    	evReg.Write (SQCN, 0, (sqcn & 0xFFFF0000) | new_addr); // We're going to prepend a single vector
    	evReg.Write (IGSTART, 0, new_addr);             // set the microcode for the new vector
    	evReg.Write (IGINS, 0, 8);			// RPT
    	evReg.Write (IGDAT, 0, 258);			// want two cycles over CPAFTC point of 257 (257 & 258)
    	evReg.Write (CPMPTR, 0, new_addr);		// Period LTSA
	evReg.Write (TSCLTSA, 0, PLTSA);                

        // next 2 lines do not use all pin write because it is broken on HD cards
        evWrite (CPMPTR, cxt->init_dcl_pins, new_addr); // write CPM pointer to new vector location
        evWrite (FACPM, cxt->init_dcl_pins, ((TSET << 16)| TSET)); // select timeset on all channels
  	evWrite (FATSPTR, cxt->init_dcl_pins, EVr_FATSPTR_WP | TSET);// set timeset pointer to new timeset location
        // create new timeset at timeset location
        { // HD 32 mode Channels
            evTestChAttrFilter FX_Filter (evAttr_MD32CH, evAttrFilterMatchesAny); // Set filter to match 32 pin mode channels
            evWrite (FATG1_ON_L, cxt->init_dcl_pins, 0x400);		/* ON and Low @ 8nS (0x400 is 20ns for FX1) */
            evWrite (FATG2_DNOA, cxt->init_dcl_pins, 0x100);		/* 16 channel mode */ 
            evWrite (FATG3_DNOA, cxt->init_dcl_pins, 0x100);
            evWrite (FATG2_RNOA, cxt->init_dcl_pins, 0x100);
        }
        { // Non-HD Channels
            evTestChAttrFilter FX_Filter (evAttr_MD32CH, evAttrFilterMatchesNone); // Set filter to match non-32 pin mode channels
            evWrite (FATG1_ON_L, cxt->init_dcl_pins, 0x400);		/* ON and Low @ 8nS (0x400 is 20ns for FX1) */
            evWrite (FATG2_DNOA, cxt->init_dcl_pins, 0x100);		/* 16 channel mode */ 
            evWrite (FATG2_RNOA, cxt->init_dcl_pins, 0x100);             /* NoActions for the other three */
            evWrite (FATG3_DNOA, cxt->init_dcl_pins, 0x100);
            evWrite (FATG3_RNOA, cxt->init_dcl_pins, 0x100);
            evWrite (FATG4_DNOA, cxt->init_dcl_pins, 0x100);
            evWrite (FATG4_RNOA, cxt->init_dcl_pins, 0x100);
        }

	start_index = (int)((double)(ret / 2) / (ev_conf.GetBasePeriod () * WFC_NUM_TICKS));
	return ret;
    }
    return 0.0;
}

static void UnFixPattern (double val)
{
    if (val > 1e-9) {
	int32 sqst = evReg.Read (SQST, 0);
	evReg.Write (DPASTR, 0, sqst);
	int32 sqcn = evReg.Read (SQCN, 0);
        int32 old_addr = (sqcn & 0xFFFF) + 1;
	evReg.Write (SQCN, 0, (sqcn & 0xFFFF0000) | old_addr);
    }
}

static void TurnOffBits (int t_pin) {          /* Setup the tester channel in non waveform capture mode (normal mode) */
    
    TR_DEBUG1 (WF_CAPTURE, BIT_20, 0, "Enter TurnOffBits (pin: %d)", t_pin);
    evReg.Write (PMDG, 0, EVr_DNT_LOG_WRAP_OFF | EVr_DNT_TRIG_LOG_OFF | EVr_DNT_DLOG_WP | EVr_DNT_DLOGD | EVr_DNT_NON_FAIL_ONLY_MODE);
    evW_SetupCaptureForNewPass(0.0);
    TR_DEBUG1 (WF_CAPTURE, BIT_20, 0, "Exit TurnOffBits (pin: %d)", t_pin);
}

static void SetupBits (int t_pin, double delay) {     /* Setup the tester channel for waveform capture mode */

    TR_DEBUG2 (WF_CAPTURE, BIT_20, 0, "\nEnter SetupBits (pin %3d, delay: %sS)", t_pin, feng(delay));
    evW_SetupCaptureForNewPass(delay); 
    int dummy = evReg.Read(TSSMODE, 0);        //SPR 168108 - Add synchronizing read to make sure writes are done.
    evReg.Write (PMDG, 0, (EVr_DNT_NON_FAIL_ONLY_MODE | EVr_DNT_LOG_WRAP_OFF | EVr_DNT_DLOG_WP | EVr_DNT_DLOGWFC | EVr_DNT_TRIG_LOG_OFF));
    evReg.Write (LGPTR, t_pin, 0);     /* Init Log Pointer to 0 */
    TR_DEBUG2 (WF_CAPTURE, BIT_20, 0, "  Readback -  PMDG: 0x%X, LGPTR: 0x%X", evReg.Read (PMDG, t_pin), evReg.Read (LGPTR, t_pin));
    TR_DEBUG2 (WF_CAPTURE, BIT_20, 0, "Exit SetupBits (pin %3d, delay: %sS)", t_pin, feng(delay));
}

/*
 * FindTr reads the response log and returns the log position (minus one) for a given pin and edge. Where 
 * edge = 0, compare low trip location;   edge = 1, compare high trip location.
 */

// help - the next two lines should go away with PATIQ
int evX_WFCPSwizzle[] = { 0, 2, 1, 3 };
#define EVw_MAX_WFC_SAMPLES (256 * 16) 

static int FindTr (int t_pin, int edge) {

    TR_DEBUG2 (WF_CAPTURE, BIT_8, 0, "\nEnter FindTr t_pin: %d, edge: %d", t_pin, edge);
    int LogLoc = -1;
    int edge_type = 2 >> edge;

    evReg.Write (CBALL, 0, 0xC);          // Auto-inc on

	boolean LFound = FALSE;
	evReg.Write (LGPTR, 0, 0);
	for (int ii = 0; ii < 256; ii++) {
	    int log = evReg.Read (WFCP, t_pin);
	    TR_DEBUG2 (WF_CAPTURE, BIT_16, 0, "  WFCP[%3d]: 0x%X", ii, log);
	    for (int jj = 0; jj < 16; jj++) {
		int twobits = (log >> ((15-jj)*2)) & 0x3;
		TR_DEBUG3 (WF_CAPTURE, BIT_16, 0, "  twobits: %d (counters %d, %d)", twobits, ii, jj);

		if (edge_type == 2) {                         // find the compare low transition (low to high cal)
		    if ((twobits != edge_type) && LFound) {
			LogLoc = ii*16+jj-1;                  // reflects the log position prior to the transition
			evReg.Write (CBALL, 0, 0x8);          // Auto-inc off
			TR_DEBUG4 (WF_CAPTURE, BIT_8, 0, "Exit FindTr - t_pin: %d, edge: %d, edge_type: %d, log location (CL): %d", t_pin, edge, edge_type, LogLoc);
			return LogLoc;		
		    }
		    else if (twobits == edge_type)
			LFound = TRUE;
		} 
		else {                                        // find the compare high transition (high to low cal)
		    if ((twobits == edge_type) && LFound) {
			LogLoc = ii*16+jj-1;                  // reflects the log position prior to the transition
			evReg.Write (CBALL, 0, 0x8);          // Auto-inc off
			TR_DEBUG4 (WF_CAPTURE, BIT_8, 0, "Exit FindTr - t_pin: %d, edge: %d, edge_type: %d, log location (CH): %d", t_pin, edge, edge_type, LogLoc);
			return LogLoc;		
		    }
		    else if (twobits != edge_type)
			LFound = TRUE;
		}
	    }
	}

    evReg.Write (CBALL, 0, 0x8);          // Auto-inc off

    TR_DEBUG4 (WF_CAPTURE, BIT_8, 0, "Exit FindTr - t_pin: %d, edge: %d, edge_type: %d, log location: %d", t_pin, edge, edge_type, LogLoc);
    return LogLoc;
}


unsigned int GetLogValue (int pos, int t_pin) {
    static bool hdmode = false;
    static int last_pin = TR_NO_INT;
    if (t_pin != last_pin) {
        if (cxt) {
            evTestChAttr *PgidChAttr = ev_conf.GetTesterChannelAttr (t_pin);
            if (PgidChAttr) {
                hdmode = PgidChAttr->IsAttrFlagSet (evAttr_MD32CH) ? true : false;
                last_pin = t_pin;
            }
        }
    }
    int ptr;

    if (hdmode) {
        ptr = (pos/2) & 0xFFFFFFF8;    // divide by 8
    } else {
        ptr = (pos/4) & 0xFFFFFFFC;    // divide by 4
    }

    evReg.Write (LGPTR, 0, ptr);

    int log_pos = (15 - (pos % 16)) * 2;

    return((evReg.Read (WFCP, t_pin) >> log_pos) & 0x3);
}



void EVe_CaptureCal::Backup () {
    TR_DEBUG0 (WF_CAPTURE, BIT_4, 0, "\nEnter EVe_CaptureCal::Backup()");
    evW_SaveRestore (TRUE, evC_CCal_globals, 0, sizeof (evC_CCal_globals) / sizeof (evC_CCal_globals[0]));
    evW_SaveRestore (TRUE, evC_CCal_pins, TPin, sizeof (evC_CCal_pins) / sizeof (evC_CCal_pins[0]));
    evW_SaveRestore (TRUE, evC_CCal_pinsPMDG, TPin, sizeof (evC_CCal_pinsPMDG) / sizeof (evC_CCal_pinsPMDG[0]));
    TR_DEBUG0 (WF_CAPTURE, BIT_4, 0, "Exit EVe_CaptureCal::Backup()");
}

void EVe_CaptureCal::Restore () {
    TR_DEBUG0 (WF_CAPTURE, BIT_4, 0, "\nEnter EVe_CaptureCal::Restore()");
    evW_SaveRestore (FALSE, evC_CCal_globals, 0, sizeof (evC_CCal_globals) / sizeof (evC_CCal_globals[0]));
    evW_SaveRestore (FALSE, evC_CCal_pins, TPin, sizeof (evC_CCal_pins) / sizeof (evC_CCal_pins[0]));
  
    evW_SaveRestore (FALSE, evC_CCal_pinsPMDG, TPin, sizeof (evC_CCal_pinsPMDG) / sizeof (evC_CCal_pinsPMDG[0]));
    TR_DEBUG0 (WF_CAPTURE, BIT_4, 0, "Exit EVe_CaptureCal::Restore()");
}

void EVe_CaptureCal::Setup () {
    TR_DEBUG0 (WF_CAPTURE, BIT_4, 0, "\nEnter EVe_CaptureCal::Setup()");

    evW_SetupCapture();

    int32 TM1_word = (EVr_AC_STPCNT_ON | EVr_AC_TRIGCNT_ON | EVr_AC_TRIGADD_OFF | EVr_AC_STPADD_OFF |
	    EVr_AC_IGNADD_OFF | EVr_AC_IGNCNT_OFF | EVr_AC_DPS_TRIGADD_OFF | EVr_AC_DPS_TRIGCNT_OFF);
    evReg.Write (CPATM1, 0, TM1_word);

	evReg.Write (CPASOC, 0, 262);
	evReg.Write (CPAFTC, 0, 257); /* period is 51.225ns, so to avoid period accum trigger at 257 so pacc == 0 */

    evReg.Write (TSSMODE, 0, 0xA);
    TR_DEBUG5 (WF_CAPTURE, BIT_4, 0, " Readback - CPATM1: 0x%X, CPASOC: 0x%X (%d), CPAFTC: 0x%X (%d)",
	       evReg.Read (CPATM1, 0),
	       evReg.Read (CPASOC, 0),
	       evReg.Read (CPASOC, 0),
	       evReg.Read (CPAFTC, 0),
	       evReg.Read (CPAFTC, 0));

    /* read the RTD value */
    int fasetup = evReg.Read (SETUP, TPin);
    Rtd = (fasetup & 0xFFF) * EVr_SETUP_RTD_LSB;
    int32 cvh_val = evReg.Read (PECVH, TPin) & 0xFFFC;
    int32 cal_val = (reg_info[PECVL].write_cal (PECVL, TPin, reg_info[PECVH].read_cal(PECVH, TPin, cvh_val, 0), 0)) & 0xFFFC;
    evReg.Write (PECVL, TPin, cal_val);

    TR_DEBUG5 (WF_CAPTURE, BIT_0, 0, " RTD Value for channel: %d is: %sS, SETUP: 0x%X PECVH: 0x%x PECVL: 0x%x", TPin, feng(Rtd), fasetup, cvh_val, cal_val);

    TR_DEBUG0 (WF_CAPTURE, BIT_4, 0, "Exit EVe_CaptureCal::Setup()");
    
}

/* 
 * Search uses FindTransition in order to obtain the transition in the response log. It then steps in terms of LSB of TGDx 
 * and monitors the response log for a change.  It then performs the math to obtain the equivalent time value based 
 * upon the log value
 */

const int EVc_NUM_PHASES = 1024;  // 10 bits (or 20ns delay ) in the TGDx.

float EVe_CaptureCal::Search (int edge) {
    TR_DEBUG1 (WF_CAPTURE, BIT_4, 0, "Enter EVe_CaptureCal::Search (edge: %d)", edge);
    float ret = TR_NO_FLOAT;
    boolean exec_ok = TRUE;
    int LogLoc = FindTransition (edge);
    if (LogLoc >= 0) {			  // Found the transition, now let's search it
        int mask = (edge == 0) ? 0x2 : 0x1;
	unsigned int prev = GetLogValue (LogLoc, TPin) & mask;
	int phase_val = 1;
        for (phase_val = 1; (phase_val < EVc_NUM_PHASES) && exec_ok; phase_val++) {
	    SetupBits (TPin, phase_val * EVr_WFCP_PHASE_DELAY);
	    exec_ok = ExecPat (TPin);
	    if (TR_DEBUG (WF_CAPTURE, BIT_18, 0)) {
		fprintf (stderr, "Phase %04d Prev %02d Log[%d] = %02d [%d] = %02d [%d] = %02d [%d] = %02d [%d] = %02d [%d] = %02d [%d] = %02d\n",
		phase_val, prev, LogLoc-3, GetLogValue (LogLoc-3,TPin), LogLoc-2, GetLogValue (LogLoc-2,TPin), LogLoc-1, GetLogValue (LogLoc-1,TPin),
		LogLoc, GetLogValue (LogLoc,TPin), LogLoc+1, GetLogValue (LogLoc+1,TPin), LogLoc+2, GetLogValue (LogLoc+2,TPin),
		LogLoc+3, GetLogValue (LogLoc+3,TPin));
	    }
            if (exec_ok && ((GetLogValue (LogLoc, TPin) & mask) != prev)) {
		TR_DEBUG3 (WF_CAPTURE, BIT_6, 0, " In search phasing loop. phase_val: %2d, current log value: %d, prev log value: %1d",
			   phase_val, GetLogValue (LogLoc, TPin), prev);
		break;
	    }
	    TR_DEBUG3 (WF_CAPTURE, BIT_6, 0, " In search phasing loop. phase_val: %2d, current log value: %d, prev log value: %1d",
			phase_val, GetLogValue (LogLoc, TPin), prev);
	}

	if ((phase_val == EVc_NUM_PHASES) || !exec_ok)  //no transition found so reset phase adjustment.
           phase_val = 0;

	double Resolution = ev_conf.GetBasePeriod () * WFC_NUM_TICKS; /* 5.0ns */
	ret = (LogLoc * Resolution) + (phase_val * EVr_WFCP_PHASE_DELAY);  /* 19.53125ps or LS of TGDx is the value of delay for each pass/phase */
	
	TR_DEBUG6 (WF_CAPTURE, BIT_4, 0, "Exit EVe_CaptureCal::Search () - LogLoc %d, resolution: %sS, phase value: %d of 1024, result: %sS, (%sS - %sS)",
		   LogLoc, feng(Resolution), phase_val, feng(ret-Rtd), feng(ret), feng(Rtd));
    }
    if ((ret == TR_NO_FLOAT) || (!exec_ok))
	return TR_NO_FLOAT;
    return (ret-Rtd);
}

/* 
 * Characterize moves the TG1 timing for LTS0 and uses the sample circuitry to make a measurement.
 * it then prints the result for offline linearity/functionality checking.  NOTE: It assumes that 
 * TG2 and LTS0 are the active marker and timeset.
 */

void EVe_CaptureCal::Characterize () {
    evReg.Write (FATSPTR, TPin, EVr_FATSPTR_WP | 0x0);

    evReg.Write (FATG2_H, TPin, 0x1000);
    int32 markerval = evReg.Read (TGD2, TPin);
    for (int ii=0; ii<64; ii++) {
	markerval += 0x4;
	evReg.Write (FATG2_H, TPin, markerval);
	float searchval = Search (0);
	printf ("Characterization data for pin: %3d, loop: %2d, TGD2 marker: 0x%10X, search: %sS\n", 
		TPin, ii, evReg.Read (TGD2, TPin), feng(searchval));
    }
    evReg.Write (FATG2_H, TPin, markerval);
}

int EVe_CaptureCal::FindTransition (int edge) {
    SetupBits (TPin, 0.0);
    boolean exec_ok = ExecPat (TPin);
    int ret = 0;
    if (!exec_ok)
	return -1;

    if (tr_sp->hwp_to_reg_sim) 
      ret = 20;
    else
      ret = FindTr (TPin, edge);

    if (ret > 500) { // eliminate clearly bad values
        return -1;
    }

    TR_DEBUG2 (WF_CAPTURE, BIT_5, 0, "Exit EVe_CaptureCal::FindTransition edge: %d, log location: %d",
	       edge, ret);
    return ret;
}


#define EVc_TIME_OUT_COUNT  10000

static boolean ExecPat (int t_pin)
{
    boolean ret = TRUE;
	
    evReg.Write (TSSMODE, 0, 0xC3);
    if ( !tr_sp->hwp_to_reg_sim) { 
      int ii = 0;
      for (ii = 0; ii < EVc_TIME_OUT_COUNT; ii++) {
	  if ((evReg.Read (TSSMODE, 0) & EVr_AC_BUSY_BIT) == 0)
	    {
	      ev_delay (100e-6);  //LTXun24059  Wait for busy to REALLY finish.
	      break;
	    }
      }
      if (ii >= EVc_TIME_OUT_COUNT) {
 	  fprintf (stdout, "EVe_CaptureCal::ExecPat (Channel: %d) - pattern execution timeout @ %d.\n", t_pin, ii);
	  evReg.Write (TSSMODE, 0, 0xA);
	  ret = FALSE;
      }
    }
    evReg.Write (TSSMODE, 0, 0x80);
    return ret;
}

void ev_InitializeWFCaptureHW();

void EVe_CaptureCal::
Execute()
{
    TR_DEBUG1 (WF_CAPTURE, BIT_13, 0, "\nEnter EVe_CaptureCal::Execute - TPin %d", TPin);
    if (TPin >= 0) {
    	Backup ();
    	Setup ();
  	double offset = FixPattern ();

	(void) ExecPat (0);			// Execute once to prime the pump
	if (TR_DEBUG (WF_CAPTURE, BIT_31, 0)) {
	    Characterize ();
	}

    	Rise = Search (0);
	if (Rise != TR_NO_FLOAT)
	    Rise = Rise - offset;
	if (Rise < 0.0)           // Rise must be positive or we have an impossible cal value
	    Rise = TR_NO_FLOAT;

	Fall = Search (1);
	if (Fall != TR_NO_FLOAT)
	    Fall = Fall - offset;
	if (Fall < 0.0)           // Fall must be positive or we have an impossible cal value
	    Fall = TR_NO_FLOAT;

	// If both Rise and Fall are TR_NO_FLOAT set the return value to FALSE.
	// If at least one of the values was ok then the consumer should set
	// both to the good value.  In that case we leave the return value TRUE.
        if ((Rise == TR_NO_FLOAT) && (Fall == TR_NO_FLOAT))
	    Stat = FALSE;

	UnFixPattern (offset);
	TurnOffBits (TPin);

	if (TR_DEBUG (WF_CAPTURE, BIT_22, 0) == 0)
    	    Restore ();
    	TR_DEBUG3 (WF_CAPTURE, BIT_13, 0, "Exit EVe_CaptureCal::Execute () - TPin %d, Rise %sS, Fall %sS\n", TPin, feng(Rise), feng(Fall));
    }
    else if (TPin == -2) {
	ev_InitializeWFCaptureHW();
	Stat = TRUE;
    }
    else {
    	TR_DEBUG1 (WF_CAPTURE, BIT_13, 0, "Exit EVe_CaptureCal::Execute () - TPin %d (FAILED)\n", TPin);
	Stat = FALSE;
    }
}


/* The following routines were created to work around a HW bug. The HW bug 
 * is that the CH PATGENS sampling clock divider circuit is not tied to 
 * any reset lines. The routines below setup and run a small CPM pattern.
 * The wfcapture log is then evaluated to determine the state of the 
 * wfcapture sampling clock divider.
 */

#define EV_CAPTURE_INIT_ADDR 16

void ev_PrepareWFCaptureInit()
{
    // load a CPM pattern
    evReg.Write (IGSTART, 0, EV_CAPTURE_INIT_ADDR);
    evReg.Write (IGINS, 0, 0x8);                        // RPT
    evReg.Write (IGDAT, 0, 16);                        // RPT 16
    evReg.Write (IGSTART, 0, EV_CAPTURE_INIT_ADDR + 1);
    evReg.Write (IGINS, 0, 0);				// NOP
    evReg.Write (IGDAT, 0, 0);				// NOP
    evReg.Write (IGSTART, 0, EV_CAPTURE_INIT_ADDR + 2);
    evReg.Write (IGINS, 0, 0x8);                        // RPT
    evReg.Write (IGDAT, 0, 16);                         // RPT 16
    evReg.Write (IGSTART, 0, EV_CAPTURE_INIT_ADDR + 3);
    evReg.Write (IGINS, 0, 0x8);                        // RPT
    evReg.Write (IGDAT, 0, 128);                        // RPT 128 to protect igen run-on
    
    evReg.Write (CPMPTR, 0, EV_CAPTURE_INIT_ADDR);
    evReg.Write (TSCLTSA, 0, 0x80000000);               // program cpm pattern select & period ltsa 0
    evReg.Write (CBALL, 0, 0x3);
    evReg.Write (FACPM, 0, 0x00010000);                 // program cpm pattern to data 0, 0, 1, 1
    evReg.Write (CTCCON, 0, 0x00000800);                // program channel C on the CT cpm pattern to data 0, 0, 1, 0
    evReg.Write (CBALL, 0, 0x2);
    evReg.Write (SQCPM, 0, ((EV_CAPTURE_INIT_ADDR + 3) << 16) | EV_CAPTURE_INIT_ADDR);

    // load levels setup
    evWrite (PEDVL, cxt->init_dcl_pins, 0.0, 0);
    evWrite (PEDVH, cxt->init_dcl_pins, 2.0, 0);
    evWrite (PECVL, cxt->init_dcl_pins, 1.0, 0);
    evWrite (PECVH, cxt->init_dcl_pins, 1.0, 0);

    // load timing setup
    evReg.Write (TSPLTSA, 0, 0);                        // period timeset 0
    evReg.Write (TSPERIOD, 0, 0x00001300);              // set period to 95nS + 5nS = 100nS

    evReg.Write (CBALL, 0, 3);
    evReg.Write (FATSPTR, 0, 0x80);                     // program timeset 0
    evReg.Write (TGD12EV, 0, 0x00a000a0);               // init drive to NOA
    evReg.Write (TGD34EV, 0, 0x00a000a0);
    evReg.Write (TGR12EV, 0, 0x00a000a0);               // init compare to NOA
    evReg.Write (TGR34EV, 0, 0x00a000a0);
    evReg.Write (CBALL, 0, 2);
    evWrite (FATG1_ON, cxt->init_dcl_pins, 0.0e-9, 0);   // drive on at 0.0nS
    evWrite (FATG2_L, cxt->init_dcl_pins, 50.0e-9, 0);   // drive low at 50.0nS

    evReg.Write (CBALL, 0, 3);
    evReg.Write (FATSPTR, 0, 0x81);                     // program timeset 1
    evReg.Write (TGD12EV, 0, 0x00a000a0);               // init drive to NOA
    evReg.Write (TGD34EV, 0, 0x00a000a0);
    evReg.Write (TGR12EV, 0, 0x00a000a0);               // init compare to NOA
    evReg.Write (TGR34EV, 0, 0x00a000a0);
    evReg.Write (CBALL, 0, 2);
    evWrite (FATG2_H, cxt->init_dcl_pins, 50.0e-9, 0);   // drive high at 50nS
    evWrite (FATG4_ES2H, cxt->init_dcl_pins, 50.0e-9, 0);   // compare high at 60nS
    
    // load timing setup for the CT
    evReg.Write (CBALL, 0, 3);
    evReg.Write (TSPTRCTC, 0, 0x80);                    // program timeset 0
    evReg.Write (TGD1CTC, 0, 0x0);                      // 0nS
    evReg.Write (TGD2CTC, 0, 0xa00);                    // 50nS
    evReg.Write (TGD3CTC, 0, 0x0);                      // 0nS
    evReg.Write (TGD4CTC, 0, 0x0);                      // 0nS
    evReg.Write (TGD12EVCTC, 0, 0x00A300A2);            // T1 LOW; T2 HIGH
    evReg.Write (TGD34EVCTC, 0, 0x00A000A4);            // T3 OFF
    evReg.Write (TGR12EVCTC, 0, 0x00A000A0);
    evReg.Write (TGR34EVCTC, 0, 0x00A000A0);
    
    evReg.Write (TSPTRCTC, 0, 0x81);                    // program timeset 1
    evReg.Write (TGD1CTC, 0, 0x0);                      // 0nS
    evReg.Write (TGD2CTC, 0, 0xa00);                    // 50nS
    evReg.Write (TGD3CTC, 0, 0x0);                      // 0nS
    evReg.Write (TGD4CTC, 0, 0x0);                      // 0nS
    evReg.Write (TGD12EVCTC, 0, 0x00A300A2);            // T1 LOW; T2 HIGH
    evReg.Write (TGD34EVCTC, 0, 0x00A000A5);            // T4 OFF
    evReg.Write (TGR12EVCTC, 0, 0x00A000A0);
    evReg.Write (TGR34EVCTC, 0, 0x00A000A0);
    
    // load low speed setup
    evReg.Write (TGMODE, 0, 0x8a4a00);
    evReg.Write (FAFMTMD, 0, 0x23);
    evReg.Write (FAFMTMDCTC, 0, 0x2a);                  // force low and off (ensure no erroneous syncbus events are generated)
    evReg.Write (VXSCMD, 0, 0x4aa);                     // reset sync clock
    evReg.Write (VXSCMDCT, 0, 0x4aa);                   // reset sync clock on the CT PATGEN
    evReg.Write (PMDG, 0, (EVr_DNT_NON_FAIL_ONLY_MODE | 
    		       EVr_DNT_LOG_WRAP_OFF | 
    		       EVr_DNT_DLOG_WP | 
    		       EVr_DNT_DLOGWFC | 
    		       EVr_DNT_TRIG_LOG_OFF));
    evReg.Write (PERLY, 0, 0x2);                        // open DCL relay
    evReg.Write (CBALL, 0, 2);
	
    // pattern exec setup
    evReg.Write (CPATM1, 0, (EVr_AC_STPCNT_OFF |
			     EVr_AC_IGNCNT_OFF |
			     EVr_AC_TRIGCNT_ON |
			     EVr_AC_DPS_TRIGCNT_OFF));
    evReg.Write (CPAFTC, 0, 17);

    // setup the capture clock
    evW_SetupCapture();
    evReg.Write (TSSMODE, 0, 0xC0);	// ignore stop on fail
}

int evW_ObtainWFCCalFactors (int t_pin, tr_float_t &RiseCalFactor, tr_float_t &FallCalFactor)
{

    tr_float_t rise_cal = ev_scal.GetTiming () -> GetWFCRise (t_pin);
    tr_float_t fall_cal = ev_scal.GetTiming () -> GetWFCFall (t_pin);
    tr_float_t ct2_high_cal = ev_scal.GetTiming () -> GetCT2Cal(t_pin, EVc_COMP_ES2_HIGH_DATA);
    tr_float_t rtd = evW_read_float (FAPRTD, t_pin);
    
    RiseCalFactor = rise_cal - rtd + ct2_high_cal;
    FallCalFactor = fall_cal - rtd + ct2_high_cal;

    double evw_resolution = ev_conf.GetBasePeriod () * WFC_NUM_TICKS;
    int Fall = int (FallCalFactor / evw_resolution) * -1;
    int Rise = int (RiseCalFactor / evw_resolution) * -1;
    int log_adjust = ((Fall < Rise) ? Fall : Rise);
    if (log_adjust < 0) 
	log_adjust = 0;

    tr_float_t log_adjust_value = log_adjust * evw_resolution;
    RiseCalFactor += log_adjust_value;
    FallCalFactor += log_adjust_value;

    TR_DEBUG10 (WF_CAPTURE, BIT_4, 0, "  evW_ObtainWFCCalFactors: t_pin: %d\n    rise_cal:       %sS\n    fall_cal:       %sS\n    ct2_high_cal:   %sS\n    rtd:            %sS\n    RiseCalFactor:  %sS\n    FallCalFactor:  %sS\n    log_adjust:     %d (%sS)\n    resolution:     %sS",
		t_pin,
		EV_NS(feng(rise_cal)),
		EV_NS(feng(fall_cal)),
		EV_NS(feng(ct2_high_cal)),
		EV_NS(feng(rtd)),
		EV_NS(feng(RiseCalFactor)),
		EV_NS(feng(FallCalFactor)),
		log_adjust,
		EV_NS(feng(log_adjust_value)), 
		EV_NS(feng(evw_resolution)));

    return log_adjust;
}

static int32 evw_FAPFM_backup[MAX_TESTER_PINS_ARRAYSIZE / 32];

static void evw_BackupFAPFM(int32 pgid)
{
    memset(evw_FAPFM_backup, 0, sizeof(evw_FAPFM_backup));
    int pin;
    int tpin;
    evTestCh TestPin;
    TPAPinIterator InitLoop(pgid);
    while ((pin = InitLoop.Next()) != TR_NULL_PIN) {
        TPASinglePinIterator ILoop(pin);
    	while((TestPin = ILoop.Next()) != TR_NULL_PIN) {
	    tpin = TestPin.Get();
	    if ((tpin >= 0) && (tpin < MAX_TESTER_PINS)) {
		int32 fapfmsk = evReg.Read(FAPFMSK, tpin);
		if (fapfmsk & 1)
		    evw_FAPFM_backup[tpin >> 5] |= (1 << (tpin & 0x1F));
		evReg.Write(FAPFMSK, tpin, 0);
	    }
	}
    }
}

static void evw_RestoreFAPFM(int32 pgid)
{
    int pin;
    int tpin;
    evTestCh TestPin;
    TPAPinIterator InitLoop(pgid);
    while ((pin = InitLoop.Next()) != TR_NULL_PIN) {
        TPASinglePinIterator ILoop(pin);
    	while((TestPin = ILoop.Next()) != TR_NULL_PIN) {
	    tpin = TestPin.Get();
	    if ((tpin >= 0) && (tpin < MAX_TESTER_PINS)) {
		if (evw_FAPFM_backup[tpin >> 5] & (1 << (tpin & 0x1F)))
		    evReg.Write(FAPFMSK, tpin, 1);
		else
		    evReg.Write(FAPFMSK, tpin, 0);
	    }
	}
    }
}

void ev_InitializeWFCaptureHW ()
{
    ev_conf.InitWFCaptureClkState ();
    //
    // The bug requiring this code only exists on the FX1 patgen
    if ((EV_ValidGroup(cxt->init_dcl_pins) == TRUE) &&
         (ev_conf.HasPinAttr(cxt->init_dcl_pins, evAttr_PECFX) || ev_conf.HasPinAttr(cxt->init_dcl_pins, evAttr_PECHV))) {

        evTestChAttrFilter FX_Filter (evAttr_PECFX, evAttr_PECHV, evAttrFilterMatchesAny); // Set filter to match only FX1 patgen channels

	// temporarily set loaded sites to active sites
	ev_PackedSiteInfo backup_active_sites = cxt->ActiveSites;
	cxt->SetActiveSites(cxt->LoadedSites);

	// save setup regs (help - only gobal regs are saved/restored; per pin regs are not)
	evW_SaveRestore (TRUE, evC_CaptureInit_globals, 0, sizeof (evC_CaptureInit_globals) / sizeof (evC_CaptureInit_globals[0]));

	ev_PrepareWFCaptureInit();
	evw_BackupFAPFM(cxt->init_dcl_pins);

 	VIntArray LogPos(10000, 512);
 	VIntArray Phase(-1, 512);
	VIntArray FailPhase(-1, 512);
	int pin;
	int tpin;
	evTestCh TestPin;
	for (int ii = 0; ii < 32; ii++) {
    	    evReg.Write (CBALL, 0, 3);
     	    evReg.Write (FATSPTR, 0, 0x81);                     // program timeset 1
    	    evReg.Write (CBALL, 0, 2);
    	    evWrite (FATG2_H, cxt->init_dcl_pins, 45.0e-9 + (ii * 625e-12), 0);
    	    evW_SetupCaptureForNewPass (0.0);
	    if (ii == 0)
		(void) ExecPat (0);			// Execute once to prime the pump
	    if (ExecPat (0)) {
	    	TPAPinIterator InitLoop(cxt->init_dcl_pins);
		int Cnt = 0;
	    	while ((pin = InitLoop.Next()) != TR_NULL_PIN) {
		    TPASinglePinIterator ILoop(pin);
		    while((TestPin = ILoop.Next()) != TR_NULL_PIN) {
		    	tpin = TestPin.Get();
		    	int log_location = (Phase[Cnt] < 0) ? FindTr (tpin, 0) : -1;
			if (log_location >= 0) {
			    if (Phase[Cnt] < 0) {
				if (LogPos[Cnt] < log_location) {
				    Phase[Cnt] = ii;
		        	    TR_DEBUG2 (WF_CAPTURE, BIT_1, 0, "    Pass %d: TesterCh: %2d: Found capture TR", ii, tpin);
				}
				LogPos[Cnt] = log_location;
			    }
			}
			if (FailPhase[Cnt] < 0) {
			    int pfcnt = evReg.Read(PFCNT, tpin);
			    if (pfcnt > 0) {
				FailPhase[Cnt] = ii;
		        	TR_DEBUG2 (WF_CAPTURE, BIT_1, 0, "    Pass %d: TesterCh: %2d: Found fail TR", ii, tpin);
			    }
			}
			Cnt++;
		    }
		}
	    }
	}
	TPAPinIterator InitLoop(cxt->init_dcl_pins);
	int Cnt = 0;
	while ((pin = InitLoop.Next()) != TR_NULL_PIN) {
	    TPASinglePinIterator ILoop(pin);
	    while((TestPin = ILoop.Next()) != TR_NULL_PIN) {
	    	tpin = TestPin.Get();
		if ((Phase[Cnt] >= 0) && (FailPhase[Cnt] >= 0)) {
		    tr_float_t Ftime = (45e-9 + (FailPhase[Cnt] * 625e-12)) - 50e-9;
		    tr_float_t RiseCalFactor = 0.0;
		    tr_float_t FallCalFactor = 0.0;
		    int log_adjust = evW_ObtainWFCCalFactors (tpin, RiseCalFactor, FallCalFactor);
		    tr_float_t CapT = ((LogPos[Cnt] - log_adjust) * 5e-9) + RiseCalFactor;
		    tr_float_t Cref = 45e-9 + (Phase[Cnt] * 625e-12);
		    tr_float_t Ctime = Cref - CapT;
		    int ticks = int ((Ftime - Ctime + 2.5e-9) / 5e-9);
		    TR_DEBUG7(WF_CAPTURE, BIT_2, 0, "TesterCh: %3d: Ftime %fnS: Ctime %fnS (%d, %d, %fnS): %d", 
				tpin, Ftime * 1e9, Ctime * 1e9, LogPos[Cnt], log_adjust, RiseCalFactor * 1e9, ticks);
		    if (TR_DEBUG(WF_CAPTURE, BIT_3, 0))
		    	ev_conf.SetWFCaptureClkState (tpin, 0);
		    else
		    	ev_conf.SetWFCaptureClkState (tpin, ticks);
		}
		Cnt++;
	    }
	}
	    
	evw_RestoreFAPFM(cxt->init_dcl_pins);
	evReg.Write (CBALL, 0, 0x3);
	evReg.Write (FAFMTMDCTD, 0, 0x28);     // force wfc clock to low to ensure that it will not issue any additional clocks to the CH patgens
	evReg.Write (CBALL, 0, 0x2);
	    
	// restore setup regs
	evW_SaveRestore (FALSE, evC_CaptureInit_globals, 0, sizeof (evC_CaptureInit_globals) / sizeof (evC_CaptureInit_globals[0]));

	// restore the caller's active sites
	cxt->SetActiveSites(backup_active_sites);
    }
}


#endif /* TPA */
