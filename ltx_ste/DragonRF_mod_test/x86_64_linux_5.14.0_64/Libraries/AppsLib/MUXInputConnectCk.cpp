#include <UnisonDiag.h>
//#include <Unison.h>
//#include "Rf16IDriver.h"
//#include "IDriver.h"
//#include "GpibIDriver.h"
#include "RF32.h"

#include "DiagCommonSupport.h"
//#include <iostream>
//#include <iomanip>
// 

#define MUX_GAIN_DEBUG 0


//#include "TesterApi.h"
//#include "StiUnits.h"
//This test will just verify the connections from J5 to J6, J7, and J8
//Source a tone on J5 verify the tone on J6, J7, J8
//Also check the isolation of the switch in the N.O. postion


TMResultS MUXInputModes()

{ 
    TMResultS       TestResult        = TM_PASS;
    BoolM           Test_Failed     = false;
    StringS         bin = "Fail";
    StringS         TestName = "";
    UnsignedS       TNum = 0;
    
    UnsignedS       BRICK = Globals::GetBrick(); //4; // RFDIAG.ProbeTestModule();
    UnsignedS       MUX = Globals::GetModule(); //1;

    const char*     input_modes[] = {"J5", "J5", "J5", "J5"};
    StringS1D       Input_Modes(input_modes);
    
    const char*     output_modes[] = {"J6", "J7", "J8", "J8"};
    StringS1D       Output_Modes(output_modes);
    
    RFMuxModeS      MuxInputModes[] =  {RF_MUX_OTHER_BRICK, RF_MUX_LO_MUX, RF_MUX_OTHER_MUX, RF_MUX_2TONE };
    
    double          startFreq = 10.0e6;
    double 	        stepFreq = 100.0e6;
    double          firstStepFreq = 40.0e6;
    double          stopFreq = 6.15e9;  //6.0e9;

    StringS1D       Headers(5);
    Headers[0] = "Freq [MHz]";

    FloatS Source_Level = -20.0;
    ReadSrcFreqFile(); //Read in freq file and limits

    FloatS1D		Freqs(numFreqs,0.0);
    
    FloatS2D	    PathGains(5,numFreqs,0.0);
    FloatS LLIM;
    FloatS HLIM;
    
    IntS count = 0;
    for (RWFloatS1DIter it1 = Freqs.Begin(); !it1.End(); it1++)
    {
        *it1 = srcFreq[count] / 1.0e6;
        //*it1 = cgFreq[count] / 1.0e6;
        count ++;
    }
    PathGains[0] = Freqs;
    
    //RFDIAG.SetDebug(RF_DEBUG_INFO);
    RFDIAG.SetDebug(RF_DEBUG_OFF);
    
    for (int isolation_mode = 0; isolation_mode < 2; isolation_mode++)
    {
        StringS IsolationModeString;
        if(isolation_mode == 1)
            IsolationModeString = "Isolation";
        else
            IsolationModeString = "Thru";
    
        RWFloatS2DIter PathGain = PathGains.Begin();
        PathGain++;  //First 1D Array in PathGains is Freqs
        
        for (UnsignedS MuxPath_Index = 0; MuxPath_Index < 4; MuxPath_Index ++)
        {
            RF_ModTest_Reset_RFTester();
            RFDIAG.ResetMux (BRICK, MUX);

            StringS MUX_Source_Input = Input_Modes[MuxPath_Index];
            StringS MUX_Source_Output = Output_Modes[MuxPath_Index];
    
            RF16_PORT RF_Tester_Source_Port = Globals::GetTesterPort(MUX_Source_Input);
            RF16_PORT RF_Tester_Measure_Port = Globals::GetTesterPort(MUX_Source_Output);
    
            RFMuxModeS MuxMode = MuxInputModes[MuxPath_Index];
    
            Headers[MuxPath_Index+1] = MuxMode.GetText();
    
            if (isolation_mode)
            {
                MuxMode = RF_MUX_ISOLATED;
                LLIM = -190.0;
                HLIM = -40.0;
            }
            else 
            {
                if (MuxPath_Index == 3 )
                {
                    LLIM = -20.0;
                    HLIM = -14.0;
                }
                else
                {
                    LLIM = -6.0;
                    HLIM = -0.0;
                }
            }
            
            RWFloatS1DIter Gain = (*PathGain).Begin();
    
            RFDIAG.SetMuxInput(BRICK, MUX, MuxMode);
    
            Rf16ConnectSource(RF16_SOURCEA, RF_Tester_Source_Port);
    
            DLOG.Text("");
            DLOG.Text("Testing MUX Input Path [" + StringS(MuxMode.GetText()) + "]" + " with Isolation Mode [" + IsolationModeString + "]");
            DLOG.Text("");
    
            for (RWFloatS1DIter freq = Freqs.Begin(); !freq.End(); freq++)
            {
                FloatS Freq = (*freq) * 1.0e6;
                FloatS Source_CalFactor = Globals::Get_Modtest_SourceCalFactor(Freq, MUX_Source_Input);
                FloatS Measure_CalFactor = Globals::Get_Modtest_SourceCalFactor(Freq, MUX_Source_Output);
                FloatS RF_Tester_Source_Level = Source_Level + Source_CalFactor;
    
                Rf16SourceA(RF_Tester_Source_Port, RF_Tester_Source_Level, Freq);
                Rf16MeasureSetup( RF_Tester_Measure_Port, Source_Level+2.0, Freq, RF16_3KHZ_BW,RF16_SCALAR );
                TIME.Wait(25msec);
    
                FloatS 	Measured_Power_Level = Rf16Measure(RF_Tester_Measure_Port); 	
    
                *Gain = (Measured_Power_Level + Measure_CalFactor) - Source_Level;
    
                TestName = "Path Gain [" + MUX_Source_Input + "] -> [" + MUX_Source_Output + "], Freq = " + (Freq/1e6).GetText() + "MHz";
                
                if(MUX_GAIN_DEBUG)
                {
                    DLOG.Text("  Source_Level@MUX Input = " + Source_Level.GetText());
                    DLOG.Text("        Source_CalFactor = " + Source_CalFactor.GetText());
                    DLOG.Text("  RF_Tester_Source_Level = " + RF_Tester_Source_Level.GetText());
                    DLOG.Text("    Measured_Power_Level = " + Measured_Power_Level.GetText());
                    DLOG.Text("       Measure_CalFactor = " + Measure_CalFactor.GetText());
                    DLOG.Text("      Level @ MUX Output = " + (Measured_Power_Level + Measure_CalFactor).GetText());
                    DLOG.Text("           Measured_Gain = " + FloatS(*Gain).GetText());
                }
    
                DLOG.Value(FloatS(*Gain), LLIM, HLIM, "dB", TestName, bin, Test_Failed, TNum++);
                
                Gain++;
                TIME.Wait(0.0);
            }
            PathGain++;
            TIME.Wait(0.0);
        }
    
        StringS OutputFileName = Globals::GetSavePath()+ "MUXInputModes_" + IsolationModeString + "_"  + Globals::GetSerialNum() + ".txt";
        WriteSVArray(PathGains, Headers, OutputFileName);
        DLOG.Text("");
        DLOG.Text("Source Gain Test Saved");
        DLOG.Text("To Plot:\n /u/alonks/python/plot_tabular_data.py " + OutputFileName);
        DLOG.Text("");
    
        TIME.Wait(0.0);
    }
    
    if (Test_Failed == true)
        TestResult= TM_FAIL;    
    else
        TestResult= TM_PASS;        
    
    DLOG.Text("");
    DLOG.Text(" End of MUX Input Modes Tests ");
    DLOG.Text("Result: " + TestResult.GetText() );
    DLOG.Text("");
    
    return TestResult;
}
