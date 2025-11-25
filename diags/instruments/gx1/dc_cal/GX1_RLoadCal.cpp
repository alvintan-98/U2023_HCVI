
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
// Module: GX1_RLoadCal.cpp
//
// Purpose: RLoad calibration.
//
// History:
//          12/01/2014   Rev. 1.0  Created
//
//////////////////////////////////////////////////////////////////////////

#include "GX1_RLoadCal.h"
#include "PinSupport.h"
#include "map"
#include "vector"
#include "../common/GX1_CalSupport.h"
#include "../common/GX1PpmuTestSupport.h"
#include "support_lib/gx_config_support/cal_support/GX1BoardCalData.h"
#include "libdiags/thctl_DcvPmu/thctl_DcvPmu.h"
#include "string"
#include "DcvApiDiagSupport.h"
#include "core/testerbus/manager/ThreadInfo.h"
#include "testerbus/resource/RsrcItemIter.h"
#include "genericDlog.h"                                        // for GenericDlog::
#include "DcvDlogControl.h"
#include "GX1_CalIDRegistry.h"
#include "../common/GX1_DiagUtil.h"                             // for GX1DcvUtil
#include "core/testerbus/manager/TesterBusIf.h"                 // TesterBusIf
#include "support_lib/gx_digital/gx_support/GXDigitalSupport.h"

#include <math.h>

#define AVOID_LEAKAGE		1

using namespace LTXC;
using namespace Core;
using namespace DCV;
using namespace DCV::GX1;
using namespace DCVAPI;
using namespace	LTXC::PHX_GX1::SEG1;
using namespace	LTXC::PHX_GX1::SEG1::PE;
using namespace	LTXC::PHX_GX1::SEG1::STG;
using namespace PHX_GX1;
using namespace UTL;

static const	int		CAL_POINT_COUNT		= 13;
static const	int		SAMPLE_COUNT		= 32;

static const	double	vtt_sink			= 0.0;
static const	double	vtt_source			= 2.0;
static const	double	pmu_source_0		= 1.990;
static const	double	pmu_source_1		= 1.000;
static const	double	pmu_sink_0			= 0.010;
static const	double	pmu_sink_1			= 1.000;
static			int 	verbose				= 0;

double	vrf_error_rate[2][CAL_POINT_COUNT] =
							{
								{ 0.20, 0.20, 0.20, 0.20, 0.20, 0.20, 0.20, 0.20, 0.20, 0.20, 0.20, 0.20, 0.25}, //HS
								{ 0.20, 0.20, 0.20, 0.20, 0.20, 0.20, 0.20, 0.20, 0.20, 0.30, 0.30, 0.30, 0.40}  //HV
							};

static const	double	vrf_error_rate_RevD[2][CAL_POINT_COUNT] =
							{
								{ 0.10, 0.10, 0.10, 0.10, 0.10, 0.10, 0.10, 0.10, 0.10, 0.20, 0.20, 0.20, 0.25}, //HS
								{ 0.15, 0.15, 0.15, 0.15, 0.15, 0.15, 0.15, 0.15, 0.15, 0.20, 0.20, 0.20, 0.25}  //HV
							};

static const	double	rload_cal_point[CAL_POINT_COUNT] =
							{ 100.0, 120.0, 150.0, 180.0, 220.0, 270.0,
							  330.0, 390.0, 470.0, 680.0, 820.0, 1000.0, 4200.0
                            };

//------------------------------------------------------------------------
// Support functions/variables
//------------------------------------------------------------------------

//*****************************************************************************
// Init register for RLoad cal/vrf
//*****************************************************************************
static bool initRLoad(const utl_IPinML &pins)
{
	const Core::Resource rsrc(pins.GetFilteredTesterBusResource());

	// Define HWContext and register once, before writing to registers.
	Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
	Core::Register &reg(hwc.getRegister());

	// Loop through all selected PPMU's.
	for (Core::RsrcItemIter rItr(rsrc); !rItr.atEnd(); ++rItr)
	{
		// Push resource into the hardware context for access.
		Core::HWContext::ResourcePusher pushit(hwc, *rItr);
		reg.setResource(hwc.getResource());

		reg.write(ADCBUS_XCTRL,	0x24);
	}

	return true;
}

//*****************************************************************************
// Setup register CMP_CFG, PMU_FI_VCL and PMU_FI_VCH
//*****************************************************************************
static bool setupSrcSnk(const utl_IPinML &pins, unsigned int val)
{
	const Core::Resource rsrc(pins.GetFilteredTesterBusResource());

	unsigned int rload  = ((val & 0x0F) << 11) | PMU_FI_VCH_RLOAD_SRC_WE;
	unsigned int srcsnk = ((val & 0x0F0) << 3) | CMP_CFG_RLOAD_SRCSINK_WE;

	// Define HWContext and register once, before writing to registers.
	Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
	Core::Register &reg(hwc.getRegister());

	// Loop through all selected PPMU's.
	for (Core::RsrcItemIter rItr(rsrc); !rItr.atEnd(); ++rItr)
	{
		// Push resource into the hardware context for access.
		Core::HWContext::ResourcePusher pushit(hwc, *rItr);
		reg.setResource(hwc.getResource());

		reg.write(PMU_FI_VCH, rload);
		reg.write(PMU_FI_VCL, rload);
		reg.write(CMP_CFG,	  srcsnk);
	}

	return true;
}

//*****************************************************************************
//  Select RLoad
//*****************************************************************************
static bool setupRLoad(const utl_IPinML &pins, unsigned int val)
{
	const Core::Resource rsrc(pins.GetFilteredTesterBusResource());

	unsigned int rload  = ((val & 0x0F) << 11) | PMU_FI_VCH_RLOAD_SRC_WE;
	unsigned int srcsnk = ((val & 0x0F0) << 3) | CMP_CFG_RLOAD_SRCSINK_WE;

	// Define HWContext and register once, before writing to registers.
	Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
	Core::Register &reg(hwc.getRegister());

	// Loop through all selected PPMU's.
	for (Core::RsrcItemIter rItr(rsrc); !rItr.atEnd(); ++rItr)
	{
		// Push resource into the hardware context for access.
		Core::HWContext::ResourcePusher pushit(hwc, *rItr);
		reg.setResource(hwc.getResource());

		reg.write(RLOAD_VAL, val);
	}

	return true;
}

void
GX1_RLoadCal::InitParams(const utl_IPinML& /*iPins*/)
{
   DCVAPI::DiagSupportAPI::GetCharParameter("Verbose",			verbose);
   DCVAPI::DiagSupportAPI::GetCharParameter("Super_Speed_Mode",	superSpeed);
}

void
GX1_RLoadCal::GetParams()
{
   DCVAPI::DiagSupportAPI::GetCharParameter("Verbose",			verbose);
   DCVAPI::DiagSupportAPI::GetCharParameter("Super_Speed_Mode",	superSpeed);
}

/*
** Execute is intended for testing Ref Clock
*/

//************************************************************************************************************
// Cal algorithm from Howard
//
// 1. Set mode to HS which should load contents of ROUT_CAL
// 2. Set driver to force VTT 2.0V for SRC measurment.
// 3. PMU FV  1.990V , MI 50mA range 32Avg, then FI 1.0V, MI   R= DeltaV/DeltaI *Note 1
// 4. Measure  and save all 255 non-zero values of  CMP_CFG.RO_SINKSRC[4:7] & PMU_FI_VCH.RLOAD_SRC[3:0]
// 5. Set driver to force VTT  0.0V for SINK  measurment.
// 6. PMU FV  0.010V , MI 50mA range 32Avg, then FI 1.0V, MI   R= DeltaV/DeltaI *Note 1
// 7. Measure and save  all 255 values of PMU_FI_VCL.RLOAD_SINK[3:0] & CMP_CFG.RO_SINKSRC[4:7]
// 8. Now with 512 (-2) total measurements
//    Construct a 12 bit table (4096) combining the two sets of Ohm measurement results addressed by 4
//    bits of CMP_CFG.RO_SINKSRC[4:7], 4 bits of PMU_FI_VCL.RLOAD_SINK[3:0],
//    and 4 bits of PMU_FI_VCH.RLOAD_SRC[3:0] .    
//    * Note
// 9. For each of the 13 spec'ed resistor values, search the 4096 table entries to find the one with
//    the min error considering source and sink. Store in the cal table and in RLOAD_CAL FPGA table.
// 10.Repeat 1-9 for HV mode
// 
// Note: 4096 entry table is constructed a a 4096 x 2 table (eg 1 SRC measurement and 1 SINK measurement
//       of each of 4096 locations) Upper 4 bits address bit should be CMP_CFG.RO_SINKSRC[4:7]
// 	     middle 4 bits are PMU_FI_VCL.RLOAD_SINK[3:0] 
// 	     Lower 4 bits are PMU_FI_VCH.RLOAD_SINK[3:0] 
// 	     Entry 0x000 is undefined so SRC=0, SINK=0.  In general, use 0 for all undefined values
// 	     Entry 0x001 uses the SRC value from 0X01 in the SRC measurements and 0X00 in the SINK measurments
//       Entry 0x002 uses the SRC value from 0X02 in the SRC measurements and 0X00 in the SINK measurments
//       .....
// 	     Entry 0XFFE uses the SRC value from 0XFE in the SRC measurements and 0XFF in the SINK measurments
// 	     Entry 0XFFF uses the SRC value from 0XFF in the SRC measurements and 0XFF in the SINK measurments
//
//************************************************************************************************************
LTXC::DCVAPI::DiagStatus 
GX1_RLoadCal::Execute(const utl_IPinML& iPins)
{
	GX::GXDigitalSupport &gx1SuppRef(GX::GXDigitalSupport::reference());
	int			test_id		= 0;
    bool		status		= true;
	//bool		sim_mode;
	bool		is_cal		= false;
	bool		is_vrf		= false;

	double		pmu_src_0;
	double		pmu_src_1;
	double		pmu_snk_0;
	double		pmu_snk_1;
	double 		vtt_source_0;
	double 		vtt_sink_0;

	std::string taskName = DCVAPI::DiagSupportAPI::GetExternalName();
   
	GenericDlog::useRegistry(localRegistry);

	GetParams();

	if (superSpeed)
	{
		if(taskName.compare("RLoad Cal (SS)") == 0)
		{
			GenericDlog::DLogTestTitle("RLoad Cal (SS)");
			is_cal = true;
		}
		else if(taskName.compare("RLoad Vrf (SS)") == 0)
		{
			GenericDlog::DLogTestTitle("RLoad Vrf (SS)");
			is_vrf = true;
		}
	}
	else
	{
		if(taskName.compare("RLoad Cal") == 0)
		{
			GenericDlog::DLogTestTitle("RLoad Cal");
			is_cal = true;
		}
		else if(taskName.compare("RLoad Vrf") == 0)
		{
			GenericDlog::DLogTestTitle("RLoad Vrf");
			is_vrf = true;
		}
	}

   	GX1LevelRLOADCalfactors   data;
   	GX1LevelSsRLOADCalfactors data_ss;

	if (is_cal)
	{
		if (superSpeed)
		{
   			data_ss.GX1InitCal(iPins); //initialize and load calfactors
			// gx1SuppRef.updateCal(iPins, 0, GX1DcvUtil::RLOAD_CALS);
   			data_ss.pinInfoStatusData1D.assign(iPins.GetNumPins(), DCV::PinInfoStatusData());
		}
		else
		{
   			data.GX1InitCal(iPins); //initialize and load calfactors
   			data.pinInfoStatusData1D.assign(iPins.GetNumPins(), DCV::PinInfoStatusData());
		}
	}
	else if (is_vrf)
	{
		if (superSpeed)
		{
			gx1SuppRef.updateCal(iPins, 2);
		} 
    else
      {
        // if All instruments selected is Rev D or over then use RevD limits.
        if (!gx1SuppRef.isLessThanRevD(iPins))
          {
            for (int mode = 0; mode < 2; mode++)	// 0 : High speed; 1 : High voltage
              {
                for (int point = 0; point < CAL_POINT_COUNT; point++)
                  {
                    vrf_error_rate[mode][point] = vrf_error_rate_RevD[mode][point];
                  }
              }
          }
		}
	}

	//sim_mode = TesterBusIf::isSimMode();

	int			pin_count = iPins.GetNumPins();

	PinML		allPins = UTL_GetPinMLFromPgid(iPins.GetPgid());
	IntS1D		hs_srcsnk(pin_count, 0);
	IntS1D		hv_srcsnk(pin_count, 0);
	char		buff[128];

	std::vector<UTL::UnsignedS1D > hs_data(CAL_POINT_COUNT);
	std::vector<UTL::UnsignedS1D > hv_data(CAL_POINT_COUNT);

	Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
	Core::Register &reg(hwc.getRegister());

	GX1DcvUtil::connectResistorToCalBus(iPins, ResistorHighConnect::CAL_RESISTOR_DISCONNECT,
							ResistorLowForce::OPEN_RLY, ResistorLowSense::OPEN_RLY);

	hwc.usDelay().wait(reg.getTag(1000).get());

	// Connect PPMU to drive cal bus sense high
	GX1DcvUtil::selectAdcMeasTarget(iPins, PpmuToAdc, MI_OUTPUT, PpmuToAdc, PMU_2P25_REF);

	// Connect sense line to ADC (Switch C)
	GX1DcvUtil::connectPeCalBusSenseToAdc(iPins, true);

	DIGITAL.SetDriveMode(allPins, DIGITAL_DRV_MODE_HIGH);

	initRLoad(iPins);

	for (int mode = 0; mode < 2; mode++)	// 0 : High speed; 1 : High voltage
	{
		if (mode == 1)
		{
			DIGITAL.SetInstrumentMode(allPins, "GX1:PWRMODE:HIVOLTAGE");
			sprintf(buff, "HV:");
			gx1SuppRef.useCalMode(iPins, 0);  // Temp function

			// Double the voltage for HV mode --- CWLEE 20150319
			pmu_src_0 = pmu_source_0 * 2.0;
			pmu_src_1 = pmu_source_1 * 2.0;
			pmu_snk_0 = pmu_sink_0   * 2.0;
			pmu_snk_1 = pmu_sink_1   * 2.0;
			vtt_source_0 = vtt_source * 2.0;
			vtt_sink_0   = vtt_sink * 2.0;
		}
		else
		{
			DIGITAL.SetInstrumentMode(allPins, "GX1:PWRMODE:HISPEED");

			if (superSpeed)
			{
				sprintf(buff, "SS:");
				gx1SuppRef.useCalMode(iPins, 3);  // Temp function
				GX1DcvUtil::powerOnDriver(iPins, true, 2);
			}
			else
			{
				sprintf(buff, "HS:");
				gx1SuppRef.useCalMode(iPins, 1);  // Temp function
			}

			pmu_src_0 = pmu_source_0;
			pmu_src_1 = pmu_source_1;
			pmu_snk_0 = pmu_sink_0;
			pmu_snk_1 = pmu_sink_1;
			vtt_source_0 = vtt_source;
			vtt_sink_0   = vtt_sink;
		}

		FloatS timeout(0.1);
		VI.SetTimeout(timeout);

		// Set DRV_ROUT.RO_SRC and DRV_ROUT.RO_SNK to mid-point 0
		// GX1DcvUtil::setupRout(iPins, 0, 0);

		GX1DcvUtil::setMvMi(iPins, 1);		// Measure current mode
		VI.SetMeasureSamples(allPins, SAMPLE_COUNT);
		VI.ForceV(allPins, 0.0);
	   	VI.Connect(allPins, VI_TO_DUT, VI_MODE_LOCAL);
		VI.Gate(allPins, VI_GATE_ON);

		// Doing source cal
		DIGITAL.SetVref(allPins, vtt_source_0);	// Set VTT to 2.0V/4.0V

		// Connect VTT to DUT OUTPUT
		DIGITAL.SetDriveMode(allPins, DIGITAL_DRV_MODE_OFF);
		DIGITAL.SetLoadMode(allPins, DIGITAL_LD_MODE_RLOAD);
		DIGITAL.Connect(allPins, DIGITAL_DCL_TO_DUT);
		hwc.usDelay().wait(reg.getTag(1000).get());

		if (is_cal)
		{
			IntS1D   sink_index(pin_count, 0);
			IntS1D   source_index(pin_count, 0);
	
			std::vector<UTL::FloatS1D > res_src(256);
			std::vector<UTL::FloatS1D > res_snk(256);

			for (unsigned int setting = 1; setting < 256; setting++)
			{
				FloatM1D result_0(pin_count, 0.0);
				FloatM1D result_1(pin_count, 0.0);
				FloatM1D volt_0(pin_count, pmu_src_0);
				FloatM1D volt_1(pin_count, pmu_src_1);
				FloatM1D source_resistor(pin_count, 0.0);
				FloatM1D expect(pin_count, 0.0);

#				if (AVOID_LEAKAGE)
				if ((setting & 0x0F) == 0)
				{
#				endif
				setupSrcSnk(iPins, setting);

				VI.ForceV(allPins, pmu_src_0);
				hwc.usDelay().wait(reg.getTag(500).get());

				GX1DcvUtil::setRLoadCal(iPins, setting, true);

				if (mode == 1)   // HV
				{
					switch (setting)
					{
						case 16:
						case 32:
						case 48:
							VI.SetMeasureIRange(allPins, 2.0e-3);		
							GX1DcvUtil::setPpmuComp(iPins, true, false);
							break;
						default:
							VI.SetMeasureIRange(allPins, 50.0e-3);		
							GX1DcvUtil::setPpmuComp(iPins, true, true);
							break;
					}
				}
				else			// HS
				{
					switch (setting)
					{
						case 16:
						case 32:
						case 48:
						case 64:
						case 80:
						case 96:
							VI.SetMeasureIRange(allPins, 2.0e-3);		
							GX1DcvUtil::setPpmuComp(iPins, true, false);
							break;
						default:
							VI.SetMeasureIRange(allPins, 50.0e-3);		
							GX1DcvUtil::setPpmuComp(iPins, true, true);
							break;
					}
				}
				VI.StartMeasure(allPins,VI_MEASURE_I,VI_MEASURE_AVERAGE);
				VI.ReadMeasureAverage(allPins, result_0, expect);

				if (verbose)
				{
					char		message[128];
					int			d_index = 0;
					FloatS1D	reading = result_0[SITE_1];

					sprintf(message, "setting=%d Source FV=%f VTT=%f", setting, pmu_src_0, vtt_source_0);
	 		   		for (utl_IPinMLIter pinIter(iPins.Begin()); !pinIter.End(); ++pinIter)
					{
						int		slot_id = pinIter->GetBoardSlot();
						int		chan_id = pinIter->GetBoardChannel();
							
						GenericDlog::DLog(test_id + 100 + mode * 100 + 0,
													buff, reading[d_index], -250.0e-6,
													250.0e-6, U_A, message, slot_id, chan_id);
						d_index++;
					}
				}

				VI.ForceV(allPins, pmu_src_1);
				hwc.usDelay().wait(reg.getTag(500).get());

				VI.StartMeasure(allPins,VI_MEASURE_I,VI_MEASURE_AVERAGE);
				VI.ReadMeasureAverage(allPins, result_1, expect);

				if (verbose)
				{
					char		message[128];
					int			d_index = 0;
					FloatS1D	reading = result_1[SITE_1];

					sprintf(message, "Setting=%d Source FV=%f VTT=%f", setting, pmu_src_1, vtt_source_0);
	 	   			for (utl_IPinMLIter pinIter(iPins.Begin()); !pinIter.End(); ++pinIter)
					{
						int		slot_id = pinIter->GetBoardSlot();
						int		chan_id = pinIter->GetBoardChannel();
						
						GenericDlog::DLog(test_id + 100 + mode * 100 + 4,
												buff, reading[d_index], -25.0e-3,
												25.0e-3, U_A, message, slot_id, chan_id);
						d_index++;
					}
				}

				source_resistor = (volt_0 - volt_1) / (result_0 - result_1);

				if (1)
				{
					char		message[128];
					int			nn = 0;
					FloatS1D	resistor = source_resistor[SITE_1];
					
					sprintf(message, "Setting=%d Source Resistance ", setting);
	 	   			for (utl_IPinMLIter pinIter(iPins.Begin()); !pinIter.End(); ++pinIter)
					{
						int		slot_id = pinIter->GetBoardSlot();
						int		chan_id = pinIter->GetBoardChannel();
						
						GenericDlog::DLog(test_id + 400 * mode + setting + 100,
													buff, resistor[nn], 25.0,
													8000.0, U_Ohms, message, slot_id, chan_id);
						nn++;
					}
				}

#				if (AVOID_LEAKAGE)
				}		// if (setting....
#				endif

				res_src[setting].Resize(pin_count, 0.0);
				res_src[setting] = source_resistor[SITE_1];
				GX1DcvUtil::setPpmuComp(iPins, false, true);

			}  // end of for (unsigned int setting ...

			// Doing sink cal
			DIGITAL.SetVref(allPins, vtt_sink_0);	// Set VTT to 0.0V

			for (unsigned int setting = 1; setting < 256; setting++)
			{
				FloatM1D result_0(pin_count, 0.0);
				FloatM1D result_1(pin_count, 0.0);
				FloatM1D volt_0(pin_count, pmu_snk_0);
				FloatM1D volt_1(pin_count, pmu_snk_1);
				FloatM1D sink_resistor(pin_count, 0.0);
				FloatM1D expect(pin_count, 0.0);

#				if (AVOID_LEAKAGE)
				if ((setting & 0x0F) == 0)
				{
#				endif
				setupSrcSnk(iPins, setting);

				VI.ForceV(allPins, pmu_snk_0);
				hwc.usDelay().wait(reg.getTag(500).get());

				GX1DcvUtil::setRLoadCal(iPins, setting, false);

				if (mode == 1)   // HV
				{
					switch (setting)
					{
						case 16:
						case 32:
						case 48:
							VI.SetMeasureIRange(allPins, 2.0e-3);		
							GX1DcvUtil::setPpmuComp(iPins, true, false);
							break;
						default:
							VI.SetMeasureIRange(allPins, 50.0e-3);		
							GX1DcvUtil::setPpmuComp(iPins, true, true);
							break;
					}
				}
				else			// HS
				{
					switch (setting)
					{
						case 16:
						case 32:
						case 48:
						case 64:
						case 80:
						case 96:
							VI.SetMeasureIRange(allPins, 2.0e-3);		
							GX1DcvUtil::setPpmuComp(iPins, true, false);
							break;
						default:
							VI.SetMeasureIRange(allPins, 50.0e-3);		
							GX1DcvUtil::setPpmuComp(iPins, true, true);
							break;
					}
				}

				VI.StartMeasure(allPins,VI_MEASURE_I,VI_MEASURE_AVERAGE);
				VI.ReadMeasureAverage(allPins, result_0, expect);

				if (verbose)
				{
					char		message[128];
					int			d_index = 0;
					FloatS1D	reading = result_0[SITE_1];
					
					sprintf(message, "Setting=%d Sink FV=%f VTT=%f", setting, pmu_snk_0, vtt_sink_0);
	 	   			for (utl_IPinMLIter pinIter(iPins.Begin()); !pinIter.End(); ++pinIter)
					{
						int		slot_id = pinIter->GetBoardSlot();
						int		chan_id = pinIter->GetBoardChannel();
						
						GenericDlog::DLog(test_id + 100 + mode * 100 + 0,
													buff, reading[d_index], -250.0e-6,
													250.0e-6, U_A, message, slot_id, chan_id);
						d_index++;
					}
				}

				VI.ForceV(allPins, pmu_snk_1);
				hwc.usDelay().wait(reg.getTag(500).get());

				VI.StartMeasure(allPins,VI_MEASURE_I,VI_MEASURE_AVERAGE);
				VI.ReadMeasureAverage(allPins, result_1, expect);

				if (verbose)
				{
					char		message[128];
					int			d_index = 0;
					FloatS1D	reading = result_1[SITE_1];

					sprintf(message, "Setting=%d Sink FV=%f VTT=%f", setting, pmu_snk_0, vtt_sink_0);
	 	   			for (utl_IPinMLIter pinIter(iPins.Begin()); !pinIter.End(); ++pinIter)
					{
						int		slot_id = pinIter->GetBoardSlot();
						int		chan_id = pinIter->GetBoardChannel();
						
						GenericDlog::DLog(test_id + 100 + mode * 100 + 4,
												buff, reading[d_index], -25.0e-3,
												25.0e-3, U_A, message, slot_id, chan_id);
						d_index++;
					}
				}

					sink_resistor = (volt_0 - volt_1) / (result_0 - result_1);

				if (1)
				{
					char		message[128];
					int			nn = 0;
					FloatS1D	resistor = sink_resistor[SITE_1];

					sprintf(message, "Setting=%d Sink Resistance ", setting);
	 	   			for (utl_IPinMLIter pinIter(iPins.Begin()); !pinIter.End(); ++pinIter)
					{
						int		slot_id = pinIter->GetBoardSlot();
						int		chan_id = pinIter->GetBoardChannel();
						
						GenericDlog::DLog(test_id + 400 * mode + setting + 1000,
												buff, resistor[nn], 25.0,
												8000.0, U_Ohms, message, slot_id, chan_id);
						nn++;
					}
				}
#				if (AVOID_LEAKAGE)
				}		// if (setting....
#				endif

				res_snk[setting].Resize(pin_count, 0.0);
				res_snk[setting] = sink_resistor[SITE_1];
				GX1DcvUtil::setPpmuComp(iPins, false, false);

			}  // end of for (unsigned int setting ...

			//**********************************************************************
			// Search the best combination of CMP_CFG.SINKSRC[4:7],
			// PMU_FI_VCL.RLOAD_SINK[3:0] and PMU_FI_VCH.RLOAD_SINK[3:0] 
			// against 13 cal test points.
			//**********************************************************************
			for (int point = 0; point < CAL_POINT_COUNT; point++)
			{
				FloatS1D max(pin_count, 99999999.0);

				for (int index1 = 0; index1 < 16; index1++)				// Combinations for CMP_CFG.RLOAD_SRCSINK
				{
					for (int index2 = 0; index2 < 16; index2++)			// Combinations of PMU_FI_VCL.RLOAD_SINK
					{
						int			snk_idx   = (index1 << 4) | (index2);
						FloatS1D sink_data = res_snk[snk_idx];

						for (int index3 = 0; index3 < 16; index3++)		// Combinations of PMU_FI_VCH.RLOAD_SRC
						{
							if ((index1 == 0) && ((index2 == 0) || (index3 == 0))) continue;

							int			src_idx     = (index1 << 4) | (index3);
							FloatS1D source_data = res_src[src_idx];
		
							int mm = 0;
							for (utl_IPinMLIter pinIter(iPins.Begin()); !pinIter.End(); ++pinIter)
							{
								int		slot_id = pinIter->GetBoardSlot();
								int		chan_id = pinIter->GetBoardChannel();

								// printf("point=%d src=%e snk=%e exp=%e\n", point, source_data[mm], sink_data[mm], rload_cal_point[point]);
								double	src_diff = fabs(source_data[mm] - rload_cal_point[point]);
								double	snk_diff = fabs(sink_data[mm] - rload_cal_point[point]);
								//  printf("src_diff=%e snk_diff=%e\n", src_diff, snk_diff);
								double  max_diff;

								if (src_diff > snk_diff)
								{
									max_diff = src_diff;
								}
								else
								{
									max_diff = snk_diff;
								}

								if (max_diff < max[mm])
								{
									max[mm] = max_diff;
									sink_index[mm]   = snk_idx;
									source_index[mm] = src_idx;
									//  printf("src_idx=%d snk_idx=%d\n", src_idx, snk_idx);
								}
								mm++;
							}
						} 	// end of for (int index3 = 0; ...
					} 		// end of for (int index2 = 0; ...
				}			// end of for (int index1 = 0; ...
				UnsignedS1D fdata(pin_count, 0);
				for (int nn = 0; nn < pin_count; nn++)
				{
					if (verbose)
					{
						printf("Best results point=%d chan=%d sink_index=%d  source_index=%d\n", point, nn, sink_index[nn], source_index[nn]);
					}
					fdata[nn] = ((sink_index[nn] & 0x0FF) << 4) | (source_index[nn] & 0x0F);	
				}

				if (mode == 0)
				{
					hs_data[point].Resize(pin_count, 0);
					hs_data[point] = fdata;
				}
				else
				{
					hv_data[point].Resize(pin_count, 0);
					hv_data[point] = fdata;
				}
			}
		}	// is_cal


		if (is_vrf)
		{
			FloatM1D result_0(pin_count, 0.0);
			FloatM1D result_1(pin_count, 0.0);
			FloatM1D volt_snk_0(pin_count, pmu_snk_0);
			FloatM1D volt_snk_1(pin_count, pmu_snk_1);
			FloatM1D volt_src_0(pin_count, pmu_src_0);
			FloatM1D volt_src_1(pin_count, pmu_src_1);
			FloatM1D sink_resistor(pin_count, 0.0);
			FloatM1D source_resistor(pin_count, 0.0);
			FloatM1D expect(pin_count, 0.0);

#			if (AVOID_LEAKAGE)
			for (int point = 9; point < CAL_POINT_COUNT; point++)
#			else
			for (int point = 0; point < CAL_POINT_COUNT; point++)
#			endif
			{
				// Doing source cal
				DIGITAL.SetVref(allPins, vtt_source_0);	// Set VTT to 2.0V/4.0V

				setupRLoad(iPins, point);

				VI.ForceV(allPins, pmu_src_0);
				hwc.usDelay().wait(reg.getTag(500).get());
			
				if (mode == 1)   // HV
				{
					if (point == 12)
					{
						VI.SetMeasureIRange(allPins, 2.0e-3);		
						GX1DcvUtil::setPpmuComp(iPins, true, false);
					}
					else
					{
						VI.SetMeasureIRange(allPins, 50.0e-3);		
						GX1DcvUtil::setPpmuComp(iPins, true, true);
					}

				}
				else			// HS
				{
					if ((point >= 9) && (point <= 12))
					{
						VI.SetMeasureIRange(allPins, 2.0e-3);		
						GX1DcvUtil::setPpmuComp(iPins, true, false);
					}
					else
					{
						VI.SetMeasureIRange(allPins, 50.0e-3);		
						GX1DcvUtil::setPpmuComp(iPins, true, true);
					}
				}

				hwc.usDelay().wait(reg.getTag(200).get());
				VI.StartMeasure(allPins,VI_MEASURE_I,VI_MEASURE_AVERAGE);
				VI.ReadMeasureAverage(allPins, result_0, expect);

				if (verbose)
				{
					char		message[128];
					int			d_index = 0;
					FloatS1D	reading = result_0[SITE_1];

					sprintf(message, "Load=%f Source FV=%f VTT=%f", rload_cal_point[point], pmu_src_0, vtt_source_0);
	 	   			for (utl_IPinMLIter pinIter(iPins.Begin()); !pinIter.End(); ++pinIter)
					{
						if ((superSpeed) && (mode == 1)) break;
						int		slot_id = pinIter->GetBoardSlot();
						int		chan_id = pinIter->GetBoardChannel();
							
						GenericDlog::DLog(test_id + 100 + mode * 100 + 0,
												buff, reading[d_index], -10.0,
												10.0, U_A, message, slot_id, chan_id);
						d_index++;
					}
				}

				VI.ForceV(allPins, pmu_src_1);
				hwc.usDelay().wait(reg.getTag(500).get());

				VI.StartMeasure(allPins,VI_MEASURE_I,VI_MEASURE_AVERAGE);
				VI.ReadMeasureAverage(allPins, result_1, expect);

				if (verbose)
				{
					char		message[128];
					int			d_index = 0;
					FloatS1D	reading = result_1[SITE_1];

					sprintf(message, "Load=%f Source FV=%f VTT=%f", rload_cal_point[point], pmu_src_1, vtt_source_0);
 	   				for (utl_IPinMLIter pinIter(iPins.Begin()); !pinIter.End(); ++pinIter)
					{
						if ((superSpeed) && (mode == 1)) break;

						int		slot_id = pinIter->GetBoardSlot();
						int		chan_id = pinIter->GetBoardChannel();
						
						GenericDlog::DLog(test_id + 100 + mode * 100 + 4,
											buff, reading[d_index], -10.0,
											10.0, U_A, message, slot_id, chan_id);
						d_index++;
					}
				}

				source_resistor = (volt_src_0 - volt_src_1) / (result_0 - result_1);

				char		message[128];
				int			nn = 0;
				FloatS1D	resistor = source_resistor[SITE_1];
				double		expectR = rload_cal_point[point];
					
				sprintf(message, "Load=%f Source RLoad ", rload_cal_point[point]);
		 	   	for (utl_IPinMLIter pinIter(iPins.Begin()); !pinIter.End(); ++pinIter)
				{
					// Do not datalog high voltage data when the test is under super speed mode
					if ((superSpeed) && (mode == 1)) break;
	
					int		slot_id = pinIter->GetBoardSlot();
					int		chan_id = pinIter->GetBoardChannel();

					// Because the RLoad may select different resistors on chip to form the closest expected 
					// RLoad values due to the cal results, the data distribution may cause very bad CPK value. 
					// But the readings are very good physically. 
					// In order to resolve the bad CPK values, some of the resistance results should not go to 
					// STDF file to cause the confusion. The decision from Ben Brown is
					double llim_rate = 1.0 - vrf_error_rate[mode][point] * 10;
					double ulim_rate = 1.0 + vrf_error_rate[mode][point] * 10;

					if (llim_rate < 0.0) llim_rate = 0.0;
	

					DcvDlogControl::SetStdfEnable(false);
					GenericDlog::DLog(test_id + 400 * mode * 100 + point * 4 + 2000 + 1, buff, resistor[nn],
									expectR * (1 - vrf_error_rate[mode][point]),
									expectR * (1 + vrf_error_rate[mode][point]),
									U_Ohms, message, slot_id, chan_id);
					DcvDlogControl::SetStdfEnable(true);
					GenericDlog::DLog(test_id + 400 * mode * 100 + point * 4 + 2000, buff, resistor[nn],
									expectR * llim_rate, expectR * ulim_rate,
									U_Ohms, message, slot_id, chan_id);
					nn++;
				}
				// Doing sink cal
				DIGITAL.SetVref(allPins, vtt_sink_0);	// Set VTT to 0.0V

				VI.ForceV(allPins, pmu_snk_0);
				hwc.usDelay().wait(reg.getTag(500).get());

				if ((point >= 9) && (point <= 12))
				{
					VI.SetMeasureIRange(allPins, 2.0e-3);		
					GX1DcvUtil::setPpmuComp(iPins, true, false);
				}
				else
				{
					VI.SetMeasureIRange(allPins, 50.0e-3);		
					GX1DcvUtil::setPpmuComp(iPins, true, true);
				}
				hwc.usDelay().wait(reg.getTag(200).get());
				VI.StartMeasure(allPins,VI_MEASURE_I,VI_MEASURE_AVERAGE);
				VI.ReadMeasureAverage(allPins, result_0, expect);

				if (verbose)
				{
					char		message[128];
					int			d_index = 0;
					FloatS1D	reading = result_0[SITE_1];
					
					if ((superSpeed) && (mode == 1)) break;
					sprintf(message, "Load=%f Sink FV=%f VTT=%f", rload_cal_point[point], pmu_snk_0, vtt_sink_0);
		 	   		for (utl_IPinMLIter pinIter(iPins.Begin()); !pinIter.End(); ++pinIter)
					{
						int		slot_id = pinIter->GetBoardSlot();
						int		chan_id = pinIter->GetBoardChannel();
						
						GenericDlog::DLog(test_id + 100 + mode * 100 + 0,
												buff, reading[d_index], -10.0,
												10.0, U_A, message, slot_id, chan_id);
						d_index++;
					}
				}

				VI.ForceV(allPins, pmu_snk_1);
				hwc.usDelay().wait(reg.getTag(500).get());

				VI.StartMeasure(allPins,VI_MEASURE_I,VI_MEASURE_AVERAGE);
				VI.ReadMeasureAverage(allPins, result_1, expect);

				if (verbose)
				{
					char		message[128];
					int			d_index = 0;
					FloatS1D	reading = result_1[SITE_1];

					sprintf(message, "Load=%f Sink FV=%f VTT=%f", rload_cal_point[point], pmu_snk_1, vtt_sink_0);
	 	   			for (utl_IPinMLIter pinIter(iPins.Begin()); !pinIter.End(); ++pinIter)
					{
						if ((superSpeed) && (mode == 1)) break;
						int		slot_id = pinIter->GetBoardSlot();
						int		chan_id = pinIter->GetBoardChannel();
							
						GenericDlog::DLog(test_id + 100 + mode * 100 + 4,
											buff, reading[d_index], -10.0,
											10.0, U_A, message, slot_id, chan_id);
						d_index++;
					}
				}

				sink_resistor = (volt_snk_0 - volt_snk_1) / (result_0 - result_1);

				nn 			= 0;
				resistor 	= sink_resistor[SITE_1];
				expectR 	= rload_cal_point[point];
						
				sprintf(message, "Load=%f Sink RLoad ", rload_cal_point[point]);
		 	   	for (utl_IPinMLIter pinIter(iPins.Begin()); !pinIter.End(); ++pinIter)
				{
					// Do not datalog high voltage data when the test is under super speed mode
					if ((superSpeed) && (mode == 1)) break;

					int		slot_id = pinIter->GetBoardSlot();
					int		chan_id = pinIter->GetBoardChannel();
						
					// Because the RLoad may select different resistors on chip to form the closest expected 
					// RLoad values due to the cal results, the data distribution may cause very bad CPK value. 
					// But the readings are very good physically. 
					// In order to resolve the bad CPK values, some of the resistance results should not go to 
					// STDF file to cause the confusion. The decision from Ben Brown is
					double llim_rate = 1.0 - vrf_error_rate[mode][point] * 10;
					double ulim_rate = 1.0 + vrf_error_rate[mode][point] * 10;

					if (llim_rate < 0.0) llim_rate = 0.0;

					DcvDlogControl::SetStdfEnable(false);
					GenericDlog::DLog(test_id + 400 * mode * 100 + point * 2 + 3000 + 1, buff, resistor[nn],
									expectR * (1 - vrf_error_rate[mode][point]),
									expectR * (1 + vrf_error_rate[mode][point]),
									U_Ohms, message, slot_id, chan_id);
					DcvDlogControl::SetStdfEnable(true);
					GenericDlog::DLog(test_id + 400 * mode * 100 + point * 2 + 3000, buff, resistor[nn],
									expectR * llim_rate, expectR * ulim_rate,
									U_Ohms, message, slot_id, chan_id);
					nn++;
				}
			}	// end of for (point ...
		}	// end of is_vrf
	   	VI.Disconnect(allPins);

	}			// end of for (int mode = 0; ...

	gx1SuppRef.useCalMode(iPins, 0);  // Temp function

	GX1DcvUtil::selectAdcMeasTarget(iPins, PpmuToAdc, NO_CONNECTION, PpmuToAdc, NO_CONNECTION);
	DIGITAL.SetDriveMode(allPins, DIGITAL_DRV_MODE_OFF);
	GX1DcvUtil::connectPeCalBusSenseToAdc(iPins, false);
	DIGITAL.Disconnect(allPins, DIGITAL_DCL_TO_DUT);

	if (is_cal)
	{
		for (int mode = 1; mode >= 0; mode--)
		{
			for (int point = 0; point < 16; point++)
			{
				int mm = 0;
   				for (utl_IPinMLIter pinIter(iPins.Begin()); !pinIter.End(); ++pinIter)
				{
					unsigned int	reg_data = 0;
					int				slot_id = pinIter->GetBoardSlot();
					int				chan_id = pinIter->GetBoardChannel();
		
					if (superSpeed)
					{
				   		data_ss.pinInfoStatusData1D[mm].slot = slot_id;
				  		data_ss.pinInfoStatusData1D[mm].chNum = chan_id;
				   		data_ss.pinInfoStatusData1D[mm].expect1D.push_back(0);
#						if (AVOID_LEAKAGE)
						if (point < 9)
						{
							data_ss.pinInfoStatusData1D[mm].fixData1D.push_back(256);
						}
						else if (point >= CAL_POINT_COUNT)
#						else
						if (point >= CAL_POINT_COUNT)
#						endif
						{
							data_ss.pinInfoStatusData1D[mm].fixData1D.push_back(0);
						}
						else
						{
							char	str[32];

							sprintf(str, "Point %d", point);
							if (mode == 0)
							{
								data_ss.pinInfoStatusData1D[mm].fixData1D.push_back(hs_data[point][mm]);
							}
							else
							{
								GenericDlog::DLog(test_id  + point + 10, "SS RLoad Cal Data", hs_data[point][mm], 0, 0XFFFFFFFF, U_HEX32, str,
														slot_id, chan_id);
								data_ss.pinInfoStatusData1D[mm].fixData1D.push_back(hs_data[point][mm]);
							}
						}
						data_ss.pinInfoStatusData1D[mm].isPass = true;
						mm++;
					}
					else
					{
				   		data.pinInfoStatusData1D[mm].slot = slot_id;
				  		data.pinInfoStatusData1D[mm].chNum = chan_id;
				   		data.pinInfoStatusData1D[mm].expect1D.push_back(0);

#						if (AVOID_LEAKAGE)
						if (point < 9)
						{
							data.pinInfoStatusData1D[mm].fixData1D.push_back(256);
						}
						else if (point >= CAL_POINT_COUNT)
#						else
						if (point >= CAL_POINT_COUNT)
#						endif
						{
							data.pinInfoStatusData1D[mm].fixData1D.push_back(0);
						}
						else
						{
							char	str[32];

							sprintf(str, "Point %d", point);
							if (mode == 0)
							{
								GenericDlog::DLog(test_id  + point + 10, "HS RLoad Cal Data", hs_data[point][mm], 0, 0XFFFFFFFF, U_HEX32, str,
														slot_id, chan_id);
								data.pinInfoStatusData1D[mm].fixData1D.push_back(hs_data[point][mm]);
							}
							else
							{
								GenericDlog::DLog(test_id  + point + 30, "HV RLoad Cal Data", hv_data[point][mm], 0, 0XFFFFFFFF, U_HEX32, str,
														slot_id, chan_id);
								data.pinInfoStatusData1D[mm].fixData1D.push_back(hv_data[point][mm]);
							}
						}
						data.pinInfoStatusData1D[mm].isPass = true;
						mm++;
					}

				}
			}
		}

		if (superSpeed)
		{
			int ret = data_ss.GX1CalcAndStoreCal(test_id + 1000);

			// Save to H/W
			// gx1SuppRef.updateCal(iPins, 2, GX1DcvUtil::RLOAD_CALS);

			status &= (ret == 0)? true : false;

			// data_ss.GX1SaveCalToFile();

			for (int n = 0; n < iPins.GetNumPins(); n++)
			{
		   		data_ss.pinInfoStatusData1D[n].expect1D.clear();
				data_ss.pinInfoStatusData1D[n].meas1D.clear();
				data_ss.pinInfoStatusData1D[n].fixData1D.clear();
			}
			data_ss.pinInfoStatusData1D.clear();
		}
		else
		{
			int ret = data.GX1CalcAndStoreCal(test_id + 1000);

			status &= (ret == 0)? true : false;

			// data.GX1SaveCalToFile();

			for (int n = 0; n < iPins.GetNumPins(); n++)
			{
		   		data.pinInfoStatusData1D[n].expect1D.clear();
				data.pinInfoStatusData1D[n].meas1D.clear();
				data.pinInfoStatusData1D[n].fixData1D.clear();
			}
			data.pinInfoStatusData1D.clear();
		}
	}

	DIGITAL.SetLoadMode(allPins, DIGITAL_LD_MODE_OFF);

	if (is_vrf)
	{
		if (superSpeed)
		{
			gx1SuppRef.updateCal(iPins, 1);
		}
	}
	GX1DcvUtil::powerOnDriver(iPins, false, 1);

    if (status == true) {
        return DCVAPI::DIAGSTATUS_PASS;
    } else {
        return DCVAPI::DIAGSTATUS_FAIL;
    }
}
