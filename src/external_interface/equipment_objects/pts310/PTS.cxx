
#include <tr_error_codes.h>
#include <register_names.h>
#include <TestProg_Stage3.hxx>
#include <gpib.hxx>
#include <TestProg_TRIL.hxx>
#include <RunTimeData.hxx>

#define PTS_ADDRESS_CH_1 16
#define PTS_ADDRESS_CH_2 17

#define EV_MIN_TIME_BETN_PTS_AND_FACB      0.5e-3
#if defined(VX4)
#include <Vx4_PatternExec.hxx>
#define EV_BASE_PER_DELTA_MULTIPLIER   1.6e+8
#endif

static char evPTSString[32];

	/*
	 * A String starting with letter F followed by numerals. If less than 10 numberals are used, only
	 * the least significant digits are updated (unspecified high order digits are unchanged).  Here,
	 * we are always writing all 10 digits.
	 */
static const char *evFormatPTS310String(double value)
{
    char buff[32];
    sprintf (buff, "F%11.1f", value);
    char *start = strpbrk (buff, "0123456789");
    char *stop = strchr (buff, '.');
    int len = stop - start;
    int start_pos = start - buff;
    memset (evPTSString, '0', sizeof (evPTSString));
    evPTSString[0] = 'F';
    strncpy (&evPTSString[start_pos], start, len);
    evPTSString[10] = *(++stop);
    evPTSString[11] = '\0';
    return evPTSString;
}

#if 0 || 0

static tr_error_codes_t 
ev_ProgramPTS (double value, ev_value_type type, int address, eVt_gpib *&ptsgpib) 
{
    /*
     * Check the global base period value that was last programed, only reprogram
     * PTS if the new and old values are different. This is because changing the
     * base period value can be time consuming before the base period value cascades
     * through the PTS to TSINT to FARMNT and into indivdual TGENX.
     */
    double base_per = 0.0;
    double Freq = 0.0;

    if (type == EV_SP_INT) {
	int32 steps = (int32) value;
	TR_DEBUG2 (CLOCK, BIT_13, 0, "Number of ticks away from %fMHz in 0.1Hz step are %d", PTS_CLOCK_DEFAULT/1e6, steps);
	Freq = (double) (PTS_CLOCK_DEFAULT - (steps / BASE_PERIOD_STEP_RATIO));
	TR_DEBUG1 (CLOCK, BIT_13, 0, "Program frequency to %sHz", feng (Freq));
	base_per = (double) (1.0 / (Freq * PTS_TO_TGEN_CONVERSION_FACTOR));
    } else if ((type == EV_SP_FLOAT) || (type == EV_SP_DOUBLE)) {
	base_per = value;
	if (value <= 0) {
	    TR_DEBUG1 (CLOCK, BIT_13, 0, "Cannot set the base period to %fs !!", value);
	    return EVe_NO_ERROR;
	}
	/*
	 * DNT/VX500 - Change from 1GHz reference into 250MHz.
	 */
	Freq = (double) (1.0 / (base_per * PTS_TO_TGEN_CONVERSION_FACTOR));
    }
    int clk_num = 0;
    TR_DEBUG2 (CLOCK, BIT_13, 0, "Program base period %d to %sS", clk_num, feng (base_per));
    double last_base_per = EV_CURTP -> Stage3 () -> GetBasePeriod (clk_num);
    if (base_per != last_base_per) {
	if (ptsgpib == NULL) {	// Global pointer declared in gpib.hxx
	    ptsgpib = new eVt_gpib (eV_gpib_sys_bus, address);
	    TR_DEBUG1 (CLOCK, BIT_14, 0, "Instantiated new gpib object 0x%x", PTSGpib);
	    if (ptsgpib == NULL) {
		return EVe_BAD_RESOURCE;
	    }
	    TR_DEBUG0 (CLOCK, BIT_14, 0, "Initializing gpib object");
	    if (!ptsgpib -> initialize ()) {
		return EVe_BAD_RESOURCE;
	    }
	    TR_DEBUG0 (CLOCK, BIT_14, 0, "Remote enable mode");
	    ptsgpib -> remote_enable ();
	    ptsgpib -> talk ("A0");	// Write amplitude to 0. This is written to only once.
	}

	const char *Freq_str = evFormatPTS310String(Freq);
	ptsgpib -> talk (Freq_str);	// Update frequency.

	int status;
	char err_text[ 128 ];
	if ( ptsgpib -> error ( status, err_text, TRUE ) )
	{
	    TR_DEBUG3(CLOCK, BIT_13, 0,  "Error %d writing to PTS addr %d : %s\n", status, address, EV_NS( err_text ) );
	}

	EV_CURTP -> Stage3 () -> SetBasePeriod (base_per, clk_num);
	TR_DEBUG1 (CLOCK, BIT_13, 0, "PTS command is %s.", Freq_str);
    } else {
	TR_DEBUG0 (CLOCK, BIT_13, 0, "No need to reprogram PTS");
    }
    return EVe_NO_ERROR;
}

#endif		/* #if 0 || 0 */

#if defined(VX4)

static tr_error_codes_t 
ev_ProgramPTS (double value, ev_value_type type, int address, eVt_gpib *&ptsgpib) 
{
    /*
     * Check the global base period value that was last programed, only reprogram
     * PTS if the new and old values are different. This is because changing the
     * base period value can be time consuming before the base period value cascades
     * through the PTS to TSINT to FARMNT and into indivdual TGENX.
     */
    double base_per = 0.0;
    double Freq = 0.0;

    if (type == EV_SP_INT) {
	int32 steps = (int32) value;
	TR_DEBUG3 (CLOCK, BIT_13, 0, "Number of ticks away from %fMHz in %fHz step are %d", PTS_CLOCK_DEFAULT/1e6, 1.0/BASE_PERIOD_STEP_RATIO, steps);
	Freq = (double) (PTS_CLOCK_DEFAULT - (double(steps) / BASE_PERIOD_STEP_RATIO));
	TR_DEBUG1 (CLOCK, BIT_13, 0, "Program frequency to %sHz", feng (Freq));
	base_per = (double) (1.0 / (Freq * PTS_TO_TGEN_CONVERSION_FACTOR));
    } else if ((type == EV_SP_FLOAT) || (type == EV_SP_DOUBLE)) {
	base_per = value;
	if (value <= 0) {
	    TR_DEBUG1 (CLOCK, BIT_13, 0, "Cannot set the base period to %fs !!", value);
	    return EVe_NO_ERROR;
	}
	/*
	 * DNT/VX500 - Change from 1GHz reference into 250MHz.
	 * Vx4       - Change from 1.25GHz reference into 39.0625MHz.
	 * Vx6       - Change from 1.6GHz reference into 50MHz.
	 
	 */
	Freq = (double) (1.0 / (base_per * PTS_TO_TGEN_CONVERSION_FACTOR));
    }
    int clk_num = (address == PTS_ADDRESS_CH_2) ? 1 : 0;
    TR_DEBUG2 (CLOCK, BIT_13, 0, "Program base period %d to %sS", clk_num, feng (base_per));
    double last_base_per = EV_CURTP -> Stage3 () -> GetBasePeriod (clk_num);
    if (base_per != last_base_per) {

	// The Base Period has not to be changed while the digital subsystem is in Keep Alive Mode.
	// Report the Base Period change to RunTimeData and error message will come out by PatternExec,
	// When the Base Period is changed in Keep Alive Mode.
	ev_RunTime.SetBPChangeCache(TRUE);

	if (ptsgpib == NULL) {	// Global pointer declared in gpib.hxx
	    ptsgpib = new eVt_gpib (eV_gpib_sys_bus, address);
	    TR_DEBUG1 (CLOCK, BIT_14, 0, "Instantiated new gpib object 0x%x", PTSGpib);
	    if (ptsgpib == NULL) {
		return EVe_BAD_RESOURCE;
	    }
	    TR_DEBUG0 (CLOCK, BIT_14, 0, "Initializing gpib object");
	    if (!ptsgpib -> initialize ()) {
		return EVe_BAD_RESOURCE;
	    }
	    TR_DEBUG0 (CLOCK, BIT_14, 0, "Remote enable mode");
	    ptsgpib -> remote_enable ();
	    ptsgpib -> talk ("A0");	// Write amplitude to 0. This is written to only once.
	}

	const char *Freq_str = evFormatPTS310String(Freq);
	ptsgpib -> talk (Freq_str);	// Update frequency.

	int status;
	char err_text[ 128 ];
	if ( ptsgpib -> error ( status, err_text, TRUE ) )
	{
	    TR_DEBUG3(CLOCK, BIT_13, 0,  "Error %d writing to PTS addr %d : %s\n", status, address, EV_NS( err_text ) );
	}

	double base_period_delta = 0.0;
	if ((last_base_per >= MIN_BASE_PERIOD) && (last_base_per <= MAX_BASE_PERIOD_5P) &&
	    (     base_per >= MIN_BASE_PERIOD) && (     base_per <= MAX_BASE_PERIOD_5P)) {
	    base_period_delta = (last_base_per > base_per) ? (last_base_per - base_per) : (base_per - last_base_per);
	}
	double current_time = ev_GetTime ();
	// Formula for FACB reset offset = (delta in BasePeriod in pS) * 1.6e+8 + 0.5e-3
	double early_reset_time = current_time + EV_MIN_TIME_BETN_PTS_AND_FACB + (base_period_delta * EV_BASE_PER_DELTA_MULTIPLIER);
	TR_DEBUG2 (CLOCK, BIT_13, 0, "-->>current_time = %f<<-->> early_reset_time= %f<<--", current_time, early_reset_time);
	Vx4_pat_exec_comm_struct::GetComm().SetFacbResetTime (early_reset_time);
	EV_CURTP -> Stage3 () -> SetBasePeriod (base_per, clk_num);
	TR_DEBUG1 (CLOCK, BIT_13, 0, "PTS command is %s.", Freq_str);
    } 
    else {
	TR_DEBUG0 (CLOCK, BIT_13, 0, "No need to reprogram PTS");
    }
    return EVe_NO_ERROR;
}

#endif		/* #if defined(VX4) */


/*
 * This function is called via the sp_func_1 function pointer that is associated with the BASE_PER register.
 * See rdbu TSINT database. Routines in EVe_WriteFloat.cxx, EVe_WriteInt.cxx. write_float.cxx, write_int.cxx,
 * hwoint.cxx and evH_RegWrite in hardware tool all check for and invoke this function pointer.
 */
tr_error_codes_t
evC_PTS_PER (reg_names, int32, double value, ev_value_type type)
{
    TR_DEBUG0 (CLOCK, BIT_13, 0, "evC_PTS_PER");
    return (ev_ProgramPTS (value, type, PTS_ADDRESS_CH_1, PTSGpib));
}
tr_error_codes_t
evC_BASE_PER (reg_names, int32, double value, ev_value_type type)
{
    TR_DEBUG0 (CLOCK, BIT_13, 0, "evC_BASE_PER");
    return (ev_ProgramPTS (value, type, PTS_ADDRESS_CH_1, PTSGpib));
}
tr_error_codes_t
evC_BASE_PER_2 (reg_names, int32, double value, ev_value_type type)
{
    TR_DEBUG0 (CLOCK, BIT_13, 0, "evC_BASE_PER_2");
    return (ev_ProgramPTS (value, type, PTS_ADDRESS_CH_2, PTSGpib_2));
}
tr_error_codes_t
evC_BASE_PERIOD (reg_names, int32, double value, ev_value_type type)
{
    TR_DEBUG0 (CLOCK, BIT_13, 0, "evC_BASE_PERIOD");
    return (ev_ProgramPTS (value, type, PTS_ADDRESS_CH_1, PTSGpib));
}
