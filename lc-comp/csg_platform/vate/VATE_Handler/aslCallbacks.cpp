/*---------------------------------------------------------------------------------------------------
HISTORY
01/11/11 rmkrtchy ERT 133214: Synchronize VATE 7.0 with CURI changes.
01/14/11 rmkrtchy ERT 133258: Problem with Lot ID name 
07/07/11 rmkrtchy MERGE with CURI_Bridge for CURI version 1.10.1.91
Merge for ERT 140777 (solved by Andrew) - STDF - CURI - MIR.LOT_ID does not reflect LotID / std file name - NOT NEEDED
----------------------------------------------------------------------------------------------------*/

#define CURI_PLATFORM_USE_WINDOWS_H
#include <cmos_curi_platform.h>

#include <string>

#define ASL2CURI_USE_DEVLEOP
#include "asl_headers.h"
#undef ASL2CURI_USE_DEVLEOP

// Get the virutal interface
#include "vate_user_production_interface.h"

#include "aslCallbacks.h"

#ifdef DEBUG
// #define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

const std::string g_emptyString("");

const std::string& getSaneStr(const std::string& inStr, std::string& outStr);


CAslCallbacks::CAslCallbacks() {
	sendToDebugStream("CAslCallbacks::CAslCallbacks()", FUNCTION_TRACE);

	mf_AppendLotSummaryComment = NULL;
	mf_SetTesterType = NULL;
	mf_SetResultTypeID = NULL;
	mf_GetProgramName = NULL;
	mf_SetProgramName = NULL;
	mf_SendErrorMessage = NULL;
	mf_SetAutoLoading = NULL;
	mf_ClearAutoLoading = NULL;
	mf_GetLimitSetName = NULL;
	mf_SetLimitSetName = NULL;
	mf_RunModalDialog = NULL;
	mf_GetUserInfoObject = NULL;
	mf_ClearLotSummaryComments = NULL;
	mf_GetSerialNum = NULL;
	mf_SetSerialNum = NULL;
	mf_GetLotIDName = NULL;
	mf_SetLotIDName = NULL;
	mf_RunProgram = NULL;
	mf_StopProgram = NULL;
	mf_GetHandlerInfo = NULL;
	mf_SendCommStatus = NULL;
	mf_NewLot = NULL;
	mf_GetProgramLotID = NULL;
	mf_SetProgramLotID = NULL;
	mf_GetProgramTotalPass = NULL;
	mf_GetProgramTotalFail = NULL;
	mf_GetProgramAbortAutoRun = NULL;
	mf_SetProgramAbortAutoRun = NULL;
	mf_Delay = NULL;
	mf_delay_10_us = NULL;
	mf_display_yes_no = NULL;
	mf_UserLoggedOnAsEngineer = NULL;
	mf_UserLoggedOnAsOperator = NULL;
	mf_GetUserStringsStruct = NULL;
	mf_GetStatusGEMActive = NULL;
	mf_GetStatusRunningSingleShot = NULL;
	mf_GetStatusRunningContinuous = NULL;
	mf_GetStatusUserWantsToAbortMaintenanceProcedure = NULL;
	mf_GetEhandlerUserCode = NULL;
	mf_Get_lot_id = NULL;
	mf_Set_lot_id = NULL;
	mf_Get_wafer_id = NULL;
	mf_Set_wafer_in_progress = NULL;
	mf_Get_sublot_name = NULL;
	mf_Set_sublot_name = NULL;
	mf_GetVATEVersion = NULL;
	mf_DisplayForceSOT = NULL;
	mf_LoadSitesToForceSOT = NULL;

	// Member variables.

	m_programName = "";
	m_limitSet = "";
	m_serialNumber = "";
	m_lotID = "";
	m_subLotID = "";
	m_waferID = "";
	m_yesNoStr = "";
	m_vateVersion = "";

	m_usingForceSotDialog = false;
	m_DialogQueriesDisabled = false;
	m_SuppressLotIDBox = false;
}

CAslCallbacks::~CAslCallbacks()
{
	sendToDebugStream("CAslCallbacks::~CAslCallbacks()", FUNCTION_TRACE);
}

char *CAslCallbacks::copyFrom(const std::string& str)
{
	sendToDebugStream("char *CAslCallbacks::copyFrom(const std::string& str)", FUNCTION_TRACE);
	char *l_str = NULL;
	if (NULL == (l_str = new char[str.length() + 1])) throw (1);
	memset(l_str, 0, str.length() + 1);
	memcpy(l_str, str.c_str(), str.length()); 

	return l_str;
}

bool CAslCallbacks::resetAslPtr(bool useDebugTestExe)
{
	sendToDebugStream("bool CAslCallbacks::resetAslPtr(bool useDebugTestExe)", FUNCTION_TRACE);

	HMODULE asl_ptr = NULL;

	if (useDebugTestExe) asl_ptr = GetModuleHandle("testdbg.exe");
	else                 asl_ptr = GetModuleHandle("test.exe");

	bool ok = true;
	try { 
		mf_AppendLotSummaryComment = (ASL_CB_BOOL_STRINGR) GetProcAddress((HMODULE) asl_ptr, "sAppendLotSummaryComment");
		mf_SetTesterType = (ASL_CB_BOOL_STRINGR) GetProcAddress((HMODULE) asl_ptr, "sSetTesterType");
		mf_SetResultTypeID = (ASL_CB_BOOL_CCHARP_SHORT) GetProcAddress((HMODULE) asl_ptr, "sSetResultTypeID");
		mf_GetProgramName = (ASL_CB_BOOL_STRINGR) GetProcAddress((HMODULE) asl_ptr, "sGetProgramName");
		mf_SetProgramName = (ASL_CB_BOOL_STRINGR) GetProcAddress((HMODULE) asl_ptr, "sSetProgramName");

		mf_SendErrorMessage = (ASL_CB_BOOL_STRINGR) GetProcAddress((HMODULE) asl_ptr, "sSendErrorMessage");
		mf_SetAutoLoading = (ASL_CB_BOOL_VOID) GetProcAddress((HMODULE) asl_ptr, "sSetAutoLoading");
		mf_ClearAutoLoading = (ASL_CB_BOOL_VOID) GetProcAddress((HMODULE) asl_ptr, "sClearAutoLoading");
		mf_GetLimitSetName = (ASL_CB_BOOL_STRINGR) GetProcAddress((HMODULE) asl_ptr, "sGetLimitSetName");
		mf_SetLimitSetName = (ASL_CB_BOOL_STRINGR) GetProcAddress((HMODULE) asl_ptr, "sSetLimitSetName");

		mf_RunModalDialog = (ASL_CB_BOOL_MODAL) GetProcAddress((HMODULE) asl_ptr, "sRunModalDialog");
		mf_GetUserInfoObject = (ASL_CB_BOOL_USER_INFO) GetProcAddress((HMODULE) asl_ptr, "sGetUserInfoObject");
		mf_ClearLotSummaryComments = (ASL_CB_BOOL_VOID) GetProcAddress((HMODULE) asl_ptr, "sClearLotSummaryComments");
		mf_GetSerialNum = (ASL_CB_BOOL_STRINGR) GetProcAddress((HMODULE) asl_ptr, "sGetSerialNum");
		mf_SetSerialNum = (ASL_CB_BOOL_STRINGR) GetProcAddress((HMODULE) asl_ptr, "sSetSerialNum");

		mf_GetLotIDName = (ASL_CB_BOOL_STRINGR) GetProcAddress((HMODULE) asl_ptr, "sGetLotIDName");
		mf_SetLotIDName = (ASL_CB_BOOL_STRINGR) GetProcAddress((HMODULE) asl_ptr, "sSetLotIDName");
		mf_RunProgram = (ASL_CB_BOOL_VOID) GetProcAddress((HMODULE) asl_ptr, "sRunProgram");
		mf_StopProgram = (ASL_CB_BOOL_VOID) GetProcAddress((HMODULE) asl_ptr, "sStopProgram");
		mf_GetHandlerInfo = (ASL_CB_HANDLER_INFO) GetProcAddress((HMODULE) asl_ptr, "GetHandlerInfo");

		mf_SendCommStatus = (ASL_CB_BOOL_STRINGR) GetProcAddress((HMODULE) asl_ptr, "sSendCommStatus");
		mf_NewLot = (ASL_CB_BOOL_VOID) GetProcAddress((HMODULE) asl_ptr, "sNewLot");
		mf_GetProgramLotID = (ASL_CB_VOID_STRINGR) GetProcAddress((HMODULE) asl_ptr, "GetProgramLotID");
		mf_SetProgramLotID = (ASL_CB_VOID_STRINGR) GetProcAddress((HMODULE) asl_ptr, "SetProgramLotID");
		mf_GetProgramTotalPass = (ASL_CB_UL_VOID) GetProcAddress((HMODULE) asl_ptr, "GetProgramTotalPass");

		mf_GetProgramTotalFail = (ASL_CB_UL_VOID) GetProcAddress((HMODULE) asl_ptr, "GetProgramTotalFail");
		mf_GetProgramAbortAutoRun = (ASL_CB_CHAR_VOID) GetProcAddress((HMODULE) asl_ptr, "GetProgramAbortAutoRun");
		mf_SetProgramAbortAutoRun = (ASL_CB_VOID_CHAR) GetProcAddress((HMODULE) asl_ptr, "SetProgramAbortAutoRun");
		//          m_Delay = (ASL_CB_VOID_UL) GetProcAddress((HMODULE) asl_ptr, "Delay");
		//          m_delay_10_us = (ASL_CB_VOID_UI) GetProcAddress((HMODULE) asl_ptr, "delay_10_us");

		//          m_display_yes_no = (ASL_CB_CHARP_CHARP) GetProcAddress((HMODULE) asl_ptr, "display_yes_no");
		mf_UserLoggedOnAsEngineer = (ASL_CB_BOOL_VOID) GetProcAddress((HMODULE) asl_ptr, "UserLoggedOnAsEngineer");
		mf_UserLoggedOnAsOperator = (ASL_CB_BOOL_VOID) GetProcAddress((HMODULE) asl_ptr, "UserLoggedOnAsOperator");
		mf_GetUserStringsStruct = (ASL_CB_BOOL_USR_STR) GetProcAddress((HMODULE) asl_ptr, "sGetUserStringsStruct");
		mf_GetStatusGEMActive = (ASL_CB_BOOL_VOID) GetProcAddress((HMODULE) asl_ptr, "sGetStatusGEMActive");

		mf_GetStatusRunningSingleShot = (ASL_CB_BOOL_VOID) GetProcAddress((HMODULE) asl_ptr, "sGetStatusRunningSingleShot");
		mf_GetStatusRunningContinuous = (ASL_CB_BOOL_VOID) GetProcAddress((HMODULE) asl_ptr, "sGetStatusRunningContinuous");
		mf_GetStatusUserWantsToAbortMaintenanceProcedure = (ASL_CB_BOOL_VOID) GetProcAddress((HMODULE) asl_ptr, "sGetStatusUserWantsToAbortMaintenanceProcedure");
		//          m_GetEhandlerUserCode = (ASL_CB_INT_VOID) GetProcAddress((HMODULE) asl_ptr, "sGetEhandlerUserCode");
		mf_Get_lot_id = (ASL_CB_BOOL_STRINGR) GetProcAddress((HMODULE) asl_ptr, "sGet_lot_id");

		mf_Set_lot_id = (ASL_CB_BOOL_STRINGR) GetProcAddress((HMODULE) asl_ptr, "sSet_lot_id");
		mf_Get_wafer_id = (ASL_CB_BOOL_STRINGR) GetProcAddress((HMODULE) asl_ptr, "sGet_wafer_id");
		mf_Set_wafer_in_progress = (ASL_CB_BOOL_STRINGR) GetProcAddress((HMODULE) asl_ptr, "sSet_wafer_in_progress");
		mf_Get_sublot_name = (ASL_CB_BOOL_STRINGR) GetProcAddress((HMODULE) asl_ptr, "sGet_sublot_name");
		mf_Set_sublot_name = (ASL_CB_BOOL_STRINGR) GetProcAddress((HMODULE) asl_ptr, "sSet_sublot_name");
		mf_GetVATEVersion = (ASL_CB_BOOL_STRINGR) GetProcAddress((HMODULE) asl_ptr, "sGetVATEVersion");
#ifndef _HANDLER_48201_HEADER_SWITCH_
		mf_DisplayForceSOT = (ASL_DISPLAY_FORCE_SOT) GetProcAddress((HMODULE) asl_ptr, "?EDisplayForceSOT@@3P6AXJPAEJ@ZA");
		mf_LoadSitesToForceSOT = (ASL_LOAD_SITES_TO_FORCE_SOT) GetProcAddress((HMODULE) asl_ptr, "?ELoadSitesToForceSOT@@3P6AXPAW4Operator_override@@PAEJ@ZA");
#endif
	} catch (...) {ok = false; }

	if (ok) ok = m_stdf.resetFuncPtrs(asl_ptr);

	// CloseHandle(asl_ptr);

	m_DialogQueriesDisabled = supressInteraction();
	return ok;
}


bool CAslCallbacks::AppendLotSummaryComment(const std::string& comment)
{
	sendToDebugStream("bool CAslCallbacks::AppendLotSummaryComment(const std::string& comment)", FUNCTION_TRACE);
	if (NULL == mf_AppendLotSummaryComment) return false;

	bool ok = true;
	try {
		STRING l_str(comment.c_str());
		if (FALSE == mf_AppendLotSummaryComment(l_str)) ok = false;
	} catch (...) { ok = false; }

	return ok;
}

bool CAslCallbacks::TesterType(const std::string& testerType)
{
	sendToDebugStream("bool CAslCallbacks::TesterType(const std::string& testerType)", FUNCTION_TRACE);
	if (NULL == mf_SetTesterType) return false;

	bool ok = true;
	try {
		STRING l_str(testerType.c_str());
		if (FALSE == mf_SetTesterType(l_str)) ok = false;
	} catch (...) { ok = false; }

	return ok;
}


bool CAslCallbacks::ResultTypeID(const std::string& id_name, long site)
{
	sendToDebugStream("bool CAslCallbacks::ResultTypeID(const std::string& id_name, long site)", FUNCTION_TRACE);
	if (NULL == mf_SetResultTypeID) return false;

	bool ok = true;
	try {
		if (FALSE == mf_SetResultTypeID(id_name.c_str(), (short)site)) ok = false;
	} catch (...) { ok = false; }

	return ok;
}


bool CAslCallbacks::ProgramName(const std::string& name)
{
	sendToDebugStream("bool CAslCallbacks::ProgramName(const std::string& name)", FUNCTION_TRACE);
	if (NULL == mf_SetProgramName) return false;

	bool ok = true;
	try {
		STRING l_str(name.c_str());
		if (FALSE == mf_SetProgramName(l_str)) ok = false;
		else m_programName = name;
	} catch (...) { ok = false; }

	return ok;
}


const std::string& CAslCallbacks::ProgramName(void)
{
	sendToDebugStream("const std::string& CAslCallbacks::ProgramName(void)", FUNCTION_TRACE);
	if (NULL == mf_GetProgramName) return g_emptyString;

	bool ok = true;
	try {
		STRING l_str;
		if (FALSE == mf_GetProgramName(l_str)) ok = false;
		else m_programName = l_str;
	} catch (...) { ok = false; }

	return (ok ? m_programName : g_emptyString);
}


bool CAslCallbacks::SendErrorMessage(const std::string& message)
{
	sendToDebugStream("bool CAslCallbacks::SendErrorMessage(const std::string& message)", FUNCTION_TRACE);
	if (NULL == mf_SendErrorMessage) return false;

	bool ok = true;
	try {
		STRING l_str(message.c_str());
		if (FALSE == mf_SendErrorMessage(l_str)) ok = false;
	} catch (...) { ok = false; }

	return ok;
}


bool CAslCallbacks::AutoLoading(bool isAuto)
{
	sendToDebugStream("bool CAslCallbacks::AutoLoading(bool isAuto)", FUNCTION_TRACE);
	if ((NULL == mf_SetAutoLoading) || (NULL == mf_ClearAutoLoading)) return false;

	bool ok = true;
	try {
		if (isAuto)	{
			if (FALSE == mf_SetAutoLoading()) ok = false;
		}
		else	{
			if (FALSE == mf_ClearAutoLoading()) ok = false;
		}
	} catch (...) { ok = false; }

	return ok;
}


bool CAslCallbacks::LimitSet(const std::string& name)
{
	sendToDebugStream("bool CAslCallbacks::LimitSet(const std::string& name)", FUNCTION_TRACE);
	if (NULL == mf_SetLimitSetName) return false;

	bool ok = true;
	try {
		STRING l_str(name.c_str());
		if (FALSE == mf_SetLimitSetName(l_str)) ok = false;
		else m_limitSet = name;
	} catch (...) { ok = false; }

	return ok;
}


const std::string& CAslCallbacks::LimitSet(void)
{
	sendToDebugStream("const std::string& CAslCallbacks::LimitSet(void)", FUNCTION_TRACE);
	if (NULL == mf_GetLimitSetName) return g_emptyString;

	bool ok = true;
	try {
		STRING l_str;
		if (FALSE == mf_GetLimitSetName(l_str)) ok = false;
		else m_limitSet = l_str;
	} catch (...) { ok = false; }

	return (ok ? m_limitSet : g_emptyString);
}


bool CAslCallbacks::RunModalDialog(ModalDialogDescription *mdd)
{
	sendToDebugStream("bool CAslCallbacks::RunModalDialog(ModalDialogDescription *mdd)", FUNCTION_TRACE);
	if (NULL == mf_RunModalDialog) return false;

	bool ok = true;
	try {
		if (FALSE == mf_RunModalDialog(mdd)) ok = false;
	} catch (...) { ok = false; }

	return ok;
}


UserInfo& CAslCallbacks::GetUserInfoObject(void)
{
	sendToDebugStream("UserInfo& CAslCallbacks::GetUserInfoObject(void)", FUNCTION_TRACE);
	if (NULL == mf_GetUserInfoObject) return m_userInfo;

	bool ok = true;
	try {
		if (FALSE == mf_GetUserInfoObject(&m_userInfo)) ok = false;
	} catch (...) { ok = false; }

	return m_userInfo;
}

bool CAslCallbacks::GetUserInfoObject(UserInfo *ui)
{
	sendToDebugStream("bool CAslCallbacks::GetUserInfoObject(UserInfo *ui)", FUNCTION_TRACE);
	if ((NULL == mf_GetUserInfoObject) || (NULL == ui)) return false;

	bool ok = true;
	try {
		if (FALSE == mf_GetUserInfoObject(ui)) ok = false;
	} catch (...) { ok = false; }

	return ok;
}


bool CAslCallbacks::ClearLotSummaryComments(void)
{
	sendToDebugStream("bool CAslCallbacks::ClearLotSummaryComments(void)", FUNCTION_TRACE);
	if (NULL == mf_ClearLotSummaryComments) return false;

	bool ok = true;
	try {
		if (FALSE == mf_ClearLotSummaryComments()) ok = false;
	} catch (...) { ok = false; }

	return ok;
}


bool CAslCallbacks::SerialNumber(const std::string& serial)
{
	sendToDebugStream("bool CAslCallbacks::SerialNumber(const std::string& serial)", FUNCTION_TRACE);
	if (NULL == mf_SetSerialNum) return false;

	bool ok = true;
	try {
		STRING l_str(serial.c_str());
		if (FALSE == mf_SetSerialNum(l_str)) ok = false;
		else m_serialNumber = serial;
	} catch (...) { ok = false; }

	return ok;
}


bool CAslCallbacks::SerialNumber(long serial)
{
	sendToDebugStream("bool CAslCallbacks::SerialNumber(long serial)", FUNCTION_TRACE);
	if (NULL == mf_SetSerialNum) return false;

	bool ok = true;
	try {
		char buffer[512];
		sprintf(buffer, "%ld", serial);
		STRING l_str(buffer);
		if (FALSE == mf_SetSerialNum(l_str)) ok = false;
		else m_serialNumber = buffer;
	} catch (...) { ok = false; }

	return ok;
}


const std::string& CAslCallbacks::SerialNumber(void)
{
	sendToDebugStream("const std::string& CAslCallbacks::SerialNumber(void)", FUNCTION_TRACE);
	if (NULL == mf_GetSerialNum) return g_emptyString;

	bool ok = true;
	try {
		STRING l_str;
		if (FALSE == mf_GetSerialNum(l_str)) ok = false;
		else m_serialNumber = l_str;
	} catch (...) { ok = false; }

	return (ok ? m_serialNumber : g_emptyString);
}

bool CAslCallbacks::LotID(const std::string& id)
{
	sendToDebugStream("bool CAslCallbacks::LotID(const std::string& id)", FUNCTION_TRACE);
	if (NULL == mf_SetLotIDName)
		return false;

	bool ok = true;
	try {
		STRING l_str(id.c_str());
		if (!mf_SetLotIDName(l_str))
			ok = false;
		else
			m_lotID = id;

	} catch (...) { ok = false; }

	return ok;
}


const std::string& CAslCallbacks::LotID(void)
{
	sendToDebugStream("const std::string& CAslCallbacks::LotID(void)", FUNCTION_TRACE);
	if (NULL == mf_GetLotIDName)
		return g_emptyString;

	bool ok = true;
	try {
		STRING l_str;
		ok = (FALSE != mf_GetLotIDName(l_str));
		if (ok)
			m_lotID = l_str;
	} catch (...) { ok = false; }

	return (ok ? m_lotID : g_emptyString);
}


bool CAslCallbacks::setupBaseParameters(void)
{
	stdf().mir().job_nam(ProgramName());

	if (LoggedOnAsEngineer())
		stdf().mir().mode_cod('E');
	else if (LoggedOnAsOperator())
		stdf().mir().mode_cod('P');
	else
		stdf().mir().mode_cod('D');

	stdf().mir().oper_nam(GetUserInfoObject().GetUserName());
	stdf().mir().exec_ver(VATE_Version());

	return true;
}

const std::string& getSaneStr(const std::string& inStr, std::string& outStr)
{
	outStr = "";
	size_t pos = 0;
	size_t last_pos = 0;
	while ((pos = inStr.find_first_of("<>:\"$|?* \t", pos))!= std::string::npos) {
		char hexIt[64];
		if      (inStr[pos] == ' ') sprintf(hexIt, "_");
		else if (inStr[pos] == '\t') sprintf(hexIt, "-");
		else                     sprintf(hexIt, "0x%04X", inStr[pos]);
		outStr += inStr.substr(last_pos, (pos-last_pos));
		outStr += hexIt;
		pos++;
		last_pos = pos;
	};
	if (last_pos != std::string::npos) outStr += inStr.substr(last_pos);

	return outStr;
}

bool CAslCallbacks::setupLot(const std::string& id)
{
	sendToDebugStream("bool CAslCallbacks::setupLot(const std::string& id)", FUNCTION_TRACE);
	bool ok = true;

	// Need to insure that the ID is sane, this is used for filenames
	// of datalogs, so illigal characters must be translated
	// Current system is to translate to Hex code.
	size_t pos = 0;
	size_t last_pos = 0;
	bool name_changed = false;

	std::string sane_id("");
	while ((pos = id.find_first_of("<>:\"$|?* \t", pos))!= std::string::npos)
	{
		char hexIt[64];
		if      (id[pos] == ' ') sprintf(hexIt, "_");
		else if (id[pos] == '\t') sprintf(hexIt, "-");
		else                     sprintf(hexIt, "0x%04X", id[pos]);
		sane_id += id.substr(last_pos, (pos-last_pos));
		sane_id += hexIt;
		pos++;
		last_pos = pos;
	};

	if (last_pos != std::string::npos)
		sane_id += id.substr(last_pos);
	if (last_pos)
		name_changed = true;

	try
	{
		if (sane_id.length() > 0)
		{
			if(m_SuppressLotIDBox)
				LotID(sane_id);
			else if(name_changed)
				LotID(sane_id);
			stdf().mir().lot_id(sane_id.c_str());
			setupBaseParameters();
		}
		else
			ok = false;
	} catch (...) { ok = false; }

	return ok;
}
bool CAslCallbacks::setupMap(const std::string& mapID, long num, const std::string& numFormatter, bool setLotDescriptor, bool useMapIDAsLotID, bool suppressMapNumber)
{
	sendToDebugStream("bool CAslCallbacks::setupMap(const std::string& mapID, long num, const std::string& numFormatter, bool setLotDescriptor)", FUNCTION_TRACE);
	bool ok = true;

	std::string sane_id("");
	getSaneStr(mapID, sane_id);

	if (useMapIDAsLotID)
	{
		LotID(sane_id);
		stdf().mir().lot_id(sane_id.c_str());
	}
	else
		stdf().mir().lot_id(m_lotID.c_str());

	//reset base parameters because all stdf strings now are empty (after opening new datalog for wafer)
	setupBaseParameters();

	char mapNum[4096];
	memset(mapNum, 0, sizeof(mapNum));
	if (numFormatter.length() > 1) { // ie %d
		sprintf(mapNum, numFormatter.c_str(), num);
	}
	else {
		sprintf(mapNum, "w%03ld", num);
	}

	WaferId(mapNum);
	stdf().mir().sblot_id(useMapIDAsLotID ? mapNum : mapID);

	if (setLotDescriptor && !suppressMapNumber) {
		try {
			STRING curLot = m_lotID.c_str();
			curLot += "_";
			curLot += mapNum;
			this->mf_SetLotIDName(curLot);
		} catch (...) { ok = false; }
		return ok;
	}

	return ok;
}

bool CAslCallbacks::RunProgram(void)
{
	sendToDebugStream("bool CAslCallbacks::RunProgram(void)", FUNCTION_TRACE);
	if (NULL == mf_RunProgram) return false;

	bool ok = true;
	try {
		if (FALSE == mf_RunProgram()) ok = false;
	} catch (...) { ok = false; }

	return ok;
}


bool CAslCallbacks::StopProgram(void)
{
	sendToDebugStream("bool CAslCallbacks::StopProgram(void)", FUNCTION_TRACE);
	if (NULL == mf_StopProgram) return false;

	bool ok = true;
	try {
		if (FALSE == mf_StopProgram()) ok = false;
	} catch (...) { ok = false; }

	return ok;
}


bool CAslCallbacks::GetHandlerInfo(std::string& ipAddr, std::string& startPulse, std::string& stopPulse, bool& autoWafer)
{
	sendToDebugStream("bool CAslCallbacks::GetHandlerInfo(std::string& ipAddr, std::string& startPulse, std::string& stopPulse, bool& autoWafer)", FUNCTION_TRACE);
	if (NULL == mf_GetHandlerInfo) return false;

	bool ok = true;
	try {
		char *l_ipAddr = NULL, *l_startP = NULL, *l_stopP = NULL;
		bool *l_autoWaf = NULL;

		mf_GetHandlerInfo(l_ipAddr, l_startP, l_stopP, l_autoWaf);
	} catch (...) { ok = false; }

	return ok;
}


bool CAslCallbacks::SendCommStatus(const std::string& status)
{
	sendToDebugStream("bool CAslCallbacks::SendCommStatus(const std::string& status)", FUNCTION_TRACE);
	if (NULL == mf_SendCommStatus) return false;

	bool ok = true;
	try {
		STRING l_str(status.c_str());
		if (FALSE == mf_SendCommStatus(l_str)) ok = false;
	} catch (...) { ok = false; }

	return ok;
}


bool CAslCallbacks::NewLot(void)
{
	sendToDebugStream("bool CAslCallbacks::NewLot(void)", FUNCTION_TRACE);
	if (NULL == mf_NewLot) return false;

	bool ok = true;
	try {
		if (FALSE == mf_NewLot()) ok = false;
	} catch (...) { ok = false; }

	return ok;
}

bool CAslCallbacks::GetProgramTotals(unsigned long& Pass, unsigned long& Fail)
{
	sendToDebugStream("bool CAslCallbacks::GetProgramTotals(unsigned long& Pass, unsigned long& Fail)", FUNCTION_TRACE);
	if ((NULL == mf_GetProgramTotalPass) || (NULL == mf_GetProgramTotalFail)) return false;

	bool ok = true;
	try {
		Pass = mf_GetProgramTotalPass();
		Fail = mf_GetProgramTotalFail();
	} catch (...) { ok = false; }

	return ok;
}


bool CAslCallbacks::ProgramAbortAutoRun(bool status)
{
	sendToDebugStream("bool CAslCallbacks::ProgramAbortAutoRun(bool status)", FUNCTION_TRACE);
	if (NULL == mf_SetProgramAbortAutoRun) return false;

	bool ok = true;
	try {
		char l_flag = (status ? TRUE : FALSE); // Must find out what this flag is...
		mf_SetProgramAbortAutoRun(l_flag);
	} catch (...) { ok = false; }

	return ok;
}


bool CAslCallbacks::ProgramAbortAutoRun(void)
{
	sendToDebugStream("bool CAslCallbacks::ProgramAbortAutoRun(void)", FUNCTION_TRACE);
	if (NULL == mf_GetProgramAbortAutoRun) return false;

	bool ok = true;
	try {
		char l_flag = mf_GetProgramAbortAutoRun();
		ok = ( l_flag != FALSE ? true : false );
	} catch (...) { ok = false; }

	return ok;
}


bool CAslCallbacks::delay(long uSec)
{ // Will put in thread lock later.
	sendToDebugStream("bool CAslCallbacks::delay(long uSec)", FUNCTION_TRACE);
	bool ok = true;
	try {
	} catch (...) { ok = false; }

	return ok;
}


const std::string& CAslCallbacks::display_yes_no(const std::string& errorString)
{
	sendToDebugStream("const std::string& CAslCallbacks::display_yes_no(const std::string& errorString)", FUNCTION_TRACE);
	if (NULL == mf_display_yes_no) return g_emptyString;

	bool ok = true;
	char *eBuffer = NULL;

	try {
		char *l_str;
		m_yesNoStr = "";
		eBuffer = copyFrom(errorString); // try block will catch errors.
		if ((l_str = mf_display_yes_no(eBuffer)) == NULL) ok = false;
		else m_yesNoStr = l_str;
	} catch (...) { ok = false; }

	if (eBuffer) delete eBuffer;

	return (ok ? m_yesNoStr : g_emptyString);
}


bool CAslCallbacks::LoggedOnAsEngineer(void)
{
	sendToDebugStream("bool CAslCallbacks::LoggedOnAsEngineer(void)", FUNCTION_TRACE);
	if (NULL == mf_UserLoggedOnAsEngineer) return false;

	bool ok = true;
	try {
		if (FALSE == mf_UserLoggedOnAsEngineer()) ok = false;
	} catch (...) { ok = false; }

	return ok;
}


bool CAslCallbacks::LoggedOnAsOperator(void)
{
	sendToDebugStream("bool CAslCallbacks::LoggedOnAsOperator(void)", FUNCTION_TRACE);
	if (NULL == mf_UserLoggedOnAsOperator) return false;

	bool ok = true;
	try {
		if (FALSE == mf_UserLoggedOnAsOperator()) ok = false;
	} catch (...) { ok = false; }

	return ok;
}

bool CAslCallbacks::GetUserStrings(user_strings *us)
{
	sendToDebugStream("bool CAslCallbacks::GetUserStrings(user_strings *us)", FUNCTION_TRACE);
	if (NULL == mf_GetUserStringsStruct) return false;

	bool ok = true;
	try {
		if (FALSE == mf_GetUserStringsStruct(us)) ok = false;
	} catch (...) { ok = false; }

	return ok;
}

user_strings *CAslCallbacks::GetUserStrings(void)
{
	sendToDebugStream("user_strings *CAslCallbacks::GetUserStrings(void)", FUNCTION_TRACE);
	if (NULL == mf_GetUserStringsStruct) return NULL;

	bool ok = true;
	try {
		if (FALSE == mf_GetUserStringsStruct(&m_user_strings)) ok = false;
	} catch (...) { ok = false; }

	return &m_user_strings;
}



const std::string& CAslCallbacks::VATE_Version(void)
{
	sendToDebugStream("const std::string& CAslCallbacks::VATE_Version(void)", FUNCTION_TRACE);
	if (NULL == mf_GetVATEVersion) return g_emptyString;

	bool ok = true;
	try {
		STRING l_str;
		if (FALSE == mf_GetVATEVersion(l_str)) ok = false;
		else m_vateVersion = l_str;
	} catch (...) { ok = false; }

	return (ok ? m_vateVersion : g_emptyString);
}



bool CAslCallbacks::supressInteraction(void)
{
	sendToDebugStream("bool CAslCallbacks::supressInteraction(void)", FUNCTION_TRACE);
	if (NULL == mf_GetStatusGEMActive) return false;

	// Here we default to false, as pre Gem ASL allowed interaction always.
	bool ok = false;
	try {
		if (TRUE == mf_GetStatusGEMActive()) ok = true;
	} catch (...) { ok = false; }

	return ok;
}


bool CAslCallbacks::RunningSingleShot(void)
{
	sendToDebugStream("bool CAslCallbacks::RunningSingleShot(void)", FUNCTION_TRACE);
	if (NULL == mf_GetStatusRunningSingleShot) return false;

	bool ok = true;
	try {
		if (FALSE == mf_GetStatusRunningSingleShot()) ok = false;
	} catch (...) { ok = false; }

	return ok;
}


bool CAslCallbacks::RunningContinuous(void)
{
	sendToDebugStream("bool CAslCallbacks::RunningContinuous(void)", FUNCTION_TRACE);
	if (NULL == mf_GetStatusRunningContinuous) return false;

	bool ok = true;
	try {
		if (FALSE == mf_GetStatusRunningContinuous()) ok = false;
	} catch (...) { ok = false; }

	return ok;
}


bool CAslCallbacks::AbortMaintenanceProcedure(void)
{
	sendToDebugStream("bool CAslCallbacks::AbortMaintenanceProcedure(void)", FUNCTION_TRACE);
	if (NULL == mf_GetStatusUserWantsToAbortMaintenanceProcedure) return false;

	bool ok = true;
	try {
		if (FALSE == mf_GetStatusUserWantsToAbortMaintenanceProcedure()) ok = false;
	} catch (...) { ok = false; }

	return ok;
}


const std::string& CAslCallbacks::WaferId(void)
{
	sendToDebugStream("const std::string& CAslCallbacks::WaferId(void)", FUNCTION_TRACE);
	if (NULL == mf_Get_wafer_id) return g_emptyString;

	bool ok = true;
	try {
		STRING l_str;
		if (FALSE == mf_Get_wafer_id(l_str)) ok = false;
		else m_waferID = l_str;
	} catch (...) { ok = false; }

	return (ok ? m_waferID : g_emptyString);
}

const std::string& CAslCallbacks::WaferId(const std::string& id)
{
	sendToDebugStream("const std::string& CAslCallbacks::WaferId(const std::string& id)", FUNCTION_TRACE);
	if (NULL == mf_Set_wafer_in_progress) return g_emptyString;

	bool ok = true;
	try {
		STRING l_str(id.c_str());
		if (FALSE == mf_Set_wafer_in_progress(l_str)) ok = false;
		else m_waferID = id;
		stdf().wir().wafer_id(id);
		stdf().wrr().wafer_id(id);
	} catch (...) { ok = false; }

	return (ok ? m_waferID : g_emptyString);
}


bool CAslCallbacks::SubLotID(const std::string& id)
{
	sendToDebugStream("bool CAslCallbacks::SubLotID(const std::string& id)", FUNCTION_TRACE);
	if (NULL == mf_Set_sublot_name) return false;

	bool ok = true;
	try {
		STRING l_str(id.c_str());
		if (FALSE == mf_Set_sublot_name(l_str)) ok = false;
		else m_subLotID = id;
		stdf().mir().sblot_id(id);
	} catch (...) { ok = false; }

	return ok;
}


const std::string& CAslCallbacks::SubLotID(void)
{
	sendToDebugStream("const std::string& CAslCallbacks::SubLotID(void)", FUNCTION_TRACE);
	if (NULL == mf_Get_sublot_name) return g_emptyString;

	bool ok = true;
	try {
		STRING l_str;
		if (FALSE == mf_Get_sublot_name(l_str)) ok = false;
		else m_subLotID = l_str;
	} catch (...) { ok = false; }

	return (ok ? m_subLotID : g_emptyString);
}

bool g_foundForceSotWin = false;

BOOL CALLBACK findSotWin(HWND hWnd, LPARAM lParam) 
{
	char winTitle[2048];
	memset(winTitle, 0, sizeof(winTitle));
	GetWindowText(hWnd, winTitle, sizeof(winTitle));
	if (strlen(winTitle) < 20) return TRUE; // Get rid of some fluff.
	if (_STRNICMP_("Waiting for SOT from operator", winTitle) == 0) { // We cound not use FindWindow as the title changes with the second counter.
		g_foundForceSotWin = true;
		return FALSE; // Stop enumeration.
	}
	return TRUE; // Continue through the list.
}

bool CAslCallbacks::ContinueTesting(bool& doForceSot, long timeout, unsigned char *activeSites, long numSites, BOOL& sot_up, Operator_override& opOver)
{
	sendToDebugStream("bool CAslCallbacks::ContinueTesting(bool& doForceSot, long timeout, unsigned char *activeSites, long numSites)", FUNCTION_TRACE);
	bool ok = (RunningContinuous() || RunningSingleShot());

	if (ok && !m_DialogQueriesDisabled) {
		ok = DisplayForceSOT(timeout, activeSites, numSites, sot_up);
		if (ok) {
			ok = ContinueOrForceSot(doForceSot, activeSites, numSites, opOver);
			if (ok && (sot_up || m_usingForceSotDialog) && (opOver == NO_OVERRIDE)) {
				// Need to check if the dialog box was removed and we missed the signal.
				
				g_foundForceSotWin = false;
				EnumWindows(findSotWin, 0);
				if (!g_foundForceSotWin) {
					m_usingForceSotDialog = false;
					sot_up = FALSE;
					return false;
				}
			}
		}
	}
	return ok;
}


bool CAslCallbacks::DisplayForceSOT(long timeout, unsigned char *activeSites, long numSites, BOOL& sot_up)
{
	sendToDebugStream("bool CAslCallbacks::DisplayForceSOT(long timeout, unsigned char *activeSites, long numSites)", FUNCTION_TRACE);
//__declspec(dllimport) void DisplayForceSOT (long force_sot_timeout, unsigned char *p_active_sites, long no_of_sites);

	if (!m_usingForceSotDialog) {
		try {

//			mf_DisplayForceSOT(timeout, activeSites, numSites);
#ifndef _HANDLER_48201_HEADER_SWITCH_
			EDisplayForceSOT(timeout, activeSites, numSites);
#endif
			m_usingForceSotDialog = true;
			sot_up = TRUE;
		} catch (...) { m_usingForceSotDialog = false; }
	}
	else if (!sot_up) {
		m_usingForceSotDialog = false;
	}
	else if (ProgramAbortAutoRun()) {
		bool b = true;
		b = false;
	}
		

	return m_usingForceSotDialog;
}

bool CAslCallbacks::ContinueOrForceSot(bool& doForceSot, unsigned char *activeSites, long numSites, Operator_override& opOver)
{
	sendToDebugStream("bool CAslCallbacks::ContinueOrForceSot(bool& doForceSot, unsigned char *activeSites, long numSites)", FUNCTION_TRACE);
//__declspec(dllimport) void LoadSitesToForceSOT (Operator_override *operator_action, unsigned char* sites_to_force, long num_of_sites);

	bool ok = true;
	FAR Operator_override l_op = NO_OVERRIDE;

	try {
//		mf_LoadSitesToForceSOT(&l_op, activeSites, numSites);
#ifndef _HANDLER_48201_HEADER_SWITCH_
		ELoadSitesToForceSOT(&l_op, activeSites, numSites);
#endif
		if (ABORT == l_op) {
			ok = false; // Do not continue testing.
            m_usingForceSotDialog = false;
		}
		else if (FORCE_SOT == l_op) {
            m_usingForceSotDialog = false;
			for (size_t idx = 0; idx < (unsigned long) numSites; idx++) {
				if (TRUE == activeSites[idx]) {
					doForceSot = true;
					idx = numSites;
				}
			}
		}
		else Sleep(1);
	} catch (...) {} // If the function does not exist, leave it up to the system to handle runtime function errors.

	opOver = l_op;

	return ok;
}

///////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////

CAslCallbacks::CAslStdf::CAslStdf() 
{
	sendToDebugStream("CAslCallbacks::CAslStdf::CAslStdf()", FUNCTION_TRACE);
}

CAslCallbacks::CAslStdf::~CAslStdf() 
{
	sendToDebugStream("CAslCallbacks::CAslStdf::~CAslStdf()", FUNCTION_TRACE);
}

bool CAslCallbacks::CAslStdf::resetFuncPtrs(HMODULE asl_ptr)
{
	sendToDebugStream("bool CAslCallbacks::CAslStdf::resetFuncPtrs(HMODULE asl_ptr)", FUNCTION_TRACE);
	bool ok = m_atr.resetFuncPtrs(asl_ptr);
	if (ok) m_prr.resetFuncPtrs(asl_ptr);
	if (ok) m_mir.resetFuncPtrs(asl_ptr);
	if (ok) m_mrr.resetFuncPtrs(asl_ptr);
	if (ok) m_pcr.resetFuncPtrs(asl_ptr);
	if (ok) m_sdr.resetFuncPtrs(asl_ptr);
	if (ok) m_wir.resetFuncPtrs(asl_ptr);
	if (ok) m_wrr.resetFuncPtrs(asl_ptr);
	if (ok) m_wcr.resetFuncPtrs(asl_ptr);
	if (ok) m_ptr.resetFuncPtrs(asl_ptr);

	return ok;
}



///////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////

CAslCallbacks::CAslStdf::CAtr::CAtr()
{
	sendToDebugStream("CAslCallbacks::CAslStdf::CAtr::CAtr()", FUNCTION_TRACE);
	mf_Set_ATR_CMD_LINE = NULL;
	mf_Get_ATR_CMD_LINE = NULL;

	m_cmd_line = "";
}

CAslCallbacks::CAslStdf::CAtr::~CAtr()
{
	sendToDebugStream("CAslCallbacks::CAslStdf::CAtr::~CAtr()", FUNCTION_TRACE);
}

bool CAslCallbacks::CAslStdf::CAtr::resetFuncPtrs(HMODULE asl_ptr)
{
	sendToDebugStream("bool CAslCallbacks::CAslStdf::CAtr::resetFuncPtrs(HMODULE asl_ptr)", FUNCTION_TRACE);
	bool ok = true;
	try { 
		mf_Set_ATR_CMD_LINE = (ASL_STDF_VOID_CHAR_P) GetProcAddress(asl_ptr, "?Set_ATR_CMD_LINE@@YAXPAD@Z");
		mf_Get_ATR_CMD_LINE = (ASL_STDF_CHAR_P_VOID) GetProcAddress(asl_ptr, "?Get_ATR_CMD_LINE@@YAPADXZ");
	} catch (...) {ok = false; }

	return ok;
}

const std::string& CAslCallbacks::CAslStdf::CAtr::cmd_line(void)
{
	sendToDebugStream("const std::string& CAslCallbacks::CAslStdf::CAtr::cmd_line(void)", FUNCTION_TRACE);
	if (NULL == mf_Get_ATR_CMD_LINE) return g_emptyString;

	bool ok = true;
	try {
		STRING l_str;
		l_str = mf_Get_ATR_CMD_LINE();
		m_cmd_line = l_str;
	} catch (...) { ok = false; }

	return (ok ? m_cmd_line : g_emptyString);
}

const std::string& CAslCallbacks::CAslStdf::CAtr::cmd_line(const std::string& str)
{
	sendToDebugStream("const std::string& CAslCallbacks::CAslStdf::CAtr::cmd_line(const std::string& str)", FUNCTION_TRACE);
	if (NULL == mf_Set_ATR_CMD_LINE) return g_emptyString;

	char *l_str = NULL;
	bool ok = true;

	try {
		l_str = copyFrom(str); // try block will catch errors.
		mf_Set_ATR_CMD_LINE(l_str);
		m_cmd_line = str;
	} catch (...) { ok = false; }

	if (l_str) delete l_str;

	return (ok ? m_cmd_line : g_emptyString);
}


///////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////

CAslCallbacks::CAslStdf::CPrr::CPrr()
{
	sendToDebugStream("CAslCallbacks::CAslStdf::CPrr::CPrr()", FUNCTION_TRACE);
	mf_Set_PRR_PART_ID_OPTIONS = NULL;
	mf_Get_PRR_PART_ID_OPTIONS = NULL;
}

CAslCallbacks::CAslStdf::CPrr::~CPrr()
{
	sendToDebugStream("CAslCallbacks::CAslStdf::CPrr::~CPrr()", FUNCTION_TRACE);
}

bool CAslCallbacks::CAslStdf::CPrr::resetFuncPtrs(HMODULE asl_ptr)
{
	sendToDebugStream("bool CAslCallbacks::CAslStdf::CPrr::resetFuncPtrs(HMODULE asl_ptr)", FUNCTION_TRACE);
	bool ok = true;
	try { 
		mf_Set_PRR_PART_ID_OPTIONS = (ASL_STDF_VOID_INT) GetProcAddress(asl_ptr, "?Set_PRR_PART_ID_OPTIONS@@YAXH@Z");
		mf_Get_PRR_PART_ID_OPTIONS = (ASL_STDF_INT_VOID) GetProcAddress(asl_ptr, "?Get_PRR_PART_ID_OPTIONS@@YAHXZ");

	} catch (...) {ok = false; }

	return ok;
}

int CAslCallbacks::CAslStdf::CPrr::part_id(void)
{
	sendToDebugStream("int CAslCallbacks::CAslStdf::CPrr::part_id(void)", FUNCTION_TRACE);
	if (NULL == mf_Get_PRR_PART_ID_OPTIONS) return 0;

	bool ok = true;
	int l_id = 0;
	try {
		l_id = mf_Get_PRR_PART_ID_OPTIONS();
	} catch (...) { ok = false; }

	return l_id;
}

int CAslCallbacks::CAslStdf::CPrr::part_id(int i)
{
	sendToDebugStream("int CAslCallbacks::CAslStdf::CPrr::part_id(int i)", FUNCTION_TRACE);
	if (NULL == mf_Set_PRR_PART_ID_OPTIONS) return -i;

	bool ok = true;
	try {
		mf_Set_PRR_PART_ID_OPTIONS(i);
	} catch (...) { ok = false; }

	return (ok ? i : -i);
}


///////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////


CAslCallbacks::CAslStdf::CMir::CMir()
{
	sendToDebugStream("CAslCallbacks::CAslStdf::CMir::CMir()", FUNCTION_TRACE);
	mf_Get_MIR_STAT_NUM = NULL;
	mf_Get_MIR_MODE_COD = NULL;
	mf_Get_MIR_RTST_COD = NULL;
	mf_Get_MIR_PROT_COD = NULL;
	mf_Get_MIR_BURN_TIM = NULL;
	mf_Get_MIR_CMOD_COD = NULL;
	mf_Get_MIR_LOT_ID = NULL;
	mf_Get_MIR_PART_TYP = NULL;
	mf_Get_MIR_NODE_NAM = NULL;
	mf_Get_MIR_TSTR_TYP = NULL;
	mf_Get_MIR_JOB_NAM = NULL;
	mf_Get_MIR_JOB_REV = NULL;
	mf_Get_MIR_SBLOT_ID = NULL;
	mf_Get_MIR_OPER_NAM = NULL;
	mf_Get_MIR_EXEC_TYP = NULL;
	mf_Get_MIR_EXEC_VER = NULL;
	mf_Get_MIR_TEST_COD = NULL;
	mf_Get_MIR_TST_TEMP = NULL;
	mf_Get_MIR_USER_TXT = NULL;
	mf_Get_MIR_AUX_FILE = NULL;
	mf_Get_MIR_PKG_TYP = NULL;
	mf_Get_MIR_FAMLY_ID = NULL;
	mf_Get_MIR_DATE_COD = NULL;
	mf_Get_MIR_FACIL_ID = NULL;
	mf_Get_MIR_FLOOR_ID = NULL;
	mf_Get_MIR_PROC_ID = NULL;
	mf_Get_MIR_OPER_FRQ = NULL;
	mf_Get_MIR_SPEC_NAM = NULL;
	mf_Get_MIR_SPEC_VER = NULL;
	mf_Get_MIR_FLOW_ID = NULL;
	mf_Get_MIR_SETUP_ID = NULL;
	mf_Get_MIR_DSGN_REV = NULL;
	mf_Get_MIR_ENG_ID = NULL;
	mf_Get_MIR_ROM_COD = NULL;
	mf_Get_MIR_SERL_NUM = NULL;
	mf_Get_MIR_SUPR_NAM = NULL;

	mf_Set_MIR_STAT_NUM = NULL;
	mf_Set_MIR_MODE_COD = NULL;
	mf_Set_MIR_RTST_COD = NULL;
	mf_Set_MIR_PROT_COD = NULL;
	mf_Set_MIR_BURN_TIM = NULL;
	mf_Set_MIR_CMOD_COD = NULL;
	mf_Set_MIR_LOT_ID = NULL;
	mf_Set_MIR_PART_TYP = NULL;
	mf_Set_MIR_NODE_NAM = NULL;
	mf_Set_MIR_TSTR_TYP = NULL;
	mf_Set_MIR_JOB_NAM = NULL;
	mf_Set_MIR_JOB_REV = NULL;
	mf_Set_MIR_SBLOT_ID = NULL;
	mf_Set_MIR_OPER_NAM = NULL;
	mf_Set_MIR_EXEC_TYP = NULL;
	mf_Set_MIR_EXEC_VER = NULL;
	mf_Set_MIR_TEST_COD = NULL;
	mf_Set_MIR_TST_TEMP = NULL;
	mf_Set_MIR_USER_TXT = NULL;
	mf_Set_MIR_AUX_FILE = NULL;
	mf_Set_MIR_PKG_TYP = NULL;
	mf_Set_MIR_FAMLY_ID = NULL;
	mf_Set_MIR_DATE_COD = NULL;
	mf_Set_MIR_FACIL_ID = NULL;
	mf_Set_MIR_FLOOR_ID = NULL;
	mf_Set_MIR_PROC_ID = NULL;
	mf_Set_MIR_OPER_FRQ = NULL;
	mf_Set_MIR_SPEC_NAM = NULL;
	mf_Set_MIR_SPEC_VER = NULL;
	mf_Set_MIR_FLOW_ID = NULL;
	mf_Set_MIR_SETUP_ID = NULL;
	mf_Set_MIR_DSGN_REV = NULL;
	mf_Set_MIR_ENG_ID = NULL;
	mf_Set_MIR_ROM_COD = NULL;
	mf_Set_MIR_SERL_NUM = NULL;
	mf_Set_MIR_SUPR_NAM = NULL;

    m_lot_id = "";
    m_part_typ = "";
    m_node_nam = "";
    m_tstr_typ = "";
    m_job_nam = "";
    m_job_rev = "";
    m_sblot_id = "";
    m_oper_nam = "";
    m_exec_typ = "";
    m_exec_ver = "";
    m_test_cod = "";
    m_tst_temp = "";
    m_user_txt = "";
    m_aux_file = "";
    m_pkg_typ = "";
    m_family_id = "";
    m_date_cod = "";
    m_facil_id = "";
    m_floor_id = "";
    m_proc_id = "";
    m_oper_frq = "";
    m_spec_nam = "";
    m_spec_ver = "";
    m_flow_id = "";
    m_setup_id = "";
    m_dsgn_rev = "";
    m_eng_id = "";
    m_rom_cod = "";
    m_serl_num = "";
    m_supr_nam = "";

}

CAslCallbacks::CAslStdf::CMir::~CMir()
{
	sendToDebugStream("CAslCallbacks::CAslStdf::CMir::~CMir()", FUNCTION_TRACE);
}

bool CAslCallbacks::CAslStdf::CMir::resetFuncPtrs(HMODULE asl_ptr)
{
	sendToDebugStream("bool CAslCallbacks::CAslStdf::CMir::resetFuncPtrs(HMODULE asl_ptr)", FUNCTION_TRACE);
	bool ok = true;
	try { 
		mf_Get_MIR_STAT_NUM = (ASL_STDF_UCHAR_VOID) GetProcAddress(asl_ptr, "?Get_MIR_STAT_NUM@@YAEXZ");
		mf_Get_MIR_MODE_COD = (ASL_STDF_CHAR_VOID) GetProcAddress(asl_ptr, "?Get_MIR_MODE_COD@@YADXZ");
		mf_Get_MIR_RTST_COD = (ASL_STDF_CHAR_VOID) GetProcAddress(asl_ptr, "?Get_MIR_RTST_COD@@YADXZ");
		mf_Get_MIR_PROT_COD = (ASL_STDF_CHAR_VOID) GetProcAddress(asl_ptr, "?Get_MIR_PROT_COD@@YADXZ");
		mf_Get_MIR_BURN_TIM = (ASL_STDF_USHORT_VOID) GetProcAddress(asl_ptr, "?Get_MIR_BURN_TIM@@YAGXZ");
		mf_Get_MIR_CMOD_COD = (ASL_STDF_CHAR_VOID) GetProcAddress(asl_ptr, "?Get_MIR_CMOD_COD@@YADXZ");

		mf_Get_MIR_LOT_ID = (ASL_STDF_CHAR_P_VOID) GetProcAddress(asl_ptr, "?Get_MIR_LOT_ID@@YAPADXZ");
		mf_Get_MIR_PART_TYP = (ASL_STDF_CHAR_P_VOID) GetProcAddress(asl_ptr, "?Get_MIR_PART_TYP@@YAPADXZ");
		mf_Get_MIR_NODE_NAM = (ASL_STDF_CHAR_P_VOID) GetProcAddress(asl_ptr, "?Get_MIR_NODE_NAM@@YAPADXZ");
		mf_Get_MIR_TSTR_TYP = (ASL_STDF_CHAR_P_VOID) GetProcAddress(asl_ptr, "?Get_MIR_TSTR_TYP@@YAPADXZ");
		mf_Get_MIR_JOB_NAM = (ASL_STDF_CHAR_P_VOID) GetProcAddress(asl_ptr, "?Get_MIR_JOB_NAM@@YAPADXZ");
		mf_Get_MIR_JOB_REV = (ASL_STDF_CHAR_P_VOID) GetProcAddress(asl_ptr, "?Get_MIR_JOB_REV@@YAPADXZ");
		mf_Get_MIR_SBLOT_ID = (ASL_STDF_CHAR_P_VOID) GetProcAddress(asl_ptr, "?Get_MIR_SBLOT_ID@@YAPADXZ");
		mf_Get_MIR_OPER_NAM = (ASL_STDF_CHAR_P_VOID) GetProcAddress(asl_ptr, "?Get_MIR_OPER_NAM@@YAPADXZ");
		mf_Get_MIR_EXEC_TYP = (ASL_STDF_CHAR_P_VOID) GetProcAddress(asl_ptr, "?Get_MIR_EXEC_TYP@@YAPADXZ");
		mf_Get_MIR_EXEC_VER = (ASL_STDF_CHAR_P_VOID) GetProcAddress(asl_ptr, "?Get_MIR_EXEC_VER@@YAPADXZ");
		mf_Get_MIR_TEST_COD = (ASL_STDF_CHAR_P_VOID) GetProcAddress(asl_ptr, "?Get_MIR_TEST_COD@@YAPADXZ");
		mf_Get_MIR_TST_TEMP = (ASL_STDF_CHAR_P_VOID) GetProcAddress(asl_ptr, "?Get_MIR_TST_TEMP@@YAPADXZ");
		mf_Get_MIR_USER_TXT = (ASL_STDF_CHAR_P_VOID) GetProcAddress(asl_ptr, "?Get_MIR_USER_TXT@@YAPADXZ");
		mf_Get_MIR_AUX_FILE = (ASL_STDF_CHAR_P_VOID) GetProcAddress(asl_ptr, "?Get_MIR_AUX_FILE@@YAPADXZ");
		mf_Get_MIR_PKG_TYP = (ASL_STDF_CHAR_P_VOID) GetProcAddress(asl_ptr, "?Get_MIR_PKG_TYP@@YAPADXZ");
		mf_Get_MIR_FAMLY_ID = (ASL_STDF_CHAR_P_VOID) GetProcAddress(asl_ptr, "?Get_MIR_FAMLY_ID@@YAPADXZ");
		mf_Get_MIR_DATE_COD = (ASL_STDF_CHAR_P_VOID) GetProcAddress(asl_ptr, "?Get_MIR_DATE_COD@@YAPADXZ");
		mf_Get_MIR_FACIL_ID = (ASL_STDF_CHAR_P_VOID) GetProcAddress(asl_ptr, "?Get_MIR_FACIL_ID@@YAPADXZ");
		mf_Get_MIR_FLOOR_ID = (ASL_STDF_CHAR_P_VOID) GetProcAddress(asl_ptr, "?Get_MIR_FLOOR_ID@@YAPADXZ");
		mf_Get_MIR_PROC_ID = (ASL_STDF_CHAR_P_VOID) GetProcAddress(asl_ptr, "?Get_MIR_PROC_ID@@YAPADXZ");
		mf_Get_MIR_OPER_FRQ = (ASL_STDF_CHAR_P_VOID) GetProcAddress(asl_ptr, "?Get_MIR_OPER_FRQ@@YAPADXZ");
		mf_Get_MIR_SPEC_NAM = (ASL_STDF_CHAR_P_VOID) GetProcAddress(asl_ptr, "?Get_MIR_SPEC_NAM@@YAPADXZ");
		mf_Get_MIR_SPEC_VER = (ASL_STDF_CHAR_P_VOID) GetProcAddress(asl_ptr, "?Get_MIR_SPEC_VER@@YAPADXZ");
		mf_Get_MIR_FLOW_ID = (ASL_STDF_CHAR_P_VOID) GetProcAddress(asl_ptr, "?Get_MIR_FLOW_ID@@YAPADXZ");
		mf_Get_MIR_SETUP_ID = (ASL_STDF_CHAR_P_VOID) GetProcAddress(asl_ptr, "?Get_MIR_SETUP_ID@@YAPADXZ");
		mf_Get_MIR_DSGN_REV = (ASL_STDF_CHAR_P_VOID) GetProcAddress(asl_ptr, "?Get_MIR_DSGN_REV@@YAPADXZ");
		mf_Get_MIR_ENG_ID = (ASL_STDF_CHAR_P_VOID) GetProcAddress(asl_ptr, "?Get_MIR_ENG_ID@@YAPADXZ");
		mf_Get_MIR_ROM_COD = (ASL_STDF_CHAR_P_VOID) GetProcAddress(asl_ptr, "?Get_MIR_ROM_COD@@YAPADXZ");
		mf_Get_MIR_SERL_NUM = (ASL_STDF_CHAR_P_VOID) GetProcAddress(asl_ptr, "?Get_MIR_SERL_NUM@@YAPADXZ");
		mf_Get_MIR_SUPR_NAM = (ASL_STDF_CHAR_P_VOID) GetProcAddress(asl_ptr, "?Get_MIR_SUPR_NAM@@YAPADXZ");

		mf_Set_MIR_STAT_NUM = (ASL_STDF_VOID_UCHAR) GetProcAddress(asl_ptr, "?Set_MIR_STAT_NUM@@YAXE@Z");
		mf_Set_MIR_MODE_COD = (ASL_STDF_VOID_CHAR) GetProcAddress(asl_ptr, "?Set_MIR_MODE_COD@@YAXD@Z");
		mf_Set_MIR_RTST_COD = (ASL_STDF_VOID_CHAR) GetProcAddress(asl_ptr, "?Set_MIR_RTST_COD@@YAXD@Z");
		mf_Set_MIR_PROT_COD = (ASL_STDF_VOID_CHAR) GetProcAddress(asl_ptr, "?Set_MIR_PROT_COD@@YAXD@Z");
		mf_Set_MIR_BURN_TIM = (ASL_STDF_VOID_USHORT) GetProcAddress(asl_ptr, "?Set_MIR_BURN_TIM@@YAXG@Z");
		mf_Set_MIR_CMOD_COD = (ASL_STDF_VOID_CHAR) GetProcAddress(asl_ptr, "?Set_MIR_CMOD_COD@@YAXD@Z");

		mf_Set_MIR_LOT_ID = (ASL_STDF_VOID_CHAR_P) GetProcAddress(asl_ptr, "?Set_MIR_LOT_ID@@YAXPAD@Z");
		mf_Set_MIR_PART_TYP = (ASL_STDF_VOID_CHAR_P) GetProcAddress(asl_ptr, "?Set_MIR_PART_TYP@@YAXPAD@Z");
		mf_Set_MIR_NODE_NAM = (ASL_STDF_VOID_CHAR_P) GetProcAddress(asl_ptr, "?Set_MIR_NODE_NAM@@YAXPAD@Z");
		mf_Set_MIR_TSTR_TYP = (ASL_STDF_VOID_CHAR_P) GetProcAddress(asl_ptr, "?Set_MIR_TSTR_TYP@@YAXPAD@Z");
		mf_Set_MIR_JOB_NAM = (ASL_STDF_VOID_CHAR_P) GetProcAddress(asl_ptr, "?Set_MIR_JOB_NAM@@YAXPAD@Z");
		mf_Set_MIR_JOB_REV = (ASL_STDF_VOID_CHAR_P) GetProcAddress(asl_ptr, "?Set_MIR_JOB_REV@@YAXPAD@Z");
		mf_Set_MIR_SBLOT_ID = (ASL_STDF_VOID_CHAR_P) GetProcAddress(asl_ptr, "?Set_MIR_SBLOT_ID@@YAXPAD@Z");
		mf_Set_MIR_OPER_NAM = (ASL_STDF_VOID_CHAR_P) GetProcAddress(asl_ptr, "?Set_MIR_OPER_NAM@@YAXPAD@Z");
		mf_Set_MIR_EXEC_TYP = (ASL_STDF_VOID_CHAR_P) GetProcAddress(asl_ptr, "?Set_MIR_EXEC_TYP@@YAXPAD@Z");
		mf_Set_MIR_EXEC_VER = (ASL_STDF_VOID_CHAR_P) GetProcAddress(asl_ptr, "?Set_MIR_EXEC_VER@@YAXPAD@Z");
		mf_Set_MIR_TEST_COD = (ASL_STDF_VOID_CHAR_P) GetProcAddress(asl_ptr, "?Set_MIR_TEST_COD@@YAXPAD@Z");
		mf_Set_MIR_TST_TEMP = (ASL_STDF_VOID_CHAR_P) GetProcAddress(asl_ptr, "?Set_MIR_TST_TEMP@@YAXPAD@Z");
		mf_Set_MIR_USER_TXT = (ASL_STDF_VOID_CHAR_P) GetProcAddress(asl_ptr, "?Set_MIR_USER_TXT@@YAXPAD@Z");
		mf_Set_MIR_AUX_FILE = (ASL_STDF_VOID_CHAR_P) GetProcAddress(asl_ptr, "?Set_MIR_AUX_FILE@@YAXPAD@Z");
		mf_Set_MIR_PKG_TYP = (ASL_STDF_VOID_CHAR_P) GetProcAddress(asl_ptr, "?Set_MIR_PKG_TYP@@YAXPAD@Z");
		mf_Set_MIR_FAMLY_ID = (ASL_STDF_VOID_CHAR_P) GetProcAddress(asl_ptr, "?Set_MIR_FAMLY_ID@@YAXPAD@Z");
		mf_Set_MIR_DATE_COD = (ASL_STDF_VOID_CHAR_P) GetProcAddress(asl_ptr, "?Set_MIR_DATE_COD@@YAXPAD@Z");
		mf_Set_MIR_FACIL_ID = (ASL_STDF_VOID_CHAR_P) GetProcAddress(asl_ptr, "?Set_MIR_FACIL_ID@@YAXPAD@Z");
		mf_Set_MIR_FLOOR_ID = (ASL_STDF_VOID_CHAR_P) GetProcAddress(asl_ptr, "?Set_MIR_FLOOR_ID@@YAXPAD@Z");
		mf_Set_MIR_PROC_ID = (ASL_STDF_VOID_CHAR_P) GetProcAddress(asl_ptr, "?Set_MIR_PROC_ID@@YAXPAD@Z");
		mf_Set_MIR_OPER_FRQ = (ASL_STDF_VOID_CHAR_P) GetProcAddress(asl_ptr, "?Set_MIR_OPER_FRQ@@YAXPAD@Z");
		mf_Set_MIR_SPEC_NAM = (ASL_STDF_VOID_CHAR_P) GetProcAddress(asl_ptr, "?Set_MIR_SPEC_NAM@@YAXPAD@Z");
		mf_Set_MIR_SPEC_VER = (ASL_STDF_VOID_CHAR_P) GetProcAddress(asl_ptr, "?Set_MIR_SPEC_VER@@YAXPAD@Z");
		mf_Set_MIR_FLOW_ID = (ASL_STDF_VOID_CHAR_P) GetProcAddress(asl_ptr, "?Set_MIR_FLOW_ID@@YAXPAD@Z");
		mf_Set_MIR_SETUP_ID = (ASL_STDF_VOID_CHAR_P) GetProcAddress(asl_ptr, "?Set_MIR_SETUP_ID@@YAXPAD@Z");
		mf_Set_MIR_DSGN_REV = (ASL_STDF_VOID_CHAR_P) GetProcAddress(asl_ptr, "?Set_MIR_DSGN_REV@@YAXPAD@Z");
		mf_Set_MIR_ENG_ID = (ASL_STDF_VOID_CHAR_P) GetProcAddress(asl_ptr, "?Set_MIR_ENG_ID@@YAXPAD@Z");
		mf_Set_MIR_ROM_COD = (ASL_STDF_VOID_CHAR_P) GetProcAddress(asl_ptr, "?Set_MIR_ROM_COD@@YAXPAD@Z");
		mf_Set_MIR_SERL_NUM = (ASL_STDF_VOID_CHAR_P) GetProcAddress(asl_ptr, "?Set_MIR_SERL_NUM@@YAXPAD@Z");
		mf_Set_MIR_SUPR_NAM = (ASL_STDF_VOID_CHAR_P) GetProcAddress(asl_ptr, "?Set_MIR_SUPR_NAM@@YAXPAD@Z");

	} catch (...) {ok = false; }

	return ok;
}

unsigned char CAslCallbacks::CAslStdf::CMir::stat_num(void)
{
	sendToDebugStream("unsigned char CAslCallbacks::CAslStdf::CMir::stat_num(void)", FUNCTION_TRACE);
	if (NULL == mf_Get_MIR_STAT_NUM) return '\0';

	bool ok = true;
	unsigned char l_uc = 0;
	try {
		l_uc = mf_Get_MIR_STAT_NUM();
	} catch (...) { ok = false; }

	return (ok ? l_uc : '\0');
}

unsigned char CAslCallbacks::CAslStdf::CMir::stat_num(unsigned char uc)
{
	sendToDebugStream("unsigned char CAslCallbacks::CAslStdf::CMir::stat_num(unsigned char uc)", FUNCTION_TRACE);
	if (NULL == mf_Set_MIR_STAT_NUM) return '\0';

	bool ok = true;
	try {
		mf_Set_MIR_STAT_NUM(uc);
	} catch (...) { ok = false; }

	return (ok ? uc : '\0');
}

char CAslCallbacks::CAslStdf::CMir::mode_cod(void)
{
	sendToDebugStream("char CAslCallbacks::CAslStdf::CMir::mode_cod(void)", FUNCTION_TRACE);
	if (NULL == mf_Get_MIR_MODE_COD) return ' ';

	bool ok = true;
	 char l_c = 0;
	try {
		l_c = mf_Get_MIR_MODE_COD();
	} catch (...) { ok = false; }

	return (ok ? l_c : ' ');
}

char CAslCallbacks::CAslStdf::CMir::mode_cod(char c)
{
	sendToDebugStream("char CAslCallbacks::CAslStdf::CMir::mode_cod(char c)", FUNCTION_TRACE);
	if (NULL == mf_Set_MIR_MODE_COD) return ' ';

	bool ok = true;
	try {
		mf_Set_MIR_MODE_COD(c);
	} catch (...) { ok = false; }

	return (ok ? c : ' ');
}

char CAslCallbacks::CAslStdf::CMir::rtst_cod(void)
{
	sendToDebugStream("char CAslCallbacks::CAslStdf::CMir::rtst_cod(void)", FUNCTION_TRACE);
	if (NULL == mf_Get_MIR_RTST_COD) return ' ';

	bool ok = true;
	char l_c = 0;
	try {
		l_c = mf_Get_MIR_RTST_COD();
	} catch (...) { ok = false; }

	return (ok ? l_c : ' ');
}

char CAslCallbacks::CAslStdf::CMir::rtst_cod(char c)
{
	sendToDebugStream("char CAslCallbacks::CAslStdf::CMir::rtst_cod(char c)", FUNCTION_TRACE);
	if (NULL == mf_Set_MIR_RTST_COD) return ' ';

	bool ok = true;
	try {
		mf_Set_MIR_RTST_COD(c);
	} catch (...) { ok = false; }

	return (ok ? c : ' ');
}

char CAslCallbacks::CAslStdf::CMir::prot_cod(void)
{
	sendToDebugStream("char CAslCallbacks::CAslStdf::CMir::prot_cod(void)", FUNCTION_TRACE);
	if (NULL == mf_Get_MIR_PROT_COD) return ' ';

	bool ok = true;
	 char l_c = 0;
	try {
		l_c = mf_Get_MIR_PROT_COD();
	} catch (...) { ok = false; }

	return (ok ? l_c : ' ');
}

char CAslCallbacks::CAslStdf::CMir::prot_cod(char c)
{
	sendToDebugStream("char CAslCallbacks::CAslStdf::CMir::prot_cod(char c)", FUNCTION_TRACE);
	if (NULL == mf_Set_MIR_PROT_COD) return ' ';

	bool ok = true;
	try {
		mf_Set_MIR_PROT_COD(c);
	} catch (...) { ok = false; }

	return (ok ? c : ' ');
}

unsigned short CAslCallbacks::CAslStdf::CMir::burn_tim(void)
{
	sendToDebugStream("unsigned short CAslCallbacks::CAslStdf::CMir::burn_tim(void)", FUNCTION_TRACE);
	if (NULL == mf_Get_MIR_BURN_TIM) return 65535;

	bool ok = true;
	unsigned short l_us = 0;
	try {
		l_us = mf_Get_MIR_BURN_TIM();
	} catch (...) { ok = false; }

	return (ok ? l_us : 65535);
}

unsigned short CAslCallbacks::CAslStdf::CMir::burn_tim(unsigned short us)
{
	sendToDebugStream("unsigned short CAslCallbacks::CAslStdf::CMir::burn_tim(unsigned short us)", FUNCTION_TRACE);
	if (NULL == mf_Set_MIR_BURN_TIM) return 65535;

	bool ok = true;
	try {
		mf_Set_MIR_BURN_TIM(us);
	} catch (...) { ok = false; }

	return (ok ? us : 65535);
}

char CAslCallbacks::CAslStdf::CMir::cmod_cod(void)
{
	sendToDebugStream("char CAslCallbacks::CAslStdf::CMir::cmod_cod(void)", FUNCTION_TRACE);
	if (NULL == mf_Get_MIR_CMOD_COD) return ' ';

	bool ok = true;
	 char l_c = 0;
	try {
		l_c = mf_Get_MIR_CMOD_COD();
	} catch (...) { ok = false; }

	return (ok ? l_c : ' ');
}

char CAslCallbacks::CAslStdf::CMir::cmod_cod(char c)
{
	sendToDebugStream("char CAslCallbacks::CAslStdf::CMir::cmod_cod(char c)", FUNCTION_TRACE);
	if (NULL == mf_Set_MIR_CMOD_COD) return ' ';

	bool ok = true;
	try {
		mf_Set_MIR_CMOD_COD(c);
	} catch (...) { ok = false; }

	return (ok ? c : ' ');
}

const std::string& CAslCallbacks::CAslStdf::CMir::lot_id(void)
{
	sendToDebugStream("const std::string& CAslCallbacks::CAslStdf::CMir::lot_id(void)", FUNCTION_TRACE);
	if (NULL == mf_Get_MIR_LOT_ID) return g_emptyString;

	bool ok = true;
	try {
		STRING l_str;
		l_str = mf_Get_MIR_LOT_ID();
		m_lot_id = l_str;
	} catch (...) { ok = false; }

	return (ok ? m_lot_id : g_emptyString);
}


const std::string& CAslCallbacks::CAslStdf::CMir::lot_id(const std::string& str)
{
	sendToDebugStream("const std::string& CAslCallbacks::CAslStdf::CMir::lot_id(const std::string& str)", FUNCTION_TRACE);
	if (NULL == mf_Set_MIR_LOT_ID) return g_emptyString;

	char *l_str = NULL;
	bool ok = true;

	try {
		l_str = copyFrom(str); // try block will catch errors.
		mf_Set_MIR_LOT_ID(l_str);
		m_lot_id = str;
	} catch (...) { ok = false; }

	if (l_str) delete l_str;

	return (ok ? m_lot_id : g_emptyString);
}

const std::string& CAslCallbacks::CAslStdf::CMir::part_typ(void)
{
	sendToDebugStream("const std::string& CAslCallbacks::CAslStdf::CMir::part_typ(void)", FUNCTION_TRACE);
	if (NULL == mf_Get_MIR_PART_TYP) return g_emptyString;

	bool ok = true;
	try {
		STRING l_str;
		l_str = mf_Get_MIR_PART_TYP();
		m_part_typ = l_str;
	} catch (...) { ok = false; }

	return (ok ? m_part_typ : g_emptyString);
}

const std::string& CAslCallbacks::CAslStdf::CMir::part_typ(const std::string& str)
{
	sendToDebugStream("const std::string& CAslCallbacks::CAslStdf::CMir::part_typ(const std::string& str)", FUNCTION_TRACE);
	if (NULL == mf_Set_MIR_PART_TYP) return g_emptyString;

	char *l_str = NULL;
	bool ok = true;

	try {
		l_str = copyFrom(str); // try block will catch errors.
		mf_Set_MIR_PART_TYP(l_str);
		m_part_typ = str;
	} catch (...) { ok = false; }

	if (l_str) delete l_str;

	return (ok ? m_part_typ : g_emptyString);
}

const std::string& CAslCallbacks::CAslStdf::CMir::node_nam(void)
{
	sendToDebugStream("const std::string& CAslCallbacks::CAslStdf::CMir::node_nam(void)", FUNCTION_TRACE);
	if (NULL == mf_Get_MIR_NODE_NAM) return g_emptyString;

	bool ok = true;
	try {
		STRING l_str;
		l_str = mf_Get_MIR_NODE_NAM();
		m_node_nam = l_str;
	} catch (...) { ok = false; }

	return (ok ? m_node_nam : g_emptyString);
}

const std::string& CAslCallbacks::CAslStdf::CMir::node_nam(const std::string& str)
{
	sendToDebugStream("const std::string& CAslCallbacks::CAslStdf::CMir::node_nam(const std::string& str)", FUNCTION_TRACE);
	if (NULL == mf_Set_MIR_NODE_NAM) return g_emptyString;

	char *l_str = NULL;
	bool ok = true;

	try {
		l_str = copyFrom(str); // try block will catch errors.
		mf_Set_MIR_NODE_NAM(l_str);
		m_node_nam = str;
	} catch (...) { ok = false; }

	if (l_str) delete l_str;

	return (ok ? m_node_nam : g_emptyString);
}

const std::string& CAslCallbacks::CAslStdf::CMir::tstr_typ(void)
{
	sendToDebugStream("const std::string& CAslCallbacks::CAslStdf::CMir::tstr_typ(void)", FUNCTION_TRACE);
	if (NULL == mf_Get_MIR_TSTR_TYP) return g_emptyString;

	bool ok = true;
	try {
		STRING l_str;
		l_str = mf_Get_MIR_TSTR_TYP();
		m_tstr_typ = l_str;
	} catch (...) { ok = false; }

	return (ok ? m_tstr_typ : g_emptyString);
}

const std::string& CAslCallbacks::CAslStdf::CMir::tstr_typ(const std::string& str)
{
	sendToDebugStream("const std::string& CAslCallbacks::CAslStdf::CMir::tstr_typ(const std::string& str)", FUNCTION_TRACE);
	if (NULL == mf_Set_MIR_TSTR_TYP) return g_emptyString;

	char *l_str = NULL;
	bool ok = true;

	try {
		l_str = copyFrom(str); // try block will catch errors.
		mf_Set_MIR_TSTR_TYP(l_str);
		m_tstr_typ = str;
	} catch (...) { ok = false; }

	if (l_str) delete l_str;

	return (ok ? m_tstr_typ : g_emptyString);
}

const std::string& CAslCallbacks::CAslStdf::CMir::job_nam(void)
{
	sendToDebugStream("const std::string& CAslCallbacks::CAslStdf::CMir::job_nam(void)", FUNCTION_TRACE);
	if (NULL == mf_Get_MIR_JOB_NAM) return g_emptyString;

	bool ok = true;
	try {
		STRING l_str;
		l_str = mf_Get_MIR_JOB_NAM();
		m_job_nam = l_str;
	} catch (...) { ok = false; }

	return (ok ? m_job_nam : g_emptyString);
}

const std::string& CAslCallbacks::CAslStdf::CMir::job_nam(const std::string& str)
{
	sendToDebugStream("const std::string& CAslCallbacks::CAslStdf::CMir::job_nam(const std::string& str)", FUNCTION_TRACE);
	if (NULL == mf_Set_MIR_JOB_NAM) return g_emptyString;

	char *l_str = NULL;
	bool ok = true;

	try {
		l_str = copyFrom(str); // try block will catch errors.
		mf_Set_MIR_JOB_NAM(l_str);
		m_job_nam = str;
	} catch (...) { ok = false; }

	if (l_str) delete l_str;

	return (ok ? m_job_nam : g_emptyString);
}

const std::string& CAslCallbacks::CAslStdf::CMir::job_rev(void)
{
	sendToDebugStream("const std::string& CAslCallbacks::CAslStdf::CMir::job_rev(void)", FUNCTION_TRACE);
	if (NULL == mf_Get_MIR_JOB_REV) return g_emptyString;

	bool ok = true;
	try {
		STRING l_str;
		l_str = mf_Get_MIR_JOB_REV();
		m_job_rev = l_str;
	} catch (...) { ok = false; }

	return (ok ? m_job_rev : g_emptyString);
}

const std::string& CAslCallbacks::CAslStdf::CMir::job_rev(const std::string& str)
{
	sendToDebugStream("const std::string& CAslCallbacks::CAslStdf::CMir::job_rev(const std::string& str)", FUNCTION_TRACE);
	if (NULL == mf_Set_MIR_JOB_REV) return g_emptyString;

	char *l_str = NULL;
	bool ok = true;

	try {
		l_str = copyFrom(str); // try block will catch errors.
		mf_Set_MIR_JOB_REV(l_str);
		m_job_rev = str;
	} catch (...) { ok = false; }

	if (l_str) delete l_str;

	return (ok ? m_job_rev : g_emptyString);
}

const std::string& CAslCallbacks::CAslStdf::CMir::sblot_id(void)
{
	sendToDebugStream("const std::string& CAslCallbacks::CAslStdf::CMir::sblot_id(void)", FUNCTION_TRACE);
	if (NULL == mf_Get_MIR_SBLOT_ID) return g_emptyString;

	bool ok = true;
	try {
		STRING l_str;
		l_str = mf_Get_MIR_SBLOT_ID();
		m_sblot_id = l_str;
	} catch (...) { ok = false; }

	return (ok ? m_sblot_id : g_emptyString);
}

const std::string& CAslCallbacks::CAslStdf::CMir::sblot_id(const std::string& str)
{
	sendToDebugStream("const std::string& CAslCallbacks::CAslStdf::CMir::sblot_id(const std::string& str)", FUNCTION_TRACE);
	if (NULL == mf_Set_MIR_SBLOT_ID) return g_emptyString;

	char *l_str = NULL;
	bool ok = true;

	try {
		l_str = copyFrom(str); // try block will catch errors.
		mf_Set_MIR_SBLOT_ID(l_str);
		m_sblot_id = str;
	} catch (...) { ok = false; }

	if (l_str) delete l_str;

	return (ok ? m_sblot_id : g_emptyString);
}

const std::string& CAslCallbacks::CAslStdf::CMir::oper_nam(void)
{
	sendToDebugStream("const std::string& CAslCallbacks::CAslStdf::CMir::oper_nam(void)", FUNCTION_TRACE);
	if (NULL == mf_Get_MIR_OPER_NAM) return g_emptyString;

	bool ok = true;
	try {
		STRING l_str;
		l_str = mf_Get_MIR_OPER_NAM();
		m_oper_nam = l_str;
	} catch (...) { ok = false; }

	return (ok ? m_oper_nam : g_emptyString);
}

const std::string& CAslCallbacks::CAslStdf::CMir::oper_nam(const std::string& str)
{
	sendToDebugStream("const std::string& CAslCallbacks::CAslStdf::CMir::oper_nam(const std::string& str)", FUNCTION_TRACE);
	if (NULL == mf_Set_MIR_OPER_NAM) return g_emptyString;

	char *l_str = NULL;
	bool ok = true;

	try {
		l_str = copyFrom(str); // try block will catch errors.
		mf_Set_MIR_OPER_NAM(l_str);
		m_oper_nam = str;
	} catch (...) { ok = false; }

	if (l_str) delete l_str;

	return (ok ? m_oper_nam : g_emptyString);
}

const std::string& CAslCallbacks::CAslStdf::CMir::exec_typ(void)
{
	sendToDebugStream("const std::string& CAslCallbacks::CAslStdf::CMir::exec_typ(void)", FUNCTION_TRACE);
	if (NULL == mf_Get_MIR_EXEC_TYP) return g_emptyString;

	bool ok = true;
	try {
		STRING l_str;
		l_str = mf_Get_MIR_EXEC_TYP();
		m_exec_typ = l_str;
	} catch (...) { ok = false; }

	return (ok ? m_exec_typ : g_emptyString);
}

const std::string& CAslCallbacks::CAslStdf::CMir::exec_typ(const std::string& str)
{
	sendToDebugStream("const std::string& CAslCallbacks::CAslStdf::CMir::exec_typ(const std::string& str)", FUNCTION_TRACE);
	if (NULL == mf_Set_MIR_EXEC_TYP) return g_emptyString;

	char *l_str = NULL;
	bool ok = true;

	try {
		l_str = copyFrom(str); // try block will catch errors.
		mf_Set_MIR_EXEC_TYP(l_str);
		m_exec_typ = str;
	} catch (...) { ok = false; }

	if (l_str) delete l_str;

	return (ok ? m_exec_typ : g_emptyString);
}

const std::string& CAslCallbacks::CAslStdf::CMir::exec_ver(void)
{
	sendToDebugStream("const std::string& CAslCallbacks::CAslStdf::CMir::exec_ver(void)", FUNCTION_TRACE);
	if (NULL == mf_Get_MIR_EXEC_VER) return g_emptyString;

	bool ok = true;
	try {
		STRING l_str;
		l_str = mf_Get_MIR_EXEC_VER();
		m_exec_ver = l_str;
	} catch (...) { ok = false; }

	return (ok ? m_exec_ver : g_emptyString);
}

const std::string& CAslCallbacks::CAslStdf::CMir::exec_ver(const std::string& str)
{
	sendToDebugStream("const std::string& CAslCallbacks::CAslStdf::CMir::exec_ver(const std::string& str)", FUNCTION_TRACE);
	if (NULL == mf_Set_MIR_EXEC_VER) return g_emptyString;

	char *l_str = NULL;
	bool ok = true;

	try {
		l_str = copyFrom(str); // try block will catch errors.
		mf_Set_MIR_EXEC_VER(l_str);
		m_exec_ver = str;
	} catch (...) { ok = false; }

	if (l_str) delete l_str;

	return (ok ? m_exec_ver : g_emptyString);
}

const std::string& CAslCallbacks::CAslStdf::CMir::test_cod(void)
{
	sendToDebugStream("const std::string& CAslCallbacks::CAslStdf::CMir::test_cod(void)", FUNCTION_TRACE);
	if (NULL == mf_Get_MIR_TEST_COD) return g_emptyString;

	bool ok = true;
	try {
		STRING l_str;
		l_str = mf_Get_MIR_TEST_COD();
		m_test_cod = l_str;
	} catch (...) { ok = false; }

	return (ok ? m_test_cod : g_emptyString);
}

const std::string& CAslCallbacks::CAslStdf::CMir::test_cod(const std::string& str)
{
	sendToDebugStream("const std::string& CAslCallbacks::CAslStdf::CMir::test_cod(const std::string& str)", FUNCTION_TRACE);
	if (NULL == mf_Set_MIR_TEST_COD) return g_emptyString;

	char *l_str = NULL;
	bool ok = true;

	try {
		l_str = copyFrom(str); // try block will catch errors.
		mf_Set_MIR_TEST_COD(l_str);
		m_test_cod = str;
	} catch (...) { ok = false; }

	if (l_str) delete l_str;

	return (ok ? m_test_cod : g_emptyString);
}

const std::string& CAslCallbacks::CAslStdf::CMir::tst_temp(void)
{
	sendToDebugStream("const std::string& CAslCallbacks::CAslStdf::CMir::tst_temp(void)", FUNCTION_TRACE);
	if (NULL == mf_Get_MIR_TST_TEMP) return g_emptyString;

	bool ok = true;
	try {
		STRING l_str;
		l_str = mf_Get_MIR_TST_TEMP();
		m_tst_temp = l_str;
	} catch (...) { ok = false; }

	return (ok ? m_tst_temp : g_emptyString);
}

const std::string& CAslCallbacks::CAslStdf::CMir::tst_temp(const std::string& str)
{
	sendToDebugStream("const std::string& CAslCallbacks::CAslStdf::CMir::tst_temp(const std::string& str)", FUNCTION_TRACE);
	if (NULL == mf_Set_MIR_TST_TEMP) return g_emptyString;

	char *l_str = NULL;
	bool ok = true;

	try {
		l_str = copyFrom(str); // try block will catch errors.
		mf_Set_MIR_TST_TEMP(l_str);
		m_tst_temp = str;
	} catch (...) { ok = false; }

	if (l_str) delete l_str;

	return (ok ? m_tst_temp : g_emptyString);
}

const std::string& CAslCallbacks::CAslStdf::CMir::user_txt(void)
{
	sendToDebugStream("const std::string& CAslCallbacks::CAslStdf::CMir::user_txt(void)", FUNCTION_TRACE);
	if (NULL == mf_Get_MIR_USER_TXT) return g_emptyString;

	bool ok = true;
	try {
		STRING l_str;
		l_str = mf_Get_MIR_USER_TXT();
		m_user_txt = l_str;
	} catch (...) { ok = false; }

	return (ok ? m_user_txt : g_emptyString);
}

const std::string& CAslCallbacks::CAslStdf::CMir::user_txt(const std::string& str)
{
	sendToDebugStream("const std::string& CAslCallbacks::CAslStdf::CMir::user_txt(const std::string& str)", FUNCTION_TRACE);
	if (NULL == mf_Set_MIR_USER_TXT) return g_emptyString;

	char *l_str = NULL;
	bool ok = true;

	try {
		l_str = copyFrom(str); // try block will catch errors.
		mf_Set_MIR_USER_TXT(l_str);
		m_user_txt = str;
	} catch (...) { ok = false; }

	if (l_str) delete l_str;

	return (ok ? m_user_txt : g_emptyString);
}

const std::string& CAslCallbacks::CAslStdf::CMir::aux_file(void)
{
	sendToDebugStream("const std::string& CAslCallbacks::CAslStdf::CMir::aux_file(void)", FUNCTION_TRACE);
	if (NULL == mf_Get_MIR_AUX_FILE) return g_emptyString;

	bool ok = true;
	try {
		STRING l_str;
		l_str = mf_Get_MIR_AUX_FILE();
		m_aux_file = l_str;
	} catch (...) { ok = false; }

	return (ok ? m_aux_file : g_emptyString);
}

const std::string& CAslCallbacks::CAslStdf::CMir::aux_file(const std::string& str)
{
	sendToDebugStream("const std::string& CAslCallbacks::CAslStdf::CMir::aux_file(const std::string& str)", FUNCTION_TRACE);
	if (NULL == mf_Set_MIR_AUX_FILE) return g_emptyString;

	char *l_str = NULL;
	bool ok = true;

	try {
		l_str = copyFrom(str); // try block will catch errors.
		mf_Set_MIR_AUX_FILE(l_str);
		m_aux_file = str;
	} catch (...) { ok = false; }

	if (l_str) delete l_str;

	return (ok ? m_aux_file : g_emptyString);
}

const std::string& CAslCallbacks::CAslStdf::CMir::pkg_typ(void)
{
	sendToDebugStream("const std::string& CAslCallbacks::CAslStdf::CMir::pkg_typ(void)", FUNCTION_TRACE);
	if (NULL == mf_Get_MIR_PKG_TYP) return g_emptyString;

	bool ok = true;
	try {
		STRING l_str;
		l_str = mf_Get_MIR_PKG_TYP();
		m_pkg_typ = l_str;
	} catch (...) { ok = false; }

	return (ok ? m_pkg_typ : g_emptyString);
}

const std::string& CAslCallbacks::CAslStdf::CMir::pkg_typ(const std::string& str)
{
	sendToDebugStream("const std::string& CAslCallbacks::CAslStdf::CMir::pkg_typ(const std::string& str)", FUNCTION_TRACE);
	if (NULL == mf_Set_MIR_PKG_TYP) return g_emptyString;

	char *l_str = NULL;
	bool ok = true;

	try {
		l_str = copyFrom(str); // try block will catch errors.
		mf_Set_MIR_PKG_TYP(l_str);
		m_pkg_typ = str;
	} catch (...) { ok = false; }

	if (l_str) delete l_str;

	return (ok ? m_pkg_typ : g_emptyString);
}

const std::string& CAslCallbacks::CAslStdf::CMir::family_id(void)
{
	sendToDebugStream("const std::string& CAslCallbacks::CAslStdf::CMir::family_id(void)", FUNCTION_TRACE);
	if (NULL == mf_Get_MIR_FAMLY_ID) return g_emptyString;

	bool ok = true;
	try {
		STRING l_str;
		l_str = mf_Get_MIR_FAMLY_ID();
		m_family_id = l_str;
	} catch (...) { ok = false; }

	return (ok ? m_family_id : g_emptyString);
}

const std::string& CAslCallbacks::CAslStdf::CMir::family_id(const std::string& str)
{
	sendToDebugStream("const std::string& CAslCallbacks::CAslStdf::CMir::family_id(const std::string& str)", FUNCTION_TRACE);
	if (NULL == mf_Set_MIR_FAMLY_ID) return g_emptyString;

	char *l_str = NULL;
	bool ok = true;

	try {
		l_str = copyFrom(str); // try block will catch errors.
		mf_Set_MIR_FAMLY_ID(l_str);
		m_family_id = str;
	} catch (...) { ok = false; }

	if (l_str) delete l_str;

	return (ok ? m_family_id : g_emptyString);
}

const std::string& CAslCallbacks::CAslStdf::CMir::date_cod(void)
{
	sendToDebugStream("const std::string& CAslCallbacks::CAslStdf::CMir::date_cod(void)", FUNCTION_TRACE);
	if (NULL == mf_Get_MIR_DATE_COD) return g_emptyString;

	bool ok = true;
	try {
		STRING l_str;
		l_str = mf_Get_MIR_DATE_COD();
		m_date_cod = l_str;
	} catch (...) { ok = false; }

	return (ok ? m_date_cod : g_emptyString);
}

const std::string& CAslCallbacks::CAslStdf::CMir::date_cod(const std::string& str)
{
	sendToDebugStream("const std::string& CAslCallbacks::CAslStdf::CMir::date_cod(const std::string& str)", FUNCTION_TRACE);
	if (NULL == mf_Set_MIR_DATE_COD) return g_emptyString;

	char *l_str = NULL;
	bool ok = true;

	try {
		l_str = copyFrom(str); // try block will catch errors.
		mf_Set_MIR_DATE_COD(l_str);
		m_date_cod = str;
	} catch (...) { ok = false; }

	if (l_str) delete l_str;

	return (ok ? m_date_cod : g_emptyString);
}

const std::string& CAslCallbacks::CAslStdf::CMir::facil_id(void)
{
	sendToDebugStream("const std::string& CAslCallbacks::CAslStdf::CMir::facil_id(void)", FUNCTION_TRACE);
	if (NULL == mf_Get_MIR_FACIL_ID) return g_emptyString;

	bool ok = true;
	try {
		STRING l_str;
		l_str = mf_Get_MIR_FACIL_ID();
		m_facil_id = l_str;
	} catch (...) { ok = false; }

	return (ok ? m_facil_id : g_emptyString);
}

const std::string& CAslCallbacks::CAslStdf::CMir::facil_id(const std::string& str)
{
	sendToDebugStream("const std::string& CAslCallbacks::CAslStdf::CMir::facil_id(const std::string& str)", FUNCTION_TRACE);
	if (NULL == mf_Set_MIR_FACIL_ID) return g_emptyString;

	char *l_str = NULL;
	bool ok = true;

	try {
		l_str = copyFrom(str); // try block will catch errors.
		mf_Set_MIR_FACIL_ID(l_str);
		m_facil_id = str;
	} catch (...) { ok = false; }

	if (l_str) delete l_str;

	return (ok ? m_facil_id : g_emptyString);
}

const std::string& CAslCallbacks::CAslStdf::CMir::floor_id(void)
{
	sendToDebugStream("const std::string& CAslCallbacks::CAslStdf::CMir::floor_id(void)", FUNCTION_TRACE);
	if (NULL == mf_Get_MIR_FLOOR_ID) return g_emptyString;

	bool ok = true;
	try {
		STRING l_str;
		l_str = mf_Get_MIR_FLOOR_ID();
		m_floor_id = l_str;
	} catch (...) { ok = false; }

	return (ok ? m_floor_id : g_emptyString);
}

const std::string& CAslCallbacks::CAslStdf::CMir::floor_id(const std::string& str)
{
	sendToDebugStream("const std::string& CAslCallbacks::CAslStdf::CMir::floor_id(const std::string& str)", FUNCTION_TRACE);
	if (NULL == mf_Set_MIR_FLOOR_ID) return g_emptyString;

	char *l_str = NULL;
	bool ok = true;

	try {
		l_str = copyFrom(str); // try block will catch errors.
		mf_Set_MIR_FLOOR_ID(l_str);
		m_floor_id = str;
	} catch (...) { ok = false; }

	if (l_str) delete l_str;

	return (ok ? m_floor_id : g_emptyString);
}

const std::string& CAslCallbacks::CAslStdf::CMir::proc_id(void)
{
	sendToDebugStream("const std::string& CAslCallbacks::CAslStdf::CMir::proc_id(void)", FUNCTION_TRACE);
	if (NULL == mf_Get_MIR_PROC_ID) return g_emptyString;

	bool ok = true;
	try {
		STRING l_str;
		l_str = mf_Get_MIR_PROC_ID();
		m_proc_id = l_str;
	} catch (...) { ok = false; }

	return (ok ? m_proc_id : g_emptyString);
}

const std::string& CAslCallbacks::CAslStdf::CMir::proc_id(const std::string& str)
{
	sendToDebugStream("const std::string& CAslCallbacks::CAslStdf::CMir::proc_id(const std::string& str)", FUNCTION_TRACE);
	if (NULL == mf_Set_MIR_PROC_ID) return g_emptyString;

	char *l_str = NULL;
	bool ok = true;

	try {
		l_str = copyFrom(str); // try block will catch errors.
		mf_Set_MIR_PROC_ID(l_str);
		m_proc_id = str;
	} catch (...) { ok = false; }

	if (l_str) delete l_str;

	return (ok ? m_proc_id : g_emptyString);
}

const std::string& CAslCallbacks::CAslStdf::CMir::oper_frq(void)
{
	sendToDebugStream("const std::string& CAslCallbacks::CAslStdf::CMir::oper_frq(void)", FUNCTION_TRACE);
	if (NULL == mf_Get_MIR_OPER_FRQ) return g_emptyString;

	bool ok = true;
	try {
		STRING l_str;
		l_str = mf_Get_MIR_OPER_FRQ();
		m_oper_frq = l_str;
	} catch (...) { ok = false; }

	return (ok ? m_oper_frq : g_emptyString);
}

const std::string& CAslCallbacks::CAslStdf::CMir::oper_frq(const std::string& str)
{
	sendToDebugStream("const std::string& CAslCallbacks::CAslStdf::CMir::oper_frq(const std::string& str)", FUNCTION_TRACE);
	if (NULL == mf_Set_MIR_OPER_FRQ) return g_emptyString;

	char *l_str = NULL;
	bool ok = true;

	try {
		l_str = copyFrom(str); // try block will catch errors.
		mf_Set_MIR_OPER_FRQ(l_str);
		m_oper_frq = str;
	} catch (...) { ok = false; }

	if (l_str) delete l_str;

	return (ok ? m_oper_frq : g_emptyString);
}

const std::string& CAslCallbacks::CAslStdf::CMir::spec_nam(void)
{
	sendToDebugStream("const std::string& CAslCallbacks::CAslStdf::CMir::spec_nam(void)", FUNCTION_TRACE);
	if (NULL == mf_Get_MIR_SPEC_NAM) return g_emptyString;

	bool ok = true;
	try {
		STRING l_str;
		l_str = mf_Get_MIR_SPEC_NAM();
		m_spec_nam = l_str;
	} catch (...) { ok = false; }

	return (ok ? m_spec_nam : g_emptyString);
}

const std::string& CAslCallbacks::CAslStdf::CMir::spec_nam(const std::string& str)
{
	sendToDebugStream("const std::string& CAslCallbacks::CAslStdf::CMir::spec_nam(const std::string& str)", FUNCTION_TRACE);
	if (NULL == mf_Set_MIR_SPEC_NAM) return g_emptyString;

	char *l_str = NULL;
	bool ok = true;

	try {
		l_str = copyFrom(str); // try block will catch errors.
		mf_Set_MIR_SPEC_NAM(l_str);
		m_spec_nam = str;
	} catch (...) { ok = false; }

	if (l_str) delete l_str;

	return (ok ? m_spec_nam : g_emptyString);
}

const std::string& CAslCallbacks::CAslStdf::CMir::spec_ver(void)
{
	sendToDebugStream("const std::string& CAslCallbacks::CAslStdf::CMir::spec_ver(void)", FUNCTION_TRACE);
	if (NULL == mf_Get_MIR_SPEC_VER) return g_emptyString;

	bool ok = true;
	try {
		STRING l_str;
		l_str = mf_Get_MIR_SPEC_VER();
		m_spec_ver = l_str;
	} catch (...) { ok = false; }

	return (ok ? m_spec_ver : g_emptyString);
}

const std::string& CAslCallbacks::CAslStdf::CMir::spec_ver(const std::string& str)
{
	sendToDebugStream("const std::string& CAslCallbacks::CAslStdf::CMir::spec_ver(const std::string& str)", FUNCTION_TRACE);
	if (NULL == mf_Set_MIR_SPEC_VER) return g_emptyString;

	char *l_str = NULL;
	bool ok = true;

	try {
		l_str = copyFrom(str); // try block will catch errors.
		mf_Set_MIR_SPEC_VER(l_str);
		m_spec_ver = str;
	} catch (...) { ok = false; }

	if (l_str) delete l_str;

	return (ok ? m_spec_ver : g_emptyString);
}

const std::string& CAslCallbacks::CAslStdf::CMir::flow_id(void)
{
	sendToDebugStream("const std::string& CAslCallbacks::CAslStdf::CMir::flow_id(void)", FUNCTION_TRACE);
	if (NULL == mf_Get_MIR_FLOW_ID) return g_emptyString;

	bool ok = true;
	try {
		STRING l_str;
		l_str = mf_Get_MIR_FLOW_ID();
		m_flow_id = l_str;
	} catch (...) { ok = false; }

	return (ok ? m_flow_id : g_emptyString);
}

const std::string& CAslCallbacks::CAslStdf::CMir::flow_id(const std::string& str)
{
	sendToDebugStream("const std::string& CAslCallbacks::CAslStdf::CMir::flow_id(const std::string& str)", FUNCTION_TRACE);
	if (NULL == mf_Set_MIR_FLOW_ID) return g_emptyString;

	char *l_str = NULL;
	bool ok = true;

	try {
		l_str = copyFrom(str); // try block will catch errors.
		mf_Set_MIR_FLOW_ID(l_str);
		m_flow_id = str;
	} catch (...) { ok = false; }

	if (l_str) delete l_str;

	return (ok ? m_flow_id : g_emptyString);
}

const std::string& CAslCallbacks::CAslStdf::CMir::setup_id(void)
{
	sendToDebugStream("const std::string& CAslCallbacks::CAslStdf::CMir::setup_id(void)", FUNCTION_TRACE);
	if (NULL == mf_Get_MIR_SETUP_ID) return g_emptyString;

	bool ok = true;
	try {
		STRING l_str;
		l_str = mf_Get_MIR_SETUP_ID();
		m_setup_id = l_str;
	} catch (...) { ok = false; }

	return (ok ? m_setup_id : g_emptyString);
}

const std::string& CAslCallbacks::CAslStdf::CMir::setup_id(const std::string& str)
{
	sendToDebugStream("const std::string& CAslCallbacks::CAslStdf::CMir::setup_id(const std::string& str)", FUNCTION_TRACE);
	if (NULL == mf_Set_MIR_SETUP_ID) return g_emptyString;

	char *l_str = NULL;
	bool ok = true;

	try {
		l_str = copyFrom(str); // try block will catch errors.
		mf_Set_MIR_SETUP_ID(l_str);
		m_setup_id = str;
	} catch (...) { ok = false; }

	if (l_str) delete l_str;

	return (ok ? m_setup_id : g_emptyString);
}

const std::string& CAslCallbacks::CAslStdf::CMir::dsgn_rev(void)
{
	sendToDebugStream("const std::string& CAslCallbacks::CAslStdf::CMir::dsgn_rev(void)", FUNCTION_TRACE);
	if (NULL == mf_Get_MIR_DSGN_REV) return g_emptyString;

	bool ok = true;
	try {
		STRING l_str;
		l_str = mf_Get_MIR_DSGN_REV();
		m_dsgn_rev = l_str;
	} catch (...) { ok = false; }

	return (ok ? m_dsgn_rev : g_emptyString);
}

const std::string& CAslCallbacks::CAslStdf::CMir::dsgn_rev(const std::string& str)
{
	sendToDebugStream("const std::string& CAslCallbacks::CAslStdf::CMir::dsgn_rev(const std::string& str)", FUNCTION_TRACE);
	if (NULL == mf_Set_MIR_DSGN_REV) return g_emptyString;

	char *l_str = NULL;
	bool ok = true;

	try {
		l_str = copyFrom(str); // try block will catch errors.
		mf_Set_MIR_DSGN_REV(l_str);
		m_dsgn_rev = str;
	} catch (...) { ok = false; }

	if (l_str) delete l_str;

	return (ok ? m_dsgn_rev : g_emptyString);
}

const std::string& CAslCallbacks::CAslStdf::CMir::eng_id(void)
{
	sendToDebugStream("const std::string& CAslCallbacks::CAslStdf::CMir::eng_id(void)", FUNCTION_TRACE);
	if (NULL == mf_Get_MIR_ENG_ID) return g_emptyString;

	bool ok = true;
	try {
		STRING l_str;
		l_str = mf_Get_MIR_ENG_ID();
		m_eng_id = l_str;
	} catch (...) { ok = false; }

	return (ok ? m_eng_id : g_emptyString);
}

const std::string& CAslCallbacks::CAslStdf::CMir::eng_id(const std::string& str)
{
	sendToDebugStream("const std::string& CAslCallbacks::CAslStdf::CMir::eng_id(const std::string& str)", FUNCTION_TRACE);
	if (NULL == mf_Set_MIR_ENG_ID) return g_emptyString;

	char *l_str = NULL;
	bool ok = true;

	try {
		l_str = copyFrom(str); // try block will catch errors.
		mf_Set_MIR_ENG_ID(l_str);
		m_eng_id = str;
	} catch (...) { ok = false; }

	if (l_str) delete l_str;

	return (ok ? m_eng_id : g_emptyString);
}

const std::string& CAslCallbacks::CAslStdf::CMir::rom_cod(void)
{
	sendToDebugStream("const std::string& CAslCallbacks::CAslStdf::CMir::rom_cod(void)", FUNCTION_TRACE);
	if (NULL == mf_Get_MIR_ROM_COD) return g_emptyString;

	bool ok = true;
	try {
		STRING l_str;
		l_str = mf_Get_MIR_ROM_COD();
		m_rom_cod = l_str;
	} catch (...) { ok = false; }

	return (ok ? m_rom_cod : g_emptyString);
}

const std::string& CAslCallbacks::CAslStdf::CMir::rom_cod(const std::string& str)
{
	sendToDebugStream("const std::string& CAslCallbacks::CAslStdf::CMir::rom_cod(const std::string& str)", FUNCTION_TRACE);
	if (NULL == mf_Set_MIR_ROM_COD) return g_emptyString;

	char *l_str = NULL;
	bool ok = true;

	try {
		l_str = copyFrom(str); // try block will catch errors.
		mf_Set_MIR_ROM_COD(l_str);
		m_rom_cod = str;
	} catch (...) { ok = false; }

	if (l_str) delete l_str;

	return (ok ? m_rom_cod : g_emptyString);
}

const std::string& CAslCallbacks::CAslStdf::CMir::serl_num(void)
{
	sendToDebugStream("const std::string& CAslCallbacks::CAslStdf::CMir::serl_num(void)", FUNCTION_TRACE);
	if (NULL == mf_Get_MIR_SERL_NUM) return g_emptyString;

	bool ok = true;
	try {
		STRING l_str;
		l_str = mf_Get_MIR_SERL_NUM();
		m_serl_num = l_str;
	} catch (...) { ok = false; }

	return (ok ? m_serl_num : g_emptyString);
}

const std::string& CAslCallbacks::CAslStdf::CMir::serl_num(const std::string& str)
{
	sendToDebugStream("const std::string& CAslCallbacks::CAslStdf::CMir::serl_num(const std::string& str)", FUNCTION_TRACE);
	if (NULL == mf_Set_MIR_SERL_NUM) return g_emptyString;

	char *l_str = NULL;
	bool ok = true;

	try {
		l_str = copyFrom(str); // try block will catch errors.
		mf_Set_MIR_SERL_NUM(l_str);
		m_serl_num = str;
	} catch (...) { ok = false; }

	if (l_str) delete l_str;

	return (ok ? m_serl_num : g_emptyString);
}

const std::string& CAslCallbacks::CAslStdf::CMir::supr_nam(void)
{
	sendToDebugStream("const std::string& CAslCallbacks::CAslStdf::CMir::supr_nam(void)", FUNCTION_TRACE);
	if (NULL == mf_Get_MIR_SUPR_NAM) return g_emptyString;

	bool ok = true;
	try {
		STRING l_str;
		l_str = mf_Get_MIR_SUPR_NAM();
		m_supr_nam = l_str;
	} catch (...) { ok = false; }

	return (ok ? m_supr_nam : g_emptyString);
}

const std::string& CAslCallbacks::CAslStdf::CMir::supr_nam(const std::string& str)
{
	sendToDebugStream("const std::string& CAslCallbacks::CAslStdf::CMir::supr_nam(const std::string& str)", FUNCTION_TRACE);
	if (NULL == mf_Set_MIR_SUPR_NAM) return g_emptyString;

	char *l_str = NULL;
	bool ok = true;

	try {
		l_str = copyFrom(str); // try block will catch errors.
		mf_Set_MIR_SUPR_NAM(l_str);
		m_supr_nam = str;
	} catch (...) { ok = false; }

	if (l_str) delete l_str;

	return (ok ? m_supr_nam : g_emptyString);
}


///////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////


CAslCallbacks::CAslStdf::CMrr::CMrr()
{
	sendToDebugStream("CAslCallbacks::CAslStdf::CMrr::CMrr()", FUNCTION_TRACE);
	mf_Get_MRR_DISP_COD = NULL;
	mf_Get_MRR_USR_DESC = NULL;
	mf_Get_MRR_EXC_DESC = NULL;
	mf_Set_MRR_DISP_COD = NULL;
	mf_Set_MRR_USR_DESC = NULL;
	mf_Set_MRR_EXC_DESC = NULL;

	m_usr_desc = "";
	m_exc_desc = "";

}

CAslCallbacks::CAslStdf::CMrr::~CMrr()
{
	sendToDebugStream("CAslCallbacks::CAslStdf::CMrr::~CMrr()", FUNCTION_TRACE);
}

bool CAslCallbacks::CAslStdf::CMrr::resetFuncPtrs(HMODULE asl_ptr)
{
	sendToDebugStream("bool CAslCallbacks::CAslStdf::CMrr::resetFuncPtrs(HMODULE asl_ptr)", FUNCTION_TRACE);
	bool ok = true;
	try { 
		// MRR Get Functions
		mf_Get_MRR_DISP_COD = (ASL_STDF_CHAR_VOID) GetProcAddress(asl_ptr, "?Get_MRR_DISP_COD@@YADXZ");
		mf_Get_MRR_USR_DESC = (ASL_STDF_CHAR_P_VOID) GetProcAddress(asl_ptr, "?Get_MRR_USR_DESC@@YAPADXZ");
		mf_Get_MRR_EXC_DESC = (ASL_STDF_CHAR_P_VOID) GetProcAddress(asl_ptr, "?Get_MRR_EXC_DESC@@YAPADXZ");

		// MRR Set Functions
		mf_Set_MRR_DISP_COD = (ASL_STDF_VOID_CHAR) GetProcAddress(asl_ptr, "?Set_MRR_DISP_COD@@YAXD@Z");
		mf_Set_MRR_USR_DESC = (ASL_STDF_VOID_CHAR_P) GetProcAddress(asl_ptr, "?Set_MRR_USR_DESC@@YAXPAD@Z");
		mf_Set_MRR_EXC_DESC = (ASL_STDF_VOID_CHAR_P) GetProcAddress(asl_ptr, "?Set_MRR_EXC_DESC@@YAXPAD@Z");

	} catch (...) {ok = false; }

	return ok;
}

char CAslCallbacks::CAslStdf::CMrr::disp_cod(void)
{
	sendToDebugStream("char CAslCallbacks::CAslStdf::CMrr::disp_cod(void)", FUNCTION_TRACE);
	if (NULL == mf_Get_MRR_DISP_COD) return ' ';

	bool ok = true;
    char l_c = 0;
	try {
		l_c = mf_Get_MRR_DISP_COD();
	} catch (...) { ok = false; }

	return (ok ? l_c : ' ');
}


char CAslCallbacks::CAslStdf::CMrr::disp_cod(char c)
{
	sendToDebugStream("char CAslCallbacks::CAslStdf::CMrr::disp_cod(char c)", FUNCTION_TRACE);
	if (NULL == mf_Set_MRR_DISP_COD) return ' ';

	bool ok = true;
	try {
		mf_Set_MRR_DISP_COD(c);
	} catch (...) { ok = false; }

	return (ok ? c : ' ');
}

const std::string& CAslCallbacks::CAslStdf::CMrr::usr_desc(void)
{
	sendToDebugStream("const std::string& CAslCallbacks::CAslStdf::CMrr::usr_desc(void)", FUNCTION_TRACE);
	if (NULL == mf_Get_MRR_USR_DESC) return g_emptyString;

	bool ok = true;
	try {
		STRING l_str;
		l_str = mf_Get_MRR_USR_DESC();
		m_usr_desc = l_str;
	} catch (...) { ok = false; }

	return (ok ? m_usr_desc : g_emptyString);
}

const std::string& CAslCallbacks::CAslStdf::CMrr::usr_desc(const std::string& str)
{
	sendToDebugStream("const std::string& CAslCallbacks::CAslStdf::CMrr::usr_desc(const std::string& str)", FUNCTION_TRACE);
	if (NULL == mf_Set_MRR_USR_DESC) return g_emptyString;

	char *l_str = NULL;
	bool ok = true;

	try {
		l_str = copyFrom(str); // try block will catch errors.
		mf_Set_MRR_USR_DESC(l_str);
		m_usr_desc = str;
	} catch (...) { ok = false; }

	if (l_str) delete l_str;

	return (ok ? m_usr_desc : g_emptyString);
}

const std::string& CAslCallbacks::CAslStdf::CMrr::exc_desc(void)
{
	sendToDebugStream("const std::string& CAslCallbacks::CAslStdf::CMrr::exc_desc(void)", FUNCTION_TRACE);
	if (NULL == mf_Get_MRR_EXC_DESC) return g_emptyString;

	bool ok = true;
	try {
		STRING l_str;
		l_str = mf_Get_MRR_EXC_DESC();
		m_exc_desc = l_str;
	} catch (...) { ok = false; }

	return (ok ? m_exc_desc : g_emptyString);
}

const std::string& CAslCallbacks::CAslStdf::CMrr::exc_desc(const std::string& str)
{
	sendToDebugStream("const std::string& CAslCallbacks::CAslStdf::CMrr::exc_desc(const std::string& str)", FUNCTION_TRACE);
	if (NULL == mf_Set_MRR_EXC_DESC) return g_emptyString;

	char *l_str = NULL;
	bool ok = true;

	try {
		l_str = copyFrom(str); // try block will catch errors.
		mf_Set_MRR_EXC_DESC(l_str);
		m_exc_desc = str;
	} catch (...) { ok = false; }

	if (l_str) delete l_str;

	return (ok ? m_exc_desc : g_emptyString);
}


///////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////


CAslCallbacks::CAslStdf::CPcr::CPcr()
{
	sendToDebugStream("CAslCallbacks::CAslStdf::CPcr::CPcr()", FUNCTION_TRACE);
	mf_Get_PCR_PART_CNT = NULL;
	mf_Get_PCR_RTST_CNT = NULL;
	mf_Get_PCR_ABRT_CNT = NULL;
	mf_Get_PCR_GOOD_CNT = NULL;
	mf_Get_PCR_FUNC_CNT = NULL;

	mf_Set_PCR_PART_CNT = NULL;
	mf_Set_PCR_RTST_CNT = NULL;
	mf_Set_PCR_ABRT_CNT = NULL;
	mf_Set_PCR_GOOD_CNT = NULL;
	mf_Set_PCR_FUNC_CNT = NULL;
}

CAslCallbacks::CAslStdf::CPcr::~CPcr()
{
	sendToDebugStream("CAslCallbacks::CAslStdf::CPcr::~CPcr()", FUNCTION_TRACE);
}

bool CAslCallbacks::CAslStdf::CPcr::resetFuncPtrs(HMODULE asl_ptr)
{
	sendToDebugStream("bool CAslCallbacks::CAslStdf::CPcr::resetFuncPtrs(HMODULE asl_ptr)", FUNCTION_TRACE);
	bool ok = true;
	try { 
		// PCR Get Functions
		mf_Get_PCR_PART_CNT = (ASL_STDF_ULONG_VOID) GetProcAddress(asl_ptr, "?Get_PCR_PART_CNT@@YAKXZ");
		mf_Get_PCR_RTST_CNT = (ASL_STDF_ULONG_VOID) GetProcAddress(asl_ptr, "?Get_PCR_RTST_CNT@@YAKXZ");
		mf_Get_PCR_ABRT_CNT = (ASL_STDF_ULONG_VOID) GetProcAddress(asl_ptr, "?Get_PCR_ABRT_CNT@@YAKXZ");
		mf_Get_PCR_GOOD_CNT = (ASL_STDF_ULONG_VOID) GetProcAddress(asl_ptr, "?Get_PCR_GOOD_CNT@@YAKXZ");
		mf_Get_PCR_FUNC_CNT = (ASL_STDF_ULONG_VOID) GetProcAddress(asl_ptr, "?Get_PCR_FUNC_CNT@@YAKXZ");

		// PCR Set Functions
		mf_Set_PCR_PART_CNT = (ASL_STDF_VOID_ULONG) GetProcAddress(asl_ptr, "?Set_PCR_PART_CNT@@YAXK@Z");
		mf_Set_PCR_RTST_CNT = (ASL_STDF_VOID_ULONG) GetProcAddress(asl_ptr, "?Set_PCR_RTST_CNT@@YAXK@Z");
		mf_Set_PCR_ABRT_CNT = (ASL_STDF_VOID_ULONG) GetProcAddress(asl_ptr, "?Set_PCR_ABRT_CNT@@YAXK@Z");
		mf_Set_PCR_GOOD_CNT = (ASL_STDF_VOID_ULONG) GetProcAddress(asl_ptr, "?Set_PCR_GOOD_CNT@@YAXK@Z");
		mf_Set_PCR_FUNC_CNT = (ASL_STDF_VOID_ULONG) GetProcAddress(asl_ptr, "?Set_PCR_FUNC_CNT@@YAXK@Z");

	} catch (...) {ok = false; }

	return ok;
}

unsigned long CAslCallbacks::CAslStdf::CPcr::part_cnt(void)
{
	sendToDebugStream("unsigned long CAslCallbacks::CAslStdf::CPcr::part_cnt(void)", FUNCTION_TRACE);
	if (NULL == mf_Get_PCR_PART_CNT) return (unsigned long)(-1);

	bool ok = true;
    unsigned long l_ul = 0;
	try {
		l_ul = mf_Get_PCR_PART_CNT();
	} catch (...) { ok = false; }

	return (ok ? l_ul : (unsigned long)(-1));
}

unsigned long CAslCallbacks::CAslStdf::CPcr::part_cnt(unsigned long ul)
{
	sendToDebugStream("unsigned long CAslCallbacks::CAslStdf::CPcr::part_cnt(unsigned long ul)", FUNCTION_TRACE);
	if (NULL == mf_Set_PCR_PART_CNT) return (unsigned long)(-1);

	bool ok = true;
	try {
		mf_Set_PCR_PART_CNT(ul);
	} catch (...) { ok = false; }

	return (ok ? ul : (unsigned long)(-1));
}

unsigned long CAslCallbacks::CAslStdf::CPcr::rtst_cnt(void)
{
	sendToDebugStream("unsigned long CAslCallbacks::CAslStdf::CPcr::rtst_cnt(void)", FUNCTION_TRACE);
	if (NULL == mf_Get_PCR_RTST_CNT) return (unsigned long)(-1);

	bool ok = true;
    unsigned long l_ul = 0;
	try {
		l_ul = mf_Get_PCR_RTST_CNT();
	} catch (...) { ok = false; }

	return (ok ? l_ul : (unsigned long)(-1));
}

unsigned long CAslCallbacks::CAslStdf::CPcr::rtst_cnt(unsigned long ul)
{
	sendToDebugStream("unsigned long CAslCallbacks::CAslStdf::CPcr::rtst_cnt(unsigned long ul)", FUNCTION_TRACE);
	if (NULL == mf_Set_PCR_RTST_CNT) return (unsigned long)(-1);

	bool ok = true;
	try {
		mf_Set_PCR_RTST_CNT(ul);
	} catch (...) { ok = false; }

	return (ok ? ul : (unsigned long)(-1));
}

unsigned long CAslCallbacks::CAslStdf::CPcr::abrt_cnt(void)
{
	sendToDebugStream("unsigned long CAslCallbacks::CAslStdf::CPcr::abrt_cnt(void)", FUNCTION_TRACE);
	if (NULL == mf_Get_PCR_ABRT_CNT) return (unsigned long)(-1);

	bool ok = true;
    unsigned long l_ul = 0;
	try {
		l_ul = mf_Get_PCR_ABRT_CNT();
	} catch (...) { ok = false; }

	return (ok ? l_ul : (unsigned long)(-1));
}

unsigned long CAslCallbacks::CAslStdf::CPcr::abrt_cnt(unsigned long ul)
{
	sendToDebugStream("unsigned long CAslCallbacks::CAslStdf::CPcr::abrt_cnt(unsigned long ul)", FUNCTION_TRACE);
	if (NULL == mf_Set_PCR_ABRT_CNT) return (unsigned long)(-1);

	bool ok = true;
	try {
		mf_Set_PCR_ABRT_CNT(ul);
	} catch (...) { ok = false; }

	return (ok ? ul : (unsigned long)(-1));
}

unsigned long CAslCallbacks::CAslStdf::CPcr::good_cnt(void)
{
	sendToDebugStream("unsigned long CAslCallbacks::CAslStdf::CPcr::good_cnt(void)", FUNCTION_TRACE);
	if (NULL == mf_Get_PCR_GOOD_CNT) return (unsigned long)(-1);

	bool ok = true;
    unsigned long l_ul = 0;
	try {
		l_ul = mf_Get_PCR_GOOD_CNT();
	} catch (...) { ok = false; }

	return (ok ? l_ul : (unsigned long)(-1));
}

unsigned long CAslCallbacks::CAslStdf::CPcr::good_cnt(unsigned long ul)
{
	sendToDebugStream("unsigned long CAslCallbacks::CAslStdf::CPcr::good_cnt(unsigned long ul)", FUNCTION_TRACE);
	if (NULL == mf_Set_PCR_GOOD_CNT) return (unsigned long)(-1);

	bool ok = true;
	try {
		mf_Set_PCR_GOOD_CNT(ul);
	} catch (...) { ok = false; }

	return (ok ? ul : (unsigned long)(-1));
}

unsigned long CAslCallbacks::CAslStdf::CPcr::func_cnt(void)
{
	sendToDebugStream("unsigned long CAslCallbacks::CAslStdf::CPcr::func_cnt(void)", FUNCTION_TRACE);
	if (NULL == mf_Get_PCR_FUNC_CNT) return (unsigned long)(-1);

	bool ok = true;
    unsigned long l_ul = 0;
	try {
		l_ul = mf_Get_PCR_FUNC_CNT();
	} catch (...) { ok = false; }

	return (ok ? l_ul : (unsigned long)(-1));
}

unsigned long CAslCallbacks::CAslStdf::CPcr::func_cnt(unsigned long ul)
{
	sendToDebugStream("unsigned long CAslCallbacks::CAslStdf::CPcr::func_cnt(unsigned long ul)", FUNCTION_TRACE);
	if (NULL == mf_Set_PCR_FUNC_CNT) return (unsigned long)(-1);

	bool ok = true;
	try {
		mf_Set_PCR_FUNC_CNT(ul);
	} catch (...) { ok = false; }

	return (ok ? ul : (unsigned long)(-1));
}



///////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////


CAslCallbacks::CAslStdf::CSdr::CSdr()
{
	sendToDebugStream("CAslCallbacks::CAslStdf::CSdr::CSdr()", FUNCTION_TRACE);
	mf_Get_SDR_HAND_TYP = NULL;
	mf_Get_SDR_HAND_ID = NULL;
	mf_Get_SDR_CARD_TYP = NULL;
	mf_Get_SDR_CARD_ID = NULL;
	mf_Get_SDR_LOAD_TYP = NULL;
	mf_Get_SDR_LOAD_ID = NULL;
	mf_Get_SDR_DIB_TYP = NULL;
	mf_Get_SDR_DIB_ID = NULL;
	mf_Get_SDR_CABL_TYP = NULL;
	mf_Get_SDR_CABL_ID = NULL;
	mf_Get_SDR_CONT_TYP = NULL;
	mf_Get_SDR_CONT_ID = NULL;
	mf_Get_SDR_LASR_TYP = NULL;
	mf_Get_SDR_LASR_ID = NULL;
	mf_Get_SDR_EXTR_TYP = NULL;
	mf_Get_SDR_EXTR_ID = NULL;

	mf_Set_SDR_HAND_TYP = NULL;
	mf_Set_SDR_HAND_ID = NULL;
	mf_Set_SDR_CARD_TYP = NULL;
	mf_Set_SDR_CARD_ID = NULL;
	mf_Set_SDR_LOAD_TYP = NULL;
	mf_Set_SDR_LOAD_ID = NULL;
	mf_Set_SDR_DIB_TYP = NULL;
	mf_Set_SDR_DIB_ID = NULL;
	mf_Set_SDR_CABL_TYP = NULL;
	mf_Set_SDR_CABL_ID = NULL;
	mf_Set_SDR_CONT_TYP = NULL;
	mf_Set_SDR_CONT_ID = NULL;
	mf_Set_SDR_LASR_TYP = NULL;
	mf_Set_SDR_LASR_ID = NULL;
	mf_Set_SDR_EXTR_TYP = NULL;
	mf_Set_SDR_EXTR_ID = NULL;

    m_card_typ = "";
    m_card_id = "";
    m_load_typ = "";
    m_load_id = "";
    m_dib_typ = "";
    m_dib_id = "";
    m_cabl_typ = "";
    m_cabl_id = "";
    m_cont_typ = "";
    m_cont_id = "";
    m_lasr_typ = "";
    m_lasr_id = "";
    m_extr_typ = "";
    m_extr_id = "";

}

CAslCallbacks::CAslStdf::CSdr::~CSdr()
{
	sendToDebugStream("CAslCallbacks::CAslStdf::CSdr::~CSdr()", FUNCTION_TRACE);
}

bool CAslCallbacks::CAslStdf::CSdr::resetFuncPtrs(HMODULE asl_ptr)
{
	sendToDebugStream("bool CAslCallbacks::CAslStdf::CSdr::resetFuncPtrs(HMODULE asl_ptr)", FUNCTION_TRACE);
	bool ok = true;
	try { 
		mf_Get_SDR_HAND_TYP = (ASL_STDF_CHAR_P_VOID) GetProcAddress(asl_ptr, "?Get_SDR_HAND_TYP@@YAPADXZ");
		mf_Get_SDR_HAND_ID = (ASL_STDF_CHAR_P_VOID) GetProcAddress(asl_ptr, "?Get_SDR_HAND_ID@@YAPADXZ");
		mf_Get_SDR_CARD_TYP = (ASL_STDF_CHAR_P_VOID) GetProcAddress(asl_ptr, "?Get_SDR_CARD_TYP@@YAPADXZ");
		mf_Get_SDR_CARD_ID = (ASL_STDF_CHAR_P_VOID) GetProcAddress(asl_ptr, "?Get_SDR_CARD_ID@@YAPADXZ");
		mf_Get_SDR_LOAD_TYP = (ASL_STDF_CHAR_P_VOID) GetProcAddress(asl_ptr, "?Get_SDR_LOAD_TYP@@YAPADXZ");
		mf_Get_SDR_LOAD_ID = (ASL_STDF_CHAR_P_VOID) GetProcAddress(asl_ptr, "?Get_SDR_LOAD_ID@@YAPADXZ");
		mf_Get_SDR_DIB_TYP = (ASL_STDF_CHAR_P_VOID) GetProcAddress(asl_ptr, "?Get_SDR_DIB_TYP@@YAPADXZ");
		mf_Get_SDR_DIB_ID = (ASL_STDF_CHAR_P_VOID) GetProcAddress(asl_ptr, "?Get_SDR_DIB_ID@@YAPADXZ");
		mf_Get_SDR_CABL_TYP = (ASL_STDF_CHAR_P_VOID) GetProcAddress(asl_ptr, "?Get_SDR_CABL_TYP@@YAPADXZ");
		mf_Get_SDR_CABL_ID = (ASL_STDF_CHAR_P_VOID) GetProcAddress(asl_ptr, "?Get_SDR_CABL_ID@@YAPADXZ");
		mf_Get_SDR_CONT_TYP = (ASL_STDF_CHAR_P_VOID) GetProcAddress(asl_ptr, "?Get_SDR_CONT_TYP@@YAPADXZ");
		mf_Get_SDR_CONT_ID = (ASL_STDF_CHAR_P_VOID) GetProcAddress(asl_ptr, "?Get_SDR_CONT_ID@@YAPADXZ");
		mf_Get_SDR_LASR_TYP = (ASL_STDF_CHAR_P_VOID) GetProcAddress(asl_ptr, "?Get_SDR_LASR_TYP@@YAPADXZ");
		mf_Get_SDR_LASR_ID = (ASL_STDF_CHAR_P_VOID) GetProcAddress(asl_ptr, "?Get_SDR_LASR_ID@@YAPADXZ");
		mf_Get_SDR_EXTR_TYP = (ASL_STDF_CHAR_P_VOID) GetProcAddress(asl_ptr, "?Get_SDR_EXTR_TYP@@YAPADXZ");
		mf_Get_SDR_EXTR_ID = (ASL_STDF_CHAR_P_VOID) GetProcAddress(asl_ptr, "?Get_SDR_EXTR_ID@@YAPADXZ");

		// SDR Set Functions
		mf_Set_SDR_HAND_TYP = (ASL_STDF_VOID_CHAR_P) GetProcAddress(asl_ptr, "?Set_SDR_HAND_TYP@@YAXPAD@Z");
		mf_Set_SDR_HAND_ID = (ASL_STDF_VOID_CHAR_P) GetProcAddress(asl_ptr, "?Set_SDR_HAND_ID@@YAXPAD@Z");
		mf_Set_SDR_CARD_TYP = (ASL_STDF_VOID_CHAR_P) GetProcAddress(asl_ptr, "?Set_SDR_CARD_TYP@@YAXPAD@Z");
		mf_Set_SDR_CARD_ID = (ASL_STDF_VOID_CHAR_P) GetProcAddress(asl_ptr, "?Set_SDR_CARD_ID@@YAXPAD@Z");
		mf_Set_SDR_LOAD_TYP = (ASL_STDF_VOID_CHAR_P) GetProcAddress(asl_ptr, "?Set_SDR_LOAD_TYP@@YAXPAD@Z");
		mf_Set_SDR_LOAD_ID = (ASL_STDF_VOID_CHAR_P) GetProcAddress(asl_ptr, "?Set_SDR_LOAD_ID@@YAXPAD@Z");
		mf_Set_SDR_DIB_TYP = (ASL_STDF_VOID_CHAR_P) GetProcAddress(asl_ptr, "?Set_SDR_DIB_TYP@@YAXPAD@Z");
		mf_Set_SDR_DIB_ID = (ASL_STDF_VOID_CHAR_P) GetProcAddress(asl_ptr, "?Set_SDR_DIB_ID@@YAXPAD@Z");
		mf_Set_SDR_CABL_TYP = (ASL_STDF_VOID_CHAR_P) GetProcAddress(asl_ptr, "?Set_SDR_CABL_TYP@@YAXPAD@Z");
		mf_Set_SDR_CABL_ID = (ASL_STDF_VOID_CHAR_P) GetProcAddress(asl_ptr, "?Set_SDR_CABL_ID@@YAXPAD@Z");
		mf_Set_SDR_CONT_TYP = (ASL_STDF_VOID_CHAR_P) GetProcAddress(asl_ptr, "?Set_SDR_CONT_TYP@@YAXPAD@Z");
		mf_Set_SDR_CONT_ID = (ASL_STDF_VOID_CHAR_P) GetProcAddress(asl_ptr, "?Set_SDR_CONT_ID@@YAXPAD@Z");
		mf_Set_SDR_LASR_TYP = (ASL_STDF_VOID_CHAR_P) GetProcAddress(asl_ptr, "?Set_SDR_LASR_TYP@@YAXPAD@Z");
		mf_Set_SDR_LASR_ID = (ASL_STDF_VOID_CHAR_P) GetProcAddress(asl_ptr, "?Set_SDR_LASR_ID@@YAXPAD@Z");
		mf_Set_SDR_EXTR_TYP = (ASL_STDF_VOID_CHAR_P) GetProcAddress(asl_ptr, "?Set_SDR_EXTR_TYP@@YAXPAD@Z");
		mf_Set_SDR_EXTR_ID = (ASL_STDF_VOID_CHAR_P) GetProcAddress(asl_ptr, "?Set_SDR_EXTR_ID@@YAXPAD@Z");

	} catch (...) {ok = false; }

	return ok;
}


const std::string& CAslCallbacks::CAslStdf::CSdr::hand_typ(void)
{
	sendToDebugStream("const std::string& CAslCallbacks::CAslStdf::CSdr::hand_typ(void)", FUNCTION_TRACE);
	if (NULL == mf_Get_SDR_HAND_TYP) return g_emptyString;

	bool ok = true;
	try {
		STRING l_str;
		l_str = mf_Get_SDR_HAND_TYP();
		m_hand_typ = l_str;
	} catch (...) { ok = false; }

	return (ok ? m_hand_typ : g_emptyString);
}

const std::string& CAslCallbacks::CAslStdf::CSdr::hand_typ(const std::string& str)
{
	sendToDebugStream("const std::string& CAslCallbacks::CAslStdf::CSdr::hand_typ(const std::string& str)", FUNCTION_TRACE);
	if (NULL == mf_Set_SDR_HAND_TYP) return g_emptyString;

	char *l_str = NULL;
	bool ok = true;

	try {
		l_str = copyFrom(str); // try block will catch errors.
		mf_Set_SDR_HAND_TYP(l_str);
		m_hand_typ = str;
	} catch (...) { ok = false; }

	if (l_str) delete l_str;

	return (ok ? m_hand_typ : g_emptyString);
}

const std::string& CAslCallbacks::CAslStdf::CSdr::hand_id(void)
{
	sendToDebugStream("const std::string& CAslCallbacks::CAslStdf::CSdr::hand_id(void)", FUNCTION_TRACE);
	if (NULL == mf_Get_SDR_HAND_ID) return g_emptyString;

	bool ok = true;
	try {
		STRING l_str;
		l_str = mf_Get_SDR_HAND_ID();
		m_hand_id = l_str;
	} catch (...) { ok = false; }

	return (ok ? m_hand_id : g_emptyString);
}

const std::string& CAslCallbacks::CAslStdf::CSdr::hand_id(const std::string& str)
{
	sendToDebugStream("const std::string& CAslCallbacks::CAslStdf::CSdr::hand_id(const std::string& str)", FUNCTION_TRACE);
	if (NULL == mf_Set_SDR_HAND_ID) return g_emptyString;

	char *l_str = NULL;
	bool ok = true;

	try {
		l_str = copyFrom(str); // try block will catch errors.
		mf_Set_SDR_HAND_ID(l_str);
		m_hand_id = str;
	} catch (...) { ok = false; }

	if (l_str) delete l_str;

	return (ok ? m_hand_id : g_emptyString);
}

const std::string& CAslCallbacks::CAslStdf::CSdr::card_typ(void)
{
	sendToDebugStream("const std::string& CAslCallbacks::CAslStdf::CSdr::card_typ(void)", FUNCTION_TRACE);
	if (NULL == mf_Get_SDR_CARD_TYP) return g_emptyString;

	bool ok = true;
	try {
		STRING l_str;
		l_str = mf_Get_SDR_CARD_TYP();
		m_card_typ = l_str;
	} catch (...) { ok = false; }

	return (ok ? m_card_typ : g_emptyString);
}

const std::string& CAslCallbacks::CAslStdf::CSdr::card_typ(const std::string& str)
{
	sendToDebugStream("const std::string& CAslCallbacks::CAslStdf::CSdr::card_typ(const std::string& str)", FUNCTION_TRACE);
	if (NULL == mf_Set_SDR_CARD_TYP) return g_emptyString;

	char *l_str = NULL;
	bool ok = true;

	try {
		l_str = copyFrom(str); // try block will catch errors.
		mf_Set_SDR_CARD_TYP(l_str);
		m_card_typ = str;
	} catch (...) { ok = false; }

	if (l_str) delete l_str;

	return (ok ? m_card_typ : g_emptyString);
}

const std::string& CAslCallbacks::CAslStdf::CSdr::card_id(void)
{
	sendToDebugStream("const std::string& CAslCallbacks::CAslStdf::CSdr::card_id(void)", FUNCTION_TRACE);
	if (NULL == mf_Get_SDR_CARD_ID) return g_emptyString;

	bool ok = true;
	try {
		STRING l_str;
		l_str = mf_Get_SDR_CARD_ID();
		m_card_id = l_str;
	} catch (...) { ok = false; }

	return (ok ? m_card_id : g_emptyString);
}

const std::string& CAslCallbacks::CAslStdf::CSdr::card_id(const std::string& str)
{
	sendToDebugStream("const std::string& CAslCallbacks::CAslStdf::CSdr::card_id(const std::string& str)", FUNCTION_TRACE);
	if (NULL == mf_Set_SDR_CARD_ID) return g_emptyString;

	char *l_str = NULL;
	bool ok = true;

	try {
		l_str = copyFrom(str); // try block will catch errors.
		mf_Set_SDR_CARD_ID(l_str);
		m_card_id = str;
	} catch (...) { ok = false; }

	if (l_str) delete l_str;

	return (ok ? m_card_id : g_emptyString);
}

const std::string& CAslCallbacks::CAslStdf::CSdr::load_typ(void)
{
	sendToDebugStream("const std::string& CAslCallbacks::CAslStdf::CSdr::load_typ(void)", FUNCTION_TRACE);
	if (NULL == mf_Get_SDR_LOAD_TYP) return g_emptyString;

	bool ok = true;
	try {
		STRING l_str;
		l_str = mf_Get_SDR_LOAD_TYP();
		m_load_typ = l_str;
	} catch (...) { ok = false; }

	return (ok ? m_load_typ : g_emptyString);
}

const std::string& CAslCallbacks::CAslStdf::CSdr::load_typ(const std::string& str)
{
	sendToDebugStream("const std::string& CAslCallbacks::CAslStdf::CSdr::load_typ(const std::string& str)", FUNCTION_TRACE);
	if (NULL == mf_Set_SDR_LOAD_TYP) return g_emptyString;

	char *l_str = NULL;
	bool ok = true;

	try {
		l_str = copyFrom(str); // try block will catch errors.
		mf_Set_SDR_LOAD_TYP(l_str);
		m_load_typ = str;
	} catch (...) { ok = false; }

	if (l_str) delete l_str;

	return (ok ? m_load_typ : g_emptyString);
}

const std::string& CAslCallbacks::CAslStdf::CSdr::load_id(void)
{
	sendToDebugStream("const std::string& CAslCallbacks::CAslStdf::CSdr::load_id(void)", FUNCTION_TRACE);
	if (NULL == mf_Get_SDR_LOAD_ID) return g_emptyString;

	bool ok = true;
	try {
		STRING l_str;
		l_str = mf_Get_SDR_LOAD_ID();
		m_load_id = l_str;
	} catch (...) { ok = false; }

	return (ok ? m_load_id : g_emptyString);
}

const std::string& CAslCallbacks::CAslStdf::CSdr::load_id(const std::string& str)
{
	sendToDebugStream("const std::string& CAslCallbacks::CAslStdf::CSdr::load_id(const std::string& str)", FUNCTION_TRACE);
	if (NULL == mf_Set_SDR_LOAD_ID) return g_emptyString;

	char *l_str = NULL;
	bool ok = true;

	try {
		l_str = copyFrom(str); // try block will catch errors.
		mf_Set_SDR_LOAD_ID(l_str);
		m_load_id = str;
	} catch (...) { ok = false; }

	if (l_str) delete l_str;

	return (ok ? m_load_id : g_emptyString);
}

const std::string& CAslCallbacks::CAslStdf::CSdr::dib_typ(void)
{
	sendToDebugStream("const std::string& CAslCallbacks::CAslStdf::CSdr::dib_typ(void)", FUNCTION_TRACE);
	if (NULL == mf_Get_SDR_DIB_TYP) return g_emptyString;

	bool ok = true;
	try {
		STRING l_str;
		l_str = mf_Get_SDR_DIB_TYP();
		m_dib_typ = l_str;
	} catch (...) { ok = false; }

	return (ok ? m_dib_typ : g_emptyString);
}

const std::string& CAslCallbacks::CAslStdf::CSdr::dib_typ(const std::string& str)
{
	sendToDebugStream("const std::string& CAslCallbacks::CAslStdf::CSdr::dib_typ(const std::string& str)", FUNCTION_TRACE);
	if (NULL == mf_Set_SDR_DIB_TYP) return g_emptyString;

	char *l_str = NULL;
	bool ok = true;

	try {
		l_str = copyFrom(str); // try block will catch errors.
		mf_Set_SDR_DIB_TYP(l_str);
		m_dib_typ = str;
	} catch (...) { ok = false; }

	if (l_str) delete l_str;

	return (ok ? m_dib_typ : g_emptyString);
}

const std::string& CAslCallbacks::CAslStdf::CSdr::dib_id(void)
{
	sendToDebugStream("const std::string& CAslCallbacks::CAslStdf::CSdr::dib_id(void)", FUNCTION_TRACE);
	if (NULL == mf_Get_SDR_DIB_ID) return g_emptyString;

	bool ok = true;
	try {
		STRING l_str;
		l_str = mf_Get_SDR_DIB_ID();
		m_dib_id = l_str;
	} catch (...) { ok = false; }

	return (ok ? m_dib_id : g_emptyString);
}

const std::string& CAslCallbacks::CAslStdf::CSdr::dib_id(const std::string& str)
{
	sendToDebugStream("const std::string& CAslCallbacks::CAslStdf::CSdr::dib_id(const std::string& str)", FUNCTION_TRACE);
	if (NULL == mf_Set_SDR_DIB_ID) return g_emptyString;

	char *l_str = NULL;
	bool ok = true;

	try {
		l_str = copyFrom(str); // try block will catch errors.
		mf_Set_SDR_DIB_ID(l_str);
		m_dib_id = str;
	} catch (...) { ok = false; }

	if (l_str) delete l_str;

	return (ok ? m_dib_id : g_emptyString);
}

const std::string& CAslCallbacks::CAslStdf::CSdr::cabl_typ(void)
{
	sendToDebugStream("const std::string& CAslCallbacks::CAslStdf::CSdr::cabl_typ(void)", FUNCTION_TRACE);
	if (NULL == mf_Get_SDR_CABL_TYP) return g_emptyString;

	bool ok = true;
	try {
		STRING l_str;
		l_str = mf_Get_SDR_CABL_TYP();
		m_cabl_typ = l_str;
	} catch (...) { ok = false; }

	return (ok ? m_cabl_typ : g_emptyString);
}

const std::string& CAslCallbacks::CAslStdf::CSdr::cabl_typ(const std::string& str)
{
	sendToDebugStream("const std::string& CAslCallbacks::CAslStdf::CSdr::cabl_typ(const std::string& str)", FUNCTION_TRACE);
	if (NULL == mf_Set_SDR_CABL_TYP) return g_emptyString;

	char *l_str = NULL;
	bool ok = true;

	try {
		l_str = copyFrom(str); // try block will catch errors.
		mf_Set_SDR_CABL_TYP(l_str);
		m_cabl_typ = str;
	} catch (...) { ok = false; }

	if (l_str) delete l_str;

	return (ok ? m_cabl_typ : g_emptyString);
}

const std::string& CAslCallbacks::CAslStdf::CSdr::cabl_id(void)
{
	sendToDebugStream("const std::string& CAslCallbacks::CAslStdf::CSdr::cabl_id(void)", FUNCTION_TRACE);
	if (NULL == mf_Get_SDR_CABL_ID) return g_emptyString;

	bool ok = true;
	try {
		STRING l_str;
		l_str = mf_Get_SDR_CABL_ID();
		m_cabl_id = l_str;
	} catch (...) { ok = false; }

	return (ok ? m_cabl_id : g_emptyString);
}

const std::string& CAslCallbacks::CAslStdf::CSdr::cabl_id(const std::string& str)
{
	sendToDebugStream("const std::string& CAslCallbacks::CAslStdf::CSdr::cabl_id(const std::string& str)", FUNCTION_TRACE);
	if (NULL == mf_Set_SDR_CABL_ID) return g_emptyString;

	char *l_str = NULL;
	bool ok = true;

	try {
		l_str = copyFrom(str); // try block will catch errors.
		mf_Set_SDR_CABL_ID(l_str);
		m_cabl_id = str;
	} catch (...) { ok = false; }

	if (l_str) delete l_str;

	return (ok ? m_cabl_id : g_emptyString);
}

const std::string& CAslCallbacks::CAslStdf::CSdr::cont_typ(void)
{
	sendToDebugStream("const std::string& CAslCallbacks::CAslStdf::CSdr::cont_typ(void)", FUNCTION_TRACE);
	if (NULL == mf_Get_SDR_CONT_TYP) return g_emptyString;

	bool ok = true;
	try {
		STRING l_str;
		l_str = mf_Get_SDR_CONT_TYP();
		m_cont_typ = l_str;
	} catch (...) { ok = false; }

	return (ok ? m_cont_typ : g_emptyString);
}

const std::string& CAslCallbacks::CAslStdf::CSdr::cont_typ(const std::string& str)
{
	sendToDebugStream("const std::string& CAslCallbacks::CAslStdf::CSdr::cont_typ(const std::string& str)", FUNCTION_TRACE);
	if (NULL == mf_Set_SDR_CONT_TYP) return g_emptyString;

	char *l_str = NULL;
	bool ok = true;

	try {
		l_str = copyFrom(str); // try block will catch errors.
		mf_Set_SDR_CONT_TYP(l_str);
		m_cont_typ = str;
	} catch (...) { ok = false; }

	if (l_str) delete l_str;

	return (ok ? m_cont_typ : g_emptyString);
}

const std::string& CAslCallbacks::CAslStdf::CSdr::cont_id(void)
{
	sendToDebugStream("const std::string& CAslCallbacks::CAslStdf::CSdr::cont_id(void)", FUNCTION_TRACE);
	if (NULL == mf_Get_SDR_CONT_ID) return g_emptyString;

	bool ok = true;
	try {
		STRING l_str;
		l_str = mf_Get_SDR_CONT_ID();
		m_cont_id = l_str;
	} catch (...) { ok = false; }

	return (ok ? m_cont_id : g_emptyString);
}

const std::string& CAslCallbacks::CAslStdf::CSdr::cont_id(const std::string& str)
{
	sendToDebugStream("const std::string& CAslCallbacks::CAslStdf::CSdr::cont_id(const std::string& str)", FUNCTION_TRACE);
	if (NULL == mf_Set_SDR_CONT_ID) return g_emptyString;

	char *l_str = NULL;
	bool ok = true;

	try {
		l_str = copyFrom(str); // try block will catch errors.
		mf_Set_SDR_CONT_ID(l_str);
		m_cont_id = str;
	} catch (...) { ok = false; }

	if (l_str) delete l_str;

	return (ok ? m_cont_id : g_emptyString);
}

const std::string& CAslCallbacks::CAslStdf::CSdr::lasr_typ(void)
{
	sendToDebugStream("const std::string& CAslCallbacks::CAslStdf::CSdr::lasr_typ(void)", FUNCTION_TRACE);
	if (NULL == mf_Get_SDR_LASR_TYP) return g_emptyString;

	bool ok = true;
	try {
		STRING l_str;
		l_str = mf_Get_SDR_LASR_TYP();
		m_lasr_typ = l_str;
	} catch (...) { ok = false; }

	return (ok ? m_lasr_typ : g_emptyString);
}

const std::string& CAslCallbacks::CAslStdf::CSdr::lasr_typ(const std::string& str)
{
	sendToDebugStream("const std::string& CAslCallbacks::CAslStdf::CSdr::lasr_typ(const std::string& str)", FUNCTION_TRACE);
	if (NULL == mf_Set_SDR_LASR_TYP) return g_emptyString;

	char *l_str = NULL;
	bool ok = true;

	try {
		l_str = copyFrom(str); // try block will catch errors.
		mf_Set_SDR_LASR_TYP(l_str);
		m_lasr_typ = str;
	} catch (...) { ok = false; }

	if (l_str) delete l_str;

	return (ok ? m_lasr_typ : g_emptyString);
}

const std::string& CAslCallbacks::CAslStdf::CSdr::lasr_id(void)
{
	sendToDebugStream("const std::string& CAslCallbacks::CAslStdf::CSdr::lasr_id(void)", FUNCTION_TRACE);
	if (NULL == mf_Get_SDR_LASR_ID) return g_emptyString;

	bool ok = true;
	try {
		STRING l_str;
		l_str = mf_Get_SDR_LASR_ID();
		m_lasr_id = l_str;
	} catch (...) { ok = false; }

	return (ok ? m_lasr_id : g_emptyString);
}

const std::string& CAslCallbacks::CAslStdf::CSdr::lasr_id(const std::string& str)
{
	sendToDebugStream("const std::string& CAslCallbacks::CAslStdf::CSdr::lasr_id(const std::string& str)", FUNCTION_TRACE);
	if (NULL == mf_Set_SDR_LASR_ID) return g_emptyString;

	char *l_str = NULL;
	bool ok = true;

	try {
		l_str = copyFrom(str); // try block will catch errors.
		mf_Set_SDR_LASR_ID(l_str);
		m_lasr_id = str;
	} catch (...) { ok = false; }

	if (l_str) delete l_str;

	return (ok ? m_lasr_id : g_emptyString);
}

const std::string& CAslCallbacks::CAslStdf::CSdr::extr_typ(void)
{
	sendToDebugStream("const std::string& CAslCallbacks::CAslStdf::CSdr::extr_typ(void)", FUNCTION_TRACE);
	if (NULL == mf_Get_SDR_EXTR_TYP) return g_emptyString;

	bool ok = true;
	try {
		STRING l_str;
		l_str = mf_Get_SDR_EXTR_TYP();
		m_extr_typ = l_str;
	} catch (...) { ok = false; }

	return (ok ? m_extr_typ : g_emptyString);
}

const std::string& CAslCallbacks::CAslStdf::CSdr::extr_typ(const std::string& str)
{
	sendToDebugStream("const std::string& CAslCallbacks::CAslStdf::CSdr::extr_typ(const std::string& str)", FUNCTION_TRACE);
	if (NULL == mf_Set_SDR_EXTR_TYP) return g_emptyString;

	char *l_str = NULL;
	bool ok = true;

	try {
		l_str = copyFrom(str); // try block will catch errors.
		mf_Set_SDR_EXTR_TYP(l_str);
		m_extr_typ = str;
	} catch (...) { ok = false; }

	if (l_str) delete l_str;

	return (ok ? m_extr_typ : g_emptyString);
}

const std::string& CAslCallbacks::CAslStdf::CSdr::extr_id(void)
{
	sendToDebugStream("const std::string& CAslCallbacks::CAslStdf::CSdr::extr_id(void)", FUNCTION_TRACE);
	if (NULL == mf_Get_SDR_EXTR_ID) return g_emptyString;

	bool ok = true;
	try {
		STRING l_str;
		l_str = mf_Get_SDR_EXTR_ID();
		m_extr_id = l_str;
	} catch (...) { ok = false; }

	return (ok ? m_extr_id : g_emptyString);
}

const std::string& CAslCallbacks::CAslStdf::CSdr::extr_id(const std::string& str)
{
	sendToDebugStream("const std::string& CAslCallbacks::CAslStdf::CSdr::extr_id(const std::string& str)", FUNCTION_TRACE);
	if (NULL == mf_Set_SDR_EXTR_ID) return g_emptyString;

	char *l_str = NULL;
	bool ok = true;

	try {
		l_str = copyFrom(str); // try block will catch errors.
		mf_Set_SDR_EXTR_ID(l_str);
		m_extr_id = str;
	} catch (...) { ok = false; }

	if (l_str) delete l_str;

	return (ok ? m_extr_id : g_emptyString);
}



///////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////


CAslCallbacks::CAslStdf::CWir::CWir()
{
	sendToDebugStream("CAslCallbacks::CAslStdf::CWir::CWir()", FUNCTION_TRACE);
	mf_Get_WIR_WAFER_ID = NULL;
	mf_Set_WIR_WAFER_ID = NULL;

	m_wafer_id = "";
}

CAslCallbacks::CAslStdf::CWir::~CWir()
{
	sendToDebugStream("CAslCallbacks::CAslStdf::CWir::~CWir()", FUNCTION_TRACE);
}

bool CAslCallbacks::CAslStdf::CWir::resetFuncPtrs(HMODULE asl_ptr)
{
	sendToDebugStream("bool CAslCallbacks::CAslStdf::CWir::resetFuncPtrs(HMODULE asl_ptr)", FUNCTION_TRACE);
	bool ok = true;
	try { 
		mf_Get_WIR_WAFER_ID = (ASL_STDF_CHAR_P_VOID) GetProcAddress(asl_ptr, "?Get_WIR_WAFER_ID@@YAPADXZ");

		// WIR Set Functions
		mf_Set_WIR_WAFER_ID = (ASL_STDF_VOID_CHAR_P) GetProcAddress(asl_ptr, "?Set_WIR_WAFER_ID@@YAXPAD@Z");

	} catch (...) {ok = false; }

	return ok;
}

const std::string& CAslCallbacks::CAslStdf::CWir::wafer_id(void)
{
	sendToDebugStream("const std::string& CAslCallbacks::CAslStdf::CWir::wafer_id(void)", FUNCTION_TRACE);
	if (NULL == mf_Get_WIR_WAFER_ID) return g_emptyString;

	bool ok = true;
	try {
		STRING l_str;
		l_str = mf_Get_WIR_WAFER_ID();
		m_wafer_id = l_str;
	} catch (...) { ok = false; }

	return (ok ? m_wafer_id : g_emptyString);
}

const std::string& CAslCallbacks::CAslStdf::CWir::wafer_id(const std::string& str)
{
	sendToDebugStream("const std::string& CAslCallbacks::CAslStdf::CWir::wafer_id(const std::string& str)", FUNCTION_TRACE);
	if (NULL == mf_Set_WIR_WAFER_ID) return g_emptyString;

	char *l_str = NULL;
	bool ok = true;

	try {
		l_str = copyFrom(str); // try block will catch errors.
		mf_Set_WIR_WAFER_ID(l_str);
		m_wafer_id = str;
	} catch (...) { ok = false; }

	if (l_str) delete l_str;

	return (ok ? m_wafer_id : g_emptyString);
}


///////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////


CAslCallbacks::CAslStdf::CWrr::CWrr()
{
	sendToDebugStream("CAslCallbacks::CAslStdf::CWrr::CWrr()", FUNCTION_TRACE);
	mf_Get_WRR_PART_CNT = NULL;
	mf_Get_WRR_RTST_CNT = NULL;
	mf_Get_WRR_ABRT_CNT = NULL;
	mf_Get_WRR_GOOD_CNT = NULL;
	mf_Get_WRR_FUNC_CNT = NULL;
	mf_Get_WRR_WAFER_ID = NULL;
	mf_Get_WRR_FABWF_ID = NULL;
	mf_Get_WRR_FRAME_ID = NULL;
	mf_Get_WRR_MASK_ID = NULL;
	mf_Get_WRR_USR_DESC = NULL;
	mf_Get_WRR_EXC_DESC = NULL;

	mf_Set_WRR_PART_CNT = NULL;
	mf_Set_WRR_RTST_CNT = NULL;
	mf_Set_WRR_ABRT_CNT = NULL;
	mf_Set_WRR_GOOD_CNT = NULL;
	mf_Set_WRR_FUNC_CNT = NULL;
	mf_Set_WRR_WAFER_ID = NULL;
	mf_Set_WRR_FABWF_ID = NULL;
	mf_Set_WRR_FRAME_ID = NULL;
	mf_Set_WRR_MASK_ID = NULL;
	mf_Set_WRR_USR_DESC = NULL;
	mf_Set_WRR_EXC_DESC = NULL;

    m_wafer_id = "";
    m_fabwf_id = "";
    m_frame_id = "";
    m_mask_id = "";
    m_usr_desc = "";
    m_exc_desc = "";


}

CAslCallbacks::CAslStdf::CWrr::~CWrr()
{
	sendToDebugStream("CAslCallbacks::CAslStdf::CWrr::~CWrr()", FUNCTION_TRACE);
}

bool CAslCallbacks::CAslStdf::CWrr::resetFuncPtrs(HMODULE asl_ptr)
{
	sendToDebugStream("bool CAslCallbacks::CAslStdf::CWrr::resetFuncPtrs(HMODULE asl_ptr)", FUNCTION_TRACE);
	bool ok = true;
	try { 
	    mf_Get_WRR_PART_CNT = (ASL_STDF_ULONG_VOID) GetProcAddress(asl_ptr, "?Get_WRR_PART_CNT@@YAKXZ");
		mf_Get_WRR_RTST_CNT = (ASL_STDF_ULONG_VOID) GetProcAddress(asl_ptr, "?Get_WRR_RTST_CNT@@YAKXZ");
		mf_Get_WRR_ABRT_CNT = (ASL_STDF_ULONG_VOID) GetProcAddress(asl_ptr, "?Get_WRR_ABRT_CNT@@YAKXZ");
		mf_Get_WRR_GOOD_CNT = (ASL_STDF_ULONG_VOID) GetProcAddress(asl_ptr, "?Get_WRR_GOOD_CNT@@YAKXZ");
		mf_Get_WRR_FUNC_CNT = (ASL_STDF_ULONG_VOID) GetProcAddress(asl_ptr, "?Get_WRR_FUNC_CNT@@YAKXZ");
		mf_Get_WRR_WAFER_ID = (ASL_STDF_CHAR_P_VOID) GetProcAddress(asl_ptr, "?Get_WRR_WAFER_ID@@YAPADXZ");
		mf_Get_WRR_FABWF_ID = (ASL_STDF_CHAR_P_VOID) GetProcAddress(asl_ptr, "?Get_WRR_FABWF_ID@@YAPADXZ");
		mf_Get_WRR_FRAME_ID = (ASL_STDF_CHAR_P_VOID) GetProcAddress(asl_ptr, "?Get_WRR_FRAME_ID@@YAPADXZ");
		mf_Get_WRR_MASK_ID = (ASL_STDF_CHAR_P_VOID) GetProcAddress(asl_ptr, "?Get_WRR_MASK_ID@@YAPADXZ");
		mf_Get_WRR_USR_DESC = (ASL_STDF_CHAR_P_VOID) GetProcAddress(asl_ptr, "?Get_WRR_USR_DESC@@YAPADXZ");
		mf_Get_WRR_EXC_DESC = (ASL_STDF_CHAR_P_VOID) GetProcAddress(asl_ptr, "?Get_WRR_EXC_DESC@@YAPADXZ");

		// WRR Set Functions
		mf_Set_WRR_PART_CNT = (ASL_STDF_VOID_ULONG) GetProcAddress(asl_ptr, "?Set_WRR_PART_CNT@@YAXK@Z");
		mf_Set_WRR_RTST_CNT = (ASL_STDF_VOID_ULONG) GetProcAddress(asl_ptr, "?Set_WRR_RTST_CNT@@YAXK@Z");
		mf_Set_WRR_ABRT_CNT = (ASL_STDF_VOID_ULONG) GetProcAddress(asl_ptr, "?Set_WRR_ABRT_CNT@@YAXK@Z");
		mf_Set_WRR_GOOD_CNT = (ASL_STDF_VOID_ULONG) GetProcAddress(asl_ptr, "?Set_WRR_GOOD_CNT@@YAXK@Z");
		mf_Set_WRR_FUNC_CNT = (ASL_STDF_VOID_ULONG) GetProcAddress(asl_ptr, "?Set_WRR_FUNC_CNT@@YAXK@Z");
		mf_Set_WRR_WAFER_ID = (ASL_STDF_VOID_CHAR_P) GetProcAddress(asl_ptr, "?Set_WRR_WAFER_ID@@YAXPAD@Z");
		mf_Set_WRR_FABWF_ID = (ASL_STDF_VOID_CHAR_P) GetProcAddress(asl_ptr, "?Set_WRR_FABWF_ID@@YAXPAD@Z");
		mf_Set_WRR_FRAME_ID = (ASL_STDF_VOID_CHAR_P) GetProcAddress(asl_ptr, "?Set_WRR_FRAME_ID@@YAXPAD@Z");
		mf_Set_WRR_MASK_ID = (ASL_STDF_VOID_CHAR_P) GetProcAddress(asl_ptr, "?Set_WRR_MASK_ID@@YAXPAD@Z");
		mf_Set_WRR_USR_DESC = (ASL_STDF_VOID_CHAR_P) GetProcAddress(asl_ptr, "?Set_WRR_USR_DESC@@YAXPAD@Z");
		mf_Set_WRR_EXC_DESC = (ASL_STDF_VOID_CHAR_P) GetProcAddress(asl_ptr, "?Set_WRR_EXC_DESC@@YAXPAD@Z");

	} catch (...) {ok = false; }

	return ok;
}
unsigned long CAslCallbacks::CAslStdf::CWrr::part_cnt(void)
{
	sendToDebugStream("unsigned long CAslCallbacks::CAslStdf::CWrr::part_cnt(void)", FUNCTION_TRACE);
	if (NULL == mf_Get_WRR_PART_CNT) return (unsigned long)(-1);

	bool ok = true;
    unsigned long l_ul = 0;
	try {
		l_ul = mf_Get_WRR_PART_CNT();
	} catch (...) { ok = false; }

	return (ok ? l_ul : (unsigned long)(-1));
}

unsigned long CAslCallbacks::CAslStdf::CWrr::part_cnt(unsigned long ul)
{
	sendToDebugStream("unsigned long CAslCallbacks::CAslStdf::CWrr::part_cnt(unsigned long ul)", FUNCTION_TRACE);
	if (NULL == mf_Set_WRR_PART_CNT) return (unsigned long)(-1);

	bool ok = true;
	try {
		mf_Set_WRR_PART_CNT(ul);
	} catch (...) { ok = false; }

	return (ok ? ul : (unsigned long)(-1));
}

unsigned long CAslCallbacks::CAslStdf::CWrr::rtst_cnt(void)
{
	sendToDebugStream("unsigned long CAslCallbacks::CAslStdf::CWrr::rtst_cnt(void)", FUNCTION_TRACE);
	if (NULL == mf_Get_WRR_RTST_CNT) return (unsigned long)(-1);

	bool ok = true;
    unsigned long l_ul = 0;
	try {
		l_ul = mf_Get_WRR_RTST_CNT();
	} catch (...) { ok = false; }

	return (ok ? l_ul : (unsigned long)(-1));
}

unsigned long CAslCallbacks::CAslStdf::CWrr::rtst_cnt(unsigned long ul)
{
	sendToDebugStream("unsigned long CAslCallbacks::CAslStdf::CWrr::rtst_cnt(unsigned long ul)", FUNCTION_TRACE);
	if (NULL == mf_Set_WRR_RTST_CNT) return (unsigned long)(-1);

	bool ok = true;
	try {
		mf_Set_WRR_RTST_CNT(ul);
	} catch (...) { ok = false; }

	return (ok ? ul : (unsigned long)(-1));
}

unsigned long CAslCallbacks::CAslStdf::CWrr::abrt_cnt(void)
{
	sendToDebugStream("unsigned long CAslCallbacks::CAslStdf::CWrr::abrt_cnt(void)", FUNCTION_TRACE);
	if (NULL == mf_Get_WRR_ABRT_CNT) return (unsigned long)(-1);

	bool ok = true;
    unsigned long l_ul = 0;
	try {
		l_ul = mf_Get_WRR_ABRT_CNT();
	} catch (...) { ok = false; }

	return (ok ? l_ul : (unsigned long)(-1));
}

unsigned long CAslCallbacks::CAslStdf::CWrr::abrt_cnt(unsigned long ul)
{
	sendToDebugStream("unsigned long CAslCallbacks::CAslStdf::CWrr::abrt_cnt(unsigned long ul)", FUNCTION_TRACE);
	if (NULL == mf_Set_WRR_ABRT_CNT) return (unsigned long)(-1);

	bool ok = true;
	try {
		mf_Set_WRR_ABRT_CNT(ul);
	} catch (...) { ok = false; }

	return (ok ? ul : (unsigned long)(-1));
}

unsigned long CAslCallbacks::CAslStdf::CWrr::good_cnt(void)
{
	sendToDebugStream("unsigned long CAslCallbacks::CAslStdf::CWrr::good_cnt(void)", FUNCTION_TRACE);
	if (NULL == mf_Get_WRR_GOOD_CNT) return (unsigned long)(-1);

	bool ok = true;
    unsigned long l_ul = 0;
	try {
		l_ul = mf_Get_WRR_GOOD_CNT();
	} catch (...) { ok = false; }

	return (ok ? l_ul : (unsigned long)(-1));
}

unsigned long CAslCallbacks::CAslStdf::CWrr::good_cnt(unsigned long ul)
{
	sendToDebugStream("unsigned long CAslCallbacks::CAslStdf::CWrr::good_cnt(unsigned long ul)", FUNCTION_TRACE);
	if (NULL == mf_Set_WRR_GOOD_CNT) return (unsigned long)(-1);

	bool ok = true;
	try {
		mf_Set_WRR_GOOD_CNT(ul);
	} catch (...) { ok = false; }

	return (ok ? ul : (unsigned long)(-1));
}

unsigned long CAslCallbacks::CAslStdf::CWrr::func_cnt(void)
{
	sendToDebugStream("unsigned long CAslCallbacks::CAslStdf::CWrr::func_cnt(void)", FUNCTION_TRACE);
	if (NULL == mf_Get_WRR_FUNC_CNT) return (unsigned long)(-1);

	bool ok = true;
    unsigned long l_ul = 0;
	try {
		l_ul = mf_Get_WRR_FUNC_CNT();
	} catch (...) { ok = false; }

	return (ok ? l_ul : (unsigned long)(-1));
}

unsigned long CAslCallbacks::CAslStdf::CWrr::func_cnt(unsigned long ul)
{
	sendToDebugStream("unsigned long CAslCallbacks::CAslStdf::CWrr::func_cnt(unsigned long ul)", FUNCTION_TRACE);
	if (NULL == mf_Set_WRR_FUNC_CNT) return (unsigned long)(-1);

	bool ok = true;
	try {
		mf_Set_WRR_FUNC_CNT(ul);
	} catch (...) { ok = false; }

	return (ok ? ul : (unsigned long)(-1));
}

const std::string& CAslCallbacks::CAslStdf::CWrr::wafer_id(void)
{
	sendToDebugStream("const std::string& CAslCallbacks::CAslStdf::CWrr::wafer_id(void)", FUNCTION_TRACE);
	if (NULL == mf_Get_WRR_WAFER_ID) return g_emptyString;

	bool ok = true;
	try {
		STRING l_str;
		l_str = mf_Get_WRR_WAFER_ID();
		m_wafer_id = l_str;
	} catch (...) { ok = false; }

	return (ok ? m_wafer_id : g_emptyString);
}

const std::string& CAslCallbacks::CAslStdf::CWrr::wafer_id(const std::string& str)
{
	sendToDebugStream("const std::string& CAslCallbacks::CAslStdf::CWrr::wafer_id(const std::string& str)", FUNCTION_TRACE);
	if (NULL == mf_Set_WRR_WAFER_ID) return g_emptyString;

	char *l_str = NULL;
	bool ok = true;

	try {
		l_str = copyFrom(str); // try block will catch errors.
		mf_Set_WRR_WAFER_ID(l_str);
		m_wafer_id = str;
	} catch (...) { ok = false; }

	if (l_str) delete l_str;

	return (ok ? m_wafer_id : g_emptyString);
}

const std::string& CAslCallbacks::CAslStdf::CWrr::fabwf_id(void)
{
	sendToDebugStream("const std::string& CAslCallbacks::CAslStdf::CWrr::fabwf_id(void)", FUNCTION_TRACE);
	if (NULL == mf_Get_WRR_FABWF_ID) return g_emptyString;

	bool ok = true;
	try {
		STRING l_str;
		l_str = mf_Get_WRR_FABWF_ID();
		m_fabwf_id = l_str;
	} catch (...) { ok = false; }

	return (ok ? m_fabwf_id : g_emptyString);
}

const std::string& CAslCallbacks::CAslStdf::CWrr::fabwf_id(const std::string& str)
{
	sendToDebugStream("const std::string& CAslCallbacks::CAslStdf::CWrr::fabwf_id(const std::string& str)", FUNCTION_TRACE);
	if (NULL == mf_Set_WRR_FABWF_ID) return g_emptyString;

	char *l_str = NULL;
	bool ok = true;

	try {
		l_str = copyFrom(str); // try block will catch errors.
		mf_Set_WRR_FABWF_ID(l_str);
		m_fabwf_id = str;
	} catch (...) { ok = false; }

	if (l_str) delete l_str;

	return (ok ? m_fabwf_id : g_emptyString);
}

const std::string& CAslCallbacks::CAslStdf::CWrr::frame_id(void)
{
	sendToDebugStream("const std::string& CAslCallbacks::CAslStdf::CWrr::frame_id(void)", FUNCTION_TRACE);
	if (NULL == mf_Get_WRR_FRAME_ID) return g_emptyString;

	bool ok = true;
	try {
		STRING l_str;
		l_str = mf_Get_WRR_FRAME_ID();
		m_frame_id = l_str;
	} catch (...) { ok = false; }

	return (ok ? m_frame_id : g_emptyString);
}

const std::string& CAslCallbacks::CAslStdf::CWrr::frame_id(const std::string& str)
{
	sendToDebugStream("const std::string& CAslCallbacks::CAslStdf::CWrr::frame_id(const std::string& str)", FUNCTION_TRACE);
	if (NULL == mf_Set_WRR_FRAME_ID) return g_emptyString;

	char *l_str = NULL;
	bool ok = true;

	try {
		l_str = copyFrom(str); // try block will catch errors.
		mf_Set_WRR_FRAME_ID(l_str);
		m_frame_id = str;
	} catch (...) { ok = false; }

	if (l_str) delete l_str;

	return (ok ? m_frame_id : g_emptyString);
}

const std::string& CAslCallbacks::CAslStdf::CWrr::mask_id(void)
{
	sendToDebugStream("const std::string& CAslCallbacks::CAslStdf::CWrr::mask_id(void)", FUNCTION_TRACE);
	if (NULL == mf_Get_WRR_MASK_ID) return g_emptyString;

	bool ok = true;
	try {
		STRING l_str;
		l_str = mf_Get_WRR_MASK_ID();
		m_mask_id = l_str;
	} catch (...) { ok = false; }

	return (ok ? m_mask_id : g_emptyString);
}

const std::string& CAslCallbacks::CAslStdf::CWrr::mask_id(const std::string& str)
{
	sendToDebugStream("const std::string& CAslCallbacks::CAslStdf::CWrr::mask_id(const std::string& str)", FUNCTION_TRACE);
	if (NULL == mf_Set_WRR_MASK_ID) return g_emptyString;

	char *l_str = NULL;
	bool ok = true;

	try {
		l_str = copyFrom(str); // try block will catch errors.
		mf_Set_WRR_MASK_ID(l_str);
		m_mask_id = str;
	} catch (...) { ok = false; }

	if (l_str) delete l_str;

	return (ok ? m_mask_id : g_emptyString);
}

const std::string& CAslCallbacks::CAslStdf::CWrr::usr_desc(void)
{
	sendToDebugStream("const std::string& CAslCallbacks::CAslStdf::CWrr::usr_desc(void)", FUNCTION_TRACE);
	if (NULL == mf_Get_WRR_USR_DESC) return g_emptyString;

	bool ok = true;
	try {
		STRING l_str;
		l_str = mf_Get_WRR_USR_DESC();
		m_usr_desc = l_str;
	} catch (...) { ok = false; }

	return (ok ? m_usr_desc : g_emptyString);
}

const std::string& CAslCallbacks::CAslStdf::CWrr::usr_desc(const std::string& str)
{
	sendToDebugStream("const std::string& CAslCallbacks::CAslStdf::CWrr::usr_desc(const std::string& str)", FUNCTION_TRACE);
	if (NULL == mf_Set_WRR_USR_DESC) return g_emptyString;

	char *l_str = NULL;
	bool ok = true;

	try {
		l_str = copyFrom(str); // try block will catch errors.
		mf_Set_WRR_USR_DESC(l_str);
		m_usr_desc = str;
	} catch (...) { ok = false; }

	if (l_str) delete l_str;

	return (ok ? m_usr_desc : g_emptyString);
}

const std::string& CAslCallbacks::CAslStdf::CWrr::exc_desc(void)
{
	sendToDebugStream("const std::string& CAslCallbacks::CAslStdf::CWrr::exc_desc(void)", FUNCTION_TRACE);
	if (NULL == mf_Get_WRR_EXC_DESC) return g_emptyString;

	bool ok = true;
	try {
		STRING l_str;
		l_str = mf_Get_WRR_EXC_DESC();
		m_exc_desc = l_str;
	} catch (...) { ok = false; }

	return (ok ? m_exc_desc : g_emptyString);
}

const std::string& CAslCallbacks::CAslStdf::CWrr::exc_desc(const std::string& str)
{
	sendToDebugStream("const std::string& CAslCallbacks::CAslStdf::CWrr::exc_desc(const std::string& str)", FUNCTION_TRACE);
	if (NULL == mf_Set_WRR_EXC_DESC) return g_emptyString;

	char *l_str = NULL;
	bool ok = true;

	try {
		l_str = copyFrom(str); // try block will catch errors.
		mf_Set_WRR_EXC_DESC(l_str);
		m_exc_desc = str;
	} catch (...) { ok = false; }

	if (l_str) delete l_str;

	return (ok ? m_exc_desc : g_emptyString);
}


///////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////


CAslCallbacks::CAslStdf::CWcr::CWcr()
{
	sendToDebugStream("CAslCallbacks::CAslStdf::CWcr::CWcr()", FUNCTION_TRACE);
	mf_Get_WCR_WAFR_SIZ = NULL;
	mf_Get_WCR_DIE_HT = NULL;
	mf_Get_WCR_DIE_WID = NULL;
	mf_Get_WCR_WF_UNITS = NULL;
	mf_Get_WCR_WF_FLAT = NULL;
	mf_Get_WCR_CENTER_X = NULL;
	mf_Get_WCR_CENTER_Y = NULL;
	mf_Get_WCR_POS_X = NULL;
	mf_Get_WCR_POS_Y = NULL;

	mf_Set_WCR_WAFR_SIZ = NULL;
	mf_Set_WCR_DIE_HT = NULL;
	mf_Set_WCR_DIE_WID = NULL;
	mf_Set_WCR_WF_UNITS = NULL;
	mf_Set_WCR_WF_FLAT = NULL;
	mf_Set_WCR_CENTER_X = NULL;
	mf_Set_WCR_CENTER_Y = NULL;
	mf_Set_WCR_POS_X = NULL;
	mf_Set_WCR_POS_Y = NULL;
}

CAslCallbacks::CAslStdf::CWcr::~CWcr()
{
	sendToDebugStream("CAslCallbacks::CAslStdf::CWcr::~CWcr()", FUNCTION_TRACE);
}

bool CAslCallbacks::CAslStdf::CWcr::resetFuncPtrs(HMODULE asl_ptr)
{
	sendToDebugStream("bool CAslCallbacks::CAslStdf::CWcr::resetFuncPtrs(HMODULE asl_ptr)", FUNCTION_TRACE);
	bool ok = true;
	try { 
		mf_Get_WCR_WAFR_SIZ = (ASL_STDF_FLOAT_VOID) GetProcAddress(asl_ptr, "?Get_WCR_WAFR_SIZ@@YAMXZ");
		mf_Get_WCR_DIE_HT = (ASL_STDF_FLOAT_VOID) GetProcAddress(asl_ptr, "?Get_WCR_DIE_HT@@YAMXZ");
		mf_Get_WCR_DIE_WID = (ASL_STDF_FLOAT_VOID) GetProcAddress(asl_ptr, "?Get_WCR_DIE_WID@@YAMXZ");
		mf_Get_WCR_WF_UNITS = (ASL_STDF_UCHAR_VOID) GetProcAddress(asl_ptr, "?Get_WCR_WF_UNITS@@YAEXZ");
		mf_Get_WCR_WF_FLAT = (ASL_STDF_CHAR_VOID) GetProcAddress(asl_ptr, "?Get_WCR_WF_FLAT@@YADXZ");
		mf_Get_WCR_CENTER_X = (ASL_STDF_SHORT_VOID) GetProcAddress(asl_ptr, "?Get_WCR_CENTER_X@@YAFXZ");
		mf_Get_WCR_CENTER_Y = (ASL_STDF_SHORT_VOID) GetProcAddress(asl_ptr, "?Get_WCR_CENTER_Y@@YAFXZ");
		mf_Get_WCR_POS_X = (ASL_STDF_CHAR_VOID) GetProcAddress(asl_ptr, "?Get_WCR_POS_X@@YADXZ");
		mf_Get_WCR_POS_Y = (ASL_STDF_CHAR_VOID) GetProcAddress(asl_ptr, "?Get_WCR_POS_Y@@YADXZ");

		// WCR Set Functions
		mf_Set_WCR_WAFR_SIZ = (ASL_STDF_VOID_FLOAT) GetProcAddress(asl_ptr, "?Set_WCR_WAFR_SIZ@@YAXM@Z");
		mf_Set_WCR_DIE_HT = (ASL_STDF_VOID_FLOAT) GetProcAddress(asl_ptr, "?Set_WCR_DIE_HT@@YAXM@Z");
		mf_Set_WCR_DIE_WID = (ASL_STDF_VOID_FLOAT) GetProcAddress(asl_ptr, "?Set_WCR_DIE_WID@@YAXM@Z");
		mf_Set_WCR_WF_UNITS = (ASL_STDF_VOID_UCHAR) GetProcAddress(asl_ptr, "?Set_WCR_WF_UNITS@@YAXE@Z");
		mf_Set_WCR_WF_FLAT = (ASL_STDF_VOID_CHAR) GetProcAddress(asl_ptr, "?Set_WCR_WF_FLAT@@YAXD@Z");
		mf_Set_WCR_CENTER_X = (ASL_STDF_VOID_SHORT) GetProcAddress(asl_ptr, "?Set_WCR_CENTER_X@@YAXF@Z");
		mf_Set_WCR_CENTER_Y = (ASL_STDF_VOID_SHORT) GetProcAddress(asl_ptr, "?Set_WCR_CENTER_Y@@YAXF@Z");
		mf_Set_WCR_POS_X = (ASL_STDF_VOID_CHAR) GetProcAddress(asl_ptr, "?Set_WCR_POS_X@@YAXD@Z");
		mf_Set_WCR_POS_Y = (ASL_STDF_VOID_CHAR) GetProcAddress(asl_ptr, "?Set_WCR_POS_Y@@YAXD@Z");

	} catch (...) {ok = false; }

	return ok;
}

float CAslCallbacks::CAslStdf::CWcr::wafr_siz(void)
{
	sendToDebugStream("float CAslCallbacks::CAslStdf::CWcr::wafr_siz(void)", FUNCTION_TRACE);
	if (NULL == mf_Get_WCR_WAFR_SIZ) return 0.0;

	bool ok = true;
    float l_f = 0.0;
	try {
		l_f = mf_Get_WCR_WAFR_SIZ();
	} catch (...) { ok = false; }

	return (ok ? l_f : (float) 0.0 );
}

float CAslCallbacks::CAslStdf::CWcr::wafr_siz(float f)
{
	sendToDebugStream("float CAslCallbacks::CAslStdf::CWcr::wafr_siz(float f)", FUNCTION_TRACE);
	if (NULL == mf_Set_WCR_WAFR_SIZ) return 0.0;

	bool ok = true;
	try {
		mf_Set_WCR_WAFR_SIZ(f);
	} catch (...) { ok = false; }

	return (ok ? f : (float) 0.0 );
}

float CAslCallbacks::CAslStdf::CWcr::die_ht(void)
{
	sendToDebugStream("float CAslCallbacks::CAslStdf::CWcr::die_ht(void)", FUNCTION_TRACE);
	if (NULL == mf_Get_WCR_DIE_HT) return 0.0;

	bool ok = true;
    float l_f = 0;
	try {
		l_f = mf_Get_WCR_DIE_HT();
	} catch (...) { ok = false; }

	return (ok ? l_f : (float) 0.0 );
}

float CAslCallbacks::CAslStdf::CWcr::die_ht(float f)
{
	sendToDebugStream("float CAslCallbacks::CAslStdf::CWcr::die_ht(float f)", FUNCTION_TRACE);
	if (NULL == mf_Set_WCR_DIE_HT) return 0.0;

	bool ok = true;
	try {
		mf_Set_WCR_DIE_HT(f);
	} catch (...) { ok = false; }

	return (ok ? f : (float) 0.0 );
}

float CAslCallbacks::CAslStdf::CWcr::die_wid(void)
{
	sendToDebugStream("float CAslCallbacks::CAslStdf::CWcr::die_wid(void)", FUNCTION_TRACE);
	if (NULL == mf_Get_WCR_DIE_WID) return 0.0;

	bool ok = true;
    float l_f = 0;
	try {
		l_f = mf_Get_WCR_DIE_WID();
	} catch (...) { ok = false; }

	return (ok ? l_f : (float) 0.0 );
}

float CAslCallbacks::CAslStdf::CWcr::die_wid(float f)
{
	sendToDebugStream("float CAslCallbacks::CAslStdf::CWcr::die_wid(float f)", FUNCTION_TRACE);
	if (NULL == mf_Set_WCR_DIE_WID) return 0.0;

	bool ok = true;
	try {
		mf_Set_WCR_DIE_WID(f);
	} catch (...) { ok = false; }

	return (ok ? f : (float) 0.0 );
}

unsigned char CAslCallbacks::CAslStdf::CWcr::wf_units(void)
{
	sendToDebugStream("unsigned char CAslCallbacks::CAslStdf::CWcr::wf_units(void)", FUNCTION_TRACE);
	if (NULL == mf_Get_WCR_WF_UNITS) return '\0';

	bool ok = true;
    unsigned char l_uc = 0;
	try {
		l_uc = mf_Get_WCR_WF_UNITS();
	} catch (...) { ok = false; }

	return (ok ? l_uc : '\0');
}

unsigned char CAslCallbacks::CAslStdf::CWcr::wf_units(unsigned char uc)
{
	sendToDebugStream("unsigned char CAslCallbacks::CAslStdf::CWcr::wf_units(unsigned char uc)", FUNCTION_TRACE);
	if (NULL == mf_Set_WCR_WF_UNITS) return '\0';

	bool ok = true;
	try {
		mf_Set_WCR_WF_UNITS(uc);
	} catch (...) { ok = false; }

	return (ok ? uc : '\0');
}

char CAslCallbacks::CAslStdf::CWcr::wf_flat(void)
{
	sendToDebugStream("char CAslCallbacks::CAslStdf::CWcr::wf_flat(void)", FUNCTION_TRACE);
	if (NULL == mf_Get_WCR_WF_FLAT) return ' ';

	bool ok = true;
    char l_c = 0;
	try {
		l_c = mf_Get_WCR_WF_FLAT();
	} catch (...) { ok = false; }

	return (ok ? l_c : ' ');
}

char CAslCallbacks::CAslStdf::CWcr::wf_flat(char c)
{
	sendToDebugStream("char CAslCallbacks::CAslStdf::CWcr::wf_flat(char c)", FUNCTION_TRACE);
	if (NULL == mf_Set_WCR_WF_FLAT) return ' ';

	bool ok = true;
	try {
		mf_Set_WCR_WF_FLAT(c);
	} catch (...) { ok = false; }

	return (ok ? c : ' ');
}

short CAslCallbacks::CAslStdf::CWcr::center_x(void)
{
	sendToDebugStream("short CAslCallbacks::CAslStdf::CWcr::center_x(void)", FUNCTION_TRACE);
	if (NULL == mf_Get_WCR_CENTER_X) return -32768;

	bool ok = true;
    short l_s = 0;
	try {
		l_s = mf_Get_WCR_CENTER_X();
	} catch (...) { ok = false; }

	return (ok ? l_s : -32768);
}

short CAslCallbacks::CAslStdf::CWcr::center_x(short s)
{
	sendToDebugStream("short CAslCallbacks::CAslStdf::CWcr::center_x(short s)", FUNCTION_TRACE);
	if (NULL == mf_Set_WCR_CENTER_X) return -32768;

	bool ok = true;
	try {
		mf_Set_WCR_CENTER_X(s);
	} catch (...) { ok = false; }

	return (ok ? s : -32768);
}

short CAslCallbacks::CAslStdf::CWcr::center_y(void)
{
	sendToDebugStream("short CAslCallbacks::CAslStdf::CWcr::center_y(void)", FUNCTION_TRACE);
	if (NULL == mf_Get_WCR_CENTER_Y) return -32768;

	bool ok = true;
    short l_s = 0;
	try {
		l_s = mf_Get_WCR_CENTER_Y();
	} catch (...) { ok = false; }

	return (ok ? l_s : -32768);
}

short CAslCallbacks::CAslStdf::CWcr::center_y(short s)
{
	sendToDebugStream("short CAslCallbacks::CAslStdf::CWcr::center_y(short s)", FUNCTION_TRACE);
	if (NULL == mf_Set_WCR_CENTER_Y) return -32768;

	bool ok = true;
	try {
		mf_Set_WCR_CENTER_Y(s);
	} catch (...) { ok = false; }

	return (ok ? s : -32768);
}

char CAslCallbacks::CAslStdf::CWcr::wf_pos_x(void)
{
	sendToDebugStream("char CAslCallbacks::CAslStdf::CWcr::wf_pos_x(void)", FUNCTION_TRACE);
	if (NULL == mf_Get_WCR_POS_X) return ' ';

	bool ok = true;
    char l_c = 0;
	try {
		l_c = mf_Get_WCR_POS_X();
	} catch (...) { ok = false; }

	return (ok ? l_c : ' ');
}

char CAslCallbacks::CAslStdf::CWcr::wf_pos_x(char c)
{
	sendToDebugStream("char CAslCallbacks::CAslStdf::CWcr::wf_pos_x(char c)", FUNCTION_TRACE);
	if (NULL == mf_Set_WCR_POS_X) return ' ';

	bool ok = true;
	try {
		mf_Set_WCR_POS_X(c);
	} catch (...) { ok = false; }

	return (ok ? c : ' ');
}

char CAslCallbacks::CAslStdf::CWcr::wf_pos_y(void)
{
	sendToDebugStream("char CAslCallbacks::CAslStdf::CWcr::wf_pos_y(void)", FUNCTION_TRACE);
	if (NULL == mf_Get_WCR_POS_Y) return ' ';

	bool ok = true;
    char l_c = 0;
	try {
		l_c = mf_Get_WCR_POS_Y();
	} catch (...) { ok = false; }

	return (ok ? l_c : ' ');
}

char CAslCallbacks::CAslStdf::CWcr::wf_pos_y(char c)
{
	sendToDebugStream("char CAslCallbacks::CAslStdf::CWcr::wf_pos_y(char c)", FUNCTION_TRACE);
	if (NULL == mf_Set_WCR_POS_Y) return ' ';

	bool ok = true;
	try {
		mf_Set_WCR_POS_Y(c);
	} catch (...) { ok = false; }

	return (ok ? c : ' ');
}


///////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////


CAslCallbacks::CAslStdf::CPtr::CPtr()
{
	sendToDebugStream("CAslCallbacks::CAslStdf::CPtr::CPtr()", FUNCTION_TRACE);
	mf_Get_PTR_C_RESFMT = NULL;
	mf_Get_PTR_C_LLMFMT = NULL;
	mf_Get_PTR_C_HLMFMT = NULL;

	mf_Set_PTR_C_RESFMT = NULL;
	mf_Set_PTR_C_LLMFMT = NULL;
	mf_Set_PTR_C_HLMFMT = NULL;

	m_c_resfmt = "";
	m_c_llmfmt = "";
	m_c_hlmfmt = "";
}

CAslCallbacks::CAslStdf::CPtr::~CPtr()
{
	sendToDebugStream("CAslCallbacks::CAslStdf::CPtr::~CPtr()", FUNCTION_TRACE);
}

bool CAslCallbacks::CAslStdf::CPtr::resetFuncPtrs(HMODULE asl_ptr)
{
	sendToDebugStream("bool CAslCallbacks::CAslStdf::CPtr::resetFuncPtrs(HMODULE asl_ptr)", FUNCTION_TRACE);
	bool ok = true;
	try { 
		mf_Get_PTR_C_RESFMT = (ASL_STDF_CHAR_P_VOID) GetProcAddress(asl_ptr, "?Get_PTR_C_RESFMT@@YAPADXZ");
		mf_Get_PTR_C_LLMFMT = (ASL_STDF_CHAR_P_VOID) GetProcAddress(asl_ptr, "?Get_PTR_C_LLMFMT@@YAPADXZ");
		mf_Get_PTR_C_HLMFMT = (ASL_STDF_CHAR_P_VOID) GetProcAddress(asl_ptr, "?Get_PTR_C_HLMFMT@@YAPADXZ");

		// PTR Set Functions
		mf_Set_PTR_C_RESFMT = (ASL_STDF_VOID_CHAR_P) GetProcAddress(asl_ptr, "?Set_PTR_C_RESFMT@@YAXPAD@Z");
		mf_Set_PTR_C_LLMFMT = (ASL_STDF_VOID_CHAR_P) GetProcAddress(asl_ptr, "?Set_PTR_C_LLMFMT@@YAXPAD@Z");
		mf_Set_PTR_C_HLMFMT = (ASL_STDF_VOID_CHAR_P) GetProcAddress(asl_ptr, "?Set_PTR_C_HLMFMT@@YAXPAD@Z");


	} catch (...) {ok = false; }

	return ok;
}

const std::string& CAslCallbacks::CAslStdf::CPtr::c_resfmt(void)
{
	sendToDebugStream("const std::string& CAslCallbacks::CAslStdf::CPtr::c_resfmt(void)", FUNCTION_TRACE);
	if (NULL == mf_Get_PTR_C_RESFMT) return g_emptyString;

	bool ok = true;
	try {
		STRING l_str;
		l_str = mf_Get_PTR_C_RESFMT();
		m_c_resfmt = l_str;
	} catch (...) { ok = false; }

	return (ok ? m_c_resfmt : g_emptyString);
}

const std::string& CAslCallbacks::CAslStdf::CPtr::c_resfmt(const std::string& str)
{
	sendToDebugStream("const std::string& CAslCallbacks::CAslStdf::CPtr::c_resfmt(const std::string& str)", FUNCTION_TRACE);
	if (NULL == mf_Set_PTR_C_RESFMT) return g_emptyString;

	char *l_str = NULL;
	bool ok = true;

	try {
		l_str = copyFrom(str); // try block will catch errors.
		mf_Set_PTR_C_RESFMT(l_str);
		m_c_resfmt = str;
	} catch (...) { ok = false; }

	if (l_str) delete l_str;

	return (ok ? m_c_resfmt : g_emptyString);
}

const std::string& CAslCallbacks::CAslStdf::CPtr::c_llmfmt(void)
{
	sendToDebugStream("const std::string& CAslCallbacks::CAslStdf::CPtr::c_llmfmt(void)", FUNCTION_TRACE);
	if (NULL == mf_Get_PTR_C_LLMFMT) return g_emptyString;

	bool ok = true;
	try {
		STRING l_str;
		l_str = mf_Get_PTR_C_LLMFMT();
		m_c_llmfmt = l_str;
	} catch (...) { ok = false; }

	return (ok ? m_c_llmfmt : g_emptyString);
}

const std::string& CAslCallbacks::CAslStdf::CPtr::c_llmfmt(const std::string& str)
{
	sendToDebugStream("const std::string& CAslCallbacks::CAslStdf::CPtr::c_llmfmt(const std::string& str)", FUNCTION_TRACE);
	if (NULL == mf_Set_PTR_C_LLMFMT) return g_emptyString;

	char *l_str = NULL;
	bool ok = true;

	try {
		l_str = copyFrom(str); // try block will catch errors.
		mf_Set_PTR_C_LLMFMT(l_str);
		m_c_llmfmt = str;
	} catch (...) { ok = false; }

	if (l_str) delete l_str;

	return (ok ? m_c_llmfmt : g_emptyString);
}

const std::string& CAslCallbacks::CAslStdf::CPtr::c_hlmfmt(void)
{
	sendToDebugStream("const std::string& CAslCallbacks::CAslStdf::CPtr::c_hlmfmt(void)", FUNCTION_TRACE);
	if (NULL == mf_Get_PTR_C_HLMFMT) return g_emptyString;

	bool ok = true;
	try {
		STRING l_str;
		l_str = mf_Get_PTR_C_HLMFMT();
		m_c_hlmfmt = l_str;
	} catch (...) { ok = false; }

	return (ok ? m_c_hlmfmt : g_emptyString);
}

const std::string& CAslCallbacks::CAslStdf::CPtr::c_hlmfmt(const std::string& str)
{
	sendToDebugStream("const std::string& CAslCallbacks::CAslStdf::CPtr::c_hlmfmt(const std::string& str)", FUNCTION_TRACE);
	if (NULL == mf_Set_PTR_C_HLMFMT) return g_emptyString;

	char *l_str = NULL;
	bool ok = true;

	try {
		l_str = copyFrom(str); // try block will catch errors.
		mf_Set_PTR_C_HLMFMT(l_str);
		m_c_hlmfmt = str;
	} catch (...) { ok = false; }

	if (l_str) delete l_str;

	return (ok ? m_c_hlmfmt : g_emptyString);
}


///////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////

