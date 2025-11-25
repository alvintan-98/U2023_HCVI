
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
/// \file     vis72_LoadBoard_FV_MV_DUT.cpp
/// \brief    vis72_LoadBoard_FV_MV_DUT is used to check to FV_MV at dut side, also
///           the PVM measurement at dut-side is verified
///
///
/////////////////////////////////////////////////////////////////////////////////////

#include <iostream>
#include "vis72_LoadBoard_FV_MV_DUT.h"
#include "DMMDiag.h"
#include "LoadBoardSupport.h"

using namespace LTXC;
using namespace LTXC::DCVAPI;
using namespace LTXC::PHX_VIS72;
using namespace LTXC::PHX_VIS72::SEG1;
using namespace LTXC::PHX_VIS72::SEG1::HAWK;
using namespace VIS72::VI;
using namespace VIS72::VI::AD5560;
using namespace VIS72::VI::PCL;

//const variables
const double beyondCustomerSpecGuardBand = 1.0;
/**
 * RunTask is the "meat" of the vis72 diagnostic task.  This is where measurements are made,
 * and results are datalogged.
 *
 * @return single PASS/FAIL result of the task
 */
LTXC::DCVAPI::DiagStatus vis72_LoadBoard_FV_MV_DUT::RunTask()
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

    DCVSelectMode( SELECT_PARALLEL );
    DCVSelectFirstPins( mypins );

    DLOG::DLogTestTitle("DPS FV MV @ DUT", XMLPARAM_tnStart, XMLPARAM_tnEnd );
    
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
    
    // Initialize the DMM
    Init_DMM();

    /* Vector is filled with the ranges (which are according spec )
     * also the samplesize of the dps/pvm is filled in, but these
     * values are dummy values and should be determined during tests*/
    std::vector<VIS72_RANGES> FVRange;
    getDPSRangesandAveraging( FVRange );

    /* declare and ( initialize ) variables for this test */
    UTL::PinML oldpins = UTL_VOID;
    VIS72_DCVMETER dmm = DCVMETER_3458A;
    VIS72_DCVMETER dmmUsedDuringCalibration = DCVMETER_NONE;
    int testIdStepSize = 0;
    PinM dmm_diagpin;
    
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
    
    /* init of the loadboard, and cbit-pins */
    LoadBoardSupport().init_VIS72_TESTDIB();
    
    /*check if a dmm is present, and if so, which one */
    dmm = getDMMAvailable();

     /* test can only be performed when a DMM is connected */
    if( ( DCVMETER_NONE != dmm ) && !using_sim )
    {
        DMM().set_remote();
        DMM().SetInputResistance( 10.0E+09 );

        DMM().set_meter_config(
                DcvMeter::DCVM_VOLTS_DC,
                DcvMeter::DCVM_10_V,
                DcvMeter::DCVM_NULL_RATE,
                1e-5 );

        dmm_diagpin = "DmmPin";

        DMMDIAG.SetMeasureRate(dmm_diagpin, DMM_RATE_SLOW);

    }
    else
    {
        DLOG::DLogTestMessage( 1, "No DMM is present, Testcmd can not be executed without DMM" );
        dlogPassed = false;
        /* quit test immediately */
        return DCVAPI::DIAGSTATUS_FAIL;
    }
    /* calculate testIdstepsize for this run */
    /* the testIdstepsize is a multiplier in the function which calculates the
     * testId's.
     */
    testIdStepSize = ( XMLPARAM_maxNrSteps - 1 ) / ( XMLPARAM_nrSteps - 1 );

    DCVSelectMode( SELECT_PARALLEL );
    while( DCVSelectNextPins(mypins) )
    {
        // Get the DMM used during calibration to correct test numbers and limits
        dmmUsedDuringCalibration = GetDmmUsedCal( mypins );
        
        /* calculate the default offset, which is valid for each measurement (PVM, DPS(ADC) or DMM) */
        /* each VI-range the default is incremented with 1000 to be able to distinguish the different ranges
         * in the logs. therefore each pin selection the default is calculated again so it starts with the
         * default which belongs by the first range */
        int testIdDefault = calculateDefaultTestIdOffset( dmmUsedDuringCalibration, XMLPARAM_diagType);

        LoadBoardSupport().connect_ICL_Load( VIS72_TESTDIB_Channel_Select_All, VIS72_TESTDIB_ICL_R_None, VIS72_TESTDIB_ICL_C_None );

        VI.Connect( mypins, VI_TO_DUT, VI_MODE_REMOTE );
        VI.ConnectDZ( mypins, VI_MODE_REMOTE );
        
        VI.Gate(mypins, VI_GATE_ON);
        
        for( std::vector<VIS72_RANGES>::iterator it = FVRange.begin(); it != FVRange.end(); ++it, testIdDefault += 1000)
        {
            /* calculate voltage step on the fly, depending on FVRange and number of steps */
            double voltageStep = ( ( (*it).VOLTAGE_HIGH ) - (*it).VOLTAGE_LOW ) / ( XMLPARAM_nrSteps - 1);

            VI.SetAccuracy(mypins, VI_ACCURACY_HIGH);
            VI.SetMeasureVRange(mypins, (*it).VOLTAGE_HIGH );
            VI.SetSamplesAverageCount(mypins, 128 );

            VI.SetAccuracy(mypins, VI_ACCURACY_LOW);
            VI.SetMeasureVRange( mypins, (*it).VOLTAGE_HIGH );
            VI.SetSamplesAverageCount(mypins, 64 );

            VI.SetBandwidthV(mypins, VI_COMP_MIN_OVERSHOOT, 0.0); //works well

             /* when we perform "beyond customer spec" the measurement range is extended with the extra loopsteps below and above the normal range*/
            for( int testIdStepCounter = 0; testIdStepCounter < XMLPARAM_nrSteps ; ++testIdStepCounter )
            {
                /* Make 4 FloatM1D's with size of the number of pins available
                 * although the DMM has only one value, the result is stored in a FloatM1D,
                 * because calculating the normalized results is easy done when
                 * using FloatM1D variables. Also a measAverageNormalized and
                 * expectedResults variable is made for easy calculating normalized results
                 */
                FloatM1D measAverageValueDPS        (mypins.GetNumPins());
                FloatM1D measAverageValueForceV     (mypins.GetNumPins());
                FloatM1D measAverageNormalized      (mypins.GetNumPins());
                FloatM1D expectedResultsM1D         (mypins.GetNumPins());

                /* clear all previous measurement results */
                measAverageValueDPS     = 0.0;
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
                
                //////////////////////////////////////////////////////////////////////
                //                   DMM MV measurement                             //
                //////////////////////////////////////////////////////////////////////
                
                double dmm_result;
                double exp_result = vForce;
                bool dmm_100V = false;
                if(!dmm_100V && (10.0 <= exp_result))
                {
                    dmm_100V = true;
                    DMM().set_meter_config(
                            DcvMeter::DCVM_VOLTS_DC,
                            DcvMeter::DCVM_100_V,
                            DcvMeter::DCVM_NULL_RATE,
                            1e-4 );
                    DMMDIAG.WriteString(dmm_diagpin, "FIXEDZ ON");
                }

                if(dmm_100V && (10.0 > exp_result))
                {
                    dmm_100V = false;
                    DMM().set_meter_config(
                            DcvMeter::DCVM_VOLTS_DC,
                            DcvMeter::DCVM_10_V,
                            DcvMeter::DCVM_NULL_RATE,
                            1e-5 );
                    DMMDIAG.WriteString(dmm_diagpin, "FIXEDZ ON");
                }
                
                for( int count = 0; count < mypins.GetNumPins(); count++ )
                {

                    LoadBoardSupport().connect_DMM_to_Icl(static_cast<VIS72_TESTDIB_Channel_Select_ICL>(0x01 << count ) ,VIS72_TESTDIB_ICL_R_None ,VIS72_TESTDIB_DMM_ICL_DCVoltage_Meas );
                 
                    // Measure current with DMM
                    DMM().make_meter_measurement(dmm_result, exp_result);
                    measAverageValueForceV[ SITE_1 ][ count ] = dmm_result;
                }
                
                double accuracyLimit;

                int testId = 0;
                int testIdDMM = calculateTestIdDmm( dmm, testIdDefault, testIdStepSize, testIdStepCounter );
                accuracyLimit = calculateAccuracyLimitDps( exp_result );

                cmd.str("");
                cmd << "Vmeasure vForce with DMM, Range " << (*it).VOLTAGE_HIGH << "V";

                /* log multiPins results */
                dlogPassed &= logMultiPinsResult(
                        mypins,
                        testIdDMM,
                        measAverageValueForceV,
                        exp_result,
                        ( accuracyLimit  ),
                        DLOG::DLOG_SCALE_AUTO,
                        DLOG::DLOG_UNIT_VOLT,
                        cmd );
                
                //////////////////////////////////////////////////////////////////////
                //                  PVM MV measurement                              //
                //////////////////////////////////////////////////////////////////////
                FloatM1D measAverageValuePVM     (mypins.GetNumPins());
                VI.SetAccuracy(mypins, VI_ACCURACY_HIGH);
                VI.StartMeasure(mypins, VI_MEASURE_V, VI_MEASURE_SAMPLES);
                VI.Wait(mypins);
                VI.ReadMeasureAverage(mypins, measAverageValuePVM, exp_result );
                VI.ClearMeasurements(mypins);
                
                FloatM1D pvmmeas_norm( mypins.GetNumPins() );
         
                pvmmeas_norm = ( measAverageValuePVM - measAverageValueForceV ) + exp_result;

                accuracyLimit =  calculateAccuracyLimitPvm( dmm, *it,  exp_result );
                // we verify the accuracy of the DPS
                testId = calculateTestIdPvm( testIdDefault, testIdStepSize, testIdStepCounter );
                cmd << "Vmeasure vForce with PVM, Range " << (*it).VOLTAGE_HIGH << "V";

                /* log multiPins results */
                dlogPassed &= logMultiPinsResult(
                        mypins,
                        testId,
                        pvmmeas_norm,
                        vExpected,
                        accuracyLimit * XMLPARAM_guardBand ,
                        DLOG::DLOG_SCALE_AUTO,
                        DLOG::DLOG_UNIT_VOLT,
                        cmd );

                //////////////////////////////////////////////////////////////////////
                //                  DPS MV measurement                              //
                //////////////////////////////////////////////////////////////////////
                VI.SetAccuracy(mypins, VI_ACCURACY_LOW);
                VI.SetMeasureVRange( mypins, (*it).VOLTAGE_HIGH );
                VI.SetSamplesAverageCount(mypins, 64 );
                VI.StartMeasure(mypins, VI_MEASURE_V, VI_MEASURE_SAMPLES);
                VI.Wait(mypins);

                VI.ReadMeasureAverage(mypins, measAverageValueDPS, measAverageValueForceV );
                            
                /* normalize the measured values */
                measAverageNormalized = ( ( measAverageValueDPS - measAverageValueForceV ) + expectedResultsM1D );

                testId = calculateTestIdDps( testIdDefault, testIdStepSize, testIdStepCounter );
                cmd << "Vmeasure vForce with DPS ADC, Range " << (*it).VOLTAGE_HIGH << "V";

                //log multiPins result
                dlogPassed &= logMultiPinsResult(
                        mypins,
                        testId,
                        measAverageNormalized,
                        vExpected,
                        (  calculateAccuracyLimitADCDps( *it, vExpected ) * XMLPARAM_guardBand ),
                        DLOG::DLOG_SCALE_AUTO,
                        DLOG::DLOG_UNIT_VOLT,
                        cmd );
                
                VI.ClearMeasurements(mypins);
            }
        }

        VI.Gate(mypins, VI_GATE_OFF_HIZ);
        VI.Disconnect( mypins );

        oldpins = mypins;
    }
    /* clean up the board relays, so the next testrun we have a fresh start */
    cleanUpBoardCalRelays( oldpins, getDCVSelectMode() );

    return (dlogPassed) ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}
