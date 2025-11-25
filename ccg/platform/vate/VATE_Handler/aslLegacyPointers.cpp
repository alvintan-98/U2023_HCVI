#define CURI_PLATFORM_USE_WINDOWS_H
#include <cmos_curi_platform.h>

#define ASL2CURI_USE_MAPMEM
#include "asl_headers.h"
#undef ASL2CURI_USE_MAPMEM

// Get the virutal interface
#include "vate_user_production_interface.h"

#include "aslCallbacks.h"

#include "asl2Curi.h"

#ifdef _DEBUG
// #define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif


// For some reason these are created in handler.cpp instead of one of the ASL modules, build the links here
// so we have easy access to getCtrl() for the aslCallback functions.

__declspec(dllexport) BOOL redirectAppendLotSummaryComment(STRING &comment);
BOOL (*AppendLotSummaryComment)(STRING &comment) = redirectAppendLotSummaryComment;

BOOL redirectAppendLotSummaryComment(STRING &comment) 
{
	sendToDebugStream("BOOL redirectAppendLotSummaryComment(STRING &comment)", FUNCTION_TRACE);
#ifndef _HANDLER_PRE_50_HEADER_SWITCH_

	return (getCtrl().getAslCB().AppendLotSummaryComment(comment.GetStringPtr()) ? TRUE : FALSE);

#else

	const char *p = comment;
	std::string l_str("");
	if (p != NULL) l_str = p;
	return (getCtrl().getAslCB().AppendLotSummaryComment(l_str) ? TRUE : FALSE);

#endif
}


//==============
__declspec(dllexport) BOOL redirectSetTesterType(STRING &testertype);
BOOL (*SetTesterType) (STRING &testertype) = redirectSetTesterType;

BOOL redirectSetTesterType(STRING &testertype)
{
	sendToDebugStream("BOOL redirectSetTesterType(STRING &testertype)", FUNCTION_TRACE);
#ifndef _HANDLER_PRE_50_HEADER_SWITCH_

	return (getCtrl().getAslCB().TesterType(testertype.GetStringPtr()) ? TRUE : FALSE);

#else

	const char *p = testertype;
	std::string l_str("");
	if (p != NULL) l_str = p;
	return (getCtrl().getAslCB().TesterType(l_str) ? TRUE : FALSE);

#endif

}
//==============
__declspec(dllexport) BOOL redirectSetResultTypeID(const char *id_name, short site_i);
BOOL (*SetResultTypeID) (const char *id_name, short site_i) = redirectSetResultTypeID;

BOOL redirectSetResultTypeID(const char *id_name, short site_i)
{
	sendToDebugStream("BOOL redirectSetResultTypeID(const char *id_name, short site_i)", FUNCTION_TRACE);
	std::string l_str("");
	if (id_name != NULL) l_str = id_name;
	return (getCtrl().getAslCB().ResultTypeID(l_str, site_i) ? TRUE : FALSE);
}
//==============
__declspec(dllexport) BOOL redirectGetProgramName(STRING &program_name);
BOOL (*GetProgramName) (STRING &program_name) = redirectGetProgramName;

BOOL redirectGetProgramName(STRING &program_name)
{
	sendToDebugStream("BOOL redirectGetProgramName(STRING &program_name)", FUNCTION_TRACE);
	const std::string& l_str =  getCtrl().getAslCB().ProgramName();
	if (l_str.length() < 1) return FALSE;
	program_name = l_str.c_str();
	return true;
}

//==============
__declspec(dllexport) BOOL redirectSetProgramName(STRING &program_name);
BOOL (*SetProgramName) (STRING &program_name) = redirectSetProgramName;

BOOL redirectSetProgramName(STRING &program_name)
{
	sendToDebugStream("BOOL redirectSetProgramName(STRING &program_name)", FUNCTION_TRACE);
#ifndef _HANDLER_PRE_50_HEADER_SWITCH_

	return (getCtrl().getAslCB().ProgramName(program_name.GetStringPtr()) ? TRUE : FALSE);

#else

	const char *p = program_name;
	std::string l_str("");
	if (p != NULL) l_str = p;
	return (getCtrl().getAslCB().ProgramName(l_str) ? TRUE : FALSE);

#endif
}


//==============
__declspec(dllexport) BOOL redirectSendErrorMessage(STRING &smessage);
BOOL (*SendErrorMessage)(STRING &smessage) = redirectSendErrorMessage;

BOOL redirectSendErrorMessage(STRING &smessage)
{
	sendToDebugStream("BOOL redirectSendErrorMessage(STRING &smessage)", FUNCTION_TRACE);
#ifndef _HANDLER_PRE_50_HEADER_SWITCH_

	return (getCtrl().getAslCB().SendErrorMessage(smessage.GetStringPtr()) ? TRUE : FALSE);

#else

	const char *p = smessage;
	std::string l_str("");
	if (p != NULL) l_str = p;
	return (getCtrl().getAslCB().SendErrorMessage(l_str) ? TRUE : FALSE);

#endif
}
//==============
__declspec(dllexport) BOOL redirectSetAutoLoading(void);
BOOL (*SetAutoLoading)() = redirectSetAutoLoading;

BOOL redirectSetAutoLoading(void)
{
	sendToDebugStream("BOOL redirectSetAutoLoading(void)", FUNCTION_TRACE);
	return (getCtrl().getAslCB().AutoLoading(true) ? TRUE : FALSE);
}

//==============
__declspec(dllexport) BOOL redirectClearAutoLoading(void);
BOOL (*ClearAutoLoading)() = redirectClearAutoLoading;

BOOL redirectClearAutoLoading(void)
{
	sendToDebugStream("BOOL redirectClearAutoLoading(void)", FUNCTION_TRACE);
	return (getCtrl().getAslCB().AutoLoading(false) ? TRUE : FALSE);
}

//==============
__declspec(dllexport) BOOL redirectGetLimitSetName(STRING &limitset_name);
BOOL (*GetLimitSetName) (STRING &limitset_name) = redirectGetLimitSetName;

BOOL redirectGetLimitSetName(STRING &limitset_name)
{
	sendToDebugStream("BOOL redirectGetLimitSetName(STRING &limitset_name)", FUNCTION_TRACE);
	std::string l_str = getCtrl().getAslCB().LimitSet();
	if (l_str.length() > 0) {
		limitset_name = l_str.c_str();
		return TRUE;
	}
	return FALSE;
}

//==============
__declspec(dllexport) BOOL redirectSetLimitSetName(STRING &limitset_name);
BOOL (*SetLimitSetName) (STRING &limitset_name) = redirectSetLimitSetName;

BOOL redirectSetLimitSetName(STRING &limitset_name)
{
	sendToDebugStream("BOOL redirectSetLimitSetName(STRING &limitset_name)", FUNCTION_TRACE);
#ifndef _HANDLER_PRE_50_HEADER_SWITCH_

	return (getCtrl().getAslCB().LimitSet(limitset_name.GetStringPtr()) ? TRUE : FALSE);

#else

	const char *p = limitset_name;
	std::string l_str("");
	if (p != NULL) l_str = p;
	return (getCtrl().getAslCB().LimitSet(l_str) ? TRUE : FALSE);

#endif
}
//==============
__declspec(dllexport) BOOL redirectRunModalDialog(ModalDialogDescription *mdd);
BOOL (*RunModalDialog) (ModalDialogDescription *mdd) = redirectRunModalDialog;

BOOL redirectRunModalDialog(ModalDialogDescription *mdd)
{
	sendToDebugStream("BOOL redirectRunModalDialog(ModalDialogDescription *mdd)", FUNCTION_TRACE);
	return (getCtrl().getAslCB().RunModalDialog(mdd) ? TRUE : FALSE);
}

//==============
__declspec(dllexport) BOOL redirectGetUserInfoObject(UserInfo *user_info);
BOOL (*GetUserInfoObject) (UserInfo *user_info) = redirectGetUserInfoObject;

// This implementation may not work, may need to get the actual pointer as
// I am not sure how the test programs may be using this.

BOOL redirectGetUserInfoObject(UserInfo *user_info)
{
	sendToDebugStream("BOOL redirectGetUserInfoObject(UserInfo *user_info)", FUNCTION_TRACE);
	return (getCtrl().getAslCB().GetUserInfoObject(user_info) ? TRUE : FALSE);
}

//==============
__declspec(dllexport) BOOL redirectClearLotSummaryComments(void);
BOOL (*ClearLotSummaryComments) (void) = redirectClearLotSummaryComments;

BOOL redirectClearLotSummaryComments(void)
{
	sendToDebugStream("BOOL redirectClearLotSummaryComments(void)", FUNCTION_TRACE);
	return (getCtrl().getAslCB().ClearLotSummaryComments() ? TRUE : FALSE);
}

//==============
__declspec(dllexport) BOOL redirectGetSerialNum(STRING &serialno);
BOOL (*GetSerialNum) (STRING &serialno) = redirectGetSerialNum;

BOOL redirectGetSerialNum(STRING &serialno)
{
	sendToDebugStream("BOOL redirectGetSerialNum(STRING &serialno)", FUNCTION_TRACE);
	const std::string& sn = getCtrl().getAslCB().SerialNumber();
	if (sn.length() == 0) return FALSE;
	serialno = sn.c_str();
	return TRUE;
}

//==============
__declspec(dllexport) BOOL redirectSetSerialNum(STRING &serialno);
BOOL (*SetSerialNum) (STRING &serialno) = redirectSetSerialNum;

BOOL redirectSetSerialNum(STRING &serialno)
{
	sendToDebugStream("BOOL redirectSetSerialNum(STRING &serialno)", FUNCTION_TRACE);
#ifndef _HANDLER_PRE_50_HEADER_SWITCH_

	return (getCtrl().getAslCB().SerialNumber(serialno.GetStringPtr()) ? TRUE : FALSE);

#else

	const char *p = serialno;
	std::string l_str("");
	if (p != NULL) l_str = p;
	return (getCtrl().getAslCB().SerialNumber(l_str) ? TRUE : FALSE);

#endif
}
//==============
__declspec(dllexport) BOOL redirectGetLotIDName(STRING &name);
BOOL (*GetLotIDName)(STRING &name) = redirectGetLotIDName;

BOOL redirectGetLotIDName(STRING &name)
{
	sendToDebugStream("BOOL redirectGetLotIDName(STRING &name)", FUNCTION_TRACE);
	const std::string& l_str = getCtrl().getAslCB().LotID();
	if (l_str.length() > 0) {
		name = l_str.c_str();
		return TRUE;
	}
	return FALSE;
}
//==============
__declspec(dllexport) BOOL redirectSetLotIDName(STRING &name);
BOOL (*SetLotIDName)(STRING &name) = redirectSetLotIDName;

BOOL redirectSetLotIDName(STRING &name)
{
	sendToDebugStream("BOOL redirectSetLotIDName(STRING &name)", FUNCTION_TRACE);
#ifndef _HANDLER_PRE_50_HEADER_SWITCH_

	return (getCtrl().getAslCB().LotID(name.GetStringPtr()) ? TRUE : FALSE);

#else

	const char *p = name;
	std::string l_str("");
	if (p != NULL) l_str = p;
	return (getCtrl().getAslCB().LotID(l_str) ? TRUE : FALSE);

#endif
}
//==============
__declspec(dllexport) BOOL redirectRunProgram(void);
BOOL (*RunProgram) (void) = redirectRunProgram;

BOOL redirectRunProgram(void)
{
	sendToDebugStream("BOOL redirectRunProgram(void)", FUNCTION_TRACE);
	return (getCtrl().getAslCB().RunProgram() ? TRUE : FALSE);
}

//==============
__declspec(dllexport) BOOL redirectStopProgram(void);
BOOL (*StopProgram) (void) = redirectStopProgram;

BOOL redirectStopProgram(void)
{
	sendToDebugStream("BOOL redirectStopProgram(void)", FUNCTION_TRACE);
	return (getCtrl().getAslCB().StopProgram() ? TRUE : FALSE);
}

//==============
__declspec(dllexport) void redirectGetHandlerInfo(char *ipaddress, char *start_pulse, char *stop_pulse, bool *auto_wafer);
void (*GetHandlerInfo)(char *ipaddress, char *start_pulse, char *stop_pulse, bool *auto_wafer) = redirectGetHandlerInfo;

void redirectGetHandlerInfo(char *ipaddress, char *start_pulse, char *stop_pulse, bool *auto_wafer)
{
	sendToDebugStream("void redirectGetHandlerInfo(char *ipaddress, char *start_pulse, char *stop_pulse, bool *auto_wafer)", FUNCTION_TRACE);
	std::string ip(""), sp(""), stp("");
	bool aw = false;
	bool ok = getCtrl().getAslCB().GetHandlerInfo(ip, sp, stp, aw);
	if (!ok) return;

	try {
		if ((NULL != ipaddress) && (ip.length() > 0)) strcpy(ipaddress, ip.c_str());
		if ((NULL != start_pulse) && (sp.length() > 0)) strcpy(start_pulse, sp.c_str());
		if ((NULL != stop_pulse) && (stp.length() > 0)) strcpy(stop_pulse, stp.c_str());
		if (NULL != auto_wafer) *auto_wafer = aw;
	} catch (...) {}

	return;
}

//==============
__declspec(dllexport) BOOL redirectSendCommStatus(STRING &name);
BOOL (*SendCommStatus)(STRING &name) = redirectSendCommStatus;

BOOL redirectSendCommStatus(STRING &name)
{
	sendToDebugStream("BOOL redirectSendCommStatus(STRING &name)", FUNCTION_TRACE);
#ifndef _HANDLER_PRE_50_HEADER_SWITCH_

	return (getCtrl().getAslCB().SendCommStatus(name.GetStringPtr()) ? TRUE : FALSE);

#else

	const char *p = name;
	std::string l_str("");
	if (p != NULL) l_str = p;
	return (getCtrl().getAslCB().SendCommStatus(l_str) ? TRUE : FALSE);

#endif
}

//==============
__declspec(dllexport) BOOL redirectNewLot(void);
BOOL (*NewLot)(void) = redirectNewLot;

BOOL redirectNewLot(void)
{
	sendToDebugStream("BOOL redirectNewLot(void)", FUNCTION_TRACE);
	return (getCtrl().getAslCB().NewLot() ? TRUE : FALSE);
}

//==============
__declspec(dllexport) void redirectGetProgramLotID(STRING &lotid);
void (*GetProgramLotID)(STRING &lotid) = redirectGetProgramLotID;

void redirectGetProgramLotID(STRING &lotid)
{
	sendToDebugStream("void redirectGetProgramLotID(STRING &lotid)", FUNCTION_TRACE);
	const std::string& l_str = getCtrl().getAslCB().LotID();
	if (l_str.length() > 0) lotid = l_str.c_str();
	else lotid = "";
}

//==============
__declspec(dllexport) void redirectSetProgramLotID(STRING &lotid);
void (*SetProgramLotID)(STRING &lotid) = redirectSetProgramLotID;

void redirectSetProgramLotID(STRING &lotid)
{
	sendToDebugStream("void redirectSetProgramLotID(STRING &lotid)", FUNCTION_TRACE);
#ifndef _HANDLER_PRE_50_HEADER_SWITCH_

	getCtrl().getAslCB().LotID(lotid.GetStringPtr());

#else

	const char *p = lotid;
	std::string l_str("");
	if (p != NULL) l_str = p;
	getCtrl().getAslCB().LotID(l_str);

#endif
}

//==============
__declspec(dllexport) unsigned long redirectGetProgramTotalPass(void);
unsigned long (*GetProgramTotalPass)(void) = redirectGetProgramTotalPass;

unsigned long redirectGetProgramTotalPass(void)
{
	sendToDebugStream("unsigned long redirectGetProgramTotalPass(void)", FUNCTION_TRACE);
	unsigned long p = 0, f = 0;
	bool ok = getCtrl().getAslCB().GetProgramTotals(p, f);
		
	return (ok ? p : 0);
}

//==============
__declspec(dllexport) unsigned long redirectGetProgramTotalFail(void);
unsigned long (*GetProgramTotalFail)(void) = redirectGetProgramTotalFail;

unsigned long redirectGetProgramTotalFail(void)
{
	sendToDebugStream("unsigned long redirectGetProgramTotalFail(void)", FUNCTION_TRACE);
	unsigned long p = 0, f = 0;
	bool ok = getCtrl().getAslCB().GetProgramTotals(p, f);
		
	return (ok ? f : 0);
}

//==============
__declspec(dllexport) char redirectGetProgramAbortAutoRun(void);
char (*GetProgramAbortAutoRun)(void) = redirectGetProgramAbortAutoRun;

char redirectGetProgramAbortAutoRun(void)
{
	sendToDebugStream("char redirectGetProgramAbortAutoRun(void)", FUNCTION_TRACE);
	return getCtrl().getAslCB().ProgramAbortAutoRun();
}

//==============
__declspec(dllexport) void redirectSetProgramAbortAutoRun(char abortflag);
void (*SetProgramAbortAutoRun)(char abortflag) = redirectSetProgramAbortAutoRun;

__declspec(dllexport) void redirectSetProgramAbortAutoRun(char abortflag)
{
	sendToDebugStream("__declspec(dllexport) void redirectSetProgramAbortAutoRun(char abortflag)", FUNCTION_TRACE);
	getCtrl().getAslCB().ProgramAbortAutoRun((TRUE == abortflag ? true : false));
}

//==============
__declspec(dllexport) void redirectDelay(unsigned long ul);
void (*Delay)(unsigned long) = redirectDelay;

__declspec(dllexport) void redirectDelay(unsigned long ul)
{
	sendToDebugStream("__declspec(dllexport) void redirectDelay(unsigned long ul)", FUNCTION_TRACE);
	getCtrl().getAslCB().delay(ul);
}

//==============
__declspec(dllexport) void redirectdelay_10_us(unsigned int ui);
void (*delay_10_us)(unsigned int) = redirectdelay_10_us;

void redirectdelay_10_us(unsigned int ui)
{
	sendToDebugStream("void redirectdelay_10_us(unsigned int ui)", FUNCTION_TRACE);
	getCtrl().getAslCB().delay((ui * 10));
}

//==============
__declspec(dllexport) char redirectdisplay_yes_no(char *errstr);
char (*display_yes_no)(char *errstr) = redirectdisplay_yes_no;

char redirectdisplay_yes_no(char *errstr)
{
	sendToDebugStream("char redirectdisplay_yes_no(char *errstr)", FUNCTION_TRACE);
	std::string l_str("");
	if (NULL != errstr) l_str = errstr;
	const std::string& reply = getCtrl().getAslCB().display_yes_no(l_str);
	if (reply.length() < 1) return '\0';
	return reply[0];
}

//==============
__declspec(dllexport) BOOL redirectUserLoggedOnAsEngineer(void);
BOOL (*UserLoggedOnAsEngineer)(void) = redirectUserLoggedOnAsEngineer;

BOOL redirectUserLoggedOnAsEngineer(void)
{
	sendToDebugStream("BOOL redirectUserLoggedOnAsEngineer(void)", FUNCTION_TRACE);
	return (getCtrl().getAslCB().LoggedOnAsOperator() ? TRUE : FALSE);
}

//==============
__declspec(dllexport) BOOL redirectUserLoggedOnAsOperator(void);
BOOL (*UserLoggedOnAsOperator)(void) = redirectUserLoggedOnAsOperator;

BOOL redirectUserLoggedOnAsOperator(void)
{
	sendToDebugStream("BOOL redirectUserLoggedOnAsOperator(void)", FUNCTION_TRACE);
	return (getCtrl().getAslCB().LoggedOnAsOperator() ? TRUE : FALSE);
}

//==============
__declspec(dllexport) BOOL redirectGetUserStringsStruct(user_strings *us);
BOOL (*GetUserStringsStruct) (user_strings *us) = redirectGetUserStringsStruct;

BOOL redirectGetUserStringsStruct(user_strings *us)
{
	sendToDebugStream("BOOL redirectGetUserStringsStruct(user_strings *us)", FUNCTION_TRACE);
	return (getCtrl().getAslCB().GetUserStrings(us) ? TRUE : FALSE);
}

//==============
__declspec(dllexport) BOOL redirectGetStatusGEMActive(void);
BOOL (*GetStatusGEMActive) (void) = redirectGetStatusGEMActive;

BOOL redirectGetStatusGEMActive(void)
{
	sendToDebugStream("BOOL redirectGetStatusGEMActive(void)", FUNCTION_TRACE);
	return (getCtrl().getAslCB().supressInteraction() ? TRUE : FALSE);
}

//==============
__declspec(dllexport) BOOL redirectGetStatusRunningSingleShot(void);
BOOL (*GetStatusRunningSingleShot) (void) = redirectGetStatusRunningSingleShot;

BOOL redirectGetStatusRunningSingleShot(void)
{
	sendToDebugStream("BOOL redirectGetStatusRunningSingleShot(void)", FUNCTION_TRACE);
	return (getCtrl().getAslCB().RunningSingleShot() ? TRUE : FALSE);
}

//==============
__declspec(dllexport) BOOL redirectGetStatusRunningContinuous(void);
BOOL (*GetStatusRunningContinuous) (void) = redirectGetStatusRunningContinuous;

BOOL redirectGetStatusRunningContinuous(void)
{
	sendToDebugStream("BOOL redirectGetStatusRunningContinuous(void)", FUNCTION_TRACE);
	return (getCtrl().getAslCB().RunningContinuous() ? TRUE : FALSE);
}

//==============
__declspec(dllexport) BOOL redirectGetStatusUserWantsToAbortMaintenanceProcedure(void);
BOOL (*GetStatusUserWantsToAbortMaintenanceProcedure)(void) = redirectGetStatusUserWantsToAbortMaintenanceProcedure;

BOOL redirectGetStatusUserWantsToAbortMaintenanceProcedure(void)
{
	sendToDebugStream("BOOL redirectGetStatusUserWantsToAbortMaintenanceProcedure(void)", FUNCTION_TRACE);
	return (getCtrl().getAslCB().AbortMaintenanceProcedure() ? TRUE : FALSE);
}

//==============
__declspec(dllexport) FARPROC redirectGetEhandlerUserCode(void);
FARPROC (*GetEhandlerUserCode)(void) = redirectGetEhandlerUserCode;

// This is declared and impmented in develop.h/develop.dll
// Instead of including develop.h and all the dependencies that go with that
// we just match the extern here.

extern __declspec(dllimport) FARPROC Ehandler_user_code;

FARPROC redirectGetEhandlerUserCode(void)
{
	sendToDebugStream("FARPROC redirectGetEhandlerUserCode(void)", FUNCTION_TRACE);
	return (FARPROC) Ehandler_user_code;
}

//==============

__declspec(dllexport) BOOL redirectGet_lot_id(STRING &lot_id);
BOOL (*Get_lot_id)(STRING &lot_id) = redirectGet_lot_id;

BOOL redirectGet_lot_id(STRING &lot_id)
{
	sendToDebugStream("BOOL redirectGet_lot_id(STRING &lot_id)", FUNCTION_TRACE);
	const std::string& l_str = getCtrl().getAslCB().LotID();
	if (l_str.length() > 0) {
		lot_id = l_str.c_str();
		return TRUE;
	}
	return FALSE;
}

//==============
__declspec(dllexport) BOOL redirectSet_lot_id(STRING &lot_id);
BOOL (*Set_lot_id)(STRING &lot_id) = redirectSet_lot_id;

BOOL redirectSet_lot_id(STRING &lot_id)
{
	sendToDebugStream("BOOL redirectSet_lot_id(STRING &lot_id)", FUNCTION_TRACE);
#ifndef _HANDLER_PRE_50_HEADER_SWITCH_

	return (getCtrl().getAslCB().LotID(lot_id.GetStringPtr()) ? TRUE : FALSE);

#else

	const char *p = lot_id;
	std::string l_str("");
	if (p != NULL) l_str = p;
	return (getCtrl().getAslCB().LotID(l_str) ? TRUE : FALSE);

#endif
}

//==============
__declspec(dllexport) BOOL redirectGet_wafer_id(STRING &wafer_id);
BOOL (*Get_wafer_id)(STRING &wafer_id) = redirectGet_wafer_id;

BOOL redirectGet_wafer_id(STRING &wafer_id)
{
	sendToDebugStream("BOOL redirectGet_wafer_id(STRING &wafer_id)", FUNCTION_TRACE);
	const std::string& l_str = getCtrl().getAslCB().WaferId();
	if (l_str.length() > 0) {
		wafer_id = l_str.c_str();
		return TRUE;
	}
	return FALSE;
}

//==============
__declspec(dllexport) BOOL redirectGet_sublot_name(STRING &sublot_name);
BOOL (*Get_sublot_name)(STRING &sublot_name) = redirectGet_sublot_name;

BOOL redirectGet_sublot_name(STRING &sublot_name)
{
	sendToDebugStream("BOOL redirectGet_sublot_name(STRING &sublot_name)", FUNCTION_TRACE);
	const std::string& l_str = getCtrl().getAslCB().SubLotID();
	if (l_str.length() > 0) {
		sublot_name = l_str.c_str();
		return TRUE;
	}
	return FALSE;
}

//==============
__declspec(dllexport) BOOL redirectSet_sublot_name(STRING &sublot_name);
BOOL (*Set_sublot_name)(STRING &sublot_name) = redirectSet_sublot_name;


BOOL redirectSet_sublot_name(STRING &sublot_name)
{
	sendToDebugStream("BOOL redirectSet_sublot_name(STRING &sublot_name)", FUNCTION_TRACE);
#ifndef _HANDLER_PRE_50_HEADER_SWITCH_

	return (getCtrl().getAslCB().SubLotID(sublot_name.GetStringPtr()) ? TRUE : FALSE);

#else

	const char *p = sublot_name;
	std::string l_str("");
	if (p != NULL) l_str = p;
	return (getCtrl().getAslCB().SubLotID(l_str) ? TRUE : FALSE);

#endif
}

//==============

