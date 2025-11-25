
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
/// \file     vis72_brd_Power_Overload_chk.cpp
/// \brief    These tests verify if the Firmware protects the hardware 
///           against power overload conditions.
///
///
/////////////////////////////////////////////////////////////////////////////////////

#include <iostream>
#include "vis72_brd_Power_Overload_chk.h"

using namespace LTXC;
using namespace LTXC::DCVAPI;
using namespace LTXC::PHX_VIS72::SEG1::HAWK;


/**
 * RunTask is the "meat" of the vis72 diagnostic task.  This is where measurements are made,
 * and results are datalogged.
 *
 * @return single PASS/FAIL result of the task
 */
LTXC::DCVAPI::DiagStatus vis72_brd_Power_Overload_chk::RunTask()
{
    bool dlogPassed(true);
    bool retrieveXmlParams( true );
    UTL::PinML mypins = UTL_VOID;
    UTL::PinML allpins = UTL_VOID;
    UTL::PinML Slavepins = UTL_VOID;
    IntM1D measResult,Single_Data;
    int ptr,Total_Power,Power_Blk0,Power_Blk1;
    bool PWR_Alarm;
    //std::ostringstream cmd;

    /* Parameters which are retrieved from the XML file */
    int     XMLPARAM_tnStart;
    int     XMLPARAM_tnEnd;
    int     XMLPARAM_nrErrorLogs;

    retrieveXmlParams &= DiagSupportAPI::GetCharParameter("TN_START",XMLPARAM_tnStart );
    retrieveXmlParams &= DiagSupportAPI::GetCharParameter("TN_END",XMLPARAM_tnEnd );
    retrieveXmlParams &= DiagSupportAPI::GetCharParameter("TN_MAX_ERRORS",XMLPARAM_nrErrorLogs );

    DLOG::DLogTestTitle("Power Overload Checker",  XMLPARAM_tnStart, XMLPARAM_tnEnd);
   
    DCVSelectMode(SELECT_PARALLEL);
    DCVSelectFirstPins( mypins );

    if( false == retrieveXmlParams )
    {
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
    while(DCVSelectNextPins(mypins))
    {   
        //Reset AD5560
        VI_DIAGS().RegWrite(mypins, RESET_AD5560, RESET_AD5560_RESET_WE | RESET_AD5560_RESET);

        //Wait until Reset is Done
        VI.Wait(mypins);      

        //Power Down the AD5560
        VI_DIAGS().RegWrite(mypins,AD5560_SYS_CTRL, AD5560_SYS_CTRL_PD_WE);

        //Wait until Reset is Done
        VI.SetTimeout(0.02);
        if (VI.Wait(mypins).AnyEqual(true))
        {
            utl_IPinMLIter pinIter(UTL_GetInternalPinML(mypins).Begin());
            DLOG::DLogFailMessage( (*pinIter).GetBoardSlot(), (*pinIter).GetBoardChannel(), 0, "A timeout occured" , "");
        }

         //Connect the internal 10k sense connection to avoid Kelvin Alarms
         VI_DIAGS().RegWrite(mypins,AD5560_DPS_REG2, AD5560_DPS_REG2_INT10K_WE | AD5560_DPS_REG2_INT10K);

         //Connect DGS AD5560 to GND and disconnect the rest
         VI_DIAGS().RegWrite(mypins,AD5560_DPS_REG2, AD5560_DPS_REG2_GPO_WE | AD5560_DPS_REG2_GPO);             

    }  
    
    ///////////////first determine number of slots/////////////////////////////
    DCVSelectMode( SELECT_PARALLEL_PER_BOARD );
    int number_of_slots = 0;
    
    while( DCVSelectNextPins( mypins ))
    {
        number_of_slots++;
    }
    
    ////////now fill the perBoardArray with the PinMLs/////////////////////////
    DCVSelectMode( SELECT_PARALLEL_PER_BOARD );
    DCVSelectFirstPins( mypins );
    UTL::ArrayOfPinML perBoardPins( number_of_slots );
    for( int i = 0; i < number_of_slots; i++ )
    {
        perBoardPins[ i ] = mypins;
        DCVSelectNextPins( mypins );
    }
    ////////now fill the perSegbusPerBoard Array with the PinMLs//////////////
    DCVSelectMode( SELECT_PER_SEGBUS_PER_BOARD );
    DCVSelectFirstPins( mypins );
    UTL::ArrayOfPinML segBusPerBoardPins( number_of_slots );
    for( int i = 0; i < number_of_slots; ++i )
    {
        segBusPerBoardPins[ i ] = mypins;
        DCVSelectNextPins( mypins );
    }
    
    //now run trough all the boardpins sequential
    for( int i = 0; i < number_of_slots; ++i )
    {
        UTL::PinML myParallelPerBoardPins = perBoardPins[i];
        UTL::PinML myPerSegBusPerBoardPins = segBusPerBoardPins[i];
        ////////////////PER SEGBUS////////////////////////////////////////////
        for (ptr=0; ptr<myPerSegBusPerBoardPins.GetNumPins(); ptr++)
        {
            Check_Register_Value(myPerSegBusPerBoardPins[ptr],PWR_BLK0,0,measPassFail,numberOfFailsToLog);
            Check_Register_Value(myPerSegBusPerBoardPins[ptr],PWR_BLK1,0,measPassFail,numberOfFailsToLog);
            Check_Register_Value(myPerSegBusPerBoardPins[ptr],PWR_BLK2,0,measPassFail,numberOfFailsToLog);
            Check_Register_Value(myPerSegBusPerBoardPins[ptr],PWR_BLK3,0,measPassFail,numberOfFailsToLog);
            Check_Register_Value(myPerSegBusPerBoardPins[ptr],PWR_BLK4,0,measPassFail,numberOfFailsToLog);
            Check_Register_Value(myPerSegBusPerBoardPins[ptr],PWR_CUR_FPGA,0,measPassFail,numberOfFailsToLog);
            Check_Register_Value(myPerSegBusPerBoardPins[ptr],PWR_OTHER_FPGA,0,measPassFail,numberOfFailsToLog); 
            Check_Register_Value(myPerSegBusPerBoardPins[ptr],TOTAL_CALCULATED_POWER,652,measPassFail,numberOfFailsToLog);
            Check_Register_Value(myPerSegBusPerBoardPins[ptr],PWR_LIMIT,2400,measPassFail,numberOfFailsToLog);
            Check_Overload_Alarm_Flags(myPerSegBusPerBoardPins[ptr],false,measPassFail,numberOfFailsToLog);
        }

        /////////// PER BOARD /////////////////////////////////////////////////
        //Power Up the AD5560
        VI_DIAGS().RegWrite(myParallelPerBoardPins,AD5560_SYS_CTRL, AD5560_SYS_CTRL_PD_WE | AD5560_SYS_CTRL_PD);
        LTXC::Cosmos::MicroSecDelay::wait(2500000); //stable wait, but could be optimized

        //Total_Power = (DCVTaskPins().GetNumPins() * 75)/10 + 652;
        int Idle_Power = (myParallelPerBoardPins.GetNumPins() * 75)/10 + 652;  
        //Commented out for Debug Only
        //cmd.str("");
        //cmd << "Idle Power:" << Idle_Power;
        //DLOG::DLogTestMessage( 1, cmd.str().c_str() );

        ////////////////// PER SEGBUS //////////////////////////////////////////
        for (ptr=0; ptr<myPerSegBusPerBoardPins.GetNumPins(); ptr++)
        {
            Check_Register_Value(myPerSegBusPerBoardPins[ptr],TOTAL_CALCULATED_POWER,Idle_Power,measPassFail,numberOfFailsToLog);
            Check_Register_Value(myPerSegBusPerBoardPins[ptr],PWR_LIMIT,2400,measPassFail,numberOfFailsToLog);
            Check_Overload_Alarm_Flags(myPerSegBusPerBoardPins[ptr],false,measPassFail,numberOfFailsToLog);
        }

        //////////////////////// PER BOARD ///////////////////////////////////////
        //Connect the internal 10k sense connection
        VI_DIAGS().RegWrite(myParallelPerBoardPins,AD5560_DPS_REG2, AD5560_DPS_REG2_INT10K_WE | AD5560_DPS_REG2_INT10K);

        //Change the Current range to 5uA
        VI_DIAGS().RegWrite(myParallelPerBoardPins,AD5560_DPS_REG1, AD5560_DPS_REG1_I_WE | (0x0 << AD5560_DPS_REG1_I_OFFSET));

        /////////////////// PER SEGBUS ////////////////////////////////////////
        //The Power Calculation is not changed because the AD5560 is not enabled
        for (ptr=0; ptr<myPerSegBusPerBoardPins.GetNumPins(); ptr++)
        {
            Check_Register_Value(myPerSegBusPerBoardPins[ptr],TOTAL_CALCULATED_POWER,Idle_Power,measPassFail,numberOfFailsToLog);
            Check_Register_Value(myPerSegBusPerBoardPins[ptr],PWR_LIMIT,2400,measPassFail,numberOfFailsToLog);
            Check_Overload_Alarm_Flags(myPerSegBusPerBoardPins[ptr],false,measPassFail,numberOfFailsToLog);
        }

        //////////////////////// PER BOARD ////////////////////////////////////
        //Enable the Clamps
        VI_DIAGS().RegWrite(myParallelPerBoardPins,AD5560_DPS_REG1, AD5560_DPS_REG1_CLEN_WE | AD5560_DPS_REG1_CLEN);
        //Connect DGS AD5560 to GND and disconnect the rest
        VI_DIAGS().RegWrite(myParallelPerBoardPins,AD5560_DPS_REG2, AD5560_DPS_REG2_GPO_WE | AD5560_DPS_REG2_GPO);

        VI_DIAGS().RegWrite(myParallelPerBoardPins,AD5560_CLL_DAC_X1, 0x1BFF);      //ICLL = maximum of the Current Range
        VI_DIAGS().RegWrite(myParallelPerBoardPins,AD5560_CLH_DAC_X1, 0xE400);      //ICLH = maximum of the Current Range

        //Wait switch to be closed
        LTXC::Cosmos::MicroSecDelay::wait(1000); //stable wait, but could be optimized

        ///////////////// PER SEGBUS //////////////////////////////////////////
        //The Power Calculation is not changed because the AD5560 is not enabled
        for (ptr=0; ptr<myPerSegBusPerBoardPins.GetNumPins(); ptr++)
        {
            Check_Register_Value(myPerSegBusPerBoardPins[ptr],TOTAL_CALCULATED_POWER,Idle_Power,measPassFail,numberOfFailsToLog);
            Check_Register_Value(myPerSegBusPerBoardPins[ptr],PWR_LIMIT,2400,measPassFail,numberOfFailsToLog);
            Check_Overload_Alarm_Flags(myPerSegBusPerBoardPins[ptr],false,measPassFail,numberOfFailsToLog);
        }

        ////////////////////// PER BOARD ////////////////////////////////////////
        //Enable the AD5560 Chip
        VI_DIAGS().RegWrite(myParallelPerBoardPins,AD5560_DPS_REG1, AD5560_DPS_REG1_SW_INH_WE | AD5560_DPS_REG1_SW_INH);


        //cmd.str("");
        for (int Current_Range=0; Current_Range<4; Current_Range++) 
        {
            //Commented out for Debug Only
            //switch(Current_Range)
            //{
            //    case 0: cmd << "Total_Power 5 uA:   " << (float)Idle_Power/10 << "W" << std::endl;                    
            //            break;
            //    case 1: cmd << "Total_Power 25 uA:  " << (float)Idle_Power/10 << "W" << std::endl;
            //            break;
            //    case 2: cmd << "Total_Power 250 uA:  " << (float)Idle_Power/10 << "W" << std::endl;
            //            break;
            //    case 3: cmd << "Total_Power 2.5 mA:  " << (float)Idle_Power/10 << "W" << std::endl;
            //            break;
            //}
            //DLOG::DLogTestMessage( 1, cmd.str().c_str() );

            ////////////////////////// PER BOARD ///////////////////////////////
            //Change the Current range to 5uA
            VI_DIAGS().RegWrite(myParallelPerBoardPins,AD5560_DPS_REG1, AD5560_DPS_REG1_I_WE | (Current_Range << AD5560_DPS_REG1_I_OFFSET));

            //Wait until Range Change is Done
            VI.SetTimeout(0.02);
            if (VI.Wait(myParallelPerBoardPins).AnyEqual(true))
            {
                utl_IPinMLIter pinIter(UTL_GetInternalPinML(myParallelPerBoardPins).Begin());
                DLOG::DLogFailMessage( (*pinIter).GetBoardSlot(), (*pinIter).GetBoardChannel(), 0, "A timeout occured" , "");
            }

            ////////////////////// PER SEGBUS //////////////////////////////////
            //The Power Calculation is not changed because the AD5560 is not enabled
            for (ptr=0; ptr<myPerSegBusPerBoardPins.GetNumPins(); ptr++)
            {
                Check_Register_Value(myPerSegBusPerBoardPins[ptr],TOTAL_CALCULATED_POWER,Idle_Power,measPassFail,numberOfFailsToLog);
                Check_Register_Value(myPerSegBusPerBoardPins[ptr],PWR_LIMIT,2400,measPassFail,numberOfFailsToLog);
                Check_Overload_Alarm_Flags(myPerSegBusPerBoardPins[ptr],false,measPassFail,numberOfFailsToLog);
            }
        }

        ////////////////////////// PER BOARD /////////////////////////////////
        //Change the Current range to 25mA
        VI_DIAGS().RegWrite(myParallelPerBoardPins,AD5560_DPS_REG1, AD5560_DPS_REG1_I_WE | (4 << AD5560_DPS_REG1_I_OFFSET));

        //Wait switch to be closed
        LTXC::Cosmos::MicroSecDelay::wait(1000); //stable wait, but could be optimized

        //Power is Number_Of_Pins * Current_Limit * Supply_Voltage * Resolution(0.1W))
        Total_Power = Idle_Power + (int)(myParallelPerBoardPins.GetNumPins() * 0.025 * 24 * 10);
        
        //Commented out for Debug Only
        //cmd.str("");
        //cmd << "Total_Power 25 mA:   " << (float)Total_Power/10 << "W";
        //DLOG::DLogTestMessage( 1, cmd.str().c_str() );

        //////////////////////////////// PER SEGBUS /////////////////////////////
        for (ptr=0; ptr<myPerSegBusPerBoardPins.GetNumPins(); ptr++)
        {
            //Check_Register_Value(mypins[ptr],PWR_BLK0,108,measPassFail,numberOfFailsToLog);
            Check_Register_Value(myPerSegBusPerBoardPins[ptr],TOTAL_CALCULATED_POWER,Total_Power,measPassFail,numberOfFailsToLog);
            Check_Register_Value(myPerSegBusPerBoardPins[ptr],PWR_LIMIT,2400,measPassFail,numberOfFailsToLog);
            Check_Overload_Alarm_Flags(myPerSegBusPerBoardPins[ptr], false,measPassFail,numberOfFailsToLog);
        }

        /////////////////////////////// PER BOARD //////////////////////////////
        //Change the Current range to 500mA
        VI_DIAGS().RegWrite(myParallelPerBoardPins,AD5560_DPS_REG1, AD5560_DPS_REG1_I_WE | (5 << AD5560_DPS_REG1_I_OFFSET));

        //Wait until Range Change is Done
        VI.SetTimeout(0.02);
        if (VI.Wait(mypins).AnyEqual(true))
        {
            utl_IPinMLIter pinIter(UTL_GetInternalPinML(mypins).Begin());
            DLOG::DLogFailMessage( (*pinIter).GetBoardSlot(), (*pinIter).GetBoardChannel(), 0, "A timeout occured" , "");
        }

        //Power is Number_Of_Pins * Current_Limit * Supply_Voltage * Resolution(0.1W))
        Idle_Power = (myParallelPerBoardPins.GetNumPins() * 95)/10 + 652; //The Idle power is increased with 0.2W/Channel 
                                                          //because of higher current ranges
        Total_Power = Idle_Power + (int)(myParallelPerBoardPins.GetNumPins() * 0.5 * 9.6 * 10);        
        if (Total_Power > 2400)
        {   
            //If the power of one FPGA is already > Power_Limit the second FPGA is blocked
            //So the result of the next compare can be depending on the adding of both FPGA's
            Single_Data = VI_DIAGS().RegRead(myParallelPerBoardPins[0], PWR_CUR_FPGA, 0);       
            Total_Power = Single_Data[SITE_1][0];
            Single_Data = VI_DIAGS().RegRead(myParallelPerBoardPins[0], PWR_OTHER_FPGA, 0);   
            Total_Power = Total_Power + Single_Data[SITE_1][0] + 652;
        }
        //Commented out for Debug Only
        //cmd.str("");
        //cmd << "Total_Power 500 mA:   " << (float)Total_Power/10 << "W";
        //DLOG::DLogTestMessage( 1, cmd.str().c_str() );

        /////////////////////// PER SEGBUS //////////////////////////////////////
        for (ptr=0; ptr<myPerSegBusPerBoardPins.GetNumPins(); ptr++)
        {
            Check_Register_Value(myPerSegBusPerBoardPins[ptr],TOTAL_CALCULATED_POWER,Total_Power,measPassFail,numberOfFailsToLog);
            Check_Register_Value(myPerSegBusPerBoardPins[ptr],PWR_LIMIT,2400,measPassFail,numberOfFailsToLog);
            if (Total_Power > 2400) PWR_Alarm=true;
            else PWR_Alarm=false;
            Check_Overload_Alarm_Flags(myPerSegBusPerBoardPins[ptr],PWR_Alarm,measPassFail,numberOfFailsToLog);        
        }

        //////////////////////// PER BOARD ///////////////////////////////////////
        if (PWR_Alarm)
        {
            Check_Register_Value(myParallelPerBoardPins[0],FPGA_STATUS,0x420,measPassFail,numberOfFailsToLog);
            //Disable all DPS's
            VI_DIAGS().RegWrite(myParallelPerBoardPins,AD5560_DPS_REG1, AD5560_DPS_REG1_SW_INH_WE);
            Check_Register_Value(myParallelPerBoardPins[0],FPGA_STATUS,0x400,measPassFail,numberOfFailsToLog);
            //Clear Latched Alarm
            VI_DIAGS().RegWrite(myParallelPerBoardPins,FPGA_STATUS, 0x04000000);
            Check_Register_Value(myParallelPerBoardPins[0],FPGA_STATUS,0x0,measPassFail,numberOfFailsToLog);
        }

        //Change the Current range to 1000mA
        VI_DIAGS().RegWrite(myParallelPerBoardPins,AD5560_DPS_REG1, AD5560_DPS_REG1_I_WE | (6 << AD5560_DPS_REG1_I_OFFSET));
        //Enable the AD5560 Chip
        VI_DIAGS().RegWrite(myParallelPerBoardPins,AD5560_DPS_REG1, AD5560_DPS_REG1_SW_INH_WE | AD5560_DPS_REG1_SW_INH);

        //Wait until Range Change is Done
        VI.SetTimeout(0.02);
        if (VI.Wait(mypins).AnyEqual(true))
        {
            utl_IPinMLIter pinIter(UTL_GetInternalPinML(mypins).Begin());
            DLOG::DLogFailMessage( (*pinIter).GetBoardSlot(), (*pinIter).GetBoardChannel(), 0, "A timeout occured" , "");
        }

        //Power is Number_Of_Pins * Current_Limit * Supply_Voltage * Resolution(0.1W))
        Total_Power = Idle_Power + (int)(myParallelPerBoardPins.GetNumPins() * 1.0 * 6.3 * 10);    
        if (Total_Power > 2400)
        {   
            //If the power of one FPGA is already > Power_Limit the second FPGA is blocked
            //So the result of the next compare can be depending on the adding of both FPGA's
            Single_Data = VI_DIAGS().RegRead(myParallelPerBoardPins[0], PWR_CUR_FPGA, 0);       
            Total_Power = Single_Data[SITE_1][0];
            Single_Data = VI_DIAGS().RegRead(myParallelPerBoardPins[0], PWR_OTHER_FPGA, 0);   
            Total_Power = Total_Power + Single_Data[SITE_1][0] + 652;
        }
        //Commented out for Debug Only
        //cmd.str("");
        //cmd << "Total_Power 1000 mA:  " << (float)Total_Power/10 << "W";
        //DLOG::DLogTestMessage(1,cmd.str().c_str());

        /////////////////////// PER SEGBUS /////////////////////////////////////
        for (ptr=0; ptr<myPerSegBusPerBoardPins.GetNumPins(); ptr++)
        {
            Check_Register_Value(myPerSegBusPerBoardPins[ptr],TOTAL_CALCULATED_POWER,Total_Power,measPassFail,numberOfFailsToLog);
            Check_Register_Value(myPerSegBusPerBoardPins[ptr],PWR_LIMIT,2400,measPassFail,numberOfFailsToLog);
            if (Total_Power > 2400) PWR_Alarm=true;
            else PWR_Alarm=false; 
            Check_Overload_Alarm_Flags(myPerSegBusPerBoardPins[ptr],PWR_Alarm,measPassFail,numberOfFailsToLog);        
        }

        ///////////////////////// PER BOARD ////////////////////////////////////

        if (PWR_Alarm)
        {
            Check_Register_Value(myParallelPerBoardPins[0],FPGA_STATUS,0x420,measPassFail,numberOfFailsToLog);
            //Disable all DPS's
            VI_DIAGS().RegWrite(myParallelPerBoardPins,AD5560_DPS_REG1, AD5560_DPS_REG1_SW_INH_WE);
            Check_Register_Value(myParallelPerBoardPins[0],FPGA_STATUS,0x400,measPassFail,numberOfFailsToLog);
            //Clear Latched Alarm
            VI_DIAGS().RegWrite(myParallelPerBoardPins,FPGA_STATUS, 0x04000000);
            Check_Register_Value(myParallelPerBoardPins[0],FPGA_STATUS,0x0,measPassFail,numberOfFailsToLog);
        }
        else
        {
            //Disable all DPS's
            VI_DIAGS().RegWrite(myParallelPerBoardPins,AD5560_DPS_REG1, AD5560_DPS_REG1_SW_INH_WE);
        }

        //Wait until Range Change is Done
        VI.SetTimeout(0.02);
        if (VI.Wait(mypins).AnyEqual(true))
        {
            utl_IPinMLIter pinIter(UTL_GetInternalPinML(mypins).Begin());
            DLOG::DLogFailMessage( (*pinIter).GetBoardSlot(), (*pinIter).GetBoardChannel(), 0, "A timeout occured" , "");
        }
        //Commented out for Debug Only
        //cmd.str("");
        //cmd << "Total_Power 1000 mA Inhibited: " << (float)Idle_Power/10 << "W";
        //DLOG::DLogTestMessage(1,cmd.str().c_str());

        ///////////////////////// PER SEGBUS ///////////////////////////////////
        for (ptr=0; ptr<myPerSegBusPerBoardPins.GetNumPins(); ptr++)
        {
            Check_Register_Value(myPerSegBusPerBoardPins[ptr],TOTAL_CALCULATED_POWER,Idle_Power,measPassFail,numberOfFailsToLog);
            Check_Register_Value(myPerSegBusPerBoardPins[ptr],PWR_LIMIT,2400,measPassFail,numberOfFailsToLog);
            if (Total_Power > 2400) PWR_Alarm=true;
            else PWR_Alarm=false;        
        }

        //************************************ Check GANG16 functional ************************************
        //Disconnect All pins of the current board
        VI_DIAGS().RegWrite(myParallelPerBoardPins,AD5560_DPS_REG1, AD5560_DPS_REG1_SW_INH_WE);
        
        UTL::PinML gang_pins;
        DCVSelectMode(SELECT_GANG_16);
        DCVSelectFirstPins(gang_pins);
        //now gang_pins contains all gang_16 pins of the board
        //now pick only the gang_16 pins of the board we are working on by 
        //using the intersect operation
        gang_pins *= myParallelPerBoardPins;
        
        //Commented out for Debug Only
        //cmd.str("");
        //cmd << "Gang16_Pins: " << gang_pins;
        //DLOG::DLogTestMessage(1, cmd.str().c_str() );

        //Set ICLL Current -100mA
        VI_DIAGS().RegWrite(gang_pins,AD5560_CLL_DAC_X1, 0x7602);
        //Set ICLH Current 100mA
        VI_DIAGS().RegWrite(gang_pins,AD5560_CLH_DAC_X1, 0x8A00);

        //Set MI_GAIN=20
        VI_DIAGS().RegWrite(gang_pins,AD5560_SYS_CTRL, AD5560_SYS_CTRL_GAIN_WE | (0x2 << AD5560_SYS_CTRL_GAIN_OFFSET));
        //Set Current Range to IR6
        VI_DIAGS().RegWrite(gang_pins,AD5560_DPS_REG1, AD5560_DPS_REG1_I_WE | (0x6 << AD5560_DPS_REG1_I_OFFSET));
        //Set Measure to ISENSE
        VI_DIAGS().RegWrite(gang_pins,AD5560_DPS_REG1, AD5560_DPS_REG1_ME_WE | (0x9 << AD5560_DPS_REG1_ME_OFFSET));

        //Connect Master
        VI_DIAGS().RegWrite(gang_pins,AD5560_DPS_REG1, AD5560_DPS_REG1_SW_INH_WE | AD5560_DPS_REG1_SW_INH);

        //Wait until Range Change is Done
        VI.SetTimeout(0.02);
        if (VI.Wait(mypins).AnyEqual(true))
        {
            utl_IPinMLIter pinIter(UTL_GetInternalPinML(mypins).Begin());
            DLOG::DLogFailMessage( (*pinIter).GetBoardSlot(), (*pinIter).GetBoardChannel(), 0, "A timeout occured" , "");
        }

        //Verify all Master registers
        int Pin_No=0;
        utl_IPinML ipins = UTL_GetInternalPinML(gang_pins);
        for (utl_IPinMLIter pinIter = ipins.Begin(); !pinIter.End(); ++pinIter, ++Pin_No)
        {
            Power_Blk0 = 82; //Idle + 0.6W
            Power_Blk1 = 76;
            int chan = (*pinIter).GetBoardChannel();

            //Commented out for Debug Only
            //cmd.str("");
            //cmd << "PinNo:" << chan << "Index: " << (chan / 24);
            //DLOG::DLogTestMessage(1, cmd.str().c_str() );
      
            switch (chan / 24)  
            {
               case 0:
                        Check_Register_Value(gang_pins[Pin_No],PWR_BLK0,Power_Blk0,measPassFail,numberOfFailsToLog);
                        Check_Register_Value(gang_pins[Pin_No],PWR_BLK1,Power_Blk1,measPassFail,numberOfFailsToLog);
                        break;
               case 1:
                        Check_Register_Value(gang_pins[Pin_No],PWR_BLK3,Power_Blk0,measPassFail,numberOfFailsToLog);
                        Check_Register_Value(gang_pins[Pin_No],PWR_BLK4,Power_Blk1,measPassFail,numberOfFailsToLog);
                        break;
               case 2:
                        Check_Register_Value(gang_pins[Pin_No],PWR_BLK1,Power_Blk0,measPassFail,numberOfFailsToLog);
                        Check_Register_Value(gang_pins[Pin_No],PWR_BLK2,Power_Blk1,measPassFail,numberOfFailsToLog);
                        break;
            }
            Check_Register_Value(gang_pins[Pin_No],AD5560_SYS_CTRL,0x2200,measPassFail,numberOfFailsToLog);
            Check_Register_Value(gang_pins[Pin_No],AD5560_DPS_REG1,0xB130,measPassFail,numberOfFailsToLog);
            Check_Register_Value(gang_pins[Pin_No],AD5560_DPS_REG2,0x0980,measPassFail,numberOfFailsToLog);
            Check_Register_Value(gang_pins[Pin_No],AD5560_CLL_DAC_X1,0x7602,measPassFail,numberOfFailsToLog);
            Check_Register_Value(gang_pins[Pin_No],AD5560_CLH_DAC_X1,0x8A00,measPassFail,numberOfFailsToLog);
            Check_Register_Value(gang_pins[Pin_No],PCL_CONNECT,0x00,measPassFail,numberOfFailsToLog);
            Check_Register_Value(gang_pins[Pin_No],PCL_SET_CURRENT,0x00,measPassFail,numberOfFailsToLog);
            Check_Register_Value(gang_pins[Pin_No],PCL_ALARM,0x00,measPassFail,numberOfFailsToLog);
            
            //Commented out for Debug Only
            //cmd.str("");
            //cmd << "gang_pins " << gang_pins;
            //cmd << " pinName " << gang_pins[0].GetName();
            //cmd << " PinMLIndex gang_pins " << GetPinMLIndex(gang_pins[0]);
            //DLOG::DLogTestMessage( 1, cmd.str().c_str() );
            
            Slavepins = GetSlavePins(gang_pins[Pin_No], 16, false);
        
            //Commented out for Debug Only
            //cmd.str("");
            //cmd << "slave_pins " << Slavepins;
            //cmd << " pinName " << Slavepins[0].GetName();
            //cmd << " PinMLIndex slave_pins " << GetPinMLIndex(Slavepins[0]);
            //DLOG::DLogTestMessage(1,cmd.str().c_str() );
            
            utl_IPinML ipins = UTL_GetInternalPinML(Slavepins);
            ptr = 0;
            for (utl_IPinMLIter pinIter = ipins.Begin(); !pinIter.End(); ++pinIter, ++ptr)
            {
                //Commented out for Debug Only
                //cmd.str("");
                //cmd << "Slave_Pins: " << Slavepins[ptr] << "Connected";
                //DLOG::DLogTestMessage(1, cmd.str().c_str() );

                //Set MI_GAIN=20
                VI_DIAGS().RegWrite(Slavepins[ptr],AD5560_SYS_CTRL, AD5560_SYS_CTRL_GAIN_WE | (0x2 << AD5560_SYS_CTRL_GAIN_OFFSET));
                //Disable Current Clamps for the Slaves
                VI_DIAGS().RegWrite(Slavepins[ptr],AD5560_DPS_REG1, AD5560_DPS_REG1_I_WE | (0x6 << AD5560_DPS_REG1_I_OFFSET));
                //Set DPS to Slave FI mode
                VI_DIAGS().RegWrite(Slavepins[ptr],AD5560_DPS_REG2, AD5560_DPS_REG2_SLAVE_WE | (0x3 << AD5560_DPS_REG2_SLAVE_OFFSET));
                //Set Current Range to IR6
                VI_DIAGS().RegWrite(Slavepins[ptr],AD5560_DPS_REG1, AD5560_DPS_REG1_I_WE | (0x6 << AD5560_DPS_REG1_I_OFFSET));
                //Set Measure to ISENSE
                VI_DIAGS().RegWrite(Slavepins[ptr],AD5560_DPS_REG1, AD5560_DPS_REG1_ME_WE | (0x9 << AD5560_DPS_REG1_ME_OFFSET));

                //Connect the Slave
                VI_DIAGS().RegWrite(Slavepins[ptr],AD5560_DPS_REG1, AD5560_DPS_REG1_SW_INH_WE | AD5560_DPS_REG1_SW_INH);

                if (ptr < 7)
                {
                    Power_Blk0 = Power_Blk0 + 6; //Add 0.63W of the Slave 
                }    
                else
                {
                    Power_Blk1 = Power_Blk1 + 6; //Add 0.63W of the Slave 
                }

                //Wait until Range Change is Done
                VI.SetTimeout(0.02);
                if (VI.Wait(mypins).AnyEqual(true))
                {
                    utl_IPinMLIter pinIter(UTL_GetInternalPinML(mypins).Begin());
                    DLOG::DLogFailMessage( (*pinIter).GetBoardSlot(), (*pinIter).GetBoardChannel(), 0, "A timeout occured" , "");
                }

                int chan = (*pinIter).GetBoardChannel();
                switch (chan / 24)  
                {
                    case 0:
                            Check_Register_Value(Slavepins[ptr],PWR_BLK0,Power_Blk0,measPassFail,numberOfFailsToLog);
                            Check_Register_Value(Slavepins[ptr],PWR_BLK1,Power_Blk1,measPassFail,numberOfFailsToLog);
                            break;
                    case 1:
                            Check_Register_Value(Slavepins[ptr],PWR_BLK3,Power_Blk0,measPassFail,numberOfFailsToLog);
                            Check_Register_Value(Slavepins[ptr],PWR_BLK4,Power_Blk1,measPassFail,numberOfFailsToLog);
                            break;
                    case 2:
                            Check_Register_Value(Slavepins[ptr],PWR_BLK1,Power_Blk0,measPassFail,numberOfFailsToLog);
                            Check_Register_Value(Slavepins[ptr],PWR_BLK2,Power_Blk1,measPassFail,numberOfFailsToLog);
                            break;
                }

                Check_Register_Value(Slavepins[ptr],AD5560_SYS_CTRL,0x2200,measPassFail,numberOfFailsToLog);
                Check_Register_Value(Slavepins[ptr],AD5560_DPS_REG1,0xB130,measPassFail,numberOfFailsToLog);
                Check_Register_Value(Slavepins[ptr],AD5560_DPS_REG2,0x0F80,measPassFail,numberOfFailsToLog);
                Check_Register_Value(Slavepins[ptr],AD5560_CLL_DAC_X1,0x1BFF,measPassFail,numberOfFailsToLog);
                Check_Register_Value(Slavepins[ptr],AD5560_CLH_DAC_X1,0xE400,measPassFail,numberOfFailsToLog);
                Check_Register_Value(Slavepins[ptr],PCL_CONNECT,0x00,measPassFail,numberOfFailsToLog);
                Check_Register_Value(Slavepins[ptr],PCL_SET_CURRENT,0x00,measPassFail,numberOfFailsToLog);
                Check_Register_Value(Slavepins[ptr],PCL_ALARM,0x00,measPassFail,numberOfFailsToLog);
                //Check_Register_Value(Slavepins[ptr],FPGA_STATUS,0x00,measPassFail,numberOfFailsToLog);
            }   
        }
    } //end for( int i = 0; i < number_of_slots; ++i )
    //Disconnect All DPS's
    DCVSelectMode(SELECT_PARALLEL);
    DCVSelectFirstPins(mypins);    
    //Disconnect All
    VI_DIAGS().RegWrite(mypins,AD5560_DPS_REG1, AD5560_DPS_REG1_SW_INH_WE);
    //Clear Latched Alarm (if any)
    VI_DIAGS().RegWrite(mypins,FPGA_STATUS, 0x04000000);
     
    
    DCVSelectMode(SELECT_PER_SEGBUS);
    DCVSelectFirstPins(mypins);
    FloatM1D measPassFail_Log(mypins.GetNumPins(), 0);
    
    //The measPassFail_Log has one entry per SEGBUS. The measPassFail have PASS/FAIL values for
    //every channel. The last one must be merged in the first one.
    DCVSelectMode(SELECT_PER_SEGBUS);
    while(DCVSelectNextPins(mypins))
    {
        for (ptr=0; ptr<mypins.GetNumPins(); ptr++)
        {
            if (measPassFail[SITE_1][GetPinMLIndex(mypins[ptr])] > 0) measPassFail_Log[SITE_1][ptr] = 1.0;
        }
    }
    //************************************ End Check GANG16 functional ************************************
    
    DCVSelectMode(SELECT_PER_SEGBUS);
    DCVSelectFirstPins(mypins);
    
    dlogPassed &= logMultiPinsResult(
                                    mypins,
                                    testId,
                                    measPassFail_Log,
                                    0,
                                    0,
                                    DLOG::DLOG_SCALE_NONE,
                                    DLOG::DLOG_UNIT_NONE,
                                    "Power Overload Checker"  );
    
    
    // restore calibration values
    WriteDefaultCalToHardware();
 
    return (dlogPassed) ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}

void vis72_brd_Power_Overload_chk::Check_Register_Value(UTL::PinML mypins,LTXC::XDB::REG_ADDR_TYPE Reg,int Value,UTL::FloatM1D &Result,UTL::FloatM1D &MaxLog_Fails)
{
    IntM1D measResult;
    std::ostringstream cmd;
    //Check if the register
    measResult = VI_DIAGS().RegRead(mypins, Reg, Value);
    //for rounding errors it must be +/- 0.1W
    if ((measResult[SITE_1][0] < (Value-1)) || (measResult[SITE_1][0] > (Value+1)))
    {
        cmd.str("");
        cmd << "Result size " << Result.GetSize();
        cmd << " PinMLIndex " << GetPinMLIndex(mypins[0]);
        cmd << " pinName " << mypins[0].GetName();
        
        Result[SITE_1][GetPinMLIndex(mypins[0])]=1.0;
        int slot = (*UTL_GetInternalPinML(mypins).Begin()).GetBoardSlot();
        if (MaxLog_Fails[SITE_1][GetPinMLIndex(mypins[0])] > 0)
        {
            cmd.str("");
            cmd << "Register Verification Fails";
            cmd << "Pin:" << mypins;
            cmd << std::hex << "  Register:" << Reg;
            cmd << std::dec << "  Expected Value:" << Value;
            cmd << std::dec << "  Actual Value:" << measResult[SITE_1][0];
            --MaxLog_Fails[SITE_1][GetPinMLIndex(mypins[0])];
            DLOG::DLogFailMessage( slot, 0, 0, cmd.str().c_str() , "");
        }
        else
        {
            DLOG::DLogPassMessage( slot, 0, 0, cmd.str().c_str() , "");
        }
    }
}

void vis72_brd_Power_Overload_chk::Check_Overload_Alarm_Flags(UTL::PinML mypins, bool Value,UTL::FloatM1D &Result,UTL::FloatM1D &MaxLog_Fails)
{
    IntM1D measResult;
    int Sim_Result;
    std::ostringstream cmd;
    
    if (Value) Sim_Result=0x20;
    else Sim_Result=0x00; 
    //Check if the register
    measResult = VI_DIAGS().RegRead(mypins, FPGA_STATUS, Sim_Result);
        
    cmd.str("");
    //Check Flag
    if (Value)
    {
        if ((measResult[SITE_1][0] & 0x20) != 0x20)
        {
            Result[SITE_1][GetPinMLIndex(mypins[0])]=1.0;
            if (MaxLog_Fails[SITE_1][GetPinMLIndex(mypins[0])] > 0)
            {
                cmd << "PWR_OVLD Alarm did not Occur";
                cmd << " Pin:" << mypins;           
                --MaxLog_Fails[SITE_1][GetPinMLIndex(mypins[0])];
            }
        }
    }
    else
    {
        if ((measResult[SITE_1][0] & 0x20) == 0x20)
        {
            Result[SITE_1][GetPinMLIndex(mypins[0])]=1.0;
            if (MaxLog_Fails[SITE_1][GetPinMLIndex(mypins[0])] > 0)
            {
                cmd << "Unexpected PWR_OVLD Alarm did Occur";
                cmd << "Pin:" << mypins;           
                --MaxLog_Fails[SITE_1][GetPinMLIndex(mypins[0])];
            }
        }
    }
    if( 0 != cmd.width())
    {
        DLOG::DLogFailMessage( (*UTL_GetInternalPinML(mypins).Begin()).GetBoardSlot(), 0, 0, cmd.str().c_str() , "");
    }
}
