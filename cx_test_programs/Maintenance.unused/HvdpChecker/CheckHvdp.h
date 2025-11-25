/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */

// DEBUG - comment out when ready for release

#include <Hvdp/HvdpIDriver.h>

#define DEBUG

// Global parameters Definition

#define HVDPSLOT			"HvdpSlot"
// Mode Variable definition

#define FACTORY_MODE		"FactoryMode"
#define BENCH_MODE			"BenchMode"
#define VERBOSE_MODE		"VerboseMode"
#define NO_STOP_ON_ERROR	"NoStopOnError"

#define MCLK_FREQ				(100e6)
#define HVDP_INVENTORY_EEPROM	0x0009
#define HVDP_TEMP_LOW			(10.0)     /* Degrees C */
#define HVDP_TEMP_HIGH			(70.0)     /* Degrees C */

#include "GOemTester.h"

DRIVER_API bool HvdpChecker ( int slot, VERIFY_TYPE type, unsigned long * abort_flag );

extern BOOL         dpc_NotCalled;
extern BOOL         g_abortTest;
extern bool         g_passFlag;
extern BOOL         isCCV;
extern BOOL         poky;
extern int          Mode_Verbose_ON;
extern UINT         g_DpcSlot;
extern UINT         g_firstBoardSlot;
extern UINT         g_slot;
extern UINT         oviBoardSlot;
extern UINT         Slot_Under_Test;
extern unsigned long * abortFlag;

extern UINT GetSlotNumber ();
extern void dd_init (void);

extern BOOL     TestRelay_Control_Reg(UINT slot);
extern BOOL     Mode_Verbose_ON;

extern CCV_STATE CheckHvdp                              (UINT slot);
extern CCV_STATE TestEEProm                             (UINT slot);
extern CCV_STATE TestThermometer                        (UINT slot);
extern CCV_STATE TestFPGA                               (UINT slot);

extern CCV_STATE Test_HVDP_DUT_and_BUS_Relays           (UINT slot);
extern CCV_STATE Test_HVDP_ABus1                        (UINT slot);
extern CCV_STATE Test_HVDP_ABus2                        (UINT slot);
extern CCV_STATE Test_HVDP_ABus3                        (UINT slot);
extern CCV_STATE Test_HVDP_ABus4                        (UINT slot);
extern CCV_STATE Test_HVDP_CalBus                       (UINT slot);
extern CCV_STATE Test_HVDP_8_to_1_Attenuator            (UINT slot);
extern CCV_STATE Test_HVDP_DutLoad                      (UINT slot);
extern CCV_STATE Test_HVDP_ByPass_Mode_Output_Accuracy  (UINT slot);
extern CCV_STATE Test_HVDP_Drive_Mode_Output_Accuracy   (UINT slot);
extern CCV_STATE Test_HVDP_Input_Impedance              (UINT slot);

extern CCV_STATE TestHvdpOutputCtrlReg                  (UINT slot);
extern CCV_STATE TestCBits                              (UINT slot);
extern CCV_STATE TestHvdpBusRelayCtrlReg                (UINT slot);
extern CCV_STATE TestHvdpPinRelayCtrlReg                (UINT slot);
extern CCV_STATE TestHvdpABusConnection                 (UINT slot);
extern CCV_STATE TestHvdpDCDriveGain                    (UINT slot);
extern CCV_STATE TestHvdpDCDriveImpedance               (UINT slot);
extern CCV_STATE TestHvdpCmpAttenuation                 (UINT slot);
extern CCV_STATE TestHvdpDutIOCheck                     (UINT slot);
extern CCV_STATE TestHvdpAttenImpedance                 (UINT slot);
extern CCV_STATE CleanupChecker                         (UINT slot);

extern "C" TESTAPP_API CCV_STATE TestProgramInit(void);
extern "C" TESTAPP_API CCV_STATE EEPromTest(void);
extern "C" TESTAPP_API CCV_STATE ThermometerTest(void);
extern "C" TESTAPP_API CCV_STATE FPGATest(void);

extern "C" TESTAPP_API CCV_STATE Test_HVDP_DUT_and_BUS_Relays (void);
extern "C" TESTAPP_API CCV_STATE Test_HVDP_ABus1(void);
extern "C" TESTAPP_API CCV_STATE Test_HVDP_ABus2(void);
extern "C" TESTAPP_API CCV_STATE Test_HVDP_ABus3(void);
extern "C" TESTAPP_API CCV_STATE Test_HVDP_ABus4(void);
extern "C" TESTAPP_API CCV_STATE Test_HVDP_CalBus(void);
extern "C" TESTAPP_API CCV_STATE Test_HVDP_8_to_1_Attenuator(void);
extern "C" TESTAPP_API CCV_STATE Test_HVDP_DutLoad(void);
extern "C" TESTAPP_API CCV_STATE Test_HVDP_ByPass_Mode_Output_Accuracy(void);
extern "C" TESTAPP_API CCV_STATE Test_HVDP_Drive_Mode_Output_Accuracy(void);
extern "C" TESTAPP_API CCV_STATE Test_HVDP_Input_Impedance(void);
  
extern "C" TESTAPP_API CCV_STATE Test_Finish(void);

