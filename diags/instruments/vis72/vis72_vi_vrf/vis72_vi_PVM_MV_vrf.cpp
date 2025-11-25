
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
/// \file     vis72_vi_PVM_MV_vrf.cpp
/// \brief
///
///
/////////////////////////////////////////////////////////////////////////////////////

#include <iostream>
#include "vis72_vi_PVM_MV_vrf.h"
#include "include/dev/DcvApiPmu.h"
#include "DMMDiag.h"

using namespace LTXC;
using namespace LTXC::DCVAPI;
using namespace LTXC::DCVAPI::DLOG;
using namespace LTXC::PHX_VIS72::SEG1;
using namespace LTXC::PHX_VIS72::SEG1::HAWK;

/**
 * RunTask is the "meat" of the vis72 diagnostic task.  This is where measurements are made,
 * and results are datalogged.
 *
 * @return single PASS/FAIL result of the task
 */
LTXC::DCVAPI::DiagStatus vis72_vi_PVM_MV_vrf::RunTask()
{
    /* Variable, which is return value for RunTask, default true, false when test failed */
    bool dlogPassed(true);
    bool retrieveXmlParams( true );
    
    const int testIdNull = 32;
    UTL::PinML mypins = UTL_VOID;
    
    retrieveXmlParams &= DiagSupportAPI::GetCharParameter("TN_START",XMLPARAM_tnStart );
    retrieveXmlParams &= DiagSupportAPI::GetCharParameter("TN_END",XMLPARAM_tnEnd );
    retrieveXmlParams &= DiagSupportAPI::GetCharParameter("NR_STEPS",XMLPARAM_nrSteps );
    retrieveXmlParams &= DiagSupportAPI::GetCharParameter("GUARD_BAND",XMLPARAM_guardBand );
    retrieveXmlParams &= DiagSupportAPI::GetCharParameter("DIAG_TYPE",XMLPARAM_diagType );
    retrieveXmlParams &= DiagSupportAPI::GetCharParameter("MAX_NR_STEPS",XMLPARAM_maxNrSteps );

    DLOG::DLogTestTitle("PVM MV Vrf", XMLPARAM_tnStart, XMLPARAM_tnEnd );
    
    DCVSelectMode( SELECT_PARALLEL );
    DCVSelectFirstPins( mypins );

    if( false == retrieveXmlParams )
    {
        DLOG::DLogFailMessage( (*mypins.Begin()).GetSlotNumber()[ SITE_1 ], 0, 0, "Error while retrieving parameters from XML", "");
        return DCVAPI::DIAGSTATUS_FAIL;
    }
            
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
    
    // Initialize the DMM
    Init_DMM();
    
    /* calculate testIdstepsize for this run */
    /* the testIdstepsize is a multiplier in the function which calculates the
     * testId's.
     */
    testIdStepSize = ( XMLPARAM_maxNrSteps - 1 ) / ( XMLPARAM_nrSteps - 1 );
    stepNull = testIdNull / testIdStepSize;
    
    // Run Part 1, using the THCTL as source (-2.5V~16V)
    dlogPassed &= RunPart1();
    // Run Part 2, using the AD5560 as source (16V~20V)
    dlogPassed &= RunPart2();
    
    return (dlogPassed) ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}

LTXC::DCVAPI::DiagStatus vis72_vi_PVM_MV_vrf::RunPart1()
{
    PinML pins;
    utl_IPinMLIter it_pins;
    VIS72_DCVMETER dmm = DCVMETER_3458A;
    VIS72_DCVMETER dmmUsedDuringCalibration = DCVMETER_3458A;
    VIS72_DCVMETER dmmUsedForLogging = DCVMETER_3458A;
    PinM dmm_diagpin;

    /* Variable, which is return value for RunTask, default true, false when test failed */
    bool dlogPassed(true);

    /* Vector is filled with the ranges (which are according spec )
     * also the samplesize of the dps/pvm is filled in, but these
     * values are dummy values and should be determined during tests*/
    std::vector<VIS72_RANGES> PVMRanges;
    getPVMRangesandAveraging( PVMRanges );

    //necessary for variable STD_Log comment
    std::ostringstream cmd;

    /*check if a dmm is present, and if so, which one */
    dmm = getDMMAvailable();
    dmmUsedForLogging = dmm;

    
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
    }
    else
    {
        DLOG::DLogTestMessage( 1, "No DMM is present, Test can not be executed without DMM" );
        dlogPassed = false;
        /* quit test immediately */
        return DCVAPI::DIAGSTATUS_FAIL;
    }

    // intern to extern
    const int calRelays =
        VIS72::VI::REL_CON_BHF_SHF |
        VIS72::VI::REL_CON_BHS_SHS |
        VIS72::VI::REL_CON_BLF_SLF |
        VIS72::VI::REL_CON_BLS_SLS |
        VIS72::VI::REL_CON_BHG_SHG |
        VIS72::VI::REL_CON_CAL_FRC |
        VIS72::VI::REL_CON_CAL_SNS |
        VIS72::VI::REL_CON_GRP1_SNS |
        VIS72::VI::REL_CON_GRP2_SNS |
        VIS72::VI::REL_CON_GRP3_SNS |
        VIS72::VI::REL_CON_RES_HIZ;

    DcvPmu* gpmu = new DcvPmu();
    

    DCVSelectMode( SELECT_PER_PVM_PER_BOARD );
    while(DCVSelectNextPins(pins))
    {
        int channel_slot, /*calseg,*/ gpmu_slot;
        dmmUsedDuringCalibration = GetDmmUsedCal( pins );
        
        /* put a message on the screen when the user uses a DMM with a lower accuracy then
         * the DMM which is used during calibration of the PVM.
         */
        if( ( DCVMETER_34401A1 == dmm )   &&  ( DCVMETER_3458A == dmmUsedDuringCalibration ) )
        {
            std::ostringstream slottxt;
            slottxt << "Slot " << GetSlotNumber(pins[0]) << ":";
            DLOG::DLogTestMessage( 1, slottxt.str().c_str());
            DLOG::DLogTestMessage( 1, "Instrument is calibrated with a DMM3458A which has a higher accuracy than the DMM34401A." );
            DLOG::DLogTestMessage( 1, "The DMM34401A is connected now, the DMM34401A limits are used for the PVM verification." );
            dmmUsedForLogging = DCVMETER_34401A1;
        }
        
        /* put a message on the screen when the user uses a DMM with a lower accuracy then
         * the DMM which is used during calibration of the PVM.
         */
        if( ( DCVMETER_3458A == dmm )   &&  ( DCVMETER_34401A1 == dmmUsedDuringCalibration ) )
        {
            std::ostringstream slottxt;
            slottxt << "Slot " << GetSlotNumber(pins[0]) << ":";
            DLOG::DLogTestMessage( 1, slottxt.str().c_str());
            DLOG::DLogTestMessage( 1, "Instrument is calibrated with a DMM34401A which has a lower accuracy than the DMM3458A." );
            DLOG::DLogTestMessage( 1, "The DMM3458A is connected now but the DMM34401A limits are used for the PVM verification." );
            dmmUsedForLogging = DCVMETER_34401A1;
        }
        
        FloatM2D pvm_meas(pins.GetNumPins(), 1, 0);

        // select PVM mode
        VI.SetAccuracy(pins, VI_ACCURACY_HIGH);
        VI.SetMeasureVRange(pins, 6.0);
        VI.SetSamplesAverageCount(pins, 64 );

        DMM().set_remote();
        DMM().SetInputResistance( 10.0E+09 );

        //1.    For each hawk-cal-segment
        it_pins = UTL_GetInternalPinML(pins).Begin();
        channel_slot = (*it_pins).GetBoardSlot();
        //calseg = int((*it_pins).GetBoardChannel() / 24);
        gpmu_slot = getTHCtlForSlot(channel_slot);

        DMM().ConnectDVMVoltage(channel_slot);
        DMM().set_meter_config(DcvMeter::DCVM_VOLTS_DC, DcvMeter::DCVM_10_V, DcvMeter::DCVM_NULL_RATE, 1e-5);
        DMMDIAG.WriteString(dmm_diagpin, "FIXEDZ ON");

        // init the THCTL pmu
        gpmu->init(gpmu_slot);

        // Force 20 mA
        gpmu->force(gpmu_slot, 1, 0.0, 16.0, 0.2, 0.1, DcvPmu::ForceVoltage);
        // Close K11
        gpmu->close_relay_cal_bus(gpmu_slot, 1);
        // Open K47, K5 that are closed under close_relay_cal_bus()
        UTL_SYSTEMDIAG::SetRelay(gpmu_slot, "O_MLF_BLF_N", false); // K47
        UTL_SYSTEMDIAG::SetRelay(gpmu_slot, "O_MHF_BHF_N", false); // K5

        UTL_SYSTEMDIAG::SetRelay(gpmu_slot, "R_VLF_GND", false); // K15
        UTL_SYSTEMDIAG::SetRelay(gpmu_slot, "R_VLF_BLF", false); // K14
        UTL_SYSTEMDIAG::SetRelay(gpmu_slot, "O_VLS_BLS_N", true); // K48
        UTL_SYSTEMDIAG::SetRelay(gpmu_slot, "VHS_BHS_N", true); //K9
        UTL_SYSTEMDIAG::SetRelay(gpmu_slot, "VHF_BHF", true); //K11
        UTL_SYSTEMDIAG::SetRelay(gpmu_slot, "O_BHF_DHF_N", false); // K42
        UTL_SYSTEMDIAG::SetRelay(gpmu_slot, "O_BLF_DLF_N", false); // K43
        UTL_SYSTEMDIAG::SetRelay(gpmu_slot, "R_BLF_DLF", false); // K2
        UTL_SYSTEMDIAG::SetRelay(gpmu_slot, "R_BHF_DHF", false); // K3
        UTL_SYSTEMDIAG::SetRelay(gpmu_slot, "O_BLS_DLF_N", true); // K44
        UTL_SYSTEMDIAG::SetRelay(gpmu_slot, "O_BHS_DHF_N", true); // K41

        SetCalibrationRelay(
                pins,
                (VIS72::VI::VIS72_CALIBRATION_RELAYS)
                (
                    VIS72::VI::REL_CON_BHF_SHF |
                    VIS72::VI::REL_CON_BHS_SHS |
                    VIS72::VI::REL_CON_BLS_SLS |
                    VIS72::VI::REL_CON_BHG_SHG
                ),
                true );

        TIME.Wait(0.001); // 1 milli seconds

        SetCalibrationRelay(
                pins,
                (VIS72::VI::VIS72_CALIBRATION_RELAYS)
                (
                    VIS72::VI::REL_CON_CAL_FRC |
                    VIS72::VI::REL_CON_CAL_SNS |
                    VIS72::VI::REL_CON_GRP1_SNS |
                    VIS72::VI::REL_CON_GRP2_SNS |
                    VIS72::VI::REL_CON_GRP3_SNS |
                    VIS72::VI::REL_CON_RES_HIZ
                ),
                true );

        TIME.Wait(0.1); // 1 milli seconds

        // Activate DAC value for the force
        gpmu->gate_on(gpmu_slot, 1);
        TIME.Wait(0.1); // 100 milli seconds

        /* calculate the default offset, which is valid for each measurement (PVM, DPS(ADC) or DMM) */
        /* each PVM-range the default is incremented with 1000 to be able to distinguish the different ranges
         * in the logs. therefore each pinselection the default is calculated again so it starts with the
         * default which belongs by the first range */
        int testIdDefault = calculateDefaultTestIdOffset( dmmUsedForLogging, XMLPARAM_diagType);

        for( std::vector<VIS72_RANGES>::iterator it = PVMRanges.begin(); it != PVMRanges.end(); ++it, testIdDefault += 1000)
        {
            double voltageStepNeg = ( 0 - (*it).VOLTAGE_LOW ) / ( stepNull );
            double voltageStepPos = ( 0 + (*it).VOLTAGE_HIGH ) / ( XMLPARAM_nrSteps - stepNull - 1);


            int lastStep = XMLPARAM_nrSteps;
            if(10.0 < (*it).VOLTAGE_HIGH)
            {
                lastStep = int(16.0/voltageStepPos) + 1;
                lastStep += stepNull;
            }

            double dmm_result;
            double exp_result;
            bool dmm_100V = false;

            VI.SetMeasureVRange(pins, (*it).VOLTAGE_HIGH);
            TIME.Wait(0.1); //stable wait, but could be optimized

            // measure all the points
            for(int step = 0; step < lastStep; ++step )
            {
                if(step < stepNull)
                {
                    exp_result = (step * voltageStepNeg) + (*it).VOLTAGE_LOW;
                }
                else
                {
                    exp_result = (step - stepNull) * voltageStepPos;
                }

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

                gpmu->force(gpmu_slot, 1, exp_result, 16.0, 0.2, 0.1, DcvPmu::ForceVoltage);

                // Settle
                TIME.Wait(0.05); //stable wait, but could be optimized

                // Measure current with DMM
                DMM().make_meter_measurement(dmm_result, exp_result);
                
                // PVM
                VI.StartMeasure(pins, VI_MEASURE_V, VI_MEASURE_SAMPLES);
                // wait for measurement done
                VI.Wait(pins);
                
                VI.ReadMeasureSamples(pins, pvm_meas, exp_result);

                int pinindex = 0;
                utl_IPinML ipins = UTL_GetInternalPinML(pins);
                utl_IPinMLIter pinIter = ipins.Begin();
                for(RWFloatS2DIter i2 = pvm_meas[SITE_1].Begin(); !i2.End(); ++i2, ++pinindex, ++pinIter)
                {
                    const int slotnr = (*pinIter).GetBoardSlot();
                    const int channr = (*pinIter).GetBoardChannel();
                    double accuracyLimit;

                    int testId = calculateTestIdDmm( dmm, testIdDefault, testIdStepSize, step );
                    accuracyLimit = 0.2; //FV side still needs to pass on a partial calibrated system.  calculateAccuracyLimitDps();

                    cmd.str("");
                    cmd << "Vmeasure vForce with DMM, Range " << (*it).VOLTAGE_HIGH << "V";

                    dlogPassed &= DLOG::DLog(
                            testId,
                            slotnr,
                            channr,
                            dmm_result,
                            exp_result,
                            exp_result - ( accuracyLimit * XMLPARAM_guardBand ),
                            exp_result + ( accuracyLimit * XMLPARAM_guardBand ),
                            DLOG::DLOG_SCALE_NONE,
                            DLOG::DLOG_UNIT_VOLT,
                            cmd.str().c_str());

                    testId = calculateTestIdPvm( testIdDefault, testIdStepSize, step );

                    double pvmmeas_norm = ((*i2)[0] - dmm_result) + exp_result;
                    accuracyLimit =  calculateAccuracyLimitPvm( dmm, *it,  exp_result );

                    cmd.str("");
                    cmd << "Vmeasure vForce with PVM, Range " << (*it).VOLTAGE_HIGH << "V";

                    dlogPassed &= DLOG::DLog(
                            testId,
                            slotnr,
                            channr,
                            pvmmeas_norm,
                            exp_result,
                            exp_result - ( accuracyLimit * XMLPARAM_guardBand ),
                            exp_result + ( accuracyLimit * XMLPARAM_guardBand ),
                            DLOG::DLOG_SCALE_NONE,
                            DLOG::DLOG_UNIT_VOLT,
                            cmd.str().c_str());
                }

                //clear measurements after logging
                VI.ClearMeasurements(pins);
            }
        }

        VI.Disconnect(pins);

        gpmu->gate_off(gpmu_slot, 1);
        TIME.Wait(0.001); // 1 milli seconds

        UTL_SYSTEMDIAG::SetRelay(gpmu_slot, "R_VLF_GND", false); // K15
        UTL_SYSTEMDIAG::SetRelay(gpmu_slot, "R_VLF_BLF", false); // K14
        UTL_SYSTEMDIAG::SetRelay(gpmu_slot, "O_VLS_BLS_N", false); // K48
        UTL_SYSTEMDIAG::SetRelay(gpmu_slot, "VHS_BHS_N", false); //K9
        UTL_SYSTEMDIAG::SetRelay(gpmu_slot, "VHF_BHF", false); //K11
        UTL_SYSTEMDIAG::SetRelay(gpmu_slot, "O_BHF_DHF_N", false); // K42
        UTL_SYSTEMDIAG::SetRelay(gpmu_slot, "O_BLF_DLF_N", false); // K43
        UTL_SYSTEMDIAG::SetRelay(gpmu_slot, "O_BLS_DLF_N", false); // K41
        UTL_SYSTEMDIAG::SetRelay(gpmu_slot, "O_BHS_DHF_N", false); // K44

        // Open K11
        gpmu->open_relay_cal_bus(gpmu_slot, 1);

        // reinit the gpmu to get it in a default save state
        gpmu->init(gpmu_slot);
    
        TIME.Wait(0.001); // 1 milli seconds
        DMM().DisconnectDVM(channel_slot);

        // disconnect the calsegment
        SetCalibrationRelay( pins, (VIS72::VI::VIS72_CALIBRATION_RELAYS) ( calRelays ), false );
    }
    
    delete gpmu;

    DMMDIAG.SetMeasureRate(dmm_diagpin, DMM_RATE_FAST);
    DMMDIAG.WriteString(dmm_diagpin, "FIXEDZ OFF");

    return (dlogPassed) ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}

LTXC::DCVAPI::DiagStatus vis72_vi_PVM_MV_vrf::RunPart2()
{
    /* Variable, which is return value for RunTask, default true, false when test failed */
    bool dlogPassed(true);

    /* Vector is filled with the ranges (which are according spec )
     * also the samplesize of the dps/pvm is filled in, but these
     * values are dummy values and should be determined during tests*/
    std::vector<VIS72_RANGES> PVMRanges;
    getPVMRangesandAveraging( PVMRanges );

    /* declare and ( initialize ) variables for this test */
    UTL::PinML pins = UTL_VOID;
    VIS72_DCVMETER dmm = DCVMETER_3458A;
    VIS72_DCVMETER dmmUsedDuringCalibration = DCVMETER_3458A;
    VIS72_DCVMETER dmmUsedForLogging = DCVMETER_3458A;

    UTL::PinML calSegmentPins;
    UTL::PinML myForcePin;
    UTL::PinML myOldForcePin = UTL_VOID;

    //necessary for variable STD_Log comment
    std::ostringstream cmd;
    
    /*check if a dmm is present, and if so, which one */
    dmm = getDMMAvailable();
    dmmUsedForLogging = dmm;

     /* test can only be performed when a DMM is connected */
    if( ( DCVMETER_NONE != dmm ) )
    {
        /*
        function below isn't probably necessary but is proof that meter is present in
         simulation and that function-calls can be made. There is seen a problem with the function
        call to DMM().set_meter_config( ... ). This call should work but it didn't
        todo remove DMM().SetInputResistance( 100.0 ) function????
         */
        DMM().set_remote();
        DMM().SetInputResistance( 10.0E+09 );

        DMM().set_meter_config(
                DcvMeter::DCVM_VOLTS_DC,
                DcvMeter::DCVM_100_V,
                DcvMeter::DCVM_NULL_RATE,
                1e-4 );
    }
    else
    {
        DLOG::DLogTestMessage( 1, "No DMM is present, Test can not be executed without DMM" );
        dlogPassed = false;
        /* quit test immediately */
        return DCVAPI::DIAGSTATUS_FAIL;
    }

    DCVSelectMode( SELECT_PARALLEL );
    DCVSelectFirstPins( pins );

    /*first select per PVM per board, means that every
     * iteration we select channel 0,8,16..64 of only 1 board */
    DCVSelectMode( SELECT_PER_CALSEGMENT );

    /* we can measure all PVM's at once and so we don't have to iterate trough all the channels*/
    DCVSelectFirstPins( calSegmentPins );

    /*first select per PVM per board, means that every
     * iteration we select channel 0,8,16..64 of only 1 board */
    DCVSelectMode( SELECT_PER_PVM_PER_BOARD );

    /* we can measure all PVM's at once and so we don't have to iterate trough all the channels*/
    //DCVSelectFirstPins( pins );
    while(DCVSelectNextPins( pins ))
    {
        dmmUsedDuringCalibration = GetDmmUsedCal( pins );
        
        if( ( DCVMETER_34401A1 == dmm )   &&  ( DCVMETER_3458A == dmmUsedDuringCalibration ) )
        {
            dmmUsedForLogging = DCVMETER_34401A1;
        }
        
        /* put a message on the screen when the user uses a DMM with a lower accuracy then
         * the DMM which is used during calibration of the PVM.
         */
        if( ( DCVMETER_3458A == dmm )   &&  ( DCVMETER_34401A1 == dmmUsedDuringCalibration ) )
        {
            dmmUsedForLogging = DCVMETER_34401A1;
        }
        
        myForcePin = calSegmentPins * pins; // intersection of 2 PinMLs
        connectBoardCalRelays( UTL_VOID, myForcePin, SELECT_SERIAL );

        /* disconnect the PVM bypass for the forcePin, because the connectBoardCalRelays function is
         * connecting this relay */
        int boardRelays = (VIS72::VI::REL_PVM_BYPASS);
        SetBoardRelay( myForcePin, (VIS72::VI::VIS72_BOARD_RELAYS)( boardRelays ), false );

        /* now connect the forcePin to all the PVM_inputs by means of the cal and boardrelays
         also connect the REL_CON_RES_HIZ so the force_side of the DPS is connected to the senses of the PVM's */
        int calRelays  =  ( VIS72::VI::REL_CON_GRP1_SNS | VIS72::VI::REL_CON_GRP2_SNS | VIS72::VI::REL_CON_GRP3_SNS );
        calRelays |= ( VIS72::VI::REL_CON_RES_HIZ );

        FloatM2D pvm_meas(pins.GetNumPins(), 1, 0);

        SetCalibrationRelay( pins, (VIS72::VI::VIS72_CALIBRATION_RELAYS) ( calRelays ), true );

        VI.Connect( myForcePin, VI_TO_DUT, VI_MODE_LOCAL );
        VI.ConnectDZ(myForcePin, VI_MODE_LOCAL);
        VI.Gate(myForcePin, VI_GATE_ON);

        DMM().set_meter_config(
                    DcvMeter::DCVM_VOLTS_DC,
                    DcvMeter::DCVM_100_V,
                    DcvMeter::DCVM_NULL_RATE,
                    1e-4 );

        /* calculate the default offset, which is valid for each measurement (PVM, DPS(ADC) or DMM) */
        /* each PVM-range the default is incremented with 1000 to be able to distinguish the different ranges
         * in the logs. therefore each pinselection the default is calculated again so it starts with the
         * default which belongs by the first range */
        int testIdDefault = calculateDefaultTestIdOffset( dmmUsedForLogging, XMLPARAM_diagType);

        for( std::vector<VIS72_RANGES>::iterator it = PVMRanges.begin(); it != PVMRanges.end(); ++it, testIdDefault += 1000)
        {
            if(10.0 > (*it).VOLTAGE_HIGH)
            { // skip the 6V range
                continue;
            }

            double voltageStepPos = ( 0 + (*it).VOLTAGE_HIGH ) / ( XMLPARAM_nrSteps - stepNull - 1);
            const int firstStep = int(16.0/voltageStepPos) + 1 + stepNull;
            const int numsteps = XMLPARAM_nrSteps - firstStep;

            double dmm_result;
            double exp_result;

            // PVM MV
            VI.SetAccuracy(pins, VI_ACCURACY_HIGH);

            // set the range of the PVM
            VI.SetMeasureVRange( pins,(*it).VOLTAGE_HIGH );
            VI.SetSamplesAverageCount(pins, 64 );

            for( int step = 0; step < numsteps ; ++step )
            {
                exp_result = 0 + (voltageStepPos * (step + firstStep - stepNull));

                VI.Force(myForcePin, VI_FORCE_V, exp_result, 20, 0.025, -0.025 );
                TIME.Wait( 0.05 ); //stable wait, but could be optimized

                VI.StartMeasure(pins, VI_MEASURE_V, VI_MEASURE_SAMPLES);
                DMM().make_meter_measurement( dmm_result, exp_result );
                
                VI.Wait(pins);
                VI.ReadMeasureSamples(pins, pvm_meas, exp_result);
            
                int pinindex = 0;
                utl_IPinML ipins = UTL_GetInternalPinML(pins);
                utl_IPinMLIter pinIter = ipins.Begin();
                for(RWFloatS2DIter i2 = pvm_meas[SITE_1].Begin(); !i2.End(); ++i2, ++pinindex, ++pinIter)
                {
                    const int slotnr = (*pinIter).GetBoardSlot();
                    const int channr = (*pinIter).GetBoardChannel();
                    double accuracyLimit;

                    int testId = calculateTestIdDmm( dmm, testIdDefault, testIdStepSize, (step+firstStep) );
                    accuracyLimit = 0.2; //FV side still needs to pass on a partial calibrated system.  calculateAccuracyLimitDps();

                    cmd.str("");
                    cmd << "Vmeasure vForce with DMM, Range " << (*it).VOLTAGE_HIGH << "V";

                    dlogPassed &= DLOG::DLog(
                            testId,
                            slotnr,
                            channr,
                            dmm_result,
                            exp_result,
                            exp_result - ( accuracyLimit * XMLPARAM_guardBand ),
                            exp_result + ( accuracyLimit * XMLPARAM_guardBand ),
                            DLOG::DLOG_SCALE_NONE,
                            DLOG::DLOG_UNIT_VOLT,
                            cmd.str().c_str());

                    testId = calculateTestIdPvm( testIdDefault, testIdStepSize, (step+firstStep) );

                    double pvmmeas_norm = ((*i2)[0] - dmm_result) + exp_result;
                    accuracyLimit =  calculateAccuracyLimitPvm( dmm, *it,  exp_result );

                    cmd.str("");
                    cmd << "Vmeasure vForce with PVM, Range " << (*it).VOLTAGE_HIGH << "V";

                    dlogPassed &= DLOG::DLog(
                            testId,
                            slotnr,
                            channr,
                            pvmmeas_norm,
                            exp_result,
                            exp_result - ( accuracyLimit * XMLPARAM_guardBand ),
                            exp_result + ( accuracyLimit * XMLPARAM_guardBand ),
                            DLOG::DLOG_SCALE_NONE,
                            DLOG::DLOG_UNIT_VOLT,
                            cmd.str().c_str());
                }

                //clear measurements after logging
                VI.ClearMeasurements(pins);
            }
        }

        VI.Gate(myForcePin, VI_GATE_OFF_HIZ);
        /* Disconnect the pins in the selection after measurement */

        VI.Disconnect( myForcePin );
        cleanUpBoardCalRelays( myForcePin, SELECT_PER_CALSEGMENT );
        myOldForcePin = myForcePin;
    }
    cleanUpBoardCalRelays( myOldForcePin, getDCVSelectMode() );

    return (dlogPassed) ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}
