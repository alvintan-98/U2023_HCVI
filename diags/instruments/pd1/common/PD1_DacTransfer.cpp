
/*************************************************************************\
* (c) Copyright 2014-2015, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

//////////////////////////////////////////////////////////////////////////
//
// File:        PD1_DacTransfer.cpp
//
// History:     10/27/2014 Anthony Thongkham  Rev. 1.0  Created/
//
// Description:  
// This DAC transfer code for the checker, verifier, and calibrator share
// quite a bit of code in a common base class.  In order to avoid many 
// development complexities the code for all three is located in this one file.
//
#include <iostream>
#include<SYSTEMDiag.h>
#include <math.h>
#include "PD1_DacTransfer.h"
#include "libdiags/DcvMeter/DcvMeter.h"
#include "PinSupport.h"
#include "map"
#include "vector"
#include "XDB/Phoenix/derived/registers/PHX_MP1.h"  //MP1 register defs

using std::vector;
using namespace LTXC;
using namespace DCVAPI; // for PinGroupFilter
using namespace UTL;
using namespace DCV;


// Show additional information in the dataviewer window,
static bool debugPrint() 
{
    // static causes local variable to be "set on first _ZN3UTL17ThctlBoardCalData12isCalibratedEjcall".
    // After first call, change this variable in the debugger
    static bool debug_enable = (getenv("LTXC_DEBUG_EXAMPLEVIDIAG") != 0);
    return debug_enable;
}

/****************************************************************************
Description		: This is the constructor. All global data members are initialized here
Input  		 		: none
return 				:  none 
comment 			: pointer to Datalog nethods and diagutil methods initilaized   
****************************************************************************/

DacTransferBase::DacTransferBase()
{
    g_meterInitialized = false;
    sim_mode = UTL_SYSTEMDIAG::IsSimulationMode();
    dlog = new GenericDlog();
    status = false;
    if (debugPrint()) std::cout << "In the constructor of base class" << std::endl;
}

/****************************************************************************
Description 	: virtual destructor
Input  				: none
return 				:  none 
comment 			: This method is over-ridden in the derived classes
****************************************************************************/

DacTransferBase::~DacTransferBase (void)
{
}

/****************************************************************************
Description 	: meter set up
Input  				: slot and simulated value of voltage
return 				:  actual measured voltage 
comment 			: This methed is called before any meater measurements
****************************************************************************/

void DacTransferBase::SetupMeter (void)
{
    if (g_dcv_meter->meter_reset() == true)
    {
        g_meterInitialized =  true;
    }
}
/****************************************************************************
Description	: Execute method as interface to SMC Diag
Input  			: pin List
return 			: DiagStatus
comment 		: This method is over-ridden in the derived classes
****************************************************************************/

LTXC::DCVAPI::DiagStatus DacTransferBase ::Execute(const utl_IPinML& Pins)
{
    return status ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
	
}

/****************************************************************************
Description	: Config meter for voltage
Input  			: vrange
return 			: none
comment 		: none
****************************************************************************/
void DacTransferBase::ConfigMeterVolt (double vrange, double resolution)
{
    double range(fabs(vrange));
    if (g_meterInitialized)
    {
        g_dcv_meter->set_meter_config(
            DcvMeter::DCVM_VOLTS_DC,
            (range <= METER_RANGE_100MV) ?
             DcvMeter::DCVM_100_MILLI_V :
             (range <= METER_RANGE_10V) ?
              DcvMeter::DCVM_10_V : DcvMeter::DCVM_100_V,
            DcvMeter::DCVM_FAST_RATE,
            resolution);
    }
}
/****************************************************************************
Description	: measure meter Volt method 
Input  			: simulated value for returning in simulation
return 			: measured value as a double
comment 		: This method is used for measuring voltage
****************************************************************************/
double DacTransferBase::MeasureMeterVolt (double expectValue)
{
    double measureVoltage;   // for simualtion we return simulated_value
    if (g_meterInitialized)
    {
        g_dcv_meter->make_meter_measurement(measureVoltage, expectValue);
        return measureVoltage;
    }
    return 0.0;
}
/****************************************************************************
Description	: Disconnect meter
Input  			: slot
return 			: none
comment 		: this method should be called as part of cleanup or after the
							measurement is done.
****************************************************************************/
void DacTransferBase::ConnectMeter(int slot)
{
    g_dcv_meter->ConnectDVMVoltage(slot);
}

/****************************************************************************
Description	: Disconnect meter
Input  			: slot
return 			: none
comment 		: this method should be called as part of cleanup or after the
							measurement is done.
****************************************************************************/
void DacTransferBase::DisconnectMeter(int slot)
{
    g_dcv_meter->DisconnectDVM(slot);
}

/****************************************************************************
Description	: setup method
Input  			: none
return 			: none
comment 		: This method is used for initial setup if any
****************************************************************************/
void DacTransferBase::TaskSetup(const utl_IPinML& iPins)
{
}
/****************************************************************************
Description	: clenaup method
Input  			: none
return 			: none
comment 		: This method is called in the end after measurements are done
****************************************************************************/
void DacTransferBase::TaskCleanup(const utl_IPinML& iPins)
{
}

/****************************************************************************
Description	: SavecalDataToFile
Input  			: slot,channel,value to be saved to the file
return 			: status
comment 		: This method saves calibration data to a container and eventually
							to calfile
****************************************************************************/
void DacTransferBase::SaveCalDataToFile(int slot,int channel, double value)
{		
}

