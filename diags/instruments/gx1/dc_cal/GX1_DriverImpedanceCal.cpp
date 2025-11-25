
/*************************************************************************\
* (c) Copyright 2013, LTX-Credence Corporation                            *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

//////////////////////////////////////////////////////////////////////////
//
// Module: GX1_DriverImpedanceCal.cpp
//
// Purpose: Do driver impedance calibration.
//
// History:
//          10/25/2013   Rev. 1.0  Created
//
//////////////////////////////////////////////////////////////////////////

#include "GX1_DriverImpedanceCal.h"
#include "dev/PinGroupFilter.h"
#include "../common/GX1_CalSupport.h"
#include "../common/GX1PpmuTestSupport.h"
#include "support_lib/gx_config_support/cal_support/GX1BoardCalData.h"
#include "libdiags/thctl_DcvPmu/thctl_DcvPmu.h"
#include "vector"
#include "string"
#include "DcvApiDiagSupport.h"
#include "genericDlog.h"                                        // for GenericDlog::
#include "GX1_CalIDRegistry.h"
#include "../common/GX1_DiagUtil.h"                             // for GX1DcvUtil
#include "libdiags/DcvUtils/DcvUtils.h"
#include "core/testerbus/manager/TesterBusIf.h"                 // TesterBusIf
#include "support_lib/gx_digital/gx_support/GXDigitalSupport.h"

#include <math.h>

using namespace LTXC;
using namespace Core;
using namespace DCV;
using namespace DCV::GX1;
using namespace DCVAPI;
using namespace	LTXC::PHX_GX1::SEG1;
using namespace	LTXC::PHX_GX1::SEG1::STG;
using namespace	LTXC::PHX_GX1::SEG1::PE;
using namespace PHX_GX1;
using namespace UTL;

static const	int		FORCE_POINT_COUNT 	= 2;
// static const	int		VRF_TEST_POINTS 	= 5;
static const	int		CHK_TEST_POINTS 	= 3;
static const	int		SAMPLE_COUNT		= 32;
static const	int		FIRST_THCTL_SLOT	= 30;
static const	int		SECOND_THCTL_SLOT	= 62;

static const	double	PERFECT_IMPEDANCE	= 49.9;
static const	double	vtt_sink			= 0.0;
static const	double	vtt_source			= 2.0;
static			int 	verbose				= 0;


//------------------------------------------------------------------------
// Support functions/variables
//------------------------------------------------------------------------

void
GX1_DriverImpedanceCal::InitParams(const utl_IPinML& /*iPins*/)
{
   DCVAPI::DiagSupportAPI::GetCharParameter("Meas_Error_Rate",		Meas_error_rate);
   DCVAPI::DiagSupportAPI::GetCharParameter("Vrf_Src_Max_Point",	vrf_src_max_point);
   DCVAPI::DiagSupportAPI::GetCharParameter("Vrf_Src_Min_Point",	vrf_src_min_point);
   DCVAPI::DiagSupportAPI::GetCharParameter("Vrf_Src_Point_Count",	vrf_src_point_count);
   DCVAPI::DiagSupportAPI::GetCharParameter("Vrf_Sink_Max_Point",	vrf_sink_max_point);
   DCVAPI::DiagSupportAPI::GetCharParameter("Vrf_Sink_Min_Point",	vrf_sink_min_point);
   DCVAPI::DiagSupportAPI::GetCharParameter("Vrf_Sink_Point_Count",	vrf_sink_point_count);
   DCVAPI::DiagSupportAPI::GetCharParameter("Super_Speed_Mode",		superSpeed);
   DCVAPI::DiagSupportAPI::GetCharParameter("Debug_Enable",			debug_enable);
}

void
GX1_DriverImpedanceCal::GetParams()
{
   DCVAPI::DiagSupportAPI::GetCharParameter("Meas_Error_Rate",		Meas_error_rate);
   DCVAPI::DiagSupportAPI::GetCharParameter("Vrf_Src_Max_Point",	vrf_src_max_point);
   DCVAPI::DiagSupportAPI::GetCharParameter("Vrf_Src_Min_Point",	vrf_src_min_point);
   DCVAPI::DiagSupportAPI::GetCharParameter("Vrf_Src_Point_Count",	vrf_src_point_count);
   DCVAPI::DiagSupportAPI::GetCharParameter("Vrf_Sink_Max_Point",	vrf_sink_max_point);
   DCVAPI::DiagSupportAPI::GetCharParameter("Vrf_Sink_Min_Point",	vrf_sink_min_point);
   DCVAPI::DiagSupportAPI::GetCharParameter("Vrf_Sink_Point_Count",	vrf_sink_point_count);
   DCVAPI::DiagSupportAPI::GetCharParameter("Super_Speed_Mode",		superSpeed);
   DCVAPI::DiagSupportAPI::GetCharParameter("Debug_Enable",			debug_enable);
}

/*
** Execute is intended for testing Ref Clock
*/
LTXC::DCVAPI::DiagStatus 
GX1_DriverImpedanceCal::Execute(const utl_IPinML& iPins)
{
    bool		status			= true;
	bool		is_cal			= false;
	bool		is_vrf			= false;
	//bool		sim_mode(false);
	int			cage0			= 0;
	int			cage1			= 0;
	int			test_id 		= 0;
	int			mode(0);
	unsigned const buflen = 128;
    char		message[buflen];
    char		message_1[buflen];

	double		chk_dh_test_points[CHK_TEST_POINTS]  = { -0.015, -0.010, -0.0075};	// CWLEE: Need Howard's inputs
	double		chk_dl_test_points[CHK_TEST_POINTS]  = { 0.0075, 0.010, 0.015};		// CWLEE: Need Howard's inputs

	double		cal_sink_test_points[FORCE_POINT_COUNT]	= { 0.010, 1.0};
	double		cal_src_test_points[FORCE_POINT_COUNT]	= { 1.990, 1.0};
    double *cal_test_points(0);

	double		vtt_setting(0.0);
	double		start_point(0.0);
	double		delta_point(0.0);
	int			point_count(0);

	GX::GXDigitalSupport &gx1SuppRef(GX::GXDigitalSupport::reference());

#	if (0) 
	//*********************************************************************************************************
	// CWLEE: Example about how to read and write path resistance data and how to save them to the cal file.
	Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(11));
	PHX_GX1::GX1BoardCalData &caldata(PHX_GX1::GX1BoardCalData::reference(instr->getInstrInfo(),
											InstrCal::FIELD_CAL));
	for (int n = 0; n < 10; n++)
	{
		caldata.levels.rpath.accessElement()[n].setD(0.1 * n);
	}
	caldata.save();
	printf("Res[0] = %f\n", caldata.levels.rpath.accessElement()[0].getD());
	printf("Res[3] = %f\n", caldata.levels.rpath.accessElement()[3].getD());
	printf("Res[5] = %f\n", caldata.levels.rpath.accessElement()[5].getD());
	//*********************************************************************************************************
#	endif

	std::string taskName = DCVAPI::DiagSupportAPI::GetExternalName();
   
   	GX1LevelDIMPCalfactors   data;
   	GX1LevelSsDIMPCalfactors ss_data;

	Meas_error_rate		= 0.0;
	vrf_src_max_point	= 0.0;
	vrf_src_min_point	= 0.0;
	vrf_src_point_count	= 2;
	vrf_sink_max_point	= 0.0;
	vrf_sink_min_point	= 0.0;
	vrf_sink_point_count= 2;
	debug_enable		= false;

	GetParams();

	GenericDlog::useRegistry(localRegistry);

	if (superSpeed)
	{
		if(taskName.compare("Driver Impedance Cal (SS)") == 0)
		{
			GenericDlog::DLogTestTitle("Driver Impedance Cal (SS)");
			is_cal = true;
		}
		else if(taskName.compare("Driver Impedance Vrf (SS)") == 0)
		{
			GenericDlog::DLogTestTitle("Driver Impedance Vrf (SS)");
			is_vrf = true;
		}

	}
	else
	{
		if(taskName.compare("Driver Impedance Cal") == 0)
		{
			GenericDlog::DLogTestTitle("Driver Impedance Cal");
			is_cal = true;
		}
		else if(taskName.compare("Driver Impedance Chk") == 0)
		{
			GenericDlog::DLogTestTitle("Driver Impedance Chk");
		}
		else if(taskName.compare("Driver Impedance Vrf") == 0)
		{
			GenericDlog::DLogTestTitle("Driver Impedance Vrf");
			is_vrf = true;
		}
	}

	// Disable voltage clamp
	GX1DcvUtil::enableVClamp(iPins, false);

	Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
	Core::Register &reg(hwc.getRegister());

	if (is_cal)
	{
   		//std::vector for slot, channel, test pass/fail results, and actual measurements
		if (superSpeed)
		{
   			ss_data.GX1InitCal(iPins); //initialize and load calfactors
			// GX1DcvUtil::updateCal(iPins, 0, GX1DcvUtil::ROUT_CALS);
   			ss_data.pinInfoStatusData1D.assign(iPins.GetNumPins(), DCV::PinInfoStatusData());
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
			// GX1DcvUtil::updateCal(iPins, 2);
		}
	}


	//sim_mode = TesterBusIf::isSimMode();

	int			pin_count = iPins.GetNumPins();

	PinML		allPins = UTL_GetPinMLFromPgid(iPins.GetPgid());
	FloatS1D	current_data;

	int		hs_min_src_idx[pin_count];
	int		hs_min_sink_idx[pin_count];
	//bool	hs_src_status[pin_count];
	//bool	hs_sink_status[pin_count];

	int		hv_min_src_idx[pin_count];
	int		hv_min_sink_idx[pin_count];
	//bool	hv_src_status[pin_count];
	//bool	hv_sink_status[pin_count];

	GX1DcvUtil::powerOnDac(iPins, true, 0x7F);

	for (mode = 0; mode < 2; mode++)
	{
		// Checker only checks for high voltage mode
		if ((!is_cal) && (!is_vrf) && (mode == 0))
		{
			continue;
		}

		if (mode == 1)
		{
			DIGITAL.SetInstrumentMode(allPins, "GX1:PWRMODE:HIVOLTAGE");
			gx1SuppRef.useCalMode(iPins, 0);  // Temp function
			if (is_vrf)
			{
				Meas_error_rate *= 2.0;		// High voltage has wider limits for verify
				vrf_src_max_point	*= 2.0;
				vrf_src_min_point	*= 2.0;
				vrf_sink_max_point	*= 2.0;
				vrf_sink_min_point	*= 2.0;
			}
			else if (is_cal)
			{
				Meas_error_rate += 0.10;		// High voltage has wider limits for cal

				cal_sink_test_points[0]	*= 2.0;
				cal_sink_test_points[1]	*= 2.0;
				cal_src_test_points[0]	*= 2.0;
				cal_src_test_points[1]	*= 2.0;
			}
			GX1DcvUtil::powerOnDriver(iPins, true, 0);
		}
		else
		{
			DIGITAL.SetInstrumentMode(allPins, "GX1:PWRMODE:HISPEED");
			if (superSpeed)
			{
				GX1DcvUtil::powerOnDriver(iPins, true, 2);	// Super Speed
				gx1SuppRef.useCalMode(iPins, 3);  // Temp function
			}
			else
			{
				GX1DcvUtil::powerOnDriver(iPins, true, 1);
				gx1SuppRef.useCalMode(iPins, 1);  // Temp function
			}
		}

		GX1DcvUtil::connectResistorToCalBus(iPins, ResistorHighConnect::CAL_RESISTOR_DISCONNECT,
							ResistorLowForce::OPEN_RLY, ResistorLowSense::OPEN_RLY);
		hwc.usDelay().wait(reg.getTag(500).get());

		if ((!is_cal) && (!is_vrf))		// Check;
		{
   	 		PinGroupFilter filterOnePinPerSlot(iPins, 192);	// Select any available channel on the slot
    		utl_IPinML onePinPerSlot(filterOnePinPerSlot.PinMLGroup());
			SlotIPinMLMap onePinPerSlotMap(filterOnePinPerSlot.SlotPinMLGroupMap());

			SlotIPinMLMap::iterator slotItr;
			for (slotItr = onePinPerSlotMap.begin(); slotItr!= onePinPerSlotMap.end(); slotItr++ )
			{
				int slot = (*slotItr).first;
				if (slot <= FIRST_THCTL_SLOT) cage0 = 1;
				else						  cage1 = 1;
			}

			if (cage0 == 1)
			{
				g_pmu->init(FIRST_THCTL_SLOT);
			}
			if (cage1 == 1)
			{
				g_pmu->init(SECOND_THCTL_SLOT);
			}

			GX1DcvUtil::selectAdcMeasTarget(iPins, PpmuToAdc, DUT_OUTPUT, PpmuToAdc, PMU_DGS);

			GX1DcvUtil::connectCalBusToBackplane(iPins, GX1DcvUtil::CAL_BUS_CONNECT);
			hwc.usDelay().wait(reg.getTag(500).get());

		}
		else	// is_cal || is_vrf
		{
			// Connect PPMU to drive cal bus sense high
			GX1DcvUtil::selectAdcMeasTarget(iPins, PpmuToAdc, MI_OUTPUT, PpmuToAdc, PMU_2P25_REF);

			// Connect sense line to ADC (Switch C)
			GX1DcvUtil::connectPeCalBusSenseToAdc(iPins, false); // CWLEE
		}

		//*******************************************************
		// Wrok on driver output sourcing impedance
		//*******************************************************
		// Select the driver VIH
		// GX1DcvUtil::selectDriverSource(iPins, 3); 
		// CWLEE0624 DIGITAL.SetDriveMode(allPins, DIGITAL_DRV_MODE_HIGH);

		for (int drive_type = 1; drive_type >= 0; drive_type--)
		{
	
			if (drive_type == 0)	// Sinking
			{
				vtt_setting = vtt_sink;

				if (is_cal)
				{
					cal_test_points = cal_sink_test_points;
					point_count = FORCE_POINT_COUNT;
					sprintf(message, "Driver Sinking Impedance Cal");
				}
				else
				{
					if (is_vrf)
					{
						start_point = vrf_sink_min_point;
						delta_point = (vrf_sink_max_point - vrf_sink_min_point) / (vrf_sink_point_count - 1);
						point_count = vrf_sink_point_count;
						sprintf(message, "Driver Sinking Impedance Vrf");
					}
					else
					{
						cal_test_points = chk_dl_test_points;
						point_count = CHK_TEST_POINTS;
						sprintf(message, "Driver Sinking Impedance Chk");
					}
				}
			}
			else					// Source
			{
				vtt_setting = vtt_source;
	
				if (is_cal)
				{
					cal_test_points = cal_src_test_points;
					point_count = FORCE_POINT_COUNT;
					sprintf(message, "Driver Sourcing Impedance Cal");
				}
				else
				{
					if (is_vrf)
					{
						start_point = vrf_src_min_point;
						delta_point = (vrf_src_max_point - vrf_src_min_point) / (vrf_src_point_count - 1);
						point_count = vrf_src_point_count;
						sprintf(message, "Driver Sourcing Impedance Vrf");
					}
					else
					{
						cal_test_points = chk_dh_test_points;
						point_count = CHK_TEST_POINTS;
						sprintf(message, "Driver Sourcing Impedance Chk");
					}
				}
			}
			char message2[buflen];
			if (mode == 0)
			{
				if (superSpeed)
				{
					snprintf(message2, buflen, "%s (SS)", message);
				}
				else
				{
					snprintf(message2, buflen, "%s (HS)", message);
				}
			}
			else
			{
				snprintf(message2, buflen, "%s (HV)", message);
			}
			strncpy(message, message2, buflen);

			if ((is_cal) || (is_vrf))	// CWLEE
			{
				if (mode == 1)
				{
					vtt_setting *= 2;
				}
			}
			DIGITAL.SetVref(allPins, vtt_setting);

			if ((!is_cal) && (!is_vrf))
			{
				char	ck_message1[128];
				char	ck_message2[128];
	
				if (drive_type == 0)
				{
					sprintf(ck_message1, "sinking impedance");
				}
				else
				{
					sprintf(ck_message1, "sourcing impedance");
				}

				// Connect VTT to DUT OUTPUT
				GX1DcvUtil::connectDriverToDut(iPins, 2);

				if (cage0 == 1)
				{
					g_pmu->force(FIRST_THCTL_SLOT, 1, 0.1, 0.1, 1.0e-6, 1.0e-6, DcvPmu::ForceCurrent);
					g_pmu->close_relay_cal_bus(FIRST_THCTL_SLOT, 1);
				}
				if (cage1 == 1)
				{
					g_pmu->force(SECOND_THCTL_SLOT, 1, 0.1, 0.1, 1.0e-6, 1.0e-6, DcvPmu::ForceCurrent);
					g_pmu->close_relay_cal_bus(SECOND_THCTL_SLOT, 1);
				}
	
				DcvUtils::RegWrite(iPins, PMU_CFG, PMU_CFG_FI_FV_WE | PMU_CFG_FI_FV, verbose, 100); 	// Set Force I
				GX1DcvUtil::setIRange(iPins, 0);	// CWLEE											// Set PPMU to 50mA range
				GX1DcvUtil::connectPmuToDut(iPins, true);												// Connect PPMU
				GX1DcvUtil::powerOnPmu(iPins, false);													// Power down PPMU
	
  		  		PinGroupFilter	filtGrpBySlot(iPins, 1);	// Select all available channels on the slot
   		 		utl_IPinML 		pinInfoGrpBySlot(filtGrpBySlot.PinMLGroup());
				SlotIPinMLMap	pinPerSlotMap(filtGrpBySlot.SlotPinMLGroupMap());

				GX1DcvUtil::setMvMi(iPins, 0);		// MV

				SlotIPinMLMap::iterator slotItr;
				for (slotItr = pinPerSlotMap.begin(); slotItr != pinPerSlotMap.end(); slotItr++)
				{
					int			slot_id			= ((*slotItr).first);   
					utl_IPinML	slot_iPins		= ((*slotItr).second);   
					PinML		slot_PinML		= UTL_GetPinMLFromPgid(slot_iPins.GetPgid());

					int			slot_pin_count	= slot_iPins.GetNumPins();

					double 		m0[slot_pin_count];
					double		m1[slot_pin_count];

					for (int force_point = 0; force_point < point_count; force_point++)
					{
						double	expect_val(0.0);
						double	force_val(0.0);

						if (is_vrf)
						{
							force_val = start_point + force_point * delta_point;
						}
						else
						{
							force_val = *(cal_test_points + force_point);
						}

						snprintf(message_1, sizeof(message_1), "%s (FI=%f VTT=%f)", message, force_val, vtt_setting);
						if (slot_id <= FIRST_THCTL_SLOT)
						{
							g_pmu->force(FIRST_THCTL_SLOT, 1, 0.1, 0.1,
										force_val, force_val, DcvPmu::ForceCurrent);
							g_pmu->gate_on(FIRST_THCTL_SLOT, 1);
						}
						else
						{
							g_pmu->force(SECOND_THCTL_SLOT, 1, 0.1, 0.1,
										force_val, force_val, DcvPmu::ForceCurrent);
							g_pmu->gate_on(SECOND_THCTL_SLOT, 1);
						}

						hwc.usDelay().wait(reg.getTag(5000).get());

						int index = 0;
						int	Slot(0);
						for (utl_IPinMLIter  pinItr = slot_iPins.Begin(); !pinItr.End(); ++pinItr) 
						{
							double				reading(0.0);
							int					Chan = (*pinItr).GetBoardChannel();
							utl_PinSRec const & srec = (*pinItr);
							int 				pgid = srec.GetPgid();
							UTL::PinML const  & myPinML = UTL_GetPinMLFromPgid(pgid);
							utl_IPinML 			testPin = UTL_GetInternalPinML(myPinML);
	
							Slot = (*pinItr).GetBoardSlot();

							GX1DcvUtil::connectCalBusSenseToCalResistor(testPin, true);	// Connect sense line
							GX1DcvUtil::connectCalBusHfToCalResistor(testPin, true);	// Connect force line
							GX1DcvUtil::connectSpearToCalBusSense(testPin, false);		// Connect D switch
							GX1DcvUtil::connectSpearToCalBusForce(testPin, true);		// Connect E witch
							GX1DcvUtil::connectPpmuToPeCalBusFH(testPin, true);			// Connect A switch
							GX1DcvUtil::setMvMi(testPin, 0);							// Measure voltage mode
							hwc.usDelay().wait(reg.getTag(1000).get());

							FloatS1D	 f_data(1, 0.0);


							if (is_vrf)
							{
								GX1DcvUtil::readADCVoltageMeasure(testPin, SAMPLE_COUNT, f_data, 0.0, true);
							}
							else
							{
								GX1DcvUtil::readADCVoltageMeasure(testPin, SAMPLE_COUNT, f_data, 0.0, true);	// CWLEE20150320
							}
	
							if ((force_point % 2) == 0)
							{
								m0[index] = f_data[0];
							}
							else
							{
								m1[index] = f_data[0];
							}

							if (debug_enable)
							{
								bool check = GenericDlog::DLog(test_id + drive_type * 400 + force_point * 100, message_1, 
												f_data[0], -2.0, 3.0, U_V, "", Slot, Chan);
							}
							GX1DcvUtil::connectCalBusHfToCalResistor(testPin, false);		// Disonnect force line
							GX1DcvUtil::connectCalBusSenseToCalResistor(testPin, false);	// Disconnect sense line
							GX1DcvUtil::connectPpmuToPeCalBusFH(testPin, false);			// Disconnect A switch
							GX1DcvUtil::connectSpearToCalBusForce(testPin, false);			// Disconnect E witch
							hwc.usDelay().wait(reg.getTag(1000).get());

							index++;
						}
						if (slot_id <= FIRST_THCTL_SLOT)
						{
							g_pmu->gate_off(FIRST_THCTL_SLOT, 1);
						}
						else
						{
							g_pmu->gate_off(SECOND_THCTL_SLOT, 1);
						}
						hwc.usDelay().wait(reg.getTag(1000).get());

						if (force_point >= 1)
						{
							sprintf(ck_message2, "point %d and point %d", force_point - 1, force_point);
	
							int n = 0;
							for (utl_IPinMLIter  pinItr = slot_iPins.Begin(); !pinItr.End(); ++pinItr) 
							{
								int			Chan = (*pinItr).GetBoardChannel();
								int			Slot = (*pinItr).GetBoardSlot();
								utl_PinSRec const & srec = (*pinItr);

								double	m_diff(0.0);
								double	res(0.0);
	
								if ((force_point % 2) == 0)
								{
									m_diff = m0[n] - m1[n];
								}
								else
								{
									m_diff = m1[n] - m0[n];
								}

								if (is_vrf)
								{
									res = m_diff / delta_point;
								}
								else
								{
									res = m_diff / (cal_test_points[force_point] - cal_test_points[force_point - 1]);
								}

								bool check = GenericDlog::DLog(test_id + drive_type * 400 + force_point * 100 + 1, ck_message1, 
														res, 35.0, 65.0, U_Ohms, ck_message2, Slot, Chan);
							}
						}
					}	// for (int force_point = 0;  ...
				}		// for (slotItr = ...
			}
			else // is_cal or is_vrf
			{	
				
				double		first_current_data[16][pin_count];
				double		second_current_data[16][pin_count];
				int			dac_count(0);
				memset(first_current_data,  0, sizeof(double)*16*pin_count);
				memset(second_current_data, 0, sizeof(double)*16*pin_count);
	
				if (is_vrf)
				{
					dac_count = 1;
				}
				else
				{
					dac_count = 16;
				}

				// Initialize the pin status
				/*for (int n = 0; n < pin_count; n++)
				{
					if (mode == 0)
					{
						hs_sink_status[n] = hs_src_status[n] = true;
					}
					else
					{
						hv_sink_status[n] = hv_src_status[n] = true;
					}
				}*/

				GX1DcvUtil::setMvMi(iPins, 1);		// Measure current mode
				VI.SetMeasureSamples(allPins, SAMPLE_COUNT);
				VI.SetBandwidthV(allPins, VI_COMP_MIN_OVERSHOOT, 100.0e-12);
				//******************************************************************************************************
				// If we loop on impedance ccheck, cal and verify, the cal and verify will start to fail during the
				// second loop. For unknown reasons, the VI driver SetMeasureIRange is not able to set to 50mA range
				// during the second loop. The hardcoded register write is used to cover the problem, and should figure
				// out and fix the problem later.	- CWLEE
				//******************************************************************************************************
				GX1DcvUtil::setPpmuComp(iPins, true, true);
				VI.ForceV(allPins, vtt_setting);
				VI.SetMeasureIRange(allPins, 50.0e-3);

				// Using VTT
				DIGITAL.SetDriveMode(allPins, DIGITAL_DRV_MODE_OFF);
				DIGITAL.SetLoadMode(allPins, DIGITAL_LD_MODE_VTT);

		    	VI.Connect(allPins, VI_TO_DUT, VI_MODE_LOCAL);
				DIGITAL.Connect(allPins, DIGITAL_DCL_TO_DUT);
				// Connect VTT to DUT OUTPUT
				// GX1DcvUtil::connectDriverToDut(iPins, 2);
				// Connect PPMU to DUT
				// GX1DcvUtil::connectPmuToDut(iPins, true);

				for (int force_point = 0; force_point < point_count; force_point++)
				{
					double	expect_val(0.0);
					double	force_val(0.0);
	
					if (is_vrf)
					{
						force_val = start_point + force_point * delta_point;
					}
					else
					{
						force_val = *(cal_test_points + force_point);
					}

					snprintf(message_1, sizeof(message_1), "%s (FV=%f VTT=%f)", message, force_val, vtt_setting);
					VI.ForceV(allPins, force_val);
					expect_val =  (force_val - vtt_setting) / PERFECT_IMPEDANCE;

					FloatM1D result(pin_count, 0.0);
					FloatM1D expect(pin_count, expect_val);

					// Increment the bit 5:8 of register DRV_ROUT to search the best value for 50 Ohms
					char     message1[128];

					for (unsigned int counter = 0; counter < dac_count; counter++)
					{
						unsigned data(0);

						if (is_cal)
						{
							if (drive_type == 0)	// Sink	
							{
								data = DRV_ROUT_RO_SINK_WE | (counter << DRV_ROUT_RO_SINK_OFFSET) | DRV_ROUT_RO_SRC_WE;
							}
							else					// Source
							{
								data = DRV_ROUT_RO_SRC_WE  | (counter << DRV_ROUT_RO_SRC_OFFSET)  | DRV_ROUT_RO_SINK_WE;
							}
					
							sprintf(message1, "Correction setting 0X%X", counter);
	
							DcvUtils::RegWrite(iPins, DRV_ROUT, data, verbose, 1000); 
						}

						bool wait_status = GX1DcvUtil::checkLevAdcBusy(iPins);
						if (wait_status == false)
						{
							DCV::GenericDlog::DLogFailMessage(TR_NO_INT, TR_NO_INT, test_id,
									"ADC is busy, measurements are not trustable.", "");
						}
						hwc.usDelay().wait(reg.getTag(500).get());

						FloatS timeout(0.1);
						VI.SetTimeout(timeout);
						VI.StartMeasure(allPins,VI_MEASURE_I,VI_MEASURE_AVERAGE);
						VI.ReadMeasureAverage(allPins, result, expect);
						current_data = result[SITE_1];
	
						int	data_index = 0;
				 	   	for (utl_IPinMLIter pinIter(iPins.Begin()); !pinIter.End(); ++pinIter)
						{
							int			slot_id = pinIter->GetBoardSlot();
							int			chan_id = pinIter->GetBoardChannel();
							bool		check(false);
						
							if (debug_enable)
							{
								if (is_cal)
								{
									check = GenericDlog::DLog(test_id + drive_type * 400 + force_point * 100 + counter * 4,
												message_1, current_data[data_index], expect_val - 0.05,
												expect_val + 0.05, U_A, message1, slot_id, chan_id);
								}
								else
								{
									check = GenericDlog::DLog(test_id + drive_type * 400 + force_point * 100 + counter * 4, message_1, 
												current_data[data_index], expect_val - 0.05,
												expect_val + 0.05, U_A, "", slot_id, chan_id);
								}
							}

							if ((force_point % 2) == 0)
							{
								first_current_data[counter][data_index] = current_data[data_index];
							}
							else
							{
								second_current_data[counter][data_index] = current_data[data_index];
							}

#							if (0)
							if (check == false)
							{
								if (mode == 0)
								{
									if (drive_type == 0)
									{
										hs_sink_status[data_index] = false;
									}
									else
									{
										hs_src_status[data_index] = false;
									}
								}
								else
								{
									if (drive_type == 0)
									{
										hv_sink_status[data_index] = false;
									}
									else
									{
										hv_src_status[data_index] = false;
									}
								}
							}
#							endif

							data_index++;
							status &= check;
						}
					}	// for (unsigned int counter = 0; ...
					if ((is_vrf) && (force_point != 0))
					{
						double	imped(0.0);
						int		data_index = 0;

			 	   		for (utl_IPinMLIter pinIter(iPins.Begin()); !pinIter.End(); ++pinIter)
						{
							int			slot_id = pinIter->GetBoardSlot();
							int			chan_id = pinIter->GetBoardChannel();
							//bool		check(false);

							if (force_point % 2 == 0)
							{
								imped = delta_point / (first_current_data[0][data_index] - second_current_data[0][data_index]); 						
							}
							else
							{
								imped = delta_point / (second_current_data[0][data_index] - first_current_data[0][data_index]); 						
							}
							/*check =*/ GenericDlog::DLog(test_id + mode * 100 + drive_type * 20, message, imped,
												PERFECT_IMPEDANCE * (1.0 - Meas_error_rate),
												PERFECT_IMPEDANCE * (1.0 + Meas_error_rate),
												U_Ohms, "", slot_id, chan_id);
							data_index++;
						}
					}
				}		// for (point....

				if (is_cal)
				{
					char 		message_data[132];
					int 		pins(0);
					//bool		check(0);
					double 		force_diff(0.0);
					FloatS1D	min_val(pin_count, 100000000.0);

					force_diff = (*(cal_test_points + 1)) - (*(cal_test_points + 0)); 

					for (int n = 0; n < 16; n++)
					{

						sprintf(message_data, "Correction setting 0X%X", n);
	
						pins = 0;
				 	   	for (utl_IPinMLIter pinIter(iPins.Begin()); !pinIter.End(); ++pinIter)
						{
							int		slot_id = pinIter->GetBoardSlot();
							int		chan_id = pinIter->GetBoardChannel();
							double	resistance_data = force_diff / (second_current_data[n][pins] - first_current_data[n][pins]);
	
							if (debug_enable)
							{
								/*check =*/ GenericDlog::DLog(test_id + drive_type * 400 + 800 + n * 2 , message, 
											resistance_data, 20.0, 80.0, U_Ohms, message_data, slot_id, chan_id);
							}

							double diff = fabs(resistance_data - PERFECT_IMPEDANCE);
							//printf("n=%d pin=%d second=%f first=%f fdiff=%f diff=%f\n", n, pins,
							//				second_current_data[n][pins], first_current_data[n][pins],  force_diff, diff);
							if (diff < min_val[pins])
							{
								min_val[pins] = diff;
								if (mode == 0)
								{
									if (drive_type == 0)
									{	
										hs_min_sink_idx[pins] = n;
									}
									else
									{
										hs_min_src_idx[pins] = n;
									}
								}
								else
								{
									if (drive_type == 0)
									{	
										hv_min_sink_idx[pins] = n;
									}
									else
									{
										hv_min_src_idx[pins] = n;
									}
								}
							}
							pins++;
						}
					}

					pins = 0;
			 		for (utl_IPinMLIter pinIter(iPins.Begin()); !pinIter.End(); ++pinIter)
					{
						int		slot_id = pinIter->GetBoardSlot();
						int		chan_id = pinIter->GetBoardChannel();
						int		selected(0);
	
						if (mode == 0)
						{
							if (drive_type == 0)
							{
								selected = hs_min_sink_idx[pins];
							}
							else
							{
								selected = hs_min_src_idx[pins];
							}
						}
						else
						{
							if (drive_type == 0)
							{
								selected = hv_min_sink_idx[pins];
							}
							else
							{
								selected = hv_min_src_idx[pins];
							}
						}

						double	resistance_data = force_diff / (second_current_data[selected][pins] - first_current_data[selected][pins]);
	
						sprintf(message_data, "Final correction setting 0X%X", selected);
						/*check =*/ GenericDlog::DLog(test_id + mode * 300 + drive_type * 100 + 20, message, 
												resistance_data, 
												PERFECT_IMPEDANCE * (1.0 - Meas_error_rate),
												PERFECT_IMPEDANCE * (1.0 + Meas_error_rate),
												U_Ohms, message_data, slot_id, chan_id);

						pins++;
					}

#					if (0)				// CWLEE
					if (mode == 0)
					{	
						for (int pins = 0; pins < pin_count; pins++)
						{
							if (pins % 16 == 0) printf("\nSink\n");
							printf("%d:%d ", pins, hs_min_sink_idx[pins]);
						}
						for (int pins = 0; pins < pin_count; pins++)
						{
							if (pins % 16 == 0) printf("\nSrc\n");
							printf("%d:%d ", pins, hs_min_src_idx[pins]);
						}
					}
					else
					{
						for (int pins = 0; pins < pin_count; pins++)
						{
							if (pins % 16 == 0) printf("\nSink\n");
							printf("%d:%d ", pins, hv_min_sink_idx[pins]);
						}
						for (int pins = 0; pins < pin_count; pins++)
						{
							if (pins % 16 == 0) printf("\nSrc\n");
							printf("%d:%d ", pins, hv_min_src_idx[pins]);
						}
					}
#					endif				// CWLEE
				}		// is_cal

				VI.Gate(allPins, VI_GATE_OFF_LOZ);
				GX1DcvUtil::setPpmuComp(iPins, false, true);
	    		VI.Disconnect(allPins);
				DIGITAL.Disconnect(allPins, DIGITAL_DCL_TO_DUT);
				VI.ForceV(allPins, 0.0);
			}			// is_cal or is_vrf

			// Disconnect VTT from DUT OUTPUT
			// GX1DcvUtil::connectDriverToDut(iPins, 9);

		} 		// for (int drive_type = 0;  ...

		DIGITAL.SetDriveMode(allPins, DIGITAL_DRV_MODE_OFF);
		GX1DcvUtil::connectPmuToDut(iPins, false);	// Disconnect PPMU to DUT
		GX1DcvUtil::connectPeCalBusSenseToAdc(iPins, false);
		GX1DcvUtil::selectAdcMeasTarget(iPins, PpmuToAdc, NO_CONNECTION, PpmuToAdc, NO_CONNECTION);

		DIGITAL.SetVref(allPins, 0.0);

	} 	// for (int mode = 0; ....

	gx1SuppRef.useCalMode(iPins, 0); // Temp function

	if ((!is_cal) && (!is_vrf))
	{
		GX1DcvUtil::connectCalBusToBackplane(iPins, GX1DcvUtil::CAL_BUS_DISCONNECT);
		hwc.usDelay().wait(reg.getTag(1000).get());

		if (cage0 == 1)
		{
			g_pmu->init(FIRST_THCTL_SLOT);
		}
		if (cage1 == 1)
		{
			g_pmu->init(SECOND_THCTL_SLOT);
		}
		cage0 = cage1 = 0;
	}
	GX1DcvUtil::powerOnDac(iPins, false, 0x1F);

	if (is_cal)
	{
		int	index = 0;
		for (utl_IPinMLIter pinIter(iPins.Begin()); !pinIter.End(); ++pinIter)
		{
			int			reg_data(0);
			int			slot_id = pinIter->GetBoardSlot();
			int			chan_id = pinIter->GetBoardChannel();

			if (superSpeed)
			{
			reg_data =  ROUT_CAL_HS_RO_SINK_WE | (hs_min_sink_idx[index] << ROUT_CAL_HS_RO_SINK_OFFSET) |
        				ROUT_CAL_HS_RO_SRC_WE  | (hs_min_src_idx[index]  << ROUT_CAL_HS_RO_SRC_OFFSET)	|
        				ROUT_CAL_HV_RO_SINK_WE | (hv_min_sink_idx[index] << ROUT_CAL_HV_RO_SINK_OFFSET)	|
        				ROUT_CAL_HV_RO_SRC_WE  | (hv_min_src_idx[index]  << ROUT_CAL_HV_RO_SRC_OFFSET);
			    // reg_data =  ROUT_CAL_SS_SS_RO_SINK_WE | (hs_min_sink_idx[index] << ROUT_CAL_SS_SS_RO_SINK_OFFSET) |
        		// 		    ROUT_CAL_SS_SS_RO_SRC_WE  | (hs_min_src_idx[index]  << ROUT_CAL_SS_SS_RO_SRC_OFFSET);

				if (debug_enable)
                {
                    printf("s=%d c=%d ss sink=%d source=%d\n", slot_id, chan_id, hs_min_sink_idx[index], hs_min_src_idx[index]);
                    printf("s=%d c=%d hv sink=%d source=%d\n", slot_id, chan_id, hv_min_sink_idx[index], hv_min_src_idx[index]);
                }

		   		ss_data.pinInfoStatusData1D[index].slot = slot_id;
		   		ss_data.pinInfoStatusData1D[index].chNum = chan_id;
		   		ss_data.pinInfoStatusData1D[index].expect1D.push_back(0);
				ss_data.pinInfoStatusData1D[index].fixData1D.push_back(reg_data);
				ss_data.pinInfoStatusData1D[index].isPass &= true;

			}
			else
			{
			    reg_data =  ROUT_CAL_HS_RO_SINK_WE | (hs_min_sink_idx[index] << ROUT_CAL_HS_RO_SINK_OFFSET) |
        				    ROUT_CAL_HS_RO_SRC_WE  | (hs_min_src_idx[index]  << ROUT_CAL_HS_RO_SRC_OFFSET)	|
        				    ROUT_CAL_HV_RO_SINK_WE | (hv_min_sink_idx[index] << ROUT_CAL_HV_RO_SINK_OFFSET)	|
        				    ROUT_CAL_HV_RO_SRC_WE  | (hv_min_src_idx[index]  << ROUT_CAL_HV_RO_SRC_OFFSET);

				if (debug_enable)
                {
                    printf("s=%d c=%d hs sink=%d source=%d\n", slot_id, chan_id, hs_min_sink_idx[index], hs_min_src_idx[index]);
                    printf("s=%d c=%d hv sink=%d source=%d\n", slot_id, chan_id, hv_min_sink_idx[index], hv_min_src_idx[index]);
                }

		   		data.pinInfoStatusData1D[index].slot = slot_id;
		   		data.pinInfoStatusData1D[index].chNum = chan_id;
		   		data.pinInfoStatusData1D[index].expect1D.push_back(0);
				data.pinInfoStatusData1D[index].fixData1D.push_back(reg_data);
				data.pinInfoStatusData1D[index].isPass &= true;
			}
			index++;
		}

		if (1)
		{
			int ret(0);

			if (superSpeed)
			{
				ret = ss_data.GX1CalcAndStoreCal(test_id + 1000);

				// Save to H/W
				// GX1DcvUtil::updateCal(iPins, 2, GX1DcvUtil::ROUT_CALS);

				status &= (ret == 0)? true : false;

				ss_data.GX1SaveCalToFile();

				for (int n = 0; n < iPins.GetNumPins(); n++)
				{
	   	 			ss_data.pinInfoStatusData1D[n].expect1D.clear();
					ss_data.pinInfoStatusData1D[n].meas1D.clear();
					ss_data.pinInfoStatusData1D[n].fixData1D.clear();
				}
				ss_data.pinInfoStatusData1D.clear();
			}
			else
			{
				ret = data.GX1CalcAndStoreCal(test_id + 1000);

				status &= (ret == 0)? true : false;

				data.GX1SaveCalToFile();

				for (int n = 0; n < iPins.GetNumPins(); n++)
				{
	   	 			data.pinInfoStatusData1D[n].expect1D.clear();
					data.pinInfoStatusData1D[n].meas1D.clear();
					data.pinInfoStatusData1D[n].fixData1D.clear();
				}
				data.pinInfoStatusData1D.clear();

			}
		}	// !sim_mode
	}	    // is_cal
	if (is_vrf)
	{
		if (superSpeed)
		{
			// GX1DcvUtil::updateCal(iPins, 1);
		}
	}
	GX1DcvUtil::powerOnDriver(iPins, false, 1);

    if (status == true) {
        return DCVAPI::DIAGSTATUS_PASS;
    } else {
        return DCVAPI::DIAGSTATUS_FAIL;
    }
}
