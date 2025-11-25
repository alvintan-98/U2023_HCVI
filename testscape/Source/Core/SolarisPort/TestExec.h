#ifndef TestExec_h
#define TestExec_h
#endif

#ifdef NOT_DEFINED


DRIVER_API void SbaBoardSetup(int slot);
DRIVER_API void OviBoardSetup(int slot);
//DRIVER_API BOOL OviBoardLoad(int slot, char* filename);
DRIVER_API void OviBoardSave(int slot);
DRIVER_API void RfBoardSetup(int slot);
DRIVER_API void RfBoardSave(int slot);
DRIVER_API void DpcBoardSetup(int slot);
DRIVER_API void DpcBoardSave(int slot);
DRIVER_API void DsqBoardSave(int slot);
DRIVER_API void AwgBoardSave(int slot);
DRIVER_API void DigBoardSave(int slot);
DRIVER_API void AwgHRBoardSave(int slot);
DRIVER_API void DigHRBoardSave(int slot);
DRIVER_API void SmeBoxSetup(int box);
DRIVER_API void SystemStartup();
DRIVER_API TESTHEAD_SLOT_TYPE GetSlotType(int slot);
DRIVER_API void EnvisionSetCalibrationDir(char * dir); //Where .var files and rf-frequencies are stored
DRIVER_API void EnvisionGetCalibrationDir(char * dir);
DRIVER_API void EnvisionSetPatternDir(char * dir); // Where DD patterns are stored
DRIVER_API void EnvisionGetPatternDir(char * dir);
DRIVER_API void EnvisionSetInventoryDir(char * dir); // Where boards data and emulation data are stored
DRIVER_API void EnvisionGetInventoryDir(char * dir);
DRIVER_API void SetBoardArray(TESTHEAD_SLOT_TYPE boards[OEM_TESTHEAD_SLOTS]);
DRIVER_API void SetDLogOut(char * filename, BOOL console);
DRIVER_API void ForceEmulation();
DRIVER_API void SystemShutdown();
DRIVER_API BOOL CheckForPowerCycle();

DRIVER_API void SetDLogFile(FILE* fp);

#ifdef __CPLUSPLUS
#include "/vobs/testscape/Source/Core/SolarisPort/DeviceTestObject.h"
DRIVER_API BOOL DLog (int testINumber, const char* testName, double value, STI_UNITS units, const char* comment = "None", SITES site = SITE1);

DRIVER_API BOOL DLog (int testINumber, const char* testName, double value, double min, double max, STI_UNITS units, const char* comment = "None", SITES site = SITE1);

DRIVER_API BOOL DLog (int testINumber, const char* testName, const char* comment = "None", SITES site = SITE1);
DRIVER_API void SetFailed (SITES site = SITE1);
#endif





#endif
