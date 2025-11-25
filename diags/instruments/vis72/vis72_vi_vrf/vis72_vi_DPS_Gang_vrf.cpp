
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
/// \file     vis72_brd_Gang_chk.cpp
/// \brief    checks with help of the HAWK-TESTDIB if ganging is working
///           correctly by checking the amount of current and checking settling
///           times of the voltage with the TMU. This test can also be used to 
///           verify the effects of different compensation settings
///
/////////////////////////////////////////////////////////////////////////////////////
#include <iostream>
#include <fstream>
#include <string>
#include "vis72_vi_DPS_Gang_vrf.h"

using namespace LTXC;
using namespace LTXC::DCVAPI;
using namespace LTXC::PHX_VIS72::SEG1;
using namespace LTXC::PHX_VIS72::SEG1::HAWK;

/**
 * RunTask is the "meat" of the vis72 diagnostic task.  This is where measurements are made,
 * and results are datalogged.
 *
 * @return single PASS/FAIL result of the task
 */
LTXC::DCVAPI::DiagStatus vis72_vi_DPS_Gang_vrf::RunTask()
{
    UTL::PinML taskPins(UTL_GetPinMLFromPgid(DCVTaskPins().GetPgid()));

    // set MANU bit to 1 (enable) to avoid anomaly pulses when measuring voltage
    VI_DIAGS().RegWrite(taskPins, PVM_SETTLING_DELAY, PVM_SETTLING_DELAY_MANU_WE | PVM_SETTLING_DELAY_MANU);

    /* Variable, which is return value for RunTask, default true, false when test failed */
    bool dlogPassed(true);
    bool retrieveXmlParams( true );
    /* Parameters which are retrieved from the XML file */
    int     XMLPARAM_tnStart = 0;
    int     XMLPARAM_tnEnd = 0;
    int     XMLPARAM_nrSteps;
    int     XMLPARAM_maxNrSteps;
    double  XMLPARAM_AccSingle;
    double  XMLPARAM_NonSpecMult;
    UTL::PinML mypins = UTL_VOID;

    retrieveXmlParams &= DiagSupportAPI::GetCharParameter("TN_START",XMLPARAM_tnStart );
    retrieveXmlParams &= DiagSupportAPI::GetCharParameter("TN_END",XMLPARAM_tnEnd );               
    retrieveXmlParams &= DiagSupportAPI::GetCharParameter("NR_STEPS",XMLPARAM_nrSteps );           
    retrieveXmlParams &= DiagSupportAPI::GetCharParameter("MAX_NR_STEPS",XMLPARAM_maxNrSteps );    
    retrieveXmlParams &= DiagSupportAPI::GetCharParameter("ACC_SINGLE",XMLPARAM_AccSingle );    
    retrieveXmlParams &= DiagSupportAPI::GetCharParameter("NONSPEC_MULT",XMLPARAM_NonSpecMult );    

    DLOG::DLogTestTitle("DPS Gang vrf", XMLPARAM_tnStart, XMLPARAM_tnEnd );
    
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

    std::vector<VIS72_RESISTORS_IRANGES> IRanges;
    getIRangesandAveraging( IRanges );

    /* declare and ( initialize ) variables for this test */
    UTL::PinML oldpins = UTL_VOID;
    VIS72_DCVMETER dmmUsedDuringCalibration = DCVMETER_3458A;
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

    struct GANG_SETUP
    {
        int m_gangnr;
        VIS72_DCVTASK_SELECTION_MODE m_selectmode;
        int m_irangeindex;
        int m_loadselect;
        double m_imin;
        double m_imax;
        bool m_spec;
    };
    
    const int select_num = 16;
    GANG_SETUP gangsetup[select_num] = 
    {
        { 2,  SELECT_GANG_2, 4, 4,  -25.0e-3,   50.0e-3, true},
        { 2,  SELECT_GANG_2, 4, 5,  -50.0e-3,   50.0e-3, false},
        { 2,  SELECT_GANG_2, 5, 6, -200.0e-3, 1000.0e-3, true},
        { 2,  SELECT_GANG_2, 6, 6, -100.0e-3, 1000.0e-3, true},
        
        { 4,  SELECT_GANG_4, 4, 4,  -25.0e-3,   50.0e-3, true},
        { 4,  SELECT_GANG_4, 4, 5, -100.0e-3,  100.0e-3, false},
        { 4,  SELECT_GANG_4, 5, 6, -400.0e-3, 1000.0e-3, true},
        { 4,  SELECT_GANG_4, 6, 6, -400.0e-3, 1000.0e-3, true},
        
        { 8,  SELECT_GANG_8, 4, 4,  -25.0e-3,   50.0e-3, true},
        { 8,  SELECT_GANG_8, 4, 5, -200.0e-3,  200.0e-3, false},
        { 8,  SELECT_GANG_8, 5, 6, -800.0e-3, 1000.0e-3, true},
        { 8,  SELECT_GANG_8, 6, 6, -800.0e-3, 1000.0e-3, true},
        
        {16, SELECT_GANG_16, 4, 4,  -25.0e-3,   50.0e-3, true},
        {16, SELECT_GANG_16, 4, 5, -400.0e-3,  400.0e-3, false},
        {16, SELECT_GANG_16, 5, 6,-1000.0e-3, 1000.0e-3, true},
        {16, SELECT_GANG_16, 6, 6,-1000.0e-3, 1000.0e-3, true}
    };

    for(int select_index = 0; select_index < select_num; ++select_index)
    {
        DCVSelectMode( gangsetup[select_index].m_selectmode );
        int gang = gangsetup[select_index].m_gangnr;
        int irindex = gangsetup[select_index].m_irangeindex;
        int resistorIndex = gangsetup[select_index].m_loadselect;
        bool testspec = gangsetup[select_index].m_spec;
        int testIdDefault = 0;        

        while( DCVSelectNextPins(mypins) )
        {
            VI.SetConfigIndependent(mypins);
            VI.SetConfig(mypins, IRanges[irindex].VOLTAGE_HIGH, gang * IRanges[irindex].currentHigh);

            PinML slave_pins = GetSlavePins(mypins, gang, false);
            PinML combi_pins = mypins + slave_pins;

            connectBoardCalRelays( oldpins, combi_pins, SELECT_PER_CALSEGMENT, MODE_MI );

            FloatM1D resistorValueRealM1D( mypins.GetNumPins() );
            FloatM1D resistorValueIdealM1D( mypins.GetNumPins() );

            // Get the resistor values from cal and ideal
            GetResistorValues( mypins, static_cast<VIS72_RESINDEX>( resistorIndex ), VIS72_RES_CAL, resistorValueRealM1D );
            GetResistorValues( mypins, static_cast<VIS72_RESINDEX>( resistorIndex ), VIS72_RES_IDEAL, resistorValueIdealM1D );

            /* calculate current step on the fly, depending on currentRange and number of steps */
            double currentStep = ( ( gangsetup[select_index].m_imax - gangsetup[select_index].m_imin ) ) / ( XMLPARAM_nrSteps - 1);

            VI.Connect( mypins, VI_TO_DUT, VI_MODE_REMOTE );
            VI.ConnectDZ( mypins, VI_MODE_REMOTE );

            /* set the range of the PVM */
            VI.SetAccuracy( mypins, VI_ACCURACY_HIGH);
            VI.SetMeasureVRange(mypins, 6.0);
            VI.SetSamplesAverageCount(mypins, 1024 );

            /* set the range of the MI */
            VI.SetAccuracy(mypins, VI_ACCURACY_LOW);
            VI.SetSamplesAverageCount(mypins, 1024 );
            VI.SetBandwidthV(mypins, VI_COMP_MIN_OVERSHOOT, 0.0);

            // Connect the load
            connectCalResistor( mypins, static_cast<VIS72_RESINDEX>( resistorIndex ) );

            VI.SetMeasureIRange(mypins, IRanges[irindex].currentHigh * gang);
            VI.Force(mypins, VI_FORCE_V, 0.0, IRanges[irindex].VOLTAGE_HIGH, gangsetup[select_index].m_imax, gangsetup[select_index].m_imin);
            VI.Gate(mypins, VI_GATE_ON);

            for( int testIdStepCounter = 0; testIdStepCounter < XMLPARAM_nrSteps; ++testIdStepCounter )
            {
                // M1D declaration and initialization which is going to be used for PVM
                FloatM1D measAverageValueForceV(mypins.GetNumPins());
                FloatM1D MImeasM1D(mypins.GetNumPins());

                // Variables needed for normalization and logging of the measurements
                FloatM1D MItargetM1D(mypins.GetNumPins(), 0.0);
                FloatM1D MIdeltaM1D(mypins.GetNumPins(), 0.0);
                FloatM1D MIexpM1D(mypins.GetNumPins(), 0.0);
                FloatM1D MIlogM1D(mypins.GetNumPins(), 0.0);

                // calculate MIexp en FVexp which runs from -currentRange to +currentRange
                double MIexp = ( currentStep * testIdStepCounter) + gangsetup[select_index].m_imin;

                // calculate FVexp = ideal Voltage by U=I*R  (R= Rideal 0)
                double FVexp = ( resistorValueIdealM1D[ SITE_1 ][ 0 ]  *  MIexp );
                double FVForce = FVexp;

                int testid = testIdDefault + (testIdStepSize * testIdStepCounter) + (select_index * 200);

                // for simulation purpose
                measAverageValueForceV =  ( resistorValueIdealM1D[ SITE_1 ][ 0 ]  *  MIexp );

                VI.ForceV( mypins, FVForce, IRanges[irindex].VOLTAGE_HIGH );

                TIME.Wait( 0.1 ); //stable wait, but could be optimized

                VI.SetAccuracy(mypins, VI_ACCURACY_HIGH);
                VI.StartMeasure(mypins, VI_MEASURE_V, VI_MEASURE_SAMPLES);

                TIME.Wait( 0.05 ); //stable wait, but could be optimized

                VI.ReadMeasureAverage(mypins, measAverageValueForceV, measAverageValueForceV);

                // calculate the right testId
                int testIdPVM = testid;
                double accuracyLimit = calculateAccuracyLimitDps( FVexp );

                cmd.str("");
                cmd << "PVM MV VR " << IRanges[irindex].VOLTAGE_HIGH << "V - IR " << IRanges[irindex].currentHigh << "A - Gang" << gang;
                if(!testspec)
                {
                    cmd << " - Functional test";
                }
                
                // log multiPins results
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

                VI.SetAccuracy(mypins, VI_ACCURACY_LOW);
                VI.StartMeasure(mypins, VI_MEASURE_I, VI_MEASURE_SAMPLES);

                TIME.Wait( 0.05 ); //stable wait, but could be optimized

                VI.ReadMeasureAverage ( mypins , MImeasM1D, MIexp );

                int testIdMI_total  = testid + 10000;
                int testIdMI_single = testid + 20000;
                accuracyLimit = calculateAccuracyLimitsMIDps( IRanges[irindex].currentHigh, MIexp, FVexp );
                
                MIexpM1D = MIexp;
                MItargetM1D = measAverageValueForceV / resistorValueRealM1D;
                MIdeltaM1D = MItargetM1D - MIexpM1D;
                MIlogM1D = MImeasM1D - MIdeltaM1D;

                cmd.str("");
                cmd << "DPS MI (ganged) IR " << IRanges[irindex].currentHigh << "A - Gang" << gang;

                if(!testspec)
                {
                    accuracyLimit *= XMLPARAM_NonSpecMult;
                    cmd << " - Functional test";
                }                
                
                dlogPassed &= logMultiPinsResult(
                        mypins,
                        testIdMI_total,
                        MIlogM1D,
                        MIexp,
                        ( accuracyLimit * gang ),
                        DLOG::DLOG_SCALE_AUTO,
                        DLOG::DLOG_UNIT_AMP,
                        cmd );

                cmd.str("");
                cmd << "DPS MI (single) IR " << IRanges[irindex].currentHigh << "A - Gang" << gang;
                
                // % of range for logging single values
                // this is to check the spread between the master and slave channels
                accuracyLimit = XMLPARAM_AccSingle * IRanges[irindex].currentHigh;
                
                if(!testspec)
                {
                    accuracyLimit *= XMLPARAM_NonSpecMult;
                    cmd << " - Functional test";
                }

                utl_IPinML ipins = UTL_GetInternalPinML(mypins);
                int pinindex = 0;
                for( utl_IPinMLIter pinIter = ipins.Begin(); !pinIter.End(); ++pinIter, ++pinindex)
                {
                    PinM  master = mypins[pinindex];
                    PinML slaves = GetSlavePins(master, gang, false);
                    FloatM1D MImeasM1D_slaves(slaves.GetNumPins());

                    double mi_target_total  = measAverageValueForceV[SITE_1][pinindex] / resistorValueRealM1D[SITE_1][pinindex];
                    double mi_target_single = mi_target_total / gang;
                    double mi_exp_single    = MIexp / gang;
                    double mi_delta_single  = mi_target_single - mi_exp_single;
                    double mi_total         = MImeasM1D[SITE_1][pinindex];
                    double mi_master        = mi_total;

                    VI.ReadMeasureAverage (slaves , MImeasM1D_slaves, MIexp );

                    // calculate the current provided by the master alone
                    for(int slaveindex = 0; slaveindex < slaves.GetNumPins(); ++slaveindex)
                    {
                        mi_master -= MImeasM1D_slaves[SITE_1][slaveindex];                     
                    }

                    DLOG::DLog(
                        testIdMI_single,
                        (*pinIter).GetBoardSlot(), 
                        (*pinIter).GetBoardChannel(),
                        mi_master - mi_delta_single, 
                        mi_exp_single, 
                        mi_exp_single - ( accuracyLimit ), 
                        mi_exp_single + ( accuracyLimit ),
                        DLOG::DLOG_SCALE_AUTO, 
                        DLOG::DLOG_UNIT_AMP,
                        cmd.str().c_str());

                    utl_IPinML islaves = UTL_GetInternalPinML(slaves);
                    utl_IPinMLIter islavesIter = islaves.Begin();
                    for(int slaveindex = 0; slaveindex < slaves.GetNumPins(); ++slaveindex, ++islavesIter)
                    {
                        PinM slave = slaves[slaveindex];
                        double mi_slave = MImeasM1D_slaves[SITE_1][slaveindex];

                        DLOG::DLog(
                            testIdMI_single,
                            (*islavesIter).GetBoardSlot(), 
                            (*islavesIter).GetBoardChannel(),
                            mi_slave - mi_delta_single, 
                            mi_exp_single, 
                            mi_exp_single - ( accuracyLimit ), 
                            mi_exp_single + ( accuracyLimit ),
                            DLOG::DLOG_SCALE_AUTO, 
                            DLOG::DLOG_UNIT_AMP,
                            cmd.str().c_str());
                    }
                }

                VI.ClearMeasurements(mypins);
                VI.ClearMeasurements(slave_pins);
            }

            VI.ForceV(mypins, 0.0, IRanges[irindex].VOLTAGE_HIGH);
            TIME.Wait( 0.005 ); //stable wait, but could be optimized

            VI.Gate(mypins, VI_GATE_OFF_HIZ);
            // Disconnect the pins in the selection after measurement
            VI.Disconnect(mypins);

            VI.SetConfigIndependent(mypins);

            oldpins = combi_pins;
        }
    }
    
    // clean up the last settings, otherwise the next test won't run correctly
    cleanUpBoardCalRelays( oldpins, SELECT_PER_CALSEGMENT );

    return (dlogPassed) ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}

void vis72_vi_DPS_Gang_vrf::TaskCleanup(const utl_IPinML& Pins)
{
    UTL::PinML taskPins(UTL_GetPinMLFromPgid(Pins.GetPgid()));

    // set MANU bit to 0 (disable) at the end of gang verify task
    VI_DIAGS().RegWrite(taskPins, PVM_SETTLING_DELAY, PVM_SETTLING_DELAY_MANU_WE | 0);
}

