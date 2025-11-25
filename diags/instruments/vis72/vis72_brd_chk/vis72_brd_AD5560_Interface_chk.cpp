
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
/// \file     vis72_brd_AD5560_Interface_chk.cpp
/// \brief    Test the serial interface between the DPS_FPGA and the AD5560 devices:
///           Check write to different registers as group or single channel
///           Check read data out of the AD5560 chips as group or single channel. 
///
/////////////////////////////////////////////////////////////////////////////////////

#include <iostream>
#include "vis72_brd_AD5560_Interface_chk.h"
#include <string>
#include <sstream>

using namespace LTXC;
using namespace LTXC::DCVAPI;
using namespace LTXC::PHX_VIS72::SEG1::HAWK;

/**
 * RunTask is the "meat" of the vis72 diagnostic task.  This is where measurements are made,
 * and results are datalogged.
 *
 * @return single PASS/FAIL result of the task
 */
LTXC::DCVAPI::DiagStatus vis72_brd_AD5560_Interface_chk::RunTask()
{
    
    //necessary for variable STD_Log comment
    std::ostringstream cmd;
    std::ostringstream failCmd;
    cmd << "AD5560 Interface Checker";
    
    bool dlogPassed(true);
    bool retrieveXmlParams( true );
    IntM1D Single_Data;
    UTL::PinML mypins = UTL_VOID;
    int AD5560_Reset_Val[80] = {0x0000, //0x400 NOP Register
                            0x0200, //0x0000, //0x404 SYS_CTRL
                            0x0010, //0x408 DPS_REG1 (Current Clamp Enable))
                            0x0980, //0x0000, //0x40C DPS_REG2
                            0x0000, //0x410 COMP_REG1
                            0x0110, //0x414 COMP_REG2
                            0x0400, //0x0000, //0x418 ALARM_REG
                            0x0000, //0x41C DIAG_REG
                            0x1C70, //0x8000, //0x420 FIN_DAC_X1
                            0xE0C7, //0xFFFF, //0x424 FIN_DAC_M
                            0x8F97, //0x8000, //0x428 FIN_DAC_C
                            0x2891, //0x8000, //0x42C OFFSET_DAC_X
                            0x1FFF, //0x430 OSD_DAC_X
                            0x0000, //0x434 CLL_DAC_X1
                            0xE0C7, //0xFFFF, //0x438 CLL_DAC_M
                            0x8F97, //0x8000, //0x43C CLL_DAC_C
                            0xFFFF, //0x440 CLH_DAC_X1
                            0xE0C7, //0x444 CLH_DAC_M
                            0x8F97, //0x448 CLH_DAC_C
                            0x0000, //0x44C CPL_DAC_X1_5UA
                            0xFFFF, //0x450 CPL_DAC_M_5UA
                            0x8000, //0x454 CPL_DAC_C_5UA
                            0x0000, //0x458 CPL_DAC_X1_25UA
                            0xFFFF, //0x45C CPL_DAC_M_25UA
                            0x8000, //0x460 CPL_DAC_C_25UA
                            0x0000, //0x464 CPL_DAC_X1_250UA
                            0xFFFF, //0x468 CPL_DAC_M_250UA
                            0x8000, //0x46C CPL_DAC_C_250UA
                            0x0000, //0x470 CPL_DAC_X1_2_5MA
                            0xFFFF, //0x474 CPL_DAC_M_2_5MA
                            0x8000, //0x478 CPL_DAC_C_2_5MA
                            0x0000, //0x47C CPL_DAC_X1_25MA
                            0xFFFF, //0x480 CPL_DAC_M_25MA
                            0x8000, //0x484 CPL_DAC_C_25MA
                            0x0000, //0x488 CPL_DAC_X1_EXT_R2
                            0xFFFF, //0x48C CPL_DAC_M_X1_EXT_R2
                            0x8000, //0x490 CPL_DAC_C_X1_EXT_R2
                            0x0000, //0x494 CPL_DAC_X1_EXT_R1
                            0xFFFF, //0x498 CPL_DAC_M_X1_EXT_R1
                            0x8000, //0x49C CPL_DAC_C_X1_EXT_R1
                            0xFFFF, //0x4A0 CPH_DAC_X1_5UA
                            0xFFFF, //0x4A4 CPH_DAC_M_5UA
                            0x8000, //0x4A8 CPH_DAC_C_5UA
                            0xFFFF, //0x4AC CPH_DAC_X1_25UA
                            0xFFFF, //0x4B0 CPH_DAC_M_25UA
                            0x8000, //0x4B4 CPH_DAC_C_25UA
                            0xFFFF, //0x4B8 CPH_DAC_X1_250UA
                            0xFFFF, //0x4BC CPH_DAC_M_250UA
                            0x8000, //0x4C0 CPH_DAC_C_250UA
                            0xFFFF, //0x4C4 CPH_DAC_X1_2_5MA
                            0xFFFF, //0x4C8 CPH_DAC_M_2_5MA
                            0x8000, //0x4CC CPH_DAC_C_2_5MA
                            0xFFFF, //0x4D0 CPH_DAC_X1_25MA
                            0xFFFF, //0x4D4 CPH_DAC_M_25MA
                            0x8000, //0x4D8 CPH_DAC_C_25MA
                            0xFFFF, //0x4DC CPH_DAC_X1_EXT_R2
                            0xFFFF, //0x4E0 CPH_DAC_M_X1_EXT_R2
                            0x8000, //0x4E4 CPH_DAC_C_X1_EXT_R2
                            0xFFFF, //0x4E8 CPH_DAC_X1_X1_EXT_R2
                            0xFFFF, //0x4EC CPH_DAC_M_X1_EXT_R2
                            0x8000, //0x4F0 CPH_DAC_C_X1_EXT_R2
                            0x3333, //0x4F4 DGS_DAC
                            0x0000, //0x4F8 RAMP_END_CODE
                            0x0001, //0x4FC RAMP_STEP_SIZE
                            0x0001, //0x500 RCLK_DIV
                            0x0000, //0x504 ENABLE_RAMP
                            0x0000, //0x508 INT_RAMP
                            0xFFC0, //0x50C ALARM_STATUS (This is not the default value)
                            0xFFF0, //0x510 ALARM_STATUS_CLEAR  (This is not the default value)
                            0x0000, //0x514 CPL_DAC_X1
                            0xE0C7, //0xFFFF, //0x518 CPL_DAC_M
                            0x8F97, //0x8000, //0x51C CPL_DAC_C
                            0xFFFF, //0x520 CPH_DAC_X1
                            0xE0C7, //0xFFFF, //0x524 CPH_DAC_M
                            0x8F97, //0x8000  //0x528 CPH_DAC_C
    };


    /* Parameters which are retrieved from the XML file */
    int     XMLPARAM_tnStart;
    int     XMLPARAM_tnEnd;
    int     XMLPARAM_nrErrorLogs;

    retrieveXmlParams &= DiagSupportAPI::GetCharParameter("TN_START",XMLPARAM_tnStart );
    retrieveXmlParams &= DiagSupportAPI::GetCharParameter("TN_END",XMLPARAM_tnEnd );
    retrieveXmlParams &= DiagSupportAPI::GetCharParameter("TN_MAX_ERRORS",XMLPARAM_nrErrorLogs );

    DLOG::DLogTestTitle("AD5560 Interface Checker",  XMLPARAM_tnStart, XMLPARAM_tnEnd);
   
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
    // Create array for the Number of Fails counter to log
    FloatM1D numberOfFailsToLog(DCVTaskPins().GetNumPins(), XMLPARAM_nrErrorLogs );

    DCVSelectMode(SELECT_PARALLEL);
    DCVSelectFirstPins(mypins);

    //Change some values from the reset value.
    //Disable the shadow update
    VI_DIAGS().RegWrite(mypins, READ_HW_REGISTER, READ_HW_REGISTER_BLK_SHADOW_UPDATE_WE | READ_HW_REGISTER_BLK_SHADOW_UPDATE);
    //Enable the shadow update
    VI_DIAGS().RegWrite(mypins, READ_HW_REGISTER, READ_HW_REGISTER_BLK_SHADOW_UPDATE_WE);
    //
    VI_DIAGS().RegWrite(mypins,AD5560_FIN_DAC_X1, 0x1234);
    VI_DIAGS().RegWrite(mypins,AD5560_FIN_DAC_M, 0x1111);
    VI_DIAGS().RegWrite(mypins,AD5560_FIN_DAC_C, 0x2222);
    VI_DIAGS().RegWrite(mypins,AD5560_OFFSET_DAC_X, 0x1234);

    //Reset AD5560
    LTXC::Cosmos::MicroSecDelay::wait(10000); //stable wait, but could be optimized

    VI_DIAGS().RegWrite(mypins, RESET_AD5560, RESET_AD5560_RESET_WE | RESET_AD5560_RESET);
    
    //Wait until DPS Ready
    VI.SetTimeout(0.02);
    if (VI.Wait(mypins).AnyEqual(true))
    {
        utl_IPinMLIter pinIter(UTL_GetInternalPinML(mypins).Begin());
        DLOG::DLogFailMessage( (*pinIter).GetBoardSlot(), (*pinIter).GetBoardChannel(), 0, "A timeout occured" , "");
    }

    //Verify updated shadows
    DCVSelectMode(SELECT_SERIAL);
    while(DCVSelectNextPins(mypins))
    {
        for (int Register=0; Register<0x4B; Register++)
        {
            Single_Data=VI_DIAGS().RegRead(mypins, (AD5560_NOP + (Register*4)), AD5560_Reset_Val[Register]);
            
            if (Single_Data[SITE_1][0] != AD5560_Reset_Val[Register])
            {
                measPassFail[SITE_1][GetPinMLIndex(mypins[0])]=1.0;             //Fail
                if (numberOfFailsToLog[SITE_1][GetPinMLIndex(mypins[0])] > 0)
                {
                    failCmd.str("");
                    failCmd << "Reset Channel:" << mypins[0].GetName() << std::hex;
                    failCmd << "  Test Address:" << (AD5560_NOP + (Register*4));
                    failCmd << "  Expected Data:" << AD5560_Reset_Val[Register];
                    failCmd << "  Actual Data:" << Single_Data[SITE_1][0];
                    utl_IPinMLIter pinIter(UTL_GetInternalPinML(mypins).Begin());
                    DLOG::DLogFailMessage( (*pinIter).GetBoardSlot(), (*pinIter).GetBoardChannel(), 0, failCmd.str().c_str() , "");

                    --numberOfFailsToLog[SITE_1][GetPinMLIndex(mypins[0])];
                }
            }
        }
    }

    //Check Stability
    DCVSelectMode(SELECT_SERIAL);
    while(DCVSelectNextPins(mypins))
    {
        utl_IPinMLIter pinIter(UTL_GetInternalPinML(mypins).Begin());
        int const slot((*pinIter).GetBoardSlot());
        int const chan((*pinIter).GetBoardChannel());
        for (int loop=0; loop<10; loop++)
        {
            VI_DIAGS().RegWrite(mypins,AD5560_OFFSET_DAC_X, loop);                             //Send data to the AD5560
            Single_Data = VI_DIAGS().RegRead(mypins, AD5560_OFFSET_DAC_X, loop);
            if (Single_Data[SITE_1][0] != loop)
            {
                measPassFail[SITE_1][GetPinMLIndex(mypins[0])]=1.0;             //Fail
                failCmd.str("");              
                failCmd << "1 Loop:" << loop;
                failCmd << "  Actual Data:" << Single_Data[SITE_1][0];
                DLOG::DLogFailMessage( slot, chan, 0, cmd.str().c_str() , "");
            }
            VI_DIAGS().RegWrite(mypins,READ_HW_REGISTER, READ_HW_REGISTER_ADDR_WE | AD5560_OFFSET_DAC_X); //Read Data Back Out of AD5560
            Single_Data = VI_DIAGS().RegRead(mypins,AD5560_OFFSET_DAC_X, loop);
            if (Single_Data[SITE_1][0] != loop)
            {
                measPassFail[SITE_1][GetPinMLIndex(mypins[0])]=1.0;             //Fail
                failCmd.str(""); 
                failCmd << "2 Loop:" << loop;
                failCmd << "  Actual Data:" << Single_Data[SITE_1][0];
                DLOG::DLogFailMessage( slot, chan, 0, cmd.str().c_str() , "");
            }
        }
    }

    DCVSelectMode(SELECT_PARALLEL);
    DCVSelectFirstPins(mypins);
    //Set default value in AD5560 register
    VI_DIAGS().RegWrite(mypins, AD5560_FIN_DAC_X1, 0x0000);
    //Disable the shadow update
    VI_DIAGS().RegWrite(mypins, READ_HW_REGISTER, READ_HW_REGISTER_BLK_SHADOW_UPDATE_WE | READ_HW_REGISTER_BLK_SHADOW_UPDATE);
    //Write to the AD5560
    VI_DIAGS().RegWrite(mypins, AD5560_FIN_DAC_X1, 0x2891);

    DCVSelectMode(SELECT_SERIAL);
    while(DCVSelectNextPins(mypins))
    {
        Single_Data=VI_DIAGS().RegRead(mypins, AD5560_FIN_DAC_X1, 0x0);
        if (Single_Data[SITE_1][0] != 0x0000)
        {
            measPassFail[SITE_1][GetPinMLIndex(mypins[0])]=1.0;             //Fail
            if (numberOfFailsToLog[SITE_1][GetPinMLIndex(mypins[0])] > 0)
            {
                failCmd.str(""); 
                failCmd << "1 Channel:" << mypins[0].GetName() << std::hex;
                failCmd << "  Test Address:" << AD5560_FIN_DAC_X1;
                failCmd << "  Expected Data: 0x00000000 ";
                failCmd << "  Actual Data:" << Single_Data[SITE_1][0];
                utl_IPinMLIter pinIter(UTL_GetInternalPinML(mypins).Begin());
                DLOG::DLogFailMessage( (*pinIter).GetBoardSlot(), (*pinIter).GetBoardChannel(), 0, cmd.str().c_str() , "");
                --numberOfFailsToLog[SITE_1][GetPinMLIndex(mypins[0])];
            }
        }
    }

    DCVSelectMode(SELECT_PARALLEL);
    DCVSelectFirstPins(mypins);

    //Enable Shadow Update
    VI_DIAGS().RegWrite(mypins, READ_HW_REGISTER, READ_HW_REGISTER_BLK_SHADOW_UPDATE_WE);

    //Read the registers out of the AD5560 devices
    VI_DIAGS().RegWrite(mypins, READ_HW_REGISTER, READ_HW_REGISTER_ADDR_WE | AD5560_FIN_DAC_X1);

    //Verify updated shadows
    DCVSelectMode(SELECT_SERIAL);
    while(DCVSelectNextPins(mypins))
    {
        Single_Data=VI_DIAGS().RegRead(mypins, AD5560_FIN_DAC_X1, 0x2891);
        if (Single_Data[SITE_1][0] != 0x2891)
        {
            measPassFail[SITE_1][GetPinMLIndex(mypins[0])]=1.0;             //Fail
            if (numberOfFailsToLog[SITE_1][GetPinMLIndex(mypins[0])] > 0)
            {
                failCmd.str(""); 
                failCmd << "2 Channel:" << mypins[0].GetName() << std::hex;
                failCmd << "  Test Address:" << AD5560_FIN_DAC_X1;
                failCmd << "  Expected Data: 0x00002891 ";
                failCmd << "  Actual Data:" << Single_Data[SITE_1][0];
                utl_IPinMLIter pinIter(UTL_GetInternalPinML(mypins).Begin());
                DLOG::DLogFailMessage( (*pinIter).GetBoardSlot(), (*pinIter).GetBoardChannel(), 0, cmd.str().c_str() , "");

                --numberOfFailsToLog[SITE_1][GetPinMLIndex(mypins[0])];
            }
        }
    }

    IntS address(AD5560_FIN_DAC_X1);
    IntS value(0x6);

    //std::cout << "Parallel selection: " << std::endl;
    DCVSelectMode(SELECT_PARALLEL);
    while(DCVSelectNextPins(mypins))
    {
        VI_DIAGS().RegWrite(mypins, address, value);
        IntM1D results = VI_DIAGS().RegRead(mypins, address);

        for (int i=0; i<mypins.GetNumPins(); i++)
        {
            //DCVSelectNextPins(mypins);
            if (results[i] != value)
            {
                measPassFail[SITE_1][GetPinMLIndex(mypins[i])]=1.0;             //Fail
                if (numberOfFailsToLog[SITE_1][GetPinMLIndex(mypins[i])] > 0)
                {
                    failCmd.str("");
                    failCmd << "3 Channel:" << mypins[i].GetName() << std::hex;
                    failCmd << "  Test Address:" << AD5560_FIN_DAC_X1;
                    failCmd << "  Expected Data: "<< value;
                    failCmd << "  Actual Data:"<< results[i];
                    utl_IPinMLIter pinIter(UTL_GetInternalPinML(mypins).Begin());
                    DLOG::DLogFailMessage( (*pinIter).GetBoardSlot(), (*pinIter).GetBoardChannel(), 0, cmd.str().c_str() , "");

                    --numberOfFailsToLog[SITE_1][GetPinMLIndex(mypins[i])];
                }
           }
        }
    }

    //std::cout << "Even/Odd selection: " << std::endl;
    value = 7;
    DCVSelectMode(SELECT_EVEN_ODD);
    while(DCVSelectNextPins(mypins))
    {
        //If only one odd channel is selected this channel is selected with the DCVSelectFirstPins(mypins) command
        //and then the memory must not be written
        if (((*UTL_GetInternalPinML(mypins).Begin()).GetBoardChannel() % 2) == 0)
        {
            VI_DIAGS().RegWrite(mypins, address, 7);
        }
        else VI_DIAGS().RegWrite(mypins, address, 8);
    }

    //std::cout << "Parallel selection: " << std::endl;
    DCVSelectMode(SELECT_PARALLEL);
    DCVSelectNextPins(mypins);

    IntM1D results = VI_DIAGS().RegRead(mypins, address);

    //std::cout << "Serial selection: " << std::endl;
    DCVSelectMode(SELECT_SERIAL);
    int ptr=0;
    while(DCVSelectNextPins(mypins))
    {
        if (((*UTL_GetInternalPinML(mypins).Begin()).GetBoardChannel() % 2) == 0)
        {
            value = 7; //Even Channel
        }
        else
        {
            value = 8; //Odd Channel
        }

        if (results[ptr] != value)
        {
            measPassFail[SITE_1][GetPinMLIndex(mypins[0])]=1.0;             //Fail
            if (numberOfFailsToLog[SITE_1][GetPinMLIndex(mypins[0])] > 0)
            {
                failCmd.str("");
                failCmd << "4 Channel:" << mypins[0].GetName() << std::hex;
                failCmd << "  Test Address:" << AD5560_FIN_DAC_X1;
                failCmd << "  Expected Data: "<< value;
                failCmd << "  Actual Data:"<< results[ptr];
                utl_IPinMLIter pinIter(UTL_GetInternalPinML(mypins).Begin());
                DLOG::DLogFailMessage( (*pinIter).GetBoardSlot(), (*pinIter).GetBoardChannel(), 0, cmd.str().c_str() , "");

                --numberOfFailsToLog[SITE_1][GetPinMLIndex(mypins[0])];
            }
       }
        ptr++;
    }

    DCVSelectMode(SELECT_SERIAL);
    while(DCVSelectNextPins(mypins))
    {
        int loop=1;
        //Clear Register
        VI_DIAGS().RegWrite(mypins, AD5560_DPS_REG1, 0xFFFF0000);
        LTXC::Cosmos::MicroSecDelay::wait(1000); // wait for 1ms
        //Single_Data=VI_DIAGS().RegRead(mypins, AD5560_DPS_REG1);
        while(loop)
        {
            Single_Data=VI_DIAGS().RegRead(mypins, AD5560_DPS_REG1);
            if (Single_Data[SITE_1][0] != 0x0000)
            {
                measPassFail[SITE_1][GetPinMLIndex(mypins[0])]=1.0;             //Fail
                if (numberOfFailsToLog[SITE_1][GetPinMLIndex(mypins[0])] > 0)
                {
                    failCmd.str("");
                    failCmd << "5 Channel:" << mypins[0].GetName() << std::hex;
                    failCmd << "  Loop:" << loop;
                    failCmd << "  Test Address:" << AD5560_DPS_REG1;
                    failCmd << "  Expected Data: 0x00000000 ";
                    failCmd << "  Actual Data:" << Single_Data[SITE_1][0];
                    utl_IPinMLIter pinIter(UTL_GetInternalPinML(mypins).Begin());
                    DLOG::DLogFailMessage( (*pinIter).GetBoardSlot(), (*pinIter).GetBoardChannel(), 0, cmd.str().c_str() , "");
                    --numberOfFailsToLog[SITE_1][GetPinMLIndex(mypins[0])];
                }
            }
            //Read the registers out of the AD5560 devices
            VI_DIAGS().RegWrite(mypins, READ_HW_REGISTER, READ_HW_REGISTER_ADDR_WE | AD5560_DPS_REG1);
            loop--;
        }

        //Enable Clamp
        VI_DIAGS().RegWrite(mypins, AD5560_DPS_REG1, AD5560_DPS_REG1_CLEN_WE | AD5560_DPS_REG1_CLEN);
        loop=1;
        while(loop)
        {
            Single_Data=VI_DIAGS().RegRead(mypins, AD5560_DPS_REG1);
            if (Single_Data[SITE_1][0] != AD5560_DPS_REG1_CLEN)
            {
                measPassFail[SITE_1][GetPinMLIndex(mypins[0])]=1.0;             //Fail
                if (numberOfFailsToLog[SITE_1][GetPinMLIndex(mypins[0])] > 0)
                {
                    failCmd.str("");
                    failCmd << "6 Channel:" << mypins[0].GetName() << std::hex;
                    failCmd << "  Loop:" << loop;
                    failCmd << "  Test Address:" << AD5560_DPS_REG1;
                    failCmd << "  Expected Data:"<< AD5560_DPS_REG1_CLEN;
                    failCmd << "  Actual Data:" << Single_Data[SITE_1][0];
                    utl_IPinMLIter pinIter(UTL_GetInternalPinML(mypins).Begin());
                    DLOG::DLogFailMessage( (*pinIter).GetBoardSlot(), (*pinIter).GetBoardChannel(), 0, cmd.str().c_str() , "");
                    --numberOfFailsToLog[SITE_1][GetPinMLIndex(mypins[0])];
                }
            }
            //Read the register out of the AD5560 devices
            VI_DIAGS().RegWrite(mypins, READ_HW_REGISTER, READ_HW_REGISTER_ADDR_WE | AD5560_DPS_REG1);
            loop--;
        }

        //Change Current Range
        VI_DIAGS().RegWrite(mypins, AD5560_DPS_REG1, AD5560_DPS_REG1_I_WE | (0x1<<AD5560_DPS_REG1_I_OFFSET));
        loop=1;
        while(loop)
        {
            Single_Data=VI_DIAGS().RegRead(mypins, AD5560_DPS_REG1);
            if (Single_Data[SITE_1][0] != ((0x1<<AD5560_DPS_REG1_I_OFFSET) | AD5560_DPS_REG1_CLEN))
            {
                measPassFail[SITE_1][GetPinMLIndex(mypins[0])]=1.0;             //Fail
                if (numberOfFailsToLog[SITE_1][GetPinMLIndex(mypins[0])] > 0)
                {
                    failCmd.str("");
                    failCmd << "7 Channel:" << mypins[0].GetName() << std::hex;
                    failCmd << "  Loop:" << loop;
                    failCmd << "  Test Address:" << AD5560_DPS_REG1;
                    failCmd << "  Expected Data:"<< ((0x1<<AD5560_DPS_REG1_I_OFFSET) | AD5560_DPS_REG1_CLEN);
                    failCmd << "  Actual Data:" << Single_Data[SITE_1][0];
                    utl_IPinMLIter pinIter(UTL_GetInternalPinML(mypins).Begin());
                    DLOG::DLogFailMessage( (*pinIter).GetBoardSlot(), (*pinIter).GetBoardChannel(), 0, cmd.str().c_str() , "");
                    --numberOfFailsToLog[SITE_1][GetPinMLIndex(mypins[0])];
                }
            }
            //Read the registers out of the AD5560 devices
            VI_DIAGS().RegWrite(mypins, READ_HW_REGISTER, READ_HW_REGISTER_ADDR_WE | AD5560_DPS_REG1);
            loop--;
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
                                    cmd  );

    // restore calibration values
    WriteDefaultCalToHardware();
            
    return (dlogPassed) ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}
