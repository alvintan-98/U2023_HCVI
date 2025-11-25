/*************************************************************************\
* (c) Copyright 2014-2014, LTX-Credence Corporation
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in
*   writing by LTX-Credence, you have no license to use or exploit this
*   program, and all use, disclosure, and/or reproduction is prohibited
*   unless authorized in writing by an officer of LTX-Credence.
*   All Rights Reserved.
\*************************************************************************/

//////////////////////////////////////////////////////////////////////////
//
// Module: GX1_DgsTest.cpp
//
// Purpose: GX1 DGS check
//
// History:
//  07/17/2014
//      Created
//
//////////////////////////////////////////////////////////////////////////

#include "GX1_Checker.h"                                        // Class definition (must be first #include)
#include "UnisonDiag.h"                                         // For utl_IPinML, FloatS1D
#include "UDSDiagSupport.h"                                     // DiagSupportLib::GetTaskLimits
#include "dev/PinGroupFilter.h"                                 // PinGroupFilter
#include "core/instrument_generic/generic/Instrument.h"         // LTXC::Core::Resource::Instrument
#include "core/testerbus/manager/InstrumentTable.h"             // for InstrumentTable
#include "core/testerbus/manager/TesterBusIf.h"                 // TesterBusIf
#include "core/testerbus/manager/ThreadInfo.h"
#include "core/testerbus/resource/RsrcItemIter.h"
#include "core/testerbus/resource/SlotRsrcIter.h"
#include "genericDlog.h"                                        // for GenericDlog::
#include "GX1_Check_TestID_Registry.h"
#include "../common/GX1_DiagUtil.h"
// #include "dev/UTLTesterBusTranslator.h"                      // UTLTesterBusTranslator

const int SAMPLE_COUNT = 30;

using namespace LTXC;
using namespace DCV;
using namespace DCV::GX1;
using namespace LTXC::Core;
using namespace LTXC::Cosmos;
using namespace LTXC::DCVAPI;
using namespace LTXC::PHX_GX1;
using namespace LTXC::PHX_GX1::SEG1;
using namespace LTXC::PHX_GX1::SEG1::STG;

//**********************************************************************************************
//* Howard's algorithm
//*
//* GX1 DGS Checker 
//* 
//* Starting Point.:
//* Default cal tables have been loaded
//* Spear initialization had completed (most DAC's at 0V)
//* SW ADC cal has been done.
//* Loadboard removed
//* 
//* This test only needs to be run on at least 1 pin per Spear so 0, 8, 16...   ( could run on all channels,
//* should not take much longer)
//* 
//* On each Spear channel tested,  hook up ADC's using the CHAN_BUS register to 
//* 	MH to GND_REF( MH_SELGP to 0, MH_SEL to 0xc)
//* 	ML to DGS   ( ML_SELGP to 0, ML_SEL to 1)
//* 
//* Measure the voltage on each tested Spear channels with the ADC's.   (all in parallel)
//* Datalog "DGS_nominal"  = - ADC reading (Note that ADC reading is multiplied  x -1 to invert sign)
//* 	Expect = 0V,  Tolerance = +/- 25mV
//* 
//* 
//* Set RLYCTRL1 bits R24 and R26 to enable DGS test circuit (to enable +163mV shift)
//* Measure the voltage on each tested Spear channel with the ADC's.  (all in parallel)
//* Datalog "DGS_shifted"  = - ADC reading (Note that ADC reading is multiplied  x -1 to invert sign)
//* 	Expect = 163mV,  Tolerance = +/- 50mV
//* 
//* Cleanup:
//* Clear  RLYCTRL1 bits R24 and R26 
//* Clear CHAN_BUS
//*
//**********************************************************************************************

LTXC::DCVAPI::DiagStatus GX1_DgsTest::Execute(const utl_IPinML& iPins)
{

	GenericDlog::useRegistry(GX1_ck_Registry);
	GenericDlog::DLogTestTitle("GX1 DGS Chk");

	int			test_id = 0;
	bool		testPassed(true);
	bool		check;

	double expect_nominal = 0.0;
	double llim_nominal   = -0.025;
	double ulim_nominal   =  0.025;
	DiagSupportLib::GetTaskLimits("NOMINAL_LIM",
		/* outputs  */ expect_nominal, llim_nominal, ulim_nominal,
		/* defaults */ expect_nominal, llim_nominal, ulim_nominal);

	double expect_shift = 0.163;
	double llim_shift   = 0.113;
	double ulim_shift   = 0.213;
	DiagSupportLib::GetTaskLimits("SHIFT_LIM",
		/* outputs  */ expect_shift, llim_shift, ulim_shift,
		/* defaults */ expect_shift, llim_shift, ulim_shift);

	// Pick one channel per Spear
	PinGroupFilter	filtGrpBy8(iPins, 8); 
	utl_IPinML 		testedPins(filtGrpBy8.PinMLGroup());

	const Core::Resource	rsrc(testedPins.GetFilteredTesterBusResource());
   	Core::HWContext			&adc_hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
   	Core::Register			&reg(adc_hwc.getRegister());

	FloatS1D		meas_gnd(testedPins.GetNumPins(), 0.0);
	FloatS1D		meas_dgs(testedPins.GetNumPins(), 0.0);
	FloatS1D		meas_shf(testedPins.GetNumPins(), 0.0);

	GX1DcvUtil::selectAdcMeasTarget(testedPins, PpmuToAdc, PMU_MH_GND_REF, PpmuToAdc, PMU_GND_REF);
	MicroSecDelay::wait(300);
	
	GX1DcvUtil::readADCVoltageMeasure(testedPins, SAMPLE_COUNT, meas_gnd, 0.0);

	GX1DcvUtil::selectAdcMeasTarget(testedPins, PpmuToAdc, PMU_MH_GND_REF, PpmuToAdc, PMU_DGS);
	MicroSecDelay::wait(300);

	GX1DcvUtil::readADCVoltageMeasure(testedPins, SAMPLE_COUNT, meas_dgs, 0.0);

	int		index = 0;
	for (RsrcItemIter rItr(rsrc); !rItr.atEnd(); ++rItr)
	{
		int 	chan	= rItr.getInstrRelativeId();
		int 	slot	= rItr.getSlotId();
		bool	check;
		
		check = GenericDlog::DLog(test_id + 100, slot, chan, 
									meas_gnd[index] - meas_dgs[index], 
									expect_nominal, llim_nominal, ulim_nominal,
   		 							DCV::DLOG_SCALE_AUTO,
									DCV::DLOG_UNIT_VOLT, "DGS vs Ground");
		testPassed &= check;
		index++;
	}

	for (Core::SlotRsrcIter slotItr(rsrc); !slotItr.atEnd(); ++slotItr)
	{
		int slot = slotItr.getSlotId();                
		Core::Instrument *instr(TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));

		//**************************************************************
		// RLYCTRL1 are on SEG1 only
		//**************************************************************
		Core::RegisterBus &regBus(instr->getRegisterBusByIndex(/*segment*/1));
		reg.setRegisterBus(regBus);

		unsigned int	reg_data = 0;

		for (Core::RsrcItemIter rItr(rsrc); !rItr.atEnd(); ++rItr)
		{
			int sl	= rItr->getSlotId();

			if (sl == slot)
			{
				reg_data = RLYCTRL1_R26_WE | RLYCTRL1_R26 | RLYCTRL1_R24_WE | RLYCTRL1_R24;
			}
		}

		reg.write(STG::RLYCTRL1, reg_data | RLYCTRL1_DIRTY); // Start shifting out
	}
	MicroSecDelay::wait(300);

	GX1DcvUtil::readADCVoltageMeasure(testedPins, SAMPLE_COUNT, meas_shf, 0.163);

	index = 0;
	for (RsrcItemIter rItr(rsrc); !rItr.atEnd(); ++rItr)
	{
		int 	chan	= rItr.getInstrRelativeId();
		int 	slot	= rItr.getSlotId();
		bool	check;
		
		check = GenericDlog::DLog(test_id + 200, slot, chan, 
									meas_dgs[index] - meas_shf[index], 
									expect_shift, llim_shift, ulim_shift,
   		 							DCV::DLOG_SCALE_AUTO,
									DCV::DLOG_UNIT_VOLT, "DGS Shift");
		testPassed &= check;
		
		index++;
	}

	// Restore RLTCTRL1
	for (Core::SlotRsrcIter slotItr(rsrc); !slotItr.atEnd(); ++slotItr)
	{
		int slot = slotItr.getSlotId();                
		Core::Instrument *instr(TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));

		//**************************************************************
		// RLYCTRL1 are on SEG1 only
		//**************************************************************
		Core::RegisterBus &regBus(instr->getRegisterBusByIndex(/*segment*/1));
		reg.setRegisterBus(regBus);

		unsigned int	reg_data = 0;

		for (Core::RsrcItemIter rItr(rsrc); !rItr.atEnd(); ++rItr)
		{
			int sl	= rItr->getSlotId();

			if (sl == slot)
			{
				reg_data = RLYCTRL1_R26_WE | RLYCTRL1_R24_WE;
			}
		}

		reg.write(STG::RLYCTRL1, reg_data | RLYCTRL1_DIRTY); // Start shifting out
	}

	GX1DcvUtil::selectAdcMeasTarget(testedPins, PpmuToAdc, NO_CONNECTION, PpmuToAdc, NO_CONNECTION);

	MicroSecDelay::wait(300);

	return testPassed ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;

}; // end Spearlet_DutIo::Execute()
