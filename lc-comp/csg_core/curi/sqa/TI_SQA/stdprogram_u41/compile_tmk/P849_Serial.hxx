
 
/***********************************************************************
                        SCCS    INFO                                 
 
        MODULE          : P849_Serial.hxx                
        VERSION NO.     : 1.13
        FILE CREATED    : 11/29/12 14:31:27
        PREVIOUS DELTA  : 09/17/08 17:22:10
        SCCS FILE       : /test/dohmart/ltx_stdprogram/SCCS/s.P849_Serial.hxx
        copyright          Texas Instruments, Inc.
 
 ***********************************************************************/

/***********************************************************************/
/***                    TI Standard Program Template                 ***/
/***                                                                 ***/
/***                    File Name:  P849_Serial.hxx                  ***/
/***                                                                 ***/
/***                                                                 ***/
/***      Revision History:                                          ***/
/***        1.1     04/27/00    First SCCS release of Fusion stdprog ***/
/***  dvo   1.2     04/27/00    Unique name for SCCS string var      ***/
/***  dvo   1.3     07/25/00    Add define VX250 for R10.5.2         ***/
/***  dvo   1.4     10/07/00    Last major change from LTX           ***/
/***  dvo   1.5     10/07/00    Eliminate double include of std_globs***/
/***                            it is included in event_timeout      ***/
/***  dvo   1.6     10/07/00    Eliminate static char SCCS line      ***/
/***  dvo   1.7     11/15/00    Increase timeouts for handler comm   ***/
/***  dvo   1.8     01/14/01    Simulation fixes from LTX            ***/
/***  dvo   1.9     01/16/01    Remove Options.hxx                   ***/
/***  dvo   1.10    05/10/02    Change P849 timeout to 3 seconds     ***/
/***  dvo   1.11    05/13/02    Add receive expect type to _recv     ***/
/***                            error log                            ***/
/***  dvo   1.12    08/11/08    Fixes for R15.2 compile              ***/
/***  dvo   1.13    09/17/08    Add std_globs.h headers              ***/
/***                                                                 ***/
/***********************************************************************/


/*****************************************************************************************

  Module : P849_Serial.hxx
  Purpose: Implements the IEEE P849 protocol for serial communication with tester as
  	the master.

  History:
	1999.05.20 Michael Holman
		-Original
	2000.01.21 Michael Holman
		-Added OpenComm, CloseComm, GetState.
		-Made serial port params class variables.
	2000.02.19 Michael Holman
		-Added full simulation functions for serial including fixed and random
		 simulated failures.

*****************************************************************************************/


#ifndef _P849_SERIAL_HXX_ 
#define _P849_SERIAL_HXX_ 

#include "std_globs.hxx"
#include "debug_goodies.hxx"
#include "event_timeout.hxx"
#include "io_util.hxx"
#include <serial.hxx>


// Default values
const long			DFLT_HANDSHAKE_TIMEOUT = 10000;// millisecs
const long			DFLT_RECV_ENQ_TIMEOUT  = 10000;// millisecs
const long			DFLT_CHECKLINK_TIMEOUT = 50;   // millisecs
const long			DFLT_MSG_CHAR_TIMEOUT  = 3000; // millisecs
const long			DFLT_MSG_TOTAL_TIMEOUT = 5000; // millisecs
const long			DFLT_RETRY_DELAY       = 10;   // millisecs
const long			RECV_SLEEP_TIME_US     = 1000; // microsecs to sleep wait for char
const int			DFLT_MAX_RETRIES       = 3;
const int			DFLT_MAX_RECOVERIES    = 1;



/*****************************************************************************
* *** P849_Serial class ***
*
*  DESCRIPTION:
*	Implements the P849 serial protocol.
*
* Supported baud rates for DNT serial_sbus:
*		300,600,1200,2400,4800,9600,19200,38400,57600
*
*	SendAndRecv: Perform a transaction. Use GetRecvMsg & GetRecvLen afterwards.
*	Send: Perform a send-only transaction.
*	Recv: Not for general use.
*
*	CheckLink: Do the ENQ/ACK sequence to check link for presence of slave.
*
*	ConfigComm:
*	Creates/initializes the serial port communication object. Can be called
*	again after initialization to change serial settings (baud etc.) In this
*	case the BusStr, head and method arguments are ignored.
*	Accepts a configuration string of the following format:
*		"<bus>,<baud>,<bits>,<parity>,<stop>" (white-space ignored)
*		where:
*			<baud>   = baud rate (default=9600)
*			<bits>   = bits per character (default=8)
*			<parity> = parity ["N","E","O"] (default=N)
*			<stop>   = number of stop bits [1,1.5,2] (default=1)
*		Parameters may be defaulted by leaving them out of the string. In
*		that case the comma for the prameter in question must still be
*		present. Sample string: "9600,,O". Upper or lower case is OK.
*	BusStr identifies the serial bus to be used:
*		where:
*			BusStr   = ["OP","PH","AUX","USER","SYS","TC","CON","TPA",PORTA[B,C,D]] (default=PH)
*			NOTE: "AUX"="USER", "SYS"="TC", "CON"="TPA"
*
*	HandshakeTimeout is the the max wait in ms for an ACK/NAK.
*	MessageCharTimeout is the max wait in ms between characters in a message.
*	MessageTotalTimeout is the max total time in ms for a message.
*	RetryDelay is the time in us to sleep after a NAK before trying again.
*	MaxRetries is the max number of times to repeat the attempt after NAKs.
*	MaxRecoveries is the max number of times to attempt to re-sync.
*****************************************************************************/
class P849_Serial
{
public:
					P849_Serial();
					~P849_Serial();

	typedef int StateEnum;
	// state machine states
	// (NOTICE: if any states are added update the StateEnumStrings array.)
	enum
	{
		INIT,				// uninitialized
		READY,				// ready for transaction
		START,				// start of transaction
		SEND_ENQ,			// send ENQ to initiate handshake
		RECV_ACK,			// wait for slave to respond to ENQ
		SEND_MSG,			// send message
		RECV_ENQ,			// wait for handshake (ENQ) from slave
		SEND_ACK,			// acknowledge slave
		RECV_MSG,			// receive message from slave
		DONE,				// successful end of transaction
		RETRY,				// slave is not ready, wait some more
		RECOVER, 			// flush/wait etc after loss of sync
		FAIL,				// transaction failure state
		DOWN,				// unrecoverable error state
		QUIT_GOOD,			// pseudo-state - terminate state machine return TRUE
		QUIT_BAD,			// pseudo-state - terminate state machine return FALSE
		UNUSED,				// pseudo-state - unused state exit
		END					// pseudo-state - end of state table marker
	};

	// state function return codes (output columns in state table)
	enum
	{	FATAL, ERROR, NEXT1, NEXT2, NEXT3, NUM_STATETBL_OUTS
	};

	// ASCII control characters
	enum
	{
		NUL = '\x00',
		STX = '\x02',
		ETX = '\x03',
		ENQ = '\x05',
		ACK = '\x06',
		NAK = '\x15'
	};

	// general
	enum
	{
		RECV_BUF_SIZE	= 4096,
		ERROR_BUF_SIZE	= 1024
	};

	struct StateTblRow
	{
		StateEnum 	current;
		StateEnum 	next[NUM_STATETBL_OUTS];
	};

	// main use functions
	boolean 		SendAndRecv(const char* SendStr);
	boolean 		Send(const char* SendStr);	// for commands w/o a response
	boolean 		Recv(); // Use SendAndRecv
	char*			GetRecvMsg() { return RecvBuf; }	// non const to allow buf mods
	size_t			GetRecvLen()    const { return RecvLen; }
	size_t			GetRecvBufLen() const { return RecvMaxLen; }
	const char*		GetSendMsg()    const { return pszSend; }	// last message sent
	boolean 		IsValid()       const { return Configured && pSerial; }
	boolean 		IsError()       const { return Error; }
	const char* 	GetErrorMsg()   const { return Error ? ErrMsgBuf : ""; }
	int 		 	GetIOErrorCode()const { return Error ? IOErrorCode : 0; }
	void			ClrError() { Error = FALSE; State = (State != INIT) ? READY : INIT; }

	// functions to check if the slave is there/ready
	boolean 		CheckLink(); 		// check for slave presense (ACK or NAK)
	boolean 		CheckLinkAck(); 	// check for slave ACK
	boolean 		CheckLinkNoWait(); 	// check for slave presense (ACK or NAK)
	// functions for diagnostics/testing
	boolean 		SendRaw(const char* SendStr) { return _Send(SendStr); }
	boolean 		LoopBackTest(const char* SendStr);
	// repeat the ENQ/ACK sequence until slave ACKs/NAKs or timeout.
	boolean			WaitLink(long timeout);
	// repeat the ENQ/ACK sequence until slave ACKs or timeout.
	boolean			WaitLinkAck(long timeout);

	StateEnum	 	GetState()    const { return State; }
	// These are only valid after error (Initial=state when error 1st occurs, Final=last state after retries)
	StateEnum	 	GetInitialErrorState()    const { return InitialErrorState; }
	StateEnum	 	GetFinalErrorState()      const { return FinalErrorState; }
	const char*	 	GetInitialErrorStateStr() const { return StateEnumStrings[InitialErrorState]; }
	const char*	 	GetFinalErrorStateStr()   const { return StateEnumStrings[FinalErrorState]; }

	// configuration functions
	boolean			OpenComm();
	void			CloseComm();
	boolean 		ConfigComm(const char * ConfigStr, const char* BusStr = "PH", int head = 1, void* method = 0);
	void 			SetHandshakeTimeout(long tms)     { HandshakeTimeout = tms; }	// in ms
	void 			SetRecvEnqTimeout(long tms)       { RecvEnqTimeout = tms; }     // in ms
	void 			SetCheckLinkTimeout(long tms)     { CheckLinkTimeout = tms; }	// in ms
	void 			SetMessageCharTimeout(long tms)   { MessageCharTimeout = tms; }	// in ms
	void 			SetMessageTotalTimeout(long tms)  { MessageTotalTimeout = tms; }// in ms
	void 			SetRetryDelay(long tms)           { RetryDelay = tms; }			// in ms
	void 			SetMaxRetries(int count)          { MaxRetries = count; }
	void 			SetMaxRecoveries(int count)       { MaxRecoveries = count; }
	void			SetRecvSleepTime(long us)         { RecvSleepTime = us; }
	void 			DoRetryOnHandshakeFail(boolean b) { RetryOnHandshakeFail = b; }

	long 			GetHandshakeTimeout()     const { return HandshakeTimeout; }	// in ms
	long 			GetRecvEnqTimeout()       const { return HandshakeTimeout; }	// in ms
	long 			GetCheckLinkTimeout()     const { return CheckLinkTimeout; }	// in ms
	long 			GetMessageCharTimeout()   const { return MessageCharTimeout; }	// in ms
	long 			GetMessageTotalTimeout()  const { return MessageTotalTimeout; }	// in ms
	long		 	GetRetryDelay()           const { return RetryDelay; }			// in ms
	int 			GetMaxRetries()           const { return MaxRetries; }
	int 			GetMaxRecoveries()        const { return MaxRecoveries; }
	long			GetRecvSleepTime()        const { return RecvSleepTime; }
	boolean 		IsRetryOnHandshakeFail()  const { return RetryOnHandshakeFail; }

	// logging & misc functions
	_eVt_serial* 	GetSerial() { ASSERT(pSerial != NULL); return pSerial; }
	int 			GetNumber() { return (pSerial ? pSerial->number() : -1 ); }
	unsigned long	GetTransAttemptedCount()  const { return TransAttemptedCount; }
	unsigned long	GetTransCompletedCount()  const { return TransCompletedCount; }
	unsigned long	GetTotalRetryCount()      const { return TotalRetryCount; }
	unsigned long	GetTotalErrorCount()      const { return TotalErrorCount; }
	void			ResetCounts()
					{	TransAttemptedCount = 0;
						TransCompletedCount = 0;
						TotalRetryCount = 0;
						TotalErrorCount = 0;
					}

	void	 		EnableLogIO(boolean enable = TRUE)  { LogIOEnabled = enable; }
	void	 		DisableLogIO() { EnableLogIO(FALSE); }
	boolean	 		IsEnableLogIO() { return LogIOEnabled; }
	boolean 		FlushSend();
	boolean 		FlushRecv();
	void			lout(ostream& ostrm) { plout = &ostrm; } // sets the log stream

private:
	// state machine functions
	boolean 			Execute();
	inline StateEnum	Ready();
	inline StateEnum	Start();
	inline StateEnum	SendEnq();
	inline StateEnum	RecvAck();
	inline StateEnum	SendMsg();
	inline StateEnum	RecvEnq();
	inline StateEnum	SendAck();
	inline StateEnum	RecvMsg();
	inline StateEnum	Done();
	inline StateEnum	Retry();
	inline StateEnum	Recover();
	inline StateEnum	Fail();

	// other functions
	boolean 			_Send(char chr);
	boolean 			_Send(const char* str);
	boolean 			_Recv(char& chr, long timeout, const char* recvfn);
	ostream&			lout() { return *plout; }

	// state tables
	static StateTblRow 	Tbl_SendAndRecv[];
	static StateTblRow 	Tbl_Send[];
	static StateTblRow 	Tbl_Recv[];
	static StateTblRow 	Tbl_CheckLink[];
	static StateTblRow 	Tbl_CheckLinkAck[];
	static StateTblRow 	Tbl_CheckLinkNoWait[];

	// operational vars
	_eVt_serial		*pSerial;
	StateTblRow 	*pStateTable;
	StateEnum		State, InitialErrorState, FinalErrorState;
	boolean 		Configured;
	long 			HandshakeTimeout;		// in ms
	long 			RecvEnqTimeout;			// in ms
	long 			CheckLinkTimeout;		// in ms
	long 			MessageCharTimeout;		// in ms
	long 			MessageTotalTimeout;	// in ms
	long 			RetryDelay;				// in ms
	boolean 		RetryOnHandshakeFail;
	simple_timer 	Timer;
	int 			Retries, MaxRetries;
	int 			Recoveries, MaxRecoveries;
	boolean 		Error;
	int 	 		IOErrorCode;
	char			*ErrMsgBuf;
	const char		*pszSend;
	char			*RecvBuf, *pchRecv;
	size_t			RecvLen, RecvMaxLen;
	long			RecvSleepTime;
	static const char* StateEnumStrings[];
	// serial params
	int 			_head, bus_index, baud, byte_width, parity, stop_bits;
	void*			_method;

	// logging vars
	enum			IOLogModeEnum { LOGMODE_STBY, LOGMODE_SEND, LOGMODE_RECV };
	boolean 		LogIOEnabled;
	IOLogModeEnum 	IOLogMode;
	ostream*		plout;
	unsigned long	TransAttemptedCount;
	unsigned long	TransCompletedCount;
	unsigned long	TotalRetryCount;
	unsigned long	TotalErrorCount;

	// logging functions
	void			LogError(const char* fmt, ...);
	// these inlines avoid function call overhead when logging is off
	void			LogStby()	      { if (LogIOEnabled) { _LogStby(); } }
	void			LogTranBeg()      { if (LogIOEnabled) { _LogTranBeg(); } }
	void			LogTranEnd()      { if (LogIOEnabled) { _LogStby(); } }
	void 			LogSend(char chr) { if (LogIOEnabled) { _LogSend(ChrToStr(chr)); } }
	void 			LogRecv(char chr) { if (LogIOEnabled) { _LogRecv(ChrToStr(chr)); } }
	void 			LogSend(const char* str, size_t length = 0)
					{	if (LogIOEnabled) { _LogSend(str, length); }
					}
	void 			LogRecv(const char* str, size_t length = 0)
					{	if (LogIOEnabled) { _LogRecv(str, length); }
					}
	void			LogFail(const char* str)
					{	if (LogIOEnabled) { _LogFail(str); }
					}
	// these actually do the work
	void 			_LogSend(const char* str, size_t length = 0);
	void 			_LogRecv(const char* str, size_t length = 0);
	void			_LogTranBeg();
	void			_LogTranEnd();		
	void 			_LogStby();
	void			_LogFail(const char* str);

#ifdef DEBUG_TEST_SIM
// SIM_RECV_ACK checks if a recv char has already been set by the application
//#define SIM_RECV_ACK()	if (GetSerial()->sim_get_read_len() == 0 || \
//                            GetSerial()->sim_get_read_chr() == NUL) { SimSetRecvAck(); } else
#define SIM_RECV_ACK()	SimSetRecvAck()
#define SIM_RECV_NAK()	SimSetRecvNak()
#define SIM_RECV_ENQ()	SimSetRecvChr(ENQ)
#define SIM_RECV_MSG()	SimSetRecvMsgForReal()
#define SIM_RECV_CHR(c) SimSetRecvChr((c))
// use next two within a function i.e. to set NAK as the bad char for random bad reads
#define SIM_TEMPSET_BAD_CHAR(c)    char save_bad_c = GetSerial()->sim_get_bad_char(); GetSerial()->sim_set_bad_char((c))
#define SIM_RESTORE_BAD_CHAR()     GetSerial()->sim_set_bad_char(save_bad_c)

public:
	//	For module testing. Puts the handshake/framing chars in a sim buffer that is read by Recv.
	//	These are pure simulation functions.
	// SimSetRecvMsg only stores it, SimSetRecvMsgForReal actually sets it in the serial object
	void			SimSetRecvMsg(const char* s)
					{	SimReadStrSave = s;
					}
	const char*		SimGetRecvMsg() 		   { return SimReadStrSave.str(); }
	void			SimSetRecvChr(char c)      { GetSerial()->sim_set_read_chr(c); }
	void			SimSetRecvAck()            { SimSetRecvChr(ACK); }
	void			SimSetRecvNak()            { SimSetRecvChr(NAK); }
	void			SimSetSendFail(int count)  { GetSerial()->sim_set_write_fail(count); }	// next count sends fail
	void			SimSetRecvFail(int count)  { GetSerial()->sim_set_read_fail(count); }	// next count recvs fail
	void			SimSetRandFailPct(float pct) { GetSerial()->sim_set_rand_fail_percent(pct); }
	void			SimSetRandTimeoutPct(float pct)
					{	GetSerial()->sim_set_rand_timeout_percent(pct);
					}
	void			SimSetRandBadCharPct(float pct) { GetSerial()->sim_set_rand_bad_char_percent(pct); }
	void			SimSetRandTimeoutDelayMin(long ms)	// millisecs
					{	GetSerial()->sim_set_rand_timeout_delay_min(ms);
					}
	void			SimSetRandTimeoutDelayMax(long ms)	// millisecs
					{	GetSerial()->sim_set_rand_timeout_delay_max(ms);
					}
	void			SimSetRecvDelay(long us)			// microsecs
					{	GetSerial()->sim_set_read_delay(us);
					}
	void			SimForceRecvTimeout(boolean f)
					{	if (f)
						{	GetSerial()->sim_set_read_delay(MessageCharTimeout*1000L*1.2L); // MAGIC!!
							GetSerial()->sim_clr_read_str();
						}
						else
						{	GetSerial()->sim_set_read_delay(1000L);
						}
					}
private:
	void			SimSetRecvMsgForReal()
					{	GetSerial()->sim_get_read_str().reset() << STX << SimGetRecvMsg() << ETX;
					}
	zstr			SimReadStrSave;
#else
#define SIM_RECV_ACK()
#define SIM_RECV_NAK()
#define SIM_RECV_ENQ()
#define SIM_RECV_MSG()
#define SIM_RECV_CHR(c)
#define SIM_TEMPSET_BAD_CHAR(c)
#define SIM_RESTORE_BAD_CHAR()
#endif	// DEBUG_TEST_SIM
};


#endif	// _P849_SERIAL_HXX_


