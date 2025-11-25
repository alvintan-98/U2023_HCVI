#include <UnisonDiag.h>
#include "RF32.h"
//#include "mathConstants.h"
//#include <iostream>
//#include <iomanip>
//#include "TesterApi.h"
//#include "StiUnits.h"
#include <iostream>
#include <iomanip>
using namespace std;

#include "DiagCommonSupport.h"

#define DEBUG_MUX_DSA 0

//This test will source on one port and then vary the input DSA to verify the attenuation

//const double    freqs[] = {100.0e6, 1000e6, 2000e6, 3000e6, 4000e6, 5000e6, 6000e6};
//const double    freqs[] = {100.0e6, 2000e6};

TMResultS MUXInputDSA(FloatS1D Freqs)
{
    TMResultS       TestResult        = TM_PASS;
    BoolM           Test_Failed     = false;
    StringS         bin = "Fail";
    StringS         TestName = "";
    UnsignedS       TNum = 0;

    FloatS          Source_Level = -10.0;    

    const char*     input_modes[] = {"J6", "J8"};
    StringS1D       Input_Modes(input_modes);

    const char*     output_modes[] = {"J1", "J2", "J3", "J4"};
    StringS1D       Output_Modes(output_modes);

//    FloatS1D        Freqs(freqs);
//    FloatS1D        Freqs = Array(100.0e6, 2000e6);

    UnsignedS       BRICK = Globals::GetBrick();//4; 
    UnsignedS       MUX = Globals::GetModule();//1; 

    StringS1D TestNames(Freqs.GetSize());
    TestNames = "DSA_";

    TestNames += CONV.IntToString(Freqs/1e6);   // freqs in mhz
    TestNames += "MHz_";

    StringS1D DSASettingsFiles;
    DSASettingsFiles = Globals::SearchSrcFiles(TestNames);  // Find Frequency File Associated With Tests.. File found with testNames
    FloatS2D DSASettingsAndLimits; 

    DSASettingsAndLimits = Globals::ReadSrcFile(DSASettingsFiles[0]);

    FloatS1D        DSA_Deltas_dB(DSASettingsAndLimits.GetSize(2),0);

    StringS1D       Headers(Freqs.GetSize()+1);
    FloatS2D        Data(Headers.GetSize(), DSASettingsAndLimits.GetSize(2), 0.0);

    Headers[0]      = "DSA_Setting";

    FloatS ExpectedMeas = 0.0;

    UnsignedS       GainSelect;
    
    FloatS IFfreq = 1.101MHz;
    FloatM digSampleRate = 4.096MHz;
    FloatS sampleFreq = digSampleRate[SITE_1];
    UnsignedM CaptureSize = 4096;
    int digM = (int)(CaptureSize[SITE_1]*IFfreq/digSampleRate[SITE_1]); 
    unsigned int digN    = CaptureSize[SITE_1];
    FloatS toneMag;
    FloatS1D fArraySV(digN);
    FloatM1D dArraySV(digN);
    FloatM1D dArray2SV(digN);
    FloatS1D MagTempSV(digN/2);
    BoolS Persist_Mode = false;  // Keeps GNU plot window open after closing pipe
    
    const FloatM SimData;
    
     for (UnsignedS InputMode_Index = 0; InputMode_Index < Input_Modes.GetSize(); ++InputMode_Index)
    {
        StringS MUX_Source_Input = Input_Modes[InputMode_Index];
        
        UnsignedS DSA_Num = InputMode_Index + 5;

        RF_ModTest_Reset_RF32Tester();

        for ( UnsignedS OutputMode_Index = 0; OutputMode_Index <= 0; ++OutputMode_Index ) // loop J1 to J2
        {
            StringS MUX_Source_Output = Output_Modes[OutputMode_Index];
            PinM RF_Tester_Source_Port = Globals::GetTesterPortPin(MUX_Source_Input);
            PinM RF_Tester_Measure_Port = Globals::GetTesterPortPin(MUX_Source_Output);
            
            RF.DefineSetup("MuxDSA",RF_Tester_Source_Port,RF_SOURCE_CW,RF_DEFAULT_MODE);           
            RF.DefineSetup("MuxDSA",RF_Tester_Measure_Port, RF_MEASURE);
            RF.ResolveSetup("MuxDSA");
						
        	if (!RFDIAG.GetSetupResolved())
            {
                cout << "bad setup" << endl;
                throw std::exception();
            }
       
					   RF.SelectSetup("MuxDSA");
            //RFDIAG.SetDigitizer (RF_Tester_Measure_Port, digSampleRate[SITE_1], UTL_VOID, CaptureSize, 50e6, RF_HIGH_PRECISION, 1, 1, RF_AVERAGE_UTP, false, UTL_VOID, UTL_VOID, UTL_VOID, false, false); 

            for (GainSelect = 1; GainSelect <3; ++GainSelect)
            {
                StringS GainModeStr;

                for ( UnsignedS Freq_Index = 0; Freq_Index < Freqs.GetSize(); ++Freq_Index ) // 
                {
                    TNum = TESTNUM_MUX_INPUT_DSA + (InputMode_Index * 50 * TESTNUM_BASE_INCREMENT)
                        + ((GainSelect-1) * 10 * TESTNUM_BASE_INCREMENT)
                        + (Freq_Index * TESTNUM_BASE_INCREMENT) ;

                    FloatS Freq = Freqs[Freq_Index];

                    DSASettingsAndLimits = Globals::ReadSrcFile(DSASettingsFiles[Freq_Index]);

                    RFDIAG.ResetMux (BRICK, MUX);
                    
                    FloatS1D Mux_Out_DSAs(4,31.75);
                    Mux_Out_DSAs = 31.75;
                    RFDIAG.SetMuxOutputDSA(BRICK, MUX, Mux_Out_DSAs);
                    
                    RFDIAG.SetMuxInputDSA (BRICK, MUX, RF_MUX_MODE(1), 31.75);
                    RFDIAG.SetMuxInputDSA (BRICK, MUX, RF_MUX_MODE(2), 31.75);
                    if(DEBUG_MUX_DSA)
                        RFDIAG.DumpMux(BRICK, MUX);

                    Headers[Freq_Index + 1] = (Freq/1e6).GetText() + "MHz";
                    
                    RF.SetSource(RF_Tester_Source_Port, Source_Level, Freq);
                    TIME.Wait(25msec);
//                    Rf16ConnectSource(RF16_SOURCEA, RF_Tester_Source_Port);  //connects RF16 Source port 4 to Split Mux Input A
//                    Rf16SourceA(RF_Tester_Source_Port, Source_Level, Freq); 

                    if (GainSelect == 2)
                    { 
                        RFDIAG.SetMux(BRICK, MUX, RF_MUX_2TONE, 0, OutputMode_Index + 1, 0, TRUE);
                        ExpectedMeas = Source_Level +10.0;
                        //ExpectedMeas = Source_Level;
                        GainModeStr = "Amp_On";
                    }
                    else
                    {
                        RFDIAG.SetMux(BRICK, MUX, RF_MUX_2TONE, 0, OutputMode_Index + 1, 0, FALSE);
                        ExpectedMeas = Source_Level - 10.0;
                        //ExpectedMeas = Source_Level - 15.0;
                        GainModeStr = "Amp_Off";
                    }

                    if(DEBUG_MUX_DSA)
                        RFDIAG.DumpMux(BRICK, MUX);
                    RF.SetMeasure(RF_Tester_Measure_Port,RF_SCALAR, ExpectedMeas, Freq,1e3);  
                    //RF.SetMeasure(RF_Tester_Measure_Port, RF_SCALAR, 0.0, Freq, IFfreq, 1, RF_AVERAGE_UTP);
                                        
                    //RF.SetMeasureUser(RF_Tester_Measure_Port, RF_SCALAR, 0.0, Freq, IFfreq, RF_FILTER_BAND_PASS, 1e6, 10e6);
                    RF.Prepare();
                                        
                    
                    TIME.Wait(25msec);
                    FloatS RF_Measure_Level= -200; //= Rf16Measure(RF_Tester_Measure_Port);   //Connect RF16 meas port 3 to RF32 J1
                    FloatM MeasuredLevel = -200;
                    RF.StartMeasure(RF_Tester_Measure_Port);
                    TIME.Wait(25msec);
                    //TIME.Wait(0.01);
                    
                    
                    RF.ReadPower(RF_Tester_Measure_Port, MeasuredLevel,SimData);
                                    RF_Measure_Level = MeasuredLevel[SITE_1];
                                    
                     /****             
                    RF.ReadTimeDomain (RF_Tester_Measure_Port, RF_DATA_RAW, dArraySV, dArray2SV);
                    fArraySV = dArraySV[SITE_1];
                    LogdBm(digN, 50.0, fArraySV,  MagTempSV);
                                    
                           BoolS DigPlot = false;
                           if(DigPlot)  // get time and frequency domain plots of a digHsb acquisition
                              {
                     
                              GNUPlotSV  my1stPlot("timeDomaindata", "IF Capture Time Domain");
                              my1stPlot.SetPersist(Persist_Mode);
                              IntS mySeries = 0;
                              my1stPlot.PlotTimeDomain(mySeries, fArraySV, sampleFreq);   
                              my1stPlot.Close();

                              GNUPlotSV  my2ndPlot("logdBmdata", "IF Capture Freq Domain");
                              my2ndPlot.SetPersist(Persist_Mode);    
                              my2ndPlot.PlotdBm(mySeries, fArraySV, sampleFreq);
                              my2ndPlot.Close();
                              }                            
                    RF_Measure_Level = MagTempSV[digM];  // get value of tone in dBm
                      *****/                 
                    FloatS RF_Reference_Level = RF_Measure_Level;  //Reference Measure
                    
                    DLOG.Text("");
                    DLOG.Text("Testing MUX DSA [" + DSA_Num.GetText() + "]" + " with AmpMode: " + GainModeStr + " @ " + (Freq/1e6).GetText() + " MHz");
                    DLOG.Text("Reference Measurement[dBm] = " + RF_Reference_Level.GetText());
                    if(GainSelect == 2)
                    {
                    DLOG.Value(RF_Reference_Level, -4,  3, "dB", TestName, bin, Test_Failed, ++TNum);
                    }
                    else
                    {
                    DLOG.Value(RF_Reference_Level, -21,  -13, "dB", TestName, bin, Test_Failed, ++TNum);
                    }
                    
                    DLOG.Text("");

                    UnsignedS DSA_Setting_Index = 0;
                    for (DSA_Setting_Index = 0; DSA_Setting_Index <DSASettingsAndLimits.GetSize(2); ++DSA_Setting_Index)
                    {   
                        FloatS DSA_Setting = DSASettingsAndLimits[DSA_Setting_Index][0];

                        if (InputMode_Index == 0 && GainSelect == 1) 
                            Data[0][DSA_Setting_Index] = DSA_Setting;
                            RFDIAG.SetMuxInputDSA(BRICK, MUX, RF_MUX_MODE((int)InputMode_Index+1), DSA_Setting);
                        TIME.Wait(2msec);
                        RF.StartMeasure(RF_Tester_Measure_Port);
                        TIME.Wait(25msec);
                        //TIME.Wait(0.01);
                                                             
                        RF.ReadPower(RF_Tester_Measure_Port, MeasuredLevel,SimData);
                                    RF_Measure_Level = MeasuredLevel[SITE_1];
                        /****
//                        RF_Measure_Level = Rf16Measure(RF_Tester_Measure_Port); //Measure at J1 
                        RF.ReadTimeDomain (RF_Tester_Measure_Port, RF_DATA_RAW, dArraySV, dArray2SV);
                        fArraySV = dArraySV[SITE_1];
                        LogdBm(digN, 50.0, fArraySV,  MagTempSV);
                        RF_Measure_Level = MagTempSV[digM];  // get value of tone in dBm   
                         *****/   


                        FloatS DSA_Delta_dB = RF_Measure_Level - RF_Reference_Level;
                        DSA_Deltas_dB[DSA_Setting_Index] = DSA_Delta_dB;
                        TestName = "[" + MUX_Source_Input + "] -> [" + MUX_Source_Output + "]  ";
                        TestName += "InputDSA [" + DSA_Num.GetText() + "] Set to " + DSA_Setting.GetText() + " , " + GainModeStr + " @ " + (Freq/1e6).GetText() + "MHz";

                        FloatS LLIM = DSASettingsAndLimits[DSA_Setting_Index][1];
                        FloatS HLIM = DSASettingsAndLimits[DSA_Setting_Index][2];

                        DLOG.Value(DSA_Delta_dB, -DSA_Setting + LLIM, -DSA_Setting + HLIM, "dB", TestName, bin, Test_Failed, ++TNum);

                        Data[Freq_Index + 1][DSA_Setting_Index ] = DSA_Deltas_dB[DSA_Setting_Index] + DSA_Setting;   // Get the error from Set Value
                        TIME.Wait(0.0);
                    }
                    TIME.Wait(0.0);
                
                
                }   // Frequency Loop
                StringS OutputFileName = Globals::GetSavePath()+ "MUXInputDSA_" + GainModeStr + "_" + Globals::GetSerialNum()
                    + "_" + MUX_Source_Input + "_to_" + MUX_Source_Output + "_DSA" + DSA_Num.GetText() + ".txt";
                WriteSVArray(Data, Headers, OutputFileName);

                DLOG.Text("");
                DLOG.Text("DSA Test Data Saved");
                DLOG.Text("To Plot:\n /RF_DATA/temp_data/plot_tabular_data.py " + OutputFileName);
                DLOG.Text("");

                TIME.Wait(0.0);
            }    //Gain Loop
            TIME.Wait(0.0);
        
        } // Port Loop
        TIME.Wait(0.0);  
    }    // Input loop 

    RFDIAG.ResetMux (BRICK, MUX);
    RF_ModTest_Reset_RF32Tester();

    if (Test_Failed == true)
        TestResult= TM_FAIL;    
    else
        TestResult= TM_PASS;        

    DLOG.Text("");
    DLOG.Text(" End of Split/Mux Input DSA Tests ");
    DLOG.Text("Result: " + TestResult.GetText() );
    DLOG.Text("");
    
    return TestResult;
}



TMResultS MUXOutputDSA(FloatS1D Freqs)
{
    TMResultS       TestResult        = TM_PASS;
    BoolM           Test_Failed     = false;
    StringS         bin = "Fail";
    StringS         TestName = "";
    UnsignedS       TNum = 0;

    FloatS          Source_Level = -10.0;    

    const char*     input_modes[] = {"J6", "J8"};
    StringS1D       Input_Modes(input_modes);

    const char*     output_modes[] = {"J1", "J2", "J3", "J4"};
    StringS1D       Output_Modes(output_modes);

    UnsignedS       BRICK = Globals::GetBrick();//4; 
    UnsignedS       MUX = Globals::GetModule();//1; 
    
    StringS1D TestNames(Freqs.GetSize());
    TestNames = "DSA_";

    TestNames += CONV.IntToString(Freqs/1e6);   // freqs in mhz
    TestNames += "MHz_";

    StringS1D DSASettingsFiles;
    DSASettingsFiles = Globals::SearchSrcFiles(TestNames);  // Find Frequency File Associated With Tests.. File found with testNames
    FloatS2D DSASettingsAndLimits; 

    DSASettingsAndLimits = Globals::ReadSrcFile(DSASettingsFiles[0]);

    FloatS1D        DSA_Deltas_dB(DSASettingsAndLimits.GetSize(2),0);

    StringS1D       Headers(Freqs.GetSize()+1);
    FloatS2D        Data(Headers.GetSize(), DSASettingsAndLimits.GetSize(2), 0.0);

    Headers[0]      = "DSA_Setting";

    FloatS ExpectedMeas = 0.0;

    UnsignedS       GainSelect;
    
    FloatS IFfreq = 1.101MHz;
    FloatM digSampleRate = 4.096MHz;
    FloatS sampleFreq = digSampleRate[SITE_1];
    UnsignedM CaptureSize = 4096;
    int digM = (int)(CaptureSize[SITE_1]*IFfreq/digSampleRate[SITE_1]); 
    unsigned int digN    = CaptureSize[SITE_1];
    FloatS toneMag;
    FloatS1D fArraySV(digN);
    FloatM1D dArraySV(digN);
    FloatM1D dArray2SV(digN);
    FloatS1D MagTempSV(digN/2);
    BoolS Persist_Mode = false;  // Keeps GNU plot window open after closing pipe
    const FloatM SimData;
    FloatM MeasuredLevel = -200;
    FloatS RF_Measure_Level = -200;
    for (UnsignedS InputMode_Index = 0; InputMode_Index < 1; ++InputMode_Index)
    {
        StringS MUX_Source_Input = Input_Modes[InputMode_Index];
        //RF_PORT RF_Tester_Source_Port = Globals::GetTesterPort(MUX_Source_Input);

       // RF_ModTest_Reset_RFTester();
        RF_ModTest_Reset_RF32Tester();
        for ( UnsignedS OutputMode_Index = 0; OutputMode_Index < Output_Modes.GetSize(); ++OutputMode_Index )
        {
            StringS MUX_Source_Output = Output_Modes[OutputMode_Index];
            PinM RF_Tester_Source_Port = Globals::GetTesterPortPin(MUX_Source_Input);
            PinM RF_Tester_Measure_Port = Globals::GetTesterPortPin(MUX_Source_Output);
            
            //RF_PORT RF_Tester_Measure_Port = Globals::GetTesterPort(MUX_Source_Output);
            RF.DefineSetup("MuxDSA",RF_Tester_Source_Port,RF_SOURCE_CW,RF_DEFAULT_MODE);           
            RF.DefineSetup("MuxDSA",RF_Tester_Measure_Port, RF_MEASURE);
            RF.ResolveSetup("MuxDSA");
						
        	if (!RFDIAG.GetSetupResolved())
            {
                cout << "bad setup" << endl;
                throw std::exception();
            }
       
					   RF.SelectSetup("MuxDSA");
            //;RFDIAG.SetDigitizer (RF_Tester_Measure_Port, digSampleRate[SITE_1], UTL_VOID, CaptureSize[SITE_1], 50e6, RF_HIGH_PRECISION, 1, 1, RF_AVERAGE_UTP, false, UTL_VOID, UTL_VOID, UTL_VOID, false, false); 

            UnsignedS DSA_Num = OutputMode_Index + 1;

            for (GainSelect = 1; GainSelect <3; ++GainSelect)
            {
                StringS GainModeStr;

                for ( UnsignedS Freq_Index = 0; Freq_Index < Freqs.GetSize(); ++Freq_Index ) // 
                {
                    TNum = TESTNUM_MUX_OUTPUT_DSA + (OutputMode_Index * 50 * TESTNUM_BASE_INCREMENT)
                        + ((GainSelect-1) * 10 * TESTNUM_BASE_INCREMENT)
                        + (Freq_Index * TESTNUM_BASE_INCREMENT) ;

                    FloatS Freq = Freqs[Freq_Index];

                    DSASettingsAndLimits = Globals::ReadSrcFile(DSASettingsFiles[Freq_Index]);

                    RFDIAG.ResetMux (BRICK, MUX);
                    
                    FloatS1D Mux_Out_DSAs(4,31.75);
                    Mux_Out_DSAs = 31.75;
                    RFDIAG.SetMuxOutputDSA(BRICK, MUX, Mux_Out_DSAs);
                    
                    RFDIAG.SetMuxInputDSA (BRICK, MUX, RF_MUX_MODE(1), 31.75);
                    RFDIAG.SetMuxInputDSA (BRICK, MUX, RF_MUX_MODE(2), 31.75);
                    if(DEBUG_MUX_DSA)
                        RFDIAG.DumpMux(BRICK, MUX);

                    Headers[Freq_Index + 1] = (Freq/1e6).GetText() + "MHz";

//                    Rf16ConnectSource(RF16_SOURCEA, RF_Tester_Source_Port);  //connects RF16 Source port 4 to Split Mux Input A
//                    Rf16SourceA(RF_Tester_Source_Port, Source_Level, Freq); 
                    RF.SetSource(RF_Tester_Source_Port, Source_Level, Freq);
                    TIME.Wait(25msec);


                    if (GainSelect == 2)
                    { 
                        RFDIAG.SetMux(BRICK, MUX, RF_MUX_2TONE, 0, OutputMode_Index + 1, 0, TRUE);
                        ExpectedMeas = Source_Level +10.0;
                        GainModeStr = "Amp_On";
                    }
                    else
                    {
                        RFDIAG.SetMux(BRICK, MUX, RF_MUX_2TONE, 0, OutputMode_Index + 1, 0, FALSE);
                        ExpectedMeas = Source_Level - 10.0;
                        GainModeStr = "Amp_Off";
                    }

                    if(DEBUG_MUX_DSA)
                        RFDIAG.DumpMux(BRICK, MUX);

//                  Rf16MeasureSetup( RF_Tester_Measure_Port, ExpectedMeas, Freq, RF16_3KHZ_BW,RF16_SCALAR );                        
                    
                    TIME.Wait(25msec);
                    RF.SetMeasure(RF_Tester_Measure_Port,RF_SCALAR, ExpectedMeas, Freq,1e3);
                    //RF.SetMeasureUser(RF_Tester_Measure_Port, RF_SCALAR, 0.0, Freq, IFfreq, RF_FILTER_BAND_PASS, 1e6, 10e6);
                    RF.Prepare();
                                        
                    RF.StartMeasure(RF_Tester_Measure_Port);
                    TIME.Wait(25msec);
                    //TIME.Wait(0.01);
                    
                    RF.ReadPower(RF_Tester_Measure_Port, MeasuredLevel,SimData);
                                    RF_Measure_Level = MeasuredLevel[SITE_1];
                                    
                   /******                 
                    RF.ReadTimeDomain (RF_Tester_Measure_Port, RF_DATA_RAW, dArraySV, dArray2SV);
                    fArraySV = dArraySV[SITE_1];
                    LogdBm(digN, 50.0, fArraySV,  MagTempSV);
                    FloatS RF_Measure_Level= MagTempSV[digM];//= Rf16Measure(RF_Tester_Measure_Port);   //Connect RF16 meas port 3 to RF32 J1
                    *****/
                    FloatS RF_Reference_Level = RF_Measure_Level;  //Reference Measure

                    DLOG.Text("");
                    DLOG.Text("Testing MUX DSA [" + DSA_Num.GetText() + "]" + " with AmpMode: " + GainModeStr + " @ " + (Freq/1e6).GetText() + " MHz");
                    DLOG.Text("Reference Measurement[dBm] = " + RF_Reference_Level.GetText());
                    if(GainSelect == 2)
                    {
                    DLOG.Value(RF_Reference_Level, -4,  3, "dB", TestName, bin, Test_Failed, ++TNum);
                    }
                    else
                    {
                    DLOG.Value(RF_Reference_Level, -21,  -13, "dB", TestName, bin, Test_Failed, ++TNum);
                    }
                    DLOG.Text("");

                    UnsignedS DSA_Setting_Index = 0;
                    for (DSA_Setting_Index = 0; DSA_Setting_Index <128; ++DSA_Setting_Index)
                    {   
                        FloatS DSA_Setting = DSASettingsAndLimits[DSA_Setting_Index][0];
                        if (InputMode_Index == 0 && GainSelect == 1) 
                            Data[0][DSA_Setting_Index] = DSA_Setting;
                            RFDIAG.SetMuxOutputDSA(BRICK, MUX, OutputMode_Index+1, DSA_Setting);
                        TIME.Wait(2msec);
                        
                    RF.StartMeasure(RF_Tester_Measure_Port);
                    TIME.Wait(25msec);
                    //TIME.Wait(0.01);
                    RF.ReadPower(RF_Tester_Measure_Port, MeasuredLevel,SimData);
                                    RF_Measure_Level = MeasuredLevel[SITE_1];
                    
                    /*******
                    RF.ReadTimeDomain (RF_Tester_Measure_Port, RF_DATA_RAW, dArraySV, dArray2SV);
                    fArraySV = dArraySV[SITE_1];
                    LogdBm(digN, 50.0, fArraySV,  MagTempSV);
                    RF_Measure_Level  = MagTempSV[digM];
                    ******/
                        
                        FloatS DSA_Delta_dB = RF_Measure_Level - RF_Reference_Level;
                        DSA_Deltas_dB[DSA_Setting_Index] = DSA_Delta_dB;
                        TestName = "[" + MUX_Source_Input + "] -> [" + MUX_Source_Output + "]  ";
                        TestName += "OutputDSA [" + DSA_Num.GetText() + "] Set to " + DSA_Setting.GetText() + " , " + GainModeStr + " @ " + (Freq/1e6).GetText() + "MHz";

                        FloatS LLIM = DSASettingsAndLimits[DSA_Setting_Index][1];
                        FloatS HLIM = DSASettingsAndLimits[DSA_Setting_Index][2];

                        DLOG.Value(DSA_Delta_dB, -DSA_Setting + LLIM, -DSA_Setting + HLIM, "dB", TestName, bin, Test_Failed, ++TNum);

                        Data[Freq_Index + 1][DSA_Setting_Index ] = DSA_Deltas_dB[DSA_Setting_Index] + DSA_Setting;   // Get the error from Set Value
                        TIME.Wait(0.0);
                    }
                    TIME.Wait(0.0);
                
                
                }   // Frequency Loop
                StringS OutputFileName = Globals::GetSavePath()+ "MUXOutputDSA_" + GainModeStr + "_" + Globals::GetSerialNum()
                    + "_" + MUX_Source_Input + "_to_" + MUX_Source_Output + "_DSA" + DSA_Num.GetText() + ".txt";

                WriteSVArray(Data, Headers, OutputFileName);

                DLOG.Text("");
                DLOG.Text("DSA Test Data Saved");
                DLOG.Text("To Plot:\n /RF_DATA/temp_data/plot_tabular_data.py " + OutputFileName);
                DLOG.Text("");

                TIME.Wait(0.0);
            }    //Gain Loop
            TIME.Wait(0.0);
        
        } // Port Loop
        TIME.Wait(0.0);  
    }    // Input loop 

    RFDIAG.ResetMux (BRICK, MUX);
    RF_ModTest_Reset_RF32Tester();

    if (Test_Failed == true)
        TestResult= TM_FAIL;    
    else
        TestResult= TM_PASS;        

    DLOG.Text("");
    DLOG.Text(" End of Split/Mux Output DSA Tests ");
    DLOG.Text("Result: " + TestResult.GetText() );
    DLOG.Text("");
    
    return TestResult;

}
