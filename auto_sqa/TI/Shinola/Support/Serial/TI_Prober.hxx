//******************************************************************************
//
//  Module : TI_Prober.hxx
//  Purpose: Header file for TI_Prober
//
// NOTE: DO NOT MODIFY THIS FILE.  THIS FILE IS MACHINE GENERATED AND WILL BE
//       AUTOMATICALLY RECREATED.  ANY CHANGES MADE WILL BE LOST.
//
//******************************************************************************

#if !defined(_TI_PROBER_HXX_)
#define _TI_PROBER_HXX_

// IMPORT LIBRARIES ************************************************************

#include <ExtIntfMid.hxx>
#include "zstr.hxx"
#include "cfg_profile.hxx"
#include "io_util.hxx"
#include "P849_Serial.hxx"

// CONSTANT DECLARATION ********************************************************

#if !defined(__DATE__)
#define __DATE__ "NoDate"
#endif

#if !defined(__TIME__)
#define __TIME__ "NoTime"
#endif

// CLASS DECLARATION ***********************************************************

class TI_Prober : public evm_BaseExtIntfMethod
{
public: 
	// The following functions are to be coded by the ExternalInterface programmer.
	virtual void ExtIntfInit( ProgramControl *program, const int head );
	virtual void ExtIntfInput( ProgramControl *program, int head, int hwid, int event );
	virtual void ExtIntfExit( ProgramControl *program, boolean last );
	virtual void StartTest( ProgramControl *program, const char *text_msg );
	virtual void EndOfTest( ProgramControl *program,const int array_size,const int site[],const int serial[],const int hwbin[],const int swbin[],const int pass[]);
	virtual void Resetting( ProgramControl *program,const char *text_msg );
	virtual void EndOfReset( ProgramControl *program,const char *text_msg );
	virtual void ChangeState( ProgramControl *program,EVX_PROGRAM_STATE state,const char *text_msg );
	virtual void LoadTestProg( ProgramControl *program, const char *text_msg );
	virtual void EndLoadTestProg( ProgramControl *program,const char *text_msg );
	virtual void SaveTestProg( ProgramControl *program,const char *text_msg );
	virtual void EndSaveTestProg( ProgramControl *program,const char *text_msg );
	virtual void DeletingTestProg( ProgramControl *program, const char *text_msg );
	virtual void EndDeleteTestProg( ProgramControl *program, const char *text_msg );
	virtual void ExtIntfSendCommand( ProgramControl *program, const ExtIntfPort port_type, const int address, const char *commandData, const int responseNeeded, const int fid );
	virtual void ExtIntfGetData( ProgramControl *program, const ExtIntfPort port_type, const int address, char *commandData, const int fid );
	virtual void ErrorReport( ProgramControl *program, boolean response, char *error_msg, int num_of_buttons, char *button_labels, WORD destination );
	virtual void EvxioMessage( ProgramControl *program, boolean responseNeeded, boolean responseAquired, char *evxio_msg, DSP_HDR *rpl, SOCK_IPC *sipc );
	void		 init_local_member_data();
	void		 free_local_member_data();

	// The following functions are coded by the MethodTool in the mid file.
	TI_Prober( void );
	~TI_Prober( void ) { free_local_member_data(); }
	virtual void  DebugDump( FILE* the_file = stderr, int the_indent = 0 );

	// The following functions are initially coded by the MethodTool in the cxx file.
	static const char* CompileDate( void );

	// The following are non-standard application specific functions etc.
	void				ClrError() { Error = FALSE; }
	boolean 			IsError() const { return Error; }

// Message text codes (must coincide with TI_Prober::Text array)
enum MsgCode
{
	// system messages
	SYS_NONE,
	SYS_QUOTE__s,
	SYS_HEX__X,
	SYS_EXPECT_ACTUAL__ss,
	SYS_EXPECT_ACTUAL__dd,
	SYS_MIN_ACTUAL__dd,
	SYS_MAX_ACTUAL__dd,
	SYS_MIN_MAX_ACTUAL__ddd,
	SYS_ERR_CODE__d,
	SYS_CMD_RESULT__ss,
	SYS_CMD_RESULT__sd,
	SYS_INVALID_SITE__d,
	SYS_END,
	// informational messages
	INF_INTRO,
	INF_ICS_HELP,
	INF_END,
	// warning messages
	WRN_INTRO,
	WRN_WMC_NOT_READY,
	WRN_END,
	// error messages
	ERR_INTRO,
	ERR_SERIAL_CONFIG,
	ERR_P849_INVALID,
	ERR_BAD_PARALLEL_TIMING,
	ERR_PROG_START,
	ERR_PROG_RESTART,
	ERR_SERIAL_COMMS,
	ERR_PARSING_MSG,
	ERR_WMC_TRANSACT,
	ERR_WMC_DATA_NOT_AVAIL,
	ERR_WMC_BIN,
	ERR_WMC_MISSING_HS_EDGE,
	ERR_TOO_MANY_SITES,
	ERR_NO_SITES,
	ERR_EVXA_FAIL,
	ERR_GPIB_INIT,
	ERR_GPIB_BAD_SRQ,
	ERR_ICS_OLD_REV,
	ERR_ICS_NO_DATA,
	ERR_ICS_BAD_CFG,
	ERR_ICS_ERROR,
	ERR_END
};

private:
	enum { HALT, RETEST, RETRY, 
	       MAX_LISTEN_LEN = 80, DEFAULT_BUF_SIZE = 256 };

	OpVarStruct*		LookupOpVar(ProgramControl *program, const char* name);
	void				DoInit(ProgramControl *program, int head = 0);
	void				InitParallel(int head);
	boolean 			ParallelBin(ProgramControl *program, const int array_size, const int site[], const int hwbin[]);
	boolean 			NewLot(ProgramControl *program);
	boolean 			NewWafer(ProgramControl *program);
	boolean 			NewTest(ProgramControl *program);
	boolean 			GetMultiSiteInfo(ProgramControl *program);
	boolean 			EVXA_LogError(ProgramControl *program, EVXAStatus status, const char* context);
	inline boolean 		EVXA_LogError(ProgramControl *program, const char* context);
	void				LogError(MsgCode code, const char * fmt = 0, ...);

	static const char*	Text[];

	eVt_gpib_log*		gpib_port;
	P849_Serial 		P849;
	event_timeout		HndShkTimer;
	boolean 			Started;
	boolean 			DoRestart;
	boolean 			ResetInProgress;
	boolean 			CommsOk;
	boolean 			MultiSiteInfoOk;
	boolean 			LogEnabled;
	boolean 			InitOnReset;
	boolean 			Error;
	char*				ErrMsgBuf;
	MsgCode 			FinalErrorCode;
	MsgCode 			InitialErrorCode;
	int 				TotalErrorCount;
	int 				LoadedSitesCount;
	int 				OccupiedSitesCount;
	int 				MaxOccupiedSiteNum;
	int*				LoadedSites;
	int*				OccupiedSites;
	int*				SelectedSites;
	int*				XCoordOffsets;
	int*				YCoordOffsets;
	int 				EndOfWafer;
	int 				EndOfProduct;
	long				NewWaferDelay;
	int 				NewWaferMaxRetries;
	eVt_time			GPIBTimeout;
	long				ParHsTimeout;
	int 				ParHsMaxRetries;
	int 				ParHsFailAction;
	int 				ParHsMaxRetryAction;
	int 				ParSiteOffset;
	boolean 			ParNegLogic;
	long				TdBin;
	long				TdEos;
	long				TdMEos;
	long				TpwBin;
	long				TpwEos;
	int 				ParHsEdge;
#ifdef DEBUG_TEST_SIM
	int 				SimCount, SimX, SimY;
#endif
}; // class TI_Prober */

#endif // _TI_PROBER_HXX_
