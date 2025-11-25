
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
/// \file     vis72_Chan_Load_dissipation_dv.cpp
/// \brief    vis72_Chan_Load_dissipation_dv tests the DPS and the PCL devices at 
///           the corner conditions for a configurable time.
///
/////////////////////////////////////////////////////////////////////////////////////

#include <iostream>
#include "vis72_Chan_Load_dissipation_dv.h"
#include "LoadBoardSupport.h"
#include "DMMDiag.h"
#include "Delta_PSU_EthSupport.h"

using namespace LTXC;
using namespace LTXC::PHX_VIS72;
using namespace LTXC::DCVAPI;
using namespace Cosmos;
using namespace LTXC::PHX_VIS72::SEG1::HAWK;
using namespace LTXC::PHX_VIS72::SEG1;
using namespace LTXC::Core;
using namespace UTL;

/**
 * RunTask is the "meat" of the vis72 diagnostic task.  This is where measurements are made,
 * and results are datalogged.
 *
 * @return single PASS/FAIL result of the task
 */
LTXC::DCVAPI::DiagStatus vis72_Chan_Load_dissipation_dv::RunTask()
{    
    /* Variable, which is return value for RunTask, default true, false when test failed */
    bool dlogPassed(true);
    bool retrieveXmlParams( true );
    /* Parameters which are retrieved from the XML file */
    int     XMLPARAM_tnStart = 0;
    int     XMLPARAM_tnEnd = 0;
    int     XMLPARAM_diagType; //0=Customer Verification, 1=Factory Verification, 2=Characterization

    int     XMLPARAM_nrRuns = 10;
    int     XMLPARAM_waitTime;
    bool    XMLPARAM_usePcl = false;
    const char * ipAdress = "255.255.255.255";
    UTL::PinML mypins = UTL_VOID;
    
    retrieveXmlParams &= DiagSupportAPI::GetCharParameter("TN_START",XMLPARAM_tnStart );
    retrieveXmlParams &= DiagSupportAPI::GetCharParameter("TN_END",XMLPARAM_tnEnd );
    retrieveXmlParams &= DiagSupportAPI::GetCharParameter("NR_RUNS", XMLPARAM_nrRuns );
    retrieveXmlParams &= DiagSupportAPI::GetCharParameter("DIAG_TYPE",XMLPARAM_diagType );
    retrieveXmlParams &= DiagSupportAPI::GetCharParameter("WAIT_TIME",XMLPARAM_waitTime);
    retrieveXmlParams &= DiagSupportAPI::GetCharParameter("USE_PCL",XMLPARAM_usePcl );
    retrieveXmlParams &= DiagSupportAPI::GetCharParameter("IP_ADDRESS", ipAdress ); 
    std::string channelsString( ipAdress, 30 );
    
    DLOG::DLogTestTitle("Chan Load Dissipation Verification", XMLPARAM_tnStart, XMLPARAM_tnEnd );

    if( false == retrieveXmlParams )
    {
        DCVSelectMode( SELECT_PARALLEL );
        DCVSelectFirstPins( mypins );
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
    
    LoadBoardSupport().init_VIS72_TESTDIB();

    std::cout << "be aware that only the channels which are interconnected on the loadboard can be used in the pinselection" << std::endl;

    DCVSelectMode( SELECT_PARALLEL );
    DCVSelectFirstPins(mypins);
    if( false == XMLPARAM_usePcl )
    {
        VI.Gate(mypins, VI_GATE_OFF_HIZ);
        /* Disconnect the pins before any setting can be made */
        VI.Disconnect(mypins);

        double FVexp;
        double MIexp;

        VIS72_TESTDIB_ICL_Resistor loadRes = VIS72_TESTDIB_ICL_R_800R;
        
        if( 0 == XMLPARAM_diagType )
        {
            std::cout << "corner-test 20V range " << std::endl;
            LoadBoardSupport().connect_ICL_Load( VIS72_TESTDIB_Channel_Select_All, VIS72_TESTDIB_ICL_R_800R, VIS72_TESTDIB_ICL_C_None );
            loadRes = VIS72_TESTDIB_ICL_R_800R;

            //set the quadrant in which the test is performed
            VI.SetConfig(mypins, 20 , 25e-3 );
            VI.SetMeasureIRange( mypins, 25e-3 );
            VI.Connect( mypins, VI_TO_DUT, VI_MODE_REMOTE );
            VI.ConnectDZ( mypins, VI_MODE_REMOTE );
            VI.ForceV( mypins, 20.0, 20.0 );
            FVexp = 20;
            MIexp = 25e-3;
        }
        else
        if( 1 == XMLPARAM_diagType )
        {
            std::cout << "corner-test 6V range " << std::endl;
            LoadBoardSupport().connect_ICL_Load( VIS72_TESTDIB_Channel_Select_All, VIS72_TESTDIB_ICL_R_12R, VIS72_TESTDIB_ICL_C_None );
            loadRes = VIS72_TESTDIB_ICL_R_12R;
            //set the quadrant in which the test is performed
            VI.SetConfig(mypins, 6.0 , 0.5 );
            VI.SetMeasureIRange( mypins, 0.5 );
            VI.Connect( mypins, VI_TO_DUT, VI_MODE_REMOTE );
            VI.ConnectDZ( mypins, VI_MODE_REMOTE );
            VI.ForceV( mypins, 6.0, 6.0 );
            FVexp = 6;
            MIexp = 500e-3;
        }
        else
        if( 2 == XMLPARAM_diagType )
        {
            std::cout << "corner-test 2.5V range " << std::endl;
            LoadBoardSupport().connect_ICL_Load( VIS72_TESTDIB_Channel_Select_All, VIS72_TESTDIB_ICL_R_2R5, VIS72_TESTDIB_ICL_C_None );
            loadRes = VIS72_TESTDIB_ICL_R_2R5;

            //set the quadrant in which the test is performed
            VI.SetConfig(mypins, 2.5 , 1.0 );
            VI.SetMeasureIRange( mypins, 1.0 );
            VI.Connect( mypins, VI_TO_DUT, VI_MODE_REMOTE );
            VI.ConnectDZ( mypins, VI_MODE_REMOTE );
            VI.ForceV( mypins, 2.5, 2.5 );
            FVexp = 2.5;
            MIexp = 1.0;
        }
        else
        if( 3 == XMLPARAM_diagType )  //Q3   //current1 = 0.2582   current2 = 0.25880
        {
            std::cout << "corner-test -2.5V range " << std::endl;
            LoadBoardSupport().connect_ICL_Load( VIS72_TESTDIB_Channel_Select_All, VIS72_TESTDIB_ICL_R_25R, VIS72_TESTDIB_ICL_C_None );
            loadRes = VIS72_TESTDIB_ICL_R_25R;

            //set the quadrant in which the test is performed
            VI.SetConfig(mypins, 2.5 , 1.0 );
            VI.SetMeasureIRange( mypins, 1.0 );
            VI.Connect( mypins, VI_TO_DUT, VI_MODE_REMOTE );
            VI.ConnectDZ( mypins, VI_MODE_REMOTE );
            VI.ForceV( mypins, -2.5, 2.5 );
            FVexp = -2.5;
            MIexp = -0.1;
        }

        VI.Gate(mypins, VI_GATE_ON);

        for( int i = 0; i < XMLPARAM_nrRuns; ++i)
        {

            FloatS time = TIME.GetTimer();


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

            FloatM1D measAverageValueForceV( mypins.GetNumPins() );

            VI.ClearMeasurements(mypins);
            //do a PVM measurement
            VI.SetAccuracy(mypins, VI_ACCURACY_HIGH);
            VI.SetMeasureVRange( mypins, FVexp);
            VI.SetSamplesAverageCount(mypins, 128 );

            VI.Wait(mypins);
            VI.StartMeasure(mypins, VI_MEASURE_V, VI_MEASURE_SAMPLES);
            VI.Wait(mypins);
            VI.ReadMeasureAverage(mypins, measAverageValueForceV, FVexp );

            double accuracyLimit = calculateAccuracyLimitDps( FVexp );
            
            switch( XMLPARAM_diagType )
            {
                case 0:
                {
                    cmd << "PVM MV 20V range ";
                    break;
                }
                case 1:
                {
                    cmd << "PVM MV 6V range ";
                    break;
                }
                case 2:
                case 3:
                {
                    cmd << "PVM MV 2.5V range ";
                    break;
                }
                default:
                {
                    std::cout << "fail not a good option was given in XML" << std::endl;
                }
            }
            /* log multiPins results */
                dlogPassed &= logMultiPinsResult(
                        mypins ,
                        1000 + i,
                        measAverageValueForceV,
                         FVexp ,
                        ( accuracyLimit ),
                        DLOG::DLOG_SCALE_AUTO,
                        DLOG::DLOG_UNIT_VOLT,
                        cmd );
 
            VI.ClearMeasurements(mypins);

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

            FloatM1D MImeasM1D (  mypins.GetNumPins());

            VI.ClearMeasurements(mypins);

            VI.SetAccuracy(mypins, VI_ACCURACY_LOW);
            VI.SetMeasureIRange( mypins, MIexp );
            VI.SetSamplesAverageCount(mypins, 1024 );
            VI.StartMeasure(mypins, VI_MEASURE_I, VI_MEASURE_SAMPLES);
            //Wait until Measurement Ready
            VI.Wait(mypins);
            VI.ReadMeasureAverage ( mypins , MImeasM1D, 0 );

            switch( XMLPARAM_diagType )
            {
                case 0:
                {
                    cmd << "DPS MI 25mA range ";
                    break;
                }
                case 1:
                {
                    cmd << "DPS MI 500mA range ";
                    break;
                }
                case 2:
                case 3:
                {
                    cmd << "DPS MI 1A range ";
                    break;
                }
                default:
                {
                    std::cout << "fail not a good option was given in XML" << std::endl;
                }
            }

            //log multiPins result
                dlogPassed &= logMultiPinsResult(
                       mypins,
                       2000 + i,
                       MImeasM1D,
                       MIexp,
                       MIexp * 0.05,  //resistor loadboard has an max-error of 5%
                       DLOG::DLOG_SCALE_AUTO,
                       DLOG::DLOG_UNIT_AMP,
                       cmd );
              
            //************************************************************************************************
            //Do DPS MV
            //************************************************************************************************
            FloatM1D MVmeasM1D (  mypins.GetNumPins());

            VI.ClearMeasurements(mypins);

            VI.SetAccuracy(mypins, VI_ACCURACY_LOW);
            VI.SetSamplesAverageCount(mypins, 1024 );
            VI.StartMeasure(mypins, VI_MEASURE_V, VI_MEASURE_SAMPLES);
            VI.ReadMeasureAverage ( mypins , MVmeasM1D, FVexp );

            switch( XMLPARAM_diagType )
            {
                case 0:
                {
                    cmd << "DPS MV range 20V ";
                    break;
                }
                case 1:
                {
                    cmd << "DPS MV range 6V ";
                    break;
                }
                case 2:
                case 3:
                {
                    cmd << "DPS MV range 2.5V ";
                    break;
                }
                default:
                {
                    std::cout << "fail not a good option was given in XML" << std::endl;
                }
            }
        /* log multiPins results */
            dlogPassed &= logMultiPinsResult(
                    mypins ,
                    3000 + i,
                    MVmeasM1D,
                     FVexp ,
                    ( accuracyLimit ),
                    DLOG::DLOG_SCALE_AUTO,
                    DLOG::DLOG_UNIT_VOLT,
                    cmd );
            //************************************************************************************************
            //Do a DMM measurement
            //************************************************************************************************

            DMM().set_remote();
            DMM().SetInputResistance( 10.0E+09 );


            DMM().ConnectDVMVoltage(0); //the meter is used with front-measurement directly to the loadboard
            DMM().set_meter_config(DcvMeter::DCVM_VOLTS_DC, DcvMeter::DCVM_10_V, DcvMeter::DCVM_NULL_RATE, 1e-5);
            DMMDIAG.WriteString(dmm_diagpin, "FIXEDZ ON");

            switch( XMLPARAM_diagType )
            {
                case 0:
                {
                    DMM().set_meter_config(
                            DcvMeter::DCVM_VOLTS_DC,
                            DcvMeter::DCVM_100_V,
                            DcvMeter::DCVM_NULL_RATE,
                            1e-4 );
                    DMMDIAG.WriteString(dmm_diagpin, "FIXEDZ ON");
                    cmd << "DMM MV range 20V ";
                    break;
                }
                case 1:
                {
                    DMM().set_meter_config(
                            DcvMeter::DCVM_VOLTS_DC,
                            DcvMeter::DCVM_10_V,
                            DcvMeter::DCVM_NULL_RATE,
                            1e-5 );
                    DMMDIAG.WriteString(dmm_diagpin, "FIXEDZ ON");
                    cmd << "DMM MV range 6V ";
                    break;
                }
                case 2:
                case 3:
                {
                    DMM().set_meter_config(
                            DcvMeter::DCVM_VOLTS_DC,
                            DcvMeter::DCVM_10_V,
                            DcvMeter::DCVM_NULL_RATE,
                            1e-5 );
                    DMMDIAG.WriteString(dmm_diagpin, "FIXEDZ ON");
                    cmd << "DMM MV range 2.5V ";
                    break;
                }
                default:
                {
                    std::cout << "fail not a good option was given in XML" << std::endl;
                }
            }
            
            double dmm_result;
            
            for( int count = 0; count < mypins.GetNumPins(); count++ )
            {
                LoadBoardSupport().connect_DMM_to_Icl(static_cast<VIS72_TESTDIB_Channel_Select_ICL>(0x01 << count ) ,loadRes ,VIS72_TESTDIB_DMM_ICL_DCVoltage_Meas );
                // Measure current with DMM
                DMM().make_meter_measurement(dmm_result, FVexp);
                measAverageValueForceV[ SITE_1 ][ count ] = dmm_result;
            }
            
            std::cout << "dmm_result " << dmm_result << std::endl;
            
            /* log multiPins results */
            dlogPassed &= logMultiPinsResult(
                    mypins,
                    4000 + i,
                    measAverageValueForceV,
                    FVexp,
                    ( accuracyLimit  ),
                    DLOG::DLOG_SCALE_AUTO,
                    DLOG::DLOG_UNIT_VOLT,
                    cmd );

   
            //************************************************************************************************
            //Setup the ADC to do the temperature measurement.
            //************************************************************************************************
            IntM1D measResult;
            const float Resolution=(20.0/0x1000000);
            IntM1D regSetting( mypins.GetNumPins() );

            //Set Measurement Buffer Pointer
             VI_DIAGS().RegWrite(mypins,MEAS_BUF_POINTER, 0x00000000);

             dump( mypins, "1 AD5560_REG1 ", AD5560_DPS_REG1, true);
             //read the original value from AD5560_DPS_REG1
             regSetting = VI_DIAGS().RegRead( mypins, AD5560_DPS_REG1, 0 );
             //Connect MEASOUT to TSense and Enable
             VI_DIAGS().RegWrite(mypins,AD5560_DPS_REG1, AD5560_DPS_REG1_ME_WE | (0xC << AD5560_DPS_REG1_ME_OFFSET));

             //Settling time AD5560
             LTXC::Cosmos::MicroSecDelay::wait(20000); // wait for 20ms

             //Wait until Measurement Ready
             VI.Wait(mypins);

             //Start the ADC Measurement
             VI_DIAGS().RegWrite(mypins,START_MEASUREMENT, START_MEASUREMENT_DPS_WE | START_MEASUREMENT_DPS);
             //Wait until Measurement Ready
             VI.Wait(mypins);

             FloatM1D measTemperature(mypins.GetNumPins());
             measResult = VI_DIAGS().RegRead(mypins, MEASURED_VALUE, 0x13B645);  //25 Degrees

             for (int ptr=0; ptr<mypins.GetNumPins(); ptr++)
             {
                 //Sign extend
                 if (measResult[SITE_1][ptr] & 0x800000) measResult[SITE_1][ptr]=measResult[SITE_1][ptr] | 0xFF000000;
                 else measResult[SITE_1][ptr]=measResult[SITE_1][ptr] & 0x00FFFFFF;
                 measTemperature[SITE_1][ptr] = (((measResult[SITE_1][ptr] * Resolution) - 1.54)/0.0047) + 25;

             }

            dlogPassed &= logMultiPinsResult(
                                              mypins,
                                              5000 + i,
                                              measTemperature,                     //Measured Temperature
                                              50,                      //Nominal Temperature
                                              ( 30 ),
                                              DLOG::DLOG_SCALE_NONE,
                                              DLOG::DLOG_UNIT_DEGREE,
                                              "AD5560 DIE temperature");

            //write back the orignal value
            VI_DIAGS().RegWrite(mypins, AD5560_DPS_REG1, regSetting[SITE_1][0] | 0xFFFF0000 );

            time = TIME.GetTimer() - time ;

            TIME.Wait( XMLPARAM_waitTime - time );
        }

        VI.Gate(mypins, VI_GATE_OFF_HIZ);
        /* Disconnect the pins before any setting can be made */
        VI.Disconnect(mypins);
    } //if false == usePCL 
    else //USE PCL
    {
        VI.Gate(mypins, VI_GATE_OFF_HIZ);
        /* Disconnect the pins before any setting can be made */
        VI.Disconnect(mypins);

        double FVexp;
        double MIexp;
        double rangeVoltage;
        VIS72_TESTDIB_PCL_Resistor loadRes = VIS72_TESTDIB_PCL_R_10R;
        
        if( 0 == XMLPARAM_diagType )  //Q2  PCL -2.5V/+200mA  R=6.25
        {
            std::cout << "corner-test PCL Q2, +200mA " << std::endl;
            loadRes = VIS72_TESTDIB_PCL_R_8R;

            //set the quadrant in which the test is performed
            VI.SetConfig(mypins, -2.5 , 0.2 );
            VI.Connect( mypins, VI_TO_DUT, VI_MODE_REMOTE );
            VI.ConnectDZ( mypins, VI_MODE_REMOTE );
            VI.ForceI( mypins, 0.2, 0.2 );
            FVexp = -0.2 * 8;
            MIexp = 0.2;
            rangeVoltage = -2.5;
        }
        else //0.84V * 0.7A = 0.5
        if( 1 == XMLPARAM_diagType ) //Q4 PCL 2.5/-1A  R=2.5
        {
            std::cout << "corner-test PCL Q4, -1000mA " << std::endl;
            loadRes = VIS72_TESTDIB_PCL_R_0R25;
            //set the quadrant in which the test is performed
            VI.SetConfig(mypins, 2.5 , -1.0 );
            VI.Connect( mypins, VI_TO_DUT, VI_MODE_REMOTE );
            VI.ConnectDZ( mypins, VI_MODE_REMOTE );
            VI.ForceI( mypins, -1.0, -1.0 );
            FVexp = 1.0 * 2.0;
            MIexp = -1.0;
            rangeVoltage = 2.5;
        }
        else
        if( 2 == XMLPARAM_diagType )  //Q4 PCL 8.0/-0.2  R=12.5
        {
            std::cout << "corner-test PCL Q4, -200mA " << std::endl;
            loadRes = VIS72_TESTDIB_PCL_R_10R;

            //set the quadrant in which the test is performed
            VI.SetConfig(mypins, 2.5 , -0.2 );
            VI.Connect( mypins, VI_TO_DUT, VI_MODE_REMOTE );
            VI.ConnectDZ( mypins, VI_MODE_REMOTE );
            VI.ForceI( mypins, -0.2, -0.2 );
            FVexp = 0.2 * 2.5;
            MIexp = -0.2;
            rangeVoltage = 8.0;
        }

        Delta_PSU_EthSupport().initDelta( channelsString );
        TIME.Wait( 0.5 ); //give Delta time to react

        /* configure the Delta to the vmid (is the half voltage) of the PCL range.
         * Because the delta PSU can only do positive voltages, so we have to make the voltage positive */
        Delta_PSU_EthSupport().setVoltage( MATH.Abs( rangeVoltage ) );
        Delta_PSU_EthSupport().setCurrent(5.0 );
        
        /* connect the supply to the PCL channels */
        if( FVexp > 0 )
        {
            LoadBoardSupport().connect_PowerSupply_to_Pcl( VIS72_TESTDIB_POWERSUPPLY_PCL_Mode_HIFtoLoad_LOFtoGND );
        }
        else
        {
            LoadBoardSupport().connect_PowerSupply_to_Pcl( VIS72_TESTDIB_POWERSUPPLY_PCL_Mode_HIFtoGND_LOFtoLoad );
        }

        int chan = (*UTL_GetInternalPinML(mypins).Begin()).GetBoardChannel();
        if( 1 == (chan % 2 ) )
        {
            LoadBoardSupport().connect_PCL_Load( VIS72_TESTDIB_Channel_Select_PCL_1, loadRes );
        }
        else
        {
            LoadBoardSupport().connect_PCL_Load( VIS72_TESTDIB_Channel_Select_PCL_0, loadRes );
        }
        
        //connect appropriate resistor
        LoadBoardSupport().connect_Breaker( true );
        LoadBoardSupport().connect_DMM_to_Pcl( loadRes, VIS72_TESTDIB_DMM_PCL_DCVoltage_Meas );
        
        VI.Gate(mypins, VI_GATE_ON);

        for( int i = 0; i < XMLPARAM_nrRuns; ++i )
        {

            FloatS time = TIME.GetTimer();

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

            FloatM1D measAverageValueForceV( mypins.GetNumPins() );

            VI.ClearMeasurements(mypins);
            //do a PVM measurement
            VI.SetAccuracy(mypins, VI_ACCURACY_HIGH);
            VI.SetMeasureVRange( mypins, FVexp);
            VI.SetSamplesAverageCount(mypins, 128 );

            VI.Wait(mypins);
            VI.StartMeasure(mypins, VI_MEASURE_V, VI_MEASURE_SAMPLES);
            VI.Wait(mypins);
            VI.ReadMeasureAverage(mypins, measAverageValueForceV, FVexp );

            double accuracyLimit = calculateAccuracyLimitDps( FVexp );
            
            switch( XMLPARAM_diagType )
            {
                case 0:
                {
                    cmd << "PVM MV 20V range ";
                    break;
                }
                case 1:
                {
                    cmd << "PVM MV 6V range ";
                    break;
                }
                case 2:
                case 3:
                {
                    cmd << "PVM MV 2.5V range ";
                    break;
                }
                default:
                {
                    std::cout << "fail not a good option was given in XML" << std::endl;
                }
            }
            /* log multiPins results */
                dlogPassed &= logMultiPinsResult(
                        mypins ,
                        1000 + i,
                        measAverageValueForceV,
                         rangeVoltage - FVexp,
                        ( accuracyLimit ),
                        DLOG::DLOG_SCALE_AUTO,
                        DLOG::DLOG_UNIT_VOLT,
                        cmd );

            VI.ClearMeasurements(mypins);

                
            //************************************************************************************************
            //do a PCL MI
            //************************************************************************************************

             FloatM1D MImeasM1D (  mypins.GetNumPins());

            // Trigger a PCL measurement
            VI.StartMeasure(mypins, VI_MEASURE_I, VI_MEASURE_AVERAGE);

            TIME.Wait( 0.01 ); //stable wait, but could be optimized

            VI.ReadMeasureAverage( mypins, MImeasM1D, MIexp );
            switch( XMLPARAM_diagType )
            {
                case 0:
                {
                    cmd << "PCL MI 200mA range ";
                    break;
                }
                case 1:
                {
                    cmd << "PCL MI -1A range ";
                    break;
                }
                case 2:
                case 3:
                {
                    cmd << "PCL MI -200mA range ";
                    break;
                }
                default:
                {
                    std::cout << "fail not a good option was given in XML" << std::endl;
                }
            }

            //log multiPins result
                dlogPassed &= logMultiPinsResult(
                       mypins,
                       2000 + i,
                       MImeasM1D,
                       MIexp,
                       MIexp * 0.05,  //resistor loadboard has an max-error of 5%
                       DLOG::DLOG_SCALE_AUTO,
                       DLOG::DLOG_UNIT_AMP,
                       cmd );
                
            //************************************************************************************************
            //Do DPS MV/ PCL MV   (PCL does not have dedicated MV)
            //************************************************************************************************
            FloatM1D MVmeasM1D (  mypins.GetNumPins());

            VI.ClearMeasurements(mypins);

            // set the range of the DPS
            VI.SetMeasureVRange( mypins, FVexp);
            VI.SetSamplesAverageCount(mypins, 128 );
            VI.StartMeasure(mypins, VI_MEASURE_V, VI_MEASURE_SAMPLES);

            TIME.Wait( 0.01 ); //stable wait, but could be optimized

            VI.ReadMeasureAverage ( mypins , MVmeasM1D, FVexp );
            VI.ClearMeasurements( mypins );
                    
            switch( XMLPARAM_diagType )
            {
                case 0:
                {
                    cmd << "PCL MV range 2.5V ";
                    break;
                }
                case 1:
                {
                    cmd << "PCL MV range 2.5V ";
                    break;
                }
                case 2:
                case 3:
                {
                    cmd << "PCL MV range 8.0V ";
                    break;
                }
                default:
                {
                    std::cout << "fail not a good option was given in XML" << std::endl;
                }
            }
        /* log multiPins results */
            dlogPassed &= logMultiPinsResult(
                    mypins ,
                    3000 + i,
                    MVmeasM1D,
                    rangeVoltage - FVexp ,
                    ( accuracyLimit ),
                    DLOG::DLOG_SCALE_AUTO,
                    DLOG::DLOG_UNIT_VOLT,
                    cmd );
            //************************************************************************************************
            //Do a DMM measurement
            //************************************************************************************************
            DMM().set_remote();
            DMM().SetInputResistance( 10.0E+09 );

            DMM().ConnectDVMCurrent(0); //the meter is used with front-measurement directly to the loadboard
            DMM().set_meter_config(DcvMeter::DCVM_CURRENT_DC, DcvMeter::DCVM_1_I, DcvMeter::DCVM_NULL_RATE, 1e-5);

            switch( XMLPARAM_diagType )
            {
                case 0:
                {
                    DMM().set_meter_config(
                            DcvMeter::DCVM_CURRENT_DC,
                            DcvMeter::DCVM_1_I,
                            DcvMeter::DCVM_NULL_RATE,
                            1e-5 );
                    DMMDIAG.WriteString(dmm_diagpin, "FIXEDZ ON");
                    cmd << "DMM MV range 20V ";
                    break;
                }
                case 1:
                {
                    DMM().set_meter_config(
                            DcvMeter::DCVM_CURRENT_DC,
                            DcvMeter::DCVM_1_I,
                            DcvMeter::DCVM_NULL_RATE,
                            1e-5 );
                    cmd << "DMM MV range 2V5 ";
                    break;
                }
                case 2:
                {
                    DMM().set_meter_config(
                            DcvMeter::DCVM_CURRENT_DC,
                            DcvMeter::DCVM_1_I,
                            DcvMeter::DCVM_NULL_RATE,
                            1e-5 );
                    DMMDIAG.WriteString(dmm_diagpin, "FIXEDZ ON");
                    cmd << "DMM MV range 8V ";
                    break;
                }
                default:
                {
                    std::cout << "fail not a good option was given in XML" << std::endl;
                }
            }
            
            double dmm_result;

            DMM().make_meter_measurement(dmm_result, MIexp);
            
            FloatM1D measAverageValueForceI( mypins.GetNumPins() );
            
            measAverageValueForceI[ SITE_1 ][ 0 ] = dmm_result;

            
            std::cout << "dmm_result " << dmm_result << std::endl;
            
            /* log multiPins results */
            dlogPassed &= logMultiPinsResult(
                    mypins,
                    4000 + i,
                    measAverageValueForceI,
                    MIexp,
                    ( accuracyLimit  ),
                    DLOG::DLOG_SCALE_AUTO,
                    DLOG::DLOG_UNIT_AMP,
                    cmd );

            time = TIME.GetTimer() - time ;
            std::cout << "time_2 " << time << std::endl;

            //wait for the wanted time minus the time already used for measuring
            TIME.Wait( XMLPARAM_waitTime - time ); 
        }
        Delta_PSU_EthSupport().DeinitDelta();
        
        VI.Gate(mypins, VI_GATE_OFF_HIZ);
        /* Disconnect the pins before any setting can be made */
        VI.Disconnect(mypins); 
    }

    return DCVAPI::DIAGSTATUS_PASS;
}
