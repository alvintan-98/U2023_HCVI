// Description:
//  This file contains the declarations of flow hook callback functions, the flow hook classes
//  and InitFManageFunc(...), which used to initialize the addresses of flow hook functions.
//  It is not recommended to change this file.

/*----------------------------------------------------------------------------------------------------
12/07/11  rmkrtchy  ERT 138910: syncGroupStart/syncGroupEnd callbacks adding.
-----------------------------------------------------------------------------------------------------*/

#ifdef FLOWHOOKS_EXPORTS
#define FLOWHOOKS_API __declspec(dllexport)
#else
#define FLOWHOOKS_API __declspec(dllimport)
#endif

#include "user_vate.h"

#ifdef __cplusplus

extern "C" {
	
#endif

	typedef UINT64 TimeMarker_t;	// Timer value
	typedef double TimeValue_t;

	#define UNKNOWN_BIN_NUMBER		-1
	#define UNKNOWN_VALUE			-1
	#define ID_RETEST				-1		// Retest into the default stream


	#define MAX_PIN_NAME_LENGTH			40
	#define MAX_PINGROUP_NAME_LENGTH	40
	///////////////////////////////////////////////////
	//Flow hooks

	FLOWHOOKS_API void HOOK_LoadProgram				(char * strPrgName, char * strFlowName);
	FLOWHOOKS_API void HOOK_CloseProgram			(char * strPrgName, char * strFlowName);

	FLOWHOOKS_API void HOOK_SOT						();
	FLOWHOOKS_API void HOOK_EOT						();

	FLOWHOOKS_API void HOOK_LotStart				(char* strSubLotID, const _TIMEVAL_ &startTime, const _TIMEVAL_ &runTime, LotStartState state);
	FLOWHOOKS_API void HOOK_SublotStart				(char* strSubLotID, const _TIMEVAL_ &startTime, const _TIMEVAL_ &runTime);
	FLOWHOOKS_API void HOOK_MapStart				(char* strMapID, const long numMap, const _TIMEVAL_ &startTime, const _TIMEVAL_ &runTime);

	FLOWHOOKS_API void HOOK_LotEnd					(const char* strSubLotID, const _TIMEVAL_ &endTime, const _TIMEVAL_ &runTime);
	FLOWHOOKS_API void HOOK_SublotEnd				(const char* strSubLotID, const _TIMEVAL_ &endTime, const _TIMEVAL_ &runTime);
	FLOWHOOKS_API void HOOK_MapEnd					(const char* strMapID, const long numMap, const _TIMEVAL_ &endTime, const _TIMEVAL_ &runTime);

	FLOWHOOKS_API void HOOK_InterruptLot			();
	FLOWHOOKS_API void HOOK_RestoreLot				(const char* strLotID, long X, long Y, long Z, long one_based_site);

	FLOWHOOKS_API void HOOK_TestFunctionBegin		(int indxInPrg, int indxInList);
	FLOWHOOKS_API void HOOK_TestFunctionEnd			(int indxInPrg, int indxInList);

	FLOWHOOKS_API void HOOK_BeforeDatalog			();
	FLOWHOOKS_API void HOOK_BeforeBinning			();

	FLOWHOOKS_API void HOOK_InternalLoop();
	FLOWHOOKS_API void HOOK_Alarm					(bool isSystemGenerated, bool isAlarm, const char* AlarmRef, const char* strAlarm, long ID, char* strAlarmReply, const _TIMEVAL_ &alarmTime);
	FLOWHOOKS_API void HOOK_ClearAlarm				(const char* strAlarm);

	FLOWHOOKS_API void HOOK_EquipmentStatusChange	(const char* strEqiupmentID, bool IsLoading, bool isWafer, bool RobotSetLotId,  const _TIMEVAL_ &startTime, const _TIMEVAL_ &runTime);
	FLOWHOOKS_API void HOOK_OnRobotCondition		(const char* strRobotCondition);

	FLOWHOOKS_API void HOOK_NextDevice				(void);
	FLOWHOOKS_API void HOOK_F12						(void);

	FLOWHOOKS_API void HOOK_DutPowerOn				(void);
	FLOWHOOKS_API void HOOK_DutPowerOff				(void);

	FLOWHOOKS_API void HOOK_SyncGroupStart			(const int n_Sites, const int * SyncSites, const _TIMEVAL_ &markTime, const _TIMEVAL_ &runTime);
	FLOWHOOKS_API void HOOK_SyncGroupEnd			(const int n_Sites, const int * SyncSites, const _TIMEVAL_ &markTime, const _TIMEVAL_ &runTime);

	///////////////////////////////////
	//Flow Management 
	typedef bool			(*t_RETEST)					 (int );
	typedef bool			(*t_ACTIVATEINTERNALLOOP)	 (bool);
	typedef bool			(*t_RESTOREFLOWDATA)		 (bool);

	typedef bool			(*t_STOPFLOW)				 (void);										   
	typedef bool			(*t_GETRETESTID)			 (int& );
	typedef bool			(*t_LOADFLOW)				 (char *);
	typedef bool			(*t_GETFLOWNAME)			 (char *, int );
	typedef bool			(*t_GETCURRFLOWNAME)		 (char *, int );
	//Function Management
	typedef bool			(*t_GETFUNCTIONID)			 (int ,int& );

	typedef	bool			(*t_GETFUNCNAME)			 (int , char *, int );
	typedef bool			(*t_GETFUNCPARAMCOUNT)		 (int, int& );

	typedef bool			(*t_ENABLEFUNCTION)			 (int , bool );
	typedef bool			(*t_ISFUNCTIONENABLED)		 (int );
	//Parameters Management
	typedef bool			(*t_GETBOOLPARAMVAL)		 (int , int , bool& );
	typedef bool			(*t_SETBOOLPARAMVAL)		 (int , int , bool  );

	typedef bool			(*t_GETSTRPARAMVAL)			 (int , int , char *, int );
	typedef bool			(*t_SETSTRPARAMVAL)			 (int , int , char *);

	typedef bool			(*t_GETSHORTPARAMVAL)		 (int , int , short& );
	typedef bool			(*t_SETSHORTPARAMVAL)		 (int , int , short  );

	typedef bool			(*t_GETUSHORTPARAMVAL)		 (int , int , unsigned short& );
	typedef bool			(*t_SETUSHORTPARAMVAL)		 (int , int , unsigned short  );

	typedef bool			(*t_GETFLOATPARAMVAL)		 (int , int , float& );
	typedef bool			(*t_SETFLOATPARAMVAL)		 (int , int , float  );

	typedef bool			(*t_GETDOUBLEPARAMVAL)		 (int , int , double& );
	typedef bool			(*t_SETDOUBLEPARAMVAL)		 (int , int , double  );

	typedef bool			(*t_GETPARAMNAME)			 (int , int , char *, int );
	typedef bool			(*t_GETPARAMTYPE)			 (int , int , int& );
	//Subtests Managment
	typedef bool			(*t_GETLIMITMINMAXDBL)		 (int, int , int , int, double& , double& );
	typedef bool			(*t_SETLIMITMINMAXDBL)		 (int, int , int , int, double , double);

	typedef bool			(*t_GETLIMITMINMAXHEX)		 (int, int , int , int, unsigned short& , unsigned short& );
	typedef bool			(*t_SETLIMITMINMAXHEX)		 (int, int , int , int, unsigned short , unsigned short);

	typedef bool			(*t_GETFLOWLIMITMINMAXDBL)	 (int, int , int , double& , double& );
	typedef bool			(*t_SETFLOWLIMITMINMAXDBL)	 (int, int , int , double , double);

	typedef bool			(*t_GETFLOWLIMITMINMAXHEX)	 (int, int , int , unsigned short& , unsigned short& );
	typedef bool			(*t_SETFLOWLIMITMINMAXHEX)	 (int, int , int , unsigned short , unsigned short);

	typedef bool			(*t_GETLIMITMINMAXACTIVE)	 (int, int , int , bool& , bool& );
	typedef bool			(*t_SETLIMITMINMAXACTIVE)	 (int, int , int ,  bool , bool);

	typedef bool			(*t_GETFLOWLIMITMINMAXACTIVE)(int, int , bool& , bool& );
	typedef bool			(*t_SETFLOWLIMITMINMAXACTIVE)(int, int , bool , bool);

	typedef int				(*t_GETSUBTESTCOUNT)		 (int);
	typedef int				(*t_GETSUBTESTLIMITSCOUNT)	 (int, int);

	typedef bool			(*t_GETSUBTESTNAME)			 (int, int , int, char *, int );
	typedef bool			(*t_SETSUBTESTNAME)			 (int, int , int, char *);

	typedef bool			(*t_GETFLOWSUBTESTNAME)		 (int, int , char *, int );
	typedef bool			(*t_SETFLOWSUBTESTNAME)		 (int, int , char *);

	typedef bool			(*t_GETDELTALIMIT)			 (int , int , double& );
	typedef bool			(*t_SETDELTALIMIT)			 (int , int , double );

	typedef bool			(*t_GETSUBTESTNOTE)			 (int, int , int, char *, int );
	typedef bool			(*t_SETSUBTESTNOTE)			 (int, int , int, char *);

	typedef bool			(*t_GETSUBTESTCOMMENT)		 (int, int , int, char *, int );
	typedef bool			(*t_SETSUBTESTCOMMENT)		 (int, int , int, char *);

	typedef bool			(*t_GETFLOWSUBTESTNOTE)		 (int, int , char *, int );
	typedef bool			(*t_SETFLOWSUBTESTNOTE)		 (int, int , char *);

	typedef bool			(*t_GETFLOWSUBTESTCOMMENT)	 (int, int , char *, int );
	typedef bool			(*t_SETFLOWSUBTESTCOMMENT)	 (int, int , char *);

	typedef char			(*t_GETFLOWLIMITSCALE)		 (int, int);
	typedef bool			(*t_SETFLOWLIMITSCALE)		 (int, int, char);

	typedef bool			(*t_GETSUBTESTFALSEBIN)		 (int , int, short&  );
	typedef bool			(*t_SETSUBTESTFALSEBIN)		 (int , int , short  );

	typedef bool			(*t_GETSUBTESTLIMITTRUEBIN)	 (int, int , int , short& );
	typedef bool			(*t_SETSUBTESTLIMITTRUEBIN)	 (int, int , int , short);

	//Datalog Management
	typedef bool			(*t_SKIPDATALOG)			 (bool);

	typedef bool			(*t_GETPROGRAMNAME)			 (char *, int );
	typedef bool			(*t_GETSUBTESTLIMITUNIT)	 (int , int , char *, int );

	typedef bool			(*t_GETLOTID)				 (char *, int );
	typedef bool			(*t_SETLOTID)				 (char * );

	typedef bool			(*t_GETMODULEID)			 (char *, int );
	typedef bool			(*t_GETOPERATORNAME)		 (char *, int );

	typedef int				(*t_GETFUNCTIONSCOUNT)		 (void);

	typedef int				(*t_GETSITECOUNT)			 (void);
	typedef bool			(*t_ISSITEACTIVE)			 (int);
	typedef bool			(*t_ISANYSITEACTIVE)		 (void);

	typedef bool			(*t_DISABLESITE)			 (int );
	typedef bool			(*t_ENABLESITE)				 (int );

	typedef bool			(*t_DISABLEALLSITES)		 (void);
	typedef bool			(*t_ENABLEALLSITES)			 (void);

	typedef char			(*t_GETSUBTESTLIMITSCALE)	 (int, int, int);
	typedef bool			(*t_SETSUBTESTLIMITSCALE)	 (int, int, int, char);

	typedef bool			(*t_GETPASSEDLIMITINFODOUBLE)(int, int, int, int& , double& , double& , unsigned char& ); 
	typedef bool			(*t_GETPASSEDLIMITINFOHEX)	 (int, int, int, int& , unsigned short& , unsigned short& , unsigned char&) ;

	typedef bool			(*t_GETSUBTESTLIMITTYPE)	 (int, int, int&);
	typedef bool			(*t_GETPROJPATH)			 (char *, int );

	typedef bool			(*t_GETSERIALNUMBER)		 (int, long& );
	typedef bool			(*t_SETSERIALNUMBER)		 (int, long);

	typedef bool			(*t_GETNEXTSERIALNUMBER)	 (int& );
	typedef bool			(*t_SETNEXTSERIALNUMBER)	 (int);

	typedef bool			(*t_GETVATEVERSION)			 (char *, int );
	typedef bool			(*t_GETDEVICESTARTTESTTIME)	 (int , char *, int );

	typedef bool			(*t_GETPOSTTESTCOMMENT)		 (int , int , int, char *, int );
	typedef bool			(*t_SETPOSTTESTCOMMENT)		 (int , int , int, char *);

	typedef bool			(*t_GETCOMPUTERNAME)		 (char *, int );
	typedef bool			(*t_GETCPUTYPE)				 (char *, int, int& );

	typedef bool			(*t_GETTESTEXECUTIONTIME)	 (float& );
	typedef bool			(*t_GETFUNCTIONEXECUTIONTIME)(int, float& );

	typedef bool			(*t_GETRESULTDOUBLE)			 (int, int, int, double& );
	typedef bool			(*t_SETRESULTDOUBLE)			 (int, int, int, double);

	typedef bool			(*t_GETRESULTHEX)			 (int, int, int, unsigned short& );
	typedef bool			(*t_SETRESULTHEX)			 (int, int, int, unsigned short);

	typedef bool 			(*t_GETBIN)					 (int, int, int, int& , unsigned char& );
	typedef bool			(*t_SETBIN)					 (int, int, int, int, unsigned char& );

	typedef bool			(*t_GETDUT_XY)				 (int, short& , short& );
	typedef bool			(*t_SETDUT_XY)				 (int, short, short);

	typedef bool			(*t_GETTESTTYPE)			 (int , int , char& );
	typedef bool			(*t_SETTESTTYPE)			 (int , int , char );

	typedef bool			(*t_GETALARMBIN)			 (int& );

	typedef bool			(*t_GETHWBIN)				 (int, unsigned char&);
	typedef bool			(*t_GETBINSTATUS)			 (int, unsigned char& );

	typedef bool			(*t_GETBINNAME)				 (int , char *, int );

	typedef bool			(*t_GETSITEBIN)				 (int , int& , unsigned char& );
	typedef bool			(*t_FORCESITEBIN)			 (int , int , unsigned char& );

	typedef bool			(*t_GETTOTALTESTED)			 (int& );
	typedef bool			(*t_GETSITETOTALTESTED)		 (int, int& );

	typedef bool			(*t_GETTOTALPASS)			 (int& );
	typedef bool			(*t_GETSITETOTALPASS)		 (int, int& );

	typedef bool			(*t_GETTOTALFAIL)			 (int& );
	typedef bool			(*t_GETSITETOTALFAIL)		 (int, int& );

	typedef bool			(*t_GETMOSTFAILBIN)			 (int& , int& );
	typedef bool			(*t_GETSITEMOSTFAILBIN)		 (int, int& , int& );

	typedef bool			(*t_GETDUTCOUNTINBIN)		 (int, int& );
	typedef bool			(*t_GETSITEDUTCOUNTINBIN)	 (int, int, int& );

	typedef bool			(*t_GETDUTCOUNTINHWBIN)		 (int, int& );
	typedef bool			(*t_GETSITEDUTCOUNTINHWBIN)	 (int, int, int& );

	//Robot management
	typedef bool			(*t_INVOKE)					 (const char *);
	typedef bool			(*t_INVOKEPARAM)			 (const char *, const char *);

	typedef bool			(*t_INVOKESITE)				 (const char *, unsigned long );
	typedef bool			(*t_INVOKEPARAMSITE)		 (const char *, const char *, unsigned long );

	typedef const char *	(*t_GET)					 (const char *);
	typedef const char *	(*t_GETSITE)				 (const char *, unsigned long);

	typedef bool			(*t_GETVAL)					 (const char *, long&  );
	typedef bool			(*t_GETVALSITE)				 (const char *, unsigned long, long&  );

	typedef bool			(*t_INDEXTO)				 (long , long , long );
	typedef bool			(*t_INDEXTOZ)				 (long , long , long , long );

	typedef const char *	(*t_GETROBOTNAME)			 (void);

	typedef bool			(*t_SETPARAM)				 (const char *, const char *);
	typedef bool			(*t_SETVAL)					 (const char *, long);

	typedef bool			(*t_SETPARAMSITE)			 (const char *, const char *, unsigned long);
	typedef bool			(*t_SETVALSITE)				 (const char *, long, unsigned long);

	typedef bool			(*t_GETMISSINGWAFER)		 (char*, int );
	typedef bool			(*t_GETCOMPLETEDWAFER)		 (char*, int );
	typedef bool			(*t_GETWAFERINPROGRESS)		 (char*, int );
	typedef bool			(*t_GETSUBLOTNAME)			 (char*, int );
	typedef bool			(*t_GETTOTALWAFER)			 (char*, int );
	typedef bool			(*t_GETWAFERLIST)			 (char*, int );

	typedef bool			(*t_SETMISSINGWAFER)		 (char*);
	typedef bool			(*t_SETCOMPLETEDWAFER)		 (char*);
	typedef bool			(*t_SETWAFERINPROGRESS)		 (char*);
	typedef bool			(*t_SETSUBLOTNAME)			 (char*);
	typedef bool			(*t_SETTOTALWAFER)			 (char*);
	typedef bool			(*t_SETWAFERLIST)			 (char*);

	//User String management
	typedef char			(*t_GETSTDFDATA_CHAR)		 (int);
	typedef unsigned char	(*t_GETSTDFDATA_UCHAR)		 (int);
	typedef short			(*t_GETSTDFDATA_SHORT)		 (int);
	typedef unsigned short	(*t_GETSTDFDATA_USHORT)		 (int);
	typedef int				(*t_GETSTDFDATA_INT)		 (int);	
	typedef unsigned long	(*t_GETSTDFDATA_ULONG)		 (int);
	typedef float			(*t_GETSTDFDATA_FLOAT)		 (int);	   
	typedef bool			(*t_GETSTDFDATA_STRING)		 (int , char *, int);

	typedef void			(*t_SETSTDFDATA_CHAR)		 (int , char);
	typedef void			(*t_SETSTDFDATA_UCHAR)		 (int , unsigned char);
	typedef void			(*t_SETSTDFDATA_SHORT)		 (int , short);
	typedef void			(*t_SETSTDFDATA_USHORT)		 (int , unsigned short);
	typedef void			(*t_SETSTDFDATA_INT)		 (int , int);	
	typedef void			(*t_SETSTDFDATA_ULONG)		 (int , unsigned long);
	typedef void			(*t_SETSTDFDATA_FLOAT)		 (int , float);	   
	typedef void			(*t_SETSTDFDATA_STRING)		 (int , char *);	

	typedef void			(*t_SETSTDFDATA_STRING)		 (int , char *);

	//Flow Management (new)
	typedef bool			(*t_RUNPROGRAMMANUAL)			 (void);
	typedef bool			(*t_RUNPROGRAM)					 (void);
	typedef bool			(*t_STOPPROGRAM)				 (void);

	typedef bool			(*t_GETPROGRAMMODECODE)			 (char* , int);
	typedef bool			(*t_SETPROGRAMMODECODE)			 (const char*);

	typedef bool			(*t_GETPROGRAMTESTCODE)			 (char* , int);
	typedef bool			(*t_SETPROGRAMTESTCODE)			 (const char*);

	typedef bool			(*t_GETPROGRAMREVISION)			 (char* , int);
	typedef bool			(*t_SETPROGRAMREVISION)			 (const char*);

	typedef bool			(*t_GETOPERATIONSTEPNUMBER)		 (char* , int);
	typedef bool			(*t_SETOPERATIONSTEPNUMBER)		 (const char*);

	typedef bool			(*t_GETSTATUSIGNOREUNUSEDBOARDS) (bool& );

	//Datalog Management (new)
	typedef bool			(*t_APPENDLOTSUMMARYCOMMENT)	 (const char*);
	typedef bool			(*t_CLEARLOTSUMMARYCOMMENTS)	 (void);

	typedef bool			(*t_GETDEVICENAME)				 (char* , int);
	typedef bool			(*t_SETDEVICENAME)				 (const char*);

	//Robot management (new)
	typedef bool			(*t_ONNEWLOT)					 (const char*);

	typedef bool			(*t_SETROBOTALARM)				 (const char*);
	typedef bool			(*t_CLEARROBOTALARM)			 (const char*);

	typedef bool			(*t_SETROBOTWARNING)			 (const char*);
	typedef bool			(*t_CLEARROBOTWARNING)			 (const char*);

	typedef bool			(*t_GETROBOTINFO)				 (bool &, bool &, bool &);
	typedef bool			(*t_GETMAPCOORDINATES)			 (long &, long &, long&, long);

	//Common
	typedef bool			(*t_SENDCOMMSTATUS)				 (const char *);
	typedef bool			(*t_USERLOGGEDONASENGINEER)		 (bool &);
	typedef bool			(*t_USERLOGGEDONASOPERATOR)		 (bool &);
	typedef bool			(*t_GETUSERSTRING)				 (int , char *, int , char *, int);
	typedef bool			(*t_GETSTATUSGEMACTIVE)			 (bool &);
	typedef bool			(*t_ERRORMESSAGE)				 (const char *);
	typedef bool			(*t_WARNINGMESSAGE)				 (const char *);
	typedef bool			(*t_INFOMESSAGE)				 (const char *);
	typedef bool			(*t_GETTESTERTYPE)				 (char *, int);
	typedef bool			(*t_GETSAVESTR)					 (char *, int );
	typedef bool			(*t_GETLOGONSTR)				 (char *, int );
	typedef bool			(*t_GETPRIV)					 (int &);

	//Datalog additional information
	typedef bool			(*t_GETUSERDATA)				 (int , char *, char *, int);
	typedef bool			(*t_SETUSERDATA)				 (int , const char *, const char *);

	//Resource Map functions
	typedef bool			(*t_GETGROUPPINCOUNT)			(int , int& );
	typedef bool			(*t_GETGROUPNAME)				(int , int , char* );
	typedef bool			(*t_GETPINNAME)					(int , int , char* );
	typedef bool			(*t_GETNUMBEROFGROUPS)			(int& );
	typedef bool			(*t_GETNUMBEROFPINS)			(int& );
	typedef bool			(*t_GETGROUPPINMEMBERINDEX)		(int groupIndex, int PinIndexInGroup, int& pinIndex);
	typedef bool			(*t_GETPINMAPINFO)				(int , int , int , char* , int& );
	typedef bool 			(*t_GETGROUPPINMEMBERNAME)		(int , int , int , char* );
	//HV Status
	typedef BOOL			(*t_ISHIGHVOLTAGEENABLED)		(HV_INTERLOCK_STATUS_e& status);
	//Dialog
	typedef bool			(*t_RUNMODALDIALOG)				(ModalDialogDescription * pModalDialogDescription);
	typedef bool			(*t_EDISPLAYINFOWAITBOX)		(long action, const char * info_string, int CurPos, int StartRange, int EndRange);
	typedef bool			(*t_EDISPLAYUIWAITBOX)			(long time_out, const char* display_string);
	typedef bool			(*t_ECHECKUSEROVERRIDE)			(Operator_override &overr);
	//Time
	typedef TimeMarker_t	(*t_GETTIMERVALUE)				(const TimeValue_t seconds);
	typedef TimeMarker_t	(*t_DELAY_T)						(const TimeMarker_t desiredTimerValue);
	typedef TimeValue_t		(*t_DELAY_S)						(const TimeValue_t desiredSeconds);
	typedef TimeValue_t		(*t_ELAPSEDTIME)					(const TimeMarker_t time_marker);
	typedef TimeValue_t		(*t_CONVERTDELTATICKS)			(const TimeMarker_t delta_time);

	class FlowManagementFunctions
	{
	public:
		//Flow Management
		bool	ActivateInternalLoop		(bool bActivate);
		bool	RunProgram					(void);  
		bool	RunProgramManual			(void);
		bool	StopTestProgram				(void);

		bool	Retest						(int iRetestID = ID_RETEST);
		bool	RestoreFlowData				(bool bRestore);

		bool	GetNextSerialNumber			(int& iNextSerial);
		bool	SetNextSerialNumber			(int iNextSerial);
		
		bool	StopFlow					(void);
		bool	GetRetestID					(int& iID);
		bool	LoadFlow					(char * szFlowName);
		bool	GetFlowName					(char * szFlowName, int iStrLen); 
		bool	GetCurrentFlowName			(char * szFlowName, int iStrLen);

		bool	GetProgramName				(char *szName, int iStrLen);
		bool	GetProjectDirectoryLocation	(char *szPath, int iStrLen);

		bool	GetProgramModeCode			(char* szCode, int iStrLen);
		bool	SetProgramModeCode			(const char* szCode); 

		bool	GetProgramTestCode			(char* szCode, int iStrLen);
		bool	SetProgramTestCode			(const char* szCode);

		bool	GetProgramRevision			(char* szRev, int iStrLen); 
		bool	SetProgramRevision			(const char* szRev); 

		bool	GetOperationStepNumber		(char* szStep, int iStrLen);
		bool	SetOperationStepNumber		(const char* szStep);

		bool	GetStatusIgnoreUnusedBoards	(bool& bIgnore);  
	};

	class FlowFunctions
	{
	public:

		//Function Management
		bool GetFunctionID				(int iFunctIndxInFlow, int& iFunctIndxInList);
		bool GetFunctionsCount			(int& iCount);

		bool GetFunctionName			(int iFunctIndxInFlow, char * szFuncName, int iStrLen);
		bool GetFunctionParametersCount	(int iFunctIndxInFlow, int&  iParamCount);

		bool EnableFunction				(int iFunctIndxInFlow, bool bEnable);
		bool IsFunctionEnabled			(int iFunctIndxInFlow);

		//Parameters Management
		bool GetParameterName			(int iFunctIndxInFlow, int iParIndx, char * szParName, int iStrLen);
		bool GetParameterType			(int iFunctIndxInFlow, int iParIndx, t_PARAM_TYPE& iType);

		bool GetBoolParameterValue		(int iFunctIndxInFlow, int iParIndx, bool& bValue);
		bool SetBoolParameterValue		(int iFunctIndxInFlow, int iParIndx, bool  bValue);

		bool GetStrParameterValue		(int iFunctIndxInFlow, int iParIndx, char *szVal, int iStrLen);
		bool SetStrParameterValue		(int iFunctIndxInFlow, int iParIndx, char *szVal);

		bool GetShortParameterValue		(int iFunctIndxInFlow, int iParIndx, short& shValue);
		bool SetShortParameterValue		(int iFunctIndxInFlow, int iParIndx, short  shValue);

		bool GetUShortParameterValue	(int iFunctIndxInFlow, int iParIndx, unsigned short& ushVal);
		bool SetUShortParameterValue	(int iFunctIndxInFlow, int iParIndx, unsigned short  ushVal);

		bool GetFloatParameterValue		(int iFunctIndxInFlow, int iParIndx, float& fVal);
		bool SetFloatParameterValue		(int iFunctIndxInFlow, int iParIndx, float  fVal);

		bool GetDoubleParameterValue	(int iFunctIndxInFlow, int iParIndx, double& dVal);
		bool SetDoubleParameterValue	(int iFunctIndxInFlow, int iParIndx, double  dVal);
		
		//Subtests Managment
		bool GetSubtestCount			(int iFunctIndxInFlow, int& iCount);
		bool GetSubtestLimitsCount		(int iFunctIndxInFlow, int iSubtestIndx, int& iCount);

		bool GetSubtestLimitType		(int iFunctIndxInFlow, int iSubtestIndx, t_LIMIT_TYPE& iType);
		bool GetSubtestLimitUnit		(int iFunctIndxInFlow, int iSubtestIndx, char* szUnit, int iStrLen);

		bool GetSubtestLimitMinMaxDouble (int iFunctIndxInFlow, int iSubtestIndx, int iLimIndx, double& dMin, double& dMax);
		bool SetSubtestLimitMinMaxDouble (int iFunctIndxInFlow, int iSubtestIndx, int iLimIndx, double  dMin, double  dMax);

		bool GetSubtestLimitMinDouble	(int iFunctIndxInFlow, int iSubtestIndx, int iLimIndx, double& dMin);
		bool SetSubtestLimitMinDouble	(int iFunctIndxInFlow, int iSubtestIndx, int iLimIndx, double  dMin);

		bool GetSubtestLimitMaxDouble	(int iFunctIndxInFlow, int iSubtestIndx, int iLimIndx, double& dMax);
		bool SetSubtestLimitMaxDouble	(int iFunctIndxInFlow, int iSubtestIndx, int iLimIndx, double  dMax);

		bool GetSubtestLimitMinMaxHex	(int iFunctIndxInFlow, int iSubtestIndx, int iLimIndx, unsigned short& shMin, unsigned short& shMax);
		bool SetSubtestLimitMinMaxHex	(int iFunctIndxInFlow, int iSubtestIndx, int iLimIndx, unsigned short  shMin, unsigned short  shMax);

		bool GetSubtestLimitMinHex		(int iFunctIndxInFlow, int iSubtestIndx, int iLimIndx, unsigned short& shMin);
		bool SetSubtestLimitMinHex		(int iFunctIndxInFlow, int iSubtestIndx, int iLimIndx, unsigned short  shMin);

		bool GetSubtestLimitMaxHex		(int iFunctIndxInFlow, int iSubtestIndx, int iLimIndx, unsigned short& shMax);
		bool SetSubtestLimitMaxHex		(int iFunctIndxInFlow, int iSubtestIndx, int iLimIndx, unsigned short  shMax);

		bool IsSubtestLimitMinMaxActive(int iFunctIndxInFlow, int iSubtestIndx, bool& bMinActive, bool& bMaxActive);
		bool SetSubtestLimitMinMaxActive(int iFunctIndxInFlow, int iSubtestIndx, bool  bMinActive, bool  bMaxActive);

		bool IsSubtestLimitMinActive	(int iFunctIndxInFlow, int iSubtestIndx, bool& bMinActive);
		bool SetSubtestLimitMinActive	(int iFunctIndxInFlow, int iSubtestIndx, bool  bMinActive);

		bool IsSubtestLimitMaxActive	(int iFunctIndxInFlow, int iSubtestIndx, bool& bMaxActive);
		bool SetSubtestLimitMaxActive	(int iFunctIndxInFlow, int iSubtestIndx, bool  bMaxActive);

		bool GetSubtestName				(int iFunctIndxInFlow, int iSubtestIndx, char *szName, int iStrLen);
		bool SetSubtestName				(int iFunctIndxInFlow, int iSubtestIndx, char *szName);

		bool GetSubtestNote				(int iFunctIndxInFlow, int iSubtestIndx, char *szNote, int iStrLen);
		bool SetSubtestNote				(int iFunctIndxInFlow, int iSubtestIndx, char *szNote);

		bool GetSubtestComment			(int iFunctIndxInFlow, int iSubtestIndx, char *szComment, int iStrLen);
		bool SetSubtestComment			(int iFunctIndxInFlow, int iSubtestIndx, char *szComment);

		bool GetSubtestLimitScale		(int iFunctIndxInFlow, int iSubtestIndx, t_UNITS& chScale);
		bool SetSubtestLimitScale		(int iFunctIndxInFlow, int iSubtestIndx, t_UNITS chScale);

		bool GetSubtestDeltaLimit		(int iFunctIndxInFlow, int iSubtestIndx, double& dDelta);
		bool SetSubtestDeltaLimit		(int iFunctIndxInFlow, int iSubtestIndx, double  dDelta);

		bool GetSubtestFalseBin			(int iFunctIndxInFlow, int iSubtestIndx, short& shSWBin);
		bool SetSubtestFalseBin			(int iFunctIndxInFlow, int iSubtestIndx, short shSWBin);

		bool GetSubtestLimitTrueBin		(int iFunctIndxInFlow, int iSubtestIndx, int iLimIndx, short&  iBin);
		bool SetSubtestLimitTrueBin		(int iFunctIndxInFlow, int iSubtestIndx, int iLimIndx, short   iBin);
	};

	class DataLogFunctions
	{
	public:
		bool			SkipDatalog			  (bool bSkipDlog);
		
		bool			GetSubtestLimitMinMaxDouble	(int iFunctIndxInFlow, int iSubtestIndx, int iSite, int iLimIndx, double& dMin, double& dMax);
		bool			SetSubtestLimitMinMaxDouble	(int iFunctIndxInFlow, int iSubtestIndx, int iSite, int iLimIndx, double dMin, double dMax);

		bool			GetSubtestLimitMinDouble	(int iFunctIndxInFlow, int iSubtestIndx, int iSite, int iLimIndx, double& dMin);
		bool			SetSubtestLimitMinDouble	(int iFunctIndxInFlow, int iSubtestIndx, int iSite, int iLimIndx, double dMin);

		bool			GetSubtestLimitMaxDouble	(int iFunctIndxInFlow, int iSubtestIndx, int iSite, int iLimIndx, double& dMax);
		bool			SetSubtestLimitMaxDouble	(int iFunctIndxInFlow, int iSubtestIndx, int iSite, int iLimIndx, double dMax);

		bool			GetSubtestLimitMinMaxHex	(int iFunctIndxInFlow, int iSubtestIndx, int iSite, int iLimIndx, unsigned short& shMin, unsigned short& shMax);
		bool			SetSubtestLimitMinMaxHex	(int iFunctIndxInFlow, int iSubtestIndx, int iSite, int iLimIndx, unsigned short  shMin, unsigned short  shMax);

		bool			GetSubtestLimitMinHex		(int iFunctIndxInFlow, int iSubtestIndx, int iSite, int iLimIndx, unsigned short& shMin);
		bool			SetSubtestLimitMinHex		(int iFunctIndxInFlow, int iSubtestIndx, int iSite, int iLimIndx, unsigned short  shMin);

		bool			GetSubtestLimitMaxHex		(int iFunctIndxInFlow, int iSubtestIndx, int iSite, int iLimIndx, unsigned short& shMax);
		bool			SetSubtestLimitMaxHex		(int iFunctIndxInFlow, int iSubtestIndx, int iSite, int iLimIndx, unsigned short  shMax);

		bool			IsSubtestLimitMinMaxActive	(int iFunctIndxInFlow, int iSubtestIndx, int iSite, bool& bMinActive, bool& bMaxActive);
		bool			SetSubtestLimitMinMaxActive	(int iFunctIndxInFlow, int iSubtestIndx, int iSite, bool  bMinActive, bool  bMaxActive);

		bool			IsSubtestLimitMinActive		(int iFunctIndxInFlow, int iSubtestIndx, int iSite, bool& bMinActive);
		bool			SetSubtestLimitMinActive	(int iFunctIndxInFlow, int iSubtestIndx, int iSite, bool  bMinActive);

		bool			IsSubtestLimitMaxActive		(int iFunctIndxInFlow, int iSubtestIndx, int iSite, bool& bMaxActive);
		bool			SetSubtestLimitMaxActive	(int iFunctIndxInFlow, int iSubtestIndx, int iSite, bool  bMaxActive);

		bool			GetSubtestName				(int iFunctIndxInFlow, int iSubtestIndx, int  iSite, char *szName, int iStrLen);
		bool			SetSubtestName				(int iFunctIndxInFlow, int iSubtestIndx, int  iSite, char *szName);

		bool			GetSubtestNote				(int iFunctIndxInFlow, int iSubtestIndx, int  iSite, char *szNote, int iStrLen);
		bool			SetSubtestNote				(int iFunctIndxInFlow, int iSubtestIndx, int  iSite, char *szNote);

		bool			GetSubtestComment			(int iFunctIndxInFlow, int iSubtestIndx, int  iSite, char *szComment, int iStrLen);
		bool			SetSubtestComment			(int iFunctIndxInFlow, int iSubtestIndx, int  iSite, char *szComment);

		bool			GetSubtestLimitScale		(int iFunctIndxInFlow, int iSubtestIndx, int iSite, t_UNITS& chScale);
		bool			SetSubtestLimitScale		(int iFunctIndxInFlow, int iSubtestIndx, int iSite, t_UNITS chScale);

		bool			GetSerialNumber				(int iSite, long& lSerial_num);
		bool			SetSerialNumber				(int iSite, long lSerial_num);

		bool			GetPostTestComment			(int iFunctIndxInFlow, int iSubtestIndx, int iSite, char *szComment, int iStrLen);
		bool			SetPostTestComment			(int iFunctIndxInFlow, int iSubtestIndx, int iSite, char *szComment);

		bool			GetTestExecutionTime		(float& fTime);
		bool			GetFunctionExecutionTime	(int iFunctIndxInFlow, float& fTime);

		bool			GetResultDouble				(int iFunctIndxInFlow, int iSubtestIndx, int iSite, double& dVal);
		bool			SetResultDouble				(int iFunctIndxInFlow, int iSubtestIndx, int iSite, double dVal);

		bool			GetResultHex				(int iFunctIndxInFlow, int iSubtestIndx, int iSite, unsigned short& ushVal);
		bool			SetResultHex				(int iFunctIndxInFlow, int iSubtestIndx, int iSite, unsigned short ushVal);

		bool			GetDeviceStartTestTime		(int iSite, char * szStartTime, int iStrLen);

		bool			GetTotalTested				(int& iTotalTested);
		bool			GetSiteTotalTested			(int iSite, int& iTotalTested);

		bool			GetTotalPass				(int& iTotalPass);
		bool			GetSiteTotalPass			(int iSite, int& iTotalPass);

		bool			GetTotalFail				(int& iTotalFail);
		bool			GetSiteTotalFail			(int iSite, int& iTotalFail);

		bool			GetMostFailBin				(int& iCount, int& iMostFailBin);
		bool			GetSiteMostFailBin			(int iSite, int& iCount, int& iMostFailBin);

		bool			GetDUTCountInBin			(int iSWBin, int& iCount);
		bool			GetSiteDUTCountInBin		(int iSWBin, int iSite, int& iCount);

		bool			GetDUTCountInHWBin			(int iHWBin, int& iCount);
		bool			GetSiteDUTCountInHWBin		(int iHWBin, int iSite, int& iCount);

		bool			GetPassedLimitInfoDouble	(int iFunctIndxInFlow, int iSubtestIndx, int iSite, int& iLimIndx, double& dMin, double& dMax, t_TEST_RESULT_STATUS& uchBinStatus); 
		bool			GetPassedLimitInfoHex		(int iFunctIndxInFlow, int iSubtestIndx, int iSite, int& iLimIndx, unsigned short& ushMin, unsigned short& ushMax, t_TEST_RESULT_STATUS& uchBinStatus) ;

		bool			GetBin						(int iFunctIndxInFlow, int iSubtestIndx, int iSite, int& iBin, t_BIN_STATUS& uchBinStatus);
		bool			SetBin						(int iFunctIndxInFlow, int iSubtestIndx, int iSite, int iBin, t_BIN_STATUS& uchBinStatus);

		bool			GetSiteBin					(int iSite, int& iBin, t_BIN_STATUS& uchBinStatus);
		bool			ForceSiteBin				(int iSite, int iBin, t_BIN_STATUS& uchBinStatus);

		bool			GetDUT_XY					(int iSite, short& shX, short& shY);
		bool			SetDUT_XY					(int iSite, short  shX, short  shY);

		bool			GetSubtestType				(int iFunctIndxInFlow, int iSubtestIndx, char& chType);
		bool			SetSubtestType				(int iFunctIndxInFlow, int iSubtestIndx, char chType);

		bool			AppendLotSummaryComment		(const char* szComment);  
		bool			ClearLotSummaryComments		(void);

		bool			GetDeviceName				(char* szName, int iStrLen);  
		bool			SetDeviceName				(const char* szName);

		//Additional information
		bool			GetUserData 				(int iSite, char* szName, char* szValue, int iStrLen);
		bool			SetUserData 				(int iSite, const char* szName, const char* szValue);
	};

	class RobotFunctions
	{
		public:
		//Robot management
		bool		 Invoke             (const char * szString);
		bool		 Invoke             (const char *szString, const char *szParam);
		bool		 Invoke             (const char * szString, unsigned long iSite);
		bool		 Invoke             (const char *szString, const char *szParam, unsigned long iSite);

		bool		 Get                (const char *szString, char * szVal, int iStrLen);
		bool		 Get                (const char *szString, unsigned long iSite, char * szVal, int iStrLen);

		bool		 Get                (const char *szString, long& lVal);
		bool		 Get                (const char *szString, unsigned long iSite, long& lVal);

		bool		 IndexTo            (long X, long Y, long iSite = 1);
		bool		 IndexToZ           (long X, long Y, long Z, long iSite = 1);

		bool		 GetRobotName       (char * szVal, int iStrLen);

		bool		 Set				(const char *szString, const char *szParam);
		bool		 Set	            (const char *szString, long lVal);
		bool		 Set				(const char *szString, const char *szParam, unsigned long iSite);
		bool		 Set	            (const char *szString, long lVal, unsigned long iSite);

		bool		 GetMissingWafer    (char* szMissing_Wafer, int iStrLen);
		bool		 GetCompletedWafer  (char* szCompleted_Wafer, int iStrLen);
		bool		 GetWaferInProgress (char* szWafer_In_Progress, int iStrLen);
		bool		 GetSublotName		(char* szSublot_Name, int iStrLen);
		bool		 GetTotalWafer		(char* szTotal_Wafer, int iStrLen);
		bool		 GetWaferList       (char* szWafer_List, int iStrLen);

		bool		 SetMissingWafer    (char* szMissing_Wafer);
		bool		 SetCompletedWafer  (char* szCompleted_Wafer);
		bool		 SetWaferInProgress (char* szWafer_In_Progress);
		bool		 SetSublotName		(char* szSublot_Name);
		bool		 SetTotalWafer		(char* szTotal_Wafer);
		bool		 SetWaferList		(char* szWafer_List);

		//Lot ID Wafer ID managment
		bool		 GetLotID			(char *szLotID, int iStrLen);
		bool		 SetLotID			(char *szLotID);
		bool		 GetModuleID		(char *szModuleID, int iStrLen);

		bool		 SetRobotAlarm		(const char* szAlarm);
		bool		 ClearRobotAlarm	(const char* szAlarm);
		bool		 SetRobotWarning	(const char* szWarning);
		bool		 ClearRobotWarning	(const char* szWarning);

		bool		 NewLot				(const char* szName);	

		bool		 GetRobotInfo		(bool &bIsManualRobot, bool &bIsWafer, bool &bRobotSetLotID);
		bool		 GetMapCoordinates	(long &lX, long &lY, long&lZ, long iSite);
	};

	class UserFunctions
	{
	public:	 
		//User string management 
		class UserAtr
		{	
		public: 
			bool Get_ATR_CMD_LINE(char *szVal, int iStrLen); 
			bool Set_ATR_CMD_LINE(char *szVal);
		};

		class UserPrr 
		{
		public:
			bool Get_PRR_PART_ID_OPTIONS(int& iVal);
			bool Set_PRR_PART_ID_OPTIONS(int iVal);
		};

		class UserMir
		{
		public:
			bool Get_MIR_STAT_NUM(unsigned char& uchVal);
			bool Get_MIR_MODE_COD(char& chVal);
			bool Get_MIR_RTST_COD(char& chVal);
			bool Get_MIR_PROT_COD(char& chVal);
			bool Get_MIR_BURN_TIM(unsigned short& ushVal);
			bool Get_MIR_CMOD_COD(char& chVal);
			bool Get_MIR_LOT_ID(char *szVal, int iStrLen);
			bool Get_MIR_PART_TYP(char *szVal, int iStrLen);
			bool Get_MIR_NODE_NAM(char *szVal, int iStrLen);
			bool Get_MIR_TSTR_TYP(char *szVal, int iStrLen);
			bool Get_MIR_JOB_NAM(char *szVal, int iStrLen);
			bool Get_MIR_JOB_REV(char *szVal, int iStrLen);
			bool Get_MIR_SBLOT_ID(char *szVal, int iStrLen);
			bool Get_MIR_OPER_NAM(char *szVal, int iStrLen);
			bool Get_MIR_EXEC_TYP(char *szVal, int iStrLen);
			bool Get_MIR_EXEC_VER(char *szVal, int iStrLen);
			bool Get_MIR_TEST_COD(char *szVal, int iStrLen);
			bool Get_MIR_TST_TEMP(char *szVal, int iStrLen);
			bool Get_MIR_USER_TXT(char *szVal, int iStrLen);
			bool Get_MIR_AUX_FILE(char *szVal, int iStrLen);
			bool Get_MIR_PKG_TYP(char *szVal, int iStrLen);
			bool Get_MIR_FAMLY_ID(char *szVal, int iStrLen);
			bool Get_MIR_DATE_COD(char *szVal, int iStrLen);
			bool Get_MIR_FACIL_ID(char *szVal, int iStrLen);
			bool Get_MIR_FLOOR_ID(char *szVal, int iStrLen);
			bool Get_MIR_PROC_ID(char *szVal, int iStrLen);
			bool Get_MIR_OPER_FRQ(char *szVal, int iStrLen);
			bool Get_MIR_SPEC_NAM(char *szVal, int iStrLen);
			bool Get_MIR_SPEC_VER(char *szVal, int iStrLen);
			bool Get_MIR_FLOW_ID(char *szVal, int iStrLen);
			bool Get_MIR_SETUP_ID(char *szVal, int iStrLen);
			bool Get_MIR_DSGN_REV(char *szVal, int iStrLen);
			bool Get_MIR_ENG_ID(char *szVal, int iStrLen);
			bool Get_MIR_ROM_COD(char *szVal, int iStrLen);
			bool Get_MIR_SERL_NUM(char *szVal, int iStrLen);
			bool Get_MIR_SUPR_NAM(char *szVal, int iStrLen);
			bool Get_MIR_JOB_NAM_OPTIONS(int& iVal);

			bool Set_MIR_STAT_NUM(unsigned char uchVal);
			bool Set_MIR_MODE_COD(char chVal);
			bool Set_MIR_RTST_COD(char chVal);
			bool Set_MIR_PROT_COD(char chVal);
			bool Set_MIR_BURN_TIM(unsigned short ushVal);
			bool Set_MIR_CMOD_COD(char chVal);
			bool Set_MIR_LOT_ID(char *szVal);
			bool Set_MIR_PART_TYP(char *szVal);
			bool Set_MIR_NODE_NAM(char *szVal);
			bool Set_MIR_TSTR_TYP(char *szVal);
			bool Set_MIR_JOB_NAM(char *szVal);
			bool Set_MIR_JOB_REV(char *szVal);
			bool Set_MIR_SBLOT_ID(char *szVal);
			bool Set_MIR_OPER_NAM(char *szVal);
			bool Set_MIR_EXEC_TYP(char *szVal);
			bool Set_MIR_EXEC_VER(char *szVal);
			bool Set_MIR_TEST_COD(char *szVal);
			bool Set_MIR_TST_TEMP(char *szVal);
			bool Set_MIR_USER_TXT(char *szVal);
			bool Set_MIR_AUX_FILE(char *szVal);
			bool Set_MIR_PKG_TYP(char *szVal);
			bool Set_MIR_FAMLY_ID(char *szVal);
			bool Set_MIR_DATE_COD(char *szVal);
			bool Set_MIR_FACIL_ID(char *szVal);
			bool Set_MIR_FLOOR_ID(char *szVal);
			bool Set_MIR_PROC_ID(char *szVal);
			bool Set_MIR_OPER_FRQ(char *szVal);
			bool Set_MIR_SPEC_NAM(char *szVal);
			bool Set_MIR_SPEC_VER(char *szVal);
			bool Set_MIR_FLOW_ID(char *szVal);
			bool Set_MIR_SETUP_ID(char *szVal);
			bool Set_MIR_DSGN_REV(char *szVal);
			bool Set_MIR_ENG_ID(char *szVal);
			bool Set_MIR_ROM_COD(char *szVal);
			bool Set_MIR_SERL_NUM(char *szVal);
			bool Set_MIR_SUPR_NAM(char *szVal);
			bool Set_MIR_JOB_NAM_OPTIONS(int iVal);
		};

		class UserMrr 
		{
		public:
			// MRR Get Functions
			bool Get_MRR_DISP_COD(char& chVal);
			bool Get_MRR_USR_DESC(char *szVal, int iStrLen);
			bool Get_MRR_EXC_DESC(char *szVal, int iStrLen);

			// MRR Set Functions
			bool Set_MRR_DISP_COD(char chVal);
			bool Set_MRR_USR_DESC(char *szVal);
			bool Set_MRR_EXC_DESC(char *szVal);
		};



		class UserPcr 
		{
		public:
			// PCR Get Functions
			bool Get_PCR_PART_CNT(unsigned long& ulVal);
			bool Get_PCR_RTST_CNT(unsigned long& ulVal);
			bool Get_PCR_ABRT_CNT(unsigned long& ulVal);
			bool Get_PCR_GOOD_CNT(unsigned long& ulVal);
			bool Get_PCR_FUNC_CNT(unsigned long& ulVal);

			// PCR Set Functions
			bool Set_PCR_PART_CNT(unsigned long ulVal);
			bool Set_PCR_RTST_CNT(unsigned long ulVal);
			bool Set_PCR_ABRT_CNT(unsigned long ulVal);
			bool Set_PCR_GOOD_CNT(unsigned long ulVal);
			bool Set_PCR_FUNC_CNT(unsigned long ulVal);
		};

		class UserSdr
		{
		public:
			// SDR Get Functions
			bool Get_SDR_HAND_TYP(char *szVal, int iStrLen);
			bool Get_SDR_HAND_ID(char *szVal, int iStrLen);
			bool Get_SDR_CARD_TYP(char *szVal, int iStrLen);
			bool Get_SDR_CARD_ID(char *szVal, int iStrLen);
			bool Get_SDR_LOAD_TYP(char *szVal, int iStrLen);
			bool Get_SDR_LOAD_ID(char *szVal, int iStrLen);
			bool Get_SDR_DIB_TYP(char *szVal, int iStrLen);
			bool Get_SDR_DIB_ID(char *szVal, int iStrLen);
			bool Get_SDR_CABL_TYP(char *szVal, int iStrLen);
			bool Get_SDR_CABL_ID(char *szVal, int iStrLen);
			bool Get_SDR_CONT_TYP(char *szVal, int iStrLen);
			bool Get_SDR_CONT_ID(char *szVal, int iStrLen);
			bool Get_SDR_LASR_TYP(char *szVal, int iStrLen);
			bool Get_SDR_LASR_ID(char *szVal, int iStrLen);
			bool Get_SDR_EXTR_TYP(char *szVal, int iStrLen);
			bool Get_SDR_EXTR_ID(char *szVal, int iStrLen);

			// SDR Set Functions
			bool Set_SDR_HAND_TYP(char *szVal);
			bool Set_SDR_HAND_ID(char *szVal);
			bool Set_SDR_CARD_TYP(char *szVal);
			bool Set_SDR_CARD_ID(char *szVal);
			bool Set_SDR_LOAD_TYP(char *szVal);
			bool Set_SDR_LOAD_ID(char *szVal);
			bool Set_SDR_DIB_TYP(char *szVal);
			bool Set_SDR_DIB_ID(char *szVal);
			bool Set_SDR_CABL_TYP(char *szVal);
			bool Set_SDR_CABL_ID(char *szVal);
			bool Set_SDR_CONT_TYP(char *szVal);
			bool Set_SDR_CONT_ID(char *szVal);
			bool Set_SDR_LASR_TYP(char *szVal);
			bool Set_SDR_LASR_ID(char *szVal);
			bool Set_SDR_EXTR_TYP(char *szVal);
			bool Set_SDR_EXTR_ID(char *szVal);
		};

		class UserWir
		{
		public:
			bool Get_WIR_WAFER_ID(char *szVal, int iStrLen);
			bool Set_WIR_WAFER_ID(char *szVal);
		};

		class UserWrr
		{
		public:
			// WRR Get Functions
			bool Get_WRR_PART_CNT(unsigned long& ulVal);
			bool Get_WRR_RTST_CNT(unsigned long& ulVal);
			bool Get_WRR_ABRT_CNT(unsigned long& ulVal);
			bool Get_WRR_GOOD_CNT(unsigned long& ulVal);
			bool Get_WRR_FUNC_CNT(unsigned long& ulVal);
			bool Get_WRR_WAFER_ID(char *szVal, int iStrLen);
			bool Get_WRR_FABWF_ID(char *szVal, int iStrLen);
			bool Get_WRR_FRAME_ID(char *szVal, int iStrLen);
			bool Get_WRR_MASK_ID(char *szVal, int iStrLen);
			bool Get_WRR_USR_DESC(char *szVal, int iStrLen);
			bool Get_WRR_EXC_DESC(char *szVal, int iStrLen);

			// WRR Set Functions
			bool Set_WRR_PART_CNT(unsigned long ulVal);
			bool Set_WRR_RTST_CNT(unsigned long ulVal);
			bool Set_WRR_ABRT_CNT(unsigned long ulVal);
			bool Set_WRR_GOOD_CNT(unsigned long ulVal);
			bool Set_WRR_FUNC_CNT(unsigned long ulVal);
			bool Set_WRR_WAFER_ID(char *szVal);
			bool Set_WRR_FABWF_ID(char *szVal);
			bool Set_WRR_FRAME_ID(char *szVal);
			bool Set_WRR_MASK_ID(char *szVal);
			bool Set_WRR_USR_DESC(char *szVal);
			bool Set_WRR_EXC_DESC(char *szVal);
		};

		class UserWcr
		{
		public:
			// WCR Get Functions
			bool Get_WCR_WAFR_SIZ(float& fVal);
			bool Get_WCR_DIE_HT(float& fVal);
			bool Get_WCR_DIE_WID(float& fVal);
			bool Get_WCR_WF_UNITS(unsigned char& uchVal);
			bool Get_WCR_WF_FLAT(char& chVal);
			bool Get_WCR_CENTER_X(short& shVal);
			bool Get_WCR_CENTER_Y(short& shVal);
			bool Get_WCR_POS_X(char& chVal);
			bool Get_WCR_POS_Y(char& chVal);

			// WCR Set Functions
			bool Set_WCR_WAFR_SIZ(float fVal);
			bool Set_WCR_DIE_HT(float fVal);
			bool Set_WCR_DIE_WID(float fVal);
			bool Set_WCR_WF_UNITS(unsigned char uchVal);
			bool Set_WCR_WF_FLAT(char chVal);
			bool Set_WCR_CENTER_X(short shVal);
			bool Set_WCR_CENTER_Y(short shVal);
			bool Set_WCR_POS_X(char chVal);
			bool Set_WCR_POS_Y(char chVal);
		};

		class UserPtr
		{
		public:
			// PTR Get Functions
			bool Get_PTR_C_RESFMT(char *szVal, int iStrLen);
			bool Get_PTR_C_LLMFMT(char *szVal, int iStrLen);
			bool Get_PTR_C_HLMFMT(char *szVal, int iStrLen);

			// PTR Set Functions
			bool Set_PTR_C_RESFMT(char *szVal);
			bool Set_PTR_C_LLMFMT(char *szVal);
			bool Set_PTR_C_HLMFMT(char *szVal);
		};

		UserAtr Atr;
		UserPrr Prr;
		UserMir Mir;
		UserMrr Mrr;
		UserPcr Pcr;
		UserSdr Sdr;
		UserWir Wir;
		UserWrr Wrr;
		UserWcr Wcr;
		UserPtr Ptr;
	};

	class SiteManagementFunctions
	{
	public:
		//Site Management functions
		bool			GetSiteCount	(int& iCount);
		bool			IsSiteActive	(int iSite);
		bool			IsAnySiteActive	(void);

		bool			EnableSite		(int iSite);
		bool			DisableSite		(int iSite);

		bool			EnableAllSites	(void);
		bool			DisableAllSites	(void);
	};

	class BinMapFunctions
	{
	public:
		//BinMap management
		bool			GetAlarmBin		(int& iAlarmBin);

		bool			GetHWBin		(int iSWBin, unsigned char& uchHWBin);
		bool			GetBinStatus	(int iSWBin, t_BIN_STATUS& uchStatus);

		bool			GetBinName		(int iSWBin, char * szName, int iStrLen);
	};

	class CommonFunctions
	{
	public:
		//Common
		bool			GetUserName				(char *szName, int iStrLen);
		bool			GetVATEVersion			(char *szVATEVersion, int iStrLen);
		bool			GetTesterType			(char *szTesterType, int iStrLen);

		bool			GetSaveString			(char *szStr, int iStrLen);
		bool			GetLoggedOnStatusString	(char *szStr, int iStrLen);
		bool			UserHasOperatorPriv		(bool &bPriv);
		bool			UserHasMaintenancePriv	(bool &bPriv);
		bool			UserHasEngineeringPriv	(bool &bPriv);
		bool			UserHasProgrammingPriv	(bool &bPriv);
		bool			UserHasSysAdminPriv		(bool &bPriv);

		bool			GetComputerName			(char *szCompName, int iStrLen);
		bool			GetCPUType				(char *szCPUType, int iStrLen, int& iType);

		bool			ErrorMessage			(const char *szMessage);
		bool			WarningMessage			(const char *szMessage);
		bool			InfoMessage				(const char *szMessage);

		bool			SendCommStatus			(const char *szMessage);
		bool			UserLoggedOnAsEngineer	(bool &bIsEng);
		bool			UserLoggedOnAsOperator	(bool &bIsOp);
		bool			GetUserString			(int iStrIndx, char *szString, int iStrLen, char *szDescr, int iDescrLen);
		bool			GetStatusGEMActive		(bool &bStatus);

		//Resource Map functions
		bool			GetNumberOfPins			(int& iNumPins);
		bool			GetPinName				(int iPinIndex, int iBufSize, char* szName);
		bool			GetNumberOfGroups		(int& iNumGroups);
		bool			GetGroupName			(int iGroupIndex, int iBufSize, char* szName);
		bool			GetGroupPinCount		(int iGroupIndex, int& iNumPinsInGroup);
		bool			GetGroupPinMemberIndex	(int iGroupIndex, int iPinIndexInGroup, int& iPinIndex);
		bool			GetGroupPinMemberName	(int iGroupIndex, int iPinIndexInGroup, int iBufSize, char* szName);
		bool			GetPinMapInfo			(int iPinIndex, int iSiteOneBased, int iBufSize, char* szBuffer, int& iPinMapInfoLength);
		//HV Status
		BOOL			GetHighVoltageStatus	(HV_INTERLOCK_STATUS_e& status);
	};

	class DialogFunctions
	{
	public:

		bool RunModalDialog(ModalDialogDescription * pModalDialogDescription);
		bool EDisplayInfoWaitBox(long action, const char * info_string = NULL, int CurPos = 0, int StartRange = 0, int EndRange = 100);
		bool EDisplayUIWaitBox(long time_out, const char* display_string);
		bool ECheckUserOverride(Operator_override &overr);
	};

	class TimerFunctions
	{
	public:

		TimeValue_t   Delay(const TimeValue_t seconds);
		TimeMarker_t  GetTimeMarker(const TimeValue_t seconds);
		TimeValue_t   ElapsedTime(const TimeMarker_t time_marker);
		TimeValue_t   TimeMarkerDelta(const TimeMarker_t time_marker_1, const TimeMarker_t time_marker_2);
		TimeValue_t   WaitUntilTimeMarker(const TimeMarker_t time_marker);
		TimeValue_t   WaitForTimeMarkerDelta(const TimeMarker_t ref_time_marker, const TimeValue_t delta_seconds, TimeMarker_t* new_time_marker = NULL);
	};

	class FlowHooks
	{
	public:
		FlowManagementFunctions	    FlowManagement;
		FlowFunctions				Flow;
		DataLogFunctions			DataLog;
		SiteManagementFunctions		Site;
		RobotFunctions				Robot;
		UserFunctions				User;
		DialogFunctions				Dialog;
		BinMapFunctions				BinMap;
		CommonFunctions				Common;
		TimerFunctions				Timer;
	};

	__declspec(selectany ) FlowHooks FH;

	/////////////////////////////////////////////////////////////////////////////////////////////////////////////
	FLOWHOOKS_API void InitFManageFunc(//Flow Management 
										t_ACTIVATEINTERNALLOOP, t_RETEST, t_RESTOREFLOWDATA, t_STOPFLOW,
										t_GETRETESTID, t_LOADFLOW, t_GETFLOWNAME, t_GETCURRFLOWNAME,
										//Parameters Management
										t_GETBOOLPARAMVAL, t_SETBOOLPARAMVAL, t_GETSTRPARAMVAL, t_SETSTRPARAMVAL,
										t_GETSHORTPARAMVAL, t_SETSHORTPARAMVAL, t_GETUSHORTPARAMVAL, t_SETUSHORTPARAMVAL,
										t_GETFLOATPARAMVAL, t_SETFLOATPARAMVAL, t_GETDOUBLEPARAMVAL, t_SETDOUBLEPARAMVAL,
										t_GETPARAMNAME, t_GETPARAMTYPE,
										//Subtests Managment
										t_GETLIMITMINMAXDBL, t_SETLIMITMINMAXDBL, t_GETLIMITMINMAXHEX, t_SETLIMITMINMAXHEX,
										t_GETFLOWLIMITMINMAXDBL, t_SETFLOWLIMITMINMAXDBL, t_GETFLOWLIMITMINMAXHEX, t_SETFLOWLIMITMINMAXHEX,
										t_GETLIMITMINMAXACTIVE, t_SETLIMITMINMAXACTIVE, t_GETFLOWLIMITMINMAXACTIVE, t_SETFLOWLIMITMINMAXACTIVE,
										t_GETSUBTESTCOUNT, t_GETSUBTESTLIMITSCOUNT, t_GETSUBTESTNAME, t_SETSUBTESTNAME,
										t_GETFLOWSUBTESTNAME, t_SETFLOWSUBTESTNAME, t_GETDELTALIMIT, t_SETDELTALIMIT,
										t_GETSUBTESTNOTE, t_SETSUBTESTNOTE, t_GETSUBTESTCOMMENT, t_SETSUBTESTCOMMENT,
										t_GETFLOWSUBTESTNOTE, t_SETFLOWSUBTESTNOTE,
										t_GETFLOWSUBTESTCOMMENT, t_SETFLOWSUBTESTCOMMENT, t_GETFLOWLIMITSCALE, t_SETFLOWLIMITSCALE,
										t_GETSUBTESTFALSEBIN, t_SETSUBTESTFALSEBIN, t_GETSUBTESTLIMITTRUEBIN, t_SETSUBTESTLIMITTRUEBIN,
										//Function Management
										t_GETFUNCTIONID, t_ENABLEFUNCTION, t_ISFUNCTIONENABLED,
										t_GETFUNCNAME, t_GETFUNCPARAMCOUNT,
										//Datalog Management
										t_SKIPDATALOG, t_GETPROGRAMNAME, t_GETLOTID, t_SETLOTID, t_GETMODULEID, t_GETOPERATORNAME,
										t_GETSUBTESTLIMITUNIT,t_GETFUNCTIONSCOUNT, t_GETSITECOUNT, t_GETSUBTESTLIMITSCALE,
										t_SETSUBTESTLIMITSCALE,t_GETPASSEDLIMITINFODOUBLE, t_GETPASSEDLIMITINFOHEX,
										t_GETSUBTESTLIMITTYPE, t_GETPROJPATH, t_GETSERIALNUMBER, t_SETSERIALNUMBER,
										t_GETNEXTSERIALNUMBER, t_SETNEXTSERIALNUMBER, t_GETVATEVERSION, t_GETDEVICESTARTTESTTIME,
										t_GETPOSTTESTCOMMENT,  t_SETPOSTTESTCOMMENT, t_GETCOMPUTERNAME, t_GETCPUTYPE,
										t_GETTESTEXECUTIONTIME,	t_GETFUNCTIONEXECUTIONTIME,
										t_GETRESULTDOUBLE, t_SETRESULTDOUBLE, t_GETRESULTHEX, t_SETRESULTHEX, 
										t_GETBIN, t_SETBIN,	t_GETDUT_XY, t_SETDUT_XY,  t_GETTESTTYPE, t_SETTESTTYPE,
										t_ISSITEACTIVE, t_DISABLESITE, t_ENABLESITE, t_DISABLEALLSITES, 
										t_ENABLEALLSITES, t_GETALARMBIN, t_GETHWBIN, t_GETBINSTATUS, 
										t_GETBINNAME, t_GETSITEBIN, t_FORCESITEBIN, t_GETTOTALTESTED, t_GETSITETOTALTESTED,
										t_GETTOTALPASS,	 t_GETSITETOTALPASS, t_GETTOTALFAIL, t_GETSITETOTALFAIL,
										t_GETMOSTFAILBIN, t_GETSITEMOSTFAILBIN, t_GETDUTCOUNTINBIN, t_GETSITEDUTCOUNTINBIN,
										t_GETDUTCOUNTINHWBIN, t_GETSITEDUTCOUNTINHWBIN,
										//Robot management
										t_INVOKE, t_INVOKEPARAM, t_INVOKESITE, t_INVOKEPARAMSITE,
										t_GET, t_GETSITE, t_GETVAL, t_GETVALSITE, t_INDEXTO, t_INDEXTOZ, t_GETROBOTNAME,
										t_SETPARAM, t_SETVAL, t_SETPARAMSITE, t_SETVALSITE, 
										t_GETMISSINGWAFER, t_GETCOMPLETEDWAFER, t_GETWAFERINPROGRESS, t_GETSUBLOTNAME,
										t_GETTOTALWAFER, t_GETWAFERLIST, t_SETMISSINGWAFER, t_SETCOMPLETEDWAFER, 
										t_SETWAFERINPROGRESS, t_SETSUBLOTNAME, t_SETTOTALWAFER,	t_SETWAFERLIST,
										//User String management
										t_GETSTDFDATA_CHAR, t_GETSTDFDATA_UCHAR, t_GETSTDFDATA_SHORT, t_GETSTDFDATA_USHORT,
										t_GETSTDFDATA_INT, t_GETSTDFDATA_ULONG, t_GETSTDFDATA_FLOAT, t_GETSTDFDATA_STRING,
										t_SETSTDFDATA_CHAR, t_SETSTDFDATA_UCHAR, t_SETSTDFDATA_SHORT, t_SETSTDFDATA_USHORT,
										t_SETSTDFDATA_INT, t_SETSTDFDATA_ULONG, t_SETSTDFDATA_FLOAT, t_SETSTDFDATA_STRING,
										//Flow MAnagement (new)
										t_RUNPROGRAMMANUAL, t_RUNPROGRAM, t_STOPPROGRAM,
										t_GETPROGRAMMODECODE, t_SETPROGRAMMODECODE, t_GETPROGRAMTESTCODE, t_SETPROGRAMTESTCODE,
										t_GETPROGRAMREVISION, t_SETPROGRAMREVISION, t_GETOPERATIONSTEPNUMBER,
										t_SETOPERATIONSTEPNUMBER, t_GETSTATUSIGNOREUNUSEDBOARDS,
										//Datalog Management (new)
										t_APPENDLOTSUMMARYCOMMENT, t_CLEARLOTSUMMARYCOMMENTS, t_GETDEVICENAME,   t_SETDEVICENAME,
										//Robot management (new)
										t_ONNEWLOT, t_SETROBOTALARM, t_CLEARROBOTALARM, t_SETROBOTWARNING, t_CLEARROBOTWARNING,
										t_GETROBOTINFO, t_GETMAPCOORDINATES,
										//Common
										t_SENDCOMMSTATUS, t_USERLOGGEDONASENGINEER, t_USERLOGGEDONASOPERATOR,
										t_GETUSERSTRING, t_GETSTATUSGEMACTIVE, t_ERRORMESSAGE, t_GETTESTERTYPE,
										t_GETSAVESTR, t_GETLOGONSTR, t_GETPRIV,
										//Datalog Additional information
										t_GETUSERDATA, t_SETUSERDATA,
										//Res Map Functions
										t_GETGROUPPINCOUNT, t_GETGROUPNAME, t_GETPINNAME, t_GETNUMBEROFGROUPS,
										t_GETNUMBEROFPINS, t_GETGROUPPINMEMBERINDEX, t_GETPINMAPINFO, t_GETGROUPPINMEMBERNAME,
										//HV Status
										t_ISHIGHVOLTAGEENABLED,
										//Datalog Management
										t_ISANYSITEACTIVE,
										//Dialog
										t_RUNMODALDIALOG, t_EDISPLAYINFOWAITBOX, t_EDISPLAYUIWAITBOX, t_ECHECKUSEROVERRIDE,
										//Common
										t_WARNINGMESSAGE, t_INFOMESSAGE);

/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

#ifdef __cplusplus

}

#endif
