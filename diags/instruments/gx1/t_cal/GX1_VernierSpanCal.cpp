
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
// Module: GX1_VernierSpanCal.cpp
//
// Purpose: Vernier span adjustment
//
// History:
//          02/27/2014   Rev. 1.0  Create
//
//////////////////////////////////////////////////////////////////////////

#include "../common/GX1_CalSupport.h"
#include "../common/GX1PpmuTestSupport.h"
#include "vector"
#include "string"
#include "DcvApiDiagSupport.h"
#include "core/testerbus/manager/TesterBusIf.h"                 // TesterBusIf
#include "core/testerbus/manager/ThreadInfo.h"
#include "core/testerbus/resource/SegmentRsrcIter.h"
#include "core/testerbus/resource/RsrcItemIter.h"
#include "genericDlog.h"                                        // for GenericDlog::
#include "GX1_TCal_TestID_Registry.h"
#include "libdiags/DcvUtils/DcvUtils.h"
#include "../common/GX1_DiagUtil.h"                             // for GX1DcvUtil
#include "GX1_TCal_Support.h"                             		// for GX1DcvUtil
#include "support_lib/gx_digital/diag/pattern_loader/GX1DiagPatternLoader.h"
#include "GX1_VernierSpanCal.h"
#include "digital/diag/DIGITAL.h"  // for  UTL_DIGITALDIAG::instance()->SetMoonPeriod
#include "dcvFindLib.h"

#define	ENABLE_HISTORY_RAM		0
#define	PATTERN_LOOPING_ENABLE	0
#define	DISPLAY_ALL_MEASURES	0
#define	ALPHA_DEVICE_ENABLE		0

using namespace LTXC;
using namespace DCV;
using namespace DCV::GX1;
using namespace LTXC::Core;
using namespace LTXC::DCVAPI;
using namespace UTL;
using namespace LTXC::PHX_GX1;
using namespace LTXC::PHX_GX1::SEG1::STG;
using namespace LTXC::PHX_GX1::SEG1::PE;

//------------------------------------------------------------------------
// Support functions/variables
//------------------------------------------------------------------------
namespace{

static const int	SAMPLE_COUNT	= 32;
#if (ALPHA_DEVICE_ENABLE)
static const double	ADC_PER_PS		= 1.31;
#else
static const double	ADC_PER_PS		= 0.786;
#endif
static const double	ADC_V_LSB		= 76.2939e-6;
static const double VERNIER_LSB		= 2.5e-9 / 256;

// Map to covert testing order to register depth
static const int	type_map[8]		= {0, 1, 2, 3, 4, 6, 5, 7};

// return false on Burst error
bool checkForBurstErr(const utl_IPinML &iPins)
{
  bool status(true);

  // Get resources - This local hwc is slot-oriented, specific to FBs
  Core::HWContext &	hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
  const Core::Resource rsrc(iPins.GetFilteredTesterBusResource());
  Core::Register &reg(hwc.getRegister());
  
  for (Core::SegmentRsrcIter sItr(rsrc); !sItr.atEnd(); ++sItr) {
    reg.setResource(sItr.getFirstResourceItem());
    Core::HwStatus::ItemPtr burstErr(reg.getStatusItem("BURST_ERR"));
    if (burstErr->isSet()) {
      int stat = reg.read(SEG1::STG::STATUS);
      int statVgen = reg.read(SEG1::STG::VGEN_CSR);
      std::cout << " BURST_ERR Status Poller is not clear STATUS= 0x"<<std::hex<<stat<<" vgen_csr = 0x" << statVgen<<std::dec<<std::endl;
      status = false;
    }
    if (status == false)
      GenericDlog::DLogFailMessage(sItr.getFirstResourceItem().getSlotId(), sItr.getFirstResourceItem().getInstrRelativeId(), 50, "Failed BURST_ERR.  ", " ");

  }

  return status;

}   


//********************************************************************************
// msb  : true		==> set VERN_FIX_SPAN
//        false		==> set VERN_SPAN
// type : 0			==> DRVH
//        1			==> DRVL
//        2			==> IOEH
//        3			==> IOEL 
//        4			==> STB1A
//        5			==> STB1B
//        6			==> STB0A
//        7			==> STB0B
//********************************************************************************
static void AssignSpanValAll(const utl_IPinML &pins, bool msb_reg, unsigned type, unsigned int value)
{

	int	index = type_map[type];

	const Resource rsrc(pins.GetFilteredTesterBusResource());

	// Define HWContext and register once, before writing to registers.
	Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
	Core::Register &reg(hwc.getRegister());

	for (Core::RsrcItemIter rItr(rsrc); !rItr.atEnd(); ++rItr)
	{
		// Push resource into the hardware context for access.
		Core::HWContext::ResourcePusher pushit(hwc, *rItr);
		reg.setResource(hwc.getResource());

		if (!msb_reg)
		{
			reg.write(VERN_SPAN_P,     index   );
			reg.write(VERN_SPAN,       VERN_SPAN_BYP_WE | VERN_SPAN_VAL_WE | value);
		}
		else
		{
			reg.write(VERN_FIX_SPAN_P, index   );
			reg.write(VERN_FIX_SPAN,   (~value & 0x3FF));
		}
	}

	return;

} 	// end of AssignSpanValAll

//*******************************************************************************
//*
//********************************************************************************
static void AssignSpanValArray(const utl_IPinML &pins, bool msb_reg
, unsigned type, UnsignedS1D &data)
{
	int	index = type_map[type];
	const Resource Rsrc(pins.GetFilteredTesterBusResource());

	HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
	Core::HWContext::ResourcePusher myPush(hwc, Rsrc);
	Register &reg(hwc.getRegister());

	// For each channel
	int n = 0;

    for (utl_IPinMLIter pinItr= pins.Begin(); !pinItr.End(); ++pinItr)
    {
        utl_PinSRec const & pinRec(*pinItr);
        Core::Resource rsrc(pinRec.GetTesterBusResourceItem());
        Core::HWContext::ResourcePusher pushit(hwc, rsrc);
        Core::Register &reg(hwc.getRegister());
        reg.setResource(hwc.getResource()); 

		if (msb_reg)
		{
			reg.write(VERN_FIX_SPAN_P, index);
			reg.write(VERN_FIX_SPAN, (~data[n] & 0x3FF));
		}
		else
		{
			reg.write(VERN_SPAN_P, index);
			reg.write(VERN_SPAN,       VERN_SPAN_BYP_WE | VERN_SPAN_VAL_WE | data[n]);
		}
		n++;
	}
	return;
} 	// end of AssignSpanValArray


//********************************************************************************
//*
//********************************************************************************
static void SetTgmodeForSpan(const utl_IPinML &pins, unsigned int driver_mode, unsigned frcptr)
{
	const Resource rsrc(pins.GetFilteredTesterBusResource());

	// Define HWContext and register once, before writing to registers.
	Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
	Core::Register &reg(hwc.getRegister());

	for (Core::RsrcItemIter rItr(rsrc); !rItr.atEnd(); ++rItr)
	{
		// Push resource into the hardware context for access.
		Core::HWContext::ResourcePusher pushit(hwc, *rItr);
		reg.setResource(hwc.getResource());

		reg.write(TGMODE_DRV, TGMODE_DRV_DRIVER_MODE_WE | (driver_mode << TGMODE_DRV_DRIVER_MODE_OFFSET));
		reg.write(TGMODE_STB, TGMODE_STB_FRCPTR_WE      | (frcptr      << TGMODE_STB_FRCPTR_OFFSET)     );
	}

}	// end of SetTgmodeForSpan

//***************************************************************************************
// 
//***************************************************************************************
static void GenSpanValue(	const utl_IPinML 	&iPins,
							bool				MSB,
							unsigned			type,
							UnsignedS1D 		&meas,
							bool 				debug_search,
							Core::HWContext 	& hwc)
{
	char		name_string[256];

	int			totalPins		= iPins.GetNumPins();
	Core::Register &reg(hwc.getRegister());

	const Resource gRsrc(iPins.GetFilteredTesterBusResource());

	IntS1D		ref_base(totalPins);
	IntS1D		ref_base2p5(totalPins);
	IntS1D		ref_fs(totalPins);

	UnsignedS1D	temp_data(totalPins);
	double		WAIT_FOR_BURST_TO_START(0.0);

	//******************************************************************************
	// Using binary search to find the best 7MSB combinations of lsb_delay_setting
	//******************************************************************************
	//***********************************************************************
	// Start to collect data of 5 nS pattern as a ref_base
	//***********************************************************************
	if (type % 2 == 0)
	{
		sprintf(name_string, "VernierSpanCal_A5p0");	// 5.0 nS
	}
	else
	{
		sprintf(name_string, "VernierSpanCal_B5p0");	// 5.0 nS
	}
#	if (PATTERN_LOOPING_ENABLE)
	GenericDlog::DLogPassMessage(TR_NO_INT, TR_NO_INT, 0, "5p0 pattern is going to be run", "");
#	endif
    // std::cout << "Resource: " << hwc.getResource() << std::endl;
	GX1DiagPatternLoader::instance()->start(name_string, hwc, WAIT_FOR_BURST_TO_START);

	hwc.usDelay().wait(reg.getTag(100).get());
    checkForBurstErr(iPins); // check for any burst errors
	GX1DcvUtil::readADCMeasure(iPins, SAMPLE_COUNT, temp_data, 0);
	ref_base = temp_data;							// Convert to signed data

#	if (PATTERN_LOOPING_ENABLE)
	GenericDlog::DLogPassMessage(TR_NO_INT, TR_NO_INT, 0, "5p0 pattern looping", "");
	GX1DiagPatternLoader::instance()->stop(hwc);
	GenericDlog::DLogPassMessage(TR_NO_INT, TR_NO_INT, 0, "5p0 pattern stop", "");
#	else
	GX1DiagPatternLoader::instance()->stop(hwc);
#	endif

	if (debug_search)
	{
		char	message[132];
		sprintf(message, "5.0 nS reference point, type=%d", type);
		int n = 0;

        for (utl_IPinMLIter pinItr= iPins.Begin(); !pinItr.End(); ++pinItr)
		{
		    int slot    = (*pinItr).GetBoardSlot();
		    int chan    = (*pinItr).GetBoardChannel();
			//bool	data_check;
		
			/*data_check =*/ GenericDlog::DLog(type * 20 + 1, message,
												ref_base[n] * ADC_V_LSB, 0, 1.6,
												U_V, "", slot, chan);

			/*data_check =*/ GenericDlog::DLog(type * 20 + 4, message,
												ref_base[n], 0, 15000,
												U_NULL, "ref_base", slot, chan);
			n++;
		}	// rItr
	}

	//***********************************************************************
	// Start to collect data of 7.5 nS pattern as a ref_base2p5
	//***********************************************************************
#	if (PATTERN_LOOPING_ENABLE)
	GenericDlog::DLogPassMessage(TR_NO_INT, TR_NO_INT, 0, "7p5 pattern is going to be run", "");
#	endif

	sprintf(name_string, "VernierSpanCal_7p5");	// 7.5 nS
	GX1DiagPatternLoader::instance()->start(name_string, hwc, WAIT_FOR_BURST_TO_START);

	hwc.usDelay().wait(reg.getTag(100).get());
  checkForBurstErr(iPins); // check for any burst errors

	GX1DcvUtil::readADCMeasure(iPins, SAMPLE_COUNT, temp_data, 0);
	ref_base2p5 = temp_data;							// Convert to signed data
#	if (PATTERN_LOOPING_ENABLE)
	GenericDlog::DLogPassMessage(TR_NO_INT, TR_NO_INT, 0, "7p5 pattern looping", "");
	GX1DiagPatternLoader::instance()->stop(hwc);
	GenericDlog::DLogPassMessage(TR_NO_INT, TR_NO_INT, 0, "7p5 pattern stop", "");
#	else
	GX1DiagPatternLoader::instance()->stop(hwc);
#	endif

 	if (debug_search)
	{
		char message[132];
		int n = 0;

		sprintf(message, "7.5 nS reference point, type=%d", type);

        for (utl_IPinMLIter pinItr= iPins.Begin(); !pinItr.End(); ++pinItr)
		{
		    int slot    = (*pinItr).GetBoardSlot();
		    int chan    = (*pinItr).GetBoardChannel();
			//bool	data_check;
			
			/*data_check =*/ GenericDlog::DLog(type * 20 + 2, message,
											ref_base2p5[n] * ADC_V_LSB, 0, 1.6,
											U_V, "", slot, chan);
			/*data_check =*/ GenericDlog::DLog(type * 20 + 5, message,
												ref_base2p5[n], 0, 15000,
												U_NULL, "ref_base2p5", slot, chan);

			n++;
		}	// rItr
	}

	//***********************************************************************
	// Start to collect data of base + 127 / 256 * 2.5 nS pattern as a ref_fs
	//***********************************************************************
	if (type % 2 == 0)
	{
		if (MSB)
		{
			sprintf(name_string, "VernierSpanCal_A2p5_MSB");
		}
		else
		{
			sprintf(name_string, "VernierSpanCal_A2p5_LSB");
		}
	}
	else
	{
		if (MSB)
		{
			sprintf(name_string, "VernierSpanCal_B2p5_MSB");
		}
		else
		{
			sprintf(name_string, "VernierSpanCal_B2p5_LSB");
		}
	}
	GX1DiagPatternLoader::instance()->start(name_string, hwc, WAIT_FOR_BURST_TO_START);

	hwc.usDelay().wait(reg.getTag(100).get());
  checkForBurstErr(iPins); // check for any burst errors

	GX1DcvUtil::readADCMeasure(iPins, SAMPLE_COUNT, temp_data, 0);
	ref_fs = temp_data;							// Convert to signed data
#	if (PATTERN_LOOPING_ENABLE)
	GenericDlog::DLogPassMessage(TR_NO_INT, TR_NO_INT, 0, "a2p5_lsb/msb pattern looping", "");
	GX1DiagPatternLoader::instance()->stop(hwc);
	GenericDlog::DLogPassMessage(TR_NO_INT, TR_NO_INT, 0, "a2p5_lsb/msb pattern stop", "");
#	else
	GX1DiagPatternLoader::instance()->stop(hwc);
#	endif

 	if (debug_search)
	{
		char message[132];
		int n = 0;

		sprintf(message, "2.5 nS reference point, type=%d", type);
        for (utl_IPinMLIter pinItr= iPins.Begin(); !pinItr.End(); ++pinItr)
		{
		    int slot    = (*pinItr).GetBoardSlot();
		    int chan    = (*pinItr).GetBoardChannel();
			//bool	data_check;
			
			/*data_check =*/ GenericDlog::DLog(type * 20 + 3, message,
											ref_fs[n] * ADC_V_LSB, 0, 1.6,
											U_V, "", slot, chan);
			/*data_check =*/ GenericDlog::DLog(type * 20 + 6, message,
												ref_fs[n], 0, 15000,
												U_NULL, "ref_fs", slot, chan);

			n++;
		}	// rItr
	}

	int n = 0;
    for (utl_IPinMLIter pinItr= iPins.Begin(); !pinItr.End(); ++pinItr)
	{

		if (ref_base2p5[n] == ref_base[n])
		{
			meas[n] = 100000;
		}
		else
		{
			meas[n] = 2500 * (ref_fs[n] - ref_base[n]) / (ref_base2p5[n] - ref_base[n]);
		}

		if (debug_search)
		{
	        int slot    = (*pinItr).GetBoardSlot();
	        int chan    = (*pinItr).GetBoardChannel();

			printf("s%dc%d = ref_fs[%d] - ref_base[%d] = %d (ref_fs=%d ref_base=%d)\n", slot, chan, n, n, ref_fs[n] - ref_base[n], ref_fs[n], ref_base[n]);
			printf("b = ref_base2p5[%d] - ref_base[%d] = %d (ref_base2p5=%d ref_base=%d)\n", n, n, ref_base2p5[n] - ref_base[n],
                        ref_base2p5[n], ref_base[n]);
			printf("c = 2500 * a / b =%d\n", meas[n]);
			printf("meas[%d]=%d\n", n, meas[n]);
		}
		n++;
	}
	return;
}

// For debug usage
static void my_printPins( const utl_IPinML& iPins, std::string label)
{
	utl_IPinMLIter pinItr= iPins.Begin();
	int channel, slot(-1), prevSlot(0);
	for ( ; !pinItr.End(); ++pinItr) {
		slot = (*pinItr).GetBoardSlot();
		if (slot!=prevSlot){
			std::cout << label << " Slot =" << slot << " chan = ";
			prevSlot = slot;
		}
		channel = (*pinItr).GetBoardChannel();
		std::cout << channel << ", ";
		prevSlot=slot;
	}
	std::cout<<std::endl;
}
 
}//end of namespace

//------------------------------------------------------------------------
// Body of the test
//------------------------------------------------------------------------
void
GX1_VernierSpanCal::InitParams(const utl_IPinML& /*iPins*/)
{
   DCVAPI::DiagSupportAPI::GetCharParameter("Debug_Datalog",   debug_datalog);
   DCVAPI::DiagSupportAPI::GetCharParameter("Debug_Search",    debug_search);
   DCVAPI::DiagSupportAPI::GetCharParameter("Verbose",         verbose);
   DCVAPI::DiagSupportAPI::GetCharParameter("Vrf_Max_Point",   vrf_max_point);
   DCVAPI::DiagSupportAPI::GetCharParameter("Vrf_Min_Point",   vrf_min_point);
   DCVAPI::DiagSupportAPI::GetCharParameter("Vrf_Point_Count",  vrf_point_count);
}

void
GX1_VernierSpanCal::GetParams()
{
   DCVAPI::DiagSupportAPI::GetCharParameter("Debug_Datalog",   debug_datalog);
   DCVAPI::DiagSupportAPI::GetCharParameter("Debug_Search",    debug_search);
   DCVAPI::DiagSupportAPI::GetCharParameter("Verbose",         verbose);
   DCVAPI::DiagSupportAPI::GetCharParameter("Vrf_Max_Point",   vrf_max_point);
   DCVAPI::DiagSupportAPI::GetCharParameter("Vrf_Min_Point",   vrf_min_point);
   DCVAPI::DiagSupportAPI::GetCharParameter("Vrf_Point_Count",  vrf_point_count);
}

//********************************************************************************************************
//*
//********************************************************************************************************
LTXC::DCVAPI::DiagStatus GX1_VernierSpanCal::Execute(const utl_IPinML& iPins)
{
	bool		status			= true;
	bool		is_cal			= false;
	bool		is_vrf			= false;
	bool		is_linear 		= false;
   	PinML		pinlist			= UTL_GetPinMLFromPgid(iPins.GetPgid());
	int			totalPins		= iPins.GetNumPins();
	int			test_id			= 0;
	int			ret;
	double		WAIT_FOR_BURST_TO_START(0.0);

	Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
	Core::Register &reg(hwc.getRegister());

	const Core::Resource rsrc(iPins.GetFilteredTesterBusResource());
	// Get the resources for the PinML.
	Core::HWContext::ResourcePusher myPush(hwc, rsrc);
	// And set them into the HWC. Note:  This is not a stack.

	// Index 1: Driver, IO enable, StrobeA and StrobeB
	// Index 2: Driver_Mode of TGMODE_DRV and FRCPTR of TGMODE_STB 
	unsigned int tgmode_setting[4][2] = { {0, 0}, {2, 0}, {3, 2}, {3, 3}};

	IntS1D		ref_base(totalPins);
	IntS1D		ref_base2p5(totalPins);
	IntS1D		ref_fs(totalPins);
	IntS1D		target_msb(totalPins);	// VERN_SPAN
	IntS1D		target_lsb(totalPins);	// VERN_FIX_SPAN
	IntS1D		fullVernierData(totalPins);

	UnsignedS1D	temp_data(totalPins);

	UnsignedS1D	tgmode_drv(totalPins, 0); 
	UnsignedS1D	tgmode_stb(totalPins, 0); 

	std::string taskName = DCVAPI::DiagSupportAPI::GetExternalName();
   
	debug_datalog	= false;
	debug_search	= false;
	verbose			= 0;
	vrf_max_point	= 511;
	vrf_min_point	= 0;
	vrf_point_count	= 20;

	GetParams();

    if (verbose)
    {
        std::cout << "pinML=" << pinlist << std::endl;
        std::cout << "rsrc=" << rsrc << std::endl;
        my_printPins( iPins, "iPinML");
    }

	GenericDlog::useRegistry(GX1_TCal_Registry);

#	if (DRIVER_VALIDATION_DISABLE)
	UTL_PROPERTY_MANAGER::SetPropertyValidation(false);
#	endif

	// setPwrCtl(iPins); // CWLEE

	if(taskName.compare("TCal: Vernier Span Cal") == 0)
	{
		is_cal = true;
		GenericDlog::DLogTestTitle("TCal: Vernier Span Cal");
	}
	else if(taskName.compare("TVrf: Vernier Span Vrf") == 0)
	{
		is_vrf = true;
		GenericDlog::DLogTestTitle("TVrf: Vernier Span Vrf");
	}
	else if(taskName.compare("TVrf: Vernier Linearity Vrf") == 0)
	{
		is_linear = true;
		GenericDlog::DLogTestTitle("TVrf: Vernier Linearity Vrf");
	}

	const Resource gRsrc(iPins.GetFilteredTesterBusResource());

	GX1DcvUtil::initTGFMT(iPins);
	// GX1DcvUtil::powerOnDac(iPins, true, 0x7F);

    // SPR170470: Move this select ADC measure target call to the very beginning to avoid
    //            some of the GX1 boards not able to switch the ADC measure switches in time
    //            during the system reset condition.
#	if (ALPHA_DEVICE_ENABLE)
	GX1DcvUtil::selectAdcMeasTarget(iPins, PpmuToAdc, DUT_OUTPUT, PpmuToAdc, PMU_DGS);
#	else
	GX1DcvUtil::selectAdcMeasTarget(iPins, VernierToAdc, 22, VernierToAdc, VERN_INT_GND); // Drive formatter output
#	endif

    // read the TGMODE_DRV and TGMODE_STB so we can recover them after the diag is done.
	DcvUtils::RegRead(iPins, TGMODE_DRV , tgmode_drv, 0);
	DcvUtils::RegRead(iPins, TGMODE_STB , tgmode_stb , 0);
	for (int n = 0; n < totalPins; n++)
	{
		tgmode_drv[n] =tgmode_drv[n] | TGMODE_DRV_DRIVER_MODE_WE;
		tgmode_stb[n] =tgmode_stb[n] | TGMODE_STB_FRCPTR_WE;
	}

	DIGITAL.SetDriveMode(pinlist, DIGITAL_DRV_MODE_PATTERN);
	GX1DcvUtil::setForceDriverOn(iPins, true);		// CWLEE: Delete this statement may cause board power down

	GX1DcvUtil::applyPmuCorrection(iPins, false);	// Disable cal correction on ADC measure

	// Initialize all the timing cal factors to default values.
	if (is_cal)
	{
		GX1_LoadTimingCal(iPins, PHX_GX1::GX1CalApplicator::GX1_CAL_DO_ALL_NOS2S, true, false);
	}
	else
	{
		GX1_LoadTimingCal(iPins, PHX_GX1::GX1CalApplicator::GX1_CAL_DO_DRV, true, false); // load default drive cal. Basically all 0
		GX1_LoadTimingCal(iPins, PHX_GX1::GX1CalApplicator::GX1_CAL_DO_STB, true, false); // load default Strobe cal. Basically all 0
		GX1_LoadTimingCal(iPins, PHX_GX1::GX1CalApplicator::GX1_CAL_DO_SPAN, false, false); // load real Span Cal to HW
	
	}

	//**********************************************************************
	//* set VIL=0V and VIH=3V (High speed mode)
	//**********************************************************************
	DIGITAL.SetInstrumentMode(pinlist, "GX1:PWRMODE:HISPEED");

#	if (ALPHA_DEVICE_ENABLE)
	DIGITAL.SetVih(pinlist, 3.0);
	DIGITAL.SetVil(pinlist, 0.0);
	DIGITAL.Connect(pinlist, DIGITAL_DCL_TO_DUT); 
#	endif

	// GX1DcvUtil::connectDriverToDut(iPins, 0);		// Connect DRVH to DUT - CWLEE
	
	//**********************************************************************
	//* 1. Setup both vernier spans to be midrange for cal 
	//* 2. Connect PPMU DAC to DUT
	//* 3. Using tight loop on PMU
	//**********************************************************************
	if (is_cal)
	{
		for (Core::RsrcItemIter rItr(gRsrc); !rItr.atEnd(); ++rItr)
		{
			// Push resource into the hardware context for access.
			Core::HWContext::ResourcePusher pushit(hwc, *rItr);
			reg.setResource(hwc.getResource());

			// Cal : Using mid-range settings
			for (int i = 0; i < 8; i++)
			{
				reg.write(VERN_SPAN_P,     i   );
				reg.write(VERN_SPAN,       VERN_SPAN_BYP_WE | VERN_SPAN_VAL_WE | 0x1FF);
				reg.write(VERN_FIX_SPAN_P, i   );
				reg.write(VERN_FIX_SPAN,   (~0x1FF & 0x3FF));						// inverted polarity
			}
		}
	}

#	if (ENABLE_HISTORY_RAM)
	// Enable the history RAM to collect all cycles. By default, this is without wrapping (WRAP ==  0).
	// TODO Do we need to do this for each pattern?
	using namespace LTXC::PHX_GX1::SEG1::STG;		// StgPat registers e
	DcvUtils::RegWrite(iPins, HIST_CSR, HIST_CSR_ALL_WE | (1 << HIST_CSR_ALL_OFFSET), 0);
		// Log all cycles (including fails)
#	endif

	//***********************************************************************
	//* Load patterns 
	//***********************************************************************
	std::string tempFileName = GetPatternFilePath("gx1","GX1_VernierCal_Patterns.xml");
	GX1DiagPatternLoader::instance()->load(tempFileName.c_str(), hwc);
	LTXC::Cosmos::MicroSecDelay::wait(10000);
	PinML  pins_Ml = UTL_GetPinMLFromPgid(iPins.GetPgid());
	UTL_DIGITALDIAG::instance()->SetMoonPeriod(pins_Ml, 1.0e-6); // set moon period to 1 uSec and issue an Msync.

	//**********************************************************************
	//* SetFVMI and IRange=20uA
	//* Force 1.5V
	//**********************************************************************

	GX1DcvUtil::setMvMi(iPins, 0); // Measure voltage

	hwc.usDelay().wait(reg.getTag(500).get());

	//**********************************************************************
	//* Start calibration in 8 types
	//**********************************************************************
	for (int type = 0; type < 8; type++)
	{
		char name_string[256];
		char message1[128];
		char message2[128];
		char message3[128];

		GX1SpanCalfactors		data;

		if (is_cal)
		{
			switch (type)
			{
				case 0:
   					data.GX1InitTypeCal(iPins, GX1_VernierSpanDh_Cal);
					break;
				case 1:
   					data.GX1InitTypeCal(iPins, GX1_VernierSpanDl_Cal);
					break;
				case 2:
   					data.GX1InitTypeCal(iPins, GX1_VernierSpanIoh_Cal);
					break;
				case 3:
   					data.GX1InitTypeCal(iPins, GX1_VernierSpanIol_Cal);
					break;
				case 4:
   					data.GX1InitTypeCal(iPins, GX1_VernierSpanSt1a_Cal);
					break;
				case 5:
   					data.GX1InitTypeCal(iPins, GX1_VernierSpanSt0a_Cal);
					break;
				case 6:
   					data.GX1InitTypeCal(iPins, GX1_VernierSpanSt1b_Cal);
					break;
				case 7:
   					data.GX1InitTypeCal(iPins, GX1_VernierSpanSt0b_Cal);
					break;
				default:
					break;
			}

    		//std::vector for slot, channel, test pass/fail results, and actual measurements
    		data.pinInfoStatusData1D.assign(totalPins, DCV::PinInfoStatusData());
		}

		SetTgmodeForSpan(iPins, tgmode_setting[type / 2][0], tgmode_setting[type / 2][1]);
		if (debug_datalog)
		{
			printf("TGDRV=%X TGSTB=%X\n", tgmode_setting[type / 2][0] << 6, tgmode_setting[type / 2][1] << 12);
			GenericDlog::DLogPassMessage(TR_NO_INT, TR_NO_INT, 0, "Check Point A", "");
		}
		hwc.usDelay().wait(reg.getTag(500).get());

		switch (type)
		{
			default:
			case 0: sprintf(message1, "DRVH " ); break;
			case 1: sprintf(message1, "DRVL " ); break;
			case 2: sprintf(message1, "IOEH " ); break;
			case 3: sprintf(message1, "IOEL " ); break;
			case 4: sprintf(message1, "STB1A "); break;
			case 5: sprintf(message1, "STB0A "); break;
			case 6: sprintf(message1, "STB1B "); break;
			case 7: sprintf(message1, "STB0B "); break;
		}

		ret = GX1DcvUtil::checkLevAdcBusy(iPins);
		if (ret == false)
		{
			DCV::GenericDlog::DLogFailMessage(TR_NO_INT, TR_NO_INT, test_id,
							"ADC is busy, measurements may not be trustable.", "");
		}
		hwc.usDelay().wait(reg.getTag(500).get());

		if (is_cal)
		{
			unsigned int	lsb_offset	= 64;
			unsigned int	msb_offset	= 64;
			unsigned int	fine_offset = 3;
			double			lsb_target	= 2500 * 127 / 256;
			double			msb_target	= 2500 * 128 / 256;
			UnsignedS1D		lsb_delay_setting(totalPins, (lsb_offset << 3) + fine_offset);
			UnsignedS1D		msb_delay_setting(totalPins, (msb_offset << 3) + fine_offset);

			//******************************************************************************
			// Cal LSB
			//******************************************************************************

			//******************************************************************************
			// Using binary search to find the best 7MSB combinations of lsb_delay_setting
			//******************************************************************************
			AssignSpanValArray(iPins, false, type, lsb_delay_setting);	// set VERN_SPAN
			while (1)
			{
				int				n;
				UnsignedS1D		rvalue(totalPins, 0);

				GenSpanValue(iPins, false, type, rvalue, debug_search, hwc);

				n = 0;

                for (utl_IPinMLIter pinItr= iPins.Begin(); !pinItr.End(); ++pinItr)
                {

					unsigned int meas = rvalue[n];

					unsigned int mm = lsb_delay_setting[n] >> 3;
   					if (debug_search)
					{
		                int slot    = (*pinItr).GetBoardSlot();
		                int chan    = (*pinItr).GetBoardChannel();
                        printf("s%dc%d Binary search (LSB)\n", slot, chan);
						printf("lsb_delay_setting[%d]=%d mm=%d meas=%d lsb_target=%f\n", n, lsb_delay_setting[n],
												mm, meas, lsb_target);
					}

					if (meas > lsb_target)
					{
						if (mm < lsb_offset)
						{
							mm = 0;
						}
						else
						{
							mm -= lsb_offset;
						}
   						if (debug_search)
						{
							printf("meas > lsb_target mm=%d\n", mm);
						}
					}
					else if (meas < lsb_target)
					{
						mm += lsb_offset;
						if (mm > 127)
						{
							mm = 127;
						}
   						if (debug_search)
						{
							printf("meas < lsb_target mm=%d\n", mm);
						}
					}
					else
					{
   						if (debug_search)
						{
							printf("meas = lsb_target mm=%d\n", mm);
						}
					}

					lsb_delay_setting[n] = (mm << 3) + fine_offset;
   					if (debug_search)
					{
						printf("final mm=%d mm << 3 =%d lsb_delay_setting[%d]=%d \n", mm, mm << 3, n, lsb_delay_setting[n]);
					}

					n++;
				}	// rItr

				lsb_offset /= 2;
				if (lsb_offset <= 1) break;
				AssignSpanValArray(iPins, false, type, lsb_delay_setting);	// set VERN_SPAN
			}
			//******************************************************************************
			// Using linear search to find the best 3 LSB combinations of lsb_delay_setting
			//******************************************************************************
			UnsignedS1D	max_val(totalPins, 99999999);
			UnsignedS1D	linear_setting = lsb_delay_setting & 0x3F8;

			for (int nn = 0; nn < 8; nn++)
			{
				int				n;
				UnsignedS1D		rvalue(totalPins, 0);

				UnsignedS1D	data = linear_setting | nn;
				AssignSpanValArray(iPins, false, type, data);	// set VERN_SPAN

				GenSpanValue(iPins, false, type, rvalue, debug_search, hwc);

				n = 0;

                for (utl_IPinMLIter pinItr= iPins.Begin(); !pinItr.End(); ++pinItr)
                {
					unsigned int meas = rvalue[n];
					unsigned int diff;

					diff = abs((int)meas - (int)lsb_target);

   					if (debug_search)
					{
		                int slot    = (*pinItr).GetBoardSlot();
		                int chan    = (*pinItr).GetBoardChannel();
                        printf("s%dc%d Linear search (LSB)\n", slot, chan);
						printf("n=%d max=%d diff=%d lsb_delay=%d ", n, max_val[n], diff, lsb_delay_setting[n]);
					}

					if (diff < max_val[n])
					{
						max_val[n] = diff;
						lsb_delay_setting[n] = data[n];
					}

   					if (debug_search)
					{
						printf("new_max=%d new_lsb_delay=%d\n", max_val[n], lsb_delay_setting[n]);
					}

					n++;
				}
			}
   			if (debug_search)
			{
				printf("**************************** LSB Done ****************************\n");
			}

			if (is_cal)
			{
				AssignSpanValAll(iPins, false, type, 0x1FF); // Restore VERN_SPAN to median level;
			}

			//******************************************************************************
			// Cal MSB
			//******************************************************************************
			AssignSpanValArray(iPins, true, type, msb_delay_setting);	// set VERN_FIX_SPAN
			while (1)
			{
				int				n;
				UnsignedS1D		rvalue(totalPins, 0);

				GenSpanValue(iPins, true, type, rvalue, debug_search, hwc);

				n = 0;

                for (utl_IPinMLIter pinItr= iPins.Begin(); !pinItr.End(); ++pinItr)
                {
					unsigned int meas = rvalue[n];

					unsigned int mm = msb_delay_setting[n] >> 3;
   					if (debug_search)
					{
		                int slot    = (*pinItr).GetBoardSlot();
		                int chan    = (*pinItr).GetBoardChannel();
                        printf("s%dc%d Binary search (MSB)\n", slot, chan);
						printf("msb_delay_setting[%d]=%d mm=%d meas=%d msb_target=%f\n", n, msb_delay_setting[n],
												mm, meas, msb_target);
					}

					if (meas > msb_target)
					{
						if (mm < msb_offset)
						{
							mm = 0;
						}
						else
						{
							mm -= msb_offset;
						}
   						if (debug_search)
						{
							printf("meas > msb_target mm=%d\n", mm);
						}
					}
					else if (meas < msb_target)
					{
						mm += msb_offset;
						if (mm > 127)
						{
							mm = 127;
						}
   						if (debug_search)
						{
							printf("meas < msb_target mm=%d\n", mm);
						}
					}
					else
					{
   						if (debug_search)
						{
							printf("meas = msb_target mm=%d\n", mm);
						}
					}

					msb_delay_setting[n] = (mm << 3) + fine_offset;
   					if (debug_search)
					{
						printf("final mm=%d mm << 3 =%d msb_delay_setting[%d]=%d \n", mm, mm << 3, n, msb_delay_setting[n]);
					}

					n++;
				}	// rItr

				msb_offset /= 2;
				if (msb_offset <= 1) break;
				AssignSpanValArray(iPins, true, type, msb_delay_setting);	// set VERN_FIX_SPAN
			}
			//******************************************************************************
			// Using linear search to find the best 3 LSB combinations of lsb_delay_setting
			//******************************************************************************
			UnsignedS1D	msb_max_val(totalPins, 99999999);
			UnsignedS1D	msb_linear_setting = msb_delay_setting & 0x3F8;

			for (int nn = 0; nn < 8; nn++)
			{
				int				n;
				UnsignedS1D		rvalue(totalPins, 0);

				UnsignedS1D	data = msb_linear_setting | nn;
				AssignSpanValArray(iPins, true, type, data);	// set VERN_FIX_SPAN

				GenSpanValue(iPins, true, type, rvalue, debug_search, hwc);

				n = 0;
                for (utl_IPinMLIter pinItr= iPins.Begin(); !pinItr.End(); ++pinItr)
                {
					unsigned int meas = rvalue[n];
					unsigned int diff;

					diff = abs((int)meas - (int)msb_target);

   					if (debug_search)
					{
		                int slot    = (*pinItr).GetBoardSlot();
		                int chan    = (*pinItr).GetBoardChannel();
                        printf("s%dc%d Linear search (MSB)\n", slot, chan);
						printf("n=%d max=%d diff=%d msb_delay=%d ", n, max_val[n], diff, msb_delay_setting[n]);
					}

					if (diff < msb_max_val[n])
					{
						msb_max_val[n] = diff;
						msb_delay_setting[n] = data[n];
					}
   					if (debug_search)
					{
						printf("new_max=%d new_msb_delay=%d\n", max_val[n], msb_delay_setting[n]);
					}

					n++;
				}
			}

			if (is_cal)
			{
				AssignSpanValAll(iPins, true, type, 0x1FF); // Restore VERN_FIX_SPAN to median level;
			}

			//*********************************************************************************************
			//* Taking care the cal factors to H/W and cal file.
			//*********************************************************************************************
			int n = 0;
			snprintf(message2, sizeof(message2), "%s LSB delay setting", message1);
			snprintf(message3, sizeof(message3), "%s MSB delay setting", message1);

            for (utl_IPinMLIter pinItr= iPins.Begin(); !pinItr.End(); ++pinItr)
            {
		        int slot = (*pinItr).GetBoardSlot();
		        int chan = (*pinItr).GetBoardChannel();

				bool	data_check;

			  	data.pinInfoStatusData1D[n].isPass = true;				// Always true
	   	    	data.pinInfoStatusData1D[n].expect1D.push_back(0.0);	// Don't care value

				data_check = GenericDlog::DLog(test_id + type * 20, message2,
											lsb_delay_setting[n], 2, 1021,
											U_NULL, "", slot, chan);
				if (data_check == true)
				{
					double offset_lsb = (1250.0 - 9.766) - lsb_delay_setting[n];
			  		data.pinInfoStatusData1D[n].meas1D.push_back(offset_lsb);
				}
				else
				{
	   	    		data.pinInfoStatusData1D[n].meas1D.push_back(910);
				}
	   	    	data.pinInfoStatusData1D[n].expect1D.push_back(910);
			  	data.pinInfoStatusData1D[n].meas1D.push_back(1.0);
				status &= data_check;

				data_check = GenericDlog::DLog(test_id + type * 20 + 10, message3,
											msb_delay_setting[n], 2, 1023,
											U_NULL, "", slot, chan);
				if (data_check == true)
				{
					double offset_msb = 1250.0 - msb_delay_setting[n];
			  		data.pinInfoStatusData1D[n].meas1D.push_back(offset_msb);
				}
				else
				{
	   	    		data.pinInfoStatusData1D[n].meas1D.push_back(1250);
				}
	   	    	data.pinInfoStatusData1D[n].expect1D.push_back(1250);
			  	data.pinInfoStatusData1D[n].meas1D.push_back(1.0);
				status &= data_check;

			  	data.pinInfoStatusData1D[n].isPass = true;
	   	    	data.pinInfoStatusData1D[n].slot   = slot;
	   	    	data.pinInfoStatusData1D[n].chNum  = chan;
				n++;
			}
			int ret = data.GX1CalcAndStoreCal(test_id + 1000, type);
			status &= (ret == 0)? true : false;

			for (int m = 0; m < totalPins; m++)
			{
	   	 		data.pinInfoStatusData1D[m].expect1D.clear();
				data.pinInfoStatusData1D[m].meas1D.clear();
			}
			data.pinInfoStatusData1D.clear();

		}
		else if (is_vrf)
		{
			int		n;
			double	lsb_expect	= 2500.0e-12 * 127 / 256;
			double	msb_expect	= 2500.0e-12 * 128 / 256;

			UnsignedS1D		lsb_rvalue(totalPins, 0);

			GenSpanValue(iPins, false, type, lsb_rvalue, debug_search, hwc);

			snprintf(message2, sizeof(message2), "%s LSB verify measurement", message1);

			n = 0;
            for (utl_IPinMLIter pinItr= iPins.Begin(); !pinItr.End(); ++pinItr)
            {
		        int slot = (*pinItr).GetBoardSlot();
		        int chan = (*pinItr).GetBoardChannel();

				bool	data_check = GenericDlog::DLog(test_id + type * 20 + 5, slot, chan, lsb_rvalue[n] * 1.0e-12,
													// lsb_expect, lsb_expect - 25.0e-12, lsb_expect + 25.0e-12,
													lsb_expect, lsb_expect - 50.0e-12, lsb_expect + 50.0e-12,
   				 		 							DCV::DLOG_SCALE_AUTO, DCV::DLOG_UNIT_SEC, message2);
				n++;

			}	// rItr

			UnsignedS1D		msb_rvalue(totalPins, 0);

			GenSpanValue(iPins, true, type, msb_rvalue, debug_search, hwc);

			snprintf(message2, sizeof(message2), "%s MSB verify measurement", message1);

			n = 0;
            for (utl_IPinMLIter pinItr= iPins.Begin(); !pinItr.End(); ++pinItr)
            {
		        int slot = (*pinItr).GetBoardSlot();
		        int chan = (*pinItr).GetBoardChannel();

				bool	data_check = GenericDlog::DLog(test_id + type * 20 + 10, slot, chan, msb_rvalue[n] * 1.0e-12,
													msb_expect, msb_expect - 25.0e-12, msb_expect + 25.0e-12,
   				 		 							DCV::DLOG_SCALE_AUTO, DCV::DLOG_UNIT_SEC, message2);
				n++;

			}	// rItr
		}
		else if (is_linear)
		{
			int			n;
			int			tset_type;
			// int		index		= type_map[type];
			int			index		= type;
			double		max_point	= vrf_max_point;
			double		min_point	= vrf_min_point;
			double		vrf_delta	= (vrf_max_point - vrf_min_point) / (vrf_point_count - 1);
			IntS1D		reading(totalPins);

			// Get base (5.0nS) reading and 2P5 (7.5nS) reading first
			if (type % 2 == 0)
			{
				sprintf(name_string, "VernierSpanCal_A5p0");	// 5.0 nS
			}
			else
			{
				sprintf(name_string, "VernierSpanCal_B5p0");	// 5.0 nS
			}
			GX1DiagPatternLoader::instance()->start(name_string, hwc, WAIT_FOR_BURST_TO_START);

			hwc.usDelay().wait(reg.getTag(100).get());
            checkForBurstErr(iPins); // check for any burst errors

			GX1DcvUtil::readADCMeasure(iPins, SAMPLE_COUNT, temp_data, 0);
			ref_base = temp_data;							// Convert to signed data
			GX1DiagPatternLoader::instance()->stop(hwc);

#			if (DISPLAY_ALL_MEASURES)
			sprintf(message2, "%s base measurement", message1);
			n = 0;
            for (utl_IPinMLIter pinItr= iPins.Begin(); !pinItr.End(); ++pinItr)
            {
		        int slot = (*pinItr).GetBoardSlot();
		        int chan = (*pinItr).GetBoardChannel();

				bool	data_check = GenericDlog::DLog(test_id + type * 20 + 1, slot, chan, ref_base[n],
													20000,  5000, 30000,
   				 		 							DCV::DLOG_SCALE_AUTO, DCV::DLOG_UNIT_INT, message2);
				n++;
			}	// rItr
#			endif // DISPLAY_ALL_MEASURES

			sprintf(name_string, "VernierSpanCal_7p5");	// 7.5 nS
			GX1DiagPatternLoader::instance()->start(name_string, hwc, WAIT_FOR_BURST_TO_START);

			hwc.usDelay().wait(reg.getTag(100).get());
      checkForBurstErr(iPins); // check for any burst errors

			GX1DcvUtil::readADCMeasure(iPins, SAMPLE_COUNT, temp_data, 0);
			ref_base2p5 = temp_data;							// Convert to signed data
			GX1DiagPatternLoader::instance()->stop(hwc);

#			if (DISPLAY_ALL_MEASURES)
			sprintf(message2, "%s 2P5 measurement", message1);
			n = 0;
            for (utl_IPinMLIter pinItr= iPins.Begin(); !pinItr.End(); ++pinItr)
            {
		        int slot = (*pinItr).GetBoardSlot();
		        int chan = (*pinItr).GetBoardChannel();

				bool	data_check = GenericDlog::DLog(test_id + type * 20 + 1, slot, chan, ref_base2p5[n],
													20000, 10000, 30000,
   				 		 							DCV::DLOG_SCALE_AUTO, DCV::DLOG_UNIT_INT, message2);
				n++;
			}	// rItr
#			endif // DISPLAY_ALL_MEASURES

			switch (index)
			{
				case 0:
				case 1:	tset_type = 0; break;
				case 2:
				case 3:	tset_type = 1; break;
				default:tset_type = 2; break;
			}

			sprintf(name_string, "VernierSpanCal_A5p0");	// 5.0 nS

			for (int count = 0; count < vrf_point_count; count++)
			{
				double 	check_point	= min_point + count * vrf_delta;
				int 	vrf_check	= (int)check_point;
				
				// Always to cover the min and max points
				if (count == vrf_point_count - 1)
				{
					vrf_check = (int)max_point;
				}

				double	expect_val	= 2500.0e-12 * vrf_check / 256;
				double	tset_val	= 5.0e-9 + vrf_check * VERNIER_LSB;
				double	limit_val	= 100.0e-12;

				if (index % 2 == 0)
				{
					GX1DcvUtil::setTSetVal(iPins, tset_type, 0, 0x100);
					GX1DcvUtil::setTSetVal(iPins, tset_type, 1, vrf_check);
				}
				else
				{
					GX1DcvUtil::setTSetVal(iPins, tset_type, 0, vrf_check);
					GX1DcvUtil::setTSetVal(iPins, tset_type, 1, 0x100);
				}

				GX1DiagPatternLoader::instance()->start(name_string, hwc, WAIT_FOR_BURST_TO_START);

				hwc.usDelay().wait(reg.getTag(100).get());
                checkForBurstErr(iPins); // check for any burst errors

				GX1DcvUtil::readADCMeasure(iPins, SAMPLE_COUNT, temp_data, 0);
				reading = temp_data;							// Convert to signed data
				GX1DiagPatternLoader::instance()->stop(hwc);

#				if (DISPLAY_ALL_MEASURES)
				sprintf(message2, "%s data measurement", message1);
				n = 0;
                for (utl_IPinMLIter pinItr= iPins.Begin(); !pinItr.End(); ++pinItr)
                {
		            int slot = (*pinItr).GetBoardSlot();
		            int chan = (*pinItr).GetBoardChannel();

					bool	data_check = GenericDlog::DLog(test_id + type * 20 + 1, slot, chan, ref_base2p5[n],
													20000, 10000, 30000,
   				 		 							DCV::DLOG_SCALE_AUTO, DCV::DLOG_UNIT_INT, message2);
					n++;
				}	// rItr
#				endif // DISPLAY_ALL_MEASURES

				snprintf(message2, sizeof(message2), "%s measurement of test point %d", message1, count);

				n = 0;
                for (utl_IPinMLIter pinItr= iPins.Begin(); !pinItr.End(); ++pinItr)
                {
		            int slot = (*pinItr).GetBoardSlot();
		            int chan = (*pinItr).GetBoardChannel();
					double	meas;

					if (ref_base2p5[n] == ref_base[n])
					{
						meas = 1000000;
					}
					else
					{
						meas = 2500 * (reading[n] - ref_base[n]) / (ref_base2p5[n] - ref_base[n]) * 1.0e-12;
					}

					bool	data_check = GenericDlog::DLog(test_id + type * 100 + count * 2 + 10, slot, chan, meas,
													expect_val, expect_val - limit_val, expect_val + limit_val,
   				 		 							DCV::DLOG_SCALE_PICO, DCV::DLOG_UNIT_SEC, message2);

					status &= data_check;
					n++;
				}	// rItr
			}

			GX1DcvUtil::setTSetVal(iPins, tset_type, 0, 0x100);
			GX1DcvUtil::setTSetVal(iPins, tset_type, 1, 0);
			GX1DcvUtil::setTSetVal(iPins, tset_type, 2, 0x7F);
			GX1DcvUtil::setTSetVal(iPins, tset_type, 3, 0x80);
		}
	}			// for (type

	// GX1DcvUtil::powerOnDriver(iPins, false, 1);  // CWLEE
	// GX1DcvUtil::powerOnDac(iPins, false, 0x1F);

	// GX1DcvUtil::setForceDriverOn(iPins, false);

	// GX1DcvUtil::connectDriverToDut(iPins, 9);	// Connect DRVH to DUT - CWLEE
	// GX1DcvUtil::connectPmuToDut(iPins, false);	// connect PPMU to DUT - CWLEE

	DIGITAL.SetDriveMode(pinlist, DIGITAL_DRV_MODE_OFF);
	DIGITAL.Disconnect(pinlist, DIGITAL_DCL_TO_DUT); 

	// Clean up TGFMT setting
	GX1DcvUtil::initTGFMT(iPins);

	// GX1DcvUtil::doDutConnect(iPins, true, true, false);

	if (is_cal)
	{
		DCV::GX1::GX1_LoadTimingCal(iPins, PHX_GX1::GX1CalApplicator::GX1_CAL_DO_ALL_NOS2S, false, false);
	}

	GX1DiagPatternLoader::instance()->unloadPatterns(hwc);

	// Restore registers
	DcvUtils::RegWriteVector(iPins, TGMODE_DRV, tgmode_drv,	100.0); 
	DcvUtils::RegWriteVector(iPins, TGMODE_STB, tgmode_stb,	100.0); 

	GX1DcvUtil::applyPmuCorrection(iPins, true);

	if (status == true) {
		return DCVAPI::DIAGSTATUS_PASS;
	} else {
		return DCVAPI::DIAGSTATUS_FAIL;
	}
}

void GX1_VernierSpanCal::TaskCleanup(const utl_IPinML& iPins){
#	if (DRIVER_VALIDATION_DISABLE)
		UTL_PROPERTY_MANAGER::SetPropertyValidation(true);
#	endif
}
