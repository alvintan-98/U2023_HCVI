#include <cmos_curi_platform.h>
#include <curi_utils_thread.h>
#include <curi_utils_stack.h>

#include "curi_utils_serial.h"

#if (defined(WIN32) || defined(_WINDOWS))
#define CLOSE_SERIAL(s)		CloseHandle(s)
#else
#define CLOSE_SERIAL(s)     close(s)

#include <unistd.h>
#include <sys/termios.h>
#include <sys/ioctl.h>

#endif

#define PORT_ENQ 0x05
#define PORT_ACK 0x06
#define PORT_STX 0x02
#define PORT_ETX 0x03
#define PORT_NAK 0x0F


using namespace curi::utilities;

const std::string g_emptyStr("");

///////////////////////////////////////////////////////////////////////////
//
//
//
//

void CSerialPort::common_init(void)
{

	m_serialPort = (CURI_SERIAL_PORT) 0;

#if (defined(WIN32) || defined(_WINDOWS))
	m_listenStopEvent = CreateEvent(NULL, TRUE, FALSE, NULL);
#else
	m_listenStopEvent = (CURI_SERIAL_EVENT) 0;
#endif
	m_stopStackRead = false;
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

}

CSerialPort::~CSerialPort()
{
	clearPort(true);
	stopPort();

}
void CSerialPort::clearPort(bool shutdownPort)
{
	// stop threads
#if (defined(WIN32) || defined(_WINDOWS))
    if (shutdownPort) SetEvent(m_listenStopEvent);
#else
#endif
    char buffer[4096];
    unsigned bufferSize = sizeof(buffer); 
    unsigned readLen = 0;
    while (m_readStack.pop(buffer, bufferSize, readLen, 1));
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

bool CSerialPort::startPort(void)
{
	bool ok = true;
	if (m_serialPort != (CURI_SERIAL_PORT) 0) return true; // already opened.

#if (defined(WIN32) || defined(_WINDOWS))
       m_serialPort = CreateFile(m_port.c_str(),
                                                        GENERIC_READ|GENERIC_WRITE,
                                                        0,
                                                        NULL,
                                                        OPEN_EXISTING,
                                                        FILE_FLAG_OVERLAPPED,
                                                        NULL);

//                                                      FILE_ATTRIBUTE_NORMAL|FILE_FLAG_NO_BUFFERING,


        if (m_serialPort == INVALID_HANDLE_VALUE) {
                m_errorCode = GetLastError();
                m_errorStr = "Failed to create top level serial port";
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
        l_to.ReadIntervalTimeout= MAXDWORD;

        if(!SetCommTimeouts(m_serialPort,&l_to ))
        {
                m_errorCode = GetLastError();
                m_errorStr = "Failed to set serial port timeout settings";
                CloseHandle(m_serialPort);
                m_serialPort = NULL;
                return false;
        }
        if (!SetCommMask(m_serialPort, EV_RXCHAR)) {
                m_errorCode = GetLastError();
                m_errorStr = "Failed to set serial port read event settings";
                CloseHandle(m_serialPort);
                m_serialPort = NULL;
                return false;
        }


        if (ok) ok = m_readThread.start();

        if (!ok) {
                m_errorCode = -1;
                m_errorStr = "Failed to start listening thread";
                CloseHandle(m_serialPort);
                m_serialPort = NULL;
        }

#else
        m_serialPort = open(m_port.c_str(), O_RDWR | O_NOCTTY | O_NDELAY);

		if (!m_serialPort) {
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
		l_tDes.c_cc[VTIME] = 1; // Time to wait per char in 10th sec, this is port blocking, not stack wait time.

		if (ioctl(m_serialPort, TCSETA, &l_tDes) < 0) {
			m_errorCode = -2;
			m_errorStr = std::string("Unable to set IO Control Structure for port: ") + m_port;
			close(m_serialPort);
			m_serialPort = 0;
			return false;
		}



		if (ok) ok = m_readThread.start();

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
	// Call the thread stop function, it will in turn call stopped() which can
	// be used for cleanups
	return m_readThread.stop();
}
bool CSerialPort::stopped(void)
{
	CLOSE_SERIAL(m_serialPort);
	m_serialPort = (CURI_SERIAL_PORT) 0;
	return true;
}

size_t CSerialPort::write(const char *buffer, size_t bufferSize)
{
	if (!buffer) {
		m_errorCode = CURI_PORT_MEMORY_ERROR;
		m_errorStr = std::string("Write failed, NULL pointer passed as data reference: ") + m_port;
		return 0;
	}

	if (m_readBeforeWrite) {
		if (m_writeCheck.lockStatus()) { // read sequence did not find one, so do a read
			// Sleep for 100 ms to see if reader thread will release protocol
			std::string m_tmpRd(""); // We did not already have the lock release
			m_readStack.peek(m_tmpRd, 100); // , so use peek as a timed wait.
			if (m_writeCheck.lockStatus()) { // Still no write allowed char, return false.
				m_errorCode = CURI_PORT_WRITE_ERROR;
				m_errorStr = std::string("Write Failed (Timeout waiting for :") +m_writeCheckStr + std::string(") on port: ") + m_port;
				return false;
			}
		}
		// We have write allowed sequence, reset lock for later use.
		m_writeCheck.access();
	}


	static char l_buf[4096];
	char *l_writeData = (char *) buffer; // for stx/etx this will be changed to include protocol.
	bool l_createTempBuf = false;

	char l_flowCtlr = PORT_ENQ;
	if (m_stxEtx) {
		if (!writeSerial(&l_flowCtlr, 1)) { // writeSerial returns number written, if 0 then error.
			m_errorCode = CURI_PORT_WRITE_ERROR;
			m_errorStr = std::string("Write Failed (did not complete) on port: ") + m_port;
			return 0;
		}

		size_t rdLen = read(l_buf, 1, 500);
		if (!rdLen || (l_buf[0] != PORT_ACK)) { // No reply to ENQ within 500ms or ACK
			m_errorCode = CURI_PORT_WRITE_ERROR;
			m_errorStr = std::string("Write protocol (ACK) failed on port: ") + m_port;
			return 0;
		}

		if ((bufferSize+2) < sizeof(l_buf)) {
			l_writeData = l_buf;
		}
		else {
			l_createTempBuf = true;
			l_writeData = new char [bufferSize + 2];
			if (!l_writeData) { // writeSerial returns number written, if 0 then error.
				m_errorCode = CURI_PORT_MEMORY_ERROR;
				m_errorStr = std::string("Write Failed (create write buffer) on port: ") + m_port;
				return 0;
			}
		}
		l_writeData[0] = PORT_STX;
		char *p = l_writeData;
		p++;
		memcpy(p, buffer, bufferSize);
		p+= bufferSize;
		*p = PORT_ETX;
		bufferSize+=2; // local reference of copy.

	}

	size_t wrote = writeSerial(l_writeData, bufferSize);
	if (!wrote || (wrote != bufferSize)) { // writeSerial returns number written, if 0 then error.
		m_errorCode = CURI_PORT_WRITE_ERROR;
		m_errorStr = std::string("Write data Failed on port: ") + m_port;
	}

	if (l_createTempBuf) delete l_writeData;

	return wrote;
}

size_t CSerialPort::write(const std::string& data)
{
	// If we get a std::string, then add the terminiation and pass onto write char buf
	std::string l_termData = data;
	l_termData += m_termination;
	return write(l_termData.c_str(), l_termData.length());
}

size_t CSerialPort::writeSerial(const char *buffer, size_t bufferSize)
{
	size_t l_written = 0;

	if (!m_serialPort) {
		m_errorCode = CURI_PORT_OPEN_ERROR;
		m_errorStr = std::string("Write Failed on (unopened) port: ") + m_port;
		return 0;
	}


#if (defined(WIN32) || defined(_WINDOWS))
	OVERLAPPED l_ov;

	memset(&l_ov, 0, sizeof(l_ov));
	l_ov.hEvent = CreateEvent(0, true, 0, 0);

	DWORD len = 0;
	if (!WriteFile(m_serialPort, buffer, (DWORD) bufferSize, &len, &l_ov)) {
		if (GetLastError() == ERROR_IO_PENDING) {
			if (GetOverlappedResult(m_serialPort, &l_ov, &len, TRUE)) {
				l_written = (size_t) len;
			}
		}
	}
	CloseHandle(l_ov.hEvent);

#else // UNIX is much simpler
	l_written = ::write(m_serialPort, buffer, bufferSize);
#endif

	return l_written;
}

size_t CSerialPort::read(char *buffer, size_t bufferSize, unsigned long wait_ms)
{
	size_t readLen = 0;
	return (m_readStack.pop(buffer, bufferSize, readLen, wait_ms) ? readLen : 0 );
}

size_t CSerialPort::read(std::string& data, unsigned long wait_ms)
{
	size_t readLen = 0;
	bool breakout = false;
	while (!breakout && !m_stopStackRead) { // put in stop event here also.
		if (m_readStack.pop(data, wait_ms)) {
			if (m_termination.length() > 0) {
				size_t termPos = data.find(m_termination);
				if (termPos != std::string::npos) { 
					// Generally this will only find special case termninations as
					// \r & \n would have already be removed by the CDataStack class.
					data = data.substr(0, termPos);
				}
			}
			readLen = data.length();
			breakout = true;
		}
		else if (wait_ms) breakout = true; // Failed read, but timeout occoured.
	}
	return readLen;
}

void CSerialPort::stopRequestedEvent(void)
{
#if (defined(WIN32) || defined(_WINDOWS))
    // trigger stop event as serial port read is using this for
	// breakout read conditions.
    SetEvent(m_listenStopEvent);
#endif
    m_stopStackRead = true;
}

bool CSerialPort::run(void)
{
	char l_rdBuffer[1024];
	size_t rdLen = 0;
	bool l_haveStx = false;

#if (defined(WIN32) || defined(_WINDOWS))
	ResetEvent(m_listenStopEvent);
#endif

	m_stopStackRead = false;
	m_rdAll.clear();

	while (!stopRequested()) {
// Moved this stxEtx check into validateReadData.
#if 0
		if (m_stxEtx && !l_haveStx) {
			rdLen = readSerial(l_rdBuffer, 1);
			if ((rdLen != 1) || (l_rdBuffer[0] != PORT_ENQ)) continue;
			l_rdBuffer[0] = PORT_ACK;
			if (!writeSerial(l_rdBuffer, 1)) continue;
		}
#endif
		if ((rdLen = readSerial(l_rdBuffer, sizeof(l_rdBuffer))) != 0) {
			validateReadData(l_rdBuffer, sizeof(l_rdBuffer), rdLen, l_haveStx);
			if (m_errorCode != 0) { // If we get an error, cleanup.
				l_haveStx = false;
				m_rdAll.clear();
			}
		}
	}

	return true;
}


bool CSerialPort::validateReadData(char *buffer, size_t bufferSize, size_t rdLen, bool& haveStx)
{
	if (!rdLen) return false;
	m_errorCode = 0;
        char *startOfString = buffer;
	if (m_stxEtx) {
		if (*startOfString == PORT_ACK) {
			m_readStack.push(startOfString, 1);
			if (rdLen == 1) return true;
			startOfString++;
			rdLen--;
		}
		if (*startOfString == PORT_ENQ) {
			char ack[2] = {PORT_ACK, '\0' };
			if (!writeSerial(ack, 1)) return false;
			if (rdLen == 1) return true;
			startOfString++;
			rdLen--;
		}
		if (!haveStx) { // First read, so verify STX Char.
			if (startOfString[0] != PORT_STX) return false; 
			startOfString++;
			rdLen--;
			haveStx = true;
			
		}
		if (startOfString[rdLen-1] == PORT_ETX) {
			rdLen--; // To remove ETX
			startOfString[rdLen] = '\0';
			m_rdAll.add(startOfString, rdLen);
			haveStx = false; // read the complete string.
		}
		else {
			m_rdAll.add(startOfString, rdLen);
			return false;
		}
	}
	else m_rdAll.add(startOfString, rdLen);

	// if we get to here, then STX/ETX has been completed or
	// the data to be tested is in the m_rdAll buffer.

        char l_getStrBuf[4096];
        size_t l_bufLen = sizeof(l_getStrBuf);
	bool valData = false;
	bool l_pushBuffer = true;
        size_t getStrLen = 0;
        while (m_rdAll.getStr(l_getStrBuf, l_bufLen, m_termination, getStrLen)) {
	    l_pushBuffer = true;
	    if (m_readBeforeWrite) {
		if (m_writeCheckStr.compare(l_getStrBuf) == 0) {
			// Let the system know writes are allowed.
			if (m_writeCheck.lockStatus()) m_writeCheck.release();
			l_pushBuffer = false;
		}
            }
	    if (getStrLen && l_pushBuffer) { // check getStrLen in case multile terminations were sent
	 	m_readStack.push(l_getStrBuf, getStrLen);
		valData = true;
	    }
        }
	return valData;
}

size_t CSerialPort::readSerial(char *buffer, size_t bufferSize)
{
#if (!defined(WIN32) && !defined(_WINDOWS))
// Real simple on UNIX, so show that first.
	return ::read(m_serialPort, buffer, bufferSize);
#else

	HANDLE evtHdls[2];
	DWORD evt;

	OVERLAPPED l_oEvt;
	memset(&l_oEvt, 0, sizeof(l_oEvt));
	l_oEvt.hEvent = CreateEvent(0, true, 0, 0);

	OVERLAPPED ov;

	memset(&ov, 0, sizeof(ov));
	ov.hEvent = CreateEvent(NULL, TRUE, FALSE, NULL);

	evtHdls[0] = m_listenStopEvent;

	size_t rdLen = 0;
	bool l_didSomeRead = false;

	do {
		WaitCommEvent(m_serialPort, &evt, &ov);
		evtHdls[1] = ov.hEvent;
		DWORD dwWait = WaitForMultipleObjects(2, evtHdls, FALSE, INFINITE);
		switch (dwWait) {
		case WAIT_OBJECT_0 : // m_listenStopEvent raised, so breakout through stopRequested()
			l_didSomeRead = true; // allow breakout for cleanups.
				break;
		case WAIT_OBJECT_0 + 1 :
			{
				DWORD whichEvt;
				if (GetCommMask(m_serialPort, &whichEvt)) {
//					if (EV_TXEMPTY == whichEvt) {
//						ResetEvent(ov.hEvent); // For writes, so ignore and reset
//					}
//					else if (EV_RXCHAR == whichEvt) { }
					if (EV_RXCHAR == whichEvt) {
						ResetEvent(l_oEvt.hEvent);
						DWORD l_read = 0;
						if (!ReadFile(m_serialPort, buffer, (DWORD) bufferSize, &l_read, &l_oEvt)) {
							if (ERROR_IO_PENDING == GetLastError()) {
								if (GetOverlappedResult(m_serialPort, &l_oEvt, &l_read, FALSE) == 0) {
									l_didSomeRead = true;
								}
							}
						} else l_didSomeRead = true;
						if (l_didSomeRead) rdLen = (size_t) l_read;
						else rdLen = 0;
					}
				}
				ResetEvent(ov.hEvent);
			}
		}
	} while (!l_didSomeRead);

	CloseHandle(l_oEvt.hEvent);
	CloseHandle(ov.hEvent);

	return rdLen;
#endif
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
