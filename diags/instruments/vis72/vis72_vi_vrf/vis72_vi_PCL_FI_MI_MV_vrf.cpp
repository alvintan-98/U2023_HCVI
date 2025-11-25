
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
/// \file     vis72_vi_PCL_FI_MI_MV_vrf.cpp
/// \brief
///
///
/////////////////////////////////////////////////////////////////////////////////////

#include <iostream>
#include "vis72_vi_PCL_FI_MI_MV_vrf.h"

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
LTXC::DCVAPI::DiagStatus vis72_vi_PCL_FI_MI_MV_vrf::RunTask()
{
    /* Variable, which is return value for RunTask, default true, false when test failed */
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
    
    //necessary for variable STD_Log comment
    std::ostringstream cmd;

    retrieveXmlParams &= DiagSupportAPI::GetCharParameter("TN_START",XMLPARAM_tnStart );
    retrieveXmlParams &= DiagSupportAPI::GetCharParameter("TN_END",XMLPARAM_tnEnd );
    retrieveXmlParams &= DiagSupportAPI::GetCharParameter("NR_STEPS",XMLPARAM_nrSteps );
    retrieveXmlParams &= DiagSupportAPI::GetCharParameter("GUARD_BAND",XMLPARAM_guardBand );
    retrieveXmlParams &= DiagSupportAPI::GetCharParameter("DIAG_TYPE",XMLPARAM_diagType );
    retrieveXmlParams &= DiagSupportAPI::GetCharParameter("MAX_NR_STEPS",XMLPARAM_maxNrSteps );

    DLOG::DLogTestTitle("PCL FIMI-MV Vrf", XMLPARAM_tnStart, XMLPARAM_tnEnd );
    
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
    //VIS72_DCVMETER dmm = DCVMETER_3458A;
    VIS72_DCVMETER dmmUsedDuringCalibration = DCVMETER_3458A;
    int testIdStepSize = 0;
    
    //check if any of the retrieved parameters are invalid
    if(
        ( 5     !=  XMLPARAM_nrSteps ) &&
        ( 17    !=  XMLPARAM_nrSteps ) &&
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
    
    const int boardRelays = ( VIS72::VI::REL_CON_LS_GND );

    // check if a dmm is present, and if so, which one
    //dmm = getDMMAvailable();

    testIdStepSize = ( XMLPARAM_maxNrSteps - 1 ) / ( XMLPARAM_nrSteps - 1 );
    
    DCVSelectMode( SELECT_PER_PVM );
    while( DCVSelectNextPins(mypins) )
    {
        TIME.Wait( 300e-6 ); //stable wait, but could be optimized

        int testIdDefault = calculateDefaultTestIdOffset(dmmUsedDuringCalibration, XMLPARAM_diagType);
        
        VI.SetAccuracy(mypins,VI_ACCURACY_LOW);

        for( std::vector<VIS72_FI_RANGES>::iterator it = FIRange.begin(); it != FIRange.end(); ++it, testIdDefault += 20000 )
        {
            // combining the PCL and DPS on the same channel can cause the PCL to disconnect on spikes.
            // To prevent this, the DPS current range is dropped back to 25mA 
            // to ensure no big currents are running and (big) voltage spikes are avoided
            VI_DIAGS().RegWrite(
                    mypins, 
                    AD5560_DPS_REG1, 
                    VIS72::VI::AD5560::AD5560_DPS_REG1_CMP_I | 
                    AD5560_DPS_REG1_CMP_WE );
            VI_DIAGS().RegWrite(
                    mypins, 
                    HAWK::AD5560_DPS_REG1, 
                    (0x4 << HAWK::AD5560_DPS_REG1_I_OFFSET) | 
                    HAWK::AD5560_DPS_REG1_I_WE );
            
            TIME.Wait( 0.01 ); //stable wait, but could be optimized
            VI.Gate(mypins, VI_GATE_OFF_HIZ);
            TIME.Wait( 0.01 ); //stable wait, but could be optimized
            // Disconnect the pins before any setting can be made
            VI.Disconnect(mypins);
            TIME.Wait( 0.01 ); //stable wait, but could be optimized

            // for this test also the CON_LS_GND should be connected
            SetBoardRelay( mypins, (VIS72::VI::VIS72_BOARD_RELAYS) ( boardRelays ), true );
            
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
                   
            // Set the DPS MI Gain setting (0x2)
            // Disable FIND_GND bit
            VI_DIAGS().RegWrite(
                    mypins, 
                    HAWK::AD5560_SYS_CTRL, 
                    (0x2 << HAWK::AD5560_SYS_CTRL_GAIN_OFFSET)  | 
                    HAWK::AD5560_SYS_CTRL_GAIN_WE_OFFSET        |
                    HAWK::AD5560_SYS_CTRL_FINGND_WE             );
            
            TIME.Wait( 0.01 ); //stable wait, but could be optimized
            
            // check which current range we are validating
            if( 0.5 == (*it).DPS_COMPL_CURRENT )
            {
                // - Gates the DPS on
                // - Sets current Range 500mA
                // - Sets MI mode
                VI_DIAGS().RegWrite(
                        mypins, 
                        HAWK::AD5560_DPS_REG1, 
                        HAWK::AD5560_DPS_REG1_SW_INH            |   // Gate On
                        (0x5 << HAWK::AD5560_DPS_REG1_I_OFFSET) |   // IR 500mA
                        (0x9 << HAWK::AD5560_DPS_REG1_ME_OFFSET)|   // MI Mode, Enable MeasOut
                        HAWK::AD5560_DPS_REG1_SW_INH_WE         |
                        HAWK::AD5560_DPS_REG1_I_WE              |
                        HAWK::AD5560_DPS_REG1_ME_WE             );
            }
            else
            {
                // - Gates the DPS on
                // - Sets current Range 1A
                // - Sets MI mode
                VI_DIAGS().RegWrite(
                        mypins, 
                        HAWK::AD5560_DPS_REG1, 
                        HAWK::AD5560_DPS_REG1_SW_INH            |   // Gate On
                        (0x6 << HAWK::AD5560_DPS_REG1_I_OFFSET) |   // IR 1A
                        (0x9 << HAWK::AD5560_DPS_REG1_ME_OFFSET)|   // MI Mode, Enable MeasOut
                        HAWK::AD5560_DPS_REG1_SW_INH_WE         |
                        HAWK::AD5560_DPS_REG1_I_WE              |
                        HAWK::AD5560_DPS_REG1_ME_WE             );
            }

            VI.Connect( mypins, VI_TO_DUT, VI_MODE_LOCAL );
            TIME.Wait( 0.01 ); //stable wait, but could be optimized

            VI.Gate( mypins, VI_GATE_ON );
            TIME.Wait( 0.01 ); //stable wait, but could be optimized
            
            // Set DPS Average count to 128
            VI_DIAGS().RegWrite(
                    mypins, 
                    HAWK::DPS_MEASURE_CONFIG, 
                    (0x7 << HAWK::DPS_MEASURE_CONFIG_AVG_COUNT_OFFSET)  |
                    HAWK::DPS_MEASURE_CONFIG_AVG_COUNT_WE               );

            // Set PCL Average count to 128
            VI.SetSamplesAverageCount(mypins, 128 );
            
            // calculate the number of steps for this FI range, to cover all the voltages, the voltage steps will be
            // 0.5 Volt
            int voltageSteps = (int) (((*it).VOLTAGE / 0.5));

            if( (*it).VOLTAGE < 0.0 )
            {
                // then we have a negative voltage, now make the voltageSteps positive by multiply with -1
                voltageSteps *= -1;
            }
            // the number of steps must also include step 0V, so add 1 to the voltageSteps
            voltageSteps++;

            for( int testIdVoltageStepCounter = 0; testIdVoltageStepCounter < voltageSteps; ++testIdVoltageStepCounter, testIdDefault += 200 )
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
                double vForce = ( testIdVoltageStepCounter ) * 0.5;
                
                // Just test 0V and max voltage
                if( ( 0 != testIdVoltageStepCounter ) && ( vForce !=  (*it).DPS_COMPL_VOLTAGE ))
                {
                    continue;
                }

                // multiply with -1 if we are in a negative voltage range
                if( (*it).VOLTAGE < 0.0 )
                {
                    vForce *= -1;
                }
                
                // check which current range we are validating
                if( 0.5 == (*it).DPS_COMPL_CURRENT )
                {
                    // - Gates the DPS on
                    // - Sets current Range 500mA
                    // - Sets MI mode
                    VI_DIAGS().RegWrite(
                            mypins, 
                            HAWK::AD5560_DPS_REG1, 
                            HAWK::AD5560_DPS_REG1_SW_INH            |   // Gate On
                            (0x5 << HAWK::AD5560_DPS_REG1_I_OFFSET) |   // IR 500mA
                            (0x9 << HAWK::AD5560_DPS_REG1_ME_OFFSET)|   // MI Mode, Enable MeasOut
                            HAWK::AD5560_DPS_REG1_SW_INH_WE         |
                            HAWK::AD5560_DPS_REG1_I_WE              |
                            HAWK::AD5560_DPS_REG1_ME_WE             );
                }
                else
                {
                    // - Gates the DPS on
                    // - Sets current Range 1A
                    // - Sets MI mode
                    VI_DIAGS().RegWrite(
                            mypins, 
                            HAWK::AD5560_DPS_REG1, 
                            HAWK::AD5560_DPS_REG1_SW_INH            |   // Gate On
                            (0x6 << HAWK::AD5560_DPS_REG1_I_OFFSET) |   // IR 1A
                            (0x9 << HAWK::AD5560_DPS_REG1_ME_OFFSET)|   // MI Mode, Enable MeasOut
                            HAWK::AD5560_DPS_REG1_SW_INH_WE         |
                            HAWK::AD5560_DPS_REG1_I_WE              |
                            HAWK::AD5560_DPS_REG1_ME_WE             );
                }

                //Set DPS force voltage value
                int vForceCalculated = ( 2.5 + vForce ) * (0x10000 / 22.5 );
                VI_DIAGS().RegWrite( mypins, HAWK::AD5560_FIN_DAC_X1, vForceCalculated );

                //Set PCL force current value
                VI.ForceI( mypins, (*it).MINIMUM_CURRENT, (*it).CURRENT );

                // calculate currentstep on the fly, depending on FIRange and number of steps
                // the currentstep is calculated with the the current of the PCL in case the DPS can
                // source enough current, otherwise the max current of the DPS is used
                double currentStep;
                if( ((*it).CURRENT > 0.0 ))
                {   // For Q2 go beyond what the Ad5560 officially is capable of.
                    // with calibrated iclamps 175mA should be fine
                    currentStep = (0.175 - (*it).MINIMUM_CURRENT) / ( XMLPARAM_nrSteps - 1);
                }
                else
                {
                    currentStep = ((*it).CURRENT - (*it).MINIMUM_CURRENT) / ( XMLPARAM_nrSteps - 1);
                }

                // for DV we start with testId 0 (below spec) and 139 is above spec )
                // for factory/customer we start with 10 and ends with  138
                for( int testIdCurrentStepCounter = 0; testIdCurrentStepCounter < XMLPARAM_nrSteps ; ++testIdCurrentStepCounter )
                {
                    double currentPCL = (currentStep * testIdCurrentStepCounter) + (*it).MINIMUM_CURRENT;

                    FloatM1D measuredCurrentM1D(mypins.GetNumPins(), currentPCL);
                    FloatM1D DPSMIResultsM1D(mypins.GetNumPins() );
                    FloatM1D MVMeasureResultsM1D(mypins.GetNumPins(), vForce);
                    
                    FloatM1D MIExpectedM1D( mypins.GetNumPins(), currentPCL );
                    FloatM1D MITargetM1D( mypins.GetNumPins() );
                    FloatM1D MIDeltaM1D( mypins.GetNumPins() );
                    FloatM1D MILogM1D( mypins.GetNumPins() );
                    
                    VI.ForceI( mypins, currentPCL, (*it).CURRENT );
                    TIME.Wait( 0.2 ); //stable wait, but could be optimized
                    
                    // Trigger a PCL measurement
                    VI.StartMeasure(mypins, VI_MEASURE_I, VI_MEASURE_AVERAGE);

                    TIME.Wait( 0.01 ); //stable wait, but could be optimized
                    
                    VI.ReadMeasureAverage( mypins, measuredCurrentM1D, currentPCL );
                    VI.ClearMeasurements( mypins );

                    // Set the DPS MI Gain setting (0x2)
                    VI_DIAGS().RegWrite(
                            mypins, 
                            HAWK::AD5560_SYS_CTRL, 
                            (0x2 << HAWK::AD5560_SYS_CTRL_GAIN_OFFSET) | 
                            HAWK::AD5560_SYS_CTRL_GAIN_WE);
                    
                    //  Meas_out to ISENSE
                    VI_DIAGS().RegWrite(
                            mypins, 
                            HAWK::AD5560_DPS_REG1, 
                            (0x9 << HAWK::AD5560_DPS_REG1_ME_OFFSET)|   // MI Mode, Enable MeasOut
                            HAWK::AD5560_DPS_REG1_ME_WE             );

                    TIME.Wait( 0.02 ); //stable wait, but could be optimized

                    // Trigger a DPS measurement
                    VI_DIAGS().RegWrite(
                            mypins, 
                            HAWK::START_MEASUREMENT, 
                            HAWK::START_MEASUREMENT_DPS     |
                            HAWK::START_MEASUREMENT_DPS_WE  );
                    
                    TIME.Wait( 0.01 ); //stable wait, but could be optimized
                    
                    VI.ReadMeasureAverage ( mypins , DPSMIResultsM1D, currentPCL );
                    
                    double accuracyLimitDPSmeasurement = calculateAccuracyLimitFIPcl( (*it), currentPCL, vForce, 1 );
                    int testIdDPS = calculateTestIdDps( testIdDefault, testIdStepSize, testIdCurrentStepCounter, true, true  );

                    cmd << "PCL SI " << (*it).CURRENT << "A, " << (*it).VOLTAGE << " V, VDUT: " << vForce << "V, MP" << (testIdStepSize * testIdCurrentStepCounter);
                    // log multiPins results
                    dlogPassed &= logMultiPinsResult(
                            mypins,
                            testIdDPS,
                            -DPSMIResultsM1D,
                            currentPCL,
                            accuracyLimitDPSmeasurement,
                            DLOG::DLOG_SCALE_AUTO,
                            DLOG::DLOG_UNIT_AMP,
                            cmd );

                    MIExpectedM1D = -currentPCL;
                    MITargetM1D = DPSMIResultsM1D;
                    MIDeltaM1D = MIExpectedM1D - MITargetM1D;
                    MILogM1D = measuredCurrentM1D - MIDeltaM1D;

                    double accuracyLimitDPSMI = calculateAccuracyLimitMIPcl( *it, currentPCL, vForce, 1 );
                    
                    int testIdPCL = calculateTestIdPCL( testIdDefault, testIdStepSize, testIdCurrentStepCounter, true );

                    cmd << "PCL MI " << (*it).CURRENT << "A, " << (*it).VOLTAGE << " V, VDUT: " << vForce << "V, MP" << (testIdStepSize * testIdCurrentStepCounter);
                    // log multiPins results
                    dlogPassed &= logMultiPinsResult(
                            mypins,
                            testIdPCL,
                            MILogM1D,
                            currentPCL,
                            accuracyLimitDPSMI * XMLPARAM_guardBand ,
                            DLOG::DLOG_SCALE_AUTO,
                            DLOG::DLOG_UNIT_AMP,
                            cmd );
                    
                    VI.ClearMeasurements( mypins );
                    
                    // set the range of the DPS
                    VI.SetMeasureVRange( mypins,(*it).VOLTAGE );
                    VI.SetSamplesAverageCount(mypins, 128 );
                    VI.StartMeasure(mypins, VI_MEASURE_V, VI_MEASURE_SAMPLES);

                    TIME.Wait( 0.01 ); //stable wait, but could be optimized
                    
                    VI.ReadMeasureAverage ( mypins , MVMeasureResultsM1D, vForce );
                    
                    double accuracyLimitFV = calculateAccuracyLimitDps( vForce );
                    int testIdMV = calculateTestIdPvm( testIdDefault, testIdStepSize, testIdCurrentStepCounter, false, true );

                    cmd << "DPS MV " << (*it).CURRENT << "A, " << (*it).VOLTAGE << " V, VDUT: " << vForce << "V, MP" << (testIdStepSize * testIdCurrentStepCounter);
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
                }
                
                // combining the PCL and DPS on the same channel can cause the PCL to disconnect on spikes.
                // To prevent this, the DPS current range is dropped back to 25mA 
                // to ensure no big currents are running and (big) voltage spikes are avoided
                VI_DIAGS().RegWrite(
                        mypins, 
                        HAWK::AD5560_DPS_REG1, 
                        (0x4 << HAWK::AD5560_DPS_REG1_I_OFFSET) | 
                        HAWK::AD5560_DPS_REG1_I_WE );

                VI.ForceI( mypins, (*it).MINIMUM_CURRENT, (*it).CURRENT );
            }

            // with every Range we start with a new digit in the 10000 range
            testIdDefault /= 10000;
            // this way the last 4 digits are removed
            testIdDefault *= 10000;

            // Set DPS output to 0V to avoid PCL alarm when we switch from Q4 to Q2
            VI_DIAGS().RegWrite( 
                    mypins, 
                    AD5560_FIN_DAC_X1, 
                    (int)(2.5 * (0x10000 / 22.5 )));
            
            TIME.Wait( 0.01 ); //stable wait, but could be optimized
        }

        // Disconnect and gate off
        VI.Gate(mypins, VI_GATE_OFF_HIZ);
        VI.Disconnect(mypins);
        
        // Switch off the DPS
        VI_DIAGS().RegWrite(
                    mypins, 
                    HAWK::AD5560_DPS_REG1, 
                    0x0                                     |   // Gate Off
                    HAWK::AD5560_DPS_REG1_SW_INH_WE         );

        SetBoardRelay( mypins, (VIS72::VI::VIS72_BOARD_RELAYS) ( boardRelays ), false );
    }

    return (dlogPassed) ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}
