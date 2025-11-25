//*************************************************************************************
//*                                                           
//*          Confidential and Proprietary.  Copyright 2010 by LTXC,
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
//* Module:  ThctlInterImaEventBusTest.cxx
//*
//* Purpose: Test the event bus between IMA unit.
//*
//* History:
//*          07/28/2010 - Created.
//*
//*************************************************************************************

#include "ThctlInterImaEventBusTest.h"
#include "system/diag/SYSTEMDiag.h"
#include "core/instrument_generic/generic/InstrumentModule.h"
#include "core/instrument_generic/generic/Instrument.h"
#include "core/testerbus/hwaccess/HWContext.h"
#include "TestIDRegistry.h"			// for localRegistry[]
#include "testerbus/manager/InstrumentTable.h"

#include "cap/area/CapArea.h"

using namespace DCV;
using namespace UTL; // For Unison data type
using namespace LTXC;
using namespace std;

//***************************************************************************************
//* The test will check the connectivities of event bus between the buckets.
//*
//* This test only covers the event bus lines between the buckets. The event bus 
//* line checking inside of bucket will be covered by the other test.
//***************************************************************************************
void 
ThInterImaEventBusTask::DCVTaskExecute()
{
	char		comment[256];
	IntS		source;
	IntS		target;
	IntS		temp;
    StringS     name1;
    StringS     name2;
    int			instrument_type;
	int			error;
	int			count			= 0;
	int			pin				= 0;

	const int	AUTO_INCREMENT	= 100;

    int         test_id = 0;

	Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
	Core::Register &reg(hwc.getRegister());

	//Get all pins that match the Hardware Type Attribute in Task Description
	const utl_IPinML taskConfiguredIPinML = GetTaskConfiguredPins();

	SetSlotsToTest(taskConfiguredIPinML);  //Get slots to test from input pins.

	int oneThctlSlot(FIRST_THCTL_SLOT);
	for (int thctl_slot = 0; thctl_slot < MAX_PHX_SLOTS; thctl_slot++)
	{
		if (!TestSlot(thctl_slot)) continue;

		if (thctl_slot == FIRST_THCTL_SLOT) 		count++;
		else if (thctl_slot == SECOND_THCTL_SLOT) 	count++;
		oneThctlSlot = thctl_slot;
	}
	
	m_dlog->useRegistry(localRegistry);
	m_dlog->DLogTestTitle("Inter-IMA Event Bus Test");


if (count != 2) {
		// SPR171237 - clear possible stale failure data from PDB, even if
		// this test would not normally run on a single-IMA system.
		int otherThctlSlot(oneThctlSlot == FIRST_THCTL_SLOT ? SECOND_THCTL_SLOT : FIRST_THCTL_SLOT);
		m_dlog->DLogPassMessage(oneThctlSlot, otherThctlSlot, test_id, "", "");
		return;
	}
		
	//**********************************************************************************
   	//* The test will be executed only when the slave IMA exists. The connectivity
	//* checking of event bus line is in the following sequence.
	//* (1) The event bus from master IMA to slave IMA.
	//* (2) The event bus from slave IMA to master IMA.
	//**********************************************************************************
	for (int i = 0; i < 2; i++)
	{
		IntS	slot;

		if (i == 0)
		{
			target = FIRST_THCTL_SLOT;
			source = SECOND_THCTL_SLOT;
		}
		else
		{
			target = SECOND_THCTL_SLOT;
			source = FIRST_THCTL_SLOT;
		}

		Core::Instrument *instr = Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(target);
		const unsigned int segment = 2;  // THC FPGA is in bus seg 2
		Core::RegisterBus &regBus(instr->getRegisterBusByIndex(segment)); // need to get the regBus for the current slot

		// Reset RX prbs
		UTL_SYSTEMDIAG::SetImaEventBusResetPrbs(target, 1, true);
		UTL_SYSTEMDIAG::SetImaEventBusResetPrbs(target, 2, true);
		UTL_SYSTEMDIAG::SetImaEventBusResetPrbs(source, 1, true);
		UTL_SYSTEMDIAG::SetImaEventBusResetPrbs(source, 2, true);

		// Set PRBS mode of source line 0 enabled
		UTL_SYSTEMDIAG::SetImaEventBusTxPrbs(source, PRBS_TRANSMIT_ENABLE, 1, true);
		// Set PRBS mode of source line 1 enabled
		UTL_SYSTEMDIAG::SetImaEventBusTxPrbs(source, PRBS_TRANSMIT_ENABLE, 2, true);

		// Set PRBS mode of source line 0 enabled
		UTL_SYSTEMDIAG::SetImaEventBusRxPrbs(target, PRBS_RECEIVE_ENABLE, 1, true);
		// Set PRBS mode of source line 1 enabled
		UTL_SYSTEMDIAG::SetImaEventBusRxPrbs(target, PRBS_RECEIVE_ENABLE, 2, true);

		// The receiving side will stop receive checking after 50 ms or stop on error.
		reg.setRegisterBus( regBus );
		hwc.usDelay() |= reg.getTag(50000).get();
		hwc.usDelay().wait();  // wait for delay to complete
			
		// Check receiving error on line 0
		if (UTL_SYSTEMDIAG::GetImaEventBusCheckerStatus(target, 1, true, true))
		{
			error = 1;
			UTL_SYSTEMDIAG::ClearImaEventBusCheckerStatus(target, 1, true);
		}
		else
		{
			error = 0;
		}
		sprintf(comment, "Event bus 0 from slot %d THCTL to slot %d THCTL",
							source.GetScalarValue(), target.GetScalarValue());
		m_dlog->DLog(test_id, source, target, error, 0, 0, 0,
							DLOG_SCALE_NONE, DLOG_UNIT_NONE, comment, 0); 
        test_id += AUTO_INCREMENT;

		// Check receiving error on line 1
		if (UTL_SYSTEMDIAG::GetImaEventBusCheckerStatus(target, 2, true, true))
		{
			error = 1;
			UTL_SYSTEMDIAG::ClearImaEventBusCheckerStatus(target, 2, true);
		}
		else
		{
			error = 0;
		}
		sprintf(comment, "Event bus 1 from slot %d THCTL to slot %d THCTL",
							source.GetScalarValue(), target.GetScalarValue());
		m_dlog->DLog(test_id, source, target, error, 0, 0, 0,
							DLOG_SCALE_NONE, DLOG_UNIT_NONE, comment, 0); 
        test_id += AUTO_INCREMENT;

		// Set PRBS mode of source line 0 disabled
		UTL_SYSTEMDIAG::SetImaEventBusTxPrbs(source, PRBS_TRANSMIT_DISABLE, 1, true);
		// Set PRBS mode of source line 1 disabled
		UTL_SYSTEMDIAG::SetImaEventBusTxPrbs(source, PRBS_TRANSMIT_DISABLE, 2, true);

		// Set PRBS mode of source line 0 disabled
		UTL_SYSTEMDIAG::SetImaEventBusRxPrbs(target, PRBS_RECEIVE_DISABLE, 1, true);
		// Set PRBS mode of source line 1 disabled
		UTL_SYSTEMDIAG::SetImaEventBusRxPrbs(target, PRBS_RECEIVE_DISABLE, 2, true);
	}

	// Reset the links betweeen IMA cages
	Cosmos::CapArea::Pointer cmiArea(Cosmos::CapArea::rootArea(""));
	cmiArea->setS("CAP.Config.Reset", "SystemInitialize");

	//*************************************************************
	//* Check the status of Configuration reset.
	//*************************************************************
	ostringstream slotName;

	slotName << "Slot" << FIRST_THCTL_SLOT;
	LTXC::Core::Resource thcRsrc(slotName.str());
	LTXC::Core::Instrument &thcInstr(thcRsrc.getInstrument());
	const std::string &imaAlignState(thcInstr.getModule("EVS").getAttributeValue("ImaAlignment"));
	if (imaAlignState != "OK")
	{
		m_dlog->DLogFailMessage(FIRST_THCTL_SLOT, 0, test_id, "", 
                                "Inter-IMA event bus alignment failed.");
	}

} // end ThInterImaEventBusTask::DCVTaskExecute()
