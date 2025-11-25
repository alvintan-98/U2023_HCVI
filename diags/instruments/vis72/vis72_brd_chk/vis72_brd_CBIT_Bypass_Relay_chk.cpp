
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
/// \file     vis72_brd_CBIT_Bypass_Relay_chk.cpp
/// \brief    Tests if the CBit bits on the TMU FPGA are set when these are accessed 
///           from the SW. These CBit bits are outputs of a 72-bits shift register.
///           Tests if the ByPass bits on the TMU FPGA are set when these are 
///           accessed from the SW. These ByPass bit are outputs of a 72-bits shift 
///           register.
///
/////////////////////////////////////////////////////////////////////////////////////

#include <iostream>
#include "vis72_brd_CBIT_Bypass_Relay_chk.h"

using namespace LTXC;
using namespace LTXC::DCVAPI;
using namespace LTXC::PHX_VIS72::SEG1::HAWK;

/**
 * RunTask is the "meat" of the vis72 diagnostic task.  This is where measurements are made,
 * and results are datalogged.
 *
 * @return single PASS/FAIL result of the task
 */
LTXC::DCVAPI::DiagStatus vis72_brd_CBIT_Bypass_Relay_chk::RunTask()
{
    bool dlogPassed(true);
    bool retrieveXmlParams( true );
    IntM1D Single_Data;
    IntM1D measResult;
    int ptr;
    int Sim_Result;
    double Resolution,Expected_Current, Rsense;
    double Vmin,Vref,Vmid;
    UTL::PinML mypins = UTL_VOID;
    std::ostringstream Str_Value;

    Vref = 5.000;
    
    /* Parameters which are retrieved from the XML file */
    int     XMLPARAM_tnStart;
    int     XMLPARAM_tnEnd;
    double  XMLPARAM_Accuracy;


    retrieveXmlParams &= DiagSupportAPI::GetCharParameter("TN_START",XMLPARAM_tnStart );
    retrieveXmlParams &= DiagSupportAPI::GetCharParameter("TN_END",XMLPARAM_tnEnd );

    DLOG::DLogTestTitle("CBIT Bypass Relay Checker",  XMLPARAM_tnStart, XMLPARAM_tnEnd);
    
    double accuracyLimit,specLo,specHi;
    retrieveXmlParams &= DiagSupportAPI::GetTaskLimits("TN_ACCURACY" ,  accuracyLimit, specLo, specHi, 0.00005, 0.0, 0.0 );

    if( false == retrieveXmlParams )
    {
        DCVSelectMode( SELECT_PARALLEL );
        DCVSelectFirstPins( mypins );
        DLOG::DLogFailMessage( (*UTL_GetInternalPinML(mypins).Begin()).GetBoardSlot(), 0, 0, "Error while retrieving parameters from XML", "");
        return DCVAPI::DIAGSTATUS_FAIL;
    }

    int testId=0;

    DCVSelectMode(SELECT_PARALLEL);
    DCVSelectFirstPins(mypins);
    FloatM1D measPassFail(mypins.GetNumPins(), 0);

    //Set the CAL_SNS on 5V. This can be done by forcing a voltage of 5V by an AD5560 (DPS0). Then close SW9 in the
    //AD5560. The set the CON_GRP1_SNS and CON_CAL_SNS high this connects the SYS_SNS to the CAL_SNS.

    //************************************************************************************************
    //Setup the DPS (AD5560) to apply a voltage to the ADC.
    //************************************************************************************************
    DCVSelectMode(SELECT_PARALLEL);
    DCVSelectFirstPins(mypins);

    //Reset AD5560
    VI_DIAGS().RegWrite(mypins, RESET_AD5560, RESET_AD5560_RESET_WE | RESET_AD5560_RESET);
    //Wait until Reset is Done
    VI.SetTimeout(0.02);
    if (VI.Wait(mypins).AnyEqual(true))
    {  
       utl_IPinMLIter pinIter(UTL_GetInternalPinML(mypins).Begin());
       DLOG::DLogFailMessage( (*pinIter).GetBoardSlot(), (*pinIter).GetBoardChannel(), 0, "A timeout occured" , "");
    }
        
    //Change the Current range to 2.5mA
    VI_DIAGS().RegWrite(mypins,AD5560_DPS_REG1, AD5560_DPS_REG1_I_WE | (0x3 << AD5560_DPS_REG1_I_OFFSET));

    //Enable the Kelvin Alarm
    VI_DIAGS().RegWrite(mypins,AD5560_ALARM_REG,AD5560_ALARM_REG_DIS_DUTALM_WE);
    
    //Disable the Clamps
    VI_DIAGS().RegWrite(mypins,AD5560_DPS_REG1, AD5560_DPS_REG1_CLEN_WE);
    
    VI_DIAGS().RegWrite(mypins,AD5560_CLL_DAC_X1, 0x1BFF);      //ICLL = maximum of the Current Range
    VI_DIAGS().RegWrite(mypins,AD5560_CLH_DAC_X1, 0xE400);      //ICLH = maximum of the Current Range
    
    //MEASOUT Gain=0.2
    //MI Gain=20
    VI_DIAGS().RegWrite(mypins,AD5560_SYS_CTRL, (AD5560_SYS_CTRL_GAIN_WE | (0x2 << AD5560_SYS_CTRL_GAIN_OFFSET)));
    
    //Connect MEASOUT to ISense and Enable
    VI_DIAGS().RegWrite(mypins,AD5560_DPS_REG1, AD5560_DPS_REG1_ME_WE | (0x9 << AD5560_DPS_REG1_ME_OFFSET));
    
    //The maximum OSD allowed is 5.6V this is done to avoid a KELVIN alarm
    VI_DIAGS().RegWrite(mypins,AD5560_OSD_DAC_X, 0xFFFF);
    
    //Wait switch to be closed
    LTXC::Cosmos::MicroSecDelay::wait(1000); //stable wait, but could be optimized

    //Enable the AD5560 Chip
    VI_DIAGS().RegWrite(mypins,AD5560_DPS_REG1, AD5560_DPS_REG1_SW_INH_WE | AD5560_DPS_REG1_SW_INH);

    //Force 0.5V
    VI_DIAGS().RegWrite(mypins,AD5560_FIN_DAC_X1, 0x2221);
    
    //Force 2V
    //VI_DIAGS().RegWrite(mypins,AD5560_FIN_DAC_X1, 0x3331);
    
    VI_DIAGS().RegWrite(mypins,DDR_CAPTURE_POINTER, 0x00000000);
    
    //Clear the memory with pre-defined data
    for (ptr=0; ptr<10; ptr++) {
        VI_DIAGS().RegWrite(mypins,CAPTURE_MEMORY_DATA, 0);
    }

    //************************************************************************************************
    //Setup the ADC to do the measurement.
    //************************************************************************************************

    //Set Measurement Buffer Pointer
    VI_DIAGS().RegWrite(mypins,MEAS_BUF_POINTER, 0x00000000);

    //Write Configuration
    //Sample Period = 12uS, Single Sample, OS=0, Only the measurement is stored
    VI_DIAGS().RegWrite(mypins,DPS_MEASURE_CONFIG,DPS_MEASURE_CONFIG_SAMPLE_PERIOD_WE |  0x0010 |
                                                  DPS_MEASURE_CONFIG_AVG_COUNT_WE | 0x700 |                                                  
                                                  DPS_MEASURE_CONFIG_STORE_ALL_WE);
    VI_DIAGS().RegWrite(mypins,DPS_ADC_CONFIG,    DPS_ADC_CONFIG_OS_WE);                    //Set OS-Bit to 0

    //ADC Range is +/-10V
    VI_DIAGS().RegWrite(mypins,DPS_SETTLING_DELAY, DPS_SETTLING_DELAY_RANGE_WE | DPS_SETTLING_DELAY_RANGE |
                                                   DPS_SETTLING_DELAY_DELAY_WE);

    //************************************************************************************************
    
    Resolution=(20.0/0x1000000);
    Rsense=200;
    measPassFail=0;     //All Pass
    FloatM1D measAverageValueCurrent(mypins.GetNumPins());
    
    for (int Condition=0; Condition<5; Condition++)
    {
        DCVSelectMode(SELECT_PARALLEL);
        DCVSelectFirstPins(mypins);
        
        Str_Value.str("");
        
        double specLo;
        double specHi;
        switch(Condition)
        {
            case 0: //Open both switches
                    VI_DIAGS().RegWrite(mypins,SWITCH_CONTROL, SWITCH_CONTROL_BYPASS_WE | SWITCH_CONTROL_CBIT_WE);
                    Str_Value << "BYPASS and CBIT Open";
                    Expected_Current = 0.0;
                    break;
            case 1: //Close BYPASS switch
                    VI_DIAGS().RegWrite(mypins,SWITCH_CONTROL, SWITCH_CONTROL_BYPASS_WE | SWITCH_CONTROL_BYPASS);
                    Expected_Current = 0.0;
                    Str_Value << "BYPASS Closed and CBIT Open";
                    break;
            case 2: //Close both switches
                    VI_DIAGS().RegWrite(mypins,SWITCH_CONTROL, SWITCH_CONTROL_CBIT_WE | SWITCH_CONTROL_CBIT);
                    //The Sense react different when the force/sense lines are wide apart
                    //The Voltage on the Force line goes to 1.7V and not to the expected 5.5V.
                    //For testing the CBIT and BYPASS relais this is sufficient.
                    DiagSupportAPI::GetTaskLimits("CBIT_BYPASS_CURRENT_LIMIT" ,  Expected_Current, specLo, specHi, 118e-6, 0.0, 0.0 );
                    Str_Value << "BYPASS and CBIT Closed";
                    break;
            case 3: //Open BYPASS switches
                    VI_DIAGS().RegWrite(mypins,SWITCH_CONTROL, SWITCH_CONTROL_BYPASS_WE);
                    Expected_Current = 0.0;
                    Str_Value << "BYPASS Open and CBIT Closed";
                    break;
            case 4: //Open BYPASS switches
                    VI_DIAGS().RegWrite(mypins,SWITCH_CONTROL, SWITCH_CONTROL_CBIT_WE);
                    Expected_Current = 0.0;
                    Str_Value << "BYPASS and CBIT Open";
                    break;
        }
         
        //Settling time AD5560
        LTXC::Cosmos::MicroSecDelay::wait(20000); //stable wait, but could be optimized
         
        //Start the ADC Measurement
        VI_DIAGS().RegWrite(mypins,START_MEASUREMENT, START_MEASUREMENT_DPS_WE | START_MEASUREMENT_DPS);

        //Settling time AD5560
        LTXC::Cosmos::MicroSecDelay::wait(1000); //stable wait, but could be optimized
  
        //Wait until DPS Ready
        VI.SetTimeout(0.02);
        if (VI.Wait(mypins).AnyEqual(true))
        {  
            utl_IPinMLIter pinIter(UTL_GetInternalPinML(mypins).Begin());
            DLOG::DLogFailMessage( (*pinIter).GetBoardSlot(), (*pinIter).GetBoardChannel(), 0, "A timeout occured" , "");
        }
          
        DCVSelectMode(SELECT_SERIAL);
        while(DCVSelectNextPins(mypins))
        {
            Sim_Result = ((int)(((Expected_Current*(Rsense*20*0.2))+(0.5125 * Vref))/Resolution) & 0xFFFFFF);            
            measResult = VI_DIAGS().RegRead(mypins, MEASURED_VALUE,Sim_Result);

            //Sign extend
            if (measResult[SITE_1][0] & 0x800000) measResult[SITE_1][0]=measResult[SITE_1][0] | 0xFF000000;
            else measResult[SITE_1][0]=measResult[SITE_1][0] & 0x00FFFFFF;
            measAverageValueCurrent[SITE_1][GetPinMLIndex(mypins[0])] = measResult[SITE_1][0] * Resolution;
//                std::cout << "Voltage for MI: "<< measAverageValueCurrent[SITE_1][ptr] <<endl;
            measAverageValueCurrent[SITE_1][GetPinMLIndex(mypins[0])] = (measAverageValueCurrent[SITE_1][GetPinMLIndex(mypins[0])] - (0.5125 * Vref));
            measAverageValueCurrent[SITE_1][GetPinMLIndex(mypins[0])] = (measAverageValueCurrent[SITE_1][GetPinMLIndex(mypins[0])]/(Rsense*20*0.2));
//                std::cout << "MI: "<< measAverageValueCurrent[SITE_1][ptr] <<endl;
        }
        
        DCVSelectMode(SELECT_PARALLEL);
        DCVSelectFirstPins(mypins);

        dlogPassed &= logMultiPinsResult(
                                        mypins,
                                        testId,
                                        measAverageValueCurrent,                    //Measured Current
                                        Expected_Current,                           //Expected Current
                                        ( accuracyLimit ),
                                        DLOG::DLOG_SCALE_MILLI,
                                        DLOG::DLOG_UNIT_AMP,
                                        Str_Value);

         testId = testId +1;
    }
     
    VI_DIAGS().RegWrite(mypins,SWITCH_CONTROL, SWITCH_CONTROL_BYPASS_WE | SWITCH_CONTROL_CBIT_WE);
    
    //Set the OSD back to 0.6V
    VI_DIAGS().RegWrite(mypins,AD5560_OSD_DAC_X, 0x1FFF);

    //Init ADC config
    VI_DIAGS().RegWrite(mypins,DPS_MEASURE_CONFIG,DPS_MEASURE_CONFIG_SAMPLE_PERIOD_WE |
                                                  DPS_MEASURE_CONFIG_AVG_COUNT_WE |
                                                  //DPS_MEASURE_CONFIG_OS_WE |
                                                  DPS_MEASURE_CONFIG_STORE_ALL_WE);
    VI_DIAGS().RegWrite(mypins,DPS_ADC_CONFIG,    DPS_ADC_CONFIG_OS_WE | (0 << DPS_ADC_CONFIG_OS_OFFSET));    //Set OS-Bits
    
    //Disable the AD5560 Chip
    VI_DIAGS().RegWrite(mypins,AD5560_DPS_REG1, AD5560_DPS_REG1_SW_INH_WE);

    //Wait switch to be closed
    LTXC::Cosmos::MicroSecDelay::wait(1000); //stable wait, but could be optimized

    //Disconnect the internal 10k sense connection, Disconnect DGS AD5560 to GND
    VI_DIAGS().RegWrite(mypins,AD5560_DPS_REG2, AD5560_DPS_REG2_INT10K_WE |
                                                AD5560_DPS_REG2_GUARD_WE |
                                                AD5560_DPS_REG2_GPO_WE );

    //Power Down the AD5560
    VI_DIAGS().RegWrite(mypins,AD5560_SYS_CTRL, AD5560_SYS_CTRL_PD_WE);

    // restore calibration values
    WriteDefaultCalToHardware();
    
    return (dlogPassed) ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}
