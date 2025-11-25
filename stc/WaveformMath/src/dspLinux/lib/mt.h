/* %I% %E% %U%  $Author: daver $ */

#ifndef MT_H_INCLUDED
#define MT_H_INCLUDED


/*-----------------------------------------------------------------------------
 * Copyright (c) 1990,1991 Tektronix, Inc. All rights reserved
 *-----------------------------------------------------------------------------
*/

/****************************************************************
*****************************************************************
**                                                             **
** THIS PROGRAM IS THE PROPERTY OF TEKTRONIX, INC.  OR OTHERS  **
** FROM WHOM TEKTRONIX HAS OBTAINED A LICENSING RIGHT, AND IS  **
** FURNISHED PURSUANT TO A WRITTEN LICENSE AGREEMENT.  IT MAY  **
** NOT BE USED,  COPIED OR OTHERWISE REPRODUCED EXCEPT IN      **
** ACCORDANCE WITH THE TERMS AND CONDITIONS OF THAT AGREEMENT. **
**                                                             **
** COPYRIGHT (C) TEKTRONIX, INC. 1990, 1991                    **
**                                                             **
** ALL RIGHTS RESERVED                                         **
**                                                             **
*****************************************************************
****************************************************************/





/* define actual delay min and max value, these are the hardware min
 * and max because superclock_skew() allows a negative delay.
 */
#define SUPCLK_MIN_CYCLE_DELAY  3.0e-9
#define SUPCLK_MAX_CYCLE_DELAY  1.0465299375e-3

/* intersegment analog support module board register definitions */

#define		IS_RESET				0x7C35

#define 	IS_TRIGGER_SELECT_1			0x7C00
#define 	IS_TRIGGER_SELECT_2			0x7C01
#define 	IS_TRIGGER_SELECT_3			0x7C02
#define 	IS_TRIGGER_SELECT_4			0x7C03
#define 	IS_TRIGGER_SELECT_5			0x7C04
#define 	IS_TRIGGER_SELECT_6			0x7C05
#define 	IS_TRIGGER_SELECT_7			0x7C06
#define 	IS_TRIGGER_SELECT_8			0x7C07

#define 	IS_FLAG_MASK1_LO			0x7C10
#define 	IS_FLAG_MASK1_HI			0x7C11

#define 	IS_FLAG_MASK2_LO			0x7C12
#define 	IS_FLAG_MASK2_HI			0x7C13

#define 	IS_FLAG_MASK3_LO			0x7C14
#define 	IS_FLAG_MASK3_HI			0x7C15

#define 	IS_FLAG_MASK4_LO			0x7C16
#define 	IS_FLAG_MASK4_HI			0x7C17

#define 	IS_GEN_BACKPLANE_TRIG_DIAG		0x7C20

#define 	IS_BACKPLANE_TRIG_STATUS		0x7C21
#define		IS_BACKPLANE_TRIG_LATCH			0x7C36

#define 	IS_GEN_TRIG_IN_DIAG			0x7C22

#define 	IS_FLAG_STATUS_LO			0x7C23

#define 	IS_FLAG_STATUS_HI			0x7C24

#define 	IS_AUX_FLAG_POLARITY			0x7C30
#define 	IS_AUX_TRIGGER_POLARITY			0x7C31

#define 	IS_SYNC_CLOCK_1				0x7C32
#define 	IS_SYNC_CLOCK_2				0x7C33
#define 	IS_SYNC_CLOCK_3				0x7C34



/* trigger, flag, instrument status, and clock definitions */
#define 	IS_ALL_MASK				0x00FFFFFF

#define 	SUPPORT_MODULE1				0x00000001
#define 	SUPPORT_MODULE2				0x00000002
#define 	SUPPORT_MODULE3				0x00000004
#define 	SUPPORT_MODULE4				0x00000008
#define 	SUPPORT_MODULE5				0x00000010
#define 	SUPPORT_MODULE6				0x00000020
#define 	SUPPORT_MODULE7				0x00000040
#define 	SUPPORT_MODULE8				0x00000080
#define 	SUPPORT_MODULE9				0x00000100
#define 	SUPPORT_MODULE10			0x00000200
#define 	SUPPORT_MODULE11			0x00000400
#define 	SUPPORT_MODULE12			0x00000800
#define 	SUPPORT_MODULE13			0x00001000
#define 	SUPPORT_MODULE14			0x00002000
#define 	SUPPORT_MODULE15			0x00004000
#define 	SUPPORT_MODULE16			0x00008000
#define 	AUX_INSTR1				0x00010000
#define 	AUX_INSTR2				0x00020000
#define 	AUX_INSTR3				0x00040000
#define 	AUX_INSTR4				0x00080000
#define 	AUX_INSTR5				0x00100000
#define 	AUX_INSTR6				0x00200000
#define 	AUX_INSTR7				0x00400000

/* UPIN's and AUX pins do not have cal data associated with them
 * This mode will flag the lower functions not to add in the
 * calibration data in these identified area's.
 */
#define 	SKEW_MODE_NO_CAL			0x00800000

/* superclock deskew trigger source and trigger destination defintions */
#define 	DEFAULT_SKEW_MODE	    0x00000000

/* superclock deskew trigger definitions. put into mt.h file */
#define 	INSTR_FLAG1				0x01000000
#define 	INSTR_FLAG2				0x02000000
#define 	INSTR_FLAG3				0x04000000
#define 	INSTR_FLAG4				0x08000000

#define 	INSTR_STATUS1				0x10000000
#define 	INSTR_STATUS2				0x20000000
#define 	INSTR_STATUS3				0x40000000
#define 	INSTR_STATUS4				0x80000000

#define 	IS_USER_ACCESS				0x00800000
#define		TRIG_CLEAR				0x01000000
#define		FLAG_CLEAR				0x00000000

#define 	DIAG_TRIGGER_ENABLE			0x80000000
#define 	DIAG_TRIGGER_DISABLE			0x00000000

#define		NO_PATTERN  				0x00000000
#define		NO_QUALIFIER				0x00000000
#define		NO_TRIGGER				0x00000000
#define 	TRIGGER_LINE1				0x00000001
#define 	TRIGGER_LINE2				0x00000002
#define 	TRIGGER_LINE3				0x00000004
#define 	TRIGGER_LINE4				0x00000008
#define 	TRIGGER_LINE5				0x00000010
#define 	TRIGGER_LINE6				0x00000020
#define 	TRIGGER_LINE7				0x00000040
#define 	TRIGGER_LINE8				0x00000080

#define 	INSTR_STAT1				0x00000100
#define 	INSTR_STAT2				0x00000200
#define 	INSTR_STAT3				0x00000400
#define 	INSTR_STAT4				0x00000800
#define 	FLAG1					0x00001000
#define 	FLAG2					0x00002000
#define 	FLAG3					0x00004000
#define 	FLAG4					0x00008000

#define		PIN_TRIGGER				0x00010000
#define		FORCE_TRUE				0x00020000

#define		PULSE_SIGNAL				0x01
#define		LEVEL_SIGNAL				0x02

#define 	CLOCK1					0x01
#define 	CLOCK2					0x02
#define 	CLOCK3					0x04

#define 	IS_1_25MHZ				0x03
#define  	IS_2_5MHZ				0x02
#define    	IS_5MHZ					0x01
#define	  	IS_10MHZ				0x00

#define		AUX_TRIG1_POL				0x0001
#define		AUX_TRIG2_POL				0x0002
#define		AUX_TRIG3_POL				0x0004
#define		AUX_TRIG4_POL				0x0008
#define		AUX_TRIG5_POL				0x0010
#define		AUX_TRIG6_POL				0x0020
#define		AUX_TRIG7_POL				0x0040
#define		IS_USER_ACCESS_TRIG_POL			0x0080
#define		AUX_FLAG1_POL				0x0001
#define		AUX_FLAG2_POL				0x0002
#define		AUX_FLAG3_POL				0x0004
#define		AUX_FLAG4_POL				0x0008
#define		AUX_FLAG5_POL				0x0010
#define		AUX_FLAG6_POL				0x0020
#define		AUX_FLAG7_POL				0x0040
#define		IS_USER_ACCESS_FLAG_POL			0x0080

#define		NEG_POLARITY				0
#define		POS_POLARITY				1
struct offset_types {
    double          offset;
    unsigned char   path;
};




/* arbitrary waveform support module board register definitions */
#define		AWG_RESET_AND_STATUS			0x7C00
#define		AWG_SINGLE_STEP_PULSE			0x7C01
#define		AWG_LOAD_PACKET_PULSE			0x7C02
#define		AWG_PACKET_LOAD_CLR_PULSE		0x7C03
#define		AWG_COUNTER_RESET_PULSE			0x7C04

#define		AWG_PACKET_RAM_ADDRESS			0x7C10
#define		AWG_PACKET_AND_REPEAT_CNTR		0x7C11
#define		AWG_WAVEFORM_REPEAT_CNTR		0x7C12
#define		AWG_WAVEFORM_ADDRESS_CNTR		0x7C13

#define		AWG_MEMORY_ADDRESS_CNTR_LO		0x7C20
#define		AWG_MEMORY_ADDRESS_CNTR_HI		0x7C21
#define		AWG_SUPERCLOCK_DATA_LO			0x7C22
#define		AWG_SUPERCLOCK_DATA_HI			0x7C23
#define		AWG_SM_DAC_DATA				0x7C24

#define		AWG_CONTROL_REGISTER			0x7C30
#define		AWG_PACKET_NUMBER			0x7C31
#define		AWG_WAVEFORM_REPEAT			0x7C32
#define		AWG_COMPARE_ADDRESS_LO			0x7C33
#define		AWG_COMPARE_ADDRESS_HI			0x7C34
#define		AWG_MEMORY_ADDRESS_LO			0x7C35
#define		AWG_MEMORY_ADDRESS_HI			0x7C36
#define		AWG_ROM_SEQ_MEMORY_ACCESS		0x7C37

#define		AWG_FLAG_A_ENABLE			0x7C60
#define		AWG_FLAG_A_SELECT			0x7C61
#define		AWG_FLAG_A_PATTERN			0x7C62
#define		AWG_FLAG_B_ENABLE			0x7C63
#define		AWG_FLAG_B_SELECT			0x7C64
#define		AWG_FLAG_B_PATTERN			0x7C65
#define		AWG_INTR_AND_EOT_ENABLE			0x7C66
#define		AWG_INTR_AND_EOT_SELECT			0x7C67

#define		AWG_TRIGGER_MODE			0x7CE0
#define		AWG_TRIGGER_GATE			0x7CE1
#define		AWG_TRIGGER_SOURCE			0x7CE2
#define		AWG_QUALIFIER_SOURCE			0x7CE3
#define		AWG_ADVANCE_TRIGGER_MODE		0x7CE4
#define		AWG_ADVANCE_TRIGGER_SOURCE		0x7CE6
#define		AWG_ADVANCE_QUALIFIER_SOURCE		0x7CE7
#define		AWG_DIRECT_ACCESS_TRIGGERS		0x7CE8

#define     AWG_SKEW_DELAY                  0x7CF0
#define 	AWG_DESKEW_LOWER_WORD      		0x7CF8
#define 	AWG_DESKEW_UPPER_WORD      		0x7CF9
#define 	AWG_CYCLE_LOWER_WORD       		0x7CFA
#define 	AWG_CYCLE_UPPER_WORD       		0x7CFB
#define		AWG_LOCAL_CLOCK_RUN			0x7CFC
#define		AWG_LOCAL_CLOCK_SKEW			0x7CFD
#define		AWG_LOCAL_CLOCK_RESET			0x7CFE
#define		AWG_LOCAL_CLOCK_STOP			0x7CFF



/* awg support module trigger selection definitions */
#define		AWG_ALWAYS_FALSE			0x0000
#define		AWG_ALWAYS_TRUE				0x0000
#define		AWG_VECTOR_TRIGGER_1			0x0001
#define		AWG_VECTOR_TRIGGER_2			0x0002
#define		AWG_VECTOR_TRIGGER_3			0x0003
#define		AWG_VECTOR_TRIGGER_4			0x0004
#define		AWG_VECTOR_TRIGGER_5			0x0005
#define		AWG_VECTOR_TRIGGER_6			0x0006
#define		AWG_VECTOR_TRIGGER_7			0x0007
#define		AWG_VECTOR_TRIGGER_8			0x0008
#define		AWG_INSTRUMENT_STATUS_1			0x0009
#define		AWG_INSTRUMENT_STATUS_2			0x000A
#define		AWG_INSTRUMENT_STATUS_3			0x000B
#define		AWG_INSTRUMENT_STATUS_4			0x000C
#define		AWG_FLAG_1				0x000D
#define		AWG_FLAG_2				0x000E
#define		AWG_FLAG_3				0x000F
#define		AWG_FLAG_4				0x0010
#define		AWG_PIN_TRIGGER				0x0011
#define		AWG_PROCESSOR_TRIGGER_1			0x0012
#define		AWG_PROCESSOR_TRIGGER_2			0x0013

/* support module processor immediate instructions */
#define		AWG_TRIGGER_START			0x0000
#define		AWG_TRIGGER_STOP			0x0001
#define		AWG_TRIGGER_ADVANCE			0x0002
#define		AWG_TRIGGER_PULSE			0x0003
#define		AWG_TRIGGER_DIAG1			0x0004
#define		AWG_TRIGGER_DIAG2			0x0005
#define		AWG_TRIGGER_MAXIMUM			0x0005

/* awg support module board status definitions */
#define		AWG_SLOT_SELECTED			0x0002
#define		AWG_DMA_ARMED				0x0004
#define		AWG_EOT_LATCHED				0x0008
#define		AWG_PACKET_NUMBER_AT_TC			0x0080
#define		AWG_STOP_CLOCK_ASSERTED			0x0100
#define		AWG_START_CLOCK_ASSERTED		0x0200
#define		AWG_START_ASSERTED			0x0400
#define		AWG_WAVEFORM_REPEAT_AT_TC		0x0800
#define		AWG_PACKET_LOOP_ASSERTED		0x1000
#define		AWG_PACKET_LENGTH_AT_TC			0x2000
#define		AWG_PACKET_REPEAT_AT_TC			0x4000
#define		AWG_ADDRESS_COMPARED			0x8000

/* awg interrupt definitions */
#define		AWG_INSTRUMENT_INTERRUPT		0x0001
#define		AWG_EOT_INTERRUPT			0x0002
#define		AWG_INSTR_AND_EOT_INTERRUPT		0x0003

/* awg cycle length data source selections */
#define		AWG_PACKET_MEMORY			0x0000
#define		AWG_SUPPORT_CHIP			0x0080

/* awg flag and interrupt source definitions */
#define		AWG_PACKET_END				0x0000
#define		AWG_PACKET_REPEAT_END			0x0001
#define		AWG_WAVEFORM_END			0x0002
#define		AWG_WAVEFORM_REPEAT_END			0x0003
#define		AWG_START_CLOCK				0x0004
#define		AWG_STOP_CLOCK				0x0005
#define		AWG_ADDRESS_COMPARE			0x0006
#define		AWG_PACKET_LOOP				0x0007

/* awg flag pattern definitions */
#define		AWG_STATUS_LINE_1			0x0001
#define		AWG_STATUS_LINE_2			0x0002
#define		AWG_STATUS_LINE_3			0x0004
#define		AWG_STATUS_LINE_4			0x0008
#define		AWG_FLAG_LINE_1				0x0010
#define		AWG_FLAG_LINE_2				0x0020
#define		AWG_FLAG_LINE_3				0x0040
#define		AWG_FLAG_LINE_4				0x0080

/* awg support module trigger mode and qualifier latch definitions */
#define		AWG_START				0x0000
#define		AWG_STOP				0x0001
#define		AWG_TOGGLE				0x0002
#define		AWG_PULSE				0x0003
#define		AWG_START_STOP				0x0004
#define		AWG_NO_LATCH				0x0000
#define		AWG_LATCH_WITHOUT_CLEAR			0x0010
#define		AWG_LATCH_WITH_CLEAR			0x0018

/* No longer in used
#define		AWG_LATCH_DONT_CARE			0x0000
*/

/* awg support module miscellaneous definitions */
#define		AWG_NO_WAVEFORM_REPEAT			0
#define		AWG_WAVEFORM_LOOP			-1
#define		AWG_MAX_WAVEFORM_REPEAT			255
#define		AWG_CYCLE_LENGTH			1
#define		AWG_DELAY				2



/* arbitrary waveform pin group register definitions */
#define		AWG_PG_RESET				0x7D00

#define		AWG_CAL_REF_DAC				0x7D10
#define		AWG_CAL_REGISTER			0x7D11
#define		AWG2_CAL_REF_DAC_TO_UPIN		0x7D13
#define		AWG_UPIN_TO_CAL_IN    			0x7D14
#define		AWG_CAL_OUT_TO_UPIN   			0x7D15
#define		AWG_COMMON_TO_UPIN   			0x7D16
#define		AWG_CAL_REF_DAC_TO_UPIN    		0x7D17
#define		AWG_SENSE_TO_CAL_IN			0x7D18
#define		AWG_COMMON_TO_CAL_IN			0x7D19
#define		AWG_DUT_GND_TO_CAL_IN			0x7D1A
#define		AWG_OUTPUT_TO_CAL_IN			0x7D1C

#define		AWG_OPTIMIZATION			0x7D20
#define		AWG_ATTENUATORS				0x7D21
#define		AWG_FINE_AMPLITUDE_DAC			0x7D22
#define		AWG_OFFSET_DAC				0x7D28

#define		AWG_FILTER_SELECT			0x7D30
#define		AWG_BLUNT_FILTERS			0x7D31
#define		AWG_SHARP_FILTERS			0x7D32

#define		AWG_OUTPUT_SELECT			0x7D40
#define		AWG_PG_TRIGGER				0x7D44
#define		AWG_MODULATOR_ENABLE			0x7D48
#define		AWG_MODULATOR_SOURCE			0x7D49

#define		AWG_PG_DAC_DATA				0x7D50

#define		AWG_UNUSED_DAC				0x7D60	/* unused */
#define		AWG_FINE_AMPL_OFFSET_CORR_DAC		0x7D64
#define		AWG_MINUS_CHAN_OFFSET_CORR_DAC		0x7D65
#define		AWG_PLUS_CHAN_OFFSET_CORR_DAC		0x7D66
#define		AWG_COMMON_MODE_OFFSET_CORR_DAC		0x7D67
#define		AWG_12V_REFERENCE_CORR_DAC		0x7D68
#define		AWG_REFERENCE_CORR_DAC			0x7D69
#define		AWG_CAL_ZERO_CORR_DAC			0x7D6A
#define		AWG_OUTPUT_OFFSET_CORR_DAC		0x7D6B


/* awg attenuator selection */
#define		AWG_20DB_ATTENUATOR_1			0x0010
#define		AWG_20DB_ATTENUATOR_2			0x0008
#define		AWG_10DB_ATTENUATOR			0x0004
#define		AWG_5DB_ATTENUATOR			0x0002
#define		AWG_2_5DB_ATTENUATOR			0x0001
#define		AWG_ATTENUATOR_CLEAR			0x0000
#define		FORTY_DB				40.0
#define		TWENTY_DB				20.0
#define		TEN_DB					10.0
#define		FIVE_DB					5.0
#define		TWO_POINT_FIVE_DB			2.5

#define		DAC_VOLTAGE_OFFSET			12.0
#define 	DAC_VOLTAGE_RANGE		        24.0

/* 14-bit DAC value */
#define		DAC_BITS_VALUE			        16384.0

#define		MAX_FINE_DAC_VOLTAGE			24.0
#define		FINE_AMP_DAC_ZERO			0x0000
#define		FINE_AMP_DAC_BIT_VALUE			.001019
#define		PK_CONVERT				2.0
#define		PK_TO_PK_CONVERT			1.0
#define		ZERO_OUTPUT				0.0
#define		AWG2_CLOCK_BITS				0x3000

/* awg pin group filter selection */
#define		NO_FILTERING				0x0000
#define		FILTER_200KHZ				0x0001
#define		FILTER_63_2KHZ				0x0003
#define		FILTER_20KHZ				0x0007
#define		FILTER_6_32KHZ				0x000F
#define		FILTER_2KHZ				0x001F
#define		FILTER_30MHZ				0x1000
#define		FILTER_1_5MHZ				0x1001

/* awg load selections */
#define		AWG_NO_LOAD      			0
#define		AWG_50_OHM_LOAD 			1

/* awg utility pin selections */
#define		AWG_UPIN_DISCONNECT			0x0000
#define 	AWG_UPIN_TO_MOD				0x0001
#define 	AWG_UPIN_TO_PIN_TRIG_IN    		0x0002
#define 	AWG_UPIN_TO_PIN_TRIG_OUT  		0x0004
#define		AWG_UPIN_TO_CAL_TRIG		        0x0008
#define		AWG_UPIN_TO_PMU				0x0010
#define		AWG_UPIN_TO_COMMON			0x0020	/* read only */
#define         AWG_TAP_CAL_IN_TO_UPIN			0x0040	/* read only */
#define 	AWG_CAL_IN_TO_UPIN			0x0080	/* read only */

/* awg relay path connection selection */
#define		MOD_DISCONNECT                          0x0000
#define		MOD_OTHERS				0x0001	/* read only */
#define		MOD_AB1_DIFFERENTIAL			0x0002
#define		MOD_AB2_DIFFERENTIAL			0x0003
#define		MOD_AB1_SINGLE_ENDED			0x0004
#define		MOD_AB2_SINGLE_ENDED			0x0005

/* awg calibrator reference and input selections */
#define		CAL_IN_DISCONNECT			0x0000
#define		CAL_IN_DUT_GND				0x0001
#define		CAL_IN_UPIN				0x0002
#define		CAL_IN_OUTPUT_SUM			0x0003
#define		CAL_IN_OUTPUT_PLUS			0x0004
#define		CAL_IN_OUTPUT_MINUS			0x0005
#define		CAL_IN_FLOAT_GND			0x0006

#define		CAL_REFV_LOW				0x000B
#define		CAL_REFV_HIGH				0x000C
#define		CAL_REFV_LOW_PMU			0x000D
#define		CAL_REFV_HIGH_PMU			0x000E
#define		CAL_REFV_LOW_UPIN    			0x000F
#define		CAL_REFV_HIGH_UPIN   			0x0010

/* calibrator slope selections */
#define		CAL_POSITIVE_SLOPE			0x0000
#define		CAL_NEGATIVE_SLOPE			0x0002

/* calibrator enable */
#define		CAL_ENABLE				0x0004
#define		CAL_DISABLE				0x0000

/* calibrator range */
#define		CAL_12V_RANGE				0x0001
#define		CAL_1_2V_RANGE				0x0000

/* calibrator flag */
#define		CAL_FLAG_TRUE				0x0008
#define		CAL_FLAG_FALSE				0x0000

/* awg pin trigger selections */
#define		PIN_TRIG_IN_TO_OUT			0x0000
#define		CAL_TRIG_TO_OUT				0x0001
#define		PIN_TRIG_OTHERS                         0x0002

/* awg output selections */
#define		AWG_CHANNEL_BY_PINS    			0x0008
#define		AWG_CHANNEL_1_AND_2			0x0007
#define		AWG_CHANNEL_3_AND_4			0x0006
#define		AWG_CHANNEL_5_AND_6			0x0005
#define		AWG_CHANNEL_7_AND_8			0x0004
#define		AWG_ANALOG_BUS_1			0x0002
#define		AWG_ANALOG_BUS_2			0x0003
#define		AWG_CAL_INPUT				0x0001
#define		AWG_OUTPUT_DISCONNECT			0x0000

/* awg output voltage representations */
#define		AWG_PK					1
#define		AWG_PK_TO_PK				2
#define		AWG_RMS					3

/* awg 10 db optimization selections */
#define		AWG_LO_DIST				0x0001
#define		AWG_LO_NOISE				0x0000

/* error codes for the internal data structure primitives */
#define AWG_SUCCESSFUL                  0
#define AWG_INVALID_FILE               -1
#define AWG_INVALID_BUFFER_POINTER     -2
#define AWG_INVALID_PINLIST            -3
#define AWG_INVALID_WAVEFORM_NUMBER    -4
#define AWG_INVALID_PACKET_NUMBER      -5
#define AWG_INVALID_REPEAT_COUNT       -6
#define AWG_INVALID_PACKET_SEQ_SIZE    -7
#define AWG_INVALID_WAVEFORM_SEQ_SIZE  -8
#define AWG_INVALID_POSITION           -9
#define AWG_INVALID_CYCLE_LENGTH       -10
#define AWG_SYNTAX_ERROR               -11
#define AWG_FILE_OPEN_FAILED           -12
#define AWG_FAILED                     -13
#define AWG_INSUFFICIENT_MEMORY        -14
#define AWG_DMA_FAILED                 -15
#define AWG_INVALID_SEQUENCE_NUMBER    -16
#define AWG_INVALID_ADDRESS            -17
#define AWG_INVALID_VERSION            -18
#define AWG_INVALID_PACKET_SIZE        -19
#define AWG_INVALID_TYPE               -20
#define AWG_INCOMPATIBLE_CYCLE_LENGTHS -21

/* definitions for the control structures */
#define AWG_GENERATE                 0xE000
#define AWG_ISR                      0xD000


/* super clock addresses definitions, used in superclock primitives. */

/* The superclock Run signal Skew available to dcp and acp pincards,
 * the addresses F0 to F7 is mapped to a single location.
 */
#define 	SUPERCLK_SKEW_DELAY			0x7DF0
#define		SUPERCLK_DESKEW_LOWER_WORD		0x7DF8
#define		SUPERCLK_DESKEW_UPPER_WORD		0x7DF9
#define 	SUPERCLK_CYCLE_LOWER_WORD  		0x7DFA
#define 	SUPERCLK_CYCLE_UPPER_WORD  		0x7DFB
#define		SUPERCLOCK_TRIGGER_GATE			0x7DE1
#define 	SUPER_CLOCK_RUN				0x7DFC
#define		SUPER_CLOCK_SKEW			0x7DFD
#define 	SUPER_CLOCK_RESET			0x7DFE
#define 	SUPER_CLOCK_STOP 			0x7DFF
#define 	FLOAT_NOT_SUPCLK			99999.99999
#define     SHORT_NOT_SUPCLK			0xFFFF
#define     SUPCLK_MIN_RUN_SKEW         0.0
#define     SUPCLK_MAX_RUN_SKEW         3.0

/* capture processor register definitions */

typedef struct {
    unsigned long   map[15];
}               CP_MAP;

typedef unsigned long POINTER;
typedef unsigned long HANDLE;

#define		CP_RESET_AND_HW_STAT_1			0x7C00
#define		CP_SLOT_SEL_AND_HW_STAT_2		0x7C01
#define		CP_HW_STAT_3				0x7C02

#define		CP_LO_DATA				0x7C04
#define		CP_HI_DATA				0x7C05

#define		CP_LO_COMMAND				0x7C06
#define		CP_HI_COMMAND				0x7C07


#define		SAMPLE_COUNTER				0x00
#define		SELECTED_QUALIFY			0x00
#define		SELECTED_TRIGGER			0x01
#define		SELECTED_QUALTRIG			0x02
#define		ACQUISITION_STOP			0x03
#define		PROCESSOR_WRITE				0x03

#define		FLAG_A					0x00
#define		FLAG_B					0x01
#define		BOTH_FLAGS				0x02

#define		CP_GENERATE_START_CAPTURE		0x01
#define		CP_GENERATE_STOP_CAPTURE		0x02
#define		CP_GENERATE_PIN_TRIGGER			0x04
#define		CP_GENERATE_FLAG_A			0x08
#define		CP_GENERATE_FLAG_B			0x10
#define		CP_GENERATE_TRIGGER			0x20
#define		CP_GENERATE_QUALIFIER			0x40
#define		CP_GENERATE_QUALTRIG			0x80

#define		CP_NO_TRIG		0x0000
#define		CP_NO_TRIGGER		0x0000
#define		CP_NO_QUALIFIER		0x0000
#define		CP_TRIG1		0x0001
#define		CP_TRIG2		0x0002
#define		CP_TRIG3		0x0003
#define		CP_TRIG4		0x0004
#define		CP_TRIG5		0x0005
#define		CP_TRIG6		0x0006
#define		CP_TRIG7		0x0007
#define		CP_TRIG8		0x0008
#define		CP_INST1		0x0009
#define		CP_INST2		0x000A
#define		CP_INST3		0x000B
#define		CP_INST4		0x000C
#define		CP_FLAG1		0x000D
#define		CP_FLAG2		0x000E
#define		CP_FLAG3		0x000F
#define		CP_FLAG4		0x0010
#define		CP_PIN_TRIG		0x0011
#define		CP_FORCE_TRUE		0x0017
#define		CP_PROCESSOR_TRIGGER	0x0018
#define		CP_PROCESSOR_QUALIFIER	0x0019



#define		CP_TEST_UNDETERMINED	0
#define		CP_TEST_PASS		1
#define		CP_TEST_FAIL		2

#define		CP_RESULT_UNDETERMINED	0
#define		CP_RESULT_ABOVE		1
#define		CP_RESULT_WITHIN	2
#define		CP_RESULT_BELOW 	3

#define		CP_HISTOGRAM_RAM	0
#define		CP_GENERAL_RAM		1

/*
 * Histogram constants:
 */

#define CP_NORMAL_HISTOGRAM   1
#define CP_WEIGHTED_HISTOGRAM 2

/*
 * The two following defines are predefined on the C30 and are
 * the values passed to the CP (C30) to access the two memory areas.
 */

#define     CP_NULL_HDL        0
#define     CP_ABSOLUTE_MEMORY 1
#define     CP_CAPTURE_MEMORY  2

#define		CP_OVERFLOW_2_17 	0
#define		CP_OVERFLOW_2_18 	1
#define		CP_OVERFLOW_2_19 	2
#define		CP_OVERFLOW_2_20 	3
#define		CP_OVERFLOW_2_21 	4
#define		CP_OVERFLOW_2_22 	5
#define		CP_OVERFLOW_2_23 	6
#define		CP_OVERFLOW_2_24 	7
#define		CP_OVERFLOW_CLEAR 	-1
#define		CP_PINMAP_COUNT		20

#define		CP_DUT_D0  		0
#define		CP_DUT_D1  		1
#define		CP_DUT_D2  		2
#define		CP_DUT_D3  		3
#define		CP_DUT_D4  		4
#define		CP_DUT_D5  		5
#define		CP_DUT_D6  		6
#define		CP_DUT_D7  		7
#define		CP_DUT_D8  		8
#define		CP_DUT_D9  		9
#define		CP_DUT_D10 		10
#define		CP_DUT_D11 		11
#define		CP_DUT_D12 		12
#define		CP_DUT_D13 		13
#define		CP_DUT_D14 		14
#define		CP_DUT_D15 		15
#define		CP_DUT_D16 		16
#define		CP_DUT_D17 		17
#define		CP_DUT_D18 		18
#define		CP_DUT_D19 		19

#define		CP_IMAGE_D0  		0
#define		CP_IMAGE_D1  		1
#define		CP_IMAGE_D2  		2
#define		CP_IMAGE_D3  		3
#define		CP_IMAGE_D4  		4
#define		CP_IMAGE_D5  		5
#define		CP_IMAGE_D6  		6
#define		CP_IMAGE_D7  		7
#define		CP_IMAGE_D8  		8
#define		CP_IMAGE_D9  		9
#define		CP_IMAGE_D10 		10
#define		CP_IMAGE_D11 		11
#define		CP_IMAGE_D12 		12
#define		CP_IMAGE_D13 		13
#define		CP_IMAGE_D14 		14
#define		CP_IMAGE_D15 		15
#define		CP_IMAGE_D16 		16
#define		CP_IMAGE_D17 		17
#define		CP_IMAGE_D18 		18
#define		CP_IMAGE_D19 		19


/* Data Type Definitions          */

#define		CP_CHAR_TYPE			0x0
#define		CP_UNSIGNED_CHAR_TYPE		0x1

#define		CP_SHORT_TYPE			0x2
#define		CP_UNSIGNED_SHORT_TYPE		0x3

#define		CP_LONG_TYPE			0x4
#define		CP_UNSIGNED_LONG_TYPE		0x5

#define		CP_FLOAT_TYPE			0x6
#define		CP_DOUBLE_TYPE			0x7

#define		CP_IEEE_FLOAT_TYPE		0x8



#define		CP_1_ACP_CHANNEL 		1
#define		CP_2_ACP_CHANNEL 		2
#define		CP_3_ACP_CHANNEL 		3
#define		CP_4_ACP_CHANNEL 		4

#define		CP_TRIG_NO_FLAGS		0x00
#define		CP_TRIG_ACQUISITION_STOPPED	0x01
#define		CP_TRIG_PIN_TRIGGER		0x02
#define		CP_TRIG_PROCESSOR_WRITE		0x03

#define		CP_OVERLAP_WITHOUT_LATCH	0x01
#define		CP_LATCH_WITHOUT_CLEAR  	0x02
#define		CP_LATCH_WITH_CLEAR  		0x03

#define		USE_ACTIVE_PINLIST			0

/*
#define		CAPTURE_MODE				0x00
#define		AUTO_INC_READ				0x01
#define		MEMUX_READ				0x02
#define		DIAG_CAPTURE				0x03
#define		MEMUX_CLEANUP				0x04
*/



/* analog capture port register definitions ("C" board) */

#define		ACP_PG_RESET				0x7D00	/* valid */
#define		ACP_SINGLE_STEP_PULSE			0x7D01	/* valid */

/*
#define		ACP_PIPELINE_FLUSH			0x7D02 * obsolete *
#define		ACP_PIPELINE_DISCARD			0x7D03 * obsolete *
*/

#define		ACP_DIAG_CONVERT_STROBE			0x7D02

#define		ACP_EXT_REF_DAC				0x7D20
#define		ACP_TRIG_LEVEL				0x7D21

/*
#define		ACP_CHANNEL_SELECT			0x7D30 * obsolete *
#define		ACP_CORR_DAC_DIRECT_ACCESS		0x7D31 * obsolete *
*/

#define		ACP_DIFF_CH1_SETUP			0x7D30	/* valid */
#define		ACP_DIFF_CH2_SETUP			0x7D31	/* valid */
#define		ACP_DIFF_CH3_SETUP			0x7D32	/* valid */
#define		ACP_DIFF_CH4_SETUP			0x7D33	/* valid */

#define		ACP_DIFF_CH1_VAR_GAIN			0x7D34	/* valid */
#define		ACP_DIFF_CH2_VAR_GAIN			0x7D35	/* valid */
#define		ACP_DIFF_CH3_VAR_GAIN			0x7D36	/* valid */
#define		ACP_DIFF_CH4_VAR_GAIN			0x7D37	/* valid */

#define		ACP_DIFF_CH1_BALANCE			0x7D38	/* valid */
#define		ACP_DIFF_CH2_BALANCE			0x7D39	/* valid */
#define		ACP_DIFF_CH3_BALANCE			0x7D3A	/* valid */
#define		ACP_DIFF_CH4_BALANCE			0x7D3B	/* valid */

#define		ACP_DIFF_CH1_HI_FREQ_ADJ		0x7D3C	/* valid */
#define		ACP_DIFF_CH2_HI_FREQ_ADJ		0x7D3D	/* valid */
#define		ACP_DIFF_CH3_HI_FREQ_ADJ		0x7D3E	/* valid */
#define		ACP_DIFF_CH4_HI_FREQ_ADJ		0x7D3F	/* valid */

#define		ACP_USER_OFFSET_CH_1			0x7D40	/* valid */
#define		ACP_USER_OFFSET_CH_2			0x7D41	/* valid */
#define		ACP_USER_OFFSET_CH_3			0x7D42	/* valid */
#define		ACP_USER_OFFSET_CH_4			0x7D43	/* valid */
#define		ACP_USER_OFFSET_CH_5			0x7D44	/* valid */
#define		ACP_USER_OFFSET_CH_6			0x7D45	/* valid */
#define		ACP_USER_OFFSET_CH_7			0x7D46	/* valid */
#define		ACP_USER_OFFSET_CH_8			0x7D47	/* valid */

/* these addresses are used by load_mt_correction primitive */
#define		ACP_USER_OFFSET_CH1_CORR		0x7D48	/* valid */
#define		ACP_USER_OFFSET_CH2_CORR		0x7D49	/* valid */
#define		ACP_USER_OFFSET_CH3_CORR		0x7D4A	/* valid */
#define		ACP_USER_OFFSET_CH4_CORR		0x7D4B	/* valid */
#define		ACP_USER_OFFSET_CH5_CORR		0x7D4C	/* valid */
#define		ACP_USER_OFFSET_CH6_CORR		0x7D4D	/* valid */
#define		ACP_USER_OFFSET_CH7_CORR		0x7D4E	/* valid */
#define		ACP_USER_OFFSET_CH8_CORR		0x7D4F	/* valid */

/* these addresses are used by load_mt_correction primitive */
#define		ACP_ATTENUATOR_CH1_CORR			0x7D50	/* valid */
#define		ACP_ATTENUATOR_CH2_CORR			0x7D51	/* valid */
#define		ACP_ATTENUATOR_CH3_CORR			0x7D52	/* valid */
#define		ACP_ATTENUATOR_CH4_CORR			0x7D53	/* valid */
#define		ACP_ATTENUATOR_CH5_CORR			0x7D54	/* valid */
#define		ACP_ATTENUATOR_CH6_CORR			0x7D55	/* valid */
#define		ACP_ATTENUATOR_CH7_CORR			0x7D56	/* valid */
#define		ACP_ATTENUATOR_CH8_CORR			0x7D57	/* valid */

/*
#define		ACP_FINE_OFFSET				0x7D50 * obsolete *
#define		ACP_FINE_GAIN				0x7D51 * obsolete *
#define		ACP_HI_FREQ_ADJUST			0x7D52 * obsolete *
*/


/* sample strobe source selection MUX address.  read/write. */
#define 	ACP_STROBE_SOURCE_MUX    		0x7D61

/* diagnostic control register. */
#define 	ACP_DIAGNOSTIC_CONTROL			0x7DA0	/* valid */

/*
#define 	ACP_DELAY_C_RAM				0x7DB0 * obsolete *
#define 	ACP_DELAY_C_RAM_AUTO_INC		0x7DB1 * obsolete *

#define 	ACP_SYNCLINK_DELAY			0x7DC0 * obsolete *
#define 	ACP_TRIGGER_GATE			0x7DE1
*/

/* trigger control registers. */
#define 	ACP_TRIGGER_MODE			0x7DE0	/* valid */
#define 	ACP_TRIGGER_SOURCE			0x7DE2	/* valid */
#define 	ACP_QUALIFIER_SOURCE 			0x7DE3	/* valid */
#define 	ACP_PIN_TRIGGER_SOURCE 			0x7DE4	/* valid */
#define 	ACP_TRIGGER_CHANNEL_SEL 		0x7DE5

/* These define are incorporate into superclock definitions */
#define		ACP_SKEW_DELAY				    0x7DF0
#define 	ACP_DESKEW_LOWER_WORD 			0x7DF8
#define 	ACP_DESKEW_UPPER_WORD     		0x7DF9
#define 	ACP_CYCLE_LOWER_WORD       		0x7DFA
#define 	ACP_CYCLE_UPPER_WORD   			0x7DFB

#define		ACP_LOCAL_CLOCK_RUN			0x7DFC
#define		ACP_LOCAL_CLOCK_SKEW			0x7DFD
#define		ACP_LOCAL_CLOCK_RESET			0x7DFE
#define		ACP_LOCAL_CLOCK_STOP			0x7DFF

/* relay control for the utility pin */
#define		ACP_UTILITY_CONNECTION_CNTRL		0x0B00	/* valid */

/* acp software array readback selections, no longer use in c-board
#define		ACP_USER_OFFSET_VALUE			1
#define		ACP_EXT_COMPARE_VALUE			2
#define		ACP_LOCAL_CLK_CYCLE_VALUE		3
#define		ACP_LOCAL_CLK_DELAY_VALUE		4
*/

/* analog capture gain selections NO LONGER USED IN C-BOARD
#define		ACP_200mV				0x0000
#define		ACP_250mV				0x0000
#define		ACP_400mV				0x0001
#define		ACP_500mV				0x0001
#define		ACP_1V					0x0002
#define		ACP_2V					0x0003
#define		ACP_4V					0x0004
#define		ACP_10V					0x0006
*/

/* analog capture bandwidth selections */
#define		ACP_20MHZ_BW				0x0000	/* valid */
#define		ACP_100MHZ_BW				0x0008	/* valid */
#define		ACP_FULL_BW				0x0010	/* valid */

/* analog capture invert selection */
#define		ACP_NONINVERT				0x0000	/* valid */
#define		ACP_INVERT				0x0020	/* valid */

/* analog full scale voltage value. */
#define		ACP_MIN_FSV				0.014	/* valid */
#define 	ACP_MAX_FSV				1.250	/* valid */

/* analog capture channel enable selection */
#define		ACP_CHANNEL_ENABLE			0x00C0
#define		ACP_CHANNEL_DISABLE			0x0000

/* capture channel enable selections for diagnostic purpose */
#define 	ACP_SCANNER_ENABLE			0x0080
#define		ACP_CHANNEL_AMPLIFIER_ENABLE		0x0040

/* analog synclink and skew source selection. */
#define		ACP_SKEW_PASS_GATE			0x0000	/* valid */
#define		ACP_SKEW_PREV_SLOT			0x0010	/* valid */
#define		ACP_SKEW_NEXT_SLOT			0x0020	/* valid */
#define		ACP_SKEW_PASS_GATE_STRB_SYNCLINK	0x0030	/* valid */
#define		ACP_SKEW_PREV_SLOT_STRB_SYNCLINK	0x0040	/* valid */
#define		ACP_SKEW_NEXT_SLOT_STRB_SYNCLINK	0x0050	/* valid */
#define		ACP_SKEW_PASS_GATE_STRB_PASS_GATE 	0x0060	/* valid */
#define         ACP_CLOCK_SKEW_MASK                     0x0070

/* analog capture conversion strobe source */
#define		ACP_SINGLE_STEP_CLK			0x0000	/* valid */
#define		ACP_PREV_SLOT_STRB_SYNCLINK		0x0001	/* valid */
#define		ACP_NEXT_SLOT_STRB_SYNCLINK		0x0002	/* valid */
#define		ACP_LOCAL_STRB_TRIGGER			0x0003	/* valid */
#define         ACP_CONVERSION_MASK                     0x0003

/* diagnostic trigger and diagnostic qualifier control */
#define		ACP_GENERATE_DIAG_TRIGGER		0x0002
#define		ACP_GENERATE_DIAG_QUALIFIER		0x0001

/* utility pin connection selections */
#define		ACP_CONNECT_TO_PMU			0x0001	/* valid */
#define		ACP_DISCONNECT_FROM_PMU			0x0002	/* valid */
#define		ACP_CONNECT_TO_COMPARATOR		0x0004	/* valid */
#define		ACP_DISCONNECT_FROM_COMPARATOR		0x0008	/* valid */

/* acp relay status definitions */
#define		ACP_DUT_RELAY_OPEN			0x0000	/* valid */
#define		ACP_DUT_RELAY_CLOSED			DUT_RELAY_CLOSED
#define		ACP_PMU_RELAY_OPEN			0x0000	/* valid */
#define		ACP_PMU_RELAY_CLOSED			PMU_RELAY_CLOSED

/* analog capture diagnostic channel selections, no longer used in c Board
#define		ACP_ZERO_CAL_DISABLE			0x0000
#define		ACP_ZERO_CAL_CH1			0x1000
#define		ACP_ZERO_CAL_CH2			0x2000
#define		ACP_ZERO_CAL_CH3			0x4000
#define		ACP_ZERO_CAL_CH4			0x8000
#define		ACP_DATA_TOGGLE				0x0800
*/

/* analog capture diagnostic source selections, no longer use in C-board
#define		ACP_PMU_SOURCE_DISABLE			0x0000
#define		ACP_TRIANGLE_OSC_ENABLE			0x008C
#define		ACP_SQUARE_OSC_ENABLE			0x008A
#define		ACP_SINE_OSC_ENABLE			0x0089
#define		ACP_USER_OFFSET_PIN1			0x0048
#define		ACP_USER_OFFSET_PIN2			0x0028
#define		ACP_USER_OFFSET_PIN3			0x0049
#define		ACP_USER_OFFSET_PIN4			0x0029
#define		ACP_USER_OFFSET_PIN5			0x004A
#define		ACP_USER_OFFSET_PIN6			0x002A
#define		ACP_USER_OFFSET_PIN7			0x004B
#define		ACP_USER_OFFSET_PIN8			0x002B
#define		ACP_OFFSET_TRIM_DAC_UP1			0x0050
#define		ACP_OFFSET_TRIM_DAC_UP2			0x0051
#define		ACP_OFFSET_TRIM_DAC_UP3			0x0052
#define		ACP_OFFSET_TRIM_DAC_UP4			0x0053
#define		ACP_OFFSET_TRIM_DAC_INV1		0x0030
#define		ACP_OFFSET_TRIM_DAC_INV2		0x0031
#define		ACP_OFFSET_TRIM_DAC_INV3		0x0032
#define		ACP_OFFSET_TRIM_DAC_INV4		0x0033
#define		ACP_GAIN_TRIM_DAC_CH1			0x0054
#define		ACP_GAIN_TRIM_DAC_CH2			0x0055
#define		ACP_GAIN_TRIM_DAC_CH3			0x0056
#define		ACP_GAIN_TRIM_DAC_CH4			0x0057
#define		ACP_ADC_FINE_GAIN_DAC			0x0035
#define		ACP_ADC_FINE_OFFSET_DAC1		0x0036
#define		ACP_ADC_FINE_OFFSET_DAC2		0x0037
#define		ACP_HIGH_FREQ_ADJUST			0x0034
#define		ACP_REF_PLUS_10_VOLT			0x004C
#define		ACP_REF_MINUS_10_VOLT			0x004D
#define		ACP_REF_PLUS_5_VOLT			0x004E
#define		ACP_REF_MINUS_7_5_VOLT			0x002C
#define		ACP_REF_PLUS_1_VOLT			0x002D
*/

/* analog capture diagnostic source error checking selections
#define		ACP_DIAGNOSTIC_MODE			0x00E0
#define		ACP_OSCILLATOR_ENABLE			0x0080
#define		ACP_SECTION1_ENABLE			0x0040
#define		ACP_SECTION2_ENABLE			0x0020
 */


/* analog capture trigger mode selections. */
#define		ACP_START				0x0000	/* valid */
#define 	ACP_STOP 				0x0001	/* valid */
#define		ACP_TOGGLE				0x0002	/* valid */
#define		ACP_PULSE				0x0003	/* valid */
#define		ACP_START_STOP				0x0004	/* valid */

/* analog capture trigger source selections. */
#define		ACP_TRIGG_ALWAYS_FALSE			0x0000	/* valid */
#define		ACP_UTILITY_PIN_POS			0x0001	/* valid */
#define		ACP_UTILITY_PIN_NEG			0x0002	/* valid */
#define		ACP_NEXT_SLOT_SYNCLINK			0x0003	/* valid */
#define		ACP_PREV_SLOT_SYNCLINK			0x0004	/* valid */
#define		ACP_CP_TRIGGER_POS			0x0005	/* valid */
#define		ACP_CP_TRIGGER_NEG			0x0006	/* valid */
#define		ACP_DIAGNOSTIC_TRIGGER			0x0007	/* valid */
#define		ACP_CHANNEL_TRIGGER_POS			0x0008	/* valid */
#define		ACP_CHANNEL_TRIGGER_NEG			0x0009	/* valid */
#define		ACP_RUN_SIGNAL				0x000F	/* valid */

/* qualifier latch mode. */
#define		ACP_DIAGNOSTIC_QUALIFIER		0x0007	/* valid */
#define		ACP_QUAL_ALWAYS_TRUE			0x0000	/* valid */
#define		ACP_NO_LATCH				0x0000	/* valid */
#define		ACP_LATCH_WITHOUT_CLEAR			0x0010	/* valid */
#define		ACP_LATCH_WITH_CLEAR			0x0018	/* valid */

/* no longer need
#define		ACP_LATCH_DONT_CARE 			0x0000
*/

/* analog capture pin trigger source. */
#define		ACP_SELECT_PASS_GATE			0x0000	/* valid */
#define		ACP_SELECT_SAMPLE_STROBE		0x0001	/* valid */

/* analog capture trigger channel. */
#define		ACP_CHANNEL_TRIG_DISABLE		0x0000
#define		ACP_TRIG_CHANNEL1			0x0004
#define		ACP_TRIG_CHANNEL2			0x0005
#define		ACP_TRIG_CHANNEL3			0x0006
#define		ACP_TRIG_CHANNEL4			0x0007

/*
#define		ACP_CHANNEL_BY_PINLIST			0x0008
*/

/* analog input coupling selections. no longer use in c_board
#define		ACP_AC_COUPLING				0x0000
#define		ACP_DC_COUPLING				0x0001
*/

/* relay control for analog input coupling, no longer used in C-board
#define		ACP_INPUT_COUPLING_CNTRL		0x0B01
 */

/* define acp min max voltage offset. */
#define		ACP_MIN_OFFSET				-1.0235
#define		ACP_MAX_OFFSET				1.024

/* define min. max. for acp utility pin reference voltage */
#define		ACP_MIN_EXT_COMP_VOLTS		-2.50
#define		ACP_MAX_EXT_COMP_VOLTS		(7.5-(10.0/4096.0))

/* ACP and AWG relays delay settling time */
#define     RELAY_SETTLING_TIME             0.004

/* LFACP and LFAWG relays delay settling time 12ms*/
#define     LF_RELAY_SETTLING_TIME             0.012


/* analog capture port mask definitions. no longer used in C-board
#define		CORRECTION_GAIN_MASK			0xFF00
#define		CORRECTION_OFFSET_MASK			0x00FF
#define		DIAGNOSTIC_SOURCE_MASK			0x00FF
 */



/* digital capture port register definitions */

/* instrument reset reg. address write only.		       	 */
#define 	DCP_RESET           			0x7D00

/* single step clk address write only.        			 */
#define 	DCP_SINGLE_STEP_CLOCK			0x7D01


/* true path skew DAC channel addresses, (channel 1 .. channel 8) */
#define 	DCP_TRUE_SKEW_DAC1  			0x7D10
#define 	DCP_TRUE_SKEW_DAC2  			0x7D11
#define 	DCP_TRUE_SKEW_DAC3  			0x7D12
#define 	DCP_TRUE_SKEW_DAC4  			0x7D13
#define 	DCP_TRUE_SKEW_DAC5  			0x7D14
#define 	DCP_TRUE_SKEW_DAC6  			0x7D15
#define 	DCP_TRUE_SKEW_DAC7  			0x7D16
#define 	DCP_TRUE_SKEW_DAC8  			0x7D17

/* invert path skew DAC channel addresses, (channel 1 .. channel 8) */
#define 	DCP_INV_SKEW_DAC1   			0x7D20
#define 	DCP_INV_SKEW_DAC2   			0x7D21
#define 	DCP_INV_SKEW_DAC3   			0x7D22
#define 	DCP_INV_SKEW_DAC4   			0x7D23
#define 	DCP_INV_SKEW_DAC5   			0x7D24
#define 	DCP_INV_SKEW_DAC6   			0x7D25
#define 	DCP_INV_SKEW_DAC7   			0x7D26
#define 	DCP_INV_SKEW_DAC8   			0x7D27

/* delay value address, read/write*/
#define 	DCP_DELAY_CLOCK     			0x7D30

/* compare and drive reference DAC addresses. */
#define 	DCP_LOW_COMPARE_DAC    			0x7D40
#define 	DCP_HI_COMPARE_DAC     			0x7D41
#define 	DCP_LOW_DRIVE_DAC   			0x7D42
#define 	DCP_HI_DRIVE_DAC    			0x7D43

/* external reference DAC address */
#define 	DCP_EXT_COMPARE_DAC     		0x7D50

/* clocks source selection MUX address. read/write able.    */
#define 	DCP_CLOCK_SOURCE_MUX    		0x7D60

/* strobe source selection MUX address. read/write able.    */
#define 	DCP_STROBE_SOURCE_MUX    		0x7D61

/* drive source select MUX address r/w.    */
#define 	DCP_DRIVE_SOURCE_MUX 			0x7D62

/* error control register */
#define		DCP_ERR_LOGIC_CONTROL			0x7D70

/* local error clear control register. */
#define 	DCP_ERR_CLEAR			        0x7D07

/* diagnostic control register. */
#define 	DCP_DIAGNOSTIC_CONTROL			0x7DA0

#define 	DCP_DELAY_C_RAM				0x7DB0

/* Synclink delay address. */
#define 	DCP_SYNCLINK_DELAY			0x7DC0

/* trigger control registers. */

#define 	DCP_TRIGGER_MODE			0x7DE0
#define 	DCP_TRIGGER_GATE			0x7DE1

#define 	DCP_TRIGGER_SOURCE			0x7DE2

#define 	DCP_QUALIFIER_SOURCE 			0x7DE3

#define		DCP_SKEW_DELAY				0x7DF0

/* define super clock or local timing generator register addresses. *
 * Tell Hens to use the define for superclock.
 */
#define 	DCP_DESKEW_LOWER_WORD      		0x7DF8
#define 	DCP_DESKEW_UPPER_WORD      		0x7DF9
#define 	DCP_CYCLE_LOWER_WORD       		0x7DFA
#define 	DCP_CYCLE_UPPER_WORD       		0x7DFB
#define		DCP_LOCAL_CLOCK_RESET			0x7DFE
#define		DCP_LOCAL_CLOCK_STOP			0x7DFF
#define		DCP_LOCAL_CLOCK_RUN			0x7DFC
#define		DCP_LOCAL_CLOCK_SKEW			0x7DFD


/* relay control for the utility pin */
#define		DCP_UTILITY_CONNECTION_CNTRL		0x0B00



/* utility pin connection selections */
#define		DCP_CONNECT_TO_PMU			0x0001
#define		DCP_DISCONNECT_FROM_PMU			0x0002
#define		DCP_CONNECT_TO_COMPARATOR		0x0004
#define		DCP_DISCONNECT_FROM_COMPARATOR		0x0008
#define		DCP_CONNECT_TO_DRIVER			0x0010
#define		DCP_DISCONNECT_FROM_DRIVER		0x0020

/* dcp relay status definitions */
#define		DCP_DUT_RELAY_OPEN			0x0000
#define		DCP_DUT_RELAY_CLOSED			DUT_RELAY_CLOSED
#define		DCP_PMU_RELAY_OPEN			0x0000
#define		DCP_PMU_RELAY_CLOSED			PMU_RELAY_CLOSED

/* clock, strobe, and trigger source selections. */
#define		DCP_DIAGNOSTIC_SINGLE_STEP		0x0000
#define		DCP_N_MINUS1_STRB_SYNCLINK		0x0001
#define		DCP_N_PLUS1_STRB_SYNCLINK		0x0002
#define		DCP_LOCAL_SOURCE			0x0003
#define		DCP_CLOCK_SOURCE			0x0003
#define		DCP_CLOCK_DIV_BY_2			0x0004
#define		DCP_CLOCK_DIV_BY_2_INVERT		0x0005
#define		DCP_EXTERNAL_PORT			0x0006
#define		DCP_TRIGGER_PASS_GATE			0x0008
#define		DCP_START				0x0000
#define 	DCP_STOP 				0x0001
#define		DCP_TOGGLE				0x0002
#define		DCP_PULSE				0x0003
#define		DCP_START_STOP				0x0004
#define		DCP_TRIGG_ALWAYS_FALSE			0x0000
#define		DCP_UTILITY_PIN_NEG			0x0001
#define		DCP_UTILITY_PIN_POS			0x0002
#define		DCP_N_PLUS1_SYNCLINK			0x0003
#define		DCP_N_MINUS1_SYNCLINK			0x0004
#define		DCP_CP_TRIGGER    			0x0005

/* These two symbols below is not longer used due to the hardware
 * have some trouble with the negative edge and they decide not to
 * support it so Paul Botsford suggest me to change the _POS edge to
 * DCP_CP_TRIGGER, I just leave the symbols here for a while and come
 * back to get rib of them later on
*/
#define		DCP_CP_TRIGGER_POS			0x0005
#define		DCP_CP_TRIGGER_NEG			0x0006

#define		DCP_DIAGNOSTIC_TRIGGER			0x0007
#define		DCP_RUN_SIGNAL				0x000F

/* qualifier latch mode. */
#define		DCP_DIAGNOSTIC_QUALIFIER		0x0007
#define		DCP_QUAL_ALWAYS_TRUE			0x0000
#define		DCP_NO_LATCH				0x0000
#define		DCP_LATCH_WITHOUT_CLEAR			0x0010
#define		DCP_LATCH_WITH_CLEAR			0x0018
#define		DCP_CP_PIN_TRIGGER			0x0007

/* diagnostic access control mode. */
#define 	DCP_GENERATE_DIAG_TRIGGER	        0x0200
#define		DCP_GENERATE_DIAG_QUALIFIER		0x0100

/* dcp software array readback selections */
#define		DCP_HI_COMPARE_VALUE			1
#define		DCP_LO_COMPARE_VALUE			2
#define		DCP_EXT_COMPARE_VALUE			3
#define		DCP_HI_DRIVE_VALUE			4
#define		DCP_LO_DRIVE_VALUE			5
#define		DCP_LOCAL_CLK_CYCLE_VALUE		6
#define		DCP_LOCAL_CLK_DELAY_VALUE		7
#define		DCP_CAPTURE_DELAY_VALUE			8

/* dcp error setup */

/* the DCP_TRISTATE now split in to DCP_TO_TRISTATE and DCP_FROM_TRISTATE
 * I leave it here for about 2 weeks and delete it if all the program has
 * converted to use a new definitions today (11/01/91)
 */
#define		DCP_TRISTATE				0x0000

#define		DCP_TO_TRISTATE				0x0000
#define		DCP_FROM_TRISTATE			0x0400

#define		DCP_ERROR_DISABLE			0x0000
#define		DCP_ERROR_ENABLE			0x0100
#define		DCP_UTILITY_EXPECT_LO			0x0600
#define 	DCP_UTILITY_EXPECT_HI			0x0200

/* define DCP error mask channel group. */
#define		DCP_ERROR_MASK				0x00FF
#define		DCP_ERR_UNMASK_CHANS		0x0000
#define 	DCP_ERR_MASK_CHAN1			0x0001
#define 	DCP_ERR_MASK_CHAN2			0x0002
#define 	DCP_ERR_MASK_CHAN3			0x0004
#define 	DCP_ERR_MASK_CHAN4			0x0008
#define 	DCP_ERR_MASK_CHAN5			0x0010
#define 	DCP_ERR_MASK_CHAN6			0x0020
#define 	DCP_ERR_MASK_CHAN7			0x0040
#define 	DCP_ERR_MASK_CHAN8			0x0080

/* dcp mask definitions, but superclock need to share these */
#define		UPIN_ERROR_MASK			   	0x0600
#define 	DCP_TRIGGER_SOURCE_MASK			0x000F

/* define min. and max. for dcp capture clock delay time */
#define 	DCP_MIN_CAPTURE_CLK_DELAY		   0.0
#define 	DCP_MAX_CAPTURE_CLK_DELAY	       50.0e-9

/* define min. max for dcp external compare voltage reference
 * #define		DCP_MIN_EXT_COMP_VOLTS			-2.5
 * #define		DCP_MAX_EXT_COMP_VOLTS			 4.997
 *  these are DCP_EXT_COMP_V_MAX/MIN in dcpdef.h
 *
 * define min max for dcp DUT voltage high and low, min. max of voltage
 * level references. These symbols have been changed and define in
 * dcpdef.h with a DCP_ infront of them.
 *
 * #define 	HI_DRIVE_VOLTS_LOW    			-2.0
 * #define 	HI_DRIVE_VOLTS_HI      			 7.5
 * #define 	LO_DRIVE_VOLTS_LOW    			-3.0
 * #define 	LO_DRIVE_VOLTS_HI      			 5.0
 * #define 	COMPARE_VOLTS_LOW    			-2.5
 * #define 	COMPARE_VOLTS_HI      			 7.5
 *
 */



/* extended range pmu definitions */
#define		EXT_PMU_RESET				0x7C00
#define		EXT_PMU_FORCE_C_RAIL			0x7C10
#define		EXT_PMU_FORCE_V_RAIL			0x7C10
#define		EXT_PMU_GAIN				0x7C11
#define		EXT_PMU_OFFSET				0x7C12



/* common definitions for the mixed signal test system */

/*
 *  The following support register object io_rly_reg (0xb0xx,
 *  eronously called 2B) (R/W)
 *
 *  Note: Must do seperate writes to program both utility pin relays.
 *
 *  Note: The I/O and fixture relay have a busy bit, but in register
 *        (0x7da1) relay_override_reg.
 *
 *  These defines are used when writing io_rly_reg.
 *
 *  These are defined in lt.h
 *
 * OPEN_DUT  - open fixture and IO relays (also
 * CLOSE_DUT - close fixture and IO relays
 *
 * OPEN_PMU  - open PMU and pin bus relays
 * CLOSE_PMU - close PMU and pin bus relays
 */

#define UTILITY_TO_PMU_RELAY_OPEN         0x0020
#define UTILITY_TO_PMU_RELAY_CLOSE        0x0030

#define UTILITY_TO_COMPARATOR_RELAY_OPEN  0x0040
#define UTILITY_TO_COMPARATOR_RELAY_CLOSE 0x0050

/*
 *  These defines are used when decoding the readback from io_rly_reg.
 */

#define DUT_RELAY_CLOSED                      0x01
#define PMU_RELAY_CLOSED                      0x02
#define UTILITY_TO_COMPARATOR_RELAY_CLOSED    0x20
#define UTILITY_TO_PMU_RELAY_CLOSED           0x40


/* definitions used in correction file loading that match */
/* calibration data stored in the calibration file (DO NOT CHANGE) */
#define MAX_MT_CAL_SM		8

#define ACP_PINGROUP_TYPE	1
#define AWG_PINGROUP_TYPE	2
#define DCP_PINGROUP_TYPE	3
#define LFACP_PINGROUP_TYPE	4
#define LFAWG_PINGROUP_TYPE	5

#define MAX_SC_MODES		8
#define MAX_SC_MISC		8
#define MAX_SC_SETUP		8
#define MAX_SC_AUX		8
#define MAX_SC_INST		8
#define MAX_SC_STATUS		4
#define MAX_SC_TRIG		8
#define MAX_SC_FLAG		4

#define MAX_ACP_DIFF_CHANNELS	4
#define MAX_ACP_CHANNELS	8
#define MAX_ACP_FILTERS		3
#define MAX_ACP_GAIN_RANGES	6
#define MAX_ACP_ATTENS		3
#define MAX_ACP_VARIGAINS	17
#define MAX_ACP_MV_STEPS	35
#define ACP_PINS_PER_CHANNEL    2

#define MAX_AWG_ATTENS		32
#define MAX_AWG_OPTIMIZERS	2
#define MAX_AWG_FILTERS		4
#define MAX_AWG_LOADS		2

#define MAX_DCP_CHANNELS	8
#define MAX_DCP_MODES		2

#define MAX_PMU_RANGES		8
#define MAX_FC_RANGES		6

/*
 * Used to index into 'cd_loaded->corr_tbl[station-1].pg_correction[pingroup].awg_pg.superclock_deskew.run'
 *                                                                            ^^^
 * [Note: see superclock_skew_offset() in prim_superclk.c].
 *
 *   AWG_NO_N  =  AWG_LO_NOISE, NO_FILTERING
 *   AWG_NO_D  =  AWG_LO_DIST,  NO_FILTERING
 *   AWG_BL_N  =  AWG_LO_NOISE, FILTER_63_2KHZ, FILTER_20KHZ, FILTER_6_32KHZ, FILTER_2KHZ, FILTER_200KHZ
 *   AWG_BL_D  =  AWG_LO_DIST,  FILTER_63_2KHZ, FILTER_20KHZ, FILTER_6_32KHZ, FILTER_2KHZ, FILTER_200KHZ
 *   AWG_30_N  =  AWG_LO_NOISE, FILTER_30MHZ
 *   AWG_30_D  =  AWG_LO_DIST   FILTER_30MHZ
 *   AWG_1_5N  =  AWG_LO_NOISE  FILTER_1_5MHZ
 *   AWG_1_5D  =  AWG_LO_DIST   FILTER_1_5MHZ
 */
#define AWG_NO_N  0
#define AWG_NO_D  1
#define AWG_BL_N  2
#define AWG_BL_D  3
#define AWG_30_N  4
#define AWG_30_D  5
#define AWG_1_5N  6
#define AWG_1_5D  7

/* definitions for the local clock skew source, This section is valid
 * for all ACP, AWG, and DCP boards.  */
#define		SKEW_FROM_RUN				0x0000
#define		SKEW_FROM_TRIGGER			0x4000
#define		RESTART_WITH_INITIAL_VALUE		0x8000
#define		RESTART_WITH_CURRENT_VALUE		0x0000
#define		LOAD_IV					0x0001
#define		OUTPUT_DATA_SELECT			0x0002

/* definitions for the local clock run control */
#define		SYSTEM_RUN				0x0000
#define		LOCAL_RUN				0xC000
#define		DISABLE_RUN				0x8000




/* typedef for 32 bit union that holds all data types */

typedef union {
    char            ch;
    unsigned char   uch;
    short           sh;
    unsigned short  ush;
    long            ln;
    unsigned long   uln;
    float           fl;
}               CP_ANYTYPE;

/* define constant to use in DCP, ACP, and AWG primitives */
#define     BOARD_MASK             0x00000FFF
#define 	INFO_MASK              0x00FFF000

/* get rid of #ifndef and define when prim_awg_pg.c has get rib of INFO_MASK,
 * and AWG_PIN_CHECK(), and move config.h before mt.h.
 *
 */

#ifndef AWG_CHANNEL
#define AWG_CHANNEL 0x00000002
#define AWG2_CHANNEL 0x0000000a
#define AWG1A_CHANNEL 0x0000000b
#endif

/* macro defintions, share to other primitives. */

/* check (a), returns TRUE  if a is a digital capture pin. */
#define DCP_PIN_CHECK(a) \
((get_binary_pin_config_data(test_head(),(a)) & BOARD_MASK) == DCP_CHANNEL)


/* check (a), returns TRUE  if a is an analog capture pin. */
#define ACP_PIN_CHECK(a) \
((get_binary_pin_config_data(test_head(),(a)) & BOARD_MASK) == ACP_CHANNEL)

/* Check (a), returns TRUE if is an LFACP1 pin. */
#define LFACP1_PIN_CHECK(a) \
((get_binary_pin_config_data(test_head(), (a)) & INFO_MASK) == LF_ACP1_TYPE)

/* check (a), returns TRUE  if a is a hf analog capture pin. */
#define HFACP_PIN_CHECK(a) \
(ACP_PIN_CHECK(a) && !LFACP1_PIN_CHECK(a))


/*
 *      AWGs
 */

/* Check (a), returns TRUE if a is an LF AWG pin. */
#define LFAWG1_PIN_CHECK(a) \
((get_binary_pin_config_data(test_head(), (a)) & INFO_MASK) == LF_AWG1_TYPE)

/* check (a), returns TRUE  if a is an AWG1 pin */
#define AWG1_PIN_CHECK(a) \
((get_binary_pin_config_data(test_head(),(a)) & BOARD_MASK) == AWG_CHANNEL)

/* check (a), returns TRUE  if a is an AWG1A pin */
#define AWG1A_PIN_CHECK(a) \
((get_binary_pin_config_data(test_head(),(a)) & BOARD_MASK) == AWG1A_CHANNEL)

/* check (a), returns TRUE  if a is an AWG2 pin */
#define AWG2_PIN_CHECK(a) \
((get_binary_pin_config_data(test_head(),(a)) & BOARD_MASK) == AWG2_CHANNEL)

/* check (a), returns TRUE  if a is any AWG pin (HF or LF) */
#define AWG_PIN_CHECK(a) \
(AWG1_PIN_CHECK(a) || AWG1A_PIN_CHECK(a) || AWG2_PIN_CHECK(a))

/* check (a), returns TRUE  if a is an HF AWG pin */
#define HFAWG_PIN_CHECK(a) \
(AWG_PIN_CHECK(a) && !LFAWG1_PIN_CHECK(a))

/*
 *      RF
 */

/* check (a), returns TRUE  if a is a Radio Frequeny pin. */
#define RF_PIN_CHECK(a) \
((get_binary_pin_config_data(test_head(),(a)) & BOARD_MASK) == RF_CHANNEL)

#endif

/* The following 'define' should be removed before the official MT release */
/* They are here to help the transition from the old names to the new names*/

#define AWG_CHANNEL_BY_PINLIST	AWG_CHANNEL_BY_PINS	/* obselete */
#define	AWG_UTILITY_TO_CAL_IN	AWG_UPIN_TO_CAL_IN	/* obselete */
#define	AWG_CAL_OUT_TO_UTILITY	AWG_CAL_OUT_TO_UPIN	/* obselete */
#define	AWG_COMMON_TO_UTILITY	AWG_COMMON_TO_UPIN	/* obselete */
#define	AWG_CAL_REF_DAC_TO_UTILITY AWG_CAL_REF_DAC_TO_UPIN	/* obselete */
#define	MOD_UTILITY		MOD_UPIN	/* obselete */
#define	CAL_IN_UTILITY		CAL_IN_UPIN	/* obselete */
#define	CAL_REFV_LOW_UTILITY	CAL_REFV_LOW_UPIN	/* obselete */
#define	CAL_REFV_HIGH_UTILITY	CAL_REFV_HIGH_UPIN	/* obselete */

#define MOD_REFERENCE_VOLTAGE	MOD_DISCONNECT	/* obselete */
