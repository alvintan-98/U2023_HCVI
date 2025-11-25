/*************************************************************************\
* (c) Copyright 2012-2013 Ltx-Credence Inc, unpublished work.
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of Ltx-Credence.  All use, disclosure, and/or
*   reproduction is prohibited unless authorized in writing by an officer
*   of Ltx-Credence.  All Rights Reserved.
\*************************************************************************/

//////////////////////////////////////////////////////////////////////////////////////
//
// Author: Michael P. Bruno
// Module: DcvFreqCntr.cpp
// Created: January 17, 2012
// Description:
//             Class implementation for DcvFreqCntr.
//
// History:
//            2012/01/17  -mpb- Created.
//            2012/03/05  -mpb- SPR 141309 - Update for Unison.
//            2014/03/20  B.White  Renamed and adapted for use in libdiags.so
//
//////////////////////////////////////////////////////////////////////////////////////

//#include "/vobs/idrivers/system/apps/SYSTEM.h"                            // for SYS.InventoryUnitPresent()

#include <unistd.h>
#include <stdlib.h>
#include <iostream>
#include "gpib_wrapper.h"
#include <dlfcn.h>

// TesterBus header files
//#include "cosmlib/file/FileUtil.h"
#include "instrument_generic/generic/Instrument.h"
#include "testerbus/manager/TesterBusIf.h"

using namespace std;
using namespace LTXC;
using LTXC::Cosmos::MicroSecDelay;

namespace
{
   LTXC::Core::TesterBusIf testerBusIf;  //for isSimMode

    const int DEBUG_PRINT = 0;
};

//#include "/vobs/testscape/Source/IDrivers/TesterApi.h"
// TODO:  no absolute path names for header files!


#include "DcvFreqCntr.h"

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
enum ePort {port0 = 0, port1 = 1};

DcvFreqCntr::DcvFreqCntr(signed int gpibAddr)
{
    if (Core::TesterBusIf().getSystemTypeName() == "VTAP")//Vtap does not support the GPIB Driver
      return;

   instrAddr = (gpibAddr == -1) ? g_FreqCntr_GPIB_addr : gpibAddr;
   cntrType = Type_NoType;

   if (DEBUG_PRINT)
       printf(">>>DEBUG<<< DcvFreqCntr::DcvFreqCntr -- GPIB addr = %d\n", instrAddr);
   //Begin non-x-series stuff

   m_device = -1;
   ePort portNum = port0;
   openPort(portNum, instrAddr, 0, 13);

//   reset();  //reset meter

   m_nSample = 1;

}

DcvFreqCntr::~DcvFreqCntr()
{
    if (Core::TesterBusIf().getSystemTypeName() == "VTAP")//Vtap does not support the GPIB Driver
      return;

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
int DcvFreqCntr::openPort(int boardindex, int pad, int sad, int tmo)
{
   if (Core::TesterBusIf().getSystemTypeName() == "VTAP")//Vtap does not support the GPIB Driver
     return 0;

    if (testerBusIf.isSimMode()) {
        m_device = -1;
        return true;
    }

    if (m_device >=0)
        closePort();

    m_device = ibdev(boardindex,pad,sad,tmo,1,REOS | XEOS | '\n');

    if (m_device < 0)
        return false;

    return true;
}

/**
  *	Close GPIB port
  *
  */
void DcvFreqCntr::closePort()
{
   if (Core::TesterBusIf().getSystemTypeName() == "VTAP")//Vtap does not support the GPIB Driver
     return;

    if (m_device >= 0)
    {
	if (DEBUG_PRINT)
	    printf(">>>DEBUG<<< DcvFreqCntr::closePort closing device port\n");

        ibonl(m_device,0);
    }
}

int DcvFreqCntr::writePort(const char *strCmd)
{
   if (Core::TesterBusIf().getSystemTypeName() == "VTAP")//Vtap does not support the GPIB Driver
     return 1;

   if (DEBUG_PRINT)
       printf(">>>DEBUG<<< DcvFreqCntr::writePort -- cmd = %s\n", strCmd);

    if (m_device < 0)
    {
       printf(">>>ERROR<<< DcvFreqCntr::writePort m_device < 0\n");
       return false;
    }

    return ibwrt(m_device, (void*)strCmd, strlen(strCmd));
}

/**
  *	read from agilent
  *
  *	\param	char *strReponse:	pointer to read buffer
  *	\param	int rdnum:		number of read characters
  *
  *	\return	int:			status
  */
int DcvFreqCntr::readPort(char *strReponse,int rdnum,
                       bool forceHwRead, const char *sim)
{
   if (Core::TesterBusIf().getSystemTypeName() == "VTAP")//Vtap does not support the GPIB Driver
     return 1;

    if (DEBUG_PRINT)
       printf(">>>EXECUTING<<< DcvFreqCntr::readPort\n");

    if(m_device < 0)
	    return false;

    int ret = ibrd(m_device,strReponse,rdnum);
    strReponse[rdnum] = '\0';

    if (DEBUG_PRINT)
	printf(">>>DEBUG<<< DcvFreqCntr::readPort -- return string = %s, driver return value = %d\n", strReponse, ret);
    return ret;
}


bool DcvFreqCntr::Init()
{
   if (Core::TesterBusIf().getSystemTypeName() == "VTAP")//Vtap does not support the GPIB Driver
     return true;

   char	recBuf[128];  //80];
   char	*str_found;

   recBuf[0] = 0x00;

   if (writePort("*IDN?"))
   {
       if (readPort(recBuf, 128))  //80);
       {
	   if (strlen(recBuf) == 0)
	   {
	       printf(">>>ERROR<<< DcvFreqCntr::Init -- readPort returned empty string!!!!!!!!\n");
	       return false;
	   }
	   if (DEBUG_PRINT)
	       printf(">>>DEBUG<<< DcvFreqCntr::Init read back: %s, length %zd\n", recBuf, strlen(recBuf));
	   str_found = strstr (recBuf, "53132A");

	   if (str_found != NULL)
	   {
	       if (DEBUG_PRINT)
		   printf(">>>DEBUG<<< DcvFreqCntr::Init found instrument %s\n", str_found);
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
	   else
	   {
	       str_found = strstr (recBuf, "53220A");
	       if (str_found != NULL)
	       {
		   if (DEBUG_PRINT)
		       printf(">>>DEBUG<<< DcvFreqCntr::Init found instrument %s\n", str_found);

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
	       printf(">>>ERROR<<< DcvFreqCntr::Init -- no recognized counter found!!!!!!!!\n");
	   }
       }
       else
	   printf(">>>ERROR<<< DcvFreqCntr::Init -- readPort failed!!!!!!!!\n");
   }
   else
       printf(">>>ERROR<<< DcvFreqCntr::Init -- writePort failed!!!!!!!!\n");

   return false;
}

double DcvFreqCntr::Per_Meas()
{

   char recBuf[256] = "";
   double measPer;
   double freqError;

   if (Core::TesterBusIf().getSystemTypeName() == "VTAP")//Vtap does not support the GPIB Driver
     return 0;

   if (cntrType == Type_HP_53132A)
   {
       // Measure period on channel 1
//       writePort("MEAS:PER?");  //This works, but low resolution
//       writePort("MEAS:PER? 40ns"); //This works, but low resolution
//       writePort("MEAS:PER? 40ns, 1E-9");  //This works, but even less resolution
       writePort("MEAS:PER? 40ns, 1E-15");  //This works!
   }
   else if (cntrType == Type_Agilent_53220A)
   {
      writePort("MEAS:PER?");
   }
   else
      return(false);

   readPort(recBuf, 256);

   sscanf( recBuf, "%lf", &measPer);

   return measPer;
}

