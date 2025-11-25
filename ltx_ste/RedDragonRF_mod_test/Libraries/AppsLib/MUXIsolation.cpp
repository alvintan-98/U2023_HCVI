#include <UnisonDiag.h>
#include "RF32.h"

#include "DiagCommonSupport.h"

//#include "TesterApi.h"
//#include "StiUnits.h"
//#include <iostream>
//#include <iomanip>
#include <iostream>
#include <iomanip>
using namespace std;
//This test will source on one mux port and then measure on the adjacent ports. The setup will be
//to source on the J1 connector on the MUX and then Measure on J2,3,4. The bypass path needs to be selected
//The DSA's in the example DSA1, DSA2, DSA3, and DSA4 will be set to min attenuation. The isolation is then a function of the splitter
//Worst case isolation should be about 20dB for adjacent and TBD for non adjacent. 
//The inputs to the MUX i.e J5-J8should be in isolated mode. No input applied.
// RF_MUX_ISOLATED
//double * srcFreq; 

TMResultS MUXIsolation()
{
    TMResultS       TestResult        = TM_PASS;
    BoolM           Test_Failed     = false;
    StringS         bin = "Fail";
    StringS         TestName = "";
    UnsignedS       TNum = 0;

    FloatS	result1,result2,srcLevel,expected = -27.0;    
    FloatS Source_Level; 
    double LLIM ;
    double HLIM ;
    
    LLIM = -190.0;
    HLIM = -20.0;
    
    UnsignedS BRICK =  Globals::GetBrick();//4; 
    UnsignedS MUX =  Globals::GetModule();//1; 
    
    BoolS gain = true;  //false;
    UnsignedS GainSelect;
    int inputPath; 
    float setDsa;
    StringS1D       Headers(4);
    Headers[0]  = "Freq[MHz]";
    Headers[1]  = "Port 1-->2";
    Headers[2]  = "Port 3-->4";
    Headers[3]  = "Port 1-->4";
    
    const char*     input_modes[] = {"J1", "J3", "J1"};
    StringS1D       Input_Modes(input_modes);
    
    const char*     output_modes[] = {"J2", "J4", "J4"};
    StringS1D       Output_Modes(output_modes);
    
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
    
    ReadSrcFreqFile(); //Read in freq file and limits
    
    FloatS1D result(numFreqs,0);
    
    RFDIAG.ResetMux (BRICK, MUX);
     
    Source_Level = -20.0;
    
    FloatS2D Data(87, Input_Modes.GetSize() + 1, 0.0);
    
    //SetMux (Brick, Module, Mode,  DSAInput,  Port, DSAOutput,  Gain);
    RFDIAG.SetMux(BRICK, MUX, RF_MUX_MODE(RF_MUX_ISOLATED), 0, 1, 0, FALSE);
    
    RF_ModTest_Reset_RF32Tester();
    
    for (UnsignedS Port_Index = 0; Port_Index < Input_Modes.GetSize(); ++Port_Index) 
    {
        StringS MUX_Source_Input = Input_Modes[Port_Index];
        StringS MUX_Source_Output = Output_Modes[Port_Index];
    
        PinM RF_Tester_Source_Port = Globals::GetTesterPortPin(MUX_Source_Input);
        PinM RF_Tester_Measure_Port = Globals::GetTesterPortPin(MUX_Source_Output);
        
        RF.DefineSetup("MuxIsol",RF_Tester_Source_Port,RF_SOURCE_CW,RF_DEFAULT_MODE);           
        RF.DefineSetup("MuxIsol",RF_Tester_Measure_Port, RF_MEASURE);
        
				 RF.ResolveSetup("MuxIsol");
						
        	if (!RFDIAG.GetSetupResolved())
            {
                cout << "bad setup" << endl;
                throw std::exception();
            }
       
				 RF.SelectSetup("MuxIsol");
				//RFDIAG.SetDigitizer (RF_Tester_Measure_Port, digSampleRate[SITE_1], UTL_VOID, CaptureSize, 50e6, RF_HIGH_PRECISION, 1, 1, RF_AVERAGE_UTP, false, UTL_VOID, UTL_VOID, UTL_VOID, false, false); 

        
    
        IntS TNum = TESTNUM_MUX_ISOLATION + (Port_Index * TESTNUM_BASE_INCREMENT) ;
                       
        RFDIAG.SetMux(BRICK, MUX, RF_MUX_MODE(RF_MUX_ISOLATED), 0, BoolS1D(4,true), 0, FALSE);
                                                   
        for (UnsignedS Freq_Index = 0; Freq_Index < numFreqs; ++Freq_Index )  
        {
            Data[Freq_Index][0] = srcFreq[Freq_Index]/1.0e6;
            
            RF.SetSource(RF_Tester_Source_Port, Source_Level, srcFreq[Freq_Index]);
            TIME.Wait(25msec);
            
            //RF.SetMeasure(RF_Tester_Measure_Port,RF_SCALAR, Source_Level, srcFreq[Freq_Index],1e3);
      
            if(srcFreq[Freq_Index] >= 600MHz)
            {

                RF.SetMeasure(RF_Tester_Measure_Port ,RF_SCALAR, Source_Level+2.0, srcFreq[Freq_Index],1e3);
            }else
            {
                FloatM LoOffset = 1.125e6;
                FloatS sampleRate = 3.2768MHz;
                FloatS FF = 0.1KHz;
                UnsignedS numSamples = sampleRate/FF;
                FloatS dspFiltFreq = 200MHz;
                RF.SetDigitizer (RF_Tester_Measure_Port,sampleRate,numSamples, (DSPFilterTypeS)DSP_FILTER_LOW_PASS, dspFiltFreq, (RFPrecisionS)RF_HIGH_PRECISION, 1, RF_AVERAGE_UTP, 1, LoOffset, RF_LO_FREQUENCY, MATH.Abs(LoOffset));
                RF.SetMeasureUser (RF_Tester_Measure_Port, RF_SCALAR, Source_Level+2.0 , srcFreq[Freq_Index], LoOffset, RF_FILTER_BAND_PASS, 1MHz, 7MHz);
            }
           
           //RF.SetMeasureUser(RF_Tester_Measure_Port, RF_SCALAR, 0.0, srcFreq[Freq_Index], IFfreq, RF_FILTER_BAND_PASS, 1e6, 10e6);
            RF.Prepare();
            TIME.Wait(25msec);
                                    
            RF.StartMeasure(RF_Tester_Measure_Port);
            TIME.Wait(0.01);
            
            RF.ReadPower(RF_Tester_Measure_Port, MeasuredLevel,SimData);
                        FloatS Measured_Power_Level = MeasuredLevel[SITE_1];
            
            //RF.ReadTimeDomain (RF_Tester_Measure_Port, RF_DATA_RAW, dArraySV, dArray2SV);
            //fArraySV = dArraySV[SITE_1];
            //LogdBm(digN, 50.0, fArraySV,  MagTempSV);
                    /*******************                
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
              FloatS Measured_Power_Level = MagTempSV[digM];  // get value of tone in dBm
            *********/
          //  Rf16MeasureSetup( RF_Tester_Measure_Port,(srcLevel-20.0),srcFreq[Freq_Index],RF16_3KHZ_BW,RF16_SCALAR );                        
                                          
            TIME.Wait(25msec);
            //result1 = Rf16Measure(RF_Tester_Measure_Port);   //Connect RF16 port 2 to J2, Then 4 to J4
            result[Freq_Index] = Measured_Power_Level-Source_Level;  //Reference Measure
             
            TestName = "Isolation [" + MUX_Source_Input + "] -> [" + MUX_Source_Output + "] @ " + FloatS(srcFreq[Freq_Index]/1.0e6).GetText() + "MHz";
    
            DLOG.Value(result[Freq_Index],FloatS(LLIM),FloatS(HLIM), "dB", TestName, bin, Test_Failed, ++TNum);
    
            Data[Freq_Index][Port_Index+1] = result[Freq_Index];
            TIME.Wait(0.0);
        }
        TIME.Wait(0.0);
    }  // Port Loop
    
    //    WriteSVArray(Data,Headers,Globals::GetSavePath()+ "MUXIsolation_" + Globals::GetSerialNum() + ".txt", "\t", false, 0);
    
    StringS OutputFileName = Globals::GetSavePath()+ "MUXOutputIsolation_" + Globals::GetSerialNum() + ".txt";
    WriteSVArray(Data, Headers, OutputFileName);
    DLOG.Text("");
    DLOG.Text("MUX Output Isolation Data Saved");
    DLOG.Text("To Plot:\n /RF_DATA/temp_data/plot_tabular_data.py " + OutputFileName);
    DLOG.Text("");
    
    RF_ModTest_Reset_RF32Tester();
    RFDIAG.ResetMux (BRICK, MUX);
    
    if (Test_Failed == true)
        TestResult= TM_FAIL;    
    else
        TestResult= TM_PASS;        
    
    DLOG.Text("");
    DLOG.Text(" End of Split/Mux Output Isolation Tests ");
    DLOG.Text("Result: " + TestResult.GetText() );
    DLOG.Text("");
    
    return TestResult;
    
}
