// Description:
//  This file contains the definitions of flow hook classes and InitFManageFunc(...), 
//  which used to initialize the addresses of flow hook functions.
//  It is not recommended to change this file.

#include "stdafx.h"
#include "FlowHooks.h"

bool APIENTRY DllMain( HANDLE hModule, 
					  DWORD  ul_reason_for_call, 
					  LPVOID lpReserved
					  )
{
	bool rtn_status = true;
	switch (ul_reason_for_call)
	{
	case DLL_PROCESS_ATTACH:
		break;

	default:
		break;
	}
	return rtn_status;
}

//Flow Management 
t_ACTIVATEINTERNALLOOP			m_pActivateInternalLoop;
t_RETEST						m_pRetest;
t_RESTOREFLOWDATA				m_pRestoreFlowData;
t_STOPFLOW						m_pStopFlow; 
t_GETRETESTID					m_pGetRetestID;
t_LOADFLOW						m_pLoadFlow; 
t_GETFLOWNAME					m_pGetFlowName;
t_GETCURRFLOWNAME				m_pGetCurrFlowName;
//Parameters Management
t_GETBOOLPARAMVAL				m_pGetBoolParamVal;
t_SETBOOLPARAMVAL				m_pSetBoolParamVal; 
t_GETSTRPARAMVAL				m_pGetStrParamVal;
t_SETSTRPARAMVAL				m_pSetStrParamVal;
t_GETSHORTPARAMVAL				m_pGetShortParamVal;
t_SETSHORTPARAMVAL				m_pSetShortParamVal;
t_GETUSHORTPARAMVAL				m_pGetUShortParamVal;
t_SETUSHORTPARAMVAL				m_pSetUShortParamVal; 
t_GETFLOATPARAMVAL				m_pGetFloatParamVal;
t_SETFLOATPARAMVAL				m_pSetFloatParamVal; 
t_GETDOUBLEPARAMVAL				m_pGetDoubleParamVal;
t_SETDOUBLEPARAMVAL				m_pSetDoubleParamVal; 
t_GETPARAMNAME					m_pGetParamName;
t_GETPARAMTYPE					m_pGetParamType; 
//Subtests Managment
t_GETLIMITMINMAXDBL				m_pGetLimitMinMaxDbl;
t_SETLIMITMINMAXDBL				m_pSetLimitMinMaxDbl; 
t_GETLIMITMINMAXHEX				m_pGetLimitMinMaxHex;
t_SETLIMITMINMAXHEX				m_pSetLimitMinMaxHex; 
t_GETFLOWLIMITMINMAXDBL			m_pGetFlowLimitMinMaxDbl;
t_SETFLOWLIMITMINMAXDBL			m_pSetFlowLimitMinMaxDbl; 
t_GETFLOWLIMITMINMAXHEX			m_pGetFlowLimitMinMaxHex;
t_SETFLOWLIMITMINMAXHEX			m_pSetFlowLimitMinMaxHex; 
t_GETLIMITMINMAXACTIVE			m_pGetLimitMinMaxActive;
t_SETLIMITMINMAXACTIVE			m_pSetLimitMinMaxActive;
t_GETFLOWLIMITMINMAXACTIVE		m_pGetFlowLimitMinMaxActive;
t_SETFLOWLIMITMINMAXACTIVE		m_pSetFlowLimitMinMaxActive;
t_GETSUBTESTCOUNT				m_pGetSubtestCount;
t_GETSUBTESTLIMITSCOUNT			m_pGetSubtestLimitsCount; 
t_GETSUBTESTNAME				m_pGetSubtestName;
t_SETSUBTESTNAME				m_pSetSubtestName; 
t_GETFLOWSUBTESTNAME			m_pGetFlowSubtestName;
t_SETFLOWSUBTESTNAME			m_pSetFlowSubtestName; 
t_GETDELTALIMIT					m_pGetSubtestDeltaLimit;
t_SETDELTALIMIT					m_pSetSubtestDeltaLimit; 
t_GETSUBTESTNOTE				m_pGetSubtestNote;
t_SETSUBTESTNOTE				m_pSetSubtestNote; 
t_GETSUBTESTCOMMENT				m_pGetSubtestComment;
t_SETSUBTESTCOMMENT				m_pSetSubtestComment; 
t_GETFLOWSUBTESTNOTE			m_pGetFlowSubtestNote;
t_SETFLOWSUBTESTNOTE			m_pSetFlowSubtestNote; 
t_GETFLOWSUBTESTCOMMENT			m_pGetFlowSubtestComment;
t_SETFLOWSUBTESTCOMMENT			m_pSetFlowSubtestComment; 
t_GETFLOWLIMITSCALE				m_pGetFlowLimitScale;
t_SETFLOWLIMITSCALE				m_pSetFlowLimitScale; 
t_GETSUBTESTFALSEBIN			m_pGetSubtestFalseBin;
t_SETSUBTESTFALSEBIN			m_pSetSubtestFalseBin; 
t_GETSUBTESTLIMITTRUEBIN		m_pGetSubtestLimitTrueBin;
t_SETSUBTESTLIMITTRUEBIN		m_pSetSubtestLimitTrueBin; 
//Function Management
t_GETFUNCTIONID					m_pGetFunctionID; 
t_ENABLEFUNCTION				m_pEnableFunc;
t_ISFUNCTIONENABLED				m_pIsFunctionEnabled; 
t_GETFUNCNAME					m_pGetFuncName;
t_GETFUNCPARAMCOUNT				m_pGetFuncParamCount; 
//Datalog Management
t_SKIPDATALOG					m_pSkipDatalog;
t_GETPROGRAMNAME				m_pGetProgramName;
t_GETLOTID						m_pGetLotID; 
t_SETLOTID						m_pSetLotID;
t_GETMODULEID					m_pGetModuleID; 
t_GETOPERATORNAME				m_pGetOperatorName;
t_GETSAVESTR					m_pGetSaveString;
t_GETLOGONSTR					m_pGetLoggedOnStatusString;
t_GETPRIV						m_pGetPriv;
t_GETSUBTESTLIMITUNIT			m_pGetSubtestLimitUnit;
t_GETFUNCTIONSCOUNT				m_pGetFunctionsCount;
t_GETSITECOUNT					m_pGetSiteCount; 
t_GETSUBTESTLIMITSCALE			m_pGetSubtestLimitScale;
t_SETSUBTESTLIMITSCALE			m_pSetSubtestLimitScale; 
t_GETPASSEDLIMITINFODOUBLE		m_pGetPassedLimitInfoDouble;
t_GETPASSEDLIMITINFOHEX			m_pGetPassedLimitInfoHex; 
t_GETSUBTESTLIMITTYPE			m_pGetSubtestLimitType;
t_GETPROJPATH					m_pGetProjectDirectoryLocation; 
t_GETSERIALNUMBER				m_pGetSerialNumber;
t_SETSERIALNUMBER				m_pSetSerialNumber; 
t_GETNEXTSERIALNUMBER			m_pGetNextSerialNumber;
t_SETNEXTSERIALNUMBER			m_pSetNextSerialNumber; 
t_GETVATEVERSION				m_pGetVATEVersion;
t_GETTESTERTYPE					m_pGetTesterType;
t_GETDEVICESTARTTESTTIME		m_pGetDeviceStartTestTime; 
t_GETPOSTTESTCOMMENT			m_pGetPostTestComment;
t_SETPOSTTESTCOMMENT			m_pSetPostTestComment; 
t_GETCOMPUTERNAME				m_pGetLocalComputerName;
t_GETCPUTYPE					m_pGetCPUType; 
t_GETTESTEXECUTIONTIME			m_pGetTestExecutionTime; 
t_GETFUNCTIONEXECUTIONTIME		m_pGetFunctionExecutionTime; 
t_GETRESULTDOUBLE				m_pGetResultDouble;
t_SETRESULTDOUBLE				m_pSetResultDouble; 
t_GETRESULTHEX					m_pGetResultHex;
t_SETRESULTHEX					m_pSetResultHex; 
t_GETBIN						m_pGetBin;
t_SETBIN						m_pSetBin;
t_GETDUT_XY						m_pGetDUT_XY;
t_SETDUT_XY						m_pSetDUT_XY; 
t_GETTESTTYPE					m_pGetTestType;
t_SETTESTTYPE					m_pSetTestType; 
t_ISSITEACTIVE					m_pIsSiteActive;

t_ISANYSITEACTIVE				m_pIsAnySiteActive;
t_DISABLESITE					m_pDisableSite;
t_ENABLESITE					m_pEnableSite; 
t_DISABLEALLSITES				m_pDisableAllSites;
t_ENABLEALLSITES				m_pEnableAllSites; 
t_GETALARMBIN					m_pGetAlarmBin;
t_GETHWBIN						m_pGetHWBin;
t_GETBINSTATUS					m_pGetBinStatus; 
t_GETBINNAME					m_pGetBinName;
t_GETSITEBIN					m_pGetSiteBin;
t_FORCESITEBIN					m_pForceSiteBin; 
t_GETTOTALTESTED				m_pGetTotalTested;
t_GETSITETOTALTESTED			m_pGetSiteTotalTested; 
t_GETTOTALPASS					m_pGetTotalPass;
t_GETSITETOTALPASS				m_pGetSiteTotalPass; 
t_GETTOTALFAIL					m_pGetTotalFail;
t_GETSITETOTALFAIL				m_pGetSiteTotalFail; 
t_GETMOSTFAILBIN				m_pGetMostFailBin;
t_GETSITEMOSTFAILBIN			m_pGetSiteMostFailBin; 
t_GETDUTCOUNTINBIN				m_pGetDUTCountInBin;
t_GETSITEDUTCOUNTINBIN			m_pGetSiteDUTCountInBin; 
t_GETDUTCOUNTINHWBIN			m_pGetDUTCountInHWBin; 
t_GETSITEDUTCOUNTINHWBIN		m_pGetSiteDUTCountInHWBin; 
//Robot management
t_INVOKE						m_pInvoke;
t_INVOKEPARAM					m_pInvokeParam; 
t_INVOKESITE					m_pInvokeSite;
t_INVOKEPARAMSITE				m_pInvokeParamSite; 
t_GET							m_pGet;
t_GETSITE						m_pGetSite;
t_GETVAL						m_pGetVal;
t_GETVALSITE					m_pGetValSite;
t_INDEXTO						m_pIndexTo;
t_INDEXTOZ						m_pIndexToZ;
t_GETROBOTNAME					m_pGetRobotName; 
t_SETPARAM						m_pSetParam; 
t_SETVAL						m_pSetVal; 
t_SETPARAMSITE					m_pSetParamSite; 
t_SETVALSITE					m_pSetValSite;
t_GETMISSINGWAFER				m_pGetMissingWafer;
t_GETCOMPLETEDWAFER				m_pGetCompletedWafer; 
t_GETWAFERINPROGRESS			m_pGetWaferInProgress;
t_GETSUBLOTNAME					m_pGetSublotName; 
t_GETTOTALWAFER					m_pGetTotalWafer;
t_GETWAFERLIST					m_pGetWaferList; 
t_SETMISSINGWAFER				m_pSetMissingWafer;
t_SETCOMPLETEDWAFER				m_pSetCompletedWafer; 
t_SETWAFERINPROGRESS			m_pSetWaferInProgress;
t_SETSUBLOTNAME					m_pSetSublotName; 
t_SETTOTALWAFER					m_pSetTotalWafer;
t_SETWAFERLIST					m_pSetWaferList; 
//User String management
t_GETSTDFDATA_CHAR				m_pGetSTDFData_Char;
t_GETSTDFDATA_UCHAR				m_pGetSTDFData_UChar; 
t_GETSTDFDATA_SHORT				m_pGetSTDFData_Short;
t_GETSTDFDATA_USHORT			m_pGetSTDFData_UShort; 
t_GETSTDFDATA_INT				m_pGetSTDFData_Int; 
t_GETSTDFDATA_ULONG				m_pGetSTDFData_ULong; 
t_GETSTDFDATA_FLOAT				m_pGetSTDFData_Float;
t_GETSTDFDATA_STRING			m_pGetSTDFData_String; 
t_SETSTDFDATA_CHAR				m_pSetSTDFData_Char; 
t_SETSTDFDATA_UCHAR				m_pSetSTDFData_UChar; 
t_SETSTDFDATA_SHORT				m_pSetSTDFData_Short;
t_SETSTDFDATA_USHORT			m_pSetSTDFData_UShort; 
t_SETSTDFDATA_INT				m_pSetSTDFData_Int;
t_SETSTDFDATA_ULONG				m_pSetSTDFData_ULong; 
t_SETSTDFDATA_FLOAT				m_pSetSTDFData_Float; 
t_SETSTDFDATA_STRING			m_pSetSTDFData_String;
//Flow Management (new)
t_RUNPROGRAMMANUAL				m_pRunProgramManual;
t_RUNPROGRAM					m_pRunProgram;
t_STOPPROGRAM					m_pStopProgram;
t_GETPROGRAMMODECODE			m_pGetProgramModeCode;
t_SETPROGRAMMODECODE			m_pSetProgramModeCode;
t_GETPROGRAMTESTCODE			m_pGetProgramTestCode;
t_SETPROGRAMTESTCODE			m_pSetProgramTestCode;
t_GETPROGRAMREVISION			m_pGetProgramRevision;
t_SETPROGRAMREVISION			m_pSetProgramRevision;
t_GETOPERATIONSTEPNUMBER		m_pGetOperationStepNumber;
t_SETOPERATIONSTEPNUMBER		m_pSetOperationStepNumber;
t_GETSTATUSIGNOREUNUSEDBOARDS	m_pGetStatusIgnoreUnusedBoards;
//Datalog Management (new)
t_APPENDLOTSUMMARYCOMMENT		m_pAppendLotSummaryComment;
t_CLEARLOTSUMMARYCOMMENTS		m_pClearLotSummaryComments;
t_GETDEVICENAME					m_pGetDeviceName;
t_SETDEVICENAME					m_pSetDeviceName;
//Robot management (new)
t_ONNEWLOT						m_pOnNewLot;
t_SETROBOTALARM					m_pSetRobotAlarm;
t_CLEARROBOTALARM				m_pClearRobotAlarm;
t_SETROBOTWARNING				m_pSetRobotWarning;
t_CLEARROBOTWARNING				m_pClearRobotWarning;
t_GETROBOTINFO					m_pGetRobotInfo;
t_GETMAPCOORDINATES				m_pGetMapCoordinates;
//Common
t_SENDCOMMSTATUS				m_pSendCommStatus;
t_USERLOGGEDONASENGINEER		m_pUserLoggedOnAsEngineer;
t_USERLOGGEDONASOPERATOR		m_pUserLoggedOnAsOperator;
t_GETUSERSTRING					m_pGetUserString;
t_GETSTATUSGEMACTIVE			m_pGetStatusGEMActive;
t_ERRORMESSAGE					m_pErrorMessage;
t_WARNINGMESSAGE				m_pWarningMessage;
t_INFOMESSAGE					m_pInfoMessage;
t_GETUSERDATA					m_pGetUserData;
t_SETUSERDATA					m_pSetUserData;

//Resource Map functions types
t_GETGROUPPINCOUNT				m_pGetGroupPinCount;
t_GETGROUPNAME					m_pGetGroupName;
t_GETPINNAME					m_pGetPinName;
t_GETNUMBEROFGROUPS				m_pGetNumberOfGroups;
t_GETNUMBEROFPINS				m_pGetNumberOfPins;
t_GETGROUPPINMEMBERINDEX		m_pGetGroupPinMemberIndex;
t_GETPINMAPINFO					m_pGetPinMapInfo;
t_GETGROUPPINMEMBERNAME			m_pGetGroupPinMemberName;
//HV Status
t_ISHIGHVOLTAGEENABLED			m_pIsHighVoltageEnabled;
//Dialog
t_RUNMODALDIALOG				m_pRunModalDialog;
t_EDISPLAYINFOWAITBOX			m_pEDisplayInfoWaitBox;
t_EDISPLAYUIWAITBOX				m_pEDisplayUIWaitBox;
t_ECHECKUSEROVERRIDE			m_pECheckUserOverride;
//Time
t_GETTIMERVALUE					m_pGetTimerValue		= NULL;
t_DELAY_T						m_pDelay_T				= NULL;
t_DELAY_S						m_pDelay_S				= NULL;
t_ELAPSEDTIME					m_pElapsedTime			= NULL;
t_CONVERTDELTATICKS				m_pConvertDeltaTicks	= NULL;

//////////////////////////////////////////////////////
FLOWHOOKS_API void InitFManageFunc(//Flow Management 
								   t_ACTIVATEINTERNALLOOP p_ActivateInternalLoop, t_RETEST p_Retest,
								   t_RESTOREFLOWDATA p_RestoreFlowData, t_STOPFLOW p_StopFlow, t_GETRETESTID p_GetRetestID,
								   t_LOADFLOW p_LoadFlow, t_GETFLOWNAME p_GetFlowName, t_GETCURRFLOWNAME p_GetCurrFlowName,
								   //Parameters Management
								   t_GETBOOLPARAMVAL p_GetBoolParamVal, t_SETBOOLPARAMVAL p_SetBoolParamVal,
								   t_GETSTRPARAMVAL p_GetStrParamVal, t_SETSTRPARAMVAL p_SetStrParamVal,
								   t_GETSHORTPARAMVAL p_GetShortParamVal, t_SETSHORTPARAMVAL p_SetShortParamVal,
								   t_GETUSHORTPARAMVAL p_GetUShortParamVal, t_SETUSHORTPARAMVAL p_SetUShortParamVal,
								   t_GETFLOATPARAMVAL p_GetFloatParamVal, t_SETFLOATPARAMVAL p_SetFloatParamVal,
								   t_GETDOUBLEPARAMVAL p_GetDoubleParamVal, t_SETDOUBLEPARAMVAL p_SetDoubleParamVal,
								   t_GETPARAMNAME p_GetParamName, t_GETPARAMTYPE p_GetParamType,
								   //Subtests Managment
								   t_GETLIMITMINMAXDBL p_GetLimitMinMaxDbl, t_SETLIMITMINMAXDBL p_SetLimitMinMaxDbl,
								   t_GETLIMITMINMAXHEX p_GetLimitMinMaxHex, t_SETLIMITMINMAXHEX p_SetLimitMinMaxHex,
								   t_GETFLOWLIMITMINMAXDBL p_GetFlowLimitMinMaxDbl, t_SETFLOWLIMITMINMAXDBL p_SetFlowLimitMinMaxDbl,
								   t_GETFLOWLIMITMINMAXHEX p_GetFlowLimitMinMaxHex, t_SETFLOWLIMITMINMAXHEX p_SetFlowLimitMinMaxHex,
								   t_GETLIMITMINMAXACTIVE p_GetLimitMinMaxActive, t_SETLIMITMINMAXACTIVE p_SetLimitMinMaxActive,
								   t_GETFLOWLIMITMINMAXACTIVE p_GetFlowLimitMinMaxActive,t_SETFLOWLIMITMINMAXACTIVE p_SetFlowLimitMinMaxActive,
								   t_GETSUBTESTCOUNT p_GetSubtestCount, t_GETSUBTESTLIMITSCOUNT p_GetSubtestLimitsCount, 
								   t_GETSUBTESTNAME p_GetSubtestName, t_SETSUBTESTNAME p_SetSubtestName,
								   t_GETFLOWSUBTESTNAME p_GetFlowSubtestName, t_SETFLOWSUBTESTNAME p_SetFlowSubtestName,
								   t_GETDELTALIMIT p_GetSubtestDeltaLimit, t_SETDELTALIMIT p_SetSubtestDeltaLimit,
								   t_GETSUBTESTNOTE p_GetSubtestNote, t_SETSUBTESTNOTE p_SetSubtestNote,
								   t_GETSUBTESTCOMMENT p_GetSubtestComment, t_SETSUBTESTCOMMENT p_SetSubtestComment,
								   t_GETFLOWSUBTESTNOTE p_GetFlowSubtestNote, t_SETFLOWSUBTESTNOTE p_SetFlowSubtestNote,
								   t_GETFLOWSUBTESTCOMMENT p_GetFlowSubtestComment, t_SETFLOWSUBTESTCOMMENT p_SetFlowSubtestComment,
								   t_GETFLOWLIMITSCALE p_GetFlowLimitScale, t_SETFLOWLIMITSCALE p_SetFlowLimitScale,
								   t_GETSUBTESTFALSEBIN p_GetSubtestFalseBin, t_SETSUBTESTFALSEBIN p_SetSubtestFalseBin,
								   t_GETSUBTESTLIMITTRUEBIN p_GetSubtestLimitTrueBin, t_SETSUBTESTLIMITTRUEBIN p_SetSubtestLimitTrueBin,
								   //Function Management
								   t_GETFUNCTIONID p_GetFunctionID, t_ENABLEFUNCTION p_EnableFunc,
								   t_ISFUNCTIONENABLED p_IsFunctionEnabled, t_GETFUNCNAME p_GetFuncName, 
								   t_GETFUNCPARAMCOUNT p_GetFuncParamCount,
								   //Datalog Management
								   t_SKIPDATALOG p_SkipDatalog, t_GETPROGRAMNAME p_GetProgramName,
								   t_GETLOTID p_GetLotID, t_SETLOTID p_SetLotID, t_GETMODULEID p_GetModuleID,
								   t_GETOPERATORNAME p_GetOperatorName, t_GETSUBTESTLIMITUNIT p_GetSubtestLimitUnit,
								   t_GETFUNCTIONSCOUNT p_GetFunctionsCount, t_GETSITECOUNT p_GetSiteCount,
								   t_GETSUBTESTLIMITSCALE p_GetSubtestLimitScale, t_SETSUBTESTLIMITSCALE p_SetSubtestLimitScale,
								   t_GETPASSEDLIMITINFODOUBLE p_GetPassedLimitInfoDouble, t_GETPASSEDLIMITINFOHEX p_GetPassedLimitInfoHex,
								   t_GETSUBTESTLIMITTYPE p_GetSubtestLimitType, t_GETPROJPATH p_GetProjectDirectoryLocation,
								   t_GETSERIALNUMBER p_GetSerialNumber, t_SETSERIALNUMBER p_SetSerialNumber,
								   t_GETNEXTSERIALNUMBER p_GetNextSerialNumber, t_SETNEXTSERIALNUMBER p_SetNextSerialNumber,
								   t_GETVATEVERSION p_GetVATEVersion, t_GETDEVICESTARTTESTTIME p_GetDeviceStartTestTime,
								   t_GETPOSTTESTCOMMENT p_GetPostTestComment,  t_SETPOSTTESTCOMMENT p_SetPostTestComment, 
								   t_GETCOMPUTERNAME p_GetLocalComputerName, t_GETCPUTYPE p_GetCPUType, 
								   t_GETTESTEXECUTIONTIME p_GetTestExecutionTime, t_GETFUNCTIONEXECUTIONTIME p_GetFunctionExecutionTime,
								   t_GETRESULTDOUBLE p_GetResultDouble, t_SETRESULTDOUBLE p_SetResultDouble,
								   t_GETRESULTHEX p_GetResultHex, t_SETRESULTHEX p_SetResultHex,
								   t_GETBIN p_GetBin,   t_SETBIN p_SetBin,   t_GETDUT_XY p_GetDUT_XY, t_SETDUT_XY p_SetDUT_XY,
								   t_GETTESTTYPE p_GetTestType, t_SETTESTTYPE p_SetTestType,
								   t_ISSITEACTIVE p_IsSiteActive, t_DISABLESITE p_DisableSite, t_ENABLESITE p_EnableSite,
								   t_DISABLEALLSITES p_DisableAllSites, t_ENABLEALLSITES p_EnableAllSites,
								   t_GETALARMBIN p_GetAlarmBin, t_GETHWBIN p_GetHWBin, t_GETBINSTATUS p_GetBinStatus, 
								   t_GETBINNAME p_GetBinName, t_GETSITEBIN p_GetSiteBin, t_FORCESITEBIN p_ForceSiteBin,
								   t_GETTOTALTESTED p_GetTotalTested, t_GETSITETOTALTESTED p_GetSiteTotalTested,
								   t_GETTOTALPASS p_GetTotalPass,	 t_GETSITETOTALPASS p_GetSiteTotalPass,
								   t_GETTOTALFAIL p_GetTotalFail, t_GETSITETOTALFAIL p_GetSiteTotalFail,
								   t_GETMOSTFAILBIN p_GetMostFailBin, t_GETSITEMOSTFAILBIN p_GetSiteMostFailBin,
								   t_GETDUTCOUNTINBIN p_GetDUTCountInBin, t_GETSITEDUTCOUNTINBIN p_GetSiteDUTCountInBin,
								   t_GETDUTCOUNTINHWBIN p_GetDUTCountInHWBin, t_GETSITEDUTCOUNTINHWBIN p_GetSiteDUTCountInHWBin,
								   //Robot management
								   t_INVOKE p_Invoke, t_INVOKEPARAM p_InvokeParam, t_INVOKESITE p_InvokeSite,	t_INVOKEPARAMSITE p_InvokeParamSite,
								   t_GET p_Get, t_GETSITE p_GetSite, t_GETVAL p_GetVal, t_GETVALSITE p_GetValSite,
								   t_INDEXTO p_IndexTo, t_INDEXTOZ p_IndexToZ, t_GETROBOTNAME p_GetRobotName,
								   t_SETPARAM p_SetParam, t_SETVAL p_SetVal, t_SETPARAMSITE p_SetParamSite, t_SETVALSITE p_SetValSite,
								   t_GETMISSINGWAFER p_GetMissingWafer, t_GETCOMPLETEDWAFER p_GetCompletedWafer, 
								   t_GETWAFERINPROGRESS p_GetWaferInProgress, t_GETSUBLOTNAME p_GetSublotName,
								   t_GETTOTALWAFER p_GetTotalWafer, t_GETWAFERLIST p_GetWaferList,
								   t_SETMISSINGWAFER p_SetMissingWafer, t_SETCOMPLETEDWAFER p_SetCompletedWafer,
								   t_SETWAFERINPROGRESS p_SetWaferInProgress, t_SETSUBLOTNAME p_SetSublotName,
								   t_SETTOTALWAFER p_SetTotalWafer, t_SETWAFERLIST p_SetWaferList,
								   //User String management
								   t_GETSTDFDATA_CHAR p_GetSTDFData_Char, t_GETSTDFDATA_UCHAR p_GetSTDFData_UChar,
								   t_GETSTDFDATA_SHORT p_GetSTDFData_Short, t_GETSTDFDATA_USHORT p_GetSTDFData_UShort,
								   t_GETSTDFDATA_INT p_GetSTDFData_Int, t_GETSTDFDATA_ULONG p_GetSTDFData_ULong,
								   t_GETSTDFDATA_FLOAT p_GetSTDFData_Float, t_GETSTDFDATA_STRING p_GetSTDFData_String,
								   t_SETSTDFDATA_CHAR p_SetSTDFData_Char, t_SETSTDFDATA_UCHAR p_SetSTDFData_UChar,
								   t_SETSTDFDATA_SHORT p_SetSTDFData_Short, t_SETSTDFDATA_USHORT p_SetSTDFData_UShort,
								   t_SETSTDFDATA_INT p_SetSTDFData_Int, t_SETSTDFDATA_ULONG p_SetSTDFData_ULong,
								   t_SETSTDFDATA_FLOAT p_SetSTDFData_Float, t_SETSTDFDATA_STRING p_SetSTDFData_String,
								   //Flow Management (new)
								   t_RUNPROGRAMMANUAL p_RunProgramManual, t_RUNPROGRAM p_RunProgram, t_STOPPROGRAM p_StopProgram,
								   t_GETPROGRAMMODECODE p_GetProgramModeCode, t_SETPROGRAMMODECODE p_SetProgramModeCode,
								   t_GETPROGRAMTESTCODE p_GetProgramTestCode, t_SETPROGRAMTESTCODE p_SetProgramTestCode,
								   t_GETPROGRAMREVISION p_GetProgramRevision, t_SETPROGRAMREVISION p_SetProgramRevision,
								   t_GETOPERATIONSTEPNUMBER p_GetOperationStepNumber, t_SETOPERATIONSTEPNUMBER p_SetOperationStepNumber,
								   t_GETSTATUSIGNOREUNUSEDBOARDS p_GetStatusIgnoreUnusedBoards,
								   //Datalog Management (new)
								   t_APPENDLOTSUMMARYCOMMENT p_AppendLotSummaryComment, t_CLEARLOTSUMMARYCOMMENTS p_ClearLotSummaryComments,
								   t_GETDEVICENAME p_GetDeviceName, t_SETDEVICENAME p_SetDeviceName,
								   //Robot management (new)
								   t_ONNEWLOT p_OnNewLot,t_SETROBOTALARM p_SetRobotAlarm, t_CLEARROBOTALARM p_ClearRobotAlarm,
								   t_SETROBOTWARNING p_SetRobotWarning, t_CLEARROBOTWARNING p_ClearRobotWarning,
								   t_GETROBOTINFO p_GetRobotInfo, t_GETMAPCOORDINATES p_GetMapCoordinates,
								   //Common
								   t_SENDCOMMSTATUS p_SendCommStatus, t_USERLOGGEDONASENGINEER p_UserLoggedOnAsEngineer,
								   t_USERLOGGEDONASOPERATOR p_UserLoggedOnAsOperator, t_GETUSERSTRING p_GetUserString,
								   t_GETSTATUSGEMACTIVE p_GetStatusGEMActive, t_ERRORMESSAGE p_ErrorMessage,
								   t_GETTESTERTYPE p_GetTesterType, t_GETSAVESTR p_GetSaveString,
								   t_GETLOGONSTR p_GetLoggedOnStatusString, t_GETPRIV p_GetPriv,
								   //Datalog additional information
								   t_GETUSERDATA p_GetUserData, t_SETUSERDATA p_SetUserData,
								   //Res Map Functions
								   t_GETGROUPPINCOUNT p_GetGroupPinCount, t_GETGROUPNAME p_GetGroupName,
								   t_GETPINNAME p_GetPinName, t_GETNUMBEROFGROUPS p_GetNumberOfGroups,
								   t_GETNUMBEROFPINS p_GetNumberOfPins, t_GETGROUPPINMEMBERINDEX p_GetGroupPinMemberIndex,
								   t_GETPINMAPINFO p_GetPinMapInfo, t_GETGROUPPINMEMBERNAME p_GetGroupPinMemberName,
								   //HV Status
								   t_ISHIGHVOLTAGEENABLED p_IsHighVoltageEnabled,
								   //Datalog Management
								   t_ISANYSITEACTIVE p_IsAnySiteActive,
								   //Dialog
								   t_RUNMODALDIALOG p_RunModalDialog, t_EDISPLAYINFOWAITBOX	p_EDisplayInfoWaitBox,
								   t_EDISPLAYUIWAITBOX p_EDisplayUIWaitBox, t_ECHECKUSEROVERRIDE p_ECheckUserOverride,
								   //Common
								   t_WARNINGMESSAGE p_WarningMessage, t_INFOMESSAGE p_InfoMessage)
{
	//Flow Management 
	m_pActivateInternalLoop				= p_ActivateInternalLoop;
		
	m_pRetest							= p_Retest;
	m_pRestoreFlowData					= p_RestoreFlowData;

	m_pStopFlow							= p_StopFlow;
	m_pGetRetestID						= p_GetRetestID;

	m_pLoadFlow							= p_LoadFlow;
	m_pGetFlowName						= p_GetFlowName;
	m_pGetCurrFlowName					= p_GetCurrFlowName;

	m_pGetNextSerialNumber				= p_GetNextSerialNumber;
	m_pSetNextSerialNumber				= p_SetNextSerialNumber;
	//Parameters Management
	m_pGetBoolParamVal					= p_GetBoolParamVal;
	m_pSetBoolParamVal					= p_SetBoolParamVal;

	m_pGetStrParamVal					= p_GetStrParamVal;
	m_pSetStrParamVal					= p_SetStrParamVal;

	m_pGetShortParamVal					= p_GetShortParamVal;
	m_pSetShortParamVal					= p_SetShortParamVal;

	m_pGetUShortParamVal				= p_GetUShortParamVal;
	m_pSetUShortParamVal				= p_SetUShortParamVal;

	m_pGetFloatParamVal					= p_GetFloatParamVal;
	m_pSetFloatParamVal					= p_SetFloatParamVal;

	m_pGetDoubleParamVal				= p_GetDoubleParamVal;
	m_pSetDoubleParamVal				= p_SetDoubleParamVal;
	//Subtests Managment

	m_pGetSubtestDeltaLimit				= p_GetSubtestDeltaLimit;
	m_pSetSubtestDeltaLimit				= p_SetSubtestDeltaLimit;

	m_pGetSubtestLimitTrueBin			= p_GetSubtestLimitTrueBin;
	m_pSetSubtestLimitTrueBin			= p_SetSubtestLimitTrueBin;

	//Flow functions
	m_pGetFlowLimitMinMaxDbl			= p_GetFlowLimitMinMaxDbl;
	m_pSetFlowLimitMinMaxDbl			= p_SetFlowLimitMinMaxDbl;

	m_pGetFlowLimitMinMaxHex			= p_GetFlowLimitMinMaxHex;
	m_pSetFlowLimitMinMaxHex			= p_SetFlowLimitMinMaxHex;

	m_pGetFlowLimitMinMaxActive			= p_GetFlowLimitMinMaxActive;
	m_pSetFlowLimitMinMaxActive			= p_SetFlowLimitMinMaxActive;

	m_pGetSubtestCount					= p_GetSubtestCount;
	m_pGetSubtestLimitsCount			= p_GetSubtestLimitsCount;

	m_pGetFlowSubtestName				= p_GetFlowSubtestName;
	m_pSetFlowSubtestName				= p_SetFlowSubtestName;

	m_pGetFlowSubtestNote				= p_GetFlowSubtestNote;
	m_pSetFlowSubtestNote				= p_SetFlowSubtestNote;

	m_pGetFlowSubtestComment			= p_GetFlowSubtestComment;
	m_pSetFlowSubtestComment			= p_SetFlowSubtestComment;

	m_pGetFlowLimitScale				= p_GetFlowLimitScale;
	m_pSetFlowLimitScale				= p_SetFlowLimitScale;

	m_pGetSubtestLimitType				= p_GetSubtestLimitType;
	m_pGetSubtestLimitUnit				= p_GetSubtestLimitUnit;

	//Function Management
	m_pGetFunctionID					= p_GetFunctionID;
	m_pGetFunctionsCount				= p_GetFunctionsCount;

	m_pEnableFunc						= p_EnableFunc;
	m_pIsFunctionEnabled				= p_IsFunctionEnabled;

	m_pGetParamName						= p_GetParamName;
	m_pGetParamType						= p_GetParamType;

	m_pGetFuncName						= p_GetFuncName;
	m_pGetFuncParamCount				= p_GetFuncParamCount;

	//Datalog functions
	m_pSkipDatalog						= p_SkipDatalog;

	m_pGetLimitMinMaxDbl				= p_GetLimitMinMaxDbl;
	m_pSetLimitMinMaxDbl				= p_SetLimitMinMaxDbl;

	m_pGetLimitMinMaxHex				= p_GetLimitMinMaxHex;
	m_pSetLimitMinMaxHex				= p_SetLimitMinMaxHex;

	m_pGetLimitMinMaxActive				= p_GetLimitMinMaxActive;
	m_pSetLimitMinMaxActive				= p_SetLimitMinMaxActive;

	m_pGetSubtestName					= p_GetSubtestName;
	m_pSetSubtestName					= p_SetSubtestName;

	m_pGetSubtestNote					= p_GetSubtestNote;
	m_pSetSubtestNote					= p_SetSubtestNote;

	m_pGetSubtestComment				= p_GetSubtestComment;
	m_pSetSubtestComment				= p_SetSubtestComment;

	m_pGetSubtestLimitScale				= p_GetSubtestLimitScale;
	m_pSetSubtestLimitScale				= p_SetSubtestLimitScale;

	//Datalog Management
	m_pGetDeviceStartTestTime			= p_GetDeviceStartTestTime;

	m_pGetSerialNumber					= p_GetSerialNumber;
	m_pSetSerialNumber					= p_SetSerialNumber;

	m_pGetPostTestComment				= p_GetPostTestComment;
	m_pSetPostTestComment				= p_SetPostTestComment;

	m_pGetTestExecutionTime				= p_GetTestExecutionTime;
	m_pGetFunctionExecutionTime			= p_GetFunctionExecutionTime;

	m_pGetResultDouble					= p_GetResultDouble;
	m_pSetResultDouble					= p_SetResultDouble;

	m_pGetResultHex						= p_GetResultHex;
	m_pSetResultHex						= p_SetResultHex;

	m_pGetProgramName					= p_GetProgramName;
	m_pGetProjectDirectoryLocation		= p_GetProjectDirectoryLocation;

	m_pGetLotID							= p_GetLotID;
	m_pSetLotID							= p_SetLotID;
	m_pGetModuleID						= p_GetModuleID;

	m_pGetOperatorName					= p_GetOperatorName;
	m_pGetVATEVersion					= p_GetVATEVersion;

	m_pGetPassedLimitInfoDouble			= p_GetPassedLimitInfoDouble;
	m_pGetPassedLimitInfoHex			= p_GetPassedLimitInfoHex;

	m_pGetLocalComputerName				= p_GetLocalComputerName;
	m_pGetCPUType						= p_GetCPUType;

	m_pGetBin							= p_GetBin;
	m_pSetBin							= p_SetBin;

	m_pGetDUT_XY						= p_GetDUT_XY;
	m_pSetDUT_XY						= p_SetDUT_XY;

	m_pGetTestType						= p_GetTestType;
	m_pSetTestType						= p_SetTestType;

	m_pGetSiteCount						= p_GetSiteCount;
	m_pIsSiteActive						= p_IsSiteActive;

	m_pIsAnySiteActive					= p_IsAnySiteActive;

	m_pEnableSite						= p_EnableSite;
	m_pDisableSite						= p_DisableSite;

	m_pEnableAllSites					= p_EnableAllSites;
	m_pDisableAllSites					= p_DisableAllSites;

	m_pGetAlarmBin						= p_GetAlarmBin;

	m_pGetHWBin							= p_GetHWBin;
	m_pGetBinStatus						= p_GetBinStatus;

	m_pGetBinName						= p_GetBinName;

	m_pGetSubtestFalseBin				= p_GetSubtestFalseBin;
	m_pSetSubtestFalseBin				= p_SetSubtestFalseBin;

	m_pGetSiteBin						= p_GetSiteBin;
	m_pForceSiteBin						= p_ForceSiteBin;

	m_pGetTotalTested					= p_GetTotalTested;
	m_pGetSiteTotalTested				= p_GetSiteTotalTested;

	m_pGetTotalPass						= p_GetTotalPass;
	m_pGetSiteTotalPass					= p_GetSiteTotalPass;

	m_pGetTotalFail						= p_GetTotalFail;
	m_pGetSiteTotalFail					= p_GetSiteTotalFail;

	m_pGetMostFailBin					= p_GetMostFailBin;
	m_pGetSiteMostFailBin				= p_GetSiteMostFailBin;

	m_pGetDUTCountInBin					= p_GetDUTCountInBin;
	m_pGetSiteDUTCountInBin				= p_GetSiteDUTCountInBin;

	m_pGetDUTCountInHWBin				= p_GetDUTCountInHWBin;
	m_pGetSiteDUTCountInHWBin			= p_GetSiteDUTCountInHWBin;

	//Robot management
	m_pInvoke							= p_Invoke;
	m_pInvokeParam						= p_InvokeParam;
	m_pInvokeSite						= p_InvokeSite;
	m_pInvokeParamSite					= p_InvokeParamSite;

	m_pGet								= p_Get;
	m_pGetSite							= p_GetSite;
	m_pGetVal							= p_GetVal;
	m_pGetValSite						= p_GetValSite;
	m_pIndexTo							= p_IndexTo;
	m_pIndexToZ							= p_IndexToZ;
	m_pGetRobotName						= p_GetRobotName;

	m_pSetParam							= p_SetParam;
	m_pSetVal							= p_SetVal;
	m_pSetParamSite						= p_SetParamSite;
	m_pSetValSite						= p_SetValSite;

	m_pGetMissingWafer					= p_GetMissingWafer;
	m_pGetCompletedWafer				= p_GetCompletedWafer;
	m_pGetWaferInProgress				= p_GetWaferInProgress;
	m_pGetSublotName					= p_GetSublotName;
	m_pGetTotalWafer					= p_GetTotalWafer;
	m_pGetWaferList						= p_GetWaferList;

	m_pSetMissingWafer					= p_SetMissingWafer;
	m_pSetCompletedWafer				= p_SetCompletedWafer;
	m_pSetWaferInProgress				= p_SetWaferInProgress;
	m_pSetSublotName					= p_SetSublotName;
	m_pSetTotalWafer					= p_SetTotalWafer;
	m_pSetWaferList						= p_SetWaferList;

	m_pGetSTDFData_Char					= p_GetSTDFData_Char;
	m_pGetSTDFData_UChar				= p_GetSTDFData_UChar;
	m_pGetSTDFData_Short				= p_GetSTDFData_Short;
	m_pGetSTDFData_UShort				= p_GetSTDFData_UShort;
	m_pGetSTDFData_Int					= p_GetSTDFData_Int;
	m_pGetSTDFData_ULong				= p_GetSTDFData_ULong;
	m_pGetSTDFData_Float				= p_GetSTDFData_Float;
	m_pGetSTDFData_String				= p_GetSTDFData_String;

	m_pSetSTDFData_Char					= p_SetSTDFData_Char;
	m_pSetSTDFData_UChar				= p_SetSTDFData_UChar;
	m_pSetSTDFData_Short				= p_SetSTDFData_Short;
	m_pSetSTDFData_UShort				= p_SetSTDFData_UShort;
	m_pSetSTDFData_Int					= p_SetSTDFData_Int;
	m_pSetSTDFData_ULong				= p_SetSTDFData_ULong;
	m_pSetSTDFData_Float				= p_SetSTDFData_Float;
	m_pSetSTDFData_String				= p_SetSTDFData_String;
	//Flow Management (new)
	m_pRunProgramManual					= p_RunProgramManual;
	m_pRunProgram						= p_RunProgram;
	m_pStopProgram						= p_StopProgram;
	m_pGetProgramModeCode				= p_GetProgramModeCode;
	m_pSetProgramModeCode				= p_SetProgramModeCode;
	m_pGetProgramTestCode				= p_GetProgramTestCode;
	m_pSetProgramTestCode				= p_SetProgramTestCode;
	m_pGetProgramRevision				= p_GetProgramRevision;
	m_pSetProgramRevision				= p_SetProgramRevision;
	m_pGetOperationStepNumber			= p_GetOperationStepNumber;
	m_pSetOperationStepNumber			= p_SetOperationStepNumber,
	m_pGetStatusIgnoreUnusedBoards		= p_GetStatusIgnoreUnusedBoards;
	//Datalog Management (new)
	m_pAppendLotSummaryComment			= p_AppendLotSummaryComment;
	m_pClearLotSummaryComments			= p_ClearLotSummaryComments;
	m_pGetDeviceName					= p_GetDeviceName;
	m_pSetDeviceName					= p_SetDeviceName;
	//Robot management (new)
	m_pOnNewLot							= p_OnNewLot;
	m_pSetRobotAlarm					= p_SetRobotAlarm;
	m_pClearRobotAlarm					= p_ClearRobotAlarm;
	m_pSetRobotWarning					= p_SetRobotWarning;
	m_pClearRobotWarning				= p_ClearRobotWarning;
	m_pGetRobotInfo						= p_GetRobotInfo;
	m_pGetMapCoordinates				= p_GetMapCoordinates;
	//Common
	m_pSendCommStatus					= p_SendCommStatus;
	m_pUserLoggedOnAsEngineer			= p_UserLoggedOnAsEngineer;
	m_pUserLoggedOnAsOperator			= p_UserLoggedOnAsOperator;
	m_pGetUserString					= p_GetUserString;
	m_pGetStatusGEMActive				= p_GetStatusGEMActive;
	m_pErrorMessage						= p_ErrorMessage;
	m_pWarningMessage					= p_WarningMessage;
	m_pInfoMessage						= p_InfoMessage;
	m_pGetTesterType					= p_GetTesterType;
	m_pGetSaveString					= p_GetSaveString;
	m_pGetLoggedOnStatusString			= p_GetLoggedOnStatusString;
	m_pGetPriv							= p_GetPriv;
	//Datalog additional information
	m_pGetUserData						= p_GetUserData;
	m_pSetUserData						= p_SetUserData;
	//Res Map Functions
	m_pGetGroupPinCount					= p_GetGroupPinCount;
	m_pGetGroupName						= p_GetGroupName;
	m_pGetPinName						= p_GetPinName;
	m_pGetNumberOfGroups				= p_GetNumberOfGroups;
	m_pGetNumberOfPins					= p_GetNumberOfPins;
	m_pGetGroupPinMemberIndex			= p_GetGroupPinMemberIndex;
	m_pGetPinMapInfo					= p_GetPinMapInfo;
	m_pGetGroupPinMemberName			= p_GetGroupPinMemberName;
	//HV Status
	m_pIsHighVoltageEnabled				= p_IsHighVoltageEnabled;
	//Dialog
	m_pRunModalDialog					= p_RunModalDialog;
	m_pEDisplayInfoWaitBox				= p_EDisplayInfoWaitBox;
	m_pEDisplayUIWaitBox				= p_EDisplayUIWaitBox;
	m_pECheckUserOverride				= p_ECheckUserOverride;
	//Time
	char *pBase;
	size_t len;
	errno_t err = _dupenv_s( &pBase, &len, "CSC_VATE_BASE" );
	if(!err)
	{
		char DllFileName[256];
		//get pointer for IsSitesEnabled function from PLUGIN_AGENT_GetSitesCondition
		strcpy_s(DllFileName, pBase);
		strcat_s(DllFileName, "\\system\\Bin\\PLUGIN_AGENT2.dll");
		HMODULE hDLL = LoadLibrary(DllFileName);
		if(hDLL)
		{
			m_pGetTimerValue		= (t_GETTIMERVALUE)GetProcAddress(hDLL, "PLUGIN_AGENT_GetTimerValue");
			m_pDelay_T				= (t_DELAY_T)GetProcAddress(hDLL, "PLUGIN_AGENT_Delay_D_i2c");
			m_pDelay_S				= (t_DELAY_S)GetProcAddress(hDLL, "PLUGIN_AGENT_Delay_F_i2c");
			m_pElapsedTime			= (t_ELAPSEDTIME)GetProcAddress(hDLL, "PLUGIN_AGENT_ElapsedTime");
			m_pConvertDeltaTicks	= (t_CONVERTDELTATICKS)GetProcAddress(hDLL, "PLUGIN_AGENT_ConvertDeltaTicks");
		}
	}
}

//Flow Management
bool FlowManagementFunctions::RunProgramManual()
{
	if(m_pRunProgramManual)
		return m_pRunProgramManual();

	return false;
}

bool FlowManagementFunctions::RunProgram()
{
	if(m_pRunProgram)
		return m_pRunProgram();

	return false;
} 

bool FlowManagementFunctions::StopTestProgram()
{
	if(m_pStopProgram)
		return m_pStopProgram();

	return false;
}

bool FlowManagementFunctions::ActivateInternalLoop(bool bActivate)
{
	if(m_pActivateInternalLoop)
		return m_pActivateInternalLoop(bActivate);

	return false;
}

bool FlowManagementFunctions::Retest(int iRetestID)
{
	if(m_pRetest)
		return m_pRetest(iRetestID);

	return false;
}

bool FlowManagementFunctions::RestoreFlowData(bool bRestore)
{
	if(m_pRestoreFlowData)
		return m_pRestoreFlowData(bRestore);

	return false;
}

bool FlowManagementFunctions::GetRetestID(int &iID)
{
	if(m_pGetRetestID)
		return m_pGetRetestID(iID);

	return false;
}

bool FlowManagementFunctions::GetNextSerialNumber(int &iNextSerial)
{
	if(m_pGetNextSerialNumber)
		return m_pGetNextSerialNumber(iNextSerial);

	return false;
}

bool FlowManagementFunctions::SetNextSerialNumber(int iNextSerial)
{
	if(m_pSetNextSerialNumber)
		return m_pSetNextSerialNumber(iNextSerial);

	return false;
}

bool FlowManagementFunctions::StopFlow()
{
	if(m_pStopFlow)
		return m_pStopFlow();

	return false;
}

bool FlowManagementFunctions::LoadFlow(char * szFlowName)
{
	if(m_pLoadFlow)
		return m_pLoadFlow(szFlowName);

	return false;
}

bool FlowManagementFunctions::GetFlowName(char * szFlowName, int iStrLen)
{
	if(m_pGetFlowName)
		return m_pGetFlowName(szFlowName, iStrLen);

	return false;
}

bool FlowManagementFunctions::GetCurrentFlowName(char * szFlowName, int iStrLen)
{
	if(m_pGetCurrFlowName)
		return m_pGetCurrFlowName(szFlowName, iStrLen);

	return false;
}

bool FlowManagementFunctions::GetProgramName(char *szName, int iStrLen)
{
	if(m_pGetProgramName)
		return m_pGetProgramName(szName, iStrLen);

	return false;
}

bool FlowManagementFunctions::GetProjectDirectoryLocation(char *szPath, int iStrLen)
{
	if(m_pGetProjectDirectoryLocation)
		return m_pGetProjectDirectoryLocation(szPath, iStrLen);

	return false;
}

bool FlowManagementFunctions::GetProgramModeCode(char* szCode, int iStrLen)
{
	if(m_pGetProgramModeCode)
		return m_pGetProgramModeCode(szCode, iStrLen);

	return false;
}

bool FlowManagementFunctions::SetProgramModeCode(const char* szCode)
{
	if(m_pSetProgramModeCode)
		return m_pSetProgramModeCode(szCode);

	return false;
}

bool FlowManagementFunctions::GetProgramTestCode(char* szCode, int iStrLen)
{
	if(m_pGetProgramTestCode)
		return m_pGetProgramTestCode(szCode, iStrLen);

	return false;
}

bool FlowManagementFunctions::SetProgramTestCode(const char* szCode)
{
	if(m_pSetProgramTestCode)
		return m_pSetProgramTestCode(szCode);

	return false;
}

bool FlowManagementFunctions::GetProgramRevision(char* szRev, int iStrLen)
{
	if(m_pGetProgramRevision)
		return m_pGetProgramRevision(szRev, iStrLen);

	return false;
}

bool FlowManagementFunctions::SetProgramRevision(const char* szRev)
{
	if(m_pSetProgramRevision)
		return m_pSetProgramRevision(szRev);

	return false;
}

bool FlowManagementFunctions::GetOperationStepNumber(char* szStep, int iStrLen)
{
	if(m_pGetOperationStepNumber)
		return m_pGetOperationStepNumber(szStep, iStrLen);

	return false;
}

bool FlowManagementFunctions::SetOperationStepNumber(const char* szStep)
{
	if(m_pSetOperationStepNumber)
		return m_pSetOperationStepNumber(szStep);

	return false;
}

bool FlowManagementFunctions::GetStatusIgnoreUnusedBoards(bool &bIgnore)
{
	if(m_pGetStatusIgnoreUnusedBoards)
		return m_pGetStatusIgnoreUnusedBoards(bIgnore);

	return false;
}

//Function Management
bool FlowFunctions::GetFunctionID(int iFunctIndxInFlow, int& iFunctIndxInList)
{
	if(m_pGetFunctionID)
		return m_pGetFunctionID(iFunctIndxInFlow, iFunctIndxInList);

	return false;
}
bool FlowFunctions::GetFunctionsCount(int &iCount)
{
	if(!m_pGetFunctionsCount || ((iCount = m_pGetFunctionsCount()) == -1))
		return false;
		
	return true;
}

bool FlowFunctions::GetFunctionName(int iFunctIndxInFlow, char * szFuncName, int iStrLen)
{
	if(m_pGetFuncName)
		return m_pGetFuncName(iFunctIndxInFlow, szFuncName, iStrLen);

	return false;
}
bool FlowFunctions::GetFunctionParametersCount(int iFunctIndxInFlow, int & iParamCount)
{
	if(m_pGetFuncParamCount) 
		return m_pGetFuncParamCount(iFunctIndxInFlow, iParamCount);

	return false;
}

bool FlowFunctions::EnableFunction(int iFunctIndxInFlow, bool bEnable)
{
	if(m_pEnableFunc)
		return m_pEnableFunc(iFunctIndxInFlow, bEnable);

	return false;
}

bool FlowFunctions::IsFunctionEnabled(int iFunctIndxInFlow)
{
	if(m_pIsFunctionEnabled)
		return m_pIsFunctionEnabled(iFunctIndxInFlow);

	return false;
}

//Parameters Management
bool FlowFunctions::GetParameterName(int iFunctIndxInFlow, int iParIndx, char * szParName, int iStrLen)
{
	if(m_pGetParamName)	 
		return m_pGetParamName(iFunctIndxInFlow, iParIndx, szParName, iStrLen);

	return false;
}

bool FlowFunctions::GetParameterType(int iFunctIndxInFlow, int iParIndx, t_PARAM_TYPE &iType)
{
	if(m_pGetParamType)
		return m_pGetParamType(iFunctIndxInFlow, iParIndx, (int&)iType);

	return false;
}

bool FlowFunctions::GetBoolParameterValue(int iFunctIndxInFlow, int iParIndx, bool &bValue)
{
	if(m_pGetBoolParamVal)	 
		return m_pGetBoolParamVal(iFunctIndxInFlow, iParIndx, bValue);

	return false;
}

bool FlowFunctions::SetBoolParameterValue(int iFunctIndxInFlow, int iParIndx, bool  bValue)
{
	if(m_pSetBoolParamVal)	 
		return m_pSetBoolParamVal(iFunctIndxInFlow, iParIndx, bValue);

	return false;
}

bool FlowFunctions::GetStrParameterValue(int iFunctIndxInFlow, int iParIndx, char *szVal, int iStrLen)
{
	if(m_pGetStrParamVal)	 
		return m_pGetStrParamVal(iFunctIndxInFlow, iParIndx, szVal, iStrLen);

	return false;

}

bool FlowFunctions::SetStrParameterValue(int iFunctIndxInFlow, int iParIndx, char *szVal)
{
	if(m_pSetStrParamVal)	 
		return m_pSetStrParamVal(iFunctIndxInFlow, iParIndx, szVal);

	return false;
}

bool FlowFunctions::GetShortParameterValue(int iFunctIndxInFlow, int iParIndx, short &shValue)
{
	if(m_pGetShortParamVal)	 
		return m_pGetShortParamVal(iFunctIndxInFlow, iParIndx, shValue);

	return false;
}

bool FlowFunctions::SetShortParameterValue(int iFunctIndxInFlow, int iParIndx, short  shValue)
{
	if(m_pSetShortParamVal)	 
		return m_pSetShortParamVal(iFunctIndxInFlow, iParIndx, shValue);

	return false;
}

bool FlowFunctions::GetUShortParameterValue(int iFunctIndxInFlow, int iParIndx, unsigned short &ushVal)
{
	if(m_pGetUShortParamVal)	 
		return m_pGetUShortParamVal(iFunctIndxInFlow, iParIndx, ushVal);

	return false;
}

bool FlowFunctions::SetUShortParameterValue(int iFunctIndxInFlow, int iParIndx, unsigned short  ushVal)
{
	if(m_pSetUShortParamVal)	 
		return m_pSetUShortParamVal(iFunctIndxInFlow, iParIndx, ushVal);

	return false;
}

bool FlowFunctions::GetFloatParameterValue(int iFunctIndxInFlow, int iParIndx, float &fVal)
{
	if(m_pGetFloatParamVal)	 
		return m_pGetFloatParamVal(iFunctIndxInFlow, iParIndx, fVal);

	return false;
}

bool FlowFunctions::SetFloatParameterValue(int iFunctIndxInFlow, int iParIndx, float  fVal)
{
	if(m_pSetFloatParamVal)	 
		return m_pSetFloatParamVal(iFunctIndxInFlow, iParIndx, fVal);

	return false;
}

bool FlowFunctions::GetDoubleParameterValue(int iFunctIndxInFlow, int iParIndx, double &dVal)
{
	if(m_pGetDoubleParamVal)	 
		return m_pGetDoubleParamVal(iFunctIndxInFlow, iParIndx, dVal);

	return false;
}

bool FlowFunctions::SetDoubleParameterValue(int iFunctIndxInFlow, int iParIndx, double  dVal)
{
	if(m_pSetDoubleParamVal)	 
		return m_pSetDoubleParamVal(iFunctIndxInFlow, iParIndx, dVal);

	return false;
}

//Subtests Managment
bool FlowFunctions::GetSubtestCount(int iFunctIndxInFlow, int &iCount)
{
	if(!m_pGetSubtestCount || ((iCount = m_pGetSubtestCount(iFunctIndxInFlow)) == -1))	
		return false;

	return true;
}

bool FlowFunctions::GetSubtestLimitsCount(int iFunctIndxInFlow, int iSubtestIndx, int &iCount)
{
	if(!m_pGetSubtestLimitsCount || ((iCount = m_pGetSubtestLimitsCount(iFunctIndxInFlow, iSubtestIndx)) == -1))	 
		return false;

	return true;
}

bool  FlowFunctions::GetSubtestLimitType(int iFunctIndxInFlow, int iSubtestIndx, t_LIMIT_TYPE &iType)
{
	if(m_pGetSubtestLimitType)	 
		return m_pGetSubtestLimitType(iFunctIndxInFlow, iSubtestIndx, (int&)iType);

	return false;
}

bool FlowFunctions::GetSubtestLimitUnit(int iFunctIndxInFlow, int iSubtestIndx, char* szUnit, int iStrLen)
{
	if(m_pGetSubtestLimitUnit)	 
		return m_pGetSubtestLimitUnit(iFunctIndxInFlow, iSubtestIndx, szUnit, iStrLen);

	return false;
}

bool FlowFunctions::GetSubtestLimitMinMaxDouble(int iFunctIndxInFlow, int iSubtestIndx, int iLimIndx, double &fMin, double &fMax)
{
	if(m_pGetFlowLimitMinMaxDbl)	 
		return m_pGetFlowLimitMinMaxDbl(iFunctIndxInFlow, iSubtestIndx,  iLimIndx, fMin, fMax);

	return false;
}

bool FlowFunctions::SetSubtestLimitMinMaxDouble(int iFunctIndxInFlow, int iSubtestIndx, int iLimIndx, double  fMin, double  fMax)
{
	if(m_pSetFlowLimitMinMaxDbl)	 
		return m_pSetFlowLimitMinMaxDbl(iFunctIndxInFlow, iSubtestIndx,  iLimIndx, fMin, fMax);

	return false;
}

bool FlowFunctions::GetSubtestLimitMinDouble(int iFunctIndxInFlow, int iSubtestIndx, int iLimIndx, double &fMin)
{
	double fMax;
	if(m_pGetFlowLimitMinMaxDbl)	 
		return m_pGetFlowLimitMinMaxDbl(iFunctIndxInFlow, iSubtestIndx,  iLimIndx, fMin, fMax);

	return false;
}

bool FlowFunctions::SetSubtestLimitMinDouble(int iFunctIndxInFlow, int iSubtestIndx, int iLimIndx, double  fMin)
{
	if(m_pSetFlowLimitMinMaxDbl)
	{
		double  fMinTmp, fMaxTmp;
		if(m_pGetFlowLimitMinMaxDbl(iFunctIndxInFlow, iSubtestIndx,  iLimIndx, fMinTmp, fMaxTmp))
			return m_pSetFlowLimitMinMaxDbl(iFunctIndxInFlow, iSubtestIndx,  iLimIndx, fMin, fMaxTmp);
	}

	return false;
}

bool FlowFunctions::GetSubtestLimitMaxDouble(int iFunctIndxInFlow, int iSubtestIndx, int iLimIndx, double &fMax)
{
	double fMin;
	if(m_pGetFlowLimitMinMaxDbl)	 
		return m_pGetFlowLimitMinMaxDbl(iFunctIndxInFlow, iSubtestIndx,  iLimIndx, fMin, fMax);

	return false;
}

bool FlowFunctions::SetSubtestLimitMaxDouble(int iFunctIndxInFlow, int iSubtestIndx, int iLimIndx, double  fMax)
{
	if(m_pSetFlowLimitMinMaxDbl)
	{
		double  fMinTmp, fMaxTmp;
		if(m_pGetFlowLimitMinMaxDbl(iFunctIndxInFlow, iSubtestIndx,  iLimIndx, fMinTmp, fMaxTmp))
			return m_pSetFlowLimitMinMaxDbl(iFunctIndxInFlow, iSubtestIndx,  iLimIndx, fMinTmp, fMax);
	}

	return false;
}

bool FlowFunctions::GetSubtestLimitMinMaxHex(int iFunctIndxInFlow, int iSubtestIndx, int iLimIndx, unsigned short &shMin, unsigned short &shMax)
{
	if(m_pGetFlowLimitMinMaxHex)	 
		return m_pGetFlowLimitMinMaxHex(iFunctIndxInFlow, iSubtestIndx,  iLimIndx, shMin, shMax);

	return false;
}

bool FlowFunctions::SetSubtestLimitMinMaxHex(int iFunctIndxInFlow, int iSubtestIndx, int iLimIndx, unsigned short  shMin, unsigned short  shMax)
{
	if(m_pSetFlowLimitMinMaxHex)	 
		return m_pSetFlowLimitMinMaxHex(iFunctIndxInFlow, iSubtestIndx,  iLimIndx, shMin, shMax);

	return false;
}

bool FlowFunctions::GetSubtestLimitMinHex(int iFunctIndxInFlow, int iSubtestIndx, int iLimIndx, unsigned short &shMin)
{
	unsigned short shMax;
	if(m_pGetFlowLimitMinMaxHex)	 
		return m_pGetFlowLimitMinMaxHex(iFunctIndxInFlow, iSubtestIndx,  iLimIndx, shMin, shMax);

	return false;
}

bool FlowFunctions::SetSubtestLimitMinHex(int iFunctIndxInFlow, int iSubtestIndx, int iLimIndx, unsigned short  shMin)
{
	if(m_pSetFlowLimitMinMaxHex)
	{
		unsigned short  shMinTmp, shMaxTmp;
		if(m_pGetFlowLimitMinMaxHex(iFunctIndxInFlow, iSubtestIndx,  iLimIndx, shMinTmp, shMaxTmp))
			return m_pSetFlowLimitMinMaxHex(iFunctIndxInFlow, iSubtestIndx,  iLimIndx, shMin, shMaxTmp);
	}

	return false;
}

bool FlowFunctions::GetSubtestLimitMaxHex(int iFunctIndxInFlow, int iSubtestIndx, int iLimIndx, unsigned short &shMax)
{
	unsigned short shMin;
	if(m_pGetFlowLimitMinMaxHex)	 
		return m_pGetFlowLimitMinMaxHex(iFunctIndxInFlow, iSubtestIndx,  iLimIndx, shMin, shMax);

	return false;
}

bool FlowFunctions::SetSubtestLimitMaxHex(int iFunctIndxInFlow, int iSubtestIndx, int iLimIndx, unsigned short  shMax)
{
	if(m_pSetFlowLimitMinMaxHex)
	{
		unsigned short  shMinTmp, shMaxTmp;
		if(m_pGetFlowLimitMinMaxHex(iFunctIndxInFlow, iSubtestIndx,  iLimIndx, shMinTmp, shMaxTmp))
			return m_pSetFlowLimitMinMaxHex(iFunctIndxInFlow, iSubtestIndx,  iLimIndx, shMinTmp, shMax);
	}

	return false;
}

bool FlowFunctions::IsSubtestLimitMinMaxActive(int iFunctIndxInFlow, int iSubtestIndx, bool &bMinActive, bool &bMaxActive)
{
	if(m_pGetFlowLimitMinMaxActive)	 
		return m_pGetFlowLimitMinMaxActive(iFunctIndxInFlow, iSubtestIndx, bMinActive, bMaxActive);

	return false;
}

bool FlowFunctions::SetSubtestLimitMinMaxActive(int iFunctIndxInFlow, int iSubtestIndx, bool  bMinActive, bool  bMaxActive)
{
	if(m_pSetFlowLimitMinMaxActive)	 
		return m_pSetFlowLimitMinMaxActive(iFunctIndxInFlow, iSubtestIndx,  bMinActive, bMaxActive);

	return false;
}

bool FlowFunctions::IsSubtestLimitMinActive(int iFunctIndxInFlow, int iSubtestIndx, bool &bMinActive)
{
	bool bMaxActive;
	if(m_pGetFlowLimitMinMaxActive)	 
		return m_pGetFlowLimitMinMaxActive(iFunctIndxInFlow, iSubtestIndx, bMinActive, bMaxActive);

	return false;
}

bool FlowFunctions::SetSubtestLimitMinActive(int iFunctIndxInFlow, int iSubtestIndx, bool  bMinActive)
{
	if(m_pSetFlowLimitMinMaxActive)	
	{
		bool  bMinActiveTmp, bMaxActiveTmp;
		if(m_pGetFlowLimitMinMaxActive(iFunctIndxInFlow, iSubtestIndx,  bMinActiveTmp, bMaxActiveTmp))
			return m_pSetFlowLimitMinMaxActive(iFunctIndxInFlow, iSubtestIndx,  bMinActive, bMaxActiveTmp);
	}

	return false;
}

bool FlowFunctions::IsSubtestLimitMaxActive(int iFunctIndxInFlow, int iSubtestIndx, bool &bMaxActive)
{
	bool bMinActive;
	if(m_pGetFlowLimitMinMaxActive)	 
		return m_pGetFlowLimitMinMaxActive(iFunctIndxInFlow, iSubtestIndx, bMinActive, bMaxActive);

	return false;
}

bool FlowFunctions::SetSubtestLimitMaxActive(int iFunctIndxInFlow, int iSubtestIndx, bool  bMaxActive)
{
	if(m_pSetFlowLimitMinMaxActive)	
	{
		bool  bMinActiveTmp, bMaxActiveTmp;
		if(m_pGetFlowLimitMinMaxActive(iFunctIndxInFlow, iSubtestIndx,  bMinActiveTmp, bMaxActiveTmp))
			return m_pSetFlowLimitMinMaxActive(iFunctIndxInFlow, iSubtestIndx,  bMinActiveTmp, bMaxActive);
	}

	return false;
}

bool FlowFunctions::GetSubtestName(int iFunctIndxInFlow, int iSubtestIndx, char *szName, int iStrLen)
{  
	if(m_pGetFlowSubtestName)	 
		return m_pGetFlowSubtestName(iFunctIndxInFlow, iSubtestIndx,  szName, iStrLen);

	return false;
}

bool FlowFunctions::SetSubtestName(int iFunctIndxInFlow, int iSubtestIndx, char *szName)
{
	if(m_pSetFlowSubtestName)	 
		return m_pSetFlowSubtestName(iFunctIndxInFlow, iSubtestIndx,  szName);

	return false;
}

bool FlowFunctions::GetSubtestNote(int iFunctIndxInFlow, int iSubtestIndx, char *szNote, int iStrLen)
{
	if(m_pGetFlowSubtestName)	 
		return m_pGetFlowSubtestNote(iFunctIndxInFlow, iSubtestIndx,  szNote, iStrLen);

	return false;
}

bool FlowFunctions::SetSubtestNote(int iFunctIndxInFlow, int iSubtestIndx, char *szNote)
{
	if(m_pSetFlowSubtestName)	 
		return m_pSetFlowSubtestNote(iFunctIndxInFlow, iSubtestIndx,  szNote);

	return false;
}

bool FlowFunctions::GetSubtestComment(int iFunctIndxInFlow, int iSubtestIndx, char *szComment, int iStrLen)
{
	if(m_pGetFlowSubtestComment)	 
		return m_pGetFlowSubtestComment(iFunctIndxInFlow, iSubtestIndx,  szComment, iStrLen);

	return false;
}

bool FlowFunctions::SetSubtestComment(int iFunctIndxInFlow, int iSubtestIndx, char *szComment)
{
	if(m_pSetFlowSubtestComment)	 
		return m_pSetFlowSubtestComment(iFunctIndxInFlow, iSubtestIndx,  szComment);

	return false;
}

bool FlowFunctions::GetSubtestLimitScale(int iFunctIndxInFlow, int iSubtestIndx, t_UNITS& chScale)
{
	if(!m_pGetFlowLimitScale)	 
		return false;

	chScale = (t_UNITS)0;
	chScale = (t_UNITS)m_pGetFlowLimitScale(iFunctIndxInFlow, iSubtestIndx);

	return true;
}

bool  FlowFunctions::SetSubtestLimitScale(int iFunctIndxInFlow, int iSubtestIndx, t_UNITS chScale)
{
	if(m_pSetFlowLimitScale)	 
		return m_pSetFlowLimitScale(iFunctIndxInFlow, iSubtestIndx,  (char)chScale);

	return false;
}

bool FlowFunctions::GetSubtestDeltaLimit(int iFunctIndxInFlow, int iSubtestIndx, double &dDelta)
{
	if(m_pGetSubtestDeltaLimit)	 
		return m_pGetSubtestDeltaLimit(iFunctIndxInFlow, iSubtestIndx,  dDelta);

	return false;
}

bool FlowFunctions::SetSubtestDeltaLimit(int iFunctIndxInFlow, int iSubtestIndx, double  dDelta)
{
	if(m_pSetSubtestDeltaLimit)	 
		return m_pSetSubtestDeltaLimit(iFunctIndxInFlow, iSubtestIndx,  dDelta);

	return false;
}

bool FlowFunctions::GetSubtestFalseBin(int iFunctIndxInFlow, int iSubtestIndx, short& shSWBin)
{
	if(m_pGetSubtestFalseBin)	 
		return m_pGetSubtestFalseBin(iFunctIndxInFlow, iSubtestIndx, shSWBin);

	return false;
}

bool  FlowFunctions::SetSubtestFalseBin(int iFunctIndxInFlow, int iSubtestIndx, short shSWBin)
{
	if(m_pSetSubtestFalseBin)	 
		return m_pSetSubtestFalseBin(iFunctIndxInFlow, iSubtestIndx,  shSWBin);

	return false;
}

bool FlowFunctions::GetSubtestLimitTrueBin(int iFunctIndxInFlow, int iSubtestIndx, int iLimIndx, short & iBin)
{
	if(m_pGetSubtestLimitTrueBin)	 
		return m_pGetSubtestLimitTrueBin(iFunctIndxInFlow, iSubtestIndx, iLimIndx,  iBin);

	return false;
}

bool FlowFunctions::SetSubtestLimitTrueBin(int iFunctIndxInFlow, int iSubtestIndx, int iLimIndx, short   iBin)
{
	if(m_pSetSubtestLimitTrueBin)	 
		return m_pSetSubtestLimitTrueBin(iFunctIndxInFlow, iSubtestIndx, iLimIndx,  iBin);

	return false;
}
//DataLog Functions
bool DataLogFunctions::SkipDatalog(bool bSkipDlog)
{
	if(m_pSkipDatalog)			   
		return m_pSkipDatalog(bSkipDlog);

	return false;
}

bool DataLogFunctions::GetSubtestLimitMinMaxDouble(int iFunctIndxInFlow, int iSubtestIndx, int iSite, int iLimIndx, double &fMin, double &fMax)
{
	if(m_pGetLimitMinMaxDbl)	 
		return m_pGetLimitMinMaxDbl(iFunctIndxInFlow, iSubtestIndx, iSite,  iLimIndx, fMin, fMax);

	return false;
}

bool DataLogFunctions::SetSubtestLimitMinMaxDouble(int iFunctIndxInFlow, int iSubtestIndx, int iSite, int iLimIndx, double fMin, double fMax)
{
	if(m_pSetLimitMinMaxDbl)	 
		return m_pSetLimitMinMaxDbl(iFunctIndxInFlow, iSubtestIndx, iSite,  iLimIndx, fMin, fMax);

	return false;
}

bool DataLogFunctions::GetSubtestLimitMinDouble(int iFunctIndxInFlow, int iSubtestIndx, int iSite, int iLimIndx, double &fMin)
{
	double fMax;
	if(m_pGetLimitMinMaxDbl)	 
		return m_pGetLimitMinMaxDbl(iFunctIndxInFlow, iSubtestIndx, iSite,  iLimIndx, fMin, fMax);

	return false;
}

bool DataLogFunctions::SetSubtestLimitMinDouble(int iFunctIndxInFlow, int iSubtestIndx, int iSite, int iLimIndx, double fMin)
{
	if(m_pSetLimitMinMaxDbl)
	{
		double fMinTmp, fMaxTmp;
		if(m_pGetLimitMinMaxDbl(iFunctIndxInFlow, iSubtestIndx, iSite,  iLimIndx, fMinTmp, fMaxTmp))
			return m_pSetLimitMinMaxDbl(iFunctIndxInFlow, iSubtestIndx, iSite,  iLimIndx, fMin, fMaxTmp);
	}

	return false;
}

bool DataLogFunctions::GetSubtestLimitMaxDouble(int iFunctIndxInFlow, int iSubtestIndx, int iSite, int iLimIndx, double &fMax)
{
	double fMin;
	if(m_pGetLimitMinMaxDbl)	 
		return m_pGetLimitMinMaxDbl(iFunctIndxInFlow, iSubtestIndx, iSite,  iLimIndx, fMin, fMax);

	return false;
}

bool DataLogFunctions::SetSubtestLimitMaxDouble(int iFunctIndxInFlow, int iSubtestIndx, int iSite, int iLimIndx, double fMax)
{
	if(m_pSetLimitMinMaxDbl)
	{
		double fMinTmp, fMaxTmp;
		if(m_pGetLimitMinMaxDbl(iFunctIndxInFlow, iSubtestIndx, iSite,  iLimIndx, fMinTmp, fMaxTmp))
			return m_pSetLimitMinMaxDbl(iFunctIndxInFlow, iSubtestIndx, iSite,  iLimIndx, fMinTmp, fMax);
	}

	return false;
}

bool DataLogFunctions::GetSubtestLimitMinMaxHex(int iFunctIndxInFlow, int iSubtestIndx, int iSite, int iLimIndx, unsigned short &shMin, unsigned short &shMax)
{
	if(m_pGetLimitMinMaxHex)	 
		return m_pGetLimitMinMaxHex(iFunctIndxInFlow, iSubtestIndx, iSite,  iLimIndx, shMin, shMax);

	return false;
}

bool DataLogFunctions::SetSubtestLimitMinMaxHex(int iFunctIndxInFlow, int iSubtestIndx, int iSite, int iLimIndx, unsigned short  shMin, unsigned short  shMax)
{
	if(m_pSetLimitMinMaxHex)	 
		return m_pSetLimitMinMaxHex(iFunctIndxInFlow, iSubtestIndx, iSite,  iLimIndx, shMin, shMax);

	return false;
}

bool DataLogFunctions::GetSubtestLimitMinHex(int iFunctIndxInFlow, int iSubtestIndx, int iSite, int iLimIndx, unsigned short &shMin)
{
	unsigned short shMax;
	if(m_pGetLimitMinMaxHex)	 
		return m_pGetLimitMinMaxHex(iFunctIndxInFlow, iSubtestIndx, iSite,  iLimIndx, shMin, shMax);

	return false;
}

bool DataLogFunctions::SetSubtestLimitMinHex(int iFunctIndxInFlow, int iSubtestIndx, int iSite, int iLimIndx, unsigned short  shMin)
{
	if(m_pSetLimitMinMaxHex)
	{
		unsigned short  shMinTmp, shMaxTmp;
		if(m_pGetLimitMinMaxHex(iFunctIndxInFlow, iSubtestIndx, iSite,  iLimIndx, shMinTmp, shMaxTmp))
			return m_pSetLimitMinMaxHex(iFunctIndxInFlow, iSubtestIndx, iSite,  iLimIndx, shMin, shMaxTmp);
	}

	return false;
}

bool DataLogFunctions::GetSubtestLimitMaxHex(int iFunctIndxInFlow, int iSubtestIndx, int iSite, int iLimIndx, unsigned short &shMax)
{
	unsigned short shMin;
	if(m_pGetLimitMinMaxHex)	 
		return m_pGetLimitMinMaxHex(iFunctIndxInFlow, iSubtestIndx, iSite,  iLimIndx, shMin, shMax);

	return false;
}

bool DataLogFunctions::SetSubtestLimitMaxHex(int iFunctIndxInFlow, int iSubtestIndx, int iSite, int iLimIndx, unsigned short  shMax)
{
	if(m_pSetLimitMinMaxHex)
	{
		unsigned short  shMinTmp, shMaxTmp;
		if(m_pGetLimitMinMaxHex(iFunctIndxInFlow, iSubtestIndx, iSite,  iLimIndx, shMinTmp, shMaxTmp))
			return m_pSetLimitMinMaxHex(iFunctIndxInFlow, iSubtestIndx, iSite,  iLimIndx, shMinTmp, shMax);
	}

	return false;
}

bool DataLogFunctions::IsSubtestLimitMinMaxActive(int iFunctIndxInFlow, int iSubtestIndx, int iSite, bool &bMinActive, bool &bMaxActive)
{
	if(m_pGetLimitMinMaxActive)	 
		return m_pGetLimitMinMaxActive(iFunctIndxInFlow, iSubtestIndx, iSite,  bMinActive, bMaxActive);

	return false;
}

bool DataLogFunctions::SetSubtestLimitMinMaxActive(int iFunctIndxInFlow, int iSubtestIndx, int iSite, bool  bMinActive, bool  bMaxActive)
{
	if(m_pSetLimitMinMaxActive)	 
		return m_pSetLimitMinMaxActive(iFunctIndxInFlow, iSubtestIndx, iSite,  bMinActive, bMaxActive);

	return false;
}

bool DataLogFunctions::IsSubtestLimitMinActive(int iFunctIndxInFlow, int iSubtestIndx, int iSite, bool &bMinActive)
{
	bool bMaxActive;
	if(m_pGetLimitMinMaxActive)	 
		return m_pGetLimitMinMaxActive(iFunctIndxInFlow, iSubtestIndx, iSite,  bMinActive, bMaxActive);

	return false;
}

bool DataLogFunctions::SetSubtestLimitMinActive(int iFunctIndxInFlow, int iSubtestIndx, int iSite, bool  bMinActive)
{
	if(m_pSetLimitMinMaxActive)	
	{
		bool  bMinActiveTmp, bMaxActiveTmp;
		if(m_pGetLimitMinMaxActive(iFunctIndxInFlow, iSubtestIndx, iSite,  bMinActiveTmp, bMaxActiveTmp))
			return m_pSetLimitMinMaxActive(iFunctIndxInFlow, iSubtestIndx, iSite,  bMinActive, bMaxActiveTmp);
	}

	return false;
}

bool DataLogFunctions::IsSubtestLimitMaxActive(int iFunctIndxInFlow, int iSubtestIndx, int iSite, bool &bMaxActive)
{
	bool bMinActive;
	if(m_pGetLimitMinMaxActive)	 
		return m_pGetLimitMinMaxActive(iFunctIndxInFlow, iSubtestIndx, iSite,  bMinActive, bMaxActive);

	return false;
}

bool DataLogFunctions::SetSubtestLimitMaxActive(int iFunctIndxInFlow, int iSubtestIndx, int iSite, bool  bMaxActive)
{
	if(m_pSetLimitMinMaxActive)	
	{
		bool  bMinActiveTmp, bMaxActiveTmp;
		if(m_pGetLimitMinMaxActive(iFunctIndxInFlow, iSubtestIndx, iSite,  bMinActiveTmp, bMaxActiveTmp))
			return m_pSetLimitMinMaxActive(iFunctIndxInFlow, iSubtestIndx, iSite,  bMinActiveTmp, bMaxActive);
	}

	return false;
}

bool DataLogFunctions::GetSubtestName(int iFunctIndxInFlow, int iSubtestIndx, int  iSite, char *szName, int iStrLen)
{ 
	if(m_pGetSubtestName)
		return m_pGetSubtestName(iFunctIndxInFlow, iSubtestIndx, iSite,  szName, iStrLen);

	return false;
}

bool DataLogFunctions::SetSubtestName (int iFunctIndxInFlow, int iSubtestIndx, int  iSite, char *szName)
{
	if(m_pSetSubtestName)
		return m_pSetSubtestName(iFunctIndxInFlow, iSubtestIndx, iSite,  szName);

	return false;
}

bool DataLogFunctions::GetSubtestNote(int iFunctIndxInFlow, int iSubtestIndx, int  iSite, char *szNote, int iStrLen)
{
	if(m_pGetSubtestNote)
		return m_pGetSubtestNote(iFunctIndxInFlow, iSubtestIndx, iSite,  szNote, iStrLen);

	return false;
}

bool DataLogFunctions::SetSubtestNote(int iFunctIndxInFlow, int iSubtestIndx, int  iSite, char *szNote)
{
	if(m_pSetSubtestNote)
		return m_pSetSubtestNote(iFunctIndxInFlow, iSubtestIndx, iSite,  szNote);

	return false;
}

bool DataLogFunctions::GetSubtestComment(int iFunctIndxInFlow, int iSubtestIndx, int  iSite, char *szComment, int iStrLen)
{
	if(m_pGetSubtestComment)
		return m_pGetSubtestComment(iFunctIndxInFlow, iSubtestIndx, iSite,  szComment, iStrLen);

	return false;
}

bool DataLogFunctions::SetSubtestComment(int iFunctIndxInFlow, int iSubtestIndx, int  iSite, char *szComment)
{
	if(m_pSetSubtestComment)
		return m_pSetSubtestComment(iFunctIndxInFlow, iSubtestIndx, iSite,  szComment);

	return false;
}

bool DataLogFunctions::GetSubtestLimitScale(int iFunctIndxInFlow, int iSubtestIndx, int iSite, t_UNITS& chScale)
{
	if(!m_pGetSubtestLimitScale)
		return false;

	chScale = (t_UNITS)0;
	
	if((chScale = (t_UNITS)m_pGetSubtestLimitScale(iFunctIndxInFlow, iSubtestIndx, iSite)) == -1)
		return false;

	return true;
}

bool DataLogFunctions::SetSubtestLimitScale(int iFunctIndxInFlow, int iSubtestIndx, int iSite, t_UNITS chScale)
{
	if(m_pSetSubtestLimitScale)
		return m_pSetSubtestLimitScale(iFunctIndxInFlow, iSubtestIndx, iSite, (char)chScale);

	return false;
}

bool DataLogFunctions::GetSerialNumber(int iSite, long& lSerial_num)
{
	if(m_pGetSerialNumber)
		return m_pGetSerialNumber(iSite, lSerial_num);

	return false;
}

bool DataLogFunctions::SetSerialNumber(int iSite, long lSerial_num)
{
	if(m_pSetSerialNumber)
		return m_pSetSerialNumber(iSite, lSerial_num);

	return false;
}

bool DataLogFunctions::GetPostTestComment(int iFunctIndxInFlow, int iSubtestIndx, int iSite, char *szComment, int iStrLen)
{
	if(m_pGetPostTestComment)
		return m_pGetPostTestComment(iFunctIndxInFlow, iSubtestIndx, iSite, szComment, iStrLen);

	return false;
}

bool DataLogFunctions::SetPostTestComment(int iFunctIndxInFlow, int iSubtestIndx, int iSite, char *szComment)
{
	if(m_pSetPostTestComment)
		return m_pSetPostTestComment(iFunctIndxInFlow, iSubtestIndx, iSite, szComment);

	return false;
}

bool DataLogFunctions::GetTestExecutionTime (float& fTime)
{
	if(m_pGetTestExecutionTime)
		return m_pGetTestExecutionTime(fTime);

	return false;
}

bool DataLogFunctions::GetFunctionExecutionTime(int iFunctIndxInFlow, float& fTime)
{
	if(m_pGetFunctionExecutionTime)
		return m_pGetFunctionExecutionTime(iFunctIndxInFlow, fTime);

	return false;
}

bool DataLogFunctions::GetResultDouble(int iFunctIndxInFlow, int iSubtestIndx, int iSite, double& fValue)
{
	if(m_pGetResultDouble)
		return m_pGetResultDouble(iFunctIndxInFlow, iSubtestIndx, iSite, fValue);

	return false;
}

bool DataLogFunctions::SetResultDouble(int iFunctIndxInFlow, int iSubtestIndx, int iSite, double fVal)
{
	if(m_pSetResultDouble)
		return m_pSetResultDouble(iFunctIndxInFlow, iSubtestIndx, iSite, fVal);

	return false;
}

bool DataLogFunctions::GetResultHex(int iFunctIndxInFlow, int iSubtestIndx, int iSite, unsigned short& ushVal)
{
	if(m_pGetResultHex)
		return m_pGetResultHex(iFunctIndxInFlow, iSubtestIndx, iSite, ushVal);

	return false;
}

bool DataLogFunctions::SetResultHex(int iFunctIndxInFlow, int iSubtestIndx, int iSite, unsigned short ushVal)
{
	if(m_pSetResultHex)
		return m_pSetResultHex(iFunctIndxInFlow, iSubtestIndx, iSite, ushVal);

	return false;
}

bool DataLogFunctions::GetDeviceStartTestTime(int iSite, char * szStartTime, int iStrLen)
{
	if(m_pGetDeviceStartTestTime)
		return m_pGetDeviceStartTestTime(iSite, szStartTime, iStrLen);

	return false;
}

bool DataLogFunctions::GetTotalTested(int& iTotalTested)
{
	if(m_pGetTotalTested)
		return m_pGetTotalTested(iTotalTested);

	return false;
}

bool DataLogFunctions::GetSiteTotalTested(int iSite, int& iTotalTested)
{
	if(m_pGetSiteTotalTested)
		return m_pGetSiteTotalTested(iSite, iTotalTested);

	return false;
}

bool DataLogFunctions::GetTotalPass(int& iTotalPass)
{
	if(m_pGetTotalPass)
		return m_pGetTotalPass(iTotalPass);

	return false;
}

bool DataLogFunctions::GetSiteTotalPass(int iSite, int& iTotalPass)
{
	if(m_pGetSiteTotalPass)
		return m_pGetSiteTotalPass(iSite, iTotalPass);

	return false;
}

bool DataLogFunctions::GetTotalFail(int& iTotalFail)
{
	if(m_pGetTotalFail)
		return m_pGetTotalFail(iTotalFail);

	return false;
}

bool DataLogFunctions::GetSiteTotalFail(int iSite, int& iTotalFail)
{
	if(m_pGetSiteTotalFail)
		return m_pGetSiteTotalFail(iSite, iTotalFail);

	return false;
}

bool DataLogFunctions::GetMostFailBin(int &iCount, int& iMostFailBin)
{
	if(m_pGetMostFailBin)
		return m_pGetMostFailBin(iCount, iMostFailBin);

	return false;
}

bool DataLogFunctions::GetSiteMostFailBin(int iSite, int &iCount, int& iMostFailBin)
{
	if(m_pGetSiteMostFailBin)
		return m_pGetSiteMostFailBin(iSite, iCount, iMostFailBin);

	return false;
}

bool DataLogFunctions::GetDUTCountInBin(int iSWBin, int& iCount)
{
	if(m_pGetDUTCountInBin)
		return m_pGetDUTCountInBin(iSWBin, iCount);

	return false;
}

bool DataLogFunctions::GetSiteDUTCountInBin(int iSWBin, int iSite, int& iCount)
{
	if(m_pGetSiteDUTCountInBin)
		return m_pGetSiteDUTCountInBin(iSWBin, iSite, iCount);

	return false;
}

bool DataLogFunctions::GetDUTCountInHWBin(int iHWBin, int& iCount)
{
	if(m_pGetDUTCountInHWBin)
		return m_pGetDUTCountInHWBin(iHWBin, iCount);

	return false;
}

bool DataLogFunctions::GetSiteDUTCountInHWBin(int iHWBin, int iSite, int& iCount)
{
	if(m_pGetSiteDUTCountInHWBin)
		return m_pGetSiteDUTCountInHWBin(iHWBin, iSite, iCount);

	return false;
}

bool DataLogFunctions::GetPassedLimitInfoDouble(int iFunctIndxInFlow, int iSubtestIndx, int iSite, int &iLimIndx, double &dMin, double &dMax, t_TEST_RESULT_STATUS& uchBinStatus)
{
	uchBinStatus = (t_TEST_RESULT_STATUS)0;
	if(m_pGetPassedLimitInfoDouble)
		return m_pGetPassedLimitInfoDouble(iFunctIndxInFlow, iSubtestIndx, iSite, iLimIndx, dMin, dMax, (unsigned char &)uchBinStatus);

	return false;
}

bool DataLogFunctions::GetPassedLimitInfoHex(int iFunctIndxInFlow, int iSubtestIndx, int iSite, int &iLimIndx, unsigned short &ushMin, unsigned short &ushMax, t_TEST_RESULT_STATUS& uchBinStatus)
{
	uchBinStatus = (t_TEST_RESULT_STATUS)0;
	if(m_pGetPassedLimitInfoHex)
		return m_pGetPassedLimitInfoHex(iFunctIndxInFlow, iSubtestIndx, iSite, iLimIndx, ushMin, ushMax, (unsigned char &)uchBinStatus);

	return false;
}

bool DataLogFunctions::GetBin(int iFunctIndxInFlow, int iSubtestIndx, int iSite, int& iBin, t_BIN_STATUS &uchBinStatus)
{
	uchBinStatus = (t_BIN_STATUS)0;
	if(m_pGetBin)
		return m_pGetBin(iFunctIndxInFlow, iSubtestIndx, iSite, iBin, (unsigned char&)uchBinStatus);

	return false;
}

bool DataLogFunctions::SetBin(int iFunctIndxInFlow, int iSubtestIndx, int iSite, int iBin, t_BIN_STATUS &uchBinStatus)
{
	uchBinStatus = (t_BIN_STATUS)0;
	if(m_pSetBin)
		return m_pSetBin(iFunctIndxInFlow, iSubtestIndx, iSite, iBin, (unsigned char&)uchBinStatus);

	return false;
}

bool DataLogFunctions::GetDUT_XY(int iSite, short &shX, short &shY)
{
	if(m_pGetDUT_XY)
		return m_pGetDUT_XY(iSite, shX, shY);

	return false;
}

bool DataLogFunctions::SetDUT_XY(int iSite, short  shX, short  shY)
{
	if(m_pSetDUT_XY)
		return m_pSetDUT_XY(iSite, shX, shY);

	return false;
}

bool DataLogFunctions::GetSubtestType(int iFunctIndxInFlow, int iSubtestIndx, char &chType)
{
	if(m_pGetTestType)
		return m_pGetTestType(iFunctIndxInFlow, iSubtestIndx, chType);

	return false;
}

bool DataLogFunctions::SetSubtestType(int iFunctIndxInFlow, int iSubtestIndx, char chType)
{
	if(m_pSetTestType)
		return m_pSetTestType(iFunctIndxInFlow, iSubtestIndx, chType);

	return false;
}

bool DataLogFunctions::GetSiteBin(int iSite, int& iBin, t_BIN_STATUS &uchBinStatus)
{
	uchBinStatus = (t_BIN_STATUS)0;
	if(m_pGetSiteBin)
		return m_pGetSiteBin(iSite, iBin, (unsigned char&)uchBinStatus);

	return false;
}

bool DataLogFunctions::ForceSiteBin(int iSite, int iBin, t_BIN_STATUS &uchBinStatus)
{
	uchBinStatus = (t_BIN_STATUS)0;
	if(m_pForceSiteBin)
		return m_pForceSiteBin(iSite, iBin, (unsigned char&)uchBinStatus);

	return false;
}

bool DataLogFunctions::AppendLotSummaryComment(const char* szComment)
{
	if(m_pAppendLotSummaryComment)
		return m_pAppendLotSummaryComment(szComment);

	return false;
}

bool DataLogFunctions::ClearLotSummaryComments()
{
	if(m_pClearLotSummaryComments)
		return m_pClearLotSummaryComments();

	return false;
}

bool DataLogFunctions::GetDeviceName(char* szName, int iStrLen)
{
	if(m_pGetDeviceName)
		return m_pGetDeviceName(szName, iStrLen);

	return false;
}

bool DataLogFunctions::SetDeviceName(const char* szName)
{
	if(m_pSetDeviceName)
		return m_pSetDeviceName(szName);

	return false;
}
//Additional information
bool DataLogFunctions::GetUserData(int iSite, char* szName, char* szValue, int iStrLen)
{
	if(m_pGetUserData)
		return m_pGetUserData(iSite, szName, szValue, iStrLen);

	return false;
}

bool DataLogFunctions::SetUserData(int iSite, const char* szName, const char* szValue)
{
	if(m_pSetUserData)
		return m_pSetUserData(iSite, szName, szValue);

	return false;
}

//Robot management
bool RobotFunctions::Invoke(const char * szString)
{
	if(m_pInvoke)
		return m_pInvoke(szString);

	return false;
}

bool RobotFunctions::Invoke(const char *szString, const char *szParam)
{
	if(m_pInvokeParam)
		return m_pInvokeParam(szString, szParam);

	return false;
}

bool RobotFunctions::Invoke(const char * szString, unsigned long iSite)
{
	if(m_pInvokeSite)
		return m_pInvokeSite(szString, iSite);

	return false;
}

bool RobotFunctions::Invoke(const char *szString, const char *szParam, unsigned long iSite)
{
	if(m_pInvokeParamSite)
		return m_pInvokeParamSite(szString, szParam, iSite);

	return false;
}

bool RobotFunctions::Get(const char *szString, char * szVal, int iStrLen)
{
	const char* szTmp;

	if(m_pGet || !(szTmp = m_pGet(szString)))
		return false;

	int nLen = strlen(szTmp);
	if(iStrLen > nLen)
		iStrLen = nLen;

	strncpy(szVal, (char *)szTmp, iStrLen);
	szVal[iStrLen] = '\0';

	return true;
}

bool RobotFunctions::Get(const char *szString, unsigned long iSite, char * szVal, int iStrLen)
{
	const char* szTmp;

	if(m_pGetSite || !(szTmp = m_pGetSite(szString, iSite)))
		return false;

	int nLen = strlen(szTmp);
	if(iStrLen > nLen)
		iStrLen = nLen;

	strncpy(szVal, (char *)szTmp, iStrLen);
	szVal[iStrLen] = '\0';

	return true;
}

bool RobotFunctions::Get(const char *szString, long &val)
{
	if(m_pGetVal)
		return m_pGetVal(szString, val);

	return false;
}

bool RobotFunctions::Get(const char *szString, unsigned long iSite, long &val)
{
	if(m_pGetValSite)
		return m_pGetValSite(szString, iSite, val);

	return false;
}

bool RobotFunctions::IndexTo(long X, long Y, long iSite)
{
	if(m_pIndexTo)
		return m_pIndexTo(X, Y, iSite);

	return false;
}

bool RobotFunctions::IndexToZ(long X, long Y, long Z, long iSite)
{
	if(m_pIndexToZ)
		return m_pIndexToZ(X, Y, Z, iSite);

	return false;
}

bool RobotFunctions::GetRobotName (char * szVal, int iStrLen)
{
	const char* szTmp;

	if(!m_pGetRobotName || !(szTmp = m_pGetRobotName()))
		return false;

	int nLen = strlen(szTmp);
	if(iStrLen > nLen)
		iStrLen = nLen;

	strncpy(szVal, (char *)szTmp, iStrLen);
	szVal[iStrLen] = '\0';

	return true;
}

bool RobotFunctions::Set (const char *szString, const char *szParam)
{
	if(m_pSetParam)
		return m_pSetParam(szString, szParam);

	return false;
}

bool RobotFunctions::Set (const char *szString, long lVal)
{
	if(m_pSetVal)
		return m_pSetVal(szString, lVal);

	return false;
}

bool RobotFunctions::Set (const char *szString, const char *szParam, unsigned long iSite)
{
	if(m_pSetParamSite)
		return m_pSetParamSite(szString, szParam, iSite);

	return false;
}

bool RobotFunctions::Set (const char *szString, long lVal, unsigned long iSite)
{
	if(m_pSetValSite)
		return m_pSetValSite(szString, lVal, iSite);

	return false;
}

bool RobotFunctions::GetMissingWafer(char* szMissing_Wafer, int iStrLen)
{
	if(m_pGetMissingWafer)
		return m_pGetMissingWafer(szMissing_Wafer, iStrLen);

	return false;
}

bool RobotFunctions::GetCompletedWafer(char* szCompleted_Wafer, int iStrLen)
{
	if(m_pGetCompletedWafer)
		return m_pGetCompletedWafer(szCompleted_Wafer, iStrLen);

	return false;
}

bool RobotFunctions::GetWaferInProgress(char* szWafer_In_Progress, int iStrLen)
{
	if(m_pGetWaferInProgress)
		return m_pGetWaferInProgress(szWafer_In_Progress, iStrLen);

	return false;
}

bool RobotFunctions::GetSublotName(char* szSublot_Name, int iStrLen)
{
	if(m_pGetSublotName)
		return m_pGetSublotName(szSublot_Name, iStrLen);

	return false;
}

bool RobotFunctions::GetTotalWafer(char* szTotal_Wafer, int iStrLen)
{
	if(m_pGetTotalWafer)
		return m_pGetTotalWafer(szTotal_Wafer, iStrLen);

	return false;
}

bool RobotFunctions::GetWaferList(char* szWafer_List, int iStrLen)
{
	if(m_pGetWaferList)
		return m_pGetWaferList(szWafer_List, iStrLen);

	return false;
}

bool RobotFunctions::SetMissingWafer(char* szMissing_Wafer)
{
	if(m_pSetMissingWafer)
		return m_pSetMissingWafer(szMissing_Wafer);

	return false;
}

bool RobotFunctions::SetCompletedWafer(char* szCompleted_Wafer)
{
	if(m_pSetCompletedWafer)
		return m_pSetCompletedWafer(szCompleted_Wafer);

	return false;
}

bool RobotFunctions::SetWaferInProgress(char* szWafer_In_Progress)
{
	if(m_pSetWaferInProgress)
		return m_pSetWaferInProgress(szWafer_In_Progress);

	return false;
}

bool RobotFunctions::SetSublotName(char* szSublot_Name)
{
	if(m_pSetSublotName)
		return m_pSetSublotName(szSublot_Name);

	return false;
}

bool RobotFunctions::SetTotalWafer(char* szTotal_Wafer)
{
	if(m_pSetTotalWafer)
		return m_pSetTotalWafer(szTotal_Wafer);

	return false;
}

bool RobotFunctions::SetWaferList(char* szWafer_List)
{
	if(m_pSetWaferList)
		return m_pSetWaferList(szWafer_List);

	return false;
}

bool RobotFunctions::GetLotID(char *szLotID, int iStrLen)
{
	if(m_pGetLotID)
		return m_pGetLotID(szLotID, iStrLen);

	return false;
}

bool RobotFunctions::SetLotID(char *szLotID)
{
	if(m_pSetLotID)
		return m_pSetLotID(szLotID);

	return false;
}

bool RobotFunctions::GetModuleID(char *szModuleID, int iStrLen)
{
	if(m_pGetModuleID)
		return m_pGetModuleID(szModuleID, iStrLen);

	return false;
}

bool RobotFunctions::SetRobotAlarm(const char* szAlarm)
{
	if(m_pSetRobotAlarm)
		return m_pSetRobotAlarm(szAlarm);

	return false;
}

bool RobotFunctions::ClearRobotAlarm(const char* szAlarm)
{
	if(m_pClearRobotAlarm)
		return m_pClearRobotAlarm(szAlarm);

	return false;
}

bool RobotFunctions::SetRobotWarning(const char* szWarning)
{
	if(m_pSetRobotWarning)
		return m_pSetRobotWarning(szWarning);

	return false;
}

bool RobotFunctions::ClearRobotWarning(const char* szWarning)
{
	if(m_pClearRobotWarning)
		return m_pClearRobotWarning(szWarning);

	return false;
}

bool RobotFunctions::NewLot(const char* szName)
{
	if(m_pOnNewLot)
		return m_pOnNewLot(szName);

	return false;
}

bool RobotFunctions::GetRobotInfo(bool &bIsManualRobot, bool &bIsWafer, bool &bRobotSetLotID)
{
	if(m_pGetRobotInfo)
		return m_pGetRobotInfo(bIsManualRobot, bIsWafer, bRobotSetLotID);

	return false;
}

bool RobotFunctions::GetMapCoordinates(long &lX, long &lY, long&lZ, long iSite)
{
	if(m_pGetMapCoordinates)
		return m_pGetMapCoordinates(lX, lY, lZ, iSite);

	return false;
}

//User string management
bool UserFunctions::UserAtr::Get_ATR_CMD_LINE(char *val, int iStrLen)
{
	if(m_pGetSTDFData_String)
		return m_pGetSTDFData_String(ATR_CMD_LINE, val, iStrLen);

	return false;
}

bool UserFunctions::UserAtr::Set_ATR_CMD_LINE(char *val)
{
	if(!m_pSetSTDFData_String)
		return false;

	m_pSetSTDFData_String(ATR_CMD_LINE, val);

	return true;
}

bool UserFunctions::UserPrr::Get_PRR_PART_ID_OPTIONS(int& Val)
{
	if(!m_pGetSTDFData_Int)
		return false;

	Val = m_pGetSTDFData_Int(PRR_PART_ID_OPTIONS);

	return true;
}

bool UserFunctions::UserPrr::Set_PRR_PART_ID_OPTIONS(int Val)
{
	if(!m_pSetSTDFData_Int)
		return false;

	m_pSetSTDFData_Int(PRR_PART_ID_OPTIONS, Val);

	return true;
}

bool UserFunctions::UserMir::Get_MIR_STAT_NUM(unsigned char& Val)
{
	if(!m_pGetSTDFData_UChar)
		return false;

	Val = m_pGetSTDFData_UChar(MIR_STAT_NUM);

	return true;
}

bool UserFunctions::UserMir::Get_MIR_MODE_COD(char& Val)
{
	if(!m_pGetSTDFData_Char)
		return false;

	Val = m_pGetSTDFData_Char(MIR_MODE_COD);

	return true;
}

bool UserFunctions::UserMir::Get_MIR_RTST_COD(char& Val)
{
	if(!m_pGetSTDFData_Char)
		return false;

	Val = m_pGetSTDFData_Char(MIR_RTST_COD);

	return true;
}

bool UserFunctions::UserMir::Get_MIR_PROT_COD(char& Val)
{
	if(!m_pGetSTDFData_Char)
		return false;

	Val = m_pGetSTDFData_Char(MIR_PROT_COD);

	return true;
}

bool UserFunctions::UserMir::Get_MIR_BURN_TIM(unsigned short& Val)
{
	if(!m_pGetSTDFData_UShort)
		return false;

	Val = m_pGetSTDFData_UShort(MIR_BURN_TIM);

	return true;
}

bool UserFunctions::UserMir::Get_MIR_CMOD_COD(char& Val)
{
	if(!m_pGetSTDFData_Char)
		return false;

	Val = m_pGetSTDFData_Char(MIR_CMOD_COD);

	return true;
}

bool UserFunctions::UserMir::Get_MIR_LOT_ID(char *Val, int iStrLen)
{
	if(m_pGetSTDFData_String)
		return m_pGetSTDFData_String(MIR_LOT_ID, Val, iStrLen);

	return false;
}
bool UserFunctions::UserMir::Get_MIR_PART_TYP(char *Val, int iStrLen)
{
	if(m_pGetSTDFData_String)
		return m_pGetSTDFData_String(MIR_PART_TYP, Val, iStrLen);

	return false;
}

bool UserFunctions::UserMir::Get_MIR_NODE_NAM(char *Val, int iStrLen)
{
	if(m_pGetSTDFData_String)
		return m_pGetSTDFData_String(MIR_NODE_NAM, Val, iStrLen);

	return false;
}

bool UserFunctions::UserMir::Get_MIR_TSTR_TYP(char *Val, int iStrLen)
{
	if(m_pGetSTDFData_String)
		return m_pGetSTDFData_String(MIR_TSTR_TYP, Val, iStrLen);

	return false;
}

bool UserFunctions::UserMir::Get_MIR_JOB_NAM(char *Val, int iStrLen)
{
	if(m_pGetSTDFData_String)
		return m_pGetSTDFData_String(MIR_JOB_NAM, Val, iStrLen);

	return false;
}

bool UserFunctions::UserMir::Get_MIR_JOB_REV(char *Val, int iStrLen)
{
	if(m_pGetSTDFData_String)
		return m_pGetSTDFData_String(MIR_JOB_REV, Val, iStrLen);

	return false;
}

bool UserFunctions::UserMir::Get_MIR_SBLOT_ID(char *Val, int iStrLen)
{
	if(m_pGetSTDFData_String)
		return m_pGetSTDFData_String(MIR_SBLOT_ID, Val, iStrLen);

	return false;
}

bool UserFunctions::UserMir::Get_MIR_OPER_NAM(char *Val, int iStrLen)
{
	if(m_pGetSTDFData_String)
		return m_pGetSTDFData_String(MIR_OPER_NAM, Val, iStrLen);

	return false;
}

bool UserFunctions::UserMir::Get_MIR_EXEC_TYP(char *Val, int iStrLen)
{
	if(m_pGetSTDFData_String)
		return m_pGetSTDFData_String(MIR_EXEC_TYP, Val, iStrLen);

	return false;
}

bool UserFunctions::UserMir::Get_MIR_EXEC_VER(char *Val, int iStrLen)
{
	if(m_pGetSTDFData_String)
		return m_pGetSTDFData_String(MIR_EXEC_VER, Val, iStrLen);

	return false;
}

bool UserFunctions::UserMir::Get_MIR_TEST_COD(char *Val, int iStrLen)
{
	if(m_pGetSTDFData_String)
		return m_pGetSTDFData_String(MIR_TEST_COD, Val, iStrLen);

	return false;
}

bool UserFunctions::UserMir::Get_MIR_TST_TEMP(char *Val, int iStrLen)
{
	if(m_pGetSTDFData_String)
		return m_pGetSTDFData_String(MIR_TST_TEMP, Val, iStrLen);

	return false;
}

bool UserFunctions::UserMir::Get_MIR_USER_TXT(char *Val, int iStrLen)
{
	if(m_pGetSTDFData_String)
		return m_pGetSTDFData_String(MIR_USER_TXT, Val, iStrLen);

	return false;
}

bool UserFunctions::UserMir::Get_MIR_AUX_FILE(char *Val, int iStrLen)
{
	if(m_pGetSTDFData_String)
		return m_pGetSTDFData_String(MIR_AUX_FILE, Val, iStrLen);

	return false;
}

bool UserFunctions::UserMir::Get_MIR_PKG_TYP(char *Val, int iStrLen)
{
	if(m_pGetSTDFData_String)
		return m_pGetSTDFData_String(MIR_PKG_TYP, Val, iStrLen);

	return false;
}

bool UserFunctions::UserMir::Get_MIR_FAMLY_ID(char *Val, int iStrLen)
{
	if(m_pGetSTDFData_String)
		return m_pGetSTDFData_String(MIR_FAMLY_ID, Val, iStrLen);

	return false;
}

bool UserFunctions::UserMir::Get_MIR_DATE_COD(char *Val, int iStrLen)
{
	if(m_pGetSTDFData_String)
		return m_pGetSTDFData_String(MIR_DATE_COD, Val, iStrLen);

	return false;
}

bool UserFunctions::UserMir::Get_MIR_FACIL_ID(char *Val, int iStrLen)
{
	if(m_pGetSTDFData_String)
		return m_pGetSTDFData_String(MIR_FACIL_ID, Val, iStrLen);

	return false;
}

bool UserFunctions::UserMir::Get_MIR_FLOOR_ID(char *Val, int iStrLen)
{
	if(m_pGetSTDFData_String)
		return m_pGetSTDFData_String(MIR_FLOOR_ID, Val, iStrLen);

	return false;
}

bool UserFunctions::UserMir::Get_MIR_PROC_ID(char *Val, int iStrLen)
{
	if(m_pGetSTDFData_String)
		return m_pGetSTDFData_String(MIR_PROC_ID, Val, iStrLen);

	return false;
}

bool UserFunctions::UserMir::Get_MIR_OPER_FRQ(char *Val, int iStrLen)
{
	if(m_pGetSTDFData_String)
		return m_pGetSTDFData_String(MIR_OPER_FRQ, Val, iStrLen);

	return false;
}

bool UserFunctions::UserMir::Get_MIR_SPEC_NAM(char *Val, int iStrLen)
{
	if(m_pGetSTDFData_String)
		return m_pGetSTDFData_String(MIR_SPEC_NAM, Val, iStrLen);

	return false;
}

bool UserFunctions::UserMir::Get_MIR_SPEC_VER(char *Val, int iStrLen)
{
	if(m_pGetSTDFData_String)
		return m_pGetSTDFData_String(MIR_SPEC_VER, Val, iStrLen);

	return false;
}

bool UserFunctions::UserMir::Get_MIR_FLOW_ID(char *Val, int iStrLen)
{
	if(m_pGetSTDFData_String)
		return m_pGetSTDFData_String(MIR_FLOW_ID, Val, iStrLen);

	return false;
}

bool UserFunctions::UserMir::Get_MIR_SETUP_ID(char *Val, int iStrLen)
{
	if(m_pGetSTDFData_String)
		return m_pGetSTDFData_String(MIR_SETUP_ID, Val, iStrLen);

	return false;
}

bool UserFunctions::UserMir::Get_MIR_DSGN_REV(char *Val, int iStrLen)
{
	if(m_pGetSTDFData_String)
		return m_pGetSTDFData_String(MIR_DSGN_REV, Val, iStrLen);

	return false;
}

bool UserFunctions::UserMir::Get_MIR_ENG_ID(char *Val, int iStrLen)
{
	if(m_pGetSTDFData_String)
		return m_pGetSTDFData_String(MIR_ENG_ID, Val, iStrLen);

	return false;
}

bool UserFunctions::UserMir::Get_MIR_ROM_COD(char *Val, int iStrLen)
{
	if(m_pGetSTDFData_String)
		return m_pGetSTDFData_String(MIR_ROM_COD, Val, iStrLen);

	return false;
}

bool UserFunctions::UserMir::Get_MIR_SERL_NUM(char *Val, int iStrLen)
{
	if(m_pGetSTDFData_String)
		return m_pGetSTDFData_String(MIR_SERL_NUM, Val, iStrLen);

	return false;
}

bool UserFunctions::UserMir::Get_MIR_SUPR_NAM(char *Val, int iStrLen)
{
	if(m_pGetSTDFData_String)
		return m_pGetSTDFData_String(MIR_SUPR_NAM, Val, iStrLen);

	return false;
}

bool UserFunctions::UserMir::Set_MIR_STAT_NUM(unsigned char Val)
{
	if(!m_pSetSTDFData_UChar)
		return false;

	m_pSetSTDFData_UChar(MIR_STAT_NUM, Val);

	return true;
}

bool UserFunctions::UserMir::Set_MIR_MODE_COD(char Val)
{
	if(!m_pSetSTDFData_Char)
		return false;

	m_pSetSTDFData_Char(MIR_MODE_COD, Val);

	return true;
}

bool UserFunctions::UserMir::Set_MIR_RTST_COD(char Val)
{
	if(!m_pSetSTDFData_Char)
		return false;

	m_pSetSTDFData_UChar(MIR_RTST_COD, Val);

	return true;
}

bool UserFunctions::UserMir::Set_MIR_PROT_COD(char Val)
{
	if(!m_pSetSTDFData_Char)
		return false;

	m_pSetSTDFData_Char(MIR_PROT_COD, Val);

	return true;
}

bool UserFunctions::UserMir::Set_MIR_BURN_TIM(unsigned short Val)
{
	if(!m_pSetSTDFData_UShort)
		return false;

	m_pSetSTDFData_UShort(MIR_BURN_TIM, Val);

	return true;
}

bool UserFunctions::UserMir::Set_MIR_CMOD_COD(char Val)
{
	if(!m_pSetSTDFData_Char)
		return false;

	m_pSetSTDFData_Char(MIR_CMOD_COD, Val);

	return true;
}

bool UserFunctions::UserMir::Set_MIR_LOT_ID(char *Val)
{
	if(!m_pSetSTDFData_String)
		return false;

	m_pSetSTDFData_String(MIR_LOT_ID, Val);

	return true;
}

bool UserFunctions::UserMir::Set_MIR_PART_TYP(char *Val)
{
	if(!m_pSetSTDFData_String)
		return false;

	m_pSetSTDFData_String(MIR_PART_TYP, Val);

	return true;
}

bool UserFunctions::UserMir::Set_MIR_NODE_NAM(char *Val)
{
	if(!m_pSetSTDFData_String)
		return false;

	m_pSetSTDFData_String(MIR_NODE_NAM, Val);

	return true;
}

bool UserFunctions::UserMir::Set_MIR_TSTR_TYP(char *Val)
{
	if(!m_pSetSTDFData_String)
		return false;

	m_pSetSTDFData_String(MIR_TSTR_TYP, Val);

	return true;
}

bool UserFunctions::UserMir::Set_MIR_JOB_NAM(char *Val)
{
	if(!m_pSetSTDFData_String)
		return false;

	m_pSetSTDFData_String(MIR_JOB_NAM, Val);

	return true;
}

bool UserFunctions::UserMir::Set_MIR_JOB_REV(char *Val)
{
	if(!m_pSetSTDFData_String)
		return false;

	m_pSetSTDFData_String(MIR_JOB_REV, Val);

	return true;
}

bool UserFunctions::UserMir::Set_MIR_SBLOT_ID(char *Val)
{
	if(!m_pSetSTDFData_String)
		return false;

	m_pSetSTDFData_String(MIR_SBLOT_ID, Val);

	return true;
}

bool UserFunctions::UserMir::Set_MIR_OPER_NAM(char *Val)
{
	if(!m_pSetSTDFData_String)
		return false;

	m_pSetSTDFData_String(MIR_OPER_NAM, Val);

	return true;
}

bool UserFunctions::UserMir::Set_MIR_EXEC_TYP(char *Val)
{
	if(!m_pSetSTDFData_String)
		return false;

	m_pSetSTDFData_String(MIR_EXEC_TYP, Val);

	return true;
}

bool UserFunctions::UserMir::Set_MIR_EXEC_VER(char *Val)
{
	if(!m_pSetSTDFData_String)
		return false;

	m_pSetSTDFData_String(MIR_EXEC_VER, Val);

	return true;
}

bool UserFunctions::UserMir::Set_MIR_TEST_COD(char *Val)
{
	if(!m_pSetSTDFData_String)
		return false;

	m_pSetSTDFData_String(MIR_TEST_COD, Val);

	return true;
}

bool UserFunctions::UserMir::Set_MIR_TST_TEMP(char *Val)
{
	if(!m_pSetSTDFData_String)
		return false;

	m_pSetSTDFData_String(MIR_TST_TEMP, Val);

	return true;
}

bool UserFunctions::UserMir::Set_MIR_USER_TXT(char *Val)
{
	if(!m_pSetSTDFData_String)
		return false;

	m_pSetSTDFData_String(MIR_USER_TXT, Val);

	return true;
}

bool UserFunctions::UserMir::Set_MIR_AUX_FILE(char *Val)
{
	if(!m_pSetSTDFData_String)
		return false;

	m_pSetSTDFData_String(MIR_AUX_FILE, Val);

	return true;
}

bool UserFunctions::UserMir::Set_MIR_PKG_TYP(char *Val)
{
	if(!m_pSetSTDFData_String)
		return false;

	m_pSetSTDFData_String(MIR_PKG_TYP, Val);

	return true;
}

bool UserFunctions::UserMir::Set_MIR_FAMLY_ID(char *Val)
{
	if(!m_pSetSTDFData_String)
		return false;

	m_pSetSTDFData_String(MIR_FAMLY_ID, Val);

	return true;
}

bool UserFunctions::UserMir::Set_MIR_DATE_COD(char *Val)
{
	if(!m_pSetSTDFData_String)
		return false;

	m_pSetSTDFData_String(MIR_DATE_COD, Val);

	return true;
}

bool UserFunctions::UserMir::Set_MIR_FACIL_ID(char *Val)
{
	if(!m_pSetSTDFData_String)
		return false;

	m_pSetSTDFData_String(MIR_FACIL_ID, Val);

	return true;
}

bool UserFunctions::UserMir::Set_MIR_FLOOR_ID(char *Val)
{
	if(!m_pSetSTDFData_String)
		return false;

	m_pSetSTDFData_String(MIR_FLOOR_ID, Val);

	return true;
}

bool UserFunctions::UserMir::Set_MIR_PROC_ID(char *Val)
{
	if(!m_pSetSTDFData_String)
		return false;

	m_pSetSTDFData_String(MIR_PROC_ID, Val);

	return true;
}

bool UserFunctions::UserMir::Set_MIR_OPER_FRQ(char *Val)
{
	if(!m_pSetSTDFData_String)
		return false;

	m_pSetSTDFData_String(MIR_OPER_FRQ, Val);

	return true;
}

bool UserFunctions::UserMir::Set_MIR_SPEC_NAM(char *Val)
{
	if(!m_pSetSTDFData_String)
		return false;

	m_pSetSTDFData_String(MIR_SPEC_NAM, Val);

	return true;
}

bool UserFunctions::UserMir::Set_MIR_SPEC_VER(char *Val)
{
	if(!m_pSetSTDFData_String)
		return false;

	m_pSetSTDFData_String(MIR_SPEC_VER, Val);

	return true;
}

bool UserFunctions::UserMir::Set_MIR_FLOW_ID(char *Val)
{
	if(!m_pSetSTDFData_String)
		return false;

	m_pSetSTDFData_String(MIR_FLOW_ID, Val);

	return true;
}

bool UserFunctions::UserMir::Set_MIR_SETUP_ID(char *Val)
{
	if(!m_pSetSTDFData_String)
		return false;

	m_pSetSTDFData_String(MIR_SETUP_ID, Val);

	return true;
}

bool UserFunctions::UserMir::Set_MIR_DSGN_REV(char *Val)
{
	if(!m_pSetSTDFData_String)
		return false;

	m_pSetSTDFData_String(MIR_DSGN_REV, Val);

	return true;
}

bool UserFunctions::UserMir::Set_MIR_ENG_ID(char *Val)
{
	if(!m_pSetSTDFData_String)
		return false;

	m_pSetSTDFData_String(MIR_ENG_ID, Val);

	return true;
}

bool UserFunctions::UserMir::Set_MIR_ROM_COD(char *Val)
{
	if(!m_pSetSTDFData_String)
		return false;

	m_pSetSTDFData_String(MIR_ROM_COD, Val);

	return true;
}

bool UserFunctions::UserMir::Set_MIR_SERL_NUM(char *Val)
{
	if(!m_pSetSTDFData_String)
		return false;

	m_pSetSTDFData_String(MIR_SERL_NUM, Val);

	return true;
}

bool UserFunctions::UserMir::Set_MIR_SUPR_NAM(char *Val)
{
	if(!m_pSetSTDFData_String)
		return false;

	m_pSetSTDFData_String(MIR_SUPR_NAM, Val);

	return true;
}

bool UserFunctions::UserMir::Get_MIR_JOB_NAM_OPTIONS(int& Val)
{
	if(!m_pGetSTDFData_Int)
		return false;

	Val = m_pGetSTDFData_Int(MIR_JOB_NAM_OPTIONS);

	return true;
}

bool UserFunctions::UserMrr::Get_MRR_DISP_COD(char& Val)
{
	if(!m_pGetSTDFData_Char)
		return false;

	Val = m_pGetSTDFData_Char(MRR_DISP_COD);

	return true;
}

bool UserFunctions::UserMrr::Get_MRR_USR_DESC(char *Val, int iStrLen)
{
	if(m_pGetSTDFData_String)
		return m_pGetSTDFData_String(MRR_USR_DESC, Val, iStrLen);

	return false;
}

bool UserFunctions::UserMrr::Get_MRR_EXC_DESC(char *Val, int iStrLen)
{
	if(m_pGetSTDFData_String)
		return m_pGetSTDFData_String(MRR_EXC_DESC, Val, iStrLen);

	return false;
}

bool UserFunctions::UserMrr::Set_MRR_DISP_COD(char Val)
{
	if(!m_pSetSTDFData_Char)
		return false;

	m_pSetSTDFData_Char(MRR_DISP_COD, Val);

	return true;
}

bool UserFunctions::UserMir::Set_MIR_JOB_NAM_OPTIONS(int Val)
{
	if(!m_pSetSTDFData_Int)
		return false;

	m_pSetSTDFData_Int(MIR_JOB_NAM_OPTIONS, Val);

	return true;
}

bool UserFunctions::UserMrr::Set_MRR_USR_DESC(char *Val)
{
	if(!m_pSetSTDFData_String)
		return false;

	m_pSetSTDFData_String(MRR_USR_DESC, Val);

	return true;
}

bool UserFunctions::UserMrr::Set_MRR_EXC_DESC(char *Val)
{
	if(!m_pSetSTDFData_String)
		return false;

	m_pSetSTDFData_String(MRR_EXC_DESC, Val);

	return true;
}

bool UserFunctions::UserPcr::Get_PCR_PART_CNT(unsigned long& Val)
{
	if(!m_pGetSTDFData_ULong)
		return false;

	Val = m_pGetSTDFData_ULong(PCR_PART_CNT);

	return true;
}

bool UserFunctions::UserPcr::Get_PCR_RTST_CNT(unsigned long& Val)
{
	if(!m_pGetSTDFData_ULong)
		return false;

	Val = m_pGetSTDFData_ULong(PCR_RTST_CNT);

	return true;
}

bool UserFunctions::UserPcr::Get_PCR_ABRT_CNT(unsigned long& Val)
{
	if(!m_pGetSTDFData_ULong)
		return false;

	Val = m_pGetSTDFData_ULong(PCR_ABRT_CNT);

	return true;
}

bool UserFunctions::UserPcr::Get_PCR_GOOD_CNT(unsigned long& Val)
{
	if(!m_pGetSTDFData_ULong)
		return false;

	Val = m_pGetSTDFData_ULong(PCR_GOOD_CNT);

	return true;
}

bool UserFunctions::UserPcr::Get_PCR_FUNC_CNT(unsigned long& Val)
{
	if(!m_pGetSTDFData_ULong)
		return false;

	Val = m_pGetSTDFData_ULong(PCR_FUNC_CNT);

	return true;
}

bool UserFunctions::UserPcr::Set_PCR_PART_CNT(unsigned long Val)
{
	if(!m_pSetSTDFData_ULong)
		return false;

	m_pSetSTDFData_ULong(PCR_PART_CNT, Val);

	return true;
}

bool UserFunctions::UserPcr::Set_PCR_RTST_CNT(unsigned long Val)
{
	if(!m_pSetSTDFData_ULong)
		return false;

	m_pSetSTDFData_ULong(PCR_RTST_CNT, Val);

	return true;
}

bool UserFunctions::UserPcr::Set_PCR_ABRT_CNT(unsigned long Val)
{
	if(!m_pSetSTDFData_ULong)
		return false;

	m_pSetSTDFData_ULong(PCR_ABRT_CNT, Val);

	return true;
}

bool UserFunctions::UserPcr::Set_PCR_GOOD_CNT(unsigned long Val)
{
	if(!m_pSetSTDFData_ULong)
		return false;

	m_pSetSTDFData_ULong(PCR_GOOD_CNT, Val);

	return true;
}

bool UserFunctions::UserPcr::Set_PCR_FUNC_CNT(unsigned long Val)
{
	if(!m_pSetSTDFData_ULong)
		return false;

	m_pSetSTDFData_ULong(PCR_FUNC_CNT, Val);

	return true;
}

bool UserFunctions::UserSdr::Get_SDR_HAND_TYP(char *Val, int iStrLen)
{  
	if(m_pGetSTDFData_String)
		return m_pGetSTDFData_String(SDR_HAND_TYP, Val, iStrLen);

	return false;
}

bool UserFunctions::UserSdr::Get_SDR_HAND_ID(char *Val, int iStrLen)
{  
	if(m_pGetSTDFData_String)
		return m_pGetSTDFData_String(SDR_HAND_ID, Val, iStrLen);

	return false;
}

bool UserFunctions::UserSdr::Get_SDR_CARD_TYP(char *Val, int iStrLen)
{  
	if(m_pGetSTDFData_String)
		return m_pGetSTDFData_String(SDR_CARD_TYP, Val, iStrLen);

	return false;
}

bool UserFunctions::UserSdr::Get_SDR_CARD_ID(char *Val, int iStrLen)
{  
	if(m_pGetSTDFData_String)
		return m_pGetSTDFData_String(SDR_CARD_ID, Val, iStrLen);

	return false;
}

bool UserFunctions::UserSdr::Get_SDR_LOAD_TYP(char *Val, int iStrLen)
{  
	if(m_pGetSTDFData_String)
		return m_pGetSTDFData_String(SDR_LOAD_TYP, Val, iStrLen);

	return false;
}

bool UserFunctions::UserSdr::Get_SDR_LOAD_ID(char *Val, int iStrLen)
{  
	if(m_pGetSTDFData_String)
		return m_pGetSTDFData_String(SDR_LOAD_ID, Val, iStrLen);

	return false;
}

bool UserFunctions::UserSdr::Get_SDR_DIB_TYP(char *Val, int iStrLen)
{  
	if(m_pGetSTDFData_String)
		return m_pGetSTDFData_String(SDR_DIB_TYP, Val, iStrLen);

	return false;
}

bool UserFunctions::UserSdr::Get_SDR_DIB_ID(char *Val, int iStrLen)
{  
	if(m_pGetSTDFData_String)
		return m_pGetSTDFData_String(SDR_DIB_ID, Val, iStrLen);

	return false;
}

bool UserFunctions::UserSdr::Get_SDR_CABL_TYP(char *Val, int iStrLen)
{  
	if(m_pGetSTDFData_String)
		return m_pGetSTDFData_String(SDR_CABL_TYP, Val, iStrLen);

	return false;
}

bool UserFunctions::UserSdr::Get_SDR_CABL_ID(char *Val, int iStrLen)
{  
	if(m_pGetSTDFData_String)
		return m_pGetSTDFData_String(SDR_CABL_ID, Val, iStrLen);

	return false;
}

bool UserFunctions::UserSdr::Get_SDR_CONT_TYP(char *Val, int iStrLen)
{  
	if(m_pGetSTDFData_String)
		return m_pGetSTDFData_String(SDR_CONT_TYP, Val, iStrLen);

	return false;
}

bool UserFunctions::UserSdr::Get_SDR_CONT_ID(char *Val, int iStrLen)
{  
	if(m_pGetSTDFData_String)
		return m_pGetSTDFData_String(SDR_CONT_ID, Val, iStrLen);

	return false;
}

bool UserFunctions::UserSdr::Get_SDR_LASR_TYP(char *Val, int iStrLen)
{  
	if(m_pGetSTDFData_String)
		return m_pGetSTDFData_String(SDR_LASR_TYP, Val, iStrLen);

	return false;
}

bool UserFunctions::UserSdr::Get_SDR_LASR_ID(char *Val, int iStrLen)
{  
	if(m_pGetSTDFData_String)
		return m_pGetSTDFData_String(SDR_LASR_ID, Val, iStrLen);

	return false;
}

bool UserFunctions::UserSdr::Get_SDR_EXTR_TYP(char *Val, int iStrLen)
{  
	if(m_pGetSTDFData_String)
		return m_pGetSTDFData_String(SDR_EXTR_TYP, Val, iStrLen);

	return false;
}

bool UserFunctions::UserSdr::Get_SDR_EXTR_ID(char *Val, int iStrLen)
{  
	if(m_pGetSTDFData_String)
		return m_pGetSTDFData_String(SDR_EXTR_ID, Val, iStrLen);

	return false;
}
////
bool UserFunctions::UserSdr::Set_SDR_HAND_TYP(char *Val)
{  
	if(!m_pSetSTDFData_String)
		return false;

	m_pSetSTDFData_String(SDR_HAND_TYP, Val);

	return true;
}

bool UserFunctions::UserSdr::Set_SDR_HAND_ID(char *Val)
{  
	if(!m_pSetSTDFData_String)
		return false;

	m_pSetSTDFData_String(SDR_HAND_ID, Val);

	return true;
}

bool UserFunctions::UserSdr::Set_SDR_CARD_TYP(char *Val)
{  
	if(!m_pSetSTDFData_String)
		return false;

	m_pSetSTDFData_String(SDR_CARD_TYP, Val);

	return true;
}

bool UserFunctions::UserSdr::Set_SDR_CARD_ID(char *Val)
{  
	if(!m_pSetSTDFData_String)
		return false;

	m_pSetSTDFData_String(SDR_CARD_ID, Val);

	return true;
}

bool UserFunctions::UserSdr::Set_SDR_LOAD_TYP(char *Val)
{  
	if(!m_pSetSTDFData_String)
		return false;

	m_pSetSTDFData_String(SDR_LOAD_TYP, Val);

	return true;
}

bool UserFunctions::UserSdr::Set_SDR_LOAD_ID(char *Val)
{  
	if(!m_pSetSTDFData_String)
		return false;

	m_pSetSTDFData_String(SDR_LOAD_ID, Val);

	return true;
}

bool UserFunctions::UserSdr::Set_SDR_DIB_TYP(char *Val)
{  
	if(!m_pSetSTDFData_String)
		return false;

	m_pSetSTDFData_String(SDR_DIB_TYP, Val);

	return true;
}

bool UserFunctions::UserSdr::Set_SDR_DIB_ID(char *Val)
{  
	if(!m_pSetSTDFData_String)
		return false;

	m_pSetSTDFData_String(SDR_DIB_ID, Val);

	return true;
}

bool UserFunctions::UserSdr::Set_SDR_CABL_TYP(char *Val)
{  
	if(!m_pSetSTDFData_String)
		return false;

	m_pSetSTDFData_String(SDR_CABL_TYP, Val);

	return true;
}

bool UserFunctions::UserSdr::Set_SDR_CABL_ID(char *Val)
{  
	if(!m_pSetSTDFData_String)
		return false;

	m_pSetSTDFData_String(SDR_CABL_ID, Val);

	return true;
}

bool UserFunctions::UserSdr::Set_SDR_CONT_TYP(char *Val)
{  
	if(!m_pSetSTDFData_String)
		return false;

	m_pSetSTDFData_String(SDR_CONT_TYP, Val);

	return true;
}

bool UserFunctions::UserSdr::Set_SDR_CONT_ID(char *Val)
{  
	if(!m_pSetSTDFData_String)
		return false;

	m_pSetSTDFData_String(SDR_CONT_ID, Val);

	return true;
}

bool UserFunctions::UserSdr::Set_SDR_LASR_TYP(char *Val)
{  
	if(!m_pSetSTDFData_String)
		return false;

	m_pSetSTDFData_String(SDR_LASR_TYP, Val);

	return true;
}

bool UserFunctions::UserSdr::Set_SDR_LASR_ID(char *Val)
{  
	if(!m_pSetSTDFData_String)
		return false;

	m_pSetSTDFData_String(SDR_LASR_ID, Val);

	return true;
}

bool UserFunctions::UserSdr::Set_SDR_EXTR_TYP(char *Val)
{  
	if(!m_pSetSTDFData_String)
		return false;

	m_pSetSTDFData_String(SDR_EXTR_TYP, Val);

	return true;
}

bool UserFunctions::UserSdr::Set_SDR_EXTR_ID(char *Val)
{  
	if(!m_pSetSTDFData_String)
		return false;

	m_pSetSTDFData_String(SDR_EXTR_ID, Val);

	return true;
}

bool UserFunctions::UserWir::Get_WIR_WAFER_ID(char *Val, int iStrLen)
{
	if(m_pGetSTDFData_String)
		return m_pGetSTDFData_String(WIR_WAFER_ID, Val, iStrLen);

	return false;
}

bool UserFunctions::UserWir::Set_WIR_WAFER_ID(char *Val)
{
	if(!m_pSetSTDFData_String)
		return false;

	m_pSetSTDFData_String(WIR_WAFER_ID, Val);

	return true;
}

bool UserFunctions::UserWrr::Get_WRR_PART_CNT(unsigned long& Val)
{
	if(!m_pGetSTDFData_ULong)
		return false;

	Val = m_pGetSTDFData_ULong(WRR_PART_CNT);

	return true;
}

bool UserFunctions::UserWrr::Get_WRR_RTST_CNT(unsigned long& Val)
{
	if(!m_pGetSTDFData_ULong)
		return false;

	Val = m_pGetSTDFData_ULong(WRR_RTST_CNT);

	return true;
}

bool UserFunctions::UserWrr::Get_WRR_ABRT_CNT(unsigned long& Val)
{
	if(!m_pGetSTDFData_ULong)
		return false;

	Val = m_pGetSTDFData_ULong(WRR_ABRT_CNT);

	return true;
}

bool UserFunctions::UserWrr::Get_WRR_GOOD_CNT(unsigned long& Val)
{
	if(!m_pGetSTDFData_ULong)
		return false;

	Val = m_pGetSTDFData_ULong(WRR_GOOD_CNT);

	return true;
}

bool UserFunctions::UserWrr::Get_WRR_FUNC_CNT(unsigned long& Val)
{
	if(!m_pGetSTDFData_ULong)
		return false;

	Val = m_pGetSTDFData_ULong(WRR_FUNC_CNT);

	return true;
}

bool UserFunctions::UserWrr::Get_WRR_WAFER_ID(char *Val, int iStrLen)
{
	if(m_pGetSTDFData_String)
		return m_pGetSTDFData_String(WRR_WAFER_ID, Val, iStrLen);

	return false;
}

bool UserFunctions::UserWrr::Get_WRR_FABWF_ID(char *Val, int iStrLen)
{
	if(m_pGetSTDFData_String)
		return m_pGetSTDFData_String(WRR_FABWF_ID, Val, iStrLen);

	return false;
}

bool UserFunctions::UserWrr::Get_WRR_FRAME_ID(char *Val, int iStrLen)
{
	if(m_pGetSTDFData_String)
		return m_pGetSTDFData_String(WRR_FRAME_ID, Val, iStrLen);

	return false;
}

bool UserFunctions::UserWrr::Get_WRR_MASK_ID(char *Val, int iStrLen)
{
	if(m_pGetSTDFData_String)
		return m_pGetSTDFData_String(WRR_MASK_ID, Val, iStrLen);

	return false;
}

bool UserFunctions::UserWrr::Get_WRR_USR_DESC(char *Val, int iStrLen)
{
	if(m_pGetSTDFData_String)
		return m_pGetSTDFData_String(WRR_USR_DESC, Val, iStrLen);

	return false;
}

bool UserFunctions::UserWrr::Get_WRR_EXC_DESC(char *Val, int iStrLen)
{
	if(m_pGetSTDFData_String)
		return m_pGetSTDFData_String(WRR_EXC_DESC, Val, iStrLen);

	return false;
}

bool UserFunctions::UserWrr::Set_WRR_PART_CNT(unsigned long Val)
{
	if(!m_pSetSTDFData_ULong)
		return false;

	m_pSetSTDFData_ULong(WRR_PART_CNT, Val);

	return true;
}

bool UserFunctions::UserWrr::Set_WRR_RTST_CNT(unsigned long Val)
{
	if(!m_pSetSTDFData_ULong)
		return false;

	m_pSetSTDFData_ULong(WRR_RTST_CNT, Val);

	return true;
}

bool UserFunctions::UserWrr::Set_WRR_ABRT_CNT(unsigned long Val)
{
	if(!m_pSetSTDFData_ULong)
		return false;

	m_pSetSTDFData_ULong(WRR_ABRT_CNT, Val);

	return true;
}

bool UserFunctions::UserWrr::Set_WRR_GOOD_CNT(unsigned long Val)
{
	if(!m_pSetSTDFData_ULong)
		return false;

	m_pSetSTDFData_ULong(WRR_GOOD_CNT, Val);

	return true;
}

bool UserFunctions::UserWrr::Set_WRR_FUNC_CNT(unsigned long Val)
{
	if(!m_pSetSTDFData_ULong)
		return false;

	m_pSetSTDFData_ULong(WRR_FUNC_CNT, Val);

	return true;
}

bool UserFunctions::UserWrr::Set_WRR_WAFER_ID(char *Val)
{
	if(!m_pSetSTDFData_String)
		return false;

	m_pSetSTDFData_String(WRR_WAFER_ID, Val);

	return true;
}

bool UserFunctions::UserWrr::Set_WRR_FABWF_ID(char *Val)
{
	if(!m_pSetSTDFData_String)
		return false;

	m_pSetSTDFData_String(WRR_FABWF_ID, Val);

	return true;
}

bool UserFunctions::UserWrr::Set_WRR_FRAME_ID(char *Val)
{
	if(!m_pSetSTDFData_String)
		return false;

	m_pSetSTDFData_String(WRR_FRAME_ID, Val);

	return true;
}

bool UserFunctions::UserWrr::Set_WRR_MASK_ID(char *Val)
{
	if(!m_pSetSTDFData_String)
		return false;

	m_pSetSTDFData_String(WRR_MASK_ID, Val);

	return true;
}

bool UserFunctions::UserWrr::Set_WRR_USR_DESC(char *Val)
{
	if(!m_pSetSTDFData_String)
		return false;

	m_pSetSTDFData_String(WRR_USR_DESC, Val);

	return true;
}

bool UserFunctions::UserWrr::Set_WRR_EXC_DESC(char *Val)
{
	if(!m_pSetSTDFData_String)
		return false;

	m_pSetSTDFData_String(WRR_EXC_DESC, Val);

	return true;
}

bool UserFunctions::UserWcr::Get_WCR_WAFR_SIZ(float& Val)
{
	if(!m_pGetSTDFData_Float)
		return false;

	Val = m_pGetSTDFData_Float(WCR_WAFR_SIZ);

	return true;
}

bool UserFunctions::UserWcr::Get_WCR_DIE_HT(float& Val)
{
	if(!m_pGetSTDFData_Float)
		return false;

	Val = m_pGetSTDFData_Float(WCR_DIE_HT);

	return true;
}

bool UserFunctions::UserWcr::Get_WCR_DIE_WID(float& Val)
{
	if(!m_pGetSTDFData_Float)
		return false;

	Val = m_pGetSTDFData_Float(WCR_DIE_WID);

	return true;
}

bool UserFunctions::UserWcr::Get_WCR_WF_UNITS(unsigned char& Val)
{
	if(!m_pGetSTDFData_UChar)
		return false;

	Val = m_pGetSTDFData_UChar(WCR_WF_UNITS);

	return true;
}

bool UserFunctions::UserWcr::Get_WCR_WF_FLAT(char& Val)
{
	if(!m_pGetSTDFData_Char)
		return false;

	Val = m_pGetSTDFData_Char(WCR_WF_FLAT);

	return true;
}

bool UserFunctions::UserWcr::Get_WCR_CENTER_X(short& Val)
{
	if(!m_pGetSTDFData_Short)
		return false;

	Val = m_pGetSTDFData_Short(WCR_CENTER_X);

	return true;
}

bool UserFunctions::UserWcr::Get_WCR_CENTER_Y(short& Val)
{
	if(!m_pGetSTDFData_Short)
		return false;

	Val = m_pGetSTDFData_Short(WCR_CENTER_Y);

	return true;
}

bool UserFunctions::UserWcr::Get_WCR_POS_X(char& Val)
{
	if(!m_pGetSTDFData_Char)
		return false;

	Val = m_pGetSTDFData_Char(WCR_POS_X);

	return true;
}

bool UserFunctions::UserWcr::Get_WCR_POS_Y(char& Val)
{
	if(!m_pGetSTDFData_Char)
		return false;

	Val = m_pGetSTDFData_Char(WCR_POS_Y);

	return true;
}

bool UserFunctions::UserWcr::Set_WCR_WAFR_SIZ(float Val)
{
	if(!m_pSetSTDFData_Float)
		return false;

	m_pSetSTDFData_Float(WCR_WAFR_SIZ, Val);

	return true;
}

bool UserFunctions::UserWcr::Set_WCR_DIE_HT(float Val)
{
	if(!m_pSetSTDFData_Float)
		return false;

	m_pSetSTDFData_Float(WCR_DIE_HT, Val);

	return true;
}

bool UserFunctions::UserWcr::Set_WCR_DIE_WID(float Val)
{
	if(!m_pSetSTDFData_Float)
		return false;

	m_pSetSTDFData_Float(WCR_DIE_WID, Val);

	return true;
}

bool UserFunctions::UserWcr::Set_WCR_WF_UNITS(unsigned char Val)
{
	if(!m_pSetSTDFData_UChar)
		return false;

	m_pSetSTDFData_UChar(WCR_WF_UNITS, Val);

	return true;
}

bool UserFunctions::UserWcr::Set_WCR_WF_FLAT(char Val)
{
	if(!m_pSetSTDFData_Char)
		return false;

	m_pSetSTDFData_Char(WCR_WF_FLAT, Val);

	return true;
}

bool UserFunctions::UserWcr::Set_WCR_CENTER_X(short Val)
{
	if(!m_pSetSTDFData_Short)
		return false;

	m_pSetSTDFData_Short(WCR_CENTER_X, Val);

	return true;
}

bool UserFunctions::UserWcr::Set_WCR_CENTER_Y(short Val)
{
	if(!m_pSetSTDFData_Short)
		return false;

	m_pSetSTDFData_Short(WCR_CENTER_Y, Val);

	return true;
}

bool UserFunctions::UserWcr::Set_WCR_POS_X(char Val)
{
	if(!m_pSetSTDFData_Char)
		return false;

	m_pSetSTDFData_Char(WCR_POS_X, Val);

	return true;
}

bool UserFunctions::UserWcr::Set_WCR_POS_Y(char Val)
{
	if(!m_pSetSTDFData_Char)
		return false;

	m_pSetSTDFData_Char(WCR_POS_Y, Val);

	return true;
}

bool UserFunctions::UserPtr::Get_PTR_C_RESFMT(char *Val, int iStrLen)
{
	if(m_pGetSTDFData_String)
		return m_pGetSTDFData_String(PTR_C_RESFMT, Val, iStrLen);

	return false;
}

bool UserFunctions::UserPtr::Get_PTR_C_LLMFMT(char *Val, int iStrLen)
{
	if(m_pGetSTDFData_String)
		return m_pGetSTDFData_String(PTR_C_LLMFMT, Val, iStrLen);

	return false;
}

bool UserFunctions::UserPtr::Get_PTR_C_HLMFMT(char *Val, int iStrLen)
{
	if(m_pGetSTDFData_String)
		return m_pGetSTDFData_String(PTR_C_HLMFMT, Val, iStrLen);

	return false;
}

bool UserFunctions::UserPtr::Set_PTR_C_RESFMT(char *Val)
{
	if(!m_pSetSTDFData_String)
		return false;

	m_pSetSTDFData_String(PTR_C_RESFMT, Val);

	return true;
}

bool UserFunctions::UserPtr::Set_PTR_C_LLMFMT(char *Val)
{
	if(!m_pSetSTDFData_String)
		return false;

	m_pSetSTDFData_String(PTR_C_LLMFMT, Val);

	return true;
}

bool UserFunctions::UserPtr::Set_PTR_C_HLMFMT(char *Val)
{
	if(!m_pSetSTDFData_String)
		return false;

	m_pSetSTDFData_String(PTR_C_HLMFMT, Val);

	return true;
}
//Site Management functions
bool SiteManagementFunctions::GetSiteCount(int& iCount)
{
	if(!m_pGetSiteCount || ((iCount = m_pGetSiteCount()) == -1))
		return false;

	return true;
}

bool SiteManagementFunctions::IsSiteActive(int iSite)
{
	if(m_pIsSiteActive)
		return m_pIsSiteActive(iSite);

	return false;
}

bool SiteManagementFunctions::IsAnySiteActive()
{
	if(m_pIsAnySiteActive)
		return m_pIsAnySiteActive();

	return false;
}

bool SiteManagementFunctions::EnableSite(int iSite)
{
	if(m_pEnableSite)
		return m_pEnableSite(iSite);

	return false;
}

bool SiteManagementFunctions::DisableSite(int iSite)
{
	if(m_pDisableSite)
		return m_pDisableSite(iSite);

	return false;
}

bool SiteManagementFunctions::EnableAllSites()
{
	if(m_pEnableAllSites)
		return m_pEnableAllSites();

	return false;
}

bool SiteManagementFunctions::DisableAllSites()
{
	if(m_pDisableAllSites)
		return m_pDisableAllSites();

	return false;
}

//Common Functions
bool CommonFunctions::GetUserName(char *szName, int iStrLen)
{
	if(m_pGetOperatorName)
		return m_pGetOperatorName(szName, iStrLen);

	return false;
}

bool CommonFunctions::GetVATEVersion(char *szVATEVersion, int iStrLen)
{
	if(m_pGetVATEVersion)
		return m_pGetVATEVersion(szVATEVersion, iStrLen);

	return false;
}

bool CommonFunctions::GetComputerName(char *szCompName, int iStrLen)
{
	if(m_pGetLocalComputerName)
		return m_pGetLocalComputerName(szCompName, iStrLen);

	return false;
}

bool CommonFunctions::GetCPUType(char *szCPUType, int iStrLen, int& iType)
{
	if(m_pGetCPUType)
		return m_pGetCPUType(szCPUType, iStrLen, iType);

	return false;
}

bool CommonFunctions::ErrorMessage(const char *szMessage)
{
	if(m_pErrorMessage)
		return m_pErrorMessage(szMessage);

	return false;
}

bool CommonFunctions::WarningMessage(const char *szMessage)
{
	if(m_pWarningMessage)
		return m_pWarningMessage(szMessage);

	return false;
}

bool CommonFunctions::InfoMessage(const char *szMessage)
{
	if(m_pInfoMessage)
		return m_pInfoMessage(szMessage);

	return false;
}

bool CommonFunctions::GetTesterType(char *szTesterType, int iStrLen)
{
	if(m_pGetTesterType)
		return m_pGetTesterType(szTesterType, iStrLen);

	return false;
}

bool CommonFunctions::GetSaveString(char *szStr, int iStrLen)
{
	if(m_pGetSaveString)
		return m_pGetSaveString(szStr, iStrLen);

	return false;
}

bool CommonFunctions::GetLoggedOnStatusString(char *szStr, int iStrLen)
{
	if(m_pGetLoggedOnStatusString)
		return m_pGetLoggedOnStatusString(szStr, iStrLen);

	return false;
}

bool CommonFunctions::UserHasOperatorPriv(bool &bPriv)
{
	int iPriv = 0;
	bPriv = false;

	if(!m_pGetPriv)
		return false;

	m_pGetPriv(iPriv);
	if(iPriv & HAS_OPER_PRIV)
		bPriv = true;

	return true;
}

bool CommonFunctions::UserHasMaintenancePriv(bool &bPriv)
{
	int iPriv = 0;
	bPriv = false;

	if(!m_pGetPriv)
		return false;

	m_pGetPriv(iPriv);
	if(iPriv & HAS_MAINT_PRIV)
		bPriv = true;

	return true;
}

bool CommonFunctions::UserHasEngineeringPriv(bool &bPriv)
{
	int iPriv = 0;
	bPriv = false;

	if(!m_pGetPriv)
		return false;

	m_pGetPriv(iPriv);
	if(iPriv & HAS_ENG_PRIV)
		bPriv = true;

	return true;
}

bool CommonFunctions::UserHasProgrammingPriv(bool &bPriv)
{
	int iPriv = 0;
	bPriv = false;

	if(!m_pGetPriv)
		return false;

	m_pGetPriv(iPriv);
	if(iPriv & HAS_PROG_PRIV)
		bPriv = true;

	return true;
}

bool CommonFunctions::UserHasSysAdminPriv(bool &bPriv)
{
	int iPriv = 0;
	bPriv = false;

	if(!m_pGetPriv)
		return false;

	m_pGetPriv(iPriv);
	if(iPriv & HAS_ADMIN_PRIV)
		bPriv = true;

	return true;
}

bool CommonFunctions::SendCommStatus (const char *szMessage)
{
	if(m_pSendCommStatus)
		return m_pSendCommStatus(szMessage);

	return false;
}

bool CommonFunctions::UserLoggedOnAsEngineer (bool &bIsEng)
{
	if(m_pUserLoggedOnAsEngineer)
		return m_pUserLoggedOnAsEngineer(bIsEng);

	return false;
}

bool CommonFunctions::UserLoggedOnAsOperator (bool &bIsOp)
{
	if(m_pUserLoggedOnAsOperator)
		return m_pUserLoggedOnAsOperator(bIsOp);

	return false;
}

bool CommonFunctions::GetUserString(int iStrIndx, char *szString, int iStrLen, char *szDescr, int iDescrLen)
{
	if(m_pGetUserString)
		return m_pGetUserString(iStrIndx, szString, iStrLen, szDescr, iDescrLen);

	return false;
}

bool CommonFunctions::GetStatusGEMActive (bool &bStatus)
{
	if(m_pGetStatusGEMActive)
		return m_pGetStatusGEMActive(bStatus);

	return false;
}
//Resource Map functions
bool CommonFunctions::GetNumberOfPins(int& numPins)
{
	if(m_pGetNumberOfPins)
		return m_pGetNumberOfPins(numPins);

	return false;
}

bool CommonFunctions::GetPinName(int pinIndex, int bufsize, char* szName)
{
	if(m_pGetPinName)
		return m_pGetPinName(pinIndex, bufsize, szName);

	return false;
}

bool CommonFunctions::GetNumberOfGroups	(int& numGroups)
{
	if(m_pGetNumberOfGroups)
		return m_pGetNumberOfGroups(numGroups);

	return false;
}

bool CommonFunctions::GetGroupName(int groupIndex, int bufsize, char* szName)
{
	if(m_pGetGroupName)
		return m_pGetGroupName(groupIndex, bufsize, szName);

	return false;
}

bool CommonFunctions::GetGroupPinCount(int groupIndex, int& numPinsInGroup)
{
	if(m_pGetGroupPinCount)
		return m_pGetGroupPinCount(groupIndex, numPinsInGroup);

	return false;
}

bool CommonFunctions::GetGroupPinMemberIndex(int groupIndex, int PinIndexInGroup, int& pinIndex)
{
	if(m_pGetGroupPinMemberIndex)
		return m_pGetGroupPinMemberIndex(groupIndex, PinIndexInGroup, pinIndex);

	return false;
}

bool CommonFunctions::GetGroupPinMemberName(int groupIndex, int PinIndexInGroup, int bufsize, char* szName)
{
	if(m_pGetGroupPinMemberName)
		return m_pGetGroupPinMemberName(groupIndex, PinIndexInGroup, bufsize, szName);

	return false;
}

bool CommonFunctions::GetPinMapInfo(int pinIndex, int site_one_based, int bufsize, char* szBuffer, int& pinMapInfoLength)
{
	if(m_pGetPinMapInfo)
		return m_pGetPinMapInfo(pinIndex, site_one_based, bufsize, szBuffer, pinMapInfoLength);

	return false;
}

//HV Status
BOOL CommonFunctions::GetHighVoltageStatus(HV_INTERLOCK_STATUS_e& status)
{
	if(m_pIsHighVoltageEnabled)
		return m_pIsHighVoltageEnabled(status);

	return FALSE;
}

//Dialog
bool DialogFunctions::RunModalDialog(ModalDialogDescription * pModalDialogDescription)
{
	if(m_pRunModalDialog)
		return m_pRunModalDialog(pModalDialogDescription);

	return false;
}

bool DialogFunctions::EDisplayInfoWaitBox(long action, const char * info_string, int CurPos, int StartRange, int EndRange)
{
	if(m_pEDisplayInfoWaitBox)
		return m_pEDisplayInfoWaitBox(action, info_string, CurPos, StartRange, EndRange);

	return false;
}

bool DialogFunctions::EDisplayUIWaitBox(long time_out, const char* display_string)
{
	if(m_pEDisplayUIWaitBox)
		return m_pEDisplayUIWaitBox(time_out, display_string);

	return false;
}

bool DialogFunctions::ECheckUserOverride(Operator_override &overr)
{
	if(m_pECheckUserOverride)
		return m_pECheckUserOverride(overr);

	return false;
}

//BinMap management
bool BinMapFunctions::GetAlarmBin(int& iAlarmBin)
{
	if(m_pGetAlarmBin)
		return false;
	
	iAlarmBin = m_pGetAlarmBin(iAlarmBin);

	return true;
}

bool BinMapFunctions::GetHWBin(int iSWBin, unsigned char& chHWBin)
{
	if(m_pGetHWBin)
		return m_pGetHWBin(iSWBin, chHWBin);

	return false;
}

bool BinMapFunctions::GetBinStatus(int iSWBin, t_BIN_STATUS& uchStatus)
{
	if(!m_pGetBinStatus)
		return false;

	uchStatus = (t_BIN_STATUS)0;
	m_pGetBinStatus(iSWBin, (unsigned char&)uchStatus);

	return true;
}

bool BinMapFunctions::GetBinName(int iSWBin, char * szName, int iStrLen)
{
	if(m_pGetBinName)
		return m_pGetBinName(iSWBin, szName, iStrLen);

	return false;
}
//Time
TimeValue_t TimerFunctions::Delay(const TimeValue_t seconds)
{
	if (!m_pDelay_S)
		return 0;

	return m_pDelay_S(seconds);
}

TimeMarker_t TimerFunctions::GetTimeMarker(const TimeValue_t seconds)
{
	if (!m_pGetTimerValue)
		return 0;

	return m_pGetTimerValue(seconds);
}

TimeValue_t TimerFunctions::ElapsedTime(const TimeMarker_t time_marker)
{
	if (!m_pElapsedTime)
		return 0;

	return m_pElapsedTime(time_marker);
}

TimeValue_t TimerFunctions::TimeMarkerDelta(const TimeMarker_t time_marker_1, const TimeMarker_t time_marker_2)
{
	if (!m_pElapsedTime)
		return 0;

	return m_pElapsedTime(time_marker_1) - m_pElapsedTime(time_marker_2);
}

TimeValue_t TimerFunctions::WaitUntilTimeMarker(const TimeMarker_t time_marker)
{
	if (!m_pElapsedTime || !m_pDelay_T || !m_pConvertDeltaTicks)
		return 0;

	// t_elap > 0 means that the desired timer value had already occurred prior to entering this method.
	TimeValue_t t_elap = m_pElapsedTime(time_marker);
	if(t_elap < 0.0)
	{
		TimeMarker_t overshoot = m_pDelay_T(time_marker);
		return m_pConvertDeltaTicks(overshoot);
	}
	else
		return -t_elap;
}

TimeValue_t TimerFunctions::WaitForTimeMarkerDelta(const TimeMarker_t ref_time_marker, const TimeValue_t delta_seconds, TimeMarker_t* new_time_marker)
{
	if (!m_pGetTimerValue || !m_pElapsedTime)
		return 0;

	TimeMarker_t tm_new = m_pGetTimerValue(0.0);
	if(new_time_marker)
		*new_time_marker = tm_new;
	TimeValue_t t_elap = m_pElapsedTime(ref_time_marker);
	double t_delta = delta_seconds - t_elap;
	if(t_delta > 0.0)
	{
		tm_new = m_pGetTimerValue(t_delta);
		return WaitUntilTimeMarker(tm_new);
	}
	else
		return t_delta;
}