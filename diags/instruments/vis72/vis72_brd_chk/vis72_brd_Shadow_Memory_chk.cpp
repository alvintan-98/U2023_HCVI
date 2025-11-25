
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
/// \file     vis72_brd_Shadow_Memory_chk.cpp
/// \brief    Test the shadow registers in the DPS FPGA. 
///           This module also check the Segbus interface.
///
/////////////////////////////////////////////////////////////////////////////////////

#include <iostream>
#include <iomanip>
#include "vis72_brd_Shadow_Memory_chk.h"

using namespace LTXC;
using namespace LTXC::DCVAPI;
using namespace LTXC::PHX_VIS72::SEG1::HAWK;

/**
 * RunTask is the "meat" of the vis72 diagnostic task.  This is where measurements are made,
 * and results are datalogged.
 *
 * @return single PASS/FAIL result of the task
 */
LTXC::DCVAPI::DiagStatus vis72_brd_Shadow_Memory_chk::RunTask()
{
    bool dlogPassed(true);
    bool retrieveXmlParams( true );
    IntM1D Single_Data;
    std::ostringstream Str_Value;
    std::ostringstream failCmd;
    UTL::PinML mypins = UTL_VOID;

    /* Parameters which are retrieved from the XML file */
    int     XMLPARAM_tnStart;
    int     XMLPARAM_tnEnd;
    int     XMLPARAM_nrErrorLogs;

    retrieveXmlParams &= DiagSupportAPI::GetCharParameter("TN_START",XMLPARAM_tnStart );
    retrieveXmlParams &= DiagSupportAPI::GetCharParameter("TN_END",XMLPARAM_tnEnd );
    retrieveXmlParams &= DiagSupportAPI::GetCharParameter("TN_MAX_ERRORS",XMLPARAM_nrErrorLogs );

    DLOG::DLogTestTitle("Shadow Memory Checker",  XMLPARAM_tnStart, XMLPARAM_tnEnd);
    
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

    DCVSelectMode(SELECT_PARALLEL);
    DCVSelectFirstPins(mypins);
    //Set Value in the shadow register (AD5560)
    VI_DIAGS().RegWrite(mypins, AD5560_FIN_DAC_X1, 0x2891);
    VI_DIAGS().RegWrite(mypins, AD5560_FIN_DAC_M, 0x8000);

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
        Single_Data=VI_DIAGS().RegRead(mypins, AD5560_FIN_DAC_X1);

        if (Single_Data[SITE_1][0] != 0x00002891)
        {
            measPassFail[SITE_1][GetPinMLIndex(mypins[0])]=1.0;             //Fail
            if (numberOfFailsToLog[SITE_1][GetPinMLIndex(mypins[0])] > 0)
            {
                int slot = (*UTL_GetInternalPinML(mypins).Begin()).GetBoardSlot();    
                //std::cout << "Channel:" << mypins[0].GetName();
                failCmd.str("");
                failCmd << "  Test Address:";
                failCmd << std::hex << std::setfill('0');
                failCmd << "0x" << std::setw(8) << AD5560_FIN_DAC_X1;
                DLOG::DLogFailMessage( slot, 0, 0, failCmd.str().c_str(), "");
                
                failCmd.str("");
                failCmd << "  Expected Data: 0x00002891  Actual Data:";
                failCmd.str("");
                failCmd << "0x" << std::setw(8) << Single_Data[SITE_1][0];
                DLOG::DLogFailMessage( slot, 0, 0, failCmd.str().c_str(), "");

                --numberOfFailsToLog[SITE_1][GetPinMLIndex(mypins[0])];
            }
        }
    }

    DCVSelectMode(SELECT_PARALLEL);
    DCVSelectFirstPins(mypins);
    //Clear Registers
    VI_DIAGS().RegWrite(mypins, DPS_MEASURE_CONFIG, 0xFFFF0000);
    VI_DIAGS().RegWrite(mypins, DPS_SETTLING_DELAY, 0xFFFF0000);

    DCVSelectMode(SELECT_SERIAL);
    while(DCVSelectNextPins(mypins))
    {
        Single_Data=VI_DIAGS().RegRead(mypins, DPS_MEASURE_CONFIG);

        if (Single_Data[SITE_1][0] != 0x0)
        {
            measPassFail[SITE_1][GetPinMLIndex(mypins[0])]=1.0;             //Fail
            if (numberOfFailsToLog[SITE_1][GetPinMLIndex(mypins[0])] > 0)
            {
                int slot = (*UTL_GetInternalPinML(mypins).Begin()).GetBoardSlot();
                failCmd.str("");
                failCmd << "  Test Address:";
                failCmd.str("");
                failCmd << std::hex << std::setfill('0');
                failCmd << "0x" << std::setw(8) << DPS_MEASURE_CONFIG;
                DLOG::DLogFailMessage( slot, 0, 0, failCmd.str().c_str(), "");
                
                failCmd.str("");
                failCmd << "  Expected Data: 0x00000000  Actual Data:";
                failCmd << "0x" << std::setw(8) << Single_Data[SITE_1][0];
                DLOG::DLogFailMessage( slot, 0, 0, failCmd.str().c_str(), "");

                --numberOfFailsToLog[SITE_1][GetPinMLIndex(mypins[0])];
            }
        }
    }

    DCVSelectMode(SELECT_PARALLEL);
    DCVSelectFirstPins(mypins);
    //Set Value in the shadow register (AD5560)
    VI_DIAGS().RegWrite(mypins, DPS_MEASURE_CONFIG, DPS_MEASURE_CONFIG_SAMPLE_PERIOD_WE | 0xFF12);
    VI_DIAGS().RegWrite(mypins, DPS_SETTLING_DELAY, DPS_SETTLING_DELAY_DELAY_WE | 0x5533);

    DCVSelectMode(SELECT_SERIAL);
    while(DCVSelectNextPins(mypins))
    {
        Single_Data=VI_DIAGS().RegRead(mypins, DPS_MEASURE_CONFIG,0x12);

        if (Single_Data[SITE_1][0] != 0x00000012)
        {
            measPassFail[SITE_1][GetPinMLIndex(mypins[0])]=1.0;             //Fail
            if (numberOfFailsToLog[SITE_1][GetPinMLIndex(mypins[0])] > 0)
            {
                int slot = (*UTL_GetInternalPinML(mypins).Begin()).GetBoardSlot();
                failCmd.str("");
                failCmd << "  Test Address:";
                failCmd << std::hex << std::setfill('0');
                failCmd << "0x" << std::setw(8) << DPS_MEASURE_CONFIG;
                DLOG::DLogFailMessage( slot, 0, 0, failCmd.str().c_str(), "");
                
                failCmd.str("");
                failCmd << "  Expected Data: 0x00000012  Actual Data:";
                failCmd << "0x" << std::setw(8) << Single_Data[SITE_1][0];
                DLOG::DLogFailMessage( slot, 0, 0, failCmd.str().c_str(), "");

                --numberOfFailsToLog[SITE_1][GetPinMLIndex(mypins[0])];
            }
        }
    }

    DCVSelectMode(SELECT_SERIAL);
    while(DCVSelectNextPins(mypins))
    {
        Single_Data=VI_DIAGS().RegRead(mypins, DPS_SETTLING_DELAY,0x33);

        if (Single_Data[SITE_1][0] != 0x00000033)
        {
            measPassFail[SITE_1][GetPinMLIndex(mypins[0])]=1.0;             //Fail
            if (numberOfFailsToLog[SITE_1][GetPinMLIndex(mypins[0])] > 0)
            {
                int slot = (*UTL_GetInternalPinML(mypins).Begin()).GetBoardSlot();
                failCmd.str("");
                failCmd << "  Test Address:";
                failCmd << std::hex << std::setfill('0');
                failCmd << "0x" << std::setw(8) << DPS_MEASURE_CONFIG;
                DLOG::DLogFailMessage( slot, 0, 0, failCmd.str().c_str(), "");
                
                failCmd.str("");
                failCmd << "  Expected Data: 0x00000033  Actual Data:";
                failCmd << "0x" << std::setw(8) << Single_Data[SITE_1][0];
                DLOG::DLogFailMessage( slot, 0, 0, failCmd.str().c_str(), "");
                --numberOfFailsToLog[SITE_1][GetPinMLIndex(mypins[0])];
            }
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
                                    "Shadow Memory Checker"  );

    return (dlogPassed) ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}
