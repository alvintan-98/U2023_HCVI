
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
/// \file     vis72_brd_PCL_ADC_Interface_chk.cpp
/// \brief    vi
///
///
/////////////////////////////////////////////////////////////////////////////////////

#include <iostream>
#include "vis72_brd_PCL_ADC_Interface_chk.h"

using namespace LTXC;
using namespace LTXC::DCVAPI;
using namespace LTXC::PHX_VIS72::SEG1::HAWK;

/**
 * RunTask is the "meat" of the vis72 diagnostic task.  This is where measurements are made,
 * and results are datalogged.
 *
 * @return single PASS/FAIL result of the task
 */
LTXC::DCVAPI::DiagStatus vis72_brd_PCL_ADC_Interface_chk::RunTask()
{
    //int Default_Offset,Default_Gain,Zero_Point;
    bool dlogPassed(true);
    bool retrieveXmlParams( true );
    int ptr,Range,PCL_Level,DPS_Level,Force_Current;
    IntM1D measResult,measDDR2Result;
    IntM1D Single_Data;
    IntM2D Read_Data;
    int Sim_Result;
    float Vmeas,Vmaximum,Vminimum,Expected_Current;
    float Resolution,/*Vmin,Vref,Vmid,*/ Rsense;
    UTL::PinML mypins = UTL_VOID;
    std::ostringstream Str_Value;
    std::ostringstream failCmd;

    //Default_Offset = 0x00008F97; //Force Offset (-2.5V)
    //Default_Gain = 0x0000E0C7;   //Force Gain (0.878)
    //Zero_Point = 0x00002891;     //Force 0V on the AD5560
    //Vref = 5.000;
    //Vmin = -5.125*Vref*((float)Zero_Point/65536);
    //Vmid = -5.125*Vref*((32768-(float)Zero_Point)/65536);

    /* Parameters which are retrieved from the XML file */
    int     XMLPARAM_tnStart;
    int     XMLPARAM_tnEnd;
    int     XMLPARAM_nrErrorLogs;
    double  XMLPARAM_Accuracy;


    retrieveXmlParams &= DiagSupportAPI::GetCharParameter("TN_START",XMLPARAM_tnStart );
    retrieveXmlParams &= DiagSupportAPI::GetCharParameter("TN_END",XMLPARAM_tnEnd );
    retrieveXmlParams &= DiagSupportAPI::GetCharParameter("TN_MAX_ERRORS",XMLPARAM_nrErrorLogs );

    DLOG::DLogTestTitle("PCL ADC Interface Checker", XMLPARAM_tnStart, XMLPARAM_tnEnd);
    
    double accuracyLimit;
    double specLo,specHi;
    retrieveXmlParams &= DiagSupportAPI::GetTaskLimits("TN_ACCURACY" ,accuracyLimit, specLo, specHi, 0.015, 0.0, 0.0 );
    double  XMLPARAM_Noise;
    retrieveXmlParams &= DiagSupportAPI::GetTaskLimits("TN_NOISE_LIMIT" ,XMLPARAM_Noise, specLo, specHi, 0.001, 0.0, 0.0 );
    
    if( false == retrieveXmlParams )
    {
        DCVSelectMode( SELECT_PARALLEL );
        DCVSelectFirstPins( mypins );
        DLOG::DLogFailMessage( (*UTL_GetInternalPinML(mypins).Begin()).GetBoardSlot(), 0, 0, "Error while retrieving parameters from XML", "");
        return DCVAPI::DIAGSTATUS_FAIL;
    }

    int testId=0;

    // Create array for the Number of Fails counter to log pro VI
    FloatM1D numberOfFailsToLog(DCVTaskPins().GetNumPins(), XMLPARAM_nrErrorLogs );

    // Create array for result flags and initialize to all pass (0)
    DCVSelectMode(SELECT_PARALLEL);
    DCVSelectFirstPins(mypins);
    FloatM1D measPassFail(mypins.GetNumPins(), 0);

    //************************************************************************************************
    //Setup the DPS (AD5560) to apply a voltage to the PCL and function as a Current Load.
    //************************************************************************************************
    DCVSelectMode(SELECT_PARALLEL);
    DCVSelectFirstPins(mypins);

    //Reset AD5560
    VI_DIAGS().RegWrite(mypins, RESET_AD5560, RESET_AD5560_RESET_WE | RESET_AD5560_RESET);
    //Wait until DPS Ready
    VI.SetTimeout(0.02);
    if (VI.Wait(mypins).AnyEqual(true))
    {
        utl_IPinMLIter pinIter(UTL_GetInternalPinML(mypins).Begin());
        DLOG::DLogFailMessage( (*pinIter).GetBoardSlot(), (*pinIter).GetBoardChannel(), 0, "A timeout occured" , "");
    }
    
    //Power Up the AD5560
    VI_DIAGS().RegWrite(mypins,AD5560_SYS_CTRL, AD5560_SYS_CTRL_PD_WE | AD5560_SYS_CTRL_PD);
    
    VI_DIAGS().RegWrite(mypins,AD5560_FIN_DAC_X1, 0x1C70);          //Force 0V
    
    //Set IClamps on the maximum current of the range
    VI_DIAGS().RegWrite(mypins,AD5560_CLL_DAC_X1, 0x6C05);      //ICLL = -100mA
    VI_DIAGS().RegWrite(mypins,AD5560_CLH_DAC_X1, 0x93FA);      //ICLH = 100mA
    
    //Set the Current Range to 500mA
    VI_DIAGS().RegWrite(mypins,AD5560_DPS_REG1, AD5560_DPS_REG1_I_WE | (5<<AD5560_DPS_REG1_I_OFFSET));
    
    //Wait switch to be closed
    LTXC::Cosmos::MicroSecDelay::wait(1000); //stable wait, but could be optimized
    //Enable the AD5560 Chip
    VI_DIAGS().RegWrite(mypins,AD5560_DPS_REG1, AD5560_DPS_REG1_SW_INH_WE | AD5560_DPS_REG1_SW_INH);

    VI_DIAGS().RegWrite(mypins,DDR_CAPTURE_POINTER, 0x00000000);
    //Clear the memory with pre-defined data
    for (ptr=0; ptr<10; ptr++) {
        VI_DIAGS().RegWrite(mypins,CAPTURE_MEMORY_DATA, 0);
    }
    
    //Increase the Total Power Limit because in this test the power never exceeds 240W
    VI_DIAGS().RegWrite(mypins,PWR_LIMIT_CODE, 0x8024); //Write Code
    VI_DIAGS().RegWrite(mypins,PWR_LIMIT, 2800);        //280W
    
    //************************************************************************************************
    //Configure the PCL to sink the current from the AD5560.
    //************************************************************************************************

    VI_DIAGS().RegWrite(mypins,PCL_VPROT_POS_OFFSET, 0x0000);
    VI_DIAGS().RegWrite(mypins,PCL_VPROT_POS_GAIN, 0x8000);

    VI_DIAGS().RegWrite(mypins,PCL_LEV_OFFSET, 0x0000);
    VI_DIAGS().RegWrite(mypins,PCL_LEV_GAIN, 0x8000);

    VI_DIAGS().RegWrite(mypins,PCL_Q2_OFFSET, 0x0000);
    VI_DIAGS().RegWrite(mypins,PCL_Q2_GAIN, 0x8000);
    
    VI_DIAGS().RegWrite(mypins,PCL_Q4_LO_OFFSET, 0x0000);
    VI_DIAGS().RegWrite(mypins,PCL_Q4_LO_GAIN, 0x8000);

    VI_DIAGS().RegWrite(mypins,PCL_Q4_HI_OFFSET, 0x0000);
    VI_DIAGS().RegWrite(mypins,PCL_Q4_HI_GAIN, 0x8000);

    //************************************************************************************************
    //Setup the PCL ADC to do the measurement.
    //************************************************************************************************

    //Set Measurement Buffer Pointer
    VI_DIAGS().RegWrite(mypins,MEAS_BUF_POINTER, 0x00000000);

    //Write Configuration
    //Sample Period = 12uS
    VI_DIAGS().RegWrite(mypins,PCL_MEASURE_CONFIG, PCL_MEASURE_CONFIG_STORE_ALL_WE |
                                                   PCL_MEASURE_CONFIG_AVG_COUNT_WE | (0x7 << PCL_MEASURE_CONFIG_AVG_COUNT_OFFSET) |
                                                   PCL_MEASURE_CONFIG_SAMPLE_PERIOD_WE | 0x2);
    VI_DIAGS().RegWrite(mypins,PCL_ADC_CONFIG,    PCL_ADC_CONFIG_OS_WE | (6 << PCL_ADC_CONFIG_OS_OFFSET));    //Set OS-Bits

    VI_DIAGS().RegWrite(mypins,PCL_SETTLING_DELAY, PCL_SETTLING_DELAY_VAL_WE | 0);

    for (Range=1; Range<4; Range++)
    {
        DCVSelectMode(SELECT_PER_PCL);
        while(DCVSelectNextPins(mypins))
        {
            FloatM1D measAverageValueCurrentI(mypins.GetNumPins());
            Str_Value.str("");
            
            switch(Range){
                case 1: Str_Value << "PCL MI Q2 ADC Verification";
                        //The resolution is that the ADC can measure +/-1A. In that case the ADC voltage goes from -5 to +5V
                        Resolution=(1.111/0x1000000); //66nA/step
                        PCL_Level = 0x2782;     //0.125V
                        DPS_Level = 0x1110;     //-1V
                        Force_Current = 0x05D1; //25mA (16.78 uA/step)
                        Expected_Current = -0.025; //
                        VI_DIAGS().RegWrite(mypins, PCL_SET_LEVEL, 0x29B0);     //0.125V 
                        break;
                case 2: Str_Value << "PCL MI Q4 Low ADC Verification";
                        //The resolution is that the ADC can measure +/-1A. In that case the ADC voltage goes from -5 to +5V
                        Resolution=(1.111/0x1000000); //66nA/step
                        PCL_Level = 0x243E;     //-0.125V
                        DPS_Level = 0x3E93;     //3V
                        Force_Current = 0x05D1; //25mA (16.78 uA/step)
                        Expected_Current = 0.025; //
                        VI_DIAGS().RegWrite(mypins, PCL_SET_LEVEL, 0x266C);     //-0.125V 
                        break;
                case 3: Str_Value << "PCL MI Q4 High ADC Verification";
                        //The resolution is that the ADC can measure +/-2A. In that case the ADC voltage goes from -5 to +5V
                        Resolution=(2.222/0x1000000); //132nA/step
                        PCL_Level = 0x243E;     //-0.125V
                        DPS_Level = 0x27D0;     //1V
                        Force_Current = 0x0BA2; //50mA (16.78 uA/step)
                        Expected_Current = 0.050; //
                        VI_DIAGS().RegWrite(mypins, PCL_SET_LEVEL, 0x266C);     //-0.125V 
                break;
            }
        
            //Clear All Alarms
            VI_DIAGS().RegWrite(mypins,PCL_STATUS, PCL_STATUS_ALM_WE | PCL_STATUS_ALM |
                                                   PCL_STATUS_PCL_OVLD_WE | PCL_STATUS_PCL_OVLD |
                                                   PCL_STATUS_TSD_LO_WE | PCL_STATUS_TSD_LO |
                                                   PCL_STATUS_TSD_HI_WE | PCL_STATUS_TSD_HI);
            
            //Set DPS Level
            VI_DIAGS().RegWrite(mypins,AD5560_FIN_DAC_X1, DPS_Level);       //Force Voltage
            //Set PCL LEVEL
            VI_DIAGS().RegWrite(mypins,PCL_SET_LEVEL, PCL_Level);
            LTXC::Cosmos::MicroSecDelay::wait(5000); //stable wait, but could be optimized
            
            //***********************************************************************
            //Set PCL Mode
            PCL_Set_Mode(mypins, Range);
            //Connect Force Lines
            PCL_Connect(mypins, true);
            //Gate the PCL
            PCL_Gate(mypins, true);
            //***********************************************************************
            LTXC::Cosmos::MicroSecDelay::wait(500); //stable wait, but could be optimized
            
            //Sink/Source with the PCL
            VI_DIAGS().RegWrite(mypins,PCL_SET_CURRENT, Force_Current);        //
            
            //Connect the PCL
            LTXC::Cosmos::MicroSecDelay::wait(10000); //stable wait, but could be optimized
                          
             //Start the ADC Measurement
            VI_DIAGS().RegWrite(mypins,START_MEASUREMENT, START_MEASUREMENT_PCL_WE | START_MEASUREMENT_PCL);

            //Wait until DPS Ready
            VI.SetTimeout(0.2);
            if (VI.Wait(mypins).AnyEqual(true))
            {
                utl_IPinMLIter pinIter(UTL_GetInternalPinML(mypins).Begin());
                DLOG::DLogFailMessage( (*pinIter).GetBoardSlot(), (*pinIter).GetBoardChannel(), 0, "A timeout occured" , "");
            }
            
            measResult = VI_DIAGS().RegRead(mypins, PCL_STATUS, 0);
            Single_Data = VI_DIAGS().RegRead(mypins, TOTAL_CALCULATED_POWER, 0);
            for (ptr=0; ptr<mypins.GetNumPins(); ptr++)
            {
                //Check the Measure Mode
                if ((measResult[SITE_1][ptr] & 0x1F) != 0)
                {
                    measPassFail[SITE_1][GetPinMLIndex(mypins[ptr])]=1.0;
                    if (numberOfFailsToLog[SITE_1][GetPinMLIndex(mypins[ptr])] > 0)
                    {   
                        failCmd.str("");
                        failCmd << "UnExpected Alarm Occurred";
                        failCmd << " Total Calculated Power=" << std::dec << (Single_Data[SITE_1][ptr]/10) << "W";
                        DLOG::DLogFailMessage( (*UTL_GetInternalPinML(mypins).Begin()).GetBoardSlot(), 0, 0, failCmd.str().c_str() , "");
                        --numberOfFailsToLog[SITE_1][GetPinMLIndex(mypins[ptr])];
                    }                   
                }
            }
            
            Sim_Result = (2 << MEASURED_VALUE_M_MODE_OFFSET) + (Range<<MEASURED_VALUE_RANGE_OFFSET) + ((int)(Expected_Current/Resolution) & 0xFFFFFF);
            measResult = VI_DIAGS().RegRead(mypins, MEASURED_VALUE, Sim_Result);
            for (ptr=0; ptr<mypins.GetNumPins(); ptr++)
            {
                if ((measResult[SITE_1][ptr] & MEASURED_VALUE_M_MODE) != (2 << MEASURED_VALUE_M_MODE_OFFSET))
                {
                    measPassFail[SITE_1][GetPinMLIndex(mypins[ptr])]=1.0;
                    if (numberOfFailsToLog[SITE_1][GetPinMLIndex(mypins[ptr])] > 0)
                    {
                        DLOG::DLogFailMessage( (*UTL_GetInternalPinML(mypins).Begin()).GetBoardSlot(), 0, 0, "MODE ERROR" , "");
                        --numberOfFailsToLog[SITE_1][GetPinMLIndex(mypins[ptr])];
                    }
                }
                //Check the Control Bits
                if ((measResult[SITE_1][ptr] & MEASURED_VALUE_RANGE) != (Range<<MEASURED_VALUE_RANGE_OFFSET))
                {
                    measPassFail[SITE_1][GetPinMLIndex(mypins[ptr])]=1.0;
                    if (numberOfFailsToLog[SITE_1][GetPinMLIndex(mypins[ptr])] > 0)
                    {
                        DLOG::DLogFailMessage( (*UTL_GetInternalPinML(mypins).Begin()).GetBoardSlot(), 0, 0, "MEASURED VALUE RANGE ERROR" , "");
                        --numberOfFailsToLog[SITE_1][GetPinMLIndex(mypins[ptr])];
                    }
                }
                //Check the ADC_OVLD
                if ((measResult[SITE_1][ptr] & MEASURED_VALUE_ADC_OVLD) != 0x00000000)
                {
                    measPassFail[SITE_1][GetPinMLIndex(mypins[ptr])]=1.0;
                    if (numberOfFailsToLog[SITE_1][GetPinMLIndex(mypins[ptr])] > 0)
                    {
                        DLOG::DLogFailMessage( (*UTL_GetInternalPinML(mypins).Begin()).GetBoardSlot(), 0, 0, "OVLD ERROR" , "");
                        --numberOfFailsToLog[SITE_1][GetPinMLIndex(mypins[ptr])];
                    }
                }
                //Check the PCL_ERROR
                if ((measResult[SITE_1][ptr] & MEASURED_VALUE_PCL_ERROR) != 0x00000000)
                {
                    measPassFail[SITE_1][GetPinMLIndex(mypins[ptr])]=1.0;
                    if (numberOfFailsToLog[SITE_1][GetPinMLIndex(mypins[ptr])] > 0)
                    {
                        DLOG::DLogFailMessage( (*UTL_GetInternalPinML(mypins).Begin()).GetBoardSlot(), 0, 0, "PCL ERROR" , "");
                        --numberOfFailsToLog[SITE_1][GetPinMLIndex(mypins[ptr])];
                    }
                }

                Single_Data=VI_DIAGS().RegRead(mypins, MEAS_BUF_POINTER, Range);
                if (Single_Data[SITE_1][ptr] != Range)
                {
                    measPassFail[SITE_1][GetPinMLIndex(mypins[ptr])] = 1.0;
                    if (numberOfFailsToLog[SITE_1][GetPinMLIndex(mypins[ptr])] > 0)
                    {
                        failCmd.str("");
                        failCmd << "Measure Pointer Not Correct";
                        failCmd << std::dec << " Actual Pointer:" << Single_Data[SITE_1][ptr];
                        failCmd << std::dec << " Expected Pointer:"  << Range;
                        DLOG::DLogFailMessage( (*UTL_GetInternalPinML(mypins).Begin()).GetBoardSlot(), 0, 0, failCmd.str().c_str() , "");
                        --numberOfFailsToLog[SITE_1][GetPinMLIndex(mypins[ptr])];
                    }
                }

                //Set Capture Pointer
                VI_DIAGS().RegWrite(mypins,DDR_CAPTURE_POINTER, (Range-1));
                measDDR2Result = VI_DIAGS().RegRead(mypins, CAPTURE_MEMORY_DATA, Sim_Result);
                if (measResult[SITE_1][ptr] != measDDR2Result[SITE_1][ptr])
                {
                    measPassFail[SITE_1][GetPinMLIndex(mypins[ptr])] = 1.0;
                    if (numberOfFailsToLog[SITE_1][GetPinMLIndex(mypins[ptr])] > 0)
                    {
                        failCmd.str("");
                        failCmd << "Memory Contents Not Correct";
                        failCmd << std::hex << " measResult:" << measResult[SITE_1][ptr];
                        failCmd << std::hex << " measDDR2Result:" << measDDR2Result[SITE_1][ptr];
                        DLOG::DLogFailMessage( (*UTL_GetInternalPinML(mypins).Begin()).GetBoardSlot(), 0, 0, failCmd.str().c_str() , "");
                        --numberOfFailsToLog[SITE_1][GetPinMLIndex(mypins[ptr])];
                    }
                }
                
                //Check Power Overload
                Single_Data = VI_DIAGS().RegRead(mypins, FPGA_STATUS, 0);
                if ((Single_Data[SITE_1][ptr] & 0x20) != 0)
                {
                    measPassFail[SITE_1][GetPinMLIndex(mypins[ptr])] = 1.0;
                    if (numberOfFailsToLog[SITE_1][GetPinMLIndex(mypins[ptr])] > 0)
                    {
                        failCmd.str("");
                        failCmd << "A Power Overload Alarm Occured";                       
                        failCmd << std::hex << " FPGA Status:" << Single_Data[SITE_1][ptr];
                        DLOG::DLogFailMessage( (*UTL_GetInternalPinML(mypins).Begin()).GetBoardSlot(), 0, 0, failCmd.str().c_str() , "");
                        --numberOfFailsToLog[SITE_1][GetPinMLIndex(mypins[ptr])];
                    }
                }
                
                //Sign extend
                if (measResult[SITE_1][ptr] & 0x800000) measResult[SITE_1][ptr]=measResult[SITE_1][ptr] | 0xFF000000;
                else measResult[SITE_1][ptr]=measResult[SITE_1][ptr] & 0x00FFFFFF;
                measAverageValueCurrentI[SITE_1][ptr] = measResult[SITE_1][ptr] * Resolution;
                //cout << hex << "measAverageValue:" << measAverageValueForceV[SITE_1][ptr] << std::endl;
            }

            dlogPassed &= logMultiPinsResult(
                                        mypins,
                                        testId,
                                        measAverageValueCurrentI,                //Measured Voltage
                                        Expected_Current,                        //Forced Current
                                        ( accuracyLimit ),
                                        DLOG::DLOG_SCALE_NONE,
                                        DLOG::DLOG_UNIT_AMP,
                                        Str_Value);

            //Sink 0mA with the PCL
            VI_DIAGS().RegWrite(mypins,PCL_SET_CURRENT, 0x00000000);        //0mA
            
            //***********************************************************************
            //UnGate the PCL
            PCL_Gate(mypins, false);
            //Disconnect Force Lines
            PCL_Connect(mypins, false);
            //Clear PCL Mode
            PCL_Set_Mode(mypins, 0);
           //***********************************************************************
             
        }
        testId++;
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
                                   "PCL ADC Control Bits Verification"  );
    testId++;

    //**************************************************************************
    //Setup the PCL Capture ADC
    //**************************************************************************
    //This test captures 128 samples and calculates the difference between
    //the minimum value and maximum value and log these noise levels.
    //This measurement is done for all OS values and for different Force values.
    //This test does also check the Capture mode of the ADC interface in the FPGA
    //This capture measurement is done only once on the first pin that is valid for this PCL. The
    //PCL ADC is shared for 4 channels.
    //**************************************************************************
    DCVSelectMode(SELECT_PER_PCL);
    DCVSelectFirstPins(mypins);
    measPassFail=0;     //All Pass

    int Sample_No,Pin_No;
    Resolution=(2.0/0x1000000); //119nA/step

    //Set Measurement Buffer Pointer
    VI_DIAGS().RegWrite(mypins,MEAS_BUF_POINTER, 0x00000000);

    //Write Configuration
    //Sample Period = 12uS
    VI_DIAGS().RegWrite(mypins,PCL_MEASURE_CONFIG, PCL_MEASURE_CONFIG_STORE_ALL_WE | PCL_MEASURE_CONFIG_STORE_ALL |
                                                   PCL_MEASURE_CONFIG_AVG_COUNT_WE | (0x7 << PCL_MEASURE_CONFIG_AVG_COUNT_OFFSET) |
                                                   PCL_MEASURE_CONFIG_SAMPLE_PERIOD_WE | 0x2);
    VI_DIAGS().RegWrite(mypins,PCL_ADC_CONFIG,    PCL_ADC_CONFIG_OS_WE | (0 << PCL_ADC_CONFIG_OS_OFFSET));    //Set OS-Bits

    VI_DIAGS().RegWrite(mypins,PCL_SETTLING_DELAY, PCL_SETTLING_DELAY_VAL_WE | 0);

    for (int OS=0; OS<7; OS++)
    {
        DCVSelectMode(SELECT_PER_PCL);
        DCVSelectFirstPins(mypins);

        FloatM1D measValueAmplitude(mypins.GetNumPins());

        Range=1;

        //***********************************************************************
        //Set PCL in Q4 Mode
        PCL_Set_Mode(mypins, 2);
        //Connect Force Lines
        PCL_Connect(mypins, true);
        //Gate the PCL
        PCL_Gate(mypins, true);
        //***********************************************************************
        
        VI_DIAGS().RegWrite(mypins,PCL_SET_CURRENT, 0x000333);        //12.5mA

        LTXC::Cosmos::MicroSecDelay::wait(200000); //stable wait, but could be optimized
        
        measResult = VI_DIAGS().RegRead(mypins, PCL_STATUS, 0);
        for (ptr=0; ptr<mypins.GetNumPins(); ptr++)
        {
            //Check the Measure Mode
            if ((measResult[SITE_1][ptr] & 0x1F) != 0)
            {
                measPassFail[SITE_1][GetPinMLIndex(mypins[ptr])]=1.0;
                if (numberOfFailsToLog[SITE_1][GetPinMLIndex(mypins[ptr])] > 0)
                {
                    failCmd.str("");
                    failCmd << "UnExpected Alarm Occured";
                    DLOG::DLogFailMessage( (*UTL_GetInternalPinML(mypins).Begin()).GetBoardSlot(), 0, 0, failCmd.str().c_str() , "");
                    --numberOfFailsToLog[SITE_1][GetPinMLIndex(mypins[ptr])];
                }
            }
        }
  
        //Sample Period = 12uS, Single Sample, OS=0, Only the measurement is stored
        VI_DIAGS().RegWrite(mypins,PCL_ADC_CONFIG,    PCL_ADC_CONFIG_OS_WE | (OS << PCL_ADC_CONFIG_OS_OFFSET));    //Set OS-Bits

        Str_Value.str("");
        Str_Value << "ADC/DPS Noise Test OS=" << OS;

        //Set Measurement Buffer Pointer
        VI_DIAGS().RegWrite(mypins,MEAS_BUF_POINTER, 0x00000000);

        //Wait until AD5560 is Ready
        LTXC::Cosmos::MicroSecDelay::wait(20000); //stable wait, but could be optimized

        //Start the ADC Measurement
        VI_DIAGS().RegWrite(mypins,START_MEASUREMENT, START_MEASUREMENT_PCL_WE | START_MEASUREMENT_PCL);

        //Wait until DPS Ready
        VI.SetTimeout(0.2);
        if (VI.Wait(mypins).AnyEqual(true))
        {
            DLOG::DLogFailMessage( (*UTL_GetInternalPinML(mypins).Begin()).GetBoardSlot(), (*UTL_GetInternalPinML(mypins).Begin()).GetBoardChannel(), 0, "A timeout occured" , "");
        }

        //Check the number of samples
        Single_Data=VI_DIAGS().RegRead(mypins, MEAS_BUF_POINTER, 128);
        for (Pin_No=0; Pin_No<mypins.GetNumPins(); Pin_No++)
        {
            if (Single_Data[SITE_1][Pin_No] != 128)
            {
                //cout << "Pin Index: " << hex <<  GetPinMLIndex(mypins[Pin_No]) << std::endl;
                measPassFail[SITE_1][GetPinMLIndex(mypins[Pin_No])] = 1.0;
                if (numberOfFailsToLog[SITE_1][GetPinMLIndex(mypins[Pin_No])] > 0)
                {
                    failCmd.str("");
                    failCmd << "Measure Pointer Not Correct";
                    failCmd << std::dec << " Actual Pointer:" << Single_Data[SITE_1][Pin_No];
                    failCmd << std::dec << " Expected Pointer: 128";
                    DLOG::DLogFailMessage( (*UTL_GetInternalPinML(mypins).Begin()).GetBoardSlot(), 0, 0, failCmd.str().c_str() , "");
                    --numberOfFailsToLog[SITE_1][GetPinMLIndex(mypins[Pin_No])];
                }
            }
        }

        Sim_Result = (2 << MEASURED_VALUE_M_MODE_OFFSET) + (Range<<MEASURED_VALUE_RANGE_OFFSET);
        VI_DIAGS().RegWrite(mypins,DDR_CAPTURE_POINTER, 0x00000000);
        Read_Data = VI_DIAGS().HydrantRead(mypins, CAPTURE_MEMORY_DATA, Single_Data[SITE_1][0],Sim_Result);  //is the return a pointer to an array?
        for (Pin_No=0; Pin_No<mypins.GetNumPins(); Pin_No++)
        {
            Vmaximum=-100;
            Vminimum=100;
            for (Sample_No=0; Sample_No< Single_Data[SITE_1][0]; Sample_No++)
            {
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
                                            DLOG::DLOG_UNIT_AMP,
                                            Str_Value);

        testId++;

        //Sink 0mA with the PCL
        VI_DIAGS().RegWrite(mypins,PCL_SET_CURRENT, 0x00000000);        //0mA
        
        //***********************************************************************
        //UnGate the PCL
        PCL_Gate(mypins, false);
        //Disconnect Force Lines
        PCL_Connect(mypins, false);
        //Clear PCL Mode
        PCL_Set_Mode(mypins, 0);
        //***********************************************************************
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
                                   "PCL ADC Capture Control Bits Verification"  );


    //**************************************************************************
    //Power Off AD5560
    //**************************************************************************

    DCVSelectMode(SELECT_PARALLEL);
    DCVSelectFirstPins(mypins);

    VI_DIAGS().RegWrite(mypins,AD5560_DPS_REG1, AD5560_DPS_REG1_SW_INH_WE);

    //Disconnect DUTGND AD5560 from GND    
    VI_DIAGS().RegWrite(mypins,AD5560_DPS_REG2, AD5560_DPS_REG2_GPO_WE);

    //Wait switch to be closed
    LTXC::Cosmos::MicroSecDelay::wait(1000); //stable wait, but could be optimized

    //Disconnect the internal 10k sense connection
    VI_DIAGS().RegWrite(mypins,AD5560_DPS_REG2, AD5560_DPS_REG2_INT10K_WE |
                                                AD5560_DPS_REG2_GUARD_WE);

    //Power Down the AD5560
    VI_DIAGS().RegWrite(mypins,AD5560_SYS_CTRL, AD5560_SYS_CTRL_PD_WE);
    
    //Set Back the Total Power to 240W
    VI_DIAGS().RegWrite(mypins,PWR_LIMIT_CODE, 0x8024); //Write Code
    VI_DIAGS().RegWrite(mypins,PWR_LIMIT, 2400);        //240W
    
    // restore calibration values
    WriteDefaultCalToHardware();
    
    return (dlogPassed) ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}

void vis72_brd_PCL_ADC_Interface_chk::PCL_Set_Mode(UTL::PinML mypins, int Mode)
{
    //Set PCL Mode
    VI_DIAGS().RegWrite(mypins,PCL_CONNECT, PCL_CONNECT_PCL_MODE_WE | (Mode << PCL_CONNECT_PCL_MODE_OFFSET));
    
    return;
}

void vis72_brd_PCL_ADC_Interface_chk::PCL_Connect(UTL::PinML mypins, bool Connect)
{
    if (Connect)
    {
        //Connect Force Lines
        VI_DIAGS().RegWrite(mypins,PCL_CONNECT, PCL_CONNECT_CON_FRC_WE | PCL_CONNECT_CON_FRC);
    }
    else
    {
        //Disconnect Force Lines
        VI_DIAGS().RegWrite(mypins,PCL_CONNECT, PCL_CONNECT_CON_FRC_WE);
        //LTXC::Cosmos::MicroSecDelay::wait(1000); //stable wait, but could be optimized
    }
    
    return;
}

void vis72_brd_PCL_ADC_Interface_chk::PCL_Gate(UTL::PinML mypins, bool Gate)
{
    if (Gate) 
    {
        //Gate the PCL
        VI_DIAGS().RegWrite(mypins,PCL_CONNECT, PCL_CONNECT_CONNECT_WE | PCL_CONNECT_CONNECT);            
        //Enable the LT1970A
        VI_DIAGS().RegWrite(mypins,PCL_CONNECT, PCL_CONNECT_ENABLE_WE | PCL_CONNECT_ENABLE);            
        //Connect Sense Lines
        VI_DIAGS().RegWrite(mypins,PCL_CONNECT, PCL_CONNECT_CON_SNS_WE | PCL_CONNECT_CON_SNS);
    }
    else
   {
        //Disable the LT1970A
        VI_DIAGS().RegWrite(mypins,PCL_CONNECT, PCL_CONNECT_CONNECT_WE);  
        //Open Sense Lines
        VI_DIAGS().RegWrite(mypins,PCL_CONNECT, PCL_CONNECT_ENABLE_WE);
        //UnGate the PCL
        VI_DIAGS().RegWrite(mypins,PCL_CONNECT, PCL_CONNECT_CON_SNS_WE);                                     
    }
    
    return;
}

