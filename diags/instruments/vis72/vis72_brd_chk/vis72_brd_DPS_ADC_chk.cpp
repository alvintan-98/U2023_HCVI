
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
/// \file     vis72_brd_DPS_ADC_chk.cpp
/// \brief    The purpose of this test is to check the functionality 
///           of the AD7608 interface in the DPS FPGA. 
///
///
/////////////////////////////////////////////////////////////////////////////////////

#include <iostream>
#include <sstream>
#include "vis72_brd_DPS_ADC_chk.h"

using namespace LTXC;
using namespace LTXC::DCVAPI;
using namespace LTXC::PHX_VIS72::SEG1::HAWK;

/**
 * RunTask is the "meat" of the vis72 diagnostic task.  This is where measurements are made,
 * and results are datalogged.
 *
 * @return single PASS/FAIL result of the task
 */
LTXC::DCVAPI::DiagStatus vis72_brd_DPS_ADC_chk::RunTask()
{
    int Offset_ADC;
    bool dlogPassed(true);
    bool retrieveXmlParams( true );
    int /*DPS_No,*/ ptr,Range,TestFlag;
    //int ADC_Conversion_Time;
    IntM1D measResult;
    IntM1D measResult1;
    IntM1D measDDR2Result;
    IntM1D Single_Data;
    IntM2D Read_Data;
    int Sim_Result;
    float Vmeas,Vmaximum,Vminimum;
    float Resolution,Vmin,Vref,/*Vmid,*/ Rsense;
    UTL::PinML mypins = UTL_VOID;
    std::ostringstream Str_Value;
    std::ostringstream cmd;

    Offset_ADC = 0x00002891;
    Vref = 5.000;
    Vmin = -5.125*Vref*((float)Offset_ADC/65536);
    //Vmid = -5.125*Vref*((32768-(float)Offset_ADC)/65536);

    /* Parameters which are retrieved from the XML file */
    int     XMLPARAM_tnStart;
    int     XMLPARAM_tnEnd;
    int     XMLPARAM_nrErrorLogs;
    double  XMLPARAM_Accuracy;

    retrieveXmlParams &= DiagSupportAPI::GetCharParameter("TN_START",XMLPARAM_tnStart );
    retrieveXmlParams &= DiagSupportAPI::GetCharParameter("TN_END",XMLPARAM_tnEnd );
    retrieveXmlParams &= DiagSupportAPI::GetCharParameter("TN_MAX_ERRORS",XMLPARAM_nrErrorLogs );
       
    DLOG::DLogTestTitle("DPS ADC Checker", XMLPARAM_tnStart, XMLPARAM_tnEnd);
    
    double accuracyLimit,specLo,specHi;
    retrieveXmlParams &= DiagSupportAPI::GetTaskLimits("TN_ACCURACY" ,  XMLPARAM_Accuracy, specLo, specHi, 0.1, 0.0, 0.0 );
    double  XMLPARAM_Noise;
    retrieveXmlParams &= DiagSupportAPI::GetTaskLimits("TN_NOISE_LIMIT" ,  XMLPARAM_Noise, specLo, specHi, 0.021, 0.0, 0.0 );
    
    if( false == retrieveXmlParams )
    {
        DCVSelectMode( SELECT_PARALLEL );
        DCVSelectFirstPins( mypins );
        DLOG::DLogFailMessage( (*UTL_GetInternalPinML(mypins).Begin()).GetBoardSlot(), 0, 0, "Error while retrieving parameters from XML", "");
        return DCVAPI::DIAGSTATUS_FAIL;
    }

    int testId=0;

    accuracyLimit=XMLPARAM_Accuracy;

    // Create array for the Number of Fails counter to log pro VI
    FloatM1D numberOfFailsToLog(DCVTaskPins().GetNumPins(), XMLPARAM_nrErrorLogs );
    // Create array for result flags and initialize to all pass (0)
    FloatM1D measPassFail(DCVTaskPins().GetNumPins(), 0);

    //************************************************************************************************
    //Setup the DPS (AD5560) to apply a voltage to the ADC.
    //************************************************************************************************
    DCVSelectMode(SELECT_PARALLEL);
    DCVSelectFirstPins(mypins);

    //Reset AD5560
    VI_DIAGS().RegWrite(mypins, RESET_AD5560, RESET_AD5560_RESET_WE | RESET_AD5560_RESET);
    //Wait until Reset Ready
    VI.SetTimeout(0.02);
    if (VI.Wait(mypins).AnyEqual(true))
    {
        utl_IPinMLIter pinIter(UTL_GetInternalPinML(mypins).Begin());
        DLOG::DLogFailMessage( (*pinIter).GetBoardSlot(), (*pinIter).GetBoardChannel(), 0, "A timeout occured" , "");
    }

    //Power Up the AD5560
    VI_DIAGS().RegWrite(mypins,AD5560_SYS_CTRL, AD5560_SYS_CTRL_PD_WE | AD5560_SYS_CTRL_PD);
    LTXC::Cosmos::MicroSecDelay::wait(2500000); //stable wait, but could be optimized
    
    //Connect the internal 10k sense connection
    VI_DIAGS().RegWrite(mypins,AD5560_DPS_REG2, AD5560_DPS_REG2_INT10K_WE | AD5560_DPS_REG2_INT10K);

    //Change the Current range to 25mA
    VI_DIAGS().RegWrite(mypins,AD5560_DPS_REG1, AD5560_DPS_REG1_I_WE | (0x4 << AD5560_DPS_REG1_I_OFFSET));
    
    //Disable the Clamps
    VI_DIAGS().RegWrite(mypins,AD5560_DPS_REG1, AD5560_DPS_REG1_CLEN_WE);
    //Connect DGS AD5560 to GND and disconnect the rest
    VI_DIAGS().RegWrite(mypins,AD5560_DPS_REG2, AD5560_DPS_REG2_GPO_WE | AD5560_DPS_REG2_GPO);
    
    //Wait switch to be closed
    LTXC::Cosmos::MicroSecDelay::wait(1000); //stable wait, but could be optimized

    //Enable the AD5560 Chip
    VI_DIAGS().RegWrite(mypins,AD5560_DPS_REG1, AD5560_DPS_REG1_SW_INH_WE | AD5560_DPS_REG1_SW_INH);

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
    VI_DIAGS().RegWrite(mypins,DPS_MEASURE_CONFIG,DPS_MEASURE_CONFIG_SAMPLE_PERIOD_WE |  0x0002 |
                                                  DPS_MEASURE_CONFIG_AVG_COUNT_WE | 0x700 |
                                                  //DPS_MEASURE_CONFIG_OS_WE |
                                                  DPS_MEASURE_CONFIG_STORE_ALL_WE);
    VI_DIAGS().RegWrite(mypins,DPS_ADC_CONFIG,    DPS_ADC_CONFIG_OS_WE);                    //Set OS-Bit to 0

    VI_DIAGS().RegWrite(mypins,DPS_SETTLING_DELAY, DPS_SETTLING_DELAY_RANGE_WE | DPS_SETTLING_DELAY_RANGE |
                                                   DPS_SETTLING_DELAY_DELAY_WE);

    //Connect MEASOUT to VSense and Enable
    VI_DIAGS().RegWrite(mypins,AD5560_DPS_REG1, AD5560_DPS_REG1_ME_WE | (0xA << AD5560_DPS_REG1_ME_OFFSET));

    //Check different ADC conversions in different voltage ranges
    float Step_Size=1.75;
    for (Range=0; Range<4; Range++)
    {
        DCVSelectMode(SELECT_PARALLEL);
        DCVSelectFirstPins(mypins);

        //if (Range==0) MEASOUT Gain=1.0, MI Gain=20, ADC_Range=5V
        //if (Range==1) MEASOUT Gain=1.0, MI Gain=20, ADC_Range=10V
        //if (Range==2) MEASOUT Gain=0.2, MI Gain=20, ADC_Range=5V
        //if (Range==3) MEASOUT Gain=0.2, MI Gain=20, ADC_Range=10V
        VI_DIAGS().RegWrite(mypins,AD5560_SYS_CTRL, (AD5560_SYS_CTRL_GAIN_WE | ((Range & 0x2) << AD5560_SYS_CTRL_GAIN_OFFSET)));
        VI_DIAGS().RegWrite(mypins,DPS_SETTLING_DELAY, DPS_SETTLING_DELAY_RANGE_WE  | ((Range & 0x1) << DPS_SETTLING_DELAY_RANGE_OFFSET));
        if (Range & 0x1)
        {
            Resolution=(20.0/0x1000000);
        }
        else
        {
            Resolution=(10.0/0x1000000);
        }

        DCVSelectMode(SELECT_PER_PVM);
        //DPS_No=0;
        //Now the following voltages are forced by the eight AD5560
        //If (Range==0) (Step=+0.9) (-2.5V ... 5V)
        //  DPS0: -2.5V,  DPS1: -1.6V,  DPS2: -0.7V,  DPS3: 0.2V
        //  DPS4: 1.1V,  DPS5: 2.0V,  DPS6: 2.9V,  DPS7: 3.8V
        //If (Range==1) (Step=+1.75) (-2.5V ... 10V)
        //  DPS0: -2.5V,  DPS1: -0.75V,  DPS2: 1.0V,  DPS3: 2.75V
        //  DPS4: 4.5V,  DPS5: 6.25V,  DPS6: 8.0V,  DPS7: 9.75V
        ///If (Range==2 or 3) (Step=+3.2) (-2.5V ... 20V)
        //  DPS0: -2.5V,  DPS1: 0.7V,  DPS2: 3.9V,  DPS3: 7.1V
        //  DPS4: 10.3V,  DPS5: 13.5V,  DPS6: 16.7V,  DPS7: 19.9V
        std::ostringstream tempStore;
        while(DCVSelectNextPins(mypins))
        {

            tempStore.str("");
            
            int PinIndex = (*UTL_GetInternalPinML(mypins).Begin()).GetBoardChannel() % 8;

            Str_Value.str("");
            tempStore.str("");
            
            if (Range==0)
            {
                VI_DIAGS().RegWrite(mypins,AD5560_FIN_DAC_X1, (PinIndex*0x0A3D));
                Step_Size=0.9;
                Str_Value << "DPS MV (5V) ADC Verification";
                tempStore << "DPS MV (5V) ADC Verification";
                accuracyLimit = XMLPARAM_Accuracy;
            }
            else if (Range==1)
            {
                VI_DIAGS().RegWrite(mypins,AD5560_FIN_DAC_X1, (PinIndex*0x13E9));
                Step_Size=1.75;
                Str_Value << "DPS MV (10V) ADC Verification";
                tempStore << "DPS MV (10V) ADC Verification";
                accuracyLimit = XMLPARAM_Accuracy;
            }
            else
            {
                VI_DIAGS().RegWrite(mypins,AD5560_FIN_DAC_X1, (PinIndex*0x2468));
                Step_Size=3.2;
                if (Range==2)
                {
                    Str_Value << "DPS MV (25V) ADC Verification";
                    tempStore << "DPS MV (25V) ADC Verification";
                }
                else
                {
                    Str_Value << "DPS MV (50V) ADC Verification";
                    tempStore << "DPS MV (50V) ADC Verification";
                }
                accuracyLimit = XMLPARAM_Accuracy * 1.5;
            }
            //DPS_No=(DPS_No+1) & 0x7;
        }
        //Settling time AD5560
        LTXC::Cosmos::MicroSecDelay::wait(20000); //stable wait, but could be optimized

        DCVSelectMode(SELECT_PARALLEL);
        DCVSelectFirstPins(mypins);
        //Start the ADC Measurement
        VI_DIAGS().RegWrite(mypins,START_MEASUREMENT, START_MEASUREMENT_DPS_WE | START_MEASUREMENT_DPS);

        //Wait until DPS Ready
        VI.SetTimeout(0.02);
        if (VI.Wait(mypins).AnyEqual(true))
        {
            utl_IPinMLIter pinIter(UTL_GetInternalPinML(mypins).Begin());
            DLOG::DLogFailMessage( (*pinIter).GetBoardSlot(), (*pinIter).GetBoardChannel(), 0, "A timeout occured" , "");
        }

        //DPS_No=0;
        measPassFail=0;     //All Pass
        
        DCVSelectMode(SELECT_PER_PVM);
        while(DCVSelectNextPins(mypins))
        {
            int PinIndex = (*UTL_GetInternalPinML(mypins).Begin()).GetBoardChannel() % 8;

            FloatM1D measAverageValueForceV(mypins.GetNumPins());
            
            Sim_Result = ((Range << MEASURED_VALUE_RANGE_OFFSET) +  ((int)((-2.5+(((float)PinIndex)*Step_Size))/Resolution) & 0xFFFFFF));
            if (Range > 1) Sim_Result = ((Range << MEASURED_VALUE_RANGE_OFFSET) +  ((int)(((-2.5+(((float)PinIndex)*Step_Size))/5 - (Vmin/5))/Resolution) & 0xFFFFFF));               
            //cout << hex << "Sim_Result 0x" << Sim_Result << std::endl;
            
            measResult = VI_DIAGS().RegRead(mypins, MEASURED_VALUE,Sim_Result);

            for (ptr=0; ptr<mypins.GetNumPins(); ptr++)
            {
                //Check the Measure Mode
                if ((measResult[SITE_1][ptr] & MEASURED_VALUE_M_MODE) != 0x00000000)
                {
                    measPassFail[SITE_1][GetPinMLIndex(mypins[ptr])]=1.0;
                    if (numberOfFailsToLog[SITE_1][GetPinMLIndex(mypins[ptr])] > 0)
                    {
                        cmd.str("");
                        cmd << "MODE ERROR";
                        Single_Data=VI_DIAGS().RegRead(mypins, AD5560_DPS_REG1);
                        cmd << "  AD5560_DPS_REG1:" << std::hex << Single_Data[SITE_1][ptr];
                        DLOG::DLogFailMessage( (*UTL_GetInternalPinML(mypins).Begin()).GetBoardSlot(), 0, 0, cmd.str().c_str() , "");
                        --numberOfFailsToLog[SITE_1][GetPinMLIndex(mypins[ptr])];
                    }
                }
                //Check the Control Bits
                if ((measResult[SITE_1][ptr] & MEASURED_VALUE_RANGE) != (Range << MEASURED_VALUE_RANGE_OFFSET))
                {
                    measPassFail[SITE_1][GetPinMLIndex(mypins[ptr])]=1.0;
                    if (numberOfFailsToLog[SITE_1][GetPinMLIndex(mypins[ptr])] > 0)
                    {
                        cmd.str("");
                        cmd << "MEASURED VALUE RANGE ERROR";
                        DLOG::DLogFailMessage( (*UTL_GetInternalPinML(mypins).Begin()).GetBoardSlot(), 0, 0, cmd.str().c_str() , "");
                        --numberOfFailsToLog[SITE_1][GetPinMLIndex(mypins[ptr])];
                    }
                }
                //Check the ADC_OVLD
                if ((measResult[SITE_1][ptr] & MEASURED_VALUE_ADC_OVLD) != 0x00000000)
                {
                    measPassFail[SITE_1][GetPinMLIndex(mypins[ptr])]=1.0;
                    if (numberOfFailsToLog[SITE_1][GetPinMLIndex(mypins[ptr])] > 0)
                    {
                        cmd.str("");
                        cmd << "OVLD ERROR";
                        DLOG::DLogFailMessage( (*UTL_GetInternalPinML(mypins).Begin()).GetBoardSlot(), 0, 0, cmd.str().c_str() , "");
                        --numberOfFailsToLog[SITE_1][GetPinMLIndex(mypins[ptr])];
                    }
                }
//                //Check the ADC_ERROR
//                if ((measResult[SITE_1][ptr] & MEASURED_VALUE_ADC_ERROR) != 0x00000000)
//                {
//                    measPassFail[SITE_1][GetPinMLIndex(mypins[ptr])]=1.0;
//                    if (numberOfFailsToLog[SITE_1][GetPinMLIndex(mypins[ptr])] > 0)
//                    {
//                        cmd.str("");
//                        cmd << "ADC ERROR";
//                        DLOG::DLogFailMessage( (*UTL_GetInternalPinML(mypins).Begin()).GetBoardSlot(), 0, 0, cmd.str().c_str() , "");
//                        --numberOfFailsToLog[SITE_1][GetPinMLIndex(mypins[ptr])];
//                    }
//                }
                //Check the PCL_ERROR
                if ((measResult[SITE_1][ptr] & MEASURED_VALUE_PCL_ERROR) != 0x00000000)
                {
                    measPassFail[SITE_1][GetPinMLIndex(mypins[ptr])]=1.0;
                    if (numberOfFailsToLog[SITE_1][GetPinMLIndex(mypins[ptr])] > 0)
                    {
                        cmd.str("");
                        cmd << "PCL ERROR";
                        DLOG::DLogFailMessage( (*UTL_GetInternalPinML(mypins).Begin()).GetBoardSlot(), 0, 0, cmd.str().c_str() , "");
                        --numberOfFailsToLog[SITE_1][GetPinMLIndex(mypins[ptr])];
                    }
                }

                Single_Data=VI_DIAGS().RegRead(mypins, MEAS_BUF_POINTER,(Range+1));
                if (Single_Data[SITE_1][0] != (Range+1))
                {
                    measPassFail[SITE_1][GetPinMLIndex(mypins[ptr])] = 1.0;
                    if (numberOfFailsToLog[SITE_1][GetPinMLIndex(mypins[ptr])] > 0)
                    {
                        cmd.str("");
                        cmd << "Measure Pointer Not Correct";
                        cmd << std::hex << " Actual Pointer:" << Single_Data[SITE_1][0];
                        cmd << std::hex << " Expected Pointer:" << (Range+1);
                        DLOG::DLogFailMessage( (*UTL_GetInternalPinML(mypins).Begin()).GetBoardSlot(), 0, 0, cmd.str().c_str() , "");
                        --numberOfFailsToLog[SITE_1][GetPinMLIndex(mypins[ptr])];
                    }
                }
                
                //Set Capture Pointer
                VI_DIAGS().RegWrite(mypins,DDR_CAPTURE_POINTER, Range);
                measDDR2Result = VI_DIAGS().RegRead(mypins, CAPTURE_MEMORY_DATA,measResult[SITE_1][ptr]);
                if (measResult[SITE_1][ptr] != measDDR2Result[SITE_1][ptr])
                {
                    measPassFail[SITE_1][GetPinMLIndex(mypins[ptr])] = 1.0;
                    if (numberOfFailsToLog[SITE_1][GetPinMLIndex(mypins[ptr])] > 0)
                    {
                        cmd.str("");
                        cmd << "Memory Contents Not Correct";
                        cmd << std::hex << " measResult:" << measResult[SITE_1][ptr];
                        cmd << std::hex << " measDDR2Result:" << measDDR2Result[SITE_1][ptr];
                        DLOG::DLogFailMessage(  (*UTL_GetInternalPinML(mypins).Begin()).GetBoardSlot(), 0, 0, cmd.str().c_str() , "");
                        --numberOfFailsToLog[SITE_1][GetPinMLIndex(mypins[ptr])];
                    }
                }
                
                //Sign extend
                if (measResult[SITE_1][ptr] & 0x800000) measResult[SITE_1][ptr]=measResult[SITE_1][ptr] | 0xFF000000;
                else measResult[SITE_1][ptr]=measResult[SITE_1][ptr] & 0x00FFFFFF;
                measAverageValueForceV[SITE_1][ptr] = measResult[SITE_1][ptr] * Resolution;
                if (Range > 1)
                {
                    measAverageValueForceV[SITE_1][ptr] = (measAverageValueForceV[SITE_1][ptr] + (Vmin/5))*5;
                }
                //necessary to let the test pass in simulation
                if( using_sim )
                {
                    measAverageValueForceV= -2.5+(((float)PinIndex)*Step_Size);
                    measPassFail = 0;
                }
            }
            Str_Value.str("");
            Str_Value << tempStore.str().c_str();
            
            dlogPassed &= logMultiPinsResult(
                                        mypins,
                                        testId+PinIndex,
                                        measAverageValueForceV,                     //Measured Voltage
                                        -2.5+(((float)PinIndex)*Step_Size),         //Forced Voltage
                                        ( accuracyLimit ),
                                        DLOG::DLOG_SCALE_NONE,
                                        DLOG::DLOG_UNIT_VOLT,
                                        Str_Value);

            //DPS_No=DPS_No+1;
        }
        testId = testId + 0x08;
    }
    DCVSelectMode(SELECT_PARALLEL);
    DCVSelectFirstPins(mypins);
    dlogPassed &= logMultiPinsResult(
                                    mypins,
                                    testId+1,
                                    measPassFail,
                                    0,
                                    0,
                                    DLOG::DLOG_SCALE_NONE,
                                    DLOG::DLOG_UNIT_NONE,
                                    "DPS ADC MV Control Bits Verification"  );

//****************************************************************************
//Measure Current with the ADC
// Check different ADC conversions in different current ranges
//****************************************************************************
    testId = 100;
    DCVSelectMode(SELECT_PARALLEL);
    DCVSelectFirstPins(mypins);

    measPassFail=0;     //All Pass

    //Set Current Clamps to avoid an Overload Alarm
    VI_DIAGS().RegWrite(mypins,AD5560_CLL_DAC_X1, 0x7603);  //-100mA
    VI_DIAGS().RegWrite(mypins,AD5560_CLH_DAC_X1, 0x89FD);  //100mA
    
    //Connect MEASOUT to ISense and Enable
    VI_DIAGS().RegWrite(mypins,AD5560_DPS_REG1, AD5560_DPS_REG1_ME_WE | (0x9 << AD5560_DPS_REG1_ME_OFFSET));

    //MEASOUT Gain=0.2
    //MI Gain=20
    VI_DIAGS().RegWrite(mypins,AD5560_SYS_CTRL, (AD5560_SYS_CTRL_GAIN_WE | (0x2 << AD5560_SYS_CTRL_GAIN_OFFSET)));
    //ADC Range is +/-10V
    VI_DIAGS().RegWrite(mypins,DPS_SETTLING_DELAY, DPS_SETTLING_DELAY_RANGE_WE | DPS_SETTLING_DELAY_RANGE);

    //Check different ADC conversions in different current ranges
    for (Range=0; Range<7; Range++)
    {
        switch(Range)
        {
            case 0: Rsense=100000.0;
                    break;
            case 1: Rsense=20000.0;
                    break;
            case 2: Rsense=2000.0;
                    break;
            case 3: Rsense=200;
                    break;
            case 4: Rsense=20;
                    break;
            case 5: Rsense=1.0;
                    break;
            case 6: Rsense=0.5;
                    break;
        }

        DCVSelectMode(SELECT_PARALLEL);
        DCVSelectFirstPins(mypins);

        //Set the Current Range
        VI_DIAGS().RegWrite(mypins,AD5560_DPS_REG1, AD5560_DPS_REG1_I_WE | (Range<<AD5560_DPS_REG1_I_OFFSET));
        //Start the ADC Measurement
        VI_DIAGS().RegWrite(mypins,START_MEASUREMENT, START_MEASUREMENT_DPS_WE | START_MEASUREMENT_DPS);

        LTXC::Cosmos::MicroSecDelay::wait(1000); //stable wait, but could be optimized
        
        //Wait until DPS Ready
        VI.SetTimeout(0.02);
        if (VI.Wait(mypins).AnyEqual(true))
        {
            utl_IPinMLIter pinIter(UTL_GetInternalPinML(mypins).Begin());
            DLOG::DLogFailMessage( (*pinIter).GetBoardSlot(), (*pinIter).GetBoardChannel(), 0, "A timeout occured" , "");
        }

        //DPS_No=0;
        Resolution=(20.0/0x1000000);

        DCVSelectMode(SELECT_PER_PVM);
        while(DCVSelectNextPins(mypins))
        {
            FloatM1D measAverageValueForceV(mypins.GetNumPins());

            Sim_Result = (0x40000000 + (Range << MEASURED_VALUE_RANGE_OFFSET) +  ((int)((0.5125 * Vref)/Resolution) & 0xFFFFFF));
            
            measResult = VI_DIAGS().RegRead(mypins, MEASURED_VALUE,Sim_Result);
            for (ptr=0; ptr<mypins.GetNumPins(); ptr++)
            {
                //Check the Measure Mode
                if ((measResult[SITE_1][ptr] & MEASURED_VALUE_M_MODE) != 0x40000000) 
                {
                    measPassFail[SITE_1][ptr]=1.0;
                    if (numberOfFailsToLog[SITE_1][GetPinMLIndex(mypins[ptr])] > 0)
                    {
                        cmd.str("");
                        cmd << "MODE ERROR";
                        cmd << std::hex << " measResult:" << measResult[SITE_1][ptr];
                        DLOG::DLogFailMessage(  (*UTL_GetInternalPinML(mypins).Begin()).GetBoardSlot(), 0, 0, cmd.str().c_str() , "");
                        --numberOfFailsToLog[SITE_1][GetPinMLIndex(mypins[ptr])];
                    }
                }
                //Check the Control Bits
                if ((measResult[SITE_1][ptr] & MEASURED_VALUE_RANGE) != (Range << MEASURED_VALUE_RANGE_OFFSET)) 
                {
                    measPassFail[SITE_1][ptr]=1.0;
                    if (numberOfFailsToLog[SITE_1][GetPinMLIndex(mypins[ptr])] > 0)
                    {
                        cmd.str("");
                        cmd << "MEASURED VALUE RANGE ERROR";
                        cmd << std::hex << " Measured Value:" << measResult[SITE_1][ptr];
                        Single_Data=VI_DIAGS().RegRead(mypins, FPGA_STATUS);
                        cmd << std::hex << " FPGA Status:" << Single_Data[SITE_1][ptr];
                        DLOG::DLogFailMessage(  (*UTL_GetInternalPinML(mypins).Begin()).GetBoardSlot(), 0, 0, cmd.str().c_str() , "");
                        --numberOfFailsToLog[SITE_1][GetPinMLIndex(mypins[ptr])];
                    }
                }
                //Check the ADC_OVLD
                if ((measResult[SITE_1][ptr] & MEASURED_VALUE_ADC_OVLD) != 0x00000000)
                {
                    measPassFail[SITE_1][ptr]=1.0;
                    if (numberOfFailsToLog[SITE_1][GetPinMLIndex(mypins[ptr])] > 0)
                    {
                        cmd.str("");
                        cmd << "OVLD ERROR";
                        DLOG::DLogFailMessage(  (*UTL_GetInternalPinML(mypins).Begin()).GetBoardSlot(), 0, 0, cmd.str().c_str() , "");
                        --numberOfFailsToLog[SITE_1][GetPinMLIndex(mypins[ptr])];
                    }
                }
//                //Check the ADC_ERROR
//                if ((measResult[SITE_1][ptr] & MEASURED_VALUE_ADC_ERROR) != 0x00000000)
//                {
//                    measPassFail[SITE_1][ptr]=1.0;
//                    if (numberOfFailsToLog[SITE_1][GetPinMLIndex(mypins[ptr])] > 0)
//                    {
//                        cmd.str("");
//                        cmd << "ADC ERROR";
//                        DLOG::DLogFailMessage(  (*UTL_GetInternalPinML(mypins).Begin()).GetBoardSlot(), 0, 0, cmd.str().c_str() , "");
//                        --numberOfFailsToLog[SITE_1][GetPinMLIndex(mypins[ptr])];
//                    }
//                }
                //Check the PCL_ERROR
                if ((measResult[SITE_1][ptr] & MEASURED_VALUE_PCL_ERROR) != 0x00000000)
                {
                    measPassFail[SITE_1][ptr]=1.0;
                    if (numberOfFailsToLog[SITE_1][GetPinMLIndex(mypins[ptr])] > 0)
                    {
                        cmd.str("");
                        cmd << "PCL ERROR";
                        DLOG::DLogFailMessage(  (*UTL_GetInternalPinML(mypins).Begin()).GetBoardSlot(), 0, 0, cmd.str().c_str() , "");
                        --numberOfFailsToLog[SITE_1][GetPinMLIndex(mypins[ptr])];
                    }
                }

                Single_Data=VI_DIAGS().RegRead(mypins, MEAS_BUF_POINTER,(Range+5));
                if (Single_Data[SITE_1][ptr] != (Range+5))
                {
                    measPassFail[SITE_1][ptr] = 1.0;
                    if (numberOfFailsToLog[SITE_1][GetPinMLIndex(mypins[ptr])] > 0)
                    {
                        cmd.str("");
                        cmd << "Measure Pointer Not Correct";
                        cmd << std::hex << " Actual Pointer:" << Single_Data[SITE_1][ptr];
                        cmd << std::hex << " Expected Pointer:" << (Range+5);
                        DLOG::DLogFailMessage(  (*UTL_GetInternalPinML(mypins).Begin()).GetBoardSlot(), 0, 0, cmd.str().c_str() , "");
                        --numberOfFailsToLog[SITE_1][GetPinMLIndex(mypins[ptr])];
                    }
                }

                //Set Capture Pointer
                VI_DIAGS().RegWrite(mypins,DDR_CAPTURE_POINTER, Range+4);                
                measDDR2Result = VI_DIAGS().RegRead(mypins, CAPTURE_MEMORY_DATA,Sim_Result);
                if (measResult[SITE_1][ptr] != measDDR2Result[SITE_1][ptr])
                {
                    measPassFail[SITE_1][ptr] = 1.0;
                    if (numberOfFailsToLog[SITE_1][GetPinMLIndex(mypins[ptr])] > 0)
                    {
                        cmd.str("");
                        cmd << "Memory Contents Not Correct";
                        cmd << std::hex << " measResult:" << measResult[SITE_1][ptr];
                        cmd << std::hex << " measDDR2Result:" << measDDR2Result[SITE_1][ptr];
                        DLOG::DLogFailMessage(  (*UTL_GetInternalPinML(mypins).Begin()).GetBoardSlot(), 0, 0, cmd.str().c_str() , "");
                        --numberOfFailsToLog[SITE_1][GetPinMLIndex(mypins[ptr])];
                    }
                }

                //Sign extend
                if (measResult[SITE_1][ptr] & 0x800000) measResult[SITE_1][ptr]=measResult[SITE_1][ptr] | 0xFF000000;
                else measResult[SITE_1][ptr]=measResult[SITE_1][ptr] & 0x00FFFFFF;
                measAverageValueForceV[SITE_1][ptr] = measResult[SITE_1][ptr] * Resolution;
                measAverageValueForceV[SITE_1][ptr] = (measAverageValueForceV[SITE_1][ptr] - (0.5125 * Vref));
                measAverageValueForceV[SITE_1][ptr] = (measAverageValueForceV[SITE_1][ptr]/(Rsense*20*0.2));
                
                //necessary to let the test pass in simulation
                if( using_sim )
                {
                    measPassFail = 0;
                }
            }
            Str_Value.str("");
            Str_Value << "DPS MI(IR" << Range << ") ADC Verification";

            
            dlogPassed &= logMultiPinsResult(
                                            mypins,
                                            testId,
                                            measAverageValueForceV,             //Measured Current
                                            0,                                  //No Current Flowing (No Load)
                                            ( accuracyLimit ),
                                            DLOG::DLOG_SCALE_NONE,
                                            DLOG::DLOG_UNIT_AMP,
                                            Str_Value);


            //DPS_No=DPS_No+1;
        }
        testId = testId + 0x8;
    }
    DCVSelectMode(SELECT_PARALLEL);
    DCVSelectFirstPins(mypins);
    dlogPassed &= logMultiPinsResult(
                                     mypins,
                                     testId+1,
                                     measPassFail,
                                     0,
                                     0,
                                     DLOG::DLOG_SCALE_NONE,
                                     DLOG::DLOG_UNIT_NONE,
                                     "DPS MI ADC Control Bits Verification"  );

//****************************************************************************
//The next piece of code checks if the Overload flags are working properly
//Test with a negative overload (-6V)
//Test with a positive overload (6V)
//****************************************************************************
    testId = 200;
    measPassFail=0;     //All Pass

    DCVSelectMode(SELECT_PARALLEL);
    DCVSelectFirstPins(mypins);

    //Set Measurement Buffer Pointer
    VI_DIAGS().RegWrite(mypins,MEAS_BUF_POINTER, 0x00000000);

    //Set AD5560 back in 5uA range
    VI_DIAGS().RegWrite(mypins,AD5560_DPS_REG1, AD5560_DPS_REG1_I_WE);
    //MEASOUT Gain=1.0, MI Gain=20, ADC_Range=5V
    VI_DIAGS().RegWrite(mypins,AD5560_SYS_CTRL, AD5560_SYS_CTRL_GAIN_WE);
    //ADC Range is +/-5V
    VI_DIAGS().RegWrite(mypins,DPS_SETTLING_DELAY, DPS_SETTLING_DELAY_RANGE_WE);
    Resolution=(10.0/0x1000000);
    //Connect MEASOUT to VSense and Enable
    VI_DIAGS().RegWrite(mypins,AD5560_DPS_REG1, AD5560_DPS_REG1_ME_WE | (0xA << AD5560_DPS_REG1_ME_OFFSET));
    
    std::ostringstream StringStream;
    StringStream.str("");
    for (TestFlag=0; TestFlag<2; TestFlag++)
    {
        DCVSelectMode(SELECT_PARALLEL);
        DCVSelectFirstPins(mypins);

        Str_Value.str("");
        StringStream.str("");
        switch(TestFlag)
        {
        case 0:     //Set the Offset Register value on -12.81V
            VI_DIAGS().RegWrite(mypins,AD5560_OFFSET_DAC_X, 0x8000);

            //Set the Force Register value on (-4V)
            VI_DIAGS().RegWrite(mypins,AD5560_FIN_DAC_X1, 0x3B7E);
            Step_Size = -5.0;
            Str_Value << "Negative Overflow Test";
            StringStream << "Negative Overflow Test";
            Sim_Result = MEASURED_VALUE_ADC_OVLD + 0x800000;
            break;
        case 1:     //Set the Offset Register value on -12.81V
            VI_DIAGS().RegWrite(mypins,AD5560_OFFSET_DAC_X, 0x8000);

            //Set the Force Register value on (+4V)
            VI_DIAGS().RegWrite(mypins,AD5560_FIN_DAC_X1, 0xC482);
            Step_Size = 5.0;
            Str_Value << "Positive Overflow Test";
            StringStream << "Positive Overflow Test";
            Sim_Result = MEASURED_VALUE_ADC_OVLD + 0x7FFFFF;
            break;
        }

        LTXC::Cosmos::MicroSecDelay::wait(10000); //stable wait, but could be optimized

        //Start the ADC Measurement
        VI_DIAGS().RegWrite(mypins,START_MEASUREMENT, START_MEASUREMENT_DPS_WE | START_MEASUREMENT_DPS);

        LTXC::Cosmos::MicroSecDelay::wait(1000); //stable wait, but could be optimized
        //Wait until DPS Ready
        VI.SetTimeout(0.02);
        if (VI.Wait(mypins).AnyEqual(true))
        {
            utl_IPinMLIter pinIter(UTL_GetInternalPinML(mypins).Begin());
            DLOG::DLogFailMessage( (*pinIter).GetBoardSlot(), (*pinIter).GetBoardChannel(), 0, "A timeout occured" , "");
        }

        //DPS_No=0;

        DCVSelectMode(SELECT_PER_PVM);
        while(DCVSelectNextPins(mypins))
        {
            FloatM1D measAverageValueForceV(mypins.GetNumPins());
            
            measResult = VI_DIAGS().RegRead(mypins, MEASURED_VALUE, Sim_Result);
            for (ptr=0; ptr<mypins.GetNumPins(); ptr++)
            {
                //Check the Measure Mode
                if ((measResult[SITE_1][ptr] & MEASURED_VALUE_M_MODE) != 0x00000000)
                {
                    measPassFail[SITE_1][ptr]=1.0;
                    if (numberOfFailsToLog[SITE_1][GetPinMLIndex(mypins[ptr])] > 0)
                    {
                        cmd.str("");
                        cmd << "MODE ERROR";
                        DLOG::DLogFailMessage( (*UTL_GetInternalPinML(mypins).Begin()).GetBoardSlot(), 0, 0, cmd.str().c_str() , "");
                        --numberOfFailsToLog[SITE_1][GetPinMLIndex(mypins[ptr])];
                    }
                }
                //Check the Control Bits
                if ((measResult[SITE_1][ptr] & MEASURED_VALUE_RANGE) != 0x00000000)
                {
                    measPassFail[SITE_1][ptr]=1.0;
                    if (numberOfFailsToLog[SITE_1][GetPinMLIndex(mypins[ptr])] > 0)
                    {
                        cmd.str("");
                        cmd << "MEASURED VALUE RANGE ERROR";
                        DLOG::DLogFailMessage( (*UTL_GetInternalPinML(mypins).Begin()).GetBoardSlot(), 0, 0, cmd.str().c_str() , "");
                        --numberOfFailsToLog[SITE_1][GetPinMLIndex(mypins[ptr])];
                    }
                }
                //Check the ADC_OVLD
                if ((measResult[SITE_1][ptr] & MEASURED_VALUE_ADC_OVLD) != MEASURED_VALUE_ADC_OVLD)
                {
                    measPassFail[SITE_1][ptr]=1.0;
                    if (numberOfFailsToLog[SITE_1][GetPinMLIndex(mypins[ptr])] > 0)
                    {
                        cmd.str("");
                        cmd << "OVLD ERROR";
                        DLOG::DLogFailMessage( (*UTL_GetInternalPinML(mypins).Begin()).GetBoardSlot(), 0, 0, cmd.str().c_str() , "");
                        --numberOfFailsToLog[SITE_1][GetPinMLIndex(mypins[ptr])];
                    }
                }
//                //Check the ADC_ERROR
//                if ((measResult[SITE_1][ptr] & MEASURED_VALUE_ADC_ERROR) != 0x00000000)
//                {
//                    measPassFail[SITE_1][ptr]=1.0;
//                    if (numberOfFailsToLog[SITE_1][GetPinMLIndex(mypins[ptr])] > 0)
//                    {
//                        cmd.str("");
//                        cmd << "ADC ERROR";
//                        DLOG::DLogFailMessage( (*UTL_GetInternalPinML(mypins).Begin()).GetBoardSlot(), 0, 0, cmd.str().c_str() , "");
//                        --numberOfFailsToLog[SITE_1][GetPinMLIndex(mypins[ptr])];
//                    }
//                }
                //Check the PCL_ERROR
                if ((measResult[SITE_1][ptr] & MEASURED_VALUE_PCL_ERROR) != 0x00000000)
                {
                    measPassFail[SITE_1][ptr]=1.0;
                    if (numberOfFailsToLog[SITE_1][GetPinMLIndex(mypins[ptr])] > 0)
                    {
                        cmd.str("");
                        cmd << "PCL ERROR";
                        DLOG::DLogFailMessage( (*UTL_GetInternalPinML(mypins).Begin()).GetBoardSlot(), 0, 0, cmd.str().c_str() , "");
                        --numberOfFailsToLog[SITE_1][GetPinMLIndex(mypins[ptr])];
                    }
                }

                Single_Data=VI_DIAGS().RegRead(mypins, MEAS_BUF_POINTER,TestFlag+1);
                if (Single_Data[SITE_1][ptr] != TestFlag+1)
                {
                    measPassFail[SITE_1][ptr] = 1.0;
                    if (numberOfFailsToLog[SITE_1][GetPinMLIndex(mypins[ptr])] > 0)
                    {
                        cmd.str("");
                        cmd << "Measure Pointer Not Correct";
                        cmd << std::dec << " Actual Pointer:" << Single_Data[SITE_1][ptr];
                        cmd << std::dec << " Expected Pointer:"  << TestFlag+1;
                        DLOG::DLogFailMessage( (*UTL_GetInternalPinML(mypins).Begin()).GetBoardSlot(), 0, 0, cmd.str().c_str() , "");
                        --numberOfFailsToLog[SITE_1][GetPinMLIndex(mypins[ptr])];
                    }
                }

                //Set Capture Pointer
                VI_DIAGS().RegWrite(mypins,DDR_CAPTURE_POINTER, TestFlag);
                measDDR2Result = VI_DIAGS().RegRead(mypins, CAPTURE_MEMORY_DATA, Sim_Result);
                if (measResult[SITE_1][ptr] != measDDR2Result[SITE_1][ptr])
                {
                    measPassFail[SITE_1][ptr] = 1.0;
                    if (numberOfFailsToLog[SITE_1][GetPinMLIndex(mypins[ptr])] > 0)
                    {
                        cmd.str("");
                        cmd << "Memory Contents Not Correct";
                        cmd << std::hex << " measResult:" << measResult[SITE_1][ptr];
                        cmd << std::hex << " measDDR2Result:" << measDDR2Result[SITE_1][ptr];
                        DLOG::DLogFailMessage( (*UTL_GetInternalPinML(mypins).Begin()).GetBoardSlot(), 0, 0, cmd.str().c_str() , "");
                        --numberOfFailsToLog[SITE_1][GetPinMLIndex(mypins[ptr])];
                    }
                }

                //Sign extend
                if (measResult[SITE_1][ptr] & 0x800000) measResult[SITE_1][ptr]=measResult[SITE_1][ptr] | 0xFF000000;
                else measResult[SITE_1][ptr]=measResult[SITE_1][ptr] & 0x00FFFFFF;
                measAverageValueForceV[SITE_1][ptr] = measResult[SITE_1][ptr] * Resolution;

            }
            Str_Value.str( "");
            Str_Value << StringStream.str().c_str();
                
            dlogPassed &= logMultiPinsResult(
                                        mypins,
                                        testId/*+DPS_No*/,
                                        measAverageValueForceV,                     //Measured Voltage
                                        Step_Size,                                  //Forced Voltage
                                        ( accuracyLimit ),
                                        DLOG::DLOG_SCALE_NONE,
                                        DLOG::DLOG_UNIT_VOLT,
                                        Str_Value);


            //DPS_No=DPS_No+1;
        }
        testId = testId + 0x8;
    }
    DCVSelectMode(SELECT_PARALLEL);
    DCVSelectFirstPins(mypins);
    dlogPassed &= logMultiPinsResult(
                                    mypins,
                                    testId+1,
                                    measPassFail,
                                    0,
                                    0,
                                    DLOG::DLOG_SCALE_NONE,
                                    DLOG::DLOG_UNIT_NONE,
                                    "Overflow Control bits Check");

//**************************************************************************
//This test captures 128 samples and calculates the difference between
//the minimum value and maximum value and log these noise levels.
//This measurement is done for all OS values and for different Force values.
//This test does also check the Capture mode of the ADC interface in the FPGA
//**************************************************************************
    testId = 300;
    measPassFail=0;     //All Pass

    int Sample_No,Pin_No;

    DCVSelectMode(SELECT_PARALLEL);
    DCVSelectFirstPins(mypins);

    //Set the Offset Register value on -4.06V
    VI_DIAGS().RegWrite(mypins,AD5560_OFFSET_DAC_X, Offset_ADC);

    //Set AD5560 back in 5uA range
    VI_DIAGS().RegWrite(mypins,AD5560_DPS_REG1, AD5560_DPS_REG1_I_WE);
    //MEASOUT Gain=1.0, MI Gain=20, ADC_Range=5V
    VI_DIAGS().RegWrite(mypins,AD5560_SYS_CTRL, AD5560_SYS_CTRL_GAIN_WE);
    //Write Configuration
    //Sample Period = 12uS, Single Sample, OS=0, Only the measurement is stored
    VI_DIAGS().RegWrite(mypins,DPS_MEASURE_CONFIG,DPS_MEASURE_CONFIG_SAMPLE_PERIOD_WE |  (2 << DPS_MEASURE_CONFIG_SAMPLE_PERIOD_OFFSET) |
                                                  DPS_MEASURE_CONFIG_AVG_COUNT_WE | (7 <<DPS_MEASURE_CONFIG_AVG_COUNT_OFFSET) |
                                                  //DPS_MEASURE_CONFIG_OS_WE | (0 << DPS_MEASURE_CONFIG_OS_OFFSET) |
                                                  DPS_MEASURE_CONFIG_STORE_ALL_WE | DPS_MEASURE_CONFIG_STORE_ALL);
    VI_DIAGS().RegWrite(mypins,DPS_ADC_CONFIG,    DPS_ADC_CONFIG_OS_WE);                    //Set OS-Bit to 0

    //MEASOUT_GAIN = 1
    //MI_GAIN=20
    VI_DIAGS().RegWrite(mypins,AD5560_SYS_CTRL, (AD5560_SYS_CTRL_GAIN_WE | (0x0 << AD5560_SYS_CTRL_GAIN_OFFSET)));
    //ADC Range is +/-10V
    VI_DIAGS().RegWrite(mypins,DPS_SETTLING_DELAY, DPS_SETTLING_DELAY_RANGE_WE | DPS_SETTLING_DELAY_RANGE |
                                                   DPS_SETTLING_DELAY_DELAY_WE | 0x0A);
    Resolution=(20.0/0x1000000);
    //Connect MEASOUT to VSense and Enable
    VI_DIAGS().RegWrite(mypins,AD5560_DPS_REG1, AD5560_DPS_REG1_ME_WE | (0xA << AD5560_DPS_REG1_ME_OFFSET));

    for (int OS=0; OS<7; OS++)
    {
        DCVSelectMode(SELECT_PARALLEL);
        DCVSelectFirstPins(mypins);

        //Sample Period = 12uS, Single Sample, OS=0, Only the measurement is stored
        VI_DIAGS().RegWrite(mypins,DPS_ADC_CONFIG,    DPS_ADC_CONFIG_OS_WE | (OS << DPS_ADC_CONFIG_OS_OFFSET));    //Set OS-Bits
        //Wait until the OS bits of the ADC are settled
        LTXC::Cosmos::MicroSecDelay::wait(1000); //stable wait, but could be optimized
        
        for (int Force_Value=0; Force_Value<0x9000; Force_Value = Force_Value+0x13E9)
        {
            FloatM1D measValueAmplitude(mypins.GetNumPins());

            Step_Size = -2.5 + (float)Force_Value*(12.25/0x8B5F);
            Str_Value.str("");
            Str_Value << "ADC/DPS Noise Test OS=" << OS << "Force_Voltage=" << Step_Size;

            DCVSelectMode(SELECT_PARALLEL);
            DCVSelectFirstPins(mypins);

            //Set Measurement Buffer Pointer
            VI_DIAGS().RegWrite(mypins,MEAS_BUF_POINTER, 0x00000000);

            VI_DIAGS().RegWrite(mypins,AD5560_FIN_DAC_X1, Force_Value);

            //Wait until AD5560 is Ready
            LTXC::Cosmos::MicroSecDelay::wait(20000); //stable wait, but could be optimized

            //Start the ADC Measurement
            VI_DIAGS().RegWrite(mypins,START_MEASUREMENT, START_MEASUREMENT_DPS_WE | START_MEASUREMENT_DPS);
            //Wait until AD5560 is Ready
            LTXC::Cosmos::MicroSecDelay::wait(1000); //stable wait, but could be optimized

            //Wait until DPS Ready
            VI.SetTimeout(0.2);
            if (VI.Wait(mypins).AnyEqual(true))
            {
                DLOG::DLogFailMessage( (*UTL_GetInternalPinML(mypins).Begin()).GetBoardSlot(), (*UTL_GetInternalPinML(mypins).Begin()).GetBoardChannel(), 0, "A timeout occured" , "");
            }
            
            //Check DDR Errors
            Single_Data=VI_DIAGS().RegRead(mypins, DDR_STATUS);
            for (Pin_No=0; Pin_No<mypins.GetNumPins(); Pin_No++)
            {
                if (Single_Data[SITE_1][Pin_No] != 0)
                {
                    measPassFail[SITE_1][Pin_No] = 1.0;
                    if (numberOfFailsToLog[SITE_1][GetPinMLIndex(mypins[Pin_No])] > 0)
                    {
                        cmd.str("");
                        cmd << "DDR Error Occurred";
                        cmd << std::dec << " Error Data:" << Single_Data[SITE_1][Pin_No]; 
                        DLOG::DLogFailMessage( (*UTL_GetInternalPinML(mypins).Begin()).GetBoardSlot(), 0, 0, cmd.str().c_str() , "");
                        --numberOfFailsToLog[SITE_1][GetPinMLIndex(mypins[Pin_No])];
                    }
                }
            }
            
            //Check the number of samples
            Single_Data=VI_DIAGS().RegRead(mypins, MEAS_BUF_POINTER,128);
            for (Pin_No=0; Pin_No<mypins.GetNumPins(); Pin_No++)
            {
                if (Single_Data[SITE_1][Pin_No] != 128)
                {
                    measPassFail[SITE_1][Pin_No] = 1.0;
                    if (numberOfFailsToLog[SITE_1][GetPinMLIndex(mypins[Pin_No])] > 0)
                    {
                        cmd.str("");
                        cmd << "Measure Pointer Not Correct";
                        cmd << std::dec << " Actual Pointer:" << Single_Data[SITE_1][Pin_No];
                        cmd << std::dec << " Expected Pointer: 128";
                        DLOG::DLogFailMessage( (*UTL_GetInternalPinML(mypins).Begin()).GetBoardSlot(), 0, 0, cmd.str().c_str() , "");
                        --numberOfFailsToLog[SITE_1][GetPinMLIndex(mypins[Pin_No])];
                    }
                }
            }

            VI_DIAGS().RegWrite(mypins,DDR_CAPTURE_POINTER, 0x00000000);
            
            Sim_Result =  Step_Size/Resolution;
            Read_Data = VI_DIAGS().HydrantRead(mypins, CAPTURE_MEMORY_DATA, Single_Data[SITE_1][0],Sim_Result);  //is the return a pointer to an array?
            
            for (Pin_No=0; Pin_No<mypins.GetNumPins(); Pin_No++)
            {
                Vmaximum=-100;
                Vminimum=100;
                for (Sample_No=0; Sample_No< Single_Data[SITE_1][0]; Sample_No++)
                {
                    //std::cout << hex << Read_Data[SITE_1][Pin_No][Sample_No] << std::endl;

                    //Sign extend
                    if (Read_Data[SITE_1][Pin_No][Sample_No] & 0x800000) Read_Data[SITE_1][Pin_No][Sample_No]=Read_Data[SITE_1][Pin_No][Sample_No] | 0xFF000000;
                    else Read_Data[SITE_1][Pin_No][Sample_No]=Read_Data[SITE_1][Pin_No][Sample_No] & 0x00FFFFFF;

                    Vmeas = Read_Data[SITE_1][Pin_No][Sample_No] * Resolution;
                    if (Vmaximum <  Vmeas) Vmaximum=Vmeas;
                    if (Vminimum >  Vmeas) Vminimum=Vmeas;
                }
                measValueAmplitude[SITE_1][Pin_No] = Vmaximum -Vminimum;
            }            
            dlogPassed &= logMultiPinsResult(
                                                mypins,
                                                testId,
                                                measValueAmplitude,             //Maximum Noise
                                                0,                              //Ideal Noise
                                                XMLPARAM_Noise/(OS+1),          //Accuracy is 7mV (noise reduces with increasing OS)
                                                DLOG::DLOG_SCALE_NONE,
                                                DLOG::DLOG_UNIT_VOLT,
                                                Str_Value);
            testId++;
        }
    }
    DCVSelectMode(SELECT_PARALLEL);
    DCVSelectFirstPins(mypins);
    dlogPassed &= logMultiPinsResult(
                                    mypins,
                                    testId,
                                    measPassFail,
                                    0,
                                    0,
                                    DLOG::DLOG_SCALE_NONE,
                                    DLOG::DLOG_UNIT_NONE,
                                    "Capture mode Control Bits Verification"  );

    //**************************************************************************
    //endtest:
    DCVSelectMode(SELECT_PARALLEL);
    DCVSelectFirstPins(mypins);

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
