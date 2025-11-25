#include <cmos_curi_platform.h>
#include <curi_utils_thread.h>
#include <curi_utils_stack.h>
#include <cmos_curi_communications.h>

#include "curi_utils_serial.h"

#ifdef EXTRA_IO_DEBUG_DATA
#include <iostream>
#endif

#if (defined(WIN32) || defined(_WINDOWS))
#define CLOSE_SERIAL(s)		CloseHandle(s)
#else
#define CLOSE_SERIAL(s)     close(s)

#include <unistd.h>
#include <sys/termios.h>
#include <sys/ioctl.h>
#include <errno.h>
#include <dirent.h>

#define USE_PSELECT	1

#endif

using namespace curi::utilities;

#define DEFAULT_TIMEOUT	500
const std::string g_emptyStr("");

///////////////////////////////////////////////////////////////////////////
//
//
//
//

void CSerialPort::common_init(void)
{

	m_serialPort = (CURI_SERIAL_PORT) 0;
	m_portOverlapped = false; //  true; // Turning off, too many issues, using threading instead.


#if (defined(WIN32) || defined(_WINDOWS))
	m_listenStopEvent = CreateEvent(NULL, TRUE, FALSE, NULL);
	m_readEvent = CreateEvent(NULL, TRUE, FALSE, NULL);
#else
	m_listenStopEvent = (CURI_SERIAL_EVENT) 0;
	m_readEvent = (CURI_SERIAL_EVENT) 0;
#endif
	m__errorStr = "";
	m__errorCode = 0;

	m_port = CURI_SERIAL_PORT_STR;
	m_baud = CBAUD_9600;
	m_parity = CPARITY_NONE;
	m_dataSize = CDATA_SIZE_8;
	m_stopBit = CSTOP_1;
	m_termination = "";

	m_stxEtx = false;
	m_rtsCts = false;

	m_readThread.setCallback(this);
	m_readBeforeWrite = false;
	m_writeCheckStr = "";
	m_clearReadOnWrite = false;
	m_clearReadOnQuery = false;
	m_halfDuplex = true; 
	m_waitOnWrite = false;
	m_testStxState  = PORT_ACK;
	m_stxWriteAllowed = false;
}

CSerialPort::~CSerialPort()
{
	stopPort();
	clearPort(true);

}
void CSerialPort::clearPort(bool shutdownPort)
{
	// stop threads
#if (defined(WIN32) || defined(_WINDOWS))
	if (shutdownPort) SetEvent(m_listenStopEvent);
	else ResetEvent(m_listenStopEvent);
	ResetEvent(m_readEvent);
#else
#endif
	//    char buffer[4096];
	//    size_t bufferSize = sizeof(buffer); 
	//    size_t readLen = 0;
	// This while will always pass as it reads no string with no term set.
	//    while (m_readStack.pop(buffer, bufferSize, readLen, 1));
	char buf[1024];
	while (readSerial(buf, sizeof(buf), DEFAULT_TIMEOUT)) {_SLEEP_MSEC_(1);};
	m_readFifo.clear();
}

const std::string& CSerialPort::convTerm(const std::string& term)
{
	m_termination = "";
	if (term.size() > 0) {
		size_t i;
		for (i = 0; i < term.size(); i++) {
			if (term[i] == '\\') {
				i++;
				if (i < term.size()) {
					if ((term[i] == 'r') || (term[i] == 'R')) m_termination += "\r"; 
					else if ((term[i] == 'n') || (term[i] == 'N')) m_termination += "\n";
					else { m_termination += term[i-1]; m_termination += term[i]; } // Just pass on the data
				} else m_termination =+ term[i-1]; // somehow got past the end of string, pass last char over.
			}
			else m_termination += term[i];
		}
	}

	return m_termination;
}

bool CSerialPort::baud(CURI_BAUD t)
{
	bool ok = false;

	switch (t) {
	case CBAUD_110 :
	case CBAUD_300 :
	case CBAUD_600 :
	case CBAUD_1200 :
	case CBAUD_4800 :
	case CBAUD_9600 :
	case CBAUD_19200 :
	case CBAUD_57600 :
	case CBAUD_115200 :
#if (defined(WIN32) || defined(_WINDOWS))
	case CBAUD_14400 :
	case CBAUD_34800 :
	case CBAUD_128000 :
	case CBAUD_256000 :
#endif
		m_baud = t;
		ok = true;
		break;
	default:
		m_errorCode = CURI_BAUD_ERROR;
		m_errorStr = std::string("Invalid baud rate: ") + STRINGX(t);
	}

	return ok;
}

bool CSerialPort::parity(CURI_PARITY t)
{
	bool ok = false;

	switch (t) {
	case CPARITY_NONE:
	case CPARITY_EVEN:
	case CPARITY_ODD:
#if (defined(WIN32) || defined(_WINDOWS))
	case CPARITY_MARK:
	case CPARITY_SPACE:
#endif
		m_parity = t;
		ok = true;
		break;
	default:
		m_errorCode = CURI_PARITY_ERROR;
		m_errorStr = std::string("Invalid Parity: ") + STRINGX(t);
	}
	return ok;
}


bool CSerialPort::dataSize(CURI_DATA_SIZE t)
{
	bool ok = false;

	switch (t) {
	case CDATA_SIZE_5:
	case CDATA_SIZE_6:
	case CDATA_SIZE_7:
	case CDATA_SIZE_8:
		m_dataSize = t;
		ok = true;
		break;
	default:
		m_errorCode = CURI_DATASIZE_ERROR;
		m_errorStr = std::string("Invalid Data Size: ") + STRINGX(t);
	}
	return ok;
}


bool CSerialPort::stopBit(CURI_STOPBIT t)
{
	bool ok = false;

	switch (t) {
	case CSTOP_1:
#if (defined(WIN32) || defined(_WINDOWS))
	case CSTOP_1P5:
#endif
	case CSTOP_2:
		m_stopBit = t;
		ok = true;
		break;
	default:
		m_errorCode = CURI_STOPBIT_ERROR;
		m_errorStr = std::string("Invalid StopBit: ") + STRINGX(t);
	}
	return ok;
}

bool CSerialPort::baud(const std::string& s)
{
	bool ok = false;

	if      (s.compare("110") == 0)    ok = baud(CBAUD_110);
	else if (s.compare("300") == 0)    ok = baud(CBAUD_300);
	else if (s.compare("600") == 0)    ok = baud(CBAUD_600);
	else if (s.compare("1200") == 0)   ok = baud(CBAUD_1200);
	else if (s.compare("2400") == 0)   ok = baud(CBAUD_2400);
	else if (s.compare("4800") == 0)   ok = baud(CBAUD_4800);
	else if (s.compare("9600") == 0)   ok = baud(CBAUD_9600);
	else if (s.compare("14400") == 0)  ok = baud(CBAUD_14400);
	else if (s.compare("19200") == 0)  ok = baud(CBAUD_19200);
	else if (s.compare("34800") == 0)  ok = baud(CBAUD_34800);
	else if (s.compare("57600") == 0)  ok = baud(CBAUD_57600);
	else if (s.compare("115200") == 0) ok = baud(CBAUD_115200);
	else if (s.compare("128000") == 0) ok = baud(CBAUD_128000);
	else if (s.compare("256000") == 0) ok = baud(CBAUD_256000);

	else {
		m_errorCode = CURI_BAUD_ERROR;
		m_errorStr = std::string("Invalid baud rate: ") + s;
	}

	return ok;
}


bool CSerialPort::parity(const std::string& s)
{
	bool ok = false;

	if      (_STRNICMP_("NONE", s.c_str()) == 0)  ok = parity(CPARITY_NONE);
	else if (_STRNICMP_("EVEN", s.c_str()) == 0)  ok = parity(CPARITY_EVEN);
	else if (_STRNICMP_("ODD", s.c_str()) == 0)   ok = parity(CPARITY_ODD);
	else if (_STRNICMP_("MARK", s.c_str()) == 0)  ok = parity(CPARITY_MARK);
	else if (_STRNICMP_("SPACE", s.c_str()) == 0) ok = parity(CPARITY_SPACE);
	else {
		m_errorCode = CURI_PARITY_ERROR;
		m_errorStr = std::string("Invalid Parity: ") + s;
	}

	return ok;
}

bool CSerialPort::dataSize(const std::string& s)
{
	bool ok = false;

	if      (s.compare("5") == 0) ok = dataSize(CDATA_SIZE_5);
	else if (s.compare("6") == 0) ok = dataSize(CDATA_SIZE_6);
	else if (s.compare("7") == 0) ok = dataSize(CDATA_SIZE_7);
	else if (s.compare("8") == 0) ok = dataSize(CDATA_SIZE_8);
	else {
		m_errorCode = CURI_DATASIZE_ERROR;
		m_errorStr = std::string("Invalid Data Size: ") + s;
	}

	return ok;
}

bool CSerialPort::stopBit(const std::string& s)
{
	bool ok = false;
	if      (_STRNICMP_("ONE", s.c_str()) == 0)           ok = stopBit(CSTOP_1);
	else if (_STRNICMP_("ONEPOINTFIVE", s.c_str()) == 0)  ok = stopBit(CSTOP_1P5);
	else if (_STRNICMP_("TWO", s.c_str()) == 0)           ok = stopBit(CSTOP_2);
	else {
		m_errorCode = CURI_STOPBIT_ERROR;
		m_errorStr = std::string("Invalid StopBit: ") + s;
	}

	return ok;
}


void CSerialPort::stopRequestedEvent(void)
{
#if (defined(WIN32) || defined(_WINDOWS))
	// trigger stop event as serial port read is using this for
	// breakout read conditions.
	SetEvent(m_listenStopEvent);
#endif
}

void CSerialPort::initForRun(void)
{
#if (defined(WIN32) || defined(_WINDOWS))
	ResetEvent(m_readEvent);
	ResetEvent(m_listenStopEvent);
#endif

	m_rdAll.clear();

}



bool CSerialPort::startPort(void)
{
	bool ok = true;
	if (m_serialPort != (CURI_SERIAL_PORT) 0) return true; // already opened.

#if (defined(WIN32) || defined(_WINDOWS))
	std::string l_port("\\\\.\\");
	l_port += m_port;
	m_serialPort = CreateFile(l_port.c_str(),
		GENERIC_READ|GENERIC_WRITE,
		0,
		NULL,
		OPEN_EXISTING,
		(m_portOverlapped ? FILE_FLAG_OVERLAPPED : 0),
		NULL);

	//                                                      FILE_ATTRIBUTE_NORMAL|FILE_FLAG_NO_BUFFERING,


	if (m_serialPort == INVALID_HANDLE_VALUE) {
		m_errorCode = GetLastError();
		m_errorStr = "Failed to create top level serial port, ";

		char *ErrorText = NULL;

		FormatMessage(FORMAT_MESSAGE_ALLOCATE_BUFFER | FORMAT_MESSAGE_FROM_SYSTEM | FORMAT_MESSAGE_IGNORE_INSERTS, 0, m_errorCode, MAKELANGID(LANG_NEUTRAL, SUBLANG_DEFAULT), (LPTSTR) &ErrorText, 0, 0);
		m_errorStr += ErrorText;
		LocalFree(ErrorText);

		m_serialPort = NULL;
		return false;
	}

	DCB dcb;
	memset (&dcb,0,sizeof(dcb));
	dcb.DCBlength=sizeof(dcb);

	if(!GetCommState(m_serialPort,&dcb)) {
		m_errorCode = GetLastError();
		m_errorStr = "Failed to get serial port settings";
		CloseHandle(m_serialPort);
		m_serialPort = NULL;
		return false;
	}

	dcb.fBinary = TRUE;
	dcb.fDtrControl = DTR_CONTROL_ENABLE;// DTR_CONTROL_DISABLE
	dcb.fDsrSensitivity = FALSE;
	dcb.fTXContinueOnXoff = FALSE;
	dcb.fOutX = FALSE;
	dcb.fInX = FALSE;
	dcb.fErrorChar = FALSE;
	dcb.fNull = FALSE;
	dcb.fRtsControl = RTS_CONTROL_ENABLE; // RTS_CONTROL_DISABLE
	dcb.fAbortOnError = FALSE;
	dcb.fOutxCtsFlow = FALSE;
	dcb.fOutxDsrFlow = FALSE;

	dcb.BaudRate =  m_baud;
	dcb.ByteSize =  m_dataSize;
	dcb.StopBits =  m_stopBit;
	dcb.Parity = m_parity;

	if (m_rtsCts) {
		dcb.fRtsControl = RTS_CONTROL_HANDSHAKE;
		dcb.fOutxCtsFlow = TRUE;
	}

	if(!SetCommState(m_serialPort,&dcb))
	{
		m_errorCode = GetLastError();
		m_errorStr = "Failed to set serial port settings";
		CloseHandle(m_serialPort);
		m_serialPort = NULL;
		return false;
	}

	COMMTIMEOUTS l_to;

	memset(&l_to, 0, sizeof(l_to));
	l_to.ReadIntervalTimeout = MAXDWORD;
	l_to.ReadTotalTimeoutMultiplier = MAXDWORD;
	l_to.ReadTotalTimeoutConstant = (m_timeout > 0 ? m_timeout : DEFAULT_TIMEOUT);

	if(!SetCommTimeouts(m_serialPort,&l_to ))
	{
		m_errorCode = GetLastError();
		m_errorStr = "Failed to set serial port timeout settings";
		CloseHandle(m_serialPort);
		m_serialPort = NULL;
		return false;
	}


/*
	if (!SetCommMask(m_serialPort, EV_RXCHAR | EV_ERR | EV_BREAK)) {
		m_errorCode = GetLastError();
		m_errorStr = "Failed to set serial port read event settings";
		CloseHandle(m_serialPort);
		m_serialPort = NULL;
		return false;
	}
*/

	if (m_halfDuplex) initForRun();
	else {
		ok = m_readThread.start();
		if (!ok) {
			m_errorCode = -1;
			m_errorStr = "Failed to start listening thread";
			CloseHandle(m_serialPort);
			m_serialPort = NULL;
		}
	}

#else
	m_serialPort = open(m_port.c_str(), O_RDWR | O_NOCTTY | (USE_PSELECT ? 0 :  O_NDELAY));
	// m_serialPort = open(m_port.c_str(), O_RDWR | O_NOCTTY | O_NDELAY);

	if (m_serialPort < 0) {
		m_errorCode = -1;
		m_errorStr = std::string("Failed to open serial port: ") + m_port;
		return false;
	}

	fcntl(m_serialPort, F_SETFL, 0);

	struct termio l_tDes;
	if (ioctl(m_serialPort, TCGETA, &l_tDes) < 0) {
		m_errorCode = -2;
		m_errorStr = std::string("Unable to get IO Control Structure for port: ") + m_port;
		close(m_serialPort);
		m_serialPort = 0;
		return false;
	}

	l_tDes.c_cflag = m_baud | m_dataSize | m_stopBit | m_parity | CREAD | CLOCAL;
	if (m_rtsCts) {
		l_tDes.c_cflag |= CRTSCTS;
	}
	l_tDes.c_iflag = (m_parity == CPARITY_NONE ? IGNPAR : 0);
	l_tDes.c_lflag = 0;
	// l_tDes.c_line;
	l_tDes.c_oflag = 0;

	l_tDes.c_cc[VMIN] = 0; // Min chars to read, using stack to watch this.
	l_tDes.c_cc[VTIME] = (USE_PSELECT ? 0 : 1); // Time to wait per char in 10th sec, this is port blocking, not stack wait time.
	// l_tDes.c_cc[VTIME] = 1; // Time to wait per char in 10th sec, this is port blocking, not stack wait time.

	if (ioctl(m_serialPort, TCSETA, &l_tDes) < 0) {
		m_errorCode = -2;
		m_errorStr = std::string("Unable to set IO Control Structure for port: ") + m_port;
		close(m_serialPort);
		m_serialPort = 0;
		return false;
	}

	if (ok && !m_halfDuplex) ok = m_readThread.start();

	if (!ok) {
		m_errorCode = -1;
		m_errorStr = "Failed to start listening thread";
		stopPort();
	}
#endif
	return ok;
}

bool CSerialPort::stopPort(void)
{

	m_writeHandshake.releaseIfLock();
	m_readThread.stop();

	if ((CURI_SERIAL_PORT) 0 != m_serialPort) {
		CLOSE_SERIAL(m_serialPort);
		m_serialPort = (CURI_SERIAL_PORT) 0;
	}

	return true;
}

bool CSerialPort::findSerialDevice()
{
#if (defined(WIN32) || defined(_WINDOWS))
    return true;
#else
    bool result = false;
    std::string dirName("/dev/serial/by-id");
    DIR *dir = opendir(dirName.c_str());
    if (NULL == dir) return false;
    
    struct dirent *dent = NULL;
    errno = 0;
    struct dirent entry_;
    for (errno = readdir_r(dir, &entry_, &dent); errno == EINTR || dent != NULL; errno = readdir_r(dir, &entry_, &dent))
    {
	if (errno == EINTR) 
	{
	    errno = 0;
	    continue;
	}
        else if (errno != 0)
            break;
	if (dent->d_name != NULL)
	{
	    if ((strcmp(dent->d_name, ".") != 0) && (strcmp(dent->d_name, "..") != 0))
	    {
		std::string devName(dent->d_name);
		if (devName.find("USB-Serial_Controller") != std::string::npos)		    
		{
		    // fprintf(stderr, "devName: %s\n", devName.c_str());
		    // found our gpib device.  Get the descriptor
		    std::string fullName(dirName);
		    fullName.append("/");
		    fullName.append(devName);
		    const int bufSize = 256;
		    char buf[bufSize];
		    int nread = readlink(fullName.c_str(), buf, bufSize);
		    if (nread > 0) 
		    {
			buf[nread] = '\0'; // buf is not terminated so terminate it.
			std::string ttyName(buf);
			// fprintf(stderr, "ttyName: %s\n", ttyName.c_str());
			std::size_t found = ttyName.find_last_of("/\\");
			if (found != std::string::npos)
			{
			    m_port = "/dev/";
			    m_port.append(ttyName.substr(found+1));
			    // fprintf(stderr, "FOUND port: %s\n", m_port.c_str());
			    result = true;
			}
			    
		    }
		    break;  // exit for loop
		}
	    }
	}
    } 
    return result;
#endif
}

bool CSerialPort::writePort(const char *buffer, size_t bufferSize, bool queryWrite)
{
	if (!buffer) {
		m_errorCode = CURI_PORT_MEMORY_ERROR;
		m_errorStr = std::string("Write failed, NULL pointer passed as data reference: ") + m_port;
		return 0;
	}

	bool ok = false;
	if (m_stxEtx) {
		ok = writeStxPort(buffer, bufferSize, queryWrite);
		if (ok && m_halfDuplex && m_waitOnWrite && !queryWrite) {
			writeStxPort(buffer, 0, queryWrite); // do ENQ/ACK sequence
		}
	}
	else ok = writeBufferPort(buffer, bufferSize, queryWrite);

	return ok;
}



bool CSerialPort::writeBufferPort(const char *buffer, size_t bufferSize, bool queryWrite)
{
	if (m_readBeforeWrite) {
		if (m_halfDuplex) {
			if (m_writeHandshake.lockStatus()) readPort(false); // wait for release

			if (m_writeHandshake.lockStatus()) {
				m_errorCode = CURI_PORT_WRITE_ERROR;
				m_errorStr = std::string("Write Failed (Timeout waiting for :") + m_writeCheckStr + std::string(") on port: ") + m_port;
				return false;
			}
		}
		if (!m_writeHandshake.access((m_timeout > 0 ? m_timeout : DEFAULT_TIMEOUT))) { 
			m_errorCode = CURI_PORT_WRITE_ERROR;
			m_errorStr = std::string("Write Failed (Timeout waiting for :") + m_writeCheckStr + std::string(") on port: ") + m_port;
			return false;
		}
	}

	size_t wrote = writeSerial(buffer, bufferSize);

	bool ok = true;

	if (!wrote || (wrote != bufferSize)) { // writeSerial returns number written, if 0 then error.
		m_errorCode = CURI_PORT_WRITE_ERROR;
		m_errorStr = std::string("Write data Failed on port: ") + m_port;
		ok = false;
	}

	return ok;
}


bool CSerialPort::writeStxPort(const char *buffer, size_t bufferSize, bool queryWrite)
{
	char l_flowCtlr = PORT_ENQ;

	m_writeHandshake.accessIfNoLock();
	m_flowWriteAllowed = false;

	if (1 != writeSerial(&l_flowCtlr, 1)) { // writeSerial returns number written, if 0 then error.
			m_errorCode = CURI_PORT_WRITE_ERROR;
			m_errorStr = std::string("Write Failed (did not complete) on port: ") + m_port;
			return false;
	}

	readPort(false);
	if (m_writeHandshake.lockStatus() || !m_flowWriteAllowed) return false; // Did not get an ack or got a nack.
	
	if (0 == bufferSize) return true; // allows sending ENQ/ACK to get real port timing

	m_rdAll.clear(); // clearing on write, review later

	char *l_writeData = new char [bufferSize + 2];

	if (!l_writeData) { // writeSerial returns number written, if 0 then error.
		m_errorCode = CURI_PORT_MEMORY_ERROR;
		m_errorStr = std::string("Write Failed (create write buffer) on port: ") + m_port;
		return false;
	}

	l_writeData[0] = PORT_STX;
	char *p = l_writeData;
	p++;
	memcpy(p, buffer, bufferSize);
	p+= bufferSize;
	*p = PORT_ETX;
	bufferSize+=2; // local reference of copy.
	size_t wrote = writeSerial(l_writeData, bufferSize);

	delete [] l_writeData;

	bool ok = true;
	if (!wrote || (wrote != bufferSize)) { // writeSerial returns number written, if 0 then error.
		m_errorCode = CURI_PORT_WRITE_ERROR;
		m_errorStr = std::string("Write data Failed on port: ") + m_port;
		ok = false;
	}

	return ok;
}


size_t CSerialPort::writeSerial(const char *buffer, size_t bufferSize)
{
	if ((CURI_SERIAL_PORT) 0 == m_serialPort) { // lets try reopening
		if (!startPort()) {
			m_errorCode = CURI_PORT_OPEN_ERROR;
			m_errorStr = std::string("Write Failed on (unopened) port: ") + m_port;
			return 0;
		}
	}


	size_t l_written = 0;

#ifdef EXTRA_IO_DEBUG_DATA
	std::cout << "W: ";
	for (size_t i = 0; i < bufferSize; i++) {
		if (buffer[i] < 32) {
			std::cout << "<" << std::hex;
			std::cout.widen(2);
			std::cout.fill('0');
			std::cout << (int) buffer[i];
			std::cout << std::dec << ">";
		}
		else std::cout << buffer[i];
	}
	std::cout << std::endl;
#endif

#if (defined(WIN32) || defined(_WINDOWS))
	OVERLAPPED l_ov;

	if (m_portOverlapped) {
		memset(&l_ov, 0, sizeof(l_ov));
		l_ov.hEvent = CreateEvent(0, true, 0, 0);
	}

	DWORD len = 0;


	if (!::WriteFile(m_serialPort, buffer, (DWORD) bufferSize, &len, (m_portOverlapped ? &l_ov : NULL))) {
		if (m_portOverlapped) {
			if (GetLastError() == ERROR_IO_PENDING) {
				if (GetOverlappedResult(m_serialPort, &l_ov, &len, TRUE)) {
					l_written = (size_t) len;
				}
			}
		}
	}
	else 
		l_written = (size_t) len;

	if (m_portOverlapped) 
		CloseHandle(l_ov.hEvent);

#else // UNIX is much simpler
	l_written = ::write(m_serialPort, buffer, bufferSize);
#endif

	return l_written;
}

bool CSerialPort::read(std::string& data, bool bFilterUnsolicitedCommands)
{
	bool getReadFifoData = false;

	if (m_readFifo.size(bFilterUnsolicitedCommands) > 0) 
	{
		getReadFifoData = true;
	}
	else 
	{
		if (m_halfDuplex) 
		{
			if (readPort(true, bFilterUnsolicitedCommands)) 
				getReadFifoData = true;
			else 
				getReadFifoData = false; // not needed, just shows logic
		}
		else 
			getReadFifoData = true;
	}

	bool haveRead = false;
	if (getReadFifoData) 
	{
			if (m_readFifo.get(data, m_timeout, bFilterUnsolicitedCommands))
				haveRead = true;
	}

	return haveRead;
}


bool CSerialPort::readPort(bool needDataOnFifo, bool bFilterUnsolicitedCommands)
{
	char buffer[4096];
	bool dataOnFifo = false;

	bool breakout = false;
	std::string data("");

	int32_t l_timeRemaining = m_timeout;
	cmos_PrecisionTimer l_timer;
	do {
		int rdLen = readSerial(buffer, sizeof(buffer), l_timeRemaining);
		if (rdLen > 0) {
			bool l_data = false;
			breakout = validateReadData(buffer, sizeof(buffer), rdLen, l_data);
			if (breakout) {
				dataOnFifo |= l_data;
				if (needDataOnFifo && !l_data) 
					breakout = false; // was just a handshake valid data.

				if(l_data   &&   bFilterUnsolicitedCommands   &&   0 == m_readFifo.size(true))
					breakout = false;
			}
		}
		l_timer.mark();
		l_timeRemaining = m_timeout - ((l_timer.getRunTime().tv_sec*1000) + (l_timer.getRunTime().tv_usec / 1000));
		if (l_timeRemaining < 1) {
			breakout = true;
		}
	} while (!breakout);


	return dataOnFifo;
}


bool CSerialPort::run(void)
{
	char l_rdBuffer[4096];
	size_t rdLen = 0;
	bool dataOnFifo = false;

	initForRun();

	while (!stopRequested()) {
		// Moved this stxEtx check into validateReadData.
		l_rdBuffer[0] = '\0';
		// this is a thread, so just read on DEFAULT_TIMEOUT (500) milli second intervals.
		if ((rdLen = readSerial(l_rdBuffer, sizeof(l_rdBuffer), DEFAULT_TIMEOUT)) > 0) {
			validateReadData(l_rdBuffer, sizeof(l_rdBuffer), rdLen, dataOnFifo);
		}
	}

	return true;
}


bool CSerialPort::stripTermination(char *buffer, size_t bufferSize)
{
	if ((NULL == buffer) || (bufferSize < 1)|| (m_termination.length() < 1)) return false;

	char *ts = strstr(buffer, m_termination.c_str());
	if (NULL == ts) return false;
	*ts = '\0';

	return true;
}

bool CSerialPort::validateReadData(char *dataIn, size_t bufferSize, size_t dataLength, bool& dataOnFifo)
{
	dataOnFifo = false;

	if (!dataLength) return false;

	m_errorCode = 0;
	char *startOfString = dataIn;
	bool validData = false;

	if (m_stxEtx) {
    	for (size_t idx = 0; idx < dataLength; idx++, startOfString++) {
			if (PORT_ACK == *startOfString) { // write sent enq, remote replied ack
				m_flowWriteAllowed = true;
				validData = true;
				m_writeHandshake.releaseIfLock();
			}
			else if (PORT_NAK == *startOfString) { // write sent enq, remote replied nak
				m_flowWriteAllowed = false;
				validData = true;
				m_writeHandshake.releaseIfLock();
			}
			else if (PORT_ENQ == *startOfString) { // remote sent eqn, tell it we are ready, flush any buffered data
				m_rdAll.clear(); // flush
				m_testStxState = PORT_STX;
				char ack[2] = {PORT_ACK, '\0' };
				if (!writeSerial(ack, 1)) return false;

			}
			else if (PORT_STX == *startOfString) {
				if (PORT_STX == m_testStxState) m_testStxState = PORT_ETX;
				else { // no etx/enq for last/next string? flush.
					m_rdAll.clear(); // flush
					m_testStxState = PORT_NAK;
				}
			}
			else if (PORT_ETX == *startOfString) {
				if (PORT_ETX == m_testStxState) {
					m_testStxState = PORT_ACK; // resetting
					validData = true;
					size_t rdLen = m_rdAll.length();
					if (rdLen) {
						char *dataOut = new char [rdLen+2];
						if (NULL != dataOut) {
							size_t getStrLen = 0;
							memset(dataOut, 0, rdLen+2);

							// getStr will always make sure the data buffer is null terminated,
                                                        // add +1 to rdLen to allow for termination char.
							m_rdAll.getStr(dataOut, (rdLen+1), "", getStrLen); // m_termination
							stripTermination(dataOut, rdLen);
							std::string strData(dataOut);
							m_readFifo.add(strData);
							dataOnFifo = true;
							delete [] dataOut;
						}
					}
					else { // just push empty string
						std::string emptyStr("");
						m_readFifo.add(emptyStr);
						dataOnFifo = true;
					}
				}
			}
			else if (PORT_ETX == m_testStxState) {
				m_rdAll.add(startOfString, 1);
			}
		}
	}
	else { // Not STX/ETX protocol
		// Add everything to the quick buffer so we can parse with getS
		m_rdAll.add(dataIn, dataLength);

		size_t getStrLen = 0;
		bool l_push = true;
		while (m_rdAll.getStr(dataIn, bufferSize, m_termination, getStrLen)) {

			stripTermination(dataIn, getStrLen);
			l_push = true;
			validData = true;
			if (m_readBeforeWrite) {
				if (m_writeCheckStr.compare(dataIn) == 0) 
				{
					// Let the system know writes are allowed.
					l_push = false;
					m_readFifo.clear(5000, true); // new write, so clear buffer from everything but known usolicited commands

					m_writeHandshake.releaseIfLock();
				}
			}
			if (l_push) {
				std::string strData(dataIn);
				m_readFifo.add(strData);
				dataOnFifo = true;
			}
		}

	}
	return validData;
}
					
int CSerialPort::readSerial(char *buffer, size_t bufferSize, uint32_t time_ms)
{
	if ((CURI_SERIAL_PORT) 0 == m_serialPort) { // lets try reopening
		if (!startPort()) {
			m_errorCode = CURI_PORT_OPEN_ERROR;
			m_errorStr = std::string("Read Failed on (unopened) port: ") + m_port;
			return 0;
		}
	}

	if (NULL == buffer) return -999;
	memset(buffer, 0, bufferSize);

	int retVal = 0;
#if (!defined(WIN32) && !defined(_WINDOWS))
	// Real simple on UNIX, so show that first.

	if (USE_PSELECT) {
		struct timespec tv;
		tv.tv_sec = time_ms / 1000;
		tv.tv_nsec = (time_ms % 1000) * 1000000;
		fd_set l_watchFd, l_errFd;
		FD_ZERO(&l_watchFd);
		FD_ZERO(&l_errFd);
		FD_SET(m_serialPort, &l_watchFd);
		FD_SET(m_serialPort, &l_errFd);
		int selMask = pselect((1+(int)m_serialPort), &l_watchFd, NULL, &l_errFd, &tv, NULL);
		if (selMask < 0)
		    perror("pselect: ");
		else if ((selMask > 0) && (FD_ISSET(m_serialPort, &l_watchFd))) {
			do {
				retVal = ::read(m_serialPort, buffer, bufferSize);
			} while ((retVal < 1) && (EINTR == errno));
		}
	}
	else retVal = ::read(m_serialPort, buffer, bufferSize);

#else


	DWORD l_read = 0;

	OVERLAPPED ov;
	DWORD dw = 0;

	if (m_portOverlapped) {
		memset(&ov, 0, sizeof(ov));
		ResetEvent(m_readEvent);
		ov.hEvent = m_readEvent;
	}


	if (!ReadFile(m_serialPort, buffer, (DWORD) bufferSize, &l_read, (m_portOverlapped ? &ov : NULL))) {
		if (m_portOverlapped) {
			if (ERROR_IO_PENDING == GetLastError()) {
				HANDLE evtHdls[2] = {m_listenStopEvent, m_readEvent};
				if ((WAIT_OBJECT_0 + 1) == (dw = WaitForMultipleObjects(2, evtHdls, FALSE, ((time_ms < 1) ? INFINITE : time_ms)))) {
					GetOverlappedResult(m_serialPort, &ov, &l_read, TRUE);
				}
				else if (WAIT_OBJECT_0 == dw) {
					m_errorCode = 1; // COMM_SHUTDOWN;
					m_errorStr = "SHUTDOWN comms";
				}
				else if (WAIT_TIMEOUT == dw) {
					m_errorCode = 2; // COMM_TIMEOUT;
					m_errorStr = "TIMEOUT";
				}
				else {
					m_errorCode = 4; // COMM_TIMEOUT;
					m_errorStr = "PORT Failure to read while pending";
				}
			}
			else {
				m_errorCode = 3; // COMM_FAILED_READ;
				m_errorStr = "Failed read on port";
			}
		}
		else {
    		m_errorCode = 3; // COMM_FAILED_READ;
			m_errorStr = "Failed read on port";
		}
	}
	else {
		m_errorCode = 0;
		m_errorStr = "";
	}

	//	CloseHandle(ov.hEvent);
	retVal = (int) l_read;

#endif

#ifdef EXTRA_IO_DEBUG_DATA
	std::cout << "R: ";
	for (int i = 0; i < retVal; i++) {
		if (buffer[i] < 32) {
			std::cout << "<" << std::hex;
			std::cout.widen(2);
			std::cout.fill('0');
			std::cout << (int) buffer[i];
			std::cout << std::dec << ">";
		}
		else std::cout << buffer[i];
	}
	std::cout << std::endl;
#endif

//	std::cerr << "retVal: " << retVal << ", buffer: " << buffer << std::endl;

	return retVal;
}


bool CSerialPort::readBeforeWrite(const std::string& rdSeq, bool blockFirstWrite)
{
	if (m_serialPort != (CURI_SERIAL_PORT) 0) {
		m_errorCode = CURI_PORT_OPEN_ERROR;
		m_errorStr = "Port already opened, readBeforeWrite flow control setting only allowed before port is opened";
		return false;
	}
	if (rdSeq.length() > 0){
		if (!m_writeCheck.lockStatus()) m_writeCheck.access();
		if (!blockFirstWrite) m_writeCheck.release();
		m_writeCheckStr = rdSeq;
		m_readBeforeWrite = true;
		return true;
	}

	// Otherwise disable protocol
	m_readBeforeWrite = false;
	m_writeCheckStr = "";
	if (m_writeCheck.lockStatus()) m_writeCheck.release();
	return false;
}


void CSerialPort::setFilterHandler(curi::plugins::EQUIP_CMDS_FILTER* funcPtr)
{
	m_readFifo.setFilterHandler(funcPtr);
}

