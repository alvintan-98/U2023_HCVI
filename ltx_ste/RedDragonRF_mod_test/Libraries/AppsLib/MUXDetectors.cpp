#include <UnisonDiag.h>
#include "RF32.h"
//#include "mathConstants.h"
#include <iostream>
#include <iomanip>
using namespace std;
//#include "TesterApi.h"
//#include "StiUnits.h"
#include "DiagCommonSupport.h"

//This test will source on input J5 and then J8 to test the detectors. The RF level will vary
//over a 50dB range. The test frequencies will be 100, 1000, 2000, 3000, 4000, 5000, 6000 MHz.

TMResultS MUXDetectors()
{
    TMResultS       TestResult        = TM_PASS;
    BoolM           Test_Failed     = false;
    StringS         bin = "Fail";
    StringS         TestName = "";

    UnsignedS       BRICK = Globals::GetBrick(); //4; // RFDIAG.ProbeTestModule();
    UnsignedS       MUX = Globals::GetModule(); //1;

    const char*     input_modes[] = {"J6", "J8"};
    StringS1D       Input_Modes(input_modes);

    RFMuxMonitorS   MUX_Detectors[] = { RF_MUX_DETECTOR_1, RF_MUX_DETECTOR_2 };

    double          source_levels[] = {-30.0, -25.0, -20.0, -15.0, -10.0, -5.0, 0.0, 5.0, 10.0};
    FloatS1D        Source_Levels(source_levels);

    double          freqs[] = {10e6, 101e6, 201e6, 300e6, 400e6, 500e6, 600e6, 1000e6, 2000e6, 3000e6, 4000e6, 5000e6, 6000e6, 7000e6, 8000e6 };
    FloatS1D        Freqs(freqs);

    double          lowlimits[9] = {1.50, 1.36, 1.23, 1.10, 0.99, 0.87, 0.76, 0.63, 0.49};   //based on 3sigma
    double          highlimits[9] = {2.35, 2.26, 2.14, 2.02, 1.89, 1.76, 1.63, 1.52, 1.40};
    
    FloatS2D        Data(Freqs.GetSize(), Source_Levels.GetSize() + 1, 0.0);
    StringS1D       Headers(Source_Levels.GetSize() + 1);
    Headers[0]      = "Freq[MHz]";
    
    RFDIAG.ResetMux (BRICK, MUX);
    
    RF_ModTest_Reset_RF32Tester();

    //RFDIAG.SetMuxInput(BRICK, MUX,  RF_MUX_2TONE,0.0);
    
    for (UnsignedS Input_Mode_Index = 0 ; Input_Mode_Index < Input_Modes.GetSize(); ++Input_Mode_Index)
    {
        StringS MUX_Input_Port = Input_Modes[Input_Mode_Index];
        //RF_PORT RF_Tester_Source_Port = Globals::GetTesterPort(MUX_Input_Port);
        PinM RF_Tester_Source_Port = Globals::GetTesterPortPin(MUX_Input_Port);
        RFMuxMonitorS MUX_Detector = MUX_Detectors[Input_Mode_Index];

        UnsignedS  TNum = TESTNUM_MUX_DETECTORS + (Input_Mode_Index * TESTNUM_BASE_INCREMENT);

        Data = 0.0;
        
         RF.DefineSetup("MuxDetector",RF_Tester_Source_Port,RF_SOURCE_CW,RF_DEFAULT_MODE);           
         RF.ResolveSetup("MuxDetector");
						
        	if (!RFDIAG.GetSetupResolved())
            {
                cout << "bad setup" << endl;
                throw std::exception();
            }
       
					RF.SelectSetup("MuxDetector"); 
    
        for (UnsignedS Freq_Index = 0; Freq_Index < Freqs.GetSize(); ++Freq_Index ) 
        {
            FloatS Freq = Freqs[Freq_Index];
            Data[Freq_Index][0] = Freq / 1.0e6;
            for (UnsignedS Source_Level_Index = 0; Source_Level_Index < Source_Levels.GetSize(); ++Source_Level_Index)
            
            { 
                FloatS Source_Level = Source_Levels[Source_Level_Index];
                FloatS LLIM = lowlimits[Source_Level_Index];
                FloatS HLIM = highlimits[Source_Level_Index];

                if (Freq_Index == 0)
                    Headers[Source_Level_Index+1] = Source_Level.GetText() + " dBm";
                    
                RF.SetSource(RF_Tester_Source_Port, Source_Level, Freq);

                if(MUX_Input_Port == "J6") {
                    RFDIAG.SetMuxInput(BRICK, MUX, RF_MUX_INPUT_A, 0.0);
                    RFDIAG.SetMuxInput(BRICK, MUX, RF_MUX_ISOLATED, 0.0);
                    }
                else {
                    RFDIAG.SetMuxInput(BRICK, MUX, RF_MUX_INPUT_B, 0.0);
                    RFDIAG.SetMuxInput(BRICK, MUX,  RF_MUX_ISOLATED, 0.0);
                    }
                //Rf16ConnectSource(RF16_SOURCEA, RF_Tester_Source_Port);  
                //Rf16SourceA(RF_Tester_Source_Port, Source_Level, Freq); 
                TIME.Wait(25msec);

                FloatS Detector_V = 0.0;
                
                UnsignedS Value   = 0x00CA; 
                UnsignedS Address = 0x0C;
                RFDIAG.WriteMuxRegister(BRICK, MUX, Address,  Value); //close SW111 and SW115 for Dectector path
                Value = RFDIAG.ReadMuxRegister(BRICK, MUX, Address);
                Value = RFDIAG.ReadMuxRegister(BRICK, MUX, Address);

                // Read Det V on Detector Directly Connected to MUX Source Input
                Detector_V = RFDIAG.ReadMuxMonitor(BRICK, MUX, MUX_Detector) ;

                RFMuxMonitorS MUX_Detector = MUX_Detectors[Input_Mode_Index];

                TestName = "[" + MUX_Input_Port + "] -> [" + MUX_Detector.GetText() + "] @ " 
                    + Source_Level.GetText() + "dBm  & " + (Freq/1e6).GetText() + "MHz";

                DLOG.Value(Detector_V,LLIM, HLIM, "V", TestName, bin, Test_Failed, ++TNum);
                
                Data[Freq_Index][Source_Level_Index+1] = Detector_V;
            
                // Read Det V on Detector Connected to OTHER MUX Source Input

                UnsignedS MyIndex = (Input_Mode_Index+1) % 1;
                MyIndex = (Input_Mode_Index+1) % 2;

                MUX_Detector = MUX_Detectors[(Input_Mode_Index+1) % 2];

                Detector_V = RFDIAG.ReadMuxMonitor(BRICK, MUX, MUX_Detector) ;

                TestName = "[" + MUX_Input_Port + "] -> [" + MUX_Detector.GetText() + "] @ " 
                    + Source_Level.GetText() + "dBm  & " + (Freq/1e6).GetText() + "MHz";

                //DLOG.Value(Detector_V,LLIM + 0.4, HLIM + 0.4, "V", TestName, bin, Test_Failed, ++TNum);

                TIME.Wait(0.0);
            } 		// SourcLevel loop
            TIME.Wait(0.0);
        }    		// Freq loop

        StringS OutputFileName = Globals::GetSavePath()+ "MUXDetectors_" + MUX_Input_Port + "_"  + Globals::GetSerialNum() + ".txt";
        WriteSVArray(Data, Headers, OutputFileName);
        DLOG.Text("");
        DLOG.Text("MUX Detector Tests Saved");
        DLOG.Text("To Plot:\n /RF_DATA/temp_data/plot_tabular_data.py " + OutputFileName);
        DLOG.Text("");
        TIME.Wait(0.0);
    }     			//Input loop
    TIME.Wait(0.0);

    RFDIAG.ResetMux (BRICK, MUX);

    RF_ModTest_Reset_RF32Tester();

    if (Test_Failed == true)
        TestResult= TM_FAIL;    
    else
        TestResult= TM_PASS;        

    DLOG.Text("");
    DLOG.Text(" End of Split/Mux Input Detector Tests ");
    DLOG.Text("Result: " + TestResult.GetText() );
    DLOG.Text("");
    
    return TestResult;
}
