/* *****************************************************************************
    Copyright (C) LTX 1991.  All rights reserved.      

    File: ev_quick_analog.cxx

    Created:  M. P. Bruno,  Date 7-15-91.

    Purpose: RTTS routine for system quick diagnostic analog levels test.

    Example:

    Performance:

    Bugs:

    Limitations and Side Effects:

    Coding and Maintenance Information:

    History: 
	 7/15/91 -mpb-	 Converted from Pascal/Micromaster tester language to C/enVision(TM).
	 8-6-91	.MED.	 Converted from quick_analog.c
	 8/07/91 -mpb-   Removed unneeded code and added VI and DDPS routines.
	 8/19/91 -mpb-   Added breakpoint feature. Replaced individual board resets with tr_system_reset.
			 Made VI test function correctly.  Removed all PASS/FAIL determination from this module.
	 9/04/91 -mpb-   Made DPS tests function.
	 9/21/91 -mpb-   Moved system reset to qdiag_exec.
	10/04/91 -mpb-   Fixed problems with Force I / Measure I and Force I / Measure V.
	11/01/91 -mpb-	 Fixed Force I / Measure V.
	12/03/91 -mpb-   Changed datalog to print V/I numbers as 1 - 4 instead of 0 - 3.
	12/10/91 -mpb-   Fixed problems with V/I mapping and DDPS4 failures.
	 4/06/92 -mpb-   Removed unneeded code from AMUX test.
	10/16/92 -mpb-   Removed testhead setup from this module to fix TH2 problems.
	 5/06/94 -mpb-   Added small increment to final PS current value to fix failures.
	06-17-97  vas    Revised for improved register R/W handling (SPR LTXtr11584)

   ***************************************************************************** */
#include <stdio.h>
#include <tpa_context.h>
#include <math.h>
#include <q_diag_dat.h>

extern void ev_qdiag_breakpoint(char *file, unsigned32 line);

// ***********************************************************************************************************
// ***********************************************************************************************************
// ***********************************************************************************************************
// ***********************************************************************************************************

#ifdef MM

// ******************************************************************************
// * Micromaster RTTS                                                           *
// ******************************************************************************
void tr_quick_analog( q_diag_rstruct *values)
{
    int32 reg_value, counter;
    tr_float_t reading;

    evReg.Write(ABGATE, 0, 0x0001);   // gate dc on

// ********************************************************************************
// ************************************* AMUX *************************************
// ********************************************************************************

    TR_DEBUG0(EV_QUICK_DIAG,  BIT_0, 0,"\n    Testing AMUX...");
    evReg.Write(AMSMD, 0, 0x0030);   // Connect dz to gnd.
    reg_value = 0x0200;             // Set first cal mode: 32V.
    for (counter = 0; counter < (sizeof(amux_cal_value) / sizeof(struct evq_cal_value_t)); counter++)
    {
	evReg.Write(AMCAL, 0, reg_value);
	ev_delay(0.01);

    reading = ev_measure_voltage_adc((tr_tpa_number)0, 0, fabs(amux_cal_value[0].range), 0.001, TR_NO_INT, 1);
	values->amux[counter] = reading;

	TR_DEBUG2(EV_QUICK_DIAG,  BIT_1, 0,"           Testing Cal voltage.  Expected %fV,  measures %fV.", amux_cal_value[counter].range, reading);

	if (TR_DEBUG(EV_QUICK_DIAG, BIT_31, 0))
	    ev_qdiag_breakpoint(__FILE__, __LINE__);

	reg_value += 0x0040;     //*** Set next cal mode.
    }   //*** for AMUX:counter.
    evReg.Write(AMCAL, 0, 0x000A);


// ********************************************************************************
// ************************************** VI **************************************
// ********************************************************************************

    TR_DEBUG0(EV_QUICK_DIAG,  BIT_0, 0,"\n    Testing VI''s...");
//    cxt->test_head = 0;
//    tpa_cxt_set(cxt->TCID());
    int32 pmu_save[4];
    for (counter = 0; counter < 4; counter++)
    {
	pmu_save[counter] = cxt->pmu_config[counter];  // Save VI mapping
	cxt->pmu_config[counter] = counter;  // Set default VI mapping
    }

    for (counter = 0; counter < 4; counter++) if (pmu_save[counter] == counter)
    {
	int32 pmu_num = counter * 64;

    // Force V, measure V
	evReg.Write(AMSMD, 0, 0x0030);   // Connect dz to gnd.
	evReg.Write(AMCAL, 0, 0x0183);   // Connect VIQ0 to Acal bus, open resistor.
	evReg.Write(AMSQ0, 0, counter + 0x4);  // Connect VI under test to Q0 cal bus.

	tr_float_t vi_voltage = -30.0;
	TR_DEBUG1(EV_QUICK_DIAG, BIT_0, 0,"\n     Testing Force V, Measure V on V/I %d", counter + 1);

	ev_voltage_pmu(pmu_num, vi_voltage, vi_voltage, 0.2 ,TR_NO_FLOAT,
                       TR_NO_FLOAT , APPLY, 0.01);
	int tstcnt = 0;
	evReg.Write(VIMDE, pmu_num, (tr_read_b(VIMDE, pmu_num) & 0xBFFF) | 0x2080);   // Switch reference to DZ.
	while (vi_voltage <= 30.1)
	{
	    ev_voltage_pmu(pmu_num, vi_voltage, vi_voltage,
                           TR_NO_FLOAT, 0.2, TR_NO_FLOAT ,  TR_NO_INT, 0.1);

	    reading = ev_measure_voltage_pmu((tr_tpa_number)0, pmu_num, vi_voltage, 0.001, 1);
	    values->vi[counter].vi_FV_MV[tstcnt++] = reading;
	    TR_DEBUG3(EV_QUICK_DIAG,  BIT_2, 0,"           Testing VI %d.  Forced V = %fV, measured V = %fV.", counter + 1, vi_voltage, reading);

	    if (TR_DEBUG(EV_QUICK_DIAG, BIT_31, 0))
		ev_qdiag_breakpoint(__FILE__, __LINE__);

	    vi_voltage += 4.0;
	}
	ev_voltage_pmu(pmu_num, 0.0, 0.2, TR_NO_FLOAT, 0.2,
                       TR_NO_FLOAT , REMOVE, 0.01);

    // Force V, measure I
	evReg.Write(AMDIF, 0, 0xC30A);   // No connections to LTX measure bus, measure I.
	evReg.Write(AMCAL, 0, 0x0083);   // Connect VIQ0 to Acal bus, 1K Ohm resistor.
	vi_voltage = -29.0;
	ev_voltage_pmu(pmu_num, -29.0, -29.0, TR_NO_FLOAT, 0.2,
                       TR_NO_FLOAT , APPLY, 0.01);
	TR_DEBUG1(EV_QUICK_DIAG,  BIT_0, 0,"     Testing Force V, Measure I on V/I %d", counter + 1);

	tstcnt = 0;
	while (vi_voltage <= 30.1)
	{
	    ev_voltage_pmu(pmu_num, vi_voltage, vi_voltage,
                           TR_NO_FLOAT, 0.2, TR_NO_FLOAT , TR_NO_INT, 0.01);
	    evReg.Write(VIMDE, pmu_num, (tr_read_b(VIMDE, pmu_num) & 0xBFFF));   // Switch reference to DZ.
	    reading = ev_measure_current_pmu((tr_tpa_number)0, pmu_num, (vi_voltage/1000), 0.01, 1);
	    values->vi[counter].vi_FV_MI[tstcnt++] = reading;
	    TR_DEBUG3(EV_QUICK_DIAG,  BIT_2, 0,"           Testing VI %d.  Forced V = %fV, measured I = %fmA, R = 1K.", counter + 1, vi_voltage, (reading * 1000));

	    if (TR_DEBUG(EV_QUICK_DIAG, BIT_31, 0))
		ev_qdiag_breakpoint(__FILE__, __LINE__);

	    vi_voltage += 4.0;
	}
        ev_voltage_pmu(pmu_num, 0.0, 0.2, TR_NO_FLOAT, 0.2,
                       TR_NO_FLOAT , REMOVE, 0.01);

    // Force I, measure I
	evReg.Write(AMDIF, 0, 0xC30A);   // No connections to LTX measure bus, measure I
	evReg.Write(AMCAL, 0, 0x0043);   // Connect VIQ0 to Acal bus, 10 Ohm resistor
	tr_float_t vi_current = -0.2;
	ev_current_pmu(pmu_num, -0.2, TR_NO_FLOAT, TR_NO_FLOAT, -3.0, 3.0, POWER_UP, 0.01);
	TR_DEBUG1(EV_QUICK_DIAG, BIT_0, 0,"     Testing Force I, Measure I on V/I %d", counter + 1);

	tstcnt = 0;
	while (vi_current <= 0.2001)
	{
	    ev_current_pmu(pmu_num, vi_current, vi_current, 8.0, -3.0, 3.0, APPLY, 0.01);
	    reading = ev_measure_current_pmu((tr_tpa_number)0, pmu_num, vi_current, 0.01, 1);
	    values->vi[counter].vi_FI_MI[tstcnt++] = reading;
	    TR_DEBUG3(EV_QUICK_DIAG,  BIT_2, 0,"           Testing VI %d.  Forced I = %fmA, measured I = %fmA.", counter + 1, (vi_current*1000), (reading * 1000));

	    if (TR_DEBUG(EV_QUICK_DIAG, BIT_31, 0))
		ev_qdiag_breakpoint(__FILE__, __LINE__);

	    vi_current += 0.03;
	}
	ev_current_pmu(pmu_num, 0.0, TR_NO_FLOAT, TR_NO_FLOAT, -3.0, 3.0, REMOVE, 0.01);

    // Force I, measure V
	evReg.Write(AMDIF, 0, 0xC309);   // No connections to LTX measure bus, measure V
	vi_current = -0.19;
	ev_current_pmu(pmu_num, -0.19, TR_NO_FLOAT, TR_NO_FLOAT, -3.0, 3.0, POWER_UP, 0.01);
	TR_DEBUG1(EV_QUICK_DIAG, BIT_0, 0,"     Testing Force I, Measure V on V/I %d", counter + 1);

	tr_float_t vrange = vi_current * 10;
	tstcnt = 0;
	while (vi_current <= 0.2001)
	{
	    ev_current_pmu(pmu_num, vi_current, vi_current, vrange, -3.0, 3.0, APPLY, 0.01);
	    reading = ev_measure_voltage_pmu((tr_tpa_number)0, pmu_num, vrange, 0.001, 1);
	    values->vi[counter].vi_FI_MV[tstcnt++] = reading;
	    TR_DEBUG3(EV_QUICK_DIAG,  BIT_2, 0,"           Testing VI %d.  Forced I = %fmA, measured V = %fV, R = 10.", counter + 1, (vi_current*1000), reading);

	    if (TR_DEBUG(EV_QUICK_DIAG, BIT_31, 0))
		ev_qdiag_breakpoint(__FILE__, __LINE__);

	    vi_current += 0.03;
	}
	ev_current_pmu(pmu_num, 0.0, TR_NO_FLOAT, TR_NO_FLOAT, -3.0, 3.0, REMOVE, 0.01);

    // Voltage clamps
	evReg.Write(AMCAL, 0, 0x0083);   // Connect VIQ0 to Acal bus, 1K Ohm resistor
	tr_float_t vi_clamp = -30.0;
	ev_current_pmu(pmu_num, -0.035, TR_NO_FLOAT, TR_NO_FLOAT, -3.0, 3.0, APPLY, 0.01);
	evReg.Write(VIMDE, pmu_num, 0xE080);
	TR_DEBUG1(EV_QUICK_DIAG, BIT_0, 0,"     Testing V Clamp on V/I %d", counter + 1);

	tstcnt = 0;
	while (vi_clamp <= 30.1)
	{
	    if (vi_clamp > 0)
		ev_current_pmu(pmu_num, 0.035, 0.035, vi_clamp, -vi_clamp, vi_clamp, TR_NO_INT, 0.01);
	    else
		ev_current_pmu(pmu_num, -0.035, -0.035, vi_clamp, vi_clamp, -vi_clamp, TR_NO_INT, 0.01);
            reading = ev_measure_voltage_pmu((tr_tpa_number)0, pmu_num, vi_clamp, 0.001, 1);
            values->vi[counter].vi_VCLAMP[tstcnt++] = reading;
            TR_DEBUG3(EV_QUICK_DIAG,  BIT_2, 0,"           Testing VI %d.  V Clamp = %fV, measured V = %fV.", counter + 1, vi_clamp, reading);

            if (TR_DEBUG(EV_QUICK_DIAG, BIT_31, 0))
                ev_qdiag_breakpoint(__FILE__, __LINE__);

            vi_clamp += 4.0;
	}
	ev_current_pmu(pmu_num, 0.0, TR_NO_FLOAT, TR_NO_FLOAT, -3.0, 3.0, REMOVE, 0.01);

    // Current clamp
    evReg.Write(AMDIF, 0, 0xC30A);   // No connections to LTX measure bus, measure I.
        evReg.Write(AMCAL, 0, 0x0043);   // Connect VIQ0 to Acal bus, 10 Ohm resistor.

	TR_DEBUG1(EV_QUICK_DIAG, BIT_0, 0,"     Testing I Clamp on V/I %d", counter + 1);
	vi_clamp = -0.2;
	ev_voltage_pmu(pmu_num, -3.0, -3.0, TR_NO_FLOAT, -0.2,
                       TR_NO_FLOAT , APPLY, 0.01);
	tstcnt = 0;
	while (vi_clamp <= 0.0)
	{
	    ev_voltage_pmu(pmu_num, -3.0, -3.0, TR_NO_FLOAT, vi_clamp,
                           TR_NO_FLOAT , TR_NO_INT, 0.01);
	    evReg.Write(VIMDE, pmu_num, (tr_read_b(VIMDE, pmu_num) & 0xBFFF));   // Switch reference to DZ.
	    reading = ev_measure_current_pmu((tr_tpa_number)0, pmu_num, TR_NO_FLOAT, 0.01, 1);
	    values->vi[counter].vi_ICLAMP[tstcnt++] = reading;
	    TR_DEBUG3(EV_QUICK_DIAG,  BIT_2, 0,"           Testing VI %d.  I clamp = %fmA, measured I = %fmA.", counter + 1, (vi_clamp*1000), (reading * 1000));

	    if (TR_DEBUG(EV_QUICK_DIAG, BIT_31, 0))
		ev_qdiag_breakpoint(__FILE__, __LINE__);

	    vi_clamp += 0.03;
	}

	ev_voltage_pmu(pmu_num, 3.0, 3.0, TR_NO_FLOAT, 0.2,
                       TR_NO_FLOAT , APPLY, 0.01);
	while (vi_clamp <= 0.2)
	{
	    ev_voltage_pmu(pmu_num, 3.0, 3.0, TR_NO_FLOAT, vi_clamp,
                           TR_NO_FLOAT , TR_NO_INT, 0.01);
	    evReg.Write(VIMDE, pmu_num, (tr_read_b(VIMDE, pmu_num) & 0xBFFF));   // Switch reference to DZ.
	    reading = ev_measure_current_pmu((tr_tpa_number)0, pmu_num, TR_NO_FLOAT, 0.01, 1);
	    values->vi[counter].vi_ICLAMP[tstcnt++] = reading;
	    TR_DEBUG3(EV_QUICK_DIAG,  BIT_2, 0,"           Testing VI %d.  I clamp = %fmA, measured I = %fmA.", counter + 1, (vi_clamp*1000), (reading * 1000));

	    if (TR_DEBUG(EV_QUICK_DIAG, BIT_31, 0))
		ev_qdiag_breakpoint(__FILE__, __LINE__);

	    vi_clamp += 0.03;
	}
	ev_voltage_pmu(pmu_num, 0.0, 0.2, TR_NO_FLOAT, 0.2,
                       TR_NO_FLOAT , REMOVE, 0.01);
    }  // for VI:counter

    for (counter = 0; counter < 4; counter++)
      cxt->pmu_config[counter] = pmu_save[counter];  // Restore VI mapping

// ********************************************************************************
// ************************************** PS **************************************
// ********************************************************************************

    tr_float_t ps_voltage;
    tr_float_t ps_stop_voltage;
    tr_float_t ps_current;
    tr_float_t meas_range;
    tr_float_t resistor_value;

    evReg.Write(AMCAL, 0, 0x002A);        // Disconnect Cal loads.
    evReg.Write(AMDIF, 0, 0xC308);        // Disconnect just about everything on AMUX.
    evReg.Write(AMSMD, 0, 0x002B);        // Clear AMUX.
    evReg.Write(AMSQ0, 0, 0x0000);        // Disconnect VIs and DPS sense lines from Quad 0.
    evReg.Write(AMSQ1, 0, 0x0000);        // Disconnect VIs and DPS sense lines from Quad 1.
    evReg.Write(AMSQ2, 0, 0x0000);        // Disconnect VIs and DPS sense lines from Quad 2.
    evReg.Write(AMSQ3, 0, 0x0000);        // Disconnect VIs and DPS sense lines from Quad 3.


    evReg.Write(CBIWH, 1, 0x1800);       // Open all DCAL relays (including DZ).
    evReg.Write(CBIWL, 1, 0x1800); 
    evReg.Write(CBIWH, 2, 0x1800);  
    evReg.Write(CBIWL, 2, 0x1800);


    TR_DEBUG0(EV_QUICK_DIAG,  BIT_0, 0,"\n    Testing DPS's...");
//    evReg.Write(ABMDE, 0, 0x0170);  // Select TH 1.
    evReg.Write(AMSMD, 0, 0x000C);  // Connect.
//
//    if ((tpa_cf->th_impedance[2] != EV_NULL_CONFIG) && (tpa_cf->th_impedance[1] == EV_NULL_CONFIG)) 
//      {
//        evReg.Write(ABMDE, 0, 0x01D0);     // Select TH 2.
//        evReg.Write(AMSMD, 0, 0x000C);     // Connect.
//      }
//
    for (counter = 0; counter < 8; counter++) if (ev_conf.GetDpsType(counter) != EV_NULL_CONFIG)
    {
	int32 dps_num = counter + 256;
        if (ev_conf.GetDpsRanges(counter) == evR_dps800mA_ranges)
	    values->ps_config[counter] = 0;
	else if (ev_conf.GetDpsRanges(counter) == evR_dps4A3R_ranges)
	    values->ps_config[counter] = 1;
        else
	    values->ps_config[counter] = 2;

    // Force V, measure V.
        evReg.Write(PSMDE, dps_num, 0x0003);  // PS Hold mode off.
        evReg.Write(AMSMD, 0, 0x0003);        // Clear the AD board.
        evReg.Write(AMSMD, 0, 0x0030);        // Connect DZ to gnd.
        evReg.Write(PSREL, dps_num, 0x0C00);  // Cal loop on.
        evReg.Write(AMDIF, 0, 0xA21A + (0x0400 * counter));

     // Connect PS sense line to ACAL high, BDZ to low, and to LTX measure bus.
        tr_voltage_ps (dps_num, 0.0, 0.0, 0.8, APPLY, 0.01);
        evReg.Write(PSREL, dps_num, 0x0008);   // Disconnect PS from TH.
        evReg.Write(AMSMD, 0, 0x000C);         // Enable sense lines
        if (ev_conf.GetDpsRanges(counter) == evR_dps800mA_ranges)
	    ps_voltage = 16.0; 
	else
	    ps_voltage = 8.0;
	ps_stop_voltage = -(ps_voltage);

	TR_DEBUG1(EV_QUICK_DIAG, BIT_0, 0,"\n     Testing PS V output on PS%d", counter+1);
	int tstcnt = 0;
	while (ps_voltage >= ps_stop_voltage)
	{
	    tr_voltage_ps (dps_num, ps_voltage, 0.8, 0.8, TR_NO_INT, 0.01);
	    reading = ev_measure_voltage_adc((tr_tpa_number)0, dps_num, TR_AUTO_RANGE, 0.001, TR_NO_INT, 1);
	    values->ps[counter].ps_FV[tstcnt++] = reading;
	    TR_DEBUG3(EV_QUICK_DIAG,  BIT_3, 0,"           Testing PS%d.  Forced V = %fV, measured V = %fV.", counter+1, ps_voltage, reading);

	    if (TR_DEBUG(EV_QUICK_DIAG, BIT_30, 0))
		ev_qdiag_breakpoint(__FILE__, __LINE__);

	    ps_voltage -= 2.0;
	}
	tr_voltage_ps (dps_num, 0.0, 0.8, 0.8, REMOVE, 0.01);

    // Force V, measure I.
	if ((ev_conf.GetDpsRanges(counter) == evR_dps800mA_ranges) || (ev_conf.GetDpsRanges(counter) == evR_dps4A3R_ranges))
	    evReg.Write(PSREL, dps_num, 0x0F00);  // Cal loop, and Cal R on.
	else
	{
	    if ((counter % 2) == 0)
	    {
		evReg.Write(PSMDE, dps_num, 0x0020);  // Power down P.S. not being used.
		evReg.Write(PSREL, dps_num, 0x0F00);  // Cal loop, and Cal R on.
		evReg.Write(PSREL, dps_num + 1, 0x0200);  // Cal R on even PS used to select resistor.
	    }
	    else
	    {
		evReg.Write(PSMDE, dps_num - 1, 0x0020);  // Power down P.S. not being used.
		evReg.Write(PSREL, dps_num - 1, 0x0300);  // Cal R on odd PS used to select resistor.
		evReg.Write(PSREL, dps_num, 0x0E00);  // Cal loop, and Cal R on.
	    }
	}

	if (ev_conf.GetDpsRanges(counter) == evR_dps800mA_ranges)
	{
	    resistor_value = 33.0;
	    ps_current = 0.8;
	}
	else if (ev_conf.GetDpsRanges(counter) == evR_dps4A3R_ranges)
	{
	    resistor_value = 4.0;
	    ps_current = 4.0;
	}
	else  // evR_dps4A5R_ranges.
	{
	    resistor_value = 2.0;
	    ps_current = 4.0;
	}

	tr_voltage_ps (dps_num, 0.0, ps_current, ps_current, APPLY, 0.01);
	evReg.Write(PSREL, dps_num, 0x0008);                       // Disconnect PS from TH.
	if (ev_conf.GetDpsRanges(counter) == evR_dps800mA_ranges)
	    ps_voltage = 15.0;
	else ps_voltage = 7.0;
	ps_stop_voltage = -(ps_voltage);

	TR_DEBUG1(EV_QUICK_DIAG, BIT_0, 0,"     Testing PS I output on PS%d", counter+1);

	tstcnt = 0;
	while (ps_voltage >= ps_stop_voltage)
	{
	    tr_voltage_ps (dps_num, ps_voltage, ps_current, ps_current, TR_NO_INT,  0.1);
	    reading = tr_measure_current_ps ((tr_tpa_number)0,       dps_num, TR_AUTO_RANGE,     0.1, 1);
	    values->ps[counter].ps_FI[tstcnt++] = reading;
	    TR_DEBUG4(EV_QUICK_DIAG,  BIT_3, 0,"           Testing PS%d.  Forced V =  %fV, measured I = %fmA, R = %f", counter+1, ps_voltage, (reading*1000), resistor_value);

	    if (TR_DEBUG(EV_QUICK_DIAG, BIT_30, 0))
		ev_qdiag_breakpoint(__FILE__, __LINE__);

	    ps_voltage -= 2.0;
	}

    // Current clamp.
	tr_float_t istart;
	if (ev_conf.GetDpsRanges(counter) == evR_dps800mA_ranges)
	{
	    ps_voltage = 14.0;
	    meas_range = 0.8 ;
	}
	else
	{
	    ps_voltage = 7.0;
	    meas_range = 4.0;
	}
	ps_current = ps_voltage / resistor_value;
	ps_current -= 0.1;                       // Start clamp value at V/R - 100mA.
	istart = ps_current;
	TR_DEBUG1(EV_QUICK_DIAG,  BIT_0, 0,"     Testing PS I clamp on PS%d", counter+1);

	tstcnt = 0;
	while (ps_current >= 0.005)
	{
	    tr_voltage_ps (dps_num, ps_voltage, meas_range, ps_current, TR_NO_INT,  0.01);
	    reading = tr_measure_current_ps ((tr_tpa_number)0, dps_num, ps_current, 0.01, 1);
	    values->ps[counter].ps_ICLAMP[tstcnt++] = reading;
	    TR_DEBUG3(EV_QUICK_DIAG,  BIT_3, 0,"           Testing PS%d.  I clamp = %fmA, measured I = %fmA.", counter+1, (ps_current*1000), (reading * 1000));

	    if (TR_DEBUG(EV_QUICK_DIAG, BIT_30, 0))
		ev_qdiag_breakpoint(__FILE__, __LINE__);

	    if (ev_conf.GetDpsRanges(counter) == evR_dps800mA_ranges)
		ps_current -= 0.1;
	    else
		ps_current -= 0.2;
	}

	ps_voltage = -ps_voltage;
	if (ev_conf.GetDpsRanges(counter) == evR_dps800mA_ranges)
	    ps_current += 0.1;
	else
	    ps_current += 0.2;
	while (ps_current <= istart + 0.1)
	{
	    tr_voltage_ps (dps_num, ps_voltage, meas_range, ps_current, TR_NO_INT,  0.1);
	    reading = tr_measure_current_ps ((tr_tpa_number)0, dps_num, ps_current, 0.01, 1);
	    values->ps[counter].ps_ICLAMP[tstcnt++] = reading;
	    TR_DEBUG3(EV_QUICK_DIAG,  BIT_3, 0,"           Testing PS%d.  I clamp = %fmA, measured I = %fmA.", counter+1, (-(ps_current * 1000)), (reading * 1000));

	    if (TR_DEBUG(EV_QUICK_DIAG, BIT_30, 0))
		ev_qdiag_breakpoint(__FILE__, __LINE__);

	    if (ev_conf.GetDpsRanges(counter) == evR_dps800mA_ranges)
		ps_current += 0.1;
	    else
		ps_current += 0.2;
	}
    tr_voltage_ps (dps_num, 0.0, 0.8, 0.8, REMOVE, 0.1);
    evReg.Write(PSBID, dps_num, 0x0003);  // Reset board.
    evReg.Write(PSMDE, dps_num, 0x0002);  // PS Hold mode on.
    }  // for DDPS:counter.
} // Module

#endif		//ifdef MM
#ifdef NGM
// ******************************************************************************
// * NGM RTTS                                                                   *
// ******************************************************************************
int32 tr_quick_analog()
{
    TR_DEBUG0(EV_QUICK_DIAG,  BIT_0, 0,"Not Implemented at this time.");
    return(-1);
}

#endif		// ifdef NGM
