//
// Copyright (c) 2000 StepTech Inc.
// All Rights Reserved
//
//---------------------------------------------------------------------------
// Class that holds the the DLL specific - global.
//---------------------------------------------------------------------------

#pragma once

#ifndef WIN32 //added for porting to ASLX
#endif // WIN32 //added for porting to ASLX
#include "MSVSDefs.h"

#define  OEMTESTER_VERSION 0x00010000   // File version common to all objects.
                                        // Lower 16 bits used for by objects.
#define INVALIDSLOT 0xFFFFFFFF
#define INVALIDPIN  0xFFFFFFFF

#define STEPREGBYTE unsigned char
#define STEPREG unsigned short
#define STEPDATA double

#define OEM_BOXES           224				//	was 16; changed by 157781 due to valgrind issue
#define OEM_CAGES            4
#define OEM_HSS_CAGES        8
#define OEM_TESTHEAD_SLOTS  32
#define OEM_TOTAL_SLOTS     (OEM_CAGES     * OEM_TESTHEAD_SLOTS)
#define OEM_TOTAL_HSS_SLOTS (OEM_HSS_CAGES * OEM_TESTHEAD_SLOTS)
#define MAX_CAGE_SLOTS      22
#define ACTUAL_TESTHEAD_SLOTS  22
#define TESTHEAD_BOX        15

#define HSS_BOX_NUMBER 256

#define SBBSLOT 0   // Cage 1
#define SBASLOT 1   // Cage 1
#define SEQSLOT 31
#define PMUXSLOT 196 //Cage 6 or 7 ? slot 4 

inline UINT BackPlaneSlotForCageSlot (UINT slot) {return (slot / OEM_TESTHEAD_SLOTS) * OEM_TESTHEAD_SLOTS;}
inline UINT SbaSlotForCageSlot (UINT slot) {return ((slot / OEM_TESTHEAD_SLOTS) * OEM_TESTHEAD_SLOTS) + 1;}
inline UINT OviSlotForCageSlot (UINT slot) {return ((slot / OEM_TESTHEAD_SLOTS) * OEM_TESTHEAD_SLOTS) + 2;}

#define MAX_SEQUENCES 200
#define MAX_SEQ_NAME   50
#define SEQUENCER_MEMORY  0x00008000	// Smallest memory size on sequencer.
#define SEQUENCER_ADDRESS 0x00040000	// Maximum memory on sequencer.

#define MAX_MEASURE_TAGS 512
#define TAG_SLOT_BIT     25
#define TAG_PIN_BIT      16

#define RUNTEST_FROM_VC         1
#define RUNTEST_FROM_TESTSCAPE  2
#define DEBUG_TERMINATION     666       // Run Test Interprocess communication codes.
#define UPDATE_DEBUG_DTO        4
#define UPDATE_USER_CONFIG      5

// The following enums had order dependencies.
// If you insert new entries or reorder these values you
// will have to make corresponding changes to GUI string tables.

typedef enum
{
    STEPBUS_UNDEFINED = -1, // spr132830 lmullen
    STEPBUS_SIM = 0,
    STEPBUS_1,
    STEPBUS_2
} CX_BUS_TYPE;

typedef enum
{
    CAGE_0 = 0,
    CAGE_1,
    CAGE_2,
    CAGE_3,
    CAGE_4
} SINGLE_CAGE;

inline SINGLE_CAGE CageForSlot (UINT slot)        {return (SINGLE_CAGE) (slot / OEM_TESTHEAD_SLOTS + 1);}
inline UINT    SbaSlotFromCage (SINGLE_CAGE cage) {return ((cage - 1) * OEM_TESTHEAD_SLOTS + 1);}

typedef enum
{
    CAGES_0 = 0,
    CAGES_1,
    CAGES_2,
    CAGES_12,
    CAGES_3,
    CAGES_13,
    CAGES_23,
    CAGES_123,
    CAGES_4,
    CAGES_14,
    CAGES_24,
    CAGES_124,
    CAGES_34,
    CAGES_134,
    CAGES_234,
    CAGES_1234
} MULTI_CAGE;

typedef enum
{
    TESTER_STATE_IDLE = 0,          // Used to communication and display tester status.
    TESTER_STATE_RUNNING,
    TESTER_STATE_INITIALIZING,
    TESTER_STATE_NOTLOADED,
    TESTER_STATE_SUSPENDED,
    TESTER_STATE_SPARE1,
    TESTER_STATE_SPARE2,
    TESTER_STATE_SPARE3   
} TESTER_STATE;

typedef enum
{
    TESTER_MODE_SINGLE = 0,
    TESTER_MODE_CCV,
    TESTER_MODE_DEBUG,
    TESTER_MODE_HANDLER,
    TESTER_MODE_LOOP,
    TESTER_MODE_SPARE1
} TESTER_MODE;

/* Any new tester type must go on the end */
typedef enum
{
    SYS_CX = 0,
    SYS_POKY,
    SYS_RX,
    SYS_EX,
    SYS_DX,    
    SYS_UNKNOWN,
    SYS_ANYCX,
    SYS_MX,
    SYS_MX20C,
    SYS_ASLX
} SYS_TYPE;

#define SYS_COBRA   SYS_EX  // StepTech Legacy
#define SYS_DMX     SYS_DX
#define SYS_AMX     SYS_RX
#define SYS_CXE     SYS_EX  // LTX Legacy
#define SYS_CXD     SYS_DX
#define SYS_CXR     SYS_RX

typedef enum
{
    BOX_EMPTY = 0,
    BOX_TESTHEAD,
    BOX_UNKNOWN,
    BOX_UNUSED1,
    BOX_UNUSED2,
    BOX_UNUSED3,
    BOX_SME,
    BOX_METERMAN,
	BOX_GPIB,		// Bus Controller treated as a box on the bus
	BOX_RFGEN,
    BOX_MAX
} BOX_TYPE;

//NOTE:  IMPORTANT!!!!!
//If add a new instrument to this struct you MUST change add the instrument
//in the same place in the boardReference struct located in InstrumentConfig.cpp
//Add new instruments ONLY in the specified location (see comment at end of
//the list).
typedef enum
{
    TH_SLOT_EMPTY = 0,
    TH_SLOT_SBB,
    TH_SLOT_SBA,
    TH_SLOT_SSBA,
    TH_SLOT_OVI,
    TH_SLOT_DSP,
    TH_SLOT_DIG,        // Dsp Rider
    TH_SLOT_AWG,        // Dsp Rider
    TH_SLOT_DPC2,
    TH_SLOT_DPC,
    TH_SLOT_DSQ,
    TH_SLOT_DDP,        // Subsystem
    TH_SLOT_RFTRAY,
    TH_SLOT_TMU_RIDER,
    TH_SLOT_VI16,
    TH_SLOT_FCS,
    TH_SLOT_HVDP,
    TH_SLOT_DIGHR,      // Dsp Rider
    TH_SLOT_AWGHR,      // Dsp Rider
    TH_SLOT_DIGHS,
    TH_SLOT_SBC,
    TH_SLOT_RF16,       // Odd
    TH_SLOT_RF16_EVEN,
    TH_SLOT_DSPHR,      // ???
    TH_SLOT_HVVI,
    TH_SLOT_AWGHS,
    TH_SLOT_PPVI,
    TH_SLOT_PECFX,
    TH_SLOT_TMBDFX,
    TH_SLOT_FACFX,      // FX Rider
    TH_SLOT_REFCLKFX,   // FX Rider
    TH_SLOT_TMUFX,      // FX Rider
    TH_SLOT_LTXFX,      // Subsystem
    TH_SLOT_HCOVI,
    TH_SLOT_DIGHSB,
    TH_SLOT_VI16B,
    TH_SLOT_AWGHSB,
    TH_SLOT_FEMCON,
    TH_SLOT_QTMU,   
    TH_SLOT_RFEXP,		//	scalar expander
    TH_SLOT_QFVI,
    TH_SLOT_PECHV,
    TH_SLOT_PECHS,
    TH_SLOT_PECHD,
    TH_SLOT_DCTM,
    TH_SLOT_AXIA,    // ASLx Instrument Adapter
    TH_SLOT_PMUX,    // ASLx Pocket Mux
    TH_SLOT_DVM_CHCD,
    TH_SLOT_VS1K,
    TH_SLOT_HSIO,
    TH_SLOT_PADPS1,
    //---------------------------------------------------
    //NOTE:  Add new instruments ABOVE this line.  Do NOT change the order
    //or put new instruments in the middle of the existing list!  This has
    //been shown to break the cal files and inventory checker on existing
    //instruments.
    TH_SLOT_PECUNKNOWN,
    TH_SLOT_UNKNOWN,
    TH_SLOT_MAX
} TESTHEAD_SLOT_TYPE;


// Calibration tables in string table IDS_CCVVTYPES
typedef enum
{
    CCV_CHECKER = 0,
    CCV_CALIBRATION,
    CCV_VERIFY,
    CCV_TEST,   //added for UNIX support
    CCV_NC,      //added for UNIX support
    CCV_FXDIAG = 256 // flag for FX support
} VERIFY_TYPE;

// CCV status.
typedef enum
{
    CCV_FAILED = 0,
    CCV_PASSED,
    CCV_ABORTED,
    CCV_NOT_RUN,
    CCV_INCOMPLETE,
    CCV_NONE
} CCV_STATE;

// SyncBus Control Lines
typedef enum {
    SYNCBUS_LINE_1 = 0,
    SYNCBUS_LINE_2,
    SYNCBUS_LINE_3,
    SYNCBUS_LINE_4,
    SYNCBUS_LINE_5,
    SYNCBUS_LINE_6,
    SYNCBUS_LINE_7,
    SYNCBUS_LINE_8,
    SYNCBUS_LINE_DISABLED,
	NUM_SYNCBUS_LINES = SYNCBUS_LINE_DISABLED
} SYNCBUS_LINE;

// Analog bus lines
typedef enum {
    ABUS_LINE_1 = 0,
    ABUS_LINE_2,
    ABUS_LINE_3,
    ABUS_LINE_4
} ABUS_LINE;

// Calibration bus lines
typedef enum {
    CAL_FORCE_HIGH = 0,
    CAL_FORCE_LOW,
    CAL_SENSE_HIGH,
    CAL_SENSE_LOW
} CAL_BUS_LINE;

// SBA SyncBus Sources
typedef enum
{
    SBA_SS_CPU = 0,
    SBA_SS_TMU,
    SBA_SS_TRIGGER
} SBA_SYNC_SOURCE;

typedef enum
{
    SBA_TRIGGER_1 = 0,
    SBA_TRIGGER_2,
    SBA_TRIGGER_3,
    SBA_TRIGGER_4
} SBA_TRIGGER;

// Sequencer Triggers
#define SEQ_TRIGGER_1 SYNCBUS_LINE_1
#define SEQ_TRIGGER_2 SYNCBUS_LINE_2
#define SEQ_TRIGGER_3 SYNCBUS_LINE_3
#define SEQ_TRIGGER_4 SYNCBUS_LINE_4
#define SEQUENCER_TRIGGER SYNCBUS_LINE

typedef enum {
    SEQ_TIMER_1 = 0,
    SEQ_TIMER_2
} SEQUENCER_TIMER;

typedef enum {
    ITYPE_NONE = 0,
    ITYPE_CHANNEL,
    ITYPE_PIN,
    ITYPE_PORT,
    ITYPE_UNKNOWN
} INSTRUMENT_TYPE;

typedef struct
{
    UINT slot;
    UINT pin;
    UINT pin0;          // Driver internal use.
    BOOL done;          // Driver internal use.
    UINT delaySteps;
    double endVoltage;
    double stepVoltage;
    double stepTime;
} ViPinPowerSequence;

//This enum used in SelectAnalogBus3Source(PMUX_ABUS3_SOURCE_e abus3_select) function.
//All (except PMUX_NONE) close the analog bus 3 relay, in addition to the MUX selection.
typedef enum 
{
	PMUX_DUT_P16       = 0x10,
	PMUX_DUT_P50       = 0x11,
	PMUX_DUT_P65       = 0x12,
	PMUX_BACKPLANE_P65 = 0x13,
	PMUX_DUT_P24       = 0x14,
	PMUX_BACKPLANE_P24 = 0x15,
	PMUX_DUT_P12       = 0x16,
	PMUX_DUT_M16       = 0x17,
	PMUX_DUT_M65 	   = 0x18,
	PMUX_BACKPLANE_M65 = 0x19,
	PMUX_DUT_M50       = 0x1A,
	PMUX_BACKPLANE_M50 = 0x1B,
	PMUX_DUT_M24       = 0x1C,
	PMUX_BACKPLANE_M24 = 0x1D,
	PMUX_NONE          = 0x0F,	//select GROUND and Open the analog bus 3 relay
	PMUX_GROUND        = 0x1F
}PMUX_ABUS3_SOURCE_e;

typedef enum 			// PM Card Registers
{
	System0 				=   0x00,	// read = 0x0500(1280 Decimal) - Board base part number
	System1 				=   0x01,	// read/write = FW revision and EEPROM/Temperature sensor control register
	Measure_Switch_Control	=   0x08,	// read/write = Analog_Bus_3 relay control, power multiplexer
	SW_Resets 		        =   0x09,	// write = MUX 20/24, CPLD reset, self clearing.
	Dut_Site_On_Status 		=   0x0A,	// read = Reflects the DUT_SITE_ON status
}PM_REG_ID_e;

#define CPLD_FW_VERSION		        0xFF00
// SW_Resets register 
#define MUX20_RST		    		0x0001	// 1 - reset
#define MUX24_RST		    		0x0002
#define CPLD_RST		    		0x0004

#ifdef __cplusplus          /* This allows for CLevel APIs with the Instrument Drivers. */
#define C_DRIVER_API extern "C"
#else
#define C_DRIVER_API extern
#endif

