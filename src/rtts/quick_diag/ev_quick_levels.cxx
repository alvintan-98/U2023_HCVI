
/* *****************************************************************************
    Copyright (C) LTX 1991.  All rights reserved.      

    File: ev_quick_levels.cxx

    Created:  Michael P. Bruno,  Date 7-9-91.

    Purpose: RTTS routine for system quick diagnostic pin levels test.

    Example:

    Performance:

    Bugs:

    Limitations and Side Effects:

    Coding and Maintenance Information:

    History:
         7/09/91 -mpb- Converted from Pascal/Micromaster tester language to C/enVision(TM).
         8/08/91 -mpb- Converted to C++.
	 9/21/91 -mpb- All levels except for CVL/CVH are now functional.
	 9/23/91  TRK  Added new CVH/CVL tests.
	 9/23/91 -mpb- Added TH2 select.
	10/09/91 -mpb- Removed levels statements in CVL/CVH.  Added VI mapping save.
		       Added temporary extra writes to FTLSM in DVH, DVL, and VREF.
	12/03/91 -mpb- Removed extra FTLSM writes.
	10/22/92 -mpb- Removed testhead specific case statements.
	 5/07/94 -mpb- Updated syntax of ev_voltage_pmu statements.
	06-17-97  vas  Revised for improved register R/W handling (SPR LTXtr11584)

   ***************************************************************************** */
#include <stdio.h>
#include "q_diag_dat.h"
#include <tpa_context.h>

extern void ev_qdiag_breakpoint(char *file, unsigned32 line);

#ifdef MM
// ******************************************************************************
// * Micromaster RTTS
// ******************************************************************************
void tr_quick_levels(q_diag_l_rstruct *values, int32 ttype)
{ 
    int32 counter, ppin;
    tr_float_t reg_value;
    tr_float_t reading;
    int32 pmu_save[4];
    static int32 head_number = cxt->test_head;

    for (counter = 0; counter < 4; counter++)
    {
        pmu_save[counter] = cxt->pmu_config[counter];  // Save VI mapping
        cxt->pmu_config[counter] = 0;  // Set all VI's mapped to VI 0.
    }

    if (ttype == DVL_TEST)
        TR_DEBUG1(EV_QUICK_DIAG,  BIT_0, 0,"\n   Testing Pin Levels On Test Head %d...", head_number);

    int32 allpins = tr_grp_alloc((tr_tpa_number)(cxt->this_tpa), TR_NULL_GROUP);   // allocate any pin_group number
    for (counter = 0; counter < PINS_PER_TPA; counter++)
	tr_grp_change((tr_tpa_number)(cxt->this_tpa), allpins, TR_NO_INT, counter);  // append to the end
    int *ptr = NULL;

    evPinIterator Loop(allpins);
    switch (ttype)
    {
	case DVL_TEST:
            TR_DEBUG1(EV_QUICK_DIAG, BIT_0, 0, "     Testing DVL, Test Head %d...", head_number);
	    evReg.Write(VIMDE, 0, 0x0000);

	    Loop.SetPgid(allpins);
	    while ((ppin = Loop.Next()) != TR_NULL_PIN)
	    {
		evSinglePinIterator SLoop(ppin);
		if (SLoop.Next() != TR_NULL_PIN)
		{
	 	    evReg.Write(FTLSC, ppin, 0x057A);  // *** PIN_MODE ([ppin], ANRZ, MASK, OFF).
		    evReg.Write(RELSC, ppin, 0x00AE);
		    tr_connect(ppin, DCL | ADC, 0.001);
		    tr_write_b(PEREL, ppin, 0x000000E0);  // *** Driver ON, Load OFF
		    evReg.Write(FTLSM, ppin, 0x0006);  // *** Driver ON, LO
		    tr_write_f(PRDVH, ppin, 6.5);
		    reg_value = 5.0;
		    int count = 0;
		    do
		    {
			tr_write_f(PRDVL, ppin, reg_value);
			reading = ev_measure_voltage_adc((tr_tpa_number)0, ppin, 8.0, 0.001, TR_NO_INT, 1);
			values->plev[ppin][count] = reading;

			TR_DEBUG3(EV_QUICK_DIAG,  BIT_5, 0,"             DVL,  Pin %d.  Applied V = %fV, measured V = %fV.", ppin, reg_value, reading);


			if (((reading < reg_value - 1.0) || (reading > reg_value + 1.0)) && (TR_DEBUG(EV_QUICK_DIAG, BIT_23, 0))) 
			{
			    TR_DEBUG3(EV_QUICK_DIAG,  BIT_0, 0," *****ERROR  DVL,  Pin %d.  Applied V = %fV, measured V = %fV.", ppin, reg_value, reading);
			    ev_qdiag_breakpoint(__FILE__, __LINE__);
			}
			else if (TR_DEBUG(EV_QUICK_DIAG, BIT_29, 0))
			    ev_qdiag_breakpoint(__FILE__, __LINE__);

			reg_value -= 3.2;
			count++;
		    }
		    while (reg_value >= -2.0);
		tr_disconnect(ppin, ALL_RELAYS, 0.001);
		}  // *** if valid pin
	    }  // *** while valid pin
	break;
	case DVH_TEST:
	    TR_DEBUG1(EV_QUICK_DIAG,  BIT_0, 0,"     Testing DVH, Test Head %d...", head_number);

	    Loop.SetPgid(allpins);
	    while ((ppin = Loop.Next()) != TR_NULL_PIN)
	    {
		evSinglePinIterator SLoop(ppin);
		if (SLoop.Next() != TR_NULL_PIN)
		{
		    evReg.Write(FTLSC, ppin, 0x057A);  // *** PIN_MODE ([ppin], ANRZ, MASK, OFF).
		    evReg.Write(RELSC, ppin, 0x00AE);
		    tr_connect(ppin, DCL | ADC, 0.001);
		    evReg.Write(PEREL, ppin, 0x000000E0);  // *** Driver ON, Load OFF
		    evReg.Write(FTLSM, ppin, 0x0005);  // *** Driver ON, HI
		    reg_value = 6.0;
		    int count = 0;
		    do 
		    {
			tr_write_f(PRDVH, ppin, reg_value);
			reading = ev_measure_voltage_adc((tr_tpa_number)0, ppin, 8.0, 0.001, TR_NO_INT, 1);
			values->plev[ppin][count] = reading;

			TR_DEBUG3(EV_QUICK_DIAG,  BIT_5, 0,"             DVH,  Pin %d.  Applied V = %fV, measured V = %fV.", ppin, reg_value, reading);


			if (((reading < reg_value - 1.0) || (reading > reg_value + 1.0)) && (TR_DEBUG(EV_QUICK_DIAG, BIT_23, 0))) 
                        {
			    TR_DEBUG3(EV_QUICK_DIAG,  BIT_0, 0," *****ERROR  DVH,  Pin %d. Applied V = %fV, measured V = %fV.", ppin, reg_value, reading);
                            ev_qdiag_breakpoint(__FILE__, __LINE__);
                        }
                        else if (TR_DEBUG(EV_QUICK_DIAG, BIT_29, 0))
                            ev_qdiag_breakpoint(__FILE__, __LINE__);


			reg_value -= 3.2;
			count++;
		    }
		    while (reg_value >= -2.0);
		    tr_disconnect(ppin, ALL_RELAYS, 0.001);
		}  // *** if valid pin
	    }  // *** while valid pin
	break;

	case CVL_TEST:
	    TR_DEBUG1(EV_QUICK_DIAG,  BIT_0, 0,"     Testing CVL, Test Head %d...", head_number);
	    {
	    q_diag_c_rstruct *comp_vals;
	    comp_vals = (q_diag_c_rstruct *)values;

	    Loop.SetPgid(allpins);
	    while ((ppin = Loop.Next()) != TR_NULL_PIN)
	    {
		evSinglePinIterator SLoop(ppin);
		if (SLoop.Next() != TR_NULL_PIN)
		{
	       
		/* Don't Touch Below This Line */
		    evReg.Write(FTLSC, ppin, 0x054A);
		    evReg.Write(FTLSM, ppin, 0xA);      // Drive OFF and LOW 
		    evReg.Write(PEREL, ppin, 0xA00EFFFC);
		/* Don't Touch Above This Line */

		    tr_write_f(PRDVL, ppin, 0.0);
		    tr_write_f(PRDVH, ppin, 5.0);
		    tr_write_f(PRCVL, ppin, 0.0);
		    tr_write_f(PRCVH, ppin, 0.0);
		    tr_write_f(PRREF, ppin, -1.0);
		    evReg.Write(PRILR, ppin, 0x8000);
		    tr_write_f(PRIOL, ppin, 10e-3);
		    evReg.Write(PRIHR, ppin, 0x8000);
		    tr_write_f(PRIOH, ppin, -10e-3);
		    ev_delay(0.015);

		    int debug_val = tr_read_b(REDDR, ppin);
		    TR_DEBUG2(EV_QUICK_DIAG, BIT_5, 0, "             CVL,  Pin %d  @0.0V.  Expect LOW,  Data = %X", ppin, debug_val);
		    if ( ! tr_test_pins( (tr_tpa_number)0 , ppin , LS_LOW ))
		    {
			TR_DEBUG1(EV_QUICK_DIAG, BIT_5, 0, "             PIN %d FAIL comparitor not responding with a LOW",ppin);
			comp_vals->pass[ppin][0] = TRUE;
		    }

		    else
		        comp_vals->pass[ppin][0] = FALSE;
		    
		    if (TR_DEBUG(EV_QUICK_DIAG, BIT_25, 0))
			ev_qdiag_breakpoint (  __FILE__ , __LINE__ );
	       
		    tr_write_f(PRCVH, ppin, 5.0);
		    tr_write_f(PRREF, ppin, 1.0);
		    ev_delay(0.015);
		    
		    debug_val = tr_read_b(REDDR, ppin);
		    TR_DEBUG2(EV_QUICK_DIAG, BIT_5, 0, "             CVL,  Pin %d  @0.0V.  Expect FLOAT,  Data = %X", ppin, debug_val);
		    if ( ! tr_test_pins( (tr_tpa_number)0 , ppin , LS_FLOAT ))
		    {
			TR_DEBUG1(EV_QUICK_DIAG, BIT_5, 0, "             PIN %d FAIL comparitor not responding with a FLOAT",ppin);
			comp_vals->pass[ppin][1] = TRUE;
		    }
		    else
			comp_vals->pass[ppin][1] = FALSE;
		 
		    if (TR_DEBUG(EV_QUICK_DIAG, BIT_25, 0))
			ev_qdiag_breakpoint (  __FILE__ , __LINE__ );
	       
		    tr_write_f(PRCVL, ppin, 4.0);
		    tr_write_f(PRCVH, ppin, 5.0);
		    tr_write_f(PRREF, ppin, 3.0);
		    ev_delay(0.015);
	       
		    debug_val = tr_read_b(REDDR, ppin);
		    TR_DEBUG2(EV_QUICK_DIAG, BIT_5, 0, "             CVL,  Pin %d  @4.0V.  Expect LOW,  Data = %X", ppin, debug_val);
		    if ( ! tr_test_pins( (tr_tpa_number)0 , ppin , LS_LOW ))
		    {
			TR_DEBUG1(EV_QUICK_DIAG, BIT_5, 0, "             PIN %d FAIL comparitor not responding with a LOW",ppin);
			comp_vals->pass[ppin][2] = TRUE;
		    }
		    else
			comp_vals->pass[ppin][2] = FALSE;
	       	       
		    if (TR_DEBUG(EV_QUICK_DIAG, BIT_25, 0))
			ev_qdiag_breakpoint (  __FILE__ , __LINE__ );
	       
		    tr_write_f(PRCVL, ppin, 4.0);
		    tr_write_f(PRCVH, ppin, 6.0);
		    tr_write_f(PRREF, ppin, 5.0);
		    ev_delay(0.015);

		    debug_val = tr_read_b(REDDR, ppin);
		    TR_DEBUG2(EV_QUICK_DIAG, BIT_5, 0, "             CVL,  Pin %d  @4.0V.  Expect FLOAT,  Data = %X", ppin, debug_val);
		    if ( ! tr_test_pins( (tr_tpa_number)0 , ppin , LS_FLOAT ))
		    {
			TR_DEBUG1(EV_QUICK_DIAG, BIT_5, 0, "             PIN %d FAIL comparitor not responding with a FLOAT",ppin);
			comp_vals->pass[ppin][3] = TRUE;
		    }
		    else
			comp_vals->pass[ppin][3] = FALSE;

		    if (TR_DEBUG(EV_QUICK_DIAG, BIT_25, 0))
			ev_qdiag_breakpoint (  __FILE__ , __LINE__ );
	       
		}  // *** if valid pin
	    }  // *** while valid pin
	    }
	break;

	case CVH_TEST:
	    TR_DEBUG1(EV_QUICK_DIAG,  BIT_0, 0,"     Testing CVH, Test Head %d...", head_number);

	    {
	    q_diag_c_rstruct *comp_vals;
	    comp_vals = (q_diag_c_rstruct *)values;

	    Loop.SetPgid(allpins);
	    while ((ppin = Loop.Next()) != TR_NULL_PIN)
	    {
		evSinglePinIterator SLoop(ppin);
		if (SLoop.Next() != TR_NULL_PIN)
		{

		/* Don't Touch Below This Line */
		    evReg.Write(FTLSC, ppin, 0x054A);
		    evReg.Write(FTLSM, ppin, 0xA);      // Drive OFF and LOW 
		    evReg.Write(PEREL, ppin, 0xA00EFFFC);
		/* Don't Touch Above This Line */
	  
		    tr_write_f(PRDVL, ppin, 0.0);
		    tr_write_f(PRDVH, ppin, 5.0);
		    tr_write_f(PRCVL, ppin, -2.0);
		    tr_write_f(PRCVH, ppin, 0.0);
		    tr_write_f(PRREF, ppin, 1.0);
		    evReg.Write(PRILR, ppin, 0x8000);
		    tr_write_f(PRIOL, ppin, 10e-3);
		    tr_write_b(PRIHR, ppin, 0x8000);
		    tr_write_f(PRIOH, ppin, -10e-3);
		    ev_delay(0.015);
	  
		    int debug_val = tr_read_b(REDDR, ppin);
		    TR_DEBUG2(EV_QUICK_DIAG, BIT_5, 0, "             CVH,  Pin %d  @0.0V.  Expect HIGH,  Data = %X", ppin, debug_val);
		    if ( ! tr_test_pins( (tr_tpa_number)0 , ppin , LS_HIGH ))
		    {
			TR_DEBUG1(EV_QUICK_DIAG, BIT_5, 0, "             PIN %d FAIL comparitor not responding with a HIGH",ppin);
			comp_vals->pass[ppin][0] = TRUE;
		    }
		    else
			comp_vals->pass[ppin][0] = FALSE;
	  
	  
		    if (TR_DEBUG(EV_QUICK_DIAG, BIT_25, 0))
			ev_qdiag_breakpoint (  __FILE__ , __LINE__ );
	  
		    tr_write_f(PRREF, ppin, -1.0);
		    ev_delay(0.015);
	  
		    debug_val = tr_read_b(REDDR, ppin);
		    TR_DEBUG2(EV_QUICK_DIAG, BIT_5, 0, "             CVH,  Pin %d  @0.0V.  Expect FLOAT,  Data = %X", ppin, debug_val);
		    if ( ! tr_test_pins( (tr_tpa_number)0 , ppin , LS_FLOAT ))
		    {
			TR_DEBUG1(EV_QUICK_DIAG, BIT_5, 0, "             PIN %d FAIL comparitor not responding with a FLOAT",ppin);
			comp_vals->pass[ppin][1] = TRUE;
		    }
		    else
			comp_vals->pass[ppin][1] = FALSE;
	  
		    if (TR_DEBUG(EV_QUICK_DIAG, BIT_25, 0))
			ev_qdiag_breakpoint (  __FILE__ , __LINE__ );
	  
		    tr_write_f(PRCVL, ppin, 5.0);
		    tr_write_f(PRCVH, ppin, 0.0);
		    tr_write_f(PRREF, ppin, 6.0);
		    ev_delay(0.015);

		    debug_val = tr_read_b(REDDR, ppin);
		    TR_DEBUG2(EV_QUICK_DIAG, BIT_5, 0, "             CVH,  Pin %d  @5.0V.  Expect HIGH,  Data = %X", ppin, debug_val);
		    if ( ! tr_test_pins( (tr_tpa_number)0 , ppin , LS_HIGH ))
		    {
			TR_DEBUG1(EV_QUICK_DIAG, BIT_5, 0, "             PIN %d FAIL comparitor not responding with a HIGH",ppin);
			comp_vals->pass[ppin][2] = TRUE;
		    }
		    else
			comp_vals->pass[ppin][2] = FALSE;
	  
		    if (TR_DEBUG(EV_QUICK_DIAG, BIT_25, 0))
			ev_qdiag_breakpoint (  __FILE__ , __LINE__ );
	  
		    tr_write_f(PRCVL, ppin, 3.0);
		    tr_write_f(PRCVH, ppin, 5.0);
		    tr_write_f(PRREF, ppin, 4.0);
		    ev_delay(0.015);

		    debug_val = tr_read_b(REDDR, ppin);
		        TR_DEBUG2(EV_QUICK_DIAG, BIT_5, 0, "             CVH,  Pin %d  @5.0V.  Expect FLOAT,  Data = %X", ppin, debug_val);
		    if ( ! tr_test_pins( (tr_tpa_number)0 , ppin , LS_FLOAT ))
		    {
			TR_DEBUG1(EV_QUICK_DIAG, BIT_5, 0, "             PIN %d FAIL comparitor not responding with a FLOAT",ppin);
			comp_vals->pass[ppin][3] = TRUE;
		    }
		    else
		      comp_vals->pass[ppin][3] = FALSE;

		    if (TR_DEBUG(EV_QUICK_DIAG, BIT_25, 0))
			ev_qdiag_breakpoint (  __FILE__ , __LINE__ );
	  
		}  // *** if valid pin
	    }  // *** while valid pin
	    }
	break;

	case ISRC_LO_TEST:
	case ISRC_HI_TEST:

	    if (ttype == ISRC_LO_TEST)
		TR_DEBUG1(EV_QUICK_DIAG,  BIT_0, 0,"     Testing ISRC_LO, Test Head %d...", head_number);
	    else
		TR_DEBUG1(EV_QUICK_DIAG,  BIT_0, 0,"     Testing ISRC_HI, Test Head %d...", head_number);

	    evReg.Write(ABGATE, 0, 0x0001);   // gate dc on

	    Loop.SetPgid(allpins);
	    while ((ppin = Loop.Next()) != TR_NULL_PIN)
	    {
		evSinglePinIterator SLoop(ppin);
		if (SLoop.Next() != TR_NULL_PIN)
		{
//		    ev_voltage_pmu(ppin, -1.0,  -1.0, 0.02, 0.2, APPLY, 0.001,0.0);
		    ev_voltage_pmu(ppin, -1.0,  -1.0, 0.02, -0.2, 0.2, APPLY, 0.001);

		    tr_connect(ppin, DCL | PMU, 0.001);
		    evReg.Write(PEREL, ppin, 0x000000F0);  // Turn loads ON
		    evReg.Write(FTLSC, ppin, 0x054A);

		    tr_write_f(PRDVL, ppin, -1.0);
		    tr_write_f(PRDVH, ppin,  5.0);
		    tr_write_f(PRREF, ppin,  2.0);
		    evReg.Write(FTLSM, ppin, 0xA);      // Drive OFF and LOW 

		    int count = 0;

		    if (ttype == ISRC_LO_TEST)
		    {
			reg_value = 1.7e-3;
			do
			{
			    evReg.Write(PRILR, ppin, 0x0000);
			    tr_write_f(PRIOL, ppin, reg_value);
			    ev_delay(0.001);

			    reading = -(ev_measure_current_pmu((tr_tpa_number)0, ppin, 0.002, 0.01, 1));
			    values->plev[ppin][count] = reading;

			    TR_DEBUG3(EV_QUICK_DIAG,  BIT_5, 0, "             ISRC_LO, Pin %d. Applied I = %f3.5mA,  Measured I = %f3.5mA.", ppin, (reg_value * 1000), (reading*1000));

			    if (TR_DEBUG(EV_QUICK_DIAG, BIT_28, 0))
				ev_qdiag_breakpoint(__FILE__, __LINE__);

			    reg_value -= 700e-6;
			    count++;
			}
			while (reg_value >= 0);
		    }
		    else  // High Range
		    {
			reg_value = 17.0e-3;
			do
			{
			    evReg.Write(PRILR, ppin, 0x8000);
			    tr_write_f(PRIOL, ppin, reg_value);
			    ev_delay(0.001);
			    reading = -(ev_measure_current_pmu((tr_tpa_number)0, ppin, 0.020, 0.01, 1));
			    values->plev[ppin][count] = reading;

			    TR_DEBUG3(EV_QUICK_DIAG,  BIT_5, 0, "             ISRC_HI, Pin %d. Applied I = %f3.5mA,  Measured I = %f3.5mA.", ppin, (reg_value * 1000), (reading*1000));

			    if (TR_DEBUG(EV_QUICK_DIAG, BIT_28, 0))
				ev_qdiag_breakpoint(__FILE__, __LINE__);

			    reg_value -= 7.0e-3;
			    count++;
			}
			while (reg_value >= 0);
		    }
		    tr_disconnect(ppin, ALL_RELAYS, 0.001);
		}  // *** if valid pin
	    }  // *** while valid pin
	break;

	case ISNK_LO_TEST:
	case ISNK_HI_TEST:
	    if (ttype == ISNK_LO_TEST)
		TR_DEBUG1(EV_QUICK_DIAG,  BIT_0, 0,"     Testing ISNK_LO, Test Head %d...", head_number);
	    else
		TR_DEBUG1(EV_QUICK_DIAG,  BIT_0, 0,"     Testing ISNK_HI, Test Head %d...", head_number);

	    evReg.Write(ABGATE, 0, 0x0001);   // gate dc on

	    Loop.SetPgid(allpins);
	    while ((ppin = Loop.Next()) != TR_NULL_PIN)
	    {
		evSinglePinIterator SLoop(ppin);
		if (SLoop.Next() != TR_NULL_PIN)
		{
//		    ev_voltage_pmu(ppin, 5.0,  5.0, 0.02, 0.2, APPLY, 0.001, 0.0);
		    ev_voltage_pmu(ppin, 5.0,  5.0, 0.02, -0.2, 0.2, APPLY, 0.001);

		    tr_connect(ppin, DCL | PMU, 0.001);
		    evReg.Write(PEREL, ppin, 0x000000F0);  // Turn loads ON
		    evReg.Write(FTLSC, ppin, 0x054A);

		    tr_write_f(PRDVL, ppin, -1.0);
		    tr_write_f(PRDVH, ppin,  5.0);
		    tr_write_f(PRREF, ppin,  2.0);
		    tr_write_f(PRIOL, ppin, 0.0);
		    evReg.Write(FTLSM, ppin, 0xA);      // Drive OFF and LOW 

		    int count = 0;

		    if (ttype == ISNK_LO_TEST)
		    {
			reg_value = -1.7e-3;
			do
			{
			    evReg.Write(PRIHR, ppin, 0x0000);
			    tr_write_f(PRIOH, ppin, reg_value);
			    ev_delay (0.001);

//			    reading = -(ev_measure_current_pmu(0, ppin, 0.002, 0.01, 1));
			    reading = -(ev_measure_current_pmu((tr_tpa_number)0, ppin, TR_AUTO_RANGE, 0.01, 1));
			    values->plev[ppin][count] = reading;

			    TR_DEBUG3(EV_QUICK_DIAG,  BIT_5, 0, "             ISNK_LO, Pin %d. Applied I = %f3.5mA,  Measured I = %f3.5mA.", ppin, (reg_value * 1000), (reading*1000));

			    if (TR_DEBUG(EV_QUICK_DIAG, BIT_28, 0))
				ev_qdiag_breakpoint(__FILE__, __LINE__);

			    reg_value += 700e-6;
			    count++;
			}
			while (reg_value <= 0);
		    }
		    else
		    {
			reg_value = -17.0e-3;
			do
			{
			    evReg.Write(PRIHR, ppin, 0x8000);
			    tr_write_f(PRIOH, ppin, reg_value);
			    ev_delay (0.001);
			    reading = -(ev_measure_current_pmu((tr_tpa_number)0, ppin, 0.020, 0.01, 1));
			    values->plev[ppin][count] = reading;

			    TR_DEBUG3(EV_QUICK_DIAG,  BIT_5, 0, "             ISNK_HI, Pin %d. Applied I = %f3.5mA,  Measured I = %f3.5mA.", ppin, (reg_value * 1000), (reading*1000));

			    if (TR_DEBUG(EV_QUICK_DIAG, BIT_28, 0))
				ev_qdiag_breakpoint(__FILE__, __LINE__);

			    reg_value += 7.0e-3;
			    count++;
			}                          
			while (reg_value <= 0);
		    }
		tr_disconnect(ppin, ALL_RELAYS, 0.001);
		}  // *** if valid pin
	    }  // *** while valid pin
	break;

	case VREF_TEST:
	    TR_DEBUG1(EV_QUICK_DIAG,  BIT_0, 0,"     Testing VREF, Test Head %d...", head_number);

            Loop.SetPgid(allpins);
            while ((ppin = Loop.Next()) != TR_NULL_PIN)
            {
                evSinglePinIterator SLoop(ppin);
                if (SLoop.Next() != TR_NULL_PIN)
		{
		    tr_connect(ppin, DCL | ADC, 0.001);
		    evReg.Write(PEREL, ppin, 0xA00EAFF8);     // *** PEREL_connect_meas.
		    evReg.Write(FTLSM, ppin, 0xA);      // Drive OFF and LOW 
		    tr_write_f(PRIOH, ppin, -5.0e-3);
		    tr_write_f(PRIOL, ppin,  5.0e-3);
		    tr_write_f(PRREF, ppin, 0.0);
		    reg_value = 6.0;
		    int count = 0;
		    do
		    {
			tr_write_f(PRREF, ppin, reg_value);
			ev_delay (0.001);
			reading = ev_measure_voltage_adc((tr_tpa_number)0, ppin, 8.0, 0.001, TR_NO_INT, 1);
			values->plev[ppin][count] = reading;

			TR_DEBUG3(EV_QUICK_DIAG,  BIT_5, 0,"             VREF, Pin %d.  Applied V = %fV, measured V = %fV.", ppin, reg_value, reading);

			if (TR_DEBUG(EV_QUICK_DIAG, BIT_29, 0))
			    ev_qdiag_breakpoint(__FILE__, __LINE__);

			reg_value -= 3.2;
			count++;
		    }
		    while (reg_value >= -2.0);
		    tr_disconnect(ppin, ALL_RELAYS, 0.001);
		}  // *** if valid pin
	    }  // *** while valid pin
	break;

      }  // switch (ttype)

    tr_grp_dealloc((tr_tpa_number)(cxt->this_tpa), allpins);

    for (counter = 0; counter < 4; counter++)
      cxt->pmu_config[counter] = pmu_save[counter];  // Restore VI mapping

}  // *** quick_levels

#endif		// *** ifdef MM
#ifdef NGM
// ******************************************************************************
// * NGM RTTS
// ******************************************************************************
int32 tr_quick_levels()
  {
    printf("Not Implemented at this time.\n");
    return(-1);
    
  }

#endif		// *** ifdef NGM

