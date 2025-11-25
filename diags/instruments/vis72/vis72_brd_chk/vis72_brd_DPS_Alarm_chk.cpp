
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
/// \file     vis72_brd_DPS_Alarm_chk.cpp
/// \brief    The purpose of this test is to verify if the Alarm output of the AD5560 
///           is correctly handled by the Firmware. 
///
///
/////////////////////////////////////////////////////////////////////////////////////

#include <iostream>
#include <sstream>
#include "vis72_brd_DPS_Alarm_chk.h"
#include "include/dev/DcvApiPmu.h"
#include "DMMDiag.h"
#include "dev/UTL_ModelSupport.h"

using namespace LTXC;
using namespace LTXC::DCVAPI;
using namespace LTXC::PHX_VIS72::SEG1::HAWK;

namespace {
}  // end of namespace

/**
 * RunTask is the "meat" of the vis72 diagnostic task.  This is where measurements are made,
 * and results are datalogged.
 *
 * @return single PASS/FAIL result of the task
 */
LTXC::DCVAPI::DiagStatus vis72_brd_DPS_Alarm_chk::RunTask()
{
    bool dlogPassed(true);
    bool retrieveXmlParams( true );
    IntM1D Single_Data;
    IntM1D measResult;
    int ptr;
    int Alarm_Mask_L,Alarm_Mask_H;
    float /*Resolution,*/ Expected_Current/*, Rsense*/;
    float Vmin,Vref,Vmid;
    std::ostringstream Str_Value;
    std::ostringstream cmd;
    UTL::PinML mypins = UTL_VOID;

    /* Parameters which are retrieved from the XML file */
    int     XMLPARAM_tnStart;
    int     XMLPARAM_tnEnd;
    int     XMLPARAM_nrErrorLogs;
    bool    XMLPARAM_isPMVI2;

    retrieveXmlParams &= DiagSupportAPI::GetCharParameter("TN_START",XMLPARAM_tnStart );
    retrieveXmlParams &= DiagSupportAPI::GetCharParameter("TN_END",XMLPARAM_tnEnd );
    retrieveXmlParams &= DiagSupportAPI::GetCharParameter("TN_MAX_ERRORS",XMLPARAM_nrErrorLogs );
    retrieveXmlParams &= DiagSupportAPI::GetTaskParameter("IS_PMVI2",XMLPARAM_isPMVI2,false );

    if (XMLPARAM_isPMVI2 == true)
        DLOG::DLogTestTitle("DPS Alarm Checker PMVI2",  XMLPARAM_tnStart, XMLPARAM_tnEnd);
    else
        DLOG::DLogTestTitle("DPS Alarm Checker PMVIx",  XMLPARAM_tnStart, XMLPARAM_tnEnd);

    if( false == retrieveXmlParams )
    {
        DCVSelectMode( SELECT_PARALLEL );
        DCVSelectFirstPins( mypins );
        DLOG::DLogFailMessage( (*UTL_GetInternalPinML(mypins).Begin()).GetBoardSlot(), 0, 0, "Error while retrieving parameters from XML", "");
        return DCVAPI::DIAGSTATUS_FAIL;
    }

    int testId=0;
    const int testId_KelvimAlarm_CBit=0;
    const int testId_NegIClampAlarm=1;
    const int testId_PosIClampAlarm=2;
    const int testId_KelvimAlarm_THCTL=3;

    // Create array for result flags and initialize to all pass (0)
    FloatM1D measPassFail(DCVTaskPins().GetNumPins(), 0);
    // Create array for the Number of Fails counter to log
    FloatM1D numberOfFailsToLog(DCVTaskPins().GetNumPins(), XMLPARAM_nrErrorLogs );

    //************************************************************************************************
    //Setup the DPS (AD5560) to apply a voltage to the ADC.
    //************************************************************************************************
    DCVSelectMode(SELECT_PARALLEL);
    DCVSelectFirstPins(mypins);

    //Reset AD5560
    VI_DIAGS().RegWrite(mypins, RESET_AD5560, RESET_AD5560_RESET_WE | RESET_AD5560_RESET);
    //Wait until Reset is Done
    VI.SetTimeout(0.2);
    if (VI.Wait(mypins).AnyEqual(true))
    {
        utl_IPinMLIter pinIter(UTL_GetInternalPinML(mypins).Begin());
        DLOG::DLogFailMessage( (*pinIter).GetBoardSlot(), (*pinIter).GetBoardChannel(), 0, "A timeout occured" , "");
    }
      
    //Change the Current range to 2.5mA
    VI_DIAGS().RegWrite(mypins,AD5560_DPS_REG1, AD5560_DPS_REG1_I_WE | (0x3 << AD5560_DPS_REG1_I_OFFSET));

    //Enable the Kelvin Alarm on 
    VI_DIAGS().RegWrite(mypins,AD5560_ALARM_REG,AD5560_ALARM_REG_DIS_DUTALM_WE);
    
    //Disable the Clamps
    VI_DIAGS().RegWrite(mypins,AD5560_DPS_REG1, AD5560_DPS_REG1_CLEN_WE);
    
    VI_DIAGS().RegWrite(mypins,AD5560_CLL_DAC_X1, 0x1BFF);      //ICLL = maximum of the Current Range
    VI_DIAGS().RegWrite(mypins,AD5560_CLH_DAC_X1, 0xE400);      //ICLH = maximum of the Current Range
    
    //MEASOUT Gain=0.2
    //MI Gain=20
    VI_DIAGS().RegWrite(mypins,AD5560_SYS_CTRL, (AD5560_SYS_CTRL_GAIN_WE | (0x2 << AD5560_SYS_CTRL_GAIN_OFFSET)));
    
    //Connect MEASOUT to ISense and Enable
    VI_DIAGS().RegWrite(mypins,AD5560_DPS_REG1, AD5560_DPS_REG1_ME_WE | (0xA << AD5560_DPS_REG1_ME_OFFSET));
       
    //Wait switch to be closed
    LTXC::Cosmos::MicroSecDelay::wait(1000); //stable wait, but could be optimized

    //Enable the AD5560 Chip
    VI_DIAGS().RegWrite(mypins,AD5560_DPS_REG1, AD5560_DPS_REG1_SW_INH_WE | AD5560_DPS_REG1_SW_INH);

    //Force 0.5V
    VI_DIAGS().RegWrite(mypins,AD5560_FIN_DAC_X1, 0x2221);
    
    //Force 2V
    //VI_DIAGS().RegWrite(mypins,AD5560_FIN_DAC_X1, 0x3331);
    
    VI_DIAGS().RegWrite(mypins,DDR_CAPTURE_POINTER, 0x00000000);
 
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
    
    //Resolution=(20.0/0x1000000);
    //Rsense=200;
    measPassFail=0;     //All Pass
    FloatM1D measAverageValueCurrent(mypins.GetNumPins());
    
    //Wait until Alarm detected
    LTXC::Cosmos::MicroSecDelay::wait(10000); //stable wait, but could be optimized

    //******************* For PMVIx: Trigger Kelvim Alarm with CBit Realy *********************
    if (XMLPARAM_isPMVI2 == false)
    {
        //****************************** Initial Setting ************************************
        DCVSelectMode(SELECT_SERIAL);
        while(DCVSelectNextPins(mypins))
        {
            utl_IPinMLIter pinIter(UTL_GetInternalPinML(mypins).Begin());
            int slot = (*pinIter).GetBoardSlot();
            int chan = (*pinIter).GetBoardChannel();
            if (chan < 32) 
            {
                Alarm_Mask_L = (1 << chan);
                Alarm_Mask_H = 0;            
            }
            if (chan > 31 &&  chan < 40)
            {
                Alarm_Mask_L = 0;
                Alarm_Mask_H = (1 << (chan-32));            
            }
            if (chan > 39)
            {
                Alarm_Mask_L = (1 << (chan-40));
                Alarm_Mask_H = 0;            
            }
            
            //Check DPS Alarms
            measResult = VI_DIAGS().RegRead(mypins, DPS_ALARM_1,0);
            if ((measResult[SITE_1][0] & Alarm_Mask_L)  != 0)
            {
                measPassFail[SITE_1][GetPinMLIndex(mypins[0])]=1.0;             //Fail
                cmd.str("");
                cmd << "Initial DPS_ALARM1 Failed:" << std::hex << measResult[SITE_1][0];
                DLOG::DLogFailMessage( slot, chan, 0, cmd.str().c_str() , "");
            }
            measResult = VI_DIAGS().RegRead(mypins, DPS_ALARM_2,0);
            if ((measResult[SITE_1][0] & Alarm_Mask_H) != 0)
            {
                measPassFail[SITE_1][GetPinMLIndex(mypins[0])]=1.0;             //Fail
                cmd.str("");
                cmd << "Initial DPS_ALARM2 Failed:" << std::hex << measResult[SITE_1][0];
                DLOG::DLogFailMessage( slot, chan, 0, cmd.str().c_str() , "");
            }
            //Read Alarm Status out of AD5560
            VI_DIAGS().RegWrite(mypins,READ_HW_REGISTER, READ_HW_REGISTER_ADDR_WE | AD5560_ALARM_STATUS);
            VI.SetTimeout(0.2);
            if (VI.Wait(mypins).AnyEqual(true))
            {
                DLOG::DLogFailMessage( slot, chan, 0, "A timeout occured" , "");
            }
    
            measResult = VI_DIAGS().RegRead(mypins, AD5560_ALARM_STATUS,0xFFC0);
            if ((measResult[SITE_1][0] & 0xFFC0) != 0xFFC0)
            {
                measPassFail[SITE_1][GetPinMLIndex(mypins[0])]=1.0;             //Fail
                cmd.str("");
                cmd << "Initial AD5560_ALARM_STATUS Failed:" << std::hex << measResult[SITE_1][0];
                DLOG::DLogFailMessage( slot, chan, 0, cmd.str().c_str() , "");
            }        
        }
    
        //****************************** Create a Kelvin Alarm ************************************
        
        DCVSelectMode(SELECT_PARALLEL);
        DCVSelectFirstPins(mypins);
        
        //Close both switches
        VI_DIAGS().RegWrite(mypins,SWITCH_CONTROL, SWITCH_CONTROL_BYPASS_WE | SWITCH_CONTROL_BYPASS |
                                                   SWITCH_CONTROL_CBIT_WE | SWITCH_CONTROL_CBIT);
        
        //Settling time AD5560
        LTXC::Cosmos::MicroSecDelay::wait(20000); //stable wait, but could be optimized
        
        DCVSelectMode(SELECT_SERIAL);
        while(DCVSelectNextPins(mypins))
        {     
            utl_IPinMLIter pinIter(UTL_GetInternalPinML(mypins).Begin());
            int slot = (*pinIter).GetBoardSlot();
            int chan = (*pinIter).GetBoardChannel();
            if (chan < 32) 
            {
                Alarm_Mask_L = (1 << chan);
                Alarm_Mask_H = 0;            
            }
            if (chan > 31 &&  chan < 40)
            {
                Alarm_Mask_L = 0;
                Alarm_Mask_H = (1 << (chan-32));            
            }
            if (chan > 39)
            {
                Alarm_Mask_L = (1 << (chan-40));
                Alarm_Mask_H = 0;            
            }
            
            //Check DPS Alarms
            measResult = VI_DIAGS().RegRead(mypins, DPS_ALARM_1, Alarm_Mask_L);
            if ((measResult[SITE_1][0] & Alarm_Mask_L)  != Alarm_Mask_L)
            {
                measPassFail[SITE_1][GetPinMLIndex(mypins[0])]=1.0;             //Fail
                cmd.str("");
                cmd << "Kelvin DPS_ALARM1 Failed:" << std::hex << measResult[SITE_1][0];
                DLOG::DLogFailMessage( slot, chan, 0, cmd.str().c_str() , "");
            }
            measResult = VI_DIAGS().RegRead(mypins, DPS_ALARM_2, Alarm_Mask_H);
            if ((measResult[SITE_1][0] & Alarm_Mask_H) != Alarm_Mask_H)
            {
                measPassFail[SITE_1][GetPinMLIndex(mypins[0])]=1.0;             //Fail
                cmd.str("");
                cmd << "Kelvin DPS_ALARM2 Failed:" << std::hex << measResult[SITE_1][0];
                DLOG::DLogFailMessage( slot, chan, 0, cmd.str().c_str() , "");
            }
            //Read Alarm Status out of AD5560
            VI_DIAGS().RegWrite(mypins,READ_HW_REGISTER, READ_HW_REGISTER_ADDR_WE | AD5560_ALARM_STATUS);
            VI.SetTimeout(0.2);
            if (VI.Wait(mypins).AnyEqual(true))
            {
                DLOG::DLogFailMessage( slot, chan, 0, "A timeout occured" , "");
            }        
    
            measResult = VI_DIAGS().RegRead(mypins, AD5560_ALARM_STATUS,0xCFC0);
            if ((measResult[SITE_1][0] & 0xFFC0) != 0xCFC0)
            {
                measPassFail[SITE_1][GetPinMLIndex(mypins[0])]=1.0;             //Fail
                cmd.str("");
                cmd << "Kelvin AD5560_ALARM_STATUS Failed:" << std::hex << measResult[SITE_1][0];
                DLOG::DLogFailMessage( slot, chan, 0, cmd.str().c_str() , "");
            }        
        }
    
        //****************************** Clear the Alarms with alarm still present ************************************
        
        DCVSelectMode(SELECT_PARALLEL);
        DCVSelectFirstPins(mypins);
        
        //Clear the Alarms but not the condition
        VI_DIAGS().RegWrite(mypins,READ_HW_REGISTER, READ_HW_REGISTER_ADDR_WE | AD5560_ALARM_STATUS_CLEAR);
        
        DCVSelectMode(SELECT_SERIAL);
        while(DCVSelectNextPins(mypins))
        {
            utl_IPinMLIter pinIter(UTL_GetInternalPinML(mypins).Begin());
            int slot = (*pinIter).GetBoardSlot();
            int chan = (*pinIter).GetBoardChannel();
            if (chan < 32) 
            {
                Alarm_Mask_L = (1 << chan);
                Alarm_Mask_H = 0;            
            }
            if ((chan > 31) &&  (chan < 40))
            {
                Alarm_Mask_L = 0;
                Alarm_Mask_H = (1 << (chan-32));            
            }
            if (chan > 39)
            {
                Alarm_Mask_L = (1 << (chan-40));
                Alarm_Mask_H = 0;            
            }
            
            //Check DPS Alarms
            measResult = VI_DIAGS().RegRead(mypins, DPS_ALARM_1, Alarm_Mask_L);
            if ((measResult[SITE_1][0] & Alarm_Mask_L)  != Alarm_Mask_L)        
            {
                measPassFail[SITE_1][GetPinMLIndex(mypins[0])]=1.0;             //Fail
                cmd.str("");
                cmd << "Kelvin 1 DPS_ALARM1 Failed:" << std::hex << measResult[SITE_1][0];
                DLOG::DLogFailMessage( slot, chan, 0, cmd.str().c_str() , "");
            }
            measResult = VI_DIAGS().RegRead(mypins, DPS_ALARM_2, Alarm_Mask_H);
            if ((measResult[SITE_1][0] & Alarm_Mask_H) != Alarm_Mask_H)
            {
                measPassFail[SITE_1][GetPinMLIndex(mypins[0])]=1.0;             //Fail
                cmd.str("");
                cmd << "Kelvin 1 DPS_ALARM2 Failed:" << std::hex << measResult[SITE_1][0];
                DLOG::DLogFailMessage( slot, chan, 0, cmd.str().c_str() , "");
            }
            //Read Alarm Status out of AD5560
            VI_DIAGS().RegWrite(mypins,READ_HW_REGISTER, READ_HW_REGISTER_ADDR_WE | AD5560_ALARM_STATUS);
            VI.SetTimeout(0.2);
            if (VI.Wait(mypins).AnyEqual(true))
            {
                DLOG::DLogFailMessage( slot, chan, 0, "A timeout occured" , "");
            }
    
            measResult = VI_DIAGS().RegRead(mypins, AD5560_ALARM_STATUS, 0xCFC0);
            if ((measResult[SITE_1][0] & 0xFFC0) != 0xCFC0)
            {
                measPassFail[SITE_1][GetPinMLIndex(mypins[0])]=1.0;             //Fail
                cmd.str("");
                cmd << "Kelvin 1 AD5560_ALARM_STATUS Failed:" << std::hex << measResult[SITE_1][0];
                DLOG::DLogFailMessage( slot, chan, 0, cmd.str().c_str() , "");
            }        
        }
    
        //****************************** Remove the Alarm Condition ************************************
        
        DCVSelectMode(SELECT_PARALLEL);
        DCVSelectFirstPins(mypins);
        
        //Open both switches
        VI_DIAGS().RegWrite(mypins,SWITCH_CONTROL, SWITCH_CONTROL_BYPASS_WE | 
                                                   SWITCH_CONTROL_CBIT_WE);
        
        VI.SetTimeout(0.2);
        if (VI.Wait(mypins).AnyEqual(true))
        { 
            utl_IPinMLIter pinIter(UTL_GetInternalPinML(mypins).Begin());
            DLOG::DLogFailMessage( (*pinIter).GetBoardSlot(), (*pinIter).GetBoardChannel(), 0, "A timeout occured" , "");
        }
        
        //Wait until Alarm detected
        LTXC::Cosmos::MicroSecDelay::wait(10000); //stable wait, but could be optimized
        
        DCVSelectMode(SELECT_SERIAL);
        while(DCVSelectNextPins(mypins))
        {
            utl_IPinMLIter pinIter(UTL_GetInternalPinML(mypins).Begin());
            int slot = (*pinIter).GetBoardSlot();
            int chan = (*pinIter).GetBoardChannel();
            if (chan < 32) 
            {
                Alarm_Mask_L = (1 << chan);
                Alarm_Mask_H = 0;            
            }
            if ((chan > 31) &&  (chan < 40))
            {
                Alarm_Mask_L = 0;
                Alarm_Mask_H = (1 << (chan-32));            
            }
            if (chan > 39)
            {
                Alarm_Mask_L = (1 << (chan-40));
                Alarm_Mask_H = 0;            
            }
            
            //Check DPS Alarms
            measResult = VI_DIAGS().RegRead(mypins, DPS_ALARM_1, 0);
            if ((measResult[SITE_1][0] & Alarm_Mask_L)  != 0)  
            {
                measPassFail[SITE_1][GetPinMLIndex(mypins[0])]=1.0;             //Fail
                cmd.str("");
                cmd << "No Alarm DPS_ALARM1 Failed:" << std::hex << measResult[SITE_1][0];
                DLOG::DLogFailMessage( slot, chan, 0, cmd.str().c_str() , "");
            }
            measResult = VI_DIAGS().RegRead(mypins, DPS_ALARM_2, 0);
            if ((measResult[SITE_1][0] & Alarm_Mask_H) != 0)
            {
                measPassFail[SITE_1][GetPinMLIndex(mypins[0])]=1.0;             //Fail
                cmd.str("");
                cmd << "No Alarm DPS_ALARM2 Failed:" << std::hex << measResult[SITE_1][0];
                DLOG::DLogFailMessage( slot, chan, 0, cmd.str().c_str() , "");
            }
            //Read Alarm Status out of AD5560
            VI_DIAGS().RegWrite(mypins,READ_HW_REGISTER, READ_HW_REGISTER_ADDR_WE | AD5560_ALARM_STATUS);
            VI.SetTimeout(0.2);
            if (VI.Wait(mypins).AnyEqual(true))
            {
                DLOG::DLogFailMessage( slot, chan, 0, "A timeout occured" , "");
            }
            measResult = VI_DIAGS().RegRead(mypins, AD5560_ALARM_STATUS, 0xDFC0);
            //Only the Latched Alarm is still present
            if ((measResult[SITE_1][0] & 0xFFC0) != 0xDFC0)
            {
                measPassFail[SITE_1][GetPinMLIndex(mypins[0])]=1.0;             //Fail
                cmd.str("");
                cmd << "No Alarm AD5560_ALARM_STATUS Failed:" << std::hex << measResult[SITE_1][0];
                DLOG::DLogFailMessage( slot, chan, 0, cmd.str().c_str() , "");
            }        
        }
    
        //****************************** Clear Alarm Flags ************************************
    
        DCVSelectMode(SELECT_PARALLEL);
        DCVSelectFirstPins(mypins);
        
        //Clear the Alarms but not the condition
        VI_DIAGS().RegWrite(mypins,READ_HW_REGISTER, READ_HW_REGISTER_ADDR_WE | AD5560_ALARM_STATUS_CLEAR);
        
        //Wait until Alarm detected
        LTXC::Cosmos::MicroSecDelay::wait(10000); //stable wait, but could be optimized
        
        DCVSelectMode(SELECT_SERIAL);
        while(DCVSelectNextPins(mypins))
        {
            utl_IPinMLIter pinIter(UTL_GetInternalPinML(mypins).Begin());
            int slot = (*pinIter).GetBoardSlot();
            int chan = (*pinIter).GetBoardChannel();
            if (chan < 32) 
            {
                Alarm_Mask_L = (1 << chan);
                Alarm_Mask_H = 0;            
            }
            if ((chan > 31) &&  (chan < 40))
            {
                Alarm_Mask_L = 0;
                Alarm_Mask_H = (1 << (chan-32));            
            }
            if (chan > 39)
            {
                Alarm_Mask_L = (1 << (chan-40));
                Alarm_Mask_H = 0;            
            }
            
            //Check DPS Alarms
            measResult = VI_DIAGS().RegRead(mypins, DPS_ALARM_1, 0);
            if ((measResult[SITE_1][0] & Alarm_Mask_L)  != 0)  
            {
                measPassFail[SITE_1][GetPinMLIndex(mypins[0])]=1.0;             //Fail
                cmd.str("");
                cmd << "All DPS_ALARM1 Failed:" << std::hex << measResult[SITE_1][0];
                DLOG::DLogFailMessage( slot, chan, 0, cmd.str().c_str() , "");
            }
            measResult = VI_DIAGS().RegRead(mypins, DPS_ALARM_2, 0);
            if ((measResult[SITE_1][0] & Alarm_Mask_H) != 0)
            {
                measPassFail[SITE_1][GetPinMLIndex(mypins[0])]=1.0;             //Fail
                cmd.str("");
                cmd << "All DPS_ALARM2 Failed:" << std::hex << measResult[SITE_1][0];
                DLOG::DLogFailMessage( slot, chan, 0, cmd.str().c_str() , "");
            }
            //Read Alarm Status out of AD5560
            VI_DIAGS().RegWrite(mypins,READ_HW_REGISTER, READ_HW_REGISTER_ADDR_WE | AD5560_ALARM_STATUS);
            VI.SetTimeout(0.2);
            if (VI.Wait(mypins).AnyEqual(true))
            {
                cmd << "A timeout occured";   
                DLOG::DLogFailMessage( slot, chan, 0, cmd.str().c_str() , "");
            }
            measResult = VI_DIAGS().RegRead(mypins, AD5560_ALARM_STATUS, 0xFFC0);
            if ((measResult[SITE_1][0] & 0xFFC0) != 0xFFC0)
            {
                measPassFail[SITE_1][GetPinMLIndex(mypins[0])]=1.0;             //Fail
                cmd.str("");
                cmd << "All AD5560_ALARM_STATUS Failed:" << std::hex << measResult[SITE_1][0];
                DLOG::DLogFailMessage(slot, chan, 0, cmd.str().c_str() , "");
            }        
        }
       
        DCVSelectMode(SELECT_PARALLEL);
        DCVSelectFirstPins(mypins);
        dlogPassed &= logMultiPinsResult(
                                        mypins,
                                        testId_KelvimAlarm_CBit,
                                        measPassFail,
                                        0,
                                        0,
                                        DLOG::DLOG_SCALE_NONE,
                                        DLOG::DLOG_UNIT_NONE,
                                        "DPS Kelvin Alarm Checker"  );
    } //if(XMLPARAM_isPMVI2==false)
    //****************************** Create a IClamp Alarm ************************************
    //Connect a 1k Cal Resistor to the AD5560 to force the IClamp Alarm
    DCVSelectMode(SELECT_PARALLEL);
    DCVSelectFirstPins(mypins);
    
    //Disable the AD5560 Chip
    VI_DIAGS().RegWrite(mypins,AD5560_DPS_REG1, AD5560_DPS_REG1_SW_INH_WE);
        
    VI_DIAGS().RegWrite(mypins,AD5560_CLL_DAC_X1, 0x4E0C);      //ICLL = half of the Current Range
    VI_DIAGS().RegWrite(mypins,AD5560_CLH_DAC_X1, 0xB1F3);      //ICLH = half of the Current Range
    
    //Disable the Kelvin Alarm on 
    VI_DIAGS().RegWrite(mypins,AD5560_ALARM_REG,AD5560_ALARM_REG_DIS_DUTALM_WE | AD5560_ALARM_REG_DIS_DUTALM);
    
    SetCalibrationRelay(
            mypins,
            (VIS72::VI::VIS72_CALIBRATION_RELAYS)
            (
                VIS72::VI::REL_CON_GRP1_SNS |
                VIS72::VI::REL_CON_GRP2_SNS |
                VIS72::VI::REL_CON_GRP3_SNS |
                VIS72::VI::REL_CON_RES_1_KOHM 
            ),
            true );
        
    //Enable the Clamps
    VI_DIAGS().RegWrite(mypins,AD5560_DPS_REG1, AD5560_DPS_REG1_CLEN_WE | AD5560_DPS_REG1_CLEN);

     
    for (int Clamp_Mode=0; Clamp_Mode<2; Clamp_Mode++)
    {
        measPassFail = 0;
        int testId = 0;
        
        DCVSelectMode(SELECT_PARALLEL);
        DCVSelectFirstPins(mypins);
        Str_Value.str("");
    
        switch(Clamp_Mode)
        {
            case 0: //Force -2,5V (Test Negative IClamp Alarm)
                    VI_DIAGS().RegWrite(mypins,AD5560_FIN_DAC_X1, 0x0);
                    Str_Value << "Negative IClamp Alarm Checker";
                    testId = testId_NegIClampAlarm;
                    break;
            case 1: //Force 3,0V (Test Positive IClamp Alarm)
                    VI_DIAGS().RegWrite(mypins,AD5560_FIN_DAC_X1, 0x3E93);
                    Str_Value << "Positive IClamp Alarm Checker";
                    testId = testId_PosIClampAlarm;
                    break;
        } 
        
        //*******************************************************************

        DCVSelectMode(SELECT_SERIAL);
        while(DCVSelectNextPins(mypins))
        {     
            //Connect a 1k Cal Resistor to the AD5560 to force the IClamp Alarm
            VI_DIAGS().RegWrite(mypins,SWITCH_CONTROL, SWITCH_CONTROL_CON_PVM_WE | SWITCH_CONTROL_CON_PVM |
                                                       SWITCH_CONTROL_CAL_MOS_WE | SWITCH_CONTROL_CAL_MOS);

            //Wait Until Switches are closed
            LTXC::Cosmos::MicroSecDelay::wait(1000); //stable wait, but could be optimized

            //Enable the AD5560 Chip
            VI_DIAGS().RegWrite(mypins,AD5560_DPS_REG1, AD5560_DPS_REG1_SW_INH_WE | AD5560_DPS_REG1_SW_INH);
            //Disconnect the internal 10k sense connection
            VI_DIAGS().RegWrite(mypins,AD5560_DPS_REG2, AD5560_DPS_REG2_INT10K_WE);

            //Settling time AD5560
            LTXC::Cosmos::MicroSecDelay::wait(1000); //stable wait, but could be optimized

            utl_IPinMLIter pinIter(UTL_GetInternalPinML(mypins).Begin());
            int slot = (*pinIter).GetBoardSlot();
            int chan = (*pinIter).GetBoardChannel();
            if (chan < 32) 
            {
                Alarm_Mask_L = (1 << chan);
                Alarm_Mask_H = 0;            
            }
            if ((chan > 31) &&  (chan < 40))
            {
                Alarm_Mask_L = 0;
                Alarm_Mask_H = (1 << (chan-32));            
            }
            if (chan > 39)
            {
                Alarm_Mask_L = (1 << (chan-40));
                Alarm_Mask_H = 0;            
            }

            //Check DPS Alarms
            measResult = VI_DIAGS().RegRead(mypins, DPS_ALARM_1, Alarm_Mask_L);
            if ((measResult[SITE_1][0] & Alarm_Mask_L)  != Alarm_Mask_L)
            {
                measPassFail[SITE_1][GetPinMLIndex(mypins[0])]=1.0;             //Fail
                cmd.str("");
                cmd << "IClamp DPS_ALARM1 Failed:" << std::hex << measResult[SITE_1][0];
                DLOG::DLogFailMessage( slot, chan, 0, cmd.str().c_str() , "");
            }
            measResult = VI_DIAGS().RegRead(mypins, DPS_ALARM_2, Alarm_Mask_H);
            if ((measResult[SITE_1][0] & Alarm_Mask_H) != Alarm_Mask_H)
            {
                measPassFail[SITE_1][GetPinMLIndex(mypins[0])]=1.0;             //Fail
                cmd.str("");
                cmd << "IClamp DPS_ALARM2 Failed:" << std::hex << measResult[SITE_1][0];
                DLOG::DLogFailMessage( slot, chan, 0, cmd.str().c_str() , "");
            }
            //Read Alarm Status out of AD5560
            VI_DIAGS().RegWrite(mypins,READ_HW_REGISTER, READ_HW_REGISTER_ADDR_WE | AD5560_ALARM_STATUS);
            VI.SetTimeout(0.2);
            if (VI.Wait(mypins).AnyEqual(true))
            {
                DLOG::DLogFailMessage( slot, chan, 0, "A timeout occured" , "");
            }
            measResult = VI_DIAGS().RegRead(mypins, AD5560_ALARM_STATUS, 0xFCC0);
            if ((measResult[SITE_1][0] & 0xFFC0) != 0xFCC0)
            {
                measPassFail[SITE_1][GetPinMLIndex(mypins[0])]=1.0;             //Fail
                cmd.str("");
                cmd << "IClamp AD5560_ALARM_STATUS Failed:" << std::hex << measResult[SITE_1][0];
                DLOG::DLogFailMessage( slot, chan, 0, cmd.str().c_str() , "");
            } 

            //Connect the internal 10k sense connection
            VI_DIAGS().RegWrite(mypins,AD5560_DPS_REG2, AD5560_DPS_REG2_INT10K_WE | AD5560_DPS_REG2_INT10K);

            //Disable the AD5560 Chip
            VI_DIAGS().RegWrite(mypins,AD5560_DPS_REG1, AD5560_DPS_REG1_SW_INH_WE);

            //Disconnect a 1k Cal Resistor to the AD5560 to force the IClamp Alarm
            VI_DIAGS().RegWrite(mypins,SWITCH_CONTROL, SWITCH_CONTROL_CON_PVM_WE | 
                                                       SWITCH_CONTROL_CAL_MOS_WE);
        }

        //****************************** Remove the Alarm Condition ************************************
        DCVSelectMode(SELECT_PARALLEL);
        DCVSelectFirstPins(mypins);
        //Force 1,0V
        VI_DIAGS().RegWrite(mypins,AD5560_FIN_DAC_X1, 0x27D2);
        //**********************************************************************************************    
        DCVSelectMode(SELECT_SERIAL);
        while(DCVSelectNextPins(mypins))
        {     
            //Connect a 1k Cal Resistor to the AD5560 to force the IClamp Alarm
            VI_DIAGS().RegWrite(mypins,SWITCH_CONTROL, SWITCH_CONTROL_CON_PVM_WE | SWITCH_CONTROL_CON_PVM |
                                                       SWITCH_CONTROL_CAL_MOS_WE | SWITCH_CONTROL_CAL_MOS);

            //Wait Until Switches are cloased
            LTXC::Cosmos::MicroSecDelay::wait(1000); //stable wait, but could be optimized

            //Enable the AD5560 Chip
            VI_DIAGS().RegWrite(mypins,AD5560_DPS_REG1, AD5560_DPS_REG1_SW_INH_WE | AD5560_DPS_REG1_SW_INH);
            //Disconnect the internal 10k sense connection
            VI_DIAGS().RegWrite(mypins,AD5560_DPS_REG2, AD5560_DPS_REG2_INT10K_WE);

            //Settling time AD5560
            LTXC::Cosmos::MicroSecDelay::wait(1000); //stable wait, but could be optimized

            utl_IPinMLIter pinIter(UTL_GetInternalPinML(mypins).Begin());
            int slot = (*pinIter).GetBoardSlot();
            int chan = (*pinIter).GetBoardChannel();
            if (chan < 32) 
            {
                Alarm_Mask_L = (1 << chan);
                Alarm_Mask_H = 0;            
            }
            if ((chan > 31) &&  (chan < 40))
            {
                Alarm_Mask_L = 0;
                Alarm_Mask_H = (1 << (chan-32));            
            }
            if (chan > 39)
            {
                Alarm_Mask_L = (1 << (chan-40));
                Alarm_Mask_H = 0;            
            }

            //Check DPS Alarms
            measResult = VI_DIAGS().RegRead(mypins, DPS_ALARM_1, 0);
            if ((measResult[SITE_1][0] & Alarm_Mask_L)  != 0)
            {
                measPassFail[SITE_1][GetPinMLIndex(mypins[0])]=1.0;             //Fail
                cmd.str("");
                cmd << "IClamp latched DPS_ALARM1 Failed:" << std::hex << measResult[SITE_1][0];
                DLOG::DLogFailMessage( slot, chan, 0, cmd.str().c_str() , "");
            }
            measResult = VI_DIAGS().RegRead(mypins, DPS_ALARM_2, 0);
            if ((measResult[SITE_1][0] & Alarm_Mask_H) != 0)
            {
                measPassFail[SITE_1][GetPinMLIndex(mypins[0])]=1.0;             //Fail
                cmd.str("");
                cmd << "IClamp latched DPS_ALARM2 Failed:" << std::hex << measResult[SITE_1][0];
                DLOG::DLogFailMessage( slot, chan, 0, cmd.str().c_str() , "");
            }
            //Read Alarm Status out of AD5560
            VI_DIAGS().RegWrite(mypins,READ_HW_REGISTER, READ_HW_REGISTER_ADDR_WE | AD5560_ALARM_STATUS);
            VI.SetTimeout(0.2);
            if (VI.Wait(mypins).AnyEqual(true))
            { 
                DLOG::DLogFailMessage( slot, chan, 0, "A timeout occured" , "");
            }
            measResult = VI_DIAGS().RegRead(mypins, AD5560_ALARM_STATUS, 0xFDC0);
            if ((measResult[SITE_1][0] & 0xFFC0) != 0xFDC0)
            {
                measPassFail[SITE_1][GetPinMLIndex(mypins[0])]=1.0;             //Fail
                cmd.str("");
                cmd << "IClamp latched AD5560_ALARM_STATUS Failed:" << std::hex << measResult[SITE_1][0];
                DLOG::DLogFailMessage( slot, chan, 0, cmd.str().c_str() , "");
            } 

            //Connect the internal 10k sense connection
            VI_DIAGS().RegWrite(mypins,AD5560_DPS_REG2, AD5560_DPS_REG2_INT10K_WE | AD5560_DPS_REG2_INT10K);

            //Disable the AD5560 Chip
            VI_DIAGS().RegWrite(mypins,AD5560_DPS_REG1, AD5560_DPS_REG1_SW_INH_WE);

            //Disconnect a 1k Cal Resistor to the AD5560 to force the IClamp Alarm
            VI_DIAGS().RegWrite(mypins,SWITCH_CONTROL, SWITCH_CONTROL_CON_PVM_WE | 
                                                       SWITCH_CONTROL_CAL_MOS_WE);
        }

        //****************************** Remove Latched Alarm Condition ************************************
        DCVSelectMode(SELECT_PARALLEL);
        DCVSelectFirstPins(mypins);
        //Clear the Alarms but not the condition
        VI_DIAGS().RegWrite(mypins,READ_HW_REGISTER, READ_HW_REGISTER_ADDR_WE | AD5560_ALARM_STATUS_CLEAR);

        //**********************************************************************************************    
        DCVSelectMode(SELECT_SERIAL);
        while(DCVSelectNextPins(mypins))
        {     
            //Connect a 1k Cal Resistor to the AD5560 to force the IClamp Alarm
            VI_DIAGS().RegWrite(mypins,SWITCH_CONTROL, SWITCH_CONTROL_CON_PVM_WE | SWITCH_CONTROL_CON_PVM |
                                                       SWITCH_CONTROL_CAL_MOS_WE | SWITCH_CONTROL_CAL_MOS);

            //Wait Until Switches are cloased
            LTXC::Cosmos::MicroSecDelay::wait(1000); //stable wait, but could be optimized

            //Enable the AD5560 Chip
            VI_DIAGS().RegWrite(mypins,AD5560_DPS_REG1, AD5560_DPS_REG1_SW_INH_WE | AD5560_DPS_REG1_SW_INH);
            //Disconnect the internal 10k sense connection
            VI_DIAGS().RegWrite(mypins,AD5560_DPS_REG2, AD5560_DPS_REG2_INT10K_WE);

            //Settling time AD5560
            LTXC::Cosmos::MicroSecDelay::wait(1000); //stable wait, but could be optimized

            utl_IPinMLIter pinIter(UTL_GetInternalPinML(mypins).Begin());
            int slot = (*pinIter).GetBoardSlot();
            int chan = (*pinIter).GetBoardChannel();
            if (chan < 32) 
            {
                Alarm_Mask_L = (1 << chan);
                Alarm_Mask_H = 0;            
            }
            if ((chan > 31) &&  (chan < 40))
            {
                Alarm_Mask_L = 0;
                Alarm_Mask_H = (1 << (chan-32));            
            }
            if (chan > 39)
            {
                Alarm_Mask_L = (1 << (chan-40));
                Alarm_Mask_H = 0;            
            }

            //Check DPS Alarms
            measResult = VI_DIAGS().RegRead(mypins, DPS_ALARM_1, 0);
            if ((measResult[SITE_1][0] & Alarm_Mask_L)  != 0)
            {
                measPassFail[SITE_1][GetPinMLIndex(mypins[0])]=1.0;             //Fail
                cmd.str("");
                cmd << "IClamp cleared DPS_ALARM1 Failed:" << std::hex << measResult[SITE_1][0];
                DLOG::DLogFailMessage( slot, chan, 0, cmd.str().c_str() , "");
            }
            measResult = VI_DIAGS().RegRead(mypins, DPS_ALARM_2, 0);
            if ((measResult[SITE_1][0] & Alarm_Mask_H) != 0)
            {
                measPassFail[SITE_1][GetPinMLIndex(mypins[0])]=1.0;             //Fail
                cmd.str("");
                cmd << "IClamp cleared DPS_ALARM2 Failed:" << std::hex << measResult[SITE_1][0];
                DLOG::DLogFailMessage( slot, chan, 0, cmd.str().c_str() , "");
            }
            //Read Alarm Status out of AD5560
            VI_DIAGS().RegWrite(mypins,READ_HW_REGISTER, READ_HW_REGISTER_ADDR_WE | AD5560_ALARM_STATUS);
            VI.SetTimeout(0.2);
            if (VI.Wait(mypins).AnyEqual(true))
            { 
                DLOG::DLogFailMessage( slot, chan, 0, "A timeout occured", "");
            }

            measResult = VI_DIAGS().RegRead(mypins, AD5560_ALARM_STATUS, 0xFFC0);
            if ((measResult[SITE_1][0] & 0xFFC0) != 0xFFC0)
            {
                measPassFail[SITE_1][GetPinMLIndex(mypins[0])]=1.0;             //Fail
                cmd.str("");
                cmd << "IClamp cleared AD5560_ALARM_STATUS Failed:" << std::hex << measResult[SITE_1][0];
                DLOG::DLogFailMessage( slot, chan, 0, cmd.str().c_str() , "");
            } 

            //Connect the internal 10k sense connection
            VI_DIAGS().RegWrite(mypins,AD5560_DPS_REG2, AD5560_DPS_REG2_INT10K_WE | AD5560_DPS_REG2_INT10K);

            //Disable the AD5560 Chip
            VI_DIAGS().RegWrite(mypins,AD5560_DPS_REG1, AD5560_DPS_REG1_SW_INH_WE);

            //Disconnect a 1k Cal Resistor to the AD5560 to force the IClamp Alarm
            VI_DIAGS().RegWrite(mypins,SWITCH_CONTROL, SWITCH_CONTROL_CON_PVM_WE | 
                                                       SWITCH_CONTROL_CAL_MOS_WE);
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
                                        Str_Value  );
    }
    
    //Disable the AD5560 Chip
    VI_DIAGS().RegWrite(mypins,AD5560_DPS_REG1, AD5560_DPS_REG1_SW_INH_WE);
    
    //Restore the default situation
    SetCalibrationRelay(
            mypins,
            (VIS72::VI::VIS72_CALIBRATION_RELAYS)
            (
                VIS72::VI::REL_CON_GRP1_SNS |
                VIS72::VI::REL_CON_GRP2_SNS |
                VIS72::VI::REL_CON_GRP3_SNS |
                VIS72::VI::REL_CON_RES_1_KOHM 
            ),
            false );
    

    if (XMLPARAM_isPMVI2 == true)
    {
        //Force THCtl 0V (NoAlarm) -> Force THCtl 1V (Kelvin High) -> Force THCtl 0V (NoAlarm) -> Force THCtl -1V (Kelvin High) -> Force THCtl 0V (NoAlarm)
        //Recommended from David Leip: Connect THCtl HF to ground and HS to voltage, connect THCtl HF to DPS HF, THCtl HS to DPS HS, Force from THCtl Vsource
        DCVSelectMode(SELECT_PARALLEL);
        DCVSelectFirstPins(mypins);
        
        //Reset AD5560
        VI_DIAGS().RegWrite(mypins, RESET_AD5560, RESET_AD5560_RESET_WE | RESET_AD5560_RESET);
        //Wait until Reset is Done
        VI.SetTimeout(0.2);
        if (VI.Wait(mypins).AnyEqual(true))
        {   
            utl_IPinMLIter pinIter(UTL_GetInternalPinML(mypins).Begin());
            DLOG::DLogFailMessage( (*pinIter).GetBoardSlot(), (*pinIter).GetBoardChannel(), 0, "A timeout occured" , "");
        }

        //Enable the Kelvin Alarm on 
        VI_DIAGS().RegWrite(mypins,AD5560_ALARM_REG,AD5560_ALARM_REG_DIS_DUTALM_WE);
        //Program AD5560 DPS V(Fin DAC) 0V
        //FORCEV2HEX(0V) = ((unsigned int)((((0V + 2.5)/(22.5)) * 0xFFFF) + 0.5))
        VI_DIAGS().RegWrite(mypins, AD5560_FIN_DAC_X1, 0x1C72);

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

        DcvPmu* gpmu = new DcvPmu();        

        //now run trough all the boardpins sequential
        for( int i = 0; i < number_of_slots; ++i )
        {
            UTL::PinML myParallelPerBoardPins = perBoardPins[i];
            utl_IPinMLIter pinIter(UTL_GetInternalPinML(myParallelPerBoardPins).Begin());
            FloatM1D measPassFailPerSlot(myParallelPerBoardPins.GetNumPins(), 0);

            int slot = (*pinIter).GetBoardSlot();
            int gpmu_slot = getTHCtlForSlot(slot);        

            // init the THCTL pmu
            gpmu->init(gpmu_slot);    

            //1. Place the DPS channel/s in Hi-Z (HW_INH disables the DPS output stage)
            VI.Gate(myParallelPerBoardPins, VI_GATE_OFF_HIZ);

            //THCtl Force 0V
            gpmu->force(gpmu_slot, 1, 0.0, 16, 0.2, 0.1, DcvPmu::ForceVoltage);

            //2. K9 VHS_BHS, K10 VHS_VHF, K15 VLF_GND, K12 VLS_VLF, K14 VLF_BLF, K23 BHF_BLF
            UTL_SYSTEMDIAG::SetRelay(gpmu_slot, "VHS_BHS_N", true); // K009
            UTL_SYSTEMDIAG::SetRelay(gpmu_slot, "VHS_VHF_N", true); // K010
            UTL_SYSTEMDIAG::SetRelay(gpmu_slot, "O_VLS_VLF_N", true); // K012
            UTL_SYSTEMDIAG::SetRelay(gpmu_slot, "R_VLF_BLF", true); // K014
            UTL_SYSTEMDIAG::SetRelay(gpmu_slot, "R_VLF_GND", true); // K015
            UTL_SYSTEMDIAG::SetRelay(gpmu_slot, "R_BHF_BLF", true); // K023

            //3. Connect DPS HF to cal bus HF to THCtl HF, HS to cal but HS to THCtl HS
            //Connect LoopBack Relay to the Calbus
            //K002_C0_G0_B0(DPS_CON_CAL, CAL_MOS: Connect the Force pin to the Calbus (SYS_FRC))
            VI_DIAGS().RegWrite(myParallelPerBoardPins, SWITCH_CONTROL, SWITCH_CONTROL_CAL_MOS_WE | SWITCH_CONTROL_CAL_MOS);    

            //K001(REL_CON_CAL_FRC), K010_B0(REL_CON_CAL_FRC), U003_C0_G0_B0(REL_PVM_BYPASS), 
            //U006_B0; S1 & S4(REL_CON_GRP1_SNS, REL_CON_CAL_SNS)
            //K011(REL_CON_CAL_SNS)
            SetBoardRelay(myParallelPerBoardPins, (VIS72::VI::VIS72_BOARD_RELAYS)( VIS72::VI::REL_PVM_BYPASS ), true);
            SetCalibrationRelay(
                                myParallelPerBoardPins,
                                (VIS72::VI::VIS72_CALIBRATION_RELAYS)
                                (
                                 VIS72::VI::REL_CON_GRP1_SNS |
                                 VIS72::VI::REL_CON_GRP2_SNS |
                                 VIS72::VI::REL_CON_GRP3_SNS |
                                 VIS72::VI::REL_CON_CAL_FRC |
                                 VIS72::VI::REL_CON_CAL_SNS | 
                                 VIS72::VI::REL_CON_BHF_SHF | 
                                 VIS72::VI::REL_CON_BHS_SHS
                                 ),
                                true );        

            //Open Force-sense switch (Sw11)
            VI_DIAGS().RegWrite(myParallelPerBoardPins, AD5560_DPS_REG2, AD5560_DPS_REG2_INT10K_WE);
            //Wait switch to be closed
            TIME.Wait(0.001); // 1 milli seconds 

            //4. Force a voltage lower than OSALM setting
            //Activate DAC value for the force
            gpmu->gate_on(gpmu_slot, 1);
            TIME.Wait(0.001); // 1 milli seconds 

            // PMVI2: Check register status
            if (XMLPARAM_isPMVI2 == true)
            {
                PinMLIter pinIter = myParallelPerBoardPins.Begin();
                int ptr = 0;
                for ( ; !pinIter.End(); ++pinIter, ++ptr)
                {
                    int chan = (*UTL_GetInternalPinML(*pinIter).Begin()).GetBoardChannel();
                    if (chan < 32) 
                    {
                        Alarm_Mask_L = (1 << chan);
                        Alarm_Mask_H = 0;
                    }
                    if (chan > 31 &&  chan < 40)
                    {
                        Alarm_Mask_L = 0;
                        Alarm_Mask_H = (1 << (chan-32));
                    }
                    if (chan > 39)
                    {
                        Alarm_Mask_L = (1 << (chan-40));
                        Alarm_Mask_H = 0;
                    }
                    
                    //Check DPS Alarms
                    PinM examinePin(*pinIter);
                    measResult = VI_DIAGS().RegRead(examinePin, DPS_ALARM_1,0);
                    if ((measResult[SITE_1][0] & Alarm_Mask_L)  != 0)
                    {
                        measPassFailPerSlot[SITE_1][ptr]=1.0; //Fail
                        cmd.str("");
                        cmd << "Initial DPS_ALARM1 Failed:" << std::hex << measResult[SITE_1][0];
                        DLOG::DLogFailMessage( slot, chan, 0, cmd.str().c_str() , "");
                    }
                    measResult = VI_DIAGS().RegRead(examinePin, DPS_ALARM_2,0);
                    if ((measResult[SITE_1][0] & Alarm_Mask_H) != 0)
                    {
                        measPassFailPerSlot[SITE_1][ptr]=1.0; //Fail
                        cmd.str("");
                        cmd << "Initial DPS_ALARM2 Failed:" << std::hex << measResult[SITE_1][0];
                        DLOG::DLogFailMessage( slot, chan, 0, cmd.str().c_str() , "");
                    }
                    //Read Alarm Status out of AD5560
                    VI_DIAGS().RegWrite(examinePin, READ_HW_REGISTER, READ_HW_REGISTER_ADDR_WE | AD5560_ALARM_STATUS);
                    VI.SetTimeout(0.2);
                    if (VI.Wait(examinePin).AnyEqual(true))
                    {
                        DLOG::DLogFailMessage( slot, chan, 0, "A timeout occured" , "");
                    }
            
                    measResult = VI_DIAGS().RegRead(examinePin, AD5560_ALARM_STATUS,0xFFC0);
                    if ((measResult[SITE_1][0] & 0xFFC0) != 0xFFC0)
                    {
                        measPassFailPerSlot[SITE_1][ptr]=1.0; //Fail
                        cmd.str("");
                        cmd << "Initial AD5560_ALARM_STATUS Failed:" << std::hex << measResult[SITE_1][0];
                        DLOG::DLogFailMessage( slot, chan, 0, cmd.str().c_str() , "");
                    }
                }
            }

            // gate off THCtl for forcing 1V
            gpmu->gate_off(gpmu_slot, 1);
            TIME.Wait(0.001); // 1 milli seconds

            //5. Force 1V
            //Force a voltage above OSALM setting
            //Activate DAC value for the force
            gpmu->force(gpmu_slot, 1, 1.0, 16, 0.2, 0.1, DcvPmu::ForceVoltage);
            gpmu->gate_on(gpmu_slot, 1);
            TIME.Wait(0.001); // 1 milli seconds 

            // PMVI2: Check register status
            if (XMLPARAM_isPMVI2 == true)
            {
                PinMLIter pinIter = myParallelPerBoardPins.Begin();
                int ptr = 0;
                for ( ; !pinIter.End(); ++pinIter, ++ptr)
                {
                    int chan = (*UTL_GetInternalPinML(*pinIter).Begin()).GetBoardChannel();
                    if (chan < 32) 
                    {
                        Alarm_Mask_L = (1 << chan);
                        Alarm_Mask_H = 0;
                    }
                    if (chan > 31 &&  chan < 40)
                    {
                        Alarm_Mask_L = 0;
                        Alarm_Mask_H = (1 << (chan-32));
                    }
                    if (chan > 39)
                    {
                        Alarm_Mask_L = (1 << (chan-40));
                        Alarm_Mask_H = 0;
                    }
                    
                    //Check DPS Alarms
                    PinM examinePin(*pinIter);
                    measResult = VI_DIAGS().RegRead(examinePin, DPS_ALARM_1, Alarm_Mask_L);
                    if ((measResult[SITE_1][0] & Alarm_Mask_L)  != Alarm_Mask_L)
                    {
                        measPassFailPerSlot[SITE_1][ptr]=1.0; //Fail
                        cmd.str("");
                        cmd << "Kelvin(1V) DPS_ALARM1 Failed:" << std::hex << measResult[SITE_1][0];
                        DLOG::DLogFailMessage( slot, chan, 0, cmd.str().c_str() , "");
                    }
                    measResult = VI_DIAGS().RegRead(examinePin, DPS_ALARM_2, Alarm_Mask_H);
                    if ((measResult[SITE_1][0] & Alarm_Mask_H) != Alarm_Mask_H)
                    {
                        measPassFailPerSlot[SITE_1][ptr]=1.0; //Fail
                        cmd.str("");
                        cmd << "Kelvin(1V) DPS_ALARM2 Failed:" << std::hex << measResult[SITE_1][0];
                        DLOG::DLogFailMessage( slot, chan, 0, cmd.str().c_str() , "");
                    }
                    //Read Alarm Status out of AD5560
                    VI_DIAGS().RegWrite(examinePin, READ_HW_REGISTER, READ_HW_REGISTER_ADDR_WE | AD5560_ALARM_STATUS);
                    VI.SetTimeout(0.2);
                    if (VI.Wait(examinePin).AnyEqual(true))
                    {
                        DLOG::DLogFailMessage( slot, chan, 0, "A timeout occured" , "");
                    }

                    measResult = VI_DIAGS().RegRead(examinePin, AD5560_ALARM_STATUS,0xCFC0);
                    if ((measResult[SITE_1][0] & 0xFFC0) != 0xCFC0)
                    {
                        measPassFailPerSlot[SITE_1][ptr]=1.0; //Fail
                        cmd.str("");
                        cmd << "Kelvin(1V) AD5560_ALARM_STATUS Failed:" << std::hex << measResult[SITE_1][0];
                        DLOG::DLogFailMessage( slot, chan, 0, cmd.str().c_str() , "");
                    }
                }

                //*********** Clear the Alarms with alarm still present ************
                
                //Clear the Alarms but not the condition
                VI_DIAGS().RegWrite(myParallelPerBoardPins, READ_HW_REGISTER, READ_HW_REGISTER_ADDR_WE | AD5560_ALARM_STATUS_CLEAR);
                
                pinIter = myParallelPerBoardPins.Begin();
                ptr = 0;
                for ( ; !pinIter.End(); ++pinIter, ++ptr)
                {
                    int chan = (*UTL_GetInternalPinML(*pinIter).Begin()).GetBoardChannel();
                    if (chan < 32) 
                    {
                        Alarm_Mask_L = (1 << chan);
                        Alarm_Mask_H = 0;
                    }
                    if ((chan > 31) &&  (chan < 40))
                    {
                        Alarm_Mask_L = 0;
                        Alarm_Mask_H = (1 << (chan-32));
                    }
                    if (chan > 39)
                    {
                        Alarm_Mask_L = (1 << (chan-40));
                        Alarm_Mask_H = 0;
                    }
                    
                    //Check DPS Alarms
                    PinM examinePin(*pinIter);
                    measResult = VI_DIAGS().RegRead(examinePin, DPS_ALARM_1, Alarm_Mask_L);
                    if ((measResult[SITE_1][0] & Alarm_Mask_L)  != Alarm_Mask_L)
                    {
                        measPassFailPerSlot[SITE_1][ptr]=1.0; //Fail
                        cmd.str("");
                        cmd << "Kelvin 1(1V) DPS_ALARM1 Failed:" << std::hex << measResult[SITE_1][0];
                        DLOG::DLogFailMessage( slot, chan, 0, cmd.str().c_str() , "");
                    }
                    measResult = VI_DIAGS().RegRead(examinePin, DPS_ALARM_2, Alarm_Mask_H);
                    if ((measResult[SITE_1][0] & Alarm_Mask_H) != Alarm_Mask_H)
                    {
                        measPassFailPerSlot[SITE_1][ptr]=1.0; //Fail
                        cmd.str("");
                        cmd << "Kelvin 1(1V) DPS_ALARM2 Failed:" << std::hex << measResult[SITE_1][0];
                        DLOG::DLogFailMessage( slot, chan, 0, cmd.str().c_str() , "");
                    }
                    //Read Alarm Status out of AD5560
                    VI_DIAGS().RegWrite(examinePin, READ_HW_REGISTER, READ_HW_REGISTER_ADDR_WE | AD5560_ALARM_STATUS);
                    VI.SetTimeout(0.2);
                    if (VI.Wait(examinePin).AnyEqual(true))
                    {
                        DLOG::DLogFailMessage( slot, chan, 0, "A timeout occured" , "");
                    }

                    measResult = VI_DIAGS().RegRead(examinePin, AD5560_ALARM_STATUS, 0xCFC0);
                    if ((measResult[SITE_1][0] & 0xFFC0) != 0xCFC0)
                    {
                        measPassFailPerSlot[SITE_1][ptr]=1.0; //Fail
                        cmd.str("");
                        cmd << "Kelvin 1(1V) AD5560_ALARM_STATUS Failed:" << std::hex << measResult[SITE_1][0];
                        DLOG::DLogFailMessage( slot, chan, 0, cmd.str().c_str() , "");
                    }
                }
            }

            // gate off THCtl for forcing 0V
            gpmu->gate_off(gpmu_slot, 1);
            TIME.Wait(0.001); // 1 milli seconds

            //6. Force 0V
            //Force a voltage lower than OSALM setting
            //Activate DAC value for the force
            gpmu->force(gpmu_slot, 1, 0.0, 16, 0.2, 0.1, DcvPmu::ForceVoltage);
            gpmu->gate_on(gpmu_slot, 1);
            TIME.Wait(0.001); // 1 milli seconds 
            // PMVI2: Check register status
            if (XMLPARAM_isPMVI2 == true)
            {
                PinMLIter pinIter = myParallelPerBoardPins.Begin();
                int ptr = 0;
                for ( ; !pinIter.End(); ++pinIter, ++ptr)
                {
                    int chan = (*UTL_GetInternalPinML(*pinIter).Begin()).GetBoardChannel();
                    if (chan < 32) 
                    {
                        Alarm_Mask_L = (1 << chan);
                        Alarm_Mask_H = 0;
                    }
                    if ((chan > 31) &&  (chan < 40))
                    {
                        Alarm_Mask_L = 0;
                        Alarm_Mask_H = (1 << (chan-32));
                    }
                    if (chan > 39)
                    {
                        Alarm_Mask_L = (1 << (chan-40));
                        Alarm_Mask_H = 0;
                    }
                    
                    //Check DPS Alarms
                    PinM examinePin(*pinIter);
                    measResult = VI_DIAGS().RegRead(examinePin, DPS_ALARM_1,0);
                    if ((measResult[SITE_1][0] & Alarm_Mask_L)  != 0)
                    {
                        measPassFailPerSlot[SITE_1][ptr]=1.0; //Fail
                        cmd.str("");
                        cmd << "No Alarm(1V->0V) DPS_ALARM1 Failed:" << std::hex << measResult[SITE_1][0];
                        DLOG::DLogFailMessage( slot, chan, 0, cmd.str().c_str() , "");
                    }
                    measResult = VI_DIAGS().RegRead(examinePin, DPS_ALARM_2,0);
                    if ((measResult[SITE_1][0] & Alarm_Mask_H) != 0)
                    {
                        measPassFailPerSlot[SITE_1][ptr]=1.0; //Fail
                        cmd.str("");
                        cmd << "No Alarm(1V->0V) DPS_ALARM2 Failed:" << std::hex << measResult[SITE_1][0];
                        DLOG::DLogFailMessage( slot, chan, 0, cmd.str().c_str() , "");
                    }
                    //Read Alarm Status out of AD5560
                    VI_DIAGS().RegWrite(examinePin, READ_HW_REGISTER, READ_HW_REGISTER_ADDR_WE | AD5560_ALARM_STATUS);
                    VI.SetTimeout(0.2);
                    if (VI.Wait(examinePin).AnyEqual(true))
                    {
                        DLOG::DLogFailMessage( slot, chan, 0, "A timeout occured" , "");
                    }
                    measResult = VI_DIAGS().RegRead(examinePin, AD5560_ALARM_STATUS, 0xDFC0);
                    //Only the Latched Alarm is still present
                    if ((measResult[SITE_1][0] & 0xFFC0) != 0xDFC0)
                    {
                        measPassFailPerSlot[SITE_1][ptr]=1.0; //Fail
                        cmd.str("");
                        cmd << "No Alarm(1V->0V) AD5560_ALARM_STATUS Failed:" << std::hex << measResult[SITE_1][0];
                        DLOG::DLogFailMessage( slot, chan, 0, cmd.str().c_str() , "");
                    }
                }

                //***************** Clear the Alarms  *******************************
                
                //Clear the Alarms but not the condition
                VI_DIAGS().RegWrite(myParallelPerBoardPins, READ_HW_REGISTER, READ_HW_REGISTER_ADDR_WE | AD5560_ALARM_STATUS_CLEAR);
                
                pinIter = myParallelPerBoardPins.Begin();
                ptr = 0;
                for ( ; !pinIter.End(); ++pinIter, ++ptr)
                {
                    int chan = (*UTL_GetInternalPinML(*pinIter).Begin()).GetBoardChannel();
                    if (chan < 32) 
                    {
                        Alarm_Mask_L = (1 << chan);
                        Alarm_Mask_H = 0;
                    }
                    if ((chan > 31) &&  (chan < 40))
                    {
                        Alarm_Mask_L = 0;
                        Alarm_Mask_H = (1 << (chan-32));
                    }
                    if (chan > 39)
                    {
                        Alarm_Mask_L = (1 << (chan-40));
                        Alarm_Mask_H = 0;
                    }
                    
                    //Check DPS Alarms
                    PinM examinePin(*pinIter);
                    measResult = VI_DIAGS().RegRead(examinePin, DPS_ALARM_1,0);
                    if ((measResult[SITE_1][0] & Alarm_Mask_L)  != 0)
                    {
                        measPassFailPerSlot[SITE_1][ptr]=1.0; //Fail
                        cmd.str("");
                        cmd << "No Alarm 1(1V->0V) DPS_ALARM1 Failed:" << std::hex << measResult[SITE_1][0];
                        DLOG::DLogFailMessage( slot, chan, 0, cmd.str().c_str() , "");
                    }
                    measResult = VI_DIAGS().RegRead(examinePin, DPS_ALARM_2,0);
                    if ((measResult[SITE_1][0] & Alarm_Mask_H) != 0)
                    {
                        measPassFailPerSlot[SITE_1][ptr]=1.0; //Fail
                        cmd.str("");
                        cmd << "No Alarm 1(1V->0V) DPS_ALARM2 Failed:" << std::hex << measResult[SITE_1][0];
                        DLOG::DLogFailMessage( slot, chan, 0, cmd.str().c_str() , "");
                    }
                    //Read Alarm Status out of AD5560
                    VI_DIAGS().RegWrite(examinePin, READ_HW_REGISTER, READ_HW_REGISTER_ADDR_WE | AD5560_ALARM_STATUS);
                    VI.SetTimeout(0.2);
                    if (VI.Wait(examinePin).AnyEqual(true))
                    {
                        cmd << "A timeout occured";   
                        DLOG::DLogFailMessage( slot, chan, 0, cmd.str().c_str() , "");
                    }
                    measResult = VI_DIAGS().RegRead(examinePin, AD5560_ALARM_STATUS,0xFFC0);
                    if ((measResult[SITE_1][0] & 0xFFC0) != 0xFFC0)
                    {
                        measPassFailPerSlot[SITE_1][ptr]=1.0; //Fail
                        cmd.str("");
                        cmd << "No Alarm 1(1V->0V) AD5560_ALARM_STATUS Failed:" << std::hex << measResult[SITE_1][0];
                        DLOG::DLogFailMessage(slot, chan, 0, cmd.str().c_str() , "");
                    }
                }
            }

            // gate off THCtl for forcing -1V
            gpmu->gate_off(gpmu_slot, 1);
            TIME.Wait(0.001); // 1 milli seconds

            //7. Force -1V
            //Force a voltage above OSALM setting
            //Activate DAC value for the force
            gpmu->force(gpmu_slot, 1, -1.0, 16, 0.2, 0.1, DcvPmu::ForceVoltage);
            gpmu->gate_on(gpmu_slot, 1);
            TIME.Wait(0.001); // 1 milli seconds 
            // PMVI2: Check register status
            if (XMLPARAM_isPMVI2 == true)
            {
                PinMLIter pinIter = myParallelPerBoardPins.Begin();
                int ptr = 0;
                for ( ; !pinIter.End(); ++pinIter, ++ptr)
                {
                    int chan = (*UTL_GetInternalPinML(*pinIter).Begin()).GetBoardChannel();
                    if (chan < 32) 
                    {
                        Alarm_Mask_L = (1 << chan);
                        Alarm_Mask_H = 0;
                    }
                    if (chan > 31 &&  chan < 40)
                    {
                        Alarm_Mask_L = 0;
                        Alarm_Mask_H = (1 << (chan-32));
                    }
                    if (chan > 39)
                    {
                        Alarm_Mask_L = (1 << (chan-40));
                        Alarm_Mask_H = 0;
                    }
                    
                    //Check DPS Alarms
                    PinM examinePin(*pinIter);
                    measResult = VI_DIAGS().RegRead(examinePin, DPS_ALARM_1, Alarm_Mask_L);
                    if ((measResult[SITE_1][0] & Alarm_Mask_L)  != Alarm_Mask_L)
                    {
                        measPassFailPerSlot[SITE_1][ptr]=1.0; //Fail
                        cmd.str("");
                        cmd << "Kelvin(-1V) DPS_ALARM1 Failed:" << std::hex << measResult[SITE_1][0];
                        DLOG::DLogFailMessage( slot, chan, 0, cmd.str().c_str() , "");
                    }
                    measResult = VI_DIAGS().RegRead(examinePin, DPS_ALARM_2, Alarm_Mask_H);
                    if ((measResult[SITE_1][0] & Alarm_Mask_H) != Alarm_Mask_H)
                    {
                        measPassFailPerSlot[SITE_1][ptr]=1.0; //Fail
                        cmd.str("");
                        cmd << "Kelvin(-1V) DPS_ALARM2 Failed:" << std::hex << measResult[SITE_1][0];
                        DLOG::DLogFailMessage( slot, chan, 0, cmd.str().c_str() , "");
                    }
                    //Read Alarm Status out of AD5560
                    VI_DIAGS().RegWrite(examinePin, READ_HW_REGISTER, READ_HW_REGISTER_ADDR_WE | AD5560_ALARM_STATUS);
                    VI.SetTimeout(0.2);
                    if (VI.Wait(examinePin).AnyEqual(true))
                    {
                        DLOG::DLogFailMessage( slot, chan, 0, "A timeout occured" , "");
                    }

                    measResult = VI_DIAGS().RegRead(examinePin, AD5560_ALARM_STATUS,0xCFC0);
                    if ((measResult[SITE_1][0] & 0xFFC0) != 0xCFC0)
                    {
                        measPassFailPerSlot[SITE_1][ptr]=1.0; //Fail
                        cmd.str("");
                        cmd << "Kelvin(-1V) AD5560_ALARM_STATUS Failed:" << std::hex << measResult[SITE_1][0];
                        DLOG::DLogFailMessage( slot, chan, 0, cmd.str().c_str() , "");
                    }
                }

                //*********** Clear the Alarms with alarm still present ************
                
                //Clear the Alarms but not the condition
                VI_DIAGS().RegWrite(myParallelPerBoardPins, READ_HW_REGISTER, READ_HW_REGISTER_ADDR_WE | AD5560_ALARM_STATUS_CLEAR);
                
                pinIter = myParallelPerBoardPins.Begin();
                ptr = 0;
                for ( ; !pinIter.End(); ++pinIter, ++ptr)
                {
                    int chan = (*UTL_GetInternalPinML(*pinIter).Begin()).GetBoardChannel();
                    if (chan < 32) 
                    {
                        Alarm_Mask_L = (1 << chan);
                        Alarm_Mask_H = 0;
                    }
                    if ((chan > 31) &&  (chan < 40))
                    {
                        Alarm_Mask_L = 0;
                        Alarm_Mask_H = (1 << (chan-32));
                    }
                    if (chan > 39)
                    {
                        Alarm_Mask_L = (1 << (chan-40));
                        Alarm_Mask_H = 0;
                    }
                    
                    //Check DPS Alarms
                    PinM examinePin(*pinIter);
                    measResult = VI_DIAGS().RegRead(examinePin, DPS_ALARM_1, Alarm_Mask_L);
                    if ((measResult[SITE_1][0] & Alarm_Mask_L)  != Alarm_Mask_L)
                    {
                        measPassFailPerSlot[SITE_1][ptr]=1.0;             //Fail
                        cmd.str("");
                        cmd << "Kelvin 1(-1V) DPS_ALARM1 Failed:" << std::hex << measResult[SITE_1][0];
                        DLOG::DLogFailMessage( slot, chan, 0, cmd.str().c_str() , "");
                    }
                    measResult = VI_DIAGS().RegRead(examinePin, DPS_ALARM_2, Alarm_Mask_H);
                    if ((measResult[SITE_1][0] & Alarm_Mask_H) != Alarm_Mask_H)
                    {
                        measPassFailPerSlot[SITE_1][ptr]=1.0; //Fail
                        cmd.str("");
                        cmd << "Kelvin 1(-1V) DPS_ALARM2 Failed:" << std::hex << measResult[SITE_1][0];
                        DLOG::DLogFailMessage( slot, chan, 0, cmd.str().c_str() , "");
                    }
                    //Read Alarm Status out of AD5560
                    VI_DIAGS().RegWrite(examinePin, READ_HW_REGISTER, READ_HW_REGISTER_ADDR_WE | AD5560_ALARM_STATUS);
                    VI.SetTimeout(0.2);
                    if (VI.Wait(examinePin).AnyEqual(true))
                    {
                        DLOG::DLogFailMessage( slot, chan, 0, "A timeout occured" , "");
                    }

                    measResult = VI_DIAGS().RegRead(examinePin, AD5560_ALARM_STATUS, 0xCFC0);
                    if ((measResult[SITE_1][0] & 0xFFC0) != 0xCFC0)
                    {
                        measPassFailPerSlot[SITE_1][ptr]=1.0; //Fail
                        cmd.str("");
                        cmd << "Kelvin 1(-1V) AD5560_ALARM_STATUS Failed:" << std::hex << measResult[SITE_1][0];
                        DLOG::DLogFailMessage( slot, chan, 0, cmd.str().c_str() , "");
                    }
                }
            }

            // gate off THCtl for forcing 0V
            gpmu->gate_off(gpmu_slot, 1);
            TIME.Wait(0.001); // 1 milli seconds

            //8. Force 0V
            //Force a voltage lower than OSALM setting
            //Activate DAC value for the force
            gpmu->force(gpmu_slot, 1, 0.0, 16, 0.2, 0.1, DcvPmu::ForceVoltage);
            gpmu->gate_on(gpmu_slot, 1);
            TIME.Wait(0.001); 
            // PMVI2: Check register status
            if (XMLPARAM_isPMVI2 == true)
            {
                PinMLIter pinIter = myParallelPerBoardPins.Begin();
                int ptr = 0;
                for ( ; !pinIter.End(); ++pinIter, ++ptr)
                {
                    int chan = (*UTL_GetInternalPinML(*pinIter).Begin()).GetBoardChannel();
                    if (chan < 32) 
                    {
                        Alarm_Mask_L = (1 << chan);
                        Alarm_Mask_H = 0;
                    }
                    if ((chan > 31) &&  (chan < 40))
                    {
                        Alarm_Mask_L = 0;
                        Alarm_Mask_H = (1 << (chan-32));
                    }
                    if (chan > 39)
                    {
                        Alarm_Mask_L = (1 << (chan-40));
                        Alarm_Mask_H = 0;
                    }
                    
                    //Check DPS Alarms
                    PinM examinePin(*pinIter);
                    measResult = VI_DIAGS().RegRead(examinePin, DPS_ALARM_1,0);
                    if ((measResult[SITE_1][0] & Alarm_Mask_L)  != 0)
                    {
                        measPassFailPerSlot[SITE_1][ptr]=1.0; //Fail
                        cmd.str("");
                        cmd << "No Alarm(-1V->0V) DPS_ALARM1 Failed:" << std::hex << measResult[SITE_1][0];
                        DLOG::DLogFailMessage( slot, chan, 0, cmd.str().c_str() , "");
                    }
                    measResult = VI_DIAGS().RegRead(examinePin, DPS_ALARM_2,0);
                    if ((measResult[SITE_1][0] & Alarm_Mask_H) != 0)
                    {
                        measPassFailPerSlot[SITE_1][ptr]=1.0; //Fail
                        cmd.str("");
                        cmd << "No Alarm(-1V->0V) DPS_ALARM2 Failed:" << std::hex << measResult[SITE_1][0];
                        DLOG::DLogFailMessage( slot, chan, 0, cmd.str().c_str() , "");
                    }
                    //Read Alarm Status out of AD5560
                    VI_DIAGS().RegWrite(examinePin, READ_HW_REGISTER, READ_HW_REGISTER_ADDR_WE | AD5560_ALARM_STATUS);
                    VI.SetTimeout(0.2);
                    if (VI.Wait(examinePin).AnyEqual(true))
                    {
                        DLOG::DLogFailMessage( slot, chan, 0, "A timeout occured" , "");
                    }
                    measResult = VI_DIAGS().RegRead(examinePin, AD5560_ALARM_STATUS, 0xDFC0);
                    //Only the Latched Alarm is still present
                    if ((measResult[SITE_1][0] & 0xFFC0) != 0xDFC0)
                    {
                        measPassFailPerSlot[SITE_1][ptr]=1.0; //Fail
                        cmd.str("");
                        cmd << "No Alarm(-1V->0V) AD5560_ALARM_STATUS Failed:" << std::hex << measResult[SITE_1][0];
                        DLOG::DLogFailMessage( slot, chan, 0, cmd.str().c_str() , "");
                    }
                }

                //***************** Clear the Alarms  *******************************
                
                //Clear the Alarms but not the condition
                VI_DIAGS().RegWrite(myParallelPerBoardPins, READ_HW_REGISTER, READ_HW_REGISTER_ADDR_WE | AD5560_ALARM_STATUS_CLEAR);
                
                //Wait until Alarm detected
                LTXC::Cosmos::MicroSecDelay::wait(10000); //stable wait, but could be optimized

                pinIter = myParallelPerBoardPins.Begin();
                ptr = 0;
                for ( ; !pinIter.End(); ++pinIter, ++ptr)
                {
                    int chan = (*UTL_GetInternalPinML(*pinIter).Begin()).GetBoardChannel();
                    if (chan < 32) 
                    {
                        Alarm_Mask_L = (1 << chan);
                        Alarm_Mask_H = 0;
                    }
                    if ((chan > 31) &&  (chan < 40))
                    {
                        Alarm_Mask_L = 0;
                        Alarm_Mask_H = (1 << (chan-32));
                    }
                    if (chan > 39)
                    {
                        Alarm_Mask_L = (1 << (chan-40));
                        Alarm_Mask_H = 0;
                    }
                    
                    //Check DPS Alarms
                    PinM examinePin(*pinIter);
                    measResult = VI_DIAGS().RegRead(examinePin, DPS_ALARM_1,0);
                    if ((measResult[SITE_1][0] & Alarm_Mask_L)  != 0)
                    {
                        measPassFailPerSlot[SITE_1][ptr]=1.0; //Fail
                        cmd.str("");
                        cmd << "No Alarm 1(-1V->0V) DPS_ALARM1 Failed:" << std::hex << measResult[SITE_1][0];
                        DLOG::DLogFailMessage( slot, chan, 0, cmd.str().c_str() , "");
                    }
                    measResult = VI_DIAGS().RegRead(examinePin, DPS_ALARM_2,0);
                    if ((measResult[SITE_1][0] & Alarm_Mask_H) != 0)
                    {
                        measPassFailPerSlot[SITE_1][ptr]=1.0; //Fail
                        cmd.str("");
                        cmd << "No Alarm 1(-1V->0V) DPS_ALARM2 Failed:" << std::hex << measResult[SITE_1][0];
                        DLOG::DLogFailMessage( slot, chan, 0, cmd.str().c_str() , "");
                    }
                    //Read Alarm Status out of AD5560
                    VI_DIAGS().RegWrite(examinePin, READ_HW_REGISTER, READ_HW_REGISTER_ADDR_WE | AD5560_ALARM_STATUS);
                    VI.SetTimeout(0.2);
                    if (VI.Wait(examinePin).AnyEqual(true))
                    {
                        cmd << "A timeout occured";   
                        DLOG::DLogFailMessage( slot, chan, 0, cmd.str().c_str() , "");
                    }
                    measResult = VI_DIAGS().RegRead(examinePin, AD5560_ALARM_STATUS,0xFFC0);
                    if ((measResult[SITE_1][0] & 0xFFC0) != 0xFFC0)
                    {
                        measPassFailPerSlot[SITE_1][ptr]=1.0; //Fail
                        cmd.str("");
                        cmd << "No Alarm 1(-1V->0V) AD5560_ALARM_STATUS Failed:" << std::hex << measResult[SITE_1][0];
                        DLOG::DLogFailMessage(slot, chan, 0, cmd.str().c_str() , "");
                    }
                }
            }

            SetBoardRelay(myParallelPerBoardPins, (VIS72::VI::VIS72_BOARD_RELAYS)( VIS72::VI::REL_PVM_BYPASS ), false);
            SetCalibrationRelay(
                                myParallelPerBoardPins,
                                (VIS72::VI::VIS72_CALIBRATION_RELAYS)
                                (
                                 VIS72::VI::REL_CON_GRP1_SNS |
                                 VIS72::VI::REL_CON_GRP2_SNS |
                                 VIS72::VI::REL_CON_GRP3_SNS |
                                 VIS72::VI::REL_CON_CAL_FRC |
                                 VIS72::VI::REL_CON_CAL_SNS | 
                                 VIS72::VI::REL_CON_BHF_SHF | 
                                 VIS72::VI::REL_CON_BHS_SHS
                                 ),
                                false );  
            VI_DIAGS().RegWrite(myParallelPerBoardPins, SWITCH_CONTROL, SWITCH_CONTROL_CAL_MOS_WE);

            //Restore the relays and force 0V
            gpmu->force(gpmu_slot, 1, 0.0, 16, 0.2, 0.1, DcvPmu::ForceVoltage);
            gpmu->gate_off(gpmu_slot, 1);

            UTL_SYSTEMDIAG::SetRelay(gpmu_slot, "VHS_BHS_N", false); // K009
            UTL_SYSTEMDIAG::SetRelay(gpmu_slot, "VHS_VHF_N", false); // K010
            UTL_SYSTEMDIAG::SetRelay(gpmu_slot, "O_VLS_VLF_N", false); // K012
            UTL_SYSTEMDIAG::SetRelay(gpmu_slot, "R_VLF_BLF", false); // K014
            UTL_SYSTEMDIAG::SetRelay(gpmu_slot, "R_VLF_GND", false); // K015
            UTL_SYSTEMDIAG::SetRelay(gpmu_slot, "R_BHF_BLF", false); // K023

            // reinit the gpmu to get it in a default save state
            gpmu->init(gpmu_slot);

            dlogPassed &= logMultiPinsResult(
                                             myParallelPerBoardPins,
                                             testId_KelvimAlarm_THCTL,
                                             measPassFailPerSlot,
                                             0,
                                             0,
                                             DLOG::DLOG_SCALE_NONE,
                                             DLOG::DLOG_UNIT_NONE,
                                             "DPS Kelvin Alarm Checker Set With OSD Levels 1.0V & -1.0V From THCTL, Clear With OSD Level 0.0V From THCTL"  );
        }
        if (nullptr != gpmu)
            delete gpmu;  
    } //if ((enableKelvinAlarm == 1) || (XMLPARAM_isPMVI2 == true))

    // restore calibration values
    WriteDefaultCalToHardware();
    
    return (dlogPassed) ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}
