#include <UnisonDiag.h>

#include "RF32.h"
//found in /ltx/unison/dcv/include
#include "DiagCommonSupport.h"
#include <iostream>
#include <iomanip>
using namespace std;


FloatS QPnoiseDiodeCurrent(BoolS Debug) 
{   
    UnsignedS		Brick, Module, Slot;
    Brick = Globals::GetBrick(); 
    Module = Globals::GetModule(); 
    Slot = Globals::GetSlot();
    
    BoolS NoiseOn;
    
    //Test ResetPort
    RFDIAG.ResetPort(Brick, Module);
    cout << endl;
    
    NoiseOn = false;
    RFDIAG.SetPortSrcNoise(Brick, Module, NoiseOn, 1);
    TIME.Wait(100.0msec);
    FloatS NoiseDiodeOffReference_I = RFDIAG.ReadPortMonitor(Brick, Module, RF_PORT_P10V_LNA);
    if(Debug)
            cout << "Noise Diode OFF (+10V LNA) = " << NoiseDiodeOffReference_I << endl;
    
    NoiseOn = true;
    RFDIAG.SetPortSrcNoise(Brick, Module, NoiseOn, 1);
    TIME.Wait(100.0msec);
    FloatS NoiseDiodeONReference_I = RFDIAG.ReadPortMonitor(Brick, Module, RF_PORT_P10V_LNA);
    if(Debug)
             cout << "Noise Diode ON (+10V LNA) = " << NoiseDiodeONReference_I << endl;
         
    FloatS NoiseDiodeCurrent = NoiseDiodeONReference_I - NoiseDiodeOffReference_I;
    
    //        NoiseDiodeCurrent /= 1.0e3;
    NoiseDiodeCurrent.SetUnits("A");
    
    cout << "Noise Diode Current = " << NoiseDiodeCurrent << endl;
    cout << endl;
    
    TIME.Wait(0.0);
    return NoiseDiodeCurrent;
}


TMResultS QPNoiseDiode(BoolS PlotENR, BoolS Plot_HotCold, BoolS Debug, BoolS SelectPort, UnsignedS QuickOnePort,UnsignedS numaverages, BoolS Print ) 
{   
    TMResultS               TestResult        = TM_PASS;
    BoolM                   Test_Failed     = false;
    StringS                 bin = "Fail";
    StringS                 TestName = "";
    BoolS                   UserQuit = false;
    StringS                 OperatorString = "";
    StringS                 DatalogString = "";
    UnsignedS               TNum = 0;
    
    UnsignedS		        Brick = Globals::GetBrick(); 
    UnsignedS		        Module = Globals::GetModule(); 

    StringS                 TestType = "QPNoiseDiode";

    const char*             qp_source_outputs[] = {"J1","J4","J2","J3"};
    StringS1D               QP_Source_Outputs(qp_source_outputs);
  
  
/***************   
//NOISE INFO
FloatM2D MeasureCalfactors(1,4);
PinML  DigPin;
FloatM1D Frequency(1); 
               
DigPin =  RFDIAG.GetDIGPins(pinMsr);

MeasureCalfactors = RF32CalObj->Get(RF32_NOISE_MEASURE, pinMsr,DigPin,Frequency);
NFsys_dB= MeasureCalfactors[SITE_1][0][3];
Fsys = pow(10.0,NFsys_dB/10.0);

 *****************/  

   //IntS LastPort = 3;
    if(SelectPort)

    {
        StringS QP_Source_Output_Single = QP_Source_Outputs[QuickOnePort];
        QP_Source_Outputs.Resize(1);
        QP_Source_Outputs = QP_Source_Output_Single;
        //Headers.Resize(2,UTL::SV_CONTENT_KEEP );
    }

    // Read Freq File
    StringS1D freqFiles, testNamesS1D(StringS1D(1,TestType));
    freqFiles = Globals::SearchSrcFiles(testNamesS1D);

    FloatS2D FreqAndLimits; // Index 0 -> Etc Freq, LowLim, HighLim
    FreqAndLimits = Globals::ReadSrcFile(freqFiles[0]);

    // Prepare data arrays for plotting
    StringS1D       Headers(QP_Source_Outputs.GetSize() + 1);
    Headers[0]      = "Freq [MHz]";
    FloatS2D		MeasuredENR(FreqAndLimits.GetSize(2) , Headers.GetSize(), 0); // 4 Ports + Freqs = 5

    //MeasuredENR.Resize(FreqAndLimits.GetSize(2), LastPort+2);
    FloatS2D noisehot(FreqAndLimits.GetSize(2), Headers.GetSize(), 0);
    FloatS2D noisecold(FreqAndLimits.GetSize(2), Headers.GetSize(), 0);

    //RF_ModTest_Reset_RFTester();
    FloatS IFfreq = 1.101MHz;
    FloatM digSampleRate = 1.024MHz;
    FloatS sampleFreq = digSampleRate[SITE_1];

    UnsignedM CaptureSize = 2048;   
    int digM = (int)(CaptureSize[SITE_1]*IFfreq/digSampleRate[SITE_1]); 
    unsigned int digN    = CaptureSize[SITE_1];
    
    FloatM1D dataArray1(digN);
    FloatM1D digSimData(digN);
    //UnsignedS numaverages = 16; 
    UTL_RF_CAL_OBJECT* RF32CalObj = RFDIAG.GetCalObject();
    
    for (UnsignedS QP_Output_Port_Index = 0; QP_Output_Port_Index < QP_Source_Outputs.GetSize(); ++QP_Output_Port_Index)
    {
        StringS QP_Source_Output = QP_Source_Outputs[QP_Output_Port_Index];
        PinM RF_Tester_Measure_Port = Globals::GetTesterPortPin(QP_Source_Output);
        UnsignedS QP_Module_Output_Portnum = QP_Output_Port_Index + 1;
       
       
       if (QuickOnePort)
        {
            QP_Module_Output_Portnum = QuickOnePort;
        }

        Headers[QP_Output_Port_Index + 1] = QP_Source_Output;

        TNum = TESTNUM_QP_NOISE_SOURCE + (QP_Output_Port_Index * TESTNUM_BASE_INCREMENT);

        RFDIAG.ResetPort(Brick, Module);

        DLOG.Text("Measuring Source ENR of [" + QP_Source_Output + "]");

        for (UnsignedS Freq_Index = 0; Freq_Index < FreqAndLimits.GetSize(2); ++Freq_Index)
        {
           
            FloatM1D FrequencyM1D(1);
            FrequencyM1D= FreqAndLimits[Freq_Index][0];
            FloatS      Freq  = FreqAndLimits[Freq_Index][0];
            PinML  DigPin;
            FloatM2D MeasureCalfactors(1,4);
            
            
                    RF.DeleteSetup("QP_NOISE");                   
                             
                    RF.DefineSetup("QP_NOISE",RF_Tester_Measure_Port, RF_MEASURE);
                    RF.ResolveSetup("QP_NOISE");
                           
                        if (!RFDIAG.GetSetupResolved())
                        {
                        cout << "bad setup" << endl;
                        throw std::exception();
                        }                           
                           
                    RF.SelectSetup( "QP_NOISE");   
                    
    //RFDIAG.SetDebug(RF_DEBUG_INFO);
			
   // RFDIAG.SetDebug(RF_DEBUG_OFF);                  
                    
                    DigPin =  RFDIAG.GetDIGPins(RF_Tester_Measure_Port);
                    RF.SetDigitizer (RF_Tester_Measure_Port, digSampleRate[SITE_1], CaptureSize[SITE_1], 100e6, RF_HIGH_PRECISION, 1,RF_AVERAGE_UTP, numaverages, true);
                    RF.Prepare();
                    //TIME.Wait(RF32_DigitizerWait);
                    TIME.Wait(0.01);
                
                    MeasureCalfactors = RF32CalObj->Get(RF32_NOISE_MEASURE, RF_Tester_Measure_Port,DigPin,FrequencyM1D);
                    FloatS NFsys_dB= MeasureCalfactors[SITE_1][0][3];
                    // Fsys = pow(10.0,NFsys_dB/10.0);                   
//RFDIAG.SetDebug(RF_DEBUG_INFO);
                    RF.SetMeasureUser(RF_Tester_Measure_Port, RF_SCALAR, -80.0, Freq, IFfreq, RF_FILTER_BAND_PASS, 1e6, 1e6);
//                    RFDIAG.SetMeasureUser(RF_Tester_Measure_Port, RF_RCV_PATH_1 ,RF_SCALAR, -32.0, Freq, IFfreq, RF_FILTER_BAND_PASS, 1e6, 1e6);
//RFDIAG.SetDebug(RF_DEBUG_OFF);                   

//RF.Terminate(
                    RFDIAG.SetPortSrcNoise(Brick, Module, false, QP_Module_Output_Portnum);  // noise off
 if (Debug){                   
RFDIAG.DumpPort(1, 1);                    
RFDIAG.DumpPort(Brick, Module); 
}                   
                    TIME.Wait(25msec);

                    FloatS Noise_Cold_Power =0.0;
                    RF.StartMeasure(RF_Tester_Measure_Port);
                    RF.SetQuietMode (true);
                    for (int n = 0; n< numaverages;n++)
                    {
                    RFDIAG.GenerateTrigger(RF_Tester_Measure_Port);
                    TIME.Wait(25msec);//numaverages*numsamples/samplerate
                    }
                                        
                    RF.SetQuietMode (false);
                    FloatM1D coldArray(CaptureSize[SITE_1]*numaverages);
                    RF.ReadTimeDomain (RF_Tester_Measure_Port, RF_DATA_RAW, coldArray, digSimData);
                    FloatS NoisePower=0;
                               for (int n = 0; n< numaverages;n++)
                               {
                                IntS start = n * CaptureSize[SITE_1];
                                IntS stop = start + CaptureSize[SITE_1]-1;
                                dataArray1[SITE_1] = coldArray[SITE_1].Slice(start,stop);
                                FloatS average = MATH.Average(dataArray1[SITE_1]);
                                dataArray1[SITE_1] = dataArray1[SITE_1] - average;
                                NoisePower += MATH.SumOfSquares(dataArray1[SITE_1]) / CaptureSize[SITE_1];
                               }
                     Noise_Cold_Power = NoisePower/numaverages; 
 //RFDIAG.SetDebug(RF_DEBUG_INFO);
 
 //RFDIAG.DumpPort(BRICK, MUX);
 
                    RFDIAG.SetPortSrcNoise(Brick, Module, true, QP_Module_Output_Portnum);  // noise
  if (Debug){                  
 RFDIAG.DumpPort(1, 1);                    
 RFDIAG.DumpPort(Brick, Module);                  
 RFDIAG.SetDebug(RF_DEBUG_OFF);                    
 }                   
                    TIME.Wait(5msec);
                    FloatS Noise_Hot_Power =0.0;
                    RF.StartMeasure(RF_Tester_Measure_Port);
                    RF.SetQuietMode (true);
                    for (int n = 0; n< numaverages;n++)
                    {
                    RFDIAG.GenerateTrigger(RF_Tester_Measure_Port);
                    TIME.Wait(25msec);//numaverages*numsamples/samplerate
                    }
                    
                    
                    RF.SetQuietMode (false);
                    FloatM1D hotArray(CaptureSize[SITE_1]*numaverages);
                    RF.ReadTimeDomain (RF_Tester_Measure_Port, RF_DATA_RAW, hotArray, digSimData);
                    NoisePower=0;
                               for (int n = 0; n< numaverages;n++)
                               {
                                IntS start = n * CaptureSize[SITE_1];
                                IntS stop = start + CaptureSize[SITE_1]-1;
                                dataArray1[SITE_1] = hotArray[SITE_1].Slice(start,stop);
                                FloatS average = MATH.Average(dataArray1[SITE_1]);
                                dataArray1[SITE_1] = dataArray1[SITE_1] - average;
                                NoisePower += MATH.SumOfSquares(dataArray1[SITE_1]) / CaptureSize[SITE_1];
                               }
                     Noise_Hot_Power = NoisePower/numaverages; 
            
            
            TIME.Wait(5msec);
                 
            FloatS NFsys =  NFsys_dB;//8.0; //This needs to be the calfactor value. For now use 8.0dB 
            FloatS Fsys = pow(10.0,NFsys/10.0);
            //FloatS NoisePower_W = 10*log10((Phot/Pcold-1)*Fsys); 
            FloatS NoisePower_W = 10*log10((Noise_Hot_Power/Noise_Cold_Power-1)*Fsys);
            
            if(Print){
                    cout << " Cold = "<<Noise_Cold_Power<<"\tHot = "<<Noise_Hot_Power<<"\tNFsys = "<<NFsys_dB<<endl;
                     }
            // ENR=(Phot/Pcold-1)*Fmsr/S21 (S21 ~ 1) Fmsr @ 1.0GHz 13 Typical
            if (Debug)
                NoisePower_W = 18.0;  //just for simulation

            if (QP_Output_Port_Index == 0)
            {
                MeasuredENR[Freq_Index][0] = Freq / 1.0e6;
                noisehot[Freq_Index][0] = Freq / 1.0e6;
                noisecold[Freq_Index][0] = Freq / 1.0e6;
            }
            
            MeasuredENR[Freq_Index][QP_Module_Output_Portnum] = NoisePower_W;
            noisehot[Freq_Index][QP_Module_Output_Portnum] = Noise_Hot_Power; //Phot;
            noisecold[Freq_Index][QP_Module_Output_Portnum] = Noise_Cold_Power;//Pcold;

            DatalogString = "ENR Source -> [" + QP_Source_Output + "] @ " + (Freq/1e6).GetText() + "MHz  " +"Port"+ QP_Source_Output + " NFsys =  " + NFsys ;
    
            DLOG.Value(NoisePower_W, FloatS(FreqAndLimits[Freq_Index][1]), FloatS(FreqAndLimits[Freq_Index][2]), "dB", DatalogString, bin, Test_Failed, ++TNum);
    
            TIME.Wait(0.0);  
        }
         RF.Terminate(RF_Tester_Measure_Port);
        TIME.Wait(1msec);
    }

    StringS OutputFileName = Globals::GetSavePath() + TestType + "_" + Globals::GetSerialNum() + ".txt";
    WriteSVArray(MeasuredENR, Headers, OutputFileName);
    DLOG.Text("");
    DLOG.Text("Noise Diode Data Saved");
    DLOG.Text("To Plot:\n /ltx/python/plot_tabular_data.py " + OutputFileName);
    DLOG.Text("");

	if(PlotENR)
    {
        GNUPlotSV   NoisePlot("noise", "RF32 Quad Port Module ENR");
        NoisePlot.SetXLabel("Freq [MHz]");
        NoisePlot.SetYLabel("ENR [dB]");
        NoisePlot.SetPersist(true);
        NoisePlot.PlotXY(MeasuredENR,Headers);
        NoisePlot.Close();
	}
	if(Plot_HotCold)
	{
        GNUPlotSV   NoisePlotCold("noisecold", "RF32 Quad Port Module Cold Noise Power");
		if (0)
		{
			//  settomg binary mode to false allows forces GNUPlotSV to save ascii csv data for
			//  2-D array,  datafile can be found at /tmp/noisecold.txt
			NoisePlotCold. SetBinaryDataFileMode(false);
		}
        NoisePlotCold.SetXLabel("Freq [MHz]");
        NoisePlotCold.SetYLabel("Noise Power Cold dB");
        NoisePlotCold.SetPersist(true);
        NoisePlotCold.PlotXY(noisecold,Headers);
        NoisePlotCold.Close();

		GNUPlotSV   NoisePlotHot("noisehot", "RF32 Quad Port Module Hot Noise Power");
		if (0)
		{
			//  settomg binary mode to false allows forces GNUPlotSV to save ascii csv data for
			//  2-D array,  datafile can be found at /tmp/noisehot.txt
			NoisePlotHot. SetBinaryDataFileMode(false);
		}
		NoisePlotHot.SetXLabel("Freq [MHz]");
		NoisePlotHot.SetYLabel("Noise Power Hot dB");
		NoisePlotHot.SetPersist(true);
		NoisePlotHot.PlotXY(noisehot,Headers);
		NoisePlotHot.Close();

	}

	if(0)
        QPnoiseDiodeCurrent(false);
	
    RFDIAG.ResetPort (Brick, Module);

    if (Test_Failed == true)
        TestResult= TM_FAIL;    
    else
        TestResult= TM_PASS;        

    DLOG.Text("");
    DLOG.Text(" End of ENR Source (Noise Diode) Tests");
    DLOG.Text(" Result: " + TestResult);
    DLOG.Text("");
    
    RF_ModTest_Reset_RF32Tester();
   
    return TestResult;
}

