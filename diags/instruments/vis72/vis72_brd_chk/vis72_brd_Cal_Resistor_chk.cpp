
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
/// \file     vis72_brd_Cal_Resistor_chk.cpp
/// \brief    checks if the resistors at the cal-segment have globally the 
///           right value, and that they can be switched on/off
///
/////////////////////////////////////////////////////////////////////////////////////

#include <iostream>
#include "vis72_brd_Cal_Resistor_chk.h"

// These header files include various API's useful for diagnostics.
#include <stdarg.h>
#include <stdexcept>
#include <math.h>
#include "cosmlib/numeric/EngValue.h"
// Temporary debug code to gather data at failing condition for SPR183358
#define DEBUG_PRINT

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
LTXC::DCVAPI::DiagStatus vis72_brd_Cal_Resistor_chk::RunTask()
{
    bool dlogPassed(true);
    bool retrieveXmlParams( true );
    int calRelays = 0;
    IntM1D measResult;
    IntM2D Read_Data;
    IntM1D Single_Data;
    float Imeas,Imaximum,Iminimum/*,Osc_Amplitude*/;
    double Resolution,Vref,Rsense,VForce,CResistor;
    UTL::PinML mypins = UTL_VOID;
    UTL::PinML myPreloadPins9V6 = UTL_VOID;
    UTL::PinML myPreloadPins6V3 = UTL_VOID;
    
    Vref = 5.000;

    /* Parameters which are retrieved from the XML file */
    int     XMLPARAM_tnStart;
    int     XMLPARAM_tnEnd;
    int     XMLPARAM_nrOfPreload;

    retrieveXmlParams &= DiagSupportAPI::GetCharParameter("TN_START",XMLPARAM_tnStart );
    retrieveXmlParams &= DiagSupportAPI::GetCharParameter("TN_END",XMLPARAM_tnEnd );
    retrieveXmlParams &= DiagSupportAPI::GetCharParameter("NR_OF_PRELOAD",XMLPARAM_nrOfPreload );

    DLOG::DLogTestTitle("Cal Resistor Checker",  XMLPARAM_tnStart, XMLPARAM_tnEnd);
    
    double accuracyLimit;
    double specLo,specHi;
    retrieveXmlParams &= DiagSupportAPI::GetTaskLimits("TN_ACCURACY" ,accuracyLimit, specLo, specHi, 10, 0.0, 0.0 );
    
    if( false == retrieveXmlParams )
    {
        DCVSelectMode( SELECT_PARALLEL );
        DCVSelectFirstPins( mypins );
        DLOG::DLogFailMessage( (*UTL_GetInternalPinML(mypins).Begin()).GetBoardSlot(), 0, 0, "Error while retrieving parameters from XML", "");
        return DCVAPI::DIAGSTATUS_FAIL;
    }
    
    int testId=0;

    //************************************************************************************************
    //Setup the DPS (AD5560) to apply a voltage to the ADC.
    //************************************************************************************************

    //Select the first Channel in the Cal-Segment for all the boards
    DCVSelectMode(SELECT_PER_CALSEGMENT);
    DCVSelectFirstPins(mypins);

    determinePreloadChannels( mypins, myPreloadPins9V6, myPreloadPins6V3, XMLPARAM_nrOfPreload );
    
    switchPreload( myPreloadPins9V6, myPreloadPins6V3, true );
    //When the DMM is connected an a measurement is done we see a oscilation on the
    //measured results therefor we disconnect the DMM from the Calbus!!!
    SetCalibrationRelay(
            mypins,
            (VIS72::VI::VIS72_CALIBRATION_RELAYS)
            (
                VIS72::VI::REL_CON_CAL_FRC |
                VIS72::VI::REL_CON_CAL_SNS |
                VIS72::VI::REL_CON_BHF_SHF |
                VIS72::VI::REL_CON_BHS_SHS |
                VIS72::VI::REL_CON_BLS_SLS |
                VIS72::VI::REL_CON_BHG_SHG
            ),
            false );

    FloatM1D measCurrentOpen(mypins.GetNumPins());
    FloatM1D measCurrentClosed(mypins.GetNumPins());

    //Reset AD5560
    VI_DIAGS().RegWrite(mypins, RESET_AD5560, RESET_AD5560_RESET_WE | RESET_AD5560_RESET);
    //Wait until Reset Done
    VI.SetTimeout(0.02);
    if (VI.Wait(mypins).AnyEqual(true))
    {
       utl_IPinMLIter pinIter(UTL_GetInternalPinML(mypins).Begin());
       DLOG::DLogFailMessage( (*pinIter).GetBoardSlot(), (*pinIter).GetBoardChannel(), 0, "A timeout occured" , "");
    }
    
    //Power Up the AD5560
    LTXC::Cosmos::MicroSecDelay::wait(2500000); //stable wait, but could be optimized

    //Connect the internal 10k sense connection
    VI_DIAGS().RegWrite(mypins,AD5560_DPS_REG2, AD5560_DPS_REG2_INT10K_WE);

    //Disable the Clamps
    VI_DIAGS().RegWrite(mypins,AD5560_DPS_REG1, AD5560_DPS_REG1_CLEN_WE);

    VI_DIAGS().RegWrite(mypins,AD5560_COMP_REG2, AD5560_COMP_REG2_MC_WE | AD5560_COMP_REG2_MC |
                                                 AD5560_COMP_REG2_RZ_WE | (0<<AD5560_COMP_REG2_RZ_OFFSET) |
                                                 AD5560_COMP_REG2_RP_WE | (0<<AD5560_COMP_REG2_RP_OFFSET) |
                                                 AD5560_COMP_REG2_GM_WE | (2<<AD5560_COMP_REG2_GM_OFFSET) |
                                                 AD5560_COMP_REG2_CF_WE | (1<<AD5560_COMP_REG2_CF_OFFSET) |
                                                 AD5560_COMP_REG2_CC3_WE | AD5560_COMP_REG2_CC3 |
                                                 AD5560_COMP_REG2_CC2_WE | AD5560_COMP_REG2_CC2 |
                                                 AD5560_COMP_REG2_CC1_WE | AD5560_COMP_REG2_CC1);

    //Set MI CurrentRange to 2.5mA (for settling)
    VI_DIAGS().RegWrite(mypins,AD5560_DPS_REG1, AD5560_DPS_REG1_I_WE | (3<<AD5560_DPS_REG1_I_OFFSET));

    //Connect MEASOUT to ISense and Enable
    VI_DIAGS().RegWrite(mypins,AD5560_DPS_REG1, AD5560_DPS_REG1_ME_WE | (0x9 << AD5560_DPS_REG1_ME_OFFSET));

    //MEASOUT Gain=0.2
    //MI Gain=20
    VI_DIAGS().RegWrite(mypins,AD5560_SYS_CTRL, (AD5560_SYS_CTRL_GAIN_WE | (0x2 << AD5560_SYS_CTRL_GAIN_OFFSET)));

    //Change the Offset 
    VI_DIAGS().RegWrite(mypins,AD5560_FIN_DAC_C, 0x8F97 + 0x32);
    
    //Wait switch to be closed
    LTXC::Cosmos::MicroSecDelay::wait(1000); //stable wait, but could be optimized

    //************************************************************************************************
    //DPS ADC Setup
    //
    //Sample Period = 320uS with OS=6, Only the measurement is stored
    VI_DIAGS().RegWrite(mypins,DPS_MEASURE_CONFIG,DPS_MEASURE_CONFIG_SAMPLE_PERIOD_WE |  0x0010 |
                                                  DPS_MEASURE_CONFIG_AVG_COUNT_WE | (10 << DPS_MEASURE_CONFIG_AVG_COUNT_OFFSET) |
                                                  //DPS_MEASURE_CONFIG_OS_WE | (6 << DPS_MEASURE_CONFIG_OS_OFFSET) |
                                                  DPS_MEASURE_CONFIG_STORE_ALL_WE);
    VI_DIAGS().RegWrite(mypins,DPS_ADC_CONFIG,    DPS_ADC_CONFIG_OS_WE | (6 << DPS_ADC_CONFIG_OS_OFFSET));    //Set OS-Bits

    //ADC Range is +/-10V
    VI_DIAGS().RegWrite(mypins,DPS_SETTLING_DELAY, DPS_SETTLING_DELAY_RANGE_WE | DPS_SETTLING_DELAY_RANGE);
    
    //Settling Delay = 100
    VI_DIAGS().RegWrite(mypins,DPS_SETTLING_DELAY, DPS_SETTLING_DELAY_DELAY_WE | 100);

    //************************************************************************************************
    //PVM ADC Setup
    //Write Configuration
    //Sample Period = 5uS, Single Sample, OS=0, Only the measurement is stored
    VI_DIAGS().RegWrite(mypins,PVM_MEASURE_CONFIG,PVM_MEASURE_CONFIG_SAMPLE_PERIOD_WE | 0x0010 |
                                                      PVM_MEASURE_CONFIG_AVG_COUNT_WE | 0xC00 |
                                                      PVM_MEASURE_CONFIG_AUTO_NULL_WE |
                                                      PVM_MEASURE_CONFIG_NULL_WE |
                                                      PVM_MEASURE_CONFIG_LOOPBACK_WE |
                                                      PVM_MEASURE_CONFIG_STORE_ALL_WE);

    //Because the Sense is connected the settling time of the PVM is bigger 32*0x16=512 samples
    //Do not automatic connecting of the HiF/HiS and DGS to the PVM because the voltage comes from the Calibration Circuit
    VI_DIAGS().RegWrite(mypins,PVM_SETTLING_DELAY, PVM_SETTLING_DELAY_VAL_WE | 0x20 |
                                                   PVM_SETTLING_DELAY_MANU_WE | PVM_SETTLING_DELAY_MANU); // | 0x04000400);        //Use External switches
    //************************************************************************************************

    FloatM1D measCurrent(mypins.GetNumPins());
    FloatM1D measVoltage(mypins.GetNumPins());
    FloatM1D measResistor(mypins.GetNumPins());
    FloatM1D measValueAmplitude(mypins.GetNumPins());
    FloatM1D measTrace_Resistance(mypins.GetNumPins());

    //Connect LoopBack Relay to the Calbus
    VI_DIAGS().RegWrite(mypins,SWITCH_CONTROL, SWITCH_CONTROL_CAL_MOS_WE | SWITCH_CONTROL_CAL_MOS |
                                               SWITCH_CONTROL_CON_PVM_WE | SWITCH_CONTROL_CON_PVM);
    
    //Do NOT connect DGS AD5560 to GND and disconnect the rest
    VI_DIAGS().RegWrite(mypins,AD5560_DPS_REG2, AD5560_DPS_REG2_GPO_WE);

    LTXC::Cosmos::MicroSecDelay::wait(10000); //stable wait, but could be optimized

    for (int Cal_Resistor =0; Cal_Resistor < 7; Cal_Resistor++)
    {

        //All PVM's Connected to the Calbus only the PVM selected is used
        calRelays = VIS72::VI::REL_CON_GRP1_SNS |
                    VIS72::VI::REL_CON_GRP2_SNS |
                    VIS72::VI::REL_CON_GRP3_SNS;

        VI_DIAGS().RegWrite(mypins,AD5560_COMP_REG2, AD5560_COMP_REG2_CF_WE | (1<<AD5560_COMP_REG2_CF_OFFSET));

        //Sample Period = 12uS, Single Sample, OS=0, Only the measurement is stored
        VI_DIAGS().RegWrite(mypins,DPS_MEASURE_CONFIG, DPS_MEASURE_CONFIG_STORE_ALL_WE);
        //Set Measurement Buffer Pointer
        VI_DIAGS().RegWrite(mypins,MEAS_BUF_POINTER, 0x00000000);
     
        double specLo = 0.0; 
        double specHi = 0.0; 
        switch(Cal_Resistor){
        case 0: //Connect the 500kOhm on the Calbus
                calRelays = calRelays | VIS72::VI::REL_CON_RES_500_KOHM;
                Rsense=100000;
                DiagSupportAPI::GetTaskLimits("CAL_RESISTOR_500K",  CResistor, specLo, specHi, 500e3,0.0, 0.0 );
                //Set the force voltage on 1V
                VI_DIAGS().RegWrite(mypins,AD5560_FIN_DAC_X1, 0x27D0);
                VForce=1.0;
                //Osc_Amplitude = 0.000001;
                break;
        case 1: //Connect the 100kOhm on the Calbus
                calRelays = calRelays | VIS72::VI::REL_CON_RES_100_KOHM;
                Rsense=20000;
                DiagSupportAPI::GetTaskLimits("CAL_RESISTOR_100K",  CResistor, specLo, specHi, 100e3,0.0, 0.0 );
                //Set the force voltage on 1V
                VI_DIAGS().RegWrite(mypins,AD5560_FIN_DAC_X1, 0x27D0);
                VForce=1.0;
                //Osc_Amplitude = 0.000001;
                break;
        case 2: //Connect the 10kOhm on the Calbus
                calRelays = calRelays | VIS72::VI::REL_CON_RES_10_KOHM;
                Rsense=2000;
                DiagSupportAPI::GetTaskLimits("CAL_RESISTOR_10K" ,  CResistor, specLo, specHi, 10e3, 0.0, 0.0 );
                //Set the force voltage on 1V
                VI_DIAGS().RegWrite(mypins,AD5560_FIN_DAC_X1, 0x27D0);
                VForce=1.0;
                //Osc_Amplitude = 0.000001;
                break;
        case 3: //Connect the 1kOhm on the Calbus
                calRelays = calRelays | VIS72::VI::REL_CON_RES_1_KOHM;
                Rsense=200;
                DiagSupportAPI::GetTaskLimits("CAL_RESISTOR_1K"  ,  CResistor, specLo, specHi, 1e3,  0.0, 0.0 );
                //Set the force voltage on 1V
                VI_DIAGS().RegWrite(mypins,AD5560_FIN_DAC_X1, 0x27D0);
                VForce=1.0;
                //Osc_Amplitude = 0.000002;
                break;
        case 4: //Connect the 100 Ohm on the Calbus
                calRelays = calRelays | VIS72::VI::REL_CON_RES_100_OHM;
                Rsense=20;
                DiagSupportAPI::GetTaskLimits("CAL_RESISTOR_100R",  CResistor, specLo, specHi, 100.0,0.0, 0.0 );
                //Set the force voltage on 1V
                VI_DIAGS().RegWrite(mypins,AD5560_FIN_DAC_X1, 0x27D0);
                VForce=1.0;
                //Osc_Amplitude = 0.00001;
                break;
        case 5: //Connect the 1 Ohm on the Calbus
                calRelays = calRelays | VIS72::VI::REL_CON_RES_1_OHM;
                Rsense=1;
                DiagSupportAPI::GetTaskLimits("CAL_RESISTOR_1R"  ,  CResistor, specLo, specHi, 1.0,  0.0, 0.0 );
                //Set the force voltage on 0.25V
                VI_DIAGS().RegWrite(mypins,AD5560_FIN_DAC_X1, 0x1F49);
                VForce=0.25;
                //Osc_Amplitude = 0.001;  //1mA
                break;
        default: //Connect the 0.5 Ohm on the Calbus
                calRelays = calRelays | VIS72::VI::REL_CON_RES_500_mOHM;
                Rsense=0.5;
                DiagSupportAPI::GetTaskLimits("CAL_RESISTOR_0R5" ,  CResistor, specLo, specHi, 0.5,  0.0, 0.0 );
                //Set the force voltage on 0.25V
                VI_DIAGS().RegWrite(mypins,AD5560_FIN_DAC_X1, 0x1F49);
                VForce=0.25;
                //Osc_Amplitude = 0.001;  //1mA
                break;
        }
        
        //Connect the Calbus
        SetCalibrationRelay( mypins, (VIS72::VI::VIS72_CALIBRATION_RELAYS) ( calRelays ), true );

        //Set MI CurrentRange
        VI_DIAGS().RegWrite(mypins,AD5560_DPS_REG1, AD5560_DPS_REG1_I_WE | (Cal_Resistor<<AD5560_DPS_REG1_I_OFFSET));

        //Enable the AD5560 Chip
        VI_DIAGS().RegWrite(mypins,AD5560_DPS_REG1, AD5560_DPS_REG1_SW_INH_WE | AD5560_DPS_REG1_SW_INH);

        //The settling time is long ~384mS
        //LTXC::Cosmos::MicroSecDelay::wait(384000); // wait for 384ms
        LTXC::Cosmos::MicroSecDelay::wait(10000); //stable wait, but could be optimized

#ifdef DEBUG_PRINT
        bool reMeasure = true;
        for (int measIdx = 0; measIdx < 2; ++measIdx)
        {
            if (!reMeasure)
                continue;
#endif

        //Start the ADC Measurement
        VI_DIAGS().RegWrite(mypins,START_MEASUREMENT, START_MEASUREMENT_DPS_WE | START_MEASUREMENT_DPS |
                                                      START_MEASUREMENT_PVM_WE | START_MEASUREMENT_PVM);

        //Wait until Measurement Ready
        VI.SetTimeout(0.4);
        if (VI.Wait(mypins).AnyEqual(true))
        { 
            utl_IPinMLIter pinIter(UTL_GetInternalPinML(mypins).Begin());
            DLOG::DLogFailMessage( (*pinIter).GetBoardSlot(), (*pinIter).GetBoardChannel(), 0, "A timeout occured" , "");
        }

        measResult=VI_DIAGS().RegRead(mypins, MEAS_BUF_POINTER);
        //cout << hex << "Number of samples:" << measResult << std::endl;

        VI_DIAGS().RegWrite(mypins,DDR_CAPTURE_POINTER, 0x00000000);
        Read_Data = VI_DIAGS().HydrantRead(mypins, CAPTURE_MEMORY_DATA, 2, 0xC0000000 );  //is the return a pointer to an array?

        for(int Pin_No=0; Pin_No<mypins.GetNumPins(); Pin_No++)
        {
#ifdef DEBUG_PRINT
            // temporary code for debugging
            double pvmVal = 0.0;
            double dpsMIVal = 0.0;
            double measR = 0.0;
            int pvmSample = 0;
            int dpsSample = 0;
            int pvmLoopCnt = 0;
            int dpsLoopCnt = 0;
            int pvmReadData = 0;
            int dpsReadData = 0;
#endif
            for (int Sample=0; Sample<2; Sample++)
            {
                if ((Read_Data[SITE_1][Pin_No][Sample] & 0xC0000000) ==  0xC0000000)     //PVM Measurement
                {
                    Resolution=(13.333/0x1000000);
                    //Sign extend
                    if (Read_Data[SITE_1][Pin_No][Sample] & 0x800000) Read_Data[SITE_1][Pin_No][Sample]=Read_Data[SITE_1][Pin_No][Sample] | 0xFF000000;
                    else Read_Data[SITE_1][Pin_No][Sample]=Read_Data[SITE_1][Pin_No][Sample] & 0x00FFFFFF;
                    measVoltage[SITE_1][Pin_No] = Read_Data[SITE_1][Pin_No][Sample] * Resolution;
#ifdef DEBUG_PRINT
                    // temporary code for debugging
                    pvmReadData = Read_Data[SITE_1][Pin_No][Sample];
                    pvmVal = measVoltage[SITE_1][Pin_No];
                    pvmSample = Sample;
                    pvmLoopCnt = Pin_No;
#endif
                }
                else                                                                    //DPS MI Measurement
                {
                    Resolution=(20.0/0x1000000);
                    //Sign extend
                    if (Read_Data[SITE_1][Pin_No][Sample] & 0x800000) Read_Data[SITE_1][Pin_No][Sample]=Read_Data[SITE_1][Pin_No][Sample] | 0xFF000000;
                    else Read_Data[SITE_1][Pin_No][Sample]=Read_Data[SITE_1][Pin_No][Sample] & 0x00FFFFFF;
                    measCurrent[SITE_1][Pin_No] = Read_Data[SITE_1][Pin_No][Sample] * Resolution;
                    measCurrent[SITE_1][Pin_No] = (measCurrent[SITE_1][Pin_No] - (0.5125 * Vref));
                    measCurrent[SITE_1][Pin_No] = (measCurrent[SITE_1][Pin_No]/(Rsense*20*0.2));
#ifdef DEBUG_PRINT
                    // temporary code for debugging
                    dpsReadData = Read_Data[SITE_1][Pin_No][Sample];
                    dpsMIVal = measCurrent[SITE_1][Pin_No];
                    dpsSample = Sample;
                    dpsLoopCnt = Pin_No;
#endif
                }
            }
            measResistor[SITE_1][Pin_No] = measVoltage[SITE_1][Pin_No]/measCurrent[SITE_1][Pin_No];

            measTrace_Resistance[SITE_1][Pin_No] = (VForce - measVoltage[SITE_1][Pin_No])/measCurrent[SITE_1][Pin_No];
#ifdef DEBUG_PRINT
            // temporary code for resistor debugging
            measR = measResistor[SITE_1][Pin_No];

            if ((measR > (CResistor + (CResistor/100) * accuracyLimit)) || (measR < (CResistor - (CResistor/100) * accuracyLimit)))
            {
                utl_IPinMLIter pinIter(UTL_GetInternalPinML(mypins).Begin());
                int errChan = (*(pinIter + Pin_No)).GetBoardChannel();
                std::cout << std::endl;
                std::cout << "Cal Resistor Chk Error occurred in " << CResistor << "ohm" << std::endl;
                std::cout << "Chan: " << errChan << std::endl;
                // PVM
                std::cout << "PVM CAPTURE_MEMORY_DATA: 0x" << std::hex << pvmReadData << std::endl;
                std::cout << "PVM Measurement: " << Cosmos::VoltageValue(pvmVal) << std::endl;
                std::cout << "PVM PinNo: " << pvmLoopCnt << std::endl;
                std::cout << "PMV Sample Number: " << pvmSample << std::endl;
                //DPS MI
                std::cout << "DPS MI CAPTURE_MEMORY_DATA: 0x" << std::hex << dpsReadData << std::endl;
                std::cout << "DPS MI Measurement: " << Cosmos::AmperageValue(dpsMIVal) << std::endl;
                std::cout << "DPS MI PinNo: " << dpsLoopCnt << std::endl;
                std::cout << "DPS MI Sample Number: " << dpsSample << std::endl;
                reMeasure = true;
            }
            else
                reMeasure = false;
#endif
        }
#ifdef DEBUG_PRINT
        } // end of for (int measIdx = 0; measIdx < 2; ++measIdx)
#endif
        
        if( using_sim )
        {
            measResistor = CResistor; //when in simulation, then use the expected results
        }
        
        dlogPassed &= logMultiPinsResult(
                                        mypins,
                                        testId,
                                        measResistor,                    //Measured Current
                                        CResistor,                       //
                                        (CResistor/100) * accuracyLimit,
                                        DLOG::DLOG_SCALE_NONE,
                                        DLOG::DLOG_UNIT_OHM,
                                        "Resistance");
        testId++;
        //************************************************************************************************
        //Log MI in Buffer
        //************************************************************************************************

        for (int CF=1; CF<2; CF++)
        {
            VI_DIAGS().RegWrite(mypins,AD5560_COMP_REG2, AD5560_COMP_REG2_CF_WE | (CF<<AD5560_COMP_REG2_CF_OFFSET));

            LTXC::Cosmos::MicroSecDelay::wait(10000); //stable wait, but could be optimized
            //Wait until DPS Ready
            //Write Configuration
            //Sample Period = 320uS, All Samples are stored
            VI_DIAGS().RegWrite(mypins,DPS_MEASURE_CONFIG, DPS_MEASURE_CONFIG_STORE_ALL_WE | DPS_MEASURE_CONFIG_STORE_ALL);

            //Set Measurement Buffer Pointer
            VI_DIAGS().RegWrite(mypins,MEAS_BUF_POINTER, 0x00000000);
            //Start the ADC Measurement
            VI_DIAGS().RegWrite(mypins,START_MEASUREMENT, START_MEASUREMENT_DPS_WE | START_MEASUREMENT_DPS);

            //Wait until Measurement Ready
            VI.SetTimeout(0.4);
            if (VI.Wait(mypins).AnyEqual(true))
            {
                utl_IPinMLIter pinIter(UTL_GetInternalPinML(mypins).Begin());
                DLOG::DLogFailMessage( (*pinIter).GetBoardSlot(), (*pinIter).GetBoardChannel(), 0, "A timeout occured" , "");
            }

            //Check the number of samples
            Single_Data=VI_DIAGS().RegRead(mypins, MEAS_BUF_POINTER);
            //cout << hex << "Number of captured samples:" << Single_Data << std::endl;

            VI_DIAGS().RegWrite(mypins,DDR_CAPTURE_POINTER, 0x00000000);
            Read_Data = VI_DIAGS().HydrantRead(mypins, CAPTURE_MEMORY_DATA, Single_Data[SITE_1][0]);  //is the return a pointer to an array?
            for (int Pin_No=0; Pin_No<mypins.GetNumPins(); Pin_No++)
            {
                Imaximum=-100;
                Iminimum=100;
                for (int Sample_No=0; Sample_No< Single_Data[SITE_1][0]; Sample_No++)
                {
                    Resolution=(20.0/0x1000000);
                    //Sign extend
                    if (Read_Data[SITE_1][Pin_No][Sample_No] & 0x800000) Read_Data[SITE_1][Pin_No][Sample_No]=Read_Data[SITE_1][Pin_No][Sample_No] | 0xFF000000;
                    else Read_Data[SITE_1][Pin_No][Sample_No]=Read_Data[SITE_1][Pin_No][Sample_No] & 0x00FFFFFF;
                    Imeas = Read_Data[SITE_1][Pin_No][Sample_No] * Resolution;
                    Imeas = (Imeas - (0.5125 * Vref));
                    Imeas = (Imeas/(Rsense*20*0.2));
                    
                    if (Imaximum <  Imeas) Imaximum=Imeas;
                    if (Iminimum >  Imeas) Iminimum=Imeas;
                }
                if (CF==1) measValueAmplitude[SITE_1][Pin_No] = Imaximum -Iminimum;
            }
        }
        //Disable the AD5560 Chip
        VI_DIAGS().RegWrite(mypins,AD5560_DPS_REG1, AD5560_DPS_REG1_SW_INH_WE);

//************************************************************************************************
//The two tests below can not be done because the DPS is not calibrated
//************************************************************************************************
//        dlogPassed &= logMultiPinsResult(
//                                        mypins,
//                                        testId,
//                                        measCurrent,                    //Measured Current
//                                        VForce/CResistor,               //
//                                        ((VForce/CResistor)/100) * accuracyLimit,
//                                        DLOG::DLOG_SCALE_MILLI,
//                                        DLOG::DLOG_UNIT_AMP,
//                                        "Current");
//        testId = testId + 1;
//        dlogPassed &= logMultiPinsResult(
//                                        mypins,
//                                        testId,
//                                        measVoltage,                    //Measured Voltage
//                                        VForce,                         //
//                                        (VForce/100) * accuracyLimit,
//                                        DLOG::DLOG_SCALE_NONE,
//                                        DLOG::DLOG_UNIT_VOLT,
//                                        "Voltage");
//        testId = testId + 1;
//************************************************************************************************        

        if( using_sim )
        {
            measValueAmplitude = 0;
        }
        
        dlogPassed &= logMultiPinsResult(
                                        mypins,
                                        testId,
                                        measValueAmplitude,             //Maximum Noise
                                        0,                              //Ideal Oscilation amplitude
                                        (VForce/CResistor) * 0.02,      //Maximum Noise is 2% of the Range
                                        DLOG::DLOG_SCALE_MILLI,
                                        DLOG::DLOG_UNIT_AMP,
                                        "Noise Value");

        testId++;
        
         //Disconnect the Calibration circuit
         SetCalibrationRelay( mypins, (VIS72::VI::VIS72_CALIBRATION_RELAYS) ( calRelays ), false );
    }

    //**************************************************************************
    DCVSelectMode(SELECT_PARALLEL);
    DCVSelectFirstPins(mypins);

    //Connect LoopBack Relay to the Calbus
    VI_DIAGS().RegWrite(mypins,SWITCH_CONTROL, SWITCH_CONTROL_CAL_MOS_WE);

    //Init ADC config
    VI_DIAGS().RegWrite(mypins,DPS_MEASURE_CONFIG,DPS_MEASURE_CONFIG_SAMPLE_PERIOD_WE |
                                                  DPS_MEASURE_CONFIG_AVG_COUNT_WE |
                                                  //DPS_MEASURE_CONFIG_OS_WE |
                                                  DPS_MEASURE_CONFIG_STORE_ALL_WE);
    VI_DIAGS().RegWrite(mypins,DPS_ADC_CONFIG,    DPS_ADC_CONFIG_OS_WE);    //Clear OS-Bits
    
    //Disable the AD5560 Chip
    VI_DIAGS().RegWrite(mypins,AD5560_DPS_REG1, AD5560_DPS_REG1_SW_INH_WE);

    //Wait switch to be closed
    LTXC::Cosmos::MicroSecDelay::wait(1000); //stable wait, but could be optimized

    //Disconnect the internal 10k sense connection, Disconnect DGS AD5560 to GND
    VI_DIAGS().RegWrite(mypins,AD5560_DPS_REG2, AD5560_DPS_REG2_INT10K_WE |
                                                AD5560_DPS_REG2_GUARD_WE |
                                                AD5560_DPS_REG2_GPO_WE);

    //Power Down the AD5560
    VI_DIAGS().RegWrite(mypins,AD5560_SYS_CTRL, AD5560_SYS_CTRL_PD_WE);

    // restore calibration values
    WriteDefaultCalToHardware();

    //disconnect the preload
    switchPreload( myPreloadPins9V6, myPreloadPins6V3, false );
    
    return (dlogPassed) ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;

}

void vis72_brd_Cal_Resistor_chk::determinePreloadChannels( const UTL::PinML mypins, UTL::PinML &myPreloadPins9V6, UTL::PinML &myPreloadPins6V3, int nr )
{
    myPreloadPins9V6.Clear();
    myPreloadPins6V3.Clear();
    
    const int MAX_CHANNELS_PER_BOARD = 72;

    int maxslotnr = -1;
    for (utl_IPinMLIter ipinIter = DCVTaskPins().Begin(); !ipinIter.End(); ++ipinIter)
    {
        int slotnr = (*ipinIter).GetBoardSlot();
        if(slotnr > maxslotnr)
        {
            maxslotnr = slotnr;
        }
    }
    
    //now split up the selection per board
    ArrayOfPinML pin_arr(maxslotnr+1);
    int index;
    
    // fill the PinML array based on the slot
    utl_IPinML ipins = UTL_GetInternalPinML(mypins);
    utl_IPinMLIter ipinIter = ipins.Begin();
    for( PinMLIter pinIter = mypins.Begin(); !pinIter.End(); ++pinIter, ++ipinIter)
    {
        index = (*ipinIter).GetBoardSlot();
        pin_arr[index] += (*pinIter);
    }  // for pinIter

    // now the array contains in each element the pins belonging to only 1 board
    // now determine for each board the 2 pins acting as preload.
    for(index = 0; index < maxslotnr; ++index)
    {
        if(pin_arr[index].ValidGroup())
        {
            int numberOfChans = 0;
            //increase 8
            for( int preloadchan = 0; preloadchan < MAX_CHANNELS_PER_BOARD; ) 
            {
                bool not_used = true;
                if( numberOfChans > (( nr * 2 )-1) )
                {
                    break; //because now we have already the pins for this board.
                }
                
                //check if the current preloadChan candidate not is used during for the other part of the test.
                utl_IPinML ipins = UTL_GetInternalPinML(pin_arr[index]);
                for( utl_IPinMLIter pinIter = ipins.Begin(); !pinIter.End(); ++pinIter)
                {
                    //we also do not want the preload in the same group of 8 as the pin wich tests the calresistor
                    if( preloadchan ==  (*pinIter).GetBoardChannel() )
                    {
                        not_used = false;
                    }
                }
                if( not_used )
                {
                    //number of chans needs to be increased by one
                    //make a pin for this board which we can use for preload.
                    StringS pinName = (*pin_arr[index].Begin()).GetName();
                    int startNumber = pinName.Find("VI_",0)+3;
                    StringS pinBase = pinName.Substring(0, startNumber);
                    std::ostringstream newNumber("");
                    newNumber << (preloadchan + 1); //add 1, because names of the channels is 1 higher then the GetBoardChannel returns.
                    if( 0 == ( numberOfChans % 2 ))
                    {
                        myPreloadPins9V6 += PinM(pinBase + StringS(newNumber.str().c_str()));
                    }
                    else if( 1 == ( numberOfChans % 2 ))
                    {
                        myPreloadPins6V3 += PinM(pinBase + StringS(newNumber.str().c_str())); 
                    }
                    numberOfChans++; //when there are 2 pins we have sufficient pins per board to perform preload on 9V6 and 6V3 and -3
                }

                if( 0 == preloadchan % 2 )
                {
                    preloadchan++;
                }
                else
                {
                    preloadchan+=7;
                }
            }
        }
    }
}

void vis72_brd_Cal_Resistor_chk::switchPreload( const UTL::PinML myPreloadPins9V6, const UTL::PinML myPreloadPins6V3, const bool enable )
{
    
    if( (myPreloadPins9V6 != UTL_VOID ) && myPreloadPins6V3 != UTL_VOID )
    {
        UTL::PinML combinedPins = myPreloadPins9V6 + myPreloadPins6V3;

        const int boardRelays = ( VIS72::VI::REL_CON_LS_GND );

        if( enable )
        {
            // combining the PCL and DPS on the same channel can cause the PCL to disconnect on spikes.
            // To prevent this, the DPS current range is dropped back to 25mA 
            // to ensure no big currents are running and (big) voltage spikes are avoided
            VI_DIAGS().RegWrite(
                    combinedPins, 
                    AD5560_DPS_REG1, 
                    VIS72::VI::AD5560::AD5560_DPS_REG1_CMP_I | 
                    AD5560_DPS_REG1_CMP_WE );
            VI_DIAGS().RegWrite(
                    combinedPins, 
                    HAWK::AD5560_DPS_REG1, 
                    (0x4 << HAWK::AD5560_DPS_REG1_I_OFFSET) | 
                    HAWK::AD5560_DPS_REG1_I_WE );

            TIME.Wait( 0.01 ); //stable wait, but could be optimized
            VI.Gate(combinedPins, VI_GATE_OFF_HIZ);
            TIME.Wait( 0.01 ); //stable wait, but could be optimized
            // Disconnect the pins before any setting can be made
            VI.Disconnect(combinedPins);
            TIME.Wait( 0.01 ); //stable wait, but could be optimized

            // for this test also the CON_LS_GND should be connected
            SetBoardRelay( combinedPins, (VIS72::VI::VIS72_BOARD_RELAYS) ( boardRelays ), true );

            // clear PCL alarms
            VI_DIAGS().RegWrite(
                    combinedPins, 
                    HAWK::PCL_STATUS, 
                    HAWK::PCL_STATUS_ALM        |
                    HAWK::PCL_STATUS_PCL_OVLD   |
                    HAWK::PCL_STATUS_ALM_WE     |
                    HAWK::PCL_STATUS_PCL_OVLD_WE  );

            VI.ForceI( combinedPins, -0.02, -1.0  );

            TIME.Wait( 0.01 ); //stable wait, but could be optimized

            // Set the DPS MI Gain setting (0x2)
            // Disable FIND_GND bit
            VI_DIAGS().RegWrite(
                    combinedPins, 
                    HAWK::AD5560_SYS_CTRL, 
                    (0x2 << HAWK::AD5560_SYS_CTRL_GAIN_OFFSET)  | 
                    HAWK::AD5560_SYS_CTRL_GAIN_WE_OFFSET        |
                    HAWK::AD5560_SYS_CTRL_FINGND_WE             );

            TIME.Wait( 0.01 ); //stable wait, but could be optimized

            // - Gates the DPS on
            // - Sets current Range 500mA
            // - Sets MI mode
            VI_DIAGS().RegWrite(
                    myPreloadPins9V6, 
                    HAWK::AD5560_DPS_REG1, 
                    HAWK::AD5560_DPS_REG1_SW_INH            |   // Gate On
                    (0x5 << HAWK::AD5560_DPS_REG1_I_OFFSET) |   // IR 500mA
                    (0x9 << HAWK::AD5560_DPS_REG1_ME_OFFSET)|   // MI Mode, Enable MeasOut
                    HAWK::AD5560_DPS_REG1_SW_INH_WE         |
                    HAWK::AD5560_DPS_REG1_I_WE              |
                    HAWK::AD5560_DPS_REG1_ME_WE             );

            // - Gates the DPS on
            // - Sets current Range 1A
            // - Sets MI mode
            VI_DIAGS().RegWrite(
                    myPreloadPins6V3, 
                    HAWK::AD5560_DPS_REG1, 
                    HAWK::AD5560_DPS_REG1_SW_INH            |   // Gate On
                    (0x6 << HAWK::AD5560_DPS_REG1_I_OFFSET) |   // IR 1A
                    (0x9 << HAWK::AD5560_DPS_REG1_ME_OFFSET)|   // MI Mode, Enable MeasOut
                    HAWK::AD5560_DPS_REG1_SW_INH_WE         |
                    HAWK::AD5560_DPS_REG1_I_WE              |
                    HAWK::AD5560_DPS_REG1_ME_WE             );

            
///*********************NEEDED FOR TESTING PRELOAD CURRENT ***********************************
                        // Set DPS Average count to 128
            VI_DIAGS().RegWrite(
                    combinedPins, 
                    HAWK::DPS_MEASURE_CONFIG, 
                    (0x7 << HAWK::DPS_MEASURE_CONFIG_AVG_COUNT_OFFSET)  |
                    HAWK::DPS_MEASURE_CONFIG_AVG_COUNT_WE               );
//*********************************************************************************************    
            
            VI.Connect( combinedPins, VI_TO_DUT, VI_MODE_LOCAL );
            TIME.Wait( 0.01 ); //stable wait, but could be optimized

            VI.Gate( combinedPins, VI_GATE_ON );
            TIME.Wait( 0.01 ); //stable wait, but could be optimized

            double vForce = 2.0;
            //Set DPS force voltage value
            int vForceCalculated = ( 2.5 + vForce ) * (0x10000 / 22.5 );
            VI_DIAGS().RegWrite( combinedPins, HAWK::AD5560_FIN_DAC_X1, vForceCalculated );

            VI.ForceI( myPreloadPins9V6, -0.4, -1.0  );
            VI.ForceI( myPreloadPins6V3, -0.6, -1.0  );
///*******************NEEDED FOR TESTING PRELOAD CURRENT ************************************
                    // Set the DPS MI Gain setting (0x2)
                    VI_DIAGS().RegWrite(
                            combinedPins, 
                            HAWK::AD5560_SYS_CTRL, 
                            (0x2 << HAWK::AD5560_SYS_CTRL_GAIN_OFFSET) | 
                            HAWK::AD5560_SYS_CTRL_GAIN_WE);
                    
                    //  Meas_out to ISENSE
                    VI_DIAGS().RegWrite(
                            combinedPins, 
                            HAWK::AD5560_DPS_REG1, 
                            (0x9 << HAWK::AD5560_DPS_REG1_ME_OFFSET)|   // MI Mode, Enable MeasOut
                            HAWK::AD5560_DPS_REG1_ME_WE             );

                    TIME.Wait( 0.02 ); //stable wait, but could be optimized

                    // Trigger a DPS measurement
                    VI_DIAGS().RegWrite(
                            combinedPins, 
                            HAWK::START_MEASUREMENT, 
                            HAWK::START_MEASUREMENT_DPS     |
                            HAWK::START_MEASUREMENT_DPS_WE  );
                    
                    TIME.Wait( 0.01 ); //stable wait, but could be optimized
                    FloatM1D DPSMIResultsM1D( combinedPins.GetNumPins(), 0.0 );
                    VI.ReadMeasureAverage ( combinedPins , DPSMIResultsM1D, -0.4 );
///***********************************************************************************
        }  
        else
        {
            // combining the PCL and DPS on the same channel can cause the PCL to disconnect on spikes.
            // To prevent this, the DPS current range is dropped back to 25mA 
            // to ensure no big currents are running and (big) voltage spikes are avoided
            VI_DIAGS().RegWrite(
                    combinedPins, 
                    HAWK::AD5560_DPS_REG1, 
                    (0x4 << HAWK::AD5560_DPS_REG1_I_OFFSET) | 
                    HAWK::AD5560_DPS_REG1_I_WE );

            VI.ForceI( combinedPins, -0.02, -1.0 );
            // Set DPS output to 0V to avoid PCL alarm when we switch from Q4 to Q2
            VI_DIAGS().RegWrite( 
                    combinedPins, 
                    AD5560_FIN_DAC_X1, 
                    (int)(2.5 * (0x10000 / 22.5 )));

            TIME.Wait( 0.01 ); //stable wait, but could be optimized

            // Disconnect and gate off
            VI.Gate(combinedPins, VI_GATE_OFF_HIZ);
            VI.Disconnect(combinedPins);

            // Switch off the DPS
            VI_DIAGS().RegWrite(
                        combinedPins, 
                        HAWK::AD5560_DPS_REG1, 
                        0x0                                     |   // Gate Off
                        HAWK::AD5560_DPS_REG1_SW_INH_WE         );
        }
    }
    else
    {
        DLOG::DLogTestMessage( 1, "Test is executed without preload" );
    }      
}
