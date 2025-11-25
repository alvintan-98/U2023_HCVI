
/*************************************************************************\
* (c) Copyright 2015, LTX-Credence Corporation                            *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

//////////////////////////////////////////////////////////////////////////
//
// Module: GX1_DacCtrlCal.cpp
//
// Purpose: Do DAC_CTRL calibration. The cal covers driver DAC settings only currently.
//
// History:
//          02/09/2015   Rev. 1.0  Created
//
//////////////////////////////////////////////////////////////////////////


#include "dev/UTLPropertyManager.h"
#include "GX1_DacCtrlCal.h"                                  // Class definition must be the first #include
#include "../common/GX1_CalSupport.h"
#include "../common/GX1PpmuTestSupport.h"
#include "support_lib/gx_config_support/cal_support/GX1BoardCalData.h"
#include "vector"
#include "string"
#include "DcvApiDiagSupport.h"
#include "core/testerbus/manager/ThreadInfo.h"
#include "core/testerbus/manager/TesterBusIf.h"                 // for TesterBusIf
#include "core/testerbus/resource/RsrcItemIter.h"
#include "genericDlog.h"                  			            // DCV::GenericDlog
#include "GX1_CalIDRegistry.h"
#include "../common/GX1_DiagUtil.h"                             // for GX1DcvUtil

#include <math.h>

using namespace LTXC;
using namespace DCV;
using namespace DCVAPI;
using namespace UTL;
using namespace LTXC::Core;
using namespace LTXC::PHX_GX1::SEG1::PE;
using namespace LTXC::PHX_GX1::SEG1::STG;
using LTXC::Cosmos::MicroSecDelay;

static const double	CEILING 				= 5.70;
static const int	SAMPLE_COUNT 			= 100;

static int	verbose = 0;

enum
{
	LEVEL_VIH = 0,
	LEVEL_VIL,
	LEVEL_VTT,
	LEVEL_DRIVE_MAX
};

static void RecordDacCtl(const utl_IPinML &pins, UnsignedS1D &dac_data)
{
	const Resource rsrc(pins.GetFilteredTesterBusResource());

	// Define HWContext and register once, before writing to registers.
	Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
	Core::Register &reg(hwc.getRegister());

	unsigned int	reg_data;
	unsigned int	mask	= (~DAC_CTRL_OS_DVH) & (~DAC_CTRL_OS_DVL) & (~DAC_CTRL_OS_VTT);
	unsigned int	set_1	= (0x1 << DAC_CTRL_OS_DVH_OFFSET) | (0x1 << DAC_CTRL_OS_DVL_OFFSET) |
							  (0x1 << DAC_CTRL_OS_VTT_OFFSET);
	unsigned int	set_2	= (0x2 << DAC_CTRL_OS_DVH_OFFSET) | (0x2 << DAC_CTRL_OS_DVL_OFFSET) |
							  (0x2 << DAC_CTRL_OS_VTT_OFFSET);

	int		index = 0;
	for (Core::RsrcItemIter rItr(rsrc); !rItr.atEnd(); ++rItr)
	{
		// Push resource into the hardware context for access.
		Core::HWContext::ResourcePusher pushit(hwc, *rItr);
		reg.setResource(hwc.getResource());

		reg_data = reg.read(DAC_CTRL);
		unsigned int reg_data_1 = (reg_data & mask) | set_1;
		unsigned int reg_data_2 = (reg_data & mask) | set_2;
		reg.write(DAC_CTRL, reg_data_1);
		dac_data[index] = reg_data_2;
		index++;
	}

	return;

} 	// end of RecordDacCtl

static void setDacCtl(const utl_IPinML &pins, UnsignedS1D data, 
				GX1LevelDACCalfactors	&cal_data)
{
	const Resource rsrc(pins.GetFilteredTesterBusResource());

	// Define HWContext and register once, before writing to registers.
	Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
	Core::Register &reg(hwc.getRegister());

	int				vec_index = 0;
	unsigned int	reg_data;
	for (Core::RsrcItemIter rItr(rsrc); !rItr.atEnd(); ++rItr)
	{

		int		chan	= rItr.getInstrRelativeId();
		int		slot	= rItr.getSlotId();

		// Push resource into the hardware context for access.
		Core::HWContext::ResourcePusher pushit(hwc, *rItr);
		reg.setResource(hwc.getResource());

		reg.write(DAC_CTRL, data[vec_index] );

		cal_data.pinInfoStatusData1D[vec_index].slot   = slot;
	   	cal_data.pinInfoStatusData1D[vec_index].chNum  = chan;
		cal_data.pinInfoStatusData1D[vec_index].isPass = true;
	   	cal_data.pinInfoStatusData1D[vec_index].expect1D.push_back(0);
		cal_data.pinInfoStatusData1D[vec_index].meas1D.push_back(data[vec_index]);
		vec_index++;
	}

	return;

} 	// end of setDacCtl

void
GX1_DacCtrlCal::InitParams(const utl_IPinML& /*iPins*/)
{
   DCVAPI::DiagSupportAPI::GetCharParameter("Verbose",	verbose);
   DCVAPI::DiagSupportAPI::GetCharParameter("Pre_Cal",	pre_cal);
}

void
GX1_DacCtrlCal::GetParams()
{
   DCVAPI::DiagSupportAPI::GetCharParameter("Verbose",	verbose);
   DCVAPI::DiagSupportAPI::GetCharParameter("Pre_Cal",	pre_cal);
}

//**********************************************************************************************************
//* 1. Using digital driver to set VIH/VIL/VTT to the voltage of the test point
//* 2. Using VI driver to measure the voltages.
//**********************************************************************************************************
LTXC::DCVAPI::DiagStatus GX1_DacCtrlCal::Execute(const utl_IPinML& iPins)
{
    bool		status			= true;
	int			test_id 		= 0;
	GX1DcvUtil *dcv_util		= GX1DcvUtil::getInstance();

	int			driver_type;
	int			pin_count = iPins.GetNumPins();
	UnsignedS1D dac_data(pin_count, 0);

	UTL_PROPERTY_MANAGER::SetPropertyValidation(false);

	verbose = 0;

	pre_cal = 0;

	GetParams();

    GenericDlog::useRegistry(localRegistry);
	if (pre_cal)
	{
   		GenericDlog::DLogTestTitle("PreDAC Control Cal");
	}
	else
	{
   		GenericDlog::DLogTestTitle("DAC Control Cal");
	}

	// Recording what the DAC control values are now.
	RecordDacCtl(iPins, dac_data);

	GX1LevelHvDVHCalfactors data_vih_hv;
	GX1LevelHvDVLCalfactors data_vil_hv;
	GX1LevelHvVTTCalfactors data_vtt_hv;
	GX1LevelDACCalfactors	data_cal;

   	data_vih_hv.GX1InitCal(iPins); //initialize and load calfactors
   	data_vil_hv.GX1InitCal(iPins); //initialize and load calfactors
   	data_vtt_hv.GX1InitCal(iPins); //initialize and load calfactors

   	data_cal.GX1InitCal(iPins); //initialize and load calfactors
   	data_cal.pinInfoStatusData1D.assign(iPins.GetNumPins(), DCV::PinInfoStatusData());

	// Disable VClamp
	GX1DcvUtil::enableVClamp(iPins, false);

	//***************************************************************************************
	//* Calibration starts
	//***************************************************************************************
   	PinML allPinlist = UTL_GetPinMLFromPgid(iPins.GetPgid());

	// Set driver back to 0.0V
	DIGITAL.SetVih(allPinlist,  0.0);
	DIGITAL.SetVil(allPinlist,  0.0);
	DIGITAL.SetVref(allPinlist, 0.0);
	DIGITAL.SetInstrumentMode(allPinlist, "GX1:PWRMODE:HIVOLTAGE");

	VI.SetMeasureIRange(allPinlist, 2.0e-3);
	VI.SetBandwidthV(allPinlist, VI_COMP_MIN_OVERSHOOT, 100.0e-12);

	for (driver_type = LEVEL_VIH; driver_type < LEVEL_DRIVE_MAX; driver_type++)
	{
		unsigned int	mask;
		unsigned int	setting;
		FloatM1D 		forceI(pin_count,		0.0);
		FloatM1D 		rangeI(pin_count,		2.0e-3);
		FloatM1D 		pmu_meas0(pin_count,	0.0);
		FloatM1D 		pmu_meas1(pin_count,	0.0);

		switch(driver_type)
		{
			case LEVEL_VIH:
			default:
				mask	= (~DAC_CTRL_OS_DVH);
				setting = (0x1 << DAC_CTRL_OS_DVH_OFFSET);
				DIGITAL.SetDriveMode(allPinlist, DIGITAL_DRV_MODE_HIGH);
				DIGITAL.Connect(allPinlist, DIGITAL_DCL_TO_DUT);
				break;
			case LEVEL_VIL:
				mask 	= (~DAC_CTRL_OS_DVL);
				setting = (0x1 << DAC_CTRL_OS_DVL_OFFSET);
				DIGITAL.SetDriveMode(allPinlist, DIGITAL_DRV_MODE_LOW);
				DIGITAL.Connect(allPinlist, DIGITAL_DCL_TO_DUT);
				break;
			case LEVEL_VTT:
				mask 	= (~DAC_CTRL_OS_VTT);
				setting = (0x1 << DAC_CTRL_OS_VTT_OFFSET);
				DIGITAL.SetDriveMode(allPinlist, DIGITAL_DRV_MODE_OFF);
				DIGITAL.SetLoadMode(allPinlist, DIGITAL_LD_MODE_VTT);
				DIGITAL.Connect(allPinlist, DIGITAL_DCL_TO_DUT);
				break;
		}

		dcv_util->selectAdcMeasTarget(iPins, PpmuToAdc, DUT_OUTPUT, PpmuToAdc, DRV_ML_DGS);

		// dcv_util->powerOnDriver(iPins, true, 0);

		GX1DcvUtil::setPpmuComp(iPins, true, false);

		// Force 0.0 current
		VI.ForceI(allPinlist, forceI, rangeI);
		VI.Gate(allPinlist, VI_GATE_ON);
		VI.Disconnect(allPinlist);
		MicroSecDelay::wait(1000);

		// The highest 5 segments will be tested.
		// If none of these 5 segemnts can cover the highest points, move DAC Control to 2;

		UnsignedS1D	state(pin_count, 0);

	 	for (int point = 118; point < 128; point++)
		{
			unsigned int drv_data;
			double       drive_val;

			drv_data  = 0x400 * (point / 2) + 0x3FF * (point % 2);
			drive_val = 112.9e-6 * drv_data - 1.40;

			switch(driver_type)
			{
				case LEVEL_VIH:
				default:
					DIGITAL.SetVih(allPinlist, drive_val);
					break;
				case LEVEL_VIL:
					DIGITAL.SetVil(allPinlist, drive_val);
					break;
				case LEVEL_VTT:
					DIGITAL.SetVref(allPinlist, drive_val);
					break;
			} 

			// Cofirm the ADC & level are not busy (1200uS)
			bool status = dcv_util->checkLevAdcBusy(iPins);
			if (status == false)
			{
				DCV::GenericDlog::DLogFailMessage(TR_NO_INT, TR_NO_INT, test_id,
								"ADC is busy, measurements are not trustable.", "");
			}
			MicroSecDelay::wait(500);

			FloatS timeout(0.1);
			VI.SetTimeout(timeout);
			VI.SetMeasureSamples(allPinlist, SAMPLE_COUNT);
			VI.SetMeasureMethod(MEASURE_PARALLEL);

			VI.StartMeasure(allPinlist, VI_MEASURE_V, VI_MEASURE_AVERAGE);
			VI.ReadMeasureAverage(allPinlist, pmu_meas0, drive_val);

			int vec_index = 0;
	    	for (utl_IPinMLIter pinIter(iPins.Begin()); !pinIter.End(); ++pinIter)
			{
				if (verbose)
				{
					int		slot_id = pinIter->GetBoardSlot();
					int		chan_id = pinIter->GetBoardChannel();

					switch(driver_type)
					{
						case LEVEL_VIH:
						default:
							printf("slot=%d chan=%d point=%d VIH measure=%e\n", slot_id, chan_id, point, pmu_meas0[SITE_1][vec_index]);
							break;
						case LEVEL_VIL:
							printf("slot=%d chan=%d point=%d VIL measure=%e\n", slot_id, chan_id, point, pmu_meas0[SITE_1][vec_index]);
							break;
						case LEVEL_VTT:
							printf("slot=%d chan=%d point=%d VTT measure=%e\n", slot_id, chan_id, point, pmu_meas0[SITE_1][vec_index]);
							break;
					} 
				}
				if (state[vec_index] == 0)
				{
					if (pmu_meas0[SITE_1][vec_index] >= CEILING)
					{
						// printf("CWLEE type=%d idx=%d point=%d meas=%f hit ceiling\n", driver_type, vec_index, point, pmu_meas0[SITE_1][vec_index]);
						dac_data[vec_index] = (dac_data[vec_index] & mask) | setting;
						state[vec_index] = 1;
					}
				}

				vec_index++;
			}
		}

		GX1DcvUtil::setPpmuComp(iPins, false, false);
		VI.Disconnect(allPinlist);

		// Set driver back to 0.0V
		DIGITAL.SetVih(allPinlist,  0.0);
		DIGITAL.SetVil(allPinlist,  0.0);
		DIGITAL.SetVref(allPinlist, 0.0);

		// Disconnect driver from DUT
		DIGITAL.SetDriveMode(allPinlist, DIGITAL_DRV_MODE_OFF);
		DIGITAL.SetLoadMode(allPinlist, DIGITAL_LD_MODE_OFF);
		DIGITAL.Disconnect(allPinlist, DIGITAL_DCL_TO_DUT);

		// Deselect ADC measure target
		dcv_util->selectAdcMeasTarget(iPins, DriverToAdc, NO_CONNECTION,
                                           	 DriverToAdc, NO_CONNECTION);

		// dcv_util->powerOnDriver(iPins, false, 0);
	}

	setDacCtl(iPins, dac_data, data_cal);

	int	index = 0;
   	for (utl_IPinMLIter pinIter(iPins.Begin()); !pinIter.End(); ++pinIter)
	{
		int		slot_id = pinIter->GetBoardSlot();
		int		chan_id = pinIter->GetBoardChannel();
		char	message[132];

		if (pre_cal)
		{
			sprintf(message, "Pre-DAC Control Setting is %X", dac_data[index]);
		}
		else
		{
			sprintf(message, "DAC Control Setting is %X", dac_data[index]);
		}
		GenericDlog::DLogPassMessage(slot_id, chan_id, 0, message, "");
		index++;
	}

	data_cal.GX1CalcAndStoreCal(test_id + 10);
	for (int n = 0; n < pin_count; n++)
	{
		data_cal.pinInfoStatusData1D[n].expect1D.clear();
		data_cal.pinInfoStatusData1D[n].meas1D.clear();
	}
	data_cal.pinInfoStatusData1D.clear();

	UTL_PROPERTY_MANAGER::SetPropertyValidation(true);

	// TrunOffVernPower(iPins);

    if (status == true) {
        return DCVAPI::DIAGSTATUS_PASS;
    } else {
        return DCVAPI::DIAGSTATUS_FAIL;
    }
}

void GX1_DacCtrlCal::TaskCleanup(const utl_IPinML& Pins){
#	if (DRIVER_VALIDATION_DISABLE)
		UTL_PROPERTY_MANAGER::SetPropertyValidation(true);
#	endif
}
