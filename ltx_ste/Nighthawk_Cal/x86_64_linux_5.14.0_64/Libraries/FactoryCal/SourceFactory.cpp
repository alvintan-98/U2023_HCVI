#include "UnisonDiag.h"
#include "DetectorCalfactor.h"
#include "ModDemodMath.h"
#include "PlotWrapper.h"
#include "NightHawkBox.h"
#include "PowerMeter.h"
#include "NomRxGain.h"
#include <unistd.h>

#include "Agilent34401A.h"
 
#include "FactoryCal.h"
#include "FemFactory.h"

#include <vector>
#include <map>

#include "LimitEngine.h"
#include "relayBoard.h"



//80-110
//300-440
//470-920(8)
//1.2-1.6
//2.1-2.5
//4.2-6

#define DEBUGGIN if(0)
CalDmm meter(true);


extern USB_RELAY_BOARD *pRelayBoard;

////////////////////////////////////////////////////////
//AWG Calibration
////////////////////////////////////////////////////////
TMResultM LogDmmId()
{
    TMResultM testResult = TM_PASS;
    std::string meterId = meter.GetMeterIdString();
    newCaltable.SetDmmIdString(meterId);

    return(testResult);
}
TMResultM VerifyAwgSupplies()
{
    TMResultM testResult = TM_PASS;
    RFNH.AWG.Initialize();

    DLOG.Text( "Verify AWG Supplies\n" );

    RFNH.AWG.Connect(DAC_DUT); //Connect I and Q to the DUT output, let the ADC input float up to vref

    //Verify Supplies
    double volt_3p3_0           = RFNH.AWG.ReadADCVoltage(DAC03p3);
    double volt_3p3_1           = RFNH.AWG.ReadADCVoltage(DAC13p3);
    double volt_1p8_0_analog    = RFNH.AWG.ReadADCVoltage(DAC01p8a);
    double volt_1p8_0_digital   = RFNH.AWG.ReadADCVoltage(DAC01p8d);
    double volt_1p8_1_digital   = RFNH.AWG.ReadADCVoltage(DAC11p8d);
    double volt_1p8_1_analog    = RFNH.AWG.ReadADCVoltage(DAC11p8a);

    StringS baseName = "AWG CAL: ";


    TIME.Wait(100ms);

    FloatS vref1 = RFNH.AWG.ReadADCVoltage(DAC_CH1);
    FloatS vref2 = RFNH.AWG.ReadADCVoltage(DAC_CH2);

    testResult |= DLOG.Value(UTL_VOID, FloatS(volt_3p3_0), 3.1V,3.4V, "V", baseName+"DAC0 3.3 Volt", "FAIL", UTL_VOID);
    testResult |= DLOG.Value(UTL_VOID, FloatS(volt_3p3_1), 3.1V,3.4V, "V", baseName+"DAC1 3.3 Volt", "FAIL", UTL_VOID);
    testResult |= DLOG.Value(UTL_VOID, FloatS(volt_1p8_0_analog), 1.6V,1.9V, "V", baseName+"DAC0 1.8 Volt Analog", "FAIL", UTL_VOID);
    testResult |= DLOG.Value(UTL_VOID, FloatS(volt_1p8_0_digital), 1.6V,1.9V, "V", baseName+"DAC0 1.8 Volt Digital", "FAIL", UTL_VOID);
    testResult |= DLOG.Value(UTL_VOID, FloatS(volt_1p8_1_analog), 1.6V,1.9V, "V", baseName+"DAC1 1.8 Volt Analog", "FAIL", UTL_VOID);
    testResult |= DLOG.Value(UTL_VOID, FloatS(volt_1p8_1_digital), 1.6V,1.9V, "V", baseName+"DAC1 1.8 Volt Digital", "FAIL", UTL_VOID);
    testResult |= DLOG.Value(UTL_VOID, FloatS(vref1), 2.0V,2.1V, "V", baseName+"DAC I, Floating, Vref", "FAIL", UTL_VOID);
    testResult |= DLOG.Value(UTL_VOID, FloatS(vref2), 2.0V,2.1V, "V", baseName+"DAC Q, Floating, Vref", "FAIL", UTL_VOID);

    return(testResult);
}


TMResultM CalibrateAwgAdc()
{
    TMResultM testResult = TM_PASS;

    DLOG.Text( "Calibrate AWG ADC\n" );

    StringS baseName = "AWG CAL: ";


    RFNH.AWG.SetStaticOutput (DAC_I, 1.0);
    RFNH.AWG.SetOffsetVoltage(DAC_I, 0.0);

    RFNH.AWG.Connect(DAC_CAL);

    RFNH.AWG.SetStaticOutput(DAC_I_CORR, 0.0);
    RFNH.AWG.SetStaticOutput(DAC_Q_CORR, 0.0);

    RFNH.AWG.SetFullscaleCode(DAC_I_CORR,  0);
    RFNH.AWG.SetFullscaleCode(DAC_Q_CORR,  0);

    RFNH.AWG.SetFullscaleCode(DAC_I,  768);
    RFNH.AWG.SetFullscaleCode(DAC_Q,  768);
    RFNH.AWG.SetOffsetCode(DAC_I, 512);
    RFNH.AWG.SetOffsetCode(DAC_Q, 512);



    //std::string message = "xmessage -buttons OK Please connect DMM to AWG1\n";
    //std::string message = "Please connect DMM to AWG1\n";
    //PromptUserForOk(message);
    //int returnval = system( message.c_str());
	pRelayBoard->ConnectionMake(AWG1_DMM);
    TIME.Wait(500ms);

    unsigned code;


    double dmmVoltageHigh;
    unsigned adcCodeHigh;
    //Set to Positive, measure DMM and Internal
    RFNH.AWG.Connect(DAC_DUT);
    RFNH.AWG.SetStaticOutput(DAC_I, 1.0);
    TIME.Wait(10ms);
    dmmVoltageHigh = meter.MeasureV( 3 );
    RFNH.AWG.Connect(DAC_CAL);
    TIME.Wait(10ms);
    adcCodeHigh = RFNH.AWG.ReadADC(DAC_CH1);


    DEBUGGIN printf("    Voltage High = %f   Code = %u\n", dmmVoltageHigh, adcCodeHigh);

    double dmmVoltageLow;
    unsigned adcCodeLow;
    RFNH.AWG.Connect(DAC_DUT);
    RFNH.AWG.SetStaticOutput(DAC_I, -1.0);
    TIME.Wait(10ms);
    dmmVoltageLow = meter.MeasureV( 3 );
    RFNH.AWG.Connect(DAC_CAL);
    TIME.Wait(10ms);
    adcCodeLow = RFNH.AWG.ReadADC(DAC_CH1);


    DEBUGGIN printf("    Voltage  Low = %f   Code = %u\n", dmmVoltageLow, adcCodeLow);


    double slope = (dmmVoltageHigh-dmmVoltageLow)/((double)adcCodeHigh - (double)adcCodeLow);
    double intercept = dmmVoltageLow - (slope*(double)adcCodeLow);

    DEBUGGIN printf("    ADC Slope %f   ADC Intercept %f\n", slope, intercept);



    testResult |= DLOG.Value(UTL_VOID, FloatS(1/slope), 3800.0,4000.0, "C/V", baseName+"CAL ADC 1/Slope", "FAIL", UTL_VOID);
    testResult |= DLOG.Value(UTL_VOID, FloatS(intercept), -2.2,-2.1, "V", baseName+"CAL ADC Intercept", "FAIL", UTL_VOID);


    newCaltable.Awg.SetCalAdcSlope(slope);
    newCaltable.Awg.SetCalAdcIntercept(intercept);



    return(testResult);
}
#define SPEED
TMResultM CalibrateAwg()
{

    TMResultM testResult = TM_PASS;

    DLOG.Text( "Calibrate AWG\n" );

    double adcSlope = newCaltable.Awg.GetCalAdcSlope();
    double adcIntercept = newCaltable.Awg.GetCalAdcIntercept();



    //RFNH.AWG.Calibrate();   //Run a coarse calibration of main dacs

    //Calibrate main DACs

    RFNH.AWG.SetStaticOutput (DAC_I_CORR, 0.0);
    RFNH.AWG.SetFullscaleCode(DAC_I_CORR, 0);

    RFNH.AWG.SetStaticOutput (DAC_Q_CORR, 0.0);
    RFNH.AWG.SetFullscaleCode(DAC_Q_CORR, 0);



    RFNH.AWG.SetStaticOutput (DAC_I, 1.0);
    RFNH.AWG.SetOffsetVoltage(DAC_I, 0.0);

    RFNH.AWG.Connect(DAC_CAL);

    RFNH.AWG.SetStaticOutput(DAC_I_CORR, 0.0);
    RFNH.AWG.SetStaticOutput(DAC_Q_CORR, 0.0);

    RFNH.AWG.SetFullscaleCode(DAC_I_CORR,  0);
    RFNH.AWG.SetFullscaleCode(DAC_Q_CORR,  0);

    RFNH.AWG.SetOffsetCode(DAC_I, 512);

    TIME.Wait(100ms);

    unsigned code;
    double measured_voltage1, measured_voltage2;
    std::vector<double> vpos;
    std::vector<double> vneg;
    std::vector<double> vdc;
    std::vector<double> flcode;
    std::vector<double> vpos_dcremoved, vneg_dcremoved;
    for(code = 0; code<1024; code++)
    {
        RFNH.AWG.SetFullscaleCode(DAC_I,  code);
        RFNH.AWG.SetStaticOutput (DAC_I, 1.0);
        TIME.Wait(1ms);
        measured_voltage1 =  RFNH.AWG.ReadADCVoltageCalibrated(DAC_CH1, adcSlope, adcIntercept);  //  measure_v_with_meter(22, 1);

        RFNH.AWG.SetStaticOutput (DAC_I, -1.0);
        TIME.Wait(1ms);
        measured_voltage2 = RFNH.AWG.ReadADCVoltageCalibrated(DAC_CH1, adcSlope, adcIntercept);   //measure_v_with_meter(22, 1);

        vpos.push_back(measured_voltage1);
        vneg.push_back(measured_voltage2);
        vdc.push_back((measured_voltage1+measured_voltage2)/2.0);
        flcode.push_back((double)code);
        vpos_dcremoved.push_back(measured_voltage1-((measured_voltage1+measured_voltage2)/2.0));
        vneg_dcremoved.push_back(measured_voltage2-((measured_voltage1+measured_voltage2)/2.0));


        // printf(" Code = %u  Voltage = %f\n", code, measured_voltage1);

    }

    double fs_slope, fs_intercept;
    double dc_slope, dc_intercept;

    newCaltable.LeastSquaresFit(flcode, vpos_dcremoved, fs_slope, fs_intercept);
    
    std::vector<double> coefi;
    newCaltable.PolyFit(flcode, vpos_dcremoved, 3, coefi);
    
    //for(int i = 0;i<coefi.size();i++)
    //    printf("Coefi[%i] = %f\n", i, coefi[i]);
        
        
   //fprintf(stderr, "I Fullscale Adjust Slope = %f\n", fs_slope);
   //fprintf(stderr, "I Fullscale Adjust Intercept = %f\n", fs_intercept);
    
    
    DEBUGGIN fprintf(stderr, "I Fullscale Adjust Slope = %f\n", fs_slope);
    DEBUGGIN fprintf(stderr, "I Fullscale Adjust Intercept = %f\n", fs_intercept);

    newCaltable.LeastSquaresFit( vdc,flcode, dc_slope, dc_intercept);
    DEBUGGIN fprintf(stderr, "I DC Vs Fullscale Adjust Slope = %e\n", dc_slope);
    DEBUGGIN fprintf(stderr, "I DC Vs Fullscale Adjust Intercept = %e\n", dc_intercept);


    vpos.clear();
    vneg.clear();
    vdc.clear();
    flcode.clear();
    vpos_dcremoved.clear();
    vneg_dcremoved.clear();



////////////////////////////////////////
//Do Q
////////////////////////////////////////

    // fprintf(stdout, "\n");
    RFNH.AWG.SetStaticOutput (DAC_I, 0.0);
    RFNH.AWG.SetOffsetVoltage(DAC_I, 0.0);
    RFNH.AWG.SetStaticOutput(DAC_Q, 1.0);
    RFNH.AWG.SetOffsetVoltage(DAC_Q, 0.0);

    RFNH.AWG.SetOffsetCode(DAC_Q, 512);
    TIME.Wait(100ms);

    for(code = 0; code<1024; code++)
    {

        RFNH.AWG.SetFullscaleCode(DAC_Q,  code);

        RFNH.AWG.SetStaticOutput (DAC_Q, 1.0);
        TIME.Wait(1ms);
        measured_voltage1 = RFNH.AWG.ReadADCVoltageCalibrated(DAC_CH2, adcSlope, adcIntercept);  //  measure_v_with_meter(22, 1);

        RFNH.AWG.SetStaticOutput (DAC_Q, -1.0);
        TIME.Wait(1ms);
        measured_voltage2 = RFNH.AWG.ReadADCVoltageCalibrated(DAC_CH2, adcSlope, adcIntercept);   //measure_v_with_meter(22, 1);

        vpos.push_back(measured_voltage1);
        vneg.push_back(measured_voltage2);
        vdc.push_back((measured_voltage1+measured_voltage2)/2.0);
        flcode.push_back((double)code);
        vpos_dcremoved.push_back(measured_voltage1-((measured_voltage1+measured_voltage2)/2.0));
        vneg_dcremoved.push_back(measured_voltage2-((measured_voltage1+measured_voltage2)/2.0));

    }

    double fs_slope_q, fs_intercept_q;
    double dc_slope_q, dc_intercept_q;
    
    std::vector<double> coefq;
    newCaltable.PolyFit(flcode, vpos_dcremoved, 3, coefq);
    
  //  for(int i = 0;i<coefq.size();i++)
  //      printf("Coefq[%i] = %f\n", i, coefq[i]);
    
    

    newCaltable.LeastSquaresFit(flcode, vpos_dcremoved, fs_slope_q, fs_intercept_q);
    DEBUGGIN fprintf(stderr, "Q Fullscale Adjust Slope = %f\n", fs_slope_q);
    DEBUGGIN fprintf(stderr, "Q Fullscale Adjust Intercept = %f\n", fs_intercept_q);

    newCaltable.LeastSquaresFit( vdc,flcode, dc_slope_q, dc_intercept_q);
    DEBUGGIN fprintf(stderr, "Q DC Vs Fullscale Adjust Slope = %e\n", dc_slope_q);
    DEBUGGIN fprintf(stderr, "Q DC Vs Fullscale Adjust Intercept = %e\n", dc_intercept_q);

    vpos.clear();
    vneg.clear();
    vdc.clear();
    flcode.clear();
    vpos_dcremoved.clear();
    vneg_dcremoved.clear();

///////////////////////////////////
// Offset DACs
///////////////////////////////////
    RFNH.AWG.SetFullscaleCode(DAC_I, 1023);
    RFNH.AWG.SetStaticOutput(DAC_I,  0.0);
    RFNH.AWG.SetFullscaleCode(DAC_Q, 1023);
    RFNH.AWG.SetStaticOutput(DAC_Q, 0.0);

    RFNH.AWG.SetFullscaleCode(DAC_I_CORR, 0);
    RFNH.AWG.SetFullscaleCode(DAC_Q_CORR, 0);
    RFNH.AWG.SetStaticOutput(DAC_I_CORR, 0.0);
    RFNH.AWG.SetStaticOutput(DAC_Q_CORR, 0.0);

    for(code = 0; code<1024; code++)
    {

        RFNH.AWG.SetOffsetCode(DAC_I, code);
        TIME.Wait(10ms);
        measured_voltage1 = RFNH.AWG.ReadADCVoltageCalibrated(DAC_CH1, adcSlope, adcIntercept);

        // fprintf(stdout, "%u %f\n", code, measured_voltage1);
        flcode.push_back((double)code);
        vdc.push_back(measured_voltage1);
    }
    RFNH.AWG.SetOffsetCode(DAC_I, 0);

    double offset_slope_i, offset_intercept_i;
    newCaltable.LeastSquaresFit( flcode, vdc, offset_slope_i, offset_intercept_i);
    DEBUGGIN   fprintf(stderr, "I Offset Adjust Slope = %e\n", offset_slope_i);
    DEBUGGIN   fprintf(stderr, "I Offset Adjust Intercept = %e\n", offset_intercept_i);

    flcode.clear();
    vdc.clear();
    for(code = 0; code<1024; code++)
    {

        RFNH.AWG.SetOffsetCode(DAC_Q, code);
        TIME.Wait(10ms);

        measured_voltage1 = RFNH.AWG.ReadADCVoltageCalibrated(DAC_CH2, adcSlope, adcIntercept);

        // fprintf(stdout, "%u %f\n", code, measured_voltage1);
        flcode.push_back((double)code);
        vdc.push_back(measured_voltage1);
    }
    RFNH.AWG.SetOffsetCode(DAC_Q, 0);

    double offset_slope_q, offset_intercept_q;
    newCaltable.LeastSquaresFit( flcode, vdc, offset_slope_q, offset_intercept_q);
    DEBUGGIN fprintf(stdout, "Q Offset Adjust Slope = %e\n", offset_slope_q);
    DEBUGGIN fprintf(stdout, "Q Offset Adjust Intercept = %e\n", offset_intercept_q);

    StringS baseName = "AWG CAL: ";

    testResult |= DLOG.Value(UTL_VOID, FloatS(dc_slope), -6e-6,6e-6,  "V/C", baseName+"DAC I: FULLSCALE ADJUST: OFFSET FACTOR: SLOPE "    , "FAIL", UTL_VOID);
    testResult |= DLOG.Value(UTL_VOID, FloatS(dc_intercept), -20mV,20mV, "V", baseName+"DAC I: FULLSCALE ADJUST: OFFSET FACTOR: INTERCEPT ", "FAIL", UTL_VOID);

    testResult |= DLOG.Value(UTL_VOID, FloatS(fs_slope), 1600.0,2000.0, "C/V",     baseName+"DAC I: FULLSCALE ADJUST: AMPLITUDE FACTOR: SLOPE ", "FAIL", UTL_VOID);
    testResult |= DLOG.Value(UTL_VOID, FloatS(fs_intercept), -400.0,-200.0, "C", baseName+"DAC I: FULLSCALE ADJUST: AMPLITUDE FACTOR: INTERCEPT ", "FAIL", UTL_VOID);

    testResult |= DLOG.Value(UTL_VOID, FloatS(offset_slope_i), -4000.0,-2000, "C/V",     baseName+"DAC I: OFFSET ADJUST: SLOPE", "FAIL", UTL_VOID);
    testResult |= DLOG.Value(UTL_VOID, FloatS(offset_intercept_i), 400.0,600.0, "C", baseName+"DAC I: OFFSET ADJUST: INTERCEPT", "FAIL", UTL_VOID);


    testResult |= DLOG.Value(UTL_VOID, FloatS(coefi[0]), -500.0,-100.0, "C",     baseName+"DAC I: FULLSCALE ADJUST: DC TERM", "FAIL", UTL_VOID);
    testResult |= DLOG.Value(UTL_VOID, FloatS(coefi[1]), 1400.0,1800.0, "C",     baseName+"DAC I: FULLSCALE ADJUST: X TERM", "FAIL", UTL_VOID);
    testResult |= DLOG.Value(UTL_VOID, FloatS(coefi[2]),0.0,150.0, "C",     baseName+"DAC I: FULLSCALE ADJUST: x^2 TERM", "FAIL", UTL_VOID);
 
   
   
   
    testResult |= DLOG.Value(UTL_VOID, FloatS(dc_slope_q), -6e-6,6e-6,     "V/C", baseName+"DAC Q: FULLSCALE ADJUST: OFFSET FACTOR: SLOPE "    , "FAIL", UTL_VOID);
    testResult |= DLOG.Value(UTL_VOID, FloatS(dc_intercept_q), -20mV,20mV, "V", baseName+"DAC Q: FULLSCALE ADJUST: OFFSET FACTOR: INTERCEPT ", "FAIL", UTL_VOID);

    testResult |= DLOG.Value(UTL_VOID, FloatS(fs_slope_q), 1600.0,2000.0, "C/V",     baseName+"DAC Q: FULLSCALE ADJUST: AMPLITUDE FACTOR: SLOPE ", "FAIL", UTL_VOID);
    testResult |= DLOG.Value(UTL_VOID, FloatS(fs_intercept_q), -400.0,-200.0, "C", baseName+"DAC Q: FULLSCALE ADJUST: AMPLITUDE FACTOR: INTERCEPT ", "FAIL", UTL_VOID);

    testResult |= DLOG.Value(UTL_VOID, FloatS(offset_slope_q), -4000.0,-2000, "C/V",     baseName+"DAC Q: OFFSET ADJUST: SLOPE", "FAIL", UTL_VOID);
    testResult |= DLOG.Value(UTL_VOID, FloatS(offset_intercept_q), 400.0,600.0, "C", baseName+"DAC Q: OFFSET ADJUST: INTERCEPT", "FAIL", UTL_VOID);


    testResult |= DLOG.Value(UTL_VOID, FloatS(coefq[0]), -500.0,-100.0, "C",     baseName+"DAC Q: FULLSCALE ADJUST: DC TERM", "FAIL", UTL_VOID);
    testResult |= DLOG.Value(UTL_VOID, FloatS(coefq[1]), 1400.0,1800.0, "C",     baseName+"DAC Q: FULLSCALE ADJUST: X TERM", "FAIL", UTL_VOID);
    testResult |= DLOG.Value(UTL_VOID, FloatS(coefq[2]), 0.0,150.0, "C",     baseName+"DAC Q: FULLSCALE ADJUST: x^2 TERM", "FAIL", UTL_VOID);
 


    RFNH.AWG.SetCalFactors(DAC_I, dc_slope, dc_intercept, fs_slope, fs_intercept, offset_slope_i, offset_intercept_i);
    RFNH.AWG.SetCalFactors(DAC_Q, dc_slope_q, dc_intercept_q, fs_slope_q, fs_intercept_q, offset_slope_q, offset_intercept_q);

    RFNH.AWG.SetPolyCalFactors(DAC_I, coefi);
    RFNH.AWG.SetPolyCalFactors(DAC_Q, coefq);
    

    newCaltable.Awg.SetCalFactors((unsigned)DAC_I, dc_slope, dc_intercept, fs_slope, fs_intercept, offset_slope_i, offset_intercept_i);
    newCaltable.Awg.SetCalFactors((unsigned)DAC_Q, dc_slope_q, dc_intercept_q, fs_slope_q, fs_intercept_q, offset_slope_q, offset_intercept_q);

    newCaltable.Awg.SetCurrentDacCoefficients((unsigned)DAC_I, coefi);
    newCaltable.Awg.SetCurrentDacCoefficients((unsigned)DAC_Q, coefq);


    //////////////////////////////////////////
    //Check the calibration with DMM and internal ADC on the I channel
    //////////////////////////////////////////
    double measured_voltage1q;
    for(double peakVoltage = 0.2; peakVoltage<=0.66; peakVoltage+=0.1)
    {
        //RFNH.AWG.SetPeakOutputVoltage(DAC_I, peakVoltage);
        //RFNH.AWG.SetPeakOutputVoltage(DAC_Q, peakVoltage);
        
        RFNH.AWG.SetPeakOutputVoltagePoly(DAC_I, peakVoltage);
        RFNH.AWG.SetPeakOutputVoltagePoly(DAC_Q, peakVoltage);

        for(double offsetVoltage = -20mV; offsetVoltage<=20mV; offsetVoltage += 10mV)
        {
            RFNH.AWG.SetOffsetVoltage(DAC_I, offsetVoltage);
            RFNH.AWG.SetOffsetVoltage(DAC_Q, offsetVoltage);

            RFNH.AWG.SetStaticOutput(DAC_I, 1.0);
            RFNH.AWG.SetStaticOutput(DAC_Q, 1.0);
            RFNH.AWG.Connect(DAC_CAL);
            TIME.Wait(10ms);
            measured_voltage1 = RFNH.AWG.ReadADCVoltageCalibrated(DAC_CH1, adcSlope, adcIntercept);
            measured_voltage1q = RFNH.AWG.ReadADCVoltageCalibrated(DAC_CH2, adcSlope, adcIntercept);

            DEBUGGIN printf("   ADC Voltage = %f   %f\n", measured_voltage1, measured_voltage1q);

            RFNH.AWG.Connect(DAC_DUT);
#ifndef SPEED
            TIME.Wait(10ms);
            measured_voltage2 = meter.MeasureV(3);
#endif

            DEBUGGIN printf("   DMM Voltage = %f\n", measured_voltage2);

            testResult |= DLOG.Value(UTL_VOID, FloatS(measured_voltage1), peakVoltage+offsetVoltage-2mV,peakVoltage+offsetVoltage+2mV, "V", baseName+"DAC I: Output Voltage: ADC", "FAIL", UTL_VOID);
            testResult |= DLOG.Value(UTL_VOID, FloatS(measured_voltage1q), peakVoltage+offsetVoltage-2mV,peakVoltage+offsetVoltage+2mV, "V", baseName+"DAC Q: Output Voltage: ADC", "FAIL", UTL_VOID);
#ifndef SPEED
            testResult |= DLOG.Value(UTL_VOID, FloatS(measured_voltage2), peakVoltage+offsetVoltage-2mV,peakVoltage+offsetVoltage+2mV, "V", baseName+"DAC I: Output Voltage: DMM", "FAIL", UTL_VOID);
#endif
        }
    }


//    //CHANNEL Q
//    mDacOffsetFactorSlope[DAC_Q]        =  dc_slope_q;  // 0.0000009614073;
//    mDacOffsetFactorIntercept[DAC_Q]    =  dc_intercept_q;  // 0.0297710977044;
//
//    mDacAmplitudeFactorSlope[DAC_Q]     =   fs_slope_q;  //2754.4458495512600;
//    mDacAmplitudeFactorIntercept[DAC_Q] =   fs_intercept_q; //-321.3341178846250;
//
//    oDacSlope[DAC_Q]                    =   offset_slope_q;  //-3510.13;
//    oDacIntercept[DAC_Q]                =   offset_intercept_q; //620.38;
//
//
//    actualCalfactors = true;






    return(TM_PASS);


}


TMResultM CalibrateAwgCorrection()
{
    TMResultM testResult = TM_PASS;

    DLOG.Text( "Calibrate AWG Correction\n" );

    double adcSlope = newCaltable.Awg.GetCalAdcSlope();
    double adcIntercept = newCaltable.Awg.GetCalAdcIntercept();



    //RFNH.AWG.Calibrate();   //Run a coarse calibration of main dacs

    //Calibrate main DACs
    RFNH.AWG.SetStaticOutput (DAC_I, 0.0);
    RFNH.AWG.SetOffsetVoltage(DAC_I, 0.0);
    RFNH.AWG.SetFullscaleCode(DAC_I, 0);

    RFNH.AWG.SetStaticOutput (DAC_Q, 0.0);
    RFNH.AWG.SetOffsetVoltage(DAC_Q, 0.0);
    RFNH.AWG.SetFullscaleCode(DAC_Q, 0);

    RFNH.AWG.Connect(DAC_CAL);

    RFNH.AWG.SetStaticOutput(DAC_I_CORR, 1.0);
    RFNH.AWG.SetStaticOutput(DAC_Q_CORR, 0.0);

    RFNH.AWG.SetFullscaleCode(DAC_I_CORR,  0);
    RFNH.AWG.SetFullscaleCode(DAC_Q_CORR,  0);

    RFNH.AWG.SetOffsetCode(DAC_I, 512);

    TIME.Wait(100ms);

    unsigned code;
    double measured_voltage1, measured_voltage2;
    std::vector<double> vpos;
    std::vector<double> vneg;
    std::vector<double> vdc;
    std::vector<double> flcode;
    std::vector<double> vpos_dcremoved, vneg_dcremoved;
    for(code = 0; code<1024; code++)
    {
        RFNH.AWG.SetFullscaleCode(DAC_I_CORR,  code);
        RFNH.AWG.SetStaticOutput (DAC_I_CORR, 1.0);
        TIME.Wait(1ms);
        measured_voltage1 =  RFNH.AWG.ReadADCVoltageCalibrated(DAC_CH1, adcSlope, adcIntercept);  //  measure_v_with_meter(22, 1);

        RFNH.AWG.SetStaticOutput (DAC_I_CORR, -1.0);
        TIME.Wait(1ms);
        measured_voltage2 = RFNH.AWG.ReadADCVoltageCalibrated(DAC_CH1, adcSlope, adcIntercept);   //measure_v_with_meter(22, 1);

        vpos.push_back(measured_voltage1);
        vneg.push_back(measured_voltage2);
        vdc.push_back((measured_voltage1+measured_voltage2)/2.0);
        flcode.push_back((double)code);
        vpos_dcremoved.push_back(measured_voltage1-((measured_voltage1+measured_voltage2)/2.0));
        vneg_dcremoved.push_back(measured_voltage2-((measured_voltage1+measured_voltage2)/2.0));
    }

    double fs_slope, fs_intercept;
    double dc_slope, dc_intercept;
    
    
    std::vector<double> coefi;
    newCaltable.PolyFit(flcode, vpos_dcremoved, 3, coefi);
    
  //  for(int i = 0;i<coefi.size();i++)
  //      printf("Coefi[%i] = %f\n", i, coefi[i]);

    newCaltable.LeastSquaresFit(flcode, vpos_dcremoved, fs_slope, fs_intercept);
    DEBUGGIN fprintf(stderr, "I Fullscale Adjust Slope = %f\n", fs_slope);
    DEBUGGIN fprintf(stderr, "I Fullscale Adjust Intercept = %f\n", fs_intercept);

    newCaltable.LeastSquaresFit( vdc,flcode, dc_slope, dc_intercept);
    DEBUGGIN fprintf(stderr, "I DC Vs Fullscale Adjust Slope = %e\n", dc_slope);
    DEBUGGIN fprintf(stderr, "I DC Vs Fullscale Adjust Intercept = %e\n", dc_intercept);


    vpos.clear();
    vneg.clear();
    vdc.clear();
    flcode.clear();
    vpos_dcremoved.clear();
    vneg_dcremoved.clear();



////////////////////////////////////////
//Do Q
////////////////////////////////////////

    // fprintf(stdout, "\n");
    RFNH.AWG.SetStaticOutput (DAC_I_CORR, 0.0);
    RFNH.AWG.SetOffsetVoltage(DAC_I, 0.0);

    RFNH.AWG.SetStaticOutput(DAC_Q_CORR, 1.0);
    RFNH.AWG.SetOffsetVoltage(DAC_Q, 0.0);

    RFNH.AWG.SetOffsetCode(DAC_Q, 512);
    TIME.Wait(100ms);

    for(code = 0; code<1024; code++)
    {

        RFNH.AWG.SetFullscaleCode(DAC_Q_CORR,  code);

        RFNH.AWG.SetStaticOutput (DAC_Q_CORR, 1.0);
        TIME.Wait(1ms);
        measured_voltage1 = RFNH.AWG.ReadADCVoltageCalibrated(DAC_CH2, adcSlope, adcIntercept);  //  measure_v_with_meter(22, 1);

        RFNH.AWG.SetStaticOutput (DAC_Q_CORR, -1.0);
        TIME.Wait(1ms);
        measured_voltage2 = RFNH.AWG.ReadADCVoltageCalibrated(DAC_CH2, adcSlope, adcIntercept);   //measure_v_with_meter(22, 1);

        vpos.push_back(measured_voltage1);
        vneg.push_back(measured_voltage2);
        vdc.push_back((measured_voltage1+measured_voltage2)/2.0);
        flcode.push_back((double)code);
        vpos_dcremoved.push_back(measured_voltage1-((measured_voltage1+measured_voltage2)/2.0));
        vneg_dcremoved.push_back(measured_voltage2-((measured_voltage1+measured_voltage2)/2.0));

    }

    double fs_slope_q, fs_intercept_q;
    double dc_slope_q, dc_intercept_q;
    
    
    std::vector<double> coefq;
    newCaltable.PolyFit(flcode, vpos_dcremoved, 3, coefq);
    
 //   for(int i = 0;i<coefq.size();i++)
 //       printf("Coefi[%i] = %f\n", i, coefq[i]);

    newCaltable.LeastSquaresFit(flcode, vpos_dcremoved, fs_slope_q, fs_intercept_q);
    DEBUGGIN fprintf(stderr, "Q Fullscale Adjust Slope = %f\n", fs_slope_q);
    DEBUGGIN fprintf(stderr, "Q Fullscale Adjust Intercept = %f\n", fs_intercept_q);

    newCaltable.LeastSquaresFit( vdc,flcode, dc_slope_q, dc_intercept_q);
    DEBUGGIN fprintf(stderr, "Q DC Vs Fullscale Adjust Slope = %e\n", dc_slope_q);
    DEBUGGIN fprintf(stderr, "Q DC Vs Fullscale Adjust Intercept = %e\n", dc_intercept_q);

    vpos.clear();
    vneg.clear();
    vdc.clear();
    flcode.clear();
    vpos_dcremoved.clear();
    vneg_dcremoved.clear();

///////////////////////////////////
// Offset DACs
///////////////////////////////////
    RFNH.AWG.SetFullscaleCode(DAC_I_CORR, 1023);
    RFNH.AWG.SetStaticOutput(DAC_I_CORR,  0.0);
    RFNH.AWG.SetFullscaleCode(DAC_Q_CORR, 1023);
    RFNH.AWG.SetStaticOutput(DAC_Q_CORR, 0.0);

    RFNH.AWG.SetFullscaleCode(DAC_I, 0);
    RFNH.AWG.SetFullscaleCode(DAC_Q, 0);
    RFNH.AWG.SetStaticOutput(DAC_I, 0.0);
    RFNH.AWG.SetStaticOutput(DAC_Q, 0.0);

    for(code = 0; code<1024; code++)
    {

        RFNH.AWG.SetOffsetCode(DAC_I, code);
        TIME.Wait(10ms);
        measured_voltage1 = RFNH.AWG.ReadADCVoltageCalibrated(DAC_CH1, adcSlope, adcIntercept);

        // fprintf(stdout, "%u %f\n", code, measured_voltage1);
        flcode.push_back((double)code);
        vdc.push_back(measured_voltage1);
    }
    RFNH.AWG.SetOffsetCode(DAC_I, 0);

    double offset_slope_i, offset_intercept_i;
    newCaltable.LeastSquaresFit( flcode, vdc, offset_slope_i, offset_intercept_i);
    DEBUGGIN   fprintf(stderr, "I Offset Adjust Slope = %e\n", offset_slope_i);
    DEBUGGIN   fprintf(stderr, "I Offset Adjust Intercept = %e\n", offset_intercept_i);

    flcode.clear();
    vdc.clear();
    for(code = 0; code<1024; code++)
    {

        RFNH.AWG.SetOffsetCode(DAC_Q, code);
        TIME.Wait(10ms);

        measured_voltage1 = RFNH.AWG.ReadADCVoltageCalibrated(DAC_CH2, adcSlope, adcIntercept);

        // fprintf(stdout, "%u %f\n", code, measured_voltage1);
        flcode.push_back((double)code);
        vdc.push_back(measured_voltage1);
    }
    RFNH.AWG.SetOffsetCode(DAC_Q, 0);

    double offset_slope_q, offset_intercept_q;
    newCaltable.LeastSquaresFit( flcode, vdc, offset_slope_q, offset_intercept_q);
    DEBUGGIN fprintf(stdout, "Q Offset Adjust Slope = %e\n", offset_slope_q);
    DEBUGGIN fprintf(stdout, "Q Offset Adjust Intercept = %e\n", offset_intercept_q);

    StringS baseName = "AWG CAL: CORRECTION ";

    testResult |= DLOG.Value(UTL_VOID, FloatS(dc_slope), -6e-6,6e-6,  "V/C", baseName+"DAC I: FULLSCALE ADJUST: OFFSET FACTOR: SLOPE "    , "FAIL", UTL_VOID);
    testResult |= DLOG.Value(UTL_VOID, FloatS(dc_intercept), -20mV,20mV, "V", baseName+"DAC I: FULLSCALE ADJUST: OFFSET FACTOR: INTERCEPT ", "FAIL", UTL_VOID);

    testResult |= DLOG.Value(UTL_VOID, FloatS(fs_slope), 1600.0,2000.0, "C/V",     baseName+"DAC I: FULLSCALE ADJUST: AMPLITUDE FACTOR: SLOPE ", "FAIL", UTL_VOID);
    testResult |= DLOG.Value(UTL_VOID, FloatS(fs_intercept), -400.0,-200.0, "C", baseName+"DAC I: FULLSCALE ADJUST: AMPLITUDE FACTOR: INTERCEPT ", "FAIL", UTL_VOID);

    testResult |= DLOG.Value(UTL_VOID, FloatS(offset_slope_i), -4000.0,-2000, "C/V",     baseName+"DAC I: OFFSET ADJUST: SLOPE", "FAIL", UTL_VOID);
    testResult |= DLOG.Value(UTL_VOID, FloatS(offset_intercept_i), 400.0,600.0, "C", baseName+"DAC I: OFFSET ADJUST: INTERCEPT", "FAIL", UTL_VOID);


    testResult |= DLOG.Value(UTL_VOID, FloatS(coefi[0]), -500.0,-100.0, "C",     baseName+"DAC I: FULLSCALE ADJUST: DC TERM", "FAIL", UTL_VOID);
    testResult |= DLOG.Value(UTL_VOID, FloatS(coefi[1]), 1400.0,1800.0, "C",     baseName+"DAC I: FULLSCALE ADJUST: X TERM", "FAIL", UTL_VOID);
    testResult |= DLOG.Value(UTL_VOID, FloatS(coefi[2]), 0.0,150.0, "C",     baseName+"DAC I: FULLSCALE ADJUST: x^2 TERM", "FAIL", UTL_VOID);
 


    testResult |= DLOG.Value(UTL_VOID, FloatS(dc_slope_q), -6e-6,6e-6,     "V/C", baseName+"DAC Q: FULLSCALE ADJUST: OFFSET FACTOR: SLOPE "    , "FAIL", UTL_VOID);
    testResult |= DLOG.Value(UTL_VOID, FloatS(dc_intercept_q), -20mV,20mV, "V", baseName+"DAC Q: FULLSCALE ADJUST: OFFSET FACTOR: INTERCEPT ", "FAIL", UTL_VOID);

    testResult |= DLOG.Value(UTL_VOID, FloatS(fs_slope_q), 1600.0,2000.0, "C/V",     baseName+"DAC Q: FULLSCALE ADJUST: AMPLITUDE FACTOR: SLOPE ", "FAIL", UTL_VOID);
    testResult |= DLOG.Value(UTL_VOID, FloatS(fs_intercept_q), -400.0,-200.0, "C", baseName+"DAC Q: FULLSCALE ADJUST: AMPLITUDE FACTOR: INTERCEPT ", "FAIL", UTL_VOID);

    testResult |= DLOG.Value(UTL_VOID, FloatS(offset_slope_q), -4000.0,-2000, "C/V",     baseName+"DAC Q: OFFSET ADJUST: SLOPE", "FAIL", UTL_VOID);
    testResult |= DLOG.Value(UTL_VOID, FloatS(offset_intercept_q), 400.0,600.0, "C", baseName+"DAC Q: OFFSET ADJUST: INTERCEPT", "FAIL", UTL_VOID);


    testResult |= DLOG.Value(UTL_VOID, FloatS(coefq[0]), -500.0,-100.0, "C",     baseName+"DAC Q: FULLSCALE ADJUST: DC TERM", "FAIL", UTL_VOID);
    testResult |= DLOG.Value(UTL_VOID, FloatS(coefq[1]), 1400.0,1800.0, "C",     baseName+"DAC Q: FULLSCALE ADJUST: X TERM", "FAIL", UTL_VOID);
    testResult |= DLOG.Value(UTL_VOID, FloatS(coefq[2]), 0.0,150.0, "C",     baseName+"DAC Q: FULLSCALE ADJUST: x^2 TERM", "FAIL", UTL_VOID);
 


    RFNH.AWG.SetCalFactors(DAC_I_CORR, dc_slope, dc_intercept, fs_slope, fs_intercept, offset_slope_i, offset_intercept_i);
    RFNH.AWG.SetCalFactors(DAC_Q_CORR, dc_slope_q, dc_intercept_q, fs_slope_q, fs_intercept_q, offset_slope_q, offset_intercept_q);

    RFNH.AWG.SetPolyCalFactors(DAC_I_CORR, coefi);
    RFNH.AWG.SetPolyCalFactors(DAC_Q_CORR, coefq);
    

    newCaltable.Awg.SetCalFactors((unsigned)DAC_I_CORR, dc_slope, dc_intercept, fs_slope, fs_intercept, offset_slope_i, offset_intercept_i);
    newCaltable.Awg.SetCalFactors((unsigned)DAC_Q_CORR, dc_slope_q, dc_intercept_q, fs_slope_q, fs_intercept_q, offset_slope_q, offset_intercept_q);

    newCaltable.Awg.SetCurrentDacCoefficients((unsigned)DAC_I_CORR, coefi);
    newCaltable.Awg.SetCurrentDacCoefficients((unsigned)DAC_Q_CORR, coefq);


    //////////////////////////////////////////
    //Check the calibration with DMM and internal ADC on the I channel
    //////////////////////////////////////////
    double measured_voltage1q;
    for(double peakVoltage = 0.2; peakVoltage<=0.66; peakVoltage+=0.1)
    {
        RFNH.AWG.SetPeakOutputVoltagePoly(DAC_I_CORR, peakVoltage);
        RFNH.AWG.SetPeakOutputVoltagePoly(DAC_Q_CORR, peakVoltage);

        for(double offsetVoltage = -20mV; offsetVoltage<=20mV; offsetVoltage += 10mV)
        {
            RFNH.AWG.SetOffsetVoltage(DAC_I, offsetVoltage);
            RFNH.AWG.SetOffsetVoltage(DAC_Q, offsetVoltage);

            RFNH.AWG.SetStaticOutput(DAC_I_CORR, 1.0);
            RFNH.AWG.SetStaticOutput(DAC_Q_CORR, 1.0);
            RFNH.AWG.Connect(DAC_CAL);
            TIME.Wait(10ms);
            measured_voltage1 = RFNH.AWG.ReadADCVoltageCalibrated(DAC_CH1, adcSlope, adcIntercept);
            measured_voltage1q = RFNH.AWG.ReadADCVoltageCalibrated(DAC_CH2, adcSlope, adcIntercept);

            DEBUGGIN printf("   ADC Voltage = %f   %f\n", measured_voltage1, measured_voltage1q);

            RFNH.AWG.Connect(DAC_DUT);
#ifndef SPEED
            TIME.Wait(10ms);
            measured_voltage2 = meter.MeasureV(3);
#endif
            DEBUGGIN printf("   DMM Voltage = %f\n", measured_voltage2);

            testResult |= DLOG.Value(UTL_VOID, FloatS(measured_voltage1), peakVoltage+offsetVoltage-2mV,peakVoltage+offsetVoltage+2mV, "V", baseName+"DAC I: Output Voltage: ADC", "FAIL", UTL_VOID);
            testResult |= DLOG.Value(UTL_VOID, FloatS(measured_voltage1q), peakVoltage+offsetVoltage-2mV,peakVoltage+offsetVoltage+2mV, "V", baseName+"DAC Q: Output Voltage: ADC", "FAIL", UTL_VOID);
#ifndef SPEED
            testResult |= DLOG.Value(UTL_VOID, FloatS(measured_voltage2), peakVoltage+offsetVoltage-2mV,peakVoltage+offsetVoltage+2mV, "V", baseName+"DAC I: Output Voltage: DMM", "FAIL", UTL_VOID);
#endif
        }
    }


    return(TM_PASS);
}


/////////////////////////////////////////////////////////////
//RF Source, Modulation DC Null
/////////////////////////////////////////////////////////////
TMResultM CalibrateModulatorDcNull(BoolS reducedFreq, BoolS cellularFreq)
{
    TMResultM testResult = TM_PASS;

    DLOG.Text( "Calibrate Modulator Carrier Suppression\n" );
    
    ///////////////////////////
    //Write Modulator Switch Points to file
    ///////////////////////////
        
     newCaltable.Mod.ClearPathSwitchPoints();
     newCaltable.Mod.AddPathSwitchPoint(625MHz);    //Filter
     newCaltable.Mod.AddPathSwitchPoint(1000MHz);   //Filter
     newCaltable.Mod.AddPathSwitchPoint(1850MHz);   //Filter
     newCaltable.Mod.AddPathSwitchPoint(3000MHz);   //Filter
     newCaltable.Mod.AddPathSwitchPoint(4400MHz);   //Doubler
  
    
    //Load limit file
    GenericLimits limitz; 
  
    limitz.LoadLimits((std::string)SYS.GetProgramPath()+"../Limits/ModulatorLimits_DCNULL.txt");
    

    ///////////////////////
    //Get the awg calfactors from the cal table and set them
    //////////////////////

    SetAwgCalfactors();

    //////////////////////////////


    newCaltable.Mod.ClearDcNull();
    StringS baseName = "SRC CARRIER NULL: ";

    ////////////////////////////////////
    //Setup the source
    ///////////////////////////////////
    int sts;
    double rfFreq = 2.0GHz;
    double ifFreq = 41MHz; //This will be lo-side
    double dsa1val, dsa2val, dsa3val;

 
    std::vector<double> freqlist = newCaltable.BuildFreqList(true, true, true, true, true, true, reducedFreq, cellularFreq);
    // std::vector<double> freqlist = newCaltable.BuildFreqList(false, false, false,false, true, false);
    //  freqlist.clear();
    //  freqlist.push_back(4410MHz);
    //for(rfFreq = 300MHz;rfFreq<6GHz;rfFreq+=10MHz)
    for(int k=0; k<freqlist.size(); k++)
    {
        rfFreq=freqlist[k];
        dsa1val = 20.0dB;
        // dsa1val = 0.0dB;
        dsa2val = 10.0;
        // dsa2val = 0.0;
        dsa3val = 0.0;
        RFNH.SetSource(NH_P1, rfFreq, dsa1val, dsa2val, dsa3val, NH_GAIN_GAIN);
        //RFNH.SRC.SetBBFilter(false);

        ////////////////////////////////////
        //Setup receiver
        ////////////////////////////////////
        if(rfFreq<200MHz)
        {
            ifFreq = 61MHz;
            RFNH.SetupReceiver(NH_P1, rfFreq, -ifFreq, 0dBm-10dB, true);
        }
        else
        {
            ifFreq = 41MHz;
            RFNH.SetupReceiver(NH_P1, rfFreq, ifFreq, 0dBm-10dB, true);
        }


        RFNH.FEM.SetFeMode(NH_P1, MSR_FE_LPBK);


        double power1 = MeasurePower(DIG_CHAN_1, 1, 1,   ifFreq);
        double power ;

        //printf("Power = %f\n", power);

        RFNH.AWG.ProgramStaticDCRegisters(DAC_I, 0);
         RFNH.AWG.ProgramStaticDCRegisters(DAC_Q, 0);
        
        FloatS1D iArray(8192);
        FloatS1D qArray(8192);
        iArray = 0.0;
        qArray = 0.0;
        
        double startv = -50mV;
        double stopv = 50mV;
        double stepv = 100uV;
        unsigned num = (unsigned)(((stopv-startv)/stepv))+1  ;
        FloatS1D inull1(num);
        FloatS1D inull2(num);
        FloatS1D inull3(num);
        FloatS1D inull4(num);
        //do I

        double minvaluei = 100.0;
        double minoffseti = 0;
        double minvalueq = 100.0;
        double minoffsetq = 0;
        unsigned i = 0;
        for(double offsetv = startv; offsetv<=stopv; offsetv+=1000uV, i++)
        {
            RFNH.AWG.SetOffsetVoltage(DAC_I,offsetv);
            TIME.Wait(3ms);
            power = MeasurePower(DIG_CHAN_1, 1, 1,   ifFreq);
            // printf(" Offsetv %f  Power = %f\n", offsetv, power);
            inull1[i] = power;
            if(power<minvaluei)
            {
                minvaluei = power;
                minoffseti = offsetv;
            }

        }
        RFNH.AWG.SetOffsetVoltage(DAC_I,minoffseti);
        //PlotConfiguration pconf = PLOT.GetConfigLine();
        //PLOT.Basic("DC Null", "Inull1", "power", inull1, pconf);

        i = 0;
        for(double offsetv = startv; offsetv<=stopv; offsetv+=1000uV, i++)
        {
            RFNH.AWG.SetOffsetVoltage(DAC_Q,offsetv);
            TIME.Wait(3ms);
            power = MeasurePower(DIG_CHAN_1, 1, 1,   ifFreq);
            //printf(" Offsetv %f  Power = %f\n", offsetv, power);
            inull2[i] = power;

            if(power<minvalueq)
            {
                minvalueq = power;
                minoffsetq = offsetv;
            }

        }

        RFNH.AWG.SetOffsetVoltage(DAC_Q,minoffsetq);
        //PLOT.Basic("DC Null", "Inull1", "power2", inull2, pconf);

        startv = minoffseti-8mV;
        stopv = minoffseti+8mV;
        i = 0;
        for(double offsetv = startv; offsetv<=stopv; offsetv+=100uV, i++)
        {
            RFNH.AWG.SetOffsetVoltage(DAC_I,offsetv);
            TIME.Wait(3ms);
            power = MeasurePower(DIG_CHAN_1, 1, 1,   ifFreq);
            //printf(" Offsetv %f  Power = %f\n", offsetv, power);
            inull3[i] = power;
            if(power<minvaluei)
            {
                minvaluei = power;
                minoffseti = offsetv;
            }

        }
        RFNH.AWG.SetOffsetVoltage(DAC_I,minoffseti);

        //PLOT.Basic("DC Null", "Inull1", "power3", inull3, pconf);



        startv = minoffsetq-8mV;
        stopv = minoffsetq+8mV;
        i = 0;
        for(double offsetv = startv; offsetv<=stopv; offsetv+=100uV, i++)
        {
            RFNH.AWG.SetOffsetVoltage(DAC_Q,offsetv);
            TIME.Wait(3ms);
            power = MeasurePower(DIG_CHAN_1, 1, 1,   ifFreq);
            //printf(" Offsetv %f  Power = %f\n", offsetv, power);
            inull4[i] = power;
            if(power<minvalueq)
            {
                minvalueq = power;
                minoffsetq = offsetv;
            }

        }
        RFNH.AWG.SetOffsetVoltage(DAC_Q,minoffsetq);

        //PLOT.Basic("DC Null", "Inull1", "power4", inull4, pconf);




        RFNH.AWG.SetOffsetVoltage(DAC_Q,minoffsetq);
        RFNH.AWG.SetOffsetVoltage(DAC_I,minoffseti);

        power = MeasurePower(DIG_CHAN_1,128, 3,   ifFreq);
        //printf("  **** Power = %f\n",   power);


     //   fprintf(thefile, "    FREQ = %f   INULL = %f    QNULL = %f   power = %f   power2 = %f\n", rfFreq, minoffseti, minoffsetq, power1, power);
        //fprintf(stdout, "    FREQ = %f   INULL = %f    QNULL = %f   power = %f   power2 = %f\n", rfFreq, minoffseti, minoffsetq, power1, power);

   //     fflush(thefile);

        double suppression = power1-power;


        DcNull theNull;
        theNull.inull = minoffseti;
        theNull.qnull = minoffsetq;
        newCaltable.Mod.SetDcNull(rfFreq, theNull);

#if 0
        //Tst the get
        DcNull getNull;
        getNull = newCaltable.Mod.GetDcNull(rfFreq, false); //filter not bypassed
        printf("Get  i = %f q = %f  \n", getNull.inull, getNull.qnull);


#endif

        LimitPair suppressionLimit = limitz.GetLimits(1);
        LimitPair inullLimit = limitz.GetLimits(2);
        LimitPair qnullLimit = limitz.GetLimits(3);

        testResult |= DLOG.Value(UTL_VOID, FloatS(suppression), suppressionLimit.low,suppressionLimit.high, "dBc", baseName+"Suppression: Freq "+CONV.FloatToString(FloatS(rfFreq)), "FAIL", UTL_VOID);
        testResult |= DLOG.Value(UTL_VOID, FloatS(minoffseti), inullLimit.low,inullLimit.high, "mV", baseName+"I Null Voltage: Freq "+CONV.FloatToString(FloatS(rfFreq)), "FAIL", UTL_VOID);
        testResult |= DLOG.Value(UTL_VOID, FloatS(minoffsetq), qnullLimit.low,qnullLimit.high, "mV", baseName+"Q Null Voltage: Freq "+CONV.FloatToString(FloatS(rfFreq)), "FAIL", UTL_VOID);


    }

 //   fclose(thefile);
    ////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    //Measure at one frequency with the baseband filter bypassed to get the DC offset due to the filter
    ////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    rfFreq = 2.45GHz;    //Measure the offset
    DcNull filterNull = newCaltable.Mod.GetDcNull(rfFreq, false, sts);// filter not bypassed

    dsa1val = 20.0dB;
    // dsa1val = 0.0dB;
    dsa2val = 10.0;
    // dsa2val = 0.0;
    dsa3val = 0.0;
    RFNH.SetSource(NH_P1, rfFreq, dsa1val, dsa2val, dsa3val, NH_GAIN_GAIN);
    RFNH.SRC.SetBBFilter(false);

    ////////////////////////////////////
    //Setup receiver
    ////////////////////////////////////
    if(rfFreq<200MHz)
    {
        ifFreq = 61MHz;
        RFNH.SetupReceiver(NH_P1, rfFreq, -ifFreq, 0dBm-10dB, true);
    }
    else
    {
        ifFreq = 41MHz;
        RFNH.SetupReceiver(NH_P1, rfFreq, ifFreq, 0dBm-10dB, true);
    }


    RFNH.FEM.SetFeMode(NH_P1, MSR_FE_LPBK);


    double power1 = MeasurePower(DIG_CHAN_1, 1, 1,   ifFreq);
    double power ;

    //printf("Power = %f\n", power);



    RFNH.AWG.ProgramStaticDCRegisters(DAC_I, 0);
    RFNH.AWG.ProgramStaticDCRegisters(DAC_Q, 0);


    double startv = -50mV;
    double stopv = 50mV;
    double stepv = 100uV;
    unsigned num = (unsigned)(((stopv-startv)/stepv))+1  ;
    FloatS1D inull1(num);
    FloatS1D inull2(num);
    FloatS1D inull3(num);
    FloatS1D inull4(num);
    //do I

    double minvaluei = 100.0;
    double minoffseti = 0;
    double minvalueq = 100.0;
    double minoffsetq = 0;
    unsigned i = 0;
    for(double offsetv = startv; offsetv<=stopv; offsetv+=1000uV, i++)
    {
        RFNH.AWG.SetOffsetVoltage(DAC_I,offsetv);
        TIME.Wait(3ms);
        power = MeasurePower(DIG_CHAN_1, 1, 1,   ifFreq);
        // printf(" Offsetv %f  Power = %f\n", offsetv, power);
        inull1[i] = power;
        if(power<minvaluei)
        {
            minvaluei = power;
            minoffseti = offsetv;
        }

    }
    RFNH.AWG.SetOffsetVoltage(DAC_I,minoffseti);
    //PlotConfiguration pconf = PLOT.GetConfigLine();
    //PLOT.Basic("DC Null", "Inull1", "power", inull1, pconf);

    i = 0;
    for(double offsetv = startv; offsetv<=stopv; offsetv+=1000uV, i++)
    {
        RFNH.AWG.SetOffsetVoltage(DAC_Q,offsetv);
        TIME.Wait(3ms);
        power = MeasurePower(DIG_CHAN_1, 1, 1,   ifFreq);
        //printf(" Offsetv %f  Power = %f\n", offsetv, power);
        inull2[i] = power;

        if(power<minvalueq)
        {
            minvalueq = power;
            minoffsetq = offsetv;
        }

    }

    RFNH.AWG.SetOffsetVoltage(DAC_Q,minoffsetq);
    //PLOT.Basic("DC Null", "Inull1", "power2", inull2, pconf);

    startv = minoffseti-8mV;
    stopv = minoffseti+8mV;
    i = 0;
    for(double offsetv = startv; offsetv<=stopv; offsetv+=100uV, i++)
    {
        RFNH.AWG.SetOffsetVoltage(DAC_I,offsetv);
        TIME.Wait(3ms);
        power = MeasurePower(DIG_CHAN_1, 1, 1,   ifFreq);
        //printf(" Offsetv %f  Power = %f\n", offsetv, power);
        inull3[i] = power;
        if(power<minvaluei)
        {
            minvaluei = power;
            minoffseti = offsetv;
        }

    }
    RFNH.AWG.SetOffsetVoltage(DAC_I,minoffseti);

    //PLOT.Basic("DC Null", "Inull1", "power3", inull3, pconf);



    startv = minoffsetq-8mV;
    stopv = minoffsetq+8mV;
    i = 0;
    for(double offsetv = startv; offsetv<=stopv; offsetv+=100uV, i++)
    {
        RFNH.AWG.SetOffsetVoltage(DAC_Q,offsetv);
        TIME.Wait(3ms);
        power = MeasurePower(DIG_CHAN_1, 1, 1,   ifFreq);
        //printf(" Offsetv %f  Power = %f\n", offsetv, power);
        inull4[i] = power;
        if(power<minvalueq)
        {
            minvalueq = power;
            minoffsetq = offsetv;
        }

    }
    RFNH.AWG.SetOffsetVoltage(DAC_Q,minoffsetq);

    //PLOT.Basic("DC Null", "Inull1", "power4", inull4, pconf);




    RFNH.AWG.SetOffsetVoltage(DAC_Q,minoffsetq);
    RFNH.AWG.SetOffsetVoltage(DAC_I,minoffseti);

    power = MeasurePower(DIG_CHAN_1,128, 3,   ifFreq);
    //printf("  **** Power = %f\n",   power);


    //fprintf(thefile, "    FREQ = %f   INULL = %f    QNULL = %f   power = %f   power2 = %f\n", rfFreq, minoffseti, minoffsetq, power1, power);
    //fprintf(stdout, "    FREQ = %f   INULL = %f    QNULL = %f   power = %f   power2 = %f\n", rfFreq, minoffseti, minoffsetq, power1, power);



    double suppression = power1-power;

    double offseti =  minoffseti - filterNull.inull  ;
    double offsetq = minoffsetq - filterNull.qnull  ;
    
        LimitPair suppressionLimit = limitz.GetLimits(1);
        LimitPair inullLimit = limitz.GetLimits(4);
        LimitPair qnullLimit = limitz.GetLimits(5);
        
      
    //  printf("    offset i = %e   offset q = %e\n", offseti, offsetq);
    testResult |= DLOG.Value(UTL_VOID, FloatS(suppression), suppressionLimit.low,suppressionLimit.high, "dBc", baseName+"Filter Bypass Offset Suppression: Freq "+CONV.FloatToString(FloatS(rfFreq)), "FAIL", UTL_VOID);
    testResult |= DLOG.Value(UTL_VOID, FloatS(offseti), inullLimit.low,inullLimit.high, "mV", baseName+"I Null Filter Bypass Offset Voltage", "FAIL", UTL_VOID);
    testResult |= DLOG.Value(UTL_VOID, FloatS(offsetq), qnullLimit.low,qnullLimit.high, "mV", baseName+"Q Null Filter Bypass Offset Voltage", "FAIL", UTL_VOID);




    filterNull.inull = offseti;
    filterNull.qnull = offsetq;
    newCaltable.Mod.SetDcNullFiltBypassOffset( filterNull);


#if 0
    //Tst the get
    DcNull getNull;
    getNull = newCaltable.Mod.GetDcNull(rfFreq, true); //filter  bypassed
    printf("Get  i = %f q = %f  \n", getNull.inull, getNull.qnull);


#endif


    return(testResult);


}  
TMResultM CalibrateModErrors(BoolS reducedFreq, BoolS cellularFreq)
{
    TMResultM testResult = TM_PASS;
    DLOG.Text( "Calibrate Modulator\n" );
//RFNH.DIG.Initialize();
 //RFNH.AWG.Initialize();  //BAAAAD
    
          //Load limit file
    GenericLimits limitz; 
    limitz.LoadLimits((std::string)SYS.GetProgramPath()+"../Limits/ModulatorLimits_ModErrors.txt");
    
    ///////////////////////
    //Get the awg calfactors from the cal table and set them
    //////////////////////
    SetAwgCalfactors();

    //////////////////////////////


    StringS baseName = "SRC MOD: ";


    UnsignedS N = (unsigned)(65536*1.25);   //2;
    UnsignedS SliceN = 16384;
    FloatS1D waveArray(SliceN);
    FloatS1D iarray(N), qarray(N), cplxRef(N);
    FloatS1D iarraySave(N), qarraySave(N);

    //Get Cal Waveform
    StringS FileName = SYS.GetProgramPath() + "../Waves/iarraycal.bin";
    IntS FileHandle = IO.Open (FileName, "r");
    if(FileHandle==0)
    {
        fprintf(stderr, "ERROR! Unable To Open File %s \n, FileName.c_str()" );
    }
    IO.Read (FileHandle,iarray, BIG_ENDIAN_FLOAT);
    IO.Close(FileHandle);

    FileName = SYS.GetProgramPath() + "../Waves/qarraycal.bin";
    FileHandle = IO.Open (FileName, "r");
    if(FileHandle==0)
    {
        fprintf(stderr, "ERROR! Unable To Open File %s \n, FileName.c_str()" );
    }
    IO.Read (FileHandle,qarray, BIG_ENDIAN_FLOAT);
    IO.Close(FileHandle);

    double bandwidthSignal = 24MHz;
    double bandwidthMtone = 34MHz;
    double rfFreq = 2.45GHz;
    double ifFreq = 20MHz;
    double digFs = 40MHz;
    unsigned digN = N;
    double bbFs = 40MHz;
    UnsignedS AVERAGES = 128;  //128;
    UnsignedS size = 16384;
    FloatS1D capCplx(digN*2);

    unsigned SmoothWidth = 1024;
    FloatS1D smoother(SmoothWidth);
    smoother = 1.0/(double)SmoothWidth;

    UnsignedS bin = MD_MATH.BinNumberReal(FloatS(bandwidthSignal/2), bbFs, size);
    UnsignedS binsMtone = MD_MATH.BinNumberReal(FloatS(bandwidthMtone/2), bbFs, size);

    UnsignedS refSize = size;
    UnsignedS refSizeCplx = refSize*2;

    std::vector<double> freqz = newCaltable.BuildFreqList(false, true, true, true, true, true,  reducedFreq, cellularFreq); //TODO:: Need to handle FM differently
    int sts;
    ModCalfactor calf;
    double TotalIqSkew[2];
    TotalIqSkew[0] = 0.0;
    TotalIqSkew[1] = 0.0;
    for(int i =0; i<freqz.size(); i++)
    {
        rfFreq = freqz[i];
        calf.gainImbalance = 0.0;
        calf.gainImbalanceBypass = 0.0;
        calf.iqSkew = 0.0;
        calf.iqSkewBypass = 0.0;
        calf.quadPhaseError = 0.0;
        calf.quadPhaseErrorBypass = 0.0;

        for(int filt = 0; filt<2; filt++)
        {
            baseName = "SRC MOD: ";

            RFNH.SetSource(NH_P1, rfFreq, 25.0, 0.0, 0.0, NH_GAIN_GAIN);
            
			RFNH.AWG.SetAwgMode(DAC_NORMAL);
			RFNH.AWG.PlayWaveform(iarray, qarray, bbFs, 0);
            if(filt==1)    //Filter bypass
            {
                RFNH.SRC.SetBBFilter(false);
                DcNull nullz =  newCaltable.Mod.GetDcNull(rfFreq, true, sts);
                RFNH.AWG.SetOffsetVoltage(DAC_I, nullz.inull );
                RFNH.AWG.SetOffsetVoltage(DAC_Q, nullz.qnull );
            } else
            {
                RFNH.SRC.SetBBFilter(true);
                DcNull nullz =  newCaltable.Mod.GetDcNull(rfFreq, false, sts);
                RFNH.AWG.SetOffsetVoltage(DAC_I, nullz.inull );
                RFNH.AWG.SetOffsetVoltage(DAC_Q, nullz.qnull );
            }

            RFNH.SetupReceiver(NH_P1, rfFreq, ifFreq, 0dBm-10dB, true);
            RFNH.FEM.SetFeMode(NH_P1, MSR_FE_LPBK);

            iarraySave = iarray;
            qarraySave = qarray;

            FloatS iqSkew=0.0;
            FloatS iqSkewAccum  = 0.0;
            FloatS quadErrDeg  =0.0;
            FloatS magImb = 1.0;
            double loopz = 0;
            for(unsigned loop =0; loop<3; loop++)
            {
                RFNH.AWG.QuadraturePhaseCorrection(quadErrDeg );
                RFNH.AWG.GainImbalanceCorrection( (magImb) );

                TIME.Wait(10ms);
                RFNH.DIG.StartDigitizer(digFs, digN, AVERAGES, ifFreq, DIG_FREQ_IF, 0.0);

                TIME.Wait((1/digFs)*digN*AVERAGES*2);

                RFNH.DIG.ReadWaveform( DIG_CHAN_1, digN*2, capCplx);
                capCplx*=2.0; //DDC is used

                //PLOT.Basic("ModErrors", "CAP", "capCplx", capCplx, pconf);

                MD_MATH.InterleaveComplex(iarray, qarray, cplxRef);

                FloatS1D envelopeCap(digN);
                FloatS1D envelopeRef(digN);

                MD_MATH.Envelope(capCplx, envelopeCap);
                MD_MATH.Envelope(cplxRef, envelopeRef);

                FloatS1D a(digN), b(digN), c(digN);
                a = MATH.FFT(envelopeCap);
                b = MATH.FFT(envelopeRef);
                VP.Neg(b.Slice(1, digN-1), 2, c.Slice(1, digN-1), 2, digN/2 -1);
                b=MATH.ComplexMultiply(a, c);
                a = MATH.InverseFFT(b);
                FloatS1D xt(4);
                xt = MATH.Xtrm(a);

                UnsignedS idx= UnsignedS((unsigned)xt[1]);

                VP.PickElements(envelopeCap, idx, 1, digN-1, c, 0, 1, digN);
                envelopeCap = c;

                //PLOT.Basic("ModErrors", "Correl", "c", a, pconf);
                //PLOT.Basic("ModErrors", "CAPe", "env", envelopeCap, pconf);
                //PLOT.Basic("ModErrors", "CAPe", "envRef", envelopeRef, pconf);

                FloatS1D capCplxAlign(digN*2);
                VP.PickElements(capCplx, idx*2, 1, digN*2-1, capCplxAlign, 0, 1, digN*2);

                //PLOT.Basic("ModErrors", "CAPa", "capCplxAlign", capCplxAlign, pconf);
                //PLOT.Basic("ModErrors", "CAPa", "capREf", cplxRef, pconf);

                //Slice it
                FloatS1D capAllI(refSizeCplx);
                FloatS1D capAllQ(refSizeCplx);
                FloatS1D capAllIRef(refSizeCplx);
                FloatS1D capAllQRef(refSizeCplx);

                capAllI = capCplxAlign.Slice(refSizeCplx/2, refSizeCplx/2 + refSizeCplx -1);
                capAllQ = capCplxAlign.Slice((refSizeCplx/2)+refSizeCplx*2, (refSizeCplx/2 + refSizeCplx -1)+refSizeCplx*2);
                capAllIRef = cplxRef.Slice(refSizeCplx/2, refSizeCplx/2 + refSizeCplx -1);
                capAllQRef = cplxRef.Slice((refSizeCplx/2)+refSizeCplx*2, (refSizeCplx/2 + refSizeCplx -1)+refSizeCplx*2);

                capAllI[0] = 0.0000000001nV;
                capAllI[1] = 0.0000000001nV;
                capAllQ[0] = 0.0000000001nV;
                capAllQ[1] = 0.0000000001nV;

                capAllIRef[0] = 0.0000000001nV;
                capAllIRef[1] = 0.0000000001nV;
                capAllQRef[0] = 0.0000000001nV;
                capAllQRef[1] = 0.0000000001nV;

                FloatS1D fdI(refSizeCplx);
                FloatS1D fdQ(refSizeCplx);
                FloatS1D cd(refSizeCplx);
                FloatS1D fdIref(refSizeCplx);
                FloatS1D fdQref(refSizeCplx);
                FloatS1D cdref(refSizeCplx);

                fdI = MATH.ComplexFFT(capAllI);
                fdQ = MATH.ComplexFFT(capAllQ);

                fdIref = MATH.ComplexFFT(capAllIRef);
                fdQref = MATH.ComplexFFT(capAllQRef);

                //   FloatS1D equalizer = MATH.ComplexDivide(fdIref, fdI);


                FloatS1D envI(refSize);
                FloatS1D envQ(refSize);
                MD_MATH.Envelope(fdI, envI);
                MD_MATH.Envelope(fdQ, envQ);

                cd = MATH.ComplexDivide(fdI, fdQ);
                cdref = MATH.ComplexDivide(fdIref, fdQref);

                FloatS1D mag(refSize);
                FloatS1D phaze(refSize);
                FloatS1D phazeref(refSize);

                MD_MATH.Envelope(cd, mag);
                FloatS magtemp = MATH.Average(mag.Slice(1, bin));
                magImb *= MATH.Average(mag.Slice(1, bin)); //Multiply Q by this value to align with I

                //PLOT.Basic("ModErrors", "mag", "magg", mag, pconf);
                // printf("Average Gain Imbalance = %f\n", magImb.GetScalarValue());

                MD_MATH.PhaseProfile(cd, PHASE_DEG, phaze);
                MD_MATH.PhaseProfile(cdref, PHASE_DEG, phazeref);

                FloatS slope, intercept;

                //PLOT.Basic("ModErrors", "phase", "phaze", phaze, pconf);
                //    PLOT.Basic("ModErrors", "phase", "phazeref", phazeref, pconf);
                // PLOT.Basic("ModErrors", "phase", "phase", zRamp2, pconf);

				FloatS1D zeRamp(phaze.GetSize());
                FloatS1D smoothArray(phaze.GetSize());
                FloatS1D smoothDelay(phaze.GetSize());
                VP.GenerateRamp(FloatS(0), FloatS(1.0), zeRamp, 1, zeRamp.GetSize());


                MD_MATH.LeastSquaresFit(phaze.Slice(1, bin-1), zeRamp.Slice(1, bin-1), slope, intercept);

                zeRamp*=slope;
                zeRamp+=intercept;
                //PLOT.Basic("ModErrors", "phase", "ramp", zeRamp, pconf);

                while(intercept>180.0)
                    intercept-=180.0;
                while(intercept<-180.0)
                    intercept+=180.0;

                quadErrDeg+= intercept;
                //iqSkew+= MATH.Rad(slope)/((digFs/(double)refSize)*2.0*M_PI);

                smoothArray = MATH.FirFilter(phaze, smoother);
                // VP.PickElements(smoothArray, SmoothWidth-1, 1, phaze.GetSize()-1, smoothDelay, 0, 1, phaze.GetSize());
                smoothDelay = smoothArray;
                VP.GenerateRamp(FloatS(0), FloatS(1.0), zeRamp, 1, zeRamp.GetSize());

                MD_MATH.LeastSquaresFit(smoothArray.Slice(SmoothWidth, bin+SmoothWidth), zeRamp.Slice(SmoothWidth, bin+SmoothWidth), slope, intercept);
                zeRamp*=slope;
                zeRamp+=intercept;
                //PLOT.Basic("ModErrors", "phase", "phazeSmooth", smoothDelay, pconf);
                //PLOT.Basic("ModErrors", "phase", "phazeSmoothzramp", zeRamp, pconf);

				iqSkew+= MATH.Rad(slope)/((digFs/(double)refSize)*2.0*M_PI);
                //  printf("%f     %f      %f      %f\n", rfFreq, magImb.GetScalarValue(), quadErrDeg.GetScalarValue(), iqSkew.GetScalarValue()/1e-12);

                //  printf("Quadrature Error = %fdeg\n", intercept.GetScalarValue());
                //printf("IQ Skew = %fps\n", iqSkew.GetScalarValue()/1e-12);
                loopz+=1.0;
            }
            iqSkew/=FloatS(loopz);
            TotalIqSkew[filt] +=iqSkew;
            if(filt == 1)
            {
                baseName+=" Filter Bypass: ";
                calf.gainImbalanceBypass = magImb;
                calf.quadPhaseErrorBypass = quadErrDeg;
                calf.iqSkewBypass = iqSkew;
            }
            else
            {
                calf.gainImbalance = magImb;
                calf.quadPhaseError = quadErrDeg;
                calf.iqSkew = iqSkew;
            }
            
            LimitPair GainImbalanceLimit = limitz.GetLimits(1);
            LimitPair QuadPhaseLimit = limitz.GetLimits(2);
            LimitPair SkewLimit = limitz.GetLimits(3);
            
            testResult |= DLOG.Value(UTL_VOID, MATH.Log(magImb)*20.0, GainImbalanceLimit.low,GainImbalanceLimit.high, "dB", baseName+"IQ Gain Imbalance: Freq "+CONV.FloatToString(FloatS(rfFreq)), "FAIL", UTL_VOID);
            testResult |= DLOG.Value(UTL_VOID, quadErrDeg, QuadPhaseLimit.low,QuadPhaseLimit.high, "deg", baseName+"IQ Quadrature Phase Error: Freq "+CONV.FloatToString(FloatS(rfFreq)), "FAIL", UTL_VOID);
            testResult |= DLOG.Value(UTL_VOID, iqSkew, SkewLimit.low,SkewLimit.high, "ps", baseName+"IQ Skew: Freq "+CONV.FloatToString(FloatS(rfFreq)), "FAIL", UTL_VOID);
        }
        newCaltable.Mod.SetModCalfactor(rfFreq,calf);
        // printf("%f     %f      %f      %f\n", rfFreq, magImb.GetScalarValue(), quadErrDeg.GetScalarValue(), iqSkew.GetScalarValue()/1e-12);
    }
    TotalIqSkew[0]/=freqz.size();
    TotalIqSkew[1]/=freqz.size();

    // printf("Iq Skew Average = %f    %f\n", TotalIqSkew[0]/1e-12, TotalIqSkew[1]/1e-12);

    newCaltable.Mod.ComputeAverageIqSkew();
    double iqSkew50 = newCaltable.Mod.GetAvgIqSkew(false);
    double iqSkewBypass = newCaltable.Mod.GetAvgIqSkew(true);

    DEBUGGIN printf("Iq Skew Average Caltable = %f    %f\n", iqSkew50/1e-12, iqSkewBypass/1e-12);

    baseName = "SRC MOD: ";
    
    LimitPair SkewLimit = limitz.GetLimits(3);
            
    testResult |= DLOG.Value(UTL_VOID, FloatS(iqSkew50), SkewLimit.low,SkewLimit.high, "ps", baseName+"IQ Skew Average", "FAIL", UTL_VOID);
    testResult |= DLOG.Value(UTL_VOID, FloatS(iqSkewBypass), SkewLimit.low,SkewLimit.high, "ps", baseName+"IQ Skew Average: Filter Bypass", "FAIL", UTL_VOID);


    return(testResult);
}
 
TMResultM CalibrateModErrorsDebug(BoolS reducedFreq, BoolS cellularFreq)
{
    TMResultM testResult = TM_PASS;
    DLOG.Text( "Calibrate Modulator\n" );

FloatS1D zeroArray(8192, 0);

 RFNH.AWG.PlayWaveform(zeroArray, zeroArray, 160MHz, 0);

     RFNH.AWG.SetupDac(DAC_NORMAL);   //Put the DAC in normal AWG mode
    RFNH.AWG.Connect(DAC_SRC);
    
    ///////////////////////
    //Get the awg calfactors from the cal table and set them
    //////////////////////
    SetAwgCalfactors();

    //////////////////////////////


    StringS baseName = "SRC MOD: ";


    UnsignedS N = (unsigned)(65536*1.25);   //2;
    UnsignedS SliceN = 16384;
    FloatS1D waveArray(SliceN);
    FloatS1D iarray(N), qarray(N), cplxRef(N);
    FloatS1D iarraySave(N), qarraySave(N);

    //Get Cal Waveform
    StringS FileName = SYS.GetProgramPath() + "../Waves/iarraycal.bin";
    IntS FileHandle = IO.Open (FileName, "r");
    if(FileHandle==0)
    {
        fprintf(stderr, "ERROR! Unable To Open File %s \n, FileName.c_str()" );
    }
    IO.Read (FileHandle,iarray, BIG_ENDIAN_FLOAT);
    IO.Close(FileHandle);

    FileName = SYS.GetProgramPath() + "../Waves/qarraycal.bin";
    FileHandle = IO.Open (FileName, "r");
    if(FileHandle==0)
    {
        fprintf(stderr, "ERROR! Unable To Open File %s \n, FileName.c_str()" );
    }
    IO.Read (FileHandle,qarray, BIG_ENDIAN_FLOAT);
    IO.Close(FileHandle);

    double bandwidthSignal = 24MHz;
    double bandwidthMtone = 34MHz;
    double rfFreq = 2.45GHz;
    double ifFreq = 20MHz;
    double digFs = 40MHz;
    unsigned digN = N;
    double bbFs = 40MHz;
    UnsignedS AVERAGES = 128;  //128;
    UnsignedS size = 16384;
    FloatS1D capCplx(digN*2);

    unsigned SmoothWidth = 1024;
    FloatS1D smoother(SmoothWidth);
    smoother = 1.0/(double)SmoothWidth;

    UnsignedS bin = MD_MATH.BinNumberReal(FloatS(bandwidthSignal/2), bbFs, size);
    UnsignedS binsMtone = MD_MATH.BinNumberReal(FloatS(bandwidthMtone/2), bbFs, size);



    //PLOT.Basic("ModErrors", "IQ", "I", iarray, pconf);
    //PLOT.Basic("ModErrors", "IQ", "Q", qarray, pconf);


    UnsignedS refSize = size;
    UnsignedS refSizeCplx = refSize*2;

    std::vector<double> freqz = newCaltable.BuildFreqList(false, true, true, true, true, true,  reducedFreq, cellularFreq); //TODO:: Need to handle FM differently
    // std::vector<double> freqz = newCaltable.BuildFreqList(true, false,false, false, false, false);
      freqz.clear();
      freqz.push_back(1710MHz);
    int sts;
    ModCalfactor calf;
    double TotalIqSkew[2];
    TotalIqSkew[0] = 0.0;
    TotalIqSkew[1] = 0.0;
    for(int i =0; i<freqz.size(); i++)
    {
        rfFreq = freqz[i];
        calf.gainImbalance = 0.0;
        calf.gainImbalanceBypass = 0.0;
        calf.iqSkew = 0.0;
        calf.iqSkewBypass = 0.0;
        calf.quadPhaseError = 0.0;
        calf.quadPhaseErrorBypass = 0.0;

        for(int filt = 0; filt<1; filt++)
            // for(int filt = 0; filt<1; filt++)
        {

            baseName = "SRC MOD: ";

            RFNH.SetSource(NH_P1, rfFreq, 25.0, 0.0, 0.0, NH_GAIN_GAIN);
            RFNH.SetSource(NH_P1, rfFreq, 25.0, 0.0, 0.0, NH_GAIN_GAIN);
            RFNH.SetSource(NH_P1, rfFreq, 25.0, 0.0, 0.0, NH_GAIN_GAIN);
            RFNH.SetSource(NH_P1, rfFreq, 25.0, 0.0, 0.0, NH_GAIN_GAIN);
            RFNH.SetSource(NH_P1, rfFreq, 25.0, 0.0, 0.0, NH_GAIN_GAIN);
            RFNH.SetSource(NH_P1, rfFreq, 25.0, 0.0, 0.0, NH_GAIN_GAIN);
          
            if(filt==1)    //Filter bypass
            {
                RFNH.SRC.SetBBFilter(false);
                DcNull nullz =  newCaltable.Mod.GetDcNull(rfFreq, true, sts);
                RFNH.AWG.SetOffsetVoltage(DAC_I, nullz.inull );
                RFNH.AWG.SetOffsetVoltage(DAC_Q, nullz.qnull );
            } else
            {
                RFNH.SRC.SetBBFilter(true);
                DcNull nullz =  newCaltable.Mod.GetDcNull(rfFreq, false, sts);
                RFNH.AWG.SetOffsetVoltage(DAC_I, nullz.inull );
                RFNH.AWG.SetOffsetVoltage(DAC_Q, nullz.qnull );
            }



            RFNH.SetupReceiver(NH_P1, rfFreq, ifFreq, 0dBm-10dB, true);
            RFNH.FEM.SetFeMode(NH_P1, MSR_FE_LPBK);
 
            RFNH.AWG.SetAwgMode(DAC_NORMAL);
            RFNH.AWG.PlayWaveform(iarray, qarray, bbFs, 0);
            iarraySave = iarray;
            qarraySave = qarray;
 RFNH.AWG.QuadraturePhaseCorrection(0.0 );
         RFNH.AWG.GainImbalanceCorrection( (1.0) );
            FloatS iqSkew=0.0;
            FloatS iqSkewAccum  = 0.0;
            FloatS quadErrDeg  =0.0;
            FloatS magImb = 1.0;
            double loopz = 0;
            for(unsigned loop =0; loop<1; loop++)
            {
                TIME.Wait(10ms);
                RFNH.DIG.StartDigitizer(digFs, digN, AVERAGES, ifFreq, DIG_FREQ_IF, 0.0);

                TIME.Wait((1/digFs)*digN*AVERAGES*2);

                RFNH.DIG.ReadWaveform( DIG_CHAN_1, digN*2, capCplx);
                capCplx*=2.0; //DDC is used


                //PLOT.Basic("ModErrors"+CONV.IntToString(filt), "CAP", "capCplx", capCplx, pconf);

                MD_MATH.InterleaveComplex(iarray, qarray, cplxRef);

                FloatS1D envelopeCap(digN);
                FloatS1D envelopeRef(digN);

                MD_MATH.Envelope(capCplx, envelopeCap);
                MD_MATH.Envelope(cplxRef, envelopeRef);



                FloatS1D a(digN), b(digN), c(digN);
                a = MATH.FFT(envelopeCap);
                b = MATH.FFT(envelopeRef);
                VP.Neg(b.Slice(1, digN-1), 2, c.Slice(1, digN-1), 2, digN/2 -1);
                b=MATH.ComplexMultiply(a, c);
                a = MATH.InverseFFT(b);
                FloatS1D xt(4);
                xt = MATH.Xtrm(a);
				//printf("Correl Peak = %f\n", xt[0]);
                UnsignedS idx= UnsignedS((unsigned)xt[1]);

                VP.PickElements(envelopeCap, idx, 1, digN-1, c, 0, 1, digN);
                envelopeCap = c;

                //PLOT.Basic("ModErrors"+CONV.IntToString(filt), "Correl", "c", a, pconf);
                //PLOT.Basic("ModErrors"+CONV.IntToString(filt), "CAPe", "env", envelopeCap, pconf);
               // PLOT.Basic("ModErrors"+CONV.IntToString(filt), "CAPe", "envRef", envelopeRef, pconf);


                FloatS1D capCplxAlign(digN*2);
                VP.PickElements(capCplx, idx*2, 1, digN*2-1, capCplxAlign, 0, 1, digN*2);

                //PLOT.Basic("ModErrors"+CONV.IntToString(filt), "CAPa", "capCplxAlign", capCplxAlign, pconf);
                //PLOT.Basic("ModErrors"+CONV.IntToString(filt), "CAPa", "capREf", cplxRef, pconf);


                //Slice it
                FloatS1D capAllI(refSizeCplx);
                FloatS1D capAllQ(refSizeCplx);
                FloatS1D capAllIRef(refSizeCplx);
                FloatS1D capAllQRef(refSizeCplx);

                capAllI = capCplxAlign.Slice(refSizeCplx/2, refSizeCplx/2 + refSizeCplx -1);
                capAllQ = capCplxAlign.Slice((refSizeCplx/2)+refSizeCplx*2, (refSizeCplx/2 + refSizeCplx -1)+refSizeCplx*2);
                capAllIRef = cplxRef.Slice(refSizeCplx/2, refSizeCplx/2 + refSizeCplx -1);
                capAllQRef = cplxRef.Slice((refSizeCplx/2)+refSizeCplx*2, (refSizeCplx/2 + refSizeCplx -1)+refSizeCplx*2);

                capAllI[0] = 0.0000000001nV;
                capAllI[1] = 0.0000000001nV;
                capAllQ[0] = 0.0000000001nV;
                capAllQ[1] = 0.0000000001nV;

                capAllIRef[0] = 0.0000000001nV;
                capAllIRef[1] = 0.0000000001nV;
                capAllQRef[0] = 0.0000000001nV;
                capAllQRef[1] = 0.0000000001nV;

                FloatS1D fdI(refSizeCplx);
                FloatS1D fdQ(refSizeCplx);
                FloatS1D cd(refSizeCplx);
                FloatS1D fdIref(refSizeCplx);
                FloatS1D fdQref(refSizeCplx);
                FloatS1D cdref(refSizeCplx);

                fdI = MATH.ComplexFFT(capAllI);
                fdQ = MATH.ComplexFFT(capAllQ);

                fdIref = MATH.ComplexFFT(capAllIRef);
                fdQref = MATH.ComplexFFT(capAllQRef);

                //   FloatS1D equalizer = MATH.ComplexDivide(fdIref, fdI);


                FloatS1D envI(refSize);
                FloatS1D envQ(refSize);
                MD_MATH.Envelope(fdI, envI);
                MD_MATH.Envelope(fdQ, envQ);

                //PLOT.Basic("Jamesdebug"+CONV.IntToString(filt), "envelopes", "envI", envI, pconf);
                //PLOT.Basic("Jamesdebug"+CONV.IntToString(filt), "envelopes", "envQ", envQ, pconf);

                cd = MATH.ComplexDivide(fdI, fdQ);
                cdref = MATH.ComplexDivide(fdIref, fdQref);

                FloatS1D mag(refSize);
                FloatS1D phaze(refSize);
                FloatS1D phazeref(refSize);

                MD_MATH.Envelope(cd, mag);
                FloatS magtemp = MATH.Average(mag.Slice(1, bin));
                magImb *= MATH.Average(mag.Slice(1, bin)); //Multiply Q by this value to align with I

                //PLOT.Basic("ModErrors"+CONV.IntToString(filt), "mag", "magg", mag, pconf);
                // printf("Average Gain Imbalance = %f\n", magImb.GetScalarValue());

                MD_MATH.PhaseProfile(cd, PHASE_DEG, phaze);
                MD_MATH.PhaseProfile(cdref, PHASE_DEG, phazeref);

                FloatS slope, intercept;

                //PLOT.Basic("ModErrors"+CONV.IntToString(filt), "phase", "phaze", phaze, pconf);
                //    PLOT.Basic("ModErrors", "phase", "phazeref", phazeref, pconf);
                // PLOT.Basic("ModErrors", "phase", "phase", zRamp2, pconf);

                FloatS1D zeRamp(phaze.GetSize());
                FloatS1D smoothArray(phaze.GetSize());
                FloatS1D smoothDelay(phaze.GetSize());
                VP.GenerateRamp(FloatS(0), FloatS(1.0), zeRamp, 1, zeRamp.GetSize());


                MD_MATH.LeastSquaresFit(phaze.Slice(1, bin-1), zeRamp.Slice(1, bin-1), slope, intercept);

                zeRamp*=slope;
                zeRamp+=intercept;
                //PLOT.Basic("ModErrors"+CONV.IntToString(filt), "phase", "ramp", zeRamp, pconf);

                while(intercept>180.0)
                    intercept-=180.0;
                while(intercept<-180.0)
                    intercept+=180.0;

                quadErrDeg+= intercept;
                //iqSkew+= MATH.Rad(slope)/((digFs/(double)refSize)*2.0*M_PI);

                smoothArray = MATH.FirFilter(phaze, smoother);
                // VP.PickElements(smoothArray, SmoothWidth-1, 1, phaze.GetSize()-1, smoothDelay, 0, 1, phaze.GetSize());
                smoothDelay = smoothArray;
                VP.GenerateRamp(FloatS(0), FloatS(1.0), zeRamp, 1, zeRamp.GetSize());

                MD_MATH.LeastSquaresFit(smoothArray.Slice(SmoothWidth, bin+SmoothWidth), zeRamp.Slice(SmoothWidth, bin+SmoothWidth), slope, intercept);
                zeRamp*=slope;
                zeRamp+=intercept;
                //PLOT.Basic("ModErrors"+CONV.IntToString(filt), "phase", "phazeSmooth", smoothDelay, pconf);
                //PLOT.Basic("ModErrors"+CONV.IntToString(filt), "phase", "phazeSmoothzramp", zeRamp, pconf);

				iqSkew+= MATH.Rad(slope)/((digFs/(double)refSize)*2.0*M_PI);
                //printf("%f     %f      %f      %f\n", rfFreq, magImb.GetScalarValue(), quadErrDeg.GetScalarValue(), iqSkew.GetScalarValue()/1e-12);

				//printf("Quadrature Error = %fdeg\n", intercept.GetScalarValue());
				//printf("IQ Skew = %fps\n", iqSkew.GetScalarValue()/1e-12);
                loopz+=1.0;
            }
            iqSkew/=FloatS(loopz);
            TotalIqSkew[filt] +=iqSkew;
            if(filt == 1)
            {
                baseName+=" Filter Bypass: ";
                calf.gainImbalanceBypass = magImb;
                calf.quadPhaseErrorBypass = quadErrDeg;
                calf.iqSkewBypass = iqSkew;
            }
            else
            {
                calf.gainImbalance = magImb;
                calf.quadPhaseError = quadErrDeg;
                calf.iqSkew = iqSkew;
            }
            testResult |= DLOG.Value(UTL_VOID, MATH.Log(magImb)*20.0, -1.0,1.0, "dB", baseName+"IQ Gain Imbalance: Freq "+CONV.FloatToString(FloatS(rfFreq)), "FAIL", UTL_VOID);
            testResult |= DLOG.Value(UTL_VOID, quadErrDeg, -15.0,15.0, "deg", baseName+"IQ Quadrature Phase Error: Freq "+CONV.FloatToString(FloatS(rfFreq)), "FAIL", UTL_VOID);
            //testResult |= DLOG.Value(UTL_VOID, iqSkew, -400.0ps,400.0ps, "ps", baseName+"IQ Skew: Freq "+CONV.FloatToString(FloatS(rfFreq)), "FAIL", UTL_VOID);
            testResult |= DLOG.Value(UTL_VOID, iqSkew, -120.0ps,-60.0ps, "ps", baseName+"IQ Skew: Freq "+CONV.FloatToString(FloatS(rfFreq)), "FAIL", UTL_VOID);

        if(testResult == TM_FAIL)
            TIME.Wait(10ms);


        }
        newCaltable.Mod.SetModCalfactor(rfFreq,calf);
        // printf("%f     %f      %f      %f\n", rfFreq, magImb.GetScalarValue(), quadErrDeg.GetScalarValue(), iqSkew.GetScalarValue()/1e-12);
    }
    TotalIqSkew[0]/=freqz.size();
    TotalIqSkew[1]/=freqz.size();

    // printf("Iq Skew Average = %f    %f\n", TotalIqSkew[0]/1e-12, TotalIqSkew[1]/1e-12);

    newCaltable.Mod.ComputeAverageIqSkew();
    double iqSkew50 = newCaltable.Mod.GetAvgIqSkew(false);
    double iqSkewBypass = newCaltable.Mod.GetAvgIqSkew(true);

    DEBUGGIN printf("Iq Skew Average Caltable = %f    %f\n", iqSkew50/1e-12, iqSkewBypass/1e-12);

    baseName = "SRC MOD: ";

    testResult |= DLOG.Value(UTL_VOID, FloatS(iqSkew50), -400.0ps,400.0ps, "ps", baseName+"IQ Skew Average", "FAIL", UTL_VOID);
    testResult |= DLOG.Value(UTL_VOID, FloatS(iqSkewBypass), -400.0ps,400.0ps, "ps", baseName+"IQ Skew Average: Filter Bypass", "FAIL", UTL_VOID);


    return(testResult);
}
TMResultM DebugModErrors( )
{
    TMResultM testResult = TM_PASS;
    DLOG.Text( "Calibrate Modulator\n" );
 

    StringS baseName = "SRC MOD: ";


    UnsignedS N = (unsigned)(65536*1.25);   //2;
    UnsignedS SliceN = 16384;
    FloatS1D waveArray(SliceN);
    FloatS1D iarray(N), qarray(N), cplxRef(N);
    FloatS1D iarraySave(N), qarraySave(N);

    //Get Cal Waveform
    StringS FileName = SYS.GetProgramPath() + "../Waves/iarraycal.bin";
    IntS FileHandle = IO.Open (FileName, "r");
    if(FileHandle==0)
    {
        fprintf(stderr, "ERROR! Unable To Open File %s \n, FileName.c_str()" );
    }
    IO.Read (FileHandle,iarray, BIG_ENDIAN_FLOAT);
    IO.Close(FileHandle);

    FileName = SYS.GetProgramPath() + "../Waves/qarraycal.bin";
    FileHandle = IO.Open (FileName, "r");
    if(FileHandle==0)
    {
        fprintf(stderr, "ERROR! Unable To Open File %s \n, FileName.c_str()" );
    }
    IO.Read (FileHandle,qarray, BIG_ENDIAN_FLOAT);
    IO.Close(FileHandle);

 
    //PlotConfiguration pconf = PLOT.GetConfigLine();
 
    //PLOT.Basic("ModErrors", "IQnew", "Qmod", qarray, pconf);

    double bandwidthSignal = 24MHz;
    double bandwidthMtone = 34MHz;
    double rfFreq = 2.45GHz;
    double ifFreq = 20MHz;
    double digFs = 40MHz;
    unsigned digN = N;
    double bbFs = 40MHz;
    UnsignedS AVERAGES = 128;  //128;
    UnsignedS size = 16384;
    FloatS1D capCplx(digN*2);

    unsigned SmoothWidth = 1024;
    FloatS1D smoother(SmoothWidth);
    // FloatS1D smootherDelay(SmoothWidth);
    smoother = 1.0/(double)SmoothWidth;

    UnsignedS bin = MD_MATH.BinNumberReal(FloatS(bandwidthSignal/2), bbFs, size);
    UnsignedS binsMtone = MD_MATH.BinNumberReal(FloatS(bandwidthMtone/2), bbFs, size);



    //PLOT.Basic("ModErrors", "IQ", "I", iarray, pconf);
    //PLOT.Basic("ModErrors", "IQ", "Q", qarray, pconf);


    UnsignedS refSize = size;
    UnsignedS refSizeCplx = refSize*2;

  
    int sts;
    ModCalfactor calf;
    double TotalIqSkew[2];
    TotalIqSkew[0] = 0.0;
    TotalIqSkew[1] = 0.0;
    FloatS magImb,quadErrDeg, iqSkew; 
             FloatS1D noize(iarray.GetSize());
             MD_MATH.GaussianNoise(0.0, 0.01, noize);
    MD_MATH.GaussianNoise(0.0, 0.01, noize);
 MD_MATH.QuadraturePhaseCorrection(iarray, qarray, 20.0);
 MD_MATH.InterleaveComplex(iarray, qarray, capCplx);
	//PLOT.Basic("ModErrors" , "CAP", "capCplx", capCplx, pconf);

                MD_MATH.InterleaveComplex(iarray, qarray, cplxRef);

                FloatS1D envelopeCap(digN);
                FloatS1D envelopeRef(digN);

                MD_MATH.Envelope(capCplx, envelopeCap);
                MD_MATH.Envelope(cplxRef, envelopeRef);

                FloatS1D a(digN), b(digN), c(digN);
                a = MATH.FFT(envelopeCap);
                b = MATH.FFT(envelopeRef);
                VP.Neg(b.Slice(1, digN-1), 2, c.Slice(1, digN-1), 2, digN/2 -1);
                b=MATH.ComplexMultiply(a, c);
                a = MATH.InverseFFT(b);
                FloatS1D xt(4);
                xt = MATH.Xtrm(a);
	//printf("Correl Peak = %f\n", xt[0]);
                UnsignedS idx= UnsignedS((unsigned)xt[1]);

                VP.PickElements(envelopeCap, idx, 1, digN-1, c, 0, 1, digN);
                envelopeCap = c;

	//PLOT.Basic("ModErrors" , "Correl", "c", a, pconf);
	//PLOT.Basic("ModErrors" , "CAPe", "env", envelopeCap, pconf);
	//PLOT.Basic("ModErrors" , "CAPe", "envRef", envelopeRef, pconf);


                FloatS1D capCplxAlign(digN*2);
                VP.PickElements(capCplx, idx*2, 1, digN*2-1, capCplxAlign, 0, 1, digN*2);

	//PLOT.Basic("ModErrors" , "CAPa", "capCplxAlign", capCplxAlign, pconf);
	//PLOT.Basic("ModErrors" , "CAPa", "capREf", cplxRef, pconf);


                //Slice it
                FloatS1D capAllI(refSizeCplx);
                FloatS1D capAllQ(refSizeCplx);
                FloatS1D capAllIRef(refSizeCplx);
                FloatS1D capAllQRef(refSizeCplx);

                capAllI = capCplxAlign.Slice(refSizeCplx/2, refSizeCplx/2 + refSizeCplx -1);
                capAllQ = capCplxAlign.Slice((refSizeCplx/2)+refSizeCplx*2, (refSizeCplx/2 + refSizeCplx -1)+refSizeCplx*2);
                capAllIRef = cplxRef.Slice(refSizeCplx/2, refSizeCplx/2 + refSizeCplx -1);
                capAllQRef = cplxRef.Slice((refSizeCplx/2)+refSizeCplx*2, (refSizeCplx/2 + refSizeCplx -1)+refSizeCplx*2);

                capAllI[0] = 0.0000000001nV;
                capAllI[1] = 0.0000000001nV;
                capAllQ[0] = 0.0000000001nV;
                capAllQ[1] = 0.0000000001nV;

                capAllIRef[0] = 0.0000000001nV;
                capAllIRef[1] = 0.0000000001nV;
                capAllQRef[0] = 0.0000000001nV;
                capAllQRef[1] = 0.0000000001nV;

                FloatS1D fdI(refSizeCplx);
                FloatS1D fdQ(refSizeCplx);
                FloatS1D cd(refSizeCplx);
                FloatS1D fdIref(refSizeCplx);
                FloatS1D fdQref(refSizeCplx);
                FloatS1D cdref(refSizeCplx);

                fdI = MATH.ComplexFFT(capAllI);
                fdQ = MATH.ComplexFFT(capAllQ);

                fdIref = MATH.ComplexFFT(capAllIRef);
                fdQref = MATH.ComplexFFT(capAllQRef);

                //   FloatS1D equalizer = MATH.ComplexDivide(fdIref, fdI);


                FloatS1D envI(refSize);
                FloatS1D envQ(refSize);
                MD_MATH.Envelope(fdI, envI);
                MD_MATH.Envelope(fdQ, envQ);

	//PLOT.Basic("Jamesdebug" , "envelopes", "envI", envI, pconf);
	//PLOT.Basic("Jamesdebug" , "envelopes", "envQ", envQ, pconf);

                cd = MATH.ComplexDivide(fdI, fdQ);
                cdref = MATH.ComplexDivide(fdIref, fdQref);

                FloatS1D mag(refSize);
                FloatS1D phaze(refSize);
                FloatS1D phazeref(refSize);

                MD_MATH.Envelope(cd, mag);
                FloatS magtemp = MATH.Average(mag.Slice(1, bin));
// printf("Mag Temp = %f\n", magtemp.GetScalarValue());
                magImb *= MATH.Average(mag.Slice(1, bin)); //Multiply Q by this value to align with I

	//PLOT.Basic("ModErrors" , "mag", "magg", mag, pconf);
                // printf("Average Gain Imbalance = %f\n", magImb.GetScalarValue());

                MD_MATH.PhaseProfile(cd, PHASE_DEG, phaze);
                MD_MATH.PhaseProfile(cdref, PHASE_DEG, phazeref);

                FloatS slope, intercept;

	//PLOT.Basic("ModErrors" , "phase", "phaze", phaze, pconf);
                //    PLOT.Basic("ModErrors", "phase", "phazeref", phazeref, pconf);
                // PLOT.Basic("ModErrors", "phase", "phase", zRamp2, pconf);

                FloatS1D zeRamp(phaze.GetSize());
                FloatS1D smoothArray(phaze.GetSize());
                FloatS1D smoothDelay(phaze.GetSize());
                VP.GenerateRamp(FloatS(0), FloatS(1.0), zeRamp, 1, zeRamp.GetSize());


                MD_MATH.LeastSquaresFit(phaze.Slice(1, bin-1), zeRamp.Slice(1, bin-1), slope, intercept);

                zeRamp*=slope;
                zeRamp+=intercept;
	//PLOT.Basic("ModErrors" , "phase", "ramp", zeRamp, pconf);

                while(intercept>180.0)
                    intercept-=180.0;
                while(intercept<-180.0)
                    intercept+=180.0;

                quadErrDeg+= intercept;
                //iqSkew+= MATH.Rad(slope)/((digFs/(double)refSize)*2.0*M_PI);

                smoothArray = MATH.FirFilter(phaze, smoother);
                // VP.PickElements(smoothArray, SmoothWidth-1, 1, phaze.GetSize()-1, smoothDelay, 0, 1, phaze.GetSize());
                smoothDelay = smoothArray;
                VP.GenerateRamp(FloatS(0), FloatS(1.0), zeRamp, 1, zeRamp.GetSize());

                iqSkew+= MATH.Rad(slope)/((digFs/(double)refSize)*2.0*M_PI);
                 printf("%f     %f      %f      %f\n", rfFreq, magImb.GetScalarValue(), quadErrDeg.GetScalarValue(), iqSkew.GetScalarValue()/1e-12);

               printf("Quadrature Error = %fdeg\n", intercept.GetScalarValue());
             printf("IQ Skew = %fps\n", iqSkew.GetScalarValue()/1e-12);
             printf("MagImb = %f\n", magImb.GetScalarValue()/1e-12);             
          
         
//            testResult |= DLOG.Value(UTL_VOID, MATH.Log(magImb)*20.0, -1.0,1.0, "dB", baseName+"IQ Gain Imbalance: Freq "+CONV.FloatToString(FloatS(rfFreq)), "FAIL", UTL_VOID);
//            testResult |= DLOG.Value(UTL_VOID, quadErrDeg, -15.0,15.0, "deg", baseName+"IQ Quadrature Phase Error: Freq "+CONV.FloatToString(FloatS(rfFreq)), "FAIL", UTL_VOID);
//            testResult |= DLOG.Value(UTL_VOID, iqSkew, -400.0ps,400.0ps, "ps", baseName+"IQ Skew: Freq "+CONV.FloatToString(FloatS(rfFreq)), "FAIL", UTL_VOID);
    baseName = "SRC MOD: ";
    return(testResult);
}

TMResultM TestModErrors()
{
    TMResultM testResult = TM_PASS;

    ///////////////////////
    //Get the awg calfactors from the cal table and set them
    //////////////////////
    SetAwgCalfactors();
	////////////////////////////////


    StringS baseName = "SRC MOD: ";


    UnsignedS N = 65536*2;
    FloatS1D iarray(N), qarray(N), cplxRef(N);


    double rfFreq = 2.45GHz;


    double bbFs = 40MHz;
    int sts;



    UnsignedS bin = MD_MATH.BinNumberReal(FloatS(1MHz), bbFs,N);
    iarray = MATH.SineBin(N, FloatS(1.0), bin, FloatS(0.0));
    qarray = MATH.SineBin(N, FloatS(1.0), bin, MATH.Rad(FloatS(90.0)));



    MD_MATH.NormalizeToRss(iarray, qarray);

    rfFreq = 2450MHz;
    DcNull nullz =  newCaltable.Mod.GetDcNull(rfFreq, false, sts);

    RFNH.SetSource(NH_P1, rfFreq, 25.0, 0.0, 0.0, NH_GAIN_GAIN);
    RFNH.AWG.SetOffsetVoltage(DAC_I, nullz.inull );
    RFNH.AWG.SetOffsetVoltage(DAC_Q, nullz.qnull );
    //RFNH.SRC.SetBBFilter(true);
    // RFNH.AWG.SetOffsetVoltage(DAC_I, 0.0 );
    // RFNH.AWG.SetOffsetVoltage(DAC_Q, 0.0 );

    // iarray = 0.0;
    //qarray = 0.0;

    // MD_MATH.SkewIQ(iarray, qarray, bbFs, 116.98ps);

    RFNH.AWG.SetAwgMode(DAC_NORMAL);
    RFNH.AWG.PlayWaveform(iarray, qarray, bbFs, 0);



    RFNH.AWG.QuadraturePhaseCorrection(0.90170);
    RFNH.AWG.GainImbalanceCorrection( 1.007749);


    // RFNH.AWG.QuadraturePhaseCorrection(0.0);
    //RFNH.AWG.GainImbalanceCorrection( 1.0);


    return(testResult);
}

TMResultM TestModErrorsWave()
{
    TMResultM testResult = TM_PASS;

//RFNH.AWG.Initialize();
    ///////////////////////
    //Get the awg calfactors from the cal table and set them
    //////////////////////

    SetAwgCalfactors();
    //////////////////////////////


    StringS baseName = "SRC MOD: ";
    int sts;

    UnsignedS N = 8192;
    FloatS1D iarray(N), qarray(N), cplxRef(N);


    double rfFreq = 2.45GHz;


    double bbFs = 16MHz;



    UnsignedS bin = MD_MATH.BinNumberReal(FloatS(1MHz), bbFs,N);
    iarray = MATH.SineBin(N, FloatS(1.0), bin, FloatS(0.0));
    qarray = MATH.SineBin(N, FloatS(1.0), bin, MATH.Rad(FloatS(90.0)));


    MD_MATH.GetFloatArray(SYS.GetProgramPath()+"../Waves/zigbee_1Msps_sfd_8192_x16_q.bin", BigEndianSingle, qarray);
    MD_MATH.GetFloatArray(SYS.GetProgramPath()+"../Waves/zigbee_1Msps_sfd_8192_x16_i.bin", BigEndianSingle, iarray);

    MD_MATH.NormalizeToRss(iarray, qarray);

    rfFreq = 2450MHz;
    DcNull nullz =  newCaltable.Mod.GetDcNull(rfFreq, false, sts);

    RFNH.SetSource(NH_P1, rfFreq, 25.0, 0.0, 0.0, NH_GAIN_GAIN);
    RFNH.AWG.SetOffsetVoltage(DAC_I, nullz.inull );
    RFNH.AWG.SetOffsetVoltage(DAC_Q, nullz.qnull );
    //RFNH.SRC.SetBBFilter(true);
    // RFNH.AWG.SetOffsetVoltage(DAC_I, 0.0 );
    // RFNH.AWG.SetOffsetVoltage(DAC_Q, 0.0 );

    // iarray = 0.0;
    //qarray = 0.0;

    // MD_MATH.SkewIQ(iarray, qarray, bbFs, 116.98ps);

    RFNH.AWG.SetAwgMode(DAC_NORMAL);
    RFNH.AWG.PlayWaveform(iarray, qarray, bbFs, 0);



    RFNH.AWG.QuadraturePhaseCorrection(0.90170);
    RFNH.AWG.GainImbalanceCorrection( 1.007749);


    // RFNH.AWG.QuadraturePhaseCorrection(0.0);
    //RFNH.AWG.GainImbalanceCorrection( 1.0);


    return(testResult);
}


TMResultM CalibrateRMSDetector()
{
    DLOG.Text( "Calibrate RMS Detectors\n" );
    TMResultM testResult = TM_PASS;
    StringS baseName = "SRC RMS: ";

    SetAwgCalfactors();

    unsigned startport = 1;
    unsigned stopport  = 4;


    int sts;
    std::vector<double> calfreqs = newCaltable.BuildFreqList(true, true, true, true, true, true);

    unsigned long freqindex, numfreqs = calfreqs.size();
    double meterdbm, meterpower, detectorvoltage;
    FloatS waittime;
	FloatM meterReading;
	FloatM level = 0;

	PinML rfpin = "Slot216_RF_1+Slot216_RF_2+Slot216_RF_3+Slot216_RF_4";
    for(unsigned portnum = startport; portnum<=stopport; portnum++)
    {
        //std::string message = "xmessage -buttons OK Please connect power meter to port "+unsigned_to_string(portnum)+"\n";
        //std::string message = "Please connect power meter to port "+unsigned_to_string(portnum)+"\n";
        //int returnval = system( message.c_str());
        //PromptUserForOk(message);
        NhPort theport = NHMSR.IndexToPort(portnum);
		RF.ConnectAutoCalLoadBoard(rfpin[portnum-1], RF_AUTOCAL_POWER_SENSOR);
		TIME.Wait(1e-3);


        SourceCalPath thedefaultpath = GetDefaultCalPathSource(calfreqs[0]);
        SourceCalPath thecalpath = thedefaultpath;

        RFNH.SetSource(theport, calfreqs[0], thedefaultpath.dsa1val, thedefaultpath.dsa2val, thedefaultpath.dsa3val, thedefaultpath.path);
        RFNH.SetupReceiver(theport, 1000MHz,0.0, NH_GAIN_GAIN, 31.75, 15.75);     //put the rx in gain gain at a frequency we dont calibrate

 
        for(freqindex = 0; freqindex<numfreqs; freqindex++)
        {
            DEBUGGIN printf("\n\n");
            DEBUGGIN printf("############################################\n");

            waittime = 50ms;

            thedefaultpath = GetDefaultCalPathSource(calfreqs[freqindex]);
            thecalpath = thedefaultpath;

            RFNH.SetSource(theport, calfreqs[0], thedefaultpath.dsa1val, thedefaultpath.dsa2val, thedefaultpath.dsa3val, thedefaultpath.path);

            //SET MODULATION CALFACTORS HERE!
            DcNull nullz =  newCaltable.Mod.GetDcNull(calfreqs[freqindex], false, sts);
            ModCalfactor modfactors = newCaltable.Mod.GetModCalfactor(calfreqs[freqindex],sts);

            RFNH.AWG.SetOffsetVoltage(DAC_I , nullz.inull);
            RFNH.AWG.SetOffsetVoltage(DAC_Q , nullz.qnull);
            RFNH.AWG.GainImbalanceCorrection(modfactors.gainImbalance);
            RFNH.AWG.QuadraturePhaseCorrection(modfactors.quadPhaseError);


            DEBUGGIN printf("FREQ = %f\n", calfreqs[freqindex]);
#define CALRANGE 6.0    //3dB calibration range
#define CALSTEP  0.25   //0.25dB Step Size
            TIME.Wait(100ms);
            float adjust = (CALRANGE/2.0);
            for(thecalpath.dsa1val = thedefaultpath.dsa1val-(CALRANGE/2.0) ; thecalpath.dsa1val<=thedefaultpath.dsa1val+(CALRANGE/2.0); thecalpath.dsa1val+=CALSTEP, adjust-=CALSTEP)
            {

                //SetupCWSource(theport, calfreqs[freqindex], thecalpath);
                RFNH.SetSource(theport, calfreqs[freqindex], thecalpath.dsa1val, thecalpath.dsa2val, thecalpath.dsa3val, thecalpath.path);

                RFNH.AWG.SetOffsetVoltage(DAC_I , nullz.inull);
                RFNH.AWG.SetOffsetVoltage(DAC_Q , nullz.qnull);
                RFNH.AWG.GainImbalanceCorrection(modfactors.gainImbalance);
                RFNH.AWG.QuadraturePhaseCorrection(modfactors.quadPhaseError);

                TIME.Wait(waittime);

				RF.MeasureAutoCalLoadBoardPower(rfpin[portnum-1], level, calfreqs[freqindex], meterReading, UTL_VOID);
				meterdbm = meterReading[SITE_1] - GetCableLoss(portnum, calfreqs[freqindex]);

				meterpower = pow(10.0, meterdbm/10.0);

                detectorvoltage = NHMSR.ReadPowerDetector(theport, 10);
                DEBUGGIN printf("Dsa1 = %f  Dsa2 = %f Dsa3 = %f Power Meter = %f   Detector V = %f\n", thecalpath.dsa1val, thecalpath.dsa2val,thecalpath.dsa3val, meterdbm, detectorvoltage);

                newCaltable.Detectors[portnum-1].AddCalpoint(calfreqs[freqindex],detectorvoltage,meterpower, 0.0);

//TODO::Need Dynamic Limits here
                double hlim, llim;
                hlim = nom_pout_cal[FREQINDEX(calfreqs[freqindex])]+adjust+5.0 ;
                llim = nom_pout_cal[FREQINDEX(calfreqs[freqindex])]+adjust-5.0 ;

                testResult |= DLOG.Value(UTL_VOID, FloatS(detectorvoltage), 1.0V,3.5V, "V", baseName+" Port "+CONV.UnsignedToString(UnsignedS(portnum))+": Detector Voltage: DSA1 "+CONV.FloatToString(FloatS(thecalpath.dsa1val))+" :Frequency "+CONV.FloatToString(FloatS(calfreqs[freqindex])), "FAIL", UTL_VOID);
                testResult |= DLOG.Value(UTL_VOID, FloatS(meterdbm), llim,hlim, "dBm", baseName+ " Port "+CONV.UnsignedToString(UnsignedS(portnum))+    ": Meter Power     : DSA1 "+CONV.FloatToString(FloatS(thecalpath.dsa1val))+" :Frequency "+CONV.FloatToString(FloatS(calfreqs[freqindex])), "FAIL", UTL_VOID);

            }
        }
        //This is to disconnect the port
        RFNH.SetupReceiver(theport, 1000MHz,0.0, NH_GAIN_GAIN, 31.75, 15.75);     //put the rx in gain gain at a frequency we dont calibrate

    }

    return(testResult);

}

#define CAL_REFERENCE_PORT 1
TMResultM CalibrateSource(BoolS reducedFreq, BoolS cellularFreq)
{
    double tempC = RFNH.SRC.ReadTemperature();
    newCaltable.SetTemperature(tempC);
    
   // printf("Temperature is %f\n", tempC);
    //Write the mindsa1table to the caltable
    newCaltable.Source.SetMinDsa1Table(min_dsa1_start_freq,min_dsa1_step_freq, &min_dsa1_table[0], sizeof(min_dsa1_table)/sizeof(min_dsa1_table[0])); 
 
     ///////////////////////////
    //Write Source Filter Switch Points to file
    ///////////////////////////
        
     newCaltable.Source.ClearPathSwitchPoints();
     newCaltable.Source.AddPathSwitchPoint(4400MHz);    //Filter
     newCaltable.Source.AddPathSwitchPoint(2700MHz);    //Filter
     newCaltable.Source.AddPathSwitchPoint(1050MHz);    //Filter
     newCaltable.Source.AddPathSwitchPoint(440MHz);    //Filter
     newCaltable.Source.AddPathSwitchPoint(110MHz);    //Filter
 
    RFNH.Initialize();

    DLOG.Text( "Calibrate RF Source\n" );
    TMResultM testResult = TM_PASS;
    StringS baseName = "SRC CAL: ";
    
     testResult |= DLOG.Value(UTL_VOID, FloatS(tempC), 25.0,50.0, "DegC",  baseName+ "Module Temperature", "FAIL", UTL_VOID);

    SetAwgCalfactors();

     std::vector<double> calfreqs = newCaltable.BuildFreqList(true, true, true, true, true, true, reducedFreq, cellularFreq);

    RFNH.DIG.SetDecimation(0.0, 0);

    unsigned long freqindex;
    unsigned long numfreqs = calfreqs.size();
    double detectorvoltage;
    double previous_freq = 0.0;
	FloatM meterReading;
	FloatM level = 0;


    UnsignedS N = 8192;
    // FloatS  IF_F = 20.48MHz;   //16.384MHz;
    FloatS  FS = 102.4MHz;   //4.096MHz;
    unsigned AVGS = 1;
    FloatS FF = FS/N;
    FloatS IF_F= (FloatS((unsigned)((41MHz)/FF))*FF);
    UnsignedS bin = MD_MATH.BinNumberReal(IF_F, FS, N);

    FloatS DIG_IF = 0.0;
    FloatS DIG_CARRIER = IF_F;
    FloatS1D cap(N);
    FloatS1D fd(N/2+1);

    FloatS1D cplxCap(N*2);
    FloatS1D spectrum(N);
    FloatS1D envelope(N);


	PinML rfpin = "Slot216_RF_1+Slot216_RF_2+Slot216_RF_3+Slot216_RF_4";

     unsigned portnum = CAL_REFERENCE_PORT;  //4;    //Reference PORT
 
    NhPort theport =NHMSR.IndexToPort(portnum);

    //std::string message = "Please connect power meter to port "+unsigned_to_string(CAL_REFERENCE_PORT)+"\n";
    //PromptUserForOk(message);
	RF.ConnectAutoCalLoadBoard(rfpin[CAL_REFERENCE_PORT-1], RF_AUTOCAL_POWER_SENSOR);
	TIME.Wait(1e-3);
 

    int sts;
    double rxcalfactor_gt;
    double rxcalfactor_new;
    double nomRxCalfactor;
    double digpowersrc;

    double minIfDsa, powerIn, ifDsaToUse, rxDsaToUse;

    std::vector<double>  rxcalf;
    std::vector<double>  expectedPower;


    //Clear the caltable
    newCaltable.Source.ClearTable();

    ////////////////////////////////////////////////////////////////////
    SourceCalPath thedefaultpath = GetDefaultCalPathSource(calfreqs[0]);
    SourceCalPath thecalpath = thedefaultpath;

    RFNH.SetSource(theport, calfreqs[0], thedefaultpath.dsa1val, thedefaultpath.dsa2val, thedefaultpath.dsa3val, thedefaultpath.path);

    //SET MODULATION CALFACTORS HERE!
    DcNull nullz =  newCaltable.Mod.GetDcNull(calfreqs[0], false, sts);
    ModCalfactor modfactors = newCaltable.Mod.GetModCalfactor(calfreqs[0],sts);

    RFNH.AWG.SetOffsetVoltage(DAC_I , nullz.inull);
    RFNH.AWG.SetOffsetVoltage(DAC_Q , nullz.qnull);
    RFNH.AWG.GainImbalanceCorrection(modfactors.gainImbalance);
    RFNH.AWG.QuadraturePhaseCorrection(modfactors.quadPhaseError);
    ////////////////////////////////////////////////////////////////////
    
    double powerMeterCheck;
	RF.MeasureAutoCalLoadBoardPower(rfpin[CAL_REFERENCE_PORT-1], level, calfreqs[0], meterReading, UTL_VOID);
	powerMeterCheck = meterReading[SITE_1] - GetCableLoss(CAL_REFERENCE_PORT, calfreqs[0]);

    if(powerMeterCheck<-30.0)
    {
		printf("Error: Power meter reading %.2f for port %d is below acceptable limit of -30.0!\n", powerMeterCheck, CAL_REFERENCE_PORT);
		return TM_FAIL;
    }
    
    GenericLimits loopbackLimits;
    loopbackLimits.LoadLimits((std::string)SYS.GetProgramPath()+"../Limits/SourceLimits_RxLoopback.txt");
    
    unsigned UTP_AVERAGES = 32;
    unsigned POWER_AVERAGES = 2;

    //Get the receiver calfactor for each freq
    for(freqindex = 0; freqindex<numfreqs; freqindex++)
    {
        //Note, the default path is the mindsa1value-6.0dB, with the dsa3 set to 10
        thedefaultpath = GetDefaultCalPathSource(calfreqs[freqindex]);
        thecalpath = thedefaultpath;


        /////////////////////////////////////////////////////////////
        RFNH.SetSource(theport, calfreqs[freqindex], thedefaultpath.dsa1val, thedefaultpath.dsa2val, thedefaultpath.dsa3val, thedefaultpath.path);

        nullz =  newCaltable.Mod.GetDcNull(calfreqs[freqindex], false, sts);
        modfactors = newCaltable.Mod.GetModCalfactor(calfreqs[freqindex],sts);

        RFNH.AWG.SetOffsetVoltage(DAC_I , nullz.inull);
        RFNH.AWG.SetOffsetVoltage(DAC_Q , nullz.qnull);
        RFNH.AWG.GainImbalanceCorrection(modfactors.gainImbalance);
        RFNH.AWG.QuadraturePhaseCorrection(modfactors.quadPhaseError);
        /////////////////////////////////////////////////////////////


        if(calfreqs[freqindex]<200MHz)
        {
            minIfDsa    = MIN_FM_IF_DSA;
            IF_F= (FloatS((unsigned)((61MHz)/FF))*FF);
            bin = MD_MATH.BinNumberReal(IF_F, FS, N);
        } else
        {
            minIfDsa    = MIN_IF_DSA;
            IF_F= (FloatS((unsigned)((41MHz)/FF))*FF);
            bin = MD_MATH.BinNumberReal(IF_F, FS, N);
        }

        // printf("FREQ = %f\n", calfreqs[freqindex]);

        //Calibrate value
        double sourceDbm;  // = 10.0*log10(newCaltable.Detectors[portnum-1].GetDbmValue(calfreqs[freqindex],detectorvoltage));
        double powerMeterDbm; 
		RF.MeasureAutoCalLoadBoardPower(rfpin[CAL_REFERENCE_PORT-1], level, calfreqs[freqindex], meterReading, UTL_VOID);
		powerMeterDbm = meterReading[SITE_1] - GetCableLoss(CAL_REFERENCE_PORT, calfreqs[freqindex]);

        DEBUGGIN printf("**Source Dbm = %f PowerMeter = %f\n", sourceDbm, powerMeterDbm);
        sourceDbm = powerMeterDbm;  //TTTTTTTTTTTTT

        //   printf("FREQ = %f   RMS DBM = %f   \n", calfreqs[freqindex], sourceDbm);

        //Pick The receiver range for this value
        //Get Max Pin for Gain_thru
        double maxPin = nom_max_pin[FREQINDEX(calfreqs[freqindex])][1];    //This is the max RX PIN with the RX DSA and IF DSA at 0.0;
        powerIn = sourceDbm - NOM_LOOPBACK_LOSS +12.0;  //The default path is 6dB away from the mindsa1value, so make it +9dB accounting for differences in hardware

        // printf("FREQ = %f   RMS DBM = %f    Max RX Pin = %f  Power in = %f  IfDsaToUse = %f    RxDsaToUse = %f\n", calfreqs[freqindex], sourceDbm, maxPin, powerIn, ifDsaToUse, rxDsaToUse);

        //Flip to receiver
        nomRxCalfactor = RFNH.SetupReceiver(theport, calfreqs[freqindex],-IF_F,powerIn,true);
        NHMSR.SetFeMode (theport, MSR_FE_LPBK);
        expectedPower.push_back(powerIn);
        TIME.Wait(10ms);
 
        double maxv;
        if(CheckForOverrange((DigChannel)portnum, maxv))  //Remove this eventually
        {
            printf("DIGITIZER IS CLIPPING!!!!\n");
        }
// printf("%f\n", maxv);
        rxcalfactor_gt =  MeasureRxCalfactor((DigChannel)portnum, sourceDbm, UTP_AVERAGES, POWER_AVERAGES*10, fabs(IF_F));
 
        DEBUGGIN printf("Freq = %f  RMS Power = %f dBm, Max Dig = %f  RX Calfactor = %f dBm\n", calfreqs[freqindex], sourceDbm, MATH.Max(MATH.Abs(cap)).GetScalarValue(), rxcalfactor_gt);

        rxcalf.push_back(rxcalfactor_gt);

        FloatS hlim; // = nomRxCalfactor +8.0 +6.0;
        FloatS llim;  // = nomRxCalfactor +8.0 -6.0;
        
        LimitPair limit = loopbackLimits.GetLimits(calfreqs[freqindex]);
        hlim = limit.high;
        llim = limit.low;

        testResult |= DLOG.Value(UTL_VOID, rxcalfactor_gt, llim ,hlim, "dB", baseName+"Loopback Rx Calfactor: Freq "+ CONV.FloatToString(FloatS(calfreqs[freqindex])), "FAIL", UTL_VOID);
    }

    double sourcepower;
    SourceCalPath calpath;
    unsigned averagez = 1;
    unsigned poweraverages = 1;
    double meterdbm;
    unsigned metercount = 0;
    for(int pathindex = 0; pathindex<3; pathindex++)
        //  for(int pathindex = 0; pathindex<1; pathindex++)
    {
        std::string limitFile = "SourceLimitsPath";
        GainPath PATH_TO_CAL = NH_THRU_THRU;
        switch(pathindex)
        {
        case(0):
            // printf("Gain Gain\n");
            PATH_TO_CAL = NH_GAIN_GAIN;
            metercount = 32;
            limitFile+="3.txt";
            break;
        case(1):
            //  printf("Thru Gain\n");
            PATH_TO_CAL = NH_THRU_GAIN;
            metercount = 16;
            limitFile+="2.txt";
            break;
        case(2):
            //  printf("Thru Thru\n");
            PATH_TO_CAL = NH_THRU_THRU;
            metercount = 4;
            limitFile+="0.txt";
            break;

        default:
            break;

        }


        SourcePathLimits limits;
        limits.LoadLimits((std::string)SYS.GetProgramPath()+"../Limits/"+limitFile);
    
        FloatS hlimz;
        FloatS llimz;
        FloatS limitScale = 1.0;
        //Calibrate the source
        for(freqindex = 0; freqindex<numfreqs; freqindex++)
        {
            GainPath RX_PATH = NH_GAIN_THRU;
            double ifdsamultiplier =1.0;
            double rx_calf;
            double programPower;
            double startdsa1 = 0;
            rx_calf = rxcalf[freqindex];
            programPower = expectedPower[freqindex];

            SourceCalPath thedefaultpath = GetDefaultCalPathSource(calfreqs[freqindex]);

            if(PATH_TO_CAL == NH_GAIN_GAIN)
            {
                startdsa1 =  thedefaultpath.dsa1val;
                if(startdsa1 > 8.0) //going to back off into compression
                {
                    startdsa1-=8.0;             //Max this out more.......TODO TODO

                } else
                    startdsa1 = 0.0;
            }
            else
            {
                startdsa1 = 0.0;
            }
            calpath =GetDefaultCalPathSource(calfreqs[freqindex]);  //this is gain gain


            FloatSL debugCalfactors;
            double debugLinear;
            double startAtten = startdsa1;
           // double limitadjust = 1.0;
            unsigned count = 0;

            for(double totalatten = startdsa1; totalatten<63; totalatten+=1.0) //1dB steps
            {
                if(totalatten  < 31.75)
                {   calpath.dsa1val = totalatten;
                    calpath.dsa2val = 0.0;
                } else
                {
                    calpath.dsa2val = totalatten-calpath.dsa1val;
                }

                calpath.path = PATH_TO_CAL;

                /////////////////////////////////////////////////////////////
                RFNH.SetSource(theport, calfreqs[freqindex], calpath.dsa1val, calpath.dsa2val, calpath.dsa3val, calpath.path);

                nullz =  newCaltable.Mod.GetDcNull(calfreqs[freqindex], false,sts);
                modfactors = newCaltable.Mod.GetModCalfactor(calfreqs[freqindex],sts);

                RFNH.AWG.SetOffsetVoltage(DAC_I , nullz.inull);
                RFNH.AWG.SetOffsetVoltage(DAC_Q , nullz.qnull);
                RFNH.AWG.GainImbalanceCorrection(modfactors.gainImbalance);
                RFNH.AWG.QuadraturePhaseCorrection(modfactors.quadPhaseError);

                // printf("Mod Factrs = %f %f  %f  %f\n", nullz.inull, nullz.qnull, modfactors.gainImbalance, modfactors.quadPhaseError);
                /////////////////////////////////////////////////////////////

                if(calfreqs[freqindex]<200MHz)
                {
                    minIfDsa    = MIN_FM_IF_DSA;
                    IF_F= (FloatS((unsigned)((61MHz)/FF))*FF);
                    bin = MD_MATH.BinNumberReal(IF_F, FS, N);
                } else
                {
                    minIfDsa    = MIN_IF_DSA;
                    IF_F= (FloatS((unsigned)((41MHz)/FF))*FF);
                    bin = MD_MATH.BinNumberReal(IF_F, FS, N);
                }
                double powerMeterRecal;

                if((totalatten == startdsa1)&&pathindex>0)
                {
					int powerCalAvgerages=10;
                    powerMeterRecal = 0.0;
                    double value;

					for(int j = 0; j<powerCalAvgerages; j++)
                    {
                        double meterval;
                        double lowestPower = -50;
						RF.MeasureAutoCalLoadBoardPower(rfpin[CAL_REFERENCE_PORT-1], lowestPower, calfreqs[freqindex], meterReading, UTL_VOID);
						meterval = meterReading[SITE_1] - GetCableLoss(CAL_REFERENCE_PORT, calfreqs[freqindex]);

						value = powf(10.0, meterval/10.0);
                        powerMeterRecal+=value;
                    }

					powerMeterRecal/=powerCalAvgerages;
                    powerMeterRecal = 10.0*log10(powerMeterRecal);
                }

                nomRxCalfactor = RFNH.SetupReceiver(theport, calfreqs[freqindex],-IF_F,programPower,true);
                NHMSR.SetFeMode (theport, MSR_FE_LPBK);

				TIME.Wait(10ms);

                averagez = 1;
                poweraverages = 1;

                if ((calpath.dsa1val + calpath.dsa2val)>25.0)
                    averagez = 32;

                if ((calpath.dsa1val + calpath.dsa2val)>45.0)
                {
                    averagez = 128;
                    poweraverages = 2;
                }

                if(pathindex==1)   //Gain Thru
                {
                    averagez*=2;
                }

                if(pathindex==2)     //Thru Thru
                {
                    averagez*=4;
                    poweraverages *= 2;
                }

                if (((calpath.dsa1val + calpath.dsa2val)>60.0)&&calpath.path == NH_THRU_THRU)
                    TIME.Wait(0ms);

                double maxv;
                if(CheckForOverrange((DigChannel)portnum, maxv))  //Remove this eventually
                {
                    printf("****************************************DIGITIZER IS CLIPPING!!!!\n");
                }

                if((totalatten == startdsa1)&&pathindex>0)
                {
                    rx_calf =  MeasureRxCalfactor((DigChannel)portnum, powerMeterRecal, averagez,poweraverages, fabs(IF_F));
                    //printf("+++++++RX Calfactor = %f    Power Meter Calf = %f\n", rx_calf, rxcalf[freqindex]);
                }

                sourcepower =  MeasureRxCalfactor((DigChannel)portnum, 0.0, averagez,poweraverages, fabs(IF_F));
                sourcepower*=-1.0;
                sourcepower+=rx_calf;
                // printf("Freq = %f  dsa1 = %f  dsa2 = %f  dsa3 = %f   sourcepower = %f  \n", calfreqs[freqindex], calpath.dsa1val, calpath.dsa2val, calpath.dsa3val, sourcepower);

#if 1	//Enable this section to maintain test number consistancy with older runs
                meterdbm = 0.0;
                if(count<metercount)
                {
                    //NHMSR.SetFeMode (theport, MSR_FE_SOURCE);
					//RF.MeasureAutoCalLoadBoardPower(rfpin[CAL_REFERENCE_PORT-1], level, calfreqs[freqindex], meterReading, UTL_VOID);
					//meterdbm = meterReading[SITE_1] - GetCableLoss(CAL_REFERENCE_PORT, calfreqs[freqindex]);
					//testResult |= DLOG.Value(UTL_VOID, FloatS(sourcepower-meterdbm), -0.35 ,0.35, "dB", baseName+"Meter Delta: PATH "+CONV.UnsignedToString(UnsignedS(PATH_TO_CAL))+": DSA"+CONV.FloatToString(FloatS(totalatten))+": Freq "+ CONV.FloatToString(FloatS(calfreqs[freqindex])), "FAIL", UTL_VOID);

					testResult |= DLOG.Value(UTL_VOID, FloatS(0), -0.35 ,0.35, "dB", "Dummy Test for Test ID compatability", "FAIL", UTL_VOID);
                    count++;
                }
#endif
                //printf("Freq = %f  dsa1 = %f  dsa2 = %f  dsa3 = %f Max = %f  Min = %f averages = %u sourcepower = %f maxenvelope = %f  meterdbm = %f  error = %f  NoisePower = %f dBm/Hz  GetCheck = %f\n", calfreqs[freqindex], calpath.dsa1val, calpath.dsa2val, calpath.dsa3val,MATH.Max(cap).GetScalarValue(), MATH.Min(cap).GetScalarValue(), averagez, sourcepower, MATH.Max(envelope).GetScalarValue(), meterdbm, meterdbm-sourcepower, 0.0, getcheck);

                int sts;

                newCaltable.Source.AddCalfactor(calfreqs[freqindex], newCaltable.Source.MakeRangeKey(calpath.path, calpath.dsa1val, calpath.dsa2val), sourcepower);
				double getcheck = newCaltable.Source.GetCalfactor(calfreqs[freqindex], newCaltable.Source.MakeRangeKey(calpath.path, calpath.dsa1val, calpath.dsa2val),sts);
// printf("******************************************************************Freq = %f  dsa1 = %f  dsa2 = %f  dsa3 = %f   sourcepower = %f  meterdbm = %f maxv = %f  Err = %f\n", calfreqs[freqindex], calpath.dsa1val, calpath.dsa2val, calpath.dsa3val, sourcepower, meterdbm, maxv, sourcepower-meterdbm);


                if(calpath.dsa1val == 0.0)
                    debugLinear = getcheck;

                debugCalfactors.PushBack(getcheck - debugLinear + totalatten);

                llimz = limits.GetLimits(calfreqs[freqindex], totalatten).low;
                hlimz = limits.GetLimits(calfreqs[freqindex], totalatten).high;
                
                // SPR155244 -- For really low levels above 4.2GHz we could have leakage signals that null the desired signal, so blow out the lower limit and upper limits
                if(pathindex==1 && totalatten>50 && calfreqs[freqindex]>=4.2GHz)
				{
					llimz -= 15.0;
					hlimz += 10.0;
				}
                else{
                    llimz -=2;
                    hlimz+= 2;
                }
                
                testResult |= DLOG.Value(UTL_VOID, sourcepower, llimz ,hlimz, "dBm", baseName+"Source Power: PATH "+CONV.UnsignedToString(UnsignedS(PATH_TO_CAL))+": DSA"+CONV.FloatToString(FloatS(totalatten))+": Freq "+ CONV.FloatToString(FloatS(calfreqs[freqindex])), "FAIL", UTL_VOID);
            }	// end for totalatten

            //PLOT.TimeArray("CalfactorDebug", "SourceDebug", "source", debugCalfactors);
            if(pathindex<2)
            {
                double powerRangeDelta = -10.0;
                if(pathindex == 0)
                    powerRangeDelta = -10.0;
                else
                    powerRangeDelta = -18.0;

                if(calfreqs[freqindex]<200MHz)
                    powerRangeDelta = -6.0;

                if(calfreqs[freqindex]>2.0GHz && calfreqs[freqindex]<4.2GHz)
                {
                    if(pathindex == 0)
                        powerRangeDelta = -10.0;
                    else
                        powerRangeDelta = -10.0;
                }

                if(calfreqs[freqindex]>=5.2GHz)
                    powerRangeDelta = -10.0;

                nomRxCalfactor = RFNH.SetupReceiver(theport, calfreqs[freqindex],-IF_F,programPower+powerRangeDelta,true);
                NHMSR.SetFeMode (theport, MSR_FE_LPBK);
                TIME.Wait(100ms);
                if(CheckForOverrange((DigChannel)portnum))  //Remove this eventually
                {
                    printf("DIGITIZER IS CLIPPING!!!!\n");
                }
                expectedPower[freqindex]+=powerRangeDelta;
            }
        }	// end for freqindex
    }
    return(testResult);
}

TMResultM CalibrateSourceFilterDelta()
{
    TMResultM testResult = TM_PASS;
	FloatM meterReading;
	FloatM level = 0;
    
    //Get Limits
    GenericLimits limits;
    limits.LoadLimits((std::string)SYS.GetProgramPath()+"../Limits/SourceLimits_FilterDelta.txt");
    

    double freq = 2.45GHz;

    SetAwgCalfactors();
    int sts;


    NhPort theport =NHMSR.IndexToPort(1);
    SourceCalPath calpath =GetDefaultCalPathSource(freq);  //this is gain gain

    RFNH.SetSource(theport, freq, calpath.dsa1val, calpath.dsa2val, calpath.dsa3val, calpath.path);

    DcNull nullz =  newCaltable.Mod.GetDcNull(freq, false, sts);
    ModCalfactor modfactors = newCaltable.Mod.GetModCalfactor(freq,sts);

    RFNH.AWG.SetOffsetVoltage(DAC_I , nullz.inull);
    RFNH.AWG.SetOffsetVoltage(DAC_Q , nullz.qnull);
    RFNH.AWG.GainImbalanceCorrection(modfactors.gainImbalance);
    RFNH.AWG.QuadraturePhaseCorrection(modfactors.quadPhaseError);

    TIME.Wait(10ms);
    double meterval; // = meter.MeasurePowerDbm(freq);
	RF.MeasureAutoCalLoadBoardPower("Slot216_RF_1", level, freq, meterReading, UTL_VOID);
	meterval = meterReading[SITE_1] - GetCableLoss(1, freq);

    //Flip the filter to bypass
    RFNH.SRC.SetBBFilter(false);

    nullz =  newCaltable.Mod.GetDcNull(freq, true, sts);
    modfactors = newCaltable.Mod.GetModCalfactor(freq,sts);

    RFNH.AWG.SetOffsetVoltage(DAC_I , nullz.inull);
    RFNH.AWG.SetOffsetVoltage(DAC_Q , nullz.qnull);
    RFNH.AWG.GainImbalanceCorrection(modfactors.gainImbalanceBypass);
    RFNH.AWG.QuadraturePhaseCorrection(modfactors.quadPhaseErrorBypass);
    TIME.Wait(10ms);
    double metervalbypass; // = meter.MeasurePowerDbm(freq);
	RF.MeasureAutoCalLoadBoardPower("Slot216_RF_1", level, freq, meterReading, UTL_VOID);
	metervalbypass = meterReading[SITE_1] - GetCableLoss(1, freq);

   // printf("power Value = %f            %f          Delta = %f\n",meterval, metervalbypass,  metervalbypass-meterval);

    FloatS hlim, llim;
    hlim = limits.GetLimits(1).high;
    llim = limits.GetLimits(1).low;
    
    testResult |= DLOG.Value(UTL_VOID, FloatS( metervalbypass-meterval) , llim ,hlim, "dB", "SRC CAL: Baseband Filter Bypass: Power Delta", "FAIL", UTL_VOID);


    newCaltable.Source.SetFilterBypassDelta(metervalbypass-meterval );

    //printf("Delta Value = %f\n", newCaltable.Source.GetFilterBypassDelta());

    RFNH.SRC.SetBBFilter(true);  //Put the filter back

    return(testResult);
}



TMResultM CalibrateLjc()
{
    TMResultM testResult = TM_PASS;
    DLOG.Text( "Calibrate Dut Reference Clock\n" );

    //std::string message = "Please connect power meter to CLK OUT\n";
    //PromptUserForOk(message);
	RF.ConnectAutoCalLoadBoard("Slot216_RF_1", RF_AUTOCAL_CLOCK_TO_POWER_SENSOR);
	TIME.Wait(1e-3);

    std::vector<double> freqs;
    double freqStart = 10MHz;
    double freqStop  = 200MHz;
    double freqStep  = 10MHz;
	FloatM meterReading;
	FloatM level = 0;


    newCaltable.ClearLjcTable();
    newCaltable.SetLjcTableParameters(freqStart, freqStop, freqStep);
    for(double freq = freqStart; freq<=freqStop; freq+=freqStep)
    {
        freqs.push_back(freq);
    }


    RFNH.SYNTH.ProgramDrc(200MHz, -15.0, true );
    
	double powerMeterCheck; // = meter.MeasurePowerDbm(200MHz);
	RF.MeasureAutoCalLoadBoardPower("Slot216_RF_1", level, 200MHz, meterReading, UTL_VOID);
	powerMeterCheck = meterReading[SITE_1] - GetCableLoss(5, 200MHz);

	if(powerMeterCheck<-30.0)
	{
		printf("Error: Power meter reading %.2f for CLK OUT is below acceptable limit of -30.0!\n", powerMeterCheck);
		return TM_FAIL;
	}

    double power;   // = meter.MeasurePowerDbm(4MHz;


    StringS baseName = "LJC CAL: ";
    double results[2];
    FloatS hlim, llim;
    std::vector<double> powerValues;
    std::vector<double> attenValues;
    for(int idx = 0; idx<freqs.size(); idx++)
    {
        hlim = nom_ljc_pout[FREQINDEXLJC(freqs[idx])]+3.0;
        llim = nom_ljc_pout[FREQINDEXLJC(freqs[idx])]-3.0;
        DEBUGGIN printf("\n");
        attenValues.clear();
        powerValues.clear();
        for(double dsaval = 0.0; dsaval<32.0; dsaval+=0.25)
        {

            RFNH.SYNTH.ProgramDrcRaw( freqs[idx], dsaval);
            TIME.Wait(10ms);
            //power = meter.MeasurePowerDbm(freqs[idx]);
			RF.MeasureAutoCalLoadBoardPower("Slot216_RF_1", level, freqs[idx], meterReading, UTL_VOID);
			power = meterReading[SITE_1] - GetCableLoss(5, freqs[idx]);

			DEBUGGIN printf("    Freq = %f   DSA = %f    Power = %f\n", freqs[idx], dsaval, power);

            powerValues.push_back(power);
            attenValues.push_back(dsaval);

            testResult |= DLOG.Value(UTL_VOID, power, llim ,hlim, "dBm", baseName+"Output Power: DSA"+CONV.FloatToString(FloatS(dsaval))+": Freq "+ CONV.FloatToString(FloatS(freqs[idx])), "FAIL", UTL_VOID);


            hlim-=0.25;
            llim-=0.25;


        }
        //void LeastSquaresFit (const std::vector<double> &y_values,const std::vector<double> &x_values, double * res );

        newCaltable.LeastSquaresFit(attenValues, powerValues, results);
       // printf("Offset = %f  Slope = %f\n", results[0], results[1]);
        newCaltable.SetLjcCalfactor(freqs[idx], results[1], results[0]);

    } 

    return(testResult);
}

void ConnectAWG()
{
    RFNH.AWG.Connect(DAC_DUT);
    RFNH.AWG.SetStaticOutput(DAC_I, 0.707);
    RFNH.AWG.SetStaticOutput(DAC_Q, 0.707);
   // RFNH.AWG.SetAwgMode(DAC_UPCONVERSION);
   RFNH.AWG.SetUpconverter(1MHz, POS_USB);



}

TMResultM TestLjc()
{
    RFNH.LoadCalfactors();
	FloatM meterReading;
	FloatM level = 0;

    //std::string message = "Please connect power meter to CLK OUT\n";
    //PromptUserForOk(message);
	RF.ConnectAutoCalLoadBoard("Slot216_RF_1", RF_AUTOCAL_CLOCK_TO_POWER_SENSOR);
	TIME.Wait(1e-3);

    std::vector<double> freqs;
    double freqStart = 10MHz;
    double freqStop  = 200MHz;
    double freqStep  = 10MHz;


    //  newCaltable.ClearLjcTable();
    // newCaltable.SetLjcTableParameters(freqStart, freqStop, freqStep);
    for(double freq = freqStart; freq<=freqStop; freq+=freqStep)
    {
        freqs.push_back(freq);

    }

    FloatSL errorz;

    for(int freqidx=0; freqidx<freqs.size(); freqidx++)
    {
        double frequencyz = freqs[freqidx];
        double power;

        LjcCalfactor calf;
        newCaltable.GetLjcCalfactor(frequencyz, calf);
        printf("calf = %f   %f\n", calf.intercept, calf.slope);
        for(double pv = -15.0; pv<15.0; pv+=0.25)
        {


            RFNH.SYNTH.ProgramDrcCalibrated(frequencyz, pv , calf.intercept, calf.slope);
            TIME.Wait(10ms);
//            power = meter.MeasurePowerDbm(frequencyz);
			RF.MeasureAutoCalLoadBoardPower("Slot216_RF_1", level, frequencyz, meterReading, UTL_VOID);
			power = meterReading[SITE_1] - GetCableLoss(1, frequencyz);

			printf("Power = %f Expected = %f   Error = %f\n", power, pv, pv-power);
            errorz.PushBack(pv-power);
        }
    }
    //PLOT.TimeArray("LJC Debug", "Errors", "err", errorz);

    return(TM_PASS);


}
TMResultM CalibrateDsa3(BoolS reducedFreq, BoolS cellularFreq)
{

    TMResultM testResult = TM_PASS;
    
    GenericLimits limits;
    limits.LoadLimits((std::string)SYS.GetProgramPath()+"../Limits/SourceLimits_DSA3.txt");
    
    
    
    unsigned startport = 1;   //REFERENCE_PORT;
    unsigned stopport  = 4;   //REFERENCE_PORT;


    SetAwgCalfactors();

    Dsa3Caltable dsa3table;
    dsa3table.Clear();

    double CarrierFreq;
    NhPort port;

    std::vector<double> calfreqs = newCaltable.BuildFreqList(true, true, true, true, true, true, reducedFreq,  cellularFreq);

    unsigned long freqindex, numfreqs = calfreqs.size();
    double meterdbm, meterpower, detectorvoltage;
	FloatM meterReading;
	FloatM level = 0;

    FloatS waittime;
    std::vector<double> normalization_value;
    normalization_value.resize(calfreqs.size());

	PinML rfpin = "Slot216_RF_1+Slot216_RF_2+Slot216_RF_3+Slot216_RF_4";

    // for(unsigned portnum = startport; portnum>=stopport; portnum--)
    for(unsigned portnum = startport; portnum<=stopport; portnum++)
    {
        //std::string message = "Please connect power meter to port "+unsigned_to_string(portnum)+"\n";
        //PromptUserForOk(message);
		RF.ConnectAutoCalLoadBoard(rfpin[portnum-1], RF_AUTOCAL_POWER_SENSOR);
		TIME.Wait(1e-3);

        NhPort theport = NHMSR.IndexToPort(portnum);

        SourceCalPath thedefaultpath = GetDefaultCalPathSource(calfreqs[0]);
        SourceCalPath thecalpath = thedefaultpath;
        //SetupCWSource(theport, calfreqs[0],  thedefaultpath );

        RFNH.SetSource(theport, calfreqs[0], thecalpath.dsa1val, thecalpath.dsa2val, thecalpath.dsa3val, thecalpath.path);
        RFNH.SetupReceiver(theport, 1000MHz,0.0, NH_GAIN_GAIN, 31.75, 15.75);     //put the rx in gain gain


        RFNH.FEM.SetDsa(NH_P1, MSR_DSA_SRC, 31.75);
        RFNH.FEM.SetDsa(NH_P2, MSR_DSA_SRC, 31.75);
        RFNH.FEM.SetDsa(NH_P3, MSR_DSA_SRC, 31.75);
        RFNH.FEM.SetDsa(NH_P4, MSR_DSA_SRC, 31.75);



        for(freqindex = 0; freqindex<numfreqs; freqindex++)
        {
            std::map <double, double> dsamap;

            // printf("\n");
            // printf("##############\n");
            thedefaultpath = GetDefaultCalPathSource(calfreqs[freqindex]);
            thecalpath = thedefaultpath;
            RFNH.SetSource(theport, calfreqs[freqindex], thecalpath.dsa1val, thecalpath.dsa2val, thecalpath.dsa3val, thecalpath.path);

            for(double dsa3value = 0.0; dsa3value<=31.75dB; dsa3value+=0.25)
            {
                // dsa3value;
                //SetupCWSource(theport, calfreqs[freqindex], thecalpath);
                //RFNH.SetSource(theport, calfreqs[freqindex], thecalpath.dsa1val, thecalpath.dsa2val, thecalpath.dsa3val, thecalpath.path);
                RFNH.FEM.SetDsa(theport, MSR_DSA_SRC, dsa3value);
                TIME.Wait(1ms);

//				meterdbm = meter.MeasurePowerDbm(calfreqs[freqindex], 0.0);
                double pLevel = 10 - dsa3value;
				RF.MeasureAutoCalLoadBoardPower(rfpin[portnum-1], pLevel, calfreqs[freqindex], meterReading, UTL_VOID);
				meterdbm = meterReading[SITE_1] - GetCableLoss(1, calfreqs[freqindex]);

				//detectorvoltage = NHMSR.ReadPowerDetector(theport, 10);
                dsamap[dsa3value] = meterdbm;

                //   printf("Freq = %f Dsa1 = %f  Dsa2 = %f Dsa3 = %f Power Meter = %f   Detector V = %f\n",calfreqs[freqindex], thecalpath.dsa1val, thecalpath.dsa2val,thecalpath.dsa3val, meterdbm, detectorvoltage);


            }
            
            //normalize the array to the default dsa3 value for port 1 (our reference port)
            if(portnum == CAL_REFERENCE_PORT)    //on the first port (4) grab the normalization value
            {
                normalization_value[freqindex] = dsamap[thedefaultpath.dsa3val];
            }

            FloatS llim, hlim;

            double val = 0.0;
            std::map<double, double>::iterator it;
            for(it = dsamap.begin(); it!=dsamap.end(); it++)
            {
                (*it).second-=normalization_value[freqindex];  //Normalize to the reference port
                //printf("DSA = %f  Cal = %f\n", (*it).first, (*it).second);
                unsigned dsasetting = (unsigned)((*it).first*4.0);
                dsa3table.AddCalfactor(calfreqs[freqindex],dsasetting, (*it).second);
                newCaltable.Source.AddFeDsaCalfactor(portnum, calfreqs[freqindex], (*it).first, (*it).second);
                
                llim = limits.GetLimits(val).low;
                hlim = limits.GetLimits(val).high;

                testResult|=DLOG.Value(UTL_VOID, (*it).second, llim, hlim, "dB", "SRC CAL: DSA3 STEP CAL: Port "+CONV.UnsignedToString(UnsignedS(portnum))+" :DSA "+CONV.FloatToString(FloatS(val))+" :Freq "+CONV.FloatToString(FloatS( calfreqs[freqindex])), "FAIL");
                 val+=0.25;
            }
        }
    }

    return(testResult);
}


TMResultM CalibrateDsa3V2()
{

    TMResultM testResult = TM_PASS;

    SetAwgCalfactors();


    //  SourceCalPath path = GetDefaultCalPathSource(2.5GHz);

    //  printf("$$$$$$$$$$$$$$$$$$%f  %f  %f\n", path.dsa1val, path.dsa2val, path.dsa3val);


    //  return(TM_PASS);

    unsigned startport = 1;   //REFERENCE_PORT;
    unsigned stopport  = 4;   //REFERENCE_PORT;

    Dsa3Caltable dsa3table;
    dsa3table.Clear();

    double CarrierFreq;
    NhPort port;

    UnsignedS N = 8192;
    // FloatS  IF_F = 20.48MHz;   //16.384MHz;
    FloatS  FS = 81.92MHz;   //4.096MHz;
    unsigned AVGS = 1;
    FloatS FF = FS/N;
    FloatS IF_F= (FloatS((unsigned)((41MHz)/FF))*FF);
    UnsignedS bin = MD_MATH.BinNumberReal(IF_F, FS, N);

    FloatS DIG_IF = 0.0;
    FloatS DIG_CARRIER = IF_F;
    FloatS1D cap(N);
    FloatS1D fd(N/2+1);

    FloatS1D cplxCap(N*2);
    FloatS1D spectrum(N);
    FloatS1D envelope(N);


    // std::vector<double> calfreqs = newCaltable.BuildFreqList(true, true, true, true, true, true);
    std::vector<double> calfreqs = newCaltable.BuildFreqList(false, false, false, false, false, true);
    //calfreqs.clear();
    //calfreqs.push_back(2.4GHz);

    unsigned long freqindex, numfreqs = calfreqs.size();
    double meterdbm, meterpower, detectorvoltage;
	FloatM meterReading;
	FloatM level = 0;

    FloatS waittime;
    std::vector<double> normalization_value;
    normalization_value.resize(calfreqs.size());
    // for(unsigned portnum = startport; portnum>=stopport; portnum--)

    NhPort   measurePort;

    std::vector< std::vector<double> > referencePowers;
    std::vector <double> normalizationFactors;

    referencePowers.resize(4);   //Cal 4 Ports


    //Get Reference powers for port deltas

	PinML rfpin = "Slot216_RF_1+Slot216_RF_2+Slot216_RF_3+Slot216_RF_4";

	for(unsigned portnum = startport; portnum<=stopport; portnum++)
    {
        //std::string message = "Please connect power meter to port "+unsigned_to_string(portnum)+"\n";
        //PromptUserForOk(message);
		RF.ConnectAutoCalLoadBoard(rfpin[portnum-1], RF_AUTOCAL_POWER_SENSOR);
		TIME.Wait(1e-3);

        NhPort theport = NHMSR.IndexToPort(portnum);

//        if((portnum==1)||(portnum == 2))
//            measurePort = NHMSR.IndexToPort(portnum+2);
//        else
//            measurePort = NHMSR.IndexToPort(portnum-2);
//


        SourceCalPath thedefaultpath = GetDefaultCalPathSource(calfreqs[0]);
        SourceCalPath thecalpath = thedefaultpath;


        RFNH.SetSource(theport, calfreqs[0], thecalpath.dsa1val, thecalpath.dsa2val, thecalpath.dsa3val, thecalpath.path);
        RFNH.SetupReceiver(theport, 1000MHz,0.0, NH_GAIN_GAIN, 31.75, 15.75);     //put the rx in gain gain


        for(freqindex = 0; freqindex<numfreqs; freqindex++)
        {
            //   std::map <double, double> dsamap;

            // printf("\n");
            //  printf("##############\n");
            thedefaultpath = GetDefaultCalPathSource(calfreqs[freqindex]);
            thecalpath = thedefaultpath;


            RFNH.SetSource(theport, calfreqs[freqindex], thecalpath.dsa1val, thecalpath.dsa2val, thecalpath.dsa3val, thecalpath.path);
            TIME.Wait(waittime);

			RF.MeasureAutoCalLoadBoardPower(rfpin[portnum-1], level, calfreqs[freqindex], meterReading, UTL_VOID);
			meterdbm = meterReading[SITE_1] - GetCableLoss(portnum, calfreqs[freqindex]);

			// detectorvoltage = NHMSR.ReadPowerDetector(theport, 10);

            referencePowers[portnum-1].push_back(meterdbm);

            // printf("Freq = %f Dsa1 = %f  Dsa2 = %f Dsa3 = %f Power Meter = %f   Detector V = %f\n",calfreqs[freqindex], thecalpath.dsa1val, thecalpath.dsa2val,thecalpath.dsa3val, meterdbm, detectorvoltage);

            //Normalize all of the reference powers to the CAL_REFERENCE_PORT

            if(portnum==CAL_REFERENCE_PORT)
                normalizationFactors.push_back(referencePowers[portnum-1][freqindex]);

            printf("Ref power = %f\n",  normalizationFactors.at(freqindex));
            referencePowers[portnum-1][freqindex] -= normalizationFactors[freqindex];

            printf("Port = %u Freq = %f Dsa1 = %f  Dsa2 = %f Dsa3 = %f Power Meter = %f   referencePower = %f\n",portnum, calfreqs[freqindex], thecalpath.dsa1val, thecalpath.dsa2val,thecalpath.dsa3val, meterdbm, referencePowers[portnum-1][freqindex]);

        }

    }

    //std::string message = "Please connect loopback cables between ports 1 and 3 and between ports 2 and 4\n";
    //PromptUserForOk(message);

	// AutoCal fixture can connect RF1 to RF2, and RF3 to RF 4, not 1 to 3 and 2 to 4.
    std::vector<double> dsasteps;
    for(unsigned portnum = startport; portnum<=stopport; portnum++)
    {
		switch (portnum)
		{
			case 1:
			case 2:
				RF.ConnectAutoCalLoadBoard("Slot216_RF_1","Slot216_RF_2", RF_AUTOCAL_THRU);
				break;
			case 3:
			case 4:
			default:
				RF.ConnectAutoCalLoadBoard("Slot216_RF_3","Slot216_RF_4", RF_AUTOCAL_THRU);
				break;
		}
		TIME.Wait(1e-3);

        NhPort theport = NHMSR.IndexToPort(portnum);
        DigChannel dchan;
        if((portnum==1)||(portnum == 3))
        {
            measurePort = NHMSR.IndexToPort(portnum+1);
            dchan =(DigChannel) (portnum+1);
        }
        else
        {
            measurePort = NHMSR.IndexToPort(portnum-1);
            dchan = (DigChannel) (portnum-1);
        }

        for(freqindex = 0; freqindex<numfreqs; freqindex++)
        {
            SourceCalPath thecalpath = GetDefaultCalPathSource(calfreqs[freqindex]);

            unsigned count = 1;
            double referencePoint;
            for(double dsa3val = 0; dsa3val<=31.75; dsa3val+=0.25)
            {


                RFNH.FEM.SetDsa(NH_P1, MSR_DSA_SRC, 31.75); //Set all the ports to the same dsa value
                RFNH.FEM.SetDsa(NH_P2, MSR_DSA_SRC, 31.75); //Set all the ports to the same dsa value
                RFNH.FEM.SetDsa(NH_P3, MSR_DSA_SRC, 31.75); //Set all the ports to the same dsa value
                RFNH.FEM.SetDsa(NH_P4, MSR_DSA_SRC, 31.75); //Set all the ports to the same dsa value
                RFNH.SetSource(theport, calfreqs[freqindex], thecalpath.dsa1val, thecalpath.dsa2val,  dsa3val, thecalpath.path);

                TIME.Wait(waittime);
                RFNH.SetupReceiver(measurePort, calfreqs[freqindex],-IF_F,normalizationFactors[freqindex]+10.0,true);
                double maxv;
                if(CheckForOverrange((DigChannel)portnum, maxv))  //Remove this eventually
                {
                    printf("DIGITIZER IS CLIPPING!!!!\n");
                }
//printf("%f\n", maxv);
                double sourcepower =  MeasureRxCalfactor(dchan, 0.0, count,1, fabs(IF_F)); //This accounts for any losses in external cabling and connections
                sourcepower*=-1.0;
                dsasteps.push_back(sourcepower);

                if(dsa3val == thecalpath.dsa3val)
                    referencePoint = sourcepower;

                // printf("Port =%u    Freq = %f   dsa3 = %f   power = %f  Dig Chan = %u  \n", portnum, calfreqs[freqindex], dsa3val, sourcepower, (unsigned) dchan);
                count+=2;

            }


            printf("\nNormalized *****\n");
            double val = 0.0;
            FloatS llim, hlim;
            for(int i = 0; i<dsasteps.size(); i++)
            {
                dsasteps[i] -= referencePoint;
                dsasteps[i] += referencePowers[portnum-1][freqindex];
                // printf(" Step = %i  Value = %f\n",i, dsasteps[i]);



                llim = (10.0-val)-2.0;
                hlim = (10.0-val)+2.0;

                testResult|=DLOG.Value(UTL_VOID, dsasteps[i], llim, hlim, "dB", "SRC CAL: DSA3 STEP CAL: Port "+CONV.UnsignedToString(UnsignedS(portnum))+" :DSA "+CONV.FloatToString(FloatS(val))+" :Freq "+CONV.FloatToString(FloatS( calfreqs[freqindex])), "FAIL");

                newCaltable.Source.AddFeDsaCalfactor(portnum, calfreqs[freqindex],val , dsasteps[i]);

                val+=0.25;
            }



            dsasteps.clear();


        }


    }




    //  mycaltable.WriteCalfactors(calfilename);



    return(testResult);


//            //This is the output power with DSA3 set to 10.0dB on the default source module calpath for this particular frequency
//            //For the reference port1
//            double programPower = newCaltable.Source.GetCalfactor(calfreqs[freqindex],newCaltable.Source.MakeRangeKey(thecalpath.path,thecalpath.dsa1value, thecalpath.dsa2value));
//            programPower+=10.0; //DSA3 is set to 10dB in the above calfactor, so add 10 to the program power to avoid overranging the digitizer
//            RFNH.SetupReceiver(measurePort, calfreqs[freqindex],-IF_F,programPower,true);
//


}
TMResultM CalibrateDsa3V3()
{

    TMResultM testResult = TM_PASS;

    SetAwgCalfactors();


    //  SourceCalPath path = GetDefaultCalPathSource(2.5GHz);

    //  printf("$$$$$$$$$$$$$$$$$$%f  %f  %f\n", path.dsa1val, path.dsa2val, path.dsa3val);


    //  return(TM_PASS);

    unsigned startport = 1;   //REFERENCE_PORT;
    unsigned stopport  = 1;   //REFERENCE_PORT;

    Dsa3Caltable dsa3table;
    dsa3table.Clear();

    double CarrierFreq;
    NhPort port;

    UnsignedS N = 8192;
    // FloatS  IF_F = 20.48MHz;   //16.384MHz;
    FloatS  FS = 81.92MHz;   //4.096MHz;
    unsigned AVGS = 1;
    FloatS FF = FS/N;
    FloatS IF_F= (FloatS((unsigned)((41MHz)/FF))*FF);
    UnsignedS bin = MD_MATH.BinNumberReal(IF_F, FS, N);

    FloatS DIG_IF = 0.0;
    FloatS DIG_CARRIER = IF_F;
    FloatS1D cap(N);
    FloatS1D fd(N/2+1);

    FloatS1D cplxCap(N*2);
    FloatS1D spectrum(N);
    FloatS1D envelope(N);


    // std::vector<double> calfreqs = newCaltable.BuildFreqList(true, true, true, true, true, true);
    std::vector<double> calfreqs = newCaltable.BuildFreqList(false, false, false, false, false, true);
    calfreqs.clear();
    calfreqs.push_back(5800MHz);

    //for(double fre = 4GHz;fre<=6GHz;fre+=100MHz)
    //   calfreqs.push_back(fre);

    unsigned long freqindex, numfreqs = calfreqs.size();

    FloatS waittime;
    std::vector<double> normalization_value;
    normalization_value.resize(calfreqs.size());
    // for(unsigned portnum = startport; portnum>=stopport; portnum--)

    NhPort   measurePort;

    std::vector< std::vector<double> > referencePowers;
    std::vector <double> normalizationFactors;

    referencePowers.resize(4);   //Cal 4 Ports


    //Get Reference powers for port deltas

    //std::string message = "Please connect loopback cables between ports 1 and 3 and between ports 2 and 4\n";
    //  PromptUserForOk(message);

	// AutoCal fixture can connect RF1 to RF2, and RF3 to RF4, not 1 to 3 and 2 to 4.

    std::vector<double> dsasteps;
    for(unsigned portnum = startport; portnum<=stopport; portnum++)
    {

        NhPort theport = NHMSR.IndexToPort(portnum);
		switch (portnum)
		{
			case 1:
			case 2:
				RF.ConnectAutoCalLoadBoard("Slot216_RF_1","Slot216_RF_2", RF_AUTOCAL_THRU);
				break;
			case 3:
			case 4:
			default:
				RF.ConnectAutoCalLoadBoard("Slot216_RF_3","Slot216_RF_4", RF_AUTOCAL_THRU);
				break;
		}
		TIME.Wait(1e-3);

        DigChannel dchan;
        if((portnum==1)||(portnum == 3))
        {
            measurePort = NHMSR.IndexToPort(portnum+1);
            dchan =(DigChannel) (portnum+1);
        }
        else
        {
            measurePort = NHMSR.IndexToPort(portnum-1);
            dchan = (DigChannel) (portnum-1);
        }

        for(freqindex = 0; freqindex<numfreqs; freqindex++)
        {
            SourceCalPath thecalpath = GetDefaultCalPathSource(calfreqs[freqindex]);


            RFNH.FEM.SetDsa(NH_P1, MSR_DSA_SRC, 31.75); //Set all the ports to the same dsa value
            RFNH.FEM.SetDsa(NH_P2, MSR_DSA_SRC, 31.75); //Set all the ports to the same dsa value
            RFNH.FEM.SetDsa(NH_P3, MSR_DSA_SRC, 31.75); //Set all the ports to the same dsa value
            RFNH.FEM.SetDsa(NH_P4, MSR_DSA_SRC, 31.75); //Set all the ports to the same dsa value
            RFNH.SetSource(theport, calfreqs[freqindex], thecalpath.dsa1val, thecalpath.dsa2val,  0.0, thecalpath.path);

            TIME.Wait(waittime);
            // RFNH.SetupReceiver(measurePort, calfreqs[freqindex],-IF_F,-6.0,true);
            RFNH.SetupReceiver(measurePort, calfreqs[freqindex],-IF_F,0.0,true);
            double maxv;
            if(CheckForOverrange((DigChannel)portnum, maxv))  //Remove this eventually
            {
                printf("DIGITIZER IS CLIPPING!!!!\n");
            }


            double FS = 102.4MHz;
            unsigned deciRatio = 256; //256;
            double FsEff = FS/deciRatio;
            unsigned N = 4194304/7;
            double stepPeriod = 5ms;
            unsigned stepSamples = (unsigned)(stepPeriod * FsEff);

            unsigned N_CPLX = N*2;
            FloatS FF = FS/(FloatS((double)N));
            FloatS1D fdCplx(N);
            FloatS1D capCplx(N_CPLX);
            FloatS1D envelope(N );
            FloatS1D phaze(N );
            FloatS1D ramp(N );

            FloatS  capTime = (N/FsEff);

            printf("Cap Time = %f\n", capTime.GetScalarValue());

            RFNH.DIG.StartDigitizer(FS, deciRatio, N, 1, IF_F, DIG_FREQ_IF, 0.0);



            unsigned count = 1;
            double referencePoint;
            for(double dsa3val = 0; dsa3val<=31.75; dsa3val+=0.25)
            {

                RFNH.FEM.SetDsa(theport, MSR_DSA_SRC, dsa3val);
                TIME.Wait(5ms);
                RFNH.FEM.SetDsa(theport, MSR_DSA_SRC,31.75);

                TIME.Wait(5ms);


            }
            TIME.Wait(capTime);
            RFNH.DIG.ReadWaveform( dchan, N_CPLX, capCplx);
            MD_MATH.Envelope(capCplx, envelope);
            envelope = MATH.Log(envelope)*20.0;

            FloatS1D smoother(stepSamples/2);
            smoother = 1.0/((double)stepSamples/2);
            FloatS1D envSmooth = MATH.FirFilter(envelope, smoother);


            smoother.Resize(stepSamples);
            smoother = 1.0 / ((double)stepSamples);
            FloatS1D searchSmooth = MATH.FirFilter(envelope, smoother);
            FloatS1D delayed(N);
            VP.PickElements(searchSmooth, (stepSamples*2), 1, N-1, delayed, 0, 1, N);
            // delayed-=searchSmooth;

            FloatS1D Marker(N);
            Marker = -50.0;
            std::vector <unsigned> indices;
            FloatS1D resul(4);
            for(unsigned i = 0; i<N-stepSamples - (stepSamples/2); i++)
            {
                resul = MATH.Xtrm(searchSmooth.Slice(i, i+stepSamples+(stepSamples/2)));
                unsigned loc = (unsigned)resul[1]-200;
                printf("%u   %u  Loc = %u\n",i, i+stepSamples+(stepSamples/2), loc+i);

                Marker[loc+i] = envelope[loc+i];
                indices.push_back(loc+i);
                i+=loc;
                i+=stepSamples;

            }

            printf("Num INdices  %u\n", indices.size());

            std::vector<double> dsavals;
            FloatS1D dsavalues(128);
            for(unsigned i = 0; i<indices.size(); i++)
            {
                if(i<128)
                {
                    dsavals.push_back((double)MATH.Average(envelope.Slice(indices[i]-800, indices[i])));
                    printf("Dsa %u  %f\n", i, dsavals[dsavals.size()-1]);
                    dsavalues[i] = dsavals[dsavals.size()-1];
                }


            }
            FloatS1D rampx(128);
            FloatS1D error(128);
            VP.GenerateRamp(FloatS(dsavalues[0]), -0.25, rampx, 1,128);

            error = dsavalues - rampx;

            //PLOT.TimeArray("Envelope", "env", "orig", envelope);
            //PLOT.TimeArray("Envelope", "env", "smo", envSmooth);
            //PLOT.TimeArray("Envelope", "env", "mark", Marker);
            //PLOT.TimeArray("Envelope", "smoo", "th", searchSmooth);
            //PLOT.TimeArray("Envelope", "smoo", "x", delayed);


            //PLOT.TimeArray("Envelope", "dsav", "xy"+CONV.FloatToString(FloatS(calfreqs[freqindex])), dsavalues);
            //PLOT.TimeArray("Envelope", "dsav", "ra"+CONV.FloatToString(FloatS(calfreqs[freqindex])), rampx);
            //PLOT.TimeArray("Envelope", "err", "er"+CONV.FloatToString(FloatS(calfreqs[freqindex])), error);

            printf("Cal = %f\n", calfreqs[freqindex]);
        }
    }

    //  mycaltable.WriteCalfactors(calfilename);

    return(testResult);


//            //This is the output power with DSA3 set to 10.0dB on the default source module calpath for this particular frequency
//            //For the reference port1
//            double programPower = newCaltable.Source.GetCalfactor(calfreqs[freqindex],newCaltable.Source.MakeRangeKey(thecalpath.path,thecalpath.dsa1value, thecalpath.dsa2value));
//            programPower+=10.0; //DSA3 is set to 10dB in the above calfactor, so add 10 to the program power to avoid overranging the digitizer
//            RFNH.SetupReceiver(measurePort, calfreqs[freqindex],-IF_F,programPower,true);
//


}





