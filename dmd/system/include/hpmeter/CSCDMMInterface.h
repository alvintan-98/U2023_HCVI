#pragma once
/***************************************************************************************  
 **	FILE:		CSCDMMInterface.h                                                   
 **	DESCRIPTION:	Definition of functionality to control Agilent 3458A meter.
 **	COPYRIGHTS:	(c)2007 www.salland.com                                               
 **
 ***************************************************************************************/

#include <unistd.h>
#include <stdlib.h>
#include <iostream>

// Unison header files
#include "support_lib/dmm_support/DMMDiagEnum.h"

using namespace DMM_Enum;

class CSCDMMInterface
{
public:
    CSCDMMInterface(){};
    virtual ~CSCDMMInterface(){};

// functions that need to be implemented
// functions are based on the original CSCHP34401Meter class

private:
    virtual int writePort(const char *strCmd) = 0;             // write command to the instrument
	virtual int readPort(char *strReponse,int iMax,
		         bool forceHwRead = false, const char *sim="" ) = 0;       // read back response from instrument
public:
	virtual void flushInputStack ( ) = 0;
	virtual void useInputStack ( bool useInputStack ) = 0;
	virtual bool isUingInputStack ( ) = 0;
	virtual bool onOutputWaitForEndOfCmd ( bool waitForEndOfCmd ) = 0;
	virtual bool isOnOutputWaitForEndOfCmdOn ( ) = 0;
	virtual int  setReadTimeOut ( int timeOut ) = 0;
	virtual int  getReadTimeOut (  ) = 0;
	
	virtual std::string getDMMInstanceName() = 0;

	virtual bool reset() = 0;                                    // resets the meter

	virtual int getMeterID(char *id, int size) = 0;       	   // get meter identification
	virtual bool isDMMAvailable(){return false;};           	   // get the availablity of the meter (true => meter is available)
	virtual int getErrorCode(char *eCode, int size) = 0;       // get error code from meter
#if DEPRECATED
	virtual int getMeterConf(char *config, int size) = 0;      // get meter configuration
#endif
	virtual int clrError() = 0;								   // clear all error
	virtual int setLocMode() = 0;                              // set local mode
	virtual int setRemMode() = 0;                              // set remote mode
	virtual int resetMeter() = 0;							   // reset meter
	virtual int confVoltRng(eVrng Vrng,int sample) = 0;        // config voltage range
	virtual int confResRng(eRrng Rrng,int sample) = 0;         // config resistor range
	virtual int confIRng(eIrng Irng,int sample) = 0;           // config current range
	virtual int readMeter(double &result) = 0;                 // read back meter value	
	virtual int getMin(double &Min) = 0;                       // get min value from aver
	virtual int getMax(double &Max) = 0;                       // get max value from aver
	virtual int getAver(double &Aver) = 0;                     // get aver value from aver
	virtual int getVoltRng(double &Vrng) = 0;				   // get voltage range
	virtual int getVoltRes(double &Vres) = 0;				   // get voltage resolution
	virtual int getResRng(double &Rrng) = 0;                   // get resistance range
	virtual int getResRes(double &Rres) = 0;                   // get resistor resolution
#if DEPRECATED
	virtual int getIRng(double &Irng) = 0;                     // get current range
	virtual int getIRes(double &Ires) = 0;                     // get current resolution
#endif
	virtual int getNPLC(eMode mode, double &nplc) = 0;         // get number power line cycle
	virtual int getTrigDel(double &delay) = 0;                 // get trigger delay
	virtual int setVoltRng(double Vrng) = 0;                   // set voltage range
	virtual int setVoltRes(double Vres) = 0;                   // set voltage resolution
	virtual int setResRng(double Rrng) = 0;                    // set resistor range
	virtual int setResRes(double Rres) = 0;                    // set resistor resolution
	virtual int setIRng(double Irng) = 0;                      // set current range
	virtual int setIRes(double Ires) = 0;                      // set current resolution
	virtual int setNPLC(eMode mode, double nplc) = 0;          // set number power line cycle
	virtual int setWireMode(eWire wire) = 0;                   // set wire mode (2wire,4wire)
    virtual int setAutoZero(eAutoZero autoZero) = 0;           // enable/disable Autozero
	virtual int setTrigDel(double delay) = 0;                  // set trigger delay

	virtual bool dmdInit( bool utTest = false ) = 0;
    virtual int dmdVoltConfig() = 0;
    virtual int dmdFResConfig() = 0;
#if DEPRECATED
    virtual int dmdFResConfig_DPS_HiLoad() = 0;
    virtual int dmdFResConfig_DPS_LowLoad() = 0;
#endif

    virtual double measVoltFH() = 0;
    virtual double measRes() = 0;
    
    virtual void connectToBucket(int module) = 0;

    // This group of functions as added as part of the DMM GPIB project, SPR 148444.
    virtual void displayOff(bool off, std::string message) = 0;
    virtual bool usingRearTerminals() = 0;

};
