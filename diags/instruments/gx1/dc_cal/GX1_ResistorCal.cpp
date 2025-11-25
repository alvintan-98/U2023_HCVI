
/*************************************************************************\
* (c) Copyright 2013, LTX-Credence Corporation                            *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

//////////////////////////////////////////////////////////////////////////
//
// Module: GX1_ResistorCal.cpp
//
// Purpose: Do resistor calibration.
//
// History:
//          03/28/2013   Rev. 1.0  Created
//
//////////////////////////////////////////////////////////////////////////

#include "GX1_ResistorCal.h"							        // Class definition (must be first #include)
#include "dev/PinGroupFilter.h"
#include "libdiags/thctl_DcvPmu/thctl_DcvPmu.h"
#include "vector"
#include "string"
#include "DcvApiDiagSupport.h"
#include "core/testerbus/manager/TesterBusIf.h"                 // TesterBusIf
#include "core/testerbus/manager/InstrumentTable.h"             // for InstrumentTable
#include "genericDlog.h"								        // for GenericDlog::
#include "GX1_CalIDRegistry.h"
#include "../common/GX1_DiagUtil.h"
#include "support_lib/gx_config_support/cal_support/GX1BoardCalData.h"
#include "SYSTEMDiag.h"

#include <math.h>

#define	DEBUG_ENABLE				0

const int	FIRST_THCTL_SLOT		= 30;
const int	SECOND_THCTL_SLOT		= 62;
const int	ADC_SAMPLE_COUNT		= 30;

using namespace LTXC;
using namespace Core;
using namespace DCV;
using namespace DCVAPI;
using namespace UTL;
using namespace DCV::GX1;
using namespace LTXC::PHX_GX1;
using namespace LTXC::PHX_GX1::SEG1::STG;

void
GX1_ResistorCal::InitParams(const utl_IPinML& /*iPins*/)
{
   DCVAPI::DiagSupportAPI::GetCharParameter("Resistor_error_rate", Resistor_error_rate);

}

void
GX1_ResistorCal::GetParams()
{
   DCVAPI::DiagSupportAPI::GetCharParameter("Resistor_error_rate", Resistor_error_rate);
}

//***********************************************************************************************
//* 1. Connect cal resistors to cal bus.
//* 2. Using generic PMU to force current and using generic PMU to measure the voltage.
//* 3. Using Ohm's law to calculate correct resistance of the cal resistor.
//***********************************************************************************************
LTXC::DCVAPI::DiagStatus GX1_ResistorCal::Execute(const utl_IPinML& iPins)
{
    bool		status			= true;
    int			slot;
	int			test_id = 0;
	double		volt_reading_0;
	double		volt_reading_1;
	GX1DcvUtil *dcv_util		= GX1DcvUtil::getInstance();

	double	res_test_point[CAL_RESISTOR_COUNT] =
				{ 8.0e-6,	32.3e-6,	123.5e-6,	449.4e-6,
				  2.0e-3,	8.0e-3,		32.0e-3,	48.0e-3};
	double	res_test_range[CAL_RESISTOR_COUNT] =
				{ 10.0e-6, 100.0e-6,	1.0e-3,		1.0e-3,
				  10.0e-3, 10.0e-3,		100.0e-3,	100.0e-3};


	unsigned int resistor_high_connect[CAL_RESISTOR_COUNT] =
				{	ResistorHighConnect::CAL_RESISTOR_500K_OHM,
					ResistorHighConnect::CAL_RESISTOR_125K_OHM,
					ResistorHighConnect::CAL_RESISTOR_32K_OHM,
					ResistorHighConnect::CAL_RESISTOR_8K_OHM,
					ResistorHighConnect::CAL_RESISTOR_2K_OHM,
					ResistorHighConnect::CAL_RESISTOR_500_OHM,
					ResistorHighConnect::CAL_RESISTOR_125_OHM,
					ResistorHighConnect::CAL_RESISTOR_33_OHM
				};

    GenericDlog::useRegistry(localRegistry);
    GenericDlog::DLogTestTitle("Resistor Cal");

	bool is_sim = LTXC::Core::TesterBusIf().isSimMode();

	GetParams();

	Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
	Core::Register &reg(hwc.getRegister());

	//Disconnect the ADC from the local cal bus
	dcv_util->connectSpearGroupToCalBus(iPins, false);

	//**********************************************************************************
	// Start cal resistor cal
	//**********************************************************************************
    PinGroupFilter	filtGrpOneChanSlot(iPins, MAX_CHANNELS_PER_BOARD);	// Select any available channel on the slot

	CageIPinMLMap 	cagePinGrpOneChanSlotMap(filtGrpOneChanSlot.CagePinMLGroupMap());
	CageIPinMLMap::iterator cageItr;

	for (cageItr = cagePinGrpOneChanSlotMap.begin(); cageItr!= cagePinGrpOneChanSlotMap.end(); cageItr++ )
    {
		int						th_slot;
		const utl_IPinML 		ThisCagePinMl 	=((*cageItr).second); // this contains all the selected pins for this cage
		PinGroupFilter 			filtSlot(ThisCagePinMl, 1);
		SlotIPinMLMap 			slotPinMap(filtSlot.SlotPinMLGroupMap());

		SlotIPinMLMap::iterator slotItr 		= slotPinMap.begin();
		int						slot_id 		= (*slotItr).first;

		if (slot_id < FIRST_THCTL_SLOT)
		{
			th_slot = FIRST_THCTL_SLOT;
		}
		else
		{
			th_slot = SECOND_THCTL_SLOT;
		}

		g_pmu->init(slot_id);

		for (slotItr = slotPinMap.begin(); slotItr != slotPinMap.end(); slotItr++)
		{
			utl_IPinML slot_IPinML = ((*slotItr).second);   
			PinML slot_PinML = UTL_GetPinMLFromPgid(slot_IPinML.GetPgid());

			// Use a pinIter to get the channel number
			utl_IPinMLIter pinIter(slot_IPinML.Begin());
			slot = (*pinIter).GetBoardSlot();

			Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
			LTXC::PHX_GX1::GX1BoardCalData &caldata(LTXC::PHX_GX1::GX1BoardCalData::reference(instr->getInstrInfo(),
   									InstrCal::FIELD_CAL));

			const unsigned int segment = 2;  // THC FPGA is in bus seg 2
			Core::RegisterBus &regBus(instr->getRegisterBusByIndex(segment)); // need to get the regBus for the current slot

			// Connect cal bus to backplane for every selected Stinger boards.
			dcv_util->connectCalBusToBackplane(slot_IPinML, GX1DcvUtil::CAL_BUS_CONNECT);
			reg.setRegisterBus( regBus );
			hwc.usDelay().wait(reg.getTag(2000).get());

			// GenericDlog::DLogPassMessage(TR_NO_INT, TR_NO_INT, 0, "Debug point THC state checking", "");

			UTL_SYSTEMDIAG::SetReferenceResistorMux(th_slot, REF_RESISTOR_HIZ); // set HIZ for THCTL cal resistor MUX

			UTL_SYSTEMDIAG::SetRelay(th_slot, "O_MHF_BHF_N", false);	// Open force high
			UTL_SYSTEMDIAG::SetRelay(th_slot, "O_MLF_BLF_N", false);	// Open force low
			UTL_SYSTEMDIAG::SetRelay(th_slot, "O_RHS_BHS_N", true);		// Connect snese high
			UTL_SYSTEMDIAG::SetRelay(th_slot, "O_RLS_BLS_N", true);		// Connect sense low
			UTL_SYSTEMDIAG::SetRelay(th_slot, "S_RES_VMTR_N",true);
   			DCVAPI::DiagSupportAPI::microSecDly(th_slot, 8000);

			g_pmu->gate_off(slot, 1);

			// Connect the slot to system cal bus. chan=1 and voltage range=10.0V
			g_pmu->set_measure_mode_voltage(slot, 1, 10.0);

			for (int index = 0; index < CAL_RESISTOR_COUNT; index++)

			{
				bool	ret;
				double low_point = res_test_point[index] * 0.05;

				// Connect the selected cal resistor to the cal bus
				dcv_util->connectResistorToCalBus(slot_IPinML,
							resistor_high_connect[index],
							ResistorLowForce::GND_RLY,
							ResistorLowSense::LOCAL_CALBUS);

				// Use THCTL to force current
				g_pmu->force(slot, 1, 5.0, 5.0, res_test_point[index], res_test_range[index],
											DcvPmu::ForceCurrent);

				if (index == 0)
				{
					g_pmu->close_relay_cal_bus(slot, 1);
   					DCVAPI::DiagSupportAPI::microSecDly(th_slot, 500);
				}

				g_pmu->gate_on(slot, 1);
   				DCVAPI::DiagSupportAPI::microSecDly(th_slot, 2000);

				g_pmu->measure(slot, 1, &volt_reading_1);
				g_pmu->gate_off(slot, 1);
   				DCVAPI::DiagSupportAPI::microSecDly(th_slot, 2000);

				// Force 0.0 current
				g_pmu->force(slot, 1, 5.0, 5.0, low_point, res_test_range[index], DcvPmu::ForceCurrent);
				g_pmu->gate_on(slot,  1);
   				DCVAPI::DiagSupportAPI::microSecDly(th_slot, 2000);

				g_pmu->measure(slot,  1, &volt_reading_0);
				g_pmu->gate_off(slot, 1);
#				if (DEBUG_ENABLE)
				printf("Resistor=%f FI=%f v1=%f v0=%f\n", GX1::cal_resistor[index], res_test_point[index],volt_reading_1, volt_reading_0);
#				endif

				double resistance = (volt_reading_1 - volt_reading_0) / (res_test_point[index] - low_point);
	
				if (is_sim)
				{
					resistance = GX1::cal_resistor[index];
				}

				ret = GenericDlog::DLog(test_id + 10 * index, slot, TR_NO_INT, resistance,
										GX1::cal_resistor[index],
										GX1::cal_resistor[index]*(1 - Resistor_error_rate),
										GX1::cal_resistor[index]*(1 + Resistor_error_rate),
    									DCV::DLOG_SCALE_AUTO, DCV::DLOG_UNIT_OHM,
										"");
				status &= ret;
				if ((ret == true) && (!is_sim))
				{
					caldata.adcTransfer.resistor.accessElement()[index].setD(resistance, 0);
				}
			}
			// caldata.save();
			g_pmu->open_relay_cal_bus(slot, 1);
   			DCVAPI::DiagSupportAPI::microSecDly(th_slot, 2000);

			// Disconnect snese high to cal resistor MUX
			dcv_util->connectCalBusSenseToCalResistor(slot_IPinML, false);

			dcv_util->connectResistorToCalBus(slot_IPinML,
						ResistorHighConnect::CAL_RESISTOR_DISCONNECT,
						ResistorLowForce::OPEN_RLY,
						ResistorLowSense::OPEN_RLY);

			// Disconnect cal bus to backplane for every selected Stinger boards.
			dcv_util->connectCalBusToBackplane(slot_IPinML, GX1DcvUtil::CAL_BUS_DISCONNECT);
			reg.setRegisterBus( regBus );
			hwc.usDelay().wait(reg.getTag(2000).get());
		}
		g_pmu->init(slot_id);
	}

	// dcv_util->connectResistorToCalBus(
	//	iPins,
	//	ResistorHighConnect::CAL_RESISTOR_DISCONNECT,
	//	ResistorLowForce::OPEN_RLY,
	//	ResistorLowSense::OPEN_RLY);

	// Disconnect the slot to system  cal bus.
	// dcv_util->connectCalBusToBackplane(pinInfoGrpBySlot, GX1DcvUtil::CAL_BUS_DISCONNECT);

    return (status) ? DIAGSTATUS_PASS : DIAGSTATUS_FAIL;
}
