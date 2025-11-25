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
//* Module:  VThctlForceVoltageCal.cxx
//*
//* Purpose: Calibrate and verify force voltage of VTHCTL
//*
//* History:
//*          03/08/2016 - Created.
//*
//*************************************************************************************
#include <math.h>
#include "VThctlForceVoltageCal.h"
#include "XDB/Phoenix/derived/registers/PHX_VTAP.h"
#include "SYSTEMDiag.h"
#include "DcvMeter.h"                   // for g_dcv_meter
#include "DcvPmu.h"                     // for g_pmu
#include "dev/ThctlBoardCalData.h"
#include "TestIDRegistry.h"			// for localRegistry[]
#include <cmath>
#include "testerbus/hwaccess/HWContext.h"
#include "testerbus/manager/InstrumentTable.h"
#include "instrument_generic/generic/Instrument.h"
#include "DCVDatalog/diagSummary.hxx"                           // for setSlotState

#define USE_NEW_CONNECT_DVM     1       // This constant will be here temporarily.
#define REVERSE_GAIN			1
#define	NEG_OFFSET				1
#define	MULTIPLY_GAIN			0
#define ADC_DAC_BUSY_CHECK      1
#define FIRST_VTREF_SLOT     31
#define SECOND_VTREF_SLOT     63

//*******************************************************************************
//*                          Measurement checking table
//*******************************************************************************
//* Original limits
//*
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

const StringS 	CalGainLimits		= "ForceVoltageCalGainLimit";
const StringS 	CalOffsetLimits		= "ForceVoltageCalOffsetLimit";
const StringS 	VrfLimits			= "ForceVoltageVrfLimit";
const StringS 	ChkLimits			= "ForceVoltageChkLimit";

static FloatS	expected_gain;
static FloatS	lo_gain_limit;
static FloatS	hi_gain_limit; 
static FloatS	expected_offset;
static FloatS	lo_offset_limit;
static FloatS	hi_offset_limit;
static FloatS	expected_val;
static FloatS	lo_limit;
static FloatS	hi_limit;

class ThForceVoltageCalVrf
{
	public:
	ThForceVoltageCalVrf() {};
	~ThForceVoltageCalVrf() {};
	void  DoTest(RunMode mode, unsigned thc_map); 
};

//**********************************************************************************
//*
//**********************************************************************************
void
ThForceVoltageCalTask::DCVTaskExecute()        // Used to execute a Task
{
	unsigned int	map = 0;

	std::unique_ptr<ThForceVoltageCalVrf> run_test(new ThForceVoltageCalVrf);

	GetTaskLimits (CalGainLimits, expected_gain, lo_gain_limit, hi_gain_limit, 
					1.0, 0.99, 1.01);
	GetTaskLimits (CalOffsetLimits, expected_offset, lo_offset_limit,
						hi_offset_limit, 0.0, -0.010, 0.010);

	//Get all pins that match the Hardware Type Attribute in Task Description
	const utl_IPinML taskConfiguredIPinML = GetTaskConfiguredPins();

	SetSlotsToTest(taskConfiguredIPinML);  //Get slots to test from input pins.

	for (int slot = 0; slot < MAX_PHX_SLOTS; slot++)
	{
		if (!TestSlot(slot)) continue;

		if (slot == FIRST_VTREF_SLOT) 		map |= 0x0001;
		else if (slot == SECOND_VTREF_SLOT) 		map |= 0x0100;
	}

	run_test->DoTest(PMU_CALIBRATE, map); 

} // end ThForceVoltageCalTask::DCVTaskExecute()

//**********************************************************************************
//*
//**********************************************************************************
void
ThForceVoltageVrfTask::DCVTaskExecute()        // Used to execute a Task
{
	unsigned int	map = 0;

	std::unique_ptr<ThForceVoltageCalVrf> run_test(new ThForceVoltageCalVrf);

	GetTaskLimits (VrfLimits, expected_val, lo_limit, hi_limit, 
						0.0, -0.001, 0.001);

	//Get all pins that match the Hardware Type Attribute in Task Description
	const utl_IPinML taskConfiguredIPinML = GetTaskConfiguredPins();

	SetSlotsToTest(taskConfiguredIPinML);  //Get slots to test from input pins.

	for (int slot = 0; slot < MAX_PHX_SLOTS; slot++)
	{
		if (!TestSlot(slot)) continue;

		if (slot == FIRST_VTREF_SLOT) 		map |= 0x0001;
		else if (slot == SECOND_VTREF_SLOT) 		map |= 0x0100;
	}

	run_test->DoTest(PMU_VERIFY, map); 

} // end ThForceVoltageVrfTask::DCVTaskExecute
    
//**********************************************************************************
//*
//**********************************************************************************
void
ThForceVoltageChkTask::DCVTaskExecute()        // Used to execute a Task
{
	unsigned int	map = 0;

	std::unique_ptr<ThForceVoltageCalVrf> run_test(new ThForceVoltageCalVrf);

	GetTaskLimits (ChkLimits, expected_val, lo_limit, hi_limit, 
						0.0, -0.001, 0.001);

	//Get all pins that match the Hardware Type Attribute in Task Description
	const utl_IPinML taskConfiguredIPinML = GetTaskConfiguredPins();

	SetSlotsToTest(taskConfiguredIPinML);  //Get slots to test from input pins.

	for (int slot = 0; slot < MAX_PHX_SLOTS; slot++)
	{
		if (!TestSlot(slot)) continue;

		if (slot == FIRST_VTREF_SLOT) 		map |= 0x0001;
		else if (slot == SECOND_VTREF_SLOT) 		map |= 0x0100;
	}

	run_test->DoTest(PMU_LEVEL_CHECK, map); 

} // end ThForceVoltageChkTask::DCVTaskExecute
    
//**********************************************************************************
//*
//**********************************************************************************
void
ThForceVoltageCalVrf::DoTest(RunMode mode, unsigned int thc_map) 
{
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

    ThctlBoardCalData * cal_data_ptr;

	Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
	Core::Register &reg(hwc.getRegister());

	sim_mode = UTL_SYSTEMDIAG::IsSimulationMode();
	
	std::unique_ptr<GenericDlog> dlog(new GenericDlog);
	dlog->useRegistry(localRegistry);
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
    dlog->DLogTestTitle(test_name);

	// Initialize DC subsystems
    if ((thc_map & 0x0001) != 0) UTL_SYSTEMDIAG::InitDCSubSystem(FIRST_VTREF_SLOT);
    if ((thc_map & 0x0100) != 0) UTL_SYSTEMDIAG::InitDCSubSystem(SECOND_VTREF_SLOT);

	for (int bucket = 0; bucket < MAX_BUCKET; bucket++)
	{
		unsigned int	        slot;

        bucket_result   = true;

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
    
        test_id = 0;

        // Check the external meter existance.
		dmm_exist = 1;
			//For the checkers do not use the meter
			if (mode == PMU_LEVEL_CHECK)
				dmm_exist = -1;
      else
        {
		if (!sim_mode)
		{
        	dmm_exist = g_dcv_meter->DVMPresent(slot, true, 0);
		}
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
					g_dcv_meter->set_meter_config(DcvMeter::DCVM_VOLTS_DC,
							DcvMeter::DCVM_10_V, DcvMeter::DCVM_FAST_RATE, 0.00001);
				}
				else {
					// VRF_PNTS are +16V to -16V
					// Set meter for 6.5 digit (112.345) fast (10 PLC) Voltage
					// measurements on the 100V range (up to 120V)
					g_dcv_meter->set_meter_config(DcvMeter::DCVM_VOLTS_DC,
							DcvMeter::DCVM_100_V, DcvMeter::DCVM_FAST_RATE, 0.0001);
				}
			}
        }
        else
        if (dmm_exist == -1)
        {
            if (mode != PMU_LEVEL_CHECK)
            {
                dlog->DLogFailMessage(slot, chan, test_id + 12, "Force voltage", " Rear terminals of DMM must be connected.");
                return;
            }
        }
        else
        {
            if (mode != PMU_LEVEL_CHECK)
            {
                dlog->DLogFailMessage(slot, chan, test_id + 12, "Force voltage", " DMM is required to be connected.");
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
            if ((cal_data_ptr = static_cast<ThctlBoardCalData *>(UTL_SYSTEMDIAG::GetCalObject(slot, isCalibration))) == 0)
            {
                dlog->DLogFailMessage(slot, chan, test_id + 12, "Force voltage ", 
                                            "Failed to access CAL data object.");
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
                dlog->DLogFailMessage(slot, chan, test_id + 13, "Force voltage ", 
                                            "Thctl is not yet calibrated");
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
        g_pmu->init(slot);  // SPR 131179:  moved init here, because it now requires slot as arg.

        if (dmm_exist != 1)
        {
            g_pmu->set_measure_mode_voltage(slot, chan, 10.0);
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
            	g_dcv_meter->ConnectDVMVoltage(slot, false);
			}

#           else    // USE_NEW_CONNECT_DVM
		    UTL_SYSTEMDIAG::SetRelay(slot, "O_BHF_DHF_N", true);
		    UTL_SYSTEMDIAG::SetRelay(slot, "O_BLF_DLF_N", true);
#           endif   // USE_NEW_CONNECT_DVM

		    reg.setRegisterBus( regBus );
		    hwc.usDelay() |= reg.getTag(500).get();
		    hwc.usDelay().wait();  // wait for delay to complete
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

			g_pmu->force(slot, chan, voltage_force, force_range, 10.0e-3, 10.0e-3, DcvPmu::ForceVoltage);
		    UTL_SYSTEMDIAG::SetVoltageForceConfig(slot, voltage_force, force_range);
			g_pmu->close_relay_cal_bus(slot, chan);
			reg.setRegisterBus( regBus );
			hwc.usDelay() |= reg.getTag(500).get();
			hwc.usDelay().wait();  // wait for delay to complete

			g_pmu->gate_on(slot, chan);

#           if (ADC_DAC_BUSY_CHECK)
            //*********************************************************************************
            //* Check busy bit to confirm the force is set right
            //*********************************************************************************
            reg_data = UTL_SYSTEMDIAG::ReadRegister(TH_CSR,  slot, 2, 0);
            if (reg_data & TH_CSR_BSY2)
            {
                dlog->DLogFailMessage(slot, chan, test_id + 13, "Force voltage ", 
                                    "DAC busy bit stays on when force is set.");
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
			    	g_pmu->force(slot, chan, voltage_force, force_range, 10.0e-3, 10.0e-3, DcvPmu::ForceVoltage);
			    	g_pmu->gate_on(slot, chan);
#                   if (ADC_DAC_BUSY_CHECK)
                    //*********************************************************************************
                    //* Check busy bit to confirm the force is set right
                    //*********************************************************************************
                    reg_data = UTL_SYSTEMDIAG::ReadRegister(TH_CSR,  slot, 2, 0);
                    if (reg_data & TH_CSR_BSY2)
                    {
                        dlog->DLogFailMessage(slot, chan, test_id + 14, "Force voltage ", 
                                        "DAC busy bit stays on when force is set.");
                    }
#                   endif
            	}

            	// When the PMU spec. is changed, 100 uS waiting period is required.
    	    	reg.setRegisterBus( regBus );
    	    	hwc.usDelay() |= reg.getTag(100).get();
    	    	hwc.usDelay().wait();  // wait for delay to complete

            	if (dmm_exist == 1)
            	{
					if (!sim_mode)
					{
			    		g_dcv_meter->stable_meter_reading(reading2, 1.0e-6, DcvMeter::DCVM_RELATIVE, voltage_force);
					}
					else
					{
						reading2 = voltage_force;
					}
            	}
            	else
            	{
                	g_pmu->measure_average(slot, chan, SAMPLE_COUNT, 0.0, &reading2);
#                   if (ADC_DAC_BUSY_CHECK)
                    //*********************************************************************************
                    //* Check busy bit to confirm the measurement is valid
                    //*********************************************************************************
                    reg_data = UTL_SYSTEMDIAG::ReadRegister(TH_CSR,  slot, 2, 0);
                    if (reg_data & TH_CSR_BSY1)
                    {
                        dlog->DLogFailMessage(slot, chan, test_id + 15, "Force voltage", 
                                        "DAC busy bit stays on when measurement is taken.");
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
						dlog->DLog(test_id, slot, chan, reading2, voltage_force, 
										voltage_force - (::fabs(voltage_force) * gain_err_uncal + offset_err_uncal),
										voltage_force + (::fabs(voltage_force) * gain_err_uncal + offset_err_uncal),
										DLOG_SCALE_NONE, DLOG_UNIT_VOLT, comment1);
					}
					else
					{
						dlog->DLog(test_id + 10, slot, chan, reading2, voltage_force, 
										voltage_force - (::fabs(voltage_force) * (gain_err_uncal + gain_err_vmeter) +
										(offset_err_uncal + offset_err_vmeter)),
										voltage_force + (::fabs(voltage_force) * (gain_err_uncal + gain_err_vmeter) +
										(offset_err_uncal + offset_err_vmeter)),
										DLOG_SCALE_NONE, DLOG_UNIT_VOLT, comment1);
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
						bucket_result &= dlog->DLog(test_id, slot, chan, reading2, voltage_force, 
										voltage_force - (::fabs(voltage_force) * gain_err_uncal + offset_err_uncal),
										voltage_force + (::fabs(voltage_force) * gain_err_uncal + offset_err_uncal),
										DLOG_SCALE_NONE, DLOG_UNIT_VOLT, comment1);
					}
					else
					{
						dlog->DLog(test_id, slot, chan, reading2, voltage_force, 
										voltage_force - (::fabs(voltage_force) * gain_err_cal + offset_err_cal),
										voltage_force + (::fabs(voltage_force) * gain_err_cal + offset_err_cal),
										DLOG_SCALE_NONE, DLOG_UNIT_VOLT, comment1);
					}
				}

               	test_id += AUTO_INCREMENT;
			}
	
			g_pmu->gate_off(slot, chan);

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
		    		bucket_result &= dlog->DLog(test_id, slot, chan, gain_p[bucket], expected_gain,
									lo_gain_limit, hi_gain_limit,
									DLOG_SCALE_NONE, DLOG_UNIT_NONE, comment1);
            		test_id += AUTO_INCREMENT;

					bucket_result &= dlog->DLog(test_id, slot, chan, offset_p[bucket], 
                                    expected_offset, lo_offset_limit, hi_offset_limit,
									DLOG_SCALE_NONE, DLOG_UNIT_VOLT, comment2);
            		test_id += AUTO_INCREMENT;

				}
				else
				{
					sprintf(comment1, "Gain of negative voltage");
					sprintf(comment2, "Offset of negative voltage");
		    		bucket_result &= dlog->DLog(test_id, slot, chan, gain_n[bucket], expected_gain,
									lo_gain_limit, hi_gain_limit,
									DLOG_SCALE_NONE, DLOG_UNIT_NONE, comment1);
            		test_id += AUTO_INCREMENT;

					bucket_result &= dlog->DLog(test_id, slot, chan, offset_n[bucket],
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
            	g_dcv_meter->DisconnectDVM(slot);
			}
#           else    // USE_NEW_CONNECT_DVM
		    UTL_SYSTEMDIAG::SetRelay(slot, "O_BHF_DHF_N", false);
		    UTL_SYSTEMDIAG::SetRelay(slot, "O_BLF_DLF_N", false);
#           endif    // USE_NEW_CONNECT_DVM

		    reg.setRegisterBus( regBus );
		    hwc.usDelay() |= reg.getTag(500).get();
		    hwc.usDelay().wait();  // wait for delay to complete
        }

		// How do I check whether the gain and offset are legal value?
		// The resultion of DAC is needed to verify gain and offset are within the range.
		// Once the gain and offset are checkable, the datalogger will be generated.
		// How do I save the data in the file? 

		// Clean up the connections before leaving the instrument
		UTL_SYSTEM::DisconnectAll();

		g_pmu->init(slot);

		if (mode == PMU_CALIBRATE)
        {
			if (bucket_result)
			{
				cal_data_ptr->GetFullList()->m_forceV.setGain(positive, gain_p[bucket]);
				cal_data_ptr->GetFullList()->m_forceV.setOffset(positive, offset_p[bucket]);
				cal_data_ptr->GetFullList()->m_forceV.setGain(negative, gain_n[bucket]);
				cal_data_ptr->GetFullList()->m_forceV.setOffset(negative, offset_n[bucket]);
			}
			cal_data_ptr->SetXML(slot);
			cal_data_ptr->saveFile(slot);

        }

        UTL_SYSTEMDIAG::InitDCSubSystem(slot);
	}

} // end ThForceVoltageCalVrf::DoTest

