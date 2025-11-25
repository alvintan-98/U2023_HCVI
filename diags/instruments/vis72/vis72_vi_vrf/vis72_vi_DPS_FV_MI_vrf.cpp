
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
/// \file     vis72_vi_DPS_FV_MI_vrf.cpp
/// \brief
///
///
/////////////////////////////////////////////////////////////////////////////////////

#include <iostream>
#include <fstream>
#include <string>
#include "vis72_vi_DPS_FV_MI_vrf.h"

using namespace LTXC;
using namespace LTXC::DCVAPI;
using namespace LTXC::PHX_VIS72::SEG1;
using namespace LTXC::PHX_VIS72::SEG1::HAWK;

//const variables
const double beyondCustomerSpecGuardBand = 1.0;

/**
 * RunTask is the "meat" of the vis72 diagnostic task.  This is where measurements are made,
 * and results are datalogged.
 *
 * @return single PASS/FAIL result of the task
 */
LTXC::DCVAPI::DiagStatus vis72_vi_DPS_FV_MI_vrf::RunTask()
{
    /* Variable, which is return value for RunTask, default true, false when test failed */
    bool dlogPassed(true);
    bool retrieveXmlParams( true );
    /* Parameters which are retrieved from the XML file */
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

    DLOG::DLogTestTitle("DPS FV MI Vrf", XMLPARAM_tnStart, XMLPARAM_tnEnd );
    
    DCVSelectMode( SELECT_PARALLEL );
    DCVSelectFirstPins( mypins );
        
    if( false == retrieveXmlParams )
    {
        DLOG::DLogFailMessage( (*mypins.Begin()).GetSlotNumber()[ SITE_1 ], 0, 0, "Error while retrieving parameters from XML", "");
        return DCVAPI::DIAGSTATUS_FAIL;
    }

    /* Vector is filled with the ranges (which are according spec )
     * also the samplesize of the dps/pvm is filled in, but these
     * values are dummy values and should be determined during tests*/

    std::vector<VIS72_RESISTORS_IRANGES> IRanges;
    getIRangesandAveraging( IRanges );

    /* declare and ( initialize ) variables for this test */
    UTL::PinML oldpins = UTL_VOID;
    VIS72_DCVMETER dmmUsedDuringCalibration = DCVMETER_3458A;
    int testIdStepSize = 0;



    //necessary for variable STD_Log comment
    std::ostringstream cmd;

    //check if any of the retrieved parameters are invalid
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
    /* check if one of the valid numbers of max steps is selected,  */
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
    /* terminate the test immediately because one or more XML parameters were incorrect */
    if( false == dlogPassed )
    {
        return DCVAPI::DIAGSTATUS_FAIL;
    }

    /* calculate testIdstepsize for this run */
    /* the testIdstepsize is a multiplier in the function which calculates the
     * testId's.
     */
    testIdStepSize = ( XMLPARAM_maxNrSteps - 1 ) / ( XMLPARAM_nrSteps - 1 );

    // fill allpins with all 72 channels from all selected boards
    DCVSelectMode(SELECT_PER_BOARD);
    PinML allpins;
    while( DCVSelectNextPins(mypins) )
    {
        int slotnr = GetSlotNumber(mypins[0]);
        for(int i = 1; i <= 72; ++i)
        {
            std::stringstream pin_str;
            pin_str << "Slot" << slotnr << "_VI_" << i;
            allpins += pin_str.str().c_str();
        }        
    }
    
    // make sure all channels on the board are not floating
    VI.Gate(allpins, VI_GATE_OFF_LOZ);
    VI.ForceV(allpins, 0.0, 20.0);
    VI.SetMeasureIRange(mypins, 25e-3);
    VI.Connect( allpins, VI_TO_DUT, VI_MODE_LOCAL );
    VI.ConnectDZ( allpins, VI_MODE_LOCAL );
    // give the channels time to settle
    TIME.Wait(1);
    
    /* with PVM the selection of the pins must be SELECT_PER_CALSEGMENT
    * which means that 3 channels at a time can be measured */
    DCVSelectMode( SELECT_PER_CALSEGMENT );
    
    while( DCVSelectNextPins(mypins) )
    {
        // Get the DMM used during calibration to correct test numbers and limits
        //dmmUsedDuringCalibration = GetDmmUsedCal( mypins );
        
        connectBoardCalRelays( oldpins, mypins, SELECT_PER_CALSEGMENT, MODE_MI );

        /* calculate the default offset, which is valid for each measurement (PVM, DPS(ADC) or DMM) */
        /* each VI-range the default is incremented with 1000 to be able to distinguish the different ranges
         * in the logs. therefore each pinselection the default is calculated again so it starts with the
         * default which belongs by the first range */
        int testIdDefault = calculateDefaultTestIdOffset( dmmUsedDuringCalibration, XMLPARAM_diagType);

        int resistorIndex = 0;

        for( std::vector<VIS72_RESISTORS_IRANGES>::iterator it = IRanges.begin(); it != IRanges.end(); ++it, testIdDefault += 1000)
        {
            FloatM1D resistorValueRealM1D( mypins.GetNumPins() );
            FloatM1D resistorValueIdealM1D( mypins.GetNumPins() );

            // Get the resistor values from cal and ideal
            GetResistorValues( mypins, static_cast<VIS72_RESINDEX>( resistorIndex ), VIS72_RES_CAL, resistorValueRealM1D );
            GetResistorValues( mypins, static_cast<VIS72_RESINDEX>( resistorIndex ), VIS72_RES_IDEAL, resistorValueIdealM1D );

            /* calculate current step on the fly, depending on currentRange and number of steps */
            double currentStep = ( ( (*it).currentHigh - (*it).currentLow ) ) / ( XMLPARAM_nrSteps - 1);

            VI.Connect( mypins, VI_TO_DUT, VI_MODE_REMOTE );
            VI.ConnectDZ( mypins, VI_MODE_REMOTE );

            /* set the range of the PVM */
            VI.SetAccuracy( mypins, VI_ACCURACY_HIGH);
            VI.SetMeasureVRange(mypins,(*it).VOLTAGE_HIGH);
            VI.SetSamplesAverageCount(mypins, 128 );

            /* set the range of the MI */
            VI.SetAccuracy(mypins, VI_ACCURACY_LOW);
            VI.SetSamplesAverageCount(mypins, 1024 );
            VI.SetBandwidthV(mypins, VI_COMP_MIN_OVERSHOOT, 0.0);
            
            // Connect the load
            connectCalResistor( mypins, static_cast<VIS72_RESINDEX>( resistorIndex ) );
            /*increment the resistorIndex so the next loop the following resistor will be selected */
            ++resistorIndex;

            if((*it).currentHigh > VIS72::VI::MAX_I_MI4)
            {
                VI.SetMeasureIRange(mypins, (*it).currentHigh);
                VI.Force(mypins, VI_FORCE_V, 0.0, (*it).VOLTAGE_HIGH, (*it).currentHigh, -100.0e-3);
                VI.Gate(mypins, VI_GATE_ON);
            }
            else
            {
                // switch to the 25mA first to charge the calbus capacitance
                VI.SetMeasureIRange(mypins, VIS72::VI::MAX_I_FV2);
                VI.Force(mypins, VI_FORCE_V, 0.0, (*it).VOLTAGE_HIGH, VIS72::VI::MAX_I_FV2, VIS72::VI::MIN_I_FV2);
                VI.Gate(mypins, VI_GATE_ON);
                TIME.Wait(0.01);
                // now switch to the actual range
                VI.SetMeasureIRange(mypins, (*it).currentHigh);
            }

            /* when we perform "beyond customer spec" the measurement range is extended with the extra loopsteps below and above the normal range*/
            for( int testIdStepCounter = 0; testIdStepCounter < XMLPARAM_nrSteps; ++testIdStepCounter )
            {
                // M1D declaration and initialization which is going to be used for PVM
                FloatM1D measAverageValueForceV(mypins.GetNumPins());
                FloatM1D MImeasM1D(mypins.GetNumPins());
                
                // Variables needed for normalization and logging of the measurements
                FloatM1D MItargetM1D(mypins.GetNumPins(), 0.0);
                FloatM1D MIdeltaM1D(mypins.GetNumPins(), 0.0);
                FloatM1D MIexpM1D(mypins.GetNumPins(), 0.0);
                FloatM1D MIlogM1D(mypins.GetNumPins(), 0.0);

                // calculate MIexp en FVexp which runs from -currentRange to +currentRange
                double MIexp = ( currentStep * testIdStepCounter) + (*it).currentLow;

                // calculate FVexp = ideal Voltage by U=I*R  (R= Rideal 0)
                double FVexp = ( resistorValueIdealM1D[ SITE_1 ][ 0 ]  *  MIexp );
                double FVForce = FVexp;
                
                // for simulation purpose
                measAverageValueForceV =  ( resistorValueIdealM1D[ SITE_1 ][ 0 ]  *  MIexp );

                VI.ForceV( mypins, FVForce, (*it).VOLTAGE_HIGH );
                
                // The clamps influence the -5uA in the 5uA range.
                // This is due to the capacitance on the input of the PVM
                // At -5uA the DPS only has 500nA left to charge the input of the PVM
                // which is not enough to be done charge before the end of the PVm settling time.
                VI_DIAGS().RegWrite(mypins, HAWK::AD5560_CLH_DAC_X1, 0xFFFF7FFF);
                VI_DIAGS().RegWrite(mypins, HAWK::AD5560_CLL_DAC_X1, 0xFFFF0000);
                
                TIME.Wait( 0.1 ); //stable wait, but could be optimized
                
                if((10.0e-6 > (*it).currentHigh) && (0 == testIdStepCounter))
                {
                    TIME.Wait( 1 );                        
                }
                
                VI.SetAccuracy(mypins, VI_ACCURACY_HIGH);
                if(10.0e-6 > (*it).currentHigh)
                {
                    VI.SetSamplesAverageCount(mypins, 1024 );
                    VI.StartMeasure(mypins, VI_MEASURE_V, VI_MEASURE_SAMPLES);
                    VI.Wait(mypins);
                    VI.ClearMeasurements(mypins);
                    VI.SetSamplesAverageCount(mypins, 128 );
                }
                VI.StartMeasure(mypins, VI_MEASURE_V, VI_MEASURE_SAMPLES);

                TIME.Wait( 0.05 ); //stable wait, but could be optimized
                
                VI.ReadMeasureAverage(mypins, measAverageValueForceV, measAverageValueForceV);
                
                // calculate the right testId
                int testIdPVM = calculateTestIdPvm( testIdDefault, testIdStepSize, testIdStepCounter );
                double accuracyLimit = calculateAccuracyLimitDps( FVexp );

                cmd << "Vmeasure vForce with PVM, Range " << (*it).VOLTAGE_HIGH << "V Currentrange MI " << (*it).currentHigh << "A";
                // log multiPins results
                dlogPassed &= logMultiPinsResult(
                        mypins,
                        testIdPVM,
                        measAverageValueForceV,
                        FVexp,
                        ( accuracyLimit * XMLPARAM_guardBand ),
                        DLOG::DLOG_SCALE_AUTO,
                        DLOG::DLOG_UNIT_VOLT,
                        cmd );
                
                VI.ClearMeasurements(mypins);
                
                VI.SetAccuracy(mypins, VI_ACCURACY_LOW);
                VI.StartMeasure(mypins, VI_MEASURE_I, VI_MEASURE_SAMPLES);

                TIME.Wait( 0.05 ); //stable wait, but could be optimized
                
                VI.ReadMeasureAverage ( mypins , MImeasM1D, MIexp );

                int testIdMI = calculateTestIdDps( testIdDefault, testIdStepSize, testIdStepCounter );                
                accuracyLimit = calculateAccuracyLimitsMIDps( (*it).currentHigh, MIexp, FVexp );

                MIexpM1D = MIexp;
                MItargetM1D = measAverageValueForceV / resistorValueRealM1D;
                MIdeltaM1D = MItargetM1D - MIexpM1D;
                MIlogM1D = MImeasM1D - MIdeltaM1D;

                cmd << "Imeasure  with DPS " << (*it).currentHigh << "A";
                dlogPassed &= logMultiPinsResult(
                        mypins,
                        testIdMI,
                        MIlogM1D,
                        MIexp,
                        ( accuracyLimit * XMLPARAM_guardBand ),
                        DLOG::DLOG_SCALE_AUTO,
                        DLOG::DLOG_UNIT_AMP,
                        cmd );
                
                VI.ClearMeasurements(mypins);
            }
            
            VI.ForceV(mypins, 0.0, (*it).VOLTAGE_HIGH);
            TIME.Wait( 0.005 ); //stable wait, but could be optimized
            
            // leave the channel in a non floating state
            VI.Gate(mypins, VI_GATE_OFF_LOZ);
        }
        
        // leave the channel in a non floating state
        VI.Gate(mypins, VI_GATE_OFF_LOZ);
        VI.ForceV(mypins, 0.0, 20.0);
        VI.SetMeasureIRange(mypins, 25e-3);
        VI.Connect( mypins, VI_TO_DUT, VI_MODE_LOCAL );
        VI.ConnectDZ( mypins, VI_MODE_LOCAL );
        
        oldpins = mypins;
    }
    
    VI.Gate(allpins, VI_GATE_OFF_HIZ);
    VI.Disconnect(allpins);
    
    // clean up the last settings, otherwise the next test won't run correctly
    cleanUpBoardCalRelays( oldpins, getDCVSelectMode() );

    return (dlogPassed) ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}
