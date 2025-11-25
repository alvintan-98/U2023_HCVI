#define CMOS_CURI_EXPORTS
#include <cmos_curi_platform.h>
#include <curi_utils_thread.h>
#include <cmos_PrecisionTimer.h> // For debug thread, remove later.

#include <utility> // For std::pair
#include "curi_utils_serial.h"

#include <sstream>
#include <process.h>

#define _CHECK_ASCII_CHARS_ "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789"

using namespace curi::utilities;

const std::string g_emptyStr("");

///////////////////////////////////////////////////////////////////////////
//
// These are the virtual implementations of the event class, if they
// are called, then there is no callback registered, so return false
// to leave the data on the stack for later retrival.
//


bool CSerialPortEvents::onSerialData(const std::string& data)
{
	return false;
}

bool CSerialPortEvents::onSerialData(unsigned char* reply, int len)
{
	return false;
}

///////////////////////////////////////////////////////////////////////////
//
//
//
//

void CSerialPort::common_init(void)
{

	m_listenThread.setCallback(this);
#if (defined(WIN32) || defined(_WINDOWS))
	m_serialPort = (HANDLE) NULL;

	m_threadStarted = (HANDLE) NULL;
	m_stopAll = (HANDLE) NULL;

	m_port = "COM1";
#else
	m_serialPort = NULL;
	m_port = "/dev/ttyS0";
#endif


	m__errorStr = "";
	m__errorCode = 0;

	unsigned long m_baud = 9600;
	m_parity = "NONE";
	m_bits = 8;
	m_stopBit = 1.0;
	m_termination = "\r\n";

	try {
		m_readBufferVec.clear();
	} catch (...) {}

}

CSerialPort::~CSerialPort()
{
	clearPort(true);

}

void CSerialPort::clearPort(bool shutdownPort)
{
	// stop threads
	// Release semaphores.
	// close port

	try {
		for (size_t idx = 0; idx < m_readBufferVec.size(); idx++) {
			delete [] m_readBufferVec[idx].second;
		}
		m_readBufferVec.clear();
	} catch (...) {}

}

size_t CSerialPort::size(void)
{
	// test semaphore lock and lock?
	return m_readBufferVec.size();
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

///////////////
bool CSerialPort::pop_front(std::string& data)
{
	return false;
}

bool CSerialPort::pop_wait_front(std::string& reply, unsigned long time_ms)
{
	return false;
}

bool CSerialPort::pop_wait_front(unsigned char* reply, int len, unsigned long time_ms)
{ 
	return false;
}

bool CSerialPort::sendData(const std::string& data)
{
	return false;
}

bool CSerialPort::start(void)
{
	return false;
}


void CSerialPort::threadListener( void *readerClass )
{
}

bool CSerialPort::startThreadListener(void)
{
	return false;
}

void CSerialPort::doListen(void)
{
}

bool CSerialPort::push_back(unsigned char* reply, int len)
{
	return false;
}

