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
/// \file     vis72_vi_DPS_IClamp_vrf.cpp
/// \brief
///
///
/////////////////////////////////////////////////////////////////////////////////////

#include <iostream>
#include "vis72_vi_DPS_IClamp_vrf.h"

using namespace LTXC;
using namespace LTXC::DCVAPI;
using namespace LTXC::PHX_VIS72::SEG1;
using namespace LTXC::PHX_VIS72::SEG1::HAWK;

/*
 * RunTask is the "meat" of the vis72 diagnostic task.  This is where measurements are made,
 * and results are datalogged.
 *
 * @return single PASS/FAIL result of the task
 */
 
LTXC::DCVAPI::DiagStatus vis72_vi_DPS_IClamp_vrf::RunTask()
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
    UTL::PinML mypins = UTL_VOID;
    
    retrieveXmlParams &= DiagSupportAPI::GetCharParameter("TN_START",XMLPARAM_tnStart );         
    retrieveXmlParams &= DiagSupportAPI::GetCharParameter("TN_END",XMLPARAM_tnEnd );               
    retrieveXmlParams &= DiagSupportAPI::GetCharParameter("NR_STEPS",XMLPARAM_nrSteps );           
    retrieveXmlParams &= DiagSupportAPI::GetCharParameter("GUARD_BAND",XMLPARAM_guardBand );       
    retrieveXmlParams &= DiagSupportAPI::GetCharParameter("DIAG_TYPE",XMLPARAM_diagType );         
    retrieveXmlParams &= DiagSupportAPI::GetCharParameter("MAX_NR_STEPS",XMLPARAM_maxNrSteps );    

    DLOG::DLogTestTitle("DPS IClamp Vrf", XMLPARAM_tnStart, XMLPARAM_tnEnd );
    
    DCVSelectMode( SELECT_PARALLEL );
    DCVSelectFirstPins( mypins );

    if( false == retrieveXmlParams )
    {
        DLOG::DLogFailMessage( (*mypins.Begin()).GetSlotNumber()[ SITE_1 ], 0, 0, "Error while retrieving parameters from XML", "");
        return DCVAPI::DIAGSTATUS_FAIL;
    }
    
    // Vector is filled with the ranges (which are according spec )
    // also the samplesize of the dps/pvm is filled in, but these
    // values are dummy values and should be determined during tests

    std::vector<VIS72_RESISTORS_IRANGES> IRanges;
    getIRangesandAveraging( IRanges );

    // declare and ( initialize ) variables for this test 
    UTL::PinML oldpins = UTL_VOID;
    VIS72_DCVMETER dmmUsedDuringCalibration = DCVMETER_3458A;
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

    //The test can be performed with 3 parallel. cause we have 3 cal-segments.
    DCVSelectMode( SELECT_PER_CALSEGMENT );

    while( DCVSelectNextPins(mypins) )
    {
        // Get the DMM used during calibration to correct test numbers and limits
        //dmmUsedDuringCalibration = GetDmmUsedCal( mypins );
        
        connectBoardCalRelays( oldpins, mypins, SELECT_PER_CALSEGMENT, MODE_MI );

        int testIdDefault = calculateDefaultTestIdOffset( dmmUsedDuringCalibration, XMLPARAM_diagType);

        int resistorIndex = 1;
        
        for( std::vector<VIS72_RESISTORS_IRANGES>::iterator it = IRanges.begin(); it != IRanges.end(); ++it)
        {
            VI.ForceV(mypins, 0.0, (*it).VOLTAGE_HIGH);
            VI.SetBandwidthV(mypins, VI_COMP_MIN_SETTLING_TIME, 0.0);
            
            VI.Connect( mypins, VI_TO_DUT, VI_MODE_REMOTE );

            VI.Gate( mypins, VI_GATE_ON );
            //force the calculated voltages to all the pins in the selection 
            VI.SetMeasureIRange( mypins, (*it).currentHigh );
            
            FloatM1D resistorValueRealM1D( mypins.GetNumPins() );
            FloatM1D resistorValueIdealM1D( mypins.GetNumPins() );

            if((int)VIS72::CAL::CAL_NUM_RANGES_RESISTORS <= resistorIndex)
            {
                resistorIndex = ((int)VIS72::CAL::CAL_NUM_RANGES_RESISTORS) - 1;
            }

            GetResistorValues( mypins, static_cast<VIS72_RESINDEX>( resistorIndex ), VIS72_RES_CAL, resistorValueRealM1D );
            GetResistorValues( mypins, static_cast<VIS72_RESINDEX>( resistorIndex ), VIS72_RES_IDEAL, resistorValueIdealM1D );

            const double overrange =  VIS72::VI::DPS_ICLAMP_OVERCALIBRATE * (2 * (*it).currentHigh);

            connectCalResistor( mypins, static_cast<VIS72_RESINDEX>( resistorIndex ) );
            //increment the resistorIndex so the next loop the following resistor will be selected 
            resistorIndex++;

            // calculate the current step on the fly , the range is going from 10% of the range to the max 
            double clampCurrentStepHighRange = ((*it).currentHigh - ((*it).currentHigh * 0.1 )) / ( XMLPARAM_nrSteps - 1);
            double clampCurrentStepLowRange = ((-(*it).currentLow) - ((*it).currentHigh * 0.1 )) / ( XMLPARAM_nrSteps - 1);

            // this loop is needed because the measurement must done on the negative current-side,
            // and at the positive current side, 0 == PositiveRange, 1 == negativeRange 
            // to distinguish between positive and negative range, testIdDefault is incremented with 500
            // this way a certain currentRange in positive direction runs from 0-129, negative range is 500-629
            // next range starts with 1000-1129 etc. 
            for( int posNegCount = 0; posNegCount < 2; ++posNegCount, testIdDefault += 500)
            {

                for( int testIdStepCounter = 0; testIdStepCounter < XMLPARAM_nrSteps ; ++testIdStepCounter )
                {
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
                        FVexp = resistorValueIdealM1D[ SITE_1 ][ 0 ] * ((*it).currentHigh + overrange);

                    }
                    else
                    {
                        if((VIS72::VI::NEAR_NULL_ERROR_VALUE > clampCurrentStepLowRange) && (0 < testIdStepCounter))
                        {
                            continue;
                        }
                    
                        // IclampExpect is needed for logging 
                        IclampExpect = (*it).currentLow + ( clampCurrentStepLowRange * testIdStepCounter );
                        FVexp = resistorValueIdealM1D[ SITE_1 ][ 0 ] * ((*it).currentLow - overrange);

                        // when the calculated IclampExpect is lower then what the DPS can theoretical deliver, skip this loop 
                        if( IclampExpect < ((*it).currentLow ))
                        {
                            continue;
                        }
                    }

                    // Set the force voltage
                    double VForce = (FVexp > 0 ? 2.5 : -2.5);
                    VI.ForceV(mypins, VForce, (*it).VOLTAGE_HIGH );
                    
                    // define limits
                    double limlo;
                    double limhi;
                    double accuracyLimitClamp = (2 * overrange) + (0.01 * IclampExpect);
                    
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
                    double IclampExpectLOG = (limlo + limhi) / 2.0;

                    // log the voltage as seen by the PVM at the point of clamping, if system is correct, the
                    // voltage should be in the ideal situation 5mV lower than the FVmeasRefM1D
                    // also the voltage must be normalised with the formula MVclampMeas-FVexp

                    // 1 is positiveRange
                    if( 1 == posNegCount )
                    {
                        VI.SetClampsI( mypins, IclampExpect, (*it).currentLow );
                    }
                    else
                    {
                        VI.SetClampsI( mypins, (*it).currentHigh , IclampExpect );
                    }

                    VI.SetAccuracy(mypins, VI_ACCURACY_LOW);
                    VI.SetSamplesAverageCount(mypins, 128 );
                    
                    // Settle
                    TIME.Wait( 200e-6 ); //stable wait, but could be optimized
                    
                    VI.StartMeasure(mypins, VI_MEASURE_I, VI_MEASURE_SAMPLES);
                    VI.Wait( mypins );

                    //read value 
                    VI.ReadMeasureAverage( mypins, MImeasM1D, IclampExpectLOG);

                    // logging the MI measured by the DPS 
                    // calculate the right testId 
                    int testIdDps = calculateTestIdDps( testIdDefault, testIdStepSize, testIdStepCounter,  true );

                    cmd.str("");
                    cmd << "MImeasvalue with DPS at Iclamp Point IRange " << (*it).currentHigh << "A";
                    
                    // 1 is positiveRange
                    if( 1 == posNegCount )
                    {
                        cmd << " (Positive)"; 
                    }
                    else
                    {
                        cmd << " (Negative)";
                    }

                    
                    // when the measured current is lower then the programmed current, log this as an fail,
                    // because this is not within spec 
                    utl_IPinML ipins = UTL_GetInternalPinML(mypins);
                    utl_IPinMLIter pinIter = ipins.Begin();
                    for( int i = 0; i < mypins.GetNumPins(); ++pinIter, ++i )
                    {
                        const int slotnr = (*pinIter).GetBoardSlot();
                        const int channr = (*pinIter).GetBoardChannel();
                        
                        DLOG::DLog(
                                testIdDps, 
                                slotnr, 
                                channr,
                                MImeasM1D[ SITE_1 ][ i ], 
                                IclampExpectLOG, 
                                limlo, 
                                limhi,
                                DLOG::DLOG_SCALE_AUTO, 
                                DLOG::DLOG_UNIT_AMP,
                                cmd.str().c_str());
                    }
                    
                    VI.ClearMeasurements(mypins);
                }
            }
        }

        VI.Gate(mypins, VI_GATE_OFF_HIZ);
        // Disconnect the pins in the selection after measurement 
        VI.Disconnect(mypins);
        oldpins = mypins;
    }
    cleanUpBoardCalRelays( oldpins, getDCVSelectMode() );

    return (dlogPassed) ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}

