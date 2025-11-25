
/*************************************************************************\
* (c) Copyright 2012-2014, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

/////////////////////////////////////////////////////////////////////////////////////
/// \file     vis72_brd_Read_Temp_Sensors.cpp
/// \brief    reads the temperature-sensors of the AD5560 and check if they are
///           within a certain boundary
///
///
/////////////////////////////////////////////////////////////////////////////////////

#include <iostream>
#include "vis72_brd_Read_Temp_Sensors.h"

using namespace LTXC;
using namespace LTXC::DCVAPI;
using namespace LTXC::PHX_VIS72::SEG1::HAWK;

/**
 * RunTask is the "meat" of the vis72 diagnostic task.  This is where measurements are made,
 * and results are datalogged.
 *
 * @return single PASS/FAIL result of the task
 */
LTXC::DCVAPI::DiagStatus vis72_brd_Read_Temp_Sensors::RunTask()
{
    bool dlogPassed(true);
    bool retrieveXmlParams( true );
    IntM1D measResult;
    IntM1D Single_Data;
    float Resolution;
    UTL::PinML mypins = UTL_VOID;
        
    Resolution=(20.0/0x1000000);

    /* Parameters which are retrieved from the XML file */
    int     XMLPARAM_tnStart;
    int     XMLPARAM_tnEnd;
    double  XMLPARAM_Accuracy;
    
    retrieveXmlParams &= DiagSupportAPI::GetCharParameter("TN_START",XMLPARAM_tnStart );
    retrieveXmlParams &= DiagSupportAPI::GetCharParameter("TN_END",XMLPARAM_tnEnd );

    DLOG::DLogTestTitle("Read Temperature Sensors Checker", XMLPARAM_tnStart, XMLPARAM_tnEnd);
    double accuracyLimit,specLo,specHi;
    retrieveXmlParams &= DiagSupportAPI::GetTaskLimits("TN_ACCURACY" ,  accuracyLimit, specLo, specHi, 30, 0.0, 0.0 );
    
    if( false == retrieveXmlParams )
    {
        DCVSelectMode( SELECT_PARALLEL );
        DCVSelectFirstPins( mypins );
        DLOG::DLogFailMessage( (*UTL_GetInternalPinML(mypins).Begin()).GetBoardSlot(), 0, 0, "Error while retrieving parameters from XML", "");
        return DCVAPI::DIAGSTATUS_FAIL;
    }

    int testId=0;
    //************************************************************************************************
    //Setup the DPS (AD5560) to apply a voltage to the ADC.
    //************************************************************************************************
    DCVSelectMode(SELECT_PARALLEL);
    DCVSelectFirstPins(mypins);
    
    VI_DIAGS().RegWrite(mypins, RESET_AD5560, RESET_AD5560_RESET_WE | RESET_AD5560_RESET);
    //Wait until Reset is Done
    VI.SetTimeout(0.02);
    if (VI.Wait(mypins).AnyEqual(true))
    {
        utl_IPinMLIter pinIter(UTL_GetInternalPinML(mypins).Begin());
        DLOG::DLogFailMessage( (*pinIter).GetBoardSlot(), (*pinIter).GetBoardChannel(), 0, "A timeout occured" , "");
    }
     
    //Wait switch to be closed
    LTXC::Cosmos::MicroSecDelay::wait(1000); //stable wait, but could be optimized
    
    //************************************************************************************************
    //Setup the ADC to do the measurement.
    //************************************************************************************************

    //Set Measurement Buffer Pointer
    VI_DIAGS().RegWrite(mypins,MEAS_BUF_POINTER, 0x00000000);

    //Write Configuration
    //Sample Period = 12uS, Single Sample, OS=0, Only the measurement is stored
    VI_DIAGS().RegWrite(mypins,DPS_MEASURE_CONFIG,DPS_MEASURE_CONFIG_SAMPLE_PERIOD_WE |  0x0002 |
                                                  DPS_MEASURE_CONFIG_AVG_COUNT_WE | 0x700 |
                                                  //DPS_MEASURE_CONFIG_OS_WE |
                                                  DPS_MEASURE_CONFIG_STORE_ALL_WE);
    VI_DIAGS().RegWrite(mypins,DPS_ADC_CONFIG,    DPS_ADC_CONFIG_OS_WE);                    //Set OS-Bit to 0

    VI_DIAGS().RegWrite(mypins,DPS_SETTLING_DELAY, DPS_SETTLING_DELAY_RANGE_WE | DPS_SETTLING_DELAY_RANGE |
                                                   DPS_SETTLING_DELAY_DELAY_WE);

    //Connect MEASOUT to TSense and Enable
    VI_DIAGS().RegWrite(mypins,AD5560_DPS_REG1, AD5560_DPS_REG1_ME_WE | (0xC << AD5560_DPS_REG1_ME_OFFSET));


    //Settling time AD5560
    LTXC::Cosmos::MicroSecDelay::wait(20000); //stable wait, but could be optimized

    //Start the ADC Measurement
    VI_DIAGS().RegWrite(mypins,START_MEASUREMENT, START_MEASUREMENT_DPS_WE | START_MEASUREMENT_DPS);

    //Wait until Measurement Ready
    VI.SetTimeout(0.02);
    if (VI.Wait(mypins).AnyEqual(true))
    {
        utl_IPinMLIter pinIter(UTL_GetInternalPinML(mypins).Begin());
        DLOG::DLogFailMessage( (*pinIter).GetBoardSlot(), (*pinIter).GetBoardChannel(), 0, "A timeout occured" , "");
    }

    //Disconnect MEASOUT
    VI_DIAGS().RegWrite(mypins,AD5560_DPS_REG1, AD5560_DPS_REG1_ME_WE | (0x0 << AD5560_DPS_REG1_ME_OFFSET));

    FloatM1D measTemperature(mypins.GetNumPins());

    measResult = VI_DIAGS().RegRead(mypins, MEASURED_VALUE, 0x13B645);  //25 Degrees

    for (int ptr=0; ptr<mypins.GetNumPins(); ptr++)
    {
        //Sign extend
        if (measResult[SITE_1][ptr] & 0x800000) measResult[SITE_1][ptr]=measResult[SITE_1][ptr] | 0xFF000000;
        else measResult[SITE_1][ptr]=measResult[SITE_1][ptr] & 0x00FFFFFF;
        measTemperature[SITE_1][ptr] = (((measResult[SITE_1][ptr] * Resolution) - 1.54)/0.0047) + 25;

    }
    
    double exp;
    double liLo,liHi;
    DiagSupportAPI::GetTaskLimits("NOMINAL_TEMP" ,  exp, liLo, liHi, 50, 0.0, 0.0 );

    dlogPassed &= logMultiPinsResult(
                                      mypins,
                                      testId,
                                      measTemperature,                     //Measured Temperature
                                      exp,                      //Nominal Temperature
                                      ( accuracyLimit ),
                                      DLOG::DLOG_SCALE_NONE,
                                      DLOG::DLOG_UNIT_DEGREE,
                                      "AD5560 DIE temperature");


    //Init ADC config
    VI_DIAGS().RegWrite(mypins,DPS_MEASURE_CONFIG,DPS_MEASURE_CONFIG_SAMPLE_PERIOD_WE |
                                                  DPS_MEASURE_CONFIG_AVG_COUNT_WE |
                                                  //DPS_MEASURE_CONFIG_OS_WE |
                                                  DPS_MEASURE_CONFIG_STORE_ALL_WE);
    VI_DIAGS().RegWrite(mypins,DPS_ADC_CONFIG,    DPS_ADC_CONFIG_OS_WE | (0 << DPS_ADC_CONFIG_OS_OFFSET));    //Set OS-Bits
    
    
    //Disconnect DGS AD5560 to GND
    VI_DIAGS().RegWrite(mypins,AD5560_DPS_REG2, AD5560_DPS_REG2_GPO_WE);

    //Wait switch to be closed
    LTXC::Cosmos::MicroSecDelay::wait(1000); //stable wait, but could be optimized
    
    // restore calibration values
    WriteDefaultCalToHardware();
    
    return (dlogPassed) ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}
