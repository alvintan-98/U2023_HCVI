/* %I% %E% %U%   */

#ifndef AWGDEF_H_INCLUDED
#define AWGDEF_H_INCLUDED

/*-------------------------------------------------------------------------
 *  Copyright (C) 1993,1996 Credence Systems Corporation
 *  All rights reserved.
 *
 *  %P%
 *  %I%
 *  %E% %U%
 *
 *-------------------------------------------------------------------------
 */

#include "prim_types.h"

/***************************************************************************/
/***************************************************************************/
/*                                                                         */
/*   	    Common definitions for the AWG software modules.               */
/*                                                                         */
/***************************************************************************/
/***************************************************************************/

#ifndef NULL
#define NULL 0L
#endif

/* NULL pointer definitions */
#define		EMPTY_VOID_FUNCTION_PTR		(void(*)())NULL

#define		WORDS_PER_PACKET		4

/* arm sequence data words */
/* #define		ARM_AWG_WORD_1			0x0030 for HF */
#define		ARM_AWG_WORD_1			0x0034 /* for LF */
#define		ARM_AWG_WORD_2			0x0010
#define		ARM_AWG_WORD_3			0x0000
#define		ARM_AWG_WORD_4			0x0020
#define		ARM_AWG_WORD_5_WITH_LOOP	0x0424
#define		ARM_AWG_WORD_5_WITHOUT_LOOP	0x0420

#define		AWG_PIN_TRIGGER_OUT		0x0008

#define		AWG_ARM_PIPE_FILL_CLOCKS	7

#define		NO_PACKETS			0
#define		ONE_PIN				1
#define		AWG_IS_STARTED			0x0400

#define		ZERO_DELAY			0.0
#define		ZERO_CYCLE			0.0
#define		DAC_CORRECTION_DELAY		0.0005

#define		ENABLE_AWG			0x3500
#define		DISABLE_AWG			0x3500
#define		DISABLE_SLOT_SELECT		0x3500

#define		CLEAR_PASS_GATE			0x0000
#define		SET_PASS_GATE			0x0001

#define		CLEAR_FLAG			0x0000
#define		SET_FLAG			0x0001

#define 	CLEAR_INTERRUPTS		0x0000

#define		DISABLE_MEMORY_WRITE	0x0000
#define		ENABLE_MEMORY_WRITE		0x0002

#define		MAX_HF_WAVEFORM_MEMORY	0x00020000
#define		MAX_LF_WAVEFORM_MEMORY	0x00100000



#define		CORRECTION_DAC_DELAY		0.00050

#define		MOD8_MIN_LENGTH			3
#define		MOD8_MAX_LENGTH			0xFF


#define		MAX_WAVEFORM_HEADER_SIZE	BUFSIZ
#define		MAX_PACKET_HEADER_SIZE		BUFSIZ
#define		MAX_HF_PACKET_SIZE			2064	/* Really!! */
#define		MAX_LF_PACKET_SIZE			65538	/* Really!! */

#define		THRESHOLD_FLAG			0x0008
#define		NOT_ALL_AWG_PINS		0
#define		ALL_AWG_PINS			1

#define		SUPPORTED_PINS			7
#define		DAC_ZERO			0.0
#define		BLUNT_FILTERS			0x0001
#define		SHARP_FILTERS			0x0000
#define		ALL_ATTEN_OUT			0x001F
#define		ALL_ATTEN_IN			0x0000
#define		NO_CONNECTION			0x0000

#define		CORR_FILTER_NONE		0
#define		CORR_FILTER_BLUNT		1
#define		CORR_FILTER_30MHZ		2
#define		CORR_FILTER_1_5MHZ		3
	
#define		MASK_FIRST_20DB			0x000F
#define		MASK_SECOND_20DB		0x0017
#define		MASK_10DB			0x001B
#define		MASK_5DB			0x001D
#define		MASK_2_5DB			0x001E


#define		MAX_WAVE_HEADER			2048

#define		END_OF_STRING			0
#define		RESERVED_AREA			0x0000
#define		EOW				0xFFFF
#define		ARM_AWG_DMA_FOR_WRITE		0x004A
#define		ARM_AWG_DMA_FOR_READ		0x000A
#define		DISARM_AWG_DMA			0xFFF5

#define		MAX_STRING_SIZE			30
#define		FILE_SIZE_FIELD_OFFSET		2
#define		WAVEFORM_SIZE_FIELD_OFFSET	2
#define		MHZ				1.0e6

#define		FIRST_PACKET			1

#define		WRITE_DMA			1
#define		READ_DMA			0

#define		BEGINNING_OF_FILE		0
#define		START_OF_PACKET_SEQUENCE	0
#define		START_OF_WAVEFORM_SEQUENCE	0
#define		START_OF_SEQUENCE		1

#define		AWG_WAIT_BIT	0x0800
#define		AWG_LOOP_BIT	0x0400

#define		WAVEFORM_SEQUENCE_LOADED	-1

#define		FIRST_PACKET_SEQ_POSITION  	1
#define		FIRST_WAVEFORM_SEQ_POSITION  	1
#define		FIRST_PACKET_POSITION		0
#define		FIRST_WAVEFORM_POSITION		0
#define		NO_SEQUENCE_LOADED		0
#define		ONE_SEQUENCE_LOADED		1
#define		ONE_PACKET_SEQUENCE		1
#define		ONE_WAVEFORM_SEQUENCE		1

#define		ALL_ATTENUATORS_OUT		0x001F

/* definitions for the connection readback */
#define		FILTER_CONNECTION		0xFFFF
#define		MODULATOR_CONNECTION		0xFFFE
#define		CAL_IN_CONNECTION		0xFFFD
#define		CAL_REFV_CONNECTION		0xFFFC
#define		OUTPUT_CONNECTION		0xFFFB
#define		PIN_TRIGGER_CONNECTION		0xFFFA


/* definitions for valid and invalid argument checking */
#define		VALID_ATTENUATORS		0xFFE0
#define		VALID_MIN_HIGH_REFV		-12.0
#define		VALID_MAX_HIGH_REFV		12.0
#define		VALID_MIN_LOW_REFV		-1.2
#define		VALID_MAX_LOW_REFV		1.2
#define		VALID_8_BIT_DAC_VALUE		0x00FF
#define		VALID_14_BIT_DAC_VALUE		0x3FFF
#define		VALID_16_BIT_DAC_VALUE		0xFFFF
#define		VALID_REPEAT_COUNT		255
#define		VALID_INTERRUPT_SOURCE		0x0007
#define		VALID_INTERRUPT			0x0003
#define		VALID_COMPARE_ADDRESS		0x0001FFFF
#define		VALID_PACKET_NUMBER		0x07FF
#define		VALID_WAVE_NUMBER		0x00FF
#define		VALID_HF_ADDRESS		0x00021FFF
#define		VALID_LF_ADDRESS		0x00403FFF /* 0x00407FFF for 2 head. */
#define		VALID_PACKET_COUNT		2048
#define		VALID_WAVEFORM_COUNT		255
#define		VALID_TRIGGER_SOURCE		0x0013
#define		VALID_QUALIFIER_SOURCE		0x0013
#define		VALID_ADVANCE_TRIGGER_SOURCE	0x0013
#define		VALID_ADVANCE_QUALIFIER_SOURCE	0x0013
#define		VALID_TRIGGER_MODE		0x0007
#define		VALID_ADVANCE_TRIGGER_MODE	0xFFE7
#define		VALID_QUALIFIER_LATCH_MODE	0xFFE7
#define		VALID_AWG_MIN_CYCLE_LENGTH	5.0e-9
#define		VALID_AWG_MAX_CYCLE_LENGTH	1048575.0e-9
#define		VALID_AWG_MIN_CYCLE_DELAY	3.0e-9
#define		VALID_AWG_MAX_CYCLE_DELAY	1048575.0e-9
#define		VALID_FLAG_SOURCE		0x0007
#define		VALID_FLAG_PATTERN		0x00FF
#define		VALID_MODULATION_SOURCE 	4
#define		VALID_UPIN_SELECTION		31 /* Not include to_common,
						    * tap_cal_in and cal_in
						    * that are readonly
						    * selections, this is bit
						    * mask value.
						    */
#define		VALID_CAL_IN_SELECTION		4
#define		VALID_OUTPUT_SELECTION		8
#define		VALID_CAL_SETUP			0x0007
#define		VALID_OPTIMIZATION		0x0001
#define		VALID_MIN_OFFSET		-5.999268
#define		VALID_MAX_OFFSET		6.0
#define		VALID_MIN_PEAK			0.0
#define		VALID_MAX_PEAK			6.0
#define		VALID_MIN_PK_TO_PK		0.0
#define		VALID_MAX_PK_TO_PK		24.0
#define		VALID_CAL_REF_MIN		-6.0
#define		VALID_CAL_REF_MAX		6.0

#define     VALID_HF_FILE_VERSION     1
#define     VALID_LF_FILE_VERSION     2
#define     VALID_MIN_FILE_VERSION    VALID_HF_FILE_VERSION
#define     VALID_MAX_FILE_VERSION    VALID_LF_FILE_VERSION
#define     VALID_OLD_FILE_FORMAT     0
#define     VALID_NEW_FILE_FORMAT     1
#define     VALID_MIN_FILE_FORMAT     VALID_OLD_FILE_FORMAT
#define     VALID_MAX_FILE_FORMAT     VALID_NEW_FILE_FORMAT


/* definitions for readback data masks */
#define		OPTIMIZATION_MASK		0x0001
#define		CORRECTION_DAC_DATA_MASK	0x0FFF
#define		CYCLE_SOURCE_MASK		0x0080
#define		PACKET_RAM_SELECT		0x00000040
#define		LO_SEQ_ADDR_MASK		0x00003FFF
#define		LO_ADDR_MASK			0x0000FFFF
#define		HI_ADDR_MASK			0xFFFF0000
#define		AWG_STATUS_MASK			0xFF8E
#define		AWG_SM_DAC_DATA_MASK		0x0FFF
#define		AWG_PG_DAC_DATA_MASK		0x3FFF
#define		AWG_CLOCK_MASK			0x1000
#define		TRIGGER_SOURCE_MASK		0x001F
#define		TRIGGER_MODE_MASK		0x0007
#define		LATCH_MODE_MASK			0x0018
#define		ADVANCE_TRIGGER_MODE_MASK	0x0018
#define		LENGTH_MASK			0xFF00
#define		REPEAT_MASK			0x00FF
#define		PACKET_LOAD_CONTROL_DATA_MASK	0xF804
#define		LOW_COMPARE_MASK		0x0000FFFF
#define		HI_COMPARE_MASK			0x00010000
#define		COMPARATOR_ADDRESS_MASK		0x0001FFFF
#define		HI_CMP_MASK			0x0001
#define		LO_ACCESS_ADDR_MASK		0x0000FFFF
#define		HI_ACCESS_ADDR_MASK		0x00030000
#define		HI_MEMACC_MASK			0x0003
#define		PACKET_RAM_ADDRESS_MASK		0x07FF
#define		WAVE_COUNT_MASK			0x00FF
#define		WAVEFORM_MASK			0x0FFF
#define		PACKET_COUNTER_MASK		0x07FF
#define		INTERRUPT_SOURCE_MASK		0x000F
#define		INTERRUPT_MASK			0x0003
#define		FLAG_A_SOURCE_MASK		0x000F
#define		FLAG_A_PATTERN_MASK		0x00FF
#define		FLAG_B_SOURCE_MASK		0x000F
#define		FLAG_B_PATTERN_MASK		0x00FF
#define		NO_MASK				0xFFFF
#define		CAL_MASK			0x000F
#define		UPIN_MASK			0x0001
#define		OUTPUT_MASK			0x0007
#define		PIN_TRIG_MASK			0x0007
#define		OPT_MASK			0x0001
#define		ATTEN_MASK			0x001F
#define		MOD_MASK			0x0001
#define		MOD_SOURCE_MASK			0x001F
#define		FILTER_SEL_MASK			0x0001
#define		SHARP_MASK			0x0001
#define		BLUNT_MASK			0x001F
#define		CAL_RANGE_MASK			0x000E
#define		CAL_SLOPE_MASK			0x000D
#define		DAC_14_BIT_MASK			0x3FFF
#define		DAC_8_BIT_MASK			0x00FF


/*----------------------------------------------------------------------------
 * AWG_ACTIONS: action function structure for AWG file read
 *----------------------------------------------------------------------------
 */

struct awg_actions {
	char  *action_funcName;
	void (*action_error)         (char *);
	void (*action_start)         (void *);
	void (*action_finish)        (void *);
	void (*action_badFinish)     (void *);
	void (*action_setVersion)    (void *, int, int);
	void (*action_setName)       (void *, char *);
	void (*action_setSize)       (void *, int);
	void (*action_setNumPackets) (void *, int);
	void (*action_setAmplitude)  (void *, double);
	void (*action_setOffset)     (void *, double);
	void (*action_setScale)      (void *, double);
	void (*action_setCycles)     (void *, double);
	void (*action_declarePacket) (void *, int, char *, char *, int);
	void (*action_setPacketData) (void *, int, int, int);
	void (*action_sequence)      (void *, int, int, int, int, double);
}; /* AWG_ACTIONS */

/*----------------------------------------------------------------------------
 * ps_ptr: tester-wide packet sequence structure (singly linked list)
 *----------------------------------------------------------------------------
 */

struct	pseq
{
	unsigned short		packet_number;
	double			cycle_length;
	unsigned int		repeat_count;
	BOOLEAN_t		loop_flag;
	BOOLEAN_t 		wait_flag;

	struct pseq		*next;
}; /* TESTER_SEQUENCE */

/*----------------------------------------------------------------------------
 * hfpsbuf: per-instrument packet sequence buffer structure (array
 *	[number_of_sequences]) to be dma'd into the HF hardware
 *----------------------------------------------------------------------------
 */

typedef struct hfpsbuf
{
	unsigned short  seq_start_address;
	unsigned short  repeat_and_length;
	unsigned short  lower_poly;
	unsigned short  upper_poly;
} HF_INSTR_SEQUENCE;

/*----------------------------------------------------------------------------
 * lfpsbuf: per-instrument packet sequence buffer structure (array
 * [number_of_sequences]) to be dma'd into the LF hardware
 *----------------------------------------------------------------------------
 */

typedef struct lfpsbuf
{
	unsigned long  seq_start_address;
	unsigned long  repeat_and_length;
	unsigned long  lower_poly;
	unsigned long  upper_poly;
} LF_INSTR_SEQUENCE;

/*----------------------------------------------------------------------------
 * pi_ptr: tester-wide packet info structure (array [number_of_packets])
 *----------------------------------------------------------------------------
 */

typedef struct 	ptype
{
	unsigned long		length;
	char			*packet_name;
	char			*packet_comment;
	unsigned short		*data_dma_buffer;	/* array [length] */	
} TESTER_PACKET;

/*----------------------------------------------------------------------------
 * tw_ptr: tester-wide waveform data (single linked list)
 *----------------------------------------------------------------------------
 */

typedef struct	twtype
{
	unsigned short   waveform_number;
	int              version;
	int              subver;
	char            *filename;
	char            *waveform_name;

	unsigned long    length;
	TESTER_PACKET   *packet_info;         /* array [number_of_packets] */
	unsigned short   number_of_packets;
	TESTER_SEQUENCE *packet_seq;          /* linked list */
	TESTER_SEQUENCE *seq_tail;            /* end of the packet_seq list */
	unsigned short   number_of_sequences;

	double           min_cycle_time;  /* Min cycle length across all packets. */
	double           max_cycle_time;  /* Max cycle length across all packets. */
	double			offset;
	double			amplitude;
	double			scale;
	double           	cycles;

	struct twtype   *next;
} TESTER_WAVEFORM;

/*----------------------------------------------------------------------------
 * iw_ptr: per-instrument waveform data (single linked list)
 *----------------------------------------------------------------------------
 */

typedef struct	iwtype
{
	TESTER_WAVEFORM *tester_waveform;
	int              divisor;
	unsigned long    waveform_start_address;
	unsigned long   *packet_start_addresses; /* array[num_of_packets] */
	void            *sequence_dma_buffer;    /* array [num_of_sequences] */
	struct iwtype   *next;
} INSTR_WAVEFORM;

/*----------------------------------------------------------------------------
 * i_ptr: per-instrument AWG data structure (array [number_of_awgs])
 *----------------------------------------------------------------------------
 */

typedef struct {
	unsigned short  support_module;
	unsigned short  slot;
	unsigned short  pin;
	BOOLEAN_t       selected;
	short           channel_pair;

	unsigned long   current_load_address;
	long            active_waveform;
	unsigned short  repeat_count;
	INSTR_WAVEFORM *waveforms;
	INSTR_WAVEFORM *wave_tail;
	int             number_of_waveforms;

	/* clock values */
	double          d_clock_delay;
	double          d_clock_cycle;

	/* information not existing in tester hardware */
	double          d_amplitude;
	double          d_offset;
	double          d_reference;
	int             s_load;

} AWG_INSTRUMENT_INFO;

#endif
