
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
/// \file     vis72_brd_PCL_DAC_Level_chk.cpp
/// \brief    This checker test the following functionality
///        1. The VPROT levels are tested with the PCL disabled (EN=0) the levels are
///           forced by the DPS to trigger the comparator. The status of this comparator
///           can be verified by reading back the PCL-Alarm registers (PCL_ALARM_1 and PCL_ALARM_2)
///        2. The force current values are tested by forcing the voltage by the DPS and measure
///           that current with the DPS ADC in MI mode. This measurement is done for Q2,Q4_LO and
///           Q4_HI mode.
/////////////////////////////////////////////////////////////////////////////////////

#include <iostream>
#include "vis72_brd_PCL_DAC_Level_chk.h"

using namespace LTXC;
using namespace LTXC::DCVAPI;
using namespace LTXC::PHX_VIS72::SEG1::HAWK;

/**
 * RunTask is the "meat" of the vis72 diagnostic task.  This is where measurements are made,
 * and results are datalogged.
 *
 * @return single PASS/FAIL result of the task
 */
LTXC::DCVAPI::DiagStatus vis72_brd_PCL_DAC_Level_chk::RunTask()
{
    bool dlogPassed(true);
    bool retrieveXmlParams( true );
    double Open_Voltage, Force_Resolution;
    float Resolution;
    IntM1D measResult;
    IntM1D PCL_Status, FPGA_Status;
    int Sim_Result;
    int AlarmCode, Normal_Status;
    int Range = 0;
    UTL::PinML mypins = UTL_VOID;
    std::ostringstream Str_Value;
    
    char SlotName[30];
    UTL::PinML allpins = UTL_VOID;
    int PrevSlotNo,SlotNo;
    
    /* Parameters which are retrieved from the XML file */
    int     XMLPARAM_tnStart;
    int     XMLPARAM_tnEnd;
    int     XMLPARAM_nrErrorLogs;

    retrieveXmlParams &= DiagSupportAPI::GetCharParameter("TN_START",XMLPARAM_tnStart );
    retrieveXmlParams &= DiagSupportAPI::GetCharParameter("TN_END",XMLPARAM_tnEnd );
    retrieveXmlParams &= DiagSupportAPI::GetCharParameter("TN_MAX_ERRORS",XMLPARAM_nrErrorLogs );

    DLOG::DLogTestTitle("PCL DAC Level Checker", XMLPARAM_tnStart, XMLPARAM_tnEnd);
    
    double accuracyLimit;
    double specLo,specHi;
    retrieveXmlParams &= DiagSupportAPI::GetTaskLimits("TN_ACCURACY" ,  accuracyLimit, specLo, specHi, 0.15, 0.0, 0.0 );
    if( false == retrieveXmlParams )
    {
        DCVSelectMode( SELECT_PARALLEL );
        DCVSelectFirstPins( mypins );
        DLOG::DLogFailMessage( (*UTL_GetInternalPinML(mypins).Begin()).GetBoardSlot(), 0, 0, "Error while retrieving parameters from XML", "");
        return DCVAPI::DIAGSTATUS_FAIL;
    }

    int testId=0;

    DCVSelectMode(SELECT_PER_PCL);
    DCVSelectFirstPins(mypins);

    //************************************************************************************************
    //Keep the DPS in Idle situation so we can measure the open voltage level of the PCL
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
    
    //Power Up the AD5560
    VI_DIAGS().RegWrite(mypins,AD5560_SYS_CTRL, AD5560_SYS_CTRL_PD_WE | AD5560_SYS_CTRL_PD);
   
    VI_DIAGS().RegWrite(mypins,AD5560_FIN_DAC_X1, 0x1C70);          //Force 0V

    Force_Resolution = (22.5/65536);
    
    //Set the Current Range to 25mA
    VI_DIAGS().RegWrite(mypins,AD5560_DPS_REG1, AD5560_DPS_REG1_I_WE | (4<<AD5560_DPS_REG1_I_OFFSET));
    //Disable the Clamps
    VI_DIAGS().RegWrite(mypins,AD5560_DPS_REG1, AD5560_DPS_REG1_CLEN_WE);
    
    //Wait switch to be closed
    LTXC::Cosmos::MicroSecDelay::wait(1000); //stable wait, but could be optimized
    
    //Disable the AD5560 Chip
    VI_DIAGS().RegWrite(mypins,AD5560_DPS_REG1, AD5560_DPS_REG1_SW_INH_WE);

    VI_DIAGS().RegWrite(mypins,DDR_CAPTURE_POINTER, 0x00000000);
    
    VI.SetTimeout(0.02);
    if (VI.Wait(mypins).AnyEqual(true))
    {
        utl_IPinMLIter pinIter(UTL_GetInternalPinML(mypins).Begin());
        DLOG::DLogFailMessage( (*pinIter).GetBoardSlot(), (*pinIter).GetBoardChannel(), 0, "A timeout occured" , "");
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

    VI_DIAGS().RegWrite(mypins,PCL_SET_CURRENT, 0x000333);        //12.5mA
    
    VI.SetTimeout(0.02);
    if (VI.Wait(mypins).AnyEqual(true))
    {
        utl_IPinMLIter pinIter(UTL_GetInternalPinML(mypins).Begin());
        DLOG::DLogFailMessage( (*pinIter).GetBoardSlot(), (*pinIter).GetBoardChannel(), 0, "A timeout occured" , "");
    }
    
    //************************************************************************************************
    //Connect the 10k Resistor on the CalBus.
    //************************************************************************************************
    DCVSelectMode(SELECT_PER_PCL);
    DCVSelectFirstPins(mypins);             //Only do the First pin
    
    //Connect the 10 10 All Cal Busses 
    SetCalibrationRelay(
            mypins,
            (VIS72::VI::VIS72_CALIBRATION_RELAYS)
            (
                VIS72::VI::REL_CON_GRP1_SNS |
                VIS72::VI::REL_CON_GRP2_SNS |
                VIS72::VI::REL_CON_GRP3_SNS |
                VIS72::VI::REL_CON_RES_10_KOHM 
            ),
            true );
    
    //************************************************************************************************
    
    for (int Condition=0; Condition<3; Condition++)
    {  
        DCVSelectMode(SELECT_PARALLEL);
        DCVSelectFirstPins(mypins);             //Only do the First pin
        
        FloatM1D measOpenVoltage(mypins.GetNumPins(),0);    
        
        DCVSelectMode(SELECT_SERIAL);
        while(DCVSelectNextPins(mypins))
        {
            Str_Value.str("");
            VI_DIAGS().RegWrite(mypins,AD5560_FIN_DAC_X1, 0x1C70);          //Force 0V

            double limLo,limHi;

            switch(Condition)
            {
                case 0: //Set PCL is Q2 mode set the current of the PCL on 100mA and the PCL_DUT_LVL on 250mV and measure with the 
                        //DPS the DUT voltage the PCL pulls the current out of the Calbus (10k to GND).
                        Str_Value << "Q2 Open Sense Level";
                        Range = 1;
                        //Open_Voltage = 0.250;
                        DiagSupportAPI::GetTaskLimits("Q2 Open Sense Level" ,  Open_Voltage, limLo, limHi, 0.250, 0.0, 0.0 );
                        VI_DIAGS().RegWrite(mypins, PCL_SET_CURRENT, 0x003330); //100mA
                        VI_DIAGS().RegWrite(mypins, PCL_SET_LEVEL, 0x2B57);     //0.250V 
                        break;
                case 1: //Set PCL is Q4 Low mode set the current of the PCL on 100mA and the PCL_DUT_LVL on -250mV and measure with the 
                        //DPS the DUT voltage the PCL pulls the current out of the Calbus (10k to GND).
                        Str_Value << "Q4 Open Sense Level";
                        Range = 2;
                        //Open_Voltage = -0.250;
                        DiagSupportAPI::GetTaskLimits("Q4 Open Sense Level" ,  Open_Voltage, limLo, limHi, -0.250, 0.0, 0.0 );
                        VI_DIAGS().RegWrite(mypins, PCL_SET_CURRENT, 0x003330); //100mA
                        VI_DIAGS().RegWrite(mypins, PCL_SET_LEVEL, 0x24D5);     //-0.250V 
                        break;
                case 2: //Set PCL is Q4 High mode set the current of the PCL on 100mA and the PCL_DUT_LVL on -250mV and measure with the 
                        //DPS the DUT voltage the PCL pulls the current out of the Calbus (10k to GND).
                        Str_Value << "Q4 High Open Sense Level";
                        Range = 3;
                        //Open_Voltage = -0.250;
                        DiagSupportAPI::GetTaskLimits("Q4 High Open Sense Level" ,  Open_Voltage, limLo, limHi, -0.250, 0.0, 0.0 );
                        VI_DIAGS().RegWrite(mypins, PCL_SET_CURRENT, 0x003330); //100mA
                        VI_DIAGS().RegWrite(mypins, PCL_SET_LEVEL, 0x24D5);     //-0.250V 
                        break;
            } 
         
            //Connect LoopBack Relay to the Calbus
            VI_DIAGS().RegWrite(mypins,SWITCH_CONTROL, SWITCH_CONTROL_CAL_MOS_WE | SWITCH_CONTROL_CAL_MOS |
                                                       SWITCH_CONTROL_CON_PVM_WE | SWITCH_CONTROL_CON_PVM);            
            //Open DGS Relay
            VI_DIAGS().RegWrite(mypins,AD5560_DPS_REG2, AD5560_DPS_REG2_GPO_WE);
            //Open internal 10k
            VI_DIAGS().RegWrite(mypins,AD5560_DPS_REG2, AD5560_DPS_REG2_INT10K_WE);
            
            LTXC::Cosmos::MicroSecDelay::wait(1000); // wait for 1ms to close relay
            //***********************************************************************
            //Set PCL Mode
            PCL_Set_Mode(mypins, Range);
            //Connect Force Lines
            PCL_Connect(mypins, true);
            //Gate the PCL
            PCL_Gate(mypins, true);
            //***********************************************************************            
            
            //Wait until voltage is settled
            LTXC::Cosmos::MicroSecDelay::wait(2000); //stable wait, but could be optimized
                        
            PCL_Status = VI_DIAGS().RegRead(mypins, PCL_STATUS);
            for (int ptr1=0; ptr1<mypins.GetNumPins(); ptr1++)
            {                                
                if ((PCL_Status[SITE_1][ptr1] & 0x1F) != 0x00) 
                {
                    std::cout << "Pin " << mypins[ptr1].GetName().operator const char*() << " has alarm code "<< std::hex << PCL_Status[SITE_1][ptr1] << std::endl;
                
                    FPGA_Status = VI_DIAGS().RegRead(mypins, FPGA_STATUS);
                    if ((FPGA_Status[SITE_1][0] & 0x80) == 0x80) 
                    {
                        std::cout << "Global Status " << mypins[0].GetName().operator const char*() << " has status "<< std::hex << FPGA_Status[SITE_1][0] << std::endl;                
                    }
                }               
            } 
             
            VI_DIAGS().RegWrite(mypins,AD5560_SYS_CTRL, (AD5560_SYS_CTRL_GAIN_WE | (0 << AD5560_SYS_CTRL_GAIN_OFFSET)));
            VI_DIAGS().RegWrite(mypins,DPS_SETTLING_DELAY, DPS_SETTLING_DELAY_RANGE_WE  | (0x1 << DPS_SETTLING_DELAY_RANGE_OFFSET));
            
            Resolution=(20.0/0x1000000);

            //Start the ADC Measurement
            VI_DIAGS().RegWrite(mypins,START_MEASUREMENT, START_MEASUREMENT_DPS_WE | START_MEASUREMENT_DPS);

            //Wait until DPS Ready
            VI.SetTimeout(0.02);
            if (VI.Wait(mypins).AnyEqual(true))
            {
                utl_IPinMLIter pinIter(UTL_GetInternalPinML(mypins).Begin());
                DLOG::DLogFailMessage( (*pinIter).GetBoardSlot(), (*pinIter).GetBoardChannel(), 0, "A timeout occured" , "");
            }

            Sim_Result = (int)(Open_Voltage/Resolution);
            measResult = VI_DIAGS().RegRead(mypins, MEASURED_VALUE,Sim_Result);

            //Sign extend
            if (measResult[SITE_1][0] & 0x800000) measResult[SITE_1][0]=measResult[SITE_1][0] | 0xFF000000;
            else measResult[SITE_1][0]=measResult[SITE_1][0] & 0x00FFFFFF;
            measOpenVoltage[SITE_1][GetPinMLIndex(mypins[0])] = measResult[SITE_1][0] * Resolution;
            
            //***********************************************************************
            //UnGate the PCL
            PCL_Gate(mypins, false);
            //Disconnect Force Lines
            PCL_Connect(mypins, false);
            //Clear PCL Mode
            PCL_Set_Mode(mypins, 0);
            //***********************************************************************
            
            //Disconnect LoopBack Relay to the Calbus
            VI_DIAGS().RegWrite(mypins,SWITCH_CONTROL, SWITCH_CONTROL_CAL_MOS_WE |
                                                       SWITCH_CONTROL_CON_PVM_WE);
            LTXC::Cosmos::MicroSecDelay::wait(1000); //stable wait, but could be optimized
        }
        
        DCVSelectMode(SELECT_PARALLEL);
        DCVSelectFirstPins(mypins);             //Only do the First pin
        
        dlogPassed &= logMultiPinsResult(
                                    mypins,
                                    testId,
                                    measOpenVoltage,                      //Measured Voltage
                                    Open_Voltage,                         //Expected Open Voltage
                                    ( accuracyLimit ),
                                    DLOG::DLOG_SCALE_NONE,
                                    DLOG::DLOG_UNIT_VOLT,
                                    Str_Value);
        testId = testId + 1;

        //Sink 0mA with the PCL
        VI_DIAGS().RegWrite(mypins,PCL_SET_CURRENT, 0x00000000);        //0mA
        VI_DIAGS().RegWrite(mypins,AD5560_FIN_DAC_X1, (2.5/Force_Resolution));          //Force Voltage 0V
    } 
    
    //Disable the AD5560 Chip
    VI_DIAGS().RegWrite(mypins,AD5560_DPS_REG1, AD5560_DPS_REG1_SW_INH_WE);    
    
    //Disconnect the 10 All Cal Busses 
    SetCalibrationRelay(
                mypins,
                (VIS72::VI::VIS72_CALIBRATION_RELAYS)
                (
                    VIS72::VI::REL_CON_GRP1_SNS |
                    VIS72::VI::REL_CON_GRP2_SNS |
                    VIS72::VI::REL_CON_GRP3_SNS |
                    VIS72::VI::REL_CON_RES_10_KOHM 
                ),
                false );

    // restore calibration values
    WriteDefaultCalToHardware();
    
    return (dlogPassed) ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}
void vis72_brd_PCL_DAC_Level_chk::PCL_Set_Mode(UTL::PinML mypins, int Mode)
{
    //Set PCL Mode
    VI_DIAGS().RegWrite(mypins,PCL_CONNECT, PCL_CONNECT_PCL_MODE_WE | (Mode << PCL_CONNECT_PCL_MODE_OFFSET));
    
    return;
}

void vis72_brd_PCL_DAC_Level_chk::PCL_Connect(UTL::PinML mypins, bool Connect)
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

void vis72_brd_PCL_DAC_Level_chk::PCL_Gate(UTL::PinML mypins, bool Gate)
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
