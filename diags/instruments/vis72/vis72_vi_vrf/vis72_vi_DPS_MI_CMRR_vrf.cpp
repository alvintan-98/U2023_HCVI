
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
/// \file     vis72_vi_DPS_MI_CMRR_vrf.cpp
/// \brief
///
///
/////////////////////////////////////////////////////////////////////////////////////

#include <iostream>
#include <fstream>
#include <string>
#include "vis72_vi_DPS_MI_CMRR_vrf.h"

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
LTXC::DCVAPI::DiagStatus vis72_vi_DPS_MI_CMRR_vrf::RunTask()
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

    DLOG::DLogTestTitle("DPS MI CMRR", XMLPARAM_tnStart, XMLPARAM_tnEnd );
    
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
    std::vector<VIS72_RANGES> FVRange;
    getDPSRangesandAveraging( FVRange );
    
    std::vector<VIS72_RESISTORS_IRANGES> IRanges;
    getIRangesandAveraging( IRanges );
    

    /* declare and ( initialize ) variables for this test */
    UTL::PinML oldpins = UTL_VOID;
    VIS72_DCVMETER dmm = DCVMETER_3458A;
    VIS72_DCVMETER dmmUsedDuringCalibration = DCVMETER_3458A;
    int testIdStepSize = 0;

    //necessary for variable STD_Log comment
    std::ostringstream cmd;

    // check if any of the retrieved parameters is invalid
    switch(XMLPARAM_nrSteps)
    {
    case 5:
        break;
    case 17:
        break;
    case 65:
        break;
    case 129:
        break;
    default:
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

    DCVSelectMode( SELECT_PER_PVM );
    while( DCVSelectNextPins(mypins) )
    {
        // Get the DMM used during calibration to correct test numbers and limits
        
        /* calculate the default offset, which is valid for each measurement (PVM, DPS(ADC) or DMM) */
        /* each VI-range the default is incremented with 1000 to be able to distinguish the different ranges
         * in the logs. therefore each pin selection the default is calculated again so it starts with the
         * default which belongs by the first range */
        int testIdDefault = calculateDefaultTestIdOffset( dmmUsedDuringCalibration, XMLPARAM_diagType);

        int testId = 0;

        VI.Connect( mypins, VI_TO_DUT, VI_MODE_LOCAL );
        VI.ConnectDZ( mypins, VI_MODE_LOCAL );
        VI.Gate(mypins, VI_GATE_ON);
        
        for( std::vector<VIS72_RESISTORS_IRANGES>::iterator it = IRanges.begin(); it != IRanges.end(); ++it, testIdDefault += 1000)
        {
            /* calculate voltage step on the fly, depending on FVRange and number of steps */
            double voltageStep = ( ( (*it).VOLTAGE_HIGH ) - (*it).VOLTAGE_LOW ) / ( XMLPARAM_nrSteps - 1);

            VI.SetAccuracy(mypins, VI_ACCURACY_HIGH);
            VI.SetMeasureVRange(mypins, (*it).VOLTAGE_HIGH );
            VI.SetSamplesAverageCount(mypins, 1024 );
            VI.SetBandwidthV(mypins, VI_COMP_MIN_OVERSHOOT, 0.0);
            
            VI.ForceV(mypins, 0, (*it).VOLTAGE_HIGH);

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
            for( int testIdStepCounter = 0; testIdStepCounter < XMLPARAM_nrSteps ; ++testIdStepCounter )
            {
                /* Make 4 FloatM1D's with size of the number of pins available
                 * although the DMM has only one value, the result is stored in a FloatM1D,
                 * because calculating the normalized results is easy done when
                 * using FloatM1D variables. Also a measAverageNormalized and
                 * expectedResults variable is made for easy calculating normalized results
                 */
                
                double MIexp = 0.0; //we expect 0 ampere because we do a cmmr-test at 0mA
                FloatM1D measAverageValueForceV     (mypins.GetNumPins());
                FloatM1D expectedResultsM1D         (mypins.GetNumPins());
                FloatM1D MImeasM1D(mypins.GetNumPins());
               
                /* clear all previous measurement results */
                measAverageValueForceV  = 0.0;

                /* calculate vForce (it will be overwritten when going beyond customer spec )*/
                /* in the formula is taken in to account that all steps below spec must be subtracted*/
                double vForce = (voltageStep * testIdStepCounter) + ((*it).VOLTAGE_LOW);

                /* needed for logging, because between the programmed voltage and the expected voltage
                 is an difference of 0.5Volt when going below or above spec */
                double vExpected = vForce;

                /* needed for normalization of the values */
                expectedResultsM1D = vForce;

                VI.ForceV(mypins, vForce, (*it).VOLTAGE_HIGH);

                TIME.Wait( 0.1 ); //stable wait, but could be optimized
                
                /*****************MV_PVM********************************************************/
                VI.SetAccuracy(mypins, VI_ACCURACY_HIGH);
                VI.StartMeasure(mypins, VI_MEASURE_V, VI_MEASURE_SAMPLES);
                VI.Wait(mypins);
                VI.ReadMeasureAverage(mypins, measAverageValueForceV, vExpected );

                // we verify the accuracy of the DPS
                testId = calculateTestIdPvm( testIdDefault, testIdStepSize, testIdStepCounter );
                cmd << "Vmeasure vForce with PVM, Range " << (*it).VOLTAGE_HIGH << "V CurrentRange " << (*it).currentHigh << "A";

                /* log multiPins results */
                dlogPassed &= logMultiPinsResult(
                        mypins,
                        testId,
                        measAverageValueForceV,
                        vExpected,
                        ( calculateAccuracyLimitDps( vExpected ) * XMLPARAM_guardBand ),
                        DLOG::DLOG_SCALE_AUTO,
                        DLOG::DLOG_UNIT_VOLT,
                        cmd );
                
                /*****************MI_DPS********************************************************/
                
                //for the first 2 current-ranges 5 and 25uA, the clamps influence the CMMR
                //so disabling them is needed.
                if( (*it).currentHigh < 50e-6 )
                {
                    VI_DIAGS().RegWrite(mypins, HAWK::AD5560_CLH_DAC_X1, 0xFFFF7FFF);
                    VI_DIAGS().RegWrite(mypins, HAWK::AD5560_CLL_DAC_X1, 0xFFFF0000);
                }
                
                TIME.Wait( 0.1 ); //stable wait, but could be optimized
                
                VI.SetMeasureIRange(mypins, (*it).currentHigh);
                
                VI.ClearMeasurements(mypins);
                
                VI.SetAccuracy(mypins, VI_ACCURACY_LOW);
                VI.StartMeasure(mypins, VI_MEASURE_I, VI_MEASURE_SAMPLES);

                TIME.Wait( 0.05 ); //stable wait, but could be optimized
                
                VI.ReadMeasureAverage ( mypins , MImeasM1D, MIexp );

                int testIdMI = calculateTestIdDps( testIdDefault, testIdStepSize, testIdStepCounter, true );                
                double accuracyLimit = calculateAccuracyLimitsMIDps( (*it).currentHigh, MIexp, vExpected );
    
                cmd << "Imeasure with DPS " << (*it).currentHigh << "A";
                dlogPassed &= logMultiPinsResult(
                        mypins,
                        testIdMI,
                        MImeasM1D,
                        MIexp,
                        ( accuracyLimit * XMLPARAM_guardBand),
                        DLOG::DLOG_SCALE_AUTO,
                        DLOG::DLOG_UNIT_AMP,
                        cmd );
                
                VI.ClearMeasurements(mypins);
            }
        } //for( std::vector<VIS72_RESISTORS_IRANGES>::iterator it

        VI.Gate(mypins, VI_GATE_OFF_HIZ);
        VI.Disconnect( mypins );
        VI.ConnectDZ( mypins, VI_MODE_REMOTE );

        oldpins = mypins;
    }
    
    return (dlogPassed) ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}
