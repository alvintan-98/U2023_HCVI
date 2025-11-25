/*************************************************************************\    
* (c) Copyright 2018-2018 XCerra Corp, unpublished work.                  *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of XCerra.  All use, disclosure, and/or         *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of XCerra.  All Rights Reserved.                                      *
\*************************************************************************/    
/*****************************************************************************************

  Module : gpib_check.cpp
  Purpose: GPIB test program

  Formatting:
    Tabs set at 4 columns.

  History:
    2008.06.24 - Michael Holman
        -Original     
    2009.01.28 - Michael Holman
        -Fix problem where gpib1 was not working since it was not CIC
        -Add talk, listen, query, srq interactive commands.
        -Improve format of output.
    2018.04.24 - Russ Poffenberger
        - Clean up code
        - Support Prologix USB <-> GPIB controller
*****************************************************************************************

Global (yuk!) variables defined by GPIB driver code:
    ibsta   - status word (see table below)
    iberr   - error codes (see table below)
    ibcnt   - count variables (normally the number of bytes transferred)

GPIB status word (ibsta) bits:
    Mnemonic    Function type   Description
    ERR         dev,brd         GPIB error
    TIMO        dev,brd         Time limit exceeded
    END         dev,brd         END or EOS detected
    SRQI        brd *           SRQ interrrupt received
    RQS         dev             Device requesting service
    CMPL        dev,brd         I/O completed
    LOK         brd *           Lockout state
    REM         brd *           Remote state
    CIC         brd *           Controller-In-Charge
    ATN         brd *           Attention is asserted
    TACS        brd *           Talker
    LACS        brd *           Listener
    DTAS        brd *           Device trigger state
    DCAS        brd *           Device clear state

    Those marked with * are also used to set the signal mask using ibsgnl().

GPIB error codes (iberr):
    Mnemonic    Description
    EDVR        System error (code in ibcnt)
    ECIC        Function requires GPIB board to be CIC
    ENOL        Write handshake error (e.g., no Listener)
    EADR        GPIB board not addressed correctly
    EARG        Invalid argument to function call
    ESAC        GPIB board not system controller as required
    EABO        I/O operation aborted (timeout)
    ENEB        Non-existant GPIB board
    EDMA        DMA hardware problem
    EBTO        DMA hardware bus timeout
    EOIP        New I/O attempted with old I/O in progress
    ECAP        No capability for operation
    EFSO        File system error
    EOWN        Shareable board exclusively owned
    EBUS        GPIB bus error
    ESTB        Serial poll status byte queue overflow
    ESQR        SRQ 'stuck' on
    ETAB        Table problem - return buffer is full
    ELCK        Board or address is locked

Timeout codes:
    0   - disabled (infinite)
    1   - 10 us
    2   - 30 us
    3   - 100 us
    4   - 300 us
    5   - 1 ms
    6   - 3 ms
    7   - 10 ms
    8   - 30 ms
    9   - 100 ms
    10  - 300 ms
    11  - 1 s
    12  - 3 s
    13  - 10 s
    14  - 30 s
    15  - 100 s

To talk between two boards on same system:
    Configure gpib0 as CIC pad=0, gpib1 as not CIC, pad=1. Using two ibic sessions:
    ibic on GPIB0:                                 ibic on GPIB1:
    -------------------------------------------------------------------------------
    ibfind gpib0
                                                   ibfind gpib1
    ibsic (make sure the CIC flag is up*)
    ibrsc 1
    ibsre 1
    ibfind dev1
    ibwrt "enter_your_command_here"
                                                   ibrd XX
                                                   ibwrt "enter_your_command_here"
    ibrd XX
    -------------------------------------------------------------------------------
    Using gpibecho use the same GPIB0 commands w/o the GPIB1 ibic.
*****************************************************************************************/

#include <stdlib.h>
#include "zstr.hxx"
#include "ltx_gpib.hxx"
#include <iostream>
#include <fcntl.h>
#include <sys/poll.h>
#include <errno.h>
#include <termios.h>
#include <iomanip>
#include <boost/lexical_cast.hpp>
#include <boost/algorithm/string/trim.hpp>
#include "cosmlib/time/MicroSecDelay.h"
#include "cosmlib/string_util/EnvAccess.h"
#include <string>
#include <vector>

using namespace std;
using namespace LTXC;

int showDebug(0);
enum
{
  GOOD_EXIT_STATUS = 0,
  FAIL_EXIT_STATUS = 1,
  HELP_EXIT_STATUS = 2,
  CMD_BUF_SIZE     = 256,
  READ_BUF_SIZE    = 2000,
  STATUS_BUF_SIZE  = 100
};

const unsigned int BUFSIZE=255;
const char DFLT_BOARD_NAME[]    = "gpib0";
const char MSG_STARTUP[]        = "Connected and configured, primary addr=";
const char MSG_SYSCNTL[]        = ", CIC=";
const char MSG_ERROR_INTRO[]    = "ERROR: Failure during ";
const int  DFLT_TIMEOUT         = T1s;
const char MSG_USAGE[] =
    "gpib_check 2.1.0\n"
    "usage: gpib_check [options] [boardname]\n"
    "    -A           : set board primary address; default: board index\n"
    "    -a min[,max] : primary address [range]; default is all addresses\n"
    "    -c mode      : request CIC: 0=not CIC; 1=CIC; default is CIC if gpib0\n"
    "    -E mode      : set EOI mode: 0=no EOI; 1=assert EOI [default]\n"
    "    -e eos       : set EOS character; default is newline (\\n)\n"
    "    -h           : this message\n"
    "    -i           : interactive mode\n"
    "    -l           : enable logging\n"
    "    -m str       : specify query message other than default\n"
    "    -n           : no query in non-interactive mode\n"
    "    -q           : Quiet (surpress context messages); overrides verbose\n"
    "    -T           : perform additional tests to verify GPIB operation\n"
    "    -t secs      : timeout (will round to nearest permitted value)\n"
    "    -u           : Use USesB to GPIB (prologix) interface"
    "    -v           : verbose\n"
    "    -p           : serial poll all specified addresses\n"
    "\n"
    "In non-interactive mode (default), queries all specified GPIB addresses for\n"
    "devices using the standard IEEE-488.2 identification query.\n"
    "The serial poll only prints data for devices asserting SRQ unless verbose.\n"
    "In interactive mode type h[elp] for a list of commands. Interactive mode\n"
    "provides simple talk/listen/query/poll operations (not supported for USB<->GPIB interface).\n";



const int max_gpib_addr = 30;

// The ID's we support
std::string idn_query("*IDN?"); // Modern standard
std::string id_query("ID?"); // Old style (eg HP3458A)

typedef std::vector<std::string *> idListVec;
idListVec idList;

int error(const char* context);
inline const char* yes_no(bool yn) { return yn ? "YES" : "NO"; }
void query_devices(int brd_id, int mypad, int addr_min, int addr_max, idListVec &ids, bool listen = true);
void poll_devices( int brd_id, int mypad, int addr_min = 0, int addr_max = max_gpib_addr);
ostream& print_io(const char* str, size_t len = 0);


extern char *optarg;                // set by getopt
extern int optind, opterr, optopt;  // set by getopt


static bool quiet   = false;
static bool verbose = false;
static int is_cic = 0;
static char eos_char = '\n';
static int eoi_mode = 1;
static int timeout = DFLT_TIMEOUT;
static const int cmdDly(200);

class SaveState {
public:
  SaveState(int fd);
  void restore();
  // Restore automtically when object goes out of scope.
  ~SaveState() {restore();};
private:
  int m_fd;
  std::string m_gpibAddr;
  std::string m_eos;
  std::string m_eot_char;
  std::string m_eot_enable;
  std::string m_eoi;
  std::string m_auto;
  std::string m_mode;
  std::string m_read_tmo_ms;
};

// Write a string to the device on the USB<->GPIB adapter
// Display the string returned by the device, converting non-printing
// characters to hexadecimal numbers.
void displayResp (const std::string &strResponse)
{
  int len = strResponse.size();
  if ( len == 0 ) {
    cout << "The response from the meter was of length " << len << endl;
    return;
  }

  for ( int i = 0 ; i < len; ++i ) {
    if (( strResponse[ i ] > 0x14 ) && ( strResponse[ i ] < 0x7F )) {
      cout << strResponse[ i ];
    } else {
      cout << " " << std::hex << std::showbase << (int)strResponse[ i ] << std::dec << " " ;
    }
  }
}

int writePortUsb(std::string cmd2, int pFd)
{
  // Append newline terminator -- this is required by the Prologix adapter.
  cmd2.append("\n");
  int length = cmd2.size();
  if (showDebug) {
    std::cout << ">>> writePortUsb(" << pFd<< ", " ;
    displayResp(cmd2);
    cout << ")" << endl;
  }
  int iOut = write(pFd, cmd2.c_str(), length);
  tcdrain(pFd);   // wait for output buffer to drain
  
  if (iOut < length) {
    cout << "writePortUsb:  write error " << errno << " " << strerror(errno) << endl;
  }
  return(iOut);
}

// Read the response from the USB<->GPIB adapter
int readPortUsb(std::string &strResponse, int iMax, int rdFd, bool readAdapter, bool trimOutput = true)
{
  char buf[BUFSIZE];
  int iIn = 0;
  const unsigned int timeOut = 200;   // milliseconds

  struct pollfd pfd;
  pfd.fd = rdFd;
  pfd.events = POLLIN;
  pfd.revents  = 0;

  iIn = -1;
  strResponse.clear();
  if (!readAdapter)
    writePortUsb("++read 10", rdFd);  // put GPIB device in TALK mode, read until \n encountered

  time_t t;
  time (&t);

  for ( bool done = false ; false == done;  ) {
    int v = poll(&pfd, 1, timeOut);
    if ( v > 0 ) {
      // Data is available
      bool eot = false;
      unsigned loopTmo = 100;
      do {
	errno = 0;
	iIn = read(rdFd, buf, sizeof(buf) - 1);
	if (iIn < 0) {
	  if (showDebug && errno != EINTR && errno != EAGAIN) {
	    cerr << "read(2) error code: " << errno ;
	    perror("");
	  }
	}
	else {
	  buf[iIn] = '\0';
	  if (showDebug) {
	    cout << ">>> readPortUsb(" << rdFd<< ", " ;
	    displayResp(buf);
	    cout << ")" << endl;
	  }
	  eot = (buf[iIn-1] == '\n');
	  // Prevent buffer overrun.
	  if ((strlen(buf)+strResponse.size()) < iMax)
	    strResponse.append(buf);
	  --loopTmo;
	  Cosmos::MicroSecDelay::wait(10);
	}
      } while (((((iIn < 1) && (errno == EINTR || errno == EAGAIN)) || (!eot)) && (loopTmo > 0)));
      iIn = strResponse.size();
      done = eot;
    } else if (v == 0) {
      // timeout condition
      time_t now;
      time (&now);
      if (showDebug) {
	// When probing the bus, timeout is a normal condition, not an
	// error: there may be no meter present.
	cout << " read timed out after waiting for "
	     << difftime(now, t) << " seconds. The read status = " << v << endl;
      }

      done = true;
      if (showDebug) {
	cout << "     The string is " << "\"";
	displayResp ( strResponse );
	cout << "\"" << endl;
      }
      strResponse = "N/A";
      iIn = -2;
    }

    else {
      // Error condition
      cout << "Error " << errno << " when polling serial port, "
	   << strerror(errno)
	   << " file " << __FILE__ << " line " << __LINE__ << endl;
      done = true;
      iIn = -1;
    }
  }
  if (trimOutput)
    boost::algorithm::trim(strResponse);
  if (showDebug) {
    cout << "readPortUsb() strResponse = " << strResponse << endl;
  }
  return (iIn);
}

// Query range of addresses using standard GPIB query string to see what exists
void queryUsbDevices(int usbGpibFd, int addr_min, int addr_max, std::string &query, bool listen = true)
{
  int found = 0;
  int res;
  std::string strRes;
  if (!quiet) { cout << "Checking primary addresses " << addr_min << " to " << addr_max << " for devices:\n"; }

  for (int addr = addr_min; addr <= addr_max; ++addr)
    {
      char intro[BUFSIZE];
      int len = sprintf(intro, "\t%2d: ", addr);
      if (len < 0 || len == sizeof(intro)) { exit(error("sprintf")); }

      char buf[BUFSIZE];

      int dev_ud = -1;
      if (query.size())
        {
	  sprintf(buf, "++addr %d", addr);
	  writePortUsb(buf, usbGpibFd); Cosmos::MicroSecDelay::wait(cmdDly);
	  writePortUsb(query.c_str(), usbGpibFd); Cosmos::MicroSecDelay::wait(cmdDly);
        }
      if (!listen) { continue; }

      // get the response
      res = readPortUsb(strRes, BUFSIZE, usbGpibFd, false, false);
      if (res == -2) {
	continue;
      }
      if (res == -1) {
	cout << "Read error" << endl;
	exit(error("++read"));
      }
      cout << intro;
      print_io(strRes.c_str()) << endl;

      ++found;
    }
  if (!quiet) { cout << "Detected " << found << " device" << (found==1?"":"s") << endl; }
}

// Poll the status of each device in the range
void pollUsbDevices(int usbGpibFd, int addr_min, int addr_max)
{
  if (!quiet) { cout << "Polling primary addresses " << addr_min << " to " << addr_max << ":\n"; }
  int found = 0;
  for (int addr = addr_min; addr <= addr_max; ++addr)
    {
      char intro[BUFSIZE];
      char buf[BUFSIZE];
      int res;
      std::string strRes;
      int len = sprintf(intro, "\t%2d: ", addr);
      if (len < 0 || len == sizeof(intro)) { exit(error("sprintf")); }
      sprintf(buf, "++spoll %d", addr);
      writePortUsb(buf, usbGpibFd); Cosmos::MicroSecDelay::wait(cmdDly);
      res = readPortUsb(strRes, BUFSIZE, usbGpibFd, true);
      if (res == -2) {
	continue;
      }
      if (res == -1) {
	cout << "Read error" << endl;
	exit(error("++read"));
      }
      int srqbyte = static_cast<int>(strtoul(strRes.c_str(), NULL, 0));

      int is_srq = srqbyte & SRQ_BIT;
      if (is_srq) { ++found; }
      cout << intro << "0x" << hex << (srqbyte & 0xff) << dec << (is_srq?" [SRQ]":"") << endl;
    }
  if (!quiet) { cout << "SRQ asserted by " << found << " device" << (found==1?"":"s") << endl; }
}

// Save the current USB<->GPIB adapter state to minimize impacts on the system
SaveState::SaveState(int fd)
{
  m_fd = fd;
  if (showDebug) {
    cout << "Saving state for Prologix adapter at file descriptor " << m_fd << ":" << endl;
  }

  writePortUsb("++clr", fd); Cosmos::MicroSecDelay::wait(cmdDly);
  writePortUsb("++addr", fd); Cosmos::MicroSecDelay::wait(cmdDly);
  readPortUsb(m_gpibAddr, BUFSIZE, fd, true /*read adapter*/);
  writePortUsb("++eos", fd); Cosmos::MicroSecDelay::wait(cmdDly);
  readPortUsb(m_eos, BUFSIZE, fd, true);
  writePortUsb("++eot_char", fd); Cosmos::MicroSecDelay::wait(cmdDly);
  readPortUsb(m_eot_char, BUFSIZE, fd, true);
  writePortUsb("++eot_enable", fd); Cosmos::MicroSecDelay::wait(cmdDly);
  readPortUsb(m_eot_enable, BUFSIZE, fd, true);
  writePortUsb("++eoi", fd); Cosmos::MicroSecDelay::wait(cmdDly);
  readPortUsb(m_eoi, BUFSIZE, fd, true);
  writePortUsb("++auto", fd); Cosmos::MicroSecDelay::wait(cmdDly);
  readPortUsb(m_auto, BUFSIZE, fd, true);
  writePortUsb("++mode", fd); Cosmos::MicroSecDelay::wait(cmdDly);
  readPortUsb(m_mode, BUFSIZE, fd, true);
  writePortUsb("++read_tmo_ms", fd); Cosmos::MicroSecDelay::wait(cmdDly);
  readPortUsb(m_read_tmo_ms, BUFSIZE, fd, true);
}

// restore is called from the destructor, ensuring that restore will occur
// when the SaveState class instance goes out of scope.
void SaveState::restore()
{
  std::string cmd;
  if (showDebug) {
    cout << "Restoring Prologix adapter at file descriptor " << m_fd << ":" << endl;
  }

  writePortUsb("++clr", m_fd); Cosmos::MicroSecDelay::wait(cmdDly);
  cmd = "++addr " + m_gpibAddr;
  writePortUsb(cmd, m_fd); Cosmos::MicroSecDelay::wait(cmdDly);
  cmd = "++eos " + m_eos;
  writePortUsb(cmd, m_fd); Cosmos::MicroSecDelay::wait(cmdDly);
  cmd = "++eot_char " + m_eot_char;
  writePortUsb(cmd, m_fd); Cosmos::MicroSecDelay::wait(cmdDly);
  cmd = "++eot_enable " + m_eot_enable;
  writePortUsb(cmd, m_fd); Cosmos::MicroSecDelay::wait(cmdDly);
  cmd = "++eoi " + m_eoi;
  writePortUsb(cmd, m_fd); Cosmos::MicroSecDelay::wait(cmdDly);
  cmd = "++auto " + m_auto;
  writePortUsb(cmd, m_fd); Cosmos::MicroSecDelay::wait(cmdDly);
  cmd = "++mode " + m_mode;
  writePortUsb(cmd, m_fd); Cosmos::MicroSecDelay::wait(cmdDly);
  cmd = "++read_tmo_ms " + m_read_tmo_ms;
  writePortUsb(cmd, m_fd); Cosmos::MicroSecDelay::wait(cmdDly);
}

// Open the USB <-> GPIB adapter and set the proper operating modes
// This function returns a valid file descriptor index if successful or negative
// number if unable to open the device.
int openUsbGpib(int port = 0)
{
  char portName[BUFSIZE+1];
  int usbGpibFd = -1;

  sprintf(portName, "/dev/ttyUSB%d", port);
  usbGpibFd = -1;
  usbGpibFd = open(portName, O_RDWR | O_NOCTTY | O_NDELAY);
  if (usbGpibFd >= 0) {
    struct termios l_term;
    // Save previous term attributes and restore later.
    tcgetattr(usbGpibFd, &l_term);

    // Now set it to good settings
    l_term.c_iflag &= ~(ICRNL | INLCR); // turn off translating CR to LF and LF to CR.
    l_term.c_lflag &= ~(ISIG | ICANON | ECHO | ECHOE); // turn off signals, connical, echo, and erase mode.
    tcsetattr(usbGpibFd, TCSANOW, &l_term);
    // read them back
    tcgetattr(usbGpibFd, &l_term);
  }
  else if (errno == EACCES)
    cout << "Port " << portName << " exists but permission denied. Please make sure the latest LTXCglobalrules package is installed." << endl;
  return usbGpibFd;
}  // openUsbGpib()

bool doTtyUsb(int brdId, std::string &msg, int addr_min, int addr_max, int no_query, int doPoll) {
  char portName[16];
  int usbGpibFd;
  sprintf(portName,"/dev/ttyUSB%d", brdId);
  usbGpibFd = openUsbGpib(brdId);
  if (usbGpibFd < 0)
    return false;
  cout << "Using interface: " << portName << endl;
  if (showDebug) {
    cout << "USB  hw: portName=" << portName << ", usbGpibFd= " << usbGpibFd << endl;
  }

  { // Run inside an execution block so the SaveState destructor gets called before the FD is closed
    SaveState adapterState(usbGpibFd); // Save the current state
    // Initialize the settings in the Prologix adapter for our needs.
    // The following ++ commands are applicable ONLY to the Prologix
    // USB-GPIB adapter.
    writePortUsb("++clr", usbGpibFd); Cosmos::MicroSecDelay::wait(cmdDly);
    writePortUsb("++savecfg 0", usbGpibFd); Cosmos::MicroSecDelay::wait(cmdDly);
    writePortUsb("++eos 0", usbGpibFd); Cosmos::MicroSecDelay::wait(cmdDly);
    writePortUsb("++eot_char 10", usbGpibFd); Cosmos::MicroSecDelay::wait(cmdDly);
    writePortUsb("++eot_enable 0", usbGpibFd); Cosmos::MicroSecDelay::wait(cmdDly);
    writePortUsb("++eoi 1", usbGpibFd); Cosmos::MicroSecDelay::wait(cmdDly);
    writePortUsb("++auto 0", usbGpibFd); Cosmos::MicroSecDelay::wait(cmdDly);
    writePortUsb("++read_tmo_ms 200", usbGpibFd); Cosmos::MicroSecDelay::wait(cmdDly);
    writePortUsb("++clr", usbGpibFd);
    Cosmos::MicroSecDelay::wait(5000);
  
    // Do tests
    // check the controller mode and set CIC
    std::string resStr;
    writePortUsb("++mode 1", usbGpibFd); Cosmos::MicroSecDelay::wait(cmdDly); // Set CIC
    writePortUsb("++mode", usbGpibFd); Cosmos::MicroSecDelay::wait(cmdDly); // Verify CIC
    readPortUsb(resStr, BUFSIZE, usbGpibFd, true);
    if (resStr[0] != '1')
      error("++mode 1: failed to become CIC");
    writePortUsb("++addr", usbGpibFd); Cosmos::MicroSecDelay::wait(cmdDly); // Get current listener address
    readPortUsb(resStr, BUFSIZE, usbGpibFd, true);
    if (verbose) { cerr << MSG_STARTUP << resStr << MSG_SYSCNTL << yes_no(1) << endl; }
    if (!no_query)
      queryUsbDevices(usbGpibFd, addr_min, addr_max, msg, true);
    if (doPoll)
      pollUsbDevices(usbGpibFd, addr_min, addr_max);
  }
  // Close the USB port
  close(usbGpibFd);
  return true;
}

int main(int argc, char** argv)
{
  // command line option variables
  const char *boardname = DFLT_BOARD_NAME;
  idList.push_back(&idn_query);
  idList.push_back(&id_query);
  
  // parse the command line arguments
  int c, value, mypad = -1, errflg = 0;
  bool doPoll = false;
  bool interactive = false;
  bool no_query = false;
  int  addr_min = 0, addr_max = max_gpib_addr;
  const char* parg;
  string message;
  const int cic_default = -1;
  int  request_cic = cic_default;
  bool do_tests = false;
  bool doUSB = false;
  showDebug = Cosmos::EnvAccess::getInt("XCERRA_GPIB_CHECK_DEBUG");
  while ((c = getopt(argc, argv, "hilnpquTvA:a:c:e:E:m:t:")) != EOF)
    {   switch (c)
        {
	case 'A': mypad = atoi(optarg); break;  // set address
	case 'a':                               // address range
	  addr_min = atoi(optarg);
	  parg = strchr(optarg, ',');
	  addr_max = parg ? atoi(++parg) : addr_min;
	  break;
	case 'c': request_cic = atoi(optarg); break; // CIC
	case 'e':                               // EOS char
	  eos_char = escape_str_to_char(optarg);
	  break;
	case 'E': eoi_mode = atoi(optarg); break;   // EOI mode
	case 'i': interactive = true; break;    // interactive mode
	case 'm':                               // specify a different message for query
	  message = optarg;
	  idn_query = message;
	  break;
	case 'n': no_query = true; break;       // skip IDN query
	case 'p': doPoll = true; break;           // do serial polling
	case 'q': quiet = true; verbose = false; break; // quiet mode
	case 'T': do_tests = true; break;       // do some extra testing
	case 't': timeout = gpib_sec_to_timeout_code(atof(optarg)); break;
	case 'v': if (!quiet) { verbose = true; } break; // print extra info
	case 'h': errflg = true; break;         // help
	case 'u': doUSB = true; break;
	case '?': ++errflg; break;              // bad option
        }
    }
  if (errflg)
    {   cerr << MSG_USAGE << endl;
      cerr << "Default ID query  : \"" << idn_query << "\"\n";
      cerr << "Default GPIB board: " << boardname << "\n";
      cerr << "Default timeout   : " << gpib_timeout_code_to_sec(DFLT_TIMEOUT) << "s\n";
      exit(HELP_EXIT_STATUS);
    }
  if (optind < argc) {
    boardname = argv[optind++]; 
  }

  const char* s = boardname;
  while (isalpha(*s)) { ++s; }
  int brd_id = atoi(s);

  // use default primary addr (board index) if not specified
  if (mypad < 0) { mypad = brd_id; }

  if (doUSB) { // Force to use USB
  }
  else
    // try to reset board using index w/o ibfind
    ibonl(brd_id, 1);
  int temp_ibsta = ThreadIbsta();
  if (temp_ibsta & GPIB_ERR)
    {
      int temp_iberr = ThreadIberr();
      if (temp_iberr == EDVR)
	{
	  if (interactive) {
	    cout << "Interactive mode not supported on USB interface." << endl;
	    exit(1);
	  }
	  if (!doTtyUsb(mypad, idn_query, addr_min, addr_max, no_query, doPoll)) // Use the USB - GPIB interface
	    {
	      cout << "No GPIB interfaces found. Exiting." << endl;
	      exit(1);
	    }
	  exit(0);
	}
    }

  cout << "Using board: " << boardname << endl;
  // look up the board and get descriptor
  int brd_ud = ibfind((char *)boardname);
  temp_ibsta = ThreadIbsta();
  if (temp_ibsta & GPIB_ERR) { exit(error("ibfind")); }

  if (do_tests)
    {   // make sure we get the same descriptor
      int brd_ud2 = ibfind((char *)boardname);
      temp_ibsta = ThreadIbsta();
      if (temp_ibsta & GPIB_ERR) { exit(error("ibfind")); }
      if (brd_ud != brd_ud2 && verbose) { cerr << "Note: ibfind: Returns different ud if called again.\n"; }
    }

  // reset the board and put it online
  ibonl(brd_ud, 1);
  temp_ibsta = ThreadIbsta();
  if (temp_ibsta & GPIB_ERR)
    {
      if (checkForGpibLibrary() == LINUX_GPIB)
        {
          error("ibonl:\nthis is expected to fail with the NI adapter");
        } else
          error("ibonl");
    }

  // check the controller mode and set CIC
  ibask(brd_ud, IbaSC, &is_cic);
  temp_ibsta = ThreadIbsta();
  if (temp_ibsta & GPIB_ERR) { error("ibask"); }
  if (request_cic == cic_default && brd_id == 0) { request_cic = 1; }
  if (!is_cic && request_cic)
    {   // request to become CIC
      ibconfig(brd_ud, IbcSC, 1);
      //        ibrsc(brd_ud, 1);
      temp_ibsta = ThreadIbsta();
      if (temp_ibsta & GPIB_ERR) { error("ibrsc"); }
      ibask(brd_ud, IbaSC, &is_cic);
      temp_ibsta = ThreadIbsta();
      if (temp_ibsta & GPIB_ERR) { error("ibask"); }
      if (!is_cic) { error("ibrsc: failed to become CIC"); }
    }

  // send interface clear
  ibsic(brd_ud);
  temp_ibsta = ThreadIbsta();
  if (temp_ibsta & GPIB_ERR) { error("ibsic"); }

  if (do_tests)
    {   // check ibdev
      int dev_addr = (addr_min != mypad) ? addr_min : mypad+1;
      int dev_ud = ibdev(brd_id, dev_addr, NO_SAD, T1s, 0, XEOS | '\n');
      temp_ibsta = ThreadIbsta();
      if (temp_ibsta & GPIB_ERR) { exit(error("ibdev")); }
      if (dev_ud < 0)  { exit(error("ibdev invalid ud")); }
    }

  // Set up to terminate read on EOS character
  ibconfig(brd_ud, IbcEOSrd, 1);
  ibconfig(brd_ud, IbcEOSchar, eos_char);
  //    ibeos(brd_ud, REOS | eos_char);
  temp_ibsta = ThreadIbsta();
  if (temp_ibsta & GPIB_ERR) { error("ibeos"); }
  // Set the address
  ibconfig(brd_ud, IbcPAD, mypad);
  //    ibpad(brd_ud, mypad);
  temp_ibsta = ThreadIbsta();
  if (temp_ibsta & GPIB_ERR) { error("ibpad"); }
  // Set the timeout
  ibconfig(brd_ud, IbcTMO, timeout);
  //    ibtmo(brd_ud, timeout);
  temp_ibsta = ThreadIbsta();
  if (temp_ibsta & GPIB_ERR) { error("ibtmo"); }
  // Set EOI mode
  ibconfig(brd_ud, IbcEOT, eoi_mode);
  //    ibeot(brd_ud, eoi_mode);
  temp_ibsta = ThreadIbsta();
  if (temp_ibsta & GPIB_ERR) { error("ibeot"); }

  // check the address; double check CIC & print startup message
  ibask(brd_ud, IbaPAD, &value);
  temp_ibsta = ThreadIbsta();
  if (temp_ibsta & GPIB_ERR) { error("ibask"); }
  ibask(brd_ud, IbaSC, &is_cic);
  temp_ibsta = ThreadIbsta();
  if (temp_ibsta & GPIB_ERR) { error("ibask"); }
  if (verbose) { cerr << MSG_STARTUP << value << MSG_SYSCNTL << yes_no(is_cic) << endl; }

  if (interactive)
    {
      quiet = !verbose;
      string cmd, arg;
      char inbuf[CMD_BUF_SIZE];
      for (;;)
        {
	  cout << "> ";
	  cin.getline(inbuf, sizeof(inbuf));
	  const char* pbuf = inbuf;
	  cmd.clear();
	  while (isspace(*pbuf)) { ++pbuf; } // skip leading space
	  while (isalpha(*pbuf)) { cmd += *pbuf++; } // get command
	  while (isspace(*pbuf)) { ++pbuf; } // skip space
	  // get quoted/unquoted argument string
	  arg = pbuf;
	  if (*pbuf == '"' || *pbuf == '\'')
            {   size_t endpos = arg.rfind(*pbuf);
	      if (endpos != string::npos && endpos != 0)
                {   ++pbuf;
		  const char* pend = pbuf + endpos;
		  arg.assign(pbuf, 0, pend - pbuf - 1);
                }
            }

	  if (cmd == "h" || cmd == "help")
            {   cout << "h[elp]            - this message\n"
		"a[ddr] min[,max]  - address [range]\n"
		"i[dn]             - identification query (" << idn_query << ") selected address(es)\n"
		"l[isten]          - listen/read selected address(es)\n"
		"p[oll]            - serial poll selected address(es)\n"
		"q[uery] [\"]str[\"] - query (talk & listen) selected address(es)\n"
		"s[rq] val         - Issue SRQ. val can be decimal, octal (precede with 0)\n"
		"                    or hexadecimal (precede with 0x or 0X).\n"
		"t[alk]  [\"]str[\"] - talk/write selected address(es)\n"
		"v[erbose]         - toggle verbose mode\n"
		"x|exit            - exit the program\n";
            }
	  else if (cmd == "i" || cmd == "idn")
            {   query_devices(brd_id, mypad, addr_min, addr_max, idList);
            }
	  else if (cmd == "p" || cmd == "poll")
              {   poll_devices( brd_id, mypad, addr_min, addr_max);
            }
	  else if (cmd == "v" || cmd == "verbose")
            {   verbose = !verbose;
	      cout << "verbose = " << (verbose ? "true\n" : "false\n");
	      quiet = !verbose;
            }
	  else if (cmd == "a" || cmd == "addr")
            {   parg = arg.c_str();
	      while (isalpha(*parg)) { ++parg; }
	      addr_min = atoi(parg);
	      parg = strchr(parg, ',');
	      addr_max = parg ? atoi(++parg) : addr_min;
	      if (addr_min == addr_max) { cout << "address set to " << addr_min << endl; }
	      else                      { cout << "address range set from " << addr_min << " to " << addr_max << endl; }
            }
	  else if (cmd == "l" || cmd == "listen")
            {
                idListVec emptyList;
                query_devices(brd_id, mypad, addr_min, addr_max, emptyList);
            }
	  else if (cmd == "t" || cmd == "talk")
            {
                idListVec intList;
                intList.push_back(&arg);
                if (arg.size() > 0) { query_devices(brd_id, mypad, addr_min, addr_max, intList, false); }
            }
	  else if (cmd == "q" || cmd == "query")
            {
                idListVec intList;
                intList.push_back(&arg);
                if (arg.size() > 0) { query_devices(brd_id, mypad, addr_min, addr_max, idList); }
            }
	  else if (cmd == "s" || cmd == "srq")
            {   int srqbyte = static_cast<int>(strtoul(arg.c_str(), NULL, 0));
	      ibconfig(brd_ud, IbcRsv, srqbyte);
	      //                ibrsv(brd_ud, srqbyte);
              temp_ibsta = ThreadIbsta();
	      if (temp_ibsta & GPIB_ERR) { error("ibrsv"); }
            }
	  else if (cmd == "x" || cmd == "exit")    { break; }
	  else
            {   cout << "Unrecognized command. Use 'h[elp]' to list commands.\n";
            }
        }
    }
  else
    {
      if (!no_query)
        {   query_devices(brd_id, mypad, addr_min, addr_max, idList);
        }
      if (doPoll)
        {
	  poll_devices(brd_id, mypad, addr_min, addr_max);
        }
    }

  ibonl(brd_ud, 0);
  temp_ibsta = ThreadIbsta();
  if (temp_ibsta & GPIB_ERR) { error("ibonl"); }

  return GOOD_EXIT_STATUS;
}


void query_devices(int brd_id, int mypad, int addr_min, int addr_max, idListVec &query, bool listen)
{
  char rd_buf[READ_BUF_SIZE+1];
  int found = 0;
  int temp_ibsta = ThreadIbsta();
  int temp_iberr = ThreadIberr();

  if (!quiet) { cout << "Checking primary addresses " << addr_min << " to " << addr_max << " for devices:\n"; }

  for (int addr = addr_min; addr <= addr_max; ++addr)
    {
      if (addr == mypad) { continue; }

      char intro[BUFSIZE];
      int len = sprintf(intro, "\t%2d: ", addr);
      if (len < 0 || len == sizeof(intro)) { exit(error("sprintf")); }

      char buf[BUFSIZE];

      int dev_ud = -1;
      if (is_cic)
          {   // Create a device descriptor
	      dev_ud = ibdev (brd_id, addr, NO_SAD, timeout, eoi_mode, REOS | eos_char);
              ibclr(dev_ud);
          }
      for (auto idItr(query.begin());idItr != query.end();++idItr)
        {
	  // send the command/query
	  ibwrt(dev_ud, (*idItr)->c_str(), (*idItr)->size());    
          temp_ibsta = ThreadIbsta();
	  if (temp_ibsta & GPIB_ERR)
            {   temp_iberr = ThreadIberr();
                if (temp_iberr == ENOL || temp_iberr == EABO)
                {   if (verbose) { cout << intro << "No listener\n"; }
		  continue;
                }
	      cout << intro << "Write error mypad="<< mypad << " addr=" << addr << endl;
	      exit(error("ibwrt"));
            }
          if (!listen) { continue; }
          std::cout << "Trying query string " << *(*idItr) << " ... ";

          cout << intro;

          // get the response
          ibrd(dev_ud, rd_buf, READ_BUF_SIZE);
          int temp_ibcnt = ThreadIbcnt();
          rd_buf[temp_ibcnt] = '\0';
          temp_ibsta = ThreadIbsta();
          if (temp_ibsta & END || temp_ibcnt == READ_BUF_SIZE)
              {   // received a message
                  print_io(rd_buf) << endl;
              }
          else if (temp_ibsta & TIMO)
              {   // timeout; try next address
                  cout << "No response\n";
                  continue;
              }
          else if (temp_ibsta & GPIB_ERR)
              {   cout << "Read error\n";
                  exit(error("ibrd"));
              }
          ++found;
          break;
        }
      if (dev_ud != -1)
          ibonl(dev_ud,0);
    }
  if (!quiet) { cout << "Detected " << found << " device" << (found==1?"":"s") << endl; }
}



void poll_devices(int brd_id, int mypad, int addr_min, int addr_max)
{
  if (!quiet) { cout << "Polling primary addresses " << addr_min << " to " << addr_max << ":\n"; }
  short srqbytes[max_gpib_addr];
  int found = 0;
  int temp_iberr = ThreadIberr();
  int temp_ibsta = ThreadIbsta();
  for (int addr = addr_min; addr <= addr_max; ++addr)
    {   if (addr == mypad) { continue; }
      char intro[BUFSIZE];
      int len = sprintf(intro, "\t%2d: ", addr);
      if (len < 0 || len == sizeof(intro)) { exit(error("sprintf")); }
      srqbytes[addr] = 0;
      ReadStatusByte(brd_id, static_cast<Addr4882_t>(addr), &srqbytes[addr]);
      temp_ibsta = ThreadIbsta();
      if (temp_ibsta & GPIB_ERR)
        {
            temp_iberr = ThreadIberr();
            if (temp_iberr == ENOL || temp_iberr == EBUS || temp_iberr == EABO || temp_ibsta & TIMO)
            {   if (verbose) { cout << intro << "No response\n"; }
	      continue;
            }
	  else
            {   exit(error("ReadStatusByte"));
            }
        }
      int is_srq = srqbytes[addr] & SRQ_BIT;
      if (is_srq) { ++found; }
      cout << intro << "0x" << hex << (srqbytes[addr] & 0xff) << dec << (is_srq?" [SRQ]":"") << endl;
    }
  if (!quiet) { cout << "SRQ asserted by " << found << " device" << (found==1?"":"s") << endl; }
}



int error(const char* context)
{
  char status_buf[STATUS_BUF_SIZE];
  int temp_iberr = ThreadIberr();
  int temp_ibsta = ThreadIbsta();
  int temp_ibcnt = ThreadIbcnt();
  cerr << MSG_ERROR_INTRO << context << ": " << gpib_error_code_name(temp_iberr)
       << ": ibsta=0x" << hex << temp_ibsta << dec << " ("
       << gpib_status_text(status_buf, STATUS_BUF_SIZE, temp_ibsta)
       << "), iberr=" << temp_iberr << ", ibcnt=" << temp_ibcnt << "\n";
  return FAIL_EXIT_STATUS;
}



ostream& print_io(const char* str, size_t len)
{
  ctl_str buf(str, len);
  return cout << '\"' << buf.data() << '\"';
}


