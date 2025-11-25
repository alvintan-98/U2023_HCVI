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
// Module: GX1_DutIo.cpp
//
// Purpose: GX1 DUT I/O Test
//
// History:
//  07/14/2014
//      Created
//
//////////////////////////////////////////////////////////////////////////

#include "GX1_Checker.h"                                        // Class definition (must be first #include)
#include "UnisonDiag.h"                                         // For utl_IPinML, FloatS1D
#include "UDSDiagSupport.h"                                     // DiagSupportLib::GetTaskLimits
#include "dev/PinGroupFilter.h"                                 // PinGroupFilter
#include "core/testerbus/manager/InstrumentTable.h"             // for InstrumentTable
#include "core/testerbus/manager/TesterBusIf.h"                 // TesterBusIf
#include "core/testerbus/manager/ThreadInfo.h"
#include "core/testerbus/resource/SlotRsrcIter.h"
#include "core/testerbus/resource/RsrcItemIter.h"
#include "genericDlog.h"                                        // for GenericDlog::
#include "GX1_Check_TestID_Registry.h"
#include "../common/GX1_DiagUtil.h"
#include "libdiags/phx_DcvUtil/phx_digitalUtils.h"  			//for MainStreet access.
#include "config/phx_lbrd_mainstreet/GX1_TcalFB.h"	// for the GX1_TcalFB::startCounters()
#include "config/phx_gx1/GX1Globals.h"
// #include "dev/UTLTesterBusTranslator.h"                      // UTLTesterBusTranslator

#define	DGS_CHK_ENABLE	1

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

namespace {
    Core::Instrument *lbMod0 = NULL;
    Core::Instrument *lbMod1 = NULL;
    Core::Instrument *curLB = NULL;

    std::map <int, GX1_TcalFB*> fingerMap;

  enum TopHatType { None, Ucst, Psm1, Psm7, Psm8 };

}; // namespace

//**********************************************************************************************
//* Howard's algorithm
//*
//* Starting Point.:
//* Default cal tables have been loaded
//* Spear initialization had completed (most DAC's at 0V)
//* SW ADC cal is not needed (optional)
//* Loadboard Mounted TCAL FB
//* 
//* On each Spear channel tested,  hook up ADC's using the CHAN_BUS register to 
//* 	MH to DUT_OUTPUT( MH_SELGP to 0, MH_SEL to 1 )
//* 	ML to DGS   ( ML_SELGP to 0, ML_SEL to 1)
//* 
//* 
//* Set DRH_REF= 750mV (Vih) ,  DRL_REF =0V (Vil),   VTERM_REF=0V (Vtt)  (use HS mode)
//* Using TGFMT (or appropriate Driver Code)
//* Force all pins to Driver ON,  Data = 0
//* Measure all pins, store as Meas1 per pin
//* 
//* In a loop, one pin at a time for pin list
//* Using TGFMT (or appropriate Driver Code)
//* Force all pins to Driver ON,  Data = 0
//* Force test pin to Driver ON, Data =1
//* wait 100us
//* Measure ADC on test pin, store as Meas 2
//* Datalog Measurement "Meas2-Meas1",  Expect = 60mV,  tolerance = +/- 100mV
//* 	  Note:  I expect Open pin to  Measure 600mV to 800mV
//* 	 Note: could datalog ~ Contact Resistance in ohms, Cr   
//* 			Cr = (Dr *(Vih-16*Vm))/(15*(Vm-Vih))
//*    			Where Cr = Contact Resistance, Vm = Meas2-Meas1,  
//*                                            Dr = Driver resistance, ~ 51 ohms,
//*                                            Vih = DHR_REF, ~0.75V
//* Loop to next pin
//*
//* A speed up of this, (probably not needed) would be to do this in groups of 16 pins
//* matching the tcal nodes  instead of 1 by 1.
//*
//**********************************************************************************************

LTXC::DCVAPI::DiagStatus GX1_DutIo::Execute(const utl_IPinML& iPins)
{

	GenericDlog::useRegistry(GX1_ck_Registry);
	GenericDlog::DLogTestTitle("DUT IO Chk");

	int			test_id = 0;
	bool		testPassed(true);
	TopHatType	cage0TopHatType(None);
	TopHatType	cage1TopHatType(None);
	bool		check;
   	PinML		allPin = UTL_GetPinMLFromPgid(iPins.GetPgid());
	FloatM1D	meas0(iPins.GetNumPins(), 0.0);
	FloatM1D	meas1(iPins.GetNumPins(), 0.0);

	double expect_value 	= 0.06;
	double loLim			= 0.02;
	double hiLim			= 0.150;
	double ucst_expect_value= 0.06;
	double ucst_loLim		= 0.02;
	double ucst_hiLim		= 0.210;
	double psm1_expect_value_A= 0.06;
	double psm1_loLim_A		= 0.02;
	double psm1_hiLim_A		= 0.210;
	double psm1_expect_value_B= 0.06;
	double psm1_loLim_B		= 0.02;
	double psm1_hiLim_B		= 0.210;
	
	bool	 GroupA[192] = {false};
	for(int i = 0; i < 70; i++)
          GroupA[i] = true;
	 
	GroupA[76] = true;
	GroupA[77] = true;	
	GroupA[90] = true;	
	GroupA[91] = true;
	GroupA[104] = true;
	
	
   LTXC::Core::TesterBus::UserSystemTranslator const &translator(LTXC::Core::TesterBusIf().getUserSystemTranslator());
   int const MAX_SLOT_PER_BUCKET = translator.getMaxPhysicalSlotsPerCage();  // 20 for DMDx

	bool foundLimit1 = DiagSupportLib::GetTaskLimits("LIMITS",
		/* outputs  */ expect_value, loLim, hiLim,
		/* defaults */ expect_value, loLim, hiLim);
	bool foundLimit2 = DiagSupportLib::GetTaskLimits("UCST_LIMITS",
		/* outputs  */ ucst_expect_value, ucst_loLim, ucst_hiLim,
		/* defaults */ ucst_expect_value, ucst_loLim, ucst_hiLim);
	bool foundLimit3 = DiagSupportLib::GetTaskLimits("PSM1_LIMITS_GROUPA",
		/* outputs  */ psm1_expect_value_A, psm1_loLim_A, psm1_hiLim_A,
		/* defaults */ psm1_expect_value_A, psm1_loLim_A, psm1_hiLim_A);
	bool foundLimit4 = DiagSupportLib::GetTaskLimits("PSM1_LIMITS_GROUPB",
		/* outputs  */ psm1_expect_value_B, psm1_loLim_B, psm1_hiLim_B,
		/* defaults */ psm1_expect_value_B, psm1_loLim_B, psm1_hiLim_B);

	bool	lb_check_status = true;
	bool isSim = Core::TesterBusIf::isSimMode();

	// Check existance of UCST
	for (int st = 0; st < 62; st++)
	{
		BoolS		exist;
		StringS1D	stype = SYS.GetHardwareType(st, exist);
		if (exist)
		{
			for (RStringS1DIter inst = stype.Begin(); !inst.End(); ++inst)
			{
				if (*inst == "UCST")
				{
					if (st < MAX_SLOT_PER_BUCKET)
					{	
						cage0TopHatType = Ucst;
					}
					else
					{
						cage1TopHatType = Ucst;
					}
				} else if (*inst == "PSM1")
				{
					if (st < MAX_SLOT_PER_BUCKET)
					{	
						cage0TopHatType = Psm1;
					}
					else
					{
						cage1TopHatType = Psm1;
					}
				}else if (*inst == "PSM7")
				{
					if (st < MAX_SLOT_PER_BUCKET)
					{	
						cage0TopHatType = Psm7;
					}
					else
					{
						cage1TopHatType = Psm7;
					}
				}else if (*inst == "PSM8")
				{
					if (st < MAX_SLOT_PER_BUCKET)
					{	
						cage0TopHatType = Psm8;
					}
					else
					{
						cage1TopHatType = Psm8;
					}
				}
			}
		}
	}

	//************************************************************************
	//* Verify the proper finger cards are mounted.
	//************************************************************************
#if (1)
	const Core::Resource slotRsrc(iPins.GetFilteredTesterBusResource());
	for(Core::SlotRsrcIter slotItr(slotRsrc); !slotItr.atEnd(); ++slotItr)
	{
		int slot = slotItr.getSlotId();
		int modNum = (slot < 32) ? 0 : 1;

		switch (modNum)
		{
			case 0:
				if (lbMod0 == NULL)
				{
					lbMod0 = Phx_digitalUtils::getMainStreet(0);
				}
				curLB = lbMod0;
				break;
			case 1:
				if (lbMod1 == NULL)
				{
					lbMod1 = Phx_digitalUtils::getMainStreet(1);
				}
				curLB = lbMod1;
				break;
		}

		if (!isSim) {
		if (curLB != NULL)
			{
				if (fingerMap[slot] == NULL)
				{
					fingerMap[slot] = GX1_TcalFB::instance(slot);
					if (fingerMap[slot] == NULL)
					{
						GenericDlog::DLogFailMessage(slot, 0, -1,"Cannot find proper finger card for the slot.","");
						lb_check_status = false;
					}
				}
			}
			else
			{
				GenericDlog::DLogFailMessage(slot, 0, -1,"Cannot find LB for the slot.","");
				lb_check_status = false;
			}
		}
	}
	if ((lb_check_status == false) && (!isSim))
	{
		return DCVAPI::DIAGSTATUS_FAIL;
	}
#endif

	//**********************************************************************************
	//* DUT I/O test starts
	//**********************************************************************************
	GX1DcvUtil::selectAdcMeasTarget(iPins, PpmuToAdc, DUT_OUTPUT, PpmuToAdc, PMU_DGS);
		
	// DIGITAL.SetDriveMode(allPin, DIGITAL_DRV_MODE_HIGH);

	DIGITAL.SetInstrumentMode(allPin, "GX1:PWRMODE:HISPEED");

	DIGITAL.SetVih (allPin, 0.75);
	DIGITAL.SetVil (allPin, 0.0);
	DIGITAL.SetVref(allPin, 0.0);

	// Driver on and data=0
	// GX1DcvUtil::connectDriverToDut(iPins, 1);
	DIGITAL.SetDriveMode(allPin, DIGITAL_DRV_MODE_LOW);
	DIGITAL.Connect(allPin, DIGITAL_DCL_TO_DUT);
	MicroSecDelay::wait(100);

	FloatS timeout(0.1);
	VI.SetTimeout(timeout);
	VI.SetMeasureSamples(allPin, SAMPLE_COUNT);
	VI.SetMeasureMethod(MEASURE_PARALLEL);
	VI.StartMeasure(allPin, VI_MEASURE_V, VI_MEASURE_AVERAGE);
	VI.ReadMeasureAverage(allPin, meas0, 0.0);

	for (int chan = 0; chan < 16; chan++)
	{
   		PinGroupFilter	filtGrpBy16(iPins, 16, chan);
		utl_IPinML		pinInfoGrpBy16(filtGrpBy16.PinMLGroup());
		int				pin_count = pinInfoGrpBy16.GetNumPins();

       	if (pin_count == 0) continue;	// Do not have pin in the group

		PinML testPins = UTL_GetPinMLFromPgid(pinInfoGrpBy16.GetPgid());
		// Set test pins driver on and data=1
		// GX1DcvUtil::connectDriverToDut(pinInfoGrpBy16, 0);
		DIGITAL.SetDriveMode(testPins, DIGITAL_DRV_MODE_HIGH);
		DIGITAL.Connect(testPins, DIGITAL_DCL_TO_DUT);
		MicroSecDelay::wait(100);

		VI.StartMeasure(allPin, VI_MEASURE_V, VI_MEASURE_AVERAGE);
		VI.ReadMeasureAverage(allPin, meas1, psm1_expect_value_A);
		
		int	index = 0;
		for (utl_IPinMLIter  pinItr = iPins.Begin(); !pinItr.End(); ++pinItr) 
		{
			char	message[128];
			int		chan_id = (*pinItr).GetBoardChannel();
			int		slot_id = (*pinItr).GetBoardSlot();
			
			if (chan_id % 16 == chan)
			{
				if (slot_id < MAX_SLOT_PER_BUCKET)
				{
					switch (cage0TopHatType) {
				 	case Psm1:

						if(GroupA[chan_id]) {
						    sprintf(message, "Connectivity check with PSM1 Group A.");
						    check = GenericDlog::DLog(test_id + 30, slot_id, chan_id,
													meas1[SITE_1][index] - meas0[SITE_1][index],
				 									psm1_expect_value_A, psm1_loLim_A, psm1_hiLim_A,
   				 		 							DCV::DLOG_SCALE_AUTO, DCV::DLOG_UNIT_VOLT, message);
						}
						else {
						    sprintf(message, "Connectivity check with PSM1 Group B.");						
						    check = GenericDlog::DLog(test_id + 35, slot_id, chan_id,
													meas1[SITE_1][index] - meas0[SITE_1][index],
				 									psm1_expect_value_B, psm1_loLim_B, psm1_hiLim_B,
   				 		 							DCV::DLOG_SCALE_AUTO, DCV::DLOG_UNIT_VOLT, message);
						}

						break;
				 	case Psm7: // PSM7 has no attenuation. It will have the same limits as PSM1 GroupB
					
						sprintf(message, "Connectivity check with PSM7");						
													check = GenericDlog::DLog(test_id + 45, slot_id, chan_id,
													meas1[SITE_1][index] - meas0[SITE_1][index],
													psm1_expect_value_B, psm1_loLim_B, psm1_hiLim_B,
													DCV::DLOG_SCALE_AUTO, DCV::DLOG_UNIT_VOLT, message);
					       

						break;
				 	case Psm8: // PSM8 has no attenuation. It will have the same limits as PSM1 GroupB
					
						sprintf(message, "Connectivity check with PSM8");						
													check = GenericDlog::DLog(test_id + 55, slot_id, chan_id,
													meas1[SITE_1][index] - meas0[SITE_1][index],
													psm1_expect_value_B, psm1_loLim_B, psm1_hiLim_B,
													DCV::DLOG_SCALE_AUTO, DCV::DLOG_UNIT_VOLT, message);
					       

						break;
					case Ucst:	
						sprintf(message, "Connectivity check with UCST.");

						check = GenericDlog::DLog(test_id + 10, slot_id, chan_id,
													meas1[SITE_1][index] - meas0[SITE_1][index],
				 									ucst_expect_value, ucst_loLim, ucst_hiLim,
   				 		 							DCV::DLOG_SCALE_AUTO, DCV::DLOG_UNIT_VOLT, message);
						break;
					default:
						sprintf(message, "Connectivity check.");

						check = GenericDlog::DLog(test_id, slot_id, chan_id,
													meas1[SITE_1][index] - meas0[SITE_1][index],
				 									expect_value, loLim, hiLim,
   				 		 							DCV::DLOG_SCALE_AUTO, DCV::DLOG_UNIT_VOLT, message);
						break;
					}
				}
				else
				{
					switch (cage1TopHatType) {
				 	case Psm1:

						if(GroupA[chan_id]) {
						    sprintf(message, "Connectivity check with PSM1 Group A.");
						    check = GenericDlog::DLog(test_id + 30, slot_id, chan_id,
													meas1[SITE_1][index] - meas0[SITE_1][index],
				 									psm1_expect_value_A, psm1_loLim_A, psm1_hiLim_A,
   				 		 							DCV::DLOG_SCALE_AUTO, DCV::DLOG_UNIT_VOLT, message);
						}
						else {
						    sprintf(message, "Connectivity check with PSM1 Group B.");						
						    check = GenericDlog::DLog(test_id + 35, slot_id, chan_id,
													meas1[SITE_1][index] - meas0[SITE_1][index],
				 									psm1_expect_value_B, psm1_loLim_B, psm1_hiLim_B,
   				 		 							DCV::DLOG_SCALE_AUTO, DCV::DLOG_UNIT_VOLT, message);
						}
						
						break;
				 	case Psm7:// PSM7 has no attenuation. It will have the same limits as PSM1 GroupB
						sprintf(message, "Connectivity check with PSM7.");						
						check = GenericDlog::DLog(test_id + 45, slot_id, chan_id,
													meas1[SITE_1][index] - meas0[SITE_1][index],
													psm1_expect_value_B, psm1_loLim_B, psm1_hiLim_B,
													DCV::DLOG_SCALE_AUTO, DCV::DLOG_UNIT_VOLT, message);						
						break;
				 	case Psm8:// PSM8 has no attenuation. It will have the same limits as PSM1 GroupB
						sprintf(message, "Connectivity check with PSM8.");						
						check = GenericDlog::DLog(test_id + 55, slot_id, chan_id,
													meas1[SITE_1][index] - meas0[SITE_1][index],
													psm1_expect_value_B, psm1_loLim_B, psm1_hiLim_B,
													DCV::DLOG_SCALE_AUTO, DCV::DLOG_UNIT_VOLT, message);						
						break;
					case Ucst:
						sprintf(message, "Connectivity check with UCST.");

						check = GenericDlog::DLog(test_id + 10, slot_id, chan_id,
													meas1[SITE_1][index] - meas0[SITE_1][index],
				 									ucst_expect_value, ucst_loLim, ucst_hiLim,
   				 		 							DCV::DLOG_SCALE_AUTO, DCV::DLOG_UNIT_VOLT, message);
						break;
					default:
						sprintf(message, "Connectivity check.");

						check = GenericDlog::DLog(test_id, slot_id, chan_id,
													meas1[SITE_1][index] - meas0[SITE_1][index],
				 									expect_value, loLim, hiLim,
   				 		 							DCV::DLOG_SCALE_AUTO, DCV::DLOG_UNIT_VOLT, message);
						break;
					}

				}
				testPassed &= check;
			}

			index++;
		}
		DIGITAL.SetDriveMode(testPins, DIGITAL_DRV_MODE_LOW);
	}
	GX1DcvUtil::selectAdcMeasTarget(iPins, PpmuToAdc, NO_CONNECTION, PpmuToAdc, NO_CONNECTION);

	DIGITAL.SetVih (allPin, 0.0);
	DIGITAL.SetVil (allPin, 0.0);
	DIGITAL.SetVref(allPin, 0.0);

	// Disconnect driver
	// GX1DcvUtil::connectDriverToDut(iPins, 9);
	DIGITAL.Disconnect(allPin, DIGITAL_DCL_TO_DUT);
	MicroSecDelay::wait(100);
	
#	if (DGS_CHK_ENABLE)
	//***********************************************************************************
	//* DGS continuity check starts
	//***********************************************************************************
	PinGroupFilter	filtGrpByBoard(iPins, MAX_CHANNELS_PER_BOARD); 
	utl_IPinML 		testedPins(filtGrpByBoard.PinMLGroup());
	FloatS1D		meas_dgs(testedPins.GetNumPins(), 0.0);

	const Core::Resource	rsrc(testedPins.GetFilteredTesterBusResource());
   	Core::HWContext			&dgs_hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
   	Core::Register			&reg(dgs_hwc.getRegister());

	GX1DcvUtil::selectAdcMeasTarget(testedPins, PpmuToAdc, PMU_MH_GND_REF, PpmuToAdc, PMU_DGS);
	MicroSecDelay::wait(300);
	
	GX1DcvUtil::readADCVoltageMeasure(testedPins, SAMPLE_COUNT, meas_dgs, 0.0);

	int		index = 0;
	for (utl_IPinMLIter  pinItr = testedPins.Begin(); !pinItr.End(); ++pinItr) 
	{
		int		chan  = (*pinItr).GetBoardChannel();
		int		slot  = (*pinItr).GetBoardSlot();
		
		bool check = GenericDlog::DLog(test_id + 400, slot, chan, 
									meas_dgs[index] * (-1.0), 0.0, -30.0e-3, 30.0e-3, 
   		 							DCV::DLOG_SCALE_AUTO,
									DCV::DLOG_UNIT_VOLT, "DGS Continuity vs Ground");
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

	GX1DcvUtil::readADCVoltageMeasure(testedPins, SAMPLE_COUNT, meas_dgs, -0.090);

	index = 0;
	for (utl_IPinMLIter  pinItr = testedPins.Begin(); !pinItr.End(); ++pinItr) 
	{
		int		chan  = (*pinItr).GetBoardChannel();
		int		slot  = (*pinItr).GetBoardSlot();
	
		bool check = GenericDlog::DLog(test_id + 100, slot, chan, 
									meas_dgs[index] * (-1.0), 0.09, 0.06, 0.120,
   		 							DCV::DLOG_SCALE_AUTO,
									DCV::DLOG_UNIT_VOLT, "DGS Continuity Shift");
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
	MicroSecDelay::wait(500);
#	endif	// DGS_CHK_ENABLE

	return testPassed ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;

}; // end Spearlet_DutIo::Execute()
