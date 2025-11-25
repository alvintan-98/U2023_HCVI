
#include "ViperHardware.h"
#include <math.h>
#include <stdio.h>
//#include "ModDemod.h"
#define USING_NIGHTHAWK

ViperRefClock::ViperRefClock(const PinM &ClockPin)
{

    m_Pin = ClockPin;
    CAL_GEN_ADDR = 13;
    sour = 1;


}
ViperRefClock::~ViperRefClock()
{



}
void ViperRefClock::SetFrequency(const double &clockFreq)
{

 printf("ViperRefClock::SetFrequency( %f )\n", clockFreq);

#ifndef USING_NIGHTHAWK
 
    PinM clkPin = m_Pin;

    FloatS1D FreqLevel(2,0.0);

    DSP.Initialize(clkPin);
    DSP.DefineWaveform("refclk", clkPin);
    DSP.SetSampleRate("refclk", clockFreq); //163.84e6
    DSP.SetPoints("refclk", 1024);
    DSP.Connect(clkPin,  DSP_TO_COAX1, DSP_MODE_SE);
    DSP.Select("refclk", clkPin);
    DSP.Prepare();
    TIME.Wait(200msec);
#else
    //PinM clkPin = m_Pin;
     
   // VSA.HW.SourceCw(clkPin, 6.0, clockFreq);
   
    GPIB.Initialize(CAL_GEN_ADDR,GPIB_EOS_DEFAULT,0x0A );
     if(!GPIB.Detect(CAL_GEN_ADDR))
    {
        fprintf(stderr, "ERROR --> Generator Not Found on GPIB Address %u\n", CAL_GEN_ADDR);
        return;
    }

   // StringS generator_id;
   // GPIB.Talk(CAL_GEN_ADDR, "*IDN?");
   // generator_id = GPIB.Listen(CAL_GEN_ADDR);
    
  //  printf("Calibration Generator Found: %s\n", ((std::string)generator_id).c_str());

  
    FloatS level = 0.0;
    StringS gen_string = "SOUR"+CONV.UnsignedToString(sour)+":FREQ " + CONV.FloatToString(FloatS(clockFreq));          
    GPIB.Talk(CAL_GEN_ADDR, gen_string);
    gen_string = "SOUR"+CONV.UnsignedToString(sour)+":POW "+CONV.FloatToString(FloatS(level));
    
   // printf(" Generator String = %s\n", ((std::string)(gen_string)).c_str());
    
    GPIB.Talk(CAL_GEN_ADDR, gen_string);
    TIME.Wait(0.0);




#endif

}





///////////////////////////

ViperSource::ViperSource(const PinM &DspIPin, const PinM &DspQPin, const PinM &refClockPin, const double & pllN): m_RefClock(refClockPin)
{

    m_DspIPin = DspIPin;
    m_DspQPin = DspQPin;
    m_pllN = pllN;
    
    m_RefClock.SetSour2(true);


   
    m_nominalBBLevel = 1.0;
    
    
    m_NToDividerMap[53] = 0x15;
    m_NToDividerMap[53.5] = 0x14;
    m_NToDividerMap[54] = 0x13;
    m_NToDividerMap[54.5] = 0x12;
    m_NToDividerMap[55] = 0x11;
    m_NToDividerMap[55.5] = 0x10;
    m_NToDividerMap[56] = 0x1F;
    m_NToDividerMap[56.5] = 0x00;
    m_NToDividerMap[57] = 0x01;
    m_NToDividerMap[57.5] = 0x02;
    m_NToDividerMap[58] = 0x03;
    m_NToDividerMap[58.5] = 0x04;
    m_NToDividerMap[59] = 0x05;
    m_NToDividerMap[59.5] = 0x06;
    m_NToDividerMap[60] = 0x07;
    m_NToDividerMap[60.5] = 0x08;
    m_NToDividerMap[61] = 0x09;
    m_NToDividerMap[61.5] = 0x0A;
    m_NToDividerMap[62] = 0x0B;
    m_NToDividerMap[62.5] = 0x0C;
    m_NToDividerMap[63] = 0x0D;
    m_NToDividerMap[63.5] = 0x0E;
    m_NToDividerMap[64] = 0x0F;
    
    
    m_FreqToVcoBandMap[57e9] = 0x0;
    m_FreqToVcoBandMap[57.24e9] = 0x01;
    m_FreqToVcoBandMap[57.5e9] = 0x00;
    m_FreqToVcoBandMap[57.78e9] = 0x01;
    m_FreqToVcoBandMap[58e9] = 0x01;
    m_FreqToVcoBandMap[58.32e9] = 0x02;
    m_FreqToVcoBandMap[58.5e9] = 0x01;
    m_FreqToVcoBandMap[58.86e9] = 0x02;
    m_FreqToVcoBandMap[59e9] = 0x02;
    m_FreqToVcoBandMap[59.4e9] = 0x03;
    m_FreqToVcoBandMap[59.5e9] = 0x02;
    m_FreqToVcoBandMap[59.94e9] = 0x03;
    m_FreqToVcoBandMap[60e9] = 0x03;
    m_FreqToVcoBandMap[60.48e9] = 0x04;
    m_FreqToVcoBandMap[60.5e9] = 0x03;
    m_FreqToVcoBandMap[61.02e9] = 0x04;
    m_FreqToVcoBandMap[61.0e9] = 0x04;
    m_FreqToVcoBandMap[61.56e9] = 0x05;
    m_FreqToVcoBandMap[61.5e9] = 0x04;
    m_FreqToVcoBandMap[62.1e9] = 0x05;
    m_FreqToVcoBandMap[62e9] = 0x05;
    m_FreqToVcoBandMap[62.64e9] = 0x06;
    m_FreqToVcoBandMap[62.5e9] = 0x05;
    m_FreqToVcoBandMap[63.18e9] = 0x06;
    m_FreqToVcoBandMap[63.0e9] = 0x06;
    m_FreqToVcoBandMap[63.72e9] = 0x07;
    m_FreqToVcoBandMap[63.5e9] = 0x06;
    m_FreqToVcoBandMap[64e9] = 0x07;
    m_FreqToVcoBandMap[64.8e9] = 0x07;
    
    printf("ViperSource m_FreqToVcoBandMap.size = (%zd)\n", m_FreqToVcoBandMap.size());   
    
    
    
    //TODO Reanable when ready
    //Initialize();
    
     SetCarrierFrequency(60.48e9);


}
ViperSource::~ViperSource()
{





}
void ViperSource::Initialize()
{

    m_control.WriteRegister(0, 0x0);
    m_control.WriteRegister(1, 0x0);
    m_control.WriteRegister(2, 0xF0);
    m_control.WriteRegister(3, 0x1F);
    m_control.WriteRegister(4, 0x3E);
     m_control.WriteRegister(5, 0xF4);
//   m_control.WriteRegister(5, 0xF6);
    m_control.WriteRegister(6, 0x8F);
    m_control.WriteRegister(7, 0xFF);
    m_control.WriteRegister(8, 0x3F);
    m_control.WriteRegister(9, 0x88);
    m_control.WriteRegister(10, 0xF0);
    m_control.WriteRegister(11, 0xFF);
    m_control.WriteRegister(12, 0x5F);
    m_control.WriteRegister(13, 0x80);
    m_control.WriteRegister(14, 0x74);
    
    
  
}





void ViperSource::SetSynth(const double &NDivider, const unsigned &bandBits)
{

printf("ViperSource::Set Synth ND %f    BB %u\n", NDivider, bandBits);
    if(!m_NToDividerMap.count(NDivider))
    {
        fprintf(stderr, "ViperSource::SetSynth-> Error: invalid NDivider Value!\n");
        return;
    }
    m_pllN = NDivider;
    unsigned divval = m_NToDividerMap[NDivider];
    
    unsigned b10  = m_control.ReadRegister(10);
    unsigned divratio_4 = divval & 0x10;
    divratio_4 >>= 4;
    b10&=0xFE;
    b10|=divratio_4;
    
    m_control.WriteRegister(10, b10);
    
    
    unsigned b11 = 0;  // m_control.ReadRegister(11);
    unsigned divrat = divval & 0x0F;
    divrat<<= 4;
   // b11&=0x00;
    b11|=divrat;
    
    unsigned bbits = bandBits & 0x07;
    bbits<<=1;
    b11|=bbits;
    b11|=0x01;
    m_control.WriteRegister(11, b11);





};
bool ViperSource::IsLocked()
{
    unsigned b15 = m_control.ReadRegister(15);
    b15&=0xC0;
    if(b15 == 0x40)
        return(true);
    return(false);



}
//0 = low gain, 15 = high gain
void ViperSource::SetVgaGain(const unsigned &vgavalue)
{
    unsigned gainvalue = vgavalue;
    if(vgavalue>15)
    {
        fprintf(stderr, "ViperSource::SetVgaGain -> invalid gain setting. Gain will be set to minimum\n");   
        gainvalue = 15;
    }
    
    gainvalue<<=4;
    gainvalue|=0x0F;
    m_control.WriteRegister(7, gainvalue);
    


}
void ViperSource::SetVgaGain(const double &gainDb)
{
    int gainvalue = (int)roundf((20.0-gainDb)/1.25) ;
    if(gainvalue<0)
    {
          fprintf(stderr, "ViperSource::SetVgaGain -> invalid gain setting. Gain will be set to minimum\n");  
    
            gainvalue =15;
    
    }
    SetVgaGain((unsigned)gainvalue);
    printf("Gainvalue = %i\n", gainvalue);

}
void ViperSource::RegisterDump()
{
    printf("ViperSource\n");
    for(int i =0;i<16;i++)
    {
        unsigned reg = m_control.ReadRegister(i);
        printf("Register    %i      0x%x\n", i, reg);
    
    
    }




}
unsigned ViperSource::GetVcoBand(const double &rfFreq)
{
 unsigned vcoband = 0;
 printf("Inside ViperSource::GetVcoBand(%f)\n", rfFreq/1e9);

  printf("ViperSource m_FreqToVcoBandMap.size = (%zd)\n", m_FreqToVcoBandMap.size());
if(m_FreqToVcoBandMap.size())
{
   
    std::map<double, unsigned >::iterator afterIt = m_FreqToVcoBandMap.lower_bound(rfFreq);
    std::map<double, unsigned>::reverse_iterator lastIt = m_FreqToVcoBandMap.rbegin();
     double freq_before, freq_after;
 
        if((afterIt == m_FreqToVcoBandMap.begin())||((*afterIt).first == rfFreq))   //at the beginning, or exact match
        {
            freq_before  = freq_after  = (*afterIt).first;
            printf("ViperSource::GetVcoBand. At the beginning or exact match.F1 %f.   F2 %f\n",freq_before,freq_after); 
        } if(afterIt->first == lastIt->first)       //at the end
        {
            freq_before  = freq_after  = (*afterIt).first;

            printf("ViperSource::GetVcoBand. At the end.F1 %f.   F2 %f\n",freq_before,freq_after); 
        
        }else {	//We are in the middle somewhere
            freq_after = (*afterIt).first;
            afterIt--;
            freq_before = (*afterIt).first;
            printf("ViperSource::GetVcoBand. At the middle somewhere.F1 %f.   F2 %f\n",freq_before,freq_after); 
        }
   
    double distance_after = fabs(rfFreq-freq_after);
    double distance_before = fabs(rfFreq-freq_before);
   
 
    if(distance_after<distance_before)
    {
        vcoband = m_FreqToVcoBandMap[freq_after];
        printf("ViperSource::GetVcoBand. distance after < distance before. %d.\n" ,vcoband); 

    } else
    {
        vcoband = m_FreqToVcoBandMap[freq_before];
        printf("ViperSource::GetVcoBand. %d.\n" ,vcoband); 

    }
    }
    
    return(vcoband);

}
void ViperSource::SetCarrierFrequency(const double &rfFreq)
{
     printf("ViperSource::SetCarrierFrequency:  %f\n", rfFreq);
    printf("ViperSource::SetCarrierFrequency->Calling GetVcoBand( %f)\n", rfFreq);
    unsigned vcoband = GetVcoBand(rfFreq);
    SetSynth(m_pllN, vcoband);
    
 printf("ViperSource::SetCarrierFrequency:  %f  %f  %u\n", rfFreq/1e9, m_pllN, vcoband);
    
    SetReferenceClock( ((rfFreq/7)/m_pllN) *2.0);
    TIME.Wait(0.005);
    
    if(!IsLocked())
    {
        fprintf(stderr, "ViperSource::SetCarrierFrequency->SOURCE IS UNLOCKED!!\n");
        fprintf(stderr, "   Freq = %f       N = %f      VCOBand = %u\n", rfFreq/1e9, m_pllN, vcoband);
    }
    
    
    
}
void ViperSource::SetReferenceClock(const double &refFreq)
{

    m_RfFreq = (m_pllN*refFreq*3.0) + (m_pllN*refFreq)/2.0;
    m_RefClockFreq = refFreq;


    m_RefClock.SetFrequency(m_RefClockFreq);

}

void ViperSource::SourceWaveform(const StringS &waveName, FloatM1D &iArray, FloatM1D &qArray, const FloatS &sampleRate, const FloatS &filter, const FloatS &gainImbalance, const FloatS &quadratureError, const FloatS &timeSkew, const FloatS &dci, const FloatS &dcq)
{

   ViperMath MD_Math;

    PinML swgPins = m_DspIPin + m_DspQPin;
    PinML swgPinI = m_DspIPin;
    PinML swgPinQ = m_DspQPin;

    StringS WaveformName = waveName;
    StringS WaveformNameQ = waveName + "Q";
    
    FloatM1D ia = iArray;
    FloatM1D qa = qArray;
     ///////////
    //NormalizeHere
    ///////////


    m_math.SkewIQ(ia, qa, sampleRate, timeSkew);
    ia/=gainImbalance;
    m_math.QuadraturePhaseCorrection(ia, qa,quadratureError);
     m_math.NormalizeToRss(ia, qa);

    
    
    
#ifndef USING_NIGHTHAWK
    
    
    
    
    

    PinMLIter PinIter = swgPins.Begin();

    FloatS Range = 1.0;
    FloatS digitalGain = m_nominalBBLevel;
    ///////////
    //NormalizeHere
    ///////////

//
//    m_math.SkewIQ(iArray, qArray, sampleRate, timeSkew);
//    iArray*=gainImbalance;
//    m_math.QuadraturePhaseCorrection(iArray, qArray,quadratureError);
//     m_math.NormalizeToRss(iArray, qArray);

//iArray*=0.1;
//qArray*=0.1;
    //////////
    DSP.Initialize (swgPins);
 
    DSP.Connect(swgPins,  DSP_TO_DUT, DSP_MODE_DIFF);
     DSP.SetOffsetMode (swgPins, DSP_OFFSET_GROUND);
 

   
    DSP.SetCommonModeOffset(swgPins, 0.0);


    DSP.DefineWaveform(WaveformName, swgPinI);


    DSP.SetSampleRate  (WaveformName, sampleRate);
    DSP.SetFilter      (WaveformName, DSP_FILTER_LOW_PASS, filter);
    DSP.SetRange       (WaveformName, Range);
    //  DSP.LoadWaveform   (WaveformName, iArray);		//This needs to be LoadNormalizedWaveform
    DSP.LoadNormalizedWaveform   (WaveformName, ia);		//This needs to be LoadNormalizedWaveform
    DSP.SetGain        (swgPinI, digitalGain, DSP_DIGITAL_GAIN);

    DSP.Select         (WaveformName, swgPinI);



    DSP.DefineWaveform(WaveformNameQ, swgPinQ);

    DSP.SetSampleRate  (WaveformNameQ, sampleRate);
    DSP.SetFilter      (WaveformNameQ, DSP_FILTER_LOW_PASS, filter); //FilterFreq =50e6;
    DSP.SetRange       (WaveformNameQ, Range);
    //DSP.LoadWaveform   (WaveformNameQ, qArray);
    DSP.LoadNormalizedWaveform   (WaveformNameQ, qa);
    DSP.SetGain        (swgPinQ, digitalGain, DSP_DIGITAL_GAIN);
    DSP.Select         (WaveformNameQ, swgPinQ);
    DSP.Prepare();

    TIME.Wait(0.001);

    DSP.Prepare();
    DSP.Start(swgPins);

    TIME.Wait(0.001);
    TIME.Wait(0.001);
#else
    PinM BasebandIPin =m_DspIPin  ;
    PinM BasebandQPin =   m_DspQPin;
    StringS iqWaveName = WaveformName;
    
   // DSP.Initialize( BasebandIPin+BasebandQPin );

    DSP.DisableInterpolationMode    ( BasebandIPin+BasebandQPin );
    DSP.EnableInterpolationMode     ( BasebandIPin+BasebandQPin );

    DSP.DefineWaveform   	        ( iqWaveName,  BasebandIPin+BasebandQPin );
//TODO fix when math lib works
    MD_Math.NormalizeToRss(iArray, qArray);

    DSP.SetSampleRate       ( iqWaveName , sampleRate );
    DSP.Select              ( iqWaveName , BasebandIPin+BasebandQPin );
    DSP.SetRange            ( iqWaveName , 0.10);                   //0.33V=Vrms, Vpeak=Vrms*1.414=+-460mV

    DSP.LoadNormalizedWaveform  ( iqWaveName, BasebandIPin, ia);
    DSP.LoadNormalizedWaveform  ( iqWaveName, BasebandQPin, qa);
    DSP.SetLoopCount            ( iqWaveName,  0);

    DSP.SetInterpolationRatio       ( iqWaveName,  1 );
    DSP.SetStaticDCOutputOnStop     (BasebandIPin+BasebandQPin ,      0.0);

    DSP.SetDUTImpedance     (  BasebandIPin , 50.0);
    DSP.SetDUTImpedance     (  BasebandQPin , 50.0);

    DSP.SetGain             ( BasebandIPin , 1.0 , DSP_ANALOG_GAIN );
    DSP.SetGain             ( BasebandQPin , 1.0 , DSP_ANALOG_GAIN );
    
        DSP.SetGain             ( BasebandIPin , 0.25 , DSP_DIGITAL_GAIN );
    DSP.SetGain             ( BasebandQPin , 0.25 , DSP_DIGITAL_GAIN );


 printf("DCI = ");dci.Print();
 printf("DCQ = ");dcq.Print();
    DSP.SetCommonModeOffset ( BasebandIPin, dci);
    DSP.SetCommonModeOffset ( BasebandQPin, dcq);

    DSP.Connect             ( BasebandIPin+BasebandQPin, DSP_TO_DUT , DSP_MODE_SE );  // Connect AWG to DUT Site
    DSP.Prepare             ();
    DSP.Start               ( BasebandIPin+BasebandQPin );



#endif



}

/////////////////////
//////////////////////
//////////////////////
/////////////////////
ViperMeasure::ViperMeasure(const PinM &DspPin,const PinM &refClockPin, const unsigned &pllN): m_RefClock(refClockPin)
{
 
    m_DspPin = DspPin;
    m_pllN = pllN;
    m_RefClock.SetSour2(false);

    
    m_NToDividerMap[53] = 0x15;
    m_NToDividerMap[53.5] = 0x14;
    m_NToDividerMap[54] = 0x13;
    m_NToDividerMap[54.5] = 0x12;
    m_NToDividerMap[55] = 0x11;
    m_NToDividerMap[55.5] = 0x10;
    m_NToDividerMap[56] = 0x1F;
    m_NToDividerMap[56.5] = 0x00;
    m_NToDividerMap[57] = 0x01;
    m_NToDividerMap[57.5] = 0x02;
    m_NToDividerMap[58] = 0x03;
    m_NToDividerMap[58.5] = 0x04;
    m_NToDividerMap[59] = 0x05;
    m_NToDividerMap[59.5] = 0x06;
    m_NToDividerMap[60] = 0x07;
    m_NToDividerMap[60.5] = 0x08;
    m_NToDividerMap[61] = 0x09;
    m_NToDividerMap[61.5] = 0x0A;
    m_NToDividerMap[62] = 0x0B;
    m_NToDividerMap[62.5] = 0x0C;
    m_NToDividerMap[63] = 0x0D;
    m_NToDividerMap[63.5] = 0x0E;
    m_NToDividerMap[64] = 0x0F;
    
    m_FreqToVcoBandMap[57e9] = 0x0;
    m_FreqToVcoBandMap[57.24e9] = 0x01;
    m_FreqToVcoBandMap[57.5e9] = 0x00;
    m_FreqToVcoBandMap[57.78e9] = 0x01;
    m_FreqToVcoBandMap[58e9] = 0x01;
    m_FreqToVcoBandMap[58.32e9] = 0x02;
    m_FreqToVcoBandMap[58.5e9] = 0x01;
    m_FreqToVcoBandMap[58.86e9] = 0x02;
    m_FreqToVcoBandMap[59e9] = 0x02;
    m_FreqToVcoBandMap[59.4e9] = 0x03;
    m_FreqToVcoBandMap[59.5e9] = 0x02;
    m_FreqToVcoBandMap[59.94e9] = 0x03;
    m_FreqToVcoBandMap[60e9] = 0x03;
    m_FreqToVcoBandMap[60.48e9] = 0x04;
    m_FreqToVcoBandMap[60.5e9] = 0x03;
    m_FreqToVcoBandMap[61.02e9] = 0x04;
    m_FreqToVcoBandMap[61.0e9] = 0x04;
    m_FreqToVcoBandMap[61.56e9] = 0x05;
    m_FreqToVcoBandMap[61.5e9] = 0x04;
    m_FreqToVcoBandMap[62.1e9] = 0x05;
    m_FreqToVcoBandMap[62e9] = 0x05;
    m_FreqToVcoBandMap[62.64e9] = 0x06;
    m_FreqToVcoBandMap[62.5e9] = 0x05;
    m_FreqToVcoBandMap[63.18e9] = 0x06;
    m_FreqToVcoBandMap[63.0e9] = 0x06;
    m_FreqToVcoBandMap[63.72e9] = 0x07;
    m_FreqToVcoBandMap[63.5e9] = 0x06;
    m_FreqToVcoBandMap[64e9] = 0x07;
    m_FreqToVcoBandMap[64.8e9] = 0x07;
    
   
    Initialize();
    
 SetLoFrequency(60.48e9);

}
ViperMeasure::~ViperMeasure()
{





}

void ViperMeasure::Initialize()
{

    m_control.WriteRegister(0, 0x0);
    m_control.WriteRegister(1, 0x06);
    m_control.WriteRegister(2, 0x00);
    m_control.WriteRegister(3, 0x03);
    m_control.WriteRegister(4, 0x9E);
    m_control.WriteRegister(5, 0xFF);  //0xDF);
    m_control.WriteRegister(6, 0xC7);
    m_control.WriteRegister(7, 0x90);
    m_control.WriteRegister(8, 0xE0);
    m_control.WriteRegister(9, 0x00);
    m_control.WriteRegister(10, 0xF2);
    m_control.WriteRegister(11, 0xFF);
    m_control.WriteRegister(12, 0x5F);
    m_control.WriteRegister(13, 0x80);
    m_control.WriteRegister(14, 0x76);
     
}

unsigned ViperMeasure::GetVcoBand(const double &rfFreq)
{
 unsigned vcoband = 0;
if(m_FreqToVcoBandMap.size())
{
    printf("ViperMeasure::GetVcoBand(%f)\n", rfFreq/1e9);   
    std::map<double, unsigned >::iterator afterIt = m_FreqToVcoBandMap.lower_bound(rfFreq);
    std::map<double, unsigned>::reverse_iterator lastIt = m_FreqToVcoBandMap.rbegin();
   
     double freq_before, freq_after;
 
        if((afterIt == m_FreqToVcoBandMap.begin())||((*afterIt).first == rfFreq))   //at the beginning, or exact match
        {
            freq_before  = freq_after  = (*afterIt).first;

        } if(afterIt->first == lastIt->first)       //at the end
        {
            freq_before  = freq_after  = (*afterIt).first;
        
        }else {	//We are in the middle somewhere
            freq_after = (*afterIt).first;
            afterIt--;
            freq_before = (*afterIt).first;
        }
  
    double distance_after = fabs(rfFreq-freq_after);
    double distance_before = fabs(rfFreq-freq_before);
   
 
    if(distance_after<distance_before)
    {
        vcoband = m_FreqToVcoBandMap[freq_after];

    } else
    {
        vcoband = m_FreqToVcoBandMap[freq_before];

    }
    }
    
   //printf("VCO BADN = %u\n", vcoband);
    return(vcoband);

}

void ViperMeasure::SetSynth(const double &NDivider, const unsigned &bandBits)
{
    if(!m_NToDividerMap.count(NDivider))
    {
        fprintf(stderr, "ViperMeasure::SetSynth-> Error: invalid NDivider Value!\n");
        return;
    }
    m_pllN = NDivider;
    unsigned divval = m_NToDividerMap[NDivider];
    
    unsigned b10  = m_control.ReadRegister(10);
    unsigned divratio_4 = divval & 0x10;
    divratio_4 >>= 4;
     b10&=0xFE;
    b10|=divratio_4;
    
    m_control.WriteRegister(10, b10);
    
    
    unsigned b11 = 0;  //m_control.ReadRegister(11);
    unsigned divrat = divval & 0x0F;
    divrat<<= 4;
    
    b11|=divrat;
    
    unsigned bbits = bandBits & 0x07;
    bbits<<=1;
    b11|=bbits;
    b11|=0x01;
    m_control.WriteRegister(11, b11);





}
void ViperMeasure::RegisterDump()
{
 printf("ViperMsr\n");
    for(int i =0;i<16;i++)
    {
        unsigned reg = m_control.ReadRegister(i);
        printf("Register    %i      0x%x\n", i, reg);
    
    
    }




}
void ViperMeasure::SetVgaGain(const unsigned &vgavalue, const unsigned &filterQ )
{
    unsigned gainvalue = vgavalue;
    if(vgavalue>15)
    {
        fprintf(stderr, "ViperMeasure::SetVgaGain -> invalid gain setting. Gain will be set to minimum\n");   
        gainvalue = 15;
    }
    
    gainvalue<<=4;
    gainvalue|=0x0F;        //IF filter alighnment 1111 normal operation
    m_control.WriteRegister(5, gainvalue);
    
    
    gainvalue = filterQ;
    if(gainvalue>7)
    {
        fprintf(stderr, "ViperMeasure::SetVgaGain -> Invalid Filter Q setting. Filter will be set to highest Q and Gain\n");
        gainvalue = 0;
    }
    
    unsigned reg8 =  m_control.ReadRegister(8);
    reg8|=(gainvalue & 0x7);
    m_control.WriteRegister(8, reg8);

}
void ViperMeasure::SetVgaGain(const double &gaindB, const unsigned &filterQ )
{
   int gainvalue = (int)roundf((20.0-gaindB)/1.25) ;
    if(gainvalue<0)
    {
          fprintf(stderr, "ViperMeasure::SetVgaGain -> invalid gain setting. Gain will be set to minimum\n");  
    
            gainvalue =15;
    
    }
    SetVgaGain((unsigned)gainvalue, filterQ);



}
void ViperMeasure::SetBBFilters(const BBLPF &LowPassCutoff, const BBHPF &HiPassCutoff  )
{
    unsigned regvalue =0;
    regvalue |= ((unsigned)LowPassCutoff)<<6;
    regvalue |= ((unsigned)HiPassCutoff)<<4;
    regvalue |= 3;
    
    printf("SetBBFIlters Reg value = 0x%x\n", regvalue);
    
    m_control.WriteRegister(3, regvalue);


}


bool ViperMeasure::IsLocked()
{
    unsigned b15 = m_control.ReadRegister(15);
    b15&=0xC0;
    if(b15 == 0x40)
        return(true);
    return(false);



}

FloatM1D ViperMeasure::Capture(const FloatS &sampleRate, const UnsignedS &numPoints, const FloatS &ddcLoFreq, const UnsignedS &averages, const FloatS &filter)
{

    FloatS ff = sampleRate/numPoints;

    DSP.Initialize(m_DspPin);

    FloatS DigRange  = 0.5;  //1.0;
    if(ddcLoFreq!=0.0)
    {
        DSP.DefineComplexWaveform("wave", m_DspPin);

    } else
        DSP.DefineWaveform("wave", m_DspPin);
    DSP.SetUTPAveraging("wave", averages);

    DSP.SetPoints("wave", numPoints);
    
    
#ifndef USING_NIGHTHAWK
    DSP.Connect(m_DspPin, DSP_TO_DUT,DSP_MODE_DIFF);
    DSP.SetOffsetMode (m_DspPin, DSP_OFFSET_GROUND);
#else
      DSP.Connect(m_DspPin, DSP_TO_DUT,DSP_MODE_SE);
      DSP.SetCommonModeOffset(m_DspPin, -0.608);
#endif

   // DSP.SetOffsetMode (m_DspPin, DSP_OFFSET_GROUND);
    //
    DSP.SetRange("wave", DigRange);
    DSP.SetSampleRate("wave", sampleRate);  
    DSP.SetFilter      ("wave", DSP_FILTER_LOW_PASS, filter); 
    if(ddcLoFreq != 0.0)
        DSP.EnableDownconversionMode(m_DspPin, ddcLoFreq, 0);
    DSP.Select("wave", m_DspPin);
    DSP.Prepare();
TIME.Wait(0.001);
    DSP.Start(m_DspPin);

    TIME.Wait((1/ff) * averages * 1.5);

    DSP.Wait(m_DspPin);


    UnsignedS arraySize = numPoints;
    if(ddcLoFreq!=0.0)
        arraySize*=2;
    FloatM1D data(arraySize);
    FloatM1D simu(arraySize);

    DSP.ReadWaveform("wave", m_DspPin, data, simu);

    return(data);
}




void ViperMeasure::SetLoFrequency(const double &rfFreq)
{

    unsigned vcoband = GetVcoBand(rfFreq);
    
    
  
         
   
    SetSynth(m_pllN, vcoband);
   printf("ViperMeasure::SetLoFrequency:  %f  %f  %u\n", rfFreq/1e9, m_pllN, vcoband);
  
  
    SetReferenceClock( ((rfFreq/7)/m_pllN) *2.0);
    TIME.Wait(0.005);
    
    if(!IsLocked())
    {
        fprintf(stderr, "ViperMeasure::SetLoFrequency->MEASURE IS UNLOCKED!!\n");
        fprintf(stderr, "   Freq = %f       N = %f      VCOBand = %u\n", rfFreq/1e9, m_pllN, vcoband);
        
    }

 
}
void ViperMeasure::SetReferenceClock(const double &refFreq)
{

    m_RfFreq = (m_pllN*refFreq*3.0) + (m_pllN*refFreq)/2.0;
    m_RefClockFreq = refFreq;

    m_RefClock.SetFrequency(m_RefClockFreq);
}


///////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////
void ViperMath::NormalizeToRss(FloatM1D& i_ary, FloatM1D& q_ary)
{
    FloatM peak;
    peak =MATH.Max( MATH.Sqrt((i_ary*i_ary) + (q_ary*q_ary)));
    i_ary = i_ary/peak;
    q_ary = q_ary/peak;
}
void ViperMath::NormalizeToRss(FloatS1D& i_ary, FloatS1D& q_ary)
{
    FloatS peak;
    peak =MATH.Max( MATH.Sqrt((i_ary*i_ary) + (q_ary*q_ary)));
    i_ary = i_ary/peak;
    q_ary = q_ary/peak;

}

void ViperMath::QuadraturePhaseCorrection(FloatM1D& i_ary, FloatM1D& q_ary, FloatM phasedeg)
{
    if(phasedeg != 0.0)
    {
        i_ary = i_ary - q_ary*MATH.Sin(MATH.Rad(phasedeg));
        q_ary = q_ary*MATH.Cos(MATH.Rad(phasedeg));
    }
}

void ViperMath::QuadraturePhaseCorrection(FloatS1D& i_ary, FloatS1D& q_ary, FloatS phasedeg)
{

    if(phasedeg != 0.0)
    {
        i_ary = i_ary - q_ary*MATH.Sin(MATH.Rad(phasedeg));
        q_ary = q_ary*MATH.Cos(MATH.Rad(phasedeg));
    }
}


void ViperMath::SkewIQ(const FloatM1D& i_ary, FloatM1D& q_ary, const FloatM& sample_rate, const FloatM& skew_seconds)
{
    UnsignedS array_size = i_ary.GetSize();
    FloatM slope = skew_seconds * (sample_rate/FloatM((unsigned)array_size))*2.0*MATH.Rad(FloatM(180.0));
    FloatM offset = 0.0  ;  //slope;
    FloatM1D phase_ramp(array_size/2);

    phase_ramp = MATH.GenerateRamp(array_size/2,offset,slope*array_size/2 + offset);



    FloatM1D cos_ary = MATH.Cos(phase_ramp);
    FloatM1D sin_ary = MATH.Sin(phase_ramp);
    FloatM1D cplx_ary(array_size);

    VP.Pick(cos_ary, 0, 1, cplx_ary, 0, 2, array_size/2);
    VP.Pick(sin_ary, 0, 1, cplx_ary, 1, 2, array_size/2);

    q_ary = MATH.FFT(q_ary);
    FloatM1D dc_nyq(2);
    dc_nyq.Slice(0,1) = FloatM1D(q_ary.Slice(0, 1));



    q_ary = MATH.ComplexMultiply(q_ary, cplx_ary);
    q_ary.Slice(0,1) = dc_nyq;
    q_ary = MATH.InverseFFT(q_ary);


}

void ViperMath::SkewIQ(const FloatS1D& i_ary, FloatS1D& q_ary, const FloatS& sample_rate, const FloatS& skew_seconds)
{
    UnsignedS array_size = i_ary.GetSize();
    FloatS slope = skew_seconds * (sample_rate/FloatS((unsigned)array_size))*2.0*MATH.Rad(FloatS(180.0));
    FloatS offset = 0.0  ;  //slope;
    FloatS1D phase_ramp(array_size/2);

    phase_ramp = MATH.GenerateRamp(array_size/2,offset,slope*array_size/2 + offset);



    FloatS1D cos_ary = MATH.Cos(phase_ramp);
    FloatS1D sin_ary = MATH.Sin(phase_ramp);
    FloatS1D cplx_ary(array_size);

    VP.Pick(cos_ary, 0, 1, cplx_ary, 0, 2, array_size/2);
    VP.Pick(sin_ary, 0, 1, cplx_ary, 1, 2, array_size/2);

    q_ary = MATH.FFT(q_ary);
    FloatS1D dc_nyq(2);
    dc_nyq.Slice(0,1) = FloatS1D(q_ary.Slice(0, 1));



    q_ary = MATH.ComplexMultiply(q_ary, cplx_ary);
    q_ary.Slice(0,1) = dc_nyq;
    q_ary = MATH.InverseFFT(q_ary);


}

IntS ViperMath::BinNumberReal(const FloatS& signal_freq, const FloatS& sample_rate, const UnsignedS& num_samples)
{
    double Nyquist = sample_rate/2.0;
    double Fourier = sample_rate/FloatS((double)num_samples);
    double aliasfreq;
    int NyquistBand =  ((int)(fabs(signal_freq)/Nyquist));
    if((NyquistBand % 2) == 0)
        aliasfreq = fabs(signal_freq.GetScalarValue())-(((double)NyquistBand)*Nyquist);
    else
        aliasfreq = ( ((double)NyquistBand +1)*Nyquist)-fabs(signal_freq.GetScalarValue());

    return(MATH.Round(FloatS(aliasfreq/Fourier)));
}


void ViperMath::InterleaveComplex(const FloatM1D& i_ary, const FloatM1D& q_ary, FloatM1D& cplx_ary)
{
    UnsignedS real_size = i_ary.GetSize();
    if(cplx_ary.GetSize() != real_size*2)
        cplx_ary.Resize(real_size*2);

    VP.Pick(i_ary, 0, 1, cplx_ary, 0, 2, real_size);
    VP.Pick(q_ary, 0, 1, cplx_ary, 1, 2, real_size);

}
void ViperMath::InterleaveComplex(const FloatS1D& i_ary, const FloatS1D& q_ary, FloatS1D& cplx_ary)
{
    UnsignedS real_size = i_ary.GetSize();
    if(cplx_ary.GetSize() != real_size*2)
        cplx_ary.Resize(real_size*2);

    VP.Pick(i_ary, 0, 1, cplx_ary, 0, 2, real_size);
    VP.Pick(q_ary, 0, 1, cplx_ary, 1, 2, real_size);

}
void ViperMath::DeInterleaveComplex(const FloatM1D& cplx_ary, FloatM1D& i_ary, FloatM1D& q_ary)
{
    UnsignedS cplx_size = cplx_ary.GetSize();
    if(i_ary.GetSize() != cplx_size/2)
        i_ary.Resize(cplx_size/2);
    if(q_ary.GetSize() != cplx_size/2)
        q_ary.Resize(cplx_size/2);

    VP.Pick(cplx_ary, 0, 2, i_ary, 0, 1, cplx_size/2);
    VP.Pick(cplx_ary, 1, 2, q_ary, 0, 1, cplx_size/2);


}
void ViperMath::DeInterleaveComplex(const FloatS1D& cplx_ary, FloatS1D& i_ary, FloatS1D& q_ary)
{
    UnsignedS cplx_size = cplx_ary.GetSize();
    if(i_ary.GetSize() != cplx_size/2)
        i_ary.Resize(cplx_size/2);
    if(q_ary.GetSize() != cplx_size/2)
        q_ary.Resize(cplx_size/2);

    VP.Pick(cplx_ary, 0, 2, i_ary, 0, 1, cplx_size/2);
    VP.Pick(cplx_ary, 1, 2, q_ary, 0, 1, cplx_size/2);


}



void ViperMath::Envelope(const FloatM1D& cplx_in, FloatM1D& envelope_out)
{

    //SEE SPR 139256. VP.Mgsq overruns its output array by 1
    //if(cplx_in.GetSize()/2   != envelope_out.GetSize() )  //SPR
    if(cplx_in.GetSize()/2 + 1 != envelope_out.GetSize() )
        envelope_out.Resize(cplx_in.GetSize()/2 +1);
    //envelope_out.Resize(cplx_in.GetSize()/2 +1);      //SPR

    //VP.Mgsq(cplx_in, 1, envelope_out, 0, envelope_out.GetSize());
    VP.Mgsq(cplx_in, 1, envelope_out, 0, envelope_out.GetSize()-1);
    envelope_out.Resize(envelope_out.GetSize()-1, SV_CONTENT_KEEP); //SPR
    envelope_out = MATH.Sqrt(envelope_out);
}
void ViperMath::Envelope(const FloatS1D& cplx_in, FloatS1D& envelope_out)
{
    //SEE SPR 139256. VP.Mgsq overruns its output array by 1
    //if(cplx_in.GetSize()/2   != envelope_out.GetSize() )  //SPR
    if(cplx_in.GetSize()/2 + 1 != envelope_out.GetSize() )
        envelope_out.Resize(cplx_in.GetSize()/2 +1);
    //envelope_out.Resize(cplx_in.GetSize()/2 +1);      //SPR

    //VP.Mgsq(cplx_in, 1, envelope_out, 0, envelope_out.GetSize());
    VP.Mgsq(cplx_in, 1, envelope_out, 0, envelope_out.GetSize()-1);
    envelope_out.Resize(envelope_out.GetSize()-1, SV_CONTENT_KEEP);  //SPR
    envelope_out = MATH.Sqrt(envelope_out);


}

void ViperMath::PhaseProfile(const FloatM1D& cplx_in, PhaseFormatS format, FloatM1D& phase_out)
{
    if(phase_out.GetSize() != cplx_in.GetSize()/2)
        phase_out.Resize(cplx_in.GetSize()/2);

    UnsignedS size = phase_out.GetSize();
    FloatS pi_loc = MATH.Rad(FloatS(180.0));
    FloatM1D i_ary(size), q_ary(size), phase_wrapped(size);

    DeInterleaveComplex(cplx_in, i_ary, q_ary);
    // VP.ATan2(i_ary, 1, q_ary,1, phase_wrapped, 1, size); //Reversed from cad
    VP.ATan2(q_ary, 1, i_ary,1, phase_wrapped, 1, size);
    VP.PhaseUnwrapRad(pi_loc, phase_wrapped , 1, phase_out, 1, size);

    if(format == PHASE_DEG)
        phase_out = MATH.Deg(phase_out);

}
void ViperMath::PhaseProfile(const FloatS1D& cplx_in, PhaseFormatS format, FloatS1D& phase_out)
{
    if(phase_out.GetSize() != cplx_in.GetSize()/2)
        phase_out.Resize(cplx_in.GetSize()/2);

    UnsignedS size = phase_out.GetSize();
    FloatS pi_loc = MATH.Rad(FloatS(180.0));
    FloatS1D i_ary(size), q_ary(size), phase_wrapped(size);

    DeInterleaveComplex(cplx_in, i_ary, q_ary);
    VP.ATan2(i_ary, 1, q_ary,1, phase_wrapped, 1, size);    //Rev from cad
    VP.ATan2(q_ary, 1, i_ary,1, phase_wrapped, 1, size);
    VP.PhaseUnwrapRad(pi_loc, phase_wrapped , 1, phase_out, 1, size);

    if(format == PHASE_DEG)
        phase_out = MATH.Deg(phase_out);

}
void ViperMath::LeastSquaresFit(const FloatS1D &y_values, const FloatS1D &x_values, FloatS &slope, FloatS &intercept)
{
    unsigned long size = y_values.GetSize();
    if(size!=x_values.GetSize())
    {
       // fprintf(stderr, "LeastSquaresFit:: Error, Y and X arrays must have the same length!\n");
        return;
    }

    FloatS sum_x=0;
    FloatS sum_x_squared = 0;
    FloatS sum_xy = 0;
    FloatS sum_y = 0;

    FloatS D;
    sum_x = MATH.Sum(x_values);
    sum_y = MATH.Sum(y_values);
    sum_xy = MATH.Sum(x_values*y_values);
    sum_x_squared = MATH.SumOfSquares(x_values);

    D = FloatS(size)*sum_x_squared - sum_x*sum_x;

    slope = (FloatS(size)*sum_xy - sum_x*sum_y)/D;
    intercept = (sum_y * sum_x_squared - sum_x * sum_xy) /D;



}
void ViperMath::FrequencyCorrect(  FloatM1D& cplxArray, const FloatM &sampleRate, const FloatM &frequencyError)
{
    UnsignedS sizeC = cplxArray.GetSize();
    UnsignedS size = sizeC/2;
    FloatM1D ramp(size);
    FloatM1D cplxCorrect(sizeC);
    FloatM offset = 0.0;
    FloatM gain = (-2.0*M_PI*frequencyError)/sampleRate;
    VP.GenerateRamp(offset, gain, ramp, 1, size);
    
    CosSin(ramp, cplxCorrect);
   
    cplxArray = MATH.ComplexMultiply(cplxArray, cplxCorrect);

}     
void ViperMath::FrequencyCorrect(  FloatS1D& cplxArray, const FloatS &sampleRate, const FloatS &frequencyError)
{
    UnsignedS sizeC = cplxArray.GetSize();
    UnsignedS size = sizeC/2;
    FloatS1D ramp(size);
    FloatS1D cplxCorrect(sizeC);
    FloatS offset = 0.0;
    FloatS gain = (-2.0*M_PI*frequencyError)/sampleRate;
    VP.GenerateRamp(offset, gain, ramp, 1, size);
    
    CosSin(ramp, cplxCorrect);
   
    cplxArray = MATH.ComplexMultiply(cplxArray, cplxCorrect);

} 
void ViperMath::CosSin(const FloatS1D& in_ary, FloatS1D& cplx_out)
{
    UnsignedS in_size = in_ary.GetSize();
    if(cplx_out.GetSize() != in_size)
        cplx_out.Resize(in_size*2);

    VP.Cos(in_ary, 1, cplx_out, 2, in_size);
    VP.Sin(in_ary, 1, cplx_out.Slice(1, in_size*2-1), 2, in_size);

}
void ViperMath::CosSin(const FloatM1D& in_ary, FloatM1D& cplx_out)
{
    UnsignedS in_size = in_ary.GetSize();
    if(cplx_out.GetSize() != in_size)
        cplx_out.Resize(in_size*2);

    VP.Cos(in_ary, 1, cplx_out, 2, in_size);
    VP.Sin(in_ary, 1, cplx_out.Slice(1, in_size*2-1), 2, in_size);

}
void ViperMath::PolyFit(const std::vector<double> &yValues, const std::vector<double> &xValues, const unsigned &numCoeffs, std::vector<double> &coefficients)
{

    unsigned numy, numx;
    unsigned size;
    numy = yValues.size();
    numx = xValues.size();
    
    if(numx!=numy)
    {
        fprintf(stderr, "Error:ModDemodMath::PolyFit -> xValues and yValues must have the same dimensions\n");
        return;
    }
    size = numx;
    if(numCoeffs > size-1)
    {
    
        fprintf(stderr, "Error:ModDemodMath::PolyFit ->numCoeffs must not exceed the number of elements in xValues -1 \n");
        return; 
    
    }
    
    std::vector<double> x(size, 0);
    std::vector<double> c(numCoeffs, 0);
    std::vector< std::vector<double> > o(numCoeffs, c);
    
    std::vector< std::vector<double> > a(size, c);
    std::vector< std::vector<double> > b (numCoeffs, x);
   
    std::fill(b[0].begin(), b[0].end(), 1.0);
    for(int i = 1;i<numCoeffs;i++)
    {
        for(int j = 0;j<xValues.size();j++)
            b[i][j] = b[i-1][j] * xValues[j];
    }
 
    for(int i=0;i<size;i++)
    {
        for(int j=0;j<numCoeffs;j++)
           a[i][j] = b[j][i];
           
    }
 
    for(int i = 0;i<numCoeffs;i++)
    {
        for(int j=0;j<numCoeffs;j++)
        {
            for(int k = 0;k<size;k++)
            {
                o[i][j] = b[i][k] * a[k][j] + o[i][j];
            }
        }
    }
     
    for(int i = 0;i<numCoeffs;i++)
    {
        for(int k = 0;k<size;k++)
            c[i] = b[i][k] * yValues[k] + c[i];
    }
    double q;
    for(int j = 0;j<numCoeffs-1;j++)
    {
        for (int i=j+1;i<numCoeffs;i++)
        {
            q = o[i][j]/o[j][j];
            for(int k = 0;k<numCoeffs;k++)
            {
                o[i][k] = o[i][k] - q*o[j][k];
            }
            c[i] = c[i] - q*c[j];
        }
    }
    if(coefficients.size()!=numCoeffs)
        coefficients.resize(numCoeffs);
         
    coefficients[numCoeffs-1] = c[numCoeffs-1]/o[numCoeffs-1][numCoeffs-1];
    
    for(int i = numCoeffs-2;i>=0;i--)
    {
        q=0.0;
        for(int j = numCoeffs-1;j >= i;j--)
            q=q+o[i][j]*coefficients[j];
        coefficients[i] = (c[i]-q)/o[i][i];
    }
 
  
}
double ViperMath::PolyValue(const std::vector<double> &coefficients, const double &xValue)
{
    double result = 0;
    
    if(coefficients.size()>0)
    {
        result+=coefficients[0];
        if(coefficients.size()>1)
        {
            for(int i = 0;i<coefficients.size()-1;i++)
            {
                result+=pow(xValue, (double)i+1)*coefficients[i+1];
            }
        }
    }else
    {
        fprintf(stderr, "Error:ModDemodMath::PolyValue -> coefficients array is empty!\n");
    }
    return(result);
    



}
FloatS ViperMath::ModuloPhaseDeg (FloatS &phase)
{       // unwraps the phase in degrees to a value between 0 and 360
        FloatS phase_unwrap;
        if (phase < 0)
                phase_unwrap = phase + MATH.Truncate(MATH.Abs(phase/360.0))*360.0;
        else
                phase_unwrap = phase - MATH.Truncate(MATH.Abs(phase/360.0))*360.0;
        
        if (MATH.Abs(phase_unwrap) > 180.0)
        {
                if (phase_unwrap > 0)
                        phase_unwrap = phase_unwrap - 360.0;
                else
                        phase_unwrap = phase_unwrap + 360.0;
        }
        return phase_unwrap;
}
void    ViperMath::GenerateMultitone (FloatS1D &timeDomain, IntS1D &toneBins, const BoolS &enableSinXCorrection,const FloatS &phaseOffsetDegrees)
{       //This procedure generates a low crest factor multitone.
        //min_crest_array must be properly dimensioned to even number of samples prior to entering this routine
                                                                                                                          
        //                      RANDOM   METHOD                                                                                   
        //  uses Schroeder , Newman method .                                                                                      
        //  Method phase(n) = -PI * k * k / N                                                                                     
        //                     where N = total number of tones and k varies from 2 to N                                           

        IntS in_size = timeDomain.GetSize();
        FloatS num_tones = toneBins.GetSize();  // from IntS to FloatS ::Patty
        FloatS amp = 1.0/MATH.Sqrt(num_tones);
        timeDomain = 0.0;
        FloatS x;
        FloatS raw_phase, phase, mag;
        IntS index;
        StringS message;
        for (int i=0; i<num_tones; ++i)
        {
                x = double(i*i)/num_tones;
                raw_phase = phaseOffsetDegrees - x*180.0;
                phase   = ModuloPhaseDeg (raw_phase);
                index = toneBins[i];
                if (index > in_size/2)
                {
                        message = " frequency exceeds Nyquist rate !!";
                        message.Print();
                        index = 1;
                        break; 
                }
                if  ( (enableSinXCorrection) and (index != 0) ) 
                {
                        x = double(index)/in_size;
                        mag = amp * MATH.Rad(180.0) * x / MATH.Sin(MATH.Rad(180.0)*x);      
                }
                else
                        mag = amp;     
                
                if (index == 0)
                        timeDomain[0] = mag;
                else
                {
                        timeDomain[2*index]    = mag * MATH.Cos(MATH.Rad(phase));
                        timeDomain[2*index+1]  = mag * MATH.Sin(MATH.Rad(phase));
                }
                
        }
        timeDomain = MATH.InverseFFT(timeDomain);       
}


             


