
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
/// \file     vis72_brd_PVM_ADC_Stability_chk.cpp
/// \brief    measures the stability of the PVM by doing a ramp with the THCTL with
///           small steps, and then measure the voltage with the PVM for a lot of 
///           samples and check if all the samples are close enough to each other
///
///
/////////////////////////////////////////////////////////////////////////////////////

#include <iostream>
#include "vis72_brd_PVM_ADC_Stability_chk.h"
#include "include/dev/DcvApiPmu.h"

// These header files include various API's useful for diagnostics.
#include <stdarg.h>
#include <stdexcept>
#include <math.h>
#include "DMMDiag.h"

using namespace LTXC;
using namespace LTXC::DCVAPI;
using namespace LTXC::PHX_VIS72::SEG1::HAWK;

/**
 * RunTask is the "meat" of the vis72 diagnostic task.  This is where measurements are made,
 * and results are datalogged.
 *
 * @return single PASS/FAIL result of the task
 */
LTXC::DCVAPI::DiagStatus vis72_brd_PVM_ADC_Stability_chk::RunTask()
{
    bool dlogPassed(true);
    bool retrieveXmlParams( true );
    int DPS_No,ptr,Range,Null,Auto_Null,TestCase;
    int Sample_Period;
    int SlotNo;
    IntM1D measResult;
    IntM1D measDDR2Result;
    IntM1D Single_Data;
    IntM2D Read_Data;
    double dmmVoltage;
    double PVM_Gain,PVM_Offset;
    float Vmeas,Vmaximum,Vminimum;
    double Resolution,Accuracy;
    UTL::PinML mypins = UTL_VOID;
    PinM dmm_diagpin;
    std::ostringstream Str_Value;

    /* Parameters which are retrieved from the XML file */
    int     XMLPARAM_tnStart;
    int     XMLPARAM_tnEnd;
    int     XMLPARAM_nrErrorLogs;
    double  XMLPARAM_Noise;


    retrieveXmlParams &= DiagSupportAPI::GetCharParameter("TN_START",XMLPARAM_tnStart );
    retrieveXmlParams &= DiagSupportAPI::GetCharParameter("TN_END",XMLPARAM_tnEnd );
    retrieveXmlParams &= DiagSupportAPI::GetCharParameter("TN_MAX_ERRORS",XMLPARAM_nrErrorLogs );

    DLOG::DLogTestTitle("PVM ADC Stability Checker", XMLPARAM_tnStart, XMLPARAM_tnEnd);
    double accuracyLimit;
    double specLo,specHi;
    retrieveXmlParams &= DiagSupportAPI::GetTaskLimits("TN_ACCURACY" ,  accuracyLimit, specLo, specHi, 0.005, 0.0, 0.0 );
    retrieveXmlParams &= DiagSupportAPI::GetTaskLimits("TN_NOISE_LIMIT" ,  XMLPARAM_Noise, specLo, specHi, 0.007, 0.0, 0.0 );
    if( false == retrieveXmlParams )
    {
        DCVSelectMode( SELECT_PARALLEL );
        DCVSelectFirstPins( mypins );
        DLOG::DLogFailMessage( (*UTL_GetInternalPinML(mypins).Begin()).GetBoardSlot(), 0, 0, "Error while retrieving parameters from XML", "");
        return DCVAPI::DIAGSTATUS_FAIL;
    }
    
    // Initialize the DMM
    Init_DMM();

    int testId=0;
    // Create array for the Number of Fails counter to log pro VI
    FloatM1D numberOfFailsToLog(DCVTaskPins().GetNumPins(), XMLPARAM_nrErrorLogs );

    VIS72_DCVMETER dmm;
    DMM().set_remote();
    DMM().SetInputResistance( 10.0E+09 );

    DMM().set_meter_config(
                DcvMeter::DCVM_VOLTS_DC,
                DcvMeter::DCVM_100_V,
                DcvMeter::DCVM_NULL_RATE,
                1e-4 );
    DMM().ConnectDVMVoltage(17);
    //double dmmVoltage;
    DMM().make_meter_measurement( dmmVoltage, 0);
    dmm = getDMMAvailable();

    std::cout << "DMM present:" << dmm << std::endl;


    FILE *fp;
    fp=fopen("PVM_Stability_Log.csv","w");
    fprintf(fp,"Channel,Range,Average_Count,Sample_Period(uS),Forced Voltage,DMM(V),PVM(V),Error(V)\n");

    //*********************************************************************************************************************
    //** Measure a Ramp on the PVM with the THCtl PMU
    //** Force the voltage with the PMU on the THCtl and measure the voltage with the PVM
    //*********************************************************************************************************************

    // Force 5V, with current limit = 0.1A
    double vForce      = 0.0;
    double Step_Size   = 0.1;
    double Vmax;

    const double vForceRange = 16.0;
    const double iLimit      = 0.2;
    const double iRange      = 0.1;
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

    ///////////////first determine number of slots/////////////////////////////
    DCVSelectMode( SELECT_PARALLEL_PER_BOARD );
    int number_of_slots = 0;
    
    while( DCVSelectNextPins( mypins ))
    {
        number_of_slots++;
    }
    
    ////////now fill the perBoardArray with the PinMLs/////////////////////////
    DCVSelectMode( SELECT_PARALLEL_PER_BOARD );
    DCVSelectFirstPins( mypins );
    UTL::ArrayOfPinML perBoardPins( number_of_slots );
    for( int i = 0; i < number_of_slots; i++ )
    {
        perBoardPins[ i ] = mypins;
        DCVSelectNextPins( mypins );
    }
    //now run trough all the boards sequential
    for( int i = 0; i < number_of_slots; ++i )
    {
        UTL::PinML myParallelPerBoardPins = perBoardPins[i];

        //////////////////////////////////
        //DCVSelectMode(SELECT_PARALLEL);
        //DCVSelectFirstPins(mypins);

        SlotNo = GetSlotNumber(myParallelPerBoardPins[0]);
        int gpmu_slot = getTHCtlForSlot(SlotNo);
        //int gpmu_slot = 30; //GetSlotNumber(*it_pins);

        DcvPmu *gpmu = new DcvPmu();    

        // Init the PMU used for this instrument slot.
        gpmu->init(gpmu_slot);

        gpmu->force(gpmu_slot, 1, vForce, vForceRange, iLimit,
                  iRange,  DcvPmu::ForceVoltage);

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
        //No Connection to the external DVM
        UTL_SYSTEMDIAG::SetRelay(gpmu_slot, "O_BLS_DLF_N", true); // K44
        UTL_SYSTEMDIAG::SetRelay(gpmu_slot, "O_BHS_DHF_N", true); // K41


        SetCalibrationRelay(
                myParallelPerBoardPins,
                (VIS72::VI::VIS72_CALIBRATION_RELAYS)
                (
                    VIS72::VI::REL_CON_BHF_SHF |
                    VIS72::VI::REL_CON_BHS_SHS |
                    VIS72::VI::REL_CON_BLS_SLS |
                    VIS72::VI::REL_CON_BHG_SHG
                ),
                true );

        TIME.Wait(0.001); //stable wait, but could be optimized

        SetCalibrationRelay(
                myParallelPerBoardPins,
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

        //Connect the internal 10k sense connection
    //  VI_DIAGS().RegWrite(mypins,AD5560_DPS_REG2, AD5560_DPS_REG2_SF0_WE |
    //                                                AD5560_DPS_REG2_INT10K_WE |
    //                                                AD5560_DPS_REG2_GUARD_WE | AD5560_DPS_REG2_GUARD);
        //Disconnect DGS AD5560 from GND
        VI_DIAGS().RegWrite(myParallelPerBoardPins,AD5560_DPS_REG2, AD5560_DPS_REG2_GPO_WE);
        //Disconnect other relays
        VI_DIAGS().RegWrite(myParallelPerBoardPins,SWITCH_CONTROL, SWITCH_CONTROL_CON_PVM_WE |
                                                   SWITCH_CONTROL_CAL_MOS_WE |
                                                   SWITCH_CONTROL_CBIT_WE |
                                                   SWITCH_CONTROL_BYPASS_WE);
        //Write Configuration
        //Sample Period = 12uS, Single Sample, OS=0, Only the measurement is stored
        VI_DIAGS().RegWrite(myParallelPerBoardPins,PVM_MEASURE_CONFIG,PVM_MEASURE_CONFIG_SAMPLE_PERIOD_WE | 0x0002 |
                                                          PVM_MEASURE_CONFIG_AVG_COUNT_WE | 0xC00 |
                                                          PVM_MEASURE_CONFIG_AUTO_NULL_WE | 
                                                          PVM_MEASURE_CONFIG_NULL_WE |
                                                          PVM_MEASURE_CONFIG_LOOPBACK_WE |
                                                          PVM_MEASURE_CONFIG_STORE_ALL_WE);

        //Because the Sense is connected the settling time of the PVM is bigger 32*0x16=512 samples
        //Do not automatic connecting of the HiF/HiS and DGS to the PVM because the voltage comes from the THCtl PMU
        VI_DIAGS().RegWrite(myParallelPerBoardPins,PVM_SETTLING_DELAY, PVM_SETTLING_DELAY_VAL_WE | 0x20 |
                                                       PVM_SETTLING_DELAY_MANU_WE | PVM_SETTLING_DELAY_MANU); // | 0x04000400);        //Use External switches

        // Activate DAC value for the force
        gpmu->gate_on(gpmu_slot, 1);
        TIME.Wait(0.1); //stable wait, but could be optimized

       // DCVSelectMode(SELECT_SERIAL);
        //while(DCVSelectNextPins(mypins))
        UTL::PinML mySerialPin;
        for (PinMLIter pinIter = myParallelPerBoardPins.Begin(); !pinIter.End(); ++pinIter)
        {
            mySerialPin = (*pinIter);
            FloatM1D measAverageValueForceV(mySerialPin.GetNumPins());
            for (Range=0; Range < 2; Range++)
            {
                Str_Value.str("");

                if (Range==0)
                {
                    Vmax = 6.6;
                    Resolution=(VIS72::VI::PVM_MV_RANGE_6_V_FSR/0x1000000);
                    Str_Value << "PVM Voltage Ramp 6V Range using the THCtl PMU";

                    double specLo, specHi;
                    DiagSupportAPI::GetTaskLimits("PVM_ADC_STABILITY_RANGE_6V6" ,  accuracyLimit, specLo, specHi, 0.0001, 0.0, 0.0 );

                    DMM().set_meter_config(
                        DcvMeter::DCVM_VOLTS_DC,
                        DcvMeter::DCVM_10_V,
                        DcvMeter::DCVM_NULL_RATE,
                        1e-5 );
                    DMM().SetInputResistance( 10.0E+09 );

                    dmm_diagpin = "DmmPin";

                    DMMDIAG.SetMeasureRate(dmm_diagpin, DMM_RATE_SLOW);
                }
                else
                {
                    Vmax = 16;
                    Resolution=(VIS72::VI::PVM_MV_RANGE_20_V_FSR/0x1000000);
                    Str_Value << "PVM Voltage Ramp 20V Range using the THCtl PMU";

                    double specLo, specHi;
                    DiagSupportAPI::GetTaskLimits("PVM_ADC_STABILITY_RANGE_20V" ,  accuracyLimit, specLo, specHi, 0.0005, 0.0, 0.0 );

                    DMM().set_meter_config(
                        DcvMeter::DCVM_VOLTS_DC,
                        DcvMeter::DCVM_100_V,
                        DcvMeter::DCVM_NULL_RATE,
                        1e-4 );
                }
                VI_DIAGS().RegWrite(mySerialPin,PVM_SETTLING_DELAY, PVM_SETTLING_DELAY_RANGE_WE | (Range << PVM_SETTLING_DELAY_RANGE_OFFSET));

                //****************************************************************************************************************************
                //Determine Offset/Gain
                double dmm_Voltage[3];
                double pvm_Voltage[3];
                //Set Average Count
                VI_DIAGS().RegWrite(mySerialPin,PVM_MEASURE_CONFIG,PVM_MEASURE_CONFIG_AVG_COUNT_WE | (12 << PVM_MEASURE_CONFIG_AVG_COUNT_OFFSET));
                //Set Sample Period on 13uS
                VI_DIAGS().RegWrite(mySerialPin,PVM_MEASURE_CONFIG,PVM_MEASURE_CONFIG_SAMPLE_PERIOD_WE | 9);

                for (int Cal_Point=0; Cal_Point<3; Cal_Point++)
                {
                    if (Cal_Point==0) vForce=((2.5+Vmax)*0.2) - 2.5;
                    if (Cal_Point==1) vForce=0.0;
                    if (Cal_Point==2) vForce=((2.5+Vmax)*0.8) - 2.5;
                    //Force 20% Point
                    gpmu->force(gpmu_slot, 1, vForce, vForceRange, iLimit, iRange,  DcvPmu::ForceVoltage);
                    TIME.Wait(0.01); //stable wait, but could be optimized
                    //
                    DMM().make_meter_measurement( dmm_Voltage[Cal_Point], 0);
                    //Start the ADC Measurement
                    VI_DIAGS().RegWrite(mySerialPin,START_MEASUREMENT, START_MEASUREMENT_PVM_WE | START_MEASUREMENT_PVM);

                    //Wait until DPS Ready
                    VI.SetTimeout(0.2);
                    if (VI.Wait(mypins).AnyEqual(true))
                    {
                        utl_IPinMLIter pinIter(UTL_GetInternalPinML(mypins).Begin());
                        DLOG::DLogFailMessage( (*pinIter).GetBoardSlot(), (*pinIter).GetBoardChannel(), 0, "A timeout occured" , "");
                    }
                    
                    measResult = VI_DIAGS().RegRead(mySerialPin, MEASURED_VALUE, 0);

                    //Sign extend
                    if (measResult[SITE_1][0] & 0x800000) measResult[SITE_1][0]=measResult[SITE_1][0] | 0xFF000000;
                    else measResult[SITE_1][0]=measResult[SITE_1][0] & 0x00FFFFFF;
                    pvm_Voltage[Cal_Point] = measResult[SITE_1][0] * Resolution;
                }

                PVM_Gain = (dmm_Voltage[2]-dmm_Voltage[0])/(pvm_Voltage[2]- pvm_Voltage[0]);
                PVM_Offset =  (dmm_Voltage[1]-pvm_Voltage[1]) * PVM_Gain;

                std::cout << "Harry PVM_Gain = " << PVM_Gain << std::endl;
                std::cout << "Harry PVM_Offset = " << PVM_Offset << std::endl;
                std::cout << "Harry DMM_Voltage = " << dmm_Voltage[1] << std::endl;
                std::cout << "Harry pvm_Voltage = " << pvm_Voltage[1] << std::endl;


    //
    //            Cosmos::ArrayOfDouble cal_pvm;
    //
    //            if(0 == Range)
    //            {
    //                VI_DIAGS().CAL_GetCalValues(
    //                        slotnr,
    //                        channr,
    //                        VIS72::CAL::CAL_STRUCT_PVM_MV_SW,
    //                        VIS72::CAL::CAL_RANGE_PVM_MV_RANGE_6_V,
    //                        cal_pvm);
    //            }
    //            else
    //            {
    //                VI_DIAGS().CAL_GetCalValues(
    //                        slotnr,
    //                        channr,
    //                        VIS72::CAL::CAL_STRUCT_PVM_MV_SW,
    //                        VIS72::CAL::CAL_RANGE_PVM_MV_RANGE_20_V,
    //                        cal_pvm);
    //            }
    //
    //            PVM_Gain = cal_pvm[0];
    //            PVM_Offset = cal_pvm[1];
    //
    //
    //            std::cout << "Niek PVM_Gain = " << PVM_Gain << std::endl;
    //            std::cout << "Niek PVM_Offset = " << PVM_Offset << std::endl;

                //****************************************************************************************************************************
                //double Step_Size   = 1.0/4096;
                for (vForce = -2.5; vForce < Vmax; vForce = vForce + Step_Size)
                //for (vForce = -0.5; vForce < 0.5; vForce = vForce + Step_Size)
                {
                    gpmu->force(gpmu_slot, 1, vForce, vForceRange, iLimit, iRange,  DcvPmu::ForceVoltage);
                    TIME.Wait(0.1);//stable wait, but could be optimized

                    float MV;
                    if (vForce < 0) MV=vForce * -1.0;
                    else MV=vForce;

                    if (dmm==2)
                    {
                        double varPvm, loLi,hiLil;
                        DiagSupportAPI::GetTaskLimits("PVM_MV_LOW_VAR_3458A" ,  varPvm, loLi, hiLil, 0.0002, 0.0, 0.0 );
                        Accuracy = (MV * varPvm) + accuracyLimit;
    //                    if (Range==1) Accuracy = (MV * 0.002) + accuracyLimit;
    //                    else Accuracy = (MV * 0.0002) + accuracyLimit;
                    }
                    else
                    {
                        double varPvm, loLi,hiLil;
                        DiagSupportAPI::GetTaskLimits("PVM_MV_LOW_VAR_34401A" ,  varPvm, loLi, hiLil, 0.001, 0.0, 0.0 );
                        Accuracy = (MV * varPvm) + accuracyLimit;
    //                    if (Range==1) Accuracy = (MV * 0.002) + accuracyLimit;
    //                    else Accuracy = (MV * 0.001) + accuracyLimit;
                    }

                    fprintf(fp,"Low Limit,%4d,0,0,%2.6f,0.0,0.0,%2.6f\n", Range, vForce, Accuracy);
                    fprintf(fp,"High Limit,%4d,0,0,%2.6f,0.0,0.0,%2.6f\n", Range, vForce, -Accuracy);

                    //Measure only one time with the DMM and then multiple times with the PVM
                    DMM().make_meter_measurement( dmmVoltage, 0);

                    for (int Average_Cnt=6; Average_Cnt<7; Average_Cnt++)
                    {
                        //
                        VI_DIAGS().RegWrite(mySerialPin,PVM_MEASURE_CONFIG,PVM_MEASURE_CONFIG_AVG_COUNT_WE | (Average_Cnt << PVM_MEASURE_CONFIG_AVG_COUNT_OFFSET));

                        for (int Sample_Rate=9; Sample_Rate<10; Sample_Rate=Sample_Rate+2)
                        {
                            VI_DIAGS().RegWrite(mySerialPin,PVM_MEASURE_CONFIG,PVM_MEASURE_CONFIG_SAMPLE_PERIOD_WE | Sample_Rate);
                            Sample_Period = Sample_Rate + 4;

                            //Start the ADC Measurement
                            VI_DIAGS().RegWrite(mySerialPin,START_MEASUREMENT, START_MEASUREMENT_PVM_WE | START_MEASUREMENT_PVM);

                            //Do the measurements in parallel
                            //Measure only one time with the DMM and then multiple times with the PVM
                            //DMM().make_meter_measurement( dmmVoltage, 0);
                   
                            //Wait until DPS Ready
                            VI.SetTimeout(0.2);
                            if (VI.Wait(mypins).AnyEqual(true))
                            {
                                utl_IPinMLIter pinIter(UTL_GetInternalPinML(mypins).Begin());
                                DLOG::DLogFailMessage( (*pinIter).GetBoardSlot(), (*pinIter).GetBoardChannel(), 0, "A timeout occured" , "");
                            }

                            measResult = VI_DIAGS().RegRead(mySerialPin, MEASURED_VALUE, 0);

                            for (ptr=0; ptr<mySerialPin.GetNumPins(); ptr++)
                            {
                                //Sign extend
                                if (measResult[SITE_1][ptr] & 0x800000) measResult[SITE_1][ptr]=measResult[SITE_1][ptr] | 0xFF000000;
                                else measResult[SITE_1][ptr]=measResult[SITE_1][ptr] & 0x00FFFFFF;
                                measAverageValueForceV[SITE_1][ptr] = measResult[SITE_1][ptr] * Resolution;

                                measAverageValueForceV[SITE_1][ptr] = (measAverageValueForceV[SITE_1][ptr] * PVM_Gain ) + PVM_Offset;

                                int Avg_Cnt = pow(2,Average_Cnt);
                                fprintf(fp,"%s,%4d,%4d,%4d,%2.6f,%2.6f,%2.6f,%2.6f\n",mySerialPin[ptr].GetName().operator const char*(),
                                                                                  Range,
                                                                                  Avg_Cnt,
                                                                                  Sample_Period,
                                                                                  vForce,
                                                                                  dmmVoltage,
                                                                                  measAverageValueForceV[SITE_1][ptr],
                                                                                  dmmVoltage-measAverageValueForceV[SITE_1][ptr]);
                            }
                        }
                    }
                    dlogPassed &= logMultiPinsResult(
                                                        mySerialPin,
                                                        testId,
                                                        measAverageValueForceV,                 //PVM Voltage
                                                        dmmVoltage,                             //DMM Voltage
                                                        Accuracy,
                                                        DLOG::DLOG_SCALE_NONE,
                                                        DLOG::DLOG_UNIT_VOLT,
                                                        Str_Value);
                    testId = testId + 1;
                }
            }
        } //for (PinMLIter pItr = myParallelPerBoardPins.Begin(); !pItr.End(); ++pItr)
        fclose(fp);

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

        TIME.Wait(0.001); //stable wait, but could be optimized

        // disconnect the calibration relays
        SetCalibrationRelay( myParallelPerBoardPins, (VIS72::VI::VIS72_CALIBRATION_RELAYS) ( calRelays ), false );

        // reinit the gpmu to get it in a default save state
        gpmu->init(gpmu_slot);

        delete gpmu;
    }

    return (dlogPassed) ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}
