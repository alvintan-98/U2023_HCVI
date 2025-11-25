/* *****************************************************************************
    Copyright (C) LTX 1989.  All rights reserved.

    File: init_user_config.cxx

    Created:  Mark Deome,  Date 5-13-90

    Purpose: Routines to initialize shared memory config structures.

    Example:

    Performance:

    Bugs:

    Limitations and Side Effects:

    Coding and Maintenance Information:

    History:
	4-18-91	.MED.	Renamed from config_init.cxx and moved from rtls/utility directory.
	10-5-93  vas	Updated for revision to tester_config_struct
       12-10-93  vas    Added Init() and DebugDump() for system_config_struct
       12-14-93  vas    Added error field to system_config_struct board data array DebugDump()
        6-03-94  vas    Revised for CPM memory array size change in tester_config_struct
	6-07-94  vas    Revised DebugDump() to display BIDs & power state in hex
       12-02-98  vas    Revised APG_mux[] to be tsint_used[] (SPR LTXun01461)
        7-29-99  vas    Revised for baseline and ev_dump_bd_array() for 'var' element (SPR LTXun05613)
	9- 9-99  vas    Update TSW For Two Test Heads (SPR LTXun05291)
       01-06-00  vas    Update for hardware licensing (SPR LTXun08265)
       12-19-02  vas    Delete obsolete hardware config items (SPR LTXun23525)

   ***************************************************************************** */
#include <rtus_stubs.h>

inline const char *Indent (int indent) {
    return BaseSharedObject::Indent (indent);
};

void test_head_struct::
Init ()
{
    int ii = 0;
    max_pin = 0;
    head_type = EVc_NO_PE;
    for (ii = 0; ii < MAX_TESTER_PINS / PINS_PER_PE; ii++)
	pe_type[ii] = EVb_BD_NOT_INSTALLED;
};
				       /* Init() */
void ev_hsio_setup_t::
Init ()
{
    // UHSIO memset (ac_dc_coupling, char(0), sizeof (ac_dc_coupling));
    // UHSIO memset (hsio_mode, EVH_NONE_MODE, sizeof (hsio_mode));
}

void test_head_struct::
DebugDump (FILE * fout, unsigned int indent, const char *)
const
{
    fprintf (fout, "%stest_head_struct::DebugDump() this=%0*tx, sizeof=%zd\n", EV_NS(Indent (indent)), int(sizeof(this)<<1), (uintptr_t)this, sizeof (*this));//32_to_64 portion
	int ii = 0;
	fprintf (fout, "%smax_pin=%d\n", EV_NS(Indent (indent + 1)), max_pin);
	fprintf (fout, "%shead_type=%d\n", EV_NS(Indent (indent + 1)), head_type);

	for (ii = 0; ii < MAX_TESTER_PINS / PINS_PER_PE; ii++)
	    fprintf (fout, "%spe_type[%3d]=%08x\n", EV_NS(Indent (indent + 1)), ii, pe_type[ii]);

	fprintf (fout, "%sEnd of test_head_struct::DebugDump()\n", EV_NS(Indent (indent)));
};				       /* DebugDump() */


void tester_config_struct::
Init ()
{
    full_config_loaded = FALSE;

    tester_type = 0;
    test_head = 0;
    max_test_head =  0;
    split_mem =  FALSE;
    EX2HFi_adapter_name[0] = '\0';
    EX2HFi_adapter_rev = 0;

    for (int hd = 0; hd < MAX_TEST_HEAD; hd++)
	head[hd].Init ();

    /* initialize analog data */
    int ii = 0;
    for (ii = 0; ii < MAX_DPS_CONTROLLERS_ARRAYSIZE; ii++) // Assure we init the entire allocated array.
	ps_type[ii] = EVd_BD_NOT_INSTALLED;

    for (ii = 0; ii < MAX_QUAD; ii++) {
	quad_used[ii] = FALSE;
    }

    for( ii = 0; ii < EV_NUM_LOGIC_PINS/32; ii++ )
       digital_pin_used[ii] = 0;

    for (ii = 0; ii < TOTAL_TIMING_SETS; ii++)
	time_sets[ii] = FALSE;

    for (ii = 0; ii < MAX_TESTER_PINS / PINS_PER_DPM; ii++)
	DPM_size[ii] = 0;
    for (ii = 0; ii < MAX_CPM_BOARDS; ii++)
	CPM_size[ii] = 0;
    CPM.min = DPM.min = DWSM.min = RLM.min = 0;
    CPM.max = DPM.max = DWSM.max = RLM.max = 0;

    for (ii = 0; ii < MAX_TESTER_PINS/PINS_PER_TSEQ; ii++)
	tsint_used[ii] = FALSE;



    diag_mode = FALSE;
    hw_features = NO_HWFEATURES;  /* no valid hardware features until set */
    user_controls_low = 0;

    PpmuInFIMode = FALSE;
    hsio_setup.Init();
};				       /* Init() */




void tester_config_struct::
DebugDump (FILE * fout, unsigned int indent, const char *section)
const
{
    fprintf (fout, "%stester_config_struct::DebugDump(), this=%0*tx, sizeof=%zd\n", EV_NS(Indent (indent)), int(sizeof(this)<<1), (uintptr_t)this, sizeof (*this));//32_to_64 portion
	fprintf (fout, "%sfull_config_loaded=%s\n", EV_NS(Indent (indent + 1)), EV_NS(BooleanName(full_config_loaded)));
	fprintf (fout, "%stester_type=%d\n", EV_NS(Indent (indent + 1)), tester_type);
	fprintf (fout, "%sbaseline=%d\n", EV_NS(Indent (indent + 1)), baseline);
	fprintf (fout, "%stest_head=%d\n", EV_NS(Indent (indent + 1)), test_head);
	fprintf (fout, "%smax_test_head=%d\n", EV_NS(Indent (indent + 1)), max_test_head);
	fprintf (fout, "%ssplit_mem=%s\n", EV_NS(Indent (indent + 1)), EV_NS(BooleanName (split_mem)));

	/* initialize tester head data */
	for (int hd = 0; hd < MAX_TEST_HEAD; hd++) {
	    fprintf (fout, "%shead[%d]:\n", EV_NS(Indent (indent + 1)), hd);
	    head[hd].DebugDump (fout, indent + 2, section);
	}

	/* initialize analog data */
        int ii = 0;
	for (ii = 0; ii < MAX_DPS_CONTROLLERS; ii++)
	    fprintf (fout, "%sps_type[%d]=%d\n", EV_NS(Indent (indent + 1)), ii, ps_type[ii]);

	for (ii = 0; ii < MAX_QUAD; ii++)
	    fprintf (fout, "%sQuad %d: \tquad_used=%s\n", EV_NS(Indent (indent + 1)), ii, EV_NS(BooleanName (quad_used[ii])));

	for (ii = 0; ii < EV_NUM_LOGIC_PINS/32; ii++)
	    fprintf (fout, "%sDigitalPinUsed [%d]: \t=0x%x\n", EV_NS(Indent (indent + 1)), ii, digital_pin_used[ii]);

	for (ii = 0; ii < TOTAL_TIMING_SETS; ii++)
	    fprintf (fout, "%stime_sets[%d]=%s\n", EV_NS(Indent (indent + 1)), ii, EV_NS(BooleanName (time_sets[ii])));


	for (ii = 0; ii <  MAX_TESTER_PINS / PINS_PER_DPM; ii++)
	    fprintf (fout, "%sDPM_size[%d]=%d\n", EV_NS(Indent (indent + 1)), ii, DPM_size[ii]);
	for (ii = 0; ii < MAX_CPM_BOARDS; ii++)
	    fprintf (fout, "%sCPM_size[%d]=%d\n", EV_NS(Indent (indent + 1)), ii, CPM_size[ii]);

	fprintf (fout, "%sCPM  Min=%6d\tmax=%6d\n", EV_NS(Indent (indent + 1)), CPM.min, CPM.max);
	fprintf (fout, "%sDPM  Min=%6d\tmax=%6d\n", EV_NS(Indent (indent + 1)), DPM.min, DPM.max);
	fprintf (fout, "%sDWSM  Min=%6d\tmax=%6d\n", EV_NS(Indent (indent + 1)), DWSM.min, DWSM.max);
	fprintf (fout, "%sRLM  Min=%6d\tmax=%6d\n", EV_NS(Indent (indent + 1)), RLM.min, RLM.max);

	for (ii = 0; ii < 4; ii++)
	    fprintf (fout, "%stsint_used[%d]=%s\n", EV_NS(Indent (indent + 1)), ii, EV_NS(BooleanName (tsint_used[ii])));

	fprintf (fout, "%shw_features=%x\n", EV_NS(Indent (indent + 1)), (int)hw_features);

    fprintf (fout, "%sEnd of tester_config_struct::DebugDump()\n", EV_NS(Indent (indent)));
};				       /* DebugDump() */

/* *************************************************
	Initialize system_config_struct
   ************************************************* */

void system_config_struct::
Init()
{
    tester_config.Init ();	/* initialize the config summary portion */
}

/* *************************************************
	  debug dump routines for
	the summary configuration
   ************************************************* */

void
#ifdef PHASE_EXEC_LIB 
ev_dump_bd_array (FILE *fout, unsigned int indent, const char *, evC_board_id_array_t bd_array)
#else
ev_dump_bd_array (FILE *, unsigned int , const char *, evC_board_id_array_t )
#endif
{
#ifdef PHASE_EXEC_LIB

    fprintf (fout, "%sRegister Category                     Crate Head TPA Instance UnitPerBd BoardType      Var Rev S/N    Part No. Status        Error\n", EV_NS(ev_Indent(indent+1)));
    for (int ii = 0; ii < MAX_BOARDS_PER_SYS; ii++) {
	fprintf (fout, "%s%4d %-5d %-4d %-3d %-8d %-9d %-3d %-3d %-6d %-3d-%-4d %-5s\n",
		 EV_NS(ev_Indent(indent+1)), bd_array[ii].reg,
		 bd_array[ii].crate_type, bd_array[ii].head, bd_array[ii].tpa,
		 bd_array[ii].instance, bd_array[ii].chnls_per_bd, bd_array[ii].var, bd_array[ii].rev,
		 bd_array[ii].serial_num, bd_array[ii].prefix, bd_array[ii].base, 
		 EV_NS(evR_get_boolean((int32)bd_array[ii].error)));
    }
#endif
}

void system_config_struct::
#ifdef PHASE_EXEC_LIB
DebugDump (FILE *fout, unsigned int indent, const char *section)
const
#else
DebugDump (FILE *, unsigned int , const char *)
const
#endif
{
#ifdef PHASE_EXEC_LIB

    fprintf (fout, "%ssystem_config_struct::DebugDump. sizeof(system_config_struct)=%d, this=%p\n", EV_NS(ev_Indent(indent)), int(sizeof(this)<<1), this);
	if (ev_DumpEnable (fout, section, "user", "Tester Hardware Configuration")) tester_config.DebugDump(fout, indent+1, section);
	if (ev_DumpEnable (fout, section, "hdw", "Tester Hardware Board Configuration")) ev_dump_bd_array(fout, indent+1, section, (evC_board_id_array_t)bd_array);
    fprintf (fout, "%sEnd of system_config_struct::DebugDump\n", EV_NS(ev_Indent(indent)));

#endif
}

