/*************************************************************************\
* (c) Copyright 2012-2017 Ltx-Credence Inc, unpublished work.
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of Ltx-Credence.  All use, disclosure, and/or
*   reproduction is prohibited unless authorized in writing by an officer
*   of Ltx-Credence.  All Rights Reserved.
\*************************************************************************/

//////////////////////////////////////////////////////////////////////////////////////
//
// Author: Michael P. Bruno
// Module: FreqCntr.cpp
// Created: January 17, 2012
// Description:
//             Class implementation for FreqCntr.
//
// History:
//            2012/01/17  -mpb- Created.
//            2012/03/05  -mpb- SPR 141309 - Update for Unison.
//            2017/06/28  -cwl- Add support for USB interface.
//
//////////////////////////////////////////////////////////////////////////////////////

#include "Unison.h"                                 // Needed by SYSTEM.h

#include <termios.h>
#include <unistd.h>
#include <stdlib.h>
#include <iostream>
#include "gpib_wrapper.h"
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

#include "UDSDiagSupport.h"
#include "TesterApi.h"
extern  StiTesterApi* tester;

#include "FreqCntr.h"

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

int FreqCntr::writePort(char const cmd[])
{
	if (m_usb_on) // Use USB	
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
	else		// Use GPIB
	{
	    if(m_device < 0)
		{
			printf(">>>ERROR<<< FreqCntr::writePort m_device < 0\n");
			return false;
		}
    
		return ibwrt(m_device, (void*)cmd, strlen(cmd));
	}
}



// This version of readPort always reads from the serial port (not from
// previously buffered / queued input).  The caller must allocate the
// strResponse buffer.
//   strResponse:  buffer for string to be returned to the caller.
//   iMax:         strResponse buffer size / max # chars to read.
//   simValue:     string value to return in simulation (offline).
int FreqCntr::readPort(char *strResponse, int iMax)
{
	if (m_usb_on)	// Use USB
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
				// if (iIn >= iMax)
				// {
				// 		done = true;
				// 		strResponse[iIn - 1] = '\n';
				// }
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
	else // Use GPIB
	{
	    if(m_device < 0)
		    return false;
		int ret = ibrd(m_device,strResponse,iMax);
		strResponse[iMax] = '\0';
		return ret;  
	}
}

FreqCntr::FreqCntr(signed int gpibAddr)
{
    // DCVAPI::DiagSupportAPI::GetCharParameter("USB_port", m_usb_on);
	instrAddr = (gpibAddr == -1) ? g_FreqCntr_GPIB_addr : gpibAddr;
	cntrType = Type_NoType;

	//Begin non-x-series stuff
	m_device = -1;
	m_meter_found = false;
	ePort portNum = port0;
	//   reset();  //reset meter
	bool gpib_used = openPort(portNum, instrAddr, 0, 13);
	if (gpib_used)
	{
		m_nSample = 1;
		m_usb_on = false;
		m_meter_found = true;
		return;
	}

	// Search of the USB port for connected Frequency Counter 
	portNum = unused;
	char portName[16];
	m_port = -1;
	m_usb_on = true;
#	if (DEBUG_ON)
	std::cout << "Start..." << std::endl;
#	endif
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
				if (strstr(readBuffer, "53220A"))
				{
#					if (DEBUG_ON)
					std::cout << portName << " is used for testing." << std::endl;
#					endif
					m_port = n;
					m_meter_found = true;
					openPort(portNum, instrAddr, 0, 13);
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
		m_usb_on = false;
		// printf("No freq counter meter found\n");
		return;
	}
   
}

FreqCntr::~FreqCntr()
{
    closePort();
}

/**
  *	Open connection to the meter
  *
  *	\param	int boardindex:	PCI GPIB card in the PC
  *	\param	int pad:        Primary address     (default: 22)
  *	\param	int sad:        Secundary address   (default: 0 (= NA))
  *	\param	int tmo:        Time out value      (default: 13)
  *
  *	\return	bool:	true when meter is found and connected
  */
bool FreqCntr::openPort(int boardindex, int pad, int sad, int tmo)
{
	if (boardindex == 2) // Use USB
	{
		if (m_fd == -1)
		{
#			if (DEBUG_ON)
			std::cout << "CWLEE Open USB port" << std::endl;
#			endif
			char portName[16];
			// sprintf(portName, "/dev/ttyUSB%d", m_port);
			sprintf(portName, "/dev/usbtmc%d", m_port);
			m_fd = open(portName, O_RDWR);
		}

		return (m_fd);
	}
	else // Use GPIB
	{
    	if (testerBusIf.isSimMode()) {
			m_device = -1;
			return true;
		}

		if(m_device >=0)
			closePort();

#		if (DEBUG_ON)
		std::cout << "Open GPIB port" << std::endl;
#		endif
		m_device = ibdev(boardindex,pad,sad,tmo,1,REOS | XEOS | '\n');

		if(m_device < 0)
		{
#			if (DEBUG_ON)
			std::cout << "GPIB port open failed." << std::endl;
#			endif
			return false;
		}

		return true;
	}
}

/**
  *	Close GPIB port
  *
  */
void FreqCntr::closePort()
{
	if (m_usb_on)
	{
    	if(m_fd > 0) close(m_fd);
	}
	else
	{
		if(m_device >= 0) ibonl(m_device,0);
	}
}

bool FreqCntr::Init()
{

   if (!m_meter_found)
   {
	   return false;
   }

   if (testerBusIf.isSimMode())
      return true;

   char	recBuf[80];
   char	*str_found;

   recBuf[0] = 0x00;

   writePort("*IDN?");

   readPort(recBuf, 80);
//   printf(">>>DEBUG<<< FreqCntr::Init read back %s\n", recBuf);

   str_found = strstr (recBuf, "53132A");

   if ((str_found = strstr (recBuf, "53132A")) != NULL)
   {
      //printf(">>>DEBUG<<< FreqCntr::Init found instrument %s\n", str_found);
      //We found a type HP53132A counter
      cntrType = Type_HP_53132A;

      writePort("*RST");
      writePort("*CLS");
      writePort("*SRE 0");
      writePort("*ESE 0");
      writePort(":STAT:PRES");

      writePort(":INPut:COUPling AC");

      writePort(":INPut:IMPedance 50");

      // abort the current measurement
      writePort(":ABOR;:INIT:CONT OFF");

      return true;
   }
   else if ((str_found = strstr (recBuf, "53220A")) != NULL)
   {
      //printf(">>>DEBUG<<< FreqCntr::Init found instrument %s\n", str_found);
      //We found a type Agilent 53220A counter
      cntrType = Type_Agilent_53220A;

      writePort("*RST");

      writePort("*CLS");
      writePort("*SRE 0");
      writePort("*ESE 0");
      writePort("STAT:PRES");

      writePort("INP:COUP AC");

      writePort("INP:IMP 50");

      // abort the current measurement
      writePort("ABOR");

      return true;
   }
   else
   {
       std::cout << "Frequency meter 53220A/53132A is not found, abort" << std::endl;
   }

   return false;
}


void FreqCntr::Busy_Check()
{
   MicroSecDelay::wait(2000000);  //wait 2sec
}

bool FreqCntr::Freq_Meas()
{
   char recBuf[256] = "";
   char dlogString[40];
   double measFreq;
   double freqError;

   if (!testerBusIf.isSimMode()) {
      if (cntrType == Type_HP_53132A)
      {
         writePort(":FUNC 'FREQ 1'");
         writePort(":READ?");
      }
      else if (cntrType == Type_Agilent_53220A)
      {
         writePort("MEAS:FREQ?");
      }
      else
         return(false);
   }

   Busy_Check();

   readPort(recBuf, 256);

   sscanf( recBuf, "%lf", &measFreq);

   freqError = VECTRON_FREQUENCY - measFreq;

   // default limits:
   double exp = 0.0;
   double hi  = VECTRON_FREQUENCY * VECTRON_FREQUENCY_STABILITY;
   double low = -1.0 * hi;

   const std::string &systemConfig(testerBusIf.getSystemConfiguratorName());
#  if (DEBUG_ON)
   std::cout << "sysconfig=" << systemConfig << std::endl;
#  endif
   // bool systemHasRF32 	= false;
   BoolS validSlot		= false;
   //    testID     Limits used
   //   xxxx0000 = compiled-in default limits
   //   xxxx0010 = Xseries
   //   xxxx0020 = DMDx
   //   xxxx0030 = DMDx with RF32
   int testID = 0;
   if (systemConfig == "Xseries") {
      if (DiagSupportLib::GetTaskLimits("XSLimits_CheckOscFreq", exp, low, hi, exp, low, hi)) {
         testID = 10;
      }
   }
   else if (systemConfig == "PHX") {
      StringS1D	hwType = SYS.GetHardwareType( 20, validSlot );
#  if (DEBUG_ON)
      std::cout << "HWType=" << hwType << std::endl;
#  endif
      // systemHasRF32 = ( validSlot && hwType == "RF32_BRICK" );  // Old name
      // systemHasRF32 = ( validSlot && hwType == "RF32" );
      if (( validSlot && hwType == "RF32_BRICK" ) || ( validSlot && hwType == "RF32" ))
      {
         if (DiagSupportLib::GetTaskLimits("DMDXRFLimits_CheckOscFreq", exp, low, hi, exp, low, hi)) {
            testID = 30;
         }
      }
      else
      {
         if (DiagSupportLib::GetTaskLimits("DMDXLimits_CheckOscFreq", exp, low, hi, exp, low, hi)) {
            testID = 20;
         }
      }
   }

   sprintf(dlogString, "Value = 10MHz - measured frequency");
   if (testerBusIf.isSimMode())
      freqError = (low + hi) / 2.0;
   bool status = tester->DLog(testID, "Freq error", freqError, low, hi, U_Hz, dlogString, TR_NO_INT, TR_NO_INT); // TR_NO_INT = No slot, No channel

   return(status);
}


bool FreqCntr::Max_Voltage_Meas()
{
   char recBuf[256] = "";
   char dlogString[40];
   double measVoltage;

   if (!testerBusIf.isSimMode()) {
      if (cntrType == Type_HP_53132A)
      {
         writePort("CONFigure:VOLTage:MAXimum");
         writePort(":READ?");
      }
      else if (cntrType == Type_Agilent_53220A)
      {
         writePort("INP:LEV:MAX?");
      }
      else
         return(false);
   }

   Busy_Check();
 
   readPort(recBuf, 256);

   sscanf( recBuf, "%lf", &measVoltage);

   // default limits:
   double exp = VECTRON_MAX_VOLTAGE;
   double hi  = VECTRON_MAX_VOLTAGE + (VECTRON_MAX_VOLTAGE * VECTRON_VOLTAGE_TOLERANCE);
   double low = VECTRON_MAX_VOLTAGE - (VECTRON_MAX_VOLTAGE * VECTRON_VOLTAGE_TOLERANCE);

   const std::string &systemConfig(testerBusIf.getSystemConfiguratorName());
   int testID = 0;
   if (systemConfig == "Xseries") {
      DiagSupportLib::GetTaskLimits("XSLimits_CheckMaxVolt", exp, low, hi, exp, low, hi);
      testID = 10;
   }
   else if (systemConfig == "PHX") {
      DiagSupportLib::GetTaskLimits("DMDXLimits_CheckMaxVolt", exp, low, hi, exp, low, hi);
      testID = 20;
   }

   sprintf(dlogString, "Expect = %2.2fV", exp);
   if (testerBusIf.isSimMode())
      measVoltage = exp;
   bool status = tester->DLog(testID, "Maximum Voltage", measVoltage, low, hi, U_V, dlogString, TR_NO_INT, TR_NO_INT);

   return(status);
}


bool FreqCntr::Min_Voltage_Meas()
{
   char recBuf[256] = "";
   char dlogString[40];
   double measVoltage;

   if (!testerBusIf.isSimMode()) {
      if (cntrType == Type_HP_53132A)
      {
         writePort("CONFigure:VOLTage:MINimum");
         writePort(":READ?");
      }
      else if (cntrType == Type_Agilent_53220A)
      {
         writePort("INP:LEV:MIN?");
      }
      else
         return(false);
   }

   Busy_Check();

   readPort(recBuf, 256);

   sscanf( recBuf, "%lf", &measVoltage);

   // default limits:
   double exp = VECTRON_MIN_VOLTAGE;
   double hi  = VECTRON_MIN_VOLTAGE + (VECTRON_MIN_VOLTAGE * VECTRON_VOLTAGE_TOLERANCE);
   double low = VECTRON_MIN_VOLTAGE - (VECTRON_MIN_VOLTAGE * VECTRON_VOLTAGE_TOLERANCE);

   const std::string &systemConfig(testerBusIf.getSystemConfiguratorName());
   int testID = 0;
   if (systemConfig == "Xseries") {
      if (DiagSupportLib::GetTaskLimits("XSLimits_CheckMinVolt", exp, low, hi, exp, low, hi)) {
         testID = 10;
      }
   }
   else if (systemConfig == "PHX") {
      if (DiagSupportLib::GetTaskLimits("DMDXLimits_CheckMinVolt", exp, low, hi, exp, low, hi)) {
         testID = 20;
      }
   }

   sprintf(dlogString, "Expect = %2.2fV", exp);
   if (testerBusIf.isSimMode())
      measVoltage = exp;
   bool status = tester->DLog(testID, "Minimum Voltage", measVoltage, low, hi, U_V, dlogString, TR_NO_INT, TR_NO_INT);

   return(status);
}


