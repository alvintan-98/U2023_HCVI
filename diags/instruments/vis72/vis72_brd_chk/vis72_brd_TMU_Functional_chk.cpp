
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
/// \file     vis72_brd_TMU_Functional_chk.cpp
/// \brief    Test the Time Stamp functionality of the HAWK board in Low Bandwidth Mode. 
///           Test the Time Measurement functionality of the HAWK board in Low Bandwidth Mode. 
///           This tests the CPOH/CPOL connections between the AD5560 and the DPS FPGA.
///
/////////////////////////////////////////////////////////////////////////////////////

#include <iostream>
#include "testerbus/eventbus/EventFolder.h"
#include "vis72_brd_TMU_Functional_chk.h"

using namespace LTXC;
using namespace LTXC::Core;
using namespace LTXC::DCVAPI;
using namespace LTXC::PHX_VIS72::SEG1::HAWK;

/**
 * RunTask is the "meat" of the vis72 diagnostic task.  This is where measurements are made,
 * and results are datalogged.
 *
 * @return single PASS/FAIL result of the task
 */
LTXC::DCVAPI::DiagStatus vis72_brd_TMU_Functional_chk::RunTask()
{
    bool dlogPassed(true);
    bool retrieveXmlParams( true );
    IntM1D Single_Data;
    UTL::PinML mypins = UTL_VOID;
    //int Zero_Point;
    int ptr;
    IntM1D measResult;
    IntM2D Read_Data;

//  Default_Offset = 0x00008F97; //Force Offset (-2.5V)
//  Default_Gain = 0x0000E0C7;   //Force Gain (0.878)
    //Zero_Point = 0x00002891;     //Force 0V on the AD5560

    /* Parameters which are retrieved from the XML file */
    int     XMLPARAM_tnStart;
    int     XMLPARAM_tnEnd;
    int     XMLPARAM_nrErrorLogs;

    retrieveXmlParams &= DiagSupportAPI::GetCharParameter("TN_START",XMLPARAM_tnStart );
    retrieveXmlParams &= DiagSupportAPI::GetCharParameter("TN_END",XMLPARAM_tnEnd );
    retrieveXmlParams &= DiagSupportAPI::GetCharParameter("TN_MAX_ERRORS",XMLPARAM_nrErrorLogs );

    DLOG::DLogTestTitle("TMU Functional Checker",  XMLPARAM_tnStart, XMLPARAM_tnEnd);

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
    //Setup the DPS (AD5560) to generate a wave on the TMU/TSU.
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

    LTXC::Cosmos::MicroSecDelay::wait(2500000); //stable wait, but could be optimized

    //Disable the Clamps
    VI_DIAGS().RegWrite(mypins,AD5560_DPS_REG1, AD5560_DPS_REG1_I_WE | (0x4<<AD5560_DPS_REG1_I_OFFSET) |
                                                AD5560_DPS_REG1_CLEN_WE);
    
    //Wait switch to be closed
    LTXC::Cosmos::MicroSecDelay::wait(1000); //stable wait, but could be optimized
    //Enable the AD5560 Chip
    VI_DIAGS().RegWrite(mypins,AD5560_DPS_REG1, AD5560_DPS_REG1_SW_INH_WE | AD5560_DPS_REG1_SW_INH);

    //************************************************************************************************
    //Setup the TSU to do the measurement.
    //************************************************************************************************

    //Set the Comparator Levels
    VI_DIAGS().RegWrite(mypins,AD5560_CPL_DAC_X1, 0x000025A8);      //Comparator Low = 0.8V
    VI_DIAGS().RegWrite(mypins,AD5560_CPH_DAC_X1, 0x000037BD);      //Comparator High = 2.4V

    //Set the Comparatores on DUT Voltage
    VI_DIAGS().RegWrite(mypins,AD5560_DPS_REG1, AD5560_DPS_REG1_CMP_WE | (0x3<< AD5560_DPS_REG1_CMP_OFFSET));      //CMP=Compare DUT Voltage

    VI_DIAGS().RegWrite(mypins,AD5560_FIN_DAC_X1, 0x1C70); //Force 0V
    LTXC::Cosmos::MicroSecDelay::wait(1000); //stable wait, but could be optimized
    //Verify the CPOH/CPOL levels
    measResult = VI_DIAGS().RegRead(mypins, TSU_LB_MODE, TSU_LB_MODE_CPOH);
    for (ptr=0; ptr<mypins.GetNumPins(); ptr++)
    {
        //Check the Measure Mode
        if ((measResult[SITE_1][ptr] & (TSU_LB_MODE_CPOL | TSU_LB_MODE_CPOH)) != TSU_LB_MODE_CPOH)
        {
            measPassFail[SITE_1][GetPinMLIndex(mypins[ptr])]=1.0;
            if (numberOfFailsToLog[SITE_1][GetPinMLIndex(mypins[ptr])] > 0)
            {
                std::cout << "Comparator Error on 0.0V" << std::endl;
                std::cout << std::hex << "Actual Value:" << measResult[SITE_1][ptr] << std::endl;
                --numberOfFailsToLog[SITE_1][GetPinMLIndex(mypins[ptr])];
            }
        }
    }

    VI_DIAGS().RegWrite(mypins,AD5560_FIN_DAC_X1, 0x2EA4); //Force 1.6V
    LTXC::Cosmos::MicroSecDelay::wait(1000); //stable wait, but could be optimized
    //Verify the CPOH/CPOL levels
    measResult = VI_DIAGS().RegRead(mypins, TSU_LB_MODE, (TSU_LB_MODE_CPOL | TSU_LB_MODE_CPOH));
    for (ptr=0; ptr<mypins.GetNumPins(); ptr++)
    {
        //Check the Measure Mode
        if ((measResult[SITE_1][ptr] & (TSU_LB_MODE_CPOL | TSU_LB_MODE_CPOH)) != (TSU_LB_MODE_CPOL | TSU_LB_MODE_CPOH))
        {
            measPassFail[SITE_1][GetPinMLIndex(mypins[ptr])]=1.0;
            if (numberOfFailsToLog[SITE_1][GetPinMLIndex(mypins[ptr])] > 0)
            {
                std::cout << "Comparator Error on 1.6V" << std::endl;
                std::cout << std::hex << "Actual Value:" << measResult[SITE_1][ptr] << std::endl;
                --numberOfFailsToLog[SITE_1][GetPinMLIndex(mypins[ptr])];
            }
        }
    }

    VI_DIAGS().RegWrite(mypins,AD5560_FIN_DAC_X1, 0x40D7); //Force 3.2V
    LTXC::Cosmos::MicroSecDelay::wait(1000); //stable wait, but could be optimized
    //Verify the CPOH/CPOL levels
    measResult = VI_DIAGS().RegRead(mypins, TSU_LB_MODE, TSU_LB_MODE_CPOL);
    for (ptr=0; ptr<mypins.GetNumPins(); ptr++)
    {
        //Check the Measure Mode
        if ((measResult[SITE_1][ptr] & (TSU_LB_MODE_CPOL | TSU_LB_MODE_CPOH)) != TSU_LB_MODE_CPOL)
        {
            measPassFail[SITE_1][GetPinMLIndex(mypins[ptr])]=1.0;
            if (numberOfFailsToLog[SITE_1][GetPinMLIndex(mypins[ptr])] > 0)
            {
                std::cout << "Comparator Error on 3.2V" << std::endl;
                std::cout << std::hex << "Actual Value:" << measResult[SITE_1][ptr] << std::endl;
                --numberOfFailsToLog[SITE_1][GetPinMLIndex(mypins[ptr])];
            }
        }
    }

    for (ptr=0; ptr<mypins.GetNumPins(); ptr++)
    {
        int ptr1,Expected_Data;

        VI_DIAGS().RegWrite(mypins,AD5560_FIN_DAC_X1, 0x1C70);      //Force 0.0V
        VI_DIAGS().RegWrite(mypins[ptr],AD5560_FIN_DAC_X1, 0x40D7); //Force 3.2V
        LTXC::Cosmos::MicroSecDelay::wait(1000); //stable wait, but could be optimized
        measResult = VI_DIAGS().RegRead(mypins, TSU_LB_MODE, 0);
        for (ptr1=0; ptr1<mypins.GetNumPins(); ptr1++)
        {
            if (ptr1 == ptr) Expected_Data = TSU_LB_MODE_CPOL;
            else Expected_Data = TSU_LB_MODE_CPOH;

            //Check the Measure Mode
            if ((measResult[SITE_1][ptr1] & (TSU_LB_MODE_CPOL | TSU_LB_MODE_CPOH)) != Expected_Data)
            {
                measPassFail[SITE_1][GetPinMLIndex(mypins[ptr1])]=1.0;
                if (numberOfFailsToLog[SITE_1][GetPinMLIndex(mypins[ptr1])] > 0)
                {
                    std::cout << "Comparator Walking One No_" << ptr1 << std::endl;
                    std::cout << std::hex << "Expected Value:" << Expected_Data << std::endl;
                    std::cout << std::hex << "Actual Value:" << measResult[SITE_1][ptr1] << std::endl;
                    --numberOfFailsToLog[SITE_1][GetPinMLIndex(mypins[ptr1])];
                }
            }
        }
    }

    //***********************************************************************************************************
    //The next test used the source functionality to generate a wave on the AD5560. This wave is measured
    //with the TSU.
    //***********************************************************************************************************
    int No_Samples=10;

    DCVSelectMode(SELECT_PARALLEL);
    DCVSelectFirstPins(mypins);

    FloatM1D measFallTimeValue(mypins.GetNumPins());
    FloatM1D measLowTimeValue(mypins.GetNumPins());
    FloatM1D measRiseTimeValue(mypins.GetNumPins());
    FloatM1D measHighTimeValue(mypins.GetNumPins());
    FloatM1D measPeriodTimeValue(mypins.GetNumPins());

    VI_DIAGS().RegWrite(mypins,DDR_SOURCE_POINTER, 0x00000000);
    //Fill the memory with the wave 20 periods
    for (ptr=0; ptr<20; ptr++)
    {
        VI_DIAGS().RegWrite(mypins,SOURCE_MEMORY_DATA, 0x1C70);
        VI_DIAGS().RegWrite(mypins,SOURCE_MEMORY_DATA, 0x40D7);
    }

    //Clear Capture Memory
    VI_DIAGS().RegWrite(mypins,TSU_LB_ADDR, 0x00000000);
    for (ptr=0; ptr<20; ptr++)
    {
        VI_DIAGS().RegWrite(mypins,TSU_LB_MEM, 0x0);
    }

    //VI_DIAGS().RegWrite(mypins,WAVE_CONFIG, 0xFFFF0000);
    VI_DIAGS().RegWrite(mypins,WAVE_CONFIG, WAVE_CONFIG_START_WAVE_WE |
                                            WAVE_CONFIG_PRELOAD_WE |
                                            WAVE_CONFIG_LOOPCOUNT_WE);
    VI_DIAGS().RegWrite(mypins,WAVE_BUF_START, 0xFFFF0000);
    VI_DIAGS().RegWrite(mypins,WAVE_BUF_END, 0xFFFF0007);
    VI_DIAGS().RegWrite(mypins,FORCE_EVENTS_CONFIG, FORCE_EVENTS_CONFIG_EVNT1_EN_WE |
                                                    FORCE_EVENTS_CONFIG_EVNT1_NO_WE|
                                                    FORCE_EVENTS_CONFIG_EVNT_EN_WE | FORCE_EVENTS_CONFIG_EVNT_EN |
                                                    FORCE_EVENTS_CONFIG_EVNT_NO_WE | 0x8); //Set the Force Events to the internal timer
    //VI_DIAGS().RegWrite(mypins,FORCE_EVENTS_CONFIG, 0xFFFF0118);    //Set the Force Events to the internal timer

    VI_DIAGS().RegWrite(mypins,EVENT_TIMER, 25000);                //Set period on 1mS

    VI_DIAGS().RegWrite(mypins,AD5560_CPL_DAC_X1, 0x25A8);          //Comparator Level Low=0.8V
    VI_DIAGS().RegWrite(mypins,AD5560_CPH_DAC_X1, 0x37BD);          //Comparator Level High=2.4V
    //Setup the Capture in the TSU mode
    VI_DIAGS().RegWrite(mypins,TSU_LB_CSR, TSU_LB_CSR_RSRC_TYPE_WE | (0 << TSU_LB_CSR_RSRC_TYPE_OFFSET));           //the Fm_Start_Gate is the CPOH of his own channel
    VI_DIAGS().RegWrite(mypins,TSU_LB_MODE, TSU_LB_MODE_CHR_WE | TSU_LB_MODE_CHR |                                  //Enable All Edges
                                            TSU_LB_MODE_CHF_WE | TSU_LB_MODE_CHF |
                                            TSU_LB_MODE_CLF_WE | TSU_LB_MODE_CLF |
                                            TSU_LB_MODE_CLR_WE | TSU_LB_MODE_CLR |
                                            TSU_LB_MODE_REC_WE | (1 << TSU_LB_MODE_REC_OFFSET));                   //Start recording on the rising edge High Point
    VI_DIAGS().RegWrite(mypins,TSU_LB_REQ_SMPL, No_Samples);                                                       //Capture 10 samples
    VI_DIAGS().RegWrite(mypins,TSU_LB_CAPT_ADDR, 0x00000000);

    DCVSelectMode(SELECT_SERIAL);
    while(DCVSelectNextPins(mypins))
    {
        int PinIndex = (*UTL_GetInternalPinML(mypins).Begin()).GetBoardChannel() % 40;

        VI_DIAGS().RegWrite(mypins,TSU_LB_CSR, TSU_LB_CSR_RSRC_NUM_WE | (PinIndex << TSU_LB_CSR_RSRC_NUM_OFFSET));  //Select his last channel on this segment as trigger
    }

    DCVSelectMode(SELECT_PARALLEL);
    DCVSelectFirstPins(mypins);

    VI_DIAGS().RegWrite(mypins,TSU_LB_CSR, TSU_LB_CSR_EN_WE | (1 << TSU_LB_CSR_EN_OFFSET));         //Enable recording on trigger

    //Start the wave and capture the data
    VI_DIAGS().RegWrite(mypins,WAVE_CONFIG, WAVE_CONFIG_START_WAVE_WE | WAVE_CONFIG_START_WAVE);    //Start The Wave

    LTXC::Cosmos::MicroSecDelay::wait(100000); //stable wait, but could be optimized

    VI_DIAGS().RegWrite(mypins,EVENT_TIMER, 0);                                                     //Stop Free Running Timer
    //Stop The Wave
    VI_DIAGS().RegWrite(mypins,FORCE_EVENTS_CONFIG, FORCE_EVENTS_CONFIG_EVNT1_EN_WE |
                                                    FORCE_EVENTS_CONFIG_EVNT1_NO_WE|
                                                    FORCE_EVENTS_CONFIG_EVNT_EN_WE |
                                                    FORCE_EVENTS_CONFIG_EVNT_NO_WE);

    VI_DIAGS().RegWrite(mypins,WAVE_CONFIG, WAVE_CONFIG_START_WAVE_WE);                             //Stop The Wave

    VI_DIAGS().RegWrite(mypins,TSU_LB_CSR, TSU_LB_CSR_EN_WE | (0 << TSU_LB_CSR_EN_OFFSET));         //Stop recording manual

    DCVSelectMode(SELECT_PARALLEL);
    while(DCVSelectNextPins(mypins))
    {
        VI_DIAGS().RegWrite(mypins, TSU_LB_ADDR, 0x00000000);
        Read_Data = VI_DIAGS().HydrantRead(mypins, TSU_LB_MEM, No_Samples);                         //is the return a pointer to an array?
        for (int Pin_No = 0; Pin_No < mypins.GetNumPins(); Pin_No++)
        {
            //Check Edge Markers
            if ((Read_Data[SITE_1][Pin_No][0] & 0xF0000000) != 0x40000000)
            {
                measPassFail[SITE_1][Pin_No]=1.0;
                if (numberOfFailsToLog[SITE_1][Pin_No] > 0)
                {
                    std::cout << "Marker Error CHF Failed" << std::hex << Read_Data[SITE_1][Pin_No][0] << std::endl;
                    --numberOfFailsToLog[SITE_1][Pin_No];
                }
            }
            if ((Read_Data[SITE_1][Pin_No][1] & 0xF0000000) != 0x20000000)
            {
                measPassFail[SITE_1][Pin_No]=1.0;
                if (numberOfFailsToLog[SITE_1][Pin_No] > 0)
                {
                    std::cout << "Marker Error CLF Failed" << std::hex << Read_Data[SITE_1][Pin_No][1] << std::endl;
                    --numberOfFailsToLog[SITE_1][Pin_No];
                }
            }
            if ((Read_Data[SITE_1][Pin_No][2] & 0xF0000000) != 0x10000000)
            {
                measPassFail[SITE_1][Pin_No]=1.0;
                if (numberOfFailsToLog[SITE_1][Pin_No] > 0)
                {
                    std::cout << "Marker Error CLR Failed" << std::hex << Read_Data[SITE_1][Pin_No][2] << std::endl;
                    --numberOfFailsToLog[SITE_1][Pin_No];
                }
            }
            if ((Read_Data[SITE_1][Pin_No][3] & 0xF0000000) != 0x80000000)
            {
                measPassFail[SITE_1][Pin_No]=1.0;
                if (numberOfFailsToLog[SITE_1][Pin_No] > 0)
                {
                    std::cout << "Marker Error CHR Failed" << std::hex << Read_Data[SITE_1][Pin_No][3] << std::endl;
                    --numberOfFailsToLog[SITE_1][Pin_No];
                }
            }
            if ((Read_Data[SITE_1][Pin_No][4] & 0xF0000000) != 0x40000000)
            {
                measPassFail[SITE_1][Pin_No]=1.0;
                if (numberOfFailsToLog[SITE_1][Pin_No] > 0)
                {
                    std::cout << "Marker Error CHF Failed" << std::hex << Read_Data[SITE_1][Pin_No][4] << std::endl;
                    --numberOfFailsToLog[SITE_1][Pin_No];
                }
            }
            measFallTimeValue[SITE_1][Pin_No] = ((Read_Data[SITE_1][Pin_No][1] & 0xFFFFFFF) - (Read_Data[SITE_1][Pin_No][0] & 0xFFFFFFF)) * 20e-9;
            measLowTimeValue[SITE_1][Pin_No] = ((Read_Data[SITE_1][Pin_No][2] & 0xFFFFFFF) - (Read_Data[SITE_1][Pin_No][1] & 0xFFFFFFF)) * 20e-9;
            measRiseTimeValue[SITE_1][Pin_No] = ((Read_Data[SITE_1][Pin_No][3] & 0xFFFFFFF) - (Read_Data[SITE_1][Pin_No][2] & 0xFFFFFFF)) * 20e-9;
            measHighTimeValue[SITE_1][Pin_No] = ((Read_Data[SITE_1][Pin_No][4] & 0xFFFFFFF) - (Read_Data[SITE_1][Pin_No][3] & 0xFFFFFFF)) * 20e-9;
            measPeriodTimeValue[SITE_1][Pin_No] = ((Read_Data[SITE_1][Pin_No][4] & 0xFFFFFFF) - (Read_Data[SITE_1][Pin_No][0] & 0xFFFFFFF)) * 20e-9;
        }
    }
    //***********************************************************************************************************

    DCVSelectMode(SELECT_PARALLEL);
    DCVSelectFirstPins(mypins);
    
    if( using_sim )
    {
        measPassFail = 0;
    }
    dlogPassed &= logMultiPinsResult(
                                    mypins,
                                    testId,
                                    measPassFail,
                                    0,
                                    0,
                                    DLOG::DLOG_SCALE_NONE,
                                    DLOG::DLOG_UNIT_NONE,
                                    "TSU Functional Checker"  );

    testId = testId + 1;
    if( using_sim )
    {
        measFallTimeValue = 10e-6;
    }
    dlogPassed &= logMultiPinsResult(
                                    mypins,
                                    testId,
                                    measFallTimeValue,
                                    10e-6,
                                    3e-6,
                                    DLOG::DLOG_SCALE_MICRO,
                                    DLOG::DLOG_UNIT_SEC,
                                    "Fall Time"  );
    testId = testId + 1;
    if( using_sim )
    {
        measLowTimeValue = 490e-6;
    }
    dlogPassed &= logMultiPinsResult(
                                    mypins,
                                    testId,
                                    measLowTimeValue,
                                    490e-6,
                                    3e-6,
                                    DLOG::DLOG_SCALE_MICRO,
                                    DLOG::DLOG_UNIT_SEC,
                                    "Low Time"  );
    testId = testId + 1;
    if( using_sim )
    {
        measRiseTimeValue = 10e-6;
    }
    dlogPassed &= logMultiPinsResult(
                                    mypins,
                                    testId,
                                    measRiseTimeValue,
                                    10e-6,
                                    3e-6,
                                    DLOG::DLOG_SCALE_MICRO,
                                    DLOG::DLOG_UNIT_SEC,
                                    "Rise Time"  );
    testId = testId + 1;
    if( using_sim )
    {
        measHighTimeValue = 490e-6;
    }
    dlogPassed &= logMultiPinsResult(
                                    mypins,
                                    testId,
                                    measHighTimeValue,
                                    490e-6,
                                    3e-6,
                                    DLOG::DLOG_SCALE_MICRO,
                                    DLOG::DLOG_UNIT_SEC,
                                    "High Time"  );
    testId = testId + 1;
    if( using_sim )
    {
        measPeriodTimeValue = 1.0/1000;
    }
    dlogPassed &= logMultiPinsResult(
                                    mypins,
                                    testId,
                                    (1/measPeriodTimeValue),
                                    1000,
                                    4,
                                    DLOG::DLOG_SCALE_KILO,
                                    DLOG::DLOG_UNIT_HZ,
                                    "Frequency"  );
    testId = testId + 1;
    
    //***********************************************************************************************************
    //The next test used the source functionality to generate a frequency on the AD5560. This frequency is measured
    //with the TMU.
    //***********************************************************************************************************
    DCVSelectMode(SELECT_PARALLEL);
    DCVSelectFirstPins(mypins);

    FloatM1D  measTMUValue(mypins.GetNumPins());

    VI_DIAGS().RegWrite(mypins,DDR_SOURCE_POINTER, 0x00000000);
    //Fill the memory with the wave 20 periods
    for (ptr=0; ptr<20; ptr++)
    {
        VI_DIAGS().RegWrite(mypins,SOURCE_MEMORY_DATA, 0x40D7);
        VI_DIAGS().RegWrite(mypins,SOURCE_MEMORY_DATA, 0x1C70);
    }

    //VI_DIAGS().RegWrite(mypins,WAVE_CONFIG, 0xFFFF0000);
    VI_DIAGS().RegWrite(mypins,WAVE_CONFIG, WAVE_CONFIG_START_WAVE_WE |
                                            WAVE_CONFIG_PRELOAD_WE |
                                            WAVE_CONFIG_LOOPCOUNT_WE | 10);
    VI_DIAGS().RegWrite(mypins,WAVE_BUF_START, 0x0000);
    VI_DIAGS().RegWrite(mypins,WAVE_BUF_END, 0x0007);
    VI_DIAGS().RegWrite(mypins,FORCE_EVENTS_CONFIG, FORCE_EVENTS_CONFIG_EVNT1_EN_WE |
                                                    FORCE_EVENTS_CONFIG_EVNT1_NO_WE|
                                                    FORCE_EVENTS_CONFIG_EVNT_EN_WE | FORCE_EVENTS_CONFIG_EVNT_EN |
                                                    FORCE_EVENTS_CONFIG_EVNT_NO_WE | 0x8); //Set the Force Events to the internal timer
    //VI_DIAGS().RegWrite(mypins,FORCE_EVENTS_CONFIG, 0xFFFF0118);    //Set the Force Events to the internal timer

    VI_DIAGS().RegWrite(mypins,EVENT_TIMER, 5000);                  //Set period on 0.1mS

    VI_DIAGS().RegWrite(mypins,AD5560_FIN_DAC_X1, 0x1C70);          //Force 0V

    VI_DIAGS().RegWrite(mypins,AD5560_CPL_DAC_X1, 0x25A8);          //Comparator Level Low=0.8V
    VI_DIAGS().RegWrite(mypins,AD5560_CPH_DAC_X1, 0x37BD);          //Comparator Level High=2.4V
    //Setup the TMU measurement mode
    VI_DIAGS().RegWrite(mypins,TMU_LB_GATE_DLY, TMU_LB_GATE_DLY_DLY_WE |
                                                TMU_LB_GATE_DLY_CMP_WE |
                                                TMU_LB_GATE_DLY_EN_WE | TMU_LB_GATE_DLY_EN);

    //The wave generated by the AD5560 is 8mS long and has 40 periods of 200uS each.
    for (int Situation=0; Situation<5; Situation++)
    {
        float Gate_Time = 10e-3;   //Gate is 10mS
        int Enable_Mode = 0;
        int Busy_Flag = 0;
        int Samples_Found = 0;

        //VI_DIAGS().RegWrite(mypins,TMU_LB_GATE_DLY, TMU_LB_GATE_DLY_EN_WE | TMU_LB_GATE_DLY_EN); //Enable the TMU

        switch (Situation)
        {
            case 0: //We open the gate manually without using the Gate time
                    VI_DIAGS().RegWrite(mypins,TMU_LB_GATE_DLY, TMU_LB_GATE_DLY_CMP_WE | TMU_LB_GATE_DLY_CMP);  //Using Rising edge Comparator
                    Enable_Mode=3;
                    Busy_Flag = 1;
                    Samples_Found = 40;
                    Gate_Time = 10e-3;      //Gate is 10mS
                    break;
            case 1: //We open the gate immediately and using the Gate time of 10mS
                    Enable_Mode=2;
                    Busy_Flag = 0;
                    Samples_Found = 40;
                    Gate_Time = 10e-3;      //Gate is 10mS
                    break;
            case 2: //We open the gate immediately and using the Gate time of 5mS
                    Enable_Mode=2;
                    Busy_Flag = 0;
                    Gate_Time = 4e-3;       //Gate is 4mS
                    Samples_Found = 20;
                    break;
            case 3: VI_DIAGS().RegWrite(mypins,AD5560_FIN_DAC_X1,  0x40D7);                 //Initial Voltage is High
                    Enable_Mode=2;
                    Busy_Flag = 0;
                    Gate_Time = 10e-3;      //Gate is 10mS
                    Samples_Found = 39;
                    break;
            case 4: VI_DIAGS().RegWrite(mypins,AD5560_FIN_DAC_X1,  0x40D7);                 //Initial Voltage is High
                    VI_DIAGS().RegWrite(mypins,TMU_LB_GATE_DLY, TMU_LB_GATE_DLY_CMP_WE);    //Using Falling Edge
                    Enable_Mode=2;
                    Busy_Flag = 0;
                    Gate_Time = 10e-3;      //Gate is 10mS
                    Samples_Found = 40;
                    break;
        }
        //Set the current pointer back on the start pointer (with the last run the wave stops at the end pointer)
        VI_DIAGS().RegWrite(mypins,WAVE_BUF_START, 0x0000);

        VI_DIAGS().RegWrite(mypins,TMU_LB_FREQ_GATE, (int)(Gate_Time/20e-9));
        
        //This delay is added to give the AD5560 time to set the initial voltage or
        //else the test is failing on faster systems (See Mantis issue 18083)
        LTXC::Cosmos::MicroSecDelay::wait(15000); //Wait until everything is settled

        //In situation 2 this could be critical if the wave starts later!!!!
        VI_DIAGS().RegWrite(mypins,TMU_LB_FREQ_CSR, TMU_LB_FREQ_CSR_EN_WE | (Enable_Mode << TMU_LB_FREQ_CSR_EN_OFFSET));      //Enable recording manually

        //Start the wave and capture the data
        VI_DIAGS().RegWrite(mypins,WAVE_CONFIG, WAVE_CONFIG_START_WAVE_WE | WAVE_CONFIG_START_WAVE);    //Start The Wave

        LTXC::Cosmos::MicroSecDelay::wait(15000); //stable wait, but could be optimized

        DCVSelectMode(SELECT_SERIAL);
        while(DCVSelectNextPins(mypins))
        {
            Single_Data = VI_DIAGS().RegRead(mypins, TMU_LB_FREQ_CSR);
            //Check if ERROR Flag
            if ((Single_Data & TMU_LB_FREQ_CSR_TMU_WRITE_ERROR) != 0)
            {
                measTMUValue[SITE_1][GetPinMLIndex(mypins[0])]=1.0;
                if (numberOfFailsToLog[SITE_1][GetPinMLIndex(mypins[0])] > 0)
                {
                    std::cout << "Situation=" << Situation <<  "TMU Error Flag is illegally set" << std::endl;
                    --numberOfFailsToLog[SITE_1][GetPinMLIndex(mypins[0])];
                }
            }
            //Check if the Busy Flag is Set/Reset
            if (((Single_Data & TMU_LB_FREQ_CSR_EN)>>TMU_LB_FREQ_CSR_EN_OFFSET) !=  Enable_Mode)
            {
                measTMUValue[SITE_1][GetPinMLIndex(mypins[0])]=1.0;
                if (numberOfFailsToLog[SITE_1][GetPinMLIndex(mypins[0])] > 0)
                {
                    std::cout << "TMU Busy Flag is not properly set" << std::endl;
                    --numberOfFailsToLog[SITE_1][GetPinMLIndex(mypins[0])];
                }
            }
            //Check if ARMD Flag
            if ((Single_Data & TMU_LB_FREQ_CSR_ARMD) != 0)
            {
                measTMUValue[SITE_1][GetPinMLIndex(mypins[0])]=1.0;
                if (numberOfFailsToLog[SITE_1][GetPinMLIndex(mypins[0])] > 0)
                {
                    std::cout << "TMU ARMD Flag is not properly set" << std::endl;
                    --numberOfFailsToLog[SITE_1][GetPinMLIndex(mypins[0])];
                }
            }
            //Check if the Busy Flag is Set/Reset
            if ((Single_Data & TMU_LB_FREQ_CSR_BSY) != Busy_Flag)
            {
                measTMUValue[SITE_1][GetPinMLIndex(mypins[0])]=1.0;
                if (numberOfFailsToLog[SITE_1][GetPinMLIndex(mypins[0])] > 0)
                {
                    std::cout << "TMU Busy Flag is not properly set" << std::endl;
                    --numberOfFailsToLog[SITE_1][GetPinMLIndex(mypins[0])];
                }
            }
        }
        DCVSelectMode(SELECT_PARALLEL);
        DCVSelectFirstPins(mypins);

        //Stop The Wave
        VI_DIAGS().RegWrite(mypins,WAVE_CONFIG, WAVE_CONFIG_START_WAVE_WE);         //Stop The Wave

        VI_DIAGS().RegWrite(mypins,TMU_LB_FREQ_CSR, TMU_LB_FREQ_CSR_EN_WE);         //Stop recording manual

        DCVSelectMode(SELECT_SERIAL);
        while(DCVSelectNextPins(mypins))
        {
            Single_Data = VI_DIAGS().RegRead(mypins, TMU_LB_FREQ_CSR);
            //Check if the Busy Flag is Cleared
            if ((Single_Data & TMU_LB_FREQ_CSR_BSY) != 0)
            {
                measTMUValue[SITE_1][GetPinMLIndex(mypins[0])]=1.0;
                if (numberOfFailsToLog[SITE_1][GetPinMLIndex(mypins[0])] > 0)
                {
                    std::cout << "TMU Busy Flag is not cleared" << std::endl;
                    --numberOfFailsToLog[SITE_1][GetPinMLIndex(mypins[0])];
                }
            }

            Single_Data = VI_DIAGS().RegRead(mypins, TMU_LB_FREQ_CTR);
            //Check the the number of periods seen
            if (Single_Data != Samples_Found)
            {
                measTMUValue[SITE_1][GetPinMLIndex(mypins[0])]=1.0;
                if (numberOfFailsToLog[SITE_1][GetPinMLIndex(mypins[0])] > 0)
                {
                    std::cout << "Situation=" << Situation <<  "TMU Counter is not Correct" << std::endl;
                    std::cout << "  Counter Value:" << Single_Data[SITE_1][0] << std::endl;
                    std::cout << "  Expected Value:" << Samples_Found << std::endl;
                    --numberOfFailsToLog[SITE_1][GetPinMLIndex(mypins[0])];
                }
            }
        }
        DCVSelectMode(SELECT_PARALLEL);
        DCVSelectFirstPins(mypins);
        //VI_DIAGS().RegWrite(mypins,TMU_LB_GATE_DLY, TMU_LB_GATE_DLY_EN_WE);         //Disable the TMU
    }
    VI_DIAGS().RegWrite(mypins,TMU_LB_GATE_DLY, TMU_LB_GATE_DLY_DLY_WE |
                                                TMU_LB_GATE_DLY_CMP_WE |
                                                TMU_LB_GATE_DLY_EN_WE);

    VI_DIAGS().RegWrite(mypins,EVENT_TIMER, 0);                                                     //Stop Free Running Timer

    DCVSelectMode(SELECT_PARALLEL);
    DCVSelectFirstPins(mypins);
    
    if( using_sim )
    {
        measTMUValue = 0;
    }
    dlogPassed &= logMultiPinsResult(
                                    mypins,
                                    testId,
                                    measTMUValue,
                                    0,
                                    0,
                                    DLOG::DLOG_SCALE_NONE,
                                    DLOG::DLOG_UNIT_NONE,
                                    "TMU Functional Checker"  );
    testId = testId + 1;

    //***********************************************************************************************************
    //The next test used the source functionality to generate a frequency on the AD5560. This frequency is measured
    //with the TMU.
    //***********************************************************************************************************
    DCVSelectMode(SELECT_PARALLEL);
    DCVSelectFirstPins(mypins);

    //Clear the Array
    measTMUValue = 0;

    //************************************************************************************************
    //Setup the Event lines
    //************************************************************************************************
    const Cosmos::PooledString psSrcWave("SourceWave");
    Resource vis72Rsrcs("PHX_PMVIx");                     //Focus to VIS72 resources
    vis72Rsrcs |= Resource("PHX_PMVI2");
    const Cosmos::PooledString psHwDirect("HwDirect");

    EventFolder testXSetup("SourceWaveEventFolder");
    EventMessage &trigEvent(testXSetup.createMessage(psSrcWave));

    trigEvent.addIntent(new EventMessage::Intent(psHwDirect, vis72Rsrcs, "=HwEv0"), true);
    trigEvent.addIntent(new EventMessage::Intent(psHwDirect, vis72Rsrcs, "=HwEv1"), true);
    trigEvent.addIntent(new EventMessage::Intent(psHwDirect, vis72Rsrcs, "=HwEv2"), true);
    trigEvent.addIntent(new EventMessage::Intent(psHwDirect, vis72Rsrcs, "=HwEv3"), true);
    trigEvent.addIntent(new EventMessage::Intent(psHwDirect, vis72Rsrcs, "=HwEv4"), true);
    trigEvent.addIntent(new EventMessage::Intent(psHwDirect, vis72Rsrcs, "=HwEv5"), true);
    trigEvent.addIntent(new EventMessage::Intent(psHwDirect, vis72Rsrcs, "=HwEv6"), true);
    trigEvent.addIntent(new EventMessage::Intent(psHwDirect, vis72Rsrcs, "=HwEv7"), true);

    testXSetup.allocateEvents();  // Throws informative exception error if folder definitions not supported.

    //---Folder is now defined and valid, but not active------

    HWContext &hwc(HWContext::getCurrentThreadHWContext());
    HWContext::ResourcePusher pushit(hwc, vis72Rsrcs);

    testXSetup.registerFolder(hwc);  // Activate folder, allocate HW resources for events.

    //************************************************************************************************
    VI_DIAGS().RegWrite(mypins,DDR_SOURCE_POINTER, 0x00000000);
    //Fill the memory with the wave 20 periods
    for (ptr=0; ptr<20; ptr++)
    {
        VI_DIAGS().RegWrite(mypins,SOURCE_MEMORY_DATA, 0x40D7);
        VI_DIAGS().RegWrite(mypins,SOURCE_MEMORY_DATA, 0x1C70);
    }

    //VI_DIAGS().RegWrite(mypins,WAVE_CONFIG, 0xFFFF0000);
    VI_DIAGS().RegWrite(mypins,WAVE_CONFIG, WAVE_CONFIG_START_WAVE_WE |
                                            WAVE_CONFIG_PRELOAD_WE |
                                            WAVE_CONFIG_LOOPCOUNT_WE | 10);
    VI_DIAGS().RegWrite(mypins,WAVE_BUF_START, 0x0000);
    VI_DIAGS().RegWrite(mypins,WAVE_BUF_END, 0x0009);
    VI_DIAGS().RegWrite(mypins,FORCE_EVENTS_CONFIG, FORCE_EVENTS_CONFIG_EVNT1_EN_WE |
                                                    FORCE_EVENTS_CONFIG_EVNT1_NO_WE|
                                                    FORCE_EVENTS_CONFIG_EVNT_EN_WE | FORCE_EVENTS_CONFIG_EVNT_EN |
                                                    FORCE_EVENTS_CONFIG_EVNT_NO_WE | 0x8); //Set the Force Events to the internal timer
    //VI_DIAGS().RegWrite(mypins,FORCE_EVENTS_CONFIG, 0xFFFF0118);    //Set the Force Events to the internal timer

    VI_DIAGS().RegWrite(mypins,EVENT_TIMER, 5000);                  //Set period on 0.1mS

    VI_DIAGS().RegWrite(mypins,AD5560_FIN_DAC_X1, 0x1C70);          //Force 0V

    VI_DIAGS().RegWrite(mypins,AD5560_CPL_DAC_X1, 0x25A8);          //Comparator Level Low=0.8V
    VI_DIAGS().RegWrite(mypins,AD5560_CPH_DAC_X1, 0x37BD);          //Comparator Level High=2.4V
    //Setup the TMU measurement mode
    VI_DIAGS().RegWrite(mypins,TMU_LB_GATE_DLY, TMU_LB_GATE_DLY_DLY_WE |
                                                TMU_LB_GATE_DLY_CMP_WE |
                                                TMU_LB_GATE_DLY_EN_WE | TMU_LB_GATE_DLY_EN);

    VI_DIAGS().RegWrite(mypins,TMU_LB_FREQ_CSR, TMU_LB_FREQ_CSR_RESOURCE_TYPE_WE | (2 << TMU_LB_FREQ_CSR_RESOURCE_TYPE_OFFSET));    //Resource Type=Event Line
//    VI_DIAGS().RegWrite(mypins,TMU_LB_FREQ_CSR, TMU_LB_FREQ_CSR_EN_WE | (1 << TMU_LB_FREQ_CSR_EN_OFFSET));                          //Enable on an Event Line

//    Single_Data = VI_DIAGS().RegRead(mypins, TMU_LB_FREQ_CSR);
//    std::cout << hex << "  TMU_LB_FREQ_CSR: " << Single_Data[SITE_1][0] << dec << std::endl;

    int Previous_Cnt = 40;
    //The wave generated by the AD5560 is 8mS long and has 40 periods of 200uS each.
    for (int Trig_Src=0; Trig_Src<8; Trig_Src++)
    {
        float Gate_Time = 20e-3;   //Gate is 20mS
        int Enable_Mode = 1;
        int Busy_Flag = 0;
        int Samples_Found = 0;

        VI_DIAGS().RegWrite(mypins,TMU_LB_FREQ_CSR, TMU_LB_FREQ_CSR_RESOURCE_NUMBER_WE | (Trig_Src << TMU_LB_FREQ_CSR_RESOURCE_NUMBER_OFFSET));      //Resource No=Trig_Src
//        Single_Data = VI_DIAGS().RegRead(mypins, TMU_LB_FREQ_CSR);
//        std::cout << hex << "  TMU_LB_FREQ_CSR: " << Single_Data[SITE_1][0] << dec << std::endl;
//        Single_Data = VI_DIAGS().RegRead(mypins, TSU_LB_CSR);
//        std::cout << hex << "  TSU_LB_CSR: " << Single_Data[SITE_1][0] << dec << std::endl;
        VI_DIAGS().RegWrite(mypins,TMU_LB_GATE_DLY, TMU_LB_GATE_DLY_CMP_WE | TMU_LB_GATE_DLY_CMP);  //Using Rising edge Comparator

         //Set the current pointer back on the start pointer (with the last run the wave stops at the end pointer)
        VI_DIAGS().RegWrite(mypins,WAVE_BUF_START, 0x0000);
        VI_DIAGS().RegWrite(mypins,WAVE_BUF_END, 0x0003 + (Trig_Src*2));
        Samples_Found = 20 + (Trig_Src*10);

        VI_DIAGS().RegWrite(mypins,TMU_LB_FREQ_GATE, (int)(Gate_Time/20e-9));

        //Enable the measurement after this command no configuration may change
        VI_DIAGS().RegWrite(mypins,TMU_LB_FREQ_CSR, TMU_LB_FREQ_CSR_EN_WE | (1 << TMU_LB_FREQ_CSR_EN_OFFSET));                          //Enable on an Event Line

         LTXC::Cosmos::MicroSecDelay::wait(200); //stable wait, to get the Enable on. 100us workes setting to 200uS.
        //The next command generates an Error in the FW because it is already busy!!!
        VI_DIAGS().RegWrite(mypins,TMU_LB_FREQ_CSR, TMU_LB_FREQ_CSR_RESOURCE_NUMBER_WE | (Trig_Src << TMU_LB_FREQ_CSR_RESOURCE_NUMBER_OFFSET));      //Resource No=Trig_Src

        DCVSelectMode(SELECT_SERIAL);
        while(DCVSelectNextPins(mypins))
        {
            Single_Data = VI_DIAGS().RegRead(mypins, TMU_LB_FREQ_CSR);
            //Check if ERROR Flag
            if ((Single_Data[SITE_1][0] & TMU_LB_FREQ_CSR_TMU_WRITE_ERROR) != TMU_LB_FREQ_CSR_TMU_WRITE_ERROR)
            {
                measTMUValue[SITE_1][GetPinMLIndex(mypins[0])]=1.0;
                if (numberOfFailsToLog[SITE_1][GetPinMLIndex(mypins[0])] > 0)
                {
                    std::cout << "Trig_Src=" << Trig_Src <<  "TMU Error Flag is not set" << std::endl;
                    --numberOfFailsToLog[SITE_1][GetPinMLIndex(mypins[0])];
                }
            }
            //Check if the Resource Type is Correct
            if (((Single_Data[SITE_1][0] & TMU_LB_FREQ_CSR_RESOURCE_TYPE)>>TMU_LB_FREQ_CSR_RESOURCE_TYPE_OFFSET) !=  2)
            {
                measTMUValue[SITE_1][GetPinMLIndex(mypins[0])]=1.0;
                if (numberOfFailsToLog[SITE_1][GetPinMLIndex(mypins[0])] > 0)
                {
                    std::cout << "Resource Type is not properly set" << std::endl;
                    --numberOfFailsToLog[SITE_1][GetPinMLIndex(mypins[0])];
                }
            }
            //Check if theResource Number is Correct
            if (((Single_Data[SITE_1][0] & TMU_LB_FREQ_CSR_RESOURCE_NUMBER)>>TMU_LB_FREQ_CSR_RESOURCE_NUMBER_OFFSET) !=  Trig_Src)
            {
                measTMUValue[SITE_1][GetPinMLIndex(mypins[0])]=1.0;
                if (numberOfFailsToLog[SITE_1][GetPinMLIndex(mypins[0])] > 0)
                {
                    std::cout << "Resource Type is not properly set" << std::endl;
                    --numberOfFailsToLog[SITE_1][GetPinMLIndex(mypins[0])];
                }
            }
            //Check if the Busy Flag is Set/Reset
            if (((Single_Data[SITE_1][0] & TMU_LB_FREQ_CSR_EN)>>TMU_LB_FREQ_CSR_EN_OFFSET) !=  Enable_Mode)
            {
                measTMUValue[SITE_1][GetPinMLIndex(mypins[0])]=1.0;
                if (numberOfFailsToLog[SITE_1][GetPinMLIndex(mypins[0])] > 0)
                {
                    std::cout << "TMU Busy Flag is not properly set" << std::endl;
                    --numberOfFailsToLog[SITE_1][GetPinMLIndex(mypins[0])];
                }
            }
            //Check if ARMD Flag
            if ((Single_Data[SITE_1][0] & TMU_LB_FREQ_CSR_ARMD) != TMU_LB_FREQ_CSR_ARMD)
            {
                measTMUValue[SITE_1][GetPinMLIndex(mypins[0])]=1.0;
                if (numberOfFailsToLog[SITE_1][GetPinMLIndex(mypins[0])] > 0)
                {
                    std::cout << "TMU ARMD Flag is not properly set" << std::endl;
                    --numberOfFailsToLog[SITE_1][GetPinMLIndex(mypins[0])];
                }
            }
            //Check if the Busy Flag is Set/Reset
            if ((Single_Data[SITE_1][0] & TMU_LB_FREQ_CSR_BSY) != TMU_LB_FREQ_CSR_BSY)
            {
                measTMUValue[SITE_1][GetPinMLIndex(mypins[0])]=1.0;
                if (numberOfFailsToLog[SITE_1][GetPinMLIndex(mypins[0])] > 0)
                {
                    std::cout << "TMU Busy Flag is not properly set" << std::endl;
                    --numberOfFailsToLog[SITE_1][GetPinMLIndex(mypins[0])];
                }
            }
            Single_Data = VI_DIAGS().RegRead(mypins, TMU_LB_FREQ_CTR);
            //Check the previous number of periods is still there
            if (Single_Data[SITE_1][0] != Previous_Cnt)
            {
                measTMUValue[SITE_1][GetPinMLIndex(mypins[0])]=1.0;
                if (numberOfFailsToLog[SITE_1][GetPinMLIndex(mypins[0])] > 0)
                {
                    std::cout << "Trig_Src=" << Trig_Src <<  "TMU Counter is not Correct" << std::endl;
                    std::cout << "  Counter Value:" << Single_Data[SITE_1][0] << std::endl;
                    std::cout << "  Expected Value:" << Previous_Cnt << std::endl;
                    --numberOfFailsToLog[SITE_1][GetPinMLIndex(mypins[0])];
                }
            }
        }
        DCVSelectMode(SELECT_PARALLEL);
        DCVSelectFirstPins(mypins);

        //Generate Event on All Event Lines. This is a BUG in CPU triggered Events
        trigEvent.generateEvent(hwc);   // Generate HW event.

        //Start the wave and capture the data
        VI_DIAGS().RegWrite(mypins,WAVE_CONFIG, WAVE_CONFIG_START_WAVE_WE | WAVE_CONFIG_START_WAVE);    //Start The Wave

        LTXC::Cosmos::MicroSecDelay::wait(25000); //stable wait, but could be optimized

        DCVSelectMode(SELECT_SERIAL);
        while(DCVSelectNextPins(mypins))
        {
            Single_Data = VI_DIAGS().RegRead(mypins, TMU_LB_FREQ_CSR);
//             std::cout << hex << "  TMU_LB_FREQ_CSR: " << Single_Data[SITE_1][0] << dec << std::endl;
            //Check if ERROR Flag
            if ((Single_Data[SITE_1][0] & TMU_LB_FREQ_CSR_TMU_WRITE_ERROR) != 0)
            {
                measTMUValue[SITE_1][GetPinMLIndex(mypins[0])]=1.0;
                if (numberOfFailsToLog[SITE_1][GetPinMLIndex(mypins[0])] > 0)
                {
                    std::cout << "Trig_Src=" << Trig_Src <<  "TMU Error Flag is illegally set" << std::endl;
                    --numberOfFailsToLog[SITE_1][GetPinMLIndex(mypins[0])];
                }
            }
            //Check if the Resource Type is Correct
            if (((Single_Data[SITE_1][0] & TMU_LB_FREQ_CSR_RESOURCE_TYPE)>>TMU_LB_FREQ_CSR_RESOURCE_TYPE_OFFSET) !=  2)
            {
                measTMUValue[SITE_1][GetPinMLIndex(mypins[0])]=1.0;
                if (numberOfFailsToLog[SITE_1][GetPinMLIndex(mypins[0])] > 0)
                {
                    std::cout << "Resource Type is not properly set" << std::endl;
                    --numberOfFailsToLog[SITE_1][GetPinMLIndex(mypins[0])];
                }
            }
            //Check if theResource Number is Correct
            if (((Single_Data[SITE_1][0] & TMU_LB_FREQ_CSR_RESOURCE_NUMBER)>>TMU_LB_FREQ_CSR_RESOURCE_NUMBER_OFFSET) !=  Trig_Src)
            {
                measTMUValue[SITE_1][GetPinMLIndex(mypins[0])]=1.0;
                if (numberOfFailsToLog[SITE_1][GetPinMLIndex(mypins[0])] > 0)
                {
                    std::cout << "Resource Type is not properly set" << std::endl;
                    --numberOfFailsToLog[SITE_1][GetPinMLIndex(mypins[0])];
                }
            }
            //Check if the Busy Flag is Set/Reset
            if (((Single_Data[SITE_1][0] & TMU_LB_FREQ_CSR_EN)>>TMU_LB_FREQ_CSR_EN_OFFSET) !=  Enable_Mode)
            {
                measTMUValue[SITE_1][GetPinMLIndex(mypins[0])]=1.0;
                if (numberOfFailsToLog[SITE_1][GetPinMLIndex(mypins[0])] > 0)
                {
                    std::cout << "TMU Busy Flag is not properly set" << std::endl;
                    --numberOfFailsToLog[SITE_1][GetPinMLIndex(mypins[0])];
                }
            }
            //Check if ARMD Flag
            if ((Single_Data[SITE_1][0] & TMU_LB_FREQ_CSR_ARMD) != 0)
            {
                measTMUValue[SITE_1][GetPinMLIndex(mypins[0])]=1.0;
                if (numberOfFailsToLog[SITE_1][GetPinMLIndex(mypins[0])] > 0)
                {
                    std::cout << "TMU ARMD Flag is not properly set" << std::endl;
                    --numberOfFailsToLog[SITE_1][GetPinMLIndex(mypins[0])];
                }
            }
            //Check if the Busy Flag is Set/Reset
            if ((Single_Data[SITE_1][0] & TMU_LB_FREQ_CSR_BSY) != Busy_Flag)
            {
                measTMUValue[SITE_1][GetPinMLIndex(mypins[0])]=1.0;
                if (numberOfFailsToLog[SITE_1][GetPinMLIndex(mypins[0])] > 0)
                {
                    std::cout << "TMU Busy Flag is not properly set" << std::endl;
                    --numberOfFailsToLog[SITE_1][GetPinMLIndex(mypins[0])];
                }
            }
        }
        DCVSelectMode(SELECT_PARALLEL);
        DCVSelectFirstPins(mypins);

        //Stop The Wave
        VI_DIAGS().RegWrite(mypins,WAVE_CONFIG, WAVE_CONFIG_START_WAVE_WE);         //Stop The Wave

        //VI_DIAGS().RegWrite(mypins,TMU_LB_FREQ_CSR, TMU_LB_FREQ_CSR_EN_WE);         //Stop recording manual

        DCVSelectMode(SELECT_SERIAL);
        while(DCVSelectNextPins(mypins))
        {
            Single_Data = VI_DIAGS().RegRead(mypins, TMU_LB_FREQ_CSR);
            //Check if the Busy Flag is Cleared
            if ((Single_Data[SITE_1][0] & TMU_LB_FREQ_CSR_BSY) != 0)
            {
                measTMUValue[SITE_1][GetPinMLIndex(mypins[0])]=1.0;
                if (numberOfFailsToLog[SITE_1][GetPinMLIndex(mypins[0])] > 0)
                {
                    std::cout << "TMU Busy Flag is not cleared" << std::endl;
                    --numberOfFailsToLog[SITE_1][GetPinMLIndex(mypins[0])];
                }
            }

//            std::cout << hex << "  TMU_LB_FREQ_CSR: " << Single_Data[SITE_1][0] << dec << std::endl;
//            Single_Data = VI_DIAGS().RegRead(mypins, TMU_LB_FREQ_GATE);
//            std::cout << hex << "  TMU_LB_FREQ_GATE: " << Single_Data[SITE_1][0] << dec << std::endl;
//            Single_Data = VI_DIAGS().RegRead(mypins, TMU_LB_FREQ_CTR);

//            std::cout << dec << "  TMU_LB_FREQ_CTR: " << Single_Data[SITE_1][0] << dec << std::endl;
            Single_Data = VI_DIAGS().RegRead(mypins, TMU_LB_FREQ_CTR);
            //Check the the number of periods seen
            if (Single_Data[SITE_1][0] != Samples_Found)
            {
                measTMUValue[SITE_1][GetPinMLIndex(mypins[0])]=1.0;
                if (numberOfFailsToLog[SITE_1][GetPinMLIndex(mypins[0])] > 0)
                {
                    std::cout << "Trig_Src=" << Trig_Src <<  "TMU Counter is not Correct" << std::endl;
                    std::cout << "  Counter Value:" << Single_Data[SITE_1][0] << std::endl;
                    std::cout << "  Expected Value:" << Samples_Found << std::endl;
                    --numberOfFailsToLog[SITE_1][GetPinMLIndex(mypins[0])];
                }
            }

//            Single_Data = VI_DIAGS().RegRead(mypins, TMU_LB_GATE_DLY);
//            std::cout << hex << "  TMU_LB_GATE_DLY: " << Single_Data[SITE_1][0] << dec << std::endl;
        }
        DCVSelectMode(SELECT_PARALLEL);
        DCVSelectFirstPins(mypins);

        Previous_Cnt = Samples_Found;
        //VI_DIAGS().RegWrite(mypins,TMU_LB_GATE_DLY, TMU_LB_GATE_DLY_EN_WE);         //Disable the TMU
    }
     //Look for results.
    testXSetup.releaseFolder(hwc);  // De-activate folder, release HW events usage for other tests to use.

    VI_DIAGS().RegWrite(mypins,TMU_LB_GATE_DLY, TMU_LB_GATE_DLY_DLY_WE |
                                                TMU_LB_GATE_DLY_CMP_WE |
                                                TMU_LB_GATE_DLY_EN_WE);

    VI_DIAGS().RegWrite(mypins,EVENT_TIMER, 0);                                                     //Stop Free Running Timer

    DCVSelectMode(SELECT_PARALLEL);
    DCVSelectFirstPins(mypins);
    
    if( using_sim )
    {
        measTMUValue = 0;
    }
    dlogPassed &= logMultiPinsResult(
                                    mypins,
                                    testId,
                                    measTMUValue,
                                    0,
                                    0,
                                    DLOG::DLOG_SCALE_NONE,
                                    DLOG::DLOG_UNIT_NONE,
                                    "TMU using Event Lines"  );

    //********************************************************************************
    //Reset the board
    //********************************************************************************
    DCVSelectMode(SELECT_PARALLEL);
    DCVSelectFirstPins(mypins);

    //Disable the AD5560 Chip
    VI_DIAGS().RegWrite(mypins,AD5560_DPS_REG1, AD5560_DPS_REG1_SW_INH_WE);

    //Disconnect others
    VI_DIAGS().RegWrite(mypins,SWITCH_CONTROL, SWITCH_CONTROL_CON_PVM_WE |
                                               SWITCH_CONTROL_CAL_MOS_WE |
                                               SWITCH_CONTROL_CBIT_WE |
                                               SWITCH_CONTROL_BYPASS_WE);

    //Wait switch to be closed
    LTXC::Cosmos::MicroSecDelay::wait(1000); //stable wait, but could be optimized

    //Disconnect the internal 10k sense connection, Disconnect DGS AD5560 to GND
    VI_DIAGS().RegWrite(mypins,AD5560_DPS_REG2, AD5560_DPS_REG2_INT10K_WE |
                                                AD5560_DPS_REG2_GUARD_WE | AD5560_DPS_REG2_GUARD |
                                                AD5560_DPS_REG2_GPO_WE );

    //Power Down the AD5560
    VI_DIAGS().RegWrite(mypins,AD5560_SYS_CTRL, AD5560_SYS_CTRL_PD_WE);
    VI_DIAGS().RegWrite(mypins,TSU_LB_CSR, TSU_LB_CSR_RSRC_TYPE_WE |
                                           TSU_LB_CSR_RSRC_NUM_WE |
                                           TSU_LB_CSR_EN_WE);

    // restore calibration values
    WriteDefaultCalToHardware();
    
    return (dlogPassed) ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}
