/****************************************************************************
// Author: Rajshri
// Module: FX1_EVe_Capacitance.cxx
// Created: 
// Description:
//
//    This ETIC performs a capacitance measurement on device pin(s). It has
//  three "actions", CALIBRATE, MEASURE and TEST. The CALIBRATE mode performs
//  capacitance measurements that are saved in a calibration table and are
//  later used by the MEASURE and TEST functions. The calibration values are
//  subtracted from the subsequent values and yield the actual device pin
//  capacitance values.
//
//    The measurement procedure is that of running a functional test having
//  two test cycles. This is done for one device pin at a time. The first test
//  cycle consists of turning the driver on and forcing the pin to a low
//  voltage (typically 0V). This is followed by the second cycle in which the
//  driver is turned off and the load current drives the pin to the reference
//  voltage (typically 1mA and 5V). Both cycles use a default period of 8us.
//  During the second cycle a timing search is made to determine first the
//  20% point of the programmed voltage swing and then the 80% point. These
//  two time points along with the programmed current are used to calculate
//  the capacitance value according to the relation C = I * dt/dV.
//
//    The calibration values are stored on the TPA in the test context
//  structure and are subtracted from the measurement before it is returned
//  to the caller for the MEASURE and TEST modes. The calibration status
//  is maintained in the test program object in the form of a valid flag and
//  the name of the calibrated adapterboard. If the adapterboard is changed
//  or the TPA server is reset, the calibration code will need to be re-run.
//  This condition is indicated by checking the valid flag and adapterboard name.
//  
// History:
*******************************************************************************/

#include <etic/EVe_Capacitance.hxx>
#include <math.h>

#include <rtts_macros.h>



//#########################################################################
//
//  TPA execute function.
//
//#########################################################################
void EVe_Capacitance::
Execute()
{
    if (Action == MEASURE) {

        Region_Timer rt( "EVe_Capacitance:: -- MEASURE", __FILE__, __LINE__, this );

    RTTS_TRACE5(EV_MEASURE_CAPACITANCE,"EVe_Capacitance::Execute-MEASURE(%d, %g, %g, %g, %g)",
            (int)PinDef, Period, IPullUp, VPullUp, VDrive);

    MeasureCapacitance();

    RTTS_TRACE0(EV_MEASURE_CAPACITANCE,"EVe_Capacitance::Execute-MEASURE() complete");
    }
    else if (Action == TEST) {

        Region_Timer rt( "EVe_Capacitance::Execute -- TEST", __FILE__, __LINE__, this );

    RTTS_TRACE7(EV_TEST_CAPACITANCE,"EVe_Capacitance::Execute-TEST(%d, %g, %g, %g, %g, %g, %g)",
            (int)PinDef, Period, IPullUp, VPullUp, VDrive, (float)LoLimit, (float)HiLimit);

    MeasureCapacitance();

    RTTS_TRACE0(EV_TEST_CAPACITANCE,"EVe_Capacitance::Execute-TEST() complete");
    }
    else if (Action == CALIBRATE) {

        Region_Timer rt( "EVe_Capacitance::Execute -- CALIBRATE", __FILE__, __LINE__, this );

    RTTS_TRACE5(EV_CAL_CAPACITANCE,"EVe_Capacitance::Execute-CALIBRATE(%d, %g, %g, %g, %g)",
            (int)PinDef, Period, IPullUp, VPullUp, VDrive);

    MeasureCapacitance();

    RTTS_TRACE1(EV_CAL_CAPACITANCE,"EVe_Capacitance::Execute-CALIBRATE() complete: status = %d", CalStatus);
    }
}

static boolean
cap_busy_wait()
{
    int loop_count = 0;
    unsigned32 status = 0;
    boolean not_done = TRUE;
 
    if (tr_sp -> hwp_to_hw)
      status = evReg.Read(TSSMODE, 0);    // prime one time

    while (not_done) {
	loop_count++;
	if (tr_sp -> hwp_to_hw)
	  status = evReg.Read(TSSMODE, 0);    // poll busy flag

	if (!(status & EVr_AC_BUSY_BIT))
	    not_done = FALSE;
	if (ev_tpa_pause_flag) {       // reset was hit
	    evReg.Write(TSSMODE, 0, EVr_AC_PATT_ABORT); // jam busy off
	    return FALSE;
	}
    }
    return TRUE;
}

// capacitance measurement driver
void EVe_Capacitance::
MeasureCapacitance()
{
    boolean tr_debug = FALSE;
    if (TR_DEBUG(EV_MEASURE_CAPACITANCE, BIT_0, 0) || TR_DEBUG(EV_TEST_CAPACITANCE, BIT_0, 0) ||
	TR_DEBUG(EV_CAL_CAPACITANCE, BIT_0, 0)) {
        tr_debug = TRUE;
	fprintf (stderr, "MeasureCapacitance()\n");
    }

    // bypass data restoration code for debug purposes
    boolean restore_data = TRUE;
    if (TR_DEBUG(EV_MEASURE_CAPACITANCE, BIT_16, 0) || TR_DEBUG(EV_TEST_CAPACITANCE, BIT_16, 0) ||
	TR_DEBUG(EV_CAL_CAPACITANCE, BIT_16, 0)) {
        restore_data = FALSE;
    }

    float period, drive_voltage, pull_up_current, pull_up_voltage;
    int fapfm[MAX_TESTER_PINS_ARRAYSIZE / PINS_PER_FARM];  // Pin Fail Mask register data
    int fafmtmd[MAX_TESTER_PINS_ARRAYSIZE];                // TGEN Response Mode register data

    // set defaults, if no parameter value was specified
    if (F_SPECIFIED(Period))
        period = Period;
    else
        period = 1e-6;

    // max period is 1us
    if (period > 1e-6)
        period = 1e-6;

    if (F_SPECIFIED(IPullUp))
        pull_up_current = IPullUp;
    else
        pull_up_current = 1e-3;

    if (F_SPECIFIED(VDrive))
        drive_voltage = VDrive;
    else
        drive_voltage = 0.0;

    if (F_SPECIFIED(VPullUp))
        pull_up_voltage = VPullUp;
    else
        pull_up_voltage = 5.0;

    ev_SiteNumber site_num;
    int Pin, channel, farm_bd;
    evTestCh TestPin;
    int dummy_rng = 0;
    float time_1, time_2;

    CalStatus = TRUE;       // set default calibration status to OK

    int32 period_addr = 0;       // use period location 0
    unsigned char ts_1 = 10;     // use time set 10
    unsigned char ts_2 = 11;     // use time set 11

    // Since the caller may have temporarily changed the active sites, all
    // loaded sites are made active here. If this is not done the pin iterator
    // using 'all_pins' will fail to loop on all tester channels and the Fail
    // Masks and response modes will not be properly set for all I/O pins.

    ev_PackedSiteInfo active_sites = cxt->ActiveSites;
    ev_SiteInfo loaded_sites = cxt->LoadedSites;
    cxt->SetActiveSites(loaded_sites);

    // save the existing strobe masks and low speed driver settings for all I/O pins
    int32 all_pins = cxt->init_dcl_pins;
    if (EV_ValidGroup (all_pins)) {
        TPAPinIterator InitLoop(all_pins);
	while ((Pin = InitLoop.Next()) != TR_NULL_PIN) {
	    TPASinglePinIterator ILoop(Pin);
	    while((TestPin = ILoop.Next()) != TR_NULL_PIN) {
		channel = TestPin.Get();
		farm_bd = channel / PINS_PER_FARM;
		fapfm[farm_bd] = evReg.Read(FAPFM, channel);
		fafmtmd[channel] = evReg.Read(FAFMTMD, channel);
	    }
	}

	// mask strobes and set response mode to normal for all I/O pins
        evWrite(FAPFMSK, all_pins, 1);
	evWrite(FAFMTMD, all_pins, 0x00230A20); // turn bits 16 and 17 OFF when Hardware is fixed
    }

    // restore the caller's active sites
    cxt->SetActiveSites(active_sites);

    // Program the pattern/data in CPM:
    //   Although only 2 vectors are required, allocate 8 vectors and adjust the
    //   CPM memory pointer so that it is on a modulo 4 address boundary. This
    //   allows simple programming of the first 2 vector data.

    // The address given is from reserved block and there is no need to deallocate,
    // since the next caller would use the same address.
    int addr = PatternManagement::AllocateCpmMemory (8);
    tr_assert (addr != -1);
    int CpmAddr; 
    CpmAddr = (addr + 4) & 0xFFFFFFFC;

    TR_DEBUG1(EV_MEASURE_CAPACITANCE,BIT_1,0, "EVe_Capacitance::Execute- CPM start address = %d",
	      CpmAddr);

    // Setup CPM pattern for all pins
    evReg.Write(BIALL, 0, 3);  // All Pin write
    evReg.Write(FACPMA, 0, CpmAddr);
    evReg.Write(FACPM, 0, ((ts_1 << 24) | (ts_2 << 16)));  // first TGEN LTSA and second TGEN LTSA
    evReg.Write(TSCPMA, 0, CpmAddr);
    evReg.Write(TSCLTSA, 0, ((period_addr << 24) | (period_addr << 16)));  // first period LTSA and second period LTSA
    evReg.Write(IGSTART, 0, CpmAddr);       // Set CPM instr to NOP
    evReg.Write(IGINS, 0, 0);
    evReg.Write(IGDAT, 0, 0);
    evReg.Write(IGSTART, 0, CpmAddr+1);
    evReg.Write(IGINS, 0, 0X040);           // Set CPM instr to MODE group
    evReg.Write(IGDAT, 0, 0X08000);         // Set CPM instr to Stop pattern + RPT
    evReg.Write(BIALL, 0, 2);   // disable all pin write

    evReg.Write(SQCPM, 0, ((CpmAddr+2) << 16) | CpmAddr); // setup the Sequence Table for CPM

    evReg.Write(TSPLTSA, 0, period_addr);   // set period time set location pointer
    // save existing period value
    tr_float_t user_period = evRead(TSPER, evTestCh(0), user_period, dummy_rng);
    evWrite(TSPER, evTestCh(0), period, dummy_rng);

    // loop on all tester channels for this pin or pin group
    TPAPinIterator PinLoop(PinDef);
    while ((Pin = PinLoop.Next()) != TR_NULL_PIN) {
        TPASinglePinIterator SLoop(Pin);
	while((TestPin = SLoop.Next()) != TR_NULL_PIN) {
	    site_num = SLoop.GetSite();
	    channel = TestPin.Get();

	    // save existing marker memory data for the pin
	    evReg.Write(FATSPTR, TestPin, ts_1 | EVr_FATSPTR_WP);  // save the data for the first time set
	    int32 tgd1_data_1    = evReg.Read(TGD1,    TestPin);
	    int32 tgd2_data_1    = evReg.Read(TGD2,    TestPin);
	    int32 tgd3_data_1    = evReg.Read(TGD3,    TestPin);
	    int32 tgd4_data_1    = evReg.Read(TGD4,    TestPin);
	    int32 tgr1_data_1    = evReg.Read(TGR1,    TestPin);
	    int32 tgr2_data_1    = evReg.Read(TGR2,    TestPin);
	    int32 tgr3_data_1    = evReg.Read(TGR3,    TestPin);
	    int32 tgr4_data_1    = evReg.Read(TGR4,    TestPin);
	    int32 tgd12ev_data_1 = evReg.Read(TGD12EV, TestPin);
	    int32 tgd34ev_data_1 = evReg.Read(TGD34EV, TestPin);
	    int32 tgr12ev_data_1 = evReg.Read(TGR12EV, TestPin);
	    int32 tgr34ev_data_1 = evReg.Read(TGR34EV, TestPin);

	    evReg.Write(FATSPTR, TestPin, ts_2 | EVr_FATSPTR_WP);  // save the data for the second time set
	    int32 tgd1_data_2    = evReg.Read(TGD1,    TestPin);
	    int32 tgd2_data_2    = evReg.Read(TGD2,    TestPin);
	    int32 tgd3_data_2    = evReg.Read(TGD3,    TestPin);
	    int32 tgd4_data_2    = evReg.Read(TGD4,    TestPin);
	    int32 tgr1_data_2    = evReg.Read(TGR1,    TestPin);
	    int32 tgr2_data_2    = evReg.Read(TGR2,    TestPin);
	    int32 tgr3_data_2    = evReg.Read(TGR3,    TestPin);
	    int32 tgr4_data_2    = evReg.Read(TGR4,    TestPin);
	    int32 tgd12ev_data_2 = evReg.Read(TGD12EV, TestPin);
	    int32 tgd34ev_data_2 = evReg.Read(TGD34EV, TestPin);
	    int32 tgr12ev_data_2 = evReg.Read(TGR12EV, TestPin);
	    int32 tgr34ev_data_2 = evReg.Read(TGR34EV, TestPin);

	    // save existing levels data for the pin
	    int32 tclo = evReg.Read((reg_names)EVp_TCLO, TestPin);
	    int32 tchi = evReg.Read((reg_names)EVp_TCHI, TestPin);
	    int32 vil  = evReg.Read((reg_names)EVp_VIL, TestPin);
	    int32 vih  = evReg.Read((reg_names)EVp_VIH, TestPin);
	    int32 vol  = evReg.Read((reg_names)EVp_VOL, TestPin);
	    int32 voh  = evReg.Read((reg_names)EVp_VOH, TestPin);
	    int32 iol  = evReg.Read((reg_names)EVp_IOL, TestPin);
	    int32 ioh  = evReg.Read((reg_names)EVp_IOH, TestPin);
	    int32 vref = evReg.Read((reg_names)EVp_VREF, TestPin);

	    // set the default pin mode for testing (EV_STROBE_NORM, NO_TERMINATION):

	    evReg.Write(FAPFMSK, TestPin, 0);  
	    evReg.Write(FAFMTMD, TestPin, 0x00200AA0);
	    evReg.Write(PEPINFUN, TestPin, EVr_PE_NORMAL);

	    // program the timing and format values
	    // set time set 1
	    evReg.Write(FATSPTR, TestPin, ts_1 | EVr_FATSPTR_WP);
	    evWrite(FATG1_ON_L, TestPin, 0.0, dummy_rng);  // 0ns - drive to low
	    evWrite(FATG2_DNOA, TestPin, 0.0, dummy_rng);  // no action
	    evWrite(FATG3_DNOA, TestPin, 0.0, dummy_rng);  // no action
	    evWrite(FATG4_DNOA, TestPin, 0.0, dummy_rng);  // no action
	    evWrite(FATG1_RNOA, TestPin, 0.0, dummy_rng);  // no action
	    evWrite(FATG2_RNOA, TestPin, 0.0, dummy_rng);  // no action
	    evWrite(FATG3_RNOA, TestPin, 0.0, dummy_rng);  // no action
	    evWrite(FATG4_RNOA, TestPin, 0.0, dummy_rng);  // no action

	    // set time set 2
	    evReg.Write(FATSPTR, TestPin, ts_2 | EVr_FATSPTR_WP);
	    evWrite(FATG1_OFF,  TestPin, 0.0, dummy_rng);     // 0ns - driver off
	    evWrite(FATG2_DNOA, TestPin, 0.0, dummy_rng);     // no action
	    evWrite(FATG3_DNOA, TestPin, 0.0, dummy_rng);     // no action
	    evWrite(FATG4_DNOA, TestPin, 0.0, dummy_rng);     // no action
	    evWrite(FATG3_ES1H, TestPin, period, dummy_rng);  // CT1 edge strobe high
	    evWrite(FATG1_RNOA, TestPin, 0.0, dummy_rng);     // no action
	    evWrite(FATG2_RNOA, TestPin, 0.0, dummy_rng);     // no action
	    evWrite(FATG4_RNOA, TestPin, 0.0, dummy_rng);     // no action

	    // setup to run the pattern
	    evReg.Write (DPASTR, 0, EVr_SQCPM_RESERVED_ADDR);
	
	    evReg.Write(CPATM1, 0, EVr_AC_STPADD_OFF | EVr_AC_IGNADD_OFF | EVr_AC_TRIGADD_OFF | EVr_AC_DPS_TRIGADD_OFF
			| EVr_AC_TCISO_OFF | EVr_AC_TCIIF_OFF | EVr_AC_TCIFT_OFF | EVr_AC_TCIDT_OFF);  // "Stop on" disabled

	    evReg.Write(TSSMODE, 0, 0x288);     // normal mode

	    // set first point comparator levels (20% point)
	    evWrite((reg_names)EVp_TCLO, TestPin, MinTcl, dummy_rng);
	    evWrite((reg_names)EVp_TCHI, TestPin, MaxTch, dummy_rng);
	    evWrite((reg_names)EVp_VIL, TestPin, drive_voltage, dummy_rng);
	    evWrite((reg_names)EVp_VIH, TestPin, drive_voltage + 0.5, dummy_rng);
	    float level_20_percent = drive_voltage + (pull_up_voltage - drive_voltage) * 0.2;
	    evWrite((reg_names)EVp_VOL, TestPin, pull_up_voltage, dummy_rng);
	    evWrite((reg_names)EVp_VOH, TestPin, level_20_percent, dummy_rng);
	    evWrite((reg_names)EVp_IOL, TestPin, FLOAT_ABSOLUTE(pull_up_current), dummy_rng);
	    evWrite((reg_names)EVp_IOH, TestPin, -FLOAT_ABSOLUTE(pull_up_current), dummy_rng);
	    evWrite((reg_names)EVp_VREF, TestPin, pull_up_voltage, dummy_rng);
	    ev_delay(1e-3);

	    // perform search for timing of 20% point
	    float t_pass = period;
	    float t_fail = 0.0;

	    while (FLOAT_ABSOLUTE(t_pass - t_fail) > 10e-12) {
		// program the new strobe time (FATSPTR is still pointing to TS 2)
		float new_time = (t_pass + t_fail) / 2;
		evWrite(FATG3_ES1H, TestPin, new_time, dummy_rng);  // CT1 edge strobe high
		// start pattern execution
		evReg.Write(TSSMODE, 0, 0X3);

		// wait for completion
		if (cap_busy_wait() == FALSE) {
		    t_pass = 0.0;
		    t_fail = 0.0;
		} else {
		    // if functional FAIL

		    if ((evReg.Read(TSFS, 0) & 0x10000) != 0)
			t_fail = (t_pass + t_fail) / 2;
		    else
			t_pass = (t_pass + t_fail) / 2;
		}
	    }

	    time_1 = t_pass;
	    if (time_1 < 10e-12 || time_1 > (period - 20e-9))
		time_1 = TR_NO_FLOAT;

	    // set second check point comparator levels (80% point)
	    float level_80_percent = drive_voltage + (pull_up_voltage - drive_voltage) * 0.8;
	    evWrite((reg_names)EVp_VOL, TestPin, pull_up_voltage, dummy_rng);
	    evWrite((reg_names)EVp_VOH, TestPin, level_80_percent, dummy_rng);
	    ev_delay(300e-6);  // ???

	    // perform search for timing of 80% point
	    t_pass = period;
	    t_fail = 0.0;

	    while (FLOAT_ABSOLUTE(t_pass - t_fail) > 10e-12) {
		// program the new strobe time
		float new_time = (t_pass + t_fail) / 2;
		evWrite(FATG3_ES1H, TestPin, new_time, dummy_rng);  // CT1 edge strobe high
		// start pattern execution
		evReg.Write(TSSMODE, 0, 0X3);

		// wait for completion
		if (cap_busy_wait() == FALSE) {
		    t_pass = 0.0;
		    t_fail = 0.0;
		} else {
		    // if functional FAIL

		    if ((evReg.Read(TSFS, 0) & 0x10000) != 0)
			t_fail = (t_pass + t_fail) / 2;
		    else
			t_pass = (t_pass + t_fail) / 2;
		}
	    }

	    time_2 = t_pass;
	    if (time_2 < 10e-12 || time_2 > (period - 20e-9))
		time_2 = TR_NO_FLOAT;

	    if (restore_data)  { // for debugging: bypass data restoration
		// restore timing marker data
		evReg.Write(FATSPTR, TestPin, ts_1 | EVr_FATSPTR_WP); // restore the data for the first time set
		evReg.Write(TGD1, TestPin, tgd1_data_1);
		evReg.Write(TGD2, TestPin, tgd2_data_1);
		evReg.Write(TGD3, TestPin, tgd3_data_1);
		evReg.Write(TGD4, TestPin, tgd4_data_1);
		evReg.Write(TGR1, TestPin, tgr1_data_1);
		evReg.Write(TGR2, TestPin, tgr2_data_1);
		evReg.Write(TGR3, TestPin, tgr3_data_1);
		evReg.Write(TGR4, TestPin, tgr4_data_1);
		evReg.Write(TGD12EV, TestPin, tgd12ev_data_1);
		evReg.Write(TGD34EV, TestPin, tgd34ev_data_1);
		evReg.Write(TGR12EV, TestPin, tgr12ev_data_1);
		evReg.Write(TGR34EV, TestPin, tgr34ev_data_1);

		evReg.Write(FATSPTR, TestPin, ts_2 | EVr_FATSPTR_WP); // restore the data for the second time set
		evReg.Write(TGD1, TestPin, tgd1_data_2);
		evReg.Write(TGD2, TestPin, tgd2_data_2);
		evReg.Write(TGD3, TestPin, tgd3_data_2);
		evReg.Write(TGD4, TestPin, tgd4_data_2);
		evReg.Write(TGR1, TestPin, tgr1_data_2);
		evReg.Write(TGR2, TestPin, tgr2_data_2);
		evReg.Write(TGR3, TestPin, tgr3_data_2);
		evReg.Write(TGR4, TestPin, tgr4_data_2);
		evReg.Write(TGD12EV, TestPin, tgd12ev_data_2);
		evReg.Write(TGD34EV, TestPin, tgd34ev_data_2);
		evReg.Write(TGR12EV, TestPin, tgr12ev_data_2);
		evReg.Write(TGR34EV, TestPin, tgr34ev_data_2);

		// restore levels data for the pin
		evReg.Write((reg_names)EVp_TCLO, TestPin, tclo);
		evReg.Write((reg_names)EVp_TCHI, TestPin, tchi);
		evReg.Write((reg_names)EVp_VIL, TestPin, vil);
		evReg.Write((reg_names)EVp_VIH, TestPin, vih);
		evReg.Write((reg_names)EVp_VOL, TestPin, vol);
		evReg.Write((reg_names)EVp_VOH, TestPin, voh);
		evReg.Write((reg_names)EVp_IOL, TestPin, iol);
		evReg.Write((reg_names)EVp_IOH, TestPin, ioh);
		evReg.Write((reg_names)EVp_VREF, TestPin, vref);
	    }

	    // Reset the strobe mask for the tested channel

	    evReg.Write(FAPFMSK, TestPin, 1);
	    // compute result for this tester channel
	    float measured_cap;
	    if (FLOAT_ABSOLUTE(pull_up_voltage - drive_voltage) < 1e-20 || time_1 == TR_NO_FLOAT || time_2 == TR_NO_FLOAT) {
		measured_cap = 0.0;
	    } else
		measured_cap = (time_2 - time_1) * pull_up_current / ((pull_up_voltage - drive_voltage) * 0.6);

	    if (Action == CALIBRATE) {
	      if (tr_sp -> hwp_to_hw) {
		cxt->CapCal.SetCalValue(TestPin, measured_cap);
		if ((measured_cap == TR_NO_FLOAT) && (CalStatus == TRUE))
		    CalStatus = FALSE;
	    }
	    else {  // simulation mode defaults to cal values of 0.0F
		cxt->CapCal.SetCalValue(TestPin, 0.0);
		CalStatus = TRUE;
	    }
		if (tr_debug) fprintf (stderr, "MeasureCapacitance: TestPin = %d, measured_cap = %g, CalStatus = %d\n",
				       (int) TestPin, measured_cap, CalStatus);

	    } else {       // MEASURE or TEST
		float cal_value = cxt->CapCal.GetCalValue(TestPin);
		if (tr_sp -> hwp_to_hw) {
		    if (cal_value == TR_NO_FLOAT || cal_value < 0.0)
		        cal_value = 0.0;
		    float calibrated_value = measured_cap - cal_value;
		    if (calibrated_value < 0.0)
		        MeasVal[channel] = 0.0;
		    else
		      MeasVal[channel] = calibrated_value;
		}
		else {  // simulation mode returns the TestMethod user's simulated value
		    MeasVal[channel] = measured_cap = EVe_simulated_user_result;
		}
		if (Action == MEASURE) {   // "measure" is done for a single pin only, store the measured value

		    Measurement[site_num] = MeasVal[channel];

		} else {  // TEST

		    // get the parameters for this site
		    float low_limit  = LoLimit.GetValue(site_num);
		    float high_limit = HiLimit.GetValue(site_num);

		    TR_DEBUG3 (EV_TEST_CAPACITANCE, BIT_1, 0,
			       "EVe_Capacitance::Execute-TEST Measurement: site = %d channel = %d, measurement = %g",
			       site_num, channel, MeasVal[channel]);

		    // perform limit checking and update boolean result return data
		    ResultAttr[channel] = TRUE;        // default to PASS 

		    if (F_SPECIFIED(low_limit))
			if (MeasVal[channel] < low_limit) {
			    ResultAttr[channel] = FALSE;
			    Result[site_num] = FALSE;
			}

		    if (F_SPECIFIED(high_limit))
			if (MeasVal[channel] > high_limit) {
			    ResultAttr[channel] = FALSE;
			    Result[site_num] = FALSE;
			}
		}

		if (tr_debug) fprintf (stderr, "MeasureCapacitance: TestPin = %d, measured_cap = %g, cal_value = %g\n",
				       (int) TestPin, measured_cap, cal_value);
	    }  // end of MEASURE or TEST
	}  // end of tester channel loop
    }  // end of pgid pin loop

    if (restore_data)  { // for debugging: bypass data restoration

        // restore previous period value
        evReg.Write(TSPLTSA, 0, period_addr);
	evWrite(TSPER, evTestCh(0), user_period, dummy_rng);

	// set all loaded sites again for the restoration
	cxt->SetActiveSites(loaded_sites);

	// restore the strobe masks and low speed driver settings for all I/O pins
	if (EV_ValidGroup (all_pins)) {
	    TPAPinIterator RestLoop(all_pins);
	    while ((Pin = RestLoop.Next()) != TR_NULL_PIN) {
		TPASinglePinIterator RLoop(Pin);
		while((TestPin = RLoop.Next()) != TR_NULL_PIN) {
		    channel = TestPin.Get();
		    farm_bd = channel / PINS_PER_FARM;
		    evReg.Write(FAPFM, channel, fapfm[farm_bd] | 0xaaaaaaaa);
		    evReg.Write(FAFMTMD, channel,  fafmtmd[channel] | 0x00200020);
		}
	    }
	}
	// set the caller's active sites back
	cxt->SetActiveSites(active_sites);
    }

    if (tr_debug) fprintf (stderr, "MeasureCapacitance() Done\n");
}


