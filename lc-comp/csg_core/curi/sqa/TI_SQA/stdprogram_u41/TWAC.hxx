
 
/***********************************************************************
                        SCCS    INFO                                 
 
        MODULE          : TWAC.hxx                
        VERSION NO.     : 1.15
        FILE CREATED    : 11/29/12 14:31:30
        PREVIOUS DELTA  : 03/15/12 10:05:30
        SCCS FILE       : /test/dohmart/ltx_stdprogram/SCCS/s.TWAC.hxx
        copyright          Texas Instruments, Inc.
 
 ***********************************************************************/


/***********************************************************************/
/***                    TI Standard Program Template                 ***/
/***                                                                 ***/
/***                    File Name:  TWAC.hxx                         ***/
/***                                                                 ***/
/***                                                                 ***/
/***      Revision History:                                          ***/
/***        1.1     04/26/01    Release for empty TWAC               ***/
/***        1.2     05/16/01    Delete unused timeout constants      ***/
/***        1.3     05/16/01    Integrate actual code from LTX       ***/
/***        1.4     05/16/01    Correct spelling of SendAndRecv      ***/
/***        1.5     05/16/01    Add GetErrorMsg and IsValid          ***/
/***        1.6     05/16/01    Change spelling of Recv              ***/
/***        1.7     05/17/01    Add SendACK and SendNAK              ***/
/***        1.8     05/17/01    Remove booleans from TWAC call       ***/
/***        1.9     05/22/01    Move Read function into TWAC.cxx;    ***/
/***                            change timeout to 500ms              ***/
/***  dvo   1.10    05/30/01    Modify Read and Recv to return int   ***/
/***                            to allow value return for no data    ***/
/***  dvo   1.11    05/31/01    Clean up of lots of unused params to ***/
/***                            get it to compile under R10.8        ***/
/***  dvo   1.12    04/20/04    Change arg lists in _Open, LogEvent  ***/
/***  dvo   1.13    04/14/10    Add new ReadFlush to handle Linux    ***/
/***  dvo   1.14    03/15/12    Coverity - Make _Close use indirect  ***/
/***                            addressing on file descriptor just   ***/
/***                            like _Open                           ***/
/***  dvo   1.15    03/15/12    Coverity - Eliminate lout functions  ***/
/***                                                                 ***/
/***********************************************************************/

/*****************************************************************************************

  Module : TWAC.hxx
  Purpose: 

  History:
	1999.05.20 - Original

*****************************************************************************************/


#ifndef _NMPIPEIO_HXX_ 
#define _NMPIPEIO_HXX_ 

#include <sys/stropts.h>
#include "debug_goodies.hxx"
#include "event_timeout.hxx"
#include "zstr.hxx"


//EV_SCCS_STRINGS (SCCS_TWAC_HXX, "@(#) 05/16/01 1.4 TWAC.hxx LTX") 


/*****************************************************************************
* *** TWAC class ***
*
*  DESCRIPTION:
*****************************************************************************/
class TWAC
{
public:	
       typedef int StateEnum;

       enum
        {
                DOWN,
                READY
        };


        enum
	{
		THOUSAND = 1000,
		STATUS_MSG_BUF_SIZE = 1024,
		READ_BUF_ALLOC_INCR = 2048,
		NO_SYS_ERROR = -1,
		DFLT_IO_TIMEOUT_MS = 500,
		DFLT_READ_TIMEOUT_MS = 10000,
		ERROR_BUF_SIZE = 8192
	};

	// status codes
	enum
	{
		STATUS_GOOD,
		STATUS_INIT,
		STATUS_NONE,
		STATUS_NOT_OPEN,
		STATUS_ALREADY_OPEN,
		STATUS_IO_FAIL,
		STATUS_IO_TIMEOUT,
		STATUS_READ_TIMEOUT,
		STATUS_NO_DATA,
                STATUS_FUNC_FAIL,
                STATUS_NOEXIST,
                STATUS_NOT_OPEN_REMOTE,
		STATUS_END
	};

	// severity levels for LogEvent
	enum
	{
		SEV_NONE,		// default
		SEV_DEBUG,		// debugging information
		SEV_INFO,		// informational (no error)
		SEV_WARNING,	        // operations continue
		SEV_ERROR,		// operation failed (may recover)
		SEV_FATAL,		// cannot continue
		SEV_INTERNAL	        // bug
	};
				TWAC(const char* rd_name, const char* wr_name);
				//	{	TWAC();
				//		Open(rd_name, rd_create, wr_name, wr_create);
				//	}
				~TWAC();
        void                    CloseComm();
	// operational
					// read as much as is currently available up to read capacity (no waiting)
	int       		Read();
					// read (exactly | at-most) bytes_to_read bytes (no waiting)
	int     		Read(size_t bytes_to_read, boolean read_exactly = FALSE);
					// TRUE if reading exactly and not all data has been read
	boolean 		IsMore()  { return(ReadExact && (GetReadLen() < GetReadLenNeed())); }
					// wait until at least one byte is read then read as much as is available
        int     		ReadWait(long timeout_ms);
  					// read (exactly | at-most) bytes_to_read bytes.
        int     		ReadWait(size_t bytes_to_read, boolean read_exactly = FALSE, long timeout_ms=1 ); // GPIB
        int                     Recv();
        int                     SendAndRecv(const char* data); 
 	char*			GetReadData()           { return ReadBuf; }	// non const to allow buf mods
        char*                   GetRecvMsg() {return GetReadData();}
        char*                   GetErrorMsg() {return StatusMessage;}
  	size_t			GetReadLen()      const { return ReadLen; }
        size_t                  GetRecvLen() {return ReadLen; } 
        size_t			GetReadLenNeed()  const { return ReadLenNeed; } // set by a read exactly
  	size_t			GetReadCapacity() const { return ReadBufSize - 1; }
					// write a NUL terminated string
  	boolean 		Write(const char *data, size_t bytes_to_write);
        boolean                 Send(const char* data);
        void                    SendACK();
        void                    SendNACK();
        boolean 		Open()			// asserts if both names not set
   					{	return (OpenRead() && OpenWrite()) ? TRUE : FALSE;	}

	boolean 		Open(const char* rd_name,  const char* wr_name) 	// opens both pipes
					{	return (OpenRead(rd_name) && OpenWrite(wr_name)) ? TRUE : FALSE; }
	boolean 		OpenRead();		// asserts if read name not set
	boolean 		OpenRead(const char* name);
	boolean 		OpenWrite();	// asserts if write name not set
	boolean 		OpenWrite(const char* name);
        boolean                 OpenComm() {return (IsReadPipeOpen() && IsWritePipeOpen());}
        boolean                 IsValid() {return OpenComm();}
	boolean 		Close()			// closes any open (both) pipes
					{	return (CloseRead() && CloseWrite()) ? TRUE : FALSE; }
	boolean 		CloseRead();
	boolean 		CloseWrite();
	boolean 		FlushRead();
	boolean 		FlushRead(const char* name);
	boolean 		FlushWrite();

	// configuration/control
	void			ClrError()
					{	Status = STATUS_GOOD;
						Severity = SEV_NONE;
						SysErrorCode = NO_SYS_ERROR;
					}
 
	void			SetIOTimeout(long timeout_ms);		// asserts if < 0
        void                    SetMessageTotalTimeout(long timeout_msg) {SetIOTimeout(timeout_msg);}
        void			SetReadTimeout(long timeout_ms);	// asserts if < 0
        void                    SetReadCapacity(size_t size);
 	void			SetReadPipeName(const char* name);	// asserts if pipe open  
 	void			SetWritePipeName(const char* name);     // asserts if pipe open
//      void			DoCreateReadPipe(boolean create);	// asserts if pipe open  GPIB
// 	void			DoCreateWritePipe(boolean create);	// asserts if pipe open  GPIB

	// queries
	boolean 		IsError()		       	const	{ return (boolean)(ErrorCount); }
	boolean 		IsWarning()		       	const	{ return (boolean)(Severity >= SEV_WARNING); }
	int 		 	GetStatus()		       	const	{ return Status; }
        StateEnum               GetState();
	int 		 	GetSeverity()			const	{ return Severity; }
	int 		 	GetSysErrorCode()		const	{ return SysErrorCode; }	// errno
	unsigned long   	GetErrorCount() 		const	{ return ErrorCount; }
	boolean 		IsReadPipeOpen()		const	{ return ReadPipeOpen; }
	boolean 		IsWritePipeOpen()		const	{ return WritePipeOpen; }
	boolean 		AreBothPipesOpen()		const	{ return (boolean)(ReadPipeOpen && WritePipeOpen); }
	boolean			IsCreateReadPipe() 		const	{ return CreateReadPipe; }
	boolean			IsCreateWritePipe()		const	{ return CreateWritePipe; }
	int 			GetReadPipeFd()			const	{ return fdRead; }		// file descriptor
	int 			GetWritePipeFd()		const	{ return fdWrite; }		// file descriptor
	const char*		GetReadPipeName()		const	{ return ReadPipeName; }
	const char*		GetWritePipeName()		const	{ return WritePipeName; }
	const char* 	        GetStatusMessage()		const	{ return StatusMessage; }
	long			GetIOTimeout()			const	{ return IOTimeout; }	// timeout for retrying on I/O call fail
	long			GetReadTimeout()		const	{ return ReadTimeout; } // timeout waiting for data
	const char* 	        CompileDate()			const;

	// logging & misc functions
	void			SetLoggingSeverity(int sev) // log all message events with this sev or higher
					{	LoggingSeverity = sev > SEV_FATAL ? SEV_FATAL : sev; }
	int 			GetLoggingSeverity()	const	{ return LoggingSeverity; } 
	void			ResetCounts()
					{	ErrorCount = 0; }

	void	 		EnableLogIO( boolean enable = TRUE )  { LogIOEnabled = enable; }
	void	 		DisableLogIO() { EnableLogIO(FALSE); }
	boolean	 		IsEnableLogIO() { return LogIOEnabled; }
	boolean 		FlushSend();
	boolean 		FlushRecv();
        boolean                 CheckLink() { return OpenComm(); }
        boolean                 CheckLinkNoWait() { return OpenComm(); }


private:
	// functions
	boolean 		_Open(const char* name, int* fd, int oflag);
	boolean 		_Close(int* fd);
	boolean 		_Flush(int fd);
        int                     _Read(char* buf, size_t bytes_to_read);
	void			SetName(char* buf, const char* name);
	void			LogEvent(const char *text ...);
	int			SysErrCode(int code) // used with LogEvent to record errno when appropriate
					{	if (!IsError())
					           SysErrorCode = code; // record only initial errno
						return code;
					}

	// variables
	int 			Status;
	int 			Severity;
	int 			LoggingSeverity;
	int 			SysErrorCode;
	boolean 		ReadPipeOpen;
	boolean 		WritePipeOpen;
	boolean 		CreateReadPipe;
	boolean 		CreateWritePipe;
        boolean                 LogIOEnabled;
	char* 			ReadPipeName;
	char* 			WritePipeName;
	char* 			StatusMessage;
	char* 			ReadBuf;
	size_t			ReadBufSize;
	size_t			ReadLen;
	size_t			ReadLenNeed;
        size_t                  ReadCapacity;
	boolean 		ReadExact;
	long	 		IOTimeout;
	long	 		ReadTimeout;
	int 			fdRead;
	int 			fdWrite;
	unsigned long	        ErrorCount;
        unsigned long           WarningCount;

};


//boolean 		TWAC::Write(const char *data, size_t bytes_to_write);


//boolean 		TWAC::OpenRead(const char* name, boolean create)
//{	SetReadPipeName(name);  
// 	DoCreateReadPipe(create);  GPIB
//	return OpenRead();
//}

//boolean 		TWAC::OpenWrite(const char* name, boolean create)
//{	SetWritePipeName(name);    
	// DoCreateWritePipe(create);  GPIB
//	return OpenWrite();
//}


#endif	// _NMPIPEIO_HXX_
