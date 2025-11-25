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
/// \file     vis72_brd_DPS_PVM_Mux_chk.cpp
/// \brief    checks the right functionality of the multiplexer which switches 
///           the PVM to the different channels, this is done by the 8 DPS-channels 
///           which can be measured by 1 PVM. The 8 channels all have a different 
///           voltage. and the PVM must read those 8 different voltages to be sure
///           that the mux and PVM works.
///
/////////////////////////////////////////////////////////////////////////////////////

#include <iostream>
#include "vis72_brd_DPS_PVM_Mux_chk.h"

using namespace LTXC;
using namespace LTXC::DCVAPI;
using namespace LTXC::PHX_VIS72::SEG1::HAWK;

/**
 * RunTask is the "meat" of the vis72 diagnostic task.  This is where measurements are made,
 * and results are datalogged.
 *
 * @return single PASS/FAIL result of the task
 */
LTXC::DCVAPI::DiagStatus vis72_brd_DPS_PVM_Mux_chk::RunTask()
{
    //int Default_Offset,Default_Gain,Zero_Point;
    bool dlogPassed(true);
    bool retrieveXmlParams( true );
    int calRelays = 0;
    int ptr,Range;
    IntM1D measResult;
    IntM1D measDDR2Result;
    IntM1D Single_Data,Data_Pointer;
    IntM2D Read_Data;
    int Sim_Result;
    float Vmeas,Vmaximum,Vminimum;
    float Resolution,Step_Size;
    UTL::PinML mypins = UTL_VOID;
    std::ostringstream Str_Value;
    std::ostringstream Backup;
    std::ostringstream cmd;
    
    /* Parameters which are retrieved from the XML file */
    int     XMLPARAM_tnStart;
    int     XMLPARAM_tnEnd;
    int     XMLPARAM_nrErrorLogs;
    double  XMLPARAM_Accuracy;
    double  XMLPARAM_Noise;

    retrieveXmlParams &= DiagSupportAPI::GetCharParameter("TN_START",XMLPARAM_tnStart );
    retrieveXmlParams &= DiagSupportAPI::GetCharParameter("TN_END",XMLPARAM_tnEnd );
    retrieveXmlParams &= DiagSupportAPI::GetCharParameter("TN_MAX_ERRORS",XMLPARAM_nrErrorLogs );
            
    DLOG::DLogTestTitle("DPS PVM Mux Checker",  XMLPARAM_tnStart, XMLPARAM_tnEnd);
    double specLo,specHi;
    retrieveXmlParams &= DiagSupportAPI::GetTaskLimits("TN_ACCURACY" ,  XMLPARAM_Accuracy, specLo, specHi, 0.1, 0.0, 0.0 );
    retrieveXmlParams &= DiagSupportAPI::GetTaskLimits("TN_NOISE_LIMIT" ,  XMLPARAM_Noise, specLo, specHi, 0.010, 0.0, 0.0 );
    
    if( false == retrieveXmlParams )
    {
        DCVSelectMode( SELECT_PARALLEL );
        DCVSelectFirstPins( mypins );
        DLOG::DLogFailMessage( (*UTL_GetInternalPinML(mypins).Begin()).GetBoardSlot(), 0, 0, "Error while retrieving parameters from XML", "");
        return DCVAPI::DIAGSTATUS_FAIL;
    }
    
    int testId=0;

    // Create array for result flags and initialize to all pass (0)
    FloatM1D measPassFail(DCVTaskPins().GetNumPins(), 0);
    // Create array for the Number of Fails counter to log
    FloatM1D numberOfFailsToLog(DCVTaskPins().GetNumPins(), XMLPARAM_nrErrorLogs );

    //************************************************************************************************
    //Setup the DPS (AD5560) to apply a voltage to the ADC.
    //************************************************************************************************
    DCVSelectMode(SELECT_PARALLEL);
    DCVSelectFirstPins(mypins);

    //Open all Calibration Relays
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

    //Disable the 50uA pullup in the DUTGND pin
    VI_DIAGS().RegWrite(mypins,AD5560_ALARM_REG, AD5560_ALARM_REG_DIS_DUTALM_WE | AD5560_ALARM_REG_DIS_DUTALM);

    //Power Up the AD5560
    VI_DIAGS().RegWrite(mypins,AD5560_SYS_CTRL, AD5560_SYS_CTRL_PD_WE | AD5560_SYS_CTRL_PD);
    LTXC::Cosmos::MicroSecDelay::wait(2500000); //stable wait, but could be optimized

    //Connect the internal 10k sense connection, Connect DGS AD5560 to GND
    VI_DIAGS().RegWrite(mypins,AD5560_DPS_REG2, AD5560_DPS_REG2_SF0_WE |
                                                AD5560_DPS_REG2_INT10K_WE | AD5560_DPS_REG2_INT10K |
                                                AD5560_DPS_REG2_GUARD_WE | AD5560_DPS_REG2_GUARD |
                                                AD5560_DPS_REG2_GPO_WE | AD5560_DPS_REG2_GPO);

    //Disable the Clamps
    VI_DIAGS().RegWrite(mypins,AD5560_DPS_REG1, AD5560_DPS_REG1_I_WE | (0x4<<AD5560_DPS_REG1_I_OFFSET) |
                                                AD5560_DPS_REG1_CLEN_WE);
    //Disable connections
    VI_DIAGS().RegWrite(mypins,SWITCH_CONTROL, SWITCH_CONTROL_CON_PVM_WE |
                                               SWITCH_CONTROL_CAL_MOS_WE |
                                               SWITCH_CONTROL_CBIT_WE |
                                               SWITCH_CONTROL_BYPASS_WE);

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
    //Setup the PVM ADC to do the measurement.
    //************************************************************************************************

    //Set Measurement Buffer Pointer
    VI_DIAGS().RegWrite(mypins,MEAS_BUF_POINTER, 0x00000000);

    //Write Configuration
    //Sample Period = 12uS, Single Sample, OS=0, Only the measurement is stored
    VI_DIAGS().RegWrite(mypins,PVM_MEASURE_CONFIG,PVM_MEASURE_CONFIG_SAMPLE_PERIOD_WE | 0x0002 |
                                                  PVM_MEASURE_CONFIG_AVG_COUNT_WE | 0x700 |
                                                  PVM_MEASURE_CONFIG_AUTO_NULL_WE |
                                                  PVM_MEASURE_CONFIG_NULL_WE |
                                                  PVM_MEASURE_CONFIG_LOOPBACK_WE |
                                                  PVM_MEASURE_CONFIG_STORE_ALL_WE);

    for (Range=0; Range < 2; Range++)
    {
        DCVSelectMode(SELECT_PARALLEL);
        DCVSelectFirstPins(mypins);
        //Because the Sense is connected the settling time of the PVM is bigger 32*0x16=512 samples
        VI_DIAGS().RegWrite(mypins,PVM_SETTLING_DELAY, PVM_SETTLING_DELAY_RANGE_WE | (Range << PVM_SETTLING_DELAY_RANGE_OFFSET) |
                                                       PVM_SETTLING_DELAY_VAL_WE | 0x20 |
                                                       PVM_SETTLING_DELAY_MANU_WE); // | 0x04000400);        //Use External switches

        //Check different ADC conversions with different voltages on the eight DPS's
        //Now the following voltages are forced by the eight AD5560
        //If (Range==0) (Step=+0.9) (-2.5V ... 5V)
        //  DPS0: -2.5V,  DPS1: -1.6V,  DPS2: -0.7V,  DPS3: 0.2V
        //  DPS4: 1.1V,  DPS5: 2.0V,  DPS6: 2.9V,  DPS7: 3.8V
        //
        ///If (Range==1) (Step=+3.2) (-2.5V ... 20V)
        //  DPS0: -2.5V,  DPS1: 0.7V,  DPS2: 3.9V,  DPS3: 7.1V
        //  DPS4: 10.3V,  DPS5: 13.5V,  DPS6: 16.7V,  DPS7: 19.9V

        DCVSelectMode(SELECT_SERIAL);
        while(DCVSelectNextPins(mypins))
        {
            int PinIndex = (*UTL_GetInternalPinML(mypins).Begin()).GetBoardChannel() % 8;

            Str_Value.str("");
            
            if (Range==0)
            {
                VI_DIAGS().RegWrite(mypins,AD5560_FIN_DAC_X1, (PinIndex*0x0A3D));
                Step_Size=0.9;
                Resolution=(13.333/0x1000000);
                Str_Value << "PVM MV (6V) ADC Multiplexer Verification";
                Backup.str("");
                Backup << Str_Value.str();
            }
            if (Range==1)
            {
                VI_DIAGS().RegWrite(mypins,AD5560_FIN_DAC_X1, (PinIndex*0x2468));
                Step_Size=3.2;
                Resolution=(50.0/0x1000000);
                Str_Value << "PVM MV (25V) ADC Multiplexer Verification";
                Backup.str("");
                Backup << Str_Value.str();
            }
        }
        //Settling time AD5560
        LTXC::Cosmos::MicroSecDelay::wait(20000); //stable wait, but could be optimized

        DCVSelectMode(SELECT_PARALLEL);
        DCVSelectFirstPins(mypins);
        //Start the ADC Measurement
        VI_DIAGS().RegWrite(mypins,START_MEASUREMENT, START_MEASUREMENT_PVM_WE | START_MEASUREMENT_PVM);

        //Wait until DPS Ready
        VI.SetTimeout(0.2);
        if (VI.Wait(mypins).AnyEqual(true))
        {
            utl_IPinMLIter pinIter(UTL_GetInternalPinML(mypins).Begin());
            DLOG::DLogFailMessage( (*pinIter).GetBoardSlot(), (*pinIter).GetBoardChannel(), 0, "A timeout occured" , "");
        }

        DCVSelectMode(SELECT_SERIAL );
        while(DCVSelectNextPins(mypins))
        {
            int PinIndex = (*UTL_GetInternalPinML(mypins).Begin()).GetBoardChannel() % 8;

            FloatM1D measAverageValueForceV(mypins.GetNumPins());

            Sim_Result = (0xC0000000 + (Range << MEASURED_VALUE_RANGE_OFFSET) + ((int)((-2.5+(((float)PinIndex)*Step_Size))/Resolution) & 0xFFFFFF));
            
            measResult = VI_DIAGS().RegRead(mypins, MEASURED_VALUE, Sim_Result);
            //Set Capture Pointer
            VI_DIAGS().RegWrite(mypins,DDR_CAPTURE_POINTER, Range);
            measDDR2Result = VI_DIAGS().RegRead(mypins, CAPTURE_MEMORY_DATA, Sim_Result);
            //Read the Buffer Pointer
            Data_Pointer=VI_DIAGS().RegRead(mypins, MEAS_BUF_POINTER, Range+1);

            for (ptr=0; ptr<mypins.GetNumPins(); ptr++)
            {
                //Check the Measure Mode
                if ((measResult[SITE_1][ptr] & MEASURED_VALUE_M_MODE) != 0xC0000000)
                {
                    measPassFail[SITE_1][GetPinMLIndex(mypins[ptr])]=1.0;
                    if (numberOfFailsToLog[SITE_1][GetPinMLIndex(mypins[ptr])] > 0)
                    {
                        cmd.str("");
                        cmd << "MODE ERROR";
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

                if (Data_Pointer[SITE_1][ptr] != Range+1)
                {
                    measPassFail[SITE_1][GetPinMLIndex(mypins[ptr])] = 1.0;
                    if (numberOfFailsToLog[SITE_1][GetPinMLIndex(mypins[ptr])] > 0)
                    {
                        cmd.str(""); 
                        cmd << "Measure Pointer Not Correct";
                        cmd << std::hex << " Actual Pointer:" << Data_Pointer[SITE_1][ptr];
                        cmd << std::hex << " Expected Pointer:" << Range+1;
                        DLOG::DLogFailMessage( (*UTL_GetInternalPinML(mypins).Begin()).GetBoardSlot(), 0, 0, cmd.str().c_str() , "");
                        --numberOfFailsToLog[SITE_1][GetPinMLIndex(mypins[ptr])];
                    }
                }

                //Set Capture Pointer
                if (measResult[SITE_1][ptr] != measDDR2Result[SITE_1][ptr])
                {
                    measPassFail[SITE_1][GetPinMLIndex(mypins[ptr])] = 1.0;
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
            Str_Value.str("");
            Str_Value << Backup.str();
            dlogPassed &= logMultiPinsResult(
                                        mypins,
                                        testId+PinIndex,
                                        measAverageValueForceV,                     //Measured Voltage
                                        -2.5+(((float)PinIndex)*Step_Size),                 //Forced Voltage
                                        ( XMLPARAM_Accuracy ),
                                        DLOG::DLOG_SCALE_NONE,
                                        DLOG::DLOG_UNIT_VOLT,
                                        Str_Value);


        }
        testId = testId + 0x08;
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
                                    "DPS PVM Mux Checker"  );
    testId++;
    //**************************************************************************
    //The next piece of code does a capture of the PVM ADC to see if there
    //are switching issues.
    //**************************************************************************

    for (Range=0; Range < 2; Range++)
    {

        //Check different ADC conversions with different voltages on the eight DPS's
        //Now the following voltages are forced by the eight AD5560
        //If (Range==0) (Step=+0.9) (-2.5V ... 5V)
        //  DPS0: -2.5V,  DPS1: -1.6V,  DPS2: -0.7V,  DPS3: 0.2V
        //  DPS4: 1.1V,  DPS5: 2.0V,  DPS6: 2.9V,  DPS7: 3.8V
        //
        ///If (Range==1) (Step=+3.2) (-2.5V ... 20V)
        //  DPS0: -2.5V,  DPS1: 0.7V,  DPS2: 3.9V,  DPS3: 7.1V
        //  DPS4: 10.3V,  DPS5: 13.5V,  DPS6: 16.7V,  DPS7: 19.9V
        DCVSelectMode(SELECT_SERIAL);
        while(DCVSelectNextPins(mypins))
        {
            int PinIndex = (*UTL_GetInternalPinML(mypins).Begin()).GetBoardChannel() % 8;

            Str_Value.str("");
            
            if (Range==0)
            {
                VI_DIAGS().RegWrite(mypins,AD5560_FIN_DAC_X1, (PinIndex*0x0A3D));
                Step_Size=0.9;
                Resolution=(13.333/0x1000000);
                Str_Value << "PVM MV (6V) Noise Amplitude";
            }
            if (Range==1)
            {
                VI_DIAGS().RegWrite(mypins,AD5560_FIN_DAC_X1, (PinIndex*0x2468));
                Step_Size=3.2;
                Resolution=(50.0/0x1000000);
                Str_Value << "PVM MV (25V) Noise Amplitude";
            }
            Sim_Result = (0xC0000000 + (Range << MEASURED_VALUE_RANGE_OFFSET) + ((int)((-2.5+(((float)PinIndex)*Step_Size))/Resolution) & 0xFFFFFF));
        }
        LTXC::Cosmos::MicroSecDelay::wait(20000); //stable wait, but could be optimized

        DCVSelectMode(SELECT_PARALLEL);
        DCVSelectFirstPins(mypins);

        FloatM1D measValueAmplitude(mypins.GetNumPins());

        //Set Measurement Buffer Pointer
        VI_DIAGS().RegWrite(mypins,MEAS_BUF_POINTER, 0x00000000);

        VI_DIAGS().RegWrite(mypins,PVM_MEASURE_CONFIG,PVM_MEASURE_CONFIG_SAMPLE_PERIOD_WE |  0x00000000 |
                                                      PVM_MEASURE_CONFIG_AVG_COUNT_WE | 0xC00 |
                                                      PVM_MEASURE_CONFIG_AUTO_NULL_WE | //PVM_MEASURE_CONFIG_AUTO_NULL |
                                                      PVM_MEASURE_CONFIG_NULL_WE |
                                                      PVM_MEASURE_CONFIG_LOOPBACK_WE |
                                                      PVM_MEASURE_CONFIG_STORE_ALL_WE | PVM_MEASURE_CONFIG_STORE_ALL);

        //Because the Sense is connected using the 10k internal resistor of the AD5560 the settling time
        //of the PVM is bigger 32*16=512 samples (2mS)
        //If a step responds capture must be done the SETTLING value must be 0
        VI_DIAGS().RegWrite(mypins,PVM_SETTLING_DELAY, PVM_SETTLING_DELAY_RANGE_WE | (Range << PVM_SETTLING_DELAY_RANGE_OFFSET) |
                                                       PVM_SETTLING_DELAY_VAL_WE | 0x20 |
                                                       PVM_SETTLING_DELAY_MANU_WE);        

        //Start the ADC Measurement
        VI_DIAGS().RegWrite(mypins,START_MEASUREMENT, START_MEASUREMENT_PVM_WE | START_MEASUREMENT_PVM);

        //Wait until DPS Ready
        VI.SetTimeout(0.2);
        if (VI.Wait(mypins).AnyEqual(true))
        {
            utl_IPinMLIter pinIter(UTL_GetInternalPinML(mypins).Begin());
            DLOG::DLogFailMessage( (*pinIter).GetBoardSlot(), (*pinIter).GetBoardChannel(), 0, "A timeout occured" , "");
        }

        int Pin_No=0;
        DCVSelectMode(SELECT_SERIAL);
        while(DCVSelectNextPins(mypins))
        {
            Single_Data=VI_DIAGS().RegRead(mypins, MEAS_BUF_POINTER, 100);

            VI_DIAGS().RegWrite(mypins,DDR_CAPTURE_POINTER, 0x00000000);
            //LTXC::Cosmos::MicroSecDelay::wait(10); //stable wait, but could be optimized
            Read_Data = VI_DIAGS().HydrantRead(mypins, CAPTURE_MEMORY_DATA, Single_Data[SITE_1][0],Sim_Result);  //is the return a pointer to an array?

            int PinIndex = (*UTL_GetInternalPinML(mypins).Begin()).GetBoardChannel() % 8;

            Vmaximum=-100;
            Vminimum=100;
            for (int Sample_No=0; Sample_No< Single_Data[SITE_1][0]; Sample_No++)
            {
                 //Sign extend
                if (Read_Data[SITE_1][0][Sample_No] & 0x800000) Read_Data[SITE_1][0][Sample_No]=Read_Data[SITE_1][0][Sample_No] | 0xFF000000;
                else Read_Data[SITE_1][0][Sample_No]=Read_Data[SITE_1][0][Sample_No] & 0x00FFFFFF;

                Vmeas = Read_Data[SITE_1][0][Sample_No] * Resolution;
                if (Vmaximum <  Vmeas) Vmaximum=Vmeas;
                if (Vminimum >  Vmeas) Vminimum=Vmeas;

            }
            measValueAmplitude[SITE_1][Pin_No] = Vmaximum -Vminimum;
            Pin_No++;
        }

        DCVSelectMode(SELECT_PARALLEL);
        DCVSelectFirstPins(mypins);

        dlogPassed &= logMultiPinsResult(
                                                mypins,
                                                testId,
                                                measValueAmplitude,             //Maximum Noise
                                                0,                              //Ideal Noise
                                                XMLPARAM_Noise,                 //Accuracy is 7mV (noise reduces with increasing OS)
                                                DLOG::DLOG_SCALE_NONE,
                                                DLOG::DLOG_UNIT_VOLT,
                                                Str_Value);
        testId++;
    }

    //**************************************************************************

    DCVSelectMode(SELECT_PARALLEL);
    DCVSelectFirstPins(mypins);

    //Init ADC config
    VI_DIAGS().RegWrite(mypins,DPS_MEASURE_CONFIG,DPS_MEASURE_CONFIG_SAMPLE_PERIOD_WE |
                                                  DPS_MEASURE_CONFIG_AVG_COUNT_WE |
                                                  //DPS_MEASURE_CONFIG_OS_WE |
                                                  DPS_MEASURE_CONFIG_STORE_ALL_WE);
    VI_DIAGS().RegWrite(mypins,DPS_ADC_CONFIG,    DPS_ADC_CONFIG_OS_WE);    //Clear OS-Bits

    VI_DIAGS().RegWrite(mypins,PVM_SETTLING_DELAY, PVM_SETTLING_DELAY_RANGE_WE |
                                                       PVM_SETTLING_DELAY_VAL_WE |
                                                       PVM_SETTLING_DELAY_MANU_WE | 0x04000000);        //Use internal switches
    //Disable the AD5560 Chip
    VI_DIAGS().RegWrite(mypins,AD5560_DPS_REG1, AD5560_DPS_REG1_SW_INH_WE);

    //Wait switch to be closed
    LTXC::Cosmos::MicroSecDelay::wait(1000); //stable wait, but could be optimized

    //Disconnect the internal 10k sense connection, Disconnect DGS AD5560 to GND
    VI_DIAGS().RegWrite(mypins,AD5560_DPS_REG2, AD5560_DPS_REG2_INT10K_WE |
                                                AD5560_DPS_REG2_GUARD_WE | AD5560_DPS_REG2_GUARD |
                                                AD5560_DPS_REG2_GPO_WE );

    //Power Down the AD5560
    VI_DIAGS().RegWrite(mypins,AD5560_SYS_CTRL, AD5560_SYS_CTRL_PD_WE);
   
    // restore calibration values
    WriteDefaultCalToHardware();
    
    return (dlogPassed) ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}
