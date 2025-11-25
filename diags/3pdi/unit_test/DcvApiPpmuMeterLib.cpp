//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// INCLUDES
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

#include "UTL_UDSTaskDescription.h"
#include "DcvDlogControl.h"
//#include "TestProg.hxx"

#include "UnisonDiagnosticDrivers.h"
#include "dev/UnisonDriver.h"
#include "unit_test/LtxUtso.h"
#include "XDB/Phoenix/derived/registers/THCTL.h"
#include "dev/DcvApiMeter.h"
#include <stdexcept>
#include "dev/DcvApiPmu.h"
#include "dev/DcvApiGenericDlog.h"
#include <stdarg.h>
#include "dev/VThctlBoardCalData.h"
#include "testerbus/manager/TesterBusIf.h"

#include <cmath>

#define FIRST_THCTL_SLOT 30
#define SECOND_THCTL_SLOT 62

using namespace std;
using namespace UTL;
using namespace LTXC::DCVAPI;
using namespace LTXC::DCVAPI::DLOG;
using namespace UDS;
using namespace LTXC::THCTL::SEG2::THC;

#define USE_NEW_CONNECT_DVM     1       // This constant will be here temporarily.
#define	DISPLAY_CAL_POINT_DATA	1
#define REVERSE_GAIN			1
#define	NEGATIVE_OFFSET			1
#define	MULTIPLY_GAIN			0
#define	DISPLAY_OHM_SETIING		0
#define ADC_DAC_BUSY_CHECK      1

enum RunMode
{
	PMU_CALIBRATE = 0,
	PMU_LEVEL_CHECK,
	PMU_VERIFY
};

const int  MAX_BUCKET				= 2;
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// TESTS
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

UTL_UDSGlobalOptions* g_pGlobalOptions = NULL;

DCV::DlogLevel MyDlogLevel()
{
    unsigned int lvl = DCV::DLOG_ON_FAIL;

    if(g_pGlobalOptions)
    {
        switch(g_pGlobalOptions->GetDlogLevel())
        {
            case UDS::DLOG_OFF:  lvl = DCV::DLOG_OFF;
            break;
            case UDS::DLOG_ON:   lvl = DCV::DLOG_ON;
            break;
            default: lvl = DCV::DLOG_ON_FAIL;
        }
    }
    return (DCV::DlogLevel)lvl;
}
/*
This test is a port of /vobs/diags/instruments/thctl/calibration/ThctlForceCurrentCal.cpp test
and ppmu and meter functions are replaced by 3rd party wrapper functions to check it's correctness
	Those ppmu wrapper class members are tested
		init
		set_measure_mode_voltage
		force
		close_relay_cal_bus
		gate_on
		gate_off
		open_relay_cal_bus
		measure_average

	meter wrapper class members are
		DVMPresent
		set_meter_config
		make_meter_measurement
		SetInputResistance
		GetInputResistance

*/

TEST (ThctlForceCurrentCal)
{
	const int		VRF_POINT_COUNT				= 6;
	const int		CAL_POINT_COUNT				= 2;
	const int		CAL_CHAN					= 1;
	const int       SAMPLE_COUNT                = 10;
	const double	VRF_POINTS[VRF_POINT_COUNT] = { 1.00, 0.75, 0.50, 0.25, 0.10, 0.0005 };
	const double	CAL_POINTS[CAL_POINT_COUNT] = { 0.90, 0.10 };
	const double	VRF_CHECK_RANGE				= 0.0005;
	
// Data comes from the table above
	const double	gain_err_uncal[5]			= { 0.01, 0.01, 0.01, 0.01, 0.01};
	const double	offset_err_uncal[5]			= { 60.0e-9, 100.0e-9, 1.0e-6, 10.0e-6, 100.0e-6};
	const double	gain_err_cal[5]				= { 0.0005, 0.0005, 0.0005, 0.0005, 0.001};
	const double	offset_err_cal[5]			= { 6.0e-9, 20.0e-9, 200.0e-9, 2.0e-6, 20.0e-6};
	const double	gain_err_uncal_vmeter[5]	= { 0.01+0.01, 0.01 + 0.01, 0.01 + 0.01, 0.01 + 0.01,
	0.01 + 0.01 };
	const double    offset_err_uncal_vmeter[5]  = { 60.0e-9+375.0e-9, 100.0e-9+3000.0e-9, 1.0e-6+30.0e-6,
	10.0e-6+300.0e-6, 100.0e-6+3.0e-3};
	
	const FloatS	expected_gain = 1.0;
	const FloatS	lo_gain_limit = 0.99;
	const FloatS	hi_gain_limit = 1.01; 
	const FloatS	expected_offset = 0;
	const FloatS	lo_offset_limit = - 0.001;
	const FloatS	hi_offset_limit = 0.001;

	RunMode mode = PMU_CALIBRATE;

	try
	{
		// To output the Dlog messages this commands is needed
		UTL_UDSGlobalOptions globalOptions;
		g_pGlobalOptions = &globalOptions;
		
		globalOptions.SetDlogLevel(DLOG_ON);
		DCV::DcvDlogControl::SetCallback_GetDlogLevel(MyDlogLevel);
                LTXC::Core::Resource thcRsrc("_PHX_THCTL");
		
		
		DLogTestTitle("DC Force Current Cal", 0 ,10000);
		
		StringS ThType = UTL_SYSTEMDIAG::GetTestHeadType();
		if (ThType != "DMDx" && ThType != "DxV")
		{
			cout<< "This test should be run on a DMDx or DxV tester!"<<endl;
			CHECK(false);
			return;
		}

		int thctl_slos[] = {FIRST_THCTL_SLOT, SECOND_THCTL_SLOT};

		bool                bucket_result;
		bool				sim_mode;
		int                 dmm_exist;
		const int		    AUTO_INCREMENT	= 100;
		const int		    force_current	= 1;
		
		unsigned int	    idx				= 1;
		unsigned int        reg_data;
		
		int                 test_id;
		
		double			    reading;
		double			    hi_reading;
		double			    lo_reading;
		double			    mid_reading;
		
		double			    gain[MAX_BUCKET][5][2];
		double			    offset[MAX_BUCKET][5][2];
		
		ThctlBoardCalData * cal_data_ptr;
		
		unsigned int	    irange;
		
		int				    max_count;
		const double *	    point_ptr;
		
		//***********************************************************************************
		//* Waiting period setting
		//* For 10uA Range
		//*		10  MOhm load resistor					-	200 mS
		//*		1   MOhm load resistor					-	20  mS
		//*		100 KOhm load resistor(include 80 KOhm)	-	2   mS
		//*		10  KOhm load resistor					-	200 uS
		//*		< 5 KOhm load resistor					-	200 uS
		//* For 100uA Range
		//*		10  MOhm load resistor					-	20  mS
		//*		1   MOhm load resistor					-	2   mS
		//*		100 KOhm load resistor(include 80 KOhm)	-	200 uS
		//*		< 50KOhm load resistor					-	100 uS
		//***********************************************************************************
		int					wait_period[5]	   = {  2000,    100,     100,    100,   100};
		
		double			    resistor_sim[5]    = {  80000.0, 10000.0, 1000.0, 100.0, 10 };
		double			    resistor_reading[5]= {  80000.0, 10000.0, 1000.0, 100.0, 10 };
		const double	    current_range[5]   = {	10.0e-6, 100.0e-6, 1.0e-3, 10.0e-3, 100.0e-3 };
		
		
		DcvMeter::Measure_Range	
			dmm_res_range[5]   = {	DcvMeter::DCVM_100K_OHM,	DcvMeter::DCVM_10K_OHM,	
		DcvMeter::DCVM_1K_OHM,		DcvMeter::DCVM_100_OHM,	
		DcvMeter::DCVM_100_OHM };
		
		const double dmm_6digit_resolution[5] = {
		/* 6.5 digits on the DCVM_100K_OHM range e.g. 100000.0 */ 0.1,
		/* 6.5 digits on the DCVM_10K_OHM  range e.g. 10000.00 */ 0.01,
		/* 6.5 digits on the DCVM_1K_OHM   range e.g. 1000.000 */ 0.001,
		/* 6.5 digits on the DCVM_100_OHM  range e.g. 100.0000 */ 0.0001,
		/* 6.5 digits on the DCVM_100_OHM  range e.g. 100.0000 */ 0.0001 };
		
		SYSDiagRefResistorS ref_res_mux[5] = {	REF_RESISTOR_80_KOHM, 		REF_RESISTOR_10_KOHM,
		REF_RESISTOR_1_KOHM,		REF_RESISTOR_100_OHM,
		REF_RESISTOR_10_OHM  };
		
		sim_mode = UTL_SYSTEMDIAG::IsSimulationMode();

		DcvMeter g_meter;
		DcvPmu	g_pmu;

		for(int bucket = 0; bucket < MAX_BUCKET; bucket++)
		{
			int slot = thctl_slos[bucket];
                        if (!thcRsrc.constructMask(false)[slot]) continue;

			// Initialize DC subsystems
			UTL_SYSTEMDIAG::InitDCSubSystem(slot);

			char	comment1[128];
			char	comment2[128];
			
			bucket_result = true;
			
			test_id = 0;
			
			// Check the external meter existance.
			dmm_exist = 1;
			if (!sim_mode)
			{
				dmm_exist = g_meter.DVMPresent(slot, true, 0);
			}
			
			if (mode != PMU_LEVEL_CHECK)
			{
				if (dmm_exist == -1)
				{
					DLogTestMessage(1, "Force current: Rear terminals of DMM must be connected.");
					return;
				}
				else
					if (dmm_exist == 0)
				{
					DLogTestMessage(1, "Force current: DMM is required to be connected.");
					return;
				}
			}
			
			//**************************************************************************
			// Setup cal data file environments
			//**************************************************************************
			if (mode != PMU_LEVEL_CHECK)
			{
				bool isCalibration = (mode == PMU_CALIBRATE) ? true : false;
				// If calibration is running, then it is okay for no cal file to
				// be present on the tester, and no warning will be displayed.
        std::string sysType(LTXC::Core::TesterBusIf().getSystemTypeName());
        if (sysType.compare("VTAP") ==0)
          cal_data_ptr = VThctlBoardCalData::GetCalObject(slot, isCalibration);
        else 
          cal_data_ptr = ThctlBoardCalData::GetCalObject(slot, isCalibration);
          
				if (cal_data_ptr == 0)
				{
					DLogFailMessage(slot, CAL_CHAN, test_id + 12, "Force current", 
										  "Failed to access CAL data object.");
					CHECK(false);
					return;
				}
				
				// Initialize the cal data to nominal values and resistance of reference resistor to perfect value
				if (mode == PMU_CALIBRATE)
				{
					for (irange = 0; irange < 5; irange++)
					{
						for (int index = 0; index < 2; index++)
						{
							cal_data_ptr->GetFullList()->m_forceI.setGain(positive,
																		  (UTL::THCTL_I_RANGES)irange, 1.0);
							cal_data_ptr->GetFullList()->m_forceI.setOffset(positive,
																			(UTL::THCTL_I_RANGES)irange, 0.0);
							cal_data_ptr->GetFullList()->m_forceI.setGain(negative,
																		  (UTL::THCTL_I_RANGES)irange, 1.0);
							cal_data_ptr->GetFullList()->m_forceI.setOffset(negative,
																			(UTL::THCTL_I_RANGES)irange, 0.0);
						}
						cal_data_ptr->GetFullList()->m_resistors.setValue((UTL::THCTL_I_RANGES)irange, resistor_sim[irange]);
					}
				}
			}
			
			// Only verify cycle applies cal data to the force and measure values.
			if (mode == PMU_VERIFY)
			{
				if (!UTL_SYSTEMDIAG::IsCalibrated(slot))
				{
					DLogTestMessage(1, "Force current: Thctl is not yet calibrated");
					return;
				}
				UTL_SYSTEMDIAG::UseActualCalValues(slot);
			}
			else
			{
				UTL_SYSTEMDIAG::UseNominalCalValues(slot);
			}
			//***********************************************************************************
			// End of cal data file environment setup
			//***********************************************************************************
			
			UTL_SYSTEMDIAG::InitDCSubSystem(slot);
			
			// Initialize PMU
			g_pmu.init(slot);  // SPR 131179:  moved init here, because it now requires slot as arg.
			
			// Disconnect all the instruments from the cal bus.
			// It may be redundent to do that for the calibration on every bucket, 
			// the following statement could move out of the for loop. Not so sure at this time.
			UTL_SYSTEM::DisconnectAll();
			
			//****************************************************************************
			//* Calibrate reference resistors
			//* When the verify cycle starts, the resistor values will be restored from
			//* calibration data file.
			//****************************************************************************
			if (mode == PMU_CALIBRATE)
			{
				UTL_SYSTEMDIAG::SetRelay(slot, "R_RLF_BLF",	  true);
				UTL_SYSTEMDIAG::SetRelay(slot, "R_RHF_BHF",   true);
				UTL_SYSTEMDIAG::SetRelay(slot, "O_RHS_BHS_N", true);
				UTL_SYSTEMDIAG::SetRelay(slot, "O_RLS_BLS_N", true);
				
				// Connect to DVM with 4 wires
				UTL_SYSTEMDIAG::SetRelay(slot, "O_BLS_DLS_N", true);
				UTL_SYSTEMDIAG::SetRelay(slot, "R_BLF_DLF",   true);
				UTL_SYSTEMDIAG::SetRelay(slot, "R_BHF_DHF",   true);
				UTL_SYSTEMDIAG::SetRelay(slot, "O_BHS_DHS_N", true);
				
				TIME.Wait(500*(1e-6));//WaituSec(500);
				
				for (irange = 0; irange < 5; irange++)
				{
					bool	status;
					
					// Select the resisitor to cal
					UTL_SYSTEMDIAG::SetReferenceResistorMux(slot, ref_res_mux[irange]);
					
					// Set meter for 6.5 digit fast (10 PLC) 4-wire Resistance measurement. Wait
					// time after config built in
					if (!sim_mode)
					{
						g_meter.set_meter_config( DcvMeter::DCVM_FOUR_RES, dmm_res_range[irange],
													  DcvMeter::DCVM_FAST_RATE, dmm_6digit_resolution[irange]);
						
						g_meter.make_meter_measurement(resistor_reading[irange], resistor_sim[irange]);
					}
					else
					{
						resistor_reading[irange] = resistor_sim[irange];
					}
					
					// Checking error within 1% 
					sprintf(comment1, "Cal reference resistor %f Ohms", resistor_sim[irange]);
					status = DLog(test_id, slot, CAL_CHAN, resistor_reading[irange],
										resistor_sim[irange],
										resistor_sim[irange] * 0.995, 
										resistor_sim[irange] * 1.005, 
										DLOG_SCALE_NONE, DLOG_UNIT_OHM, comment1);
					CHECK_EQUAL(status, true);
					
					if (status)
					{
						cal_data_ptr->GetFullList()->m_resistors.setValue((UTL::THCTL_I_RANGES)irange, resistor_reading[irange]);
					}
					bucket_result &= status;
					test_id += AUTO_INCREMENT;
				}
				
				// Disonnect DVM
				UTL_SYSTEMDIAG::SetRelay(slot, "O_BLS_DLS_N", false);
				UTL_SYSTEMDIAG::SetRelay(slot, "R_BLF_DLF",   false);
				UTL_SYSTEMDIAG::SetRelay(slot, "R_BHF_DHF",   false);
				UTL_SYSTEMDIAG::SetRelay(slot, "O_BHS_DHS_N", false);
				
				UTL_SYSTEMDIAG::SetRelay(slot, "R_RLF_BLF",   false);
				UTL_SYSTEMDIAG::SetRelay(slot, "R_RHF_BHF",   false);
				UTL_SYSTEMDIAG::SetRelay(slot, "O_RHS_BHS_N", false);
				UTL_SYSTEMDIAG::SetRelay(slot, "O_RLS_BLS_N", false);
				
				TIME.Wait(500*(1e-6));//WaituSec(500);
			}
			//****************************************************************************
			//* End of reference resistor calibration
			//****************************************************************************
			
			//****************************************************************************
			//* Calibrate force current
			//****************************************************************************
			// Connect to DMM
			if (dmm_exist == 1)
			{
				UTL_SYSTEMDIAG::SetRelay(slot, "O_BLS_DLF_N", true);
				UTL_SYSTEMDIAG::SetRelay(slot, "O_BHS_DHF_N", true);
			}
			else
			{   
				// Connect ref resistor to volt meter
				UTL_SYSTEMDIAG::SetRelay(slot, "S_RES_VMTR_N", true);
			}
			
			// Connect to reference resistor
			UTL_SYSTEMDIAG::SetRelay(slot, "R_RHF_BHF",   true);
			UTL_SYSTEMDIAG::SetRelay(slot, "R_RLF_BLF",   true);
			UTL_SYSTEMDIAG::SetRelay(slot, "O_RHS_BHS_N", true);
			UTL_SYSTEMDIAG::SetRelay(slot, "O_RLS_BLS_N", true);
			
			// Setup connections of voltage source
			UTL_SYSTEMDIAG::SetRelay(slot, "VHS_VHF_N",   true);
			UTL_SYSTEMDIAG::SetRelay(slot, "O_VLS_VLF_N", true);
			UTL_SYSTEMDIAG::SetRelay(slot, "R_VLF_BLF",   true);
			UTL_SYSTEMDIAG::SetRelay(slot, "R_VLF_GND",   true);
			TIME.Wait(0.0005);//WaituSec(500);
			
			if (mode == PMU_CALIBRATE)
			{
				max_count = CAL_POINT_COUNT;
				point_ptr = CAL_POINTS;
				// Set default cal data
			}
			else
				if (mode == PMU_VERIFY)
			{
				max_count = VRF_POINT_COUNT;
				point_ptr = VRF_POINTS;
				// Set current cal data
			}
			else
			{
				max_count = VRF_POINT_COUNT;
				point_ptr = VRF_POINTS;
				// Set default cal data
			}
			
			for (irange = 0; irange < 5; irange++)
			{
				
				// Select the resisitor to cal
				UTL_SYSTEMDIAG::SetReferenceResistorMux(slot, ref_res_mux[irange]);
				
				// Set meter to read voltage
				if (dmm_exist == 1)
				{
					// Set meter for 6.5 digit (11.23456) fast Voltage measurements
					// (10 PLC) on the 10V range (up to 12V)
					if (!sim_mode)
					{
						g_meter.set_meter_config(DcvMeter::DCVM_VOLTS_DC, DcvMeter::DCVM_10_V,
													  DcvMeter::DCVM_FAST_RATE, 0.00001);
						
						// Program DMM input resistance to 10 GOhms
						g_meter.SetInputResistance(10.0E+09);
						
#					if (DISPLAY_OHM_SETIING)
						double res = 0.0;
						res = g_meter.GetInputResistance(0.0);
						cout << "Meter res = " << res << endl;
#					endif
					}
				}
				else
				{
					g_pmu.set_measure_mode_voltage(slot, CAL_CHAN, 10.0);
				}
				
				for (int index = 0; index < 2; index++)
				{
					double		factor;
					
					if (index == 0) 
					{
						factor 	 = +1.0;
					}
					else
					{
						factor   = -1.0;
					}			
					
					// Sequence to force:
					// ::force()
					// ::close_cal_bus_relay()
					// ::gate_on()
					// Iterate {
					//      ::force()
					//      ::gate_on()
					//      Do Measurement
					//      gate_off()   ---> Not so sure yet
					// }
					// ::gate_off()
					// ::open_cal_bus_relay()
					g_pmu.force(slot, CAL_CHAN, 1.0 * factor, 16.0,
								 current_range[irange] * point_ptr[0] * factor,
								 current_range[irange] * factor, DcvPmu::ForceCurrent);
					g_pmu.close_relay_cal_bus(slot, CAL_CHAN);
					g_pmu.gate_on(slot, CAL_CHAN);
					TIME.Wait(wait_period[irange]*(1e-6));//WaituSec(wait_period[irange]);
#               if (ADC_DAC_BUSY_CHECK)
					//*********************************************************************************
					//* Check busy bit to confirm the force is set right
					//*********************************************************************************
					reg_data = UTL_SYSTEMDIAG::ReadRegister(TH_CSR,  slot, 2, 0);
					if (reg_data & TH_CSR_BSY2)
					{
						DLogFailMessage(slot, CAL_CHAN, test_id + 13, "Force current ", 
											  "DAC busy bit stays on when force is set.");
						CHECK(false);
					}
#               endif
					
					if (dmm_exist == 1)
					{
						UTL_SYSTEMDIAG::SetRelay(slot, "O_MLF_BLF_N", false);
						UTL_SYSTEMDIAG::SetRelay(slot, "O_MHF_BHF_N", false);
					}	
					
					for (int counter = 0; counter < max_count; counter++)
					{
						if (counter != 0)
						{
							// Force hi current of range value.
							g_pmu.force(slot, CAL_CHAN, 1.0 * factor, 16.0,
										 current_range[irange] * point_ptr[counter] * factor,
										 current_range[irange] * factor, DcvPmu::ForceCurrent);
							
							g_pmu.gate_on(slot, CAL_CHAN);
							TIME.Wait(wait_period[irange]*(1e-6));//WaituSec(wait_period[irange]);
#                       if (ADC_DAC_BUSY_CHECK)
							//*********************************************************************************
							//* Check busy bit to confirm the force is set right
							//*********************************************************************************
							reg_data = UTL_SYSTEMDIAG::ReadRegister(TH_CSR,  slot, 2, 0);
							if (reg_data & TH_CSR_BSY2)
							{
								DLogFailMessage(slot, CAL_CHAN, test_id + 14, "Force current ", 
													  "DAC busy bit stays on when force is set.");
								CHECK(false);
							}
#                       endif
							
						}
						
						if (dmm_exist == 1)
						{
							if (!sim_mode)
							{
								g_meter.make_meter_measurement(reading, current_range[irange]*point_ptr[counter]*factor*resistor_reading[irange]);
								
#							if (DISPLAY_OHM_SETIING)
								{
									double res = 0.0;
									res = g_meter.GetInputResistance(0.0);
									cout << "Meter res = " << res << endl;
								}
#							endif
							}
							else
							{
								reading = current_range[irange]*point_ptr[counter]*factor*resistor_reading[irange];
							}
						}
						else
						{
							g_pmu.measure_average(slot, CAL_CHAN, SAMPLE_COUNT, 0.0, reading);
#                       if (ADC_DAC_BUSY_CHECK)
							//*********************************************************************************
							//* Check busy bit to confirm the measurement is valid
							//*********************************************************************************
							reg_data = UTL_SYSTEMDIAG::ReadRegister(TH_CSR,  slot, 2, 0);
							if (reg_data & TH_CSR_BSY1)
							{
								DLogFailMessage(slot, CAL_CHAN, test_id + 15, "Force current ", 
													  "DAC busy bit stays on when measurement is taken.");
								CHECK(false);
							}
#                       endif
							
						}
						
//					g_pmu.gate_off(slot, CAL_CHAN);
//					g_pmu.open_relay_cal_bus(slot, CAL_CHAN);
						
						reading = reading / resistor_reading[irange];
						
						if (mode == PMU_CALIBRATE)
						{
							if (point_ptr[counter] == 0.90)
							{
								hi_reading = reading;
							}
							else
								if (point_ptr[counter] == 0.10)
							{
								lo_reading = reading;
							}
#						if (DISPLAY_CAL_POINT_DATA)
							{
								double	current_val;
								
								current_val = current_range[irange] * point_ptr[counter] * factor;
								sprintf(comment1, "Force %f A [Range +/-%f A]", current_val, current_range[irange]);
								bucket_result &= DLog(test_id, slot, CAL_CHAN, reading, current_val,
															current_val - (::fabs(current_val) * gain_err_uncal[irange] + offset_err_uncal[irange]),
															current_val + (::fabs(current_val) * gain_err_uncal[irange] + offset_err_uncal[irange]),
															DLOG_SCALE_AUTO, DLOG_UNIT_AMP, comment1);
							}
#						endif
						}
						else
						{
							double	current_val;
							
							current_val = current_range[irange] * point_ptr[counter] * factor;
							sprintf(comment1, "Force %f A [Range +/-%f A]", current_val, current_range[irange]);
							if (mode == PMU_LEVEL_CHECK)
							{
								if (dmm_exist == 1)
								{
									bool local_status = DLog(test_id, slot, CAL_CHAN, reading, current_val,
															current_val - (::fabs(current_val) * gain_err_uncal[irange] + offset_err_uncal[irange]),
															current_val + (::fabs(current_val) * gain_err_uncal[irange] + offset_err_uncal[irange]),
															DLOG_SCALE_AUTO, DLOG_UNIT_AMP, comment1);
									CHECK_EQUAL(local_status, true);
								}
								else
								{
									bool local_status = DLog(test_id + 10, slot, CAL_CHAN, reading, current_val,
														current_val - (::fabs(current_val) * gain_err_uncal_vmeter[irange] + offset_err_uncal_vmeter[irange]),
														current_val + (::fabs(current_val) * gain_err_uncal_vmeter[irange] + offset_err_uncal_vmeter[irange]),
														DLOG_SCALE_AUTO, DLOG_UNIT_AMP, comment1);
									CHECK_EQUAL(local_status, true);
								}
							}
							else
							{
								bool local_status = DLog(test_id, slot, CAL_CHAN, reading, current_val,
														current_val - (::fabs(current_val) * gain_err_cal[irange] + offset_err_cal[irange]),
														current_val + (::fabs(current_val) * gain_err_cal[irange] + offset_err_cal[irange]),
														DLOG_SCALE_AUTO, DLOG_UNIT_AMP, comment1);
								CHECK_EQUAL(local_status, true);
							}
						}
						test_id += AUTO_INCREMENT;
						
					}   // loop for counter
					
					g_pmu.gate_off(slot, CAL_CHAN);
					g_pmu.open_relay_cal_bus(slot, CAL_CHAN);
					TIME.Wait(500*(1e-6));//WaituSec(500);
					
					if (mode == PMU_CALIBRATE)
					{
						
#					if (!REVERSE_GAIN)
						gain[bucket][irange][index] = (hi_reading - lo_reading) /
							(current_range[irange] * (point_ptr[0] - point_ptr[1])) * factor;
#					else
						gain[bucket][irange][index] = ((current_range[irange] * (point_ptr[0] - point_ptr[1]))
													   * factor) / (hi_reading - lo_reading);
#					endif
						
#					if (!MULTIPLY_GAIN)
						offset[bucket][irange][index] = lo_reading -
							(current_range[irange] * point_ptr[1] * factor) / gain[bucket][irange][index];
#					else // MULTIPLY_GAIN
						offset[bucket][irange][index] = lo_reading * gain[bucket][irange][index] -
							(current_range[irange] * point_ptr[1] * factor);
#					endif // MULTIPLY_GAIN
						
#					if (NEGATIVE_OFFSET)
						offset[bucket][irange][index] = -offset[bucket][irange][index];
#					endif 	// NEGATIVE_OFFSET
						
						if (index == 0) 
						{
							sprintf(comment1, "Gain of positive current [Range +/- %f A]",
									current_range[irange]);
							sprintf(comment2, "Offset of positive current [Range +/- %f A]",
									current_range[irange]);
						}
						else
						{
							sprintf(comment1, "Gain of negative current [Range +/- %f A]",
									current_range[irange]);
							sprintf(comment2, "Offset of negative current [Range +/- %f A]",
									current_range[irange]);
						}
						bucket_result &= DLog(test_id, slot, CAL_CHAN, gain[bucket][irange][index],
													expected_gain, lo_gain_limit, hi_gain_limit,
													DLOG_SCALE_NONE, DLOG_UNIT_NONE, comment1);
						test_id += AUTO_INCREMENT;
						
						// Range zero need make offset limits 6 times wider than the rest of range limits
						double	error_range_factor[5] = { 6.0, 1.0, 1.0, 1.0, 1.0 };
						
						bucket_result &= DLog(test_id, slot, CAL_CHAN, offset[bucket][irange][index], expected_offset,
													current_range[irange] * lo_offset_limit * error_range_factor[irange],
													current_range[irange] * hi_offset_limit * error_range_factor[irange],
													DLOG_SCALE_AUTO, DLOG_UNIT_AMP, comment2);
						test_id += AUTO_INCREMENT;
					}
					
					// Apply the gain and offset to H/W and save to cal data file
					
				}	// for loop for index
				
			}	// for loop for irange
			
			// Disconnect to DMM
			if (dmm_exist == 1)
			{
				UTL_SYSTEMDIAG::SetRelay(slot, "O_BLS_DLF_N", false);
				UTL_SYSTEMDIAG::SetRelay(slot, "O_BHS_DHF_N", false);
			}
			
			UTL_SYSTEMDIAG::SetRelay(slot, "R_RHF_BHF",   false);
			UTL_SYSTEMDIAG::SetRelay(slot, "R_RLF_BLF",   false);
			UTL_SYSTEMDIAG::SetRelay(slot, "O_RHS_BHS_N", false);
			UTL_SYSTEMDIAG::SetRelay(slot, "O_RLS_BLS_N", false);
			
			UTL_SYSTEMDIAG::SetRelay(slot, "S_RES_VMTR_N",false);
			
			UTL_SYSTEMDIAG::SetRelay(slot, "VHS_VHF_N",   false);
			UTL_SYSTEMDIAG::SetRelay(slot, "O_VLS_VLF_N", false);
			UTL_SYSTEMDIAG::SetRelay(slot, "R_VLF_BLF",   false);
			UTL_SYSTEMDIAG::SetRelay(slot, "R_VLF_GND",   false);
			TIME.Wait(500*(1e-6));//WaituSec(500);
			
			// Clean up the connections before leaving the instrument
			UTL_SYSTEM::DisconnectAll();
			
			// Initialize PMU
			g_pmu.init(slot);

			CHECK_EQUAL(bucket_result, true);

			if (mode == PMU_CALIBRATE)
			{
				if (bucket_result)
				{
					for (irange = 0; irange < 5; irange++)
					{
						for (int index = 0; index < 2; index++)
						{
							cal_data_ptr->GetFullList()->m_forceI.setGain(positive,
																		  (UTL::THCTL_I_RANGES)irange, gain[bucket][irange][index]);
							cal_data_ptr->GetFullList()->m_forceI.setOffset(positive,
																			(UTL::THCTL_I_RANGES)irange, offset[bucket][irange][index]);
							cal_data_ptr->GetFullList()->m_forceI.setGain(negative,
																		  (UTL::THCTL_I_RANGES)irange, gain[bucket][irange][index]);
							cal_data_ptr->GetFullList()->m_forceI.setOffset(negative,
																			(UTL::THCTL_I_RANGES)irange, offset[bucket][irange][index]);
						}
					}
				}
				// don't save calibration result as this thest
				// is for ppmu and meter wrapper function test
				//cal_data_ptr->SetXML(slot);
				//cal_data_ptr->saveFile(slot);
			}

			UTL_SYSTEMDIAG::InitDCSubSystem(slot);
			
		}	// for loop for bucket
	}
	catch(...)
	{
	}
}

/*
This test is a port of /vobs/diags/instruments/thctl/calibration/ThctlForceVoltageCal.cpp test
and ppmu and meter functions are replaced by 3rd party wrapper functions to check it's correctness
	Those ppmu wrapper class members are tested
		init
		set_measure_mode_voltage
		force
		close_relay_cal_bus
		gate_on
		gate_off

	meter wrapper class members are
		DVMPresent
		set_meter_config
		make_meter_measurement
		ConnectDVMVoltage
		DisconnectDVMVoltage
*/
TEST (ThForceVoltageCalVrf)
{
	const FloatS	expected_gain = 1.0;
	const FloatS	lo_gain_limit = 0.99;
	const FloatS	hi_gain_limit = 1.01; 
	
	const FloatS	expected_offset = 0;
	const FloatS	lo_offset_limit = - 0.01;
	const FloatS	hi_offset_limit = 0.01;
	
	// Data comes from the table above
	const double	gain_err_uncal		= 0.01;
	const double	offset_err_uncal	= 0.01;
	const double	gain_err_cal		= 0.0002;
	const double	offset_err_cal		= 0.001;
	const double	gain_err_vmeter		= 0.01;
	const double	offset_err_vmeter	= 0.03;
	
	const double	VRF_CHECK_RANGE		= 0.0002;
	const double	CAL_PNTS[2][2] 		= { {  0.0,     10.0},
	{ -1.0e-9, -10.0}
	};
	const double	CHK_PNTS[2][8]		= { { 16.0, 12.0, 9.0, 6.0, 3.0, 0.0, -3.0, -6.0},
	{ 6.0, 3.0, 0.0, -3.0, -6.0, -9.0, -12.0, -16.0}
	};
	const double	CHK_PNTS_NODMM[2][8]= { { 10.0, 8.0, 6.0, 4.0, 2.0, 0.0, -3.0, -6.0},
	{ 6.0, 3.0, 0.0, -2.0, -4.0, -6.0, -8.0, -10.0}
	};
	const double	VRF_PNTS[2][9]		= { { 16.0, 12.0, 9.0, 6.0, 3.0, 0.0, -1.0e-9, -3.0, -6.0},
	{ 6.0, 3.0, 0.0, -1.0e-9, -3.0, -6.0, -9.0, -12.0, -16.0}
	};
	const double	VRF_PNTS_NODMM[2][9]= { { 10.0, 8.0, 6.0, 4.0, 2.0, 0.0, -1.0e-9, -3.0, -6.0},
	{ 6.0, 3.0, 0.0, -1.0e-9, -2.0, -4.0, -6.0, -8.0, -10.0}
	};
	
	const double	CAL_MAX[2]			= { 10.0,   5.0 };
	const double    CAL_MIN[2]          = { -5.0,  -10.0};
	const double	VRF_MAX_DMM_USED[2] = { 16.0,   6.0 };		
	const double	VRF_MIN_DMM_USED[2] = { -6.0,  -16.0};		
	const double	VRF_MAX_NO_DMM[2] 	= { 10.0,   6.0 };		
	const double	VRF_MIN_NO_DMM[2]	= { -6.0,  -10.0};		
	const int		CAL_POINTS			= 2;
	const int		CHK_POINTS			= 8;
	const int		VRF_POINTS			= 9;
	const int		CAL_CHAN			= 1;
	const int       SAMPLE_COUNT        = 10;

	bool                bucket_result;
    int                 dmm_exist;
	const int		    AUTO_INCREMENT	= 100;
	
    int                 test_id;
	
	unsigned int	    idx				= 1;
	unsigned int	    chan			= CAL_CHAN;
    unsigned int        reg_data;
	
	double			    max_force;
	double			    min_force;
	double			    test_gap;
	double				force_range;
	int				    check_pt;
	
	double			    reading1;
	double			    reading2;
	double			    gain_p[MAX_BUCKET];
	double			    gain_n[MAX_BUCKET];
	double			    offset_p[MAX_BUCKET];
	double			    offset_n[MAX_BUCKET];
	char			    comment1[128];
	char			    comment2[128];
    char                test_name[80];
	
    bool				sim_mode;
	
	int thctl_slos[] = {FIRST_THCTL_SLOT, SECOND_THCTL_SLOT};

	ThctlBoardCalData * cal_data_ptr;
	
	sim_mode = UTL_SYSTEMDIAG::IsSimulationMode();
	
	RunMode mode = PMU_CALIBRATE;

	if (mode == PMU_CALIBRATE)
	{
        sprintf(test_name, "DC Force Voltage Cal");
	}
	else
		if (mode == PMU_VERIFY)
	{
		sprintf(test_name, "DC Force Voltage Vrf");
	}
	else
	{
		sprintf(test_name, "DC Force Voltage Chk");
	}

	try
	{
		// To output the Dlog messages this commands is needed
		UTL_UDSGlobalOptions globalOptions;
		g_pGlobalOptions = &globalOptions;
                LTXC::Core::Resource thcRsrc("_PHX_THCTL");
		
		globalOptions.SetDlogLevel(DLOG_ON);
		DCV::DcvDlogControl::SetCallback_GetDlogLevel(MyDlogLevel);
		
		DLogTestTitle(test_name, 10000, 20000);
		
		StringS ThType = UTL_SYSTEMDIAG::GetTestHeadType();
		if (ThType != "DMDx" && ThType != "DxV")
		{
			cout<< "This test should be run on a DMDx or DxV tester!"<<endl;
			CHECK(false);
			return;
		}

		DcvMeter g_meter;
		DcvPmu	g_pmu;

		for (int bucket = 0; bucket < MAX_BUCKET; bucket++)
		{
			int slot = thctl_slos[bucket];
                        if (!thcRsrc.constructMask(false)[slot]) continue;
			
			// Initialize DC subsystems
			UTL_SYSTEMDIAG::InitDCSubSystem(slot);

			bucket_result   = true;

			test_id = 0;

			// Check the external meter existance.
			dmm_exist = 1;
			if (!sim_mode)
			{
				dmm_exist = g_meter.DVMPresent(slot, true, 0);
			}
			
			
			// Set meter to read voltage
			if (dmm_exist == 1)
			{
				if (!sim_mode)
				{
					if (mode == PMU_CALIBRATE) {
						// CAL_PNTS are +10V to -10V
						// Set meter for 6.5 digit (11.2345) fast (10 PLC) Voltage
						// measurements on the 10V range (up to 12V)
						g_meter.set_meter_config(DcvMeter::DCVM_VOLTS_DC,
													  DcvMeter::DCVM_10_V, DcvMeter::DCVM_FAST_RATE, 0.00001);
					}
					else {
						// VRF_PNTS are +16V to -16V
						// Set meter for 6.5 digit (112.345) fast (10 PLC) Voltage
						// measurements on the 100V range (up to 120V)
						g_meter.set_meter_config(DcvMeter::DCVM_VOLTS_DC,
													  DcvMeter::DCVM_100_V, DcvMeter::DCVM_FAST_RATE, 0.0001);
					}
				}
			}
			else
				if (dmm_exist == -1)
			{
				if (mode != PMU_LEVEL_CHECK)
				{
					DLogTestMessage(1, "Force voltage: Rear terminals of DMM must be connected.");
					return;
				}
			}
			else
			{
				if (mode != PMU_LEVEL_CHECK)
				{
					DLogTestMessage(1, "Force voltag: DMM is required to be connected.");
					return;
				}
			}
			
			// Initialize DC subsystems
			UTL_SYSTEMDIAG::InitDCSubSystem(slot);
			
			//***********************************************************************************
			// Setup cal data file environments
			//***********************************************************************************
			if (mode != PMU_LEVEL_CHECK)
			{
				bool isCalibration = (mode == PMU_CALIBRATE) ? true : false;
				// If calibration is running, then it is okay for no cal file to
				// be present on the tester, and no warning will be displayed.
        std::string sysType(LTXC::Core::TesterBusIf().getSystemTypeName());
        if (sysType.compare("VTAP") ==0)
          cal_data_ptr = VThctlBoardCalData::GetCalObject(slot, isCalibration);
        else 
          cal_data_ptr = ThctlBoardCalData::GetCalObject(slot, isCalibration);
          
				if (cal_data_ptr == 0)
				{
					DLogFailMessage(slot, chan, test_id + 12, "Force voltage ", 
										  "Failed to access CAL data object.");
					CHECK(false);
					return;
				}
				
				if (mode == PMU_CALIBRATE)
				{
					cal_data_ptr->GetFullList()->m_forceV.setGain(positive, 1.0);
					cal_data_ptr->GetFullList()->m_forceV.setOffset(positive, 0.0);
					cal_data_ptr->GetFullList()->m_forceV.setGain(negative, 1.0);
					cal_data_ptr->GetFullList()->m_forceV.setOffset(negative, 0.0);
				}
			}
			
			// Only verify cycle applies cal data to the force and measure values.
			if (mode == PMU_VERIFY)
			{
				if (!UTL_SYSTEMDIAG::IsCalibrated(slot))
				{
					DLogFailMessage(slot, chan, test_id + 13, "Force voltage ", 
										  "Thctl is not yet calibrated");
					CHECK(false);
					return;
				}
				
				UTL_SYSTEMDIAG::UseActualCalValues(slot);
			}
			else
			{
				UTL_SYSTEMDIAG::UseNominalCalValues(slot);
			}
			//***********************************************************************************
			// End of cal data file environment setup
			//***********************************************************************************
			
			// Initialize PMU
			g_pmu.init(slot);  // SPR 131179:  moved init here, because it now requires slot as arg.
			
			if (dmm_exist != 1)
			{
				g_pmu.set_measure_mode_voltage(slot, chan, 10.0);
			}
			
			// Disconnect all the instruments from the cal bus.
			// It may be redundent to do that for the calibration on every bucket, 
			// the following statement could move out of the for loop. Not so sure at this time.
			UTL_SYSTEM::DisconnectAll();
			
			// Close relays to connect to DMM
			if (dmm_exist == 1)
			{
	#           if (USE_NEW_CONNECT_DVM)
				if (!sim_mode)
				{
					g_meter.ConnectDVMVoltage(slot, false);
				}
				
	#           else    // USE_NEW_CONNECT_DVM
				UTL_SYSTEMDIAG::SetRelay(slot, "O_BHF_DHF_N", true);
				UTL_SYSTEMDIAG::SetRelay(slot, "O_BLF_DLF_N", true);
	#           endif   // USE_NEW_CONNECT_DVM
				
				TIME.Wait(500*(1e-6));//WaituSec(500);
			}
			
			for (int range = 0; range < 2; range++)
			{
				double	voltage_force;
				
				// reading1 will preserve the first check point reading
				// reading2 is used to save second check point reading
				reading1        = 99999.999;
				reading2        = 99999.999;
				
				if (mode == PMU_CALIBRATE)
				{
					check_pt  = CAL_POINTS;
				}
				else
					if (mode == PMU_VERIFY)
				{
					check_pt  = VRF_POINTS;
				}
				else
				{
					check_pt  = CHK_POINTS;
				}
				
				// Force 10V. The bucket number is put at the location of channel number, 
				// that is used to identify which THCTL is involved. 
				//
				// Sequence to force:
				// ::force()
				// ::close_cal_bus_relay()
				// ::gate_on()
				// Iterate {
				//      ::force()
				//      ::gate_on()
				//      Do Measurement
				//      gate_off()   ---> Not so sure yet
				// }
				// ::gate_off()
				// ::open_cal_bus_relay()
				
				if (range == 0) force_range =  16.0;
				else			force_range = -16.0;
				
				if (mode == PMU_CALIBRATE)
				{
					voltage_force = CAL_PNTS[range][0];
				}
				else
				{
					if (dmm_exist == 1)
					{
						voltage_force = VRF_PNTS[range][0];
					}
					else
					{
						voltage_force = VRF_PNTS_NODMM[range][0];
					}
				}
				
				g_pmu.force(slot, chan, voltage_force, force_range, 10.0e-3, 10.0e-3, DcvPmu::ForceVoltage);
				UTL_SYSTEMDIAG::SetVoltageForceConfig(slot, voltage_force, force_range);
				g_pmu.close_relay_cal_bus(slot, chan);
				TIME.Wait(500*(1e-6));//WaituSec(500);
				g_pmu.gate_on(slot, chan);
				
	#           if (ADC_DAC_BUSY_CHECK)
				//*********************************************************************************
				//* Check busy bit to confirm the force is set right
				//*********************************************************************************
				reg_data = UTL_SYSTEMDIAG::ReadRegister(TH_CSR,  slot, 2, 0);
				if (reg_data & TH_CSR_BSY2)
				{
					DLogFailMessage(slot, chan, test_id + 13, "Force voltage ", 
										  "DAC busy bit stays on when force is set.");
					CHECK(false);
				}
	#           endif
				
				for (int counter = 0; counter < check_pt; counter++)
				{
					if (mode == PMU_CALIBRATE)
					{
						voltage_force = CAL_PNTS[range][counter];
						max_force = CAL_PNTS[range][1];
						min_force = CAL_PNTS[range][0];
					}
					else
						if (mode == PMU_VERIFY)
					{
						if (dmm_exist == 1)
						{
							voltage_force = VRF_PNTS[range][counter];
						}
						else
						{
							voltage_force = VRF_PNTS_NODMM[range][counter];
						}
					}
					else
					{
						if (dmm_exist == 1)
						{
							voltage_force = CHK_PNTS[range][counter];
						}
						else
						{
							voltage_force = CHK_PNTS_NODMM[range][counter];
						}
					}
					
					if (counter != 0) {
						g_pmu.force(slot, chan, voltage_force, force_range, 10.0e-3, 10.0e-3, DcvPmu::ForceVoltage);
						g_pmu.gate_on(slot, chan);
	#                   if (ADC_DAC_BUSY_CHECK)
						//*********************************************************************************
						//* Check busy bit to confirm the force is set right
						//*********************************************************************************
						reg_data = UTL_SYSTEMDIAG::ReadRegister(TH_CSR,  slot, 2, 0);
						if (reg_data & TH_CSR_BSY2)
						{
							DLogFailMessage(slot, chan, test_id + 14, "Force voltage ", 
												  "DAC busy bit stays on when force is set.");
							CHECK(false);
						}
	#                   endif
					}
					
					// When the PMU spec. is changed, 100 uS waiting period is required.
					TIME.Wait(100*(1e-6));//WaituSec(100);
					
					if (dmm_exist == 1)
					{
						if (!sim_mode)
						{
							g_meter.make_meter_measurement(reading2, voltage_force);
						}
						else
						{
							reading2 = voltage_force;
						}
					}
					else
					{
						g_pmu.measure_average(slot, chan, SAMPLE_COUNT, 0.0, reading2);
	#                   if (ADC_DAC_BUSY_CHECK)
						//*********************************************************************************
						//* Check busy bit to confirm the measurement is valid
						//*********************************************************************************
						reg_data = UTL_SYSTEMDIAG::ReadRegister(TH_CSR,  slot, 2, 0);
						if (reg_data & TH_CSR_BSY1)
						{
							DLogFailMessage(slot, chan, test_id + 15, "Force voltage", 
												  "DAC busy bit stays on when measurement is taken.");
							CHECK(false);
						}
	#                   endif
						
					}
					
	//				g_pmu->gate_off(slot, chan);
	//				g_pmu->open_relay_cal_bus(slot, chan);
					
					if (reading1 == 99999.999)
					{
						reading1 = reading2;
					}
					
					if (mode == PMU_LEVEL_CHECK)
					{
						if (range == 0)
						{
							sprintf(comment1, "Force %f V [Range(16V, -6V]", voltage_force);
						}
						else
						{
							sprintf(comment1, "Force %f V [Range(6V, -16V]", voltage_force);
						}
						
						// The limits settings are defined at the beginning of the file
						if (dmm_exist == 1)
						{
							bool local_status = DLog(test_id, slot, chan, reading2, voltage_force, 
													voltage_force - (::fabs(voltage_force) * gain_err_uncal + offset_err_uncal),
													voltage_force + (::fabs(voltage_force) * gain_err_uncal + offset_err_uncal),
													DLOG_SCALE_NONE, DLOG_UNIT_VOLT, comment1);
							CHECK_EQUAL(local_status, true);
						}
						else
						{
							bool local_status = DLog(test_id + 10, slot, chan, reading2, voltage_force, 
													voltage_force - (::fabs(voltage_force) * (gain_err_uncal + gain_err_vmeter) +
																	(offset_err_uncal + offset_err_vmeter)),
													voltage_force + (::fabs(voltage_force) * (gain_err_uncal + gain_err_vmeter) +
																	(offset_err_uncal + offset_err_vmeter)),
													DLOG_SCALE_NONE, DLOG_UNIT_VOLT, comment1);
							CHECK_EQUAL(local_status, true);
						}
					}
					else
					{
						if (range == 0)
						{
							if (mode == PMU_VERIFY)
							{
								if (voltage_force == 0.0)
									sprintf(comment1, "Force %f V [Range(16V, -6V](Positive)", voltage_force);
								else if (voltage_force == -1.0e-9)
									sprintf(comment1, "Force %f V [Range(16V, -6V](Negative)", voltage_force);
								else
									sprintf(comment1, "Force %f V [Range(16V, -6V]", voltage_force);
							}
							else
							{
								sprintf(comment1, "Force %f V [Range(16V, -6V]", voltage_force);
							}
						}
						else
						{
							if (mode == PMU_VERIFY)
							{
								if (voltage_force == 0.0)
									sprintf(comment1, "Force %f V [Range(6V, -16V](Positive)", voltage_force);
								else if (voltage_force == -1.0e-9)
									sprintf(comment1, "Force %f V [Range(6V, -16V](Negative)", voltage_force);
								else
									sprintf(comment1, "Force %f V [Range(6V, -16V]", voltage_force);
							}
							else
							{
								sprintf(comment1, "Force %f V [Range(6V, -16V]", voltage_force);
							}
						}
						
						if (mode == PMU_CALIBRATE)
						{
							bucket_result &= DLog(test_id, slot, chan, reading2, voltage_force, 
														voltage_force - (::fabs(voltage_force) * gain_err_uncal + offset_err_uncal),
														voltage_force + (::fabs(voltage_force) * gain_err_uncal + offset_err_uncal),
														DLOG_SCALE_NONE, DLOG_UNIT_VOLT, comment1);
						}
						else
						{
							bool local_status = DLog(test_id, slot, chan, reading2, voltage_force, 
													voltage_force - (::fabs(voltage_force) * gain_err_cal + offset_err_cal),
													voltage_force + (::fabs(voltage_force) * gain_err_cal + offset_err_cal),
													DLOG_SCALE_NONE, DLOG_UNIT_VOLT, comment1);
							CHECK_EQUAL(local_status, true);
						}
					}
					
					test_id += AUTO_INCREMENT;
				}
				
				g_pmu.gate_off(slot, chan);
				
				if (mode == PMU_CALIBRATE)
				{
					if (reading1 == reading2)
					{
						if (sim_mode)
						{
							// Both readings are identical, it must be under simulation mode
							// Make ideal data for both gain and offset
							if (range == 0)
							{
								gain_p[bucket]   = 1.0;
								offset_p[bucket] = 0.001;
							}
							else
							{
								gain_n[bucket]   = 1.0;
								offset_n[bucket] = 0.001;
							}
						}
						else
						{
							// If the readings are identical, force it to fail.
							if (range == 0)
							{
								gain_p[bucket]   = 1000.0;
								offset_p[bucket] = 100.0;
							}
							else
							{
								gain_n[bucket]   = 1000.0;
								offset_n[bucket] = 100.0;
							}
							
						}
					}
					else
					{
						if (range == 0)
						{
							// max_force = 10V ====> reading2
							// min_force = 0V  ====> reading1
	#						if (!REVERSE_GAIN)
							gain_p[bucket] 		= (reading1 - reading2) / (min_force - max_force);
	#						else
							gain_p[bucket] 		= (min_force - max_force) / (reading1 - reading2);
	#						endif
							
	#						if (!MULTIPLY_GAIN)
							offset_p[bucket] 	= reading1 - (min_force / gain_p[bucket]);
	#						else 	// MULTIPLY_GAIN
							offset_p[bucket] 	= reading1 * gain_p[bucket] - min_force;
	#						endif 	// MULTIPLY_GAIN
							
	#						if (NEG_OFFSET)
							offset_p[bucket] 	= -offset_p[bucket];
	#						endif 	// NEG_OFFSET
							
						}
						else
						{
							// max_force = -10V     ===> reading2
							// min_force = -1.0e-9V ===> reading1
	#						if (!REVERSE_GAIN)
							gain_n[bucket] 		= (reading2 - reading1) / (max_force - min_force);
	#						else
							gain_n[bucket] 		= (max_force - min_force) / (reading2 - reading1);
	#						endif
							
	#						if (!MULTIPLY_GAIN)
							offset_n[bucket] 	= reading1 - (min_force / gain_n[bucket]);
	#						else 	// MULTIPLY_GAIN
							offset_n[bucket] 	= reading1 * gain_n[bucket] - min_force;
	#						endif 	// MULTIPLY_GAIN
							
	#						if (NEG_OFFSET)
							offset_n[bucket] 	= -offset_n[bucket];
	#						endif 	// NEG_OFFSET
							
						}
					}
					
					if (range == 0)
					{
						sprintf(comment1, "Gain of positive voltage");
						sprintf(comment2, "Offset of positive voltage");
						bucket_result &= DLog(test_id, slot, chan, gain_p[bucket], expected_gain,
													lo_gain_limit, hi_gain_limit,
													DLOG_SCALE_NONE, DLOG_UNIT_NONE, comment1);
						test_id += AUTO_INCREMENT;
						
						bucket_result &= DLog(test_id, slot, chan, offset_p[bucket], 
													expected_offset, lo_offset_limit, hi_offset_limit,
													DLOG_SCALE_NONE, DLOG_UNIT_VOLT, comment2);
						test_id += AUTO_INCREMENT;
						
					}
					else
					{
						sprintf(comment1, "Gain of negative voltage");
						sprintf(comment2, "Offset of negative voltage");
						bucket_result &= DLog(test_id, slot, chan, gain_n[bucket], expected_gain,
													lo_gain_limit, hi_gain_limit,
													DLOG_SCALE_NONE, DLOG_UNIT_NONE, comment1);
						test_id += AUTO_INCREMENT;
						
						bucket_result &= DLog(test_id, slot, chan, offset_n[bucket],
													expected_offset, lo_offset_limit, hi_offset_limit,
													DLOG_SCALE_NONE, DLOG_UNIT_VOLT, comment2);
						test_id += AUTO_INCREMENT;
					}
				}
			}
			
			// Open relays to disconnect to DMM
			if (dmm_exist == 1)
			{
	#           if (USE_NEW_CONNECT_DVM)
				if (!sim_mode)
				{
					g_meter.DisconnectDVM(slot);
				}
	#           else    // USE_NEW_CONNECT_DVM
				UTL_SYSTEMDIAG::SetRelay(slot, "O_BHF_DHF_N", false);
				UTL_SYSTEMDIAG::SetRelay(slot, "O_BLF_DLF_N", false);
	#           endif    // USE_NEW_CONNECT_DVM
				
				TIME.Wait(500*(1e-6));//WaituSec(500);
			}
			
			// How do I check whether the gain and offset are legal value?
			// The resultion of DAC is needed to verify gain and offset are within the range.
			// Once the gain and offset are checkable, the datalogger will be generated.
			// How do I save the data in the file? 
			
			// Clean up the connections before leaving the instrument
			UTL_SYSTEM::DisconnectAll();
			
			g_pmu.init(slot);
			
			CHECK_EQUAL(bucket_result, true);
			if (mode == PMU_CALIBRATE)
			{
				if (bucket_result)
				{
					cal_data_ptr->GetFullList()->m_forceV.setGain(positive, gain_p[bucket]);
					cal_data_ptr->GetFullList()->m_forceV.setOffset(positive, offset_p[bucket]);
					cal_data_ptr->GetFullList()->m_forceV.setGain(negative, gain_n[bucket]);
					cal_data_ptr->GetFullList()->m_forceV.setOffset(negative, offset_n[bucket]);
				}
				// don't save calibration result as this thest
				// is for ppmu and meter wrapper function test
				//cal_data_ptr->SetXML(slot);
				//cal_data_ptr->saveFile(slot);
				
			}
			
			UTL_SYSTEMDIAG::InitDCSubSystem(slot);
		} //end bucket loop
	}
	catch(...)
	{
	}
}

#define DEBUG_TEST_ENABLE       0
#define REGULAR_TEST_ENABLE     1
#define FAIL_TEST_ENABLE        0

const int  IMA_BASE_SLOT[MAX_BUCKET]= { 0, 32};

const unsigned short	CAL_CHAN			= 1;
const double			vrange				= 16.0;
const double			not_used			= TR_NO_FLOAT;
const double			no_force			= -1.0;

const	int				CAGE_1_FIRST_SLOT	= IMA_BASE_SLOT[0];
const	int				CAGE_1_LAST_SLOT	= IMA_BASE_SLOT[0] + 30;
const	int				CAGE_2_FIRST_SLOT	= IMA_BASE_SLOT[1];
const	int				CAGE_2_LAST_SLOT	= IMA_BASE_SLOT[1] + 30;

class RelayTestClass {
public:
	StringS	 			TestedRelay;			// Target relay to be tested. (END_TST is used for last record)
	StringS  			PathConnection[8];		// The relays on the test path should be closed.
	StringS	 			MeasureConnection[2];	// The relays on the measure path should be closed.
    SYSDiagRefResistorS	select;					// Load resistor used.
	double	 			IRange;					// The range of force current (if force voltage, set not_used)
	double	 			IForce;					// The current force (if force voltage , set not_used)
	double	 			VForce;					// The voltage force (if force current, set not_used)
	double	 			SecondForce;			// The second time force voltage/current.
	double	 			ThirdForce;				// The third time force voltage/current.
	double	 			ExpectClose;			// Expected measure voltage when relay is closed.	
	double	 			ExpectOpen;				// Expected measure voltage when relay is opend.
	double	 			LimitHiClose;			// High limit when relay is closed.
	double	 			LimitLoClose;			// Low limit when relay is closed.
	double	 			LimitHiOpen;			// High limit when relay is opened.
	double	 			LimitLoOpen;			// Low limit when relay is opened.
	int	 			    WaitPeriod[6];			// Waiting periods for each stage
	bool 	 			ground;					// Whether to gound the circuit to discharge
}  	RelayTestMatrix[] = 
{
#   if (DEBUG_TEST_ENABLE)
	// tstRelay       Connect Relays---------------------------------------------------------------------------------------------------->     Measure relays------------->    IRng Sel      			 IR         IF         VF         2ndF      3rdF       C_exp  O_exp  CHL    CLL    OHL    OLL    D0       D1     D2    D3      D4    D5    Ground         
	{ "O_BHF_DHF_N",  "VHF_BHF",     "R_VLF_GND",   "VHS_VHF_N",   "O_VLS_VLF_N", "       ",      "       ",      "       ",    "       ",    "O_MHF_BHF_N",  "O_MLF_GND_N",  REF_RESISTOR_UNSPECIFIED,  not_used,  not_used,  1.5,       no_force, no_force,  1.500,  1.50,  1.70,  1.30,  2.00,  1.00,  500,   0,   0,   500,   0,  50, true  },
	{ "O_BHF_DHF_N",  "VHF_BHF",     "R_VLF_GND",   "VHS_VHF_N",   "O_VLS_VLF_N", "       ",      "       ",      "       ",    "       ",    "O_MHF_BHF_N",  "O_MLF_GND_N",  REF_RESISTOR_UNSPECIFIED,  not_used,  not_used, -2.5,       no_force, no_force, -2.500, -2.50, -2.30, -2.70, -2.00, -3.00,  500,   0,   0,   500,   0,  50, true  },
	{ "R_RHF_BHF",    "IHF_BHF",     "R_RLF_BLF",   "R_RHF_BHF",   "R_BLF_GND",   "       ",      "       ",      "       ",    "       ",    "O_MHF_BHF_N",  "O_MLF_GND_N",  REF_RESISTOR_1_KOHM,       1.0e-3,    50.0e-6,   not_used,  no_force, no_force,  0.050,  5.10,  1.00,  0.00,  6.00,  4.50,  500,   0,   0,   500,   0,  50, true  },
	{ "R_RHF_BHF",    "IHF_BHF",     "R_RLF_BLF",   "R_RHF_BHF",   "R_BLF_GND",   "       ",      "       ",      "       ",    "       ",    "O_MHF_BHF_N",  "O_MLF_GND_N",  REF_RESISTOR_1_KOHM,       1.0e-3,   -70.0e-6,   not_used,  no_force, no_force, -0.070, -5.10, -0.06, -0.08, -4.50, -6.00,  500,   0,   0,   500,   0,  50, true  },
	{ "R_RHF_BHF",    "IHF_BHF",     "R_RLF_BLF",   "R_RHF_BHF",   "R_BLF_GND",   "       ",      "       ",      "       ",    "       ",    "O_MHF_BHF_N",  "O_MLF_GND_N",  REF_RESISTOR_80_KOHM,      10.0e-6,    3.0e-6,   not_used,  no_force, no_force,  0.240,  5.50,  0.48,  0.04,  6.00,  5.00,  500,   0,   0,   500,   0,  50, true  },
	{ "R_RHF_BHF",    "IHF_BHF",     "R_RLF_BLF",   "R_RHF_BHF",   "R_BLF_GND",   "       ",      "       ",      "       ",    "       ",    "O_MHF_BHF_N",  "O_MLF_GND_N",  REF_RESISTOR_80_KOHM,      10.0e-6,   -8.0e-6,   not_used,  no_force, no_force, -0.640, -5.50, -0.40, -0.88, -5.00, -6.00, 500,    0,   0,   500,   0,  50, true  },
	{ "R_RHF_BHF",    "IHF_BHF",     "R_RLF_BLF",   "R_RHF_BHF",   "R_BLF_GND",   "       ",      "       ",      "       ",    "       ",    "O_MHF_BHF_N",  "O_MLF_GND_N",  REF_RESISTOR_10_KOHM,      100.0e-6,   60.0e-6,  not_used,  no_force, no_force,  0.600,  5.50,  0.80,  0.40,  6.00,  5.00,  500,   0,   0,   500,   0,  50, true  },
	{ "R_RHF_BHF",    "IHF_BHF",     "R_RLF_BLF",   "R_RHF_BHF",   "R_BLF_GND",   "       ",      "       ",      "       ",    "       ",    "O_MHF_BHF_N",  "O_MLF_GND_N",  REF_RESISTOR_10_KOHM,      100.0e-6,  -50.0e-6,  not_used,  no_force, no_force, -0.500, -5.50, -0.30, -0.70, -5.00, -6.00, 500,    0,   0,   500,   0,  50, true  },
	{ "R_RHF_BHF",    "IHF_BHF",     "R_RLF_BLF",   "R_RHF_BHF",   "R_BLF_GND",   "       ",      "       ",      "       ",    "       ",    "O_MHF_BHF_N",  "O_MLF_GND_N",  REF_RESISTOR_1_KOHM,       1.0e-3,    500.0e-6,  not_used,  no_force, no_force,  0.500,  5.50,  1.00,  0.00,  6.00,  5.00,  500,   0,   0,   500,   0,  50, true  },
	{ "R_RHF_BHF",    "IHF_BHF",     "R_RLF_BLF",   "R_RHF_BHF",   "R_BLF_GND",   "       ",      "       ",      "       ",    "       ",    "O_MHF_BHF_N",  "O_MLF_GND_N",  REF_RESISTOR_1_KOHM,       1.0e-3,   -600.0e-6,  not_used,  no_force, no_force, -0.600, -5.50, -0.60, -0.80, -5.00, -6.00, 500,    0,   0,   500,   0,  50, true  },
	{ "R_RHF_BHF",    "IHF_BHF",     "R_RLF_BLF",   "R_RHF_BHF",   "R_BLF_GND",   "       ",      "       ",      "       ",    "       ",    "O_MHF_BHF_N",  "O_MLF_GND_N",  REF_RESISTOR_100_OHM,      10.0e-3,   5.0e-3,    not_used,  no_force, no_force,  0.500,  5.50,  0.70,  0.30,  6.00,  5.00,  500,   0,   0,   500,   0,  50, true  },
	{ "R_RHF_BHF",    "IHF_BHF",     "R_RLF_BLF",   "R_RHF_BHF",   "R_BLF_GND",   "       ",      "       ",      "       ",    "       ",    "O_MHF_BHF_N",  "O_MLF_GND_N",  REF_RESISTOR_100_OHM,      10.0e-3,  -6.0e-3,    not_used,  no_force, no_force, -0.600, -5.50, -0.40, -0.80, -5.00, -6.00, 500,    0,   0,   500,   0,  50, true  },
	{ "R_RHF_BHF",    "IHF_BHF",     "R_RLF_BLF",   "R_RHF_BHF",   "R_BLF_GND",   "       ",      "       ",      "       ",    "       ",    "O_MHF_BHF_N",  "O_MLF_GND_N",  REF_RESISTOR_10_OHM,       100.0e-3,  90.0e-3,   not_used,  no_force, no_force,  0.900,  5.50,  1.20,  0.60,  6.00,  5.00,  500,   0,   0,   500,   0,  50, true  },
	{ "R_RHF_BHF",    "IHF_BHF",     "R_RLF_BLF",   "R_RHF_BHF",   "R_BLF_GND",   "       ",      "       ",      "       ",    "       ",    "O_MHF_BHF_N",  "O_MLF_GND_N",  REF_RESISTOR_10_OHM,       100.0e-3, -80.0e-3,   not_used,  no_force, no_force, -0.800, -5.50, -0.50, -1.10, -5.00, -6.00, 500,    0,   0,   500,   0,  50, true  },
	{ "O_BHF_DHF_N",  "VHF_BHF",     "R_VLF_GND",   "VHS_VHF_N",   "O_VLS_VLF_N", "       ",      "       ",      "       ",    "       ",    "O_MHF_BHF_N",  "O_MLF_GND_N",  REF_RESISTOR_UNSPECIFIED,  not_used,  not_used,  1.5,       no_force, no_force,  1.500,  1.50,  1.70,  1.30,  2.00,  1.00,  500,   0,   0,   500,   0,  50, true  },
#   endif   // DEBUG_TEST_ENABLE
#   if (REGULAR_TEST_ENABLE)
	// tstRelay       Connect Relays---------------------------------------------------------------------------------------------------->     Measure relays------------->    IRng Sel      			 IR         IF         VF         2ndF      3rdF       C_exp  O_exp  CHL    CLL    OHL    OLL    D0     D1   D2    D3    D4  D5  Ground         
	{ "O_MHF_BHF_N",  "IHF_BHF",     "O_MHF_BHF_N", "O_MHF_GND_N", "       ",     "       ",      "       ",      "       ",    "       ",    "O_MLF_BLF_N",  "R_BHF_BLF",    REF_RESISTOR_UNSPECIFIED,  1.0e-3,    1.0e-3,    not_used,  no_force, no_force, -0.03, -5.50, -0.01, -0.10, -4.50, -6.50,  500,   0,   0,   500,   0,  50, true  },
	{ "O_MHF_GND_N",  "IHF_BHF",     "O_MHF_BHF_N", "O_MHF_GND_N", "       ",     "       ",      "       ",      "       ",    "       ",    "O_MLF_GND_N",  "       ",      REF_RESISTOR_UNSPECIFIED,  1.0e-3,    1.0e-3,    not_used,  no_force, no_force,  0.03,  5.50,  0.10,  0.01,  6.50,  4.50,  500,   0,   0,   500,   0,  50, true  },
	{ "O_MLF_BLF_N",  "IHF_BHF",     "R_BHF_BLF",   "O_MLF_BLF_N", "O_MLF_GND_N", "       ",      "       ",      "       ",    "       ",    "O_MHF_BHF_N",  "       ",      REF_RESISTOR_UNSPECIFIED,  1.0e-3,    1.0e-3,    not_used,  no_force, no_force,  0.03,  5.50,  0.10,  0.01,  6.50,  4.50,  500,   0,   0,   500,   0,  50, true  },
	{ "O_MLF_GND_N",  "IHF_BHF",     "R_BHF_BLF",   "O_MLF_BLF_N", "O_MLF_GND_N", "       ",      "       ",      "       ",    "       ",    "O_MHF_GND_N",  "       ",      REF_RESISTOR_UNSPECIFIED,  1.0e-3,    1.0e-3,    not_used,  no_force, no_force, -0.03, -5.50, -0.01, -0.10, -4.50, -6.50,  500,   0,   0,   500,   0,  50, true  },
    { "VHF_BHF",      "VHF_BHF",     "R_BHF_20K",   "R_BLF_GND",   "VHS_VHF_N",   "O_VLS_VLF_N",  "R_VLF_GND",    "       ",    "       ",    "O_MHF_BHF_N",  "O_MLF_GND_N",  REF_RESISTOR_UNSPECIFIED,  not_used,  not_used,  2.0,       0.00,     2.00,      2.00,  0.00,  2.10,  1.90,  0.02, -0.02,  500,  50,  50,   500,  50,   5, false },
    { "VHS_BHS_N",    "VHS_VHF_N",   "VHS_BHS_N",   "R_BHS_BHF",   "R_BHF_20K",   "R_BLF_GND",    "O_VLS_VLF_N",  "R_VLF_GND",  "       ",    "O_MHF_BHF_N",  "O_MLF_GND_N",  REF_RESISTOR_UNSPECIFIED,  not_used,  not_used,  2.0,       no_force, 2.00,      2.00,  0.00,  2.10,  1.90,  0.02, -0.02,  500,  50,   0,   500,  50,   5, false },
	{ "O_VLS_BLS_N",  "IHF_BHF",     "O_BHF_BLF_N", "R_BLS_BLF",   "O_VLS_BLS_N", "O_VLS_VLF_N",  "R_VLF_GND",    "       ",    "       ",    "O_MHF_BHF_N",  "O_MLF_GND_N",  REF_RESISTOR_UNSPECIFIED,  1.0e-3,    1.0e-3,    not_used,  no_force, no_force,  0.09,  5.50,  0.30,  0.03,  6.50,  4.50,  500,  50,   0,   500,   0,  50, true  },
	{ "O_VLS_VLF_N",  "IHF_BHF",     "O_BHF_BLF_N", "R_BLS_BLF",   "O_VLS_BLS_N", "O_VLS_VLF_N",  "R_VLF_GND",    "       ",    "       ",    "O_MHF_BHF_N",  "O_MLF_GND_N",  REF_RESISTOR_UNSPECIFIED,  1.0e-3,    1.0e-3,    not_used,  no_force, no_force,  0.09,  5.50,  0.30,  0.03,  6.50,  4.50,  500,  50,   0,   500,   0,  50, true  },
	{ "R_VLF_BLF",    "IHF_BHF",     "O_BHF_BLF_N", "R_VLF_BLF",   "R_VLF_GND",   "       ",      "       ",      "       ",    "       ",    "O_MHF_BHF_N",  "O_MLF_GND_N",  REF_RESISTOR_UNSPECIFIED,  1.0e-3,    1.0e-3,    not_used,  1.0e-6,   1.0e-3,    0.03,  5.50,  0.10,  0.01,  6.50,  4.50,  500,  50,  50,   500,  50,  50, true  },
	{ "R_VLF_GND",    "IHF_BHF",     "O_BHF_BLF_N", "R_VLF_BLF",   "R_VLF_GND",   "       ",      "       ",      "       ",    "       ",    "O_MHF_BHF_N",  "O_MLF_GND_N",  REF_RESISTOR_UNSPECIFIED,  1.0e-3,    1.0e-3,    not_used,  1.0e-6,   1.0e-3,    0.03,  5.50,  0.10,  0.01,  6.50,  4.50,  500,  50,  50,   500,  50,  50, true  },
	{ "R_BHG_GND",    "O_IHG_BHG_N", "R_BHG_GND",   "IHF_BHF",     "R_BHF_20K",   "R_BLF_GND",    "       ",      "       ",    "       ",    "O_MHF_BHG_N",  "O_MLF_GND_N",  REF_RESISTOR_UNSPECIFIED,  100.0e-6,  50.0e-6,   not_used,  1.0e-6,   50.0e-6,   0.00,  1.00,  0.02, -0.02,  1.10,  0.90,  500,  50,  50,   500,  50,  50, true  },
    { "O_IHG_BHG_N",  "O_IHG_BHG_N", "O_RHG_BHG_N", "O_MHF_BHG_N", "IHF_BHF",     "R_BHF_20K",    "R_BLF_GND",    "R_RLF_BLF",  "       ",    "O_MLF_GND_N",  "       ",      REF_RESISTOR_1_KOHM,  	 100.0e-6,  100.0e-6,  not_used,  no_force, no_force,  1.00,  0.00,  1.10,  0.90,  0.02, -0.02,  500,  50,   0,   500,   0,  50, true  },
    { "O_RHG_BHG_N",  "O_IHG_BHG_N", "O_RHG_BHG_N", "O_MHF_BHG_N", "IHF_BHF",     "R_BHF_20K",    "R_BLF_GND",    "R_RLF_BLF",  "       ",    "O_MLF_GND_N",  "       ",      REF_RESISTOR_1_KOHM,  	 100.0e-6,  100.0e-6,  not_used,  no_force, no_force,  1.00,  2.00,  1.10,  0.90,  2.20,  1.80,  500,  50,   0,   500,   0,  50, true  },
    { "O_MHF_BHG_N",  "IHF_BHF",     "R_BHF_20K",   "R_BLF_GND",   "O_IHG_BHG_N", "O_MHF_BHG_N",  "S_RES_VMTR_N", "       ",    "       ",    "R_RLF_BLF",    "       ",      REF_RESISTOR_80_KOHM, 	 100.0e-6,  062.8e-6,  not_used,  no_force, no_force,  1.00,  000,   1.10,  0.90,  0.02, -0.02,  500,  50,   0,   500,   0,  50, true  },
//	{ "IHF_GND",      "IHF_BHF",     "IHF_GND",     "       ",     "       ",     "       ",      "       ",      "       ",    "       ",    "O_MHF_BHF_N",  "O_MLF_GND_N",  REF_RESISTOR_UNSPECIFIED,  1.0e-3,    1.0e-3,    not_used,  no_force, no_force,  0.00,  5.50,  0.02, -0.02,  6.50,  4.50,  500,  50,   0,   500,   0,  50, true  },
    { "O_BLF_DLF_N",  "IHF_BHF",     "O_BHF_BLF_N", "O_BLF_DLF_N", "O_BLS_DLF_N", "R_BLS_GND",    "       ",      "       ",    "       ",    "O_MHF_BHF_N",  "O_MLF_GND_N",  REF_RESISTOR_UNSPECIFIED,  1.0e-3,    1.0e-3,    not_used,  no_force, no_force,  0.09,  5.50,  0.30,  0.03,  6.50,  4.50,  500,  50,   0,   500,   0,  50, true  },
	{ "R_BLF_DLF",    "IHF_BHF",     "O_BHF_BLF_N", "R_BLF_DLF",   "O_BLS_DLF_N", "R_BLS_GND",    "       ",      "       ",    "       ",    "O_MHF_BHF_N",  "O_MLF_GND_N",  REF_RESISTOR_UNSPECIFIED,  1.0e-3,    1.0e-3,    not_used,  1.0e-6,   1.0e-3,    0.06,  5.50,  0.20,  0.02,  6.50,  4.50,  500,  50,  50,   500,  50,  50, true  },
	{ "O_BLS_DLF_N",  "IHF_BHF",     "O_BHF_BLF_N", "R_BLF_DLF",   "O_BLS_DLF_N", "R_BLS_GND",    "       ",      "       ",    "       ",    "O_MHF_BHF_N",  "O_MLF_GND_N",  REF_RESISTOR_UNSPECIFIED,  1.0e-3,    1.0e-3,    not_used,  no_force, no_force,  0.06,  5.50,  0.20,  0.02,  6.50,  4.50,  500,  50,   0,   500,   0,  50, true  },
	{ "O_BHF_DHF_N",  "IHF_BHF",     "O_BHF_DHF_N", "O_BHS_DHF_N", "R_BHS_BAB2",  "R_BLS_BAB2",   "R_BLS_GND",    "       ",    "       ",    "O_MHF_BHF_N",  "O_MLF_GND_N",  REF_RESISTOR_UNSPECIFIED,  1.0e-3,    1.0e-3,    not_used,  no_force, no_force,  0.06,  5.50,  0.20,  0.02,  6.50,  4.50,  500,  50,   0,   500,   0,  50, true  },
	{ "R_BHF_DHF",    "IHF_BHF",     "R_BHF_DHF",   "O_BHS_DHF_N", "R_BHS_BAB2",  "R_BLS_BAB2",   "R_BLS_GND",    "       ",    "       ",    "O_MHF_BHF_N",  "O_MLF_GND_N",  REF_RESISTOR_UNSPECIFIED,  1.0e-3,    1.0e-3,    not_used,  1.0E-6,   1.0E-3,    0.03,  5.50,  0.10,  0.01,  6.50,  4.50,  500,  50,  50,   500, 500,  50, true  },
	{ "O_BHS_DHF_N",  "IHF_BHF",     "R_BHF_DHF",   "O_BHS_DHF_N", "R_BHS_BAB2",  "R_BLS_BAB2",   "R_BLS_GND",    "       ",    "       ",    "O_MHF_BHF_N",  "O_MLF_GND_N",  REF_RESISTOR_UNSPECIFIED,  1.0e-3,    1.0e-3,    not_used,  no_force, no_force,  0.03,  5.50,  0.10,  0.01,  6.50,  4.50,  500,  50,   0,   500,   0,  50, true  },
	{ "R_BLF_GND",    "IHF_BHF",     "O_BHF_BLF_N", "R_BLF_GND",   "       ",     "       ",      "       ",      "       ",    "       ",    "O_MHF_BHF_N",  "O_MLF_GND_N",  REF_RESISTOR_UNSPECIFIED,  1.0e-3,    1.0e-3,    not_used,  1.0E-6,   1.0E-3,    0.03,  5.50,  0.10,  0.01,  6.50,  4.50,  500,  50,  50,   500,  50,  50, true  },
	{ "O_BHF_BLF_N",  "IHF_BHF",     "O_BHF_BLF_N", "R_BLF_GND",   "       ",     "       ",      "       ",      "       ",    "       ",    "O_MHF_BHF_N",  "O_MLF_GND_N",  REF_RESISTOR_UNSPECIFIED,  1.0e-3,    1.0e-3,    not_used,  no_force, no_force,  0.03,  5.50,  0.10,  0.01,  6.50,  4.50,  500,  50,   0,   500,   0,  50, true  },
    { "R_BHF_BLF",    "IHF_BHF",     "R_BHF_BLF",   "R_BLF_GND",   "       ",     "       ",      "       ",      "       ",    "       ",    "O_MHF_BHF_N",  "O_MLF_GND_N",  REF_RESISTOR_UNSPECIFIED,  1.0e-3,    1.0e-3,    not_used,  1.0E-6,   1.0E-3,    0.00,  5.50,  0.02, -0.02,  6.50,  4.50,  500,  50,  50,   500,  50,  50, true  },
    { "R_BHF_20K",    "IHF_BHF",     "R_BHF_20K",   "R_BLF_GND",   "       ",     "       ",      "       ",      "       ",    "       ",    "O_MHF_BHF_N",  "O_MLF_GND_N",  REF_RESISTOR_UNSPECIFIED,  100.0e-6,  50.0e-6,   not_used,  1.0E-6,  100.0e-6,   1.00,  5.50,  1.10,  0.90,  6.50,  4.50,  500,  50,  50,   500,  50,  50, true  },
    { "R_BHF_200K",   "IHF_BHF",     "R_BHF_200K",  "R_BLF_GND",   "       ",     "       ",      "       ",      "       ",    "       ",    "O_MHF_BHF_N",  "O_MLF_GND_N",  REF_RESISTOR_UNSPECIFIED,  10.0e-6,   5.0e-6,    not_used,  1.0E-6,   10.0e-6,   1.00,  5.50,  1.10,  0.90,  6.50,  4.50,  500,  50,  50,   500,  50,  50, true  },
    { "R_BLS_GND",    "IHF_BHF",     "O_BHF_BLF_N", "R_BLS_BLF",   "R_BLS_GND",   "       ",      "       ",      "       ",    "       ",    "O_MHF_BHF_N",  "O_MLF_GND_N",  REF_RESISTOR_UNSPECIFIED,  1.0e-3,    1.0e-3,    not_used,  1.0E-6,   1.0e-3,    0.03,  5.50,  0.10,  0.01,  6.50,  4.50,  500,  50,  50,   500,  50,  50, true  },
	{ "R_BLS_BLF",    "IHF_BHF",     "O_BHF_BLF_N", "R_BLS_BLF",   "R_BLS_GND",   "       ",      "       ",      "       ",    "       ",    "O_MHF_BHF_N",  "O_MLF_GND_N",  REF_RESISTOR_UNSPECIFIED,  1.0e-3,    1.0e-3,    not_used,  1.0E-6,   1.0e-3,    0.03,  5.50,  0.10,  0.01,  6.50,  4.50,  500,  50,  50,   500,  50,  50, true  },
	{ "R_BLF_BAB1",   "IHF_BHF",     "R_BHF_BAB1",  "R_BLF_BAB1",  "R_BLF_GND",   "       ",      "       ",      "       ",    "       ",    "O_MHF_BHF_N",  "O_MLF_GND_N",  REF_RESISTOR_UNSPECIFIED,  1.0e-3,    1.0e-3,    not_used,  1.0E-6,   1.0e-3,    0.00,  5.50,  0.02, -0.02,  6.50,  4.50,  500,  50,  50,   500,  50,  50, true  },
	{ "R_BHF_BAB1",   "IHF_BHF",     "R_BHF_BAB1",  "R_BLF_BAB1",  "R_BLF_GND",   "       ",      "       ",      "       ",    "       ",    "O_MHF_BHF_N",  "O_MLF_GND_N",  REF_RESISTOR_UNSPECIFIED,  1.0e-3,    1.0e-3,    not_used,  1.0E-6,   1.0e-3,    0.00,  5.50,  0.02, -0.02,  6.50,  4.50,  500,  50,  50,   500,  50,  50, true  },
	{ "R_BHS_BHF",    "IHF_BHF",     "R_BHS_BHF",   "R_BHS_BAB2",  "R_BLS_BAB2",  "R_BLS_GND",    "       ",      "       ",    "       ",    "O_MHF_BHF_N",  "O_MLF_GND_N",  REF_RESISTOR_UNSPECIFIED,  1.0e-3,    1.0e-3,    not_used,  1.0E-6,   1.0e-3,    0.00,  5.50,  0.02, -0.02,  6.50,  4.50,  500,  50,  50,   500,  50,  50, true  },
	{ "R_BLS_BAB2",   "IHF_BHF",     "R_BHS_BHF",   "R_BHS_BAB2",  "R_BLS_BAB2",  "R_BLS_GND",    "       ",      "       ",    "       ",    "O_MHF_BHF_N",  "O_MLF_GND_N",  REF_RESISTOR_UNSPECIFIED,  1.0e-3,    1.0e-3,    not_used,  1.0E-6,   1.0e-3,    0.00,  5.50,  0.02, -0.02,  6.50,  4.50,  500,  50,  50,   500,  50,  50, true  },
	{ "R_BHS_BAB2",   "IHF_BHF",     "R_BHS_BHF",   "R_BHS_BAB2",  "R_BLS_BAB2",  "R_BLS_GND",    "       ",      "       ",    "       ",    "O_MHF_BHF_N",  "O_MLF_GND_N",  REF_RESISTOR_UNSPECIFIED,  1.0e-3,    1.0e-3,    not_used,  1.0E-6,   1.0e-3,    0.00,  5.50,  0.02, -0.02,  6.50,  4.50,  500,  50,  50,   500,  50,  50, true  },
    { "R_RHF_BHF",    "IHF_BHF",     "R_RHF_BHF",   "R_RLF_BLF",   "R_BLF_GND",   "       ",      "       ",      "       ",    "       ",    "O_MHF_BHF_N",  "O_MLF_GND_N",  REF_RESISTOR_100_OHM, 	 1.0e-3,    1.0e-3,    not_used,  1.0E-6,   1.0e-3,    0.12,  5.50,  0.15,  0.09,  6.50,  4.50,  500,  50,  50,   500,  50,  50, true  },
    { "R_RLF_BLF",    "IHF_BHF",     "R_RHF_BHF",   "R_RLF_BLF",   "R_BLF_GND",   "       ",      "       ",      "       ",    "       ",    "O_MHF_BHF_N",  "O_MLF_GND_N",  REF_RESISTOR_100_OHM, 	 1.0e-3,    1.0e-3,    not_used,  1.0E-6,   1.0e-3,    0.12,  5.50,  0.15,  0.09,  6.50,  4.50,  500,  50,  50,   500,  50,  50, true  },
    { "O_RHS_BHS_N",  "IHF_BHF",     "R_BHS_BHF",   "O_RHS_BHS_N", "R_RLF_BLF",   "R_BLF_GND",    "       ",      "       ",    "       ",    "O_MHF_BHF_N",  "O_MLF_GND_N",  REF_RESISTOR_100_OHM, 	 1.0e-3,    1.0e-3,    not_used,  no_force, no_force,  0.32,  5.50,  0.60,  0.20,  6.50,  4.50,  500,  50,   0,   500,   0,  50, true  },
    { "O_RLS_BLS_N",  "IHF_BHF",     "R_RHF_BHF",   "O_RLS_BLS_N", "R_BLS_GND",   "       ",      "       ",      "       ",    "       ",    "O_MHF_BHF_N",  "O_MLF_GND_N",  REF_RESISTOR_100_OHM, 	 1.0e-3,    1.0e-3,    not_used,  no_force, no_force,  0.15,  5.50,  0.25,  0.10,  6.50,  4.50,  500,  50,   0,   500,   0,  50, true  },
#   endif   // REGULAR_TEST_ENABLE
#   if (FAIL_TEST_ENABLE)
	// tstRelay       Connect Relays---------------------------------------------------------------------------------------------------->     Measure relays------------->    IRng Sel      			 IR         IF         VF         2ndF      3rdF       C_exp  O_exp  CHL    CLL    OHL    OLL    D0       D1     D2    D3      D4    D5    Ground         
    { "O_MHF_BHG_N",  "IHF_BHF",     "R_BHF_20K",   "R_BLF_GND",   "O_IHG_BHG_N", "O_MHF_BHG_N",  "S_RES_VMTR_N", "       ",    "       ",    "R_RLF_BLF",    "       ",      REF_RESISTOR_80_KOHM, 	 100.0e-6,  062.8e-6,  not_used,  no_force, no_force,  1.00,  000,   1.10,  0.90,  0.02, -0.02,  500,  50,   0,   500,   0,  50, true  },
#   endif   // FAIL_TEST_ENABLE
	{ "END_TST",      "IHF_BHF",     "R_BHS_BHF",   "100_RES",     "O_RLS_BLS",   "R_BLS_GND",    "       ",      "       ",    "       ",    "O_MHF_BHF_N",  "O_MLF_GND_N",  REF_RESISTOR_UNSPECIFIED,  1.0e-3,    1.0e-3,    not_used,  no_force, no_force,  0.10,  5.50,  0.12,  0.08,  6.50,  4.50,  500,  50,   0,   500,   0,  50, true  },
};

RelayTestClass RelayToSduTest[] =
{
	{ "R_BHF_BAB3",   "IHF_BHF",     "R_BHF_BAB3",  "R_BLF_BAB1",  "R_BLF_GND",   "       ",     "R_BAB3_SAB3", "O_SAB1_SAB3", "R_BAB1_SAB1", "O_MHF_BHF_N",  "O_MLF_GND_N",  REF_RESISTOR_UNSPECIFIED,  1.0e-3,    1.0e-3,    not_used,  1.0E-6,   1.0e-3,    0.03,  5.50,  0.10,  0.01,  6.50,  4.50,  500,  50,  50,   500,  50,  50, true  },
	{ "R_BHS_BAB4",   "IHF_BHF",     "R_BHS_BHF",   "R_BHS_BAB4",  "R_BLS_BAB2",  "R_BLS_GND",   "R_BAB4_SAB4", "O_SAB2_SAB4", "R_BAB2_SAB2", "O_MHF_BHF_N",  "O_MLF_GND_N",  REF_RESISTOR_UNSPECIFIED,  1.0e-3,    1.0e-3,    not_used,  1.0E-6,   1.0e-3,    0.03,  5.50,  0.10,  0.01,  6.50,  4.50,  500,  50,  50,   500,  50,  50, true  },
	{ "END_TST",      "IHF_BHF",     "R_BHS_BHF",   "100_RES",     "O_RLS_BLS",   "R_BLS_GND",    "       ",      "       ",    "       ",    "O_MHF_BHF_N",  "O_MLF_GND_N",  REF_RESISTOR_UNSPECIFIED,  1.0e-3,    1.0e-3,    not_used,  no_force, no_force,  0.10,  5.50,  0.12,  0.08,  6.50,  4.50,  500,  50,   0,   500,   0,  50, true  },
};
/*
This test is a port of /vobs/diags/instruments/thctl/check/ThctlCalBusRelayTest.cpp test
and ppmu and meter functions are replaced by 3rd party wrapper functions to check it's correctness
	Those ppmu wrapper class members are tested
		init
		set_measure_mode_voltage
		measure
*/
TEST(ThCalBusRelayTask)
{
	bool status;
	double			reading;
	char			comment[256];
	
	unsigned int	chan			= CAL_CHAN;
    unsigned int    reg_data;
	
	const int		AUTO_INCREMENT	= 100;
	
    int             test_id;
	
	int thctl_slos[] = {FIRST_THCTL_SLOT, SECOND_THCTL_SLOT};


	try{

		// To output the Dlog messages this commands is needed
		UTL_UDSGlobalOptions globalOptions;
		g_pGlobalOptions = &globalOptions;
                LTXC::Core::Resource thcRsrc("_PHX_THCTL");
		
		globalOptions.SetDlogLevel(DLOG_ON);
		DCV::DcvDlogControl::SetCallback_GetDlogLevel(MyDlogLevel);
		
		DLogTestTitle("Cal Bus Relay Test", 20000, 30000);
		
		StringS ThType = UTL_SYSTEMDIAG::GetTestHeadType();
		if (ThType != "DMDx" && ThType != "DxV")
		{
			cout<< "This test should be run on a DMDx or DxV tester!"<<endl;
			CHECK(false);
			return;
		}

		DcvPmu	g_pmu;

		for (int i = 0; i < sizeof(thctl_slos)/sizeof(int)/*2*/; ++i)
		{
			int slot = thctl_slos[i];
                        if (!thcRsrc.constructMask(false)[slot]) continue;

			unsigned int	start_slot;
			unsigned int	end_slot;
			unsigned int    sdu;
			

			sdu = 0x0FFFF;
			
			if (slot == FIRST_THCTL_SLOT)
			{
				start_slot 	= CAGE_1_FIRST_SLOT;
				end_slot	= CAGE_1_LAST_SLOT;
			}
			else if (slot == SECOND_THCTL_SLOT)
			{
				start_slot 	= CAGE_2_FIRST_SLOT;
				end_slot	= CAGE_2_LAST_SLOT;
			}
			else
			{
				continue;
			}
			

			//****************************************************************************
			//* Check instrument availability of each slot.
			//****************************************************************************
			for (unsigned int test_slot = start_slot; test_slot <= end_slot; test_slot++)
			{
				if (UTL_SYSTEMDIAG::GetInstrumentNameForSlot(test_slot) == "PHX_SDU")
				{
					sdu = test_slot;
					break;
				}
			}
			
			test_id = 0;
			
			UTL_SYSTEMDIAG::UseNominalCalValues(slot);
			UTL_SYSTEMDIAG::InitDCSubSystem(slot);
			
			for (int index = 0; RelayTestMatrix[index].TestedRelay != "END_TST"; index++)
			{
				int		i;
				
				// Reset DC Cal bus - Require a driver call to perform this reset
				// All relays should be under open state after reset.
				
				//*********************************************************************************
				// Connect all the switches, that include testing switches and measuring switches
				//*********************************************************************************
				// Connect testing path
				for (i = 0; i < 8; i++)
				{
					if (RelayTestMatrix[index].PathConnection[i] == "       ") break;
					UTL_SYSTEMDIAG::SetRelay(slot, RelayTestMatrix[index].PathConnection[i], true);
					TIME.Wait(1000*(1e-6));//WaituSec(1000);
				}
				// Connect measure path
				for (i = 0; i < 2; i++)
				{
					if (RelayTestMatrix[index].MeasureConnection[i] == "       ") break;
					UTL_SYSTEMDIAG::SetRelay(slot, RelayTestMatrix[index].MeasureConnection[i], true);
					TIME.Wait(1000*(1e-6));//WaituSec(1000);
				}
				
				//*********************************************************************************
				//* Connect load resistor
				//*********************************************************************************
				if (RelayTestMatrix[index].select != REF_RESISTOR_UNSPECIFIED)
				{
					UTL_SYSTEMDIAG::SetReferenceResistorMux(slot, RelayTestMatrix[index].select);
				}
				
				//*********************************************************************************
				//* Waiting for relays to be settled down
				//*********************************************************************************
				TIME.Wait(RelayTestMatrix[index].WaitPeriod[0]*(1e-6));//WaituSec(RelayTestMatrix[index].WaitPeriod[0]);
				
				//*********************************************************************************
				//* Force voltage/current
				//*********************************************************************************
				if (RelayTestMatrix[index].IRange != not_used)
				{
					UTL_SYSTEMDIAG::SetCurrentForceConfig(slot, RelayTestMatrix[index].IForce,
														  RelayTestMatrix[index].IRange);
					TIME.Wait(1000*(1e-6));//WaituSec(1000);
					UTL_SYSTEMDIAG::ForceCurrentDAC(slot, RelayTestMatrix[index].IForce,
													RelayTestMatrix[index].IRange);
					TIME.Wait(1000*(1e-6));//WaituSec(1000);
				}
				else
				{
					UTL_SYSTEMDIAG::SetVoltageForceConfig(slot, RelayTestMatrix[index].VForce, vrange);
					UTL_SYSTEMDIAG::ForceVoltageDAC(slot, RelayTestMatrix[index].VForce, vrange);
				}
				
				//*********************************************************************************
				//* Waiting for force voltage/current
				//*********************************************************************************
				if (RelayTestMatrix[index].WaitPeriod[1] != 0.0)
				{
					TIME.Wait(RelayTestMatrix[index].WaitPeriod[1]*(1e-6));//WaituSec(RelayTestMatrix[index].WaitPeriod[1]);
				}
				
	#           if (ADC_DAC_BUSY_CHECK)
				//*********************************************************************************
				//* Check busy bit to confirm the force is set right
				//*********************************************************************************
				reg_data = UTL_SYSTEMDIAG::ReadRegister(TH_CSR,  slot, 2, 0);
				if (reg_data & TH_CSR_BSY2)
				{
					DLogFailMessage(slot, chan, test_id + 10, "Cal Bus Relay Test", 
											"DAC busy bit stays on when force is set.");
					CHECK(false);
				}
	#           endif
				
				//*********************************************************************************
				//* Measure voltage from meter when relay is closed
				//*********************************************************************************
				g_pmu.set_measure_mode_voltage(slot, chan, vrange);
				TIME.Wait(1000*(1e-6));//WaituSec(1000);
				g_pmu.measure(slot, chan, reading);
				
	#           if (ADC_DAC_BUSY_CHECK)
				//*********************************************************************************
				//* Check busy bit to confirm the measurement is valid
				//*********************************************************************************
				reg_data = UTL_SYSTEMDIAG::ReadRegister(TH_CSR,  slot, 2, 0);
				if (reg_data & TH_CSR_BSY1)
				{
					DLogFailMessage(slot, chan, test_id + 10, "Cal Bus Relay Test", 
											"ADC busy bit stays on when mreasurement is read.");
					CHECK(false);
				}
	#           endif
				
				sprintf(comment, "Testing %s relay under close state.",
						(const char *)(RelayTestMatrix[index].TestedRelay));
				status = DLog(test_id, slot, chan, reading,
							 RelayTestMatrix[index].ExpectClose,
							 RelayTestMatrix[index].LimitLoClose,
							 RelayTestMatrix[index].LimitHiClose,
							 DLOG_SCALE_NONE, DLOG_UNIT_VOLT, comment, 6);
				CHECK_EQUAL(status, true);
				test_id += AUTO_INCREMENT;
				
				//*********************************************************************************
				//* Change the force value
				//*********************************************************************************
				if (RelayTestMatrix[index].SecondForce != no_force)
				{
					if (RelayTestMatrix[index].IRange != not_used)
					{
						UTL_SYSTEMDIAG::SetCurrentForceConfig(slot, RelayTestMatrix[index].SecondForce,
															  RelayTestMatrix[index].IRange);
						TIME.Wait(1000*(1e-6));//WaituSec(1000);
						UTL_SYSTEMDIAG::ForceCurrentDAC(slot, RelayTestMatrix[index].SecondForce,
														RelayTestMatrix[index].IRange);
						TIME.Wait(1000*(1e-6));//WaituSec(1000);
					}
					else
					{
						UTL_SYSTEMDIAG::SetVoltageForceConfig(slot, RelayTestMatrix[index].SecondForce, vrange);
						UTL_SYSTEMDIAG::ForceVoltageDAC(slot, RelayTestMatrix[index].SecondForce, vrange);
					}
					
					// This waiting period is applied only when there is second force value
					TIME.Wait(RelayTestMatrix[index].WaitPeriod[2]*(1e-6));//WaituSec(RelayTestMatrix[index].WaitPeriod[2]);
					
	#               if (ADC_DAC_BUSY_CHECK)
					//*********************************************************************************
					//* Check busy bit to confirm the force is set right
					//*********************************************************************************
					reg_data = UTL_SYSTEMDIAG::ReadRegister(TH_CSR,  slot, 2, 0);
					if (reg_data & TH_CSR_BSY2)
					{
						DLogFailMessage(slot, chan, test_id + 10, "Cal Bus Relay Test", 
												"DAC busy bit stays on when force is set.");
						CHECK(false);
					}
	#               endif
				}
				
				//*********************************************************************************
				//* Open tested relay and wait for ready
				//*********************************************************************************
				UTL_SYSTEMDIAG::SetRelay(slot, RelayTestMatrix[index].TestedRelay, false);
				TIME.Wait(RelayTestMatrix[index].WaitPeriod[3]*(1e-6));//WaituSec(RelayTestMatrix[index].WaitPeriod[3]);
				
				//*********************************************************************************
				//* Set the force value when relay is opened
				//*********************************************************************************
				if (RelayTestMatrix[index].ThirdForce != no_force)
				{
					if (RelayTestMatrix[index].IRange != not_used)
					{
						UTL_SYSTEMDIAG::SetCurrentForceConfig(slot, RelayTestMatrix[index].ThirdForce,
															  RelayTestMatrix[index].IRange);
						TIME.Wait(1000*(1e-6));//WaituSec(1000);
						UTL_SYSTEMDIAG::ForceCurrentDAC(slot, RelayTestMatrix[index].ThirdForce,
														RelayTestMatrix[index].IRange);
						TIME.Wait(1000*(1e-6));//WaituSec(1000);
					}
					else
					{
						UTL_SYSTEMDIAG::SetVoltageForceConfig(slot, RelayTestMatrix[index].ThirdForce, vrange);
						UTL_SYSTEMDIAG::ForceVoltageDAC(slot, RelayTestMatrix[index].ThirdForce, vrange);
					}
					
					// This waiting period is applied only when there is third force value
					TIME.Wait(RelayTestMatrix[index].WaitPeriod[4]*(1e-6));//WaituSec(RelayTestMatrix[index].WaitPeriod[4]);
					
	#               if (ADC_DAC_BUSY_CHECK)
					//*********************************************************************************
					//* Check busy bit to confirm the force is set right
					//*********************************************************************************
					reg_data = UTL_SYSTEMDIAG::ReadRegister(TH_CSR,  slot, 2, 0);
					if (reg_data & TH_CSR_BSY2)
					{
						DLogFailMessage(slot, chan, test_id + 10, "Cal Bus Relay Test", 
												"DAC busy bit stays on when force is set.");
						CHECK(false);
					}
	#               endif
				}
				
				//*********************************************************************************
				//* Measure voltage from meter when relay is opened
				//*********************************************************************************
				g_pmu.set_measure_mode_voltage(slot, chan, vrange);
				TIME.Wait(1000*(1e-6));//WaituSec(1000);
				g_pmu.measure(slot, chan, reading);
				
	#           if (ADC_DAC_BUSY_CHECK)
				//*********************************************************************************
				//* Check busy bit to confirm the measurement is valid
				//*********************************************************************************
				reg_data = UTL_SYSTEMDIAG::ReadRegister(TH_CSR,  slot, 2, 0);
				if (reg_data & TH_CSR_BSY1)
				{
					DLogFailMessage(slot, chan, test_id + 10, "Cal Bus Relay Test", 
											"ADC busy bit stays on when mreasurement is read.");
					CHECK(false);
				}
	#           endif
				
				sprintf(comment, "Testing %s relay under open state.",
						(const char *)(RelayTestMatrix[index].TestedRelay));
				status = DLog(test_id, slot, chan, reading,
							 RelayTestMatrix[index].ExpectOpen,
							 RelayTestMatrix[index].LimitLoOpen,
							 RelayTestMatrix[index].LimitHiOpen,
							 DLOG_SCALE_NONE, DLOG_UNIT_VOLT, comment, 6);
				CHECK_EQUAL(status, true);
				test_id += AUTO_INCREMENT;
				
				//*********************************************************************************
				//* Ground the circuit to discharge  -- Close IHF_GND
				//*********************************************************************************
				if (RelayTestMatrix[index].ground)
				{
					UTL_SYSTEMDIAG::SetRelay(slot, "IHF_BHF", false);
				}
				
				TIME.Wait(RelayTestMatrix[index].WaitPeriod[5]*(1e-6));//WaituSec(RelayTestMatrix[index].WaitPeriod[5]);
				
				//*********************************************************************************
				//* Restore all the relays
				//*********************************************************************************
				for (i = 0; i < 8; i++)
				{
					if (RelayTestMatrix[index].PathConnection[i] == "       ") break;
					UTL_SYSTEMDIAG::SetRelay(slot, RelayTestMatrix[index].PathConnection[i], false);
				}
				for (i = 0; i < 2; i++)
				{
					if (RelayTestMatrix[index].MeasureConnection[i] == "       ") break;
					UTL_SYSTEMDIAG::SetRelay(slot, RelayTestMatrix[index].MeasureConnection[i], false);
				}
				UTL_SYSTEMDIAG::SetRelay(slot, "IHF_BHF", false);
				
				TIME.Wait(RelayTestMatrix[index].WaitPeriod[0]*(1e-6));//WaituSec(RelayTestMatrix[index].WaitPeriod[0]);
			} // end of for (int index = 0; RelayTestMatrix[index]
			
			// There is no SDU exist on the current bucket
			if (sdu == 0x0FFFF) continue;
			
	#if (1) // CWLEE: Require driver to support relays on SDU 
			for (int index = 0; RelayToSduTest[index].TestedRelay != "END_TST"; index++)
			{
				int		i;
				
				// Reset DC Cal bus - Require a driver call to perform this reset
				// All relays should be under open state after reset.
				
				//*********************************************************************************
				// Connect all the switches, that include testing switches and measuring switches
				//*********************************************************************************
				for (i = 0; i < 5; i++)
				{
					if (RelayToSduTest[index].PathConnection[i] == "       ") break;
					UTL_SYSTEMDIAG::SetRelay(slot, RelayToSduTest[index].PathConnection[i], true);
				}
				for (i = 5; i < 8; i++)
				{
					if (RelayToSduTest[index].PathConnection[i] == "       ") break;
					UTL_SYSTEMDIAG::SetRelay(sdu, RelayToSduTest[index].PathConnection[i], true);
				}
				// Connect measure path
				for (i = 0; i < 2; i++)
				{
					if (RelayToSduTest[index].MeasureConnection[i] == "       ") break;
					UTL_SYSTEMDIAG::SetRelay(slot, RelayToSduTest[index].MeasureConnection[i], true);
				}
				
				UTL_SYSTEMDIAG::ForceCurrentDAC(slot, RelayToSduTest[index].IForce,
												RelayToSduTest[index].IRange);
				
				//*********************************************************************************
				//* Waiting for force voltage/current
				//*********************************************************************************
				if (RelayToSduTest[index].WaitPeriod[1] != 0.0)
				{
					TIME.Wait(RelayToSduTest[index].WaitPeriod[1]*(1e-6));//WaituSec(RelayToSduTest[index].WaitPeriod[1]);
				}
				
	#           if (ADC_DAC_BUSY_CHECK)
				//*********************************************************************************
				//* Check busy bit to confirm the force is set right
				//*********************************************************************************
				reg_data = UTL_SYSTEMDIAG::ReadRegister(TH_CSR,  slot, 2, 0);
				if (reg_data & TH_CSR_BSY2)
				{
					DLogFailMessage(slot, chan, test_id + 10, "Cal Bus Relay Test", 
											"DAC busy bit stays on when force is set.");
					CHECK(false);
				}
	#           endif
				
				//*********************************************************************************
				//* Measure voltage from meter when relay is closed
				//*********************************************************************************
				g_pmu.set_measure_mode_voltage(slot, chan, vrange);
				g_pmu.measure(slot, chan, reading);
				
	#           if (ADC_DAC_BUSY_CHECK)
				//*********************************************************************************
				//* Check busy bit to confirm the measurement is valid
				//*********************************************************************************
				reg_data = UTL_SYSTEMDIAG::ReadRegister(TH_CSR,  slot, 2, 0); 
				if (reg_data & TH_CSR_BSY1)
				{
					DLogFailMessage(slot, chan, test_id + 10, "Cal Bus Relay Test", 
											"ADC busy bit stays on when mreasurement is read.");
					CHECK(false);
				}
	#           endif
				
				sprintf(comment, "Testing %s relay under close state.",
						(const char *)(RelayToSduTest[index].TestedRelay));
				status = DLog(test_id, slot, chan, reading,
							 RelayToSduTest[index].ExpectClose,
							 RelayToSduTest[index].LimitLoClose,
							 RelayToSduTest[index].LimitHiClose,
							 DLOG_SCALE_NONE, DLOG_UNIT_VOLT, comment, 6);
				CHECK_EQUAL(status, true);
				test_id += AUTO_INCREMENT;
				
				//*********************************************************************************
				//* Change the force value
				//*********************************************************************************
				if (RelayToSduTest[index].SecondForce != no_force)
				{
					UTL_SYSTEMDIAG::ForceCurrentDAC(slot, RelayToSduTest[index].SecondForce,
													RelayToSduTest[index].IRange);
					
					// This waiting period is applied only when there is second force value
					TIME.Wait(RelayToSduTest[index].WaitPeriod[2]*(1e-6));//WaituSec(RelayToSduTest[index].WaitPeriod[2]);
					
	#               if (ADC_DAC_BUSY_CHECK)
					//*********************************************************************************
					//* Check busy bit to confirm the force is set right
					//*********************************************************************************
					reg_data = UTL_SYSTEMDIAG::ReadRegister(TH_CSR,  slot, 2, 0);
					if (reg_data & TH_CSR_BSY2)
					{
						DLogFailMessage(slot, chan, test_id + 10, "Cal Bus Relay Test", 
												"DAC busy bit stays on when force is set.");
						CHECK(false);
					}
	#               endif
				}
				
				//*********************************************************************************
				//* Open tested relay and wait for ready
				//*********************************************************************************
				UTL_SYSTEMDIAG::SetRelay(slot, RelayToSduTest[index].TestedRelay, false);
				TIME.Wait(RelayToSduTest[index].WaitPeriod[3]*(1e-6));//WaituSec(RelayToSduTest[index].WaitPeriod[3]);
				
				//*********************************************************************************
				//* Set the force value when relay is opened
				//*********************************************************************************
				if (RelayToSduTest[index].ThirdForce != no_force)
				{
					UTL_SYSTEMDIAG::ForceCurrentDAC(slot, RelayToSduTest[index].ThirdForce,
													RelayToSduTest[index].IRange);
					
					// This waiting period is applied only when there is third force value
					TIME.Wait(RelayToSduTest[index].WaitPeriod[4]*(1e-6));//WaituSec(RelayToSduTest[index].WaitPeriod[4]);
					
	#               if (ADC_DAC_BUSY_CHECK)
					//*********************************************************************************
					//* Check busy bit to confirm the force is set right
					//*********************************************************************************
					reg_data = UTL_SYSTEMDIAG::ReadRegister(TH_CSR,  slot, 2, 0);
					if (reg_data & TH_CSR_BSY2)
					{
						status = DLogFailMessage(slot, chan, test_id + 10, "Cal Bus Relay Test", 
												"DAC busy bit stays on when force is set.");
						CHECK_EQUAL(status, true);
					}
	#               endif
				}
				
				//*********************************************************************************
				//* Measure voltage from meter when relay is opened
				//*********************************************************************************
				g_pmu.set_measure_mode_voltage(slot, chan, vrange);
				g_pmu.measure(slot, chan, reading);
				
	#           if (ADC_DAC_BUSY_CHECK)
				//*********************************************************************************
				//* Check busy bit to confirm the measurement is valid
				//*********************************************************************************
				reg_data = UTL_SYSTEMDIAG::ReadRegister(TH_CSR,  slot, 2, 0);
				if (reg_data & TH_CSR_BSY1)
				{
					DLogFailMessage(slot, chan, test_id + 10, "Cal Bus Relay Test", 
											"ADC busy bit stays on when mreasurement is read.");
					CHECK(false);
				}
	#           endif
				
				sprintf(comment, "Testing %s relay under open state.",
						(const char *)(RelayToSduTest[index].TestedRelay));
				status = DLog(test_id, slot, chan, reading,
							 RelayToSduTest[index].ExpectOpen,
							 RelayToSduTest[index].LimitLoOpen,
							 RelayToSduTest[index].LimitHiOpen,
							 DLOG_SCALE_NONE, DLOG_UNIT_VOLT, comment, 6);
				CHECK_EQUAL(status, true);
				test_id += AUTO_INCREMENT;
				
				//*********************************************************************************
				//* Ground the circuit to discharge  -- Close IHF_GND
				//*********************************************************************************
				if (RelayToSduTest[index].ground)
				{
					UTL_SYSTEMDIAG::SetRelay(slot, "IHF_BHF", false);
				}
				
				TIME.Wait(RelayToSduTest[index].WaitPeriod[5]*(1e-6));//WaituSec(RelayToSduTest[index].WaitPeriod[5]);
				
				//*********************************************************************************
				//* Restore all the relays
				//*********************************************************************************
				for (i = 0; i < 5; i++)
				{
					if (RelayToSduTest[index].PathConnection[i] == "       ") break;
					UTL_SYSTEMDIAG::SetRelay(slot, RelayToSduTest[index].PathConnection[i], false);
				}
				for (i = 5; i < 8; i++)
				{
					if (RelayToSduTest[index].PathConnection[i] == "       ") break;
					UTL_SYSTEMDIAG::SetRelay(sdu, RelayToSduTest[index].PathConnection[i], false);
				}
				// Connect measure path
				for (i = 0; i < 2; i++)
				{
					if (RelayToSduTest[index].MeasureConnection[i] == "       ") break;
					UTL_SYSTEMDIAG::SetRelay(slot, RelayToSduTest[index].MeasureConnection[i], false);
				}
				
				UTL_SYSTEMDIAG::SetRelay(slot, "IHF_BHF", true);
				
				TIME.Wait(RelayToSduTest[index].WaitPeriod[0]*(1e-6));//WaituSec(RelayToSduTest[index].WaitPeriod[0]);
				
			}   // end of for (int index = 0; RelayToSduTest[index]
	#endif
			
			UTL_SYSTEMDIAG::InitDCSubSystem(slot);
		} // end of slot for loop
	}
	catch(...)
	{
	}
}
