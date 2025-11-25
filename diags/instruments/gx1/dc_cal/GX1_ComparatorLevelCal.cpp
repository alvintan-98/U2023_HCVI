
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
// Module: GX1_ComparatorLevelCal.cpp
//
// Purpose: Do Comparator level calibration.
//
// History:
//          06/03/2013   Rev. 1.0  Created
//
//////////////////////////////////////////////////////////////////////////


#include <vector>
#include "dev/UTLPropertyManager.h"
#include "GX1_ComparatorLevelCal.h"
#include "../common/GX1_CalSupport.h"
#include "../common/GX1PpmuTestSupport.h"
#include "support_lib/gx_config_support/cal_support/GX1BoardCalData.h"
#include "libdiags/thctl_DcvPmu/thctl_DcvPmu.h"             
#include "vector"
#include "string"
#include "DcvApiDiagSupport.h"
#include "core/testerbus/resource/RsrcItemIter.h"
#include "core/testerbus/resource/SlotRsrcIter.h"
#include "genericDlog.h"                                        // for GenericDlog::
#include "GX1_CalIDRegistry.h"
#include "../common/GX1_DiagUtil.h"                             // for GX1DcvUtil
#include "libdiags/DcvUtils/DcvZoneSearch.h"
#include "libdiags/DcvUtils/DcvUtils.h"
#include "support_lib/gx_digital/gx_support/GXDigitalSupport.h"

#include <math.h>

#define	RUN_CMPH_CAL				1
#define	FILT_OUT_SEARCH_DATA		1
#define CAL_LINEAR_SEARCH_STEP		1
#define VRF_LINEAR_SEARCH_STEP		1
#define	DISPLAY_ADC_MEASURE			0
#define	DRIVER_VALIDATION_DISABLE	1
#define	HOT_ZONE_TESTING			1						// 0: all in one zone; 1: one zone per slot

#define	DISPLAY_EXECUTION_TIME		0
#define DISPLAY_HOT_ZONE			0
#define	DISPLAY_VIH_VALUE			0
#define	DISPLAY_8000_READINGS		0

#undef	USE_REG_READ

using namespace LTXC;
using namespace DCV;
using namespace DCV::GX1;
using namespace DCVAPI;
using namespace UTL;
using namespace LTXC::Core;
using namespace LTXC::PHX_GX1::SEG1;
using namespace LTXC::PHX_GX1::SEG1::PE;
using namespace LTXC::PHX_GX1::SEG1::STG;

static const int	SEARCH_SAMPLE_COUNT	 = 50;
static const double	SEARCH_FILT_RATE	 = 0.10;
static const int	SAMPLE_COUNT         = 30;
static const int	CAL_TEST_POINT_COUNT = 64 * 2;
static const int	VRF_TEST_POINT_COUNT = 7;
static const int	CHK_TEST_POINT_COUNT = 6;
static const int    CAL_DAC_HI_POINT	 = 0x03FF;	// High check point for each segment

static int			verbose              = 0;

// The hard code values are defined under
// \\cafsrv2\Stinger\DC_Cal\PMUPP_and_Levels_DC_Cal_test_points_limits_2-22-2013
static const double		VOL_VOH_LOW_LIM		=  -1.2;
static const double		VOL_VOH_HIGH_LIM	=   5.7;

static const int search_start = (-1.0 + 1.4) / 112.9e-6 + 0.5; //-1.0 because the driver can only reach -1.0v
static const int search_stop  = ( 5.7 + 1.4) / 112.9e-6 + 0.5;
static const int LINEAR_STEP_ZONE_PADDING	 = 9; // add some padding steps to the linear search to search 9 wider steps further than the hotzone.

class ComparatorStep : public DCV::DcvSearchStep
{
private:
	unsigned int	comp_type;		// 0: CompH 1: CompL
	unsigned int	drv_hi;

public:
	//******************************************************
	//*	Constructor
	//******************************************************
	ComparatorStep(
		const utl_IPinML   &iPins,
		unsigned int        pins_per_hotzone,
		unsigned int        samples_per_exec,
		double              LSB
    ) : DcvSearchStep(iPins, pins_per_hotzone, samples_per_exec, LSB, LINEAR_STEP_ZONE_PADDING) {}
	
	//******************************************************
	//* Destructor
	//******************************************************
	~ComparatorStep() {}

	//******************************************************
	//*
	//******************************************************
	void SetDriveValue(int value)
	{
		drv_hi = value;
	}

	//******************************************************
	//*
	//******************************************************
	void SetCompType(int type)
	{
		comp_type = type;
	}

	//******************************************************
	//*
	//******************************************************
	virtual bool SetupStep(const utl_IPinML &zone_pin, int drv_val)
	{
		bool  wait_status;
		PinML pins = UTL_GetPinMLFromPgid(zone_pin.GetPgid());

		DIGITAL.SetVih(pins, LSB * drv_val - 1.4);

		wait_status = GX1DcvUtil::checkLevAdcBusy(zone_pin);
		if (wait_status == false)
		{
			DCV::GenericDlog::DLogFailMessage(TR_NO_INT, TR_NO_INT, 10,
							"ADC is busy, measurements may not be trustable.", "");
		}

#		if (DISPLAY_VIH_VALUE)
		char ss[128];
		sprintf(ss, "SetupStep: VIH=%X val=%e", drv_val, (LSB *drv_val - 1.4));
		GenericDlog::DLog(50000, ss, 0, 0, 0, U_INT, "", 0, 0);	// CWLEE Debug statement
#		endif

		return true;
	}

	//******************************************************
	//* Use default
	//******************************************************
#	if (1)
	bool ExecuteStep()
	{
		Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
		Core::Register &reg(hwc.getRegister());
		hwc.usDelay().wait(reg.getTag(5).get());

		return true;
	};
#	endif

	//******************************************************
	//*
	//******************************************************

	virtual void GetSampleCounts(const utl_IPinML &zone_pin, UTL::UnsignedS1D &count)
	{
		//  Cosmos::CpuTickTime	exec_time;
		int pin_count = zone_pin.GetNumPins();
		int offset;

		count.Resize(pin_count, 0);

		if (comp_type == 0) // CompH
		{
		    // GenericDlog::DLog(50000, "Compare High", 0, 0, 0, U_INT, "", 0, 0);	// CWLEE Debug statement
			offset = PE::TGFMT_CH_OFFSET;
		}
		else				// CompL
		{
			offset = PE::TGFMT_CL_OFFSET;
		    // GenericDlog::DLog(50000, "Compare Low", 0, 0, 0, U_INT, "", 0, 0);	// CWLEE Debug statement
		}


		// Get the hardware context
		HWContext &hwc(HWContext::getCurrentThreadHWContext());
		Register  &reg(hwc.getRegister());
		// DMA access buffer for the HW transaction, sized for the max number
		// of resources. The buffer can auto-resize if neccessary
		DmaAccessBuffer dmaBuff(hwc.getRegister(), zone_pin.GetNumSRecs());
    
		// Need to do one segment at a time in case MT is disabled:
		Cosmos::ArrayOfInt  rdata(samplesPerExec *64); // One Array for all channels
		int index = 0;
		int indexSeg = 0;
		// loop on every segment and get the failcount.
		for (SegmentRsrcIter segItr(zone_pin.GetFilteredTesterBusResource()); !segItr.atEnd(); ++segItr)
		{
		 	// Loop through the individual resources and post a read
		 	// into the DMA buffer:
		 	int idx(0); // this is the count of 1 pin 50 times.
		 	int numOfPinsIter(0);
		 	for (RsrcItemIter rItr(*segItr); !rItr.atEnd(); ++rItr, ++numOfPinsIter)
		 	{
				// Select the RegisterBus object for the resource item:
				dmaBuff.setResource(*rItr);
				Cosmos::ArrayOfInt pinArr(&rdata[samplesPerExec*numOfPinsIter], samplesPerExec, false);
				dmaBuff.postDmaRead(PE::TGFMT, pinArr);
		 	}
		 	// Process the buffer and wait for the tag, i.e. for the DMA to
		 	// finish. Clear the DMA buffer for the next segment after that.
		 	dmaBuff.doDma();           

		 	index = indexSeg; // set the begining of this segment.
		 	for (int loopIdx(0); loopIdx <numOfPinsIter; ++loopIdx) // loop on all pins(idx) in this segment
		 	{
		 		for (int cnt = (loopIdx*samplesPerExec); cnt < ((loopIdx*samplesPerExec)+samplesPerExec); cnt++)
				{
					if ((rdata[cnt] >> offset) & 0x01)
					{
						count[index] = count[index] + 1;
					}
				}
				index++;
			}//for (int cnt = 0; cnt < samplesPerExec
			indexSeg = index;// saves the begining index for the next segment
			dmaBuff.clear();    
		}//for (SegmentRsrcIter segItr

#		if (FILT_OUT_SEARCH_DATA)
		// In order to speed up searching speed, this arrpoach may reduce the linear search range
		index = 0;
		int llim  = SEARCH_SAMPLE_COUNT * SEARCH_FILT_RATE;
		int ulim  = SEARCH_SAMPLE_COUNT * (1 - SEARCH_FILT_RATE);

		for (utl_IPinMLIter pIter=zone_pin.Begin(); !pIter.End(); ++pIter)
		{
			if (count[index] <= llim)
			{
				count[index] = 0;
			}
			else if (count[index] >= ulim)
			{
				count[index] = SEARCH_SAMPLE_COUNT;
			}

         
			index++;
		}
#		endif // FILT_OUT_SEARCH_DATA

		// double my_time(Cosmos::CpuTickTime().time(exec_time));
		// std::cout<<"GetSampleCounts dmaBuff.doDma 50 sample * pins.  Execution time is: "<< Cosmos::SecondsValue(my_time)<<std::endl;

		return;
	}

	//******************************************************
	//* Use default
	//******************************************************
#	if (0) 
	double AnalyzeSearch(
			const std::string &pinName,
			int zoneStart,
			int zoneStop,
			UTL::UnsignedS1D &perPinCounts,
			unsigned int       step_size,
			size_t totalSamples)
	{


		return(0.1);
	};
#	endif

};	// class ComparatorStep

void
GX1_ComparatorLevelCal::InitParams(const utl_IPinML& iPins)
{
   GX::GXDigitalSupport &gx1SuppRef(GX::GXDigitalSupport::reference());
   DCVAPI::DiagSupportAPI::GetCharParameter("Cal_Upper_Limit",  cal_upper_limit);
   DCVAPI::DiagSupportAPI::GetCharParameter("Cal_Lower_Limit",  cal_lower_limit);
   DCVAPI::DiagSupportAPI::GetCharParameter("Cal_Delta_Limit",  cal_delta_limit);
   DCVAPI::DiagSupportAPI::GetCharParameter("Vrf_Max_Point",	vrf_max_point);
   DCVAPI::DiagSupportAPI::GetCharParameter("Vrf_Min_Point",	vrf_min_point);
   DCVAPI::DiagSupportAPI::GetCharParameter("Vrf_Point_Count",	vrf_point_count);
   
   if (gx1SuppRef.isLessThanRevD(iPins)){
     DCVAPI::DiagSupportAPI::GetCharParameter("Vrf_Offset",       vrf_offset);
      DCVAPI::DiagSupportAPI::GetCharParameter("Vrf_Percent",       vrf_percent);
   }
   else{
     DCVAPI::DiagSupportAPI::GetCharParameter("Vrf_Offset_REVD",  vrf_offset);
     DCVAPI::DiagSupportAPI::GetCharParameter("Vrf_Percent_REVD",  vrf_percent);
   }

   DCVAPI::DiagSupportAPI::GetCharParameter("DAC_Ctrl",       	dac_ctrl_val);
   DCVAPI::DiagSupportAPI::GetCharParameter("Verbose",       	dbg_verbose);
}

void
GX1_ComparatorLevelCal::GetParams(const utl_IPinML& iPins)
{
   GX::GXDigitalSupport &gx1SuppRef(GX::GXDigitalSupport::reference());
   DCVAPI::DiagSupportAPI::GetCharParameter("Cal_Upper_Limit",  cal_upper_limit);
   DCVAPI::DiagSupportAPI::GetCharParameter("Cal_Lower_Limit",  cal_lower_limit);
   DCVAPI::DiagSupportAPI::GetCharParameter("Cal_Delta_Limit",  cal_delta_limit);
   DCVAPI::DiagSupportAPI::GetCharParameter("Vrf_Max_Point",	vrf_max_point);
   DCVAPI::DiagSupportAPI::GetCharParameter("Vrf_Min_Point",	vrf_min_point);
   DCVAPI::DiagSupportAPI::GetCharParameter("Vrf_Point_Count",	vrf_point_count);

   if (gx1SuppRef.isLessThanRevD(iPins)){
     DCVAPI::DiagSupportAPI::GetCharParameter("Vrf_Offset",       vrf_offset);
      DCVAPI::DiagSupportAPI::GetCharParameter("Vrf_Percent",       vrf_percent);
   }
   else{
     DCVAPI::DiagSupportAPI::GetCharParameter("Vrf_Offset_REVD",  vrf_offset);
     DCVAPI::DiagSupportAPI::GetCharParameter("Vrf_Percent_REVD",  vrf_percent);
   }

   DCVAPI::DiagSupportAPI::GetCharParameter("DAC_Ctrl",       	dac_ctrl_val);
   DCVAPI::DiagSupportAPI::GetCharParameter("Verbose",       	dbg_verbose);
}


/*
** Execute is intended for testing Ref Clock
*/
LTXC::DCVAPI::DiagStatus GX1_ComparatorLevelCal::Execute(const utl_IPinML& iPins)
{
  GX::GXDigitalSupport &gx1SuppRef(GX::GXDigitalSupport::reference());
    bool		status			= true;
	bool		wait_status;
	bool		is_sim;
	bool		is_cal			= false;
	bool		is_vrf			= false;
	int			end_point;
	int			test_id 		= 0;
    char		message1[128];
    char		message2[128];

	double		start_point;
	double		delta_point;
	double *	test_points;

	double		chk_test_points[CHK_TEST_POINT_COUNT] =
				 	{ -0.50, -0.2, 0.0, 1.0, 3.0, 5.0 };		// Need input for the check points

	std::string taskName = DCVAPI::DiagSupportAPI::GetExternalName();

    GenericDlog::useRegistry(localRegistry);

#	if (DRIVER_VALIDATION_DISABLE)
	UTL_PROPERTY_MANAGER::SetPropertyValidation(false);
#	endif

   	PinML allPin = UTL_GetPinMLFromPgid(iPins.GetPgid());

	GetParams(iPins);
	Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
	Core::Register &reg(hwc.getRegister());

	verbose = dbg_verbose;

	if(taskName.compare("Comparator Level Cal") == 0)
	{
    	GenericDlog::DLogTestTitle("Comparator Level Cal");
		sprintf(message1, "Comparator High Cal");
		sprintf(message2, "Comparator Low Cal");
		end_point   = CAL_TEST_POINT_COUNT;
		is_cal		= true;
	}
	else if(taskName.compare("Comparator Level Vrf") == 0)
	{
    	GenericDlog::DLogTestTitle("Comparator Level Vrf");
		sprintf(message1, "Comparator High Vrf");
		sprintf(message2, "Comparator Low Vrf");
		start_point = vrf_min_point;
		delta_point = (vrf_max_point - vrf_min_point) / (vrf_point_count - 1);
		end_point   = vrf_point_count;
		is_vrf   = true;
	}
	else if(taskName.compare("Comparator Level Chk") == 0)
	{
    	GenericDlog::DLogTestTitle("Comparator Level Chk");
		sprintf(message1, "Comparator High Chk");
		sprintf(message2, "Comparator Low Chk");
		test_points = chk_test_points;
		end_point   = CHK_TEST_POINT_COUNT;
	}

    UTL_DRIVER_MANAGER *dvrMgr = UTL_DRIVER_MANAGER::GetDriverManager();
    is_sim = dvrMgr->isSimulator();

	// This section is used for GX1 board bringup. we may trash this section later.
	if (is_vrf)
	{
		GX1DcvUtil::tempTouchDacCtrl(iPins, dac_ctrl_val);
	}

	// Setup PPMU compensation
	GX1DcvUtil::setPpmuComp(iPins, true, false);

	//******************************************************************************************************
	// The algorithm is provided by Howard.
	// Our original comparator levels cal was going to use 5 samples per comparator in a search that
	// would take something like 21 seconds per comparator for 192 channels.(and we have 2 comparators).
	// However, now, due to the new DC segment table, we need to take 128 sample for each comparator.
	// This will take about 9 minute per comparator (18 minutes per board)This is pretty long for a cal.
	//
	// We should like to change the comparator cal to first directly calibrate the DAC, all 128 points,
	// and then calibrate the comparator at 1 to 5 points at the end.  (start with 1 point but make it
	// expandable)
	//
	// So the new steps.  Do once form CPML and once for CMPH
	// 1. Hook up the comparator DAC to the ADC via the special diag connections
	// 	  a. PMU_FV_ICLMP.PMU_TESTMODE=4, "COMPL DAC"  (or 5 for CMPH DAC)
	// 	  b. CHAN_BUS.MH_SELGP = 0, "PMU"
	// 	  c.  CHANBUS.MH_SEL = 2, "FV_MUX_Output"
	// 	  d. CHAN_BUS.ML_SELGP = 0, "PMU"
	// 	  e.  CHANBUS.ML_SEL = 2, "GND_REF"   ( Note:  possibly we should use 1, "DGS"?)
	//
	// 2. Go through the 128 cooperator test point in parallel on all 192 channels,  reading the output with
	//    the ADC's
	// 	  a. compute the 64 offsets and 64 gains for the DAC segment table (but do no lod them yet.)
	//
	// 3.  Clear the test modes,  (PMU_FV_ICLMP.PMU_TESTMODE = 0, CHANBUS.MH_SEL = 2,  CHANBUS.ML_SEL = 1)
	//
	// 4. Now go through a normal comparator search as originally planned, but only on 1 (possibly up to 5)
	//    points.
	// 	  a.  Nominally check the point 0x8000.  This is the center point in the table of 64 offsets.
	//    b.  Determine the offfset of the comparator measurement eg Comparator_Offset =
	//                                                  Compare_Search_Meas@0x8000 - ADC_MEAS@0x8000
	// 	  c.  Add this offset to all 64 segments offsets.  Do not chagne the gain.
	//
	// Now you have a compare cal table that can be written to the cal table and loaded to the FPGA.
	//******************************************************************************************************
	if (is_cal)
	{
		bool			check;
		unsigned int	pinCount = iPins.GetNumSRecs();

    	GX1LevelCMPHCalfactors	data_hi;
    	GX1LevelCMPLCalfactors	data_lo;

    	data_hi.GX1InitCal(iPins); //initialize and load calfactors
    	data_lo.GX1InitCal(iPins); //initialize and load calfactors
    	data_hi.pinInfoStatusData1D.assign(iPins.GetNumPins(), DCV::PinInfoStatusData());
    	data_lo.pinInfoStatusData1D.assign(iPins.GetNumPins(), DCV::PinInfoStatusData());

		GX1DcvUtil::selectAdcMeasTarget(iPins, PpmuToAdc, FV_DAC, PpmuToAdc, PMU_DGS);
		GX1DcvUtil::setMvMi(iPins, 0);		// MV

		// Disconnect ADC from cal bus (Open switch C)
		GX1DcvUtil::connectPeCalBusSenseToAdc(iPins, false);

		// Turn on PMU power, VI.Coonect will do this. -- CWLEE
		// GX1DcvUtil::powerOnPmu(iPins, true);

		DIGITAL.SetInstrumentMode(allPin, "GX1:PWRMODE:HIVOLTAGE");

		// Use VIH as the drive source
		DIGITAL.SetDriveMode(allPin, DIGITAL_DRV_MODE_HIGH);
		DIGITAL.Connect(allPin, DIGITAL_DCL_TO_DUT);

		//********************************************************
		// Start comparator high (VOH) to calculate its basic
		// measurement base and gain of each segment.
		//********************************************************

		FloatS1D	cmph_0x8000(pinCount, 0.0);
		FloatS1D	cmpl_0x8000(pinCount, 0.0);
		FloatS1D	cmph_offset(pinCount, 0.0);
		FloatS1D	cmpl_offset(pinCount, 0.0);

		// This is a temp fix for fail on vrf -500mV and 800 mV	 - CWLEE 20150327
		DcvUtils::RegWrite(iPins, LTXC::PHX_GX1::SEG1::STG::CMPH_TH_REF,	0x8000,	verbose, 500);
		DcvUtils::RegWrite(iPins, LTXC::PHX_GX1::SEG1::STG::CMPL_TH_REF,	0x8000,	verbose, 500);
		DcvUtils::RegWrite(iPins, LTXC::PHX_GX1::SEG1::STG::PMU_FV_REF,		0x8000,	verbose, 500);
		DcvUtils::RegWrite(iPins, LTXC::PHX_GX1::SEG1::STG::PMU_FI_REF,		0x0000,	verbose, 500);

#		if (RUN_CMPH_CAL)
		// Set test mode to COMPH DAC
		DcvUtils::RegWrite(iPins, PMU_FV_ICLMP,
					PMU_FV_ICLMP_PMU_TESTMODE_WE | (0x05 << PMU_FV_ICLMP_PMU_TESTMODE_OFFSET), verbose, 100);

		for (int point = 0; point < end_point; point+=2)
		{
			FloatS1D	meas0(pinCount, 0.0);
			FloatS1D	meas1(pinCount, 0.0);

			double		reg_val0 = 0x400 * (point / 2) + 0x3FF * (point % 2);
			double		reg_val1 = 0x400 * ((point+1) / 2) + 0x3FF * ((point+1) % 2);

			double 		test_voltage0 = 112.9e-6 * reg_val0 - 1.40;
			double 		test_voltage1 = 112.9e-6 * reg_val1 - 1.40;

			DcvUtils::RegWrite(iPins, LTXC::PHX_GX1::SEG1::STG::CMPH_TH_REF, reg_val0,	verbose, 500);
			wait_status = GX1DcvUtil::checkLevAdcBusy(iPins);
			if (wait_status == false)
			{
				DCV::GenericDlog::DLogFailMessage(TR_NO_INT, TR_NO_INT, test_id,
								"ADC is busy, measurements may not be trustable.", "");
			}
			hwc.usDelay().wait(reg.getTag(500).get());

			GX1DcvUtil::readADCVoltageMeasure(iPins, SAMPLE_COUNT, meas0, test_voltage0, true);
			// check = GenericDlog::DLog(0, "Point 0x000", 0, 0, 0, U_INT, "", 0, 0);	// Break point debug statement

			int		index = 0;
			char	message[128];

			sprintf(message, "CMPH measurement segment %d point 0", point/2);
	    	for (utl_IPinMLIter pinIter(iPins.Begin()); !pinIter.End(); ++pinIter)
			{
				int			slot_id = pinIter->GetBoardSlot();
				int			chan_id = pinIter->GetBoardChannel();
				bool		check;

				check = GenericDlog::DLog(test_id + point * 4, slot_id, chan_id, meas0[index],
				 									test_voltage0, test_voltage0 - 1.0, test_voltage0 + 1.0,
   				 		 							DCV::DLOG_SCALE_AUTO, DCV::DLOG_UNIT_VOLT, message);

				data_hi.pinInfoStatusData1D[index].meas1D.push_back(meas0[index]);
	    		data_hi.pinInfoStatusData1D[index].slot = slot_id;
	    		data_hi.pinInfoStatusData1D[index].chNum = chan_id;
				data_hi.pinInfoStatusData1D[index].isPass &= check;

				index++;
			}

			DcvUtils::RegWrite(iPins, LTXC::PHX_GX1::SEG1::STG::CMPH_TH_REF,	reg_val1,	verbose, 500);
			hwc.usDelay().wait(reg.getTag(500).get());

			GX1DcvUtil::readADCVoltageMeasure(iPins, SAMPLE_COUNT, meas1, test_voltage1, true);
			// check = GenericDlog::DLog(0, "Point 0x3ff", 0, 0, 0, U_INT, "", 0, 0);	// Break point debug statement

			sprintf(message, "CMPH measurement segment %d point 1", point/2);
			index = 0;
	    	for (utl_IPinMLIter pinIter(iPins.Begin()); !pinIter.End(); ++pinIter)
			{
				int			slot_id = pinIter->GetBoardSlot();
				int			chan_id = pinIter->GetBoardChannel();
				bool		check;

				check = GenericDlog::DLog(test_id + point * 4 + 1, slot_id, chan_id, meas1[index],
				 									test_voltage1, test_voltage1 - 1.0, test_voltage1 + 1.0,
   				 		 							DCV::DLOG_SCALE_AUTO, DCV::DLOG_UNIT_VOLT, message);

				data_hi.pinInfoStatusData1D[index].meas1D.push_back(meas1[index]);
	    		data_hi.pinInfoStatusData1D[index].slot = slot_id;
	    		data_hi.pinInfoStatusData1D[index].chNum = chan_id;
				data_hi.pinInfoStatusData1D[index].isPass &= check;

				index++;
			}

			if (verbose)
			{
				for (int pin = 0; pin < pinCount; pin++)
				{
					double gain = (meas1[pin] - meas0[pin]) / (test_voltage1 - test_voltage0);
					printf("VOH pin=%d t0=%f t1=%f m0=%f m1=%f base=%f gain=%f\n", pin, test_voltage0,
										test_voltage1, meas0[pin], meas1[pin], meas0[pin], gain);
				}
			}
		}
#		endif // RUN_CMPH_CAL

		//********************************************************
		// Start comparator low (VOL) to calculate its basic
		// measurement base and gain of each segment.
		//********************************************************

		// Set test mode to COMPL DAC
		DcvUtils::RegWrite(iPins, PMU_FV_ICLMP,
					PMU_FV_ICLMP_PMU_TESTMODE_WE | (0x04 << PMU_FV_ICLMP_PMU_TESTMODE_OFFSET), verbose, 100);

		// This is a temp fix for fail on vrf -500mV and 800 mV	 - CWLEE 20150327
		DcvUtils::RegWrite(iPins, LTXC::PHX_GX1::SEG1::STG::CMPH_TH_REF,	0x8000,	verbose, 500);
		DcvUtils::RegWrite(iPins, LTXC::PHX_GX1::SEG1::STG::CMPL_TH_REF,	0x8000,	verbose, 500);
		DcvUtils::RegWrite(iPins, LTXC::PHX_GX1::SEG1::STG::PMU_FV_REF,		0x8000,	verbose, 500);
		DcvUtils::RegWrite(iPins, LTXC::PHX_GX1::SEG1::STG::PMU_FI_REF,		0x0000,	verbose, 500);

		for (int point = 0; point < end_point; point+=2)
		{
			FloatS1D	meas0(pinCount, 0.0);
			FloatS1D	meas1(pinCount, 0.0);

			double		reg_val0 = 0x400 * (point / 2) + 0x3FF * (point % 2);
			double		reg_val1 = 0x400 * ((point+1) / 2) + 0x3FF * ((point+1) % 2);

			double 		test_voltage0 = 112.9e-6 * reg_val0 - 1.40;
			double 		test_voltage1 = 112.9e-6 * reg_val1 - 1.40;

			DcvUtils::RegWrite(iPins, LTXC::PHX_GX1::SEG1::STG::CMPL_TH_REF,	reg_val0,	verbose, 500);
			if (wait_status == false)
			{
				DCV::GenericDlog::DLogFailMessage(TR_NO_INT, TR_NO_INT, test_id,
								"ADC is busy, measurements may not be trustable.", "");
			}
			hwc.usDelay().wait(reg.getTag(500).get());

			GX1DcvUtil::readADCVoltageMeasure(iPins, SAMPLE_COUNT, meas0, test_voltage0, true);
			// check = GenericDlog::DLog(0, "Point 0x000", 0, 0, 0, U_INT, "", 0, 0);	// Break point debug statement

			int	index = 0;
			char	message[128];

			sprintf(message, "CMPL measurement segment %d point 0", point/2);
	    	for (utl_IPinMLIter pinIter(iPins.Begin()); !pinIter.End(); ++pinIter)
			{
				int			slot_id = pinIter->GetBoardSlot();
				int			chan_id = pinIter->GetBoardChannel();
				bool		check;
				// CWLEE: Limits have to be adjusted later
				check = GenericDlog::DLog(test_id + point * 4 + 2, slot_id, chan_id, meas0[index],
				 									test_voltage0, test_voltage0 - 1.0, test_voltage0 + 1.0,
   				 		 							DCV::DLOG_SCALE_AUTO, DCV::DLOG_UNIT_VOLT, message);

				data_lo.pinInfoStatusData1D[index].meas1D.push_back(meas0[index]);
	    		data_lo.pinInfoStatusData1D[index].slot = slot_id;
	    		data_lo.pinInfoStatusData1D[index].chNum = chan_id;
				data_lo.pinInfoStatusData1D[index].isPass &= check;

				index++;
			}

			DcvUtils::RegWrite(iPins, LTXC::PHX_GX1::SEG1::STG::CMPL_TH_REF,	reg_val1,	verbose, 500);
			hwc.usDelay().wait(reg.getTag(500).get());

			GX1DcvUtil::readADCVoltageMeasure(iPins, SAMPLE_COUNT, meas1, test_voltage1, true);
			// check = GenericDlog::DLog(0, "Point 0x3ff", 0, 0, 0, U_INT, "", 0, 0);	// Break point debug statement
			sprintf(message, "CMPL measurement segment %d point 1", point/2);
			index = 0;
	    	for (utl_IPinMLIter pinIter(iPins.Begin()); !pinIter.End(); ++pinIter)
			{
				int			slot_id = pinIter->GetBoardSlot();
				int			chan_id = pinIter->GetBoardChannel();
				bool		check;

				check = GenericDlog::DLog(test_id + point * 4 + 3, slot_id, chan_id, meas1[index],
				 									test_voltage1, test_voltage1 - 1.0, test_voltage1 + 1.0,
   				 		 							DCV::DLOG_SCALE_AUTO, DCV::DLOG_UNIT_VOLT, message);

				data_lo.pinInfoStatusData1D[index].meas1D.push_back(meas1[index]);
	    		data_lo.pinInfoStatusData1D[index].slot = slot_id;
	    		data_lo.pinInfoStatusData1D[index].chNum = chan_id;
				data_lo.pinInfoStatusData1D[index].isPass &= check;

				index++;
			}

			if (verbose)
			{
				for (int pin = 0; pin < pinCount; pin++)
				{
					double gain = (meas1[pin] - meas0[pin]) / (test_voltage1 - test_voltage0);
					printf("VOL pin=%d t0=%f t1=%f m0=%f m1=%f base=%f gain=%f\n", pin, test_voltage0,
										test_voltage1, meas0[pin], meas1[pin], meas0[pin], gain);
				}
			}
		}
#		if (RUN_CMPH_CAL)
		data_hi.GX1CalcAndStoreCal(0, 0);
#		endif			
		data_lo.GX1CalcAndStoreCal(0, 0);
		//*******************************************************************************
		// Complete both VOH and VOL base value and gain calculation of each segment
		//*******************************************************************************


		//*******************************************************************************
		// Measure the comparator set with 0x8000 using ADC with cal factor applied.
		//*******************************************************************************
		DcvUtils::RegWrite(iPins, LTXC::PHX_GX1::SEG1::STG::CMPH_TH_REF,	0x8000,	verbose, 500);
		DcvUtils::RegWrite(iPins, LTXC::PHX_GX1::SEG1::STG::CMPL_TH_REF,	0x8000,	verbose, 500);
		DcvUtils::RegWrite(iPins, LTXC::PHX_GX1::SEG1::STG::PMU_FV_REF,		0x8000,	verbose, 500);
		DcvUtils::RegWrite(iPins, LTXC::PHX_GX1::SEG1::STG::PMU_FI_REF,		0x0000,	verbose, 500);

		// Set test mode to COMPH DAC
		DcvUtils::RegWrite(iPins, PMU_FV_ICLMP,
					PMU_FV_ICLMP_PMU_TESTMODE_WE | (0x05 << PMU_FV_ICLMP_PMU_TESTMODE_OFFSET), verbose, 100);

		unsigned 	mid_point		= 0x8000;
		double 		mid_point_volt	= 112.9e-6 * mid_point - 1.40;

		wait_status = GX1DcvUtil::checkLevAdcBusy(iPins);
		if (wait_status == false)
		{
			DCV::GenericDlog::DLogFailMessage(TR_NO_INT, TR_NO_INT, test_id,
								"ADC is busy, measurements may not be trustable.", "");
		}
		hwc.usDelay().wait(reg.getTag(500).get());

		GX1DcvUtil::readADCVoltageMeasure(iPins, SAMPLE_COUNT, cmph_0x8000, mid_point_volt, true);

		DcvUtils::RegWrite(iPins, LTXC::PHX_GX1::SEG1::STG::CMPH_TH_REF,	0x8000,	verbose, 500);
		DcvUtils::RegWrite(iPins, LTXC::PHX_GX1::SEG1::STG::CMPL_TH_REF,	0x8000,	verbose, 500);
		DcvUtils::RegWrite(iPins, LTXC::PHX_GX1::SEG1::STG::PMU_FV_REF,		0x8000,	verbose, 500);
		DcvUtils::RegWrite(iPins, LTXC::PHX_GX1::SEG1::STG::PMU_FI_REF,		0x0000,	verbose, 500);

		// Set test mode to COMPL DAC
		DcvUtils::RegWrite(iPins, PMU_FV_ICLMP,
					PMU_FV_ICLMP_PMU_TESTMODE_WE | (0x04 << PMU_FV_ICLMP_PMU_TESTMODE_OFFSET), verbose, 100);
		wait_status = GX1DcvUtil::checkLevAdcBusy(iPins);
		if (wait_status == false)
		{
			DCV::GenericDlog::DLogFailMessage(TR_NO_INT, TR_NO_INT, test_id,
								"ADC is busy, measurements may not be trustable.", "");
		}
		hwc.usDelay().wait(reg.getTag(500).get());

		GX1DcvUtil::readADCVoltageMeasure(iPins, SAMPLE_COUNT, cmpl_0x8000, mid_point_volt, true);
#		if (DISPLAY_8000_READINGS)
		{
			int m = 0;
	    	for (utl_IPinMLIter pinIter(iPins.Begin()); !pinIter.End(); ++pinIter)
			{
				int			slot_id = pinIter->GetBoardSlot();
				int			chan_id = pinIter->GetBoardChannel();

				printf("slot=%d chan=%d cmph_0x8000=%f cmpl_0x8000=%f\n", slot_id, chan_id, cmph_0x8000[m], cmpl_0x8000[m]);

				m++;
			}
		}
#		endif // DISPLAY_8000_READINGS

		//*******************************************************************************
		// Start searching process to find the offset of the base value.
		//*******************************************************************************
		DcvUtils::RegWrite(iPins, LTXC::PHX_GX1::SEG1::STG::CMPH_TH_REF,	0x8000,	verbose, 500);
		DcvUtils::RegWrite(iPins, LTXC::PHX_GX1::SEG1::STG::CMPL_TH_REF,	0x8000,	verbose, 500);
		DcvUtils::RegWrite(iPins, LTXC::PHX_GX1::SEG1::STG::PMU_FV_REF,		0x8000,	verbose, 500);
		DcvUtils::RegWrite(iPins, LTXC::PHX_GX1::SEG1::STG::PMU_FI_REF,		0x0000,	verbose, 500);

		// Make sure the DAC at mid-scale before disconnect PMU from FV to prevent PMU latch up.
		wait_status = GX1DcvUtil::checkLevAdcBusy(iPins);
		if (wait_status == false)
		{
				DCV::GenericDlog::DLogFailMessage(TR_NO_INT, TR_NO_INT, test_id,
								"ADC is busy, measurements may not be trustable.", "");
		}

		// Reset test mode to FV DAC
		DcvUtils::RegWrite(iPins, PMU_FV_ICLMP, PMU_FV_ICLMP_PMU_TESTMODE_WE, verbose, 100);

		VI.ForceV(allPin, 0);
		VI.Gate(allPin, VI_GATE_ON);

		GX1DcvUtil::setPpmuComp(iPins, true, false);
		VI.SetBandwidthV(allPin, VI_COMP_MIN_OVERSHOOT, 100.0e-12);
		VI.SetMeasureIRange(allPin, 2.0e-3);

		// Connect all PMU paths
		VI.ConnectDZ(allPin, VI_MODE_LOCAL);
		hwc.usDelay().wait(reg.getTag(500).get());

		// GX1DcvUtil::powerOnDriver(iPins, true, 0);

		ComparatorStep	search_step(iPins, HOT_ZONE_TESTING, SEARCH_SAMPLE_COUNT, STG::CMPL_TH_REF_VAL_LSB);

		double test_voltage = 2.299600;		// check point 0x8000

		//********************************************************
		// Start comparator high (VOH) search and find its measurement
		//********************************************************
		UTL::IntS1D		bottom_result;
		UTL::IntS1D		top_result;
		UTL::FloatS1D	pin_result;

		UTL::IntS1D		bottom_result_1;
		UTL::IntS1D		top_result_1;
		UTL::FloatS1D	pin_result_1;

		UTL::IntS1D		bottom_result_2;
		UTL::IntS1D		top_result_2;
		UTL::FloatS1D	pin_result_2;

#		if (RUN_CMPH_CAL)
    	status	= true;

		DIGITAL.SetVoh(allPin, test_voltage);

		DIGITAL.SetVol(allPin, 	VOL_VOH_LOW_LIM);

		search_step.SetCompType(0); // VOH

		wait_status = GX1DcvUtil::checkLevAdcBusy(iPins);
		if (wait_status == false)
		{
				DCV::GenericDlog::DLogFailMessage(TR_NO_INT, TR_NO_INT, test_id,
								"ADC is busy, measurements may not be trustable.", "");
		}
		status = DcvSearchFindZoneBoundaries(search_step, search_start, search_stop, 1,
										SEARCH_SAMPLE_COUNT, bottom_result, top_result);

#		if (DISPLAY_HOT_ZONE)
		{
			if (HOT_ZONE_TESTING == 0)
			{
				printf("top=%d bottom=%d diff=%d\n",  top_result[0], bottom_result[0], top_result[0] - bottom_result[0]);
			}
			else
			{
				int index = 0;
				const Core::Resource slotrsrc(iPins.GetFilteredTesterBusResource());
				for (Core::SlotRsrcIter slotItr(slotrsrc); !slotItr.atEnd(); ++slotItr)
				{
					int slot = slotItr.getSlotId();

					printf("slot=%d top=%d bottom=%d diff=%d\n", slot, top_result[index], bottom_result[index], top_result[index] - bottom_result[index]);
					index++;
				}
			}
		}
#		endif  // DISPLAY_HOT_ZONE

		// printf("VOH top=%X bottom=%X\n", top_result[0], bottom_result[0]);
		status = DcvLinearSearch(search_step, bottom_result, top_result, CAL_LINEAR_SEARCH_STEP, SEARCH_SAMPLE_COUNT, pin_result);

		if (status == false)
		{
			const Core::Resource slotrsrc(iPins.GetFilteredTesterBusResource());
			for (Core::SlotRsrcIter slotItr(slotrsrc); !slotItr.atEnd(); ++slotItr)
			{
				int slot = slotItr.getSlotId();
				GenericDlog::DLogFailMessage(slot, 0, -1, "VOH measurement searching failed", "");
			}

			DIGITAL.SetVoh(allPin, 0.0);
			DIGITAL.SetVol(allPin, 0.0);
			DIGITAL.SetVih(allPin, 0.0);

			VI.Gate(allPin, VI_GATE_OFF_LOZ);

			GX1DcvUtil::setPpmuComp(iPins, false, false);

			// Disconnect all PMU paths
			VI.Disconnect(allPin);

			DIGITAL.SetDriveMode(allPin, DIGITAL_DRV_MODE_OFF);
			DIGITAL.Disconnect(allPin, DIGITAL_DCL_TO_DUT);
		
#			if (DRIVER_VALIDATION_DISABLE)
				UTL_PROPERTY_MANAGER::SetPropertyValidation(true);
#			endif

        	return DCVAPI::DIAGSTATUS_FAIL;
		}
		else
		{
			char message[128];
			sprintf(message, "CMPH adjustment");
			int index = 0;

			FloatM1D	vset(pin_result);
			vset -= 1.4;
			DIGITAL.SetVih(allPin, vset);
			GX1DcvUtil::selectAdcMeasTarget(iPins, PpmuToAdc, DUT_OUTPUT, PpmuToAdc, PMU_DGS);

			wait_status = GX1DcvUtil::checkLevAdcBusy(iPins);
			if (wait_status == false)
			{
				DCV::GenericDlog::DLogFailMessage(TR_NO_INT, TR_NO_INT, test_id,
							"ADC is busy, measurements may not be trustable.", "");
			}
			hwc.usDelay().wait(reg.getTag(500).get());

			FloatS1D	meas(pinCount, 0.0);
			GX1DcvUtil::readADCVoltageMeasure(iPins, SAMPLE_COUNT, meas, 0.0, true);

	    	for (utl_IPinMLIter pinIter(iPins.Begin()); !pinIter.End(); ++pinIter)
			{
				int			slot_id = pinIter->GetBoardSlot();
				int			chan_id = pinIter->GetBoardChannel();
				bool		check;

				cmph_offset[index] = meas[index] - cmph_0x8000[index];
				// cmph_offset[index] = meas[index] - 2.299600; // CWLEE_0428
				check = GenericDlog::DLog(test_id + 4000, slot_id, chan_id, cmph_offset[index],
				 									0.0, -1.0, 1.0,
   				 		 							DCV::DLOG_SCALE_AUTO, DCV::DLOG_UNIT_VOLT, message);

	    		data_hi.pinInfoStatusData1D[index].slot = slot_id;
	    		data_hi.pinInfoStatusData1D[index].chNum = chan_id;
				data_hi.pinInfoStatusData1D[index].isPass &= check;
	    		data_hi.pinInfoStatusData1D[index].expect1D.push_back(cmph_offset[index]);

				index++;
			}
		}
#		endif  // RUN_CMPH_CAL

#			if (DISPLAY_ADC_MEASURE)
			{
				FloatM1D	vset(pin_result);
				vset -= 1.4;
				DIGITAL.SetVih(allPin, vset);
				GX1DcvUtil::selectAdcMeasTarget(iPins, PpmuToAdc, DUT_OUTPUT, PpmuToAdc, PMU_DGS);

				hwc.usDelay().wait(reg.getTag(500).get());

				FloatS1D	meas(pinCount, 0.0);
				GX1DcvUtil::readADCVoltageMeasure(iPins, SAMPLE_COUNT, meas, 0.0, true);
				int index = 0;

		    	for (utl_IPinMLIter pinIter(iPins.Begin()); !pinIter.End(); ++pinIter)
				{
					int			slot_id = pinIter->GetBoardSlot();
					int			chan_id = pinIter->GetBoardChannel();
					bool		check;

					check = GenericDlog::DLog(test_id + 4001, slot_id, chan_id, cmph_0x8000[index],
					 									0.0, -10.0, 10.0,
   					 		 							DCV::DLOG_SCALE_AUTO, DCV::DLOG_UNIT_VOLT, "Center point");
					check = GenericDlog::DLog(test_id + 4002, slot_id, chan_id, meas[index],
					 									pin_result[index] - 1.40, -10.0, 10.0,
   					 		 							DCV::DLOG_SCALE_AUTO, DCV::DLOG_UNIT_VOLT, "CH ADC measurement");
					index++;
				}

				GX1DcvUtil::selectAdcMeasTarget(iPins, PpmuToAdc, FV_DAC, PpmuToAdc, PMU_DGS);
			}
#			endif


		//********************************************************
		// Start comparator low (VOL) search and find its measurement
		//********************************************************
    	status	= true;

		DIGITAL.SetVol(allPin, test_voltage);
		DIGITAL.SetVoh(allPin, 	VOL_VOH_HIGH_LIM);

		search_step.SetCompType(1); // VOL

		wait_status = GX1DcvUtil::checkLevAdcBusy(iPins);
		if (wait_status == false)
		{
				DCV::GenericDlog::DLogFailMessage(TR_NO_INT, TR_NO_INT, test_id,
								"ADC is busy, measurements may not be trustable.", "");
		}

		// GenericDlog::DLog(50000, "Before search", 0, 0, 0, U_INT, "", 0, 0);	// CWLEE Debug statement
		status = DcvSearchFindZoneBoundaries(search_step, search_stop, search_start, 1,
										SEARCH_SAMPLE_COUNT, bottom_result, top_result);

#		if (DISPLAY_HOT_ZONE)
		{
			if (HOT_ZONE_TESTING == 0)
			{
				printf("top=%d bottom=%d diff=%d\n",  top_result[0], bottom_result[0], top_result[0] - bottom_result[0]);
			}
			else
			{
				int index = 0;
				const Core::Resource slotrsrc(iPins.GetFilteredTesterBusResource());
				for (Core::SlotRsrcIter slotItr(slotrsrc); !slotItr.atEnd(); ++slotItr)
				{
					int slot = slotItr.getSlotId();

					printf("slot=%d top=%d bottom=%d diff=%d\n", slot, top_result[index], bottom_result[index], top_result[index] - bottom_result[index]);
					index++;
				}
			}
		}
#		endif  // DISPLAY_HOT_ZONE

#		if (DISPLAY_EXECUTION_TIME)
		Cosmos::CpuTickTime	exec_time;
#		endif
		// printf("CWLEE VOL top=%X bottom=%X\n", top_result[0], bottom_result[0]);
		status = DcvLinearSearch(search_step, bottom_result, top_result, CAL_LINEAR_SEARCH_STEP, SEARCH_SAMPLE_COUNT, pin_result);
#		if (DISPLAY_EXECUTION_TIME)
		double my_time(Cosmos::CpuTickTime().time(exec_time));
		std::cout<<"Linear searching time since exec_time is: "<< Cosmos::SecondsValue(my_time)<<std::endl;
#		endif

		if (status == false)
		{
			const Core::Resource slotrsrc(iPins.GetFilteredTesterBusResource());
			for (Core::SlotRsrcIter slotItr(slotrsrc); !slotItr.atEnd(); ++slotItr)
			{
				int slot = slotItr.getSlotId();
				GenericDlog::DLogFailMessage(slot, 0, -1, "VOL measurement searching failed", "");
			}

			DIGITAL.SetVoh(allPin, 0.0);
			DIGITAL.SetVol(allPin, 0.0);
			DIGITAL.SetVih(allPin, 0.0);

			GX1DcvUtil::setPpmuComp(iPins, false, false);

			VI.Gate(allPin, VI_GATE_OFF_LOZ);

			// Disconnect all PMU paths
			VI.Disconnect(allPin);

			DIGITAL.SetDriveMode(allPin, DIGITAL_DRV_MODE_OFF);
			DIGITAL.Disconnect(allPin, DIGITAL_DCL_TO_DUT);
		
#			if (DRIVER_VALIDATION_DISABLE)
				UTL_PROPERTY_MANAGER::SetPropertyValidation(true);
#			endif

        	return DCVAPI::DIAGSTATUS_FAIL;
		}
		else
		{
			char message[128];
			sprintf(message, "CMPL adjustment");
			int index = 0;

			FloatM1D	vset(pin_result);
			vset -= 1.4;

			DIGITAL.SetVih(allPin, vset);
			GX1DcvUtil::selectAdcMeasTarget(iPins, PpmuToAdc, DUT_OUTPUT, PpmuToAdc, PMU_DGS);

			wait_status = GX1DcvUtil::checkLevAdcBusy(iPins);
			if (wait_status == false)
			{
				DCV::GenericDlog::DLogFailMessage(TR_NO_INT, TR_NO_INT, test_id,
									"ADC is busy, measurements may not be trustable.", "");
			}
			hwc.usDelay().wait(reg.getTag(500).get());

			FloatS1D	meas(pinCount, 0.0);
			GX1DcvUtil::readADCVoltageMeasure(iPins, SAMPLE_COUNT, meas, 0.0, true);

	    	for (utl_IPinMLIter pinIter(iPins.Begin()); !pinIter.End(); ++pinIter)
			{
				int			slot_id = pinIter->GetBoardSlot();
				int			chan_id = pinIter->GetBoardChannel();
				bool		check;

				cmpl_offset[index] = meas[index] - cmpl_0x8000[index];
				// cmpl_offset[index] = meas[index] - 2.299600;	// CWLEE_0428
				check = GenericDlog::DLog(test_id + 5000, slot_id, chan_id, cmpl_offset[index],
				 									0.0, -1.0, 1.0,
   				 		 							DCV::DLOG_SCALE_AUTO, DCV::DLOG_UNIT_VOLT, message);

	    		data_lo.pinInfoStatusData1D[index].slot = slot_id;
	    		data_lo.pinInfoStatusData1D[index].chNum = chan_id;
				data_lo.pinInfoStatusData1D[index].isPass &= check;
	    		data_lo.pinInfoStatusData1D[index].expect1D.push_back(cmpl_offset[index]);

				index++;
			}
#			if (DISPLAY_ADC_MEASURE)
			{
				FloatM1D	vset(pin_result);
				vset -= 1.4;

				DIGITAL.SetVih(allPin, vset);
				GX1DcvUtil::selectAdcMeasTarget(iPins, PpmuToAdc, DUT_OUTPUT, PpmuToAdc, PMU_DGS);

				hwc.usDelay().wait(reg.getTag(500).get());

				FloatS1D	meas(pinCount, 0.0);
				GX1DcvUtil::readADCVoltageMeasure(iPins, SAMPLE_COUNT, meas, 0.0, true);
				int index = 0;

		    	for (utl_IPinMLIter pinIter(iPins.Begin()); !pinIter.End(); ++pinIter)
				{
					int			slot_id = pinIter->GetBoardSlot();
					int			chan_id = pinIter->GetBoardChannel();
					bool		check;

					check = GenericDlog::DLog(test_id + 4001, slot_id, chan_id, cmpl_0x8000[index],
					 									0.0, -10.0, 10.0,
   					 		 							DCV::DLOG_SCALE_AUTO, DCV::DLOG_UNIT_VOLT, "Center point");
					check = GenericDlog::DLog(test_id + 4002, slot_id, chan_id, meas[index],
					 									pin_result[index] - 1.4, -10.0, 10.0,
   					 		 							DCV::DLOG_SCALE_AUTO, DCV::DLOG_UNIT_VOLT, "CL ADC measurement");
					index++;
				}
				GX1DcvUtil::selectAdcMeasTarget(iPins, PpmuToAdc, FV_DAC, PpmuToAdc, PMU_DGS);
			}
#			endif

		}

		//*******************************************************************************
		// Convert cal factors to unsigned int format for HW and cal file
		//*******************************************************************************
		DIGITAL.SetVoh(allPin, 0.0);
		DIGITAL.SetVol(allPin, 0.0);
		DIGITAL.SetVih(allPin, 0.0);

		VI.Gate(allPin, VI_GATE_OFF_LOZ);

		GX1DcvUtil::setPpmuComp(iPins, false, false);

		// Disconnect all PMU paths
		VI.Disconnect(allPin);

		// Turn off ppmu
		GX1DcvUtil::powerOnPmu(iPins, false);

		DcvUtils::RegWrite(iPins, LTXC::PHX_GX1::SEG1::STG::CMPH_TH_REF,	0x8000,	verbose, 500);
		DcvUtils::RegWrite(iPins, LTXC::PHX_GX1::SEG1::STG::CMPL_TH_REF,	0x8000,	verbose, 500);
		DcvUtils::RegWrite(iPins, LTXC::PHX_GX1::SEG1::STG::PMU_FV_REF,		0x8000,	verbose, 500);
		DcvUtils::RegWrite(iPins, LTXC::PHX_GX1::SEG1::STG::PMU_FI_REF,		0x0000,	verbose, 500);

		DcvUtils::RegWrite(iPins, PMU_FV_ICLMP, PMU_FV_ICLMP_PMU_TESTMODE_WE, verbose, 100);

		// GX1DcvUtil::connectDriverToDut(iPins, 9);  // Disconnect driver
		DIGITAL.SetDriveMode(allPin, DIGITAL_DRV_MODE_OFF);
		DIGITAL.Disconnect(allPin, DIGITAL_DCL_TO_DUT);

		GX1DcvUtil::selectAdcMeasTarget(iPins, PpmuToAdc, NO_CONNECTION, PpmuToAdc, NO_CONNECTION);

		if (!is_sim)
		{
#			if (RUN_CMPH_CAL)
			data_hi.GX1CalcAndStoreCal(0, 1);
#			endif			
			data_lo.GX1CalcAndStoreCal(0, 1);

			for (int n = 0; n < iPins.GetNumPins(); n++)
			{
		   	 	data_hi.pinInfoStatusData1D[n].expect1D.clear();
				data_hi.pinInfoStatusData1D[n].meas1D.clear();
		   	 	data_lo.pinInfoStatusData1D[n].expect1D.clear();
				data_lo.pinInfoStatusData1D[n].meas1D.clear();
			}
			data_hi.pinInfoStatusData1D.clear();
			data_lo.pinInfoStatusData1D.clear();
		}

#		if (DRIVER_VALIDATION_DISABLE)
		UTL_PROPERTY_MANAGER::SetPropertyValidation(true);
#		endif

       	return DCVAPI::DIAGSTATUS_PASS;

	}	// end of is_cal
	else if (is_vrf)
	{
		char			err_message[128];
		unsigned int	pinCount = iPins.GetNumSRecs();

		// CWLEE Development
		GX1DcvUtil::selectAdcMeasTarget(iPins, PpmuToAdc, DUT_OUTPUT, PpmuToAdc, PMU_DGS);

		GX1DcvUtil::setMvMi(iPins, 0);		// MV

		// Disconnect from cal bus
		GX1DcvUtil::connectPeCalBusSenseToAdc(iPins, false);

		// Turn on PMU power
		GX1DcvUtil::powerOnPmu(iPins, true);

		DIGITAL.SetInstrumentMode(allPin, "GX1:PWRMODE:HIVOLTAGE");

		// Use VIH as the drive source
		DIGITAL.SetDriveMode(allPin, DIGITAL_DRV_MODE_HIGH);
		DIGITAL.Connect(allPin, DIGITAL_DCL_TO_DUT);

		VI.ForceV(allPin, 0);
		VI.Gate(allPin, VI_GATE_ON);

		GX1DcvUtil::setPpmuComp(iPins, true, false);
		VI.SetBandwidthV(allPin, VI_COMP_MIN_OVERSHOOT, 100.0e-12);
		VI.SetMeasureIRange(allPin, 2.0e-3);

		// Connect all PMU paths
		VI.ConnectDZ(allPin, VI_MODE_LOCAL);
		// GX1DcvUtil::powerOnDriver(iPins, true, 0);

		ComparatorStep	search_step(iPins, HOT_ZONE_TESTING, SEARCH_SAMPLE_COUNT, STG::CMPL_TH_REF_VAL_LSB);

		for (int point = 0; point < end_point; point++)
		{
			UTL::IntS1D		bottom_result;
			UTL::IntS1D		top_result;
			UTL::FloatS1D	pin_result;
			double			test_voltage;
			unsigned int	cmp_data;

			test_voltage = start_point + delta_point * point;

			//********************************************************
			// Start comparator high (VOH) verify
			//********************************************************
			DIGITAL.SetVoh(allPin, test_voltage);
			DIGITAL.SetVol(allPin, 	VOL_VOH_LOW_LIM);

			search_step.SetCompType(0); // VOH

			status = DcvSearchFindZoneBoundaries(search_step, search_start, search_stop, 1,
										SEARCH_SAMPLE_COUNT, bottom_result, top_result);

#			if (DISPLAY_HOT_ZONE)
			{
				if (HOT_ZONE_TESTING == 0)
				{
					printf("top=%d bottom=%d diff=%d\n",  top_result[0], bottom_result[0], top_result[0] - bottom_result[0]);
				}
				else
				{
					int index = 0;
					const Core::Resource slotrsrc(iPins.GetFilteredTesterBusResource());
					for (Core::SlotRsrcIter slotItr(slotrsrc); !slotItr.atEnd(); ++slotItr)
					{
						int slot = slotItr.getSlotId();

						printf("slot=%d top=%d bottom=%d diff=%d\n", slot, top_result[index], bottom_result[index], top_result[index] - bottom_result[index]);
						index++;
					}
				}
			}
#			endif  // DISPLAY_HOT_ZONE

			status = DcvLinearSearch(search_step, bottom_result, top_result, VRF_LINEAR_SEARCH_STEP, SEARCH_SAMPLE_COUNT, pin_result);

			if (status == false)
			{
				const Core::Resource slotrsrc(iPins.GetFilteredTesterBusResource());
				for (Core::SlotRsrcIter slotItr(slotrsrc); !slotItr.atEnd(); ++slotItr)
				{
					int slot = slotItr.getSlotId();
					sprintf(err_message, "VOH measurement searching failed on %f V", test_voltage);
					GenericDlog::DLogFailMessage(slot, 0, -1, err_message, "");
				}
			}
			else
			{
				char message[128];
				sprintf(message, "CMPH Verify");

				FloatM1D	vset(pin_result);
				vset -= 1.4;

				DIGITAL.SetVih(allPin, vset);
				GX1DcvUtil::selectAdcMeasTarget(iPins, PpmuToAdc, DUT_OUTPUT, PpmuToAdc, PMU_DGS);

				wait_status = GX1DcvUtil::checkLevAdcBusy(iPins);
				if (wait_status == false)
				{
					DCV::GenericDlog::DLogFailMessage(TR_NO_INT, TR_NO_INT, test_id,
									"ADC is busy, measurements may not be trustable.", "");
				}
				hwc.usDelay().wait(reg.getTag(500).get());


				FloatS1D	meas(pinCount, 0.0);
				GX1DcvUtil::readADCVoltageMeasure(iPins, SAMPLE_COUNT, meas, 0.0, true);

				int index = 0;
		    	for (utl_IPinMLIter pinIter(iPins.Begin()); !pinIter.End(); ++pinIter)
				{
					double		offset;
					int			slot_id = pinIter->GetBoardSlot();
					int			chan_id = pinIter->GetBoardChannel();
					//bool		check;

					if (test_voltage < -0.25)
					{
            if (gx1SuppRef.isLessThanRevD(iPins))
              offset = vrf_offset + 0.01;
					else
              offset = 0.025;
					}
					else
					{
            offset = vrf_offset + (fabs(test_voltage)*vrf_percent);
              
					}
					/*check =*/ GenericDlog::DLog(test_id + 1000 + point * 5, slot_id, chan_id, meas[index],
				 									test_voltage, test_voltage - offset, test_voltage + offset,
   				 		 							DCV::DLOG_SCALE_AUTO, DCV::DLOG_UNIT_VOLT, message);

					index++;
				}
			}

			//********************************************************
			// Start comparator low (VOL) verify
			//********************************************************
			DIGITAL.SetVol(allPin, test_voltage);
			DIGITAL.SetVoh(allPin, 	VOL_VOH_HIGH_LIM);

			search_step.SetCompType(1); // VOL

		    status = DcvSearchFindZoneBoundaries(search_step, search_stop, search_start, 1,
										SEARCH_SAMPLE_COUNT, bottom_result, top_result);

#			if (DISPLAY_HOT_ZONE)
			{
				if (HOT_ZONE_TESTING == 0)
				{
					printf("top=%d bottom=%d diff=%d\n",  top_result[0], bottom_result[0], top_result[0] - bottom_result[0]);
				}
				else
				{
					int index = 0;
					const Core::Resource slotrsrc(iPins.GetFilteredTesterBusResource());
					for (Core::SlotRsrcIter slotItr(slotrsrc); !slotItr.atEnd(); ++slotItr)
					{
						int slot = slotItr.getSlotId();

						printf("slot=%d top=%d bottom=%d diff=%d\n", slot, top_result[index], bottom_result[index], top_result[index] - bottom_result[index]);
						index++;
					}
				}
			}
#			endif  // DISPLAY_HOT_ZONE

			status = DcvLinearSearch(search_step, bottom_result, top_result, VRF_LINEAR_SEARCH_STEP, SEARCH_SAMPLE_COUNT, pin_result);

			if (status == false)
			{
				const Core::Resource slotrsrc(iPins.GetFilteredTesterBusResource());
				for (Core::SlotRsrcIter slotItr(slotrsrc); !slotItr.atEnd(); ++slotItr)
				{
					int slot = slotItr.getSlotId();
					sprintf(err_message, "VOL measurement searching failed on %f V", test_voltage);
					GenericDlog::DLogFailMessage(slot, 0, -1, err_message, "");
				}

			}
			else
			{
				char message[128];
				sprintf(message, "CMPL Verify");

				FloatM1D	vset(pin_result);
				vset -= 1.4;

				DIGITAL.SetVih(allPin, vset);
				GX1DcvUtil::selectAdcMeasTarget(iPins, PpmuToAdc, DUT_OUTPUT, PpmuToAdc, PMU_DGS);

				wait_status = GX1DcvUtil::checkLevAdcBusy(iPins);
				if (wait_status == false)
				{
					DCV::GenericDlog::DLogFailMessage(TR_NO_INT, TR_NO_INT, test_id,
									"ADC is busy, measurements may not be trustable.", "");
				}
				hwc.usDelay().wait(reg.getTag(500).get());


				FloatS1D	meas(pinCount, 0.0);
				GX1DcvUtil::readADCVoltageMeasure(iPins, SAMPLE_COUNT, meas, 0.0, true);

				int index = 0;
		   	 	for (utl_IPinMLIter pinIter(iPins.Begin()); !pinIter.End(); ++pinIter)
				{
					double		offset;
					int			slot_id = pinIter->GetBoardSlot();
					int			chan_id = pinIter->GetBoardChannel();
					//bool		check;

					if (test_voltage < -0.25)
					{
            			if (gx1SuppRef.isLessThanRevD(iPins))
              				offset = vrf_offset + 0.01;
						else
              				offset = 0.015;
					}
					else
					{
						offset = vrf_offset + (fabs(test_voltage)*vrf_percent);
					}

					/*check =*/ GenericDlog::DLog(test_id + 2000 + point * 5, slot_id, chan_id, meas[index],
				 									test_voltage, test_voltage - offset, test_voltage + offset,
   				 		 							DCV::DLOG_SCALE_AUTO, DCV::DLOG_UNIT_VOLT, message);

					index++;
				}
			}
		}

		DIGITAL.SetVoh(allPin, 0.0);
		DIGITAL.SetVol(allPin, 0.0);
		DIGITAL.SetVih(allPin, 0.0);

		GX1DcvUtil::setPpmuComp(iPins, false, false);
		// Disconnect all PMU paths
		VI.Gate(allPin, VI_GATE_OFF_LOZ);
		VI.Disconnect(allPin);

		DIGITAL.SetDriveMode(allPin, DIGITAL_DRV_MODE_OFF);
		DIGITAL.Disconnect(allPin, DIGITAL_DCL_TO_DUT);

		GX1DcvUtil::selectAdcMeasTarget(iPins, PpmuToAdc, NO_CONNECTION, PpmuToAdc, NO_CONNECTION);
		
#		if (DRIVER_VALIDATION_DISABLE)
			UTL_PROPERTY_MANAGER::SetPropertyValidation(true);
#		endif

       	return DCVAPI::DIAGSTATUS_PASS;
	}

	//*********************************************
	// Checker start from here
	//*********************************************

	// Force 0 volts before connecting the PPMU
	VI.ForceV(allPin, 0);
	VI.Gate(allPin, VI_GATE_ON);

	GX1DcvUtil::setPpmuComp(iPins, true, false);
	VI.SetBandwidthV(allPin, VI_COMP_MIN_OVERSHOOT, 100.0e-12);
	VI.SetMeasureIRange(allPin, 2.0e-3);

	// Connect all PMU paths
	VI.ConnectDZ(allPin, VI_MODE_LOCAL);

	// GX1DcvUtil::connectDriverToDut(iPins, 0);	// Connect DRVH to DUT

	DIGITAL.SetInstrumentMode(allPin, "GX1:PWRMODE:HIVOLTAGE");
	GX1DcvUtil::powerOnDriver(iPins, true, 0);

	DIGITAL.SetDriveMode(allPin, DIGITAL_DRV_MODE_HIGH);
	DIGITAL.Connect(allPin, DIGITAL_DCL_TO_DUT);
	// GX1DcvUtil::powerOnDriver(iPins, true, 0);

	for (int point = 0; point < end_point; point++)
	{
		double			test_voltage;
		unsigned int	cmp_data;

		if (is_vrf)
		{
			test_voltage = start_point + delta_point * point;
		}
		else
		{
			test_voltage = *(test_points + point);
		}

		if (verbose)
		{
			printf("test point=%f\n", test_voltage);
		}

		if (!is_cal)
		{
			double	check_val;
			double	delta		= 0.5;

			char	message1[132];
			char	message2[132];
			char	message3[132];
			char	message4[132];

			RdDataMap rdDatah;
			RdDataMap rdDatal;

			if (is_vrf)
			{
				delta = 0.005;
			}


			DIGITAL.SetVoh(allPin, test_voltage);
			DIGITAL.SetVol(allPin, test_voltage);

			hwc.usDelay().wait(reg.getTag(500).get());


			check_val = test_voltage + delta;
			if (check_val > 5.7) check_val = 5.7;

			sprintf(message1, "VOH=%f VIH=%f", test_voltage, check_val);
			sprintf(message2, "VOL=%f VIH=%f", test_voltage, check_val);

			DIGITAL.SetVih(allPin, check_val);
			hwc.usDelay().wait(reg.getTag(1000).get());

#			ifdef USE_REG_READ
			DcvUtils::RegRead(iPins, TGFMT, rdDatah, verbose);
#			else
			DcvUtils::DmaRead(iPins, TGFMT, rdDatah, verbose);
#			endif

			for (utl_IPinMLIter pIter=iPins.Begin(); !pIter.End(); ++pIter)
			{
				bool	check;
				int		statusH;
				int		statusL;
				int		slot_id = pIter->GetBoardSlot();
				int		chan_id = pIter->GetBoardChannel();
				int		pinNum  = pIter->GetTesterBusResourceItem().getRsrcNum();

				if (rdDatah[pinNum] & TGFMT_CH)
				{
					statusH = 1;
				}
				else
				{
					statusH = 0;
				}
				if (rdDatah[pinNum] & TGFMT_CL)
				{
					statusL = 1;
				}
				else
				{
					statusL = 0;
				}

				check = GenericDlog::DLog(test_id + point * 8, message1,
										statusH, 1, 1,  U_INT, "", slot_id, chan_id);
				status &= check;

				check = GenericDlog::DLog(test_id + point * 8 + 2, message2,
										statusL, 0, 0,  U_INT, "", slot_id, chan_id);
				status &= check;
			}

			check_val = test_voltage - delta;
			if (check_val < -1.0) check_val = -1.0;

			sprintf(message3, "VOH=%f VIH=%f", test_voltage, check_val);
			sprintf(message4, "VOL=%f VIH=%f", test_voltage, check_val);

			DIGITAL.SetVih(allPin, check_val);
			hwc.usDelay().wait(reg.getTag(1000).get());


#			ifdef USE_REG_READ
			DcvUtils::RegRead(iPins, TGFMT, rdDatal, verbose);
#			else
			DcvUtils::DmaRead(iPins, TGFMT, rdDatal, verbose);
#			endif

			for (utl_IPinMLIter pIter=iPins.Begin(); !pIter.End(); ++pIter)
			{
				bool	check;
				int		statusH;
				int		statusL;
				int		slot_id = pIter->GetBoardSlot();
				int		chan_id = pIter->GetBoardChannel();
				int		pinNum  = pIter->GetTesterBusResourceItem().getRsrcNum();

				if (rdDatal[pinNum] & TGFMT_CH)
				{
					statusH = 1;
				}
				else
				{
					statusH = 0;
				}
				if (rdDatal[pinNum] & TGFMT_CL)
				{
					statusL = 1;
				}
				else
				{
					statusL = 0;
				}

				check = GenericDlog::DLog(test_id + point * 8 + 4, message3,
										statusH, 0, 0,  U_INT, "", slot_id, chan_id);
				status &= check;

				check = GenericDlog::DLog(test_id + point * 8 + 6, message4,
										statusL, 1, 1,  U_INT, "", slot_id, chan_id);
				status &= check;
			}
		}
	}

	DIGITAL.SetVoh(allPin, 0.0);
	DIGITAL.SetVol(allPin, 0.0);
	DIGITAL.SetVih(allPin, 0.0);

	DIGITAL.SetDriveMode(allPin, DIGITAL_DRV_MODE_OFF);
	DIGITAL.Disconnect(allPin, DIGITAL_DCL_TO_DUT);

	GX1DcvUtil::setPpmuComp(iPins, false, false);

	// Disconnect all PMU paths
	VI.Disconnect(allPin);
	VI.Gate(allPin, VI_GATE_OFF_LOZ);

#	if (DRIVER_VALIDATION_DISABLE)
	UTL_PROPERTY_MANAGER::SetPropertyValidation(true);
#	endif

    if (status == true)
	{
        return DCVAPI::DIAGSTATUS_PASS;
    } else {
        return DCVAPI::DIAGSTATUS_FAIL;
    }
}

void GX1_ComparatorLevelCal::TaskCleanup(const utl_IPinML& Pins){
#	if (DRIVER_VALIDATION_DISABLE)
		UTL_PROPERTY_MANAGER::SetPropertyValidation(true);
#	endif
}
