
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
/// \file     vis72_PCL_Ganging_dv.cpp
/// \brief    vis72_PCL_Ganging_dv tests the PCL-ganging capabilities
///
///
/////////////////////////////////////////////////////////////////////////////////////

#include <iostream>
#include <fstream>
#include "vis72_PCL_Ganging_dv.h"
#include "LoadBoardSupport.h"
#include "Delta_PSU_EthSupport.h"



using namespace LTXC;
using namespace LTXC::PHX_VIS72;
using namespace LTXC::DCVAPI;
using namespace LTXC::PHX_VIS72::SEG1;
using namespace LTXC::PHX_VIS72::SEG1::HAWK;
using namespace VIS72::VI;
using namespace VIS72::VI::AD5560;
using namespace VIS72::VI::PCL;

/**
 * RunTask is the "meat" of the vis72 diagnostic task.  This is where measurements are made,
 * and results are datalogged.
 *
 * @return single PASS/FAIL result of the task
 */
LTXC::DCVAPI::DiagStatus vis72_PCL_Ganging_dv::RunTask()
{
    /* Variable, which is return value for RunTask, default true, false when test failed */
    bool dlogPassed(true);
    bool retrieveXmlParams( true );
    static int loopcount = 0;
    static int previousRange = 0;
    /* Parameters which are retrieved from the XML file */
    int     XMLPARAM_tnStart = 0;
    int     XMLPARAM_tnEnd = 0;
    int     XMLPARAM_nrSteps = 0;
    int     XMLPARAM_diagType = 0; //0=Customer Verification, 1=Factory Verification, 2=Characterization
    int     XMLPARAM_maxNrSteps = 0;
    int     XMLPARAM_range; //1=-1000mA, 2=-200mA, 3=+200mA
    const char * ipAdress = "255.255.255.255";
    UTL::PinML mypins = UTL_VOID;
    
    //necessary for variable STD_Log comment
    std::ostringstream cmd;

    DCVSelectMode( SELECT_PARALLEL );
    DCVSelectFirstPins( mypins );

    retrieveXmlParams &= DiagSupportAPI::GetCharParameter("TN_START",XMLPARAM_tnStart );           
    retrieveXmlParams &= DiagSupportAPI::GetCharParameter("TN_END",XMLPARAM_tnEnd );               
    retrieveXmlParams &= DiagSupportAPI::GetCharParameter("NR_STEPS",XMLPARAM_nrSteps );           
    retrieveXmlParams &= DiagSupportAPI::GetCharParameter("DIAG_TYPE",XMLPARAM_diagType );         
    retrieveXmlParams &= DiagSupportAPI::GetCharParameter("MAX_NR_STEPS",XMLPARAM_maxNrSteps ); 
    retrieveXmlParams &= DiagSupportAPI::GetCharParameter("RANGE",XMLPARAM_range );  
    retrieveXmlParams &= DiagSupportAPI::GetCharParameter("IP_ADDRESS", ipAdress ); 
    std::string channelsString( ipAdress, 30 );
    
    DLOG::DLogTestTitle("PCL GANGING VERIFICATION", XMLPARAM_tnStart, XMLPARAM_tnEnd );
    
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

    /* Vector is filled with the ranges (which are according spec )
     * also the samplesize of the dps/pvm is filled in, but these
     * values are dummy values and should be determined during tests*/

    std::vector<VIS72_FI_RANGES> PCLRanges;
    getPCLRangesandAveraging( PCLRanges );
    
    /* declare and ( initialize ) variables for this test */
    VIS72_DCVMETER dmm = DCVMETER_3458A;
    VIS72_DCVMETER dmmUsedDuringCalibration = DCVMETER_NONE;
    
    int testIdStepSize = 0;

    //check if all the retrieved parameters are valid
    /* check if one of the valid numbers of test steps is selected,  */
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

    // Initialize the DMM
    Init_DMM();
    
    /* calculate testIdstepsize for this run */
    /* the testIdstepsize is a multiplier in the function which calculates the
     * testId's.
     */
    testIdStepSize = ( XMLPARAM_maxNrSteps - 1 ) / ( XMLPARAM_nrSteps - 1 );

    DLOG::DLogTestMessage( 1, "Use the ""break on task"" option in combination with the breaktool within SMC+" );
    DLOG::DLogTestMessage( 1, "Use the first testId to break the test, this is default testId" );
    //extra safety checks if the break on task is enabled otherwise the test does'nt run
   
    DCVSelectMode( SELECT_PARALLEL );
    DCVSelectFirstPins( mypins );

    if( 0 == loopcount )
    {
        double time = TIME.GetTimer();
        DLOG::DLog( 10, (*mypins.Begin()).GetSlotNumber()[ SITE_1 ], 0, 1.0, 1.0, 0.9, 1.1, DLOG::DLOG_SCALE_AUTO, DLOG::DLOG_UNIT_INT, "Connect the Delta with the right polarity, Range option 1+2 normal, and opt 3 is reverse polarity!" );
        DLOG::DLog( 11, (*mypins.Begin()).GetSlotNumber()[ SITE_1 ], 0, 1.0, 1.0, 0.9, 1.1, DLOG::DLOG_SCALE_AUTO, DLOG::DLOG_UNIT_INT, "Also connect the capacitor with the right polarity" );
        time = TIME.GetTimer() - time ;
        if( time < 2.0 )
        {
            DLOG::DLogFailMessage( (*mypins.Begin()).GetSlotNumber()[ SITE_1 ], 0, 0, "break option could not be enabled because the time standing on the breakpoint was less then 2 seconds", "");
            return DCVAPI::DIAGSTATUS_FAIL;
        }
    }
    if( previousRange != XMLPARAM_range )
    {
        previousRange = XMLPARAM_range;
        loopcount = 0;
    }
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
        DMM().set_remote();
        DMM().SetInputResistance( 10.0E+09 );
        DMM().set_meter_config(
                DcvMeter::DCVM_VOLTS_DC,
                DcvMeter::DCVM_100_MILLI_V,
                DcvMeter::DCVM_SLOW_RATE,
                1e-6 );

        /* put a message on the screen when the user uses a DMM with a lower accuracy then
         * the DMM which is used during calibration of the PVM.
         */
        if( ( DCVMETER_34401A1 == dmm )   &&  ( DCVMETER_3458A == dmmUsedDuringCalibration ) )
        {
            DLOG::DLogTestMessage( 1, "System is calibrated with a DCVMETER with higher accuracy than actual DCVMETER." );
            DLOG::DLogTestMessage( 1, "Actual DCVMETER is used as reference." );
        }
    }

    /* init of the loadboard, and cbit-pins */
    Delta_PSU_EthSupport().initDelta( channelsString );
    TIME.Wait( 0.5 ); //stable wait, but could be optimized

    /* calculate the default offset, which is valid for each measurement (PVM, DPS(ADC) or DMM) */
    /* each VI-range the default is incremented with 1000 to be able to distinguish the different ranges
     * in the logs. therefore each pinselection the default is calculated again so it starts with the
     * default which belongs by the first range */

    int testIdDefault = 0;

    for( std::vector<VIS72_FI_RANGES>::iterator it = PCLRanges.begin(); it != PCLRanges.end(); ++it, testIdDefault += 1000 )
    {
        /* configure the Delta to the vmid (is the half voltage) of the PCL range.
         * Because the delta PSU can only do positive voltages, so we have to make the voltage positive */
        if(( 1 == XMLPARAM_range) && !double_equals( -1.0, (*it).CURRENT))
        {
            continue;
        }
        else if(( 2 == XMLPARAM_range) && !double_equals( -0.2, (*it).CURRENT))
        {
            continue;
        }
        else if(( 3 == XMLPARAM_range) && !double_equals( 0.2, (*it).CURRENT))
        {
            continue;
        }
        else if( ( XMLPARAM_range < 1 ) || ( XMLPARAM_range > 3 ) )
        {
            DLOG::DLogFailMessage( (*mypins.Begin()).GetSlotNumber()[ SITE_1 ], 0, 0, "Not a valid option for the range was given", ""); 
            return DCVAPI::DIAGSTATUS_FAIL;
        }
        
        Delta_PSU_EthSupport().setVoltage( MATH.Abs((*it).VOLTAGE) *  0.8 ); //half the maximum current

        Delta_PSU_EthSupport().setCurrent(5.0 );

        /* for ganging we select 0.25R as measurement resistor */
        
        /* reset testIdDefault */
        testIdDefault = calculateDefaultTestIdOffset( dmmUsedDuringCalibration, XMLPARAM_diagType);
        
        for( int gang = 1; gang < 8; gang *= 2 , testIdDefault += 500 )
        {
            switch( gang )
            {
                case 1:
                {
                    DCVSelectMode( SELECT_SERIAL );
                    break;
                }
                case 2:
                {
                    DCVSelectMode( SELECT_GANG_2 );
                    break;
                }
                case 4:
                {
                    DCVSelectMode( SELECT_GANG_16 );
                    break;
                }
                default:
                {
                    DCVSelectMode( SELECT_SERIAL );
                    break;
                }
            }
            while( DCVSelectNextPins(mypins) )
            {
                PinML mySlavePins = GetSlavePins(mypins, gang, true );
                VI.SetConfigIndependent(mySlavePins);
                VI.SetConfigIndependent(mypins);
                /* calculate current step on the fly, depending on currentRange and number of steps */
                double currentStep = ( ( (*it).CURRENT * gang  ) - ((*it).MINIMUM_CURRENT * gang ))  / ( XMLPARAM_nrSteps - 1) ;

                std::cout << "currentStep: " << currentStep << std::endl;
                std::cout << "(*it).CURRENT" << (*it).CURRENT << std::endl;
                std::cout << "gang " << gang << std::endl;
                std::cout << "MINIMUM_CURRENT " << (*it).MINIMUM_CURRENT << std::endl;
                
                VI.Gate(mypins, VI_GATE_OFF_HIZ);
                /* Disconnect the pins before any setting can be made */
                VI.Disconnect(mypins);

                VI.SetConfig(mypins, (*it).VOLTAGE , (*it).CURRENT * gang );
            
                VI.Connect( mypins, VI_TO_DUT, VI_MODE_REMOTE );    
                VI.ConnectDZ( mypins, VI_MODE_REMOTE );
                
                VI.Gate(mypins, VI_GATE_ON);

                for( int testIdStepCounter = 0; testIdStepCounter < ( XMLPARAM_nrSteps ) ; ++testIdStepCounter )
                {
                    //************************************************************************************************
                    //check voltage across PCL with PCL_MV
                    //************************************************************************************************
                    double MIexp = ( currentStep * testIdStepCounter ) + ((*it).MINIMUM_CURRENT * gang );
                    
                    std::cout << "MIexp: " << MIexp << std::endl;
                    
                    VI.ForceI( mypins, MIexp, (*it).CURRENT * gang );

                    TIME.Wait( 0.2 ); //stable wait but could be optimized
                    
                    IntM1D PCL_Status;
                    PCL_Status = VI_DIAGS().RegRead(mypins, PCL_STATUS,0);
                    std::cout << "PCL alarm_2_2 " << std::hex << PCL_Status << std::endl;

                    if (FPGA_STATUS_PCL_ALM == (FPGA_STATUS_PCL_ALM & VI_DIAGS().RegRead(mypins, FPGA_STATUS)))
                    {
                        std::cout << "PCL alarms" << std::endl;
                        // Clear alarms
                        VI_DIAGS().RegWrite(mypins, PCL_STATUS, 0x070007);
                    }
                 

                    std::cout << "Delta-current 2 " << Delta_PSU_EthSupport().measureCurrent() << std::endl;
                    VI.ClearMeasurements( mypins );
                    // Check Voltage PCL
                    VI.StartMeasure(mypins, VI_MEASURE_V, VI_MEASURE_SAMPLES); //PCL
                    FloatM1D measVPCL ( mypins.GetNumPins());
                    
                    VI.ReadMeasureAverage(mypins, measVPCL, 0.0);
                    
                    int testIdPCL = 0;

                    /* the boolean (last argument) is set to false for the voltageMeasurement */
                    testIdPCL = calculateTestIdDps( testIdDefault, testIdStepSize,   testIdStepCounter, false  );

                    double accuracyLimit;
                    accuracyLimit = 20e-3; //20mV because the Delta supply is not very accurate
                    
                    cmd << "Vmeasure VDut with PCL, Range " << (*it).VOLTAGE << "V Currentrange MI " << (*it).CURRENT << "A GANG " << gang;
                    /*log PCL voltage results */
                    dlogPassed &= logMultiPinsResult(
                            mypins,
                            testIdPCL,
                            measVPCL,
                            (*it).VOLTAGE *  0.8 , /* we should had set the voltage to exact half the working voltage */
                            ( accuracyLimit ),
                            DLOG::DLOG_SCALE_AUTO,
                            DLOG::DLOG_UNIT_VOLT,
                            cmd );
                    
                    VI.ClearMeasurements( mypins );

                    //************************************************************************************************
                    //check current with DMM by means of measuring the voltage across a resistor
                    //************************************************************************************************
                    double voltage;
                    DMM().make_meter_measurement(voltage, 0.0 );

                    double current = voltage / 0.001;
                    std::cout << "DMM voltage " << voltage << std::endl;
                    FloatM1D measIDPS_DMM ( mypins.GetNumPins());
                    measIDPS_DMM = -1 * current; //current of dmm is in reverse
                    
                    int testIdDMM = 0;

                    /* the boolean (last argument) is set to false for the voltageMeasurement */
                    testIdDMM = calculateTestIdDmm( dmm, testIdDefault, testIdStepSize,   testIdStepCounter, true  );
                    
                    accuracyLimit = calculateAccuracyLimitFIPcl( *it, MIexp, ((*it).VOLTAGE / 2 ) , gang );
                    
                    cmd << "Imeasure IDut with DMM, Range " << (*it).VOLTAGE << "V Currentrange MI " << (*it).CURRENT << "A GANG " << gang;

                  
                    dlogPassed &= logMultiPinsResult(
                            mypins,
                            testIdDMM,
                            measIDPS_DMM,
                            MIexp,
                            accuracyLimit,
                            DLOG::DLOG_SCALE_AUTO,
                            DLOG::DLOG_UNIT_AMP,
                            cmd );

                    //************************************************************************************************
                    //check current PCL
                    //************************************************************************************************
                    VI.ClearMeasurements( mypins );
                    VI.StartMeasure(mypins, VI_MEASURE_I, VI_MEASURE_SAMPLES); 
                    TIME.Wait( 0.2 ); //stable wait, but could be optimized
                    FloatM1D measIDPS ( mypins.GetNumPins());
                    FloatM1D MIExpectedM1D( mypins.GetNumPins() );
                    FloatM1D MITargetM1D( mypins.GetNumPins() );
                    FloatM1D MIDeltaM1D( mypins.GetNumPins() );
                    FloatM1D MILogM1D( mypins.GetNumPins() );
                    
                    VI.ReadMeasureAverage(mypins, measIDPS, 0);
                    
                    /* the boolean (latest argument) is set to true for the currentMeasurement */
                    testIdPCL = calculateTestIdPCL( testIdDefault, testIdStepSize,   testIdStepCounter, true  );           

                    MIExpectedM1D = MIexp;
                    MITargetM1D = measIDPS_DMM;
                    MIDeltaM1D = MITargetM1D - MIExpectedM1D;
                    MILogM1D = measIDPS - MIDeltaM1D;

                    accuracyLimit = calculateAccuracyLimitMIPcl( *it, MIexp, (*it).VOLTAGE, gang );
                    
                    cmd << "Imeasure IDut with PCL, Range " << (*it).VOLTAGE << "V Currentrange MI " << (*it).CURRENT << "A GANG " << gang;
                    //log multiPins result
                    dlogPassed &= logMultiPinsResult(
                            mypins,
                            testIdPCL,
                            MILogM1D,
                            MIexp,
                            accuracyLimit,
                            DLOG::DLOG_SCALE_AUTO,
                            DLOG::DLOG_UNIT_AMP,
                            cmd );

                    VI.ClearMeasurements( mypins );

                } // for( int testIdStepCounter = 0; 

                VI.Gate(mypins, VI_GATE_OFF_HIZ);
                /* Disconnect the pins before any setting can be made */
                VI.Disconnect(mypins);
                //releasing the mySlavePins for other purposes
                VI.SetConfigIndependent(mySlavePins);
                VI.SetConfigIndependent(mypins);
            } // while( DCVSelectNextPins(mypins) ) 
        } // int gang = 1;
        LoadBoardSupport().connect_Breaker( false );
    } // std::vector<VIS72_RESISTORS_IRANGES>::iterator it = IRanges.begin(); 

    Delta_PSU_EthSupport().DeinitDelta();
    
    loopcount++;
    std::cout << "loopcount " << loopcount << std::endl;
    return DCVAPI::DIAGSTATUS_PASS;
}
