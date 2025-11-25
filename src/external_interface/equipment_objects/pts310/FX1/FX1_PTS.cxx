
#include <TestProg_Stage3.hxx>
#include <gpib.hxx>
#include <RunTimeData.hxx>

#define PTS_ADDRESS_CH_1 16
#define PTS_ADDRESS_CH_2 17

static tr_error_codes_t 
ev_ProgramPTS (double value, ev_value_type type, int address, eVt_gpib *) 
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

////////////////////////////////////////////////////////////////////////////////    
//                                                                            //
// The FX1 base clocks are derived from the TMBD REFCLK rider card and are    //
// programmed in the EV_TpaDConfig::SetBasePeriod function on the TPA side.   //
//                                                                            //
////////////////////////////////////////////////////////////////////////////////    
	// The Base Period has not to be changed while the digital subsystem is in Keep Alive Mode.
	// Report the Base Period change to RunTimeData and error message will come out by PatternExec,
	// When the Base Period is changed in Keep Alive Mode.
	ev_RunTime.SetBPChangeCache(TRUE);

	EV_CURTP -> Stage3 () -> SetBasePeriod (base_per, clk_num);
    } else {
	TR_DEBUG0 (CLOCK, BIT_13, 0, "No need to reprogram PTS");
    }
    return EVe_NO_ERROR;
}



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
