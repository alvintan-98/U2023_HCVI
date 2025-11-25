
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
/// \file     vis72_vi_DPS_MI_at_DUT_vrf.cpp
/// \brief
///
///
/////////////////////////////////////////////////////////////////////////////////////

#include <iostream>
#include <fstream>
#include <string>
#include "vis72_vi_DPS_MI_at_DUT_vrf.h"
#include "dmm/diag/DMMDiag.h"

#define RELEASE_TIME 50e-6
#define CLOSE_TIME  300e-6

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
LTXC::DCVAPI::DiagStatus vis72_vi_DPS_MI_at_DUT_vrf::RunTask()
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
    double  XMLPARAM_resistorValue;
    UTL::PinML mypins = UTL_VOID;
    
    
    retrieveXmlParams &= DiagSupportAPI::GetCharParameter("TN_START",XMLPARAM_tnStart );
    retrieveXmlParams &= DiagSupportAPI::GetCharParameter("TN_END",XMLPARAM_tnEnd );               
    retrieveXmlParams &= DiagSupportAPI::GetCharParameter("NR_STEPS",XMLPARAM_nrSteps );           
    retrieveXmlParams &= DiagSupportAPI::GetCharParameter("GUARD_BAND",XMLPARAM_guardBand );       
    retrieveXmlParams &= DiagSupportAPI::GetCharParameter("DIAG_TYPE",XMLPARAM_diagType );         
    retrieveXmlParams &= DiagSupportAPI::GetCharParameter("MAX_NR_STEPS",XMLPARAM_maxNrSteps );  
    retrieveXmlParams &= DiagSupportAPI::GetCharParameter("RESISTOR_VALUE", XMLPARAM_resistorValue );

    DLOG::DLogTestTitle("DPS MI at DUT", XMLPARAM_tnStart, XMLPARAM_tnEnd );
    
    if( false == retrieveXmlParams )
    {
        DCVSelectMode( SELECT_PARALLEL );
        DCVSelectFirstPins( mypins );
        DLOG::DLogFailMessage( (*mypins.Begin()).GetSlotNumber()[ SITE_1 ], 0, 0, "Error while retrieving parameters from XML", "");
        return DCVAPI::DIAGSTATUS_FAIL;
    }

    /* Vector is filled with the ranges (which are according spec )
     * also the samplesize of the dps/pvm is filled in, but these
     * values are dummy values and should be determined during tests*/
    std::vector<VIS72_RESISTORS_IRANGES_WITH_DMM> IRanges;
    getIRangesandAveragingDMM( IRanges );

    /* declare and ( initialize ) variables for this test */
    UTL::PinML oldpins = UTL_VOID;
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
    
    
    // Initialize the DMM
    Init_DMM();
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

        if(DCVMETER_3458A == dmm)
        {
            dmm_diagpin = "DMM3458A_1";
        }
        else
        {
            dmm_diagpin = "DMM34401A_1";
        }
        //DMMDIAG.Initialize( dmm_diagpin );
        //DMMDIAG.SetMeasureRate(dmm_diagpin, DMM_RATE_FAST);
        //std::cout << "#sampl1 " << DMMDIAG.GetMeasureSamples( dmm_diagpin ) << std::endl;
        //DMMDIAG.SetMeasureSamples( dmm_diagpin, 1024 );
        //std::cout << "#sampl2 " << DMMDIAG.GetMeasureSamples( dmm_diagpin ) << std::endl;

    }
    else
    {
        DLOG::DLogTestMessage( 1, "No DMM is present, Test can not be executed without DMM" );
        dlogPassed = false;
        /* quit test immediately */
        //return DCVAPI::DIAGSTATUS_FAIL;
    }
           
    
    if( 2 == XMLPARAM_diagType )
    {
        std::ofstream outFile;
        outFile.open( "MI_ON_DUT_RESISTANCE.csv" );
        for( std::vector<VIS72_RESISTORS_IRANGES_WITH_DMM>::iterator it = IRanges.begin(); it != IRanges.end(); ++it )
        {
            std::cout << "Connect " << (*it).resistorValueIdeal << std::endl;
            outFile << MeasureResistors( (*it).resistorValueIdeal ) << std::endl;
        }
        return DCVAPI::DIAGSTATUS_PASS;
    }
    
    //wich range must be selected?
    if( XMLPARAM_diagType > 2 )
    {
        XMLPARAM_diagType -= 3;
    }

/////////////////////////////////////////////////////////////////////////////////
//                  retrieve resistorValues                                    //
/////////////////////////////////////////////////////////////////////////////////
    
    std::string line;
    std::ifstream inFile;
    inFile.open( "MI_ON_DUT_RESISTANCE.csv" );

    if( false == inFile.is_open() )
    {
        DLOG::DLogFailMessage( 0, 0, 0, "Problem with open MI_ON_DUT_RESISTANCE.csv", "");
    }        

    for( std::vector<VIS72_RESISTORS_IRANGES_WITH_DMM>::iterator it = IRanges.begin(); it != IRanges.end(); ++it )
    {
       if( getline( inFile, line ))
       {
            (*it).resistorValueReal = atof(line.c_str());  
       }
    }
        
    /* with PVM the selection of the pins must be SELECT_PER_CALSEGMENT
    * which means that 3 channels at a time can be measured */
    DCVSelectMode( SELECT_SERIAL );

    while( DCVSelectNextPins(mypins) )
    {
        // Get the DMM used during calibration to correct test numbers and limits
        //dmmUsedDuringCalibration = GetDmmUsedCal( mypins );

        /* calculate the default offset, which is valid for each measurement (PVM, DPS(ADC) or DMM) */
        /* each VI-range the default is incremented with 1000 to be able to distinguish the different ranges
         * in the logs. therefore each pinselection the default is calculated again so it starts with the
         * default which belongs by the first range */
        int testIdDefault = calculateDefaultTestIdOffset( dmmUsedDuringCalibration, XMLPARAM_diagType);

        std::cout << "Connect channel " << (*UTL_GetInternalPinML(mypins).Begin()).GetBoardChannel() << std::endl;
        TIME.Wait( 300e-6 ); //stable wait, but could be optimized
        
        int resistorIndex = 0;

        int rangeCounter = 0;
        for( std::vector<VIS72_RESISTORS_IRANGES_WITH_DMM>::iterator it = IRanges.begin(); it != IRanges.end(); ++it, testIdDefault += 1000, ++rangeCounter )
        {
            if( XMLPARAM_diagType != rangeCounter )  
            {
                continue; // skip all ranges not selected in XML
            }
            
            std::cout << "testing range " << (*it).currentHigh << "A " << std::endl;
//            if( (*it).currentHigh > 30e-3 ) 
//            {
//                std::cout << "connect DMM in MI mode without resistor on loadboard " << std::endl;
//                std::cout << "and connect HIF and LOF directly to + and - input of DMM " << std::endl;
//                
//                DMM().ConnectDVMCurrent(0); //the meter is used with front-measurement directly to the loadboard
//                DMM().set_meter_config(
//                        DcvMeter::DCVM_CURRENT_DC, 
//                        DcvMeter::DCVM_1_I, 
//                        DcvMeter::DCVM_NULL_RATE, 
//                        1e-5 );
//            }
//            else
//            {
                std::cout << "connect resistor " << (*it).resistorValueIdeal << std::endl;
                std::cout << "Be sure that the DMM is connected in voltage mode " << std::endl;
                
                DMM().ConnectDVMVoltage(0);
                DMM().SetInputResistance( 10.0E+09 );

                DMM().set_meter_config(
                        DcvMeter::DCVM_VOLTS_DC,
                        DcvMeter::DCVM_10_V,
                        DcvMeter::DCVM_NULL_RATE,
                        1e-5 );
//            }
            
            FloatM1D resistorValueRealM1D( mypins.GetNumPins() );
            FloatM1D resistorValueIdealM1D( mypins.GetNumPins() );
            
            resistorValueRealM1D = (*it).resistorValueReal;
            resistorValueIdealM1D = (*it).resistorValueIdeal;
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
            
            if( (*it).currentHigh < 260e-6 )
            {
                VI.SetSamplesAverageCount(mypins, 1024 ); //32768
            }
            else
            {
                VI.SetSamplesAverageCount(mypins, 1024 ); //32768 
            }
            VI.SetBandwidthV(mypins, VI_COMP_MIN_OVERSHOOT, 0.0);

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

            std::cout << "real resistor value " << (*it).resistorValueReal << std::endl;
            
            for( int testIdStepCounter = 0; testIdStepCounter < XMLPARAM_nrSteps; ++testIdStepCounter )
            {
                // M1D declaration and initialization which is going to be used for PVM
                FloatM1D measAverageValueForceV(mypins.GetNumPins());
                FloatM1D MImeasM1D(mypins.GetNumPins());
                FloatM1D measAverageValueForceI( mypins.GetNumPins() );
                
                // Variables needed for normalization and logging of the measurements
                FloatM1D MItargetM1D(mypins.GetNumPins(), 0.0);
                FloatM1D MIdeltaM1D(mypins.GetNumPins(), 0.0);
                FloatM1D MIexpM1D(mypins.GetNumPins(), 0.0);
                FloatM1D MIlogM1D(mypins.GetNumPins(), 0.0);

                // calculate MIexp and FVexp which runs from -currentRange to +currentRange
                double MIexp = ( currentStep * testIdStepCounter) + (*it).currentLow;

                // calculate FVexp = ideal Voltage by U=I*R  (R= Rideal 0)
                double FVexp = ( resistorValueIdealM1D[ SITE_1 ][ 0 ]  *  MIexp );
                double FVForce = FVexp;
                
                // for simulation purpose
                measAverageValueForceV =  ( resistorValueIdealM1D[ SITE_1 ][ 0 ]  *  MIexp );

                VI.ForceV( mypins, FVForce, (*it).VOLTAGE_HIGH );
                
                // TODO remove low level clamp settings
                // currently the clamps influence the -5uA in the 5uA range.
                VI_DIAGS().RegWrite(mypins, HAWK::AD5560_CLH_DAC_X1, 0xFFFF7FFF);
                VI_DIAGS().RegWrite(mypins, HAWK::AD5560_CLL_DAC_X1, 0xFFFF0000);
                
                TIME.Wait( 0.1 ); //stable wait, but could be optimized
                
/////////////////////////////////////////////////////////////////////////////////
//                  DMM measurement                                            //
/////////////////////////////////////////////////////////////////////////////////
                double dmm_result;
//                if( (*it).currentHigh < 30e-3 )
//                {

                DMM().make_meter_measurement( dmm_result, FVexp );

                measAverageValueForceV = dmm_result;
                int testIdDMM = calculateTestIdDmm( dmm, testIdDefault, testIdStepSize, testIdStepCounter, true  );

                cmd << "Vmeasure vForce with DMM, Range " << (*it).VOLTAGE_HIGH << "V Currentrange MI " << (*it).currentHigh << "A";

                double accuracyLimit = calculateAccuracyLimitDps( FVexp );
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
//                }
//                else
//                {
//                     DMM().make_meter_measurement(dmm_result, MIexp);
//
//                     measAverageValueForceI[ SITE_1 ][ 0 ] = dmm_result;
//
//                     double accuracyLimit = calculateAccuracyLimitsMIDps( (*it).currentHigh, MIexp, FVexp );
//
//                     int testIdDMM = calculateTestIdDmm( dmm, testIdDefault, testIdStepSize, testIdStepCounter, true  );
//
//                     cmd << "DMM MI " << (*it).currentHigh << "A, " << (*it).VOLTAGE_HIGH << " V, VDUT: " << FVForce << "V" ;
//                     /* log multiPins results */
//                     dlogPassed &= logMultiPinsResult(
//                             mypins,
//                             testIdDMM,
//                             measAverageValueForceI,
//                             MIexp,
//                             ( accuracyLimit  ),
//                             DLOG::DLOG_SCALE_AUTO,
//                             DLOG::DLOG_UNIT_AMP,
//                             cmd );
//                }
                  
/////////////////////////////////////////////////////////////////////////////////
//                  PVM measurement                                            //
/////////////////////////////////////////////////////////////////////////////////
#if 0                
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

                VI_DIAGS().WaitForReady( mypins );
                TIME.Wait( 0.05 ); //stable wait, but could be optimized
                
                VI.ReadMeasureAverage(mypins, measAverageValueForceV, measAverageValueForceV);
                
                // calculate the right testId
                int testIdPVM = calculateTestIdPvm( testIdDefault, testIdStepSize, testIdStepCounter );
                double accuracyLimit =  calculateAccuracyLimitPvm( dmm, (*it).VOLTAGE_HIGH,  FVexp );
                
                double pvmmeas_norm = (( measAverageValueForceV[SITE_1][0] - dmm_result) + FVexp );
                measAverageValueForceV = pvmmeas_norm;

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
#endif
                
/////////////////////////////////////////////////////////////////////////////////
//                  DPS MI measurement                                         //
/////////////////////////////////////////////////////////////////////////////////       
                VI.ClearMeasurements(mypins);
                
                VI.SetAccuracy(mypins, VI_ACCURACY_LOW);
                VI.StartMeasure(mypins, VI_MEASURE_I, VI_MEASURE_SAMPLES);

                TIME.Wait( 0.05 ); //stable wait, but could be optimized
                
                VI.ReadMeasureAverage ( mypins , MImeasM1D, MIexp );

                int testIdMI = calculateTestIdDps( testIdDefault, testIdStepSize, testIdStepCounter );                
                accuracyLimit = calculateAccuracyLimitsMIDps( (*it).currentHigh, MIexp, FVexp );

                MItargetM1D = dmm_result / resistorValueRealM1D;
                  
                MIexpM1D = MIexp;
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
                
                //CooldownTime
                if( (*it).currentHigh > 30e-3 )
                {
                    //calculate cooldowntime by means of Power
                    double power = MIexp * MIexp * (*it).resistorValueIdeal;
                    VI.ForceV(mypins, 0.0, (*it).VOLTAGE_HIGH);
                    TIME.Wait( power * 2 );
                }
            }
            
            VI.ForceV(mypins, 0.0, (*it).VOLTAGE_HIGH);
            TIME.Wait( 0.005 ); //stable wait, but could be optimized
        }

        VI.Gate(mypins, VI_GATE_OFF_HIZ);
        // Disconnect the pins in the selection after measurement
        VI.Disconnect(mypins);
    }

    return (dlogPassed) ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}

double vis72_vi_DPS_MI_at_DUT_vrf::MeasureResistors( double res )
{
        double meas_res;
        int resolution;
        double settleTime;
      
        DcvMeter::Measure_Range dmm_range = DcvMeter::DCVM_1M_OHM;


        if( res < 1 )
        {
            dmm_range = DcvMeter::DCVM_10_OHM;
            resolution = 1;
            settleTime = 0.1;
        }
        else
        if( res < 100 )
        {
            dmm_range = DcvMeter::DCVM_100_OHM;
            resolution = 1;
            settleTime = 0.1;
        }
        else
        if( res < 1000 )
        {
            dmm_range = DcvMeter::DCVM_1K_OHM;
            resolution = 1;
            settleTime = 0.1;
        }
        else
        if( res < 10e3 )
        {
            dmm_range = DcvMeter::DCVM_10K_OHM;
            resolution = 1;
            settleTime = 0.1;
        }
        else
        if( res < 100e3 )
        {
            dmm_range = DcvMeter::DCVM_100K_OHM;
            resolution = 1;
            settleTime = 2;
        }
        else
        if( res < 1e6 )
        {
            dmm_range = DcvMeter::DCVM_1M_OHM;
            resolution = 1;
            settleTime = 5;
        }
        else
        if( res < 100e6 )
        {
            dmm_range = DcvMeter::DCVM_1M_OHM;
            resolution = 1;
            settleTime = 10;
        }

        DMM().set_remote();
        DMM().SetInputResistance( 10.0E+09 );
        //  1.  Configure DMM in 4W-resistor mode
        DMM().ConnectDVMResistance(0, true);

        DMM().set_meter_config(
                DcvMeter::DCVM_FOUR_RES,
                dmm_range,
                DcvMeter::DCVM_SLOW_RATE,
                resolution );


        if( res > 1e6   &&   res < 10e6 )
        {
            PinM pinDMM1 = "DMM3458A_1"; 

            DMMDIAG.Initialize(pinDMM1); 

            DMMDIAG.SetMeasureRange( pinDMM1, 10e6 );
            DMMDIAG.SetMeasureResolution( pinDMM1, 1 );
            DMMDIAG.SetMeasureRate( pinDMM1, DMM_RATE_SLOW );
            DMMDIAG.SetMeasureSamples( pinDMM1, 1024 );
        }
        else
        if( res > 10e6  &&  res < 100e6 )
        {
            PinM pinDMM1 = "DMM3458A_1"; 

            DMMDIAG.Initialize(pinDMM1); 

            DMMDIAG.SetMeasureRange( pinDMM1, 100e6 );
            DMMDIAG.SetMeasureResolution( pinDMM1, 1 );
            DMMDIAG.SetMeasureRate( pinDMM1, DMM_RATE_SLOW );
            DMMDIAG.SetMeasureSamples( pinDMM1, 1024 );
        }
        else
        {
            PinM pinDMM1 = "DMM3458A_1"; 
            DMMDIAG.SetMeasureRate( pinDMM1, DMM_RATE_SLOW );
            DMMDIAG.SetMeasureSamples( pinDMM1, 1024 );
            
        }
        
        
        
        TIME.Wait( settleTime ); //settletime depends on the resistor.
        //the higher the value, the more settle-time is needed.

        //   3. Measure resistor value
        DMM().make_meter_measurement(meas_res, res );

        //   5. Disconnect DMM
        DMM().DisconnectDVM(0);

        return meas_res;
}

void vis72_vi_DPS_MI_at_DUT_vrf::getIRangesandAveragingDMM( std::vector<VIS72_RESISTORS_IRANGES_WITH_DMM> &ranges )
{
    //resistorsValue in Ohm,CurrentRange in A, MI averaging
    ranges.push_back( VIS72_RESISTORS_IRANGES_WITH_DMM(  -5e-6,      5e-6,      -2.5,   20.0,   497178.0,   500000.0   ) );
    ranges.push_back( VIS72_RESISTORS_IRANGES_WITH_DMM(  -25e-6,     25e-6,     -2.5,   20.0,   100000.0,   100000.0   ) );
    ranges.push_back( VIS72_RESISTORS_IRANGES_WITH_DMM(  -250e-6,    250e-6,    -2.5,   20.0,   10000.0,    10000.0    ) );
    ranges.push_back( VIS72_RESISTORS_IRANGES_WITH_DMM(  -2.5e-3,    2.5e-3,    -2.5,   20.0,   1000.0,     1000.0     ) );
    ranges.push_back( VIS72_RESISTORS_IRANGES_WITH_DMM(  -25e-3,     25e-3,     -2.5,   20.0,   100.0,      100.0      ) );
    ranges.push_back( VIS72_RESISTORS_IRANGES_WITH_DMM(  -100e-3,    500e-3,    -2.5,   6.0,    1.0,        1.0        ) );
    ranges.push_back( VIS72_RESISTORS_IRANGES_WITH_DMM(  -100e-3,    1000e-3,   -2.5,   2.5,    0.5,        0.5        ) );
}
