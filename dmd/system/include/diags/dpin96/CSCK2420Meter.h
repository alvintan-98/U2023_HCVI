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
// Description: This header file contain the class functions for using
//              the Keithley 2420 3A source meter.
//
// Revision
//
//-------------------------------------------------------------------

#ifndef _CSCK2420Meter_h_
#define _CSCK2420Meter_h_

#include <termios.h>


enum comPort {com1 = 0, com2 = 1};

class CSCK2420Meter
{

  private:
    int         m_fd;                         // file descriptor
    int         openPort(comPort portNumber); // open port for communication
    void        closePort();                  // close port
    struct termios m_org_termios;             // orginal termial setting
    int         m_timeOut;

  public:
    CSCK2420Meter(comPort portNum = com1);    // constructor
    ~CSCK2420Meter();			      // destructor

    int         writePort(const char *strCmd);// write command to the instrument
    int         readPort(char *strReponse,int iMax);

    int         checkMeterModel(void);
    int         systemReset(void);
    int         setAutoZeroOff(void);
    int         setCurrentAutoRangeOff(void);
    int         setSourceCurrentOn(void);
    int         setSourceCurrentFixed(void);
    int         setSenseVoltOn(void);
    int         setSourceCurrentVal(float current, int range);
    int         setProtectVoltageVal(float voltage);
    int         setOutputEnable(void);
    int         setOutputDisable(void);
    int         setTermRear(void);

  protected:

};

#endif // _CSCK2420Meter_h_
