/*****************************************************************************************

  Module : P849_Serial.cxx
  Purpose: Implements the IEEE P849 protocol for serial communication with tester as
  	the master.

  History:
	Michael Holman 1999.05.20 - Original

	To run Sparc serial ports when not on tester start EIM proc manually:
			Ev_exec +C 5 -tester <name_sim> -foreman

*****************************************************************************************/


// use the ANSI var args, vsprintf
#ifndef __STDC__
#	define __STDC__
#endif

#include "P849_Serial.hxx"

EV_SCCS_STRINGS( SCCS_P849_Serial_CXX, "%Z% %G% %I% %M% LTX") 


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
	"?",			// pseudo-state - should never be displayed
	"?",			// pseudo-state - should never be displayed
	"?",			// pseudo-state - should never be displayed
	"?"				// pseudo-state - should never be displayed
};


// Error message strings for LogError
// introducer (prepended to error messages)
const char MSG_ERROR_INTRO[]             = "Error in P849_Serial, State=";
// message strings (trailing chars indicate required args for LogError)
const char MSG_SIM_FAIL[]                = "P849 SIMULATED FAILURE";
const char MSG_INVALID[]                 = "P849 object invalid/unconfigured";
const char MSG_ERROR_INIT_PORT[]         = "Error initializing serial port";
const char MSG_BAD_COMM_CONFIG__ssds[]   = "Bad comms config:\n\tconfig string=\"%s\", bus=%s, head=%d\n\tError cause was %s";
const char MSG_SEND_FAILED__s[]          = "Send failed: \"%s\"";
const char MSG_RECV_FAILED[]             = "Receive failed";
const char MSG_BAD_RESPONSE__ss[]        = "Bad respose: expected \"%s\", got \"%s\"";
const char MSG_UNEXPECTED_DATA[]         = "Unexpected data in receive buffer";
const char MSG_EXCEED_MAX_RETRIES[]      = "Exceeded max retries";
const char MSG_TIMEOUT_CHAR_RECV[]       = "Timeout receiving char";
const char MSG_TIMEOUT_MSG_RECV[]        = "Timeout receiving message";
const char MSG_RECV_BUF_OVRN[]           = "Receive buffer overrun";
const char MSG_EXCEED_MAX_RECOVER[]      = "Exceeded max recoveries";
const char MSG_ATTEMPT_USE_DOWN[]        = "Attempt to use while interface down";
// Error message strings for INTERNAL_ERROR
const char MSG_UNDEF_CASE[]              = "Undefined case";


// State Machine tables for the transactions
P849_Serial::StateTblRow P849_Serial::Tbl_SendAndRecv[] =
{
//	current		fatal		error		next1		next2		next3
	{ READY,	UNUSED, 	UNUSED, 	START,		UNUSED, 	UNUSED },
	{ START,	UNUSED, 	RECOVER, 	SEND_ENQ,	UNUSED, 	UNUSED },
	{ SEND_ENQ,	FAIL, 		UNUSED, 	RECV_ACK,	UNUSED, 	UNUSED },
	{ RECV_ACK,	FAIL, 		RECOVER,	SEND_MSG,	RETRY, 		RETRY  },
	{ SEND_MSG,	FAIL, 		UNUSED, 	RECV_ENQ,	UNUSED, 	UNUSED },
	{ RECV_ENQ,	FAIL, 		RECOVER, 	SEND_ACK,	UNUSED, 	UNUSED },
	{ SEND_ACK,	FAIL,	 	UNUSED, 	RECV_MSG,	UNUSED, 	UNUSED },
	{ RECV_MSG,	FAIL,	 	RECOVER, 	DONE,		UNUSED, 	UNUSED },
	{ DONE,		UNUSED, 	UNUSED, 	QUIT_GOOD,	UNUSED, 	UNUSED },

	{ RETRY,	FAIL,	 	UNUSED, 	SEND_ENQ,	UNUSED, 	UNUSED },
	{ RECOVER,	FAIL,	 	UNUSED, 	SEND_ENQ,	UNUSED, 	UNUSED },
	{ FAIL,		DOWN, 		UNUSED, 	UNUSED,		UNUSED, 	UNUSED },
	{ END,		UNUSED, 	UNUSED, 	UNUSED,		UNUSED, 	UNUSED }
};

P849_Serial::StateTblRow P849_Serial::Tbl_Send[] =
{
//	current		fatal		error		next1		next2		next3
	{ READY,	UNUSED, 	UNUSED, 	START,		UNUSED, 	UNUSED },
	{ START,	UNUSED, 	RECOVER, 	SEND_ENQ,	UNUSED, 	UNUSED },
	{ SEND_ENQ,	FAIL, 		UNUSED, 	RECV_ACK,	UNUSED, 	UNUSED },
	{ RECV_ACK,	FAIL, 		RECOVER,	SEND_MSG,	RETRY, 		RETRY  },
	{ SEND_MSG,	FAIL, 		UNUSED, 	DONE,		UNUSED, 	UNUSED },
	{ DONE,		UNUSED, 	UNUSED, 	QUIT_GOOD,	UNUSED, 	UNUSED },

	{ RETRY,	FAIL,	 	UNUSED, 	SEND_ENQ,	UNUSED, 	UNUSED },
	{ RECOVER,	FAIL,	 	UNUSED, 	SEND_ENQ,	UNUSED, 	UNUSED },
	{ FAIL,		DOWN, 		UNUSED, 	UNUSED,		UNUSED, 	UNUSED },
	{ END,		UNUSED, 	UNUSED, 	UNUSED,		UNUSED, 	UNUSED }
};

P849_Serial::StateTblRow P849_Serial::Tbl_Recv[] =
{
//	current		fatal		error		next1		next2		next3
	{ READY,	UNUSED, 	UNUSED, 	RECV_ENQ,	UNUSED, 	UNUSED },
	{ RECV_ENQ,	FAIL, 		FAIL, 		SEND_ACK,	UNUSED, 	UNUSED },
	{ SEND_ACK,	FAIL,	 	UNUSED, 	RECV_MSG,	UNUSED, 	UNUSED },
	{ RECV_MSG,	FAIL,	 	FAIL, 		QUIT_GOOD,	UNUSED, 	UNUSED },

	{ FAIL,		DOWN, 		UNUSED, 	UNUSED,		UNUSED, 	UNUSED },
	{ END,		UNUSED, 	UNUSED, 	UNUSED,		UNUSED, 	UNUSED }
};

P849_Serial::StateTblRow P849_Serial::Tbl_CheckLink[] =
{
//	current		fatal		error		next1		next2		next3
	{ READY,	UNUSED, 	UNUSED, 	SEND_ENQ,	UNUSED, 	UNUSED },
	{ SEND_ENQ,	FAIL, 		UNUSED, 	RECV_ACK,	UNUSED, 	UNUSED },
	{ RECV_ACK,	QUIT_BAD, 	QUIT_BAD,	QUIT_GOOD,	QUIT_GOOD, 	QUIT_BAD },

	{ FAIL,		DOWN, 		UNUSED, 	UNUSED,		UNUSED, 	UNUSED },
	{ END,		UNUSED, 	UNUSED, 	UNUSED,		UNUSED, 	UNUSED }
};

P849_Serial::StateTblRow P849_Serial::Tbl_CheckLinkAck[] =
{
//	current		fatal		error		next1		next2		next3
	{ READY,	UNUSED, 	UNUSED, 	SEND_ENQ,	UNUSED, 	UNUSED },
	{ SEND_ENQ,	FAIL, 		UNUSED, 	RECV_ACK,	UNUSED, 	UNUSED },
	{ RECV_ACK,	QUIT_BAD, 	QUIT_BAD,	QUIT_GOOD,	QUIT_BAD, 	QUIT_BAD },

	{ FAIL,		DOWN, 		UNUSED, 	UNUSED,		UNUSED, 	UNUSED },
	{ END,		UNUSED, 	UNUSED, 	UNUSED,		UNUSED, 	UNUSED }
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
	RecvMaxLen = RECV_BUF_SIZE-1;
	RecvLen = 0;
	RecvSleepTime = RECV_SLEEP_TIME_US;

	LogIOEnabled = FALSE;
	IOLogMode = LOGMODE_STBY;

	TransAttemptedCount = 0;
	TransCompletedCount = 0;
	TotalRetryCount = 0;
	TotalErrorCount = 0;

#ifdef DEBUG_TEST_SIM
	sim_send_fail = FALSE;
	sim_recv_fail = FALSE;
#endif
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
	ASSERT(SendStr != 0);
	ASSERT(RecvBuf != 0);
	ASSERT(RecvMaxLen > 1);
	pszSend = SendStr;
	pchRecv = RecvBuf;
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
	ASSERT(RecvBuf != 0);
	ASSERT(RecvMaxLen > 1);
	pchRecv = RecvBuf;
	pStateTable = Tbl_Recv;
	return Execute();
}



/*****************************************************************************
* *** P849_Serial::CheckLink ***
*
*  DESCRIPTION:
*	Do the ENQ/ACK sequence to check link for presence of slave.
*****************************************************************************/
boolean P849_Serial::CheckLink()
{
	pStateTable = Tbl_CheckLink;
	boolean rval = Execute();
	LogStby();
	return rval;
}


/*****************************************************************************
* *** P849_Serial::CheckLinkAck ***
*
*  DESCRIPTION:
*	Do the ENQ/ACK sequence to check link for slave with an ACK response.
*****************************************************************************/
boolean P849_Serial::CheckLinkAck()
{
	pStateTable = Tbl_CheckLinkAck;
	boolean rval = Execute();
	LogStby();
	return rval;
}



/*****************************************************************************
* *** P849_Serial::WaitLink ***
*
*  DESCRIPTION:
*	Repeat the ENQ/ACK sequence until slave ACKs/NAKs or timeout.
*****************************************************************************/
boolean P849_Serial::WaitLink(long timeout)
{
	pStateTable = Tbl_CheckLink;
	simple_timer Timeout(timeout);	// make/start timer
	while (!Timeout.done())
	{	if (Execute()) { return TRUE; }
	}
	return FALSE;
}



/*****************************************************************************
* *** P849_Serial::WaitLinkAck ***
*
*  DESCRIPTION:
*	Repeat the ENQ/ACK sequence until slave ACKs or timeout.
*****************************************************************************/
boolean P849_Serial::WaitLinkAck(long timeout)
{
	pStateTable = Tbl_CheckLinkAck;
	simple_timer Timeout(timeout);	// make/start timer
	while (!Timeout.done())
	{	if (Execute()) { return TRUE; }
	}
	return FALSE;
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
	LOGENTRY("P849_Serial::Execute");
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
		CERR << "P849 State=" << StateEnumStrings[State] << endl;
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

		// lookup current state and get the next state from the table
		for (int CycleCount = 0; ; StateTblIndex++)
		{
#			ifdef DEBUG_TEST_STATE_TBL
			CERR << "\tP849 State Tbl search->" << StateEnumStrings[pStateTable[StateTblIndex].current] << endl;
#			endif
			if (pStateTable[StateTblIndex].current == State)
			{	State = pStateTable[StateTblIndex].next[Result];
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
inline StateEnum P849_Serial::Ready()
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
inline StateEnum P849_Serial::Start()
{
	Retries = 0;
	Recoveries = 0;
	TransAttemptedCount++;
	LogTranBeg();

	char chr;	// check for stray chars in the rx buf
	if (pSerial->get_char(chr))
	{	LogError(MSG_UNEXPECTED_DATA);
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
inline StateEnum P849_Serial::SendEnq()
{
	return _Send(ENQ) ? NEXT1 : FATAL;
}



/*****************************************************************************
* *** P849_Serial::RecvAck ***
*
*  DESCRIPTION:
*	Wait for ACK in handshaking sequence.
*****************************************************************************/
inline StateEnum P849_Serial::RecvAck()
{
	char	chr;
	if (!_Recv(chr, HandshakeTimeout))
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
inline StateEnum P849_Serial::SendMsg()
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
inline StateEnum P849_Serial::RecvEnq()
{
	char	chr;
	if (!_Recv(chr, HandshakeTimeout))
	{	return FATAL;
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
inline StateEnum P849_Serial::SendAck()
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
inline StateEnum P849_Serial::RecvMsg()
{
	simple_timer 	MsgTimeout(MessageTotalTimeout);	// make/start msg timer

	// wait for STX
	char		chr;
    if (!_Recv(chr, HandshakeTimeout))
	{	return FATAL; // error is already logged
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
		if (!_Recv(chr, MessageCharTimeout))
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
inline StateEnum P849_Serial::Done()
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
*****************************************************************************/
inline StateEnum P849_Serial::Retry()
{
	TotalRetryCount++;
	if (MaxRetries >= 0 && ++Retries > MaxRetries)
	{	LogError(MSG_EXCEED_MAX_RETRIES);
		return FATAL;
	}
	LogStby();
	ms_sleep(RetryDelay);
	DBG_MSG("Attempting retry");
	return NEXT1;
}



/*****************************************************************************
* *** P849_Serial::Recover ***
*
*  DESCRIPTION:
*	Attempts to re-sync communications.
*****************************************************************************/
inline StateEnum P849_Serial::Recover()
{
	if (MaxRecoveries >= 0 && ++Recoveries > MaxRecoveries)
	{	LogError(MSG_EXCEED_MAX_RECOVER);
		return FATAL;
	}
	FlushSend();
	FlushRecv();
	LogStby();
	DBG_MSG("Attempting recovery");
	return NEXT1;
}



/*****************************************************************************
* *** P849_Serial::Fail ***
*
*  DESCRIPTION:
*	Exit function for a failed transaction. Puts the interface in "DOWN" state.
*****************************************************************************/
inline StateEnum P849_Serial::Fail()
{
	LogTranEnd();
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
#ifdef DEBUG_TEST_SIM
	if (sim_send_fail) { LogError(MSG_SIM_FAIL); return FALSE; }
#endif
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
#ifdef DEBUG_TEST_SIM
	if (sim_send_fail) { LogError(MSG_SIM_FAIL); return FALSE; }
#endif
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
boolean P849_Serial::_Recv(char& chr, long timeout)
{
#ifdef DEBUG_TEST_SIM
	if (sim_recv_fail) { LogError(MSG_SIM_FAIL); return FALSE; }
	sim_str >> chr;
#else
//	DBG_SET(chr,0);
	Timer.start(timeout);
	for (;;)
	{
		if (pSerial->get_char(chr)) { break; }
		if (Timer.done())
		{	LogError(MSG_TIMEOUT_CHAR_RECV);
			DBG_VAL(Timer.elapsed());
//			DBG_MSG(ChrToStr(chr));
			return FALSE;
		}
		us_sleep(RecvSleepTime);
	}
#endif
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
#ifdef USE_EPIF
	return eV_epif_serial::flush_from_epif(pSerial->number());
#endif
}



/*****************************************************************************
* *** P849_Serial::FlushRecv ***
*
*  DESCRIPTION:
*	Flushes (clears out) the communication receive buffer.
*****************************************************************************/
boolean P849_Serial::FlushRecv()
{	if (!IsValid())
	{	LogError(MSG_INVALID);
		return FALSE;
	}
#ifdef USE_EPIF
	return eV_epif_serial::flush_to_epif(pSerial->number());
#else
	for (char chr;;)
	{	if (!pSerial->get_char(chr)) { break; }
	}
#endif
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
	long msg_timeout = strlen(SendStr) * 33 + 1000; // allow for 300baud + 1sec
	const long chr_timeout = 1000; // 1sec

	simple_timer 	MsgTimeout(msg_timeout);

	for (; *SendStr != '\0'; SendStr++)
	{
		if (MsgTimeout.done() || !_Recv(chr, chr_timeout) || chr != *SendStr)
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
#ifdef DNT
	{ "OP",		eV_serial_op_bus   },	// Operator panel line. One per test head
	{ "PH",		eV_serial_ph_bus   },	// Prober/handler line. One per test head on EPIF boards (D50/100) only
	{ "AUX",	eV_serial_user_bus },	// Auxillary line.      One per test head on EPIF boards (D50/100) only
	{ "USER",	eV_serial_user_bus },	// "
	{ "SYS",	eV_serial_tc_bus   },	// System line.         One per system
	{ "TC", 	eV_serial_tc_bus   },	// "
	{ "CON",	eV_serial_tpa_bus  },	// Console line.        One per system on EPIF boards (D50/100) only
	{ "TPA",	eV_serial_tpa_bus  },	// "
	{ "PORTA",	eV_serial_a_bus    }, 	// Ultra port a
	{ "PORTB",	eV_serial_b_bus    }, 	// Ultra port b
	{ "PORTC",	eV_serial_c_bus    }, 	// Synchro port c
	{ "PORTD",	eV_serial_d_bus    }, 	// Synchro port d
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
*****************************************************************************/
boolean P849_Serial::ConfigComm(const char* ConfigStr, const char* BusStr, int head, void* method)
{
	const int	MAX_HEAD = 2;
	const int	DEFAULT_BAUD      = 9600;
	const int	DEFAULT_BYTEWIDTH = 8;
	const char	DEFAULT_PARITY[]  = "N";
	const float	DEFAULT_STOPBITS  = 1.0F;
	const char* ErrType = "";

	ASSERT(ConfigStr != 0);
	int 	bus, baud, byte_width, parity, stop_bits;
	boolean Ok = TRUE;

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
		default : Ok = FALSE; ErrType = "param parity"; break;
	}
	
	pToken = strtok(NULL, ",");
	float f_stop = pToken != 0 ? atof(pToken) : DEFAULT_STOPBITS;
	if      (f_stop == 1.0F) { stop_bits = eV_serial_1_stop_bit; }
	else if (f_stop == 1.5F) { stop_bits = eV_serial_15_stop_bit; }
	else if (f_stop == 2.0F) { stop_bits = eV_serial_2_stop_bit; }
	else { Ok = FALSE; ErrType = "param stop_bits"; }
	
	delete[] ParseStr;

	if (!pSerial)
	{	// search bus list for a match
		ASSERT(BusStr != NULL);
		for (int i=0; ; i++)
		{	if (strcasecmp(BusStr, Bus[i].Name) == 0) { bus = Bus[i].Id; break; }
			if (Bus[i].Name[0] == '\0') { Ok = FALSE; ErrType = "param bus"; bus = 0; break; }
		}
		// head
		if (head > MAX_HEAD || head < 1) { Ok = FALSE; ErrType = "param head"; }
	}
#ifdef DEBUG
	CERR << "P849_Serial::ConfigComm parsing status: " << (Ok ? "Ok" : "Fail") << endl
		 << "\tParsed config string \"" << ConfigStr << "\" as:\n"
		 << "\t\tbaud=" << baud << ", byte_width=" << byte_width << ", parity=" << parity << ", stop_bits=" << stop_bits << endl;
	if (!pSerial) { CERR << "\tbus:\"" << BusStr << "\"=" << bus << ", head=" << head <<  endl; }
#endif

	if (Ok)
	{
		if (!pSerial)
		{
			pSerial = new eVt_serial(bus, head, method);
			if (!pSerial->initialize())
			{	LogError(MSG_ERROR_INIT_PORT);
				delete pSerial;
				pSerial = 0;
				return FALSE;
			}
		}

		if (Ok) { Ok = pSerial->set_baud_rate(baud);		if (!Ok) { ErrType = "set_baud_rate"; } }
		if (Ok) { Ok = pSerial->set_byte_width(byte_width); if (!Ok) { ErrType = "set_byte_width"; } }
		if (Ok) { Ok = pSerial->set_parity(parity); 		if (!Ok) { ErrType = "set_parity"; } }
		if (Ok) { Ok = pSerial->set_stop_bits(stop_bits);	if (!Ok) { ErrType = "set_stop_bits"; } }
	}

	if (Ok)
	{	Configured = TRUE;
		State = READY;
	}
	else
	{	LogError(MSG_BAD_COMM_CONFIG__ssds, ConfigStr, BusStr, head, ErrType);
		State = DOWN;
	}
	return Ok;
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
	if (Error) { return; }	// avoid confusing multiple error msgs
	Error = TRUE;
	InitialErrorState = State;
	TotalErrorCount++;
	if (fmt == 0) { return; }

	int nPrinted = sprintf(ErrMsgBuf, "%s%s - ", MSG_ERROR_INTRO, StateEnumStrings[State]);

	va_list argp;
	va_start(argp, fmt);
	nPrinted += vsprintf(&ErrMsgBuf[nPrinted], fmt, argp);
	va_end(argp);

	ASSERT(nPrinted < ERROR_BUF_SIZE);
}



/*****************************************************************************
* *** P849_Serial::LogTranBeg ***
*
*  DESCRIPTION:
*	Logs start of transaction.
*****************************************************************************/
inline void P849_Serial::_LogTranBeg()
{
	IOLogMode = LOGMODE_STBY;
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
		case LOGMODE_RECV: CERR << "\"\n"; break;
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
		case LOGMODE_RECV: CERR << "\"\n"; // FALL THROUGH
		case LOGMODE_STBY: CERR << "P849 << \""; break;
		default: INTERNAL_ERROR(MSG_UNDEF_CASE);
	}
	if (length == 0) { length = strlen(str); }
	for (; length > 0 ; str++, length--)
	{	CERR << ChrToStr(*str);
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
		case LOGMODE_SEND: CERR << "\"\n"; // FALL THROUGH
		case LOGMODE_STBY: CERR << "P849 >> \""; break;
		default: INTERNAL_ERROR(MSG_UNDEF_CASE);
	}
	if (length == 0) { length = strlen(str); }
	for (; length > 0 ; str++, length--)
	{	CERR << ChrToStr(*str);
	}
	IOLogMode = LOGMODE_RECV;
}



