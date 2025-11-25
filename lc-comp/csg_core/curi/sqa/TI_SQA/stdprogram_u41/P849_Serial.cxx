 
/***********************************************************************
                        SCCS    INFO                                 
 
        MODULE          : P849_Serial.cxx                
        VERSION NO.     : 1.17
        FILE CREATED    : 11/29/12 14:31:27
        PREVIOUS DELTA  : 10/04/12 14:10:47
        SCCS FILE       : /test/dohmart/ltx_stdprogram/SCCS/s.P849_Serial.cxx
        copyright          Texas Instruments, Inc.
 
 ***********************************************************************/

/***********************************************************************/
/***                    TI Standard Program Template                 ***/
/***                                                                 ***/
/***                    File Name:  P849_Serial.cxx                  ***/
/***                                                                 ***/
/***                                                                 ***/
/***      Revision History:                                          ***/
/***        1.1     04/27/00    First SCCS release of Fusion stdprog ***/
/***  dvo   1.2     04/27/00    Unique name for SCCS string var      ***/
/***  dvo   1.3     10/07/00    Last major change from LTX           ***/
/***  dvo   1.4     01/14/01    Minor changes from LTX               ***/
/***  dvo   1.5     01/16/01    Add data to some Log messages        ***/
/***  dvo   1.6     03/29/01    Initialize CheckLinkTimeout          ***/
/***  dvo   1.7     04/03/01    Fix array bracket warnings in R10.8  ***/
/***  dvo   1.8     04/04/01    Add support for VX500 ports          ***/
/***  dvo   1.9     10/04/01    Flush buffers after each open        ***/
/***  dvo   1.10    05/13/02    Add receive expect type to _recv     ***/
/***                            error log                            ***/
/***  dvo   1.11    03/29/04    Take early return out of FlushSend   ***/
/***                            FlushRecv                            ***/
/***  dvo   1.12    08/11/08    Fixes for R15.2 compile              ***/
/***  phb   1.13    03/16/12    Coverity fix initialize values for   ***/
/***                            _method and pchRecv                  ***/
/***  phb   1.14    03/20/12    Coverity init values for _head, baud,***/
/***                            FinalErrorState,IOErrorCode,parity,  ***/
/***                            InitialErrorState,bus_index,stop_bits***/
/***                            and byte_width                       ***/
/***  dvo   1.15    05/14/12    Correct logic in selection of value  ***/
/***                            of HandshakeTimeout in WaitLink and  ***/
/***                            WaitLinkAck                          ***/
/***  dvo   1.16    08/23/12    Change logic in WaitLink and         ***/
/***                            WaitLinkAck back                     ***/
/***  dvo   1.17    10/04/12    Change from ChecklinkTimeout to      ***/
/***                            MessageCharTimeout in WaitLink and   ***/
/***                            WaitLinkAck to avoid timeout errors  ***/
/***                            especially on Summit                 ***/
/***                                                                 ***/
/***********************************************************************/


/*****************************************************************************************

  Module : P849_Serial.cxx
  Purpose: Implements the IEEE P849 protocol for serial communication with tester as
  	the master.

	To run Sparc serial ports when not on tester start EIM proc manually:
			Ev_exec +C 5 -tester <name_sim> -foreman

  History:
	1999.05.20 - Michael Holman
		-Original

	1999.12.09 - MSH
		-Added configurable stream message logging.
		-Improved State Table debug code.
		-Added LOGENTRYs to all of the main entry points and removed the one in Execute.
		-Added RECOVER to Tbl_CheckLink & Tbl_CheckLinkAck. This was needed to handle
		bad data while looking for a link.
		-Added a recovery delay.
		-Made flush of receive buffer do logging.
	1999.12.10 - MSH
		-Fixed FlushRecv. If buffer had data it would only flush 1 char and then set error.
	2000.01.21 - MSH
		-Added the OpenComm/CloseComm functions. Changed ConfigComm to call OpenComm to do
		 the actual opening/configuring of the port. The parsed parameters from ConfigComm
		 are now stored as class variables so that the port can be closed and reopened w/o
		 needing to call ConfigComm again. These changes were made to support closing and
		 reopening the port as a means of error recovery if needed.
		-Changed StateEnum return values to fully qualified P849_Serial::StateEnum in
		 function declarations.
		-Added code for new eVt_serial flush functions (requires NO_FLUSH_SERIAL undefined).
		 Requires R10.4.0.SJ0126 or later for flush_write_buffer() and flush_read_buffer().
		-Added get error information from enhanced eVt_serial::error() function.
	2000.03.13 - MSH
		-The _head variable was not being set in ConfigComm.
		-Replaced the bus variable with a bus_index variable that is used to look up the
		 bus ID and name in the table. This affects ConfigComm and OpenComm.
	2000.05.22 - MSH
		-Fixed SIGSEGV bug when serial initialize fails. Was deleting serial object before
		 calling LogError which used the pointer for the error() function.
	2000.09.08 - MSH
		-Added separate CheckLinkTimeout so that less time is wasted waiting for a
		 response.
		-Added CheckLinkNoWait for an even greater improvement.
		-Changed CloseComm so that serial object is not deleted in simulation. Was clearing
		 serial simulation settings like random error percent.
		-Added port name to error message.
	2000.11.29 - MSH
		-Improved simulation (requires updated io_util.hxx).
			-Was always generating multiple receive failures in a row during handshake for
			 a single random failure since the same flag was checked for each of the
			 handshake retries. Added some macros to simplify usage for getting around this.
			-Was making the ENQ-ACK sequence part of the simulated message buffer. This 
			 made it difficult to properly simulate the handshake with errors. Now only the
			 STX/ETX framing characters are added to the message buffer and the handshake is
			 handled separately via the SIM_RECV_ACK(), SIM_RECV_ENQ etc. macros.
		-Added a separate RecvEnqTimeout. The point is to give the slave some extra time
		 to respond to a query in case its busy.
		-Added head number to I/O log and made it display port name rather than number.
		-Added and implemented use of LOGENTRY_P849 debug macro (logs head number).
		-Added head number to error intro printout.
*****************************************************************************************/


// use the ANSI var args, vsprintf
#ifndef __STDC__
#	define __STDC__
#endif

#include "P849_Serial.hxx"

#ifdef DEBUG
#	define LOGENTRY_P849(s) 	CERR << "----- P849_Serial::" << (s) << ":" << _head << " -----\n"
#else
#	define LOGENTRY_P849(s)
#endif


// This is in here to account for the fact that LTX changed an 
// argument in an error function from char* to const char*
// in R15.2. Check for releases > R15.1 and set differently. 
#if defined(EV_API_MAJOR) && defined(EV_API_MINOR)
#if (EV_API_MAJOR >= 15) && (EV_API_MINOR >= 1)
#define WS_CONST const
#endif
#else
#define WS_CONST
#endif

// this must coincide with the P849_Serial::StateEnum enum.
const char* P849_Serial::StateEnumStrings[] =
{
	"INIT",
	"READY",
	"START",
	"SEND_ENQ",
	"RECV_ACK",
	"SEND_MSG",
	"RECV_ENQ",
	"SEND_ACK",
	"RECV_MSG",
	"DONE",
	"RETRY",
	"RECOVER",
	"FAIL",
	"DOWN",
	"*QUIT_GOOD*",	// pseudo-state
	"*QUIT_BAD*",	// pseudo-state
	"*UNUSED*",		// pseudo-state
	"*END*"			// pseudo-state
};


// Error message strings for LogError
// introducer (prepended to error messages)
const char MSG_ERROR_INTRO[]             = "P849_Serial:%d: State=%s Port=%s - ";
// message strings (trailing chars indicate required args for LogError)
const char MSG_INVALID[]                 = "P849 object invalid/unconfigured";
const char MSG_OPEN_PORT_WO_CONFIG[]     = "Attempted to open unconfigured serial port";
const char MSG_BAD_COMM_CONFIG__ssds[]   = "Bad comms config:\n\tconfig string=\"%s\", bus=%s, head=%d\n\tError cause was %s";
const char MSG_ERROR_CONFIG_PORT__sdsd[] = "Error configuring port:\n\tbus=%s, head=%d\n\tError cause was %s (%d).";
const char MSG_SEND_FAILED__s[]          = "Send failed: \"%s\"";
const char MSG_RECV_FAILED[]             = "Receive failed";
const char MSG_BAD_RESPONSE__ss[]        = "Bad response: expected \"%s\", got \"%s\"";
const char MSG_UNEXPECTED_DATA[]         = "Unexpected data in receive buffer chr(\"%d\")";
const char MSG_EXCEED_MAX_RETRIES[]      = "Exceeded max retries";
const char MSG_TIMEOUT_CHAR_RECV[]       = "Timeout receiving char type %s after %d time";
const char MSG_TIMEOUT_MSG_RECV[]        = "Timeout receiving message";
const char MSG_RECV_BUF_OVRN[]           = "Receive buffer overrun";
const char MSG_EXCEED_MAX_RECOVER[]      = "Exceeded max recoveries";
const char MSG_ATTEMPT_USE_DOWN[]        = "Attempt to use while interface down";
const char MSG_FLUSH_RX_FAILURE[]        = "Failed to flush read buffer";
const char MSG_FLUSH_TX_FAILURE[]        = "Failed to flush write buffer";
// Error message strings for INTERNAL_ERROR
const char MSG_UNDEF_CASE[]              = "Undefined case";

// Misc
const long RECOVER_SLEEP_TIME_US = 10000;
const int  MAX_FLUSH_COUNT = 200;


// State Machine tables for the transactions
P849_Serial::StateTblRow P849_Serial::Tbl_SendAndRecv[] =
{

//      current         fatal           error           next1           next2           next3
    {    READY,      { UNUSED,         UNUSED,          START,          UNUSED,        UNUSED } },
    {    START,      { UNUSED,         RECOVER,         SEND_ENQ,       UNUSED,        UNUSED } },
    {    SEND_ENQ,   { FAIL,           UNUSED,          RECV_ACK,       UNUSED,        UNUSED } },
    {    RECV_ACK,   { FAIL,           RECOVER,         SEND_MSG,       RETRY,         RETRY  } },
    {    SEND_MSG,   { FAIL,           UNUSED,          RECV_ENQ,       UNUSED,        UNUSED } },
    {    RECV_ENQ,   { FAIL,           RECOVER,         SEND_ACK,       UNUSED,        UNUSED } },
    {    SEND_ACK,   { FAIL,           UNUSED,          RECV_MSG,       UNUSED,        UNUSED } },
    {    RECV_MSG,   { FAIL,           RECOVER,         DONE,           UNUSED,        UNUSED } },
    {    DONE,       { UNUSED,         UNUSED,          QUIT_GOOD,      UNUSED,        UNUSED } },

    {    RETRY,      { FAIL,           UNUSED,          SEND_ENQ,       RECV_ENQ,      UNUSED } },
    {    RECOVER,    { FAIL,           UNUSED,          SEND_ENQ,       UNUSED,        UNUSED } },
    {    FAIL,       { DOWN,           UNUSED,          UNUSED,         UNUSED,        UNUSED } },
    {    END,        { UNUSED,         UNUSED,          UNUSED,         UNUSED,        UNUSED } }
};

P849_Serial::StateTblRow P849_Serial::Tbl_Send[] =
{
//      current         fatal           error           next1           next2           next3
    {    READY,      { UNUSED,         UNUSED,          START,          UNUSED,        UNUSED } },
    {    START,      { UNUSED,         RECOVER,         SEND_ENQ,       UNUSED,        UNUSED } },
    {    SEND_ENQ,   { FAIL,           UNUSED,          RECV_ACK,       UNUSED,        UNUSED } },
    {    RECV_ACK,   { FAIL,           RECOVER,         SEND_MSG,       RETRY,         RETRY  } },
    {    SEND_MSG,   { FAIL,           UNUSED,          DONE,           UNUSED,        UNUSED } },
    {    DONE,       { UNUSED,         UNUSED,          QUIT_GOOD,      UNUSED,        UNUSED } },

    {    RETRY,      { FAIL,           UNUSED,          SEND_ENQ,       UNUSED,        UNUSED } },
    {    RECOVER,    { FAIL,           UNUSED,          SEND_ENQ,       UNUSED,        UNUSED } },
    {    FAIL,       { DOWN,           UNUSED,          UNUSED,         UNUSED,        UNUSED } },
    {    END,        { UNUSED,         UNUSED,          UNUSED,         UNUSED,        UNUSED } }
};

P849_Serial::StateTblRow P849_Serial::Tbl_Recv[] =
{
//      current         fatal           error           next1           next2           next3
    {    READY,      { UNUSED,         UNUSED,          RECV_ENQ,       UNUSED,        UNUSED } },
    {    RECV_ENQ,   { FAIL,           FAIL,            SEND_ACK,       UNUSED,        UNUSED } },
    {    SEND_ACK,   { FAIL,           UNUSED,          RECV_MSG,       UNUSED,        UNUSED } },
    {    RECV_MSG,   { FAIL,           FAIL,            QUIT_GOOD,      UNUSED,        UNUSED } },

    {    RETRY,      { FAIL,           UNUSED,          UNUSED,         RECV_ENQ,      UNUSED } },
    {    FAIL,       { DOWN,           UNUSED,          UNUSED,         UNUSED,        UNUSED } },
    {    END,        { UNUSED,         UNUSED,          UNUSED,         UNUSED,        UNUSED } }
};

P849_Serial::StateTblRow P849_Serial::Tbl_CheckLink[] =
{
//      current         fatal           error           next1           next2           next3
    {    READY,      { UNUSED,         UNUSED,          SEND_ENQ,       UNUSED,        UNUSED } },
    {    SEND_ENQ,   { FAIL,           UNUSED,          RECV_ACK,       UNUSED,        UNUSED } },
    {    RECV_ACK,   { QUIT_BAD,       RECOVER,         QUIT_GOOD,      QUIT_GOOD,     QUIT_BAD } },

    {    RECOVER,    { FAIL,           UNUSED,          SEND_ENQ,       UNUSED,        UNUSED } },
    {    FAIL,       { DOWN,           UNUSED,          UNUSED,         UNUSED,        UNUSED } },
    {    END,        { UNUSED,         UNUSED,          UNUSED,         UNUSED,        UNUSED } }
};

P849_Serial::StateTblRow P849_Serial::Tbl_CheckLinkAck[] =
{
//      current         fatal           error           next1           next2           next3
    {    READY,      { UNUSED,         UNUSED,          SEND_ENQ,       UNUSED,        UNUSED } },
    {    SEND_ENQ,   { FAIL,           UNUSED,          RECV_ACK,       UNUSED,        UNUSED } },
    {    RECV_ACK,   { QUIT_BAD,       RECOVER,         QUIT_GOOD,      QUIT_BAD,      QUIT_BAD } },

    {    RECOVER,    { FAIL,           UNUSED,          SEND_ENQ,       UNUSED,        UNUSED } },
    {    FAIL,       { DOWN,           UNUSED,          UNUSED,         UNUSED,        UNUSED } },
    {    END,        { UNUSED,         UNUSED,          UNUSED,         UNUSED,        UNUSED } }
};

P849_Serial::StateTblRow P849_Serial::Tbl_CheckLinkNoWait[] =
{
//      current         fatal           error           next1           next2           next3
    {    READY,      { UNUSED,         UNUSED,          RECV_ACK,       UNUSED,        UNUSED } },
    {    RECV_ACK,   { SEND_ENQ,       RECOVER,         QUIT_GOOD,      QUIT_GOOD,     SEND_ENQ } },
    {    SEND_ENQ,   { FAIL,           UNUSED,          QUIT_BAD,       UNUSED,        UNUSED } },

    {    RECOVER,    { FAIL,           UNUSED,          RECV_ACK,       UNUSED,        UNUSED } },
    {    FAIL,       { DOWN,           UNUSED,          UNUSED,         UNUSED,        UNUSED } },
    {    END,        { UNUSED,         UNUSED,          UNUSED,         UNUSED,        UNUSED } }
};



/*****************************************************************************
* *** P849_Serial contructor/destructor ***
*
*****************************************************************************/
P849_Serial::P849_Serial()
{
	pSerial = 0;
	State = INIT;
	pStateTable = 0;
	Configured = FALSE;
	HandshakeTimeout = DFLT_HANDSHAKE_TIMEOUT;
        CheckLinkTimeout = DFLT_CHECKLINK_TIMEOUT;
	RecvEnqTimeout = DFLT_RECV_ENQ_TIMEOUT;
	MessageCharTimeout = DFLT_MSG_CHAR_TIMEOUT;
	MessageTotalTimeout = DFLT_MSG_TOTAL_TIMEOUT;
	RetryDelay = DFLT_RETRY_DELAY;
	RetryOnHandshakeFail = FALSE;
	Retries = 0;
	MaxRetries = DFLT_MAX_RETRIES;
	Recoveries = 0;
	MaxRecoveries = DFLT_MAX_RECOVERIES;
	Error = FALSE;
	ErrMsgBuf = new char[ERROR_BUF_SIZE];
	ErrMsgBuf[0] = '\0';
	pszSend = 0;
	RecvBuf = new char[RECV_BUF_SIZE];
	RecvBuf[0] = '\0';
        pchRecv = RecvBuf;
	RecvMaxLen = RECV_BUF_SIZE-1;
	RecvLen = 0;
	RecvSleepTime = RECV_SLEEP_TIME_US;

	LogIOEnabled = FALSE;
	IOLogMode = LOGMODE_STBY;

	TransAttemptedCount = 0;
	TransCompletedCount = 0;
	TotalRetryCount = 0;
	TotalErrorCount = 0;
	lout(CERR);
        _method = 0;
        FinalErrorState = INIT;
        IOErrorCode = 0;
        InitialErrorState = INIT;
        _head = 1;
        baud = 9600;
        bus_index = 0;
        byte_width = 8;
        parity = eV_serial_no_parity;
        stop_bits = eV_serial_1_stop_bit;
}



P849_Serial::~P849_Serial()
{
	if (pSerial)   { delete pSerial; }
	if (RecvBuf)   { delete [] RecvBuf; }
	if (ErrMsgBuf) { delete [] ErrMsgBuf; }
}



/*****************************************************************************
* *** P849_Serial::SendAndRecv ***
*
*  DESCRIPTION:
*	This protocol has a fixed master initiate all communications. The slave
*	sends no unsolicited messages. This function will handle all of the
*	master-side handshaking etc for both sending a message (command) and receiving
*	the response. Get the received message with GetRecvMsg & GetRecvLen.
*****************************************************************************/
boolean P849_Serial::SendAndRecv(const char* SendStr)
{
	LOGENTRY_P849("SendAndRecv");
	ASSERT(SendStr != 0);
	ASSERT(RecvBuf != 0);
	ASSERT(RecvMaxLen > 1);
	pszSend = SendStr;
	pchRecv = RecvBuf;
	RecvLen = 0;
	pStateTable = Tbl_SendAndRecv;
	return Execute();
}



/*****************************************************************************
* *** P849_Serial::Send ***
*
*  DESCRIPTION:
*	This function will handle all of the master-side handshaking etc for
*	sending a message (command). This operation is logged as a complete
*	transaction. Use for commands that do not get a response, otherwise use
*	SendAndRecv. Don't use Send followed by Recv.
*****************************************************************************/
boolean P849_Serial::Send(const char* SendStr)
{
	LOGENTRY_P849("Send");
	ASSERT(SendStr != 0);
	pszSend = SendStr;
	pStateTable = Tbl_Send;
	return Execute();
}



/*****************************************************************************
* *** P849_Serial::Recv ***
*
*  DESCRIPTION:
*	Not sure why this function would ever be needed but here it is.
*	It is MUCH better to use SendAndRecv because it can do recovery if there
*	is a sync problem. Also this operation does not have transaction logging.
*	Any errors at all will put the interface in a DOWN state.
*	This function will handle all of the master-side handshaking etc for
*	receiving a message. Get the received message with GetRecvMsg & GetRecvLen.
*****************************************************************************/
boolean P849_Serial::Recv()
{
	LOGENTRY_P849("Recv");
	ASSERT(RecvBuf != 0);
	ASSERT(RecvMaxLen > 1);
	pchRecv = RecvBuf;
	RecvLen = 0;
	pStateTable = Tbl_Recv;
	return Execute();
}



/*****************************************************************************
* *** P849_Serial::CheckLink ***
*
*  DESCRIPTION:
*	Do the ENQ/ACK sequence to check link for presence of slave.
*	NOTE: This can tie up the process for duration of CheckLinkTimeout!!!
*****************************************************************************/
boolean P849_Serial::CheckLink()
{
	LOGENTRY_P849("CheckLink");
	pStateTable = Tbl_CheckLink;
	long SaveHandshakeTimeout = HandshakeTimeout;
	HandshakeTimeout = CheckLinkTimeout;
	boolean rval = Execute();
	HandshakeTimeout = SaveHandshakeTimeout;
	LogStby();
	return rval;
}



/*****************************************************************************
* *** P849_Serial::CheckLinkAck ***
*
*  DESCRIPTION:
*	Do the ENQ/ACK sequence to check link for slave with an ACK response.
*	NOTE: This can tie up the process for duration of CheckLinkTimeout!!!
*****************************************************************************/
boolean P849_Serial::CheckLinkAck()
{
	LOGENTRY_P849("CheckLinkAck");
	pStateTable = Tbl_CheckLinkAck;
	long SaveHandshakeTimeout = HandshakeTimeout;
	HandshakeTimeout = CheckLinkTimeout;
	boolean rval = Execute();
	HandshakeTimeout = SaveHandshakeTimeout;
	LogStby();
	return rval;
}



/*****************************************************************************
* *** P849_Serial::CheckLinkNoWait ***
*
*  DESCRIPTION:
*	Do the ENQ/ACK sequence to check link for presence of slave. This version
*	will do a RECV_ACK first with no timeout and if there is no response it
*	will do SEND_ENQ and return. Obviously, it will always fail the first time
*	so don't check the return on the first call. When a response is received
*	an ENQ will not be sent. The idea is to call at intervals when there is no
*	connection. This way the CPU time is not wasted waiting for a reply.
*****************************************************************************/
boolean P849_Serial::CheckLinkNoWait()
{
	LOGENTRY_P849("CheckLinkNoWait");
	pStateTable = Tbl_CheckLinkNoWait;
	long SaveHandshakeTimeout = HandshakeTimeout;
	HandshakeTimeout = 0;
	boolean rval = Execute();
	HandshakeTimeout = SaveHandshakeTimeout;
	LogStby();
	return rval;
}



/*****************************************************************************
* *** P849_Serial::WaitLink ***
*
*  DESCRIPTION:
*	Repeat the ENQ/ACK sequence until slave ACKs/NAKs or timeout.
*	NOTE: This can tie up the process for duration of timeout!!!
*****************************************************************************/
boolean P849_Serial::WaitLink(long timeout)
{
	LOGENTRY_P849("WaitLink");
	pStateTable = Tbl_CheckLink;
	long SaveHandshakeTimeout = HandshakeTimeout;
	HandshakeTimeout = (MessageCharTimeout < timeout) ? CheckLinkTimeout : timeout;
	simple_timer Timeout(timeout);	// make/start timer
	boolean rval = FALSE;
	while (!Timeout.done())
	{	if (Execute()) { rval = TRUE; break; }
	}
	HandshakeTimeout = SaveHandshakeTimeout;
	LogStby();
	return rval;
}



/*****************************************************************************
* *** P849_Serial::WaitLinkAck ***
*
*  DESCRIPTION:
*	Repeat the ENQ/ACK sequence until slave ACKs or timeout.
*	NOTE: This can tie up the process for duration of timeout!!!
*****************************************************************************/
boolean P849_Serial::WaitLinkAck(long timeout)
{
	LOGENTRY_P849("WaitLinkAck");
	pStateTable = Tbl_CheckLinkAck;
	long SaveHandshakeTimeout = HandshakeTimeout;
	HandshakeTimeout = (MessageCharTimeout < timeout) ? CheckLinkTimeout : timeout;
	simple_timer Timeout(timeout);	// make/start timer
	boolean rval = FALSE;
	while (!Timeout.done())
	{	if (Execute()) { rval = TRUE; break; }
	}
	HandshakeTimeout = SaveHandshakeTimeout;
	LogStby();
	return rval;
}



/*****************************************************************************
* *** P849_Serial::Execute ***
*
*  DESCRIPTION:
*	Simple state machine to run the protocol.
*	The State variable is set only by:
*		Execute		- this function
*		P849_Serial	- the constructor, which sets it to INIT
*		ConfigComm	- sets it to READY on success, DOWN if it fails
*		ClrError	- sets it to READY if not INIT
*
*	Upon exit the from Execute State should only be either READY or DOWN.
*	The READY and INIT states currently do little more than provide
*	context for error messages.
*****************************************************************************/
boolean P849_Serial::Execute()
{
	ASSERT(pStateTable != 0);
	if (!IsValid())
	{	LogError(MSG_INVALID);
		return FALSE;
	}
	if (State == DOWN)
	{	LogError(MSG_ATTEMPT_USE_DOWN);
		DBG_MSG(MSG_ATTEMPT_USE_DOWN);
		return FALSE;
	}
	ASSERT(State == READY);
	ASSERT(Error == FALSE);

	int 	StateTblIndex = 0;
	int 	Result;

	for (;;)
	{
#		ifdef DEBUG_TEST_STATE_TBL
		lout() << "P849 State=" << StateEnumStrings[State] << endl;
#		endif
		switch (State)
		{
			case READY:
				Result = Ready();
				break;
			case START:
				Result = Start();
				break;
			case SEND_ENQ:
				Result = SendEnq();
				break;
			case RECV_ACK:
				Result = RecvAck();
				break;
			case SEND_MSG:
				Result = SendMsg();
				break;
			case RECV_ENQ:
				Result = RecvEnq();
				break;
			case SEND_ACK:
				Result = SendAck();
				break;
			case RECV_MSG:
				Result = RecvMsg();
				break;
			case RETRY:
				Result = Retry();
				break;
			case RECOVER:
				Result = Recover();
				break;
			case DONE:
				Result = Done();
				break;
			case FAIL:
				Result = Fail();
				break;
				
			// these return
			case QUIT_GOOD:
				State = READY;
				Error = FALSE;	// clear it in case we have recovered from error
				// DBG_MSG("Execute: QUIT_GOOD");
				return TRUE;
			case QUIT_BAD:
				State = READY;
				Error = FALSE;	// clear it because this is not a hard failure exit
				// DBG_MSG("Execute: QUIT_BAD");
				return FALSE;
			case DOWN:
				DBG_MSG("Execute: DOWN");
				return FALSE;

			// internal error
			default:
				INTERNAL_ERROR(MSG_UNDEF_CASE);
				break;
		}

#		ifdef DEBUG_TEST_STATE_TBL
		lout() << "\tP849 State Tbl Result=" << Result << endl;
#		endif
		// lookup current state and get the next state from the table
		for (int CycleCount = 0; ; StateTblIndex++)
		{
#			ifdef DEBUG_TEST_STATE_TBL
			lout() << "\tP849 State Tbl search:" << CycleCount << "->" << StateEnumStrings[pStateTable[StateTblIndex].current] << endl;
#			endif
			if (pStateTable[StateTblIndex].current == State)
			{	State = pStateTable[StateTblIndex].next[Result];
#				ifdef DEBUG_TEST_STATE_TBL
				lout() << "\tP849 State Tbl next:" << CycleCount << "->" << StateEnumStrings[pStateTable[StateTblIndex].next[Result]] << endl;
#				endif
				ASSERT(State != UNUSED);	// chk for bad table
				StateTblIndex++;	// start next search from next row (usually a hit)
				break;
			}
			if (pStateTable[StateTblIndex].current == END)
			{	ASSERT(CycleCount == 0);	// no infinite loops (state missing from table)
				CycleCount++;
				StateTblIndex = 0;	// not found forward, so loop back to top
			}
		}
	}
}



//////////////////////////////////////////////////////////////////////////////
//	State Functions (inline since they are each only called once)
//////////////////////////////////////////////////////////////////////////////


/*****************************************************************************
* *** P849_Serial::Ready ***
*
*  DESCRIPTION:
*	Currently does very little.
*****************************************************************************/
inline P849_Serial::StateEnum P849_Serial::Ready()
{
	return NEXT1;
}



/*****************************************************************************
* *** P849_Serial::Start ***
*
*  DESCRIPTION:
*	Start transaction state of the state machine. Initializes counts and
*	does logging operations.
*****************************************************************************/
inline P849_Serial::StateEnum P849_Serial::Start()
{
	Retries = 0;
	Recoveries = 0;
	TransAttemptedCount++;
	LogTranBeg();

#	ifdef DEBUG_TEST_SIM
	return NEXT1;
#	endif
	char chr;	// check for stray chars in the rx buf
	if (pSerial->get_char(chr))
	{	
                LogError(MSG_UNEXPECTED_DATA, int(chr) );
		return ERROR;
	}
	return NEXT1;
}



/*****************************************************************************
* *** P849_Serial::SendEnq ***
*
*  DESCRIPTION:
*	Initiate ENQ/ACK handshaking sequence.
*****************************************************************************/
inline P849_Serial::StateEnum P849_Serial::SendEnq()
{
	return _Send(ENQ) ? NEXT1 : FATAL;
}



/*****************************************************************************
* *** P849_Serial::RecvAck ***
*
*  DESCRIPTION:
*	Wait for ACK in handshaking sequence.
*****************************************************************************/
inline P849_Serial::StateEnum P849_Serial::RecvAck()
{
	char	chr;
	SIM_TEMPSET_BAD_CHAR(NAK);
	SIM_RECV_ACK();
	boolean ok =_Recv(chr, HandshakeTimeout, "RecvAck");
	SIM_RESTORE_BAD_CHAR();
	if (!ok)
	{	return RetryOnHandshakeFail ? NEXT3 : FATAL;
	}
	switch (chr)
	{	case ACK: return NEXT1;
		case NAK: return NEXT2;
		default:
			LogError(MSG_BAD_RESPONSE__ss, "<ACK>/<NAK>", ChrToStr(chr));
			return ERROR;
	}
}
		


/*****************************************************************************
* *** P849_Serial::SendMsg ***
*
*  DESCRIPTION:
*	Frames and sends the message string.
*****************************************************************************/
inline P849_Serial::StateEnum P849_Serial::SendMsg()
{
	if (_Send(STX) &&  _Send(pszSend) && _Send(ETX)) { return NEXT1; }
	return FATAL;
}



/*****************************************************************************
* *** P849_Serial::RecvEnq ***
*
*  DESCRIPTION:
*	Waits for the send request from the slave.
*****************************************************************************/
inline P849_Serial::StateEnum P849_Serial::RecvEnq()
{
	char	chr;
	SIM_RECV_ENQ();
	if (!_Recv(chr, RecvEnqTimeout, "RecvEnq"))
	{	// error is already logged by _Recv
		return FATAL;
	}
	if (chr == ENQ) { return NEXT1; }
	LogError(MSG_BAD_RESPONSE__ss, "<ENQ>", ChrToStr(chr));
	return ERROR;
}



/*****************************************************************************
* *** P849_Serial::SendAck ***
*
*  DESCRIPTION:
*	Respond to slave's handshake request.
*****************************************************************************/
inline P849_Serial::StateEnum P849_Serial::SendAck()
{
	return _Send(ACK) ? NEXT1 : FATAL;
}



/*****************************************************************************
* *** P849_Serial::RecvMsg ***
*
*  DESCRIPTION:
*	Receives the STX/ETX framed message and stores it in the receive buffer.
*	The STX and ETX are not stored.
*****************************************************************************/
inline P849_Serial::StateEnum P849_Serial::RecvMsg()
{
	simple_timer 	MsgTimeout(MessageTotalTimeout);	// make/start msg timer

	// wait for STX
	char		chr;
	SIM_RECV_MSG();
    if (!_Recv(chr, HandshakeTimeout, "RecvSTX"))
	{	return FATAL; // error is already logged by _Recv
	}
	if (chr != STX)
	{	LogError(MSG_BAD_RESPONSE__ss, "<STX>", ChrToStr(chr));
		return ERROR;
	}

	// get the message
	for (RecvLen = 0; ; RecvLen++)
	{
		if (MsgTimeout.done())
		{	LogError(MSG_TIMEOUT_MSG_RECV);
			DBG_VAL(MsgTimeout.elapsed());
			return ERROR;
		}
		if (!_Recv(chr, MessageCharTimeout, "RecvMsg"))
		{	return ERROR; // error is already logged
		}
		if (chr == ETX) { break; }	// end of message (not stored in buf)
		// a message body char has been received
		if (RecvLen >= RecvMaxLen)
		{	LogError(MSG_RECV_BUF_OVRN);
			return ERROR;
		}
    	*pchRecv++ = chr;
	}
	*pchRecv = '\0';	// null terminate	
	return NEXT1;
}



/*****************************************************************************
* *** P849_Serial::Done ***
*
*  DESCRIPTION:
*	Wrap up a good transaction.
*****************************************************************************/
inline P849_Serial::StateEnum P849_Serial::Done()
{
	TransCompletedCount++;
	LogTranEnd();
	return NEXT1;
}



/*****************************************************************************
* *** P849_Serial::Retry ***
*
*  DESCRIPTION:
*	Retries transaction after a wait (NAK) signal from the slave.
*	Also retires a receive w/o handshake if called after RECV_ENQ.
*****************************************************************************/
inline P849_Serial::StateEnum P849_Serial::Retry()
{
	TotalRetryCount++;
	if (MaxRetries >= 0 && ++Retries > MaxRetries)
	{	LogError(MSG_EXCEED_MAX_RETRIES);
		return FATAL;
	}
	LogStby();
	DBG_MSG2("Attempting retry from state ", StateEnumStrings[FinalErrorState]);
	ms_sleep(RetryDelay);
	return NEXT1;
}



/*****************************************************************************
* *** P849_Serial::Recover ***
*
*  DESCRIPTION:
*	Attempts to re-sync communications.
*****************************************************************************/
inline P849_Serial::StateEnum P849_Serial::Recover()
{
	LOGENTRY_P849("Recover");
	if (MaxRecoveries >= 0 && ++Recoveries > MaxRecoveries)
	{	LogError(MSG_EXCEED_MAX_RECOVER);
		return FATAL;
	}
	us_sleep(RECOVER_SLEEP_TIME_US);
	LogStby();
	DBG_MSG("Attempting recovery");
	FlushSend();
	FlushRecv();
	return NEXT1;
}



/*****************************************************************************
* *** P849_Serial::Fail ***
*
*  DESCRIPTION:
*	Exit function for a failed transaction. Puts the interface in "DOWN" state.
*****************************************************************************/
inline P849_Serial::StateEnum P849_Serial::Fail()
{
	LogTranEnd();
	LOGENTRY_P849("Fail");
	return FATAL;
}



//////////////////////////////////////////////////////////////////////////////
//	Serial Intermediate Functions
//////////////////////////////////////////////////////////////////////////////


/*****************************************************************************
* *** P849_Serial::Send (char) ***
*
*  DESCRIPTION:
*	Sends a char. Logs send if enabled. Logs errors.
*****************************************************************************/
boolean P849_Serial::_Send(char chr)
{
	LogSend(chr);
	if (!pSerial->send_char(chr))
	{	LogError(MSG_SEND_FAILED__s, ChrToStr(chr));
		return FALSE;
	}
	return TRUE;
}



/*****************************************************************************
* *** P849_Serial::_Send (str) ***
*
*  DESCRIPTION:
*	Sends a string. Logs send if enabled. Logs errors.
*****************************************************************************/
boolean P849_Serial::_Send(const char* str)
{
	LogSend(str);
	if (!pSerial->send_msg(str))
	{	LogError(MSG_SEND_FAILED__s, str);
		return FALSE;
	}
	return TRUE;
}



/*****************************************************************************
* *** P849_Serial::_Recv (char) ***
*
*  DESCRIPTION:
*	Recives a char. Logs reception if enabled. Logs errors.
*	Currently uses polling.
*****************************************************************************/
boolean P849_Serial::_Recv(char& chr, long timeout, const char* recvfn)
{
//	DBG_SET(chr,0);
	if (timeout > 0) { Timer.start(timeout); }
	for (;;)
	{
		if (pSerial->get_char(chr)) { break; }
		if (timeout == 0) { return FALSE; } // no error if no timeout
		if (Timer.done())
		{	
                        LogError(MSG_TIMEOUT_CHAR_RECV, recvfn, timeout);
			DBG_VAL(Timer.elapsed());
			return FALSE;
		}
		// LogRecv('.'); // DEBUGGING
		us_sleep(RecvSleepTime);
	}
	LogRecv(chr);
	return TRUE;
}



/*****************************************************************************
* *** P849_Serial::FlushSend ***
*
*  DESCRIPTION:
*	Flushes (clears out) the communication send (transmit) buffer.
*****************************************************************************/
boolean P849_Serial::FlushSend()
{	if (!IsValid())
	{	LogError(MSG_INVALID);
		return FALSE;
	}
	DBG_MSG("Flushing output");
	if (pSerial->flush_write_buffer())
	{	return TRUE;
	}
	else
	{	LogError(MSG_FLUSH_RX_FAILURE);
		return FALSE;
	}
}



/*****************************************************************************
* *** P849_Serial::FlushRecv ***
*
*  DESCRIPTION:
*	Flushes (clears out) the communication receive buffer.
*****************************************************************************/
boolean P849_Serial::FlushRecv()
{
	if (!IsValid())
	{	LogError(MSG_INVALID);
		return FALSE;
	}
	DBG_MSG("Flushing input");
	// clear out the local receive buffer
	RecvLen = 0;
	pchRecv = RecvBuf;
	*pchRecv = '\0';
	// now actually flush the port's buffer
	for (int count = 0; count < MAX_FLUSH_COUNT; count++)
	{	char chr;
		if (!pSerial->get_char(chr))
		{	// make sure there is no more
			us_sleep(RECOVER_SLEEP_TIME_US);
			if (!pSerial->get_char(chr)) { return TRUE; }
		}
	}
	LogError(MSG_FLUSH_RX_FAILURE);
	if (pSerial->flush_read_buffer())
	{	return TRUE;
	}
	else
	{	LogError(MSG_FLUSH_RX_FAILURE);
		return FALSE;
	}
}



/*****************************************************************************
* *** P849_Serial::LoopBackTest ***
*
*  DESCRIPTION:
*	Sends a string a looks to see that it came back. Requires a loop-back
*	connection on the serial port.
*****************************************************************************/
boolean P849_Serial::LoopBackTest(const char* SendStr)
{
	if (!SendRaw(SendStr)) { return FALSE; }

	char chr;
	long msg_timeout = strlen(SendStr) * 33 + 1000; // MAGIC!! allow for 300baud + 1sec
	const long chr_timeout = 1000; // 1sec

	simple_timer 	MsgTimeout(msg_timeout);

	for (; *SendStr != '\0'; SendStr++)
	{
		if (MsgTimeout.done() || !_Recv(chr, chr_timeout, "LoopBack") || chr != *SendStr)
		{	FlushRecv();
			LogStby();
			return FALSE;
		}
	}
	LogStby();
	return TRUE;
}



//////////////////////////////////////////////////////////////////////////////
//	Serial Utility Functions
//////////////////////////////////////////////////////////////////////////////


struct BusDef
{
	const char*	Name;
	int 		Id;
};

BusDef Bus[] =
{
#if MM || D50 || D100 
	{ "OP",		eV_serial_op_bus   },	// Operator panel line. One per test head
	{ "PH",		eV_serial_ph_bus   },	// Prober/handler line. One per test head on EPIF boards (D50/100) only
	{ "AUX",	eV_serial_aux_bus  },	// Auxillary line.  	One per test head on EPIF boards (D50/100) only
	{ "USER",	eV_serial_aux_bus  },	// "
	{ "SYS",	eV_serial_sys_bus  },	// System line. 		One per system
	{ "TC", 	eV_serial_sys_bus  },	// "
	{ "CON",	eV_serial_con_bus  },	// Console line.		One per system on EPIF boards (D50/100) only
	{ "TPA",	eV_serial_con_bus  },	// "
#endif
#if DNT || VX250 || VX500
	{ "OP",		eV_serial_op_bus   },	// Operator panel line. One per test head
	{ "PH",		eV_serial_ph_bus   },	// Prober/handler line. One per test head
	{ "USER",	eV_serial_user_bus },	// User line.			One per test head
	{ "AUX",	eV_serial_user_bus },	// Auxillary (alias)    One per test head on EPIF boards (D50/100) only
	{ "TC", 	eV_serial_tc_bus   },	// Tester Controller	One per system
	{ "SYS",	eV_serial_tc_bus   },	// System (alias)       One per system
	{ "TPA",	eV_serial_tpa_bus  },	// TPA line 			One per system
	{ "CON",	eV_serial_tpa_bus  },	// Console line (alias) One per system on EPIF boards (D50/100) only
	{ "PORTA",	eV_serial_a_bus    }, 	// Ultra port a 		One per system
	{ "PORTB",	eV_serial_b_bus    }, 	// Ultra port b 		One per system
	{ "PORTC",	eV_serial_c_bus    }, 	// Synchro port c		One per system
	{ "PORTD",	eV_serial_d_bus    }, 	// Synchro port d		One per system
#endif
	{ "", 0 }	// end of list marker
};


/*****************************************************************************
* *** P849_Serial::ConfigComm ***
*
*  DESCRIPTION:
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
*	If there are errors parsing the strings the error message will indicate
*	which was the first offending parameter.
*****************************************************************************/
boolean P849_Serial::ConfigComm(const char* ConfigStr, const char* BusStr, int head, void* method)
{
	const int	MAX_HEAD = 2;
	const int	DEFAULT_BAUD      = 9600;
	const int	DEFAULT_BYTEWIDTH = 8;
	const char	DEFAULT_PARITY[]  = "N";
	const float	DEFAULT_STOPBITS  = 1.0F;
	const char* ErrType = "";

	ASSERT(ConfigStr != NULL);
	boolean Ok = TRUE;
	// save params in class variables for OpenComm
	_head = head;
	_method = method;

	const char* str;	// to avoid const to non-const
	char*	ParseStr = new char[strlen(ConfigStr)+1];
	strcpy(ParseStr, ConfigStr); // safe because buf alloc to strlen+1

	char*	pToken = strtok(ParseStr, ",");
	baud = pToken != 0 && *pToken != '\0' ? atoi(pToken) : DEFAULT_BAUD;

	pToken = strtok(NULL, ",");
	byte_width = pToken != 0 && *pToken != '\0' ? atoi(pToken) : DEFAULT_BYTEWIDTH;

	pToken = strtok(NULL, ",");
	str = pToken != 0 ? pToken : DEFAULT_PARITY;
	while (isspace(*str)) { str++; }	// skip white
	switch (toupper(*str))
	{
		case 'N': parity = eV_serial_no_parity;   break;
		case 'O': parity = eV_serial_odd_parity;  break;
		case 'E': parity = eV_serial_even_parity; break;
		default : ErrType = "param parity"; Ok = FALSE; break;
	}
	
	pToken = strtok(NULL, ",");
	float f_stop = pToken != 0 ? atof(pToken) : DEFAULT_STOPBITS;
	if      (f_stop == 1.0F) { stop_bits = eV_serial_1_stop_bit; }
	else if (f_stop == 1.5F) { stop_bits = eV_serial_15_stop_bit; }
	else if (f_stop == 2.0F) { stop_bits = eV_serial_2_stop_bit; }
	else { if (Ok) { ErrType = "param stop_bits"; } Ok = FALSE; }
	
	delete[] ParseStr;

	if (!pSerial)
	{	// search bus list for a match
		ASSERT(BusStr != NULL);
		for (bus_index=0; ; bus_index++)
		{	if (strcasecmp(BusStr, Bus[bus_index].Name) == 0) { break; }
			if (*Bus[bus_index].Name == '\0')
			{	if (Ok) { ErrType = "param bus"; }
				Ok = FALSE; break;
			}
		}
		// head
		if (head > MAX_HEAD || head < 1) { if (Ok) { ErrType = "param head"; } Ok = FALSE; }
	}
#ifdef DEBUG
	lout() << "P849_Serial::ConfigComm parsing status: " << (Ok ? "Ok" : "Fail") << endl
		 << "\tParsed config string \"" << ConfigStr << "\" as:\n"
		 << "\t\tbaud=" << baud << ", byte_width=" << byte_width << ", parity=" << parity << ", stop_bits=" << stop_bits << endl;
	if (!pSerial) { lout() << "\tbus:\"" << BusStr << "\"=" << Bus[bus_index].Name << ", head=" << head <<  endl; }
#endif

	if (Ok)
	{	Configured = TRUE;	// indicate that config parms were successfully parsed
		if (!OpenComm()) { return FALSE; }
		State = READY;
	}
	else
	{	LogError(MSG_BAD_COMM_CONFIG__ssds, ConfigStr, BusStr, head, ErrType);
		Configured = FALSE;
		State = DOWN;
	}
	return Ok;
}



/*****************************************************************************
* *** P849_Serial::OpenComm ***
*
*  DESCRIPTION:
*	Creates/initializes the serial port communication object. ConfigComm must
*	have been called prior to calling this function.
*****************************************************************************/
boolean P849_Serial::OpenComm()
{
	// don't do anything unless ConfigComm has been run
	if (!Configured)
	{	LogError(MSG_OPEN_PORT_WO_CONFIG);
		return FALSE;
	}

	ASSERT(Bus[bus_index].Name != NULL);

	const char* ErrType = "";
	int ErrParm = 0;

	if (!pSerial)
	{
		pSerial = new _eVt_serial(Bus[bus_index].Id, _head, _method);
		if (!pSerial->initialize())
		{	ErrType = "initialize";
			ErrParm = Bus[bus_index].Id;
			LogError(MSG_ERROR_CONFIG_PORT__sdsd, Bus[bus_index].Name, _head, ErrType, ErrParm);
			delete pSerial;
			pSerial = 0;
			State = DOWN;
			return FALSE;
		}
	}

	boolean Ok = TRUE;
	if (Ok) { Ok = pSerial->set_baud_rate(baud);		if (!Ok) { ErrType = "set_baud_rate"; 	ErrParm = baud; } }
	if (Ok) { Ok = pSerial->set_byte_width(byte_width);     if (!Ok) { ErrType = "set_byte_width";  ErrParm = byte_width; } }
	if (Ok) { Ok = pSerial->set_parity(parity); 		if (!Ok) { ErrType = "set_parity";  	ErrParm = parity; } }
	if (Ok) { Ok = pSerial->set_stop_bits(stop_bits);	if (!Ok) { ErrType = "set_stop_bits"; 	ErrParm = stop_bits; } }

	if (Ok)
	{	State = READY;
	}
	else
	{	LogError(MSG_ERROR_CONFIG_PORT__sdsd, Bus[bus_index].Name, _head, ErrType, ErrParm);
		State = DOWN;
	}
        FlushSend();
        FlushRecv();
	return Ok;
}



/*****************************************************************************
* *** P849_Serial::CloseComm ***
*
*  DESCRIPTION:
*	Closes the serial port.
*****************************************************************************/
void P849_Serial::CloseComm()
{
	if (pSerial)
	{
#		ifndef DEBUG_TEST_SIM	// don't delete if sim since it clears sim settings
			delete pSerial;
			pSerial = 0;
#		endif
		State = INIT;
	}
}



//////////////////////////////////////////////////////////////////////////////
//	Logging Functions
//////////////////////////////////////////////////////////////////////////////


/*****************************************************************************
* *** LogError ***
*
*  DESCRIPTION:
*	Logs error message; sets error flag.
*****************************************************************************/
void P849_Serial::LogError(const char * fmt, ...)
{
	LogStby();
	FinalErrorState = State;	// differs from InitialErrorState due to retries

	if (!fmt) { fmt = ""; }
	
	char Buf[ERROR_BUF_SIZE];	// local buffer
	int nPrinted = sprintf(Buf, MSG_ERROR_INTRO, _head, StateEnumStrings[State], Bus[bus_index].Name);
	// check for low level errors from serial port and add error message if so
	WS_CONST char *text = "";
	if (pSerial && pSerial->error(IOErrorCode, text, TRUE))
	{	nPrinted += sprintf(&Buf[nPrinted], "I/O:%d:%s - ", IOErrorCode, text);
	}
	DBG_VAL(IOErrorCode);
	DBG_VAL(text);
	va_list argp;
	va_start(argp, fmt);
	nPrinted += vsprintf(&Buf[nPrinted], fmt, argp);
	va_end(argp);

	ASSERT(nPrinted < ERROR_BUF_SIZE);
	
	lout() << "ERROR: " << Buf << endl;	// log message to log stream

	// ensure that only the first error goes into the class error record
	if (!Error)
	{	// avoid confusing multiple error msgs
		Error = TRUE;
		InitialErrorState = State;
		TotalErrorCount++;
		// copy the message to the class error buffer so caller can get it
		strcpy(ErrMsgBuf, Buf); // safe since both bufs are same size
	}
}



/*****************************************************************************
* *** P849_Serial::_LogTranBeg ***
*
*  DESCRIPTION:
*	Logs start of transaction.
*****************************************************************************/
inline void P849_Serial::_LogTranBeg()
{
	IOLogMode = LOGMODE_STBY;
}



/*****************************************************************************
* *** P849_Serial::LogFail ***
*
*  DESCRIPTION:
*	Logs failure of transaction.
*****************************************************************************/
void P849_Serial::_LogFail(const char* str)
{
	LogStby();
	lout() << str << endl;
}



/*****************************************************************************
* *** P849_Serial::_LogStby ***
*
*  DESCRIPTION:
*	Finishes up any quoted messages in progress.
*****************************************************************************/
void P849_Serial::_LogStby()
{
	// this switch is used to finish up quotes around any prev send/recv
	switch (IOLogMode)
	{	case LOGMODE_STBY: break;
		case LOGMODE_SEND: // intentional fallthrough
		case LOGMODE_RECV: lout() << "\"\n"; break;
		default: INTERNAL_ERROR(MSG_UNDEF_CASE);
	}
	IOLogMode = LOGMODE_STBY;
}



/*****************************************************************************
* *** P849_Serial::_LogSend (char) ***
*
*  DESCRIPTION:
*	Logs sent data.
*****************************************************************************/
void P849_Serial::_LogSend(const char* str, size_t length)
{
	// this switch is used to finish up quotes around any prev recv
	// and output the intro and opening quote for a new send
	switch (IOLogMode)
	{	case LOGMODE_SEND: break;
		case LOGMODE_RECV: lout() << "\"\n"; // FALL THROUGH
		case LOGMODE_STBY: lout() << "P849:" << Bus[bus_index].Name << ":" << _head << " <- \""; break;
		default: INTERNAL_ERROR(MSG_UNDEF_CASE);
	}
	if (length == 0) { length = strlen(str); }
	for (; length > 0 ; str++, length--)
	{	lout() << ChrToStr(*str);
	}
	IOLogMode = LOGMODE_SEND;
}



/*****************************************************************************
* *** P849_Serial::_LogRecv ***
*
*  DESCRIPTION:
*	Logs received data.
*****************************************************************************/
void P849_Serial::_LogRecv(const char* str, size_t length)
{
	// this switch is used to finish up quotes around any prev send
	// and output the intro and opening quote for a new recv
	switch (IOLogMode)
	{	case LOGMODE_RECV: break;
		case LOGMODE_SEND: lout() << "\"\n"; // FALL THROUGH
		case LOGMODE_STBY: lout() << "P849:" << Bus[bus_index].Name << ":" << _head << " -> \""; break;
		default: INTERNAL_ERROR(MSG_UNDEF_CASE);
	}
	if (length == 0) { length = strlen(str); }
	for (; length > 0 ; str++, length--)
	{	lout() << ChrToStr(*str);
	}
	IOLogMode = LOGMODE_RECV;
}



