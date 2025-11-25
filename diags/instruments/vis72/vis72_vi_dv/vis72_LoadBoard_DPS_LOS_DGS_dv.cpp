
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
/// \file     vis72_LoadBoard_DPS_LOS_DGS_dv.cpp
/// \brief    vis72_LoadBoard_DPS_LOS_DGS_dv Verify the functionality of the DPS 
///           when an external Voltage is applied at the LOS pin (DGS).
///
///
/////////////////////////////////////////////////////////////////////////////////////

#include <iostream>
#include "vis72_LoadBoard_DPS_LOS_DGS_dv.h"
#include "Keithley_GPIBSupport.h"
#include "LoadBoardSupport.h"
#include "DMMDiag.h"

using namespace LTXC;
using namespace LTXC::DCVAPI;
using namespace LTXC::PHX_VIS72;
using namespace LTXC::PHX_VIS72::SEG1;
using namespace LTXC::PHX_VIS72::SEG1::HAWK;

/**
 * RunTask is the "meat" of the vis72 diagnostic task.  This is where measurements are made,
 * and results are datalogged.
 *
 * @return single PASS/FAIL result of the task
 */
LTXC::DCVAPI::DiagStatus vis72_LoardBoard_DPS_LOS_DGS_dv::RunTask()
{

    bool dlogPassed(true);
    bool retrieveXmlParams( true );
    int XMLPARAM_gmSetting;
    bool XMLPARAM_PositiveEnable = true;
    int collumn,row, test;
    
    UTL::PinML mypins;
    UTL::PinML myTriggerPin = UTL_VOID;
    
    int XMLPARAM_tnStart = 0;
    int XMLPARAM_tnEnd = 0;
    retrieveXmlParams &= DiagSupportAPI::GetCharParameter("TN_START",XMLPARAM_tnStart );
    retrieveXmlParams &= DiagSupportAPI::GetCharParameter("TN_END",XMLPARAM_tnEnd );
    retrieveXmlParams &= DiagSupportAPI::GetCharParameter("POSITIVE", XMLPARAM_PositiveEnable );
    
    DLOG::DLogTestTitle("LoadBoard DPS LOS DGS Verification", 0, 100 );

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

    std::cout << "be aware only the channels connected on the interconnect can be used " << std::endl;
    
    // Initialize the DMM
    Init_DMM();
    
    VIS72_DCVMETER dmm = DCVMETER_3458A;
    VIS72_DCVMETER dmmUsedDuringCalibration = DCVMETER_NONE;
    PinM dmm_diagpin;
    
    //necessary for variable STD_Log comment
    std::ostringstream cmd;
    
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
        DMMDIAG.WriteString(dmm_diagpin, "FIXEDZ ON");
    }
    else
    {
        DLOG::DLogTestMessage( 1, "No DMM is present, Test can not be executed without DMM" );
        dlogPassed = false;
        /* quit test immediately */
        return DCVAPI::DIAGSTATUS_FAIL;
    }
                    
    Keithley_GPIBSupport().initKeithley2400();
    //the current is limited to 20mA for protecting the analog switch on the loadboard
    Keithley_GPIBSupport().setModeForceVoltage( KEITHLEY_2_V, 0.02, false );
    Keithley_GPIBSupport().setVoltage( 0.0 );
    Keithley_GPIBSupport().setOutputOn();
    
    LoadBoardSupport().init_VIS72_TESTDIB();
    
    ////////////////////////INITIALIZE TRIGGERPIN /////////////////////////////////////
    DCVSelectMode( SELECT_SERIAL );
    
    while( DCVSelectNextPins(mypins) )
    {
        int chan = (*UTL_GetInternalPinML(mypins).Begin()).GetBoardChannel();
        chan = chan % 16; 

        //connects the external PSU to the Los-MI. 
        //be aware do not connect the load because this shorts the external PSU.
        LoadBoardSupport().connect_EX_DPS_to_LOS_MI( true ); 
        LoadBoardSupport().connect_MI_Load( static_cast<VIS72_TESTDIB_Channel_Select_MI>(0x1 << chan ), VIS72_TESTDIB_MI_R_None, VIS72_TESTDIB_MI_C_None, true );
        LoadBoardSupport().connect_DMM_to_MI( VIS72_TESTDIB_MI_R_None, VIS72_TESTDIB_DMM_MI_DCVoltage_Meas );
        
        VI.Connect( mypins, VI_TO_DUT, VI_MODE_REMOTE );
        VI.ConnectDZ( mypins, VI_MODE_REMOTE );
        VI.Gate(mypins, VI_GATE_ON);
        VI.ForceV( mypins, 3.0, 20.0 ); //force 3.0 volt
        
        double dmm_result;
        double exp_result = 3.0;
        FloatM1D measAverageValueForceV( mypins.GetNumPins(), 0.0 );
        int testIdDmm;
        int testIdPVM = 1000; //offset 1000
        int testIdDPSMV = 2000; //offset 2000
        
        //set the measure-range to the max voltage which we expect.
        VI.SetMeasureVRange( mypins, 3.0 );
        
        double currentStepKeithley;
        if( XMLPARAM_PositiveEnable )
        {
            currentStepKeithley = 0.1;
        }
        else
        {
            currentStepKeithley = -0.1; 
        }
                    
        for( int stepCount = 0; stepCount < 20; stepCount++ )
        {
            //////////////////////////////////////////////////////////////////////
            //                   DMM MV measurement                             //
            //////////////////////////////////////////////////////////////////////
            //voltage is increasing because DMM measures between GND and HIS
            double vExpected = 3.0 + ( stepCount * currentStepKeithley );

            cmd << "";
            // Measure current with DMM
            DMM().make_meter_measurement(dmm_result, exp_result);
            measAverageValueForceV = dmm_result;
            
            cmd << "DMM measurement 20V-range ";

            /* log multiPins results */
            dlogPassed &= logMultiPinsResult(
                    mypins,
                    testIdDmm + stepCount,
                    measAverageValueForceV,
                    vExpected, 
                    ( 5e-3  ), //5mV offset
                    DLOG::DLOG_SCALE_AUTO,
                    DLOG::DLOG_UNIT_VOLT,
                    cmd );
            
            //////////////////////////////////////////////////////////////////////
            //                   PVM MV measurement                             //
            //////////////////////////////////////////////////////////////////////
            
            FloatM1D measAverageValuePVM(mypins.GetNumPins());
            VI.SetAccuracy(mypins, VI_ACCURACY_HIGH);
            VI.SetSamplesAverageCount(mypins, 1024 );
            VI.StartMeasure(mypins, VI_MEASURE_V, VI_MEASURE_SAMPLES);
            VI.Wait(mypins);
            VI.ReadMeasureAverage(mypins, measAverageValuePVM, exp_result );
            VI.ClearMeasurements(mypins);

            cmd << "Vmeasure vForce with PVM, Range ";

            /* log multiPins results */
            dlogPassed &= logMultiPinsResult(
                    mypins,
                    testIdPVM + stepCount,
                    measAverageValuePVM,
                    exp_result,
                    5e-3 ,
                    DLOG::DLOG_SCALE_AUTO,
                    DLOG::DLOG_UNIT_VOLT,
                    cmd );

            //////////////////////////////////////////////////////////////////////
            //                  DPS MV measurement                              //
            //////////////////////////////////////////////////////////////////////
            FloatM1D measAverageValueDPS( mypins.GetNumPins(), 0.0 );
            VI.SetAccuracy(mypins, VI_ACCURACY_LOW);
            VI.SetSamplesAverageCount(mypins, 64 );
            VI.StartMeasure(mypins, VI_MEASURE_V, VI_MEASURE_SAMPLES);
            VI.Wait(mypins);

            VI.ReadMeasureAverage(mypins, measAverageValueDPS, exp_result );

            /* normalize the measured values */
            cmd << "Vmeasure vForce with DPS ADC, Range ";

            //log multiPins result
            dlogPassed &= logMultiPinsResult(
                    mypins,
                    testIdDPSMV + stepCount,
                    measAverageValueDPS,
                    exp_result,
                    5e-3 , //accuracy of DPS-FV, also accuracy of the keithley affect this parameter
                    DLOG::DLOG_SCALE_AUTO,
                    DLOG::DLOG_UNIT_VOLT,
                    cmd );

            VI.ClearMeasurements(mypins);

            //steps of 100mV
            Keithley_GPIBSupport().setVoltage( stepCount * currentStepKeithley ); 
        }
    }
    
    Keithley_GPIBSupport().setOutputOff();

    return (dlogPassed) ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}
