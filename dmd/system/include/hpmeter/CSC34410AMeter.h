//-------------------------------------------------------------------
//
// Copyright (C) 2005 Credence Systems Corporation
//
// Version: 1.0
//
// Date:   Nov 10, 2005
//
// Author: Todd Nguyen
//
// Description: This header file contain the class functions for using the A34401A meter.             
//
// Revision
//
//-------------------------------------------------------------------

#ifndef _CSC34410AMeter_h_
#define _CSC34410AMeter_h_

#include <stdio.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <termios.h>
#include <string.h>
#include <errno.h>
#include <assert.h>
#include <iostream>
#include <vector>
#include <string>
  		  
#include "visa.h"  // NI-API

namespace usb
{
 enum eVrng {hundredMiliVolt,oneVolt,tenVolt,hundredVolt,thousandVolt,defaultVolt};

 enum eRrng {tenOhm,fiftyOhm,hundredOhm,oneKOhm,tenKOhm,
	    hundredKOhm,oneMOhm,tenMOhm,hundredMOhm,defaultOhm};


 enum eIrng {tenMiliAmp,hundredMiliAmp,defaultAmp};

 enum eMode {Volt,Curr,Res,FRes};

 enum eWire {two_Wire,four_Wire};

 enum eAutoZero { AUTO_ZERO_OFF, AUTO_ZERO_ONCE, AUTO_ZERO_ON };

 #define MaxLen 256
 #define MaxSample 1024
 #define MaxDelay 3600    // delay in second
}

enum dataType {String,Double,Decimal};

class CSC34410AMeter
{

  private:
    ViStatus status;        // return status from 
    ViSession defaultRM;    // resource manager handle
    ViSession instr;        // instrument handle
    int m_nSample;          // number of sample
    int m_timeOut;          // time out 

    ViStatus setupMathFunc(int sample);      // set up math functions
    ViStatus executeSample();                // initiate read when sample > 1
  public:
    CSC34410AMeter(); 			                // constructor
    ~CSC34410AMeter();			                // destructor
    ViStatus openPort();                                // open port for communication
    ViStatus closePort();                               // close port
    ViStatus getMeterID(char *id);     	     	        // get meter identification
    ViStatus getErrorCode(char *eCode);  	        // get error code from meter
    ViStatus getMeterConf(char *config);                // get meter configuration
    ViStatus clrError();			        // clear all error
    ViStatus setLocMode();                              // set local mode
    ViStatus resetMeter();			        // reset meter
    ViStatus confVoltRng(usb::eVrng Vrng,int sample);   // config voltage range
    ViStatus confResRng(usb::eRrng Rrng,int sample);    // config resistor range
    ViStatus confIRng(usb::eIrng Irng,int sample);      // config current range
    ViStatus readMeter(double &result);                 // read back meter value	
    ViStatus getMin(double &Min);                       // get min value from aver
    ViStatus getMax(double &Max);                       // get max value from aver
    ViStatus getAver(double &Aver);                     // get aver value from aver
    ViStatus getVoltRng(double &Vrng);		        // get voltage range
    ViStatus getVoltRes(double &Vres);		        // get voltage resolution
    ViStatus getResRng(double &Rrng);                   // get resistance range
    ViStatus getResRes(double &Rres);                   // get resistor resolution
    ViStatus getIRng(double &Irng);                     // get current range
    ViStatus getIRes(double &Ires);                     // get current resolution
    ViStatus getNPLC(usb::eMode mode, double &nplc);    // get number power line cycle
    ViStatus getTrigDel(double &delay);                 // get trigger delay
    ViStatus setVoltRng(double Vrng);                   // set voltage range
    ViStatus setVoltRes(double Vres);                   // set voltage resolution
    ViStatus setResRng(double Rrng);                    // set resistor range
    ViStatus setResRes(double Rres);                    // set resistor resolution
    ViStatus setIRng(double Irng);                      // set current range
    ViStatus setIRes(double Ires);                      // set current resolution
    ViStatus setNPLC(usb::eMode mode, double nplc);     // set number power line cycle
    ViStatus setWireMode(usb::eWire wire);              // set wire mode (2wire,4wire)
    ViStatus setAutoZero(usb::eAutoZero autoZero);      // enable/disable Autozero
    ViStatus setTrigDel(double delay);                  // set trigger delay
    bool dmdInit( bool utTest = false );
    ViStatus dmdVoltConfig();
    ViStatus dmdFResConfig();
    ViStatus dmdFResConfig_DPS_HiLoad();
    ViStatus dmdFResConfig_DPS_LowLoad();
    ViStatus setTimeOut(int timeOut);
    ViStatus getTimeOut(int &timeOut); 
    ViStatus writeCmd(char *cmd); 
    ViStatus readCmd(void *cmd, dataType type); 
  protected:

};

#endif // _CSC34410AMeter_h_
