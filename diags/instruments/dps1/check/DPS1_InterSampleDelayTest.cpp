/*************************************************************************\
* (c) Copyright 2015-2016, LTX-Credence Corporation
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in
*   writing by LTX-Credence, you have no license to use or exploit this
*   program, and all use, disclosure, and/or reproduction is prohibited
*   unless authorized in writing by an officer of LTX-Credence.
*   All Rights Reserved.
\*************************************************************************/

//////////////////////////////////////////////////////////////////////////
//
// Module: DPS1_InterSampleDelayTest.cpp
//
// Purpose: Check the functionality of inter-sample delay 
//
// History:
//  12/23/2015 Cheng-Wei Lee
//      Created
//
//////////////////////////////////////////////////////////////////////////
#include "DPS1_Checker.h"                                       // Class definition (must be first #include)
#include "XDB/Phoenix/derived/registers/PHX_DPS1.h"             // DPS1 registers
#include "dev/PinGroupFilter.h"                                 // PinGroupFilter
#include "core/testerbus/manager/InstrumentTable.h"             // for InstrumentTable
#include "core/instrument_generic/generic/Instrument.h"         // LTXC::Core::Resource::Instrument
#include "core/testerbus/manager/TesterBusIf.h"                 // TesterBusIf
#include "core/testerbus/manager/ThreadInfo.h"
#include "genericDlog.h"                                        // for GenericDlog::
#include "DPS1_Check_TestID_Registry.h"

static const int    NUM_SAMPLES     = 1000;
static const int	SAMPLE_INTERVAL = 2000;			// 2 mS
static const int	WAIT_PERIOD 	= 200000;		// 200 mS
static const int    ABORT_PERIOD    = 2;            // 2 uS

using namespace LTXC;
using namespace LTXC::PHX_DPS1::SEG1::HHOG;
using namespace DCV;
using namespace LTXC::DCVAPI;
using namespace UTL;

LTXC::DCVAPI::DiagStatus DPS1_InterSampleDelayTest::Execute(const utl_IPinML& iPins)
{
	int		test_id = 0;
	bool	is_sim	= LTXC::Core::TesterBusIf().isSimMode();

	GenericDlog::useRegistry(DPS1_ck_Registry);
	GenericDlog::DLogTestTitle("Inter-Sample Delay Chk");

	//const Core::Resource groupRsrc(iPins.GetFilteredTesterBusResource());

	// Define HWContext and register once, before writing to registers.
	Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
	Core::Register &reg(hwc.getRegister());

   	PinGroupFilter filterOnePinPerSlot(iPins, 16);	// Select any available channel on the slot
   	utl_IPinML onePinPerSlot(filterOnePinPerSlot.PinMLGroup());
	SlotIPinMLMap onePinPerSlotMap(filterOnePinPerSlot.SlotPinMLGroupMap());

	SlotIPinMLMap::iterator slotItr;
	for (slotItr = onePinPerSlotMap.begin(); slotItr!= onePinPerSlotMap.end(); slotItr++ )
	{
		int 		slot		= (*slotItr).first;
		utl_IPinML	slot_IPinML = ((*slotItr).second);   
		PinML 		pin 		= UTL_GetPinMLFromPgid(slot_IPinML.GetPgid());

		Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));

		Core::RegisterBus &regBus(instr->getRegisterBusByIndex(/*segment*/1));
		reg.setRegisterBus(regBus);

		reg.write(SAMP_INT, SAMPLE_INTERVAL);			// Set the interval is 2 mS
		reg.write(SAMP_SIZE, SAMP_SIZE_VAL_WE | (NUM_SAMPLES-1));	// Set the number of samples to acquire
		// reg.write(SAMP_CNT, SAMP_CNT_VAL_WE);			// Clear acquired sample count - this is done by the ARM firmware
		hwc.usDelay().wait(reg.getTag(5000).get());		// Wait for 5 mS to make sure all registers are set

		reg.write(MEAS_CSR, MEAS_CSR_SWTRIG | MEAS_CSR_ARM);
		hwc.usDelay().wait(reg.getTag(WAIT_PERIOD).get());	// Wait for 200 mS
		int counter = reg.read(SAMP_CNT);
		if (is_sim)
		{
			counter = WAIT_PERIOD / SAMPLE_INTERVAL;
		}

		int expect	= WAIT_PERIOD / SAMPLE_INTERVAL;

		GenericDlog::DLog(test_id, slot, TR_NO_INT, counter,
									expect, expect * 0.8, expect * 1.2,
    								DCV::DLOG_SCALE_AUTO, DCV::DLOG_UNIT_NONE,
									"Count of the sampling");

		// Abort the measurement to bring the measurement engine back to idle state faster than waiting for the measurement to complete
		reg.write(MEAS_CSR, MEAS_CSR_ABORT);
	    // As per FPGA FS, wait up to 1280nS for the abort to complete
        hwc.usDelay().wait(reg.getTag(ABORT_PERIOD).get());  // Wait for 2 uS

      	reg.write(SAMP_INT, SAMP_INT_VAL_RESET);        // restore the default sample rate
      	reg.write(SAMP_SIZE, SAMP_SIZE_VAL_WE);         // restore the default sample size
      	reg.write(ADC_WPTR, ADC_WPTR_ADR_WE);           // Clear the write pointer for the FPGA internal capture memory
      	//reg.write(SAMP_CNT, SAMP_CNT_VAL_WE);           // Clear the acquired sample count - this is done by the ABORT firmware
      	hwc.usDelay().wait(reg.getTag(5000).get());     // Wait for 5 mS to make sure all registers are set
	}

   	PinML	allPins = UTL_GetPinMLFromPgid(iPins.GetPgid());
	VI.ClearMeasurements(allPins);

	return  DCVAPI::DIAGSTATUS_PASS;

}; // end DPS1_InterSampleDelayTest::Execute()

void DPS1_InterSampleDelayTest::TaskCleanup(const utl_IPinML& iPins)
{
  // Define HWContext and register once, before writing to registers.
  Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
  Core::Register &reg(hwc.getRegister());

  PinGroupFilter filterOnePinPerSlot(iPins, 16);  // Select any available channel on the slot
  utl_IPinML onePinPerSlot(filterOnePinPerSlot.PinMLGroup());
  SlotIPinMLMap onePinPerSlotMap(filterOnePinPerSlot.SlotPinMLGroupMap());

  SlotIPinMLMap::iterator slotItr;
  for ( slotItr = onePinPerSlotMap.begin(); slotItr!= onePinPerSlotMap.end(); slotItr++ )
  {
      int slot = (*slotItr).first;
      Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));

      Core::RegisterBus &regBus(instr->getRegisterBusByIndex(/*segment*/1));
      reg.setRegisterBus(regBus);

      reg.write(SAMP_INT, SAMP_INT_VAL_RESET);        // restore the default sample rate
      reg.write(SAMP_SIZE, SAMP_SIZE_VAL_WE);         // restore the default sample size
      reg.write(ADC_WPTR, ADC_WPTR_ADR_WE);           // Clear the write pointer for the FPGA internal capture memory
      //reg.write(SAMP_CNT, SAMP_CNT_VAL_WE);           // Clear the acquired sample count - this is done by the ABORT firmware
      hwc.usDelay().wait(reg.getTag(5000).get());     // Wait for 5 mS to make sure all registers are set
  }

  PinML	allPins = UTL_GetPinMLFromPgid(iPins.GetPgid());
  VI.ClearMeasurements(allPins);
}
