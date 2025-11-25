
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
/// \file     vis72_DPS_Ganging_dv.cpp
/// \brief    vis72_DPS_Ganging_dv checks the gang capabilities of the DPS-driver
///
///
/////////////////////////////////////////////////////////////////////////////////////

#include <iostream>
#include <fstream>
#include "vis72_DPS_Ganging_dv.h"
#include "DMMDiag.h"

using namespace LTXC;
using namespace LTXC::PHX_VIS72;
using namespace LTXC::DCVAPI;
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
LTXC::DCVAPI::DiagStatus vis72_DPS_Ganging_dv::RunTask()
{
    /* Variable, which is return value for RunTask, default true, false when test failed */
    bool dlogPassed(true);
    bool retrieveXmlParams( true );

    /* Parameters which are retrieved from the XML file */
    int     XMLPARAM_tnStart = 0;
    int     XMLPARAM_tnEnd = 0;
    int     XMLPARAM_nrSteps;
    int     XMLPARAM_diagType; //0=Customer Verification, 1=Factory Verification, 2=Characterization
    int     XMLPARAM_maxNrSteps;
    int     XMLPARAM_range;
    UTL::PinML mypins = UTL_VOID;
    
    retrieveXmlParams &= DiagSupportAPI::GetCharParameter("TN_START",XMLPARAM_tnStart );
    retrieveXmlParams &= DiagSupportAPI::GetCharParameter("TN_END",XMLPARAM_tnEnd );
    retrieveXmlParams &= DiagSupportAPI::GetCharParameter("NR_STEPS",XMLPARAM_nrSteps );
    retrieveXmlParams &= DiagSupportAPI::GetCharParameter("DIAG_TYPE",XMLPARAM_diagType );
    retrieveXmlParams &= DiagSupportAPI::GetCharParameter("MAX_NR_STEPS",XMLPARAM_maxNrSteps );
    retrieveXmlParams &= DiagSupportAPI::GetCharParameter("RANGE",XMLPARAM_range );
                    
    DLOG::DLogTestTitle("DPS GANGING", XMLPARAM_tnStart, XMLPARAM_tnEnd );
    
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

    std::vector<VIS72_RESISTORS_IRANGES_GANGING> IRanges;
    LoadBoardSupport().getGangIRangesandAveraging( IRanges );
    
    /* declare and ( initialize ) variables for this test */
    VIS72_DCVMETER dmm = DCVMETER_3458A;
    VIS72_DCVMETER dmmUsedDuringCalibration = DCVMETER_NONE;
    PinM dmm_diagpin;
    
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

    DLOG::DLogTestTitle("DPS Ganging Verification", XMLPARAM_tnStart, XMLPARAM_tnEnd );
    
    DLOG::DLogTestMessage( 1, "Use the ""break on task"" option in combination with the breaktool within SMC+" );
    DLOG::DLogTestMessage( 1, "Be sure that resistors are calibrated !!" );
    
    // Initialize the DMM
    Init_DMM();
    
    /*check if a dmm is present, and if so, which one */
    dmm = getDMMAvailable();
    
    if( DCVMETER_NONE == dmm )
    {
        DLOG::DLogTestMessage( 1, "No DMM is present, Test can not be executed without DMM" );
        dlogPassed = false;
        /* quit test immediately */
        return DCVAPI::DIAGSTATUS_FAIL;  
    }
    else
    {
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
    }
    /* init of the loadboard, and cbit-pins */
    LoadBoardSupport().init_VIS72_TESTDIB();

    /*  Variant 1 = +2.5/ 1.0A 
     *  Variant 2 = +6.0/ 500mA
     *  Variant 3 = +20.0/ +25mA  +2.5mA, 250uA, 25uA, 5uA
     *  Variant 5 = -2.5/ -25mA -2.5mA, -250uA, -25uA, -5uA
     *   Variant 7 = -2.5/ -100mA
     * the ranges which are looped trough by the iterator runs from 25mA to 500mA to 1.0A,
     * first the positive part is selected, and then the negative
     * therefore the moduleVariants are switched in this order */

    double resistorValuesReal[ 12 ];
    double resistorValuesIdeal[ 12 ] = { 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0 };

    /* calculate the default offset, which is valid for each measurement (PVM, DPS(ADC) or DMM) */
    /* each VI-range the default is incremented with 1000 to be able to distinguish the different ranges
     * in the logs. therefore each pinselection the default is calculated again so it starts with the
     * default which belongs by the first range */
    
    int debugCounter = 0;
    for( std::vector<VIS72_RESISTORS_IRANGES_GANGING>::iterator it = IRanges.begin(); it != IRanges.end(); ++it, debugCounter++ )
    {
        std::cout << "range " << debugCounter << " = currentRange " << (*it).currentHigh << " mod :" << (*it).module << std::endl;
    }
    
    double rangeCounter = 0;
    /* for every range a different gang-load-module must be selected */
    for( std::vector<VIS72_RESISTORS_IRANGES_GANGING>::iterator it = IRanges.begin(); it != IRanges.end(); ++it, ++rangeCounter)
    {
        if( rangeCounter !=  XMLPARAM_range )
        {
            continue;
        }
        std::cout << "module variant: " << (*it).module << std::endl;

        if(!LoadBoardSupport().installGangModule( *it ))
        {
            DLOG::DLogFailMessage( (*mypins.Begin()).GetSlotNumber()[ SITE_1 ], 0, 0, "Wrong module is installed", "");
        }
        if(!LoadBoardSupport().retrieveGangResistorValues(resistorValuesReal, (*it).module , true ))
        {
            DLOG::DLogFailMessage( (*mypins.Begin()).GetSlotNumber()[ SITE_1 ], 0, 0, "Problem with open GANGResistance.csv", "");
        }
        if(!LoadBoardSupport().retrieveGangResistorValues(resistorValuesIdeal, (*it).module , false))
        {
            DLOG::DLogFailMessage( (*mypins.Begin()).GetSlotNumber()[ SITE_1 ], 0, 0, "Problem with open GANGResistance.csv", "");
        }

        //The gang resistors start at index 1 of the resistorValues array
        int resistorIndex = 2;

        for( int gang = 2; gang < 32; gang *= 2 , ++resistorIndex )
        {

            DCVSelectMode( LoadBoardSupport().determineGangSelectionMode( gang ) );

            
            std::cout << "connect MOD Load " << std::endl;
            LoadBoardSupport().connect_MOD_Load( (*it).mod ,  
                                                    VIS72_TESTDIB_Channel_Select_Mod_All,
                                                 static_cast<VIS72_TESTDIB_Gang_Resistor>(1 << (resistorIndex)), 
                                                    VIS72_TESTDIB_Gang_C_None  );  
                
            if( ( 1 != XMLPARAM_diagType ) && ( gang > 1 ))
            {
                /* when only the voltage on dut side is checked whithout any load, continue when ganging is performed*/
                continue;
            }
            else
            {
                

                std::cout << "connect DMM to Module " << std::endl;
                LoadBoardSupport().connect_DMM_to_Module(  (*it).mod ,  
                                                            static_cast<VIS72_TESTDIB_Gang_Resistor>(1 << (resistorIndex)),
                                                            VIS72_TESTDIB_DMM_MOD_DCVoltage_Meas );
            } 
            
            while( DCVSelectNextPins(mypins) )
            {

                std::cout << "resistorValue " << resistorValuesIdeal[ resistorIndex ] << std::endl;
                std::cout << "gang " << gang << std::endl;

                PinML mySlavePins = GetSlavePins(mypins, gang );
                VI.SetConfigIndependent(mySlavePins);
                VI.SetConfigIndependent(mypins);
                /* releasing the pins */

                /* calculate current step on the fly, depending on currentRange and number of steps */
                double currentStep = ( ( ( (*it).currentHigh * gang ) - ( (*it).currentLow ) * gang ) )  / ( XMLPARAM_nrSteps - 1);

                VI.Gate(mypins, VI_GATE_OFF_HIZ);
                /* Disconnect the pins before any setting can be made */
                VI.Disconnect(mypins);

                VI.SetConfig(mypins, (*it).VOLTAGE_HIGH , (*it).currentHigh * gang );

                VI.Connect( mypins, VI_TO_DUT, VI_MODE_REMOTE );
                VI.ConnectDZ( mypins, VI_MODE_REMOTE );

                if( (*it).currentHigh < 0.025 )
                {
                    VI.SetClampsI( mypins, 0.025 , -0.025 );
                }
                else
                {
                    VI.SetClampsI( mypins, (*it).currentHigh * gang , (*it).currentLow * gang );
                }

                UTL::PinML slavePins = GetSlavePins( mypins, gang, false );

                VI.Gate(mypins, VI_GATE_ON);
                
                //necessary to be able to do ganging in the 20v and 6V range.
                VI_DIAGS().RegWrite( mypins, AD5560_COMP_REG2, (3 << AD5560_COMP_REG2_GM_WE_OFFSET) | (1 << AD5560_COMP_REG2_GM_OFFSET) ); 
                
                for( int testIdStepCounter = 0; testIdStepCounter < ( XMLPARAM_nrSteps ) ; ++testIdStepCounter )
                {
                    /* M1D declaration and initialization which is going to be used for PVM or
                     * DMM results */
                    FloatM1D measAverageValueForceV ( mypins.GetNumPins());

                    /* calculate MIexp en FVexp which runs from -currentRange to +currentRange*/
                    double MIexp = ( currentStep * (testIdStepCounter ) + (*it).currentLow * gang );

                    if( (*it).module < 5 )
                    {
                        /* in the positive range, all the negative currents 
                         are skipped*/
                        if( MIexp < 0 )
                        {
                            continue;
                        }
                    }
                    else
                    {
                        /* in the negative range, all the positive currents 
                         are skipped*/
                        if( MIexp >= 0 )
                        {
                            continue;
                        }
                    }

                    /* calculate FVexp = ideal Voltage by U=I*R  (R= Rideal)*/
                    
                    double FVexp = ( resistorValuesIdeal[ resistorIndex ]  *  MIexp );

                    double FVForce = FVexp;

                    VI.ForceV( mypins, FVForce, (*it).VOLTAGE_HIGH );
                    
                    VI.SetBandwidthV(mypins, VI_COMP_MIN_OVERSHOOT, 10e-6 );
            
                    if( (*it).VOLTAGE_HIGH > 6.0 )
                    {
                        TIME.Wait( 2 ); ///stable wait, but could be optimized
                    }
                    else
                    {
                        TIME.Wait( 0.5 ); //stable wait, but could be optimized
                    }



                    /*
                      _______      ____  __
                     |  __ \ \    / /  \/  |
                     | |__) \ \  / /| \  / |
                     |  ___/ \ \/ / | |\/| |
                     | |      \  /  | |  | |
                     |_|       \/   |_|  |_|

                     * when the XMLPARAM_useDmm is false or when there is no Dmm present,
                     * the PVM is used as reference for the measurements
                     * Measurement-values for PVM measurement are always retrieved in a FloatM1D.
                     * The measurement results are logged in a loop.
                     * When the measurement was only performed on one pin,the loop will only run once
                     */

                    VI.ClearMeasurements(mypins);
                    //do a PVM measurement
                    VI.SetAccuracy(mypins, VI_ACCURACY_HIGH);
                    VI.SetMeasureVRange( mypins, (*it).VOLTAGE_HIGH );
                    VI.SetSamplesAverageCount(mypins, 128 );
                    VI.StartMeasure(mypins, VI_MEASURE_V, VI_MEASURE_SAMPLES);
                    VI.ReadMeasureAverage(mypins, measAverageValueForceV, FVexp );

                    int testIdPVM = 0;

                    /* for calculating the right id, we subtract the number of extraStepsBelowSpec
                    this is done so the real measurements start with a 0. this is important to keep
                    different measurements, with different stepsizes to be synchronized with each-other*/
                    testIdPVM = calculateGangTestNumbers( dmmUsedDuringCalibration, dmm, testIdStepSize,testIdStepCounter, PVM_MV, gang );

                    double accuracyLimit = calculateAccuracyLimitDps( FVexp );

                    cmd << "Vmeasure vForce with PVM, Range " << (*it).VOLTAGE_HIGH << "V Currentrange MI " << (*it).currentHigh << "A GANG " << gang;

                    /* log multiPins results */
                    dlogPassed &= logMultiPinsResult(
                            mypins,
                            testIdPVM,
                            measAverageValueForceV,
                            FVexp,
                            ( accuracyLimit ),
                            DLOG::DLOG_SCALE_AUTO,
                            DLOG::DLOG_UNIT_VOLT,
                            cmd );

                    VI.ClearMeasurements(mypins);

                    DMM().ConnectDVMVoltage( 0 );

                    DMM().set_remote();
                    DMM().SetInputResistance( 10.0E+09 );

                    DMM().set_meter_config(
                            DcvMeter::DCVM_VOLTS_DC,
                            DcvMeter::DCVM_100_V,
                            DcvMeter::DCVM_NULL_RATE,
                            1e-4 );

                    double voltage;
                    DMM().make_meter_measurement( voltage, 0);

                    int testIdDMM = calculateGangTestNumbers( dmmUsedDuringCalibration, dmm, testIdStepSize,testIdStepCounter, DMM_MV, gang );

                    measAverageValueForceV = voltage;

                    cmd << "Vmeasure vForce with DMM, Range " << (*it).VOLTAGE_HIGH << "V Currentrange MI " << (*it).currentHigh << "A GANG " << gang;

                    /* log multiPins results */
                    dlogPassed &= logMultiPinsResult(
                            mypins,
                            testIdDMM,
                            measAverageValueForceV,
                            FVexp,
                            ( accuracyLimit  ),
                            DLOG::DLOG_SCALE_AUTO,
                            DLOG::DLOG_UNIT_VOLT,
                            cmd );
                    /*
                      _____  _____   _____
                     |  __ \|  __ \ / ____|
                     | |  | | |__) | (___
                     | |  | |  ___/ \___ \
                     | |__| | |     ____) |
                     |_____/|_|    |_____/

                     * last measurement is the current measurement,is done with DPS ,
                     * when measurement has been executed the measurement-values for DPS measurement
                     * are always retrieved in a FloatM1D.
                     * The measurement results are logged in a loop.
                     * When the measurement was only performed on one pin,the loop will only run once
                     * the measurement values are normalized either with the PVM or the DMM measure results
                     */


                    if( (*it).currentHigh < 10e-6 )
                    {
                        TIME.Wait( 0.001 ); //stable wait, but could be optimized
                    }
 
                    //cooling down the resistors
                    VI.ForceV( mypins, 0, (*it).VOLTAGE_HIGH );

                    double PDissipation = ( ( FVForce * FVForce ) / resistorValuesIdeal[ resistorIndex ] );
                    TIME.Wait( PDissipation / 2 ); //wattage to dissipate/2 is the cooling time
                    VI.ForceV( mypins, FVForce, (*it).VOLTAGE_HIGH );
                    TIME.Wait( 0.1 ); //settle down again, (but no longer then 0.1 seconds )

                    FloatM1D MImeasM1D (  mypins.GetNumPins());

                    VI.ClearMeasurements(mypins);

                    VI.SetAccuracy(mypins, VI_ACCURACY_LOW);
                    VI.SetSamplesAverageCount(mypins, 1024 );
                    VI.StartMeasure(mypins, VI_MEASURE_I, VI_MEASURE_SAMPLES);
                    VI.ReadMeasureAverage ( mypins , MImeasM1D, 0 );

                    int testId = 0;
                    /*calculate the right testId */

                    /* for calculating the right id, we subtract the number of extraStepsBelowSpec
                    this is done so the real measurements start with a 0. this is important to keep
                    different measurements, with different stepsizes to be synchronized with each-other*/
                    testId = calculateGangTestNumbers( dmmUsedDuringCalibration, dmm, testIdStepSize,testIdStepCounter, DPS_MI, gang );


                    accuracyLimit = calculateAccuracyLimitsMIDps( (*it).currentHigh, MIexp, FVexp, gang );

                     /* Variables needed for normalization and logging of the measurements*/
                    FloatM1D MItargetM1D (                 mypins.GetNumPins(), 0.0);
                    FloatM1D MIdeltaM1D(                   mypins.GetNumPins(), 0.0);
                    FloatM1D MIexpM1D(                     mypins.GetNumPins(), 0.0);
                    FloatM1D MIlogM1D(                     mypins.GetNumPins(), 0.0);
                    MIexpM1D = MIexp;

                    MItargetM1D = measAverageValueForceV / resistorValuesReal[ resistorIndex ];

                    MIdeltaM1D = MItargetM1D - MIexpM1D;

                    MIlogM1D = MImeasM1D - MIdeltaM1D;


                    cmd << "Imeasure  with DPS LET OP MIMEAS Range " << (*it).VOLTAGE_HIGH << "V Currentrange MI " << (*it).currentHigh << "A GANG " << gang;

                    //log multiPins result
                    dlogPassed &= logMultiPinsResult(
                            mypins,
                            testId,
                            MIlogM1D,
                            MIexp,
                            ( accuracyLimit ),
                            DLOG::DLOG_SCALE_AUTO,
                            DLOG::DLOG_UNIT_AMP,
                            cmd );

                    VI.ClearMeasurements(mypins);
                    
                    //////////////////////////////////////////////////////////////////////
                    //                  DPS MV measurement                              //
                    //////////////////////////////////////////////////////////////////////

                    FloatM1D measAverageValueDPS( mypins.GetNumPins(), 0.0 );
                    FloatM1D measAverageNormalized( mypins.GetNumPins(), 0.0 );

                    VI.SetAccuracy(mypins, VI_ACCURACY_LOW);
                    VI.SetMeasureVRange( mypins, (*it).VOLTAGE_HIGH );
                    VI.SetSamplesAverageCount(mypins, 64 );
                    VI.StartMeasure(mypins, VI_MEASURE_V, VI_MEASURE_SAMPLES);
                    VI.ReadMeasureAverage(mypins, measAverageValueDPS, measAverageValueForceV );

                    /* normalize the measured values */
                    measAverageNormalized = ( ( measAverageValueDPS - measAverageValueForceV ) + FVexp );

                    testId = calculateGangTestNumbers( dmmUsedDuringCalibration, dmm, testIdStepSize,testIdStepCounter, CLAMP_MV , gang );
                    cmd << "Vmeasure vForce with DPS ADC, Range " << (*it).VOLTAGE_HIGH << "V GANG " << gang;

                    //log multiPins result
                    dlogPassed &= logMultiPinsResult(
                            mypins,
                            testId,
                            measAverageNormalized,
                            FVexp,
                            (20e-3 + ( 0.05 * FVexp ) / 100 ),
                            DLOG::DLOG_SCALE_AUTO,
                            DLOG::DLOG_UNIT_VOLT,
                            cmd );

                    VI.ClearMeasurements(mypins);


                    /* the clamp have is own stepsize and steps, this is needed because the clamp is not functional below
                     the 10% of the range.*/
                    double clampCurrentStepHighRange = (((*it).currentHigh * gang ) - ((*it).currentHigh * gang * 0.1 )) / ( XMLPARAM_nrSteps - 1);
                    double clampCurrentStepLowRange = (((*it).currentLow * gang ) + ((*it).currentHigh * gang * 0.1 )) / ( XMLPARAM_nrSteps - 1);
                    double IclampExpect;

                    bool positiveRange = true;
                    if( (*it).module < 5 )
                    {
                        positiveRange = true;
                        IclampExpect = (( clampCurrentStepHighRange * testIdStepCounter ) +  ((*it).currentHigh * 0.1 * gang ) );
                    }
                    else
                    {
                        positiveRange = false;
                        IclampExpect = ((*it).currentLow * gang ) - ( clampCurrentStepLowRange * testIdStepCounter );
                    }

                    checkClamp( mypins, (*it), IclampExpect, FVForce, gang, 
                                positiveRange, testIdStepSize, 
                                testIdStepCounter, resistorValuesReal[ resistorIndex ],
                                dmmUsedDuringCalibration, dmm );

                } // for( int testIdStepCounter = 0; 

                VI.Gate(mypins, VI_GATE_OFF_HIZ);
                /* Disconnect the pins before any setting can be made */
                VI.Disconnect(mypins);

                /* releasing the pins for other purposes*/
                mySlavePins = GetSlavePins(mypins, gang );
                VI.SetConfigIndependent(mySlavePins);



            } // while( DCVSelectNextPins(mypins) ) 
        } // int gang = 1;

    } // std::vector<VIS72_RESISTORS_IRANGES>::iterator it = IRanges.begin(); 
 
    return (dlogPassed) ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}

void vis72_DPS_Ganging_dv::checkClamp( UTL::PinML mypins, const VIS72_RESISTORS_IRANGES_GANGING &ranges, double IclampExpect, double actualForceV, int gang, bool positiveRange, 
                                       int testIdStepSize, int testIdStepCounter, double resistorValueReal,
                                        VIS72_DCVMETER dmmUsedDuringCalibration, VIS72_DCVMETER actualDmm )
{
    //the actual current is used to calculate the clampcurrent.
    //first set the current in the corner for this test.
    
    if( positiveRange)
    {
        //then we are in the positive range, 
        //set the voltage to the highest possible value for this range
        VI.ForceV( mypins, ranges.VOLTAGE_HIGH , ranges.VOLTAGE_HIGH );
    }
    else
    {
        VI.ForceV( mypins, ranges.VOLTAGE_LOW , ranges.VOLTAGE_HIGH );  
    }
  
    /* now set the clampcurrent */
    if( positiveRange)
    {
        VI.SetClampsI( mypins, IclampExpect , ranges.currentLow * gang );
    }
    else
    {
        VI.SetClampsI( mypins, ranges.currentHigh * gang , IclampExpect );
    }
    LoadBoardSupport().connect_MOD_Short( true, ranges.mod );
    
    //dmm measurement
    double FVmeasClamp; 
    DMM().make_meter_measurement(FVmeasClamp, 0.0);
    
    
    //MI measurement
    FloatM1D MImeasM1D (  mypins.GetNumPins());
    VI.SetAccuracy(
        mypins,
        VI_ACCURACY_LOW);

    VI.SetSamplesAverageCount(mypins, 128 );
    
    // Settle
    TIME.Wait( 0.2 ); //stable wait, but could be optimized

    VI.StartMeasure(mypins, VI_MEASURE_I, VI_MEASURE_SAMPLES);

    /*read value */
    VI.ReadMeasureAverage( mypins, MImeasM1D, MImeasM1D );

    VI.ClearMeasurements(mypins);

    /* logging the MI measured by the DPS */
    int testId;

    testId = calculateGangTestNumbers( dmmUsedDuringCalibration, actualDmm, testIdStepSize,testIdStepCounter, CLAMP_MI, gang );
    
    const double overrange =  VIS72::VI::DPS_ICLAMP_OVERCALIBRATE * (2 * ranges.currentHigh * gang );
    double accuracyLimitClamp = (2 * overrange) + (0.01 * IclampExpect);

    std::ostringstream logComment;
    logComment << "MImeasvalue with DPS at Iclamp Point Range " << ranges.VOLTAGE_HIGH << "V Currentrange MI " << ranges.currentHigh << "A GANG " << gang;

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

    std::cout << "MImeasDuringClamp " << MImeasM1D[ SITE_1 ][ 0 ] << std::endl;
    /* when the measured current is lower then the programmed current, log this as an fail,
     because this is not within spec */
    utl_IPinML ipins = UTL_GetInternalPinML(mypins);
    int i = 0;
    for( utl_IPinMLIter pinIter = ipins.Begin(); !pinIter.End(); ++pinIter, ++i )
    {
        const int slotnr = (*pinIter).GetBoardSlot();
        const int channr = (*pinIter).GetBoardChannel();

        DLOG::DLog(
                testId, 
                slotnr, 
                channr,
                MImeasM1D[ SITE_1 ][ i ], 
                (limlo +limhi)/2.0, 
                limlo, 
                limhi,
                DLOG::DLOG_SCALE_AUTO, 
                DLOG::DLOG_UNIT_AMP,
                logComment.str().c_str());
    }
    //now disconnect the short
    LoadBoardSupport().connect_MOD_Short( false, ranges.mod );
    //now put back the original Force value
    VI.ForceV( mypins, actualForceV , ranges.VOLTAGE_HIGH );  

    //put back the original clampvalue
    VI.SetClampsI( mypins, ranges.currentHigh * gang , ranges.currentLow * gang );
}
