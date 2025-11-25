/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */

#include "GOemTester.h"

extern bool        dpc_NotCalled;
extern bool        g_abortFutureTest;
extern bool        g_abortTest;
extern bool        g_passFlag;
extern bool        isCCV;
extern bool        poky;

extern UINT        g_DpcSlot;
extern UINT        GetSlotNumber();
extern UINT        g_firstBoardSlot;
extern UINT        g_oviBoardSlot;
extern UINT        Slot_Under_Test;

extern void        dd_init (void);

extern CCV_STATE   Test_HVDP_ByPass_Mode_Output_Accuracy ( UINT slot, int dlogNumber );
extern CCV_STATE   Test_HVDP_Drive_Mode_Output_Accuracy  ( UINT slot, int dlogNumber );

extern BOOL VerifyHvdp(int slot);

#define MCLK_FREQ				100e6
//#define DSQ_SLOT_NUMBER			11

// MARCH 3, 2003 Project Started
#define		HVDPVERIFYVERSION	"1.0.2"
