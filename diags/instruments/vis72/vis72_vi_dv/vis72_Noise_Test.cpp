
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
/// \file     vis72_Noise_Test.cpp
/// \brief    vis72_Noise_Test is test to determine the
///           noise of the source and measure functionality of the PMVI
///
///
/////////////////////////////////////////////////////////////////////////////////////

#include <iostream>
#include "vis72_Noise_Test.h"
#include <fstream>
#include <string>
#include <stdio.h>
#include "vi/support/pmvi/idriver/vis72_vi_cal_support.h"   // for cal support functions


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
LTXC::DCVAPI::DiagStatus vis72_Noise_Test::RunTask()
{
    /* Variable, which is return value for RunTask, default true, false when test failed */
    bool dlogPassed(true);
    bool retrieveXmlParams( true );
    
    /* Parameters which are retrieved from the XML file */
    int     XMLPARAM_tnStart = 0;
    int     XMLPARAM_tnEnd = 0;
    int     XMLPARAM_nrSteps;
    double  XMLPARAM_guardBand;
    int     XMLPARAM_diagType; //depending on the range under test, select the right range
    int     XMLPARAM_maxNrSteps;
    int  XMLPARAM_testIndex;
    double  XMLPARAM_rangeValue;
    UTL::PinML mypins = UTL_VOID;
    
    retrieveXmlParams &= DiagSupportAPI::GetCharParameter("TN_START",XMLPARAM_tnStart );          
    retrieveXmlParams &= DiagSupportAPI::GetCharParameter("TN_END",XMLPARAM_tnEnd );               
    retrieveXmlParams &= DiagSupportAPI::GetCharParameter("NR_STEPS",XMLPARAM_nrSteps );           
    retrieveXmlParams &= DiagSupportAPI::GetCharParameter("GUARD_BAND",XMLPARAM_guardBand );       
    retrieveXmlParams &= DiagSupportAPI::GetCharParameter("DIAG_TYPE",XMLPARAM_diagType );         
    retrieveXmlParams &= DiagSupportAPI::GetCharParameter("MAX_NR_STEPS",XMLPARAM_maxNrSteps );    
    retrieveXmlParams &= DiagSupportAPI::GetCharParameter("TEST",XMLPARAM_testIndex );
    retrieveXmlParams &= DiagSupportAPI::GetCharParameter("RANGE_VALUE",XMLPARAM_rangeValue );
    
    DLOG::DLogTestTitle("PMVI_NOISE_TEST", XMLPARAM_tnStart, XMLPARAM_tnEnd );
    
    if( false == retrieveXmlParams )
    {
        DCVSelectMode( SELECT_PARALLEL );
        DCVSelectFirstPins( mypins );
        DLOG::DLogFailMessage( (*mypins.Begin()).GetSlotNumber()[ SITE_1 ], 0, 0, "Error while retrieving parameters from XML", "");
        return DCVAPI::DIAGSTATUS_FAIL;
    }
    
    switch( XMLPARAM_testIndex )
    {
        case 1:
        {
            DCVSelectMode( SELECT_SERIAL );
            while( DCVSelectNextPins( mypins ))
            {
                VI.Connect( mypins, VI_TO_DUT, VI_MODE_REMOTE );
                VI.Gate(mypins, VI_GATE_ON);
                VI.SetMeasureIRange( mypins, XMLPARAM_rangeValue );

                if( XMLPARAM_rangeValue < 50e-3 )
                {
                    VI.ForceV(mypins, 0, 20); //force 0V
                }
                else
                if( XMLPARAM_rangeValue < 600e-3 )
                {
                    VI.ForceV(mypins, 0, 6); //force 0V
                }
                else
                {
                    VI.ForceV(mypins, 0,2.5); //force 0V
                }
                dump( mypins, "DPS_REG 1", AD5560_DPS_REG1, true );
                VI.ClearMeasurements(mypins);
            }

            VI.Gate(mypins, VI_GATE_OFF_HIZ);
            VI.Disconnect( mypins );
            break;
        }
        case 2:
        {
            //test is executed with an 1.5R as resistor.
            //the voltage across this resistor is multiplied a 1000 times.
            DCVSelectMode( SELECT_SERIAL );
            while( DCVSelectNextPins( mypins ))
            {
                int pcl_range = XMLPARAM_diagType;
                //set the quadrant in which the test is performed
                if( 1 == pcl_range)
                {
                    VI.SetConfig(mypins, -2.5 , 0.2 );
                    VI.Connect( mypins, VI_TO_DUT, VI_MODE_REMOTE );
                    VI.ConnectDZ( mypins, VI_MODE_REMOTE );
                    VI.ForceI( mypins, 0.01, 0.2 ); //10mA is the lowest voltage possible
                }
                else if( 2 == pcl_range )
                {
                    VI.SetConfig(mypins, 8.0 , -0.2 );
                    VI.Connect( mypins, VI_TO_DUT, VI_MODE_REMOTE );
                    VI.ConnectDZ( mypins, VI_MODE_REMOTE );
                    VI.ForceI( mypins, -0.01, -0.2 ); //10mA is the lowest voltage possible
                }
                else if ( 3 == pcl_range )
                {
                    VI.SetConfig(mypins, 2.5 , -1.0 );
                    VI.Connect( mypins, VI_TO_DUT, VI_MODE_REMOTE );
                    VI.ConnectDZ( mypins, VI_MODE_REMOTE );
                    VI.ForceI( mypins, -0.02, -1.0 ); //20mA is the lowest voltage possible
                }
                VI.Gate( mypins, VI_GATE_ON );
                FloatM1D MImeasM1D (  mypins.GetNumPins());

                VI.SetSamplesAverageCount(mypins, 128 );
                // Trigger a PCL measurement
                VI.StartMeasure(mypins, VI_MEASURE_I, VI_MEASURE_AVERAGE);

                TIME.Wait( 0.01 ); //stable wait, but could be optimized

                VI.ReadMeasureAverage( mypins, MImeasM1D, 0.1 );

                std::cout << "measured " << MImeasM1D[SITE_1][0] << std::endl;
            }

            VI.Gate(mypins, VI_GATE_OFF_HIZ);
            VI.Disconnect( mypins );
            
            break;
        }
        case 3:
        {
            DCVSelectMode( SELECT_SERIAL );
            while( DCVSelectNextPins( mypins ))
            {
                FILE *fp;
                fp=fopen("Noise_test_Log.csv","w");

                const int capture_count = 32768;//32768; //4096;
                VI.SetTimeout(10);
                VI.SetSamplesAverageCount(mypins, capture_count);
                VI.SetMeasureSamples(mypins, 1);
                VI.SetMeasureDelay(mypins, 0.001);


                VI.SetAccuracy(mypins, VI_ACCURACY_HIGH );
                int mv_range_index = XMLPARAM_diagType;
                if(0x1 == (mv_range_index & 0x1))
                {
                    VI.SetMeasureVRange( mypins, 20.0 );
                }
                else
                {
                    VI.SetMeasureVRange( mypins, 6.0 );
                }
                //Set Firmware in capture mode so it stores each measurement instead of averaging
                VI_DIAGS().RegWrite(
                        mypins,
                        PVM_MEASURE_CONFIG,
                        PVM_MEASURE_CONFIG_STORE_ALL | PVM_MEASURE_CONFIG_STORE_ALL_WE);

                TIME.Wait( 0.2 ); //stable wait, but could be optimized

                for( int measCount = 0; measCount < 8; ++measCount ) //count is 8, because this gives about 1Seconds of data at 250KS/s = 10-periods of 10hz
                {
                    VI_DIAGS().RegWrite(mypins,PVM_MEASURE_CONFIG,PVM_MEASURE_CONFIG_SAMPLE_PERIOD_WE |  0x0 );
                    VI_DIAGS().RegWrite(mypins,PVM_SETTLING_DELAY,PVM_SETTLING_DELAY_VAL_WE |  0x0 );
                    VI.ClearMeasurements(mypins);
                    VI.StartMeasure(mypins, VI_MEASURE_V, VI_MEASURE_SAMPLES);
                    TIME.Wait( 0.0005 );
                    VI.Wait(mypins);

                    IntM2D raw_results;
                    VI_DIAGS().RegWrite(mypins, DDR_CAPTURE_POINTER, 0x0, true);
                    raw_results = VI_DIAGS().HydrantRead(mypins, CAPTURE_MEMORY_DATA, capture_count);

                    utl_IPinML ipins = UTL_GetInternalPinML(mypins);
                    for(utl_IPinMLIter pinIter = ipins.Begin(); !pinIter.End(); ++pinIter)
                    {
                        const int slotnr = (*pinIter).GetBoardSlot();
                        const int channr = (*pinIter).GetBoardChannel();

                        Cosmos::ArrayOfDouble correction_values(7);

                        if(0x1 == (mv_range_index & 0x1))
                        {
                            VIS72_VI_CAL_SUPPORT::AccessCalValues(
                                            slotnr, 
                                            channr, 
                                            VIS72::CAL::CAL_STRUCT_PVM_MV, 
                                            VIS72::CAL::CAL_RANGE_PVM_MV_RANGE_20_V, 
                                            correction_values,
                                            false);
                        }
                        else
                        {
                            VIS72_VI_CAL_SUPPORT::AccessCalValues(
                                            slotnr, 
                                            channr, 
                                            VIS72::CAL::CAL_STRUCT_PVM_MV, 
                                            VIS72::CAL::CAL_RANGE_PVM_MV_RANGE_6_V, 
                                            correction_values,
                                            false);
                        }

                        for (int Sample=0; Sample<capture_count; ++Sample)
                        {
                            //convert results
                            unsigned int adc_value = raw_results[SITE_1][0][Sample];
                            double retval;
                            double adc_range;
                            bool negative = (adc_value & 0x800000) == 0x800000;

                            // check for PVM range
                            if(0x1 == (mv_range_index & 0x1))
                            {
                                adc_range = VIS72::VI::PVM_MV_RANGE_20_V_FSR / 2.0;
                            }
                            else
                            {
                                adc_range = VIS72::VI::PVM_MV_RANGE_6_V_FSR / 2.0;
                            }

                            adc_value &= 0x7FFFFF;

                            if(negative)
                            {
                                adc_value = 0x800000 - adc_value;
                            }

                            retval = (adc_range * (adc_value / (double)0x800000));

                            if(negative)
                            {
                                retval *= -1;
                            }

                            fprintf(fp,"%13.9f\n",retval);
                        }
                    }
                }

                fclose(fp);
            }

            VI.Gate(mypins, VI_GATE_OFF_HIZ);
            VI.Disconnect( mypins );
            break;
        }
        case 4:
        {
            DCVSelectMode( SELECT_SERIAL );
            while( DCVSelectNextPins( mypins ))
            {
                VI.SetAccuracy(mypins, VI_ACCURACY_LOW ); //selects DPS
                //init triggerPin (needed for some test with undefined transients)
                VI.Connect( mypins, VI_TO_DUT, VI_MODE_REMOTE );
                VI.ConnectDZ( mypins, VI_MODE_REMOTE );

                FILE *fp;
                fp=fopen("Noise_test_Log.csv","w");

                const int capture_count = 32768;//32768; //4096;
                VI.SetTimeout(10);
                VI.SetSamplesAverageCount(mypins, capture_count);
                VI.SetMeasureSamples(mypins, 1);
                VI.SetMeasureDelay(mypins, 0.001);


                FloatM1D measAverageValueDPS        (mypins.GetNumPins());
                int mv_range_index = XMLPARAM_diagType;
                if( 1 == mv_range_index )
                {
                    VI.SetMeasureVRange( mypins, 10.0 );
                    VI.MeasureVAverage(mypins, measAverageValueDPS, 0.0);
                }
                else if( 3 == mv_range_index )
                {
                    VI.SetMeasureVRange( mypins, 20.0 );
                    VI.MeasureVAverage(mypins, measAverageValueDPS, 0.0);
                }
                //Set Firmware in capture mode so it stores each measurement instead of averaging
                VI_DIAGS().RegWrite(
                        mypins,
                        DPS_MEASURE_CONFIG,
                        DPS_MEASURE_CONFIG_STORE_ALL | DPS_MEASURE_CONFIG_STORE_ALL_WE);

                TIME.Wait( 0.2 ); //stable wait, but could be optimized

                for( int measCount = 0; measCount < 8; ++measCount ) //count is 8, because this gives about 1.3Seconds of data at 200KS/s = 13-periods of 10hz
                {
                    VI_DIAGS().RegWrite(mypins,DPS_MEASURE_CONFIG,DPS_MEASURE_CONFIG_SAMPLE_PERIOD_WE |  0x0 );
                    VI_DIAGS().RegWrite(mypins,DPS_ADC_CONFIG,DPS_ADC_CONFIG_OS_WE |  0x0 );
                    VI_DIAGS().RegWrite(mypins,DPS_SETTLING_DELAY,DPS_SETTLING_DELAY_DELAY_WE |  0x0 );
                    VI.ClearMeasurements(mypins);
                    VI.StartMeasure(mypins, VI_MEASURE_V, VI_MEASURE_SAMPLES);
                    dump( mypins, "DPS_MEASURE_CONFIG 2", DPS_MEASURE_CONFIG, true );
                    dump( mypins, "DPS_SETTLING_DELAY 2", DPS_SETTLING_DELAY, true );
                    dump( mypins, "DPS_ADC_CONFIG 2", DPS_ADC_CONFIG, true );
                    TIME.Wait( 0.0005 );
                    VI.Wait(mypins);

                    IntM2D raw_results;
                    VI_DIAGS().RegWrite(mypins, DDR_CAPTURE_POINTER, 0x0, true);
                    raw_results = VI_DIAGS().HydrantRead(mypins, CAPTURE_MEMORY_DATA, capture_count);

                    utl_IPinML ipins = UTL_GetInternalPinML(mypins);
                    for(utl_IPinMLIter pinIter = ipins.Begin(); !pinIter.End(); ++pinIter)
                    {
                        const int slotnr = (*pinIter).GetBoardSlot();
                        const int channr = (*pinIter).GetBoardChannel();

                        Cosmos::ArrayOfDouble correction_values(7);

                        if( 1 == mv_range_index )
                        {
                            VIS72_VI_CAL_SUPPORT::AccessCalValues(
                                            slotnr, 
                                            channr, 
                                            VIS72::CAL::CAL_STRUCT_DPS_MV, 
                                            VIS72::CAL::CAL_RANGE_DPS_MV_RANGE_10_V, 
                                            correction_values,
                                            false);
                        }
                        else if( 3 == mv_range_index )
                        {
                            VIS72_VI_CAL_SUPPORT::AccessCalValues(
                                            slotnr, 
                                            channr, 
                                            VIS72::CAL::CAL_STRUCT_DPS_MV, 
                                            VIS72::CAL::CAL_RANGE_DPS_MV_RANGE_20_V, 
                                            correction_values,
                                            false);
                        }

                        for (int Sample=0; Sample<capture_count; ++Sample)
                        {
                            unsigned int adc_value = raw_results[SITE_1][0][Sample];
                            double retval;
                            double adc_range = VIS72::VI::MAX_V_MV1 / 2.0;
                            const bool negative = (adc_value & 0x800000) == 0x800000;

                            if((0 == mv_range_index) || (2 == mv_range_index))
                            {
                                adc_range = VIS72::VI::MAX_V_MV0 / 2.0;        
                            }

                            adc_value &= 0x7FFFFF;

                            if(negative)
                            {
                                adc_value = 0x800000 - adc_value;
                            }

                            //convert
                            retval = (adc_range * (adc_value / (double)0x800000));            

                            if(negative)
                            {
                                retval *= -1;
                            }

                            if(2 <= mv_range_index)
                            {
                                retval = (5.0 * retval) - VIS72::VI::AD5560_V_VMIN;
                            }

                            const double gain       = correction_values[0];
                            const double offset     = correction_values[1];

                            retval = (retval * gain) + offset;


                            fprintf(fp,"%13.9f\n",retval);
                        }
                    }
                }

                fclose(fp);
            }

            VI.Gate(mypins, VI_GATE_OFF_HIZ);
            VI.Disconnect( mypins );
            break;
        }
        case 5:
        {
            DCVSelectMode( SELECT_SERIAL );
            while( DCVSelectNextPins( mypins ))
            {
                //init triggerPin (needed for some test with undefined transients)
                VI.Connect( mypins, VI_TO_DUT, VI_MODE_REMOTE );
                VI.ConnectDZ( mypins, VI_MODE_REMOTE );
                VI.Gate(mypins, VI_GATE_ON);
                FILE *fp;
                fp=fopen("Noise_test_Log.csv","w");

                const int capture_count = 32768;//32768; //4096;
                VI.SetTimeout(10);
                VI.SetSamplesAverageCount(mypins, capture_count);
                VI.SetMeasureSamples(mypins, 1);
                VI.SetMeasureDelay(mypins, 0.001);

                DCVSelectMode( SELECT_SERIAL );
                DCVSelectFirstPins( mypins );

                VI.SetMeasureIRange( mypins, XMLPARAM_rangeValue );

                VI.SetAccuracy(mypins, VI_ACCURACY_LOW ); //selects DPS


                //Set Firmware in capture mode so it stores each measurement instead of averaging
                VI_DIAGS().RegWrite(
                        mypins,
                        DPS_MEASURE_CONFIG,
                        DPS_MEASURE_CONFIG_STORE_ALL | DPS_MEASURE_CONFIG_STORE_ALL_WE);

                TIME.Wait( 0.2 ); //stable wait, but could be optimized

                for( int measCount = 0; measCount < 8; ++measCount ) //count is 8, because this gives about 1.3Seconds of data at 200KS/s = 13-periods of 10hz
                {
                    VI_DIAGS().RegWrite(mypins,DPS_MEASURE_CONFIG,DPS_MEASURE_CONFIG_SAMPLE_PERIOD_WE |  0x0 );
                    VI_DIAGS().RegWrite(mypins,DPS_ADC_CONFIG,DPS_ADC_CONFIG_OS_WE |  0x0 );
                    VI_DIAGS().RegWrite(mypins,DPS_SETTLING_DELAY,DPS_SETTLING_DELAY_DELAY_WE |  0x0 );
                    VI.ClearMeasurements(mypins);
                    VI.StartMeasure(mypins, VI_MEASURE_I, VI_MEASURE_SAMPLES);
                    TIME.Wait( 0.0005 );
                    VI.Wait(mypins);

                    IntM2D raw_results;
                    VI_DIAGS().RegWrite(mypins, DDR_CAPTURE_POINTER, 0x0, true);
                    raw_results = VI_DIAGS().HydrantRead(mypins, CAPTURE_MEMORY_DATA, capture_count);

                    utl_IPinML ipins = UTL_GetInternalPinML(mypins);
                    for(utl_IPinMLIter pinIter = ipins.Begin(); !pinIter.End(); ++pinIter)
                    {
                        const int slotnr = (*pinIter).GetBoardSlot();
                        const int channr = (*pinIter).GetBoardChannel();

                        Cosmos::ArrayOfDouble correction_values(7);
                        /*
                            CAL_RANGE_DPS_MI_RANGE_5_uA       = 0,
                            CAL_RANGE_DPS_MI_RANGE_25_uA      = 1,
                            CAL_RANGE_DPS_MI_RANGE_250_uA     = 2,
                            CAL_RANGE_DPS_MI_RANGE_2500_uA    = 3,
                            CAL_RANGE_DPS_MI_RANGE_25_mA      = 4,
                            CAL_RANGE_DPS_MI_RANGE_500_mA     = 5,
                            CAL_RANGE_DPS_MI_RANGE_1000_mA    = 6, 
                         */
                        int mi_range_index = 0;
                        if( XMLPARAM_rangeValue < 6e-6 )
                        {
                            VIS72_VI_CAL_SUPPORT::AccessCalValues(
                                            slotnr, 
                                            channr, 
                                            VIS72::CAL::CAL_STRUCT_DPS_MI, 
                                            VIS72::CAL::CAL_RANGE_DPS_MI_RANGE_5_uA, 
                                            correction_values,
                                            false);
                            mi_range_index = 0;
                        }
                        else if( XMLPARAM_rangeValue < 26e-6 )
                        {
                            VIS72_VI_CAL_SUPPORT::AccessCalValues(
                                            slotnr, 
                                            channr, 
                                            VIS72::CAL::CAL_STRUCT_DPS_MI, 
                                            VIS72::CAL::CAL_RANGE_DPS_MI_RANGE_25_uA, 
                                            correction_values,
                                            false);
                            mi_range_index = 1;
                        }
                        else if( XMLPARAM_rangeValue < 260e-6 )
                        {
                            VIS72_VI_CAL_SUPPORT::AccessCalValues(
                                            slotnr, 
                                            channr, 
                                            VIS72::CAL::CAL_STRUCT_DPS_MI, 
                                            VIS72::CAL::CAL_RANGE_DPS_MI_RANGE_250_uA, 
                                            correction_values,
                                            false);
                            mi_range_index = 2;
                        }
                        else if( XMLPARAM_rangeValue < 2600e-6 )
                        {
                            VIS72_VI_CAL_SUPPORT::AccessCalValues(
                                            slotnr, 
                                            channr, 
                                            VIS72::CAL::CAL_STRUCT_DPS_MI, 
                                            VIS72::CAL::CAL_RANGE_DPS_MI_RANGE_2500_uA, 
                                            correction_values,
                                            false);
                            mi_range_index = 3;
                        }
                        else if( XMLPARAM_rangeValue < 26e-3 )
                        {
                            VIS72_VI_CAL_SUPPORT::AccessCalValues(
                                            slotnr, 
                                            channr, 
                                            VIS72::CAL::CAL_STRUCT_DPS_MI, 
                                            VIS72::CAL::CAL_RANGE_DPS_MI_RANGE_25_mA, 
                                            correction_values,
                                            false);
                            mi_range_index = 4;
                        }
                        else if( XMLPARAM_rangeValue < 600e-3 )
                        {
                            VIS72_VI_CAL_SUPPORT::AccessCalValues(
                                            slotnr, 
                                            channr, 
                                            VIS72::CAL::CAL_STRUCT_DPS_MI, 
                                            VIS72::CAL::CAL_RANGE_DPS_MI_RANGE_500_mA, 
                                            correction_values,
                                            false);
                            mi_range_index = 5;
                        }
                        else
                        {
                            VIS72_VI_CAL_SUPPORT::AccessCalValues(
                                            slotnr, 
                                            channr, 
                                            VIS72::CAL::CAL_STRUCT_DPS_MI, 
                                            VIS72::CAL::CAL_RANGE_DPS_MI_RANGE_1000_mA, 
                                            correction_values,
                                            false);
                            mi_range_index = 6;
                        }

                        for (int Sample=0; Sample<capture_count; ++Sample)
                        {
                            unsigned int adc_value = raw_results[SITE_1][0][Sample];
                            double retval;
                            double mi_range;

                            bool negative = (adc_value & 0x800000) == 0x800000;

                            adc_value &= 0x7FFFFF;

                            if(negative)
                            {
                                adc_value = 0x800000 - adc_value;
                            }

                            //convert
                            retval = (10.0 * (adc_value / (double)0x800000));            

                            if(negative)
                            {
                                retval *= -1;
                            }

                            // make the value bipolar
                            retval -= VIS72::VI::AD5560_MI_MID;

                            // adjust for mi_gain (x20 +-2.56 FSR)
                            retval /= VIS72::VI::AD5560_MI_X20_FSR;

                            switch(mi_range_index)
                            {   // reusing range_val for mi range
                                case 0: mi_range = VIS72::VI::MAX_I_MI0;  break;
                                case 1: mi_range = VIS72::VI::MAX_I_MI1;  break;
                                case 2: mi_range = VIS72::VI::MAX_I_MI2;  break;
                                case 3: mi_range = VIS72::VI::MAX_I_MI3;  break;
                                case 4: mi_range = VIS72::VI::MAX_I_MI4;  break;
                                case 5: mi_range = VIS72::VI::MAX_I_MI5;  break;
                                default: /* FALL THROUGH */
                                case 6: mi_range = VIS72::VI::MAX_I_MI6;  break;
                            }

                            retval *= (mi_range * VIS72::VI::AD5560_MI_OVERRANGE_CORR);

                            // if the first value is 0 skip the correction
                            // values will be invalid/default
                            const unsigned int boundary = static_cast<unsigned int>(static_cast<int>(correction_values[0]));
                            if(0 < boundary)
                            {
                                if(adc_value < boundary)
                                {
                                    const double c0         = correction_values[1]; // a
                                    const double c1         = correction_values[2]; // b*x
                                    const double c2         = correction_values[3]; // c*x^2
                                    const double c3         = correction_values[4]; // d*x^3

                                    retval = (c0 + (c1 * retval) + (c2 * retval * retval) + (c3 * retval * retval * retval));
                                }     
                                else
                                {
                                    const double gain       = correction_values[5];
                                    const double offset     = correction_values[6];

                                    retval = (retval * gain) + offset;
                                }
                            }
                            fprintf(fp,"%13.15f\n",retval);
                        }
                    }
                }

            fclose(fp);
            }

            VI.Gate(mypins, VI_GATE_OFF_HIZ);
            VI.Disconnect( mypins );
            break;
        }
        case 6:
        {
            DCVSelectMode( SELECT_SERIAL );
            while( DCVSelectNextPins( mypins ))
            {
                int pcl_range = XMLPARAM_diagType;
                //set the quadrant in which the test is performed
                if( 1 == pcl_range)
                {
                    VI.SetConfig(mypins, -2.5 , 0.2 );
                    VI.Connect( mypins, VI_TO_DUT, VI_MODE_REMOTE );
                    VI.ConnectDZ( mypins, VI_MODE_REMOTE );
                    VI.Gate(mypins, VI_GATE_ON);
                }
                else if( 2 == pcl_range )
                {
                    VI.SetConfig(mypins, 8.0 , -0.2 );
                    VI.Connect( mypins, VI_TO_DUT, VI_MODE_REMOTE );
                    VI.ConnectDZ( mypins, VI_MODE_REMOTE );
                    VI.Connect( mypins, VI_TO_DUT, VI_MODE_REMOTE );
                    VI.ConnectDZ( mypins, VI_MODE_REMOTE );
                    VI.Gate(mypins, VI_GATE_ON);
                }
                else if ( 3 == pcl_range )
                {
                    VI.SetConfig(mypins, 2.5 , -1.0 );
                    VI.Connect( mypins, VI_TO_DUT, VI_MODE_REMOTE );
                    VI.ConnectDZ( mypins, VI_MODE_REMOTE );
                    VI.Connect( mypins, VI_TO_DUT, VI_MODE_REMOTE );
                    VI.ConnectDZ( mypins, VI_MODE_REMOTE );
                    VI.Gate(mypins, VI_GATE_ON);
                }

                FILE *fp;
                fp=fopen("Noise_test_Log.csv","w");

                FloatM1D measAverageValueDPS        (mypins.GetNumPins());

                const int capture_count = 32768;//32768; //4096;
                VI.SetTimeout(10);
                VI.SetSamplesAverageCount(mypins, capture_count);
                VI.SetMeasureSamples(mypins, 1);
                VI.SetMeasureDelay(mypins, 0.001);

                VI.MeasureIAverage(mypins, measAverageValueDPS, 0.0);

                std::cout << "value MI " << measAverageValueDPS << std::endl;
                //Set Firmware in capture mode so it stores each measurement instead of averaging
                VI_DIAGS().RegWrite(
                        mypins,
                        PCL_MEASURE_CONFIG,
                        PCL_MEASURE_CONFIG_STORE_ALL | PCL_MEASURE_CONFIG_STORE_ALL_WE);

                TIME.Wait( 0.2 ); //stable wait, but could be optimized

                for( int measCount = 0; measCount < 8; ++measCount ) //count is 8, because this gives about 1.3Seconds of data at 200KS/s = 13-periods of 10hz
                {
                    VI_DIAGS().RegWrite(mypins,PCL_MEASURE_CONFIG,PCL_MEASURE_CONFIG_SAMPLE_PERIOD_WE |  0x0 );
                    VI_DIAGS().RegWrite(mypins,PCL_ADC_CONFIG,DPS_ADC_CONFIG_OS_WE |  0x0 );
                    VI_DIAGS().RegWrite(mypins,PCL_SETTLING_DELAY,PCL_SETTLING_DELAY_VAL_WE |  0x0 );
                    VI.ClearMeasurements(mypins);
                    VI.StartMeasure(mypins, VI_MEASURE_I, VI_MEASURE_SAMPLES);
                    TIME.Wait( 0.0005 );
                    VI.Wait(mypins);

                    IntM2D raw_results;
                    VI_DIAGS().RegWrite(mypins, DDR_CAPTURE_POINTER, 0x0, true);
                    raw_results = VI_DIAGS().HydrantRead(mypins, CAPTURE_MEMORY_DATA, capture_count);

                    utl_IPinML ipins = UTL_GetInternalPinML(mypins);
                    for(utl_IPinMLIter pinIter = ipins.Begin(); !pinIter.End(); ++pinIter)
                    {
                        const int slotnr = (*pinIter).GetBoardSlot();
                        const int channr = (*pinIter).GetBoardChannel();

                        Cosmos::ArrayOfDouble correction_values(7);
                        int mi_range_index = 0;
                        if( 1 == pcl_range )
                        {
                            VIS72_VI_CAL_SUPPORT::AccessCalValues(
                                            slotnr, 
                                            channr, 
                                            VIS72::CAL::CAL_STRUCT_PCL_MI, 
                                            VIS72::CAL::CAL_RANGE_PCL_MI_RANGE_200_mA, 
                                            correction_values,
                                            false);
                            mi_range_index = 1;
                        }
                        else if( 2 == pcl_range )
                        {
                            VIS72_VI_CAL_SUPPORT::AccessCalValues(
                                            slotnr, 
                                            channr, 
                                            VIS72::CAL::CAL_STRUCT_PCL_MI, 
                                            VIS72::CAL::CAL_RANGE_PCL_MI_RANGE_500_mA, 
                                            correction_values,
                                            false);
                            mi_range_index = 2;
                        }
                        else if( 3 == pcl_range )
                        {
                            VIS72_VI_CAL_SUPPORT::AccessCalValues(
                                            slotnr, 
                                            channr, 
                                            VIS72::CAL::CAL_STRUCT_PCL_MI, 
                                            VIS72::CAL::CAL_RANGE_PCL_MI_RANGE_1000_mA, 
                                            correction_values,
                                            false);
                            mi_range_index = 3;
                        }

                        for (int Sample=0; Sample<capture_count; ++Sample)
                        {
                            unsigned int adc_value = raw_results[SITE_1][0][Sample];
                            double retval;
                            bool negative = (adc_value & 0x800000) == 0x800000;
                            adc_value &= 0x7FFFFF;

                            if(negative)
                            {
                                adc_value = 0x800000 - adc_value;
                            }

                            // convert and scale MI
                            retval = (50.0 * (adc_value / (double)0x800000)) / 90.0;

                            if(!negative)
                            {
                                retval *= -1;
                            }

                            if(3 == mi_range_index)
                            {   // double LSB value
                                retval *= 2;
                            }
                            const double gain       = correction_values[0];
                            const double offset     = correction_values[1];

                            retval = (retval * gain) + offset;

                            fprintf(fp,"%13.15f\n",retval);
                        }
                    }
                }

                fclose(fp);
                VI.ClearMeasurements(mypins);
            }

            VI.Gate(mypins, VI_GATE_OFF_HIZ);
            VI.Disconnect( mypins );
            break;
        }
        default:
        {

        }
    }


    
    return (dlogPassed) ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}
