/*************************************************************************\
* (c) Copyright 2018-2018 Ltx-Credence Inc, unpublished work.
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of Ltx-Credence.  All use, disclosure, and/or
*   reproduction is prohibited unless authorized in writing by an officer
*   of Ltx-Credence.  All Rights Reserved.
\*************************************************************************/

//////////////////////////////////////////////////////////////////////////////////////
//
// Author: Cheng-Wei Lee
// Module: SD1)Scope.cpp
// Created: Febuary 16, 2018
// Description:
//             Class implementation for Scope meter.
//
// History:
//            2018/02/16  -cwl- Created.
//
//////////////////////////////////////////////////////////////////////////////////////


#include <termios.h>
#include <unistd.h>
#include <stdlib.h>
#include <iostream>
#include <dlfcn.h>
#include <sys/poll.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <string.h>
#include <sys/ioctl.h>
#include <linux/usb/tmc.h>
#include <values.h>

// TesterBus header files
//#include "cosmlib/file/FileUtil.h"
#include "instrument_generic/generic/Instrument.h"
#include "testerbus/manager/TesterBusIf.h"

#define	DEBUG_ON	0
// This is defined in Centos 7.6, but we need it now.
#ifndef USBTMC488_IOCTL_READ_STB
#define USBTMC488_IOCTL_READ_STB	_IOR(USBTMC_IOC_NR, 18, unsigned char)
#endif

using namespace std;
using namespace LTXC;
using LTXC::Cosmos::MicroSecDelay;

namespace
{
   LTXC::Core::TesterBusIf testerBusIf;  //for isSimMode
};

// #include "TesterApi.h"
// extern  StiTesterApi* tester;

#include "SD1_Scope.h"

const double VECTRON_FREQUENCY = 10.0e006; 

//limit of 70Hz for DMDx (no RF option)
//limit of 3.5Hz for legacy X-series (3.5e-007) and perhaps 
//DMDx with RF option
const double VECTRON_FREQUENCY_STABILITY = 7.0e-006;

//0.5 is limit for legacy X-series
//0.3 is limit for DMDx
const double VECTRON_MAX_VOLTAGE = 0.3;  //0.5;
const double VECTRON_MIN_VOLTAGE = -0.3;  //-0.5;
const double VECTRON_VOLTAGE_TOLERANCE = 0.4; // 40%

const signed int g_FreqCntr_GPIB_addr = 3;

//this is from /vobs/dmd/system/include/hpmeter/CSCDMDInterface.h
enum ePort {port0 = 0, port1 = 1, unused = 2};

int Scope::writePort(char const cmd[])
{
	int length = strlen(cmd);  // requires that cmd is null-terminated!
	int iOut = write(m_fd, cmd, length);
	tcdrain(m_fd);   // wait for output buffer to drain

	// Allow time for the meter to process the command.
	// 300 msec delay was sufficient on a Xeon 2.4GHz 8-core CPU, and 200 msec
	// was not.  I have set the delay at 500 msec to allow plenty of margin for
	// different CPU's, meters in an unusual state, etc.  Ben, 2013-06-24.
	Cosmos::MicroSecDelay::wait(500000);   // usec

	if (iOut < length) {
		std::cout << "RackConfigurator::writePort:  write error " << errno << " " << strerror(errno) << std::endl;
	}
	return(iOut);
}


// This version of readPort always reads from the serial port (not from
// previously buffered / queued input).  The caller must allocate the
// strResponse buffer.
//   strResponse:  buffer for string to be returned to the caller.
//   iMax:         strResponse buffer size / max # chars to read.
//   simValue:     string value to return in simulation (offline).
int Scope::readPort(char *strResponse, int iMax)
{
	char buf[ 200];
	int iIn = 0;
	const unsigned int timeOut = 400;   // milliseconds

	struct pollfd pfd;
	pfd.fd = m_fd;
	pfd.events = POLLIN;
	pfd.revents  = 0;

	iIn = -1;
	strResponse [ 0 ] = '\0';

	time_t t;
	time (&t);

	for ( bool done = false ; false == done;  )
	{
	        int v(0),stb;
		if (ioctl(m_fd, USBTMC488_IOCTL_READ_STB, &stb) >= 0) { // Centos 7.6
		    int ioTmo(timeOut);
		    while ((stb & 0x10) == 0 && ioTmo-- > 0) {
			Cosmos::MicroSecDelay::wait(1000);
			ioctl(m_fd, USBTMC488_IOCTL_READ_STB, &stb);
		    }
		    v = (stb & 0x10);
		}
		else
		    v = poll ( &pfd, 1, timeOut);
		if ( v > 0 )
		{
			// Data is available
			iIn = read(m_fd, buf, sizeof( buf ) - 1);
			buf[  iIn ] = '\0';
			// std::cout << buf << std::endl;
			strcat ( strResponse, buf );
			iIn = strlen  ( strResponse );
			done = ( '\n' == strResponse[  iIn - 1 ] );
		}
		else if (v == 0)
		{
			// timeout condition
			time_t now;
			time (&now);

			done = true;
			// displayResp ( strResponse );
			strncpy(strResponse, "N/A", iMax<4?iMax:4);
			iIn = -1;
		}
		else
		{
			// Error condition
			std::cout << "Error " << errno << " when polling serial port, "
				<< strerror(errno)
				<< " file " << __FILE__ << " line " << __LINE__ << std::endl;
			done = true;
		}
	}  // for done

	return (iIn);
}

Scope::Scope()
{
    char portName[16];
    cntrType = Type_Tektronix_tps2000;

	for (int n = 0; n < 10; n++)
	{
		sprintf(portName, "/dev/usbtmc%d", n);
		// sprintf(portName, "/dev/ttyUSB%d", n); // When we use GPIB-USB converter
		m_fd = open(portName, O_RDWR);
		if (m_fd != -1)
		{
			writePort("*RST;\n");
			writePort("*IDN?\n");

			char readBuffer[256];
			int len = readPort(readBuffer, 255);
			readBuffer[255] = 0;
#			if (DEBUG_ON)
			std::cout << "len=" << len <<" buffer=" << readBuffer << std::endl;
#			endif
			if (len)
			{
				// check readBuffer content
				if (strstr(readBuffer, "TEKTRONIX,TPS2000,"))
				{
#					if (DEBUG_ON)
					std::cout << portName << " is used for testing." << std::endl;
#					endif
					m_port = n;
					m_meter_found = true;
					openPort();
   					m_nSample = 1;

					return;
				}
			}
#			if (DEBUG_ON)
			std::cout << "fd close" << std::endl;
#			endif
			close(m_fd);
			m_fd = -1;
		}
	}
	if (m_port == -1)
	{
		printf("No valid scope found\n");
		return;
	}
   
}

Scope::~Scope()
{
    closePort();
}

bool Scope::openPort()
{
	if (m_fd == -1)
	{
#		if (DEBUG_ON)
		std::cout << "CWLEE Open USB port" << std::endl;
#		endif
		char portName[16];
		// sprintf(portName, "/dev/ttyUSB%d", m_port);
		sprintf(portName, "/dev/usbtmc%d", m_port);
		m_fd = open(portName, O_RDWR);
	}
	return (m_fd);
}

void Scope::closePort()
{
    if(m_fd > 0) close(m_fd);
}

