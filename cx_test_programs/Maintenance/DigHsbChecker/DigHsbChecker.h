/*
 * Copyright (c) 2004 LTX Corporation.
 * All Rights Reserved
 */
#include "resource.h"


#ifndef DSPHSEXTERN_H
#define DSPHSEXTERN_H

// constants
#include "DigHsb/DigHsbIDriver.h"
#include "Source/IDrivers/IDriversEntry.h"
#include "DigHsb/DigHsbRegisterMap.h"

// Global Variables
extern  bool  g_testPassed;
extern	bool  g_initialized;

extern	DWORD procId;                 // needed to connect to the plotter

extern  CCV_STATE  g_ccvStatus;
extern  UINT  g_firstBoardSlot;
extern  UINT  g_slot;

extern UINT g_pmuChan1;
extern UINT g_pmuChan2;
extern bool g_sysPhx;

struct CHKFUNCTION {
  char      *f_name;                // Function name
  int       dlogNumber;             // DataLog test number
  bool      (*func)(UINT slot);     // Function (pointer) to invoke
};


//from SbaIDriver.h
#define SYNCBUS_TRIGGER_DETECT      0x000F

// FPGA REVISIONS
#define DIGHSB_AWRK1_BIF_REV        0x02
#define DIGHSB_AWRK1_BIF_MIN_REV    0x02
#define DIGHSB_AWRK1_WFMC_REV       0x02
#define DIGHSB_AWRK1_WFMC_MIN_REV   0x02
#define DIGHSB_BIF_REV              0x04
#define DIGHSB_BIF_MIN_REV          0x04
#define DIGHSB_WFMC_REV             0x05
#define DIGHSB_WFMC_MIN_REV         0x05

// DSP Board Type Definitions
#define BD_DIGHSB                   0


// WxS2A Channel Type Definitions
#define DSPHSB_CH_1                 0
#define DSPHSB_CH_2                 1

// Test Result Definitions
#define TEST_SKIPPED                3
#define TEST_ABORTED                2
#define TEST_SUCCESS                1
#define TEST_FAILED                 0

// Mode Variables for Test Control
#define TEST_WSS2A                  "TestWSS2A"
#define TEST_DIGHSB                 "TestDIGHSB"
#define FACTORY_TEST_MODE           "FactoryTestMode"
#define VERBOSE_MODE                "VerboseMode"
#define STOP_ON_ERROR               "StopOnError"

// Global Parameters for Test Sequencer Control
#define SLOT                        "Slot"

// Miscellaneous Defines
// Synchronous/ Asynchronous
#define SYNC  0
#define ASYNC 1
#define DIGHSBCK_AUTONUM -10000

// These relay labels relate to the DIGHSB Channel Input Stage document found on the HSB website.  This document
// is a block diagram showing all relays and relates to the K designators on the schematic.

// DIGHSB Relay Registers
// #define DIGHSB_DUT_RLY           // DUT I/O connect
#define D_D0       0x01
#define D_D1       0x02
#define D_D2       0x04
#define D_D3       0x08
#define D_D4       0x10
#define D_D5       0x20
#define D_D6       0x40
#define D_D7       0x80

// #define DIGHSB_ACBUS_RLY      // Analog Bus or Cal Bus connect
#define CA_D0      0x01
#define CA_D1      0x02
#define CA_D2      0x04
#define CA_D3      0x08
#define CA_D4      0x10

// #define DIGHSB_CAL_ABUS_SEL_RLY     // Analog Bus & Cal Bus Input Relays
#define AC_D0      0x01
#define AC_D1      0x02
#define AC_D2      0x04
#define AC_D3      0x08
#define AC_D4      0x10

// #define DIGHSB_MEAS_OFFSET_RLY      // Measure Offset connect
#define MO_D0      0x01
#define MO_D1      0x02
#define MO_D2      0x04
#define MO_D3      0x08

// #define DIGHSB_ATTEN_3A_RLY      // 3dB Attenuator (A)
#define AD0        0x01
#define AD1        0x02
#define AD2        0x04
#define AD3        0x08
#define AD4        0x10
#define AD5        0x20

// #define DIGHSB_ATTEN_3B_RLY      // 3dB Attenuator (B)
#define BD0        0x01
#define BD1        0x02
#define BD2        0x04
#define BD3        0x08
#define BD4        0x10
#define BD5        0x20

// #define DIGHSB_ATTEN_6C_RLY      // 6dB Attenuator
#define CD0        0x01
#define CD1        0x02
#define CD2        0x04
#define CD3        0x08
#define CD4        0x10
#define CD5        0x20

// #define DIGHSB_GAIN_IN_RLY       // Gain Stage Input Relays
#define GI_D0      0x0001
#define GI_D1      0x0002
#define GI_D2      0x0004
#define GI_D3      0x0008
#define GI_D4      0x0010
#define GI_D5      0x0020
#define GI_D6      0x0040
#define GI_D7      0x0080
#define GI_D8      0x0100
#define GI_D9      0x0200
#define GI_D10     0x0400
#define GI_D11     0x0800

// #define DIGHSB_GAIN_OUT_RLY      // Gain Stage Output Relays
#define GO_D0      0x0001
#define GO_D1      0x0002
#define GO_D2      0x0004
#define GO_D3      0x0008
#define GO_D4      0x0010
#define GO_D5      0x0020

// DIGHSB_GATE_ENABLE
#define G_D0       0x0001
#define G_D1       0x0002
#define G_D2       0x0004
#define G_D3       0x0008

// #define DIGHSB_FILTER_IN_RLY     // Filter Input Select Relays
#define FI_D0      0x0001
#define FI_D1      0x0002
#define FI_D2      0x0004
#define FI_D3      0x0008
#define FI_D4      0x0010
#define FI_D5      0x0020
#define FI_D6      0x0040
#define FI_D7      0x0080

// #define DIGHSB_FILTER_RLY        // Filter Select Relays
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

// #define DIGHSB_ATTEN_GND_RLY     // Filter Select Relays
#define AG_D0      0x0001
#define AG_D1      0x0002
// Utility Function Declarations
extern UINT GetSlotNumber                   ();
extern void ShowTraceMessage         ( char *message, TRACE_MESSAGE_TYPE TypeID );
extern void DigHsbConfigPLL          (int slot);
extern void DigHsbBadConfigPLL       (int slot);
extern void DigHsbDDSInitialize      (unsigned short slot);
extern void DigHsbSetDDSFrequency    (unsigned short slot, double freq);

double      GetAvgDCVoltage          (unsigned short numPoints, float waveChan1 [64]);

double      Avg                      ( UINT pnts, float *data );


// Test Function Declarations
extern int  DigHsCheckerInit        (UINT slot);
extern void CleanUpDigHsChecker     (UINT slot);
extern void DIGHSB_Init             (UINT slot);

extern int DIGHSB_ThermTest         (UINT slot);
extern int DIGHSB_RegTest           (UINT slot);
extern int DIGHSB_FpgaRevTest       (UINT slot);
extern int DIGHSB_BdDataBusTest     (UINT slot);
extern int DIGHSB_ClkGenTest        (UINT slot);
extern int DIGHSB_MemoryTest        (UINT slot);
extern int DIGHSB_AdcDataBitsTest   (UINT slot);
extern int DIGHSB_RelayTest         (UINT slot);
extern int DIGHSB_SyncBusTest       (UINT slot);
extern int DigHsDutIoTest           (UINT slot);

// debug only functions
extern int DIGHSB_ClkFreqTest       (UINT slot);       
extern int DIGHSB_FilterTest        (UINT slot);       
extern int DIGHSB_ImdMeasureTest    (UINT slot);       
extern int DIGHSB_5MhzMeasureTest   (UINT slot);       
extern int DIGHSB_NoiseFloorTest    (UINT slot);       

#endif  // #ifndef WXSEXTERN_H

