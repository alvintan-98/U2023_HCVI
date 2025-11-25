/*************************************************************************\
* (c) Copyright 2002-2012, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

/////////////////////////////////////////////////////////////////////////////////////
/// \file     vis72_vi_clamp_at_trippoint.cpp
/// \brief    vis72_vi_clamp_at_trippoint is used for charactering the clamp current
///           when the load-is increasing, and while the clamp is doing his job.
///
///
/////////////////////////////////////////////////////////////////////////////////////

#include <iostream>
#include "vis72_vi_clamp_at_trippoint.h"
#include "Keithley_GPIBSupport.h"
#include "LoadBoardSupport.h"

using namespace LTXC;
using namespace LTXC::DCVAPI;
using namespace LTXC::PHX_VIS72::SEG1;
using namespace LTXC::PHX_VIS72::SEG1::HAWK;
using namespace LTXC::PHX_VIS72;
using namespace Cosmos;
using namespace LTXC::Core;
using namespace UTL;
using namespace VIS72::VI;
/*
 * RunTask is the "meat" of the vis72 diagnostic task.  This is where measurements are made,
 * and results are datalogged.
 *
 * @return single PASS/FAIL result of the task
 */
 
LTXC::DCVAPI::DiagStatus vis72_vi_clamp_at_trippoint::RunTask()
{
    // Variable, which is return value for RunTask, default true, false when test failed 
    bool dlogPassed(true);
    bool retrieveXmlParams( true );
    
    // Parameters which are retrieved from the XML file 
    int     XMLPARAM_tnStart = 0;
    int     XMLPARAM_tnEnd = 0;
    int     XMLPARAM_nrSteps;
    double  XMLPARAM_guardBand;
    int     XMLPARAM_diagType; //0=Customer Verification, 1=Factory Verification, 2=Characterization
    int     XMLPARAM_maxNrSteps;
    int     XMLPARAM_KeithleySteps;
    bool    XMLPARAM_positiveRangeEnable = true;
    UTL::PinML mypins = UTL_VOID;
    
    retrieveXmlParams &= DiagSupportAPI::GetCharParameter("TN_START",XMLPARAM_tnStart );         
    retrieveXmlParams &= DiagSupportAPI::GetCharParameter("TN_END",XMLPARAM_tnEnd );               
    retrieveXmlParams &= DiagSupportAPI::GetCharParameter("NR_STEPS",XMLPARAM_nrSteps );           
    retrieveXmlParams &= DiagSupportAPI::GetCharParameter("GUARD_BAND",XMLPARAM_guardBand );       
    retrieveXmlParams &= DiagSupportAPI::GetCharParameter("DIAG_TYPE",XMLPARAM_diagType );         
    retrieveXmlParams &= DiagSupportAPI::GetCharParameter("MAX_NR_STEPS",XMLPARAM_maxNrSteps ); 
    retrieveXmlParams &= DiagSupportAPI::GetCharParameter("KEITHLEY_STEPS", XMLPARAM_KeithleySteps );
    retrieveXmlParams &= DiagSupportAPI::GetCharParameter("POSITIVE", XMLPARAM_positiveRangeEnable );

    DLOG::DLogTestTitle("clamp at trippoint", XMLPARAM_tnStart, XMLPARAM_tnEnd );
    
    DCVSelectMode( SELECT_PARALLEL );
    DCVSelectFirstPins( mypins );

    if( false == retrieveXmlParams )
    {
        DLOG::DLogFailMessage( (*mypins.Begin()).GetSlotNumber()[ SITE_1 ], 0, 0, "Error while retrieving parameters from XML", "");
        return DCVAPI::DIAGSTATUS_FAIL;
    }
    if (using_sim)
    {
        DLOG::DLogTestMessage( 1, "Test cannot be runned in simulation" );
        return DCVAPI::DIAGSTATUS_PASS;
    }

    // Vector is filled with the ranges (which are according spec )
    // also the samplesize of the dps/pvm is filled in, but these
    // values are dummy values and should be determined during tests
    std::vector<VIS72_RESISTORS_IRANGES> IRanges;
    getIRangesandAveraging( IRanges );

    // declare and ( initialize ) variables for this test 
    //VIS72_DCVMETER dmm = DCVMETER_3458A;
    //VIS72_DCVMETER dmmUsedDuringCalibration = DCVMETER_NONE;
    int testIdStepSize = 0;

    //necessary for variable STD_Log comment
    std::ostringstream cmd;

    // check if any of the retrieved parameters is invalid
    if(
        ( 5     !=  XMLPARAM_nrSteps ) &&
        ( 17    !=  XMLPARAM_nrSteps ) &&
        ( 65    !=  XMLPARAM_nrSteps ) &&
        ( 129   !=  XMLPARAM_nrSteps )
      )
    {
        dlogPassed = false;
        DLOG::DLogFailMessage( (*mypins.Begin()).GetSlotNumber()[ SITE_1 ], 0, 0, "Number of test steps was not valid", "");
    }
    // check if one of the valid numbers of max steps is selected, for this test,
    // the max number cannot be higher then 65, because otherwise we get strange offsets 
    // there are 7 currentranges. each currentrange has a negativepart and a positive part.
    // postive part is x0xx, negative x5xx, so currentrange #2 is starting with 10xx, 
    if( 129 !=  XMLPARAM_maxNrSteps )
    {
        dlogPassed = false;
        DLOG::DLogFailMessage( (*mypins.Begin()).GetSlotNumber()[ SITE_1 ], 0, 0, "Number of maximum test steps was not valid", "");
    }
    if( ( 0.0 > XMLPARAM_guardBand ) ||  ( 2.0 < XMLPARAM_guardBand ) )
    {
        dlogPassed = false;
        DLOG::DLogFailMessage( (*mypins.Begin()).GetSlotNumber()[ SITE_1 ], 0, 0, "GuardBand value was out of range { 0.0 - 2.0 }", "");
    }
    if( ( 0 > XMLPARAM_diagType) ||  ( 10 < XMLPARAM_diagType ) )
    {
        dlogPassed = false;
        DLOG::DLogFailMessage( (*mypins.Begin()).GetSlotNumber()[ SITE_1 ], 0, 0, "Diagtype is out of range { 0.0 - 10.0 } ", "");
    }
    // terminate the test immediately because one or more XML parameters were incorrect 
    if( false == dlogPassed )
    {
        return DCVAPI::DIAGSTATUS_FAIL;
    }
    // calculate testIdstepsize for this run 
    // the testIdstepsize is a multiplier in the function which calculates the
    // testId's.
     
    testIdStepSize = ( XMLPARAM_maxNrSteps - 1 ) / ( XMLPARAM_nrSteps - 1 );

    //check if a dmm is present, and if so, which one 
    //dmm = getDMMAvailable();

    //dmmUsedDuringCalibration = dmm;
    //dmmUsedDuringCalibration = DCVMETER_34401A1; //for now we assume the least accurate meter is installed.
    
    std::cout << "Connect a KEITHLEY2400 on the DMM-connections" << std::endl;
    std::cout << "be aware that only the channels which are interconnected on J1 can be used in this test" << std::endl;
    std::cout << "The DMM Connection is used to connect the Keithley to a channel" << std::endl;
    
    Keithley_GPIBSupport().initKeithley2400();
    
    LoadBoardSupport().init_VIS72_TESTDIB();

    DCVSelectMode( SELECT_SERIAL );
    
    DCVSelectFirstPins(mypins);
    
    int PinIndex = (*UTL_GetInternalPinML(mypins).Begin()).GetBoardChannel() % 8;
    
    LoadBoardSupport().connect_ICL_Load( static_cast<VIS72_TESTDIB_Channel_Select_ICL>( 0x1 << PinIndex ), VIS72_TESTDIB_ICL_R_None, VIS72_TESTDIB_ICL_C_None );
    
    LoadBoardSupport().connect_DMM_to_Icl( static_cast<VIS72_TESTDIB_Channel_Select_ICL>( 0x1 << PinIndex ), VIS72_TESTDIB_ICL_R_None, VIS72_TESTDIB_DMM_ICL_FORCE_TO_FORCE );

    int rangeCounter = 0;

    for( std::vector<VIS72_RESISTORS_IRANGES>::iterator it = IRanges.begin(); it != IRanges.end(); ++it)
    {
        //all lower ranges are not tested in this test.
        if( (*it).currentHigh < 20e-3 )
        {
            continue;
        }
        
        VI.ForceV(mypins, 0.0, (*it).VOLTAGE_HIGH);
        VI.SetBandwidthV(mypins, VI_COMP_MIN_SETTLING_TIME, 0.0);

        VI.Connect( mypins, VI_TO_DUT, VI_MODE_REMOTE );
        VI.ConnectDZ( mypins, VI_MODE_REMOTE );

        VI.Gate( mypins, VI_GATE_ON );
        //force the calculated voltages to all the pins in the selection 
        VI.SetMeasureIRange( mypins, (*it).currentHigh );

        const double overrange =  VIS72::VI::DPS_ICLAMP_OVERCALIBRATE * (2 * (*it).currentHigh);
        
        // calculate the current step on the fly , the range is going from 10% of the range to the max 
        double clampCurrentStepHighRange = ((*it).currentHigh - ((*it).currentHigh * 0.1 )) / ( XMLPARAM_nrSteps - 1);
        double clampCurrentStepLowRange = ((-(*it).currentLow) - ((*it).currentHigh * 0.1 )) / ( XMLPARAM_nrSteps - 1);

        // this loop is needed because the measurement must done on the negative current-side,
        // and at the positive current side, 1 == PositiveRange, 0 == negativeRange 
        // to distinguish between positive and negative range, testIdDefault is incremented with 500
        // this way a certain currentRange in positive direction runs from 0-129, negative range is 500-629
        // next range starts with 1000-1129 etc. 
        int posNegCount;
        int rangeCount;
        if( XMLPARAM_positiveRangeEnable )
        {
            posNegCount = 1;
            rangeCount = 2;
        }
        else
        {
            posNegCount = 0;
            rangeCount = 1;
        }
        for( /*posNegCount*/ ; posNegCount < rangeCount; ++posNegCount, rangeCounter += 1)
        {
            
            // all calculations for the voltage.
            double FVstep = 0;
            double FVmaxKeithley = 0;
            //double FVstart = 0;
            if( 0 == posNegCount )
            {
                FVstep = -1.0;
                FVmaxKeithley = (*it).VOLTAGE_LOW;
                //FVstart = -0.2;
            }
            else
            {
                FVstep = 1.0;
                FVmaxKeithley = (*it).VOLTAGE_LOW;
                //FVstart = 0.2;
            }
            
            if( (*it).currentHigh < 100e-3 )
            {
                Keithley_GPIBSupport().setOutputOff();
                Keithley_GPIBSupport().setModeForceCurrent( KEITHLEY_100_mA, FVmaxKeithley );
                Keithley_GPIBSupport().setOutputOn();
            }
            else
            {
                Keithley_GPIBSupport().setOutputOff();
                Keithley_GPIBSupport().setModeForceCurrent( KEITHLEY_1_A, FVmaxKeithley );
                Keithley_GPIBSupport().setOutputOn();
            }
            
            for( int testIdStepCounter = 0; testIdStepCounter < XMLPARAM_nrSteps ; ++testIdStepCounter )
            {
                for( int voltageCounter = 0; voltageCounter < 4; voltageCounter++ )
                {
                    double FVvalue = ( voltageCounter * FVstep );
                    
                    if( ( FVvalue > 2.5 ) || ( FVvalue < -2.5 ) )
                    {
                        continue;
                    }
                    FloatM1D MImeasM1D (  mypins.GetNumPins());

                    //calculate the voltage which has to be forced 
                    double FVexp = 0;

                    //variable is used in the wait-delay for cooling down resistor 
                    double IclampExpect = 0;

                    // set clamps to max and min of the range
                    VI.SetClampsI(mypins, (*it).currentHigh, (*it).currentLow );

                    // the offset where the clamps can start working is 10% of the fullscale range away from the 0A level
                    if( 1 == posNegCount )
                    {
                        // IclampExpect is needed for logging 
                        IclampExpect = clampCurrentStepHighRange * testIdStepCounter + ((*it).currentHigh * 0.1 );
                    }
                    else
                    {
                        if((VIS72::VI::NEAR_NULL_ERROR_VALUE > clampCurrentStepLowRange) && (0 < testIdStepCounter))
                        {
                            continue;
                        }

                        // IclampExpect is needed for logging 
                        IclampExpect = (*it).currentLow + ( clampCurrentStepLowRange * testIdStepCounter );

                        // when the calculated IclampExpect is lower then what the DPS can theoretical deliver, skip this loop 
                        if( IclampExpect < ((*it).currentLow ))
                        {
                            continue;
                        }
                    }

                    // 1 is positiveRange
                    if( 1 == posNegCount )
                    {
                        VI.SetClampsI( mypins, IclampExpect, (*it).currentLow );
                        VI.ForceV(mypins, FVvalue, (*it).VOLTAGE_HIGH );
                    }
                    else
                    {
                        VI.SetClampsI( mypins, (*it).currentHigh , IclampExpect );
                        VI.ForceV(mypins, FVvalue, (*it).VOLTAGE_HIGH );
                    }


                    double currentStepKeithley = 0;
                    

                    if( 1 == posNegCount )
                    {
                        currentStepKeithley = (*it).currentHigh / XMLPARAM_KeithleySteps;
                    }
                    else
                    {
                        //for negative the current needs to be twice as big to be able to reach the point where the clamp starts to work
                        currentStepKeithley = (*it).currentLow / XMLPARAM_KeithleySteps;
                        currentStepKeithley *= 2;
                    }
                    
                    for( int currentIndex = 0; currentIndex < XMLPARAM_KeithleySteps; currentIndex++ )
                    {   
                        Keithley_GPIBSupport().setCurrent( - (currentStepKeithley * currentIndex )); //current of keithley is negative
                        //because the keithley simulates a load which draws current out of the DPS

                        //////////////////////////////////////////////////////////////////////////////////////
                        //                              DPS MI                                              //
                        //////////////////////////////////////////////////////////////////////////////////////
                        VI.SetAccuracy(mypins, VI_ACCURACY_LOW);
                        VI.SetSamplesAverageCount(mypins, 128 );

                        //stable wait, but could be optimized
                        TIME.Wait( 200e-6 );

                        VI.StartMeasure(mypins, VI_MEASURE_I, VI_MEASURE_SAMPLES);
                        VI.Wait( mypins );

                        //read value 
                        VI.ReadMeasureAverage( mypins, MImeasM1D, MImeasM1D );
                        
                        VI.ClearMeasurements(mypins);
                        
                        cmd.str("");
                        cmd << "MI DPS at Iclamp Point IRange " << (*it).currentHigh << "A";
                        // 1 is positiveRange
                        if( 1 == posNegCount )
                        {
                            cmd << " (Positive) clampP " << IclampExpect << "FV " <<  FVvalue ; 
                        }
                        else
                        {
                            cmd << " (Negative) clampP " << IclampExpect << "FV " <<  FVvalue ;
                        }

                        double accuracyLimitClamp = (2 * overrange) + (0.01 * IclampExpect);
                        double limlo;
                        double limhi;

                        if(0.0 < IclampExpect)
                        {
                            limlo = IclampExpect;
                            limhi = IclampExpect + accuracyLimitClamp;
                        }
                        else
                        {
                            limlo = IclampExpect - accuracyLimitClamp;
                            limhi = IclampExpect;
                        }
                        
                        // currentMeasurement with dps
                        int testIdDps = calculateTestIdClamp( rangeCounter, testIdStepSize, testIdStepCounter, voltageCounter, currentIndex, true );

                        // when the measured current is lower then the programmed current, log this as an fail,
                        // because this is not within spec 
                        utl_IPinML ipins = UTL_GetInternalPinML(mypins);
                        int i = 0;
                        for( utl_IPinMLIter pinIter = ipins.Begin(); !pinIter.End(); ++pinIter, ++i )
                        {
                            const int slotnr = (*pinIter).GetBoardSlot();
                            const int channr = (*pinIter).GetBoardChannel();

                            DLOG::DLog(
                                    testIdDps, 
                                    slotnr, 
                                    channr,
                                    MImeasM1D[ SITE_1 ][ i ], 
                                    (limlo + limhi) / 2.0, 
                                    limlo, 
                                    limhi,
                                    DLOG::DLOG_SCALE_AUTO, 
                                    DLOG::DLOG_UNIT_AMP,
                                    cmd.str().c_str());
                        }

                        //////////////////////////////////////////////////////////////////////////////////////
                        //                              DPS MV                                              //
                        //////////////////////////////////////////////////////////////////////////////////////
                        VI.ClearMeasurements( mypins );
                        FloatM1D measAverageValueDPS( mypins.GetNumPins(), 0 );
                        VI.SetAccuracy(mypins, VI_ACCURACY_LOW);
                        VI.SetMeasureVRange( mypins, (*it).VOLTAGE_HIGH );
                        VI.SetSamplesAverageCount(mypins, 64 );
                        VI.StartMeasure(mypins, VI_MEASURE_V, VI_MEASURE_SAMPLES);
                        VI.Wait(mypins);

                        VI.ReadMeasureAverage(mypins, measAverageValueDPS, FVvalue );
                
                        testIdDps = calculateTestIdClamp( rangeCounter, testIdStepSize, testIdStepCounter, voltageCounter, currentIndex, false );
                        
                        cmd.str("");
                        cmd << "Vmeasure vForce with DPS ADC, Range " << (*it).VOLTAGE_HIGH << "V";
                        cmd <<  " clampP " << IclampExpect << "FV " <<  FVvalue ;
                        //log multiPins result
                        dlogPassed &= logMultiPinsResult(
                                mypins,
                                testIdDps,
                                measAverageValueDPS,
                                FVvalue,
                                10e-3,
                                DLOG::DLOG_SCALE_AUTO,
                                DLOG::DLOG_UNIT_VOLT,
                                cmd );
                        
                        VI.ClearMeasurements( mypins );

                    } //for( int currentIndex = 0; currentIndex < XMLPARAM_KeithleySteps; currentIndex++ )
                } //for( int FVvalue = FVstart; FVvalue < FVmax ; FVvalue += FVstep )
            } // for( int testIdStepCounter = 0; testIdStepCounter < XMLPARAM_nrSteps ; ++testIdStepCounter )
        } //for( int posNegCount = 0; posNegCount < 2; ++posNegCount, testIdDefault += 500)
    }

    VI.Gate(mypins, VI_GATE_OFF_HIZ);
    // Disconnect the pins in the selection after measurement 
    VI.Disconnect(mypins);


    return (dlogPassed) ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}

int vis72_vi_clamp_at_trippoint::calculateTestIdClamp( const int rangeCounter,
                                                       const int ClampStepSize, 
                                                       const int clampStepCounter,
                                                       const int VoltageStepCounter,
                                                       const int KeithleyStepSize,
                                                       const bool currentMeasurement  )
{
    //build up of the testnumbers for this test
    // [1] 1 = current-meas; 2 = voltage-meas
    // [1] 0 - 9 testNumbers for the range
    // [3] 0 - 128 testNumbers for clampPoint
    // [1] 0-9  testnumbers for the voltage
    // [3] 0 - 999  testnumbers for the keithley currentstep
    
    int testId = 0;
    
    if( currentMeasurement )
    {
        testId = 100000000;
    }
    else
    {
        testId = 200000000;
    }
    //range calculation
    testId += rangeCounter * 10000000;

    //clamppoint calculation
    testId += ( ClampStepSize * clampStepCounter * 10000 );
    
    //voltageStep
    testId += ( VoltageStepCounter * 1000 );
    
    //keithleyStep
    testId += KeithleyStepSize;

    return testId;
}

