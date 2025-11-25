//*************************************************************************************
//*                                                           
//*          Confidential and Proprietary.  Copyright 2016 by LTXC,
//*                         Milpitas, California.                 
//*  Unpublished -- All Rights Reserved Under Copyright Laws Of The United States.
//*                         All Rights Reserved.                                 
//*                                                                              
//*    LTXC reserves all rights, title and interest with respect to copying,      
//*    modification or the distribution of such software programs and associated 
//*    documentation.                                                            
//*                                                                              
//*************************************************************************************
//*
//* Module:  VThctlForceCurrentCal.cxx
//*
//* Purpose: Calibrate and verify force current of VTHCTL
//*
//* History:
//*          03/08/2016 - Created.
//*
//*************************************************************************************
#include "VThctlForceCurrentCal.h"
#include "XDB/Phoenix/derived/registers/PHX_VTAP.h"                  //for VTAP XDB info
#include "SYSTEMDiag.h"
#include "DcvMeter.h"                   // for g_dcv_meter
#include "DcvPmu.h"                     // for g_pmu
#include "dev/VThctlBoardCalData.h"
#include "TestIDRegistry.h"			// for localRegistry[]

#include <math.h>
#include <cmath>
#include <memory>
#include "testerbus/hwaccess/HWContext.h"
#include "testerbus/manager/InstrumentTable.h"
#include "instrument_generic/generic/Instrument.h"
#include "DCVDatalog/diagSummary.hxx"                           // for setSlotState

#define USE_NEW_CONNECT_DVM     1       // This constant will be here temporarily.
#define	DISPLAY_CAL_POINT_DATA	1
#define REVERSE_GAIN			1
#define	NEGATIVE_OFFSET			1
#define	MULTIPLY_GAIN			0
#define	DISPLAY_OHM_SETIING		0
#define ADC_DAC_BUSY_CHECK      1
#define FIRST_VTREF_SLOT     31
#define SECOND_VTREF_SLOT     63

//*******************************************************************************
//*                          Measurement checking table
//*******************************************************************************
//*
//* Original Limits
//* Group	Source		Range			Uncal					Cal
//* =====	======		=====		=================		================
//*	A		VSource					0.237% + 2.049 mV		0.0059% + 132 uV
//*
//*
//*	B		ISource		0			0.5% + 23.4 nA			0.018% + 0.3 nA
//*
//*						1			0.5% + 48.2 nA			0.018% + 1.0 nA
//*	
//*						2			0.5% + 303 nA			0.018% + 7.7 nA
//*
//*						3			0.5% + 2.85 uA			0.021% + 76 nA
//*
//*						4			0.5% + 28 uA			0.058% + 0.8 uA
//*
//*	C		Volt Meter				0.909% + 15.7 mV		0.064% + 2.3 mV
//*	
//*	
//*	New Limits (01/18/2012)
//* Group	Source		Range			Uncal					Cal
//* =====	======		=====		=================		================
//*	A		VSource					1% + 10 mV              0.02% + 1 mV
//*
//*
//*	B		ISource		0			1% + 60 nA              0.05% + 6 nA
//*
//*						1			1% + 100 nA             0.05% + 20 nA
//*	
//*						2			1% + 1 uA               0.05% + 200 nA
//*
//*						3			1% + 10 uA              0.05% + 2 uA
//*
//*						4			1% + 100 uA             0.1% + 20uA
//*
//*	C		Volt Meter				1% + 30 mV              0.05% + 3 mV
//*******************************************************************************
//*  Test Name					With 34461A				Without 34461A
//* ======================		===================		===================
//* Force Voltage Checker		A(uncal)				A(uncal) + C(uncal)
//* Force Voltage Verify		A(Cal)					A(Cal) + C(Cal)
//* Force Current Checker		B(uncal)				B(uncal) + C(uncal)
//* Force Current Verify		B(cal)					B(cal) + C(cal)
//* Measure Voltage Checker		A(uncal) + C(uncal)		A(uncal) + C(uncal)
//* Measure Voltage Verify		A(cal) + C(cal)			A(cal) + C(cal)
//*	
//*******************************************************************************

using namespace DCV;
using namespace UTL; // For Unison data type
using namespace LTXC::PHX_VTAP::SEG2::VTMC;
using namespace LTXC;

const int		VRF_POINT_COUNT				= 6;
const int		CAL_POINT_COUNT				= 2;
const int		CAL_CHAN					= 1;
const int       SAMPLE_COUNT                = 10;
const double	VRF_POINTS[VRF_POINT_COUNT] = { 1.00, 0.75, 0.50, 0.25, 0.10, 0.0005 };
const double	CAL_POINTS[CAL_POINT_COUNT] = { 0.90, 0.10 };
const double	VRF_CHECK_RANGE				= 0.0005;	// Verify checking range

// Data comes from the table above
const double	gain_err_uncal[5]			= { 0.01, 0.01, 0.01, 0.01, 0.01};
const double	offset_err_uncal[5]			= { 60.0e-9, 100.0e-9, 1.0e-6, 10.0e-6, 100.0e-6};
const double	gain_err_cal[5]				= { 0.0005, 0.0005, 0.0005, 0.0005, 0.001};
const double	offset_err_cal[5]			= { 6.0e-9, 20.0e-9, 200.0e-9, 2.0e-6, 20.0e-6};
const double	gain_err_uncal_vmeter[5]	= { 0.01+0.01, 0.01 + 0.01, 0.01 + 0.01, 0.01 + 0.01,
												0.01 + 0.01 };
const double    offset_err_uncal_vmeter[5]  = { 60.0e-9+375.0e-9, 100.0e-9+3000.0e-9, 1.0e-6+30.0e-6,
                                                10.0e-6+300.0e-6, 100.0e-6+3.0e-3};

const StringS 	CalGainLimits		= "ForceCurrentCalGainLimit";
const StringS 	CalOffsetLimits		= "ForceCurrentCalOffsetLimit";
const StringS 	VrfLimits			= "ForceCurrentVrfLimit";
const StringS 	ChkLimits			= "ForceCurrentChkLimit";

static FloatS	expected_gain;
static FloatS	lo_gain_limit;
static FloatS	hi_gain_limit; 
static FloatS	expected_offset;
static FloatS	lo_offset_limit;
static FloatS	hi_offset_limit;
static FloatS	expected_val;
static FloatS	lo_limit;
static FloatS	hi_limit;

class ThForceCurrentCalVrf
{
	public:
	ThForceCurrentCalVrf() {};
	~ThForceCurrentCalVrf() {};
	void DoTest(RunMode mode, unsigned int thc_map); 
};

//**********************************************************************************
//*
//**********************************************************************************
void
ThForceCurrentCalTask::DCVTaskExecute()        // Used to execute a Task
{
	unsigned int	map = 0;

	std::unique_ptr<ThForceCurrentCalVrf> run_test(new ThForceCurrentCalVrf);

	GetTaskLimits (CalGainLimits, expected_gain, lo_gain_limit, hi_gain_limit, 
					1.0, 0.99, 1.01);
	GetTaskLimits (CalOffsetLimits, expected_offset, lo_offset_limit,
					hi_offset_limit, 0.0, -0.001, 0.001);

	//Get all pins that match the Hardware Type Attribute in Task Description
	const utl_IPinML taskConfiguredIPinML = GetTaskConfiguredPins();

	SetSlotsToTest(taskConfiguredIPinML);  //Get slots to test from input pins.

	for (int slot = 0; slot < MAX_PHX_SLOTS; slot++)
	{
		if (!TestSlot(slot)) continue;

		if (slot == FIRST_VTREF_SLOT) 	map |= 0x0001;
		else if (slot == SECOND_VTREF_SLOT) 		map |= 0x0100;
	}

	run_test->DoTest(PMU_CALIBRATE, map); 

} // end ThForceCurrentVrfTask::DCVTaskExecute
    

//**********************************************************************************
//*
//**********************************************************************************
void
ThForceCurrentVrfTask::DCVTaskExecute()        // Used to execute a Task
{
	unsigned int	map = 0;

	std::unique_ptr<ThForceCurrentCalVrf> run_test(new ThForceCurrentCalVrf);

	GetTaskLimits (VrfLimits, expected_val, lo_limit, hi_limit, 
						0.0, -0.001, 0.001);

	//Get all pins that match the Hardware Type Attribute in Task Description
	const utl_IPinML taskConfiguredIPinML = GetTaskConfiguredPins();

	SetSlotsToTest(taskConfiguredIPinML);  //Get slots to test from input pins.

	for (int slot = 0; slot < MAX_PHX_SLOTS; slot++)
	{
		if (!TestSlot(slot)) continue;

		if (slot == FIRST_VTREF_SLOT)   	map |= 0x0001;
		else if (slot == SECOND_VTREF_SLOT)		map |= 0x0100;
	}

	run_test->DoTest(PMU_VERIFY, map); 

} // end ThForceCurrentVrfTask::DCVTaskExecute
    
//**********************************************************************************
//*
//**********************************************************************************
void
ThForceCurrentChkTask::DCVTaskExecute()        // Used to execute a Task
{
	unsigned int	map = 0;

	std::unique_ptr<ThForceCurrentCalVrf> run_test(new ThForceCurrentCalVrf);

	GetTaskLimits (ChkLimits, expected_val, lo_limit, hi_limit, 
						0.0, -0.01, 0.01);

	//Get all pins that match the Hardware Type Attribute in Task Description
	const utl_IPinML taskConfiguredIPinML = GetTaskConfiguredPins();

	SetSlotsToTest(taskConfiguredIPinML);  //Get slots to test from input pins.

	for (int slot = 0; slot < MAX_PHX_SLOTS; slot++)
	{
		if (!TestSlot(slot)) continue;

		if (slot == FIRST_VTREF_SLOT)  		map |= 0x0001;
		else if (slot == SECOND_VTREF_SLOT) 		map |= 0x0100;
	}

	run_test->DoTest(PMU_LEVEL_CHECK, map); 

} // end ThForceCurrentChkTask::DCVTaskExecute
  

//**********************************************************************************
//*
//**********************************************************************************
void
ThForceCurrentCalVrf::DoTest(RunMode mode, unsigned int thc_map) 
{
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
	
    VThctlBoardCalData * cal_data_ptr;

	Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
	Core::Register &reg(hwc.getRegister());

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

	std::unique_ptr<GenericDlog> dlog(new GenericDlog); // This line will be removed when base class has it.
	dlog->useRegistry(localRegistry);
	if (mode == PMU_CALIBRATE)
	{
		dlog->DLogTestTitle("DC Force Current Cal");
	}
	else
	if (mode == PMU_VERIFY)
	{
		dlog->DLogTestTitle("DC Force Current Vrf");
	}
	else
	{
		dlog->DLogTestTitle("DC Force Current Chk");
	}

	bool dmm_i_wire_chk = false;

	// Initialize DC subsystems
    if ((thc_map & 0x0001) != 0) UTL_SYSTEMDIAG::InitDCSubSystem(FIRST_VTREF_SLOT);
    if ((thc_map & 0x0100) != 0) UTL_SYSTEMDIAG::InitDCSubSystem(SECOND_VTREF_SLOT);

	for (int bucket = 0; bucket < MAX_BUCKET; bucket++)
	{
		IntS	slot;
		char	comment1[128];
		char	comment2[128];

        bucket_result = true;

		if (bucket == 0)
		{
            if ((thc_map & 0x01) == 0)
			{
				continue;
			}
			slot	= FIRST_VTREF_SLOT;
		}
		else if (bucket == 1)
		{
		if ((thc_map & 0x0100) == 0)
			{
				continue;
			}
			slot	= SECOND_VTREF_SLOT;
		}//else if (bucket == 1)

		Core::Instrument *instr = Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot);
		const unsigned int segment = 2;  // THC FPGA is in bus seg 2
		Core::RegisterBus &regBus(instr->getRegisterBusByIndex(segment)); // need to get the regBus for the current slot
 
        test_id = 0;

        // Check the external meter existance.
		dmm_exist = 1;
        //For the checkers do not use the meter
        if (mode == PMU_LEVEL_CHECK)
        dmm_exist = -1;
        else{
		if (!sim_mode)
		{
        	dmm_exist = g_dcv_meter->DVMPresent(slot, true, 0);
		}
        }

        if (mode != PMU_LEVEL_CHECK)
        {
            if (dmm_exist == -1)
            {
                dlog->DLogFailMessage(slot, CAL_CHAN, test_id + 12, "Force current", " Rear terminals of DMM must be connected.");
                return;
            }
            else
            if (dmm_exist == 0)
            {
                dlog->DLogFailMessage(slot, CAL_CHAN, test_id + 12, "Force current", " DMM is required to be connected.");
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
            if ((cal_data_ptr = static_cast<VThctlBoardCalData *>(UTL_SYSTEMDIAG::GetCalObject(slot, isCalibration))) == 0)
            {
                dlog->DLogFailMessage(slot, CAL_CHAN, test_id + 12, "Force current", 
                                        "Failed to access CAL data object.");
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
                dlog->DLogTestMessage(1, "Force current: Thctl is not yet calibrated");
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
        g_pmu->init(slot);  // SPR 131179:  moved init here, because it now requires slot as arg.

		// Disconnect all the instruments from the cal bus.
		// It may be redundent to do that for the calibration on every bucket, 
		// the following statement could move out of the for loop. Not so sure at this time.
		UTL_SYSTEM::DisconnectAll();

		//****************************************************************************
		// The section is used to check the connectivity of current wire to DMM
		// The connectivities of the rest of 4 wires to DMM will also be checked 
		// during the time the force current vrf is running, that is not required 
		// to make any explicit test to verify them.
		//****************************************************************************
		if ((!dmm_i_wire_chk) && (mode == PMU_VERIFY))
		{

			g_dcv_meter->ConnectDVMCurrent(slot);
			g_dcv_meter->set_meter_config( DcvMeter::DCVM_CURRENT_DC, DcvMeter::DCVM_10_MILLI_I,
							DcvMeter::DCVM_FAST_RATE, 0.0001);
			g_pmu->force(slot, CAL_CHAN, 1.0, 16.0, 5.0e-3, 10.0e-3, DcvPmu::ForceCurrent);
			g_pmu->close_relay_cal_bus(slot, CAL_CHAN);
			g_pmu->gate_on(slot, CAL_CHAN);

			UTL_SYSTEMDIAG::SetRelay(slot, "R_VLF_BLF",	  true);
			UTL_SYSTEMDIAG::SetRelay(slot, "R_VLF_GND",	  true);

			double	meas = 0.0;
			g_dcv_meter->make_meter_measurement(meas, 5.0e-3);

			dlog->DLog(test_id + 10, slot, CAL_CHAN, meas,
                                    5.0e-3, 5.0e-3 * 0.9, 5.0e-3 * 1.1,
									DLOG_SCALE_AUTO, DLOG_UNIT_AMP, "DMM Current wire check");

			g_pmu->gate_off(slot, CAL_CHAN);
			g_pmu->open_relay_cal_bus(slot, CAL_CHAN);

			UTL_SYSTEMDIAG::SetRelay(slot, "R_VLF_BLF",	  false);
			UTL_SYSTEMDIAG::SetRelay(slot, "R_VLF_GND",	  false);

			g_dcv_meter->DisconnectDVM(slot);
			dmm_i_wire_chk = true;
		}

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

			reg.setRegisterBus( regBus );
			hwc.usDelay() |= reg.getTag(500).get();
			hwc.usDelay().wait();  // wait for delay to complete
 
			for (irange = 0; irange < 5; irange++)
			{
				bool	status;

				// Select the resisitor to cal
				UTL_SYSTEMDIAG::SetReferenceResistorMux(slot, ref_res_mux[irange]);
                
				//SPR 167742: DCVMeter set to SLOW Measure Rate to improve resistors calibration 
				// Set meter for 6.5 digit slow (100 PLC) 4-wire Resistance measurement. Wait
				// time after config built in
				if (!sim_mode)
				{
					g_dcv_meter->set_meter_config( DcvMeter::DCVM_FOUR_RES, dmm_res_range[irange],
							DcvMeter::DCVM_SLOW_RATE, dmm_6digit_resolution[irange]);

					g_dcv_meter->stable_meter_reading(resistor_reading[irange], 1.0e-6,
							DcvMeter::DCVM_RELATIVE, resistor_sim[irange]);
				}
				else
				{
					resistor_reading[irange] = resistor_sim[irange];
				}

                // Checking error within 1% 
                sprintf(comment1, "Cal reference resistor %f Ohms", resistor_sim[irange]);
				status = dlog->DLog(test_id, slot, CAL_CHAN, resistor_reading[irange],
                                    resistor_sim[irange],
									resistor_sim[irange] * 0.995, 
									resistor_sim[irange] * 1.005, 
									DLOG_SCALE_NONE, DLOG_UNIT_OHM, comment1);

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

			reg.setRegisterBus( regBus );
			hwc.usDelay() |= reg.getTag(500).get();
			hwc.usDelay().wait();  // wait for delay to complete
		}
        else
		if (mode == PMU_VERIFY)
        {
			for (irange = 0; irange < 5; irange++)
            {
                resistor_reading[irange] = cal_data_ptr->GetFullList()->m_resistors.getValue((UTL::THCTL_I_RANGES)irange);
            }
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
		reg.setRegisterBus( regBus );
		hwc.usDelay() |= reg.getTag(500).get();
		hwc.usDelay().wait();  // wait for delay to complete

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
					g_dcv_meter->set_meter_config(DcvMeter::DCVM_VOLTS_DC, DcvMeter::DCVM_10_V,
								DcvMeter::DCVM_FAST_RATE, 0.00001);

					// Program DMM input resistance to 10 GOhms
        			g_dcv_meter->SetInputResistance(10.0E+09);

#					if (DISPLAY_OHM_SETIING)
        			double res = 0.0;
        			res = g_dcv_meter->GetInputResistance(0.0);
        			cout << "Meter res = " << res << endl;
#					endif
				}
            }
            else
            {
                g_pmu->set_measure_mode_voltage(slot, CAL_CHAN, 10.0);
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
				g_pmu->force(slot, CAL_CHAN, 1.0 * factor, 16.0,
									current_range[irange] * point_ptr[0] * factor,
									current_range[irange] * factor, DcvPmu::ForceCurrent);
				g_pmu->close_relay_cal_bus(slot, CAL_CHAN);
				g_pmu->gate_on(slot, CAL_CHAN);
				reg.setRegisterBus( regBus );
				hwc.usDelay() |= reg.getTag(wait_period[irange]).get();
				hwc.usDelay().wait();  // wait for delay to complete

#               if (ADC_DAC_BUSY_CHECK)
                //*********************************************************************************
                //* Check busy bit to confirm the force is set right
                //*********************************************************************************
                reg_data = UTL_SYSTEMDIAG::ReadRegister(TH_CSR,  slot, 2, 0);
                if (reg_data & TH_CSR_BSY2)
                {
                    dlog->DLogFailMessage(slot, CAL_CHAN, test_id + 13, "Force current ", 
                                    "DAC busy bit stays on when force is set.");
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
					    g_pmu->force(slot, CAL_CHAN, 1.0 * factor, 16.0,
									current_range[irange] * point_ptr[counter] * factor,
									current_range[irange] * factor, DcvPmu::ForceCurrent);

					    g_pmu->gate_on(slot, CAL_CHAN);
					    reg.setRegisterBus( regBus );
					    hwc.usDelay() |= reg.getTag(wait_period[irange]).get();
					    hwc.usDelay().wait();  // wait for delay to complete

#                       if (ADC_DAC_BUSY_CHECK)
                        //*********************************************************************************
                        //* Check busy bit to confirm the force is set right
                        //*********************************************************************************
                        reg_data = UTL_SYSTEMDIAG::ReadRegister(TH_CSR,  slot, 2, 0);
                        if (reg_data & TH_CSR_BSY2)
                        {
                            dlog->DLogFailMessage(slot, CAL_CHAN, test_id + 14, "Force current ", 
                                        "DAC busy bit stays on when force is set.");
                        }
#                       endif
 
                    }

                    if (dmm_exist == 1)
                    {
						if (!sim_mode)
						{
					    	g_dcv_meter->stable_meter_reading(reading, 1.0e-6, DcvMeter::DCVM_RELATIVE, 
                                    current_range[irange]*point_ptr[counter]*factor*resistor_reading[irange]);

#							if (DISPLAY_OHM_SETIING)
							{
								double res = 0.0;
								res = g_dcv_meter->GetInputResistance(0.0);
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
                        g_pmu->measure_average(slot, CAL_CHAN, SAMPLE_COUNT, 0.0, &reading);
#                       if (ADC_DAC_BUSY_CHECK)
                        //*********************************************************************************
                        //* Check busy bit to confirm the measurement is valid
                        //*********************************************************************************
                        reg_data = UTL_SYSTEMDIAG::ReadRegister(TH_CSR,  slot, 2, 0);
                        if (reg_data & TH_CSR_BSY1)
                        {
                            dlog->DLogFailMessage(slot, CAL_CHAN, test_id + 15, "Force current ", 
                                        "DAC busy bit stays on when measurement is taken.");
                        }
#                       endif

                    }

//					g_pmu->gate_off(slot, CAL_CHAN);
//					g_pmu->open_relay_cal_bus(slot, CAL_CHAN);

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
							bucket_result &= dlog->DLog(test_id, slot, CAL_CHAN, reading, current_val,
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
								dlog->DLog(test_id, slot, CAL_CHAN, reading, current_val,
									current_val - (::fabs(current_val) * gain_err_uncal[irange] + offset_err_uncal[irange]),
									current_val + (::fabs(current_val) * gain_err_uncal[irange] + offset_err_uncal[irange]),
									DLOG_SCALE_AUTO, DLOG_UNIT_AMP, comment1);
							}
							else
							{
								dlog->DLog(test_id + 10, slot, CAL_CHAN, reading, current_val,
									current_val - (::fabs(current_val) * gain_err_uncal_vmeter[irange] + offset_err_uncal_vmeter[irange]),
									current_val + (::fabs(current_val) * gain_err_uncal_vmeter[irange] + offset_err_uncal_vmeter[irange]),
									DLOG_SCALE_AUTO, DLOG_UNIT_AMP, comment1);
							}
						}
						else
						{
							dlog->DLog(test_id, slot, CAL_CHAN, reading, current_val,
									current_val - (::fabs(current_val) * gain_err_cal[irange] + offset_err_cal[irange]),
									current_val + (::fabs(current_val) * gain_err_cal[irange] + offset_err_cal[irange]),
									DLOG_SCALE_AUTO, DLOG_UNIT_AMP, comment1);
						}
					}
                    test_id += AUTO_INCREMENT;

				}   // loop for counter

				g_pmu->gate_off(slot, CAL_CHAN);
				g_pmu->open_relay_cal_bus(slot, CAL_CHAN);
				reg.setRegisterBus( regBus );
				hwc.usDelay() |= reg.getTag(500).get();
				hwc.usDelay().wait();  // wait for delay to complete
	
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
					bucket_result &= dlog->DLog(test_id, slot, CAL_CHAN, gain[bucket][irange][index],
                                        expected_gain, lo_gain_limit, hi_gain_limit,
										DLOG_SCALE_NONE, DLOG_UNIT_NONE, comment1);
                    test_id += AUTO_INCREMENT;
					
					// Range zero need make offset limits 6 times wider than the rest of range limits
					double	error_range_factor[5] = { 6.0, 1.0, 1.0, 1.0, 1.0 };

					bucket_result &= dlog->DLog(test_id, slot, CAL_CHAN, offset[bucket][irange][index], expected_offset,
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
		reg.setRegisterBus( regBus );
		hwc.usDelay() |= reg.getTag(500).get();
		hwc.usDelay().wait();  // wait for delay to complete

		// Clean up the connections before leaving the instrument
		UTL_SYSTEM::DisconnectAll();

        // Initialize PMU
        g_pmu->init(slot);

		if (mode == PMU_CALIBRATE)
        {
			if (bucket_result)
			{
                
				for (irange = 0; irange < 5; irange++)
				{
                    //removed index for loop to avoid overwrite of cal values (SPR 167862)
                       
					cal_data_ptr->GetFullList()->m_forceI.setGain(positive,
									(UTL::THCTL_I_RANGES)irange, gain[bucket][irange][positive]);
					cal_data_ptr->GetFullList()->m_forceI.setOffset(positive,
									(UTL::THCTL_I_RANGES)irange, offset[bucket][irange][positive]);
					cal_data_ptr->GetFullList()->m_forceI.setGain(negative,
									(UTL::THCTL_I_RANGES)irange, gain[bucket][irange][negative]);
					cal_data_ptr->GetFullList()->m_forceI.setOffset(negative,
									(UTL::THCTL_I_RANGES)irange, offset[bucket][irange][negative]);
				
				}
			}
            cal_data_ptr->SetXML(slot);
            cal_data_ptr->saveFile(slot);
        }

        UTL_SYSTEMDIAG::InitDCSubSystem(slot);

	}	// for loop for bucket

} // end ThForceCurrentCalVrf::DoTest
