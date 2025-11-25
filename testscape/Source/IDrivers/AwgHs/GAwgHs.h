/*
 * Copyright (c) 2002 StepTech Inc.
 * All Rights Reserved
 */
#ifndef G_AWGHS_H
#define G_AWGHS_H

// ========================================================================= 
// Class that holds the the DLL specific - global DSPHS stuff.
// ========================================================================= 


#define AWGHS_NAME				"AWGHS"
#define	AWGHS_NUM_CHANNELS		2

typedef enum
{
	AWGHS_CHAN_1=1,	
	AWGHS_CHAN_2,	
	AWGHS_CHAN_DUAL	
} AWGHS_CHAN;


typedef enum
{
	AWGHS_CLKSEL_EXT_SYS=0,		// External System Clock (coax)
	AWGHS_CLKSEL_EXT_DUT,		// External DUT Clock (direct to ADC sample clock)
	AWGHS_CLKSEL_REF_DUT,		// DUT clock reference 
	AWGHS_CLKSEL_REF_DDS,		// DDS clock reference
	AWGHS_CLKSEL_REF_SYNC_1,	// SyncBus Line 1, reference
	AWGHS_CLKSEL_REF_SYNC_2,	// ... Line 2
	AWGHS_CLKSEL_REF_SYNC_3,	// ... Line 3
	AWGHS_CLKSEL_REF_SYNC_4,	// ... Line 4
	AWGHS_CLKSEL_REF_SYNC_5,	// ... Line 5
	AWGHS_CLKSEL_REF_SYNC_6,	// ... Line 6
	AWGHS_CLKSEL_REF_SYNC_7,	// ... Line 7
	AWGHS_CLKSEL_REF_SYNC_8,	// ... Line 8
	AWGHS_CLKSEL_FIXED_100M,	// Fixed 100MHz High Purity, direct to ADC sample clock)
	AWGHS_CLKSEL_FIXED_80M,		// Fixed 80MHz ....
	AWGHS_CLKSEL_FIXED_66M,		// Fixed 66.666MHz ...
	AWGHS_CLKSEL_NONE,			// No Clock Selected
	AWGHS_CLKSEL_LAST_ENUM
} AWGHS_CLKSEL;					


typedef enum 
{
	AWGHS_INT_CLK_EXT_SYS = 0,	// External System Clock (coax)
	AWGHS_INT_CLK_EXT_DUT,		// External DUT Clock (direct to ADC sample clock)
	AWGHS_INT_CLK_FIXED_100M,	// Fixed 100MHz High Purity, direct to ADC sample clock)
	AWGHS_INT_CLK_FIXED_80M,	// Fixed 80MHz ....
	AWGHS_INT_CLK_FIXED_66M,	// Fixed 66.666MHz ...
	AWGHS_INT_CLK_NONE			// No Clock Selected

} AWGHS_INT_CLOCK;

typedef enum 
{
	AWGHS_REF_CLK_REF_DUT = 0,	// DUT clock reference 
	AWGHS_REF_CLK_REF_DDS,		// DDS clock reference
	AWGHS_REF_CLK_REF_SYNC_1,	// SyncBus Line 1, reference
	AWGHS_REF_CLK_REF_SYNC_2,	// ... Line 2
	AWGHS_REF_CLK_REF_SYNC_3,	// ... Line 3
	AWGHS_REF_CLK_REF_SYNC_4,	// ... Line 4
	AWGHS_REF_CLK_REF_SYNC_5,	// ... Line 5
	AWGHS_REF_CLK_REF_SYNC_6,	// ... Line 6
	AWGHS_REF_CLK_REF_SYNC_7,	// ... Line 7
	AWGHS_REF_CLK_REF_SYNC_8,	// ... Line 8
	AWGHS_REF_CLK_NONE			// No Clock Selected

} AWGHS_REF_CLOCK;

typedef enum 
{
	AWGHS_CONN_DUT_SE_P_A = 0,
	AWGHS_CONN_DUT_SE_N_A,
	AWGHS_CONN_DUT_DIFF_A,
	AWGHS_CONN_DUT_SE_P_B,
	AWGHS_CONN_DUT_SE_N_B,
	AWGHS_CONN_DUT_DIFF_B,
	AWGHS_CONN_ABUS_SE_P,
	AWGHS_CONN_ABUS_SE_N,
	AWGHS_CONN_ABUS_DIFF,
	AWGHS_CONN_CF_SE_P,
	AWGHS_CONN_CF_SE_N,
	AWGHS_CONN_CF_DIFF,
	AWGHS_CONN_COAX_SYS,
	AWGHS_CONN_COAX_USR,
	AWGHS_CONN_NONE,
	AWGHS_CONN_LAST_ENUM
} AWGHS_CONN_TYPE;
	
typedef enum
{
	AWGHS_OFFSET_REF_LOCAL=0,
	AWGHS_OFFSET_REF_GND,
	AWGHS_OFFSET_REF_DUT_A,
	AWGHS_OFFSET_REF_DUT_B,
	AWGHS_OFFSET_REF_NONE,
	AWGHS_OFFSET_REF_NO_CHANGE,
	AWGHS_OFFSET_REF_LAST_ENUM
} AWGHS_OFFSET_REF;


typedef enum
{
	AWGHS_RANGE_1V=0,
	AWGHS_RANGE_250MV,
	AWGHS_RANGE_NONE,	
	AWGHS_RANGE_NO_CHANGE,
	AWGHS_RANGE_LAST_ENUM
} AWGHS_RANGE;
#define AWGHS_NRANGES	2


typedef enum
{
	AWGHS_FILTER_22MHZ=0,
	AWGHS_FILTER_10MHZ,
	AWGHS_FILTER_WIDEBAND,
	AWGHS_FILTER_NONE,
	AWGHS_FILTER_NO_CHANGE,
	AWGHS_FILTER_LAST_ENUM
} AWGHS_FILTER;
#define AWGHS_NFILTERS	3


// Valid Trigger Sources
typedef enum 
{	
	AWGHS_TRIGGER_CPU=0,	// trigger on CPU
	AWGHS_TRIGGER_SYNC_1,	// trigger on SYNCBUS x signal
	AWGHS_TRIGGER_SYNC_2,	// ...
	AWGHS_TRIGGER_SYNC_3,
	AWGHS_TRIGGER_SYNC_4,
	AWGHS_TRIGGER_SYNC_5,
	AWGHS_TRIGGER_SYNC_6,
	AWGHS_TRIGGER_SYNC_7,
	AWGHS_TRIGGER_SYNC_8,	// 
	AWGHS_TRIGGER_SW,		// Arm for future CPU trigger (i.e. Trigger() using _CPU)
	AWGHS_TRIGGER_CHAN_1,	// channel 1 is the trigger source, valid for channel 2 only
	AWGHS_TRIGGER_LIST,		// list mode only, trigger on previous waveform source completion
	AWGHS_TRIGGER_LAST_ENUM
} AWGHS_TRIGGER;

typedef enum
{
	AWGHS_LIST_START_END_OOP,	//start NEXT waveform at CURRENT waveform end, out of phase
	AWGHS_LIST_START_IMM_OOP,	//start NEXT waveform immediately, out of phase
	AWGHS_LIST_START_END_IP,	//start NEXT waveform at CURRENT waveform end, in phase
	AWGHS_LIST_START_IMM_IP,	//start NEXT waveform immediately, in phase
	AWGHS_LIST_STOP_END,		//stop CURRENT waveform at end of memory
	AWGHS_LIST_STOP_IMMEDIATE,	//stop CURRENT waveform immediately
	AWGHS_LIST_LAST_ENUM
} AWGHS_LIST;

typedef enum
{
	AWGHS_SBUS_MSTR_WF_CMPLT=0,
	AWGHS_SBUS_MSTR_MRKR_BIT,
	AWGHS_SBUS_MSTR_LAST_ENUM
} AWGHS_SBUS_MSTR;



typedef enum
{
	AWGHS_OFFSET_LOCAL=0,
	AWGHS_OFFSET_GND,
	AWGHS_OFFSET_NONE,
	AWGHS_OFFSET_NO_CHANGE,
	AWGHS_OFFSET_DUT,
	AWGHS_OFFSET_LAST_ENUM
} AWGHS_OFFSET_TYPE;

typedef enum
{
	AWGHS_RELAY_OPEN = 0,
	AWGHS_RELAY_CLOSE

} AWGHS_RELAY_COMMAND;

typedef enum
{
	AWGHS_DUT_A_POS = 0,
	AWGHS_DUT_A_NEG,
	AWGHS_DUT_B_POS,
	AWGHS_DUT_B_NEG,
	AWGHS_ANALOG2,
	AWGHS_ANALOG4,
	AWGHS_SYS_COAX,
	AWGHS_USR_COAX,
	AWGHS_NUM_OUTPUTS

} AWGHS_OUTPUT_RELAYS;

typedef enum
{
	AWGHS_GROUND = 0,
	AWGHS_DAC_REF,
	AWGHS_REF_DUT,
	AWGHS_AMP_INPUT,
	AWGHS_NUM_OFFSETS

} AWGHS_OFFSET_RELAYS;



// constants
#define AWGHS_MAX_CLOCK_FREQUENCY	125E+006
#define	AWGHS_DEFAULT_CLOCK_FREQ	125E+006
#define AWGHS_MIN_CLOCK_FREQUENCY	 24E+006
#define AWGHS_MEM_SIZE				(4*(1<<19))	// 2M
#define AWGHS_WAVE_NAME_LENGTH		64
#define AWGHS_MAX_TIMEOUT			100.0 // arbitrarilly 100 seconds


#endif
