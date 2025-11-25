#include <UnisonDiag.h>

#include "RF32.h"

#include "DiagCommonSupport.h"
#include <iostream>
#include <iomanip>
using namespace std;

#define DEBUG_QP_DSA 0



TMResultS QPInputDSA(FloatS1D Freqs)
{
    TMResultS       TestResult        = TM_PASS;
    BoolM           Test_Failed     = false;
    StringS         bin = "Fail";
    StringS         TestName = "";
    UnsignedS       TNum = 0;

    FloatS          Source_Level = -20.0;    

    const char*     input_modes[] = {"J7", "J8"};
    StringS1D       Input_Modes(input_modes);

    const char*     output_modes[] = {"J1", "J4", "J2", "J3"};
    StringS1D       Output_Modes(output_modes);

    const unsigned  dsa_nums[] = {5, 6};
    UnsignedS1D     DSA_Nums(dsa_nums);
    const           FloatM SimData;
    

    UnsignedS       BRICK = Globals::GetBrick();//4; 
    UnsignedS       QPModule = Globals::GetModule();//1; 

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
    //RF.Initialize(RF_INITIALIZE_PARTIAL);
    RFDIAG.ResetPort(BRICK, QPModule);

    for (UnsignedS InputMode_Index = 0; InputMode_Index < Input_Modes.GetSize(); ++InputMode_Index)
    {
        StringS QP_Source_Input = Input_Modes[InputMode_Index];
        PinM RF_Tester_Source_Port = Globals::GetTesterPortPin(QP_Source_Input);
        UnsignedS DSA_Num = DSA_Nums[InputMode_Index];

        RFPortSrcModeS QP_Source_Input_Mode = RF_PORT_SRC_MODE((int)(InputMode_Index + 1));

        if(!SYS.TesterSimulated())
                 
        //RF.Initialize(RF_INITIALIZE_PARTIAL);
       // RF.Initialize();
        for ( UnsignedS OutputMode_Index = 0; OutputMode_Index <= 0; ++OutputMode_Index ) // loop J1 to J2
        {
            StringS QP_Source_Output = Output_Modes[OutputMode_Index];
            PinM RF_Tester_Measure_Port = Globals::GetTesterPortPin(QP_Source_Output);

            for (UnsignedS GainMode_Index = 0; GainMode_Index < 2; ++GainMode_Index)
            {
                StringS GainModeStr;
                BoolS   GainMode;
                if(GainMode_Index == 0)
                {
                    GainModeStr = "Amp_Off";
                    GainMode = false;
                }
                else
                {
                    GainModeStr = "Amp_On";
                    GainMode = true;
                }

                for ( UnsignedS Freq_Index = 0; Freq_Index < Freqs.GetSize(); ++Freq_Index ) // 
                {
                    TNum = TESTNUM_QP_INPUT_DSA + (InputMode_Index * 50 * TESTNUM_BASE_INCREMENT)
                        + ((GainSelect-1) * 10 * TESTNUM_BASE_INCREMENT)
                        + (Freq_Index * TESTNUM_BASE_INCREMENT) ;

                    FloatS Freq = Freqs[Freq_Index];
                                   

                    DSASettingsAndLimits = Globals::ReadSrcFile(DSASettingsFiles[Freq_Index]);

                    RFDIAG.ResetPort (BRICK, QPModule);

                    if(DEBUG_QP_DSA)
                        RFDIAG.DumpPort(BRICK, QPModule);

                    Headers[Freq_Index + 1] = (Freq/1e6).GetText() + "MHz";
                    
                    RF.DeleteSetup("QP_DSA");
                    RF.DefineSetup("QP_DSA",RF_Tester_Source_Port,RF_SOURCE_CW,RF_DEFAULT_MODE);           
                    RF.DefineSetup("QP_DSA",RF_Tester_Measure_Port, RF_MEASURE);
                            
                    RF.ResolveSetup("QP_DSA");
                           
                        if (!RFDIAG.GetSetupResolved())
                        {
                        cout << "bad setup" << endl;
                        throw std::exception();
                        }                           
                           
                    RF.SelectSetup( "QP_DSA");  
                    
                    

                    if(!SYS.TesterSimulated())
                    {
                        RF.SetSource(RF_Tester_Source_Port, Source_Level, Freq);
                        
                    }

                    RFDIAG.SetPortSrc(BRICK, QPModule, QP_Source_Input_Mode, 0.0, GainMode, OutputMode_Index + 1, 0.0);

                    if(DEBUG_QP_DSA)
                        RFDIAG.DumpPort(BRICK, QPModule);

                    if(!SYS.TesterSimulated())
                    {
                        
                        RF.SetMeasure(RF_Tester_Measure_Port,RF_SCALAR, 0.0, Freq,1e3);
                              
                        RF.Prepare();
                                    
                        RF.StartMeasure(RF_Tester_Measure_Port);
                        TIME.Wait(0.025);
                        
                        
                       
                    }
                    
                    TIME.Wait(25msec);
                    FloatM RF_Measure_Level = 0.0;
                    FloatS Measured_Power_Level = -200.0;
                    if(!SYS.TesterSimulated())
                    {
                    
                    if(DEBUG_QP_DSA)
                        RFDIAG.DumpPort(1, QPModule);
                        RFDIAG.DumpPort(2, QPModule);
                        
                       
                        RF.ReadPower(RF_Tester_Measure_Port, RF_Measure_Level,SimData);
                        Measured_Power_Level = RF_Measure_Level[SITE_1];
                        
                        TIME.Wait(0.0);
                    }
                    
                    FloatS RF_Reference_Level = Measured_Power_Level;  //Reference Measure
                    
                    DLOG.Text("");
                    DLOG.Text("Testing QP DSA [" + DSA_Num.GetText() + "]" + " with AmpMode: " + GainModeStr + " @ " + (Freq/1e6).GetText() + " MHz");
                    DLOG.Text("Reference Measurement[dBm] = " + RF_Reference_Level.GetText());
                    DLOG.Text("");
                    DLOG.Text("     Source Input Mode: [" + QP_Source_Input_Mode.GetText() + "]");
                    DLOG.Text("");

                    UnsignedS DSA_Setting_Index = 0;
                    for (DSA_Setting_Index = 0; DSA_Setting_Index <DSASettingsAndLimits.GetSize(2); ++DSA_Setting_Index)
                    {   
                        FloatS DSA_Setting = DSASettingsAndLimits[DSA_Setting_Index][0];

                        if (InputMode_Index == 0 && GainSelect == 0) 
                            Data[0][DSA_Setting_Index] = DSA_Setting;
                        
                        RFDIAG.SetPortSrc(BRICK, QPModule, QP_Source_Input_Mode, DSA_Setting, GainMode, OutputMode_Index + 1, 0.0);
                        TIME.Wait(2msec);

                        if(!SYS.TesterSimulated())
                        {
                        FloatS expectedLevel = RF_Reference_Level-DSA_Setting;
                        
                        RF.SetMeasure(RF_Tester_Measure_Port,RF_SCALAR, (expectedLevel +10.0), Freq,1e3);
                        RF.Prepare();
                        TIME.Wait(0.025);
                        RF.StartMeasure(RF_Tester_Measure_Port);
                        TIME.Wait(0.025);
                        RF.ReadPower(RF_Tester_Measure_Port, RF_Measure_Level,SimData);
                                             
                           TIME.Wait(0.025);
                        }

                        FloatS DSA_Delta_dB = RF_Measure_Level[SITE_1] - RF_Reference_Level;
                        DSA_Deltas_dB[DSA_Setting_Index] = DSA_Delta_dB;

                        TestName = "[" + QP_Source_Input + "] -> [" + QP_Source_Output + "]  ";
                        TestName += "InputDSA [" + DSA_Num.GetText() + "] Set to " + DSA_Setting.GetText() + " , " + GainModeStr + " @ " + (Freq/1e6).GetText() + "MHz";

                        FloatS LLIM = DSASettingsAndLimits[DSA_Setting_Index][1];
                        FloatS HLIM = DSASettingsAndLimits[DSA_Setting_Index][2];

                        DLOG.Value(DSA_Delta_dB, -DSA_Setting + LLIM, -DSA_Setting + HLIM, "dB", TestName, bin, Test_Failed, ++TNum);

                        Data[Freq_Index + 1][DSA_Setting_Index ] = DSA_Deltas_dB[DSA_Setting_Index] + DSA_Setting;   // Get the error from Set Value
                        TIME.Wait(0.0);
                    }
                    TIME.Wait(0.0);
                
                
                }   // Frequency Loop
                StringS OutputFileName = Globals::GetSavePath()+ "QPDSA_" + GainModeStr + "_" + Globals::GetSerialNum()
                    + "_" + QP_Source_Input + "_to_" + QP_Source_Output + "_DSA" + DSA_Num.GetText() + ".txt";

                WriteSVArray(Data, Headers, OutputFileName);

                DLOG.Text("");
                DLOG.Text("DSA Test Data Saved");
                DLOG.Text("To Plot:\n /ltx/python/plot_tabular_data.py " + OutputFileName);
                DLOG.Text("");

                TIME.Wait(0.0);
            }    //Gain Loop
            TIME.Wait(0.0);
        
        } // Port Loop
        TIME.Wait(0.0);  
    }    // Input loop 

    RFDIAG.ResetPort (BRICK, QPModule);
    if(!SYS.TesterSimulated())

    if (Test_Failed == true)
        TestResult= TM_FAIL;    
    else
        TestResult= TM_PASS;        

    DLOG.Text("");
    DLOG.Text(" End of Quad-Port Input DSA Tests ");
    DLOG.Text("Result: " + TestResult.GetText() );
    DLOG.Text("");
    RF.DeleteSetup("QP_DSA");
    
    RF_ModTest_Reset_RF32Tester();
    
    return TestResult;
}


TMResultS QPOutputDSA(FloatS1D Freqs, IntS UTP, BoolS debugPlot )
{
    TMResultS       TestResult        = TM_PASS;
    BoolM           Test_Failed     = false;
    StringS         bin = "Fail";
    StringS         TestName = "";
    UnsignedS       TNum = 0;

    FloatS          Source_Level = -20.0;    

    const char*     input_modes[] = {"J7", "J8"};
    StringS1D       Input_Modes(input_modes);

    const char*     output_modes[] = {"J1", "J4", "J2", "J3"};
    StringS1D       Output_Modes(output_modes);

    const unsigned  dsa_nums[] = {1, 2, 3, 4};
    UnsignedS1D     DSA_Nums(dsa_nums);
    const           FloatM SimData;

    UnsignedS       BRICK = Globals::GetBrick();//4; 
    UnsignedS       QPModule = Globals::GetModule();//1; 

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
    RFDIAG.ResetPort(BRICK, QPModule);
    
    IntS PortNumStart = 1;
    IntS PortNumStop = 4; 
    FloatS1D FArray;
    
   // RFDIAG.ResetPort(BRICK, QPModule);

    for (UnsignedS InputMode_Index = 0; InputMode_Index < 1; ++InputMode_Index)   // No need for both input modes on output DSA
    {
        StringS QP_Source_Input = Input_Modes[InputMode_Index];
        PinM RF_Tester_Source_Port = Globals::GetTesterPortPin(QP_Source_Input);
        UnsignedS DSA_Num = DSA_Nums[InputMode_Index];   

        RFPortSrcModeS QP_Source_Input_Mode = RF_PORT_SRC_MODE((int)(InputMode_Index + 1));

        if(!SYS.TesterSimulated())
           // RF_ModTest_Reset_RFTester();
        
 
        for ( UnsignedS OutputMode_Index = 0; OutputMode_Index < Output_Modes.GetSize(); ++OutputMode_Index )
        {
            StringS QP_Source_Output = Output_Modes[OutputMode_Index];
            PinM RF_Tester_Measure_Port = Globals::GetTesterPortPin(QP_Source_Output);

            //UnsignedS DSA_Num = DSA_Nums[OutputMode_Index];
            for (UnsignedS GainMode_Index = 1; GainMode_Index < 2; ++GainMode_Index)   // No need for both gain modes on output DSA
            {
                StringS GainModeStr;
                BoolS   GainMode;
                if(GainMode_Index == 0)
                {
                    GainModeStr = "Amp_Off";
                    GainMode = false;
                }
                else
                {
                    GainModeStr = "Amp_On";
                    GainMode = true;
                }

                for ( UnsignedS Freq_Index = 0; Freq_Index < Freqs.GetSize(); ++Freq_Index ) // 
                {
                    TNum = TESTNUM_QP_OUTPUT_DSA + (OutputMode_Index * 50 * TESTNUM_BASE_INCREMENT)
                        + ((GainSelect-1) * 10 * TESTNUM_BASE_INCREMENT)
                        + (Freq_Index * TESTNUM_BASE_INCREMENT) ;

                    FloatS Freq = Freqs[Freq_Index];
                    
                    DSASettingsAndLimits = Globals::ReadSrcFile(DSASettingsFiles[Freq_Index]);

                    RFDIAG.ResetPort (BRICK, QPModule);

                    if(DEBUG_QP_DSA)
                        RFDIAG.DumpPort(BRICK, QPModule);

                    Headers[Freq_Index + 1] = (Freq/1e6).GetText() + "MHz";
                    
                    RF.DeleteSetup("QP_DSA");                   
                    RF.DefineSetup("QP_DSA",RF_Tester_Source_Port,RF_SOURCE_CW,RF_DEFAULT_MODE);           
                    RF.DefineSetup("QP_DSA",RF_Tester_Measure_Port, RF_MEASURE);
                            
                    RF.ResolveSetup("QP_DSA");
                           
                        if (!RFDIAG.GetSetupResolved())
                        {
                        cout << "bad setup" << endl;
                        throw std::exception();
                        }                           
                           
                    RF.SelectSetup( "QP_DSA");  

//                    DSASettingsAndLimits = Globals::ReadSrcFile(DSASettingsFiles[Freq_Index]);
//
//                    RFDIAG.ResetPort (BRICK, QPModule);
//
//                    if(DEBUG_QP_DSA)
//                        RFDIAG.DumpPort(BRICK, QPModule);
//
//                    Headers[Freq_Index + 1] = (Freq/1e6).GetText() + "MHz";

                    if(!SYS.TesterSimulated())
                    {
                    RF.SetSource(RF_Tester_Source_Port, Source_Level, Freq);
                    
                    }

                    RFDIAG.SetPortSrc(BRICK, QPModule, QP_Source_Input_Mode, 0.0, GainMode, OutputMode_Index + 1, 0.0);

                    if(DEBUG_QP_DSA)
                        RFDIAG.DumpPort(BRICK, QPModule);

                    if(!SYS.TesterSimulated())
                    {
                    RF.SetMeasure(RF_Tester_Measure_Port,RF_SCALAR, 0.0, Freq,1e3,UTP);
                         
                    RF.Prepare();
                                    
                    RF.StartMeasure(RF_Tester_Measure_Port);
                    
                    TIME.Wait(0.025);
                    }
                                          
                    
                    TIME.Wait(25msec);
                    FloatM RF_Measure_Level = 0.0;
                    FloatS Measured_Power_Level = -200.0;
                    
                    if(!SYS.TesterSimulated())
                    {
                        RF.ReadPower(RF_Tester_Measure_Port, RF_Measure_Level,SimData);
                        Measured_Power_Level = RF_Measure_Level[SITE_1];
                                              
                        TIME.Wait(0.0);
                    }
                    
                    FloatS RF_Reference_Level = Measured_Power_Level;  //Reference Measure                  
                 
                    DLOG.Text("");
                    DLOG.Text("Testing QP DSA [" + DSA_Num.GetText() + "]" + " with AmpMode: " + GainModeStr + " @ " + (Freq/1e6).GetText() + " MHz");
                    DLOG.Text("Reference Measurement[dBm] = " + RF_Reference_Level.GetText());
                    DLOG.Text("");
                    DLOG.Text("     Source Input Mode: [" + QP_Source_Input_Mode.GetText() + "]");
                    DLOG.Text("");

                    UnsignedS DSA_Setting_Index = 0;
                    for (DSA_Setting_Index = 0; DSA_Setting_Index <DSASettingsAndLimits.GetSize(2); ++DSA_Setting_Index)
                    {   
                        FloatS DSA_Setting = (DSASettingsAndLimits[DSA_Setting_Index][0] - 1.75);

                        if (InputMode_Index == 0 && GainSelect == 0) 
                            Data[0][DSA_Setting_Index] = DSA_Setting;
                        
                        RFDIAG.SetPortSrc(BRICK, QPModule, QP_Source_Input_Mode, 0.0, GainMode, OutputMode_Index + 1, DSA_Setting);
                        TIME.Wait(2msec);

                        if(!SYS.TesterSimulated())
                        {
                        
                        FloatS expectedLevel = RF_Reference_Level-DSA_Setting;
                        
                        RF.SetMeasure(RF_Tester_Measure_Port,RF_SCALAR, (expectedLevel +10.0), Freq,1e3,UTP);
                        RF.Prepare();
                        TIME.Wait(0.025);
                        RF.StartMeasure(RF_Tester_Measure_Port);
                        TIME.Wait(0.025);
                        
                        FloatM1D MyTimeData;
                        RF.ReadTimeDomain (RF_Tester_Measure_Port, RF_DATA_CALIBRATED, MyTimeData, UTL_VOID);
                        
                        FloatM1D MyFreqData;
                        RF.ReadFrequencyDomain (RF_Tester_Measure_Port, RF_LOG_DBM, RF_DATA_CALIBRATED,MyFreqData, UTL_VOID);

                        
                        RF.ReadPower(RF_Tester_Measure_Port, RF_Measure_Level,SimData);
                        TIME.Wait(0.025);
                         
                        }

                        FloatS DSA_Delta_dB = RF_Measure_Level[SITE_1] - RF_Reference_Level;
                        DSA_Deltas_dB[DSA_Setting_Index] = DSA_Delta_dB;

                        TestName = "[" + QP_Source_Input + "] -> [" + QP_Source_Output + "]  ";
                        TestName += "OutputDSA [" + DSA_Num.GetText() + "] Set to " + DSA_Setting.GetText() + " , " + GainModeStr + " @ " + (Freq/1e6).GetText() + "MHz";

                        FloatS LLIM = DSASettingsAndLimits[DSA_Setting_Index][1];
                        FloatS HLIM = DSASettingsAndLimits[DSA_Setting_Index][2];

                        DLOG.Value(DSA_Delta_dB, -DSA_Setting + LLIM, -DSA_Setting + HLIM, "dB", TestName, bin, Test_Failed, ++TNum);

                        Data[Freq_Index + 1][DSA_Setting_Index ] = DSA_Deltas_dB[DSA_Setting_Index] + DSA_Setting;   // Get the error from Set Value
                        TIME.Wait(0.0);
                    }
                    TIME.Wait(0.0);
                
                
                }   // Frequency Loop
                StringS OutputFileName = Globals::GetSavePath()+ "QPDSA_" + GainModeStr + "_" + Globals::GetSerialNum()
                    + "_" + QP_Source_Input + "_to_" + QP_Source_Output + "_DSA" + DSA_Num.GetText() + ".txt";

                WriteSVArray(Data, Headers, OutputFileName);

                DLOG.Text("");
                DLOG.Text("Output DSA Test Data Saved");
                DLOG.Text("To Plot:\n /ltx/python/plot_tabular_data.py " + OutputFileName);
                DLOG.Text("");

                TIME.Wait(0.0);
            }    //Gain Loop
            TIME.Wait(0.0);
        
        } // Port Loop
        TIME.Wait(0.0);  
    }    // Input loop 

    RFDIAG.ResetPort (BRICK, QPModule);
    if(!SYS.TesterSimulated())
    
    //RFGeneratorCommandS RF_GENERATOR_COMMAND(9)
       // RF_ModTest_Reset_RFTester();
    
    if (Test_Failed == true)
        TestResult= TM_FAIL;    
    else
        TestResult= TM_PASS;        

    DLOG.Text("");
    DLOG.Text(" End of Quad-Port Input DSA Tests ");
    DLOG.Text("Result: " + TestResult.GetText() );
    DLOG.Text("");
    RF.DeleteSetup("QP_DSA"); 
    
    RF_ModTest_Reset_RF32Tester();
    return TestResult;
}

