
/*************************************************************************\
* (c) Copyright 2002-2012, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

/////////////////////////////////////////////////////////////////////////////////////
/// \file     VS1KCheckUtil.cpp
/// \brief    Utility functions for VS1K checker
/// 
/////////////////////////////////////////////////////////////////////////////////////

#include <iostream>
#include <cmath>

#include "UnisonDiagnosticDrivers.h"
#include "dev/PinSupport.h"
#include "dev/UTLDelayManager.h"
#include "VS1KCheckTestIDRegistry.h"
//#include "../../../idrivers/vi/vs1k/vs1k.h"
#include "../../../idrivers/vi/vs1k/vs1khdw.h"
#include "VS1KCheckUtil.h"

#if 0
// These header files include various API's useful for diagnostics.
#include "dev/DcvApiDiagSupport.h"
#include "dev/DcvApiGenericDlog.h"
#include <stdarg.h>
#include "dev/DcvApiMeter.h"
#include <stdexcept>
#include "dev/DcvApiPmu.h"
#else
#include "genericDlog.h"
#endif

//using namespace LTXC;
// using namespace LTXC::DCVAPI;
using namespace UTL;
using namespace DCV;


// Find an edge in the captured data, and calculate the rise time between the two
// specified thresholds, in units of the supplied period.
// See also Rise_Time().
UINT VS1KCheckUtil::FallTime(FloatS1D data, UINT samples, double lothresh, double hithresh, UINT period)
{
    UINT ret;
    
    UINT hisample = samples/2;
    UINT losample = hisample;
    UINT interval = samples/4;
    
    do {
        if (data[losample] < hithresh)
            losample -= interval;
        else
            losample += interval;
        
        if (data[hisample] > lothresh)
            hisample +=  interval;
        else
            hisample -= interval;
        
        interval /= 2;
    }
    while (interval != 0);
        
    hisample--;    // want the one below the threshold
    
    // If the samples are at the boundaries, we didn't find an edge, so return rise time = 0    
    if ((losample == 0) || (losample == samples) || (hisample == 0) || (hisample == samples))
        ret = 0;
    else
        ret = (hisample - losample) * period;
    
    return(ret);
    
}


// Find an edge in the captured data, and calculate the rise time between the two
// specified thresholds, in units of the supplied period.
// See also _Fall_Time().
UINT VS1KCheckUtil::RiseTime(FloatS1D data, UINT samples, double lothresh, double hithresh, UINT period)
{
    UINT ret;
    
    UINT hisample = samples/2;
    UINT losample = hisample;
    UINT interval = samples/4;
    
    do {
        if (data[losample] > lothresh)
            losample -= interval;
        else
            losample += interval;
        
        if (data[hisample] < hithresh)
            hisample += interval;
        else
            hisample -= interval;
        
        interval /= 2;
    }
    while (interval != 0);
    
    hisample--;    // want the one below the threshold
    
    // If the samples are at the boundaries, we didn't find an edge, so return rise time = 0    
    if ((losample == 0) || (losample == samples) || (hisample == 0) || (hisample == samples))
        ret = 0;
    else
        ret = (hisample - losample) * period;
    
    return(ret);
    
}


// Test a single voltage for a single channel, also through the sense paths if "thorough" is specified
bool VS1KCheckUtil::TestOneVoltage(PinM Pin, UINT slot, UINT channel, double fv, double vrange, bool highvoltage, double mvrange, bool thorough, int& testID)
{

    double lo_tol, hi_tol;
    bool dlogPassed = true;

    const UINT samples = 32;
    const double timeout = 500e-3;  // arbitrarily large
    const double lo_zero = -0.7;
    const double hi_zero = 0.7;

    UTL_DELAY_MANAGER *DelayMan = UTL_DELAY_MANAGER::GetDelayManager();

    // Smaller voltages require a wider tolerance, since this must pass without cal
    if (fv <= 10.0) {
        lo_tol = 0.5;
        hi_tol = 1.5;
    }
    else {
        lo_tol = 0.9;
        hi_tol = 1.1;
    }

    // set highvoltage mode
    VIDIAG.SetBandwidthV(Pin, highvoltage ? VI_COMP_MIN_RISE_TIME : VI_COMP_MIN_SETTLING_TIME, 0);
    
    // Set the voltage, and measure it
    VIDIAG.ForceV(Pin, fv, vrange);
    VIDIAG.Gate(Pin, VI_GATE_ON);

    FloatM Result;
    VIDIAG.SetMeasureSamples(Pin, samples);
    VIDIAG.SetMeasureVRange(Pin, mvrange);
    VIDIAG.MeasureVAverage(Pin, Result, UTL_VOID);
    double value = Result[SITE_1];

    if (fv == 0.0)
        dlogPassed &= DCV::GenericDlog::DLog(testID++, slot, channel, value, 
                           0.0, lo_zero, hi_zero,
                           DLOG_SCALE_AUTO, DLOG_UNIT_VOLT, 
                           "Voltage, force_hi");
    else 
        dlogPassed &= DCV::GenericDlog::DLog(testID++, slot, channel, value, 
                           fv, fv*lo_tol, fv*hi_tol, 
                           DLOG_SCALE_AUTO, DLOG_UNIT_VOLT, 
                           "Voltage, force_hi");

    if (thorough) {

        VIDIAG.SetDebug(VS1K_DEBUG_METER_INTERNAL, true);

        // Measure through force and sense lines
        VIDIAG.ConnectVMInternal(slot, channel, VM_MUX_P_SENSE_P, VM_MUX_M_GND);

        // also connect REL_MEAS_FORCE_P
        VIDIAG.WriteRegister(slot, 0, CH_REL_MEAS_FORCE, REL_MEAS_FORCE_P << (channel - 1));
        DelayMan->QueueSystemDelay(5.0e-3);

        // Take a measurement
        VIDIAG.MeasureVAverage(Pin, Result, UTL_VOID);  //FROG trashes connect
        value = Result[SITE_1];

        if (fv == 0.0)
            dlogPassed &= DCV::GenericDlog::DLog(testID++, slot, channel, value,
                               0, lo_zero, hi_zero, 
                               DLOG_SCALE_AUTO, DLOG_UNIT_VOLT, 
                               "Voltage, sense_p");
        else 
            dlogPassed &= DCV::GenericDlog::DLog(testID++, slot, channel, value, 
                               fv, fv*lo_tol, fv*hi_tol, 
                               DLOG_SCALE_AUTO, DLOG_UNIT_VOLT, 
                               "Voltage, sense_p");

        // Now do sense_m, through the negative because this is what we give the user
        VIDIAG.ConnectVMInternal(slot, channel, VM_MUX_P_GND, VM_MUX_M_SENSE_M);

        //leave FORCE_P, also connect REL_MEAS_SHORT
        VIDIAG.WriteRegister(slot, 0, CH_REL_MEAS_SHORT, REL_MEAS_SHORT << (channel - 1));
        DelayMan->QueueSystemDelay(5.0e-3);
        
        // Take a measurement
        // Take a measurement
        VIDIAG.MeasureVAverage(Pin, Result, UTL_VOID);  //FROG trashes connect
        value = Result[SITE_1];

        if (fv == 0.0)
            dlogPassed &= DCV::GenericDlog::DLog(testID++, slot, channel, value, 
                          0, lo_zero, hi_zero, 
                          DLOG_SCALE_AUTO, DLOG_UNIT_VOLT, 
                          "Voltage, sense_m");
        else 
            dlogPassed &= DCV::GenericDlog::DLog(testID++, slot, channel, value, 
                               fv, fv*lo_tol, fv*hi_tol, 
                               DLOG_SCALE_AUTO, DLOG_UNIT_VOLT, 
                               "Voltage, sense_m");

        VIDIAG.WriteRegister(slot, 0, CH_REL_MEAS_FORCE, 0);
        VIDIAG.WriteRegister(slot, 0, CH_REL_MEAS_SHORT, 0);

        VIDIAG.SetDebug(VS1K_DEBUG_METER_INTERNAL, false);

    }

    // Shut the channel off
    VIDIAG.ForceV(Pin, 0.0, vrange);  
    VIDIAG.Gate(Pin, VI_GATE_OFF_LOZ);
        
    return(dlogPassed);
    
}
