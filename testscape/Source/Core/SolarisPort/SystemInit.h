#ifdef __cplusplus

#ifndef WIN32 //added for porting to ASLX
#include "GOemTester.h"
#ifndef TPA
#include "Box.h"
#include "TestHeadBoard.h"
#include "DeviceTestObject.h"
#include "IDriversEntry.h"
#include "ExternalDlog.h"
#else


#endif

DRIVER_API BOOL SystemStartup();
DRIVER_API BOOL PHX_XSystemStartup(BOOL isSim, int slots, void *param);
DRIVER_API int StartEmulation( int slots, void * param );
DRIVER_API int LoadEmulationList( int slots, void * param );
DRIVER_API int EmulationStartup();
DRIVER_API int IsSystemStarted();
DRIVER_API int ConnectEmulation();
DRIVER_API int SystemConnect();
DRIVER_API void SystemShutdown();
DRIVER_API void ForceEmulation();
DRIVER_API BOOL CheckForPowerCycle();
DRIVER_API void CheckHssSequencerMemSize();

DRIVER_API TESTHEAD_SLOT_TYPE GetSlotType(int slot);
DRIVER_API TESTHEAD_SLOT_TYPE SlotTypeFromPartNumber (const char * partNumber);
#else

#include <WTypes.h>
#include <stdio.h>

#endif // WIN32 //added for porting to ASLX

#endif

/* BJH
extern "C" DCV_DLOG1 dcv_DlogFunc1;
extern "C" DCV_DLOG2 dcv_DlogFunc2;
extern "C" DCV_DLOG3 dcv_DlogFunc3;
extern "C" DCV_DLOG_TITLE dcv_DlogTitleFunc;
extern "C" DCV_DLOG_TITLE dcv_DlogSubtitleFunc;
*/

DRIVER_API void EnvisionSetCalibrationDir(char * dir); //Where .var files and rf-frequencies are stored
DRIVER_API void EnvisionGetCalibrationDir(char * dir);
DRIVER_API void EnvisionSetPatternDir(char * dir); // Where DD patterns are stored
DRIVER_API void EnvisionGetPatternDir(char * dir);
DRIVER_API void EnvisionSetInventoryDir(char * dir); // Where boards data and emulation data are stored
DRIVER_API void EnvisionGetInventoryDir(char * dir);
DRIVER_API void EnvisionSetVarDir(char * dir); // Where boards data and emulation data are stored
DRIVER_API void EnvisionGetVarDir(char * dir); // Central place for .var files
DRIVER_API void EnvisionSetLocalVarDir(char * dir); // Where boards data and emulation data are stored
DRIVER_API void EnvisionGetLocalVarDir(char * dir); // Central place for .var files
DRIVER_API void EnvisionSetDlogDir(char * dir); // Where all dlog from checkers is stored
DRIVER_API void EnvisionGetDlogDir(char * dir); 
DRIVER_API void EnvisionSetLtxDir(char * dir); // Where /ltx/extm actually is
DRIVER_API void EnvisionGetLtxDir(char * dir); 

#ifndef TPA

#ifdef __cplusplus
#ifndef WIN32 //added for porting to ASLX

DRIVER_API int CheckCalWriteAccess(char * driverName, UINT slot);
DRIVER_API void SetRequiredBoard (UINT slot, TESTHEAD_SLOT_TYPE slotType);
DRIVER_API void SetRequiredBox (UINT box, BOX_TYPE boxType);

DRIVER_API void OviBoardSave(int slot);
DRIVER_API void RfBoardSave(int slot);
DRIVER_API void DpcBoardSave(int slot);
DRIVER_API void DsqBoardSave(int slot);
DRIVER_API void AwgBoardSave(int slot);
DRIVER_API void DigBoardSave(int slot);
DRIVER_API void AwgHRBoardSave(int slot);
DRIVER_API void DigHRBoardSave(int slot);

DRIVER_API StiFlashHeader* GetEmulatorBoardEEProm(UINT slot);
DRIVER_API StiFlashHeader* GetEmulatorBoxFlash(UINT box);
//DRIVER_API int StartDiag (char *diag_name, int slot, VERIFY_TYPE vtype);
DRIVER_API int StartDiag (char *diag_name, int slot, VERIFY_TYPE vtype,unsigned int * extm_abort_flag=NULL);
//functions defined in TesterApi.h
DRIVER_API TESTHEAD_SLOT_TYPE GetBoardType (UINT slot);
DRIVER_API BOX_TYPE           GetBoxType   (UINT box);

//functions defined in InitTester.cpp
C_DRIVER_API IDRIVERS_API void InitDutSite();
C_DRIVER_API IDRIVERS_API int DetectDutPowerCycle();
C_DRIVER_API IDRIVERS_API int DetectTHPowerCycle();
C_DRIVER_API IDRIVERS_API BOOL CheckForPowerCycle();
C_DRIVER_API IDRIVERS_API int CheckForDutSitePowerCycle();
//


#endif // WIN32 //added for porting to ASLX


DRIVER_API void SetDLogFile(FILE* fp);

#endif //( TPA)
#endif

