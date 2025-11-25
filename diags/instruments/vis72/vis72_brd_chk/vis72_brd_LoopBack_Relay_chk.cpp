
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
/// \file     vis72_brd_LoopBack_Relay_chk.cpp
/// \brief    checks the right functionality of the photomos which switches the
///           AD5560- High-force to the Hif of the cal-segment.
///
///
/////////////////////////////////////////////////////////////////////////////////////

#include <iostream>
#include "vis72_brd_LoopBack_Relay_chk.h"

using namespace LTXC;
using namespace LTXC::DCVAPI;
using namespace LTXC::PHX_VIS72::SEG1::HAWK;

/**
 * This test checks if the connection of the AD5560 Force signal to the Calibration Bus
 * relays. The K002_Cx_Gx_Bx Relays are tested. The relays are controlled by the port-expanders
 * that are connected to the different groups. 
 *
 * @return single PASS/FAIL result of the task
 */
LTXC::DCVAPI::DiagStatus vis72_brd_LoopBack_Relay_chk::RunTask()
{
    bool dlogPassed(true);
    bool retrieveXmlParams( true );
    int calRelays = 0;
    IntM1D measResult;
    int Sim_Result;
    float Resolution,Vref,Rsense;
    UTL::PinML mypins = UTL_VOID;

    Vref = 5.000;

    /* Parameters which are retrieved from the XML file */
    int     XMLPARAM_tnStart;
    int     XMLPARAM_tnEnd;

    retrieveXmlParams &= DiagSupportAPI::GetCharParameter("TN_START",XMLPARAM_tnStart );
    retrieveXmlParams &= DiagSupportAPI::GetCharParameter("TN_END",XMLPARAM_tnEnd );

    DLOG::DLogTestTitle("LoopBack relay Checker",  XMLPARAM_tnStart, XMLPARAM_tnEnd);
    
    double accuracyLimit;
    double specLo,specHi;
    retrieveXmlParams &= DiagSupportAPI::GetTaskLimits("TN_ACCURACY" ,accuracyLimit, specLo, specHi, 0.0001, 0.0, 0.0 );
    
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

    FloatM1D measCurrentOpen(mypins.GetNumPins());
    FloatM1D measCurrentClosed(mypins.GetNumPins());

    //Connect the 1kOhm on the Calbus
    calRelays = VIS72::VI::REL_CON_RES_1_KOHM;
    SetCalibrationRelay( mypins, (VIS72::VI::VIS72_CALIBRATION_RELAYS) ( calRelays ), true );

    //Reset AD5560
    VI_DIAGS().RegWrite(mypins, RESET_AD5560, RESET_AD5560_RESET_WE | RESET_AD5560_RESET);
    //Wait until Reset is Done
    LTXC::Cosmos::MicroSecDelay::wait(1000); //stable wait, but could be optimized

    //Wait until DPS Ready
    VI.SetTimeout(0.02);
    if (VI.Wait(mypins).AnyEqual(true))
    {
        utl_IPinMLIter pinIter(UTL_GetInternalPinML(mypins).Begin());
        DLOG::DLogFailMessage( (*pinIter).GetBoardSlot(), (*pinIter).GetBoardChannel(), 0, "A timeout occured" , "");
    }

    //Power Up the AD5560
    LTXC::Cosmos::MicroSecDelay::wait(2500000); //stable wait, but could be optimized

    //Connect the internal 10k sense connection, Connect DGS AD5560 to GND
    VI_DIAGS().RegWrite(mypins,AD5560_DPS_REG2, AD5560_DPS_REG2_SF0_WE |
                                                AD5560_DPS_REG2_INT10K_WE | AD5560_DPS_REG2_INT10K |
                                                AD5560_DPS_REG2_GUARD_WE | AD5560_DPS_REG2_GUARD |
                                                AD5560_DPS_REG2_GPO_WE | AD5560_DPS_REG2_GPO);
    //Disable the Clamps
    VI_DIAGS().RegWrite(mypins,AD5560_DPS_REG1, AD5560_DPS_REG1_CLEN_WE);
    //
    VI_DIAGS().RegWrite(mypins,SWITCH_CONTROL, SWITCH_CONTROL_CON_PVM_WE |
                                               SWITCH_CONTROL_CAL_MOS_WE |
                                               SWITCH_CONTROL_CBIT_WE |
                                               SWITCH_CONTROL_BYPASS_WE);

    //Set MI Range to 2.5mA
    VI_DIAGS().RegWrite(mypins,AD5560_DPS_REG1, AD5560_DPS_REG1_I_WE | (0x3<<AD5560_DPS_REG1_I_OFFSET));
    Rsense=200;

    //Connect MEASOUT to ISense and Enable
    VI_DIAGS().RegWrite(mypins,AD5560_DPS_REG1, AD5560_DPS_REG1_ME_WE | (0x9 << AD5560_DPS_REG1_ME_OFFSET));

    //MEASOUT Gain=0.2
    //MI Gain=20
    VI_DIAGS().RegWrite(mypins,AD5560_SYS_CTRL, (AD5560_SYS_CTRL_GAIN_WE | (0x2 << AD5560_SYS_CTRL_GAIN_OFFSET)));


    //Set the force voltage on 1V
    VI_DIAGS().RegWrite(mypins,AD5560_FIN_DAC_X1, 0x27D0);

    //Wait switch to be closed
    LTXC::Cosmos::MicroSecDelay::wait(1000); //stable wait, but could be optimized
    //Enable the AD5560 Chip
    VI_DIAGS().RegWrite(mypins,AD5560_DPS_REG1, AD5560_DPS_REG1_SW_INH_WE | AD5560_DPS_REG1_SW_INH);

    Resolution=(20.0/0x1000000);
    //************************************************************************************************
    //ADC Setup
    //
    //Sample Period = 12uS, Single Sample, OS=0, Only the measurement is stored
    VI_DIAGS().RegWrite(mypins,DPS_MEASURE_CONFIG,DPS_MEASURE_CONFIG_SAMPLE_PERIOD_WE |  0x0002 |
                                                  DPS_MEASURE_CONFIG_AVG_COUNT_WE | 0x700 |
                                                  //DPS_MEASURE_CONFIG_OS_WE |
                                                  DPS_MEASURE_CONFIG_STORE_ALL_WE);
    VI_DIAGS().RegWrite(mypins,DPS_ADC_CONFIG,    DPS_ADC_CONFIG_OS_WE);    //Clear OS-Bits

    //ADC Range is +/-10V
    VI_DIAGS().RegWrite(mypins,DPS_SETTLING_DELAY, DPS_SETTLING_DELAY_RANGE_WE | DPS_SETTLING_DELAY_RANGE);
    
    //Settling Delay = 100
    VI_DIAGS().RegWrite(mypins,DPS_SETTLING_DELAY, DPS_SETTLING_DELAY_DELAY_WE | 100);

    //************************************************************************************************

    DCVSelectMode(SELECT_SERIAL);
    while(DCVSelectNextPins(mypins))
    {
        int ptr = GetPinMLIndex(mypins[0]);

        LTXC::Cosmos::MicroSecDelay::wait(10000); //stable wait, but could be optimized

        //Start the ADC Measurement
        VI_DIAGS().RegWrite(mypins,START_MEASUREMENT, START_MEASUREMENT_DPS_WE | START_MEASUREMENT_DPS);

//        LTXC::Cosmos::MicroSecDelay::wait(10000); //stable wait, but could be optimized
        //Wait until DPS Ready
        VI.SetTimeout(0.02);
        if (VI.Wait(mypins).AnyEqual(true))
        {
            utl_IPinMLIter pinIter(UTL_GetInternalPinML(mypins).Begin());
            DLOG::DLogFailMessage( (*pinIter).GetBoardSlot(), (*pinIter).GetBoardChannel(), 0, "A timeout occured" , "");
        }

        Sim_Result = ((int)(((0.5125 * Vref))/Resolution) & 0xFFFFFF);  
        measResult = VI_DIAGS().RegRead(mypins, MEASURED_VALUE,Sim_Result);

        //Sign extend
        if (measResult[SITE_1][0] & 0x800000) measResult[SITE_1][0]=measResult[SITE_1][0] | 0xFF000000;
        else measResult[SITE_1][0]=measResult[SITE_1][0] & 0x00FFFFFF;
        measCurrentOpen[SITE_1][ptr] = measResult[SITE_1][0] * Resolution;
        measCurrentOpen[SITE_1][ptr] = (measCurrentOpen[SITE_1][ptr] - (0.5125 * Vref));
        measCurrentOpen[SITE_1][ptr] = (measCurrentOpen[SITE_1][ptr]/(Rsense*20*0.2));

        //Connect LoopBack Relay to the Calbus
        VI_DIAGS().RegWrite(mypins,SWITCH_CONTROL, SWITCH_CONTROL_CAL_MOS_WE | SWITCH_CONTROL_CAL_MOS);
        LTXC::Cosmos::MicroSecDelay::wait(10000); //stable wait, but could be optimized

        //Start the ADC Measurement
        VI_DIAGS().RegWrite(mypins,START_MEASUREMENT, START_MEASUREMENT_DPS_WE | START_MEASUREMENT_DPS);

        LTXC::Cosmos::MicroSecDelay::wait(10000); //stable wait, but could be optimized
        //Wait until DPS Ready
        VI.SetTimeout(2);
        if (VI.Wait(mypins).AnyEqual(true))
        {
            utl_IPinMLIter pinIter(UTL_GetInternalPinML(mypins).Begin());
            DLOG::DLogFailMessage( (*pinIter).GetBoardSlot(), (*pinIter).GetBoardChannel(), 0, "A timeout occured" , "");
        }

        Sim_Result = ((int)(((0.001*(Rsense*20*0.2))+(0.5125 * Vref))/Resolution) & 0xFFFFFF);  
        measResult = VI_DIAGS().RegRead(mypins, MEASURED_VALUE,Sim_Result);

        //Sign extend
        if (measResult[SITE_1][0] & 0x800000) measResult[SITE_1][0]=measResult[SITE_1][0] | 0xFF000000;
        else measResult[SITE_1][0]=measResult[SITE_1][0] & 0x00FFFFFF;
        measCurrentClosed[SITE_1][ptr] = measResult[SITE_1][0] * Resolution;
        measCurrentClosed[SITE_1][ptr] = (measCurrentClosed[SITE_1][ptr] - (0.5125 * Vref));
        measCurrentClosed[SITE_1][ptr] = (measCurrentClosed[SITE_1][ptr]/(Rsense*20*0.2));

        //Disconnect LoopBack Relay to the Calbus
        VI_DIAGS().RegWrite(mypins,SWITCH_CONTROL, SWITCH_CONTROL_CAL_MOS_WE);
        LTXC::Cosmos::MicroSecDelay::wait(10000); //stable wait, but could be optimized
    }


    DCVSelectMode(SELECT_PARALLEL);
    DCVSelectFirstPins(mypins);
    dlogPassed &= logMultiPinsResult(
                                    mypins,
                                    testId,
                                    measCurrentOpen,                //Measured Current
                                    0,                              //No Current Flowing (No Load)
                                    ( accuracyLimit ),
                                    DLOG::DLOG_SCALE_NONE,
                                    DLOG::DLOG_UNIT_AMP,
                                    "MI when Loopback is Open");
    testId++;
    
    double ExpectedCurrent;      
    DiagSupportAPI::GetTaskLimits("LOOPBACK_RELAY_CURRENT" ,    ExpectedCurrent, specLo, specHi, 0.001, 0.0, 0.0 );
                    
    dlogPassed &= logMultiPinsResult(
                                    mypins,
                                    testId,
                                    measCurrentClosed,              //Measured Current
                                    ExpectedCurrent,                          //1mA Current Flowing through the LoopBack Relay
                                    ( accuracyLimit ),
                                    DLOG::DLOG_SCALE_NONE,
                                    DLOG::DLOG_UNIT_AMP,
                                    "MI when Loopback is Closed");

    //**************************************************************************
    DCVSelectMode(SELECT_PARALLEL);
    DCVSelectFirstPins(mypins);

    //Disconnect the 1kOhm resistor
    SetCalibrationRelay( mypins, (VIS72::VI::VIS72_CALIBRATION_RELAYS) ( calRelays ), false );

    //Init ADC config
    VI_DIAGS().RegWrite(mypins,DPS_MEASURE_CONFIG,DPS_MEASURE_CONFIG_SAMPLE_PERIOD_WE |
                                                  DPS_MEASURE_CONFIG_AVG_COUNT_WE |
                                                  //DPS_MEASURE_CONFIG_OS_WE |
                                                  DPS_MEASURE_CONFIG_STORE_ALL_WE);
    VI_DIAGS().RegWrite(mypins,DPS_ADC_CONFIG,    DPS_ADC_CONFIG_OS_WE);    //Clear OS-Bits
    
    //Disable the AD5560 Chip
    VI_DIAGS().RegWrite(mypins,AD5560_DPS_REG1, AD5560_DPS_REG1_SW_INH_WE);

    //Wait switch to be closed
    LTXC::Cosmos::MicroSecDelay::wait(1000); //stable wait, but could be optimized

    //Disconnect the internal 10k sense connection, Disconnect DGS AD5560 to GND
    VI_DIAGS().RegWrite(mypins,AD5560_DPS_REG2, AD5560_DPS_REG2_INT10K_WE |
                                                AD5560_DPS_REG2_GUARD_WE |
                                                AD5560_DPS_REG2_GPO_WE);

    //Power Down the AD5560
    VI_DIAGS().RegWrite(mypins,AD5560_SYS_CTRL, AD5560_SYS_CTRL_PD_WE);

    // restore calibration values
    WriteDefaultCalToHardware();

    return (dlogPassed) ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}
