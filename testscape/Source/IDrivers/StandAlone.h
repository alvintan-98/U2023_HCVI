#ifndef   INCLUDED_STANDALONE_H
#define   INCLUDED_STANDALONE_H

#include "IDriversEntry.h"      // for IDRIVERS_API
#include "DeviceTestObject.h"   // for StiDeviceTestObject

typedef enum
{
	EMODE_DEFAULT = 0,
	ASLXONLINE,
	ASLXOFFLINE
}EMode;

C_DRIVER_API IDRIVERS_API StiDeviceTestObject* InitializeIDriversStandAlone(const char* fileName, EMode mode = EMODE_DEFAULT);
C_DRIVER_API IDRIVERS_API void InitializeIDriversStandAloneNoObject(void);
#if 0  /* not using testscape test sequencer */
C_DRIVER_API IDRIVERS_API int  RunChecker     (unsigned int slot);
C_DRIVER_API IDRIVERS_API int  RunCalibration (unsigned int slot);
C_DRIVER_API IDRIVERS_API int  RunVerify      (unsigned int slot);
#endif /* not using testscape test sequencer */
C_DRIVER_API IDRIVERS_API CCV_STATE RunTestProgramStandAlone(const char* objectName);
#if 0  /* not using testscape datalogger */
C_DRIVER_API IDRIVERS_API void SaveDataLogText     (const char* fileSpec);
#endif /* not using testscape datalogger */
C_DRIVER_API IDRIVERS_API void SaveMessageListText (const char* fileSpec);
//
//sboyajya: 04/02/2010 - InitializeUserConfiguration function return TRUE if operation successfully executed.
// Create and save Tester_Configured.oem file for offline mode of VATE based on information from HW Config tool.
C_DRIVER_API IDRIVERS_API BOOL InitializeUserConfiguration(TESTHEAD_SLOT_TYPE* board_type, int sys_type);
//sboyajya: 03/17/2010 - InitializeIDriversStandAlone_Dual function return X_TESTER_NO_ERROR if operation successfully executed.
// output parameter tester_type return detected type of tester. Type of tester will be detected by IDriver.
// VATE SW can accept following type of testers: SYS_DX, SYS_ASLX. For any other type VATE will report: unknown tester type 
// Offline flag instruct IDriver to work in online mode (detect real tester, or emulate tester by using given tester_configured.oem file
// For offline mode Tester_Configured.oem file will be constructed based on information from HW Config tool.
C_DRIVER_API IDRIVERS_API int InitializeIDriversStandAlone_Dual(SYS_TYPE &tester_type, BOOL bOFFLine = FALSE);
//
C_DRIVER_API IDRIVERS_API BOOL ReadRegister_Dual(UINT slot, UINT offset, USHORT* data, BOOL doPreRead = TRUE);
C_DRIVER_API IDRIVERS_API BOOL ReadRegisterByte_Dual(UINT slot, UINT offset, unsigned char* data, BOOL doPreRead = TRUE);
C_DRIVER_API IDRIVERS_API BOOL WriteRegister_Dual(UINT slot, UINT offset, USHORT data);
C_DRIVER_API IDRIVERS_API BOOL WriteRegisterByte_Dual(UINT slot, UINT offset, unsigned char data);

C_DRIVER_API IDRIVERS_API StiDeviceTestObject *ASLX_DCV_LoadDll(const char *dllName, int slot, int verify_type);
C_DRIVER_API IDRIVERS_API CCV_STATE ASLX_DCV_EndTest(void);
C_DRIVER_API IDRIVERS_API CCV_STATE ASLX_DCV_RunTest(const char *testName);

C_DRIVER_API IDRIVERS_API void SetMaintFilePathForDual();//Sets the maintenance dll file path as $(CSC_PLG_BASE)\bin.

C_DRIVER_API IDRIVERS_API void SetSiteEnable(short site);
C_DRIVER_API IDRIVERS_API void SetSiteDisable(short site);

#ifdef    WIN32
//sboyajya: bOffline parameter is added. This parameter allow to reset g_AslXoffline to FALSE from VATE,
//when reinitialization of system is needed.
C_DRIVER_API IDRIVERS_API void SetOfflineMode(BOOL bOffline);
#endif

#endif /* INCLUDED_STANDALONE_H */
