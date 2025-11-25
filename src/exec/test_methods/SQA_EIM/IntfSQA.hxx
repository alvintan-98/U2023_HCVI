//******************************************************************************
//
//  Module : IntfSQA.hxx
//  Purpose: Header file for IntfSQA
//
// NOTE: DO NOT MODIFY THIS FILE.  THIS FILE IS MACHINE GENERATED AND WILL BE
//       AUTOMATICALLY RECREATED.  ANY CHANGES MADE WILL BE LOST.
//
// !! --- THIS FILE HAS BEEN MANUALLY MODIFIED --- !!
//******************************************************************************

#if !defined(_INTFSQA_HXX_)
#define _INTFSQA_HXX_

// IMPORT LIBRARIES ************************************************************

#include <ExtIntfMid.hxx>
#include <evc_RunTime.hxx>

// CONSTANT DECLARATION ********************************************************

#if !defined(__DATE__)
#define __DATE__ "NoDate"
#endif

#if !defined(__TIME__)
#define __TIME__ "NoTime"
#endif

// CLASS DECLARATION ***********************************************************

class IntfSQA : public evm_BaseExtIntfMethod
{
public: 
	// The following functions are to be coded by the ExternalInterface programmer.
	virtual void ExtIntfInit( ProgramControl* program, const int head );
	virtual void ExtIntfInput( ProgramControl* program, int head, int hwid, int event );
	virtual void ExtIntfExit( ProgramControl* program, boolean last );
	virtual void StartTest( ProgramControl* program, const char *text_msg );
	virtual void EndOfTest( ProgramControl* program,const int array_size,const int site[],const int serial[],const int hwbin[],const int swbin[],const int pass[]);
	virtual void Resetting( ProgramControl* program,const char *text_msg );
	virtual void EndOfReset( ProgramControl* program,const char *text_msg );
	virtual void ChangeState( ProgramControl* program,EVX_PROGRAM_STATE state,const char *text_msg );
	virtual void LoadTestProg( ProgramControl* program, const char *text_msg );
	virtual void EndLoadTestProg( ProgramControl* program,const char *text_msg );
	virtual void SaveTestProg( ProgramControl* program,const char *text_msg );
	virtual void EndSaveTestProg( ProgramControl* program,const char *text_msg );
	virtual void DeletingTestProg( ProgramControl* program, const char *text_msg );
	virtual void EndDeleteTestProg( ProgramControl* program, const char *text_msg );
	virtual void ExtIntfSendCommand( ProgramControl* program, const ExtIntfPort port_type, const int address, const char *commandData, const int responseNeeded, const int fid );
	virtual void ExtIntfGetData( ProgramControl* program, const ExtIntfPort port_type, const int address, char *commandData, const int fid );
    virtual void ErrorReport( ProgramControl* program, boolean response, const char *error_msg, int num_of_buttons, const char *button_labels, const char *severity, WORD destination );
	virtual void EvxioMessage( ProgramControl* program, boolean responseNeeded, boolean responseAquired, const char *evxio_msg, DSP_HDR *rpl, SOCK_IPC *sipc );
	void		 init_local_member_data();
	void		 free_local_member_data();
    virtual void ExtIntfTimerExpire(ProgramControl* program, const int timerId);

	// The following functions are coded by the MethodTool in the mid file.
	IntfSQA( void );
	~IntfSQA( void );
	virtual void  DebugDump( FILE* the_file = stderr, int the_indent = 0 );

	// The following functions are initially coded by the MethodTool in the cxx file.
	static const char* CompileDate( void );

	void				PrintEPStats();
	boolean 			IsError() const { return Error; }

private:
	enum StateEnum
	{
		HALT,
		ERROR,
		INIT,
		READY,
		RESET,
		PROG_START,
		PROG_START_USER,
		PROG_RUNNING,
		PROG_RUNNING_USER,
		PROG_COMPLETE,
		BINNING,
		WAIT_NEW_WAFER,
		NEW_WAFER_POLL,
		STATE_END_MARKER // none after this
	};

	// The following are non-standard application specific functions etc.
	void				ClrError();
    boolean      		OneShotTimer_ms(int timerId, long timer_msec);
    boolean      		PeriodicTimer_ms(int timerId, long timer_msec);
    boolean      		StopTimer(int timerId);
	OpVarStruct*		LookupOpVar(ProgramControl* program, const char* name);
	const char* 		GetOpVarStr(ProgramControl* program, const char* name, const char* default_val);
	void				DoInit(ProgramControl* program);
	void				InitComms();
	void				SetState(StateEnum new_state);
	boolean 			PollSites(ProgramControl* program);
	boolean 			QuerySites(ProgramControl* program);
	boolean 			NewLot(ProgramControl* program);
	void	 			EndLot(ProgramControl* program);
	boolean 			NewWafer(ProgramControl* program);
	void	 			EndWafer(ProgramControl* program);
	void	 			WaitWafer();
	boolean 			NewTest(ProgramControl* program);
	boolean 			GetMultiSiteInfo(ProgramControl* program);
	boolean 			EVXA_IsError(ProgramControl* program, EVXAStatus status, const char* context);
	boolean 			EVXA_IsError(ProgramControl* program, const char* context);
	void				LogEvent(int sev, int line, int type, const char *format ...);
	void				LogMsg(const char* fmt, ...);
	void				PutStr(unsigned long evx_streams, const char* str);
	void				PutStr(const char* str);
	void				PopMessageWindow(const char* msg, const char* file = 0);
	ostream&			lout() { return *pLogStream; }
	ostream&			lout(ostream& ostrm) { pLogStream = &ostrm; return *pLogStream; }
	ostream&			lout(const char* file_name);

	boolean 			HandlerSet(const char* cmd);
	boolean 			HandlerQuery(const char* cmd);
	boolean 			HandlerVerify(const char* cmd);
	boolean 			HandlerBin(int site, int bin, int serial);
	void				DoBinning(ProgramControl* program, const int array_size, const int* site, const int* serial, const int* hwbin, const int* swbin, const int* pass);
	boolean 			SetPollingTimer(long poll_interval);
	void				UserOptions(ProgramControl* program, const char* optstr = 0);
	boolean 			LoopBackTest(ProgramControl* program, int count = 0);
	void				log_ep(int id, ProgramControl* program, const char* arglist);
	void				PrintStats(ProgramControl* program, int site, int serial, int hwbin, int swbin, int pass);
	boolean 			CheckCommLink(boolean no_wait = TRUE);
	void				EnableComms(boolean enable);
	void				StatusReport(ProgramControl* program);


	IO_Transport*		Comms;
	int 				Head;
	boolean 			AutoStart;
	boolean 			DefaultEim;
	boolean 			DoRestart;
	boolean 			CommsOk;
	boolean 			LotInfoOk;
	boolean 			WaferInfoOk;
	boolean 			MultiSiteInfoOk;
	boolean 			EnableMessages;
	boolean 			PrintStatistics;
	boolean 			LogMessages;
	boolean 			LogEntryPoints;
	boolean 			InitOnReset;
	boolean 			PopErrorWindow;
	boolean 			Error;
	boolean 			HaltOnError;
	boolean 			VerifyCommandAction;
	boolean 			VerifyCommandString;
	boolean 			Polling;
	boolean 			LinkEstablished;
	boolean 			TestProgramLoaded;
	unsigned long		OperationFlags;
	double				HandlerTimeout_s;
	double				ProgCntlFailRecoveryDelay_s;
	long				PollingInterval_ms;
	long				SlowPollingInterval_ms;
	long				CheckLinkInterval_ms;
	long				BinCommsErrorInterval_ms;
	long				PostBinDelay_ms;
	int 				CommsMode;
	int 				DumpBin;
	int 				MaxBin;
	int 				ExceedBin;
	int 				ErrorCount;
	int 				ErrorCountPerTest;
	int 				MaxErrorCountPerTest;
	int 				MaxRecoveries;
	int 				LoadedSitesCount;
	int 				OccupiedSitesCount;
	int 				OccupiedSitesCountMax;
	int 				SelectedSitesCount;
	int 				MaxOccupiedSiteNum;
	int 				SiteNumOffset;
	int*				LoadedSites;
	int*				OccupiedSites;
	int*				SelectedSites;
	int*				XCoordOffsets;
	int*				YCoordOffsets;
	boolean 			EndOfWafer;
	boolean				EndOfProduct;
	long				NewWaferDelay_s;
	long				NewWaferPollInterval_ms;
	int 	 			EOWSummaryMode;
	StateEnum 			State;
	boolean 			BinningIncomplete;
	TestheadConnection* TestHeadConn;
	unsigned long		EvxStreams;
	unsigned long		EvxStreamsCritical;
	int 				PrintingSeverity;
	int 				CriticalSeverity;
	ostream* 			pLogStream;
	ofstream* 			pLogFileStream;
	ms_timer			OperationalTimer;
	ms_timer			BinningTimer;
	double				ProfileTestTime;
	double				ProfileIndexTime;
	double				ProfileAvgIndexTime;
	double				ProfileCumulIndexTime;
	double				HandlerCommsTime;
	static int			InstanceCount;
	zstr 				HostName;
	zstr				ErrorAlertCommand;
	zstr				BinMessage;
	zstr		 		StatsFormatStr;
	zstr		 		DateFormatStr;
}; // class IntfSQA

#endif // _INTFSQA_HXX_
