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
//* Module:  VThctlMeasureVoltageCal.cxx
//*
//* Purpose: Calibrate and verify measure voltage of VTHCTL
//*
//* History:
//*          03/08/2016 - Created.
//*
//*************************************************************************************
#include <math.h>
#include "VThctlMeasureVoltageCal.h"
#include "XDB/Phoenix/derived/registers/PHX_VTAP.h"                  //for VTAP XDB info
#include "SYSTEMDiag.h"
#include "DcvMeter.h"                   // for g_dcv_meter
#include "DcvPmu.h"                     // for g_pmu
#include "dev/VThctlBoardCalData.h"
#include "TestIDRegistry.h"			// for localRegistry[]
#include <cmath>
#include "testerbus/hwaccess/HWContext.h"
#include "testerbus/manager/InstrumentTable.h"
#include "instrument_generic/generic/Instrument.h"
#include "DCVDatalog/diagSummary.hxx"                           // for setSlotState

#define USE_NEW_CONNECT_DVM     1       // This constant will be here temporarily.
#define REVERSE_GAIN			0
#define NEG_OFFSET				1
#define ADC_DAC_BUSY_CHECK      1
#define FIRST_VTREF_SLOT     31
#define SECOND_VTREF_SLOT     63

//*******************************************************************************
//*                          Measurement checking table
//*******************************************************************************
//*
//*	Original Limits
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
//*	New Limits (01/29/2012)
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

const int		sample_count	= 250;
const int		cal_point_count	= 2;
const int		vrf_point_count	= 9;
const int		CAL_CHAN		= 1;
const double	meter_range		= 10.0;
const double	sample_period	= 1.0e-3;
const double	cal_point[cal_point_count]	= { 10.0, -10.0};
const double	vrf_point[vrf_point_count]	= { 10.0, 7.0, 4.0, 1.0, 0.0, -1.0, -4.0, -7.0, -10.0};
const double	I_clamp[vrf_point_count]	= { 10.0e-3, -10.0e-3, 10.0e-3, -10.0e-3, -10.0e-3};

// Data comes from the table above
const double	gain_err_nocal 		= 0.01 + 0.01;	// vsource + vmeter
const double	offset_err_nocal 	= 0.01 + 0.03;
const double	gain_err_cal 		= 0.0002 + 0.0005;
const double	offset_err_cal 		= 0.001 + 0.003;

const double	vs_gain_err_cal 	= 0.0002;
const double	vs_offset_err_cal 	= 0.001;

const double	meter_gain_err_cal 	= 0.0005;
const double	meter_offset_err_cal= 0.003;

const StringS 	CalGainLimits		= "MeasureVoltageCalGainLimit";
const StringS 	CalOffsetLimits		= "MeasureVoltageCalOffsetLimit";
const StringS 	VrfLimits			= "MeasureVoltageVrfLimit";
const StringS 	ChkLimits			= "MeasureVoltageChkLimit";

static FloatS	expected_gain;
static FloatS	lo_gain_limit;
static FloatS	hi_gain_limit; 
static FloatS	expected_offset;
static FloatS	lo_offset_limit;
static FloatS	hi_offset_limit;
static FloatS	expected_val;
static FloatS	lo_limit;
static FloatS	hi_limit;

const double	VRF_CHECK_RANGE		= 0.0005;

class ThMeasureVoltageCalVrf
{
	public:
	ThMeasureVoltageCalVrf() {};
	~ThMeasureVoltageCalVrf() {};
	void DoTest(RunMode mode, unsigned int thc_map); 
};

//***************************************************************************************
//* End of temp code
//***************************************************************************************

//**********************************************************************************
//*
//**********************************************************************************
void
ThMeasureVoltageCalTask::DCVTaskExecute()        // Used to execute a Task
{
	unsigned int	map = 0;

	std::unique_ptr<ThMeasureVoltageCalVrf> run_test(new ThMeasureVoltageCalVrf);

	GetTaskLimits (CalGainLimits, expected_gain, lo_gain_limit, hi_gain_limit, 
					1.0, 0.98, 1.02);
	GetTaskLimits (CalOffsetLimits, expected_offset, lo_offset_limit,
						hi_offset_limit, 0.0, -0.03, 0.03);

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

} // end ThMeasureVoltageCalTask::DCVTaskExecute()


//**********************************************************************************
//*
//**********************************************************************************
void
ThMeasureVoltageVrfTask::DCVTaskExecute()        // Used to execute a Task
{
	unsigned int	map = 0;

	std::unique_ptr<ThMeasureVoltageCalVrf> run_test(new ThMeasureVoltageCalVrf);

	GetTaskLimits (VrfLimits, expected_val, lo_limit, hi_limit, 
						0.0, -0.001, 0.001);

	//Get all pins that match the Hardware Type Attribute in Task Description
	const utl_IPinML taskConfiguredIPinML = GetTaskConfiguredPins();

	SetSlotsToTest(taskConfiguredIPinML);  //Get slots to test from input pins.

	for (int slot = 0; slot < MAX_PHX_SLOTS; slot++)
	{
		if (!TestSlot(slot)) continue;

		if (slot == FIRST_VTREF_SLOT) 	map |= 0x0001;
		else if (slot == SECOND_VTREF_SLOT) 		map |= 0x0100;
	}

	run_test->DoTest(PMU_VERIFY, map); 

} // end ThMeasureVoltageVrfTask::DCVTaskExecute()


//**********************************************************************************
//*
//**********************************************************************************
void
ThMeasureVoltageChkTask::DCVTaskExecute()        // Used to execute a Task
{
	unsigned int	map = 0;

	std::unique_ptr<ThMeasureVoltageCalVrf> run_test(new ThMeasureVoltageCalVrf);

	GetTaskLimits (ChkLimits, expected_val, lo_limit, hi_limit, 
						0.0, -0.001, 0.001);

	//Get all pins that match the Hardware Type Attribute in Task Description
	const utl_IPinML taskConfiguredIPinML = GetTaskConfiguredPins();

	SetSlotsToTest(taskConfiguredIPinML);  //Get slots to test from input pins.

	for (int slot = 0; slot < MAX_PHX_SLOTS; slot++)
	{
		if (!TestSlot(slot)) continue;

		if (slot == FIRST_VTREF_SLOT) 	map |= 0x0001;
		else if (slot == SECOND_VTREF_SLOT) 		map |= 0x0100;
	}

	run_test->DoTest(PMU_LEVEL_CHECK, map); 

} // end ThMeasureVoltageChkTask::DCVTaskExecute()

//**********************************************************************************
//*
//**********************************************************************************
void
ThMeasureVoltageCalVrf::DoTest(RunMode mode, unsigned int thc_map) 
{

    bool            bucket_result;
	bool			sim_mode;

    int             dmm_exist;
	const int		AUTO_INCREMENT	= 100;
	
	unsigned int	idx				= 1;
    unsigned int    reg_data;

    int             test_id;
    int             calMeasTestId;

	double			d_reading[10];
	double			m_reading[10];
	double			reading;
	double			gain[MAX_BUCKET];
	double			offset[MAX_BUCKET];
	char			comment[128];

    VThctlBoardCalData * cal_data_ptr;

	sim_mode = UTL_SYSTEMDIAG::IsSimulationMode();

	Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
	Core::Register &reg(hwc.getRegister());

	std::unique_ptr<GenericDlog> dlog(new GenericDlog); // This line will be removed when base class has it.
	dlog->useRegistry(localRegistry);
	if (mode == PMU_CALIBRATE)
	{
		dlog->DLogTestTitle("DC Measure Voltage Cal");
	}
	else
	if (mode == PMU_VERIFY)
	{
		dlog->DLogTestTitle("DC Measure Voltage Vrf");
	}
	else
	{
		dlog->DLogTestTitle("DC Measure Voltage Chk");
	}

	// Initialize DC subsystems
    if ((thc_map & 0x0001) != 0) UTL_SYSTEMDIAG::InitDCSubSystem(FIRST_VTREF_SLOT);
    if ((thc_map & 0x0100) != 0) UTL_SYSTEMDIAG::InitDCSubSystem(SECOND_VTREF_SLOT);

	for (int bucket = 0; bucket < MAX_BUCKET; bucket++)
	{
		IntS			slot;
		int				point_count;
		const double *	check_point;

		if (bucket == 0)
		{
            if ((thc_map & 0x01) == 0)
			{
				continue;
			}
			slot = FIRST_VTREF_SLOT;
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

        test_id         = 0;
	calMeasTestId   = 1000;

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
        // Set meter to read voltage
        if (dmm_exist == 1)
        {
			// Set meter for 5.5 digit (11.2345) fast Voltage measurements on the 10V range (up to 12V)
			if (!sim_mode)
			{
            	g_dcv_meter->set_meter_config(DcvMeter::DCVM_VOLTS_DC, DcvMeter::DCVM_10_V, DcvMeter::DCVM_FAST_RATE, 0.0001); 
			}
        }
        else
        if (dmm_exist == -1)
        {
            if (mode != PMU_LEVEL_CHECK)
            {
                dlog->DLogFailMessage(slot, CAL_CHAN, test_id + 12, "Measure voltage", " Rear terminals of DMM must be connected.");
                return;
            }
        }
        else
        {
            if (mode != PMU_LEVEL_CHECK)
            {
                dlog->DLogFailMessage(slot, CAL_CHAN, test_id + 12, "Measure voltage", " DMM is required to be connected.");
                return;
            }
        }

        bucket_result   = true;

        //***********************************************************************************
        // Setup cal data file environments
        //***********************************************************************************
	    if (mode != PMU_LEVEL_CHECK)
        {
            bool isCalibration = (mode == PMU_CALIBRATE) ? true : false;
            // If calibration is running, then it is okay for no cal file to
            // be present on the tester, and no warning will be displayed.
            if ((cal_data_ptr = static_cast<VThctlBoardCalData *>(UTL_SYSTEMDIAG::GetCalObject(slot, isCalibration))) == 0)
            {
                dlog->DLogFailMessage(slot, CAL_CHAN, test_id + 12, "Measure voltage ", 
                                    "Failed to access CAL data object.");
                return;
            }
			if (mode == PMU_CALIBRATE)
			{
           		cal_data_ptr->GetFullList()->m_measureV.setGain(1.0);
           		cal_data_ptr->GetFullList()->m_measureV.setOffset(0.0);
			}
        }

        // Only verify cycle applies cal data to the force and measure values.
	    if (mode == PMU_VERIFY)
        {
			if (!UTL_SYSTEMDIAG::IsCalibrated(slot))
			{
                dlog->DLogTestMessage(1, "Measure voltage: Thctl is not yet calibrated");
                return;
			}
            UTL_SYSTEMDIAG::UseActualCalValues(slot);
        }
        else
        {
            UTL_SYSTEMDIAG::UseNominalCalValues(slot);
        }

    	UTL_SYSTEMDIAG::InitDCSubSystem(slot);

		// Disconnect all the instruments from the cal bus.
		// It may be redundent to do that for the calibration on every bucket, 
		// the following statement could move out of the for loop. Not so sure at this time.
		UTL_SYSTEM::DisconnectAll();

		//**********************************************************************************
		//* Calculate offset
		//**********************************************************************************

        // Initialize PMU
        g_pmu->init(slot);  // SPR 131179:  moved init here, because it now requires slot as arg.

		if (mode == PMU_CALIBRATE)
		{
			double		rdata;
			UTL_SYSTEMDIAG::SetRelay(slot, "O_MLF_BLF_N", true);
			UTL_SYSTEMDIAG::SetRelay(slot, "O_MHF_BHF_N", true);
			UTL_SYSTEMDIAG::SetRelay(slot, "O_BHF_BLF_N", true);
			UTL_SYSTEMDIAG::SetRelay(slot, "R_BLF_GND", true);
			reg.setRegisterBus( regBus );
			hwc.usDelay() |= reg.getTag(500).get();
			hwc.usDelay().wait();  // wait for delay to complete

			g_pmu->set_measure_mode_voltage(slot, CAL_CHAN, meter_range);
			g_pmu->measure_average(slot, CAL_CHAN, sample_count, sample_period, &rdata);
#			if (!NEG_OFFSET)
			offset[bucket] = rdata;
#			else
			offset[bucket] = -rdata;
#			endif

//			UTL_SYSTEMDIAG::SetRelay(slot, "O_MLF_BLF_N", false);
//			UTL_SYSTEMDIAG::SetRelay(slot, "O_MHF_BHF_N", false);
			UTL_SYSTEMDIAG::SetRelay(slot, "O_BHF_BLF_N", false);
			UTL_SYSTEMDIAG::SetRelay(slot, "R_BLF_GND", false);
			reg.setRegisterBus( regBus );
			hwc.usDelay() |= reg.getTag(500).get();
			hwc.usDelay().wait();  // wait for delay to complete

			point_count = cal_point_count;
			check_point = cal_point;
			// set default cal value
		}
		else
		if (mode == PMU_VERIFY)
		{
			point_count = vrf_point_count;
			check_point = vrf_point;
			// set current cal value
		}
		else
		{
			point_count = vrf_point_count;
			check_point = vrf_point;
			// set default cal value
		}

		//**********************************************************************************
		//* Calculate gain
		//**********************************************************************************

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
		g_pmu->force(slot, CAL_CHAN, check_point[0], 16.0, I_clamp[0], 10.0e-3, DcvPmu::ForceVoltage);
		g_pmu->close_relay_cal_bus(slot, CAL_CHAN);
		g_pmu->gate_on(slot, CAL_CHAN);
		reg.setRegisterBus( regBus );
		hwc.usDelay() |= reg.getTag(500).get();
		hwc.usDelay().wait();  // wait for delay to complete

#       if (ADC_DAC_BUSY_CHECK)
        //*********************************************************************************
        //* Check busy bit to confirm the force is set right
        //*********************************************************************************
        reg_data = UTL_SYSTEMDIAG::ReadRegister(TH_CSR,  slot, 2, 0);
        if (reg_data & TH_CSR_BSY2)
        {
            dlog->DLogFailMessage(slot, CAL_CHAN, test_id + 13, "Measure voltage ", 
                                 "DAC busy bit stays on when force is set.");
        }
#       endif

		for (int point = 0; point < point_count; point++)
		{
            double  factor;
			double	temp;

			// Clamp current is picked without any base
			// ********  Force voltage should be a calibrated value. *********
            if (check_point[point] >= 0.0)
            {
                factor = 1.0;
            }
            else
            {
                factor = -1.0;
            }

			if (check_point[point] != 0.0)
			{
            	if (point != 0)
            	{
			    	g_pmu->force(slot, CAL_CHAN, check_point[point], 16.0 * factor, I_clamp[point], 10.0e-3, 
										DcvPmu::ForceVoltage);
			    	g_pmu->gate_on(slot, CAL_CHAN);
			    	reg.setRegisterBus( regBus );
			    	hwc.usDelay() |= reg.getTag(500).get();
			    	hwc.usDelay().wait();  // wait for delay to complete
#                   if (ADC_DAC_BUSY_CHECK)
                    //*********************************************************************************
                    //* Check busy bit to confirm the force is set right
                    //*********************************************************************************
                    reg_data = UTL_SYSTEMDIAG::ReadRegister(TH_CSR,  slot, 2, 0);
                    if (reg_data & TH_CSR_BSY2)
                    {
                        dlog->DLogFailMessage(slot, CAL_CHAN, test_id + 14, "Measure voltage ", 
                                         "DAC busy bit stays on when force is set.");
                    }
#                   endif


            	}
		
				// Open the relays that are closed when gate_on is called.
   				SYSTEMDIAG.SetRelay(slot, "VHS_BHS_N",   false);
   				SYSTEMDIAG.SetRelay(slot, "O_VLS_BLS_N", false);

				// Connect voltmeter
				UTL_SYSTEMDIAG::SetRelay(slot, "O_MHF_BHF_N", true);
				UTL_SYSTEMDIAG::SetRelay(slot, "O_MLF_BLF_N", true);
		
				reg.setRegisterBus( regBus );
				hwc.usDelay() |= reg.getTag(500).get();
				hwc.usDelay().wait();  // wait for delay to complete

				g_pmu->set_measure_mode_voltage(slot, CAL_CHAN, meter_range);
				if (!sim_mode)
				{
					g_pmu->measure_average(slot, CAL_CHAN, sample_count, sample_period, &reading);
				}
				else
				{
            		reading = check_point[point];
				}
#               if (ADC_DAC_BUSY_CHECK)
                //*********************************************************************************
                //* Check busy bit to confirm the measurement is valid
                //*********************************************************************************
                reg_data = UTL_SYSTEMDIAG::ReadRegister(TH_CSR,  slot, 2, 0);
                if (reg_data & TH_CSR_BSY1)
                {
                    dlog->DLogFailMessage(slot, CAL_CHAN, test_id + 15, "Measure voltage ", 
                                 "DAC busy bit stays on when measurement is taken.");
                }
#               endif

//				g_pmu->gate_off(slot, CAL_CHAN);
//				g_pmu->open_relay_cal_bus(slot, CAL_CHAN);

				// Disconnect voltmeter 
				UTL_SYSTEMDIAG::SetRelay(slot, "O_MHF_BHF_N", false);
				UTL_SYSTEMDIAG::SetRelay(slot, "O_MLF_BLF_N", false);
			}
			else
			{
				UTL_SYSTEMDIAG::SetRelay(slot, "O_MLF_GND_N", true);
				UTL_SYSTEMDIAG::SetRelay(slot, "O_MHF_GND_N", true);

				reg.setRegisterBus( regBus );
				hwc.usDelay() |= reg.getTag(500).get();
				hwc.usDelay().wait();  // wait for delay to complete

				g_pmu->set_measure_mode_voltage(slot, CAL_CHAN, meter_range);
				if (!sim_mode)
				{
					g_pmu->measure_average(slot, CAL_CHAN, sample_count, sample_period, &reading);
				}
				else
				{
            		reading = check_point[point];
				}
#               if (ADC_DAC_BUSY_CHECK)
                //*********************************************************************************
                //* Check busy bit to confirm the measurement is valid
                //*********************************************************************************
                reg_data = UTL_SYSTEMDIAG::ReadRegister(TH_CSR,  slot, 2, 0);
                if (reg_data & TH_CSR_BSY1)
                {
                    dlog->DLogFailMessage(slot, CAL_CHAN, test_id + 16, "Measure voltage ", 
                                 "DAC busy bit stays on when measurement is taken.");
                }
#               endif

				UTL_SYSTEMDIAG::SetRelay(slot, "O_MLF_GND_N", false);
				UTL_SYSTEMDIAG::SetRelay(slot, "O_MHF_GND_N", false);
			}

			reg.setRegisterBus( regBus );
			hwc.usDelay() |= reg.getTag(500).get();
			hwc.usDelay().wait();  // wait for delay to complete

			if (mode != PMU_LEVEL_CHECK)
			{
				*(m_reading + point) = reading;

				g_pmu->close_relay_cal_bus(slot, CAL_CHAN);

				// Connect DMM
#               if (USE_NEW_CONNECT_DVM)
				if (!sim_mode)
				{
                	g_dcv_meter->ConnectDVMVoltage(slot, false);
				}
#               else    // USE_NEW_CONNECT_DVM
				UTL_SYSTEMDIAG::SetRelay(slot, "O_BHF_DHF_N", true);
				UTL_SYSTEMDIAG::SetRelay(slot, "O_BLF_DLF_N", true);
#               endif    // USE_NEW_CONNECT_DVM

                reg.setRegisterBus( regBus );
                hwc.usDelay() |= reg.getTag(500).get();
                hwc.usDelay().wait();  // wait for delay to complete

                if (check_point[point] >= 0.0)
                {
                    factor = 1.0;
                }
                else
                {
                    factor = -1.0;
                }
				g_pmu->force(slot, CAL_CHAN, check_point[point], 16.0 * factor, I_clamp[point], 10.0e-3, DcvPmu::ForceVoltage);
				g_pmu->gate_on(slot, CAL_CHAN);
#               if (ADC_DAC_BUSY_CHECK)
                //*********************************************************************************
                //* Check busy bit to confirm the force is set right
                //*********************************************************************************
                reg_data = UTL_SYSTEMDIAG::ReadRegister(TH_CSR,  slot, 2, 0);
                if (reg_data & TH_CSR_BSY2)
                {
                    dlog->DLogFailMessage(slot, CAL_CHAN, test_id + 17, "Measure voltage ", 
                                         "DAC busy bit stays on when force is set.");
                }
#               endif

				// Base on Carl's inputs
				UTL_SYSTEMDIAG::SetRelay(slot, "O_MLF_BLF_N", false);
				UTL_SYSTEMDIAG::SetRelay(slot, "O_MHF_BHF_N", false);
				UTL_SYSTEMDIAG::SetRelay(slot, "O_BHF_DHF_N", false);
				UTL_SYSTEMDIAG::SetRelay(slot, "O_BLF_DLF_N", false);
				UTL_SYSTEMDIAG::SetRelay(slot, "O_VLS_VLF_N", false);
				UTL_SYSTEMDIAG::SetRelay(slot, "VHS_VHF_N",   false);
				UTL_SYSTEMDIAG::SetRelay(slot, "O_BHS_DHF_N", true);
				UTL_SYSTEMDIAG::SetRelay(slot, "O_BLS_DLF_N", true);
				UTL_SYSTEMDIAG::SetRelay(slot, "R_BHF_DHF",   true);
				UTL_SYSTEMDIAG::SetRelay(slot, "R_BLF_DLF",   true);
				UTL_SYSTEMDIAG::SetRelay(slot, "VHS_BHS_N",   true);
				UTL_SYSTEMDIAG::SetRelay(slot, "O_VLS_BLS_N", true);

				reg.setRegisterBus( regBus );
				hwc.usDelay() |= reg.getTag(500).get();
				hwc.usDelay().wait();  // wait for delay to complete

				if (!sim_mode)
				{
					g_dcv_meter->stable_meter_reading(temp, 1.0e-3, DcvMeter::DCVM_RELATIVE, check_point[point]);
				}
				else
				{
					temp = check_point[point];
				}

				if (mode == PMU_CALIBRATE)
				{
					d_reading[point] = temp;
				}

				// Base on Carl's inputs
				UTL_SYSTEMDIAG::SetRelay(slot, "O_MLF_BLF_N", true);
				UTL_SYSTEMDIAG::SetRelay(slot, "O_MHF_BHF_N", true);
				UTL_SYSTEMDIAG::SetRelay(slot, "O_BHF_DHF_N", true );
				UTL_SYSTEMDIAG::SetRelay(slot, "O_BLF_DLF_N", true );
				UTL_SYSTEMDIAG::SetRelay(slot, "O_VLS_VLF_N", true );
				UTL_SYSTEMDIAG::SetRelay(slot, "VHS_VHF_N",   true );
				UTL_SYSTEMDIAG::SetRelay(slot, "O_BHS_DHF_N", false);
				UTL_SYSTEMDIAG::SetRelay(slot, "O_BLS_DLF_N", false);
				UTL_SYSTEMDIAG::SetRelay(slot, "R_BHF_DHF",   false);
				UTL_SYSTEMDIAG::SetRelay(slot, "R_BLF_DLF",   false);
				UTL_SYSTEMDIAG::SetRelay(slot, "VHS_BHS_N",   false);
				UTL_SYSTEMDIAG::SetRelay(slot, "O_VLS_BLS_N", false);

				g_pmu->gate_off(slot, CAL_CHAN);
//				g_pmu->open_relay_cal_bus(slot, CAL_CHAN);

				// Disconnect DMM
#               if (USE_NEW_CONNECT_DVM)
				if (!sim_mode)
				{
                	g_dcv_meter->DisconnectDVM(slot);
				}
#               else    // USE_NEW_CONNECT_DVM
				UTL_SYSTEMDIAG::SetRelay(slot, "O_BHF_DHF_N", false);
				UTL_SYSTEMDIAG::SetRelay(slot, "O_BLF_DLF_N", false);
#               endif    // USE_NEW_CONNECT_DVM

				reg.setRegisterBus( regBus );
				hwc.usDelay() |= reg.getTag(500).get();
				hwc.usDelay().wait();  // wait for delay to complete
			}

			{
                		sprintf(comment, "Verify PMU voltage measurement");
				if (mode == PMU_LEVEL_CHECK)
				{
					dlog->DLog(test_id, slot, CAL_CHAN, reading, check_point[point], 
							check_point[point] - (::fabs(check_point[point]) * gain_err_nocal + offset_err_nocal),
							check_point[point] + (::fabs(check_point[point]) * gain_err_nocal + offset_err_nocal),
							DLOG_SCALE_NONE, DLOG_UNIT_VOLT, comment);
					test_id += AUTO_INCREMENT;
				}
				else if (mode == PMU_CALIBRATE)
				{
					dlog->DLog(calMeasTestId, slot, CAL_CHAN, reading, check_point[point], 
							check_point[point] - (::fabs(check_point[point]) * gain_err_nocal + offset_err_nocal),
							check_point[point] + (::fabs(check_point[point]) * gain_err_nocal + offset_err_nocal),
							DLOG_SCALE_NONE, DLOG_UNIT_VOLT, comment);
					if (check_point[point] != 0.0)
					{
                				calMeasTestId += AUTO_INCREMENT;
                				sprintf(comment, "Verify DMM voltage measurement");
						dlog->DLog(calMeasTestId, slot, CAL_CHAN, temp, check_point[point], 
								check_point[point] - (::fabs(check_point[point]) * gain_err_nocal + offset_err_nocal),
								check_point[point] + (::fabs(check_point[point]) * gain_err_nocal + offset_err_nocal),
								DLOG_SCALE_NONE, DLOG_UNIT_VOLT, comment);
					}
					calMeasTestId += AUTO_INCREMENT;
				}
				else
				{
					dlog->DLog(test_id, slot, CAL_CHAN, reading, check_point[point], 
							check_point[point] - (::fabs(check_point[point]) * gain_err_cal + offset_err_cal),
							check_point[point] + (::fabs(check_point[point]) * gain_err_cal + offset_err_cal),
							DLOG_SCALE_NONE, DLOG_UNIT_VOLT, comment);

					if (check_point[point] != 0.0)
					{
                				test_id += AUTO_INCREMENT;
                				sprintf(comment, "Verify DMM voltage measurement");
						dlog->DLog(test_id, slot, CAL_CHAN, temp, check_point[point], 
								check_point[point] - (::fabs(check_point[point]) * vs_gain_err_cal + vs_offset_err_cal),
								check_point[point] + (::fabs(check_point[point]) * vs_gain_err_cal + vs_offset_err_cal),
								DLOG_SCALE_NONE, DLOG_UNIT_VOLT, comment);
                				test_id += AUTO_INCREMENT;
                				sprintf(comment, "Verify (PMU_Measurement - DMM_Measurement)");
						dlog->DLog(test_id, slot, CAL_CHAN, reading-temp, 0.0, 
								-(::fabs(check_point[point]) * meter_gain_err_cal + meter_offset_err_cal),
								 (::fabs(check_point[point]) * meter_gain_err_cal + meter_offset_err_cal),
								DLOG_SCALE_NONE, DLOG_UNIT_VOLT, comment);
					}
					test_id += AUTO_INCREMENT;
				}
				
			}
		}

		g_pmu->gate_off(slot, CAL_CHAN);
		g_pmu->open_relay_cal_bus(slot, CAL_CHAN);
		reg.setRegisterBus( regBus );
		hwc.usDelay() |= reg.getTag(500).get();
		hwc.usDelay().wait();  // wait for delay to complete

		if (mode == PMU_CALIBRATE)
		{
            if (m_reading[1] == m_reading[0])
            {
                // It should be simulation mode.
                gain[bucket] = 1.0;
            }
            else
            {
#				if (!REVERSE_GAIN)
			    gain[bucket] = (d_reading[1] - d_reading[0]) / (m_reading[1] - m_reading[0]);
#				else
			    gain[bucket] = (m_reading[1] - m_reading[0]) / (d_reading[1] - d_reading[0]);
#				endif
            }

			sprintf(comment, "Gain of measure voltage");
			bucket_result &= dlog->DLog(test_id, slot, CAL_CHAN, gain[bucket], expected_gain, 
								lo_gain_limit, hi_gain_limit,
								DLOG_SCALE_NONE, DLOG_UNIT_NONE, comment);
            test_id += AUTO_INCREMENT;

			sprintf(comment, "Offset of measure voltage");
			bucket_result &= dlog->DLog(test_id, slot, CAL_CHAN, offset[bucket], expected_offset, 
								lo_offset_limit, hi_offset_limit,
								DLOG_SCALE_NONE, DLOG_UNIT_VOLT, comment);
            test_id += AUTO_INCREMENT;
		}

		// Clean up the connections before leaving the instrument
		UTL_SYSTEM::DisconnectAll();

        // Initialize PMU
        g_pmu->init(slot);

		if (mode == PMU_CALIBRATE)
        {
			if (bucket_result)
			{
           		cal_data_ptr->GetFullList()->m_measureV.setGain(gain[bucket]);
           		cal_data_ptr->GetFullList()->m_measureV.setOffset(offset[bucket]);
			}
        	cal_data_ptr->SetXML(slot);
        	cal_data_ptr->saveFile(slot);
        }

        UTL_SYSTEMDIAG::InitDCSubSystem(slot);

	}

} // end ThMeasureVoltageCalVrf::DoTest

