
/*************************************************************************\
* (c) Copyright 2016-2016, LTX-Credence Corporation
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in
*   writing by LTX-Credence, you have no license to use or exploit this
*   program, and all use, disclosure, and/or reproduction is prohibited
*   unless authorized in writing by an officer of LTX-Credence.
*   All Rights Reserved.
\*************************************************************************/

//////////////////////////////////////////////////////////////////////////
//
// Module: DPS1_PwrCalculationTest.cpp
//
// Purpose: Veirfy power calculation function
//
// History:
//  02/03/2016 Cheng-Wei Lee
//      Created
//
//////////////////////////////////////////////////////////////////////////
#include "DPS1_Checker.h"										// Class definition (must be first #include)
#include "vector"
#include "string"
#include "DcvApiDiagSupport.h"
#include "XDB/Phoenix/derived/registers/PHX_DPS1.h"				// DPS1 registers
#include "config/phx_dps1/DPS1Globals.h"
#include "dev/PinGroupFilter.h"									// PinGroupFilter
#include "core/testerbus/manager/InstrumentTable.h"				// for InstrumentTable
#include "core/instrument_generic/generic/Instrument.h"			// LTXC::Core::Resource::Instrument
#include "core/testerbus/manager/TesterBusIf.h"					// TesterBusIf
#include "core/testerbus/manager/ThreadInfo.h"
#include "core/testerbus/resource/RsrcItemIter.h"
#include "genericDlog.h"										// for GenericDlog::
#include "DPS1_Check_TestID_Registry.h"

#include "stdio.h"

using namespace LTXC;
using namespace DCV;
using namespace Core;
using namespace LTXC::PHX_DPS1;
using namespace LTXC::PHX_DPS1::SEG1::HHOG;
using namespace LTXC::PHX_DPS1::SEG0::CPIN;
using namespace LTXC::PHX_DPS1::SEG1::CPIN;
using namespace LTXC::DCVAPI;
using namespace UTL;

static const double		I_CLAMP_VALUE_1	= 2.0;
static const double		I_CLAMP_VALUE_2	= 2.5;
static const double		MEASURE_I_RANGE	= 2.0;
static const double		FORCE_VALUE_1	= 2.0;
static const double		FORCE_VALUE_2	= 2.5;

void
DPS1_PwrCalculationTest::InitParams(const utl_IPinML& /*iPins*/)
{
   DCVAPI::DiagSupportAPI::GetCharParameter("Verbose",	verbose);
}

void
DPS1_PwrCalculationTest::GetParams()
{
   DCVAPI::DiagSupportAPI::GetCharParameter("Verbose",	verbose);
}

LTXC::DCVAPI::DiagStatus DPS1_PwrCalculationTest::Execute(const utl_IPinML& iPins)
{
   	PinML		allPins = UTL_GetPinMLFromPgid(iPins.GetPgid());

	GenericDlog::useRegistry(DPS1_ck_Registry);
	GenericDlog::DLogTestTitle("Power Calculation Chk");

    bool status	=true;
    int  slot	=0;
	bool is_sim	= LTXC::Core::TesterBusIf().isSimMode();

	GetParams();

	// Define HWContext and register once, before writing to registers.
	Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
	Core::Register &reg(hwc.getRegister());

   	PinGroupFilter filterPin(iPins, 1);
	SlotIPinMLMap PinMap(filterPin.SlotPinMLGroupMap());

	SlotIPinMLMap::iterator slotItr;
	for (slotItr = PinMap.begin(); slotItr!= PinMap.end(); slotItr++ )
	{
		int 		slot		= (*slotItr).first;
		utl_IPinML	slot_IPinML = (*slotItr).second;
		PinML		pin 		= UTL_GetPinMLFromPgid(slot_IPinML.GetPgid());
		int			numPins		= slot_IPinML.GetNumPins();

		if (numPins != 16)
		{
    		GenericDlog::DLogFailMessage(slot, 0, -1, "All channels of the slot should be selected.","");
			continue;
		}

		Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));

		Core::RegisterBus &regBus(instr->getRegisterBusByIndex(/*segment*/1));
		reg.setRegisterBus(regBus);

		const Core::Resource rsrc(slot_IPinML.GetFilteredTesterBusResource());
		Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
		Core::Register &reg(hwc.getRegister());

		//********************************************
		// Save the original settings of the slot
		//********************************************
		unsigned int	voh_save			= reg.read(VOH);		// This value is fixed, should not be touched
		unsigned int	pres_2a_save		= reg.read(PRES_2A);	// This value is fixed, should not be touched
		unsigned int	pwr_limit_save		= reg.read(PWR_LIMIT);
		if (verbose)
		{
			printf("slot=%d PRES_2A=%X(%f)\n", slot, pres_2a_save, pres_2a_save * PRES_2A_VAL_LSB);
			printf("slot=%d VOH=%X(%f)\n", slot, voh_save, voh_save * VOH_VAL_LSB);
			printf("slot=%d PWR_LIMIT=%X(%f)\n", slot, pwr_limit_save, pwr_limit_save * 0.190e-6);
		}

		FloatM1D	fv_save(numPins, 0.0);
		FloatM1D	iclamp_save(numPins, 0.0);
		FloatM1D	irange_save(numPins, 0.0);

		fv_save 	= VI.GetForceV(pin);
		iclamp_save = VI.GetClampImax(pin);
		irange_save = VI.GetMeasureIRange(pin);
		if (verbose)
		{
			for (int n = 0; n < numPins; n++)
			{
				printf("slot=%d chan=%d fv_save=%e\n",     slot, n, fv_save[SITE_1][n]);
				printf("slot=%d chan=%d iclamp_save=%e\n", slot, n, iclamp_save[SITE_1][n]);
				printf("slot=%d chan=%d irange_save=%e\n", slot, n, irange_save[SITE_1][n]);
			}
		}
		//**************************************************
		// End of the original settings saved of the slot
		//**************************************************

		//**************************************************
		// Set the expected environments
		//**************************************************
		VI.SetMeasureIRange(pin, MEASURE_I_RANGE);
		VI.ForceV(pin, FORCE_VALUE_1);
		VI.SetClampsI(pin, I_CLAMP_VALUE_1);

		//*********************************************************************
		// Do the software power calculation of the current settings
		//*********************************************************************
		double power_calculation = 0.0;

		for (RsrcItemIter rItr(rsrc); !rItr.atEnd(); ++rItr)
		{
			Core::HWContext::ResourcePusher pushit(hwc, *rItr);
			reg.setResource(hwc.getResource());

			double		vref   = DAC_V_REF_VAL_LSB * reg.read(DAC_V_REF);
			double		iclamp = DAC_I_REF_VAL_LSB * reg.read(DAC_I_REF);

			power_calculation += ((((PRES_2A_VAL_LSB * pres_2a_save) * iclamp) + (voh_save * VOH_VAL_LSB) + vref) * iclamp);
		}
		unsigned int power_limit = power_calculation / 0.190e-6 + 10; 	// Program the power limit to a little higher than what we consume here
		reg.write(PWR_LIMIT, power_limit);

		VI.Connect(pin, VI_TO_DUT, VI_MODE_REMOTE);
		VI.Gate(pin, VI_GATE_ON);
		hwc.usDelay().wait(reg.getTag(100000).get());	// wait for 10 mS

		// **************************************************************************************************************
		//	When the power consumption is lower than power limit, all the connect busy bits should be off
		// **************************************************************************************************************
		int		index = 0;
		char	message1[132];

		sprintf(message1, "Power under limit");
		for (RsrcItemIter rItr(rsrc); !rItr.atEnd(); ++rItr)
		{
			Core::HWContext::ResourcePusher pushit(hwc, *rItr);
			reg.setResource(hwc.getResource());

			unsigned int busy = (reg.read(DPS_CTRL)& DPS_CTRL_OUTPUT_CONNECT_BUSY) >> DPS_CTRL_OUTPUT_CONNECT_BUSY_OFFSET;

			if (is_sim) busy = 0;

			GenericDlog::DLog(100, slot, index, busy, 0, 0, 0, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_NONE, message1);

			index++;
		}
		VI.Gate(pin, VI_GATE_OFF_LOZ);
		VI.Disconnect(pin);

		//************************************************************************************************************
		//* One of the channels changes the vref higher to cause over the power limit, all the connected channels 
		//* should be under connect busy state.
		//************************************************************************************************************
		for (int m = 0; m < numPins; m++)
		{
			FloatM1D	fault_volt_set(numPins, FORCE_VALUE_1);
			FloatM1D	good_volt_set(numPins,  FORCE_VALUE_1);

			// Change selected channel voltage higher
			fault_volt_set[SITE_1][m] = FORCE_VALUE_2;
			VI.ForceV(pin, fault_volt_set);

			VI.Connect(pin, VI_TO_DUT, VI_MODE_REMOTE);
			VI.Gate(pin, VI_GATE_ON);
			hwc.usDelay().wait(reg.getTag(100000).get());	// wait for 100 mS
		
			int		index = 0;
			char	message2[126];

			sprintf(message2, "Raise VREF of Channel to make overpower");
			for (RsrcItemIter rItr(rsrc); !rItr.atEnd(); ++rItr)
			{
				Core::HWContext::ResourcePusher pushit(hwc, *rItr);
				reg.setResource(hwc.getResource());

				unsigned int busy = (reg.read(DPS_CTRL)& DPS_CTRL_OUTPUT_CONNECT_BUSY) >> DPS_CTRL_OUTPUT_CONNECT_BUSY_OFFSET;

				if (is_sim) busy = 1;

				GenericDlog::DLog(200, slot, index, busy, 1, 1, 1, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_NONE, message2);

				index++;
			}
			VI.Gate(pin, VI_GATE_OFF_LOZ);
			VI.Disconnect(pin);
			hwc.usDelay().wait(reg.getTag(5000).get());	// wait for 5 mS

			VI.ForceV(pin, good_volt_set);
			VI.Connect(pin, VI_TO_DUT, VI_MODE_REMOTE);
			VI.Gate(pin, VI_GATE_ON);
			hwc.usDelay().wait(reg.getTag(100000).get());	// wait for 100 mS

			if (verbose)
			{
				char	message3[126];
				sprintf(message3, "Clean up overpower condition");
				index = 0;
				for (RsrcItemIter rItr(rsrc); !rItr.atEnd(); ++rItr)
				{
					Core::HWContext::ResourcePusher pushit(hwc, *rItr);
					reg.setResource(hwc.getResource());

					unsigned int busy = (reg.read(DPS_CTRL)& DPS_CTRL_OUTPUT_CONNECT_BUSY) >> DPS_CTRL_OUTPUT_CONNECT_BUSY_OFFSET;

					if (is_sim) busy = 0;

					GenericDlog::DLog(300, slot, index, busy, 0, 0, 0, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_NONE, message2);

					index++;
				}
			}
			VI.Gate(pin, VI_GATE_OFF_LOZ);
			VI.Disconnect(pin);
			hwc.usDelay().wait(reg.getTag(5000).get());	// wait for 5 mS
		}

		//************************************************************************************************************
		//* One of the channels changes the iclamp higher to cause over the power limit, all the connected channels 
		//* should be under connect busy state.
		//************************************************************************************************************
		for (int m = 0; m < numPins; m++)
		{
			FloatM1D	fault_iclamp_set(numPins, I_CLAMP_VALUE_1);
			FloatM1D	good_iclamp_set(numPins,  I_CLAMP_VALUE_1);

			// Change selected channel voltage higher
			fault_iclamp_set[SITE_1][m] = I_CLAMP_VALUE_2;
			VI.SetClampsI(pin, fault_iclamp_set);

			VI.Connect(pin, VI_TO_DUT, VI_MODE_REMOTE);
			VI.Gate(pin, VI_GATE_ON);
			hwc.usDelay().wait(reg.getTag(100000).get());	// wait for 100 mS
		
			int		index = 0;
			char	message2[126];

			sprintf(message2, "Raise ICLAMP of Channel to make overpower");
			for (RsrcItemIter rItr(rsrc); !rItr.atEnd(); ++rItr)
			{
				Core::HWContext::ResourcePusher pushit(hwc, *rItr);
				reg.setResource(hwc.getResource());

				unsigned int busy = (reg.read(DPS_CTRL)& DPS_CTRL_OUTPUT_CONNECT_BUSY) >> DPS_CTRL_OUTPUT_CONNECT_BUSY_OFFSET;

				if (is_sim) busy = 1;

				GenericDlog::DLog(200, slot, index, busy, 1, 1, 1, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_NONE, message2);

				index++;
			}
			VI.Gate(pin, VI_GATE_OFF_LOZ);
			VI.Disconnect(pin);
			hwc.usDelay().wait(reg.getTag(5000).get());	// wait for 5 mS

			VI.SetClampsI(pin, good_iclamp_set);
			VI.Connect(pin, VI_TO_DUT, VI_MODE_REMOTE);
			VI.Gate(pin, VI_GATE_ON);
			hwc.usDelay().wait(reg.getTag(100000).get());	// wait for 100 mS

			if (verbose)
			{
				char	message3[126];
				sprintf(message3, "Clean up overpower condition");
				index = 0;
				for (RsrcItemIter rItr(rsrc); !rItr.atEnd(); ++rItr)
				{
					Core::HWContext::ResourcePusher pushit(hwc, *rItr);
					reg.setResource(hwc.getResource());

					unsigned int busy = (reg.read(DPS_CTRL)& DPS_CTRL_OUTPUT_CONNECT_BUSY) >> DPS_CTRL_OUTPUT_CONNECT_BUSY_OFFSET;
	
					if (is_sim) busy = 0;

					GenericDlog::DLog(300, slot, index, busy, 0, 0, 0, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_NONE, message2);

					index++;
				}
			}
			VI.Gate(pin, VI_GATE_OFF_LOZ);
			VI.Disconnect(pin);
			hwc.usDelay().wait(reg.getTag(5000).get());	// wait for 5 mS
		}

		// Restore the states
		reg.write(VOH, voh_save);
		reg.write(PRES_2A, pres_2a_save);
		reg.write(PWR_LIMIT, pwr_limit_save);
		VI.ForceV(pin, fv_save);
		VI.SetClampsI(pin, iclamp_save);
		VI.SetMeasureIRange(pin, irange_save);
	}	// slotIter


	return  DCVAPI::DIAGSTATUS_PASS;

}; // end DPS1_DutIOTest::Execute()
