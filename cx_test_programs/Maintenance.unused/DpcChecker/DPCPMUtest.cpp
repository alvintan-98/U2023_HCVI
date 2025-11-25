// | ------------------------------------------------------------------------ |
// |	StepTech Inc.
// |
// |	StepTech CONFIDENTIAL INFORMATION
// |
// |	Any unauthorized use, reproduction, or transfer of this
// |	Source Code is strictly prohibited.
// |
// |	(C) 2002 StepTech Inc.
// |
// | Checker Name : DPCChecker for Dynamic Digital Pin Card (956-0193-00)
// |
// | Software Module Name  :	DPCPMUtest.cpp
// |	Called by:				CheckDPC.cpp
// |
// | Software Modules Used :	DPC_svm_lvm_pattern_test.ds
// |
// | Hardware Modules Used:		Dynamic Digital Sequencer (956-0194-00)
// |							Dynamic Digital Pin Card  (956-0193-00)
// |
// | Authors:		David L. Boudreau
// |
// | Description:	This module verifies the PMU can force current in all 4 ranges via the OVI.
// |
// |
// |				The test is performed as a 2 step process as follows:
// |					Step 1: Test the ability to force current by the PMU in all 4 ranges.
// |					 1) set range to 10uA
// |						Force 5uA with pmu, force 5.0v with the OVI
// |						measure 5uA with the OVI, measure 5.0v with the PMU
// |					 2) set range to 100uA
// |						Force 50uA with pmu, force 5.0v with the OVI
// |						measure 50uA with the OVI, measure 5.0v with the PMU
// |					 3) set range to 1mA
// |						Force 0.5mA with pmu, force 5.0v with the OVI
// |						measure 0.5mA with the OVI, measure 5.0v with the PMU
// |					 4) set range to 40mA
// |						Force 20mA with pmu, force 5.0v with the OVI
// |						measure 20mA with the OVI, measure 5.0v with the PMU
// |					Step 2: Test the ability to force voltage by the PMU in all 4 ranges.
// |					 1) set range to 10uA
// |						Force 5.0v with pmu, force 5uA with the OVI
// |						measure 5.0v with the OVI, measure 5uA with the PMU
// |					 2) set range to 100uA
// |						Force 5.0v with pmu, force 50uA with the OVI
// |						measure 5.0v with the OVI, measure 50uA with the PMU
// |					 3) set range to 1mA
// |						Force 5.0v with pmu, force 0.5mA with the OVI
// |						measure 5.0v with the OVI, measure 0.5mA with the PMU
// |					 4) set range to 40mA
// |						Force 5.0v with pmu, force 20mA with the OVI
// |						measure 5.0v with the OVI, measure 20mA with the PMU
// | ------------------------------------------------------------------------ |
// | Revision History
// | 02-Jan-2001	DL.B  Created template  
// | 02-Jul-2002	DL.B  Restructured for TestScape Sequencing
// | ------------------------------------------------------------------------ |

#include "StdAfx.h"         // DPCChecker #includes

#include "DcvMeter.h"
#include "DcvPmu.h"

CCV_STATE DPCPMUtest (int slot, int dlogNumber)
{
    tester->DLogTestTitle("dpc_ck: PMU");

 BOOL				testPassed = TRUE;
 CCV_STATE          test_status = CCV_PASSED;
 char				buff[128];
 char				currRange[32];
 int				current_range;
 double 			pmu_measured_volts[1],
					pmu_measured_current[1],
					ovi_measured_current[1],
					ovi_measured_volts[1],
					pmu_force_current_value,
					pmu_force_voltage_value,
					ovi_current_clamp,
					ovi_force_volts,
					ovi_force_current_value;
 VI_RANGES 		    ovi_range;
 DDP_PMU_I_RANGE	pmu_range;

 double				guardband_current = 15, // 15%
					guardband_voltage = 15; // 15%

	// Setup local variables for the DcvPmu
		const DcvPmu::PmuInfo *pmu_info = g_pmu->get_pmu_info();
		UINT PMU_CHAN1 = pmu_info->first_channel_num;

	// Load the burst_compare_pattern_test micro-code
		const char *patPath = tester->GetFilePath(SVM_LVM_PATTERN_NAME);
		ddp->PatternLoad (patPath, DDP_PATTERN_LOAD_SVM);
		ddp->PatternCurrent(patPath);

    // Init Ovi
        //ovi->BoardInit (g_oviSlot);
		g_pmu->init(slot);

	// init the DD System
		dd_init();

	// load the hram with F's and trigger it	
		hram_init (slot,40);

	// Init some stuff
		ddp->ClearRelays(); 
		//ovi->SetVoltage (g_oviSlot, 1, 0.0, 30*1e-6, -30*1e-6, OVI_RANGE_50UA );	// ovi force 0V
		g_pmu->force(slot, PMU_CHAN1, 0.0, 16.0, 30*1e-6, 50*1e-6, DcvPmu::ForceVoltage);
		ddp->PMUSetMeasureV (OUTPUTS, DDP_I_RANGE_10UA, 0); 				// pmu force 0uA

	// Connect the PMU and OVI channel 1 to the cal bus
		ddp->OnePinRelay (OUTPUTS, 1, DDP_PMU_CONNECT, DDP_RELAY_CLOSE);
		ddp->OnePinRelay (OUTPUTS, 1, DDP_CAL_BUS_HI_CONNECT, DDP_RELAY_CLOSE);
		ddp->OnePinRelay (OUTPUTS, 1, DDP_CAL_BUS_LO_CONNECT, DDP_RELAY_CLOSE);
		//ovi->SetRelays (g_oviSlot, 1, OVI_RELAY_CLOSE, OVI_RELAY_CALIBRATION);
		g_pmu->close_relay_cal_bus(slot, PMU_CHAN1);

	// PMU force current measure voltage test
		tester->DLogTestSubtitle("DPC PMU Force Current, Measure Voltage Test");

		for (current_range = 0; current_range <= 3; current_range++) {
			switch (current_range) 
			{
				case 0:
					pmu_range = DDP_I_RANGE_10UA;
					pmu_force_current_value = 5*1e-6;

					ovi_range = OVI_RANGE_50UA;
					ovi_current_clamp = 50*1e-6;
                    sprintf (currRange, "10UA");
					break;
				case 1:
					pmu_range = DDP_I_RANGE_100UA;
					pmu_force_current_value = 100*1e-6;

					ovi_range = OVI_RANGE_500UA;
					ovi_current_clamp = 500*1e-6;
                    sprintf (currRange, "100UA");
					break;
				case 2:
					pmu_range = DDP_I_RANGE_1MA;
					pmu_force_current_value = 0.5*1e-3;

					ovi_range = OVI_RANGE_5MA;
					ovi_current_clamp = 2e-3;
                    sprintf (currRange, "1MA");
					break;
				case 3:
					pmu_range = DDP_I_RANGE_40MA;
					pmu_force_current_value = 20*1e-3;

					ovi_range = OVI_RANGE_50MA;
					ovi_current_clamp = 50*1e-3;
                    sprintf (currRange, "40MA");
					
					break;
			} // switch current_range
			ovi_force_volts = 5.0;
			//ovi->SetVoltage (g_oviSlot, 1, ovi_force_volts, ovi_current_clamp, -ovi_current_clamp, ovi_range );
			g_pmu->force(slot, PMU_CHAN1, ovi_force_volts, 16.0, ovi_current_clamp, ovi_current_clamp, DcvPmu::ForceVoltage);
			ddp->PMUSetMeasureV (OUTPUTS, pmu_range, pmu_force_current_value);	// PMU force current
			//ovi->GateOn(g_oviSlot, 1);
			g_pmu->set_measure_mode_current(slot, PMU_CHAN1, ovi_current_clamp);
			g_pmu->gate_on(slot, PMU_CHAN1);
			WaitmSec(10);													// Wait for PMU to settle
			//ovi->MeasureCurrent (g_oviSlot, 1, ovi_measured_current, 1, 1); 			// OVI measure current
			g_pmu->measure(slot, PMU_CHAN1, ovi_measured_current);
			ddp->PMUMeasure ("1", pmu_measured_volts);							// PMU Measure volts
			//ovi->GateOff(g_oviSlot,1);
			g_pmu->gate_off(slot, PMU_CHAN1);

            sprintf (buff, "%s Range: ForceI with PMU MeasureI with OVI", currRange);
            testPassed &= tester->DLog(DPCCK_AUTONUM, NULL, -ovi_measured_current[0], 
                           (pmu_force_current_value - pmu_force_current_value*guardband_current*0.01), (pmu_force_current_value + pmu_force_current_value*guardband_current*0.01), U_mA, buff, slot, 0);
            sprintf (buff, "%s Range: ForceV with OVI MeasureV with PMU", currRange);
            testPassed &= tester->DLog(DPCCK_AUTONUM, NULL, pmu_measured_volts[0], 
                           (ovi_force_volts - ovi_force_volts*guardband_voltage*0.01), (ovi_force_volts + ovi_force_volts*guardband_voltage*0.01), U_V, buff, slot, 0);
    } // for current_range

		// clean up
			ddp->PMUSetMeasureV (OUTPUTS, DDP_I_RANGE_10UA, 0*1e-6);		 // pmu force 0uA
			//ovi->SetVoltage (g_oviSlot, 1, 0.0, 30*1e-6, -30*1e-6, OVI_RANGE_50UA ); // ovi force 0V
			g_pmu->force(slot, PMU_CHAN1, 0.0, 16.0, 30*1e-6, 50*1e-6, DcvPmu::ForceVoltage);

		if ( !testPassed) {
			test_status = CCV_FAILED;
		}

	// PMU force voltage measure current test
		
		testPassed = TRUE;
		for (current_range = 0; current_range <= 3; current_range++) {
			switch (current_range) 
			{
				case 0:
					pmu_range = DDP_I_RANGE_10UA;
					pmu_force_voltage_value = 5.0;

					ovi_range = OVI_RANGE_5UA;
					ovi_current_clamp = 5*1e-6;
					ovi_force_current_value = 5*1e-6;
                    sprintf (currRange, "10UA");
					break;
				case 1:
					pmu_range = DDP_I_RANGE_100UA;
					pmu_force_voltage_value = 5.0;

					ovi_range = OVI_RANGE_500UA;
					ovi_current_clamp = 500*1e-6;
					ovi_force_current_value = 100*1e-6;
                    sprintf (currRange, "100UA");
					break;
				case 2:
					pmu_range = DDP_I_RANGE_1MA;
					pmu_force_voltage_value = 5.0;

					ovi_range = OVI_RANGE_5MA;
					ovi_current_clamp = 2e-3;
					ovi_force_current_value = 0.5*1e-3;
                    sprintf (currRange, "1MA");
					break;
				case 3:
					pmu_range = DDP_I_RANGE_40MA;
					pmu_force_voltage_value = 5.0;

					ovi_range = OVI_RANGE_50MA;
					ovi_current_clamp = 50*1e-3;
					ovi_force_current_value = 20*1e-3;
                    sprintf (currRange, "40MA");
					break;
				} // switch current_range

				ddp->PMUSetMeasureI (OUTPUTS, pmu_range, pmu_force_voltage_value);		// pmu force voltage
				//ovi->SetCurrent (g_oviSlot, 1, ovi_force_current_value, 7.0, -7.0, ovi_range);	// ovi force current
				g_pmu->force(slot, PMU_CHAN1, 7.0, 16.0, ovi_force_current_value, ovi_current_clamp, DcvPmu::ForceCurrent);

				//ovi->GateOn(g_oviSlot, 1);
				g_pmu->set_measure_mode_voltage(slot, PMU_CHAN1, ovi_force_current_value);
				g_pmu->gate_on(slot, PMU_CHAN1);
				WaitmSec(10);															// Wait for PMU to settle
				//ovi->MeasureVoltage (g_oviSlot, 1, ovi_measured_volts, 1, 1);
				g_pmu->measure(slot, PMU_CHAN1, ovi_measured_volts);
				ddp->PMUMeasure ("1", pmu_measured_current);
				//ovi->GateOff(g_oviSlot,1);
				g_pmu->gate_off(slot, PMU_CHAN1);

                sprintf (buff, "%s Range: ForceV with PMU MeasureV with OVI", currRange);
                testPassed &= tester->DLog(DPCCK_AUTONUM, NULL, ovi_measured_volts[0], 
                                   (pmu_force_voltage_value - pmu_force_voltage_value*guardband_voltage*0.01), (pmu_force_voltage_value + pmu_force_voltage_value*guardband_voltage*0.01), U_V, buff, slot, 0);
                sprintf (buff, "%s Range: ForceI with OVI MeasureI with PMU", currRange);
                testPassed &= tester->DLog(DPCCK_AUTONUM, NULL, -pmu_measured_current[0], 
                                   (ovi_force_current_value - ovi_force_current_value*guardband_current*0.01), (ovi_force_current_value + ovi_force_current_value*guardband_current*0.01), U_mA, buff, slot, 0);
			} // for current_range


/*
	savecontext_pmucontrolword = GETREG(dpc, slot, DPC_PMU_CONTROL);   // Save PMU_CONTROL_REG content
	pmucontrolword = savecontext_pmucontrolword;

	SETREG (dpc, slot, DPC_PMU_CONTROL, pmucontrolword);
	ddp->PMUSetMeasureV(ALLPINS, DDP_I_RANGE_10UA, 0);	
	ddp->PMUMeasure("1", result);

	//ovi->GateOn(g_oviSlot, 1);
	g_pmu->gate_on(slot, PMU_CHAN1);
	WaitmSec(10);															// Wait for PMU to settle
	//ovi->MeasureVoltage (g_oviSlot, 1, ovi_measured_volts, 1, 1);
	g_pmu->set_measure_mode_voltage(slot, PMU_CHAN1, ovi_force_current_value);
	g_pmu->measure(slot, PMU_CHAN1, 10e-6);

	unsigned int j,bits, tempContext1, tempContext2;
	double OviResult, PmuResult;

	for (j=0; j<200; j++)
	{	for (bits = 0x1; bits <= 0x1000; bits =<<1)
		{
		
		}
	}
*/		






		// clean up
			ddp->PMUSetMeasureV (OUTPUTS, DDP_I_RANGE_10UA, 0*1e-6);		 // pmu force 0uA
			//ovi->SetVoltage (g_oviSlot, 1, 0.0, 30*1e-6, -30*1e-6, OVI_RANGE_50UA ); // ovi force 0V
			g_pmu->force(slot, PMU_CHAN1, 0.0, 16.0, 30*1e-6, 50*1e-6, DcvPmu::ForceVoltage);

		if ( !testPassed) {
			test_status = CCV_FAILED;
		}

	// Clean up 
		ddp->ForceIdle();
		ddp->ClearFails();
		ddp->ClearAFR(ALLPINS);
		ddp->ClearRelays();
		//ovi->SetRelays (g_oviSlot, 1, OVI_RELAY_OPEN, OVI_RELAY_CALIBRATION);
		g_pmu->open_relay_cal_bus(slot, PMU_CHAN1);
		patPath = tester->GetFilePath(SVM_LVM_PATTERN_NAME);
		ddp->PatternUnLoad (patPath);

	return test_status;
} // DPCPMUtest

/*
	// w/ meter, force 5uA on the ovi, force 5 volts on pmu, measure current with pmu, measure volts with ovi
		// Connect the PMU to the cal bus and ovi to the cal bus
			ddp->ClearRelays(); 
			ddp->OnePinRelay (OUTPUTS, 1, DDP_PMU_CONNECT, DDP_RELAY_CLOSE);
			ddp->OnePinRelay (OUTPUTS, 1, DDP_ABUS1_CONNECT, DDP_RELAY_CLOSE);
			//ovi->SetRelays (g_oviSlot, 1, OVI_RELAY_CLOSE, OVI_RELAY_CALIBRATION);
			g_pmu->close_relay_cal_bus(slot, PMU_CHAN1);
			sba->SetBusRelays (g_sbaSlot, 0xFEED);
			
		ddp->PMUSetMeasureI (OUTPUTS, DDP_I_RANGE_10UA, 7.0);		// force 7V
		//ovi->SetCurrent (g_oviSlot, 1, 7*1e-6, 8.0, -8.0, OVI_RANGE_50UA);	// force 7uA
		g_pmu->force(slot, PMU_CHAN1, 8.0, 16.0, ovi_force_current_value, DcvPmu::ForceCurrent);
		//ovi->GateOn(g_oviSlot, 1);
		g_pmu->gate_on(slot, PMU_CHAN1);
		WaitmSec(10);											// Wait for PMU to settle
		//ovi->MeasureVoltage (g_oviSlot, 1, ovi_measured_volts, 1, 1);
		g_pmu->set_measure_mode_voltage(slot, PMU_CHAN1, 10e-6);
		g_pmu->measure(slot, PMU_CHAN1, &ovi_measured_volts);
		ddp->PMUMeasure ("1", pmu_measured_current);
		//ovi->GateOff(g_oviSlot,1);
		g_pmu->gate_off(slot, PMU_CHAN1);
		sba->SetBusRelays (g_sbaSlot, 0xFFFF);

*/
