// File:		HANDDEFS.H
// Revision:	NT 3.01a	NEW
//
// This file contains the definitions, enums and structures related to handlers.
// It had to be separated from the handler classes to avoid entangled #include
// files between the UI and the test side.

#ifndef INC_HANDDEFS_H
#define INC_HANDDEFS_H


#define MAX_VALID_PIN_NO	31
#define MAX_LATCHED_PIN_NO	3
// ************************************************************************
// Handler Definitions, structures and enums
// ************************************************************************

// Handler Information:
//PSG 6-30-04 #define HANDLER_IP		0x0328	// Interface card handler input port
//#define HANDLER_OP_1	0x0328	// Interface card handler output port 1
//#define HANDLER_OP_2	0x032A	// Interface card handler output port 2
/* When the bit below is set TRUE in the handler_op array and put out
   INVERTED to HANDLER_OP_2 (Pin 2 of U5 of the Interface Card is set HIGH),
   the 7474 flip flop will latch on a rising edge of SOT_LOOK.
   When the bit below is set FALSE, the flip flop latch on a falling edge.
*/
#define SOT_EDGE_POLARITY_SELECTION		0x0001
/* When the bit below is set TRUE in the handler_op array and put out
   INVERTED to HANDLER_OP_2 (Pin 9 of U5 of the Interface Card is set HIGH),
   the 7474 flip flop will latch on a rising edge of SOT_LOOK.
   When the bit below is set FALSE, the flip flop latch on a falling edge.
*/
#define SYNC_SOT_EDGE_POLARITY_SELECTION		0x0001
/* When the bit below is set TRUE in the handler_op array and put out
   INVERTED to HANDLER_OP_2 (Pin 9 of U5 of the Interface Card is set HIGH),
   the 7474 flip flop will latch on a rising edge of EOW_LOOK.
   When the bit below is set FALSE, the flip flop latch on a falling edge.
*/
#define EOW_EDGE_POLARITY_SELECTION		0x0008
/* When the bit below is set TRUE in the handler_op array and put out
   INVERTED to HANDLER_OP_2 (Pin 9 of U5 of the Interface Card is set HIGH),
   the 7474 flip flop will latch on a rising edge of EOW_LOOK.
   When the bit below is set FALSE, the flip flop latch on a falling edge.
*/
#define RETEST_EDGE_POLARITY_SELECTION	0x0008
/* When the bit below is set TRUE in the handler_op array and put out
   INVERTED to HANDLER_OP_2 (Pin 5 of U5 of the Interface Card is set HIGH),
   the latched data (the two 7474 flip flops) is presented onto the bus when
   HANDLER_IP is used for a read.
   When the bit below is set FALSE, IN0 - IN3 is present on the bus.
*/
/* When the bit below is set TRUE in the handler_op array and put out
   INVERTED to HANDLER_OP_2 (Pin 5 of U5 of the Interface Card is set HIGH),
   the latched data (the two 7474 flip flops) is presented onto the bus when
   HANDLER_IP is used for a read.
   When the bit below is set FALSE, IN0 - IN3 is present on the bus.
*/
#define INPUT_EDGE_SELECTION_BIT	0x0002
// Writing a 1 to this bit position in HANDLER_OP_2 resets the latched data
// in the 7474 flip flops.
#define RESET_LATCHED_SOT_EOW		0x0004
#define LATCH_SOT_BIT				0x0002	// Active Low  in HANDLER_IP
#define LATCH_EOW_BIT				0x0008	// Active Low  in HANDLER_IP
#define LASER_BLAST_OVER			0x0010	// Active High in HANDLER_IP

#define LONG_WAIT					650000	// Ticks, 650mS
#define SHORT_WAIT					50000	// Ticks, 50mS

enum
{
	SOT_EOW_EDGE_SELECTED,
	IN0_IN3_INPUT_SELECTED,
};

enum
{
	POSITIVE_LOGIC,
	NEGATIVE_LOGIC
};

enum
{
	HEX_BINNING,
	BCD_BINNING,
	PARALLEL_BINNING,
	BINARY_BINNING,
};

enum
{
	SOT_WAIT,
	EOW_WAIT,
};

enum
{
	EDGE_TRIGGERED,
	LEVEL,
};

struct handler_pin
{
	char			logic;			// TRUE or FALSE logic
	char			latched;  		// For SOT and EOW only.
	char			pin_no;
};

struct binning_info
{
	char			type;		// Hex, BCD, or Parallel
	char			pins[8];    // Hex = 4 pins, BCD = 5 pins, Par. = 8 pins
};

struct pin_location
{
	unsigned short	address;
	unsigned short	bit_pos;
};

enum	// Handler Setup Line ENUMS
{
	HANDLER_SETUP_NO_LEVEL_CHANGE,
	HANDLER_SETUP_SET_HIGH,
	HANDLER_SETUP_SET_LOW,
};

struct handler_setup_line
{
	char			line_used;			// TRUE/FALSE if this line used
	char            wait_for_sot;		// Should we wait for SOT
	char			wait_for_eow;		// Should we wait for EOW
	unsigned short	eot_level;			// Use ENUMS above
	unsigned short	binning_level;		// Use ENUMS above
	unsigned short	delay;				// Delay at end of line
};

// NT Note: Don't want to change the size of this structure because
// the information is stored in the \ASL\CONFIG\HANDLER.PIN file as
// a series of handler_info structures. Initially, I'd like to use
// this file until Vince can create an NT version for CORE and SIMPLE
// handlers. Until then, we have this file.
#define MAX_HANDLER_NAME_SIZE 16
struct handler_info
{
	char			handler_name[MAX_HANDLER_NAME_SIZE];
	handler_pin		sot;
	handler_pin		eot;
	handler_pin		eow;
	handler_pin		bin;
	binning_info	binning_def;
	unsigned short	eot_start_time;     // delay time before sending EOT
	unsigned short	eot_end_time;       // delay time after sending EOT
	unsigned short	bin_start_time;     // delay time before binning
	unsigned short	bin_end_time;       // delay time after binning
	handler_setup_line	setup[10];
	char			wafer_handler;		// TRUE handler deals with wafers
	unsigned char	no_of_sites;		// 1 Default, X for Multi Site
	// 21st Jan 1998	unsigned char	*active_sites;		// Sites That Are Active
	// Beg I've used the <active_sites> pointer which is useless when read from
	// the handler definitions file to hold some new info from HANDLER.EXE.
	// active_sites put in virtual handler
	struct
	{
		char			incoming_retest : 1; // Not used at moment
		handler_pin     retest_pin;
	} retest;
};

// Now to define the structure that the current handler in TEST.EXE will
// use
// Two basic categories of handlers:
//      CORE Handlers are provided by TMT, are more complex and need specific logic
//      SIMPLE Handlers use the Parallel handler (using the TMT Interface Card)
//          and allow the customer to define the pin assignements, etc.
enum
{
    CORE_HANDLER,
    CUSTOM_HANDLER,
	NO_HANDLER_CATEGORY_ASSIGNED
};

// Types of handlers
/*
enum
{
// @@** [ADD NEW HANDLER HERE] do not delete this line
	MANUAL,
	MANUAL_CONTINUOUS,
	GSI_M310,
	SYMTEK_MULTI,
	MT9308_HANDLER,
	EG_2001_HANDLER,
	MCT_5100_HANDLER,
	MT8588_HANDLER,		
	SIMCA_SOT23,
	MCT_TAPESTRY,
	FICO,
// ADD NEW HANDLERS HERE
	INTERFACE_CARD
};
*/
#ifndef HANDLER_BLDR_EXE
	#include "handlist.h"
#endif

#define MTC_5001_HANDLER	MCT_5100_HANDLER
#define UNDEFINED_HANDLER	-1

#define STOP_TRIM_BIT		1	// Bit in HANDLER_OP_1

enum
{
	TRIMMED_OK,				// General OK
	TRIMMED_TO_CUT_OFF,		// trimmed to cut-off (GSI reached end-of-trim)
	TRIMMED_TO_TARGET,		// trimmed to target (stop pulse sent)

	M310_ERRORS,			// Below are error returns

	TMT_TRIM_ERROR,			// TMT trim error (no end-of-trim, etc.)
	AUTO_RUN_ABORTED,		// abort_auto_run already TRUE
	M310_TRIM_ERROR,		// M310 returned trim error
	NO_TRIGGER_PULSE,		// TMT trim error: no trigger pulse from M310
	KEYBOARD_HIT,			// TMT trim error: keyboard hit detected
	NOT_M310,				// TMT trim error: current_handler not M310
	NO_TRIM_CODE,			// User not supplied trim code
};

enum
{
	TRIM_TYPE,
	RETRIM_TYPE
};

// <trim> function directions
enum
{
	TRIM_LINK,
	TRIM_VALUE_UP,
	TRIM_VALUE_DOWN,
	TRIM_REF_UP,
	TRIM_REF_DOWN
};

// Light Tower Colors
enum
{
	COLOR_RED,
	COLOR_BLUE,
	COLOR_WHITE
};

struct core_handler_def 
{
    char    handler_name[MAX_PATH];
    char    handler_type;
};

#endif INC_HANDDEFS_H