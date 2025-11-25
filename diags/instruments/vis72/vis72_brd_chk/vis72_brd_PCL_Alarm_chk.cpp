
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
/// \file     vis72_brd_PCL_Alarm_chk.cpp
/// \brief    The purpose of this test is to verify the alarms. It checks if the 
///           alarms triggers right by set certain voltage-levels with the AD5560
///
/////////////////////////////////////////////////////////////////////////////////////

#include <iostream>
#include "vis72_brd_PCL_Alarm_chk.h"

using namespace LTXC;
using namespace LTXC::DCVAPI;
using namespace LTXC::PHX_VIS72::SEG1::HAWK;

/**
 * RunTask is the "meat" of the vis72 diagnostic task.  This is where measurements are made,
 * and results are datalogged.
 *
 * @return single PASS/FAIL result of the task
 */
LTXC::DCVAPI::DiagStatus vis72_brd_PCL_Alarm_chk::RunTask()
{
    bool dlogPassed(true);
    bool retrieveXmlParams( true );
    float Threshold_Voltage,Force_Resolution,Ramp_Voltage;
    float  Ramp_Start, Ramp_Stop;
    IntM1D measResult;
    IntM1D PCL_Status,FPGA_Status,PCL_Con;
    int SlotNo, ChanNo; 
    int AlarmCode, Normal_Status, Con_Status;
    int Range=0;
    UTL::PinML mypins = UTL_VOID;
    std::ostringstream Str_Value;
    std::ostringstream failCmd;

    /* Parameters which are retrieved from the XML file */
    int     XMLPARAM_tnStart;
    int     XMLPARAM_tnEnd;
    int     XMLPARAM_nrErrorLogs;
    bool    XMLPARAM_noLoad = true;

    retrieveXmlParams &= DiagSupportAPI::GetCharParameter("TN_START",XMLPARAM_tnStart );
    retrieveXmlParams &= DiagSupportAPI::GetCharParameter("TN_END",XMLPARAM_tnEnd );
    retrieveXmlParams &= DiagSupportAPI::GetCharParameter("TN_MAX_ERRORS",XMLPARAM_nrErrorLogs );
    retrieveXmlParams &= DiagSupportAPI::GetCharParameter("NO_LOAD",XMLPARAM_noLoad );
    
    if(XMLPARAM_noLoad)
    {
        DLOG::DLogTestTitle("PCL Alarm Checker - No Load",XMLPARAM_tnStart, XMLPARAM_tnEnd);
    }
    else
    {
        DLOG::DLogTestTitle("PCL Alarm Checker",XMLPARAM_tnStart, XMLPARAM_tnEnd);
    }
    
    double accuracyLimit;
    double specLo,specHi;
    retrieveXmlParams &= DiagSupportAPI::GetTaskLimits("TN_ACCURACY" ,accuracyLimit, specLo, specHi, 0.3, 0.0, 0.0 );
    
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
    //Setup the DPS (AD5560) to apply a voltage to the PCL and function as a Current Load.
    //************************************************************************************************
    DCVSelectMode(SELECT_PARALLEL);
    DCVSelectFirstPins(mypins);

    VI_DIAGS().RegWrite(mypins,AD5560_FIN_DAC_X1, 0x1C70);          //Force 0V

    Force_Resolution = (22.5/65536);
    
    //Set output FIN_DAC to input amplifier
    VI_DIAGS().RegWrite(mypins,AD5560_SYS_CTRL, AD5560_SYS_CTRL_FINGND_WE);

    //Set the Current Range to 25mA
    VI_DIAGS().RegWrite(mypins,AD5560_DPS_REG1, AD5560_DPS_REG1_I_WE | (4<<AD5560_DPS_REG1_I_OFFSET));
    //Disable the Clamps
    VI_DIAGS().RegWrite(mypins,AD5560_DPS_REG1, AD5560_DPS_REG1_CLEN_WE);
    
    //Connect DGS AD5560 to GND and disconnect the rest
    VI_DIAGS().RegWrite(mypins,AD5560_DPS_REG2, AD5560_DPS_REG2_GPO_WE | AD5560_DPS_REG2_GPO);
    
    //Set IClamps on the maximum current of the range
    VI_DIAGS().RegWrite(mypins,AD5560_CLL_DAC_X1, 0x1BFF);      //ICLL = maximum of the Current Range
    VI_DIAGS().RegWrite(mypins,AD5560_CLH_DAC_X1, 0xE400);      //ICLH = maximum of the Current Range
    
    //Wait switch to be closed
    LTXC::Cosmos::MicroSecDelay::wait(1000); //stable wait, but could be optimized

    VI_DIAGS().RegWrite(mypins,DDR_CAPTURE_POINTER, 0x00000000);
    
    VI.SetTimeout(0.02);
    if (VI.Wait(mypins).AnyEqual(true))
    {
        utl_IPinMLIter pinIter(UTL_GetInternalPinML(mypins).Begin());
        DLOG::DLogFailMessage( (*pinIter).GetBoardSlot(), (*pinIter).GetBoardChannel(), 0, "A timeout occured" , "");
    }
    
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

    VI_DIAGS().RegWrite(mypins,PCL_SET_CURRENT, 0x02E9);    //12.5mA (16.78 uA/step)
    
    
    VI.SetTimeout(0.02);
    if (VI.Wait(mypins).AnyEqual(true))
    {
        utl_IPinMLIter pinIter(UTL_GetInternalPinML(mypins).Begin());
        DLOG::DLogFailMessage( (*pinIter).GetBoardSlot(), (*pinIter).GetBoardChannel(), 0, "A timeout occured" , "");
    }
    
    //************************************************************************************************
    //Configure the PCL ADC checker to measure the current.
    //************************************************************************************************

    //************************************************************************************************
    int numberOfCases = 1;
    //when the system is tested withouth heatsink we only test the first case of the switch. 
    //this way we prevent that there is any significant heat is dissipated.
    if( XMLPARAM_noLoad )
    {
        numberOfCases = 1; 
    }
    else
    {
        numberOfCases = 9;
    }
    for (int Condition=0; Condition< numberOfCases; Condition++)
    {  
        Str_Value.str("");
        DCVSelectMode(SELECT_PARALLEL);
        DCVSelectFirstPins(mypins);
        
        VI_DIAGS().RegWrite(mypins,AD5560_FIN_DAC_X1, 0x1C70);          //Force 0V
        
        switch(Condition)
        {
            case 0: //Set PCL is Q2 mode and ramp the DPS voltage to from start to stop and log the Alarm Point
                    
                    Str_Value << "Q2 Alarm Level";
                    VI_DIAGS().RegWrite(mypins,PCL_SET_LEVEL, 0x2B57);      //0.250V 
                    Range = 1;
                    Threshold_Voltage = 1.0;
                    Ramp_Start = 0.4;
                    Ramp_Stop = 1.6;
                    AlarmCode = 0x03;
                    Normal_Status = 0x00;
                    Con_Status = 0x3D;
                    break;
            case 1: //Set PCL is Q4 Low mode and ramp the DPS voltage from start to stop and log the Alarm Point
                    
                    Str_Value << "Q4 Low Alarm Level";
                    VI_DIAGS().RegWrite(mypins, PCL_SET_LEVEL, 0x24D5);     //-0.250V 
                    Range = 2;
                    Threshold_Voltage = 8.5;        //Because of the leakage of the second LT1970 this value is decreased by 0.3V
                    Ramp_Start = 7.0;               //see document "Leakage Problem LT1970A.docx"
                    Ramp_Stop = 10.0;
                    AlarmCode = 0x03;
                    Normal_Status = 0x00;
                    Con_Status = 0x3E;
                    break;
            case 2: //Set PCL is Q4 High mode and ramp the DPS voltage from start to stop and log the Alarm Point
                    
                    Str_Value << "Q4 High Alarm Level";
                    Range = 3;
                    Threshold_Voltage = 2.75;
                    Ramp_Start = 1.5;
                    Ramp_Stop = 3.5;
                    AlarmCode = 0x03;
                    Normal_Status = 0x00;
                    Con_Status = 0x3F;
                    break;
            case 3: //Set PCL is Q4 High mode and ramp the DPS voltage from start to stop and log the Alarm Point and set the PCL Gain to maximal
                    Str_Value << "Q4 High Alarm Level with max Gain";
                    VI_DIAGS().RegWrite(mypins,PCL_VPROT_POS_OFFSET, 0x0000);
                    VI_DIAGS().RegWrite(mypins,PCL_VPROT_POS_GAIN, 0xFFFF);         //Gain= 1.125
                    Range = 3;
                    Threshold_Voltage = 2.75 * 1.125;
                    Ramp_Start = 1.5;
                    Ramp_Stop = 3.5;
                    AlarmCode = 0x03;
                    Normal_Status = 0x00;
                    Con_Status = 0x3F;
                    break;
            case 4: //Set PCL is Q4 High mode and ramp the DPS voltage from start to stop and log the Alarm Point and set the PCL Gain to minimal
                    Str_Value << "Q4 High Alarm Level with min Gain";
                    VI_DIAGS().RegWrite(mypins,PCL_VPROT_POS_OFFSET, 0x0000);
                    VI_DIAGS().RegWrite(mypins,PCL_VPROT_POS_GAIN, 0x0000);         //Gain= 0.875
                    Range = 3;
                    Threshold_Voltage = 2.75 * 0.875;
                    Ramp_Start = 1.5;
                    Ramp_Stop = 3.5;
                    AlarmCode = 0x03;
                    Normal_Status = 0x00;
                    Con_Status = 0x3F;
                    break;  
            case 5: //Set PCL is Q4 High mode and ramp the DPS voltage from start to stop and log the Alarm Point and set the PCL Offset to maximal
                    Str_Value << "Q4 High Alarm Level with max Offset";
                    VI_DIAGS().RegWrite(mypins,PCL_VPROT_POS_OFFSET, 0x7FFF);       //(+164mV)
                    VI_DIAGS().RegWrite(mypins,PCL_VPROT_POS_GAIN, 0x8000);         
                    Range = 3;
                    Threshold_Voltage = 2.75 + 0.164;
                    Ramp_Start = 1.5;
                    Ramp_Stop = 3.5;
                    AlarmCode = 0x03;
                    Normal_Status = 0x00;
                    Con_Status = 0x3F;
                    break;
            case 6: //Set PCL is Q4 High mode and ramp the DPS voltage from start to stop and log the Alarm Point and set the PCL Offset to minimal
                    Str_Value << "Q4 High Alarm Level with min Offset";
                    VI_DIAGS().RegWrite(mypins,PCL_VPROT_POS_OFFSET, 0x8000);       //(-164mV)
                    VI_DIAGS().RegWrite(mypins,PCL_VPROT_POS_GAIN, 0x8000); 
                    VI_DIAGS().RegWrite(mypins, PCL_SET_LEVEL, 0x24D5);     //-0.250V 
                    Range = 3;
                    Threshold_Voltage = 2.75 - 0.164;
                    Ramp_Start = 1.5;
                    Ramp_Stop = 3.5;
                    AlarmCode = 0x03;
                    Normal_Status = 0x00;
                    Con_Status = 0x3F;
                    break;                       
            case 7: //Check the Comparators (LM393M)
                    Str_Value << "Check the Alarm Comparators (1V) (LM393M)";
                    VI_DIAGS().RegWrite(mypins,PCL_VPROT_POS_OFFSET, 0x0000);       //(-164mV)
                    VI_DIAGS().RegWrite(mypins,PCL_VPROT_POS_GAIN, 0x8000);
                    VI_DIAGS().RegWrite(mypins,PCL_SET_LEVEL, 0x2B57);              //0.250V 
                    Range = 1;
                    Threshold_Voltage = 1.0;
                    Ramp_Start = 0.5;
                    Ramp_Stop = 1.6;
                    AlarmCode = 0x00;
                    Normal_Status = 0x00;
                    Con_Status = 0x09;
                    break;                       
            case 8: //Check the Comparators (LM393M)
                    Str_Value << "Check the Alarm Comparators (8.8V) (LM393M)";
                    VI_DIAGS().RegWrite(mypins,PCL_VPROT_POS_OFFSET, 0x0000);       //(-164mV)
                    VI_DIAGS().RegWrite(mypins,PCL_VPROT_POS_GAIN, 0x8000);                            
                    Range = 2;
                    Threshold_Voltage = 8.8;
                    Ramp_Start = 7.0;
                    Ramp_Stop = 10.0;
                    AlarmCode = 0x00;
                    Normal_Status = 0x00;
                    Con_Status = 0x0A;
                    break;                       
         } 
        
        DCVSelectMode(SELECT_PER_PCL);
        DCVSelectFirstPins(mypins);             //Only do the First pin
        {
            FloatM1D measThresholdVoltage(mypins.GetNumPins(),0);
            FloatM1D measPassFail(mypins.GetNumPins(), 0);
            FloatM1D Threshold_Found(mypins.GetNumPins(), 0);

            //Enable the AD5560 Chip
            VI_DIAGS().RegWrite(mypins,AD5560_DPS_REG1, AD5560_DPS_REG1_SW_INH_WE | AD5560_DPS_REG1_SW_INH);
            VI_DIAGS().RegWrite(mypins,AD5560_DPS_REG2, AD5560_DPS_REG2_INT10K_WE | AD5560_DPS_REG2_INT10K);
            
            //***********************************************************************
            //Set PCL Mode
            PCL_Set_Mode(mypins, Range);
            //Connect Force Lines
            PCL_Connect(mypins, true);
            //Gate the PCL
            if (Condition<7) PCL_Gate(mypins, true);
            //***********************************************************************
            //Wait until connected
            LTXC::Cosmos::MicroSecDelay::wait(1000); //stable wait, but could be optimized
            
            //Clear the local sense
            if (Condition<7) VI_DIAGS().RegWrite(mypins,AD5560_DPS_REG2, AD5560_DPS_REG2_INT10K_WE);
            
            //Wait until voltage is settled
            LTXC::Cosmos::MicroSecDelay::wait(1000); //stable wait, but could be optimized
            
            //Check if PCL Alarm is cleared
            FPGA_Status = VI_DIAGS().RegRead(mypins, FPGA_STATUS,0);
            for (int ptr=0; ptr<mypins.GetNumPins(); ptr++)
            {
                if ((FPGA_Status[SITE_1][ptr] & 0x80) == 0x80)
                {   measPassFail[SITE_1][ptr] = 1.0;
                    if (numberOfFailsToLog[SITE_1][GetPinMLIndex(mypins[ptr])] > 0)
                    {   
                        failCmd.str("");
                        failCmd << "Unexpected Alarm Occurred: " << std::hex << FPGA_Status[SITE_1][ptr];
                        DLOG::DLogFailMessage( (*UTL_GetInternalPinML(mypins).Begin()).GetBoardSlot(), 0, 0, failCmd.str().c_str() , "");
                        --numberOfFailsToLog[SITE_1][GetPinMLIndex(mypins[ptr])];
                    }                     
                }                            
            }   
             
            for (Ramp_Voltage=Ramp_Start; Ramp_Voltage<Ramp_Stop; Ramp_Voltage=Ramp_Voltage+0.01 )
            {
                VI_DIAGS().RegWrite(mypins,AD5560_FIN_DAC_X1, (Ramp_Voltage+2.5)/Force_Resolution);          //Force Voltage
                //Wait until voltage is settled
                LTXC::Cosmos::MicroSecDelay::wait(5000); //stable wait, but could be optimized
                
                //Check if Alarm
                int Ret_val= Normal_Status;
                if (Ramp_Voltage > Threshold_Voltage) Ret_val = AlarmCode;
                
                PCL_Con = VI_DIAGS().RegRead(mypins, PCL_CONNECT, Ret_val);
                PCL_Status = VI_DIAGS().RegRead(mypins, PCL_STATUS, Ret_val);
                FPGA_Status = VI_DIAGS().RegRead(mypins, FPGA_STATUS, 0x80);
                
                utl_IPinML ipins = UTL_GetInternalPinML(mypins);
                int ptr = 0;
                for (utl_IPinMLIter pinIter = ipins.Begin(); !pinIter.End(); ++pinIter, ++ptr)
                {
                    //cout << "PCL_STATUS:" << hex << PCL_Status[SITE_1][ptr] << std::endl;
                    SlotNo = (*pinIter).GetBoardSlot();
                    ChanNo = (*pinIter).GetBoardChannel();
                    //Check the Measure Mode
                    if (((PCL_Status[SITE_1][ptr] & 0x01) != 0) ||                          //Normal Operation
                        (((PCL_Status[SITE_1][ptr] & 0x20) == 0x20) && Condition>6))        //LT1970A not connected
                    {
                        if (Threshold_Found[SITE_1][ptr]==0)
                        {   measThresholdVoltage[SITE_1][ptr]=Ramp_Voltage;
                            Threshold_Found[SITE_1][ptr] = 1;
                        }
                        if (((FPGA_Status[SITE_1][ptr] & 0x80) != 0x80) && Condition<7)
                        {   measPassFail[SITE_1][ptr] = 1.0;
                            if (numberOfFailsToLog[SITE_1][GetPinMLIndex(mypins[ptr])] > 0)
                            {   
                                DLOG::DLogFailMessage( SlotNo, ChanNo, 0, "PCL Alarm Flag not set in Status Register" , "");
                                --numberOfFailsToLog[SITE_1][GetPinMLIndex(mypins[ptr])];
                            }                             
                        }
                        if ((PCL_Status[SITE_1][ptr] & 0x3) != AlarmCode)
                        {   measPassFail[SITE_1][ptr] = 1.0;
                            if (numberOfFailsToLog[SITE_1][GetPinMLIndex(mypins[ptr])] > 0)
                            {   
                                failCmd.str("");
                                failCmd << "Alarm Code not Correct ==> PCL_STATUS= " << std::hex << PCL_Status[SITE_1][ptr] << "  Expected=" << AlarmCode;
                                DLOG::DLogFailMessage( SlotNo, ChanNo, 0, failCmd.str().c_str() , "");
                                --numberOfFailsToLog[SITE_1][GetPinMLIndex(mypins[ptr])];
                            }                             
                        }
                        if (((PCL_Con[SITE_1][ptr] != 0) && Condition<7) || 
                            (((PCL_Con[SITE_1][ptr] & 0x3F) != Con_Status) && Condition>6))
                        {   measPassFail[SITE_1][ptr] = 1.0;
                            if (numberOfFailsToLog[SITE_1][GetPinMLIndex(mypins[ptr])] > 0)
                            {   
                                failCmd.str("");
                                failCmd << "The PCL is not disconnected ==> PCL_CONNECT= " << std::hex << PCL_Con[SITE_1][ptr] << "  Expected=" << 0;
                                DLOG::DLogFailMessage( SlotNo, ChanNo, 0, failCmd.str().c_str() , "");
                                --numberOfFailsToLog[SITE_1][GetPinMLIndex(mypins[ptr])];
                            }       
                        }
                    }
                    else 
                    {
                        if (Threshold_Found[SITE_1][ptr]==0)
                        {    
                            if (PCL_Status[SITE_1][ptr] != Normal_Status)
                            {   measPassFail[SITE_1][ptr] = 1.0;
                                if (numberOfFailsToLog[SITE_1][GetPinMLIndex(mypins[ptr])] > 0)
                                {   
                                    failCmd.str("");
                                    failCmd << "Connection Status not correct ==> PCL_STATUS= " << std::hex << PCL_Status[SITE_1][ptr] << "  Expected=" << Normal_Status;
                                    DLOG::DLogFailMessage( SlotNo, ChanNo, 0, failCmd.str().c_str() , "");
                                    --numberOfFailsToLog[SITE_1][GetPinMLIndex(mypins[ptr])];
                                } 
                            }
                            if ((PCL_Con[SITE_1][ptr] & 0x3F) != Con_Status)
                            {   measPassFail[SITE_1][ptr] = 1.0;
                                if (numberOfFailsToLog[SITE_1][GetPinMLIndex(mypins[ptr])] > 0)
                                {   
                                    failCmd.str("");
                                    failCmd << "PCL_CONNECT not Correct ==> PCL_CONNECT= " << std::hex << PCL_Con[SITE_1][ptr] << "  Expected=" << Con_Status;
                                    DLOG::DLogFailMessage( SlotNo, ChanNo, 0, failCmd.str().c_str() , "");
                                    --numberOfFailsToLog[SITE_1][GetPinMLIndex(mypins[ptr])];
                                } 
                            }
                        }
                        else  
                        {   //Everything disconnected 
                            if (PCL_Con[SITE_1][ptr] != 0x00)
                            {   measPassFail[SITE_1][ptr] = 1.0;
                                if (numberOfFailsToLog[SITE_1][GetPinMLIndex(mypins[ptr])] > 0)
                                {   
                                    DLOG::DLogFailMessage( SlotNo, ChanNo, 0, "The PCL is not disconnected" , "");
                                    --numberOfFailsToLog[SITE_1][GetPinMLIndex(mypins[ptr])];
                                } 
                            }
                        }                        
                    }   
                }
                //Clear All Alarms
                VI_DIAGS().RegWrite(mypins,PCL_STATUS, PCL_STATUS_ALM_WE | PCL_STATUS_ALM |
                                                       PCL_STATUS_PCL_OVLD_WE | PCL_STATUS_PCL_OVLD |
                                                       PCL_STATUS_TSD_LO_WE | PCL_STATUS_TSD_LO |
                                                       PCL_STATUS_TSD_HI_WE | PCL_STATUS_TSD_HI);
            }

            if(XMLPARAM_noLoad)
            {
                Str_Value << " - No Load";
            }
            
            if(using_sim)
            {
                measThresholdVoltage = Threshold_Voltage;
                measPassFail = 0;
            }
            
            dlogPassed &= logMultiPinsResult(
                                            mypins,
                                            testId,
                                            measThresholdVoltage,                    //Measured Voltage
                                            Threshold_Voltage,                       //Forced Current
                                            ( accuracyLimit ),
                                            DLOG::DLOG_SCALE_NONE,
                                            DLOG::DLOG_UNIT_VOLT,
                                            Str_Value);
            
            testId = testId + 1;
            dlogPassed &= logMultiPinsResult(
                                            mypins,
                                            testId,
                                            measPassFail,
                                            0,
                                            0,
                                            DLOG::DLOG_SCALE_NONE,
                                            DLOG::DLOG_UNIT_NONE,
                                            (XMLPARAM_noLoad ? "PCL Alarm Checker - No Load" : "PCL Alarm Checker"));
            testId = testId + 1;

            //Sink 0mA with the PCL
            VI_DIAGS().RegWrite(mypins,PCL_SET_CURRENT, 0x00000000);        //0mA
            VI_DIAGS().RegWrite(mypins,AD5560_FIN_DAC_X1, (2.5/Force_Resolution));          //Force Voltage 0V
            
            //***********************************************************************
            //UnGate the PCL
            PCL_Gate(mypins, false);
            //Disconnect Force Lines
            PCL_Connect(mypins, false);
            //Clear PCL Mode
            PCL_Set_Mode(mypins, 0);
            //***********************************************************************
            
            //Disable the AD5560 Chip
            VI_DIAGS().RegWrite(mypins,AD5560_DPS_REG1, AD5560_DPS_REG1_SW_INH_WE);
            VI_DIAGS().RegWrite(mypins,AD5560_DPS_REG2, AD5560_DPS_REG2_INT10K_WE | AD5560_DPS_REG2_INT10K);
        }
    }             

    // restore calibration values
    WriteDefaultCalToHardware();
    
    return (dlogPassed) ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}

void vis72_brd_PCL_Alarm_chk::PCL_Set_Mode(UTL::PinML mypins, int Mode)
{
    //Set PCL Mode
    VI_DIAGS().RegWrite(mypins,PCL_CONNECT, PCL_CONNECT_PCL_MODE_WE | (Mode << PCL_CONNECT_PCL_MODE_OFFSET));
    
    return;
}

void vis72_brd_PCL_Alarm_chk::PCL_Connect(UTL::PinML mypins, bool Connect)
{
    if (Connect)
    {
        //Connect Force Lines
        VI_DIAGS().RegWrite(mypins,PCL_CONNECT, PCL_CONNECT_CON_FRC_WE | PCL_CONNECT_CON_FRC);
        //LTXC::Cosmos::MicroSecDelay::wait(1000); //stable wait, but could be optimized
    }
    else
    {
        //Disconnect Force Lines
        VI_DIAGS().RegWrite(mypins,PCL_CONNECT, PCL_CONNECT_CON_FRC_WE);
        //LTXC::Cosmos::MicroSecDelay::wait(1000); //stable wait, but could be optimized
    }
    
    return;
}

void vis72_brd_PCL_Alarm_chk::PCL_Gate(UTL::PinML mypins, bool Gate)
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

