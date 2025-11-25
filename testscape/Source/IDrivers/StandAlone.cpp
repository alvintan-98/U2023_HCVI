/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */

#include "stdafx.h"
#include "InstrumentConfig.h"
#include "StiException.h"
#include "IDrivers.h"
#include "DeviceTestObject.h"
#include "StandAlone.h"
#include "InitTester.h"
#include "Ddp/DdpSharedData.h"
#include "OemRegistry.h"
#include "UserRegistry.h"
#include "StepBusIo.h"
#include "TestFunction.h"
#include "../Ddp/DdpPinList.h"

#ifdef WIN32
#undef TRACE
#include "diagSummary.hxx"
#endif // WIN32

extern  StiInstrumentConfig g_testerConfiguration;
extern  BOOL g_TesterDetected;

//This variable should be used as return value of InitializeIDriversStandAlone_Dual function.
//The return value should be analyzed in VATE and the corresponding error message should be appeared.
#ifdef    WIN32
extern  START_X_TESTER_STATUS g_TesterDetectionStatus;
#endif

extern  StiInstrumentConfig g_neededConfiguration;

#if 0 /* not using testscape datalogger */
static  StiDataLogList      g_dataLogList;
#endif /* not using testscape datalogger */
static  StiMessageList      g_messageList;
static  StiDeviceTestObject g_deviceTestObject;

static  StiAwg*	        awg     = NULL;
static  StiDsp*	        dsp     = NULL;
static  StiDig*	        dig     = NULL;

static  AwgHR*	        awghr   = NULL;
static  DspHR*	        dsphr   = NULL;
static  DigHR*	        dighr   = NULL;
static  StiDigHS*		dighs   = NULL;
static  StiDigHsb*		dighsb  = NULL;

static  Qtmu*           qtmu    = NULL;

#ifndef    WIN32
static  Dctm*           dctm    = NULL;
#endif /* !WIN32 */

static  StiSba*         sba     = NULL;

static  StiFcs*         fcs     = NULL;
static  StiHcovi*       hcovi   = NULL;
static  StiHvvi*        hvvi    = NULL;
static  StiVi*          ovi     = NULL;
static  StiPpvi*        ppvi    = NULL;

static  StiRf16*        rf16    = NULL;

static  StiDpc*         dpc     = NULL;
static  StiDsq*         dsq     = NULL;
static  StiDdp*         ddp     = NULL;
static  StiHvdp*        hvdp    = NULL;

static  StiMeterMan*    meterMan= NULL;
static  StiSme*         sme     = NULL;
static	StiGpib*		gpib    = NULL;

static  HANDLE g_hardwareStatusMap  = NULL;
static  void*  g_hardwareStatusView = NULL;
static  HANDLE g_registerShadowMap  = NULL;
static  void*  g_registerShadowView = NULL;

#if 0 /* not using testscape test sequencer */
static int     g_testFunctionBranchNumber = -1;
#endif /* not using testscape test sequencer */

#ifdef    WIN32
BOOL g_AslXoffline = FALSE;
#endif

void TraceInitialization (const char* messageText, TRACE_MESSAGE_TYPE type)
{
//---------------------------------------------------------------------------
// Initialization trace message construction.
//---------------------------------------------------------------------------
    StiMessageList* messageList = GetMessageList();
    if (messageList)
    {
        StiTraceMessage message;
        message.SetMessage(messageText);
        message.SetModule("IDrivers");
        message.SetObjectId("Initialization");
        message.SetType(type);
        messageList->AddMessage(message);
    }
}

void SetupHardwareStatus(StiInstrumentConfig& testerConfiguration)
{
	if (g_hardwareStatusView == NULL)
	{
		g_hardwareStatusMap  = CreateFileMapping(INVALID_HANDLE_VALUE, NULL, PAGE_READWRITE, 0, SLOT_SHADOW_SIZE * OEM_TOTAL_HSS_SLOTS, "HardwareStatusMappingFile");//04/05/2010 - sboyajya: Hardware Status Data is setup for OEM_TOTAL_HSS_SLOTS slots
		g_hardwareStatusView = MapViewOfFile(g_hardwareStatusMap, FILE_MAP_WRITE, 0, 0, 0);
	}
	if (g_registerShadowView == NULL)
	{
		g_registerShadowMap  = CreateFileMapping(INVALID_HANDLE_VALUE, NULL, PAGE_READWRITE, 0, REGISTER_SHADOW_SIZE * OEM_TOTAL_HSS_SLOTS, "RegisterShadowMappingFile");////04/05/2010 - sboyajya: Register Shadow is setup for OEM_TOTAL_HSS_SLOTS slots
		g_registerShadowView = MapViewOfFile(g_registerShadowMap, FILE_MAP_WRITE, 0, 0, 0);
	}
    testerConfiguration.SetupHardwareStatusData(g_hardwareStatusView, TRUE);
    testerConfiguration.SetupRegisterShadow    (g_registerShadowView, TRUE);

	SharedDdpData::AttachSharedMemory();
	SharedDdpData::InitializeSharedMemory();
    CreateEvent(NULL, FALSE, FALSE, "TestScapeInstanceDetect");
}

void ConnectHardwareStatus(StiInstrumentConfig& testerConfiguration)
{
	if (g_hardwareStatusView == NULL)
	{
		g_hardwareStatusMap  = CreateFileMapping(INVALID_HANDLE_VALUE, NULL, PAGE_READWRITE, 0, SLOT_SHADOW_SIZE * OEM_TOTAL_HSS_SLOTS, "HardwareStatusMappingFile");//04/05/2010 - sboyajya: Hardware Status Data is setup for OEM_TOTAL_HSS_SLOTS slots
		g_hardwareStatusView = MapViewOfFile(g_hardwareStatusMap, FILE_MAP_WRITE, 0, 0, 0);
	}
	if (g_registerShadowView == NULL)
	{
		g_registerShadowMap  = CreateFileMapping(INVALID_HANDLE_VALUE, NULL, PAGE_READWRITE, 0, REGISTER_SHADOW_SIZE * OEM_TOTAL_HSS_SLOTS, "RegisterShadowMappingFile");//04/05/2010 - sboyajya: Register Shadow is setup for OEM_TOTAL_HSS_SLOTS slots
		g_registerShadowView = MapViewOfFile(g_registerShadowMap, FILE_MAP_WRITE, 0, 0, 0);
	}
    testerConfiguration.SetupHardwareStatusData(g_hardwareStatusView, FALSE);
    testerConfiguration.SetupRegisterShadow    (g_registerShadowView, FALSE);

	SharedDdpData::AttachSharedMemory();
    CreateEvent(NULL, FALSE, FALSE, "TestScapeInstanceDetect");
}


void ClearHardwareStatus(StiInstrumentConfig& testerConfiguration)
{   // Not yet used
    testerConfiguration.SetupHardwareStatusData(NULL, FALSE);
    testerConfiguration.SetupRegisterShadow    (NULL, FALSE);

    UnmapViewOfFile (g_hardwareStatusView);
    CloseHandle     (g_hardwareStatusMap);
    UnmapViewOfFile (g_registerShadowView);
    CloseHandle     (g_registerShadowMap);

    g_hardwareStatusMap  = NULL;
    g_hardwareStatusView = NULL;
    g_registerShadowMap  = NULL;
    g_registerShadowView = NULL;
}

static void CheckAndFixDirectory(const CString& directory)
{
//------------------------------------------------------------------------------
// Check for directory required to run.  The install should already have created 
// them.  If it does do not exist, create it.
//------------------------------------------------------------------------------
    if (GetFileAttributes(directory) == 0xFFFFFFFF)
    {
        CString message;
//        message.Format (IDS_MISSING_DIRECTORY, directory);
//        TraceInitialization (message);
        CreateDirectory(directory, NULL);
    }
}

static void CopyCurrentTesterConfigToHistory()
{
//------------------------------------------------------------------------------
// Copies the existing tester configuration file into a history directory after
// a new configuration file is created.
//------------------------------------------------------------------------------
	CString historyPath = StiOemRegistry::GetTesterConfigPath() + "History\\";
    CString testerPath  = StiOemRegistry::GetTesterConfigPath();
    CheckAndFixDirectory(historyPath);
    CString configName = StiOemRegistry::GetTesterConfigFile();
    CopyFile(testerPath + configName, historyPath + configName, FALSE);
}

static CString GenerateHistoryFileName(const CString& historyPath)
{
    CString historyName = historyPath + StiOemRegistry::GetTesterConfigFile();
    CString ext = historyName.Mid(historyName.ReverseFind('.'));
    historyName = historyName.Left(historyName.ReverseFind('.'));
    CTime dateStamp = CTime::GetCurrentTime();
    historyName += dateStamp.Format("%y-%m-%d");
    // Make name unique.
    int  fileState = GetFileAttributes(historyName + ".oem");
    if (fileState != 0xFFFFFFFF)
    {
        char appended = 'A';
        while (fileState != 0xFFFFFFFF && appended <= 'Z')
            fileState = GetFileAttributes(historyName + appended++ + ".oem");
        historyName += --appended;
        historyName += ".oem";
    }
    else
        historyName += ".oem";
    return historyName; 
}

void ReadUserConfigFile(StiInstrumentConfig& neededConfiguration)
{
    // Unix Stub
}

void ReadTesterConfigFile(StiInstrumentConfig& testerConfiguration)
{
    CString fileName = StiOemRegistry::GetTesterConfigPath();
    fileName += StiOemRegistry::GetTesterConfigFile();
    if (GetFileAttributes(fileName) != 0xFFFFFFFF)
    {
        TRY
        {
            CFile configFile(fileName, CFile::modeRead | CFile::typeBinary);
            CArchive ar(&configFile, CArchive::load);
            try
            {
                testerConfiguration.Serialize (ar);
            }
            catch (StiFileVersionException x)
            {
                testerConfiguration.EmptyAndInit();
//                TraceInitialization(IDS_IGNORE_TESTER_CONFIG);
            }
            ar.Close();
        }
        CATCH (CFileException, x)
        {
            testerConfiguration.EmptyAndInit();
//            TraceInitialization(IDS_IGNORE_TESTER_CONFIG);
        }
        CATCH (CArchiveException, x)
        {
            testerConfiguration.EmptyAndInit();
//            TraceInitialization(IDS_IGNORE_TESTER_CONFIG);
        }
        END_CATCH
    }
    else
	{
        testerConfiguration.EmptyAndInit();
//        TraceInitialization(IDS_NEWCONFIG);
	}
}

static void SaveTesterConfigHistory()
{
//------------------------------------------------------------------------------
// Copies the existing tester configuration file into a history directory before
// a new configuration file is created.
//------------------------------------------------------------------------------
    CString historyPath = StiOemRegistry::GetTesterConfigPath() + "History\\";
//    CheckAndFixDirectory(historyPath);
	CString configName = StiOemRegistry::GetTesterConfigPath() + StiOemRegistry::GetTesterConfigFile();
    CString historyName = GenerateHistoryFileName (historyPath);
    MoveFile(configName, historyName);
}

static void SaveTesterConfigFile(StiInstrumentConfig& testerConfiguration)
{
//------------------------------------------------------------------------------
// Save test configuration when either the hardware changes, or the after calibration
// has completed.
//------------------------------------------------------------------------------
    CString fileName = StiOemRegistry::GetTesterConfigPath();
    fileName += StiOemRegistry::GetTesterConfigFile();
    {
        CFile configFile(fileName, 
	    	CFile::modeWrite | CFile::modeCreate | CFile::typeBinary);
        CArchive ar(&configFile, CArchive::store);
        testerConfiguration.Serialize (ar);
        ar.Close();
    }
//    FireTesterConfigChanged();
}


void SaveTesterConfig(StiInstrumentConfig& testerConfiguration)
{
	SaveTesterConfigHistory();
	testerConfiguration.SetCreatedTimeStamp();
	SaveTesterConfigFile(testerConfiguration);
	CopyCurrentTesterConfigToHistory();


}

#if 0 /* not using testscape test sequencer */
static void TestProgramAbortCallBack (int functionIndex)
{
    g_testFunctionBranchNumber = functionIndex;
}
#endif /* not using testscape test sequencer */

static void InitializeObjectData()
{
//------------------------------------------------------------------------------
// Initialized Test Object with communications scheme to DataLog and TraceLog controls.
// TestExec must have DataLog and TraceLog communciations initialized 
//   before this function is called.
// Verify basic hardware functions.  
//------------------------------------------------------------------------------
    // Generic initialization of instrument drivers.

    StiIDriver::SetMessageList(g_deviceTestObject.GetMessageListPtr());
#if 0 /* not using testscape test sequencer */
    StiIDriver::SetTestProgramJumpCallBack(&TestProgramAbortCallBack);
#endif /* not using testscape test sequencer */

#ifdef PINMAP_IAPI
    StiIDriver::SetPinMapList (g_deviceTestObject.GetPinMapListPtr());
#endif
}

static BOOL LoadTestObject(const CString& fileName) 
{
//------------------------------------------------------------------------------
// Loads Test Object file into the instrument drivers.
//------------------------------------------------------------------------------
    BOOL loaded = FALSE;
    if (fileName.GetLength())
    {
        TRY
        {
            if (GetFileAttributes(fileName) != 0xFFFFFFFF)
            {
            	CFile testFile(fileName, CFile::modeRead | CFile::typeBinary);
    	        CArchive ar(&testFile, CArchive::load);
                try
                {
                	g_deviceTestObject.Serialize(ar);
                    g_neededConfiguration.ModInstrumentSet().Serialize(ar);
                    g_neededConfiguration.CreateBoxesAndBoardsFromSet();
                    loaded = TRUE;
                }
                catch (StiFileVersionException x)
                {
                    loaded = FALSE;
                }
    	        ar.Close();
            }
        }
        CATCH (CException, x)
        {
            loaded = FALSE;
        }
        END_CATCH
    }
	return loaded;
}

static void InitializeDutTest() 
{
#if 0 /* not using testscape binning */
    g_deviceTestObject.SetBin(g_deviceTestObject.GetTestProperties().GetInitialBinNumber());
#endif /* not using testscape binning */
    g_deviceTestObject.GetPinMapList().SetAllSitesActive();
    g_deviceTestObject.GetPinMapList().SetSiteAvailableMask(g_deviceTestObject.GetPinMapList().GetSiteAvailableMask());  // Need to get from handler.

#if 0 /*not using testscape datalogger */
    g_dataLogList.SetTransportMode  (g_deviceTestObject.GetTestProperties().GetDLogMode());
    g_dataLogList.SetTransportFilter(g_deviceTestObject.GetTestProperties().GetDLogFilter());
//  g_dataLogList.SetNotifyCallBack (DlogCallBack);
#endif /*not using testscape datalogger */
    g_messageList.SetTransportMode  (g_deviceTestObject.GetTestProperties().GetTraceMode());
    g_messageList.SetTransportFilter(g_deviceTestObject.GetTestProperties().GetTraceFilter());
//  g_messageList.SetNotifyCallBack (TraceCallBack);
}

void InitializeIDriversStandAloneNoObject() 
{
//------------------------------------------------------------------------------
//------------------------------------------------------------------------------
    StiOemRegistry::UpdateRegistryData ("Default");
    g_neededConfiguration.EmptyAndInit();
#if 0  /* not using testscape datalogger */
    g_deviceTestObject.SetDataLogList(&g_dataLogList);
#endif /* not using testscape datalogger */
    g_deviceTestObject.SetMessageList(&g_messageList);
    InitializeConfiguration();

    InitializeObjectData();
    LoadAndInitializeTestProgram();
#if 0  /* not using testscape to count DUT's */
    g_deviceTestObject.CreateNewDut(1, (SITES)g_deviceTestObject.GetNumberOfSites());
#endif /* not using testscape to count DUT's */
    InitializeDutTest();
}

void SetMaintFilePathForDual()
{
	StiOemRegistry::SetMaintFilePathForDual( );
}

StiDeviceTestObject* InitializeIDriversStandAlone(const char* fileName, EMode mode) 
{
//------------------------------------------------------------------------------
//------------------------------------------------------------------------------
	StiOemRegistry::UpdateRegistryData ("Default");

	if(mode == ASLXONLINE)
		StiOemRegistry::SetTesterConfigFileForDual();
	if(mode == ASLXOFFLINE)
		StiOemRegistry::SetTesterConfigFileForDual(FALSE);

	if(mode != EMODE_DEFAULT)
	{
		StiOemRegistry::SetMaintFilePathForDual( );//If used in ASLX, sets the maintenance dll file path as $(CSC_PLG_BASE)\bin.
		StiOemRegistry::SetCalFilePathForDual( );//If used in ASLX, sets the calibration file path as $(CSC_VATE_MAINT_BASE)\system\config.
		StiOemRegistry::SetRegistryValuesForDual( );
	}

#if 0  /* not using testscape datalogger */
    g_deviceTestObject.SetDataLogList(&g_dataLogList);
#endif  /* not using testscape datalogger */
    g_deviceTestObject.SetMessageList(&g_messageList);
    LoadTestObject(fileName);
    InitializeConfiguration();
    InitializeObjectData();
    LoadAndInitializeTestProgram();
#if 0  /* not using device test object to count DUT's */
    g_deviceTestObject.CreateNewDut(1, (SITES)g_deviceTestObject.GetNumberOfSites());
#endif /* not using device test object to count DUT's */
    InitializeDutTest();
    return &g_deviceTestObject;
}

//sboyajya: 03/17/2010 - InitializeIDriversStandAlone_Dual function return X_TESTER_NO_ERROR if operation successfully executed.
// output parameter tester_type return detected type of tester. Type of tester will be detected by IDriver.
// VATE SW can accept following type of testers: SYS_DX, SYS_ASLX. For any other type VATE will report: unknown tester type 
// Offline flag instruct IDriver to work in online mode (detect real tester, or emulate tester by using given tester_configured.oem file
// For offline mode Tester_Configured.oem file will be constructed based on information from HW Config tool.
int InitializeIDriversStandAlone_Dual(SYS_TYPE &tester_type, BOOL bOFFLine)
{
//This is VATE specific function so to reduce problems with under the Linux OS,
//#ifdef WIN32...#else ... #endif block is added.
#ifdef WIN32
	g_TesterDetectionStatus = X_TESTER_NO_ERROR;
	tester_type = SYS_UNKNOWN;

	if(bOFFLine)
		InitializeIDriversStandAlone("", ASLXOFFLINE);
	else
		InitializeIDriversStandAlone("", ASLXONLINE);

	if(g_TesterDetectionStatus == X_TESTER_NO_ERROR)
		tester_type = g_testerConfiguration.DetermineSysType();//Should be used in Aslx to determine X tester type in online mode.

	if(bOFFLine)
		tester_type = g_testerConfiguration.GetSysType();//In offline mode the type of tester will be constructed based on information from HW Config tool.

	return g_TesterDetectionStatus;
#else
	return X_TESTER_NO_ERROR;
#endif
}
//
//sboyajya: 04/02/2010 - InitializeUserConfiguration function return TRUE if operation successfully executed.
// Create and save Tester_Configured.oem file for offline mode of VATE based on information from HW Config tool.
BOOL InitializeUserConfiguration(TESTHEAD_SLOT_TYPE* board_type, int sys_type)
{
	//------------------------------------------------------------------------------
	// Save the user configuration into the ..\asl\Dual\VATE\Asl_nt\System\Config\Tester_Configured.oem,
	// which will be used for offline mode of ASLX.
	//------------------------------------------------------------------------------
	if(!board_type)
		return FALSE;

	StiInstrumentConfig testerConfiguration;

	StiOemRegistry::SetTesterConfigFileForDual(FALSE);

	StiTesterInstrumentSet *stiTesterInstSet = &(testerConfiguration.ModInstrumentSet());

	for (int i = 0; i < OEM_TOTAL_HSS_SLOTS; i++)
	{
		if(board_type[i] != TH_SLOT_EMPTY)
		{
			stiTesterInstSet->SetTHSlotType(i, board_type[i]);

			testerConfiguration.MakeTHBoard (i, board_type[i]);
		}
	}

	testerConfiguration.SetSysType((SYS_TYPE)sys_type);
	SaveTesterConfig((testerConfiguration));

	return TRUE;
}

#ifdef    WIN32
//sboyajya: bOffline parameter is added. This parameter allow to reset g_AslXoffline to FALSE from VATE,
//when reinitialization of system is needed.
void SetOfflineMode(BOOL bOffline)
{
	g_AslXoffline = bOffline;
}
#endif

BOOL ReadRegister_Dual(UINT slot, UINT offset, USHORT *data, BOOL doPreRead)
{
	return StiIDriver::ReadRegister(slot, offset, data, doPreRead);
}
//sboyajya: This function should be used in VATE for reading byte from registry.
BOOL ReadRegisterByte_Dual(UINT slot, UINT offset, unsigned char *data, BOOL doPreRead)
{
	return StiIDriver::ReadRegisterByte(slot, offset, data, doPreRead);
}

BOOL WriteRegister_Dual(UINT slot, UINT offset, USHORT data)
{
	return StiIDriver::WriteRegister(slot, offset, data);
}
//sboyajya: This function should be used in VATE for writing byte to registry.
BOOL WriteRegisterByte_Dual(UINT slot, UINT offset, unsigned char data)
{
	return StiIDriver::WriteRegisterByte(slot, offset, data);
}

void SetupRegistry()
{
    StiOemRegistry::UpdateRegistryData ("Default");
}

void SetupTesterConfigFile(BOOL bOffLine)
{
	StiOemRegistry::SetTesterConfigFileForDual(!bOffLine);
	StiOemRegistry::SetMaintFilePathForDual( );
	StiOemRegistry::SetCalFilePathForDual( );
	StiOemRegistry::SetRegistryValuesForDual( );
}
//sboyajya:  IDriver initialization for usage with visualATE should default to
//have  m_promptsEnabled variable be initialized to the value of TRUE. 
void EnableTestPrompts_Dual(BOOL bEnable)
{
	g_deviceTestObject.EnableTestPrompts(bEnable);
}

// Begin standalone CCV support.

static CString GenerateCCVFileName(UINT slot, VERIFY_TYPE type)
{
    TESTHEAD_SLOT_TYPE slotType = g_testerConfiguration.GetTHSlotType(slot);
    CString fileName = GenerateCheckCalVerifyName (slotType, type);
    CString stamp;
    const StiFlashHeader& eeProm = g_testerConfiguration.GetTHBoard(slot).GetEEProm();
    CTime dateStamp = CTime::GetCurrentTime();
    stamp.Format("-%d-%s-%s", slot, eeProm.GetSerialNumber(), dateStamp.Format("%y-%m-%d"));
    fileName += stamp;
    return fileName;
}

static void SaveCalibrationData(UINT slot, VERIFY_TYPE type)
{
//------------------------------------------------------------------------------
// Save a copy of the calibration data in the calibration history directory.
// Both an importable binary and an importable text file is saved.
//------------------------------------------------------------------------------
	CString calPath = StiOemRegistry::GetCalPath();
    if (calPath.GetLength() && type == CCV_CALIBRATION)
    {
        CString ccvName = calPath + GenerateCCVFileName(slot, type) + ".ccv";
        char appended = 'A';
        int  fileState = GetFileAttributes(ccvName);
        while (fileState != 0xFFFFFFFF && appended <= 'Z')
        {
            ccvName = calPath + GenerateCCVFileName(slot, type) + appended++ + ".ccv";
            fileState = GetFileAttributes(ccvName);
        }
        CFile configFile(ccvName, 
	      	CFile::modeWrite | CFile::modeCreate | CFile::typeBinary);
        CArchive ar(&configFile, CArchive::store);
        g_testerConfiguration.GetTHBoard(slot).Serialize (ar);
        ar.Close();
    }
    if (calPath.GetLength() && type == CCV_CALIBRATION)
    {
        CString ccvName = calPath + GenerateCCVFileName(slot, type) + ".txt";
        char appended = 'A';
        int  fileState = GetFileAttributes(ccvName);
        while (fileState != 0xFFFFFFFF && appended <= 'Z')
        {
            ccvName = calPath + GenerateCCVFileName(slot, type) + appended++ + ".txt";
            fileState = GetFileAttributes(ccvName);
        }
		CStdioFile outputFile(ccvName, 
			CFile::modeCreate | CFile::modeWrite | CFile::typeText);
		g_testerConfiguration.GetTHBoard(slot).SerializeCalTextOut(outputFile);
		outputFile.Close();
    }
}

static void UpdateCcvHistory(CCV_STATE ccvState, UINT slot, VERIFY_TYPE type)
{
//------------------------------------------------------------------------------
// Saves all files associated with a CCV operation.
//------------------------------------------------------------------------------

	StiTestHeadBoard& board = g_testerConfiguration.GetTHBoard(slot);
	if ( &board == NULL) {
		return;
	}

	switch (ccvState)
	{
		case CCV_ABORTED:
		case CCV_NOT_RUN:
		case CCV_NONE:
			break;

		case CCV_PASSED:

			if (type == CCV_CALIBRATION) {
				// Don't change the calibration state on fail;
				// keep the old cal state and cal files.
				board.SetCalibrated(ccvState);
				board.SetLastCalTime();
				board.SetLastCalTemperature(sba->ReadTemperature(slot));
				SaveCalibrationData (slot, type);
				break;
			}
			// Fall through for passing CCV_CHECKER and CCV_VERIFY

		case CCV_INCOMPLETE:
		case CCV_FAILED:

			if (type == CCV_CHECKER) {
				board.SetChecked(ccvState);
				board.SetLastCheckTime();
				break;
			}

			if (type == CCV_VERIFY) {
				board.SetVerified(ccvState);
				board.SetLastVerifyTime();
			}
	}

	SaveTesterConfigFile(g_testerConfiguration);

} // end UpdateCcvHistory()

typedef void       (*APPLOAD)   (StiDeviceTestObject*);
typedef void       (*APPSTART)  (void);
typedef void       (*CALSETUP)  (int, VERIFY_TYPE);
typedef CCV_STATE  (*CALSTART)  (int, VERIFY_TYPE);
typedef CCV_STATE  (*APPRUN)    (void);
typedef void       (*APPUNLOAD) (void);
typedef CCV_STATE  (*APPEND)    (void);

static HMODULE      m_testAppDLLHandle  = NULL;
static BOARDDRIVERLOAD  m_loadBoardDriver = NULL;
static BOXDRIVERLOAD  m_loadBoxDriver   = NULL;
static APPLOAD      m_initializeSystem  = NULL;
static APPSTART     m_initializeTest    = NULL;
static CALSTART     m_checkCalVerify    = NULL;
static CALSETUP     m_setupCCVSequence  = NULL;
static APPRUN       m_runTest           = NULL;
static APPUNLOAD    m_unLoadTest        = NULL;
static APPEND       m_endTest           = NULL;
static APPRUN       m_sequenceEntries   [512];

static BOOL m_testDllLoaded = FALSE;

static CString FindFileSpec (const CString& directory, const CString& fileName)
{
//------------------------------------------------------------------------------
// Search all directories in and below the specified for the file.
// Return path to first occurance of the file.
//------------------------------------------------------------------------------
    struct  _WIN32_FIND_DATAA fileInfo;
    HANDLE  searchHandle;
    CString nextPath;
    CString nextSourcePath;
    CString fileSpec;

    if (GetFileAttributes(directory + fileName) != 0xFFFFFFFF)
        return directory + fileName;
    nextPath = directory;
    nextPath += "*.*";
    if ((searchHandle = FindFirstFile (nextPath, &fileInfo)) == INVALID_HANDLE_VALUE)
        return fileSpec;
    if (FindNextFile (searchHandle, &fileInfo) != TRUE)
        return fileSpec;

    while (FindNextFile (searchHandle, &fileInfo) == TRUE && fileSpec.IsEmpty())
        if (fileInfo.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY)
        {
            nextSourcePath = directory;
            nextSourcePath += fileInfo.cFileName;
            nextSourcePath += "\\";
            fileSpec = FindFileSpec (nextSourcePath, fileName);
        }
    FindClose (searchHandle);

    return fileSpec;
}

static CString FindTestProgramDll (const CString& directory, const CString& fileName)
{
//------------------------------------------------------------------------------
// Search all directories in and below the specified for the file.
// Return path to first occurance of the file.
//------------------------------------------------------------------------------
    CString fileSpec;
#ifdef NDEBUG
    CString buildType = "Release\\";
#else
    CString buildType = "Debug\\";
#endif
    fileSpec = directory + buildType + fileName + ".dll";
    if (GetFileAttributes(fileSpec) != 0xFFFFFFFF)
        return fileSpec;

    fileSpec = directory + fileName + '\\' + buildType + fileName + ".dll";
    if (GetFileAttributes(fileSpec) != 0xFFFFFFFF)
        return fileSpec;
    return fileSpec;
}

static BOOL UnloadTestDll() 
{
//    if (m_testDllLoaded)
//        (*m_unLoadTest) ();
	if (m_testAppDLLHandle)
    {
		FreeLibrary (m_testAppDLLHandle);
        m_testAppDLLHandle = NULL;
        m_initializeSystem = NULL;
        m_initializeTest   = NULL;
        m_runTest          = NULL;
        m_unLoadTest       = NULL;
        m_endTest          = NULL;
        m_loadBoardDriver  = NULL;
        m_loadBoxDriver    = NULL;
        m_checkCalVerify   = NULL;
        m_setupCCVSequence = NULL;
        m_testDllLoaded    = FALSE;
    }
    return TRUE;
}

#if 0 /* not using testscape test sequencer */
static void LoadTestSequenceEntries()
{
    int i;   
    StiTestSequence& sequence = g_deviceTestObject.GetSequence();
    memset(m_sequenceEntries, 0, sizeof(m_sequenceEntries));
    for (i = 0 ; i < sequence.GetNumberOfTestFunctions() ; i++)
    {
        m_sequenceEntries[i] = (APPRUN) GetProcAddress (m_testAppDLLHandle, sequence.GetTestFunction(i).GetName());
        if (m_sequenceEntries[i] == NULL)
        {
            CString msg;
            msg.Format("The test sequence entry point %s() does not exist.  Function will be skipped.", sequence.GetTestFunction(i).GetName());
            TraceInitialization(msg);
        }
    }
}
#endif /* not using testscape test sequencer */

#if 0  /* not using testscape test sequencer */
static BOOL LoadTestProgramDll(const CString& fileName)
{
//------------------------------------------------------------------------------
// Find and load test program dll, get procedure entry points.
//------------------------------------------------------------------------------

    m_testDllLoaded = FALSE;
    CString t9DLLSpec = fileName;
	t9DLLSpec = FindTestProgramDll(StiOemRegistry::UserTestProgramPath(), t9DLLSpec);
    if (m_testAppDLLHandle == NULL)
    {
        m_testAppDLLHandle = LoadLibrary(t9DLLSpec);
        if (m_testAppDLLHandle == NULL)
        {
            CString errorMessage;
//            errorMessage.Format (IDS_NOAPPDLL, dllName);
//            if (! m_debugging)
//        		AfxMessageBox (errorMessage);
//            TraceInitialization (errorMessage, "Test Exec Initialization", MESSAGE_TYPE_FATAL);
            return FALSE;
        }
    }

    if (m_initializeSystem == NULL)
    {
        CString entry;
        m_initializeSystem = (APPLOAD)   GetProcAddress (m_testAppDLLHandle, "InitializeSystem");
        m_initializeTest   = (APPSTART)  GetProcAddress (m_testAppDLLHandle, "InitializeTest");
        m_runTest          = (APPRUN)    GetProcAddress (m_testAppDLLHandle, "RunTest");
        m_unLoadTest       = (APPUNLOAD) GetProcAddress (m_testAppDLLHandle, "UnLoadTest");
        m_endTest          = (APPEND)    GetProcAddress (m_testAppDLLHandle, "EndTest");
        m_loadBoardDriver  = (BOARDDRIVERLOAD)GetProcAddress (m_testAppDLLHandle, "LoadBoardDriver");
        m_loadBoxDriver    = (BOXDRIVERLOAD)GetProcAddress (m_testAppDLLHandle, "LoadBoxDriver");
        if (m_initializeSystem == NULL || m_initializeTest == NULL || 
            m_unLoadTest == NULL || m_endTest == NULL || 
            m_loadBoardDriver == NULL || m_loadBoxDriver == NULL)
        {
            CString errorMessage;
//            errorMessage.Format (IDS_NOAPPDLLENTRY, g_deviceTestObject.GetDllName());
//            TraceInitialization(errorMessage);
            return FALSE;
        }
    }
    LoadTestSequenceEntries();
    m_testDllLoaded = TRUE;
    return TRUE;
}
#endif /* not using testscape test sequencer */

static BOOL LoadCCVProgramDll(const CString& fileName, BOOL bIsAslx)
{
//------------------------------------------------------------------------------
// Find and load test program dll, get procedure entry points.
//------------------------------------------------------------------------------

    m_testDllLoaded = FALSE;
    CString t9DLLSpec = fileName;
	if(bIsAslx)
		t9DLLSpec = StiOemRegistry::GetMaintenancePath() + fileName;
	else
		t9DLLSpec = FindTestProgramDll(StiOemRegistry::GetMaintenancePath(), t9DLLSpec);

	if (m_testAppDLLHandle == NULL)
	{
		m_testAppDLLHandle = LoadLibrary(t9DLLSpec);
		if (m_testAppDLLHandle == NULL)
		{
			CString errorMessage;
//            errorMessage.Format (IDS_NOAPPDLL, dllName);
//            if (! m_debugging)
//        		AfxMessageBox (errorMessage);
//            TraceInitialization (errorMessage, "Test Exec Initialization", MESSAGE_TYPE_FATAL);
			return FALSE;
		}
	}

    if (m_initializeSystem == NULL)
    {
        CString entry;
        m_initializeSystem = (APPLOAD)   GetProcAddress (m_testAppDLLHandle, "InitializeSystem");
        m_initializeTest   = (APPSTART)  GetProcAddress (m_testAppDLLHandle, "InitializeTest");
        m_unLoadTest       = (APPUNLOAD) GetProcAddress (m_testAppDLLHandle, "UnLoadTest");
        m_endTest          = (APPEND)    GetProcAddress (m_testAppDLLHandle, "EndTest");
        m_loadBoxDriver    = (BOXDRIVERLOAD)GetProcAddress (m_testAppDLLHandle, "LoadBoxDriver");
        m_loadBoardDriver  = (BOARDDRIVERLOAD)GetProcAddress (m_testAppDLLHandle, "LoadBoardDriver");
        m_setupCCVSequence = (CALSETUP)  GetProcAddress (m_testAppDLLHandle, "SetupCheckCalVerify");
        m_checkCalVerify   = (CALSTART)  GetProcAddress (m_testAppDLLHandle, "CheckCalVerify");
        if (m_initializeSystem == NULL || m_initializeTest == NULL || 
            m_unLoadTest == NULL || m_endTest == NULL || 
            m_loadBoxDriver == NULL || m_loadBoardDriver == NULL ||
            (m_setupCCVSequence == NULL && m_checkCalVerify == NULL))
        {
            CString errorMessage;
//            errorMessage.Format (IDS_NOAPPDLLENTRY, g_deviceTestObject.GetDllName());
//            TraceInitialization(errorMessage);
            return FALSE;
        }
    }
#if 0  /* not using testscape test sequencer */
    LoadTestSequenceEntries();
#endif /* not using testscape test sequencer */
    m_testDllLoaded = TRUE;
    return TRUE;
}

static void LoadDrivers (void)
{
    if (m_testDllLoaded)
    {
        (*m_loadBoardDriver) (0, TH_SLOT_SBA,  GetIDriverPointer(TH_SLOT_SBA));
        (*m_loadBoardDriver) (0, TH_SLOT_SSBA, GetIDriverPointer(TH_SLOT_SSBA));
        (*m_loadBoardDriver) (0, TH_SLOT_OVI,  GetIDriverPointer(TH_SLOT_OVI));
        (*m_loadBoardDriver) (0, TH_SLOT_DIGHR,GetIDriverPointer(TH_SLOT_DIGHR));
        (*m_loadBoardDriver) (0, TH_SLOT_AWGHR,GetIDriverPointer(TH_SLOT_AWGHR));
        (*m_loadBoardDriver) (0, TH_SLOT_TDIO, GetIDriverPointer(TH_SLOT_TDIO));
        (*m_loadBoardDriver) (0, TH_SLOT_DDP,  GetIDriverPointer(TH_SLOT_DDP));
        (*m_loadBoardDriver) (0, TH_SLOT_DPC,  GetIDriverPointer(TH_SLOT_DPC));
		(*m_loadBoardDriver) (0, TH_SLOT_DPC2, GetIDriverPointer(TH_SLOT_DPC2));
        (*m_loadBoardDriver) (0, TH_SLOT_DSQ,  GetIDriverPointer(TH_SLOT_DSQ));
        (*m_loadBoardDriver) (0, TH_SLOT_VI16, GetIDriverPointer(TH_SLOT_VI16));
        (*m_loadBoardDriver) (0, TH_SLOT_HVVI, GetIDriverPointer(TH_SLOT_HVVI));
        (*m_loadBoardDriver) (0, TH_SLOT_HCOVI,GetIDriverPointer(TH_SLOT_HCOVI));
        (*m_loadBoardDriver) (0, TH_SLOT_VI16B,GetIDriverPointer(TH_SLOT_VI16B));
        (*m_loadBoardDriver) (0, TH_SLOT_HVDP, GetIDriverPointer(TH_SLOT_HVDP));

        (*m_loadBoxDriver)   (0, BOX_SME,          GetIDriverPointer(BOX_SME         ));
        (*m_loadBoxDriver)   (0, BOX_METERMAN,     GetIDriverPointer(BOX_METERMAN    ));
    }
}

#if 0 /* not using testscape test sequencer */
static BOOL SkipTest (BOOL missing, int current, int skipTo, CString& message)
{
    int skip = 0;
    if (missing)
    {
        skip = 1;
        message.Format("Missing entry point '%s'!", g_deviceTestObject.GetSequence().GetTestFunction(current).GetName());
    }
    else if (skipTo > current)
    {
        skip = 2;
        if (skipTo < g_deviceTestObject.GetNumberOfTestFunctions())
            message.Format("Skipping ahead to '%s'.", g_deviceTestObject.GetSequence().GetTestFunction(skipTo).GetName());
        else
            message = "Skipping rest of test program.";
    }
    return skip;
}
#endif /* not using testscape test sequencer */

#if 0 /* not using testscape test sequencer */
static int NextTestNumber (int currentTestNumber, BOOL jumpToNumber)
{
    if (currentTestNumber == jumpToNumber)
        g_testFunctionBranchNumber = -1;
    return g_testFunctionBranchNumber;
}
#endif /* not using testscape test sequencer */

#if 0 /* not using testscape test sequencer */
static CCV_STATE RunTestSequence ()
{
    const char* skipReason;
    CString message;
    int nextTestFunction = -1;
    g_testFunctionBranchNumber = -1;
    APPRUN testFunctionEntry = NULL;
    StiTestSequence& sequence = g_deviceTestObject.GetSequence();
    POSITION pos = sequence.GetHeadPosition();
    int testCount = sequence.GetNumberOfTestFunctions();
    int i;   
    for (i = 0 ; i < testCount ; i++)
    {
        g_deviceTestObject.SetCurrentTest(pos);
        StiTestFunction& testFunction = sequence.GetNextTestFunction(pos);
        testFunctionEntry = m_sequenceEntries[i];
        skipReason = NULL;
        if (SkipTest (testFunctionEntry == NULL, i , nextTestFunction, message))
            skipReason = message;
        g_deviceTestObject.DLogSequenceHeader(testFunction, skipReason);
        if (testFunction.GetEnabled() && nextTestFunction <= i)
            if (m_sequenceEntries[i])
                (m_sequenceEntries[i]) ();
        nextTestFunction = NextTestNumber(i, nextTestFunction);
    }
    g_deviceTestObject.SetCurrentTest(NULL);

    return (*m_endTest)();
}
#endif /* not using testscape test sequencer */

#if 0 /* not using testscape test sequencer */
static CCV_STATE RunTestProgram ()
{
    CCV_STATE ccvStatus = CCV_NOT_RUN;
    if (m_testDllLoaded)
    {
        (*m_initializeSystem) (&g_deviceTestObject);
        StiIDriver::SetTIP(TRUE);
        (*m_initializeTest) ();
        if (g_deviceTestObject.GetSequence().GetNumberOfTestFunctions() > 0)
            ccvStatus = RunTestSequence();
        else if (m_runTest)
        {
            (*m_runTest) ();
            ccvStatus = (*m_endTest)();
        }
        StiIDriver::SetTIP(FALSE);
        (*m_unLoadTest) ();
    }
    return ccvStatus;
}
#endif /* not using testscape test sequencer */

#if 0 /* not using testscape test sequencer */
static int RunCCVSequence (UINT slot, VERIFY_TYPE ccvType)
{
    (*m_setupCCVSequence) (slot, ccvType);
    const char* skipReason;
    CString message;
    int nextTestFunction = -1;
    g_testFunctionBranchNumber = -1;
    APPRUN testFunctionEntry = NULL;
    StiTestSequence& sequence = g_deviceTestObject.GetSequence();
    POSITION pos = sequence.GetHeadPosition();
    int testCount = sequence.GetNumberOfTestFunctions();
    int i;   
    for (i = 0 ; i < testCount ; i++)
    {
        g_deviceTestObject.SetCurrentTest(pos);
        StiTestFunction& testFunction = sequence.GetNextTestFunction(pos);
        testFunctionEntry = m_sequenceEntries[i];
        skipReason = NULL;
        if (SkipTest (testFunctionEntry == NULL, i , nextTestFunction, message))
            skipReason = message;
        g_deviceTestObject.DLogSequenceHeader(testFunction, skipReason);
        if (testFunction.GetEnabled() && nextTestFunction <= i)
            if (m_sequenceEntries[i])
                (m_sequenceEntries[i]) ();
        nextTestFunction = NextTestNumber(i, nextTestFunction);
    }
    g_deviceTestObject.SetCurrentTest(NULL);

    (*m_setupCCVSequence) (0, CCV_CHECKER);
    return (*m_endTest)();
}
#endif /* not using testscape test sequencer */

#if 0 /* not using testscape test sequencer */
static CCV_STATE RunCCVProgram (UINT slot, VERIFY_TYPE verifyType)
{
    CCV_STATE success = CCV_NOT_RUN;
    if (m_testDllLoaded)
    {
        (*m_initializeSystem) (&g_deviceTestObject);
        StiIDriver::SetTIP(TRUE);
        (*m_initializeTest) ();
        if (m_setupCCVSequence && g_deviceTestObject.GetSequence().GetNumberOfTestFunctions() > 0)
            success = RunCCVSequence (slot, verifyType);
        else
        {
            (*m_checkCalVerify) (slot, verifyType);
            success = (*m_endTest)();
        }
        StiIDriver::SetTIP(FALSE);
        (*m_unLoadTest) ();
    }
    return success;
}
#endif /* not using testscape test sequencer */

static CString GetCCVObjectFileSpec (TESTHEAD_SLOT_TYPE boardType, VERIFY_TYPE verifyType)
{
    CString testName = GenerateCheckCalVerifyName(boardType, verifyType);
    if (verifyType == CCV_CALIBRATION)
        testName += ".cal";
    else
        testName += ".chk";
    testName = FindFileSpec (StiOemRegistry::GetMaintenancePath(), testName);
    return testName;
}

static CString GetTestDllName (const CString& testName)
{
    CString dllName;
    if (GetFileAttributes(testName) != 0xFFFFFFFF)
    {
        StiDeviceTestObject deviceTestObject;
    	CFile ccvFile(testName, CFile::modeRead | CFile::typeBinary);
	    CArchive ar(&ccvFile, CArchive::load);
    	deviceTestObject.Serialize(ar);
	    ar.Close();
        dllName = deviceTestObject.GetDllName();
    }
    return dllName;
}

static CString GetCCVDllName (TESTHEAD_SLOT_TYPE boardType, VERIFY_TYPE verifyType)
{
    CString dllName = GetTestDllName(GetCCVObjectFileSpec(boardType, verifyType));
    if (dllName.GetLength())
        if (FindFileSpec (StiOemRegistry::GetMaintenancePath(), dllName + ".dll").IsEmpty())
            dllName.Empty();

    return dllName;
}

#if 0 /* obsolete - not using testscape's datalogger */
void SaveDataLogText (const char* fileSpec)
{
//------------------------------------------------------------------------------
// Saves the entire datalog data to a big text file.
//------------------------------------------------------------------------------
    StiDataLogList& dataLog = g_deviceTestObject.GetDataLog();
    if (dataLog.GetNumberOfTestRecords() > 0)
    {
        CStdioFile testFile(fileSpec, 
	    	CFile::modeWrite | CFile::modeCreate | CFile::typeText);
        dataLog.SerializeTextOut(testFile);
    }
    dataLog.Empty();
}
#endif /* not using testscape's datalogger */

void SaveMessageListText (const char* fileSpec)
{
//------------------------------------------------------------------------------
// Saves the entire trace message list to a big text file.
//------------------------------------------------------------------------------
    StiMessageList& traceLog = g_deviceTestObject.GetMessageList();
    if ((traceLog.GetTransportMode() != TRACE_MODE_OFF) &&
        (traceLog.GetNumberOfMessages() > 0))
    {
        CStdioFile testFile(fileSpec, 
	    	CFile::modeWrite | CFile::modeCreate | CFile::typeText);
        traceLog.SerializeTextOut(testFile);
    }
    traceLog.Empty();
}

static CString GetCCVDLogName(UINT slot, VERIFY_TYPE type)
{
//------------------------------------------------------------------------------
//------------------------------------------------------------------------------
    char appended = 'A';
    CString fileSpec = StiOemRegistry::UserDLogPath() + GenerateCCVFileName(slot, type) + appended + ".txt";
    int  fileState = GetFileAttributes(fileSpec);
    while (fileState != 0xFFFFFFFF && appended <= 'Z')
    {
        fileSpec = StiOemRegistry::UserDLogPath() + GenerateCCVFileName(slot, type) + appended++ + ".txt";
        fileState = GetFileAttributes(fileSpec);
    }
    return fileSpec;
}

static CString ExtractTestName (const char* objectName)
{
    CString testName = objectName;
    testName = testName.Left(testName.ReverseFind('.'));
    testName = testName.Mid (testName.ReverseFind('\\') + 1);
    return testName;
}

static CString GetTestMsgName(const char* objectName)
{
//------------------------------------------------------------------------------
//------------------------------------------------------------------------------
    char appended = 'A';
    CString fileSpec = StiOemRegistry::UserDLogPath() + ExtractTestName(objectName) + "Trace" + ".txt";
    return fileSpec;
}

static CString GetTestDLogName(const char* objectName)
{
//------------------------------------------------------------------------------
//------------------------------------------------------------------------------
    char appended = 'A';
    CString fileSpec = StiOemRegistry::UserDLogPath() + ExtractTestName(objectName) + appended + ".txt";
    int  fileState = GetFileAttributes(fileSpec);
    while (fileState != 0xFFFFFFFF && appended <= 'Z')
    {
        fileSpec = StiOemRegistry::UserDLogPath() + ExtractTestName(objectName) + appended++ + ".txt";
        fileState = GetFileAttributes(fileSpec);
    }
    return fileSpec;
}

#if 0 /* not using testscape test sequencer */
static int RunCCV (UINT slot, VERIFY_TYPE type)
{
    CCV_STATE ccvState = CCV_NOT_RUN;
    InitializeIDriversStandAloneNoObject();
    TESTHEAD_SLOT_TYPE boardType = g_testerConfiguration.GetTHSlotType(slot);
    CString objectName = GetCCVObjectFileSpec (boardType, type);
    CString dllName = GetCCVDllName (boardType, type);
    UnInitializeIDrivers();
    UnloadTestDll();
	if (objectName.GetLength())
	{
	    InitializeIDriversStandAlone(objectName);
		LoadCCVProgramDll(dllName, DEFAULT);
	    LoadDrivers();
	    ccvState = RunCCVProgram(slot, type);
	    UpdateCcvHistory(ccvState, slot, type);
	    SaveDataLogText(GetCCVDLogName(slot, type));
	    SaveMessageListText(GetTestMsgName(objectName));
	    UnInitializeIDrivers();
	    UnloadTestDll();
	}
    return ccvState;
}
#endif /* not using testscape test sequencer */

#if 0 /* not using testscape test sequencer */
int  RunChecker (UINT slot)
{
    return RunCCV(slot, CCV_CHECKER);
}

int  RunCalibration (UINT slot)
{
    return RunCCV(slot, CCV_CALIBRATION);
}

int  RunVerify (UINT slot)
{
    return RunCCV(slot, CCV_VERIFY);
}
#endif /* not using testscape test sequencer */

#if 0 /* not using testscape test sequencer */
CCV_STATE RunTestProgramStandAlone(const char* objectName)
{
    CCV_STATE progState = CCV_NOT_RUN;
    UnloadTestDll();
    InitializeIDriversStandAlone(objectName);
    LoadTestProgramDll(g_deviceTestObject.GetDllName());
    LoadDrivers();
    progState = RunTestProgram();
    SaveDataLogText(GetTestDLogName(objectName));
    SaveMessageListText(GetTestMsgName(objectName));
    UnInitializeIDrivers();
    UnloadTestDll();
    return progState;
}
#endif /* not using testscape test sequencer */

void GetTempDir(char* tempDir)
{
	strcpy(tempDir, StiOemRegistry::GetTempPath());
}

// Set in ASLX_DCV_LoadDll, used in ASLX_DCV_EndTest()
static int         g_dcv_slot;       //
static VERIFY_TYPE g_dcv_verifytype; // cal, checker, or verify
static CString     g_dcv_objectName; // what's this?

// ASLX_DCV_LoadDll() loads a diagnostic DLL and initializes it.
// On success, returns a pointer to the DeviceTestObject (testExec),
// which the caller uses to pass parameters into the DLL.
//
// Returns NULL if the DLL is missing or failed to load.
//
StiDeviceTestObject *ASLX_DCV_LoadDll(const char *dllName, int slot, int verify_type)
{
	g_dcv_verifytype = (VERIFY_TYPE) verify_type;

	// Cleanup from previous run
	UnloadTestDll();

	BOOL success = LoadCCVProgramDll(dllName, TRUE);
	if (!success)
		return NULL;

	LoadDrivers();
	(*m_initializeSystem) (&g_deviceTestObject);
	StiIDriver::SetTIP(TRUE);
	(*m_initializeTest) ();
	(*m_setupCCVSequence)(slot, g_dcv_verifytype);
	g_dcv_slot = slot;

	// g_DCV_TesterConfig is defined in ..\src\diags\reporting\diagSummary.cxx file
	g_DCV_TesterConfig = &g_testerConfiguration;

	return &g_deviceTestObject;

} // end ASLX_DCV_LoadDll()


// ASLX_DCV_EndTest()
//   Runs the diag's EndTest() function, which returns overall pass/fail/aborted status.

CCV_STATE ASLX_DCV_EndTest()
{
	CCV_STATE ccvState = CCV_ABORTED;
	if (m_endTest) {
		ccvState = (*m_endTest)();
	}

	UpdateCcvHistory(ccvState, g_dcv_slot, g_dcv_verifytype);

	StiIDriver::SetTIP(FALSE);
	if (m_setupCCVSequence) {
		(*m_setupCCVSequence) (0, CCV_CHECKER);
	}
	if (m_unLoadTest) {
		(*m_unLoadTest) ();
	}

	UnloadTestDll();

	return ccvState;
} // end ASLX_DCV_EndTest()


// Run one test, by name, in the current DCV diag,
// loaded by calling ASLX_DCV_LoadDll.
//   Returns CCV_STATE, wihis is pass/fail/skipped/aborted for this test
// The Checker DLL uses the slot number which it already stored in a global
CCV_STATE ASLX_DCV_RunTest(const char *testName)
{
	APPRUN testFunctionEntry = (APPRUN) GetProcAddress(m_testAppDLLHandle, testName);
	if (!testFunctionEntry)
	{
		CString msg;
		msg.Format("The test sequence entry point %s() does not exist - Aborting", testName);
		TraceInitialization(msg);
		return CCV_ABORTED;
	}

	CCV_STATE ccvState = (*testFunctionEntry)();
	return ccvState;
}

void SetSiteEnable(short site)
{
	VPinMap::EnableSite((const short)site);
}

void SetSiteDisable(short site)
{
	VPinMap::DisableSite((const short)site);
}
