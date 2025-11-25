
 
/***********************************************************************
                        SCCS    INFO                                 
 
        MODULE          : TWAC.cxx                
        VERSION NO.     : 1.28
        FILE CREATED    : 11/29/12 14:31:30
        PREVIOUS DELTA  : 03/16/12 06:56:04
        SCCS FILE       : /test/dohmart/ltx_stdprogram/SCCS/s.TWAC.cxx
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
/***        1.2     05/16/01    Integrate actual code from LTX       ***/
/***        1.3     05/16/01    Change spelling of SendAndRecv       ***/
/***        1.4     05/16/01    Change spelling of Recv              ***/
/***        1.5     05/17/01    Added SendACK and SendNAK            ***/
/***        1.6     05/17/01    Remove booleans from TWAC call       ***/
/***        1.7     05/17/01    Fix a timeout problem                ***/
/***        1.8     05/18/01    Fixed ACK/NACK                       ***/
/***        1.9     05/18/01    Take NULL out of SendACK/NACK        ***/
/***        1.10    05/22/01    Add timeout capability to ReadWait   ***/
/***        1.11    05/23/01    Open pipes NDELAY for nonblock reads ***/
/***  dvo   1.12    05/30/01    Modify Read and Recv to return int   ***/
/***                            to allow value return for no data    ***/
/***  dvo   1.13    05/30/01    Modify ReadWait to rtn 2 if no data  ***/
/***  dvo   1.14    05/31/01    Clean up of lots of unused params to ***/
/***                            get it to compile under R10.8        ***/
/***  dvo   1.15    05/31/01    Correct Read to return 2 for no data ***/
/***  dvo   1.16    05/31/01    More fixes to Read return            ***/
/***  msh   1.17    02/19/04    Use stdarg instead of varargs; Put   ***/
/***                            StateEnum in the class               ***/
/***  dvo   1.18    03/20/04    Significant cleanup; Eliminated the  ***/
/***                            redundant code in OpenWrite and      ***/
/***                            OpenRead overloaded routines; Got all***/
/***                            the file IO mode values right; Make  ***/
/***                            LogEvent write to cerr for now       ***/
/***  dvo   1.19    02/24/06    Remove no bytes ready return of 2 on ***/
/***                            initial read                         ***/
/***  dvo   1.20    03/03/06    Fix exit from ReadWait loop          ***/
/***  dvo   1.21    02/26/08    Finish LogEvent code                 ***/
/***  dvo   1.22    03/14/08    Remove "inline" statements           ***/
/***  dvo   1.23    09/17/08    Add stdlib.h and errno.h headers     ***/
/***  dvo   1.24    03/16/09    Add rollover support for log files   ***/
/***  dvo   1.25    04/14/10    Add new ReadFlush to handle Linux    ***/
/***  dvo   1.26    03/15/12    Coverity - Make _Close use indirect  ***/
/***                            addressing on file descriptor just   ***/
/***                            like _Open                           ***/
/***  dvo   1.27    03/15/12    Coverity - Fix SetName               ***/
/***  phb   1.28    03/16/12    Coverity - Fix In FlushRead changed  ***/
/***                            buffer[20] to buffer[2048] to fix    ***/
/***                            overrun static                       ***/
/***                                                                 ***/
/***********************************************************************/




//******************************************************************************
//
//  Module : TWAC.cxx
//  Purpose: Source file for named pipe I/O class
//
//******************************************************************************

// IMPORT LIBRARIES ************************************************************

#include "TWAC.hxx"
#include "TIFileIO.hxx"
#include <fcntl.h>          //GPIB
#include <sys/stat.h>      // GPIB
#include <stdarg.h> 	// var args
#include <unistd.h>
#include <errno.h>
#include <stdlib.h>

const char STR_MODULE_NM[]              = "TWAC";
const char STR_REV_NUM[]                = "1.00";
const char STR_REV_DATE[]               = "2000.03.01";

const char MSG_NOT_OPEN__s[]            = "Pipe not open for %s";
const char MSG_UNIXFUNC_FAIL__ssd[]     = "Failure in UNIX function %s(); context=\"%s\"; errno=%d";
const char MSG_IO_FAIL__ssd[]           = "Failure trying to %s pipe \"%s\"; errno=%d";
const char MSG_IO_TIMEOUT__ssd[]        = "I/O function timeout during %s of pipe \"%s\"; errno=%d";
const char MSG_TIMEOUT[]                = "Timeout waiting to %s pipe \"%s\"";
const char MSG_EOF__s[]                 = "EOF reading pipe \"%s\"";
const char MSG_REQ_ZERO__ss[]           = "Request to %s zero bytes on \"%s\"";
const char MSG_ACTION__sss[]            = "Action: %s %s pipe \"%s\"";
const char MSG_INIT__sss[]              = "Initializing %s Rev.%s %s";
const char MSG_TERM__s[]                = "%s terminating";
const char MSG_CLOSE_REM_LINK__s[]      = "Remote file link \"%s\" lost during close";
const char MSG_ALREADY__ss[]            = "Pipe \"%s\" is already %s";
const char MSG_EAGAIN[]                 = "EAGAIN";

const char STR_DEBUG_INTRO[]            = "DEBUG";
const char STR_INFO_INTRO[]             = "Notice";
const char STR_WARNING_INTRO[]          = "Warning";
const char STR_ERROR_INTRO[]            = "ERROR";
const char STR_FATAL_INTRO[]            = "FATAL ERROR";
const char STR_INTERNAL_INTRO[]         = "INTERNAL FATAL ERROR";

const char STR_OPEN[]                   = "open";
const char STR_OPEN_EXIST[]             = "open existing (does not exist):";
const char STR_OPEN_WRITE[]             = "open for write (remote not open for read):";
const char STR_CLOSE[]                  = "close";
const char STR_READ[]                   = "read";
const char STR_WRITE[]                  = "write";
const char STR_IOCTL[]                  = "ioctl";
const char STR_FLUSH[]                  = "flush";

// macros for LogEvent calls            Line      Severity      Status Code              Text,...
#define ERR_UNIXFUNC_FAIL__ssd        __LINE__, SEV_ERROR,    STATUS_FUNC_FAIL,          MSG_UNIXFUNC_FAIL__ssd
#define ERR_IO_FAIL__ssd              __LINE__, SEV_ERROR,    STATUS_IO_FAIL,            MSG_IO_FAIL__ssd
#define ERR_NOT_OPEN_READ             __LINE__, SEV_ERROR,    STATUS_NOT_OPEN,           MSG_NOT_OPEN__s, STR_READ
#define ERR_NOT_OPEN_WRITE            __LINE__, SEV_ERROR,    STATUS_NOT_OPEN,           MSG_NOT_OPEN__s, STR_WRITE
#define ERR_OPEN_FAIL__sd             __LINE__, SEV_ERROR,    STATUS_IO_FAIL,            MSG_IO_FAIL__ssd, STR_OPEN
#define ERR_CLOSE_FAIL__sd            __LINE__, SEV_ERROR,    STATUS_IO_FAIL,            MSG_IO_FAIL__ssd, STR_CLOSE
#define ERR_READ_FAIL__sd             __LINE__, SEV_ERROR,    STATUS_IO_FAIL,            MSG_IO_FAIL__ssd, STR_READ
#define ERR_WRITE_FAIL__sd            __LINE__, SEV_ERROR,    STATUS_IO_FAIL,            MSG_IO_FAIL__ssd, STR_WRITE
#define ERR_IOCTL_FAIL__sd            __LINE__, SEV_ERROR,    STATUS_IO_FAIL,            MSG_IO_FAIL__ssd, STR_IOCTL
#define ERR_FLUSH_FAIL__sd            __LINE__, SEV_ERROR,    STATUS_IO_FAIL,            MSG_IO_FAIL__ssd, STR_FLUSH
#define ERR_OPEN_EXIST_FAIL__sd       __LINE__, SEV_ERROR,    STATUS_NOEXIST,            MSG_IO_FAIL__ssd, STR_OPEN_EXIST
#define ERR_OPEN_WRITE_FAIL__sd       __LINE__, SEV_ERROR,    STATUS_NOT_OPEN_REMOTE,    MSG_IO_FAIL__ssd, STR_OPEN_WRITE
#define ERR_IO_TIMEOUT_OPEN__sd       __LINE__, SEV_ERROR,    STATUS_IO_TIMEOUT,         MSG_IO_TIMEOUT__ssd, STR_OPEN
#define ERR_IO_TIMEOUT_CLOSE__s       __LINE__, SEV_ERROR,    STATUS_IO_TIMEOUT,         MSG_IO_TIMEOUT__ssd, STR_CLOSE
#define ERR_IO_TIMEOUT_READ__sd       __LINE__, SEV_ERROR,    STATUS_IO_TIMEOUT,         MSG_IO_TIMEOUT__ssd, STR_READ
#define ERR_IO_TIMEOUT_WRITE__s       __LINE__, SEV_ERROR,    STATUS_IO_TIMEOUT,         MSG_IO_TIMEOUT__ssd, STR_WRITE
#define ERR_IO_TIMEOUT_FLUSH__s       __LINE__, SEV_ERROR,    STATUS_IO_TIMEOUT,         MSG_IO_TIMEOUT__ssd, STR_FLUSH
   
#define WRN_READ_TIMEOUT__s           __LINE__, SEV_WARNING,  STATUS_READ_TIMEOUT,       MSG_TIMEOUT, STR_READ
#define WRN_OPEN_FAIL__sd             __LINE__, SEV_WARNING,  STATUS_IO_FAIL,            MSG_IO_FAIL__ssd, STR_OPEN
#define WRN_CLOSE_REM_LINK_LOST__s    __LINE__, SEV_WARNING,  STATUS_IO_FAIL,            MSG_CLOSE_REM_LINK__s
#define WRN_ALREADY_OPEN__s           __LINE__, SEV_WARNING,  STATUS_ALREADY_OPEN,       MSG_ALREADY__ss, STR_OPEN

#define INF_READ_NO_DATA__s           __LINE__, SEV_INFO,     STATUS_NO_DATA,            MSG_EOF__s
#define INF_READ_REQ_ZERO__s          __LINE__, SEV_INFO,     STATUS_NO_DATA,            MSG_REQ_ZERO__ss, STR_READ
#define INF_WRITE_REQ_ZERO__s         __LINE__, SEV_INFO,     STATUS_NO_DATA,            MSG_REQ_ZERO__ss, STR_WRITE
#define INF_EAGAIN                    __LINE__, SEV_INFO,     STATUS_NONE,               MSG_EAGAIN
#define INF_OPEN_READ__s              __LINE__, SEV_INFO,     STATUS_NONE,               MSG_ACTION__sss, STR_OPEN, STR_READ
#define INF_OPEN_WRITE__s             __LINE__, SEV_INFO,     STATUS_NONE,               MSG_ACTION__sss, STR_OPEN, STR_WRITE
#define INF_CLOSE_READ__s             __LINE__, SEV_INFO,     STATUS_NONE,               MSG_ACTION__sss, STR_CLOSE, STR_READ
#define INF_CLOSE_WRITE__s            __LINE__, SEV_INFO,     STATUS_NONE,               MSG_ACTION__sss, STR_CLOSE, STR_WRITE
#define INF_FLUSH_READ__s             __LINE__, SEV_INFO,     STATUS_NONE,               MSG_ACTION__sss, STR_FLUSH, STR_READ
#define INF_FLUSH_WRITE__s            __LINE__, SEV_INFO,     STATUS_NONE,               MSG_ACTION__sss, STR_FLUSH, STR_WRITE

#define DBG_INIT                      __LINE__, SEV_DEBUG,    STATUS_INIT,               MSG_INIT__sss, STR_MODULE_NM, STR_REV_NUM, STR_REV_DATE
#define DBG_TERM                      __LINE__, SEV_DEBUG,    STATUS_NONE,               MSG_TERM__s, STR_MODULE_NM

#define TWAC_ACK                      0x06
#define TWAC_NACK                     0x15
#define TWAC_CR                       0x0D
#define TWAC_NUL                      0x00

/*****************************************************************************
* *** TWAC constructor/destructor ***
****************************************************************************/


/*****************************************************************************/
TWAC::TWAC(const char* rd_name, const char* wr_name)
{
        Status                  = STATUS_INIT;
        Severity                = SEV_NONE;
#ifdef DEBUG
        LoggingSeverity = SEV_DEBUG;
#else
        LoggingSeverity = SEV_WARNING;
#endif
        SysErrorCode    = NO_SYS_ERROR;
        ReadPipeOpen    = FALSE;
        WritePipeOpen   = FALSE;
        CreateReadPipe  = FALSE;
        CreateWritePipe = FALSE;
        ReadPipeName    = 0;
        WritePipeName   = 0;
        StatusMessage   = new char[STATUS_MSG_BUF_SIZE];
        ReadBuf         = new char[READ_BUF_ALLOC_INCR];
        ReadBufSize     = READ_BUF_ALLOC_INCR;
        ReadLen         = 0;
        ReadLenNeed     = 0;
        ReadExact       = FALSE;
        IOTimeout       = DFLT_IO_TIMEOUT_MS;
        ReadTimeout     = DFLT_READ_TIMEOUT_MS;
        fdRead          = -1;
        fdWrite         = -1;
        //lout(CERR);
        ErrorCount      = 0;
	WarningCount    = 0;
        //LogEvent(DBG_INIT);

	//        SIM_INIT();

        Open(rd_name, wr_name);

}

TWAC::~TWAC()
{
        delete[] StatusMessage;
        delete[] ReadBuf;
        CloseRead();
        CloseWrite();
        
        //LogEvent(DBG_TERM);
}




void TWAC::SendACK()
{
                     char ack[10];
                     ack[0]=TWAC_ACK;
		     ack[1]=TWAC_CR;
                     write (fdWrite, ack, 2);
                   
}

void TWAC::SendNACK()
{
                     char nack[10];
                     nack[0]=TWAC_NACK;
		     nack[1]=TWAC_CR;
                     write (fdWrite, nack, 2);
                   
}



/*****************************************************************************
* *** TWAC::SetReadCapacity ***
*
* DESCRIPTION:
*       Non-destructively grows the read buffer. Never shrinks the buffer.
*       Rounds up to the nearest allocation block size. Specifying a size of 0
*       will allocate a buffer of size MSG_BUF_ALLOC_INCR.
*****************************************************************************/
void TWAC::SetReadCapacity(size_t size)
{
        if (size > GetReadCapacity())   // only grow; never shrink the buffer
        {
                DBG_MSG("Resizing read buffer");
                ReadCapacity = (size / READ_BUF_ALLOC_INCR + 1) * READ_BUF_ALLOC_INCR;
                char *pbuf = new char[ReadCapacity];
                if (ReadLen != 0)
                {       ASSERT(ReadLen < ReadCapacity);
                        memcpy(pbuf, ReadBuf, ReadLen);
                }
                if (ReadBuf) { delete[] ReadBuf; }
                ReadBuf = pbuf;
                ReadBuf[ReadLen] = '\0';
        }
}



/*****************************************************************************
* *** TWAC::Read ***
*
* DESCRIPTION:
*       Reads the named pipe. Returns TRUE if no error, FALSE otherwise.
*       Data is retrieved via GetReadData() and GetReadLen().
*       Reads only as much as is currently available in the pipe.
*       If following a Read(int, boolean = TRUE) i.e. read_exactly, and
*       less than the requested number of bytes are available to be read then
*       IsMore() will return TRUE and another Read(no args) should be done.
*       GetReadLen() returns the total number of bytes read starting with the
*       last Read(bytes_to_read, TRUE) or just the number read by Read() if
*       it is not following a Read(bytes_to_read, TRUE).
*****************************************************************************/
int TWAC::Read()
{
        if (IsError())
        {       ReadExact = FALSE;
                return 0;
        }
        if (!IsReadPipeOpen())
	  {       //LogEvent(ERR_NOT_OPEN_READ);
                ReadExact = FALSE;
                return 0;
        }

        if (!ReadExact)
        {       *ReadBuf = '\0';
                ReadLen = 0;
        }

        ssize_t nbytes = _Read(ReadBuf, ReadExact ? (ReadLenNeed - ReadLen) : GetReadCapacity());
        if (nbytes < 0)
        {       if (errno == EAGAIN)
                {       nbytes = 0;
		//LogEvent(INF_EAGAIN);
                }
                else { return 0; }  // error already logged by _Read()
        }
        else if (nbytes == 0)
        {    
                return 2;
        }

        if (ReadExact)
        {       ReadLen += static_cast<size_t>(nbytes); // add length rather than set it
                if (ReadLen == ReadLenNeed)
                {       ReadExact = FALSE;
                }
        }
        else
        {       ReadLen = static_cast<size_t>(nbytes);
        }
        ReadBuf[ReadLen] = '\0';       // null terminate so its nice for ASCII strings
        
        return 1;
}



/*****************************************************************************
* *** TWAC::Read ***
*
* DESCRIPTION:
*       Reads the named pipe. Returns 0 on error, 1 if there is data, 2
*       if the read returns with no data (no data on pipe). 
*       Data is retrieved via GetReadData() and GetReadLen().
*       If read_exactly is true then read exactly bytes_to_read bytes.
*       If less than the requested number are read and read_exactly is TRUE then
*       IsMore() will return TRUE and another Read(no args) should be done.
*       GetReadLen() returns the total number of bytes read starting with the
*       last Read(bytes_to_read, TRUE) or just the number read by Read() if
*       it is not following a Read(bytes_to_read, TRUE).
*****************************************************************************/
int TWAC::Read(size_t bytes_to_read, boolean read_exactly)
{
        if (bytes_to_read == 0)
	  {       //LogEvent(INF_READ_REQ_ZERO__s, ReadPipeName);
                ReadExact = FALSE;
                return 1;
        }
        if (read_exactly)
        {       *ReadBuf = '\0';
                ReadLen = 0;
                ReadLenNeed = bytes_to_read;
                ReadExact = TRUE;
        }
        SetReadCapacity(bytes_to_read); // auto size the buffer

        return Read();
}



/*****************************************************************************
* *** TWAC::ReadWait ***
*
* DESCRIPTION:
*       Reads the named pipe. Returns 0 on error, 1 for data, and 2 if read
*       returns with no data (no data on pipe). 
*       Data is retrieved via GetReadData() and GetReadLen().
*       Wait until at least one byte is available then read as much as is available.
*****************************************************************************/
int TWAC::ReadWait(long timeout_ms)
{
        return ReadWait(GetReadCapacity(), FALSE, timeout_ms);
}



/*****************************************************************************
* *** TWAC::ReadWait ***
*
* DESCRIPTION:
*       Reads the named pipe. Returns 0 on error, 1 for data, and 2 if read
*       returns with no data (no data on pipe). 
*       Data is retrieved via GetReadData() and GetReadLen().
*       If read_exactly is true then read exactly bytes_to_read bytes (doesn't
*       return until all are read or a timeout occurs). If read_exactly is FALSE
*       it does not return until at least one byte is read.
*****************************************************************************/
int TWAC::ReadWait(size_t bytes_to_read, boolean read_exactly, long timeout_ms)
{
        int sel_val;
        *ReadBuf = '\0';
        ReadLen = 0;
        ReadLenNeed = bytes_to_read;    // only for completeness in case user does GetReadLenNeed()

        if (IsError()) { return 0; }
        if (!IsReadPipeOpen())
	  {       //LogEvent(ERR_NOT_OPEN_READ);
                return 0;
        }

        if (bytes_to_read == 0)
	  {       //LogEvent(INF_READ_REQ_ZERO__s, ReadPipeName);
                return 1;
        }
        SetReadCapacity(bytes_to_read); // auto size the buffer
        
        // try a read to see if any data is ready
        ssize_t nbytes = _Read(ReadBuf, bytes_to_read);
        if (nbytes < 0)
        {       if (errno == EAGAIN) { nbytes = 0; }
                else { return 0; }
        }

        ReadLen = static_cast<size_t>(nbytes);

        boolean Ok = 1;
        if (ReadLen < (read_exactly ? bytes_to_read : 1))
        {
                // convert millisecs to timeval struct for select
                struct timeval  tv;
                ldiv_t rslt = ldiv(timeout_ms, THOUSAND);       // ms to s
                tv.tv_sec = rslt.quot;
                tv.tv_usec = rslt.rem * THOUSAND;                       // ms to us
                //DBG_VAL(tv.tv_sec); // Commented out debug output
                //DBG_VAL(tv.tv_usec); // Commented out debug output

                // set up event pipe monitoring & wait for data
                fd_set readfds;
                FD_ZERO(&readfds);
                FD_SET(fdRead, &readfds);

                for (;;)
                {       // don't care about writefds and exceptfds
                        // DBG_MSG3("Waiting for ", timeout_ms, " ms");
                        sel_val = select(fdRead+1, &readfds, NULL, NULL, (timeout_ms >= 0 ? &tv : NULL));
                        if (sel_val == -1 )
                        {       if (errno == EINTR) { continue; }
                                //LogEvent(ERR_UNIXFUNC_FAIL__ssd, "select", ReadPipeName, SysErrCode(errno));
                                Ok = 0;
                                break;
                        }

                        // check if there is data to read or a timeout
                        if ( sel_val > 0 )
                        {       // something was written into the pipe
                                nbytes = _Read(ReadBuf+ReadLen, bytes_to_read - ReadLen);
                                if (nbytes < 0)
                                {       if (errno == EAGAIN)
                                        {       DBG_MSG("EAGAIN after select");
                                                continue;       // no data (should not normally happen after select)
                                        }
                                        Ok = 0;
                                        break;
                                }
                                ReadLen += static_cast<size_t>(nbytes);
                                if (ReadLen >= (read_exactly ? bytes_to_read : 1)) { break; }
                        }
                        if ( sel_val == 0 )
                        {       // timeout
                                //LogEvent(WRN_READ_TIMEOUT__s, ReadPipeName);
                                Ok = 2;
                                break;
                        }
                }       // for
        }       // if ReadLen

        ReadBuf[ReadLen] = '\0';       // null terminate so its nice for ASCII strings
        if (ReadLen == 0)
	  {       //LogEvent(INF_READ_NO_DATA__s, ReadPipeName);
        }
        return Ok;
}



/*****************************************************************************
* *** TWAC::_Read ***
*
* DESCRIPTION:
*       Reads the named pipe. A signal handling cover for Unix read.
*****************************************************************************/
int TWAC::_Read(char* buf, size_t bytes_to_read)
{
        ASSERT(buf != NULL);
        ms_timer Timeout(IOTimeout);    // start I/O timeout
        for (;;)
        {       ssize_t nbytes = read(fdRead, buf, bytes_to_read);
                if (nbytes >= 0)
                {       return nbytes;
                }
                if (errno == EINTR) // signal?
                {       // retry loop timed out?
                        if (Timeout.done())
			  {       //LogEvent(ERR_IO_TIMEOUT_READ__sd, WritePipeName, SysErrCode(errno));
                                DBG_VAL(Timeout.elapsed());
                                return nbytes;
                        }
                        continue;
                }
                else if (errno == EAGAIN)
                {       return nbytes;
                }
                //LogEvent(ERR_READ_FAIL__sd, ReadPipeName, SysErrCode(errno));
                return nbytes;
        }
}



/*****************************************************************************
* *** TWAC::Write ***
*
* DESCRIPTION:
*       Writes the named pipe. Returns false if an error occurs.
*       The pipe should have O_NONBLOCK but not O_NDELAY set. This will cause write
*       to return -1 with errno set to EAGAIN if it is unable to write all of the
*       data in one go.
*****************************************************************************/
boolean TWAC::Write(const char *data, size_t bytes_to_write)
{
        ASSERT(data != NULL);
        if (IsError()) { return FALSE; }
        if (!IsWritePipeOpen())
	  {       //LogEvent(ERR_NOT_OPEN_WRITE);
                return FALSE;
        }

        if (bytes_to_write == 0)
	  {       //LogEvent(INF_WRITE_REQ_ZERO__s, WritePipeName);
                return TRUE;
        }

        ssize_t ntoput = static_cast<ssize_t>(bytes_to_write);
        ms_timer Timeout(IOTimeout);    // start I/O timeout
        while (ntoput != 0)
        {
                ssize_t nbytes = write(fdWrite, data, ntoput);
                if (nbytes < 0)
                {       if (errno == EINTR || errno == EAGAIN) { continue; }
		//LogEvent(ERR_WRITE_FAIL__sd, WritePipeName, SysErrCode(errno));
                        return FALSE;
                }
                ntoput -= nbytes;
//              Data += nbytes;
                // retry loop timed out? (ntoput check allows for last moment completion)
                if (Timeout.done() && ntoput != 0)      // note short circuit eval
		  {       //LogEvent(ERR_IO_TIMEOUT_WRITE__s, WritePipeName, SysErrCode(errno));
                        DBG_VAL(Timeout.elapsed());
                        return FALSE;
                }
        }
        return TRUE;
}



/*****************************************************************************
* *** TWAC::OpenRead ***
*
* DESCRIPTION:
*       - Opens the input pipe.
*****************************************************************************/
boolean TWAC::OpenRead()
{       
        ASSERT(ReadPipeName != 0);
        return OpenRead(ReadPipeName);
}


/*****************************************************************************
* *** TWAC::OpenRead ***
*
* DESCRIPTION:
*       - Opens the input pipe.
*****************************************************************************/
boolean TWAC::OpenRead(const char* name)
{

        if (ReadPipeOpen)
	{
                return TRUE;
        }
        int oflag = O_RDONLY | O_NDELAY ;  
        ReadPipeOpen = _Open(name, &fdRead, oflag);
        return ReadPipeOpen;
}



/*****************************************************************************
* *** TWAC::OpenWrite ***
*
* DESCRIPTION:
*       - Opens the output pipe.
*****************************************************************************/
boolean TWAC::OpenWrite()
{
        ASSERT(WritePipeName != 0);
        return OpenWrite(WritePipeName);
}


/*****************************************************************************
* *** TWAC::OpenWrite ***
*
* DESCRIPTION:
*       - Opens the output pipe.
*****************************************************************************/
boolean TWAC::OpenWrite(const char* name)
{

        if (WritePipeOpen)
	{
                return TRUE;
        }
        int oflag = O_WRONLY | O_NDELAY; 
        WritePipeOpen = _Open(name, &fdWrite, oflag);
        return WritePipeOpen;
}




/*****************************************************************************
* *** TWAC::_Open ***
*
* DESCRIPTION:
*       - Opens a pipe and does error logging.
*****************************************************************************/
boolean TWAC::_Open(const char* name, int* fd, int oflag)
{
       int local_fd = -1;
       ms_timer Timeout(IOTimeout);    // start I/O timeout - IOTimeout
       while ( local_fd < 1)
       {
           local_fd = open(name, oflag);
           if (local_fd == -1)
	     {
                if (errno == EINTR)
                {       if (!Timeout.done()) { continue; }
		//LogEvent(ERR_IO_TIMEOUT_OPEN__sd, name, SysErrCode(errno));
                        DBG_VAL(Timeout.elapsed());
                }
                else if (errno == ENOENT)
                {       // file does not yet exist & we don't create
		  //LogEvent(ERR_OPEN_EXIST_FAIL__sd, name, SysErrCode(errno));
                }
                else if (errno == ENXIO && (oflag & O_WRONLY))
                {       // file may exist but other end not open for reading
		  //LogEvent(ERR_OPEN_WRITE_FAIL__sd, name, SysErrCode(errno));
                }
                else
		  {       //LogEvent(ERR_OPEN_FAIL__sd, name, SysErrCode(errno));
                }
                return FALSE;
	      }
       }
       *fd = local_fd;  // only modify arg param on success
       return TRUE;
}



/*****************************************************************************
* *** TWAC::CloseRead ***
*
* DESCRIPTION:
*       - Closes the input pipe.
*****************************************************************************/
boolean TWAC::CloseRead()
{
        if (!ReadPipeOpen) { return TRUE; }
        //LogEvent(INF_CLOSE_READ__s, ReadPipeName);
        ReadPipeOpen = FALSE;
        return _Close(&fdRead);
}



/*****************************************************************************
* *** TWAC::CloseWrite ***
*
* DESCRIPTION:
*       - Closes the output pipe.
*****************************************************************************/
boolean TWAC::CloseWrite()
{
        if (!WritePipeOpen) { return TRUE; }
        //LogEvent(INF_CLOSE_WRITE__s, WritePipeName);
        WritePipeOpen = FALSE;
        return _Close(&fdWrite);
}



/*****************************************************************************
* *** TWAC::_Close ***
*
* DESCRIPTION:
*       - Closes the specified pipe. The name arg is for logging only.
*****************************************************************************/
boolean TWAC::_Close(int* fd)
{
        ms_timer Timeout(IOTimeout);    // start I/O timeout
        while (close(*fd) == -1)
        {
                if (errno == EINTR)
                {       if (!Timeout.done()) { continue; }
		//LogEvent(ERR_IO_TIMEOUT_CLOSE__s, name, SysErrCode(errno));
                        DBG_VAL(Timeout.elapsed());
                }
                else if (errno == ENOLINK)      // remote link lost
		  {       //LogEvent(WRN_CLOSE_REM_LINK_LOST__s, name);
                        break;
                }
                //LogEvent(ERR_CLOSE_FAIL__sd, name, SysErrCode(errno));
                return FALSE;
        }
        return TRUE;
}

/*****************************************************************************
* *** TWAC::FlushRead ***
*
* DESCRIPTION:
*       Flushes the pipe's buffers.
*       Close followed by Open will flush the pipe content
*****************************************************************************/
boolean TWAC::FlushRead(const char * name)
{
  //LogEvent(INF_FLUSH_READ__s, ReadPipeName);
  size_t bytes_to_read = 2047;
  ssize_t nbytes = 1;
  char buffer[2048];
  char* buf = buffer;
  while(nbytes > 0)
 {
   nbytes = _Read(buf, bytes_to_read);
   if (nbytes > 0)
   {
      printf("FLUSH stale pipe data. #bytes=%d data= %s\n", nbytes, buf);
   }
   else if (nbytes < 0 && errno != 11)
   {
      printf ("FlushRead ERROR %d\n", errno);
   }
 }
  boolean CloseOK = CloseRead();
  ms_sleep(10);
  return (OpenRead(name) && CloseOK);
}



/*****************************************************************************
* *** TWAC::FlushRead ***
*
* DESCRIPTION:
*       Flushes the pipe's buffers.
*****************************************************************************/
boolean TWAC::FlushRead()
{
  //LogEvent(INF_FLUSH_READ__s, ReadPipeName);
        *ReadBuf = '\0';
        ReadLen = 0;
        return _Flush(fdRead);
}



/*****************************************************************************
* *** TWAC::FlushWrite ***
*
* DESCRIPTION:
*       Flushes the pipe's buffers.
*****************************************************************************/
boolean TWAC::FlushWrite()
{
  //LogEvent(INF_FLUSH_WRITE__s, WritePipeName);
        return _Flush(fdWrite);
}



/*****************************************************************************
* *** TWAC::_Flush ***
*
* DESCRIPTION:
*       Flushes the pipe's buffers. The name arg is for logging only.
*****************************************************************************/
boolean TWAC::_Flush(int fd)
{
        ms_timer Timeout(IOTimeout);    // start I/O timeout
        while (ioctl(fd, I_FLUSH, FLUSHRW) == -1)
        {
                if (errno == EINTR)
                {       if (!Timeout.done()) { continue; }
		//LogEvent(ERR_IO_TIMEOUT_FLUSH__s, name, SysErrCode(errno));
                        DBG_VAL(Timeout.elapsed());
                }
                else
		  {       //LogEvent(ERR_FLUSH_FAIL__sd, name, SysErrCode(errno));
                }
                return FALSE;
        }
        return TRUE;
}



/*****************************************************************************
* *** TWAC::SetName ***
*
* DESCRIPTION:
*       Allocates buffer and copies in the name. Arg buf must be a pointer and
*       not a static array.
*****************************************************************************/
void TWAC::SetName(char* bufOld, const char* name)
{
        ASSERT(name != 0);
         if (bufOld) 
              delete[] bufOld; 
         char* buf = new char[strlen(name)+1];     //  
         strcpy(buf, name);      // safe due to right sized allocation
         bufOld = buf;
}

void TWAC::SetReadPipeName(const char* name)
 {       ASSERT(!ReadPipeOpen);
         SetName(ReadPipeName, name);
 }

void TWAC::SetWritePipeName(const char* name)
{       ASSERT(!WritePipeOpen);
         SetName(WritePipeName, name);
}



/*****************************************************************************
* *** TWAC::SetReadTimeout ***
*
* DESCRIPTION:
*       Sets the timeout for read operations. This timeout sets the maximum time
*       to wait for a response.
*****************************************************************************/
void TWAC::SetReadTimeout(long timeout_ms)
{
        ASSERT(timeout_ms >= 0);
        ReadTimeout = timeout_ms;
}



/*****************************************************************************
* *** TWAC::SetIOTimeout ***
*
* DESCRIPTION:
*       Sets the I/O timeout for read and write operations. This timeout is not
*       for setting the maximum time to wait for a TW response, but rather it is
*       to set the maximum time allowed before quitting the retry loops for read
*       and write operations. These operations can be interrupted and must be
*       retried in that case (EINTR return code). They can also encounter problems
*       that return an EAGAIN. This timeout limits how long the loops will keep
*       trying the read or write.
*****************************************************************************/
void TWAC::SetIOTimeout(long timeout_ms)
{
        ASSERT(timeout_ms >= 0);
        IOTimeout = timeout_ms;
}



/*****************************************************************************
* *** TWAC::LogEvent ***
*
* DESCRIPTION:
* Logs error or informational events.
*****************************************************************************/
void TWAC::LogEvent(const char *format, ...)
{
        const int MAXHOSTNAMELEN = 256;
        const char* intro = "";

        zstr MsgBuf(ERROR_BUF_SIZE);
        char DateTime[DATETIME_BUF_SIZE];
        char hostname[MAXHOSTNAMELEN];
        gethostname(hostname, MAXHOSTNAMELEN);
        BuildDateTimeString(time(0), DateTime);
        MsgBuf  << DateTime << " TWAC ";
        va_list argp;
        va_start(argp, format);
        vsprintf(MsgBuf.tail(), format, argp);
        va_end(argp);
        MsgBuf.adjust();
        char outfilestr[MAX_PATH];
        BuildFileNameString(outfilestr, TWACErrorLogFile, hostname, 1);
        WriteTIFile(outfilestr, "a", MsgBuf, ROLLOVER);
}



//------------------------------------------------------------------------------
// const char* TWAC::CompileDate()
// {
//    return( __DATE__ " " __TIME__ );
// }

// int main(int argc, char ** argv) 
// {

//   const char * dcdr_in  = "/tmp/tester_in";
//   const char * dcdr_ut = "/tmp/tester_in";
//   const char * twac_in  = "/tmp/actp_in";
//   const char * twac_out = "/tmp/actp_out";
//   const char * dcdr_tst = "This is a test of the Testware decoder pipe.\n";
//   const char * twac_tst = "This is a test of the Testware Active Controller pipe.\n";
//         size_t dcdr_buf[100];
//         char * twac_buf;

//   boolean      dcdr_wr = FALSE;
//   boolean      dcdr_rd = FALSE;
//   boolean      twac_wr = FALSE;
//   boolean      twac_rd = FALSE;
//   StateEnum    state;
//   size_t       len;

//   TWAC   DCDR(dcdr_in, dcdr_rd, dcdr_out, dcdr_rd); 

//     //dcdr_wr  = DCDR.Write( dcdr_tst, strlen(dcdr_tst) );
//     //dcdr_rd = DCDR.ReadWait ( 100, FALSE, 10000000L );
//     //if(dcdr_rd) cout << "Read: " << DCDR.GetReadData() << endl;

//     dcdr_rd = DCDR.IsError();
//     dcdr_rd = DCDR.Send( dcdr_tst );
//     dcdr_rd = DCDR.SendAndRecv( dcdr_tst );
//     len     = DCDR.GetRecvLen();
//     twac_buf= DCDR.GetRecvMsg();
//     state   = DCDR.GetState();
//     dcdr_rd = DCDR.OpenComm();
//               DCDR.ClrError();
//               DCDR.SetMessageTotalTimeout( 100L );
//     dcdr_rd = DCDR.OpenComm();
//     dcdr_rd = DCDR.CheckLink();
//     dcdr_rd = DCDR.CheckLinkNoWait();
//     dcdr_rd = DCDR.Send( dcdr_tst );
//     dcdr_rd = DCDR.Recv();
//     len     = DCDR.GetRecvLen();
//     twac_buf= DCDR.GetRecvMsg();
//               DCDR.CloseComm();
// }




boolean TWAC::Send(const char* data)
  {
    boolean val;
    val = Write(data, strlen(data));
    return val;
  }

int TWAC::SendAndRecv(const char* data)
  {
    if (!Write(data, strlen(data))) { return 0; }
    else { return ReadWait( READ_BUF_ALLOC_INCR-1, FALSE, IOTimeout ); }
  }

int TWAC::Recv() 
  { 
    return( ReadWait( READ_BUF_ALLOC_INCR-1, FALSE, IOTimeout ) ); 
  }

TWAC::StateEnum TWAC::GetState()
  {
   if (IsReadPipeOpen() && IsWritePipeOpen())
     return READY;
   else
     return DOWN;
  }

void TWAC::CloseComm()
 {
        delete[] StatusMessage;
        delete[] ReadBuf;
        CloseRead();
        CloseWrite();
}
