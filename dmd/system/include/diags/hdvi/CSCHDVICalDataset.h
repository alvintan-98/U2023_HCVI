#ifndef __CSHDVICalDataset__H__
#define __CSHDVICalDataset__H__
/***************************************************************************************
 **	 _    _ _______      _______    _____      _ _ _               _   _
 **	| |  | |  __ \ \    / /_   _|  / ____|    | (_) |             | | (_)
 **	| |__| | |  | \ \  / /  | |   | |     __ _| |_| |__  _ __ __ _| |_ _  ___  _ __
 **	|  __  | |  | |\ \/ /   | |   | |    / _` | | | '_ \| '__/ _` | __| |/ _ \| '_ \
 **	| |  | | |__| | \  /   _| |_  | |___| (_| | | | |_) | | | (_| | |_| | (_) | | | |
 **	|_|  |_|_____/   \/   |_____|  \_____\__,_|_|_|_.__/|_|  \__,_|\__|_|\___/|_| |_|
 **
 **
 **	FILE:		CSHDVICalDataset.h
 **	DESCRIPTION:	Declaration of HDVI Calibration Dataset
 **	COPYRIGHTS:	(c)2007 www.salland.com
 **
 ***************************************************************************************/

/* Revision History
 *
 * May 1st 2007, DJS: Created
 * Jan 15th 2010, RGB: Changed for Write Enable bits (indicated by @@ )
 *
 * Revision: $Rev: 877 $
 * End revision history */


// general HDVI calibration definitions

enum HDVICalFactors {
	// on board ADC
	HDVI_CF_ADC_G = 0,
	HDVI_CF_ADC_O,
	HDVI_CF_ADC_M2_G,
	HDVI_CF_ADC_M2_O,
	HDVI_CF_ADC_M4_G,
	HDVI_CF_ADC_M4_O,
	HDVI_CF_ADC_M8_G,
	HDVI_CF_ADC_M8_O,

	// on board resistors
	HDVI_CF_RES_64K,
	HDVI_CF_RES_8K,
	HDVI_CF_RES_1K,
	HDVI_CF_RES_125E,
	HDVI_CF_RES_15E625,
	HDVI_CF_RES_10E,

	// additional resistor positions, used for separate 3e9 resistors
	//HDVI_CF_RES_10E_B,
	//HDVI_CF_RES_10E_C,
	//HDVI_CF_RES_10E_D,
	//HDVI_CF_RES_10E_E,
	//HDVI_CF_RES_10E_F,
	//HDVI_CF_RES_10E_G,
	//HDVI_CF_RES_10E_H,

	//HDVI_CF_RES_5E,
	//HDVI_CF_RES_2E5,
	//HDVI_CF_RES_1E25,
	HDVI_CF_RES_SHORT, // resistange of the short-switch


	// on board PAS
	HDVI_CF_PAS_G,
	HDVI_CF_PAS_O,
	// Ref dac bits calfactors
	HDVI_CF_RTDAC_BIT15,
	HDVI_CF_RTDAC_BIT14,
	HDVI_CF_RTDAC_BIT13,
	HDVI_CF_RTDAC_BIT12,
	HDVI_CF_RTDAC_BIT11,
	// ref dac segment calfactors.
	HDVI_CF_RTDAC_GAIN_S1_VR1_O,
	HDVI_CF_RTDAC_GAIN_S2_VR1_O,
	HDVI_CF_RTDAC_GAIN_S3_VR1_O,
	HDVI_CF_RTDAC_GAIN_S4_VR1_O,
	HDVI_CF_RTDAC_GAIN_S1_VR1_G,
	HDVI_CF_RTDAC_GAIN_S2_VR1_G,
	HDVI_CF_RTDAC_GAIN_S3_VR1_G,
	HDVI_CF_RTDAC_GAIN_S4_VR1_G,
	HDVI_CF_RTDAC_OFFSET_S1_VR1_O,
	HDVI_CF_RTDAC_OFFSET_S2_VR1_O,
	HDVI_CF_RTDAC_OFFSET_S3_VR1_O,
	HDVI_CF_RTDAC_OFFSET_S4_VR1_O,
	HDVI_CF_RTDAC_OFFSET_S1_VR1_G,
	HDVI_CF_RTDAC_OFFSET_S2_VR1_G,
	HDVI_CF_RTDAC_OFFSET_S3_VR1_G,
	HDVI_CF_RTDAC_OFFSET_S4_VR1_G,

	// static dac bits calfactors.
	HDVI_CF_STATICDAC_BIT15,
	HDVI_CF_STATICDAC_BIT14,
	HDVI_CF_STATICDAC_BIT13,
	HDVI_CF_STATICDAC_BIT12,
	HDVI_CF_STATICDAC_BIT11,
	// static dac segment calfactors.
	HDVI_CF_STATICDAC_GAIN_S1_VR1_O,
	HDVI_CF_STATICDAC_GAIN_S2_VR1_O,
	HDVI_CF_STATICDAC_GAIN_S3_VR1_O,
	HDVI_CF_STATICDAC_GAIN_S4_VR1_O,
	HDVI_CF_STATICDAC_GAIN_S1_VR1_G,
	HDVI_CF_STATICDAC_GAIN_S2_VR1_G,
	HDVI_CF_STATICDAC_GAIN_S3_VR1_G,
	HDVI_CF_STATICDAC_GAIN_S4_VR1_G,
	HDVI_CF_STATICDAC_OFFSET_S1_VR1_O,
	HDVI_CF_STATICDAC_OFFSET_S2_VR1_O,
	HDVI_CF_STATICDAC_OFFSET_S3_VR1_O,
	HDVI_CF_STATICDAC_OFFSET_S4_VR1_O,
	HDVI_CF_STATICDAC_OFFSET_S1_VR1_G,
	HDVI_CF_STATICDAC_OFFSET_S2_VR1_G,
	HDVI_CF_STATICDAC_OFFSET_S3_VR1_G,
	HDVI_CF_STATICDAC_OFFSET_S4_VR1_G,
	// FV factors
	HDVI_CF_FV_VR0_G,
	HDVI_CF_FV_VR0_O,
	HDVI_CF_FV_VR1_G,
	HDVI_CF_FV_VR1_O,
	HDVI_CF_FV_VR2_G,
	HDVI_CF_FV_VR2_O,
	HDVI_CF_FV_VR3_G,
	HDVI_CF_FV_VR3_O,

	HDVI_CF_MV_VR0_G,
	HDVI_CF_MV_VR0_O,
	HDVI_CF_MV_VR1_G,
	HDVI_CF_MV_VR1_O,
	HDVI_CF_MV_VR2_G,
	HDVI_CF_MV_VR2_O,
	HDVI_CF_MV_VR3_G,
	HDVI_CF_MV_VR3_O,

	// MV differential

	HDVI_CF_MV_VR0_DIFF_G,
	HDVI_CF_MV_VR0_DIFF_O,
	HDVI_CF_MV_VR1_DIFF_G,
	HDVI_CF_MV_VR1_DIFF_O,
	HDVI_CF_MV_VR2_DIFF_G,
	HDVI_CF_MV_VR2_DIFF_O,
	HDVI_CF_MV_VR3_DIFF_G,
	HDVI_CF_MV_VR3_DIFF_O,

	// new factors for diagnostics output (used for RT-DAC correction)

	HDVI_CF_DIAG_MUL1_G,
	HDVI_CF_DIAG_MUL1_O,
	HDVI_CF_DIAG_MUL2_G,
	HDVI_CF_DIAG_MUL2_O,
	HDVI_CF_DIAG_MUL4_G,
	HDVI_CF_DIAG_MUL4_O,
	HDVI_CF_DIAG_MUL8_G,
	HDVI_CF_DIAG_MUL8_O,

	HDVI_CF_DACCOR_MUL, // multiplier factor *4 used for DAC Cal correction n firmware
	HDVI_CF_GAPOFFSET,  // offset shift used to prevent running into the dac offset gap

	// Vclamps
	HDVI_CF_VCL_VR0_G,
	HDVI_CF_VCL_VR0_O,
	HDVI_CF_VCL_VR1_G,
	HDVI_CF_VCL_VR1_O,
	HDVI_CF_VCL_VR2_G,
	HDVI_CF_VCL_VR2_O,
	HDVI_CF_VCL_VR3_G,
	HDVI_CF_VCL_VR3_O,

	HDVI_CF_VCH_VR0_G,
	HDVI_CF_VCH_VR0_O,
	HDVI_CF_VCH_VR1_G,
	HDVI_CF_VCH_VR1_O,
	HDVI_CF_VCH_VR2_G,
	HDVI_CF_VCH_VR2_O,
	HDVI_CF_VCH_VR3_G,
	HDVI_CF_VCH_VR3_O,

	// Cmrr

	HDVI_CF_CMRR_IR0,
	HDVI_CF_CMRR_IR1,
	HDVI_CF_CMRR_IR2,
	HDVI_CF_CMRR_IR3,
	HDVI_CF_CMRR_IR4,
	HDVI_CF_CMRR_IR5,

	/* 2nd set of FI calfactors for low segment */

	HDVI_CF_FI_IR0_G,
	HDVI_CF_FI_IR0_O,
	HDVI_CF_FI_IR1_G,
	HDVI_CF_FI_IR1_O,
	HDVI_CF_FI_IR2_G,
	HDVI_CF_FI_IR2_O,
	HDVI_CF_FI_IR3_G,
	HDVI_CF_FI_IR3_O,
	HDVI_CF_FI_IR4_G,
	HDVI_CF_FI_IR4_O,
	HDVI_CF_FI_IR5_G,
	HDVI_CF_FI_IR5_O,

	/* 2nd set of FI calfactors for high segment */

	HDVI_CF_FI_IR0_G_HI,
	HDVI_CF_FI_IR0_O_HI,
	HDVI_CF_FI_IR1_G_HI,
	HDVI_CF_FI_IR1_O_HI,
	HDVI_CF_FI_IR2_G_HI,
	HDVI_CF_FI_IR2_O_HI,
	HDVI_CF_FI_IR3_G_HI,
	HDVI_CF_FI_IR3_O_HI,
	HDVI_CF_FI_IR4_G_HI,
	HDVI_CF_FI_IR4_O_HI,
	HDVI_CF_FI_IR5_G_HI,
	HDVI_CF_FI_IR5_O_HI,

	// Current clamp factors

	HDVI_CF_ICSRC_IR0_G,
	HDVI_CF_ICSRC_IR0_O,
	HDVI_CF_ICSRC_IR1_G,
	HDVI_CF_ICSRC_IR1_O,
	HDVI_CF_ICSRC_IR2_G,
	HDVI_CF_ICSRC_IR2_O,
	HDVI_CF_ICSRC_IR3_G,
	HDVI_CF_ICSRC_IR3_O,
	HDVI_CF_ICSRC_IR4_G,
	HDVI_CF_ICSRC_IR4_O,
	HDVI_CF_ICSRC_IR5_G,
	HDVI_CF_ICSRC_IR5_O,

	HDVI_CF_ICSNK_IR0_G,
	HDVI_CF_ICSNK_IR0_O,
	HDVI_CF_ICSNK_IR1_G,
	HDVI_CF_ICSNK_IR1_O,
	HDVI_CF_ICSNK_IR2_G,
	HDVI_CF_ICSNK_IR2_O,
	HDVI_CF_ICSNK_IR3_G,
	HDVI_CF_ICSNK_IR3_O,
	HDVI_CF_ICSNK_IR4_G,
	HDVI_CF_ICSNK_IR4_O,
	HDVI_CF_ICSNK_IR5_G,
	HDVI_CF_ICSNK_IR5_O,

	/* 1st set of MI calfactors for low segment */

	HDVI_CF_MI_IR0_G,
	HDVI_CF_MI_IR0_O,
	HDVI_CF_MI_IR1_G,
	HDVI_CF_MI_IR1_O,
	HDVI_CF_MI_IR2_G,
	HDVI_CF_MI_IR2_O,
	HDVI_CF_MI_IR3_G,
	HDVI_CF_MI_IR3_O,
	HDVI_CF_MI_IR4_G,
	HDVI_CF_MI_IR4_O,
	HDVI_CF_MI_IR5_G,
	HDVI_CF_MI_IR5_O,

	/* 2nd set of MI calfactors for high segment */

	HDVI_CF_MI_IR0_G_HI,
	HDVI_CF_MI_IR0_O_HI,
	HDVI_CF_MI_IR1_G_HI,
	HDVI_CF_MI_IR1_O_HI,
	HDVI_CF_MI_IR2_G_HI,
	HDVI_CF_MI_IR2_O_HI,
	HDVI_CF_MI_IR3_G_HI,
	HDVI_CF_MI_IR3_O_HI,
	HDVI_CF_MI_IR4_G_HI,
	HDVI_CF_MI_IR4_O_HI,
	HDVI_CF_MI_IR5_G_HI,
	HDVI_CF_MI_IR5_O_HI,

	HDVI_CF_MI_OS_IR0_O,	// MI-os calibeation correction.
	HDVI_CF_MI_OS_IR1_O,
	HDVI_CF_MI_OS_IR2_O,
	HDVI_CF_MI_OS_IR3_O,
	HDVI_CF_MI_OS_IR4_O,
	HDVI_CF_MI_OS_IR5_O,

	HDVI_CF_FI_CALTEMP_IR3, // temperature logging.
	HDVI_CF_FI_CALTEMP_IR4,
	HDVI_CF_FI_CALTEMP_IR5,
	HDVI_CF_FV_CALTEMP_VR0,
	HDVI_CF_FV_CALTEMP_VR1,
	HDVI_CF_FV_CALTEMP_VR2,
	HDVI_CF_PAS_CALTEMP_R1,
	HDVI_CF_PAS_CALTEMP_R2,

	HDVI_CF_JUP_PAS_R1_G,  // gain and offset of pas though jupiter
	HDVI_CF_JUP_PAS_R1_O,
	HDVI_CF_JUP_PAS_R2_G,  // gain and offset of pas though jupiter
	HDVI_CF_JUP_PAS_R2_O,

	HDVI_CF_PAS_R1_GC,      // PAS Range 1 Gain Goarse
	HDVI_CF_PAS_R1_GF,      // PAS Range 1 Gain Fine
	HDVI_CF_PAS_R1_OC,      // PAS Range 1 Offset Goarse
	HDVI_CF_PAS_R1_OF,      // PAS Range 1 Offset Fine
	HDVI_CF_PAS_R2_GC,      // PAS Range 2 Gain Goarse
	HDVI_CF_PAS_R2_GF,      // PAS Range 2 Gain Fine
	HDVI_CF_PAS_R2_OC,      // PAS Range 2 Offset Goarse
	HDVI_CF_PAS_R2_OF,      // PAS Range 2 Offset Fine
} ;

enum HDVIDACCALTYPE
{	HDVI_DAC_CAL_GAIN_VR0	= 0,
	HDVI_DAC_CAL_GAIN_VR1	= HDVI_DAC_CAL_GAIN_VR0 + 1,
	HDVI_DAC_CAL_GAIN_VR2	= HDVI_DAC_CAL_GAIN_VR1 + 1,
	HDVI_DAC_CAL_GAIN_VR3	= HDVI_DAC_CAL_GAIN_VR2 + 1,
	HDVI_DAC_CAL_GAIN_I	= HDVI_DAC_CAL_GAIN_VR3 + 1,
	HDVI_DAC_CAL_OFFSET_VR0	= HDVI_DAC_CAL_GAIN_I + 1,
	HDVI_DAC_CAL_OFFSET_VR1	= HDVI_DAC_CAL_OFFSET_VR0 + 1,
	HDVI_DAC_CAL_OFFSET_VR2	= HDVI_DAC_CAL_OFFSET_VR1 + 1,
	HDVI_DAC_CAL_OFFSET_VR3	= HDVI_DAC_CAL_OFFSET_VR2 + 1,
	HDVI_DAC_CAL_OFFSET_I	= HDVI_DAC_CAL_OFFSET_VR3 + 1,
	HDVI_DAC_CAL_GAIN_VR0_GAP	= HDVI_DAC_CAL_OFFSET_I + 1,
	HDVI_DAC_CAL_GAIN_VR1_GAP	= HDVI_DAC_CAL_GAIN_VR0_GAP + 1,
	HDVI_DAC_CAL_GAIN_VR2_GAP	= HDVI_DAC_CAL_GAIN_VR1_GAP + 1,
	HDVI_DAC_CAL_GAIN_VR3_GAP	= HDVI_DAC_CAL_GAIN_VR2_GAP + 1,
	HDVI_DAC_CAL_GAIN_I_GAP	= HDVI_DAC_CAL_GAIN_VR3_GAP + 1,
	HDVI_DAC_CAL_OFFSET_VR0_GAP	= HDVI_DAC_CAL_GAIN_I_GAP + 1,
	HDVI_DAC_CAL_OFFSET_VR1_GAP	= HDVI_DAC_CAL_OFFSET_VR0_GAP + 1,
	HDVI_DAC_CAL_OFFSET_VR2_GAP	= HDVI_DAC_CAL_OFFSET_VR1_GAP + 1,
	HDVI_DAC_CAL_OFFSET_VR3_GAP	= HDVI_DAC_CAL_OFFSET_VR2_GAP + 1,
	HDVI_DAC_CAL_OFFSET_I_GAP	= HDVI_DAC_CAL_OFFSET_VR3_GAP + 1
};

enum HDVICalAdditionalData
{
	// calibration timestamps
	HDVI_CAL_TIMESTAMP = 0,
	HDVI_CALIBRATOR_TIMESTAMP,
	HDVI_CALIBRATION_ERROR
} ;


#define HDVI_MAX_CALFACTORS HDVI_CF_PAS_R2_OF+1
#define HDVI_NUM_CHANNELS 72
#define HDVI_MAX_ADDITIONALDATA 3
#define HDVI_CHANNELCALSIZE 0x300

enum HDVICalErrorFlags	// bitwise defined.
{
	HDVI_NO_CAL_ERROR = 0,
	HDVI_ADC_CAL_ERROR = 1,
	HDVI_RESISTOR_CAL_ERROR=2,
	HDVI_PAS_CAL_ERROR=4,
	HDVI_DAC_BITS_CAL_ERROR = 8,
	HDVI_DAC_SEGMENTS_CAL_ERROR = 16,
	HDVI_FV_CAL_ERROR = 32,
	HDVI_MV_CAL_ERROR = 64,
	HDVI_FI_CAL_ERROR = 128,
	HDVI_MI_CAL_ERROR = 256
	// = 512,
	// = 1024,
	// = 2048,
	// = 4096,
	// = 8192,
	// = 16384,
	// = 32768
} ;

enum JupiterIRanges {
	IR0 = 0,	// 15.625 uA
	IR1 = 1,	// 125 uA
	IR2 = 2,	// 1 mA
	IR3 = 3,	// 8 mA
	IR4 = 4,	// 64 mA
	IR5 = 5		// 512 mA
} ;

enum JupiterVRanges {
	VR0 = 0,	// 4V range, goes from -1.875 to 2.215 V -> -1.8 .. +1.8
	VR1 = 1,	// 8V range, goes from -3.75 to 4.25 V -> HDVI -3.6 to +3.6
	VR2 = 2,	// 16V range, goes from -7.5 to 8.5 V -> HDVI -7.0 to +7.0
	VR3 = 3,	// 32V range, goes from -15 to 17 V
	VIR = 4		// current range = -1..1V
} ;

enum PASVRanges {
	PAS_VR0 = 0,	// 3.0V
	PAS_VR1 = 1,	// 6.0V
} ;

enum DacBits {
	DAC_D11_CAL = 11,
	DAC_D12_CAL = 12,
	DAC_D13_CAL = 13,
	DAC_D14_CAL = 14,
	DAC_D15_CAL = 15
};

enum PasCalFactor {
	OFFSETCOARSE = 0,
	OFFSETFINE = 1,
	GAINCOARSE = 2,
	GAINFINE = 3
};

// addresses definition Common registers

#define REG_IC_STATUS_OLD 		0x800000+(0x10)	// shows if the ADC is busy or not.
#define REG_IC_STATUS 			0x800000+(0x14)	// shows if the ADC is busy or not.
#define REG_CAL_BUS 			0x800000+(0x20)	// connections between Calbus and HDVI
#define REG_CAL_LOCAL 			0x800000+(0x24)	// local cal circuit connections
#define REG_MEM_BANK_SELECT		0x800000+(0x08)	// Memory Bank Select

// addresses definition DPS registers
#define REG_VCLAMPS				0x801000+(0x00*4)	// Voltage Clamps
#define REG_MEAS_UNIT			0x801000+(0x01*4)	// Measurement Unit (o.a. Capacitors on forceA)
#define REG_CMRR_ADJ			0x801000+(0x02*4)	// CMRR adjust and MI_Offset feedback adjust
#define REG_FORCING_VOLTAGE		0x801000+(0x03*4)	// Forcing Voltage Control
#define REG_FEEDBACK_CONTROL	0x801000+(0x04*4)	// Feedback control into jupiter.
#define REG_MODE_CONTROL		0x801000+(0x05*4)	// Mode control / Chip enable
#define REG_FORCE_SENSE_CONN	0x801000+(0x06*4)	// Force and Sense connections into Jupiter
#define REG_SLEW_RATE			0x801000+(0x07*4)	// Slew Rate Control
#define REG_CAL_STDAC_U 		0x801000+(0x08*4)	// static dac upper bits
#define REG_CAL_STDAC_M 		0x801000+(0x09*4)	// static dac middle bits

#define REG_KELVIN_ALM_CLAMPS	0x801000+(0x0A*4)	// Kelvin Alarm Clamps
#define REG_TEMP_ALM			0x801000+(0x0B*4)	// Temperature Alarms
#define REG_ALARM_CONTROL		0x801000+(0x0C*4)	// Alarm Control
#define REG_EXT_DAC_GAIN		0x801000+(0x0D*4)	// External DAC gain reg
#define REG_LAST_OFFSET			0x801000+(0x0E*4)	// Last used ADC offset
#define REG_LAST_GAIN			0x801000+(0x0F*4)	// Last used ADC gain
#define REG_RTDAC_RANGE_SELECT	0x801000+(0x10*4)	// RTDAC Range Selection
#define REG_RTDAC_CONTROL		0x801000+(0x13*4)	// Real time DAC control

#define REG_LEVEL_FV 			0x801000+(0x16*4)	// FV level
#define REG_LEVEL_FI 			0x801000+(0x17*4)	// FI level
#define REG_LEVEL_ICSRC			0x801000+(0x18*4)	// Iclamps source value
#define REG_LEVEL_ICSNK			0x801000+(0x19*4)	// Iclamps sink value
#define REG_LEVEL_VCSRC			0x801000+(0x1A*4)	// Vclamps source value
#define REG_LEVEL_VCSNK			0x801000+(0x1B*4)	// Vclamps sink value

#define REG_CAL_RTDAC_U 		0x801000+(0x1C*4)	// upper bits
#define REG_CAL_RTDAC_M 		0x801000+(0x1D*4)	// middle bits
#define REG_OFFSET_FV 			0x801000+(0x20*4)	// FV offset
#define REG_GAIN_FV 			0x801000+(0x21*4)	// FV gain
#define REG_OFFSET_FI 			0x801000+(0x22*4)	// FI offset
#define REG_GAIN_FI 			0x801000+(0x23*4)	// FI gain
#define REG_OFFSET_ICSRC		0x801000+(0x24*4)	// Iclamps source offset
#define REG_GAIN_ICSRC 			0x801000+(0x25*4)	// Iclamps source gain
#define REG_OFFSET_ICSNK 		0x801000+(0x26*4)	// Iclamps sink offset
#define REG_GAIN_ICSNK 			0x801000+(0x27*4)	// Iclamps sink gain
#define REG_OFFSET_VCHI 		0x801000+(0x28*4)	// Vclamps hi offset
#define REG_GAIN_VCHI 			0x801000+(0x29*4)	// Vclamps hi gain
#define REG_OFFSET_VCLO 		0x801000+(0x2a*4)	// Vclamps lo offset
#define REG_GAIN_VCLO 			0x801000+(0x2b*4)	// Vclamps lo gain


#define REG_TEST_CTRL			0x801000+(0x32*4)	// Start ADC Measurement
#define REG_TEST_COMMAND		0x801000+(0x33*4)	// Test Command Register (oa U5JP)
#define REG_ADC_RESULT_LOW		0x801000+(0x34*4)
#define REG_ADC_RESULT_HIGH		0x801000+(0x35*4)

#define REG_MEAS_CONFIG			0x801000+(0x54*4)	// @@

#define REG_LATCHED_ALARMS		0x801000+(0x40*4)	// latched alarms
#define REG_JUPITER_TEMPERATURE	0x801000+(0x41*4)	// jupiter temperature

#define REG_TEMP_CORRECTED_GAIN	0x801000+(0x50*4)	// temperature corrected jupiter PAS GAIN
#define REG_TEMP_CALIBRATION	0x801000+(0x51*4)	// temperature during calibration

#define REG_TEMP_ALARM_CTRL		0x801000+(0x55*4)	// enable/disable temperature compensation and alarms

#define REG_DAC_CAL_CONTROL		0x801000+(0x47*4)	// Enable or disable the FPGA DAC correction control system

#define REG_PAS_CAL_TABLE		0x802000+(0x140*4)	// Start cal table of the pas in memory


#define HDVI_CDAC_D11__MASK		0x7
#define HDVI_CDAC_D11__SHIFT	0x19
#define HDVI_CDAC_D11_WE		0x4

#define HDVI_CDAC_D12__MASK		0xF
#define HDVI_CDAC_D12__SHIFT	0x15
#define HDVI_CDAC_D12_WE		0x8

#define HDVI_CDAC_D13__MASK		0x1F
#define HDVI_CDAC_D13__SHIFT	0x10
#define HDVI_CDAC_D13_WE		0x10

#define HDVI_CDAC_D14__MASK		0x3F
#define HDVI_CDAC_D14__SHIFT	0x7
#define HDVI_CDAC_D14_WE		0x20

#define HDVI_CDAC_D15__MASK		0x7f
#define HDVI_CDAC_D15__SHIFT	0x0
#define HDVI_CDAC_D15_WE		0x40

// calfile definition.

#define CALDATAFILENAME "HDVICalDataSet"
#define CALDATAFILEEXT ".csv"
#define CALDATADUMPEXT ".bin"
#define CALDATAFILEPATH "/vobs/dmd/system/sys/"

// end of general definitions

/**
  * 	\brief	Class for holding the dataset of one HDVI board.
  *
  *	This class holds the whole dataset for one complete HDVI board.
  *	The class knows from itself how to load and save its data.
  */
class HDVICalDataset // dataset for calibration.
{
public:
// Construction/destruction
	HDVICalDataset() {}
	~HDVICalDataset() {}

	bool SaveData(char * pChFileName);
	bool LoadData(char * pChFileName);
	bool GetCalValue(int iChannel, HDVICalFactors eCalFactorType, double &dValue);
	bool SetCalValue(int iChannel, HDVICalFactors eCalFactorType,  double dValue);
	bool SetAdditionalCalData(int CalFactor, int iChannel, signed int dValue);
private:
	// data space for calibration factors
	double cal_factors[HDVI_NUM_CHANNELS][HDVI_MAX_CALFACTORS];
	signed int additional_caldata[HDVI_NUM_CHANNELS][HDVI_MAX_ADDITIONALDATA];

};

#endif //      __CSHDVICalDataset__H__


