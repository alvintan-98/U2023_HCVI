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
                        //RFDIAG.DumpPort(2, QPModule);
                        
                       
                        RF.ReadPower(RF_Tester_Measure_Port, RF_Measure_Level,SimData);
                        Measured_Power_Level = RF_Measure_Level[SITE_1];
                        
                        TIME.Wait(0.0);
                    }
                    
                    FloatS RF_Reference_Level = Measured_Power_Level;  //Reference Measure
                    
                    DLOG.Text("");
                    DLOG.Text("Testing QP DSA REF [" + DSA_Num.GetText() + "]" + " with AmpMode: " + GainModeStr + " @ " + (Freq/1e6).GetText() + " MHz");
                    DLOG.Text("Reference Measurement[dBm] = " + RF_Reference_Level.GetText());
                    if(GainMode_Index == 0)
                    {
                    DLOG.Value(RF_Reference_Level, -15,  -10, "dB", TestName, bin, Test_Failed, ++TNum);
                    }
                    else
                    {
                    DLOG.Value(RF_Reference_Level, 1,  5, "dB", TestName, bin, Test_Failed, ++TNum);
                    }
                    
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
                StringS OutputFileName = Globals::GetSavePath()+ "QPINPUTDSA_" + GainModeStr + "_" + Globals::GetSerialNum()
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
           

        RFPortSrcModeS QP_Source_Input_Mode = RF_PORT_SRC_MODE((int)(InputMode_Index + 1));

        if(!SYS.TesterSimulated())
           // RF_ModTest_Reset_RFTester();
        
 
        for ( UnsignedS OutputMode_Index = 0; OutputMode_Index < Output_Modes.GetSize(); ++OutputMode_Index )
        {
            StringS QP_Source_Output = Output_Modes[OutputMode_Index];
            PinM RF_Tester_Measure_Port = Globals::GetTesterPortPin(QP_Source_Output);
            UnsignedS DSA_Num = DSA_Nums[InputMode_Index];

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
                    DLOG.Value(RF_Reference_Level, 1,  5, "dB", TestName, bin, Test_Failed, ++TNum);
                    DLOG.Text("");
                    DLOG.Text("     Source Input Mode: [" + QP_Source_Input_Mode.GetText() + "]");
                    DLOG.Text("");

                    UnsignedS DSA_Setting_Index = 0;
                    for (DSA_Setting_Index = 0; DSA_Setting_Index <DSASettingsAndLimits.GetSize(2); ++DSA_Setting_Index)
                    {   
                        FloatS DSA_Setting = (DSASettingsAndLimits[DSA_Setting_Index][0]);  // - 1.75);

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
                StringS OutputFileName = Globals::GetSavePath()+ "QPOUTPUTDSA_" + GainModeStr + "_" + Globals::GetSerialNum()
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

TMResultS QPVectorDSA(FloatS1D Freqs, IntS UTP, BoolS debugPlot )
{
    TMResultS       TestResult        = TM_PASS;
    BoolM           Test_Failed     = false;
    StringS         bin = "Fail";
    StringS         TestName = "";
    UnsignedS       TNum = 0;

    FloatS          Source_Level = -20;  //TODO: was -20 Rachid
    BoolS           LOLowFreq;
    FloatS          LO_Level = -200.0;
    double          testFreq[1]; 
    
    PinM               LOPort, IFInput;
    
    const char*     input_modes[] = {"J7", "J8"};
    StringS1D       Input_Modes(input_modes);

    const char*     output_modes[] = {"J1", "J4", "J2", "J3"};
    const char*     QP_receive_inputs[4] = {"J1","J4","J2","J3"};
    StringS1D       QP_Receive_Inputs(QP_receive_inputs);
    StringS1D       Output_Modes(output_modes);
    
    LOPort = Globals::GetTesterPortPin("J6");    // J6 //Connect to RF32_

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
    FloatS ifFreq = 1.101e6;
    testFreq[0] = ifFreq;
    FloatS LO_Freq = -1.0;

    UnsignedS       GainSelect;
    RFDIAG.ResetPort(BRICK, QPModule);
    //PinML dspPin = "Slot12_DIG_1"; //Pax
    PinML dspPin = "Slot16_DIG_1"; //RxRack3
    DSP.Initialize( dspPin);
    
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
        
        printf ("Output_Modes %d \n", Output_Modes.GetSize());
        
 
        for ( IntS OutputMode_Index = 0; OutputMode_Index < 4; ++OutputMode_Index )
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
                    StringS ReceivePort = QP_Receive_Inputs[1 - 1];  
                    FloatS Source_CalFactor = Globals::Get_Modtest_SourceCalFactor(Freq, ReceivePort);
                    QP_Get_LO_Settings(Freq, ifFreq, LO_Freq, LO_Level, LOLowFreq);
                    FloatS LO_CalFactor = Globals::Get_Modtest_SourceCalFactor(Freq, "J6");
                    
                    DSASettingsAndLimits = Globals::ReadSrcFile(DSASettingsFiles[Freq_Index]);

                    RFDIAG.ResetPort (BRICK, QPModule);
                    

                    if(DEBUG_QP_DSA)
                        RFDIAG.DumpPort(BRICK, QPModule);

                    Headers[Freq_Index + 1] = (Freq/1e6).GetText() + "MHz";
                    PinM LO_Tester_Source_Port = LOPort;
                    
                    RF.DeleteSetup("QP_DSA");                   
                    RF.DefineSetup("QP_DSA",RF_Tester_Source_Port, RF_SOURCE_CW);           
                    RF.DefineSetup("QP_DSA",LO_Tester_Source_Port, RF_SOURCE_CW);
                            
                    RF.ResolveSetup("QP_DSA");
                           
                        if (!RFDIAG.GetSetupResolved())
                        {
                        cout << "bad setup" << endl;
                        throw std::exception();
                        }                           
                           
                    RF.SelectSetup( "QP_DSA"); 
                    
                    FloatS Generator_Source_Level = FloatS(Source_Level) + Source_CalFactor;    
                    FloatS Generator_LO_Level = LO_Level + LO_CalFactor;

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
                    RF.SetSource(LO_Tester_Source_Port, Generator_LO_Level, LO_Freq);
                    RFDIAG.SetPortSrcInput(BRICK, QPModule, RF_PORT_SRC_MODE_A, 0.0, false); //source signa from J8
                    RFDIAG.SetPortSrcOutput(BRICK, QPModule, OutputMode_Index + 1, 0);
                    
                    }
                     FloatS VectorDSA = 0.0;
                    //RFDIAG.SetPortSrc(BRICK, QPModule, QP_Source_Input_Mode, 0.0, GainMode, OutputMode_Index + 1, 0.0);
                    //RFDIAG.SetPortRcv(BRICK, QPModule, OutputMode_Index, RF_PORT_RCV_MODE_INCIDENT,0.0, true, true, RF_PORT_DISCRIMINATOR_BYPASS, false, false, false, RF_PORT_DIPLEXER_400MHZ, 0.0, RF_RD_FILTER_LP_200MHZ, 0.0);
                    
                    RFDIAG.SetPortRcv(BRICK, QPModule, OutputMode_Index + 1, RF_PORT_RCV_MODE_INCIDENT,0.0, true, true, RF_PORT_DISCRIMINATOR_BYPASS, false, false, false, RF_PORT_DIPLEXER_400MHZ, 0.0, RF_RD_FILTER_LP_200MHZ, 0.0);

                    
                    
                    if(DEBUG_QP_DSA)
                        RFDIAG.DumpPort(BRICK, QPModule);

                    /*if(!SYS.TesterSimulated())
                    {
                    RF.SetMeasure(RF_Tester_Measure_Port,RF_SCALAR, 0.0, Freq,1e3,UTP);
                         
                    RF.Prepare();
                                    
                    RF.StartMeasure(RF_Tester_Measure_Port);
                    
                    TIME.Wait(0.025);
                    }*/
                                          
                    
                    TIME.Wait(25msec);
                    FloatM RF_Measure_Level = 0.0;
                    FloatS Measured_Power_Level = -200.0;
                    
                    //Measured_Power_Level = hsbDigMeasure(testFreq);  //use Dighsb User coax connection
                    
                    Measured_Power_Level = dsptest_dual_raven_2(dspPin, 400e6, 1, false, 1.101e6);
                    /*if(!SYS.TesterSimulated())
                    {
                        RF.ReadPower(RF_Tester_Measure_Port, RF_Measure_Level,SimData);
                        Measured_Power_Level = RF_Measure_Level[SITE_1];
                                              
                        TIME.Wait(0.0);
                    }*/
                    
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
                        FloatS DSA_Setting = (DSASettingsAndLimits[DSA_Setting_Index][0]);  // - 1.75);

                        if (InputMode_Index == 0 && GainSelect == 0) 
                            Data[0][DSA_Setting_Index] = DSA_Setting;
                        
                        //RFDIAG.SetPortSrc(BRICK, QPModule, QP_Source_Input_Mode, 0.0, GainMode, OutputMode_Index + 1, DSA_Setting);
                        //RFDIAG.SetPortRcv(BRICK, QPModule, OutputMode_Index, RF_PORT_RCV_MODE_INCIDENT,0.0, true, true, RF_PORT_DISCRIMINATOR_BYPASS, false, false, false, RF_PORT_DIPLEXER_400MHZ, 0.0, RF_RD_FILTER_LP_200MHZ, DSA_Setting);
                        RFDIAG.SetPortRcv(BRICK, QPModule, OutputMode_Index + 1, RF_PORT_RCV_MODE_INCIDENT,0.0, true, true, RF_PORT_DISCRIMINATOR_BYPASS, false, false, false, RF_PORT_DIPLEXER_400MHZ, 0.0, RF_RD_FILTER_LP_200MHZ, DSA_Setting);

                        TIME.Wait(2msec);

                        /*if(!SYS.TesterSimulated())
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
                         
                        }*/
                        TIME.Wait(0.025);
                        //RF_Measure_Level[SITE_1] = hsbDigMeasure(testFreq); 
                        RF_Measure_Level[SITE_1] = dsptest_dual_raven_2(dspPin, 400e6, 1, false, 1.101e6);

                        FloatS DSA_Delta_dB = RF_Measure_Level[SITE_1] - RF_Reference_Level;
                        DSA_Deltas_dB[DSA_Setting_Index] = DSA_Delta_dB;

                        TestName = "[" + QP_Source_Input + "] -> [" + QP_Source_Output + "]  ";
                        TestName += "VectorDSA [" + DSA_Num.GetText() + "] Set to " + DSA_Setting.GetText() + " , " + GainModeStr + " @ " + (Freq/1e6).GetText() + "MHz";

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

TMResultS QPIFDSA_New(FloatS1D Freqs, FloatS ifFreq)
{
    TMResultS       TestResult        = TM_PASS;
    BoolM           Test_Failed     = false;
    StringS         bin = "Fail";
    StringS         TestName = "";
    UnsignedS       TNum = 0;
    BoolS           LOLowFreq;
    FloatS          Source_Level = -60.0;   
    FloatS          LO_Level = -200.0;

    double          testFreq[1]; 
    const char*     output_modes[1] = {"J5"};
    StringS1D       Output_Modes(output_modes);

    const char*     input_modes[4] = {"J1", "J4", "J2", "J3"};
    StringS1D       Input_Modes(input_modes);

    const unsigned  dsa_nums[] = {7};
    UnsignedS1D     DSA_Nums(dsa_nums);
    const           FloatM SimData;
    
    PinM               LOPort, IFInput;
    PinML               rfSrcPins;
    IFInput = Globals::GetTesterPortPin("J5");   // J5 //Connect to RF32_
    LOPort = Globals::GetTesterPortPin("J6");    // J6 //Connect to RF32_
    
    const char*     QP_receive_inputs[4] = {"J1","J4","J2","J3"};
    StringS1D       QP_Receive_Inputs(QP_receive_inputs);

 
    rfSrcPins = Globals::GetTesterPortPins("J1,J4,J2,J3");

    UnsignedS       BRICK = Globals::GetBrick();//4; 
    UnsignedS       QPModule = Globals::GetModule();//1; 
    const char* testNames[1] = {"DSA_"};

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
    
    IntS FreqIndexStep = 1;
    TNum = TESTNUM_QP_IF_DSA;

    Headers[0]      = "DSA_Setting";
    
        
    Headers[0]  = "Freq [MHz]";
                                
    StringS1D freqFiles, testNamesS1D(testNames);
    freqFiles = Globals::SearchSrcFiles(testNamesS1D);  // Find Frequency File Associated With Tests.. File found with testNames
                                                               
    FloatS ExpectedMeas = 0.0;
    testFreq[0] = ifFreq;
    
    FloatS LO_Freq = -1.0;
    
    UnsignedS       GainSelect;
    
    
  
   RFDIAG.ResetPort(BRICK, QPModule);
    for (UnsignedS InputMode_Index = 0; InputMode_Index < 2; ++InputMode_Index)
    {
        StringS QP_Source_Input = Input_Modes[InputMode_Index];
        PinM RF_Tester_Source_Port = Globals::GetTesterPortPin(QP_Source_Input);
        UnsignedS DSA_Num = DSA_Nums[InputMode_Index];

        RFPortSrcModeS QP_Source_Input_Mode = RF_PORT_SRC_MODE((int)(InputMode_Index + 1));

        if(!SYS.TesterSimulated())
                     
                for ( UnsignedS Freq_Index = 0; Freq_Index < Freqs.GetSize(); ++Freq_Index )  
                {
                FloatS SourceFrequency = Freqs[Freq_Index];
                QP_Get_LO_Settings(SourceFrequency, ifFreq, LO_Freq, LO_Level, LOLowFreq);
                
                 //StringS ReceivePort = QP_Receive_Inputs[RecvPort_Index - 1];  
                 StringS ReceivePort = QP_Receive_Inputs[1 - 1];  
                FloatS Source_CalFactor = Globals::Get_Modtest_SourceCalFactor(SourceFrequency, ReceivePort);
                // Should use LO_Freq for the LO_CalFactor but that is not a calibrated frequency
                FloatS LO_CalFactor = Globals::Get_Modtest_SourceCalFactor(SourceFrequency, "J6");
                
                
                    TNum = TESTNUM_QP_IF_DSA + (InputMode_Index * 50 * TESTNUM_BASE_INCREMENT)
                        + ((GainSelect-1) * 10 * TESTNUM_BASE_INCREMENT)
                        + (Freq_Index * TESTNUM_BASE_INCREMENT) ;

                    FloatS Freq = Freqs[Freq_Index];
                                   

                    DSASettingsAndLimits = Globals::ReadSrcFile(DSASettingsFiles[Freq_Index]);

                    RFDIAG.ResetPort (BRICK, QPModule);

                    if(DEBUG_QP_DSA)
                        RFDIAG.DumpPort(BRICK, QPModule);

                    Headers[Freq_Index + 1] = (Freq/1e6).GetText() + "MHz";
                    
                    PinM LO_Tester_Source_Port = LOPort;
                    RF.DefineSetup("QP_IF_DSA",LO_Tester_Source_Port,RF_SOURCE_CW); 
                    RF.DefineSetup("QP_IF_DSA",RF_Tester_Source_Port,RF_SOURCE_CW); 
                    RF.ResolveSetup("QP_IF_DSA");       
                            
                   
                           
                        if (!RFDIAG.GetSetupResolved())
                        {
                        cout << "bad setup" << endl;
                        throw std::exception();
                        }                           
                           
                    RF.SelectSetup( "QP_IF_DSA");  
                    
                    FloatS Generator_Source_Level = FloatS(Source_Level) + Source_CalFactor;    
                    FloatS Generator_LO_Level = LO_Level + LO_CalFactor;
                      
                
                
                
                RF.SetSource(RF_Tester_Source_Port, Generator_Source_Level, SourceFrequency);    
                
                RF.SetSource(LO_Tester_Source_Port, Generator_LO_Level, LO_Freq);
                RFDIAG.SetPortRcv (
                                    BRICK,
                                    QPModule,
                                    InputMode_Index +1,                  // RFDUTPORT
                                    RF_PORT_RCV_MODE_SCALAR,                // Scalar or Vector
                                    0.0,                                    // Output DSA
                                    true,                                  // LNA1                    
                                    true,                                  // LNA2
                                    RF_PORT_DISCRIMINATOR_BYPASS,           // Discriminator    
                                    true,                                  // LNA3
                                    false,                                 // LOTerminated
                                    true,                              // LOFrequency
                                    RF_PORT_DIPLEXER_7MHZ,                  // IFDiplexer    
                                    0.0,                                    // IFDSA
                                    RF_PORT_FILTER_BP_1MHZ,                // IFFilter
                                    0.0);                                   // Vector DSA


                    if(DEBUG_QP_DSA)
                        RFDIAG.DumpPort(BRICK, QPModule);

                    TIME.Wait(25msec);
                    FloatM RF_Measure_Level = 0.0;
                    FloatS Measured_Power_Level = -200.0;
               
                    //Measured_Power_Level = hsbDigMeasure(testFreq);  //use Dighsb User coax connection
                    //PinML dspPin = "Slot12_DIG_1";  //Pax
                    PinML dspPin = "Slot16_DIG_1";  //RxRack3
                    Measured_Power_Level = dsptest_dual_raven_2(dspPin, 400e6, 1, false, 1.101e6);
                    
                    FloatS RF_Reference_Level = Measured_Power_Level;  //Reference Measure
                    
                    DLOG.Text("");
                    DLOG.Text("Testing QP IF DSA [" + DSA_Num.GetText() + "]"  + " @ " + (Freq/1e6).GetText() + " MHz");
                    DLOG.Text("Reference Measurement[dBm] = " + RF_Reference_Level.GetText());
                    DLOG.Text("");
                    //DLOG.Text("     Source Input Mode: [" + QP_Source_Input_Mode.GetText() + "]");
                    DLOG.Text("");

                    UnsignedS DSA_Setting_Index = 0;
                    for (DSA_Setting_Index = 0; DSA_Setting_Index <DSASettingsAndLimits.GetSize(2); ++DSA_Setting_Index)
                    {   
                        FloatS DSA_Setting = DSASettingsAndLimits[DSA_Setting_Index][0];
                        
                       // Generator_Source_Level = Generator_Source_Level; // + DSA_Setting;
                       // RF.SetSource(RF_Tester_Source_Port, Generator_Source_Level, SourceFrequency);
                       // TIME.Wait(50msec);

                        //if (InputMode_Index == 0 && GainSelect == 0) 
                            Data[0][DSA_Setting_Index] = DSA_Setting;
                        RFDIAG.SetPortRcvIF(BRICK,QPModule , RF_PORT_DIPLEXER_7MHZ,DSA_Setting, RF_PORT_FILTER_BP_1MHZ);
                        
                        TIME.Wait(25msec);
                        
                        //RF_Measure_Level[SITE_1] = hsbDigMeasure(testFreq);
                        RF_Measure_Level[SITE_1] = dsptest_dual_raven_2(dspPin, 400e6, 1, false, 1.101e6);

                        
                           //TIME.Wait(25msec);
                        

                        FloatS DSA_Delta_dB = RF_Measure_Level[SITE_1] - RF_Reference_Level;
                        DSA_Deltas_dB[DSA_Setting_Index] = DSA_Delta_dB;

                        TestName = "[" + QP_Source_Input + "] -> [" + Output_Modes[0] + "]  ";
                        TestName += "IF_DSA [" + DSA_Num.GetText() + "] Set to " + DSA_Setting.GetText() +  " @ " + (Freq/1e6).GetText() + "MHz";

                        FloatS LLIM = DSASettingsAndLimits[DSA_Setting_Index][1];
                        FloatS HLIM = DSASettingsAndLimits[DSA_Setting_Index][2];

                        DLOG.Value(DSA_Delta_dB, -DSA_Setting + LLIM, -DSA_Setting + HLIM, "dB", TestName, bin, Test_Failed, ++TNum);
                        Data[Freq_Index + 1][DSA_Setting_Index ] = DSA_Deltas_dB[DSA_Setting_Index] + DSA_Setting;   // Get the error from Set Value
                        TIME.Wait(0.0);
                    }
                    TIME.Wait(0.0);
                
                
                }   // Frequency Loop
                StringS OutputFileName = Globals::GetSavePath()+ "QPIFDSA" + "_" + Globals::GetSerialNum()
                    + "_" + QP_Source_Input + "_to_" + Output_Modes[0] + "_DSA" + DSA_Num.GetText() + ".txt";

                WriteSVArray(Data, Headers, OutputFileName);

                DLOG.Text("");
                DLOG.Text("DSA Test Data Saved");
                DLOG.Text("To Plot:\n /ltx/python/plot_tabular_data.py " + OutputFileName);
                DLOG.Text("");

                TIME.Wait(0.0);
                  
     
    }    // Input loop 
    RF.SetSource(LOPort, -100.0, LO_Freq);
    RFDIAG.ResetPort (BRICK, QPModule);
    if(!SYS.TesterSimulated())

    if (Test_Failed == true)
        TestResult= TM_FAIL;    
    else
        TestResult= TM_PASS;        

    DLOG.Text("");
    DLOG.Text(" End of Quad-Port IF DSA Tests ");
    DLOG.Text("Result: " + TestResult.GetText() );
    DLOG.Text("");
    RF.DeleteSetup("QP_IF_DSA");
    
    RF_ModTest_Reset_RF32Tester();
    
    return TestResult;
}


TMResultS QPVectorDSA_ver2(FloatS1D Freqs, IntS UTP, BoolS debugPlot )
{
    TMResultS       TestResult        = TM_PASS;
    BoolM           Test_Failed     = false;
    StringS         bin = "Fail";
    StringS         TestName = "";
    UnsignedS       TNum = 0;

    FloatS          Source_Level = 0;  //TODO: was -20 Rachid
    BoolS           LOLowFreq;
    FloatS          LO_Level = -200.0;
    double          testFreq[1]; 
    
    PinM               LOPort, IFInput;
    
    const char*     input_modes[] = {"J1", "J4", "J2", "J3"};
    StringS1D       Input_Modes(input_modes);

    const char*     output_modes[] = {"J1", "J4", "J2", "J3"};
    const char*     QP_receive_inputs[4] = {"J1","J4","J2","J3"};
    StringS1D       QP_Receive_Inputs(QP_receive_inputs);
    StringS1D       Output_Modes(output_modes);
    
    LOPort = Globals::GetTesterPortPin("J6");    // J6 //Connect to RF32_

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
    FloatS ifFreq = 1.101e6;
    testFreq[0] = ifFreq;
    FloatS LO_Freq = -1.0;

    UnsignedS       GainSelect;
    RFDIAG.ResetPort(BRICK, QPModule);
    PinML dspPin = "Slot11_DIG_1"; //Pax
    //PinML dspPin = "Slot16_DIG_1"; //RxRack3
    DSP.Initialize( dspPin);
    
    IntS PortNumStart = 1;
    IntS PortNumStop = 4; 
    FloatS1D FArray;
    
   // RFDIAG.ResetPort(BRICK, QPModule);

    for (UnsignedS InputMode_Index = 0; InputMode_Index < 4; ++InputMode_Index)   // No need for both input modes on output DSA
    {
        StringS QP_Source_Input = Input_Modes[InputMode_Index];
        PinM RF_Tester_Source_Port = Globals::GetTesterPortPin(QP_Source_Input);
        UnsignedS DSA_Num = DSA_Nums[InputMode_Index];   

        RFPortSrcModeS QP_Source_Input_Mode = RF_PORT_SRC_MODE((int)(InputMode_Index + 1));

        if(!SYS.TesterSimulated())
           // RF_ModTest_Reset_RFTester();
        
        //printf ("Output_Modes %d \n", Output_Modes.GetSize());
        
                for ( UnsignedS Freq_Index = 0; Freq_Index < Freqs.GetSize(); ++Freq_Index ) // 
                {
                    TNum = TESTNUM_QP_OUTPUT_DSA + (1 * 50 * TESTNUM_BASE_INCREMENT)
                        + ((GainSelect-1) * 10 * TESTNUM_BASE_INCREMENT)
                        + (Freq_Index * TESTNUM_BASE_INCREMENT) ;

                    FloatS Freq = Freqs[Freq_Index];
                    StringS ReceivePort = QP_Receive_Inputs[1 - 1];  
                    FloatS Source_CalFactor = Globals::Get_Modtest_SourceCalFactor(Freq, ReceivePort);
                    QP_Get_LO_Settings(Freq, ifFreq, LO_Freq, LO_Level, LOLowFreq);
                    FloatS LO_CalFactor = Globals::Get_Modtest_SourceCalFactor(Freq, "J6");
                    
                    DSASettingsAndLimits = Globals::ReadSrcFile(DSASettingsFiles[Freq_Index]);

                    RFDIAG.ResetPort (BRICK, QPModule);
                    

                    if(DEBUG_QP_DSA)
                        RFDIAG.DumpPort(BRICK, QPModule);

                    Headers[Freq_Index + 1] = (Freq/1e6).GetText() + "MHz";
                    PinM LO_Tester_Source_Port = LOPort;
                    
                    RF.DeleteSetup("QP_DSA");                   
                    RF.DefineSetup("QP_DSA",RF_Tester_Source_Port, RF_SOURCE_CW);           
                    RF.DefineSetup("QP_DSA",LO_Tester_Source_Port, RF_SOURCE_CW);
                            
                    RF.ResolveSetup("QP_DSA");
                           
                        if (!RFDIAG.GetSetupResolved())
                        {
                        cout << "bad setup" << endl;
                        throw std::exception();
                        }                           
                           
                    RF.SelectSetup( "QP_DSA"); 
                    
                    FloatS Generator_Source_Level = FloatS(Source_Level) + Source_CalFactor;    
                    FloatS Generator_LO_Level = LO_Level + LO_CalFactor;

                    if(!SYS.TesterSimulated())
                    {
                    RF.SetSource(RF_Tester_Source_Port, Source_Level, Freq);
                    RF.SetSource(LO_Tester_Source_Port, Generator_LO_Level, LO_Freq);
             
                    }
                     FloatS VectorDSA = 0.0;

                    RFDIAG.SetPortRcv(BRICK, QPModule, InputMode_Index + 1, RF_PORT_RCV_MODE_REFLECTED_TERM,0.0, true, true, RF_PORT_DISCRIMINATOR_BYPASS, false, false, false, RF_PORT_DIPLEXER_400MHZ, 0.0, RF_RD_FILTER_LP_200MHZ, 0.0);

                    
                    
                    if(DEBUG_QP_DSA)
                        RFDIAG.DumpPort(BRICK, QPModule);

                 TIME.Wait(25msec);
                    FloatM RF_Measure_Level = 0.0;
                    FloatS Measured_Power_Level = -200.0;
                    
                    //Measured_Power_Level = hsbDigMeasure(testFreq);  //use Dighsb User coax connection
                    
                    Measured_Power_Level = dsptest_dual_raven_2(dspPin, 400e6, 1, false, 1.101e6);
                  
                    FloatS RF_Reference_Level = Measured_Power_Level;  //Reference Measure                  
                 
                    DLOG.Text("");
                    DLOG.Text("Testing QP DSA [" + DSA_Num.GetText() + "]" + " with AmpMode: "  + " @ " + (Freq/1e6).GetText() + " MHz");
                    DLOG.Text("Reference Measurement[dBm] = " + RF_Reference_Level.GetText());
                    DLOG.Value(RF_Reference_Level, -3,  3, "dB", TestName, bin, Test_Failed, ++TNum);
                    DLOG.Text("");
                    //DLOG.Text("     Source Input Mode: [" + QP_Source_Input_Mode.GetText() + "]");
                    DLOG.Text("");

                    UnsignedS DSA_Setting_Index = 0;
                    for (DSA_Setting_Index = 0; DSA_Setting_Index <DSASettingsAndLimits.GetSize(2); ++DSA_Setting_Index)
                    {   
                        FloatS DSA_Setting = (DSASettingsAndLimits[DSA_Setting_Index][0]);  // - 1.75);

                        if (InputMode_Index == 0 && GainSelect == 0) 
                            Data[0][DSA_Setting_Index] = DSA_Setting;
                        
                        RFDIAG.SetPortRcv(BRICK, QPModule, InputMode_Index + 1, RF_PORT_RCV_MODE_REFLECTED_TERM,0.0, true, true, RF_PORT_DISCRIMINATOR_BYPASS, false, false, false, RF_PORT_DIPLEXER_400MHZ, 0.0, RF_RD_FILTER_LP_200MHZ, DSA_Setting);

                        TIME.Wait(2msec);

                        TIME.Wait(0.025);
                        //RF_Measure_Level[SITE_1] = hsbDigMeasure(testFreq); 
                        RF_Measure_Level[SITE_1] = dsptest_dual_raven_2(dspPin, 400e6, 1, false, 1.101e6);

                        FloatS DSA_Delta_dB = RF_Measure_Level[SITE_1] - RF_Reference_Level;
                        DSA_Deltas_dB[DSA_Setting_Index] = DSA_Delta_dB;

                        TestName = "[" + QP_Source_Input + "] -> [J5] ";
                        TestName += "VectorDSA [" + DSA_Num.GetText() + "] Set to " + DSA_Setting.GetText() + " , "  + " @ " + (Freq/1e6).GetText() + "MHz";

                        FloatS LLIM = DSASettingsAndLimits[DSA_Setting_Index][1];
                        FloatS HLIM = DSASettingsAndLimits[DSA_Setting_Index][2];

                        DLOG.Value(DSA_Delta_dB, -DSA_Setting + LLIM, -DSA_Setting + HLIM, "dB", TestName, bin, Test_Failed, ++TNum);

                        Data[Freq_Index + 1][DSA_Setting_Index ] = DSA_Deltas_dB[DSA_Setting_Index] + DSA_Setting;   // Get the error from Set Value
                        TIME.Wait(0.0);
                    }
                    TIME.Wait(0.0);
                
                
                }   // Frequency Loop
                StringS OutputFileName = Globals::GetSavePath()+ "QPVECTORDSA_"  + "_" + Globals::GetSerialNum()
                    + "_" + QP_Source_Input + "_to_"  + "_DSA" + DSA_Num.GetText() + ".txt";

                WriteSVArray(Data, Headers, OutputFileName);

                DLOG.Text("");
                DLOG.Text("Output DSA Test Data Saved");
                DLOG.Text("To Plot:\n /ltx/python/plot_tabular_data.py " + OutputFileName);
                DLOG.Text("");

                TIME.Wait(0.0);
            //}    //Gain Loop
            TIME.Wait(0.0);
        
        //} // Port Loop
        TIME.Wait(0.0);  
    }    // Input loop 
    RFDIAG.ResetPort (BRICK, QPModule);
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
