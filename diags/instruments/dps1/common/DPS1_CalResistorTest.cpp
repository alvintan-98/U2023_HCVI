/*************************************************************************\
* (c) Copyright 2015-2017, LTX-Credence Corporation
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in
*   writing by LTX-Credence, you have no license to use or exploit this
*   program, and all use, disclosure, and/or reproduction is prohibited
*   unless authorized in writing by an officer of LTX-Credence.
*   All Rights Reserved.
\*************************************************************************/

//////////////////////////////////////////////////////////////////////////
//
// Module: DPS1_CalResistorTest.cpp
//
// Purpose: Check the cal resistors
//
// History:
//  11/13/2015 Cheng-Wei Lee
//      Created
//  09/11/2017 Glenn Schuman
//      Fixed SPR 169349 - DxV environment requires usage of DMM SLOW measure rate for 100 Ohm measure range to get good Cpk results 
//
//////////////////////////////////////////////////////////////////////////
#include "DPS1_CalResistorTest.h"                               // Class definition (must be first #include)
#include "UDSDiagSupport.h"                                     // DiagSupportLib::GetTaskLimits
#include "dev/PinGroupFilter.h"                                 // PinGroupFilter
#include "core/testerbus/manager/InstrumentTable.h"             // for InstrumentTable
#include "core/testerbus/manager/TesterBusIf.h"                 // TesterBusIf
#include "core/testerbus/manager/ThreadInfo.h"
#include "genericDlog.h"                                        // for GenericDlog::
#include "instruments/dps1/check/DPS1_Check_TestID_Registry.h"
#include "instruments/dps1/common/DPS1_Cal_Vrf_TestID_Registry.h"
#include "../common/DPS1_DiagUtil.h"
#include "libdiags/thctl_DcvPmu/thctl_DcvPmu.h"
#include "config/phx_dps1/DPS1CalData.h"
#include "../common/DPS1_CalSupport.h"

#include "dev/UTLPropertyManager.h"

#include "config/rack_hp34401/DMMGlobals.h"
#include "dmm/diag/DMMDiag.h"

#include "DcvMeter.h"                   // for g_dcv_meter

#define	DISPLAY_EXECUTION_TIME		0
#if (DISPLAY_EXECUTION_TIME)
#include "cosmlib/numeric/EngValue.h"   	// for Cosmos::SecondsValue
#endif


using namespace LTXC;
using namespace LTXC::PHX_DPS1::SEG0::CPIN;
using namespace PHX_DPS1::SEG1::HHOG;
using namespace DCV;
using namespace LTXC::DCVAPI;
using namespace UTL;

static const int	SAMPLE_COUNT			= 100;
static const double	MEASURE_DELAY			= 2.0e-3;

static const int	FIRST_THCTL_SLOT		= 30;
static const int	SECOND_THCTL_SLOT		= 62;

static const int	MAX_COUNT_CAL_RESISTOR	= 8;					// Number of val resistor
static const int	HIGH_CURRENT_RESISTOR	= 3;					// High current cal resistor start index

// Those switched on cal support page can not be used higher than 100 mA.
// The value of (I * R) can not be over 4.0, that is the limitation of THCTL.
static const double	CURRENT_FORCE_1[MAX_COUNT_CAL_RESISTOR]		= 	{10.0e-6,  100.0e-6,  1.0e-3,   10.0e-3,  30.0e-3,  100.0e-3, 100.0e-3,  100.0e-3 };
static const double	CURRENT_FORCE_0[MAX_COUNT_CAL_RESISTOR]		= 	{2.0e-6,   20.0e-6,   200.0e-6, 2.0e-3,   2.0e-3,   2.0e-3,   20.0e-3,   20.0e-3  };
static const double	CURRENT_RANGE[MAX_COUNT_CAL_RESISTOR]		= 	{10.0e-6,  100.0e-6,  1.0e-3,   10.0e-3,  100.0e-3, 100.0e-3, 100.0e-3,  100.0e-3 };
static const int	CURRENT_RANGE_IDX[MAX_COUNT_CAL_RESISTOR]	=	{0,        1,         2,        3,        4,        4,        4,         4        };
static const double	DEFAULT_RESISTANCE[MAX_COUNT_CAL_RESISTOR]	=	{300.0e3,  30.0e3,    3.0e3,    300.0,    30.0,     3.0,      0.1875,    0.2      };
static const double DMM_MEASURE_V_RANGE_THC[MAX_COUNT_CAL_RESISTOR]	=	{1.0,      1.0,       1.0,      1.0,      1.0,      1.0,      0.1,       0.1      };
static const double DMM_MEASURE_V_RANGE_DPS[MAX_COUNT_CAL_RESISTOR]	=	{10.0,     10.0,      10.0,     10.0,     1.0,      1.0,      0.1,       0.1      };
static const double DMM_MEASURE_V_LSB[MAX_COUNT_CAL_RESISTOR]		= 	{1.0e-4,   1.0e-4,    1.0e-4,   1.0e-4,   1.0e-5,   1.0e-5,   1.0e-5,    1.0e-5   };

static double		real_force_1[MAX_COUNT_CAL_RESISTOR]		= {0.0};

const DPS1DcvUtil::DPS1ToCalResistorConnections RESISTOR_CONNECT[MAX_COUNT_CAL_RESISTOR] =
					{
						DPS1DcvUtil::CAL_RESISTOR_300K_CONNECT,
						DPS1DcvUtil::CAL_RESISTOR_30K_CONNECT,
						DPS1DcvUtil::CAL_RESISTOR_3K_CONNECT,
						DPS1DcvUtil::CAL_RESISTOR_300_CONNECT,
						DPS1DcvUtil::CAL_RESISTOR_30_CONNECT,
						DPS1DcvUtil::CAL_RESISTOR_3_CONNECT,
						DPS1DcvUtil::CAL_RESISTOR_0P1875_CONNECT,
						DPS1DcvUtil::CAL_RESISTOR_0P2_CONNECT,
					};

static bool ConnectCalResistorToCalBus(
	const utl_IPinML				&iPins,
	DPS1DcvUtil::DPS1ToCalResistorConnections	state
)
{

	if (state == DPS1DcvUtil::CAL_RESISTOR_DISCONNECT_ALL)
	{
		// Open all the connections
		DPS1DcvUtil::setupCalSupportSwitches(iPins, 
					CAL_SWITCH_LOW_DISCONNECT_ALL |
					CAL_SWITCH_HIGH_DISCONNECT_ALL
											);
	}
	else
	{
		
		switch (state)
		{
			case DPS1DcvUtil::CAL_RESISTOR_300K_CONNECT:
				DPS1DcvUtil::setupCalSupportSwitches(iPins, 
						CAL_FH_TO_LC_CAL_FH_CONNECT 	|	// Connect U010 CAL_SW4 to low current cal resistor (FH)
						CAL_SH_TO_LC_CAL_HS_CONNECT	|
						CAL_SL_TO_LC_CAL_LS_CONNECT	|
						GND_TO_20UA_LD_CONNECT			// Connect U012 CAL_SW25 to ground (calfl) for 300K Ohm resistor
										);
				break;
			case DPS1DcvUtil::CAL_RESISTOR_30K_CONNECT:
				DPS1DcvUtil::setupCalSupportSwitches(iPins, 
						CAL_FH_TO_LC_CAL_FH_CONNECT 	|	// Connect U010 CAL_SW4 to low current cal resistor (FH)
						CAL_SH_TO_LC_CAL_HS_CONNECT	|
						CAL_SL_TO_LC_CAL_LS_CONNECT	|
						P5V0_TO_200UA_LD_CONNECT		// Connect to ground
										);
				break;
			case DPS1DcvUtil::CAL_RESISTOR_3K_CONNECT:
				DPS1DcvUtil::setupCalSupportSwitches(iPins, 
						CAL_FH_TO_LC_CAL_FH_CONNECT 	|	// Connect U010 CAL_SW4 to low current cal resistor (FH) asawaya_U5.1.X_162692
						CAL_SH_TO_LC_CAL_HS_CONNECT	|
						CAL_SL_TO_LC_CAL_LS_CONNECT	|
						P5V0_TO_2MA_LD_CONNECT			// Connect to ground
										);
				break;
			case DPS1DcvUtil::CAL_RESISTOR_300_CONNECT:
				DPS1DcvUtil::setupCalSupportSwitches(iPins, 
						CAL_FH_TO_HC_CAL_FH_CONNECT 	|	// Connect U010 CAL_SW3, CAL_SW7, CAL_SW8 and U020 CAL_SW26 to high current cal resistor (FH)
						CAL_SH_TO_HC_CAL_HS_CONNECT	|
						CAL_SL_TO_HC_CAL_LS_CONNECT	|
						P5V0_TO_20MA_FET_ON_CONNECT
										);
				break;
			case DPS1DcvUtil::CAL_RESISTOR_30_CONNECT:
				DPS1DcvUtil::setupCalSupportSwitches(iPins, 
						CAL_FH_TO_HC_CAL_FH_CONNECT 	|	// Connect U010 CAL_SW3, CAL_SW7, CAL_SW8 and U020 CAL_SW26 to high current cal resistor (FH)
						CAL_SH_TO_HC_CAL_HS_CONNECT	|
						CAL_SL_TO_HC_CAL_LS_CONNECT	|
						P5V0_TO_200MA_FET_ON_CONNECT
										);
				break;
			case DPS1DcvUtil::CAL_RESISTOR_3_CONNECT:
				DPS1DcvUtil::setupCalSupportSwitches(iPins, 
						CAL_FH_TO_HC_CAL_FH_CONNECT 	|	// Connect U010 CAL_SW3, CAL_SW7, CAL_SW8 and U020 CAL_SW26 to high current cal resistor (FH)
						CAL_SH_TO_2A_CAL_HS_CONNECT	|
						CAL_SL_TO_2A_CAL_LS_CONNECT	|
						P5V0_TO_2A_FET_ON_CONNECT
										);
				break;
			case DPS1DcvUtil::CAL_RESISTOR_0P2_CONNECT:
				DPS1DcvUtil::setupCalSupportSwitches(iPins, 
						CAL_FH_TO_HC_CAL_FH_CONNECT 	|	// Connect U010 CAL_SW3, CAL_SW7, CAL_SW8 and U020 CAL_SW26 to high current cal resistor (FH)
						CAL_SH_TO_8A_CAL_HS_CONNECT	|
						CAL_SL_TO_8A_CAL_LS_CONNECT	|
						P5V0_TO_8A_FET_ON_CONNECT
										);
				break;
			case DPS1DcvUtil::CAL_RESISTOR_0P1875_CONNECT:
			DPS1DcvUtil::setupCalSupportSwitches(iPins, 
						CAL_FH_TO_HC_CAL_FH_CONNECT 	|	// Connect U010 CAL_SW3, CAL_SW7, CAL_SW8 and U020 CAL_SW26 to high current cal resistor (FH)
						// CAL_SH_TO_2A_CAL_HS_CONNECT	|
						// CAL_SL_TO_2A_CAL_LS_CONNECT	|
						CAL_SH_TO_8A_CAL_HS_CONNECT	|
						CAL_SL_TO_8A_CAL_LS_CONNECT	|
						P5V0_TO_2A_FET_ON_CONNECT	|
						P5V0_TO_8A_FET_ON_CONNECT
										);
				break;
		}
	}

	return true;
}

static void connectChannelToCalBus(const utl_IPinML &ipins, int connect)
{
	// Translate utl_IPinML to Core::Resource
	const Core::Resource rsrc(ipins.GetFilteredTesterBusResource());

	// Define HWContext and register once, before writing to registers.
	Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
	Core::Register  &reg(hwc.getRegister());

	// Loop through all selected channels, one slot / segment at a time.
	for (Core::SegmentRsrcIter sItr(rsrc); !sItr.atEnd(); ++sItr) {
		reg.setResource( *sItr );
		unsigned data1 = CAL_CONNECT_EN_WE;
		unsigned data2 = DPS_CTRL_OUTPUT_CONNECT_WE;

		if (connect)
		{
			data1 |= (connect << CAL_CONNECT_EN_OFFSET);
		}
		else
		{
			data2 |= (connect << DPS_CTRL_OUTPUT_CONNECT_OFFSET);
		}
		reg.write(CAL_CONNECT, data1);
		reg.write(DPS_CTRL,    data2);
	}  // for sItr
}


static void connectDmmMvRelay(int slot, bool connect)
{
		UTL_SYSTEMDIAG::SetRelay(slot, "O_BLS_DLF_N", connect);
		UTL_SYSTEMDIAG::SetRelay(slot, "O_BHS_DHF_N", connect);
		UTL_SYSTEMDIAG::SetRelay(slot, "R_BLF_GND", connect);
}


static void connectDMM(int slot, bool connect)
{
		UTL_SYSTEMDIAG::SetRelay(slot, "R_BHG_DHG",   connect);
		UTL_SYSTEMDIAG::SetRelay(slot, "R_BHF_DHF",   connect);
		UTL_SYSTEMDIAG::SetRelay(slot, "R_BLF_DLF",   connect);
		UTL_SYSTEMDIAG::SetRelay(slot, "O_BHS_DHS_N", connect);
		UTL_SYSTEMDIAG::SetRelay(slot, "O_BLS_DLS_N", connect);
}

static void connectVMeter(int slot, bool connect)
{
		UTL_SYSTEMDIAG::SetRelay(slot, "O_MLF_BLF_N",   connect);
		UTL_SYSTEMDIAG::SetRelay(slot, "O_MHF_BHF_N",   connect);
}

LTXC::DCVAPI::DiagStatus DPS1_CalResistorCCV::Execute(const utl_IPinML& iPins)
{
	int		test_id(0);
	bool		status(true);
	bool		isCal(false);
	bool		isVrf(false);
	double		expect(0.0);
	double		loLimit(0.0);
	double		hiLimit(0.0);

#	if (DISPLAY_EXECUTION_TIME)
	Cosmos::CpuTickTime	exec_time;
#	endif

	const Core::Resource groupRsrc(iPins.GetFilteredTesterBusResource());

	bool is_sim = LTXC::Core::TesterBusIf().isSimMode();

	DCVAPI::DiagSupportAPI::GetCharParameter("Verbose",	verbose);

	// Define HWContext and register once, before writing to registers.
	Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
	Core::Register &reg(hwc.getRegister());

	int checkerMode = 0;
	DiagSupportLib::GetTaskParameter("CCV_MODE", checkerMode, 1); 

	switch (checkerMode) {
	case 1:
		GenericDlog::useRegistry(DPS1_ck_Registry);
		DiagSupportLib::GetTaskLimits("checkerLimits", expect, loLimit, hiLimit, 0.0, 0.0, 0.0);
		break;
	case 2:
		GenericDlog::useRegistry(DPS1_cal_vrf_Registry);
		DiagSupportLib::GetTaskLimits("calLimits",     expect, loLimit, hiLimit, 0.0, 0.0, 0.0);
		isCal = true;
		break;
	case 3:
		GenericDlog::useRegistry(DPS1_cal_vrf_Registry);
		DiagSupportLib::GetTaskLimits("verifyLimits",  expect, loLimit, hiLimit, 0.0, 0.0, 0.0);
		isVrf = true;;
		break;
	}

	GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());

   	PinGroupFilter filterOnePinPerSlot(iPins, MAX_RESOURCES_PER_BOARD_DPS1);	// Select any available channel on the slot
   	utl_IPinML onePinPerSlot(filterOnePinPerSlot.PinMLGroup());
	SlotIPinMLMap onePinPerSlotMap(filterOnePinPerSlot.SlotPinMLGroupMap());

	SlotIPinMLMap::iterator slotItr;
	for (slotItr = onePinPerSlotMap.begin(); slotItr!= onePinPerSlotMap.end(); slotItr++ )
	{
		int 		slot		= (*slotItr).first;
		utl_IPinML	slot_IPinML	= ((*slotItr).second);   
		PinML 		pin 		= UTL_GetPinMLFromPgid(slot_IPinML.GetPgid());
		int		thc_slot;

		VI.SetMeasureSamples(pin, SAMPLE_COUNT);
		VI.SetMeasureVRange(pin, 8.0);
		// VI.SetMeasureVRange(pin, 4.0);
		VI.SetMeasureDelay(pin, MEASURE_DELAY);
		VI.SetMeasureIRange(pin, 200e-3);
		VI.ForceV(pin, 0.0);

		DPS1DcvUtil::hdwWait(slot_IPinML, 1000);
		// hwc.usDelay().wait(reg.getTag(1000).get());

		if (slot <= FIRST_THCTL_SLOT)	thc_slot = FIRST_THCTL_SLOT;
		else				thc_slot = SECOND_THCTL_SLOT;

		Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));

		LTXC::DPS1::DPS1CalData &caldata(LTXC::DPS1::DPS1CalData::reference(instr->getInstrInfo(), Core::InstrCal::FIELD_CAL));

		// Core::RegisterBus &regBus(instr->getRegisterBusByIndex(/*segment*/1));
		// reg.setRegisterBus(regBus);

		double	measureI_0[MAX_COUNT_CAL_RESISTOR] 	= {0.0};
		double	measureI_1[MAX_COUNT_CAL_RESISTOR] 	= {0.0};
		double	real_resistance[MAX_COUNT_CAL_RESISTOR - 1] = {0.0};
		double	thc_resistors[5]			= {0.0};
		double  resistor_sim[5]    			= {  80000.0, 10000.0, 1000.0, 100.0, 10 };
		const double dmm_6digit_resolution[5]		= {
									/* 6.5 digits on the DCVM_100K_OHM range e.g. 100000.0 */ 0.1,
									/* 6.5 digits on the DCVM_10K_OHM  range e.g. 10000.00 */ 0.01,
									/* 6.5 digits on the DCVM_1K_OHM   range e.g. 1000.000 */ 0.001,
									/* 6.5 digits on the DCVM_100_OHM  range e.g. 100.0000 */ 0.0001,
									/* 6.5 digits on the DCVM_10_OHM   range e.g. 10.00000 */ 0.0001
								  };

		DcvMeter::Measure_Range	dmm_res_range[5] 	= {	DcvMeter::DCVM_100K_OHM,	DcvMeter::DCVM_10K_OHM,	
									DcvMeter::DCVM_1K_OHM,		DcvMeter::DCVM_100_OHM,	
									DcvMeter::DCVM_100_OHM
								  };
		// added dmm_meas_rate[] for SPR 169349
		DcvMeter::Measure_Rate dmm_meas_rate[5]		= {	DcvMeter::DCVM_FAST_RATE,	DcvMeter::DCVM_FAST_RATE,
									DcvMeter::DCVM_FAST_RATE,	DcvMeter::DCVM_SLOW_RATE,
									DcvMeter::DCVM_SLOW_RATE
								  };

		Core::Resource systemDmm(SYSTEM_METER_NAME);

		//**************************************************************
		// To find out the real THCTL current source outputs
		//**************************************************************
		if (isCal || isVrf)
		{
			SYSDiagRefResistorS ref_res_mux[6] = {	REF_RESISTOR_80_KOHM, 		REF_RESISTOR_10_KOHM,
								REF_RESISTOR_1_KOHM,		REF_RESISTOR_100_OHM,
								REF_RESISTOR_10_OHM,		REF_RESISTOR_HIZ
							 };

			// Find the installed system DMM and assign value to "dmmPin."
			if (systemDmm.empty())
			{
				COSMOS_THROW(Cosmos::RuntimeError, "No System meter detected",
							"Please properly connect the System meter (data bus and calbus connectors)");
			}

#			if (DISPLAY_EXECUTION_TIME)
			{
				double my_time(Cosmos::CpuTickTime().time(exec_time));
				std::cout<<" Test point 1: "<< Cosmos::SecondsValue(my_time)<<std::endl;
			}
#			endif

    			UTL_SYSTEMDIAG::InitDCSubSystem(thc_slot);

			g_pmu->init(thc_slot);

			// Disconnect all the instruments from the cal bus.
			// It may be redundent to do that for the calibration on every bucket, 
			// the following statement could move out of the for loop. Not so sure at this time.
			UTL_SYSTEM::DisconnectAll();

			//****************************************************************************
			//* Calibrate THCTL reference resistors
			//****************************************************************************
			// Connect all 4 relays to the THCTL cal resistors.
			UTL_SYSTEMDIAG::SetRelay(thc_slot, "R_RLF_BLF",	  true);
			UTL_SYSTEMDIAG::SetRelay(thc_slot, "R_RHF_BHF",   true);
			UTL_SYSTEMDIAG::SetRelay(thc_slot, "O_RHS_BHS_N", true);
			UTL_SYSTEMDIAG::SetRelay(thc_slot, "O_RLS_BLS_N", true);

            		// Connect to DVM with 4 wires
			UTL_SYSTEMDIAG::SetRelay(thc_slot, "O_BLS_DLS_N", true);
			UTL_SYSTEMDIAG::SetRelay(thc_slot, "R_BLF_DLF",   true);
			UTL_SYSTEMDIAG::SetRelay(thc_slot, "R_BHF_DHF",   true);
			UTL_SYSTEMDIAG::SetRelay(thc_slot, "O_BHS_DHS_N", true);

			DPS1DcvUtil::hdwWait(thc_slot, 500);
			// hwc.usDelay().wait(reg.getTag(500).get());

#			if (DISPLAY_EXECUTION_TIME)
			{
				double my_time(Cosmos::CpuTickTime().time(exec_time));
				std::cout<<" Test point 2: "<< Cosmos::SecondsValue(my_time)<<std::endl;
			}
#			endif

			for (int irange = 0; irange < 5; irange++)
			{
				bool	status;

				// Select the resisitor to cal
				UTL_SYSTEMDIAG::SetReferenceResistorMux(thc_slot, ref_res_mux[irange]);
			
				// Set meter for 6.5 digit (10 PLC) 4-wire Resistance measurement.
				if (!is_sim)
				{
					g_dcv_meter->set_meter_config( DcvMeter::DCVM_FOUR_RES, dmm_res_range[irange],
									dmm_meas_rate[irange], dmm_6digit_resolution[irange]);

#					if (DISPLAY_EXECUTION_TIME)
					{
						double my_time(Cosmos::CpuTickTime().time(exec_time));
						std::cout<<" Before resistance stable reading: "<< Cosmos::SecondsValue(my_time)<<std::endl;
					}
#					endif

					g_dcv_meter->stable_meter_reading(thc_resistors[irange], 1.0e-6,
							DcvMeter::DCVM_RELATIVE, resistor_sim[irange]);

#					if (DISPLAY_EXECUTION_TIME)
					{
						double my_time(Cosmos::CpuTickTime().time(exec_time));
						std::cout<<" After resistance stable reading: "<< Cosmos::SecondsValue(my_time)<<std::endl;
					}
#					endif
				}
				else
				{
					thc_resistors[irange] = resistor_sim[irange];
				}
			}

#			if (DISPLAY_EXECUTION_TIME)
			{
				double my_time(Cosmos::CpuTickTime().time(exec_time));
				std::cout<<" Test point 3: "<< Cosmos::SecondsValue(my_time)<<std::endl;
			}
#			endif

            		// Disconnect DVM
			UTL_SYSTEMDIAG::SetRelay(thc_slot, "O_BLS_DLS_N", false);
			UTL_SYSTEMDIAG::SetRelay(thc_slot, "R_BLF_DLF",   false);
			UTL_SYSTEMDIAG::SetRelay(thc_slot, "R_BHF_DHF",   false);
			UTL_SYSTEMDIAG::SetRelay(thc_slot, "O_BHS_DHS_N", false);

			UTL_SYSTEMDIAG::SetRelay(thc_slot, "R_RLF_BLF",   false);
			UTL_SYSTEMDIAG::SetRelay(thc_slot, "R_RHF_BHF",   false);
			UTL_SYSTEMDIAG::SetRelay(thc_slot, "O_RHS_BHS_N", false);
			UTL_SYSTEMDIAG::SetRelay(thc_slot, "O_RLS_BLS_N", false);

			//************************************************************
			// Find out the real outputs from the current source
			//************************************************************
			UTL_SYSTEMDIAG::SetRelay(thc_slot, "O_BLS_DLF_N", true);	// Connect LS to LF
			UTL_SYSTEMDIAG::SetRelay(thc_slot, "O_BHS_DHF_N", true);	// Connect HS to HF

			// Connect to reference resistor
			UTL_SYSTEMDIAG::SetRelay(thc_slot, "R_RHF_BHF",   true);
			UTL_SYSTEMDIAG::SetRelay(thc_slot, "R_RLF_BLF",   true);
			UTL_SYSTEMDIAG::SetRelay(thc_slot, "O_RHS_BHS_N", true);
			UTL_SYSTEMDIAG::SetRelay(thc_slot, "O_RLS_BLS_N", true);

			// Setup connections of voltage source
			UTL_SYSTEMDIAG::SetRelay(thc_slot, "VHS_VHF_N",   true);	// K10
			UTL_SYSTEMDIAG::SetRelay(thc_slot, "O_VLS_VLF_N", true);	// K12
			UTL_SYSTEMDIAG::SetRelay(thc_slot, "R_VLF_BLF",   true);	// These two statements make LF to Ground
			UTL_SYSTEMDIAG::SetRelay(thc_slot, "R_VLF_GND",   true);

			DPS1DcvUtil::hdwWait(thc_slot, 500);
			// hwc.usDelay().wait(reg.getTag(500).get());

#			if (DISPLAY_EXECUTION_TIME)
			{
				double my_time(Cosmos::CpuTickTime().time(exec_time));
				std::cout<<" Test point 4: "<< Cosmos::SecondsValue(my_time)<<std::endl;
			}
#			endif

			g_dcv_meter->set_meter_config(DcvMeter::DCVM_VOLTS_DC, DcvMeter::DCVM_10_V,
							DcvMeter::DCVM_FAST_RATE, 0.00001);

			// Program DMM input resistance to 10 GOhms
			g_dcv_meter->SetInputResistance(10.0E+09);

			g_pmu->force(thc_slot, 1, 1.0, 16.0, CURRENT_FORCE_1[0], CURRENT_RANGE[0], DcvPmu::ForceCurrent);
			g_pmu->close_relay_cal_bus(thc_slot, 1); 
			g_pmu->gate_on(thc_slot, 1);

			UTL_SYSTEMDIAG::SetRelay(thc_slot, "O_MLF_BLF_N", false);	// These two statements disconnect the THCTL volt meter.
			UTL_SYSTEMDIAG::SetRelay(thc_slot, "O_MHF_BHF_N", false);

			int current_range = 100;
			for (int m = 0; m < MAX_COUNT_CAL_RESISTOR; m++)
			{
#if (0)
				if ((m > 4) && (m < 6))
				{
					real_force_1[m] = real_force_1[4];
					continue;
				}
				else if (m > 6)
				{
					real_force_1[m] = real_force_1[6];
					continue;
				}
#endif

				if (current_range != CURRENT_RANGE_IDX[m])
				{
					UTL_SYSTEMDIAG::SetReferenceResistorMux(thc_slot, ref_res_mux[CURRENT_RANGE_IDX[m]]);
					current_range = CURRENT_RANGE_IDX[m];
				}

				g_pmu->force(thc_slot, 1, 1.0, 16.0, CURRENT_FORCE_1[m], CURRENT_RANGE[m], DcvPmu::ForceCurrent);

				DPS1DcvUtil::hdwWait(thc_slot, 100);
				// hwc.usDelay().wait(reg.getTag(100).get());

				double reading_1 = 0.0;

#				if (DISPLAY_EXECUTION_TIME)
				{
					double my_time(Cosmos::CpuTickTime().time(exec_time));
					std::cout<<" Before stable reading: "<< Cosmos::SecondsValue(my_time)<<std::endl;
				}
#				endif

				// At this time, the relays of THCTL current source K16, K17, S_VHS_I and S_IHF_I are closed. 
			   	g_dcv_meter->stable_meter_reading(reading_1, 1.0e-6, DcvMeter::DCVM_RELATIVE, 
                                    CURRENT_FORCE_1[m] * thc_resistors[CURRENT_RANGE_IDX[m]]);

#				if (DISPLAY_EXECUTION_TIME)
				{
					double my_time(Cosmos::CpuTickTime().time(exec_time));
					std::cout<<" Before stable reading: "<< Cosmos::SecondsValue(my_time)<<std::endl;
				}
#				endif

				if (verbose)
				{
					GenericDlog::DLogPassMessage(TR_NO_INT, TR_NO_INT, 0, "Break point to check the conditions of THCTL switches.",  "");
				}

				reading_1 /= thc_resistors[CURRENT_RANGE_IDX[m]];

				real_force_1[m] = reading_1;
			}

#			if (DISPLAY_EXECUTION_TIME)
			{
				double my_time(Cosmos::CpuTickTime().time(exec_time));
				std::cout<<" Test point 5: "<< Cosmos::SecondsValue(my_time)<<std::endl;
			}
#			endif

			g_pmu->force(thc_slot, 1, 1.0, 16.0, 0.0, CURRENT_RANGE[0], DcvPmu::ForceCurrent);
			g_pmu->open_relay_cal_bus(thc_slot, 1);
			g_pmu->gate_off(thc_slot, 1);

			UTL_SYSTEMDIAG::SetRelay(thc_slot, "O_BLS_DLF_N", false);
			UTL_SYSTEMDIAG::SetRelay(thc_slot, "O_BHS_DHF_N", false);

			// Connect to reference resistor
			UTL_SYSTEMDIAG::SetRelay(thc_slot, "R_RHF_BHF",   false);
			UTL_SYSTEMDIAG::SetRelay(thc_slot, "R_RLF_BLF",   false);
			UTL_SYSTEMDIAG::SetRelay(thc_slot, "O_RHS_BHS_N", false);
			UTL_SYSTEMDIAG::SetRelay(thc_slot, "O_RLS_BLS_N", false);

			// Setup connections of voltage source
			UTL_SYSTEMDIAG::SetRelay(thc_slot, "VHS_VHF_N",   false);
			UTL_SYSTEMDIAG::SetRelay(thc_slot, "O_VLS_VLF_N", false);
			UTL_SYSTEMDIAG::SetRelay(thc_slot, "R_VLF_BLF",   false);
			UTL_SYSTEMDIAG::SetRelay(thc_slot, "R_VLF_GND",   false);

			DPS1DcvUtil::hdwWait(thc_slot, 500);
			// hwc.usDelay().wait(reg.getTag(500).get());

#			if (DISPLAY_EXECUTION_TIME)
			{
				double my_time(Cosmos::CpuTickTime().time(exec_time));
				std::cout<<" Test point 6: "<< Cosmos::SecondsValue(my_time)<<std::endl;
			}
#			endif

		}

		g_pmu->init(thc_slot);
		g_pmu->set_measure_mode_voltage(thc_slot, 1, 10.0);

		if (isCal || isVrf)
		{
			double	measureI[MAX_COUNT_CAL_RESISTOR] = {0.0};
			PinM	dmmPin;

			connectChannelToCalBus(slot_IPinML, 0);

			// Find the installed system DMM and assign value to "dmmPin."
			Core::Resource systemDmm(SYSTEM_METER_NAME);
			if (systemDmm.empty())
				COSMOS_THROW(Cosmos::RuntimeError, "No System meter detected", "Please properly connect the System meter (data bus and calbus connectors)");

			// Define the Unison PinM object for the system meter.  This pin object
			// is needed for all calls to the Unison DMM driver.
			utl_PinSRec const &pinsrec(utl_PinSRec::Lookup(systemDmm.getFirstResourceItem()));
			dmmPin = UTL_GetPinMFromPgid(pinsrec.GetPgid());
			DMMDIAG.Initialize(dmmPin);
			// DMMDIAG.SetInputImpedance(dmmPin, 10.0e+9);

			DPS1DcvUtil::connectCalBusToBackplane(slot_IPinML, DPS1DcvUtil::CAL_BUS_CONNECT);	// Connect cal bus 
			connectDMM(thc_slot, false);	// Make sure the initial condition of DMM relays all opened.
			connectDmmMvRelay(thc_slot, true);
			
			if (isVrf)
			{
				// Get the real resistance of the cal resistor
				for (int n = 0; n < MAX_COUNT_CAL_RESISTOR - 1; n++)
				{
					real_resistance[n] = caldata.resistor.accessElement()[n].getD(0);
				}
			}	// isVrf

			// DMMDIAG.setNPLC(dmmPin, DMM_MODE_MEASURE_V, 10.0);

			g_pmu->close_relay_cal_bus(thc_slot, 1);
			g_pmu->force(thc_slot, 1, 10.0, 10.0, CURRENT_FORCE_1[0], CURRENT_RANGE[0], DcvPmu::ForceCurrent);
			g_pmu->gate_on(thc_slot, 1);
			connectVMeter(thc_slot, false);			// Disconnect THC volt meter

			for (int resistor = 0; resistor < MAX_COUNT_CAL_RESISTOR - 1; resistor++)
			{
				bool	ret		= true;
				double	measureV	= 0.0;
				double	resis		= 0.0;
				char	message1[132];
				char	message2[132];
				char	message3[132];

				ConnectCalResistorToCalBus(slot_IPinML, RESISTOR_CONNECT[resistor]);

				g_pmu->force(thc_slot, 1, 10.0, 10.0, CURRENT_FORCE_1[resistor], CURRENT_RANGE[resistor], DcvPmu::ForceCurrent);

				DMMDIAG.SetVoltageConfig(dmmPin, DMM_MEASURE_V_RANGE_DPS[resistor], DMM_MEASURE_V_LSB[resistor]);
				DMMDIAG.SetInputImpedance(dmmPin, 10.0e+9);
				DPS1DcvUtil::hdwWait(thc_slot, 2000);
				// hwc.usDelay().wait(reg.getTag(2000).get());

#				if (DISPLAY_EXECUTION_TIME)
				{
					double my_time(Cosmos::CpuTickTime().time(exec_time));
					std::cout<<" Before measure: "<< Cosmos::SecondsValue(my_time)<<std::endl;
				}
#				endif

				// Note: This statement must be immediately before doing measurement
				DMMDIAG.setNPLC(dmmPin, DMM_MODE_MEASURE_V, 1.0);

				measureV	= DMMDIAG.Measure(dmmPin, CURRENT_FORCE_1[resistor] * DEFAULT_RESISTANCE[resistor]);
				// GenericDlog::DLogPassMessage(TR_NO_INT, TR_NO_INT, 0, "Break point after DMM measure.",  "");
				resis		= measureV / real_force_1[resistor];

#				if (DISPLAY_EXECUTION_TIME)
				{
					double my_time(Cosmos::CpuTickTime().time(exec_time));
					std::cout<<" After measure: "<< Cosmos::SecondsValue(my_time)<<std::endl;
				}
#				endif

				sprintf(message1, "Current Force for resistor %f", DEFAULT_RESISTANCE[resistor]);
				sprintf(message2, "Voltage Measurement for resistor %f", DEFAULT_RESISTANCE[resistor]);
				sprintf(message3, "Resistance for resistor %f", DEFAULT_RESISTANCE[resistor]);

				if (isVrf)
				{
					// printf("CWLEE i=%d meas=%f real=%f\n", resistor, resistance, real_resistance[resistor]);
					if (resistor != MAX_COUNT_CAL_RESISTOR - 1)
					{
						char message[132];
						sprintf(message, "Measurement offset of %f cal resistor", DEFAULT_RESISTANCE[resistor]);
						ret = GenericDlog::DLog(test_id + 100 * resistor + 40, slot, TR_NO_INT, resis - real_resistance[resistor], 0.0, 
											DEFAULT_RESISTANCE[resistor] * loLimit,
											DEFAULT_RESISTANCE[resistor] * hiLimit,
    										DCV::DLOG_SCALE_AUTO, DCV::DLOG_UNIT_OHM,
											message3);
					}
				}
				else
				{
					ret = GenericDlog::DLog(test_id + 100 * resistor + 10, slot, TR_NO_INT,
										real_force_1[resistor],
										CURRENT_FORCE_1[resistor],
										CURRENT_FORCE_1[resistor] * (1 - 0.1),
										CURRENT_FORCE_1[resistor] * (1 + 0.1),
    									DCV::DLOG_SCALE_AUTO, DCV::DLOG_UNIT_AMP,
										message1);

					ret = GenericDlog::DLog(test_id + 100 * resistor + 20, slot, TR_NO_INT,
										measureV,
										CURRENT_FORCE_1[resistor] * DEFAULT_RESISTANCE[resistor],
										CURRENT_FORCE_1[resistor] * DEFAULT_RESISTANCE[resistor] * (1 - 0.1),
										CURRENT_FORCE_1[resistor] * DEFAULT_RESISTANCE[resistor] * (1 + 0.1),
    									DCV::DLOG_SCALE_AUTO, DCV::DLOG_UNIT_VOLT,
										message2);


					ret = GenericDlog::DLog(test_id + 100 * resistor + 30, slot, TR_NO_INT,
										resis,
										DEFAULT_RESISTANCE[resistor],
										DEFAULT_RESISTANCE[resistor] * (1 + loLimit),
										DEFAULT_RESISTANCE[resistor] * (1 + hiLimit),
    									DCV::DLOG_SCALE_AUTO, DCV::DLOG_UNIT_OHM,
										message3);

					if (ret)
					{
						caldata.resistor.accessElement()[resistor].setD(resis, 0);
					}
				}

				ConnectCalResistorToCalBus(slot_IPinML, DPS1DcvUtil::CAL_RESISTOR_DISCONNECT_ALL);
				DPS1DcvUtil::hdwWait(slot_IPinML, 500);
				// hwc.usDelay().wait(reg.getTag(500).get());

#				if (DISPLAY_EXECUTION_TIME)
				{
					double my_time(Cosmos::CpuTickTime().time(exec_time));
					std::cout<<" Test point 7: "<< Cosmos::SecondsValue(my_time)<<std::endl;
				}
#				endif

			}

			g_pmu->gate_off(thc_slot, 1);
			g_pmu->open_relay_cal_bus(thc_slot, 1);
			connectDMM(thc_slot, false);
			DPS1DcvUtil::connectCalBusToBackplane(slot_IPinML, DPS1DcvUtil::CAL_BUS_DISCONNECT);
			continue;  // end of cal & verify activity for this slot, proceed to the next slot
		}

		//disable constraint checking for comparator so that we can search the edges of the user range
		// UTL_DRIVER_MANAGER *drvMgr = UTL_DRIVER_MANAGER::GetDriverManager();
		// drvMgr->GetDriver("vi")->GetPropertyManager()->SetPropertyValidation(false);

		// GenericDlog::DLogPassMessage(TR_NO_INT, TR_NO_INT, 0, "Before Gate on",  "");
		VI.ForceV(pin, 0.00, 6.0);
		VI.Gate(pin, VI_GATE_ON);

		connectChannelToCalBus(slot_IPinML, 1);

		DPS1DcvUtil::connectCalBusToBackplane(slot_IPinML, DPS1DcvUtil::CAL_BUS_CONNECT);	// Connect cal bus 
		DPS1DcvUtil::hdwWait(slot_IPinML, 500);

		g_pmu->force(thc_slot, 1, 0.0, 5.0, 0.0, 1.0e-3, DcvPmu::ForceCurrent);
		g_pmu->close_relay_cal_bus(thc_slot, 1);
		connectVMeter(thc_slot, false);			// Disconnect THC volt meter
		DPS1DcvUtil::hdwWait(thc_slot, 2000);
		// hwc.usDelay().wait(reg.getTag(2000).get());

		for (int resistor = 0; resistor < MAX_COUNT_CAL_RESISTOR; resistor++)
		{
			FloatM1D 	volt_reading_1(slot_IPinML.GetNumPins(), 0.0);
			FloatM1D 	volt_reading_0(slot_IPinML.GetNumPins(), 0.0);

			// When the LC is used, the channels should be connect to HC to avoid current leakage, and vice versa.
			if (resistor <= 2)
			{
				DPS1DcvUtil::connectHCCalBus(slot_IPinML, false);
			}
			else
			{
				DPS1DcvUtil::connectHCCalBus(slot_IPinML, true);
				VI.SetMeasureVRange(pin, 4.0);
			}
			DPS1DcvUtil::rangeGateControl(slot_IPinML, false);

			DPS1DcvUtil::ConnectCalResistorToBoardCalBus(slot_IPinML, RESISTOR_CONNECT[resistor]);
			DPS1DcvUtil::hdwWait(slot_IPinML, 500);

			g_pmu->force(thc_slot, 1, 10.0, 10.0, CURRENT_FORCE_1[resistor], CURRENT_RANGE[resistor], DcvPmu::ForceCurrent);
			g_pmu->gate_on(thc_slot, 1);
			DPS1DcvUtil::hdwWait(thc_slot, 30000);
			// hwc.usDelay().wait(reg.getTag(30000).get());

#			if (DISPLAY_EXECUTION_TIME)
			{
				double my_time(Cosmos::CpuTickTime().time(exec_time));
				std::cout<<" Execution time of 50000 uS delay before is: "<< Cosmos::SecondsValue(my_time)<<std::endl;
			}
			DPS1DcvUtil::hdwWait(thc_slot, 50000);
			{
				double my_time(Cosmos::CpuTickTime().time(exec_time));
				std::cout<<" Execution time of 50000 uS delay after is: "<< Cosmos::SecondsValue(my_time)<<std::endl;
			}
#			endif

			DPS1DcvUtil::AlarmClear(slot_IPinML);
			VI.MeasureVAverage(pin, volt_reading_1, CURRENT_FORCE_1[resistor] * DEFAULT_RESISTANCE[resistor]);
			DPS1DcvUtil::AlarmCheck(slot_IPinML, test_id + 1000);

			if (verbose)
			{
				char comment[256];
				sprintf(comment, "Volt_reading_1=%f V, Resistor_used=%f Ohm, FI=%f A, IRange=%f A", volt_reading_1[SITE_1][0],
										DEFAULT_RESISTANCE[resistor], CURRENT_FORCE_1[resistor], CURRENT_RANGE[resistor]);
				GenericDlog::DLogPassMessage(TR_NO_INT, TR_NO_INT, 0, comment,  "");
			}
			g_pmu->gate_off(thc_slot, 1);
			// reg.setRegisterBus( regBus );
			// hwc.usDelay().wait(reg.getTag(30000).get());

			// Force  low current
			g_pmu->force(thc_slot, 1, 5.0, 5.0, CURRENT_FORCE_0[resistor], CURRENT_RANGE[resistor], DcvPmu::ForceCurrent);
			g_pmu->gate_on(thc_slot,  1);
			// reg.setRegisterBus( regBus );
			DPS1DcvUtil::hdwWait(thc_slot, 50000);
			// hwc.usDelay().wait(reg.getTag(50000).get());

			VI.MeasureVAverage(pin, volt_reading_0, CURRENT_FORCE_0[resistor] * DEFAULT_RESISTANCE[resistor]);
			if (verbose)
			{
				char comment[256];
				sprintf(comment, "Volt_reading_0=%f V, Resistor_used=%f Ohm, FI=%f A, IRange=%f A", volt_reading_0[SITE_1][0],
										DEFAULT_RESISTANCE[resistor], CURRENT_FORCE_0[resistor], CURRENT_RANGE[resistor]);
				GenericDlog::DLogPassMessage(TR_NO_INT, TR_NO_INT, 0, comment,  "");
			}
			g_pmu->gate_off(thc_slot, 1);
			// reg.setRegisterBus( regBus );
			// hwc.usDelay().wait(reg.getTag(30000).get());

			double resistance = 0.0;

			resistance = (volt_reading_1[SITE_1][0] - volt_reading_0[SITE_1][0]) / (CURRENT_FORCE_1[resistor] - CURRENT_FORCE_0[resistor]);

			DPS1DcvUtil::rangeGateControl(slot_IPinML, true);
			DPS1DcvUtil::ConnectCalResistorToBoardCalBus(slot_IPinML, DPS1DcvUtil::CAL_RESISTOR_DISCONNECT_ALL);

			if (is_sim)
			{
				resistance = DEFAULT_RESISTANCE[resistor];
			}
	
			bool ret = GenericDlog::DLog(test_id + 100 * resistor + 50, slot, TR_NO_INT, resistance,
										DEFAULT_RESISTANCE[resistor],
										DEFAULT_RESISTANCE[resistor] * (1 + loLimit),
										DEFAULT_RESISTANCE[resistor] * (1 + hiLimit),
    									DCV::DLOG_SCALE_AUTO, DCV::DLOG_UNIT_OHM,
										"");

			DPS1DcvUtil::hdwWait(slot_IPinML, 30000);
			// hwc.usDelay().wait(reg.getTag(30000).get());

			status &= ret;
		}

		VI.ForceV(pin, 0.0);
		VI.Gate(pin, VI_GATE_OFF_LOZ);
		// drvMgr->GetDriver("vi")->GetPropertyManager()->SetPropertyValidation(true);

		g_pmu->open_relay_cal_bus(thc_slot, 1);
		g_pmu->force(thc_slot, 1, 0.0, 5.0, 0.0, 1.0e-3, DcvPmu::ForceCurrent);

		connectChannelToCalBus(slot_IPinML, 0);
		DPS1DcvUtil::connectCalBusToBackplane(slot_IPinML, DPS1DcvUtil::CAL_BUS_DISCONNECT);
		// hwc.usDelay().wait(reg.getTag(30000).get());
	}

	return  DCVAPI::DIAGSTATUS_PASS;

} // end DPS1_CalResistorTest::Execute()


void DPS1_CalResistorCCV::TaskCleanup(const utl_IPinML& iPins)
{
	PinGroupFilter filterOnePinPerSlot(iPins, MAX_RESOURCES_PER_BOARD_DPS1);	// Select any available channel on the slot
	utl_IPinML onePinPerSlot(filterOnePinPerSlot.PinMLGroup());
	SlotIPinMLMap onePinPerSlotMap(filterOnePinPerSlot.SlotPinMLGroupMap());

	// UTL_DRIVER_MANAGER *drvMgr = UTL_DRIVER_MANAGER::GetDriverManager();
	// drvMgr->GetDriver("vi")->GetPropertyManager()->SetPropertyValidation(true);

	PinML pins = UTL_GetPinMLFromPgid(iPins.GetPgid());
	VI.ForceV(pins, 0.0, 6.0);       // restore default force condition
	VI.Gate(pins, VI_GATE_OFF_LOZ);  // restore default gate condition
	VI.SetMeasureIRange(pins, 2.0);  // restore default current sense range
	VI.SetMeasureVRange(pins, 8.0);  // restore default vmeas range
	VI.SetMeasureSamples(pins, 1);
	VI.SetMeasureDelay(pins, 4.0e-6);

	int	thc_valid[2] = {0, 0};

	SlotIPinMLMap::iterator slotItr;
	for (slotItr = onePinPerSlotMap.begin(); slotItr!= onePinPerSlotMap.end(); slotItr++ )
	{
		int 	slot = (*slotItr).first;

		if (slot <= FIRST_THCTL_SLOT)	thc_valid[0] = 1;
		else				thc_valid[1] = 1;

	}
	if (thc_valid[0] == 1) UTL_SYSTEMDIAG::InitDCSubSystem(FIRST_THCTL_SLOT);
	if (thc_valid[1] == 1) UTL_SYSTEMDIAG::InitDCSubSystem(SECOND_THCTL_SLOT);

	DPS1DcvUtil::ConnectCalResistorToBoardCalBus(iPins, DPS1DcvUtil::CAL_RESISTOR_DISCONNECT_ALL);
	DPS1DcvUtil::connectCalBusToBackplane(iPins, DPS1DcvUtil::CAL_BUS_DISCONNECT);
	DPS1DcvUtil::connectHCCalBus(iPins, false);
}
