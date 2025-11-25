//-------------------------------------------------------------------
//
// Copyright (C) 2006 Credence Systems Corporation
//
// Version: 1.0
//
// Date:   Oct 4, 2006
//
// Author: Cheng-Wei Lee
//
// Description: This file is the implementation of the Keithley 2420
//              source meter.
//
// Revision
//
//-------------------------------------------------------------------

#include "CSCK2420Meter.h"
#include <stdio.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <string.h>
#include <errno.h>
#include <assert.h>
#include <fcntl.h>
#include <string>
#include <iostream>
#include <vector>

#include <sys/poll.h>
#include <unistd.h>

using namespace std;

//**************************************************************************
//* Default constructor
//**************************************************************************
CSCK2420Meter::CSCK2420Meter( comPort portNum )
{

   m_timeOut = 5000; // read time out after 5 seconds

   openPort( portNum );

   systemReset();

}

//**************************************************************************
//* Destructor
//**************************************************************************
CSCK2420Meter::~CSCK2420Meter()
{
   closePort();
}

//**************************************************************************
//* Close serial port interface
//**************************************************************************
void
CSCK2420Meter::closePort()
{

   //int          n;

   // put meter back to local setting
   /*n =*/ writePort(":SYST:LOC\n");
   tcsetattr(m_fd,TCSANOW,&m_org_termios);
   close(m_fd);
}

//**************************************************************************
//* Open serial port interface
//* m_fd > 0  --> port open correctly
//* m_fd = -1 --> port open fail
//**************************************************************************
int
CSCK2420Meter::openPort(comPort portNumber)
{
   char           portName[64];
   struct termios tmp_termios;

   sprintf(portName,"/dev/ttyS%d",(int)portNumber);

   m_fd = open(portName,O_RDWR | O_NOCTTY | O_NDELAY);
   assert(m_fd > 0);                    // an error if m_fd is less 0
   tcgetattr(m_fd,&tmp_termios);        // get terminal attribute
   m_org_termios = tmp_termios;         // make a copy of the orignal attribe
   tcflush(m_fd,TCIFLUSH|TCOFLUSH);

   //***************************************************************
   //* Configure termial for KEITHLEY 2420...
   //* NewLine character is required for every command line.
   //***************************************************************
   tmp_termios.c_iflag = IGNPAR | ICRNL;
   // One stop bit is used
   tmp_termios.c_cflag = CS8    | CREAD | CLOCAL | HUPCL;
   tmp_termios.c_lflag = ICANON;

   cfsetospeed(&tmp_termios,B9600);     // set speed
   tcsetattr(m_fd,TCSANOW,&tmp_termios);

   return m_fd;

} // end CSCK2420Meter::openPort

//**************************************************************************
//* Write command to the instrument
//* return >= 0  --> number of characters written
//* return  = -1 --> write fail...
//**************************************************************************
int
CSCK2420Meter::writePort( const char *strCmd )
{

   int          iOut   = 0;

   iOut = write(m_fd,strCmd,strlen(strCmd));

   return iOut;

} // end CSCK2420Meter::writePort

//**************************************************************************
//* Read string from the serial port
//* return >= 0 --> number of characters read
//* return <  0 --> read failed
//**************************************************************************
int
CSCK2420Meter::readPort(char *strResponse, int iMax)
{
    char          buf[ 200];
    int           iIn   = 0;

    struct pollfd pfd;

    pfd.fd           = m_fd;
    pfd.events       = POLLIN;
    pfd.revents      = 0;

    iIn              = -1;
    strResponse[ 0 ] = '\0';

    time_t t;
    time (&t);

    for ( bool done = false ; false == done;  ) {
	int v = poll ( &pfd, 1, m_timeOut);
	if ( v > 0 ) {
	    iIn = read(m_fd, buf, sizeof( buf ) - 1);
	    buf[  iIn ] = '\0';
	    strcat ( strResponse, buf );
	    iIn = strlen( strResponse );
            if (iIn > 0) done = true;
	} else {
	    time_t now;
	    time (&now);
	    /*cout << "Keithley Source Meter timed out after waiting for "
		 << difftime ( now, t)
		 << " seconds. The read status = "
		 << v << endl;*/

	    iIn = -1;
	    done = true;
	}
    }

    return (iIn);
}

//**************************************************************************
//*
//**************************************************************************
int
CSCK2420Meter::checkMeterModel(void)
{

   char         name[256];

   writePort("*IDN?\n");
   tcdrain(m_fd);
   memset(name, 0, sizeof(name));
   if (readPort(name, sizeof(name)) <= 0) return(0);

   if (strncmp(name, "KEITHLEY INSTRUMENTS INC.,MODEL 2420,", 37) == 0) {
       return(1);
   }
   else {
       return(0);
   }

}

//**************************************************************************
//*
//**************************************************************************
int
CSCK2420Meter::systemReset(void)
{

   if (writePort(":SYST:REM; *RST; *CLS\n" ) > 0) return(1);
   else                                          return(0);

}

//**************************************************************************
//*
//**************************************************************************
int
CSCK2420Meter::setTermRear(void)
{

   if (writePort(":ROUT:TERM REAR\n" ) > 0) return(1);
   else                                     return(0);

}

//**************************************************************************
//*
//**************************************************************************
int
CSCK2420Meter::setOutputEnable(void)
{

   if (writePort(":OUTP:STAT On\n") > 0)        return(1);
   else                                         return(0);

}

//**************************************************************************
//*
//**************************************************************************
int
CSCK2420Meter::setOutputDisable(void)
{

   if (writePort(":OUTP:STAT OFF\n") > 0)       return(1);
   else                                         return(0);

}

//**************************************************************************
//*
//**************************************************************************
int
CSCK2420Meter::setAutoZeroOff(void)
{

   if (writePort(":SYST:AZER OFF\n") > 0)      return(1);
   else                                        return(0);

}


//**************************************************************************
//*
//**************************************************************************
int
CSCK2420Meter::setCurrentAutoRangeOff(void)
{

   if (writePort(":SOUR:CURR:RANG:AUTO 0\n") > 0)      return(1);
   else                                                return(0);

}


//**************************************************************************
//*
//**************************************************************************
int
CSCK2420Meter::setSourceCurrentOn(void)
{

   // Delay 3 ms, it may not be necessary
   writePort(":SOUR:DEL 0.003\n");

   if (writePort(":SOUR:FUNC CURR\n") > 0)      return(1);
   else                                         return(0);

}

//**************************************************************************
//*
//**************************************************************************
int
CSCK2420Meter::setSourceCurrentFixed(void)
{

   if (writePort(":SOUR:CURR:MODE FIX\n") > 0)      return(1);
   else                                             return(0);

}


//**************************************************************************
//*
//**************************************************************************
int
CSCK2420Meter::setSenseVoltOn(void)
{

   if (writePort(":SENS:VOLT:RANG:AUTO ON\n") > 0)      return(1);
   else                                                 return(0);

   if (writePort(":SENS:FUNC VOLT\n") > 0)              return(1);
   else                                                 return(0);

   if (writePort(":FORM:ELEM VOLT\n") > 0)              return(1);
   else                                                 return(0);

   if (writePort(":DISP:DIG 5\n") > 0)                  return(1);
   else                                                 return(0);

}


//**************************************************************************
//*
//**************************************************************************
int
CSCK2420Meter::setSourceCurrentVal(float current, int range)
{

   char         str[100];
   const float  meter_range[8] =
#if (1)
                { 0.000002, 0.000008, 0.000032, 0.000128,
                  0.000512, 0.002000, 0.008000, 0.032000  };
#else
                { 10E-8, 10E-8, 32E-6, 128E-6, 512E-6, 2E-3, 8E-3, 32E-3  };
#endif

   sprintf(str, ":SOUR:CURR:RANG %e\n", meter_range[range]);
   if (writePort(str) <=  0)    return(0);

   sprintf(str, ":SOUR:CURR %e\n", current);
   if (writePort(str) > 0)      return(1);
   else                         return(0);

}

//**************************************************************************
//*
//**************************************************************************
int
CSCK2420Meter::setProtectVoltageVal(float voltage)
{

   char         str[100];

   sprintf(str, ":SENS:VOLT:PROT %e\n", voltage);

   if (writePort(str) > 0)      return(1);
   else                         return(0);

}
