#pragma once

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
// Module: GX1_DiagUtil.h
//
// Purpose: Utility functions for use by GX1 diags.
//
// History:
//   04/11/2013              Created
//
//////////////////////////////////////////////////////////////////////////

#include "XDB/Phoenix/derived/registers/PHX_GX1.h"

// Forward declarations of classes and typedefs used in the header file.  The
// idea is to avoid dependencies on other header files whenever possible.

namespace UTL {
	class FloatS1D;
	class UnsignedS1D;
	class PinML;
};
class utl_IPinML;

namespace LTXC {
namespace Core {
	class Register;
};
};

namespace DCV {
namespace GX1 {

	// Connections for cal resistor low side force
	// Used as connectLoForce paramter to GX1DcvUtil::connectResistorToCalBus()
	// The low side can be connected to Ground, VRef(+2.5V) or open.
	namespace ResistorLowForce {
		// Warning: fdon't connect both R13 and R14, which shorts Vref to ground.
		const unsigned int VREF_RLY =
			LTXC::PHX_GX1::SEG1::STG::RLYCTRL0_R13_WE | // CALR_GND open
			LTXC::PHX_GX1::SEG1::STG::RLYCTRL0_R14_WE |
			LTXC::PHX_GX1::SEG1::STG::RLYCTRL0_R14;     // CALR_CMV closed
		const unsigned int GND_RLY =
			LTXC::PHX_GX1::SEG1::STG::RLYCTRL0_R13_WE |
			LTXC::PHX_GX1::SEG1::STG::RLYCTRL0_R13    | // CALR_GND closed
			LTXC::PHX_GX1::SEG1::STG::RLYCTRL0_R14_WE;  // CALR_CMV open
		const unsigned int OPEN_RLY =
			LTXC::PHX_GX1::SEG1::STG::RLYCTRL0_R13_WE | // CALR_GND open
			LTXC::PHX_GX1::SEG1::STG::RLYCTRL0_R14_WE;  // CALR_CMV open
	};

	// Connect ADC to local ground
	namespace AdcLowSense {
		const unsigned int LOCAL_GND =
			LTXC::PHX_GX1::SEG1::STG::RLYCTRL1_R26    |
			LTXC::PHX_GX1::SEG1::STG::RLYCTRL1_R26_WE | // C33_CRM_DGS_SEL   = 0 (local GND)
			LTXC::PHX_GX1::SEG1::STG::RLYCTRL1_R24    |
			LTXC::PHX_GX1::SEG1::STG::RLYCTRL1_R24_WE ; // C33_ADC_GRP_ENA   = 0 (enable GND mux)
		const unsigned int DUT_GND_SENSE =
			LTXC::PHX_GX1::SEG1::STG::RLYCTRL1_R26    |
			LTXC::PHX_GX1::SEG1::STG::RLYCTRL1_R26_WE | // C33_CRM_DGS_SEL   = 0 (DGS)
			LTXC::PHX_GX1::SEG1::STG::RLYCTRL1_R24_WE ; // C33_ADC_GRP_ENA   = 1 (disable GND mux)
		const unsigned int OPEN_RLY =
			LTXC::PHX_GX1::SEG1::STG::RLYCTRL1_R26_WE | // C33_CRM_DGS_SEL   = 1 (local GND)
			LTXC::PHX_GX1::SEG1::STG::RLYCTRL1_R24_WE;  // C33_ADC_GRP_ENA   = 1 (disable GND mux)
	};

	// For Spearless, connect CRM mux and 1V power enable
	// For Spearlet, connect CRM mux to channel 0 and channel 1 for each PE, C18_CRM_PWR_ENA is ignored.
	namespace CrmPower {
		const unsigned int CRM_1V =
//			LTXC::PHX_GX1::SEG1::STG::RLYCTRL1_R28_WE | // C18_CRM_PWR_ENA   = 1 (1V power on)
			LTXC::PHX_GX1::SEG1::STG::RLYCTRL1_R23    |
			LTXC::PHX_GX1::SEG1::STG::RLYCTRL1_R23_WE | // C33_CRM_B         = 0
			LTXC::PHX_GX1::SEG1::STG::RLYCTRL1_R22    |
			LTXC::PHX_GX1::SEG1::STG::RLYCTRL1_R22_WE | // C33_CRM_A         = 0 (00 = pins 0,1,8,9,...)
			LTXC::PHX_GX1::SEG1::STG::RLYCTRL1_R21    |
			LTXC::PHX_GX1::SEG1::STG::RLYCTRL1_R21_WE;  // C33_CRM_ENA       = 0 (enable CRM mux)
		const unsigned int CRM_0V =
//			LTXC::PHX_GX1::SEG1::STG::RLYCTRL1_R28    |
//			LTXC::PHX_GX1::SEG1::STG::RLYCTRL1_R28_WE | // C18_CRM_PWR_ENA   = 0 (1V power off)
			LTXC::PHX_GX1::SEG1::STG::RLYCTRL1_R23    |
			LTXC::PHX_GX1::SEG1::STG::RLYCTRL1_R23_WE | // C33_CRM_B         = 0
			LTXC::PHX_GX1::SEG1::STG::RLYCTRL1_R22    |
			LTXC::PHX_GX1::SEG1::STG::RLYCTRL1_R22_WE | // C33_CRM_A         = 0 (00 = pins 0,1,8,9,...)
			LTXC::PHX_GX1::SEG1::STG::RLYCTRL1_R21    |
			LTXC::PHX_GX1::SEG1::STG::RLYCTRL1_R21_WE;  // C33_CRM_ENA       = 0 (enable CRM mux)
		const unsigned int CRM_OFF =
//			LTXC::PHX_GX1::SEG1::STG::RLYCTRL1_R28    |
//			LTXC::PHX_GX1::SEG1::STG::RLYCTRL1_R28_WE | // C18_CRM_PWR_ENA   = 0 (1V power off)
			LTXC::PHX_GX1::SEG1::STG::RLYCTRL1_R23_WE | // C33_CRM_B         = 1
			LTXC::PHX_GX1::SEG1::STG::RLYCTRL1_R22_WE | // C33_CRM_A         = 1
			LTXC::PHX_GX1::SEG1::STG::RLYCTRL1_R21_WE;  // C33_CRM_ENA       = 1 (disable CRM mux)
		const unsigned int CRM_CH0_CONNECT =
			LTXC::PHX_GX1::SEG1::STG::RLYCTRL1_R25    |	// C33_CRM_CH0_DISCONNECT (Spearlet only)
			LTXC::PHX_GX1::SEG1::STG::RLYCTRL1_R25_WE;
		const unsigned int CRM_CH0_DISC =
			LTXC::PHX_GX1::SEG1::STG::RLYCTRL1_R25_WE;	// C33_CRM_CH0_DISCONNECT (Spearlet only)
	};

	// Connections for cal resistor common side sense
	// Used as connectLoSense paramter to GX1DcvUtil::connectResistorToCalBus()
	// The common side can be connected to Ground, VRef(+2.5V) or open.
	namespace ResistorLowSense {
		const unsigned int LOCAL_CALBUS =
			LTXC::PHX_GX1::SEG1::STG::RLYCTRL1_R15_WE | // CALR_LS closed
			LTXC::PHX_GX1::SEG1::STG::RLYCTRL1_R15;
		const unsigned int OPEN_RLY =
			LTXC::PHX_GX1::SEG1::STG::RLYCTRL1_R15_WE;  // CALR_LS open
	};

	// Enum values used as connectHi paramter to GX1DcvUtil::connectResistorToCalBus()
	// These enum's select the relay and enable both the force and sense MUX'es
	namespace ResistorHighConnect {
		const unsigned int CAL_RESISTOR_500K_OHM =
			LTXC::PHX_GX1::SEG1::STG::RLYCTRL0_R12_WE | // CALR_125 open
			LTXC::PHX_GX1::SEG1::STG::RLYCTRL0_R11_WE | // CALR_32 open
			LTXC::PHX_GX1::SEG1::STG::RLYCTRL0_R05    |
			LTXC::PHX_GX1::SEG1::STG::RLYCTRL0_R05_WE | // CALR_ENF closed
			LTXC::PHX_GX1::SEG1::STG::RLYCTRL0_R04    |
			LTXC::PHX_GX1::SEG1::STG::RLYCTRL0_R04_WE | // CALR_ENS closed
			LTXC::PHX_GX1::SEG1::STG::RLYCTRL0_R03    |
			LTXC::PHX_GX1::SEG1::STG::RLYCTRL0_R03_WE | // CALR_MUX_SEL_A3 = 0
			LTXC::PHX_GX1::SEG1::STG::RLYCTRL0_R02    |
			LTXC::PHX_GX1::SEG1::STG::RLYCTRL0_R02_WE | // CALR_MUX_SEL_A1 = 0
			LTXC::PHX_GX1::SEG1::STG::RLYCTRL0_R01    |
			LTXC::PHX_GX1::SEG1::STG::RLYCTRL0_R01_WE;  // CALR_MUX_SEL_A0 = 0

		const unsigned int CAL_RESISTOR_125K_OHM =
			LTXC::PHX_GX1::SEG1::STG::RLYCTRL0_R12_WE | // CALR_125 open
			LTXC::PHX_GX1::SEG1::STG::RLYCTRL0_R11_WE | // CALR_32 open
			LTXC::PHX_GX1::SEG1::STG::RLYCTRL0_R05    |
			LTXC::PHX_GX1::SEG1::STG::RLYCTRL0_R05_WE | // CALR_ENF closed
			LTXC::PHX_GX1::SEG1::STG::RLYCTRL0_R04    |
			LTXC::PHX_GX1::SEG1::STG::RLYCTRL0_R04_WE | // CALR_ENS closed
			LTXC::PHX_GX1::SEG1::STG::RLYCTRL0_R03    |
			LTXC::PHX_GX1::SEG1::STG::RLYCTRL0_R03_WE | // CALR_MUX_SEL_A3 = 0
			LTXC::PHX_GX1::SEG1::STG::RLYCTRL0_R02    |
			LTXC::PHX_GX1::SEG1::STG::RLYCTRL0_R02_WE | // CALR_MUX_SEL_A1 = 0
			LTXC::PHX_GX1::SEG1::STG::RLYCTRL0_R01_WE;  // CALR_MUX_SEL_A0 = 1

		const unsigned int CAL_RESISTOR_32K_OHM =
			LTXC::PHX_GX1::SEG1::STG::RLYCTRL0_R12_WE | // CALR_125 open
			LTXC::PHX_GX1::SEG1::STG::RLYCTRL0_R11_WE | // CALR_32 open
			LTXC::PHX_GX1::SEG1::STG::RLYCTRL0_R05    |
			LTXC::PHX_GX1::SEG1::STG::RLYCTRL0_R05_WE | // CALR_ENF closed
			LTXC::PHX_GX1::SEG1::STG::RLYCTRL0_R04    |
			LTXC::PHX_GX1::SEG1::STG::RLYCTRL0_R04_WE | // CALR_ENS closed
			LTXC::PHX_GX1::SEG1::STG::RLYCTRL0_R03    |
			LTXC::PHX_GX1::SEG1::STG::RLYCTRL0_R03_WE | // CALR_MUX_SEL_A3 = 0
			LTXC::PHX_GX1::SEG1::STG::RLYCTRL0_R02_WE | // CALR_MUX_SEL_A1 = 1
			LTXC::PHX_GX1::SEG1::STG::RLYCTRL0_R01    |
			LTXC::PHX_GX1::SEG1::STG::RLYCTRL0_R01_WE;  // CALR_MUX_SEL_A0 = 0

		const unsigned int CAL_RESISTOR_8K_OHM =
			LTXC::PHX_GX1::SEG1::STG::RLYCTRL0_R12_WE | // CALR_125 open
			LTXC::PHX_GX1::SEG1::STG::RLYCTRL0_R11_WE | // CALR_32 open
			LTXC::PHX_GX1::SEG1::STG::RLYCTRL0_R05    |
			LTXC::PHX_GX1::SEG1::STG::RLYCTRL0_R05_WE | // CALR_ENF closed
			LTXC::PHX_GX1::SEG1::STG::RLYCTRL0_R04    |
			LTXC::PHX_GX1::SEG1::STG::RLYCTRL0_R04_WE | // CALR_ENS closed
			LTXC::PHX_GX1::SEG1::STG::RLYCTRL0_R03    |
			LTXC::PHX_GX1::SEG1::STG::RLYCTRL0_R03_WE | // CALR_MUX_SEL_A3 = 0
			LTXC::PHX_GX1::SEG1::STG::RLYCTRL0_R02_WE | // CALR_MUX_SEL_A1 = 1
			LTXC::PHX_GX1::SEG1::STG::RLYCTRL0_R01_WE;  // CALR_MUX_SEL_A0 = 1

		const unsigned int CAL_RESISTOR_2K_OHM_SENSE_ONLY =
			LTXC::PHX_GX1::SEG1::STG::RLYCTRL0_R12_WE | // CALR_125 open
			LTXC::PHX_GX1::SEG1::STG::RLYCTRL0_R11_WE | // CALR_32 open
			LTXC::PHX_GX1::SEG1::STG::RLYCTRL0_R05_WE | // CALR_ENF open
			LTXC::PHX_GX1::SEG1::STG::RLYCTRL0_R04    |
			LTXC::PHX_GX1::SEG1::STG::RLYCTRL0_R04_WE | // CALR_ENS closed
			LTXC::PHX_GX1::SEG1::STG::RLYCTRL0_R03_WE | // CALR_MUX_SEL_A3 = 1
			LTXC::PHX_GX1::SEG1::STG::RLYCTRL0_R02    |
			LTXC::PHX_GX1::SEG1::STG::RLYCTRL0_R02_WE | // CALR_MUX_SEL_A1 = 0
			LTXC::PHX_GX1::SEG1::STG::RLYCTRL0_R01    |
			LTXC::PHX_GX1::SEG1::STG::RLYCTRL0_R01_WE;  // CALR_MUX_SEL_A0 = 0

		const unsigned int CAL_RESISTOR_2K_OHM =
			LTXC::PHX_GX1::SEG1::STG::RLYCTRL0_R05    | // CALR_ENF closed
			CAL_RESISTOR_2K_OHM_SENSE_ONLY;

		const unsigned int CAL_RESISTOR_500_OHM =
			LTXC::PHX_GX1::SEG1::STG::RLYCTRL0_R12_WE | // CALR_125 open
			LTXC::PHX_GX1::SEG1::STG::RLYCTRL0_R11_WE | // CALR_32 open
			LTXC::PHX_GX1::SEG1::STG::RLYCTRL0_R05    |
			LTXC::PHX_GX1::SEG1::STG::RLYCTRL0_R05_WE | // CALR_ENF closed
			LTXC::PHX_GX1::SEG1::STG::RLYCTRL0_R04    |
			LTXC::PHX_GX1::SEG1::STG::RLYCTRL0_R04_WE | // CALR_ENS closed
			LTXC::PHX_GX1::SEG1::STG::RLYCTRL0_R03_WE | // CALR_MUX_SEL_A3 = 1
			LTXC::PHX_GX1::SEG1::STG::RLYCTRL0_R02    |
			LTXC::PHX_GX1::SEG1::STG::RLYCTRL0_R02_WE | // CALR_MUX_SEL_A1 = 0
			LTXC::PHX_GX1::SEG1::STG::RLYCTRL0_R01_WE;  // CALR_MUX_SEL_A0 = 1

		const unsigned int CAL_RESISTOR_125_OHM =
			LTXC::PHX_GX1::SEG1::STG::RLYCTRL0_R12    |
			LTXC::PHX_GX1::SEG1::STG::RLYCTRL0_R12_WE | // CALR_125 closed
			LTXC::PHX_GX1::SEG1::STG::RLYCTRL0_R11_WE | // CALR_32 open
			LTXC::PHX_GX1::SEG1::STG::RLYCTRL0_R05    |
			LTXC::PHX_GX1::SEG1::STG::RLYCTRL0_R05_WE | // CALR_ENF closed
			LTXC::PHX_GX1::SEG1::STG::RLYCTRL0_R04    |
			LTXC::PHX_GX1::SEG1::STG::RLYCTRL0_R04_WE | // CALR_ENS closed
			LTXC::PHX_GX1::SEG1::STG::RLYCTRL0_R03_WE | // CALR_MUX_SEL_A3 = 1
			LTXC::PHX_GX1::SEG1::STG::RLYCTRL0_R02_WE | // CALR_MUX_SEL_A1 = 1
			LTXC::PHX_GX1::SEG1::STG::RLYCTRL0_R01    |
			LTXC::PHX_GX1::SEG1::STG::RLYCTRL0_R01_WE;  // CALR_MUX_SEL_A0 = 0

		const unsigned int CAL_RESISTOR_33_OHM_SENSE_ONLY =
			LTXC::PHX_GX1::SEG1::STG::RLYCTRL0_R12_WE | // CALR_125 open
			LTXC::PHX_GX1::SEG1::STG::RLYCTRL0_R11_WE | // CALR_32 (force) open
			LTXC::PHX_GX1::SEG1::STG::RLYCTRL0_R05_WE | // CALR_ENF open
			LTXC::PHX_GX1::SEG1::STG::RLYCTRL0_R04    |
			LTXC::PHX_GX1::SEG1::STG::RLYCTRL0_R04_WE | // CALR_ENS closed
			LTXC::PHX_GX1::SEG1::STG::RLYCTRL0_R03_WE | // CALR_MUX_SEL_A3 = 1
			LTXC::PHX_GX1::SEG1::STG::RLYCTRL0_R02_WE | // CALR_MUX_SEL_A1 = 1
			LTXC::PHX_GX1::SEG1::STG::RLYCTRL0_R01_WE;  // CALR_MUX_SEL_A0 = 1

		const unsigned int CAL_RESISTOR_33_OHM =
			LTXC::PHX_GX1::SEG1::STG::RLYCTRL0_R11    | // CALR_32 (force) closed
			LTXC::PHX_GX1::SEG1::STG::RLYCTRL0_R05    | // CALR_ENF closed
			CAL_RESISTOR_33_OHM_SENSE_ONLY;

		const unsigned int CAL_RESISTOR_DISCONNECT =
			LTXC::PHX_GX1::SEG1::STG::RLYCTRL0_R12_WE | // CALR_125 open
			LTXC::PHX_GX1::SEG1::STG::RLYCTRL0_R11_WE | // CALR_32 open
			LTXC::PHX_GX1::SEG1::STG::RLYCTRL0_R05_WE | // CALR_ENF open
			LTXC::PHX_GX1::SEG1::STG::RLYCTRL0_R04_WE | // CALR_ENS open
			LTXC::PHX_GX1::SEG1::STG::RLYCTRL0_R03    |
			LTXC::PHX_GX1::SEG1::STG::RLYCTRL0_R03_WE | // CALR_MUX_SEL_A3 = 0
			LTXC::PHX_GX1::SEG1::STG::RLYCTRL0_R02    |
			LTXC::PHX_GX1::SEG1::STG::RLYCTRL0_R02_WE | // CALR_MUX_SEL_A1 = 0
			LTXC::PHX_GX1::SEG1::STG::RLYCTRL0_R01    |
			LTXC::PHX_GX1::SEG1::STG::RLYCTRL0_R01_WE;  // CALR_MUX_SEL_A0 = 0

		const unsigned int CAL_RESISTOR_SENSE_OPEN =
			LTXC::PHX_GX1::SEG1::STG::RLYCTRL0_R06_WE | // C33_CAL_S_A open
			LTXC::PHX_GX1::SEG1::STG::RLYCTRL0_R07_WE |	// C33_CAL_S_B open
			LTXC::PHX_GX1::SEG1::STG::RLYCTRL0_R08_WE; 	// C33_CAL_S_C open

		const unsigned int CAL_RESISTOR_SENSE_CLOSE =
			LTXC::PHX_GX1::SEG1::STG::RLYCTRL0_R06_WE | // C33_CAL_S_A close
			LTXC::PHX_GX1::SEG1::STG::RLYCTRL0_R06    |
			LTXC::PHX_GX1::SEG1::STG::RLYCTRL0_R07_WE |	// C33_CAL_S_B close
			LTXC::PHX_GX1::SEG1::STG::RLYCTRL0_R07    |
			LTXC::PHX_GX1::SEG1::STG::RLYCTRL0_R08_WE |	// C33_CAL_S_C close
			LTXC::PHX_GX1::SEG1::STG::RLYCTRL0_R08;

	}; // end namespace ResistorHighConnect

	const unsigned int CAL_RESISTOR_COUNT = 8;

	const double cal_resistor[CAL_RESISTOR_COUNT] =
		{ 499000, 124000, 32400, 8060, 2000, 500, 125, 100.0/3.0 };

	const unsigned int MAX_ADC_SAMPLES		= 1024;
	const unsigned int NUM_CHANNELS_PER_PE	= 8;

}; // end namespace DCV::GX1
}; // end namespace DCV

//**********************************************************************
//* The following enumerators are defined for ADC MH/ML connection MUX
//**********************************************************************
enum AdcConnectGroup
{
	PpmuToAdc	= 0,
	DriverToAdc,
	ComparatorToAdc,
	VernierToAdc
};

enum AdcNotConnected
{
	NO_CONNECTION = 0
};

enum AdcMhPmuSelect
{
	DUT_OUTPUT = 1,
	FV_DAC,
	MI_OUTPUT,			// MI output
	MI_INPUT,			// MI output
	VCL_DAC = 8,
	VCH_DAC,
	PMU_MH_GND_REF = 12,
};

enum AdcMlPmuSelect
{
	PMU_DGS = 1,
	PMU_GND_REF,
	PMU_2P25_REF,
	MI_INPUT_ML,
	PMU_INT_GND = 6,
	PMU_INT_VCC_DIV_2,
	PMU_INT_VEE,
	PMU_INT_VHH_DIV_4,
};

enum AdcMhDriveSelect
{
	DVH_DAC         = 1,
	DVL_DAC,
	VTT_DAC,
	DRV_MH_INT_VDD_ANA = 7,
	DRV_MH_INT_GND,
	DRV_MH_INT_VCC
};

enum AdcMlDriveSelect
{
	DRV_ML_DGS = 1,
	DRV_ML_INT_GND,
};

enum AdcMhVernSelect
{
	DRVH_DAC = 1,
	DRVL_DAC,
	IOEH_DAC,
	IOEL_DAC,
	STBHA_DAC,
	STBHB_DAC,
	STBLA_DAC,
	STBLB_DAC,
	DRVH_SPAN_DAC,
	DRVL_SPAN_DAC,
	IOEH_SPAN_DAC,
	IOEL_SPAN_DAC,
	STBHA_SPAN_DAC,
	STBHB_SPAN_DAC,
	STBLA_SPAN_DAC,
	STBLB_SPAN_DAC,
	INT_MH_VDD_ANA_VERN,
	INT_MH_GND_ANA_VERN,
	INT_MH_VDD_ANA_FMT,
	INT_MH_GND_ANA_FMT,
};

enum AdcMlVernSelect
{
	VERN_INT_GND  = 2,
	INT_ML_VDD_ANA_VERN,
};
//**********************************************************************
//* End of enumerator definitions for ADC MH/ML connection MUX
//**********************************************************************


// Utility functions intended for use by GX1 diags.


class GX1DcvUtil {
	public:


#if (0)
		enum AdcMeasureMode {
			// For the foreseeable future, voltage measure mode is the only mode we
			// need to support.  The ADC_MEASURE_CURRENT constant is defined for
			// completeness.
			ADC_MEASURE_VOLTAGE =
				((LTXC::PHX_MP1::SEG1::PAT::CAL_SWITCH_CTL_PE_VREF_DIV_2_WE | 0) |
				 (LTXC::PHX_MP1::SEG1::PAT::CAL_SWITCH_CTL_PE_G8_WE | 0)         |
				 (LTXC::PHX_MP1::SEG1::PAT::CAL_SWITCH_CTL_PE_G4_WE | 0)) ,
			ADC_MEASURE_CURRENT =
				(LTXC::PHX_MP1::SEG1::PAT::CAL_SWITCH_CTL_PE_VREF_DIV_2_WE |
				 LTXC::PHX_MP1::SEG1::PAT::CAL_SWITCH_CTL_PE_VREF_DIV_2)   |
				(LTXC::PHX_MP1::SEG1::PAT::CAL_SWITCH_CTL_PE_G8_WE | 0)    |
				(LTXC::PHX_MP1::SEG1::PAT::CAL_SWITCH_CTL_PE_G4_WE |
				 LTXC::PHX_MP1::SEG1::PAT::CAL_SWITCH_CTL_PE_G4 ) ,
		};
#endif

		enum GX1ForceCurrentRanges {
			FORCE_CURRENT_RANGE_200UA = 0,
			FORCE_CURRENT_RANGE_2MA,
			FORCE_CURRENT_RANGE_50MA,
			FORCE_CURRENT_RANGE_COUNT
		};

		enum GX1MeasureCurrentRanges {
			MEASURE_CURRENT_RANGE_2UA = 0,
			MEASURE_CURRENT_RANGE_20UA,
			MEASURE_CURRENT_RANGE_200UA,
			MEASURE_CURRENT_RANGE_2MA,
			MEASURE_CURRENT_RANGE_50MA,
			MEASURE_CURRENT_RANGE_COUNT
		};

		// Enum values for connectCalBusToBackplane()
		// They contain the exact registers bit values (plus write enable mask).
		enum GX1CalBusConnections {

			// CAL_BUS_DISCONNECT = all relays open
			CAL_BUS_DISCONNECT =
				(LTXC::PHX_GX1::SEG0::CPIN::CALBUS_HF_WE  ) |
				(LTXC::PHX_GX1::SEG0::CPIN::CALBUS_HS_WE  ) |
				(LTXC::PHX_GX1::SEG0::CPIN::CALBUS_LF_WE  ) |
				(LTXC::PHX_GX1::SEG0::CPIN::CALBUS_LS_WE  ),

			// CAL_BUS_CONNECT = all relays closed
			CAL_BUS_CONNECT =
				(LTXC::PHX_GX1::SEG0::CPIN::CALBUS_HF_WE  ) |
				(LTXC::PHX_GX1::SEG0::CPIN::CALBUS_HF )     |
				(LTXC::PHX_GX1::SEG0::CPIN::CALBUS_HS_WE  ) |
				(LTXC::PHX_GX1::SEG0::CPIN::CALBUS_HS )     |
				(LTXC::PHX_GX1::SEG0::CPIN::CALBUS_LF_WE  ) |
				(LTXC::PHX_GX1::SEG0::CPIN::CALBUS_LF )     |
				(LTXC::PHX_GX1::SEG0::CPIN::CALBUS_LS_WE  ) |
				(LTXC::PHX_GX1::SEG0::CPIN::CALBUS_LS )
		};


		// Connect one of the MP1 on-board cal resistors to the MP1
		// on-board cal bus using a 4-wire connection.
		// ARGS:
		// 	 pins
		// 	   specifies which MP1 board the resistor is on.  The connection
		// 	   will be made for all boards (slots) represented in the pin list.
		// 	   Multiple pins on the same board (slot) will be ignored.
		//   r
		//     specifies which resistor to connect (or disconnect).  This connects
		//     the resistor high side to the on-board cal bus.  The low-side
		//     connection is controlled by the next parameter.
		//   connectLow
		//     Connects the resistor Low Force and Low Sense pins to one of four
		//     possible states, as shown in enum TornadoResistorLowConnections.
		//     resistor to the board cal bus.
		// RETURN:
		//   true for success, false for failure.
		//   Error conditions are reported via UTL_ReportError.
		// DESIGN DOC REFERENCES:
		//   MP1 Resistor Cal and Verify (6.3, 7.3)
		//   Vref/2 Voltage Measurement (5.2)
		static bool connectResistorToCalBus(const utl_IPinML &pins,
			unsigned int highConnect, unsigned int lowForce, unsigned int lowSense);


		// This function connects the GX1 board cal bus to the backplane calbus.
		// Up to 5 relays are closed (or opened) with a single register write
		// to hardware. Note: the "Guard" relay does nothing and should not be closed.
		// ARGS:
		// 	 pins
		// 	   specifies which MP1 board to connect to the cal bus.  The
		// 	   connection will be made for all boards (slots) represented in the
		// 	   pin list.  Multiple pins on the same board (slot) will be ignored.
		//   state
		//     The value to be written to the register.
		//     For convenience, the GX1CalBusConnections enum, above,
		//     contains the most interesting combinations
		// RETURN:
		//   true for success, false for failure.
		//   Error conditions are reported via UTL_ReportError.
		// DESIGN DOC REFERENCES:
		//   All examples in ADC transfer cal.
		static bool connectCalBusToBackplane(const utl_IPinML &iPins, unsigned int state);

		// This util function does the setup, trigger, and data collection for an
		// ADC voltage measurement.  It sets the MV relay in the ADC block.  It
		// sets up the ADC range, and connects the ADC input relays to the PPMU /
		// ADC bus.  Sample interval delay is set at board init; none of our use
		// cases require changing it.  The function returns an average value, as
		// computed by the MPAT FPGA.  It leaves the switch configuration as-is
		// after measurement, to facilitate debugging at a breakpoint.
		// ARGS:
		// 	 pins
		// 	   select which ADC(s) will make a measurement.  There is one ADC for
		// 	   each 12 pins.  Specifying more than one pin on the same PE is
		// 	   considered an error.
		//   numSamples
		//     How many ADC measurements to make and save for later readback.
		//     1 <= numSamples <= 1024, because 1024 is the MPAT FPGA limit.
		//     The sample count is the same for each selected ADC.
		//   results
		//     ADC measurement data will be returned in this SV.  When
		//     all measurements are complete, the size of the array will equal
		//     the number of pins in the pin list.
		//   simValue
		//     Value(s) to be returned when running in simulation.  Must be the
		//     same size as the "pins" array.
		// RETURN:
		//   true for success, false for failure.
		//   Error conditions are reported via UTL_ReportError.
		// DESIGN DOC REFERENCES:
		//   ADC Voltage Measure (5.1, 6.1, 7.1)
		static bool readADCVoltageMeasure(
			const utl_IPinML &iPins,
			unsigned          numSamples,
			UTL::FloatS1D    &results,
			double            simValue,
			bool			  do_cal = true);

		//**************************************************************************************
		// Set the mode of ADC measurement
		// mode = 0   ==> Measure voltage
		//        1   ==> Measure current
		//***************************************************************************************
		static bool setMvMi(const utl_IPinML &iPins, unsigned int mode);

		// The function is similar to the function readADCVoltageMeasure, but the reading results are the ADC raw data.
		static bool readADCMeasure(
			const utl_IPinML &iPins,
			unsigned          numSamples,
			UTL::UnsignedS1D& results,
			unsigned          simValue);

		// TODO: Add comment: What (exactly) does this do?
		static bool applyPmuCorrection(utl_IPinML pins, bool do_it);
		static bool connectPpmuToPeCalBusFH(const utl_IPinML &iPins, bool connect);

		// Connect Spear (internal) to per-segment calbus CAL_MH/CAL_ML
		// cal_fh is connected only when current source is using. (Low impedance)
		static bool connectSpearToCalBusSense(const utl_IPinML &iPins, bool connect);

		//****************************************************************************
		// Connect/Disconnect cal bus force high to PE cal bus
		// This function operates completely within the Spear.
		//
		// The switch D is used in this routine to connect the internal PE cal bus
		// to CAL_FH, which is the board's per-segment cal bus.
		//****************************************************************************
		static bool connectSpearToCalBusForce(const utl_IPinML &pins, bool connect);

		// Connect per-segment calbus to per-board calbus
		static bool connectSpearGroupToCalBus(const utl_IPinML &iPins, bool connect);

		//***************************************************************************************
		// Connect/Disconnect PPMU sense lines to PE internal cal bus sense lines
		//
		// The switch B is used in this routine to connect channel to MH and ML bus in the
		// internal of PE
		// type = 0  ==> connect both MH and ML
		//        1  ==> connect ML only
		//        2  ==> connect MH only
		//***************************************************************************************
		static bool connectPpmuToPeCalBusSense(const utl_IPinML &pins, bool connect, int type=0);

		// TODO: Add comment: What (exactly) does this do?
		static bool connectPeCalBusSenseToAdc(const utl_IPinML &iPins, bool connect);

		// TODO: Add comment: What (exactly) does this do?
		static bool connectPpmuToAdc(const utl_IPinML &iPins, bool connect);

		// TODO: Add comment: What (exactly) does this do?
		static bool connectCalBusHfToCalResistor(const utl_IPinML &iPins, bool connect);

		// TODO: Add comment: What (exactly) does this do?
		static bool connectCalBusSenseToCalResistor(const utl_IPinML &iPins, bool connect);


		//****************************************************************************
		// Select ADC measured target
		//
		//  group = PpmuToAdc
	    //          DriverToAdc
	    //          ComparatorToAdc
	    //          VernierToAdc
		//
		//	select =
		//	               PMU MH       Drive MH        Comp MH        Vernier MH
		//	           =============  =============   =============   =============
		//             NO_CONNECTION  NO_CONNECTION   NO_CONNECTION   NO_CONNECTION
	    //             DUT_OUTPUT     DVH_DAC         CMPH_DAC        DRVH_DAC
	    //             FV_DAC         DVL_DAC         CMPL_DAC        DRVL_DAC
	    //             MI_OUTPUT      VTT_DAC         CMP_INT_VDD_ANA IOEH_DAC
	    //             VCL_DAC        DRV_INT_VDD_ANA CMP_INT_VCC     IOEL_DAC
	    //             VCH_DAC        DRV_INT_VCC                     STBHA_DAC
	    //             ICMLP_DAC                                      STBHB_DAC
	    //             PMU_INT_VDD_ANA                                STBLA_DAC
	    //	           PMU_INT_VCC                                    STBLB_DAC
		//	                                                          DRVH_SPAN_DAC
	    //                                                            DRVL_SPAN_DAC
	    //                                                            IOEH_SPAN_DAC
	    //                                                            IOEL_SPAN_DAC
	    //                                                            STBHA_SPAN_DAC
	    //                                                            STBHB_SPAN_DAC
	    //                                                            STBLA_SPAN_DAC
	    //                                                            STBLB_SPAN_DAC
	    //                                                            INT_VDD_ANA_VERN
        //
        //
		//	               PMU ML       Drive ML        Comp ML        Vernier ML
		//	           =============  =============   =============   =============
		//             NO_CONNECTION  NO_CONNECTION   NO_CONNECTION   NO_CONNECTION
	    //             PMU_DGS        DRV_INT_GND     CMP_INT_GND     VERN_INT_GND
	    //             PMU_INT_GND    DRV_INT_VEE     CMP_INT_VEE
	    //             PMU_INT_VEE
		//****************************************************************************
		static bool selectAdcMeasTarget(const utl_IPinML &pins, AdcConnectGroup MhGroup, int MhSelect,
                                                                AdcConnectGroup MlGroup, int MlSelect);


		//*****************************************************************************
		// Connect driver to DUT output
		// driver_type = 0    ==> DRVH
		//             = 1    ==> DRVL
		//             = 2    ==> VTT
		//             = 9    ==> Disconnect driver
		// do_spear    = true ==> Trigger all FPGA settings copied to Spear
		//               false==> Keep the FPGA setiings off the Spear
		//*****************************************************************************
		static bool connectDriverToDut(const utl_IPinML &pins, int driver_type, bool do_spear = true);


		//*****************************************************************************
		// Copy the ppmu settings and/or driver settings to Spear
		//*****************************************************************************
		static bool doDutConnect(const utl_IPinML &pins, bool ppmu, bool driver, bool on);


		//*****************************************************************************
		// Enable/Disable DUT_CONNECT safe mode
		//*****************************************************************************
		static bool setSafeMode(const utl_IPinML &pins, bool on);
	
		//*****************************************************************************
		//* Turn on/off the force driver
		//*****************************************************************************
		static bool setForceDriverOn(const utl_IPinML &pins, bool enable);


		//*****************************************************************************
		//
		//*****************************************************************************
		static bool powerOnPmu(const utl_IPinML &pins, bool on);

		//*****************************************************************************
		//  Power on driver for normal operation
		//  mode = 1  ==> High speed
		//         2  ==> Super speed
		//         0  ==> High voltage
		//*****************************************************************************
		static bool powerOnDriver(const utl_IPinML &pins, bool on, int mode);

		//*****************************************************************************
		// field  0x01 VTT
		//        0x02 Drive Low
		//        0x04 Drive High
		//        0x08 Comp Low
		//        0x10 Comp High
		//        0x20 Force Voltage
		//        0x40 Comp Current
		//*****************************************************************************
		static bool powerOnDac(const utl_IPinML &pins, bool on, unsigned int field);

		//*****************************************************************************
		//  Connect PPMU output to DUT
		//  connect = true   ==> connect, normal loop
		//            false  ==> disconnect, tight loop
		// do_spear = true   ==> Trigger all FPGA settings copied to the Spear
		//            false  ==> Keep the FPGA setiings off the Spear
		//*****************************************************************************
		static bool connectPmuToDut(const utl_IPinML &pins, bool connect, bool do_spear = true);

		//************************************************************
		//************************************************************
		static bool setIRange(const utl_IPinML& iPins, int range);

		//************************************************************************
		//
		//************************************************************************
		static bool initDacCtrl(const utl_IPinML& iPins, unsigned val);

		//************************************************************************
		//
		//************************************************************************
		static bool tempTouchDacCtrl(const utl_IPinML& iPins, unsigned val);

		//*****************************************************************************
		//  Turn on remote snese mode
		//*****************************************************************************
		static bool setRemoteSense(const utl_IPinML &pins, bool on);


		//*****************************************************************************
		// Check level/ADC busy status
		//*****************************************************************************
		static bool checkLevAdcBusy( const utl_IPinML &ipins);

		//*****************************************************************************
		// Set TSet value for Drive, IOEnable and Strobe
		// Type = 0 ==> Drive
		//      = 1 ==> IOEnable
		//      = 2 ==> Strobe
		//*****************************************************************************
		static bool setTSetVal(const utl_IPinML &pins, int type, int tset_number, int value);

		static bool setPpmuComp(const utl_IPinML &pins, bool on, bool use_50mA);

		//*****************************************************************************
		//  Setup DRV_ROUT register
		//
		//*****************************************************************************
		static bool setupRout(const utl_IPinML &pins, unsigned int source, unsigned int sink);

		//*****************************************************************************
		// Set RO_SRCSINK of register ANA_MISC
		//*****************************************************************************
		static bool setROutPortion(const utl_IPinML &pins, unsigned int value);

		//*****************************************************************************
		// Set ROUT_CAL register
		//*****************************************************************************
		static bool setROutCal(const utl_IPinML &pins, UTL::UnsignedS1D hs_val, UTL::UnsignedS1D hv_val);

		//*****************************************************************************
		// Enable Voltage Clamp
		//*****************************************************************************
		static bool enableVClamp(const utl_IPinML &pins, bool enable);

		//*****************************************************************************
		// Setup RLOAD cal environments
		// Program register CMP_CFG and PMU_FI_VCL/PMU_FI_VCH
		//*****************************************************************************
		static bool setRLoadCal(const utl_IPinML &pins, unsigned value, bool vch);

		//*****************************************************************************
		// Setup I Clamp Level (ICL) in register PMU_FV_ICLMP
		//*****************************************************************************
		static bool setupIClampLevel(const utl_IPinML &pins, unsigned value);

		//*****************************************************************************
		// Init register TGFMT
		//*****************************************************************************
		static bool initTGFMT(const utl_IPinML &pins);

		enum CalSections
		{
			ALL_CALS = 0,
			VIH_CALS,
			VIL_CALS,
			VTT_CALS,
			RLOAD_CALS,
			PREROUT_CALS,
			ROUT_CALS
		};

		//*****************************************************************************
		// Filt out the pins that the boards are not testable for certain revisions
		//
		// iPins     : Input pin lusts
		// types     : The possible fiters we may have so far are
		//             (1) Low current ck/cal/vrf for Beta Spear
		//             (2) Timing cal 
		// new_pinml : The output pin lists after filter is applied.
		//*****************************************************************************
		enum FiltTypes
		{
			NONE = 0,
			LOW_CURRENT_FOR_BETA_SPEAR
		};

		static void FiltBoardUnderTest(const utl_IPinML &iPins, FiltTypes types, UTL::PinML &new_pinml);


#if (0)
		// This function connects the PPMU / ADC block to the MP1 board cal
		// bus.  There are 7 PPMU / ADC blocks on each MP1 board.  This
		// function connects one or more of them to the board-level cal bus.
		// Open/close control is provided for the PEx_CAL_HF and PEx_CAL_HS lines;
		// the low-sense wire is always connected.
		// The following switches / relays (register names and bit fields) are
		// controlled by this method:
		//     CAL_SWITCH_CTL/BD_CHF
		//     CAL_SWITCH_CTL/BD_CHS
		//     PE_CEN_MON_CTL/CON_INT_EF_EF
		//     PE_CEN_MON_CTL/CON_INT_ES_ES
		// ARGS:
		// 	 pins
		// 	   select which PPMU and ADC(s) to connect.  There is one PPMU / ADC
		// 	   block for each 12 pins.  Multiple pins in the same block will be
		// 	   ignored.  The connection will be made for all boards (slots)
		// 	   represented in the pin list.
		//   state
		//     Per the enum definition, one of:
		//       PPMU_DISCONNECT
		//       PPMU_CONNECT
		// RETURN:
		//   true for success, false for failure.
		//   Error conditions are reported via UTL_ReportError.
		// DESIGN DOC REFERENCES:
		//   ADC Vmeas, Cal Resistor Meas, (5.1, 5.3)
		//   ADC Voltage Meas (6.1, 7.1)
		static bool connectPpmutoCalBus(const utl_IPinML &iPins, TornadoPpmuConnections state);


		// This function connects the PPMU internal Force and Sense lines (one
		// force and sense per pin) to the PE chip PPMU force sense lines (one
		// force and sense per PE chip).
		// There are 7 PPMU / ADC blocks on each MP1 board.
		// The following switches / relays (register names and bit fields) are
		// controlled by this method:
		//     PE_CH_DIAG/CON_PMU_INT_EF
		//     PE_CH_DIAG/CON_PMU_INT_ES
		// ARGS:
		// 	 pins
		// 	   select which PPMU internal bus to connect.  There are 12 PPMUs per
		// 	   PE chip, so all input pins are relevant for this method.
		//   state
		//     Per the enum definition, one of:
		//       PPMU_DISCONNECT
		//       PPMU_CONNECT
		// RETURN:
		//   true for success, false for failure.
		//   Error conditions are reported via UTL_ReportError.
		// DESIGN DOC REFERENCES:
		//   ADC Vmeas, Cal Resistor Meas, (5.1, 5.3)
		//   ADC Voltage Meas (6.1, 7.1)
		static bool connectPpmuInternaltoPpmuBus(const utl_IPinML &iPins, TornadoPpmuConnections state);

#endif
		static GX1DcvUtil *getInstance() { return 0; }; // NULL works fine

	private:
		// All methods above are static (call them without a pointer).
		// Making these private (with no implementation), causes:
		// a) Disallow constructing instances // (not even a singleton instance)
		// b) Disallow all copies.
		GX1DcvUtil();
		GX1DcvUtil(const GX1DcvUtil&);
		GX1DcvUtil & operator=(const GX1DcvUtil&);
		virtual ~GX1DcvUtil();

};
