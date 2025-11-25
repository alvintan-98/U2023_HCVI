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
//* Module:  VThctlEventBusTest.cxx
//*
//* Purpose: Test event bus to all the slots
//*
//* History:
//*          03/08/2016 - Created.
//*
//*************************************************************************************

#include "VThctlEventBusTest.h"
#include "XDB/Phoenix/derived/registers/PHX_VTAP.h"                  //for VTAP XDB info
#include "system/diag/SYSTEMDiag.h"
#include "core/instrument_generic/generic/InstrumentModule.h"
#include "core/instrument_generic/generic/Instrument.h"
#include "core/testerbus/manager/TesterBusIf.h"
#include "core/testerbus/hwaccess/HWContext.h"
#include "TestIDRegistry.h"			// for localRegistry[]
#include "testerbus/manager/InstrumentTable.h"


using namespace DCV;
using namespace UTL;        // For Unison data typeETST_CSR
using namespace LTXC;
using namespace LTXC::Core; 
using namespace LTXC::PHX_VTAP::SEG2::VTMC;
using namespace LTXC::PHX_VTAP::SEG1::VTMC; //for SRX_SLOT
using namespace LTXC::PHX_VTAP::SEG0::VTMC; //for ETFRCERR, ETFRCXOR, ETPRBS, ETST_CSR,

using namespace std;

#define FAULT_INJECTION_ENABLE      0

//***************************************************************************************
//* The following code is the temporary statements, they should be removed or replaced
// *in the future.
//***************************************************************************************
const	int			CAGE_1_FIRST_SLOT	= IMA_BASE_SLOT[0];
const	int			CAGE_1_LAST_SLOT	= IMA_BASE_SLOT[0] + 30;
const	int			CAGE_2_FIRST_SLOT	= IMA_BASE_SLOT[1];
const	int			CAGE_2_LAST_SLOT	= IMA_BASE_SLOT[1] + 30;

//***************************************************************************************
//* End of temp code
//***************************************************************************************

//***************************************************************************************
//* The test will check the connectivities of event bus on the backplane.
//*
//* Since the event bus line is uni-direction bus lines, the test will be
//* partioned into two parts to cover both directions.
//* (1) Check the event bus from CPI of each available slot to THCTL.
//* (2) Check the event bus from THCTL to the CPI of each available slot.
//* 
//* This test only covers the event bus lines within the bucket. The event bus 
//* line checking between the buckets will be covered by the other test.
//***************************************************************************************
void 
ThEventBusTask:: DCVTaskExecute()        // Used to execute a Task
{

	int			    error;
	int			    test_slot;
	int			    start_slot;
	int			    thctl_slot;
	int			    end_slot;

    unsigned int    point;
    unsigned int    reg_data        = 0;
    unsigned int    status          = 0;
	int			    pin				= 1;
    bool            installed       = false;
    bool            inst_slot[31]   = { false, false, false, false, false,
                                        false, false, false, false, false,
                                        false, false, false, false, false,
                                        false, false, false, false, false,
                                        false, false, false, false, false,
                                        false, false, false, false, false,
                                        false,
                                    };
	char		    comment[256];

    StringS         name;

	const double	master_clock_delta	= 0.5e6;
	const int	    AUTO_INCREMENT		= 100;

    const bool      slot_event      	= false;
    const bool      event_switch    	= true;

    int             test_id;

   	ostringstream slotName;

	m_dlog->useRegistry(localRegistry);
	m_dlog->DLogTestTitle("Event Bus Test");

	Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
	Core::Register &reg(hwc.getRegister());

	//Get all pins that match the Hardware Type Attribute in Task Description
	const utl_IPinML taskConfiguredIPinML = GetTaskConfiguredPins();

	SetSlotsToTest(taskConfiguredIPinML);  //Get slots to test from input pins.

	double master_clock_save 	= LTXC::Core::TesterBusIf().getMasterClockFreq();
	double master_clock			= master_clock_save;

	int first_thctl_slot=30;
	//find the first available thctl.
	for (int slot = 0; slot < MAX_PHX_SLOTS; slot++){
		StringS name;

		if (!TestSlot(slot)) continue;

		if (slot == FIRST_THCTL_SLOT) {
			first_thctl_slot	= FIRST_THCTL_SLOT;
			break;
		}
		else if (slot == SECOND_THCTL_SLOT) {
			first_thctl_slot	= SECOND_THCTL_SLOT;
			break;
		}
	}

	//*************************************************************
	//* Setup for the status checking of master clock frequency
	//*************************************************************
	slotName << "Slot" << first_thctl_slot;
	LTXC::Core::Resource thcRsrc(slotName.str());
	LTXC::Core::Instrument &thcInstr(thcRsrc.getInstrument());
	
	for (int loop = 0; loop < 3; loop++)
	{

		// First loop tests the bus using the original freqency setting.
		if (loop != 0)
		{
			LTXC::Core::TesterBusIf().setMasterClockFreq(master_clock, static_cast<int64_t>(0));
			hwc.usDelay() |= reg.getTag(250000).get();
			hwc.usDelay().wait();  // wait for delay to complete
		}

		//*************************************************************
		//* Check the status of the master clock frequency setting.
		//*************************************************************
		const std::string &clkRef50State(thcInstr.getModule("EVS").getAttributeValue("ClkRef50"));
		if (clkRef50State != "OK")
		{
			m_dlog->DLogFailMessage(first_thctl_slot, 1, 1, "", 
                                    "Frequency changing on Clock50Ref failed.");
		}

		for (int slot = 1; slot < MAX_PHX_SLOTS; slot++)
		{
        	StringS name;

			if (!TestSlot(slot)) continue;

			if (slot == FIRST_THCTL_SLOT)
			{
				start_slot 	= CAGE_1_FIRST_SLOT+1; // Slot0 is a virtual slot. Reserved for SDU3
				end_slot	= CAGE_1_LAST_SLOT;
				thctl_slot	= FIRST_THCTL_SLOT;
			}
			else if (slot == SECOND_THCTL_SLOT)
			{
				start_slot 	= CAGE_2_FIRST_SLOT + 1; // Slot0 is a virtual slot. Reserved for SDU3
				end_slot	= CAGE_2_LAST_SLOT;
				thctl_slot	= SECOND_THCTL_SLOT;
			}

       	 	name = UTL_SYSTEMDIAG::GetInstrumentNameForSlot(thctl_slot);
        	if (name != "PHX_VBP")
        	{
           		continue;
        	}

			Core::Instrument *instr = Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(thctl_slot);
			const unsigned int segment = 2;  // THC FPGA is in bus seg 2
			Core::RegisterBus &regBus(instr->getRegisterBusByIndex(segment)); // need to get the regBus for the current slot
        	test_id = 1;

			for (int n = 0; n <= 30; n++)
			{
        		inst_slot[n] = false;
			}

			//****************************************************************************
    		//* Check instrument availability of each slot.
			//****************************************************************************
        	point = 1;
			for (test_slot = start_slot; test_slot <= end_slot; test_slot++)
			{
				if (UTL_SYSTEMDIAG::GetInstrumentNameForSlot(test_slot) != "")
				{
               		inst_slot[test_slot - start_slot] = true;
					if ((test_slot - start_slot) < 20)
					{
                		reg_data |= point;
					}
            	}
            	point <<= 1;
        	}

      //reg_data |= 0x0100000;  // THCTL must exist
        	reg_data |= 0x1 << 5;  // THCTL must exist

        	UTL_SYSTEMDIAG::WriteRegister(SRX_SLOT,  thctl_slot, 1, reg_data);

			//****************************************************************************
			//****************************************************************************
    		//** The first part will check the event bus from instruments to event 
        	//** switch box.
			//****************************************************************************
			//****************************************************************************
        	for (test_slot = start_slot; test_slot <= end_slot; test_slot++)
        	{
            	if (inst_slot[test_slot - start_slot] == false) continue;

				// Set instrument to transmit PRBS data mode
            	// Source:INSTRUMENT:ETX_CSR --> SRC=2
				UTL_SYSTEMDIAG::SetEventBusTxSource(test_slot, EVSW_PRBS, IntS(1), slot_event);

				// Stop PRBS to send bit stream to the destination in case it is on.
            	// source:INSTRUMENT:ETST_CSR  --> START=0
				UTL_SYSTEMDIAG::SetPrbsGenerator(test_slot, STOP_PRBS, false, slot_event);

            	// According to Tim Alton's inputs, these three register writings must be done here.
	        	UTL_SYSTEMDIAG::WriteRegister(ETFRCERR,  test_slot, 0, 0);
	        	UTL_SYSTEMDIAG::WriteRegister(ETFRCXOR,  test_slot, 0, 0);
	        	UTL_SYSTEMDIAG::WriteRegister(ETPRBS,    test_slot, 0, 1);

				// PRBS starts to send bit stream to the destination
            	// source:INSTRUMENT:ETST_CSR  --> START=1
				UTL_SYSTEMDIAG::SetPrbsGenerator(test_slot, START_PRBS, false, slot_event);

				// Dummy read to ensure start PRBS
	        	UTL_SYSTEMDIAG::ReadRegister(ETST_CSR, test_slot, 0, 1);
        	}

			// Set event switch to PRBS checker mode
        	// thctl:SRX_CSR --> CHKR_SOE=1;CHKR=2
			UTL_SYSTEMDIAG::SetEventBusRxChecker(thctl_slot, RX_PRBS_CHECKER, true, event_switch);

			// The receiving side will stop receive checking after 50 ms
			// or stop on error.
			reg.setRegisterBus( regBus );
			hwc.usDelay() |= reg.getTag(50000).get();
			hwc.usDelay().wait();  // wait for delay to complete
			
#       	if (FAULT_INJECTION_ENABLE)
        	for (test_slot = start_slot; test_slot <= end_slot; test_slot++)
        	{
            	if (inst_slot[test_slot - start_slot] == false) continue;
				UTL_SYSTEMDIAG::SetPrbsGenerator(test_slot, STOP_PRBS, false, slot_event);
        	}
#       	endif

        	// Stop receiving PRBS data
			UTL_SYSTEMDIAG::SetEventBusRxChecker(thctl_slot, RX_NO_CHECKER, false, event_switch);

			// Check event switch receiving error
        	// thctl:SRX_ERR --> read CHKERR
	    	status = UTL_SYSTEMDIAG::ReadRegister(SRX_ERR,  thctl_slot, 1, 0);

        	for (test_slot = start_slot; test_slot <= end_slot; test_slot++)
        	{
            	if (inst_slot[test_slot - start_slot] == false) continue;
		
            	// Stop PRBS bit stream generation
            	// source:INSTRUMENT:ETST_CSR  --> START=0
		    	UTL_SYSTEMDIAG::SetPrbsGenerator(test_slot, STOP_PRBS, false, slot_event);

		    	// Set instrument to normal transmit mode
            	// Source:INSTRUMENT:ETX_CSR --> SRC=0
		    	UTL_SYSTEMDIAG::SetEventBusTxSource(test_slot, EVSW_NORMAL, IntS(1), slot_event);
        	}

        	point = 0x01;
        	for (test_slot = start_slot; test_slot < start_slot + 20; test_slot++)
        	{
            	if (inst_slot[test_slot - start_slot] == false)
            	{
                	point <<= 1;
                	continue;
            	}

            	if (status & point) error = 1;
            	else                error = 0;
            	test_id = AUTO_INCREMENT * test_slot;
				sprintf(comment, "Event bus from slot %d to event switchs(%e Hz)", test_slot, master_clock);
				m_dlog->DLog(test_id, thctl_slot, pin, error, 0, 0, 0,
							DLOG_SCALE_NONE, DLOG_UNIT_INT, comment, 0); 
            	point <<= 1;
        	}

#			if (1) // Event bus between evsw and THCTL is not working now.
        	// This is always true
        	if (inst_slot[30] == true)
        	{
				if (start_slot <= 30) test_slot = FIRST_THCTL_SLOT;
				else				  test_slot = SECOND_THCTL_SLOT;
        //if (status & 0x0100000) error = 1;
        if (status & (0x01 << 5)) error = 1;
            	else                    error = 0;
            	test_id = AUTO_INCREMENT * 21;
				sprintf(comment, "Event bus from slot %d to event switchs(%e Hz)", test_slot, master_clock);
				m_dlog->DLog(test_id, thctl_slot, pin, error, 0, 0, 0,
							DLOG_SCALE_NONE, DLOG_UNIT_INT, comment, 0); 
        	}
#			endif

        	// thctl:SRX_CSR --> Clear CHKERR
			UTL_SYSTEMDIAG::ClearEventBusCheckerStatus(thctl_slot, event_switch);

        	// Reset thctl :SRX_ERR
	    	UTL_SYSTEMDIAG::WriteRegister(SRX_ERR,  thctl_slot, 1, 1);

        
			//**********************************************************************************
			//**********************************************************************************
    		//** The second part of test will test the event bus from event switch box 
			//** to instrument slots. The test can broadcast the PRBS bit stream
			//** from THCTL to all installed instruments on the EVENT_UTL_SYSTEMDIAG::
			//**********************************************************************************
			//**********************************************************************************
			// Stop PRBS to send bit stream to the destination
        	// thctl:STEST_CSR --> START=0
			UTL_SYSTEMDIAG::SetPrbsGenerator(thctl_slot, STOP_PRBS, false, event_switch);

        	// According to Tim Alton's inputs, these three register writings must be done here.
	    	UTL_SYSTEMDIAG::WriteRegister(STFRCERR,  thctl_slot, 1, 0);
	    	UTL_SYSTEMDIAG::WriteRegister(STFRCXOR,  thctl_slot, 1, 0);
	    	UTL_SYSTEMDIAG::WriteRegister(STPRBS,    thctl_slot, 1, 1);

			// PRBS starts to send bit stream to the destination
        	// thctl:STEST_CSR --> START=1
			UTL_SYSTEMDIAG::SetPrbsGenerator(thctl_slot, START_PRBS, false, event_switch);

			// Dummy read to ensure start PRBS
	    	UTL_SYSTEMDIAG::ReadRegister(STEST_CSR, thctl_slot, 1, 1);

			// Set THCTL to transmit PRBS data mode
        	// thctl:STX_CSR --> SRC=2
        	// CWLEE: There are multiple STX_CSR registers existing, the register should
        	//        be one per slot per bucket. Ben White is going yo provide new drivers
        	//        API allow user to program the registers for selected slots.
        	for (test_slot = start_slot; test_slot <= end_slot; test_slot++)
        	{
            	if (inst_slot[test_slot - start_slot] == true)
           		{
               		if (test_slot == thctl_slot)
               		{
                  		UTL_SYSTEMDIAG::SetEventBusTxSource(thctl_slot, EVSW_PRBS, IntS(21), event_switch);
               		}
               		else
               		{
                  		//SPR 137352 - Make sure test_slot is in the 0 - 19 range
                 		int tSlot = (start_slot >= CAGE_2_FIRST_SLOT) ? (test_slot - CAGE_2_FIRST_SLOT) : test_slot; 

                  		UTL_SYSTEMDIAG::SetEventBusTxSource(thctl_slot, EVSW_PRBS, tSlot+1, event_switch);
               		}
            	}
        	}

			for (test_slot = start_slot; test_slot <= end_slot; test_slot++)
			{
				if (inst_slot[test_slot - start_slot])
				{
					// Set instrument to PRBS checker mode
                	// target:ERX_CSR --> CHKR_SOE=1;CHKR=2
					UTL_SYSTEMDIAG::SetEventBusRxChecker(test_slot,
								RX_PRBS_CHECKER, true, slot_event);
				}
			}

			// The receiving side will stop receive checking after 50 ms
			// or stop on error.
			Core::Instrument *instr2 = Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(test_slot);
			Core::RegisterBus &regBus2(instr->getRegisterBusByIndex(segment)); // need to get the regBus for the current slot
			reg.setRegisterBus( regBus2 );
			hwc.usDelay() |= reg.getTag(50000).get();
			hwc.usDelay().wait();  // wait for delay to complete

#       	if (FAULT_INJECTION_ENABLE)
			UTL_SYSTEMDIAG::SetPrbsGenerator(thctl_slot, STOP_PRBS, false, event_switch);
#       	endif

      	// Stop checking PRBS data
			for (test_slot = start_slot; test_slot <= end_slot; test_slot++)
			{
				if (inst_slot[test_slot - start_slot])
				{
					// Set instrument to PRBS checker mode
                	// target:ERX_CSR --> CHKR_SOE=1;CHKR=2
					UTL_SYSTEMDIAG::SetEventBusRxChecker(test_slot,
								RX_NO_CHECKER, false, slot_event);
 				}
			}

			for (test_slot = start_slot; test_slot <= end_slot; test_slot++)
			{
				if (inst_slot[test_slot - start_slot])
				{
					// Check receiving error
                	// target:ERX_CSR --> read CHKERR

					if (UTL_SYSTEMDIAG::GetEventBusCheckerStatus(test_slot, slot_event, true))
					{
						error = 0;
					}
					else
					{
						error = 1;

                    	// target:ERX_CSR --> Clear CHKERR
						UTL_SYSTEMDIAG::ClearEventBusCheckerStatus(test_slot, slot_event);
					}
			
					sprintf(comment, "Event bus from event switchs to slot %d(%e Hz)", test_slot, master_clock);
					test_id = AUTO_INCREMENT * (30 + test_slot - start_slot);
					m_dlog->DLog(test_id, thctl_slot, pin, error, 0, 0, 0,
							DLOG_SCALE_NONE, DLOG_UNIT_INT, comment, 0); 

					// Reset checker mode on register ERX_CSR
					UTL_SYSTEMDIAG::SetEventBusRxChecker(test_slot, RX_NO_CHECKER, false, slot_event);
				}
			}	


			// Set instrument to normal transmit mode
        	// thctl:STX_CSR --> SRC=0
        	for (test_slot = start_slot; test_slot <= end_slot; test_slot++)
        	{
            	if (inst_slot[test_slot - start_slot] == true)
            	{

               		if (test_slot == thctl_slot)
               		{
                  	
					UTL_SYSTEMDIAG::SetEventBusTxSource(thctl_slot, EVSW_NORMAL, IntS(21), event_switch);
               		}
               		else
               		{
                  		//SPR 137352 - Make sure test_slot is in the 0 - 19 range
                  		int tSlot = (start_slot >= CAGE_2_FIRST_SLOT) ? (test_slot - CAGE_2_FIRST_SLOT) : test_slot; 
                  		UTL_SYSTEMDIAG::SetEventBusTxSource(thctl_slot, EVSW_NORMAL, tSlot+1, event_switch);
               		}
            	}
        	}

			// Stop PRBS bit stream generation
        	// thctl:STEST_CSR --> START=0
			UTL_SYSTEMDIAG::SetPrbsGenerator(thctl_slot, STOP_PRBS, false, event_switch);
		}
		master_clock -= master_clock_delta;
	}

	// Restore original Freq.
	LTXC::Core::TesterBusIf().setMasterClockFreq(master_clock_save, static_cast<int64_t>(0));
	hwc.usDelay() |= reg.getTag(500000).get();
	hwc.usDelay().wait();  // wait for delay to complete

	//*************************************************************
	//* Check the status of master clock frequency restoring.
	//*************************************************************
	const std::string &clkRef50State(thcInstr.getModule("EVS").getAttributeValue("ClkRef50"));
	if (clkRef50State != "OK")
	{
		m_dlog->DLogFailMessage(first_thctl_slot, 1, 1, "", 
                                "Restoring Frequency on Clock50Ref failed.");
	}


} // end ThEventBusTask::DCVTaskExecute()
