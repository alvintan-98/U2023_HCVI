#ifndef __DC_INTERFACE_DEFINITIONS__H_
#define __DC_INTERFACE_DEFINITIONS__H_


//////////////////////////////////////////////////////////////////////////////////
/// \file dcInterfaceDef.h
/// \brief contains enumeration values for SMC interface functions
//////////////////////////////////////////////////////////////////////////////////

/// Level mask for CTaskBase::LogMessage() function
enum teDcLogLevel
{
    keDCLOG_NONE = 0x00,   ///< - do not output any log
    keDCLOG_PASS = 0x01,   ///< - output the log message in case of PASSED result
    keDCLOG_FAIL = 0x02,   ///< - output the log message in case of FAILED result
    keDCLOG_ALL  = 0x0F    ///< - always output the log message regardless of result
};

/// Level mask for CTaskBase::Trace() function
enum teDcTraceLevel
{
    keDCTRACE_NONE     = 0x0000,    ///< - never show
    keDCTRACE_VERBOSE  = 0x0001,    ///< - show only if "verbose" level is selected
    keDCTRACE_EXPANDED = 0x0002,    ///< - show only if "expanded" level is selected
    keDCTRACE_MODERATE = 0x0004,    ///< - show only if "moderate" level is selected
    keDCTRACE_TERSE    = 0x0008,    ///< - show only if "terse" level is selected
    keDCTRACE_ALL      = 0x00FF     ///< - always show
};

/// Bit mask definitions for 'flags' parameter of CTaskBase::LogMessage() and CTaskBase::Trace() functions
enum teLogFlag
{
    keLF_none = 0,          ///< - no special command (default value)
    keLF_AddTimeStamp = 1,  ///< - add a time stamp before output
    keLF_AddNewLine = 2     ///< - add newline character after output (usage of trailing '\\n' in output instead is more optimal though)
};


/// Flow control commands

/// For the tasks these are values returned by CTaskBase::ReportMsrmntResult() and CTaskBase::CheckState() functions.
enum teDcState
{
    keCMD_CONTINUE = 0,         ///< - no flow control event. Just continue.
    keCMD_REPEAT_MEASUREMENT,   ///< - last measurement should be repeated (as a result of "repeat" command or conditional loops).
    keCMD_STOP,                 ///< - the task should proceed with safe shutdown and return immediately.
    keCMD_MAX_FAIL              ///< - the number of maximum failures set has been reached. 
//    keCMD_LOOP
};

/// CTaskBase::AskCommit() function's return value
enum teDcCommitResult
{
    keCommit_CANCEL         = 0,    ///< - the dialog was cancelled
    keCommit_NOTCOMMIT      = 1,    ///< - not commit
    keCommit_COMMIT         = 2,    ///< - commit
    keCommit_COMMIT_ON_PASS = 6     ///< - commit on PASS only
};

/// The GUI dialog type for CTaskBase::GetAnswer() and CTaskBase::GetAnswerEx() functions
enum teDcAnswerChoice
{
    keDlgType_OK            = 0x0004,   ///< - no choice is expected from the User (for GUI - only "Ok" button).
    keDlgType_YESNO         = 0x000A,   ///< - the possible choices are "Yes" and "No".
    keDlgType_OKCANCEL      = 0x0014,   ///< - the possible choices are "Ok" and "Cancel". 
    keDlgType_YESNOCANCEL   = 0x001A    ///< - the possible choices are "Yes", "No" and "Cancel"
};


/// CTaskBase::GetAnswer() function's return value
enum teDcAnswer
{
//    keDC_NONE               = 0x0000,
    keDC_YES                = 0x0002,   ///< - the User's choice was "Yes"
    keDC_OK                 = 0x0004,   ///< - the User's choice was "Ok"
    keDC_NO                 = 0x0008,   ///< - the User's choice was "No"
    keDC_CANCEL             = 0x0010    ///< - the User's choice was "Cancel"
};

/// The additional GUI dialog feature flag for CTaskBase::GetAnswerEx() function.
enum teDcAnswerExFlag
{
    keDlgEx_REGULAR         = 0x0000,   ///< - similar to calling CTaskBase::GetAnswer()
    keDlgEx_ONCEPERSESSION  = 0x0001    ///< - the User would be asked only once per run session.
};

/// Task types

/// \sa CTaskBase::Register()
enum teDcTaskType
{
    keTSKTYPE_NOT_SET      = 0,  ///< - means invalid value. Should not be used.
    keTSKTYPE_CALIBRATION,       ///< - calibration task
    keTSKTYPE_DIAGNOSTICS,       ///< - diagnostics task
    keTSKTYPE_VERIFICATION       ///< - verification task
//    keTSKTYPE_INIT_ROUTINE,
};


/// Definitions for task results

/// In particular CTaskBase::runTask() function should return one of these values.
/// \sa CTaskBase::runTask(), CTaskBase::ReportMsrmntResult(), CTaskBase::SetChannelResult(), CTaskBase::CallExternalAPI(), STargetLocation
enum teTaskResult
{
    keTR_NONE = 0,  ///< - Usually mean "not initialized". In general you should never use it. Refer to appropriate function description about details.
    keTR_PASSED,    ///< - Passed
    keTR_FAILED,    ///< - Failed
    keTR_ABORTED    ///< - Aborted (either by the User, conditions or from the task itself. Depends on where it is used)
};


/// A structure for tasks handling multiple target instruments per run (parallel tasks).

/// The structure used in CTaskBase::GetAllTargetsLocation() called by parallel tasks 
/// to return results for multiple selected targets.
struct STargetLocation
{
    int          slotID;    ///< slot ID
    teTaskResult result;    ///< general result of the task for given slot board

#ifndef HIDE_FROM_DOXYGEN
    // for SMC internal usage only. Not to be used nor modified by Task writers.
    void*        ptrSMC;
#endif
};


#ifndef HIDE_FROM_DOXYGEN

  #define TTEXT_INIT_ROUTINE     "Initialization"
  #define TTEXT_CALIBRATION      "Calibration"
  #define TTEXT_DIAGNOSTICS      "Diagnostics"
  #define TTEXT_VERIFICATION     "Verification"

typedef void (*Void_Func)();
typedef void (*Void_Func_pVoid)(void*);
typedef bool (*Bool_Func_pVoid)(void*);
typedef bool (*Bool_Func_pVoid_cpChar_pInt)(void*, const char*, int*);
typedef bool (*Bool_Func_pVoid_cpChar_pDbl)(void*, const char*, double*);
typedef bool (*Bool_Func_pVoid_cpChar_pPtrChar)(void*, const char*, const char**);
typedef bool (*Bool_Func_pVoid_pInt_pInt)(void*, int*, int*);
typedef int (*Int_Func)();
typedef int (*Int_Func_pVoid_Bool)(void*, bool);
typedef int (*Int_Func_pVoid_Int)(void*, int);
typedef teDcState (*teDcState_Func_pVoid_teTaskResult)(void*, teTaskResult);
typedef int (*Int_Func_pVoid)(void*);
typedef teDcState (*teDcState_Func_pVoid)(void*);
typedef int (*Int_Func_pVoid_pVoid)(void*, void*);
typedef bool (*Bool_Func)();
typedef const char* (*cpChar_Func)();
typedef const char* (*cpChar_Func_cpChar)(const char*);
typedef const char* (*cpChar_Func_int_int)(int, int);
typedef const char* (*cpChar_Func_pVoid_cpChar)(void*, const char*);
typedef const double (*dbl_Func_pVoid_cpChar)(void*, const char*);
typedef const bool (*Bool_Func_cpChar)(const char*);
typedef void* (*pVoid_Func)();
typedef void (*Void_Func_cpChar)(const char*);
typedef void (*Void_Func_cpChar_cpChar)(const char*, const char*);
typedef void (*Void_Func_cpChar_int)(const char*, int);
typedef void (*Void_Func_pVoid_cpChar)(void*, const char*);
typedef const int (*Int_Func_pVoid_cpChar)(void*, const char*);
typedef teDcCommitResult (*teDcCommitResult_Func_pVoid_cpChar)(void*, const char*);
typedef int (*Int_Func_cpChar)(const char*);
typedef int (*Int_Func_cpChar_cpChar)(const char*, const char*);
typedef void (*Void_Func_pVoid_cpChr_Int_cpChr_cpChr)(void*, const char*, int, const char*, const char*);
typedef void (*Void_Func_pVoid_cpChr_Int_cpChr_cpChr_cpChr)(void*, const char*, int, const char*, const char*, const char*);
typedef void (*Void_Func_pVoid_cpChr_Int)(void*, const char*, int);
typedef void (*Void_Func_pVoid_cpChr_Int_Int)(void*, const char*, int, int);
typedef const char** (*cpCharBuf_Func_pInt)(int*);
typedef void (*Void_Func_pVoid_Int)(void*, int);
typedef bool (*Bool_Func_pVoid_pInt_ppTargets)(void*, int*, STargetLocation**);
typedef double (*Dbl_Func_pVoid)(void*);
//typedef bool (*Bool_Func_pVoid_pUInt_ppUInt)(void*, unsigned int*, unsigned int**);
//typedef void (*Void_Func_pVoid_UInt_pBool)(void*, unsigned int, bool*);
typedef int (*Int_Func_pVoid_Int)(void*, int);
typedef int (*Int_Func_pVoid_Int_Int)(void*, int, int);
typedef bool (*Bool_Func_pVoid_Int_Int_Int_Int_Int)(void*, int, int, int, int, int);
typedef int (*Int_Func_pVoid_Int_Int_Int_Int)(void*, int, int, int, int);
typedef int (*Int_Func_pVoid_cpChar_Int_Int)(void*, const char*, int, int);
typedef int (*Int_Func_pVoid_cpChar_Int_Int_Int_Int_Int)(void*, const char*, int, int, int, int, int);
typedef void (*Void_Func_pVoid_Dbl)(void*, double);
typedef void (*Void_Func_pVoid_cpChr_cpChar)(void*, const char*, const char*);
typedef int (*Int_Func_pVoid_cpChar_pInt)(void*, const char*, int*);
typedef int (*Int_Func_pVoid_Int_Int_Int)(void*, int, int, int);
typedef const char* (*cpChar_Func_pVoid_cpChar_cpChar_Int_Int_Int)(void*, const char*, const char*, int, int, int);


struct IDCDataGeneral
{
    int                         size;    // size of actual structure
    void*                       ptr;     // reserved

    Void_Func_pVoid_cpChr_Int_Int       LogMessage;
    Void_Func_pVoid_cpChr_Int_Int       Trace;
    teDcState_Func_pVoid                CheckState;
    teDcCommitResult_Func_pVoid_cpChar  AskCommit;
    teDcState_Func_pVoid_teTaskResult   ReportMsrmntResult;

    Void_Func_pVoid_cpChr_Int_cpChr_cpChr_cpChr    Register;
    Void_Func_pVoid_Int                 DeclareTargetType;

    Bool_Func_pVoid_pInt_pInt           GetTargetLocation;

//    cpChar_Func_pVoid_cpChar            GetStringParameter;
    Bool_Func_pVoid_cpChar_pPtrChar     GetStringParameter;
    Bool_Func_pVoid_cpChar_pInt         GetIntParameter;
    Bool_Func_pVoid_cpChar_pDbl         GetFloatParameter;

    Void_Func_pVoid_cpChar              DeclareDependency;
    Void_Func_pVoid_cpChar              DeclareParameter;

    Void_Func_pVoid_Int                 SetSupportedFeatures;
    Void_Func_pVoid_cpChr_Int           SetDatalogHeaders;

    Bool_Func_pVoid_pInt_ppTargets      GetAllTargetsLocation;

    Dbl_Func_pVoid                      GetGuardBandLow;
    Dbl_Func_pVoid                      GetGuardBandHigh;

    Int_Func_pVoid_Int                  GetNumberOfSelectedChannels;
//    Int_Func_pVoid_Int                  GetFirstSelectedChannelID;
    Int_Func_pVoid_Int                  GetLastSelectedChannelID;
    Int_Func_pVoid_Int_Int              GetNextSelectedChannelID;
    Int_Func_pVoid_Int_Int              GetSelectedChannelID;
    Bool_Func_pVoid_Int_Int_Int_Int_Int SetChannelResult;
    Int_Func_pVoid_Int_Int_Int_Int      GetChannelResult;
    
    Int_Func_pVoid_cpChar_Int_Int       GetAnswer;
//    Bool_Func_pVoid_pUInt_ppUInt        GetChannelList;
//    Void_Func_pVoid_UInt_pBool          SetPerChannelFailStatus;
    Void_Func_pVoid_cpChar              SetProgressText;
    Void_Func_pVoid_Dbl                 SetProgressState;

    cpChar_Func_int_int                 GetPartNumber;
    cpChar_Func_int_int                 GetSerialNumber;

    Void_Func_pVoid_cpChr_cpChar        AssignTaskAttribute;

    Int_Func_pVoid_cpChar_pInt          CallExternalAPI;

    Int_Func_pVoid                      GetCurrentPeriod;
    Void_Func_pVoid_cpChar              DisableTask;

    Int_Func_pVoid                      GetCurrentLogFilter;
    Int_Func_pVoid                      GetCurrentTraceFilter;

    Bool_Func_pVoid_pInt_pInt           GetCurrentLoop;
    Bool_Func_pVoid_pInt_pInt           GetTotalLoopsNmb;

    Bool_Func_pVoid                     IsInteractiveMode;

    Int_Func_pVoid_Int                  ProcessModuleChange;

    Int_Func_pVoid_cpChar_Int_Int_Int_Int_Int GetAnswerEx;
    Bool_Func_pVoid                     IsInternalVersion;

    Int_Func_pVoid_Int_Int_Int          GetOrderOfBoardType;

    cpChar_Func_pVoid_cpChar_cpChar_Int_Int_Int    GetTextFromUser;
    Int_Func_pVoid_Int                  GetFailedMsrmntsCount;
};

extern IDCDataGeneral   g_IDCDataGeneral;

#endif // of #ifndef HIDE_FROM_DOXYGEN

#endif  //  __DC_INTERFACE_DEFINITIONS__H_
