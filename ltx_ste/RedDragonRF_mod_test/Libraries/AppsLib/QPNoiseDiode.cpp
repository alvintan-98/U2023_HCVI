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
                    
                    
                    //Rachid Fix this
                    MeasureCalfactors = RF32CalObj->Get(RF32_NOISE_MEASURE, RF_Tester_Measure_Port,DigPin,FrequencyM1D);
                    //MeasureCalfactors = RF32CalObj->Get(REDDRAGON_NOISE_MEASURE, RF_Tester_Measure_Port,DigPin,FrequencyM1D);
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
    
    //Rachid Fix This
    //RF_ModTest_Reset_RF32Tester();
   
    return TestResult;
}

//- Shobana Gunasekaran Red Dragon Code  Noise Test ------------------------
// Date _ October 30,2019
// Cohu,Norwood,MA

TMResultM QPNoiseTest()

{
    TMResultS               testResult        = TM_PASS;
    BoolM                   Test_Failed      = false;
    StringS                 bin = "Fail";
    StringS                 TestName = "";
    BoolS                   UserQuit = false;
    StringS                 OperatorString = "";
    StringS                 LimitFile = "";
    UnsignedS               TNum = 14000;
    StringS                 DatalogString = "", DatalogString1 = "";
    StringS folder = "05292019_Port";
    PinM mpin = "Slot228_RF_15";
    StringS folderPath = SYS.GetProgramPath() ;  //get folder path

     
    IntS Brick= 3; //RFDIAG.GetBrick(spin);
    IntS module= 1; //RFDIAG.GetPortModule(spin);
    IntS port =  1; //RFDIAG.GetPortModuleOutPort(spin);

    //Brick=2;
    //module=1;
    // port=1;

    FloatM level=-120;
    //FloatM Freq=11.9e9;
    FloatM LOoffset=300e6;//22.5e6;
    FloatS Resband=1000;
    IntS numAvgs= 1; //64;//256;
    FloatS ConverterRate=204.8e6;
    IntS DecRatio=8;
    FloatS DUTDSA = 0;
    IntS samples=ConverterRate/Resband;
    FloatS SampleRate = ConverterRate/DecRatio;
    FloatM2D Spectra;
    FloatS2D SpectraData;
    FloatM2D SpectraSim;
    FloatM1D Power;
    FloatM1D PowerSim;
    FloatS filterFreq=100e6;
    BoolS NoiseOn =false;

    FloatS Fbin=SampleRate/samples;
    IntS SamplesFreq=samples/2;

    FloatM2D timeData;//(samples*2);
    FloatS2D TimeDataS;//(samples*2);

    FloatM FreqStart=600e6;
    FloatM FreqStop=8.5e9;
    FloatM FreqStep=500e6;

    IntM stepNumM=(FreqStop-FreqStart)/FreqStep+1;
    IntS stepNum;
    stepNum = stepNumM[SITE_1];

    FloatS2D Ndata(stepNum, 3);
    FloatS2D data(stepNum, 3);
    StringS1D Header(3);
    Header[0]="Frequency (MHz)";
    Header[1]="Power Hot (dBm)";
    Header[2]="Power Cold(W)";

    IntS i=0;
    IntS j=1;
    FloatM Freq;

    DLOG.Text("Connect  J1--> P14\n");
    DLOG.Text("         J3--> P2\n");
    DLOG.Text("         J4--> P12\n");
    DLOG.Text("         J5--> A2\n");
    DLOG.Text("         J3--> A4\n");

    //terminate the msr port to src port through 24dB DSA setting
    //  RFDIAG.SetPortRcv(2, 1, 1, RF_PORT_RCV_MODE_REFLECTED_TERM, 24, false, false, UTL_VOID, false, false, false, UTL_VOID, 0.0, RF_PORT_FILTER_BYPASS, 0.0);
    RFDIAG.UseNominalCalFactor(RF_NOMINAL_CAL_FACTOR_ALL_MSR);
    //RF.DefineSetup("MySetup", spin, RF_SOURCE_NOISE, RF_DEFAULT_MODE);
    RF.DefineSetup("MySetup", mpin, RF_MEASURE);
    RF.ResolveSetup("MySetup");
    //RF.SetPathMode (spin, RF_PATH_NORMAL);
    // RF.SetSource (spin, level, Freq);
    RF.SelectSetup("MySetup");

    FloatS1D I_sample(samples);
    FloatS1D Q_sample(samples);
    FloatS Amp_Real;
    FloatS Amp_Imag;
    FloatS Amp_linear;
    FloatS Amp_dBm;

    IntS s=0;


    for(Freq=FreqStart; Freq<=FreqStop; Freq=Freq+FreqStep)
    {
        for(IntS jj = 1; jj < 3; jj=jj+1)
        {
            if (jj==1) {
                NoiseOn=true;
            }
            if (jj==2) {
                NoiseOn=false;
            }

            RFDIAG.SetPortSrc(Brick, module, RF_PORT_SRC_MODE_B, 0.0, false, port, DUTDSA);
            RFDIAG.SetPortSrcNoise(Brick, module, NoiseOn, port);
      
      
//Define the DSP
   IntS sampleOffset = 0;//1024;
   FloatM LOoffset = 12.8e6;//22.5e6;// 15e6;//3.2e6;//19.2e6;//12.8e6;// 22.5e6;//12.8e6;//22.5e6;
   FloatS Resband=1000;
   FloatS ConverterRate= 204.8e6;//256e6;//204.8e6;//200.0e6;//393.216e6 ;//400e6;//204.8e6;
   IntS DecRatio=  16;//8;//256;//64;//8;
   IntS samples=ConverterRate/(Resband*DecRatio);
   FloatS SampleRate = ConverterRate/DecRatio;
   FloatS msrLevel  = -120;
  
   
   FloatS iffilterFreq = 25e6;
   FloatS digfilterFreq= 45e6;
   FloatS diplexerFreq = 50e6;//7e6;//50e6;
   RFFilterTypeS QPFilterType = RF_FILTER_LOW_PASS;
    RFRcvPathS mPath = RF_RCV_PATH_1;
   //RF.DefineSetup("MySetup", spin, RF_SOURCE_NOISE);
   RF.DefineSetup("MySetup", mpin, RF_MEASURE);
   RF.ResolveSetup("MySetup");  
   RF.SelectSetup("MySetup");
   //RF.SetMeasureUser(mpin, RF_SCALAR, -120, Freq, -LOoffset, RF_FILTER_LOW_PASS, iffilterFreq, LOoffset, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS, 1);
   RFDIAG.SetMeasureUser(mpin, mPath, RF_SCALAR, msrLevel, Freq, LOoffset, QPFilterType, iffilterFreq, diplexerFreq,RF_IF_PATH_AUTO, 1, RF_PERFORMANCE_HIGH_LINEARITY);//RF_PERFORMANCE_HIGH_SNR); 
  /* RF.SetDigitizer(mpin, ConverterRate, UTL_VOID, samples, DSPFilterTypeS(DSP_FILTER_LOW_PASS), digfilterFreq, RF_HIGH_PRECISION,     
                     1, RF_AVERAGE_UTP, 1, LOoffset, RF_IF_FREQUENCY, 0, BoolS (true), BoolS(true));*/
    BoolS ddc = true;
    if(ddc ==true)
    {
        RF.SetDigitizer(mpin, 2.048e9, 160, (samples + sampleOffset), DSPFilterTypeS(DSP_FILTER_BYPASS), digfilterFreq, RF_HIGH_PRECISION,     
                    1, RF_AVERAGE_UTP, 1, LOoffset, RF_LO_FREQUENCY, LOoffset, BoolS (true), BoolS(true));
        //RF.SetDigitizer(mpin, ConverterRate, DecRatio, (samples + sampleOffset), DSPFilterTypeS(DSP_FILTER_BYPASS), digfilterFreq, RF_HIGH_PRECISION,     
        //            1, RF_AVERAGE_UTP, 1, LOoffset, RF_LO_FREQUENCY, LOoffset, BoolS (true), BoolS(true));

    }
    else
    {
        RF.SetDigitizer(mpin, ConverterRate, DecRatio, (samples + sampleOffset), DSPFilterTypeS(DSP_FILTER_BYPASS), digfilterFreq, RF_HIGH_PRECISION,     
                     1, RF_AVERAGE_UTP, 1 , BoolS (true), BoolS(true));       
    }





            //  RF.SetMeasureUser(mpin, RF_SCALAR, level, Freq, LOoffset, RF_FILTER_LOW_PASS, 100e6, UTL_VOID, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS, 1);
          //      RF.SetMeasureUser(mpin, RF_SCALAR, level, Freq, LOoffset, RF_FILTER_LOW_PASS, 25e6, UTL_VOID,  RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS, 1);//RF_PERFORMANCE_HIGH_SNR); 
            //set digitizer to enable DDC
            //   RF.SetDigitizer(mpin, ConverterRate, DecRatio, samples, DSPFilterTypeS(DSP_FILTER_LOW_PASS), filterFreq, RF_HIGH_PRECISION,
            //     numAvgs, RF_AVERAGE_UTP, 1, LOoffset, RF_LO_FREQUENCY, LOoffset, BoolS (true), BoolS(true));

            //RF.SetDigitizer(mpin, ConverterRate, DecRatio, samples, DSPFilterTypeS(DSP_FILTER_LOW_PASS), filterFreq, RF_HIGH_PRECISION,
            //                numAvgs, RF_AVERAGE_UTP, 1, LOoffset, RF_IF_FREQUENCY, 0, BoolS (true), BoolS(true));
                            
        //    RF.SetDigitizer(mpin, ConverterRate, DecRatio, (samples), DSPFilterTypeS(DSP_FILTER_BYPASS), 45e6, RF_HIGH_PRECISION,     
         //           1, RF_AVERAGE_UTP, 1, LOoffset, RF_LO_FREQUENCY, LOoffset, BoolS (true), BoolS(true));
            RF.Prepare();

            RFDIAG.SetPortSrc(Brick, module, RF_PORT_SRC_MODE_B, 0.0, false, port, DUTDSA);
            RFDIAG.SetPortSrcNoise(Brick, module, NoiseOn, port);
            //TIME.Wait(1);
            RF.StartMeasure(mpin);
            TIME.Wait(1.5s);
            RF.ReadTimeDomain (mpin, RF_DATA_RAW, timeData, UTL_VOID);
            TimeDataS = timeData[SITE_1];

            //separate I and Q
            //samples = 3000;
            for(s=0; s<samples; s=s+1)

            {   I_sample[s]=TimeDataS[0][2*s]*TimeDataS[0][2*s]/50;
                Q_sample[s]=TimeDataS[0][2*s+1]*TimeDataS[0][2*s+1]/50;

            }

            Amp_Real = MATH.Average(I_sample);
            Amp_Imag = MATH.Average(Q_sample);

            //Amp_linear = MATH.Sqrt(Amp_Real*Amp_Real+Amp_Imag*Amp_Imag);

            Amp_linear = Amp_Real+Amp_Real;
            Amp_dBm = 30+10*MATH.Log(Amp_linear);

            if(NoiseOn)
            {
                data[i][0]=Freq[SITE_1];
                data[i][1]=Amp_dBm;
                //data[i][2]=Amp_linear;
            }
            else
            {
                //data[i][0]=Freq[SITE_1];
                data[i][2]=Amp_dBm;
                //data[i][2]=Amp_linear;
            }

        }

        //cout<<Freq<<"   "<<data[i][1]- data[i][2]<<endl;
        FloatS tempOut = data[i][1]- data[i][2];
        DatalogString = "Port Noise Source Frequency = "+ (Freq/1e9).GetText() + " GHz  " ;
        DLOG.Value(tempOut, 6, 20, "dB", DatalogString, UTL_VOID, Test_Failed, ++TNum);

        i=i+1;
    }

    //if(NoiseOn)

    StringS ModulePartNum;
    StringS ModuleVariantNum;
    StringS ModuleBoardRev;
    StringS ModuleSerialNum;

    //Globals::GetEepromIdPort(ModulePartNum, ModuleVariantNum, ModuleBoardRev, ModuleSerialNum);
    //WriteSVArray(data, Header, folderPath + "../../../../../../../../../RF_DATA/PortHotNoiseFloor_Src_"+spin.GetText()+"_Rcv_"+mpin.GetText()+"_"+ModuleSerialNum+".txt");
    //}

    //else
    //{WriteSVArray(data, Header, "/u/wyu/projects/raven/data/20190116/PortColdNoiseFloor_Src_"+spin.GetText()+"_Rcv_"+mpin.GetText()+".txt");
    //}
    //}
    std::cout<<"end"<<std::endl;

    if (Test_Failed  == true)
        testResult= TM_FAIL;
    else
        testResult= TM_PASS;

    return(testResult);
}

//ACondry Feb 8 2022
TMResultS QPNoiseReceive(BoolS SelectPort, UnsignedS QuickOnePort, BoolS SelectFreq, UnsignedS QuickOneFreq, BoolS Plot_Cold_Noise, BoolS Plot_Hot_Noise, BoolS Plot_NFdB)
{
    TMResultS   TestResult = TM_PASS;
    BoolM       Test_Failed = false;
    StringS     bin = "Fail";
    StringS     TestName = "REDDRAGONCalNoiseReceive_FVT";
    BoolS       UserQuit = false;
    StringS     DatalogString = "";
    UnsignedS   TNum = 0;
    UnsignedS   Brick, Module;

    Brick = 3; //Globals::GetBrick();
    Module = 1; //Globals::GetModule();

    StringS TestType = "QPNoiseDiode";

    StringS1D Headers(5);
    Headers[0] = "Freq [MHz]";
    
    const int noise_nums[] = {4, 3, 2, 1}; //port numbers: J1, J4, J2, J3
    const char* qp_noise_source[] = {"J1", "J4", "J2", "J3"};
    StringS1D QP_Noise_Source(qp_noise_source);

    const char* qp_noise_measure[] = {"J3", "J2", "J4", "J1"};
    StringS1D QP_Noise_Measure(qp_noise_measure);

    //Frequency and Limit array initialization
    StringS1D freqFiles, testNamesS1D(StringS1D(1,TestType));
    freqFiles = Globals::SearchSrcFiles(testNamesS1D);
    FloatS2D FreqAndLimits; // Index 0 -> Etc Freq, LowLim, HighLim
    FreqAndLimits = Globals::ReadSrcFile(freqFiles[0]);
    IntS FreqLimSize = FreqAndLimits.GetSize(2);
    FloatS Freq;

    FloatS2D noiseCold(FreqLimSize, Headers.GetSize(), 1e-12);
    FloatS2D noiseHot(FreqLimSize, Headers.GetSize(), 10e-12);
    FloatS2D RxYCal(FreqLimSize, Headers.GetSize(), 10);
    FloatS2D NFdB(FreqLimSize, Headers.GetSize(), 10);
    
    UnsignedS numaverages = 128;
    RFDIAG.UseNominalCalFactor(RF_NOMINAL_CAL_FACTOR_ALL_MSR);
    for (int portNum = 0; portNum < QP_Noise_Source.GetSize(); portNum++)
    {
        if (SelectPort && portNum != QuickOnePort)
            continue;
        StringS noise_source_port = QP_Noise_Source[portNum];
        PinM srcPin = Globals::GetTesterPortPin(noise_source_port);
        StringS noise_measure_port = QP_Noise_Measure[portNum];
        PinM msrPin = Globals::GetTesterPortPin(noise_measure_port);
        Headers[portNum + 1] = noise_source_port;
        
        RFDIAG.ResetPort(3, 1);
        RF.DeleteSetup("QP_NOISE_RECEIVE");
        RF.DefineSetup("QP_NOISE_RECEIVE", srcPin, RF_SOURCE_NOISE); 
        RF.ResolveSetup("QP_NOISE_RECEIVE");
        if (!RFDIAG.GetSetupResolved())
        {
            cout << "Bad source setup" << endl;
            throw std::exception();
        }
        RF.SelectSetup("QP_NOISE_RECEIVE");
        
        RF.DefineSetup("QP_NOISE_RECEIVE", msrPin, RF_MEASURE);
        RF.ResolveSetup("QP_NOISE_RECEIVE");
        if (!RFDIAG.GetSetupResolved())
        {
            cout << "Bad measure setup" << endl;
            throw std::exception();
        }
        RF.SelectSetup("QP_NOISE_RECEIVE");
        
        DLOG.Text("Measuring Noise Receive of [" + noise_source_port + "]");

        //--------------- Cold Noise Measurement ------------------
        for(int i = 0; i <= 1; i++) {
        FloatS dutGain = 1;
        BoolS NoiseOn = false;
        RFDIAG.SetPortSrcNoise(Brick, Module, NoiseOn, noise_nums[portNum]);
        TIME.Wait(0.5);
        // take cold noise measurements for all frequencies in the limits list
        for (int freqIdx = 0; freqIdx < FreqLimSize; freqIdx++)
        {
            Freq = FreqAndLimits[freqIdx][0];
            if (SelectFreq && Freq != QuickOneFreq)
                continue;
            
            //Read source DSA from the calfactors to maintain a 15dB ENR at all frequencies
            FloatM portDSA;
            if (i == 1) 
                RF.ReadCalFactorsNoise(srcPin, RF_CALFACTOR_NOISE_PORT_DSA, Freq, portDSA);
            else 
                portDSA[SITE_1] = -2.23e-9 * Freq + 28; //DSA approximation (should be 25dB @ 1GHz - 6dB @ 8GHz
            
            FloatM1D noise(5, 0);
            FloatM1D noiseSim(5, 0);
            RF.SetMeasureNoiseTermination(msrPin, Freq, srcPin, dutGain, numaverages, RF_LO_MODE(0), RF_NOISE_BW(0));
            RF.Prepare();
            RFDIAG.SetPortOutputDSA(Brick, Module, noise_nums[portNum], portDSA[SITE_1]);
            RF.StartMeasure(msrPin);
            RF.Wait(msrPin);
            RF.ReadNoise(msrPin, noise, noiseSim);
            noiseCold[freqIdx][portNum+1] = noise[SITE_1][3];
        } //end freqIdx, cold noise measurement

        //--------------- Hot Noise Measurement ------------------
        NoiseOn = true;
        RFDIAG.SetPortSrcNoise(Brick, Module, NoiseOn, noise_nums[portNum]);
        TIME.Wait(0.5);
        
        // take hot noise measurements for all frequencies in the limits list
        for (int freqIdx = 0; freqIdx < FreqLimSize; freqIdx++)
        {
            Freq = FreqAndLimits[freqIdx][0];
            if (SelectFreq && Freq != QuickOneFreq)
                continue;
            
            FloatM portDSA;
            if (i == 1)
                RF.ReadCalFactorsNoise(srcPin, RF_CALFACTOR_NOISE_PORT_DSA, Freq, portDSA);
            else
                portDSA[SITE_1] = -2.23e-9 * Freq + 28; //DSA approximation (should be 25dB @ 1GHz - 6dB @ 8GHz)
            
            FloatM1D noise(5, 0);
            FloatM1D noiseSim(5, 0);
            RF.SetMeasureNoiseTermination(msrPin, Freq, srcPin, dutGain, numaverages, RF_LO_MODE(0), RF_NOISE_BW(0));
            RF.Prepare();
            RFDIAG.SetPortOutputDSA(Brick, Module, noise_nums[portNum], portDSA[SITE_1]);
            RF.StartMeasure(msrPin);
            RF.Wait(msrPin);
            RF.ReadNoise(msrPin, noise, noiseSim);
            noiseHot[freqIdx][portNum+1] = noise[SITE_1][3];
         } //end freqIdx, hot noise measurement
        }
        //--------------- Calculations/Datalogging ------------------
        for (int freqIdx = 0; freqIdx < FreqLimSize; freqIdx++)
        {
            Freq = FreqAndLimits[freqIdx][0];
            if (SelectFreq && Freq != QuickOneFreq)
                continue;
            
            //set the first index, [x][0], to Freq in MHz for each array
            if (portNum == 0)
            {
                noiseHot[freqIdx][portNum] = Freq / 1e6;
                noiseCold[freqIdx][portNum] = Freq / 1e6;
                RxYCal[freqIdx][portNum] = Freq / 1e6;
                NFdB[freqIdx][portNum] = Freq / 1e6;
            }
            
            //skip *.0GHz frequencies due to extraneous measurements
            if (fmod(Freq.GetScalarValue(), 1e9) == 0)
            {
                NFdB[freqIdx][portNum+1] = NFdB[freqIdx-1][portNum+1];
                continue; 
            }
            
            //Read ENR in dB for each frequency and src port, usually ~15dB
            FloatM ENRdB;
//            ENRdB[SITE_1] = 15.0; //fixed ENRdB for testing
            RF.ReadCalFactorsNoise(srcPin, RF_CALFACTOR_NOISE_ENR, Freq, ENRdB);
            
            FloatS noiseHot_power = noiseHot[freqIdx][portNum+1];
            FloatS noiseCold_power = noiseCold[freqIdx][portNum+1];
            RxYCal[freqIdx][portNum+1] = noiseHot_power / (noiseCold_power + 1e-21);
            FloatS noisePower = ENRdB[SITE_1] - 10 * MATH.Log(MATH.Abs(RxYCal[freqIdx][portNum+1] - 1.0));            
            NFdB[freqIdx][portNum+1] = noisePower;

//            cout << "Freq = " << Freq 
//                 << "\t Hot = " << noiseHot_power 
//                 << "\t Cold = " << noiseCold_power
//                 << "\t Y Factor = " << RxYCal[freqIdx][portNum+1] 
//                 << "\t NFdB = " << noisePower << endl;
            DatalogString = "NFdB Source -> [" + noise_source_port + "] @ " + (Freq/1e6).GetText() + "MHz, ENR = " + ENRdB.GetText();
            FloatS lowlim = (freqIdx / 12) + 4;
            FloatS hilim  = (freqIdx / 24) + 10;
            DLOG.Value(srcPin, noisePower, lowlim, hilim, "dB", DatalogString, bin, Test_Failed, ++TNum);
            TIME.Wait(0.0);
        } //end freqIdx, calculations/datalogging
        RF.Terminate(msrPin);
        TIME.Wait(1msec);
    } //end portNum

    StringS SerialNum = Globals::GetSerialNum();
    StringS OutputFileName = Globals::GetSavePath() + TestType + "_" + SerialNum + ".txt";
    WriteSVArray(NFdB, Headers, OutputFileName);
    DLOG.Text("");
    DLOG.Text("Noise Diode Data Saved");
    DLOG.Text("To Plot: \n python /u/acondry/Documents/plotter.py " + OutputFileName);
    DLOG.Text("");

    RFDIAG.ResetPort(Brick, Module);
    
    //--------------- Optional Plotting ------------------
    if(Plot_Cold_Noise || Plot_Hot_Noise || Plot_NFdB)
    {
        StringS1D plotHeaders(Headers.GetSize() + 2);
        for (int i = 0; i < Headers.GetSize(); i++)
            plotHeaders[i] = Headers[i];
        plotHeaders[Headers.GetSize()] = "Low Limit";
        plotHeaders[Headers.GetSize()+1] = "High Limit";
        FloatS2D plotColdPowerdB(FreqLimSize, Headers.GetSize()+2);
        FloatS2D plotHotPowerdB(FreqLimSize, Headers.GetSize()+2);
        FloatS2D plotNFdB(FreqLimSize, Headers.GetSize()+2);
        for (int freqIdx = 0; freqIdx < FreqLimSize; freqIdx++) 
        {
            Freq = FreqAndLimits[freqIdx][0];
            for (int portNum = 0; portNum < Headers.GetSize()+1; portNum++) 
            {
                if(portNum == 0)
                {
                    plotColdPowerdB[freqIdx][portNum] = Freq / 1e6;
                    plotHotPowerdB[freqIdx][portNum] = Freq / 1e6;
                    plotNFdB[freqIdx][portNum] = Freq / 1e6;
                } else if (portNum < Headers.GetSize()) {
                    plotColdPowerdB[freqIdx][portNum] = 30 + 10 * log(noiseCold[freqIdx][portNum]);
                    plotHotPowerdB[freqIdx][portNum] = 30 + 10 * log(noiseHot[freqIdx][portNum]);
                    plotNFdB[freqIdx][portNum] = NFdB[freqIdx][portNum];
                } else {
                    plotColdPowerdB[freqIdx][portNum] = -0.25*freqIdx-75; //low lim, FreqLimSize = 55
                    plotColdPowerdB[freqIdx][portNum+1] = -0.25*freqIdx-95; //high lim
                    plotHotPowerdB[freqIdx][portNum] = -0.4*freqIdx-70; //low lim
                    plotHotPowerdB[freqIdx][portNum+1] = -0.4*freqIdx-50; //high lim
                    plotNFdB[freqIdx][portNum] = 0.11*freqIdx+1; //low lim
                    plotNFdB[freqIdx][portNum+1] = 0.11*freqIdx+9; //high lim
                }
            }
        }
        if(Plot_Cold_Noise)
          {
            GNUPlotSV NoisePlotCold("noisecold", "RF32 Quad Port Module Cold Noise Power Receive Path");
            NoisePlotCold.SetXLabel("Freq [MHz]");
            NoisePlotCold.SetYLabel("Noise Power Cold dB");
            NoisePlotCold.SetPersist(true);
            NoisePlotCold.PlotXY(plotColdPowerdB,plotHeaders);
            //NoisePlotCold.WriteToPipe("f(x) = 1e-5*
            NoisePlotCold.Close();
        }
        if(Plot_Hot_Noise)
          {
            GNUPlotSV NoisePlotHot("noiseHot", "RF32 Quad Port Module Hot Noise Power Receive Path");
            NoisePlotHot.SetXLabel("Freq [MHz]");
            NoisePlotHot.SetYLabel("Noise Power Hot dB");
            NoisePlotHot.SetPersist(true);
            NoisePlotHot.PlotXY(plotHotPowerdB,plotHeaders);
            NoisePlotHot.Close();
        }
        if(Plot_NFdB)
          {
            GNUPlotSV NFdBPlot("noiseFigure", "RF32 Quad Port Module Noise Figure Receive Path");
            NFdBPlot.SetXLabel("Freq [MHz]");
            NFdBPlot.SetYLabel("Noise Figure dB");
            NFdBPlot.SetPersist(true);
            NFdBPlot.PlotXY(plotNFdB,plotHeaders);
            NFdBPlot.Close();
        }
    } //end plotting
    
    if (Test_Failed == true)
        TestResult = TM_FAIL;
    else
        TestResult = TM_PASS;

    DLOG.Text("");
    DLOG.Text(" End of ENR Receive (Noise Diode) Tests");
    DLOG.Text(" Result: " + TestResult);
    DLOG.Text("");

    return TestResult;
}

//ACondry Feb 23 2022
TMResultS QPNoiseSource(BoolS SelectPort, UnsignedS QuickOnePort, BoolS SelectFreq, UnsignedS QuickOneFreq)
{
    TMResultS   TestResult = TM_PASS;
    BoolM       Test_Failed = false;
    StringS     bin = "Fail";
    StringS     TestName = "REDDRAGONCalNoiseSource_FVT";
    BoolS       UserQuit = false;
    StringS     DatalogString = "";
    UnsignedS   TNum = 0;
    UnsignedS   Brick, Module;

    Brick = 3; //Globals::GetBrick();
    Module = 1; //Globals::GetModule();

    StringS TestType = "QPNoiseDiode";

    StringS1D Headers(5);
    Headers[0] = "Freq [MHz]";
    
    const char* qp_noise_source[] = {"J7", "J8"};
    StringS1D QP_Noise_Source(qp_noise_source);

    const int noise_nums[] = {1, 2, 3, 4};
    const char* qp_noise_measure[] = {"J1", "J4", "J2", "J3"};
    StringS1D QP_Noise_Measure(qp_noise_measure);

    //Frequency and Limit array initialization
    StringS1D freqFiles, testNamesS1D(StringS1D(1,TestType));
    freqFiles = Globals::SearchSrcFiles(testNamesS1D);
    FloatS2D FreqAndLimits; // Index 0 -> Etc Freq, LowLim, HighLim
    FreqAndLimits = Globals::ReadSrcFile(freqFiles[0]);
    IntS FreqLimSize = FreqAndLimits.GetSize(2);
    FloatS Freq;

    FloatS2D noiseCold(FreqLimSize, Headers.GetSize(), 1e-12);
    FloatS2D noiseHot(FreqLimSize, Headers.GetSize(), 10e-12);
    FloatS2D RxYCal(FreqLimSize, Headers.GetSize(), 10);
    //FloatS2D NFdB(FreqLimSize, Headers.GetSize(), 10);
    FloatS2D measuredENR(FreqLimSize, Headers.GetSize(), 10);
    
    UnsignedS numaverages = 128;
    for (int portNum = 0; portNum < QP_Noise_Measure.GetSize(); portNum++)
    {
        if (SelectPort && portNum != QuickOnePort)
            continue;
        StringS noise_source_port = QP_Noise_Source[portNum%2];
        PinM srcPin = Globals::GetTesterPortPin(noise_source_port);
        StringS noise_measure_port = QP_Noise_Measure[portNum];
        PinM msrPin = Globals::GetTesterPortPin(noise_measure_port);
        Headers[portNum + 1] = "Src: " + noise_source_port + " Meas: " + noise_measure_port;
        
        RFDIAG.ResetPort(3, 1);
        RF.DeleteSetup("QP_NOISE_SOURCE");
        RF.DefineSetup("QP_NOISE_SOURCE", srcPin, RF_SOURCE_NOISE); 
        RF.ResolveSetup("QP_NOISE_SOURCE");
        if (!RFDIAG.GetSetupResolved())
        {
            cout << "Bad source setup" << endl;
            throw std::exception();
        }
        RF.SelectSetup("QP_NOISE_SOURCE");
        
        RF.DefineSetup("QP_NOISE_SOURCE", msrPin, RF_MEASURE);
        RF.ResolveSetup("QP_NOISE_SOURCE");
        if (!RFDIAG.GetSetupResolved())
        {
            cout << "Bad measure setup" << endl;
            throw std::exception();
        }
        RF.SelectSetup("QP_NOISE_SOURCE");
        
        DLOG.Text("Measuring Noise Source ENR of [" + noise_measure_port + "]");

        //--------------- Cold Noise Measurement ------------------
        
        FloatS dutGain = 1;
        BoolS NoiseOn = false;
        RFDIAG.SetPortSrcNoise(3, 1, NoiseOn, noise_nums[portNum]);
        TIME.Wait(1.0);

        // take cold noise measurements for all frequencies in the limits list
        for (int freqIdx = 0; freqIdx < FreqLimSize; freqIdx++)
        {
            Freq = FreqAndLimits[freqIdx][0];
            if (SelectFreq && Freq != QuickOneFreq)
                continue;

            //Read source DSA from the calfactors to maintain a 15dB ENR at all frequencies
            FloatM portDSA;
            RF.ReadCalFactorsNoise(srcPin, RF_CALFACTOR_NOISE_PORT_DSA, Freq, portDSA);
            //portDSA[SITE_1] = -2.23e-9 * Freq + 28; //DSA approximation (should be 25dB @ 1GHz - 6dB @ 8GHz
            
            FloatM1D noise(5, 0);
            FloatM1D noiseSim(5, 0);
            RF.SetMeasureNoiseTermination(msrPin, Freq, srcPin, dutGain, numaverages, RF_LO_MODE(0), RF_NOISE_BW(0));
            RF.Prepare();
            RFDIAG.SetPortOutputDSA(3, 1, noise_nums[portNum], portDSA[SITE_1]);            RF.StartMeasure(msrPin);
            RF.Wait(msrPin);
            RF.ReadNoise(msrPin, noise, noiseSim);
            noiseCold[freqIdx][portNum+1] = noise[SITE_1][3];
        } //end freqIdx, cold noise measurement

        //--------------- Hot Noise Measurement ------------------
        NoiseOn = true;
        RFDIAG.SetPortSrcNoise(3, 1, NoiseOn, noise_nums[portNum]);
        TIME.Wait(1.0);
        
        // take hot noise measurements for all frequencies in the limits list
        for (int freqIdx = 0; freqIdx < FreqLimSize; freqIdx++)
        {
            Freq = FreqAndLimits[freqIdx][0];
            if (SelectFreq && Freq != QuickOneFreq)
                continue;
            
            FloatM portDSA;
            RF.ReadCalFactorsNoise(srcPin, RF_CALFACTOR_NOISE_PORT_DSA, Freq, portDSA);
            //portDSA[SITE_1] = -2.23e-9 * Freq + 28; //DSA approximation (should be 25dB @ 1GHz - 6dB @ 8GHz)
            
            FloatM1D noise(5, 0);
            FloatM1D noiseSim(5, 0);
            RF.SetMeasureNoiseTermination(msrPin, Freq, srcPin, dutGain, numaverages, RF_LO_MODE(0), RF_NOISE_BW(0));
            RF.Prepare();
            RFDIAG.SetPortOutputDSA(3, 1, noise_nums[portNum], portDSA[SITE_1]);
            RF.StartMeasure(msrPin);
            RF.Wait(msrPin);
            RF.ReadNoise(msrPin, noise, noiseSim);
            noiseHot[freqIdx][portNum+1] = noise[SITE_1][3];
        } //end freqIdx, hot noise measurement
        
        //--------------- Calculations/Datalogging ------------------
        for (int freqIdx = 0; freqIdx < FreqLimSize; freqIdx++)
        {
            Freq = FreqAndLimits[freqIdx][0];
            if (SelectFreq && Freq != QuickOneFreq)
                continue;
            
            //set the first index, [x][0], to Freq in MHz for each array
            if (portNum == 0)
            {
                noiseHot[freqIdx][portNum] = Freq / 1e6;
                noiseCold[freqIdx][portNum] = Freq / 1e6;
                RxYCal[freqIdx][portNum] = Freq / 1e6;
                measuredENR[freqIdx][portNum] = Freq / 1e6;
            }
            
            //skip *.0GHz frequencies due to extraneous measurements
            if (fmod(Freq.GetScalarValue(), 1e9) == 0)
            {
                measuredENR[freqIdx][portNum+1] = measuredENR[freqIdx-1][portNum+1];
                continue; 
            }
            
            FloatM NFsysdB, NFsys;
            RF.ReadCalFactorsNoise(srcPin, RF_CALFACTOR_NOISE_NFSYS, Freq, NFsysdB);
            NFsys = MATH.Pow(10.0, NFsysdB/10.0);
            FloatS noiseHot_power = noiseHot[freqIdx][portNum+1];
            FloatS noiseCold_power = noiseCold[freqIdx][portNum+1];
            RxYCal[freqIdx][portNum+1] = noiseHot_power / (noiseCold_power + 1e-21);
            FloatS measENRdB = 10 * MATH.Log(MATH.Abs(RxYCal[freqIdx][portNum+1] - 1.0) * NFsys[SITE_1]);
            measuredENR[freqIdx][portNum+1] = measENRdB;

//            cout << "Freq = " << Freq 
//                 << "\t Hot = " << noiseHot_power 
//                 << "\t Cold = " << noiseCold_power
//                 << "\t Y Factor = " << RxYCal[freqIdx][portNum+1] 
//                 << "\t ENRdB = " << measENRdB << endl;
            DatalogString = "ENRdB Source -> [" + noise_source_port + "] @ " + (Freq/1e6).GetText() + "MHz, NFsysdB = " + NFsysdB.GetText();
            DLOG.Value(srcPin, measENRdB, 14.0, 17.0, "dB", DatalogString, bin, Test_Failed, ++TNum);
            TIME.Wait(0.0);
        } //end freqIdx, calculations/datalogging
        RF.Terminate(msrPin);
        TIME.Wait(1msec);
    } //end portNum

    StringS SerialNum = Globals::GetSerialNum();
    StringS OutputFileName = Globals::GetSavePath() + TestType + "_" + SerialNum + ".txt";
    WriteSVArray(measuredENR, Headers, OutputFileName);
    DLOG.Text("");
    DLOG.Text("Noise Diode Source Data Saved");
    DLOG.Text("To Plot: \n python /u/acondry/Documents/plotter.py " + OutputFileName);
    DLOG.Text("");

    RFDIAG.ResetPort(3, 1);
    
    if (Test_Failed == true)
        TestResult = TM_FAIL;
    else
        TestResult = TM_PASS;

    DLOG.Text("");
    DLOG.Text(" End of ENR Source (Noise Diode) Tests");
    DLOG.Text(" Result: " + TestResult);
    DLOG.Text("");

    return TestResult;

}

/*******************************************************************/
