
#if !defined(_INIT_TESTER_H_)
#define _INIT_TESTER_H_

#include "IDriversEntry.h"

#include "InstrumentConfig.h"
#include "TraceMessage.h"

typedef void (*BOARDDRIVERLOAD) (int, TESTHEAD_SLOT_TYPE, void*);
typedef void (*BOXDRIVERLOAD)   (int, BOX_TYPE,           void*);

C_DRIVER_API IDRIVERS_API void ConnectIDriversStandAlone    (void);
C_DRIVER_API IDRIVERS_API void ConnectIDriversStandAlone_Dual    (BOOL bOffLine);
C_DRIVER_API IDRIVERS_API BOOL GetDetectedBoardType         (int physical_slot, int& TH_SLOT_type);
C_DRIVER_API IDRIVERS_API BOOL GetDetectedBoardMaintInfo(int slot, CCV_STATE& slotCheckState, CCV_STATE& slotCalibrateState, CCV_STATE& slotVerifyState);
C_DRIVER_API IDRIVERS_API BOOL GetDetectedBoardRestoredState(int slot, BOOL& slotRestoredState);
C_DRIVER_API IDRIVERS_API BOOL LoadAndInitializeTestProgram (void);
C_DRIVER_API IDRIVERS_API BOOL ConnectToTestProgram         (void);
C_DRIVER_API IDRIVERS_API BOOL InventoryTesterConfiguration (void);
C_DRIVER_API IDRIVERS_API void InitializeAllDtts            (StiInstrumentConfig *config = 0);
C_DRIVER_API IDRIVERS_API BOOL InitializeStepBus            (BOOL configure = FALSE, const char* userFpgaFileName = NULL);
C_DRIVER_API IDRIVERS_API BOOL InitializeConfiguration      (void);
C_DRIVER_API IDRIVERS_API void InitIDriversFromSharedMemory (void);
C_DRIVER_API IDRIVERS_API void InitializeInstrumentBoards   (void);
C_DRIVER_API IDRIVERS_API void UnInitializeIDrivers         (void);
C_DRIVER_API IDRIVERS_API int  CheckForDutSitePowerCycle    (void);
C_DRIVER_API IDRIVERS_API BOOL GetBoardSerialNumber			(int slot, char* slotSerialNumber);
//sboyajya: This function should be used in VATE to get the part number of test head board adapter. 
C_DRIVER_API IDRIVERS_API BOOL GetTestHeadPartNumber		(char* testHeadPartNumber);

C_DRIVER_API IDRIVERS_API void InitDutSite          (void);
C_DRIVER_API IDRIVERS_API int  DetectDutPowerCycle  (void);
C_DRIVER_API IDRIVERS_API int  DetectTHPowerCycle   (void);

#ifdef __cplusplus
IDRIVERS_API void InitializeIDrivers           (StiInstrumentConfig& testerConfiguration);
IDRIVERS_API void CheckForDigitalPresence(StiInstrumentConfig& testerConfiguration);
IDRIVERS_API StiInstrumentConfig* GetIDriverTesterConfig (void);
IDRIVERS_API void* GetIDriverPointer(BOX_TYPE boardType);
IDRIVERS_API void* GetIDriverPointer(TESTHEAD_SLOT_TYPE boardType);
IDRIVERS_API void LoadIDriversInTestProgram (BOARDDRIVERLOAD loadBoardDriver, BOXDRIVERLOAD loadBoxDriver);
class CXPropertySet;

DRIVER_API bool UpdateCalibration(int slot=1);
#endif


DRIVER_API void OnInitializeDutTest();
DRIVER_API void OnEndDutTest();
DRIVER_API void OnUnloadDutTest();

// These functions are used by InitTester and should be defined in system-dependent portion of code

C_DRIVER_API IDRIVERS_API void SetupRegistry  (void);
C_DRIVER_API IDRIVERS_API void SetupTesterConfigFile(BOOL bOffLine);
//sboyajya:  IDriver initialization for usage with visualATE should default to
//have  m_promptsEnabled variable be initialized to the value of TRUE. 
C_DRIVER_API IDRIVERS_API void EnableTestPrompts_Dual(BOOL bEnable = TRUE);
//
C_DRIVER_API IDRIVERS_API void GetTempDir	(char* tempDir);

#ifdef __cplusplus
IDRIVERS_API void ReadUserConfigFile  (StiInstrumentConfig& neededConfiguration);
IDRIVERS_API void ReadTesterConfigFile(StiInstrumentConfig& testerConfiguration);
IDRIVERS_API bool SaveTesterConfig    (StiInstrumentConfig& testerConfiguration);
IDRIVERS_API void SetupHardwareStatus (StiInstrumentConfig& testerConfiguration);
IDRIVERS_API void ConnectHardwareStatus (StiInstrumentConfig& testerConfiguration);
IDRIVERS_API void TraceInitialization (const char* message, TRACE_MESSAGE_TYPE type = MESSAGE_TYPE_WARNING);
#endif

#endif    // _INIT_TESTER_H_
