
/*************************************************************************\
* (c) Copyright 2014, LTX-Credence Corporation                            *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

//////////////////////////////////////////////////////////////////////////
//
// Module: GX1_ClampCurrentCal.cpp
//
// Purpose: Do PPMU clamp current calibration.
//
// History:
//          12/12/2014   Rev. 1.0  Created
//
//////////////////////////////////////////////////////////////////////////

#include "GX1_ClampCurrentCal.h"
#include "dev/PinGroupFilter.h"                                 // DCVAPI::PinGroupFilter
#include "../common/GX1_CalSupport.h"
#include "../common/GX1PpmuTestSupport.h"
#include "support_lib/gx_config_support/cal_support/GX1BoardCalData.h"
#include "UDSDiagSupport.h"                                     // DiagSupportLib::GetTaskParameter
#include "core/testerbus/manager/InstrumentTable.h"             // for InstrumentTable
#include "genericDlog.h"                                        // for GenericDlog::
#include "GX1_CalIDRegistry.h"
#include "../common/GX1_DiagUtil.h"                             // for GX1DcvUtil
#include "dev/UTLDriverManager.h"

#include <math.h>

using namespace LTXC;
using namespace DCV;
using namespace DCV::GX1;
using namespace LTXC::DCVAPI;
using namespace DCVAPI;
using namespace Core;
using namespace UTL;
using namespace PHX_GX1;
using namespace	LTXC::PHX_GX1;
using namespace	LTXC::PHX_GX1::SEG1;

static const int	SAMPLE_COUNT    = 30;
static const int	CAL_LEVEL_COUNT = 8;
static const int	VRF_LEVEL_COUNT = 1;
static const double CLAMP_VAL		= 13.5e-3;

//------------------------------------------------------------------------
// Support functions/variables
//------------------------------------------------------------------------

void
GX1_ClampCurrentCal::InitParams(const utl_IPinML& /*iPins*/)
{

   DCVAPI::DiagSupportAPI::GetCharParameter("Verbose",     verbose);
}

void
GX1_ClampCurrentCal::GetParams()
{
   DCVAPI::DiagSupportAPI::GetCharParameter("Verbose",     verbose);
}


//*********************************************************************************************
//*
//*********************************************************************************************
LTXC::DCVAPI::DiagStatus GX1_ClampCurrentCal::Execute(const utl_IPinML& iPins)
{
    bool		status		= true;
	bool		is_cal		= false;
	bool		is_vrf		= false;
	bool		is_sim;
	bool		loadResDefaults = false;
	int			level_count;
	int			test_id 	= 0;
	int			res_map[5]  = {0, 2, 3, 5, 7};
	double		expect_value= 0.0;
	GX1DcvUtil *dcv_util	= GX1DcvUtil::getInstance();

	std::string taskName 	= DCVAPI::DiagSupportAPI::GetExternalName();

   	PinML 		allPins 	= UTL_GetPinMLFromPgid(iPins.GetPgid());
	char		message1[132];

    GetParams();

	ulim = 0.0;
	llim = 0.0;

	DiagSupportLib::GetTaskLimits("CLAMP_I_OFFSET",
		/* outputs  */ expect_value, llim, ulim,
		/* default  */ expect_value, llim, ulim);

    GenericDlog::useRegistry(localRegistry);

	if(taskName.compare("Clamp Current Cal") == 0)
	{
		GenericDlog::DLogTestTitle("Clamp Current Cal");
		sprintf(message1, "Clamp Current Cal");
		level_count = CAL_LEVEL_COUNT;
		is_cal      = true;
	}
	else if(taskName.compare("Clamp Current Vrf") == 0)
	{
		GenericDlog::DLogTestTitle("Clamp Current Vrf");
		sprintf(message1, "Clamp Current Vrf");
		level_count = VRF_LEVEL_COUNT;
		is_vrf      = true;
	}

    UTL_DRIVER_MANAGER *dvrMgr = UTL_DRIVER_MANAGER::GetDriverManager();
    is_sim = dvrMgr->isSimulator();

    GX1PpmuCICalfactors data;

	utl_IPinML 	testPins = iPins; 
	if ((is_cal) || (is_vrf))
	{
		PinML allPinlist = UTL_GetPinMLFromPgid(iPins.GetPgid());

		// Since the cal requires testing in pair of channels, the foloowing block is used
		// to get rid off those unpaired channels from the pin lists
		for (int chan = 0; chan < PHX_GX1::MAX_CHANNELS_PER_BOARD; chan+=2)
		{
	    	PinGroupFilter	filtGrpOnePinBySlot_0(iPins, PHX_GX1::MAX_CHANNELS_PER_BOARD, chan);
   		 	PinGroupFilter	filtGrpOnePinBySlot_1(iPins, PHX_GX1::MAX_CHANNELS_PER_BOARD, chan + 1);

			utl_IPinML		pinInfoGrpBySlot_0(filtGrpOnePinBySlot_0.PinMLGroup());
			utl_IPinML		pinInfoGrpBySlot_1(filtGrpOnePinBySlot_1.PinMLGroup());

			PinML 			test_pins_0	= UTL_GetPinMLFromPgid(pinInfoGrpBySlot_0.GetPgid());
			PinML 			test_pins_1	= UTL_GetPinMLFromPgid(pinInfoGrpBySlot_1.GetPgid());

			int				pin_count_0	= pinInfoGrpBySlot_0.GetNumPins();
			int				pin_count_1	= pinInfoGrpBySlot_1.GetNumPins();

			if (pin_count_0 != pin_count_1)
			{
				allPinlist = allPinlist - test_pins_0;
				allPinlist = allPinlist - test_pins_1;
			}
		}
		testPins = UTL_GetInternalPinML(allPinlist);
	}

	if (is_cal)
	{
		data.GX1InitCal(testPins);
    	data.pinInfoStatusData1D.assign(testPins.GetNumPins(), DCV::PinInfoStatusData());
	}

	//*****************************************************************************
	//* Get cal resistor values from calfile container for cal resistor values
	//*****************************************************************************

	typedef std::vector<double> resVal1D;
	std::map<int, resVal1D> resValMap;

	// Pick one channel per board for each loop
    PinGroupFilter filtGrp(testPins, MAX_CHANNELS_PER_BOARD);
    SlotIPinMLMap slotPinGrpMap(filtGrp.SlotPinMLGroupMap());

    Cosmos::ConstArrayOfDouble defaultResVal;

    SlotIPinMLMap::iterator slotItr;

	if (is_sim)
	{
		loadResDefaults = true;
	}

	Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
	Core::Register &reg(hwc.getRegister());

	//*******************************************************
	// Collect the values of cal resistors
	//*******************************************************
	double	rdata[RESISTOR_MAX][100];

	for (slotItr = slotPinGrpMap.begin(); slotItr!= slotPinGrpMap.end(); slotItr++ )
	{
		int 		thisSlot = (*slotItr).first;
		Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(thisSlot));
		PHX_GX1::GX1BoardCalData &caldata(PHX_GX1::GX1BoardCalData::reference(instr->getInstrInfo(),
											InstrCal::FIELD_CAL));

		if (loadResDefaults)
		{
			defaultResVal = caldata.adcTransfer.getDefaultResistor();
		}

		for(int resIdx = 0; resIdx < RESISTOR_MAX; resIdx++)
		{
			if(loadResDefaults)
			{
				// defaultResVal1D[resIdx] = defaultResVal[resIdx];
				rdata[resIdx][thisSlot] = defaultResVal[resIdx];
			}
			else
			{
				rdata[resIdx][thisSlot] = caldata.adcTransfer.resistor.accessElement()[resIdx].getD();
			}
		}
		loadResDefaults = false;
	}

	//***********************************************************************
	// Current clamp start from here
	//***********************************************************************
	// Turn off and disconnect the driver from all channels
	DIGITAL.SetDriveMode(allPins, DIGITAL_DRV_MODE_OFF);
	DIGITAL.SetLoadMode(allPins, DIGITAL_LD_MODE_OFF);
	DIGITAL.Disconnect(allPins, DIGITAL_DCL_TO_DUT);

	// Setup PPMU compensation
	GX1DcvUtil::setPpmuComp(testPins, true, false);

	VI.SetMeasureIRange(allPins, 2.0e-3);
	VI.SetClampsI(allPins, CLAMP_VAL);
	VI.SetClampsV(allPins, 5.6, -1.6);

	VI.ForceI(allPins, 0.0, 2.0e-3);
	GX1DcvUtil::enableVClamp(testPins, true);
	GX1DcvUtil::selectAdcMeasTarget(testPins, PpmuToAdc, NO_CONNECTION, PpmuToAdc, NO_CONNECTION);	// 0x0000
	// Open all switch B
	GX1DcvUtil::connectPpmuToPeCalBusSense(testPins, false, 0);

	//*********************************************************
	//* Loop on one channel per board 
	//*********************************************************
	int	vec_index = 0;
	for (int chan = 0; chan < PHX_GX1::MAX_CHANNELS_PER_BOARD; chan+=2)
	{
    	PinGroupFilter	filtGrpOnePinBySlot_0(testPins, PHX_GX1::MAX_CHANNELS_PER_BOARD, chan);
    	PinGroupFilter	filtGrpOnePinBySlot_1(testPins, PHX_GX1::MAX_CHANNELS_PER_BOARD, chan + 1);

		utl_IPinML		pinInfoGrpBySlot_0(filtGrpOnePinBySlot_0.PinMLGroup());
		utl_IPinML		pinInfoGrpBySlot_1(filtGrpOnePinBySlot_1.PinMLGroup());

		PinML 			test_pins_0	= UTL_GetPinMLFromPgid(pinInfoGrpBySlot_0.GetPgid());
		PinML 			test_pins_1	= UTL_GetPinMLFromPgid(pinInfoGrpBySlot_1.GetPgid());

		int				pin_count_0	= pinInfoGrpBySlot_0.GetNumPins();
		int				pin_count_1	= pinInfoGrpBySlot_1.GetNumPins();
       	if (pin_count_0 == 0) continue;	// Do not have pin in the group
		
		for (int n = 0; n < 2; n++)
		{
			utl_IPinML	local_ipinml;
			utl_IPinML	remote_ipinml;
			PinML		local_testpin;
			PinML		remote_testpin;
			int			pin_count;

			if (n == 0)
			{
				local_ipinml	= pinInfoGrpBySlot_0;
				remote_ipinml	= pinInfoGrpBySlot_1;
				local_testpin	= test_pins_0;
				remote_testpin	= test_pins_1;
				pin_count		= pin_count_0;
			}
			else
			{
				local_ipinml	= pinInfoGrpBySlot_1;
				remote_ipinml	= pinInfoGrpBySlot_0;
				local_testpin	= test_pins_1;
				remote_testpin	= test_pins_0;
				pin_count		= pin_count_1;
			}

			// Connect the tested pins to the force bus
			// Connect switch A  $$
			GX1DcvUtil::connectPpmuToPeCalBusFH(local_ipinml, true);
			// Connect channels to Spear CAL_FH (Switch E) $$ 
			GX1DcvUtil::connectSpearToCalBusForce(local_ipinml, true);

			// Connect to 33.33 Ohm resistor, and LF is connected to ground.
			GX1DcvUtil::connectResistorToCalBus(local_ipinml, ResistorHighConnect::CAL_RESISTOR_33_OHM,
											ResistorLowForce::GND_RLY, ResistorLowSense::LOCAL_CALBUS);
			hwc.usDelay().wait(reg.getTag(1000).get());

			// Connect LS to LF and HS to HF
			// Connect board HF to cal resistor MUX ( Connect R16, R17 or R18) 
			GX1DcvUtil::connectCalBusHfToCalResistor(local_ipinml, true);
			// Connect HF to HS (Connect R06, R07 or R08)
			GX1DcvUtil::connectCalBusSenseToCalResistor(local_ipinml, true);
			// Connect CAL_MH and CAL_ML to adjancent channels (Switch D)
			GX1DcvUtil::connectSpearToCalBusSense(local_ipinml, true);

			// Connect HS and LS to adjacent channel
			// Coonect MH and ML to Adjancent ADC (Switch C)  $$
			GX1DcvUtil::connectPeCalBusSenseToAdc(remote_ipinml, true);

			// Connect switch B  $$
			// GX1DcvUtil::connectPpmuToPeCalBusSense(remote_ipinml, true);

			// Set remote sense mode $$
			// GX1DcvUtil::setRemoteSense(local_ipinml, true);
			GX1DcvUtil::setMvMi(local_ipinml,  1);	// MI
			GX1DcvUtil::setMvMi(remote_ipinml, 0);	// MV

			// Connect ADC to measure $$
			// GX1DcvUtil::selectAdcMeasTarget(local_ipinml, PpmuToAdc, MI_OUTPUT,  PpmuToAdc, PMU_2P25_REF);		// 0x0303
			// GX1DcvUtil::selectAdcMeasTarget(remote_ipinml, PpmuToAdc, DUT_OUTPUT, PpmuToAdc, NO_CONNECTION);	// 0x0100
			GX1DcvUtil::selectAdcMeasTarget(remote_ipinml, PpmuToAdc, NO_CONNECTION, PpmuToAdc, NO_CONNECTION);	// 0x0000

			GX1DcvUtil::setPpmuComp(local_ipinml, true, false);

			VI.ForceV(local_testpin, 5.5);
			// VI.SetMeasureIRange(local_testpin, 2.0e-3);
			// DcvUtils::RegWrite(testPins, STG::TG_PMU_IRNG, 0x8F80, false, 100);//  CWLEE:Truen on all compensation capacitors

	    	VI.Connect(local_testpin, VI_TO_DUT, VI_MODE_LOCAL);
			hwc.usDelay().wait(reg.getTag(500).get()); // This statement is required.

			// FloatS timeout(0.1);
			// VI.SetTimeout(timeout);
			// VI.SetMeasureSamples(local_testpin, SAMPLE_COUNT);  

			double		current_val = CLAMP_VAL;
			FloatS1D	min_readings(pin_count, 999999.99);
			FloatS1D	best_readings(pin_count, 999999.99);
			UnsignedS1D	index(pin_count, 0);
			for (unsigned int level = 0; level < level_count; level++)
			{
				FloatS1D	readings(pin_count, 0.0);
				FloatM1D	measV(pin_count, 0.0);

				if (is_cal)
				{
					GX1DcvUtil::setupIClampLevel(local_ipinml, level);
				}

				hwc.usDelay().wait(reg.getTag(500).get()); // This statement is required.
				
				GX1DcvUtil::readADCVoltageMeasure(remote_ipinml, SAMPLE_COUNT, readings, CLAMP_VAL, true);

				// VI.StartMeasure(remote_testpin,VI_MEASURE_V,VI_MEASURE_AVERAGE);
				// VI.ReadMeasureAverage(remote_testpin, measV, current_val * 33.3);
				// readings = measV[SITE_1];

				if (1)
				{
					int	m = 0;
    				for (utl_IPinMLIter pinIter(local_ipinml.Begin()); !pinIter.End(); ++pinIter)
					{
						bool	check;
						int		slot_id = pinIter->GetBoardSlot();
						int		chan_id = pinIter->GetBoardChannel();

						// Calculate vforce value for each channel
						double resistor_val = rdata[res_map[4]][slot_id];
						readings[m] /= resistor_val;

						if (is_cal)
						{
							char str[80];

							sprintf(str, "Clamp Current readings (Level %d)", level);
							check 	= GenericDlog::DLog(100 + level * 2, slot_id, chan_id,
											readings[m], CLAMP_VAL, llim, ulim,
											DCV::DLOG_SCALE_AUTO, DCV::DLOG_UNIT_AMP, str);
						}
						else if (is_vrf)
						{
							check 	= GenericDlog::DLog(100, slot_id, chan_id,
											readings[m], CLAMP_VAL, llim, ulim,
											DCV::DLOG_SCALE_AUTO, DCV::DLOG_UNIT_AMP, "Clamp Current readings");
						}
						status &= check;
						m++;
					}
				}

				if (is_cal)
				{
					int	m = 0;
	    			for (utl_IPinMLIter pinIter(local_ipinml.Begin()); !pinIter.End(); ++pinIter)
					{
						int			slot_id = pinIter->GetBoardSlot();
						int			chan_id = pinIter->GetBoardChannel();

						if (verbose)
						{
							printf("slot=%d pin=%d level=%d reading=%f\n", slot_id, chan_id, level, readings[m]);
						}
						double	diff = fabs(readings[m] - CLAMP_VAL);
						if (diff < min_readings[m])
						{
							min_readings[m] = diff;
							best_readings[m] = readings[m];
							index[m] = level;
						}
						m++;
					}
				}
			}
			GX1DcvUtil::setPpmuComp(local_ipinml, false, false);
	    	VI.Disconnect(local_testpin);
	
			if (is_cal)
			{
				int	m = 0;
    			for (utl_IPinMLIter pinIter(local_ipinml.Begin()); !pinIter.End(); ++pinIter)
				{
					bool	check;
					int		slot_id = pinIter->GetBoardSlot();
					int		chan_id = pinIter->GetBoardChannel();

					check 	= GenericDlog::DLog(120, slot_id, chan_id,
											best_readings[m], CLAMP_VAL, CLAMP_VAL - 5.0e-3, CLAMP_VAL + 5.0e-3,
											DCV::DLOG_SCALE_AUTO, DCV::DLOG_UNIT_AMP, "Best reading of IClamp");
					status &= check;

					check 	= GenericDlog::DLog(140, slot_id, chan_id,
											index[m], 0, 0, 7,
											DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_INT, "Cal value for ICLamp");
					status &= check;

   	    			data.pinInfoStatusData1D[vec_index].slot   = slot_id;
   	    			data.pinInfoStatusData1D[vec_index].chNum  = chan_id;
					data.pinInfoStatusData1D[vec_index].isPass &= check;
   	    			data.pinInfoStatusData1D[vec_index].expect1D.push_back(0);
					data.pinInfoStatusData1D[vec_index].fixData1D.push_back(0x10 | index[m]);
					vec_index++;

					m++;
				}
			}		// if (is_cal)


			GX1DcvUtil::selectAdcMeasTarget(local_ipinml, PpmuToAdc, NO_CONNECTION,  PpmuToAdc, NO_CONNECTION);
			GX1DcvUtil::selectAdcMeasTarget(remote_ipinml, PpmuToAdc, NO_CONNECTION, PpmuToAdc, NO_CONNECTION);
			GX1DcvUtil::setRemoteSense(local_ipinml, false);
			GX1DcvUtil::connectPpmuToPeCalBusSense(remote_ipinml, false);
			GX1DcvUtil::connectPeCalBusSenseToAdc(remote_ipinml, false);
			GX1DcvUtil::connectSpearToCalBusSense(local_ipinml, false);
			GX1DcvUtil::connectCalBusSenseToCalResistor(local_ipinml, false);
			GX1DcvUtil::connectResistorToCalBus(testPins, ResistorHighConnect::CAL_RESISTOR_DISCONNECT,
							ResistorLowForce::OPEN_RLY, ResistorLowSense::OPEN_RLY);
			GX1DcvUtil::connectCalBusHfToCalResistor(local_ipinml, false);
			GX1DcvUtil::connectSpearToCalBusForce(local_ipinml, false);
			GX1DcvUtil::connectPpmuToPeCalBusFH(local_ipinml, false);

		} 			// for (int n = 0;
	}				// for (int chan = 0;

	GX1DcvUtil::enableVClamp(testPins, false);

	if (is_cal)
	{
		data.GX1CalcAndStoreCal();

		for (int n = 0; n < testPins.GetNumPins(); n++)
		{
     		data.pinInfoStatusData1D[n].expect1D.clear();
			data.pinInfoStatusData1D[n].fixData1D.clear();
		}
	    data.pinInfoStatusData1D.clear();
	}

    if (status == true) {
        return DCVAPI::DIAGSTATUS_PASS;
    } else {
        return DCVAPI::DIAGSTATUS_FAIL;
    }
}
