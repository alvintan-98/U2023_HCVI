/*
 * Copyright (c) 2004 LTX Corporation.
 * All Rights Reserved
 */

#include "AwgHsb/AwgHsbIDriver.h"

#define AWGHSBCK_AUTONUM	-10000 // Obsolete
#undef  AUTONUM
#define AUTONUM	-10000

// Global Variables

extern UINT g_firstBoardSlot;
extern UINT g_slot;
extern UINT g_sbaSlot, g_pmuSlot;
extern BOOL g_factoryTestMode;

extern bool g_testChan1;         
extern bool g_testChan2;         
extern bool g_verbosemode;
extern bool g_stopOnError;
extern int g_maxErrors;
extern int g_dlogTestNum;
extern char *g_awgSlot;
extern bool g_initialized;
extern bool g_testPassed;

extern StiAwgHsbBoard *g_board;
extern CCV_STATE       g_calibrationState;

extern UINT g_pmuChan1;
extern UINT g_pmuChan2;
extern bool g_sysPhx;

struct CHKFUNCTION
{
  char *f_name;						// Function name
  int dlogNumber;					// DataLog test number
  int (*func)(UINT slot);	// Function (pointer) to invoke
};

// Utility Function Declarations

extern UINT GetSlotNumber();

// WxS2A Channel Type Definitions

#define DSPHSB_CH_1									0
#define DSPHSB_CH_2									1

// Test Result Definitions

#define TEST_SKIPPED                3
#define TEST_ABORTED                2
#define TEST_SUCCESS                1
#define TEST_FAILED                 0

// Mode Variables for Test Control

#define TEST_AWGHSB                 "TestAWGHSB"
#define FACTORY_TEST_MODE           "FactoryTestMode"
#define VERBOSE_MODE                "VerboseMode"
#define STOP_ON_ERROR               "StopOnError"
#define MAX_ERRORS                  "MaxFailures"

// Global Parameters for Test Sequencer Control

#define SLOT                        "Slot"

// Miscellaneous Defines
// Synchronous/ Asynchronous

#define SYNC  0
#define ASYNC 1

// These relay labels relate to the AWGHSB Channel Input Stage document found on the HSB website.  This document
// is a block diagram showing all relays and relates to the K designators on the schematic.

// AWGHSB Relay Registers
// #define AWGHSB_DUT_RLY           

#define D_D0       0x01
#define D_D1       0x02
#define D_D2       0x04
#define D_D3       0x08
#define D_D4       0x10
#define D_D5       0x20
#define D_D6       0x40
#define D_D7       0x80

// #define AWGHSB_AC_SENSE_RLY      	

#define CA_D0      0x01
#define CA_D1      0x02
#define CA_D2      0x04
#define CA_D3      0x08
#define CA_D4      0x10

// #define AWGHSB_CAL_ABUS_CAL_RLY  

#define AC_D0      0x01
#define AC_D1      0x02
#define AC_D2      0x04
#define AC_D3      0x08
#define AC_D4      0x10

// #define AWGHSB_MEAS_OFFSET_RLY   

#define SO_D0      0x01
#define SO_D1      0x02
#define SO_D2      0x04
#define SO_D3      0x08

// #define AWGHSB_ATTEN1_RLY      

#define A1_D0      0x0001
#define A1_D1      0x0002
#define A1_D2      0x0004
#define A1_D3      0x0008
#define A1_D4      0x0010
#define A1_D5      0x0020
#define	A1_D6 	   0x0040
#define	A1_D7 	   0x0080
#define	A1_D8 	   0x0100
#define	A1_D9 	   0x0200
#define	A1_D10	   0x0400
#define	A1_D11	   0x0800

// #define AWGHSB_ATTEN2_RLY      

#define A2_D0      0x0001
#define A2_D1      0x0002
#define A2_D2      0x0004
#define A2_D3      0x0008
#define A2_D4      0x0010
#define A2_D5      0x0020
#define	A2_D6 	   0x0040
#define	A2_D7 	   0x0080
#define	A2_D8 	   0x0100
#define	A2_D9 	   0x0200
#define	A2_D10	   0x0400
#define	A2_D11	   0x0800

// #define AWGHSB_ATTEN3_RLY      

#define A3_D0      0x01
#define A3_D1      0x02
#define A3_D2      0x04
#define A3_D3      0x08
#define A3_D4      0x10
#define A3_D5      0x20

// #define AWGHSB_ATTEN4_RLY      

#define A4_D0      0x01
#define A4_D1      0x02
#define A4_D2      0x04
#define A4_D3      0x08
#define A4_D4      0x10
#define A4_D5      0x20

// #define AWGHSB_COAX_SEL_RLY    

#define CX_D0      0x01
#define CX_D1      0x02
#define CX_D2      0x04
#define CX_D3      0x08

// #define AWGHSB_COMP_RLY      

#define CP_D0      0x01
#define CP_D1      0x02
#define CP_D2      0x04
#define CP_D3      0x08
#define CP_D4      0x10
#define CP_D5      0x20

// #define AWGHSB_FILTER_RLY        // Filter Select Relays

#define F_D0       0x0001
#define F_D1       0x0002
#define F_D2       0x0004
#define F_D3       0x0008
#define F_D4       0x0010
#define F_D5       0x0020
#define F_D6       0x0040
#define F_D7       0x0080
#define F_D8       0x0100
#define F_D9       0x0200
#define F_D10      0x0400
#define F_D11      0x0800
#define F_D12      0x1000
#define F_D13      0x2000
#define F_D14      0x4000
#define F_D15      0x8000
