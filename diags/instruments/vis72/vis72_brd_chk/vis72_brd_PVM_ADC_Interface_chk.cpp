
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
/// \file     vis72_brd_PVM_ADC_Interface_chk.cpp
/// \brief    The purpose of this test is to check the functionality 
///           of the AD7691 interface in the DPS FPGA. 
///
///
/////////////////////////////////////////////////////////////////////////////////////

#include <iostream>
#include "vis72_brd_PVM_ADC_Interface_chk.h"
#include "include/dev/DcvApiPmu.h"

// These header files include various API's useful for diagnostics.
#include <stdarg.h>
#include <stdexcept>
#include "SYSTEMDiag.h"
#include <math.h>

using namespace LTXC;
using namespace LTXC::DCVAPI;
using namespace LTXC::PHX_VIS72::SEG1::HAWK;

/**
 * RunTask is the "meat" of the vis72 diagnostic task.  This is where measurements are made,
 * and results are datalogged.
 *
 * @return single PASS/FAIL result of the task
 */
LTXC::DCVAPI::DiagStatus vis72_brd_PVM_ADC_Interface_chk::RunTask()
{
    bool dlogPassed(true);
    bool retrieveXmlParams( true );
    int DPS_No,ptr,Range,ZeroMeas,Auto_ZeroMeas,TestCase;
    int LoopData;
    IntM1D measResult;
    IntM1D measDDR2Result;
    IntM1D Single_Data;
    IntM2D Read_Data;
    int Sim_Result;
    float Vmeas,Vmaximum,Vminimum;
    float Resolution;
    UTL::PinML mypins = UTL_VOID;
    std::ostringstream Str_Value;
    std::ostringstream failCmd;

    /* Parameters which are retrieved from the XML file */
    int     XMLPARAM_tnStart;
    int     XMLPARAM_tnEnd;
    int     XMLPARAM_nrErrorLogs;
    double  XMLPARAM_Accuracy;
    double  XMLPARAM_Noise;
    double  XMLPARAM_FvStart;

    retrieveXmlParams &= DiagSupportAPI::GetCharParameter("TN_START",XMLPARAM_tnStart );
    retrieveXmlParams &= DiagSupportAPI::GetCharParameter("TN_END",XMLPARAM_tnEnd );
    retrieveXmlParams &= DiagSupportAPI::GetCharParameter("TN_MAX_ERRORS",XMLPARAM_nrErrorLogs );
    retrieveXmlParams &= DiagSupportAPI::GetCharParameter("FV_START",XMLPARAM_FvStart );

    DLOG::DLogTestTitle("PVM ADC Interface Checker", XMLPARAM_tnStart, XMLPARAM_tnEnd);
    
    double specLo,specHi;
    retrieveXmlParams &= DiagSupportAPI::GetTaskLimits("TN_ACCURACY" ,  XMLPARAM_Accuracy, specLo, specHi, 0.010, 0.0, 0.0 );
    retrieveXmlParams &= DiagSupportAPI::GetTaskLimits("TN_NOISE_LIMIT" ,  XMLPARAM_Noise, specLo, specHi, 0.007, 0.0, 0.0 );
    
    if( false == retrieveXmlParams )
    {
        DCVSelectMode( SELECT_PARALLEL );
        DCVSelectFirstPins( mypins );
        DLOG::DLogFailMessage( (*mypins.Begin()).GetSlotNumber()[ SITE_1 ], 0, 0, "Error while retrieving parameters from XML", "");
        return DCVAPI::DIAGSTATUS_FAIL;
    }

    int testId=0;
    
    // Create array for the Number of Fails counter to log pro VI
    FloatM1D numberOfFailsToLog(DCVTaskPins().GetNumPins(), XMLPARAM_nrErrorLogs );
    // Create array for result flags and initialize to all pass (0)
    FloatM1D measPassFail(DCVTaskPins().GetNumPins(), 0);

    //**************************************************************************
    //The next test verifies the communication between the FPGA and the AD7691
    //The Loopback register is programmed and the measurement is done with the
    //loopback enabled. This means that the data that is send to the ADC is
    //looped back to the FPGA and handled as a normal measurement. The advantage
    //is that the analog part of the ADC is not relevant
    //**************************************************************************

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
    std::vector<unsigned> perBoardPinsNums(number_of_slots, 0);
    for( int i = 0; i < number_of_slots; i++ )
    {
        perBoardPins[ i ] = mypins;
        perBoardPinsNums[ i ] = mypins.GetNumPins();
        DCVSelectNextPins( mypins );
    }
    ////////now fill the perSegbusPerBoard Array with the PinMLs//////////////
    DCVSelectMode( SELECT_PER_PVM_PER_BOARD );
    DCVSelectFirstPins( mypins );
    UTL::ArrayOfPinML perPvmPerBoardPins( number_of_slots );
    for( int i = 0; i < number_of_slots; ++i )
    {
        perPvmPerBoardPins[ i ] = mypins;
        DCVSelectNextPins( mypins );
    }

    //now run trough all the boardpins sequential
    unsigned perBoardPinBase = 0;
    for( int i = 0; i < number_of_slots; ++i )
    {
        testId=0;
        
        UTL::PinML myParallelPerBoardPins = perBoardPins[i];
        UTL::PinML myPerPvmPerBoardPins = perPvmPerBoardPins[i];
        unsigned perBoardPinsNum = perBoardPinsNums[i];

        //DCVSelectMode(SELECT_PARALLEL);
        //DCVSelectFirstPins(mypins);

        //Set Measurement Buffer Pointer
        VI_DIAGS().RegWrite(myParallelPerBoardPins,MEAS_BUF_POINTER, 0x00000000);

        //Write Configuration
        //Sample Period = 12uS, Single Sample, OS=0, Only the measurement is stored
        VI_DIAGS().RegWrite(myParallelPerBoardPins,PVM_MEASURE_CONFIG,PVM_MEASURE_CONFIG_SAMPLE_PERIOD_WE |  0x0002 |
                                                      PVM_MEASURE_CONFIG_AVG_COUNT_WE | 0x700 |
                                                      PVM_MEASURE_CONFIG_AUTO_NULL_WE |
                                                      PVM_MEASURE_CONFIG_NULL_WE |
                                                      PVM_MEASURE_CONFIG_LOOPBACK_WE | PVM_MEASURE_CONFIG_LOOPBACK |
                                                      PVM_MEASURE_CONFIG_STORE_ALL_WE);

        VI_DIAGS().RegWrite(myParallelPerBoardPins,PVM_SETTLING_DELAY, PVM_SETTLING_DELAY_RANGE_WE | PVM_SETTLING_DELAY_RANGE |
                                                       PVM_SETTLING_DELAY_VAL_WE);

        LoopData = 0x02345;
        VI_DIAGS().RegWrite(myParallelPerBoardPins, PVM_LOOP_DATA, LoopData);

        int BufferPointer=0;
        for (Range=0; Range<2; Range++)
        {
            //DCVSelectMode(SELECT_PARALLEL);
            //DCVSelectFirstPins(mypins);

            VI_DIAGS().RegWrite(myParallelPerBoardPins,PVM_SETTLING_DELAY, PVM_SETTLING_DELAY_RANGE_WE | (Range << PVM_SETTLING_DELAY_RANGE_OFFSET));

            for (ZeroMeas=0; ZeroMeas<2; ZeroMeas++)
            {
                //DCVSelectMode(SELECT_PARALLEL);
                //DCVSelectFirstPins(mypins);

                VI_DIAGS().RegWrite(myParallelPerBoardPins,PVM_MEASURE_CONFIG, PVM_MEASURE_CONFIG_NULL_WE | (ZeroMeas << PVM_MEASURE_CONFIG_NULL_OFFSET));

                for (Auto_ZeroMeas=0; Auto_ZeroMeas<2; Auto_ZeroMeas++)
                {
                    Str_Value.str("");
                    //DCVSelectMode(SELECT_PARALLEL);
                    //DCVSelectFirstPins(mypins);

                    if (Auto_ZeroMeas) Sim_Result = (0xC0000000 + ((Range+(ZeroMeas*2)+(Auto_ZeroMeas*4)) << MEASURED_VALUE_RANGE_OFFSET));
                    else  Sim_Result = (0xC0000000 + ((Range+(ZeroMeas*2)+(Auto_ZeroMeas*4)) << MEASURED_VALUE_RANGE_OFFSET) + (LoopData*64));

                    VI_DIAGS().RegWrite(myParallelPerBoardPins,PVM_MEASURE_CONFIG, PVM_MEASURE_CONFIG_AUTO_NULL_WE | (Auto_ZeroMeas << PVM_MEASURE_CONFIG_AUTO_NULL_OFFSET));

                    if (Range==0) 
                    {
                        Str_Value << "PVM MV (6V) ";
                    }
                    else 
                    {
                        Str_Value << "PVM MV (20V) ";
                    }

                    if (ZeroMeas==1) 
                    {
                        Str_Value << "With NULL ";
                    }

                    if (Auto_ZeroMeas==1)
                    {
                        Str_Value << "With Auto_NULL ";
                    }

                    //Start the ADC Measurement
                    VI_DIAGS().RegWrite(myParallelPerBoardPins,START_MEASUREMENT, START_MEASUREMENT_PVM_WE | START_MEASUREMENT_PVM);

                    //Wait until Measurement Ready
                    VI.Wait(myParallelPerBoardPins);

                    //DCVSelectMode(SELECT_PER_PVM);
                    //while(DCVSelectNextPins(mypins)) myPerPvmPerBoardPins
                    //{
                        measResult = VI_DIAGS().RegRead(myPerPvmPerBoardPins, MEASURED_VALUE, Sim_Result);

                        for (ptr=0; ptr<myPerPvmPerBoardPins.GetNumPins(); ptr++)
                        {
                            //Check the Measure Mode
                            if ((measResult[SITE_1][ptr] & MEASURED_VALUE_M_MODE) != 0xC0000000)
                            {
                                measPassFail[SITE_1][GetPinMLIndex(myPerPvmPerBoardPins[ptr])]=1.0;
                                if (numberOfFailsToLog[SITE_1][GetPinMLIndex(myPerPvmPerBoardPins[ptr])] > 0)
                                {
                                    DLOG::DLogFailMessage( (*mypins.Begin()).GetSlotNumber()[ SITE_1 ], 0, 0, "MODE ERROR" , "");
                                    --numberOfFailsToLog[SITE_1][GetPinMLIndex(myPerPvmPerBoardPins[ptr])];
                                }
                            }
                            //Check the Control Bits
                            if ((measResult[SITE_1][ptr] & MEASURED_VALUE_RANGE) != ((Range+(ZeroMeas*2)+(Auto_ZeroMeas*4)) << MEASURED_VALUE_RANGE_OFFSET))
                            {
                                measPassFail[SITE_1][GetPinMLIndex(myPerPvmPerBoardPins[ptr])]=1.0;
                                if (numberOfFailsToLog[SITE_1][GetPinMLIndex(myPerPvmPerBoardPins[ptr])] > 0)
                                {
                                    DLOG::DLogFailMessage( (*mypins.Begin()).GetSlotNumber()[ SITE_1 ], 0, 0, "PVM RANGE ERROR" , "");
                                    --numberOfFailsToLog[SITE_1][GetPinMLIndex(myPerPvmPerBoardPins[ptr])];
                                }
                            }
                            //Check the ADC_OVLD
                            if ((measResult[SITE_1][ptr] & MEASURED_VALUE_ADC_OVLD) != 0x0)
                            {
                                measPassFail[SITE_1][GetPinMLIndex(myPerPvmPerBoardPins[ptr])]=1.0;
                                if (numberOfFailsToLog[SITE_1][GetPinMLIndex(myPerPvmPerBoardPins[ptr])] > 0)
                                {
                                    DLOG::DLogFailMessage( (*mypins.Begin()).GetSlotNumber()[ SITE_1 ], 0, 0, "OVLD ERROR" , "");
                                    --numberOfFailsToLog[SITE_1][GetPinMLIndex(myPerPvmPerBoardPins[ptr])];
                                }
                            }
//                            //Check the ADC_ERROR
//                            if ((measResult[SITE_1][ptr] & MEASURED_VALUE_ADC_ERROR) != 0x0)
//                            {
//                                measPassFail[SITE_1][GetPinMLIndex(myPerPvmPerBoardPins[ptr])]=1.0;
//                                if (numberOfFailsToLog[SITE_1][GetPinMLIndex(myPerPvmPerBoardPins[ptr])] > 0)
//                                {
//                                    DLOG::DLogFailMessage( (*mypins.Begin()).GetSlotNumber()[ SITE_1 ], 0, 0, "ADC ERROR" , "");
//                                    --numberOfFailsToLog[SITE_1][GetPinMLIndex(myPerPvmPerBoardPins[ptr])];
//                                }
//                            }
                            //Check the PCL_ERROR
                            if ((measResult[SITE_1][ptr] & MEASURED_VALUE_PCL_ERROR) != 0x0)
                            {
                                measPassFail[SITE_1][GetPinMLIndex(myPerPvmPerBoardPins[ptr])]=1.0;
                                if (numberOfFailsToLog[SITE_1][GetPinMLIndex(myPerPvmPerBoardPins[ptr])] > 0)
                                {
                                    DLOG::DLogFailMessage( (*mypins.Begin()).GetSlotNumber()[ SITE_1 ], 0, 0, "PCL ERROR" , "");
                                    --numberOfFailsToLog[SITE_1][GetPinMLIndex(myPerPvmPerBoardPins[ptr])];
                                }
                            }

                            Single_Data=VI_DIAGS().RegRead(myPerPvmPerBoardPins, MEAS_BUF_POINTER, (BufferPointer+1));
                            if (Single_Data[SITE_1][ptr] != (BufferPointer+1))
                            {
                                measPassFail[SITE_1][GetPinMLIndex(myPerPvmPerBoardPins[ptr])] = 1.0;
                                if (numberOfFailsToLog[SITE_1][GetPinMLIndex(myPerPvmPerBoardPins[ptr])] > 0)
                                {
                                    failCmd.str("");
                                    failCmd << "Measure Pointer Not Correct";
                                    failCmd << std::hex << " Actual Pointer:" << Single_Data[SITE_1][ptr];
                                    failCmd << std::hex << " Expected Pointer:" << (BufferPointer+1);
                                    DLOG::DLogFailMessage( (*mypins.Begin()).GetSlotNumber()[ SITE_1 ], 0, 0, failCmd.str().c_str() , "");
                                    --numberOfFailsToLog[SITE_1][GetPinMLIndex(myPerPvmPerBoardPins[ptr])];
                                }
                            }

                            //Set Capture Pointer
                            VI_DIAGS().RegWrite(myPerPvmPerBoardPins,DDR_CAPTURE_POINTER, BufferPointer);
                            measDDR2Result = VI_DIAGS().RegRead(myPerPvmPerBoardPins, CAPTURE_MEMORY_DATA, Sim_Result);
                            if (measResult[SITE_1][ptr] != measDDR2Result[SITE_1][ptr])
                            {
                                measPassFail[SITE_1][GetPinMLIndex(myPerPvmPerBoardPins[ptr])] = 1.0;
                                if (numberOfFailsToLog[SITE_1][GetPinMLIndex(myPerPvmPerBoardPins[ptr])] > 0)
                                {
                                    failCmd.str("");
                                    failCmd << "Memory Contents Not Correct";
                                    failCmd << std::hex << " Buffer Pointer:" << BufferPointer;
                                    failCmd << std::hex << " measResult:" << measResult[SITE_1][ptr];
                                    failCmd << std::hex << " measDDR2Result:" << measDDR2Result[SITE_1][ptr];
                                    DLOG::DLogFailMessage( (*mypins.Begin()).GetSlotNumber()[ SITE_1 ], 0, 0, failCmd.str().c_str() , "");
                                    --numberOfFailsToLog[SITE_1][GetPinMLIndex(myPerPvmPerBoardPins[ptr])];
                                }
                            }

                            //If the ADC is in Automatic NULL measurement the Programmed Offset is not used
                            //and the NULL measurement is used as Offset. In this testcase this NULL measurement
                            //is the same as the normal measurement so the result should be 0.
                            int Exp_Data = (LoopData*64);

                            if ((Exp_Data != (measResult[SITE_1][ptr] & 0xFFFFFF)) && (Auto_ZeroMeas==0))
                            {
                                measPassFail[SITE_1][GetPinMLIndex(myPerPvmPerBoardPins[ptr])]=1.0;
                                if (numberOfFailsToLog[SITE_1][GetPinMLIndex(myPerPvmPerBoardPins[ptr])] > 0)
                                {
                                    failCmd.str("");
                                    failCmd << "Measure Result is not OK";
                                    failCmd << std::hex << " measResult:" << measResult[SITE_1][ptr];
                                    failCmd << std::hex << " Expected Result:" << Exp_Data;
                                    DLOG::DLogFailMessage( (*mypins.Begin()).GetSlotNumber()[ SITE_1 ], 0, 0, failCmd.str().c_str() , "");
                                     --numberOfFailsToLog[SITE_1][GetPinMLIndex(myPerPvmPerBoardPins[ptr])];
                                }
                            }

                            //NULL measurement is the same as the Normal Measurement in Loopback mode
                            if (((measResult[SITE_1][ptr] & 0xFFFFFF) != 0) && (Auto_ZeroMeas==1))
                            {
                                measPassFail[SITE_1][GetPinMLIndex(myPerPvmPerBoardPins[ptr])]=1.0;
                                if (numberOfFailsToLog[SITE_1][GetPinMLIndex(myPerPvmPerBoardPins[ptr])] > 0)
                                {
                                    failCmd.str("");
                                    failCmd << "Measure Result Auto NULL is not OK";
                                    failCmd << std::hex << " measResult:" << measResult[SITE_1][ptr];
                                    failCmd << std::hex << " Expected Result:" << 0;
                                    DLOG::DLogFailMessage( (*mypins.Begin()).GetSlotNumber()[ SITE_1 ], 0, 0, failCmd.str().c_str() , "");
                                     --numberOfFailsToLog[SITE_1][GetPinMLIndex(myPerPvmPerBoardPins[ptr])];
                                }
                            }

                        }
                    //}
                    BufferPointer++;

                    FloatM1D measPassFailSlice = measPassFail.Slice(perBoardPinBase,
                                                                    perBoardPinBase + (perBoardPinsNum? (perBoardPinsNum - 1): 0));

                    //DCVSelectMode(SELECT_PARALLEL);
                    //DCVSelectFirstPins(mypins);
                    dlogPassed &= logMultiPinsResult(
                                                    myParallelPerBoardPins,
                                                    testId,
                                                    measPassFailSlice,
                                                    0,
                                                    0,
                                                    DLOG::DLOG_SCALE_NONE,
                                                    DLOG::DLOG_UNIT_NONE,
                                                    Str_Value);
                    measPassFail = 0;

                    testId = testId+1;
                }
            }
        }

        for (TestCase=0; TestCase<2; TestCase++)
        {
            Str_Value.str("");
            //DCVSelectMode(SELECT_PARALLEL);
            //DCVSelectFirstPins(mypins);

            //Write Configuration
            //Sample Period = 12uS, Single Sample, OS=0, Only the measurement is stored
            VI_DIAGS().RegWrite(myParallelPerBoardPins,PVM_MEASURE_CONFIG,PVM_MEASURE_CONFIG_SAMPLE_PERIOD_WE |  0x0002 |
                                                          PVM_MEASURE_CONFIG_AVG_COUNT_WE | 0x700 |
                                                          PVM_MEASURE_CONFIG_AUTO_NULL_WE |
                                                          PVM_MEASURE_CONFIG_NULL_WE |
                                                          PVM_MEASURE_CONFIG_LOOPBACK_WE | PVM_MEASURE_CONFIG_LOOPBACK |
                                                          PVM_MEASURE_CONFIG_STORE_ALL_WE);

            VI_DIAGS().RegWrite(myParallelPerBoardPins,PVM_SETTLING_DELAY, PVM_SETTLING_DELAY_RANGE_WE |
                                                           PVM_SETTLING_DELAY_VAL_WE);

            LoopData = 0x02345;
            VI_DIAGS().RegWrite(myParallelPerBoardPins, PVM_LOOP_DATA, LoopData);

            int Exp_Data=0;
            switch (TestCase)
            {
                case 0: Str_Value << "Test ADC Overload Upper Limit";
                        LoopData = 0x1ffff;
                        VI_DIAGS().RegWrite(myParallelPerBoardPins, PVM_LOOP_DATA, LoopData);
                        Exp_Data = 0xfffff;
                        break;
                case 1: Str_Value << "Test ADC Overload Lower Limit";
                        LoopData = 0x020000;
                        VI_DIAGS().RegWrite(myParallelPerBoardPins, PVM_LOOP_DATA, LoopData);
                        Exp_Data = 0x0;
                        break;
            }

            Sim_Result = (0xC0000000 + MEASURED_VALUE_ADC_OVLD + (LoopData*64));

            //Start the ADC Measurement
            VI_DIAGS().RegWrite(myParallelPerBoardPins,START_MEASUREMENT, START_MEASUREMENT_PVM_WE | START_MEASUREMENT_PVM);

            //Wait until Measurement Ready
            VI.Wait(myParallelPerBoardPins);

            //DCVSelectMode(SELECT_PER_PVM);
            //while(DCVSelectNextPins(myPerPvmPerBoardPins))
            //{
                measResult = VI_DIAGS().RegRead(myPerPvmPerBoardPins, MEASURED_VALUE, Sim_Result);

                for (ptr=0; ptr<myPerPvmPerBoardPins.GetNumPins(); ptr++)
                {
                    //Check the Measure Mode
                    if ((measResult[SITE_1][ptr] & MEASURED_VALUE_M_MODE) != 0xC0000000)
                    {
                        measPassFail[SITE_1][GetPinMLIndex(myPerPvmPerBoardPins[ptr])]=1.0;
                        if (numberOfFailsToLog[SITE_1][GetPinMLIndex(myPerPvmPerBoardPins[ptr])] > 0)
                        {
                            DLOG::DLogFailMessage( (*mypins.Begin()).GetSlotNumber()[ SITE_1 ], 0, 0, "MODE ERROR" , "");
                            --numberOfFailsToLog[SITE_1][GetPinMLIndex(myPerPvmPerBoardPins[ptr])];
                        }
                    }
                    //Check the Control Bits
                    if ((measResult[SITE_1][ptr] & MEASURED_VALUE_RANGE) != 0)
                    {
                        measPassFail[SITE_1][GetPinMLIndex(myPerPvmPerBoardPins[ptr])]=1.0;
                        if (numberOfFailsToLog[SITE_1][GetPinMLIndex(myPerPvmPerBoardPins[ptr])] > 0)
                        {
                            failCmd.str("");
                            failCmd << "PVM RANGE ERROR";
                            failCmd << std::hex << " Actual Range:" << ((measResult[SITE_1][ptr] & MEASURED_VALUE_RANGE) >> MEASURED_VALUE_RANGE_OFFSET);
                            DLOG::DLogFailMessage( (*mypins.Begin()).GetSlotNumber()[ SITE_1 ], 0, 0, failCmd.str().c_str() , "");
                            --numberOfFailsToLog[SITE_1][GetPinMLIndex(myPerPvmPerBoardPins[ptr])];
                        }
                    }
                    //Check the ADC_OVLD
                    if ((measResult[SITE_1][ptr] & MEASURED_VALUE_ADC_OVLD) != MEASURED_VALUE_ADC_OVLD)
                    {
                        measPassFail[SITE_1][GetPinMLIndex(myPerPvmPerBoardPins[ptr])]=1.0;
                        if (numberOfFailsToLog[SITE_1][GetPinMLIndex(myPerPvmPerBoardPins[ptr])] > 0)
                        {
                            failCmd.str("");
                            failCmd << "OVLD ERROR";
                            failCmd << std::hex << " Actual Value:" << measResult[SITE_1][ptr];
                            DLOG::DLogFailMessage( (*mypins.Begin()).GetSlotNumber()[ SITE_1 ], 0, 0, failCmd.str().c_str() , "");
                            --numberOfFailsToLog[SITE_1][GetPinMLIndex(myPerPvmPerBoardPins[ptr])];
                        }
                    }
//                    //Check the ADC_ERROR
//                    if ((measResult[SITE_1][ptr] & MEASURED_VALUE_ADC_ERROR) != 0x0)
//                    {
//                        measPassFail[SITE_1][GetPinMLIndex(myPerPvmPerBoardPins[ptr])]=1.0;
//                        if (numberOfFailsToLog[SITE_1][GetPinMLIndex(myPerPvmPerBoardPins[ptr])] > 0)
//                        {
//                            DLOG::DLogFailMessage( (*mypins.Begin()).GetSlotNumber()[ SITE_1 ], 0, 0, "ADC ERROR" , "");
//                            --numberOfFailsToLog[SITE_1][GetPinMLIndex(myPerPvmPerBoardPins[ptr])];
//                        }
//                    }
                    //Check the PCL_ERROR
                    if ((measResult[SITE_1][ptr] & MEASURED_VALUE_PCL_ERROR) != 0x0)
                    {
                        measPassFail[SITE_1][GetPinMLIndex(myPerPvmPerBoardPins[ptr])]=1.0;
                        if (numberOfFailsToLog[SITE_1][GetPinMLIndex(myPerPvmPerBoardPins[ptr])] > 0)
                        {
                            DLOG::DLogFailMessage( (*mypins.Begin()).GetSlotNumber()[ SITE_1 ], 0, 0,"PCL ERROR" , "");
                            --numberOfFailsToLog[SITE_1][GetPinMLIndex(myPerPvmPerBoardPins[ptr])];
                        }
                    }

                    Single_Data=VI_DIAGS().RegRead(myPerPvmPerBoardPins, MEAS_BUF_POINTER, (BufferPointer+1));
                    if (Single_Data[SITE_1][ptr] != (BufferPointer+1))
                    {
                        measPassFail[SITE_1][GetPinMLIndex(myPerPvmPerBoardPins[ptr])] = 1.0;
                        if (numberOfFailsToLog[SITE_1][GetPinMLIndex(myPerPvmPerBoardPins[ptr])] > 0)
                        {
                            failCmd.str("");
                            failCmd << "Measure Pointer Not Correct";
                            failCmd << std::hex << " Actual Pointer:" << Single_Data[SITE_1][ptr];
                            failCmd << std::hex << " Expected Pointer:" << (BufferPointer+1);
                            DLOG::DLogFailMessage( (*mypins.Begin()).GetSlotNumber()[ SITE_1 ], 0, 0, failCmd.str().c_str() , "");
                            --numberOfFailsToLog[SITE_1][GetPinMLIndex(myPerPvmPerBoardPins[ptr])];
                        }
                    }


                    //Set Capture Pointer
                    VI_DIAGS().RegWrite(myPerPvmPerBoardPins,DDR_CAPTURE_POINTER, BufferPointer);
                    measDDR2Result = VI_DIAGS().RegRead(myPerPvmPerBoardPins, CAPTURE_MEMORY_DATA, Sim_Result);
                    if (measResult[SITE_1][ptr] != measDDR2Result[SITE_1][ptr])
                    {
                        measPassFail[SITE_1][GetPinMLIndex(myPerPvmPerBoardPins[ptr])] = 1.0;
                        if (numberOfFailsToLog[SITE_1][GetPinMLIndex(myPerPvmPerBoardPins[ptr])] > 0)
                        {
                            failCmd.str("");
                            failCmd << "Memory Contents Not Correct";
                            failCmd << std::hex << " Buffer Pointer:";
                            failCmd << std::hex << " measResult:";
                            failCmd << std::hex << " measDDR2Result:" << measDDR2Result[SITE_1][ptr];
                            DLOG::DLogFailMessage( (*mypins.Begin()).GetSlotNumber()[ SITE_1 ], 0, 0, failCmd.str().c_str() , "");
                            --numberOfFailsToLog[SITE_1][GetPinMLIndex(myPerPvmPerBoardPins[ptr])];
                        }
                    }

                    if ((Exp_Data != (measResult[SITE_1][ptr] & 0xFFFFFF)) && (Auto_ZeroMeas==0))
                    {
                        measPassFail[SITE_1][GetPinMLIndex(myPerPvmPerBoardPins[ptr])]=1.0;
                        if (numberOfFailsToLog[SITE_1][GetPinMLIndex(myPerPvmPerBoardPins[ptr])] > 0)
                        {
                            failCmd.str("");
                            failCmd << "Measure Result is not OK";
                            failCmd << std::hex << " measResult:" << measResult[SITE_1][ptr];
                            failCmd << std::hex << " Expected Result:" << Exp_Data;
                            DLOG::DLogFailMessage( (*mypins.Begin()).GetSlotNumber()[ SITE_1 ], 0, 0, failCmd.str().c_str() , "");
                             --numberOfFailsToLog[SITE_1][GetPinMLIndex(myPerPvmPerBoardPins[ptr])];
                        }
                    }

                    //NULL measurement is the same as the Normal Measurement in Loopback mode
                    if (((measResult[SITE_1][ptr] & 0xFFFFFF) != 0) && (Auto_ZeroMeas==1))
                    {
                        measPassFail[SITE_1][GetPinMLIndex(myPerPvmPerBoardPins[ptr])]=1.0;
                        if (numberOfFailsToLog[SITE_1][GetPinMLIndex(myPerPvmPerBoardPins[ptr])] > 0)
                        {
                            failCmd.str("");
                            failCmd << "Measure Result Auto NULL is not OK";
                            failCmd << std::hex << "measResult:" << measResult[SITE_1][ptr];
                            failCmd << std::hex << "Expected Result:" << 0;
                            DLOG::DLogFailMessage( (*mypins.Begin()).GetSlotNumber()[ SITE_1 ], 0, 0, failCmd.str().c_str() , "");
                             --numberOfFailsToLog[SITE_1][GetPinMLIndex(myPerPvmPerBoardPins[ptr])];
                        }
                    }
                }
            //}
            BufferPointer++;

            //DCVSelectMode(SELECT_PARALLEL);
            //DCVSelectFirstPins(mypins);
            FloatM1D measPassFailSlice = measPassFail.Slice(perBoardPinBase,
                                                            perBoardPinBase + (perBoardPinsNum? (perBoardPinsNum - 1): 0));

            dlogPassed &= logMultiPinsResult(
                                            myParallelPerBoardPins,
                                            testId,
                                            measPassFailSlice,
                                            0,
                                            0,
                                            DLOG::DLOG_SCALE_NONE,
                                            DLOG::DLOG_UNIT_NONE,
                                            Str_Value);
            measPassFail = 0;

            testId = testId+1;
        }

        //*********************************************************************************************************************
        //** Measure a Ramp on the PVM with the THCtl PMU
        //** Force the voltage with the PMU on the THCtl and measure the voltage with the PVM
        //*********************************************************************************************************************

        // Force 5V, with current limit = 0.1A
        double vForce      = 0.0;
        double Step_Size   = 0.1;
        double Vmax;

        const double vForceRange = 16.0;
        const double iLimit      = 0.2;
        const double iRange      = 0.1;
        // intern to extern
        const int calRelays =
            VIS72::VI::REL_CON_BHF_SHF |
            VIS72::VI::REL_CON_BHS_SHS |
            VIS72::VI::REL_CON_BLF_SLF |
            VIS72::VI::REL_CON_BLS_SLS |
            VIS72::VI::REL_CON_BHG_SHG |
            VIS72::VI::REL_CON_CAL_FRC |
            VIS72::VI::REL_CON_CAL_SNS |
            VIS72::VI::REL_CON_GRP1_SNS |
            VIS72::VI::REL_CON_GRP2_SNS |
            VIS72::VI::REL_CON_GRP3_SNS |
            VIS72::VI::REL_CON_RES_HIZ;


        //DCVSelectMode(SELECT_PARALLEL);
        //DCVSelectFirstPins(mypins);

        DcvPmu *gpmu = new DcvPmu();
        
        int SlotNo = GetSlotNumber(myParallelPerBoardPins[0]);
        int gpmu_slot = getTHCtlForSlot(SlotNo);


        // Init the PMU used for this instrument slot.
        gpmu->init(gpmu_slot);

        gpmu->force(gpmu_slot, 1, vForce, vForceRange, iLimit,
                  iRange,  DcvPmu::ForceVoltage);

        gpmu->close_relay_cal_bus(gpmu_slot, 1);

        // Open K47, K5 that are closed under close_relay_cal_bus()
        UTL_SYSTEMDIAG::SetRelay(gpmu_slot, "O_MLF_BLF_N", false); // K47
        UTL_SYSTEMDIAG::SetRelay(gpmu_slot, "O_MHF_BHF_N", false); // K5


        UTL_SYSTEMDIAG::SetRelay(gpmu_slot, "R_VLF_GND", false); // K15
        UTL_SYSTEMDIAG::SetRelay(gpmu_slot, "R_VLF_BLF", false); // K14
        UTL_SYSTEMDIAG::SetRelay(gpmu_slot, "O_VLS_BLS_N", true); // K48
        UTL_SYSTEMDIAG::SetRelay(gpmu_slot, "VHS_BHS_N", true); //K9
        UTL_SYSTEMDIAG::SetRelay(gpmu_slot, "VHF_BHF", true); //K11
        UTL_SYSTEMDIAG::SetRelay(gpmu_slot, "O_BHF_DHF_N", false); // K42
        UTL_SYSTEMDIAG::SetRelay(gpmu_slot, "O_BLF_DLF_N", false); // K43
        UTL_SYSTEMDIAG::SetRelay(gpmu_slot, "R_BLF_DLF", false); // K2
        UTL_SYSTEMDIAG::SetRelay(gpmu_slot, "R_BHF_DHF", false); // K3
        //No Connection to the external DVM
        UTL_SYSTEMDIAG::SetRelay(gpmu_slot, "O_BLS_DLF_N", false); // K44
        UTL_SYSTEMDIAG::SetRelay(gpmu_slot, "O_BHS_DHF_N", false); // K41


        SetCalibrationRelay(
                myParallelPerBoardPins,
                (VIS72::VI::VIS72_CALIBRATION_RELAYS)
                (
                    VIS72::VI::REL_CON_BHF_SHF |
                    VIS72::VI::REL_CON_BHS_SHS |
                    VIS72::VI::REL_CON_BLS_SLS |
                    VIS72::VI::REL_CON_BHG_SHG
                ),
                true );

        TIME.Wait(0.001); //stable wait, but could be optimized

        SetCalibrationRelay(
                myParallelPerBoardPins,
                (VIS72::VI::VIS72_CALIBRATION_RELAYS)
                (
                    VIS72::VI::REL_CON_CAL_FRC |
                    VIS72::VI::REL_CON_CAL_SNS |
                    VIS72::VI::REL_CON_GRP1_SNS |
                    VIS72::VI::REL_CON_GRP2_SNS |
                    VIS72::VI::REL_CON_GRP3_SNS |
                    VIS72::VI::REL_CON_RES_HIZ
                ),
                true );

        //Connect the internal 10k sense connection, Disconnect DGS AD5560 to GND
        VI_DIAGS().RegWrite(myParallelPerBoardPins,AD5560_DPS_REG2, AD5560_DPS_REG2_SF0_WE |
                                                    AD5560_DPS_REG2_INT10K_WE |
                                                    AD5560_DPS_REG2_GUARD_WE | AD5560_DPS_REG2_GUARD |
                                                    AD5560_DPS_REG2_GPO_WE);
        //
        VI_DIAGS().RegWrite(myParallelPerBoardPins,SWITCH_CONTROL, SWITCH_CONTROL_CON_PVM_WE |
                                                   SWITCH_CONTROL_CAL_MOS_WE |
                                                   SWITCH_CONTROL_CBIT_WE |
                                                   SWITCH_CONTROL_BYPASS_WE);
        //Write Configuration
        //Sample Period = 12uS, Single Sample, OS=0, Only the measurement is stored
        VI_DIAGS().RegWrite(myParallelPerBoardPins,PVM_MEASURE_CONFIG,PVM_MEASURE_CONFIG_SAMPLE_PERIOD_WE | 0x0002 |
                                                          PVM_MEASURE_CONFIG_AVG_COUNT_WE | 0xC00 |
                                                          PVM_MEASURE_CONFIG_AUTO_NULL_WE |
                                                          PVM_MEASURE_CONFIG_NULL_WE |
                                                          PVM_MEASURE_CONFIG_LOOPBACK_WE |
                                                          PVM_MEASURE_CONFIG_STORE_ALL_WE);

        //Because the Sense is connected the settling time of the PVM is bigger 32*0x16=512 samples
        //Do not automatic connecting of the HiF/HiS and DGS to the PVM because the voltage comes from the THCtl PMU
        VI_DIAGS().RegWrite(myParallelPerBoardPins,PVM_SETTLING_DELAY, PVM_SETTLING_DELAY_VAL_WE | 0x20 |
                                                       PVM_SETTLING_DELAY_MANU_WE | PVM_SETTLING_DELAY_MANU); // | 0x04000400);        //Use External switches

        // Activate DAC value for the force
        gpmu->gate_on(gpmu_slot, 1);
        TIME.Wait(0.1); //stable wait, but could be optimized

        //DCVSelectMode(SELECT_PER_PVM);
        //DCVSelectFirstPins(mypins);

        FloatM1D measAverageValueForceV(myPerPvmPerBoardPins.GetNumPins());
        std::ostringstream StringStream;
        StringStream.str("");
        Str_Value.str("");
        for (Range=0; Range < 2; Range++)
        {
            Str_Value.str("");
            StringStream.str("");
            if (Range==0)
            {
                Vmax = 6.6;
                Resolution=(13.333/0x1000000);
                Str_Value << "PVM Voltage Ramp 6V Range using the THCtl PMU";
                StringStream << "PVM Voltage Ramp 6V Range using the THCtl PMU";
            }
            if (Range==1)
            {
                Vmax = 16;
                Resolution=(50.0/0x1000000);
                Str_Value << "PVM Voltage Ramp 20V Range using the THCtl PMU";
                StringStream << "PVM Voltage Ramp 20V Range using the THCtl PMU";
            }
            VI_DIAGS().RegWrite(myPerPvmPerBoardPins,PVM_SETTLING_DELAY, PVM_SETTLING_DELAY_RANGE_WE | (Range << PVM_SETTLING_DELAY_RANGE_OFFSET));

            for (vForce = XMLPARAM_FvStart; vForce < Vmax; vForce = vForce + Step_Size)
            {
                gpmu->force(gpmu_slot, 1, vForce, vForceRange, iLimit, iRange,  DcvPmu::ForceVoltage);
                TIME.Wait(0.001); //stable wait, but could be optimized

                //Start the ADC Measurement
                VI_DIAGS().RegWrite(myPerPvmPerBoardPins,START_MEASUREMENT, START_MEASUREMENT_PVM_WE | START_MEASUREMENT_PVM);

                //Wait until Measurement Ready
                VI.Wait(myParallelPerBoardPins);

                Sim_Result = (int)(vForce/Resolution);

                measResult = VI_DIAGS().RegRead(myPerPvmPerBoardPins, MEASURED_VALUE, Sim_Result);
                Str_Value.str( "");
                Str_Value << StringStream.str().c_str();
                for (ptr=0; ptr<myPerPvmPerBoardPins.GetNumPins(); ptr++)
                {
                    //Sign extend
                    if (measResult[SITE_1][ptr] & 0x800000) measResult[SITE_1][ptr]=measResult[SITE_1][ptr] | 0xFF000000;
                    else measResult[SITE_1][ptr]=measResult[SITE_1][ptr] & 0x00FFFFFF;
                    measAverageValueForceV[SITE_1][ptr] = measResult[SITE_1][ptr] * Resolution;
                }
                dlogPassed &= logMultiPinsResult(
                                            myPerPvmPerBoardPins,
                                            testId,
                                            measAverageValueForceV,                     //Measured Voltage
                                            vForce,                                     //Forced Voltage
                                            ( XMLPARAM_Accuracy ),
                                            DLOG::DLOG_SCALE_NONE,
                                            DLOG::DLOG_UNIT_VOLT,
                                            Str_Value);
                testId = testId + 1;
            }
        }

        UTL_SYSTEMDIAG::SetRelay(gpmu_slot, "R_VLF_GND", false); // K15
        UTL_SYSTEMDIAG::SetRelay(gpmu_slot, "R_VLF_BLF", false); // K14
        UTL_SYSTEMDIAG::SetRelay(gpmu_slot, "O_VLS_BLS_N", false); // K48
        UTL_SYSTEMDIAG::SetRelay(gpmu_slot, "VHS_BHS_N", false); //K9
        UTL_SYSTEMDIAG::SetRelay(gpmu_slot, "VHF_BHF", false); //K11
        UTL_SYSTEMDIAG::SetRelay(gpmu_slot, "O_BHF_DHF_N", false); // K42
        UTL_SYSTEMDIAG::SetRelay(gpmu_slot, "O_BLF_DLF_N", false); // K43
        UTL_SYSTEMDIAG::SetRelay(gpmu_slot, "O_BLS_DLF_N", false); // K41
        UTL_SYSTEMDIAG::SetRelay(gpmu_slot, "O_BHS_DHF_N", false); // K44

        // Open K11
        gpmu->open_relay_cal_bus(gpmu_slot, 1);

        TIME.Wait(0.001); //stable wait, but could be optimized

        // disconnect the calibration relays
        SetCalibrationRelay( myPerPvmPerBoardPins, (VIS72::VI::VIS72_CALIBRATION_RELAYS) ( calRelays ), false );

        // update myParallelPerBoardPins base
        perBoardPinBase += perBoardPinsNums[i];

        // reinit the gpmu to get it in a default save state
        gpmu->init(gpmu_slot);

        delete gpmu;
    }

    return (dlogPassed) ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}
