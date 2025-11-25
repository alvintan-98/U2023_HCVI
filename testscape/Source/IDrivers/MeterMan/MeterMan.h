/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */

//---------------------------------------------------------------------------
// MeterMan api level for StepTech OEM system.
//
// This modules essential function is to lookup and translate PinMap
// entries into a multisite list of slot/pin combinations.
//
// PinMaps are specified by name (CString&), index (int), and class (StiPinMap&).
// A straight pass through call is also provided.
//---------------------------------------------------------------------------

#ifndef MeterMan_H
#define MeterMan_H

#include "../GIDrivers.h"
#include "../IDriver.h"
#include "GMeterMan.h"
#include "UnitConvert.h" // for INVALID_FLOAT

class IDRIVERS_API StiMeterMan : public StiIDriver {
public:
    StiMeterMan() {};
    ~StiMeterMan() {};
    STISTATUS Write(UINT box, const char* gpibCommand);
    STISTATUS Read(UINT box, char* gpibCommand, int length);
    STISTATUS FindDevice(UINT box);
    STISTATUS BoxClear(UINT slot);

    BOOL    IsDevice(UINT box);
    BOOL    IsDC34401A(UINT box);
    BOOL    Is3458A(UINT box);
    
    // Any changes to the default values will need to be updated in MeterManIDriver.h as well!
    BOOL    Configure3458AVoltageDC(UINT box, double rngV = INVALID_FLOAT,
            BOOL doReset = FALSE, double nplc = 100.0, int displayDigits = 8);
    BOOL    Configure3458ACurrentDC(UINT box , double rngI = INVALID_FLOAT, BOOL doReset = FALSE, 
            double nplc = 100.0, int displayDigits = 8);
    double  Measure3458A(UINT box);
    BOOL    SetCalibrationStr3458A (UINT box, const char* calStr);
    double  GetInternalTemperature3458A (UINT box);
    BOOL    RearTerminalsConnected3458A (UINT box);
    BOOL    RearTerminalsConnected (UINT box);

        
    double  MeasureVoltageDC34401A(UINT box, double range, double resolution);
    double  MeasureCurrentDC34401A(UINT box, double range, double resolution);
    BOOL    RearTerminalsConnected34401A(UINT box);
    double  MeasureDbmURV5( UINT box, double freq = -1.0, double level = -30.0 );
    double  MeasureDbm( UINT box, double freq = -1.0, double level = -30.0 ); 
	void    InitiateMeasureDbm( UINT box, const char* sn, double freq = -1.0, double level = -30.0 );
	double  ReadMeasureDbm( UINT box, const char* sn);
    STISTATUS BoxInit(UINT slot);
    STISTATUS ZeroPowerMeter(UINT box, const char* sn);    
    
    BOOL IsThis(UINT slot);
    const char* GetTraceModule() {return "MeterMan Driver API";}
    const char* GetTraceId    () {return "MeterMan Driver";}
private:
};
#endif
