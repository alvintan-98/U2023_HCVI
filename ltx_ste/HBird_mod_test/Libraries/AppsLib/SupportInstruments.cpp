
#include "DiagCommonSupport.h"

#include "SupportInstruments.h"
using namespace std;


//---This section create complex sinewave for debug purpose---------------------------------------------------
//
void SwgSource(PinML swgPins, DSPConnectPathS Connect, FloatS Range, FloatS SampleRate, UnsignedS N ,  
               FloatS Frequency, FloatS waveAmpl)
{
    StringS WaveformName = "sineWave";
    //UnsignedS N = (SampleRate/awgbinRes);
    
    FloatM Amplitude = waveAmpl;
    FloatM Offset    = 0.0;
    FloatM sineFreq  = Frequency;
    FloatM Phase     = 0.0;
    UnsignedM Points = N;
    FloatS PeakAmp = waveAmpl;    
    
    FloatM1D waveForm(N, 0.0);
    FloatS1D Sine1(N, 0.0);
    FloatS1D Sine2(N, 0.0);
    FloatS IPhase = 0.0;
    FloatS QPhase = MATH.Rad(FloatS(90.0));
    //DSPDIAG.SetDDS(swgPins, 400e6);
    BoolS DoSinx = false;
    DSP.Initialize (swgPins);
    // Establish SWGHSB connections to input pins
    DSP.Connect(swgPins, Connect, DSP_MODE_SE);
    DSP.SetOffsetMode (swgPins, DSP_OFFSET_GROUND);
    DSP.SetCommonModeOffset(swgPins, 0.0);              
    
    Sine1 = MATH.SineFrequency(SampleRate, N, PeakAmp, Frequency, IPhase, DoSinx);
    //Sine2 = MATH.SineFrequency(SampleRate, NumSamples, PosFullScale, Frequency, QPhase, DoSinx);
    //waveForm = Sine1;
    DSP.DefineWaveform(WaveformName, swgPins);
    //DSP.DefineSineWaveform(WaveformName, swgPins, Amplitude,Offset, sineFreq, Phase, Points);
    DSP.SetSampleRate  (WaveformName, SampleRate); 
    DSP.SetFilter      (WaveformName, DSP_FILTER_LOW_PASS, Frequency); //FilterFreq =50e6;
    DSP.SetRange       (WaveformName, Range);	
    DSP.LoadWaveform   (WaveformName, Sine1);
    DSP.Select(WaveformName, swgPins);
    DSP.Prepare();
    
    DSP.Start(swgPins);
    TIME.Wait(0.001);
    //DSP.Stop(swgPins);
    
}

/*====Reference section===================
DefineSineWaveform(const StringS& Waveform, const PinML& Pins, const FloatM& Amplitude, 
								   const FloatM& Offset, const FloatM& Frequency, const FloatM& Phase, const UnsignedM& Points);

*/

//=========================================================================
FloatM2D DigMeas( PinML DigPins, DSPConnectPathS DigConnect, FloatS DigFilterFreq, FloatS  DigRange, FloatS  DigOffset,
              FloatS DigSampleRate, UnsignedS DigNumSamples , UnsignedS DigNumAverages, BoolS  DigUtp, BoolS debugPlot) 
{
    IntS   maxNum    = 1024*1024; 
    StringS DigWaveName = "DigMeasData";
    //UnsignedS DigNumSamples = (SampleRate/digbinRes);
    //----------------------------------------------------------
    BoolM1D timedOut   (DigPins.GetNumPins(), true);
    BoolM1D notTimedOut(DigPins.GetNumPins(), false);
    //----------------------------------------------------------
    
    DSP.Initialize (DigPins);
    // Establish DIGHSB connections to input pins
    DSP.Connect(DigPins, DigConnect, DSP_MODE_SE);
    //DSP.SetOffsetMode (DigPins, DSP_OFFSET_GROUND);
    //DSP.SetCommonModeOffset(DigPins, DigOffset);      
    
    // Define a waveform to contain the digitized input signal
    DSP.DefineWaveform (DigWaveName, DigPins ); 
    DSP.SetSampleRate  (DigWaveName, DigSampleRate); 
    DSP.SetFilter      (DigWaveName, DSP_FILTER_LOW_PASS, DigFilterFreq); //FilterFreq =50e6;
    //DSP.SetRange       (DigWaveName, DigRange     );	
    FloatS SamplePerPoint = DSP.GetSamplesPerPoint (DigWaveName);
 
        //TIME.Wait(((float)NumSamples/(float)SampleRate) *(float)NumAverages);  //add more time for LowSamplingRate mode SPR need
    if(DigUtp == true)
    {
        if(DigNumSamples>maxNum)
        {
          cout<< "MaxMem size with UTP is 1M"<<endl;
          //return waveData;             
        }  
        else
        {
          DSP.SetUTPAveraging (DigWaveName, DigNumAverages);
        }
     }
 
     DSP.SetPoints(DigWaveName, DigNumSamples); 
     // Select and prepare waveform
     DSP.Select(DigWaveName, DigPins);
     DSP.Prepare();
     TIME.Wait(0.01);		
    
     DSP.SetTimeout(((float)DigNumSamples/(float)DigSampleRate) *(float)DigNumAverages);
     FloatS timeoutVal = DSP.GetTimeout();
     timeoutVal.Print();
     
     DSP.Start(DigPins);
     BoolM1D waitStatus = DSP.Wait(DigPins);
     //TIME.Wait(((float)DigNumSamples/(float)DigSampleRate) *(float)DigNumAverages);  //add more time for LowSamplingRate mode SPR need
     
     FloatM2D simData(DigPins.GetNumPins(), DigNumSamples);
     FloatM2D measData(DigPins.GetNumPins(), DigNumSamples);
     FloatS1D data(DigNumSamples);
     FloatS1D data2(DigNumSamples,0.0);
     FloatS1D MagTempSV(DigNumSamples);
     FloatS1D MagTempSV2(DigNumSamples);
     
     if(waitStatus == notTimedOut)
     {
          DSP.ReadWaveform(DigWaveName, DigPins, measData, simData); 
     }
     else
     {   
          DLOG.Text("!!!!!!!!!!!!!Dig is Tiemout Abort Test Function!!!!!!!!!!!!!!!!");
          cout<<"timeOut"<<endl;        
          //abort();  
          //return waveData;
     }
     data = measData[SITE_1][0];
     return measData;                 
}
//===================================================================

