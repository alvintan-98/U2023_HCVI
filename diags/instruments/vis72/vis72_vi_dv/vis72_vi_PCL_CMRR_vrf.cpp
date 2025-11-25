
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
/// \file     vis72_vi_PCL_CMRR_vrf.cpp
/// \brief
///
///
/////////////////////////////////////////////////////////////////////////////////////

#include <iostream>
#include "vis72_vi_PCL_CMRR_vrf.h"
#include "Keithley_GPIBSupport.h"
#include "Delta_PSU_EthSupport.h"
#include "DMMDiag.h"

using namespace LTXC;
using namespace LTXC::DCVAPI;
using namespace LTXC::PHX_VIS72::SEG1;
using namespace LTXC::PHX_VIS72::SEG1::HAWK;

/**
 * RunTask is the "meat" of the vis72 diagnostic task.  This is where measurements are made,
 * and results are datalogged.
 *
 * General note:
 * This verification verifies the PCL by sourcing or sinking current to/from the DPS of the same channel.
 * This means that both the PCL and DPS need to be connected, which is normally not allowed for the user.
 * To accomplish this, the PCl is controlled by API calls, while the DPS is controlled using register commands.
 *
 * @return single PASS/FAIL result of the task
 */
LTXC::DCVAPI::DiagStatus vis72_vi_PCL_CMRR_vrf::RunTask()
{
    /* Variable, which is return value for RunTask, default true, false when test failed */
    bool dlogPassed(true);
    bool retrieveXmlParams( true );
    
    // Parameters which are retrieved from the XML file
    int     XMLPARAM_tnStart = 0;
    int     XMLPARAM_tnEnd = 0;
    int     XMLPARAM_nrSteps;
    double  XMLPARAM_guardBand;
    double  XMLPARAM_current;
    int     XMLPARAM_diagType; //0=Customer Verification, 1=Factory Verification, 2=Characterization
    int     XMLPARAM_maxNrSteps;
    UTL::PinML mypins = UTL_VOID;

    retrieveXmlParams &= DiagSupportAPI::GetCharParameter("TN_START",XMLPARAM_tnStart );
    retrieveXmlParams &= DiagSupportAPI::GetCharParameter("TN_END",XMLPARAM_tnEnd );
    retrieveXmlParams &= DiagSupportAPI::GetCharParameter("NR_STEPS",XMLPARAM_nrSteps );
    retrieveXmlParams &= DiagSupportAPI::GetCharParameter("GUARD_BAND",XMLPARAM_guardBand );
    retrieveXmlParams &= DiagSupportAPI::GetCharParameter("DIAG_TYPE",XMLPARAM_diagType );
    retrieveXmlParams &= DiagSupportAPI::GetCharParameter("MAX_NR_STEPS",XMLPARAM_maxNrSteps );
    retrieveXmlParams &= DiagSupportAPI::GetCharParameter("CURRENT",XMLPARAM_current );

    DLOG::DLogTestTitle("PCL CMRR vrf", XMLPARAM_tnStart, XMLPARAM_tnEnd );
    
    DCVSelectMode( SELECT_PARALLEL );
    DCVSelectFirstPins( mypins );

    if( false == retrieveXmlParams )
    {
        DLOG::DLogFailMessage( (*mypins.Begin()).GetSlotNumber()[ SITE_1 ], 0, 0, "Error while retrieving parameters from XML", "");
        return DCVAPI::DIAGSTATUS_FAIL;
    }

    /* Vector is filled with the ranges (which are according spec )
     * also the samplesize of the dps/pvm is filled in, but these
     * values are dummy values and should be determined during tests
     */
    std::vector<VIS72_FI_RANGES> FIRange;
    getPCLRangesandAveraging( FIRange );

    // declare and ( initialize ) variables for this test
    UTL::PinML oldpins = UTL_VOID;

    int testIdStepSize = 0;
    
    //check if any of the retrieved parameters are invalid
    if(
        ( 5     !=  XMLPARAM_nrSteps ) &&
        ( 17    !=  XMLPARAM_nrSteps ) &&
        ( 33    !=  XMLPARAM_nrSteps ) &&
        ( 65    !=  XMLPARAM_nrSteps ) &&
        ( 129   !=  XMLPARAM_nrSteps )
      )
    {
        dlogPassed = false;
        DLOG::DLogFailMessage( (*mypins.Begin()).GetSlotNumber()[ SITE_1 ], 0, 0, "Number of test steps was not valid, for this test the max is 65", "");
        // for aligning DV results with verify results. the number of steps cant be larger than 65
    }
    // check if one of the valid numbers of max steps is selected
    if( 129 !=  XMLPARAM_maxNrSteps )
    {
        dlogPassed = false;
        DLOG::DLogFailMessage( (*mypins.Begin()).GetSlotNumber()[ SITE_1 ], 0, 0, "Number of maximum test steps was not valid", "");
        std::cout << "XMLPARAM_maxNrSteps" << XMLPARAM_maxNrSteps << std::endl;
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

    if (using_sim)
    {
        DLOG::DLogTestMessage( 1, "Test cannot be runned in simulation" );
        return DCVAPI::DIAGSTATUS_PASS;
    }

    // Initialize the DMM
    Init_DMM();
    
    //necessary for variable STD_Log comment
    std::ostringstream cmd;

    PinM dmm_diagpin;
    VIS72_DCVMETER dmm = DCVMETER_3458A;
    VIS72_DCVMETER dmmUsedDuringCalibration = DCVMETER_NONE;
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
        DLOG::DLogTestMessage( 1, "No DMM is present, Test can not be executed without DMM" );
        dlogPassed = false;
        /* quit test immediately */
        return DCVAPI::DIAGSTATUS_FAIL;
    }

    testIdStepSize = ( XMLPARAM_maxNrSteps - 1 ) / ( XMLPARAM_nrSteps - 1 );
    
    DCVSelectMode( SELECT_SERIAL );
    while( DCVSelectNextPins(mypins) )
    {
        std::cout << "Connect channel " << (*UTL_GetInternalPinML(mypins).Begin()).GetBoardChannel() << std::endl;
      
        TIME.Wait( 300e-6 ); //stable wait, but could be optimized

        int testIdDefault = calculateDefaultTestIdOffset(dmmUsedDuringCalibration, XMLPARAM_diagType);
        
        VI.SetAccuracy(mypins,VI_ACCURACY_LOW);

        for( std::vector<VIS72_FI_RANGES>::iterator it = FIRange.begin(); it != FIRange.end(); ++it, testIdDefault += 1000 )
        {
            VI.Gate(mypins, VI_GATE_OFF_HIZ);
            TIME.Wait( 0.01 ); //stable wait, but could be optimized
            // Disconnect the pins before any setting can be made
            VI.Disconnect(mypins);
            TIME.Wait( 0.01 ); //stable wait, but could be optimized
            
            // clear PCL alarms
            VI_DIAGS().RegWrite(
                    mypins, 
                    HAWK::PCL_STATUS, 
                    HAWK::PCL_STATUS_ALM        |
                    HAWK::PCL_STATUS_PCL_OVLD   |
                    HAWK::PCL_STATUS_ALM_WE     |
                    HAWK::PCL_STATUS_PCL_OVLD_WE  );
        
            VI.ForceI( mypins, (*it).MINIMUM_CURRENT, (*it).CURRENT );
            TIME.Wait( 0.01 ); //stable wait, but could be optimized
            VI.Connect( mypins, VI_TO_DUT, VI_MODE_REMOTE );
            TIME.Wait( 0.01 ); //stable wait, but could be optimized
            
            // Set PCL Average count to 128
            VI.SetSamplesAverageCount(mypins, 128 );
            
            //we want 33 voltage steps across the whole voltage range.
            /* calculate voltage step on the fly, depending on FVRange and number of steps */
            double voltageStep = ( (*it).VOLTAGE ) / ( XMLPARAM_nrSteps - 1);

            //Set PCL force current value
            VI.ForceI( mypins, (*it).MINIMUM_CURRENT, (*it).CURRENT );

/////////////////////////////////////////////////////////////////////////////////
//                  init Keithley                                              //
/////////////////////////////////////////////////////////////////////////////////
            Keithley_GPIBSupport().initKeithley2400();
            Keithley_GPIBSupport().setModeForceVoltage( KEITHLEY_20_V, 1.0, true );
            Keithley_GPIBSupport().setVoltage( 0 );
            Keithley_GPIBSupport().setOutputOn();

            //switch DMM to current to be sure the amount of current needed can run.
            DMM().ConnectDVMCurrent(0); //the meter is used with front-measurement directly to the loadboard
            // for DV we start with testId 0 (below spec) and 139 is above spec )
            // for factory/customer we start with 10 and ends with  138
            for( int testIdCurrentStepCounter = 0; testIdCurrentStepCounter < 2 ; ++testIdCurrentStepCounter)
            {
                double currentPCL = 0;
                if( 0 == testIdCurrentStepCounter  )
                {
                    currentPCL = (*it).MINIMUM_CURRENT;
                }
                else if( 1 == testIdCurrentStepCounter )
                {
                    testIdDefault += 100000; 
                    currentPCL = (*it).CURRENT * XMLPARAM_current;
                }

                VI.ForceI( mypins, currentPCL, (*it).CURRENT );
                
                for( int testIdVoltageStepCounter = 0; testIdVoltageStepCounter < XMLPARAM_nrSteps; ++testIdVoltageStepCounter )
                {
                    if (FPGA_STATUS_PCL_ALM == (FPGA_STATUS_PCL_ALM & VI_DIAGS().RegRead(mypins, FPGA_STATUS)))
                    {
                        std::cout << "PCL_ALARM!" << std::endl;
                        // clear PCL alarms
                        VI_DIAGS().RegWrite(
                                mypins, 
                                HAWK::PCL_STATUS, 
                                HAWK::PCL_STATUS_ALM        |
                                HAWK::PCL_STATUS_PCL_OVLD   |
                                HAWK::PCL_STATUS_ALM_WE     |
                                HAWK::PCL_STATUS_PCL_OVLD_WE  );
                    }
                    // calculate the forceV
                    double vForce = ( voltageStep * testIdVoltageStepCounter );
                    
                    Keithley_GPIBSupport().setVoltage( vForce );
                    
                    TIME.Wait( 0.1 );

                    VI.Gate( mypins, VI_GATE_ON );

                    TIME.Wait( 0.2 ); //stable wait but could be optimized
                    
//////////////////////////////////////////////////////////////////////////////////
//           now perform a measure current with the DMM which is used as ref    //
//////////////////////////////////////////////////////////////////////////////////
                    double MIexp = currentPCL;
                    DMM().ConnectDVMCurrent(0); //the meter is used with front-measurement directly to the loadboard
                    DMM().set_meter_config(DcvMeter::DCVM_CURRENT_DC, DcvMeter::DCVM_1_I, DcvMeter::DCVM_NULL_RATE, 1e-5);

                    DMM().set_meter_config(
                            DcvMeter::DCVM_CURRENT_DC,
                            DcvMeter::DCVM_1_I,
                            DcvMeter::DCVM_NULL_RATE,
                            1e-5 );
                    DMMDIAG.WriteString(dmm_diagpin, "FIXEDZ ON");

                    double dmm_result;

                    DMM().make_meter_measurement(dmm_result, MIexp);

                    FloatM1D measAverageValueForceI( mypins.GetNumPins() );

                    measAverageValueForceI[ SITE_1 ][ 0 ] = dmm_result;

                    double accuracyLimitForceI = calculateAccuracyLimitFIPcl( *it, currentPCL, vForce, 1 );
                    
                    int testIdDMM = calculateTestIdDmm( dmm, testIdDefault, testIdStepSize, testIdVoltageStepCounter, true  );
                    
                    cmd << "DMM MI " << (*it).CURRENT << "A, " << (*it).VOLTAGE << " V, VDUT: " << vForce << "V" ;
                    /* log multiPins results */
                    dlogPassed &= logMultiPinsResult(
                            mypins,
                            testIdDMM,
                            -measAverageValueForceI,
                            MIexp,
                            ( accuracyLimitForceI  ),
                            DLOG::DLOG_SCALE_AUTO,
                            DLOG::DLOG_UNIT_AMP,
                            cmd );
                    
//////////////////////////////////////////////////////////////////////////////////
//                          now perform a measure current with the PCL          //
//                          verify this value with the DMM                      //
//////////////////////////////////////////////////////////////////////////////////
                    
                    FloatM1D measuredCurrentM1D(mypins.GetNumPins(), currentPCL);
                    FloatM1D MVMeasureResultsM1D(mypins.GetNumPins(), vForce);

                    FloatM1D MIExpectedM1D( mypins.GetNumPins(), currentPCL );
                    FloatM1D MITargetM1D( mypins.GetNumPins() );
                    FloatM1D MIDeltaM1D( mypins.GetNumPins() );
                    FloatM1D MILogM1D( mypins.GetNumPins() );
                    
                    TIME.Wait( 0.2 ); //stable wait, but could be optimized

                    // Trigger a PCL measurement
                    VI.StartMeasure(mypins, VI_MEASURE_I, VI_MEASURE_AVERAGE);

                    TIME.Wait( 0.01 ); //stable wait, but could be optimized

                    VI.ReadMeasureAverage( mypins, measuredCurrentM1D, currentPCL );
                    
                    VI.ClearMeasurements( mypins );

                    MIExpectedM1D = -currentPCL;
                    MITargetM1D = measAverageValueForceI;
                    MIDeltaM1D = MIExpectedM1D - MITargetM1D;
                    MILogM1D = measuredCurrentM1D - MIDeltaM1D;

                    double accuracyLimitPCLMI = calculateAccuracyLimitMIPcl( *it, currentPCL, vForce, 1 );

                    int testIdPCL = calculateTestIdPCL( testIdDefault, testIdStepSize, testIdVoltageStepCounter, false );

                    cmd << "PCL MI " << (*it).CURRENT << "A, " << (*it).VOLTAGE << " V, VDUT: " << vForce << "V" ;
                    // log multiPins results
                    dlogPassed &= logMultiPinsResult(
                            mypins,
                            testIdPCL,
                            MILogM1D,
                            currentPCL,
                            accuracyLimitPCLMI * XMLPARAM_guardBand ,
                            DLOG::DLOG_SCALE_AUTO,
                            DLOG::DLOG_UNIT_AMP,
                            cmd );

                    VI.ClearMeasurements( mypins );
                    
//////////////////////////////////////////////////////////////////////////////////
//           now perform a DPS_MV measurement to verify voltage                 //
//////////////////////////////////////////////////////////////////////////////////
                    // set the range of the DPS
                    VI_DIAGS().RegWrite( mypins, AD5560_OSD_DAC_X, 0x5FFF5FFF,true );
                    VI.SetAccuracy( mypins, VI_ACCURACY_LOW);
                    VI.SetMeasureVRange( mypins,(*it).VOLTAGE );
                    VI.SetSamplesAverageCount(mypins, 4096 );
                    VI.StartMeasure(mypins, VI_MEASURE_V, VI_MEASURE_SAMPLES);
                    TIME.Wait( 0.01 ); //stable wait, but could be optimized

                    VI.ReadMeasureAverage ( mypins , MVMeasureResultsM1D, vForce );

                    double accuracyLimitFV = 1.0;
                    int testIdMV = calculateTestIdDps( testIdDefault, testIdStepSize, testIdVoltageStepCounter, false, false );

                    cmd << "DPS MV " << (*it).CURRENT << "A, " << (*it).VOLTAGE << " V, VDUT: " << vForce << "V" ;
                    // log multiPins results
                    dlogPassed &= logMultiPinsResult(
                            mypins,
                            testIdMV,
                            MVMeasureResultsM1D,
                            vForce,
                            accuracyLimitFV,
                            DLOG::DLOG_SCALE_AUTO,
                            DLOG::DLOG_UNIT_VOLT,
                            cmd );

                    VI.ClearMeasurements( mypins );
//////////////////////////////////////////////////////////////////////////////////
//           now perform a PVM measurement to verify voltage                 //
//////////////////////////////////////////////////////////////////////////////////
                    // set the range of the DPS
                    VI.SetAccuracy( mypins, VI_ACCURACY_HIGH );
                    VI.SetMeasureVRange( mypins,(*it).VOLTAGE );
                    VI.SetSamplesAverageCount(mypins, 128 );
                    VI.StartMeasure(mypins, VI_MEASURE_V, VI_MEASURE_SAMPLES);

                    TIME.Wait( 0.01 ); //stable wait, but could be optimized

                    VI.ReadMeasureAverage ( mypins , MVMeasureResultsM1D, vForce );

                    int testIdPVM = calculateTestIdPvm( testIdDefault, testIdStepSize, testIdVoltageStepCounter, false, false );

                    cmd << "PVM MV " << (*it).CURRENT << "A, " << (*it).VOLTAGE << " V, VDUT: " << vForce << "V" ;
                    // log multiPins results
                    dlogPassed &= logMultiPinsResult(
                            mypins,
                            testIdPVM,
                            MVMeasureResultsM1D,
                            vForce,
                            accuracyLimitFV,
                            DLOG::DLOG_SCALE_AUTO,
                            DLOG::DLOG_UNIT_VOLT,
                            cmd );

                    VI.ClearMeasurements( mypins );
                    
                }
                //gate off, the gate-on command is called when the right voltage is set again.
                VI.Gate(mypins, VI_GATE_OFF_HIZ);
                
                if( 1 == testIdCurrentStepCounter )
                {
                    testIdDefault -= 100000; 
                }
            }

            VI.ForceI( mypins, (*it).MINIMUM_CURRENT, (*it).CURRENT );
            Keithley_GPIBSupport().setVoltage( 0 );
        }

        // with every Range we start with a new digit in the 10000 range
        testIdDefault /= 10000;
        // this way the last 4 digits are removed
        testIdDefault *= 10000;

        Keithley_GPIBSupport().setVoltage( 0 );
        Keithley_GPIBSupport().setOutputOff();
        TIME.Wait( 0.1 ); //stable wait, but could be optimized
    }

    VI.Disconnect(mypins);
    return (dlogPassed) ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}
