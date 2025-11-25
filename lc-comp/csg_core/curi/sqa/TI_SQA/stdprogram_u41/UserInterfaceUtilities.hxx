

 
/***********************************************************************
                        SCCS    INFO                                 
 
        MODULE          : UserInterfaceUtilities.hxx                
        VERSION NO.     : 1.51
        FILE CREATED    : 11/29/12 14:31:41
        PREVIOUS DELTA  : 07/28/10 17:05:17
        SCCS FILE       : /test/dohmart/ltx_stdprogram/SCCS/s.UserInterfaceUtilities.hxx
        copyright          Texas Instruments, Inc.
 
 ***********************************************************************/

/***********************************************************************/
/***                    TI Standard Program Template                 ***/
/***                                                                 ***/
/***                    File Name:  UserInterfaceUtilities.cxx       ***/
/***                                                                 ***/
/***                                                                 ***/
/***      Revision History:                                          ***/
/***        1.1     10/10/00    First rel of UserInterfaceUtilities  ***/
/***        1.2     10/15/00    Change BuildFileNameString           ***/
/***  dvo   1.3     12/02/00    Remove SelectLoopWaitUserInput       ***/
/***  dvo   1.4     12/17/00    Move BuildFileNameString to TIFileIO ***/
/***  dvo   1.5     08/12/01    Delete RemoveCorrelationWaferFromRep,***/
/***                            ProcessHandlerInput                  ***/
/***  dvo   1.6     08/19/01    Remove HandlerTimedOut               ***/
/***  dvo   1.7     09/08/01    Added OnHardware; Deleted TestOneUnit***/
/***                            functions                            ***/
/***  dvo   1.8     09/13/01    Add TestWare for final test support  ***/
/***  dvo   1.9     02/27/03    Eliminate arguments from EndSegment  ***/
/***  dvo   1.10    10/15/03    Add NewLot LotInformationChangeType  ***/
/***  msh   1.11    02/14/04    Fix up file and move all decl for    ***/
/***                            this module here.                    ***/
/***                            Added CheckEnVision.                 ***/
/***  dvo   1.12    03/07/04    Change PopUpMenu STD_TIMEOUT to 3 min***/
/***  dvo   1.13    03/10/04    Add ValidEnumList routine            ***/
/***  dvo   1.14    03/20/04    Add checks to check_envision         ***/
/***  dvo   1.15    03/30/04    Fixes for R12 compiler               ***/
/***  dvo   1.16    04/06/04    Add StartPollingForStdprogram        ***/
/***  dvo   1.17    04/12/04    Checkout and release CheckEnVision   ***/
/***                            for loading and loaded programs      ***/
/***  dvo   1.18    04/13/04    Add StartOptool routine              ***/
/***  dvo   1.19    05/06/04    Add LOT_CLOSE messages               ***/
/***  dvo   1.20    05/09/04    Upgrade SetEnvisionParam to handle   ***/
/***                            the single-quotes in STRINGS; Add    ***/
/***                            SetEnvisionBooleanParam              ***/
/***  dvo   1.21    05/11/04    Add GetEnvisionParam                 ***/
/***  dvo   1.22    06/08/04    Add spcendlot arg to EndSegment to   ***/
/***                            support correct timing for SPC_STATUS***/
/***  dvo   1.23    06/16/04    Put DLog control into external funcs ***/
/***                            TITurnDLogOn/TITurnDLogOff           ***/
/***  dvo   1.24    06/29/04    Add WaitForChangeState to allow other***/
/***                            modules to see it                    ***/
/***  dvo   1.25    07/26/04    Change STD_TIMEOUT to 10s            ***/
/***  dvo   1.26    08/02/04    Add ReadPendingNotifications         ***/
/***  dvo   1.27    08/24/04    Add CheckAllBinRecords               ***/
/***  dvo   1.28    08/24/04    Add StopExtraDataViewers             ***/
/***  dvo   1.29    10/15/04    Add timeout arg to WaitForChangeState***/
/***  dvo   1.30    12/03/04    Add WaitForProgramExecutionComplete  ***/
/***  dvo   1.31    12/03/04    Add empty DeleteLBtdrFile for later  ***/
/***                            use; Remove several obsolete fcns    ***/
/***  dvo   1.32    12/03/04    Add PrintProgramData                 ***/
/***  dvo   1.33    03/11/05    Add sendstr to StartPollingForStdprog***/
/***                            to distinguish types of returns      ***/
/***  dvo   1.34    03/14/05    Add @ sign to STD in StartPolling    ***/
/***  dvo   1.35    06/29/05    Add SkipMiniDiags                    ***/
/***  dvo   1.36    07/07/05    Add ReadSiteConfigFile/ListFile      ***/
/***  dvo   1.37    04/29/06    Modify GetTotalHardBinArray to also  ***/
/***                            return totaltested                   ***/
/***  dvo   1.38    10/25/06    Add string to StopPollingForStdProg  ***/
/***  dvo   1.39    02/01/07    Add UpdateLoadBoardID and TIValidate ***/
/***                            LoadBoardID                          ***/
/***  dvo   1.40    04/15/07    Add GetTotalGoodTested               ***/
/***  dvo   1.41    07/07/07    Add support for saving and checking  ***/
/***                            program data to avoid pattern load on***/
/***                            repeat program loads                 ***/
/***  dvo   1.42    07/09/07    Move SUMROUTINE and SUMFILE to Encode***/
/***  dvo   1.43    09/02/07    Add GetFusionTesterType              ***/
/***  dvo   1.44    10/17/07    Add TestProgramValidation            ***/
/***  dvo   1.45    12/27/07    Implement ProgramUpdateCheck for SPC ***/
/***                            Rule 1D (changes to executable)      ***/
/***  dvo   1.46    01/15/08    Put loadboard cal routines into      ***/
/***                            RunLoadBoardCalibration routine      ***/
/***  dvo   1.47    01/15/08    Add option to rerun LoadBoard Cal    ***/
/***                            automatically in BoardCheck based on ***/
/***                            environment variable CAL_AT_LOTCHANGE***/
/***  dvo   1.48    01/15/08    Provide accurate TesterProfile       ***/
/***                            comment for Board cal reason         ***/
/***  dvo   1.49    03/15/09    Add ManageLogDataFiles to manage the ***/
/***                            stdprogram log files                 ***/
/***  dvo   1.50    07/28/10    Add hooks to skip R10 counts         ***/
/***                                                                 ***/
/***********************************************************************/

#if !defined(_USERINTERFACEUTILITIES_HXX_)
#define _USERINTERFACEUTILITIES_HXX_


#include <TIStdglobal.hxx>
#include "zstr.hxx"
#include "std_globs.hxx"
#include "ReadEnums.hxx"
#include "TestFlags.hxx"


const long		STD_TIMEOUT			= 10000; // ms
const long		NO_TIMEOUT			= 0;
const size_t 	USER_INPUT_BUF_SIZE = 8192;


void		BinSummary();
void		LotSummary();
void		LotHeader();
void		NewLot(LotInformationChangeType ctype, const char* lcestr);
void		EndSegment(const char* lcestr, const boolean spcendlot);
void		EndLot(const char* lcestr, boolean doR10);
void		LogTesterResourcesUsed();
void		Halt();
void        WaitForProgramExecutionComplete(int ms_delay, const char* outstr=NULL);
void        StopPollingForStdprogram(const char* stopreason);
void        StartPollingForStdprogram(const char* sendstr = "@STD");
int         GetTotalHardBin(int binnum);
int         GetTotalHardBinArray(int *hardbinarray);
void        BinNameBinCount();
void        UpdateLotSummary();
void        ClearLotSummary();
void        ClearLotSummaryBin(int hardbin);
int         GetTotalTested();
int         GetTotalGoodTested();
boolean 	EnvironmentCompare(const char* envvar, const char* comparestr);
boolean 	MiniDiags(const char* context, int something);
boolean         UpdateLoadBoardID();
boolean 	BoardCheck();
void		ExecuteFlow(evo_flow_entry_point flow);
boolean		ExecuteFlow(evo_flow_entry_point flow, const char* result_var_name);
boolean 	EVXA_ChkError(EVXAStatus status, const char* context);
boolean 	EVXA_ChkError(const char* context);
void            WaitForChangeState(EVX_PROGRAM_STATE expectstate, int ms_timeout);
#define	    EVXA_IsError     EVXA_ChkError
inline boolean 	EVXA_ChkStatus(EVXAStatus status, const char* context)
{	return EVXA_ChkError(status, context) ? FALSE : TRUE;
}
inline boolean EVXA_ChkStatus(const char* context)
{	return EVXA_ChkError(context) ? FALSE : TRUE;
}

// ----- general output and logging -----
enum LogMode
{
	WRITE,
	APPEND,
	BUILDFNAME_WRITE,
	BUILDFNAME_APPEND
};
void		LogError(const char * fmt, ...);
void		LogMsg(const char * fmt, ...);
void		PutStr(const char* str);
boolean 	LogToFile(LogMode mode, const char* filename, const char* format, ...);

// ----- user input and operator variables -----
extern int InfoFileEntries;
boolean         ValidEnumList(const char* listname);
int 		IsSet(const char* MenuItem, int NumItems = InfoFileEntries);
boolean		IsSetInLotInfo(const char* MenuItem, int NumItems = InfoFileEntries);
boolean 	EnumIsSetInLotInfo(EnumeratedVariable* MenuItem, int NumItems = InfoFileEntries);
boolean 	IsSet(zstr& param);

void            TITurnDLogOn(EVX_Filter dlogfilter);
void            TITurnDLogOff();

void 		LookupOrAskStr(const char* param, int NumItems, const char* prompt, size_t minlen, size_t maxlen, const char* dflt_val);
int 		LookupOrAskInt(const char* MenuItem, int NumItems, const char* prompt, int minval, int maxval, int dflt_val);
boolean 	LookupOrAskParam(int& param, const char* prompt, int minval, int maxval, int dflt_val);
//boolean LookupOrMenu(zstr& param, const char* headline, const char** list);
void            ReadPendingNotifications();
const char*	WaitGetUserInput(long timeout_ms, const char* dflt_val = "");

void        PrintBanner(const char* bannerstr);
int		    PrintMenu(const char* headline, const char** list, int offset);
int         PrintMenu(const char* headline, const char** list, const char* chr_list, const char* prefix = "");
boolean		SetEnvisionParam(const char *expr_name, const char *expr_value);
boolean		SetEnvisionParam(const char *expr_name, int expr_value);
boolean 	SetEnvisionBooleanParam(const char *expr_name, boolean expr_value);
boolean		SetEnvisionEnumParam(const char *expr_name, const char *enum_name, const char *enum_value);
const char*     GetEnvisionParam(const char* pname);

boolean PollStdin(long pollwait_ms);
const char* AskStr(const char* prompt, const char* dflt_val, size_t minlen, size_t maxlen, long timeout_ms, const char* options);
inline const char* AskStr(const char* prompt = "", const char* dflt_val = "", size_t minlen = 0, size_t maxlen = USER_INPUT_BUF_SIZE-1, long timeout_ms = NO_TIMEOUT)
{	return AskStr(prompt, dflt_val, minlen, maxlen, timeout_ms, "");
}
inline const char* AskStrDigits(const char* prompt, const char* dflt_val = "", size_t minlen = 0, size_t maxlen = USER_INPUT_BUF_SIZE-1, long timeout_ms = NO_TIMEOUT)
{	return AskStr(prompt, dflt_val, minlen, maxlen, timeout_ms, "default isdigit");
}
inline const char* AskStrAlphaNum(const char* prompt, const char* dflt_val = "", size_t minlen = 0, size_t maxlen = USER_INPUT_BUF_SIZE-1, long timeout_ms = NO_TIMEOUT)
{	return AskStr(prompt, dflt_val, minlen, maxlen, timeout_ms, "default isalnum");
}
inline const char* AskStrTimed(const char* prompt = "", const char* dflt_val = "", size_t minlen = 0, size_t maxlen = USER_INPUT_BUF_SIZE-1)
{	return AskStr(prompt, dflt_val, minlen, maxlen, STD_TIMEOUT);
}
int			AskInt(const char* prompt = "", int minval = INT_MIN, int maxval = INT_MAX, int dflt_val = 0, long timeout_ms = NO_TIMEOUT);
inline int	AskIntTimed(const char* prompt = "", int minval = INT_MIN, int maxval = INT_MAX, int dflt_val = 0)
{	return AskInt(prompt, minval, maxval, dflt_val, STD_TIMEOUT);
}
boolean		AskYN(const char* prompt = "", boolean dflt_val = FALSE, long timeout_ms = NO_TIMEOUT);
inline boolean AskYNTimed(const char* prompt = "", boolean dflt_val = FALSE)
{	return AskYN(prompt, dflt_val, STD_TIMEOUT);
}
char 		AskChr(const char* prompt, const char* valid_choices, char dflt_val, long timeout_ms = NO_TIMEOUT);
inline int  AskChrTimed(const char* prompt, const char* valid_choices, char dflt_val)
{	return AskChr(prompt, valid_choices, dflt_val, STD_TIMEOUT);
}
int         AskIntMenu(const char* headline, const char** list, int min_choice = 1);
char        AskChrMenu(const char* headline, const char** list, const char* valid_choices, char dflt_val);
#define	        EVXA_IsError     EVXA_ChkError

// ----- utility -----
const char*     DateTime();
const char*     currentdate();
const char*     currenttime();
int 		ChkAlphaNum(const char* p); 
int 		ChkDigit(const char* p);
void 		AddSingleQuotes(char* cnvtstr);
FusionTesterTypes GetFusionTesterType();
boolean 	CheckPatternLoad();
boolean         SkipMiniDiags();
boolean         CheckForCalAtLotChange();
void 		TIReadBoardID(char* lbid);
boolean         TIValidateLoadBoardID(const char* lbid);
boolean         CheckAllBinRecords();
SummaryBinType  SummaryBinGet(int hardbin);
void 		SummaryBinGetArray(SummaryBinType summbinarray[BINSIZE]);
boolean         CheckIfProgramLoaded();
void            DeleteLBtdrFile();
void            PrintProgramData();
void            ReadSiteConfigFile();
void            ReadSiteConfigListFile();
long            StartDataViewer();
void            StopDataViewer();
void            StopExtraDataViewers();
void            StartOptool();
boolean         TestProgramValidation();
boolean         CheckForSavedProgramChanges();
const int       CHECK_ENVISION_INVALID = 0xFFFFL;
int 	        CheckEnVision(boolean loaded = FALSE, boolean snapshot = FALSE, boolean checkprocs = FALSE);
void            SaveCurrentProgramInfo();
boolean         CompareToPreviousProgram();
void            RunLoadBoardCalibration(const char* profilestr);
void            ManageLogDataFiles();

#endif // _USERINTERFACEUTILITIES_HXX_
