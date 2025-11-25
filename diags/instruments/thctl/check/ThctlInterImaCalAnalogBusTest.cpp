//*************************************************************************************
//*                                                           
//*          Confidential and Proprietary.  Copyright 2011 by LTXC,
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
//* Module:  ThctlInterImaCalAnalogBusTest.cxx
//*
//* Purpose: Test cal bus and analog bus connections between IMA
//*
//* History:
//*          12/13/2011 - Created.
//*
//*************************************************************************************

#include "ThctlInterImaCalAnalogBusTest.h"
#include "XDB/Phoenix/derived/registers/THCTL.h"
#include "SYSTEMDiag.h"
#include "DcvPmu.h"                     // for g_pmu
#include "TestIDRegistry.h"			// for localRegistry[]
#include "testerbus/hwaccess/HWContext.h"
#include "testerbus/manager/InstrumentTable.h"
#include "instrument_generic/generic/Instrument.h"
#include "testerbus/manager/TesterBusIf.h"

#define ADC_DAC_BUSY_CHECK      1

using namespace DCV;
using namespace UTL; // For Unison data type
using namespace LTXC;
using namespace LTXC::THCTL::SEG2::THC;

const unsigned short	CAL_CHAN			= 1;
const double			vrange				= 16.0;

class ImaRelayClass {
public:
	StringS 			TestedRelay;
	StringS 			LocalPathConnect[5];
	StringS 			RemotePathConnect[5];
	StringS				MeasureConnection[2];	// The relays on the measure path should be closed.
	double				IRange;
	double				IForce;
	double				SecondForce;
	double				ThirdForce;
	double	 			ExpectClose;			// Expected measure voltage when relay is closed.	
	double	 			ExpectOpen;				// Expected measure voltage when relay is opend.
	double	 			LimitHiClose;			// High limit when relay is closed.
	double	 			LimitLoClose;			// Low limit when relay is closed.
	double	 			LimitHiOpen;			// High limit when relay is opened.
	double	 			LimitLoOpen;			// Low limit when relay is opened.
	int	 			    WaitPeriod[6];			// Waiting periods for each stage
}	ImaRelayMatrix[] =
{
	//                                                                                                                                                                                                                           Expected         Close           Open       
	// TestedRelay  LocalPathConnect ---------------------------------------------->    RemotePathConnect --------------------------------------------->    MeasureConnection --------->  IRange    IForce   Second   Third    close   open   ulimit  llimit ulimit  llimit  Delay ----------------->
	{"O_BHS_DHS_N", "IHF_BHF", "R_BHS_BHF",  "O_BHS_DHS_N", "       ",     "       ",   "O_BHS_DHS_N", "R_BHS_BHF",  "R_BHF_BLF", "R_BLF_GND", "       ",   "O_MHF_BHF_N", "O_MLF_GND_N", 1.0e-3,   1.0e-3,  1.0e-6,  1.0e-3,  0.06,   5.5,   0.2,     0.02,  6.5,    4.5,   500, 50, 50, 500, 50, 50},
	{"O_BLS_DLS_N", "IHF_BHF", "R_BHF_BLF",  "R_BLS_BLF",   "O_BLS_DLS_N", "       ",   "O_BLS_DLS_N", "R_BLS_GND",  "       ",   "       ",   "       ",   "O_MHF_BHF_N", "O_MLF_GND_N", 1.0e-3,   1.0e-3,  1.0e-6,  1.0e-3,  0.06,   5.5,   0.2,     0.02,  6.5,    4.5,   500, 50, 50, 500, 50, 50},
	{"R_BHG_DHG",   "IHF_BHF", "R_BHG_DHG",  "O_IHG_BHG_N", "R_BHF_20K",   "R_BLF_GND", "R_BHG_DHG",   "R_BHG_GND",  "       ",   "       ",   "       ",   "O_MHF_BHG_N", "O_MLF_GND_N", 100.0e-6, 50.0e-6, 1.0e-6,  50.0e-6, 0.0,    1.0,   0.02,   -0.02,  1.1,    0.9,   500, 50, 50, 500, 50, 50},
	{"R_BHF_DHI",   "IHF_BHF", "R_BHF_DHI",  "       ",     "       ",     "       ",   "R_BHF_DHI",   "R_BHF_BLF",  "R_BLF_GND", "       ",   "       ",   "O_MHF_BHF_N", "O_MLF_GND_N", 1.0e-3,   1.0e-3,  1.0e-6,  1.0e-3,  0.0,    5.5,   0.02,   -0.02,  6.5,    4.5,   500, 50, 50, 500, 50, 50},
	{"MID_TST",     "XXX_XXX", "XXX_XXX",    "R_BAB4_DAB4", "R_BHS_BAB4",  "       ",   "R_BAB4_DAB4", "R_BHS_BAB4", "R_BHS_BHF", "iR_BHF_BLF","R_BLF_GND", "O_MHF_BHF_N", "O_MLF_GND_N", 1.0e-3,   1.0e-3,  1.0e-6,  1.0e-3,  0.0,    5.5,   0.02,   -0.02,  6.5,    4.5,   500, 50, 50, 500, 50, 50},
	{"R_BAB1_DAB1", "IHF_BHF", "R_BHF_BAB1", "R_BAB1_DAB1", "       ",     "       ",   "R_BLF_BAB1",  "R_BLF_GND",  "       ",   "       ",   "       ",   "O_MHF_BHF_N", "O_MLF_GND_N", 1.0e-3,   1.0e-3,  1.0e-6,  1.0e-3,  0.0,    5.5,   0.02,   -0.02,  6.5,    4.5,   500, 50, 50, 500, 50, 50},
	{"R_BAB2_DAB2", "IHF_BHF", "R_BHS_BHF",  "R_BHS_BAB2",  "R_BAB2_DAB2", "       ",   "R_BLS_BAB2",  "R_BLS_GND",  "       ",   "       ",   "       ",   "O_MHF_BHF_N", "O_MLF_GND_N", 1.0e-3,   1.0e-3,  1.0e-6,  1.0e-3,  0.0,    5.5,   0.02,   -0.02,  6.5,    4.5,   500, 50, 50, 500, 50, 50},
	{"R_BAB3_DAB3", "IHF_BHF", "R_BHF_BAB3", "R_BAB3_DAB3", "       ",     "       ",   "R_BHF_BAB3",  "R_BHF_BLF",  "R_BLF_GND", "       ",   "       ",   "O_MHF_BHF_N", "O_MLF_GND_N", 1.0e-3,   1.0e-3,  1.0e-6,  1.0e-3,  0.0,    5.5,   0.02,   -0.02,  6.5,    4.5,   500, 50, 50, 500, 50, 50},
	{"R_BAB4_DAB4", "IHF_BHF", "R_BHS_BHF",  "R_BAB4_DAB4", "R_BHS_BAB4",  "       ",   "R_BHS_BAB4",  "R_BHS_BHF",  "R_BHF_BLF", "R_BLF_GND", "       ",   "O_MHF_BHF_N", "O_MLF_GND_N", 1.0e-3,   1.0e-3,  1.0e-6,  1.0e-3,  0.0,    5.5,   0.02,   -0.02,  6.5,    4.5,   500, 50, 50, 500, 50, 50},
	{"END_TST",     "XXX_XXX", "XXX_XXX",    "R_BAB4_DAB4", "R_BHS_BAB4",  "       ",   "R_BAB4_DAB4", "R_BHS_BAB4", "R_BHS_BHF", "iR_BHF_BLF","R_BLF_GND", "O_MHF_BHF_N", "O_MLF_GND_N", 1.0e-3,   1.0e-3,  1.0e-6,  1.0e-3,  0.0,    5.5,   0.02,   -0.02,  6.5,    4.5,   500, 50, 50, 500, 50, 50},
};

void 
ThImaCalAnalogBusTask:: DCVTaskExecute()        // Used to execute a Task
{

	StringS			name1;
	StringS			name2;

	unsigned int	slot1;
	unsigned int	slot2;

	double			reading;
	char			comment[256];

	unsigned int	chan			= CAL_CHAN;
	unsigned int    reg_data;

	const int		AUTO_INCREMENT	= 100;

	int             test_id = 0;

	//Get all pins that match the Hardware Type Attribute in Task Description
	const utl_IPinML taskConfiguredIPinML = GetTaskConfiguredPins();

	SetSlotsToTest(taskConfiguredIPinML);  //Get slots to test from input pins.

	int count(0);
	int oneThctlSlot(FIRST_THCTL_SLOT);
	for (int thctl_slot = 0; thctl_slot < MAX_PHX_SLOTS; thctl_slot++)
	{
		if (!TestSlot(thctl_slot)) continue;

		if (thctl_slot == FIRST_THCTL_SLOT) 		count++;
		else if (thctl_slot == SECOND_THCTL_SLOT) 	count++;
		oneThctlSlot = thctl_slot;
	}

	m_dlog->useRegistry(localRegistry);
	m_dlog->DLogTestTitle("Inter IMA Cal and Analog Bus Test");

	if (count != 2) {
		// SPR171237 - clear possible stale failure data from PDB, even if
		// this test would not normally run on a single-IMA system.
		int otherThctlSlot(oneThctlSlot == FIRST_THCTL_SLOT ? SECOND_THCTL_SLOT : FIRST_THCTL_SLOT);
		m_dlog->DLogPassMessage(oneThctlSlot, otherThctlSlot, test_id, "", "");
		return;
	}

	slot1 	= FIRST_THCTL_SLOT;
	slot2 	= SECOND_THCTL_SLOT;
   	UTL_SYSTEMDIAG::UseNominalCalValues(slot1);
   	UTL_SYSTEMDIAG::UseNominalCalValues(slot2);

	Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
	Core::Register &reg(hwc.getRegister());
        Core::Resource thcRsrc("_PHX_THCTL");

	for (int slot = 0; slot < MAX_PHX_SLOTS; slot++)
	{
		if (!TestSlot(slot)) continue;
                if (!thcRsrc.constructMask(false)[slot]) continue;

		if (slot == SECOND_THCTL_SLOT)
		{
			slot1 	= SECOND_THCTL_SLOT;
			slot2 	= FIRST_THCTL_SLOT;
		}
    
		UTL_SYSTEMDIAG::InitDCSubSystem(slot1);
		UTL_SYSTEMDIAG::InitDCSubSystem(slot2);

		Core::Instrument *instr = Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot1);
		const unsigned int segment = 2;  // THC FPGA is in bus seg 2
		Core::RegisterBus &regBus(instr->getRegisterBusByIndex(segment)); // need to get the regBus for the current slot

		Core::Instrument *instr2 = Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot2);
		Core::RegisterBus &regBus2(instr2->getRegisterBusByIndex(segment)); // need to get the regBus for the current slot

		for (int index = 0; ImaRelayMatrix[index].TestedRelay != "END_TST"; index++)
		{
			int		i;

			// Only master IMA requires to test ABUS relays
			if (ImaRelayMatrix[index].TestedRelay == "MID_TST")
			{
				if (slot == FIRST_THCTL_SLOT)
				{
					continue;
				}
				else
				{
					break;
				}
			}


			//*********************************************************************************
			// Connect all the switches, that include testing switches and measuring switches
			//*********************************************************************************

			// Connect local path connection
			for (i = 0; i < 5; i++)
			{
				if (ImaRelayMatrix[index].LocalPathConnect[i] == "       ") break;
				UTL_SYSTEMDIAG::SetRelay(slot1, ImaRelayMatrix[index].LocalPathConnect[i], true);

				reg.setRegisterBus( regBus );
				hwc.usDelay() |= reg.getTag(1000).get();
				hwc.usDelay().wait();  // wait for delay to complete			
			}

			// Connect remote path connection
			for (i = 0; i < 5; i++)
			{
				if (ImaRelayMatrix[index].RemotePathConnect[i] == "       ") break;
				UTL_SYSTEMDIAG::SetRelay(slot2, ImaRelayMatrix[index].RemotePathConnect[i], true);
				reg.setRegisterBus( regBus2 );
				hwc.usDelay() |= reg.getTag(1000).get();
				hwc.usDelay().wait();  // wait for delay to complete			
			}

			// Connect measure path
			for (i = 0; i < 2; i++)
			{
				if (ImaRelayMatrix[index].MeasureConnection[i] == "       ") break;
				UTL_SYSTEMDIAG::SetRelay(slot1, ImaRelayMatrix[index].MeasureConnection[i], true);
				reg.setRegisterBus( regBus );
				hwc.usDelay() |= reg.getTag(1000).get();
				hwc.usDelay().wait();  // wait for delay to complete			
			}

			//*********************************************************************************
			//* Waiting for relays to be settled down
			//*********************************************************************************
			reg.setRegisterBus( regBus );
			hwc.usDelay() |= reg.getTag(ImaRelayMatrix[index].WaitPeriod[0]).get();
			hwc.usDelay().wait();  // wait for delay to complete			
	
			//*********************************************************************************
			//* Force current
			//*********************************************************************************
			UTL_SYSTEMDIAG::SetCurrentForceConfig(slot1, ImaRelayMatrix[index].IForce,
									ImaRelayMatrix[index].IRange);
			reg.setRegisterBus( regBus );
			hwc.usDelay() |= reg.getTag(1000).get();
			hwc.usDelay().wait();  // wait for delay to complete			
			UTL_SYSTEMDIAG::ForceCurrentDAC(slot1, ImaRelayMatrix[index].IForce,
									ImaRelayMatrix[index].IRange);
			reg.setRegisterBus( regBus );
			hwc.usDelay() |= reg.getTag(1000).get();
			hwc.usDelay().wait();  // wait for delay to complete			

			//*********************************************************************************
			//* Waiting for force voltage/current
			//*********************************************************************************
			reg.setRegisterBus( regBus );
			hwc.usDelay() |= reg.getTag(ImaRelayMatrix[index].WaitPeriod[1]).get();
			hwc.usDelay().wait();  // wait for delay to complete			

#           if (ADC_DAC_BUSY_CHECK)
            //*********************************************************************************
            //* Check busy bit to confirm the force is set right
            //*********************************************************************************
            reg_data = UTL_SYSTEMDIAG::ReadRegister(TH_CSR,  slot1, 2, 0);
            if (reg_data & TH_CSR_BSY2)
            {
                m_dlog->DLogFailMessage(slot1, chan, test_id + 10, "Cal Bus Relay Test", 
                                    "DAC busy bit stays on when force is set.");
            }
#           endif

			//*********************************************************************************
			//* Measure voltage from meter when relay is closed
			//*********************************************************************************
   			g_pmu->set_measure_mode_voltage(slot1, chan, vrange);
   			reg.setRegisterBus( regBus );
   			hwc.usDelay() |= reg.getTag(1000).get();
   			hwc.usDelay().wait();  // wait for delay to complete			
   			g_pmu->measure(slot1, chan, &reading);

#           if (ADC_DAC_BUSY_CHECK)
            //*********************************************************************************
            //* Check busy bit to confirm the measurement is valid
            //*********************************************************************************
            reg_data = UTL_SYSTEMDIAG::ReadRegister(TH_CSR,  slot1, 2, 0);
            if (reg_data & TH_CSR_BSY1)
            {
                m_dlog->DLogFailMessage(slot1, chan, test_id + 10, "Cal Bus Relay Test", 
                                    "ADC busy bit stays on when mreasurement is read.");
            }
#           endif

			sprintf(comment, "Testing %s relay under close state.",
										(const char *)(ImaRelayMatrix[index].TestedRelay));
			m_dlog->DLog(test_id, slot1, chan, 
				Core::TesterBusIf().isSimMode() ? ImaRelayMatrix[index].ExpectClose : reading,
				ImaRelayMatrix[index].ExpectClose,
				ImaRelayMatrix[index].LimitLoClose,
				ImaRelayMatrix[index].LimitHiClose,
				DLOG_SCALE_NONE, DLOG_UNIT_VOLT, comment, 6);
            test_id += AUTO_INCREMENT;

			//*********************************************************************************
			//* Change the force value
			//*********************************************************************************
		    UTL_SYSTEMDIAG::SetCurrentForceConfig(slot1, ImaRelayMatrix[index].SecondForce,
									ImaRelayMatrix[index].IRange);

			reg.setRegisterBus( regBus );
			hwc.usDelay() |= reg.getTag(1000).get();
			hwc.usDelay().wait();  // wait for delay to complete			
			UTL_SYSTEMDIAG::ForceCurrentDAC(slot1, ImaRelayMatrix[index].SecondForce,
									ImaRelayMatrix[index].IRange);
			reg.setRegisterBus( regBus );
			hwc.usDelay() |= reg.getTag(1000).get();
			hwc.usDelay().wait();  // wait for delay to complete			
			hwc.usDelay() |= reg.getTag(ImaRelayMatrix[index].WaitPeriod[2]).get();
			hwc.usDelay().wait();  // wait for delay to complete			
			
#           if (ADC_DAC_BUSY_CHECK)
            //*********************************************************************************
            //* Check busy bit to confirm the force is set right
            //*********************************************************************************
            reg_data = UTL_SYSTEMDIAG::ReadRegister(TH_CSR,  slot1, 2, 0);
            if (reg_data & TH_CSR_BSY2)
            {
                m_dlog->DLogFailMessage(slot1, chan, test_id + 10, "Cal Bus Relay Test", 
                                    "DAC busy bit stays on when force is set.");
            }
#           endif
	
			//*********************************************************************************
			//* Open tested relay and wait for ready
			//*********************************************************************************
			UTL_SYSTEMDIAG::SetRelay(slot1, ImaRelayMatrix[index].TestedRelay, false);
			reg.setRegisterBus( regBus );
			hwc.usDelay() |= reg.getTag(ImaRelayMatrix[index].WaitPeriod[3]).get();
			hwc.usDelay().wait();  // wait for delay to complete			

			//*********************************************************************************
			//* Set the force value when relay is opened
			//*********************************************************************************
		    UTL_SYSTEMDIAG::SetCurrentForceConfig(slot1, ImaRelayMatrix[index].ThirdForce,
									ImaRelayMatrix[index].IRange);
			reg.setRegisterBus( regBus );
			hwc.usDelay() |= reg.getTag(1000).get();
			hwc.usDelay().wait();  // wait for delay to complete			
			UTL_SYSTEMDIAG::ForceCurrentDAC(slot1, ImaRelayMatrix[index].ThirdForce,
									ImaRelayMatrix[index].IRange);
			reg.setRegisterBus( regBus );
			hwc.usDelay() |= reg.getTag(1000).get();
			hwc.usDelay().wait();  // wait for delay to complete			

				// This waiting period is applied only when there is third force value
			hwc.usDelay() |= reg.getTag(ImaRelayMatrix[index].WaitPeriod[4]).get();
			hwc.usDelay().wait();  // wait for delay to complete			

#           if (ADC_DAC_BUSY_CHECK)
            //*********************************************************************************
            //* Check busy bit to confirm the force is set right
            //*********************************************************************************
            reg_data = UTL_SYSTEMDIAG::ReadRegister(TH_CSR,  slot1, 2, 0);
            if (reg_data & TH_CSR_BSY2)
            {
                m_dlog->DLogFailMessage(slot1, chan, test_id + 10, "Cal Bus Relay Test", 
                                    "DAC busy bit stays on when force is set.");
            }
#           endif
	
			//*********************************************************************************
			//* Measure voltage from meter when relay is opened
			//*********************************************************************************
   			g_pmu->set_measure_mode_voltage(slot1, chan, vrange);
			reg.setRegisterBus( regBus );
			hwc.usDelay() |= reg.getTag(1000).get();
			hwc.usDelay().wait();  // wait for delay to complete			
   			g_pmu->measure(slot1, chan, &reading);

#           if (ADC_DAC_BUSY_CHECK)
            //*********************************************************************************
            //* Check busy bit to confirm the measurement is valid
            //*********************************************************************************
            reg_data = UTL_SYSTEMDIAG::ReadRegister(TH_CSR,  slot1, 2, 0);
            if (reg_data & TH_CSR_BSY1)
            {
                m_dlog->DLogFailMessage(slot1, chan, test_id + 10, "Cal Bus Relay Test", 
                                    "ADC busy bit stays on when mreasurement is read.");
            }
#           endif

			sprintf(comment, "Testing %s relay under open state.",
										(const char *)(ImaRelayMatrix[index].TestedRelay));
			m_dlog->DLog(test_id, slot1, chan,
				Core::TesterBusIf().isSimMode() ? ImaRelayMatrix[index].ExpectOpen : reading,
				ImaRelayMatrix[index].ExpectOpen,
				ImaRelayMatrix[index].LimitLoOpen,
				ImaRelayMatrix[index].LimitHiOpen,
				DLOG_SCALE_NONE, DLOG_UNIT_VOLT, comment, 6);
            test_id += AUTO_INCREMENT;

			//*********************************************************************************
			//* Ground the circuit to discharge  -- Close IHF_GND
			//*********************************************************************************
			UTL_SYSTEMDIAG::SetRelay(slot1, "IHF_BHF", false);
	
			reg.setRegisterBus( regBus );
			hwc.usDelay() |= reg.getTag(ImaRelayMatrix[index].WaitPeriod[5]).get();
			hwc.usDelay().wait();  // wait for delay to complete			

			//*********************************************************************************
			//* Restore all the relays
			//*********************************************************************************
			// disconnect local path connection
			for (i = 0; i < 5; i++)
			{
				if (ImaRelayMatrix[index].LocalPathConnect[i] == "       ") break;
				UTL_SYSTEMDIAG::SetRelay(slot1, ImaRelayMatrix[index].LocalPathConnect[i], false);
				reg.setRegisterBus( regBus );
				hwc.usDelay() |= reg.getTag(1000).get();
				hwc.usDelay().wait();  // wait for delay to complete			

			}
			// disconnect remote path connection
			for (i = 0; i < 5; i++)
			{
				if (ImaRelayMatrix[index].RemotePathConnect[i] == "       ") break;
				UTL_SYSTEMDIAG::SetRelay(slot2, ImaRelayMatrix[index].RemotePathConnect[i], false);
				reg.setRegisterBus( regBus2 );
				hwc.usDelay() |= reg.getTag(1000).get();
				hwc.usDelay().wait();  // wait for delay to complete			
			}
			// disconnect measure path
			for (i = 0; i < 2; i++)
			{
				if (ImaRelayMatrix[index].MeasureConnection[i] == "       ") break;
				UTL_SYSTEMDIAG::SetRelay(slot1, ImaRelayMatrix[index].MeasureConnection[i], false);
				reg.setRegisterBus( regBus );
				hwc.usDelay() |= reg.getTag(1000).get();
				hwc.usDelay().wait();  // wait for delay to complete			
			}

			UTL_SYSTEMDIAG::SetRelay(slot1, "IHF_BHF", false);

			reg.setRegisterBus( regBus );
			hwc.usDelay() |= reg.getTag(ImaRelayMatrix[index].WaitPeriod[0]).get();
			hwc.usDelay().wait();  // wait for delay to complete			
		} // end of for (int index = 0; ImaRelayMatrix[index]

	
	} // end of ima_unit for loop

} // end ThImaCalAnalogBusTask:: DCVTaskExecute() 
