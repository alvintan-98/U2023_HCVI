//-------------------------------------------------------------------
//
// Copyright (C) 2003 Credence Systems Corporation
//
// Version: 1.0
//
// Date:   Dec 10, 2003
//
// Author: Todd Nguyen
//
// Description: This file is the implementation of the 34410A meter.         
//
// Revision
//
//-------------------------------------------------------------------

#include "CSC34410AMeter.h"


using namespace std;


// default constructor
CSC34410AMeter::CSC34410AMeter()
{
   /*
   status =  openPort();
   if (status < VI_SUCCESS) 
   {
     cout << "Could not open VISA resource manager or device\n";
     assert(0); // abort       
   }
   */
   m_nSample = 1;
}

// destructor
CSC34410AMeter::~CSC34410AMeter()
{
   //closePort();
}

// close serial port interface
ViStatus CSC34410AMeter::closePort()
{
   status = viGpibControlREN(instr,VI_GPIB_REN_ADDRESS_GTL); // remove remote interface
   status |= viClose(instr);
   status |= viClose(defaultRM);
   return(status);
}

// Open  usb port interface
ViStatus CSC34410AMeter::openPort()
{
   status = viOpenDefaultRM(&defaultRM);  // open visa resource manager
   //status |= viOpen(defaultRM,"USB0::2391::1543::0123456789::0::INSTR", VI_NULL, VI_NULL, &instr);
   //status |= viOpen(defaultRM,"USB0::2391::1543::MY45000318::INSTR", VI_NULL, VI_NULL, &instr);
   status |= viOpen(defaultRM,"USB0::2391::2567::MY46000580::INSTR", VI_NULL, VI_NULL, &instr);
   // Set timeout value to 10000 milliseconds (10 seconds).
   status |= viSetAttribute (instr, VI_ATTR_TMO_VALUE, 10000);

   return (status);

}

// get meter identification 
ViStatus CSC34410AMeter::getMeterID(char *id)
{
   status = viQueryf(instr,"*IDN?\n","%t",id);   
   return (status);
}

// setup math function for calculating average
ViStatus CSC34410AMeter::setupMathFunc(int sample)
{
   m_nSample = sample;
   status = viPrintf(instr,"SAMP:COUN %d\n",sample);
   status |= viPrintf(instr,"CALC:FUNC AVER\n");     // setup average function
   return (status);
}

// This function start the math function 
ViStatus CSC34410AMeter::executeSample()
{
   status = viPrintf(instr,"CALC:STAT ON\n");      //turn on math function
   status |= viPrintf(instr,"INIT\n");	           // start sampling
   status |= viPrintf(instr,"*WAI\n");	           // wait until the command complete 
   status |= viPrintf(instr,"CALC:STAT OFF\n");    //turn off math function
   return (status);
}

// read data from the meter
ViStatus CSC34410AMeter::readMeter(double &result)
{

   if ( m_nSample == 1 )
   {   
       status  = viQueryf(instr,"READ?\n","%lg",&result);
   } else 
   {
       executeSample();
       status = getAver(result);
   }

   return (status);
}

// get the error code from the meter
ViStatus CSC34410AMeter::getErrorCode(char *eCode)
{
   status = viQueryf(instr,"SYST:ERR?\n","%t",eCode);   
   return (status);
}

// get meter configuration
ViStatus  CSC34410AMeter::getMeterConf(char *config)
{
   status = viQueryf(instr,"CONF?\n","%t",config);
   return (status);	
}

// clear all error from the meter
ViStatus  CSC34410AMeter::clrError()
{  
   status = viPrintf(instr,"*CLS\n");
   return (status);
}

// set local mode 
ViStatus CSC34410AMeter::setLocMode()
{
   status = viGpibControlREN(instr,VI_GPIB_REN_ADDRESS_GTL);
   return (status);
}

// reset the meter
ViStatus CSC34410AMeter::resetMeter()
{  
   status  = viPrintf(instr,"*RST\n");
   return (status);
}

// read the minimum average value from the meter
ViStatus CSC34410AMeter::getMin(double &Min)
{
   status = viQueryf(instr,"CALC:AVER:MIN?\n","%lg",&Min);
   return (status);
}

// read the maximun average value from meter
ViStatus CSC34410AMeter::getMax(double &Max)
{
   status = viQueryf(instr,"CALC:AVER:MAX?\n","%lg",&Max);
   return (status);
}

// read the average value from meter
ViStatus CSC34410AMeter::getAver(double &Aver)
{
   status = viQueryf(instr,"CALC:AVER:AVER?\n","%lg",&Aver);
   return (status);
}

// get voltage range
ViStatus CSC34410AMeter::getVoltRng(double &Vrng)
{
   status = viQueryf(instr,"VOLT:DC:RANG?\n","%lg",&Vrng);
   return (status);
}

// get voltage resolution
ViStatus  CSC34410AMeter::getVoltRes(double &Vres)
{
   status = viQueryf(instr,"VOLT:DC:RES?\n","%lg",&Vres);
   return (status);
}

// get resistor range
ViStatus CSC34410AMeter::getResRng(double &Rrng)
{
   status = viQueryf(instr,"FRES:RANG?\n","%lg",&Rrng);
   return (status);
}

// get resistor resolution
ViStatus CSC34410AMeter::getResRes(double &Rres)
{
   status = viQueryf(instr,"FRES:RES?\n","%lg",&Rres);
   return (status);
}

// get current range 
ViStatus CSC34410AMeter::getIRng(double &Irng)
{
   status = viQueryf(instr,"CURR:DC:RANG?\n","%lg",&Irng);
   return (status);
}

// get current resolution 
ViStatus CSC34410AMeter::getIRes(double &Ires)
{
   status = viQueryf(instr,"CURR:DC:RANG?\n","%lg",&Ires);
   return (status);
}

// get number power line cycle base on mode input
ViStatus CSC34410AMeter::getNPLC(usb::eMode mode, double &nplc)
{
   char cmdStr[64];  // command string

   switch(mode)
   {
	  case usb::Volt:   // voltage
		 sprintf(cmdStr,"VOLT:DC:NPLC?\n");
		 break;
	  case usb::Curr:   // current 
                 sprintf(cmdStr,"CURR:DC:NPLC?\n");
		 break;
	  case usb::Res:    // 2Wire resistance
	         sprintf(cmdStr,"RES:DC:NPLC?\n");
		 break;
	  case usb::FRes:  // 4Wire resistance
		 sprintf(cmdStr,"FRES:DC:NPLC?\n");
		 break;
	  default:	 // incorrect selection
                 return (-1); 		 
		 break;
   }

   status = viQueryf(instr,cmdStr,"%lg",&nplc);
   return (status);
}


// get trigger delay
ViStatus CSC34410AMeter::getTrigDel(double &delay)
{
   status = viQueryf(instr,"TRIG:DEL?\n","%lg",&delay);
   return (status);
}

// set voltage range
ViStatus CSC34410AMeter::setVoltRng(double Vrng)
{
   status = viPrintf(instr,"VOLT:DC:RANG %lg\n",Vrng);
   return (status);
}

// set voltage resolution
ViStatus CSC34410AMeter::setVoltRes(double Vres)
{
   status = viPrintf(instr,"VOLT:DC:RES %lg\n",Vres);
   return (status);
}

// set resistor range
ViStatus CSC34410AMeter::setResRng(double Rrng)
{
   status = viPrintf(instr,"FRES:RANG %lg\n",Rrng);
   return (status);
}

// set resistor range
ViStatus CSC34410AMeter::setResRes(double Rres)
{
   status = viPrintf(instr,"FRES:RES %lg\n",Rres);
   return (status);
}

// set number power line cycle base on mode input
ViStatus CSC34410AMeter::setNPLC(usb::eMode mode, double nplc)
{
   char cmdStr[64];  // command string

   switch(mode)
   {
	  case usb::Volt:   // voltage
		 sprintf(cmdStr,"VOLT:DC:NPLC %lf\n",nplc);
		 break;
	  case usb::Curr:   // current 
                 sprintf(cmdStr,"CURR:DC:NPLC %lf\n",nplc);
		 break;
	  case usb::Res:    // 2Wire resistance
	     	 sprintf(cmdStr,"RES:NPLC %lf\n",nplc);
		 break;
	  case usb::FRes:  // 4Wire resistance
		 sprintf(cmdStr,"FRES:NPLC %lf\n",nplc);
		 break;
	  default:	 // incorrect selection
          	 return (-1); 		 
		 break;
   }

   status = viPrintf(instr,cmdStr);
   return (status);
}

// set wire mode (2wire,4wire)
ViStatus CSC34410AMeter::setWireMode(usb::eWire wire)
{
   char cmdStr[64];

   switch(wire)
   {
	  case usb::two_Wire:
		 sprintf(cmdStr,"CONF:RES\n");
		 break;
	  case usb::four_Wire:
		 sprintf(cmdStr,"CONF:FRES\n");
		 break;
	  default:  // invalid selection
		 return (-1);
		 break;

   }

   status = viPrintf(instr,cmdStr);
   return (status);
}


// set Autozero mode
ViStatus CSC34410AMeter::setAutoZero(usb::eAutoZero autoZero)
{
   status = viPrintf(instr,(char *)(autoZero==usb::AUTO_ZERO_OFF ? "ZERO:AUTO OFF\n" :
                    (autoZero==usb::AUTO_ZERO_ON ? "ZERO:AUTO ON\n"  : "ZERO:AUTO ONCE\n")));
   return(status);
}


// set trigger delay (max is 3600 second)
ViStatus CSC34410AMeter::setTrigDel(double delay)
{
  //char cmdStr[64];

  if ((delay < 0.0) || (delay > 3600.0))
    delay = 0;

  status = viPrintf(instr,"TRIG:DEL %lg\n",delay);
  return (status);
}

// config voltage range
ViStatus CSC34410AMeter::confVoltRng(usb::eVrng Vrng,int sample = 1)
{
   char cmdStr[64];

   if ((sample <= 0) || (sample > MaxSample))
     sample = 1;

   m_nSample = sample;
   switch (Vrng)
   {
	  case usb::hundredMiliVolt:
		   sprintf(cmdStr,"CONF:VOLT:DC 1E-1\n");
		   break;
	  case usb::oneVolt:
		   sprintf(cmdStr,"CONF:VOLT:DC 1E+0\n");
		   break;
	  case usb::tenVolt:
		   sprintf(cmdStr,"CONF:VOLT:DC 1E+1\n");
		   break;
	  case usb::hundredVolt:
		   sprintf(cmdStr,"CONF:VOLT:DC 1E+2\n");
		   break;
	  case usb::thousandVolt:
		   sprintf(cmdStr,"CONF:VOLT:DC 1E+3\n");
		   break;
	  case usb::defaultVolt:
		   sprintf(cmdStr,"CONF:VOLT:DC def\n");
		   break;
	  default: 
		   sprintf(cmdStr,"CONF:VOLT:DC 1E+1\n");
   }

   status  = viPrintf(instr,cmdStr);

   if (sample > 1)
     setupMathFunc(sample);

   return (status);
}

// config resistor range
ViStatus CSC34410AMeter::confResRng(usb::eRrng Rrng,int sample = 1)
{
   char cmdStr[64];
   
   if ((sample <= 0) || (sample > MaxSample))
	  sample = 1;

   m_nSample = sample;
   switch (Rrng)
   {
	  case usb::tenOhm:
		   sprintf(cmdStr,"CONF:FRES 1E+1\n");
		   break;
	  case usb::fiftyOhm:
		   sprintf(cmdStr,"CONF:FRES 5E+1\n");
		   break;
	  case usb::hundredOhm:
		   sprintf(cmdStr,"CONF:FRES 1E+2\n");
		   break;
	  case usb::oneKOhm:
		   sprintf(cmdStr,"CONF:FRES 1E+3\n");
		   break;
	  case usb::tenKOhm:
		   sprintf(cmdStr,"CONF:FRES 1E+4\n");
		   break;
	  case usb::hundredKOhm:
		   sprintf(cmdStr,"CONF:FRES 1E+5\n");
		   break;
	  case usb::oneMOhm:
		   sprintf(cmdStr,"CONF:FRES 1E+6\n");
		   break;
	  case usb::tenMOhm:
		   sprintf(cmdStr,"CONF:FRES 1E+7\n");
		   break;
	  case usb::hundredMOhm:
		   sprintf(cmdStr,"CONF:FRES 1E+8\n");
		   break;
	  case usb::defaultOhm:
		   sprintf(cmdStr,"CONF:FRES def\n");
		   break;
	  default: 
		   sprintf(cmdStr,"CONF:FRES 1E+4\n");
   }

   status = viPrintf(instr,cmdStr);

   if (sample > 1)
     setupMathFunc(sample);

   return (status);
}


// config current range
ViStatus CSC34410AMeter::confIRng(usb::eIrng Irng,int sample = 1)
{
   char cmdStr[64];

   if ((sample <= 0) || (sample > MaxSample))
	  sample = 1;

   m_nSample = sample;
   switch (Irng)
   {
	  case usb::tenMiliAmp: 
		   sprintf(cmdStr,"CONF:CURR:DC 1E-2\n");
		   break;
	  case usb::hundredMiliAmp:
		   sprintf(cmdStr,"CONF:CURR:DC 1E-1\n");
		   break;
	  case usb::defaultAmp:
		   sprintf(cmdStr,"CONF:CURR:DC def\n");
		   break;
	  default: 
		   sprintf(cmdStr,"CONF:CURR:DC 1E-1\n");
   }

   status = viPrintf(instr,cmdStr);

   if (sample > 1)
     setupMathFunc(sample);

   return (status);
}

// common dmd config
bool CSC34410AMeter::dmdInit( bool utTest)
{
    char readBuffer[MaxLen];
    bool res; 

    resetMeter();
    setAutoZero(usb::AUTO_ZERO_ONCE);
    clrError();
    setNPLC(usb::FRes, 10);  // 10 PLC
    setNPLC(usb::Volt, 10);  // 10 PLC
    setupMathFunc(1); // samples = 2

    status = viQueryf(instr,"ROUT:TERM?\n","%t",&readBuffer); 
    readBuffer[strlen(readBuffer)-1] = 0;
    res = (status == 0) ? true : false;

#if defined(DEBUG_MODE)
    cout << "Use the terminals in the " << readBuffer << endl;
#endif

    return res && ((strncmp(readBuffer, "REAR", 4) == 0 ) ||
		   (utTest == true && strncmp(readBuffer, "FRON", 4 )== 0 ) );
}

// dmd Volt config
ViStatus CSC34410AMeter::dmdVoltConfig()
{
    status = viPrintf(instr,"CONF:VOLT:DC 10, 0.00001\n");    // range=10V, resolution=10uV
    return(status);
}

// dmd FRes config
ViStatus CSC34410AMeter::dmdFResConfig()
{
    status = viPrintf(instr,"CONF:FRES 10000000, MIN;:FRES:RANG:AUTO ON\n");    // force range=AUTO
    return (status);
}

// dmd setup for dut power supply low load
ViStatus CSC34410AMeter::dmdFResConfig_DPS_LowLoad()
{
    status = viPrintf(instr,"CONF:FRES 60, MAX\n");    // force range=AUTO
    return(status);
}

// dmd setup for dut power supply high load
ViStatus CSC34410AMeter::dmdFResConfig_DPS_HiLoad()
{
    status = viPrintf(instr,"CONF:FRES 100000, MIN\n");    // force range=AUTO
    return (status);
}

// set timeout
ViStatus CSC34410AMeter::setTimeOut(int timeOut)
{
   status = viSetAttribute (instr, VI_ATTR_TMO_VALUE,timeOut);
   return (status);
}

// get timeout
ViStatus CSC34410AMeter::getTimeOut(int& timeOut)
{
   status = viGetAttribute (instr, VI_ATTR_TMO_VALUE,&timeOut);
   return (status);
}

// write command 
ViStatus CSC34410AMeter::writeCmd(char *cmd)
{
  status = viPrintf(instr,cmd);
  return (status);  
}

// read command 
ViStatus CSC34410AMeter::readCmd(void *cmd,dataType type)
{
  char *sCmd; 
  double *dCmd;
  int *iCmd;

  switch (type)
  {
    case String:
         sCmd = reinterpret_cast<char *>(cmd);
         status = viScanf(instr,"%t",sCmd);
         break;
    case Double:
         dCmd = reinterpret_cast<double *>(cmd);
         status = viScanf(instr,"%lg",dCmd);
         break;
    case Decimal:
         iCmd = reinterpret_cast<int *>(cmd);
         status = viScanf(instr,"%d",iCmd);
         break;
  } 
  return (status);
}

